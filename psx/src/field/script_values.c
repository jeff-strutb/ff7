/* The numbers in an opcode's arguments: written out, or in one of the variables.
 *
 * Before its arguments an opcode has up to three bytes that say, four bits for each argument, which bank it lies in:
 *   0          the number stands in the script
 *   1, 2       the saved variables from 0x000
 *   3, 4       from 0x100
 *   11, 12     from 0x200
 *   13, 14     from 0x300
 *   15, 7      from 0x400
 *   5, 6       the field's own variables, which nobody saves
 * The first of a pair means one byte, the second two. */
#include "ff7.h"
#include "field_script.h"

extern u8 savedVars[];
extern u8 tempVars[];

/* The trace of a variable's place and value, and what is done about a bank that does not exist. The Japanese release was
 * built without both: there such a bank gives 0, or nothing is stored. */
#ifdef JAPAN
#define TRACE_VARIABLE(place_title, value_title, digits)
#define BAD_ARGUMENT(message)
#else
#define TRACE_VARIABLE(place_title, value_title, digits) \
    if (TRACE_ON) { \
        ScriptTraceValue(place_title, variable, 4); \
        ScriptTraceValue(value_title, value, digits); \
    }
#define BAD_ARGUMENT(message) ScriptErrorShow(message);
#endif

/*
 * @routine field 800BEE10 ReadFieldArgumentByte
 * WHAT IT DOES: Gives an argument of one byte: a number from the script or a variable.
 * HOW: Finds the argument's bank, then reads the byte there. A bank that does not exist stops the scripts with a message.
 * Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode. Exit: the value.
 */
u8 ReadFieldArgumentByte(s16 kind, s16 at)
{
    s16 variable;
    u8 bank;
    u8 value;

    switch (kind) {
    case 1:
        bank = ARGUMENT(1) >> 4;
        break;
    case 2:
        bank = ARGUMENT(1) & 0xF;
        break;
    case 3:
        bank = ARGUMENT(2) >> 4;
        break;
    case 4:
        bank = ARGUMENT(2) & 0xF;
        break;
    case 5:
        bank = ARGUMENT(3) >> 4;
        break;
    case 6:
        bank = ARGUMENT(3) & 0xF;
        break;
    }
    switch (bank) {
    case 0:
        value = ARGUMENT(at);
        TRACE_VALUE("G cons=", value, 2)
        return value;
    case 1:
    case 2:
        variable = ARGUMENT(at);
        value = savedVars[variable];
        TRACE_VARIABLE("G indx=", "G glov=", 2)
        return value;
    case 3:
    case 4:
        variable = ARGUMENT(at) + 0x100;
        value = savedVars[variable];
        TRACE_VARIABLE("G indx=", "G glov=", 2)
        return value;
    case 11:
    case 12:
        variable = ARGUMENT(at) + 0x200;
        value = savedVars[variable];
        TRACE_VARIABLE("G indx=", "G glov=", 2)
        return value;
    case 13:
    case 14:
        variable = ARGUMENT(at) + 0x300;
        value = savedVars[variable];
        TRACE_VARIABLE("G indx=", "G glov=", 2)
        return value;
    case 7:
    case 15:
        variable = ARGUMENT(at) + 0x400;
        value = savedVars[variable];
        TRACE_VARIABLE("G indx=", "G glov=", 2)
        return value;
    case 5:
    case 6:
        variable = ARGUMENT(at);
        value = tempVars[variable];
        TRACE_VARIABLE("G indx=", "G mapv=", 2)
        return value;
    default:
        TRACE_VALUE("G data err=", bank, 2)
        BAD_ARGUMENT("Bad Event arg!")
        return 0;
    }
}

/*
 * @routine field 800BF3AC WriteFieldVariableByte
 * WHAT IT DOES: Puts one byte into the variable an argument names.
 * HOW: Finds the argument's bank, then stores there. A bank that cannot be written stops the scripts with a message.
 * Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode; the value. Exit: nothing.
 */
