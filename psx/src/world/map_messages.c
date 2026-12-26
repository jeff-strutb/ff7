/* The message window of the world map: opening it, writing the text letter by letter, closing it. */
#include "map_records.h"

/* One message window with its text. 0x30 bytes. */
typedef struct {
    u8 *text;                   /* 00 */
    s16 x, y;                   /* 04 */
    s16 width, height;          /* 08 */
    s16 shownWidth;             /* 0C: while the window opens or closes */
    s16 shownHeight;            /* 0E */
    s16 textScroll;             /* 10 */
    s16 shownLength;            /* 12: characters shown so far */
    s16 textLength;             /* 14: characters of the page */
    s16 lineCount;              /* 16: lines of the page */
    u8 unk18;
    u8 style;                   /* 19 */
    u8 cursorShown;             /* 1A */
    u8 extraKind;               /* 1B: 1 adds a clock, 2 a number */
    u8 numberOption;            /* 1C */
    u8 numberDigits;            /* 1D */
    u8 unk1E[2];
    s32 number;                 /* 20 */
    s16 cursorX, cursorY;       /* 24 */
    s16 extraX, extraY;         /* 28 */
    s16 state;                  /* 2C: step in opening, writing and closing, 0 for closed */
    u16 lockFlags;              /* 2E: 2 shows the text at once */
} MessageWindow;

/* The file with the map's texts. */
typedef struct {
    u32 unk00;
    u16 textsAt;                /* 04 */
} MessageFile;

/* Codes in a text. */
#define END 0xFF
#define NEW_LINE 0xE7
#define FIRST_NAME 0xEA         /* nine characters by number, then the three of the party */
#define FIRST_MEMBER 0xF3
#ifdef JAPAN
#define NAME_LENGTH 6
#else
#define NAME_LENGTH 9
#endif
#define UNKNOWN_LETTER 0xD2

extern MessageWindow fieldWindows[];
extern u8 windowOwner[];
extern u8 currentEntity;
extern u8 openWindowCount;
extern MessageFile *fieldScript;
extern FieldState *fieldState;
extern u8 mapName[];
extern u8 fieldMessageSpeed;
extern u8 script_trace;
extern u8 tempVars[];
extern u8 digit_letters[];

extern s16 choice_first_line;
extern s16 choice_last_line;
extern s16 choice_line;
extern u8 *message_texts;
extern s16 message_hold_frames[];
extern s16 message_credit[];
extern s16 window_lines_up[];
extern s16 message_name_at[];
extern u8 *message_from[];
extern u8 message_page[][256];
extern u8 message_number_kinds[][4];
extern u16 message_numbers[][4];
extern s16 message_number[];
extern s16 message_number_at[];
extern u8 message_number_text[][8];
extern u16 message_wait[];

s32 PadReadInOwnOrder(void);
void DrawFieldWindows(MessageWindow *windows, s32 count, u32 *ot, s32 buffer);
u8 *GetCharacterName(s32 character);
void RunSoundCommand(void);
s32 AskWorldWindowToClose(s32 window);
void SetWorldWindowStyle(s32 window, s16 style, s16 locks);
void SetWorldWindowFrame(s32 window, s16 x, s16 y, s16 width, s16 height);
s32 RunWorldWindow(s32 window, u8 text);
s32 RunWorldChoiceWindow(s32 window, u8 text, u8 first, u8 last, s16 *choice);
void WriteWorldNumber(u16 value, u8 *to);
void WriteWorldNumberBaseSixteen(u16 value, u8 *to);

void ShowDebugValue(char *what, s32 value, s32 digits);
void ReportWorldWindowError(char *what);
void ResetWorldWindows(void);
void ResetWorldWindow(s16 window);
u16 GetWorldTextNumber(s16 window);
void WriteWorldNumberPadded(u16 value, u8 *to);

/*
 * @routine world 800B8488 StartWorldMessages
 * WHAT IT DOES: Resets the message window of the world map.
 * HOW: The routines are those of the field: nobody owns the window, the texts are the map's, and the state with the
 *      buttons is that of the field.
 * Entry: the file with the texts. Exit: nothing.
 */
void StartWorldMessages(MessageFile *file)
{
    windowOwner[0] = 255;
    currentEntity = 255;
    fieldScript = file;
    fieldScript->textsAt = 8;
    ResetWorldWindows();
    fieldState = &field_state;
}

