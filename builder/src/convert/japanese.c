/* japanese.c: the Japanese letters, words and names, from the disc of the International release:
 * native/tools/japanese.py. */
#include <stdlib.h>
#include "tables.h"

enum { LETTERS = 1302, CELL = 24, ACROSS = 42, SIDE = 1024, HALF = 12 };

/* ---- the programs of the disc, unpacked, by the addresses they run at ---- */

typedef struct Program { const char *name; Bytes data; } Program;
typedef struct Programs { Fc *fc; Disc *disc; Program p[24]; int n; } Programs;

static uint32_t base_of(const char *name)
{
    return !strncmp(name, "SLPS", 4) ? 0x80010000 - 2048 : !strncmp(name, "MENU/", 5) ? 0x801D0000 : 0x800A0000;
}

/* n bytes at an address, or (n 0) a text there with its end */
static Bytes program(Programs *all, const char *name, uint32_t at, size_t n)
{
    Fc *fc = all->fc;
    Bytes d;
    int i;
    long end;
    for (i = 0; i < all->n && strcmp(all->p[i].name, name); i++)
        ;
    if (i == all->n) {
        long gz;
        if (i == 24)
            fc_die(fc, "too many programs");
        d = fc_disc_read(all->disc, name);
        gz = fc_find(bytes(d.p, d.n < 16 ? d.n : 16), "\x1f\x8b\x08", 3, 0);
        all->p[all->n++] = (Program){ name, gz < 0 ? d : fc_gunzip(fc, fc_from(d, (size_t)gz)) };
    }
    d = all->p[i].data;
    at -= base_of(name);
    if (at >= d.n)
        fc_die(fc, "%s on the Japanese disc has nothing at %X", name, at);
    if (n)
        return fc_part(fc, d, at, n);
    if ((end = fc_find(d, "\xff", 1, at)) < 0)
        fc_die(fc, "a text in %s has no end", name);
    return bytes(d.p + at, (size_t)end + 1 - at);
}

/* the packed parts of WINDOW.BIN or KERNEL.BIN */
typedef struct Parts { int n; struct { unsigned kind; Bytes data; } part[64]; } Parts;

static Parts parts_of(Fc *fc, Bytes d)
{
    Parts p = { 0 };
    for (size_t at = 0; at + 6 <= d.n && p.n < 64;) {
        unsigned size = fc_u16(fc, d, at), kind = fc_u16(fc, d, at + 4);
        if (!size || kind == 0xFFFF)
            break;
        p.part[p.n].kind = kind;
        p.part[p.n++].data = fc_gunzip(fc, fc_part(fc, d, at + 6, size));
        at += 6 + size;
    }
    return p;
}

typedef struct Scenes { int n; Bytes scene[512]; } Scenes;

static Scenes *scenes_of(Fc *fc, Bytes d)
{
    Scenes *s = fc_new(fc, sizeof *s);
    for (size_t block = 0; block + 0x2000 <= d.n; block += 0x2000)
        for (size_t i = 0; i < 16; i++) {
            uint32_t x = fc_u32(fc, d, block + 4 * i);
            if (x == 0xFFFFFFFF)
                continue;
            if (x >= 0x800 || s->n == 512)
                fc_die(fc, "the file of the battles is not as expected");
            s->scene[s->n++] = fc_gunzip(fc, bytes(d.p + block + x * 4, 0x2000 - x * 4));
        }
    return s;
}

/* ---- the font ---- */

typedef struct Sheet { size_t width; Bytes dots; } Sheet;

static Sheet sheet(Fc *fc, Bytes d)
{
    size_t p = 8 + (size_t)fc_u32(fc, d, 8), w = fc_u16(fc, d, p + 8), h = fc_u16(fc, d, p + 10);
    return (Sheet){ w * 4, fc_four_bits(fc, fc_part(fc, d, p + 12, w * 2 * h)) };
}

