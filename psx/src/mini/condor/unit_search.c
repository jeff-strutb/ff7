/* The searches for units: at a place, within reach, touching another unit. */
#include "condor.h"

/*
 * @routine condor 800A1EEC FindFortUnitsAt
 * WHAT IT DOES: Lists the units at a place and gives the nearest.
 * HOW: Looks through the forty units of both sides and leaves out fallen ones. The distance is the smaller of the
 *      two differences.
 * Entry: the place. Exit: the nearest unit's slot or -1; found_fort_units and found_fort_unit_count hold the list, each with slot 1.
 */
s16 FindFortUnitsAt(FortCursor *cursor)
{
    s16 x;
    s16 y;
    s16 i;
    s16 nearest;
    s16 least;
    s16 distance;
    s16 other;
    s16 unitX;
    s16 unitY;
    FortUnit *unit;

    found_fort_unit_count = 0;
    x = cursor->x;
    y = cursor->y;
    unit = fort_units;
    nearest = -1;
    least = 0x4000;
    for (i = 0; i < 40; unit++, i++) {
        if (unit->flags && !unit->fadeTime) {
            unitX = unit->x;
            if (unitX > x - 13 && unitX < x + 13) {
                unitY = unit->y;
                if (unitY > y - 10 && unitY < y + 14) {
                    found_fort_units[found_fort_unit_count].unit = unit;
                    found_fort_units[found_fort_unit_count].slot = 1;
                    found_fort_unit_count++;
                    distance = unitX - x;
                    if (distance < 0) {
                        distance = -distance;
                    }
                    other = unitY - y;
                    if (other < 0) {
                        other = -other;
                    }
                    if (distance > other) {
                        distance = other;
                    }
                    if (distance < least) {
                        least = distance;
                        nearest = i;
                    }
                }
            }
        }
    }
    return nearest;
}

/*
 * @routine condor 800A2068 FindFortUnitsNear
 * WHAT IT DOES: Lists the units that overlap a unit and gives the nearest.
 * HOW: Two units overlap when they are no further apart than half of both widths and the height of the lower one.
 *      The unit itself and fallen ones are left out. The distance is the smaller of the two differences.
 * Entry: the unit, the first slot, the slot after the last. Exit: the nearest unit's slot or -1; found_fort_units and
 *      found_fort_unit_count hold the list.
 */
s16 FindFortUnitsNear(FortUnit *unit, s16 first, s16 end)
{
    s16 reach;
    s16 least;
    s16 nearest;
    s16 i;
    s16 other;
    s16 distance;
    FortUnit *found;

    found_fort_unit_count = 0;
    least = 0x4000;
    nearest = -1;
    found = &fort_units[first];
    for (i = first; i < end; i++, found++) {
        if (!found->flags) {
            continue;
        }
        if (found->y < unit->y) {
            if (found->y < unit->y - unit->height) {
                continue;
            }
        } else if (unit->y < found->y - found->height) {
            continue;
        }
        reach = (found->width + unit->width) >> 1;
        if (found->x < unit->x) {
            if (found->x < unit->x - reach) {
                continue;
            }
        } else if (unit->x < found->x - reach) {
            continue;
        }
        if (found == unit) {
            continue;
        }
        if (found->fadeTime) {
            continue;
        }
        found_fort_units[found_fort_unit_count].unit = found;
        found_fort_units[found_fort_unit_count].slot = i;
        found_fort_unit_count++;
        distance = found->x - unit->x;
        if (distance < 0) {
            distance = -distance;
        }
        other = found->y - unit->y;
        if (other < 0) {
            other = -other;
        }
        if (distance > other) {
            distance = other;
        }
        if (distance < least) {
            least = distance;
            nearest = i;
        }
    }
    return nearest;
}

