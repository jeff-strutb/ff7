/* player.c: the game's own code draws a film's picture, for judge.py. */
#include <stdarg.h>
#include <stdlib.h>

#include "film.h"
#include "sharp.h"

enum { NEAR = 2 * SHARP_AHEAD + 1 };
static sharp *net;
static uint8_t *raw[NEAR];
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
    for (int n = 0; n < NEAR; n++) {
        free(raw[n]);
        raw[n] = 0;
    }
}

/* models: a directory with full.ff7r and light.ff7y, as the game takes it; quality: 2 is the full net, 1 the light one */
int player_open(const char *models, const char *file, int w, int h, int quality)
{
    setenv("FF7_FILM_AUTO", models, 1);
    mdec_init();
    if (!sharp_select(quality) || !(net = sharp_new(file, w, h, 15)))
        return 0;
    width = w;
    height = h;
    for (int n = 0; n < NEAR; n++)
        raw[n] = malloc((size_t)(w * h * 4));
    return 1;
}

/* the codes of the picture and of those round it; no size: it is not there */
int player_picture(int number, const uint8_t *const *codes, const size_t *sizes, uint8_t *out)
{
    sharp_seen near[NEAR];
    for (int n = 0; n < NEAR; n++) {
        near[n] = (sharp_seen){ 0, 0 };
        if (sizes[n] && mdec_picture(codes[n], sizes[n], width, height, raw[n]))
            near[n] = (sharp_seen){ raw[n], codes[n][4] | codes[n][5] << 8 };
    }
    sharp_picture(net, near + SHARP_AHEAD, number, number, out);
    return !sharp_failed(net);
}