void WriteFieldVariableByte(s16 kind, s16 at, u8 value)
{
    s16 variable;
    u8 bank;

    switch (kind) {
    case 1:
        bank = ARGUMENT(1) >> 4;
        break;
    case 2:
        bank = ARGUMENT(1) & 0xF;
        break;
    case 3:
        bank = ARGUMENT(2) >> 4;
        break;
    case 4:
        bank = ARGUMENT(2) & 0xF;
        break;
    case 5:
        bank = ARGUMENT(3) >> 4;
        break;
    case 6:
        bank = ARGUMENT(3) & 0xF;
        break;
    }
    switch (bank) {
    case 1:
    case 2:
        variable = ARGUMENT(at);
        savedVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S glov=", 2)
        break;
    case 3:
    case 4:
        variable = ARGUMENT(at) + 0x100;
        savedVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S glov=", 2)
        break;
    case 11:
    case 12:
        variable = ARGUMENT(at) + 0x200;
        savedVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S glov=", 2)
        break;
    case 13:
    case 14:
        variable = ARGUMENT(at) + 0x300;
        savedVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S glov=", 2)
        break;
    case 7:
    case 15:
        variable = ARGUMENT(at) + 0x400;
        savedVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S glov=", 2)
        break;
    case 5:
    case 6:
        variable = ARGUMENT(at);
        tempVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S mapv=", 2)
        break;
    default:
        TRACE_VALUE("S data err=", bank, 2)
        BAD_ARGUMENT("Bad Event arg!")
        break;
    }
}

/*
 * @routine field 800BF908 ReadFieldArgumentWord
 * WHAT IT DOES: Gives an argument of two bytes: a number from the script or a variable.
 * HOW: Finds the argument's bank, then reads one or two bytes there, as the bank has it. One byte counts from 0 to 255.
 *      A bank that does not exist stops the scripts with a message.
 * Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode. Exit: the value.
 */
s16 ReadFieldArgumentWord(s16 kind, s16 at)
{
    s16 variable;
    u8 bank;
    s16 value;

    switch (kind) {
    case 1:
        bank = ARGUMENT(1) >> 4;
        break;
    case 2:
        bank = ARGUMENT(1) & 0xF;
        break;
    case 3:
        bank = ARGUMENT(2) >> 4;
        break;
    case 4:
        bank = ARGUMENT(2) & 0xF;
        break;
    case 5:
        bank = ARGUMENT(3) >> 4;
        break;
    case 6:
        bank = ARGUMENT(3) & 0xF;
        break;
    }
    switch (bank) {
    case 0:
        value = ARGUMENT(at);
        value |= ARGUMENT(at + 1) << 8;
        TRACE_VALUE("G cons=", value, 4)
        return value;
    case 1:
        variable = ARGUMENT(at);
        value = savedVars[variable];
        TRACE_VARIABLE("G indx=", "G glov=", 4)
        return value;
    case 2:
        variable = ARGUMENT(at);
        value = savedVars[variable];
        value |= savedVars[variable + 1] << 8;
        TRACE_VARIABLE("G indx=", "G glov=", 4)
        return value;
    case 3:
        variable = ARGUMENT(at) + 0x100;
        value = savedVars[variable];
        TRACE_VARIABLE("G indx=", "G glov=", 4)
        return value;
    case 4:
        variable = ARGUMENT(at) + 0x100;
        value = savedVars[variable];
        value |= savedVars[variable + 1] << 8;
        TRACE_VARIABLE("G indx=", "G glov=", 4)
        return value;
    case 11:
        variable = ARGUMENT(at) + 0x200;
        value = savedVars[variable];
        TRACE_VARIABLE("G indx=", "G glov=", 4)
        return value;
    case 12:
        variable = ARGUMENT(at) + 0x200;
        value = savedVars[variable];
        value |= savedVars[variable + 1] << 8;
        TRACE_VARIABLE("G indx=", "G glov=", 4)
        return value;
    case 13:
        variable = ARGUMENT(at) + 0x300;
        value = savedVars[variable];
        TRACE_VARIABLE("G indx=", "G glov=", 4)
        return value;
    case 14:
        variable = ARGUMENT(at) + 0x300;
        value = savedVars[variable];
        value |= savedVars[variable + 1] << 8;
        TRACE_VARIABLE("G indx=", "G glov=", 4)
        return value;
    case 15:
        variable = ARGUMENT(at) + 0x400;
        value = savedVars[variable];
        TRACE_VARIABLE("G indx=", "G glov=", 4)
        return value;
    case 7:
        variable = ARGUMENT(at) + 0x400;
        value = savedVars[variable];
        value |= savedVars[variable + 1] << 8;
        TRACE_VARIABLE("G indx=", "G glov=", 4)
        return value;
    case 5:
        variable = ARGUMENT(at);
        value = tempVars[variable];
        TRACE_VARIABLE("G indx=", "G mapv=", 4)
        return value;
    case 6:
        variable = ARGUMENT(at);
        value = tempVars[variable];
        value |= tempVars[variable + 1] << 8;
        TRACE_VARIABLE("G indx=", "G mapv=", 4)
        return value;
    default:
        TRACE_VALUE("G data err=", bank, 2)
        BAD_ARGUMENT("Bad Event arg!")
        return 0;
    }
}

