/* Nodes and views: the matrix of a part, the view from one place to another, and steps toward a place. */
#include "ff7.h"
#include "gte.h"
#include "ending.h"
#include "ending_gte.h"

s32 RotMatrix(SVECTOR *angle, MATRIX *matrix);
s32 RotMatrixYXZ(SVECTOR *angle, MATRIX *matrix);
s32 ScaleMatrix(MATRIX *matrix, VECTOR *scale);
s32 MulMatrix2(MATRIX *parent, MATRIX *matrix);
s32 RotTrans(SVECTOR *from, s32 *to, s32 *flag);

/* The place of a view, turned into the view. The matrix gets the way back to the origin. */
#define TURN_PLACE(matrix, from) \
    gte_LoadRotation(matrix); \
    gte_LoadV0(from); \
    gte_rtv0(); \
    gte_StoreVector((matrix)->t)

/*
 * @routine ending 800A2934 NodeHang
 * WHAT IT DOES: Hangs a node on another one and sets it to its own size, unturned, at the origin.
 * HOW: The parent only knows the node that came last. For the top node the parent is 0 and the store goes to address 4.
 * Entry: the parent, the node. Exit: nothing.
 */
void NodeHang(Node *parent, Node *node)
{
    parent->child = node;
    node->parent = parent;
    node->scale.vx = node->scale.vy = node->scale.vz = node->scale.pad = ONE;
    node->angle.vx = node->angle.vy = node->angle.vz = node->angle.pad =
        node->position.vx = node->position.vy = node->position.vz = node->position.pad = 0;
}

/*
 * @routine ending 800A2974 ViewFromAngles
 * WHAT IT DOES: Makes the matrix of a view from a place and three angles.
 * HOW: The place, turned and with its sign changed, is the matrix's way. Nothing is known to reach it.
 * Entry: the matrix, the place, the angles. Exit: the matrix; the processor holds its rotation.
 */
void ViewFromAngles(MATRIX *matrix, SVECTOR *from, SVECTOR *angle)
{
    VECTOR unused;

    RotMatrix(angle, matrix);
    TURN_PLACE(matrix, from);
    matrix->t[0] = -matrix->t[0];
    matrix->t[1] = -matrix->t[1];
    matrix->t[2] = -matrix->t[2];
}

/*
 * @routine ending 800A2A2C ViewFromPlaces
 * WHAT IT DOES: Makes the matrix of a view from one place to another.
 * HOW: The way there is the third row, its outer product with the given upright the first, and that of those two the
 *      second. When the way is as deep as the upright it is changed by a hair.
 * Entry: the matrix, the viewer's place, the place looked at, the upright. Exit: the matrix; the processor holds its
 *      rotation.
 */
void ViewFromPlaces(MATRIX *matrix, SVECTOR *from, SVECTOR *to, VECTOR *down)
{
    VECTOR way;
    VECTOR across;
    VECTOR upright;
    VECTOR ahead;

    way.vx = to->vx - from->vx;
    way.vy = to->vy - from->vy;
    way.vz = to->vz - from->vz;
    VectorNormal(&way, &ahead);
    if (ahead.vz == down->vz) {
        ahead.vz++;
    }
    gte_LoadOuterFirst(&ahead);
    gte_LoadOuterSecond(down);
    gte_OuterProduct();
    gte_StoreVector(&way);
    VectorNormal(&way, &across);
    gte_LoadOuterFirst(&ahead);
    gte_LoadOuterSecond(&across);
    gte_OuterProduct();
    gte_StoreVector(&way);
    VectorNormal(&way, &upright);
    matrix->m[0][0] = across.vx;
    matrix->m[0][1] = across.vy;
    matrix->m[0][2] = across.vz;
    matrix->m[1][0] = upright.vx;
    matrix->m[1][1] = upright.vy;
    matrix->m[1][2] = upright.vz;
    matrix->m[2][0] = ahead.vx;
    matrix->m[2][1] = ahead.vy;
    matrix->m[2][2] = ahead.vz;
    TURN_PLACE(matrix, from);
    matrix->t[0] = -matrix->t[0];
    matrix->t[1] = -matrix->t[1];
    matrix->t[2] = -matrix->t[2];
}

/*
 * @routine ending 800A2C68 MatrixFromPlaces
 * WHAT IT DOES: Makes a matrix that looks from one place to another, and keeps the turned place in it.
 * HOW: As the routine before, but the place keeps its sign. Nothing is known to reach it.
 * Entry: the matrix, the first place, the place looked at, the upright. Exit: the matrix; the processor holds its
 *      rotation.
 */
