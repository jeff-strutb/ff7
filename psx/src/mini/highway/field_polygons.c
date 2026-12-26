/* The same code as field/field_polygons.c, with the addresses of highway (tools/clone.py). */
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
#define gte_ldclmv(r) __asm__ volatile("lhu $12,0(%0);lhu $13,6(%0);lhu $14,12(%0);mtc2 $12,$9;mtc2 $13,$10;mtc2 $14,$11" : : "r"(r) : "$12", "$13", "$14")
#define gte_stclmv(r) __asm__ volatile("mfc2 $12,$9;mfc2 $13,$10;mfc2 $14,$11;sh $12,0(%0);sh $13,6(%0);sh $14,12(%0)" : : "r"(r) : "$12", "$13", "$14", "memory")
#define gte_ldlv0(r) __asm__ volatile("lhu $13,4(%0);lhu $12,0(%0);sll $13,$13,16;or $12,$12,$13;mtc2 $12,$0;lwc2 $1,8(%0)" : : "r"(r) : "$12", "$13")
void ModelPartDraw(ModelPart *part);
typedef struct { s32 xy, z; } ScreenPoint;
#define gte_ldv3l(r) __asm__ volatile("lwc2 $0,0(%0);lwc2 $1,4(%0);lwc2 $2,8(%0);lwc2 $3,12(%0);lwc2 $4,16(%0);lwc2 $5,20(%0)" : : "r"(r))
#define gte_stpoint3(r) __asm__ volatile("swc2 $12,0(%0);swc2 $13,8(%0);swc2 $14,16(%0);swc2 $17,4(%0);swc2 $18,12(%0);swc2 $19,20(%0)" : : "r"(r) : "memory")
#define gte_stpoint(r) __asm__ volatile("swc2 $14,0(%0);swc2 $19,4(%0)" : : "r"(r) : "memory")
#define gte_ldsxy3(a, b, c) __asm__ volatile("mtc2 %0,$12;mtc2 %2,$14;mtc2 %1,$13" : : "r"(a), "r"(b), "r"(c))
#define gte_ldz3(a, b, c) __asm__ volatile("lwc2 $17,4(%0);lwc2 $18,4(%1);lwc2 $19,4(%2)" : : "r"(a), "r"(b), "r"(c))
#define gte_nclip_now() __asm__ volatile("cop2 0x1400006")
#define gte_avsz3_now() __asm__ volatile("cop2 0x158002D")
#define gte_getopz(r) __asm__ volatile("mfc2 %0,$24;nop" : "=r"(r))
#define gte_getotz(r) __asm__ volatile("mfc2 %0,$7;nop" : "=r"(r))
extern u8 chase_frame_parity;
extern u32 *model_ot;
typedef struct { s16 sin, cos; } SinCos;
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
#define COPY_WORD(to, from, n) ((s32 *)(to))[n] = ((s32 *)(from))[n]
#define COPY_4(to, from) \
    COPY_WORD(to, from, 0); COPY_WORD(to, from, 1); COPY_WORD(to, from, 2); COPY_WORD(to, from, 3)
#define COPY_8(to, from) COPY_4(to, from); \
    COPY_WORD(to, from, 4); COPY_WORD(to, from, 5); COPY_WORD(to, from, 6); COPY_WORD(to, from, 7)
typedef struct {
    s32 flags;                  /* 0x00  1: take the moves of the animation, 2: turn and place the model */
    u8 unk04[8];
    s16 *moves;                 /* 0x0C */
    s16 *places;                /* 0x10 */
    u8 unk14[0x20 - 0x14];
    MATRIX pose[1];             /* 0x20 */
} PoseWork;
typedef struct {
    u8 flags;
    u8 turn_x, turn_y, turn_z;
    u8 move_x, move_y, move_z;
    u8 unk07;
} BoneTrack;
#define gte_ldcolumn(x, y, z) __asm__ volatile("mtc2 %0,$9;mtc2 %1,$10;mtc2 %2,$11" : : "r"(x), "r"(y), "r"(z))
extern SinCos sine_table[];

