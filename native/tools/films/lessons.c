/* lessons.c: lessons for the net that draws from five pictures: stretches of film whose clean large pictures are known.
 *
 * A lesson is made of large stills. The films are rendered, so the stills are moved about as a camera and what it sees
 * move: smoothly, nearer and further, and blurred along the way when it is quick. Shapes with soft or sharp edges cross
 * them, a picture turns into another, light, lettering and falling snow lie over it, and there are fades and cuts. The
 * snow teaches the net that what no other picture has may still be there. Every picture is made small, packed and
 * unpacked with the disc's own quantiser, and then goes through the game's own code: clean.h and motion.c. So the net
 * learns from what the game will give it, and what it is asked for never flickers.
 *
 * Built and called by kit.py. One call makes one lesson, always the same one for the same seed. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "clean.h"
#include "enlarge.h"
#include "motion.h"

typedef uint8_t u8;
typedef int16_t s16;
enum { S = 64, EDGE = 24, R = S + 2 * EDGE, T = 8, AROUND = 2, F = T + 2 * AROUND, HW = 1280, HH = 896, IN = 20 };
static unsigned long long seed;

static float rnd(void)
{
    seed ^= seed << 13;
    seed ^= seed >> 7;
    seed ^= seed << 17;
    return (float)((seed * 0x2545F4914F6CDD1DULL) >> 40) / 16777216.f;
}

static float span(float a, float b)
{
    return a + (b - a) * rnd();
}

static float normal(void)
{
    return sqrtf(-2 * logf(rnd() + 1e-7f)) * cosf(6.2831853f * rnd());
}

static int pickn(int n)
{
    return (int)(rnd() * n) % n;
}

typedef struct Still {
    const u8 *y, *c;
} Still;

static int mirror(int a, int n)
{
    int m = 2 * n;
    a %= m;
    if (a < 0)
        a += m;
    return a < n ? a : m - 1 - a;
}

static void cubic(float t, float w[4])
{
    w[0] = t * (t * (1 - .5f * t) - .5f);
    w[1] = t * t * (1.5f * t - 2.5f) + 1;
    w[2] = t * (t * (2 - 1.5f * t) + .5f);
    w[3] = t * t * (.5f * t - .5f);
}

static float at(const u8 *p, int w, int h, float x, float y)
{
    int i = (int)floorf(x), j = (int)floorf(y);
    float fx = x - i, fy = y - j;
    if (fx < 1e-3f && fy < 1e-3f)
        return p[mirror(j, h) * w + mirror(i, w)];
    float a[4], b[4], s = 0;
    cubic(fx, a);
    cubic(fy, b);
    for (int v = 0; v < 4; v++) {
        const u8 *q = p + mirror(j + v - 1, h) * w;
        float r = 0;
        for (int u = 0; u < 4; u++)
            r += a[u] * q[mirror(i + u - 1, w)];
        s += b[v] * r;
    }
    return s;
}
/* A layer: a still, the way it goes (large dots a frame), how it grows and turns, and on how many frames a drawing
 * stands. */
typedef struct Layer {
    Still s;
    float x, y, vx, vy, ax, ay, grow, turn;
    int hold, phase;
} Layer;

/* A second picture over the whole: what the first turns into, or light that is added to it. */
enum { NO_VEIL, TURNS, LIGHTS };

typedef struct Bump {
    float x, y, r, dx[F], dy[F];
} Bump;

typedef struct Shape {
    float x, y, rx, ry, turn, lobes, deep, where, line, soft;
    float ox[F], oy[F], vx, vy;
    int on[F];
} Shape;

typedef struct Scene {
    Layer back, front;
    int has_front, bumps;
    Bump bump[3];
    Shape shape;
    Layer veil;
    int veil_kind;
    float veil_part[F];
    int has_title;
    float title_part[F], title_x[F];
    float (*title)[4 * R];          /* how much of a dot the letters cover */
    float (*snow)[4 * R][4 * R];    /* how much of a dot the flakes cover, for each frame; NULL: none fall */
    float snow_light;
    float shutter;                  /* the part of a frame's time that it was open */
    float gain[F], lift[F];
} Scene;

static float drawing(const Layer *l, int t, float later)
{
    return l->hold == 1 ? (float)t + later : (float)((t + l->phase) / l->hold * l->hold - l->phase);
}

