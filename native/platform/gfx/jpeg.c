/* jpeg.c: a baseline JPEG with three colours (YCbCr), 8 bits, all in one scan. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "jpeg.h"

typedef struct codes { uint8_t count[17], value[256]; int there; } codes;       /* a Huffman table */
typedef struct plane { int h, v, quant, dc, ac, last, wide, high; uint8_t *px; } plane;
typedef struct reader {
    const uint8_t *p, *end;
    uint32_t bits;
    int have, bad;
    float quant[4][64];
    codes huff[2][4];
    plane c[3];
} reader;

static const uint8_t k_zigzag[64] = {
    0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63
};

static int bit(reader *r)
{
    if (!r->have) {
        r->bits = 0;                             /* past the end, or at a mark: zeros */
        if (r->p < r->end && (r->p[0] != 0xff || (r->p + 1 < r->end && !r->p[1]))) {
            r->bits = r->p[0];
            r->p += r->p[0] == 0xff ? 2 : 1;
        }
        r->have = 8;
    }
    return (int)(r->bits >> --r->have & 1);
}

static int number(reader *r, int n)
{
    int v = 0, i;
    for (i = 0; i < n; i++)
        v = v * 2 + bit(r);
    return n && v < 1 << (n - 1) ? v - (1 << n) + 1 : v;
}

static int symbol(reader *r, const codes *t)
{
    int code = 0, first = 0, at = 0, n;
    for (n = 1; n <= 16; n++) {
        code = code * 2 + bit(r);
        if (code - first < t->count[n])
            return t->value[(at + code - first) & 255];
        at += t->count[n];
        first = (first + t->count[n]) * 2;
    }
    r->bad = 1;
    return 0;
}

static void eight(float *d, int by, const float wave[8][8])
{
    float s[8];
    int x, u;
    for (u = 0; u < 8; u++)
        s[u] = d[u * by];
    for (x = 0; x < 8; x++) {
        float t = 0;
        for (u = 0; u < 8; u++)
            t += s[u] * wave[u][x];
        d[x * by] = t;
    }
}

static void block(reader *r, plane *c, uint8_t *to, const float wave[8][8])
{
    float d[64] = { 0 };
    const float *q = r->quant[c->quant];
    int i, k;
    c->last += number(r, symbol(r, &r->huff[0][c->dc]) & 15);
    d[0] = (float)c->last * q[0];
    for (k = 1; k < 64; k++) {
        const int s = symbol(r, &r->huff[1][c->ac]);
        if (!(s & 15)) {
            if (s != 0xf0)
                break;
            k += 15;
            continue;
        }
        k += s >> 4;
        if (k > 63) {
            r->bad = 1;
            return;
        }
        d[k_zigzag[k]] = (float)number(r, s & 15) * q[k];
    }
    for (i = 0; i < 8; i++)
        eight(d + i * 8, 1, wave);
    for (i = 0; i < 8; i++)
        eight(d + i, 8, wave);
    for (i = 0; i < 64; i++) {
        const float v = d[i] + 128.5f;
        to[(i >> 3) * c->wide + (i & 7)] = (uint8_t)(v <= 0 ? 0 : v >= 255 ? 255 : v);
    }
}

static int scan(reader *r, int w, int h, int hm, int vm, int every)
{
    const int across = (w + 8 * hm - 1) / (8 * hm), down = (h + 8 * vm - 1) / (8 * vm);
    float wave[8][8];
    int i, u, x, y, n = 0;
    for (u = 0; u < 8; u++)
        for (x = 0; x < 8; x++)
            wave[u][x] = (u ? 0.5f : 0.35355339f) * cosf((float)((2 * x + 1) * u) * 3.14159265f / 16);
    for (i = 0; i < 3; i++) {
        plane *c = &r->c[i];
        c->wide = across * 8 * c->h;
        c->high = down * 8 * c->v;
        if (!(c->px = malloc((size_t)c->wide * (size_t)c->high)))
            return 0;
    }
    for (y = 0; y < down; y++)
        for (x = 0; x < across && !r->bad; x++, n++) {
            if (every && n && n % every == 0) {  /* the bits begin anew behind a mark */
                r->have = 0;
                while (r->p + 1 < r->end && !(r->p[0] == 0xff && r->p[1] >= 0xd0 && r->p[1] <= 0xd7))
                    r->p++;
                r->p += r->p + 1 < r->end ? 2 : 0;
                r->c[0].last = r->c[1].last = r->c[2].last = 0;
            }
            for (i = 0; i < 3; i++) {
                plane *c = &r->c[i];
                int bx, by;
                for (by = 0; by < c->v; by++)
                    for (bx = 0; bx < c->h; bx++)
                        block(r, c, c->px + (y * c->v + by) * 8 * c->wide + (x * c->h + bx) * 8, wave);
            }
        }
    return !r->bad;
}

