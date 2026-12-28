/* What the HLSL and SPIR-V backends share: the net's seven layers cut into steps (shaders/film.hlsl says how a layer
 * is made). Shape templates hold only weights. Allocate scratch buffers for the open decoder, not all three
 * possible sizes at game startup. */
#ifndef FF7_FILM_COMPUTE_H
#define FF7_FILM_COMPUTE_H
#include "film_gpu.h"
#include "../host/host.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* FILM_T, FILM_U: a strip's numbers before and after the products */
enum { FILM_X, FILM_SKIP, FILM_A, FILM_B, FILM_Y, FILM_WEIGHTS, FILM_T, FILM_U, FILM_BUFFERS };
enum { FILM_LAYERS = 7, FILM_PASSES = 3, FILM_STRIPS = 32 };
#ifndef FILM_TILES
#define FILM_TILES 1120                  /* tiles of 4 x 4 points in a strip, at most: whole rows of 80 or 160 */
#endif
static const unsigned film_from[] = {FILM_X,FILM_SKIP,FILM_A,FILM_B,FILM_A,FILM_B,FILM_A};
static const unsigned film_to[] = {FILM_SKIP,FILM_A,FILM_B,FILM_A,FILM_B,FILM_A,FILM_Y};
static const char *const film_entry[FILM_PASSES] = {"transform","multiply","gather"};
typedef struct film_step {               /* the shader's Layer */
    uint32_t w, h, inputs, outputs, weights, bias, layer, first, tiles, pad[3];
} film_step;
typedef struct film_table {              /* a width's weights as the shader wants them, for every shape */
    int users;
    unsigned width;
    size_t bytes;
    float *data;
    unsigned at[FILM_LAYERS], bias[FILM_LAYERS];
} film_table;
typedef struct film_model {
    film_step steps[FILM_LAYERS][FILM_STRIPS];
    int strips;
    size_t bytes[FILM_BUFFERS];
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

/* what a pass of a layer reads and writes */
static inline void film_slots(int layer, int pass, unsigned slot[4])
{
    slot[0] = pass == 0 ? film_from[layer] : pass == 1 ? FILM_T : FILM_U;
    slot[1] = FILM_WEIGHTS;
    slot[2] = layer == 5 && pass == 2 ? FILM_SKIP : FILM_X;
    slot[3] = pass == 0 ? FILM_T : pass == 1 ? FILM_U : film_to[layer];
}

static inline void film_groups(const film_step *s, int pass, unsigned n[3])
{
    n[0] = pass == 0 ? (s->inputs+7)/8 : pass == 1 ? (s->tiles+63)/64 : (s->outputs+7)/8;
    n[1] = pass == 1 ? (s->outputs+7)/8 : (s->tiles+7)/8;
    n[2] = pass == 1 ? 36 : 1;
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

/* Seven pairs of kernels [3][3][in][out] and biases, to G w G' in fours: [36][out][in][4 of in][4 of out]. */
static film_table *film_table_new(const float *from, unsigned width)
{
    const double q = sqrt(2.0);
    const double g[6][3] = {{1,0,0},{-2./3,-q/3,-1./3},{-2./3,q/3,-1./3},{1./6,q/6,1./3},{1./6,-q/6,1./3},{0,0,1}};
    film_table *t = calloc(1,sizeof *t);
    if (!t)
        return NULL;
    t->users = 1;
    t->width = width;
    t->bytes = (36*width*(4+5*width+24) + 6*width+24) * sizeof(float);
    if (!(t->data = calloc(1,t->bytes))) {
        free(t);
        return NULL;
    }
    unsigned at = 0;
    for (int layer=0; layer<FILM_LAYERS; layer++) {
        unsigned ci = layer ? width : 4, co = layer==FILM_LAYERS-1 ? 24 : width;
        t->at[layer] = at/4;
        for (int f=0; f<36; f++) {
            float share[9];
            for (int k=0; k<9; k++)
                share[k] = (float)(g[f/6][k/3]*g[f%6][k%3]);
            for (unsigned o=0; o<co; o+=4)
                for (unsigned i=0; i<ci; i++)
                    for (int n=0; n<4; n++) {
                        float sum = 0;
                        for (int k=0; k<9; k++)
                            sum += share[k]*from[(k*ci+i)*co+o+n];
                        t->data[at+(o/4*ci+i)*4+n] = sum;
                    }
            at += ci*co;
        }
        t->bias[layer] = at/4;
        memcpy(t->data+at,from+9*ci*co,co*sizeof(float));
        at += co;
        from += 9*ci*co+co;
    }
    return t;
}

void film_gpu_free(void *model)
{
    film_model *m = model;
    if (m) {
        if (m->backend)
            film_release(m);
        film_table_drop(m->table);
        free(m);
    }
}

void *film_gpu_instance(void *model, float **input)
{
    film_model *m = malloc(sizeof *m);
    if (!m)
        return NULL;
    *m = *(film_model *)model;
    m->table = NULL;
    m->backend = NULL;
    if (!film_allocate(m)) {
        film_gpu_free(m);
        return NULL;
    }
    m->weights = NULL; /* uploaded, independent of template lifetime */
    *input = m->input;
    return m;
}

void *film_gpu_new(const char *path, int w, int h, unsigned expected, float **input)
{
    size_t size;
    const unsigned char *data = film_builtin(expected, &size);
    unsigned char *owned = NULL;
    *input = NULL;
    if (w <= 0 || h <= 0 || w%64 || w > 640 || h > 224)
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
    unsigned width = 0;
    if (size >= 8 && !memcmp(data,"FF7Y",4))
        memcpy(&width,data+4,4);
    if ((expected && width != expected) || (width != 96 && width != 160)) {
        free(owned);
        return NULL;
    }
    film_model *m = NULL;
    if (size == (9*width*(4+5*width+24) + 6*width+24)*sizeof(float)+8 && (m = calloc(1,sizeof *m)) != NULL) {
        film_table **shared = path ? NULL : &film_builtin_table[width==160];
        if (shared && *shared) {
            m->table = *shared;
            m->table->users++;
        } else {
            m->table = film_table_new((const float *)(data+8),width);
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
    int across = w/4, down = h/4, rows = FILM_TILES/across;
    m->strips = (down+rows-1)/rows;
    for (unsigned i=0; i<FILM_LAYERS; i++)
        for (int k=0; k<m->strips; k++) {
            int left = down-k*rows;
            m->steps[i][k] = (film_step){w,h,(i ? width : 4)/4,(i==FILM_LAYERS-1 ? 24 : width)/4,
                m->table->at[i],m->table->bias[i],i,k*rows,across*(left<rows ? left : rows),{0,0,0}};
        }
    m->bytes[FILM_WEIGHTS] = m->table->bytes;
    m->bytes[FILM_X] = w*h*4*sizeof(float);
    m->bytes[FILM_Y] = w*h*24*sizeof(float);
    m->bytes[FILM_A] = m->bytes[FILM_B] = m->bytes[FILM_SKIP] = w*h*width*sizeof(float);
    m->bytes[FILM_T] = m->bytes[FILM_U] = 36*(size_t)m->steps[0][0].tiles*width*sizeof(float);
    if (!expected) {
        void *instance = film_gpu_instance(m,input);
        film_gpu_free(m);
        return instance;
    }
    return m;
}

const float *film_gpu_run(void *model)
{
    film_model *m = model;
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
    const float *made = film_dispatch(m);
    host_gpu_give();
    return made;
#else
    return film_dispatch(m);
#endif
}
#endif
