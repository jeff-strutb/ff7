/* Drawing the models the submarines are put together from. */
#include "ff7.h"
#include "gte.h"
#include "player_and_torpedoes.h"
#include "submar_gte_more.h"

/* A part of a submarine; submar.h has it without its fields' names. */
typedef struct {
    SVECTOR *points;
    u32 *faces;                      /* three numbers of points, a byte each */
    s32 (*colours)[3];
    s32 faceCount;
} ModelPart;

/* What the drawing keeps in fast RAM. */
typedef struct {
    MATRIX turned;                   /* the part's matrix, seen from the camera */
    u32 *order;
    SVECTOR *points;
    u32 *faces;
    s32 (*colours)[3];
    s32 faceCount;
    s32 code;                        /* the packets' code beside their colour */
} ModelWork;

#define MODEL_WORK ((ModelWork *)0x1F800000)
#define TURNED_AT(row, column) ((s32)&MODEL_WORK->turned.m[row][column])

/* The turns about x and z of a model's angles, in the geometry processor. */
#define TURN_XZ(angles) \
    { \
        u32 pair; \
        s32 cosine; \
        s32 sine; \
        \
        pair = SINE_COSINE((angles).vx); \
        cosine = pair >> 16; \
        sine = pair & 0xFFFF; \
        gte_ldR11R12(4096); \
        gte_ldR13R21_0(); \
        pair = (-sine << 16) | cosine; \
        gte_ldR22R23(pair); \
        pair = sine << 16; \
        gte_ldR31R32(pair); \
        gte_ldR33(cosine); \
    } \
    { \
        u32 pair; \
        s32 cosine; \
        s32 sine; \
        \
        pair = SINE_COSINE((angles).vz); \
        sine = pair & 0xFFFF; \
        cosine = pair >> 16; \
        pair = cosine | (sine << 16); \
        gte_ldVXY0(pair); \
        gte_ldVZ0_0(); \
        sine = -sine; \
        cosine <<= 16; \
        sine &= 0xFFFF; \
        pair = cosine | sine; \
        gte_ldVXY1(pair); \
        gte_ldVZ1_0(); \
        gte_ldVXY2_0(); \
        gte_ldVZ2(4096); \
    } \
    TURN_COLUMNS()

/* The turn about y. */
#define TURN_Y(angles, cosine) \
    { \
        s32 sine; \
        \
        cosine = SINE_COSINE((angles).vy); \
        sine = cosine & 0xFFFF; \
        cosine >>= 16; \
        gte_ldR11R12(cosine); \
        gte_ldR13R21(sine); \
        gte_ldR22R23(4096); \
        sine = -sine; \
        sine &= 0xFFFF; \
        gte_ldR31R32(sine); \
        gte_ldR33(cosine); \
    } \
    TURN_COLUMNS()

#define TURN_COLUMNS() \
    gte_rtv0(); \
    gte_getcolumn(); \
    gte_rtv1(); \
    gte_packcolumn(); \
    gte_ldcolumn0(); \
    gte_getcolumn(); \
    gte_rtv2(); \
    gte_packcolumn(); \
    gte_ldcolumn1(); \
    gte_getcolumn(); \
    gte_packcolumn(); \
    gte_ldcolumn2()

/*
 * @routine submar 800ABA8C SubModelMatrix
 * WHAT IT DOES: Works out the matrix of a model from its angles, seen from the camera.
 * HOW: The turn about z goes through the turn about x, through the turn about y and through the camera's matrix. The
 *      drawing of the parts does the same in place, so nothing is known to call this.
 * Entry: the angles, 4096 to a full turn; where the matrix goes. Exit: the matrix, without its shift.
 */
void SubModelMatrix(SVECTOR *angles, MATRIX *matrix)
{
    u32 value;                       /* the cosine of the last turn, then the camera's matrix */

    TURN_XZ(*angles);
    TURN_Y(*angles, value);
    value = (u32)&sub_camera_matrix;
    gte_SetRotMatrix(value);
    gte_rtv0();
    gte_getcolumn();
    gte_rtv1();
    gte_stcolumn0(matrix);
    gte_getcolumn();
    gte_rtv2();
    gte_stcolumn1(matrix);
    gte_getcolumn();
    gte_stcolumn2(matrix);
}

/* Turns the columns once more and keeps them in fast RAM. */
#define KEEP_COLUMNS(matrix) \
    { \
        gte_rtv0(); \
        gte_getcolumn(); \
        gte_rtv1(); \
        gte_stfirst_fast((matrix).m[0][0], TURNED_AT(1, 0), TURNED_AT(2, 0)); \
        gte_getcolumn(); \
        gte_rtv2(); \
        gte_stcolumn_fast(TURNED_AT(0, 1), TURNED_AT(1, 1), TURNED_AT(2, 1)); \
        gte_getcolumn(); \
        gte_stcolumn_fast(TURNED_AT(0, 2), TURNED_AT(1, 2), TURNED_AT(2, 2)); \
    }

