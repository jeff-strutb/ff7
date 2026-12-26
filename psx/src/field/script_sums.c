/* Opcodes that do sums with the variables of the scripts, and the scripts' chance numbers.
 *
 * Most come in pairs, for one byte without a sign and for two bytes with one. The first argument is a variable and
 * also gets the result; the second is a number or a variable. */
#include "ff7.h"
#include "script_opcodes.h"

extern u8 script_random_step;
extern u8 script_random_place;
extern u8 random_numbers[];

/*
 * @routine field 800CB7C0 AndByteOpcode
 * WHAT IT DOES: Opcode 8F, and: keeps the bits of a variable that a value has too, one byte.
 * HOW: The result goes where the first value came from.
 * Entry: nothing. Exit: goes on.
 */
s32 AndByteOpcode(void)
{
    TRACE_OPCODE("and", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) & ReadFieldArgumentByte(2, 3));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CB858 AndWordOpcode
 * WHAT IT DOES: Opcode 90, and2: keeps the bits of a variable that a value has too, two bytes with a sign.
 * HOW: The result goes where the first value came from.
 * Entry: nothing. Exit: goes on.
 */
s32 AndWordOpcode(void)
{
    TRACE_OPCODE("and2", 3)
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) & ReadFieldArgumentWord(2, 3));
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CB8F4 OrByteOpcode
 * WHAT IT DOES: Opcode 91, or: sets the bits of a variable that a value has, one byte.
 * HOW: The result goes where the first value came from.
 * Entry: nothing. Exit: goes on.
 */
s32 OrByteOpcode(void)
{
    TRACE_OPCODE("or", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) | ReadFieldArgumentByte(2, 3));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CB98C OrWordOpcode
 * WHAT IT DOES: Opcode 92, or2: sets the bits of a variable that a value has, two bytes with a sign.
 * HOW: The result goes where the first value came from.
 * Entry: nothing. Exit: goes on.
 */
s32 OrWordOpcode(void)
{
    TRACE_OPCODE("or2", 3)
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) | ReadFieldArgumentWord(2, 3));
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CBA28 ExclusiveOrByteOpcode
 * WHAT IT DOES: Opcode 93, xor: turns the bits of a variable over that a value has, one byte.
 * HOW: The result goes where the first value came from.
 * Entry: nothing. Exit: goes on.
 */
s32 ExclusiveOrByteOpcode(void)
{
    TRACE_OPCODE("xor", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) ^ ReadFieldArgumentByte(2, 3));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CBAC0 ExclusiveOrWordOpcode
 * WHAT IT DOES: Opcode 94, xor2: turns the bits of a variable over that a value has, two bytes with a sign.
 * HOW: The result goes where the first value came from.
 * Entry: nothing. Exit: goes on.
 */
s32 ExclusiveOrWordOpcode(void)
{
    TRACE_OPCODE("xor2", 3)
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) ^ ReadFieldArgumentWord(2, 3));
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CBB5C AddByteOpcode
 * WHAT IT DOES: Opcode 85, plus: adds a value to a variable, one byte.
 * HOW: What goes past the largest number is lost.
 * Entry: nothing. Exit: goes on.
 */
s32 AddByteOpcode(void)
{
    TRACE_OPCODE("plus", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) + ReadFieldArgumentByte(2, 3));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CBBF4 AddByteCappedOpcode
 * WHAT IT DOES: Opcode 76, plus!: adds a value to a variable, one byte, and stops at a limit.
 * HOW: The sum stays at 255 when it would go past it.
 * Entry: nothing. Exit: goes on.
 */
s32 AddByteCappedOpcode(void)
{
    s16 result;

    TRACE_OPCODE("plus!", 3)
    result = ReadFieldArgumentByte(1, 2) + ReadFieldArgumentByte(2, 3);
    if (result > 255) {
        result = 255;
    }
    WriteFieldVariableByte(1, 2, result);
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CBCA4 AddWordOpcode
 * WHAT IT DOES: Opcode 86, plus2: adds a value to a variable, two bytes with a sign.
 * HOW: What goes past the largest number is lost.
 * Entry: nothing. Exit: goes on.
 */
s32 AddWordOpcode(void)
{
    TRACE_OPCODE("plus2", 3)
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) + ReadFieldArgumentWord(2, 3));
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CBD40 AddWordCappedOpcode
 * WHAT IT DOES: Opcode 77, pls2!: adds a value to a variable, two bytes with a sign, and stops at a limit.
 * HOW: The sum stays at 32767 when it would go past it.
 * Entry: nothing. Exit: goes on.
 */
