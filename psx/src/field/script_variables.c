/* Opcodes that wait and that set, look up and search the variables. */
#include "ff7.h"
#include "field_script.h"

extern u8 script_trace_text[];
extern u16 entityWait[];
extern u8 savedVars[];
extern u8 tempVars[];

/*
 * @routine field 800C0B54 OpcodeBad
 * WHAT IT DOES: Stands for every opcode that does not exist: stops the scripts with a message.
 * HOW: With the trace on it shows the opcode's number, the eight bytes behind it, and makes window 3 red instead.
 *      In the Japanese release there is no message; the entity only stands still.
 * Entry: nothing. Exit: the turn is over; the script does not move on.
 */
s32 OpcodeBad(void)
{
#ifndef JAPAN
    if (TRACE_ON) {
        TextHexByte(currentOpcode, script_trace_text);
        TextAppend(script_trace_text, "???");
        ScriptTraceOpcode(script_trace_text, 8);
        DebugWindowColor(3, 127, 0, 0);
    } else {
        ScriptErrorShow("Bad Event code!");
    }
#endif
    return TURN_OVER;
}

/*
 * @routine field 800C0BE8 NoOperationOpcode
 * WHAT IT DOES: Opcode 5F: does nothing for one turn.
 * HOW: Moves the script's place on by one byte.
 * Entry: nothing. Exit: the turn is over.
 */
s32 NoOperationOpcode(void)
{
    PLACE++;
    return TURN_OVER;
}

/*
 * @routine field 800C0C18 WaitFramesOpcode
 * WHAT IT DOES: Opcode 24, wait: lets the entity rest for a number of frames.
 * HOW: The first time it takes the count from the script. Then it counts down, one each turn, and goes on at 1.
 * Entry: nothing. Exit: the turn is over until the wait ends.
 */
s32 WaitFramesOpcode(void)
{
    TRACE_OPCODE("wait", 2)
    if (entityWait[currentEntity] == 0) {
        entityWait[currentEntity] = ARGUMENT(1);
        entityWait[currentEntity] |= ARGUMENT(2) << 8;
        TRACE_VALUE("wait_st=", entityWait[currentEntity], 4)
        if (entityWait[currentEntity] != 0) {
            return TURN_OVER;
        }
        PLACE += 3;
        return TURN_OVER;
    } else if (entityWait[currentEntity] == 1) {
        TRACE_VALUE("wait_end=", entityWait[currentEntity], 4)
        entityWait[currentEntity] = 0;
        PLACE += 3;
        return GO_ON;
    } else {
        TRACE_VALUE("wait=", entityWait[currentEntity], 4)
        entityWait[currentEntity]--;
        return TURN_OVER;
    }
}

/*
 * @routine field 800C0DE0 SetByteOpcode
 * WHAT IT DOES: Opcode 80, set: gives a variable a value of one byte.
 * HOW: The second argument goes to the variable the first one names.
 * Entry: nothing. Exit: goes on.
 */
