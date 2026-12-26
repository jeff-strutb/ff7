/* Opcodes that show and hide the states of the background's groups of tiles, a bit for each state. */
#include "ff7.h"
#include "script_opcodes.h"

/*
 * @routine field 800CCA68 ShowTileStateOpcode
 * WHAT IT DOES: Opcode E0, bgon: shows one state of a group of tiles.
 * HOW: The arguments are the group and the number of the bit.
 * Entry: nothing. Exit: goes on.
 */
s32 ShowTileStateOpcode(void)
{
    u8 group;
    u8 state;

    TRACE_OPCODE("bgon", 3)
    group = ReadFieldArgumentByte(1, 2);
    state = ReadFieldArgumentByte(2, 3);
    fieldState->tileGroupStates[group] |= 1 << state;
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CCB10 HideTileStateOpcode
 * WHAT IT DOES: Opcode E1, bgoff: hides one state of a group of tiles.
 * HOW: The arguments are the group and the number of the bit.
 * Entry: nothing. Exit: goes on.
 */
s32 HideTileStateOpcode(void)
{
    u8 group;
    u8 state;

    TRACE_OPCODE("bgoff", 3)
    group = ReadFieldArgumentByte(1, 2);
    state = ReadFieldArgumentByte(2, 3);
    fieldState->tileGroupStates[group] &= ~(1 << state);
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CCBBC HideTileGroupOpcode
 * WHAT IT DOES: Opcode E4, bgclr: hides all states of a group of tiles.
 * HOW: The argument is the group.
 * Entry: nothing. Exit: goes on.
 */
s32 HideTileGroupOpcode(void)
{
    TRACE_OPCODE("bgclr", 3)
    fieldState->tileGroupStates[ReadFieldArgumentByte(2, 2)] = 0;
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CCC3C NextTileStateOpcode
 * WHAT IT DOES: Opcode E2, bgrol: goes on to the next state of a group of tiles.
 * HOW: Moves the group's bits up by one. The last one falls out and does not come back at the other end.
 * Entry: nothing. Exit: goes on.
 */
s32 NextTileStateOpcode(void)
{
    TRACE_OPCODE("bgrol", 3)
    fieldState->tileGroupStates[ReadFieldArgumentByte(2, 2)] <<= 1;
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CCCC8 PreviousTileStateOpcode
 * WHAT IT DOES: Opcode E3: goes back to the state before of a group of tiles.
 * HOW: Moves the group's bits down by one. The trace has the name of opcode E2 here too.
 * Entry: nothing. Exit: goes on.
 */
s32 PreviousTileStateOpcode(void)
{
    TRACE_OPCODE("bgrol", 3)
    fieldState->tileGroupStates[ReadFieldArgumentByte(2, 2)] >>= 1;
    PLACE += 3;
    return GO_ON;
}
