/* What the HLSL and SPIR-V backends share: a net's layers cut into pieces of work (shaders/film.hlsl says how each
 * is done). Shape templates hold only weights. Allocate scratch buffers for the open decoder, not all three
 * possible sizes at game startup. */
#ifndef FF7_FILM_COMPUTE_H
#define FF7_FILM_COMPUTE_H
#include "film_gpu.h"
#include "../host/host.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* FILM_T, FILM_U: a strip's numbers before and after the products. From FILM_JOINED_2 on a stage's piece */
enum { FILM_X, FILM_SKIP, FILM_A, FILM_B, FILM_Y, FILM_WEIGHTS, FILM_T, FILM_U, FILM_SOFT_PICTURE, FILM_TO_2, FILM_TO_4,
       FILM_JOINED_2, FILM_A_2, FILM_B_2, FILM_MADE_2, FILM_JOINED_4, FILM_A_4, FILM_B_4, FILM_MADE_4, FILM_BUFFERS };
enum { FILM_TRANSFORM, FILM_MULTIPLY, FILM_GATHER, FILM_POINT, FILM_JOIN, FILM_FINISH, FILM_PASSES };
static const char *const film_entry[FILM_PASSES] = {"transform","multiply","gather","point1","join","finish"};
/* what becomes of a layer's sums */
enum { FILM_AS_IS, FILM_RELU, FILM_ADDED, FILM_LEAKY, FILM_LEAKY_ADDED };
enum { FILM_BATCHES = 24 };              /* a graphics device that also draws the game gets a picture in so many parts at most */
#ifndef FILM_TILES
#define FILM_TILES 1120                  /* tiles of 4 x 4 points and 96 channels in a strip, at most: whole rows of them */
#endif
typedef struct film_step {               /* the shader's Layer */
    uint32_t w, h, inputs, outputs, weights, bias, how, first, tiles, from, there, to;
} film_step;
typedef struct film_work {               /* one piece of work for the graphics device. The next waits for it */
    int pass, batch;
    unsigned slot[4];                    /* what it reads, its weights, what it adds, and what it writes */
    film_step step;
} film_work;
typedef struct film_table {              /* a net's weights as the shader wants them, for every shape */
    int users;
    film_shape net;
    size_t bytes;
    float *data;
    unsigned at[FILM_ALL], bias[FILM_ALL];
} film_table;
typedef struct film_model {
    film_work *works;
    int count, room, batches;
    int w, h;
    unsigned inputs, full;
    size_t bytes[FILM_BUFFERS];          /* 0: this net has no use for it */
    const void *weights;
    film_table *table;
    void *backend;
    float *input;
} film_model;

#ifdef FILM_TEST_TIMING                  /* what a pass costs: the time without it */
static inline int film_left_out(int pass) { const char *e = getenv("FILM_LEAVE_OUT"); return e && atoi(e) & 1<<pass; }
#else
#define film_left_out(pass) 0
#endif

static inline void film_groups(const film_work *o, unsigned n[3])
{
    const film_step *s = &o->step;
    n[2] = 1;
    switch (o->pass) {
    case FILM_TRANSFORM:
    case FILM_GATHER:
        n[0] = ((o->pass == FILM_GATHER ? s->outputs : s->inputs)+7)/8;
        n[1] = (s->tiles+7)/8;
        break;
    case FILM_MULTIPLY:
        n[0] = (s->tiles+63)/64;
        n[1] = (s->outputs+7)/8;
        n[2] = 36;
        break;
    default:
        n[0] = (s->w/(o->pass != FILM_FINISH ? 1 : s->how ? 4 : 2)+7)/8;
        n[1] = (s->tiles+7)/8;
        n[2] = o->pass == FILM_FINISH ? 1 : s->outputs;
    }
}

static int film_allocate(film_model *m);
static void film_release(film_model *m);
static const float *film_dispatch(film_model *m);

