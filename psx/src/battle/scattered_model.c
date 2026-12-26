/* Drawing a model that flies apart: each of its faces is moved by a step of its own. */
#include "actor_effects.h"
#include "gte.h"
#include "gte_registers.h"

#define TOO_FAR_OUT 0x60000             /* the bits of the geometry processor's flag that spoil a face */
#define PAGE_BITS 0x19F

/* A model and what it is drawn with. The fade is the colour itself when the faces do not bring their shade. */
typedef struct {
    s32 *model;                         /* 0x00 */
    s32 flags;                          /* 0x04 */
    u16 textureScroll;                  /* 0x08 */
    u16 fade;                           /* 0x0A */
    u16 texturePage;                    /* 0x0C */
    u16 palette;                        /* 0x0E */
    SVECTOR *steps;                     /* 0x10  one for each face */
} ScatteredModelRequest;

typedef struct {
    s16 points[3];                      /* 0x0  their places in the model, in bytes */
    s16 look;                           /* 0x6  the shade, and above it the page or bits of the colour */
    s32 uv0;                            /* 0x8 */
    s16 uv1, uv2;                       /* 0xC */
} TexturedTriangle;                     /* 0x10 bytes */

typedef struct {
    s16 points[4];                      /* 0x00 */
    s32 uv0;                            /* 0x08 */
    s16 uv1, uv2, uv3;                  /* 0x0C */
    s16 look;                           /* 0x12 */
} TexturedQuad;                         /* 0x14 bytes */

/* A corner of a face, moved. Two halves are added at once. */
#define MOVE_CORNER(result, point, step) \
    ((s32 *)&(result))[0] = ((s32 *)(points + (point)))[0] + ((s32 *)(step))[0]; \
    ((s32 *)&(result))[1] = ((s32 *)(points + (point)))[1] + ((s32 *)(step))[1]

/* Hangs a packet into the list at the depth the geometry processor has worked out. */
#define LINK_AT_DEPTH(packet, words) \
    gte_mfc2(depth, 7); \
    entry = &order[depth >> depthShift]; \
    *(u32 *)(packet) = (*entry & 0xFFFFFF) | (words) << 24; \
    *entry = (u32)(packet) & 0xFFFFFF

/* These say whether every corner is off the same side of the picture. */
extern s32 ScatteredTriangleIsOffScreen(s32 a, s32 b, s32 c);
extern s32 ScatteredQuadIsOffScreen(s32 a, s32 b, s32 c, s32 d);

/*
 * @behaves battle 800D7D3C DrawScatteredModel
 * WHAT IT DOES: Draws the textured faces of a model that flies apart.
 * HOW: The caller has set the camera. Each face takes the next step and all its corners are moved by it. The rest is as
 *      for a whole model: faces that look away, that lie outside the picture or that a corner makes impossible are left
 *      out. A triangle seen from its edge is left out too, a quad is not. The faces' own shade can fade to the far
 *      colour. A quad that fades takes its upper colour bits from the place in the texture, where they are always 0.
 *      Shaded faces are not drawn. The original is written in assembly.
 * Entry: the request, the drawing list, how fine its depths are, the free memory for packets.
 * Exit: the memory behind the packets it made.
 */