/*
 * @routine world 800B84D8 ShowWorldMessage
 * WHAT IT DOES: Shows a message.
 * HOW: Only when the window is closed. There is no choice in it.
 * Entry: the text's number. Exit: nothing.
 */
void ShowWorldMessage(u8 text)
{
    if (!fieldWindows[0].state) {
        choice_first_line = choice_last_line = 0;
        RunWorldWindow(0, text);
    }
}

/*
 * @routine world 800B851C AskWorldChoice
 * WHAT IT DOES: Shows a message with a choice.
 * HOW: Only when the window is closed. Keeps between which lines the player chooses.
 * Entry: the text's number, the first line of the choice, the last. Exit: nothing.
 */
void AskWorldChoice(s16 text, s16 first, s16 last)
{
    if (!fieldWindows[0].state) {
        choice_first_line = first;
        choice_last_line = last;
        RunWorldChoiceWindow(0, text, choice_first_line, choice_last_line, &choice_line);
    }
}

/*
 * @routine world 800B857C IsWorldMessageOpen
 * WHAT IT DOES: Says whether the message window is open.
 * HOW: Its state is not 0.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsWorldMessageOpen(void)
{
    return fieldWindows[0].state != 0;
}

/*
 * @routine world 800B858C CloseWorldMessage
 * WHAT IT DOES: Closes the message window.
 * HOW: Unless it is closed or closing, state 7, already.
 * Entry: nothing. Exit: 1 while it is still open, else 0.
 */
s32 CloseWorldMessage(void)
{
    if (fieldWindows[0].state && fieldWindows[0].state != 7) {
        AskWorldWindowToClose(0);
    }
    return fieldWindows[0].state != 0;
}

/*
 * @routine world 800B85D4 UpdateWorldMessages
 * WHAT IT DOES: Moves and draws the message window of the world map.
 * HOW: Only while it is open. Reads the buttons for it, does a step of the message, with or without a choice, and draws.
 * Entry: nothing. Exit: nothing.
 */
void UpdateWorldMessages(void)
{
    s32 keys;

    if (fieldWindows[0].state) {
        keys = PadReadInOwnOrder();
        fieldState->keysPressed = keys & ~fieldState->keysHeld;
        fieldState->keysHeld = keys;
        keys = PadReadInOwnOrder();
        fieldState->mappedKeysPressed = keys & ~fieldState->mappedKeysHeld;
        fieldState->mappedKeysHeld = keys;
        if (choice_first_line || choice_last_line) {
            RunWorldChoiceWindow(0, 0, choice_first_line, choice_last_line, &choice_line);
        } else {
            RunWorldWindow(0, 0);
        }
        DrawFieldWindows(fieldWindows, 1, world_ordering_table, GetWorldBufferIndex() == 0);
    }
}

/*
 * @routine world 800B86C4 GetWorldChoice
 * WHAT IT DOES: Gives the line the player chose.
 * HOW: Only when the window is closed again.
 * Entry: nothing. Exit: the line, -1 while the window is open.
 */
s32 GetWorldChoice(void)
{
    return !fieldWindows[0].state ? choice_line : -1;
}

/*
 * @routine world 800B86E8 SetWorldMessageFrame
 * WHAT IT DOES: Sets the place and size of the message window.
 * HOW: Hands them to SetWorldWindowFrame.
 * Entry: the rectangle, NULL to leave it. Exit: nothing.
 */
void SetWorldMessageFrame(RECT *rect)
{
    if (rect) {
        SetWorldWindowFrame(0, rect->x, rect->y, rect->w, rect->h);
    }
}

/*
 * @routine world 800B8720 SetWorldMessageStyle
 * WHAT IT DOES: Sets how the message window looks and closes.
 * HOW: Hands both to SetWorldWindowStyle.
 * Entry: the style, the locks. Exit: nothing.
 */
void SetWorldMessageStyle(s32 style, s32 locks)
{
    SetWorldWindowStyle(0, style, locks);
}

/*
 * @routine world 800B8750 ShowDebugValue
 * WHAT IT DOES: Nothing: a place where a value was shown for a test.
 * HOW: It is empty.
 * Entry: what it is, the value, its digits. Exit: nothing.
 */
