/* Vector help for effects that turn round an axis or bounce off the ground. All numbers are in
 * twelfths of a bit: 4096 is one. */
#include "ff7.h"

#define ONE 4096

extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern s32 SquareRoot12(s32 n);
extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *cross);
extern s32 ratan2(s32 y, s32 x);

/*
 * @routine m_brizag2 801B0074 AngleBetweenVectors
 * WHAT IT DOES: Finds the axis and the angle that turn one direction into another.
 * HOW: The dot product gives the cosine; the cross product is the axis and its length the sine. The
 *      axis is brought to length one in place.
 * Entry: the two directions, where the axis goes. Exit: the angle.
 */
s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis)
{
    s32 cosine;
    s32 angle;
    VECTOR spare;               /* never used; the original keeps room for it */

    cosine = (from->vx * to->vx + from->vy * to->vy + from->vz * to->vz) >> 12;
    OuterProduct12(from, to, axis);
    angle = ratan2(SquareRoot12((axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz) >> 12), cosine);
    VectorNormal(axis, axis);
    return angle;
}

/*
 * @routine m_brizag2 801B0150 BuildAxisAngleMatrix
 * WHAT IT DOES: Makes the matrix that turns by an angle round any axis.
 * HOW: Rodrigues' formula: the squares and products of the axis, weighed with the angle's sine and cosine.
 * Entry: angle, the matrix to fill, the axis at length one. Exit: the matrix's nine numbers.
 */
void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis)
{
    s32 sine;
    s32 cosine;
    s32 rest;
    s32 x, y, z;
    s32 xx, yy, zz;

    sine = rsin(angle);
    cosine = rcos(angle);
    rest = ONE - cosine;
    x = axis->vx;
    y = axis->vy;
    z = axis->vz;
    xx = x * x >> 12;
    yy = y * y >> 12;
    zz = z * z >> 12;
    m->m[0][0] = xx + ((ONE - xx) * cosine >> 12);
    m->m[0][1] = ((x * y >> 12) * rest >> 12) - (z * sine >> 12);
    m->m[0][2] = ((x * z >> 12) * rest >> 12) + (y * sine >> 12);
    m->m[1][0] = ((x * y >> 12) * rest >> 12) + (z * sine >> 12);
    m->m[1][1] = yy + ((ONE - yy) * cosine >> 12);
    m->m[1][2] = ((y * z >> 12) * rest >> 12) - (x * sine >> 12);
    m->m[2][0] = ((x * z >> 12) * rest >> 12) - (y * sine >> 12);
    m->m[2][1] = ((y * z >> 12) * rest >> 12) + (x * sine >> 12);
    m->m[2][2] = zz + ((ONE - zz) * cosine >> 12);
}

/*
 * @routine m_brizag2 801B02CC ProjectPointOntoPlane
 * WHAT IT DOES: Puts a point onto a plane.
 * HOW: Takes the point's height over the plane along the normal and goes back by that much.
 *      Nothing here is known to call it.
 * Entry: the point, any point of the plane, the plane's normal. Exit: the point is changed.
 */
void ProjectPointOntoPlane(SVECTOR *point, SVECTOR *origin, VECTOR *normal)
{
    VECTOR way;
    s32 height;

    way.vx = point->vx - origin->vx;
    way.vy = point->vy - origin->vy;
    way.vz = point->vz - origin->vz;
    height = (normal->vx * way.vx + normal->vy * way.vy + normal->vz * way.vz) >> 12;
    point->vx -= (height * normal->vx) >> 12;
    point->vy -= (height * normal->vy) >> 12;
    point->vz -= (height * normal->vz) >> 12;
}

/*
 * @routine m_brizag2 801B03A8 DistanceDownToPlane
 * WHAT IT DOES: Tells how far a point must go straight up to reach a plane.
 * HOW: The distance along the normal, divided by how much of the normal points up. Nothing here is
 *      known to call it.
 * Entry: the point, any point of the plane, the plane's normal. Exit: the way.
 */
s16 DistanceDownToPlane(SVECTOR *point, SVECTOR *origin, VECTOR *normal)
{
    VECTOR up;
    s32 here;
    s32 there;

    up.vx = 0;
    up.vy = -ONE;
    up.vz = 0;
    here = point->vx * normal->vx + point->vy * normal->vy + point->vz * normal->vz;
    there = origin->vx * normal->vx + origin->vy * normal->vy + origin->vz * normal->vz;
    return (there - here) / ((normal->vx * up.vx + normal->vy * up.vy + normal->vz * up.vz) >> 12);
}