/*
 * @behaves highway 800B12B0 ModelDraw
 * WHAT IT DOES: Draws every part of a model.
 * HOW: Sets each part's bone matrix in the geometry processor. While a drawing effect runs, the bones are without
 *      the view, and the first matrix, which holds it, is multiplied in first. The original is assembly: its frame
 *      of 0x3C bytes is not one the compiler makes.
 * Entry: the model. Exit: nothing.
 */
void ModelDraw(Model *model)
{
    MATRIX *work = (MATRIX *)0x1F800000;
    MATRIX *matrices, *bone;
    ModelPart *part;
    u32 i;

    if (model->on != 0) {
        part = (ModelPart *)(model->data + model->parts_at);
        matrices = model->matrices;
        for (i = 0; i < model->parts; i++, part++) {
            if (part->on != 0) {
                bone = &matrices[part->bone];
                if (model->effect != -1) {
                    gte_SetRotMatrix(matrices);
                    gte_SetTransMatrix(matrices);
                    gte_ldclmv(&bone->m[0][0]);
                    gte_rtir();
                    gte_stclmv(&work->m[0][0]);
                    gte_ldclmv(&bone->m[0][1]);
                    gte_rtir();
                    gte_stclmv(&work->m[0][1]);
                    gte_ldclmv(&bone->m[0][2]);
                    gte_rtir();
                    gte_stclmv(&work->m[0][2]);
                    gte_ldlv0(bone->t);
                    gte_rt();
                    gte_stlvl(work->t);
                    gte_SetRotMatrix(work);
                    gte_SetTransMatrix(work);
                } else {
                    gte_SetRotMatrix(bone);
                    gte_SetTransMatrix(bone);
                }
                ModelPartDraw(part);
            }
        }
    }
}

/*
 * @behaves highway 800B1550 ModelPartDraw
 * WHAT IT DOES: Draws one part of a model.
 * HOW: Projects all its points to fast RAM, then fills in the corners of the packets, kind by kind. A polygon that
 *      shows its back is left out of the ordering table; the others go in at their mean depth. The original is
 *      assembly: what the compiler makes of plain loops, reworked by hand. The step of the pointer to the last corner
 *      was moved up into the geometry processor's delay, with 0x34 taken off the offset behind it, the next polygon's
 *      word is loaded ahead, and one shift is left whose result nothing reads.
 * Entry: the part; the matrix is in the geometry processor, the buffer in chase_frame_parity, the ordering table in
 *        model_ot. Exit: nothing.
 */