void *DrawScatteredModel(ScatteredModelRequest *request, u32 *order, s32 shift, void *packet)
{
    s32 flags;
    s32 scroll;
    u32 fade;
    s32 page;
    s32 palette;
    s32 depthShift;
    SVECTOR *step;
    SVECTOR corners[3];
    u8 *points;
    u8 *list;
    s32 count;
    s32 problems;
    s32 side;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 depth;
    u32 *entry;
    u32 colour;
    u32 colourBits;
    u32 share;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;

    flags = request->flags;
    scroll = request->textureScroll;
    fade = request->fade;
    page = request->texturePage;
    palette = request->palette;
    step = request->steps;
    if (!(flags & DRAW_OWN_SHADE)) {
        fade |= fade << 8 | fade << 16;
    }
    palette <<= 16;
    depthShift = 14 - shift;
    points = (u8 *)(request->model + 1);
    list = points + *request->model;
    fade |= (flags & DRAW_HALF_CLEAR) << 22;
    if (!(flags & DRAW_OWN_PAGES)) {
        page += ((s16 *)list)[1] & PAGE_BITS;
    }

    count = *(s16 *)list;
    list += 4;
    for (; count != 0; count--) {
        TexturedTriangle *face = (TexturedTriangle *)list;
        PsxTexturedTriangle *triangle = packet;

        MOVE_CORNER(corners[0], face->points[0], step);
        MOVE_CORNER(corners[1], face->points[1], step);
        MOVE_CORNER(corners[2], face->points[2], step);
        step++;
        list += sizeof(TexturedTriangle);
        gte_ldv3c(corners);
        gte_rtpt();
        gte_cfc2(problems, 31);
        gte_nclip();
        if (problems & TOO_FAR_OUT) {
            continue;
        }
        if (!(flags & DRAW_BOTH_SIDES)) {
            gte_mfc2(side, 24);
            if (side <= 0) {
                continue;
            }
        }
        gte_mfc2(a, 12);
        gte_mfc2(b, 13);
        gte_mfc2(c, 14);
        if (ScatteredTriangleIsOffScreen(a, b, c)) {
            continue;
        }
        triangle->point0 = a;
        triangle->point1 = b;
        triangle->point2 = c;
        gte_avsz3();
        LINK_AT_DEPTH(triangle, 7);
        uv0 = face->uv0 + palette + scroll;
        uv1 = face->uv1 + scroll;
        uv2 = face->uv2 + scroll;
        if (flags & DRAW_FLIPPED) {
            uv0 ^= 0xFF00;
            uv1 ^= 0xFF00;
            uv2 ^= 0xFF00;
        }
        *(s32 *)&triangle->uv0 = uv0;
        triangle->uv1 = uv1;
        triangle->uv2 = uv2;
        colourBits = 0;
        if (flags & DRAW_OWN_PAGES) {
            triangle->texturePage = ((u32)face->look >> 8 & PAGE_BITS) + page;
        } else {
            triangle->texturePage = page;
            if (flags & DRAW_COLOUR_BITS) {
                colourBits = (face->look & 0xFF00) << 16;
            }
        }
        if (flags & DRAW_OWN_SHADE) {
            share = face->look & 0xFF;
            colour = (fade & 0xFF000000) | 0x24000000 | share | share << 8 | share << 16;
            share = fade & 0xFFFF;
            if (!(flags & DRAW_NO_FADE) && share != 0) {
                gte_mtc2(share, 8);
                gte_mtc2(colour, 6);
                gte_dpcs();
                gte_mfc2(colour, 22);
                colour |= fade >> 16 << 16;
            }
        } else {
            colour = 0x24000000 | fade;
        }
        triangle->colour = colour | colourBits;
        packet = triangle + 1;
    }

    count = *(s32 *)list;
    list += 4;
    for (; count != 0; count--) {
        TexturedQuad *face = (TexturedQuad *)list;
        PsxTexturedQuad *quad = packet;
        SVECTOR *quadStep = step;

        MOVE_CORNER(corners[0], face->points[0], quadStep);
        MOVE_CORNER(corners[1], face->points[1], quadStep);
        MOVE_CORNER(corners[2], face->points[2], quadStep);
        step++;
        list += sizeof(TexturedQuad);
        gte_ldv3c(corners);
        gte_rtpt();
        gte_cfc2(problems, 31);
        gte_nclip();
        if (problems & TOO_FAR_OUT) {
            continue;
        }
        if (!(flags & DRAW_BOTH_SIDES)) {
            gte_mfc2(side, 24);
            if (side < 0) {
                continue;
            }
        }
        MOVE_CORNER(corners[0], face->points[3], quadStep);
        gte_ldv0(corners);
        gte_mfc2(a, 12);
        gte_mfc2(b, 13);
        gte_mfc2(c, 14);
        gte_rtps();
        gte_mfc2(d, 14);
        if (ScatteredQuadIsOffScreen(a, b, c, d)) {
            continue;
        }
        quad->point0 = a;
        quad->point1 = b;
        quad->point2 = c;
        quad->point3 = d;
        gte_avsz4();
        LINK_AT_DEPTH(quad, 9);
        uv0 = face->uv0 + palette + scroll;
        uv1 = face->uv1 + scroll;
        uv2 = face->uv2 + scroll;
        uv3 = face->uv3 + scroll;
        if (flags & DRAW_FLIPPED) {
            uv0 ^= 0xFF00;
            uv1 ^= 0xFF00;
            uv2 ^= 0xFF00;
            uv3 ^= 0xFF00;
        }
        *(s32 *)&quad->uv0 = uv0;
        quad->uv1 = uv1;
        quad->uv2 = uv2;
        quad->uv3 = uv3;
        colourBits = 0;
        if (flags & DRAW_OWN_PAGES) {
            quad->texturePage = ((u32)face->look >> 8 & PAGE_BITS) + page;
        } else {
            quad->texturePage = page;
            if (flags & DRAW_COLOUR_BITS) {
                colourBits = (face->look & 0xFF00) << 16;
            }
        }
        if (flags & DRAW_OWN_SHADE) {
            share = face->look & 0xFF;
            colour = (fade & 0xFF000000) | 0x2C000000 | share | share << 8 | share << 16;
            share = fade & 0xFFFF;
            if (!(flags & DRAW_NO_FADE) && share != 0) {
                gte_mtc2(share, 8);
                gte_mtc2(colour, 6);
                gte_dpcs();
                gte_mfc2(colour, 22);
                colour |= (u32)scroll >> 16 << 16;
            }
        } else {
            colour = 0x2C000000 | fade;
        }
        quad->colour = colour | colourBits;
        packet = quad + 1;
    }
    return packet;
}
