/* dots.c: the fine texture of a film's picture, which the nets take for noise and wipe away.
 *
 * It is what the disc's picture has and the drawn one, made as small again, does not: plaster, rust, rough ground. But the
 * packing's faults are in that too, and they look far worse than a smooth wall, so most of it is thrown away:
 *   - the colour, which is coarse on the disc; only the light is taken
 *   - the steps between the packing's blocks of 8 x 8, each levelled over four points on either side
 *   - whatever is near an outline, or in a block that holds one: it is the ringing round that, and the net's is better
 *   - what is faint, as in smoke and the dark: it is single waves of the packing, and shows as stripes
 * Each point of the disc gets its own as one square, 4 x 4 points of the drawn picture. */
#include <math.h>
#include <stdlib.h>

#include "dots.h"
#include "sharp.h"

enum { TIMES = SHARP_TIMES, BLOCK = 8 };
static const float STRONG = 1.2f, MOST = 10;     /* the second in levels of light */
static const float FAINT = 1.5f, ROUGH = 3;      /* how far points are from the usual round them: nothing, and all of it */

/* 0 up to from, 1 from to on */
static float ramp(float v, float from, float to)
{
    v = (v - from) / (to - from);
    v = v < 0 ? 0 : v > 1 ? 1 : v;
    return v * v * (3 - 2 * v);
}

/* how much light and dark differ, for how light it is */
static float contrast(float high, float low) { return (high - low) / (high + 24); }

static float light_of(float r, float g, float b) { return 0.299f * r + 0.587f * g + 0.114f * b; }

/* the largest of each point and those within reach of it, along a line; from and to step points apart */
static void widest(const float *from, float *to, int count, int step, int reach, int sign)
{
    for (int i = 0; i < count; i++) {
        float most = sign * from[i * step];
        for (int k = i > reach ? i - reach : 0; k <= i + reach && k < count; k++)
            if (sign * from[k * step] > most)
                most = sign * from[k * step];
        to[i * step] = sign * most;
    }
}

static void spread(const float *from, float *to, float *between, int w, int h, int reach, int sign)
{
    for (int y = 0; y < h; y++)
        widest(from + y * w, between + y * w, w, 1, reach, sign);
    for (int x = 0; x < w; x++)
        widest(between + x, to + x, h, w, reach, sign);
}

/* the mean of the points within reach of each, both ways */
static void mean_of(const float *from, float *to, float *between, int w, int h, int reach)
{
    const float part = 1.0f / (float)(2 * reach + 1);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            float sum = 0;
            for (int i = x - reach; i <= x + reach; i++)
                sum += from[y * w + (i < 0 ? 0 : i >= w ? w - 1 : i)];
            between[y * w + x] = sum * part;
        }
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            float sum = 0;
            for (int j = y - reach; j <= y + reach; j++)
                sum += between[(j < 0 ? 0 : j >= h ? h - 1 : j) * w + x];
            to[y * w + x] = sum * part;
        }
}

/* how far the step from a point to the next, step further on, stands out from the steps before and after it */
static float stands_out(const float *p, int step)
{
    return 1.5f * (p[step] - p[0]) - 0.5f * (p[2 * step] - p[-step]);
}

/* Levels the steps between blocks along lines of count points, step apart; there are so many lines, next apart.
 * usual: room for a number a line */
static void level_steps(float *a, int count, int step, int lines, int next, float *usual)
{
    static const float share[BLOCK / 2] = { 0.5f, 0.34f, 0.2f, 0.08f };
    for (int at = BLOCK - 1; at + BLOCK < count; at += BLOCK) {
        for (int k = 0; k < lines; k++) {
            const float *p = a + k * next + at * step;
            usual[k] = 0;
            for (int i = 2; i <= 4; i++)
                usual[k] += (fabsf(stands_out(p - i * step, step)) + fabsf(stands_out(p + i * step, step))) / 6;
        }
        for (int k = 0; k < lines; k++) {
            float *p = a + k * next + at * step, d = stands_out(p, step), may = 0;
            for (int i = k - 2; i <= k + 2; i++)
                may += usual[i < 0 ? 0 : i >= lines ? lines - 1 : i] / 5;
            d = d > may ? d - may : d < -may ? d + may : 0;
            for (int i = 0; i < BLOCK / 2; i++) {
                p[-i * step] += share[i] * d;
                p[(i + 1) * step] -= share[i] * d;
            }
        }
    }
}

