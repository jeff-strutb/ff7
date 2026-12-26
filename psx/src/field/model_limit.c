/* Adding a colour to the part of a model that lies beyond a limit, such as the surface of water. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

/* The bits of the third short. */
#define LIMIT_CORNERS 1         /* each corner for itself, not the polygon as a whole */
#define LIMIT_ALL 2             /* polygons that are not in the picture too */
#define LIMIT_HEIGHT 4          /* measure the height, not the depth */

void ModelPartLimitTint(ModelPart *part, s16 r, s16 g, s16 b);


/* The colour commands with a statement for every instruction. That makes a loop longer for the compiler, which then
 * leaves the divisor of a mean inside it. */
#undef gte_ldsum
#define gte_ldsum(r, g, b) \
    __asm__ volatile("mtc2 %0,$25" : : "r"(r)); \
    __asm__ volatile("mtc2 %0,$26" : : "r"(g)); \
    __asm__ volatile("mtc2 %0,$27" : : "r"(b))
#undef gte_ldcv_word
#define gte_ldcv_word(c) \
    __asm__ volatile("andi $12,%0,0xFF" : : "r"(c) : "$12"); \
    __asm__ volatile("mtc2 $12,$9"); \
    __asm__ volatile("srl $12,%0,8" : : "r"(c) : "$12"); \
    __asm__ volatile("andi $12,$12,0xFF" : : : "$12"); \
    __asm__ volatile("mtc2 $12,$10"); \
    __asm__ volatile("srl $12,%0,16" : : "r"(c) : "$12"); \
    __asm__ volatile("andi $12,$12,0xFF" : : : "$12"); \
    __asm__ volatile("mtc2 $12,$11")
#undef gte_gpl0
#define gte_gpl0() __asm__ volatile("nop;nop;cop2 0x01A0003E")

/* How far the corners of a polygon lie, as a mean. corners holds the numbers of its points. */
#define MEAN_3(corners) \
    ((far[(corners) & 0xFF] + far[((corners) >> 8) & 0xFF] + far[((corners) >> 16) & 0xFF]) / 3)
#define MEAN_4(corners) \
    ((far[(corners) & 0xFF] + far[((corners) >> 8) & 0xFF] + far[((corners) >> 16) & 0xFF] + far[(corners) >> 24]) / 4)

#define WORD(color) (*(u32 *)&(color))

/* color holds a colour of the model's file: the added one goes on top. */
#define ADD_TINT(to) \
    gte_ldsum(red, green, blue); \
    gte_ldcv_word(color); \
    gte_gpl0(); \
    gte_strgb(to)

/* A polygon with a colour for each corner. */
#define PAINT_CORNERS(PACKET, FACE, n, MEAN) \
    corners = *(u32 *)face; \
    code = CODE_OF(packet); \
    if (how & LIMIT_CORNERS) { \
        for (k = 0; k < n; k++) { \
            color = WORD(((FACE *)face)->color[k]); \
            if (far[(corners >> (k * 8)) & 0xFF] < limit) { \
                ADD_TINT(&((PACKET *)packet)->corner[k].color); \
            } else { \
                WORD(((PACKET *)packet)->corner[k].color) = color; \
            } \
        } \
    } else if (MEAN(corners) < limit) { \
        for (j = 0; j < n; j++) { \
            color = WORD(((FACE *)face)->color[j]); \
            ADD_TINT(&((PACKET *)packet)->corner[j].color); \
        } \
    } else { \
        for (j = 0; j < n; j++) { \
            WORD(((PACKET *)packet)->corner[j].color) = WORD(((FACE *)face)->color[j]); \
        } \
    } \
    CODE_OF(packet) = code

/* A polygon with one colour. */
#define PAINT_FLAT(PACKET, FACE, n, MEAN) \
    corners = *(u32 *)face; \
    code = CODE_OF(packet); \
    if (MEAN(corners) < limit) { \
        color = WORD(((FACE *)face)->color); \
        ADD_TINT(&((PACKET *)packet)->color); \
    } else { \
        WORD(((PACKET *)packet)->color) = WORD(((FACE *)face)->color); \
    } \
    CODE_OF(packet) = code

