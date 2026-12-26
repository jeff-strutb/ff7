/* Lighting a model from a place near it. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

s32 SquareRoot0(s32 value);
MATRIX *TransposeMatrix(MATRIX *from, MATRIX *to);
void ModelPartLampLight(ModelPart *part, SVECTOR *lamp);

/* The way from a point of the model to the lamp, made shorter with the distance and turned as the part's normals lie,
 * into the first row of the light matrix. */
#define AIM_LIGHT(number) \
    way = &ways[number]; \
    aim->vx = (way->vx * way->pad) >> 12; \
    aim->vy = (way->vy * way->pad) >> 12; \
    aim->vz = (way->vz * way->pad) >> 12; \
    gte_ldv0(aim); \
    gte_rtv0(); \
    gte_stsv(aim); \
    gte_SetLightFrom(aim)

#define LIGHT_CORNERS(CORNER, FACE, corners) \
    if (*(u32 *)packet != 0) { \
        FACE *from = (FACE *)face; \
        u8 code = CODE_OF(packet); \
        CORNER *to; \
        \
        for (j = 0, to = (CORNER *)(packet + 4); j < corners; j++) { \
            SVECTOR *way; \
            \
            AIM_LIGHT(from->point[j]); \
            gte_ldv0(&normals[from->color[j].cd]); \
            gte_ldrgb(&from->color[j]); \
            gte_nccs(); \
            gte_strgb(&to->color); \
            to++; \
        } \
        CODE_OF(packet) = code; \
    }

#define LIGHT_FLAT(PACKET, FACE) \
    if (*(u32 *)packet != 0) { \
        CVECTOR *to = &((PACKET *)packet)->color; \
        u8 code = CODE_OF(packet); \
        SVECTOR *way; \
        \
        AIM_LIGHT(face[0]); \
        gte_ldv0(&normals[((FACE *)face)->color.cd]); \
        gte_ldrgb(&((FACE *)face)->color); \
        gte_nccs(); \
        gte_strgb(to); \
        CODE_OF(packet) = code; \
    }

/*
 * @routine field 800B5260 ModelLampLight
 * WHAT IT DOES: Effect 5: lights a model from a place near it.
 * HOW: Gives the geometry processor the colour everywhere and the lamp's colour as the only light, then lights each
 *      part that is on, with the matrix of its bone.
 * Entry: the model, ten shorts: the lamp's place in the view, how far it reaches, its colour, the colour
 *        everywhere. Exit: 1.
 */
s32 ModelLampLight(Model *model, u8 *data)
{
    SVECTOR lamp;
    MATRIX *work;
    MATRIX *matrices, *bone;
    ModelPart *part;
    u32 i;

    part = (ModelPart *)(model->data + model->parts_at);
    matrices = model->matrices;
    gte_SetBackColor(GET_SHORT(data, 14), GET_SHORT(data, 16), GET_SHORT(data, 18));
    work = (MATRIX *)0x1F800200;
    work->m[0][0] = GET_SHORT(data, 8) << 4;
    work->m[1][0] = GET_SHORT(data, 10) << 4;
    work->m[2][0] = GET_SHORT(data, 12) << 4;
    work->m[0][1] = 0;
    work->m[1][1] = 0;
    work->m[2][1] = 0;
    work->m[0][2] = 0;
    work->m[1][2] = 0;
    work->m[2][2] = 0;
    gte_SetColorMatrix(work);
    work->m[1][0] = 0;
    work->m[1][1] = 0;
    work->m[1][2] = 0;
    work->m[2][0] = 0;
    work->m[2][1] = 0;
    work->m[2][2] = 0;
    gte_SetLightMatrix(work);
    lamp.vx = GET_SHORT(data, 0);
    lamp.vy = GET_SHORT(data, 2);
    lamp.vz = GET_SHORT(data, 4);
    lamp.pad = GET_SHORT(data, 6);
    for (i = 0; i < model->parts; i++) {
        if (part[i].on != 0) {
            bone = &matrices[part[i].bone];
            gte_SetRotMatrix(bone);
            gte_SetTransMatrix(bone);
            ModelPartLampLight(&part[i], &lamp);
        }
    }
    return 1;
}

/*
 * @routine field 800B5504 ModelPartLampLight
 * WHAT IT DOES: Lights the polygons of one part of a model from a lamp.
 * HOW: For every point, works out the way to the lamp, its length made 4096, and how strong the light is there: it
 *      falls evenly to nothing at the lamp's reach. The reach grows by one with every part, so that it is never 0.
 *      Then each corner is lit along the way of its point; flat polygons take that of their first.
 * Entry: the part, the lamp's place with its reach in pad; colours and the bone's matrix are in the geometry
 *        processor. Exit: nothing.
 */
void ModelPartLampLight(ModelPart *part, SVECTOR *lamp)
{
    SVECTOR *normals = model_normals;
    SVECTOR *ways = (SVECTOR *)0x1F800040;
    MATRIX *turn = (MATRIX *)0x1F800020;
    VECTOR *seen = (VECTOR *)0x1F800000;
    SVECTOR *aim = (SVECTOR *)0x1F800000;
    SVECTOR *points;
    s16 lamp_x, lamp_y, lamp_z;
    s32 x, y, z, distance, strength;
    u8 *face, *packet;
    u32 counts, count;
    u32 i, j;

    count = part->points;
    points = (SVECTOR *)(part->data + 4);
    lamp->pad++;
    lamp_x = lamp->vx;
    lamp_y = lamp->vy;
    lamp_z = lamp->vz;
    for (i = 0; i < count; i++) {
        gte_ldv0(&points[i]);
        gte_rt();
        gte_stlvnl(seen);
        x = lamp_x - seen->vx;
        y = lamp_y - seen->vy;
        z = lamp_z - seen->vz;
        distance = SquareRoot0(x * x + y * y + z * z) + 2;
        x = (x << 12) / distance;
        y = (y << 12) / distance;
        z = (z << 12) / distance;
        ways[i].vx = x;
        ways[i].vy = y;
        ways[i].vz = z;
        strength = lamp->pad - distance;
        if (strength < 0) {
            strength = 0;
        }
        ways[i].pad = (strength << 12) / lamp->pad;
    }
    gte_ReadRotMatrix(turn);
    TransposeMatrix(turn, (MATRIX *)0x1F800000);
    gte_SetRotMatrix((MATRIX *)0x1F800000);
    gte_SetTransMatrix((MATRIX *)0x1F800000);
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
