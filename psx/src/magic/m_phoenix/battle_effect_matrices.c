/* The same code as battle/effect_matrices.c, with the addresses of m_phoenix (tools/clone.py). */
#include "ff7.h"
typedef struct Node {
    MATRIX m;                           /* 0x00 */
    SVECTOR turn;                       /* 0x20 */
    SVECTOR place;                      /* 0x28 */
    struct Node *parent;                /* 0x30 */
} Node;
extern Node phoenix_view_matrix;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 VectorNormal(VECTOR *v, VECTOR *result);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern MATRIX phoenix_facing_matrix;

/*
 * @routine m_phoenix 801B179C SetPhoenixSpriteMatrix
 * WHAT IT DOES: Makes everything ready to draw a scaled picture that faces the camera at a point.
 * HOW: As PlaceBillboard, with a matrix of its own that holds only the scale, and hands it to the geometry processor.
 * Entry: the point, the scale, how far to move it. Exit: the matrix, which the next call writes over.
 */
MATRIX *SetPhoenixSpriteMatrix(SVECTOR *place, s32 scale, s32 nearer)
{
    VECTOR way;
    s32 flag;

    phoenix_facing_matrix.m[0][0] = phoenix_facing_matrix.m[1][1] = phoenix_facing_matrix.m[2][2] = scale;
    SetRotMatrix(&phoenix_view_matrix.m);
    SetTransMatrix(&phoenix_view_matrix.m);
    RotTrans(place, (VECTOR *)phoenix_facing_matrix.t, &flag);
    if (nearer != 0) {
        VectorNormal((VECTOR *)phoenix_facing_matrix.t, &way);
        phoenix_facing_matrix.t[0] += nearer * way.vx >> 12;
        phoenix_facing_matrix.t[1] += nearer * way.vy >> 12;
        phoenix_facing_matrix.t[2] += nearer * way.vz >> 12;
    }
    SetRotMatrix(&phoenix_facing_matrix);
    SetTransMatrix(&phoenix_facing_matrix);
    return &phoenix_facing_matrix;
}