void ShowDebugValue(char *what, s32 value, s32 digits)
{
}

/*
 * @routine world 800B8758 ReportWorldWindowError
 * WHAT IT DOES: Nothing: a place where an error was shown for a test.
 * HOW: It is empty.
 * Entry: the text. Exit: nothing.
 */
void ReportWorldWindowError(char *what)
{
}

/*
 * @routine world 800B8760 ResetWorldWindows
 * WHAT IT DOES: Sets the message windows up. The world map has one.
 * HOW: No window is open, each is reset, and the place of the texts is worked out.
 * Entry: nothing. Exit: nothing.
 */
void ResetWorldWindows(void)
{
    s32 i;

    openWindowCount = 0;
    for (i = 0; i < 1; i++) {
        ResetWorldWindow(i);
    }
    if (fieldScript->textsAt) {
        message_texts = (u8 *)fieldScript + fieldScript->textsAt;
    } else {
        message_texts = NULL;
    }
}

/*
 * @routine world 800B87D8 ResetWorldWindow
 * WHAT IT DOES: Resets a message window.
 * HOW: Gives it the usual place and size, no clock or number, and clears the four numbers a text can show. Window 1
 *      would lie at the top, all others below.
 * Entry: the window. Exit: nothing.
 */
void ResetWorldWindow(s16 window)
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
    fieldWindows[window].state = 0;
    fieldWindows[window].style = 0;
    fieldWindows[window].extraKind = 0;
    fieldWindows[window].numberOption = 0;
    fieldWindows[window].numberDigits = 6;
    fieldWindows[window].extraX = 0;
    fieldWindows[window].extraY = 0;
    fieldWindows[window].lockFlags = 0;
    windowOwner[window] = 255;
    for (i = 0; i < 4; i++) {
        message_number_kinds[window][i] = 0;
        message_numbers[window][i] = 0;
    }
    message_wait[window] = 0;
    if (script_trace & 3) {
        ShowDebugValue("mes reset=", window, 1);
    }
}

/*
 * @routine world 800B8A98 CloseAllWorldWindows
 * WHAT IT DOES: Closes the message windows at once. Nothing is known to call it.
 * HOW: Clears state, length, owner and wait of each.
 * Entry: nothing. Exit: nothing.
 */
void CloseAllWorldWindows(void)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        fieldWindows[i].state = 0;
        fieldWindows[i].shownLength = 0;
        windowOwner[i] = 255;
        message_wait[i] = 0;
    }
    openWindowCount = 0;
}

/*
 * @routine world 800B95E8 PlayWorldChoiceSound
 * WHAT IT DOES: Plays the sound of the hand in a choice.
 * HOW: Sound command 48 with sound 1, in the middle.
 * Entry: nothing. Exit: nothing.
 */
void PlayWorldChoiceSound(void)
{
    sound_command.op = 48;
    sound_first_value = 1;
    sound_second_value = 64;
    RunSoundCommand();
}

/* Puts the letter the text stands at on the page. */
#define COPY_LETTER(w) \
    message_page[w][fieldWindows[w].textLength] = *message_from[w]; \
    message_from[w]++; \
    fieldWindows[w].textLength++

/* Puts a letter of a name or a number on the page. */
#define PUT_LETTER(w, letter, at) \
    message_page[w][fieldWindows[w].textLength] = (letter); \
    fieldWindows[w].textLength++; \
    (at)++; \
    fieldWindows[w].shownLength++; \
    message_credit[w] -= step

/*
 * @routine world 800B9B2C WriteWorldWindowText
 * WHAT IT DOES: Writes the next letters of a message into its window.
 * HOW: Each frame gives some credit, by the option for the speed and by how long the button is held; each letter costs a
 *      part of it. Names, numbers and saved text stand in the text as codes and are put on the page letter by letter,
 *      so the text stays at the code until they are done. A full window waits in state 4, the end of a page
 *      gives 14, the end of the text 6. Code FE leads another code: DC and E0 wait in their own way, DD waits a time, DE,
 *      DF and E1 are three ways to write a number, E2 a piece of the saved variables, D2 to DB and E9 are kept for
 *      the drawing.
 * Entry: the window. Exit: nothing.
 */
