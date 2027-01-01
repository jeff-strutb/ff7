/* window.c: what goes into the restoring net, and the picture from what comes out.
 *
 * The net sees more than a picture. Beside its own numbers a point gets those of the two pictures before and the two
 * after, each laid over this one along its motion (motion.c). So what the disc's rounding did to one picture alone is
 * outvoted.
 *
 * The net draws each picture anew, and its finest strokes differ a little from one to the next, which would jitter like
 * grain. So what is shown is the mean of up to MOST_DRAWINGS drawings: the one before, itself such a mean, is laid over
 * this one along the motion, and counts for as many as it stands for, wherever the two still agree once they are blurred.
 * Where they do not, a thing came into view or the scene changed, and the mean begins anew. The ways are found for cells
 * of four by four points; between them they are made even, or their steps would show along every outline.
 *
 * tools/films/hold.py has the same in Python, and the look was chosen with it: a change here asks for one there. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "enlarge.h"
#include "motion.h"
#include "window.h"

enum {
    TIMES = 4,
    SEEN = 2 * WINDOW_AHEAD + 1, NEIGHBOURS = 2 * WINDOW_AHEAD,
    MOST_DRAWINGS = 4,
    KINDS = 3,                                   /* light, blue and red */
    NEAR = 3,                                    /* a mean is of so many dots to each side */
    ALIKE = 4, ENOUGH = 10,                      /* quarters of a point that cells may differ by, and so many of 25 must not */
    LEVELS = 4                                   /* a cell is 16 dots: twice as many, so often */
};
static const float apart_most = 6.0f;            /* levels of 255: from half of that on the mean counts for less */
_Static_assert((int)NEIGHBOURS == (int)WINDOW_SHARES && (int)WINDOW_INPUTS == SEEN * MOTION_PARTS && MOTION_CELL == 4,
               "a share for each neighbour, and the net's numbers");
/* the neighbours in the order the net was taught; the first is the picture that was drawn last */
static const int neighbours[NEIGHBOURS] = { -1, 1, -2, 2 };

typedef struct seen {
    int64_t id;
    int there;
    float *light;
    motion_dot *dots;
} seen;

struct window {
    int w, h, across, down;                      /* the picture's points and its cells */
    seen seen[SEEN + 1];                         /* one more, for the picture that is read next */
    const seen *middle, *around[NEIGHBOURS];
    motion *search[NEIGHBOURS];
    motion_way *found[NEIGHBOURS];               /* the first are the ways to the picture drawn last */

    seen *taken;                                 /* window_take's */
    const float *rough, *light, *blue, *red;
    float *input;

    int64_t drawn_id;
    int drawn, goes_on;                          /* one was drawn; and it is the one before this */
    const float *made_light, *made_colour;
    float *drawn_light, *drawn_colour, *drawn_count;     /* the mean so far, and of how many drawings at each dot */
    float *ways[LEVELS];                         /* across and down in dots, for each cell and then twice as many each time */
    uint8_t *sure;                               /* a cell's way can be trusted */
    float *last_light, *last_colour, *last_count;        /* the picture drawn last, laid over this one */
    float *apart[KINDS], *apart_rows[KINDS];
    float *line[WINDOW_SHARES];                  /* a share's own room */
    uint8_t *out;
};

static int within(int at, int most)
{
    return at < 0 ? 0 : at > most ? most : at;
}

/* ---- a picture's parts ------------------------------------------------------------------ */
int window_has(const window *q, int64_t id)
{
    int n;
    for (n = 0; n <= SEEN; n++)
        if (q->seen[n].there && q->seen[n].id == id)
            return 1;
    return 0;
}

/* in place of the one that lies furthest back */
void window_take(window *q, int64_t id, const float *rough, const float *light, const float *blue, const float *red)
{
    int n;
    q->taken = &q->seen[0];
    for (n = 1; n <= SEEN; n++)
        if (q->taken->there && (!q->seen[n].there || q->seen[n].id < q->taken->id))
            q->taken = &q->seen[n];
    q->taken->id = id;
    q->taken->there = 1;
    q->rough = rough;
    q->light = light;
    q->blue = blue;
    q->red = red;
}

