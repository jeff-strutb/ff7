/* art.c: the pause menu's pictures (art.h). Sizes and places in the pictures are those of the game's own menu
 * (src/menu/font.cpp, src/menu/menu_draw.cpp), whose lists and state are left alone. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "check.h"
#include "host.h"
#include "language.h"
#include "menu.h"
#include "os.h"
#include "rdr.h"

float art_w = 640, art_h = 480, art_finger;

/* ---- the files -------------------------------------------------------------------------------------- */
enum { FONT_A, FONT_B, WIN_A, WIN_B, WIN_C, WIN_D, FACES, SLOTS = FACES + 11, CHOCOBO, RADAR, FILES, FONT_JA = FILES /* language.h's */, PALETTES = 16 };
static const char *const file_name[FILES] = {
    "usfont_a_h.tex", "usfont_b_h.tex", "btl_win_a_h.tex", "btl_win_b_h.tex", "btl_win_c_h.tex", "btl_win_d_h.tex",
    "cloud.tex", "barre.tex", "tifa.tex", "earith.tex", "red.tex", "yufi.tex", "ketc.tex", "bins.tex", "cido.tex",
    "pcloud.tex", "pcefi.tex", "coloa.tex", "choco.tex", "radar.tex"
};
static struct picture {
    uint8_t *data;                               /* the file: a head of 236 bytes, the palettes, the places */
    int w, h, colours, palettes;
    uint32_t made[PALETTES];                     /* the renderer's texture for each palette that was used */
} s_file[FILES + 1];

static uint32_t word(const uint8_t *p) { return p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }

static int same_name(const char *a, const char *b)
{
    int i;
    for (i = 0; i < 20 && a[i] && b[i]; i++)
        if ((a[i] | 32) != (b[i] | 32))
            return 0;
    return i == 20 || a[i] == b[i];
}

enum { HEAD = 236 };
static void check_picture(struct picture *p, uint32_t n);

static void take(FILE *f, uint32_t at, struct picture *p)
{
    uint8_t size[4];
    uint32_t n;
    if (fseek(f, (long)at + 20, SEEK_SET) || fread(size, 1, 4, f) != 4)
        return;
    n = word(size);
    if (n < HEAD || n > 1 << 24 || !(p->data = (uint8_t *)malloc(n)) || fread(p->data, 1, n, f) != n)
        return;
    check_picture(p, n);
}

static void check_picture(struct picture *p, uint32_t n)
{
    uint32_t colours;
    p->palettes = (int)word(p->data + 12 * 4);
    p->colours = (int)word(p->data + 13 * 4);
    p->w = (int)word(p->data + 15 * 4);
    p->h = (int)word(p->data + 16 * 4);
    colours = word(p->data + 22 * 4);
    if (word(p->data + 26 * 4) != 1 || p->w < 1 || p->w > 2048 || p->h < 1 || p->h > 2048 || p->colours < 1 || p->palettes < 1
        || colours > 65536 || (uint32_t)(p->colours * p->palettes) > colours || HEAD + colours * 4 + (uint32_t)(p->w * p->h) > n)
        p->w = 0;
}

/* the pictures from `first` on, up to `end`, out of one of the game's archives */
static int take_all(const char *archive, int first, int end)
{
    char path[2048], name[21];
    uint8_t head[16], entry[27];
    uint32_t i, n;
    int k;
    FILE *f;
    if (!ff7_path(archive, 0, path, sizeof path) || !(f = fopen(path, "rb"))) {
        ff7_log("pause: there is no %s", archive);
        return 0;
    }
    n = fread(head, 1, 16, f) == 16 ? word(head + 12) : 0;
    for (i = 0; i < n && i < 4096; i++) {
        if (fseek(f, 16 + (long)i * 27, SEEK_SET) || fread(entry, 1, 27, f) != 27)
            break;
        memcpy(name, entry, 20);
        name[20] = 0;
        for (k = first; k < end; k++)
            if (!s_file[k].data && same_name(name, file_name[k]))
                take(f, word(entry + 20), &s_file[k]);
    }
    fclose(f);
    return 1;
}

