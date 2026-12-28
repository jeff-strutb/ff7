/* letters.c: lettering that a sheet holds as shades of grey, enlarged with smooth edges.
 *
 * The shade of a texel is how much of it the letter covers. That is read between the texels with a cubic curve, which
 * bends round corners and leans with slanted strokes, and the way from none to all is then made as short as one or two
 * of the new texels: smooth, and not blurred. */
#include <math.h>
#include <stdlib.h>

#include "letters.h"

/* Mitchell and Netravali's curve: neither steps nor rings */
static float curve(float x)
{
    x = fabsf(x);
    if (x < 1)
        return (7 * x * x * x - 12 * x * x + 16 / 3.0f) / 6;
    if (x < 2)
        return (-7 / 3.0f * x * x * x + 12 * x * x - 20 * x + 32 / 3.0f) / 6;
    return 0;
}

int letters_larger(uint8_t *out, const uint8_t *cover, int w, int h, int times)
{
    const int W = w * times;
    const float steep = times < 2 ? 1 : 1 + 0.25f * (float)(times - 1);      /* how much shorter the way is */
    float at[LETTERS_MOST][4], *rows = malloc((size_t)W * (size_t)h * sizeof *rows);
    int x, y, i, k;

    if (!rows)
        return 0;
    for (k = 0; k < times; k++) {                /* the four texels around each place between two */
        const float f = ((float)k + 0.5f) / (float)times - 0.5f;
        for (i = 0; i < 4; i++)
            at[k][i] = curve(f - (float)(i - (f < 0 ? 2 : 1)));
    }
#define FIRST(k) (2 * (k) + 1 < times ? -2 : -1)
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++)
            for (k = 0; k < times; k++) {
                float s = 0;
                for (i = 0; i < 4; i++) {
                    const int from = x + FIRST(k) + i;
                    if (from >= 0 && from < w)
                        s += at[k][i] * (float)cover[y * w + from];
                }
                rows[(size_t)y * (size_t)W + (size_t)(x * times + k)] = s;
            }
    for (y = 0; y < h; y++)
        for (k = 0; k < times; k++, out += W) {
            const float *r[4];
            for (i = 0; i < 4; i++) {
                const int from = y + FIRST(k) + i;
                r[i] = from >= 0 && from < h ? rows + (size_t)from * (size_t)W : NULL;
            }
            for (x = 0; x < W; x++) {
                float s = 0;
                for (i = 0; i < 4; i++)
                    if (r[i])
                        s += at[k][i] * r[i][x];
                s = (s - LETTERS_EDGE) * steep + LETTERS_EDGE;
                out[x] = (uint8_t)(s <= 0 ? 0 : s >= 255 ? 255 : s + 0.5f);
            }
        }
#undef FIRST
    free(rows);
    return 1;
}
