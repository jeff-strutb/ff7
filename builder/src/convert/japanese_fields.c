/* japanese_fields.c: the Japanese text of the fields and the world map, by the places in the PC's scripts:
 * native/tools/japanese_fields.py, which has the files' form and says how the two releases' scripts pair. */
#include <stdlib.h>
#include "tables.h"

enum { MESSAGE = 0x40, MAP_NAME = 0x43, CHOICE = 0x48, WINDOW = 0x50, RESIZE = 0x2F, EXTRA = 0x36, CHARACTER = 0x0F, LINE = 0xE7,
       REGIONS = 20, WORLD_TEXTS = 0x1E5C0, WIDTHS = 1302 };

static int is_window(unsigned op) { return op == WINDOW || op == RESIZE; }
static int is_text(unsigned op) { return op == MESSAGE || op == CHOICE; }
static size_t text_at(unsigned op) { return op == MESSAGE ? 2 : op == MAP_NAME ? 1 : 3; }

/* ---- texts ---- */

/* the place of the end mark, -1 when there is none. The lengths of the codes are the same in both releases */
static long end_of(Bytes t)
{
    for (size_t i = 0; i < t.n;) {
        unsigned c = t.p[i], next = i + 1 < t.n ? t.p[i + 1] : 0;
        if (c == 0xFF)
            return (long)i;
        i += c == 0xFE ? (next == 0xDD ? 4 : next == 0xE2 ? 6 : 2) : c >= 0xFA ? 2 : 1;
    }
    return -1;
}

typedef struct Texts { int n; Bytes *text; } Texts;         /* with their end marks; .p NULL: none */

/* the number in front is a byte's: the first text's place says how many there are */
static Texts texts_of(Fc *fc, Bytes s)
{
    size_t so = fc_u16(fc, s, 4);
    Texts t = { 0 };
    if (!so || so + 4 > s.n || fc_starts(s, so, "AKAO", 4))
        return t;
    t.n = ((int)fc_u16(fc, s, so + 2) - 2) / 2;
    t.text = fc_new(fc, (size_t)(t.n < 0 ? 0 : t.n) * sizeof *t.text);
    for (int i = 0; i < t.n; i++) {
        Bytes b = fc_from(s, so + fc_u16(fc, s, so + 2 + 2 * (size_t)i));
        long e = end_of(b);
        if (e >= 0 && !fc_starts(b, 0, "AKAO", 4))
            t.text[i] = bytes(b.p, (size_t)e + 1);
    }
    return t;
}

static Bytes text(const Texts *t, unsigned n) { return n < (unsigned)(t->n < 0 ? 0 : t->n) ? t->text[n] : (Bytes){ 0 }; }

static Bytes replaced(Fc *fc, Bytes t, Bytes was, Bytes is)
{
    Grow g = { fc };
    size_t at = 0;
    long hit;
    while ((hit = fc_find(t, was.p, was.n, at)) >= 0) {
        put(&g, t.p + at, (size_t)hit - at);
        put_bytes(&g, is);
        at = (size_t)hit + was.n;
    }
    put(&g, t.p + at, t.n - at);
    return grown(&g);
}

/* how wide the widest line of a text is, and how many lines the longest page has. A name counts as six letters, a number
 * as five */
typedef struct Extent { int width, lines; } Extent;

static Extent extent(Fc *fc, Bytes t, Bytes widths)
{
    static const uint16_t kPage[] = { 231, 441, 672, 882, 1092 };       /* where the widths of each page start */
    Extent e = { 0, 0 };
    int x = 0, lines = 0, even = 0;
    for (size_t i = 0;;) {
        unsigned c = fc_u8(fc, t, i++), next = i < t.n ? t.p[i] : 0, w;
        int n = 1;
        size_t at = c;
        if (c == 0xFF || c == LINE || c == 0xE8 || c == 0xE9 || (c == 0xFE && next == 0xE0)) {
            if (x > e.width)
                e.width = x;
            if (++lines > e.lines)
                e.lines = lines;
            x = 0;
            if (c == 0xFF)
                return e;
            if (c != LINE) {
                lines = 0;
                i += c == 0xFE;
            }
            continue;
        }
        if (c >= 0xEA && c <= 0xF5) {
            n = 6;
            at = 0x9C;
        } else if (c >= 0xF6 && c <= 0xF9) {
            x += 16;
            continue;
        } else if (c == 0xFE && next >= 0xD2) {
            n = next == 0xDE || next == 0xE1 ? 5 : next == 0xDF ? 4 : next == 0xE2 ? 6 : 0;
            at = 0x33;
            even ^= next == 0xE9;
            i += next == 0xDD ? 3 : next == 0xE2 ? 5 : 1;
        } else if (c >= 0xFA) {
            at = (size_t)kPage[c - 0xFA] + next;
            i++;
        }
        w = fc_u8(fc, widths, at);
        x += n * (even ? 13 : (int)((w & 31) + (w >> 5)));
    }
}

/* the bytes of the letter or code there */
static size_t unit(Bytes t, size_t i)
{
    unsigned c = t.p[i];
    if (c == 0xFE && i + 1 < t.n && t.p[i + 1] >= 0xD2)
        return t.p[i + 1] == 0xDD ? 4 : t.p[i + 1] == 0xE2 ? 6 : 2;
    return c >= 0xFA && c <= 0xFE ? 2 : 1;
}