int art_open(void)
{
    static int s_state;                          /* 1 there, -1 not */
    int k;
    if (s_state)
        return s_state > 0;
    s_state = -1;
    if (!take_all("data\\menu\\menu_us.lgp", 0, RADAR))
        return 0;
    take_all("data\\wm\\world_us.lgp", RADAR, FILES);
    if (language_there()) {
        uint32_t n;
        s_file[FONT_JA].data = (uint8_t *)(uintptr_t)language_file("font.tex", &n);
        check_picture(&s_file[FONT_JA], n);
    }
    s_state = 1;
    for (k = 0; k < FILES; k++)
        if (!s_file[k].w) {
            ff7_log("pause: %s is not there or not as it should be", file_name[k]);
            if (k < FACES)
                s_state = -1;
        }
    return s_state > 0;
}

static uint32_t texture(int file, int palette)
{
    struct picture *p = &s_file[file];
    const uint8_t *colours, *at;
    uint8_t *rgba, *d;
    int i, key;
    if (!p->w)
        return 0;
    palette %= p->palettes;
    if (palette >= PALETTES)
        palette = 0;
    if (p->made[palette])
        return p->made[palette];
    key = (int)word(p->data + 2 * 4);
    colours = p->data + 236 + palette * p->colours * 4;
    at = p->data + 236 + word(p->data + 22 * 4) * 4;
    if (!(rgba = d = (uint8_t *)malloc((size_t)(p->w * p->h) * 4)))
        ff7_die("out of memory for the pause menu");
    for (i = 0; i < p->w * p->h; i++, d += 4) {
        int c = at[i] < p->colours ? at[i] : 0;
        d[0] = colours[c * 4 + 2];
        d[1] = colours[c * 4 + 1];
        d[2] = colours[c * 4];
        d[3] = key && !c ? 0 : 255;              /* the first colour is the one that is not drawn */
        if (!d[3])
            d[0] = d[1] = d[2] = 0;
    }
    p->made[palette] = rdr_texture(0, rgba, p->w, p->h);
    check_texture(p->made[palette], rgba, p->w, p->h);
    free(rgba);
    return p->made[palette];
}

/* ---- the space ----------------------------------------------------------------------------------------- */
static int   s_pw = 640, s_ph = 480;
static float s_k = 1, s_ox, s_oy;                /* pixels to one of the space; where 0, 0 is */

int art_glass(void)
{
    return host_touch(0, 0) || (check_on() && getenv("FF7_CHECK_TOUCH"));
}

void art_measure(int w, int h)
{
    float scale = 1, sw, sh;
    int inset[4] = { 0, 0, 0, 0 }, touch = host_touch(&scale, inset);
    const char *e = check_on() ? getenv("FF7_CHECK_TOUCH") : NULL;
    if (e)
        touch = sscanf(e, "%f %d %d %d %d", &scale, &inset[0], &inset[1], &inset[2], &inset[3]) >= 1;
    s_pw = w > 0 ? w : 1;
    s_ph = h > 0 ? h : 1;
    sw = (float)(s_pw - inset[0] - inset[2]);
    sh = (float)(s_ph - inset[1] - inset[3]);
    if (sw < 1 || sh < 1) {
        sw = (float)s_pw;
        sh = (float)s_ph;
        inset[0] = inset[1] = 0;
    }
    s_k = sw / 640 < sh / 480 ? sw / 640 : sh / 480;
    s_ox = (float)inset[0];
    s_oy = (float)inset[1];
    art_w = sw / s_k;
    art_h = sh / s_k;
    art_finger = touch ? 44 * scale / s_k : 0;
}

void art_place(float px, float py, float *x, float *y)
{
    *x = (px - s_ox) / s_k;
    *y = (py - s_oy) / s_k;
}

/* ---- drawing --------------------------------------------------------------------------------------------- */
enum { CORNERS = 4 * 512 };
static rdr_vertex s_v[CORNERS];
static uint32_t s_ix[CORNERS / 4 * 6];
static int s_nv;
static rdr_state s_st;
static uint32_t s_ground[4];

