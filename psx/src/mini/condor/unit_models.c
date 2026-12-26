/* The models of the units: a unit's pose is copied from the model file into the faces that are drawn. */
#include "fort_play.h"

/* The model file. Its first words are the places of the lists of poses, one for each kind of unit. */
#define FORT_MODEL_FILE ((s16 *)0x801B0000)

#define SET_POINT(p, from) (p)->vx = (from)->x, (p)->vy = (from)->y, (p)->vz = (from)->z

#define MARKER_RED 64
#define TINTED 0x8000

/*
 * @routine condor 800ABC18 SetFortShadedModel
 * WHAT IT DOES: Puts the pose of a unit into one of the three shaded models.
 * HOW: A pose holds the number of faces, the place of its points, and for each face nine colours and three numbers of
 *      points. The colours are not used: model 0, for the unit that fades, gets the red that is left of it, the two
 *      markers a dark red in both draw buffers.
 * Entry: the unit and the number of the model. Exit: fort_shaded_lists holds the model's faces and their number.
 */
void SetFortShadedModel(FortUnit *unit, s16 which)
{
    s16 *file;
    s16 *data;
    s32 *poses;
    s32 place;
    FortPoint *points;
    FortShadedFace *face;
    FortFaceData *source;
    FortPoint *point;
    POLY_GT3 *poly;
    u8 *model;
    s32 count;
    s32 i;

    face = fort_fading_model[which].faces;
    file = FORT_MODEL_FILE;
    place = ((u16 *)FORT_MODEL_FILE)[unit->kind] & 0xFFFC;
    poses = (s32 *)FORT_MODEL_FILE + unit->pose;
    data = file + (*(s32 *)(place + (s32)poses) >> 1);
    model = (u8 *)data;
    count = *(u8 *)data;
    data++;
    points = (FortPoint *)(*(u16 *)data + (s32)model);
    data++;
    source = (FortFaceData *)data;
    fort_shaded_lists[which].faces = face;
    fort_fading_model[which].count = count;
    fort_shaded_lists[which].count = count;
    for (i = 0; i < count; i++) {
        if (!which) {
            poly = &face->polys[fort_draw_buffer];
            poly->r0 = poly->r1 = poly->r2 = unit->fadeTime;
            poly->g0 = poly->b0 = poly->g1 = poly->b1 = poly->g2 = poly->b2 = 0;
        } else {
            face->polys[0].r0 = face->polys[0].r1 = face->polys[0].r2 = MARKER_RED;
            face->polys[0].g0 = face->polys[0].b0 = face->polys[0].g1 = face->polys[0].b1 = face->polys[0].g2 =
                face->polys[0].b2 = 0;
            face->polys[1].r0 = face->polys[1].r1 = face->polys[1].r2 = MARKER_RED;
            face->polys[1].g0 = face->polys[1].b0 = face->polys[1].g1 = face->polys[1].b1 = face->polys[1].g2 =
                face->polys[1].b2 = 0;
        }
        point = &points[source->corners[0]];
        SET_POINT(&face->points[0], point);
        point = &points[source->corners[1]];
        SET_POINT(&face->points[1], point);
        point = &points[source->corners[2]];
        SET_POINT(&face->points[2], point);
        face++;
        source++;
    }
}

/*
 * @routine condor 800ABE54 SetFortUnitModel
 * WHAT IT DOES: Puts the pose of a unit into the model of its slot.
 * HOW: The colours of the faces are set for this draw buffer; an entry in the list of colour changes does the other one
 *      in the next frame. With fort_unit_too_dear set the model is tinted blue: the strongest colour of each corner in blue
 *      and half of it in the others.
 * Entry: the unit. Exit: fort_colour_change_count has gone up by one.
 */
void SetFortUnitModel(FortUnit *unit)
{
    s16 *file;
    s16 *data;
    s32 *poses;
    s32 place;
    FortPoint *points;
    FortFace *face;
    FortFaceData *source;
    FortPoint *point;
    POLY_G3 *poly;
    u8 *model;
    u16 slot;
    s32 change;
    s32 count;
    s16 light;
    s32 i;

    file = FORT_MODEL_FILE;
    place = ((u16 *)FORT_MODEL_FILE)[unit->kind] & 0xFFFC;
    poses = (s32 *)FORT_MODEL_FILE + unit->pose;
    data = file + (*(s32 *)(place + (s32)poses) >> 1);
    slot = unit->slot;
    face = fort_models[slot].faces;
    model = (u8 *)data;
    count = *(u8 *)data;
    data++;
    points = (FortPoint *)(*(u16 *)data + (s32)model);
    data++;
    source = (FortFaceData *)data;
    change = fort_colour_change_count;
    fort_colour_changes[change].faces = face;
    fort_models[slot].count = count;
    fort_colour_changes[change].colours = (FortFaceColours *)source;
    fort_colour_changes[change].count = count;
    if (fort_unit_too_dear) {
        fort_colour_changes[change].count = count | TINTED;
    }
    fort_colour_change_count++;
    for (i = 0; i < count; i++) {
        poly = &face->polys[fort_draw_buffer];
        if (!fort_unit_too_dear) {
            poly->r0 = source->r0;
            poly->g0 = source->g0;
            poly->b0 = source->b0;
            poly->r1 = source->r1;
            poly->g1 = source->g1;
            poly->b1 = source->b1;
            poly->r2 = source->r2;
            poly->g2 = source->g2;
            poly->b2 = source->b2;
        } else {
            light = source->r0;
            if (light < source->g0) {
                light = source->g0;
            }
            if (light < source->b0) {
                light = source->b0;
            }
            poly->b0 = light;
            poly->r0 = poly->g0 = light >> 1;
            light = source->r1;
            if (light < source->g1) {
                light = source->g1;
            }
            if (light < source->b1) {
                light = source->b1;
            }
            poly->b1 = light;
            poly->r1 = poly->g1 = light >> 1;
            light = source->r2;
            if (light < source->g2) {
                light = source->g2;
            }
            if (light < source->b2) {
                light = source->b2;
            }
            poly->b2 = light;
            poly->r2 = poly->g2 = light >> 1;
        }
        point = &points[source->corners[0]];
        SET_POINT(&face->points[0], point);
        point = &points[source->corners[1]];
        SET_POINT(&face->points[1], point);
        point = &points[source->corners[2]];
        SET_POINT(&face->points[2], point);
        face++;
        source++;
    }
}
