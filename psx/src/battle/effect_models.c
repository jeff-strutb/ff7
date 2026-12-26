/* Drawing a model of an effect or of the stage: one call takes a whole model with its fade, its mirror and the place
 * of its pictures. */
#include "battle_actions.h"
#include "gte.h"
#include "gte_registers.h"

/* ModelDrawRequest.flags */
#define DRAW_MIRROR_X 0x001
#define DRAW_MIRROR_Y 0x002
#define DRAW_MIRROR_Z 0x004
#define DRAW_HALF_CLEAR 0x008
#define DRAW_NO_FAR_COLOUR 0x010
#define DRAW_BOTH_SIDES 0x020
#define DRAW_FACE_PAGES 0x040           /* each face names its own texture page */
#define DRAW_FACE_SHADES 0x080          /* each face has its own light */
#define DRAW_FACE_HALF_CLEAR 0x100      /* each face says if it is half clear */

#define PAGE_BITS 0x19F
#define CANNOT_BE_SHOWN 0x60000         /* a corner behind the camera or far out of the picture */
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 166               /* the battle's picture ends above the menu */

/* The model's four lists follow each other. Corners are distances from the start of the points. */
typedef struct {
    s16 a, b, c;                        /* 0x0 */
    s16 look;                           /* 0x6  its light, and in the upper byte its page or its half clear bit */
    s32 textureA;                       /* 0x8  a place in the page and the palette */
    s16 textureB, textureC;             /* 0xC */
} TexturedTriangle;                     /* 0x10 bytes */

typedef struct {
    s16 a, b, c, d;                     /* 0x00 */
    s32 textureA;                       /* 0x08 */
    s16 textureB, textureC, textureD;   /* 0x0C */
    s16 look;                           /* 0x12 */
} TexturedQuad;                         /* 0x14 bytes */

typedef struct {
    s16 a, b, c, unk6;                  /* 0x00 */
    u32 colourA, colourB, colourC;      /* 0x08 */
} ShadedTriangle;                       /* 0x14 bytes */

typedef struct {
    s16 a, b, c, d;                     /* 0x00 */
    u32 colourA, colourB, colourC, colourD; /* 0x08 */
} ShadedQuad;                           /* 0x18 bytes */

#define POINT(offset) ((SVECTOR *)(points + (offset)))

/* Puts a packet of so many words in the drawing list at the depth just worked out. */
#define LINK_PACKET(packet, words) \
    gte_mfc2(depth, 7); \
    entry = order + (depth >> depthShift); \
    (packet)->tag = (*entry & 0xFFFFFF) | ((words) << 24); \
    *entry = (u32)(packet) & 0xFFFFFF;

extern u16 model_faces_read;
extern u16 model_faces_drawn;

s32 TriangleIsOffScreen(s32 a, s32 b, s32 c);
s32 QuadIsOffScreen(s32 a, s32 b, s32 c, s32 d);
void MirrorModelX(void);
void MirrorModelY(void);
void MirrorModelZ(void);

/*
 * @routine battle 800D29D4 DrawEffectModel
 * WHAT IT DOES: Draws a model: its textured triangles and quads, then its shaded ones.
 * HOW: The caller has set the camera. The faces that look away, that lie outside the picture or that a corner makes
 *      impossible are left out; a mirrored model turns the test for looking away round. With a fade, colours go to
 *      the far colour. Each face goes into the drawing list by its depth. Two counters keep how many faces were read
 *      and drawn, a quad for two. A quad whose own light fades takes its upper colour bits from the wrong value,
 *      which is always 0. The original is written in assembly.
 * Entry: the request, the drawing list, how fine its depths are, the free memory for packets.
 * Exit: the memory behind the packets it made.
 */
