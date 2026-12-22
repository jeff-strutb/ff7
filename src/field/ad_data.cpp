#include "game.h"

#define AD_DATA_FILE "C:\\FF7\\field\\src\\ad_data.cpp"

#pragma pack(push, 1)
/* a rectangle in a source sheet, as SetRect fills it */
typedef struct PixelArea {
    int left;   /* 0x0 */
    int top;    /* 0x4 */
    int right;  /* 0x8 */
    int bottom; /* 0xC */
} PixelArea;

/* a small tile (16 by 16) as the field's file has it */
typedef struct SmallTile {
    u8 unk00[4];   /* 0x00 */
    u8 layer_low;  /* 0x04 */
    u8 layer_high; /* 0x05 */
    u8 unk06[2];   /* 0x06 */
    s16 x;         /* 0x08 */
    s16 y;         /* 0x0A */
    u8 u;          /* 0x0C */
    u8 v;          /* 0x0D */
    u16 palette;   /* 0x0E */
} SmallTile;

/* a large tile (32 by 32) as the field's file has it */
typedef struct LargeTile {
    u8 unk00[8]; /* 0x00 */
    s16 x;       /* 0x08 */
    s16 y;       /* 0x0A */
    u8 u;        /* 0x0C */
    u8 v;        /* 0x0D */
    u16 palette; /* 0x0E */
    u8 unk10[4]; /* 0x10 */
} LargeTile;

/* two bytes for each tile: bit 7 of the first marks a blended one, its lower six bits and the second are kept */
typedef struct TileAttr {
    u8 flags; /* 0x0 */
    u8 state; /* 0x1 */
} TileAttr;

/* tiles that follow each other and use the same texture setting */
typedef struct TileRun {
    u16 texture;    /* 0x00 */
    u16 first_tile; /* 0x02 */
    u16 tile_count; /* 0x04 */
    u8 unk06[18];   /* 0x06 */
} TileRun;

/* a tile as it is drawn */
typedef struct FieldTile {
    s16 x;            /* 0x0000 */
    s16 y;            /* 0x0002 */
    float depth;      /* 0x0004 */
    u8 unk0008[4];    /* 0x0008 */
    s16 u;            /* 0x000C: corner in its texture page */
    s16 v;            /* 0x000E */
    float tex_u;      /* 0x0010: the same from 0 to 1 */
    float tex_v;      /* 0x0014 */
    s16 blend_u;      /* 0x0018: corner in a page of blended tiles */
    s16 blend_v;      /* 0x001A */
    PixelArea source; /* 0x001C */
    s16 width;        /* 0x002C */
    s16 height;       /* 0x002E */
    u16 palette;      /* 0x0030 */
    u16 layer;        /* 0x0032: the depth is worked out from it */
    u8 param;         /* 0x0034 */
    u8 state;         /* 0x0035 */
    u8 unk0036[4102]; /* 0x0036 */
    int blended;      /* 0x103C */
    int shown;        /* 0x1040 */
    u8 unk1044[8];    /* 0x1044 */
    int unk104C;      /* 0x104C */
    int from_second;  /* 0x1050: taken from the second source sheet */
    u16 blend;        /* 0x1054: kind of blending */
    u16 page;         /* 0x1056: texture page */
    u16 blend_page;   /* 0x1058: texture page of a blended tile */
    u16 mode;         /* 0x105A: 0 two pixels a byte, 1 one pixel a byte, 2 two bytes a pixel */
} FieldTile;

/* a texture page, 256 pixels wide */
typedef struct TexturePage {
    u8 unk00[4];   /* 0x00 */
    u8 *pixels;    /* 0x04 */
    u8 unk08[4];   /* 0x08 */
    int used;      /* 0x0C */
    u8 unk10[8];   /* 0x10 */
    s16 big_tiles; /* 0x18: 1 when it holds large tiles */
} TexturePage;
#pragma pack(pop)

#define SMALL_TILES ((SmallTile *)D_00CF0ABC)
#define LARGE_TILES ((LargeTile *)D_00CF0AC0)
#define TILE_ATTR ((TileAttr *)D_00CF0AC4)
#define TILE_RUNS ((TileRun *)D_00CF0AC8)
#define LAYER0 ((FieldTile *)D_00CF1504)
#define LAYER1 ((FieldTile *)D_00CF14B0)
#define LAYER2 ((FieldTile *)D_00CF14DC)
#define LAYER3 ((FieldTile *)D_00CF1544)
#define PAGE(n) ((TexturePage *)D_00CF1320[n])

/* WHAT IT DOES: Builds the four layers of a field's background from the field's tiles and source sheets.
 * HOW: Layers 0 and 1 are made of small tiles, layers 2 and 3 of large ones. Each layer gets a table of drawing
 *      records. Every tile is given the next free square in the texture pages of its kind (with a palette, direct
 *      colours, and the same two again for blended tiles), and its pixels are copied there from one of the two source
 *      sheets. Layer 1 also gets depths. Certain fields, known by their number D_00CF0B18, have values changed
 *      afterwards or tiles moved out of sight (x becomes 10000).
 *      A bug: for plain tiles of layer 3 in direct colours the texture column comes from unused_count, which is
 *      always 0, and not from the count of the tiles placed so far.
 * Entry: nothing. Exit: 1, or 0 when there are no tiles or no memory for layer 1; the four layers, the texture pages
 *      and the globals D_00CF14A8 to D_00CF1554 are set. With D_00CF1474 set it only returns 1. */