static void layer(Layer *l, const Still *stills, int n, float quick)
{
    float a = span(0, 6.2831853f), v = 0;
    float r = rnd();
    l->s = stills[pickn(n)];
    l->x = (float)pickn(HW);
    l->y = (float)pickn(HH);
    l->hold = 1;
    l->phase = 0;
    l->ax = l->ay = l->grow = l->turn = 0;
    if (r < quick) {
        v = 4 * expf(span(logf(.06f), logf(24.f)));
        if (rnd() < .6f)
            a = (float)pickn(4) * 1.5707963f;
        l->ax = span(-.04f, .04f) * v;
        l->ay = span(-.04f, .04f) * v;
        if (rnd() < .02f)
            l->hold = 1 + pickn(3);
    }
    if (r < quick * .5f) {
        l->grow = span(-.012f, .012f);
        l->turn = span(-.008f, .008f);
    }
    l->vx = v * cosf(a);
    l->vy = v * sinf(a);
    l->phase = pickn(l->hold);
}
static void steps(float *x, float *y,
                  float most) /* a mouth, an eye: another place every one to four frames, often back to the first */
{
    float cx = 0, cy = 0;
    int left = 0;
    for (int t = 0; t < F; t++) {
        if (left-- <= 0) {
            left = pickn(4);
            if (rnd() < .4f)
                cx = cy = 0;
            else {
                cx = span(-most, most);
                cy = span(-most, most);
            }
        }
        x[t] = cx;
        y[t] = cy;
    }
}

/* A head that turns, cloth, breath: smoothly there and back. */
static void sways(float *x, float *y, float most)
{
    float a = span(0, 6.28f), size = span(.2f, 1) * most, speed = span(.1f, .9f), at = span(0, 6.28f);
    for (int t = 0; t < F; t++) {
        x[t] = size * cosf(a) * sinf(speed * t + at);
        y[t] = size * sinf(a) * sinf(speed * t + at);
    }
}

static float stroke(float x, float y, const float *s)
{
    float dx = s[2] - s[0], dy = s[3] - s[1], k = ((x - s[0]) * dx + (y - s[1]) * dy) / (dx * dx + dy * dy + 1e-6f);
    k = fmaxf(0, fminf(1, k));
    return hypotf(x - s[0] - k * dx, y - s[1] - k * dy);
}

/* One to three lines of letters, each a few strokes between nine places. */
static void letters(float (*to)[4 * R])
{
    float high = span(18, 44), wide = high * span(.5f, .9f), thick = high * span(.06f, .13f);
    float left = span(-40, 150), top = span(40, 4 * R - 150);
    int rows = 1 + pickn(3);
    memset(to, 0, sizeof(float) * 16 * R * R);
    for (int row = 0; row < rows; row++)
        for (float x = left + span(0, 30); x < 4 * R && x < left + 340; x += wide + 2 * thick + 3) {
            float s[4][4], y = top + row * high * 1.6f;
            int strokes = 2 + pickn(3);
            if (rnd() < .15f)
                continue;
            for (int k = 0; k < strokes; k++)
                for (int e = 0; e < 4; e++)
                    s[k][e] = e % 2 ? y + .5f * high * pickn(3) : x + .5f * wide * pickn(3);
            for (int j = (int)(y - thick - 2); j < y + high + thick + 2; j++)
                for (int i = (int)(x - thick - 2); i < x + wide + thick + 2; i++) {
                    if (i < 0 || j < 0 || i >= 4 * R || j >= 4 * R)
                        continue;
                    for (int k = 0; k < strokes; k++)
                        to[j][i] = fmaxf(to[j][i], fmaxf(0, fminf(1, .5f + (thick - stroke(i, j, s[k])) * .7f)));
                }
        }
}

