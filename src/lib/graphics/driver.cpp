#include "game.h"

/* WHAT IT DOES: Frees the table of the functions of a graphics driver.
 * HOW: Does nothing when there is no table.
 * Entry: the table, or 0.
 * Exit: nothing. */
/* @implements 0x006A2000 ff7 FreeDriverTable */
void FreeDriverTable(DriverTable *driverArg)
{
    if (driverArg) {
        FreeMemory((int)driverArg, "C:\\lib\\src\\graphics\\driver.cpp", 10);
    }
}

/* WHAT IT DOES: Allocates an empty table for the functions of a graphics driver.
 * HOW: Takes 240 cleared bytes, room for 60 functions.
 * Entry: nothing.
 * Exit: the table, or 0 without memory. */
/* @implements 0x006A201E ff7 NewDriverTable */
DriverTable *NewDriverTable(void)
{
    void *table;

    table = AllocateClearedMemory(1, 240, "C:\\lib\\src\\graphics\\driver.cpp", 18);
    return (DriverTable *)table;
}