/*
 * @routine condor 800A224C FindFortUnitsInArea
 * WHAT IT DOES: Lists the units within the reach of a unit and gives the nearest.
 * HOW: The unit's height is the reach up and down, both widths together the reach to the sides. Fallen units are left
 *      out. The distance is the smaller of the two differences.
 * Entry: the unit, the first slot, the slot after the last. Exit: the nearest unit's slot or -1; found_fort_units and
 *      found_fort_unit_count hold the list.
 */
s16 FindFortUnitsInArea(FortUnit *unit, s16 first, s16 end)
{
    s16 reach;
    s16 least;
    s16 nearest;
    s16 i;
    s16 other;
    s16 distance;
    s16 height;
    FortUnit *found;

    found_fort_unit_count = 0;
    least = 0x4000;
    nearest = -1;
    found = &fort_units[first];
    height = unit->height;
    for (i = first; i < end; i++, found++) {
        if (!found->flags) {
            continue;
        }
        if (found->y < unit->y) {
            if (found->y < unit->y - height) {
                continue;
            }
        } else if (unit->y < found->y - height) {
            continue;
        }
        reach = found->width + unit->width;
        if (found->x < unit->x) {
            if (found->x < unit->x - reach) {
                continue;
            }
        } else if (unit->x < found->x - reach) {
            continue;
        }
        if (found->fadeTime) {
            continue;
        }
        found_fort_units[found_fort_unit_count].unit = found;
        found_fort_units[found_fort_unit_count].slot = i;
        found_fort_unit_count++;
        distance = found->x - unit->x;
        if (distance < 0) {
            distance = -distance;
        }
        other = found->y - unit->y;
        if (other < 0) {
            other = -other;
        }
        if (distance > other) {
            distance = other;
        }
        if (distance < least) {
            least = distance;
            nearest = i;
        }
    }
    return nearest;
}

/*
 * @routine condor 800A2414 CountFortUnitsTouching
 * WHAT IT DOES: Counts the units that stand in the way of a place for a new unit.
 * HOW: The place is 28 wide and 22 high whatever the unit is. Fallen units count too.
 * Entry: the unit that is placed, the first slot, the slot after the last. Exit: found_fort_unit_count is the number.
 */
void CountFortUnitsTouching(FortUnit *unit, s16 first, s16 end)
{
    s16 touches;
    s16 reach;
    s16 i;
    FortUnit *found;

    found_fort_unit_count = 0;
    found = &fort_units[first];
    for (i = first; i < end; found++, i++) {
        if (found->flags) {
            touches = 0;
            reach = (found->width + 28) >> 1;
            if (found->x < unit->x) {
                if (found->x >= unit->x - reach) {
                    touches++;
                }
            } else if (unit->x >= found->x - reach) {
                touches++;
            }
            if (touches) {
                touches = 0;
                if (found->y < unit->y) {
                    if (found->y >= unit->y - 22) {
                        touches++;
                    }
                } else if (unit->y >= found->y - found->height) {
                    touches++;
                }
                if (touches && found != unit) {
                    found_fort_unit_count++;
                }
            }
        }
    }
}

/*
 * @routine condor 800A254C TouchesFortUnit
 * WHAT IT DOES: Tells whether a unit touches a certain other unit.
 * HOW: The test of the search, for one slot.
 * Entry: the unit, the other one's slot. Exit: that slot, or -1 when they do not touch.
 */
s16 TouchesFortUnit(FortUnit *unit, s16 slot)
{
    s16 touches;
    s16 reach;
    s16 result;
    FortUnit *found;

    result = -1;
    found = &fort_units[slot];
    if (found->flags) {
        touches = 0;
        reach = (found->width + unit->width) >> 1;
        if (found->x < unit->x) {
            if (found->x >= unit->x - reach) {
                touches++;
            }
        } else if (unit->x >= found->x - reach) {
            touches++;
        }
        if (touches) {
            touches = 0;
            if (found->y < unit->y) {
                if (found->y >= unit->y - unit->height) {
                    touches++;
                }
            } else if (unit->y >= found->y - found->height) {
                touches++;
            }
            if (touches && found != unit) {
                result = slot;
            }
        }
    }
    return result;
}
