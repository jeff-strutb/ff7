/* The same code as battle/effect_matrices.c, with the addresses of m_vahamut0 (tools/clone.py). */
#include "ff7.h"
typedef struct Node {
    MATRIX m;                           /* 0x00 */
    SVECTOR turn;                       /* 0x20 */
    SVECTOR place;                      /* 0x28 */
    struct Node *parent;                /* 0x30 */
} Node;
extern Node bahamut_zero_view;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 VectorNormal(VECTOR *v, VECTOR *result);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern MATRIX bahamut_zero_sprite_matrix;

/*
 * @routine m_vahamut0 801B0088 PlaceBahamutZeroSprite
 * WHAT IT DOES: Makes everything ready to draw a scaled picture that faces the camera at a point.
 * HOW: As PlaceBillboard, with a matrix of its own that holds only the scale, and hands it to the geometry processor.
 * Entry: the point, the scale, how far to move it. Exit: the matrix, which the next call writes over.
 */
MATRIX *PlaceBahamutZeroSprite(SVECTOR *place, s32 scale, s32 nearer)
{
    VECTOR way;
    s32 flag;

    bahamut_zero_sprite_matrix.m[0][0] = bahamut_zero_sprite_matrix.m[1][1] = bahamut_zero_sprite_matrix.m[2][2] = scale;
    SetRotMatrix(&bahamut_zero_view.m);
    SetTransMatrix(&bahamut_zero_view.m);
    RotTrans(place, (VECTOR *)bahamut_zero_sprite_matrix.t, &flag);
    if (nearer != 0) {
        VectorNormal((VECTOR *)bahamut_zero_sprite_matrix.t, &way);
        bahamut_zero_sprite_matrix.t[0] += nearer * way.vx >> 12;
        bahamut_zero_sprite_matrix.t[1] += nearer * way.vy >> 12;
        bahamut_zero_sprite_matrix.t[2] += nearer * way.vz >> 12;
    }
    SetRotMatrix(&bahamut_zero_sprite_matrix);
    SetTransMatrix(&bahamut_zero_sprite_matrix);
    return &bahamut_zero_sprite_matrix;
}