/* each number a part of white */
void window_take_share(window *q, int share)
{
    int w = q->w, half = w / 2, x, y, a, b, end = (share + 1) * q->h / WINDOW_SHARES;
    float *blue = q->line[share], *red = blue + 4 * w, *room = red + 4 * w;
    for (y = share * q->h / WINDOW_SHARES; y < end; y++) {
        motion_dot *to = q->taken->dots + y * w;
        const float *rough = q->rough + y * w, *light = q->light + y * w;
        float part = between(y, 2, q->h / 2, &a, &b);
        wider(q->blue + a * half, q->blue + b * half, part, half, 2, blue, room);
        wider(q->red + a * half, q->red + b * half, part, half, 2, red, room);
        memcpy(q->taken->light + y * w, light, (size_t)w * sizeof(float));
        for (x = 0; x < w; x++)
            to[x] = (motion_dot){ { rough[x] / 255.0f, light[x] / 255.0f, blue[x] / 255.0f, red[x] / 255.0f } };
    }
}

/* ---- what goes in ------------------------------------------------------------------------ */
static const seen *find(const window *q, int64_t id)
{
    int n;
    for (n = 0; n <= SEEN; n++)
        if (q->seen[n].there && q->seen[n].id == id)
            return &q->seen[n];
    return 0;
}

void window_look(window *q, int64_t id, float *input)
{
    int n;
    q->input = input;
    q->middle = find(q, id);
    for (n = 0; n < NEIGHBOURS; n++)
        q->around[n] = find(q, id + neighbours[n]);
    q->goes_on = q->drawn && q->around[0] && q->drawn_id + 1 == id;
    q->drawn_id = id;
}

/* a neighbour, laid over the picture. One that is not there is the picture itself */
void window_lay_share(window *q, int n)
{
    const motion_dot *own = q->middle->dots;
    float *to = q->input + (n + 1) * MOTION_PARTS;
    int at, x, w = q->w;
    if (q->around[n]) {
        motion_find(q->search[n], q->middle->light, q->around[n]->light, q->found[n]);
        motion_lay_over(own, q->around[n]->dots, q->found[n], w, q->h, to, WINDOW_INPUTS);
    } else {
        for (at = 0; at < w * q->h; at++)
            memcpy(to + at * WINDOW_INPUTS, &own[at], sizeof own[at]);
    }
    for (at = n * q->h / WINDOW_SHARES; at < (n + 1) * q->h / WINDOW_SHARES; at++)
        for (x = 0; x < w; x++)
            memcpy(q->input + (at * w + x) * WINDOW_INPUTS, &own[at * w + x], sizeof *own);
}

/* ---- what comes out ----------------------------------------------------------------------- */
/* A row of a plane of two numbers, blue and red or across and down, evenly enlarged by two each way */
static void wider_two(const float *plane, int w, int h, int row, float *to)
{
    int first, second, x, n;
    float part = between(row, 2, h, &first, &second);
    const float *a = plane + first * 2 * w, *b = plane + second * 2 * w;
    for (x = 0; x < w; x++) {
        int left = x ? x - 1 : 0, right = x + 1 < w ? x + 1 : x;
        for (n = 0; n < 2; n++) {
            float own = a[2 * x + n] + part * (b[2 * x + n] - a[2 * x + n]);
            float before = a[2 * left + n] + part * (b[2 * left + n] - a[2 * left + n]);
            float after = a[2 * right + n] + part * (b[2 * right + n] - a[2 * right + n]);
            to[4 * x + n] = own + 0.25f * (before - own);
            to[4 * x + 2 + n] = own + 0.25f * (after - own);
        }
    }
}

/* The ways to the picture drawn last, each the mean of those of the cells round it that go nearly the same way. A way
 * that few share is not trusted. Then they are enlarged, but for the last time, which find_last does row by row. */
