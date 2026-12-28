/* uncensor.c: the two English scripts, and what else the PC release lost in its fields' files: native/tools/uncensor.py. */
#include <stdlib.h>
#include "tables.h"

int fc_special_size(unsigned op)
{
    return op == 0xF7 || op == 0xF8 || op == 0xFD ? 2 : op == 0xF5 || op == 0xF6 || op == 0xFB || op == 0xFC;
}

static size_t text_end(Fc *fc, Bytes b, size_t at)
{
    unsigned c;
    while ((c = fc_u8(fc, b, at)) != 0xFF)
        at += c != 0xFE ? 1 : fc_u8(fc, b, at + 1) == 0xDD ? 4 : 2;
    return at;
}

typedef struct Texts { int n; Bytes *text; } Texts;     /* without their end marks */

static Texts texts_of(Fc *fc, Bytes s, size_t so)
{
    Texts t = { (int)fc_u16(fc, s, so), NULL };
    t.text = fc_new(fc, (size_t)t.n * sizeof *t.text);
    for (int i = 0; i < t.n; i++) {
        size_t at = so + fc_u16(fc, s, so + 2 + 2 * (size_t)i);
        t.text[i] = bytes(s.p + at, text_end(fc, s, at) - at);
    }
    return t;
}

static Texts usa_texts(Fc *fc, Disc *usa, const char *field)
{
    char name[64];
    Bytes s;
    snprintf(name, sizeof name, "FIELD/%s.DAT", field);
    s = fc_psx_script(fc, fc_disc_read(usa, name));
    return texts_of(fc, s, fc_u16(fc, s, 4));
}

/* ---- the script "English": the corrected messages without what was put back ---- */

enum { WORLD = 0xFFFF, ROOM = 1 << 18 };                /* the game has room for no more (native/platform/text/language.cpp) */
typedef struct Plain { unsigned field, message; Bytes text; } Plain;
struct English { Plain *m; int n; uint8_t *room; size_t used; };

English *fc_english(Fc *fc)
{
    English *e = fc_new(fc, sizeof *e);
    e->m = fc_new(fc, (size_t)kUncensoredCount * sizeof *e->m);
    e->room = fc_new(fc, ROOM);                         /* (what a field needed is freed after it) */
    return e;
}

static void keep(Fc *fc, English *e, unsigned field, int message, Bytes text)
{
    if (e->used + text.n + 1 > ROOM)
        fc_die(fc, "the script has too much text");
    memcpy(e->room + e->used, text.p, text.n);
    e->room[e->used + text.n] = 0xFF;
    e->m[e->n++] = (Plain){ field, (unsigned)message, bytes(e->room + e->used, text.n + 1) };
    e->used += text.n + 1;
}

static int by_message(const void *a, const void *b)
{
    const Plain *x = a, *y = b;
    return x->field != y->field ? (x->field > y->field) - (x->field < y->field) : (x->message > y->message) - (x->message < y->message);
}

Bytes fc_english_file(Fc *fc, English *e)
{
    Pool *texts = fc_pool(fc, 8 + 8 * (uint32_t)e->n);
    Grow g = { fc };
    qsort(e->m, (size_t)e->n, sizeof *e->m, by_message);
    put(&g, "ENG1", 4);
    put32(&g, (uint32_t)e->n);
    for (int i = 0; i < e->n; i++) {
        put16(&g, e->m[i].field);
        put16(&g, e->m[i].message);
        put32(&g, fc_pooled(texts, e->m[i].text));
    }
    put_bytes(&g, grown(&texts->body));
    if (g.n > ROOM)
        fc_die(fc, "the script has too much text");
    return grown(&g);
}

