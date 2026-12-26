/* Opcodes for what lies over the whole picture: fades, shaking, the colours of the windows; and for the ground's
 * locks and the field the player came from. */
#include "ff7.h"
#include "script_engine.h"

/* Red, green and blue of each corner of the windows, one after the other. */
extern u8 window_colours[];
extern u8 chosenWindowGreen[];
extern u8 chosenWindowBlue[];

/*
 * @routine field 800D1654 FadeScreenOpcode
 * WHAT IT DOES: Opcode 6B, fade: starts a fade of the picture.
 * HOW: The arguments are the colour, the speed, the kind and the amount it begins with. Kinds 1, 5, 7 and 9
 *      begin one higher. The other kinds keep the amount there is.
 * Entry: nothing. Exit: goes on.
 */
s32 FadeScreenOpcode(void)
{
    TRACE_OPCODE("fade", 8)
    STATE->fadeMode = ARGUMENT(7);
    switch (STATE->fadeMode) {
    case 0:
        break;
    case 1:
    case 5:
    case 7:
    case 9:
        STATE->fadeAmount = ARGUMENT(8) + 1;
        break;
    case 2:
    case 6:
    case 8:
    case 10:
        STATE->fadeAmount = ARGUMENT(8);
        break;
    }
    STATE->fadeSpeed = ARGUMENT(6);
    STATE->fadeRed = ReadFieldArgumentByte(1, 3);
    STATE->fadeGreen = ReadFieldArgumentByte(2, 4);
    STATE->fadeBlue = ReadFieldArgumentByte(4, 5);
    PLACE += 9;
    return GO_ON;
}

/*
 * @routine field 800D184C FadeToColourOpcode
 * WHAT IT DOES: Opcode 25, nfade: starts a fade to a colour in a number of steps.
 * HOW: The arguments are the kind, the colour and the number of steps. The count of steps begins at 0.
 * Entry: nothing. Exit: goes on.
 */
s32 FadeToColourOpcode(void)
{
    TRACE_OPCODE("nfade", 8)
    STATE->fadeMode = ARGUMENT(3);
    STATE->fadeToRed = ReadFieldArgumentByte(1, 4);
    STATE->fadeToGreen = ReadFieldArgumentByte(2, 5);
    STATE->fadeToBlue = ReadFieldArgumentByte(3, 6);
    STATE->fadeAmount = 0;
    STATE->fadeSpeed = ReadFieldArgumentWord(4, 7);
    PLACE += 9;
    return GO_ON;
}

/*
 * @routine field 800D195C WaitForFadeOpcode
 * WHAT IT DOES: Opcode 6C, fadew: waits until the fade is over.
 * HOW: Kinds 1, 5, 7 and 9 end at 0, kinds 2, 6, 8 and 10 at 255. Kinds 0 and 4 are not waited for.
 *      For all others the amount counts up to the number of steps.
 * Entry: nothing. Exit: goes on, or the turn is over while the picture fades.
 */
s32 WaitForFadeOpcode(void)
{
    TRACE_OPCODE("fadew", 0)
    switch (STATE->fadeMode) {
    case 0:
    case 4:
        PLACE += 1;
        return GO_ON;
    case 1:
    case 5:
    case 7:
    case 9:
        if (STATE->fadeAmount == 0) {
            PLACE += 1;
            return GO_ON;
        }
        return TURN_OVER;
    case 2:
    case 6:
    case 8:
    case 10:
        if (STATE->fadeAmount >= 255) {
            PLACE += 1;
            return GO_ON;
        }
        return TURN_OVER;
    default:
        if (STATE->fadeAmount == STATE->fadeSpeed) {
            PLACE += 1;
            return GO_ON;
        }
        return TURN_OVER;
    }
}

/*
 * @routine field 800D1A80 LockTriangleOpcode
 * WHAT IT DOES: Opcode 6D, idlck: locks a triangle of the ground, or opens it.
 * HOW: Sets or clears the triangle's bit. Nobody walks onto a locked one.
 * Entry: nothing. Exit: goes on.
 */
s32 LockTriangleOpcode(void)
{
    s16 bit;
    s16 byte;
    s16 triangle;

    TRACE_OPCODE("idlck", 3)
    triangle = ARGUMENT(1);
    triangle |= ARGUMENT(2) << 8;
    byte = triangle / 8;
    bit = triangle % 8;
    if (ARGUMENT(3)) {
        STATE->triangleLocks[byte] |= 1 << bit;
    } else {
        STATE->triangleLocks[byte] &= ~(1 << bit);
    }
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800D1B94 GetWindowColourOpcode
 * WHAT IT DOES: Opcode 56, gwcol: puts the colour of a corner of the windows into three variables.
 * HOW: The first argument is the corner.
 * Entry: nothing. Exit: goes on.
 */
s32 GetWindowColourOpcode(void)
{
    s16 corner;

    TRACE_OPCODE("gwcol", 6)
    corner = ReadFieldArgumentByte(1, 3);
    corner *= 3;
    WriteFieldVariableByte(2, 4, window_colours[corner]);
    WriteFieldVariableByte(3, 5, chosenWindowGreen[corner]);
    WriteFieldVariableByte(4, 6, chosenWindowBlue[corner]);
    PLACE += 7;
    return GO_ON;
}

/*
 * @routine field 800D1C68 SetWindowColourOpcode
 * WHAT IT DOES: Opcode 57, swcol: sets the colour of a corner of the windows.
 * HOW: The arguments are the corner, red, green and blue.
 * Entry: nothing. Exit: goes on.
 */
s32 SetWindowColourOpcode(void)
{
    s16 corner;

    TRACE_OPCODE("swcol", 6)
    corner = ReadFieldArgumentByte(1, 3);
    corner *= 3;
    window_colours[corner] = ReadFieldArgumentByte(2, 4);
    chosenWindowGreen[corner] = ReadFieldArgumentByte(3, 5);
    chosenWindowBlue[corner] = ReadFieldArgumentByte(4, 6);
    PLACE += 7;
    return GO_ON;
}

/*
 * @routine field 800D1D3C GetPreviousFieldOpcode
 * WHAT IT DOES: Opcode 6E, lstmp: puts the field the player came from into a variable.
 * HOW: Reads it from the state of the field.
 * Entry: nothing. Exit: goes on.
 */
s32 GetPreviousFieldOpcode(void)
{
    TRACE_OPCODE("lstmp", 2)
    WriteFieldVariableWord(2, 2, STATE->previousField);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800D1DB8 ShakeScreenOpcode
 * WHAT IT DOES: Opcode 5E, shake: shakes the picture, or lets it rest.
 * HOW: Bit 0 of the first argument is for left and right, bit 1 for up and down. Each has a size and a number of steps.
 * Entry: nothing. Exit: goes on.
 */
s32 ShakeScreenOpcode(void)
{
    s16 ways;

    TRACE_OPCODE("shake", 7)
    ways = ARGUMENT(3);
    if (ways & 1) {
        STATE->shakeX.on = 1;
        STATE->shakeX.size = ReadFieldArgumentByte(1, 4);
        STATE->shakeX.steps = ReadFieldArgumentByte(2, 5);
    } else {
        STATE->shakeX.on = 0;
    }
    if (ways & 2) {
        STATE->shakeY.on = 1;
        STATE->shakeY.size = ReadFieldArgumentByte(3, 6);
        STATE->shakeY.steps = ReadFieldArgumentByte(4, 7);
    } else {
        STATE->shakeY.on = 0;
    }
    PLACE += 8;
    return GO_ON;
}
