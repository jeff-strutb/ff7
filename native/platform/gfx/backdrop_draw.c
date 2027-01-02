/* backdrop_draw.c: a field's backdrop drawn anew (backdrop_draw.h, native/PORT.md, Backdrops).
 *
 * A backdrop comes as tiles of 16 or 32 points, cut apart and packed on pages. A tile drawn by itself would end in an
 * edge. So the whole picture is put together first, as the game shows it, and drawn whole; then each tile is cut out of
 * that and laid on a page where the game's own page has it.
 *
 * Some tiles are not seen in that picture: scripts turn them on and off, one in the place of another (a fan that turns,
 * a door, a lamp). Each of those is drawn once more with the picture round it that it is seen in, and only round where it
 * differs: everywhere else it gets the same drawing, or what does not move would shimmer. What no script ever uncovers
 * keeps its own points. Artists filled it with any colour, bright green too, so it must not be in a picture that is drawn.
 *
 * Lights and glass, which are mixed with what lies behind them, and the two layers that move by themselves are
 * pictures of their own.
 *
 * All that has to be drawn is a list of crops. Small ones share a run of the net. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "backdrop_draw.h"

enum { PAGE = BACKDROP_PAGE, ART = BACKDROP_ART, PALETTES = 64 };
enum { OWN = -1, NOT_YET = -2 };                 /* where a square's colour comes from, if not from a crop */

typedef struct tile {
    int x, y, size, layer, blends, group, mask, mode, palette, page, u, v, order;
    int far_;                                    /* the depth the PlayStation gave it, one for a whole picture */
    uint32_t depth;                              /* the larger, the farther */
    uint8_t *rgba;                               /* its points; alpha 0: not drawn */
    uint8_t *cover;                              /* of its squares, two to a point each way; NULL: not worked out yet */
    int *from;                                   /* the crop of each square */
} tile;

typedef struct crop {
    int x, y, w, h;                              /* in points of the field's plane */
    uint8_t *rgb, *out;                          /* what is to be drawn, and the drawing in squares */
    float *big;                                  /* the same before its colour is put right */
    int left;                                    /* pieces not drawn yet */
} crop;

typedef struct piece { int crop, x, y, w, h, margin, frame, at_x, at_y; } piece;       /* x to h: its own part of the crop */

typedef struct work {
    const uint8_t *file;
    size_t size;
    uint16_t palette[PALETTES][256];
    uint8_t has_none[PALETTES];                  /* its first colour stands for no point */
    int palettes;
    struct { int bytes; const uint8_t *px; } page[BACKDROP_PAGES];
    tile *t;
    int n, room;
    int *solid, solids;                          /* of the two fixed layers, the far ones first */
    int first[256];                              /* of each group, the picture that stands in the whole one */
    crop *crop;
    int crops, crop_room;
    int x, y, w, h;
    int failed;                                  /* no memory */
    unsigned *lit;                               /* for each point of the picture a number for the lights that reach it */
    uint8_t *cut;                                /* is_cut, for each point of the picture */
} work;

static void *some(work *k, size_t n)
{
    void *p = calloc(1, n ? n : 1);
    if (!p)
        k->failed = 1;
    return p;
}

static void *more(work *k, void *old, int have, int *room, size_t each)
{
    void *p;
    if (have < *room)
        return old;
    *room = *room ? *room * 2 : 64;
    p = realloc(old, (size_t)*room * each);
    if (!p) {
        *room = have;
        k->failed = 1;
        return old;
    }
    return p;
}

/* ---- names ------------------------------------------------------------------------------------------------- */
static uint64_t hash(uint64_t h, uint64_t v) { return (h ^ v) * 0x100000001b3ull; }

uint64_t backdrop_name(const uint8_t *index)
{
    uint64_t h = 0xcbf29ce484222325ull, v;
    for (int i = 0; i < PAGE * PAGE; i += 8) {
        memcpy(&v, index + i, 8);
        h = hash(h, v);
    }
    return h;
}

/* Five bits of each colour: the screen's own format may have given green one more. The darkest grey is black's double. */
static uint64_t direct_part(int r, int g, int b) { return r <= 1 && g <= 1 && b <= 1 ? 0 : (uint64_t)(r << 10 | g << 5 | b); }

uint64_t backdrop_name_direct(const uint32_t *argb)
{
    uint64_t h = 0x84222325cbf29ce4ull;
    for (int i = 0; i < PAGE * PAGE; i++)
        h = hash(h, direct_part(argb[i] >> 19 & 31, argb[i] >> 11 & 31, argb[i] >> 3 & 31));
    return h;
}

/* ---- the field's file ------------------------------------------------------------------------------------------ */
static int u16_at(const uint8_t *p) { return p[0] | p[1] << 8; }
static int s16_at(const uint8_t *p) { return (int16_t)u16_at(p); }
static uint32_t u32_at(const uint8_t *p) { return (uint32_t)u16_at(p) | (uint32_t)u16_at(p + 2) << 16; }

static uint8_t *unpacked(const uint8_t *from, size_t n, size_t *size)
{
    size_t room = n * 4 + 65536, have = 0, at = 0;
    uint8_t *to = malloc(room);
    while (to && at < n) {
        int flags = from[at++], bit;
        if (have + 8 * 18 > room) {
            uint8_t *larger = realloc(to, room *= 2);
            if (!larger) {
                free(to);
                return NULL;
            }
            to = larger;
        }
        for (bit = 0; bit < 8 && at < n; bit++)
            if (flags >> bit & 1)
                to[have++] = from[at++];
            else if (at + 1 < n) {
                const int place = from[at] | (from[at + 1] & 0xf0) << 4, count = (from[at + 1] & 15) + 3;
                ptrdiff_t back = (ptrdiff_t)have - (ptrdiff_t)(((ptrdiff_t)have - 18 - place) & 0xfff);
                at += 2;
                for (int i = 0; i < count; i++, back++)
                    to[have++] = back < 0 ? 0 : to[back];
            } else
                at = n;
    }
    *size = have;
    return to;
}

/* a file out of the archive as it lies there; 20 bytes of room before it */
static uint8_t *read_packed(const char *archive, const char *name, uint32_t *size)
{
    uint8_t head[27], *out = NULL;
    FILE *f = fopen(archive, "rb");
    uint32_t n = 0, i;
    if (!f)
        return NULL;
    if (!fseek(f, 12, SEEK_SET) && fread(head, 1, 4, f) == 4)
        n = u32_at(head);
    for (i = 0; i < n && fread(head, 1, 27, f) == 27; i++) {
        int k = 0;
        while (k < 20 && head[k] && (head[k] | 32) == (name[k] | 32))
            k++;
        if (k < 20 ? head[k] || name[k] : name[20])
            continue;
        if (!fseek(f, (long)u32_at(head + 20) + 20, SEEK_SET) && fread(head, 1, 4, f) == 4) {
            *size = u32_at(head);
            if (*size > 20 && *size < 1u << 24 && (out = malloc(*size)) && fread(out, 1, *size, f) != *size) {
                free(out);
                out = NULL;
            }
        }
        break;
    }
    fclose(f);
    return out;
}

uint8_t *backdrop_read(const char *archive, const char *field, size_t *size)
{
    uint32_t whole = 0;
    uint8_t *packed = read_packed(archive, field, &whole), *out = NULL;
    if (packed && u32_at(packed) > 16 && u32_at(packed) <= whole - 4)
        out = unpacked(packed + 4, u32_at(packed), size);
    free(packed);
    return out;
}

/* Where the player can go from a field: through its doors, and where its scripts jump. Those are looked for by their bytes
 * alone: what is taken for one and is none costs a drawing that nobody sees. The first 64 numbers are places on the map. */
int backdrop_ways(const char *archive, const uint8_t *file, size_t size, char (*name)[BACKDROP_NAME], int most)
{
    enum { DOORS = 12, DOOR = 24, FIRST_DOOR = 0x38, TO = 18, NO_DOOR = 0x7FFF, JUMP = 0x60, JUMP_SIZE = 10, TRIANGLES = 2000, MAPS = 64, LINE = 32 };
    uint32_t list_size = 0;
    uint8_t *list = read_packed(archive, "maplist", &list_size);
    const size_t scripts = size > 42 ? u32_at(file + 6) + 4 : size, doors = size > 42 ? u32_at(file + 6 + 7 * 4) + 4 : size;
    size_t scripts_end = size > 42 ? u32_at(file + 10) : 0;
    int n = 0, count = list ? u16_at(list) : 0;
    if (scripts_end > size)
        scripts_end = size;
    if (count > (int)((list_size - 2) / LINE))
        count = (int)((list_size - 2) / LINE);
    for (size_t i = 0; list && n < most && (i < DOORS || scripts + (i - DOORS) + JUMP_SIZE <= scripts_end); i++) {
        const uint8_t *p = file + (i < DOORS ? doors + FIRST_DOOR + i * DOOR + TO : scripts + (i - DOORS) + 1);
        int to, k;
        if (i < DOORS ? doors + FIRST_DOOR + DOORS * DOOR > size : p[-1] != JUMP || u16_at(p + 6) >= TRIANGLES)
            continue;
        to = u16_at(p);
        if (to <= MAPS || to >= count || to == NO_DOOR || !list[2 + to * LINE])
            continue;
        memset(name[n], 0, BACKDROP_NAME);
        for (k = 0; k < BACKDROP_NAME - 1 && list[2 + to * LINE + k]; k++)
            name[n][k] = (char)list[2 + to * LINE + k];
        for (k = 0; k < n && strcmp(name[k], name[n]); k++)
            ;
        n += k == n;
    }
    free(list);
    return n;
}

static int has(const work *k, size_t at, size_t n) { return at <= k->size && n <= k->size - at; }

/* As SetFieldPalettes does it: the first black of a palette changes places with its first colour, which then stands for
 * no point. */
static int read_palettes(work *k, size_t at)
{
    int colours;
    if (!has(k, at, 16))
        return 0;
    colours = u16_at(k->file + at + 12);
    k->palettes = u16_at(k->file + at + 14);
    if (colours > 256 || !has(k, at + 16, (size_t)colours * (size_t)k->palettes * 2))
        return 0;
    if (k->palettes > PALETTES)
        k->palettes = PALETTES;
    for (int i = 0; i < k->palettes; i++) {
        uint16_t *to = k->palette[i];
        const uint8_t *from = k->file + at + 16 + (size_t)i * (size_t)colours * 2;
        for (int c = 0; c < colours; c++)
            to[c] = (uint16_t)u16_at(from + c * 2);
        for (int c = 0; c < colours; c++)
            if (!to[c]) {
                to[c] = to[0];
                to[0] = 0;
                k->has_none[i] = 1;
                break;
            }
    }
    return 1;
}

