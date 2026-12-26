#include "game.h"

/* WHAT IT DOES: Gives the angle that leads from one place to another.
 * HOW: Adds 0x4000 to all values first so that they are not below 0, and works out the step and
 *      its angle.
 * Entry: the two places.
 * Exit: the angle, 4096 for a full turn; fortStepX and fortStepY are changed. */
/* @implements 0x0060A3C0 ff7 GetFortDirection */
s16 GetFortDirection(FortFromPlace *fromPlace, FortToPlace *toPlace)
{
    s16 step[2];
    s16 zero;
    s16 angle;

    SetFortStep(fromPlace->x + 0x4000, fromPlace->y + 0x4000, toPlace->x + 0x4000, toPlace->y + 0x4000);
    step[0] = fortStepX;
    step[1] = fortStepY;
    zero = 0;
    angle = GetFortStepAngle((FortStep *)step);
    return angle;
}

/* WHAT IT DOES: Tells whether an angle lies outside the smaller span between two others.
 * HOW: When both are half a turn or more apart, the span goes over 0.
 * Entry: the angle and the two ends of the span.
 * Exit: 1 when it lies outside, else 0. */
/* @implements 0x0060A436 ff7 IsAngleOutsideSpan */
s16 IsAngleOutsideSpan(s16 angle, s16 firstEnd, s16 secondEnd)
{
    s16 smaller;
    s16 upperEnd;

    if (firstEnd >= secondEnd) {
        upperEnd = firstEnd;
        smaller = secondEnd;
    } else {
        upperEnd = secondEnd;
        smaller = firstEnd;
    }
    if (upperEnd - smaller < 0x800) {
        if (angle > upperEnd || angle < smaller) {
            return 1;
        }
    } else if (angle < upperEnd && angle > smaller) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Tells whether a place lies outside a three-sided piece of ground.
 * HOW: Seen from two of the corners, the place must lie between the directions to the other
 *      two. At the first corner the span is moved by 8 for units that walk just at the edge.
 * Entry: the piece of ground and the place.
 * Exit: 1 when it lies outside, else 0. */
/* @implements 0x0060A4C0 ff7 IsOutsideFortGround */
s16 IsOutsideFortGround(int groundPiece, s16 placeX, s16 placeY)
{
    s16 place[2];
    s16 unusedZero;

    place[0] = placeX;
    place[1] = placeY;
    unusedZero = 0;
    testDirection = GetFortDirection((FortFromPlace *)(groundPiece + 40), (FortToPlace *)place);
    firstEdgeDirection = GetFortDirection((FortFromPlace *)(groundPiece + 40), (FortToPlace *)(groundPiece + 48));
    secondEdgeDirection = GetFortDirection((FortFromPlace *)(groundPiece + 40), (FortToPlace *)(groundPiece + 56));
    secondEdgeDirection += 8;
    if (IsAngleOutsideSpan(testDirection, firstEdgeDirection, secondEdgeDirection)) {
        return 1;
    }
    testDirection = GetFortDirection((FortFromPlace *)(groundPiece + 48), (FortToPlace *)place);
    firstEdgeDirection = GetFortDirection((FortFromPlace *)(groundPiece + 48), (FortToPlace *)(groundPiece + 56));
    secondEdgeDirection = GetFortDirection((FortFromPlace *)(groundPiece + 48), (FortToPlace *)(groundPiece + 40));
    if (IsAngleOutsideSpan(testDirection, firstEdgeDirection, secondEdgeDirection)) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Finds the piece of ground below a unit.
 * HOW: Goes through all pieces; one whose rectangle holds the place is tested as a triangle.
 *      Gives the unit the slope of the piece.
 * Entry: the unit.
 * Exit: the number of the piece, or -1 without ground. */
/* @implements 0x0060A5F2 ff7 FindFortGround */
s16 FindFortGround(FortUnit *unit)
{
    s16 shiftedX;
    s16 unitY;
    s16 pieceNumberNow;
    s16 unitX;
    FortGroundPiece *groundPiece;
    s16 theTestY;

    unitX = unit->viewX;
    unitY = unit->viewY;
    shiftedX = unitX + 0x4000;
    theTestY = unitY + 0x4000;
    groundPiece = (FortGroundPiece *)fortGround;
    for (pieceNumberNow = 0; pieceNumberNow < fortGroundCount; pieceNumberNow++, groundPiece++) {
        if (shiftedX < groundPiece->left) {
            continue;
        }
        if (shiftedX > groundPiece->right) {
            continue;
        }
        if (theTestY < groundPiece->top) {
            continue;
        }
        if (theTestY > groundPiece->bottom) {
            continue;
        }
        if (IsOutsideFortGround((int)groundPiece, unitX, unitY)) {
            continue;
        }
        unit->pitch = groundPiece->pitch;
        unit->roll = groundPiece->roll;
        return pieceNumberNow;
    }
    return -1;
}

/* WHAT IT DOES: Tells whether a unit stands on a given piece of ground.
 * HOW: Tests the rectangle of the piece and then the triangle. A number of -1, which stands for
 *      no neighbour, is not refused, so the memory in front of the pieces is tested then.
 * Entry: the unit and the number of the piece.
 * Exit: the number of the piece, or -1. */
/* @implements 0x0060A6EE ff7 TestFortGround */
s16 TestFortGround(FortUnit *unit, s16 pieceNumber)
{
    s16 shiftedX;
    s16 placeY;
    s16 unitX;
    FortGroundPiece *groundPiece;
    s16 theTestY;

    unitX = unit->viewX;
    placeY = unit->viewY;
    shiftedX = unitX + 0x4000;
    theTestY = placeY + 0x4000;
    groundPiece = (FortGroundPiece *)(pieceNumber * 76 + (int)fortGround);
    if (shiftedX < groundPiece->left) {
        return -1;
    }
    if (shiftedX > groundPiece->right) {
        return -1;
    }
    if (theTestY < groundPiece->top) {
        return -1;
    }
    if (theTestY > groundPiece->bottom) {
        return -1;
    }
    if (IsOutsideFortGround((int)groundPiece, unitX, placeY)) {
        return -1;
    }
    return pieceNumber;
}

/* WHAT IT DOES: Finds the piece of ground a unit has walked on to.
 * HOW: Tests the three neighbours of its last piece first and then all pieces.
 * Entry: the unit.
 * Exit: the number of the piece, or -1 without ground. */
/* @implements 0x0060A7B4 ff7 FindFortGroundNearby */
s16 FindFortGroundNearby(FortUnit *unit)
{
    s16 pieceNumber;

    pieceNumber = TestFortGround(unit, fortGroundNeighbours[unit->groundPiece].neighbour1);
    if (pieceNumber != -1) {
        return pieceNumber;
    }
    pieceNumber = TestFortGround(unit, fortGroundNeighbours[unit->groundPiece].neighbour2);
    if (pieceNumber != -1) {
        return pieceNumber;
    }
    pieceNumber = TestFortGround(unit, fortGroundNeighbours[unit->groundPiece].neighbour3);
    if (pieceNumber != -1) {
        return pieceNumber;
    }
    return FindFortGround(unit);
}

/* WHAT IT DOES: Finds the side of a piece of ground that has no neighbour.
 * HOW: Gives the first one, whether the unit is at that side or not. Copies the present and the
 *      last place of the unit and does not use them.
 * Entry: the unit and the piece.
 * Exit: the side, 1 to 3, or 0 when all have a neighbour. */
/* @implements 0x0060A861 ff7 FindOpenGroundSide */
s16 FindOpenGroundSide(FortUnit *unit, FortGroundSides *groundPiece)
{
    s16 lastPlace[2];
    s16 unusedZero;
    s16 ownPlace[2];
    s16 oneUnusedStart;

    ownPlace[0] = unit->viewX;
    ownPlace[1] = unit->viewY;
    oneUnusedStart = 0;
    lastPlace[0] = keptViewX;
    lastPlace[1] = keptViewY;
    unusedZero = 0;
    if (groundPiece->neighbour1 == -1) {
        return 1;
    }
    if (groundPiece->neighbour2 == -1) {
        return 2;
    }
    if (groundPiece->neighbour3 == -1) {
        return 3;
    }
    return 0;
}

/* WHAT IT DOES: Tells whether two angles are no more than a quarter of a turn apart.
 * HOW: Takes the plain difference, so angles on both sides of 0 count as far apart. Nothing
 *      calls it.
 * Entry: the two angles.
 * Exit: 1 when they are, else -1. */
/* @implements 0x0060A8DC ff7 AreAnglesClose */
s16 AreAnglesClose(s16 firstAngle, s16 secondAngle)
{
    s16 difference;

    difference = firstAngle - secondAngle;
    if (difference < 0) {
        difference = -difference;
    }
    if (difference <= 0x400) {
        return 1;
    }
    return -1;
}

/* WHAT IT DOES: Lets a unit walk along the open side of its piece of ground.
 * HOW: Of the two directions along that side it takes the one closer to the way it goes, and
 *      turns by 64 away from the edge.
 * Entry: the unit.
 * Exit: 1, or 0 when the piece has no open side; then the step is not changed. */
/* @implements 0x0060A91A ff7 WalkAlongGroundEdge */
s16 WalkAlongGroundEdge(FortUnit *unit)
{
    s16 angleBetween;
    s16 edgeAngle;
    s16 stepAngle;
    s16 openSide;
    FortGroundSides *piece;

    piece = (FortGroundSides *)(unit->groundPiece * 76 + (int)fortGround);
    openSide = FindOpenGroundSide(unit, piece);
    switch (openSide) {
    case 1:
        edgeAngle = GetFortDirection((FortFromPlace *)((int)piece + 40), (FortToPlace *)((int)piece + 48));
        break;
    case 2:
        edgeAngle = GetFortDirection((FortFromPlace *)((int)piece + 48), (FortToPlace *)((int)piece + 56));
        break;
    case 3:
        edgeAngle = GetFortDirection((FortFromPlace *)((int)piece + 56), (FortToPlace *)((int)piece + 40));
    }
    if (openSide) {
        stepAngle = GetFortStepAngle((FortStep *)((int)unit + 88)) & 0xfff;
        angleBetween = 0x1000 - (stepAngle & 0xfff);
        angleBetween = angleBetween + edgeAngle + 0x400 & 0xfff;
        if (angleBetween >= 0x800) {
            edgeAngle = edgeAngle + 0x800 & 0xfff;
            edgeAngle -= 64;
        } else {
            edgeAngle += 64;
        }
        SetFortStepFromAngle(edgeAngle);
        unit->stepX = fortStepX;
        unit->stepY = fortStepY;
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Finds out in which of its directions a moving unit is not held up by another
 *      unit.
 * HOW: Tests one or two directions, up and down and to the sides, as the bits say.
 * Entry: the moving unit, the other unit and the directions: 1 up, 2 down, 4 left, 8 right.
 * Exit: the bits of the directions that are free. */
/* @implements 0x0060AA7A ff7 TestFortUnitSides */
int TestFortUnitSides(FortSlidingUnit *movingUnit, FortUnit *otherUnit, s16 directions)
{
    s16 movingX;
    s16 freeAcross;
    s16 otherHeight;
    s16 otherY;
    s16 unitHeightNow;
    s16 heightAnswer;
    s16 other_x_here;
    s16 reachXKept;
    s16 unitY;

    movingX = movingUnit->x;
    unitY = movingUnit->y;
    other_x_here = otherUnit->x;
    otherY = otherUnit->y;
    reachXKept = movingUnit->width + otherUnit->width >> 1;
    unitHeightNow = movingUnit->height;
    otherHeight = otherUnit->height;
    heightAnswer = directions & 3;
    freeAcross = directions & 0xc;
    switch (directions) {
    case 1:
        heightAnswer = TestFortUnitAbove(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        break;
    case 2:
        heightAnswer = TestFortUnitBelow(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        break;
    case 4:
        heightAnswer = TestFortUnitLeft(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        break;
    case 8:
        heightAnswer = TestFortUnitRight(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        break;
    case 5:
        heightAnswer = TestFortUnitAbove(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        freeAcross = TestFortUnitLeft(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        break;
    case 9:
        heightAnswer = TestFortUnitAbove(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        freeAcross = TestFortUnitRight(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        break;
    case 6:
        heightAnswer = TestFortUnitBelow(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        freeAcross = TestFortUnitLeft(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        break;
    case 10:
        heightAnswer = TestFortUnitBelow(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
        freeAcross = TestFortUnitRight(movingX, unitY, other_x_here, otherY, reachXKept, unitHeightNow, otherHeight);
    }
    return heightAnswer | freeAcross;
}

/* WHAT IT DOES: Tells whether another unit stands just above a unit.
 * HOW: Both must touch exactly and overlap to the sides.
 * Entry: the places of both units, half the sum of their widths and the heights of both.
 * Exit: 0 when it is in the way, else 1. */
/* @implements 0x0060ADA0 ff7 TestFortUnitAbove */
s16 TestFortUnitAbove(s16 unitX, s16 unitY, s16 otherX, s16 otherY, s16 reachX, s16 unitHeight, s16 otherHeight)
{
    if (unitY > otherY && otherY == unitY - unitHeight) {
        if (unitX >= otherX && otherX > unitX - reachX) {
            return 0;
        }
        if (unitX < otherX && unitX > otherX - reachX) {
            return 0;
        }
    }
    return 1;
}

/* WHAT IT DOES: Tells whether another unit stands just below a unit.
 * HOW: Both must touch exactly and overlap to the sides.
 * Entry: the places of both units, half the sum of their widths and the heights of both.
 * Exit: 0 when it is in the way, else 2. */
/* @implements 0x0060AE0D ff7 TestFortUnitBelow */
s16 TestFortUnitBelow(s16 unitX, s16 unitY, s16 otherX, s16 otherY, s16 reachX, s16 unitHeight, s16 otherHeight)
{
    if (unitY < otherY && unitY == otherY - otherHeight) {
        if (unitX >= otherX && otherX > unitX - reachX) {
            return 0;
        }
        if (unitX < otherX && unitX > otherX - reachX) {
            return 0;
        }
    }
    return 2;
}

/* WHAT IT DOES: Tells whether another unit stands just to the left of a unit.
 * HOW: Both must touch exactly and overlap in height.
 * Entry: the places of both units, half the sum of their widths and the heights of both.
 * Exit: 0 when it is in the way, else 4. */
/* @implements 0x0060AE7A ff7 TestFortUnitLeft */
s16 TestFortUnitLeft(s16 unitX, s16 unitY, s16 otherX, s16 otherY, s16 reachX, s16 unitHeight, s16 otherHeight)
{
    if (unitX > otherX && otherX == unitX - reachX) {
        if (unitY >= otherY && otherY > unitY - unitHeight) {
            return 0;
        }
        if (unitY < otherY && unitY > otherY - otherHeight) {
            return 0;
        }
    }
    return 4;
}

/* WHAT IT DOES: Tells whether another unit stands just to the right of a unit.
 * HOW: Both must touch exactly and overlap in height.
 * Entry: the places of both units, half the sum of their widths and the heights of both.
 * Exit: 0 when it is in the way, else 8. */
/* @implements 0x0060AEE7 ff7 TestFortUnitRight */
s16 TestFortUnitRight(s16 unitX, s16 unitY, s16 otherX, s16 otherY, s16 reachX, s16 unitHeight, s16 otherHeight)
{
    if (unitX < otherX && unitX == otherX - reachX) {
        if (unitY >= otherY && otherY > unitY - unitHeight) {
            return 0;
        }
        if (unitY < otherY && unitY > otherY - otherHeight) {
            return 0;
        }
    }
    return 8;
}

/* WHAT IT DOES: Lets a unit slide past the units it touches.
 * HOW: Tests all units that were found near it. When only one of its directions is free it
 *      moves one place that way and keeps the free direction for the next time. Nothing calls
 *      it.
 * Entry: the moving unit.
 * Exit: 0 when it is held up or both directions are free, 1 when it slid, 128 when no unit
 *        gives an answer. */
/* @implements 0x0060AF54 ff7 SlideFortUnit */
s16 SlideFortUnit(FortSlidingUnit *movingUnit)
{
    s16 freeSides;
    s16 directions;
    s16 hasMoved;
    s16 answerCount;

    answerCount = 0;
    freeSides = answerCount;
    directions = freeSides;
    hasMoved = directions;
    if (movingUnit->stepY) {
        if (movingUnit->stepY < 0) {
            directions = 1;
        } else {
            directions = 2;
        }
    }
    if (movingUnit->stepX) {
        if (movingUnit->stepX < 0) {
            directions |= 4;
        } else {
            directions |= 8;
        }
    }
    for (hasMoved = 0; hasMoved < foundFortUnitCount; hasMoved++) {
        freeSides |= TestFortUnitSides(movingUnit, foundFortUnits[hasMoved].unit, directions);
        if (freeSides) {
            answerCount++;
        }
    }
    if (!freeSides && !answerCount) {
        if (movingUnit->flags & 8) {
            freeSides = movingUnit->keptDirections;
        } else {
            return 128;
        }
    }
    if (freeSides & 3 && freeSides & 0xc) {
        return 0;
    }
    if (directions != freeSides) {
        hasMoved = 1;
        switch (freeSides) {
        case 1:
        case 2:
            if (movingUnit->stepY < 0) {
                movingUnit->y--;
                movingUnit->viewY--;
            }
            if (movingUnit->stepY > 0) {
                movingUnit->y++;
                movingUnit->viewY++;
            }
            break;
        case 4:
        case 8:
            if (movingUnit->stepX < 0) {
                movingUnit->x--;
                movingUnit->viewX--;
            }
            if (movingUnit->stepX > 0) {
                movingUnit->x++;
                movingUnit->viewX++;
            }
            break;
        default:
            hasMoved = 0;
        }
    } else {
        return 0;
    }
    if (hasMoved) {
        movingUnit->flags = movingUnit->flags | 8;
        movingUnit->keptDirections = freeSides;
    }
    return hasMoved;
}
