/* The text windows of the field: their place and state, and the frame by frame run of a message or a question. */
#include "ff7.h"
#include "message_windows.h"
#include "debug_windows.h"

/* A command for the sound driver. */
typedef struct {
    s16 command;
    s16 unk02;
    s32 values[6];          /* 0x04 */
} SoundCommand;

extern SoundCommand sound_command;
extern u8 script_error_flag;
extern u8 script_run_mode;

#define SOUND_EFFECT_AT 48
#define EVENTS_STOPPED 4

void ClearSoundCommand(void);
void RunSoundCommand(void);

/*
 * @routine field 800D4838 FieldMessageNothing
 * WHAT IT DOES: Nothing. Nothing is known to call it.
 * HOW: It is empty.
 * Entry: nothing. Exit: nothing.
 */
void FieldMessageNothing(void)
{
}

/*
 * @routine field 800D4840 ScriptTracePrint
 * WHAT IT DOES: Nothing: the place where the trace of the scripts printed a line.
 * HOW: It is empty.
 * Entry: the line. Exit: nothing.
 */
void ScriptTracePrint(u8 *line)
{
}

/*
 * @routine field 800D4848 ScriptErrorShow
 * WHAT IT DOES: Shows an error in a red window of the makers and stops the scripts.
 * HOW: The window is number 0 in the middle of the screen. In the Japanese release the routine is empty.
 * Entry: the text of the error. Exit: script_error_flag is 1, and script_run_mode keeps the scripts from running.
 */
void ScriptErrorShow(u8 *message)
{
#ifndef JAPAN
    DebugWindowOpen(0, 100, 100, 150, 12);
    DebugWindowColor(0, 127, 0, 0);
    DebugWindowPrint(0, message);
    script_error_flag = 1;
    script_run_mode = EVENTS_STOPPED;
#endif
}

/*
 * @routine field 800D48C0 InitFieldMessages
 * WHAT IT DOES: Makes the four windows ready for a new field and finds its texts.
 * HOW: The script section says where the texts begin; 0 means there are none.
 * Entry: nothing. Exit: field_texts is the texts or NULL.
 */
void InitFieldMessages(void)
{
    s32 i;

    openWindowCount = 0;
    for (i = 0; i < 4; i++) {
        ResetFieldWindow(i);
    }
    if (fieldScript->textsAt) {
        field_texts = (u8 *)fieldScript + fieldScript->textsAt;
    } else {
        field_texts = NULL;
    }
}

/*
 * @routine field 800D493C ResetFieldWindow
 * WHAT IT DOES: Puts one window back to its first place, size and state.
 * HOW: Window 1 lies at the top, the others at the bottom. The eight numbers a text can show are cleared.
 * Entry: the window. Exit: nothing.
 */
void ResetFieldWindow(s16 window)
{
    s32 i;

    switch (window) {
    case 1:
        fieldWindows[window].y = 8;
        break;
    default:
        fieldWindows[window].y = 149;
    }
    fieldWindows[window].x = 8;
    fieldWindows[window].width = 304;
    fieldWindows[window].height = 73;
    fieldWindows[window].shownWidth = 1;
    fieldWindows[window].shownHeight = 1;
    fieldWindows[window].state = WINDOW_CLOSED;
    fieldWindows[window].style = 0;
    fieldWindows[window].extraKind = 0;
    fieldWindows[window].numberOption = 0;
    fieldWindows[window].numberDigits = 6;
    fieldWindows[window].extraX = 0;
    fieldWindows[window].extraY = 0;
    fieldWindows[window].lockFlags = 0;
    windowOwner[window] = NOBODY;
    for (i = 0; i < 8; i++) {
        messageVarBank[window][i] = 0;
        messageVarPlace[window][i] = 0;
    }
    window_rest_frames[window] = 0;
    TRACE_VALUE("mes reset=", window, 1)
}

/*
 * @routine field 800D4B28 RequestFieldWindowClose
 * WHAT IT DOES: Tells a window to close.
 * HOW: One that writes, waits for the button or moves a line up begins to shrink. While it opens the answer is 0, so it
 *      can be asked again. In the other states nothing happens and the answer is 1.
 * Entry: the window. Exit: 0 while it opens, else 1.
 */
s32 RequestFieldWindowClose(s16 window)
{
    switch (fieldWindows[window].state) {
    case WINDOW_OPENS:
        return 0;
    case WINDOW_WRITES:
    case WINDOW_FULL:
    case WINDOW_ENDED:
    case WINDOW_MOVES_UP:
    case WINDOW_ASKS_UP:
    case WINDOW_ASKS_ON:
        fieldWindows[window].state = WINDOW_CLOSES;
        return 1;
    default:
        return 1;
    }
}

