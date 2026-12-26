/* The same code as battle/effect_matrices.c, with the addresses of m_kujata (tools/clone.py). */
#include "ff7.h"
typedef struct Node {
    MATRIX m;                           /* 0x00 */
    SVECTOR turn;                       /* 0x20 */
    SVECTOR place;                      /* 0x28 */
    struct Node *parent;                /* 0x30 */
} Node;
extern Node summon_view;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 VectorNormal(VECTOR *v, VECTOR *result);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern MATRIX kjata_billboard_matrix;

/*
 * @routine m_kujata 801B0068 PlaceKjataBillboard
 * WHAT IT DOES: Makes everything ready to draw a scaled picture that faces the camera at a point.
 * HOW: As PlaceBillboard, with a matrix of its own that holds only the scale, and hands it to the geometry processor.
 * Entry: the point, the scale, how far to move it. Exit: the matrix, which the next call writes over.
 */
MATRIX *PlaceKjataBillboard(SVECTOR *place, s32 scale, s32 nearer)
{
    VECTOR way;
    s32 flag;

    kjata_billboard_matrix.m[0][0] = kjata_billboard_matrix.m[1][1] = kjata_billboard_matrix.m[2][2] = scale;
    SetRotMatrix(&summon_view.m);
    SetTransMatrix(&summon_view.m);
    RotTrans(place, (VECTOR *)kjata_billboard_matrix.t, &flag);
    if (nearer != 0) {
        VectorNormal((VECTOR *)kjata_billboard_matrix.t, &way);
        kjata_billboard_matrix.t[0] += nearer * way.vx >> 12;
        kjata_billboard_matrix.t[1] += nearer * way.vy >> 12;
        kjata_billboard_matrix.t[2] += nearer * way.vz >> 12;
    }
    SetRotMatrix(&kjata_billboard_matrix);
    SetTransMatrix(&kjata_billboard_matrix);
    return &kjata_billboard_matrix;
}
