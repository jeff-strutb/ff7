/* motion.c: where each small cell of a film's picture lies in another picture of the same film, and that picture laid
 * over this one accordingly.
 *
 * The camera often goes ten points and more in a picture, so the search begins on pictures of a quarter of the size,
 * which reach 32 points each way, and is made finer on those of half and of the whole size, down to a quarter of a
 * point. A cell is judged with what lies round it. The disc's rounding differs in every picture, so of two places that
 * are about as good the one is taken that the cells beside it have, and before all others the one that did not move.
 *
 * What was hidden, what is new and what comes after a cut lies nowhere in the other picture. Such a cell is said to be
 * nowhere, and has this picture's own points in place of the other's: nothing of a picture that is gone gets into the
 * next. So nobody has to be told where the cuts are.
 *
 * The net that draws from five pictures was taught with this very code (tools/films/lessons.c): a change of what comes
 * out here asks for a new one. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "motion.h"

enum { LEVELS = 3, WINDOW = 8, ROUND = 2, FAR = 8 };    /* a cell of 4 has 2 dots more on each side; 8 dots of a quarter */
static const float still_part = 1.12f, still_more = 0.35f;     /* how much better than standing still a place has to be */
static const float apart = 0.10f;                       /* what a dot of difference from the cells beside it costs */
static const float differs_most = 13.0f;                /* of 255 on the average, or the cell is nowhere */

typedef float Four __attribute__((vector_size(16), aligned(4), may_alias));     /* four numbers worked on together */
typedef int32_t FourBits __attribute__((vector_size(16), aligned(4), may_alias));

typedef struct Level { int width, height; float *dots; } Level;
typedef struct Place { int x, y; float cost; } Place;
struct motion {
    int width, height;
    float *room;                                        /* all the levels' */
    Level here[LEVELS], there[LEVELS];
    Place *cells[LEVELS];
};

static int within(int at, int most)
{
    return at < 0 ? 0 : at > most ? most : at;
}

static void halve(const Level *from, const Level *to)
{
    for (int y = 0; y < to->height; y++) {
        const float *a = from->dots + 2 * y * from->width, *b = a + from->width;

        for (int x = 0; x < to->width; x++) {
            to->dots[y * to->width + x] = 0.25f * (a[2 * x] + a[2 * x + 1] + b[2 * x] + b[2 * x + 1]);
        }
    }
}

static void make_levels(const float *dots, Level levels[LEVELS])
{
    memcpy(levels[0].dots, dots, (size_t)(levels[0].width * levels[0].height) * sizeof *dots);
    for (unsigned n = 1; n < LEVELS; n++) {
        halve(&levels[n - 1], &levels[n]);
    }
}

static inline Four four_at(const float *at)
{
    return *(const Four *)at;
}

static inline Four size_of(Four value)
{
    const FourBits all_but_sign = { 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF };

    return (Four)((FourBits)value & all_but_sign);
}

static inline float all_four(Four value)
{
    return value[0] + value[1] + value[2] + value[3];
}

/* How much the window at x, y differs from the other picture's at that place; most, if it is not all there. */
static float differs(const Level *now, const Level *other, int x, int y, int to_x, int to_y)
{
    Four sum = { 0.0f };

    if (x + to_x < 0 || y + to_y < 0 || x + to_x + WINDOW > now->width || y + to_y + WINDOW > now->height) {
        return 1e6f;
    }
    for (int row = 0; row < WINDOW; row++) {
        const float *a = now->dots + (y + row) * now->width + x;
        const float *b = other->dots + (y + to_y + row) * now->width + x + to_x;

        sum += size_of(four_at(a) - four_at(b)) + size_of(four_at(a + 4) - four_at(b + 4));
    }
    return all_four(sum) / (WINDOW * WINDOW);
}

/* The same between the dots: the place is in quarters. */
static float differs_between(const Level *now, const Level *other, int x, int y, int to_x, int to_y)
{
    int left = x * 4 + to_x, top = y * 4 + to_y;
    int at_x = left >> 2, at_y = top >> 2;
    float part_x = (float)(left & 3) * 0.25f, part_y = (float)(top & 3) * 0.25f;
    Four sum = { 0.0f };

    if (left < 0 || top < 0 || at_x + WINDOW >= now->width || at_y + WINDOW >= now->height) {
        return 1e6f;
    }
    for (int row = 0; row < WINDOW; row++) {
        const float *a = now->dots + (y + row) * now->width + x;
        const float *b = other->dots + (at_y + row) * now->width + at_x, *c = b + now->width;

        for (int n = 0; n < WINDOW; n += 4) {
            Four upper = four_at(b + n) + part_x * (four_at(b + n + 1) - four_at(b + n));
            Four lower = four_at(c + n) + part_x * (four_at(c + n + 1) - four_at(c + n));

            sum += size_of(four_at(a + n) - upper - part_y * (lower - upper));
        }
    }
    return all_four(sum) / (WINDOW * WINDOW);
}