/* one list's changes to the texts of a field; now[]: .p NULL for one that is still as it was */
static void change(Fc *fc, const char *field, Texts was, Disc *usa, const Changed *list, int count, Bytes *now)
{
    for (const Changed *u = list; u < list + count; u++) {
        Bytes t;
        Grow g = { fc };
        size_t at = 0;
        if (strcmp(u->field, field))
            continue;
        if (u->message >= was.n)
            fc_die(fc, "%s has no message %d", field, u->message);
        if (!u->was.n) {
            Texts other = usa_texts(fc, usa, field);
            if (u->message >= other.n)
                fc_die(fc, "%s has no message %d on the disc", field, u->message);
            now[u->message] = other.text[u->message];
            continue;
        }
        t = now[u->message].p ? now[u->message] : was.text[u->message];
        for (;;) {
            long hit = fc_find(t, u->was.p, u->was.n, at);
            if (hit < 0)
                break;
            put(&g, t.p + at, (size_t)hit - at);
            put_bytes(&g, u->is);
            at = (size_t)hit + u->was.n;
        }
        if (!at)
            fc_die(fc, "message %d of %s is not the one expected", u->message, field);
        put(&g, t.p + at, t.n - at);
        now[u->message] = grown(&g);
    }
}

/* the new texts of a field, .p NULL for one that stays; e gets those that "English" says otherwise */
static Bytes *changed(Fc *fc, const char *field, unsigned number, Texts was, Disc *usa, English *e)
{
    size_t size = (size_t)was.n * sizeof(Bytes);
    Bytes *now = fc_new(fc, size + sizeof *now), *plain = fc_new(fc, size + sizeof *plain);
    change(fc, field, was, usa, kCorrected, kCorrectedCount, now);
    memcpy(plain, now, size);
    change(fc, field, was, usa, kUncensored, kUncensoredCount, now);
    for (int i = 0; i < was.n; i++) {
        Bytes t = plain[i].p ? plain[i] : was.text[i];
        if (now[i].p && !fc_same(now[i], t))
            keep(fc, e, number, i, t);
    }
    return now;
}

/* a field's script section with some messages changed */
static Bytes with_texts(Fc *fc, Bytes s, const Bytes *now)
{
    size_t so = fc_u16(fc, s, 4), songs = fc_u16(fc, s, 6), table = 32 + 8 * (size_t)fc_u8(fc, s, 2), n = fc_u16(fc, s, so);
    size_t first = s.n;
    uint32_t *where = fc_new(fc, (n + 1) * sizeof *where);
    struct { Bytes text; uint32_t at; } *place = fc_new(fc, (n + 1) * sizeof *place);
    int places = 0;
    Grow body = { fc }, out = { fc };
    long move;

    /* some fields have numbers for more messages than there are: those point into what lies behind the texts, the
     * songs, and move with it */
    for (size_t i = 0; i < songs; i++) {
        size_t a = fc_u32(fc, s, table + 4 * i);
        if (a > so && a < first)
            first = a;
    }
    put16(&body, (unsigned)n);
    for (size_t i = 0; i < n; i++)
        put16(&body, 0);
    for (size_t i = 0; i < n; i++) {
        size_t o = fc_u16(fc, s, so + 2 + 2 * i);
        Bytes t = now[i];
        int k;
        if (so + o >= first)
            continue;
        if (!t.p)
            t = bytes(s.p + so + o, text_end(fc, s, so + o) - so - o);
        for (k = 0; k < places && !fc_same(place[k].text, t); k++)
            ;
        if (k == places) {
            place[places].text = t;
            place[places++].at = (uint32_t)body.n;
            put_bytes(&body, t);
            put8(&body, 0xFF);
        }
        where[i] = place[k].at;
    }
    move = (long)(so + body.n) - (long)first;
    for (; move & 3; move++)                            /* the songs keep their place in a word */
        put8(&body, 0);
    for (size_t i = 0; i < n; i++) {
        long w = where[i] ? (long)where[i] : (long)fc_u16(fc, s, so + 2 + 2 * i) + move;
        if (w > 0xFFFF)
            fc_die(fc, "a field has too much text");
        fc_set16(body.p + 2 + 2 * i, (unsigned)w);
    }
    put(&out, s.p, so);
    for (size_t i = 0; i < songs; i++) {
        uint32_t a = fc_u32(fc, s, table + 4 * i);
        if (a >= first)
            fc_set32(out.p + table + 4 * i, (uint32_t)((long)a + move));
    }
    put_bytes(&out, grown(&body));
    put(&out, s.p + first, s.n - first);
    return grown(&out);
}

