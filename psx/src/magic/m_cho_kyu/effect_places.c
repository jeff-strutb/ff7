/* Places for the parts of Ultima Beam: the middle of the targets, a random point near a height, and the matrix of a turned and scaled model. */
#include "../m_hado/attack_effects.h"

/*
 * @routine m_cho_kyu 801B0020 GetTargetsAimCentre
 * WHAT IT DOES: Gives the middle of all targets.
 * HOW: Adds up the places of the centre parts of the targets and divides by how many there are.
 * Entry: the targets as bits, where the result goes. Exit: center is set. There must be at least one target.
 */
void GetTargetsAimCentre(s16 targets, SVECTOR *center)
{
    VECTOR sum;
    SVECTOR place;
    s16 count;
    s16 i;

    count = 0;
    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            GetActorBonePosition(i, battleModels[i].centerPart, &place);
            count++;
            sum.vx += place.vx;
            sum.vy += place.vy;
            sum.vz += place.vz;
        }
    }
    center->vx = sum.vx / count;
    center->vy = sum.vy / count;
    center->vz = sum.vz / count;
}

/*
 * @routine m_cho_kyu 801B01CC RandomPointOnSphere
 * WHAT IT DOES: Gives a random point on a shell above the origin.
 * HOW: Takes a point straight along the y axis, at the given distance with a random part added or taken away, and tilts it by up to 400 of 4096
 *      about x and z.
 * Entry: the distance, how far it may differ, where the result goes. Exit: point is set.
 */
void RandomPointOnSphere(s32 distance, s16 spread, SVECTOR *point)
{
    SVECTOR offset;
    SVECTOR turn;
    MATRIX tilt;

    offset.vx = offset.vz = 0;
    offset.vy = distance + (rand() % spread * 2 - spread);
    turn.vy = 0;
    turn.vx = rand() % 800 - 400;
    turn.vz = rand() % 800 - 400;
    RotMatrix(&turn, &tilt);
    ApplyMatrixSV(&tilt, &offset, point);
}

/*
 * @routine m_cho_kyu 801B02FC PlaceTurnedSprite
 * WHAT IT DOES: Sets the geometry processor to draw something at a place, facing the camera, with a turn and a size of its own.
 * HOW: Only the place goes through the camera's matrix. It can be moved along the line of sight. The size and the turn then make the new matrix.
 * Entry: the place, the turn, the size (0x1000 is 1), how far to move the place away from the camera. Exit: the matrix is set for drawing.
 */
void PlaceTurnedSprite(SVECTOR *place, SVECTOR *turn, s16 size, s32 farther)
{
    MATRIX screen;
    MATRIX turned;
    VECTOR unit;
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(place, (VECTOR *)screen.t, &flag);
    if (farther) {
        VectorNormal((VECTOR *)screen.t, &unit);
        screen.t[0] += farther * unit.vx >> 12;
        screen.t[1] += farther * unit.vy >> 12;
        screen.t[2] += farther * unit.vz >> 12;
    }
    screen.m[2][2] = size;
    screen.m[1][1] = size;
    screen.m[0][0] = size;
    RotMatrixYXZ(turn, &turned);
    MulMatrix(&screen, &turned);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
}