/* a row of a plane at the picture's own width; a coarser one is read between its texels */
static void row(const plane *c, int y, int w, int h, int hm, int vm, float *out)
{
    const int cw = (w * c->h + hm - 1) / hm, ch = (h * c->v + vm - 1) / vm;
    const float fy = fmaxf(0, ((float)y + 0.5f) * (float)c->v / (float)vm - 0.5f);
    const int y0 = (int)fy < ch ? (int)fy : ch - 1, y1 = y0 + 1 < ch ? y0 + 1 : y0;
    const uint8_t *a = c->px + y0 * c->wide, *b = c->px + y1 * c->wide;
    const float dy = fy - (float)y0;
    int x;
    for (x = 0; x < w; x++) {
        const float fx = fmaxf(0, ((float)x + 0.5f) * (float)c->h / (float)hm - 0.5f);
        const int x0 = (int)fx < cw ? (int)fx : cw - 1, x1 = x0 + 1 < cw ? x0 + 1 : x0;
        const float dx = fx - (float)x0;
        out[x] = ((float)a[x0] * (1 - dx) + (float)a[x1] * dx) * (1 - dy) + ((float)b[x0] * (1 - dx) + (float)b[x1] * dx) * dy;
    }
}

static uint8_t *colours(const reader *r, int w, int h, int hm, int vm)
{
    uint8_t *out = malloc((size_t)w * (size_t)h * 4), *o = out;
    float *l = malloc((size_t)w * 3 * sizeof *l);
    int x, y, i;
    if (!out || !l) {
        free(out);
        free(l);
        return NULL;
    }
    for (y = 0; y < h; y++) {
        for (i = 0; i < 3; i++)
            row(&r->c[i], y, w, h, hm, vm, l + i * w);
        for (x = 0; x < w; x++, o += 4) {
            const float s = l[x] + 0.5f, b = l[w + x] - 128, e = l[2 * w + x] - 128;
            const float c[3] = { s + 1.402f * e, s - 0.344136f * b - 0.714136f * e, s + 1.772f * b };
            for (i = 0; i < 3; i++)
                o[i] = (uint8_t)(c[i] <= 0 ? 0 : c[i] >= 255 ? 255 : c[i]);
            o[3] = 255;
        }
    }
    free(l);
    return out;
}

uint8_t *jpeg_read(const uint8_t *file, size_t size, int *w, int *h)
{
    const uint8_t *p = file + 2, *end = file + size;
    reader *r = calloc(1, sizeof *r);
    uint8_t *out = NULL;
    int hm = 0, vm = 0, every = 0, i;

    *w = *h = 0;
    if (!r || size < 4 || file[0] != 0xff || file[1] != 0xd8)
        p = end;
    while (end - p >= 4 && p[0] == 0xff) {
        const int kind = p[1];
        const uint8_t *q = p + 4, *next = p + 2 + (p[2] << 8 | p[3]);
        if (next > end || next < q)
            break;
        p = next;
        if (kind == 0xdb) {
            while (next - q >= 65 && *q < 4) {
                for (i = 0; i < 64; i++)
                    r->quant[*q][i] = q[1 + i];
                q += 65;
            }
        } else if (kind == 0xc4) {
            while (next - q >= 17 && (*q & 0xef) < 4) {
                codes *t = &r->huff[*q >> 4][*q & 3];
                int n = 0;
                for (i = 1; i <= 16; i++)
                    n += t->count[i] = q[i];
                q += 17;
                if (n > 256 || next - q < n)
                    break;
                memcpy(t->value, q, (size_t)n);
                t->there = 1;
                q += n;
            }
        } else if (kind == 0xdd && next - q >= 2) {
            every = q[0] << 8 | q[1];
        } else if (kind == 0xc0 && next - q >= 15 && q[0] == 8 && q[5] == 3) {
            *h = q[1] << 8 | q[2];
            *w = q[3] << 8 | q[4];
            for (i = 0; i < 3; i++) {
                r->c[i].h = q[7 + i * 3] >> 4;
                r->c[i].v = q[7 + i * 3] & 15;
                r->c[i].quant = q[8 + i * 3] & 3;
                if (r->c[i].h < 1 || r->c[i].h > 4 || r->c[i].v < 1 || r->c[i].v > 4)
                    *w = 0;
                hm = r->c[i].h > hm ? r->c[i].h : hm;
                vm = r->c[i].v > vm ? r->c[i].v : vm;
            }
        } else if (kind == 0xda) {
            if (*w < 1 || *h < 1 || next - q < 7 || q[0] != 3)
                break;
            for (i = 0; i < 3; i++) {
                r->c[i].dc = q[2 + i * 2] >> 4 & 3;
                r->c[i].ac = q[2 + i * 2] & 3;
            }
            r->p = next;
            r->end = end;
            if (scan(r, *w, *h, hm, vm, every))
                out = colours(r, *w, *h, hm, vm);
            break;
        }
    }
    for (i = 0; r && i < 3; i++)
        free(r->c[i].px);
    free(r);
    return out;
}