/* Sets the turn and the shift of the geometry processor from a matrix. */
extern __inline__ void SetTurn(MATRIX *matrix)
{
    gte_SetRotMatrix(matrix);
}

extern __inline__ void SetShift(MATRIX *matrix)
{
    gte_SetTransMatrix(matrix);
}

/* The place of a point, by its number. */
#define POINT_AT(points, number) ((SVECTOR *)((number) * sizeof(SVECTOR) + (u32)(points)))

/*
 * @routine submar 800ABD4C SubModelDraw
 * WHAT IT DOES: Draws a part of a submarine at the place and angles in sub_model_place and sub_model_turn.
 * HOW: The part's matrix is worked out in fast RAM. Its faces are shaded triangles with fixed colours. The points of
 *      the next face are loaded while the one in hand is tested; those out of range, turned away or too deep are
 *      left out. The last face of the list is only loaded, not drawn.
 * Entry: where the packets go; the part. Exit: the packet after the last one.
 */
u8 *SubModelDraw(u8 *packets, SubModel *model)
{
    POLY_G3 *packet;
    ModelPart *part;
    ModelWork *work;
    s32 i;

    packet = (POLY_G3 *)packets;
    part = (ModelPart *)model;
    work = MODEL_WORK;
    TURN_XZ(sub_model_turn);
    {
        u32 cosine;

        TURN_Y(sub_model_turn, cosine);
    }
    SetTurn(&sub_camera_matrix);
    KEEP_COLUMNS(work->turned);
    SetShift(&sub_camera_matrix);
    gte_ldv0(&sub_model_place);
    gte_rtv0tr();
    gte_SetRotMatrix(&work->turned);
    gte_mvmac_tr();
    work->order = sub_order_tables[sub_draw_buffer];
    work->points = part->points;
    work->faces = part->faces;
    work->colours = part->colours;
    work->faceCount = part->faceCount;
    work->code = 0x30000000;
    {
        u32 face;
        SVECTOR *points;
        s32 x, y, z;

        points = work->points;
        face = *work->faces;
        y = points[face & 0xFF].vy;
        z = points[face & 0xFF].vz;
        x = (u16)points[face & 0xFF].vx | (y << 16);
        gte_ldVXY0(x);
        gte_ldVZ0(z);
        y = points[face >> 8 & 0xFF].vy;
        z = points[face >> 8 & 0xFF].vz;
        x = (u16)points[face >> 8 & 0xFF].vx | (y << 16);
        gte_ldVXY1(x);
        gte_ldVZ1(z);
        y = points[face >> 16 & 0xFF].vy;
        z = points[face >> 16 & 0xFF].vz;
        x = (u16)points[face >> 16 & 0xFF].vx | (y << 16);
        gte_ldVXY2(x);
        gte_ldVZ2(z);
        gte_nop();
    }
    i = 1;
    do {
        u32 face;
        SVECTOR *first, *second, *third;
        s32 firstXY, secondXY, thirdXY;
        s32 firstZ, secondZ, thirdZ;
        s32 flags;
        s32 facing;
        SVECTOR *points;

        gte_rtpt_b();
        face = work->faces[i];
        points = work->points;
        first = POINT_AT(points, face & 0xFF);
        second = POINT_AT(points, face >> 8 & 0xFF);
        third = POINT_AT(points, face >> 16 & 0xFF);
        firstXY = (u16)first->vx;
        secondXY = (u16)second->vx;
        firstXY |= first->vy << 16;
        thirdXY = (u16)third->vx;
        secondXY |= second->vy << 16;
        secondZ = second->vz;
        thirdXY |= third->vy << 16;
        firstZ = first->vz;
        thirdZ = third->vz;
        gte_getflg(flags);
        gte_nclip_b();
        gte_ldVXY0(firstXY);
        gte_ldVZ0(firstZ);
        gte_ldVXY1(secondXY);
        gte_ldVZ1(secondZ);
        gte_ldVXY2(thirdXY);
        gte_ldVZ2(thirdZ);
        if (flags >= 0) {
            gte_getopz(facing);
            gte_nop();
            if (facing > 0) {
                s32 *colours;
                s32 colour, next;
                s32 depth;

                gte_avsz3_b();
                colours = work->colours[i - 1];
                colour = work->code | colours[0];
                next = colours[1];
                WORD_OF(packet->r0) = colour;
                colour = colours[2];
                WORD_OF(packet->r1) = next;
                WORD_OF(packet->r2) = colour;
                gte_getotz(depth);
                gte_stsxy0_at(packet, 8);
                if (depth < ORDER_ENTRIES) {
                    u32 *entry;

                    gte_stsxy1_at(packet, 16);
                    gte_stsxy2_at(packet, 24);
                    entry = &work->order[depth];
                    packet->tag = LINK_TO(*entry) | 0x6000000;
                    *entry = LINK_TO(packet);
                    packet++;
                }
            }
        }
    } while (++i < work->faceCount);
    return (u8 *)packet;
}