/* @implements 0x00623C98 ff7 BuildFieldTiles */
int BuildFieldTiles(void)
{
    int blend;
    int clut_so_far;
    int direct_count;
    u16 direct_page_now;
    s16 height;
    u8 *upper8;
    u16 index;
    s16 *page_pixels16;
    u16 fix_index;
    s16 image_top;
    u16 tile_u;
    u16 page;
    u16 to_col;
    s16 idle_b;
    u16 in_col;
    s16 *other16;
    u16 y;
    s16 vram_y;
    s16 page_x;
    s16 unused_word;
    s16 direct_low_page;
    int mix_direct_seen;
    u8 *first_bytes;
    s16 *source16;
    int is_second;
    u16 blend_clut_from_page;
    u16 blend_direct_base;
    int mix_clut_slots;
    int dest_format;
    PixelArea source_area;
    s16 clut_base_page;
    u16 clut_last;
    u16 blend_rgb_laid;
    int tile_mode;
    u16 unused_count;
    u16 dest_y;
    u16 blend_clut_end_page;
    s16 width;
    u16 run;
    u16 blend_direct_last;
    u16 line;
    u16 blend_clut_used;
    int unused_2;
    int unused_a;

    first_bytes = 0;
    upper8 = 0;
    page_pixels16 = 0;
    source16 = 0;
    other16 = 0;
    run = 0;
    is_second = 0;
    tile_u = 0;
    dest_y = 0;
    idle_b = 0;
    clut_base_page = 0;
    page = 0;
    clut_last = 0;
    line = 0;
    unused_count = 0;
    blend_clut_from_page = 0;
    unused_word = 0;
    blend_clut_used = 0;
    blend_clut_end_page = 0;
    direct_low_page = 0;
    blend_direct_base = 0;
    direct_page_now = 0;
    blend_direct_last = 0;
    blend_rgb_laid = 0;
    mix_clut_slots = 0;
    mix_direct_seen = 0;
    clut_so_far = 0;
    direct_count = 0;
    unused_2 = 0;
    unused_a = 0;
    if (D_00CF1474) {
        return 1;
    }
    if (D_00CF0ACC <= 0) {
        return 0;
    }
    dest_format = D_00CF16FE;
    first_bytes = (u8 *)D_00CF0BC4;
    source16 = (s16 *)D_00CF0BC4;
    if (D_00CF0BF8 > 0) {
        upper8 = (u8 *)D_00CF0BF4;
        other16 = (s16 *)D_00CF0BF4;
    }
    width = D_00CF0B04->f10 - D_00CF0B04->f0C + 16;
    height = D_00CF0B04->f12 - D_00CF0B04->f0E + 16;
    D_00CF1508 = width;
    D_00CF150A = height;
    D_00CF1500 = D_00CF0B04->f0C;
    D_00CF1502 = D_00CF0B04->f0E;
    D_00CF1520 = dest_format;
    D_00CF1522 = D_00CF16FC;
    D_00CF150C = D_00CF0A84;
    D_00CF1504 = func_0065F871(D_00CF150C * 0x105c, AD_DATA_FILE, 0x646);
    D_00CF0AA8 = func_0065F871(D_00CF150C * 4, AD_DATA_FILE, 0x648);
    run = 0;
    for (index = 0; index < D_00CF0A84; index++) {
        LAYER0[index].x = SMALL_TILES[index].x;
        LAYER0[index].y = SMALL_TILES[index].y;
        if (D_00CF0AD8 > LAYER0[index].y) {
            D_00CF0AD8 = LAYER0[index].y;
        }
        func_006499DA(SMALL_TILES[index].palette, (s16 *)&LAYER0[index].palette);
        LAYER0[index].layer = 0xfff;
        if (index >= TILE_RUNS[run].tile_count + TILE_RUNS[run].first_tile) {
            run++;
        }
        func_0064996A(TILE_RUNS[run].texture, &tile_mode, &page_x, &vram_y, &blend);
        if (vram_y == 256) {
            switch (tile_mode) {
            case 0:
                page_x = (page_x - 0x400 - D_00CF0BFC) * 4;
                break;
            case 1:
                page_x = (page_x - 0x400 - D_00CF0BFC) * 2;
                break;
            case 2:
                page_x = page_x - 0x400 - D_00CF0BFC;
            }
            is_second = 1;
            image_top = vram_y - D_00CF0BFE;
        } else {
            switch (tile_mode) {
            case 0:
                page_x = (page_x - D_00CF0BCC) * 4;
                break;
            case 1:
                page_x = (page_x - D_00CF0BCC) * 2;
                break;
            case 2:
                page_x = page_x - D_00CF0BCC;
            }
            image_top = vram_y - D_00CF0BCE;
            is_second = 0;
        }
        if (tile_mode) {
            SetRect((int)&source_area, page_x + SMALL_TILES[index].u, image_top + SMALL_TILES[index].v, page_x + SMALL_TILES[index].u + 16, image_top + SMALL_TILES[index].v + 16);
        } else {
            SetRect((int)&source_area, (page_x + SMALL_TILES[index].u) / 2, image_top + SMALL_TILES[index].v, (page_x + SMALL_TILES[index].u) / 2 + 8, image_top + SMALL_TILES[index].v + 16);
        }
        if (tile_mode != 2) {
            page = clut_so_far / 256;
            if (page != clut_last) {
                clut_last = page;
            }
            line = (clut_so_far - page * 256) / 16;
            dest_y = line * 16;
            tile_u = (clut_so_far - page * 256 - line * 16) % 16 * 16;
            clut_so_far++;
        } else {
            page = direct_count / 256;
            if (page != direct_page_now) {
                direct_page_now = page;
            }
            line = (direct_count - page * 256) / 16;
            dest_y = line * 16;
            tile_u = (direct_count - page * 256 - line * 16) % 16 * 16;
            page += 26;
            direct_count++;
        }
        PAGE(page)->used = 1;
        PAGE(page)->big_tiles = 0;
        LAYER0[index].u = tile_u;
        LAYER0[index].v = dest_y;
        LAYER0[index].tex_u = (float)tile_u / 256.0f;
        LAYER0[index].tex_v = (float)dest_y / 256.0f;
        LAYER0[index].page = page;
        LAYER0[index].mode = tile_mode;
        page_pixels16 = (s16 *)PAGE(page)->pixels;
        if (tile_mode) {
            for (y = dest_y; y < dest_y + 16; y++) {
                if (!is_second) {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 16 && in_col < source_area.right; to_col++, in_col++) {
                        if (tile_mode == 1) {
                            PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col], LAYER0[index].palette);
                        } else {
                            page_pixels16[y * 256 + to_col] = func_00646BB0(source16[(source_area.top + y - dest_y) * D_00CF0BD0 / 2 + in_col], 2);
                        }
                    }
                } else {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 16 && in_col < source_area.right; to_col++, in_col++) {
                        if (tile_mode == 1) {
                            PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col], LAYER0[index].palette);
                        } else if (other16) {
                            page_pixels16[y * 256 + to_col] = func_00646BB0(other16[(source_area.top + y - dest_y) * D_00CF0C00 / 2 + in_col], 2);
                        }
                    }
                }
            }
        } else {
            for (y = dest_y; y < dest_y + 16; y++) {
                if (!is_second) {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 16 && in_col < source_area.right; in_col++) {
                        PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col] & 0xf, LAYER0[index].palette);
                        PAGE(page)->pixels[y * 256 + to_col + 1] = func_00623ADA((first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col] & 0xf0) >> 4, LAYER0[index].palette);
                        to_col += 2;
                    }
                } else {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 16 && in_col < source_area.right; in_col++) {
                        PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col] & 0xf, LAYER0[index].palette);
                        PAGE(page)->pixels[y * 256 + to_col + 1] = func_00623ADA((upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col] & 0xf0) >> 4, LAYER0[index].palette);
                        to_col += 2;
                    }
                }
            }
        }
    }
    func_00623A2A((int *)D_00CF0AA8, D_00CF150C, (P_00CF14DC *)D_00CF1504, D_00CF16F8);
    D_00CF1524 = 1;
    if (D_00CF0B18 == 210 || D_00CF0B18 == 507) {
        D_00CF150C--;
    }
    if (D_00CF0B18 == 372) {
        D_00CF150C -= 2;
    }
    if (D_00CF0B18 == 525) {
        LAYER0[626].x = 10000;
    }
    if (D_00CF0B18 == 748) {
        D_00CF150C -= 4;
    }
    if (D_00CF0B18 == 274) {
        LAYER0[480].x = 10000;
    }
    if (D_00CF0B18 == 230) {
        LAYER0[640].x = 10000;
        LAYER0[641].x = 10000;
    }
    if (D_00CF0B18 == 603) {
        LAYER0[132].x = 10000;
        LAYER0[163].x = 10000;
        LAYER0[244].x = 10000;
        LAYER0[245].x = 10000;
    }
    D_00CF14A8 = 640;
    D_00CF14AA = 480;
    D_00CF14AC = D_00CF0ACC - D_00CF0A84;
    D_00CF14B8 = clut_last;
    D_00CF14C0 = direct_page_now + 26;
    D_00CF14BC = 15;
    D_00CF14C4 = 33;
    D_00CF14B0 = func_0065F871(D_00CF14AC * 0x105c, AD_DATA_FILE, 0x708);
    D_00CF0AAC = func_0065F871(D_00CF14AC * 4, AD_DATA_FILE, 0x709);
    D_00CF0B10 = (P_00CF0B10 *)func_0065F871(D_00CF14AC * 4, AD_DATA_FILE, 0x70b);
    if (!D_00CF14B0) {
        return 0;
    }
    if (!D_00CF0B10) {
        return 0;
    }
    tile_u = 0;
    dest_y = 0;
    D_00CF0B1C = run;
    for (index = D_00CF0A84; index < D_00CF0ACC; index++) {
        LAYER1[index - D_00CF0A84].x = SMALL_TILES[index].x;
        LAYER1[index - D_00CF0A84].y = SMALL_TILES[index].y;
        func_006499DA(SMALL_TILES[index].palette, (s16 *)&LAYER1[index - D_00CF0A84].palette);
        func_006499F5((s16 *)&LAYER1[index - D_00CF0A84].layer, SMALL_TILES[index].layer_low, SMALL_TILES[index].layer_high);
        LAYER1[index - D_00CF0A84].depth = func_00623B7F((S_00663133_8 *)&D_00CF0A88[0].f00, LAYER1[index - D_00CF0A84].layer, SMALL_TILES[index].x * 2 + 320, SMALL_TILES[index].y * 2 + 240);
        LAYER1[index - D_00CF0A84].param = TILE_ATTR[index].flags & 0x3f;
        LAYER1[index - D_00CF0A84].state = TILE_ATTR[index].state;
        LAYER1[index - D_00CF0A84].shown = 1;
        if (!(TILE_ATTR[index].flags & 0x80)) {
            LAYER1[index - D_00CF0A84].blended = 0;
        } else {
            LAYER1[index - D_00CF0A84].blended = 1;
        }
        LAYER1[index - D_00CF0A84].width = 16;
        LAYER1[index - D_00CF0A84].height = 16;
        LAYER1[index - D_00CF0A84].unk104C = 0;
        if (index >= TILE_RUNS[run].tile_count + TILE_RUNS[run].first_tile) {
            run++;
        }
        func_0064996A(TILE_RUNS[run].texture, &tile_mode, &page_x, &vram_y, &blend);
        if (vram_y == 256) {
            switch (tile_mode) {
            case 0:
                page_x = (page_x - 0x400 - D_00CF0BFC) * 4;
                break;
            case 1:
                page_x = (page_x - 0x400 - D_00CF0BFC) * 2;
                break;
            case 2:
                page_x = page_x - 0x400 - D_00CF0BFC;
            }
            is_second = 1;
            image_top = vram_y - D_00CF0BFE;
        } else {
            switch (tile_mode) {
            case 0:
                page_x = (page_x - D_00CF0BCC) * 4;
                break;
            case 1:
                page_x = (page_x - D_00CF0BCC) * 2;
                break;
            case 2:
                page_x = page_x - D_00CF0BCC;
            }
            image_top = vram_y - D_00CF0BCE;
            is_second = 0;
        }
        if (tile_mode) {
            SetRect((int)&source_area, page_x + SMALL_TILES[index].u, image_top + SMALL_TILES[index].v, page_x + SMALL_TILES[index].u + 16, image_top + SMALL_TILES[index].v + 16);
        } else {
            SetRect((int)&source_area, (page_x + SMALL_TILES[index].u) / 2, image_top + SMALL_TILES[index].v, (page_x + SMALL_TILES[index].u) / 2 + 8, image_top + SMALL_TILES[index].v + 16);
        }
        LAYER1[index - D_00CF0A84].mode = tile_mode;
        LAYER1[index - D_00CF0A84].source = source_area;
        LAYER1[index - D_00CF0A84].from_second = is_second;
        LAYER1[index - D_00CF0A84].blend = blend;
        if (blend == 2) {
            LAYER1[index - D_00CF0A84].blend = 0;
            LAYER1[index - D_00CF0A84].palette = D_00CF16F8 + 1;
        }
        if (tile_mode != 2) {
            if (!LAYER1[index - D_00CF0A84].blended) {
                page = clut_so_far / 256;
                line = (clut_so_far - page * 256) / 16;
                dest_y = line * 16;
                tile_u = (clut_so_far - page * 256 - line * 16) % 16 * 16;
                LAYER1[index - D_00CF0A84].u = tile_u;
                LAYER1[index - D_00CF0A84].v = dest_y;
                LAYER1[index - D_00CF0A84].tex_u = (float)tile_u / 256.0f;
                LAYER1[index - D_00CF0A84].tex_v = (float)dest_y / 256.0f;
                LAYER1[index - D_00CF0A84].page = page;
                if (page != clut_last) {
                    clut_last = page;
                }
                clut_so_far++;
            } else if (LAYER1[index - D_00CF0A84].blend) {
                page = blend_clut_used / 256;
                if (page != blend_clut_end_page) {
                    blend_clut_end_page = page;
                }
                line = (blend_clut_used - page * 256) / 16;
                dest_y = line * 16;
                tile_u = (blend_clut_used - page * 256 - line * 16) % 16 * 16;
                LAYER1[index - D_00CF0A84].blend_u = tile_u;
                LAYER1[index - D_00CF0A84].blend_v = dest_y;
                LAYER1[index - D_00CF0A84].tex_u = (float)tile_u / 256.0f;
                LAYER1[index - D_00CF0A84].tex_v = (float)dest_y / 256.0f;
                page += 15;
                LAYER1[index - D_00CF0A84].blend_page = page;
                blend_clut_used++;
            } else {
                page = mix_clut_slots / 256;
                line = (mix_clut_slots - page * 256) / 16;
                dest_y = line * 16;
                tile_u = (mix_clut_slots - page * 256 - line * 16) % 16 * 16;
                LAYER1[index - D_00CF0A84].blend_u = tile_u;
                LAYER1[index - D_00CF0A84].blend_v = dest_y;
                LAYER1[index - D_00CF0A84].tex_u = (float)tile_u / 256.0f;
                LAYER1[index - D_00CF0A84].tex_v = (float)dest_y / 256.0f;
                page += 24;
                LAYER1[index - D_00CF0A84].blend_page = page;
                mix_clut_slots++;
            }
        } else if (!LAYER1[index - D_00CF0A84].blended) {
            page = direct_count / 256;
            if (page != direct_page_now) {
                direct_page_now = page;
            }
            line = (direct_count - page * 256) / 16;
            dest_y = line * 16;
            tile_u = (direct_count - page * 256 - line * 16) % 16 * 16;
            LAYER1[index - D_00CF0A84].u = tile_u;
            LAYER1[index - D_00CF0A84].v = dest_y;
            LAYER1[index - D_00CF0A84].tex_u = (float)tile_u / 256.0f;
            LAYER1[index - D_00CF0A84].tex_v = (float)dest_y / 256.0f;
            page += 26;
            LAYER1[index - D_00CF0A84].page = page;
            direct_count++;
        } else if (LAYER1[index - D_00CF0A84].blend) {
            page = blend_rgb_laid / 256;
            if (page != blend_direct_last) {
                blend_direct_last = page;
            }
            line = (blend_rgb_laid - page * 256) / 16;
            dest_y = line * 16;
            tile_u = (blend_rgb_laid - page * 256 - line * 16) % 16 * 16;
            LAYER1[index - D_00CF0A84].blend_u = tile_u;
            LAYER1[index - D_00CF0A84].blend_v = dest_y;
            LAYER1[index - D_00CF0A84].tex_u = (float)tile_u / 256.0f;
            LAYER1[index - D_00CF0A84].tex_v = (float)dest_y / 256.0f;
            page += 33;
            LAYER1[index - D_00CF0A84].blend_page = page;
            blend_rgb_laid++;
        } else {
            page = mix_direct_seen / 256;
            line = (mix_direct_seen - page * 256) / 16;
            dest_y = line * 16;
            tile_u = (mix_direct_seen - page * 256 - line * 16) % 16 * 16;
            LAYER1[index - D_00CF0A84].blend_u = tile_u;
            LAYER1[index - D_00CF0A84].blend_v = dest_y;
            LAYER1[index - D_00CF0A84].tex_u = (float)tile_u / 256.0f;
            LAYER1[index - D_00CF0A84].tex_v = (float)dest_y / 256.0f;
            page += 40;
            LAYER1[index - D_00CF0A84].blend_page = page;
            mix_direct_seen++;
        }
        PAGE(page)->used = 1;
        PAGE(page)->big_tiles = 0;
        idle_b = 0;
        page_pixels16 = (s16 *)PAGE(page)->pixels;
        if (tile_mode) {
            for (y = dest_y; y < dest_y + 16; y++) {
                if (!is_second) {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 16 && in_col < (source_area.right < D_00CF0BD0 ? source_area.right : D_00CF0BD0); to_col++, in_col++) {
                        if (tile_mode == 1) {
                            if (blend != 2) {
                                PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col], LAYER1[index - D_00CF0A84].palette);
                            } else {
                                PAGE(page)->pixels[y * 256 + to_col] = 1;
                            }
                        } else if (blend != 2) {
                            page_pixels16[y * 256 + to_col] = func_00646BB0(source16[(source_area.top + y - dest_y) * D_00CF0BD0 / 2 + in_col], 2);
                        } else {
                            page_pixels16[y * 256 + to_col] = func_00646D22(source16[(source_area.top + y - dest_y) * D_00CF0BD0 / 2 + in_col], 2);
                        }
                    }
                } else {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 16 && in_col < (source_area.right < D_00CF0C00 ? source_area.right : D_00CF0C00); to_col++, in_col++) {
                        if (tile_mode == 1) {
                            if (blend != 2) {
                                PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col], LAYER1[index - D_00CF0A84].palette);
                            } else {
                                PAGE(page)->pixels[y * 256 + to_col] = 1;
                            }
                        } else if (other16) {
                            if (blend != 2) {
                                page_pixels16[y * 256 + to_col] = func_00646BB0(other16[(source_area.top + y - dest_y) * D_00CF0C00 / 2 + in_col], 2);
                            } else {
                                page_pixels16[y * 256 + to_col] = func_00646D22(other16[(source_area.top + y - dest_y) * D_00CF0C00 / 2 + in_col], 2);
                            }
                        }
                    }
                }
            }
        } else {
            for (y = dest_y; y < dest_y + 16; y++) {
                if (!is_second) {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 16 && in_col < source_area.right; to_col += 2, in_col++) {
                        PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col] & 0xf, LAYER1[index - D_00CF0A84].palette);
                        PAGE(page)->pixels[y * 256 + to_col + 1] = func_00623ADA((first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col] & 0xf0) >> 4, LAYER1[index - D_00CF0A84].palette);
                    }
                } else {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 16 && in_col < source_area.right; to_col += 2, in_col++) {
                        PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col] & 0xf, LAYER1[index - D_00CF0A84].palette);
                        PAGE(page)->pixels[y * 256 + to_col + 1] = func_00623ADA((upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col] & 0xf0) >> 4, LAYER1[index - D_00CF0A84].palette);
                    }
                }
            }
        }
        if (D_00CF0B18 == 139 && (LAYER1[index - D_00CF0A84].blended && LAYER1[index - D_00CF0A84].depth > 0.999f)) {
            LAYER1[index - D_00CF0A84].depth += 0.0002f;
        }
        if (D_00CF0B18 == 428 && (LAYER1[index - D_00CF0A84].depth > 0.993f && LAYER1[index - D_00CF0A84].depth < 0.994f)) {
            LAYER1[index - D_00CF0A84].depth = 0.9933f;
        }
        if (LAYER1[index - D_00CF0A84].depth >= 0.9997f) {
            LAYER1[index - D_00CF0A84].depth -= 0.0004f;
        }
        if (D_00CF0B18 == 174) {
            if (LAYER1[index - D_00CF0A84].layer == 0xffc) {
                LAYER1[index - D_00CF0A84].depth = 0.9983f;
            }
            if (LAYER1[index - D_00CF0A84].layer == 0xffe) {
                LAYER1[index - D_00CF0A84].depth = 0.9989f;
            }
        }
        if (D_00CF0B18 == 742 && LAYER1[index - D_00CF0A84].palette == D_00CF16F8 + 1) {
            LAYER1[index - D_00CF0A84].x = 10000;
        }
    }
    if (D_00CF0B18 == 425) {
        for (fix_index = 292; fix_index <= 302; fix_index++) {
            LAYER1[fix_index].depth -= 0.01f;
        }
    }
    if (D_00CF0B18 == 287) {
        LAYER1[65].depth = 0.97f;
        LAYER1[37].depth = 0.97f;
        LAYER1[36].depth = 0.97f;
        LAYER1[35].depth = 0.97f;
    }
    if (D_00CF0B18 == 148) {
        LAYER1[235].depth = 0.89f;
        LAYER1[209].depth = 0.89f;
    }
    if (D_00CF0B18 == 757) {
        LAYER1[304].depth += 0.005f;
        LAYER1[237].depth += 0.005f;
        LAYER1[236].depth += 0.005f;
    }
    D_00CF14B4 = 1;
    func_00642C74();
    func_00623A2A((int *)D_00CF0AAC, D_00CF14AC, (P_00CF14DC *)D_00CF14B0, D_00CF16F8);
    D_00CF14BA = clut_last + 1;
    D_00CF14C2 = direct_page_now + 27;
    D_00CF14BE = blend_clut_end_page + 16;
    D_00CF14C6 = blend_direct_last + 34;
    clut_base_page = clut_last + 1;
    blend_clut_from_page = blend_clut_end_page + 16;
    direct_low_page = direct_page_now + 27;
    blend_direct_base = blend_direct_last + 34;
    if (D_00CF0AD0 <= 0) {
        return 1;
    }
    D_00CF14D8 = D_00CF0AD4;
    D_00CF14DC = (P_00CF14DC *)func_0065F871(D_00CF14D8 * 0x105c, AD_DATA_FILE, 0x877);
    D_00CF0AB4 = (s16 *)func_0065F871(D_00CF14D8 * 4, AD_DATA_FILE, 0x878);
    D_00CF14D4 = 640;
    D_00CF14D6 = 480;
    D_00CF14D0 = D_00CF1500;
    D_00CF14D2 = D_00CF1502;
    run = D_00CF0B20;
    blend_clut_used = 0;
    blend_rgb_laid = 0;
    clut_so_far = 0;
    direct_count = 0;
    for (index = 0; index < D_00CF0AD4; index++) {
        LAYER2[index].blend_page = 0;
        LAYER2[index].x = LARGE_TILES[index].x;
        LAYER2[index].y = LARGE_TILES[index].y;
        func_006499DA(LARGE_TILES[index].palette, (s16 *)&LAYER2[index].palette);
        LAYER2[index].layer = 0x1000;
        if (index >= TILE_RUNS[run].tile_count + TILE_RUNS[run].first_tile) {
            run++;
        }
        func_0064996A(TILE_RUNS[run].texture, &tile_mode, &page_x, &vram_y, &blend);
        LAYER2[index].mode = tile_mode;
        LAYER2[index].blend = blend;
        if (vram_y == 256) {
            switch (tile_mode) {
            case 0:
                page_x = (page_x - 0x400 - D_00CF0BFC) * 4;
                break;
            case 1:
                page_x = (page_x - 0x400 - D_00CF0BFC) * 2;
                break;
            case 2:
                page_x = page_x - 0x400 - D_00CF0BFC;
            }
            is_second = 1;
            image_top = vram_y - D_00CF0BFE;
        } else {
            switch (tile_mode) {
            case 0:
                page_x = (page_x - D_00CF0BCC) * 4;
                break;
            case 1:
                page_x = (page_x - D_00CF0BCC) * 2;
                break;
            case 2:
                page_x = page_x - D_00CF0BCC;
            }
            image_top = vram_y - D_00CF0BCE;
            is_second = 0;
        }
        LAYER2[index].param = TILE_ATTR[index + D_00CF0ACC].flags & 0x3f;
        LAYER2[index].state = TILE_ATTR[index + D_00CF0ACC].state;
        LAYER2[index].shown = 1;
        if (!(TILE_ATTR[index + D_00CF0ACC].flags & 0x80)) {
            LAYER2[index].blended = 0;
        } else {
            LAYER2[index].blended = 1;
        }
        LAYER2[index].width = 32;
        LAYER2[index].height = 32;
        if (tile_mode) {
            SetRect((int)&source_area, page_x + LARGE_TILES[index].u, image_top + LARGE_TILES[index].v, page_x + LARGE_TILES[index].u + 32, image_top + LARGE_TILES[index].v + 32);
        } else {
            SetRect((int)&source_area, (page_x + LARGE_TILES[index].u) / 2, image_top + LARGE_TILES[index].v, (page_x + LARGE_TILES[index].u) / 2 + 16, image_top + LARGE_TILES[index].v + 32);
        }
        if (tile_mode != 2) {
            if (!LAYER2[index].blended) {
                page = clut_so_far / 64;
                if (page != clut_last) {
                    clut_last = page;
                }
                line = (clut_so_far - page * 64) / 8;
                dest_y = line * 32;
                tile_u = (clut_so_far - page * 64 - line * 8) % 8 * 32;
                LAYER2[index].u = tile_u;
                LAYER2[index].v = dest_y;
                LAYER2[index].tex_u = (float)tile_u / 256.0f;
                LAYER2[index].tex_v = (float)dest_y / 256.0f;
                page += clut_base_page;
                LAYER2[index].page = page;
                clut_so_far++;
            } else {
                page = blend_clut_used / 64;
                if (page != blend_clut_end_page) {
                    blend_clut_end_page = page;
                }
                line = (blend_clut_used - page * 64) / 8;
                dest_y = line * 32;
                tile_u = (blend_clut_used - page * 64 - line * 8) % 8 * 32;
                LAYER2[index].blend_u = tile_u;
                LAYER2[index].blend_v = dest_y;
                LAYER2[index].tex_u = (float)tile_u / 256.0f;
                LAYER2[index].tex_v = (float)dest_y / 256.0f;
                page += blend_clut_from_page;
                LAYER2[index].blend_page = page;
                blend_clut_used++;
            }
        } else if (!LAYER2[index].blended) {
            page = direct_count / 64;
            if (page != direct_page_now) {
                direct_page_now = page;
            }
            line = (direct_count - page * 64) / 8;
            dest_y = line * 32;
            tile_u = (direct_count - page * 64 - line * 8) % 8 * 32;
            LAYER2[index].u = tile_u;
            LAYER2[index].v = dest_y;
            LAYER2[index].tex_u = (float)tile_u / 256.0f;
            LAYER2[index].tex_v = (float)dest_y / 256.0f;
            page += direct_low_page;
            LAYER2[index].page = page;
            direct_count++;
        } else {
            page = blend_rgb_laid / 64;
            if (page != blend_direct_last) {
                blend_direct_last = page;
            }
            line = (blend_rgb_laid - page * 64) / 8;
            dest_y = line * 32;
            tile_u = (blend_rgb_laid - page * 64 - line * 8) % 8 * 32;
            LAYER2[index].blend_u = tile_u;
            LAYER2[index].blend_v = dest_y;
            LAYER2[index].tex_u = (float)tile_u / 256.0f;
            LAYER2[index].tex_v = (float)dest_y / 256.0f;
            page += blend_direct_base;
            LAYER2[index].blend_page = page;
            blend_rgb_laid++;
        }
        PAGE(page)->used = 1;
        PAGE(page)->big_tiles = 1;
        idle_b = 0;
        page_pixels16 = (s16 *)PAGE(page)->pixels;
        if (tile_mode) {
            for (y = dest_y; y < dest_y + 32; y++) {
                if (!is_second) {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 32 && in_col < (source_area.right < D_00CF0BD0 ? source_area.right : D_00CF0BD0); to_col++, in_col++) {
                        if (tile_mode == 1) {
                            PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col], LAYER2[index].palette);
                        } else {
                            page_pixels16[y * 256 + to_col] = func_00646BB0(source16[(source_area.top + y - dest_y) * D_00CF0BD0 / 2 + in_col], 2);
                        }
                    }
                } else {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 32 && in_col < (source_area.right < D_00CF0C00 ? source_area.right : D_00CF0C00); to_col++, in_col++) {
                        if (tile_mode == 1) {
                            PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col], LAYER2[index].palette);
                        } else if (other16) {
                            page_pixels16[y * 256 + to_col] = func_00646BB0(other16[(source_area.top + y - dest_y) * D_00CF0C00 / 2 + in_col], 2);
                        }
                    }
                }
            }
        } else {
            for (y = dest_y; y < dest_y + 32; y++) {
                if (!is_second) {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 32 && in_col < source_area.right; in_col++) {
                        PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col] & 0xf, LAYER2[index].palette);
                        PAGE(page)->pixels[y * 256 + to_col + 1] = func_00623ADA((first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col] & 0xf0) >> 4, LAYER2[index].palette);
                        to_col += 2;
                    }
                } else {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 32 && in_col < source_area.right; in_col++) {
                        PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col] & 0xf, LAYER2[index].palette);
                        PAGE(page)->pixels[y * 256 + to_col + 1] = func_00623ADA((upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col] & 0xf0) >> 4, LAYER2[index].palette);
                        to_col += 2;
                    }
                }
            }
        }
    }
    D_00CF14EC = 1;
    func_00623A2A((int *)D_00CF0AB4, D_00CF14D8, D_00CF14DC, D_00CF16F8);
    if (D_00CF0AD0 - D_00CF0AD4 <= 0) {
        return 1;
    }
    D_00CF1540 = D_00CF0AD0 - D_00CF0AD4;
    D_00CF1544 = (P_00CF14DC *)func_0065F871(D_00CF1540 * 0x105c, AD_DATA_FILE, 0x974);
    D_00CF0AB0 = (s16 *)func_0065F871(D_00CF1540 * 4, AD_DATA_FILE, 0x975);
    if (D_00CF0AD4) {
        clut_base_page += clut_last + 1;
        blend_clut_from_page += blend_clut_end_page + 1;
        direct_low_page += direct_page_now + 1;
        blend_direct_base += blend_direct_last + 1;
        blend_clut_used = 0;
        blend_rgb_laid = 0;
        clut_so_far = 0;
        direct_count = 0;
    }
    D_00CF153C = 640;
    D_00CF153E = 480;
    D_00CF1538 = D_00CF1500;
    D_00CF153A = D_00CF1502;
    D_00CF154A = blend_clut_from_page + blend_clut_end_page;
    D_00CF154E = blend_direct_base + blend_direct_last;
    for (index = D_00CF0AD4; index < D_00CF0AD0; index++) {
        LAYER3[index - D_00CF0AD4].x = LARGE_TILES[index].x;
        LAYER3[index - D_00CF0AD4].y = LARGE_TILES[index].y;
        func_006499DA(LARGE_TILES[index].palette, (s16 *)&LAYER3[index - D_00CF0AD4].palette);
        if (index >= TILE_RUNS[run].tile_count + TILE_RUNS[run].first_tile) {
            run++;
        }
        func_0064996A(TILE_RUNS[run].texture, &tile_mode, &page_x, &vram_y, &blend);
        LAYER3[index - D_00CF0AD4].mode = tile_mode;
        LAYER3[index - D_00CF0AD4].blend = blend;
        if (blend == 2) {
            LAYER3[index - D_00CF0AD4].blend = 0;
            LAYER3[index - D_00CF0AD4].palette = D_00CF16F8 + 1;
        }
        if (vram_y == 256) {
            switch (tile_mode) {
            case 0:
                page_x = (page_x - 0x400 - D_00CF0BFC) * 4;
                break;
            case 1:
                page_x = (page_x - 0x400 - D_00CF0BFC) * 2;
                break;
            case 2:
                page_x = page_x - 0x400 - D_00CF0BFC;
            }
            is_second = 1;
            image_top = vram_y - D_00CF0BFE;
        } else {
            switch (tile_mode) {
            case 0:
                page_x = (page_x - D_00CF0BCC) * 4;
                break;
            case 1:
                page_x = (page_x - D_00CF0BCC) * 2;
                break;
            case 2:
                page_x = page_x - D_00CF0BCC;
            }
            image_top = vram_y - D_00CF0BCE;
            is_second = 0;
        }
        LAYER3[index - D_00CF0AD4].param = TILE_ATTR[index + D_00CF0ACC].flags & 0x3f;
        LAYER3[index - D_00CF0AD4].state = TILE_ATTR[index + D_00CF0ACC].state;
        LAYER3[index - D_00CF0AD4].shown = 1;
        if (!(TILE_ATTR[index + D_00CF0ACC].flags & 0x80)) {
            LAYER3[index - D_00CF0AD4].blended = 0;
        } else {
            LAYER3[index - D_00CF0AD4].blended = 1;
        }
        LAYER3[index - D_00CF0AD4].width = 32;
        LAYER3[index - D_00CF0AD4].height = 32;
        if (tile_mode) {
            SetRect((int)&source_area, page_x + LARGE_TILES[index].u, image_top + LARGE_TILES[index].v, page_x + LARGE_TILES[index].u + 32, image_top + LARGE_TILES[index].v + 32);
        } else {
            SetRect((int)&source_area, (page_x + LARGE_TILES[index].u) / 2, image_top + LARGE_TILES[index].v, (page_x + LARGE_TILES[index].u) / 2 + 16, image_top + LARGE_TILES[index].v + 32);
        }
        LAYER3[index - D_00CF0AD4].layer = 0;
        if (tile_mode != 2) {
            if (!LAYER3[index - D_00CF0AD4].blended) {
                page = clut_so_far / 64;
                if (page != clut_last) {
                    clut_last = page;
                }
                line = (clut_so_far - page * 64) / 8;
                dest_y = line * 32;
                tile_u = (clut_so_far - page * 64 - line * 8) % 8 * 32;
                LAYER3[index - D_00CF0AD4].u = tile_u;
                LAYER3[index - D_00CF0AD4].v = dest_y;
                LAYER3[index - D_00CF0AD4].tex_u = (float)tile_u / 256.0f;
                LAYER3[index - D_00CF0AD4].tex_v = (float)dest_y / 256.0f;
                page += clut_base_page;
                LAYER3[index - D_00CF0AD4].page = page;
                clut_so_far++;
            } else {
                page = blend_clut_used / 64;
                if (page != blend_clut_end_page) {
                    blend_clut_end_page = page;
                }
                line = (blend_clut_used - page * 64) / 8;
                dest_y = line * 32;
                tile_u = (blend_clut_used - page * 64 - line * 8) % 8 * 32;
                LAYER3[index - D_00CF0AD4].blend_u = tile_u;
                LAYER3[index - D_00CF0AD4].blend_v = dest_y;
                LAYER3[index - D_00CF0AD4].tex_u = (float)tile_u / 256.0f;
                LAYER3[index - D_00CF0AD4].tex_v = (float)dest_y / 256.0f;
                page += blend_clut_from_page;
                LAYER3[index - D_00CF0AD4].blend_page = page;
                blend_clut_used++;
            }
        } else if (!LAYER3[index - D_00CF0AD4].blended) {
            page = direct_count / 64;
            if (page != direct_page_now) {
                direct_page_now = page;
            }
            line = (direct_count - page * 64) / 8;
            dest_y = line * 32;
            tile_u = (unused_count - page * 64 - line * 8) % 8 * 32;
            LAYER3[index - D_00CF0AD4].u = tile_u;
            LAYER3[index - D_00CF0AD4].v = dest_y;
            LAYER3[index - D_00CF0AD4].tex_u = (float)tile_u / 256.0f;
            LAYER3[index - D_00CF0AD4].tex_v = (float)dest_y / 256.0f;
            page += direct_low_page;
            LAYER3[index - D_00CF0AD4].page = page;
            direct_count++;
        } else {
            page = blend_rgb_laid / 64;
            if (page != blend_direct_last) {
                blend_direct_last = page;
            }
            line = (blend_rgb_laid - page * 64) / 8;
            dest_y = line * 32;
            tile_u = (blend_rgb_laid - page * 64 - line * 8) % 8 * 32;
            LAYER3[index - D_00CF0AD4].blend_u = tile_u;
            LAYER3[index - D_00CF0AD4].blend_v = dest_y;
            LAYER3[index - D_00CF0AD4].tex_u = (float)tile_u / 256.0f;
            LAYER3[index - D_00CF0AD4].tex_v = (float)dest_y / 256.0f;
            page += blend_direct_base;
            LAYER3[index - D_00CF0AD4].blend_page = page;
            blend_rgb_laid++;
        }
        PAGE(page)->used = 1;
        PAGE(page)->big_tiles = 1;
        idle_b = 0;
        page_pixels16 = (s16 *)PAGE(page)->pixels;
        if (tile_mode) {
            for (y = dest_y; y < dest_y + 32; y++) {
                if (!is_second) {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 32 && in_col < (source_area.right < D_00CF0BD0 ? source_area.right : D_00CF0BD0); to_col++, in_col++) {
                        if (tile_mode == 1) {
                            if (blend != 2) {
                                PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col], LAYER3[index - D_00CF0AD4].palette);
                            } else {
                                PAGE(page)->pixels[y * 256 + to_col] = 1;
                            }
                        } else if (blend != 2) {
                            page_pixels16[y * 256 + to_col] = func_00646BB0(source16[(source_area.top + y - dest_y) * D_00CF0BD0 / 2 + in_col], 2);
                        } else {
                            page_pixels16[y * 256 + to_col] = func_00646D22(source16[(source_area.top + y - dest_y) * D_00CF0BD0 / 2 + in_col], 2);
                        }
                    }
                } else {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 32 && in_col < (source_area.right < D_00CF0C00 ? source_area.right : D_00CF0C00); to_col++, in_col++) {
                        if (tile_mode == 1) {
                            if (blend != 2) {
                                PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col], LAYER3[index - D_00CF0AD4].palette);
                            } else {
                                PAGE(page)->pixels[y * 256 + to_col] = 1;
                            }
                        } else if (other16) {
                            if (blend != 2) {
                                page_pixels16[y * 256 + to_col] = func_00646BB0(other16[(source_area.top + y - dest_y) * D_00CF0C00 / 2 + in_col], 2);
                            } else {
                                page_pixels16[y * 256 + to_col] = func_00646D22(other16[(source_area.top + y - dest_y) * D_00CF0C00 / 2 + in_col], 2);
                            }
                        }
                    }
                }
            }
        } else {
            for (y = dest_y; y < dest_y + 32; y++) {
                if (!is_second) {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 32 && in_col < source_area.right; in_col++) {
                        PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col] & 0xf, LAYER3[index - D_00CF0AD4].palette);
                        PAGE(page)->pixels[y * 256 + to_col + 1] = func_00623ADA((first_bytes[(source_area.top + y - dest_y) * D_00CF0BD0 + in_col] & 0xf0) >> 4, LAYER3[index - D_00CF0AD4].palette);
                        to_col += 2;
                    }
                } else {
                    to_col = tile_u;
                    for (in_col = source_area.left; to_col < tile_u + 32 && in_col < source_area.right; in_col++) {
                        PAGE(page)->pixels[y * 256 + to_col] = func_00623ADA(upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col] & 0xf, LAYER3[index - D_00CF0AD4].palette);
                        PAGE(page)->pixels[y * 256 + to_col + 1] = func_00623ADA((upper8[(source_area.top + y - dest_y) * D_00CF0C00 + in_col] & 0xf0) >> 4, LAYER3[index - D_00CF0AD4].palette);
                        to_col += 2;
                    }
                }
            }
        }
    }
    D_00CF154C = blend_clut_end_page + blend_clut_from_page + 1;
    D_00CF1550 = blend_direct_last + blend_direct_base + 1;
    D_00CF1554 = 1;
    func_00623A2A((int *)D_00CF0AB0, D_00CF1540, D_00CF1544, D_00CF16F8);
    return 1;
}
