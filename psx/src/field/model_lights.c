/* Lighting a model as it is drawn: the colours in its packets are worked out from three lights. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

void ModelPartLight(ModelPart *part);

/* The colours of a polygon with one for each corner: each from the light on its normal. */
#define LIGHT_CORNERS(CORNER, FACE, corners) \
    if (*(u32 *)packet != 0) { \
        FACE *from = (FACE *)face; \
        u8 code = CODE_OF(packet); \
        CORNER *to; \
        \
        for (j = 0, to = (CORNER *)(packet + 4); j < corners; j++) { \
            gte_ldv0(&normals[from->color[j].cd]); \
            gte_ldrgb(&from->color[j]); \
            gte_nccs(); \
            gte_strgb(&to->color); \
            to++; \
        } \
        CODE_OF(packet) = code; \
    }

/* The one colour of a flat polygon. */
#define LIGHT_FLAT(PACKET, FACE) \
    if (*(u32 *)packet != 0) { \
        CVECTOR *to = &((PACKET *)packet)->color; \
        u8 code = CODE_OF(packet); \
        \
        gte_ldv0(&normals[((FACE *)face)->color.cd]); \
        gte_ldrgb(&((FACE *)face)->color); \
        gte_nccs(); \
        gte_strgb(to); \
        CODE_OF(packet) = code; \
    }

/*
 * @routine field 800B0618 ModelLight
 * WHAT IT DOES: Effect 3: lights a model with three lights.
 * HOW: Gives the geometry processor the colours. For each part that is on, the directions of the lights are turned
 *      by the matrix of its bone; then its polygons are lit.
 * Entry: the model, 30 bytes: the colour everywhere, the colours of three lights, nine shorts with their
 *        directions. Exit: 1.
 */
s32 ModelLight(Model *model, u8 *data)
{
    MATRIX lights;
    MATRIX *work;
    MATRIX *colors;
    MATRIX *matrices;
    ModelPart *part;
    u32 i;

    part = (ModelPart *)(model->data + model->parts_at);
    matrices = model->matrices;
    gte_SetBackColor(data[0], data[1], data[2]);
    colors = (MATRIX *)0x1F800200;
    SET_LIGHT_COLORS(colors, data, 3);
    gte_SetColorMatrix(colors);
    SET_LIGHT_DIRECTIONS(&lights, data, 12);
    for (i = 0; i < model->parts; i++) {
        if (part[i].on != 0) {
            work = (MATRIX *)0x1F800220;
            gte_CompMatrix(&lights, &matrices[part[i].bone], work);
            gte_SetLightMatrix(work);
        }
        ModelPartLight(&part[i]);
    }
    return 1;
}

/*
 * @routine field 800B0A48 ModelPartLight
 * WHAT IT DOES: Lights the polygons of one part of a model.
 * HOW: Goes through the packets of the buffer that is drawn, kind by kind. Those not yet used are left out. The
 *      geometry processor works each colour out from the one in the model's file and a normal, and the packet's code,
 *      which it writes over, is put back.
 * Entry: the part; the lights are in the geometry processor. Exit: nothing.
 */
void ModelPartLight(ModelPart *part)
{
    SVECTOR *normals = model_normals;
    u8 *face, *packet;
    u32 counts, count;
    u32 i, j;

    face = part->data + part->faces_at;
    packet = part->packets;
    if (model_buffer != 0) {
        packet += part->packets_size;
    }
    counts = *(u32 *)&part->quads_gt;
    count = COUNT_1(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketGT4), face += sizeof(FaceGT4)) {
        LIGHT_CORNERS(CornerGT, FaceGT4, 4);
    }
    count = COUNT_2(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketGT3), face += sizeof(FaceGT3)) {
        LIGHT_CORNERS(CornerGT, FaceGT3, 3);
    }
    count = COUNT_3(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketFT4), face += sizeof(FaceFT4)) {
        LIGHT_FLAT(PacketFT4, FaceFT4);
    }
    count = COUNT_4(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketFT3), face += sizeof(FaceFT3)) {
        LIGHT_FLAT(PacketFT3, FaceFT3);
    }
    counts = *(u32 *)&part->tris_f;
    count = COUNT_1(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketF3), face += sizeof(FaceF3)) {
        LIGHT_FLAT(PacketF3, FaceF3);
    }
    count = COUNT_2(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketF4), face += sizeof(FaceF4)) {
        LIGHT_FLAT(PacketF4, FaceF4);
    }
    count = COUNT_3(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketG3), face += sizeof(FaceG3)) {
        LIGHT_CORNERS(CornerG, FaceG3, 3);
    }
    count = COUNT_4(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketG4), face += sizeof(FaceG4)) {
        LIGHT_CORNERS(CornerG, FaceG4, 4);
    }
}