/*
 * @routine field 800D4BC0 SetFieldWindowMode
 * WHAT IT DOES: Sets how a window is drawn and whether the player may close it.
 * HOW: Stores both.
 * Entry: the window, the style, the locks. Exit: nothing.
 */
void SetFieldWindowMode(s16 window, s16 style, s16 locks)
{
    fieldWindows[window].style = style;
    fieldWindows[window].lockFlags = locks;
}

/*
 * @routine field 800D4BFC CloseAllFieldWindows
 * WHAT IT DOES: Closes all windows at once.
 * HOW: Clears the state, length, owner and rest of each.
 * Entry: nothing. Exit: nothing.
 */
void CloseAllFieldWindows(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        fieldWindows[i].state = WINDOW_CLOSED;
        fieldWindows[i].shownLength = 0;
        windowOwner[i] = NOBODY;
        window_rest_frames[i] = 0;
    }
    openWindowCount = 0;
}

/*
 * @routine field 800D4C68 PlaceFieldWindow
 * WHAT IT DOES: Sets the place and size of a window and keeps it on the screen.
 * HOW: It stays between 8 and 312 across and between 8 and 224 down. What lies outside is moved in and traced.
 * Entry: the window, its corner, its width and height. Exit: nothing.
 */
void PlaceFieldWindow(s16 window, s16 x, s16 y, s16 width, s16 height)
{
    if (x < 8) {
        TRACE_VALUE("win limit x=", x, 2)
        x = 8;
    }
    if (x + width > 312) {
        TRACE_VALUE("win limit x=", x + width, 3)
        x = 312 - width;
    }
    if (y < 8) {
        TRACE_VALUE("win limit y=", y, 2)
        y = 8;
    }
    if (y + height > 224) {
        TRACE_VALUE("win limit y=", y + height, 3)
        y = 224 - height;
    }
    fieldWindows[window].x = x;
    fieldWindows[window].y = y;
    fieldWindows[window].width = width;
    fieldWindows[window].height = height;
}

/*
 * @routine field 800D4E24 MoveFieldWindow
 * WHAT IT DOES: Moves a window by a distance.
 * HOW: Adds it to the corner; the edge of the screen is not looked at.
 * Entry: the window, the way across, the way down. Exit: nothing.
 */
void MoveFieldWindow(s16 window, s16 x, s16 y)
{
    fieldWindows[window].x += x;
    fieldWindows[window].y += y;
}

/*
 * @routine field 800D4E88 SetFieldWindowHeight
 * WHAT IT DOES: Sets the height of a window.
 * HOW: Stores it.
 * Entry: the window, the height. Exit: nothing.
 */
void SetFieldWindowHeight(s16 window, s16 height)
{
    fieldWindows[window].height = height;
}

/*
 * @routine field 800D4EB4 RunFieldMessage
 * WHAT IT DOES: Shows a message in a window, one step a frame, until it is closed.
 * HOW: The window's state says what is due: open, write, wait for the button, move the text, close. A window whose lock 1
 *      is set stays when the text has ended.
 * Entry: the window, the text's number. Exit: 1 when the message is over, else 0.
 */
s32 RunFieldMessage(u8 window, u8 text)
{
    switch (fieldWindows[window].state) {
    case WINDOW_CLOSED:
        if (OpenFieldWindow(window, text)) {
            return 1;
        }
        break;
    case WINDOW_OPENS:
        GrowFieldWindow(window);
        break;
    case WINDOW_WRITES:
        WriteFieldWindowText(window);
        break;
    case WINDOW_MOVES_UP:
        ScrollFieldWindowLine(window);
        break;
    case WINDOW_MOVES_OUT:
        ScrollFieldWindowPage(window);
        break;
    case WINDOW_ASKS_ON:
        if (fieldState->mappedKeysPressed & BUTTON) {
            fieldWindows[window].state = WINDOW_WRITES;
        }
        break;
    case WINDOW_RESTS:
        if (window_rest_frames[window] == 0) {
            fieldWindows[window].state = WINDOW_WRITES;
        } else {
            window_rest_frames[window]--;
        }
        break;
    case WINDOW_FULL:
        if (fieldState->mappedKeysPressed & BUTTON) {
            if (fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 - 1 + window_lines_up[window]) {
                fieldWindows[window].state = WINDOW_MOVES_UP;
                fieldWindows[window].textScroll -= 2;
                window_lines_up[window]++;
            }
        }
        break;
    case WINDOW_ENDED:
        if (!(fieldWindows[window].lockFlags & 1)) {
            if (fieldState->mappedKeysPressed & BUTTON) {
                fieldWindows[window].state = WINDOW_CLOSES;
                ShrinkFieldWindow(window);
            }
        }
        break;
    case WINDOW_ASKS_PAGE:
        if (fieldState->mappedKeysPressed & BUTTON) {
            StartFieldWindowPage(window);
        }
        break;
    case WINDOW_ASKS_UP:
        if (fieldState->mappedKeysPressed & BUTTON) {
            fieldWindows[window].state = WINDOW_MOVES_OUT;
            window_page_way[window] = fieldWindows[window].lineCount * 16 + 17;
            fieldWindows[window].textScroll -= 2;
        }
        break;
    case WINDOW_NEW_PAGE:
        StartFieldWindowPage(window);
        break;
    case WINDOW_CLOSES_5:
    case WINDOW_CLOSES:
        if (ShrinkFieldWindow(window)) {
            return 1;
        }
    }
    return 0;
}