s32 SetByteOpcode(void)
{
    TRACE_OPCODE("set", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(2, 3));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800C0E5C SetWordOpcode
 * WHAT IT DOES: Opcode 81, set2: gives a variable a value of two bytes.
 * HOW: The second argument goes to the variable the first one names.
 * Entry: nothing. Exit: goes on.
 */
s32 SetWordOpcode(void)
{
    TRACE_OPCODE("set2", 4)
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(2, 3));
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800C0EDC GetLowByteOpcode
 * WHAT IT DOES: Opcode 9A, lbyte: gives a variable the low byte of a value.
 * HOW: Reads one byte of the second argument and stores it where the first one names.
 * Entry: nothing. Exit: goes on.
 */
s32 GetLowByteOpcode(void)
{
    TRACE_OPCODE("lbyte", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(2, 3));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800C0F58 GetHighByteOpcode
 * WHAT IT DOES: Opcode 9B, hbyte: gives a variable the high byte of a value.
 * HOW: Reads two bytes of the second argument and stores the upper one where the first names.
 * Entry: nothing. Exit: goes on.
 */
s32 GetHighByteOpcode(void)
{
    TRACE_OPCODE("hbyte", 4)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentWord(2, 3) >> 8);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800C0FD8 JoinBytesOpcode
 * WHAT IT DOES: Opcode 9C, 2byte: puts two values of one byte together to one of two bytes.
 * HOW: The second argument is the low byte, the third the high one; the first names the variable.
 * Entry: nothing. Exit: goes on.
 */
s32 JoinBytesOpcode(void)
{
    s16 value;

    TRACE_OPCODE("2byte", 5)
    value = ReadFieldArgumentByte(2, 4);
    value |= ReadFieldArgumentByte(4, 5) << 8;
    WriteFieldVariableWord(1, 3, value);
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800C107C SetArrayByteOpcode
 * WHAT IT DOES: Opcode 9D, setx: gives a variable a value; which variable is worked out.
 * HOW: The place is the byte in the script plus an argument, counted from where the first bank begins. It is held at
 *      the last variable there is. The bank must be one of those for single bytes; others are ignored.
 * Entry: nothing. Exit: goes on.
 */
s32 SetArrayByteOpcode(void)
{
    s16 variable;
    u8 bank;
    u8 value;

    TRACE_OPCODE("setx", 6)
    bank = ARGUMENT(1) >> 4;
    variable = ReadFieldArgumentWord(2, 3) + ARGUMENT(3);
    value = ReadFieldArgumentByte(4, 5);
    switch (bank) {
    case 15:
        variable += 0x100;
    case 13:
        variable += 0x100;
    case 11:
        variable += 0x100;
    case 3:
        variable += 0x100;
    case 1:
        if (variable >= 0x500) {
            variable = 0x4FF;
        }
        savedVars[variable] = value;
        break;
    case 5:
        if (variable >= 0x100) {
            variable = 0xFF;
        }
        tempVars[variable] = value;
        break;
    }
    PLACE += 7;
    return GO_ON;
}

/*
 * @routine field 800C1214 GetArrayByteOpcode
 * WHAT IT DOES: Opcode 9E, getx: reads a variable; which one is worked out.
 * HOW: Finds the variable as setx does and stores its byte where the last argument names. For a bank that does not
 *      count, what it stores was never set.
 * Entry: nothing. Exit: goes on.
 */
s32 GetArrayByteOpcode(void)
{
    s16 variable;
    u8 bank;
    u8 value;

    TRACE_OPCODE("getx", 6)
    bank = ARGUMENT(1) >> 4;
    variable = ReadFieldArgumentWord(2, 3) + ARGUMENT(3);
    switch (bank) {
    case 15:
        variable += 0x100;
    case 13:
        variable += 0x100;
    case 11:
        variable += 0x100;
    case 3:
        variable += 0x100;
    case 1:
        if (variable >= 0x500) {
            variable = 0x4FF;
        }
        value = savedVars[variable];
        break;
    case 5:
        if (variable >= 0x100) {
            variable = 0xFF;
        }
        value = tempVars[variable];
        break;
    }
    WriteFieldVariableByte(4, 5, value);
    PLACE += 7;
    return GO_ON;
}

/*
 * @routine field 800C13B0 FindArrayByteOpcode
 * WHAT IT DOES: Opcode 9F, srchx: looks for a value in a row of variables and says in which one it stands.
 * HOW: The row's two ends are found as setx finds its variable, and both count. The last argument gets the number of
 *      the first variable with the value, counted as setx counts, or -1.
 * Entry: nothing. Exit: goes on.
 */
s32 FindArrayByteOpcode(void)
{
    s16 last;
    s16 first;
    s16 variable;
    u8 bank;
    u8 value;

    TRACE_OPCODE("srchx", 8)
    bank = ARGUMENT(1) >> 4;
    first = ReadFieldArgumentWord(2, 5) + ARGUMENT(4);
    last = ReadFieldArgumentWord(3, 7) + ARGUMENT(4);
    value = ReadFieldArgumentByte(4, 9);
    switch (bank) {
    case 15:
        first += 0x100;
        last += 0x100;
    case 13:
        first += 0x100;
        last += 0x100;
    case 11:
        first += 0x100;
        last += 0x100;
    case 3:
        first += 0x100;
        last += 0x100;
    case 1:
        if (first >= 0x500) {
            first = 0x4FF;
        }
        if (last >= 0x500) {
            last = 0x4FF;
        }
        for (variable = first; variable <= last; variable++) {
            if (savedVars[variable] == value) {
                WriteFieldVariableWord(6, 10, variable);
                PLACE += 11;
                return GO_ON;
            }
        }
        break;
    case 5:
        if (first >= 0x100) {
            first = 0xFF;
        }
        if (last >= 0x100) {
            last = 0xFF;
        }
        for (variable = first; variable <= last; variable++) {
            if (tempVars[variable] == value) {
                WriteFieldVariableWord(6, 10, variable);
                PLACE += 11;
                return GO_ON;
            }
        }
        break;
    }
    WriteFieldVariableWord(6, 10, -1);
    PLACE += 11;
    return GO_ON;
}

/*
 * @routine field 800C1674 SetBitOpcode
 * WHAT IT DOES: Opcode 82, biton: sets one bit of a variable.
 * HOW: The second argument is the bit's number.
 * Entry: nothing. Exit: goes on.
 */
s32 SetBitOpcode(void)
{
    TRACE_OPCODE("biton", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) | (1 << ReadFieldArgumentByte(2, 3)));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800C1714 ClearBitOpcode
 * WHAT IT DOES: Opcode 83, bitof: clears one bit of a variable.
 * HOW: The second argument is the bit's number.
 * Entry: nothing. Exit: goes on.
 */
s32 ClearBitOpcode(void)
{
    TRACE_OPCODE("bitof", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) & ~(1 << ReadFieldArgumentByte(2, 3)));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800C17B8 ToggleBitOpcode
 * WHAT IT DOES: Opcode 84, bitxr: turns one bit of a variable over.
 * HOW: The second argument is the bit's number.
 * Entry: nothing. Exit: goes on.
 */
s32 ToggleBitOpcode(void)
{
    TRACE_OPCODE("bitxr", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) ^ (1 << ReadFieldArgumentByte(2, 3)));
    PLACE += 4;
    return GO_ON;
}
