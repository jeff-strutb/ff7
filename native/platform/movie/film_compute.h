/* What the HLSL and SPIR-V backends share: a net's layers cut into pieces of work (shaders/film.hlsl says how each
 * is done). Shape templates hold only weights. Allocate scratch buffers for the open decoder, not all three
 * possible sizes at game startup. */
#ifndef FF7_FILM_COMPUTE_H
#define FF7_FILM_COMPUTE_H
#include "film_gpu.h"
#include "../host/host.h"
#include <math.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* FILM_T, FILM_U: a strip's numbers before and after the products */
enum { FILM_X, FILM_SKIP, FILM_A, FILM_B, FILM_Y, FILM_WEIGHTS, FILM_T, FILM_U, FILM_BUFFERS };
enum { FILM_TRANSFORM, FILM_MULTIPLY, FILM_GATHER, FILM_FINISH, FILM_PASSES };
static const char *const film_entry[FILM_PASSES] = {"transform","multiply","gather","finish"};
enum { FILM_AS_IS, FILM_RELU, FILM_ADDED, FILM_SLOPES };       /* what becomes of a layer's sums */
enum { FILM_BATCHES = 24 };              /* a graphics device that also draws the game gets a picture in so many parts at most */
#ifndef FILM_TILES
#define FILM_TILES 1120                  /* tiles of 4 x 4 points and 96 channels in a strip, at most: whole rows of them */
#endif
typedef struct film_step {               /* the shader's Layer */
    uint32_t w, h, inputs, outputs, weights, bias, how, first, tiles;
    uint32_t spare[3];                   /* Direct3D takes whole sixteens of bytes */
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
    unsigned full;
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
        n[0] = (s->w+7)/8;
        n[1] = (s->h+7)/8;
    }
}

static int film_allocate(film_model *m);
static void film_release(film_model *m);
static const float *film_dispatch(film_model *m);

/* The game's thread and the backdrops' (gfx/backdrop.c) make and drop tables: a film's own decoder has its weights
 * uploaded. */
static film_table *film_builtin_table[2];
static atomic_flag film_tables_busy = ATOMIC_FLAG_INIT;
static void film_tables_take(void)
{
    while (atomic_flag_test_and_set_explicit(&film_tables_busy,memory_order_acquire))
        host_sleep_ms(1);
}
static void film_tables_give(void) { atomic_flag_clear_explicit(&film_tables_busy,memory_order_release); }

static void film_table_drop(film_table *t)
{
    film_tables_take();
    if (t && !--t->users) {
        for (int i=0; i<2; i++)
            if (film_builtin_table[i] == t)
                film_builtin_table[i] = NULL;
        free(t->data);
        free(t);
    }
    film_tables_give();
}

/* For each layer its kernels [3][3][in][out] to G w G' in fours: [36][out][in][4 of in][4 of out], its biases, and its
 * slopes if it has any. Channels that do not fill four are filled up with nothing. */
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
    for (unsigned layer=0; layer<net->layers; layer++) {
        film_part l = film_layer(net,layer);
        unsigned ci = (l.in+3)/4*4, co = (l.out+3)/4*4;
        t->at[layer] = (unsigned)(at/4);
        at += (size_t)36*ci*co;
        t->bias[layer] = (unsigned)(at/4);
        at += (1+l.slopes)*co;
    }
    t->bytes = at*sizeof(float);
    if (!(t->data = calloc(1,t->bytes))) {
        free(t);
        return NULL;
    }
    for (unsigned layer=0; layer<net->layers; layer++) {
        film_part l = film_layer(net,layer);
        unsigned ci = (l.in+3)/4*4, co = (l.out+3)/4*4;
        for (unsigned f=0; f<36; f++) {
            float *to = t->data+4*(size_t)t->at[layer]+(size_t)f*ci*co, share[9];
            for (unsigned k=0; k<9; k++)
                share[k] = (float)(g[f/6][k/3]*g[f%6][k%3]);
            for (unsigned o=0; o<l.out; o++)
                for (unsigned i=0; i<l.in; i++) {
                    float sum = 0;
                    for (unsigned k=0; k<9; k++)
                        sum += share[k]*from[(k*l.in+i)*l.out+o];
                    to[(o/4*ci+i)*4+o%4] = sum;
                }
        }
        const float *rest = from+(size_t)9*l.in*l.out;
        float *to = t->data+4*(size_t)t->bias[layer];
        memcpy(to,rest,l.out*sizeof(float));
        if (l.slopes)
            memcpy(to+co,rest+l.out,l.out*sizeof(float));
        from += film_numbers(l);
    }
    return t;
}