static int there(Bytes t, size_t i, Text w) { return fc_starts(t, i, (const char *)w.p, w.n); }

/* the text with the names of the buttons that they have in the port, in place of the PlayStation's */
static Bytes buttons(Fc *fc, Bytes from)
{
    Grow g = { fc }, own = { fc };
    int inside = 0;                                         /* behind an opened bracket */
    Bytes t;
    put_bytes(&own, from);
    t = grown(&own);
    for (size_t i = 0; i < t.n;) {
        size_t q = t.p[i] == kQuoted[0], n = unit(t, i);
        const Sign *hit = NULL;
        if (there(t, i, kDefault)) {
            i += kDefault.n;
            continue;
        }
        for (int k = 0; k < kSignsCount && !hit; k++) {
            size_t e = i + q + kSigns[k].there.n;
            if (there(t, i + q, kSigns[k].there) &&
                (!q || (e < t.n && t.p[e] == kQuoted[1]) || (there(t, e, kButton) && e + kButton.n < t.n && t.p[e + kButton.n] == kQuoted[1])))
                hit = &kSigns[k];
        }
        if (!hit) {
            if (n > t.n - i)
                n = t.n - i;
            if (n == 1 && t.p[i] == kOpened)
                inside = 1;
            if (n == 1 && t.p[i] == kClosed)
                inside = 0;
            put(&g, t.p + i, n);
            i += n;
            continue;
        }
        i += q + hit->there.n;
        if (there(t, i, kButton)) {
            i += kButton.n;
        } else if (i + 2 <= t.n && t.p[i] == 0xFE && t.p[i + 1] >= 0xD2 && unit(t, i) == 2 && there(t, i + 2, kButton)) {
            memmove(own.p + i + 2, own.p + i + 2 + kButton.n, t.n - i - 2 - kButton.n);     /* behind a colour */
            t.n -= kButton.n;
        }
        if (q) {
            i++;
            if (there(t, i, kButton))
                i += kButton.n;
        }
        if (!inside)
            put8(&g, kOpened);
        put_bytes(&g, hit->name);
        if (!inside)
            put8(&g, kClosed);
    }
    return grown(&g);
}

/* ---- the scripts, and how they pair ---- */

typedef struct Step { size_t at; Bytes b; } Step;           /* an instruction */
typedef struct Code { Step *step; int n; } Code;
typedef struct Script { int n; char (*who)[9]; Code *code; } Script;    /* 32 for each entity */