/* Snow, sparks, dust in the light: small, each on a way of its own, and there for as long as it takes to cross. */
static void flakes(float (*to)[4 * R][4 * R], float shutter)
{
    int count = (int)expf(span(logf(8), logf(260)));
    float a = span(0, 6.28f), v = expf(span(logf(1.5f), logf(70))), apart = span(.1f, .8f);
    float small = span(1.2f, 3), large = small + span(0, 5), faint = span(.1f, .6f);
    memset(to, 0, sizeof(float) * F * 16 * R * R);
    for (int n = 0; n < count; n++) {
        float vx = v * (cosf(a) + apart * normal()), vy = v * (sinf(a) + apart * normal());
        float x = span(0, 4 * R), y = span(0, 4 * R), thick = span(small, large), part = span(faint, 1);
        for (int t = 0; t < F; t++) {
            float cx = x + vx * (t - F / 2), cy = y + vy * (t - F / 2);     /* round and round, so none run out */
            cx -= floorf(cx / (4 * R)) * 4 * R;
            cy -= floorf(cy / (4 * R)) * 4 * R;
            float way[4] = {cx - .5f * shutter * vx, cy - .5f * shutter * vy, cx + .5f * shutter * vx,
                            cy + .5f * shutter * vy};
            float shows = part * fminf(1, 2 * thick / (2 * thick + shutter * hypotf(vx, vy)) * 1.6f);
            int left = (int)(fminf(way[0], way[2]) - thick - 2), right = (int)(fmaxf(way[0], way[2]) + thick + 2);
            int top = (int)(fminf(way[1], way[3]) - thick - 2), foot = (int)(fmaxf(way[1], way[3]) + thick + 2);
            for (int j = top < 0 ? 0 : top; j < 4 * R && j <= foot; j++)
                for (int i = left < 0 ? 0 : left; i < 4 * R && i <= right; i++) {
                    float at_all = fmaxf(0, fminf(1, .5f + (thick - stroke(i, j, way)) * .45f));
                    to[t][j][i] = fmaxf(to[t][j][i], shows * at_all);
                }
        }
    }
}

/* A part that stays, or comes or goes over the frames. */
static void parts(float *part, float most)
{
    float at = span(0, 1), step = rnd() < .3f ? 0 : span(-.14f, .14f);
    for (int t = 0; t < F; t++)
        part[t] = most * fmaxf(0, fminf(1, at + step * (t - F / 2)));
}

static void scene(Scene *c, const Still *stills, int n, float (*title)[4 * R], float (*snow)[4 * R][4 * R])
{
    memset(c, 0, sizeof *c);
    float kind = rnd();
    layer(&c->back, stills, n, kind < .35f ? 0.f : .9f);
    c->shutter = rnd() < .5f ? span(.2f, .7f) : 0;
    if (rnd() < .22f) {
        c->snow = snow;
        c->snow_light = span(120, 255);
        flakes(snow, c->shutter > 0 ? c->shutter : .3f);
    }
    if (rnd() < .3f) {
        c->veil_kind = rnd() < .6f ? TURNS : LIGHTS;
        layer(&c->veil, stills, n, .6f);
        parts(c->veil_part, c->veil_kind == TURNS ? 1 : .7f);
    }
    if (rnd() < .2f) {
        float drift = rnd() < .3f ? span(-6, 6) : 0;
        c->has_title = 1;
        c->title = title;
        letters(title);
        parts(c->title_part, 1);
        for (int t = 0; t < F; t++)
            c->title_x[t] = drift * (t - F / 2);
    }
    if (rnd() < .55f) {
        c->bumps = 1 + pickn(3);
        for (int i = 0; i < c->bumps; i++) {
            Bump *b = &c->bump[i];
            b->x = span(.2f, .8f) * 4 * R;
            b->y = span(.2f, .8f) * 4 * R;
            b->r = span(16, 90);
            (rnd() < .7f ? sways : steps)(b->dx, b->dy, fminf(14, .3f * b->r));
        }
    }
    if (rnd() < .5f) {
        Shape *s = &c->shape;
        c->has_front = 1;
        layer(&c->front, stills, n, .4f);
        s->x = span(.25f, .75f) * 4 * R;
        s->y = span(.25f, .75f) * 4 * R;
        s->rx = span(16, 150);
        s->ry = span(16, 150);
        s->turn = span(0, 3.14f);
        s->lobes = (float)(2 + pickn(5));
        s->deep = span(0, .35f);
        s->where = span(0, 6.28f);
        s->line = rnd() < .1f ? span(2.5f, 7) : 0;
        s->soft = rnd() < .5f ? 1 : expf(span(0, logf(24.f)));
        float a = span(0, 6.28f), v = rnd() < .6f ? 4 * expf(span(logf(.2f), logf(14.f))) : 0;
        int hold = rnd() < .02f ? 2 : 1, ph = pickn(hold), blink = rnd() < .08f, left = 0, on = 1;
        s->vx = hold == 1 ? v * cosf(a) : 0;
        s->vy = hold == 1 ? v * sinf(a) : 0;
        for (int t = 0; t < F; t++) {
            int d = (t + ph) / hold * hold;
            s->ox[t] = v * cosf(a) * (d - F / 2);
            s->oy[t] = v * sinf(a) * (d - F / 2);
            if (blink && left-- <= 0) {
                left = 1 + pickn(3);
                on = !on;
            }
            s->on[t] = on;
        }
    }
    float g = 1, l = 0, dg = 0, dl = 0;
    if (rnd() < .35f) {
        g = span(.3f, 1.1f);
        dg = span(-.09f, .09f);
        l = span(0, 60) * (rnd() < .3f);
        dl = l ? span(-9, 9) : 0;
    }
    for (int t = 0; t < F; t++) {
        c->gain[t] = fmaxf(0, g + dg * t);
        c->lift[t] = l + dl * t;
    }
}