void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet)
{
    s32 flags;
    s32 scroll;
    u32 fade;
    s32 page;
    s32 palette;
    s32 depthShift;
    u8 *points;
    u8 *list;
    s32 mirrored;
    s32 count;
    s32 read;
    s32 drawn;
    s32 problems;
    s32 side;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 depth;
    u32 *entry;
    u32 colour;
    u32 halfClear;
    u32 share;

    read = model_faces_read;
    drawn = model_faces_drawn;
    flags = request->flags;
    scroll = (u16)request->textureScroll;
    fade = (u16)request->fade;
    page = request->texturePage;
    palette = request->palette;
    if (!(flags & DRAW_FACE_SHADES)) {
        fade |= fade << 8 | fade << 16;
    }
    palette <<= 16;
    depthShift = 14 - shift;
    points = (u8 *)(request->model + 1);
    list = points + *request->model;
    fade |= (flags & DRAW_HALF_CLEAR) << 22;
    mirrored = 0;
    if (flags & DRAW_MIRROR_X) {
        mirrored ^= -1;
        MirrorModelX();
    }
    if (flags & DRAW_MIRROR_Y) {
        mirrored ^= -1;
        MirrorModelY();
    }
    if (flags & DRAW_MIRROR_Z) {
        mirrored ^= -1;
        MirrorModelZ();
    }
    if (!(flags & DRAW_FACE_PAGES)) {
        page += ((s16 *)list)[1] & PAGE_BITS;
    }

    count = *(s16 *)list;
    list += 4;
    read += count;
    for (; count != 0; count--) {
        TexturedTriangle *face = (TexturedTriangle *)list;
        POLY_FT3 *triangle = packet;

        list += sizeof(TexturedTriangle);
        gte_ldv3(POINT(face->a), POINT(face->b), POINT(face->c));
        gte_rtpt();
        gte_cfc2(problems, 31);
        gte_nclip();
        if (problems & CANNOT_BE_SHOWN) {
            continue;
        }
        if (!(flags & DRAW_BOTH_SIDES)) {
            gte_mfc2(side, 24);
            if (side == 0 || (side ^ mirrored) < 0) {
                continue;
            }
        }
        gte_mfc2(a, 12);
        gte_mfc2(b, 13);
        gte_mfc2(c, 14);
        if (TriangleIsOffScreen(a, b, c)) {
            continue;
        }
        *(s32 *)&triangle->x0 = a;
        *(s32 *)&triangle->x1 = b;
        *(s32 *)&triangle->x2 = c;
        gte_avsz3();
        LINK_PACKET(triangle, 7);
        *(s32 *)&triangle->u0 = face->textureA + palette + scroll;
        *(s16 *)&triangle->u1 = face->textureB + scroll;
        *(s16 *)&triangle->u2 = face->textureC + scroll;
        halfClear = 0;
        if (flags & DRAW_FACE_PAGES) {
            triangle->tpage = ((u32)face->look >> 8 & PAGE_BITS) + page;
        } else {
            triangle->tpage = page;
            if (flags & DRAW_FACE_HALF_CLEAR) {
                halfClear = (face->look & 0xFF00) << 16;
            }
        }
        if (flags & DRAW_FACE_SHADES) {
            share = face->look & 0xFF;
            colour = (fade & 0xFF000000) | 0x24000000 | share | share << 8 | share << 16;
            share = fade & 0xFFFF;
            if (!(flags & DRAW_NO_FAR_COLOUR) && share != 0) {
                gte_mtc2(share, 8);
                gte_mtc2(colour, 6);
                gte_dpcs();
                gte_mfc2(colour, 22);
                colour |= fade >> 16 << 16;
            }
        } else {
            colour = 0x24000000 | fade;
        }
        *(u32 *)&triangle->r0 = colour | halfClear;
        packet = triangle + 1;
        drawn++;
    }

    count = *(s32 *)list;
    list += 4;
    read += count * 2;
    for (; count != 0; count--) {
        TexturedQuad *face = (TexturedQuad *)list;
        POLY_FT4 *quad = packet;

        list += sizeof(TexturedQuad);
        gte_ldv3(POINT(face->a), POINT(face->b), POINT(face->c));
        gte_rtpt();
        gte_cfc2(problems, 31);
        gte_nclip();
        if (problems & CANNOT_BE_SHOWN) {
            continue;
        }
        if (!(flags & DRAW_BOTH_SIDES)) {
            gte_mfc2(side, 24);
            if (side != 0 && (side ^ mirrored) < 0) {
                continue;
            }
        }
        gte_mfc2(a, 12);
        gte_mfc2(b, 13);
        gte_ldv0(POINT(face->d));
        gte_mfc2(c, 14);
        gte_rtps();
        gte_mfc2(d, 14);
        if (QuadIsOffScreen(a, b, c, d)) {
            continue;
        }
        *(s32 *)&quad->x0 = a;
        *(s32 *)&quad->x1 = b;
        *(s32 *)&quad->x2 = c;
        *(s32 *)&quad->x3 = d;
        gte_avsz4();
        LINK_PACKET(quad, 9);
        *(s32 *)&quad->u0 = face->textureA + palette + scroll;
        *(s16 *)&quad->u1 = face->textureB + scroll;
        *(s16 *)&quad->u2 = face->textureC + scroll;
        *(s16 *)&quad->u3 = face->textureD + scroll;
        halfClear = 0;
        if (flags & DRAW_FACE_PAGES) {
            quad->tpage = ((u32)face->look >> 8 & PAGE_BITS) + page;
        } else {
            quad->tpage = page;
            if (flags & DRAW_FACE_HALF_CLEAR) {
                halfClear = (face->look & 0xFF00) << 16;
            }
        }
        if (flags & DRAW_FACE_SHADES) {
            share = face->look & 0xFF;
            colour = (fade & 0xFF000000) | 0x2C000000 | share | share << 8 | share << 16;
            share = fade & 0xFFFF;
            if (!(flags & DRAW_NO_FAR_COLOUR) && share != 0) {
                gte_mtc2(share, 8);
                gte_mtc2(colour, 6);
                gte_dpcs();
                gte_mfc2(colour, 22);
                colour |= (u32)scroll >> 16 << 16;
            }
        } else {
            colour = 0x2C000000 | fade;
        }
        *(u32 *)&quad->r0 = colour | halfClear;
        packet = quad + 1;
        drawn += 2;
    }

    count = *(s16 *)list;
    list += 4;
    read += count;
    for (; count != 0; count--) {
        ShadedTriangle *face = (ShadedTriangle *)list;
        POLY_G3 *triangle = packet;

        list += sizeof(ShadedTriangle);
        gte_ldv3(POINT(face->a), POINT(face->b), POINT(face->c));
        gte_rtpt();
        gte_cfc2(problems, 31);
        gte_nclip();
        if (problems & CANNOT_BE_SHOWN) {
            continue;
        }
        if (!(flags & DRAW_BOTH_SIDES)) {
            gte_mfc2(side, 24);
            if (side == 0 || (side ^ mirrored) < 0) {
                continue;
            }
        }
        gte_mfc2(a, 12);
        gte_mfc2(b, 13);
        gte_mfc2(c, 14);
        if (TriangleIsOffScreen(a, b, c)) {
            continue;
        }
        *(s32 *)&triangle->x0 = a;
        *(s32 *)&triangle->x1 = b;
        *(s32 *)&triangle->x2 = c;
        gte_avsz3();
        LINK_PACKET(triangle, 6);
        share = fade & 0xFFFF;
        if (share != 0) {
            colour = face->colourA;
            gte_lwc2(21, &face->colourB);
            gte_lwc2(20, &face->colourC);
            gte_mtc2(colour, 22);
            gte_mtc2(colour, 6);
            gte_mtc2(share, 8);
            gte_dpct();
            gte_mfc2(colour, 22);
            gte_swc2(20, &triangle->r2);
            gte_swc2(21, &triangle->r1);
            *(u32 *)&triangle->r0 = colour | fade >> 16 << 16;
        } else {
            *(u32 *)&triangle->r0 = face->colourA | fade;
            *(u32 *)&triangle->r1 = face->colourB;
            *(u32 *)&triangle->r2 = face->colourC;
        }
        packet = triangle + 1;
        drawn++;
    }

    count = *(s32 *)list;
    list += 4;
    read += count * 2;
    for (; count != 0; count--) {
        ShadedQuad *face = (ShadedQuad *)list;
        POLY_G4 *quad = packet;

        list += sizeof(ShadedQuad);
        gte_ldv3(POINT(face->a), POINT(face->b), POINT(face->c));
        gte_rtpt();
        gte_cfc2(problems, 31);
        gte_nclip();
        if (problems & CANNOT_BE_SHOWN) {
            continue;
        }
        if (!(flags & DRAW_BOTH_SIDES)) {
            gte_mfc2(side, 24);
            if (side != 0 && (side ^ mirrored) < 0) {
                continue;
            }
        }
        gte_mfc2(a, 12);
        gte_mfc2(b, 13);
        gte_ldv0(POINT(face->d));
        gte_mfc2(c, 14);
        gte_rtps();
        gte_mfc2(d, 14);
        if (QuadIsOffScreen(a, b, c, d)) {
            continue;
        }
        *(s32 *)&quad->x0 = a;
        *(s32 *)&quad->x1 = b;
        *(s32 *)&quad->x2 = c;
        *(s32 *)&quad->x3 = d;
        gte_avsz4();
        LINK_PACKET(quad, 8);
        share = fade & 0xFFFF;
        if (share != 0) {
            colour = face->colourA;
            gte_lwc2(21, &face->colourB);
            gte_lwc2(20, &face->colourC);
            gte_mtc2(colour, 22);
            gte_mtc2(colour, 6);
            gte_mtc2(share, 8);
            gte_dpct();
            gte_mfc2(colour, 22);
            gte_swc2(20, &quad->r2);
            gte_swc2(21, &quad->r1);
            *(u32 *)&quad->r0 = colour | fade >> 16 << 16;
            gte_lwc2(6, &face->colourD);
            gte_mtc2(share, 8);
            gte_dpcs();
            gte_swc2(22, &quad->r3);
        } else {
            *(u32 *)&quad->r0 = face->colourA | fade;
            *(u32 *)&quad->r1 = face->colourB;
            *(u32 *)&quad->r2 = face->colourC;
            *(u32 *)&quad->r3 = face->colourD;
        }
        packet = quad + 1;
        drawn += 2;
    }

    model_faces_read = read;
    model_faces_drawn = drawn;
    return packet;
}

