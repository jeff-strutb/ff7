/* The ground of the map: the sloping piece a place lies on, and how units go along its edges and round each other. */
#include "fort_play.h"

/* The ways a unit goes, one bit for each. */
#define WAY_UP 1
#define WAY_DOWN 2
#define WAY_LEFT 4
#define WAY_RIGHT 8
#define WAY_FREE 128

/* A corner of a piece as it is seen from above. */
#define EDGE_POINT(piece, n) ((FortCursor *)&(piece)->unk26[2 + (n) * 8])

/* Tells whether an angle lies outside of two others. */
extern __inline__ s16 IsFortAngleOutside(s16 angle, s16 one, s16 other)
{
    s16 high;
    s16 low;

    if (one >= other) {
        high = one;
        low = other;
    } else {
        high = other;
        low = one;
    }
    if (high - low < 2048) {
        if (angle > high || angle < low) {
            return 1;
        }
    } else if (angle < high && angle > low) {
        return 1;
    }
    return 0;
}

/*
 * @routine condor 800A7E20 IsOutsideFortGround
 * WHAT IT DOES: Tells whether a place lies outside of a piece of ground.
 * HOW: The piece is a triangle. Seen from its first corner the place must lie between the two others, 8 steps of angle
 *      more on one side, and the same from the second corner.
 * Entry: the piece and the place. Exit: 1 outside, 0 inside.
 */
s16 IsOutsideFortGround(FortGroundPiece *piece, s16 x, s16 y)
{
    FortPlace place;

    place.x = x;
    place.y = y;
    place.z = 0;
    ground_place_angle = GetFortDirection(EDGE_POINT(piece, 0), (FortCursor *)&place);
    ground_first_angle = GetFortDirection(EDGE_POINT(piece, 0), EDGE_POINT(piece, 1));
    ground_second_angle = GetFortDirection(EDGE_POINT(piece, 0), EDGE_POINT(piece, 2));
    ground_second_angle += 8;
    if (IsFortAngleOutside(ground_place_angle, ground_first_angle, ground_second_angle)) {
        return 1;
    }
    ground_place_angle = GetFortDirection(EDGE_POINT(piece, 1), (FortCursor *)&place);
    ground_first_angle = GetFortDirection(EDGE_POINT(piece, 1), EDGE_POINT(piece, 2));
    ground_second_angle = GetFortDirection(EDGE_POINT(piece, 1), EDGE_POINT(piece, 0));
    if (IsFortAngleOutside(ground_place_angle, ground_first_angle, ground_second_angle)) {
        return 1;
    }
    return 0;
}

/*
 * @routine condor 800A8004 FindFortGround
 * WHAT IT DOES: Finds the piece of ground a unit stands on and tilts the unit with it.
 * HOW: Goes through all pieces. The frame round a piece is looked at first, the exact test only follows inside of it.
 * Entry: the unit. Exit: the number of the piece, -1 when there is no ground; the unit's tilt is the piece's.
 */
s16 FindFortGround(FortUnit *unit)
{
    FortGroundPiece *piece;
    s16 i;
    s16 x;
    s16 y;
    s16 right;
    s16 down;

    x = unit->place.vx;
    y = unit->place.vy;
    right = x + 0x4000;
    down = y + 0x4000;
    piece = fort_ground;
    for (i = 0; i < fort_ground_count; i++, piece++) {
        if (right < piece->left) {
            continue;
        }
        if (right > piece->right) {
            continue;
        }
        if (down < piece->top) {
            continue;
        }
        if (down > piece->bottom) {
            continue;
        }
        if (IsOutsideFortGround(piece, x, y)) {
            continue;
        }
        unit->tilt.vx = piece->pitch;
        unit->tilt.vz = piece->roll;
        return i;
    }
    return -1;
}

/* Gives a piece's number back when the unit stands on it, and -1 when not. */
extern __inline__ s16 CheckFortGround(FortUnit *unit, s16 number)
{
    FortGroundPiece *piece;
    s16 x;
    s16 y;
    s16 right;
    s16 down;

    x = unit->place.vx;
    y = unit->place.vy;
    right = x + 0x4000;
    down = y + 0x4000;
    piece = &fort_ground[number];
    if (right < piece->left) {
        return -1;
    }
    if (right > piece->right) {
        return -1;
    }
    if (down < piece->top) {
        return -1;
    }
    if (down > piece->bottom) {
        return -1;
    }
    if (IsOutsideFortGround(piece, x, y)) {
        return -1;
    }
    return number;
}