void WriteWorldWindowText(s16 window)
{
    u16 count;
    s16 i;
    s16 credit;
    s16 step;
    u8 *name;
    u16 value;

    if (windowOwner[window] != currentEntity) {
        if (script_trace & 3) {
            ShowDebugValue("mes busy=", window, 1);
        }
        return;
    }
    if (fieldWindows[window].lockFlags & 2) {
        credit = 256;
        step = 1;
    } else {
        if (fieldState->mappedKeysHeld & 0x20) {
            message_hold_frames[window]++;
            if (message_hold_frames[window] > 128) {
                message_hold_frames[window] = 128;
            }
        } else {
            message_hold_frames[window]--;
            if (message_hold_frames[window] <= 1) {
                message_hold_frames[window] = 1;
            }
        }
        if (fieldMessageSpeed < 128) {
            credit = ((128 - fieldMessageSpeed) >> 5) + 2;
            step = 1;
        } else {
            credit = 2;
            step = ((fieldMessageSpeed - 128) >> 5) + 1;
        }
    }
    message_credit[window] += credit + (message_hold_frames[window] >> 4) * step;
    while (message_credit[window] > step) {
        switch (*message_from[window]) {
        case END:
            fieldWindows[window].state = 6;
            message_credit[window] = 0;
            goto done;
        case NEW_LINE:
            if (fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 - 1 + window_lines_up[window]) {
                fieldWindows[window].state = 4;
                message_hold_frames[window] = 1;
                message_credit[window] = 0;
                goto done;
            }
            COPY_LETTER(window);
            fieldWindows[window].lineCount++;
            break;
        case 0xE8:
        case 0xE9:
            message_from[window]++;
            fieldWindows[window].state = 14;
            message_hold_frames[window] = 1;
            message_credit[window] = 0;
            goto done;
        case 0xEA:
        case 0xEB:
        case 0xEC:
        case 0xED:
        case 0xEE:
        case 0xEF:
        case 0xF0:
        case 0xF1:
        case 0xF2:
            value = *message_from[window] - FIRST_NAME;
            name = GetCharacterName(value);
            if (name[message_name_at[window]] == END || message_name_at[window] >= NAME_LENGTH) {
                message_from[window]++;
                message_name_at[window] = 0;
            } else {
                PUT_LETTER(window, name[message_name_at[window]], message_name_at[window]);
            }
            break;
        case 0xF3:
        case 0xF4:
        case 0xF5:
            value = savedGame.fieldParty[*message_from[window] - FIRST_MEMBER];
            if (value == 255) {
                if (message_name_at[window] >= NAME_LENGTH) {
                    message_from[window]++;
                    message_name_at[window] = 0;
                } else {
                    PUT_LETTER(window, UNKNOWN_LETTER, message_name_at[window]);
                }
            } else {
                name = GetCharacterName(value);
                if (name[message_name_at[window]] == END || message_name_at[window] >= NAME_LENGTH) {
                    message_from[window]++;
                    message_name_at[window] = 0;
                } else {
                    PUT_LETTER(window, name[message_name_at[window]], message_name_at[window]);
                }
            }
            break;
        case 0xFE:
            COPY_LETTER(window);
            switch (*message_from[window]) {
            case 0xDC:
                fieldWindows[window].textLength--;
                message_from[window]++;
                fieldWindows[window].state = 13;
                message_hold_frames[window] = 1;
                message_credit[window] = 0;
                goto done;
            case 0xE0:
                fieldWindows[window].textLength--;
                message_from[window]++;
                fieldWindows[window].state = 11;
                message_hold_frames[window] = 1;
                message_credit[window] = 0;
                goto done;
            case 0xDE:
            case 0xDF:
            case 0xE1:
                fieldWindows[window].textLength--;
                message_from[window]--;
                if (message_number_at[window] == -1) {
                    value = GetWorldTextNumber(window);
                    if (script_trace & 3) {
                        ShowDebugValue("mpara=", value, 4);
                    }
                    switch (message_from[window][1]) {
                    case 0xDE:
                        WriteWorldNumber(value, message_number_text[window]);
                        break;
                    case 0xE1:
                        WriteWorldNumberPadded(value, message_number_text[window]);
                        break;
                    case 0xDF:
                        WriteWorldNumberBaseSixteen(value, message_number_text[window]);
                    }
                    message_number_at[window]++;
                } else if (message_number_text[window][message_number_at[window]] == END || message_number_at[window] >= 8) {
                    message_from[window] += 2;
                    message_number_at[window] = -1;
                    message_number[window]++;
                } else {
                    PUT_LETTER(window, message_number_text[window][message_number_at[window]], message_number_at[window]);
                }
                break;
            case 0xE2:
                fieldWindows[window].textLength--;
                message_from[window]--;
                if (message_number_at[window] == -1) {
                    value = message_from[window][2];
                    value |= message_from[window][3] << 8;
                    count = message_from[window][4];
                    count |= message_from[window][5] << 8;
                    if (script_trace & 3) {
                        ShowDebugValue("gstr=", value, 4);
                    }
                    if (script_trace & 3) {
                        ShowDebugValue("glen=", count, 4);
                    }
                    for (i = 0; i < count; i++) {
                        message_number_text[window][i] = savedVars[value + i];
                    }
                    message_number_text[window][i] = END;
                    message_number_at[window]++;
                } else if (message_number_text[window][message_number_at[window]] == END) {
                    message_from[window] += 6;
                    message_number_at[window] = -1;
                } else {
                    PUT_LETTER(window, message_number_text[window][message_number_at[window]], message_number_at[window]);
                }
                break;
            case 0xD2:
            case 0xD3:
            case 0xD4:
            case 0xD5:
            case 0xD6:
            case 0xD7:
            case 0xD8:
            case 0xD9:
            case 0xDA:
            case 0xDB:
            case 0xE9:
                COPY_LETTER(window);
                break;
            case 0xDD:
                fieldWindows[window].state = 3;
                message_from[window]++;
                fieldWindows[window].textLength++;
                message_wait[window] = *message_from[window];
                message_from[window]++;
                fieldWindows[window].textLength++;
                message_wait[window] |= *message_from[window] << 8;
                message_from[window]++;
                fieldWindows[window].textLength++;
                goto done;
            default:
                COPY_LETTER(window);
                fieldWindows[window].shownLength++;
                message_credit[window] -= step;
            }
            break;
        case 0xFA:
        case 0xFB:
        case 0xFC:
        case 0xFD:
            COPY_LETTER(window);
        default:
            COPY_LETTER(window);
            fieldWindows[window].shownLength++;
            message_credit[window] -= step;
        }
    }
done:
    message_page[window][fieldWindows[window].textLength] = END;
}

