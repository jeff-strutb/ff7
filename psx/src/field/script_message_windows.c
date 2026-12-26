/* Opcodes that show messages and questions, and those that place, shape and close the message windows. */
#include "ff7.h"
#include "script_opcodes.h"

extern u8 windowOwner[];
extern u8 scriptLocksPlayer;

s32 SetWindowOpcode(void);
void ResetFieldWindow(s16 window);
s32 RequestFieldWindowClose(s16 window);
void SetFieldWindowMode(s16 window, s16 look, s16 closing);
void PlaceFieldWindow(s16 window, s16 x, s16 y, s16 width, s16 height);
void MoveFieldWindow(s16 window, s16 x, s16 y);
void SetFieldWindowHeight(s16 window, s16 height);
s32 RunFieldMessage(u8 window, u8 text);
s32 RunFieldQuestion(u8 window, u8 text, u8 first, u8 last, s16 *answer);
s32 SetMapName(s16 text);

/*
 * @routine field 800CAF60 ShowMessageOpcode
 * WHAT IT DOES: Opcode 40, mes: shows a message in a window.
 * HOW: The arguments are the window and the text. The message runs on by one step each turn.
 * Entry: nothing. Exit: goes on when the message is over, else the turn is over.
 */
s32 ShowMessageOpcode(void)
{
    s16 window;
    s16 text;

    TRACE_OPCODE("mes", 2)
    window = ARGUMENT(1);
    text = ARGUMENT(2);
    if (RunFieldMessage(window, text)) {
        PLACE += 3;
        return GO_ON;
    }
    return TURN_OVER;
}

/*
 * @routine field 800CB01C SetMapNameOpcode
 * WHAT IT DOES: Opcode 43, mpnam: sets the name of the place that the menu shows.
 * HOW: The argument is a text of the field.
 * Entry: nothing. Exit: goes on.
 */