static int place_on_page(uint32_t v) { return (int)((v * 256ull + 5000000u) / 10000000u); }

static size_t read_tiles(work *k, size_t at, int n, int layer)
{
    if (!has(k, at, (size_t)n * 52))
        return 0;
    for (int i = 0; i < n; i++, at += 52) {
        const uint8_t *p = k->file + at;
        tile *t;
        k->t = more(k, k->t, k->n, &k->room, sizeof *k->t);
        if (k->failed)
            return 0;
        t = &k->t[k->n];
        memset(t, 0, sizeof *t);
        t->x = s16_at(p);
        t->y = s16_at(p + 2);
        t->size = layer < 2 ? 16 : 32;
        t->layer = layer;
        t->palette = u16_at(p + 20) & 0x7f;
        t->far_ = u16_at(p + 22);
        if (layer) {                             /* the farthest is never switched or blended: what its records have is left over */
            t->group = p[24];
            t->mask = p[25];
            t->blends = p[26] == 1;
        }
        t->mode = u16_at(p + 28);
        t->page = u16_at(p + (t->blends ? 32 : 30));
        t->depth = layer ? u32_at(p + 36) : 0xffffffffu;
        t->u = place_on_page(u32_at(p + 40));
        t->v = place_on_page(u32_at(p + 44));
        t->order = k->n;
        k->n++;
    }
    return at;
}

static int read_field(work *k)
{
    static const int head[4] = { 12, 26, 20, 20 };
    size_t section[9], at;
    if (!has(k, 0, 42))
        return 0;
    for (int i = 0; i < 9; i++)
        section[i] = u32_at(k->file + 6 + i * 4);
    if (!read_palettes(k, section[3]))
        return 0;
    for (at = section[8]; has(k, at, 4) && memcmp(k->file + at, "BACK", 4); at++)
        ;
    if (!has(k, at, 4))
        return 0;
    at += 4;
    for (int layer = 0; layer < 4; layer++) {
        if (!has(k, at, 27))
            return 0;
        if (layer && !k->file[at++])
            continue;
        if (!(at = read_tiles(k, at + (size_t)head[layer], u16_at(k->file + at + 4), layer)))
            return 0;
    }
    at += 7;
    for (int i = 0; i < BACKDROP_PAGES; i++) {
        if (!has(k, at, 6))
            return 0;
        at += 2;
        if (!u16_at(k->file + at - 2))
            continue;
        k->page[i].bytes = u16_at(k->file + at + 2);
        k->page[i].px = k->file + at + 4;
        at += 4 + (size_t)k->page[i].bytes * PAGE * PAGE;
        if (k->page[i].bytes < 1 || k->page[i].bytes > 2 || !has(k, at, 0))
            return 0;
    }
    return 1;
}

static int clamped(int v, int most) { return v < 0 ? 0 : v >= most ? most - 1 : v; }
static uint8_t eight(int five) { return (uint8_t)(five << 3 | five >> 2); }

static void tile_points(work *k, tile *t)
{
    const int there = t->page < BACKDROP_PAGES && k->page[t->page].px && t->u + t->size <= PAGE && t->v + t->size <= PAGE;
    if (!there || (k->page[t->page].bytes == 1 && !k->palettes))
        return;
    t->palette = clamped(t->palette, k->palettes ? k->palettes : 1);
    if (!(t->rgba = some(k, (size_t)(t->size * t->size * 4))) || !(t->from = some(k, (size_t)(t->size * t->size * 4) * sizeof(int))))
        return;
    for (int i = 0; i < t->size * t->size * 4; i++)
        t->from[i] = NOT_YET;
    for (int y = 0; y < t->size; y++)
        for (int x = 0; x < t->size; x++) {
            const int at = (t->v + y) * PAGE + t->u + x;
            uint8_t *to = t->rgba + (y * t->size + x) * 4;
            if (k->page[t->page].bytes == 1) {
                const int i = k->page[t->page].px[at], c = k->palette[t->palette][i];
                to[0] = eight(c & 31);
                to[1] = eight(c >> 5 & 31);
                to[2] = eight(c >> 10 & 31);
                to[3] = i || !k->has_none[t->palette] ? 255 : 0;
            } else {
                const int c = u16_at(k->page[t->page].px + at * 2);
                to[0] = eight(c >> 11);
                to[1] = eight(c >> 6 & 31);
                to[2] = eight(c & 31);
                to[3] = c ? 255 : 0;
            }
            if (!to[3])
                memset(to, 0, 3);
        }
}

/* ---- a view: what the two fixed layers show in a part of the plane ------------------------------------------------ */
typedef struct view {
    int x, y, w, h;
    uint8_t *rgb;
    int *top;                                    /* the tile seen at each point, -1: none */
    int *seen;                                   /* the same for each square, by the tiles' smoothed outlines */
} view;

/* what scripts have on: of one group one picture, and of the others the first or none. */
typedef struct state { int group, mask, others; } state;

static int is_on(const work *k, const tile *t, const state *s)
{
    return t->rgba && (!t->group || (t->group == s->group ? t->mask == s->mask : s->others && t->mask == k->first[t->group]));
}

static int meets(const tile *t, int x, int y, int w, int h)
{
    return t->x < x + w && t->x + t->size > x && t->y < y + h && t->y + t->size > y;
}

/* Whether one picture was cut into these two: the PlayStation has one depth for it. (The PC's differ a little from tile to
 * tile.) */
static int is_of_one(const tile *a, const tile *b)
{
    return a->layer == b->layer && a->blends == b->blends && a->group == b->group && a->mask == b->mask
        && (a->far_ == b->far_ || (a->depth == b->depth && !a->blends));
}

enum { EDGE = 2, WINDOW = 32 + 2 * EDGE };

/* What a tile's picture has drawn in it and round it, 1 for a point. Where the picture has no tile it goes on as at the
 * edge: its tiles' borders are no outline. */
static void window(const work *k, const tile *t, const int *list, int n, uint8_t has[WINDOW][WINDOW])
{
    enum { NONE = 2 };
    const int s = t->size;
    memset(has, NONE, WINDOW * WINDOW);
    for (int i = 0; i < n; i++) {
        const tile *o = &k->t[list[i]];
        const int dx = o->x - t->x, dy = o->y - t->y;
        if (abs(dx) >= s + EDGE || abs(dy) >= s + EDGE || !is_of_one(t, o))
            continue;
        for (int y = 0; y < o->size; y++)
            for (int x = 0; x < o->size; x++) {
                const int wx = dx + x + EDGE, wy = dy + y + EDGE;
                if (wx >= 0 && wy >= 0 && wx < s + 2 * EDGE && wy < s + 2 * EDGE && has[wy][wx] != 1)
                    has[wy][wx] = o->rgba[(y * o->size + x) * 4 + 3] != 0;
            }
    }
    for (int wy = 0; wy < s + 2 * EDGE; wy++)
        for (int wx = 0; wx < s + 2 * EDGE; wx++) {
            const int x = clamped(wx - EDGE, s) + EDGE, y = clamped(wy - EDGE, s) + EDGE;
            if (has[wy][wx] == NONE)
                has[wy][wx] = has[y][wx] != NONE ? has[y][wx] : has[wy][x] != NONE ? has[wy][x] : has[y][x];
        }
}

/* How much of a square is covered, when the steps of an outline are smoothed: a bell over the points round it, .55 of a
 * point wide. list: the tiles that are shown with this one. */
static void outline(work *k, tile *t, const int *list, int n)
{
    static const float bell[2][5] = { { .0115f, .3132f, .5890f, .0856f, .0007f }, { .0007f, .0856f, .5890f, .3132f, .0115f } };
    const int s = t->size;
    uint8_t has[WINDOW][WINDOW];
    if (!(t->cover = some(k, (size_t)(s * s * 4))))
        return;
    window(k, t, list, n, has);
    for (int y = 0; y < s; y++)
        for (int x = 0; x < s; x++) {
            const int own = t->rgba[(y * s + x) * 4 + 3] != 0, other = has[y + EDGE][x + EDGE];
            int all = 0, kept = 0, square[4], near_ = own;
            float line[5][2];
            for (int j = 0; j < 5; j++) {
                line[j][0] = line[j][1] = 0;
                for (int i = 0; i < 5; i++) {
                    const int on = has[y + j][x + i], px = x + i - EDGE, py = y + j - EDGE;
                    const int in = px >= 0 && px < s && py >= 0 && py < s;
                    near_ |= in ? t->rgba[(py * s + px) * 4 + 3] != 0 : on;
                    all += on;
                    line[j][0] += bell[0][i] * (float)on;
                    line[j][1] += bell[1][i] * (float)on;
                }
            }
            for (int q = 0; q < 4; q++) {
                float sum = 0;
                for (int j = 0; all && all < 25 && j < 5; j++)
                    sum += bell[q >> 1][j] * line[j][q & 1];
                kept |= square[q] = all == 25 || sum > .5f;
            }
            if (!kept)                           /* a point that stands by itself, or a line as thin, is not smoothed away */
                square[0] = square[1] = square[2] = square[3] = own;
            for (int q = 0; q < 4; q++)          /* another tile of this outline may lie in the same place: its points are not this one's */
                t->cover[(y * 2 + (q >> 1)) * s * 2 + x * 2 + (q & 1)] = square[q] && (own || (near_ && !other)) ? 255 : 0;
        }
}

static void view_free(view *v)
{
    free(v->rgb);
    free(v->top);
    free(v->seen);
    memset(v, 0, sizeof *v);
}

/* the squares of a tile that lie in the view: for each, its number in the tile and its place in the view */
#define EACH_SQUARE(v, t, at, to)                                                                                        \
    for (int y_ = 0, at = 0; y_ < (t)->size * 2; y_++)                                                                    \
        for (int x_ = 0, to; x_ < (t)->size * 2; x_++, at++)                                                              \
            if (((t)->y - (v)->y) * 2 + y_ >= 0 && ((t)->y - (v)->y) * 2 + y_ < (v)->h * 2 && ((t)->x - (v)->x) * 2 + x_ >= 0 && \
                ((t)->x - (v)->x) * 2 + x_ < (v)->w * 2 && (to = (((t)->y - (v)->y) * 2 + y_) * (v)->w * 2 + ((t)->x - (v)->x) * 2 + x_, 1))