static void flush(void)
{
    if (s_nv)
        rdr_draw(&s_st, RDR_TRIANGLES, s_v, s_nv, s_ix, s_nv / 4 * 6);
    s_nv = 0;
}

static float s_seen = 1;
static uint8_t s_alpha = 255;

void art_opacity(float seen) { s_seen = seen < 0 ? 0 : seen > 1 ? 1 : seen; }

static void state(uint32_t tex, int blend)
{
    s_alpha = 255;
    if (s_seen < 1 && (blend == RDR_BLEND_NONE || blend == RDR_BLEND_AVERAGE)) {
        s_alpha = (uint8_t)(s_seen * (blend == RDR_BLEND_NONE ? 255 : 127));
        blend = RDR_BLEND_ALPHA;
    }
    if (s_nv && (s_st.texture != tex || s_st.blend != blend || s_nv == CORNERS))
        flush();
    memset(&s_st, 0, sizeof s_st);
    s_st.texture = tex;
    s_st.blend = (uint8_t)blend;
    s_st.clamp = 1;
    s_st.alpha_test = tex != 0;                  /* alpha 0 is what the picture leaves open */
    s_st.sx1 = s_pw;
    s_st.sy1 = s_ph;
}

/* a line between two pictures never lies on a pixel's middle (gfx/frame.c) */
static float off_centre(float p) { return (floorf(p * 32) + 0.5f) / 32; }

/* colours 0xAARRGGBB: upper left, lower left, upper right, lower right */
static void quad(float x, float y, float w, float h, float u0, float v0, float u1, float v1, const uint32_t c[4])
{
    static const uint8_t order[6] = { 0, 1, 2, 2, 1, 3 };
    rdr_vertex *d = &s_v[s_nv];
    int i;
    for (i = 0; i < 4; i++, d++) {
        float px = off_centre(s_ox + (x + (i & 2 ? w : 0)) * s_k), py = off_centre(s_oy + (y + (i & 1 ? h : 0)) * s_k);
        d->x = px * 2 / (float)s_pw - 1;
        d->y = 1 - py * 2 / (float)s_ph;
        d->z = 0;
        d->w = 1;
        d->u = i & 2 ? u1 : u0;
        d->v = i & 1 ? v1 : v0;
        d->rgba[0] = (uint8_t)(c[i] >> 16);
        d->rgba[1] = (uint8_t)(c[i] >> 8);
        d->rgba[2] = (uint8_t)c[i];
        d->rgba[3] = s_alpha;
        d->fog = 1;
    }
    for (i = 0; i < 6; i++)
        s_ix[s_nv / 4 * 6 + i] = (uint32_t)s_nv + order[i];
    s_nv += 4;
}

/* a part of a picture, in the pixels of one that is 256 across, drawn w x h large */
static void part(int file, int palette, float x, float y, float w, float h, float u, float v, float uw, float vh, int blend)
{
    static const uint32_t white[4] = { 0xffffff, 0xffffff, 0xffffff, 0xffffff };
    uint32_t t = texture(file, palette);
    if (!t)
        return;
    state(t, blend);
    quad(x, y, w, h, u / 256, v / 256, (u + uw) / 256, (v + vh) / 256, white);
}

static void plain(float x, float y, float w, float h, uint32_t colour, int blend)
{
    const uint32_t c[4] = { colour, colour, colour, colour };
    state(0, blend);
    quad(x, y, w, h, 0, 0, 0, 0, c);
}

void art_begin(const uint32_t window[4])
{
    memcpy(s_ground, window, sizeof s_ground);
    s_nv = 0;
}

void art_end(void) { flush(); }