/*
 * @routine battle 800D32B4 TriangleIsOffScreen
 * WHAT IT DOES: Tells whether a triangle lies outside the battle's picture.
 * HOW: It does when all corners are past the same edge. A corner has x in its lower half and y in the upper one. The
 *      original is written in assembly: it goes back to its caller, or straight on to the next face.
 * Entry: the corners on the screen. Exit: 1 when nothing of it can be seen.
 */
s32 TriangleIsOffScreen(s32 a, s32 b, s32 c)
{
    if ((s16)a >= 0) {
        if ((s16)a >= SCREEN_WIDTH && (s16)b >= SCREEN_WIDTH && (s16)c >= SCREEN_WIDTH) {
            return 1;
        }
    } else if ((s16)b < 0 && (s16)c < 0) {
        return 1;
    }
    if (a >= 0) {
        if (a >= SCREEN_HEIGHT << 16 && b >= SCREEN_HEIGHT << 16 && c >= SCREEN_HEIGHT << 16) {
            return 1;
        }
    } else if (b < 0 && c < 0) {
        return 1;
    }
    return 0;
}

/*
 * @routine battle 800D3354 QuadIsOffScreen
 * WHAT IT DOES: Tells whether a quad lies outside the battle's picture.
 * HOW: As TriangleIsOffScreen, with a fourth corner. The original is written in assembly.
 * Entry: the corners on the screen. Exit: 1 when nothing of it can be seen.
 */