/* Colour spreads a few points into what is not drawn round a picture that stands for itself, so that no dark seam comes
 * along its edge. */
static void spread(work *k, view *v, int points)
{
    const int w = v->w, h = v->h;
    int *new = some(k, (size_t)w * (size_t)h * sizeof(int));
    for (int step = 0; new && step < points; step++) {
        for (int i = 0; i < w * h; i++) {
            const int x = i % w, y = i / w, beside[4] = { x ? i - 1 : i, x + 1 < w ? i + 1 : i, y ? i - w : i, y + 1 < h ? i + w : i };
            int sum[3] = { 0, 0, 0 }, n = 0;
            new[i] = v->top[i];
            if (v->top[i] >= 0)
                continue;
            for (int b = 0; b < 4; b++)
                if (v->top[beside[b]] >= 0) {
                    for (int c = 0; c < 3; c++)
                        sum[c] += v->rgb[beside[b] * 3 + c];
                    n++;
                }
            for (int c = 0; n && c < 3; c++)
                v->rgb[i * 3 + c] = (uint8_t)(sum[c] / n);
            new[i] = n ? 1 << 30 : -1;
        }
        memcpy(v->top, new, (size_t)w * (size_t)h * sizeof(int));
    }
    free(new);
}

/* Tiles that are a picture of their own on nothing. Where two of them lie in one place the later one waits for a picture
 * more; after a few it keeps its points. */
static view put(work *k, const state *s, int x, int y, int w, int h)      /* the picture, put together of its tiles */
{
    view v = { x, y, w, h, NULL, NULL, NULL };
    const size_t points = (size_t)w * (size_t)h;
    int *on = some(k, (size_t)k->solids * sizeof(int)), n = 0;
    v.rgb = some(k, points * 3);
    v.top = some(k, points * sizeof(int));
    v.seen = some(k, points * 4 * sizeof(int));
    if (k->failed)
        goto out;
    memset(v.top, 255, points * sizeof(int));
    memset(v.seen, 255, points * 4 * sizeof(int));
    for (int i = 0; i < k->solids; i++)
        if (is_on(k, &k->t[k->solid[i]], s) && meets(&k->t[k->solid[i]], x, y, w, h))
            on[n++] = k->solid[i];
    for (int i = 0; i < n; i++) {
        const tile *t = &k->t[on[i]];
        for (int py = 0; py < t->size; py++)
            for (int px = 0; px < t->size; px++) {
                const int ax = t->x + px - x, ay = t->y + py - y;
                const uint8_t *c = t->rgba + (py * t->size + px) * 4;
                if (!c[3] || ax < 0 || ay < 0 || ax >= w || ay >= h)
                    continue;
                memcpy(v.rgb + ((size_t)ay * (size_t)w + (size_t)ax) * 3, c, 3);
                v.top[ay * w + ax] = on[i];
            }
    }
    for (int i = 0; i < n && !k->failed; i++)
        if (!k->t[on[i]].cover)
            outline(k, &k->t[on[i]], on, n);
    if (k->failed)
        goto out;
    for (int i = 0; i < n; i++) {
        const tile *t = &k->t[on[i]];
        EACH_SQUARE(&v, t, at, to)
            if (t->cover[at])
                v.seen[to] = on[i];
    }
    /* where the outlines of two pieces leave a gap between them, the nearer one fills it */
    for (int i = 0; i < n; i++) {
        tile *t = &k->t[on[i]];
        EACH_SQUARE(&v, t, at, to)
            if (v.seen[to] < 0 && v.top[to / (w * 2) / 2 * w + to % (w * 2) / 2] == on[i]) {
                t->cover[at] = 255;
                v.seen[to] = on[i];
            }
    }
out:
    free(on);
    return v;
}

static view look(work *k, const state *s, int x, int y, int w, int h)     /* the same to be drawn */
{
    view v = put(k, s, x, y, w, h);
    const size_t size = (size_t)w * (size_t)h * sizeof(int);
    int *top = some(k, size);
    if (!k->failed) {                            /* where nothing is a sky that moves by itself may be, not black */
        memcpy(top, v.top, size);
        spread(k, &v, 4);
        memcpy(v.top, top, size);
    }
    free(top);
    return v;
}

/* ---- what has to be drawn ------------------------------------------------------------------------------------------ */
typedef struct rect { int x0, y0, x1, y1; } rect;

static int near_by(const rect *a, const rect *b, int gap)
{
    return a->x0 < b->x1 + gap && b->x0 < a->x1 + gap && a->y0 < b->y1 + gap && b->y0 < a->y1 + gap;
}

static void widen(rect *a, const rect *b)
{
    a->x0 = b->x0 < a->x0 ? b->x0 : a->x0;
    a->y0 = b->y0 < a->y0 ? b->y0 : a->y0;
    a->x1 = b->x1 > a->x1 ? b->x1 : a->x1;
    a->y1 = b->y1 > a->y1 ? b->y1 : a->y1;
}

/* rectangles nearer to each other than gap become one; how many are left */
static int joined(rect *r, int n, int gap)
{
    for (int again = 1; again;) {
        again = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (near_by(&r[i], &r[j], gap)) {
                    widen(&r[i], &r[j]);
                    r[j--] = r[--n];
                    again = 1;
                }
    }
    return n;
}

static rect around(const tile *t) { return (rect){ t->x, t->y, t->x + t->size, t->y + t->size }; }

static int new_crop(work *k, const view *v, rect r)
{
    crop *c;
    k->crop = more(k, k->crop, k->crops, &k->crop_room, sizeof *k->crop);
    if (k->failed)
        return OWN;
    c = &k->crop[k->crops];
    memset(c, 0, sizeof *c);
    c->x = r.x0;
    c->y = r.y0;
    c->w = r.x1 - r.x0;
    c->h = r.y1 - r.y0;
    if (!(c->rgb = some(k, (size_t)c->w * (size_t)c->h * 3)))
        return OWN;
    for (int y = 0; y < c->h; y++)
        memcpy(c->rgb + (size_t)y * (size_t)c->w * 3, v->rgb + ((size_t)(r.y0 - v->y + y) * (size_t)v->w + (size_t)(r.x0 - v->x)) * 3,
               (size_t)c->w * 3);
    return k->crops++;
}

/* The squares marked in the view are drawn from it, with the picture round them. mark: w x h points, 1: wanted */
enum { ROUND = 12 };                             /* points that the net sees beyond what is wanted of it */
static void draw_marked(work *k, const view *v, const uint8_t *mark, const int *list, int n)
{
    rect *r = some(k, (size_t)n * sizeof *r);
    int rects = 0;
    if (k->failed)
        goto out;
    for (int i = 0; i < n; i++) {
        const tile *t = &k->t[list[i]];
        rect own = { 1 << 30, 1 << 30, -(1 << 30), -(1 << 30) };
        for (int p = 0; p < t->size * t->size; p++) {
            const int ax = t->x + p % t->size - v->x, ay = t->y + p / t->size - v->y;
            if (ax >= 0 && ay >= 0 && ax < v->w && ay < v->h && mark[ay * v->w + ax])
                widen(&own, &(rect){ ax + v->x, ay + v->y, ax + v->x + 1, ay + v->y + 1 });
        }
        if (own.x0 < own.x1)
            r[rects++] = own;
    }
    rects = joined(r, rects, 2 * ROUND);
    for (int i = 0; i < rects && !k->failed; i++) {
        const rect want = r[i], all = { v->x, v->y, v->x + v->w, v->y + v->h };
        rect c = { want.x0 - ROUND, want.y0 - ROUND, want.x1 + ROUND, want.y1 + ROUND };
        int number;
        c.x0 = c.x0 < all.x0 ? all.x0 : c.x0;
        c.y0 = c.y0 < all.y0 ? all.y0 : c.y0;
        c.x1 = c.x1 > all.x1 ? all.x1 : c.x1;
        c.y1 = c.y1 > all.y1 ? all.y1 : c.y1;
        number = new_crop(k, v, c);
        for (int j = 0; j < n; j++) {
            tile *t = &k->t[list[j]];
            if (!meets(t, want.x0, want.y0, want.x1 - want.x0, want.y1 - want.y0))
                continue;
            EACH_SQUARE(v, t, at, to) {
                const int point = to / (v->w * 2) / 2 * v->w + to % (v->w * 2) / 2, x = point % v->w + v->x, y = point / v->w + v->y;
                if (t->from[at] == NOT_YET && v->seen[to] == list[j] && mark[point] && x >= want.x0 && x < want.x1 &&
                    y >= want.y0 && y < want.y1)
                    t->from[at] = number;
            }
        }
    }
out:
    free(r);
}

/* what of these tiles is seen in the view and has no drawing yet gets one. base: a view that is drawn whole as the first
 * crop; where that shows the same, its drawing serves */
static void draw_seen(work *k, const view *v, const view *base, const int *list, int n)
{
    enum { NEAR = 2 };
    uint8_t *mark = some(k, (size_t)v->w * (size_t)v->h), *other = NULL;
    if (k->failed)
        goto out;
    if (base) {
        if (!(other = some(k, (size_t)v->w * (size_t)v->h)))
            goto out;
        for (int y = 0; y < v->h; y++)
            for (int x = 0; x < v->w; x++) {
                const uint8_t *a = v->rgb + (y * v->w + x) * 3;
                const uint8_t *b = base->rgb + ((size_t)(y + v->y - base->y) * (size_t)base->w + (size_t)(x + v->x - base->x)) * 3;
                if (abs(a[0] - b[0]) > 2 || abs(a[1] - b[1]) > 2 || abs(a[2] - b[2]) > 2)
                    for (int j = y < NEAR ? 0 : y - NEAR; j <= y + NEAR && j < v->h; j++)
                        for (int i = x < NEAR ? 0 : x - NEAR; i <= x + NEAR && i < v->w; i++)
                            other[j * v->w + i] = 1;
            }
    }
    for (int i = 0; i < n; i++) {
        tile *t = &k->t[list[i]];
        EACH_SQUARE(v, t, at, to) {
            const int point = to / (v->w * 2) / 2 * v->w + to % (v->w * 2) / 2;
            if (t->from[at] != NOT_YET || v->seen[to] != list[i])
                continue;
            if (!other || other[point])
                mark[point] = 1;
            else
                t->from[at] = 0;
        }
    }
    draw_marked(k, v, mark, list, n);
out:
    free(mark);
    free(other);
}

