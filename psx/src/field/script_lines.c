/* Opcodes for the lines on the ground that belong to entities. */
#include "ff7.h"
#include "field_script.h"

#define MOST_LINES 32

extern s16 fieldLineCount;
extern u8 entityLine[];
extern WatchLine watch_lines[];

/*
 * @routine field 800C1858 AddLineOpcode
 * WHAT IT DOES: Opcode D0, line: makes the entity a line on the ground, from one point to another.
 * HOW: Takes the next of the 32 lines, reads its two ends from the script, switches it on and notes whose it is
 *      (the byte at 0x0D). When all are taken it stops the scripts with a message; in
 *      the Japanese release they go on without the line.
 * Entry: nothing. Exit: goes on.
 */
s32 AddLineOpcode(void)
{
    s16 value;

    TRACE_OPCODE("line", 8)
    if (fieldLineCount >= MOST_LINES) {
#ifndef JAPAN
        ScriptErrorShow("many lineobj!");
#endif
        PLACE += 13;
        return GO_ON;
    }
    entityLine[currentEntity] = fieldLineCount;
    value = ARGUMENT(1);
    value |= ARGUMENT(2) << 8;
    watch_lines[fieldLineCount].ax = value;
    value = ARGUMENT(3);
    value |= ARGUMENT(4) << 8;
    watch_lines[fieldLineCount].ay = value;
    value = ARGUMENT(5);
    value |= ARGUMENT(6) << 8;
    watch_lines[fieldLineCount].az = value;
    value = ARGUMENT(7);
    value |= ARGUMENT(8) << 8;
    watch_lines[fieldLineCount].bx = value;
    value = ARGUMENT(9);
    value |= ARGUMENT(10) << 8;
    watch_lines[fieldLineCount].by = value;
    value = ARGUMENT(11);
    value |= ARGUMENT(12) << 8;
    watch_lines[fieldLineCount].bz = value;
    watch_lines[fieldLineCount].on = 1;
    watch_lines[fieldLineCount].entity = currentEntity;
    fieldLineCount++;
    PLACE += 13;
    return GO_ON;
}

/*
 * @routine field 800C1AB4 MoveLineOpcode
 * WHAT IT DOES: Opcode D3, sline: moves the entity's line to another place.
 * HOW: The six numbers may come from variables.
 * Entry: nothing. Exit: goes on.
 */
s32 MoveLineOpcode(void)
{
    s16 line;

    TRACE_OPCODE("sline", 8)
    line = entityLine[currentEntity];
    watch_lines[line].ax = ReadFieldArgumentWord(1, 4);
    watch_lines[line].ay = ReadFieldArgumentWord(2, 6);
    watch_lines[line].az = ReadFieldArgumentWord(3, 8);
    watch_lines[line].bx = ReadFieldArgumentWord(4, 10);
    watch_lines[line].by = ReadFieldArgumentWord(5, 12);
    watch_lines[line].bz = ReadFieldArgumentWord(6, 14);
    PLACE += 16;
    return GO_ON;
}

/*
 * @routine field 800C1BF4 SwitchLineOpcode
 * WHAT IT DOES: Opcode D1, linon: switches the entity's line on or off.
 * HOW: A line that is switched off also forgets that the player stands in it.
 * Entry: nothing. Exit: goes on.
 */
s32 SwitchLineOpcode(void)
{
    TRACE_OPCODE("linon", 1)
    watch_lines[entityLine[currentEntity]].on = ARGUMENT(1);
    if (ARGUMENT(1) == 0) {
        watch_lines[entityLine[currentEntity]].inside = 0;
    }
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C1D24 SetLineSlideOpcode
 * WHAT IT DOES: Opcode 2B, slip: says whether the player slides along where the entity's line stands.
 * HOW: Puts the argument in the line's record.
 * Entry: nothing. Exit: goes on.
 */
s32 SetLineSlideOpcode(void)
{
    TRACE_OPCODE("slip", 1)
    watch_lines[entityLine[currentEntity]].slides = ARGUMENT(1);
    PLACE += 2;
    return GO_ON;
}