s32 QuadIsOffScreen(s32 a, s32 b, s32 c, s32 d)
{
    if ((s16)a >= 0) {
        if ((s16)a >= SCREEN_WIDTH && (s16)b >= SCREEN_WIDTH && (s16)c >= SCREEN_WIDTH && (s16)d >= SCREEN_WIDTH) {
            return 1;
        }
    } else if ((s16)b < 0 && (s16)c < 0 && (s16)d < 0) {
        return 1;
    }
    if (a >= 0) {
        if (a >= SCREEN_HEIGHT << 16 && b >= SCREEN_HEIGHT << 16 && c >= SCREEN_HEIGHT << 16
            && d >= SCREEN_HEIGHT << 16) {
            return 1;
        }
    } else if (b < 0 && c < 0 && d < 0) {
        return 1;
    }
    return 0;
}

/*
 * @routine battle 800D3418 MirrorModelX
 * WHAT IT DOES: Mirrors the model that is drawn from left to right.
 * HOW: Changes the sign of the first column of the turn that the geometry processor holds. Two values share a
 *      register, so a lower half that is 0 is left alone, or it would spill into the upper one. The original is
 *      written in assembly.
 * Entry: nothing. Exit: nothing.
 */
void MirrorModelX(void)
{
    s32 pair;

    gte_cfc2(pair, 0);
    if (pair & 0xFFFF) {
        gte_ctc2((pair ^ 0xFFFF) + 1, 0);
    }
    gte_cfc2(pair, 1);
    gte_ctc2((pair ^ 0xFFFF0000) + 0x10000, 1);
    gte_cfc2(pair, 3);
    if (pair & 0xFFFF) {
        gte_ctc2((pair ^ 0xFFFF) + 1, 3);
    }
}