/* All polygons of one kind, and only those that are in the picture. */
#define PAINT_ALL(PAINT, PACKET, FACE, n, MEAN) \
    for (i = 0; i < count; i++, packet += sizeof(PACKET), face += sizeof(FACE)) { \
        PAINT(PACKET, FACE, n, MEAN); \
    }

#define PAINT_SEEN(PAINT, PACKET, FACE, n, MEAN) \
    for (i = 0; i < count; i++, packet += sizeof(PACKET), face += sizeof(FACE)) { \
        if (IN_PICTURE(packet)) { \
            PAINT(PACKET, FACE, n, MEAN); \
        } \
    }

/*
 * @routine field 800B2DD4 ModelLimitTint
 * WHAT IT DOES: Effect 4: adds a colour to the part of a model that lies beyond a limit.
 * HOW: Hands limit and bits on in fast RAM, puts the matrix of each part's bone into the geometry processor and
 *      paints the part.
 * Entry: the model, five shorts: the colour, the limit, and the bits: 1 each corner for itself, 2 polygons outside
 *        the picture too, 4 the limit is a height and not a depth. Exit: 1.
 */
s32 ModelLimitTint(Model *model, u8 *data)
{
    ModelPart *part;
    s32 r, g, b, limit, how;
    u32 i, count, parts_at;

    count = model->parts;
    parts_at = model->parts_at;
    r = GET_SHORT(data, 0);
    g = GET_SHORT(data, 2);
    b = GET_SHORT(data, 4);
    limit = GET_SHORT(data, 6);
    part = (ModelPart *)(model->data + parts_at);
    how = (s16)GET_SHORT(data, 8);
    for (i = 0; i < count; i++) {
        *(s16 *)0x1F800204 = limit;
        *(s32 *)0x1F800200 = how;
        gte_SetRotMatrix(&model->matrices[part[i].bone]);
        gte_SetTransMatrix(&model->matrices[part[i].bone]);
        ModelPartLimitTint(&part[i], r, g, b);
    }
    return 1;
}

/*
 * @behaves field 800B2F40 ModelPartLimitTint
 * WHAT IT DOES: Adds a colour to the polygons of one part of a model that lie beyond the limit.
 * HOW: Turns every point into the view and keeps its height or its depth in fast RAM. A corner, or a polygon by
 *      the mean of its corners, that is below the limit gets its colour from the model's file plus the added one;
 *      the others get their colour from the file alone. The packet's code is put back each time. For the last two
 *      kinds of polygon in the picture the original loads the next corner's colour while the geometry processor
 *      works, except in the mean of the four corners. Here they are the plain loops, which give the same colours.
 *      Those three loops look like the compiler's output edited by hand: the work stands exactly where the compiler
 *      leaves empty places, twice even between a division's mfhi and its subu, and all else is what the plain loops
 *      give. That is likely, not proven.
 * Entry: the part, the colour; the bits and the limit are at 1F800200, the matrix in the geometry processor. Exit:
 *        nothing.
 */
