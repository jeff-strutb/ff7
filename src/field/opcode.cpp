#include "game.h"

#pragma pack(push, 1)
/* head of the field's script file, up to the names of its entities */
typedef struct ScriptFile {
    u8 _00[32]; /* 0x00 */
    u8 names[1];  /* 0x20: 8 bytes for each entity, then the offsets of the extra blocks */
} ScriptFile;
#pragma pack(pop)

/* WHAT IT DOES: Reads one 8-bit argument of a field opcode, a plain number or a variable.
 * HOW: The half byte that names the bank is picked out of the three bytes behind the opcode.
 *      Banks 1 to 4, 11 to 15 and 7 are five blocks of 256 saved variables, banks 5 and 6 the
 *      variables that last as long as the field. Bank 0 gives the byte in the script itself.
 *      The banks of a pair do the same here. Any other bank gives 0.
 * Entry: which bank half byte is used, 1 to 6; place of the argument behind the opcode.
 * Exit: the value. */
/* @implements 0x0060F6C0 ff7 ReadFieldArgumentByte */
u8 ReadFieldArgumentByte(s16 bankIndex, s16 argumentPlace)
{
    s16 variable;
    u8 bankNumber;
    u8 result;

    switch (bankIndex) {
    case 1:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) >> 4 & 0xf;
        break;
    case 2:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) & 0xf;
        break;
    case 3:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) >> 4 & 0xf;
        break;
    case 4:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0xf;
        break;
    case 5:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) >> 4 & 0xf;
        break;
    case 6:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) & 0xf;
    }
    switch (bankNumber) {
    case 0:
        result = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        return result;
        break;
    case 1:
    case 2:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        result = savedVars[variable];
        return result;
        break;
    case 3:
    case 4:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 256;
        result = savedVars[variable];
        return result;
        break;
    case 11:
    case 12:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 512;
        result = savedVars[variable];
        return result;
        break;
    case 13:
    case 14:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 768;
        result = savedVars[variable];
        return result;
        break;
    case 7:
    case 15:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 0x400;
        result = savedVars[variable];
        return result;
        break;
    case 5:
    case 6:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        result = tempVars[variable];
        return result;
        break;
    default:
        return 0;
    }
}

/* WHAT IT DOES: Writes an 8-bit value to the variable that an argument of a field opcode names.
 * HOW: The half byte that names the bank is picked out of the three bytes behind the opcode.
 *      Banks 1 to 4, 11 to 15 and 7 are five blocks of 256 saved variables, banks 5 and 6 the
 *      variables that last as long as the field. A value for bank 0 or an unknown bank is
 *      dropped.
 * Entry: which bank half byte is used, 1 to 6; place of the argument behind the opcode; the
 *        value.
 * Exit: nothing. */
/* @implements 0x0060F9ED ff7 WriteFieldVariableByte */
void WriteFieldVariableByte(s16 bankIndex, s16 argumentPlace, u8 value)
{
    s16 variable;
    u8 bankNumber;

    switch (bankIndex) {
    case 1:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) >> 4 & 0xf;
        break;
    case 2:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) & 0xf;
        break;
    case 3:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) >> 4 & 0xf;
        break;
    case 4:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0xf;
        break;
    case 5:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) >> 4 & 0xf;
        break;
    case 6:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) & 0xf;
    }
    switch (bankNumber) {
    case 1:
    case 2:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        savedVars[variable] = value;
        break;
    case 3:
    case 4:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 256;
        savedVars[variable] = value;
        break;
    case 11:
    case 12:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 512;
        savedVars[variable] = value;
        break;
    case 13:
    case 14:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 768;
        savedVars[variable] = value;
        break;
    case 7:
    case 15:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 0x400;
        savedVars[variable] = value;
        break;
    case 5:
    case 6:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        tempVars[variable] = value;
    }
}

/* WHAT IT DOES: Reads one 16-bit argument of a field opcode, a plain number or a variable.
 * HOW: The half byte that names the bank is picked out of the three bytes behind the opcode.
 *      Banks 1 to 4, 11 to 15 and 7 are five blocks of 256 saved variables, banks 5 and 6 the
 *      variables that last as long as the field. Bank 0 gives the two bytes in the script,
 *      lower one first. Banks 1, 3, 11, 13, 15 and 5 give a single byte, banks 2, 4, 12, 14, 7
 *      and 6 two bytes. Any other bank gives 0.
 * Entry: which bank half byte is used, 1 to 6; place of the argument behind the opcode.
 * Exit: the value, with its sign. */
/* @implements 0x0060FCDC ff7 ReadFieldArgumentWord */
s16 ReadFieldArgumentWord(s16 bankIndex, s16 argumentPlace)
{
    s16 variable;
    u8 bankNumber;
    s16 result;

    switch (bankIndex) {
    case 1:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) >> 4 & 0xf;
        break;
    case 2:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) & 0xf;
        break;
    case 3:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) >> 4 & 0xf;
        break;
    case 4:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0xf;
        break;
    case 5:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) >> 4 & 0xf;
        break;
    case 6:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) & 0xf;
    }
    switch (bankNumber) {
    case 0:
        result = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        result |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace + 1) * 256;
        return result;
        break;
    case 1:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        result = savedVars[variable];
        return result;
        break;
    case 2:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        result = savedVars[variable];
        result |= savedVarsHigh[variable] * 256;
        return result;
        break;
    case 3:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 256;
        result = savedVars[variable];
        return result;
        break;
    case 4:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 256;
        result = savedVars[variable];
        result |= savedVarsHigh[variable] * 256;
        return result;
        break;
    case 11:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 512;
        result = savedVars[variable];
        return result;
        break;
    case 12:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 512;
        result = savedVars[variable];
        result |= savedVarsHigh[variable] * 256;
        return result;
        break;
    case 13:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 768;
        result = savedVars[variable];
        return result;
        break;
    case 14:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 768;
        result = savedVars[variable];
        result |= savedVarsHigh[variable] * 256;
        return result;
        break;
    case 15:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 0x400;
        result = savedVars[variable];
        return result;
        break;
    case 7:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 0x400;
        result = savedVars[variable];
        result |= savedVarsHigh[variable] * 256;
        return result;
        break;
    case 5:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        result = tempVars[variable];
        return result;
        break;
    case 6:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        result = tempVars[variable];
        result |= tempVarsHigh[variable] * 256;
        return result;
        break;
    default:
        return 0;
    }
}

/* WHAT IT DOES: Writes a 16-bit value to the variable that an argument of a field opcode names.
 * HOW: The half byte that names the bank is picked out of the three bytes behind the opcode.
 *      Banks 1 to 4, 11 to 15 and 7 are five blocks of 256 saved variables, banks 5 and 6 the
 *      variables that last as long as the field. Banks 1, 3, 11, 13, 15 and 5 keep only the
 *      lower byte, banks 2, 4, 12, 14, 7 and 6 both. A value for bank 0 or an unknown bank is
 *      dropped.
 * Entry: which bank half byte is used, 1 to 6; place of the argument behind the opcode; the
 *        value.
 * Exit: nothing. */
/* @implements 0x0061028E ff7 WriteFieldVariableWord */
void WriteFieldVariableWord(s16 bankIndex, s16 argumentPlace, int value)
{
    s16 variable;
    u8 bankNumber;

    switch (bankIndex) {
    case 1:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) >> 4 & 0xf;
        break;
    case 2:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) & 0xf;
        break;
    case 3:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) >> 4 & 0xf;
        break;
    case 4:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0xf;
        break;
    case 5:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) >> 4 & 0xf;
        break;
    case 6:
        bankNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) & 0xf;
    }
    switch (bankNumber) {
    case 1:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        savedVars[variable] = value;
        break;
    case 2:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        savedVars[variable] = value;
        savedVarsHigh[variable] = *(s16 *)&value >> 8;
        break;
    case 3:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 256;
        savedVars[variable] = value;
        break;
    case 4:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 256;
        savedVars[variable] = value;
        savedVarsHigh[variable] = *(s16 *)&value >> 8;
        break;
    case 11:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 512;
        savedVars[variable] = value;
        break;
    case 12:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 512;
        savedVars[variable] = value;
        savedVarsHigh[variable] = *(s16 *)&value >> 8;
        break;
    case 13:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 768;
        savedVars[variable] = value;
        break;
    case 14:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 768;
        savedVars[variable] = value;
        savedVarsHigh[variable] = *(s16 *)&value >> 8;
        break;
    case 15:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 0x400;
        savedVars[variable] = value;
        break;
    case 7:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace) + 0x400;
        savedVars[variable] = value;
        savedVarsHigh[variable] = *(s16 *)&value >> 8;
        break;
    case 5:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        tempVars[variable] = value;
        break;
    case 6:
        variable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + argumentPlace);
        tempVars[variable] = value;
        tempVarsHigh[variable] = *(s16 *)&value >> 8;
    }
}

/* WHAT IT DOES: Stands in the table for every opcode number that the game does not have.
 * HOW: Does nothing and does not move the script on, so the entity stays there for good.
 * Entry: nothing.
 * Exit: 1, so that the entity's turn ends. */
/* @implements 0x00610751 ff7 UnusedOpcode */
int UnusedOpcode(void)
{
    return 1;
}

/* WHAT IT DOES: Opcode 0x5F: does nothing.
 * HOW: Moves the script on by one byte.
 * Entry: nothing.
 * Exit: 1, so that the entity's turn ends. */
/* @implements 0x0061075B ff7 NoOperationOpcode */
int NoOperationOpcode(void)
{
    scriptPlace[currentEntity]++;
    return 1;
}

/* WHAT IT DOES: Opcode 0x24: lets the entity wait a number of frames.
 * HOW: The first call stores the number, each later one takes one off, and at 1 the script goes
 *      on in the same frame. A wait of 0 still ends the turn.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00610788 ff7 WaitFramesOpcode */
int WaitFramesOpcode(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    switch (entityWait[currentEntity]) {
    case 0:
        entityWait[currentEntity] = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        entityWait[currentEntity] |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 256;
        if (entityWait[currentEntity]) {
            return 1;
            break;
        }
        scriptPlace[currentEntity] += 3;
        return 1;
        break;
    case 1:
        entityWait[currentEntity] = 0;
        scriptPlace[currentEntity] += 3;
        return 0;
        break;
    default:
        entityWait[currentEntity]--;
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0x80: puts an 8-bit value into a variable.
 * HOW: Reads the second argument and writes it to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006108E3 ff7 SetByteOpcode */
int SetByteOpcode(void)
{
    WriteFieldVariableByte(1, 2, ((int (*)(int, int))ReadFieldArgumentByte)(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x81: puts a 16-bit value into a variable.
 * HOW: Reads the second argument and writes it to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00610926 ff7 SetWordOpcode */
int SetWordOpcode(void)
{
    WriteFieldVariableWord(1, 2, ((int (*)(int, int))ReadFieldArgumentWord)(2, 3));
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x9A: puts the lower byte of a value into a variable.
 * HOW: Does the same as opcode 0x80: an 8-bit read of a 16-bit variable is its lower byte. The
 *      argument takes one byte in the script.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00610969 ff7 GetLowByteOpcode */
int GetLowByteOpcode(void)
{
    WriteFieldVariableByte(1, 2, ((int (*)(int, int))ReadFieldArgumentByte)(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x9B: puts the upper byte of a 16-bit value into a variable.
 * HOW: Reads the value and moves it down by eight bits.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006109AC ff7 GetHighByteOpcode */
int GetHighByteOpcode(void)
{
    s16 value;

    value = ReadFieldArgumentWord(2, 3);
    WriteFieldVariableByte(1, 2, value >> 8);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x9C: makes a 16-bit value out of two bytes and puts it into a variable.
 * HOW: The second argument is the lower byte, the third the upper one.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006109FD ff7 JoinBytesOpcode */
int JoinBytesOpcode(void)
{
    s16 value;

    value = ReadFieldArgumentByte(2, 4);
    value |= ReadFieldArgumentByte(4, 5) * 256;
    ((int (*)(int, int, s16))WriteFieldVariableWord)(1, 3, value);
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Opcode 0x9D: writes a byte to a variable whose place is worked out.
 * HOW: The place is the 16-bit second argument plus the byte at the start of that argument; the
 *      first bank says in which block it lies. The cases fall through, 256 for each block. The
 *      place is held inside the saved variables, or inside the 256 of the field.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00610A6E ff7 SetArrayByteOpcode */
int SetArrayByteOpcode(void)
{
    s16 place;
    u8 theBank;
    u8 value;

    theBank = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) >> 4;
    place = ReadFieldArgumentWord(2, 3) + *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    value = ReadFieldArgumentByte(4, 5);
    switch (theBank) {
    case 15:
        place += 256;
    case 13:
        place += 256;
    case 11:
        place += 256;
    case 3:
        place += 256;
    case 1:
        if (place >= 0x500) {
            place = 0x4ff;
        }
        savedVars[place] = value;
        break;
    case 5:
        if (place >= 256) {
            place = 255;
        }
        tempVars[place] = value;
    }
    scriptPlace[currentEntity] += 7;
    return 0;
}

/* WHAT IT DOES: Opcode 0x9E: reads a byte from a variable whose place is worked out.
 * HOW: The place is found as in opcode 0x9D. The value goes to the last argument. For a bank
 *      that is not 1, 3, 11, 13, 15 or 5 the value was never set.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00610BD3 ff7 GetArrayByteOpcode */
int GetArrayByteOpcode(void)
{
    s16 place;
    u8 theBank;
    u8 value;

    theBank = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) >> 4;
    place = ReadFieldArgumentWord(2, 3) + *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    switch (theBank) {
    case 15:
        place += 256;
    case 13:
        place += 256;
    case 11:
        place += 256;
    case 3:
        place += 256;
    case 1:
        if (place >= 0x500) {
            place = 0x4ff;
        }
        value = savedVars[place];
        break;
    case 5:
        if (place >= 256) {
            place = 255;
        }
        value = tempVars[place];
    }
    WriteFieldVariableByte(4, 5, value);
    scriptPlace[currentEntity] += 7;
    return 0;
}

/* WHAT IT DOES: Opcode 0x9F: looks for a byte in a row of variables.
 * HOW: The first and the last place are two 16-bit arguments with the same byte added to both;
 *      the first bank says in which block they lie. The row is searched upwards, and the first
 *      place that holds the byte is written to the last argument, or -1 when there is none.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00610D38 ff7 FindArrayByteOpcode */
int FindArrayByteOpcode(void)
{
    s16 lastPlace;
    s16 startPlace;
    s16 ownPlace;
    u8 thisBank;
    u8 value;

    thisBank = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) >> 4;
    startPlace = ReadFieldArgumentWord(2, 5) + *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    lastPlace = ReadFieldArgumentWord(3, 7) + *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    value = ReadFieldArgumentByte(4, 9);
    switch (thisBank) {
    case 15:
        startPlace += 256;
        lastPlace += 256;
    case 13:
        startPlace += 256;
        lastPlace += 256;
    case 11:
        startPlace += 256;
        lastPlace += 256;
    case 3:
        startPlace += 256;
        lastPlace += 256;
    case 1:
        if (startPlace >= 0x500) {
            startPlace = 0x4ff;
        }
        if (lastPlace >= 0x500) {
            lastPlace = 0x4ff;
        }
        for (ownPlace = startPlace; ownPlace <= lastPlace; ownPlace++) {
            if (savedVars[ownPlace] == value) {
                ((int (*)(int, int, s16))WriteFieldVariableWord)(6, 10, ownPlace);
                scriptPlace[currentEntity] += 11;
                return 0;
            }
        }
        break;
    case 5:
        if (startPlace >= 256) {
            startPlace = 255;
        }
        if (lastPlace >= 256) {
            lastPlace = 255;
        }
        for (ownPlace = startPlace; ownPlace <= lastPlace; ownPlace++) {
            if (tempVars[ownPlace] == value) {
                ((int (*)(int, int, s16))WriteFieldVariableWord)(6, 10, ownPlace);
                scriptPlace[currentEntity] += 11;
                return 0;
            }
        }
    }
    WriteFieldVariableWord(6, 10, -1);
    scriptPlace[currentEntity] += 11;
    return 0;
}

/* WHAT IT DOES: Opcode 0x82: sets one bit of a variable.
 * HOW: The second argument is the number of the bit.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00611008 ff7 SetBitOpcode */
int SetBitOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) | 1 << ReadFieldArgumentByte(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x83: clears one bit of a variable.
 * HOW: The second argument is the number of the bit.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00611072 ff7 ClearBitOpcode */
int ClearBitOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) & ~(1 << ReadFieldArgumentByte(2, 3)));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x84: turns one bit of a variable over.
 * HOW: The second argument is the number of the bit.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006110DE ff7 ToggleBitOpcode */
int ToggleBitOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) ^ 1 << ReadFieldArgumentByte(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xD0: sets the line that belongs to the entity; its scripts start when
 *      the player touches or crosses it.
 * HOW: Reads both ends as six plain 16-bit numbers and switches the line on. A field holds 32
 *      lines at most; further ones are skipped.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00611148 ff7 AddLineOpcode */
int AddLineOpcode(void)
{
    s16 coordinate;

    if (fieldLineCount >= 32) {
        scriptPlace[currentEntity] += 13;
        return 0;
    }
    entityLine[currentEntity] = fieldLineCount;
    coordinate = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    coordinate |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 256;
    fieldLines[fieldLineCount].startX = coordinate;
    coordinate = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    coordinate |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4) * 256;
    fieldLines[fieldLineCount].startY = coordinate;
    coordinate = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
    coordinate |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6) * 256;
    fieldLines[fieldLineCount].startZ = coordinate;
    coordinate = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7);
    coordinate |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 8) * 256;
    fieldLines[fieldLineCount].endX = coordinate;
    coordinate = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 9);
    coordinate |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 10) * 256;
    fieldLines[fieldLineCount].endY = coordinate;
    coordinate = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 11);
    coordinate |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 12) * 256;
    fieldLines[fieldLineCount].endZ = coordinate;
    fieldLines[fieldLineCount].active = 1;
    fieldLines[fieldLineCount].entity = currentEntity;
    fieldLineCount++;
    scriptPlace[currentEntity] += 13;
    return 0;
}

/* WHAT IT DOES: Opcode 0xD3: gives the entity's line two new ends.
 * HOW: Reads six 16-bit values, each with a bank of its own.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00611440 ff7 MoveLineOpcode */
int MoveLineOpcode(void)
{
    s16 line;

    line = entityLine[currentEntity];
    fieldLines[line].startX = ReadFieldArgumentWord(1, 4);
    fieldLines[line].startY = ReadFieldArgumentWord(2, 6);
    fieldLines[line].startZ = ReadFieldArgumentWord(3, 8);
    fieldLines[line].endX = ReadFieldArgumentWord(4, 10);
    fieldLines[line].endY = ReadFieldArgumentWord(5, 12);
    fieldLines[line].endZ = ReadFieldArgumentWord(6, 14);
    scriptPlace[currentEntity] += 16;
    return 0;
}

/* WHAT IT DOES: Opcode 0xD1: switches the entity's line on or off.
 * HOW: A line that is switched off also forgets that the player stands on it.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061151D ff7 SwitchLineOpcode */
int SwitchLineOpcode(void)
{
    fieldLines[entityLine[currentEntity]].active = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    if (!*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1)) {
        fieldLines[entityLine[currentEntity]].touching = 0;
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x2B: says whether the player slides along the entity's line.
 * HOW: Stores the argument; nonzero stops the sliding.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006115B7 ff7 SetLineSlideOpcode */
int SetLineSlideOpcode(void)
{
    fieldLines[entityLine[currentEntity]].slideOff = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x14: goes on with the next opcode when a test of two 8-bit values
 *      holds, else jumps ahead.
 * HOW: The jump is one byte, counted from its own place.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00611616 ff7 IfScriptByteOpcode */
int IfScriptByteOpcode(void)
{
    if (CompareScriptBytes()) {
        scriptPlace[currentEntity] += 6;
    } else {
        scriptPlace[currentEntity] += *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5) + 5;
    }
    return 0;
}

/* WHAT IT DOES: Opcode 0x15: goes on with the next opcode when a test of two 8-bit values
 *      holds, else jumps a long way ahead.
 * HOW: The jump is two bytes, counted from its own place.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061168F ff7 IfScriptByteLongOpcode */
int IfScriptByteLongOpcode(void)
{
    s16 jump;

    if (CompareScriptBytes()) {
        scriptPlace[currentEntity] += 7;
    } else {
        jump = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
        jump |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6) * 256;
        scriptPlace[currentEntity] += jump + 5;
    }
    return 0;
}

/* WHAT IT DOES: Compares two 8-bit values for the opcodes that jump on a test.
 * HOW: The fourth argument picks the test: equal, not equal, more, less, not less, not more,
 *      and, exclusive or, or, bit set, bit clear. An unknown test never holds.
 * Entry: none; the arguments stand at the entity's script place.
 * Exit: nonzero when the test holds. */
/* @implements 0x0061173B ff7 CompareScriptBytes */
int CompareScriptBytes(void)
{
    u8 test;
    u8 holds;

    holds = 0;
    test = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    switch (test) {
    case 0:
        holds = ReadFieldArgumentByte(1, 2) == ReadFieldArgumentByte(2, 3);
        break;
    case 1:
        holds = ReadFieldArgumentByte(1, 2) != ReadFieldArgumentByte(2, 3);
        break;
    case 2:
        holds = ReadFieldArgumentByte(1, 2) > ReadFieldArgumentByte(2, 3);
        break;
    case 3:
        holds = ReadFieldArgumentByte(1, 2) < ReadFieldArgumentByte(2, 3);
        break;
    case 4:
        holds = ReadFieldArgumentByte(1, 2) >= ReadFieldArgumentByte(2, 3);
        break;
    case 5:
        holds = ReadFieldArgumentByte(1, 2) <= ReadFieldArgumentByte(2, 3);
        break;
    case 6:
        holds = ReadFieldArgumentByte(1, 2) & ReadFieldArgumentByte(2, 3);
        break;
    case 7:
        holds = ReadFieldArgumentByte(1, 2) ^ ReadFieldArgumentByte(2, 3);
        break;
    case 8:
        holds = ReadFieldArgumentByte(1, 2) | ReadFieldArgumentByte(2, 3);
        break;
    case 9:
        holds = ReadFieldArgumentByte(1, 2) & 1 << ReadFieldArgumentByte(2, 3);
        break;
    case 10:
        holds = ReadFieldArgumentByte(1, 2) & 1 << ReadFieldArgumentByte(2, 3);
        holds = !holds;
    }
    return holds;
}

/* WHAT IT DOES: Opcode 0x16: goes on with the next opcode when a test of two 16-bit values with
 *      a sign holds, else jumps ahead.
 * HOW: The jump is one byte, counted from its own place.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006119F9 ff7 IfScriptWordOpcode */
int IfScriptWordOpcode(void)
{
    if (CompareScriptWords()) {
        scriptPlace[currentEntity] += 8;
    } else {
        scriptPlace[currentEntity] += *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7) + 7;
    }
    return 0;
}

/* WHAT IT DOES: Opcode 0x17: goes on with the next opcode when a test of two 16-bit values with
 *      a sign holds, else jumps a long way ahead.
 * HOW: The jump is two bytes, counted from its own place.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00611A72 ff7 IfScriptWordLongOpcode */
int IfScriptWordLongOpcode(void)
{
    s16 jump;

    if (CompareScriptWords()) {
        scriptPlace[currentEntity] += 9;
    } else {
        jump = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7);
        jump |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 8) * 256;
        scriptPlace[currentEntity] += jump + 7;
    }
    return 0;
}

/* WHAT IT DOES: Compares two 16-bit values with a sign for the opcodes that jump on a test.
 * HOW: The fourth argument picks the test: equal, not equal, more, less, not less, not more,
 *      and, exclusive or, or, bit set, bit clear. The answer is kept in one byte, so for the
 *      bit tests only the lower eight bits count. An unknown test never holds.
 * Entry: none; the arguments stand at the entity's script place.
 * Exit: nonzero when the test holds. */
/* @implements 0x00611B1E ff7 CompareScriptWords */
int CompareScriptWords(void)
{
    u8 test;
    u8 holds;

    holds = 0;
    test = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6);
    switch (test) {
    case 0:
        holds = ReadFieldArgumentWord(1, 2) == ReadFieldArgumentWord(2, 4);
        break;
    case 1:
        holds = ReadFieldArgumentWord(1, 2) != ReadFieldArgumentWord(2, 4);
        break;
    case 2:
        holds = ReadFieldArgumentWord(1, 2) > ReadFieldArgumentWord(2, 4);
        break;
    case 3:
        holds = ReadFieldArgumentWord(1, 2) < ReadFieldArgumentWord(2, 4);
        break;
    case 4:
        holds = ReadFieldArgumentWord(1, 2) >= ReadFieldArgumentWord(2, 4);
        break;
    case 5:
        holds = ReadFieldArgumentWord(1, 2) <= ReadFieldArgumentWord(2, 4);
        break;
    case 6:
        holds = ReadFieldArgumentWord(1, 2) & ReadFieldArgumentWord(2, 4);
        break;
    case 7:
        holds = ReadFieldArgumentWord(1, 2) ^ ReadFieldArgumentWord(2, 4);
        break;
    case 8:
        holds = ReadFieldArgumentWord(1, 2) | ReadFieldArgumentWord(2, 4);
        break;
    case 9:
        holds = ReadFieldArgumentWord(1, 2) & 1 << ReadFieldArgumentWord(2, 4);
        break;
    case 10:
        holds = ReadFieldArgumentWord(1, 2) & 1 << ReadFieldArgumentWord(2, 4);
        holds = !holds;
    }
    return holds;
}

/* WHAT IT DOES: Opcode 0x18: goes on with the next opcode when a test of two 16-bit values
 *      without a sign holds, else jumps ahead.
 * HOW: The jump is one byte, counted from its own place.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00611D8B ff7 IfUnsignedScriptWordOpcode */
int IfUnsignedScriptWordOpcode(void)
{
    if (CompareUnsignedScriptWords()) {
        scriptPlace[currentEntity] += 8;
    } else {
        scriptPlace[currentEntity] += *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7) + 7;
    }
    return 0;
}

/* WHAT IT DOES: Opcode 0x19: goes on with the next opcode when a test of two 16-bit values
 *      without a sign holds, else jumps a long way ahead.
 * HOW: The jump is two bytes, counted from its own place.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00611E04 ff7 IfUnsignedScriptWordLongOpcode */
int IfUnsignedScriptWordLongOpcode(void)
{
    s16 jump;

    if (CompareUnsignedScriptWords()) {
        scriptPlace[currentEntity] += 9;
    } else {
        jump = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7);
        jump |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 8) * 256;
        scriptPlace[currentEntity] += jump + 7;
    }
    return 0;
}

