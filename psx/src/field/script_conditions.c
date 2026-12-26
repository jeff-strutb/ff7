/* Opcodes that go on in one of two places: comparisons of values, and the keys of the pad. */
#include "ff7.h"
#include "field_script.h"

s32 CompareScriptBytes(void);
s32 CompareScriptWords(void);
s32 CompareUnsignedScriptWords(void);
s32 JumpOnKeys(u16 keys);

/*
 * @routine field 800C1DE4 IfScriptByteOpcode
 * WHAT IT DOES: Opcode 14, if: compares two values of one byte and skips a part of the
 *      script when the answer is no.
 * HOW: The length to skip is one byte, counted from where it stands itself.
 * Entry: nothing. Exit: goes on.
 */
s32 IfScriptByteOpcode(void)
{
    TRACE_OPCODE("if", 5)
    if (CompareScriptBytes()) {
        TRACE_VALUE("if=true", 0, 0)
        PLACE += 6;
    } else {
        TRACE_VALUE("if=false", 0, 0)
        PLACE += ARGUMENT(5) + 5;
    }
    return GO_ON;
}

/*
 * @routine field 800C1EEC IfScriptByteLongOpcode
 * WHAT IT DOES: Opcode 15, lif: compares two values of one byte and skips a part of the
 *      script when the answer is no.
 * HOW: The length to skip is two bytes, counted from where it stands itself.
 * Entry: nothing. Exit: goes on.
 */
s32 IfScriptByteLongOpcode(void)
{
    s16 length;

    TRACE_OPCODE("lif", 6)
    if (CompareScriptBytes()) {
        TRACE_VALUE("lif=true", 0, 0)
        PLACE += 7;
    } else {
        TRACE_VALUE("lif=false", 0, 0)
        length = ARGUMENT(5);
        length |= ARGUMENT(6) << 8;
        PLACE += length + 5;
    }
    return GO_ON;
}

/*
 * @routine field 800C2000 CompareScriptBytes
 * WHAT IT DOES: Compares two values of one byte for an opcode.
 * HOW: The byte behind the two arguments says how: 0 equal, 1 not equal, 2 greater, 3 less, 4 not less, 5 not greater,
 *      6 to 8 and, xor, or, 9 the bit is set, 10 the bit is clear. The answer keeps one byte only.
 * Entry: nothing. Exit: not 0 for yes. For another number the answer was never set.
 */
s32 CompareScriptBytes(void)
{
    u8 how;
    u8 answer;

    how = ARGUMENT(4);
    switch (how) {
    case 0:
        answer = ReadFieldArgumentByte(1, 2) == ReadFieldArgumentByte(2, 3);
        break;
    case 1:
        answer = ReadFieldArgumentByte(1, 2) != ReadFieldArgumentByte(2, 3);
        break;
    case 2:
        answer = ReadFieldArgumentByte(1, 2) > ReadFieldArgumentByte(2, 3);
        break;
    case 3:
        answer = ReadFieldArgumentByte(1, 2) < ReadFieldArgumentByte(2, 3);
        break;
    case 4:
        answer = ReadFieldArgumentByte(1, 2) >= ReadFieldArgumentByte(2, 3);
        break;
    case 5:
        answer = ReadFieldArgumentByte(1, 2) <= ReadFieldArgumentByte(2, 3);
        break;
    case 6:
        answer = ReadFieldArgumentByte(1, 2) & ReadFieldArgumentByte(2, 3);
        break;
    case 7:
        answer = ReadFieldArgumentByte(1, 2) ^ ReadFieldArgumentByte(2, 3);
        break;
    case 8:
        answer = ReadFieldArgumentByte(1, 2) | ReadFieldArgumentByte(2, 3);
        break;
    case 9:
        answer = ReadFieldArgumentByte(1, 2) & (1 << ReadFieldArgumentByte(2, 3));
        break;
    case 10:
        answer = ReadFieldArgumentByte(1, 2) & (1 << ReadFieldArgumentByte(2, 3));
        answer = !answer;
        break;
    default:
        TRACE_VALUE("ope err=", how, 2)
        break;
    }
    return answer;
}

/*
 * @routine field 800C228C IfScriptWordOpcode
 * WHAT IT DOES: Opcode 16, if2: compares two values of two bytes with a sign and skips a part of the
 *      script when the answer is no.
 * HOW: The length to skip is one byte, counted from where it stands itself.
 * Entry: nothing. Exit: goes on.
 */
s32 IfScriptWordOpcode(void)
{
    TRACE_OPCODE("if2", 7)
    if (CompareScriptWords()) {
        TRACE_VALUE("if2=true", 0, 0)
        PLACE += 8;
    } else {
        TRACE_VALUE("if2=false", 0, 0)
        PLACE += ARGUMENT(7) + 7;
    }
    return GO_ON;
}