static void take(Place *best, const Level *now, const Level *other, int x, int y, int to_x, int to_y, Place near, bool fine)
{
    float cost;

    if (to_x == best->x && to_y == best->y) {
        return;
    }
    cost = fine ? differs_between(now, other, x, y, to_x, to_y) : differs(now, other, x, y, to_x, to_y);

    cost += (fine ? 0.25f : 1.0f) * apart * (float)(abs(to_x - near.x) + abs(to_y - near.y));
    if (cost < best->cost) {
        *best = (Place){ to_x, to_y, cost };
    }
}

/* The cells of a level. `before` are the ones of the level of half its size, NULL for the smallest. */
static void search(const Level *now, const Level *other, const Place *before, int before_across, int before_down,
                   Place *found, int across, int down)
{
    static const Place none = { 0, 0, 0.0f };

    for (int row = 0; row < down; row++) {
        for (int column = 0; column < across; column++) {
            int x = within(column * MOTION_CELL - ROUND, now->width - WINDOW);
            int y = within(row * MOTION_CELL - ROUND, now->height - WINDOW);
            float still = differs(now, other, x, y, 0, 0);
            Place best = { 0, 0, still }, near = none;

            if (before == NULL) {
                for (int to_y = -FAR; to_y <= FAR; to_y++) {
                    for (int to_x = -FAR; to_x <= FAR; to_x++) {
                        take(&best, now, other, x, y, to_x, to_y, none, false);
                    }
                }
            } else {
                Place start;

                near = before[within(row / 2, before_down - 1) * before_across + within(column / 2, before_across - 1)];
                near.x *= 2;
                near.y *= 2;
                for (int j = -1; j <= 1; j++) {
                    for (int i = -1; i <= 1; i++) {
                        Place there = before[within(row / 2 + j, before_down - 1) * before_across
                                             + within(column / 2 + i, before_across - 1)];

                        take(&best, now, other, x, y, 2 * there.x, 2 * there.y, near, false);
                    }
                }
                if (column > 0) {
                    take(&best, now, other, x, y, found[-1].x, found[-1].y, near, false);
                }
                if (row > 0) {
                    take(&best, now, other, x, y, found[-across].x, found[-across].y, near, false);
                }
                start = best;
                for (int j = -1; j <= 1; j++) {
                    for (int i = -1; i <= 1; i++) {
                        take(&best, now, other, x, y, start.x + i, start.y + j, near, false);
                    }
                }
            }
            if (still <= best.cost * still_part + still_more) {
                best = (Place){ 0, 0, still };
            }
            *found++ = best;
        }
    }
}

/* Down to a quarter of a dot, where a cell moved. */
static void refine(const Level *now, const Level *other, Place *cells, int across, int down)
{
    for (int row = 0; row < down; row++) {
        for (int column = 0; column < across; column++) {
            Place *cell = &cells[row * across + column], best, near;
            int x = within(column * MOTION_CELL - ROUND, now->width - WINDOW);
            int y = within(row * MOTION_CELL - ROUND, now->height - WINDOW);
            float still = differs(now, other, x, y, 0, 0);

            /* A hold is a hold: a slow drift shows as a difference that the search below can lessen by enough. */
            if (cell->x == 0 && cell->y == 0 && still < 1.0f) {
                continue;
            }
            best = near = (Place){ 4 * cell->x, 4 * cell->y, cell->cost };
            for (int step = 2; step > 0; step /= 2) {
                Place start = best;

                for (int j = -step; j <= step; j += step) {
                    for (int i = -step; i <= step; i += step) {
                        take(&best, now, other, x, y, start.x + i, start.y + j, near, true);
                    }
                }
            }
            if (still <= best.cost * still_part + still_more) {
                best = (Place){ 0, 0, still };
            }
            *cell = (Place){ best.x, best.y, best.cost };
        }
    }
}

static int cells_of(int size)
{
    return (size + MOTION_CELL - 1) / MOTION_CELL;
}

