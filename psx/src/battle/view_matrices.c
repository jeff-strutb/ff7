/* The matrices that look at a scene: from a place and a turn, or from a place towards another. */
#include "ff7.h"

/* The macros of this library version bring the address into $12, and each word of assembly is a statement of its own. */
#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_SetTurn(m) gte_Address12(m); \
    GTE("lw $13,0($12)"); GTE("lw $14,4($12)"); GTE("ctc2 $13,$0"); GTE("ctc2 $14,$1"); \
    GTE("lw $13,8($12)"); GTE("lw $14,12($12)"); GTE("lw $15,16($12)"); \
    GTE("ctc2 $13,$2"); GTE("ctc2 $14,$3"); GTE("ctc2 $15,$4")
#define gte_LoadPlace(v) gte_Address12(v); GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)")
#define gte_TurnPlace() GTE("nop"); GTE("nop"); GTE("cop2 0x0486012")
#define gte_StoreVector(v) gte_Address12(v); \
    GTE("swc2 $25,0($12)"); GTE("swc2 $26,4($12)"); GTE("swc2 $27,8($12)")
/* The outer product of two vectors. */
#define gte_LoadFirst(v) gte_Address12(v); \
    GTE("lw $13,0($12)"); GTE("lw $14,4($12)"); GTE("ctc2 $13,$0"); \
    GTE("lw $15,8($12)"); GTE("ctc2 $14,$2"); GTE("ctc2 $15,$4")
#define gte_LoadSecond(v) gte_Address12(v); \
    GTE("lwc2 $11,8($12)"); GTE("lwc2 $9,0($12)"); GTE("lwc2 $10,4($12)")
#define gte_OuterProduct() GTE("nop"); GTE("nop"); GTE("cop2 0x178000C")

extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern s32 VectorNormal(VECTOR *v, VECTOR *result);

/*
 * @routine battle 800D8468 CopyPsxMatrix
 * WHAT IT DOES: Copies a matrix. Nothing is known to call it.
 * HOW: The nine parts of the turn column by column, then the place.
 * Entry: where to, where from. Exit: the copy.
 */
void CopyPsxMatrix(MATRIX *to, MATRIX *from)
{
    to->m[0][0] = from->m[0][0];
    to->m[1][0] = from->m[1][0];
    to->m[2][0] = from->m[2][0];
    to->m[0][1] = from->m[0][1];
    to->m[1][1] = from->m[1][1];
    to->m[2][1] = from->m[2][1];
    to->m[0][2] = from->m[0][2];
    to->m[1][2] = from->m[1][2];
    to->m[2][2] = from->m[2][2];
    to->t[0] = from->t[0];
    to->t[1] = from->t[1];
    to->t[2] = from->t[2];
}

/*
 * @routine battle 800D84F8 BuildTurnedCameraMatrix
 * WHAT IT DOES: Builds the view from a place with a given turn. Nothing is known to call it.
 * HOW: The turn becomes the matrix. The place, turned by it and taken with the other sign, is the matrix's place.
 * Entry: the matrix to fill, the place, the turn. Exit: the matrix; the geometry processor keeps its turn.
 */
void BuildTurnedCameraMatrix(MATRIX *view, SVECTOR *place, SVECTOR *turn)
{
    RotMatrix(turn, view);
    gte_SetTurn(view);
    gte_LoadPlace(place);
    gte_TurnPlace();
    gte_StoreVector(view->t);
    view->t[0] = -view->t[0];
    view->t[1] = -view->t[1];
    view->t[2] = -view->t[2];
}

/*
 * @routine battle 800D85B0 BuildCameraMatrix
 * WHAT IT DOES: Builds the view from one place towards another.
 * HOW: The way to the target gives the third row. Its outer product with the direction up gives the first row, and the
 *      product of those two the second. When the depths of the way and of the direction up are equal, the way's is
 *      made one larger. The eye, turned by the matrix and taken with the other sign, is the matrix's place.
 * Entry: the matrix to fill, the eye, the target, the direction up. Exit: the matrix; the geometry processor keeps
 *        its turn.
 */
