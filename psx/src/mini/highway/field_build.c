/* The same code as field/field_build.c, with the addresses of highway (tools/clone.py). */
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
u8 *PartPacketsMake(ModelPart *part, u8 *to, s32 fresh, s32 number);
void ModelScale(Model *model, s16 scale, s32 how);
typedef struct { u32 points; u32 colors[4]; u32 uvs; } FaceGT4;
typedef struct { u32 points; u32 colors[3]; u32 uvs; } FaceGT3;
typedef struct { u32 points; u32 color; u32 uvs; } FaceFT;
typedef struct { u32 points; u32 color; } FaceF;
typedef struct { u32 points; u32 colors[3]; } FaceG3;
typedef struct { u32 points; u32 colors[4]; } FaceG4;
#define SKIN_KIND(skin) ((skin) & 0x3F)
#define SKIN_DEPTH(skin) (((skin) & 0xC0) >> 6)
#define SKIN_PAGE_X(skin) ((((skin) & 0xF00) >> 8) * 64)
#define SKIN_PAGE_Y(skin) ((((skin) & 0x1000) >> 12) * 256)
#define SKIN_CLUT_X(skin) ((((skin) & 0x3F0000) >> 16) * 16)
#define SKIN_CLUT_Y(skin) (((skin) & 0x7FC00000) >> 22)
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3F))
#define getTPage(depth, blend, x, y) \
    ((GetGraphType() == 1 || GetGraphType() == 2) \
         ? ((((depth) & 3) << 9) | (((blend) & 3) << 7) | (((y) & 0x300) >> 3) | (((x) & 0x3FF) >> 6)) \
         : ((((depth) & 3) << 7) | (((blend) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2)))
#define SET_SKIN(p) \
    row = 0; \
    if (SKIN_KIND(skin) != 2) { \
        row = number; \
    } \
    (p)->clut = getClut(SKIN_CLUT_X(skin), SKIN_CLUT_Y(skin) + row); \
    (p)->tpage = getTPage(SKIN_DEPTH(skin), flags >> 5, SKIN_PAGE_X(skin), SKIN_PAGE_Y(skin))
#define FIND_SQUARE() \
    if (SKIN_KIND(skin) == 0) { \
        u = wide_u; \
        v = wide_v; \
    } else if (SKIN_KIND(skin) == 1) { \
        u = narrow_u; \
        v = narrow_v; \
    } else { \
        u = v = 0; \
    }
#define WORD(p) (*(u32 *)&(p))
#define HALF(p) (*(u16 *)&(p))
s32 GetGraphType(void);
typedef struct { s16 length; s8 parent; s8 has_part; } Bone;
typedef struct {
    u16 frames;             /* 0x00 */
    u16 unk02;
    u16 unk04;
    u16 moves_at;           /* 0x06 */
    u16 places_at;          /* 0x08 */
    u16 turns_at;           /* 0x0A */
    u8 *data;               /* 0x0C */
} Animation;
void ModelPartScale(ModelPart *part, s16 scale, s32 how);
void ModelAnimationScale(Animation *animation, s16 scale, s32 how);

/*
 * @routine highway 800B0698 ModelMemoryGive
 * WHAT IT DOES: Gives a model its memory for matrices and packets, and makes the packets.
 * HOW: A matrix for each bone comes first, then the packets part by part. The model is then set to its scale.
 * Entry: the model, the memory, the model's number. Exit: the end of what it took.
 */
u8 *ModelMemoryGive(Model *model, u8 *to, s32 number)
{
    ModelPart *part;
    u32 i;

    model->matrices = (MATRIX *)to;
    to += model->bones * sizeof(MATRIX);
    part = (ModelPart *)(model->data + model->parts_at);
    for (i = 0; i < model->parts; i++) {
        to = PartPacketsMake(&part[i], to, 0, number);
    }
    ModelScale(model, model->scale, 0);
    return to;
}

/*
 * @routine highway 800B0754 PartPacketsMake
 * WHAT IT DOES: Makes the packets of one part of a model, for both buffers.
 * HOW: Eight kinds of polygon follow one another in the data: quads and triangles that are shaded and textured, even
 *      and textured, even, shaded. Colours, places on the texture, palette and page are set here once; the drawing
 *      only fills in the corners. Textures of two kinds have a square for each model, and the places are moved to it.
 * Entry: the part, where the packets go, whether the part's data follows it at once, the model's number.
 * Exit: the end of the packets.
 */
u8 *PartPacketsMake(ModelPart *part, u8 *to, s32 fresh, s32 number)
{
    u32 buffer;
    s32 wide_u, wide_v, narrow_u, narrow_v;
    u32 *skins = (u32 *)(part->data + part->skins_at);
    u16 *uvs = (u16 *)(part->data + part->uvs_at);
    s32 u, v;
    u32 i, count;
    u8 *packet, *face, *flag;

    if (fresh != 0) {
        part->data = (u8 *)(part + 1);
    }
    part->packets = to;
    wide_u = number % 4 * 64;
    wide_v = number / 4 * 32;
    narrow_u = number % 8 * 32;
    narrow_v = number / 8 * 32;
    for (buffer = 0; buffer < 2; buffer++) {
        packet = to;
        flag = part->data + part->flags_at;
        if (buffer != 0) {
            packet += part->packets_size;
        }
        face = part->data + part->faces_at;

        count = part->quads_gt;
        for (i = 0; i < count; i++, packet += sizeof(POLY_GT4), face += sizeof(FaceGT4)) {
            FaceGT4 *f = (FaceGT4 *)face;
            POLY_GT4 *p = (POLY_GT4 *)packet;
            u8 flags;
            u32 skin, uv;
            s32 row;

            WORD(p->r0) = f->colors[0];
            WORD(p->r1) = f->colors[1];
            WORD(p->r2) = f->colors[2];
            WORD(p->r3) = f->colors[3];
            uv = f->uvs;
            HALF(p->u0) = uvs[uv & 0xFF];
            HALF(p->u1) = uvs[(uv & 0xFF00) >> 8];
            HALF(p->u2) = uvs[(uv & 0xFF0000) >> 16];
            HALF(p->u3) = uvs[uv >> 24];
            flags = *flag++;
            skin = skins[flags & 0xF];
            SET_SKIN(p);
            FIND_SQUARE();
            setPolyGT4(p);
            p->u0 += u;
            p->v0 += v;
            p->u1 += u;
            p->v1 += v;
            p->u2 += u;
            p->v2 += v;
            p->u3 += u;
            p->v3 += v;
            if (flags & 0x10) {
                setcode(p, 0x3E);
            }
        }

        count = part->tris_gt;
        for (i = 0; i < count; i++, packet += sizeof(POLY_GT3), face += sizeof(FaceGT3)) {
            FaceGT3 *f = (FaceGT3 *)face;
            POLY_GT3 *p = (POLY_GT3 *)packet;
            u8 flags;
            u32 skin, uv;
            s32 row;

            WORD(p->r0) = f->colors[0];
            WORD(p->r1) = f->colors[1];
            WORD(p->r2) = f->colors[2];
            uv = f->uvs;
            HALF(p->u0) = uvs[uv & 0xFF];
            HALF(p->u1) = uvs[(uv & 0xFF00) >> 8];
            HALF(p->u2) = uvs[(uv & 0xFF0000) >> 16];
            flags = *flag++;
            skin = skins[flags & 0xF];
            SET_SKIN(p);
            FIND_SQUARE();
            setPolyGT3(p);
            p->u0 += u;
            p->v0 += v;
            p->u1 += u;
            p->v1 += v;
            p->u2 += u;
            p->v2 += v;
            if (flags & 0x10) {
                setcode(p, 0x36);
            }
        }

        count = part->quads_ft;
        for (i = 0; i < count; i++, packet += sizeof(POLY_FT4), face += sizeof(FaceFT)) {
            FaceFT *f = (FaceFT *)face;
            POLY_FT4 *p = (POLY_FT4 *)packet;
            u8 flags;
            u32 skin, uv;
            s32 row;

            WORD(p->r0) = f->color;
            uv = f->uvs;
            HALF(p->u0) = uvs[uv & 0xFF];
            HALF(p->u1) = uvs[(uv & 0xFF00) >> 8];
            HALF(p->u2) = uvs[(uv & 0xFF0000) >> 16];
            HALF(p->u3) = uvs[uv >> 24];
            flags = *flag++;
            skin = skins[flags & 0xF];
            SET_SKIN(p);
            FIND_SQUARE();
            setPolyFT4(p);
            p->u0 += u;
            p->v0 += v;
            p->u1 += u;
            p->v1 += v;
            p->u2 += u;
            p->v2 += v;
            p->u3 += u;
            p->v3 += v;
            if (flags & 0x10) {
                setcode(p, 0x2E);
            }
        }

        count = part->tris_ft;
        for (i = 0; i < count; i++, packet += sizeof(POLY_FT3), face += sizeof(FaceFT)) {
            FaceFT *f = (FaceFT *)face;
            POLY_FT3 *p = (POLY_FT3 *)packet;
            u8 flags;
            u32 skin, uv;
            s32 row;

            WORD(p->r0) = f->color;
            uv = f->uvs;
            HALF(p->u0) = uvs[uv & 0xFF];
            HALF(p->u1) = uvs[(uv & 0xFF00) >> 8];
            HALF(p->u2) = uvs[(uv & 0xFF0000) >> 16];
            flags = *flag++;
            skin = skins[flags & 0xF];
            SET_SKIN(p);
            FIND_SQUARE();
            setPolyFT3(p);
            p->u0 += u;
            p->v0 += v;
            p->u1 += u;
            p->v1 += v;
            p->u2 += u;
            p->v2 += v;
            if (flags & 0x10) {
                setcode(p, 0x26);
            }
        }

        count = part->tris_f;
        for (i = 0; i < count; i++, packet += sizeof(POLY_F3), face += sizeof(FaceF)) {
            WORD(((POLY_F3 *)packet)->r0) = ((FaceF *)face)->color;
            setPolyF3(packet);
        }

        count = part->quads_f;
        for (i = 0; i < count; i++, packet += sizeof(POLY_F4), face += sizeof(FaceF)) {
            WORD(((POLY_F4 *)packet)->r0) = ((FaceF *)face)->color;
            setPolyF4(packet);
        }

        count = part->tris_g;
        for (i = 0; i < count; i++, packet += sizeof(POLY_G3), face += sizeof(FaceG3)) {
            WORD(((POLY_G3 *)packet)->r0) = ((FaceG3 *)face)->colors[0];
            WORD(((POLY_G3 *)packet)->r1) = ((FaceG3 *)face)->colors[1];
            WORD(((POLY_G3 *)packet)->r2) = ((FaceG3 *)face)->colors[2];
            setPolyG3(packet);
        }

        count = part->quads_g;
        for (i = 0; i < count; i++, packet += sizeof(POLY_G4), face += sizeof(FaceG4)) {
            WORD(((POLY_G4 *)packet)->r0) = ((FaceG4 *)face)->colors[0];
            WORD(((POLY_G4 *)packet)->r1) = ((FaceG4 *)face)->colors[1];
            WORD(((POLY_G4 *)packet)->r2) = ((FaceG4 *)face)->colors[2];
            WORD(((POLY_G4 *)packet)->r3) = ((FaceG4 *)face)->colors[3];
            setPolyG4(packet);
        }
    }
    return to + part->packets_size * 2;
}

/*
 * @routine highway 800B2760 ModelScale
 * WHAT IT DOES: Makes a model larger or smaller for good.
 * HOW: Scales the points of its parts, then the lengths of its bones, three at a time through the geometry
 *      processor and the rest one by one, then its animations.
 * Entry: the model, the scale, 4096 is one, a word that is handed on to the parts and animations. Exit: nothing.
 */
void ModelScale(Model *model, s16 scale, s32 how)
{
    MATRIX *matrix = (MATRIX *)0x1F800000;
    SVECTOR *in = (SVECTOR *)0x1F800020;
    VECTOR *out = (VECTOR *)0x1F800028;
    ModelPart *part;
    Animation *animation;
    Bone *bone;
    u32 i, count;

    part = (ModelPart *)(model->data + model->parts_at);
    count = model->parts;
    for (i = 0; i < count; i++) {
        ModelPartScale(&part[i], scale, how);
    }
    matrix->m[0][0] = scale;
    matrix->m[1][1] = scale;
    matrix->m[2][2] = scale;
    matrix->m[0][1] = matrix->m[0][2] = matrix->m[1][0] = matrix->m[1][2] = matrix->m[2][0] = matrix->m[2][1] =
        matrix->t[0] = matrix->t[1] = matrix->t[2] = 0;
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    bone = (Bone *)model->data;
    count = (u8)(model->bones / 3);
    for (i = 0; i < count; i++) {
        in->vx = bone[i * 3].length;
        in->vy = bone[i * 3 + 1].length;
        in->vz = bone[i * 3 + 2].length;
        gte_ldv0(in);
        gte_rt();
        gte_stlvnl(out);
        bone[i * 3].length = out->vx;
        bone[i * 3 + 1].length = out->vy;
        bone[i * 3 + 2].length = out->vz;
    }
    for (i = count * 3; i < model->bones; i++) {
        in->vx = bone[i].length;
        gte_ldv0(in);
        gte_rt();
        gte_stlvnl(out);
        bone[i].length = out->vx;
    }
    animation = (Animation *)(model->data + model->animations_at);
    count = model->animations;
    for (i = 0; i < count; i++) {
        ModelAnimationScale(&animation[i], scale, how);
    }
}