/* WHAT IT DOES: Compares two 16-bit values without a sign for the opcodes that jump on a test.
 * HOW: The fourth argument picks the test: equal, not equal, more, less, not less, not more,
 *      and, exclusive or, or, bit set, bit clear. The answer is kept in one byte, so for the
 *      bit tests only the lower eight bits count. An unknown test never holds.
 * Entry: none; the arguments stand at the entity's script place.
 * Exit: nonzero when the test holds. */
/* @implements 0x00611EB0 ff7 CompareUnsignedScriptWords */
int CompareUnsignedScriptWords(void)
{
    u8 test;
    u8 holds;

    holds = 0;
    test = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6);
    switch (test) {
    case 0:
        holds = (u16)ReadFieldArgumentWord(1, 2) == (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 1:
        holds = (u16)ReadFieldArgumentWord(1, 2) != (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 2:
        holds = (u16)ReadFieldArgumentWord(1, 2) > (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 3:
        holds = (u16)ReadFieldArgumentWord(1, 2) < (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 4:
        holds = (u16)ReadFieldArgumentWord(1, 2) >= (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 5:
        holds = (u16)ReadFieldArgumentWord(1, 2) <= (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 6:
        holds = (u16)ReadFieldArgumentWord(1, 2) & (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 7:
        holds = (u16)ReadFieldArgumentWord(1, 2) ^ (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 8:
        holds = (u16)ReadFieldArgumentWord(1, 2) | (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 9:
        holds = (u16)ReadFieldArgumentWord(1, 2) & 1 << (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 10:
        holds = (u16)ReadFieldArgumentWord(1, 2) & 1 << (u16)ReadFieldArgumentWord(2, 4);
        holds = !holds;
    }
    return holds;
}

/* WHAT IT DOES: Opcode 0x30: goes on with the next opcode when one of the wanted buttons is
 *      held, else jumps ahead.
 * HOW: When the mask holds the bit 0x200, the buttons after the player's own settings are used,
 *      else the buttons as they are read.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x0061217D ff7 IfKeyHeldOpcode */
void IfKeyHeldOpcode(void)
{
    if (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 2) {
        JumpOnKeys(fieldState->mappedKeysHeld);
    } else {
        JumpOnKeys(fieldState->keysHeld);
    }
}

/* WHAT IT DOES: Opcode 0x31: goes on with the next opcode when one of the wanted buttons was
 *      just pressed, else jumps ahead.
 * HOW: When the mask holds the bit 0x200, the buttons after the player's own settings are used,
 *      else the buttons as they are read.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x006121CD ff7 IfKeyPressedOpcode */
void IfKeyPressedOpcode(void)
{
    if (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 2) {
        JumpOnKeys(fieldState->mappedKeysPressed);
    } else {
        JumpOnKeys(fieldState->keysPressed);
    }
}

/* WHAT IT DOES: Opcode 0x32: goes on with the next opcode when one of the wanted buttons was
 *      just let go, else jumps ahead.
 * HOW: When the mask holds the bit 0x200, the buttons after the player's own settings are used,
 *      else the buttons as they are read.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x00612220 ff7 IfKeyReleasedOpcode */
void IfKeyReleasedOpcode(void)
{
    if (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 2) {
        JumpOnKeys(fieldState->mappedKeysReleased);
    } else {
        JumpOnKeys(fieldState->keysReleased);
    }
}

/* WHAT IT DOES: Tests buttons for the opcodes 0x30 to 0x32 and jumps when none of the wanted
 *      ones is among them.
 * HOW: The mask is two bytes behind the opcode. The jump is one byte, counted from its own
 *      place.
 * Entry: the buttons to test.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00612273 ff7 JumpOnKeys */
int JumpOnKeys(u16 keys)
{
    int unused;
    u16 wantedKeys;

    wantedKeys = 0;
    wantedKeys = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    wantedKeys |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 256;
    if (keys & wantedKeys) {
        scriptPlace[currentEntity] += 4;
    } else {
        scriptPlace[currentEntity] += *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) + 3;
    }
    return 0;
}

/* WHAT IT DOES: Opcode 0x01: asks another entity to run one of its scripts; asks and goes on at
 *      once, whether the script was taken or not.
 * HOW: The second byte holds the priority in its upper three bits and the script in its lower
 *      five.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x00612352 ff7 RequestScriptOpcode */
void RequestScriptOpcode(void)
{
    u8 priority;
    u8 script;
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    priority = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) >> 5 & 7;
    script = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0x1f;
    HandleScriptRequest(1, entity, priority, script);
}

/* WHAT IT DOES: Opcode 0x02: asks another entity to run one of its scripts; goes on as soon as
 *      the script is taken.
 * HOW: The second byte holds the priority in its upper three bits and the script in its lower
 *      five.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x006123DA ff7 RequestScriptWaitStartOpcode */
void RequestScriptWaitStartOpcode(void)
{
    u8 priority;
    u8 script;
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    priority = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) >> 5 & 7;
    script = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0x1f;
    HandleScriptRequest(2, entity, priority, script);
}

/* WHAT IT DOES: Opcode 0x03: asks another entity to run one of its scripts; goes on when the
 *      script is done.
 * HOW: The second byte holds the priority in its upper three bits and the script in its lower
 *      five.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x00612462 ff7 RequestScriptWaitEndOpcode */
void RequestScriptWaitEndOpcode(void)
{
    u8 priority;
    u8 script;
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    priority = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) >> 5 & 7;
    script = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0x1f;
    HandleScriptRequest(3, entity, priority, script);
}

/* WHAT IT DOES: Opcode 0x04: asks the entity of a party member to run one of its scripts; asks
 *      and goes on at once, whether the script was taken or not.
 * HOW: Finds the character in the wanted place of the party and the entity that stands for him;
 *      an empty place is skipped. The second byte holds the priority in its upper three bits
 *      and the script in its lower five.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x006124EA ff7 RequestPartyScriptOpcode */
void RequestPartyScriptOpcode(void)
{
    u8 priority;
    u8 script;
    u8 character;
    u8 ownEntity;

    character = fieldParty[*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1)];
    if (character == 255) {
        ownEntity = 255;
    } else {
        ownEntity = characterEntity[character];
    }
    priority = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) >> 5 & 7;
    script = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0x1f;
    HandleScriptRequest(1, ownEntity, priority, script);
}

/* WHAT IT DOES: Opcode 0x05: asks the entity of a party member to run one of its scripts; goes
 *      on as soon as the script is taken.
 * HOW: Finds the character in the wanted place of the party and the entity that stands for him;
 *      an empty place is skipped. The second byte holds the priority in its upper three bits
 *      and the script in its lower five.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x006125A2 ff7 RequestPartyScriptWaitStartOpcode */
void RequestPartyScriptWaitStartOpcode(void)
{
    u8 priority;
    u8 script;
    u8 character;
    u8 ownEntity;

    character = fieldParty[*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1)];
    if (character == 255) {
        ownEntity = 255;
    } else {
        ownEntity = characterEntity[character];
    }
    priority = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) >> 5 & 7;
    script = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0x1f;
    HandleScriptRequest(2, ownEntity, priority, script);
}

/* WHAT IT DOES: Opcode 0x06: asks the entity of a party member to run one of its scripts; goes
 *      on when the script is done.
 * HOW: Finds the character in the wanted place of the party and the entity that stands for him;
 *      an empty place is skipped. The second byte holds the priority in its upper three bits
 *      and the script in its lower five.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x0061265A ff7 RequestPartyScriptWaitEndOpcode */
void RequestPartyScriptWaitEndOpcode(void)
{
    u8 priority;
    u8 script;
    u8 character;
    u8 ownEntity;

    character = fieldParty[*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1)];
    if (character == 255) {
        ownEntity = 255;
    } else {
        ownEntity = characterEntity[character];
    }
    priority = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) >> 5 & 7;
    script = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0x1f;
    HandleScriptRequest(3, ownEntity, priority, script);
}

/* WHAT IT DOES: Asks another entity to run a script, in one of the three ways the script
 *      language has.
 * HOW: Way 1 asks and goes on whatever happens, way 2 waits until the request is taken, way 3
 *      waits until the script is done. A request of the priority the entity has now is refused,
 *      a less urgent one is stored as a script waiting at its priority, and a more urgent one
 *      starts at once and puts the present place aside. The entity's walk and wait are broken
 *      off then. A lower number is more urgent.
 * Entry: the way, the entity (255 for none), the priority, the script.
 * Exit: 0 when the asking script goes on, 1 when it has to come back to this opcode. */
/* @implements 0x00612712 ff7 HandleScriptRequest */
int HandleScriptRequest(s16 way, u8 entity, u8 priority, u8 script)
{
    s16 blockListSize;

    if (entity == 255) {
        scriptPlace[currentEntity] += 3;
        return 0;
    }
    switch (way) {
    case 1:
        break;
    case 3:
        if (*(u8 *)((char *)requestAsker + entity * 8 + priority) == currentEntity) {
            switch (*(u8 *)((char *)requestState + entity * 8 + priority)) {
            case 1:
                return 1;
            case 2:
                *(u8 *)((char *)requestState + entity * 8 + priority) = 0;
                *(u8 *)((char *)requestAsker + entity * 8 + priority) = 255;
                scriptPlace[currentEntity] += 3;
                return 0;
            }
        }
    }
    if (entityPriority[entity] == priority) {
        switch (way) {
        case 1:
            scriptPlace[currentEntity] += 3;
            return 0;
        case 2:
        case 3:
            return 1;
        }
    } else if (entityPriority[entity] < priority) {
        if (*(u16 *)((char *)waitingScriptPlace + entity * 16 + priority * 2)) {
            switch (way) {
            case 1:
                scriptPlace[currentEntity] += 3;
                return 0;
            case 2:
            case 3:
                return 1;
            }
        } else {
            blockListSize = *(u16 *)((char *)fieldScript + 6) * 4;
            *(s16 *)((char *)waitingScriptPlace + entity * 16 + priority * 2) = ((u8 *)fieldScript)[fieldScript->scriptEntityCount * 8 + entity * 64 + script * 2 + blockListSize + 32];
            *(s16 *)((char *)waitingScriptPlace + entity * 16 + priority * 2) |= ((u8 *)fieldScript + (fieldScript->scriptEntityCount * 8 + entity * 64 + 32) + script * 2)[blockListSize + 1] * 256;
            switch (way) {
            case 1:
            case 2:
                scriptPlace[currentEntity] += 3;
                return 0;
            case 3:
                *(u8 *)((char *)requestAsker + entity * 8 + priority) = currentEntity;
                *(u8 *)((char *)requestState + entity * 8 + priority) = 1;
                return 1;
            }
        }
    } else if (!*(u8 *)((char *)requestState + entity * 8 + priority)) {
        *(u8 *)((char *)entityScriptNumber + entity * 8 + priority) = script;
        *(s16 *)((char *)waitingScriptPlace + entity * 16 + entityPriority[entity] * 2) = scriptPlace[entity];
        blockListSize = *(u16 *)((char *)fieldScript + 6) * 4;
        scriptPlace[entity] = ((u8 *)fieldScript)[fieldScript->scriptEntityCount * 8 + entity * 64 + script * 2 + blockListSize + 32];
        scriptPlace[entity] |= ((u8 *)fieldScript + (fieldScript->scriptEntityCount * 8 + entity * 64 + 32) + script * 2)[blockListSize + 1] * 256;
        entityPriority[entity] = priority;
        if (entityModel[entity] != 255) {
            scriptModels[entityModel[entity]].moveMode = 0;
        }
        entityWait[entity] = 0;
        switch (way) {
        case 1:
        case 2:
            scriptPlace[currentEntity] += 3;
            return 0;
        case 3:
            *(u8 *)((char *)requestAsker + entity * 8 + priority) = currentEntity;
            *(u8 *)((char *)requestState + entity * 8 + priority) = 1;
            return 1;
        }
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0x00: ends the present script and goes back to the one that waits.
 * HOW: The request is marked as done for the entity that asked. Then the next priority with a
 *      script waiting is looked for; 7 is the entity's main script. At priority 7 the script
 *      stays where it is.
 * Entry: nothing.
 * Exit: 0 when another script goes on, 1 when only the main script is left. */
/* @implements 0x00612CAC ff7 EndScriptOpcode */
int EndScriptOpcode(void)
{
    if (entityPriority[currentEntity] >= 7) {
        return 1;
    }
    if (*(u8 *)((char *)requestState + currentEntity * 8 + entityPriority[currentEntity]) == 1) {
        *(u8 *)((char *)requestState + currentEntity * 8 + entityPriority[currentEntity]) = 2;
    }
    do {
        entityPriority[currentEntity]++;
        scriptPlace[currentEntity] = *(s16 *)((char *)waitingScriptPlace + currentEntity * 16 + entityPriority[currentEntity] * 2);
        if (scriptPlace[currentEntity]) {
            break;
        }
    } while (entityPriority[currentEntity] < 7);
    *(s16 *)((char *)waitingScriptPlace + currentEntity * 16 + entityPriority[currentEntity] * 2) = 0;
    return 0;
}

/* WHAT IT DOES: Opcode 0x07: ends the present script and goes on with another one at a given
 *      priority.
 * HOW: The argument holds the priority in its upper three bits and the script in its lower
 *      five. Every priority that is passed on the way is marked as done and its waiting place
 *      is cleared.
 * Entry: nothing; the argument stands at the entity's script place.
 * Exit: 0. */
/* @implements 0x00612DB7 ff7 ReturnToScriptOpcode */
int ReturnToScriptOpcode(void)
{
    s16 priority;
    s16 script;
    s16 blockListSize;

    priority = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) >> 5 & 7;
    script = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) & 0x1f;
    while (entityPriority[currentEntity] < priority - 1 && entityPriority[currentEntity] < 7) {
        if (*(u8 *)((char *)requestState + currentEntity * 8 + entityPriority[currentEntity]) == 1) {
            *(u8 *)((char *)requestState + currentEntity * 8 + entityPriority[currentEntity]) = 2;
        }
        entityPriority[currentEntity]++;
        *(s16 *)((char *)waitingScriptPlace + currentEntity * 16 + entityPriority[currentEntity] * 2) = 0;
    }
    *(u8 *)((char *)entityScriptNumber + currentEntity * 8 + priority) = script;
    blockListSize = *(u16 *)((char *)fieldScript + 6) * 4;
    scriptPlace[currentEntity] = ((u8 *)fieldScript)[fieldScript->scriptEntityCount * 8 + currentEntity * 64 + script * 2 + blockListSize + 32];
    scriptPlace[currentEntity] |= ((u8 *)fieldScript + (fieldScript->scriptEntityCount * 8 + currentEntity * 64 + 32) + script * 2)[blockListSize + 1] * 256;
    entityPriority[currentEntity] = priority;
    return 0;
}

/* WHAT IT DOES: Opcode 0x12: jumps back in the script.
 * HOW: The distance is one byte, counted from the opcode. The turn ends, so that a loop cannot
 *      hold up the frame.
 * Entry: nothing.
 * Exit: 1, so that the entity's turn ends. */
/* @implements 0x00612FA0 ff7 JumpBackOpcode */
int JumpBackOpcode(void)
{
    scriptPlace[currentEntity] -= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    return 1;
}

/* WHAT IT DOES: Opcode 0x13: jumps back a long way in the script.
 * HOW: The distance is two bytes, counted from the opcode. The turn ends, so that a loop cannot
 *      hold up the frame.
 * Entry: nothing.
 * Exit: 1, so that the entity's turn ends. */
/* @implements 0x00612FEA ff7 JumpBackLongOpcode */
int JumpBackLongOpcode(void)
{
    s16 distance;

    distance = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    distance |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 256;
    scriptPlace[currentEntity] -= distance;
    return 1;
}

/* WHAT IT DOES: Opcode 0x10: jumps ahead in the script.
 * HOW: The distance is one byte, counted from its own place.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00613066 ff7 JumpAheadOpcode */
int JumpAheadOpcode(void)
{
    scriptPlace[currentEntity] += *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) + 1;
    return 0;
}

/* WHAT IT DOES: Opcode 0x11: jumps ahead a long way in the script.
 * HOW: The distance is two bytes, counted from its own place.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006130B1 ff7 JumpAheadLongOpcode */
int JumpAheadLongOpcode(void)
{
    u16 distance;

    distance = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    distance |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 256;
    scriptPlace[currentEntity] += distance + 1;
    return 0;
}

/* WHAT IT DOES: Opcode 0x60: takes the player to another field.
 * HOW: Stores the field, the place, the triangle and the direction there and makes request 1.
 *      Field 787 is replaced by 345. The script goes on only when the request comes back as
 *      done.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00613134 ff7 ChangeFieldOpcode */
int ChangeFieldOpcode(void)
{
    switch (fieldState->request) {
    case 0:
        fieldState->request = 1;
        fieldState->requestState = 0;
        fieldState->requestValue = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        fieldState->requestValue |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 256;
        fieldState->entryX = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
        fieldState->entryX |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4) * 256;
        fieldState->entryY = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
        fieldState->entryY |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6) * 256;
        fieldState->entryTriangle = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7);
        fieldState->entryTriangle |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 8) * 256;
        fieldState->entryDirection = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 9);
        if (fieldState->requestValue == 787) {
            fieldState->requestValue = 345;
        }
        return 1;
        break;
    case 1:
        if (fieldState->requestState == 2) {
            scriptPlace[currentEntity] += 10;
            fieldState->request = 0;
            return 0;
            break;
        }
    default:
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0xD8: names the field that is read ahead.
 * HOW: Stores its number; the reading itself is done elsewhere.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00613375 ff7 PreloadFieldOpcode */
int PreloadFieldOpcode(void)
{
    preloadField = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    preloadField |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 256;
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0xD9: waits until the field has been read ahead.
 * HOW: Looks for state 2 of the reading.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x006133F3 ff7 WaitForPreloadOpcode */
int WaitForPreloadOpcode(void)
{
    if (preloadState == 2) {
        scriptPlace[currentEntity]++;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0x20: starts a mini-game.
 * HOW: Stores the field, the place, the triangle and the direction for the way back and makes
 *      request 12. The number of the mini-game goes into the first byte of the states of the
 *      tile groups.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00613430 ff7 StartMinigameOpcode */
int StartMinigameOpcode(void)
{
    switch (fieldState->request) {
    case 0:
        fieldState->request = 12;
        fieldState->requestState = 0;
        fieldState->requestValue = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        fieldState->requestValue |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 256;
        fieldState->entryX = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
        fieldState->entryX |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4) * 256;
        fieldState->entryY = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
        fieldState->entryY |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6) * 256;
        fieldState->entryTriangle = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7);
        fieldState->entryTriangle |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 8) * 256;
        fieldState->entryDirection = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 9);
        fieldState->firstTileStates = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 10);
        return 1;
        break;
    case 12:
        if (fieldState->requestState == 2) {
            scriptPlace[currentEntity] += 11;
            fieldState->request = 0;
            return 0;
            break;
        }
    default:
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0x70: starts a battle.
 * HOW: Closes all windows and makes request 2 with the number of the battle.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061367A ff7 StartBattleOpcode */
int StartBattleOpcode(void)
{
    switch (fieldState->request) {
    case 0:
        CloseAllFieldWindows();
        fieldState->request = 2;
        fieldState->requestValue = ReadFieldArgumentWord(2, 2);
        fieldState->requestState = 0;
        closeWindowsPending = 1;
        return 1;
        break;
    case 2:
        if (fieldState->requestState == 2) {
            scriptPlace[currentEntity] += 4;
            fieldState->request = 0;
            fieldState->requestState = 0;
            return 0;
            break;
        }
    default:
        return 1;
    }
}

/* WHAT IT DOES: Clears the record of the sound command.
 * HOW: Sets the number of the command and the six values behind it to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0061372D ff7 ClearSoundCommand */
void ClearSoundCommand(void)
{
    int i;

    soundCommand->command = 0;
    for (i = 0; i < 6; i++) {
        *(int *)((char *)soundCommand + i * 4 + 4) = 0;
    }
}

/* WHAT IT DOES: Opcode 0xF2: carries out a sound command with five values.
 * HOW: The first value is 8-bit, the others 16-bit. The number of the command is a plain byte.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00613769 ff7 SoundCommandOpcode */
int SoundCommandOpcode(void)
{
    s16 commandNumber;

    ClearSoundCommand();
    commandNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    soundCommand->command = commandNumber;
    soundCommand->firstParam = ReadFieldArgumentByte(1, 5);
    soundCommand->secondParam = ReadFieldArgumentWord(2, 6);
    soundCommand->thirdParam = ReadFieldArgumentWord(3, 8);
    soundCommand->fourthParam = ReadFieldArgumentWord(4, 10);
    soundCommand->fifthParam = ReadFieldArgumentWord(6, 12);
    RunSoundCommand(commandNumber, soundCommand->firstParam, soundCommand->secondParam, soundCommand->thirdParam, soundCommand->fourthParam, soundCommand->fifthParam, 0, 0, 0);
    scriptPlace[currentEntity] += 14;
    return 0;
}

/* WHAT IT DOES: Opcode 0xDA: carries out a sound command with five 16-bit values.
 * HOW: The same as opcode 0xF2, but for the size of the first value.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00613884 ff7 SoundCommandWideOpcode */
int SoundCommandWideOpcode(void)
{
    s16 commandNumber;

    ClearSoundCommand();
    commandNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    soundCommand->command = commandNumber;
    soundCommand->firstParam = ReadFieldArgumentWord(1, 5);
    soundCommand->secondParam = ReadFieldArgumentWord(2, 7);
    soundCommand->thirdParam = ReadFieldArgumentWord(3, 9);
    soundCommand->fourthParam = ReadFieldArgumentWord(4, 11);
    soundCommand->fifthParam = ReadFieldArgumentWord(6, 13);
    RunSoundCommand(commandNumber, soundCommand->firstParam, soundCommand->secondParam, soundCommand->thirdParam, soundCommand->fourthParam, soundCommand->fifthParam, 0, 0, 0);
    scriptPlace[currentEntity] += 15;
    return 0;
}

/* WHAT IT DOES: Opcode 0xF1: plays a sound effect.
 * HOW: Sound command 32 with the 8-bit last argument as its first value and the 16-bit number
 *      of the sound as its second.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061399D ff7 PlaySoundOpcode */
