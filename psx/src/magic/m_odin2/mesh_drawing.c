/* The two ways a mesh is drawn here that the battle's own routine has not: with another palette, and as a glow in front of the sword.
 * A mesh is the size of its points in bytes, the points, and four lists of faces: textured triangles, textured quads, shaded triangles and shaded
 * quads. Each list begins with its count. */
#include "sword.h"

/* The glow is drawn as if it lay nearer, so that the sword does not hide it. */
#define GLOW_NEARER 96
#define NEAREST_GLOW 64

/*
 * @routine m_odin2 801B114C DrawOdinSwordAfterimageModel
 * WHAT IT DOES: Draws one part of an actor's body from its mesh, with the palette and the place in the texture that are asked for.
 * HOW: Goes through the four lists. A face is left out when a corner lies too far out or when it shows its back, unless both sides are wanted.
 *      The depth of its middle gives its place in the order. The palette's row and the scroll are added to the texture places of the face. A fade
 *      mixes the colours with the far colour; textured faces are faded only when they use their own shade.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
 * Exit: the place behind the last packet.
 */
void *DrawOdinSwordAfterimageModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet)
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
    s32 texture;
    u16 texturePage;
    PsxTexturedTriangle *triangle;
    PsxTexturedQuad *quad;
    PsxShadedTriangle *shadedTriangle;
    PsxShadedQuad *shadedQuad;

    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    texture = (s16)request->palette << 16 | request->textureScroll;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage + (*(u16 *)face & 0x19F);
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
                triangle->uv0 = texture + TEXTURED_TRIANGLE->uv0;
                triangle->uv1 = TEXTURED_TRIANGLE->uv1 + texture;
                triangle->uv2 = TEXTURED_TRIANGLE->uv2 + texture;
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
                quad->uv0 = texture + TEXTURED_QUAD->uv0;
                quad->uv1 = TEXTURED_QUAD->uv1 + texture;
                quad->uv2 = TEXTURED_QUAD->uv2 + texture;
                quad->uv3 = TEXTURED_QUAD->uv3 + texture;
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

/*
 * @routine m_odin2 801B1C40 DrawOdinSwordGlow
 * WHAT IT DOES: Draws the glow round the summon's sword.
 * HOW: As the routine before, but only the two lists of shaded faces are drawn; the lists of textured ones have to be empty. Every face is drawn
 *      as if it lay 96 nearer, but not nearer than 64.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
 * Exit: the place behind the last packet.
 */
void *DrawOdinSwordGlow(ModelDrawRequest *request, u32 *order, s32 shift, void *packet)
{
    s32 flag;
    s32 facing;
    s32 depth;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;
    PsxShadedTriangle *shadedTriangle;
    PsxShadedQuad *shadedQuad;

    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    face += 8;
    count = *(s16 *)face;
    face += 4;
    shadedTriangle = packet;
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
                depth -= GLOW_NEARER;
                if (depth < NEAREST_GLOW) {
                    depth = NEAREST_GLOW;
                }
                addPrim(&order[depth >> (14 - shift)], shadedTriangle);
                gte_StorePoints(&shadedTriangle->point0, &shadedTriangle->point1, &shadedTriangle->point2);
                if (request->fade) {
                    gte_LoadColours(&SHADED_TRIANGLE->colours[0], &SHADED_TRIANGLE->colours[1], &SHADED_TRIANGLE->colours[2]);
                    gte_LoadFade(request->fade);
                    gte_FadeThree();
                    gte_StoreColours(&shadedTriangle->colour0, &shadedTriangle->colour1, &shadedTriangle->colour2);
                    setcode(shadedTriangle, 0x30);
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
                depth -= GLOW_NEARER;
                if (depth < NEAREST_GLOW) {
                    depth = NEAREST_GLOW;
                }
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
                    setcode(shadedQuad, 0x38);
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
