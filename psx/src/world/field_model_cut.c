/* The same code as field/model_cut.c, with the addresses of world (tools/clone.py). */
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
#define SET_DIAGONAL(p, d) \
    (p)->m[0][0] = (p)->m[1][1] = (p)->m[2][2] = (d), \
    (p)->m[0][1] = (p)->m[0][2] = (p)->m[1][0] = (p)->m[1][2] = (p)->m[2][0] = (p)->m[2][1] = \
    (p)->t[0] = (p)->t[1] = (p)->t[2] = 0
typedef struct {
    s16 r, g, b;
    s16 end_r, end_g, end_b;        /* 0x06 */
    s16 step_r, step_g, step_b;     /* 0x0C */
    u8 all;                         /* 0x12  1: polygons that are not in the picture too */
    u8 done;                        /* 0x13 */
} TintFade;
typedef struct {
    u8 back[3];
    u8 colors[9];                   /* 0x03 */
    s16 directions[9];              /* 0x0C */
} LightSet;
typedef struct {
    s16 r, g, b, limit;
    s16 end_r, end_g, end_b, end_limit;     /* 0x08 */
    s16 step_r, step_g, step_b, step_limit; /* 0x10 */
    u8 how;                         /* 0x18 */
    u8 done;                        /* 0x19 */
} LimitFade;
typedef struct {
    s16 height;
    s16 r, g, b;                    /* 0x02  added to what is below */
    s16 picture;                    /* 0x08  0 to 3 */
    s16 timer;                      /* 0x0A */
    u8 how;                         /* 0x0C */
} Water;
typedef union {
    TintFade tint;
    LightSet lights;
    LimitFade limit;
    Water water;
    u8 size[60];
} EffectKept;
typedef struct { u8 step, model; } EffectCall;
typedef struct {
    EffectCall calls[16];           /* one for each model, from 1 */
    u8 data[32];                    /* 0x20  the bytes handed to an effect */
    EffectKept kept[1];             /* 0x40 */
} EffectState;
extern EffectState model_effect_state;
#define GET_SHORT(p, n) ((u16)((((p)[(n) + 1] << 8) & 0xFF00) | (p)[n]))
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
typedef struct {
    s16 x, y, z;                    /* 0x00  the way it faces, as the script gives it */
    s16 distance;                   /* 0x06 */
    s16 unit_x, unit_y, unit_z;     /* 0x08  the same way, 4096 long */
    s16 point_x, point_y, point_z;  /* 0x0E  one point on the plane */
    s16 turn[3][3];                 /* 0x14  turns the way it faces to straight up */
} CutPlane;
#define ONE_SQUARE 0x1000000        /* 4096 times 4096 */
s32 SquareRoot0(s32 value);
s32 VectorNormalSS(SVECTOR *from, SVECTOR *to);
MATRIX *TransposeMatrix(MATRIX *from, MATRIX *to);
void ModelPartDrawCut(ModelPart *part, SVECTOR *normal, MATRIX *flat, MATRIX *seen);
typedef struct { u8 point[4]; CVECTOR color[4]; u8 uv[4]; } FaceGT4;
typedef struct { u8 point[4]; CVECTOR color[3]; u8 uv[4]; } FaceGT3;
typedef struct { u8 point[4]; CVECTOR color; u8 uv[4]; } FaceFT4;
typedef struct { u8 point[4]; CVECTOR color; u8 uv[4]; } FaceFT3;
typedef struct { u8 point[4]; CVECTOR color; } FaceF3;
typedef struct { u8 point[4]; CVECTOR color; } FaceF4;
typedef struct { u8 point[4]; CVECTOR color[3]; } FaceG3;
typedef struct { u8 point[4]; CVECTOR color[4]; } FaceG4;
extern u8 world_model_ordering;
#define COUNT_1(counts) ((counts) & 0xFF)
#define COUNT_2(counts) (((counts) & 0xFF00) >> 8)
#define COUNT_3(counts) (((counts) >> 16) & 0xFF)
#define COUNT_4(counts) ((counts) >> 24)
#define gte_stsv(r) __asm__ volatile("mfc2 $12,$9;mfc2 $13,$10;mfc2 $14,$11;sh $12,0(%0);sh $13,2(%0);sh $14,4(%0)" : : "r"(r) : "$12", "$13", "$14", "memory")
typedef struct {
    s32 xy;
    u32 z;
    SVECTOR place;
} CutPoint;
extern CutPoint *cut_points;
extern u32 *model_ot;
#define gte_ldsxy3(a, b, c) __asm__ volatile("mtc2 %0,$12;mtc2 %2,$14;mtc2 %1,$13" : : "r"(a), "r"(b), "r"(c))
#define gte_ldsz3(a, b, c) __asm__ volatile("mtc2 %0,$17;mtc2 %1,$18;mtc2 %2,$19" : : "r"(a), "r"(b), "r"(c))
#define gte_getopz(r) __asm__ volatile("mfc2 %0,$24;nop" : "=r"(r))
#define gte_getotz(r) __asm__ volatile("mfc2 %0,$7;nop" : "=r"(r))
#define CORNER_1(corners) (&points[(corners) & 0xFF])
#define CORNER_2(corners) (&points[((corners) & 0xFF00) >> 8])
#define CORNER_3(corners) (&points[((corners) & 0xFF0000) >> 16])
#define CORNER_4(corners) (&points[(corners) >> 24])
#define PRESSED_3(a, b, c) ((a)->place.vz == 0 && (b)->place.vz == 0 && (c)->place.vz == 0)
#define PRESSED_4(a, b, c, d) (PRESSED_3(a, b, c) && (d)->place.vz == 0)
#define DRAW_TRIANGLES(PACKET, FACE) \
    for (i = 0; i < count; i++, packet += sizeof(PACKET), face += sizeof(FACE)) { \
        PACKET *polygon = (PACKET *)packet; \
        u32 corners = *(u32 *)face; \
        CutPoint *a = CORNER_1(corners); \
        CutPoint *b = CORNER_2(corners); \
        CutPoint *c = CORNER_3(corners); \
        s32 xy0 = a->xy; \
        s32 xy1 = b->xy; \
        s32 xy2 = c->xy; \
        s32 side, depth; \
        gte_ldsxy3(xy0, xy1, xy2); \
        gte_nclip(); \
        *(s32 *)&polygon->x0 = xy0; \
        *(s32 *)&polygon->x1 = xy1; \
        *(s32 *)&polygon->x2 = xy2; \
        gte_getopz(side); \
        if (side <= 0 || PRESSED_3(a, b, c)) { \
            setaddr(packet, 0); \
        } else { \
            gte_ldsz3(a->z, b->z, c->z); \
            gte_avsz3(); \
            gte_getotz(depth); \
            addPrim(&ot[depth], polygon); \
        } \
    }