static void place(const Layer *l, int t, float later, float x, float y, float *u, float *v)
{
    float d = drawing(l, t, later), g = 1 + l->grow * d, a = l->turn * d, cx = x - 2 * R, cy = y - 2 * R;
    if (l->grow != 0 || l->turn != 0) {
        float co = cosf(a), si = sinf(a), q = g * (co * cx - si * cy);
        cy = g * (si * cx + co * cy);
        cx = q;
    }
    float mx = l->x + l->vx * d + .5f * l->ax * d * d, my = l->y + l->vy * d + .5f * l->ay * d * d;
    if (l->vx == 0 && l->vy == 0) {
        mx = roundf(mx);
        my = roundf(my);
    }
    *u = cx + mx;
    *v = cy + my;
}
/* The picture at large place x, y (dot centres are whole numbers): brightness, or colour at half the size. */
static float cover(const Scene *c, int t, float later, float x, float y, float *ink)
{
    const Shape *s = &c->shape;
    *ink = 0;
    if (!c->has_front || !s->on[t])
        return 0;
    float dx = x - s->x - s->ox[t] - s->vx * later, dy = y - s->y - s->oy[t] - s->vy * later;
    if (fabsf(dx) > 220 || fabsf(dy) > 220)
        return 0;
    float co = cosf(s->turn), si = sinf(s->turn), a = (co * dx + si * dy) / s->rx, b = (-si * dx + co * dy) / s->ry,
          r = sqrtf(a * a + b * b) + 1e-6f;
    float far = (1 + s->deep * sinf(s->lobes * atan2f(b, a) + s->where) - r) * fminf(s->rx, s->ry);
    if (s->line > 0)
        *ink = fmaxf(0, fminf(1, .5f * s->line + .7f - fabsf(far)) / 1.f) * .93f;
    return fmaxf(0, fminf(1, .5f + far * .7f / s->soft));
}

/* Without title, fade and light: those do not blur. */
static void moment(const Scene *c, int t, float later, float x, float y, int colour, float out[2])
{
    float bx = x, by = y, u, v, ink, over = cover(c, t, later, x, y, &ink);
    for (int i = 0; i < c->bumps; i++) {
        const Bump *b = &c->bump[i];
        if (b->dx[t] == 0 && b->dy[t] == 0)
            continue;
        float dx = x - b->x, dy = y - b->y, d = (dx * dx + dy * dy) / (b->r * b->r);
        if (d < 4) {
            float w = expf(-1.5f * d) - expf(-6.f);
            bx += w * b->dx[t];
            by += w * b->dy[t];
        }
    }
    float k[2][2];
    int planes = colour ? 2 : 1;
    for (int which = 0; which < 2; which++) {
        const Layer *l = which ? &c->front : &c->back;
        if (which ? over <= 0 : over >= 1) {
            k[which][0] = k[which][1] = 0;
            continue;
        }
        place(l, t, later, which ? x - c->shape.ox[t] - c->shape.vx * later : bx,
              which ? y - c->shape.oy[t] - c->shape.vy * later : by, &u, &v);
        if (colour)
            for (int p = 0; p < 2; p++)
                k[which][p] =
                    at(l->s.c + p * (HW / 2) * (HH / 2), HW / 2, HH / 2, .5f * u - .25f, .5f * v - .25f) - 128;
        else
            k[which][0] = at(l->s.y, HW, HH, u, v);
    }
    for (int p = 0; p < planes; p++) {
        float q = (k[0][p] + over * (k[1][p] - k[0][p]));
        q *= 1 - ink;
        if (!colour)
            q += ink * 12;
        out[p] = q;
    }
    if (c->veil_kind == NO_VEIL || c->veil_part[t] <= 0)
        return;
    place(&c->veil, t, later, x, y, &u, &v);
    for (int p = 0; p < planes; p++) {
        float q = colour ? at(c->veil.s.c + p * (HW / 2) * (HH / 2), HW / 2, HH / 2, .5f * u - .25f, .5f * v - .25f) - 128
                         : at(c->veil.s.y, HW, HH, u, v);
        out[p] += c->veil_part[t] * (c->veil_kind == TURNS ? q - out[p] : q);
    }
}