/* a letter twice as large: a corner between two dots that are alike is filled in with them */
static void twice(uint8_t c[HALF + 2][HALF + 2], uint8_t *out)
{
    for (int y = 1; y <= HALF; y++)
        for (int x = 1; x <= HALF; x++) {
            uint8_t e = c[y][x], up = c[y - 1][x], down = c[y + 1][x], left = c[y][x - 1], right = c[y][x + 1];
            uint8_t *q = out + (2 * y - 2) * SIDE + 2 * x - 2;
            q[0] = q[1] = q[SIDE] = q[SIDE + 1] = e;
            if (up == down || left == right)
                continue;
            q[0] = left == up ? left : e;
            q[1] = right == up ? right : e;
            q[SIDE] = left == down ? left : e;
            q[SIDE + 1] = right == down ? right : e;
        }
}

/* the letters in the order of the width table. Two lie on each sheet at one place, in the lower and the upper two bits */
static uint8_t *font(Fc *fc, Sheet one, Sheet two)
{
    const struct { const Sheet *s; int shift, row, n; } part[] = {
        { &one, 0, 0, 231 }, { &one, 0, 11, 210 }, { &one, 2, 0, 231 }, { &one, 2, 11, 210 }, { &two, 0, 0, 210 }, { &two, 2, 0, 210 } };
    uint8_t *dots = fc_new(fc, SIDE * SIDE);
    int n = 0;
    for (int k = 0; k < 6; k++)
        for (int i = 0; i < part[k].n; i++, n++) {
            size_t x = (size_t)(i % 21) * HALF, y = (size_t)(part[k].row + i / 21) * HALF;
            uint8_t c[HALF + 2][HALF + 2] = { { 0 } };
            for (size_t j = 0; j < HALF; j++)
                for (size_t m = 0; m < HALF; m++) {
                    size_t at = (y + j) * part[k].s->width + x + m;
                    c[j + 1][m + 1] = at < part[k].s->dots.n ? part[k].s->dots.p[at] >> part[k].shift & 3 : 0;
                }
            twice(c, dots + n / ACROSS * CELL * SIDE + n % ACROSS * CELL);
        }
    return dots;
}

/* ---- tables of texts: how many; for each its head and the place of its text; the texts ---- */

typedef struct Line { uint32_t head; int order; Bytes text; } Line;
typedef struct Lines { Fc *fc; Line *line; int n, cap; } Lines;

static void add(Lines *l, uint32_t head, Bytes text)
{
    if (l->n == l->cap) {
        l->cap = l->cap * 2 + 256;
        l->line = fc_more(l->fc, l->line, (size_t)l->cap * sizeof *l->line);
    }
    l->line[l->n] = (Line){ head, l->n, text };
    l->n++;
}

static Bytes pack(const Lines *l)
{
    Pool *pool = fc_pool(l->fc, 4 + (uint32_t)l->n * 8);
    Grow g = { l->fc };
    put32(&g, (uint32_t)l->n);
    for (int i = 0; i < l->n; i++) {
        put32(&g, l->line[i].head);
        put32(&g, fc_pooled(pool, l->line[i].text));
    }
    put_bytes(&g, grown(&pool->body));
    return grown(&g);
}

/* ---- what is said in battles ---- */

enum { SCRIPTS = 0xE80, NAMES = 0x298, ATTACKS = 0x880, SAID = 64 };

typedef struct Said { int n; struct { unsigned at; Bytes text; } said[SAID]; } Said;