/* The game's thread alone makes and drops tables: a film's own decoder has its weights uploaded. */
static film_table *film_builtin_table[2];

static void film_table_drop(film_table *t)
{
    if (t && !--t->users) {
        for (int i=0; i<2; i++)
            if (film_builtin_table[i] == t)
                film_builtin_table[i] = NULL;
        free(t->data);
        free(t);
    }
}

/* For each layer its kernels [3][3][in][out] to G w G' in fours: [36][out][in][4 of in][4 of out], and its biases. Channels
 * that do not fill four are filled up with nothing. A 1 x 1 layer's weights only change their order. */
static film_table *film_table_new(const float *from, const film_shape *net)
{
    const double q = sqrt(2.0);
    const double g[6][3] = {{1,0,0},{-2./3,-q/3,-1./3},{-2./3,q/3,-1./3},{1./6,q/6,1./3},{1./6,-q/6,1./3},{0,0,1}};
    film_table *t = calloc(1,sizeof *t);
    size_t at = 0;
    if (!t)
        return NULL;
    t->users = 1;
    t->net = *net;
    for (int layer=0; layer<film_layers(net); layer++) {
        film_part l = film_layer(net,layer);
        unsigned ci = (l.in+3)/4*4, co = (l.out+3)/4*4;
        t->at[layer] = (unsigned)(at/4);
        at += (size_t)(l.side==3 ? 36 : 1)*ci*co;
        t->bias[layer] = (unsigned)(at/4);
        at += co;
    }
    t->bytes = at*sizeof(float);
    if (!(t->data = calloc(1,t->bytes))) {
        free(t);
        return NULL;
    }
    for (int layer=0; layer<film_layers(net); layer++) {
        film_part l = film_layer(net,layer);
        unsigned ci = (l.in+3)/4*4, co = (l.out+3)/4*4, kernel = l.side*l.side;
        for (unsigned f=0; f<(l.side==3 ? 36u : 1u); f++) {
            float *to = t->data+4*(size_t)t->at[layer]+(size_t)f*ci*co;
            float share[9] = {1};
            for (unsigned k=0; k<9 && l.side==3; k++)
                share[k] = (float)(g[f/6][k/3]*g[f%6][k%3]);
            for (unsigned o=0; o<l.out; o++)
                for (unsigned i=0; i<l.in; i++) {
                    float sum = 0;
                    for (unsigned k=0; k<kernel; k++)
                        sum += share[k]*from[(k*l.in+i)*l.out+o];
                    to[(o/4*ci+i)*4+o%4] = sum;
                }
        }
        memcpy(t->data+4*(size_t)t->bias[layer],from+(size_t)kernel*l.in*l.out,l.out*sizeof(float));
        from += (size_t)(kernel*l.in+1)*l.out;
    }
    return t;
}

/* ---- the plan: every piece of work for a picture ---- */
typedef struct film_rows { int buffer, from, there; } film_rows;      /* a buffer, and the picture's rows that it holds */

static void film_add(film_model *m, int pass, int batch, film_rows src, int weights, int added, film_rows dst, film_step s)
{
    if (m->count == m->room) {
        int room = m->room ? 2*m->room : 128;
        film_work *more = realloc(m->works,(size_t)room*sizeof *more);
        if (!more) {
            m->room = -1;                /* film_plan says so */
            m->count = 0;
            free(m->works);
            m->works = NULL;
            return;
        }
        m->works = more;
        m->room = room;
    }
    if (m->room < 0)
        return;
    s.from = (uint32_t)src.from;
    s.there = (uint32_t)src.there;
    s.to = (uint32_t)dst.from;
    m->works[m->count++] = (film_work){pass,batch,{(unsigned)src.buffer,(unsigned)weights,(unsigned)added,(unsigned)dst.buffer},s};
    m->batches = batch+1;
}