/* The frame is eight pieces 8 thick; the ground begins 6 inside, with one of the player's colours at each corner. */
void art_window(box b)
{
    state(0, RDR_BLEND_NONE);
    quad(b.x + 6, b.y + 6, b.w - 12, b.h - 12, 0, 0, 0, 0, s_ground);
    part(WIN_C, 0, b.x + 8, b.y, b.w - 16, 8, 0, 192, 16, 8, RDR_BLEND_NONE);
    part(WIN_C, 0, b.x + 8, b.y + b.h - 8, b.w - 16, 8, 32, 216, 16, 8, RDR_BLEND_NONE);
    part(WIN_C, 0, b.x + b.w - 8, b.y + 8, 8, b.h - 16, 56, 224, 8, 16, RDR_BLEND_NONE);
    part(WIN_C, 0, b.x, b.y + 8, 8, b.h - 16, 0, 224, 8, 16, RDR_BLEND_NONE);
    part(WIN_C, 0, b.x, b.y, 8, 8, 0, 208, 8, 8, RDR_BLEND_NONE);
    part(WIN_C, 0, b.x + b.w - 8, b.y, 8, 8, 24, 208, 8, 8, RDR_BLEND_NONE);
    part(WIN_C, 0, b.x, b.y + b.h - 8, 8, 8, 32, 200, 8, 8, RDR_BLEND_NONE);
    part(WIN_C, 0, b.x + b.w - 8, b.y + b.h - 8, 8, 8, 56, 200, 8, 8, RDR_BLEND_NONE);
}

void art_window_held(box b, int held)
{
    uint32_t keep[4];
    int i, k;
    memcpy(keep, s_ground, sizeof keep);
    for (i = 0; held && i < 4; i++) {
        uint32_t c = 0;
        for (k = 16; k >= 0; k -= 8)
            c |= ((keep[i] >> k & 255) + 255 * 2) / 3 << k;
        s_ground[i] = c;
    }
    art_window(b);
    memcpy(s_ground, keep, sizeof keep);
}

/* ---- letters ------------------------------------------------------------------------------------------------ */
/* The letters lie 21 to a row in cells of 24; the picture is cut in two at 256. Bytes from 250 on say that the
 * next one is from another part of the letters. s: draws it when ink is not -1. */
static float letter(float x, float y, const uint8_t **s, int japanese, int ink)
{
    static const struct { short first, down; } parts[5] = { { 231, 132 }, { 441, 0 }, { 672, 132 }, { 882, 132 }, { 0x444, 132 } };
    int c = *(*s)++, first = 0, down = 0, width, cell, cx, cy;
    if (c >= 250 && c < 255) {
        first = parts[c - 250].first;
        down = parts[c - 250].down;
        c = *(*s)++;
    } else if (c == 248) {
        (*s)++;
        return x;
    }
    width = language_widths(japanese)[first + c];
    cell = c == 210 || c == 211 ? c - 78 : c;
    cx = cell % 21 * 24;
    cy = down + cell / 21 * 24;
    x += (float)(int)((float)(width >> 5) * 1.6666666f);
    if (ink >= 0 && japanese) {
        cell = first + c;                        /* 42 cells to a row of a picture that is 1024 across */
        part(FONT_JA, ink * 2, x, y, 24, 24, (float)(cell % 42 * 24) / 4, (float)(cell / 42 * 24) / 4, 6, 6, RDR_BLEND_NONE);
    } else if (ink >= 0) {
        int file = cx > 240 ? FONT_B : FONT_A, w = cx == 240 ? 16 : 24;
        part(file, ink * 2, x, y, (float)w, 24, (float)(cx > 240 ? cx - 256 : cx), (float)cy, (float)w, 24, RDR_BLEND_NONE);
    }
    return x + (float)(int)((float)(width & 31) * 1.6666666f);
}

float art_letters(float x, float y, const uint8_t *text, int most, int japanese, int ink)
{
    const uint8_t *end = text + most;
    while (text < end && *text != 255)
        x = letter(x, y, &text, japanese, ink);
    return x;
}

float art_text(float x, float y, const char *text, int ink)
{
    if (language_wanted()) {
        const char *said = language_say(text);
        uint8_t letters[256];
        language_letters(said ? said : text, letters, sizeof letters);
        return art_letters(x, y, letters, sizeof letters, 1, ink);
    }
    for (; *text; text++) {
        uint8_t code = (uint8_t)(*text - 32);
        const uint8_t *s = &code;
        x = letter(x, y, &s, 0, ink);
    }
    return x;
}

float art_width(const char *text) { return art_text(0, 0, text, -1); }

