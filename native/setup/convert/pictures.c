/* pictures.c: pictures that the PC release left out, dot for dot: native/tools/psxpictures.py. */
#include <ctype.h>
#include <stdlib.h>
#include "fc_int.h"

/* where the program of the fields has the pictures of each kind's eyes and mouths, from its start */
#define EYES (0x800DFCA4u - 0x800A0000u)
#define MOUTHS (0x800DFD94u - 0x800A0000u)
enum { KINDS = 33, EMPTY = 126, SIDE = 32, DOTS = SIDE * SIDE };
enum { RESULTS = 81584 };

Bytes fc_four_bits(Fc *fc, Bytes b)
{
    uint8_t *p = fc_new(fc, b.n * 2);
    for (size_t i = 0; i < b.n; i++) {
        p[2 * i] = b.p[i] & 15;
        p[2 * i + 1] = b.p[i] >> 4;
    }
    return bytes(p, b.n * 2);
}

/* the first colour is clear, and what is 0 on the disc becomes the first */
Bytes fc_tex(Fc *fc, int width, int height, const uint8_t *dots, const uint16_t c[16])
{
    static const uint32_t kFrom2[] = { 1, 1, 28, 4, 8, 4, 8, 8, 32, 0, 1, 16, 4 };
    size_t n = (size_t)width * (size_t)height;
    uint8_t *p = fc_new(fc, 300 + n), *q = p + 240;
    fc_set32(p, 1);
    for (int i = 0; i < 13; i++)
        fc_set32(p + 4 * (2 + i), kFrom2[i]);
    fc_set32(p + 4 * 15, (uint32_t)width);
    fc_set32(p + 4 * 16, (uint32_t)height);
    fc_set32(p + 4 * 19, 1);
    fc_set32(p + 4 * 20, 8);
    fc_set32(p + 4 * 22, 16);
    fc_set32(p + 4 * 23, 16);
    fc_set32(p + 4 * 25, 8);
    fc_set32(p + 4 * 26, 1);
    fc_set32(p + 4 * 49, 255);
    fc_set32(p + 4 * 50, 4);
    for (int i = 1; i < 16; i++, q += 4) {
        q[0] = q[1] = q[2] = 1;                     /* black that is not clear, as the PC has it */
        if (c[i] & 0x7FFF)
            for (int s = 0; s < 3; s++)
                q[2 - s] = (uint8_t)((c[i] >> 5 * s & 31) * 255 / 31);
        q[3] = 255;
    }
    for (size_t i = 0; i < n; i++)
        q[i] = dots[i] < 16 && !c[dots[i]] ? 0 : dots[i];
    return bytes(p, 300 + n);
}

/* ---- the faces of the fields' models ---- */

typedef struct Look { const uint8_t *dots; uint16_t colours[16]; } Look;

/* the next word of a text, in small letters; 0 at the line's end */
static int word(const char **s, char *out, size_t n)
{
    size_t k = 0;
    while (**s == ' ' || **s == '\t')
        ++*s;
    for (; **s && !isspace((unsigned char)**s); ++*s)
        if (k + 1 < n)
            out[k++] = (char)tolower((unsigned char)**s);
    out[k] = 0;
    return k != 0;
}

/* the texture file of the n-th "TEX[..]=name" of a shape; 0: there are no more */
static int next_texture(const char **s, char *out, size_t n)
{
    while ((*s = strstr(*s, "TEX[")) != NULL) {
        const char *q = *s + 4;
        size_t k = 0;
        *s = q;
        if (!isdigit((unsigned char)*q))
            continue;
        while (isdigit((unsigned char)*q))
            q++;
        if (q[0] != ']' || q[1] != '=' || !(isalnum((unsigned char)q[2]) || q[2] == '_'))
            continue;
        for (q += 2; isalnum((unsigned char)*q) || *q == '_'; q++)
            if (k + 5 < n)
                out[k++] = (char)tolower((unsigned char)*q);
        strcpy(out + k, ".tex");
        *s = q;
        return 1;
    }
    return 0;
}