static rect inside(const work *k, rect r)
{
    r.x0 = r.x0 < k->x ? k->x : r.x0;
    r.y0 = r.y0 < k->y ? k->y : r.y0;
    r.x1 = r.x1 > k->x + k->w ? k->x + k->w : r.x1;
    r.y1 = r.y1 > k->y + k->h ? k->y + k->h : r.y1;
    return r;
}

static int is_open(const tile *t)                /* a part of it still waits for a drawing */
{
    for (int i = 0; i < t->size * t->size * 4; i++)
        if (t->from[i] == NOT_YET && (!t->cover || t->cover[i]))
            return 1;
    return 0;
}

/* one picture of a group, with those of the others round it, and then what these hid of it */
static void draw_state(work *k, const view *base, int group, int mask)
{
    enum { AROUND = ROUND + 8 };
    int *list = some(k, (size_t)k->solids * sizeof(int)), *some_of = some(k, (size_t)k->solids * sizeof(int)), n = 0, rects;
    rect *r = some(k, (size_t)k->solids * sizeof *r);
    if (k->failed)
        goto out;
    for (int others = mask != k->first[group]; others >= 0; others--) {      /* the first one is in the whole picture */
        const state s = { group, mask, others };
        for (int i = n = 0; i < k->solids; i++) {
            const tile *t = &k->t[k->solid[i]];
            if (t->rgba && t->group == group && t->mask == mask && is_open(t)) {
                r[n] = around(t);
                list[n++] = k->solid[i];
            }
        }
        rects = joined(r, n, 2 * ROUND);
        for (int i = 0; i < rects && !k->failed; i++) {
            const rect a = inside(k, (rect){ r[i].x0 - AROUND, r[i].y0 - AROUND, r[i].x1 + AROUND, r[i].y1 + AROUND });
            int own = 0;
            view v;
            for (int j = 0; j < n; j++)
                if (meets(&k->t[list[j]], r[i].x0, r[i].y0, r[i].x1 - r[i].x0, r[i].y1 - r[i].y0))
                    some_of[own++] = list[j];
            v = look(k, &s, a.x0, a.y0, a.x1 - a.x0, a.y1 - a.y0);
            if (!k->failed)
                draw_seen(k, &v, others ? base : NULL, some_of, own);
            view_free(&v);
        }
    }
out:
    free(list);
    free(some_of);
    free(r);
}

/* What the tiles that are always there show, over the whole picture */
typedef struct shown {
    uint8_t *point;                              /* 1: in one picture or another, this is seen */
    uint8_t *square;                             /* 1: a smoothed outline of what can go leaves this to what is behind it */
} shown;

static void each_picture(work *k, void (*with)(work *, const view *, shown *), shown *of)       /* each that scripts can make */
{
    uint8_t done[256][256 / 8] = { { 0 } };
    for (int i = -1; i < k->solids && !k->failed; i++) {
        const tile *t = i < 0 ? NULL : &k->t[k->solid[i]];
        state s = { -1, 0, 1 };
        rect a = { k->x, k->y, k->x + k->w, k->y + k->h };
        view v;
        if (t) {
            if (!t->rgba || !t->group || (done[t->group][t->mask / 8] >> t->mask % 8 & 1))
                continue;
            done[t->group][t->mask / 8] |= (uint8_t)(1 << t->mask % 8);
            if (t->mask == k->first[t->group])   /* in the whole picture */
                continue;
            s = (state){ t->group, t->mask, 1 };
            /* where its tiles are, and those that they stand for */
            a = (rect){ 1 << 30, 1 << 30, -(1 << 30), -(1 << 30) };
            for (int j = i; j < k->solids; j++)
                if (k->t[k->solid[j]].rgba && k->t[k->solid[j]].group == s.group)
                    widen(&a, &(rect){ k->t[k->solid[j]].x - 2 * EDGE, k->t[k->solid[j]].y - 2 * EDGE,
                                       k->t[k->solid[j]].x + k->t[k->solid[j]].size + 2 * EDGE,
                                       k->t[k->solid[j]].y + k->t[k->solid[j]].size + 2 * EDGE });
            a = inside(k, a);
        }
        v = put(k, &s, a.x0, a.y0, a.x1 - a.x0, a.y1 - a.y0);
        if (!k->failed)
            with(k, &v, of);
        view_free(&v);
    }
}

static size_t place_of(const work *k, const view *v, int x, int y)
{
    return (size_t)(y + v->y - k->y) * (size_t)k->w + (size_t)(x + v->x - k->x);
}

static void note_points(work *k, const view *v, shown *of)
{
    for (int i = 0; i < v->w * v->h; i++)
        if (v->top[i] >= 0 && !k->t[v->top[i]].group)
            of->point[place_of(k, v, i % v->w, i / v->w)] = 1;
}

static void note_squares(work *k, const view *v, shown *of)
{
    for (int i = 0; i < v->w * v->h * 4; i++) {
        const int x = i % (v->w * 2), y = i / (v->w * 2), top = v->top[y / 2 * v->w + x / 2];
        if (top >= 0 && k->t[top].group && v->seen[i] >= 0 && !k->t[v->seen[i]].group)
            of->square[(size_t)(y + (v->y - k->y) * 2) * (size_t)k->w * 2 + (size_t)(x + (v->x - k->x) * 2)] = 1;
    }
}

/* Where a light ends along the edge of a piece, as it does where the piece has that light painted in, both keep the edge of
 * the original: a square that one leaves to the other would be dark, or lit twice. */
static int is_cut(const work *k, int x, int y)
{
    return k->cut && x >= k->x && y >= k->y && x < k->x + k->w && y < k->y + k->h && k->cut[(y - k->y) * k->w + x - k->x];
}

static void find_cuts(work *k, const view *v)    /* v: the whole picture */
{
    enum { NEAR = 2 };
    unsigned *lit = k->lit = some(k, (size_t)v->w * (size_t)v->h * sizeof *lit);
    k->cut = some(k, (size_t)v->w * (size_t)v->h);
    for (int i = 0; i < k->n && !k->failed; i++) {
        const tile *t = &k->t[i];
        for (int p = 0; t->rgba && t->blends && t->layer < 2 && p < t->size * t->size; p++) {
            const int x = t->x + p % t->size - v->x, y = t->y + p / t->size - v->y;
            if (t->rgba[p * 4 + 3] && x >= 0 && y >= 0 && x < v->w && y < v->h)
                lit[y * v->w + x] += (unsigned)(t->far_ * 64 + t->palette + t->group * 7919 + t->mask * 104729 + 1) * 2654435761u;
        }
    }
    for (int y = 0; y < v->h && !k->failed; y++)
        for (int x = 0; x < v->w; x++) {
            const int p = y * v->w + x;
            for (int j = 0; j < (2 * NEAR + 1) * (2 * NEAR + 1) && !k->cut[p]; j++) {
                const int q = clamped(y + j / (2 * NEAR + 1) - NEAR, v->h) * v->w + clamped(x + j % (2 * NEAR + 1) - NEAR, v->w);
                if (lit[p] != lit[q] && v->top[p] != v->top[q] &&
                    (v->top[p] < 0 || v->top[q] < 0 || !is_of_one(&k->t[v->top[p]], &k->t[v->top[q]])))
                    k->cut[p] = 1;
            }
        }
}

/* An outline is smoothed by half points: the nearer picture leaves one to what is behind it, or takes one. That must not
 * show what is not there. So it keeps its own where what is behind it is not seen beside it, or a dot of that would come
 * through, or of a character that stands between them; and it takes none from a picture that can go. */
static void mend(work *k, const view *v, shown *of)
{
    enum { NEAR = 2, LIKE = 48 };
    for (int i = 0; i < k->solids; i++) {
        tile *t = &k->t[k->solid[i]];
        if (!t->rgba || !t->cover || !meets(t, v->x, v->y, v->w, v->h))
            continue;
        EACH_SQUARE(v, t, at, to) {
            const int x = to % (v->w * 2) / 2, y = to / (v->w * 2) / 2, top = v->top[y * v->w + x], seen = v->seen[to];
            if (is_cut(k, x + v->x, y + v->y)) {
                t->cover[at] = t->rgba[(at / (t->size * 2) / 2 * t->size + at % (t->size * 2) / 2) * 4 + 3];
                continue;
            }
            if (seen == k->solid[i] && top >= 0 && top != seen && k->t[top].group && k->t[top].group != t->group &&
                !t->rgba[(at / (t->size * 2) / 2 * t->size + at % (t->size * 2) / 2) * 4 + 3])
                t->cover[at] = 0;
            if (top == k->solid[i] && seen >= 0 && seen != top && !is_of_one(t, &k->t[seen])) {
                const tile *o = &k->t[seen];
                const uint8_t *c = o->rgba + ((y + v->y - o->y) * o->size + x + v->x - o->x) * 4;
                int least = 256;
                for (int j = 0; j < (2 * NEAR + 1) * (2 * NEAR + 1); j++) {
                    const int px = x + j % (2 * NEAR + 1) - NEAR, py = y + j / (2 * NEAR + 1) - NEAR, p = py * v->w + px;
                    if (px < 0 || py < 0 || px >= v->w || py >= v->h || v->top[p] < 0 || !is_of_one(o, &k->t[v->top[p]]))
                        continue;
                    if (!c[3] || (!o->group && !of->point[place_of(k, v, x, y)]))
                        least = 0;               /* never seen: it gets the colour that is beside it */
                    else {
                        const int red = abs(c[0] - v->rgb[p * 3]), green = abs(c[1] - v->rgb[p * 3 + 1]), blue = abs(c[2] - v->rgb[p * 3 + 2]);
                        const int far = red > green ? red > blue ? red : blue : green > blue ? green : blue;
                        least = far < least ? far : least;
                    }
                }
                if (least > LIKE)
                    t->cover[at] = 255;
            }
        }
    }
}

/* the pure colours that the artists put where nothing is: green, cyan, blue, red, magenta, yellow */
static int is_filler(const uint8_t *c)
{
    int low = 0, high = 0;
    for (int i = 0; i < 3; i++) {
        low += c[i] <= 8;
        high += c[i] >= 247;
    }
    return low && high && low + high == 3;
}

/* green and cyan are never anything else, even where the original lets a point of them be seen */
static int is_green(const uint8_t *c) { return is_filler(c) && c[0] <= 8 && c[1] >= 247; }

/* what is beside it spreads over it; black where that is far */
static void cover_filler(work *k, view *v)
{
    spread(k, v, ROUND);
    for (int i = 0; i < v->w * v->h; i++)
        if (v->top[i] < 0 && is_green(v->rgb + i * 3))
            memset(v->rgb + i * 3, 0, 3);
}