/*
 * @routine battle 800D3474 MirrorModelY
 * WHAT IT DOES: Mirrors the model that is drawn upside down.
 * HOW: As MirrorModelX, for the second column. The original is written in assembly.
 * Entry: nothing. Exit: nothing.
 */
void MirrorModelY(void)
{
    s32 pair;

    gte_cfc2(pair, 0);
    gte_ctc2((pair ^ 0xFFFF0000) + 0x10000, 0);
    gte_cfc2(pair, 2);
    if (pair & 0xFFFF) {
        gte_ctc2((pair ^ 0xFFFF) + 1, 2);
    }
    gte_cfc2(pair, 3);
    gte_ctc2((pair ^ 0xFFFF0000) + 0x10000, 3);
}

/*
 * @routine battle 800D34C8 MirrorModelZ
 * WHAT IT DOES: Mirrors the model that is drawn from front to back.
 * HOW: As MirrorModelX, for the third column. The original is written in assembly.
 * Entry: nothing. Exit: nothing.
 */
void MirrorModelZ(void)
{
    s32 pair;

    gte_cfc2(pair, 1);
    if (pair & 0xFFFF) {
        gte_ctc2((pair ^ 0xFFFF) + 1, 1);
    }
    gte_cfc2(pair, 2);
    gte_ctc2((pair ^ 0xFFFF0000) + 0x10000, 2);
    gte_cfc2(pair, 4);
    if (pair & 0xFFFF) {
        gte_ctc2((pair ^ 0xFFFF) + 1, 4);
    }
}

/*
 * @routine battle 800D3520 ModelMovePage
 * WHAT IT DOES: Gives a model another texture page.
 * HOW: Adds to the page that stands at the head of the model's first list of faces. The original is written in
 *      assembly.
 * Entry: the model, how much to add. Exit: nothing.
 */
void ModelMovePage(s32 *model, s32 pages)
{
    s32 offset;
    s16 *list;
    s32 page;

    offset = *model++;
    list = (s16 *)((u8 *)model + offset);
    page = list[1];
    list[1] = pages + page;
}