int PlaySoundOpcode(void)
{
    ClearSoundCommand();
    soundCommand->command = 32;
    soundCommand->firstParam = ReadFieldArgumentByte(2, 4);
    soundCommand->secondParam = ReadFieldArgumentWord(1, 2);
    RunSoundCommand(soundCommand->command, soundCommand->firstParam, soundCommand->secondParam, 0, 0, 0, 0, 0, 0);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0xF0: plays a piece of music of the field.
 * HOW: Sound command 16.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x00613A38 ff7 PlayMusicOpcode */
void PlayMusicOpcode(void)
{
    ClearSoundCommand();
    soundCommand->command = 16;
    RunFieldMusicCommand();
}

/* WHAT IT DOES: Opcode 0xF3: plays a piece of music of the field with sound command 20.
 * HOW: How it sounds different from opcode 0xF0 is decided by the sound command.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x00613A51 ff7 PlayMusicSecondOpcode */
void PlayMusicSecondOpcode(void)
{
    ClearSoundCommand();
    soundCommand->command = 20;
    RunFieldMusicCommand();
}

/* WHAT IT DOES: Opcode 0xF4: plays a piece of music of the field with sound command 21.
 * HOW: How it sounds different from opcode 0xF0 is decided by the sound command.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x00613A6A ff7 PlayMusicThirdOpcode */
void PlayMusicThirdOpcode(void)
{
    ClearSoundCommand();
    soundCommand->command = 21;
    RunFieldMusicCommand();
}

/* WHAT IT DOES: Opcode 0xFD: carries out a music command with two values for a piece of music
 *      of the field.
 * HOW: The number of the command is a plain byte. The piece is picked by the shared routine,
 *      which moves the script on by two bytes; the other six are added here.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00613A83 ff7 MusicCommandOpcode */
int MusicCommandOpcode(void)
{
    int answer;

    ClearSoundCommand();
    soundCommand->command = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    soundCommand->secondParam = ReadFieldArgumentWord(3, 4);
    soundCommand->thirdParam = ReadFieldArgumentWord(4, 6);
    answer = RunFieldMusicCommand();
    scriptPlace[currentEntity] += 6;
    return answer;
}

/* WHAT IT DOES: Runs a music command on one of the pieces of music of the field.
 * HOW: Does nothing while the music is locked. The argument is the number of a block in the
 *      script file; the song number stands in the block, counted from 1. The song is remembered
 *      as the music of the field. Song 10 is not started in field 778, and field 116 starts no
 *      music here.
 * Entry: none; the sound command holds the number of the command.
 * Exit: 0; the script moves on by two bytes. */
/* @implements 0x00613B13 ff7 RunFieldMusicCommand */
int RunFieldMusicCommand(void)
{
    FieldMusicBlock *musicBlock;
    s16 song;
    int offset;

    if (!musicLocked) {
        song = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        offset = GetScriptBlockOffset(song);
        musicBlock = (FieldMusicBlock *)((int)fieldScript + offset);
        song = musicBlock->songNumber - 1;
        soundCommand->firstParam = song;
        fieldState->fieldMusic = song;
        currentFieldMusic = fieldState->fieldMusic;
        if (fieldNumber == 778 && song == 10) {
            scriptPlace[currentEntity] += 2;
            return 0;
        }
        if (fieldNumber != 116) {
            RunSoundCommand(soundCommand->command, soundCommand->firstParam, soundCommand->secondParam, soundCommand->thirdParam, 0, 0, 0, 0, 0);
        }
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Returns the offset of one of the extra blocks of the field's script file.
 * HOW: The table of offsets stands behind the entities' names, four bytes each, lowest byte
 *      first.
 * Entry: the block's number.
 * Exit: its offset. */
/* @implements 0x00613C4B ff7 GetScriptBlockOffset */
int GetScriptBlockOffset(s16 block)
{
    int offset;

    offset = ((ScriptFile *)fieldScript)->names[fieldScript->scriptEntityCount * 8 + block * 4];
    offset |= ((ScriptFile *)fieldScript)->names[fieldScript->scriptEntityCount * 8 + block * 4 + 1] * 256;
    offset |= ((ScriptFile *)fieldScript)->names[fieldScript->scriptEntityCount * 8 + block * 4 + 2] << 16;
    offset |= ((ScriptFile *)fieldScript)->names[fieldScript->scriptEntityCount * 8 + block * 4 + 3] << 24;
    return offset;
}

/* WHAT IT DOES: Opcode 0xF6: picks the music of the next battle.
 * HOW: Finds the song number in the music block, as for the field's music, and stores it. While
 *      the music is locked it stores 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00613CEE ff7 SetBattleMusicOpcode */
int SetBattleMusicOpcode(void)
{
    BattleMusicBlock *musicBlock;
    s16 song;
    int offset;

    if (!musicLocked) {
        song = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        offset = GetScriptBlockOffset(song);
        musicBlock = (BattleMusicBlock *)((int)fieldScript + offset);
        song = musicBlock->songNumber - 1;
        fieldState->battleMusic = song;
    } else {
        fieldState->battleMusic = 0;
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xFC: picks the music of the field without starting it.
 * HOW: Finds the song number in the music block and stores it. While the music is locked it
 *      stores 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00613D8F ff7 SetFieldMusicOpcode */
int SetFieldMusicOpcode(void)
{
    ChosenMusicBlock *musicBlock;
    s16 song;
    int offset;

    if (!musicLocked) {
        song = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        offset = GetScriptBlockOffset(song);
        musicBlock = (ChosenMusicBlock *)((int)fieldScript + offset);
        song = musicBlock->songNumber - 1;
        fieldState->fieldMusic = song;
        currentFieldMusic = fieldState->fieldMusic;
    } else {
        fieldState->fieldMusic = 0;
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x21: runs one of the tutorials in the menu.
 * HOW: Makes request 9 with the value 1 and finds the tutorial script in the loaded file,
 *      counted from 1. In field 154 it is always the first.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00613E3F ff7 RunTutorialOpcode */
int RunTutorialOpcode(void)
{
    s16 script;
    int unused;

    switch (fieldState->request) {
    case 0:
        fieldState->request = 9;
        fieldState->requestValue = 1;
        fieldState->requestState = 0;
        closeWindowsPending = 1;
        script = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        if (fieldTutorialFile) {
            if (fieldNumber == 154) {
                script = 1;
            }
            fieldTutorialScript = GetTutorialText((s16 *)fieldTutorialFile, script - 1);
        }
        return 1;
        break;
    default:
        if (fieldState->request == 9 && fieldState->requestState == 2) {
            fieldState->request = 0;
            fieldState->requestState = 0;
            scriptPlace[currentEntity] += 2;
            return 0;
            break;
        }
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0xF5: locks the music, so that later opcodes do not change it, or frees
 *      it again.
 * HOW: Stores the argument.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00613F49 ff7 LockMusicOpcode */
int LockMusicOpcode(void)
{
    musicLocked = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x27: says whether a movie plays as the background of the field.
 * HOW: Stores the argument.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00613F93 ff7 SetBackgroundMovieOpcode */
int SetBackgroundMovieOpcode(void)
{
    fieldState->backgroundMovie = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x61: stores one byte in the state of the field.
 * HOW: What the byte is for is not known.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00613FE1 ff7 SetScriptFlagOpcode */
int SetScriptFlagOpcode(void)
{
    fieldState->scriptFlag = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x0E: asks for one of the game's discs.
 * HOW: Stores the number of the disc and makes request 13.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061402F ff7 AskForDiscOpcode */
int AskForDiscOpcode(void)
{
    switch (fieldState->request) {
    case 0:
        fieldState->request = 13;
        requiredDisc = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        return 1;
        break;
    case 13:
        if (fieldState->requestState == 2) {
            fieldState->request = 0;
            scriptPlace[currentEntity] += 2;
            return 0;
            break;
        }
    default:
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0x33: says whether the player may move.
 * HOW: Stores the argument twice, the second time as the lock that is put back after a
 *      question. When the player is set free his animation goes back to standing.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006140C5 ff7 LockPlayerOpcode */
int LockPlayerOpcode(void)
{
    fieldState->playerLocked = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptLocksPlayer = fieldState->playerLocked;
    if (!scriptLocksPlayer) {
        modelAnimState[fieldState->playerSlot] = 0;
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x71: switches the battles that come by chance off or on.
 * HOW: Stores the argument; nonzero is off.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061413C ff7 SwitchEncountersOpcode */
int SwitchEncountersOpcode(void)
{
    fieldState->encountersOff = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x69: hides or shows the background of the field.
 * HOW: Stores the argument; nonzero hides it.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061418A ff7 HideMapOpcode */
int HideMapOpcode(void)
{
    fieldState->mapHidden = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xFB: says whether the camera of a movie is used.
 * HOW: Stores the argument; nonzero is off.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006141D8 ff7 SwitchMovieCameraOpcode */
int SwitchMovieCameraOpcode(void)
{
    fieldState->movieCameraOff = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xFF: ends the game with the game over screen.
 * HOW: Makes request 26 and never moves on.
 * Entry: nothing.
 * Exit: 1, so that the entity's turn ends. */
/* @implements 0x00614226 ff7 GameOverOpcode */
int GameOverOpcode(void)
{
    fieldState->request = 26;
    fieldState->requestState = 0;
    return 1;
}

/* WHAT IT DOES: Opcode 0xBF: gives the player the control of an entity's model.
 * HOW: An entity without a model is ignored.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00614245 ff7 SetPlayerEntityOpcode */
int SetPlayerEntityOpcode(void)
{
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    if (entityModel[entity] != 255) {
        fieldState->playerSlot = entityModel[entity];
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xA1: gives the entity the next model of the field.
 * HOW: Models are handed out in the order in which the entities ask. The argument is stored as
 *      the number of the model, and the model is shown.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006142C3 ff7 TakeModelOpcode */
int TakeModelOpcode(void)
{
    entityModel[currentEntity] = scriptModelCount;
    scriptModelCount++;
    scriptModels[entityModel[currentEntity]].modelNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptModels[entityModel[currentEntity]].visible = 1;
    scriptModels[entityModel[currentEntity]].entity = currentEntity;
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xA2: picks the animation the model plays while it stands.
 * HOW: The second argument divides the speed. An animation that is held on its last frame is
 *      let go.
 * Entry: nothing.
 * Exit: 1, so that the entity's turn ends. */
/* @implements 0x00614394 ff7 SetIdleAnimationOpcode */
int SetIdleAnimationOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        modelIdleAnim[entityModel[currentEntity]] = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        idleAnimSpeed[entityModel[currentEntity]] = modelAnimSpeed[entityModel[currentEntity]] / *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
        if (modelAnimState[entityModel[currentEntity]] == 3) {
            modelAnimState[entityModel[currentEntity]] = 0;
        }
    }
    scriptPlace[currentEntity] += 3;
    return 1;
}

/* WHAT IT DOES: Opcode 0xDC: picks the animation of the player for standing, walking or
 *      running.
 * HOW: The third byte says which of the three it is; the second is not used.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00614495 ff7 SetPlayerAnimationOpcode */
int SetPlayerAnimationOpcode(void)
{
    switch (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3)) {
    case 0:
        fieldState->idleAnim = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        break;
    case 1:
        fieldState->walkAnim = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        break;
    case 2:
        fieldState->runAnim = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    }
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Starts an animation of the entity's model for the opcodes that play a whole
 *      animation.
 * HOW: The second argument divides the speed. When it is more than 1 and the number that the
 *      model keeps for the animation is more than 1 too, the speed is multiplied by that
 *      number. The animation starts at its first frame and goes to its last.
 * Entry: none; the arguments stand at the entity's script place.
 * Exit: nothing. */
/* @implements 0x0061456D ff7 StartScriptAnimation */
void StartScriptAnimation(void)
{
    scriptModels[entityModel[currentEntity]].anim = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptModels[entityModel[currentEntity]].animSpeed = modelAnimSpeed[entityModel[currentEntity]] / *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (fieldModels) {
        if (*(int *)((char *)fieldModels + entityModel[currentEntity] * 400 + scriptModels[entityModel[currentEntity]].anim * 4 + 36) > 1 && *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) > 1) {
            scriptModels[entityModel[currentEntity]].animSpeed *= *(s16 *)((char *)fieldModels + entityModel[currentEntity] * 400 + scriptModels[entityModel[currentEntity]].anim * 4 + 36);
        }
        scriptModels[entityModel[currentEntity]].animFrame = 0;
        SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[currentEntity] * 400), scriptModels[entityModel[currentEntity]].anim);
        scriptModels[entityModel[currentEntity]].lastFrame = fieldModels[entityModel[currentEntity]].scene->frameCount - 1;
    }
}

/* WHAT IT DOES: Opcodes 0xA3 and 0xAE: play an animation of the model.
 * HOW: Opcode 0xAE goes on at once, 0xA3 waits for the end. Afterwards the model stands again,
 *      or in some fields is held on the last frame. The states of an animation are 0 standing,
 *      1 walking, 2 played and waited for, 3 held on the last frame, 4 just finished, 5 played
 *      and then back to standing, 6 played and then held. An entity without a model skips the
 *      opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x006147BA ff7 PlayAnimationOpcode */
int PlayAnimationOpcode(void)
{
    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity] += 3;
        return 0;
    }
    switch (modelAnimState[entityModel[currentEntity]]) {
    case 0:
    case 1:
    case 3:
        StartScriptAnimation();
        if (currentOpcode == 174) {
            modelAnimState[entityModel[currentEntity]] = 5;
            scriptPlace[currentEntity] += 3;
            return 0;
        }
        modelAnimState[entityModel[currentEntity]] = 2;
        break;
    case 4:
        if (keepLastAnimFrame) {
            modelAnimState[entityModel[currentEntity]] = 3;
        } else {
            modelAnimState[entityModel[currentEntity]] = 0;
        }
        scriptPlace[currentEntity] += 3;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcodes 0xAF and 0xBA: play an animation of the model and hold its last frame.
 * HOW: Opcode 0xAF goes on at once, 0xBA waits for the end. The states of an animation are 0
 *      standing, 1 walking, 2 played and waited for, 3 held on the last frame, 4 just finished,
 *      5 played and then back to standing, 6 played and then held. An entity without a model
 *      skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00614915 ff7 PlayAnimationHoldOpcode */
int PlayAnimationHoldOpcode(void)
{
    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity] += 3;
        return 0;
    }
    switch (modelAnimState[entityModel[currentEntity]]) {
    case 0:
    case 1:
    case 3:
        StartScriptAnimation();
        if (currentOpcode == 175) {
            modelAnimState[entityModel[currentEntity]] = 6;
            scriptPlace[currentEntity] += 3;
            return 0;
        }
        modelAnimState[entityModel[currentEntity]] = 2;
        break;
    case 4:
        modelAnimState[entityModel[currentEntity]] = 3;
        scriptPlace[currentEntity] += 3;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcodes 0xB0 and 0xBB: play a part of an animation of the model.
 * HOW: Opcode 0xB0 goes on at once, 0xBB waits for the end. The first and the last frame are
 *      divided by the slowness, and the last one is held inside the animation. Afterwards the
 *      model stands again. Without loaded models the last frame of the animation is never set.
 *      An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00614A4E ff7 PlayAnimationPartOpcode */
int PlayAnimationPartOpcode(void)
{
    s16 slowness;
    s16 myWantedLast;
    s16 frameLimit;

    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity] += 5;
        return 0;
    }
    switch (modelAnimState[entityModel[currentEntity]]) {
    case 0:
    case 1:
    case 3:
        slowness = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
        scriptModels[entityModel[currentEntity]].anim = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        scriptModels[entityModel[currentEntity]].animSpeed = modelAnimSpeed[entityModel[currentEntity]] / slowness;
        scriptModels[entityModel[currentEntity]].animFrame = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) / slowness * 16;
        if (fieldModels) {
            SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[currentEntity] * 400), scriptModels[entityModel[currentEntity]].anim);
            scriptModels[entityModel[currentEntity]].lastFrame = fieldModels[entityModel[currentEntity]].scene->frameCount - 1;
            frameLimit = fieldModels[entityModel[currentEntity]].scene->frameCount - 1;
        }
        myWantedLast = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) / slowness;
        if (myWantedLast > frameLimit) {
            scriptModels[entityModel[currentEntity]].lastFrame = frameLimit;
        } else {
            scriptModels[entityModel[currentEntity]].lastFrame = myWantedLast;
        }
        if (currentOpcode == 176) {
            modelAnimState[entityModel[currentEntity]] = 5;
            scriptPlace[currentEntity] += 5;
            return 0;
        }
        modelAnimState[entityModel[currentEntity]] = 2;
        break;
    case 4:
        modelAnimState[entityModel[currentEntity]] = 0;
        scriptPlace[currentEntity] += 5;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcodes 0xB1 and 0xBC: play a part of an animation of the model and hold its
 *      last frame.
 * HOW: Opcode 0xB1 goes on at once, 0xBC waits for the end. Only the last frame is divided by
 *      the slowness, the first is not, and the last one is held inside the animation. Without
 *      loaded models the last frame of the animation is never set. An entity without a model
 *      skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00614DAE ff7 PlayAnimationPartHoldOpcode */
int PlayAnimationPartHoldOpcode(void)
{
    s16 slowness;
    s16 myWantedLast;
    s16 frameLimit;

    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity] += 5;
        return 0;
    }
    switch (modelAnimState[entityModel[currentEntity]]) {
    case 0:
    case 1:
    case 3:
        slowness = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
        scriptModels[entityModel[currentEntity]].anim = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        scriptModels[entityModel[currentEntity]].animSpeed = modelAnimSpeed[entityModel[currentEntity]] / slowness;
        scriptModels[entityModel[currentEntity]].animFrame = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 16;
        if (fieldModels) {
            SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[currentEntity] * 400), scriptModels[entityModel[currentEntity]].anim);
            scriptModels[entityModel[currentEntity]].lastFrame = fieldModels[entityModel[currentEntity]].scene->frameCount - 1;
            frameLimit = fieldModels[entityModel[currentEntity]].scene->frameCount - 1;
        }
        myWantedLast = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) / slowness;
        if (myWantedLast > frameLimit) {
            scriptModels[entityModel[currentEntity]].lastFrame = frameLimit;
        } else {
            scriptModels[entityModel[currentEntity]].lastFrame = myWantedLast;
        }
        if (currentOpcode == 177) {
            modelAnimState[entityModel[currentEntity]] = 6;
            scriptPlace[currentEntity] += 5;
            return 0;
        }
        modelAnimState[entityModel[currentEntity]] = 2;
        break;
    case 4:
        modelAnimState[entityModel[currentEntity]] = 3;
        scriptPlace[currentEntity] += 5;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0xAC: waits until the animation of the model is over.
 * HOW: Waits in the states 2, 5 and 6. An animation that has just finished goes back to
 *      standing. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061510D ff7 WaitForAnimationOpcode */
int WaitForAnimationOpcode(void)
{
    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity]++;
        return 0;
    }
    switch (modelAnimState[entityModel[currentEntity]]) {
    case 2:
    case 5:
    case 6:
        break;
    case 4:
        modelAnimState[entityModel[currentEntity]] = 0;
    default:
        scriptPlace[currentEntity]++;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0xDD: stops the animation of the model at the frame it shows.
 * HOW: Makes the present frame the last one and holds it. An entity without a model skips the
 *      opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006151E1 ff7 StopAnimationOpcode */
int StopAnimationOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].lastFrame = scriptModels[entityModel[currentEntity]].animFrame >> 4;
        modelAnimState[entityModel[currentEntity]] = 3;
    }
    scriptPlace[currentEntity]++;
    return 0;
}

/* WHAT IT DOES: Opcode 0xA8: lets the model walk to a place.
 * HOW: Picks the running animation when the speed is more than three times the scale of the
 *      models, else the walking one. The goal is read anew each time. Moving is done elsewhere;
 *      its state 2 says that the goal is reached. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061527C ff7 WalkToOpcode */
int WalkToOpcode(void)
{
    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity] += 6;
        return 0;
    }
    scriptModels[entityModel[currentEntity]].moveRange = 0;
    scriptModels[entityModel[currentEntity]].keepsFacing = 0;
    scriptModels[entityModel[currentEntity]].goalX = ReadFieldArgumentWord(1, 2) << 12;
    scriptModels[entityModel[currentEntity]].goalY = ReadFieldArgumentWord(2, 4) << 12;
    if (scriptModels[entityModel[currentEntity]].moveSpeed > fieldState->scale * 0x600 / 512) {
        if (scriptModels[entityModel[currentEntity]].anim != 2) {
            scriptModels[entityModel[currentEntity]].anim = 2;
            scriptModels[entityModel[currentEntity]].animSpeed = 16;
            scriptModels[entityModel[currentEntity]].animFrame = 0;
            if (fieldModels) {
                SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[currentEntity] * 400), scriptModels[entityModel[currentEntity]].anim);
                scriptModels[entityModel[currentEntity]].lastFrame = fieldModels[entityModel[currentEntity]].scene->frameCount - 1;
            }
        }
    } else if (scriptModels[entityModel[currentEntity]].anim != 1) {
        scriptModels[entityModel[currentEntity]].anim = 1;
        scriptModels[entityModel[currentEntity]].animSpeed = 16;
        scriptModels[entityModel[currentEntity]].animFrame = 0;
        if (fieldModels) {
            SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[currentEntity] * 400), scriptModels[entityModel[currentEntity]].anim);
            scriptModels[entityModel[currentEntity]].lastFrame = fieldModels[entityModel[currentEntity]].scene->frameCount - 1;
        }
    }
    modelAnimState[entityModel[currentEntity]] = 1;
    if (scriptModels[entityModel[currentEntity]].moveMode == 1) {
        switch (scriptModels[entityModel[currentEntity]].moveState) {
        case 1:
            return 1;
        case 2:
            scriptModels[entityModel[currentEntity]].moveMode = 0;
            scriptModels[entityModel[currentEntity]].moveState = 0;
            modelAnimState[entityModel[currentEntity]] = 0;
            scriptPlace[currentEntity] += 6;
            return 0;
        }
    }
    scriptModels[entityModel[currentEntity]].moveMode = 1;
    scriptModels[entityModel[currentEntity]].moveState = 0;
    return 1;
}

/* WHAT IT DOES: Opcode 0xAD: lets the model walk to a place without changing its animation.
 * HOW: The same as opcode 0xA8 but for the animation. The goal is read anew each time. Moving
 *      is done elsewhere; its state 2 says that the goal is reached. An entity without a model
 *      skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00615758 ff7 WalkToKeepAnimationOpcode */
int WalkToKeepAnimationOpcode(void)
{
    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity] += 6;
        return 0;
    }
    scriptModels[entityModel[currentEntity]].moveRange = 0;
    scriptModels[entityModel[currentEntity]].keepsFacing = 0;
    scriptModels[entityModel[currentEntity]].goalX = ReadFieldArgumentWord(1, 2) << 12;
    scriptModels[entityModel[currentEntity]].goalY = ReadFieldArgumentWord(2, 4) << 12;
    if (scriptModels[entityModel[currentEntity]].moveMode == 1) {
        switch (scriptModels[entityModel[currentEntity]].moveState) {
        case 1:
            return 1;
        case 2:
            scriptModels[entityModel[currentEntity]].moveMode = 0;
            scriptModels[entityModel[currentEntity]].moveState = 0;
            scriptPlace[currentEntity] += 6;
            return 0;
        }
    }
    scriptModels[entityModel[currentEntity]].moveMode = 1;
    scriptModels[entityModel[currentEntity]].moveState = 0;
    return 1;
}

/* WHAT IT DOES: Opcode 0xA9: lets the model walk to a place without changing its animation or
 *      the way it looks.
 * HOW: Sets the mark that stops the turning and clears it at the end. The goal is read anew
 *      each time. Moving is done elsewhere; its state 2 says that the goal is reached. An
 *      entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00615964 ff7 WalkToKeepFacingOpcode */
int WalkToKeepFacingOpcode(void)
{
    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity] += 6;
        return 0;
    }
    scriptModels[entityModel[currentEntity]].moveRange = 0;
    scriptModels[entityModel[currentEntity]].keepsFacing = 1;
    scriptModels[entityModel[currentEntity]].goalX = ReadFieldArgumentWord(1, 2) << 12;
    scriptModels[entityModel[currentEntity]].goalY = ReadFieldArgumentWord(2, 4) << 12;
    if (scriptModels[entityModel[currentEntity]].moveMode == 1) {
        switch (scriptModels[entityModel[currentEntity]].moveState) {
        case 1:
            return 1;
        case 2:
            scriptModels[entityModel[currentEntity]].keepsFacing = 0;
            scriptModels[entityModel[currentEntity]].moveMode = 0;
            scriptModels[entityModel[currentEntity]].moveState = 0;
            scriptPlace[currentEntity] += 6;
            return 0;
        }
    }
    scriptModels[entityModel[currentEntity]].moveMode = 1;
    scriptModels[entityModel[currentEntity]].moveState = 0;
    return 1;
}

/* WHAT IT DOES: Opcode 0xDB: says whether the model keeps looking the same way while it walks.
 * HOW: Stores the argument. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00615B94 ff7 KeepFacingOpcode */
int KeepFacingOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].keepsFacing = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xC0: lets the model jump to a place on another triangle of the
 *      walkmesh.
 * HOW: Way of moving 3; the last argument is the number of frames the jump takes. An entity
 *      without a model skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00615C13 ff7 JumpToOpcode */
int JumpToOpcode(void)
{
    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity] += 11;
        return 0;
    }
    if (scriptModels[entityModel[currentEntity]].moveMode == 3) {
        switch (scriptModels[entityModel[currentEntity]].moveState) {
        case 1:
            return 1;
        case 2:
            scriptModels[entityModel[currentEntity]].moveMode = 0;
            scriptModels[entityModel[currentEntity]].moveState = 0;
            scriptPlace[currentEntity] += 11;
            return 0;
        }
    }
    scriptModels[entityModel[currentEntity]].moveMode = 3;
    scriptModels[entityModel[currentEntity]].moveState = 0;
    scriptModels[entityModel[currentEntity]].goalX = ReadFieldArgumentWord(1, 3) << 12;
    scriptModels[entityModel[currentEntity]].goalY = ReadFieldArgumentWord(2, 5) << 12;
    scriptModels[entityModel[currentEntity]].goalTriangle = ReadFieldArgumentWord(3, 7);
    scriptModels[entityModel[currentEntity]].moveSteps = ReadFieldArgumentWord(4, 9);
    return 1;
}

/* WHAT IT DOES: Opcode 0xC2: lets the model climb a ladder to a place.
 * HOW: The way of climbing, 0 to 3, gives two kinds of movement, each in two ways along the
 *      ladder. The animation, its slowness and the direction the model looks stand at the end
 *      of the arguments. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00615E36 ff7 ClimbLadderOpcode */
int ClimbLadderOpcode(void)
{
    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity] += 15;
        return 0;
    }
    switch (scriptModels[entityModel[currentEntity]].moveMode) {
    case 4:
    case 5:
        switch (scriptModels[entityModel[currentEntity]].moveState) {
        case 1:
            return 1;
        case 2:
            scriptModels[entityModel[currentEntity]].moveMode = 0;
            scriptModels[entityModel[currentEntity]].moveState = 0;
            scriptPlace[currentEntity] += 15;
            return 0;
        }
    }
    switch (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 11)) {
    case 0:
        scriptModels[entityModel[currentEntity]].moveMode = 4;
        scriptModels[entityModel[currentEntity]].moveRange = 0;
        break;
    case 1:
        scriptModels[entityModel[currentEntity]].moveMode = 4;
        scriptModels[entityModel[currentEntity]].moveRange = 1;
        break;
    case 2:
        scriptModels[entityModel[currentEntity]].moveMode = 5;
        scriptModels[entityModel[currentEntity]].moveRange = 0;
        break;
    case 3:
        scriptModels[entityModel[currentEntity]].moveMode = 5;
        scriptModels[entityModel[currentEntity]].moveRange = 1;
    }
    scriptModels[entityModel[currentEntity]].moveState = 0;
    scriptModels[entityModel[currentEntity]].goalX = ReadFieldArgumentWord(1, 3) << 12;
    scriptModels[entityModel[currentEntity]].goalY = ReadFieldArgumentWord(2, 5) << 12;
    scriptModels[entityModel[currentEntity]].goalZ = ReadFieldArgumentWord(3, 7) << 12;
    scriptModels[entityModel[currentEntity]].goalTriangle = ReadFieldArgumentWord(4, 9);
    scriptModels[entityModel[currentEntity]].anim = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 12);
    scriptModels[entityModel[currentEntity]].animSpeed = modelAnimSpeed[entityModel[currentEntity]] / *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 14);
    scriptModels[entityModel[currentEntity]].animFrame = 0;
    if (fieldModels) {
        SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[currentEntity] * 400), scriptModels[entityModel[currentEntity]].anim);
        scriptModels[entityModel[currentEntity]].lastFrame = fieldModels[entityModel[currentEntity]].scene->frameCount - 1;
    }
    modelAnimState[entityModel[currentEntity]] = 0;
    scriptModels[entityModel[currentEntity]].direction = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 13);
    return 1;
}

/* WHAT IT DOES: Opcode 0x2A: lets the model walk up to a member of the party.
 * HOW: Finds the character in the wanted place of the party and the entity that stands for him.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x00616350 ff7 WalkToPartyMemberOpcode */
void WalkToPartyMemberOpcode(void)
{
    u8 member;
    u8 entity;

    member = fieldParty[*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1)];
    if (member == 255) {
        entity = 255;
    } else {
        entity = characterEntity[member];
    }
    WalkToModelOfEntity(entity);
}

/* WHAT IT DOES: Opcode 0xAA: lets the model walk up to another entity.
 * HOW: Hands the number of the entity on.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x006163B4 ff7 WalkToEntityOpcode */
void WalkToEntityOpcode(void)
{
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    WalkToModelOfEntity(entity);
}

/* WHAT IT DOES: Lets the model of the running script walk up to the model of another entity.
 * HOW: Stops at the distance at which the other model blocks the way. The goal follows the
 *      other model. Picks the running animation when the speed is more than three times the
 *      scale of the models, else the walking one. Skipped when one of the two has no model.
 * Entry: the other entity.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x006163E6 ff7 WalkToModelOfEntity */
int WalkToModelOfEntity(u8 entity)
{
    if (entityModel[currentEntity] == 255 || entityModel[entity] == 255) {
        scriptPlace[currentEntity] += 2;
        return 0;
    }
    scriptModels[entityModel[currentEntity]].moveRange = *(s16 *)&scriptModels[entityModel[entity]].solidRadius;
    scriptModels[entityModel[currentEntity]].keepsFacing = 0;
    scriptModels[entityModel[currentEntity]].goalX = scriptModels[entityModel[entity]].x;
    scriptModels[entityModel[currentEntity]].goalY = scriptModels[entityModel[entity]].y;
    if (scriptModels[entityModel[currentEntity]].moveMode == 1) {
        switch (scriptModels[entityModel[currentEntity]].moveState) {
        case 1:
            if (scriptModels[entityModel[currentEntity]].moveSpeed > fieldState->scale * 0x600 / 512) {
                if (scriptModels[entityModel[currentEntity]].anim != 2) {
                    scriptModels[entityModel[currentEntity]].anim = 2;
                    scriptModels[entityModel[currentEntity]].animSpeed = 16;
                    scriptModels[entityModel[currentEntity]].animFrame = 0;
                    if (fieldModels) {
                        SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[currentEntity] * 400), scriptModels[entityModel[currentEntity]].anim);
                        scriptModels[entityModel[currentEntity]].lastFrame = fieldModels[entityModel[currentEntity]].scene->frameCount - 1;
                    }
                }
            } else if (scriptModels[entityModel[currentEntity]].anim != 1) {
                scriptModels[entityModel[currentEntity]].anim = 1;
                scriptModels[entityModel[currentEntity]].animSpeed = 16;
                scriptModels[entityModel[currentEntity]].animFrame = 0;
                if (fieldModels) {
                    SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[currentEntity] * 400), scriptModels[entityModel[currentEntity]].anim);
                    scriptModels[entityModel[currentEntity]].lastFrame = fieldModels[entityModel[currentEntity]].scene->frameCount - 1;
                }
            }
            modelAnimState[entityModel[currentEntity]] = 1;
            return 1;
        case 2:
            scriptModels[entityModel[currentEntity]].moveMode = 0;
            modelAnimState[entityModel[currentEntity]] = 0;
            scriptPlace[currentEntity] += 2;
            return 0;
        }
    }
    scriptModels[entityModel[currentEntity]].moveMode = 1;
    scriptModels[entityModel[currentEntity]].moveState = 0;
    return 1;
}