/*
 * @routine condor 800A8158 FindFortGroundBeside
 * WHAT IT DOES: Finds the piece of ground a unit has come to when it left its own.
 * HOW: Tries the three pieces beside the old one, then all.
 * Entry: the unit. Exit: the number of the piece or -1.
 */
s16 FindFortGroundBeside(FortUnit *unit)
{
    s16 number;

    number = CheckFortGround(unit, fort_ground[unit->ground].neighbours[0]);
    if (number != -1) {
        return number;
    }
    number = CheckFortGround(unit, fort_ground[unit->ground].neighbours[1]);
    if (number != -1) {
        return number;
    }
    number = CheckFortGround(unit, fort_ground[unit->ground].neighbours[2]);
    if (number != -1) {
        return number;
    }
    return FindFortGround(unit);
}

/* The side of a piece that has no other piece beside it, 1 to 3, or 0. The two places are not used. */
extern __inline__ s16 FindFortGroundEdge(FortUnit *unit, FortGroundPiece *piece)
{
    FortPlace here;
    FortPlace before;

    here.x = unit->place.vx;
    here.y = unit->place.vy;
    here.z = 0;
    before.x = fort_kept_model_place.x;
    before.y = fort_kept_model_place.y;
    before.z = 0;
    if (piece->neighbours[0] == -1) {
        return 1;
    }
    if (piece->neighbours[1] == -1) {
        return 2;
    }
    if (piece->neighbours[2] == -1) {
        return 3;
    }
    return 0;
}

/*
 * @routine condor 800A8454 WalkAlongGroundEdge
 * WHAT IT DOES: Lets a unit that has run into the edge of the ground go on along it.
 * HOW: Takes the angle of the piece's open side, or the one the other way round when that is nearer to the way the unit
 *      went. 64 steps of angle keep it off the edge.
 * Entry: the unit. Exit: 1 with the unit's new step, 0 when the piece has no open side.
 */
s16 WalkAlongGroundEdge(FortUnit *unit)
{
    FortGroundPiece *piece;
    s16 side;
    s16 angle;
    s16 way;
    s16 turn;

    piece = &fort_ground[unit->ground];
    side = FindFortGroundEdge(unit, piece);
    switch (side) {
    case 1:
        angle = GetFortDirection(EDGE_POINT(piece, 0), EDGE_POINT(piece, 1));
        break;
    case 2:
        angle = GetFortDirection(EDGE_POINT(piece, 1), EDGE_POINT(piece, 2));
        break;
    case 3:
        angle = GetFortDirection(EDGE_POINT(piece, 2), EDGE_POINT(piece, 0));
        break;
    }
    if (side) {
        way = GetFortStepAngle((FortStep *)&unit->stepX) & 0xFFF;
        turn = 4096 - (way & 0xFFF);
        turn = turn + angle + 1024 & 0xFFF;
        if (turn >= 2048) {
            angle = angle + 2048 & 0xFFF;
            angle -= 64;
        } else {
            angle += 64;
        }
        SetFortStepFromAngle(angle);
        unit->stepX = fort_step_x;
        unit->stepY = fort_step_y;
        return 1;
    }
    return 0;
}

/* The way up is blocked, and 0 is given, when the other unit stands right above. */
extern __inline__ s16 TestFortWayUp(s16 x, s16 y, s16 otherX, s16 otherY, s16 width, s16 height, s16 otherHeight)
{
    if (y > otherY && otherY == y - height) {
        if (x >= otherX && otherX > x - width) {
            return 0;
        }
        if (x < otherX && x > otherX - width) {
            return 0;
        }
    }
    return WAY_UP;
}

extern __inline__ s16 TestFortWayDown(s16 x, s16 y, s16 otherX, s16 otherY, s16 width, s16 height, s16 otherHeight)
{
    if (y < otherY && y == otherY - otherHeight) {
        if (x >= otherX && otherX > x - width) {
            return 0;
        }
        if (x < otherX && x > otherX - width) {
            return 0;
        }
    }
    return WAY_DOWN;
}

extern __inline__ s16 TestFortWayLeft(s16 x, s16 y, s16 otherX, s16 otherY, s16 width, s16 height, s16 otherHeight)
{
    if (x > otherX && otherX == x - width) {
        if (y >= otherY && otherY > y - height) {
            return 0;
        }
        if (y < otherY && y > otherY - otherHeight) {
            return 0;
        }
    }
    return WAY_LEFT;
}

extern __inline__ s16 TestFortWayRight(s16 x, s16 y, s16 otherX, s16 otherY, s16 width, s16 height, s16 otherHeight)
{
    if (x < otherX && x == otherX - width) {
        if (y >= otherY && otherY > y - height) {
            return 0;
        }
        if (y < otherY && y > otherY - otherHeight) {
            return 0;
        }
    }
    return WAY_RIGHT;
}