void MatrixFromPlaces(MATRIX *matrix, SVECTOR *from, SVECTOR *to, VECTOR *down)
{
    VECTOR way;
    VECTOR across;
    VECTOR upright;
    VECTOR ahead;

    way.vx = to->vx - from->vx;
    way.vy = to->vy - from->vy;
    way.vz = to->vz - from->vz;
    VectorNormal(&way, &ahead);
    if (ahead.vz == down->vz) {
        ahead.vz++;
    }
    gte_LoadOuterFirst(&ahead);
    gte_LoadOuterSecond(down);
    gte_OuterProduct();
    gte_StoreVector(&way);
    VectorNormal(&way, &across);
    gte_LoadOuterFirst(&ahead);
    gte_LoadOuterSecond(&across);
    gte_OuterProduct();
    gte_StoreVector(&way);
    VectorNormal(&way, &upright);
    matrix->m[0][0] = across.vx;
    matrix->m[0][1] = across.vy;
    matrix->m[0][2] = across.vz;
    matrix->m[1][0] = upright.vx;
    matrix->m[1][1] = upright.vy;
    matrix->m[1][2] = upright.vz;
    matrix->m[2][0] = ahead.vx;
    matrix->m[2][1] = ahead.vy;
    matrix->m[2][2] = ahead.vz;
    TURN_PLACE(matrix, from);
}

/*
 * @routine ending 800A2E80 NodeMatrix
 * WHAT IT DOES: Works out a node's matrix from its angles, place and size, under its parent's.
 * HOW: At the end the place is turned once more with the parent's matrix, which is the way of the result. Nothing is
 *      known to reach it: the stars use the next routine.
 * Entry: the node; its parent's matrix is ready. Exit: the first word the library leaves for the flags.
 */
s32 NodeMatrix(Node *node)
{
    s32 flag;

    RotMatrix(&node->angle, &node->matrix);
    node->matrix.t[0] = node->position.vx;
    node->matrix.t[1] = node->position.vy;
    node->matrix.t[2] = node->position.vz;
    ScaleMatrix(&node->matrix, &node->scale);
    MulMatrix2(&node->parent->matrix, &node->matrix);
    SetRotMatrix(&node->parent->matrix);
    SetTransMatrix(&node->parent->matrix);
    RotTrans(&node->position, node->matrix.t, &flag);
    return flag;
}

/*
 * @routine ending 800A2F1C NodeMatrixUprightFirst
 * WHAT IT DOES: Works out a node's matrix like the routine before, with the turns in another order.
 * HOW: First the upright axis, then the one across, then the one ahead.
 * Entry: the node; its parent's matrix is ready. Exit: the first word the library leaves for the flags.
 */
s32 NodeMatrixUprightFirst(Node *node)
{
    s32 flag;

    RotMatrixYXZ(&node->angle, &node->matrix);
    node->matrix.t[0] = node->position.vx;
    node->matrix.t[1] = node->position.vy;
    node->matrix.t[2] = node->position.vz;
    ScaleMatrix(&node->matrix, &node->scale);
    MulMatrix2(&node->parent->matrix, &node->matrix);
    SetRotMatrix(&node->parent->matrix);
    SetTransMatrix(&node->parent->matrix);
    RotTrans(&node->position, node->matrix.t, &flag);
    return flag;
}

/*
 * @routine ending 800A2FB8 NodeStepToward
 * WHAT IT DOES: Works out a node's next step toward a place.
 * HOW: When it is less than two points away in every direction, the step is the rest of the way. Else it is the direction
 *      times the speed. Nothing is known to reach it: the figures use NodeStepOnScreen.
 * Entry: the node, the place, the place for the step, the speed, 4096 for one point. Exit: the step with 12 bits of
 *      fraction; 1 when it is the last one.
 */
s32 NodeStepToward(Node *node, VECTOR *target, VECTOR *step, s32 speed)
{
    VECTOR way;

    way.vx = target->vx - node->position.vx;
    way.vy = target->vy - node->position.vy;
    way.vz = target->vz - node->position.vz;
    VectorNormal(&way, step);
    if (way.vx >= -2 && way.vx < 2 && way.vy >= -2 && way.vy < 2 && way.vz >= -2 && way.vz < 2) {
        step->vx = way.vx << 12;
        step->vy = way.vy << 12;
        step->vz = way.vz << 12;
        return 1;
    }
    if (speed != ONE) {
        step->vx = speed * step->vx / ONE;
        step->vy = speed * step->vy / ONE;
        step->vz = speed * step->vz / ONE;
    }
    return 0;
}