/* A 3 x 3 layer on the rows from top to end, both whole tiles, of a picture of w x h. added: what it is added to */
static void film_conv(film_model *m, int batch, int layer, int w, int h, film_rows src, film_rows dst, int added, int how, int top, int end)
{
    film_part l = film_layer(&m->table->net,layer);
    unsigned ci = (l.in+3)/4, co = (l.out+3)/4, across = (unsigned)w/4, most = FILM_TILES*24/(across*(ci>co ? ci : co));
    int rows = most ? (int)most : 1;
    for (int k=top/4; k<end/4; k+=rows) {
        int n = end/4-k < rows ? end/4-k : rows;
        film_step s = {(uint32_t)w,(uint32_t)h,ci,co,m->table->at[layer],m->table->bias[layer],(uint32_t)how,(uint32_t)k,across*(uint32_t)n,0,0,0};
        film_rows t = {FILM_T,0,0}, u = {FILM_U,0,0};
        size_t t_bytes = 36*(size_t)s.tiles*ci*16, u_bytes = 36*(size_t)s.tiles*co*16;
        m->bytes[FILM_T] = t_bytes > m->bytes[FILM_T] ? t_bytes : m->bytes[FILM_T];
        m->bytes[FILM_U] = u_bytes > m->bytes[FILM_U] ? u_bytes : m->bytes[FILM_U];
        film_add(m,FILM_TRANSFORM,batch,src,FILM_WEIGHTS,FILM_X,t,s);
        film_add(m,FILM_MULTIPLY,batch,t,FILM_WEIGHTS,FILM_X,u,s);
        film_add(m,FILM_GATHER,batch,u,FILM_WEIGHTS,added,dst,s);
    }
}

static film_step film_lines(int w, int h, unsigned inputs, unsigned outputs, int how, int top, int end)
{
    return (film_step){(uint32_t)w,(uint32_t)h,inputs,outputs,0,0,(uint32_t)how,(uint32_t)top,(uint32_t)(end-top),0,0,0};
}

static void film_point(film_model *m, int batch, int layer, int w, int h, film_rows src, film_rows dst, int how, int top, int end)
{
    film_part l = film_layer(&m->table->net,layer);
    film_step s = film_lines(w,h,(l.in+3)/4,(l.out+3)/4,how,top,end);
    s.weights = m->table->at[layer];
    s.bias = m->table->bias[layer];
    film_add(m,FILM_POINT,batch,src,FILM_WEIGHTS,FILM_X,dst,s);
}

/* A stage goes by pieces of OWN rows with EDGE more on each side, for a layer is wrong in the piece's first and last
 * row, the next in two, and the third, which is what is kept, in three. */