/* the texts in one script of an enemy: each one's place in the scripts, and the text. 0: there is no such script */
static int said(Fc *fc, Bytes s, int enemy, int number, Said *out)
{
    size_t p;
    unsigned own = fc_u16(fc, s, SCRIPTS + 2 * (size_t)enemy), first;
    out->n = 0;
    if (own == 0xFFFF || (first = fc_u16(fc, s, SCRIPTS + own + 2 * (size_t)number)) == 0xFFFF)
        return 0;
    for (p = SCRIPTS + (size_t)own + first; p < s.n && s.p[p] != 0x73;) {
        unsigned c = s.p[p++];
        if (c == 0x93) {
            long e = fc_find(s, "\xff", 1, p);
            if (e < 0 || out->n == SAID)
                fc_die(fc, "a script of an enemy is not as expected");
            out->said[out->n].at = (unsigned)(p - SCRIPTS);
            out->said[out->n++].text = bytes(s.p + p, (size_t)e + 1 - p);
            p = (size_t)e + 1;
        } else if (c == 0xA0) {
            long e = fc_find(s, "\0", 1, p + 1);
            if (e < 0)
                fc_die(fc, "a script of an enemy is not as expected");
            p = (size_t)e + 1;
        } else {
            p += c == 0x60 ? 1 : c == 0x61 || (c >= 0x70 && c <= 0x72) ? 2 : c == 0x62 ? 3 : c < 4 || (c >= 0x10 && c < 0x14) ? 2 : 0;
        }
    }
    return 1;
}

static int by_head(const void *a, const void *b)
{
    const Line *x = a, *y = b;
    uint32_t p = x->head << 16 | x->head >> 16, q = y->head << 16 | y->head >> 16;      /* the scene, then the place */
    return p != q ? (p > q) - (p < q) : x->order - y->order;
}

static void battles(Fc *fc, const Scenes *pc, const Scenes *ja)
{
    Grow names = { fc };
    Lines l = { fc };
    for (int i = 0; i < pc->n && i < ja->n; i++) {
        for (size_t k = 0; k < 3; k++)
            put_bytes(&names, fc_part(fc, ja->scene[i], NAMES + 184 * k, 32));
        put_bytes(&names, fc_part(fc, ja->scene[i], ATTACKS, 1024));
        for (int k = 0; k < 48; k++) {
            static Said own, other;
            const int *which = NULL;
            if (!said(fc, pc->scene[i], k / 16, k % 16, &own))
                continue;
            said(fc, ja->scene[i], k / 16, k % 16, &other);
            for (int s = 0; s < kSplitsCount; s++)      /* where the English needs two messages for one of the Japanese */
                if (kSplits[s].scene == i && kSplits[s].own == own.n && kSplits[s].other == other.n)
                    which = kSplits[s].which;
            if (!which && own.n != other.n)
                fc_die(fc, "battle %d: the enemies say %d things on the PC and %d in Japanese", i, own.n, other.n);
            for (int m = 0; m < own.n; m++)
                add(&l, (uint32_t)i | own.said[m].at << 16, other.said[own.n == other.n ? m : which[m]].text);
        }
    }
    qsort(l.line, (size_t)l.n, sizeof *l.line, by_head);
    fc_put_file(fc, "ja/scenes.bin", grown(&names));
    fc_put_file(fc, "ja/lines.bin", pack(&l));
}

/* ---- the program's own words ---- */

static void words(Fc *fc, Programs *all)
{
    /* The names of the racers. The PC has 45; the Japanese release puts them together from halves, which are in three
     * lists of eleven: of three and three letters, of two and four, of four and two. 45 of those, each half in turn */
    static const size_t kCut[] = { 3, 2, 4 };
    Bytes d = program(all, "MINI/CHOCOBO.BIN", 0x800B2F20, 264);
    Lines l = { fc };
    for (size_t n = 0; n < 45; n++) {
        size_t kind = n % 3, i = n / 3, cut = kCut[kind];
        uint8_t *name = fc_new(fc, 7);
        memcpy(name, d.p + 88 * kind + 8 * (i % 11), 6);
        memcpy(name + cut, d.p + 88 * kind + 8 * ((i * 4 + 5 + i / 11) % 11) + cut, 6 - cut);
        name[6] = 0xFF;
        add(&l, 0x96E318 + 7 * (uint32_t)n, bytes(name, 7));
    }
    for (int i = 0; i < kWordsCount; i++) {
        const Word *w = &kWords[i];
        Grow g = { fc };
        Bytes t;
        if (!w->file) {
            add(&l, w->pc, w->own);
            continue;
        }
        t = program(all, w->file, w->at, 0);
        for (t.n--; t.n && t.p[t.n - 1] == 0x3F;)       /* without the spaces behind it */
            t.n--;
        put_bytes(&g, t);
        put8(&g, 0xFF);
        add(&l, w->pc, grown(&g));
    }
    fc_put_file(fc, "ja/words.bin", pack(&l));
}