static void even_ways(window *q)
{
    const motion_way *ways = q->found[0];
    int w = q->across, h = q->down, row, column, i, j, level;
    for (row = 0; row < h; row++)
        for (column = 0; column < w; column++) {
            motion_way way = ways[row * w + column];
            int there = way.x != MOTION_NOWHERE, x = there ? way.x : 0, y = there ? way.y : 0, sum_x = 0, sum_y = 0, same = 0;
            for (j = -2; j <= 2; j++)
                for (i = -2; i <= 2; i++) {
                    motion_way other = ways[within(row + j, h - 1) * w + within(column + i, w - 1)];
                    if (other.x != MOTION_NOWHERE && abs(other.x - x) <= ALIKE && abs(other.y - y) <= ALIKE) {
                        sum_x += other.x;
                        sum_y += other.y;
                        same++;
                    }
                }
            q->ways[0][2 * (row * w + column)] = (float)sum_x / (float)(same ? same : 1);
            q->ways[0][2 * (row * w + column) + 1] = (float)sum_y / (float)(same ? same : 1);
            q->sure[row * w + column] = there && same >= ENOUGH;
        }
    for (level = 1; level < LEVELS; level++, w *= 2, h *= 2)
        for (row = 0; row < 2 * h; row++)
            wider_two(q->ways[level - 1], w, h, row, q->ways[level] + row * 4 * w);
}

void window_made(window *q, const float *light, const float *colour, uint8_t *out)
{
    q->made_light = light;
    q->made_colour = colour;
    q->out = out;
    q->drawn = 1;
    if (q->goes_on)
        even_ways(q);
}

void window_miss(window *q)
{
    q->drawn = 0;
}

/* The sum of the numbers round each of a row, NEAR to each side; the row goes on evenly past its ends. */
static void sum_along(const float *from, float *to, int n)
{
    enum { ROUND = 2 * NEAR + 1 };
    int x, i;
    for (x = 0; x < n; x++) {
        float sum = 0.0f;
        if (x >= NEAR && x < n - NEAR)
            break;
        for (i = -NEAR; i <= NEAR; i++)
            sum += from[within(x + i, n - 1)];
        to[x] = sum;
    }
    for (; x + NEAR < n; x++)
        to[x] = from[x - 3] + from[x - 2] + from[x - 1] + from[x] + from[x + 1] + from[x + 2] + from[x + 3];
    for (; x < n; x++) {
        float sum = 0.0f;
        for (i = -NEAR; i <= NEAR; i++)
            sum += from[within(x + i, n - 1)];
        to[x] = sum;
    }
    _Static_assert(NEAR == 3 && ROUND == 7, "the sum above is written out");
}

/* The same down a plane, for one of its rows */
static void sum_down(const float *plane, float *to, int w, int h, int row)
{
    const float *r[2 * NEAR + 1];
    int x, i;
    for (i = -NEAR; i <= NEAR; i++)
        r[i + NEAR] = plane + within(row + i, h - 1) * w;
    for (x = 0; x < w; x++)
        to[x] = r[0][x] + r[1][x] + r[2][x] + r[3][x] + r[4][x] + r[5][x] + r[6][x];
}

/* The picture drawn last, laid over this one, with what it stands for; and how far the two are apart, summed along rows. */
static void find_last(window *q, int share)
{
    int w = TIMES * q->w, h = TIMES * q->h, half = w / 2, x, y, n;
    float *ways = q->line[share], *room = ways + 2 * w, *off = room + 2 * w;
    for (y = share * h / WINDOW_SHARES; y < (share + 1) * h / WINDOW_SHARES; y++) {
        const uint8_t *sure = q->sure + y / (TIMES * MOTION_CELL) * q->across;
        float *light = q->last_light + y * w, *count = q->last_count + y * w;
        const float *made = q->made_light + y * w;
        wider_two(q->ways[LEVELS - 1], half, h / 2, y, ways);
        for (x = 0; x < w; x++) {
            int from_x = x + (int)lrintf(ways[2 * x]), from_y = y + (int)lrintf(ways[2 * x + 1]);
            int inside = from_x >= 0 && from_x < w && from_y >= 0 && from_y < h;
            size_t at = (size_t)within(from_y, h - 1) * (size_t)w + (size_t)within(from_x, w - 1);
            light[x] = q->drawn_light[at];
            count[x] = inside && sure[x / (TIMES * MOTION_CELL)] ? q->drawn_count[at] : 0.0f;
            off[x] = light[x] - made[x];
        }
        sum_along(off, room, w);
        sum_along(room, q->apart[0] + y * w, w);
        if (y % 2) {
            float *colour = q->last_colour + y / 2 * w;
            for (x = 0; x < half; x++) {
                int from_x = within(x + (int)lrintf(ways[4 * x + 2] / 2), half - 1);
                int from_y = within(y / 2 + (int)lrintf(ways[4 * x + 3] / 2), h / 2 - 1);
                for (n = 0; n < 2; n++)
                    colour[2 * x + n] = q->drawn_colour[(from_y * half + from_x) * 2 + n];
            }
        }
    }
}

