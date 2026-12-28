/* Optional two-picture filter. Keep the unmodified reconstruction so a trail
 * cannot propagate. Reject motion using the disc image before enhancement. */
#ifndef FF7_STEADY_H
#define FF7_STEADY_H
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static void steady_picture(uint8_t *history, int consecutive, int w, int h,
                           const uint8_t *src, uint8_t *out)
{
    size_t pixels = (size_t)w * h;
    uint8_t *delta = history + 4 * pixels, *last = delta + pixels;
    if (!consecutive) {
        memcpy(last, out, 64 * pixels);
    } else {
        for (size_t i = 0; i < pixels; i++) {
            int peak = 0;
            for (int c = 0; c < 3; c++) {
                int d = abs(src[4*i+c] - history[4*i+c]);
                if (d > peak) peak = d;
            }
            delta[i] = peak;
        }
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                int i = y*w+x, peak = 0;
                for (int j = y ? -1 : 0; j <= (y+1 < h); j++)
                    for (int k = x ? -1 : 0; k <= (x+1 < w); k++) {
                        int d = delta[i+j*w+k];
                        if (d > peak) peak = d;
                    }
                /* Half at <= 4, fading to zero at 16. Limit changes to
                 * four levels even if the net changes its mind at an edge. */
                int weight = peak <= 4 ? 4 : peak >= 16 ? 0 : (18-peak)/3;
                for (int row = 0; row < 4; row++) {
                    size_t at = 16u * (i + (3*y + row)*w);
                    for (int c = 0; c < 16; c++) {
                        int a = out[at+c], d = last[at+c] - a;
                        last[at+c] = a;
                        int shift = (abs(d)*weight + 3)/8;
                        if (shift > 4) shift = 4;
                        out[at+c] = a + (d < 0 ? -shift : shift);
                    }
                }
            }
    }
    memcpy(history, src, 4*pixels);
}
#endif