/* WHAT IT DOES: Opcode 0xB6: turns the model at once to look at another entity.
 * HOW: Hands the number of the entity on.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x006168FA ff7 FaceEntityOpcode */
void FaceEntityOpcode(void)
{
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    FaceModelOfEntity(entity);
}

/* WHAT IT DOES: Opcode 0x34: turns the model at once to look at a member of the party.
 * HOW: Finds the character in the wanted place of the party and the entity that stands for him.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x0061692E ff7 FacePartyMemberOpcode */
void FacePartyMemberOpcode(void)
{
    u8 member;
    u8 entity;

    member = fieldParty[*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1)];
    if (member == 255) {
        entity = 255;
    } else {
        entity = characterEntity[member];
    }
    FaceModelOfEntity(entity);
}

/* WHAT IT DOES: Turns the model of the running script at once to look at the model of another
 *      entity.
 * HOW: Works out the direction from both places. When both stand at the same place, one step is
 *      added across, so that there is a direction. Ends a turn that is running.
 * Entry: the other entity.
 * Exit: 1 after the turn; 0 when one of the two has no model. */
/* @implements 0x00616994 ff7 FaceModelOfEntity */
int FaceModelOfEntity(s16 entity)
{
    int otherX;
    int goalY;
    int notUsed[2];
    int range;
    int thisOwnX;
    int ownY;
    int unused[2];

    if (entityModel[currentEntity] == 255 || entityModel[entity] == 255) {
        scriptPlace[currentEntity] += 2;
        return 0;
    }
    SetFieldPoint((FieldPoint *)&thisOwnX, scriptModels[entityModel[currentEntity]].x >> 12, scriptModels[entityModel[currentEntity]].y >> 12, scriptModels[entityModel[currentEntity]].z >> 12);
    SetFieldPoint((FieldPoint *)&otherX, scriptModels[entityModel[entity]].x >> 12, scriptModels[entityModel[entity]].y >> 12, scriptModels[entityModel[entity]].z >> 12);
    if (thisOwnX == otherX && ownY == goalY) {
        thisOwnX++;
    }
    scriptModels[entityModel[currentEntity]].direction = GetFieldDirection((FieldPoint *)&thisOwnX, (FieldPoint *)&otherX, &range);
    scriptModels[entityModel[currentEntity]].turnMode = 0;
    scriptModels[entityModel[currentEntity]].turnStep = 0;
    scriptPlace[currentEntity] += 2;
    return 1;
}

/* WHAT IT DOES: Opcode 0xAB: turns the model over some frames to look at another entity.
 * HOW: Hands the number of the entity on.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x00616B8B ff7 TurnToEntityOpcode */
void TurnToEntityOpcode(void)
{
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    TurnToModelOfEntity(entity);
}

/* WHAT IT DOES: Opcode 0x35: turns the model over some frames to look at a member of the party.
 * HOW: Finds the character in the wanted place of the party and the entity that stands for him.
 * Entry: nothing.
 * Exit: nothing of its own; the answer of the routine it calls is left for the caller. */
/* @implements 0x00616BBF ff7 TurnToPartyMemberOpcode */
void TurnToPartyMemberOpcode(void)
{
    u8 member;
    u8 entity;

    member = fieldParty[*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1)];
    if (member == 255) {
        entity = 255;
    } else {
        entity = characterEntity[member];
    }
    TurnToModelOfEntity(entity);
}

/* WHAT IT DOES: Turns the model of the running script over some frames to look at the model of
 *      another entity.
 * HOW: Starts a turn with a slow start and end, and starts it anew when another turn has taken
 *      its place. When both stand at the same place, one step is added across. The way of
 *      turning is 0 for a rising direction, 1 for a falling one and 2 for the shorter of the
 *      two; the goal is moved by a full turn of 256 where needed.
 * Entry: the other entity; the frames and the way of turning stand at the entity's script
 *        place.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00616C25 ff7 TurnToModelOfEntity */
int TurnToModelOfEntity(s16 entity)
{
    s16 theTurn;
    int otherX;
    int goalY;
    int notUsed[2];
    int range;
    int thisOwnX;
    int ownY;
    int unused[2];

    if (entityModel[currentEntity] == 255 || entityModel[entity] == 255) {
        scriptPlace[currentEntity] += 4;
        return 0;
    }
    switch (scriptModels[entityModel[currentEntity]].turnMode) {
    case 3:
        scriptModels[entityModel[currentEntity]].turnMode = 0;
        scriptModels[entityModel[currentEntity]].turnStep = 0;
        scriptModels[entityModel[currentEntity]].turnSteps = 0;
        scriptPlace[currentEntity] += 4;
        return 0;
        break;
    default:
        if (!scriptModels[entityModel[currentEntity]].turnStep || (scriptModels[entityModel[currentEntity]].turnMode != 2 || scriptModels[entityModel[currentEntity]].turnSteps != *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2))) {
            scriptModels[entityModel[currentEntity]].turnFrom = scriptModels[entityModel[currentEntity]].direction;
            scriptModels[entityModel[currentEntity]].turnMode = 2;
            scriptModels[entityModel[currentEntity]].turnSteps = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
            SetFieldPoint((FieldPoint *)&thisOwnX, scriptModels[entityModel[currentEntity]].x >> 12, scriptModels[entityModel[currentEntity]].y >> 12, scriptModels[entityModel[currentEntity]].z >> 12);
            SetFieldPoint((FieldPoint *)&otherX, scriptModels[entityModel[entity]].x >> 12, scriptModels[entityModel[entity]].y >> 12, scriptModels[entityModel[entity]].z >> 12);
            if (thisOwnX == otherX && ownY == goalY) {
                thisOwnX++;
            }
            scriptModels[entityModel[currentEntity]].turnTo = GetFieldDirection((FieldPoint *)&thisOwnX, (FieldPoint *)&otherX, &range) & 0xff & 0xff;
            switch (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3)) {
            case 2:
                theTurn = scriptModels[entityModel[currentEntity]].turnTo - scriptModels[entityModel[currentEntity]].turnFrom;
                if (theTurn < 0) {
                    theTurn ^= 0xffff;
                    theTurn++;
                }
                if (theTurn > 128) {
                    if (scriptModels[entityModel[currentEntity]].turnTo > scriptModels[entityModel[currentEntity]].turnFrom) {
                        scriptModels[entityModel[currentEntity]].turnTo += 0xff00;
                    } else {
                        scriptModels[entityModel[currentEntity]].turnTo += 256;
                    }
                }
                break;
            case 1:
                if (scriptModels[entityModel[currentEntity]].direction < scriptModels[entityModel[currentEntity]].turnTo) {
                    scriptModels[entityModel[currentEntity]].turnTo += 0xff00;
                }
                break;
            case 0:
                if (scriptModels[entityModel[currentEntity]].direction > scriptModels[entityModel[currentEntity]].turnTo) {
                    scriptModels[entityModel[currentEntity]].turnTo += 256;
                }
            }
        }
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0xC3: moves the drawn model away from the place where it stands.
 * HOW: Kind 0 does so at once, 1 evenly and 2 smoothly over a number of frames, starting from
 *      the present shift. The script does not wait.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00617258 ff7 ShiftModelOpcode */
int ShiftModelOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].offsetStep = 0;
        scriptModels[entityModel[currentEntity]].offsetSteps = ReadFieldArgumentWord(4, 10);
        scriptModels[entityModel[currentEntity]].offsetToX = ReadFieldArgumentWord(1, 4);
        scriptModels[entityModel[currentEntity]].offsetToY = ReadFieldArgumentWord(2, 6);
        scriptModels[entityModel[currentEntity]].offsetToZ = ReadFieldArgumentWord(3, 8);
        scriptModels[entityModel[currentEntity]].offsetMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
        if (scriptModels[entityModel[currentEntity]].offsetMode) {
            scriptModels[entityModel[currentEntity]].offsetFromX = scriptModels[entityModel[currentEntity]].offsetX;
            scriptModels[entityModel[currentEntity]].offsetFromY = scriptModels[entityModel[currentEntity]].offsetY;
            scriptModels[entityModel[currentEntity]].offsetFromZ = scriptModels[entityModel[currentEntity]].offsetZ;
        } else {
            scriptModels[entityModel[currentEntity]].offsetX = scriptModels[entityModel[currentEntity]].offsetToX;
            scriptModels[entityModel[currentEntity]].offsetY = scriptModels[entityModel[currentEntity]].offsetToY;
            scriptModels[entityModel[currentEntity]].offsetZ = scriptModels[entityModel[currentEntity]].offsetToZ;
        }
    }
    scriptPlace[currentEntity] += 12;
    return 0;
}

/* WHAT IT DOES: Opcode 0xC4: waits until the shift of the drawn model is done.
 * HOW: Clears the counters of the shift at the end. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00617563 ff7 WaitForShiftOpcode */
int WaitForShiftOpcode(void)
{
    if (entityModel[currentEntity] == 255) {
        scriptPlace[currentEntity]++;
        return 0;
    }
    switch (scriptModels[entityModel[currentEntity]].offsetMode) {
    case 0:
    case 3:
        scriptModels[entityModel[currentEntity]].offsetMode = 0;
        scriptModels[entityModel[currentEntity]].offsetStep = 0;
        scriptModels[entityModel[currentEntity]].offsetSteps = 0;
        scriptPlace[currentEntity]++;
        return 0;
        break;
    default:
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0xDE: waits until the turn of the model is done.
 * HOW: Clears the counters of the turn at the end. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00617671 ff7 WaitForTurnOpcode */
int WaitForTurnOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        switch (scriptModels[entityModel[currentEntity]].turnMode) {
        case 0:
            scriptPlace[currentEntity]++;
            return 0;
        case 3:
            scriptModels[entityModel[currentEntity]].turnMode = 0;
            scriptModels[entityModel[currentEntity]].turnStep = 0;
            scriptModels[entityModel[currentEntity]].turnSteps = 0;
            scriptPlace[currentEntity]++;
            return 0;
        }
        return 1;
    }
    scriptPlace[currentEntity]++;
    return 0;
}

/* WHAT IT DOES: Opcode 0xB5: turns the model over some frames to a direction given as a 16-bit
 *      number.
 * HOW: The direction may be more than a full turn or below 0, so the script picks the way
 *      itself. The last arguments are the frames and the kind of turn, 1 even or 2 smooth.
 *      Starts anew when another turn has taken its place. An entity without a model skips the
 *      opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x006177A5 ff7 TurnToAngleOpcode */
int TurnToAngleOpcode(void)
{
    s16 goal;

    if (entityModel[currentEntity] != 255) {
        switch (scriptModels[entityModel[currentEntity]].turnMode) {
        case 3:
            scriptModels[entityModel[currentEntity]].turnMode = 0;
            scriptModels[entityModel[currentEntity]].turnStep = 0;
            scriptModels[entityModel[currentEntity]].turnSteps = 0;
            scriptPlace[currentEntity] += 6;
            return 0;
        }
        goal = ReadFieldArgumentWord(2, 2);
        if (!scriptModels[entityModel[currentEntity]].turnStep || (goal != scriptModels[entityModel[currentEntity]].turnTo || (scriptModels[entityModel[currentEntity]].turnMode != *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5) || scriptModels[entityModel[currentEntity]].turnSteps != *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4)))) {
            scriptModels[entityModel[currentEntity]].turnFrom = scriptModels[entityModel[currentEntity]].direction;
            scriptModels[entityModel[currentEntity]].turnMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
            scriptModels[entityModel[currentEntity]].turnSteps = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
            scriptModels[entityModel[currentEntity]].turnTo = goal;
        }
    } else {
        scriptPlace[currentEntity] += 6;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0xB4: turns the model over some frames to a direction.
 * HOW: The last arguments are the frames and the kind of turn, 1 even or 2 smooth. Starts anew
 *      when another turn has taken its place. The way of turning is 0 for a rising direction, 1
 *      for a falling one and 2 for the shorter of the two; the goal is moved by a full turn of
 *      256 where needed. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00617A7F ff7 TurnToDirectionOpcode */
int TurnToDirectionOpcode(void)
{
    s16 turn;

    if (entityModel[currentEntity] != 255) {
        switch (scriptModels[entityModel[currentEntity]].turnMode) {
        case 3:
            scriptModels[entityModel[currentEntity]].turnMode = 0;
            scriptModels[entityModel[currentEntity]].turnStep = 0;
            scriptModels[entityModel[currentEntity]].turnSteps = 0;
            scriptPlace[currentEntity] += 6;
            return 0;
        }
        if (!scriptModels[entityModel[currentEntity]].turnStep || (scriptModels[entityModel[currentEntity]].turnMode != *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5) || scriptModels[entityModel[currentEntity]].turnSteps != *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4))) {
            scriptModels[entityModel[currentEntity]].turnFrom = scriptModels[entityModel[currentEntity]].direction;
            scriptModels[entityModel[currentEntity]].turnMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
            scriptModels[entityModel[currentEntity]].turnSteps = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
            scriptModels[entityModel[currentEntity]].turnTo = ReadFieldArgumentByte(2, 2) & 0xff;
            switch (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3)) {
            case 2:
                turn = scriptModels[entityModel[currentEntity]].turnTo - scriptModels[entityModel[currentEntity]].turnFrom;
                if (turn < 0) {
                    turn ^= 0xffff;
                    turn++;
                }
                if (turn > 128) {
                    if (scriptModels[entityModel[currentEntity]].turnTo > scriptModels[entityModel[currentEntity]].turnFrom) {
                        scriptModels[entityModel[currentEntity]].turnTo += 0xff00;
                    } else {
                        scriptModels[entityModel[currentEntity]].turnTo += 256;
                    }
                }
                break;
            case 1:
                if (scriptModels[entityModel[currentEntity]].direction < scriptModels[entityModel[currentEntity]].turnTo) {
                    scriptModels[entityModel[currentEntity]].turnTo += 0xff00;
                }
                break;
            case 0:
                if (scriptModels[entityModel[currentEntity]].direction > scriptModels[entityModel[currentEntity]].turnTo) {
                    scriptModels[entityModel[currentEntity]].turnTo += 256;
                }
            }
        }
    } else {
        scriptPlace[currentEntity] += 6;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0xB3: turns the model at once to a direction.
 * HOW: Ends a turn that is running.
 * Entry: nothing.
 * Exit: 1 after the turn; 0 when the entity has no model. */
/* @implements 0x00617FD2 ff7 SetDirectionOpcode */
int SetDirectionOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].direction = ReadFieldArgumentByte(2, 2);
        scriptModels[entityModel[currentEntity]].turnMode = 0;
        scriptModels[entityModel[currentEntity]].turnStep = 0;
        scriptPlace[currentEntity] += 3;
        return 1;
    }
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0xC6: sets the distance at which the model blocks the way, from an 8-bit
 *      number.
 * HOW: The number is multiplied by the scale of the models and divided by 512. An entity
 *      without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006180AD ff7 SetSolidRadiusOpcode */
int SetSolidRadiusOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].solidRadius = ReadFieldArgumentByte(2, 2) * fieldState->scale / 512;
    }
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0xD7: sets the distance at which the model blocks the way, from a 16-bit
 *      number.
 * HOW: The number is multiplied by the scale of the models and divided by 512. An entity
 *      without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00618139 ff7 SetSolidRadiusWideOpcode */
int SetSolidRadiusWideOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].solidRadius = ReadFieldArgumentWord(2, 2) * fieldState->scale / 512;
    }
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xC5: sets the distance from which the model can be spoken to, from an
 *      8-bit number.
 * HOW: The number is multiplied by the scale of the models and divided by 512. An entity
 *      without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006181C3 ff7 SetTalkRadiusOpcode */
int SetTalkRadiusOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].talkRadius = ReadFieldArgumentByte(2, 2) * fieldState->scale / 512;
    }
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0xD6: sets the distance from which the model can be spoken to, from a
 *      16-bit number.
 * HOW: The number is multiplied by the scale of the models and divided by 512. An entity
 *      without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061824F ff7 SetTalkRadiusWideOpcode */
int SetTalkRadiusWideOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].talkRadius = ReadFieldArgumentWord(2, 2) * fieldState->scale / 512;
    }
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xB2: sets how fast the model walks.
 * HOW: The number is multiplied by the scale of the models and divided by 512. An entity
 *      without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006182D9 ff7 SetWalkSpeedOpcode */
int SetWalkSpeedOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].moveSpeed = ReadFieldArgumentWord(2, 2) * fieldState->scale / 512;
    }
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xBD: sets how fast the animations of the model play.
 * HOW: Stores the speed for the present animation and as the base for later ones. An entity
 *      without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00618363 ff7 SetAnimationSpeedOpcode */
int SetAnimationSpeedOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].animSpeed = ReadFieldArgumentWord(2, 2);
        modelAnimSpeed[entityModel[currentEntity]] = scriptModels[entityModel[currentEntity]].animSpeed;
    }
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xB7: puts the direction another entity looks into a variable.
 * HOW: Writes nothing when the entity has no model.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061840A ff7 GetEntityDirectionOpcode */
int GetEntityDirectionOpcode(void)
{
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (entityModel[entity] != 255) {
        WriteFieldVariableByte(2, 3, scriptModels[entityModel[entity]].direction);
    }
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x73: puts the direction a member of the party looks into a variable.
 * HOW: Writes nothing when the place in the party is empty or nobody stands for the character.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061849B ff7 GetPartyDirectionOpcode */
int GetPartyDirectionOpcode(void)
{
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (entity < 3) {
        entity = fieldParty[entity];
        if (entity != 255) {
            entity = characterEntity[entity];
            if (entity != 255 && entityModel[entity] != 255) {
                WriteFieldVariableByte(2, 3, scriptModels[entityModel[entity]].direction);
            }
        }
    }
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xB9: puts the triangle of the walkmesh another entity stands on into a
 *      variable.
 * HOW: Writes nothing when the entity has no model.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00618584 ff7 GetEntityTriangleOpcode */
int GetEntityTriangleOpcode(void)
{
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (entityModel[entity] != 255) {
        ((int (*)(int, int, s16))WriteFieldVariableWord)(2, 3, *(s16 *)&scriptModels[entityModel[entity]].triangle);
    }
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xB8: puts the place of another entity across and along into two
 *      variables.
 * HOW: Writes nothing when the entity has no model.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00618616 ff7 GetEntityPlaceOpcode */
int GetEntityPlaceOpcode(void)
{
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (entityModel[entity] != 255) {
        WriteFieldVariableWord(1, 3, scriptModels[entityModel[entity]].x >> 12);
        WriteFieldVariableWord(2, 4, scriptModels[entityModel[entity]].y >> 12);
    }
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0xC1: puts the place, the height and the triangle of another entity into
 *      four variables.
 * HOW: Writes nothing when the entity has no model.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006186DB ff7 GetEntityPositionOpcode */
int GetEntityPositionOpcode(void)
{
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    if (entityModel[entity] != 255) {
        WriteFieldVariableWord(1, 4, scriptModels[entityModel[entity]].x >> 12);
        WriteFieldVariableWord(2, 5, scriptModels[entityModel[entity]].y >> 12);
        WriteFieldVariableWord(3, 6, scriptModels[entityModel[entity]].z >> 12);
        ((int (*)(int, int, s16))WriteFieldVariableWord)(4, 7, *(s16 *)&scriptModels[entityModel[entity]].triangle);
    }
    scriptPlace[currentEntity] += 8;
    return 0;
}

/* WHAT IT DOES: Opcode 0x75: puts the place, the height and the triangle of a member of the
 *      party into four variables.
 * HOW: Writes nothing when the place in the party is empty. Unlike opcode 0x73 it does not ask
 *      whether an entity stands for the character at all.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00618802 ff7 GetPartyPositionOpcode */
int GetPartyPositionOpcode(void)
{
    u8 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    if (entity < 3) {
        entity = fieldParty[entity];
        if (entity < 9) {
            entity = characterEntity[entity];
            if (entityModel[entity] != 255) {
                WriteFieldVariableWord(1, 4, scriptModels[entityModel[entity]].x >> 12);
                WriteFieldVariableWord(2, 5, scriptModels[entityModel[entity]].y >> 12);
                WriteFieldVariableWord(3, 6, scriptModels[entityModel[entity]].z >> 12);
                ((int (*)(int, int, s16))WriteFieldVariableWord)(4, 7, *(s16 *)&scriptModels[entityModel[entity]].triangle);
            }
        }
    }
    scriptPlace[currentEntity] += 8;
    return 0;
}

/* WHAT IT DOES: Opcode 0xA4: shows or hides the model.
 * HOW: Stores the argument; nonzero shows it. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00618971 ff7 ShowModelOpcode */
int ShowModelOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].visible = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x7E: says whether the model can be spoken to.
 * HOW: Stores the argument; nonzero is off. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006189F0 ff7 SwitchTalkOpcode */
int SwitchTalkOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].talkOff = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xA5: puts the model at a place, a height and a triangle.
 * HOW: Each of the four has a bank of its own. Places are kept 4096 times as large.
 * Entry: nothing.
 * Exit: 1, so that the entity's turn ends. */
/* @implements 0x00618A6F ff7 PlaceModelOpcode */
int PlaceModelOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].x = ReadFieldArgumentWord(1, 3) << 12;
        scriptModels[entityModel[currentEntity]].y = ReadFieldArgumentWord(2, 5) << 12;
        scriptModels[entityModel[currentEntity]].z = ReadFieldArgumentWord(3, 7) << 12;
        scriptModels[entityModel[currentEntity]].triangle = ReadFieldArgumentWord(4, 9);
    }
    scriptPlace[currentEntity] += 11;
    return 1;
}

/* WHAT IT DOES: Opcode 0xA7: puts the model at a place and a height and leaves its triangle.
 * HOW: Each of the three has a bank of its own. Places are kept 4096 times as large.
 * Entry: nothing.
 * Exit: 1, so that the entity's turn ends. */
/* @implements 0x00618B78 ff7 PlaceModelKeepTriangleOpcode */
int PlaceModelKeepTriangleOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].x = ReadFieldArgumentWord(1, 3) << 12;
        scriptModels[entityModel[currentEntity]].y = ReadFieldArgumentWord(2, 5) << 12;
        scriptModels[entityModel[currentEntity]].z = ReadFieldArgumentWord(3, 7) << 12;
    }
    scriptPlace[currentEntity] += 9;
    return 1;
}

/* WHAT IT DOES: Opcode 0xA6: puts the model at a place and a triangle and leaves its height.
 * HOW: Each of the three has a bank of its own. Places are kept 4096 times as large.
 * Entry: nothing.
 * Exit: 1, so that the entity's turn ends. */
/* @implements 0x00618C55 ff7 PlaceModelKeepHeightOpcode */
int PlaceModelKeepHeightOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].x = ReadFieldArgumentWord(1, 3) << 12;
        scriptModels[entityModel[currentEntity]].y = ReadFieldArgumentWord(2, 5) << 12;
        scriptModels[entityModel[currentEntity]].triangle = ReadFieldArgumentWord(3, 7);
    }
    scriptPlace[currentEntity] += 9;
    return 1;
}

/* WHAT IT DOES: Opcode 0x40: shows a message in a window.
 * HOW: Calls the routine for messages each frame until it says that the player has closed the
 *      window.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00618D2D ff7 ShowMessageOpcode */
int ShowMessageOpcode(void)
{
    if (RunFieldMessage(*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1), *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2))) {
        scriptPlace[currentEntity] += 3;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0x43: names the place for the menu and the saved game.
 * HOW: Hands the number of the text on.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00618DA3 ff7 SetMapNameOpcode */
int SetMapNameOpcode(void)
{
    SetMapName(*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1));
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x48: shows a message with answers and puts the chosen one into a
 *      variable.
 * HOW: The arguments are the window, the text and the first and last line with an answer. The
 *      variable also gives the answer that is marked at first. The player may not move
 *      meanwhile; afterwards his lock is as the script had it.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00618DF3 ff7 AskQuestionOpcode */
int AskQuestionOpcode(void)
{
    u8 answer;

    *(s16 *)&answer = ReadFieldArgumentByte(2, 6);
    if (RunFieldQuestion(*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2), *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3), *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4), *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5), (s16 *)&answer)) {
        WriteFieldVariableByte(2, 6, answer);
        fieldState->playerLocked = scriptLocksPlayer;
        scriptPlace[currentEntity] += 7;
        return 0;
    }
    WriteFieldVariableByte(2, 6, answer);
    fieldState->playerLocked = 1;
    return 1;
}

/* WHAT IT DOES: Opcode 0x2E: closes a window and waits until it is gone.
 * HOW: Asks for the closing and runs the message once more in each frame. A window that belongs
 *      to nobody is skipped.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00618EF6 ff7 CloseWindowOpcode */
int CloseWindowOpcode(void)
{
    s16 window;

    window = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    if (windowOwner[window] == 255) {
        scriptPlace[currentEntity] += 2;
        return 0;
    }
    RequestFieldWindowClose(window);
    RunFieldMessage(window, 0);
    return 1;
}

/* WHAT IT DOES: Opcode 0x2F: gives a window a new place and size as soon as it is free.
 * HOW: When the window belongs to this entity it is closed first; one of another entity is
 *      waited for.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00618F7A ff7 ResizeWindowOpcode */
int ResizeWindowOpcode(void)
{
    s16 window;

    window = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    if (windowOwner[window] == 255) {
        return SetWindowOpcode();
    }
    if (windowOwner[window] == currentEntity) {
        RequestFieldWindowClose(window);
        RunFieldMessage(window, 0);
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0x50: sets the place and size of a window.
 * HOW: Four plain 16-bit numbers: left, top, width, height.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00618FF6 ff7 SetWindowOpcode */
int SetWindowOpcode(void)
{
    s16 ownWindow;
    s16 top;
    s16 windowLeft;
    s16 windowHeight;
    s16 width;

    ownWindow = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    windowLeft = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    windowLeft |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) * 256;
    top = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    top |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5) * 256;
    width = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6);
    width |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7) * 256;
    windowHeight = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 8);
    windowHeight |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 9) * 256;
    PlaceFieldWindow(ownWindow, windowLeft, top, width, windowHeight);
    scriptPlace[currentEntity] += 10;
    return 0;
}

