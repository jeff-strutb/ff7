/* The nets that draw a film's picture anew. Input and output are host-visible buffers owned by the model, valid until
 * film_gpu_free. Inference is synchronous.
 *
 * FILM_FULL is the one that restores: Real-ESRGAN's realesr-general-x4v3 (tools/films/pack.py), many layers at the
 * picture's size. FILM_LIGHT is a smaller one, for a machine that does not keep up with the other.
 *
 * A model's file begins with FF7Y and the channels of a layer, or, for the full net, with FF7E, the channels of a layer
 * and how many layers there are. Then come the layers' weights as film_layer has them. */
#ifndef FF7_FILM_GPU_H
#define FF7_FILM_GPU_H
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { FILM_NONE, FILM_LIGHT, FILM_FULL };
enum { FILM_INPUTS = 4, FILM_LIGHT_LAYERS = 7, FILM_ALL = 40 };       /* numbers that go in for a point; layers at most */
typedef struct film_shape { unsigned width, layers, full; } film_shape;
/* A layer of 3 x 3 points: weights [3][3][in][out], then [out] to add, then with slopes [out] more: what is below nothing
 * is multiplied by its channel's. The full net's last layer has none, and the light net's do without. */
typedef struct film_part { unsigned in, out, slopes; } film_part;

/* The light net gets a point's light as it was and cleaned, and its blue and red. Its last layer's 24 numbers are the light
 * of 16 dots, and blue and red for 2 x 2 of them, beside the picture's own. The full one gets red, green, blue and one that it
 * has no use for. Its last layer's 48 numbers are 16 dots' red, then green, then blue, beside the point's own. */
static inline film_part film_layer(const film_shape *s, unsigned n)
{
    const unsigned last = n + 1 == s->layers;
    return (film_part){n ? s->width : s->full ? 3 : FILM_INPUTS, !last ? s->width : s->full ? 48 : 24, s->full && !last};
}
static inline size_t film_numbers(film_part l) { return (size_t)(9 * l.in + 1 + l.slopes) * l.out; }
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
    memset(s, 0, sizeof *s);
    if (size >= 8 && !memcmp(data, "FF7Y", 4)) {
        memcpy(&s->width, data + 4, 4);
        s->layers = FILM_LIGHT_LAYERS;
        at = 8;
    } else if (size >= 12 && !memcmp(data, "FF7E", 4)) {
        memcpy(&s->width, data + 4, 8);
        s->full = 1;
        at = 12;
    } else {
        return 0;
    }
    if (!s->width || s->width > 192 || s->width % 8 || s->layers < 2 || s->layers > FILM_ALL)
        return 0;
    need = at;
    for (unsigned n = 0; n < s->layers; n++)
        need += film_numbers(film_layer(s, n)) * sizeof(float);
    return size == need ? at : 0;
}
/* quality: which net it must be; 0: any. path: 0 for the one in the program */
void *film_gpu_new(const char *path, int w, int h, int quality, float **input);
void *film_gpu_instance(void *model, float **input);
/* The light net's 24 numbers for each point, and colour is 0. Or the full net's picture: the light of each dot, and colour
 * is the blue and red of 2 x 2 of them, in parts of white. 0: the graphics device failed */
const float *film_gpu_run(void *model, const float **colour);
void film_gpu_free(void *model);
int film_gpu_full(const void *model);            /* whether it is the full net */
#endif
