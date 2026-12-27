/* grain.c: the grain of film, for pictures drawn larger than they are on the disc. They are too smooth, and look
 * smudged without it. It is the same grain as the FF6 port's, and as strong.
 *
 * A colour film has three layers, one for each colour, and in each the picture is made of small round clouds of dye.
 * They lie by chance, are of many sizes, and overlap. So their grain is not a dot here and there that is off, but soft
 * clumps of uneven size, and it is another one in each colour. Here a square of such a film is made, cloud by cloud,
 * for each of the three layers. It goes on over its edges. The renderers lay it over the picture (render/rdr.h). */
#include <math.h>
#include <string.h>

#include "grain.h"

/* Of each layer (red, green, blue): how large its middling cloud is, in texels from the middle to the edge. The
 * blue layer has the coarsest grain and the green the finest. */
static const float middling[3] = { 2.5f, 2.3f, 3.1f };
static const float deep = 2.5f;                  /* so many clouds lie over each place, on the average */
enum { FILM_PICTURES = 24 };                     /* a second, as in a cinema, whatever is on the film */

static uint32_t chance_state;
static float chance(void)                        /* 0 to 1 */
{
    chance_state ^= chance_state << 13;
    chance_state ^= chance_state >> 17;
    chance_state ^= chance_state << 5;
    return (float)(chance_state >> 8) / 16777216.0f;
}

/* A cloud is thickest in its middle and has no hard edge. */
static void lay_cloud(float *film, float x, float y, float radius)
{
    int left = (int)floorf(x - radius), right = (int)ceilf(x + radius);
    int top = (int)floorf(y - radius), bottom = (int)ceilf(y + radius), row, column;
    for (row = top; row <= bottom; row++)
        for (column = left; column <= right; column++) {
            float dx = (float)column - x, dy = (float)row - y;
            float in = 1.0f - (dx * dx + dy * dy) / (radius * radius);
            if (in > 0.0f)
                film[(row & (GRAIN_TILE - 1)) * GRAIN_TILE + (column & (GRAIN_TILE - 1))] += in * in;
        }
}

/* The red, green and blue of a texel are the three layers: 128 is their average, and 40 more or less is as far as
 * they are from it on the average. */
void grain_make(uint8_t *rgba)
{
    static float film[GRAIN_TILE * GRAIN_TILE];
    enum { ALL = GRAIN_TILE * GRAIN_TILE };
    int layer, n;
    chance_state = 0x2F6E2B1u;
    for (layer = 0; layer < 3; layer++) {
        int clouds = (int)(deep * (float)ALL / (3.14159f * middling[layer] * middling[layer]));
        double sum = 0.0, squares = 0.0;
        float average, spread;
        memset(film, 0, sizeof film);
        for (n = 0; n < clouds; n++) {
            float x = chance() * GRAIN_TILE, y = chance() * GRAIN_TILE, size = chance();
            size += chance();
            size += chance() - 1.5f;             /* most near 0, few near 1.5 either way */
            lay_cloud(film, x, y, middling[layer] * expf(0.8f * size));
        }
        for (n = 0; n < ALL; n++) {
            sum += film[n];
            squares += (double)film[n] * film[n];
        }
        average = (float)(sum / ALL);
        spread = sqrtf((float)(squares / ALL) - average * average);
        for (n = 0; n < ALL; n++) {
            float value = 128.5f + 40.0f * (film[n] - average) / spread;
            rgba[n * 4 + layer] = (uint8_t)(value < 0.0f ? 0.0f : value > 255.0f ? 255.0f : value);
            rgba[n * 4 + 3] = 255;
        }
    }
}

void grain_places(double seconds, float at[4])
{
    uint32_t number = (uint32_t)(seconds * FILM_PICTURES), n;
    for (n = 0; n < 4; n++) {
        uint32_t v = (number * 4 + n + 1) * 2654435761u;
        v = (v ^ v >> 15) * 2246822519u;
        at[n] = (float)((v ^ v >> 13) >> 8) / 16777216.0f * GRAIN_TILE;
    }
}