s32 AddWordCappedOpcode(void)
{
    s32 result;

    TRACE_OPCODE("pls2!", 3)
    result = ReadFieldArgumentWord(1, 2) + ReadFieldArgumentWord(2, 3);
    if (result > 0x7FFF) {
        result = 0x7FFF;
    }
    WriteFieldVariableWord(1, 2, result);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CBDFC SubtractByteOpcode
 * WHAT IT DOES: Opcode 87, minus: takes a value from a variable, one byte.
 * HOW: What goes below the smallest number wraps round.
 * Entry: nothing. Exit: goes on.
 */
s32 SubtractByteOpcode(void)
{
    TRACE_OPCODE("minus", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) - ReadFieldArgumentByte(2, 3));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CBE94 SubtractByteCappedOpcode
 * WHAT IT DOES: Opcode 78, mins!: takes a value from a variable, one byte, and stops at a limit.
 * HOW: The result stays at 0 when it would go below it.
 * Entry: nothing. Exit: goes on.
 */
s32 SubtractByteCappedOpcode(void)
{
    s16 result;

    TRACE_OPCODE("mins!", 3)
    result = ReadFieldArgumentByte(1, 2) - ReadFieldArgumentByte(2, 3);
    if (result < 0) {
        result = 0;
    }
    WriteFieldVariableByte(1, 2, result);
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CBF40 SubtractWordOpcode
 * WHAT IT DOES: Opcode 88, mins2: takes a value from a variable, two bytes with a sign.
 * HOW: What goes below the smallest number wraps round.
 * Entry: nothing. Exit: goes on.
 */
s32 SubtractWordOpcode(void)
{
    TRACE_OPCODE("mins2", 3)
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) - ReadFieldArgumentWord(2, 3));
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CBFDC SubtractWordCappedOpcode
 * WHAT IT DOES: Opcode 79, mns2!: takes a value from a variable, two bytes with a sign, and stops at a limit.
 * HOW: The lowest number was meant to be the limit, but the test has it without its sign. So every result
 *      from 32767 down becomes -32768.
 * Entry: nothing. Exit: goes on.
 */
s32 SubtractWordCappedOpcode(void)
{
    s32 result;

    TRACE_OPCODE("mns2!", 3)
    result = ReadFieldArgumentWord(1, 2) - ReadFieldArgumentWord(2, 3);
    if (result < 0x8000) {
        result = 0x8000;
    }
    WriteFieldVariableWord(1, 2, result);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CC098 MultiplyByteOpcode
 * WHAT IT DOES: Opcode 89, mul: multiplies a variable by a value, one byte.
 * HOW: What goes past the largest number is lost.
 * Entry: nothing. Exit: goes on.
 */
s32 MultiplyByteOpcode(void)
{
    TRACE_OPCODE("mul", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) * ReadFieldArgumentByte(2, 3));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CC134 MultiplyWordOpcode
 * WHAT IT DOES: Opcode 8A, mul2: multiplies a variable by a value, two bytes with a sign.
 * HOW: What goes past the largest number is lost.
 * Entry: nothing. Exit: goes on.
 */
s32 MultiplyWordOpcode(void)
{
    TRACE_OPCODE("mul2", 3)
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) * ReadFieldArgumentWord(2, 3));
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CC1D4 DivideByteOpcode
 * WHAT IT DOES: Opcode 8B, div: divides a variable by a value, one byte.
 * HOW: The remainder is dropped.
 * Entry: nothing. Exit: goes on.
 */
s32 DivideByteOpcode(void)
{
    TRACE_OPCODE("div", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) / ReadFieldArgumentByte(2, 3));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CC284 DivideWordOpcode
 * WHAT IT DOES: Opcode 8C, div2: divides a variable by a value, two bytes with a sign.
 * HOW: The remainder is dropped.
 * Entry: nothing. Exit: goes on.
 */
s32 DivideWordOpcode(void)
{
    TRACE_OPCODE("div2", 3)
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) / ReadFieldArgumentWord(2, 3));
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CC358 RemainderByteOpcode
 * WHAT IT DOES: Opcode 8D, remai: gives a variable the remainder of its division by a value, one byte.
 * HOW: Zero as the divisor is not looked for.
 * Entry: nothing. Exit: goes on.
 */