#define DRAW_QUADS(PACKET, FACE, pressed) \
    for (i = 0; i < count; i++, packet += sizeof(PACKET), face += sizeof(FACE)) { \
        PACKET *polygon = (PACKET *)packet; \
        u32 corners = *(u32 *)face; \
        CutPoint *a = CORNER_1(corners); \
        CutPoint *b = CORNER_2(corners); \
        CutPoint *c = CORNER_3(corners); \
        CutPoint *d = CORNER_4(corners); \
        s32 xy0 = a->xy; \
        s32 xy1 = b->xy; \
        s32 xy2 = c->xy; \
        s32 xy3 = d->xy; \
        s32 side; \
        gte_ldsxy3(xy0, xy1, xy2); \
        gte_nclip(); \
        *(s32 *)&polygon->x0 = xy0; \
        *(s32 *)&polygon->x1 = xy1; \
        *(s32 *)&polygon->x2 = xy2; \
        *(s32 *)&polygon->x3 = xy3; \
        gte_getopz(side); \
        if (side <= 0 || pressed) { \
            setaddr(packet, 0); \
        } else { \
            addPrim(&ot[(a->z + b->z + c->z + d->z) >> 4], polygon); \
        } \
    }

/*
 * @routine world 800C4148 ModelCutAtPlane
 * WHAT IT DOES: Drawing kind 12: draws a model cut off at a plane.
 * HOW: Set up, it finds a point where the plane meets one of the axes, and the matrix that turns the way the plane
 *      faces to straight up: a turn about the axis that stands on both, by the angle between them. Then every call
 *      gives each part two matrices, one from its bone onto the plane, one from there back into the view, and draws
 *      it with them. The parts are put off, so that the model is not drawn a second time.
 * Entry: the model, the effect's bytes: 0 and the model's number, then the way the plane faces and its distance as
 *        four shorts; or 1 and the number. The first matrix of the model holds the view. Exit: 1 when it is set up, 0
 *        while it runs.
 */