/*
 * @routine field 800C2394 IfScriptWordLongOpcode
 * WHAT IT DOES: Opcode 17, lif2: compares two values of two bytes with a sign and skips a part of the
 *      script when the answer is no.
 * HOW: The length to skip is two bytes, counted from where it stands itself.
 * Entry: nothing. Exit: goes on.
 */
s32 IfScriptWordLongOpcode(void)
{
    s16 length;

    TRACE_OPCODE("lif2", 8)
    if (CompareScriptWords()) {
        TRACE_VALUE("lif2=true", 0, 0)
        PLACE += 9;
    } else {
        TRACE_VALUE("lif2=false", 0, 0)
        length = ARGUMENT(7);
        length |= ARGUMENT(8) << 8;
        PLACE += length + 7;
    }
    return GO_ON;
}

/*
 * @routine field 800C24A8 CompareScriptWords
 * WHAT IT DOES: Compares two values of two bytes with a sign for an opcode.
 * HOW: The byte behind the two arguments says how: 0 equal, 1 not equal, 2 greater, 3 less, 4 not less, 5 not greater,
 *      6 to 8 and, xor, or, 9 the bit is set, 10 the bit is clear. The answer keeps one byte only, so with two bytes
 *      the answers of 6 to 9 can lose what lies above.
 * Entry: nothing. Exit: not 0 for yes. For another number the answer was never set.
 */
s32 CompareScriptWords(void)
{
    u8 how;
    u8 answer;

    how = ARGUMENT(6);
    switch (how) {
    case 0:
        answer = ReadFieldArgumentWord(1, 2) == ReadFieldArgumentWord(2, 4);
        break;
    case 1:
        answer = ReadFieldArgumentWord(1, 2) != ReadFieldArgumentWord(2, 4);
        break;
    case 2:
        answer = ReadFieldArgumentWord(1, 2) > ReadFieldArgumentWord(2, 4);
        break;
    case 3:
        answer = ReadFieldArgumentWord(1, 2) < ReadFieldArgumentWord(2, 4);
        break;
    case 4:
        answer = ReadFieldArgumentWord(1, 2) >= ReadFieldArgumentWord(2, 4);
        break;
    case 5:
        answer = ReadFieldArgumentWord(1, 2) <= ReadFieldArgumentWord(2, 4);
        break;
    case 6:
        answer = ReadFieldArgumentWord(1, 2) & ReadFieldArgumentWord(2, 4);
        break;
    case 7:
        answer = ReadFieldArgumentWord(1, 2) ^ ReadFieldArgumentWord(2, 4);
        break;
    case 8:
        answer = ReadFieldArgumentWord(1, 2) | ReadFieldArgumentWord(2, 4);
        break;
    case 9:
        answer = ReadFieldArgumentWord(1, 2) & (1 << ReadFieldArgumentWord(2, 4));
        break;
    case 10:
        answer = ReadFieldArgumentWord(1, 2) & (1 << ReadFieldArgumentWord(2, 4));
        answer = !answer;
        break;
    default:
        TRACE_VALUE("ope err=", how, 2)
        break;
    }
    return answer;
}

/*
 * @routine field 800C2754 IfUnsignedScriptWordOpcode
 * WHAT IT DOES: Opcode 18, if2: compares two values of two bytes without a sign and skips a part of the
 *      script when the answer is no.
 * HOW: The length to skip is one byte, counted from where it stands itself.
 * Entry: nothing. Exit: goes on.
 */
s32 IfUnsignedScriptWordOpcode(void)
{
    TRACE_OPCODE("if2", 7)
    if (CompareUnsignedScriptWords()) {
        TRACE_VALUE("if2=true", 0, 0)
        PLACE += 8;
    } else {
        TRACE_VALUE("if2=false", 0, 0)
        PLACE += ARGUMENT(7) + 7;
    }
    return GO_ON;
}

/*
 * @routine field 800C285C IfUnsignedScriptWordLongOpcode
 * WHAT IT DOES: Opcode 19, lif2: compares two values of two bytes without a sign and skips a part of the
 *      script when the answer is no.
 * HOW: The length to skip is two bytes, counted from where it stands itself.
 * Entry: nothing. Exit: goes on.
 */
s32 IfUnsignedScriptWordLongOpcode(void)
{
    s16 length;

    TRACE_OPCODE("lif2", 8)
    if (CompareUnsignedScriptWords()) {
        TRACE_VALUE("lif2=true", 0, 0)
        PLACE += 9;
    } else {
        TRACE_VALUE("lif2=false", 0, 0)
        length = ARGUMENT(7);
        length |= ARGUMENT(8) << 8;
        PLACE += length + 7;
    }
    return GO_ON;
}

