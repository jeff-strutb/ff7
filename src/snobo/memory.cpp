#include "game.h"

/* WHAT IT DOES: Gives a block of memory to the snowboard game.
 * HOW: Takes one cleared item of the given size, under the name and line of this source file.
 * Entry: the size in bytes.
 * Exit: returns the memory. */
/* @implements 0x0065E6F0 ff7 AllocSnowboardMemory */
MemoryBlock *AllocSnowboardMemory(int size)
{
    return (MemoryBlock *)AllocateClearedMemory(1, size, snowboardMemorySource, 6);
}

/* WHAT IT DOES: Frees a block of memory of the snowboard game.
 * HOW: Hands it to FreeMemory with the name and line of this source file.
 * Entry: the memory.
 * Exit: nothing. */
/* @implements 0x0065E70A ff7 FreeSnowboardMemory */
void FreeSnowboardMemory(int block)
{
    FreeMemory(block, "C:\\FF7\\snobo\\memory.cpp", 11);
}