s32 SetMapNameOpcode(void)
{
    s16 text;

    TRACE_OPCODE("mpnam", 1)
    text = ARGUMENT(1);
    SetMapName(text);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800CB0B8 AskQuestionOpcode
 * WHAT IT DOES: Opcode 48, ask: shows a question in a window and gives a variable the number of the line chosen.
 * HOW: The arguments are the window, the text and the first and last line that can be chosen. The variable is read and
 *      written each turn, so it holds the line the hand is at. The player stands still until the answer is given,
 *      then the lock a script last set holds again.
 * Entry: nothing. Exit: goes on when the question is answered, else the turn is over.
 */
s32 AskQuestionOpcode(void)
{
    s16 answer;

    TRACE_OPCODE("ask", 6)
    answer = ReadFieldArgumentByte(2, 6);
    if (RunFieldQuestion(ARGUMENT(2), ARGUMENT(3), ARGUMENT(4), ARGUMENT(5), &answer)) {
        WriteFieldVariableByte(2, 6, answer);
        fieldState->playerLocked = scriptLocksPlayer;
        PLACE += 7;
        return GO_ON;
    }
    WriteFieldVariableByte(2, 6, answer);
    fieldState->playerLocked = 1;
    return TURN_OVER;
}

/*
 * @routine field 800CB1CC CloseWindowOpcode
 * WHAT IT DOES: Opcode 2E, wcls!: closes a window and waits until it is gone.
 * HOW: Tells the window to close and lets it run on by one step, whoever opened it.
 * Entry: nothing. Exit: goes on when the window belongs to nobody, else the turn is over.
 */
s32 CloseWindowOpcode(void)
{
    s16 window;

    TRACE_OPCODE("wcls!", 0)
    window = ARGUMENT(1);
    if (windowOwner[window] == NOBODY) {
        PLACE += 2;
        return GO_ON;
    }
    RequestFieldWindowClose(window);
    RunFieldMessage(window, 0);
    return TURN_OVER;
}

/*
 * @routine field 800CB28C ResizeWindowOpcode
 * WHAT IT DOES: Opcode 2F, wsizw: gives a window its place and size as soon as it is free.
 * HOW: While the entity itself has the window open it is told to close. While another has it the entity waits.
 * Entry: nothing. Exit: goes on when the window is placed, else the turn is over.
 */
s32 ResizeWindowOpcode(void)
{
    s16 window;

    TRACE_OPCODE("wsizw", 8)
    window = ARGUMENT(1);
    if (windowOwner[window] == NOBODY) {
        return SetWindowOpcode();
    }
    if (windowOwner[window] == currentEntity) {
        RequestFieldWindowClose(window);
        RunFieldMessage(window, 0);
    }
    return TURN_OVER;
}

/*
 * @routine field 800CB354 SetWindowOpcode
 * WHAT IT DOES: Opcode 50, wsize: gives a window its place and size.
 * HOW: The arguments are the window, then x, y, width and height, two bytes each.
 * Entry: nothing. Exit: goes on.
 */
s32 SetWindowOpcode(void)
{
    s16 window, x, y, width, height;

    TRACE_OPCODE("wsize", 8)
    window = ARGUMENT(1);
    x = ARGUMENT(2);
    x |= ARGUMENT(3) << 8;
    y = ARGUMENT(4);
    y |= ARGUMENT(5) << 8;
    width = ARGUMENT(6);
    width |= ARGUMENT(7) << 8;
    height = ARGUMENT(8);
    height |= ARGUMENT(9) << 8;
    PlaceFieldWindow(window, x, y, width, height);
    PLACE += 10;
    return GO_ON;
}

/*
 * @routine field 800CB450 SetWindowRowsOpcode
 * WHAT IT DOES: Opcode 55, wrow: gives a window the height for a number of lines.
 * HOW: A line is 16 high, the border 9.
 * Entry: nothing. Exit: goes on.
 */
s32 SetWindowRowsOpcode(void)
{
    s16 window;
    s16 rows;

    TRACE_OPCODE("wrow", 2)
    window = ARGUMENT(1);
    rows = ARGUMENT(2);
    SetFieldWindowHeight(window, rows * 16 + 9);
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CB4F8 MoveWindowOpcode
 * WHAT IT DOES: Opcode 51, wmove: moves a window.
 * HOW: The arguments are the window and the way across and down, two bytes each.
 * Entry: nothing. Exit: goes on.
 */
s32 MoveWindowOpcode(void)
{
    s16 window, x, y;

    TRACE_OPCODE("wmove", 8)
    window = ARGUMENT(1);
    x = ARGUMENT(2);
    x |= ARGUMENT(3) << 8;
    y = ARGUMENT(4);
    y |= ARGUMENT(5) << 8;
    MoveFieldWindow(window, x, y);
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800CB5C0 ResetWindowOpcode
 * WHAT IT DOES: Opcode 53, wrest: puts a window back to its usual place, size and state.
 * HOW: The argument is the window.
 * Entry: nothing. Exit: goes on.
 */
s32 ResetWindowOpcode(void)
{
    s16 window;

    TRACE_OPCODE("wrest", 1)
    window = ARGUMENT(1);
    ResetFieldWindow(window);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800CB660 RequestWindowCloseOpcode
 * WHAT IT DOES: Opcode 54, wclse: tells a window to close.
 * HOW: The argument is the window.
 * Entry: nothing. Exit: goes on when the window is closed, else the turn is over.
 */
s32 RequestWindowCloseOpcode(void)
{
    s16 window;

    TRACE_OPCODE("wclse", 1)
    window = ARGUMENT(1);
    if (RequestFieldWindowClose(window)) {
        PLACE += 2;
        return GO_ON;
    }
    return TURN_OVER;
}

/*
 * @routine field 800CB718 SetWindowModeOpcode
 * WHAT IT DOES: Opcode 52, wmode: says how a window is drawn and whether the player can close it.
 * HOW: The arguments are the window, its look and the way it closes.
 * Entry: nothing. Exit: goes on.
 */
s32 SetWindowModeOpcode(void)
{
    s16 window, look, closing;

    TRACE_OPCODE("wmode", 3)
    window = ARGUMENT(1);
    look = ARGUMENT(2);
    closing = ARGUMENT(3);
    SetFieldWindowMode(window, look, closing);
    PLACE += 4;
    return GO_ON;
}