/*
 * @routine field 800C2970 CompareUnsignedScriptWords
 * WHAT IT DOES: Compares two values of two bytes without a sign for an opcode.
 * HOW: The byte behind the two arguments says how: 0 equal, 1 not equal, 2 greater, 3 less, 4 not less, 5 not greater,
 *      6 to 8 and, xor, or, 9 the bit is set, 10 the bit is clear. The answer keeps one byte only, so with two bytes
 *      the answers of 6 to 9 can lose what lies above.
 * Entry: nothing. Exit: not 0 for yes. For another number the answer was never set.
 */
s32 CompareUnsignedScriptWords(void)
{
    u8 how;
    u8 answer;

    how = ARGUMENT(6);
    switch (how) {
    case 0:
        answer = (u16)ReadFieldArgumentWord(1, 2) == (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 1:
        answer = (u16)ReadFieldArgumentWord(1, 2) != (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 2:
        answer = (u16)ReadFieldArgumentWord(1, 2) > (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 3:
        answer = (u16)ReadFieldArgumentWord(1, 2) < (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 4:
        answer = (u16)ReadFieldArgumentWord(1, 2) >= (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 5:
        answer = (u16)ReadFieldArgumentWord(1, 2) <= (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 6:
        answer = (u16)ReadFieldArgumentWord(1, 2) & (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 7:
        answer = (u16)ReadFieldArgumentWord(1, 2) ^ (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 8:
        answer = (u16)ReadFieldArgumentWord(1, 2) | (u16)ReadFieldArgumentWord(2, 4);
        break;
    case 9:
        answer = (u16)ReadFieldArgumentWord(1, 2) & (1 << (u16)ReadFieldArgumentWord(2, 4));
        break;
    case 10:
        answer = (u16)ReadFieldArgumentWord(1, 2) & (1 << (u16)ReadFieldArgumentWord(2, 4));
        answer = !answer;
        break;
    default:
        TRACE_VALUE("ope err=", how, 2)
        break;
    }
    return answer;
}

/*
 * @routine field 800C2BFC IfKeyHeldOpcode
 * WHAT IT DOES: Opcode 30, key!: skips a part of the script unless a key is held.
 * HOW: A bit of the argument says whether the player's own settings of the keys count or the pad as it is.
 * Entry: nothing. Exit: goes on.
 */
s32 IfKeyHeldOpcode(void)
{
    TRACE_OPCODE("key!", 3)
    if (ARGUMENT(2) & 2) {
        return JumpOnKeys(fieldState->mapped_keys_held);
    } else {
        return JumpOnKeys(fieldState->keys_held);
    }
}

/*
 * @routine field 800C2CA8 IfKeyPressedOpcode
 * WHAT IT DOES: Opcode 31, keyon: skips a part of the script unless a key has just been pressed.
 * HOW: A bit of the argument says whether the player's own settings of the keys count or the pad as it is.
 * Entry: nothing. Exit: goes on.
 */
s32 IfKeyPressedOpcode(void)
{
    TRACE_OPCODE("keyon", 3)
    if (ARGUMENT(2) & 2) {
        return JumpOnKeys(fieldState->mapped_keys_pressed);
    } else {
        return JumpOnKeys(fieldState->keys_pressed);
    }
}

/*
 * @routine field 800C2D54 IfKeyReleasedOpcode
 * WHAT IT DOES: Opcode 32, keyof: skips a part of the script unless a key has just been let go.
 * HOW: A bit of the argument says whether the player's own settings of the keys count or the pad as it is.
 * Entry: nothing. Exit: goes on.
 */
s32 IfKeyReleasedOpcode(void)
{
    TRACE_OPCODE("keyof", 3)
    if (ARGUMENT(2) & 2) {
        return JumpOnKeys(fieldState->mapped_keys_released);
    } else {
        return JumpOnKeys(fieldState->keys_released);
    }
}

/*
 * @routine field 800C2E00 JumpOnKeys
 * WHAT IT DOES: Skips a part of the script unless one of the keys an opcode names is among those given.
 * HOW: Two bytes behind the opcode are the keys, a bit for each; the third is the length to skip.
 * Entry: the keys as they are. Exit: goes on.
 */
s32 JumpOnKeys(u16 keys)
{
    u16 wanted;

    wanted = ARGUMENT(1);
    wanted |= ARGUMENT(2) << 8;
#ifndef JAPAN
    if (TRACE_ON) {
        ScriptTraceValue("key now=", keys, 4);
        ScriptTraceValue("key chk=", wanted, 4);
    }
#endif
    if (keys & wanted) {
        TRACE_VALUE("key=true", 0, 0)
        PLACE += 4;
    } else {
        TRACE_VALUE("key=false", 0, 0)
        PLACE += ARGUMENT(3) + 3;
    }
    return GO_ON;
}
