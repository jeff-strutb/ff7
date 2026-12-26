/* Adding a colour to a whole model. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

void ModelPartTint(ModelPart *part, s16 r, s16 g, s16 b);

/* The colour of a corner plus the tint, into the geometry processor's list of colours. */
#define TINT_COLOR(from) \
    gte_ldsum(red, green, blue); \
    gte_ldcv(from); \
    gte_gpl0()

#define TINT_3(PACKET, FACE) \
    TINT_COLOR(&((FACE *)face)->color[0]); \
    TINT_COLOR(&((FACE *)face)->color[1]); \
    TINT_COLOR(&((FACE *)face)->color[2]); \
    gte_strgb_0(&((PACKET *)packet)->corner[0].color); \
    gte_strgb_1(&((PACKET *)packet)->corner[1].color); \
    gte_strgb(&((PACKET *)packet)->corner[2].color)

#define TINT_4(PACKET, FACE) \
    TINT_3(PACKET, FACE); \
    TINT_COLOR(&((FACE *)face)->color[3]); \
    gte_strgb(&((PACKET *)packet)->corner[3].color)

#define TINT_FLAT(PACKET, FACE) \
    TINT_COLOR(&((FACE *)face)->color); \
    gte_strgb(&((PACKET *)packet)->color)

/* All polygons of one kind, and only those that are in the picture. */
#define TINT_ALL(count, PACKET, FACE, TINT) \
    number = count; \
    for (i = 0; i < number; i++, packet += sizeof(PACKET), face += sizeof(FACE)) { \
        code = CODE_OF(packet); \
        TINT(PACKET, FACE); \
        CODE_OF(packet) = code; \
    }

#define TINT_SEEN(count, PACKET, FACE, TINT) \
    number = count; \
    for (i = 0; i < number; i++, packet += sizeof(PACKET), face += sizeof(FACE)) { \
        if (IN_PICTURE(packet)) { \
            code = CODE_OF(packet); \
            TINT(PACKET, FACE); \
            CODE_OF(packet) = code; \
        } \
    }

/*
 * @routine field 800B0EDC ModelTint
 * WHAT IT DOES: Effect 2: adds a colour to a model.
 * HOW: Hands the colour on to each part.
 * Entry: the model, seven bytes: three shorts with the colour, which may be less than 0, and 1 for all polygons or
 *        0 for those in the picture only. Exit: 1.
 */
s32 ModelTint(Model *model, u8 *data)
{
    u32 i, count;
    s16 r, g, b;
    ModelPart *part;

    count = model->parts;
    part = (ModelPart *)(model->data + model->parts_at);
    r = GET_SHORT(data, 0);
    g = GET_SHORT(data, 2);
    b = GET_SHORT(data, 4);
    *(s32 *)0x1F800200 = data[6];
    for (i = 0; i < count; i++) {
        ModelPartTint(&part[i], r, g, b);
    }
    return 1;
}

/*
 * @routine field 800B0FB0 ModelPartTint
 * WHAT IT DOES: Adds a colour to the polygons of one part of a model.
 * HOW: The geometry processor adds 16 times the colour from the model's file to 16 times the tint and gives a
 *      sixteenth of it, kept between 0 and 255. The packet's code, which it writes over, is put back.
 * Entry: the part, the colour; the first word of the work at 1F800200 is 1 for all polygons, else only those that
 *        are in the picture are done. Exit: nothing.
 */
void ModelPartTint(ModelPart *part, s16 r, s16 g, s16 b)
{
    u8 *face, *packet;
    u32 counts, number;
    u32 i;
    s32 red, green, blue;
    u8 code;

    packet = part->packets;
    face = part->data + part->faces_at;
    if (model_buffer != 0) {
        packet += part->packets_size;
    }
    gte_lddp(16);
    red = r << 4;
    green = g << 4;
    blue = b << 4;
    if (*(s32 *)0x1F800200 & 1) {
        counts = *(u32 *)&part->quads_gt;
        TINT_ALL(COUNT_1(counts), PacketGT4, FaceGT4, TINT_4);
        TINT_ALL(COUNT_2(counts), PacketGT3, FaceGT3, TINT_3);
        TINT_ALL(COUNT_3(counts), PacketFT4, FaceFT4, TINT_FLAT);
        TINT_ALL(COUNT_4(counts), PacketFT3, FaceFT3, TINT_FLAT);
        counts = *(u32 *)&part->tris_f;
        TINT_ALL(COUNT_1(counts), PacketF3, FaceF3, TINT_FLAT);
        TINT_ALL(COUNT_2(counts), PacketF4, FaceF4, TINT_FLAT);
        TINT_ALL(COUNT_3(counts), PacketG3, FaceG3, TINT_3);
        TINT_ALL(COUNT_4(counts), PacketG4, FaceG4, TINT_4);
    } else {
        counts = *(u32 *)&part->quads_gt;
        TINT_SEEN(COUNT_1(counts), PacketGT4, FaceGT4, TINT_4);
        TINT_SEEN(COUNT_2(counts), PacketGT3, FaceGT3, TINT_3);
        TINT_SEEN(COUNT_3(counts), PacketFT4, FaceFT4, TINT_FLAT);
        TINT_SEEN(COUNT_4(counts), PacketFT3, FaceFT3, TINT_FLAT);
        counts = *(u32 *)&part->tris_f;
        TINT_SEEN(COUNT_1(counts), PacketF3, FaceF3, TINT_FLAT);
        TINT_SEEN(COUNT_2(counts), PacketF4, FaceF4, TINT_FLAT);
        TINT_SEEN(COUNT_3(counts), PacketG3, FaceG3, TINT_3);
        TINT_SEEN(COUNT_4(counts), PacketG4, FaceG4, TINT_4);
    }
}
