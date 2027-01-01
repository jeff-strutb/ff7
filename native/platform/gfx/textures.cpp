/* textures.cpp: the game's pictures and palettes on the device, in place of dx_graph.cpp's and
 * dx_pal.cpp's surfaces. The game's own records stay as they were; where they held a surface and a
 * texture they hold dev.h's number of the texture. */
#include <stdlib.h>
#include <string.h>

#include "records.h"

/* What the game may ask of a texture's format. There are two here: palette numbers, and colours with
 * their own alpha. */
struct Format {
    int f00[4];
    int indexed;                                 /* 10 */
    int bits;                                    /* 14 */
    int f18[4];
    int depth;                                   /* 28 */
    int bytes;                                   /* 2C */
    int r, g, b, a;                              /* 30 */
    int f40[50];
} PACKED;
AT_OFFSET(Format, indexed, 0x10);
AT_OFFSET(Format, r, 0x30);

static Format *formats(void)
{
    static Format f[2];                          /* not on the heap: a quick save takes that away */
    if (!f[0].indexed) {
        f[0].indexed = 1;
        f[0].bits = f[0].depth = 8;
        f[0].bytes = 1;
        f[1].bits = f[1].depth = 32;
        f[1].bytes = 4;
        f[1].r = f[1].g = f[1].b = f[1].a = 8;
    }
    return f;
}

/* the format for a picture. The options' bit 0 asks for a palette, bits 1 and 2 for colours. */
int FindTextureFormat(GraphicsLoadOptions *arg0, TextureImage *arg1, GraphicsState *arg2)
{
    const TexData *d = as<TexData>(arg1);
    int options = arg0 ? arg0->flags : 0;
    int indexed = d->indexed && d->f38 <= 8 && (options & 1 || !(options & 6));
    return REF(&formats()[indexed ? 0 : 1]);
}

/* ---- the window as a texture (the battle's swirl) ----------------------------------------------
 * The game cuts the last picture into two halves, twice each. Here one picture of the whole window
 * serves them all; a piece's number stands for where it lies in it. */

enum { PIECE = 0x7e000000, PIECES = 16 };
static struct { uint32_t t, step; int users; } s_shot;
static struct { int used; float x, y, w, h; } s_piece[PIECES];
static struct { const TexData *data; float x, y, w, h; } s_wanted;

extern "C" void gfx_pieces_quick(quick_io *q)
{
    quick_bytes(q, &s_shot, sizeof s_shot);
    quick_bytes(q, s_piece, sizeof s_piece);
    if (!q->saving) {
        s_wanted.data = 0;
        s_shot.step = 0;                         /* steps are counted anew in each run */
    }
}

uint32_t dev_screen(uint32_t texture, float *x, float *y, float *w, float *h)
{
    unsigned i = texture - PIECE;
    if (i >= PIECES || !s_piece[i].used)
        return 0;
    *x = s_piece[i].x;
    *y = s_piece[i].y;
    *w = s_piece[i].w;
    *h = s_piece[i].h;
    return s_shot.t;
}

static uint32_t new_piece(void)
{
    int i;
    for (i = 0; i < PIECES && s_piece[i].used; i++)
        ;
    if (i == PIECES)
        return 0;
    if (!s_shot.users || s_shot.step != gfx_step_no) {
        if (!s_shot.users)
            s_shot.t = gfx_texture_screen();
        gfx_snapshot(s_shot.t);
        s_shot.step = gfx_step_no;
    }
    s_shot.users++;
    s_piece[i].used = 1;
    s_piece[i].x = s_wanted.x;
    s_piece[i].y = s_wanted.y;
    s_piece[i].w = s_wanted.w;
    s_piece[i].h = s_wanted.h;
    return PIECE + (uint32_t)i;
}

static void free_texture(uint32_t t)
{
    unsigned i = t - PIECE;
    if (i < PIECES) {
        if (s_piece[i].used) {
            s_piece[i].used = 0;
            if (!--s_shot.users)
                gfx_texture_free(s_shot.t);
        }
    } else
        gfx_texture_free(t);
    if (gfx_st.texture == t)
        gfx_st.texture = 0;
}