void dots_back(const uint8_t *disc, int w, int h, uint8_t *out)
{
    const size_t all = (size_t)w * (size_t)h, line = (size_t)w * TIMES * 4;
    float *room = malloc(all * 6 * sizeof *room);
    if (!room)
        return;                                  /* it is a picture without */
    float *low = room, *lost = low + all, *high = lost + all, *deep = high + all, *between = deep + all, *keep = between + all;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const uint8_t *from = out + (size_t)y * TIMES * line + (size_t)x * TIMES * 4, *d = disc + ((size_t)y * (size_t)w + (size_t)x) * 4;
            int sum[3] = { 0, 0, 0 };
            for (int k = 0; k < TIMES; k++)
                for (int i = 0; i < TIMES; i++)
                    for (int c = 0; c < 3; c++)
                        sum[c] += from[(size_t)k * line + (size_t)(i * 4 + c)];
            low[y * w + x] = light_of((float)sum[0], (float)sum[1], (float)sum[2]) / (TIMES * TIMES);
            lost[y * w + x] = light_of(d[0], d[1], d[2]) - low[y * w + x];
        }
    mean_of(lost, high, between, w, h, 1);
    mean_of(lost, deep, between, w, h, 3);
    for (size_t i = 0; i < all; i++)
        lost[i] -= 0.5f * (high[i] + deep[i]);
    level_steps(lost, h, w, w, 1, between);
    level_steps(lost, w, 1, h, w, between);
    /* keep: how much of each point's there is to be. First, how far it is from outlines */
    spread(low, high, between, w, h, 2, 1);
    spread(low, deep, between, w, h, 2, -1);
    for (size_t i = 0; i < all; i++)
        keep[i] = 1 - ramp(contrast(high[i], deep[i]), 0.22f, 0.5f);
    for (int y = 0; y + BLOCK <= h; y += BLOCK)
        for (int x = 0; x + BLOCK <= w; x += BLOCK) {
            float most = 0, least = 255;
            for (int j = y; j < y + BLOCK; j++)
                for (int i = x; i < x + BLOCK; i++) {
                    most = low[j * w + i] > most ? low[j * w + i] : most;
                    least = low[j * w + i] < least ? low[j * w + i] : least;
                }
            const float part = 1 - ramp(contrast(most, least), 0.45f, 0.75f);
            for (int j = y; j < y + BLOCK; j++)
                for (int i = x; i < x + BLOCK; i++)
                    keep[j * w + i] *= part;
        }
    mean_of(keep, high, between, w, h, 2);
    for (size_t i = 0; i < all; i++) {
        lost[i] *= high[i] < keep[i] ? high[i] : keep[i];
        keep[i] = lost[i] * lost[i];
    }
    mean_of(keep, high, between, w, h, 3);       /* and then, how rough it is there */
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            float add = STRONG * lost[y * w + x];
            add = (add < -MOST ? -MOST : add > MOST ? MOST : add) * ramp(sqrtf(high[y * w + x]), FAINT, ROUGH);
            const int more = (int)(add + (add < 0 ? -0.5f : 0.5f));
            uint8_t *to = out + (size_t)y * TIMES * line + (size_t)x * TIMES * 4;
            for (int k = 0; more && k < TIMES; k++)
                for (int i = 0; i < TIMES * 4; i++)
                    if ((i & 3) != 3) {
                        const int v = to[(size_t)k * line + (size_t)i] + more;
                        to[(size_t)k * line + (size_t)i] = (uint8_t)(v < 0 ? 0 : v > 255 ? 255 : v);
                    }
        }
    free(room);
}
