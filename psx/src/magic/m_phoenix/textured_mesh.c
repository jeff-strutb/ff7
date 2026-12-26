/* Drawing a textured mesh. A mesh is the size of its points in bytes, the points, and lists of faces; this program's own routine
 * draws the first two lists, the triangles and the quads with textures. A face names its points by their distance in bytes from
 * the first one. */
#include "phoenix.h"
#include "phoenix_gte.h"

typedef struct {
    s16 points[3];              /* 00 */
    u8 shade;                   /* 06 */
    u8 unk07;                   /* 07 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} TexturedTriangle;

typedef struct {
    s16 points[4];              /* 00 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2, uv3;          /* 0C */
    u8 shade;                   /* 12 */
    u8 unk13;                   /* 13 */
} TexturedQuad;

/* The drawing commands, with colours and texture places as words. */
typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
} PsxTexturedTriangle;

typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
    u32 point3;
    u16 uv3, pad3;
} PsxTexturedQuad;

/* The face that is being drawn, by the list it is in. */
#define TEXTURED_TRIANGLE ((TexturedTriangle *)face)
#define TEXTURED_QUAD ((TexturedQuad *)face)

/*
 * @routine m_phoenix 801B122C DrawPhoenixTexturedMesh
 * WHAT IT DOES: Draws the textured faces of a mesh; here it is the ground of the stage, for the picture that is made of it.
 * HOW: Goes through the two lists. A face is left out when a corner lies too far out or when it shows its back, unless both
 *      sides are wanted. The depth of its middle gives its place in the order. A face with its own shade can be faded to the far
 *      colour. Without it a quad takes the low byte of the fade as its light, a triangle the colour that was worked out last.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
 *        packets. Exit: the place behind the last packet.
 */
void *DrawPhoenixTexturedMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet)
{
    s32 flag;
    s32 facing;
    s32 depth;
    u32 colour;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    u16 texturePage;
    PsxTexturedTriangle *triangle;
    PsxTexturedQuad *quad;

    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x19F);
    face += 2;
    triangle = packet;
    corner0 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[0]);
    corner1 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[1]);
    corner2 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[2]);
    for (i = 0; i < count; i++) {
        gte_LoadCorners(corner0, corner1, corner2);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TEXTURED_TRIANGLE[1].points[0]);
        corner1 = (SVECTOR *)(points + TEXTURED_TRIANGLE[1].points[1]);
        corner2 = (SVECTOR *)(points + TEXTURED_TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            if (request->flags & DRAW_BOTH_SIDES) {
                facing = 1;
            } else {
                gte_Facing();
                gte_StoreFacing(&facing);
            }
            if (facing > 0) {
                gte_AverageThree();
                triangle->tag = 0x07000000;
                gte_StoreAverageDepth(&depth);
                addPrim(&order[depth >> (14 - shift)], triangle);
                gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
                triangle->uv0 = TEXTURED_TRIANGLE->uv0;
                triangle->uv1 = TEXTURED_TRIANGLE->uv1;
                triangle->uv2 = TEXTURED_TRIANGLE->uv2;
                triangle->texturePage = texturePage;
                if (request->flags & DRAW_OWN_SHADE) {
                    colour = TEXTURED_TRIANGLE->shade;
                    colour = colour << 16 | 0x24000000 | colour << 8 | colour;
                    if (request->fade) {
                        gte_LoadColour(&colour);
                        gte_LoadFade(request->fade);
                        gte_FadeOne();
                        gte_StoreColour(&triangle->colour);
                        setcode(triangle, 0x24);
                    } else {
                        triangle->colour = colour;
                    }
                } else {
                    triangle->colour = colour << 16 | 0x24000000 | colour << 8 | colour;
                }
                triangle++;
            }
        }
        face += sizeof(TexturedTriangle);
    }
    count = *(s16 *)face;
    face += 4;
    quad = (PsxTexturedQuad *)triangle;
    corner0 = (SVECTOR *)(points + TEXTURED_QUAD->points[0]);
    corner1 = (SVECTOR *)(points + TEXTURED_QUAD->points[1]);
    corner2 = (SVECTOR *)(points + TEXTURED_QUAD->points[2]);
    for (i = 0; i < count; i++) {
        gte_LoadCorners(corner0, corner1, corner2);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[0]);
        corner1 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[1]);
        corner2 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            if (request->flags & DRAW_BOTH_SIDES) {
                facing = 1;
            } else {
                gte_Facing();
                gte_StoreFacing(&facing);
            }
            if (facing >= 0) {
                gte_StorePoints(&quad->point0, &quad->point1, &quad->point2);
                gte_LoadCorner(points + TEXTURED_QUAD->points[3]);
                gte_TransformOne();
                gte_StorePoint(&quad->point3);
                gte_AverageFour();
                gte_StoreAverageDepth(&depth);
                quad->tag = 0x09000000;
                addPrim(&order[depth >> (14 - shift)], quad);
                quad->uv0 = TEXTURED_QUAD->uv0;
                quad->uv1 = TEXTURED_QUAD->uv1;
                quad->uv2 = TEXTURED_QUAD->uv2;
                quad->uv3 = TEXTURED_QUAD->uv3;
                quad->texturePage = texturePage;
                if (request->flags & DRAW_OWN_SHADE) {
                    colour = TEXTURED_QUAD->shade;
                    colour = colour << 16 | 0x2C000000 | colour << 8 | colour;
                    if (request->fade) {
                        gte_LoadColour(&colour);
                        gte_LoadFade(request->fade);
                        gte_FadeOne();
                        gte_StoreColour(&quad->colour);
                        setcode(quad, 0x2C);
                    } else {
                        quad->colour = colour;
                    }
                } else {
                    colour = request->fade & 0xFF;
                    quad->colour = colour << 16 | 0x2C000000 | colour << 8 | colour;
                }
                quad++;
            }
        }
        face += sizeof(TexturedQuad);
    }
    return quad;
}