static int film_plan(film_model *m)
{
    enum { EDGE = 4, OWN_2 = 32, OWN_4 = 64 };
    static const int from[] = {FILM_X,FILM_SKIP,FILM_A,FILM_B,FILM_A,FILM_B,FILM_A};
    static const int to[] = {FILM_SKIP,FILM_A,FILM_B,FILM_A,FILM_B,FILM_A,FILM_Y};
    static const int how[] = {FILM_AS_IS,FILM_RELU,FILM_RELU,FILM_RELU,FILM_RELU,FILM_ADDED,FILM_AS_IS};
    const film_shape *net = &m->table->net;
    const int w = m->w, h = m->h, batch = FILM_SOFT+1;
    const size_t dots = (size_t)w*(size_t)h, point = sizeof(float);
    const unsigned mid = net->mid, top = net->top;
    film_step s;
    m->inputs = net->inputs;
    m->full = mid != 0;
    m->bytes[FILM_WEIGHTS] = m->table->bytes;
    m->bytes[FILM_X] = dots*net->inputs*point;
    m->bytes[FILM_A] = m->bytes[FILM_B] = m->bytes[FILM_SKIP] = dots*net->width*point;
    m->bytes[FILM_Y] = dots*24*point;    /* 24 numbers a point, or 16 dots' light and 4 dots' colour: as many */
    for (int i=0; i<=FILM_SOFT; i++)
        film_conv(m,i,i,w,h,(film_rows){from[i],0,h},(film_rows){i==FILM_SOFT && m->full ? FILM_SOFT_PICTURE : to[i],0,h},
                  how[i]==FILM_ADDED ? FILM_SKIP : FILM_X,how[i],0,h);
    if (m->full) {
        const int w2 = 2*w, h2 = 2*h, w4 = 4*w, h4 = 4*h;
        m->bytes[FILM_SOFT_PICTURE] = dots*24*point;
        m->bytes[FILM_TO_2] = dots*mid*point;
        m->bytes[FILM_TO_4] = 4*dots*top*point;
        m->bytes[FILM_JOINED_2] = (size_t)w2*(OWN_2+2*EDGE)*(mid+4)*point;
        m->bytes[FILM_A_2] = m->bytes[FILM_B_2] = (size_t)w2*(OWN_2+2*EDGE)*mid*point;
        m->bytes[FILM_MADE_2] = (size_t)w2*OWN_2*4*point;
        m->bytes[FILM_JOINED_4] = (size_t)w4*(OWN_4+2*EDGE)*(top+4)*point;
        m->bytes[FILM_A_4] = m->bytes[FILM_B_4] = (size_t)w4*(OWN_4+2*EDGE)*top*point;
        m->bytes[FILM_MADE_4] = (size_t)w4*OWN_4*4*point;
        film_point(m,batch,FILM_UP,w,h,(film_rows){FILM_A,0,h},(film_rows){FILM_TO_2,0,h},1,0,h);
        for (int y=0; y<h2; y+=OWN_2) {
            int end = y+OWN_2 < h2 ? y+OWN_2 : h2, a = y ? y-EDGE : 0, b = end+EDGE < h2 ? end+EDGE : h2, n = batch+y/(4*OWN_2);
            film_rows joined = {FILM_JOINED_2,a,b-a}, one = {FILM_A_2,a,b-a}, two = {FILM_B_2,a,b-a}, made = {FILM_MADE_2,y,end-y};
            film_add(m,FILM_JOIN,n,(film_rows){FILM_TO_2,0,h},FILM_X,FILM_SOFT_PICTURE,joined,film_lines(w2,h2,mid/4,mid/4+1,0,a,b));
            film_conv(m,n,FILM_MID_1,w2,h2,joined,one,FILM_X,FILM_LEAKY,a,b);
            film_conv(m,n,FILM_MID_2,w2,h2,one,two,FILM_A_2,FILM_LEAKY_ADDED,a,b);
            film_point(m,n,FILM_DOWN,w2,h2,two,(film_rows){FILM_TO_4,0,h2},0,y,end);
            film_conv(m,n,FILM_COLOUR,w2,h2,two,made,FILM_X,FILM_AS_IS,y,end);
            s = film_lines(w2,h2,1,1,0,y,end);
            s.bias = (uint32_t)(4*dots);
            film_add(m,FILM_FINISH,n,made,FILM_X,FILM_SOFT_PICTURE,(film_rows){FILM_Y,0,h2},s);
        }
        const int after = m->batches;
        for (int y=0; y<h4; y+=OWN_4) {
            int end = y+OWN_4 < h4 ? y+OWN_4 : h4, a = y ? y-EDGE : 0, b = end+EDGE < h4 ? end+EDGE : h4, n = after+y/(4*OWN_4);
            film_rows joined = {FILM_JOINED_4,a,b-a}, one = {FILM_A_4,a,b-a}, two = {FILM_B_4,a,b-a}, made = {FILM_MADE_4,y,end-y};
            film_add(m,FILM_JOIN,n,(film_rows){FILM_TO_4,0,h2},FILM_X,FILM_SOFT_PICTURE,joined,film_lines(w4,h4,top/4,top/4+1,1,a,b));
            film_conv(m,n,FILM_TOP_1,w4,h4,joined,one,FILM_X,FILM_LEAKY,a,b);
            film_conv(m,n,FILM_TOP_2,w4,h4,one,two,FILM_A_4,FILM_LEAKY_ADDED,a,b);
            film_conv(m,n,FILM_TOP_3,w4,h4,two,made,FILM_X,FILM_AS_IS,y,end);
            film_add(m,FILM_FINISH,n,made,FILM_X,FILM_SOFT_PICTURE,(film_rows){FILM_Y,0,h4},film_lines(w4,h4,1,1,1,y,end));
        }
    }
    return m->count && m->batches <= FILM_BATCHES;
}

