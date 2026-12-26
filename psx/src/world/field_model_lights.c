/* The same code as field/model_lights.c, with the addresses of world (tools/clone.py). */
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
#define gte_SetBackColor(r, g, b) __asm__ volatile("sll $12,%0,4;sll $13,%1,4;sll $14,%2,4;ctc2 $12,$13;ctc2 $13,$14;ctc2 $14,$15" : : "r"(r), "r"(g), "r"(b) : "$12", "$13", "$14")
#define gte_ldclmv(r) __asm__ volatile("lhu $12,0(%0);lhu $13,6(%0);lhu $14,12(%0);mtc2 $12,$9;mtc2 $13,$10;mtc2 $14,$11" : : "r"(r) : "$12", "$13", "$14")
#define gte_stclmv(r) __asm__ volatile("mfc2 $12,$9;mfc2 $13,$10;mfc2 $14,$11;sh $12,0(%0);sh $13,6(%0);sh $14,12(%0)" : : "r"(r) : "$12", "$13", "$14", "memory")
#define gte_ldlv0(r) __asm__ volatile("lhu $13,4(%0);lhu $12,0(%0);sll $13,$13,16;or $12,$12,$13;mtc2 $12,$0;lwc2 $1,8(%0)" : : "r"(r) : "$12", "$13")
#define gte_CompMatrix(a, b, c) \
    gte_SetRotMatrix(a); \
    gte_ldclmv(b); gte_rtir(); gte_stclmv(c); \
    gte_ldclmv((u8 *)(b) + 2); gte_rtir(); gte_stclmv((u8 *)(c) + 2); \
    gte_ldclmv((u8 *)(b) + 4); gte_rtir(); gte_stclmv((u8 *)(c) + 4); \
    gte_SetTransMatrix(a); \
    gte_ldlv0((u8 *)(b) + 20); gte_rt(); gte_stlvl((u8 *)(c) + 20)
#define SET_LIGHT_COLORS(matrix, p, n) \
    (matrix)->m[0][0] = (p)[n] << 4; \
    (matrix)->m[1][0] = (p)[(n) + 1] << 4; \
    (matrix)->m[2][0] = (p)[(n) + 2] << 4; \
    (matrix)->m[0][1] = (p)[(n) + 3] << 4; \
    (matrix)->m[1][1] = (p)[(n) + 4] << 4; \
    (matrix)->m[2][1] = (p)[(n) + 5] << 4; \
    (matrix)->m[0][2] = (p)[(n) + 6] << 4; \
    (matrix)->m[1][2] = (p)[(n) + 7] << 4; \
    (matrix)->m[2][2] = (p)[(n) + 8] << 4; \
    (matrix)->t[0] = (matrix)->t[1] = (matrix)->t[2] = 0
#define SET_LIGHT_DIRECTIONS(matrix, p, n) \
    (matrix)->m[0][0] = GET_SHORT(p, n); \
    (matrix)->m[0][1] = GET_SHORT(p, (n) + 2); \
    (matrix)->m[0][2] = GET_SHORT(p, (n) + 4); \
    (matrix)->m[1][0] = GET_SHORT(p, (n) + 6); \
    (matrix)->m[1][1] = GET_SHORT(p, (n) + 8); \
    (matrix)->m[1][2] = GET_SHORT(p, (n) + 10); \
    (matrix)->m[2][0] = GET_SHORT(p, (n) + 12); \
    (matrix)->m[2][1] = GET_SHORT(p, (n) + 14); \
    (matrix)->m[2][2] = GET_SHORT(p, (n) + 16); \
    (matrix)->t[0] = (matrix)->t[1] = (matrix)->t[2] = 0
void ModelPartLight(ModelPart *part);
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
extern SVECTOR model_normals[];
extern u8 world_model_ordering;
#define COUNT_1(counts) ((counts) & 0xFF)
#define COUNT_2(counts) (((counts) & 0xFF00) >> 8)
#define COUNT_3(counts) (((counts) >> 16) & 0xFF)
#define COUNT_4(counts) ((counts) >> 24)
#define CODE_OF(packet) ((P_TAG *)(packet))->code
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
 * @routine world 800C5CD4 ModelLight
 * WHAT IT DOES: Lights a model with three lights.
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
 * @routine world 800C6104 ModelPartLight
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
    if (world_model_ordering != 0) {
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
