/* opening.c: the picture behind the names of the opening.
 *
 * native/pictures/opening.ff7p is the game's own picture of 640 x 480, 3.6 times as sharp. It lies in the same place, and
 * like the game's it covers a wide or tall window. It is locked, and the game's own picture is the key (sealed.h): with
 * another one, that is shown. */
#include <stdlib.h>

#include "check.h"
#include "dev.h"
#include "jpeg.h"
#include "opening.h"
#include "os.h"
#include "sealed.h"
#include "../render/rdr.h"

extern const unsigned char ff7_opening[], ff7_opening_end[];

static uint8_t *s_px;                            /* the picture, w x h */
static int s_w, s_h, s_failed, s_due;
static uint32_t s_rdr;
static int s_halved;                             /* how many times the one that is drawn is halved */

int opening_load(void)
{
    if (!s_px && !s_failed) {
        uint8_t key[32], *file = NULL;
        size_t n = 0;
        if (opening_key(key))
            file = sealed_open(ff7_opening, (size_t)(ff7_opening_end - ff7_opening), key, &n);
        if (file)
            s_px = jpeg_read(file, n, &s_w, &s_h);
        free(file);
        s_failed = !s_px;
        if (s_failed)
            ff7_log("opening: the sharper picture does not open with this copy of the game\n");
    }
    return s_px != NULL;
}

int opening_due(void)
{
    return s_due = opening_load();
}

/* half as large each way, each texel the middle of four */
static uint8_t *half(const uint8_t *px, int w, int h)
{
    uint8_t *out = malloc((size_t)(w / 2) * (size_t)(h / 2) * 4), *o = out;
    int x, y, k;
    for (y = 0; out && y < h / 2; y++)
        for (x = 0; x < w / 2; x++)
            for (k = 0; k < 4; k++) {
                const uint8_t *p = px + ((size_t)y * 2 * (size_t)w + (size_t)x * 2) * 4 + k;
                *o++ = (uint8_t)((p[0] + p[4] + p[w * 4] + p[w * 4 + 4] + 2) / 4);
            }
    return out;
}

void opening_draw(void)
{
    const float larger = gfx_larger(640, 480), x = 320 * larger, y = 240 * larger;
    int w = 0, h = 0, halved = 0, i;
    float across;
    if (!s_due)
        return;
    s_due = 0;
    rdr_target(&w, &h);
    across = 640 * larger * (float)w / (gfx_view.x1 - gfx_view.x0);      /* the window's pixels it goes over */
    while (halved < 3 && (float)(s_w >> (halved + 1)) >= across * 0.85f)
        halved++;                                /* a small window would skip texels, and the picture flicker */
    if (!s_rdr || halved != s_halved) {
        uint8_t *px = s_px, *to;
        int pw = s_w, ph = s_h;
        for (i = 0; i < halved && (to = half(px, pw, ph)) != NULL; i++) {
            if (px != s_px)
                free(px);
            px = to;
            pw /= 2;
            ph /= 2;
        }
        gfx_picture_free(s_rdr);
        s_rdr = rdr_texture(0, px, pw, ph);
        check_texture(s_rdr, px, pw, ph);
        s_halved = halved;
        if (px != s_px)
            free(px);
    }
    gfx_picture(s_rdr, 320 - x, 240 - y, 320 + x, 240 + y, 1, 1);
}

void opening_free(void)
{
    gfx_picture_free(s_rdr);
    s_rdr = 0;
    free(s_px);
    s_px = NULL;
    s_due = s_failed = 0;
}
