#include "game.h"

/* WHAT IT DOES: Does nothing. It stands where the PlayStation game loads the letters for its
 *      test text.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065E730 ff7 LoadSnowboardFont */
void LoadSnowboardFont(void)
{
}

/* WHAT IT DOES: Makes the memory for the lines of test text of the snowboard game.
 * HOW: Keeps the six values and takes memory for columns times rows letters and a closing zero.
 *      The place to write to is set to the start, and the text is made empty.
 * Entry: left and top edge, columns, rows, and two more values in the way the PlayStation's
 *        text stream takes them.
 * Exit: returns 1. */
/* @implements 0x0065E735 ff7 OpenSnowboardText */
int OpenSnowboardText(int left, int top, int columns, int rows, int background, int letterLimit)
{
    snowboardTextLeft = left;
    snowboardTextTop = top;
    snowboardTextColumns = columns;
    snowboardTextRows = rows;
    snowboardTextBackground = background;
    snowboardTextLimit = letterLimit;
    snowboardTextStart = AllocSnowboardMemory(columns * rows + 1);
    snowboardTextEnd = snowboardTextStart;
    *(u8 *)snowboardTextEnd = 0;
    return 1;
}

/* WHAT IT DOES: Adds a formatted line to the test text of the snowboard game.
 * HOW: Writes with vsprintf at the place kept and moves the place on by the letters written.
 *      Nothing looks whether there is still room.
 * Entry: the format and its values.
 * Exit: returns how many letters were written. */
/* @implements 0x0065E7A0 ff7 AddSnowboardText */
int AddSnowboardText(int format, int firstValue)
{
    int length;
    int list;

    list = (int)&firstValue;
    length = vsprintf((int)snowboardTextEnd, format, list);
    if (length > 0) {
        *(int *)&snowboardTextEnd += length;
    }
    list = 0;
    return length;
}

/* WHAT IT DOES: Empties the test text of the snowboard game.
 * HOW: Sets the place to write to back to the start of the memory.
 * Entry: the stream is not used.
 * Exit: the next text begins at the start again. */
/* @implements 0x0065E7E8 ff7 ClearSnowboardText */
void ClearSnowboardText(int stream)
{
    snowboardTextEnd = snowboardTextStart;
}

/* WHAT IT DOES: Frees the memory for the test text of the snowboard game.
 * HOW: Hands the start of the memory to FreeSnowboardMemory.
 * Entry: nothing.
 * Exit: the memory is given back; the pointer to it is not cleared. */
/* @implements 0x0065E7F7 ff7 CloseSnowboardText */
void CloseSnowboardText(void)
{
    MemoryBlock *memory;

    memory = snowboardTextStart;
    FreeSnowboardMemory((int)memory);
}