/* WHAT IT DOES: Opcode 0x55: sets the height of a window from its number of rows.
 * HOW: A row is 16 high, and the frame adds 9.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061919B ff7 SetWindowRowsOpcode */
int SetWindowRowsOpcode(void)
{
    s16 windowNumber;
    s16 rows;

    windowNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    rows = *(s8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    SetFieldWindowHeight(windowNumber, rows * 16 + 9);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x51: moves a window by a distance.
 * HOW: Two plain 16-bit numbers, across and down.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619224 ff7 MoveWindowOpcode */
int MoveWindowOpcode(void)
{
    s16 windowNumber;
    s16 moveY;
    s16 moveX;

    windowNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    moveX = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    moveX |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3) * 256;
    moveY = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    moveY |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5) * 256;
    MoveFieldWindow(windowNumber, moveX, moveY);
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Opcode 0x53: puts a window back to its first place, size and state.
 * HOW: Hands the number of the window on.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619325 ff7 ResetWindowOpcode */
int ResetWindowOpcode(void)
{
    s16 window;

    window = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    ResetFieldWindow(window);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x54: tells a window to close and does not wait for the end.
 * HOW: A window that still opens has to be asked again, so the opcode is repeated until it is
 *      taken.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x00619381 ff7 RequestWindowCloseOpcode */
int RequestWindowCloseOpcode(void)
{
    s16 window;

    window = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    if (RequestFieldWindowClose(window)) {
        scriptPlace[currentEntity] += 2;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0x52: sets how a window is drawn and whether the player may close it.
 * HOW: Hands the three plain bytes on.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006193E8 ff7 SetWindowModeOpcode */
int SetWindowModeOpcode(void)
{
    s16 windowNumber;
    s16 locks;
    s16 windowStyle;

    windowNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    windowStyle = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    locks = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    SetFieldWindowMode(windowNumber, windowStyle, locks);
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x8F: keeps in a variable only the bits that a second value has too;
 *      8-bit.
 * HOW: Reads both, works the answer out and writes it back to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619492 ff7 AndByteOpcode */
int AndByteOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) & ReadFieldArgumentByte(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x90: keeps in a variable only the bits that a second value has too;
 *      16-bit.
 * HOW: Reads both, works the answer out and writes it back to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006194F2 ff7 AndWordOpcode */
int AndWordOpcode(void)
{
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) & ReadFieldArgumentWord(2, 3));
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x91: adds the bits of a second value to a variable; 8-bit.
 * HOW: Reads both, works the answer out and writes it back to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061954B ff7 OrByteOpcode */
int OrByteOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) | ReadFieldArgumentByte(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x92: adds the bits of a second value to a variable; 16-bit.
 * HOW: Reads both, works the answer out and writes it back to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006195AB ff7 OrWordOpcode */
int OrWordOpcode(void)
{
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) | ReadFieldArgumentWord(2, 3));
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x93: turns over in a variable the bits that a second value has; 8-bit.
 * HOW: Reads both, works the answer out and writes it back to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619604 ff7 ExclusiveOrByteOpcode */
int ExclusiveOrByteOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) ^ ReadFieldArgumentByte(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x94: turns over in a variable the bits that a second value has; 16-bit.
 * HOW: Reads both, works the answer out and writes it back to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619664 ff7 ExclusiveOrWordOpcode */
int ExclusiveOrWordOpcode(void)
{
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) ^ ReadFieldArgumentWord(2, 3));
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x85: adds a value to a variable; 8-bit.
 * HOW: Reads both, works the answer out and writes it back to the first. A sum that is too
 *      large starts again from the bottom.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006196BD ff7 AddByteOpcode */
int AddByteOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) + ReadFieldArgumentByte(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x76: adds a value to a variable and stops at 255.
 * HOW: Reads both, works the answer out and writes it back to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061971D ff7 AddByteCappedOpcode */
int AddByteCappedOpcode(void)
{
    s16 sum;

    sum = ReadFieldArgumentByte(1, 2) + ReadFieldArgumentByte(2, 3);
    if (sum > 255) {
        sum = 255;
    }
    WriteFieldVariableByte(1, 2, sum);
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x86: adds a value to a variable; 16-bit.
 * HOW: Reads both, works the answer out and writes it back to the first. A sum that is too
 *      large starts again from the bottom.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619799 ff7 AddWordOpcode */
int AddWordOpcode(void)
{
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) + ReadFieldArgumentWord(2, 3));
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x77: adds a value to a 16-bit variable and stops at 32767.
 * HOW: Reads both, works the answer out and writes it back to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006197F2 ff7 AddWordCappedOpcode */
int AddWordCappedOpcode(void)
{
    int sum;

    sum = ReadFieldArgumentWord(1, 2) + ReadFieldArgumentWord(2, 3);
    if (sum > 0x7fff) {
        sum = 0x7fff;
    }
    ((int (*)(int, int, s16))WriteFieldVariableWord)(1, 2, sum);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x87: takes a value from a variable; 8-bit.
 * HOW: Reads both, works the answer out and writes it back to the first. A difference that is
 *      too small starts again from the top.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619866 ff7 SubtractByteOpcode */
int SubtractByteOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) - ReadFieldArgumentByte(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x78: takes a value from a variable and stops at 0.
 * HOW: Reads both, works the answer out and writes it back to the first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006198C6 ff7 SubtractByteCappedOpcode */
int SubtractByteCappedOpcode(void)
{
    s16 difference;

    difference = ReadFieldArgumentByte(1, 2) - ReadFieldArgumentByte(2, 3);
    if (difference < 0) {
        difference = 0;
    }
    WriteFieldVariableByte(1, 2, difference);
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x88: takes a value from a variable; 16-bit.
 * HOW: Reads both, works the answer out and writes it back to the first. A difference that is
 *      too small starts again from the top.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061993F ff7 SubtractWordOpcode */
int SubtractWordOpcode(void)
{
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) - ReadFieldArgumentWord(2, 3));
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x79: takes a value from a 16-bit variable and is meant to stop at the
 *      lowest value.
 * HOW: The test asks whether the difference is less than 32768 where -32768 is meant, so nearly
 *      every result becomes -32768.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619998 ff7 SubtractWordCappedOpcode */
int SubtractWordCappedOpcode(void)
{
    int difference;

    difference = ReadFieldArgumentWord(1, 2) - ReadFieldArgumentWord(2, 3);
    if (difference < 0x8000) {
        difference = 0x8000;
    }
    ((int (*)(int, int, s16))WriteFieldVariableWord)(1, 2, difference);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x89: multiplies a variable by a value; 8-bit.
 * HOW: Reads both, works the answer out and writes it back to the first. Only the lower bits of
 *      the product are kept.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619A0C ff7 MultiplyByteOpcode */
int MultiplyByteOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) * ReadFieldArgumentByte(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x8A: multiplies a variable by a value; 16-bit.
 * HOW: Reads both, works the answer out and writes it back to the first. Only the lower bits of
 *      the product are kept.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619A6D ff7 MultiplyWordOpcode */
int MultiplyWordOpcode(void)
{
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) * ReadFieldArgumentWord(2, 3));
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x8B: divides a variable by a value; 8-bit.
 * HOW: Reads both, works the answer out and writes it back to the first. Nothing guards against
 *      a divisor of 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619AC7 ff7 DivideByteOpcode */
int DivideByteOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) / ReadFieldArgumentByte(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x8C: divides a variable by a value; 16-bit.
 * HOW: Reads both, works the answer out and writes it back to the first. Nothing guards against
 *      a divisor of 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619B2E ff7 DivideWordOpcode */
int DivideWordOpcode(void)
{
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) / ReadFieldArgumentWord(2, 3));
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x8D: leaves in a variable the rest of its division by a value; 8-bit.
 * HOW: Reads both, works the answer out and writes it back to the first. Nothing guards against
 *      a divisor of 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619B8B ff7 RemainderByteOpcode */
int RemainderByteOpcode(void)
{
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) % ReadFieldArgumentByte(2, 3));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x8E: leaves in a variable the rest of its division by a value; 16-bit.
 * HOW: Reads both, works the answer out and writes it back to the first. Nothing guards against
 *      a divisor of 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619BF2 ff7 RemainderWordOpcode */
int RemainderWordOpcode(void)
{
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) % ReadFieldArgumentWord(2, 3));
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x95: adds 1 to a variable.
 * HOW: After 255 comes 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619C4F ff7 IncreaseByteOpcode */
