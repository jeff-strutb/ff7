/* The same code as battle/effect_matrices.c, with the addresses of m_odin2 (tools/clone.py). */
#include "ff7.h"
typedef struct Node {
    MATRIX m;                           /* 0x00 */
    SVECTOR turn;                       /* 0x20 */
    SVECTOR place;                      /* 0x28 */
    struct Node *parent;                /* 0x30 */
} Node;
extern Node odin_sword_view_matrix;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 VectorNormal(VECTOR *v, VECTOR *result);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern MATRIX odin_sword_billboard_matrix;
extern MATRIX *PlaceOdinSwordMist(SVECTOR *place, s32 nearer, MATRIX *m);

/*
 * @routine m_odin2 801B2200 PlaceOdinSwordBillboard
 * WHAT IT DOES: Makes everything ready to draw a scaled picture that faces the camera at a point.
 * HOW: As PlaceBillboard, with a matrix of its own that holds only the scale, and hands it to the geometry processor.
 * Entry: the point, the scale, how far to move it. Exit: the matrix, which the next call writes over.
 */
MATRIX *PlaceOdinSwordBillboard(SVECTOR *place, s32 scale, s32 nearer)
{
    VECTOR way;
    s32 flag;

    odin_sword_billboard_matrix.m[0][0] = odin_sword_billboard_matrix.m[1][1] = odin_sword_billboard_matrix.m[2][2] = scale;
    SetRotMatrix(&odin_sword_view_matrix.m);
    SetTransMatrix(&odin_sword_view_matrix.m);
    RotTrans(place, (VECTOR *)odin_sword_billboard_matrix.t, &flag);
    if (nearer != 0) {
        VectorNormal((VECTOR *)odin_sword_billboard_matrix.t, &way);
        odin_sword_billboard_matrix.t[0] += nearer * way.vx >> 12;
        odin_sword_billboard_matrix.t[1] += nearer * way.vy >> 12;
        odin_sword_billboard_matrix.t[2] += nearer * way.vz >> 12;
    }
    SetRotMatrix(&odin_sword_billboard_matrix);
    SetTransMatrix(&odin_sword_billboard_matrix);
    return &odin_sword_billboard_matrix;
}

/*
 * @routine m_odin2 801B231C PlaceOdinSwordMist
 * WHAT IT DOES: Sets the place of a matrix for a picture that faces the camera at a point.
 * HOW: The point goes through the camera. It can be moved along the line to the camera, so that the picture stands
 *      in front of what is there. The turn and scale of the matrix stay.
 * Entry: the point, how far to move it (less than 0 is nearer), the matrix. Exit: the matrix.
 */
MATRIX *PlaceOdinSwordMist(SVECTOR *place, s32 nearer, MATRIX *m)
{
    VECTOR way;
    s32 flag;

    SetRotMatrix(&odin_sword_view_matrix.m);
    SetTransMatrix(&odin_sword_view_matrix.m);
    RotTrans(place, (VECTOR *)m->t, &flag);
    if (nearer != 0) {
        VectorNormal((VECTOR *)m->t, &way);
        m->t[0] += nearer * way.vx >> 12;
        m->t[1] += nearer * way.vy >> 12;
        m->t[2] += nearer * way.vz >> 12;
    }
    return m;
}
