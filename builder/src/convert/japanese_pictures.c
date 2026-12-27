/* japanese_pictures.c: the pictures with words in them, laid out like the PC's: native/tools/japanese_pictures.py. */
#include "tables.h"

enum { SIDE = 256, WHITE = 1, YELLOW = 2, FONT = 1024, CELL = 24, ACROSS = 42 };

typedef struct Tim { uint8_t *dots; size_t w, h; uint16_t colours[256]; } Tim;

static Tim tim(Fc *fc, Bytes d, size_t at)
{
    uint32_t kind = fc_u32(fc, d, at + 4) & 7;
    size_t n = (size_t)fc_u16(fc, d, at + 16) * fc_u16(fc, d, at + 18), w, h;
    Tim t = { 0 };
    Bytes b;
    for (size_t i = 0; i < n && i < 256; i++)
        t.colours[i] = (uint16_t)fc_u16(fc, d, at + 20 + 2 * i);
    at += 8 + (size_t)fc_u32(fc, d, at + 8);
    w = fc_u16(fc, d, at + 8);
    h = fc_u16(fc, d, at + 10);
    b = fc_part(fc, d, at + 12, w * 2 * h);
    if (!kind)
        b = fc_four_bits(fc, b);
    t.dots = fc_new(fc, b.n);
    memcpy(t.dots, b.p, b.n);
    t.w = w * (kind ? 2 : 4);
    t.h = h;
    return t;
}

/* twice as large, with the steps of slanting lines filled in */
static uint8_t *larger(Fc *fc, const uint8_t *dots, size_t w, size_t h)
{
    uint8_t *out = fc_new(fc, 4 * w * h);
    for (size_t y = 0; y < h; y++)
        for (size_t x = 0; x < w; x++) {
            const uint8_t *d = dots + y * w + x;
            uint8_t e = *d, b = y ? d[-(ptrdiff_t)w] : e, g = y < h - 1 ? d[w] : e, l = x ? d[-1] : e, r = x < w - 1 ? d[1] : e;
            uint8_t *q = out + 4 * w * y + 2 * x, *p = q + 2 * w;
            q[0] = q[1] = p[0] = p[1] = e;
            if (b == g || l == r)
                continue;
            q[0] = l == b ? l : e;
            q[1] = b == r ? r : e;
            p[0] = l == g ? l : e;
            p[1] = r == g ? r : e;
        }
    return out;
}

static void paste(uint8_t *to, size_t tw, size_t tx, size_t ty, const uint8_t *from, size_t fw, size_t x, size_t y, size_t w, size_t h)
{
    for (size_t i = 0; i < h; i++)
        memmove(to + (ty + i) * tw + tx, from + (y + i) * fw + x, w);
}

static void put_picture(Fc *fc, const char *name, const char *letter, Bytes b)
{
    char path[64];
    snprintf(path, sizeof path, "ja/pic/%s%s.tex", name, letter);
    fc_put_file(fc, path, b);
}

static const char *const kQuarter[] = { "a", "b", "c", "d" };

static void quarter(uint8_t *to, const uint8_t *sheet, size_t i)
{
    paste(to, SIDE, 0, 0, sheet, 2 * SIDE, i % 2 * SIDE, i / 2 * SIDE, SIDE, SIDE);
}

/* ---- Fort Condor: the PC has its sheets twice as large, too, in quarters ---- */