/* ---- the darkening tiles of two fields ---- */

typedef struct Picture { int x, y, w, h; size_t at; } Picture;

/* 16 dots of the disc's pictures */
static void row(Fc *fc, Bytes mim, const Picture *part, int parts, int x, int y, int four, int u, int v, uint8_t out[16])
{
    for (int i = 0; i < parts; i++) {
        const Picture *p = &part[i];
        int col = x + u / (four ? 4 : 2);
        Bytes b;
        if (col < p->x || col >= p->x + p->w || y + v < p->y || y + v >= p->y + p->h)
            continue;
        b = fc_part(fc, mim, p->at + (size_t)(((y + v - p->y) * p->w + x - p->x) * 2 + (four ? u / 2 : u)), four ? 8 : 16);
        for (int k = 0; k < 16; k++)
            out[k] = !four ? b.p[k] : k & 1 ? b.p[k / 2] >> 4 : b.p[k / 2] & 15;
        return;
    }
    fc_die(fc, "a tile lies outside its picture");
}

static Bytes with_dark_tiles(Fc *fc, Bytes field, Disc *disc, const char *name)
{
    enum { PAGES = 42, TILE = 52, DOTS = 256 };
    typedef struct Done { uint8_t dots[DOTS], place[4], page[2], more[8]; } Done;
    uint8_t *d = fc_new(fc, field.n);
    Bytes b = bytes(d, field.n), t, mim;
    char file[64];
    size_t q, p, at, page[PAGES] = { 0 }, first, end;
    long hit;
    int count, colours, parts = 0, dones = 0;
    Picture part[16];
    Done *done;

    memcpy(d, field.p, field.n);
    if ((hit = fc_find(b, "BACK", 4, fc_u32(fc, b, 6 + 32))) < 0)
        fc_die(fc, "%s has no background", name);
    q = (size_t)hit + 4;
    q += 10 + TILE * (size_t)fc_u16(fc, b, q + 4) + 2;
    count = (int)fc_u16(fc, b, q + 5);
    q += 27;
    if ((hit = fc_find(b, "TEXTURE", 7, q + TILE * (size_t)count)) < 0)
        fc_die(fc, "%s has no background", name);
    p = (size_t)hit + 7;
    for (int i = 0; i < PAGES; i++) {                   /* a page: is it used; then its tiles' size, its depth, the dots */
        int used = p + 6 <= b.n && fc_u16(fc, b, p);
        size_t depth = used ? fc_u16(fc, b, p + 4) : 0;
        p += 2;
        if (used) {
            page[i] = p + 4;
            p += 4 + 65536 * depth;
        }
    }
    snprintf(file, sizeof file, "FIELD/%s.DAT", name);
    t = fc_lzs_file(fc, fc_disc_read(disc, file));
    snprintf(file, sizeof file, "FIELD/%s.MIM", name);
    mim = fc_lzs_file(fc, fc_disc_read(disc, file));
    colours = 256 * (int)fc_u16(fc, mim, 10);
    for (at = fc_u32(fc, mim, 0); at + 12 <= mim.n && parts < 16;) {
        uint32_t n = fc_u32(fc, mim, at);
        if (n < 12)
            break;
        part[parts++] = (Picture){ (int)fc_u16(fc, mim, at + 4), (int)fc_u16(fc, mim, at + 6), (int)fc_u16(fc, mim, at + 8),
                                   (int)fc_u16(fc, mim, at + 10), at + 12 };
        at += n;
    }
    t = fc_from(t, 28 + (size_t)(fc_u32(fc, t, 8) - fc_u32(fc, t, 0)));
    first = fc_u32(fc, t, 8);
    end = fc_u32(fc, t, 12);
    if (d[q - 27] != 1 || (int)((end - first) / 14) != count)
        fc_die(fc, "the tiles of %s are not those of the disc", name);
    fc_set16(d + q - 26 + 12, 26);                      /* the script's changes of the palettes go to all pages of mixed tiles */
    done = fc_new(fc, (size_t)count * sizeof *done);
    for (int i = 0; i < count; i++) {
        Bytes e = fc_part(fc, t, first + 14 * (size_t)i, 14), c;
        unsigned clut = fc_u16(fc, e, 6), pg = fc_u16(fc, e, 8), to;
        uint8_t *z = d + q + TILE * (size_t)i, dots[DOTS];
        int pal = (int)(clut >> 6 & 511) - 480, black = -1, same;
        if (!(e.p[12] & 0x80) || (pg >> 5 & 3) != 2)
            continue;
        fc_part(fc, b, q + TILE * (size_t)i, TILE);
        if (pal < 0 || 256 * pal + 256 > colours)
            fc_die(fc, "%s has a tile without a palette", name);
        c = fc_part(fc, mim, 12 + 512 * (size_t)pal, 512);
        for (int k = 255; k >= 0; k--)                  /* as MapBlackPaletteIndex: these are left out, by index 0 */
            if (!c.p[2 * k] && !c.p[2 * k + 1])
                black = k;
        for (int r = 0; r < 16; r++) {
            row(fc, mim, part, parts, (int)(pg & 15) * 64, (int)(pg >> 4 & 1) * 256, !(pg >> 7 & 3), e.p[4], e.p[5] + r, dots + 16 * r);
            for (int k = 16 * r; k < 16 * r + 16; k++)
                dots[k] = !c.p[2 * dots[k]] && !c.p[2 * dots[k] + 1] ? 0 : dots[k] || black < 0 ? dots[k] : (uint8_t)black;
        }
        memcpy(z, e.p, 4);
        fc_set16(z + 20, (unsigned)pal);
        z[28] = 2;
        to = fc_u16(fc, b, q + TILE * (size_t)i + 32);
        for (same = 0; same < dones && memcmp(done[same].dots, dots, DOTS); same++)
            ;
        if (to > 25) {                                  /* past the pages of mixed tiles: the same dots stand on one of them */
            if (same == dones)
                fc_die(fc, "%s has a tile without a page", name);
            memcpy(z + 12, done[same].place, 4);
            memcpy(z + 32, done[same].page, 2);
            memcpy(z + 40, done[same].more, 8);
            continue;
        }
        for (size_t r = 0; r < 16; r++) {
            size_t o = page[to] + (fc_u16(fc, b, (size_t)(z - d) + 14) + r) * 256 + fc_u16(fc, b, (size_t)(z - d) + 12);
            fc_part(fc, b, o, 16);
            memcpy(d + o, dots + 16 * r, 16);
        }
        if (same == dones) {
            Done *n = &done[dones++];
            memcpy(n->dots, dots, DOTS);
            memcpy(n->place, z + 12, 4);
            memcpy(n->page, z + 32, 2);
            memcpy(n->more, z + 40, 8);
        }
    }
    return b;
}