static float quickness(const Layer *l)
{
    return l->hold == 1 ? hypotf(l->vx, l->vy) + 2 * R * (fabsf(l->grow) + fabsf(l->turn)) : 0;
}

/* A frame is the mean of its moments while the shutter is open. They lie so near one another that none shows by itself:
 * where that would take too many, the shutter is open for less. */
static int moments(Scene *c)
{
    const float apart = 2.5f, most = 10;
    float way = fmaxf(quickness(&c->back), c->veil_kind ? quickness(&c->veil) : 0);
    if (c->has_front)
        way = fmaxf(way, fmaxf(quickness(&c->front), hypotf(c->shape.vx, c->shape.vy)));
    if (c->shutter * way > apart * most)
        c->shutter = apart * most / way;
    return c->shutter * way <= apart ? 1 : (int)ceilf(c->shutter * way / apart);
}

static void pixel(const Scene *c, int t, int of, float x, float y, int colour, float out[2])
{
    int planes = colour ? 2 : 1;
    float sum[2] = {0, 0};
    for (int k = 0; k < of; k++) {
        moment(c, t, c->shutter * ((k + .5f) / of - .5f), x, y, colour, out);
        for (int p = 0; p < planes; p++)
            sum[p] += out[p] / of;
    }
    if (c->snow)
        for (int p = 0; p < planes; p++)
            sum[p] += c->snow[t][(int)y][(int)x] * ((colour ? 0 : fmaxf(c->snow_light, sum[p])) - sum[p]);
    float letter = 0;
    if (c->has_title) {
        int i = (int)roundf(x - c->title_x[t]), j = (int)y;
        letter = i < 0 || i >= 4 * R ? 0 : c->title_part[t] * c->title[j][i];
    }
    for (int p = 0; p < planes; p++) {
        float q = c->gain[t] * sum[p] + (colour ? 0 : c->lift[t]);
        q += letter * ((colour ? 0 : 240) - q);
        out[p] = colour ? fmaxf(-128, fminf(127, q)) : fmaxf(0, fminf(255, q));
    }
}
static float tap[2][12];
void lesson_kernel(const float *down, const float *across)
{
    memcpy(tap[0], down, 48);
    memcpy(tap[1], across, 48);
}

static float half[8][8];
static int ready;
/* One 8x8 block through the packer: waves, rounded to the disc's steps, and back. */
static void pack(float *p, int stride, int step, float zone)
{
    float a[8][8], b[8][8];
    for (int y = 0; y < 8; y++)
        for (int n = 0; n < 8; n++) {
            float s = 0;
            for (int x = 0; x < 8; x++)
                s += p[y * stride + x] * half[n][x];
            a[y][n] = s;
        }
    for (int m = 0; m < 8; m++)
        for (int n = 0; n < 8; n++) {
            float s = 0;
            for (int y = 0; y < 8; y++)
                s += a[y][n] * half[m][y];
            float q = m || n ? coarse[m * 8 + n] * step / 8.f : 2;
            float v = s / q;
            s = m || n ? (fabsf(v) < zone ? 0 : roundf(v)) : roundf(v);
            b[m][n] = s * q;
        }
    for (int m = 0; m < 8; m++)
        for (int x = 0; x < 8; x++) {
            float s = 0;
            for (int n = 0; n < 8; n++)
                s += b[m][n] * half[n][x];
            a[m][x] = s;
        }
    for (int y = 0; y < 8; y++)
        for (int x = 0; x < 8; x++) {
            float s = 0;
            for (int m = 0; m < 8; m++)
                s += a[m][x] * half[m][y];
            p[y * stride + x] = s;
        }
}

