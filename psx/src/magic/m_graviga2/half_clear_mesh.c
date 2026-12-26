/* Drawing the ball and the waves of the spell Demi3 on all enemies: a mesh whose shaded faces are half clear, each with a mixing mode of its own. */
#include "../m_graviga1/demi.h"
#include "../m_sting/mesh_faces.h"

/* A packet that changes how faces are drawn. */
typedef struct {
    u32 tag;
    u32 mode;
    u32 end;
} PsxDrawMode;

#define MODE_TAKES_AWAY 0xE1000240
#define MODE_ADDS 0xE1000220
#define HALF_CLEAR 0x02000000

/*
 * @routine m_graviga2 801B0020 DrawDemi3AllModel
 * WHAT IT DOES: Draws a mesh with half clear shaded faces.
 * HOW: Goes through the four lists of the mesh. A face is left out when a corner lies too far out or when it shows its back. Textured faces are
 *      drawn at half light. A shaded face stands between two packets: one that makes it take its colour away from the picture, and one that
 *      lets what follows add its own again. Its colours go to the far colour by the request's fade.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
 * Exit: the place behind the last packet.
 */
void *DrawDemi3AllModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet)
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
    u16 texturePage;
    PsxDrawMode *mode;
    PsxTexturedTriangle *triangle;
    PsxTexturedQuad *quad;
    PsxShadedTriangle *shadedTriangle;
    PsxShadedQuad *shadedQuad;

    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x1F);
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
        gte_Facing();
        if (!(flag & TOO_FAR_OUT)) {
            gte_StoreFacing(&facing);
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
                triangle->colour = 0x24808080;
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
        gte_Facing();
        if (!(flag & TOO_FAR_OUT)) {
            gte_StoreFacing(&facing);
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
                quad->colour = 0x2C808080;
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
        gte_Facing();
        if (!(flag & TOO_FAR_OUT)) {
            gte_StoreFacing(&facing);
            if (facing >= 0) {
                gte_AverageThree();
                gte_StoreAverageDepth(&depth);
                mode = (PsxDrawMode *)shadedTriangle;
                mode->tag = 0x02000000;
                mode->mode = MODE_TAKES_AWAY;
                mode->end = 0;
                shadedTriangle = (PsxShadedTriangle *)(mode + 1);
                addPrim(&order[depth >> (14 - shift)], mode);
                shadedTriangle->tag = 0x06000000;
                addPrim(mode, shadedTriangle);
                gte_StorePoints(&shadedTriangle->point0, &shadedTriangle->point1, &shadedTriangle->point2);
                if (request->fade > 0) {
                    gte_LoadColours(&SHADED_TRIANGLE->colours[0], &SHADED_TRIANGLE->colours[1], &SHADED_TRIANGLE->colours[2]);
                    gte_LoadFade(request->fade);
                    gte_FadeThree();
                    gte_StoreColours(&shadedTriangle->colour0, &shadedTriangle->colour1, &shadedTriangle->colour2);
                    setcode(shadedTriangle, 0x32);
                } else {
                    shadedTriangle->colour0 = SHADED_TRIANGLE->colours[0] | HALF_CLEAR;
                    shadedTriangle->colour1 = SHADED_TRIANGLE->colours[1];
                    shadedTriangle->colour2 = SHADED_TRIANGLE->colours[2];
                }
                mode = (PsxDrawMode *)(shadedTriangle + 1);
                mode->tag = 0x02000000;
                mode->mode = MODE_ADDS;
                mode->end = 0;
                addPrim(shadedTriangle, mode);
                shadedTriangle = (PsxShadedTriangle *)(mode + 1);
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
        gte_Facing();
        if (!(flag & TOO_FAR_OUT)) {
            gte_StoreFacing(&facing);
            if (facing >= 0) {
                mode = (PsxDrawMode *)shadedQuad;
                mode->tag = 0x02000000;
                mode->mode = MODE_TAKES_AWAY;
                mode->end = 0;
                shadedQuad = (PsxShadedQuad *)(mode + 1);
                gte_StorePoints(&shadedQuad->point0, &shadedQuad->point1, &shadedQuad->point2);
                gte_LoadCorner(points + SHADED_QUAD->points[3]);
                gte_TransformOne();
                gte_StorePoint(&shadedQuad->point3);
                gte_AverageFour();
                gte_StoreAverageDepth(&depth);
                shadedQuad->tag = 0x08000000;
                addPrim(&order[depth >> (14 - shift)], mode);
                addPrim(mode, shadedQuad);
                if (request->fade > 0) {
                    gte_LoadColours(&SHADED_QUAD->colours[0], &SHADED_QUAD->colours[1], &SHADED_QUAD->colours[2]);
                    gte_LoadFade(request->fade);
                    gte_FadeThree();
                    gte_StoreColours(&shadedQuad->colour0, &shadedQuad->colour1, &shadedQuad->colour2);
                    gte_LoadColour(&SHADED_QUAD->colours[3]);
                    gte_LoadFade(request->fade);
                    gte_FadeOne();
                    gte_StoreColour(&shadedQuad->colour3);
                    setcode(shadedQuad, 0x3A);
                } else {
                    shadedQuad->colour0 = SHADED_QUAD->colours[0] | HALF_CLEAR;
                    shadedQuad->colour1 = SHADED_QUAD->colours[1];
                    shadedQuad->colour2 = SHADED_QUAD->colours[2];
                    shadedQuad->colour3 = SHADED_QUAD->colours[3];
                }
                mode = (PsxDrawMode *)(shadedQuad + 1);
                mode->tag = 0x02000000;
                mode->mode = MODE_ADDS;
                mode->end = 0;
                addPrim(shadedQuad, mode);
                shadedQuad = (PsxShadedQuad *)(mode + 1);
            }
        }
        face += sizeof(ShadedQuad);
    }
    return shadedQuad;
}