/*
 * @routine field 800C0248 WriteFieldVariableWord
 * WHAT IT DOES: Puts a number into the variable an argument names, one byte of it or both as the bank has it.
 * HOW: Finds the argument's bank, then stores there. A bank that cannot be written stops the scripts with a message.
 * Entry: which argument's bank it is, 1 to 6; where the argument stands behind the opcode; the value. Exit: nothing.
 */
void WriteFieldVariableWord(s16 kind, s16 at, s16 value)
{
    s16 variable;
    u8 bank;

    switch (kind) {
    case 1:
        bank = ARGUMENT(1) >> 4;
        break;
    case 2:
        bank = ARGUMENT(1) & 0xF;
        break;
    case 3:
        bank = ARGUMENT(2) >> 4;
        break;
    case 4:
        bank = ARGUMENT(2) & 0xF;
        break;
    case 5:
        bank = ARGUMENT(3) >> 4;
        break;
    case 6:
        bank = ARGUMENT(3) & 0xF;
        break;
    }
    switch (bank) {
    case 1:
        variable = ARGUMENT(at);
        savedVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S glov=", 2)
        break;
    case 2:
        variable = ARGUMENT(at);
        savedVars[variable] = value;
        savedVars[variable + 1] = value >> 8;
        TRACE_VARIABLE("S indx=", "S glov=", 4)
        break;
    case 3:
        variable = ARGUMENT(at) + 0x100;
        savedVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S glov=", 2)
        break;
    case 4:
        variable = ARGUMENT(at) + 0x100;
        savedVars[variable] = value;
        savedVars[variable + 1] = value >> 8;
        TRACE_VARIABLE("S indx=", "S glov=", 4)
        break;
    case 11:
        variable = ARGUMENT(at) + 0x200;
        savedVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S glov=", 2)
        break;
    case 12:
        variable = ARGUMENT(at) + 0x200;
        savedVars[variable] = value;
        savedVars[variable + 1] = value >> 8;
        TRACE_VARIABLE("S indx=", "S glov=", 4)
        break;
    case 13:
        variable = ARGUMENT(at) + 0x300;
        savedVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S glov=", 2)
        break;
    case 14:
        variable = ARGUMENT(at) + 0x300;
        savedVars[variable] = value;
        savedVars[variable + 1] = value >> 8;
        TRACE_VARIABLE("S indx=", "S glov=", 4)
        break;
    case 15:
        variable = ARGUMENT(at) + 0x400;
        savedVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S glov=", 2)
        break;
    case 7:
        variable = ARGUMENT(at) + 0x400;
        savedVars[variable] = value;
        savedVars[variable + 1] = value >> 8;
        TRACE_VARIABLE("S indx=", "S glov=", 4)
        break;
    case 5:
        variable = ARGUMENT(at);
        tempVars[variable] = value;
        TRACE_VARIABLE("S indx=", "S mapv=", 2)
        break;
    case 6:
        variable = ARGUMENT(at);
        tempVars[variable] = value;
        tempVars[variable + 1] = value >> 8;
        TRACE_VARIABLE("S indx=", "S mapv=", 4)
        break;
    default:
        TRACE_VALUE("S data err=", bank, 2)
        BAD_ARGUMENT("Bad Event arg!")
        break;
    }
}
