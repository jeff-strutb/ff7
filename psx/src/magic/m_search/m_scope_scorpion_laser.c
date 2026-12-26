/* The same code as magic/m_scope/scorpion_laser.c, with the addresses of m_search (tools/clone.py). */
#include "ff7.h"
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX battle_camera_matrix;
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);

/*
 * @routine m_search 801B008C SetSearchBillboardMatrix
 * WHAT IT DOES: Sets the view for something flat that faces the camera, turned and with a size. Nothing known reaches it.
 * HOW: Multiplies the size, the camera's matrix and the turn into one matrix. The camera's own place, set first, is replaced by 0 at
 *      the end. The first argument and 16 bytes of the stack are never used.
 * Entry: a number that is not used, the turn, the size with 0x1000 as 1. Exit: the matrix is loaded.
 */
void SetSearchBillboardMatrix(s32 unused, SVECTOR *turn, s16 size)
{
    MATRIX matrix;
    MATRIX result = { { { 0 } } };
    VECTOR unusedPlace;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    result.m[0][0] = result.m[1][1] = result.m[2][2] = size;
    MulMatrix(&result, &battle_camera_matrix);
    RotMatrixYXZ(turn, &matrix);
    MulMatrix(&result, &matrix);
    SetRotMatrix(&result);
    SetTransMatrix(&result);
}