static void fort(Fc *fc, Bytes d, const Lgp *pc)
{
    static const struct { const char *name; size_t at; int parts; } kSheets[] = {
        { "emes00", 118948, 4 }, { "emes01", 151780, 2 }, { "emes08", 217444, 0 } };
    /* from the disc's sheet of cursors into the PC's. The PC has the orders of the units twice, the second time in small
     * letters, which the disc does not have */
    static const struct { size_t x, y, w, h, left, top; } kOrders[] = {
        { 144, 0, 40, 84, 144, 0 }, { 192, 0, 64, 96, 192, 0 }, { 144, 4, 32, 12, 0, 196 }, { 144, 20, 32, 12, 32, 196 },
        { 144, 52, 32, 12, 64, 196 }, { 144, 36, 32, 12, 32, 212 }, { 144, 68, 32, 12, 64, 212 } };
    uint8_t *q = fc_new(fc, SIDE * SIDE), *sheet = fc_new(fc, 4 * SIDE * SIDE), *big;
    Bytes file[5];
    size_t dots_at[5];
    Tim t;

    for (int k = 0; k < 3; k++) {
        t = tim(fc, d, kSheets[k].at);
        if (t.w != SIDE || t.h != SIDE)
            fc_die(fc, "the pictures of Fort Condor are not as expected");
        put_picture(fc, kSheets[k].name, "", fc_tex(fc, SIDE, SIDE, t.dots, t.colours));
        big = larger(fc, t.dots, SIDE, SIDE);
        for (int i = 0; i < kSheets[k].parts; i++) {
            quarter(q, big, (size_t)i);
            put_picture(fc, kSheets[k].name, kQuarter[i], fc_tex(fc, SIDE, SIDE, q, t.colours));
        }
    }
    t = tim(fc, d, 52708);
    if (t.w != SIDE || t.h != SIDE)
        fc_die(fc, "the pictures of Fort Condor are not as expected");
    big = larger(fc, t.dots, SIDE, SIDE);
    for (int i = 0; i < 5; i++) {                           /* the PC's: the small one, and the quarters of the large */
        char name[32];
        uint8_t *own;
        Bytes was;
        snprintf(name, sizeof name, "eunit01%s.tex", i ? kQuarter[i - 1] : "");
        was = fc_lgp_find(pc, name);
        if (!was.p)
            fc_die(fc, "the PC game has no picture %s", name);
        dots_at[i] = 236 + 4 * (size_t)fc_u32(fc, was, 88);
        fc_part(fc, was, dots_at[i], SIDE * SIDE);
        own = fc_new(fc, was.n);
        memcpy(own, was.p, was.n);
        file[i] = bytes(own, was.n);
        if (i)
            paste(sheet, 2 * SIDE, (size_t)(i - 1) % 2 * SIDE, (size_t)(i - 1) / 2 * SIDE, own + dots_at[i], SIDE, 0, 0, SIDE, SIDE);
    }
    for (int k = 0; k < 2; k++)
        for (size_t i = 0; i < sizeof kOrders / sizeof *kOrders; i++) {
            size_t s = k ? 2 : 1, w = kOrders[i].w * s, h = kOrders[i].h * s;
            uint8_t *piece = fc_new(fc, w * h), *to = k ? sheet : (uint8_t *)(uintptr_t)file[0].p + dots_at[0];
            paste(piece, w, 0, 0, k ? big : t.dots, SIDE * s, kOrders[i].x * s, kOrders[i].y * s, w, h);
            for (size_t n = 0; kOrders[i].x == 144 && n < w * h; n++)
                if (piece[n] == WHITE)                      /* (the orders are white on the disc) */
                    piece[n] = YELLOW;
            paste(to, SIDE * s, kOrders[i].left * s, kOrders[i].top * s, piece, w, 0, 0, w, h);
        }
    put_picture(fc, "eunit01", "", file[0]);
    for (size_t i = 0; i < 4; i++) {
        quarter((uint8_t *)(uintptr_t)file[i + 1].p + dots_at[i + 1], sheet, i);
        put_picture(fc, "eunit01", kQuarter[i], file[i + 1]);
    }
}

/* ---- the snowboard game: its signs, and the sheet of the results ---- */

static void snow(Fc *fc, Bytes d)
{
    static const struct { size_t at; const char *name; } kSigns_[] = {
        { 10112, "ea_k" }, { 14272, "eb_k" }, { 18432, "ec_k" }, { 22592, "eg_k" }, { 26752, "eita_k" } };
    uint8_t *sheet = fc_new(fc, 2 * SIDE * SIDE);
    Tim t;
    for (size_t i = 0; i < 5; i++) {
        t = tim(fc, d, kSigns_[i].at);
        put_picture(fc, kSigns_[i].name, "", fc_tex(fc, (int)t.w, (int)t.h, t.dots, t.colours));
    }
    t = tim(fc, d, 81584);
    if (t.w > 2 * SIDE || t.h > SIDE)
        fc_die(fc, "the pictures of the snowboard game are not as expected");
    paste(sheet, 2 * SIDE, 0, 0, t.dots, t.w, 0, 0, t.w, t.h);
    put_picture(fc, "estamp0", "", fc_tex(fc, 2 * SIDE, SIDE, sheet, t.colours));
    put_picture(fc, "estamp1", "", fc_tex(fc, 2 * SIDE, SIDE, sheet, t.colours));
}