/* The data of a picture taken from the screen: its size and its place, and no pixels. */
TextureImage *MakePictureImage(PictureRequest *arg0)
{
    TexData *d;
    if (!arg0 || !(d = as<TexData>(NewTextureImage())))
        return 0;
    if (arg0->colourKeyOn) {
        d->key = 1;
        d->keep_black = 1;
    }
    d->w = arg0->width;
    d->h = arg0->height;
    d->bytes = 4;
    d->f38 = 32;
    s_wanted.data = d;
    s_wanted.x = (float)arg0->sourceX;
    s_wanted.y = (float)arg0->sourceY;
    s_wanted.w = (float)(d->w * (arg0->stepX ? arg0->stepX : 1));
    s_wanted.h = (float)(d->h * (arg0->stepY ? arg0->stepY : 1));
    return as<TextureImage>(d);
}

/* ---- pictures -------------------------------------------------------------------------------------- */

static uint32_t make_indexed(const TexData *d)
{
    int i, n = d->w * d->h, step = d->bytes > 0 ? d->bytes : 1;
    const unsigned char *s = d->pixels;
    uint32_t t;
    if (step == 1)
        return gfx_texture_indexed(d->w, d->h, s);
    unsigned char *b = (unsigned char *)malloc((size_t)n + 1);
    if (!b)
        ff7_die("out of memory for a picture");
    for (i = 0; i < n; i++)
        b[i] = s[i * step];
    t = gfx_texture_indexed(d->w, d->h, b);
    free(b);
    return t;
}

/* Colours with their alpha. Alpha 254 stands for the picture's own half alpha, and black that is
 * seen is made a shade lighter than the black that is not. */
static uint32_t make_argb(const TexData *d)
{
    int i, n = d->w * d->h, format = REF(d) + 60;
    const unsigned char *s = d->pixels;
    uint32_t t, *b = (uint32_t *)malloc((size_t)n * 4 + 4);
    if (!b)
        ff7_die("out of memory for a picture");
    for (i = 0; i < n; i++, s += d->bytes) {
        uint32_t c = 0;
        switch (d->bytes) {
        case 1:
            c = (uint32_t)UnpackPalettePixel(s[0], d->palette_no, AT(PalettedPixelFormat *, format));
            break;
        case 2:
            c = (uint32_t)UnpackColour(s[0] | s[1] << 8, AT(TextureImage *, format));
            break;
        case 3:
            c = (uint32_t)UnpackColour(s[0] | s[1] << 8 | s[2] << 16, AT(TextureImage *, format));
            break;
        case 4:
            c = (uint32_t)UnpackColour(s[0] | (u32)s[1] << 8 | (u32)s[2] << 16 | (u32)s[3] << 24, AT(TextureImage *, format));
            break;
        }
        if (c >> 24) {
            if (c >> 24 == 254 && d->half_alpha >= 0)
                c = (c & 0xffffff) | (uint32_t)(d->half_alpha & 255) << 24;
            if (!d->keep_black && !(c & 0xffffff))
                c |= 0x010101;
        }
        b[i] = c;
    }
    t = gfx_texture_argb(d->w, d->h, b);
    free(b);
    return t;
}

/* a palette's colours to a texture: n of them from first on, to the texture's own from to on */
static void send_palette(uint32_t t, const Palette *p, int first, int n, int to)
{
    uint32_t c[256];
    int i, k;
    if (!p || !p->entries || first < 0 || to < 0)
        return;
    for (i = 0; i < n; i += k) {
        for (k = 0; k < 256 && i + k < n && first + i + k < p->total; k++) {
            const unsigned char *e = (const unsigned char *)p->entries + (first + i + k) * 4;
            c[k] = 0xff000000u | (uint32_t)e[0] << 16 | (uint32_t)e[1] << 8 | e[2];
        }
        if (!k)
            break;
        gfx_texture_palette(t, to + i, k, c);
    }
}

