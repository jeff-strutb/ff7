/* clean.h: what the disc's rounding left in a film's picture taken out. For movie/ only: sharp.c has it, and the
 * lessons that the nets are taught with (tools/films/lessons.c) go through it as well. */
#ifndef FF7_MOV_CLEAN_H
#define FF7_MOV_CLEAN_H
#include <math.h>
#include <stdint.h>
#include <string.h>

/* A product and its sum may be rounded once, not twice: half the time where the processor has that, and
 * nothing here goes back into the game. */
#pragma clang fp contract(fast)

typedef float four __attribute__((vector_size(16), aligned(4), may_alias));
enum { LANES = 4 };

/* ---- cleaning -------------------------------------------------------------------------- */
enum { SQ = 8, HALF = SQ / 2, FOURS = SQ / LANES, STEP = 2, ROUND = SQ };
static const float weak_part = 0.6f;             /* of a rounding step: a weaker wave is left out */
/* how coarse each wave is rounded, by row: mdec.c's table */
static const uint8_t coarse[64] = {
     2, 16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37,
    19, 22, 26, 27, 29, 34, 34, 38, 22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32, 35, 40, 48, 58,
    26, 27, 29, 34, 38, 46, 56, 69, 27, 29, 35, 38, 46, 56, 69, 83
};
static float half_wave[2][HALF][HALF];           /* the even waves and the odd ones, along half a square */

static void make_waves(void)
{
    int n, at;
    for (n = 0; n < SQ; n++)
        for (at = 0; at < HALF; at++)
            half_wave[n % 2][n / 2][at] = (n ? 0.5f : sqrtf(0.125f))
                                          * cosf((float)((2 * at + 1) * n) * 3.14159265f / 16.0f);
}

static inline void to_waves(four r[SQ][FOURS])
{
    four made[SQ][FOURS];
    int f, n, y;
    for (f = 0; f < FOURS; f++)
        for (n = 0; n < HALF; n++) {
            four even = { 0 }, odd = { 0 };
            for (y = 0; y < HALF; y++) {
                even += (r[y][f] + r[SQ - 1 - y][f]) * half_wave[0][n][y];
                odd += (r[y][f] - r[SQ - 1 - y][f]) * half_wave[1][n][y];
            }
            made[2 * n][f] = even;
            made[2 * n + 1][f] = odd;
        }
    memcpy(r, made, sizeof made);
}

static inline void from_waves(four r[SQ][FOURS])
{
    four made[SQ][FOURS];
    int f, n, y;
    for (f = 0; f < FOURS; f++)
        for (y = 0; y < HALF; y++) {
            four even = { 0 }, odd = { 0 };
            for (n = 0; n < HALF; n++) {
                even += r[2 * n][f] * half_wave[0][n][y];
                odd += r[2 * n + 1][f] * half_wave[1][n][y];
            }
            made[y][f] = even + odd;
            made[SQ - 1 - y][f] = even - odd;
        }
    memcpy(r, made, sizeof made);
}

static inline void turn_square(four r[SQ][FOURS])
{
    float a[SQ][SQ], b[SQ][SQ];
    int x, y;
    memcpy(a, r, sizeof a);
    for (y = 0; y < SQ; y++)
        for (x = 0; x < SQ; x++)
            b[x][y] = a[y][x];
    memcpy(r, b, sizeof b);
}

/* a square without its weak waves; the result is how much it counts. weakest is turned, as the waves are */
static float leave_out_weak(four r[SQ][FOURS], const float weakest[64])
{
    float s[64];
    int n, left = 0;
    to_waves(r);
    turn_square(r);
    to_waves(r);
    memcpy(s, r, sizeof s);
    for (n = 0; n < 64; n++) {
        int stays = fabsf(s[n]) >= weakest[n];
        s[n] = stays ? s[n] : 0.0f;
        left += stays;
    }
    memcpy(r, s, sizeof s);
    from_waves(r);
    turn_square(r);
    from_waves(r);
    return 1.0f / (float)left;
}

static int mirrored(int at, int size) { return at < 0 ? -at - 1 : at >= size ? 2 * size - 1 - at : at; }

/* the plane with ROUND points more on every side, where it is mirrored */
static void with_edges(const float *v, int w, int h, float *to)
{
    int line = w + 2 * ROUND, x, y;
    for (y = 0; y < h + 2 * ROUND; y++, to += line) {
        const float *row = v + mirrored(y - ROUND, h) * w;
        memcpy(to + ROUND, row, (size_t)w * sizeof(float));
        for (x = 0; x < ROUND; x++) {
            to[x] = row[ROUND - 1 - x];
            to[ROUND + w + x] = row[w - 1 - x];
        }
    }
}

/* Some rows of a plane, `own` of them from `begin` on. The plane, which with_edges gave as from, is cut into squares again,
 * at sixteen places other than the disc's, and what they say of a point is put together, those with fewer waves left
 * counting for more. A square that reaches other rows too is made for each part anew, so the sums are the same however
 * the rows are shared out. sums and counts have room for own + 2 * SQ rows of w + 2 * ROUND */
static void clean_rows(const float *from, float *v, int w, int h, int begin, int own, const float weakest[64],
                       float *sums, float *counts)
{
    int line = w + 2 * ROUND, top = ROUND + begin, x, y, n, k;
    int first = top - SQ + STEP, end = top + own;           /* the squares that reach these rows */
    first = first < STEP ? STEP : first;
    size_t size = (size_t)line * (size_t)(end + SQ - first) * sizeof(float);
    memset(sums, 0, size);
    memset(counts, 0, size);
    for (y = first; y < end && y < h + ROUND; y += STEP)
        for (x = STEP; x < w + ROUND; x += STEP) {
            four r[SQ][FOURS];
            float much;
            for (n = 0; n < SQ; n++)
                memcpy(r[n], from + (y + n) * line + x, sizeof r[n]);
            much = leave_out_weak(r, weakest);
            for (n = 0; n < SQ; n++)
                for (k = 0; k < FOURS; k++) {
                    *(four *)(sums + (y - first + n) * line + x + k * LANES) += r[n][k] * much;
                    *(four *)(counts + (y - first + n) * line + x + k * LANES) += much;
                }
        }
    for (y = 0; y < own; y++)
        for (x = 0; x < w; x++) {
            n = (top - first + y) * line + x + ROUND;
            v[(begin + y) * w + x] = sums[n] / counts[n];
        }
}

/* the weakest wave of each kind that stays, turned as the waves are; scale is what the disc says */
static void find_weakest(int scale, float weakest[64])
{
    int n;
    for (n = 0; n < 64; n++)
        weakest[n] = n ? weak_part * (float)(scale * coarse[n % SQ * SQ + n / SQ]) / 8.0f : 0.0f;
}
#endif