static const char *text(Fc *fc, Bytes b)
{
    char *p = fc_new(fc, b.n + 1);
    if (b.n)
        memcpy(p, b.p, b.n);
    return p;
}

/* the head's first shape in a skeleton: the line three below the name "head", its second word */
static int head_shape(const char *s, char *out, size_t n)
{
    int left = -1;
    while (*s) {
        const char *line = s;
        char one[64], more[8];
        s += strcspn(s, "\r\n");
        while (*s == '\r' || *s == '\n')
            s++;
        if (!word(&line, one, sizeof one))
            continue;
        if (left > 0 && !--left)
            return word(&line, out, n);
        if (left < 0 && !strcmp(one, "head") && !word(&line, more, sizeof more))
            left = 3;
    }
    return 0;
}

static void face_line(Fc *fc, const Lgp *pc, const LgpFile *f, const Look open[KINDS], Grow *tab)
{
    enum { MOST = 16 };
    char name[64], line[96];
    const char *s;
    struct { const uint8_t *dots, *colours; } head[MOST];
    int n = 0, first = -1, second = -1, mouth = -1, kind = KINDS, k;
    long least = 0;
    size_t len = strlen(f->name);

    if (len < 4 || strcmp(f->name + len - 4, ".hrc") || !head_shape(text(fc, f->data), name, sizeof name - 4))
        return;
    strcat(name, ".rsd");
    s = text(fc, fc_lgp_find(pc, name));
    while (next_texture(&s, name, sizeof name)) {
        Bytes t = fc_lgp_find(pc, name);
        size_t at;
        if (t.n < 236 + 64 + DOTS || fc_u32(fc, t, 60) != SIDE || fc_u32(fc, t, 64) != SIDE || n == MOST)
            return;
        at = 236 + 4 * (size_t)fc_u32(fc, t, 88);
        head[n].dots = fc_part(fc, t, at, DOTS).p;
        head[n++].colours = t.p + 236;
    }
    if (!n)
        return;
    /* the two eyes have the same picture, the third is the mouth; one picture alone is an eye if the disc has it so */
    for (int i = 0; i < n && first < 0; i++)
        for (k = i + 1; k < n && first < 0; k++)
            if (!memcmp(head[i].dots, head[k].dots, DOTS) && !memcmp(head[i].colours, head[k].colours, 64))
                first = i, second = k;
    for (int i = 0; i < n && first < 0; i++)
        for (k = 0; k < KINDS; k++)
            if (!memcmp(head[i].dots, open[k].dots, DOTS))
                first = i;
    for (int i = n - 1; i >= 0; i--)
        if (i != first && i != second)
            mouth = i;
    for (k = 0; first >= 0 && k < KINDS; k++) {
        const uint8_t *c;
        long far = 0;
        if (memcmp(head[first].dots, open[k].dots, DOTS))
            continue;
        c = fc_tex(fc, 0, 0, NULL, open[k].colours).p + 236;
        for (int i = 0; i < 64; i++)
            far += abs(head[first].colours[i] - c[i]);
        if (kind == KINDS || far < least) {
            kind = k;
            least = far;
        }
    }
    snprintf(line, sizeof line, "%.*s %d %d %d %d\n", (int)len - 4, f->name, kind, first, second, mouth);
    put(tab, line, strlen(line));
}

