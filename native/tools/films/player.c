/* player.c: the game's own code draws a film's picture, for judge.py. */
#include <stdarg.h>
#include <stdlib.h>

#include "film.h"
#include "sharp.h"

enum { NEAR = 5 };                               /* judge.py hands over the two before and after it as well */
static sharp *net;
static uint8_t *raw;
static int width, height;

void ff7_log(const char *fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    vfprintf(stderr, fmt, a);
    va_end(a);
}

void player_close(void)
{
    sharp_free(net);
    net = 0;
    sharp_shutdown();
    free(raw);
    raw = 0;
}

/* models: a directory with full.ff7e and light.ff7y, as the game takes it; quality: 2 is the full net, 1 the light one */
int player_open(const char *models, const char *file, int w, int h, int quality)
{
    setenv("FF7_FILM_AUTO", models, 1);
    mdec_init();
    if (!sharp_select(quality) || !(net = sharp_new(file, w, h, 15)))
        return 0;
    width = w;
    height = h;
    raw = malloc((size_t)(w * h * 4));
    return raw != 0;
}

/* the codes of the picture, which is the one in the middle */
int player_picture(int number, const uint8_t *const *codes, const size_t *sizes, uint8_t *out)
{
    const uint8_t *own = codes[NEAR / 2];
    if (!mdec_picture(own, sizes[NEAR / 2], width, height, raw))
        return 0;
    sharp_picture(net, &(sharp_seen){ raw, own[4] | own[5] << 8 }, number, number, out);
    return !sharp_failed(net);
}