motion *motion_new(int width, int height)
{
    motion *m = (motion *)calloc(1, sizeof *m);
    size_t dots = 0;

    if (m == NULL) {
        return NULL;
    }
    m->width = width;
    m->height = height;
    for (int n = 0; n < LEVELS; n++) {
        dots += (size_t)(width >> n) * (size_t)(height >> n);
    }
    m->room = (float *)malloc(2 * dots * sizeof(float));
    for (int n = 0; n < LEVELS; n++) {
        int w = width >> n, h = height >> n;

        m->here[n] = (Level){ w, h, n ? m->here[n - 1].dots + m->here[n - 1].width * m->here[n - 1].height : m->room };
        m->there[n] = m->here[n];
        m->there[n].dots = m->room ? m->here[n].dots + dots : NULL;
        m->cells[n] = (Place *)malloc((size_t)(cells_of(w) * cells_of(h)) * sizeof(Place));
        if (m->room == NULL || m->cells[n] == NULL) {
            motion_free(m);
            return NULL;
        }
    }
    return m;
}

void motion_free(motion *m)
{
    if (m == NULL) {
        return;
    }
    for (int n = 0; n < LEVELS; n++) {
        free(m->cells[n]);
    }
    free(m->room);
    free(m);
}

void motion_find(motion *m, const float *now, const float *other, motion_way *ways)
{
    int across[LEVELS], down[LEVELS];

    make_levels(now, m->here);
    make_levels(other, m->there);
    for (int n = LEVELS - 1; n >= 0; n--) {
        across[n] = cells_of(m->here[n].width);
        down[n] = cells_of(m->here[n].height);
        if (n == LEVELS - 1) {
            search(&m->here[n], &m->there[n], NULL, 0, 0, m->cells[n], across[n], down[n]);
        } else {
            search(&m->here[n], &m->there[n], m->cells[n + 1], across[n + 1], down[n + 1], m->cells[n], across[n],
                   down[n]);
        }
    }
    refine(&m->here[0], &m->there[0], m->cells[0], across[0], down[0]);
    for (int n = 0; n < across[0] * down[0]; n++) {
        const Place *cell = &m->cells[0][n];

        ways[n] = cell->cost > differs_most ? (motion_way){ MOTION_NOWHERE, MOTION_NOWHERE }
                                            : (motion_way){ (int16_t)cell->x, (int16_t)cell->y };
    }
}

/* Four weights for the dots round a place between the second and the third, so that lines stay as sharp as they were. */
static void weigh(int quarter, float weights[4])
{
    float t = (float)quarter * 0.25f;

    weights[0] = t * (t * (1.0f - 0.5f * t) - 0.5f);
    weights[1] = t * t * (1.5f * t - 2.5f) + 1.0f;
    weights[2] = t * (t * (2.0f - 1.5f * t) + 0.5f);
    weights[3] = t * t * (0.5f * t - 0.5f);
}

void motion_lay_over(const motion_dot *now, const motion_dot *other, const motion_way *ways, int width, int height,
                     float *to, unsigned stride)
{
    int across = (width + MOTION_CELL - 1) / MOTION_CELL;
    float weights[4][4];

    for (int n = 0; n < 4; n++) {
        weigh(n, weights[n]);
    }
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++, to += stride) {
            motion_way way = ways[y / MOTION_CELL * across + x / MOTION_CELL];
            int left = x * 4 + way.x, top = y * 4 + way.y, at_x = left >> 2, at_y = top >> 2;
            const float *across_by = weights[left & 3], *down_by = weights[top & 3];
            motion_dot sum = { { 0.0f } };

            if (way.x == MOTION_NOWHERE) {
                memcpy(to, &now[y * width + x], sizeof sum);
                continue;
            }
            if (((left | top) & 3) == 0) {
                memcpy(to, &other[within(at_y, height - 1) * width + within(at_x, width - 1)], sizeof sum);
                continue;
            }
            for (int j = 0; j < 4; j++) {
                const motion_dot *line = other + within(at_y + j - 1, height - 1) * width;

                for (int i = 0; i < 4; i++) {
                    const motion_dot *dot = &line[within(at_x + i - 1, width - 1)];
                    float weight = down_by[j] * across_by[i];

                    for (int n = 0; n < MOTION_PARTS; n++) {
                        sum.part[n] += weight * dot->part[n];
                    }
                }
            }
            memcpy(to, &sum, sizeof sum);
        }
    }
}