static int by_number(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

static Script script_of(Fc *fc, Bytes s)
{
    Script r = { (int)fc_u8(fc, s, 2), NULL, NULL };
    int so = (int)fc_u16(fc, s, 4), edges = 0, *edge = fc_new(fc, ((size_t)r.n * 32 + 1) * sizeof *edge);
    size_t table = 32 + 8 * (size_t)r.n + 4 * (size_t)fc_u16(fc, s, 6);
    r.who = fc_new(fc, ((size_t)r.n + 1) * sizeof *r.who);
    r.code = fc_new(fc, ((size_t)r.n * 32 + 1) * sizeof *r.code);
    for (int i = 0; i < r.n; i++)
        memcpy(r.who[i], fc_part(fc, s, 32 + 8 * (size_t)i, 8).p, 8);
#define START(k) ((int)fc_u16(fc, s, table + 2 * (size_t)(k)))
    for (int k = 0; k < 32 * r.n; k++)
        if (START(k) < so)
            edge[edges++] = START(k);
    edge[edges++] = so;
    qsort(edge, (size_t)edges, sizeof *edge, by_number);
    for (int k = 0; k < 32 * r.n; k++) {
        int a = START(k), z = so, cap = 0;
        Code *c = &r.code[k];
        if (a >= so || (k % 32 && a == START(k - 1)))
            continue;
        for (int i = edges - 1; i >= 0 && edge[i] > a; i--)
            z = edge[i];
        for (size_t i = (size_t)a; i < (size_t)z;) {
            unsigned op = fc_u8(fc, s, i);
            size_t n = op == 0x0F ? 2 + (size_t)fc_special_size(fc_u8(fc, s, i + 1)) :
                       op == 0x28 ? (fc_u8(fc, s, i + 1) > 3 ? fc_u8(fc, s, i + 1) : 3) : kSizes[op];
            if (c->n == cap) {
                cap = cap * 2 + 32;
                c->step = fc_more(fc, c->step, (size_t)cap * sizeof *c->step);
            }
            c->step[c->n++] = (Step){ i, bytes(s.p + i, n < s.n - i ? n : s.n - i) };
            i += n;
        }
    }
#undef START
    return r;
}

/* what two instructions must have alike to be a pair, as bytes: not the lengths of jumps, the numbers of texts and the
 * sizes. The first is the code, or that of its short form */
static Bytes likeness(Fc *fc, Bytes b)
{
    Grow g = { fc };
    unsigned o = b.p[0];
    size_t from = 1, to = b.n;
    int whole = 1;                                          /* its arguments, not some of them */
    if (o == 0x10 || o == 0x11 || o == 0x12 || o == 0x13 || o == MAP_NAME || o == 0x24) {
        o -= o == 0x11 || o == 0x13;
        whole = 0, to = 1;
    } else if (o == 0x14 || o == 0x16 || o == 0x18 || (o >= 0x30 && o <= 0x32) || o == 0xCB || o == 0xCC) {
        to = b.n > 2 ? b.n - 1 : 1;
    } else if (o == 0x15 || o == 0x17 || o == 0x19) {
        o--;
        to = b.n > 3 ? b.n - 2 : 1;
    } else if (o == CHOICE) {
        uint8_t k[] = { CHOICE, 0, (uint8_t)fc_u8(fc, b, 1), (uint8_t)fc_u8(fc, b, 2), (uint8_t)fc_u8(fc, b, 6) };
        put(&g, k, sizeof k);
        return grown(&g);
    } else if (is_window(o)) {
        o = WINDOW;
        whole = 0, to = 2;
    } else if (o == MESSAGE || o == 0x51 || o == 0x55 || o == EXTRA) {
        whole = 0, to = 2;
    } else if (o == CHARACTER && fc_u8(fc, b, 1) == 0xFD) {
        whole = 0, to = 3;
    }
    put8(&g, o);
    put8(&g, (unsigned)whole);
    if (to > from && to <= b.n)
        put(&g, b.p + from, to - from);
    return grown(&g);
}

/* for each step of a the one of b that is its pair, or -1 */
static int *pairs(Fc *fc, Code a, Code b)
{
    int n = a.n + b.n, *id, *op, runs;
    int *out = fc_new(fc, ((size_t)a.n + 1) * sizeof *out), i1 = 0, j1 = 0, mark = fc_mark(fc);
    Pool *known;
    Run *run;
    for (int i = 0; i < a.n; i++)
        out[i] = -1;
    if (!a.n || !b.n)
        return out;
    known = fc_pool(fc, 0);
    id = fc_new(fc, ((size_t)n + 1) * 2 * sizeof *id);
    op = id + n + 1;
    for (int i = 0; i < n; i++) {
        Bytes l = likeness(fc, i < a.n ? a.step[i].b : b.step[i - a.n].b);
        Grow g = { fc };
        put8(&g, (unsigned)l.n);                            /* (one after the other in the pool: none is the end of another) */
        put_bytes(&g, l);
        id[i] = (int)fc_pooled(known, grown(&g));
        op[i] = l.p[0];
    }
    run = fc_match(fc, id, a.n, id + a.n, b.n, &runs);
    for (int k = 0; k < runs; k++) {
        const Run *r = &run[k];
        if (r->a > i1 && r->b > j1) {                       /* where the arguments differ, by the codes alone */
            int more;
            Run *s = fc_match(fc, op + i1, r->a - i1, op + a.n + j1, r->b - j1, &more);
            for (int m = 0; m < more; m++)
                for (int x = 0; x < s[m].n; x++)
                    out[i1 + s[m].a + x] = j1 + s[m].b + x;
        }
        for (int x = 0; x < r->n; x++)
            out[r->a + x] = r->b + x;
        i1 = r->a + r->n;
        j1 = r->b + r->n;
    }
    fc_release(fc, mark);
    return out;
}

/* ---- a field's rows ---- */

typedef struct Row {
    int is, op, window, lines[2], place[4];                 /* lines: of a choice; place: of a window, a number */
    Bytes text, english;
} Row;

/* what stays of the fields: their texts in one pool, their rows one field after the other, in the order of their places */
typedef struct Place { uint32_t at, size; } Place;
typedef struct Kept { size_t at; int op, window, lines[2], place[4]; Place text, english; } Kept;
typedef struct Name { Place english, text; int count, order; } Name;
typedef struct All { Fc *fc; Pool *text; Kept *row; Name *name; int rows, row_cap, names, name_cap; } All;

static Place keep(All *l, Bytes t) { return (Place){ fc_pooled(l->text, t), (uint32_t)t.n }; }
static Bytes kept(const All *l, Place p) { return bytes(l->text->body.p + p.at, p.size); }

static void rect(Fc *fc, Bytes b, int r[4])
{
    for (size_t i = 0; i < 4; i++)
        r[i] = (int16_t)fc_u16(fc, b, 2 + 2 * i);
}

/* the last instruction before the i-th that places the same window, or -1 */
static int window_before(Code c, int i)
{
    unsigned w = c.step[i].b.p[c.step[i].b.p[0] == CHOICE ? 2 : 1];
    while (--i >= 0)
        if (is_window(c.step[i].b.p[0]) && c.step[i].b.p[1] == w)
            return i;
    return -1;
}

static int half(int v) { return v >= 0 ? v / 2 : -((1 - v) / 2); }      /* rounded down */

/* a window for a text where the PC's is and the Japanese script sets none: 8 left of the text and 12 right of it, as most
 * of the disc's own have, and as many lines as the longest page */
static void fitting(const int r[4], Extent e, int out[4])
{
    int width = e.width + 20 < 304 ? e.width + 20 : 304, height = (e.lines < 13 ? e.lines : 13) * 16 + 9;
    int now[4] = { r[0] + half(r[2] - width), r[1] + (r[1] > 100 ? r[3] - height : 0), width, height };
    memcpy(out, now, sizeof now);
}

/* a page of the shop's list: what is in hand, the other page, five things, nothing */
static Bytes shop_page(Fc *fc, Bytes t, int first, int page)
{
    static const uint8_t kMark[] = { 0xFE, 0xE9 };
    Bytes line[64];
    int n = 0;
    size_t from = 0;
    Grow g = { fc };
    for (size_t i = 0; i < t.n && n < 64; i++)
        if (t.p[i] == LINE || i + 1 == t.n) {
            line[n++] = bytes(t.p + from, i - from);
            from = i + 1;
        }
    if (n < 12)
        fc_die(fc, "the shop's list is not as expected");
    put_bytes(&g, line[0]);
    put8(&g, LINE);
    put_bytes(&g, kShopPages[page]);
    for (int i = 1 + first; i < 6 + first; i++) {
        put8(&g, LINE);
        put_bytes(&g, replaced(fc, line[i], bytes(kMark, 2), bytes(kMark, 0)));
    }
    put8(&g, LINE);
    put_bytes(&g, line[11]);
    put8(&g, 0xFF);
    return grown(&g);
}

static const Text *own_text(const Own *l, int n, const char *field, size_t at)
{
    for (; n--; l++)
        if (l->at == (int)at && !strcmp(l->field, field))
            return &l->text;
    return NULL;
}

/* puts the names of the buttons in, and makes a window wider where they need it */
static void name_buttons(Fc *fc, const char *name, Script s, Row *rows, Bytes widths)
{
    for (int k = 0; k < 32 * s.n; k++)
        for (int m = 0; m < s.code[k].n; m++) {
            Step x = s.code[k].step[m];
            Row *r = &rows[x.at];
            const Text *own;
            Bytes t;
            Extent was, is;
            int w, need, p[4], left;
            if (!is_text(x.b.p[0]) || !r->is)
                continue;
            own = own_text(kOwn, kOwnCount, name, x.at);
            t = own ? *own : buttons(fc, r->text);
            if (fc_same(t, r->text))
                continue;
            for (int i = 0; i < kShorterCount; i++)
                if (!strcmp(kShorter[i].field, name))
                    t = replaced(fc, t, kShorter[i].was, kShorter[i].is);
            was = extent(fc, r->text, widths);
            is = extent(fc, t, widths);
            r->text = t;
            w = window_before(s.code[k], m);
            if (is.width <= was.width || w < 0)
                continue;
            x = s.code[k].step[w];
            r = &rows[x.at];
            if (r->is)
                memcpy(p, r->place, sizeof p);
            else
                rect(fc, x.b, p);
            need = is.width + 20 < 312 ? is.width + 20 : 312;
            if (p[2] >= need || is.width + 8 <= p[2])
                continue;
            left = p[0] - (need - p[2]) / 2;
            if (left > 316 - need)
                left = 316 - need;
            *r = (Row){ .is = 1, .op = WINDOW, .window = x.b.p[1], .place = { left > 4 ? left : 4, p[1], need, p[3] } };
        }
}

static void add_name(All *l, Bytes english, Bytes t)
{
    Place e = keep(l, english), p = keep(l, t);
    for (int i = 0; i < l->names; i++)
        if (l->name[i].english.at == e.at && l->name[i].text.at == p.at) {
            l->name[i].count++;
            return;
        }
    if (l->names == l->name_cap)
        l->name = fc_more(l->fc, l->name, (size_t)(l->name_cap *= 2) * sizeof *l->name);
    l->name[l->names] = (Name){ e, p, 1, l->names };
    l->names++;
}

/* the one Japanese text that stands, elsewhere in the field, where the PC's text n does; -1: none or several */
static int elsewhere(Fc *fc, Script a, Script b, unsigned op, unsigned n)
{
    int found = -1;
    for (int k = 0; k < 32 * a.n && k < 32 * b.n; k++) {
        int *pair;
        if (strcmp(a.who[k / 32], b.who[k / 32]))
            continue;
        pair = pairs(fc, a.code[k], b.code[k]);
        for (int m = 0; m < a.code[k].n; m++) {
            Bytes x = a.code[k].step[m].b;
            int is;
            if (pair[m] < 0 || x.p[0] != op || x.p[text_at(op)] != n)
                continue;
            is = b.code[k].step[pair[m]].b.p[text_at(op)];
            if (found >= 0 && found != is)
                return -1;
            found = is;
        }
    }
    return found;
}

static void one_field(Fc *fc, All *all, const char *name, Bytes pc, Bytes ps, Bytes widths)
{
    Texts en = texts_of(fc, pc), ja = texts_of(fc, ps);
    Script a = script_of(fc, pc), b = script_of(fc, ps);
    Row *rows = fc_new(fc, (pc.n + 1) * sizeof *rows);

    for (int k = 0; k < 32 * a.n; k++) {
        Code code = a.code[k], other = { 0 };
        int *pair, nth = 0, j;
        if (!code.n)
            continue;
        for (int i = 0; i < k / 32; i++)                    /* an entity is known by its name, the n-th of that name */
            nth += !strcmp(a.who[i], a.who[k / 32]);
        for (j = 0; j < b.n && (strcmp(b.who[j], a.who[k / 32]) || nth--); j++)
            ;
        if (j < b.n)
            other = b.code[32 * j + k % 32];
        pair = pairs(fc, code, other);
        for (int m = 0; m < code.n; m++) {                  /* a shelf's message is another one, and so is its window */
            int w, v, l;
            if (code.step[m].b.p[0] != MESSAGE)
                continue;
            for (l = 0; l < kShelvesCount && (kShelves[l].at != (int)code.step[m].at || strcmp(kShelves[l].field, name)); l++)
                ;
            if (l == kShelvesCount)
                continue;
            for (v = 0; v < other.n && !(is_text(other.step[v].b.p[0]) && other.step[v].b.p[text_at(other.step[v].b.p[0])] == kShelves[l].message); v++)
                ;
            if (v == other.n)
                fc_die(fc, "%s: the Japanese script has no message %d", name, kShelves[l].message);
            pair[m] = v;
            w = window_before(code, m);
            v = window_before(other, v);
            if (w >= 0 && v >= 0)
                pair[w] = v;
        }
        for (int m = 0; m < code.n; m++) {
            Bytes x = code.step[m].b, y = pair[m] >= 0 ? other.step[pair[m]].b : (Bytes){ 0 }, t;
            size_t at = code.step[m].at;
            unsigned op = x.p[0];
            Row *r = &rows[at];
            if (is_text(op)) {
                const Text *door = own_text(kDoors, kDoorsCount, name, at);
                int n, s;
                for (s = 0; s < kShopCount && (strcmp(name, "coloin1") || kShop[s].at != (int)at); s++)
                    ;
                if (s < kShopCount) {
                    *r = (Row){ .is = 1, .op = (int)op, .window = x.p[2], .lines = { x.p[4], x.p[5] },
                                .text = shop_page(fc, text(&ja, (unsigned)kShop[s].message), kShop[s].first, kShop[s].page) };
                    continue;
                }
                if (door) {
                    *r = (Row){ .is = 1, .op = (int)op, .window = x.p[1], .text = *door };
                    continue;
                }
                n = y.p ? y.p[text_at(op)] : elsewhere(fc, a, b, op, x.p[text_at(op)]);
                if (n < 0 || !(t = text(&ja, (unsigned)n)).p)
                    continue;
                *r = (Row){ .is = 1, .op = (int)op, .window = x.p[op == CHOICE ? 2 : 1], .text = t };
                if (op == CHOICE) {
                    r->lines[0] = (y.p ? y : x).p[4];
                    r->lines[1] = (y.p ? y : x).p[5];
                    if (y.p && y.p[5] - y.p[4] != x.p[5] - x.p[4]) {        /* only in the makers' test rooms */
                        r->lines[0] = x.p[4];
                        r->lines[1] = x.p[5] < y.p[5] ? x.p[5] : y.p[5];
                    }
                }
            } else if (op == MAP_NAME) {
                static const uint8_t kPair[3][3] = { { 0xE2, 0x0C, 0x00 }, { 0xE3, 0x0E, 0x02 }, { 0xE4, 0xA9, 0x02 } };
                int n = y.p ? y.p[1] : !strcmp(name, "sichi") ? 0 : -1;     /* (its own script does not give its name) */
                Bytes e = text(&en, x.p[1]);
                if (n < 0 || !e.p || !(t = text(&ja, (unsigned)n)).p)
                    continue;
                for (int i = 0; i < 3; i++)
                    e = replaced(fc, e, bytes(kPair[i], 1), bytes(kPair[i] + 1, 2));
                *r = (Row){ .is = 1, .op = MAP_NAME, .text = t, .english = e };
                add_name(all, e, t);
            } else if (is_window(op)) {
                int p[4], was[4], shop = 0, have = 0;
                rect(fc, x, was);
                for (int i = 0; i < kShopWindowsCount; i++)
                    shop |= !strcmp(name, "coloin1") && kShopWindows[i] == (int)at;
                if (shop) {                                 /* as wide as the list's own, with eight lines */
                    for (int i = 0; i < other.n && !have; i++)
                        if (other.step[i].b.p[0] == RESIZE) {
                            rect(fc, other.step[i].b, p);
                            have = p[3] == 12 * 16 + 9;
                        }
                    if (!have)
                        fc_die(fc, "the shop's window is not as expected");
                    p[3] = 8 * 16 + 9;
                } else if (y.p) {
                    rect(fc, y, p);
                    have = memcmp(p, was, sizeof p) != 0;
                } else {                                    /* the window its message has in Japanese, if the text fits it */
                    for (int l = m + 1; l < code.n; l++) {
                        Bytes z = code.step[l].b;
                        int v;
                        Extent e = { 0, 0 };
                        if (is_window(z.p[0]) && z.p[1] == x.p[1])
                            break;
                        if (!is_text(z.p[0]) || z.p[z.p[0] == CHOICE ? 2 : 1] != x.p[1] || pair[l] < 0)
                            continue;
                        t = text(&ja, other.step[pair[l]].b.p[text_at(z.p[0])]);
                        v = window_before(other, pair[l]);
                        if ((have = v >= 0))
                            rect(fc, other.step[v].b, p);
                        if (t.p)
                            e = extent(fc, t, widths);
                        if (t.p && (!have || p[2] < 8 + e.width)) {
                            fitting(was, e, p);
                            have = 1;
                        }
                        break;
                    }
                }
                if (have) {
                    *r = (Row){ .is = 1, .op = WINDOW, .window = x.p[1] };
                    memcpy(r->place, p, sizeof p);
                }
            } else if (op == EXTRA && y.p && (y.p[3] != x.p[3] || y.p[4] != x.p[4])) {
                *r = (Row){ .is = 1, .op = EXTRA, .window = x.p[1], .place = { y.p[3], y.p[4] } };
            } else if (op == CHARACTER && x.p[1] == 0xFD && y.p && y.p[1] == 0xFD && (t = text(&ja, y.p[3])).p) {
                *r = (Row){ .is = 1, .op = CHARACTER, .text = t };
            }
        }
    }
    name_buttons(fc, name, a, rows, widths);
    for (size_t i = 0; i <= pc.n; i++) {
        const Row *r = &rows[i];
        Kept *k;
        if (!r->is)
            continue;
        if (all->rows == all->row_cap)
            all->row = fc_more(fc, all->row, (size_t)(all->row_cap *= 2) * sizeof *all->row);
        k = &all->row[all->rows++];
        *k = (Kept){ .at = i, .op = r->op, .window = r->window, .lines = { r->lines[0], r->lines[1] } };
        memcpy(k->place, r->place, sizeof k->place);
        if (r->text.p)
            k->text = keep(all, r->text);
        if (r->english.p)
            k->english = keep(all, r->english);
    }
}

/* ---- the lessons ---- */

typedef struct Orders { Fc *fc; Bytes *order; int n, cap; } Orders;

static void add_order(Orders *o, Bytes b)
{
    if (o->n == o->cap) {
        o->cap = o->cap * 2 + 64;
        o->order = fc_more(o->fc, o->order, (size_t)o->cap * sizeof *o->order);
    }
    o->order[o->n++] = b;
}

/* a lesson's script, up to and with its end: 0 a wait, 16 a text, 18 a place, 17 the end, any other a button */
static Orders orders(Fc *fc, Bytes d, size_t i)
{
    Orders o = { fc };
    while (i < d.n) {
        unsigned op = d.p[i];
        size_t n = op == 0 ? 3 : op == 18 ? 5 : 1;
        if (op == 16)
            n = (size_t)(end_of(fc_from(d, i + 1)) + 2);
        add_order(&o, fc_part(fc, d, i, n));
        i += n;
        if (op == 17)
            return o;
    }
    fc_die(fc, "a lesson does not end");
}

static int is_button(Bytes o) { return o.p[0] != 0 && o.p[0] != 16 && o.p[0] != 18 && o.p[0] != 0xFF; }

static int cards(int n) { return (n >= 6 && n < 12) || (n >= 19 && n <= 21) || (n >= 23 && n < 32); }

/* the Japanese script with the buttons of the PC's, whose menus it works */
static Bytes lesson(Fc *fc, int status, int saving, Orders en, Orders ja)
{
    enum { STATUS_TEXT = 38 };
    static const uint8_t kPress[] = { 9 }, kPlace[] = { 18, 60, 0, 34, 0 };
    int *p = fc_new(fc, ((size_t)en.n + 1) * sizeof *p), np = 0, *q, *at, nq = 0, runs, i1 = 0, j1 = 0, n = -1;
    uint8_t *drop;
    Run *run;
    Grow g = { fc };
    if (saving) {                                           /* without what it says of memory cards */
        Orders out = { fc }, kept = { fc };
        for (int i = 0; i < ja.n; i++) {
            n += ja.order[i].p[0] == 16;
            if (ja.order[i].p[0] != 16 || !cards(n))
                add_order(&out, ja.order[i]);
        }
        for (int i = 0; i < out.n; i++)
            if (out.order[i].p[0] != 18 || i + 1 == out.n || out.order[i + 1].p[0] != 18)
                add_order(&kept, out.order[i]);
        ja = kept;
    }
    if (status) {                                           /* the PC has the added effects on a page of their own */
        Orders out = { fc };
        for (int i = 0; i < ja.n; i++) {
            n += ja.order[i].p[0] == 16;
            if (ja.order[i].p[0] == 16 && n == STATUS_TEXT) {
                if (out.n && out.order[out.n - 1].p[0] == 18)
                    out.n--;
                add_order(&out, bytes(kPress, 1));
                add_order(&out, bytes(kPlace, 5));
            }
            add_order(&out, ja.order[i]);
        }
        ja = out;
    }
    q = fc_new(fc, ((size_t)ja.n + 1) * 2 * sizeof *q);
    at = q + ja.n + 1;
    drop = fc_new(fc, (size_t)ja.n + 1);
    for (int i = 0; i < en.n; i++)
        if (is_button(en.order[i]))
            p[np++] = en.order[i].p[0];
    for (int i = 0; i < ja.n; i++)
        if (is_button(ja.order[i])) {
            at[nq] = i;
            q[nq++] = ja.order[i].p[0];
        }
    run = fc_match(fc, p, np, q, nq, &runs);
    for (int k = 0; k < runs; k++) {
        if (run[k].a > i1)
            fc_die(fc, "the buttons of a lesson do not pair");
        for (int j = j1; j < run[k].b; j++)
            drop[at[j]] = 1;
        i1 = run[k].a + run[k].n;
        j1 = run[k].b + run[k].n;
    }
    for (int i = 0; i < ja.n; i++) {
        Bytes o = ja.order[i];
        if (drop[i])
            continue;
        if (o.p[0] == 16) {
            put8(&g, 16);
            put_bytes(&g, buttons(fc, fc_from(o, 1)));
        } else {
            put_bytes(&g, o);
        }
    }
    return grown(&g);
}

/* ---- the files ---- */

/* the script section of a field of the PC: the first of nine */
static Bytes pc_script(Fc *fc, Bytes b)
{
    size_t at = fc_u32(fc, fc_lzs(fc, fc_part(fc, b, 4, b.n < 200 ? b.n - 4 : 196), 10), 6), size;
    Bytes d = fc_from(b, 4);
    size = fc_u32(fc, fc_lzs(fc, d, at + 4), at);
    return fc_part(fc, fc_lzs(fc, d, at + 4 + size), at + 4, size);
}

static int by_count(const void *a, const void *b)
{
    const Name *x = a, *y = b;
    return x->count != y->count ? y->count - x->count : x->order - y->order;
}

static Bytes font_widths(Fc *fc, Bytes b)
{
    Bytes w = { 0 };
    while (b.n > 6 && fc_u16(fc, b, 0)) {
        size_t n = fc_u16(fc, b, 0);
        w = fc_gunzip(fc, fc_part(fc, b, 6, n));
        b = fc_from(b, 6 + n);
    }
    if (w.n < WIDTHS)
        fc_die(fc, "WINDOW.BIN is not the one of the Japanese release");
    return w;
}

static void world_file(Fc *fc, Disc *japan, const Lgp *world)
{
    Bytes b = fc_disc_read(japan, "WORLD/WORLD.BIN"), ja, en = fc_lgp_find(world, "mes");
    long gz = fc_find(b, "\x1f\x8b\x08", 3, 0);
    Pool *pool = fc_pool(fc, 8 + 16 * 62);
    Grow g = { fc };
    if (gz < 0 || !en.p)
        fc_die(fc, "the messages of the world map are missing");
    ja = fc_from(fc_gunzip(fc, fc_from(b, (size_t)gz)), WORLD_TEXTS);
    if (fc_u16(fc, ja, 0) != 62 || fc_u16(fc, en, 0) != 62)
        fc_die(fc, "the messages of the world map are not as expected");
    put(&g, "JAW1", 4);
    put32(&g, 62);
    for (size_t i = 0; i < 62; i++) {
        Bytes a = fc_from(ja, fc_u16(fc, ja, 2 + 2 * i)), e = fc_from(en, fc_u16(fc, en, 2 + 2 * i));
        a.n = (size_t)(end_of(a) + 1);
        e.n = (size_t)(end_of(e) + 1);
        put32(&g, fc_pooled(pool, buttons(fc, a)));
        put32(&g, i < REGIONS ? fc_pooled(pool, e) : 0);
        for (int k = 0; k < 4; k++)
            put16(&g, (unsigned)kWorldWindows[i][k]);
    }
    put_bytes(&g, grown(&pool->body));
    fc_put_file(fc, "ja/world.bin", grown(&g));
}

void fc_japanese_fields(Fc *fc, Disc *japan, const Lgp *fields, const Lgp *world)
{
    enum { NAME_AT = 0x8E34, NAME_ROOM = 12, NAMES = 9 };
    static const struct { const char *file, *field; int first, n; } kLessons[] = {
        { "mds7_w.tut", "mds7_w2", 1, 9 }, { "mds7pb.tut", "mds7pb_1", 3, 1 }, { "junpb.tut", "junpb_2", 1, 9 } };
    Bytes list = fc_lgp_find(fields, "maplist"), widths = font_widths(fc, fc_disc_read(japan, "INIT/WINDOW.BIN")), b;
    int listed = list.p ? (int)fc_u16(fc, list, 0) : 0, named = 0, count = 0, taught = 0, lesson_id[19];
    struct { int first, rows; } *field = fc_new(fc, ((size_t)listed + 1) * sizeof *field);
    char (*id)[33] = fc_new(fc, ((size_t)listed + 1) * sizeof *id);
    All all = { .fc = fc, .text = fc_pool(fc, 0), .row_cap = 1024, .name_cap = 512 };
    Bytes lessons[19];
    Pool *pool;
    Grow g = { fc };

    /* (what grows while the fields' own memory is given back must be there before it) */
    all.row = fc_new(fc, (size_t)all.row_cap * sizeof *all.row);
    all.name = fc_new(fc, (size_t)all.name_cap * sizeof *all.name);
    all.text->body.cap = 1 << 16;
    all.text->body.p = fc_new(fc, all.text->body.cap);
    for (int i = 0; i < listed; i++) {
        Bytes n = fc_part(fc, list, 2 + 32 * (size_t)i, 32);
        for (int k = 0; k < 32; k++)
            id[i][k] = (char)(n.p[k] >= 'A' && n.p[k] <= 'Z' ? n.p[k] + 32 : n.p[k]);
    }
    for (int i = 0; i < listed; i++) {
        const char *disc_name = id[i];
        char path[64];
        Bytes pc = fc_lgp_find(fields, id[i]);
        int again = 0, mark;
        for (int k = i + 1; k < listed; k++)
            again |= !strcmp(id[k], id[i]);                 /* (the last of two counts) */
        if (again)
            continue;
        count = i + 1;
        for (int k = 0; k < kRenamedCount; k++)
            if (!strcmp(kRenamed[k].pc, id[i]))
                disc_name = kRenamed[k].disc;
        snprintf(path, sizeof path, "FIELD/%s.DAT", disc_name);
        if (!pc.p || !fc_disc_find(japan, path))
            continue;
        mark = fc_mark(fc);
        field[i].first = all.rows;
        one_field(fc, &all, id[i], pc_script(fc, pc), fc_psx_script(fc, fc_disc_read(japan, path)), widths);
        field[i].rows = all.rows - field[i].first;
        fc_release(fc, mark);
        fc_say(fc, (double)i / listed, NULL);
    }
    qsort(all.name, (size_t)all.names, sizeof *all.name, by_count);
    for (int i = 0; i < all.names; i++)
        if (all.name[i].english.size != 1)                  /* (an empty one is no name) */
            all.name[named++] = all.name[i];
    for (int i = 0; i < 3; i++) {
        char path[64];
        Bytes d = fc_lgp_find(fields, kLessons[i].file), s;
        int whole = kLessons[i].n > 1, where = 0;
        snprintf(path, sizeof path, "FIELD/%s.DAT", kLessons[i].field);
        s = fc_psx_script(fc, fc_disc_read(japan, path));
        if (!d.p)
            fc_die(fc, "the PC game has no %s", kLessons[i].file);
        for (int k = 0; k < listed; k++)
            if (!strcmp(id[k], kLessons[i].field))
                where = k;
        for (int n = 0; n < kLessons[i].n; n++) {
            size_t at = fc_u32(fc, s, 32 + 8 * (size_t)fc_u8(fc, s, 2) + 4 * (size_t)(kLessons[i].first + n));
            lesson_id[taught] = where | n << 16;
            lessons[taught++] = lesson(fc, whole && n == 7, whole && !n, orders(fc, d, fc_u16(fc, d, 2 * (size_t)n)), orders(fc, s, at));
        }
    }

    pool = fc_pool(fc, (uint32_t)(20 + 4 * (count + 1) + 12 * all.rows + 8 * named + 4 * NAMES + 12 * taught));
    put(&g, "JAF1", 4);
    put32(&g, (uint32_t)count);
    put32(&g, (uint32_t)all.rows);
    put32(&g, (uint32_t)named);
    put32(&g, (uint32_t)taught);
    for (int i = 0, n = 0; i <= count; i++) {
        put32(&g, (uint32_t)n);
        n += i < count ? field[i].rows : 0;
    }
    for (int i = 0; i < count; i++)
        for (int k = 0; k < field[i].rows; k++) {
            const Kept *r = &all.row[field[i].first + k];
            put16(&g, (unsigned)r->at);
            put8(&g, (unsigned)r->op);
            put8(&g, (unsigned)r->window);
            if (r->op == WINDOW) {
                for (int m = 0; m < 4; m++)
                    put16(&g, (unsigned)r->place[m]);
            } else if (r->op == EXTRA) {
                put16(&g, (unsigned)r->place[0]);
                put16(&g, (unsigned)r->place[1]);
                put32(&g, 0);
            } else {
                put32(&g, fc_pooled(pool, kept(&all, r->text)));
                put32(&g, r->op == MAP_NAME ? fc_pooled(pool, kept(&all, r->english)) : r->op == CHOICE ? (uint32_t)(r->lines[0] | r->lines[1] << 8) : 0);
            }
        }
    for (int i = 0; i < named; i++) {
        put32(&g, fc_pooled(pool, kept(&all, all.name[i].english)));
        put32(&g, fc_pooled(pool, kept(&all, all.name[i].text)));
    }
    b = fc_part(fc, fc_disc_read(japan, "MENU/NAMEMENU.MNU"), NAME_AT, NAMES * NAME_ROOM);
    for (size_t i = 0; i < NAMES; i++) {
        long e = end_of(bytes(b.p + i * NAME_ROOM, NAME_ROOM));
        if (e <= 0 || e >= 10)
            fc_die(fc, "the names of the characters are not where they are expected");
        put32(&g, fc_pooled(pool, bytes(b.p + i * NAME_ROOM, (size_t)e + 1)));
    }
    for (int i = 0; i < taught; i++) {
        put16(&g, (unsigned)lesson_id[i] & 0xFFFF);
        put16(&g, (unsigned)lesson_id[i] >> 16);
        put32(&g, fc_pooled(pool, lessons[i]));
        put32(&g, (uint32_t)lessons[i].n);
    }
    put_bytes(&g, grown(&pool->body));
    fc_put_file(fc, "ja/field.bin", grown(&g));
    world_file(fc, japan, world);
}
