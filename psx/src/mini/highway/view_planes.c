/* The two side planes of the view, and whether a point lies between them. All values are a quarter of their size, so
 * that the products stay within 32 bits. */
#include "ff7.h"
#include "highway.h"
#include "chase_more.h"

/* which side of a plane a point is on, and how far, times the length of the plane's normal */
#define FIRST_PLANE(x, y, z) \
    ((x) * view_first_normal.vx + (y) * view_first_normal.vy + (z) * view_first_normal.vz + view_first_offset)
#define SECOND_PLANE(x, y, z) \
    ((x) * view_second_normal.vx + (y) * view_second_normal.vy + (z) * view_second_normal.vz + view_second_offset)

/*
 * @routine highway 800AC680 MakeChaseViewPlanes
 * WHAT IT DOES: Works out the two planes at the left and the right side of the view.
 * HOW: Each goes through two corners of the screen, 300 before the eye, and the eye itself. The normal is the product
 *      of the two lines. For each plane the value of a corner on the other side is kept: a point with the same sign
 *      is on the inner side.
 * Entry: nothing. Exit: the normals, their lengths and the values of both planes.
 */
void MakeChaseViewPlanes(void)
{
    VECTOR leftTop;
    VECTOR leftFoot;
    VECTOR rightTop;
    VECTOR rightFoot;
    VECTOR corner1 = { -160, 120, 300, 0 };
    VECTOR corner2 = { 160, 120, 300, 0 };
    VECTOR corner3 = { -160, -120, 300, 0 };
    VECTOR corner4 = { 160, -120, 300, 0 };

    leftTop.vx = corner3.vx >> 2;
    leftTop.vy = corner3.vy >> 2;
    leftTop.vz = corner3.vz >> 2;
    leftFoot.vx = corner1.vx >> 2;
    leftFoot.vy = corner1.vy >> 2;
    leftFoot.vz = corner1.vz >> 2;
    rightTop.vx = corner4.vx >> 2;
    rightTop.vy = corner4.vy >> 2;
    rightTop.vz = corner4.vz >> 2;
    rightFoot.vx = corner2.vx >> 2;
    rightFoot.vy = corner2.vy >> 2;
    rightFoot.vz = corner2.vz >> 2;
    OuterProduct0(&leftTop, &leftFoot, &view_first_normal);
    OuterProduct0(&rightTop, &rightFoot, &view_second_normal);
    view_first_offset = -((corner3.vx >> 2) * view_first_normal.vx) - (corner3.vy >> 2) * view_first_normal.vy
               - (corner3.vz >> 2) * view_first_normal.vz;
    view_second_offset = -((corner4.vx >> 2) * view_second_normal.vx) - (corner4.vy >> 2) * view_second_normal.vy
               - (corner4.vz >> 2) * view_second_normal.vz;
    view_first_inside = FIRST_PLANE(corner4.vx >> 2, corner4.vy >> 2, corner4.vz >> 2);
    view_second_inside = SECOND_PLANE(corner3.vx >> 2, corner3.vy >> 2, corner3.vz >> 2);
    view_first_length = SquareRoot0(view_first_normal.vx * view_first_normal.vx + view_first_normal.vy * view_first_normal.vy
                             + view_first_normal.vz * view_first_normal.vz);
    view_second_length = SquareRoot0(view_second_normal.vx * view_second_normal.vx + view_second_normal.vy * view_second_normal.vy
                             + view_second_normal.vz * view_second_normal.vz);
}

/*
 * @routine highway 800AC9C0 IsInChaseView
 * WHAT IT DOES: Says whether a point lies between the two side planes of the view.
 * HOW: For both planes the point must be on the same side as the corner of the screen kept for it.
 * Entry: the point, relative to the camera. Exit: 1 when it does, 0 when it does not.
 */
s32 IsInChaseView(VECTOR *point)
{
    s32 first;
    s32 second;
    s32 isInSecond;
    s32 isInFirst;

    isInFirst = 0;
    isInSecond = 0;
    first = FIRST_PLANE(point->vx >> 2, point->vy >> 2, point->vz >> 2);
    second = SECOND_PLANE(point->vx >> 2, point->vy >> 2, point->vz >> 2);
    if (first > 0 && view_first_inside > 0) {
        isInFirst = 1;
    }
    if (first < 0 && view_first_inside < 0) {
        isInFirst = 1;
    }
    if (second > 0 && view_second_inside > 0) {
        isInSecond = 1;
    }
    if (second < 0 && view_second_inside < 0) {
        isInSecond = 1;
    }
    return isInFirst & isInSecond;
}

/*
 * @routine highway 800ACAF0 IsShortPointInChaseView
 * WHAT IT DOES: Says whether a point lies between the two side planes of the view. The point has short values.
 * HOW: For both planes the point must be on the same side as the corner of the screen kept for it.
 * Entry: the point, relative to the camera. Exit: 1 when it does, 0 when it does not.
 */