s32 RemainderByteOpcode(void)
{
    TRACE_OPCODE("remai", 3)
    WriteFieldVariableByte(1, 2, ReadFieldArgumentByte(1, 2) % ReadFieldArgumentByte(2, 3));
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CC404 RemainderWordOpcode
 * WHAT IT DOES: Opcode 8E, rema2: gives a variable the remainder of its division by a value, two bytes with a sign.
 * HOW: Zero as the divisor is not looked for.
 * Entry: nothing. Exit: goes on.
 */
s32 RemainderWordOpcode(void)
{
    TRACE_OPCODE("rema2", 3)
    WriteFieldVariableWord(1, 2, ReadFieldArgumentWord(1, 2) % ReadFieldArgumentWord(2, 3));
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CC4D8 IncreaseByteOpcode
 * WHAT IT DOES: Opcode 95, inc: adds 1 to a variable, one byte.
 * HOW: After the largest number comes the smallest one.
 * Entry: nothing. Exit: goes on.
 */
s32 IncreaseByteOpcode(void)
{
    TRACE_OPCODE("inc", 2)
    WriteFieldVariableByte(2, 2, ReadFieldArgumentByte(2, 2) + 1);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CC558 IncreaseByteCappedOpcode
 * WHAT IT DOES: Opcode 7A, inc!: adds 1 to a variable, one byte, and stops at a limit.
 * HOW: A variable at 255 stays there.
 * Entry: nothing. Exit: goes on.
 */
s32 IncreaseByteCappedOpcode(void)
{
    s16 result;

    TRACE_OPCODE("inc!", 2)
    result = ReadFieldArgumentByte(2, 2) + 1;
    if (result > 255) {
        result = 255;
    }
    WriteFieldVariableByte(2, 2, result);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CC5EC IncreaseWordOpcode
 * WHAT IT DOES: Opcode 96, inc2: adds 1 to a variable, two bytes with a sign.
 * HOW: After the largest number comes the smallest one.
 * Entry: nothing. Exit: goes on.
 */
s32 IncreaseWordOpcode(void)
{
    TRACE_OPCODE("inc2", 3)
    WriteFieldVariableWord(2, 2, ReadFieldArgumentWord(2, 2) + 1);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CC670 IncreaseWordCappedOpcode
 * WHAT IT DOES: Opcode 7B, inc2!: adds 1 to a variable, two bytes with a sign, and stops at a limit.
 * HOW: A variable at 32767 stays there.
 * Entry: nothing. Exit: goes on.
 */
s32 IncreaseWordCappedOpcode(void)
{
    s32 result;

    TRACE_OPCODE("inc2!", 3)
    result = ReadFieldArgumentWord(2, 2) + 1;
    if (result > 0x7FFF) {
        result = 0x7FFF;
    }
    WriteFieldVariableWord(2, 2, result);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CC70C DecreaseByteOpcode
 * WHAT IT DOES: Opcode 97, dec: takes 1 from a variable, one byte.
 * HOW: After the smallest number comes the largest one.
 * Entry: nothing. Exit: goes on.
 */
s32 DecreaseByteOpcode(void)
{
    TRACE_OPCODE("dec", 2)
    WriteFieldVariableByte(2, 2, ReadFieldArgumentByte(2, 2) - 1);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CC78C DecreaseByteCappedOpcode
 * WHAT IT DOES: Opcode 7C, dec!: takes 1 from a variable, one byte, and stops at a limit.
 * HOW: A variable at 0 stays there.
 * Entry: nothing. Exit: goes on.
 */
s32 DecreaseByteCappedOpcode(void)
{
    s16 result;

    TRACE_OPCODE("dec!", 2)
    result = ReadFieldArgumentByte(2, 2) - 1;
    if (result < 0) {
        result = 0;
    }
    WriteFieldVariableByte(2, 2, result);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CC824 DecreaseWordOpcode
 * WHAT IT DOES: Opcode 98, dec2: takes 1 from a variable, two bytes with a sign.
 * HOW: After the smallest number comes the largest one.
 * Entry: nothing. Exit: goes on.
 */
s32 DecreaseWordOpcode(void)
{
    TRACE_OPCODE("dec2", 3)
    WriteFieldVariableWord(2, 2, ReadFieldArgumentWord(2, 2) - 1);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CC8A8 DecreaseWordCappedOpcode
 * WHAT IT DOES: Opcode 7D, dec2!: takes 1 from a variable, two bytes with a sign, and stops at a limit.
 * HOW: The test has the lowest number without its sign, as in opcode 79. So every result is below it and becomes
 *      -32768.
 * Entry: nothing. Exit: goes on.
 */
s32 DecreaseWordCappedOpcode(void)
{
    s32 result;

    TRACE_OPCODE("dec2!", 3)
    result = ReadFieldArgumentWord(2, 2) - 1;
    if (result < 0x8000) {
        result = 0x8000;
    }
    WriteFieldVariableWord(2, 2, result);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CC944 RandomNumberOpcode
 * WHAT IT DOES: Opcode 99, randm: gives a variable a chance number of one byte.
 * HOW: Goes on in the table of 256 numbers by the step opcode 7F sets, and takes the number there.
 * Entry: nothing. Exit: goes on.
 */
s32 RandomNumberOpcode(void)
{
    TRACE_OPCODE("randm", 2)
    script_random_place += script_random_step;
    WriteFieldVariableByte(2, 2, random_numbers[script_random_place]);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CC9EC SeedRandomOpcode
 * WHAT IT DOES: Opcode 7F, rdmsd: sets the step by which opcode 99 goes through its table.
 * HOW: The step is 16 times the argument and 1. It is odd, so every number of the table comes up.
 * Entry: nothing. Exit: goes on.
 */
s32 SeedRandomOpcode(void)
{
    TRACE_OPCODE("rdmsd", 2)
    script_random_step = (ReadFieldArgumentByte(2, 2) << 4) + 1;
    PLACE += 3;
    return GO_ON;
}
