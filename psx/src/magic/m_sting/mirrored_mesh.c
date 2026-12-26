/* The ground's mesh with its picture upside down, for the half of the ground that mirrors the other. */
/* @build new early */
#include "ruby_tentacle.h"
#include "mesh_faces.h"

/* Turns one corner's row in the texture round, counted from the other end of the picture. */
#define LAST_ROW 254
#define MIRROR_V(packet, v) (((POLY_FT4 *)(packet))->v = LAST_ROW - ((POLY_FT4 *)(packet))->v)

/*
 * @routine m_sting 801B0B40 DrawMirroredMesh
 * WHAT IT DOES: Draws an effect's mesh with its textures upside down.
 * HOW: Goes through the four lists. A face is left out when a corner lies too far out or when it shows its back, unless both
 *      sides are wanted. The depth of its middle gives its place in the order. A fade mixes the colours with the far
 *      colour; textured faces are faded only when they use their own shade. The rows of a texture are counted from the
 *      other end.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the
 *        packets. Exit: the place behind the last packet.
 */
void *DrawMirroredMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet)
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
    PsxShadedTriangle *shadedTriangle;
    PsxShadedQuad *shadedQuad;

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
                MIRROR_V(triangle, v0);
                MIRROR_V(triangle, v1);
                MIRROR_V(triangle, v2);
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
                if (request->flags & DRAW_HALF_CLEAR) {
                    setcode(triangle, getcode(triangle) | 2);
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
                MIRROR_V(quad, v0);
                MIRROR_V(quad, v1);
                MIRROR_V(quad, v2);
                MIRROR_V(quad, v3);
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
                if (request->flags & DRAW_HALF_CLEAR) {
                    setcode(quad, getcode(quad) | 2);
                }
                quad++;
            }
        }
        face += sizeof(TexturedQuad);
    }
    count = *(s16 *)face;
    face += 4;
    shadedTriangle = (PsxShadedTriangle *)quad;
    corner0 = (SVECTOR *)(points + SHADED_TRIANGLE->points[0]);
    corner1 = (SVECTOR *)(points + SHADED_TRIANGLE->points[1]);
    corner2 = (SVECTOR *)(points + SHADED_TRIANGLE->points[2]);
    for (i = 0; i < count; i++) {
        gte_LoadCorners(corner0, corner1, corner2);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + SHADED_TRIANGLE[1].points[0]);
        corner1 = (SVECTOR *)(points + SHADED_TRIANGLE[1].points[1]);
        corner2 = (SVECTOR *)(points + SHADED_TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            if (request->flags & DRAW_BOTH_SIDES) {
                facing = 1;
            } else {
                gte_Facing();
                gte_StoreFacing(&facing);
            }
            if (facing >= 0) {
                gte_AverageThree();
                shadedTriangle->tag = 0x06000000;
                gte_StoreAverageDepth(&depth);
                addPrim(&order[depth >> (14 - shift)], shadedTriangle);
                gte_StorePoints(&shadedTriangle->point0, &shadedTriangle->point1, &shadedTriangle->point2);
                if (request->fade) {
                    gte_LoadColours(&SHADED_TRIANGLE->colours[0], &SHADED_TRIANGLE->colours[1], &SHADED_TRIANGLE->colours[2]);
                    gte_LoadFade(request->fade);
                    gte_FadeThree();
                    gte_StoreColours(&shadedTriangle->colour0, &shadedTriangle->colour1, &shadedTriangle->colour2);
                } else {
                    shadedTriangle->colour0 = SHADED_TRIANGLE->colours[0];
                    shadedTriangle->colour1 = SHADED_TRIANGLE->colours[1];
                    shadedTriangle->colour2 = SHADED_TRIANGLE->colours[2];
                }
                if (request->flags & DRAW_HALF_CLEAR) {
                    setcode(shadedTriangle, getcode(shadedTriangle) | 2);
                }
                shadedTriangle++;
            }
        }
        face += sizeof(ShadedTriangle);
    }
    count = *(s16 *)face;
    face += 4;
    shadedQuad = (PsxShadedQuad *)shadedTriangle;
    corner0 = (SVECTOR *)(points + SHADED_QUAD->points[0]);
    corner1 = (SVECTOR *)(points + SHADED_QUAD->points[1]);
    corner2 = (SVECTOR *)(points + SHADED_QUAD->points[2]);
    for (i = 0; i < count; i++) {
        gte_LoadCorners(corner0, corner1, corner2);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + SHADED_QUAD[1].points[0]);
        corner1 = (SVECTOR *)(points + SHADED_QUAD[1].points[1]);
        corner2 = (SVECTOR *)(points + SHADED_QUAD[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            if (request->flags & DRAW_BOTH_SIDES) {
                facing = 1;
            } else {
                gte_Facing();
                gte_StoreFacing(&facing);
            }
            if (facing >= 0) {
                gte_StorePoints(&shadedQuad->point0, &shadedQuad->point1, &shadedQuad->point2);
                gte_LoadCorner(points + SHADED_QUAD->points[3]);
                gte_TransformOne();
                gte_StorePoint(&shadedQuad->point3);
                gte_AverageFour();
                gte_StoreAverageDepth(&depth);
                shadedQuad->tag = 0x08000000;
                addPrim(&order[depth >> (14 - shift)], shadedQuad);
                if (request->fade) {
                    gte_LoadColours(&SHADED_QUAD->colours[0], &SHADED_QUAD->colours[1], &SHADED_QUAD->colours[2]);
                    gte_LoadFade(request->fade);
                    gte_FadeThree();
                    gte_StoreColours(&shadedQuad->colour0, &shadedQuad->colour1, &shadedQuad->colour2);
                    gte_LoadColour(&SHADED_QUAD->colours[3]);
                    gte_LoadFade(request->fade);
                    gte_FadeOne();
                    gte_StoreColour(&shadedQuad->colour3);
                } else {
                    shadedQuad->colour0 = SHADED_QUAD->colours[0];
                    shadedQuad->colour1 = SHADED_QUAD->colours[1];
                    shadedQuad->colour2 = SHADED_QUAD->colours[2];
                    shadedQuad->colour3 = SHADED_QUAD->colours[3];
                }
                if (request->flags & DRAW_HALF_CLEAR) {
                    setcode(shadedQuad, getcode(shadedQuad) | 2);
                }
                shadedQuad++;
            }
        }
        face += sizeof(ShadedQuad);
    }
    return shadedQuad;
}