void ModelPartLimitTint(ModelPart *part, s16 r, s16 g, s16 b)
{
    u32 count = part->points;
    s32 *far = (s32 *)0x1F800010;
    s32 how = *(s32 *)0x1F800200;
    s16 limit = *(u16 *)0x1F800204;
    SVECTOR *points = (SVECTOR *)(part->data + 4);
    u8 *face, *packet;
    u32 counts, corners;
    u32 color;
    u32 i, j, k;
    s32 red, green, blue;
    u8 code;

    if (how & LIMIT_HEIGHT) {
        i = 0;
        if (i < count) {
            s32 *to = (s32 *)0x1F800010;
            SVECTOR *point = points;

            gte_read_point(point);
            do {
                gte_ldv0_read();
                to++;
                i++;
                gte_rt_now();
                gte_read_next_point(point);
                gte_sty_to(to[-1]);
                point++;
            } while (i < count);
        }
    } else {
        i = 0;
        if (i < count) {
            s32 *to = (s32 *)0x1F800010;
            SVECTOR *point = points;

            gte_read_point(point);
            do {
                gte_ldv0_read();
                to++;
                i++;
                gte_rt_now();
                gte_read_next_point(point);
                gte_stz_to(to[-1]);
                point++;
            } while (i < count);
        }
    }
    packet = part->packets;
    face = part->data + part->faces_at;
    if (model_buffer != 0) {
        packet += part->packets_size;
    }
    gte_lddp(16);
    red = r << 4;
    green = g << 4;
    blue = b << 4;
    if (how & LIMIT_ALL) {
        counts = *(u32 *)&part->quads_gt;
        count = COUNT_1(counts);
        PAINT_ALL(PAINT_CORNERS, PacketGT4, FaceGT4, 4, MEAN_4);
        count = COUNT_2(counts);
        PAINT_ALL(PAINT_CORNERS, PacketGT3, FaceGT3, 3, MEAN_3);
        count = COUNT_3(counts);
        PAINT_ALL(PAINT_FLAT, PacketFT4, FaceFT4, 4, MEAN_4);
        count = COUNT_4(counts);
        PAINT_ALL(PAINT_FLAT, PacketFT3, FaceFT3, 3, MEAN_3);
        counts = *(u32 *)&part->tris_f;
        count = COUNT_1(counts);
        PAINT_ALL(PAINT_FLAT, PacketF3, FaceF3, 3, MEAN_3);
        count = COUNT_2(counts);
        PAINT_ALL(PAINT_FLAT, PacketF4, FaceF4, 4, MEAN_4);
        count = COUNT_3(counts);
        PAINT_ALL(PAINT_CORNERS, PacketG3, FaceG3, 3, MEAN_3);
        count = COUNT_4(counts);
        PAINT_ALL(PAINT_CORNERS, PacketG4, FaceG4, 4, MEAN_4);
    } else {
        counts = *(u32 *)&part->quads_gt;
        count = COUNT_1(counts);
        PAINT_SEEN(PAINT_CORNERS, PacketGT4, FaceGT4, 4, MEAN_4);
        count = COUNT_2(counts);
        for (i = 0; i < count; i++, packet += sizeof(PacketGT3), face += sizeof(FaceGT3)) {
            if (IN_PICTURE(packet)) {
                corners = *(u32 *)face;
                code = CODE_OF(packet);
                if (how & LIMIT_CORNERS) {
                    for (j = 0; j < 3; j++) {
                        color = WORD(((FaceGT3 *)face)->color[j]);
                        if (far[(corners >> (j * 8)) & 0xFF] < limit) {
                            ADD_TINT(&((PacketGT3 *)packet)->corner[j].color);
                        } else {
                            WORD(((PacketGT3 *)packet)->corner[j].color) = color;
                        }
                    }
                } else if (MEAN_3(corners) < limit) {
                    for (j = 0; j < 3; j++) {
                        gte_ldsum(red, green, blue);
                        color = WORD(((FaceGT3 *)face)->color[j]);
                        gte_ldcv_word(color);
                        gte_gpl0();
                        gte_strgb(&((PacketGT3 *)packet)->corner[j].color);
                    }
                } else {
                    for (j = 0; j < 3; j++) {
                        WORD(((PacketGT3 *)packet)->corner[j].color) = WORD(((FaceGT3 *)face)->color[j]);
                    }
                }
                CODE_OF(packet) = code;
            }
        }
        count = COUNT_3(counts);
        PAINT_SEEN(PAINT_FLAT, PacketFT4, FaceFT4, 4, MEAN_4);
        count = COUNT_4(counts);
        PAINT_SEEN(PAINT_FLAT, PacketFT3, FaceFT3, 3, MEAN_3);
        counts = *(u32 *)&part->tris_f;
        count = COUNT_1(counts);
        PAINT_SEEN(PAINT_FLAT, PacketF3, FaceF3, 3, MEAN_3);
        count = COUNT_2(counts);
        PAINT_SEEN(PAINT_FLAT, PacketF4, FaceF4, 4, MEAN_4);
        count = COUNT_3(counts);
        {
            s32 j, k;

            PAINT_SEEN(PAINT_CORNERS, PacketG3, FaceG3, 3, MEAN_3);
        }
        count = COUNT_4(counts);
        {
            s32 j, k;

            PAINT_SEEN(PAINT_CORNERS, PacketG4, FaceG4, 4, MEAN_4);
        }
    }
}