void art_number(float x, float y, unsigned n, int places, int zeros, int ink)
{
    char digits[16];
    int i;
    snprintf(digits, sizeof digits, zeros ? "%0*u" : "%*u", places, n);
    for (i = 0; digits[i]; i++)
        if (digits[i] != ' ')
            part(WIN_B, ink, x + (float)i * 12, y, 14, 16, (float)(digits[i] - '0' + 1) * 16, 0, 14, 16, RDR_BLEND_NONE);
}

/* the signs of 16 x 16 that the game has for LV, HP and MP, in its light blue */
static void sign(float x, float y, int n, int ink)
{
    part(WIN_D, ink, x, y, 16, 16, (float)(n % 16) * 16, (float)(n / 16) * 16, 16, 16, RDR_BLEND_NONE);
}

void art_sign(float x, float y, int which)
{
    static const uint8_t two[3][2] = { { 0xbf, 0xc9 }, { 0xbb, 0xc3 }, { 0xc0, 0xc3 } };
    sign(x, y, two[which][0], INK_CYAN);
    sign(x + 13, y, two[which][1], INK_CYAN);
}

void art_colon(float x, float y) { sign(x, y, 213, INK_WHITE); }

void art_slash(float x, float y) { part(WIN_B, 1, x, y, 8, 16, 176, 0, 8, 16, RDR_BLEND_NONE); }

/* ---- the rest -------------------------------------------------------------------------------------------------- */
void art_hand(float x, float y)
{
    part(WIN_A, 1, x, y + 24, 48, 8, 48, 152, 48, 8, RDR_BLEND_AVERAGE);
    part(WIN_B, 1, x, y, 48, 26, 192, 16, 48, 26, RDR_BLEND_NONE);
}

void art_portrait(float x, float y, int who)
{
    if (who >= 0 && FACES + who < SLOTS)
        part(FACES + who, 0, x, y, 80, 96, 0, 0, 0.65625f * 256, 0.75f * 256, RDR_BLEND_NONE);
}

/* 84 x 96 of its 128 x 128 are the portrait */
void art_face(float x, float y, float w, float h, int who)
{
    float high = h / w * 84;
    if (who >= 0 && FACES + who < SLOTS)
        part(FACES + who, 0, x, y, w, h, 0, (high < 72 ? 20 : 92 - high > 0 ? 92 - high : 0) * 2, 84 * 2, (high < 92 ? high : 92) * 2, RDR_BLEND_NONE);
}

int art_pixels(int file, int palette, int x, int y, int w, int h, uint8_t *rgba, int stride)
{
    const struct picture *p = &s_file[file];
    const uint8_t *colours, *at;
    int i, k;
    if (file < 0 || file >= FILES || !p->w || x < 0 || y < 0 || x + w > p->w || y + h > p->h)
        return 0;
    colours = p->data + 236 + palette % p->palettes * p->colours * 4;
    at = p->data + 236 + word(p->data + 22 * 4) * 4;
    for (i = 0; i < h; i++)
        for (k = 0; k < w; k++) {
            int c = at[(y + i) * p->w + x + k];
            uint8_t *d = rgba + (i * stride + k) * 4;
            c = c < p->colours ? c : 0;
            d[0] = colours[c * 4 + 2];
            d[1] = colours[c * 4 + 1];
            d[2] = colours[c * 4];
            d[3] = word(p->data + 2 * 4) && !c ? 0 : 255;
        }
    return 1;
}

void art_image(uint32_t t, float x, float y, float w, float h, float u, float v, int faint)
{
    static const uint32_t white[4] = { 0xffffff, 0xffffff, 0xffffff, 0xffffff };
    state(t, faint ? RDR_BLEND_AVERAGE : RDR_BLEND_NONE);
    quad(x, y, w, h, 0, 0, u, v, white);
}

void art_shade(float x, float y, float w, float h) { plain(x, y, w, h, 0, RDR_BLEND_AVERAGE); }