/*
 * @routine world 800BAC70 ShrinkWorldWindow
 * WHAT IT DOES: Closes a message window by one step.
 * HOW: Each step takes a quarter of the full size away, down to 8. Then the window is free again. Another entity's window is
 *      left alone.
 * Entry: the window. Exit: 1 when it is closed, or is not the caller's; else 0.
 */
s32 ShrinkWorldWindow(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        if (script_trace & 3) {
            ShowDebugValue("mes busy=", window, 1);
        }
        return 1;
    }
    if (fieldWindows[window].shownWidth < 8) {
        fieldWindows[window].shownWidth = 8;
    } else {
        fieldWindows[window].shownWidth -= fieldWindows[window].width / 4;
    }
    if (fieldWindows[window].shownHeight < 8) {
        fieldWindows[window].shownHeight = 8;
    } else {
        fieldWindows[window].shownHeight -= fieldWindows[window].height / 4;
    }
    if (fieldWindows[window].shownWidth <= 8 && fieldWindows[window].shownHeight <= 8) {
        fieldWindows[window].shownLength = 0;
        fieldWindows[window].state = 0;
        windowOwner[window] = 255;
        openWindowCount--;
        return 1;
    }
    return 0;
}

/*
 * @routine world 800BAE60 GetWorldTextNumber
 * WHAT IT DOES: Gives the number a text shows next.
 * HOW: Each of the window's four numbers has a kind: 0 is the number itself, the others name one or two bytes of the saved
 *      variables, by five blocks of 256, or of the field's own variables.
 * Entry: the window. Exit: the number, 0 for another kind.
 */