s32 IsShortPointInChaseView(SVECTOR *point)
{
    s32 first;
    s32 second;
    s32 isInSecond;
    s32 isInFirst;

    isInFirst = 0;
    isInSecond = 0;
    first = FIRST_PLANE(point->vx >> 2, point->vy >> 2, point->vz >> 2);
    second = SECOND_PLANE(point->vx >> 2, point->vy >> 2, point->vz >> 2);
    if (first > 0 && view_first_inside > 0) {
        isInFirst = 1;
    }
    if (first < 0 && view_first_inside < 0) {
        isInFirst = 1;
    }
    if (second > 0 && view_second_inside > 0) {
        isInSecond = 1;
    }
    if (second < 0 && view_second_inside < 0) {
        isInSecond = 1;
    }
    return isInFirst & isInSecond;
}

/*
 * @routine highway 800ACC34 ChaseFirstPlaneSide
 * WHAT IT DOES: Says on which side of the first plane a point lies. Nothing is known to call it.
 * HOW: The product of the point and the plane's normal, and the plane's own value.
 * Entry: the point, relative to the camera. Exit: 0 on the plane, above or below it to the sides.
 */
s32 ChaseFirstPlaneSide(s32 x, s32 y, s32 z)
{
    return FIRST_PLANE(x >> 2, y >> 2, z >> 2);
}

/*
 * @routine highway 800ACC88 ChaseSecondPlaneSide
 * WHAT IT DOES: Says on which side of the second plane a point lies. Nothing is known to call it.
 * HOW: The product of the point and the plane's normal, and the plane's own value.
 * Entry: the point, relative to the camera. Exit: 0 on the plane, above or below it to the sides.
 */
s32 ChaseSecondPlaneSide(s32 x, s32 y, s32 z)
{
    return SECOND_PLANE(x >> 2, y >> 2, z >> 2);
}

/*
 * @routine highway 800ACCDC IsNearChaseView
 * WHAT IT DOES: Says whether a point lies between the two side planes of the view, or near to them.
 * HOW: As IsNearChaseFirstPlane, for both planes.
 * Entry: the point, relative to the camera, and the margin. Exit: 1 when it does, 0 when it does not.
 */
s32 IsNearChaseView(VECTOR *point, s16 margin)
{
    s32 fromFirst;
    s32 fromSecond;
    s32 distance;
    s32 isInFirst;
    s32 isInSecond;

    isInFirst = 0;
    isInSecond = 0;
    fromFirst = FIRST_PLANE(point->vx >> 2, point->vy >> 2, point->vz >> 2);
    if (view_first_inside > 0 && fromFirst >= 0) {
        isInFirst = 1;
    }
    if (view_first_inside < 0 && fromFirst <= 0) {
        isInFirst = 1;
    }
    if (isInFirst == 0) {
        distance = ABS(fromFirst) / view_first_length;
        if (distance < margin) {
            isInFirst = 1;
        }
    }
    fromSecond = SECOND_PLANE(point->vx >> 2, point->vy >> 2, point->vz >> 2);
    if (view_second_inside > 0 && fromSecond >= 0) {
        isInSecond = 1;
    }
    if (view_second_inside < 0 && fromSecond <= 0) {
        isInSecond = 1;
    }
    if (isInSecond == 0) {
        distance = ABS(fromSecond) / view_second_length;
        if (distance < margin) {
            isInSecond = 1;
        }
    }
    return isInFirst & isInSecond;
}

/*
 * @routine highway 800ACED4 IsNearChaseFirstPlane
 * WHAT IT DOES: Says whether a point is on the inner side of the first plane, or near to it. Nothing is known to call it.
 * HOW: A point on the outer side counts when its distance, the plane's value by the length of the normal, is below the
 *      margin.
 * Entry: the point, relative to the camera, and the margin. Exit: 1 when it is, 0 when it is not.
 */
s32 IsNearChaseFirstPlane(s32 x, s32 y, s32 z, s16 margin)
{
    s32 value;
    s32 isIn;

    isIn = 0;
    value = FIRST_PLANE(x >> 2, y >> 2, z >> 2);
    if (view_first_inside > 0 && value >= 0) {
        isIn = 1;
    }
    if (view_first_inside < 0 && value <= 0) {
        isIn = 1;
    }
    if (isIn == 0) {
        if (ABS(value) / view_first_length < margin) {
            isIn = 1;
        }
    }
    return isIn;
}

/*
 * @routine highway 800ACFBC IsNearChaseSecondPlane
 * WHAT IT DOES: Says whether a point is on the inner side of the second plane, or near to it. Nothing is known to call it.
 * HOW: A point on the outer side counts when its distance, the plane's value by the length of the normal, is below the
 *      margin.
 * Entry: the point, relative to the camera, and the margin. Exit: 1 when it is, 0 when it is not.
 */
s32 IsNearChaseSecondPlane(s32 x, s32 y, s32 z, s16 margin)
{
    s32 value;
    s32 isIn;

    isIn = 0;
    value = SECOND_PLANE(x >> 2, y >> 2, z >> 2);
    if (view_second_inside > 0 && value >= 0) {
        isIn = 1;
    }
    if (view_second_inside < 0 && value <= 0) {
        isIn = 1;
    }
    if (isIn == 0) {
        if (ABS(value) / view_second_length < margin) {
            isIn = 1;
        }
    }
    return isIn;
}