void fc_faces(Fc *fc, Disc *disc, const Lgp *pc)
{
    static const uint16_t kNone[16];
    Bytes d = fc_disc_read(disc, "FIELD/FIELD.BIN"), code, dots;
    long gz = fc_find(d, "\x1f\x8b\x08", 3, 0);
    uint32_t pictures, palettes, dots_at, colours_at;
    Look open[KINDS];
    Grow tab = { fc };
    char name[64];

    if (gz < 0)
        fc_die(fc, "FIELD.BIN on the disc is not the one expected");
    code = fc_gunzip(fc, fc_from(d, (size_t)gz));
    d = fc_lzs_file(fc, fc_disc_read(disc, "FIELD/FIELD.TDB"));
    pictures = fc_u16(fc, d, 4);
    palettes = fc_u16(fc, d, 6);
    dots_at = fc_u32(fc, d, 8);
    colours_at = fc_u32(fc, d, 12);
    if (pictures <= EMPTY || palettes < KINDS || fc_u8(fc, code, EYES) != EMPTY)
        fc_die(fc, "the pictures of the faces are not where they are expected");
    dots = fc_four_bits(fc, fc_part(fc, d, dots_at, 512 * (size_t)pictures));
    for (int kind = 0; kind < KINDS; kind++) {
        uint16_t colours[16];
        for (size_t i = 0; i < 16; i++)
            colours[i] = (uint16_t)fc_u16(fc, d, colours_at + 32 * (size_t)kind + 2 * i);
        for (int part = 0; part < 2; part++)
            for (int look = 0; look < (part ? 3 : 6); look++) {
                unsigned picture = fc_u8(fc, code, part ? MOUTHS + (size_t)(3 * kind + look) : EYES + (size_t)(7 * kind + look));
                if (picture > EMPTY)
                    fc_die(fc, "the pictures of the faces are not where they are expected");
                if (!part && look == 1) {
                    open[kind].dots = dots.p + DOTS * (size_t)picture;
                    memcpy(open[kind].colours, colours, sizeof colours);
                }
                if (picture == EMPTY)
                    continue;
                snprintf(name, sizeof name, "psx/faces/%02d_%c%d.tex", kind, "em"[part], look);
                fc_put_file(fc, name, fc_tex(fc, SIDE, SIDE, dots.p + DOTS * (size_t)picture, colours));
            }
    }
    fc_put_file(fc, "psx/faces/none.tex", fc_tex(fc, SIDE, SIDE, dots.p + DOTS * EMPTY, kNone));
    for (int i = 0; i < pc->n; i++) {
        int mark = fc_mark(fc);
        char line[96];
        Grow one = { fc };
        size_t k;
        face_line(fc, pc, &pc->file[i], open, &one);
        k = one.n < sizeof line ? one.n : 0;
        if (k)
            memcpy(line, one.p, k);
        fc_release(fc, mark);
        put(&tab, line, k);
    }
    fc_put_file(fc, "psx/faces/faces.tab", grown(&tab));
}

/* ---- the stamp for all 100 points of the snowboard game ---- */

void fc_stamp(Fc *fc, Disc *japan)
{
    enum { X = 256, Y = 80, W = 80, H = 80, SHEET = 128 };
    Bytes d = fc_from(fc_lzs_file(fc, fc_disc_read(japan, "MINI/TIM2.LZS")), RESULTS), dots;
    uint16_t colours[16];
    uint8_t *out = fc_new(fc, SHEET * SHEET);
    size_t at, w, h;

    if (fc_u32(fc, d, 0) != 16 || fc_u32(fc, d, 4) != 8)
        fc_die(fc, "the pictures of the snowboard game are not where they are expected");
    for (size_t i = 0; i < 16; i++)
        colours[i] = (uint16_t)fc_u16(fc, d, 20 + 2 * i);
    at = 8 + (size_t)fc_u32(fc, d, 8);
    w = fc_u16(fc, d, at + 8);
    h = fc_u16(fc, d, at + 10);
    if (w != 109 || h != 192)
        fc_die(fc, "the pictures of the snowboard game are not the Japanese ones");
    dots = fc_four_bits(fc, fc_part(fc, d, at + 12, w * 2 * h));
    for (size_t i = 0; i < H; i++)
        memcpy(out + SHEET * i, dots.p + (Y + i) * w * 4 + X, W);
    fc_put_file(fc, "psx/snow/all.tex", fc_tex(fc, SHEET, SHEET, out, colours));
}