u16 GetWorldTextNumber(s16 window)
{
    u16 value;
    u16 at;

    switch (message_number_kinds[window][message_number[window]]) {
    case 0:
        value = message_numbers[window][message_number[window]];
        break;
    case 1:
        at = message_numbers[window][message_number[window]];
        value = savedVars[at];
        break;
    case 2:
        at = message_numbers[window][message_number[window]];
        value = savedVars[at];
        value |= savedVars[at + 1] << 8;
        break;
    case 3:
        at = message_numbers[window][message_number[window]] + 0x100;
        value = savedVars[at];
        break;
    case 4:
        at = message_numbers[window][message_number[window]] + 0x100;
        value = savedVars[at];
        value |= savedVars[at + 1] << 8;
        break;
    case 11:
        at = message_numbers[window][message_number[window]] + 0x200;
        value = savedVars[at];
        break;
    case 12:
        at = message_numbers[window][message_number[window]] + 0x200;
        value = savedVars[at];
        value |= savedVars[at + 1] << 8;
        break;
    case 13:
        at = message_numbers[window][message_number[window]] + 0x300;
        value = savedVars[at];
        break;
    case 15:
        at = message_numbers[window][message_number[window]] + 0x400;
        value = savedVars[at];
        break;
    case 14:
        at = message_numbers[window][message_number[window]] + 0x300;
        value = savedVars[at];
        value |= savedVars[at + 1] << 8;
        break;
    case 7:
        at = message_numbers[window][message_number[window]] + 0x400;
        value = savedVars[at];
        value |= savedVars[at + 1] << 8;
        break;
    case 5:
        at = message_numbers[window][message_number[window]];
        value = tempVars[at];
        break;
    case 6:
        at = message_numbers[window][message_number[window]];
        value = tempVars[at];
        value |= tempVars[at + 1] << 8;
        break;
    default:
        value = 0;
    }
    return value;
}

/*
 * @routine world 800BB450 WriteWorldNumberPadded
 * WHAT IT DOES: Writes a number in five places, with other letters in front instead of zeros.
 * HOW: Divides by 10000 down to 10. The letter in front is 63.
 * Entry: the number, where the letters go. Exit: they end with 255.
 */
void WriteWorldNumberPadded(u16 value, u8 *to)
{
    s32 started;
    s16 divisor;
    s16 at;
    s16 digit;

    started = 0;
    divisor = 10000;
    for (at = 0; divisor > 1; divisor = divisor / 10) {
        digit = value / divisor;
        if (started || digit) {
            started = 1;
            to[at] = digit_letters[digit];
            at++;
        } else {
            to[at] = 63;
            at++;
        }
        value -= digit * divisor;
    }
    to[at] = digit_letters[value];
    to[at + 1] = END;
}

/*
 * @routine world 800BB650 SetMapNameFromWorldText
 * WHAT IT DOES: Writes one of the map's texts where the menu shows the name of the place. Nothing is known to call it.
 * HOW: Copies up to 23 letters and puts names in for their codes. Codes from FA to FE are copied with the letter after
 *      them.
 * Entry: the text's number. Exit: 1, or 0 when there are no texts.
 */
s32 SetMapNameFromWorldText(s16 number)
{
    u8 *text;
    s16 letter;
    s16 count;
    u8 *name;
    s16 character;

    if (!message_texts) {
        ReportWorldWindowError("No mes data!");
        return 0;
    }
    text = message_texts;
    text += message_texts[number * 2 + 2];
    text += message_texts[number * 2 + 3] << 8;
    letter = 0;
    count = 0;
    while (count < 23) {
        switch (*text) {
        case 0xFF:
            goto done;
        case 0xEA:
        case 0xEB:
        case 0xEC:
        case 0xED:
        case 0xEE:
        case 0xEF:
        case 0xF0:
        case 0xF1:
        case 0xF2:
            character = *text - FIRST_NAME;
            name = GetCharacterName(character);
            if (name[letter] == END || letter >= NAME_LENGTH) {
                text++;
                letter = 0;
            } else {
                mapName[count] = name[letter];
                letter++;
                count++;
            }
            break;
        case 0xFA:
        case 0xFB:
        case 0xFC:
        case 0xFD:
        case 0xFE:
            mapName[count] = *text;
            text++;
            count++;
        default:
            mapName[count] = *text;
            text++;
            count++;
        }
    }
done:
    mapName[count] = END;
    return 1;
}