/* Scripts turn the groups on and off in any mixture. So a tile may leave a square only to what is always there, or there
 * would be a hole while what should fill it is off. */
static void fill_holes(work *k)
{
    const view all = { k->x, k->y, k->w, k->h, NULL, NULL, NULL };
    uint8_t *always = some(k, (size_t)k->w * (size_t)k->h * 4);
    for (int i = 0; i < k->solids && !k->failed; i++) {
        const tile *t = &k->t[k->solid[i]];
        if (t->rgba && t->cover && !t->group)
            EACH_SQUARE(&all, t, at, to)
                always[to] |= t->cover[at];
    }
    for (int i = 0; i < k->solids && !k->failed; i++) {
        tile *t = &k->t[k->solid[i]];
        if (t->rgba && t->cover)
            EACH_SQUARE(&all, t, at, to)
                if (!always[to] && t->rgba[(at / (t->size * 2) / 2 * t->size + at % (t->size * 2) / 2) * 4 + 3])
                    t->cover[at] = 255;
    }
    free(always);
}

enum { HALO = 3 };                               /* points beside a thing that its drawing colours, too */

/* What stands beside a thing that can go is not drawn from the whole picture: a dark edge of the thing would stay on the wall
 * when it has gone. It gets a drawing without it. There the wall goes on, as it does behind the thing, or, where the field has
 * something else there that is never seen (often nothing but a colour), as it is beside it. So do the squares that the
 * thing's smoothed outline leaves to what is behind it.
 * v: the view without what can go */
static void draw_beside(work *k, const view *v, const shown *of, const int *list, int n)
{
    const size_t points = (size_t)v->w * (size_t)v->h;
    view c = *v;
    uint8_t *mark = some(k, points);
    c.rgb = some(k, points * 3);
    c.top = some(k, points * sizeof(int));
    c.seen = some(k, points * 4 * sizeof(int));
    if (!k->failed) {
        memcpy(c.rgb, v->rgb, points * 3);
        for (size_t i = 0; i < points; i++) {
            c.top[i] = of->point[i] && !is_filler(v->rgb + i * 3) ? v->top[i] : -1;
        }
        for (size_t at = 0; at < points * 4; at++) {
            const size_t i = at / ((size_t)v->w * 2) / 2 * (size_t)v->w + at % ((size_t)v->w * 2) / 2;
            c.seen[at] = of->point[i] || v->top[i] < 0 || of->square[at] ? v->seen[at] : -1;
        }
        for (int i = 0; i < n; i++) {
            const tile *t = &k->t[list[i]];
            EACH_SQUARE(v, t, at, to)
                if (t->from[at] == NOT_YET && c.seen[to] == list[i])
                    mark[to / (v->w * 2) / 2 * v->w + to % (v->w * 2) / 2] = 1;
        }
        spread(k, &c, 4);
        for (size_t i = 0; i < points; i++) {
            const uint8_t *a = c.rgb + i * 3, *b = v->rgb + i * 3;
            if (v->top[i] >= 0 && ((of->point[i] && !is_green(b)) || (!is_filler(b) &&
                (c.top[i] < 0 || (abs(a[0] - b[0]) < 40 && abs(a[1] - b[1]) < 40 && abs(a[2] - b[2]) < 40))))) {
                memcpy(c.rgb + i * 3, b, 3);
                c.top[i] = v->top[i];
            }
        }
        cover_filler(k, &c);
        if (!k->failed)
            draw_marked(k, &c, mark, list, n);
    }
    free(c.rgb);
    free(c.top);
    free(c.seen);
    free(mark);
}

/* the two fixed layers */
static void draw_solid(work *k)
{
    const state whole = { -1, 0, 1 }, none = { -1, 0, 0 };
    const size_t points = (size_t)k->w * (size_t)k->h;
    shown of = { some(k, points), some(k, points * 4) };
    uint8_t *near_ = some(k, points), done[256][256 / 8] = { { 0 } };
    view base = { 0 };
    int switched = 0;
    if (!k->failed) {
        base = put(k, &whole, k->x, k->y, k->w, k->h);
        if (!k->failed)
            find_cuts(k, &base);
        view_free(&base);
        each_picture(k, note_points, &of);
        each_picture(k, mend, &of);
        fill_holes(k);
        each_picture(k, note_squares, &of);
        base = look(k, &whole, k->x, k->y, k->w, k->h);
    }
    if (k->failed)
        goto out;
    new_crop(k, &base, (rect){ k->x, k->y, k->x + k->w, k->y + k->h });
    for (int i = 0; i < base.w * base.h; i++)
        if (base.top[i] >= 0 && k->t[base.top[i]].group) {
            const int x = i % base.w, y = i / base.w;
            for (int b = y < HALO ? 0 : y - HALO; b <= y + HALO && b < base.h; b++)
                for (int a = x < HALO ? 0 : x - HALO; a <= x + HALO && a < base.w; a++)
                    near_[b * base.w + a] = 1;
        }
    for (int i = 0; i < k->solids; i++) {
        tile *t = &k->t[k->solid[i]];
        switched |= t->group;
        if (!is_on(k, t, &whole))
            continue;
        EACH_SQUARE(&base, t, at, to)
            if (base.seen[to] == k->solid[i] && (t->group || !(near_[to / (base.w * 2) / 2 * base.w + to % (base.w * 2) / 2] || of.square[to])))
                t->from[at] = 0;
    }
    for (int i = 0; i < k->solids && !k->failed; i++) {
        const tile *t = &k->t[k->solid[i]];
        if (t->rgba && t->group && !(done[t->group][t->mask / 8] >> t->mask % 8 & 1)) {
            done[t->group][t->mask / 8] |= (uint8_t)(1 << t->mask % 8);
            draw_state(k, &base, t->group, t->mask);
        }
    }
    if (switched && !k->failed) {                /* what comes to light when everything that can go is gone */
        view v = look(k, &none, k->x, k->y, k->w, k->h);
        int *list = some(k, (size_t)k->solids * sizeof(int)), n = 0;
        for (int i = 0; list && i < k->solids; i++)
            if (!k->t[k->solid[i]].group && k->t[k->solid[i]].rgba && is_open(&k->t[k->solid[i]]))
                list[n++] = k->solid[i];
        if (!k->failed)
            draw_beside(k, &v, &of, list, n);
        for (int i = 0; !k->failed && i < v.w * v.h; i++)        /* a mixture of groups may show it, or what is beside it */
            if (is_green(v.rgb + i * 3))
                v.top[i] = -1;
        if (!k->failed)
            cover_filler(k, &v);
        if (!k->failed)
            draw_seen(k, &v, NULL, list, n);
        for (int i = 0; !k->failed && i < n; i++) {      /* a square that only the whole picture shows */
            tile *t = &k->t[list[i]];
            EACH_SQUARE(&base, t, at, to)
                if (t->from[at] == NOT_YET && base.seen[to] == list[i])
                    t->from[at] = 0;
        }
        free(list);
        view_free(&v);
    }
out:
    free(of.point);
    free(of.square);
    free(near_);
    view_free(&base);
}

/* A large light is put together of tiles that end side by side, in layers or groups of their own. So past the last tile
 * everything goes on as it is at its edge, or each would be drawn as if it faded there, and a dark seam would show. */
static void go_on(work *k, view *v, const int *list, int n)
{
    enum { POINTS = 12 };
    const int w = v->w, h = v->h;
    uint8_t *step = some(k, (size_t)w * (size_t)h);      /* 0: no tile is there */
    for (int j = 0; step && j < n; j++) {
        const tile *t = &k->t[list[j]];
        for (int y = 0; y < t->size; y++)
            memset(step + (size_t)(t->y - v->y + y) * (size_t)w + (size_t)(t->x - v->x), 1, (size_t)t->size);
    }
    for (int now = 2; step && now < 2 + POINTS; now++)
        for (int i = 0; i < w * h; i++) {
            const int x = i % w, y = i / w, beside[4] = { x ? i - 1 : i, x + 1 < w ? i + 1 : i, y ? i - w : i, y + 1 < h ? i + w : i };
            for (int b = 0; !step[i] && b < 4; b++)
                if (step[beside[b]] && step[beside[b]] < now) {
                    memcpy(v->rgb + i * 3, v->rgb + beside[b] * 3, 3);
                    step[i] = (uint8_t)now;
                }
        }
    free(step);
}

static void draw_alone(work *k, int *list, int n)
{
    enum { TIMES = 4, GAP = 8 };
    rect *r = some(k, (size_t)n * sizeof *r);
    int *now = some(k, (size_t)n * sizeof(int));
    for (int time = 0; time < TIMES && n && !k->failed; time++) {
        int rects, left = 0;
        for (int i = 0; i < n; i++)
            r[i] = around(&k->t[list[i]]);
        rects = joined(r, n, GAP);
        for (int i = 0; i < rects && !k->failed; i++) {
            view v = { r[i].x0, r[i].y0, r[i].x1 - r[i].x0, r[i].y1 - r[i].y0, NULL, NULL, NULL };
            const size_t points = (size_t)v.w * (size_t)v.h;
            int own = 0, number;
            v.rgb = some(k, points * 3);
            v.top = some(k, points * sizeof(int));
            if (!k->failed)
                memset(v.top, 255, points * sizeof(int));
            for (int j = 0; j < n && !k->failed; j++) {
                tile *t = &k->t[list[j]];
                int free_ = 1;
                if (t->cover || !meets(t, v.x, v.y, v.w, v.h))
                    continue;
                for (int p = 0; free_ && p < t->size * t->size; p++)
                    free_ = !t->rgba[p * 4 + 3] || v.top[(t->y - v.y + p / t->size) * v.w + t->x - v.x + p % t->size] < 0;
                for (int p = 0; free_ && p < t->size * t->size; p++)
                    if (t->rgba[p * 4 + 3]) {
                        const int to = (t->y - v.y + p / t->size) * v.w + t->x - v.x + p % t->size;
                        memcpy(v.rgb + to * 3, t->rgba + p * 4, 3);
                        v.top[to] = list[j];
                    }
                if (free_)
                    now[own++] = list[j];
            }
            if (!k->failed && own) {
                go_on(k, &v, now, own);
                spread(k, &v, 4);                /* a light, too: another one may begin where it ends */
                number = new_crop(k, &v, r[i]);
                for (int j = 0; j < own && !k->failed; j++) {
                    tile *o = &k->t[now[j]];
                    outline(k, o, now, own);
                    for (int s = 0; s < o->size * o->size * 4; s++) {
                        const int p = s / (o->size * 2) / 2 * o->size + s % (o->size * 2) / 2;
                        if (o->cover && o->blends) /* lights meet: a square that both leave would be dark, one that both take too light */
                            o->cover[s] = o->rgba[p * 4 + 3];
                        o->from[s] = number;
                    }
                }
            }
            view_free(&v);
        }
        for (int i = 0; i < n; i++)
            if (!k->t[list[i]].cover)
                list[left++] = list[i];
        n = left;
    }
    free(r);
    free(now);
}

