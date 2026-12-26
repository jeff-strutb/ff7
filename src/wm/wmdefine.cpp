#include "game.h"

/* WHAT IT DOES: Takes the memory of the world map and shares it out.
 * HOW: One piece of 948225 bytes. Only two of the parts are used: the one for the blocks of the
 *      ground and the one for the primitives. The others lie where the pictures and tables lay
 *      in the older version.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00750D00 ff7 AllocWorldMemory */
void AllocWorldMemory(void)
{
    worldMemory = AllocateMemory(0xe7801, "C:\\FF7\\src\\wm\\wmdefine.cpp", 31);
    if (worldMemory) {
        worldMemoryStart = worldMemory;
        worldMemoryPartB = (MemoryBlock *)((int)worldMemory + 0x79000);
        worldMemoryPartC = worldMemory;
        worldMemoryPartD = (MemoryBlock *)((int)worldMemory + 0x23800);
        worldMemoryPartE = (MemoryBlock *)((int)worldMemory + 0x33600);
        worldMemoryPartF = (MemoryBlock *)((int)worldMemory + 0x38c00);
        worldBlockBuffer = (MemoryBlock *)((int)worldMemory + 0x3f000);
        worldPrimMemory = (int)worldMemory + 0xa6800;
    }
}

/* WHAT IT DOES: Gives the memory of the world map back.
 * HOW: Clears all addresses that pointed into it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00750DA3 ff7 FreeWorldMemory */
void FreeWorldMemory(void)
{
    if (worldMemory) {
        FreeMemory((int)worldMemory, "C:\\FF7\\src\\wm\\wmdefine.cpp", 52);
        worldMemory = 0;
        worldBlockBuffer = 0;
        worldMemoryPartE = worldBlockBuffer;
        worldMemoryPartD = worldMemoryPartE;
        worldMemoryPartB = worldMemoryPartD;
        worldMemoryStart = worldMemoryPartB;
        worldMemoryPartF = 0;
        worldMemoryPartC = worldMemoryPartF;
        worldPrimMemory = 0;
    }
}
