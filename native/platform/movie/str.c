/* str.c: a film's sectors, taken apart.
 *
 * A raw sector is 2352 bytes: 12 of a mark, 4 of its place on the disc, 8 that say what it is (twice
 * the same 4), its data from byte 24 and its checks. Pictures and sound share the film: about every
 * eighth sector is sound. A picture comes in pieces of 2016 bytes, each in a sector of its own behind
 * a head of 32; sectors of neither kind only fill the time. */
#include <stdlib.h>
#include <string.h>

#include "film.h"

enum { HEAD = 32, PIECE = 2016, MOST = 64 };

static unsigned u16(const uint8_t *p) { return p[0] | (unsigned)p[1] << 8; }
static uint32_t u32(const uint8_t *p) { return u16(p) | (uint32_t)u16(p + 2) << 16; }

int str_open(str *s, const char *path)
{
    static const uint8_t mark[12] = { 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0 };
    memset(s, 0, sizeof *s);
    s->f = fopen(path, "rb");
    if (!s->f)
        return 0;
    s->have = (int)fread(s->block, SECTOR, sizeof s->block / SECTOR, s->f);
    s->cap = MOST * PIECE;
    s->data = (uint8_t *)malloc(s->cap);
    if (s->have && s->data && !memcmp(s->block[0], mark, sizeof mark))
        return 1;
    str_close(s);
    return 0;
}

void str_close(str *s)
{
    if (s->f)
        fclose(s->f);
    free(s->data);
    memset(s, 0, sizeof *s);
}

static const uint8_t *sector(str *s)
{
    if (s->next == s->have) {
        s->have = (int)fread(s->block, SECTOR, sizeof s->block / SECTOR, s->f);
        s->next = 0;
        if (s->have <= 0) {
            s->have = 0;
            return 0;
        }
    }
    s->at++;
    return s->block[s->next++];
}

int str_next(str *s, str_picture *p, str_sound sound, void *user)
{
    const uint8_t *b;
    unsigned got = 0;                            /* pieces of the picture that are there, in order */
    memset(p, 0, sizeof *p);
    while ((b = sector(s)) != 0) {
        const uint8_t *h = b + 24;
        unsigned piece, pieces;
        if (b[18] & 4) {
            if (sound)
                sound(user, b, s->at - 1);
            continue;
        }
        if (u32(h) != 0x80010160u)
            continue;
        piece = u16(h + 4);
        pieces = u16(h + 6);
        if (piece == 0) {
            got = 0;
            p->number = (int)u32(h + 8);
            p->w = (int)u16(h + 16);
            p->h = (int)u16(h + 18);
        }
        if (piece != got || (int)u32(h + 8) != p->number || !pieces || pieces > MOST) {
            got = MOST + 1;                      /* a piece is missing: on to the next picture */
            continue;
        }
        memcpy(s->data + (size_t)piece * PIECE, h + HEAD, PIECE);
        if (++got == pieces) {
            /* a number that does not go up belongs to the film behind this one */
            if (p->number <= s->last)
                return 0;
            s->last = p->number;
            p->data = s->data;
            p->size = (size_t)pieces * PIECE;
            p->end = s->at;
            return 1;
        }
    }
    return 0;
}

uint8_t *str_file(const char *path, size_t *size)
{
    enum { DATA = 2048 };
    str s;
    const uint8_t *b;
    uint8_t *all;
    long n;
    if (!str_open(&s, path))
        return 0;
    n = fseek(s.f, 0, SEEK_END) ? 0 : ftell(s.f) / SECTOR;
    fseek(s.f, (long)s.have * SECTOR, SEEK_SET);
    all = n > 0 ? (uint8_t *)malloc((size_t)n * DATA) : 0;
    *size = 0;
    while (all && s.at < n && (b = sector(&s)) != 0) {
        memcpy(all + *size, b + 24, DATA);
        *size += DATA;
    }
    str_close(&s);
    return all;
}