/* One row of the colour of both, how far they are apart, as large as the picture and summed along the row */
static void colour_apart(window *q, int share, int y)
{
    int w = TIMES * q->w, h = TIMES * q->h, half = w / 2, first, second, x, n;
    float *room = q->line[share], *wide = room + w + 2, *sums = wide + w;
    float part = between(y, 2, h / 2, &first, &second);
    for (n = 0; n < 2; n++) {
        const float *a = q->last_colour + first * w + n, *b = q->last_colour + second * w + n;
        const float *c = q->made_colour + first * w + n, *d = q->made_colour + second * w + n;
        for (x = 0; x < half; x++) {
            float over = a[2 * x] - c[2 * x], under = b[2 * x] - d[2 * x];
            room[x + 1] = over + part * (under - over);
        }
        room[0] = room[1];
        room[half + 1] = room[half];
        for (x = 0; x < half; x++) {
            wide[2 * x] = 0.25f * room[x] + 0.75f * room[x + 1];
            wide[2 * x + 1] = 0.75f * room[x + 1] + 0.25f * room[x + 2];
        }
        sum_along(wide, sums, w);
        sum_along(sums, q->apart[1 + n] + y * w, w);
    }
}

static uint8_t level(float v)
{
    return (uint8_t)(int)((v < 0.0f ? 0.0f : v > 255.0f ? 255.0f : v) + 0.5f);
}

/* The mean of both, where they agree */
static void mix(window *q, int share)
{
    const float scale = 2.0f * 255.0f / apart_most / (float)(49 * 49);
    int w = TIMES * q->w, h = TIMES * q->h, x, y, n;
    float *sums = q->line[share];
    for (y = share * h / WINDOW_SHARES; y < (share + 1) * h / WINDOW_SHARES; y++) {
        float *light = q->drawn_light + y * w, *count = q->drawn_count + y * w, *colour = q->drawn_colour + y / 2 * w;
        const float *made = q->made_light + y * w;
        if (!q->goes_on) {
            memcpy(light, made, (size_t)w * sizeof *light);
            for (x = 0; x < w; x++)
                count[x] = 1.0f;
            if (!(y % 2))
                memcpy(colour, q->made_colour + y / 2 * w, (size_t)w * sizeof *colour);
            continue;
        }
        const float *last = q->last_light + y * w, *counted = q->last_count + y * w;
        for (n = 0; n < KINDS; n++)
            sum_down(q->apart_rows[n], sums + n * w, w, h, y);
        for (x = 0; x < w; x++) {
            float a = fabsf(sums[x]), b = fabsf(sums[x + w]), c = fabsf(sums[x + 2 * w]);
            float most = a > b ? a : b, holds, drawings;
            most = most > c ? most : c;
            holds = 2.0f - scale * most;
            holds = holds < 0.0f ? 0.0f : holds > 1.0f ? 1.0f : holds;
            drawings = counted[x] * holds;
            drawings = drawings < MOST_DRAWINGS - 1 ? drawings : MOST_DRAWINGS - 1;
            light[x] = made[x] + drawings / (drawings + 1.0f) * (last[x] - made[x]);
            count[x] = drawings + 1.0f;
        }
        if (!(y % 2)) {
            const float *own = q->made_colour + y / 2 * w, *before = q->last_colour + y / 2 * w;
            for (x = 0; x < w; x++)
                colour[x] = own[x] + (1.0f - 1.0f / count[x & ~1]) * (before[x] - own[x]);
        }
    }
}

static void show(window *q, int share)
{
    int w = TIMES * q->w, h = TIMES * q->h, x, y;
    float *colour = q->line[share];
    for (y = share * h / WINDOW_SHARES; y < (share + 1) * h / WINDOW_SHARES; y++) {
        const float *light = q->drawn_light + y * w;
        uint8_t *to = q->out + (size_t)y * (size_t)w * 4;
        wider_two(q->drawn_colour, w / 2, h / 2, y, colour);
        for (x = 0; x < w; x++, to += 4) {
            float l = 255.0f * light[x], blue = 255.0f * colour[2 * x], red = 255.0f * colour[2 * x + 1];
            to[0] = level(l + 1.402f * red);
            to[1] = level(l - 0.3437f * blue - 0.7143f * red);
            to[2] = level(l + 1.772f * blue);
            to[3] = 255;
        }
    }
}