s32 ModelCutAtPlane(Model *model, u8 *data)
{
    CutPlane *plane = (CutPlane *)&model_effect_state.kept[data[1]];

    switch (data[0]) {
    case 0: {
        SVECTOR *given = (SVECTOR *)0x1F800200;
        SVECTOR *unit = (SVECTOR *)0x1F800208;
        SVECTOR *point = (SVECTOR *)0x1F800210;
        SVECTOR *up = (SVECTOR *)0x1F800218;
        SVECTOR *across = (SVECTOR *)0x1F800220;
        SVECTOR *axis = (SVECTOR *)0x1F800228;
        s32 xx, yy, zz, xy, xz, yz, xs, ys, zs;
        s32 rest;
        s16 sine, cosine;
        ModelPart *parts;
        u32 i;

        plane->x = GET_SHORT(data, 2);
        plane->y = GET_SHORT(data, 4);
        plane->z = GET_SHORT(data, 6);
        plane->distance = GET_SHORT(data, 8);
        given->vx = plane->x;
        given->vy = plane->y;
        given->vz = plane->z;
        given->pad = 0;
        VectorNormalSS(given, unit);
        plane->unit_x = unit->vx;
        plane->unit_y = unit->vy;
        plane->unit_z = unit->vz;
        if (unit->vz != 0) {
            point->vx = point->vy = 0;
            point->vz = (plane->distance << 12) / unit->vz;
        } else if (unit->vy != 0) {
            point->vx = point->vz = 0;
            point->vy = (plane->distance << 12) / unit->vy;
        } else if (unit->vx != 0) {
            point->vy = point->vz = 0;
            point->vx = (plane->distance << 12) / unit->vx;
        } else {
            return 1;
        }
        plane->point_x = point->vx;
        plane->point_y = point->vy;
        plane->point_z = point->vz;
        up->vx = 0;
        up->vy = 0;
        up->vz = 4096;
        cosine = (unit->vx * up->vx + unit->vy * up->vy + unit->vz * up->vz) / 4096;
        across->vx = (unit->vy * up->vz - up->vy * unit->vz) / 4096;
        across->vy = (up->vx * unit->vz - unit->vx * up->vz) / 4096;
        across->vz = (unit->vx * up->vy - up->vx * unit->vy) / 4096;
        sine = SquareRoot0(across->vx * across->vx + across->vy * across->vy + across->vz * across->vz);
        VectorNormalSS(across, axis);
        if (axis->vx == 0 && axis->vy == 0 && axis->vz == 0) {
            plane->turn[0][0] = 4096;
            plane->turn[0][1] = 0;
            plane->turn[0][2] = 0;
            plane->turn[1][0] = 0;
            plane->turn[1][1] = 4096;
            plane->turn[1][2] = 0;
            plane->turn[2][0] = 0;
            plane->turn[2][1] = 0;
            plane->turn[2][2] = 4096;
        } else {
            xx = axis->vx * axis->vx;
            yy = axis->vy * axis->vy;
            zz = axis->vz * axis->vz;
            xy = axis->vx * axis->vy;
            xz = axis->vx * axis->vz;
            yz = axis->vy * axis->vz;
            xs = axis->vx * sine;
            ys = axis->vy * sine;
            zs = axis->vz * sine;
            rest = 4096 - cosine;
            plane->turn[0][0] = (xx + cosine * ((ONE_SQUARE - xx) / 4096)) / 4096;
            plane->turn[0][1] = (xy / 4096 * rest - zs) / 4096;
            plane->turn[0][2] = (xz / 4096 * rest + ys) / 4096;
            plane->turn[1][0] = (xy / 4096 * rest + zs) / 4096;
            plane->turn[1][1] = (yy + cosine * ((ONE_SQUARE - yy) / 4096)) / 4096;
            plane->turn[1][2] = (yz / 4096 * rest - xs) / 4096;
            plane->turn[2][0] = (xz / 4096 * rest - ys) / 4096;
            plane->turn[2][1] = (yz / 4096 * rest + xs) / 4096;
            plane->turn[2][2] = (zz + cosine * ((ONE_SQUARE - zz) / 4096)) / 4096;
        }
        parts = (ModelPart *)(model->data + model->parts_at);
        for (i = 0; i < model->parts; i++) {
            parts[i].on = 0;
        }
        break;
    }
    case 1: {
        SVECTOR *normal = (SVECTOR *)0x1F800200;
        MATRIX *move = (MATRIX *)0x1F800208;
        MATRIX *turn = (MATRIX *)0x1F800228;
        MATRIX *back = (MATRIX *)0x1F800248;
        MATRIX *flat = (MATRIX *)0x1F800268;
        MATRIX *seen = (MATRIX *)0x1F800288;
        MATRIX *matrices;
        ModelPart *parts;
        u32 i;

        parts = (ModelPart *)(model->data + model->parts_at);
        matrices = model->matrices;
        SET_DIAGONAL(move, 4096);
        turn->t[0] = turn->t[1] = turn->t[2] = 0;
        back->t[0] = back->t[1] = back->t[2] = 0;
        normal->vx = plane->unit_x;
        normal->vy = plane->unit_y;
        normal->vz = plane->unit_z;
        normal->pad = 0;
        for (i = 0; i < model->parts; i++) {
            move->t[0] = -plane->point_x;
            move->t[1] = -plane->point_y;
            move->t[2] = -plane->point_z;
            turn->m[0][0] = plane->turn[0][0];
            turn->m[0][1] = plane->turn[0][1];
            turn->m[0][2] = plane->turn[0][2];
            turn->m[1][0] = plane->turn[1][0];
            turn->m[1][1] = plane->turn[1][1];
            turn->m[1][2] = plane->turn[1][2];
            turn->m[2][0] = plane->turn[2][0];
            turn->m[2][1] = plane->turn[2][1];
            turn->m[2][2] = plane->turn[2][2];
            gte_CompMatrix(move, &matrices[parts[i].bone], flat);
            gte_CompMatrix(turn, flat, flat);
            move->t[0] = plane->point_x;
            move->t[1] = plane->point_y;
            move->t[2] = plane->point_z;
            TransposeMatrix(turn, back);
            gte_CompMatrix(matrices, move, seen);
            gte_CompMatrix(seen, back, seen);
            ModelPartDrawCut(&parts[i], normal, flat, seen);
        }
        return 0;
    }
    }
    return 1;
}

