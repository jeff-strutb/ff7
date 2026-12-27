/* unpack.c: the game's own packing (LZS), both ways, and gzip's. */
#include "fc_int.h"

/* 8 flags, then for each a byte, or a place in the last 4096 bytes with a length */
Bytes fc_lzs(Fc *fc, Bytes b, size_t most)
{
    Grow g = { fc };
    size_t i = 0;
    while (i < b.n && g.n < most) {
        unsigned flags = b.p[i++];
        if (g.n + 8 * 18 > g.cap) {
            g.cap = (g.n + 8 * 18) * 2;
            g.p = fc_more(fc, g.p, g.cap);
        }
        for (int bit = 0; bit < 8 && i < b.n; bit++) {
            if (flags >> bit & 1) {
                g.p[g.n++] = b.p[i++];
            } else if (i + 1 < b.n) {
                uint32_t to = b.p[i] | (b.p[i + 1] & 0xF0u) << 4, back = (((uint32_t)g.n - 19 - to) & 0xFFF) + 1;
                for (int k = (b.p[i + 1] & 15) + 3; k; k--, g.n++)
                    g.p[g.n] = back <= g.n ? g.p[g.n - back] : 0;
                i += 2;
            } else {
                i = b.n;
            }
        }
    }
    return grown(&g);
}

Bytes fc_lzs_file(Fc *fc, Bytes b) { return fc_lzs(fc, fc_part(fc, b, 4, fc_u32(fc, b, 0)), ALL); }

/* the longest match among the last 24 places where the next three bytes stood */
Bytes fc_lzs_pack(Fc *fc, Bytes d)
{
    int mark = fc_mark(fc);
    size_t n = d.n, i = 0;
    int32_t *last = fc_new(fc, sizeof(int32_t) << 24), *before = fc_new(fc, (n + 1) * sizeof *before);
    uint8_t *q = fc_new(fc, n + n / 8 + 16), *o = q + 4;
    size_t size;
#define KEY(at) ((uint32_t)d.p[at] | (uint32_t)d.p[(at) + 1] << 8 | (uint32_t)d.p[(at) + 2] << 16)
    while (i < n) {
        uint8_t *flags = o++;
        *flags = 0;
        for (int k = 0; k < 8 && i < n; k++) {
            size_t best = 0, where = 0;
            if (i + 2 < n) {
                int32_t p = last[KEY(i)];           /* (places from 1) */
                for (int tries = 24; p && tries; tries--, p = before[p - 1]) {
                    size_t at = (size_t)p - 1, m = 3;
                    if (i - at > 4095)
                        break;
                    while (m < 18 && i + m < n && d.p[at + m] == d.p[i + m])
                        m++;
                    if (m > best) {
                        best = m;
                        where = at;
                        if (m == 18)
                            break;
                    }
                }
            }
            if (best >= 3) {
                uint32_t at = ((uint32_t)where - 18) & 0xFFF;
                *o++ = (uint8_t)at;
                *o++ = (uint8_t)((at >> 4 & 0xF0) | (best - 3));
            } else {
                best = 1;
                *flags |= (uint8_t)(1 << k);
                *o++ = d.p[i];
            }
            for (size_t p = i; p < i + best; p++)
                if (p + 2 < n) {
                    before[p] = last[KEY(p)];
                    last[KEY(p)] = (int32_t)p + 1;
                }
            i += best;
        }
    }
#undef KEY
    size = (size_t)(o - q);
    fc_set32(q, (uint32_t)size - 4);
    if (!fc_same(fc_lzs_file(fc, bytes(q, size)), d))
        fc_die(fc, "packing a field went wrong");
    fc_release_but(fc, mark, q);
    return bytes(q, size);
}

/* ---- inflate ---- */

typedef struct Bits { const uint8_t *p; size_t n, i; uint32_t acc; int count, over; } Bits;

static uint32_t bits(Bits *b, int n)
{
    uint32_t v;
    while (b->count < n) {
        if (b->i < b->n)
            b->acc |= (uint32_t)b->p[b->i++] << b->count;
        else
            b->over = 1;
        b->count += 8;
    }
    v = b->acc & ((1u << n) - 1);
    b->acc >>= n;
    b->count -= n;
    return v;
}

typedef struct Codes { uint16_t count[16], symbol[288]; } Codes;

static void codes(Codes *c, const uint8_t *length, int n)
{
    uint16_t at[16];
    memset(c->count, 0, sizeof c->count);
    for (int i = 0; i < n; i++)
        c->count[length[i]]++;
    at[1] = 0;
    for (int i = 1; i < 15; i++)
        at[i + 1] = (uint16_t)(at[i] + c->count[i]);
    for (int i = 0; i < n; i++)
        if (length[i])
            c->symbol[at[length[i]]++] = (uint16_t)i;
    c->count[0] = 0;
}

static int symbol(Bits *b, const Codes *c)
{
    int code = 0, first = 0, at = 0;
    for (int n = 1; n < 16; n++) {
        code |= (int)bits(b, 1);
        if (code - c->count[n] < first)
            return c->symbol[at + code - first];
        at += c->count[n];
        first = (first + c->count[n]) << 1;
        code <<= 1;
    }
    return -1;
}