void BuildCameraMatrix(MATRIX *view, SVECTOR *eye, SVECTOR *target, VECTOR *up)
{
    VECTOR direction;
    VECTOR side;
    VECTOR down;
    VECTOR forward;

    direction.vx = target->vx - eye->vx;
    direction.vy = target->vy - eye->vy;
    direction.vz = target->vz - eye->vz;
    VectorNormal(&direction, &forward);
    if (forward.vz == up->vz) {
        forward.vz++;
    }
    gte_LoadFirst(&forward);
    gte_LoadSecond(up);
    gte_OuterProduct();
    gte_StoreVector(&direction);
    VectorNormal(&direction, &side);
    gte_LoadFirst(&forward);
    gte_LoadSecond(&side);
    gte_OuterProduct();
    gte_StoreVector(&direction);
    VectorNormal(&direction, &down);
    view->m[0][0] = side.vx;
    view->m[0][1] = side.vy;
    view->m[0][2] = side.vz;
    view->m[1][0] = down.vx;
    view->m[1][1] = down.vy;
    view->m[1][2] = down.vz;
    view->m[2][0] = forward.vx;
    view->m[2][1] = forward.vy;
    view->m[2][2] = forward.vz;
    gte_SetTurn(view);
    gte_LoadPlace(eye);
    gte_TurnPlace();
    gte_StoreVector(view->t);
    view->t[0] = -view->t[0];
    view->t[1] = -view->t[1];
    view->t[2] = -view->t[2];
}

/*
 * @routine battle 800D87EC BuildLookAtMatrix
 * WHAT IT DOES: Builds the matrix that turns a thing from one place towards another. Nothing is known to call it.
 * HOW: As the routine before it, but the place keeps its sign.
 * Entry: the matrix to fill, the first place, the second, the direction up. Exit: the matrix; the geometry processor
 *        keeps its turn.
 */
void BuildLookAtMatrix(MATRIX *view, SVECTOR *eye, SVECTOR *target, VECTOR *up)
{
    VECTOR direction;
    VECTOR side;
    VECTOR down;
    VECTOR forward;

    direction.vx = target->vx - eye->vx;
    direction.vy = target->vy - eye->vy;
    direction.vz = target->vz - eye->vz;
    VectorNormal(&direction, &forward);
    if (forward.vz == up->vz) {
        forward.vz++;
    }
    gte_LoadFirst(&forward);
    gte_LoadSecond(up);
    gte_OuterProduct();
    gte_StoreVector(&direction);
    VectorNormal(&direction, &side);
    gte_LoadFirst(&forward);
    gte_LoadSecond(&side);
    gte_OuterProduct();
    gte_StoreVector(&direction);
    VectorNormal(&direction, &down);
    view->m[0][0] = side.vx;
    view->m[0][1] = side.vy;
    view->m[0][2] = side.vz;
    view->m[1][0] = down.vx;
    view->m[1][1] = down.vy;
    view->m[1][2] = down.vz;
    view->m[2][0] = forward.vx;
    view->m[2][1] = forward.vy;
    view->m[2][2] = forward.vz;
    gte_SetTurn(view);
    gte_LoadPlace(eye);
    gte_TurnPlace();
    gte_StoreVector(view->t);
}

/*
 * @routine battle 800D8A04 ViewMatrixNothing
 * WHAT IT DOES: Nothing. Nothing is known to call it.
 * HOW: Empty.
 * Entry: nothing. Exit: nothing.
 */
void ViewMatrixNothing(void)
{
}

/*
 * @routine battle 800D8A0C GetAbsoluteValue
 * WHAT IT DOES: Gives the size of a number without its sign. Nothing is known to call it.
 * HOW: Turns a number below 0 round.
 * Entry: the number. Exit: its size.
 */
s32 GetAbsoluteValue(s32 value)
{
    s32 size;

    size = value;
    if (size < 0) {
        size = -size;
    }
    return size;
}

#ifndef JAPAN
/*
 * @us-routine battle 800D8A24 ViewMatrixNothingToo
 * WHAT IT DOES: Nothing. Nothing is known to call it.
 * HOW: Empty.
 * Entry: nothing. Exit: nothing.
 */
void ViewMatrixNothingToo(void)
{
}
#endif