void fc_japanese(Fc *fc, Disc *japan, Bytes scene, Bytes kernel, const Lgp *menu, const Lgp *condor)
{
    Programs all = { fc, japan };
    Parts window = parts_of(fc, fc_disc_read(japan, "INIT/WINDOW.BIN")), texts = parts_of(fc, fc_disc_read(japan, "INIT/KERNEL.BIN")),
          own = parts_of(fc, kernel);
    Bytes like = fc_lgp_find(menu, "usfont_a_h.tex");
    uint8_t *dots, *widths;
    Grow g = { fc };
    int n = 0;

    /* the letters, with the colours of the PC's font */
    if (window.n != 4 || window.part[3].data.n < LETTERS)
        fc_die(fc, "WINDOW.BIN is not the one of the Japanese release");
    if (!like.p)
        fc_die(fc, "the PC game has no font");
    dots = font(fc, sheet(fc, window.part[1].data), sheet(fc, window.part[2].data));
    widths = fc_new(fc, LETTERS);
    memcpy(widths, window.part[3].data.p, LETTERS);
    put_bytes(&g, fc_part(fc, like, 0, 236 + 4 * (size_t)fc_u32(fc, like, 88)));
    fc_set32(g.p + 60, SIDE);
    fc_set32(g.p + 64, SIDE);
    put(&g, dots, SIDE * SIDE);
    fc_put_file(fc, "ja/font.tex", grown(&g));
    fc_put_file(fc, "ja/widths.bin", bytes(widths, LETTERS));

    g = (Grow){ fc };
    for (int i = 0; i < texts.n; i++)
        if (texts.part[i].kind == 9) {
            put32(&g, (uint32_t)texts.part[i].data.n);
            put_bytes(&g, texts.part[i].data);
            n++;
        }
    if (n != 18)
        fc_die(fc, "KERNEL.BIN on the Japanese disc has %d sections of texts", n);
    fc_put_file(fc, "ja/kernel.bin", grown(&g));

    battles(fc, scenes_of(fc, scene), scenes_of(fc, fc_disc_read(japan, "BATTLE/SCENE.BIN")));
    words(fc, &all);

    g = (Grow){ fc };
    put_bytes(&g, program(&all, "MENU/ITEMMENU.MNU", 0x801D37B8, 640));
    for (uint32_t i = 0; i < 3; i++)
        put_bytes(&g, program(&all, "MENU/NAMEMENU.MNU", 0x801D8EEC + 92 * i, 90));
    put_bytes(&g, program(&all, "MENU/NAMEMENU.MNU", 0x801D8EAC, 24));
    fc_put_file(fc, "ja/tables.bin", grown(&g));

    /* the names in the records a new game begins with */
    g = (Grow){ fc };
    put32(&g, 0);
    n = 0;
    if (own.n < 4 || texts.n < 4)
        fc_die(fc, "the kernel files are not as expected");
    for (size_t i = 0; i < 9; i++) {
        Bytes a = fc_part(fc, own.part[3].data, 132 * i + 16, 12), b = fc_part(fc, texts.part[3].data, 132 * i + 16, 12);
        if (a.p[0] == 0xFF || b.p[0] == 0xFF)
            continue;
        put_bytes(&g, a);
        put_bytes(&g, b);
        n++;
    }
    fc_set32(g.p, (uint32_t)n);
    fc_put_file(fc, "ja/names.bin", grown(&g));

    g = (Grow){ fc };
    put32(&g, (uint32_t)kLettersCount);
    for (int i = 0; i < kLettersCount; i++) {
        put16(&g, kLetters[i].unicode);
        put16(&g, kLetters[i].code);
    }
    fc_put_file(fc, "ja/letters.bin", grown(&g));
    fc_japanese_pictures(fc, japan, condor, dots, widths);
}
