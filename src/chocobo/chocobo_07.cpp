#include "game.h"

/* WHAT IT DOES: Gives the angle of a direction on the ground.
 * HOW: Takes the part along x, looks it up in a table and chooses the half of the circle by the
 *      sign of the part along z. A full turn is 4096.
 * Entry: the two parts of a direction of the length 4096.
 * Exit: the angle. */
/* @implements 0x007730F0 ff7 GetRaceDirectionAngle */
s16 GetRaceDirectionAngle(s16 alongX, s16 alongZ)
{
    if (alongX > 0xfff) {
        return 0x400;
    }
    if (alongX < -0xfff) {
        return 0xc00;
    }
    alongX = alongX + 0x1000;
    alongX &= 0x1fff;
    if (alongZ > 0) {
        return raceAngleTable[alongX] + 0x400 & 0xfff;
    }
    return raceAngleTable[0x2000 - alongX] + 0xc00 & 0xfff;
}

/* WHAT IT DOES: Gives the direction from one segment of the course to another.
 * HOW: Takes the line between their left edges, brings it to the length 4096 and gives its
 *      angle. It is called as if the parts were whole numbers.
 * Entry: the two segments.
 * Exit: the angle, 4096 for a full turn. */
/* @implements 0x0077316F ff7 GetSegmentAngle */
int GetSegmentAngle(CourseSegment *fromSegment, CourseSegment *toSegment)
{
    int alongX;
    int thisAlongY;
    int z;
    int unused;

    alongX = toSegment->leftX - fromSegment->leftX;
    thisAlongY = toSegment->leftY - fromSegment->leftY;
    z = toSegment->leftZ - fromSegment->leftZ;
    PsxVectorNormal((EffectScratchWork *)&alongX, (EffectScratchWork *)&alongX);
    return ((int (*)(s16, s16))GetRaceDirectionAngle)(alongX, z);
}