/* whether two of them lie on each other, where only those of one depth and/or one palette count */
static int overlap(const work *k, const int *list, int n, int depth, int palette)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++) {
            const tile *a = &k->t[list[i]], *b = &k->t[list[j]];
            if (abs(a->x - b->x) < a->size && abs(a->y - b->y) < a->size && (!depth || a->far_ == b->far_)
                && (!palette || a->palette == b->palette))
                return 1;
        }
    return 0;
}

/* Lights that lie on each other are two pictures. Each is drawn whole: with tiles of both in one, the net would draw an
 * edge wherever they meet. A picture has one depth, or else one palette. */
static void draw_apart(work *k, int *list, int n)
{
    const int on = overlap(k, list, n, 0, 0), depth = on && (!overlap(k, list, n, 1, 0) || overlap(k, list, n, 0, 1)),
              palette = on && overlap(k, list, n, depth, 0);
    int *one = some(k, (size_t)n * sizeof(int));
    for (int i = 0; i < n && !k->failed; i++) {
        const int first = list[i];
        int m = 0;
        for (int j = i; first >= 0 && j < n; j++)
            if (list[j] >= 0 && (!depth || k->t[list[j]].far_ == k->t[first].far_)
                && (!palette || k->t[list[j]].palette == k->t[first].palette)) {
                one[m++] = list[j];
                list[j] = -1;
            }
        if (m)
            draw_alone(k, one, m);
    }
    free(one);
}

static void draw_others(work *k)
{
    int *list = some(k, (size_t)k->n * sizeof(int));
    uint8_t *taken = some(k, (size_t)k->n);
    for (int i = 0; i < k->n && !k->failed; i++) {
        const tile *a = &k->t[i];
        int n = 0;
        if (taken[i] || !a->rgba || (a->layer < 2 && !a->blends))
            continue;
        for (int j = i; j < k->n; j++) {
            const tile *b = &k->t[j];
            if (b->rgba && a->layer == b->layer && a->blends == b->blends && a->group == b->group && a->mask == b->mask) {
                taken[j] = 1;
                list[n++] = j;
            }
        }
        draw_apart(k, list, n);
    }
    free(list);
    free(taken);
}

/* ---- the net ------------------------------------------------------------------------------------------------------- */
static int is_dark(const crop *c, int x0, int y0, int x1, int y1)
{
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < c->h; y++)
        for (int x = x0 < 0 ? 0 : x0; x < x1 && x < c->w; x++) {
            const uint8_t *p = c->rgb + ((size_t)y * (size_t)c->w + (size_t)x) * 3;
            if (p[0] | p[1] | p[2])
                return 0;
        }
    return 1;
}

static int higher(const void *a, const void *b)
{
    const piece *p = a, *q = b;
    const int d = q->h + 2 * q->margin - p->h - 2 * p->margin;
    return d ? d : q->w - p->w;
}
static int by_frame(const void *a, const void *b) { return ((const piece *)a)->frame - ((const piece *)b)->frame; }

/* every crop in pieces that go into a run of the net, and for each its place in one */
static piece *pieces_of(work *k, const backdrop_net *net, int *count, int *frames)
{
    enum { LARGE = 16, SMALL = 6 };
    typedef struct shelf { int frame, y, h, x; } shelf;
    piece *p = NULL;
    shelf *s;
    int n = 0, room = 0, shelves = 0, bottom = 0;
    for (int i = 0; i < k->crops; i++) {
        crop *c = &k->crop[i];
        const int one = c->w <= net->w - 2 * SMALL && c->h <= net->h - 2 * SMALL, margin = one ? SMALL : LARGE;
        const int across = (c->w + net->w - 2 * margin - 1) / (net->w - 2 * margin), down = (c->h + net->h - 2 * margin - 1) / (net->h - 2 * margin);
        for (int j = 0; j < across * down; j++) {
            const int x = c->w * (j % across) / across, y = c->h * (j / across) / down;
            const int w = c->w * (j % across + 1) / across - x, h = c->h * (j / across + 1) / down - y;
            if (is_dark(c, x - margin, y - margin, x + w + margin, y + h + margin))
                continue;
            p = more(k, p, n, &room, sizeof *p);
            if (k->failed)
                return p;
            p[n++] = (piece){ i, x, y, w, h, margin, 0, 0, 0 };
            c->left++;
        }
    }
    *count = n;
    *frames = 0;
    if (!(s = some(k, (size_t)n * sizeof *s)))
        return p;
    if (n)
        qsort(p, (size_t)n, sizeof *p, higher);
    for (int i = 0; i < n; i++) {
        const int w = p[i].w + 2 * p[i].margin, h = p[i].h + 2 * p[i].margin;
        int j = 0;
        while (j < shelves && (s[j].h < h || s[j].x + w > net->w))
            j++;
        if (j == shelves) {
            if (!*frames || bottom + h > net->h) {
                ++*frames;
                bottom = 0;
            }
            s[shelves++] = (shelf){ *frames - 1, bottom, h, 0 };
            bottom += h;
        }
        p[i].frame = s[j].frame;
        p[i].at_x = s[j].x;
        p[i].at_y = s[j].y;
        s[j].x += w;
    }
    free(s);
    if (n)
        qsort(p, (size_t)n, sizeof *p, by_frame);
    return p;
}

static void give(const backdrop_net *net, const crop *c, const piece *p)
{
    for (int y = 0; y < p->h + 2 * p->margin; y++) {
        const uint8_t *line = c->rgb + (size_t)clamped(p->y + y - p->margin, c->h) * (size_t)c->w * 3;
        float *to = net->input + ((size_t)(p->at_y + y) * (size_t)net->w + (size_t)p->at_x) * 4;
        for (int x = 0; x < p->w + 2 * p->margin; x++, to += 4) {
            const uint8_t *from = line + clamped(p->x + x - p->margin, c->w) * 3;
            to[0] = (float)from[0] * (1 / 255.f);
            to[1] = (float)from[1] * (1 / 255.f);
            to[2] = (float)from[2] * (1 / 255.f);
        }
    }
}

/* the net makes 4 x 4 dots of a point; a square is the mean of 2 x 2 of them */
static void take(const backdrop_net *net, crop *c, const piece *p, const float *light, const float *colour)
{
    const int across = net->w * 4;
    for (int y = 0; y < p->h * 2; y++)
        for (int x = 0; x < p->w * 2; x++) {
            const int nx = (p->at_x + p->margin) * 2 + x, ny = (p->at_y + p->margin) * 2 + y;
            const float *l = light + (size_t)(ny * 2) * (size_t)across + (size_t)(nx * 2), *q = colour + ((size_t)ny * (size_t)net->w * 2 + (size_t)nx) * 2;
            const float a = (l[0] + l[1] + l[across] + l[across + 1]) * .25f, r = a + 1.402f * q[1], b = a + 1.772f * q[0];
            float *to = c->big + ((size_t)(p->y * 2 + y) * (size_t)c->w * 2 + (size_t)(p->x * 2 + x)) * 3;
            to[0] = r;
            to[1] = (a - .299f * r - .114f * b) * (1 / .587f);
            to[2] = b;
        }
}

/* ---- its colour and its texture ---------------------------------------------------------------------------------------- */
/* a bell so many points wide over each point of a plane; what is beyond an edge is as the edge */
static void blur(float *a, int w, int h, float wide, float *room)
{
    enum { MOST = 24 };
    float bell[MOST + 1], sum = 0;
    const int far = (int)(wide * 3 + .5f) < MOST ? (int)(wide * 3 + .5f) : MOST;
    for (int i = 0; i <= far; i++)
        sum += (bell[i] = expf(-(float)(i * i) / (2 * wide * wide))) * (i ? 2 : 1);
    for (int i = 0; i <= far; i++)
        bell[i] /= sum;
    for (int y = 0; y < h; y++) {
        float *to = room + (size_t)y * (size_t)w;
        const float *from = a + (size_t)y * (size_t)w;
        for (int x = 0; x < w; x++)
            to[x] = from[x] * bell[0];
        for (int i = 1; i <= far; i++) {
            const float *up = a + (size_t)clamped(y - i, h) * (size_t)w, *down = a + (size_t)clamped(y + i, h) * (size_t)w;
            const float part = bell[i];
            for (int x = 0; x < w; x++)
                to[x] += (up[x] + down[x]) * part;
        }
    }
    for (int y = 0; y < h; y++) {
        float *to = a + (size_t)y * (size_t)w;
        const float *from = room + (size_t)y * (size_t)w;
        for (int x = 0; x < w; x++)
            to[x] = from[x] * bell[0];
        for (int i = 1; i <= far; i++) {
            const float part = bell[i];
            int x = 0;
            for (; x < i && x < w; x++)
                to[x] += (from[0] + from[clamped(x + i, w)]) * part;
            for (; x < w - i; x++)
                to[x] += (from[x - i] + from[x + i]) * part;
            for (; x < w; x++)
                to[x] += (from[clamped(x - i, w)] + from[w - 1]) * part;
        }
    }
}

static float ramp(float v, float from, float to)
{
    v = (v - from) / (to - from);
    v = v < 0 ? 0 : v > 1 ? 1 : v;
    return v * v * (3 - 2 * v);
}

static float light_of(const float *c) { return .299f * c[0] + .587f * c[1] + .114f * c[2]; }

/* each point's mean over its four squares */
static void made_small(const crop *c, float *low)
{
    const size_t line = (size_t)c->w * 6;
    for (int y = 0; y < c->h; y++)
        for (int x = 0; x < c->w; x++) {
            const float *q = c->big + (size_t)(y * 2) * line + (size_t)(x * 6);
            for (int i = 0; i < 3; i++)
                *low++ = (q[i] + q[i + 3] + q[line + (size_t)i] + q[line + (size_t)i + 3]) * .25f;
        }
}