static void pack_all(float *p, int n, int ox, int oy, int step, float zone)
{
    static float e[R + 16][R + 16]; /* the packer's own squares begin anywhere against the piece */
    for (int y = 0; y < n + 16; y++)
        for (int x = 0; x < n + 16; x++) {
            int j = y - oy, i = x - ox;
            j = j < 0 ? 0 : j >= n ? n - 1 : j;
            i = i < 0 ? 0 : i >= n ? n - 1 : i;
            e[y][x] = p[j * n + i];
        }
    for (int y = 0; y + 8 <= n + 16; y += 8)
        for (int x = 0; x + 8 <= n + 16; x += 8)
            pack(&e[y][x], R + 16, step, zone);
    for (int y = 0; y < n; y++)
        for (int x = 0; x < n; x++)
            p[y * n + x] = e[y + oy][x + ox];
}
static void clean_piece(float *v, int n, const float weakest[64])
{
    static float from[(R + 2 * SQ) * (R + 2 * SQ)], sums[(R + 2 * SQ) * (R + 2 * SQ)], counts[(R + 2 * SQ) * (R + 2 * SQ)];
    with_edges(v, n, n, from);
    clean_rows(from, v, n, n, 0, n, weakest, sums, counts);
}

/* in: T*S*S*IN, ways: T*S*S*2 s16 (to the frame before, quarters; 32767: none), y: T*4S*4S u8, c: T*2S*2S*2 s8, info:
 * noise, coarse */