void ModelPartDraw(ModelPart *part)
{
    ScreenPoint *points = (ScreenPoint *)0x1F800008;
    u32 count;
    u32 *ot = model_ot;
    u32 low, tag, self, high;
    u32 counts;
    u32 number = part->points;
    u32 i = 0;
    ScreenPoint *point = (ScreenPoint *)0x1F800008;
    u8 *face = part->data + 4;
    ScreenPoint *a, *b, *c, *d;
    u32 next, head, corners;
    s32 xy0, xy1, xy2, xy3;
    s32 z0, z1, z2, z3;
    s32 facing, depth;
    s32 *last;
    u8 *packet;

    count = (u8)(number / 3);
    while (i < count) {
        gte_ldv3l(face);
        gte_rtpt();
        face += 24;
        i++;
        gte_stpoint3(point);
        point += 3;
    }
    for (i = count * 3; i < number; ) {
        gte_ldv0(face);
        gte_rtps();
        face += 8;
        i++;
        gte_stpoint(point);
        point++;
    }
    packet = part->packets;
    if (chase_frame_parity != 0) {
        packet += part->packets_size;
    }
    counts = *(u32 *)&part->quads_gt;
    high = 0xFF000000;
    low = 0xFFFFFF;

    count = counts & 0xFF;
    last = (s32 *)&((POLY_GT4 *)packet)->x3;
    for (i = 0; i < count; packet += sizeof(POLY_GT4)) {
        corners = *(u32 *)face;
        a = &points[corners & 0xFF];
        b = &points[(corners & 0xFF00) >> 8];
        c = &points[corners >> 16 & 0xFF];
        d = &points[corners >> 24];
        xy0 = a->xy;
        xy1 = b->xy;
        xy2 = c->xy;
        gte_ldsxy3(xy0, xy1, xy2);
        i++;
        face += 24;
        gte_nclip_now();
        tag = *(u32 *)packet;
        last[-9] = xy0;
        last[-6] = xy1;
        last[-3] = xy2;
        head = tag & high;
        last += sizeof(POLY_GT4) / 4;
        gte_getopz(facing);
        if (facing <= 0) {
            *(u32 *)packet = head;
        } else {
            xy3 = d->xy;
            z0 = a->z;
            last[-(s32)(sizeof(POLY_GT4) / 4)] = xy3;
            z1 = b->z;
            z2 = c->z;
            z3 = d->z;
            depth = (z0 + z1 + z2 + z3) / 16;
            next = ot[depth];
            *(u32 *)packet = head | (next & low);
            ot[depth] = (next & high) | ((u32)packet & low);
        }
    }

    count = (counts & 0xFF00) >> 8;
    i = 0;
    if (count != 0) {
        last = (s32 *)&((POLY_GT3 *)packet)->x2;
        corners = *(u32 *)face;
        do {
            a = &points[corners & 0xFF];
            b = &points[(corners & 0xFF00) >> 8];
            c = &points[corners >> 16 & 0xFF];
            xy0 = a->xy;
            xy1 = b->xy;
            xy2 = c->xy;
            gte_ldsxy3(xy0, xy1, xy2);
            i++;
            face += 20;
            gte_nclip_now();
            tag = *(u32 *)packet;
            last[-6] = xy0;
            last[-3] = xy1;
            last[0] = xy2;
            last += sizeof(POLY_GT3) / 4;
            gte_getopz(facing);
            if (facing <= 0) {
                *(u32 *)packet = tag & high;
                corners = *(u32 *)face;
            } else {
                gte_ldz3(a, b, c);
                gte_avsz3();
                corners = *(u32 *)face;
                head = tag & high;
                self = (u32)packet & low;
                gte_getotz(depth);
                next = ot[depth];
                *(u32 *)packet = head | (next & low);
                ot[depth] = (next & high) | self;
            }
            packet += sizeof(POLY_GT3);
        } while (i < count);
    }

    count = (counts & 0xFF0000) >> 16;
    last = (s32 *)&((POLY_FT4 *)packet)->x3;
    for (i = 0; i < count; packet += sizeof(POLY_FT4)) {
        corners = *(u32 *)face;
        a = &points[corners & 0xFF];
        b = &points[(corners & 0xFF00) >> 8];
        c = &points[corners >> 16 & 0xFF];
        d = &points[corners >> 24];
        xy0 = a->xy;
        xy1 = b->xy;
        xy2 = c->xy;
        gte_ldsxy3(xy0, xy1, xy2);
        i++;
        face += 12;
        gte_nclip_now();
        tag = *(u32 *)packet;
        last[-6] = xy0;
        last[-4] = xy1;
        last[-2] = xy2;
        head = tag & high;
        last += sizeof(POLY_FT4) / 4;
        gte_getopz(facing);
        if (facing <= 0) {
            *(u32 *)packet = head;
        } else {
            xy3 = d->xy;
            z0 = a->z;
            last[-(s32)(sizeof(POLY_FT4) / 4)] = xy3;
            z1 = b->z;
            z2 = c->z;
            z3 = d->z;
            depth = (z0 + z1 + z2 + z3) / 16;
            next = ot[depth];
            *(u32 *)packet = head | (next & low);
            ot[depth] = (next & high) | ((u32)packet & low);
        }
    }

    count = counts >> 24;
    i = 0;
    if (count != 0) {
        last = (s32 *)&((POLY_FT3 *)packet)->x2;
        corners = *(u32 *)face;
        do {
            a = &points[corners & 0xFF];
            b = &points[(corners & 0xFF00) >> 8];
            c = &points[corners >> 16 & 0xFF];
            xy0 = a->xy;
            xy1 = b->xy;
            xy2 = c->xy;
            gte_ldsxy3(xy0, xy1, xy2);
            i++;
            face += 12;
            gte_nclip_now();
            tag = *(u32 *)packet;
            last[-4] = xy0;
            last[-2] = xy1;
            last[0] = xy2;
            last += sizeof(POLY_FT3) / 4;
            gte_getopz(facing);
            if (facing <= 0) {
                *(u32 *)packet = tag & high;
                corners = *(u32 *)face;
            } else {
                gte_ldz3(a, b, c);
                head = tag & high;
                self = (u32)packet & low;
                gte_avsz3_now();
                corners = *(u32 *)face;
                gte_getotz(depth);
                next = ot[depth];
                *(u32 *)packet = head | (next & low);
                ot[depth] = (next & high) | self;
            }
            packet += sizeof(POLY_FT3);
        } while (i < count);
    }

    counts = *(u32 *)&part->tris_f;
    count = counts & 0xFF;
    i = 0;
    if (count != 0) {
        last = (s32 *)&((POLY_F3 *)packet)->x2;
        corners = *(u32 *)face;
        do {
            a = &points[corners & 0xFF];
            b = &points[(corners & 0xFF00) >> 8];
            c = &points[corners >> 16 & 0xFF];
            xy0 = a->xy;
            xy1 = b->xy;
            xy2 = c->xy;
            gte_ldsxy3(xy0, xy1, xy2);
            i++;
            face += 8;
            gte_nclip_now();
            tag = *(u32 *)packet;
            last[-2] = xy0;
            last[-1] = xy1;
            last[0] = xy2;
            last += sizeof(POLY_F3) / 4;
            gte_getopz(facing);
            if (facing <= 0) {
                *(u32 *)packet = tag & high;
                corners = *(u32 *)face;
            } else {
                gte_ldz3(a, b, c);
                head = tag & high;
                self = (u32)packet & low;
                gte_avsz3_now();
                corners = *(u32 *)face;
                gte_getotz(depth);
                next = ot[depth];
                *(u32 *)packet = head | (next & low);
                ot[depth] = (next & high) | self;
            }
            packet += sizeof(POLY_F3);
        } while (i < count);
    }

    count = (counts & 0xFF00) >> 8;
    last = (s32 *)&((POLY_F4 *)packet)->x3;
    for (i = 0; i < count; packet += sizeof(POLY_F4)) {
        corners = *(u32 *)face;
        a = &points[corners & 0xFF];
        b = &points[(corners & 0xFF00) >> 8];
        c = &points[corners >> 16 & 0xFF];
        d = &points[corners >> 24];
        xy0 = a->xy;
        xy1 = b->xy;
        xy2 = c->xy;
        gte_ldsxy3(xy0, xy1, xy2);
        face += 8;
        i++;
        gte_nclip_now();
        tag = *(u32 *)packet;
        last[-3] = xy0;
        last[-2] = xy1;
        last[-1] = xy2;
        head = tag & high;
        last += sizeof(POLY_F4) / 4;
        gte_getopz(facing);
        if (facing <= 0) {
            *(u32 *)packet = head;
        } else {
            xy3 = d->xy;
            z0 = a->z;
            last[-(s32)(sizeof(POLY_F4) / 4)] = xy3;
            z1 = b->z;
            z2 = c->z;
            z3 = d->z;
            depth = (z0 + z1 + z2 + z3) / 16;
            next = ot[depth];
            *(u32 *)packet = head | (next & low);
            ot[depth] = (next & high) | ((u32)packet & low);
        }
    }

    count = (counts & 0xFF0000) >> 16;
    i = 0;
    if (count != 0) {
        last = (s32 *)&((POLY_G3 *)packet)->x2;
        corners = *(u32 *)face;
        do {
            a = &points[corners & 0xFF];
            b = &points[(corners & 0xFF00) >> 8];
            c = &points[corners >> 16 & 0xFF];
            xy0 = a->xy;
            xy1 = b->xy;
            xy2 = c->xy;
            gte_ldsxy3(xy0, xy1, xy2);
            i++;
            face += 16;
            gte_nclip_now();
            tag = *(u32 *)packet;
            last[-4] = xy0;
            last[-2] = xy1;
            last[0] = xy2;
            last += sizeof(POLY_G3) / 4;
            gte_getopz(facing);
            if (facing <= 0) {
                *(u32 *)packet = tag & high;
                corners = *(u32 *)face;
            } else {
                gte_ldz3(a, b, c);
                head = tag & high;
                self = (u32)packet & low;
                gte_avsz3_now();
                corners = *(u32 *)face;
                gte_getotz(depth);
                next = ot[depth];
                *(u32 *)packet = head | (next & low);
                ot[depth] = (next & high) | self;
            }
            packet += sizeof(POLY_G3);
        } while (i < count);
    }

    count = counts >> 24;
    last = (s32 *)&((POLY_G4 *)packet)->x3;
    for (i = 0; i < count; packet += sizeof(POLY_G4)) {
        corners = *(u32 *)face;
        a = &points[corners & 0xFF];
        b = &points[(corners & 0xFF00) >> 8];
        c = &points[corners >> 16 & 0xFF];
        d = &points[corners >> 24];
        xy0 = a->xy;
        xy1 = b->xy;
        xy2 = c->xy;
        gte_ldsxy3(xy0, xy1, xy2);
        i++;
        face += 20;
        gte_nclip_now();
        tag = *(u32 *)packet;
        last[-6] = xy0;
        last[-4] = xy1;
        last[-2] = xy2;
        head = tag & high;
        last += sizeof(POLY_G4) / 4;
        gte_getopz(facing);
        if (facing <= 0) {
            *(u32 *)packet = head;
        } else {
            xy3 = d->xy;
            z0 = a->z;
            last[-(s32)(sizeof(POLY_G4) / 4)] = xy3;
            z1 = b->z;
            z2 = c->z;
            z3 = d->z;
            depth = (z0 + z1 + z2 + z3) / 16;
            next = ot[depth];
            *(u32 *)packet = head | (next & low);
            ot[depth] = (next & high) | ((u32)packet & low);
        }
    }
}

