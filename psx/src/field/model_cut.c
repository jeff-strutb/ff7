/* Cutting a model off at a plane. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

/* The plane at which a model is cut off. */
typedef struct {
    s16 x, y, z;                    /* 0x00  the way it faces, as the script gives it */
    s16 distance;                   /* 0x06 */
    s16 unit_x, unit_y, unit_z;     /* 0x08  the same way, 4096 long */
    s16 point_x, point_y, point_z;  /* 0x0E  one point on the plane */
    s16 turn[3][3];                 /* 0x14  turns the way it faces to straight up */
} CutPlane;

/* A point of the model: on the screen, how deep, and on the plane. */
typedef struct {
    s32 xy;
    u32 z;
    SVECTOR place;
} CutPoint;

extern CutPoint *cut_points;
extern u32 *model_ot;

#define ONE_SQUARE 0x1000000        /* 4096 times 4096 */

#define gte_ldsxy3(a, b, c) __asm__ volatile("mtc2 %0,$12;mtc2 %2,$14;mtc2 %1,$13" : : "r"(a), "r"(b), "r"(c))
#define gte_ldsz3(a, b, c) __asm__ volatile("mtc2 %0,$17;mtc2 %1,$18;mtc2 %2,$19" : : "r"(a), "r"(b), "r"(c))
#define gte_getopz(r) __asm__ volatile("mfc2 %0,$24;nop" : "=r"(r))
#define gte_getotz(r) __asm__ volatile("mfc2 %0,$7;nop" : "=r"(r))

s32 SquareRoot0(s32 value);
s32 VectorNormalSS(SVECTOR *from, SVECTOR *to);
MATRIX *TransposeMatrix(MATRIX *from, MATRIX *to);
void ModelPartDrawCut(ModelPart *part, SVECTOR *normal, MATRIX *flat, MATRIX *seen);

/*
 * @routine field 800B6B4C ModelCutAtPlane
 * WHAT IT DOES: Effect 12: draws a model cut off at a plane.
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

#define CORNER_1(corners) (&points[(corners) & 0xFF])
#define CORNER_2(corners) (&points[((corners) & 0xFF00) >> 8])
#define CORNER_3(corners) (&points[((corners) & 0xFF0000) >> 16])
#define CORNER_4(corners) (&points[(corners) >> 24])

/* A polygon whose points were all pressed onto the plane lies wholly beyond it. */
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
 * @routine field 800B79B8 ModelPartDrawCut
 * WHAT IT DOES: Draws one part of a model that is cut off at a plane.
 * HOW: Turns every point so that the plane is the ground, and presses the points that lie beyond it onto it; where
 *      the plane faces straight down, beyond is above. Then projects them and draws all polygons but those that show
 *      their back and those whose points were all pressed. Quads without a texture are left out by their first three
 *      points alone; the fourth is not looked at.
 * Entry: the part, the way the plane faces, the matrix onto the plane and the one from there into the view; the
 *        buffer in model_buffer, the ordering table in model_ot. Exit: nothing.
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
    if (model_buffer != 0) {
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