int IncreaseByteOpcode(void)
{
    WriteFieldVariableByte(2, 2, ReadFieldArgumentByte(2, 2) + 1);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x7A: adds 1 to a variable and stops at 255.
 * HOW: Reads, adds and writes back.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619C9A ff7 IncreaseByteCappedOpcode */
int IncreaseByteCappedOpcode(void)
{
    s16 sum;

    sum = ReadFieldArgumentByte(2, 2) + 1;
    if (sum > 255) {
        sum = 255;
    }
    WriteFieldVariableByte(2, 2, sum);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x96: adds 1 to a 16-bit variable.
 * HOW: After 32767 comes -32768.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619D01 ff7 IncreaseWordOpcode */
int IncreaseWordOpcode(void)
{
    WriteFieldVariableWord(2, 2, ReadFieldArgumentWord(2, 2) + 1);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x7B: adds 1 to a 16-bit variable and stops at 32767.
 * HOW: Reads, adds and writes back.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619D4A ff7 IncreaseWordCappedOpcode */
int IncreaseWordCappedOpcode(void)
{
    int sum;

    sum = ReadFieldArgumentWord(2, 2) + 1;
    if (sum > 0x7fff) {
        sum = 0x7fff;
    }
    ((int (*)(int, int, s16))WriteFieldVariableWord)(2, 2, sum);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x97: takes 1 from a variable.
 * HOW: After 0 comes 255.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619DAE ff7 DecreaseByteOpcode */
int DecreaseByteOpcode(void)
{
    WriteFieldVariableByte(2, 2, ReadFieldArgumentByte(2, 2) - 1);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x7C: takes 1 from a variable and stops at 0.
 * HOW: Reads, subtracts and writes back.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619DF9 ff7 DecreaseByteCappedOpcode */
int DecreaseByteCappedOpcode(void)
{
    s16 difference;

    difference = ReadFieldArgumentByte(2, 2) - 1;
    if (difference < 0) {
        difference = 0;
    }
    WriteFieldVariableByte(2, 2, difference);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x98: takes 1 from a 16-bit variable.
 * HOW: After -32768 comes 32767.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619E5D ff7 DecreaseWordOpcode */
int DecreaseWordOpcode(void)
{
    WriteFieldVariableWord(2, 2, ReadFieldArgumentWord(2, 2) - 1);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x7D: takes 1 from a 16-bit variable and is meant to stop at the lowest
 *      value.
 * HOW: The test asks whether the difference is less than 32768 where -32768 is meant, so nearly
 *      every result becomes -32768.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619EA6 ff7 DecreaseWordCappedOpcode */
int DecreaseWordCappedOpcode(void)
{
    int difference;

    difference = ReadFieldArgumentWord(2, 2) - 1;
    if (difference < 0x8000) {
        difference = 0x8000;
    }
    ((int (*)(int, int, s16))WriteFieldVariableWord)(2, 2, difference);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x99: puts a random number from 0 to 255 into a variable.
 * HOW: Goes on by the random step in the table of 256 random bytes and takes the byte there.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619F0A ff7 RandomNumberOpcode */
int RandomNumberOpcode(void)
{
    scriptRandomPlace += scriptRandomStep;
    WriteFieldVariableByte(2, 2, fieldRandomTable[scriptRandomPlace]);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x7F: picks the step in which the random numbers of the scripts are
 *      drawn.
 * HOW: The step is 16 times the argument and 1, so it is always odd and reaches the whole
 *      table.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619F5F ff7 SeedRandomOpcode */
int SeedRandomOpcode(void)
{
    scriptRandomStep = ReadFieldArgumentByte(2, 2) * 16 + 1;
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0xE0: shows one state of a group of tiles of the background.
 * HOW: Each group of tiles has one byte with a bit for each of its states. Sets the bit.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00619FA5 ff7 ShowTileStateOpcode */
int ShowTileStateOpcode(void)
{
    u8 *states;
    int unused;

    states = (u8 *)((int)fieldState + ReadFieldArgumentByte(1, 2) + 242);
    *states |= 1 << ReadFieldArgumentByte(2, 3);
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xE1: hides one state of a group of tiles of the background.
 * HOW: Each group of tiles has one byte with a bit for each of its states. Clears the bit.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A01C ff7 HideTileStateOpcode */
int HideTileStateOpcode(void)
{
    u8 *states;

    states = (u8 *)((int)fieldState + ReadFieldArgumentByte(1, 2) + 242);
    *states &= 1 << ReadFieldArgumentByte(2, 3) ^ 0xff;
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xE4: hides every state of a group of tiles of the background.
 * HOW: Each group of tiles has one byte with a bit for each of its states. Sets it to 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A096 ff7 HideTileGroupOpcode */
int HideTileGroupOpcode(void)
{
    *(u8 *)((char *)fieldState + ReadFieldArgumentByte(2, 2) + 242) = 0;
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0xE2: shows the next state of a group of tiles of the background.
 * HOW: Each group of tiles has one byte with a bit for each of its states. Moves the bits up by
 *      one; the one behind the last is lost, so the group is hidden then.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A0E0 ff7 NextTileStateOpcode */
int NextTileStateOpcode(void)
{
    u8 *states;

    states = (u8 *)((int)fieldState + ReadFieldArgumentByte(2, 2) + 242);
    *states <<= 1;
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0xE3: shows the state before the present one of a group of tiles of the
 *      background.
 * HOW: Each group of tiles has one byte with a bit for each of its states. Moves the bits down
 *      by one; the one before the first is lost, so the group is hidden then.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A13A ff7 PreviousTileStateOpcode */
int PreviousTileStateOpcode(void)
{
    u8 *states;

    states = (u8 *)((int)fieldState + ReadFieldArgumentByte(2, 2) + 242);
    *states >>= 1;
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0xF8: gets a movie ready.
 * HOW: Makes request 3 with the number of the movie. Skipped while movies are locked.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061A194 ff7 PrepareMovieOpcode */
int PrepareMovieOpcode(void)
{
    if (moviesLocked) {
        scriptPlace[currentEntity] += 2;
        return 0;
    }
    switch (fieldState->request) {
    case 3:
        switch (fieldState->requestState) {
        case 2:
            fieldState->request = 0;
            fieldState->requestState = 0;
            scriptPlace[currentEntity] += 2;
            return 0;
        case 1:
            return 1;
        }
        break;
    case 0:
        fieldState->request = 3;
        fieldState->requestValue = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
        fieldState->requestState = 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0xF9: plays the movie that was made ready.
 * HOW: Hides the pointing hand and makes request 4. Request 20, which stops the movie, also
 *      lets the script go on. While movies are locked only the count of its frames starts at 0.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061A291 ff7 PlayMovieOpcode */
int PlayMovieOpcode(void)
{
    pointerHidden = 1;
    if (moviesLocked) {
        skippedMovieFrame = 0;
        scriptPlace[currentEntity]++;
        return 0;
    }
    switch (fieldState->request) {
    case 4:
        switch (fieldState->requestState) {
        case 2:
            fieldState->request = 0;
            fieldState->requestState = 0;
            scriptPlace[currentEntity]++;
            return 0;
        case 1:
            return 1;
        }
        break;
    case 20:
        scriptPlace[currentEntity]++;
        return 0;
    case 0:
        fieldState->request = 4;
        fieldState->requestState = 0;
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0xFA: puts the frame the movie is at into a variable.
 * HOW: While movies are locked a count that grows with each call takes its place, so that a
 *      script that waits for a frame gets on.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A3A8 ff7 GetMovieFrameOpcode */
int GetMovieFrameOpcode(void)
{
    if (moviesLocked) {
        ((int (*)(int, int, s16))WriteFieldVariableWord)(2, 2, skippedMovieFrame);
        skippedMovieFrame++;
        scriptPlace[currentEntity] += 3;
        return 0;
    }
    ((int (*)(int, int, s16))WriteFieldVariableWord)(2, 2, fieldState->movieFrame);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0xD2: switches the exits of the field off or on.
 * HOW: Stores the argument; nonzero is off.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A444 ff7 SwitchGatewaysOpcode */
int SwitchGatewaysOpcode(void)
{
    fieldState->gatewaysOff = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x64: moves the view at once to a place.
 * HOW: Way of scrolling 4, with two 16-bit values.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A492 ff7 ScrollToPointOpcode */
int ScrollToPointOpcode(void)
{
    fieldState->scrollMode = 4;
    fieldState->scrollGoalX = ReadFieldArgumentWord(1, 2);
    fieldState->scrollGoalY = ReadFieldArgumentWord(2, 4);
    fieldState->scrollState = 0;
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Opcode 0x62: moves the view to the player's model.
 * HOW: Stores the player's model as the one to follow and the frames. The way is a plain byte:
 *      1 stays with the model at once, 2 goes there evenly, 3 smoothly.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A4FA ff7 ScrollToPlayerOpcode */
int ScrollToPlayerOpcode(void)
{
    fieldState->scrollMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    fieldState->scrollModel = fieldState->playerSlot;
    fieldState->scrollFrames = ReadFieldArgumentWord(2, 2);
    fieldState->scrollState = 0;
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x63: moves the view to the model of an entity.
 * HOW: Stores the model to follow and the frames. The way is a plain byte: 1 stays with the
 *      model at once, 2 goes there evenly, 3 smoothly. An entity without a model is ignored.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A577 ff7 ScrollToEntityOpcode */
int ScrollToEntityOpcode(void)
{
    s16 entity;

    entity = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    if (entityModel[entity] != 255) {
        fieldState->scrollMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
        fieldState->scrollModel = entityModel[entity];
        fieldState->scrollFrames = ReadFieldArgumentWord(2, 2);
        fieldState->scrollState = 0;
    }
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Opcode 0x6F: moves the view to the model of a member of the party.
 * HOW: Finds the character in the wanted place of the party and the entity that stands for him.
 *      The way is a plain byte: 1 stays with the model at once, 2 goes there evenly, 3
 *      smoothly. Ignored when there is no model.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A62D ff7 ScrollToPartyMemberOpcode */
int ScrollToPartyMemberOpcode(void)
{
    s16 entity;
    u8 character;

    character = fieldParty[*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4)];
    if (character == 255) {
        entity = 255;
    } else {
        entity = characterEntity[character];
    }
    if (entityModel[entity] != 255) {
        fieldState->scrollMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
        fieldState->scrollModel = entityModel[entity];
        fieldState->scrollFrames = ReadFieldArgumentWord(2, 2);
        fieldState->scrollState = 0;
    }
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Opcode 0x65: gives the view back to the player.
 * HOW: Way of scrolling 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A719 ff7 EndScrollOpcode */
int EndScrollOpcode(void)
{
    fieldState->scrollMode = 0;
    fieldState->scrollModel = fieldState->playerSlot;
    fieldState->scrollState = 0;
    scriptPlace[currentEntity]++;
    return 0;
}

/* WHAT IT DOES: Opcode 0x66: moves the view to a place with a slow start and a slow end.
 * HOW: Way of scrolling 6, with two 16-bit values and the frames.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A769 ff7 ScrollToPointSmoothOpcode */
int ScrollToPointSmoothOpcode(void)
{
    fieldState->scrollMode = 6;
    fieldState->scrollGoalX = ReadFieldArgumentWord(1, 3);
    fieldState->scrollGoalY = ReadFieldArgumentWord(2, 5);
    fieldState->scrollFrames = ReadFieldArgumentWord(4, 7);
    fieldState->scrollState = 0;
    scriptPlace[currentEntity] += 9;
    return 0;
}

/* WHAT IT DOES: Opcode 0x68: moves the view to a place at an even speed.
 * HOW: Way of scrolling 5, with two 16-bit values and the frames.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A7E8 ff7 ScrollToPointEvenOpcode */
int ScrollToPointEvenOpcode(void)
{
    fieldState->scrollMode = 5;
    fieldState->scrollGoalX = ReadFieldArgumentWord(1, 3);
    fieldState->scrollGoalY = ReadFieldArgumentWord(2, 5);
    fieldState->scrollFrames = ReadFieldArgumentWord(4, 7);
    fieldState->scrollState = 0;
    scriptPlace[currentEntity] += 9;
    return 0;
}

/* WHAT IT DOES: Opcode 0x67: waits until the scripted move of the view is done.
 * HOW: Afterwards the view stays with the model (way 1) or at the point (way 4).
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061A867 ff7 WaitForScrollOpcode */
int WaitForScrollOpcode(void)
{
    switch (fieldState->scrollState) {
    case 2:
        switch (fieldState->scrollMode) {
        case 1:
        case 2:
        case 3:
            fieldState->scrollMode = 1;
            break;
        case 5:
        case 6:
            fieldState->scrollMode = 4;
        }
        fieldState->scrollState = 0;
        scriptPlace[currentEntity]++;
        return 0;
        break;
    default:
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0xE5: copies colours of one of the field's palettes to a stored palette.
 * HOW: Starts at the first colour; the number of colours is a plain byte and 1. The palettes
 *      start at line 480 of the picture memory.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A90D ff7 StorePaletteOpcode */
int StorePaletteOpcode(void)
{
    int area;
    int row;
    int colourCount;
    int oneRowCount;

    ClearPaletteRect((PaletteRect *)&area);
    row = ReadFieldArgumentByte(1, 2) + 480;
    area = 0;
    colourCount = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4) + 1;
    oneRowCount = 1;
    ReadFieldPalette((PaletteRect *)&area, ReadFieldArgumentByte(2, 3) * 32 + (int)&storedPalettes[0].colour);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0xEB: copies a part of one of the field's palettes to a stored palette.
 * HOW: All arguments are plain bytes. The colours keep their places; the number of colours is
 *      the last byte and 1.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061A9B8 ff7 StorePalettePartOpcode */
int StorePalettePartOpcode(void)
{
    int area;
    int rowNow;
    int count;
    int rows;
    u8 theStart;

    ClearPaletteRect((PaletteRect *)&area);
    rowNow = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) + 480;
    area = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    theStart = area;
    count = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4) + 1;
    rows = 1;
    ReadFieldPalette((PaletteRect *)&area, (int)&storedPalettes[0].colour + *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 32 + theStart * 2);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0xE6: copies a stored palette to one of the field's palettes.
 * HOW: Starts at the first colour; the number of colours is a plain byte and 1.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061AAA7 ff7 LoadPaletteOpcode */
int LoadPaletteOpcode(void)
{
    int area;
    int row;
    int colourCount;
    int oneRowCount;

    ClearPaletteRect((PaletteRect *)&area);
    row = ReadFieldArgumentByte(2, 3) + 480;
    area = 0;
    colourCount = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4) + 1;
    oneRowCount = 1;
    WriteFieldPalette((PaletteRect *)&area, ReadFieldArgumentByte(1, 2) * 32 + (int)&storedPalettes[0].colour);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0xEC: copies a part of a stored palette to one of the field's palettes.
 * HOW: All arguments are plain bytes. The colours keep their places; the number of colours is
 *      the last byte and 1.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061AB52 ff7 LoadPalettePartOpcode */
int LoadPalettePartOpcode(void)
{
    int area;
    int rowNow;
    int count;
    int rows;
    u8 theStart;

    ClearPaletteRect((PaletteRect *)&area);
    rowNow = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) + 480;
    area = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    theStart = area;
    count = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4) + 1;
    rows = 1;
    WriteFieldPalette((PaletteRect *)&area, (int)&storedPalettes[0].colour + *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) * 32 + theStart * 2);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Empties a rectangle of the picture memory.
 * HOW: Sets its four values to 0.
 * Entry: the rectangle.
 * Exit: nothing. */
/* @implements 0x0061AC41 ff7 ClearPaletteRect */
void ClearPaletteRect(PaletteRect *area)
{
    area->x = 0;
    area->y = 0;
    area->width = 0;
    area->height = 0;
}

/* WHAT IT DOES: Opcode 0xE7: copies colours from one stored palette to another.
 * HOW: Starts at the first colour; the number of colours is a plain byte and 1.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061AC6D ff7 CopyPaletteOpcode */
int CopyPaletteOpcode(void)
{
    s16 i;
    s16 count;
    u8 targetHere;
    u8 source;

    count = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4) + 1;
    source = ReadFieldArgumentByte(1, 2);
    targetHere = ReadFieldArgumentByte(2, 3);
    for (i = 0; i < count; i++) {
        *(s16 *)((char *)storedPalettes + targetHere * 32 + i * 2) = *(s16 *)((char *)storedPalettes + source * 32 + i * 2);
    }
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0xED: copies a part of one stored palette to a place in another.
 * HOW: The first entry in each palette is an argument of its own; the number of colours is the
 *      last argument and 1.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061AD32 ff7 CopyPalettePartOpcode */
int CopyPalettePartOpcode(void)
{
    s16 curTargetEntry;
    s16 sourceEntry;
    s16 count;
    u8 targetHere;
    u8 source;

    count = ReadFieldArgumentByte(4, 7) + 1;
    source = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    targetHere = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    sourceEntry = ReadFieldArgumentByte(1, 5);
    curTargetEntry = ReadFieldArgumentByte(2, 6);
    for (count += sourceEntry; sourceEntry < count; sourceEntry++, curTargetEntry++) {
        *(s16 *)((char *)storedPalettes + targetHere * 32 + curTargetEntry * 2) = *(s16 *)((char *)storedPalettes + source * 32 + sourceEntry * 2);
    }
    scriptPlace[currentEntity] += 8;
    return 0;
}

/* WHAT IT DOES: Opcode 0xE8: copies one stored palette to another and turns its colours by some
 *      places.
 * HOW: The first run puts the colours from the start behind the shift, the second puts the last
 *      ones in front. Both runs take their last entry in as well, so the entry where they meet
 *      is written twice and one more colour is read than there is.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061AE43 ff7 RotatePaletteOpcode */
int RotatePaletteOpcode(void)
{
    s16 curTargetEntry;
    s16 sourceEntry;
    s16 count;
    u8 targetHere;
    u8 source;
    s16 theShift;

    count = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6) + 1;
    source = ReadFieldArgumentByte(1, 3);
    targetHere = ReadFieldArgumentByte(2, 4);
    theShift = ReadFieldArgumentByte(4, 5);
    sourceEntry = 0;
    for (curTargetEntry = theShift; curTargetEntry <= count; sourceEntry++, curTargetEntry++) {
        *(s16 *)((char *)storedPalettes + targetHere * 32 + curTargetEntry * 2) = *(s16 *)((char *)storedPalettes + source * 32 + sourceEntry * 2);
    }
    sourceEntry = count - theShift;
    for (curTargetEntry = 0; sourceEntry <= count; sourceEntry++, curTargetEntry++) {
        *(s16 *)((char *)storedPalettes + targetHere * 32 + curTargetEntry * 2) = *(s16 *)((char *)storedPalettes + source * 32 + sourceEntry * 2);
    }
    scriptPlace[currentEntity] += 7;
    return 0;
}

/* WHAT IT DOES: Opcode 0xEE: copies a part of one stored palette to another and turns its
 *      colours by some places.
 * HOW: The same as opcode 0xE8, but the run starts at a given entry. The second run starts at
 *      the end less the second start value and writes from the first one on. Both runs take
 *      their last entry in as well, so the entry where they meet is written twice and one more
 *      colour is read than there is.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061AF9C ff7 RotatePalettePartOpcode */
int RotatePalettePartOpcode(void)
{
    s16 targetEntryHeld;
    s16 places;
    s16 start;
    s16 sourceEntry;
    s16 thisRunEnd;
    u8 targetNow;
    u8 source;

    thisRunEnd = ReadFieldArgumentByte(4, 7) + 1;
    source = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    targetNow = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    start = ReadFieldArgumentByte(1, 5);
    places = ReadFieldArgumentByte(2, 6);
    thisRunEnd += start;
    sourceEntry = start;
    for (targetEntryHeld = places; targetEntryHeld <= thisRunEnd; sourceEntry++, targetEntryHeld++) {
        *(s16 *)((char *)storedPalettes + targetNow * 32 + targetEntryHeld * 2) = *(s16 *)((char *)storedPalettes + source * 32 + sourceEntry * 2);
    }
    sourceEntry = thisRunEnd - places;
    for (targetEntryHeld = start; sourceEntry <= thisRunEnd; sourceEntry++, targetEntryHeld++) {
        *(s16 *)((char *)storedPalettes + targetNow * 32 + targetEntryHeld * 2) = *(s16 *)((char *)storedPalettes + source * 32 + sourceEntry * 2);
    }
    scriptPlace[currentEntity] += 8;
    return 0;
}

/* WHAT IT DOES: Opcode 0xE9: adds a colour to a run of palette entries.
 * HOW: Copies the entries from one stored palette to another and adds a signed amount to each
 *      of the three colours, which stay between 0 and 31. The amounts come as blue, green, red.
 *      An entry that was not 0 but becomes 0 gets its top bit.
 * Entry: nothing; the arguments stand at the entity's script place.
 * Exit: 0. */
/* @implements 0x0061B12C ff7 AddPaletteColourOpcode */
int AddPaletteColourOpcode(void)
{
    u16 packedColour;
    s16 i;
    s16 newGreen;
    s16 count;
    u8 targetHere;
    s16 theAddGreen;
    u8 source;
    s16 curBlue;
    s16 ownRed;
    s16 addBlueHere;
    s16 redChange;

    count = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 9) + 1;
    source = ReadFieldArgumentByte(1, 4);
    targetHere = ReadFieldArgumentByte(2, 5);
    addBlueHere = (u8)((int (*)(int, int))ReadFieldArgumentByte)(3, 6);
    theAddGreen = (u8)((int (*)(int, int))ReadFieldArgumentByte)(4, 7);
    redChange = ReadFieldArgumentByte(5, 8);
    if (addBlueHere & 0x80) {
        addBlueHere ^= 0xff;
        addBlueHere++;
        addBlueHere = -addBlueHere;
    }
    if (theAddGreen & 0x80) {
        theAddGreen ^= 0xff;
        theAddGreen++;
        theAddGreen = -theAddGreen;
    }
    if (redChange & 0x80) {
        redChange ^= 0xff;
        redChange++;
        redChange = -redChange;
    }
    for (i = 0; i < count; i++) {
        packedColour = *(s16 *)((char *)storedPalettes + source * 32 + i * 2);
        ownRed = (packedColour & 0x1f) + redChange;
        if (ownRed > 31) {
            ownRed = 31;
        }
        if (ownRed < 0) {
            ownRed = 0;
        }
        newGreen = (packedColour >> 5 & 0x1f) + theAddGreen;
        if (newGreen > 31) {
            newGreen = 31;
        }
        if (newGreen < 0) {
            newGreen = 0;
        }
        curBlue = (packedColour >> 10 & 0x1f) + addBlueHere;
        if (curBlue > 31) {
            curBlue = 31;
        }
        if (curBlue < 0) {
            curBlue = 0;
        }
        *(s16 *)((char *)storedPalettes + targetHere * 32 + i * 2) = curBlue * 0x400 | newGreen * 32 | ownRed | packedColour & 0x8000;
        if (!*(u16 *)((char *)storedPalettes + targetHere * 32 + i * 2) && packedColour) {
            *(u16 *)((char *)storedPalettes + targetHere * 32 + i * 2) |= 0x8000;
        }
    }
    scriptPlace[currentEntity] += 10;
    return 0;
}

/* WHAT IT DOES: Opcode 0xEF: adds a colour to a part of a palette, from a given entry on.
 * HOW: The same as AddPaletteColourOpcode, but the first entry is an argument too. Copies the
 *      entries from one stored palette to another and adds a signed amount to each of the three
 *      colours, which stay between 0 and 31. The amounts come as blue, green, red. An entry
 *      that was not 0 but becomes 0 gets its top bit.
 * Entry: nothing; the arguments stand at the entity's script place.
 * Exit: 0. */
/* @implements 0x0061B3E9 ff7 AddPalettePartColourOpcode */
int AddPalettePartColourOpcode(void)
{
    u16 colourHeld;
    s16 iHere;
    s16 theNewGreen;
    s16 runEnd;
    u8 curTarget;
    s16 addGreen;
    u8 oneSource;
    s16 blue;
    s16 red;
    s16 blueChange;
    s16 redChange;
    s16 thisStart;

    runEnd = ReadFieldArgumentByte(6, 10) + 1;
    oneSource = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    curTarget = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
    thisStart = (u8)((int (*)(int, int))ReadFieldArgumentByte)(1, 6);
    blueChange = ReadFieldArgumentByte(2, 7);
    addGreen = (u8)((int (*)(int, int))ReadFieldArgumentByte)(3, 8);
    redChange = (u8)((int (*)(int, int))ReadFieldArgumentByte)(4, 9);
    if (blueChange & 0x80) {
        blueChange ^= 0xff;
        blueChange++;
        blueChange = -blueChange;
    }
    if (addGreen & 0x80) {
        addGreen ^= 0xff;
        addGreen++;
        addGreen = -addGreen;
    }
    if (redChange & 0x80) {
        redChange ^= 0xff;
        redChange++;
        redChange = -redChange;
    }
    runEnd += thisStart;
    for (iHere = thisStart; iHere < runEnd; iHere++) {
        colourHeld = *(s16 *)((char *)storedPalettes + oneSource * 32 + iHere * 2);
        red = (colourHeld & 0x1f) + redChange;
        if (red > 31) {
            red = 31;
        }
        if (red < 0) {
            red = 0;
        }
        theNewGreen = (colourHeld >> 5 & 0x1f) + addGreen;
        if (theNewGreen > 31) {
            theNewGreen = 31;
        }
        if (theNewGreen < 0) {
            theNewGreen = 0;
        }
        blue = (colourHeld >> 10 & 0x1f) + blueChange;
        if (blue > 31) {
            blue = 31;
        }
        if (blue < 0) {
            blue = 0;
        }
        *(s16 *)((char *)storedPalettes + curTarget * 32 + iHere * 2) = blue * 0x400 | theNewGreen * 32 | red | colourHeld & 0x8000;
        if (!*(u16 *)((char *)storedPalettes + curTarget * 32 + iHere * 2) && colourHeld) {
            *(u16 *)((char *)storedPalettes + curTarget * 32 + iHere * 2) |= 0x8000;
        }
    }
    scriptPlace[currentEntity] += 11;
    return 0;
}

/* WHAT IT DOES: Opcode 0xEA: multiplies a run of palette entries by a colour.
 * HOW: Copies the entries from one stored palette to another and multiplies each of the three
 *      colours by a factor of which 64 stands for 1. The factors come as blue, green, red.
 *      Colours stop at 31, entries that are 0 are left out, and an entry that becomes 0 gets
 *      its top bit.
 * Entry: nothing; the arguments stand at the entity's script place.
 * Exit: 0. */
/* @implements 0x0061B6DB ff7 MultiplyPaletteColourOpcode */
int MultiplyPaletteColourOpcode(void)
{
    u16 packedColour;
    s16 i;
    u16 newGreen;
    s16 count;
    u8 targetHere;
    u16 greenFactor;
    u8 source;
    u16 curBlue;
    u16 ownRed;
    u16 scaleBlue;
    u16 redFactor;

    count = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 9) + 1;
    source = ReadFieldArgumentByte(1, 4);
    targetHere = ReadFieldArgumentByte(2, 5);
    scaleBlue = (u8)((int (*)(int, int))ReadFieldArgumentByte)(3, 6);
    greenFactor = (u8)((int (*)(int, int))ReadFieldArgumentByte)(4, 7);
    redFactor = ReadFieldArgumentByte(5, 8);
    for (i = 0; i < count; i++) {
        packedColour = *(s16 *)((char *)storedPalettes + source * 32 + i * 2);
        if (!packedColour) {
            continue;
        }
        ownRed = packedColour * 2 & 0x3f;
        ownRed = redFactor * ownRed >> 7;
        newGreen = packedColour >> 4 & 0x3f;
        newGreen = greenFactor * newGreen >> 7;
        curBlue = packedColour >> 9 & 0x3f;
        curBlue = scaleBlue * curBlue >> 7;
        if (curBlue > 31) {
            curBlue = 31;
        }
        if (newGreen > 31) {
            newGreen = 31;
        }
        if (ownRed > 31) {
            ownRed = 31;
        }
        *(s16 *)((char *)storedPalettes + targetHere * 32 + i * 2) = curBlue * 0x400 | newGreen * 32 | ownRed | packedColour & 0x8000;
        if (!*(u16 *)((char *)storedPalettes + targetHere * 32 + i * 2)) {
            *(u16 *)((char *)storedPalettes + targetHere * 32 + i * 2) |= 0x8000;
        }
    }
    scriptPlace[currentEntity] += 10;
    return 0;
}

/* WHAT IT DOES: Opcode 0xDF: multiplies a part of a palette by a colour, from a given entry on.
 * HOW: The same as MultiplyPaletteColourOpcode, but the first entry is an argument too. Copies
 *      the entries from one stored palette to another and multiplies each of the three colours
 *      by a factor of which 64 stands for 1. The factors come as blue, green, red. Colours stop
 *      at 31, entries that are 0 are left out, and an entry that becomes 0 gets its top bit.
 * Entry: nothing; the arguments stand at the entity's script place.
 * Exit: 0. */
/* @implements 0x0061B93E ff7 MultiplyPalettePartColourOpcode */
int MultiplyPalettePartColourOpcode(void)
{
    u16 packedColour;
    s16 i;
    u16 newGreen;
    s16 count;
    u8 targetHere;
    u16 greenFactor;
    u8 source;
    u16 curBlue;
    u16 ownRed;
    u16 scaleBlue;
    u16 redFactor;
    s16 thisStart;

    count = ReadFieldArgumentByte(6, 10) + 1;
    source = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    targetHere = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
    thisStart = (u8)((int (*)(int, int))ReadFieldArgumentByte)(1, 6);
    scaleBlue = ReadFieldArgumentByte(2, 7);
    greenFactor = (u8)((int (*)(int, int))ReadFieldArgumentByte)(3, 8);
    redFactor = (u8)((int (*)(int, int))ReadFieldArgumentByte)(4, 9);
    count += thisStart;
    for (i = thisStart; i < count; i++) {
        packedColour = *(s16 *)((char *)storedPalettes + source * 32 + i * 2);
        if (!packedColour) {
            continue;
        }
        ownRed = packedColour * 2 & 0x3f;
        ownRed = redFactor * ownRed >> 7;
        newGreen = packedColour >> 4 & 0x3f;
        newGreen = greenFactor * newGreen >> 7;
        curBlue = packedColour >> 9 & 0x3f;
        curBlue = scaleBlue * curBlue >> 7;
        if (curBlue > 31) {
            curBlue = 31;
        }
        if (newGreen > 31) {
            newGreen = 31;
        }
        if (ownRed > 31) {
            ownRed = 31;
        }
        *(s16 *)((char *)storedPalettes + targetHere * 32 + i * 2) = curBlue * 0x400 | newGreen * 32 | ownRed | packedColour & 0x8000;
        if (!*(u16 *)((char *)storedPalettes + targetHere * 32 + i * 2)) {
            *(u16 *)((char *)storedPalettes + targetHere * 32 + i * 2) |= 0x8000;
        }
    }
    scriptPlace[currentEntity] += 11;
    return 0;
}

/* WHAT IT DOES: Gives the player the control of the first character of the party.
 * HOW: Finds the entity that stands for him and its model. Nothing changes when one of them is
 *      missing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0061BBD7 ff7 GivePlayerToFirstMember */
void GivePlayerToFirstMember(void)
{
    u8 member;
    s16 entity;

    member = fieldParty[0];
    if (member == 255) {
    } else {
        entity = characterEntity[member];
        if (entity == 255) {
        } else if (entityModel[entity] != 255) {
            fieldState->playerSlot = entityModel[entity];
        }
    }
}

/* WHAT IT DOES: Opcode 0xA0: says which character the entity stands for.
 * HOW: The first character of the party becomes the player. The model of anybody else, in the
 *      party or not, is hidden and can neither block the way nor be spoken to.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061BC47 ff7 SetEntityCharacterOpcode */
int SetEntityCharacterOpcode(void)
{
    int place;
    u8 character;

    character = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    characterEntity[character] = currentEntity;
    for (place = 0; place < 3; place++) {
        if (fieldParty[place] == character) {
            if (place) {
                scriptModels[entityModel[currentEntity]].visible = 0;
                scriptModels[entityModel[currentEntity]].solidOff = 1;
                scriptModels[entityModel[currentEntity]].talkOff = 1;
            } else {
                fieldState->playerSlot = entityModel[currentEntity];
            }
            scriptPlace[currentEntity] += 2;
            return 0;
        }
    }
    characterEntity[character] = currentEntity;
    scriptModels[entityModel[currentEntity]].visible = 0;
    scriptModels[entityModel[currentEntity]].solidOff = 1;
    scriptModels[entityModel[currentEntity]].talkOff = 1;
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xC8: takes a character into the party.
 * HOW: A character who is there already changes nothing. Else he gets the first empty place, or
 *      the third one when the party is full. He also becomes one of the characters the player
 *      can use, and the party of the menu follows.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061BE05 ff7 AddPartyMemberOpcode */
int AddPartyMemberOpcode(void)
{
    int place;
    s16 theBit;
    u8 character;

    character = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    for (place = 0; place < 3; place++) {
        if (fieldParty[place] == character) {
            scriptPlace[currentEntity] += 2;
            GivePlayerToFirstMember();
            SyncMenuParty(0);
            return 0;
        }
    }
    for (place = 0; place < 3; place++) {
        if (fieldParty[place] == 255) {
            fieldParty[place] = character;
            if (character != 255) {
                theBit = character;
                availableCharacters |= 1 << theBit;
            }
            scriptPlace[currentEntity] += 2;
            GivePlayerToFirstMember();
            SyncMenuParty(1);
            return 0;
        }
    }
    fieldPartyThird = character;
    if (character != 255) {
        theBit = character;
        availableCharacters |= 1 << theBit;
    }
    scriptPlace[currentEntity] += 2;
    GivePlayerToFirstMember();
    SyncMenuParty(1);
    return 0;
}

/* WHAT IT DOES: Opcode 0xC9: takes a character out of the party.
 * HOW: His place becomes empty, and the party of the menu follows.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061BFB5 ff7 RemovePartyMemberOpcode */
int RemovePartyMemberOpcode(void)
{
    int place;
    u8 character;

    character = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    for (place = 0; place < 3; place++) {
        if (fieldParty[place] == character) {
            fieldParty[place] = 255;
            SyncMenuParty(1);
            GivePlayerToFirstMember();
            scriptPlace[currentEntity] += 2;
            return 0;
        }
    }
    SyncMenuParty(1);
    GivePlayerToFirstMember();
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xCA: sets the whole party from three plain bytes.
 * HOW: Collects the three and hands them on.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061C083 ff7 SetPartyOpcode */
int SetPartyOpcode(void)
{
    int place;
    u8 newMembers;

    for (place = 0; place < 3; place++) {
        *(u8 *)((char *)&newMembers + place) = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + place + 1);
    }
    SetFieldParty(&newMembers);
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x0A: sets the whole party from three variables.
 * HOW: Collects the three and hands them on.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061C100 ff7 SetPartyFromVariablesOpcode */
int SetPartyFromVariablesOpcode(void)
{
    int place;
    u8 newMembers;

    for (place = 0; place < 3; place++) {
        *(u8 *)((char *)&newMembers + place) = ReadFieldArgumentByte(place + 1, place + 3);
    }
    SetFieldParty(&newMembers);
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Opcode 0x0B: puts the three characters of the party into variables.
 * HOW: An empty place is 255.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061C172 ff7 GetPartyOpcode */
int GetPartyOpcode(void)
{
    int place;

    for (place = 0; place < 3; place++) {
        WriteFieldVariableByte(place + 1, place + 3, fieldParty[place]);
    }
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Sets the three places of the party.
 * HOW: A wanted place of 255 is left open: it is filled with one of the old members who is not
 *      named. 254 makes a place empty. Everybody in the new party becomes a character the
 *      player can use. The party of the menu follows, and the player gets the first character.
 * Entry: the three wanted characters.
 * Exit: nothing; the list is changed too. */
/* @implements 0x0061C1DA ff7 SetFieldParty */
void SetFieldParty(u8 *members)
{
    int oldPlace;
    int place;
    s16 theBit;

    for (place = 0; place < 3; place++) {
        if (members[place] == 255) {
            continue;
        }
        for (oldPlace = 0; oldPlace < 3; oldPlace++) {
            if (members[place] == fieldParty[oldPlace]) {
                fieldParty[oldPlace] = 255;
            }
        }
    }
    for (place = 0; place < 3; place++) {
        if (fieldParty[place] == 255) {
            continue;
        }
        for (oldPlace = 0; oldPlace < 3; oldPlace++) {
            if (members[oldPlace] == 255) {
                members[oldPlace] = fieldParty[place];
                oldPlace = 3;
            }
        }
    }
    for (place = 0; place < 3; place++) {
        if (members[place] == 254) {
            members[place] = 255;
        }
        fieldParty[place] = members[place];
        if (members[place] != 255) {
            theBit = members[place];
            availableCharacters |= 1 << theBit;
        }
    }
    SyncMenuParty(1);
    GivePlayerToFirstMember();
}

/* WHAT IT DOES: Finds out in what two lists of three characters differ.
 * HOW: Fills both answers with 255 and then looks for each character of one list in the other.
 * Entry: first list, second list, where the characters go that only the second has, where those
 *        go that only the first has.
 * Exit: nothing; both answers are set. */
/* @implements 0x0061C351 ff7 ComparePartyLists */
void ComparePartyLists(u8 *firstList, u8 *secondList, u8 *onlyInSecond, u8 *onlyInFirst)
{
    int found;
    int k;
    int j;
    int i;

    found = 0;
    for (k = 0; k < 3; k++) {
        onlyInSecond[k] = 255;
        onlyInFirst[k] = 255;
    }
    k = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3 && !found; j++) {
            if (secondList[i] == firstList[j]) {
                found = 1;
            }
        }
        if (!found) {
            onlyInSecond[k] = secondList[i];
            k++;
        }
        found = 0;
    }
    k = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3 && !found; j++) {
            if (firstList[i] == secondList[j]) {
                found = 1;
            }
        }
        if (!found) {
            onlyInFirst[k] = firstList[i];
            k++;
        }
        found = 0;
    }
}

/* WHAT IT DOES: Makes the party of the menu the same as the party of the field.
 * HOW: Those who left are taken out and the new ones get the empty places, so that the others
 *      keep theirs. Marks that the values of the party have to be worked out again.
 * Entry: a mark that is not used.
 * Exit: nothing. */
/* @implements 0x0061C49A ff7 SyncMenuParty */
void SyncMenuParty(int isChanged)
{
    int theAdded;
    int removed;

    ComparePartyLists(&partyMembers[0], &fieldParty[0], (u8 *)&theAdded, (u8 *)&removed);
    RemoveFromPartyList(&partyMembers[0], (u8 *)&removed);
    AddToPartyList(&partyMembers[0], (u8 *)&theAdded);
    isPartyChanged = 1;
}

/* WHAT IT DOES: Makes the party of the field the same as the party of the menu.
 * HOW: Those who left are taken out and the new ones get the empty places, so that the others
 *      keep theirs.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0061C4E7 ff7 SyncFieldParty */
void SyncFieldParty(void)
{
    int theAdded;
    int removed;

    ComparePartyLists(&fieldParty[0], &partyMembers[0], (u8 *)&theAdded, (u8 *)&removed);
    RemoveFromPartyList(&fieldParty[0], (u8 *)&removed);
    AddToPartyList(&fieldParty[0], (u8 *)&theAdded);
}

/* WHAT IT DOES: Takes characters out of a list of three.
 * HOW: Each place that holds one of them becomes 255.
 * Entry: the list, the three characters to take out.
 * Exit: nothing; the list is changed. */
/* @implements 0x0061C52D ff7 RemoveFromPartyList */
void RemoveFromPartyList(u8 *members, u8 *removed)
{
    int j;
    int i;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (removed[i] == members[j]) {
                members[j] = 255;
            }
        }
    }
}

/* WHAT IT DOES: Puts characters into the empty places of a list of three.
 * HOW: Each one gets the first place that holds 255.
 * Entry: the list, the three characters to add.
 * Exit: nothing; the list is changed. */
/* @implements 0x0061C58C ff7 AddToPartyList */
void AddToPartyList(u8 *members, u8 *added)
{
    int placed;
    int j;
    int i;

    placed = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3 && !placed; j++) {
            if (members[j] == 255) {
                members[j] = added[i];
                placed = 1;
            }
        }
        placed = 0;
    }
}

/* WHAT IT DOES: Opcode 0xCB: goes on with the next opcode when a character is in the party,
 *      else jumps ahead.
 * HOW: The jump is one byte, counted from its own place.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061C606 ff7 IfInPartyOpcode */
int IfInPartyOpcode(void)
{
    int place;
    u8 character;

    character = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    for (place = 0; place < 3; place++) {
        if (fieldParty[place] == character) {
            scriptPlace[currentEntity] += 3;
            return 0;
        }
    }
    scriptPlace[currentEntity] += *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) + 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xCC: goes on with the next opcode when a character can be used by the
 *      player, else jumps ahead.
 * HOW: The jump is one byte, counted from its own place.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061C6CE ff7 IfAvailableOpcode */
int IfAvailableOpcode(void)
{
    s16 character;

    character = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    if (availableCharacters & 1 << character) {
        scriptPlace[currentEntity] += 3;
        return 0;
    }
    scriptPlace[currentEntity] += *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) + 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xCD: says whether a character can be used by the player.
 * HOW: A character who is taken away also leaves the party of the field; the party of the menu
 *      is not touched.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061C782 ff7 SetAvailableOpcode */
int SetAvailableOpcode(void)
{
    s16 isAvailable;
    s16 place;
    s16 character;

    isAvailable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    character = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (isAvailable) {
        availableCharacters |= 1 << character;
    } else {
        availableCharacters &= 1 << character ^ 0xffff;
        for (place = 0; place < 3; place++) {
            if (fieldParty[place] == character) {
                fieldParty[place] = 255;
            }
        }
    }
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0xCE: locks a character, so that the player cannot move him in or out of
 *      the party in the PHS menu.
 * HOW: Sets his bit.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061C877 ff7 LockCharacterOpcode */
int LockCharacterOpcode(void)
{
    s16 character;

    character = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    lockedCharacters |= 1 << character;
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xCF: frees a character who was locked in or out of the party.
 * HOW: Clears his bit.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061C8DF ff7 UnlockCharacterOpcode */
int UnlockCharacterOpcode(void)
{
    s16 character;

    character = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    lockedCharacters &= 1 << character ^ 0xffff;
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0xC7: says whether others can walk through the model.
 * HOW: Stores the argument; nonzero lets them. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061C94D ff7 SwitchSolidOpcode */
int SwitchSolidOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].solidOff = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x6A: changes the height above the player that the view follows.
 * HOW: Kind 0 sets it at once; any other kind stores the present and the wanted height, the
 *      frames and the kind, and the change is made elsewhere. The script does not wait for it.
 * Entry: nothing.
 * Exit: 0 for a change at once, else 1, so that the entity's turn ends. */
/* @implements 0x0061C9CC ff7 SetFocusHeightOpcode */
int SetFocusHeightOpcode(void)
{
    switch (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6)) {
    case 0:
        fieldState->focusHeight = ReadFieldArgumentWord(1, 2);
        fieldState->focusSteps = 0;
        fieldState->focusStep = 0;
        fieldState->focusMode = 0;
        fieldState->focusFrom = 0;
        fieldState->focusTo = 0;
        scriptPlace[currentEntity] += 7;
        return 0;
        break;
    default:
        fieldState->focusFrom = fieldState->focusHeight;
        fieldState->focusTo = ReadFieldArgumentWord(1, 2);
        fieldState->focusSteps = ReadFieldArgumentWord(2, 4);
        fieldState->focusMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6);
        fieldState->focusStep = 0;
        scriptPlace[currentEntity] += 7;
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0x08: lets the second and the third member of the party walk to the
 *      first and vanish.
 * HOW: Runs the walk of both in each frame until both are done. Meanwhile the player is locked,
 *      stands still and does not block the way, and only this entity's script runs among those
 *      that take part. At the end the steps are cleared, the first character blocks the way
 *      again and the lock is as the script had it. An empty place in the party counts as done.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061CB02 ff7 GatherPartyOpcode */
int GatherPartyOpcode(void)
{
    s16 theIsThirdDone;
    s16 place;
    s16 leaderEntity;
    u8 character;

    partyGatherEntity = currentEntity;
    character = savedPartySecond;
    if (character != 255) {
        leaderEntity = GatherPartyMember(characterEntity[character], *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1));
    } else {
        leaderEntity = 1;
    }
    character = fieldPartyThird;
    if (character != 255) {
        theIsThirdDone = GatherPartyMember(characterEntity[character], *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1));
    } else {
        theIsThirdDone = 1;
    }
    if (leaderEntity && theIsThirdDone) {
        for (place = 0; place < 3; place++) {
            character = fieldParty[place];
            if (character == 255) {
                continue;
            }
            partyGatherStep[characterEntity[character]] = 0;
            if (!place) {
                leaderEntity = characterEntity[character];
                if (leaderEntity != 255) {
                    scriptModels[entityModel[leaderEntity]].solidOff = 0;
                }
            }
        }
        fieldState->playerLocked = scriptLocksPlayer;
        partyGatherEntity = 255;
        scriptPlace[currentEntity] += 2;
        return 0;
    }
    fieldState->playerLocked = 1;
    character = fieldParty[0];
    if (character != 255) {
        leaderEntity = characterEntity[character];
        if (leaderEntity != 255) {
            partyGatherStep[leaderEntity] = 1;
            scriptModels[entityModel[leaderEntity]].moveMode = 0;
            scriptModels[entityModel[leaderEntity]].moveState = 0;
            scriptModels[entityModel[leaderEntity]].solidOff = 1;
        }
    }
    return 1;
}

/* WHAT IT DOES: Opcode 0x09: lets the second and the third member of the party step out of the
 *      first and walk to their places.
 * HOW: Each has a place, a direction at the end and the frames of the walk among the arguments.
 *      Meanwhile the player is locked, stands still and does not block the way, and only this
 *      entity's script runs among those that take part. At the end the steps are cleared, the
 *      first character blocks the way again and the lock is as the script had it. An empty
 *      place in the party counts as done.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061CD7C ff7 SpreadPartyOpcode */
int SpreadPartyOpcode(void)
{
    s16 theIsThirdDone;
    s16 place;
    s16 leaderEntity;
    u8 character;

    partyGatherEntity = currentEntity;
    character = savedPartySecond;
    if (character == 255) {
        leaderEntity = 1;
    } else {
        leaderEntity = SpreadPartyMember(characterEntity[character], ((int (*)(int, int))ReadFieldArgumentWord)(1, 4), ((int (*)(int, int))ReadFieldArgumentWord)(2, 6), ((int (*)(int, int))ReadFieldArgumentByte)(3, 8), *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 14));
    }
    character = fieldPartyThird;
    if (character == 255) {
        theIsThirdDone = 1;
    } else {
        theIsThirdDone = SpreadPartyMember(characterEntity[character], ((int (*)(int, int))ReadFieldArgumentWord)(4, 9), ((int (*)(int, int))ReadFieldArgumentWord)(5, 11), ((int (*)(int, int))ReadFieldArgumentByte)(6, 13), *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 14));
    }
    if (leaderEntity && theIsThirdDone) {
        for (place = 0; place < 3; place++) {
            character = fieldParty[place];
            if (character == 255) {
                continue;
            }
            partyGatherStep[characterEntity[character]] = 0;
            if (!place) {
                leaderEntity = characterEntity[character];
                if (leaderEntity != 255) {
                    scriptModels[entityModel[leaderEntity]].solidOff = 0;
                }
            }
        }
        fieldState->playerLocked = scriptLocksPlayer;
        partyGatherEntity = 255;
        scriptPlace[currentEntity] += 15;
        return 0;
    }
    fieldState->playerLocked = 1;
    character = fieldParty[0];
    if (character != 255) {
        leaderEntity = characterEntity[character];
        if (leaderEntity != 255) {
            partyGatherStep[leaderEntity] = 1;
            scriptModels[entityModel[leaderEntity]].moveMode = 0;
            scriptModels[entityModel[leaderEntity]].moveState = 0;
            scriptModels[entityModel[leaderEntity]].solidOff = 1;
        }
    }
    return 1;
}

/* WHAT IT DOES: Lets one member of the party walk to the first one and vanish.
 * HOW: Four steps, kept for each entity: 0 starts the turn towards the first member, 2 waits
 *      for the turn and starts the walk, 1 waits for the end of the walk, then hides the model
 *      and lets others walk through it, 3 is done.
 * Entry: entity of the member, frames of the walk.
 * Exit: 1 when done, or when somebody has no entity; else 0. */
/* @implements 0x0061D044 ff7 GatherPartyMember */
int GatherPartyMember(s16 entity, s16 walkFrames)
{
    u8 goalDirection;
    s16 leaderEntity;
    u8 thisFirstCharacter;
    int leaderPoint[4];
    int distance;
    int ownOwnPoint[4];

    thisFirstCharacter = fieldParty[0];
    if (thisFirstCharacter == 255) {
        return 1;
    }
    leaderEntity = characterEntity[thisFirstCharacter];
    if (leaderEntity == 255 || entity == 255) {
        return 1;
    }
    switch (partyGatherStep[entity]) {
    case 0:
        SetFieldPoint((FieldPoint *)ownOwnPoint, scriptModels[entityModel[entity]].x >> 12, scriptModels[entityModel[entity]].y >> 12, scriptModels[entityModel[entity]].z >> 12);
        SetFieldPoint((FieldPoint *)leaderPoint, scriptModels[entityModel[leaderEntity]].x >> 12, scriptModels[entityModel[leaderEntity]].y >> 12, scriptModels[entityModel[leaderEntity]].z >> 12);
        goalDirection = GetFieldDirection((FieldPoint *)ownOwnPoint, (FieldPoint *)leaderPoint, &distance);
        StartPartyTurn(entity, scriptModels[entityModel[entity]].direction, goalDirection);
        partyGatherStep[entity] = 2;
        break;
    case 1:
        if (EndPartyWalk(entity)) {
            scriptModels[entityModel[entity]].solidOff = 1;
            scriptModels[entityModel[entity]].talkOff = 1;
            scriptModels[entityModel[entity]].visible = 0;
            partyGatherStep[entity] = 3;
            return 1;
        }
        break;
    case 2:
        if (EndPartyTurn(entity)) {
            StartPartyWalk(entity, scriptModels[entityModel[leaderEntity]].x >> 12, scriptModels[entityModel[leaderEntity]].y >> 12, walkFrames, 0);
            partyGatherStep[entity] = 1;
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Lets one member of the party walk from the first one to a place.
 * HOW: Four steps, kept for each entity: 0 starts the walk at the place of the first member, 1
 *      waits for its end, makes the model solid again and starts the turn, 2 waits for the
 *      turn, 3 is done.
 * Entry: entity of the member, place across and along, direction at the end, frames of the
 *        walk.
 * Exit: 1 when done, or when nobody stands for the character; else 0. */
/* @implements 0x0061D2F9 ff7 SpreadPartyMember */
int SpreadPartyMember(s16 entity, s16 goalX, s16 goalY, u8 goalDirection, s16 walkFrames)
{
    if (entity == 255) {
        return 1;
    }
    switch (partyGatherStep[entity]) {
    case 0:
        StartPartyWalk(entity, goalX, goalY, walkFrames, 1);
        partyGatherStep[entity] = 1;
        break;
    case 1:
        if (EndPartyWalk(entity)) {
            scriptModels[entityModel[entity]].solidOff = 0;
            scriptModels[entityModel[entity]].talkOff = 0;
            StartPartyTurn(entity, scriptModels[entityModel[entity]].direction, goalDirection);
            partyGatherStep[entity] = 2;
        }
        break;
    case 2:
        if (EndPartyTurn(entity)) {
            partyGatherStep[entity] = 3;
            return 1;
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Starts the walk of a member of the party that gathers or spreads.
 * HOW: Shows the model and lets others walk through it. The speed is worked out from the
 *      distance and the frames, and the old one is kept for the end. Picks the running
 *      animation for a speed over 1536, else the walking one. Here the scale of the models is
 *      not used.
 * Entry: entity of the member, place across and along, frames, nonzero to start at the place of
 *        the first member.
 * Exit: nothing. */
/* @implements 0x0061D429 ff7 StartPartyWalk */
void StartPartyWalk(s16 entity, s16 goalXArg, s16 goalYArg, s16 walkFrames, s16 startsAtLeader)
{
    s16 theLeader;
    u8 theCharacter;
    int goalPoint[4];
    int range;
    int ownPoint[4];

    theCharacter = fieldParty[0];
    if (theCharacter == 255) {
    } else {
        theLeader = characterEntity[theCharacter];
        if (theLeader == 255) {
        } else {
            scriptModels[entityModel[entity]].visible = 1;
            scriptModels[entityModel[entity]].solidOff = 1;
            scriptModels[entityModel[entity]].talkOff = 1;
            if (startsAtLeader) {
                scriptModels[entityModel[entity]].x = scriptModels[entityModel[theLeader]].x;
                scriptModels[entityModel[entity]].y = scriptModels[entityModel[theLeader]].y;
                scriptModels[entityModel[entity]].z = scriptModels[entityModel[theLeader]].z;
                scriptModels[entityModel[entity]].triangle = *(s16 *)&scriptModels[entityModel[theLeader]].triangle;
            }
            scriptModels[entityModel[entity]].moveRange = 0;
            scriptModels[entityModel[entity]].keepsFacing = 0;
            scriptModels[entityModel[entity]].goalX = goalXArg << 12;
            scriptModels[entityModel[entity]].goalY = goalYArg << 12;
            partyWalkSpeeds[entityModel[entity]] = scriptModels[entityModel[entity]].moveSpeed;
            SetFieldPoint((FieldPoint *)ownPoint, scriptModels[entityModel[entity]].x >> 12, scriptModels[entityModel[entity]].y >> 12, scriptModels[entityModel[entity]].z >> 12);
            SetFieldPoint((FieldPoint *)goalPoint, goalXArg, goalYArg, scriptModels[entityModel[entity]].z >> 12);
            GetFieldDirection((FieldPoint *)ownPoint, (FieldPoint *)goalPoint, &range);
            scriptModels[entityModel[entity]].moveSpeed = range * 256 / walkFrames;
            if (scriptModels[entityModel[entity]].moveSpeed > 0x600) {
                if (scriptModels[entityModel[entity]].anim != 2) {
                    scriptModels[entityModel[entity]].anim = 2;
                    scriptModels[entityModel[entity]].animSpeed = 16;
                    scriptModels[entityModel[entity]].animFrame = 0;
                    if (fieldModels) {
                        SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[entity] * 400), scriptModels[entityModel[entity]].anim);
                        scriptModels[entityModel[entity]].lastFrame = fieldModels[entityModel[entity]].scene->frameCount - 1;
                    }
                }
            } else if (scriptModels[entityModel[entity]].anim != 1) {
                scriptModels[entityModel[entity]].anim = 1;
                scriptModels[entityModel[entity]].animSpeed = 16;
                scriptModels[entityModel[entity]].animFrame = 0;
                if (fieldModels) {
                    SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[entity] * 400), scriptModels[entityModel[entity]].anim);
                    scriptModels[entityModel[entity]].lastFrame = fieldModels[entityModel[entity]].scene->frameCount - 1;
                }
            }
            modelAnimState[entityModel[entity]] = 1;
            scriptModels[entityModel[entity]].moveMode = 1;
            scriptModels[entityModel[entity]].moveState = 0;
        }
    }
}

/* WHAT IT DOES: Looks whether the walk of a party member is over and ends it.
 * HOW: Clears the movement, lets the model stand and puts its old speed back.
 * Entry: entity of the member.
 * Exit: 1 when the walk is over, else 0. */
/* @implements 0x0061D9EA ff7 EndPartyWalk */
int EndPartyWalk(s16 entity)
{
    if (scriptModels[entityModel[entity]].moveState == 2) {
        scriptModels[entityModel[entity]].moveMode = 0;
        scriptModels[entityModel[entity]].moveState = 0;
        modelAnimState[entityModel[entity]] = 0;
        scriptModels[entityModel[entity]].moveSpeed = partyWalkSpeeds[entityModel[entity]];
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Starts the turn of a member of the party that gathers or spreads.
 * HOW: Sixteen frames with a slow start and end, always the shorter way round; the goal is
 *      moved by a full turn of 256 where needed.
 * Entry: entity of the member, present direction, wanted direction.
 * Exit: nothing. */
/* @implements 0x0061DA9C ff7 StartPartyTurn */
void StartPartyTurn(s16 entity, u8 fromDirection, u8 toDirection)
{
    s16 turn;

    if (entityModel[entity] == 255) {
    } else {
        scriptModels[entityModel[entity]].turnFrom = fromDirection;
        scriptModels[entityModel[entity]].turnMode = 2;
        scriptModels[entityModel[entity]].turnStep = 0;
        scriptModels[entityModel[entity]].turnSteps = 16;
        scriptModels[entityModel[entity]].turnTo = toDirection;
        turn = scriptModels[entityModel[entity]].turnTo - scriptModels[entityModel[entity]].turnFrom;
        if (turn < 0) {
            turn ^= 0xffff;
            turn++;
        }
        if (turn > 128) {
            if (scriptModels[entityModel[entity]].turnTo > scriptModels[entityModel[entity]].turnFrom) {
                scriptModels[entityModel[entity]].turnTo += 0xff00;
            } else {
                scriptModels[entityModel[entity]].turnTo += 256;
            }
        }
    }
}

/* WHAT IT DOES: Looks whether the turn of a party member is over and ends it.
 * HOW: Clears the counters of the turn. A member without a model counts as done.
 * Entry: entity of the member.
 * Exit: 1 when the turn is over, else 0. */
/* @implements 0x0061DC7E ff7 EndPartyTurn */
int EndPartyTurn(s16 entity)
{
    if (entityModel[entity] == 255) {
        return 1;
    }
    if (scriptModels[entityModel[entity]].turnMode == 3) {
        scriptModels[entityModel[entity]].turnMode = 0;
        scriptModels[entityModel[entity]].turnStep = 0;
        scriptModels[entityModel[entity]].turnSteps = 0;
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Opcode 0x6B: starts a fade of the screen.
 * HOW: Stores the kind, the speed, the three colours and the value the fade starts at; the
 *      kinds 1, 5, 7 and 9 start one higher and run down to 0, the kinds 2, 6, 8 and 10 run up
 *      to 255. Kinds 1 and 2 tint the field in place of covering it when one of the colours
 *      lies between 20 and 220. Kinds 7 and 8 keep the tint afterwards. Three fields are told
 *      apart: in 332 and 720 a fade of kind 1 in pure white, and in 139 one of kind 2 with 250
 *      for all three colours, are left out.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061DD24 ff7 FadeScreenOpcode */
int FadeScreenOpcode(void)
{
    fieldState->fadeMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7);
    switch (fieldState->fadeMode) {
    case 0:
        break;
    case 1:
    case 5:
    case 7:
    case 9:
        fieldState->fadeAmount = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 8) + 1;
        break;
    case 2:
    case 6:
    case 8:
    case 10:
        fieldState->fadeAmount = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 8);
    }
    fieldState->fadeSpeed = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 6);
    fieldState->fadeRed = ReadFieldArgumentByte(1, 3);
    fieldState->fadeGreen = ReadFieldArgumentByte(2, 4);
    fieldState->fadeBlue = ReadFieldArgumentByte(4, 5);
    if ((fieldState->fadeMode == 1 || fieldState->fadeMode == 2) && ((fieldState->fadeRed < 220 && fieldState->fadeRed > 20) || ((fieldState->fadeGreen < 220 && fieldState->fadeGreen > 20) || (fieldState->fadeBlue < 220 && fieldState->fadeBlue > 20)))) {
        fadeTintsField = 1;
    }
    if ((fieldNumber == 332 || fieldNumber == 720) && (fieldState->fadeMode == 1 && (fieldState->fadeRed == 255 && (fieldState->fadeGreen == 255 && fieldState->fadeBlue == 255)))) {
        fieldState->fadeMode = 0;
    }
    if (fieldNumber == 139 && (fieldState->fadeMode == 2 && (fieldState->fadeRed == 250 && (fieldState->fadeGreen == 250 && fieldState->fadeBlue == 250)))) {
        fieldState->fadeMode = 0;
    }
    if (fieldState->fadeMode == 7 || fieldState->fadeMode == 8) {
        fadeTintsFieldKeep = 1;
    }
    scriptPlace[currentEntity] += 9;
    return 0;
}

/* WHAT IT DOES: Opcode 0x25: starts a fade of the screen from its present colour to another.
 * HOW: Stores the kind, the three colours to end at and the frames, and starts at 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061E009 ff7 FadeToColourOpcode */
int FadeToColourOpcode(void)
{
    fieldState->fadeMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    fieldState->fadeGoalRed = ReadFieldArgumentByte(1, 4);
    fieldState->fadeGoalGreen = ReadFieldArgumentByte(2, 5);
    fieldState->fadeGoalBlue = ReadFieldArgumentByte(3, 6);
    fieldState->fadeAmount = 0;
    fieldState->fadeSpeed = ReadFieldArgumentWord(4, 7);
    scriptPlace[currentEntity] += 9;
    return 0;
}

/* WHAT IT DOES: Opcode 0x6C: waits until the fade is over.
 * HOW: Kinds 1, 5, 7 and 9 end at 0, kinds 2, 6, 8 and 10 at 255, and a fade between two
 *      colours when it has reached its number of frames. Kinds 0 and 4 are not waited for.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061E0CC ff7 WaitForFadeOpcode */
int WaitForFadeOpcode(void)
{
    switch (fieldState->fadeMode) {
    case 0:
    case 4:
        scriptPlace[currentEntity]++;
        return 0;
        break;
    case 1:
    case 5:
    case 7:
    case 9:
        if (!fieldState->fadeAmount) {
            scriptPlace[currentEntity]++;
            return 0;
            break;
        }
        return 1;
        break;
    case 2:
    case 6:
    case 8:
    case 10:
        if (fieldState->fadeAmount >= 255) {
            scriptPlace[currentEntity]++;
            return 0;
            break;
        }
        return 1;
        break;
    default:
        if (fieldState->fadeAmount == fieldState->fadeSpeed) {
            scriptPlace[currentEntity]++;
            return 0;
            break;
        }
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0x6D: closes a triangle of the walkmesh for walking, or opens it again.
 * HOW: One bit for each triangle in the state of the field; nonzero closes it.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061E20F ff7 LockTriangleOpcode */
int LockTriangleOpcode(void)
{
    s16 bit;
    s16 thisByteIndex;
    s16 triangle;

    triangle = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    triangle |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 256;
    thisByteIndex = triangle / 8;
    bit = triangle % 8;
    if (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3)) {
        *(u8 *)((char *)fieldState + thisByteIndex + 178) |= 1 << bit;
    } else {
        *(u8 *)((char *)fieldState + thisByteIndex + 178) &= 1 << bit ^ 0xff;
    }
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x56: puts the colour of one corner of the windows into three variables.
 * HOW: Three bytes for each corner.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061E336 ff7 GetWindowColourOpcode */
int GetWindowColourOpcode(void)
{
    s16 corner;

    corner = ReadFieldArgumentByte(1, 3);
    corner *= 3;
    WriteFieldVariableByte(2, 4, chosenWindowRed[corner]);
    WriteFieldVariableByte(3, 5, chosenWindowGreen[corner]);
    WriteFieldVariableByte(4, 6, chosenWindowBlue[corner]);
    scriptPlace[currentEntity] += 7;
    return 0;
}

/* WHAT IT DOES: Opcode 0x57: sets the colour of one corner of the windows.
 * HOW: Three bytes for each corner; the player's own choice is overwritten.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061E3C9 ff7 SetWindowColourOpcode */
int SetWindowColourOpcode(void)
{
    s16 corner;

    corner = ReadFieldArgumentByte(1, 3);
    corner *= 3;
    chosenWindowRed[corner] = ReadFieldArgumentByte(2, 4);
    chosenWindowGreen[corner] = ReadFieldArgumentByte(3, 5);
    chosenWindowBlue[corner] = ReadFieldArgumentByte(4, 6);
    scriptPlace[currentEntity] += 7;
    return 0;
}

/* WHAT IT DOES: Opcode 0x6E: puts the number of the field the player came from into a variable.
 * HOW: Reads it from the state of the field.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061E458 ff7 GetPreviousFieldOpcode */
int GetPreviousFieldOpcode(void)
{
    ((int (*)(int, int, s16))WriteFieldVariableWord)(2, 2, fieldState->previousField);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x5E: starts or stops the shaking of the screen.
 * HOW: Bit 0 of the plain byte is for the shaking across and bit 1 for the one up and down;
 *      each has a size and the frames of one shake. A bit that is not set stops that shaking.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061E499 ff7 ShakeScreenOpcode */
int ShakeScreenOpcode(void)
{
    s16 directions;

    directions = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    if (directions & 1) {
        fieldState->shakeXOn = 1;
        fieldState->shakeXSize = ReadFieldArgumentByte(1, 4);
        fieldState->shakeXSteps = ReadFieldArgumentByte(2, 5);
    } else {
        fieldState->shakeXOn = 0;
    }
    if (directions & 2) {
        fieldState->shakeYOn = 1;
        fieldState->shakeYSize = ReadFieldArgumentByte(3, 6);
        fieldState->shakeYSteps = ReadFieldArgumentByte(4, 7);
    } else {
        fieldState->shakeYOn = 0;
    }
    scriptPlace[currentEntity] += 8;
    return 0;
}

/* WHAT IT DOES: Opcode 0x58: gives the party a number of one item.
 * HOW: The number is packed above the item, from bit 9 on.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061E5A9 ff7 AddItemOpcode */
int AddItemOpcode(void)
{
    s16 stockEntry;

    stockEntry = ReadFieldArgumentByte(2, 4) * 512;
    stockEntry |= ReadFieldArgumentWord(1, 2);
    AddItem(stockEntry);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x59: takes a number of one item from the party.
 * HOW: The number is packed above the item, from bit 9 on.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061E612 ff7 TakeItemOpcode */
int TakeItemOpcode(void)
{
    s16 stockEntry;

    stockEntry = ReadFieldArgumentByte(2, 4) * 512;
    stockEntry |= ReadFieldArgumentWord(1, 2);
    TakeItem(stockEntry);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x5A: puts the number of one item the party has into a variable.
 * HOW: An item that is not there gives 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061E67B ff7 CountItemOpcode */
int CountItemOpcode(void)
{
    u16 stockEntry;

    stockEntry = ReadFieldArgumentWord(1, 2);
    stockEntry = FindItem(stockEntry);
    if (stockEntry == 0xffff) {
        stockEntry = 0;
    }
    WriteFieldVariableByte(2, 4, stockEntry >> 9 & 0x7f);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x0F: has a second number that chooses one of eleven actions.
 * HOW: 255 takes all 512 items away and 250 gives 99 of each, 249 gives one piece of each of
 *      the 80 numbers of materia, 254 clears the variables for a new game, 253 names a
 *      character after a text of the field, 252 locks the movies, 251 locks the battles, 245
 *      hides the pointing hand, 248 and 247 set and get the speed of the messages, turned round
 *      so that a larger number is faster, and 246 copies the name of a character to the start
 *      of one of the five blocks of saved variables, with 255 behind it. Any other number is
 *      skipped.
 * Entry: nothing; the arguments stand at the entity's script place.
 * Exit: 0. */
/* @implements 0x0061E6FC ff7 SpecialOpcode */
int SpecialOpcode(void)
{
    u16 thisBlockStart;
    u16 theLength;
    int index;
    u16 stockEntry;
    u8 *letters;

    switch ((u32)*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1)) {
    case 255:
        for (index = 0; index < 512; index++) {
            stockEntry = index;
            stockEntry |= 0xc600;
            TakeItem(stockEntry);
        }
        scriptPlace[currentEntity] += 2;
        return 0;
        break;
    case 254:
        ResetSavedVars();
        scriptPlace[currentEntity] += 2;
        return 0;
        break;
    case 253:
        SetCharacterNameFromText(*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2), *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3));
        scriptPlace[currentEntity] += 4;
        return 0;
        break;
    case 252:
        moviesLocked = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
        scriptPlace[currentEntity] += 3;
        return 0;
        break;
    case 251:
        battlesLocked = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
        scriptPlace[currentEntity] += 3;
        return 0;
        break;
    case 250:
        for (index = 0; index < 512; index++) {
            stockEntry = index;
            stockEntry |= 0xc600;
            AddItem(stockEntry);
        }
        scriptPlace[currentEntity] += 2;
        return 0;
        break;
    case 249:
        for (index = 0; index < 80; index++) {
            AddMateria(index);
        }
        scriptPlace[currentEntity] += 2;
        return 0;
        break;
    case 248:
        fieldMessageSpeed = 255 - ReadFieldArgumentByte(4, 3);
        scriptPlace[currentEntity] += 4;
        return 0;
        break;
    case 247:
        WriteFieldVariableByte(4, 3, 255 - fieldMessageSpeed);
        scriptPlace[currentEntity] += 4;
        return 0;
        break;
    case 246:
        letters = GetCharacterName(ReadFieldArgumentByte(3, 3));
        theLength = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5);
        thisBlockStart = 0;
        switch ((u32)(*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) & 0xf)) {
        case 15:
            thisBlockStart += 256;
        case 13:
            thisBlockStart += 256;
        case 11:
            thisBlockStart += 256;
        case 3:
            thisBlockStart += 256;
        }
        for (index = 0; index < theLength; index++) {
            *(u8 *)((char *)savedVars + thisBlockStart + index) = *letters;
            letters++;
        }
        *(u8 *)((char *)savedVars + thisBlockStart + index) = 255;
        scriptPlace[currentEntity] += 6;
        return 0;
        break;
    case 245:
        pointerHidden = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
        scriptPlace[currentEntity] += 3;
        return 0;
        break;
    default:
        scriptPlace[currentEntity] += 2;
        return 0;
    }
}

/* WHAT IT DOES: Opcode 0x2D: sets how fast one of the two moving layers of the background goes.
 * HOW: Layer 2 or 3, counted from 0, with a speed across and one up and down. Any other layer
 *      is ignored.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061EC1C ff7 SetLayerSpeedOpcode */
int SetLayerSpeedOpcode(void)
{
    switch (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2)) {
    case 2:
        fieldState->layer3SpeedX = ReadFieldArgumentWord(1, 3);
        fieldState->layer3SpeedY = ReadFieldArgumentWord(2, 5);
        break;
    case 3:
        fieldState->layer4SpeedX = ReadFieldArgumentWord(1, 3);
        fieldState->layer4SpeedY = ReadFieldArgumentWord(2, 5);
    }
    scriptPlace[currentEntity] += 7;
    return 0;
}

/* WHAT IT DOES: Opcode 0x2C: sets the depth of one of the two moving layers of the background.
 * HOW: Layer 2 or 3, counted from 0. Any other layer is ignored.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061ECDB ff7 SetLayerDepthOpcode */
int SetLayerDepthOpcode(void)
{
    switch (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2)) {
    case 2:
        fieldState->layer3Depth = ReadFieldArgumentWord(1, 3);
        break;
    case 3:
        fieldState->layer4Depth = ReadFieldArgumentWord(1, 3);
    }
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x5B: gives the party a piece of materia.
 * HOW: The four bytes of the materia are read one by one, lowest first: its number and its
 *      ability points. A saved variable is set to 1 when there is no room for it, else to 0.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061ED68 ff7 AddMateriaOpcode */
int AddMateriaOpcode(void)
{
    int materia;
    int leftOver;

    materia = ReadFieldArgumentByte(1, 3);
    materia |= ReadFieldArgumentByte(2, 4) * 256;
    materia |= ReadFieldArgumentByte(3, 5) << 16;
    materia |= ReadFieldArgumentByte(4, 6) << 24;
    leftOver = AddMateria(materia);
    if (leftOver == -1) {
        savedMateriaHadNoRoom = 0;
    } else {
        savedMateriaHadNoRoom = 1;
    }
    scriptPlace[currentEntity] += 7;
    return 0;
}

/* WHAT IT DOES: Opcode 0x5C: asks for a piece of materia to be taken from the party.
 * HOW: The four bytes of the materia are read one by one, lowest first: its number and its
 *      ability points. The routine it calls does nothing in this version, so nothing is taken.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061EE24 ff7 TakeMateriaOpcode */
int TakeMateriaOpcode(void)
{
    int materia;

    materia = ReadFieldArgumentByte(1, 3);
    materia |= ReadFieldArgumentByte(2, 4) * 256;
    materia |= ReadFieldArgumentByte(3, 5) << 16;
    materia |= ReadFieldArgumentByte(4, 6) << 24;
    TakeMateria(materia, *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7));
    scriptPlace[currentEntity] += 8;
    return 0;
}

/* WHAT IT DOES: Opcode 0x5D: puts the number of pieces of one kind of materia into a variable.
 * HOW: The four bytes of the materia are read one by one, lowest first: its number and its
 *      ability points. The routine it calls always gives 0 in this version.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061EEE4 ff7 CountMateriaOpcode */
int CountMateriaOpcode(void)
{
    int materia;
    int count;

    materia = ReadFieldArgumentByte(1, 4);
    materia |= ReadFieldArgumentByte(2, 5) * 256;
    materia |= ReadFieldArgumentByte(3, 6) << 16;
    materia |= ReadFieldArgumentByte(4, 7) << 24;
    count = CountMateria(materia, *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 8));
    WriteFieldVariableByte(6, 9, count);
    scriptPlace[currentEntity] += 10;
    return 0;
}

/* WHAT IT DOES: Opcode 0x49: opens one of the menus or makes another request.
 * HOW: The plain byte is the number of the request, the other argument its value. The main menu
 *      asked for without a value moves the script on at once. When a movie plays, kind 20 takes
 *      the place of its request and stops it. Afterwards the party of the field is made the
 *      same as that of the menu.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x0061EFBA ff7 OpenMenuOpcode */
int OpenMenuOpcode(void)
{
    switch (fieldState->request) {
    case 0:
        fieldState->request = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
        fieldState->requestValue = ReadFieldArgumentByte(2, 3);
        fieldState->requestState = 0;
        closeWindowsPending = 1;
        if (fieldState->request == 9 && !fieldState->requestValue) {
            scriptPlace[currentEntity] += 4;
        }
        return 1;
        break;
    default:
        if (fieldState->request == *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2)) {
            if (fieldState->requestState == 2) {
                scriptPlace[currentEntity] += 4;
                fieldState->request = 0;
                fieldState->requestState = 0;
                SyncFieldParty();
                return 0;
                break;
            }
        } else if (*(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) == 20 && fieldState->request == 4) {
            fieldState->request = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
            fieldState->requestState = 0;
        }
        return 1;
    }
}

/* WHAT IT DOES: Opcode 0x4A: says whether the player can open the menu.
 * HOW: Stores the argument; nonzero is off.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061F15A ff7 SwitchMenuOpcode */
int SwitchMenuOpcode(void)
{
    fieldState->menuOff = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x74: puts the character in one place of the party into a variable.
 * HOW: Reads the party of the menu. A place over 2 is ignored.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061F1A8 ff7 GetPartyCharacterOpcode */
int GetPartyCharacterOpcode(void)
{
    s16 character;

    character = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (character < 3) {
        character = partyMembers[character];
        WriteFieldVariableByte(2, 3, character);
    }
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0x41: names an 8-bit variable that a message shows.
 * HOW: Keeps the bank in one table and the place in another. Each window has eight places, and
 *      the message reads them when it is written. The place is one byte.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061F220 ff7 SetMessageVariableOpcode */
int SetMessageVariableOpcode(void)
{
    s16 windowNumber;
    s16 slot;

    windowNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    slot = (u8)((int (*)(int, int))ReadFieldArgumentByte)(1, 3);
    *(u8 *)((char *)messageVarBank + windowNumber * 8 + slot) = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) & 0xf;
    *(s16 *)((char *)messageVarPlace + windowNumber * 16 + slot * 2) = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x42: names a 16-bit variable or a plain 16-bit number that a message
 *      shows.
 * HOW: Keeps the bank in one table and the place in another. Each window has eight places, and
 *      the message reads them when it is written. The place is two bytes, the lower first.
 * Entry: nothing; the arguments stand at the entity's script place.
 * Exit: 0. */
/* @implements 0x0061F2E7 ff7 SetMessageVariableWideOpcode */
int SetMessageVariableWideOpcode(void)
{
    s16 windowNumber;
    s16 slot;

    windowNumber = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    slot = (u8)((int (*)(int, int))ReadFieldArgumentByte)(1, 3);
    *(u8 *)((char *)messageVarBank + windowNumber * 8 + slot) = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1) & 0xf;
    *(s16 *)((char *)messageVarPlace + windowNumber * 16 + slot * 2) = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    *(s16 *)((char *)messageVarPlace + windowNumber * 16 + slot * 2) |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 5) * 256;
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Opcode 0xD4: works out a sine and puts it into a variable.
 * HOW: Takes the sine of the angle, 4096 for a full turn. Multiplies it by the second value,
 *      adds the third and divides all of it by 4096, so the third counts 4096 times less than
 *      one might think.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061F3FC ff7 SineOpcode */
int SineOpcode(void)
{
    int result;

    result = PsxSin(ReadFieldArgumentWord(1, 3));
    result *= ReadFieldArgumentWord(2, 5);
    result += ReadFieldArgumentWord(3, 7);
    WriteFieldVariableWord(4, 9, result >> 12);
    scriptPlace[currentEntity] += 10;
    return 0;
}

/* WHAT IT DOES: Opcode 0xD5: works out a cosine and puts it into a variable.
 * HOW: Takes the cosine of the angle, 4096 for a full turn. Multiplies it by the second value,
 *      adds the third and divides all of it by 4096, so the third counts 4096 times less than
 *      one might think.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061F486 ff7 CosineOpcode */
int CosineOpcode(void)
{
    int result;

    result = PsxCos(ReadFieldArgumentWord(1, 3));
    result *= ReadFieldArgumentWord(2, 5);
    result += ReadFieldArgumentWord(3, 7);
    WriteFieldVariableWord(4, 9, result >> 12);
    scriptPlace[currentEntity] += 10;
    return 0;
}

/* WHAT IT DOES: Opcode 0x3E: gives all characters their full HP and MP and heals their states.
 * HOW: Puts the nine characters in threes into the party, heals each three, puts the old party
 *      back and heals it once more.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061F510 ff7 HealEverybodyOpcode */
int HealEverybodyOpcode(void)
{
    int place;
    u8 keptMembers;

    for (place = 0; place < 3; place++) {
        *(u8 *)((char *)&keptMembers + place) = partyMembers[place];
    }
    for (place = 0; place < 3; place++) {
        partyMembers[place] = place;
    }
    HealWholeParty();
    for (place = 0; place < 3; place++) {
        partyMembers[place] = place + 3;
    }
    HealWholeParty();
    for (place = 0; place < 3; place++) {
        partyMembers[place] = place + 6;
    }
    HealWholeParty();
    for (place = 0; place < 3; place++) {
        partyMembers[place] = *(u8 *)((char *)&keptMembers + place);
    }
    HealWholeParty();
    scriptPlace[currentEntity]++;
    return 0;
}

/* WHAT IT DOES: Gives the party its full HP and MP and takes away sadness and fury.
 * HOW: Works the values out first, then gives 10,000 of each, which stop at the most a
 *      character can have.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0061F620 ff7 HealWholeParty */
void HealWholeParty(void)
{
    int member;
    int place;
    int savedPlace;

    RefreshPartyValues();
    for (place = 0; place < 3; place++) {
        HealMemberHp(place, 0x2710);
        HealMemberMp(place, 0x2710);
        member = partyMembers[place];
        if (member == 255) {
            continue;
        }
        savedPlace = characterRecordNumbers[member];
        if (savedPlace > 8) {
            continue;
        }
        characterRecords[savedPlace].statusFlags = 0;
    }
}

/* WHAT IT DOES: Works out the values of everybody in the party.
 * HOW: Empty places are left out; the bonuses that count for the whole party come last.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0061F6A9 ff7 RefreshPartyValues */
void RefreshPartyValues(void)
{
    s16 place;

    for (place = 0; place < 3; place++) {
        if (partyMembers[place] == 255) {
            continue;
        }
        ComputeMemberStats(place);
        UpdateCharacterStats(place);
    }
    UpdatePartyWideBonuses();
}

/* WHAT IT DOES: Opcodes 0x3C, 0x3D and 0x3F: give the party its full HP and MP.
 * HOW: Works the values out first, then gives 10,000 of each, which stop at the most a
 *      character can have. Sadness and fury stay.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061F703 ff7 HealPartyOpcode */
int HealPartyOpcode(void)
{
    int place;

    RefreshPartyValues();
    for (place = 0; place < 3; place++) {
        HealMemberHp(place, 0x2710);
        HealMemberMp(place, 0x2710);
    }
    scriptPlace[currentEntity]++;
    return 0;
}

/* WHAT IT DOES: Opcode 0x45: gives MP to a member of the party.
 * HOW: Hands the amount on to HealMemberMp. Works the values of the party out first. Finds the
 *      character of that place in the party of the field and then his place in the party of the
 *      menu; one who is not there is left out.
 * Entry: nothing; the arguments stand at the entity's script place.
 * Exit: 0. */
/* @implements 0x0061F771 ff7 AddMpOpcode */
int AddMpOpcode(void)
{
    int member;
    int place;

    RefreshPartyValues();
    member = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (fieldParty[member] != 255) {
        member = fieldParty[member];
        for (place = 0; place < 3; place++) {
            if (partyMembers[place] == member) {
                ((void (*)(int, int))HealMemberMp)(place, ReadFieldArgumentWord(2, 3));
            }
        }
    }
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x47: takes MP from a member of the party.
 * HOW: Hands the amount on to TakeMemberMp. Works the values of the party out first. Finds the
 *      character of that place in the party of the field and then his place in the party of the
 *      menu; one who is not there is left out.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061F82C ff7 TakeMpOpcode */
int TakeMpOpcode(void)
{
    int member;
    int place;

    RefreshPartyValues();
    member = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (fieldParty[member] != 255) {
        member = fieldParty[member];
        for (place = 0; place < 3; place++) {
            if (partyMembers[place] == member) {
                TakeMemberMp(place, ReadFieldArgumentWord(2, 3));
            }
        }
    }
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x4D: gives HP to a member of the party.
 * HOW: Hands the amount on to HealMemberHp. Works the values of the party out first. Finds the
 *      character of that place in the party of the field and then his place in the party of the
 *      menu; one who is not there is left out.
 * Entry: nothing; the arguments stand at the entity's script place.
 * Exit: 0. */
/* @implements 0x0061F8E7 ff7 AddHpOpcode */
int AddHpOpcode(void)
{
    int member;
    int place;

    RefreshPartyValues();
    member = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (fieldParty[member] != 255) {
        member = fieldParty[member];
        for (place = 0; place < 3; place++) {
            if (partyMembers[place] == member) {
                ((void (*)(int, int))HealMemberHp)(place, ReadFieldArgumentWord(2, 3));
            }
        }
    }
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x4F: takes HP from a member of the party.
 * HOW: Hands the amount on to TakeMemberHp. Works the values of the party out first. Finds the
 *      character of that place in the party of the field and then his place in the party of the
 *      menu; one who is not there is left out.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061F9A2 ff7 TakeHpOpcode */
int TakeHpOpcode(void)
{
    int member;
    int place;

    RefreshPartyValues();
    member = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    if (fieldParty[member] != 255) {
        member = fieldParty[member];
        for (place = 0; place < 3; place++) {
            if (partyMembers[place] == member) {
                TakeMemberHp(place, ReadFieldArgumentWord(2, 3));
            }
        }
    }
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x39: gives money to the party.
 * HOW: The amount is two 16-bit values, the lower first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FA5D ff7 AddGilOpcode */
int AddGilOpcode(void)
{
    int amount;

    amount = (u16)ReadFieldArgumentWord(1, 2);
    amount |= (u16)ReadFieldArgumentWord(2, 4) << 16;
    AddGil(amount);
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Opcode 0x3A: takes money from the party.
 * HOW: The amount is two 16-bit values, the lower first.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FAC6 ff7 TakeGilOpcode */
int TakeGilOpcode(void)
{
    int amount;

    amount = (u16)ReadFieldArgumentWord(1, 2);
    amount |= (u16)ReadFieldArgumentWord(2, 4) << 16;
    TakeGil(amount);
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Opcode 0x3B: puts the party's money into two variables.
 * HOW: The lower half goes to the first, the upper one to the second.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FB2F ff7 GetGilOpcode */
int GetGilOpcode(void)
{
    u32 amount;

    amount = GetGil();
    WriteFieldVariableWord(1, 2, amount & 0xffff);
    WriteFieldVariableWord(2, 3, (u16)(amount >> 16));
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xF7: puts two values of the state of the sound into variables.
 * HOW: A 16-bit value and an 8-bit one. Nothing in the program sets them, so both stay as they
 *      are at the start.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FB93 ff7 GetSoundStateOpcode */
int GetSoundStateOpcode(void)
{
    ((int (*)(int, int, s16))WriteFieldVariableWord)(1, 2, soundState->scriptWordState);
    WriteFieldVariableByte(2, 3, soundState->scriptByteState);
    scriptPlace[currentEntity] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode 0xFE: tells the script whether IsWaveMusicPlaying or IsMidiPlaying says
 *      yes.
 * HOW: Writes 1 to the variable when one of them does, else 0.
 * Entry: nothing; the argument stands at the entity's script place.
 * Exit: 0. */
/* @implements 0x0061FBEF ff7 IsMusicPlayingOpcode */
int IsMusicPlayingOpcode(void)
{
    u8 busy;

    if (IsWaveMusicPlaying() || IsMidiPlaying()) {
        busy = 1;
    } else {
        busy = 0;
    }
    WriteFieldVariableByte(2, 2, busy);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x38: sets the countdown.
 * HOW: Hours, minutes and seconds, put together to seconds.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FC48 ff7 SetCountdownOpcode */
int SetCountdownOpcode(void)
{
    int seconds;

    seconds = ReadFieldArgumentByte(1, 3) * 60 * 60;
    seconds += ReadFieldArgumentByte(2, 4) * 60;
    seconds += ReadFieldArgumentByte(4, 5);
    countdownTime = seconds;
    scriptPlace[currentEntity] += 6;
    return 0;
}

/* WHAT IT DOES: Opcode 0x36: puts a clock or a number into a window.
 * HOW: Stores the kind and its place in the window as plain bytes.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FCCC ff7 AddWindowExtraOpcode */
int AddWindowExtraOpcode(void)
{
    int window;

    window = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    fieldWindows[window].extraKind = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    fieldWindows[window].extraX = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    fieldWindows[window].extraY = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4);
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x37: sets the number a window shows.
 * HOW: The number is two 16-bit values, the lower first; a lower half over 32767 is taken with
 *      its sign and fills the upper half with ones. The last byte is how many digits are shown.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FD96 ff7 SetWindowNumberOpcode */
int SetWindowNumberOpcode(void)
{
    int window;
    int value;

    window = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    value = ReadFieldArgumentWord(1, 3);
    value |= ReadFieldArgumentWord(2, 5) << 16;
    fieldWindows[window].number = value;
    fieldWindows[window].numberDigits = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 7);
    scriptPlace[currentEntity] += 8;
    return 0;
}

/* WHAT IT DOES: Opcode 0x72: sets the rules of the next battle.
 * HOW: Two plain bytes.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FE47 ff7 SetBattleModeOpcode */
int SetBattleModeOpcode(void)
{
    fieldState->battleMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    fieldState->battleModeHigh = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x22: sets the rules of the next battle with two 16-bit values.
 * HOW: Both are plain numbers, the lower byte first. Only one byte of the second is kept, so
 *      its upper byte is lost.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FEBD ff7 SetBattleModeWideOpcode */
int SetBattleModeWideOpcode(void)
{
    fieldState->battleMode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    fieldState->battleMode |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2) * 256;
    fieldState->battleModeHigh = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 3);
    fieldState->battleModeHigh |= *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 4) * 256;
    scriptPlace[currentEntity] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode 0x23: puts the way the last battle ended into a variable.
 * HOW: Hands the flags on as they are.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FF9C ff7 GetBattleResultOpcode */
int GetBattleResultOpcode(void)
{
    ((int (*)(int, int, u16))WriteFieldVariableWord)(2, 2, battleExitFlags);
    scriptPlace[currentEntity] += 3;
    return 0;
}

/* WHAT IT DOES: Opcode 0x4B: picks which of the two tables of battles the field uses.
 * HOW: Stores the argument.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x0061FFD9 ff7 SetEncounterTableOpcode */
int SetEncounterTableOpcode(void)
{
    fieldState->encounterTable = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x26: says whether the model blinks.
 * HOW: Stores the argument; nonzero stops it. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x00620027 ff7 SwitchBlinkingOpcode */
int SwitchBlinkingOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        scriptModels[entityModel[currentEntity]].blinkOff = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    }
    scriptPlace[currentEntity] += 2;
    return 0;
}

/* WHAT IT DOES: Opcode 0x28: starts an effect on the model.
 * HOW: The first byte is the length of the opcode with its values, the second the number of the
 *      effect. The values are not copied; the model gets their address in the script. Effect 0
 *      is done here: with 1, 1, 0 the model blinks again, else the blinking stops and the two
 *      eyes are set to one of the pictures 1 and 2. An entity without a model leaves the number
 *      of the effect unset, and what comes then depends on what was there.
 * Entry: nothing.
 * Exit: 0, so that the script goes on. */
/* @implements 0x006200A6 ff7 StartModelEffectOpcode */
int StartModelEffectOpcode(void)
{
    u8 effectNumber;
    u8 eyeA;
    s16 length;
    u8 theSecondEye;

    length = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 1);
    if (entityModel[currentEntity] != 255) {
        if (fieldModels) {
            fieldModels[entityModel[currentEntity]].effect = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity] + 2);
            effectNumber = fieldModels[entityModel[currentEntity]].effect;
        }
        scriptModels[entityModel[currentEntity]].effectState = 1;
        scriptModels[entityModel[currentEntity]].effectStep = 0;
        scriptModels[entityModel[currentEntity]].effectArgs = (ModelEffectBytes *)((int)fieldScript + scriptPlace[currentEntity] + 3);
    }
    if (!effectNumber) {
        if (scriptModels[entityModel[currentEntity]].effectArgs->value0 == 1 && (scriptModels[entityModel[currentEntity]].effectArgs->value1 == 1 && !scriptModels[entityModel[currentEntity]].effectArgs->value2)) {
            scriptModels[entityModel[currentEntity]].blinkOff = 0;
            scriptModels[entityModel[currentEntity]].blinkWait = 0;
        } else {
            eyeA = scriptModels[entityModel[currentEntity]].effectArgs->value0;
            theSecondEye = scriptModels[entityModel[currentEntity]].effectArgs->value1;
            scriptModels[entityModel[currentEntity]].blinkOff = 1;
            if (eyeA >= 1 && (eyeA <= 2 && (theSecondEye >= 1 && theSecondEye <= 2))) {
                eyeCommand = eyeA;
                eyeCommandSecond = theSecondEye;
                eyeCommandMouth = 0;
                eyeCommandModel = entityModel[currentEntity];
                SetModelEyes((EyeModel *)((int)fieldModels + entityModel[currentEntity] * 400), (EyeCommand *)&eyeCommand);
            }
        }
    }
    scriptPlace[currentEntity] += length;
    return 0;
}

/* WHAT IT DOES: Opcode 0x29: waits until the effect on the model says that it is done.
 * HOW: Waits while the state of the effect is 1, which lasts until the routine of the effect
 *      gives 1 back, and clears it afterwards. An entity without a model skips the opcode.
 * Entry: nothing.
 * Exit: 1 while it waits, then 0. */
/* @implements 0x006203CB ff7 WaitForModelEffectOpcode */
int WaitForModelEffectOpcode(void)
{
    if (entityModel[currentEntity] != 255) {
        if (scriptModels[entityModel[currentEntity]].effectState != 1) {
            scriptModels[entityModel[currentEntity]].effectState = 0;
            scriptPlace[currentEntity]++;
            return 0;
        }
        return 1;
    }
    scriptPlace[currentEntity]++;
    return 0;
}

/* WHAT IT DOES: Opens a file.
 * HOW: Hands name and mode on to the C library.
 * Entry: name and mode.
 * Exit: the file, or 0. */
/* @implements 0x00620480 ff7 OpenFieldDataFile */
void *OpenFieldDataFile(char *fileName, char *mode)
{
    void *file;

    file = (void *)fopen((int)fileName, (int)mode);
    return file;
}

/* WHAT IT DOES: Closes a file.
 * HOW: Does nothing for 0, and gives back a value that was never set then.
 * Entry: the file.
 * Exit: the answer of the C library. */
/* @implements 0x0062049E ff7 CloseFieldDataFile */
s16 CloseFieldDataFile(void *file)
{
    s16 result;

    if (file) {
        result = fclose((int)file);
    }
    return result;
}

/* WHAT IT DOES: Goes to a place in a file.
 * HOW: Hands all three on to the C library.
 * Entry: the file, the distance, where it is counted from: 0 the start, 1 the present place, 2
 *        the end.
 * Exit: nothing. */
/* @implements 0x006204C0 ff7 SeekFile */
void SeekFile(void *file, int offset, u16 origin)
{
    fseek((int)file, offset, origin);
}

/* WHAT IT DOES: Tells the present place in a file.
 * HOW: Asks the C library.
 * Entry: the file.
 * Exit: bytes from the start. */
/* @implements 0x006204DE ff7 GetFilePlace */
int GetFilePlace(void *file)
{
    return ftell((int)file);
}

/* WHAT IT DOES: Gives the length of an open file.
 * HOW: Goes to the end, reads the place there and goes back to where the file was.
 * Entry: the file.
 * Exit: the length in bytes. */
/* @implements 0x006204EF ff7 GetFileLength */
int GetFileLength(void *file)
{
    int oldPlace;
    int length;

    oldPlace = GetFilePlace(file);
    SeekFile(file, 0, 2);
    length = GetFilePlace(file);
    SeekFile(file, oldPlace, 0);
    return length;
}

/* WHAT IT DOES: Reads one byte from a file.
 * HOW: Compares the count that the C library gives with the wanted one.
 * Entry: the file, where the byte goes.
 * Exit: 1 when all of it was done, else 0. */
/* @implements 0x0062053C ff7 ReadFileByte */
int ReadFileByte(void *file, int target)
{
    int isShort;
    int count;

    count = fread(target, 1, 1, (int)file);
    isShort = count != 1;
    return !isShort;
}

/* WHAT IT DOES: Reads a 16-bit value from a file, low byte first.
 * HOW: Reads two bytes and compares the count with the wanted one.
 * Entry: the file, where the value goes.
 * Exit: 1 when all of it was done, else 0. */
/* @implements 0x00620572 ff7 ReadFileWord */
int ReadFileWord(void *file, int target)
{
    int isShort;
    int count;

    count = fread(target, 1, 2, (int)file);
    isShort = count != 2;
    return !isShort;
}

/* WHAT IT DOES: Reads a 32-bit value from a file, low byte first.
 * HOW: Reads four bytes and compares the count with the wanted one.
 * Entry: the file, where the value goes.
 * Exit: 1 when all of it was done, else 0. */
/* @implements 0x006205A8 ff7 ReadFileLong */
int ReadFileLong(int file, int target)
{
    int isShort;
    int count;

    count = fread(target, 1, 4, file);
    isShort = count != 4;
    return !isShort;
}

/* WHAT IT DOES: Reads a number of bytes from a file.
 * HOW: Compares the count that the C library gives with the wanted one. The guard against a
 *      number below 0 never holds, as the number has no sign.
 * Entry: the file, where the bytes go, their number.
 * Exit: 1 when all of it was done, else 0. */
/* @implements 0x006205DE ff7 ReadFileBytes */
s16 ReadFileBytes(void *file, int target, u32 size)
{
    int isShort;
    int count;

    if (size < 0) {
        return 0;
    }
    count = fread(target, 1, size, (int)file);
    isShort = count != size;
    return !isShort;
}

/* WHAT IT DOES: Writes a number of bytes to a file.
 * HOW: Compares the count that the C library gives with the wanted one.
 * Entry: the file, the bytes, their number.
 * Exit: 1 when all of it was done, else 0. */
/* @implements 0x00620623 ff7 WriteFileBytes */
int WriteFileBytes(void *file, char *source, int size)
{
    int isShort;
    int count;

    count = fwrite((int)source, 1, size, (int)file);
    isShort = count != size;
    return !isShort;
}

/* WHAT IT DOES: Writes one byte to a file.
 * HOW: Compares the count that the C library gives with the wanted one.
 * Entry: the file, the byte.
 * Exit: 1 when all of it was done, else 0. */
/* @implements 0x0062065D ff7 WriteFileByte */
int WriteFileByte(void *file, u8 value)
{
    int isShort;
    int count;

    count = fwrite((int)&value, 1, 1, (int)file);
    isShort = count != 1;
    return !isShort;
}

/* WHAT IT DOES: Writes a 16-bit value to a file.
 * HOW: Writes two bytes, the lower first, and compares the count with the wanted one.
 * Entry: the file, the value.
 * Exit: 1 when all of it was done, else 0. */
/* @implements 0x00620693 ff7 WriteFileWord */
int WriteFileWord(void *file, s16 value)
{
    int isShort;
    int count;

    count = fwrite((int)&value, 1, 2, (int)file);
    isShort = count != 2;
    return !isShort;
}

/* WHAT IT DOES: Writes a 32-bit value to a file.
 * HOW: Writes four bytes, the lowest first, and compares the count with the wanted one.
 * Entry: the file, the value.
 * Exit: 1 when all of it was done, else 0. */
/* @implements 0x006206C9 ff7 WriteFileLong */
int WriteFileLong(void *file, int value)
{
    int isShort;
    int count;

    count = fwrite((int)&value, 1, 4, (int)file);
    isShort = count != 4;
    return !isShort;
}