/* Over any few points the drawing has the light and colour of the original. And no point of it is much lighter or darker than
 * the original is anywhere round it: the net makes clear lines of traces that were too faint to be seen. */
static void hold(crop *c, const float *low, float *a, float *room)
{
    const float MORE = 1.25f, OVER = .03f;
    const int w = c->w, h = c->h;
    for (int i = 0; i < 3; i++) {
        for (int p = 0; p < w * h; p++)
            a[p] = (float)c->rgb[p * 3 + i] * (1 / 255.f) - low[p * 3 + i];
        blur(a, w, h, 1.5f, room);
        for (int p = 0; p < w * h; p++) {
            const int px = p % w, py = p / w;
            int least = 255, most = 0;
            float low_end, high_end;
            for (int j = 0; j < 9; j++) {
                const int o = c->rgb[(clamped(py + j / 3 - 1, h) * w + clamped(px + j % 3 - 1, w)) * 3 + i];
                least = o < least ? o : least;
                most = o > most ? o : most;
            }
            low_end = 1 - ((float)(255 - least) * (MORE / 255) + OVER);
            high_end = (float)most * (MORE / 255) + OVER;
            low_end = low_end < 0 ? 0 : low_end;
            high_end = high_end > 1 ? 1 : high_end;
            for (int j = 0; j < 4; j++) {
                const int qx = clamped(px + (j & 1 ? 1 : -1), w), qy = clamped(py + (j & 2 ? 1 : -1), h);
                float *to = c->big + ((size_t)(py * 2 + j / 2) * (size_t)w * 2 + (size_t)(px * 2 + j % 2)) * 3 + i, v;
                v = *to + .5625f * a[p] + .1875f * (a[py * w + qx] + a[qy * w + px]) + .0625f * a[qy * w + qx];
                *to = v < low_end ? low_end : v > high_end ? high_end : v;
            }
        }
    }
}

static void reach(const float *a, float *most, float *least, int w, int h, float *room)
{
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            float up = -1e9f, down = 1e9f;
            for (int i = -2; i <= 2; i++) {
                const float v = a[y * w + clamped(x + i, w)];
                up = v > up ? v : up;
                down = v < down ? v : down;
            }
            room[y * w + x] = up;
            least[y * w + x] = down;
        }
    for (int x = 0; x < w; x++) {
        for (int y = 0; y < h; y++) {
            float up = -1e9f;
            for (int i = -2; i <= 2; i++) {
                const float v = room[clamped(y + i, h) * w + x];
                up = v > up ? v : up;
            }
            most[y * w + x] = up;
        }
    }
    memcpy(room, least, (size_t)w * (size_t)h * sizeof *room);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            float down = 1e9f;
            for (int i = -2; i <= 2; i++) {
                const float v = room[clamped(y + i, h) * w + x];
                down = v < down ? v : down;
            }
            least[y * w + x] = down;
        }
}

/* The net takes fine texture for noise and wipes it away. What the art has more than the drawing, in light and from point to
 * point, is put back on rough things such as plaster and rust, and not beside outlines. How much of it changes only slowly
 * from place to place, so that no patch stands alone. */
static void texture_back(crop *c, const float *low, float *a, float *b, float *keep, float *near, float *room)
{
    const int w = c->w, h = c->h, n = w * h;
    for (int p = 0; p < n; p++)
        near[p] = light_of(low + p * 3);
    for (int p = 0; p < n; p++)
        a[p] = b[p] = (.299f * c->rgb[p * 3] + .587f * c->rgb[p * 3 + 1] + .114f * c->rgb[p * 3 + 2]) * (1 / 255.f) - near[p];
    blur(b, w, h, 1.6f, room);
    for (int p = 0; p < n; p++)
        a[p] -= b[p];
    reach(near, b, keep, w, h, room);
    for (int p = 0; p < n; p++)
        near[p] = keep[p] = 1 - ramp((b[p] - keep[p]) / (b[p] + 24 / 255.f), .18f, .5f);
    blur(near, w, h, 1.2f, room);
    for (int p = 0; p < n; p++) {
        keep[p] = near[p] < keep[p] ? near[p] : keep[p];
        a[p] *= keep[p];
        b[p] = a[p] * a[p];
        keep[p] *= keep[p];
    }
    blur(b, w, h, 7, room);
    blur(keep, w, h, 7, room);
    for (int p = 0; p < n; p++) {
        const float rough = sqrtf(b[p] / (keep[p] > .05f ? keep[p] : .05f)), most = 10 / 255.f;
        float add = a[p] * .8f;
        add = (add > most ? most : add < -most ? -most : add) * ramp(rough, .8f / 255, 4 / 255.f);
        for (int q = 0; q < 4; q++) {
            float *to = c->big + ((size_t)(p / w * 2 + q / 2) * (size_t)w * 2 + (size_t)(p % w * 2 + q % 2)) * 3;
            to[0] += add;
            to[1] += add;
            to[2] += add;
        }
    }
}

static void finish(work *k, crop *c)
{
    const size_t n = (size_t)c->w * (size_t)c->h;
    float *room = some(k, n * 8 * sizeof(float));
    c->out = some(k, n * 12);
    if (room && c->out) {
        made_small(c, room);
        hold(c, room, room + 3 * n, room + 4 * n);
        made_small(c, room);
        texture_back(c, room, room + 3 * n, room + 4 * n, room + 5 * n, room + 6 * n, room + 7 * n);
        for (size_t i = 0; i < n * 12; i++) {
            const float v = c->big[i] * 255 + .5f;
            c->out[i] = (uint8_t)(v < 0 ? 0 : v > 255 ? 255 : v);
        }
    }
    free(room);
    free(c->big);
    free(c->rgb);
    c->big = NULL;
    c->rgb = NULL;
}

static int run(work *k, const backdrop_net *net, int (*stop)(void *), void *with, int *frames)
{
    int n = 0, ok = 1;
    piece *p = pieces_of(k, net, &n, frames);
    for (int i = 0; i < k->crops && !k->failed; i++)
        if (!k->crop[i].left)                    /* all black */
            k->crop[i].out = some(k, (size_t)k->crop[i].w * (size_t)k->crop[i].h * 12);
    for (int i = 0, end; i < n && ok && !k->failed; i = end) {
        const float *light, *colour;
        memset(net->input, 0, (size_t)net->w * (size_t)net->h * 4 * sizeof(float));
        for (end = i; end < n && p[end].frame == p[i].frame; end++)
            give(net, &k->crop[p[end].crop], &p[end]);
        ok = !(stop && stop(with)) && (light = net->run(net->model, &colour)) && colour;
        for (int j = i; j < end && ok && !k->failed; j++) {
            crop *c = &k->crop[p[j].crop];
            if (!c->big && !(c->big = some(k, (size_t)c->w * (size_t)c->h * 12 * sizeof(float))))
                break;
            take(net, c, &p[j], light, colour);
            if (!--c->left)
                finish(k, c);
        }
    }
    free(p);
    return ok && !k->failed;
}

static const uint8_t *square_of(const work *k, const tile *t, int q)     /* NULL: nothing is drawn there */
{
    const int s = t->size;
    const uint8_t *own = t->rgba + (q / (s * 2) / 2 * s + q % (s * 2) / 2) * 4;
    const crop *c = t->from[q] >= 0 ? &k->crop[t->from[q]] : NULL;
    if (t->cover ? !t->cover[q] || !(own[3] || c) : !own[3])
        return NULL;
    return c ? c->out + ((size_t)((t->y - c->y) * 2 + q / (s * 2)) * (size_t)c->w * 2 + (size_t)((t->x - c->x) * 2 + q % (s * 2))) * 3 : own;
}

/* Where other lights begin, the net mixes what is on both sides of the line. But what is dark there may be so only because
 * the light comes on top, so a square has no colour but its own side's. c: the square's, of the tile's point x, y */
static void keep_side(const work *k, const tile *t, int x, int y, uint8_t *c)
{
    const int px = t->x - k->x + x, py = t->y - k->y + y, s = t->size;
    int least[3] = { 255, 255, 255 }, most[3] = { 0, 0, 0 }, crosses = 0;
    if (!k->lit || px < 1 || py < 1 || px >= k->w - 1 || py >= k->h - 1 || !t->rgba[(y * s + x) * 4 + 3])
        return;
    for (int j = 0; j < 9; j++) {
        const int i = j % 3 - 1, l = j / 3 - 1, tx = x + i, ty = y + l;
        const uint8_t *o = t->rgba + (ty * s + tx) * 4;
        if (k->lit[py * k->w + px] != k->lit[(py + l) * k->w + px + i])
            crosses = 1;
        else if (tx >= 0 && ty >= 0 && tx < s && ty < s && o[3])
            for (int m = 0; m < 3; m++) {
                least[m] = o[m] < least[m] ? o[m] : least[m];
                most[m] = o[m] > most[m] ? o[m] : most[m];
            }
    }
    for (int m = 0; crosses && m < 3; m++)
        c[m] = (uint8_t)(c[m] < least[m] ? least[m] : c[m] > most[m] ? most[m] : c[m]);
}

/* ---- back on the pages --------------------------------------------------------------------------------------------------- */
static void lay(work *k, backdrop_drawn *out)
{
    backdrop_page *of[BACKDROP_PAGES] = { NULL };
    for (int i = 0; i < k->n && !k->failed; i++) {
        const tile *t = &k->t[i];
        const int s = t->size;
        backdrop_page *p;
        if (!t->rgba)
            continue;
        if (!(p = of[t->page])) {
#ifdef BACKDROP_CHECK
            out->of[out->pages] = t->page;
#endif
            p = of[t->page] = &out->page[out->pages++];
            p->art = some(k, ART * ART * 4);
            p->was = some(k, PAGE * PAGE * 4);
            if (k->page[t->page].bytes == 1)
                p->name = backdrop_name(k->page[t->page].px);
            else {
                p->name = 0x84222325cbf29ce4ull;
                for (int q = 0; q < PAGE * PAGE; q++) {
                    const int c = u16_at(k->page[t->page].px + q * 2);
                    p->name = hash(p->name, direct_part(c >> 11, c >> 6 & 31, c & 31));
                }
            }
            if (k->failed)
                return;
        }
        for (int q = 0; q < s * s; q++) {
            uint8_t *was = p->was + ((t->v + q / s) * PAGE + t->u + q % s) * 4;
            if (!t->rgba[q * 4 + 3])
                continue;
            p->mixed |= was[3] && was[3] != t->palette + 1;
            memcpy(was, t->rgba + q * 4, 3);
            was[3] = (uint8_t)(t->palette + 1);
        }
        for (int q = 0; q < s * s * 4; q++) {
            uint8_t *to = p->art + ((t->v * 2 + q / (s * 2)) * ART + t->u * 2 + q % (s * 2)) * 4;
            const uint8_t *from = square_of(k, t, q);
            memset(to, 0, 4);
            if (!from)
                continue;
            memcpy(to, from, 3);
            to[3] = 255;
            if (t->layer < 2)
                keep_side(k, t, q % (s * 2) / 2, q / (s * 2) / 2, to);
        }
    }
}

