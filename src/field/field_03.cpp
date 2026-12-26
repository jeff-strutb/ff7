#include "game.h"

/* WHAT IT DOES: Fills a point of the field with three values.
 * HOW: Stores them one by one.
 * Entry: the point, place across, place along, height.
 * Exit: nothing; the point is set. */
/* @implements 0x00649600 ff7 SetFieldPoint */
void SetFieldPoint(FieldPoint *point, int xArg, int yArg, int zArg)
{
    point->x = xArg;
    point->y = yArg;
    point->z = zArg;
}