/* ---- the help page of Fort Condor, twice as large, with the names that the buttons have in the port ---- */

static void help_page(Fc *fc, Bytes d, const uint8_t *font, const uint8_t *widths)
{
    enum { BARE_X = 20, BARE_Y = 0, BARE_H = 15 };          /* stone with nothing on it */
    static const uint16_t kInk[] = { 31 | 9 << 5 | 31 << 10, 19 | 5 << 5 | 19 << 10, 1 };  /* light, middle, dark */
    Tim t = tim(fc, d, 0);
    size_t used[256] = { 0 }, w = t.w, h = t.h;
    uint8_t ink[4] = { 0 }, *out;
    Grow g = { fc };

    for (int i = 0; i < kButtonsCount; i++) {
        const Button *b = &kButtons[i];
        if ((size_t)(b->x + b->w) > w || (size_t)(b->y + b->h) > h)
            fc_die(fc, "the help page of Fort Condor is not as expected");
        for (int down = 0; down < b->h; down += BARE_H)
            paste(t.dots, w, (size_t)b->x, (size_t)(b->y + down), t.dots, w, BARE_X, BARE_Y, (size_t)b->w,
                  (size_t)(b->h - down < BARE_H ? b->h - down : BARE_H));
    }
    for (size_t i = 0; i < w * h; i++)
        used[t.dots[i]]++;
    for (int k = 0; k < 3; k++) {                           /* three colours that hardly anything has */
        int best = 0;
        for (int i = 1; i < 256; i++)
            if (i != ink[3] && i != ink[2] && (!best || used[i] < used[best]))
                best = i;
        ink[3 - k] = (uint8_t)best;
        t.colours[best] = kInk[k];
    }
    out = larger(fc, t.dots, w, h);
    for (int n = 0; n < kButtonsCount; n++) {
        const Button *b = &kButtons[n];
        size_t at = 2 * (size_t)b->x, top = (size_t)(2 * b->y + b->h - CELL / 2);
        for (const int *c = b->cell; *c >= 0; c++) {
            size_t before = 2 * (size_t)(widths[*c] >> 5), left = (size_t)(*c % ACROSS) * CELL, line = (size_t)(*c / ACROSS) * CELL;
            for (size_t j = 0; j < CELL; j++)
                for (size_t i = 0; i < CELL; i++) {
                    uint8_t v = font[(line + j) * FONT + left + i];
                    size_t to = (top + j) * 2 * w + at + before + i;
                    if (v && to < 4 * w * h)
                        out[to] = ink[v & 3];
                }
            at += 2 * (size_t)(widths[*c] & 31);
        }
    }
    put32(&g, 16);
    put32(&g, 9);
    put32(&g, 12 + 512);
    put16(&g, 0);
    put16(&g, 480);
    put16(&g, 256);
    put16(&g, 1);
    for (int i = 0; i < 256; i++)
        put16(&g, t.colours[i]);
    put32(&g, (uint32_t)(12 + 4 * w * h));
    put16(&g, 0);
    put16(&g, 0);
    put16(&g, (unsigned)w);
    put16(&g, (unsigned)(2 * h));
    put(&g, out, 4 * w * h);
    fc_put_file(fc, "ja/pic/ehelp1.tim", grown(&g));
}

void fc_japanese_pictures(Fc *fc, Disc *japan, const Lgp *condor, const uint8_t *font, const uint8_t *widths)
{
    fort(fc, fc_lzs_file(fc, fc_disc_read(japan, "MINI/CONDOR3.LZS")), condor);
    snow(fc, fc_lzs_file(fc, fc_disc_read(japan, "MINI/TIM2.LZS")));
    help_page(fc, fc_lzs_file(fc, fc_disc_read(japan, "MINI/CONDOR4.LZS")), font, widths);
}