/* the game's sliders, as on its page of settings */
void art_slider(box b, float at)
{
    float x = floorf(b.x + (b.w - 13) * at + 0.5f);
    plain(b.x, b.y, b.w, b.h, 0x505050, RDR_BLEND_AVERAGE);
    plain(b.x, b.y, b.w - 1, 1, 0x101010, RDR_BLEND_AVERAGE);
    plain(b.x, b.y + b.h - 1, b.w - 1, 1, 0x707070, RDR_BLEND_AVERAGE);
    plain(b.x, b.y, 1, b.h - 1, 0x202020, RDR_BLEND_AVERAGE);
    plain(b.x + b.w - 1, b.y, 1, b.h, 0x707070, RDR_BLEND_AVERAGE);
    plain(x, b.y, 13, b.h, 0xa0a0a0, RDR_BLEND_NONE);
    plain(x, b.y, 12, 1, 0xf0f0f0, RDR_BLEND_NONE);
    plain(x, b.y + b.h - 1, 12, 1, 0x404040, RDR_BLEND_NONE);
    plain(x, b.y, 1, b.h - 1, 0xc8c8c8, RDR_BLEND_NONE);
    plain(x + 12, b.y, 1, b.h, 0x707070, RDR_BLEND_NONE);
}

/* A round one is not among the game's pictures: it has the grey and the thickness of the windows' frame, and
 * what is inside it lets the picture through. */
static uint32_t round_picture(int full)
{
    enum { N = 128 };
    static uint32_t s_made[3];
    uint8_t *rgba, *d;
    int x, y;
    if (s_made[full])
        return s_made[full];
    if (!(rgba = d = (uint8_t *)calloc(N * N, 4)))
        ff7_die("out of memory for the controls");
    for (y = 0; y < N; y++)
        for (x = 0; x < N; x++, d += 4) {
            float r = hypotf((float)x - 63.5f, (float)y - 63.5f), edge = full ? 9 : 5, in = 62 - r, light;
            if (in < 0 || (!full && in > edge))
                continue;
            if (full == 2) {                     /* white, for the ground's colours */
                memset(d, 255, 4);
                continue;
            }
            light = in < edge ? 1 - fabsf(in / edge * 2 - 1) : 0;
            if (in < edge)
                d[0] = d[1] = d[2] = (uint8_t)(90 + 150 * light);
            else {                               /* the ground, darker below as in the windows */
                d[0] = d[1] = 0;
                d[2] = (uint8_t)(170 - y);
            }
            d[3] = 255;
        }
    s_made[full] = rdr_texture(0, rgba, N, N);
    check_texture(s_made[full], rgba, N, N);
    free(rgba);
    return s_made[full];
}

void art_disc(float x, float y, float r, int full, int held)
{
    static const uint32_t rest[4] = { 0xa0a0a0, 0xa0a0a0, 0xa0a0a0, 0xa0a0a0 }, used[4] = { 0xffffff, 0xffffff, 0xffffff, 0xffffff };
    if (!full) {                                 /* the player's window colours, with the picture seen through them */
        state(round_picture(2), RDR_BLEND_AVERAGE);
        quad(x - r, y - r, 2 * r, 2 * r, 0, 0, 1, 1, s_ground);
        state(round_picture(0), RDR_BLEND_NONE);
        quad(x - r, y - r, 2 * r, 2 * r, 0, 0, 1, 1, used);
        return;
    }
    state(round_picture(full), held ? RDR_BLEND_NONE : RDR_BLEND_AVERAGE);
    quad(x - r, y - r, 2 * r, 2 * r, 0, 0, 1, 1, held ? used : rest);
}

void art_pause(box b, int held)
{
    float h = b.h * 0.36f, w = floorf(h * 0.3f), x = b.x + b.w / 2, y = b.y + (b.h - h) / 2;
    uint32_t c = held ? 0xffff00 : 0xe0e0e0;
    plain(x - w * 1.5f + 2, y + 2, w, h, 0x202020, RDR_BLEND_NONE);
    plain(x + w * 0.5f + 2, y + 2, w, h, 0x202020, RDR_BLEND_NONE);
    plain(x - w * 1.5f, y, w, h, c, RDR_BLEND_NONE);
    plain(x + w * 0.5f, y, w, h, c, RDR_BLEND_NONE);
}
