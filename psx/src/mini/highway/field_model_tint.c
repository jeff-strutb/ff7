/* The same code as field/model_tint.c, with the addresses of highway (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
typedef struct {
    u8 on;                  /* 0x00 */
    s8 effect;              /* 0x01  the running drawing effect, -1: none */
    u8 bones;               /* 0x02 */
    u8 parts;               /* 0x03 */
    u8 animations;          /* 0x04 */
    u8 angle_x;             /* 0x05 */
    u8 angle_y;             /* 0x06 */
    u8 angle_z;             /* 0x07 */
    s32 x, y, z;            /* 0x08 */
    u8 id;                  /* 0x14 */
    u8 palette;             /* 0x15 */
    s16 scale;              /* 0x16 */
    u16 parts_at;           /* 0x18 */
    u16 animations_at;      /* 0x1A */
    u8 *data;               /* 0x1C */
    MATRIX *matrices;       /* 0x20 */
} Model;
typedef struct {
    u8 on;                  /* 0x00 */
    u8 bone;                /* 0x01 */
    u8 points;              /* 0x02 */
    u8 unk03;
    u8 quads_gt, tris_gt, quads_ft, tris_ft;    /* 0x04 */
    u8 tris_f, quads_f, tris_g, quads_g;        /* 0x08 */
    u16 unk0C;
    u16 faces_at;           /* 0x0E */
    u16 uvs_at;             /* 0x10 */
    u16 skins_at;           /* 0x12 */
    u16 flags_at;           /* 0x14 */
    u16 packets_size;       /* 0x16 */
    u8 *data;               /* 0x18 */
    u8 *packets;            /* 0x1C */
} ModelPart;
#define GET_SHORT(p, n) ((u16)((((p)[(n) + 1] << 8) & 0xFF00) | (p)[n]))
void ModelPartTint(ModelPart *part, s16 r, s16 g, s16 b);
typedef struct { u8 point[4]; CVECTOR color[4]; u8 uv[4]; } FaceGT4;
typedef struct { u8 point[4]; CVECTOR color[3]; u8 uv[4]; } FaceGT3;
typedef struct { u8 point[4]; CVECTOR color; u8 uv[4]; } FaceFT4;
typedef struct { u8 point[4]; CVECTOR color; u8 uv[4]; } FaceFT3;
typedef struct { u8 point[4]; CVECTOR color; } FaceF3;
typedef struct { u8 point[4]; CVECTOR color; } FaceF4;
typedef struct { u8 point[4]; CVECTOR color[3]; } FaceG3;
typedef struct { u8 point[4]; CVECTOR color[4]; } FaceG4;
typedef struct { CVECTOR color; s16 x, y; u8 u, v; u16 more; } CornerGT;
typedef struct { CVECTOR color; s16 x, y; } CornerG;
typedef struct { u32 tag; CornerGT corner[4]; } PacketGT4;
typedef struct { u32 tag; CornerGT corner[3]; } PacketGT3;
typedef struct { u32 tag; CornerG corner[3]; } PacketG3;
typedef struct { u32 tag; CornerG corner[4]; } PacketG4;
typedef struct { u32 tag; CVECTOR color; u8 unk08[0x20]; } PacketFT4;
typedef struct { u32 tag; CVECTOR color; u8 unk08[0x18]; } PacketFT3;
typedef struct { u32 tag; CVECTOR color; s16 x0, y0, x1, y1, x2, y2; } PacketF3;
typedef struct { u32 tag; CVECTOR color; s16 x0, y0, x1, y1, x2, y2, x3, y3; } PacketF4;
extern u8 chase_frame_parity;
#define COUNT_1(counts) ((counts) & 0xFF)
#define COUNT_2(counts) (((counts) & 0xFF00) >> 8)
#define COUNT_3(counts) (((counts) >> 16) & 0xFF)
#define COUNT_4(counts) ((counts) >> 24)
#define IN_PICTURE(packet) (*(u32 *)(packet) << 8 != 0)
#define gte_ldcv(r) __asm__ volatile("lbu $12,0(%0);lbu $13,1(%0);lbu $14,2(%0);mtc2 $12,$9;mtc2 $13,$10;mtc2 $14,$11" : : "r"(r) : "$12", "$13", "$14")
#define gte_ldsum(r, g, b) __asm__ volatile("mtc2 %0,$25;mtc2 %1,$26;mtc2 %2,$27" : : "r"(r), "r"(g), "r"(b))
#define gte_gpl0() __asm__ volatile("nop;nop;cop2 0x01A0003E")
#define gte_strgb_0(r) __asm__ volatile("swc2 $20,0(%0)" : : "r"(r) : "memory")
#define gte_strgb_1(r) __asm__ volatile("swc2 $21,0(%0)" : : "r"(r) : "memory")
#define CODE_OF(packet) ((P_TAG *)(packet))->code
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
 * @routine highway 800B2E58 ModelTint
 * WHAT IT DOES: Adds a colour to a model.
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
 * @routine highway 800B2F2C ModelPartTint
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
    if (chase_frame_parity != 0) {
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
