/* The same code as field/model_colors.c, with the addresses of world (tools/clone.py). */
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
void ModelPartLightForGood(ModelPart *part, s32 again);
typedef struct { u8 point[4]; CVECTOR color[4]; u8 uv[4]; } FaceGT4;
typedef struct { u8 point[4]; CVECTOR color[3]; u8 uv[4]; } FaceGT3;
typedef struct { u8 point[4]; CVECTOR color; u8 uv[4]; } FaceFT4;
typedef struct { u8 point[4]; CVECTOR color; u8 uv[4]; } FaceFT3;
typedef struct { u8 point[4]; CVECTOR color; } FaceF3;
typedef struct { u8 point[4]; CVECTOR color; } FaceF4;
typedef struct { u8 point[4]; CVECTOR color[3]; } FaceG3;
typedef struct { u8 point[4]; CVECTOR color[4]; } FaceG4;
extern SVECTOR model_normals[];
#define COUNT_1(counts) ((counts) & 0xFF)
#define COUNT_2(counts) (((counts) & 0xFF00) >> 8)
#define COUNT_3(counts) (((counts) >> 16) & 0xFF)
#define COUNT_4(counts) ((counts) >> 24)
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
 * @routine world 800C31F0 ModelLightForGood
 * WHAT IT DOES: Lights a model with three lights for good.
 * HOW: Like ModelLight, but the colours go into the model's data. While a drawing effect runs, the bones' matrices are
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
 * @routine world 800C3948 ModelPartLightForGood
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