/*
 * @behaves highway 800B1E98 ModelPose
 * WHAT IT DOES: Works out where all of a model's bones are in one picture of an animation.
 * HOW: Every bone hangs on its parent, whose matrix is already in fast RAM: its own turns are multiplied to it, y,
 *      then x, then z, and its place is the parent's length along z with the animation's moves. An angle or a move
 *      is either one number or an index of a row with one for each picture. Bones that carry a part get a copy of
 *      their matrix in the model's memory. The original is assembly, which weaves the turns' products into the
 *      geometry processor's delays.
 * Entry: the model, the view's matrix, the number of the animation, the picture; the first word of fast RAM holds the
 *        flags of PoseWork. Exit: the matrices of the model.
 */
void ModelPose(Model *model, MATRIX *root, s32 animation, s32 frame)
{
    PoseWork *work = (PoseWork *)0x1F800000;
    Animation *moves;
    BoneTrack *track;
    Bone *bone;
    MATRIX *own, *parent, *copy;
    u8 *turns;
    s32 sin_x, cos_x, sin_y, cos_y, sin_z, cos_z;
    s32 rx, ry, rz;
    s32 frames;
    s32 i;
    s32 row;

    if (model->on == 0) {
        return;
    }
    gte_SetRotMatrix(root);
    gte_SetTransMatrix(root);
    own = &work->pose[0];
    if (work->flags & 2) {
        gte_ldlv0(&model->x);
        gte_rt();
        gte_stlvl(own->t);
        sin_x = sine_table[model->angle_x].sin;
        cos_x = sine_table[model->angle_x].cos;
        sin_y = sine_table[model->angle_y].sin;
        cos_y = sine_table[model->angle_y].cos;
        sin_z = sine_table[model->angle_z].sin;
        cos_z = sine_table[model->angle_z].cos;
        gte_ldcolumn(-cos_x * sin_y >> 12, sin_x, -cos_x * cos_y >> 12);
        gte_rtir();
        gte_stclmv(&own->m[0][1]);
        rx = sin_x * sin_y >> 12;
        rz = sin_x * cos_y >> 12;
        gte_ldcolumn((sin_z * rx + cos_z * cos_y) >> 12, sin_z * cos_x >> 12, (sin_z * rz - cos_z * sin_y) >> 12);
        gte_rtir();
        gte_stclmv(&own->m[0][0]);
        gte_ldcolumn((cos_z * rx - sin_z * cos_y) >> 12, cos_z * cos_x >> 12, (cos_z * rz + sin_z * sin_y) >> 12);
        gte_rtir();
        gte_stclmv(&own->m[0][2]);
    } else {
        COPY_8(own, root);
    }
    moves = (Animation *)(model->data + model->animations_at) + animation;
    work->moves = (s16 *)(moves->data + moves->moves_at) + frame;
    work->places = (s16 *)(moves->data + moves->places_at);
    turns = moves->data + moves->turns_at + frame;
    track = (BoneTrack *)(moves->data + 4);
    frames = moves->frames;
    for (i = 0; i < model->bones; i++, track++) {
        bone = (Bone *)model->data + i;
        own = &work->pose[i + 1];
        parent = &work->pose[bone->parent + 1];
        if (bone->has_part != 0) {
            copy = &model->matrices[i];
        } else {
            copy = NULL;
        }
        own->t[2] = bone->length;
        gte_SetRotMatrix(parent);
        gte_SetTransMatrix(parent);
        rx = track->turn_x;
        ry = track->turn_y;
        rz = track->turn_z;
        if (track->flags & 1) {
            rx = turns[rx * frames];
        }
        if (track->flags & 2) {
            ry = turns[ry * frames];
        }
        if (track->flags & 4) {
            rz = turns[rz * frames];
        }
        sin_x = sine_table[rx].sin;
        cos_x = sine_table[rx].cos;
        sin_y = sine_table[ry].sin;
        cos_y = sine_table[ry].cos;
        sin_z = sine_table[rz].sin;
        cos_z = sine_table[rz].cos;
        gte_ldcolumn(cos_x * sin_y >> 12, -sin_x, cos_x * cos_y >> 12);
        gte_rtir();
        gte_stclmv(&own->m[0][2]);
        own->t[0] = 0;
        own->t[1] = 0;
        rx = sin_x * sin_y >> 12;
        rz = sin_x * cos_y >> 12;
        gte_ldcolumn((sin_z * rx + cos_z * cos_y) >> 12, sin_z * cos_x >> 12, (sin_z * rz - cos_z * sin_y) >> 12);
        gte_rtir();
        gte_stclmv(&own->m[0][0]);
        gte_ldcolumn((cos_z * rx - sin_z * cos_y) >> 12, cos_z * cos_x >> 12, (cos_z * rz + sin_z * sin_y) >> 12);
        gte_rtir();
        gte_stclmv(&own->m[0][1]);
        if (work->flags & 1) {
            if (track->flags & 0x40) {
                own->t[2] += work->moves[track->move_z * frames];
            } else if (track->move_z != 255) {
                own->t[2] += work->places[track->move_z];
            }
            if (track->flags & 0x10) {
                own->t[0] = work->moves[track->move_x * frames];
            } else if (track->move_x != 255) {
                own->t[0] = work->places[track->move_x];
            }
            if (track->flags & 0x20) {
                own->t[1] = work->moves[track->move_y * frames];
            } else if (track->move_y != 255) {
                own->t[1] = work->places[track->move_y];
            }
        }
        gte_ldlv0(own->t);
        gte_rt();
        gte_stlvl(own->t);
        if (copy != NULL) {
            for (row = 0; row < 3; row++) {
                copy->m[row][0] = own->m[row][0];
                copy->m[row][1] = own->m[row][1];
                copy->m[row][2] = own->m[row][2];
                copy->t[row] = own->t[row];
            }
        }
    }
}