/*
 * @routine world 800C4FB4 ModelPartDrawCut
 * WHAT IT DOES: Draws one part of a model that is cut off at a plane.
 * HOW: Turns every point so that the plane is the ground, and presses the points that lie beyond it onto it; where
 *      the plane faces straight down, beyond is above. Then projects them and draws all polygons but those that show
 *      their back and those whose points were all pressed. Quads without a texture are left out by their first three
 *      points alone; the fourth is not looked at.
 * Entry: the part, the way the plane faces, the matrix onto the plane and the one from there into the view; the
 *        buffer in world_model_ordering, the ordering table in model_ot. Exit: nothing.
 */
void ModelPartDrawCut(ModelPart *part, SVECTOR *normal, MATRIX *flat, MATRIX *seen)
{
    u32 *ot = model_ot;
    CutPoint *points;
    u8 *face, *packet;
    u32 count, counts;
    u32 i;
    s32 down;

    gte_SetRotMatrix(flat);
    gte_SetTransMatrix(flat);
    count = part->points;
    face = part->data + 4;
    points = cut_points;
    down = 0;
    if (normal->vx == 0 && normal->vy == 0 && normal->vz == -4096) {
        down = 1;
    }
    for (i = 0; i < count; i++) {
        gte_ldv0(face);
        gte_rt();
        face += sizeof(SVECTOR);
        gte_stsv(&points[i].place);
        if (down) {
            if (points[i].place.vz > 0) {
                points[i].place.vz = 0;
            }
        } else {
            if (points[i].place.vz < 0) {
                points[i].place.vz = 0;
            }
        }
    }
    gte_SetRotMatrix(seen);
    gte_SetTransMatrix(seen);
    for (i = 0; i < count; i++) {
        gte_ldv0(&points[i].place);
        gte_rtps();
        gte_stsxy(&points[i].xy);
        gte_stsz(&points[i].z);
    }
    packet = part->packets;
    if (world_model_ordering != 0) {
        packet += part->packets_size;
    }
    counts = *(u32 *)&part->quads_gt;
    count = COUNT_1(counts);
    DRAW_QUADS(POLY_GT4, FaceGT4, PRESSED_4(a, b, c, d));
    count = COUNT_2(counts);
    DRAW_TRIANGLES(POLY_GT3, FaceGT3);
    count = COUNT_3(counts);
    DRAW_QUADS(POLY_FT4, FaceFT4, PRESSED_4(a, b, c, d));
    count = COUNT_4(counts);
    DRAW_TRIANGLES(POLY_FT3, FaceFT3);
    counts = *(u32 *)&part->tris_f;
    count = COUNT_1(counts);
    DRAW_TRIANGLES(POLY_F3, FaceF3);
    count = COUNT_2(counts);
    DRAW_QUADS(POLY_F4, FaceF4, PRESSED_3(a, b, c));
    count = COUNT_3(counts);
    DRAW_TRIANGLES(POLY_G3, FaceG3);
    count = COUNT_4(counts);
    DRAW_QUADS(POLY_G4, FaceG4, PRESSED_3(a, b, c));
}