/* ---- all of it ------------------------------------------------------------------------------------------------------------- */
static const tile *s_sorted;                     /* backdrop_draw runs on one thread at a time */
static int farther(const void *a, const void *b)
{
    const tile *s = &s_sorted[*(const int *)a], *t = &s_sorted[*(const int *)b];
    return s->layer != t->layer && (!s->layer || !t->layer) ? s->layer - t->layer
         : s->depth != t->depth ? (s->depth > t->depth ? -1 : 1) : s->order - t->order;
}

static void sort_solid(work *k)
{
    enum { FAR = 4000 };                         /* blinst_2 has a tile put away at 10000 */
    rect all = { 1 << 30, 1 << 30, -(1 << 30), -(1 << 30) };
    k->solid = some(k, (size_t)k->n * sizeof(int));
    for (int i = 0; i < 256; i++)
        k->first[i] = 256;
    for (int i = 0; i < k->n && !k->failed; i++) {
        const tile *t = &k->t[i];
        const rect r = around(t);
        if (t->layer > 1 || t->blends || !t->rgba || abs(t->x) > FAR || abs(t->y) > FAR)
            continue;
        k->solid[k->solids++] = i;
        widen(&all, &r);
        if (t->mask < k->first[t->group])
            k->first[t->group] = t->mask;
    }
    if (k->solids) {
        s_sorted = k->t;
        qsort(k->solid, (size_t)k->solids, sizeof(int), farther);
        k->x = all.x0;
        k->y = all.y0;
        k->w = all.x1 - all.x0;
        k->h = all.y1 - all.y0;
    }
}

#ifdef BACKDROP_CHECK
/* the squares of the picture, as the game puts it together, that have a colour the original has nowhere round them */
static int odd_in(work *k, const state *s)
{
    enum { ODD = 64, SHOWN = 6 };
    view v = look(k, s, k->x, k->y, k->w, k->h);
    int odd = 0;
    for (int i = 0; i < k->solids && !k->failed; i++) {
        const tile *t = &k->t[k->solid[i]];
        if (!is_on(k, t, s))
            continue;
        EACH_SQUARE(&v, t, at, to) {
            const int x = to % (v.w * 2) / 2, y = to / (v.w * 2) / 2;
            const uint8_t *c = square_of(k, t, at);
            int least[3] = { 255, 255, 255 }, most[3] = { 0, 0, 0 }, n = 0, far = 0;
            if (v.seen[to] == k->solid[i] && !c && odd++ < SHOWN && getenv("ODD"))
                printf("  hole: %g %g, layer %d, view %d, own %d\n", k->x + to % (v.w * 2) * .5, k->y + to / (v.w * 2) * .5, t->layer, t->from[at],
                       t->rgba[(at / (t->size * 2) / 2 * t->size + at % (t->size * 2) / 2) * 4 + 3]);
            if (v.seen[to] != k->solid[i] || !c || is_green(v.rgb + (y * v.w + x) * 3))
                continue;
            for (int j = 0; j < 25; j++) {
                const int o = clamped(y + j / 5 - 2, v.h) * v.w + clamped(x + j % 5 - 2, v.w);
                for (int m = 0; v.top[o] >= 0 && m < 3; m++, n++) {
                    least[m] = v.rgb[o * 3 + m] < least[m] ? v.rgb[o * 3 + m] : least[m];
                    most[m] = v.rgb[o * 3 + m] > most[m] ? v.rgb[o * 3 + m] : most[m];
                }
            }
            for (int m = 0; n && m < 3; m++) {
                far = least[m] - c[m] > far ? least[m] - c[m] : far;
                far = c[m] - most[m] > far ? c[m] - most[m] : far;
            }
            if (far > ODD && odd++ < SHOWN && getenv("ODD"))
                printf("  odd by %d: %g %g, layer %d group %d mask %d, view %d, colour %d %d %d, original %d %d %d, tile's own %d %d %d %d\n", far,
                       k->x + to % (v.w * 2) * .5, k->y + to / (v.w * 2) * .5, t->layer, t->group, t->mask, t->from[at], c[0], c[1], c[2],
                       v.rgb[(y * v.w + x) * 3], v.rgb[(y * v.w + x) * 3 + 1], v.rgb[(y * v.w + x) * 3 + 2],
                       t->rgba[(y + v.y - t->y) * t->size * 4 + (x + v.x - t->x) * 4], t->rgba[(y + v.y - t->y) * t->size * 4 + (x + v.x - t->x) * 4 + 1],
                       t->rgba[(y + v.y - t->y) * t->size * 4 + (x + v.x - t->x) * 4 + 2], t->rgba[(y + v.y - t->y) * t->size * 4 + (x + v.x - t->x) * 4 + 3]);
        }
    }
    for (int to = 0; to < v.w * v.h * 4 && !k->failed; to++)
        if (v.seen[to] < 0 && v.top[to / (v.w * 2) / 2 * v.w + to % (v.w * 2) / 2] >= 0 && odd++ < SHOWN && getenv("ODD"))
            printf("  nothing: %g %g\n", k->x + to % (v.w * 2) * .5, k->y + to / (v.w * 2) * .5);
    view_free(&v);
    return odd;
}

/* Squares of a page that stay empty though the original has the point there, and nothing else that is always shown has a
 * drawing in their place: one looks through the backdrop there. For lights and the layers that move by themselves, whose
 * outlines are free, only those inside a picture count. */
static const uint8_t *laid(const backdrop_drawn *out, const tile *t, int at)
{
    for (int p = 0; p < out->pages; p++)
        if (out->of[p] == t->page)
            return out->page[p].art + ((size_t)(t->v * 2 + at / (t->size * 2)) * ART + (size_t)(t->u * 2 + at % (t->size * 2))) * 4;
    return NULL;
}

static int empty_squares(work *k, const backdrop_drawn *out)
{
    enum { SHOWN = 12 };
    const view all = { k->x, k->y, k->w, k->h, NULL, NULL, NULL };
    uint8_t *always = some(k, (size_t)k->w * (size_t)k->h * 4);
    int empty = 0;
    for (int i = 0; i < k->solids && !k->failed; i++) {
        const tile *t = &k->t[k->solid[i]];
        if (t->rgba && !t->group)
            EACH_SQUARE(&all, t, at, to)
                always[to] |= laid(out, t, at)[3];
    }
    for (int i = 0; i < k->n && !k->failed; i++) {
        const tile *t = &k->t[i];
        const int s = t->size, solid = t->layer < 2 && !t->blends;
        for (int at = 0; t->rgba && at < s * s * 4; at++) {
            const int x = at % (s * 2) / 2, y = at / (s * 2) / 2, px = t->x * 2 + at % (s * 2) - k->x * 2, py = t->y * 2 + at / (s * 2) - k->y * 2;
            int in = 1;
            if (!t->rgba[(y * s + x) * 4 + 3] || laid(out, t, at)[3])
                continue;
            for (int j = 0; j < 9 && !solid; j++) {
                const int a = x + j % 3 - 1, b = y + j / 3 - 1;
                in &= a >= 0 && b >= 0 && a < s && b < s && t->rgba[(b * s + a) * 4 + 3];
            }
            if (!in || (solid && (px < 0 || py < 0 || px >= k->w * 2 || py >= k->h * 2 || always[py * k->w * 2 + px])))
                continue;
            if (empty++ < SHOWN && getenv("ODD"))
                printf("  empty: %g %g, layer %d blends %d group %d mask %d, page %d at %d %d, from %d, own drawing %d\n", t->x + at % (s * 2) * .5,
                       t->y + at / (s * 2) * .5, t->layer, t->blends, t->group, t->mask, t->page, t->u + x, t->v + y, t->from[at], square_of(k, t, at) != NULL);
        }
    }
    free(always);
    return empty;
}

static int odd_squares(work *k)                  /* of the picture that has the most */
{
    uint8_t done[256][256] = { { 0 } };
    int odd = odd_in(k, &(state){ -1, 0, 1 }), one;
    for (int i = 0; i < k->solids; i++) {
        const tile *t = &k->t[k->solid[i]];
        if (t->rgba && t->group && !done[t->group][t->mask]++)
            if ((one = odd_in(k, &(state){ t->group, t->mask, 1 })) > odd)
                odd = one;
    }
    return odd;
}
#endif

int backdrop_draw(const uint8_t *file, size_t size, const backdrop_net *net, int (*stop)(void *), void *with, backdrop_drawn *out)
{
    work *k = calloc(1, sizeof *k);
    int done = 0;
    memset(out, 0, sizeof *out);
    if (!k)
        return 0;
    k->file = file;
    k->size = size;
    if (read_field(k)) {
        for (int i = 0; i < k->n && !k->failed; i++)
            tile_points(k, &k->t[i]);
        sort_solid(k);
        if (!k->failed && k->solids && k->w < 8192 && k->h < 8192)
            draw_solid(k);
        if (!k->failed)
            draw_others(k);
        if (!k->failed && k->crops && run(k, net, stop, with, &out->frames)) {
            lay(k, out);
#ifdef BACKDROP_CHECK
            out->odd = odd_squares(k);
            out->empty = empty_squares(k, out);
#endif
            done = !k->failed;
        }
        out->w = k->w;
        out->h = k->h;
        out->views = k->crops;
    }
    for (int i = 0; i < k->n; i++) {
        free(k->t[i].rgba);
        free(k->t[i].cover);
        free(k->t[i].from);
    }
    for (int i = 0; i < k->crops; i++) {
        free(k->crop[i].rgb);
        free(k->crop[i].big);
        free(k->crop[i].out);
    }
    free(k->t);
    free(k->solid);
    free(k->cut);
    free(k->lit);
    free(k->crop);
    free(k);
    if (!done)
        while (out->pages)
            backdrop_page_free(&out->page[--out->pages]);
    return done;
}

void backdrop_page_free(backdrop_page *p)
{
    free(p->art);
    free(p->was);
    p->art = p->was = NULL;
}
