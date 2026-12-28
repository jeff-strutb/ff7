/* Cinematic model. Input and output are host-visible buffers
 * owned by the model, valid until film_gpu_free. Inference is synchronous. */
#ifndef FF7_FILM_GPU_H
#define FF7_FILM_GPU_H
#include <stddef.h>
#include <stdint.h>
static inline const unsigned char *film_builtin(unsigned width, size_t *size)
{
#ifdef FF7_FILM_EMBED
    extern const unsigned char ff7_medium[], ff7_medium_end[], ff7_high[], ff7_high_end[];
    if (width == 96 || width == 160) {
        const unsigned char *start = width == 96 ? ff7_medium : ff7_high;
        *size = (uintptr_t)(width == 96 ? ff7_medium_end : ff7_high_end) - (uintptr_t)start;
        return start;
    }
#endif
    *size = 0;
    return NULL;
}
void *film_gpu_new(const char *path, int w, int h, unsigned expected, float **input);
void *film_gpu_instance(void *model, float **input);
const float *film_gpu_run(void *model);
void film_gpu_free(void *model);
#endif
