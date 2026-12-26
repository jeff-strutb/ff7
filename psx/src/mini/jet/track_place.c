/* A place on the coaster's track. */
#include "ff7.h"
#include "coaster.h"

/*
 * @routine jet 800A16A4 GetTrackPlace
 * WHAT IT DOES: Works out where something stands that rides on the track, and how it is turned.
 * HOW: The upper half of the place is the piece of track, the lower half the way along it. The turn lies between
 *      those of the piece and the next, the short way round. The place is the middle between the two rails at that
 *      point. From there it goes up by the height along the normal of the piece, which comes from the line across
 *      the rails and the line along the track.
 * Entry: the place, the height, and where the position and the turn go. Exit: both are set.
 */
void GetTrackPlace(u32 place, s32 height, VECTOR *position, SVECTOR *turn)
{
    VECTOR left;
    VECTOR right;
    VECTOR middle;
    VECTOR ahead;
    VECTOR here;
    VECTOR across;
    VECTOR along;
    VECTOR normal;
    VECTOR unit;
    VECTOR leftStep;
    VECTOR rightStep;
    SVECTOR *turnHere;
    SVECTOR *turnNext;
    SVECTOR *leftHere;
    SVECTOR *leftNext;
    SVECTOR *rightHere;
    SVECTOR *rightNext;
    u32 piece;
    s32 part;
    s32 dx;
    s32 dy;
    s32 dz;

    piece = place >> 16;
    part = place & 0xFFFF;
    turnHere = &coaster_turns[piece];
    turnNext = &coaster_turns[piece + 1];
    dx = turnNext->vx - turnHere->vx;
    dy = turnHere->vy - turnNext->vy;
    dz = turnNext->vz - turnHere->vz;
    if (dx > 0x800) {
        dx -= 0x1000;
    }
    if (dy > 0x800) {
        dy -= 0x1000;
    }
    if (dz > 0x800) {
        dz -= 0x1000;
    }
    if (dx < -0x800) {
        dx += 0x1000;
    }
    if (dy < -0x800) {
        dy += 0x1000;
    }
    if (dz < -0x800) {
        dz += 0x1000;
    }
    dx *= part;
    dy *= part;
    dz *= part;
    leftHere = &coaster_left_rail[piece];
    leftNext = &coaster_left_rail[piece + 1];
    leftStep.vx = (leftNext->vx - leftHere->vx) * part;
    leftStep.vy = (leftNext->vy - leftHere->vy) * part;
    leftStep.vz = (leftNext->vz - leftHere->vz) * part;
    left.vx = leftHere->vx + (leftStep.vx >> 16);
    left.vy = leftHere->vy + (leftStep.vy >> 16);
    left.vz = leftHere->vz + (leftStep.vz >> 16);
    rightHere = &coaster_right_rail[piece];
    rightNext = &coaster_right_rail[piece + 1];
    rightStep.vx = (rightNext->vx - rightHere->vx) * part;
    rightStep.vy = (rightNext->vy - rightHere->vy) * part;
    rightStep.vz = (rightNext->vz - rightHere->vz) * part;
    right.vx = rightHere->vx + (rightStep.vx >> 16);
    right.vy = rightHere->vy + (rightStep.vy >> 16);
    right.vz = rightHere->vz + (rightStep.vz >> 16);
    middle.vx = (right.vx + left.vx) >> 1;
    middle.vy = (right.vy + left.vy) >> 1;
    middle.vz = (right.vz + left.vz) >> 1;
    here.vx = (rightHere->vx + leftHere->vx) >> 1;
    here.vy = (rightHere->vy + leftHere->vy) >> 1;
    here.vz = (rightHere->vz + leftHere->vz) >> 1;
    ahead.vx = (rightNext->vx + leftNext->vx) >> 1;
    ahead.vy = (rightNext->vy + leftNext->vy) >> 1;
    ahead.vz = (rightNext->vz + leftNext->vz) >> 1;
    along.vx = ahead.vx - here.vx;
    along.vy = ahead.vy - here.vy;
    along.vz = ahead.vz - here.vz;
    across.vx = right.vx - left.vx;
    across.vy = right.vy - left.vy;
    across.vz = right.vz - left.vz;
    OuterProduct0(&along, &across, &normal);
    VectorNormal(&normal, &unit);
    position->vx = (s16)middle.vx + (unit.vx * height >> 12);
    position->vy = (s16)middle.vy + (unit.vy * height >> 12);
    position->vz = (s16)middle.vz + (unit.vz * height >> 12);
    dx >>= 16;
    dy >>= 16;
    dz >>= 16;
    turn->vx = turnHere->vx + dx;
    turn->vy = dy - turnHere->vy;
    turn->vz = turnHere->vz + dz;
}