/* ---- Vincent's own first three moves ---- */

static Bytes with_vincents_moves(Fc *fc, Bytes field, const char *name)
{
    static const char kHis[] = "main_vincent.char";
    uint8_t *d = fc_new(fc, field.n);
    Bytes b = bytes(d, field.n);
    size_t m, q;
    memcpy(d, field.p, field.n);
    m = (size_t)fc_u32(fc, b, 14) + 4;
    q = m + 6;
    for (unsigned k = fc_u16(fc, b, m + 2); k; k--) {
        size_t n = fc_u16(fc, b, q), len = sizeof kHis - 1;
        int his = n >= len && !memcmp(fc_part(fc, b, q + 2, n).p + n - len, kHis, len);
        unsigned moves;
        q += 4 + n;
        moves = fc_u16(fc, b, q + 12);
        q += 44;
        for (unsigned i = 0; i < moves; i++) {
            if (his && i < 3) {
                fc_part(fc, b, q + 2, 4);
                for (int c = 0; c < 4; c++) {
                    uint8_t was = d[q + 2 + (size_t)c];
                    if ((was >= 'a' && was <= 'z' ? was - 32 : was) != kVincentMoves[i][0][c])
                        fc_die(fc, "Vincent in %s does not have the moves of Cloud", name);
                    d[q + 2 + (size_t)c] = (uint8_t)kVincentMoves[i][1][c];
                }
            }
            q += 4 + fc_u16(fc, b, q);
        }
    }
    return b;
}