void film_gpu_free(void *model)
{
    film_model *m = model;
    if (m) {
        if (m->backend)
            film_release(m);
        film_table_drop(m->table);
        free(m->works);
        free(m);
    }
}

unsigned film_gpu_inputs(const void *model) { return ((const film_model *)model)->inputs; }

void *film_gpu_instance(void *model, float **input)
{
    const film_model *of = model;
    film_model *m = malloc(sizeof *m);
    if (!m)
        return NULL;
    *m = *of;
    m->table = NULL;
    m->backend = NULL;
    m->works = malloc((size_t)m->count*sizeof *m->works);
    if (m->works)
        memcpy(m->works,of->works,(size_t)m->count*sizeof *m->works);
    if (!m->works || !film_allocate(m)) {
        film_gpu_free(m);
        return NULL;
    }
    m->weights = NULL; /* uploaded, independent of template lifetime */
    *input = m->input;
    return m;
}

void *film_gpu_new(const char *path, int w, int h, int quality, float **input)
{
    size_t size;
    const unsigned char *data = film_builtin(quality, &size);
    unsigned char *owned = NULL;
    *input = NULL;
    if (w <= 0 || h <= 0 || w%64 || w > 640 || h > 224 || h%32)
        return NULL;
    if (path) {
        FILE *f = fopen(path, "rb");
        if (!f)
            return NULL;
        long len = fseek(f, 0, SEEK_END) ? -1 : ftell(f);
        rewind(f);
        if (len < 8 || len > 8*1024*1024 || !(owned = malloc(len)) ||
            fread(owned,1,len,f) != (size_t)len) {
            fclose(f);
            free(owned);
            return NULL;
        }
        fclose(f);
        size = len;
        data = owned;
    }
    film_shape net;
    size_t head = data ? film_head(data,size,&net) : 0;
    if (!head || (quality && quality != (net.mid ? FILM_FULL : FILM_LIGHT))) {
        free(owned);
        return NULL;
    }
    film_model *m = calloc(1,sizeof *m);
    if (m) {
        film_table **shared = path ? NULL : &film_builtin_table[net.mid != 0];
        if (shared && *shared) {
            m->table = *shared;
            m->table->users++;
        } else {
            m->table = film_table_new((const float *)(data+head),&net);
            if (shared)
                *shared = m->table;
        }
    }
    free(owned);
    if (!m || !m->table) {
        free(m);
        return NULL;
    }
    m->weights = m->table->data;
    m->w = w;
    m->h = h;
    if (!film_plan(m)) {
        film_gpu_free(m);
        return NULL;
    }
    if (!quality) {
        void *instance = film_gpu_instance(m,input);
        film_gpu_free(m);
        return instance;
    }
    return m;
}

const float *film_gpu_run(void *model, const float **colour)
{
    film_model *m = model;
    const float *made;
    *colour = NULL;
#ifdef FILM_TEST_TIMING                  /* the graphics device gives up at the so-many-th piece of work */
    static int runs;
    const char *e = getenv("FILM_FAIL_AT");
    if (e && ++runs >= atoi(e))
        return NULL;
#endif
    if (!m->backend)
        return NULL;
#if HOST_PHONE
    if (!host_gpu_take())
        return NULL;
#endif
    made = film_dispatch(m);
#if HOST_PHONE
    host_gpu_give();
#endif
    if (made && m->full)
        *colour = made+16*(size_t)m->w*(size_t)m->h;
    return made;
}
#endif
