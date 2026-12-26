#include "game.h"

/* WHAT IT DOES: Finds a block of the data file.
 * HOW: Adds the start of the block to the start of the data.
 * Entry: the number of the block.
 * Exit: returns the address, or 0 when the block starts past the end of the file. */
/* @implements 0x0065DFF0 ff7 Object::FindHighwayBlock */
int Object::FindHighwayBlock(int blockNumber)
{
    int start;

    start = ((HighwayDataBlocks *)this)->blockStarts[blockNumber];
    if (start >= ((HighwayDataBlocks *)this)->size) {
        return 0;
    }
    return ((HighwayDataBlocks *)this)->data + start;
}