/* ---- the archives ---- */

typedef struct Entry { char name[21]; size_t head, at; } Entry;

static int by_place(const void *a, const void *b)
{
    const Entry *x = a, *y = b;
    return x->at != y->at ? (x->at > y->at) - (x->at < y->at) : (x->head > y->head) - (x->head < y->head);
}

static int listed(const char *const *list, int n, const char *name)
{
    while (n--)
        if (!strcmp(list[n], name))
            return 1;
    return 0;
}

static int in_list(const Changed *list, int n, const char *field)
{
    while (n--)
        if (!strcmp(list[n].field, field))
            return 1;
    return 0;
}

static void all_there(Fc *fc, const Changed *list, int count, const Entry *e, size_t n)
{
    for (int u = 0; u < count; u++) {
        size_t i;
        for (i = 0; i < n && strcmp(e[i].name, list[u].field); i++)
            ;
        if (i == n && strcmp(list[u].field, "world"))
            fc_die(fc, "there is no field %s", list[u].field);
    }
}

/* a field's number in the game: its place in the list "maplist"; WORLD: none, as the archive has other files too */
static unsigned field_number(Fc *fc, Bytes maps, const char *name)
{
    for (unsigned i = 0, n = fc_u16(fc, maps, 0); i < n; i++) {
        Bytes m = fc_part(fc, maps, 2 + 32 * (size_t)i, 32);
        size_t k = 0;
        while (k < 32 && m.p[k] && (m.p[k] >= 'A' && m.p[k] <= 'Z' ? m.p[k] + 32 : m.p[k]) == (uint8_t)name[k])
            k++;
        if (k < 32 && !m.p[k] && !name[k])
            return i;
    }
    return WORLD;
}

/* a field's file as it will be; .p NULL when nothing in it changes */
static Bytes one_field(Fc *fc, const char *name, unsigned number, Bytes packed, Disc *usa, English *e)
{
    int dark = listed(kDarkFields, kDarkFieldsCount, name), vincent = listed(kVincentFields, kVincentFieldsCount, name);
    int words = in_list(kCorrected, kCorrectedCount, name) || in_list(kUncensored, kUncensoredCount, name);
    Bytes d, s, now;
    Texts was;
    size_t at, n;
    long move;
    Grow g = { fc };
    if (!dark && !vincent && !words)
        return (Bytes){ 0 };
    d = fc_lzs_file(fc, packed);
    if (dark)
        d = with_dark_tiles(fc, d, usa, name);
    if (vincent)
        d = with_vincents_moves(fc, d, name);
    if (!words)
        return fc_lzs_pack(fc, d);
    at = fc_u32(fc, d, 6);
    n = fc_u32(fc, d, at);
    s = fc_part(fc, d, at + 4, n);
    was = texts_of(fc, s, fc_u16(fc, s, 4));
    now = with_texts(fc, s, changed(fc, name, number, was, usa, e));
    move = (long)now.n - (long)n;
    put(&g, d.p, at);
    for (size_t i = 1; i < 9; i++)                      /* the sections behind it move */
        fc_set32(g.p + 6 + 4 * i, (uint32_t)((long)fc_u32(fc, d, 6 + 4 * i) + move));
    put32(&g, (uint32_t)now.n);
    put_bytes(&g, now);
    put_bytes(&g, fc_from(d, at + 4 + n));
    return fc_lzs_pack(fc, grown(&g));
}

