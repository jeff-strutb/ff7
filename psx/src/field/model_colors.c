/* Lighting a model once when it is loaded: the lit colours take the place of those in its file. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

void ModelPartLightForGood(ModelPart *part, s32 again);

/* One colour with the light on its normal, back to where it came from. The normal's number stays. */
#define LIGHT_COLOR(from) \
    gte_ldv0(&normals[(from)->cd]); \
    gte_ldrgb(from); \
    gte_nccs(); \
    gte_strgb(lit); \
    (from)->r = lit->r; \
    (from)->g = lit->g; \
    (from)->b = lit->b

#define LIGHT_KIND_CORNERS(FACE, corners) \
    for (i = 0; i < count; i++, face += sizeof(FACE)) { \
        FACE *from = (FACE *)face; \
        \
        for (j = 0; j < corners; j++) { \
            LIGHT_COLOR(&from->color[j]); \
        } \
    }

#define LIGHT_KIND_FLAT(FACE) \
    for (i = 0; i < count; i++, face += sizeof(FACE)) { \
        LIGHT_COLOR(&((FACE *)face)->color); \
    }

/*
 * @routine field 800B1E40 ModelLightForGood
 * WHAT IT DOES: Lights a model with three lights for good.
 * HOW: Like effect 3, but the colours go into the model's data. While a drawing effect runs, the bones' matrices are
 *      without the view, which is the first of them, so that one is multiplied in.
 * Entry: the model, 31 bytes: the colour everywhere, the colours of three lights, nine shorts with their
 *        directions, not 0 to light it even when it is done. Exit: 1.
 */
s32 ModelLightForGood(Model *model, u8 *data)
{
    MATRIX lights;
    MATRIX *colors, *work, *seen;
    MATRIX *matrices;
    ModelPart *part;
    s32 again, red, green, blue;
    u32 i;

    part = (ModelPart *)(model->data + model->parts_at);
    matrices = model->matrices;
    red = data[0];
    green = data[1];
    blue = data[2];
    gte_SetBackColor(red, green, blue);
    colors = (MATRIX *)0x1F800200;
    SET_LIGHT_COLORS(colors, data, 3);
    gte_SetColorMatrix(colors);
    SET_LIGHT_DIRECTIONS(&lights, data, 12);
    again = data[30];
    for (i = 0; i < model->parts; i++) {
        if (part[i].on != 0) {
            seen = (MATRIX *)0x1F800220;
            if (model->effect != -1) {
                work = (MATRIX *)0x1F800240;
                gte_CompMatrix(matrices, &matrices[part[i].bone], seen);
                gte_CompMatrix(&lights, seen, work);
                gte_SetLightMatrix(work);
            } else {
                gte_CompMatrix(&lights, &matrices[part[i].bone], seen);
                gte_SetLightMatrix(seen);
            }
        }
        ModelPartLightForGood(&part[i], again);
    }
    return 1;
}

/*
 * @routine field 800B2598 ModelPartLightForGood
 * WHAT IT DOES: Lights the colours of one part of a model in its data.
 * HOW: Goes through its polygons kind by kind. Bit 1 of the part's first word says that it is done, so that no part
 *      is lit twice.
 * Entry: the part, not 0 to light it even when it is done; the lights are in the geometry processor. Exit: nothing.
 */
void ModelPartLightForGood(ModelPart *part, s32 again)
{
    SVECTOR *normals = model_normals;
    CVECTOR *lit = (CVECTOR *)0x1F800000;
    u8 *face;
    u32 counts, count;
    u32 i, j;

    if (!(*(u32 *)part->data & 2) || again) {
        face = part->data + part->faces_at;
        counts = *(u32 *)&part->quads_gt;
        count = COUNT_1(counts);
        LIGHT_KIND_CORNERS(FaceGT4, 4);
        count = COUNT_2(counts);
        LIGHT_KIND_CORNERS(FaceGT3, 3);
        count = COUNT_3(counts);
        LIGHT_KIND_FLAT(FaceFT4);
        count = COUNT_4(counts);
        LIGHT_KIND_FLAT(FaceFT3);
        counts = *(u32 *)&part->tris_f;
        count = COUNT_1(counts);
        LIGHT_KIND_FLAT(FaceF3);
        count = COUNT_2(counts);
        LIGHT_KIND_FLAT(FaceF4);
        count = COUNT_3(counts);
        LIGHT_KIND_CORNERS(FaceG3, 3);
        count = COUNT_4(counts);
        LIGHT_KIND_CORNERS(FaceG4, 4);
        *(u32 *)part->data |= 2;
    }
}