void lesson_make(unsigned long long s, const u8 *const *ys, const u8 *const *cs, int n, float noise, int step, float *in,
                 s16 *way, u8 *ty, signed char *tc)
{
    static Still stills[8192];
    static float hy[F][4 * R][4 * R], hc[F][2][2 * R][2 * R], tmp[4 * R][R];
    static motion *search;
    static motion_dot dots[F][R * R];
    static float light[F][R * R];
    static float lay[R * R][4];
    static Scene scenes[2];
    static float titles[2][4 * R][4 * R], snow[2][F][4 * R][4 * R];
    static motion_way ways[(R / 4) * (R / 4)];
    if (!ready) {
        for (int k = 0; k < 8; k++)
            for (int x = 0; x < 8; x++)
                half[k][x] = (k ? .5f : sqrtf(.125f)) * cosf((2 * x + 1) * k * 3.14159265f / 16);
        make_waves();
        search = motion_new(R, R);
        ready = 1;
    }
    seed = s * 0x9E3779B97F4A7C15ULL + 0x1234567;
    for (int i = 0; i < 8; i++)
        rnd();
    for (int i = 0; i < n; i++)
        stills[i] = (Still){ys[i], cs[i]};
    scene(&scenes[0], stills, n, titles[0], snow[0]);
    int cut = F;
    if (rnd() < .15f) {
        cut = 1 + pickn(F - 1);
        scene(&scenes[1], stills, n, titles[1], snow[1]);
    }
    float zone = span(.5f, .62f);
    int ox = pickn(8), oy = pickn(8), cox = pickn(8), coy = pickn(8);
    for (int t = 0; t < F; t++) {
        Scene *c = &scenes[t >= cut];
        int of = moments(c);
        float v[2];
        for (int y = 0; y < 4 * R; y++)
            for (int x = 0; x < 4 * R; x++) {
                pixel(c, t, of, x, y, 0, v);
                hy[t][y][x] = v[0];
            }
        for (int y = 0; y < 2 * R; y++)
            for (int x = 0; x < 2 * R; x++) {
                pixel(c, t, of, 2 * x + .5f, 2 * y + .5f, 1, v);
                hc[t][0][y][x] = v[0];
                hc[t][1][y][x] = v[1];
            }
        static float lo[R * R], co[2][R * R / 4];
        for (int y = 0; y < 4 * R; y++)
            for (int x = 0; x < R; x++) {
                float q = 0;
                for (int k = 0; k < 12; k++) {
                    int i = 4 * x - 4 + k;
                    i = i < 0 ? 0 : i >= 4 * R ? 4 * R - 1 : i;
                    q += tap[1][k] * hy[t][y][i];
                }
                tmp[y][x] = q;
            }
        for (int y = 0; y < R; y++)
            for (int x = 0; x < R; x++) {
                float q = 0;
                for (int k = 0; k < 12; k++) {
                    int j = 4 * y - 4 + k;
                    j = j < 0 ? 0 : j >= 4 * R ? 4 * R - 1 : j;
                    q += tap[0][k] * tmp[j][x];
                }
                lo[y * R + x] = q + noise * normal();
            }
        for (int p = 0; p < 2; p++)
            for (int y = 0; y < R / 2; y++)
                for (int x = 0; x < R / 2; x++) {
                    float q = 0;
                    for (int j = 0; j < 4; j++)
                        for (int i = 0; i < 4; i++)
                            q += hc[t][p][4 * y + j][4 * x + i];
                    co[p][y * R / 2 + x] = q / 16 + .4f * noise * normal();
                }
        int k = step + (rnd() < .3f ? (rnd() < .5f ? -1 : 1) : 0);
        k = k < 1 ? 1 : k;
        for (int i = 0; i < R * R; i++)
            lo[i] -= 128;
        pack_all(lo, R, ox, oy, k, zone);
        pack_all(co[0], R / 2, cox, coy, k, zone);
        pack_all(co[1], R / 2, cox, coy, k, zone);
        static float rough[R * R], full[2][R * R];
        for (int i = 0; i < R * R; i++)
            rough[i] = light[t][i] = fmaxf(0, fminf(255, roundf(lo[i] + 128)));
        float weakest[64], room[R + 2];
        find_weakest(k, weakest);
        clean_piece(light[t], R, weakest);
        clean_piece(co[0], R / 2, weakest);
        clean_piece(co[1], R / 2, weakest);
        for (int p = 0; p < 2; p++)
            for (int y = 0; y < R; y++) {
                int a, b;
                float w = between(y, 2, R / 2, &a, &b);
                wider(co[p] + a * (R / 2), co[p] + b * (R / 2), w, R / 2, 2, full[p] + y * R, room);
            }
        for (int i = 0; i < R * R; i++)
            dots[t][i] = (motion_dot){{rough[i] / 255, light[t][i] / 255, full[0][i] / 255, full[1][i] / 255}};
    }
    static const int order[4] = {-1, 1, -2, 2};
    for (int t = 0; t < T; t++) {
        int m = t + AROUND;
        float *o = in + (size_t)t * S * S * IN;
        s16 *w = way + (size_t)t * S * S * 2;
        for (int y = 0; y < S; y++)
            for (int x = 0; x < S; x++)
                memcpy(o + (y * S + x) * IN, &dots[m][(y + EDGE) * R + x + EDGE], 16);
        for (int q = 0; q < 4; q++) {
            int g = m + order[q];
            motion_find(search, light[m], light[g], ways);
            motion_lay_over(dots[m], dots[g], ways, R, R, lay[0], 4);
            for (int y = 0; y < S; y++)
                for (int x = 0; x < S; x++) {
                    int i = (y + EDGE) * R + x + EDGE;
                    memcpy(o + (y * S + x) * IN + 4 + 4 * q, lay[i], 16);
                    if (!q) {
                        motion_way v = ways[(y + EDGE) / 4 * (R / 4) + (x + EDGE) / 4];
                        w[(y * S + x) * 2] = v.x;
                        w[(y * S + x) * 2 + 1] = v.y;
                    }
                }
        }
        for (int y = 0; y < 4 * S; y++)
            for (int x = 0; x < 4 * S; x++)
                ty[((size_t)t * 4 * S + y) * 4 * S + x] = (u8)(hy[m][y + 4 * EDGE][x + 4 * EDGE] + .5f);
        for (int y = 0; y < 2 * S; y++)
            for (int x = 0; x < 2 * S; x++)
                for (int p = 0; p < 2; p++)
                    tc[(((size_t)t * 2 * S + y) * 2 * S + x) * 2 + p] =
                        (signed char)fmaxf(-128, fminf(127, roundf(hc[m][p][y + 2 * EDGE][x + 2 * EDGE])));
    }
}