/*
 * @routine condor 800A85DC TestFortUnitSides
 * WHAT IT DOES: Tells which of the ways a unit goes are not blocked by another unit.
 * HOW: A way is blocked when the other unit touches the unit on that side. A slanting way is tested as its two parts.
 * Entry: the unit, the other one, the ways as bits: 1 up, 2 down, 4 left, 8 right. Exit: the bits that are left.
 */
s32 TestFortUnitSides(FortUnit *unit, FortUnit *other, s16 way)
{
    s16 x;
    s16 y;
    s16 otherX;
    s16 otherY;
    s16 width;
    s16 height;
    s16 otherHeight;
    s16 upright;
    s16 sideways;

    x = unit->x;
    y = unit->y;
    otherX = other->x;
    otherY = other->y;
    width = (unit->width + other->width) >> 1;
    height = unit->height;
    otherHeight = other->height;
    upright = way & (WAY_UP | WAY_DOWN);
    sideways = way & (WAY_LEFT | WAY_RIGHT);
    switch (way) {
    case WAY_UP:
        upright = TestFortWayUp(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case WAY_DOWN:
        upright = TestFortWayDown(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case WAY_LEFT:
        upright = TestFortWayLeft(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case WAY_RIGHT:
        upright = TestFortWayRight(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case WAY_UP | WAY_LEFT:
        upright = TestFortWayUp(x, y, otherX, otherY, width, height, otherHeight);
        sideways = TestFortWayLeft(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case WAY_UP | WAY_RIGHT:
        upright = TestFortWayUp(x, y, otherX, otherY, width, height, otherHeight);
        sideways = TestFortWayRight(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case WAY_DOWN | WAY_LEFT:
        upright = TestFortWayDown(x, y, otherX, otherY, width, height, otherHeight);
        sideways = TestFortWayLeft(x, y, otherX, otherY, width, height, otherHeight);
        break;
    case WAY_DOWN | WAY_RIGHT:
        upright = TestFortWayDown(x, y, otherX, otherY, width, height, otherHeight);
        sideways = TestFortWayRight(x, y, otherX, otherY, width, height, otherHeight);
        break;
    }
    return upright | sideways;
}

/*
 * @routine condor 800A8AA8 SlideFortUnit
 * WHAT IT DOES: Lets a unit that runs into others slide past them.
 * HOW: Gathers the free ways over all units the last search found. With one way left the unit goes a pixel in it. When
 *      nothing is left and it has slid before, it keeps to that way. Nothing is known to reach it.
 * Entry: the unit; found_fort_units holds the units found. Exit: 128 when no way is left, 1 when it has moved, else 0.
 */
s16 SlideFortUnit(FortUnit *unit)
{
    s16 free;
    s16 way;
    s16 i;
    s16 count;

    count = 0;
    free = 0;
    way = 0;
    i = 0;
    if (unit->stepY) {
        if (unit->stepY < 0) {
            way = WAY_UP;
        } else {
            way = WAY_DOWN;
        }
    }
    if (unit->stepX) {
        if (unit->stepX < 0) {
            way |= WAY_LEFT;
        } else {
            way |= WAY_RIGHT;
        }
    }
    for (i = 0; i < found_fort_unit_count; i++) {
        free |= TestFortUnitSides(unit, found_fort_units[i].unit, way);
        if (free) {
            count++;
        }
    }
    if (!free && !count) {
        if (unit->flags & 8) {
            free = unit->slideWay;
        } else {
            return WAY_FREE;
        }
    }
    if (free & (WAY_UP | WAY_DOWN) && free & (WAY_LEFT | WAY_RIGHT)) {
        return 0;
    }
    if (way != free) {
        i = 1;
        switch (free) {
        case WAY_UP:
        case WAY_DOWN:
            if (unit->stepY < 0) {
                unit->y--;
                unit->place.vy--;
            }
            if (unit->stepY > 0) {
                unit->y++;
                unit->place.vy++;
            }
            break;
        case WAY_LEFT:
        case WAY_RIGHT:
            if (unit->stepX < 0) {
                unit->x--;
                unit->place.vx--;
            }
            if (unit->stepX > 0) {
                unit->x++;
                unit->place.vx++;
            }
            break;
        case 0:
        default:
            i = 0;
            break;
        }
    } else {
        return 0;
    }
    if (i) {
        unit->flags |= 8;
        unit->slideWay = free;
    }
    return i;
}