Bytes fc_uncensor_fields(Fc *fc, Bytes b, Disc *usa, English *english)
{
    size_t n = fc_u32(fc, b, 12), at = 0;
    Entry *e = fc_new(fc, n * sizeof *e);
    Grow out = { fc };
    Bytes maps = { 0 };
    out.cap = b.n + (8 << 20);
    out.p = fc_new(fc, out.cap);
    for (size_t i = 0; i < n; i++) {
        size_t head = 16 + 27 * i;
        for (size_t k = 0; k < 20; k++) {
            unsigned c = fc_u8(fc, b, head + k);
            e[i].name[k] = (char)(c >= 'A' && c <= 'Z' ? c + 32 : c);
        }
        e[i].head = head + 20;
        e[i].at = fc_u32(fc, b, head + 20);
    }
    qsort(e, n, sizeof *e, by_place);
    all_there(fc, kCorrected, kCorrectedCount, e, n);
    all_there(fc, kUncensored, kUncensoredCount, e, n);
    for (size_t i = 0; i < n; i++)
        if (!strcmp(e[i].name, "maplist"))
            maps = fc_part(fc, b, e[i].at + 24, fc_u32(fc, b, e[i].at + 20));
    for (size_t i = 0; i < n; i++) {
        size_t o = e[i].at, size = fc_u32(fc, b, o + 20);
        Bytes data = fc_part(fc, b, o + 24, size), now;
        int mark = fc_mark(fc);
        if (o < at)
            fc_die(fc, "the archive of the fields is not as expected");
        now = one_field(fc, e[i].name, field_number(fc, maps, e[i].name), data, usa, english);
        if (now.p) {
            put(&out, b.p + at, o - at);
            fc_set32(out.p + e[i].head, (uint32_t)out.n);
            put(&out, b.p + o, 20);
            put32(&out, (uint32_t)now.n);
            put_bytes(&out, now);
        } else {
            put(&out, b.p + at, o - at);
            fc_set32(out.p + e[i].head, (uint32_t)out.n);
            put(&out, b.p + o, 24 + size);
        }
        at = o + 24 + size;
        fc_release(fc, mark);
        fc_say(fc, (double)i / (double)n, NULL);
    }
    put(&out, b.p + at, b.n - at);
    return grown(&out);
}

/* the world map's messages: one file of the archive, which stays as long as it is */
Bytes fc_uncensor_world(Fc *fc, Bytes b, English *e)
{
    uint8_t *d = fc_new(fc, b.n);
    Bytes world = bytes(d, b.n);
    memcpy(d, b.p, b.n);
    for (size_t i = 0, n = fc_u32(fc, world, 12); i < n; i++) {
        size_t head = 16 + 27 * i, o, size, free = 0;
        Bytes m, *now;
        Texts was;
        if (strcmp((const char *)fc_part(fc, world, head, 20).p, "mes"))
            continue;
        o = fc_u32(fc, world, head + 20);
        size = fc_u32(fc, world, o + 20);
        m = fc_part(fc, b, o + 24, size);
        was = texts_of(fc, m, 0);
        now = changed(fc, "world", WORLD, was, NULL, e);
        for (int k = 0; k < was.n; k++) {
            size_t end = fc_u16(fc, m, 2 + 2 * (size_t)k) + was.text[k].n + 1;
            free = end > free ? end : free;
        }
        for (int k = 0; k < was.n; k++) {
            size_t at = fc_u16(fc, m, 2 + 2 * (size_t)k), next = free;
            if (!now[k].p)
                continue;
            for (int j = 0; j < was.n; j++) {
                size_t a = fc_u16(fc, m, 2 + 2 * (size_t)j);
                if (a > at && a < next)
                    next = a;
            }
            if (now[k].n + 1 > next - at) {             /* it would grow past the next: behind the last there is room */
                at = free;
                free += now[k].n + 1;
                if (free > size)
                    fc_die(fc, "message %d of the world map has no room", k);
                fc_set16(d + o + 24 + 2 + 2 * k, (unsigned)at);
            }
            memcpy(d + o + 24 + at, now[k].p, now[k].n);
            d[o + 24 + at + now[k].n] = 0xFF;
        }
    }
    return world;
}