/* 1: all of it; 0: it is damaged; -1: it ends before its end */
static int inflate(Bits *b, Grow *g)
{
    static const uint16_t kLength[] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115,
                                        131, 163, 195, 227, 258 };
    static const uint8_t kLengthBits[] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0 };
    static const uint16_t kBack[] = { 1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537,
                                      2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577 };
    static const uint8_t kOrder[] = { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 };
    int last;
    do {
        uint8_t length[320] = { 0 };
        Codes lit, dist;
        last = (int)bits(b, 1);
        switch (bits(b, 2)) {
        case 0: {
            size_t n;
            bits(b, b->count & 7);
            n = bits(b, 16);
            if ((bits(b, 16) ^ 0xFFFF) != n)
                return b->over ? -1 : 0;
            while (n-- && !b->over)
                put8(g, bits(b, 8));
            if (b->over)
                return -1;
            continue;
        }
        case 1:
            memset(length, 8, 144);
            memset(length + 144, 9, 112);
            memset(length + 256, 7, 24);
            memset(length + 280, 8, 8);
            codes(&lit, length, 288);
            memset(length, 5, 30);
            codes(&dist, length, 30);
            break;
        case 2: {
            int nlit = (int)bits(b, 5) + 257, ndist = (int)bits(b, 5) + 1, ncode = (int)bits(b, 4) + 4, i;
            for (i = 0; i < ncode; i++)
                length[kOrder[i]] = (uint8_t)bits(b, 3);
            codes(&lit, length, 19);
            memset(length, 0, sizeof length);
            for (i = 0; i < nlit + ndist;) {
                int s = symbol(b, &lit), n, v = 0;
                if (s < 0 || b->over)
                    return b->over ? -1 : 0;
                if (s < 16) {
                    length[i++] = (uint8_t)s;
                    continue;
                }
                if (s == 16) {
                    if (!i)
                        return 0;
                    v = length[i - 1];
                }
                n = s == 16 ? 3 + (int)bits(b, 2) : s == 17 ? 3 + (int)bits(b, 3) : 11 + (int)bits(b, 7);
                if (i + n > nlit + ndist)
                    return 0;
                while (n--)
                    length[i++] = (uint8_t)v;
            }
            codes(&lit, length, nlit);
            codes(&dist, length + nlit, ndist);
            break;
        }
        default:
            return b->over ? -1 : 0;
        }
        for (;;) {
            int s = symbol(b, &lit), n;
            size_t back;
            if (b->over)
                return -1;
            if (s < 0)
                return 0;
            if (s < 256) {
                put8(g, (unsigned)s);
                continue;
            }
            if (s == 256)
                break;
            if ((s -= 257) >= 29)
                return 0;
            n = kLength[s] + (int)bits(b, kLengthBits[s]);
            s = symbol(b, &dist);
            if (s < 0 || s >= 30)
                return b->over ? -1 : 0;
            back = kBack[s] + bits(b, s < 4 ? 0 : s / 2 - 1);
            if (b->over)
                return -1;
            if (back > g->n)
                return 0;
            while (n--)
                put8(g, g->p[g->n - back]);
        }
    } while (!last);
    return 1;
}

static uint32_t crc_of(Bytes b)
{
    static uint32_t t[256];
    uint32_t c = ~0u;
    if (!t[1])
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t v = i;
            for (int k = 0; k < 8; k++)
                v = v >> 1 ^ (v & 1 ? 0xedb88320u : 0);
            t[i] = v;
        }
    for (size_t i = 0; i < b.n; i++)
        c = c >> 8 ^ t[(c ^ b.p[i]) & 255];
    return ~c;
}

int fc_gunzip_try(Fc *fc, Bytes b, Bytes *out)
{
    size_t i = 10;
    unsigned flags;
    Bits s = { 0 };
    Grow g = { fc };
    int how;
    if (b.n < 18 || b.p[0] != 0x1f || b.p[1] != 0x8b || b.p[2] != 8 || (flags = b.p[3]) & 0xE0)
        return 0;
    if (flags & 4)
        i += 2 + (b.p[10] | (size_t)b.p[11] << 8);
    for (int k = 8; k <= 16; k *= 2)                /* a name, a comment */
        if (flags & (unsigned)k) {
            while (i < b.n && b.p[i])
                i++;
            i++;
        }
    if (flags & 2)
        i += 2;
    if (i >= b.n)
        return 0;
    s.p = b.p;
    s.n = b.n;
    s.i = i;
    how = inflate(&s, &g);
    *out = grown(&g);
    if (how != 1)
        return how != 0;                            /* (one cut short gives what there is) */
    bits(&s, s.count & 7);
    {
        uint32_t crc = bits(&s, 16);
        crc |= bits(&s, 16) << 16;
        return s.over || crc == crc_of(*out);
    }
}

Bytes fc_gunzip(Fc *fc, Bytes b)
{
    Bytes out;
    if (!fc_gunzip_try(fc, b, &out))
        fc_die(fc, "a packed file on the disc is damaged");
    return out;
}
