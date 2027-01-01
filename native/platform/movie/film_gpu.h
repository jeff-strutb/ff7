/* The nets that draw a film's picture anew. Input and output are host-visible buffers owned by the model, valid until
 * film_gpu_free. Inference is synchronous.
 *
 * FILM_FULL is the one that restores: it is given five pictures (window.c) and has three more stages, which draw at twice
 * and at four times the picture's size. FILM_LIGHT is a smaller one, for a machine that does not keep up with the other.
 *
 * A model's file begins with FF7Y and the channels of a layer, or, for the full net, with FF7R and the channels of a
 * layer at the picture's size, at twice and at four times that. Then come the layers' weights as film_layer has them. */
#ifndef FF7_FILM_GPU_H
#define FF7_FILM_GPU_H
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { FILM_NONE, FILM_LIGHT, FILM_FULL };
/* The layers in the file's order. The first seven are at the picture's size, and FILM_SOFT's 24 numbers for a point are
 * a picture already, a soft one: the light of 16 dots, and blue and red for 2 x 2 of them, beside the picture's own. What
 * FILM_UP says goes to twice the size, to MID_1 and on; FILM_COLOUR adds to the colour there. FILM_DOWN's goes to four
 * times the size, to TOP_1 and on, and TOP_3 adds to the light. */
enum { FILM_SOFT = 6, FILM_UP, FILM_MID_1, FILM_MID_2, FILM_DOWN, FILM_COLOUR, FILM_TOP_1, FILM_TOP_2, FILM_TOP_3, FILM_ALL };
typedef struct film_shape { unsigned width, mid, top, inputs; } film_shape;      /* mid, top: 0 in the light net */
typedef struct film_part { unsigned side, in, out; } film_part;                  /* weights [side][side][in][out], then [out] */

static inline int film_layers(const film_shape *s) { return s->mid ? FILM_ALL : FILM_SOFT + 1; }
static inline film_part film_layer(const film_shape *s, int n)
{
    const unsigned w = s->width, m = s->mid, t = s->top;
    const film_part after[] = { {1,w,m}, {3,m+3,m}, {3,m,m}, {1,m,t}, {3,m,2}, {3,t+1,t}, {3,t,t}, {3,t,1} };
    if (n <= FILM_SOFT)
        return (film_part){3, n ? w : s->inputs, n == FILM_SOFT ? 24 : w};
    return after[n - FILM_UP];
}
static inline const unsigned char *film_builtin(int quality, size_t *size)
{
#ifdef FF7_FILM_EMBED
    extern const unsigned char ff7_film_light[], ff7_film_light_end[], ff7_film_full[], ff7_film_full_end[];
    if (quality == FILM_LIGHT || quality == FILM_FULL) {
        const unsigned char *start = quality == FILM_LIGHT ? ff7_film_light : ff7_film_full;
        *size = (uintptr_t)(quality == FILM_LIGHT ? ff7_film_light_end : ff7_film_full_end) - (uintptr_t)start;
        return start;
    }
#endif
    (void)quality;
    *size = 0;
    return NULL;
}
/* Where a model's numbers begin; 0: it is none. */
static inline size_t film_head(const unsigned char *data, size_t size, film_shape *s)
{
    size_t at, need;
    int n;
    memset(s, 0, sizeof *s);
    if (size >= 8 && !memcmp(data, "FF7Y", 4)) {
        memcpy(&s->width, data + 4, 4);
        s->inputs = 4;
        at = 8;
    } else if (size >= 16 && !memcmp(data, "FF7R", 4)) {
        memcpy(&s->width, data + 4, 12);
        s->inputs = 20;
        at = 16;
        if (!s->mid || s->mid > 64 || s->mid % 4 || !s->top || s->top > 64 || s->top % 4)
            return 0;
    } else {
        return 0;
    }
    if (!s->width || s->width > 192 || s->width % 8)
        return 0;
    for (need = at, n = 0; n < film_layers(s); n++) {
        film_part l = film_layer(s, n);
        need += (size_t)(l.side * l.side * l.in + 1) * l.out * sizeof(float);
    }
    return size == need ? at : 0;
}
/* quality: which net it must be; 0: any. path: 0 for the one in the program */
void *film_gpu_new(const char *path, int w, int h, int quality, float **input);
void *film_gpu_instance(void *model, float **input);
/* The light net's 24 numbers for each point, as FILM_SOFT's above, and colour is 0. Or the full net's picture: the light
 * of each dot, and colour is the blue and red of 2 x 2 of them, in parts of white. 0: the graphics device failed */
const float *film_gpu_run(void *model, const float **colour);
void film_gpu_free(void *model);
/* the numbers that go in for a point */
unsigned film_gpu_inputs(const void *model);
#endif