void window_show_share(window *q, int step, int share)
{
    int w = TIMES * q->w, h = TIMES * q->h, y, n;
    if (step == 0 && q->goes_on)
        find_last(q, share);
    if (step == 1 && q->goes_on)
        for (y = share * h / WINDOW_SHARES; y < (share + 1) * h / WINDOW_SHARES; y++) {
            colour_apart(q, share, y);
            sum_down(q->apart[0], q->apart_rows[0] + y * w, w, h, y);
        }
    if (step == 2 && q->goes_on)
        for (n = 1; n < KINDS; n++)
            for (y = share * h / WINDOW_SHARES; y < (share + 1) * h / WINDOW_SHARES; y++)
                sum_down(q->apart[n], q->apart_rows[n] + y * w, w, h, y);
    if (step == 3)
        mix(q, share);
    if (step == 4)
        show(q, share);
}

/* ---- making and freeing -------------------------------------------------------------------- */
static void *room_for(int *ok, size_t count, size_t size)
{
    void *p = calloc(count, size);
    *ok = *ok && p;
    return p;
}

window *window_new(int w, int h)
{
    window *q = (window *)calloc(1, sizeof *q);
    size_t dots = (size_t)w * (size_t)h, large = dots * TIMES * TIMES, cells;
    int n, ok = 1;
    if (!q)
        return 0;
    q->w = w;
    q->h = h;
    q->across = (w + MOTION_CELL - 1) / MOTION_CELL;
    q->down = (h + MOTION_CELL - 1) / MOTION_CELL;
    cells = (size_t)q->across * (size_t)q->down;
    for (n = 0; n <= SEEN; n++) {
        q->seen[n].light = (float *)room_for(&ok, dots, sizeof(float));
        q->seen[n].dots = (motion_dot *)room_for(&ok, dots, sizeof(motion_dot));
    }
    for (n = 0; n < NEIGHBOURS; n++) {
        q->search[n] = motion_new(w, h);
        ok = ok && q->search[n];
        q->found[n] = (motion_way *)room_for(&ok, cells, sizeof(motion_way));
    }
    q->drawn_light = (float *)room_for(&ok, large, sizeof(float));
    q->drawn_count = (float *)room_for(&ok, large, sizeof(float));
    q->drawn_colour = (float *)room_for(&ok, large / 2, sizeof(float));
    q->last_light = (float *)room_for(&ok, large, sizeof(float));
    q->last_count = (float *)room_for(&ok, large, sizeof(float));
    q->last_colour = (float *)room_for(&ok, large / 2, sizeof(float));
    for (n = 0; n < LEVELS; n++)
        q->ways[n] = (float *)room_for(&ok, cells << (2 * n + 1), sizeof(float));
    q->sure = (uint8_t *)room_for(&ok, cells, 1);
    for (n = 0; n < KINDS; n++) {
        q->apart[n] = (float *)room_for(&ok, large, sizeof(float));
        q->apart_rows[n] = (float *)room_for(&ok, large, sizeof(float));
    }
    for (n = 0; n < WINDOW_SHARES; n++)
        q->line[n] = (float *)room_for(&ok, (size_t)(5 * TIMES * w + 2), sizeof(float));
    if (!ok) {
        window_free(q);
        return 0;
    }
    return q;
}

void window_free(window *q)
{
    int n;
    if (!q)
        return;
    for (n = 0; n <= SEEN; n++) {
        free(q->seen[n].light);
        free(q->seen[n].dots);
    }
    for (n = 0; n < NEIGHBOURS; n++) {
        motion_free(q->search[n]);
        free(q->found[n]);
    }
    for (n = 0; n < KINDS; n++) {
        free(q->apart[n]);
        free(q->apart_rows[n]);
    }
    for (n = 0; n < LEVELS; n++)
        free(q->ways[n]);
    for (n = 0; n < WINDOW_SHARES; n++)
        free(q->line[n]);
    free(q->drawn_light); free(q->drawn_colour); free(q->drawn_count);
    free(q->last_light); free(q->last_colour); free(q->last_count);
    free(q->sure);
    free(q);
}