/* ---- the plan: every piece of work for a picture ---- */
static void film_add(film_model *m, int pass, int batch, int src, int added, int dst, film_step s)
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
    m->works[m->count++] = (film_work){pass,batch,{(unsigned)src,FILM_WEIGHTS,(unsigned)added,(unsigned)dst},s};
    m->batches = batch+1;
}

/* added: what it is added to */
static void film_conv(film_model *m, int batch, unsigned layer, int src, int dst, int added, int how)
{
    film_part l = film_layer(&m->table->net,layer);
    unsigned ci = (l.in+3)/4, co = (l.out+3)/4, across = (unsigned)m->w/4, down = (unsigned)m->h/4;
    unsigned most = FILM_TILES*24/(across*(ci>co ? ci : co)), rows = most ? most : 1;
    for (unsigned k=0; k<down; k+=rows) {
        unsigned n = down-k < rows ? down-k : rows;
        film_step s = {(uint32_t)m->w,(uint32_t)m->h,ci,co,m->table->at[layer],m->table->bias[layer],(uint32_t)how,k,across*n,{0}};
        size_t t_bytes = 36*(size_t)s.tiles*ci*16, u_bytes = 36*(size_t)s.tiles*co*16;
        m->bytes[FILM_T] = t_bytes > m->bytes[FILM_T] ? t_bytes : m->bytes[FILM_T];
        m->bytes[FILM_U] = u_bytes > m->bytes[FILM_U] ? u_bytes : m->bytes[FILM_U];
        film_add(m,FILM_TRANSFORM,batch,src,FILM_X,FILM_T,s);
        film_add(m,FILM_MULTIPLY,batch,FILM_T,FILM_X,FILM_U,s);
        film_add(m,FILM_GATHER,batch,FILM_U,added,dst,s);
    }
}

static int film_plan(film_model *m)
{
    const film_shape *net = &m->table->net;
    const size_t dots = (size_t)m->w*(size_t)m->h, point = sizeof(float);
    const unsigned last = net->layers-1;
    m->full = net->full;
    m->bytes[FILM_WEIGHTS] = m->table->bytes;
    m->bytes[FILM_X] = dots*FILM_INPUTS*point;
    m->bytes[FILM_A] = m->bytes[FILM_B] = dots*net->width*point;
    m->bytes[FILM_Y] = dots*24*point;    /* 24 numbers a point, or 16 dots' light and 4 dots' colour: as many */
    if (!net->full) {
        m->bytes[FILM_SKIP] = m->bytes[FILM_A];
        for (unsigned i=0; i<=last; i++)
            film_conv(m,(int)i,i,!i ? FILM_X : i==1 ? FILM_SKIP : i%2 ? FILM_B : FILM_A,
                      !i ? FILM_SKIP : i==last ? FILM_Y : i%2 ? FILM_A : FILM_B,i==last-1 ? FILM_SKIP : FILM_X,
                      !i || i==last ? FILM_AS_IS : i==last-1 ? FILM_ADDED : FILM_RELU);
        return m->count && m->batches <= FILM_BATCHES;
    }
    for (unsigned i=0; i<=last; i++)     /* two layers to a batch; the last one's 48 numbers fit where 64 did */
        film_conv(m,(int)(i/2),i,!i ? FILM_X : i%2 ? FILM_A : FILM_B,i%2 ? FILM_B : FILM_A,FILM_X,i==last ? FILM_AS_IS : FILM_SLOPES);
    film_add(m,FILM_FINISH,(int)(last/2),last%2 ? FILM_B : FILM_A,FILM_X,FILM_Y,
             (film_step){(uint32_t)m->w,(uint32_t)m->h,12,0,0,0,0,0,0,{0}});
    return m->count && net->width >= 48 && m->batches <= FILM_BATCHES;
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

int film_gpu_full(const void *model) { return (int)((const film_model *)model)->full; }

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
    if (!head || (quality && quality != (net.full ? FILM_FULL : FILM_LIGHT))) {
        free(owned);
        return NULL;
    }
    film_model *m = calloc(1,sizeof *m);
    if (m) {
        film_table **shared = path ? NULL : &film_builtin_table[net.full];
        film_tables_take();
        if (shared && *shared) {
            m->table = *shared;
            m->table->users++;
        } else {
            m->table = film_table_new((const float *)(data+head),&net);
            if (shared)
                *shared = m->table;
        }
        film_tables_give();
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