/* f50: a picture's data as a texture. arg0 the record to fill, or 0 for a new one; arg2 the format */
TextureOrDeviceCaps *LoadDirect3dTexture(refarg<TextureOrDeviceCaps> arg0_in, refarg<TextureImage> arg1_in, refarg<TextureImage> arg2_in)
{
    TextureOrDeviceCaps *arg0 = arg0_in;
    TextureImage *arg1 = arg1_in;
    TextureImage *arg2 = arg2_in;
    TexData *d = as<TexData>(arg1);
    Format *f = as<Format>(arg2);
    TexSet *t;
    uint32_t n = 0;
    if (!d || !f || d->w <= 0 || d->h <= 0)
        return 0;
    if (!arg0)
        arg0 = NewTextureRecord();
    if (!(t = as<TexSet>(arg0)))
        return 0;
    t->data = d;
    t->format = REF(f);
    if (s_wanted.data == d) {
        n = new_piece();
        s_wanted.data = 0;
    } else if (!d->pixels)
        n = 0;
    else if (f->indexed) {
        Palette *p = as<Palette>(CreateTexturePalette(f->depth, arg1, arg0));
        if (p) {
            t->palette = p;
            n = make_indexed(d);
            send_palette(n, p, 0, p->each < 256 ? p->each : 256, 0);
            gfx_texture_palette_is(n, 0);
        }
    } else
        n = make_argb(d);
    if (!n) {
        ReleaseTexture((TextureOrDeviceCaps *)arg0);
        return 0;
    }
    t->surface = t->f0C = t->handle = (int)n;
    return arg0;
}

static void drop(TexSet *t)
{
    if (t->surface)
        free_texture((uint32_t)t->surface);
    t->surface = t->f0C = t->handle = 0;
}

/* f4C: the texture goes, the record stays */
void UnloadDirect3dTexture(refarg<TextureSurfaces> arg0_in)
{
    TextureSurfaces *arg0 = arg0_in;
    if (arg0)
        drop(as<TexSet>(arg0));
}

/* the texture goes and what the record holds with it */
void ReleaseTextureSurfaces(TextureOrDeviceCaps *arg0)
{
    if (arg0) {
        drop(as<TexSet>(arg0));
        FreeTexturePalette(arg0);
    }
}

/* ---- palettes ------------------------------------------------------------------------------------------ */

/* A palette of the device came with each record; textures here take their colours from the record. */
int CreateDevicePalette(int arg0, GraphicsPaletteOrRect *arg1)
{
    return arg1 != 0;
}

void FreePalette(refarg<GraphicsPaletteOrRect> arg0_in)
{
    GraphicsPaletteOrRect *arg0 = arg0_in;
    static char file[] = "C:\\lib\\src\\graphics\\dx_pal.cpp";
    Palette *p = as<Palette>(arg0);
    if (!p)
        return;
    FreeMemory(p->floats, file, 136);
    FreeMemory(p->copy, file, 137);
    FreeMemory(p->screen, file, 138);
    FreeMemory(p->screen2, file, 139);
    if (p->own_colours && p->colours)
        FreeMemory(REF(p->colours), file, 143);
    FreeMemory(REF(p->entries), file, 154);
    FreeMemory(p->f3C, file, 157);
    FreeMemory(REF(p), file, 158);
}

/* f54: arg1 colours of a palette, from arg0 on, become the texture's from arg2 on */
int UploadPalette(int arg0, int arg1, int arg2, int arg3, refarg<TextureOrDeviceCaps> arg4_in)
{
    TextureOrDeviceCaps *arg4 = arg4_in;
    TexSet *t = as<TexSet>(arg4);
    if (!arg3 || !t || !t->f0C)
        return 0;
    send_palette((uint32_t)t->handle, as<Palette>(arg3), arg0, arg1, arg2);
    if (!arg2 && arg1 == as<Palette>(arg3)->each && arg1 > 0)
        gfx_texture_palette_is((uint32_t)t->handle, arg0 / arg1);
    return 1;
}