/*
 * @routine field 800D5228 RunFieldQuestion
 * WHAT IT DOES: Shows a message with answers and gives the chosen one.
 * HOW: As RunFieldMessage. When the text has ended, the keys up and down move the hand between the first and the last
 *      line of the answers, with a sound, and the button takes one.
 * Entry: the window, the text's number, the first and last line of the answers, where the chosen line is kept.
 * Exit: 1 when the question is over, else 0.
 */
s32 RunFieldQuestion(u8 window, u8 text, u8 first, u8 last, s16 *choice)
{
    switch (fieldWindows[window].state) {
    case WINDOW_CLOSED:
        if (OpenFieldWindow(window, text)) {
            return 1;
        }
        break;
    case WINDOW_OPENS:
        GrowFieldWindow(window);
        break;
    case WINDOW_WRITES:
        WriteFieldWindowText(window);
        break;
    case WINDOW_MOVES_UP:
        ScrollFieldWindowLine(window);
        break;
    case WINDOW_MOVES_OUT:
        ScrollFieldWindowPage(window);
        break;
    case WINDOW_ASKS_ON:
        if (fieldState->mappedKeysPressed & BUTTON) {
            fieldWindows[window].state = WINDOW_WRITES;
        }
        break;
    case WINDOW_RESTS:
        if (window_rest_frames[window] == 0) {
            fieldWindows[window].state = WINDOW_WRITES;
        } else {
            window_rest_frames[window]--;
        }
        break;
    case WINDOW_FULL:
        if (fieldState->mappedKeysPressed & BUTTON) {
            if (fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 - 1 + window_lines_up[window]) {
                fieldWindows[window].state = WINDOW_MOVES_UP;
                fieldWindows[window].textScroll -= 2;
                window_lines_up[window]++;
            }
        }
        break;
    case WINDOW_ENDED:
        if (!(fieldWindows[window].lockFlags & 1)) {
            fieldWindows[window].cursorShown = 1;
            if (fieldState->keysPressed & KEY_UP) {
                if (*choice > first) {
                    PlayQuestionSound();
                }
                (*choice)--;
            }
            if (fieldState->keysPressed & KEY_DOWN) {
                if (*choice < last) {
                    PlayQuestionSound();
                }
                (*choice)++;
            }
            if (*choice < first) {
                *choice = first;
            }
            if (*choice > last) {
                *choice = last;
            }
            fieldWindows[window].cursorX = 5;
            fieldWindows[window].cursorY = *choice * 16 + 6;
            if (fieldState->mappedKeysPressed & BUTTON) {
                PlayQuestionSound();
                fieldWindows[window].state = WINDOW_CLOSES;
                ShrinkFieldWindow(window);
            }
        }
        break;
    case WINDOW_ASKS_PAGE:
        if (fieldState->mappedKeysPressed & BUTTON) {
            StartFieldWindowPage(window);
        }
        break;
    case WINDOW_ASKS_UP:
        if (fieldState->mappedKeysPressed & BUTTON) {
            fieldWindows[window].state = WINDOW_MOVES_OUT;
            window_page_way[window] = fieldWindows[window].lineCount * 16 + 17;
            fieldWindows[window].textScroll -= 2;
        }
        break;
    case WINDOW_NEW_PAGE:
        StartFieldWindowPage(window);
        break;
    case WINDOW_CLOSES_5:
    case WINDOW_CLOSES:
        if (ShrinkFieldWindow(window)) {
            fieldWindows[window].cursorShown = 0;
            return 1;
        }
        fieldWindows[window].cursorShown ^= 1;
    }
    return 0;
}

/*
 * @routine field 800D5750 PlayQuestionSound
 * WHAT IT DOES: Plays the sound of the hand in a question.
 * HOW: Sound 1 from the middle.
 * Entry: nothing. Exit: nothing.
 */
void PlayQuestionSound(void)
{
    ClearSoundCommand();
    sound_command.command = SOUND_EFFECT_AT;
    sound_command.values[0] = 1;
    sound_command.values[1] = 64;
    RunSoundCommand();
}
