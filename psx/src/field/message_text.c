/* Writing a message into its window: opening it, letter by letter with names and numbers, moving it up, closing. */
#include "ff7.h"
#include "message_windows.h"

extern u8 fieldMessageSpeed;
extern u8 savedVars[];
extern u8 tempVars[];
extern u8 fieldParty[];

/*
 * @routine field 800D579C OpenFieldWindow
 * WHAT IT DOES: Opens a window for a text.
 * HOW: A window another entity holds is left alone. The window begins with a quarter of its size, not under 8, and an
 *      empty page. The table in front of the texts says where the text begins.
 * Entry: the window, the text's number. Exit: 1 when the field has no texts, else 0.
 */
s32 OpenFieldWindow(s16 window, s16 text)
{
    if (!field_texts) {
        ScriptErrorShow("No mes data!");
        return 1;
    }
    if (windowOwner[window] != NOBODY) {
        TRACE_VALUE("mes busy=", window, 1)
        return 0;
    }
    windowOwner[window] = currentEntity;
    fieldWindows[window].shownWidth = fieldWindows[window].width / 4;
    fieldWindows[window].shownHeight = fieldWindows[window].height / 4;
    if (fieldWindows[window].shownHeight < 8) {
        fieldWindows[window].shownHeight = 8;
    }
    if (fieldWindows[window].shownWidth < 8) {
        fieldWindows[window].shownWidth = 8;
    }
    fieldWindows[window].text = window_pages[window];
    fieldWindows[window].textScroll = 0;
    fieldWindows[window].shownLength = 0;
    fieldWindows[window].textLength = 0;
    fieldWindows[window].lineCount = 0;
    fieldWindows[window].cursorShown = 0;
    window_pages[window][0] = END;
    window_text_from[window] = field_texts;
    window_text_from[window] += field_texts[text * 2 + 2];
    window_text_from[window] += field_texts[text * 2 + 3] << 8;
    openWindowCount++;
    window_hold_frames[window] = 1;
    window_letter_credit[window] = 0;
    window_lines_up[window] = 0;
    window_name_at[window] = 0;
    window_number[window] = 0;
    window_number_at[window] = -1;
    fieldWindows[window].state = WINDOW_OPENS;
    return 0;
}

/*
 * @routine field 800D5A60 GrowFieldWindow
 * WHAT IT DOES: Opens a window by one step.
 * HOW: Each step adds a quarter of the full size, until it is reached. Then the writing begins.
 * Entry: the window. Exit: nothing.
 */
void GrowFieldWindow(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        TRACE_VALUE("mes busy=", window, 1)
        return;
    }
    fieldWindows[window].shownWidth += fieldWindows[window].width / 4;
    if (fieldWindows[window].shownWidth < 8) {
        fieldWindows[window].shownWidth = 8;
    }
    if (fieldWindows[window].width < fieldWindows[window].shownWidth) {
        fieldWindows[window].shownWidth = fieldWindows[window].width;
    }
    fieldWindows[window].shownHeight += fieldWindows[window].height / 4;
    if (fieldWindows[window].shownHeight < 8) {
        fieldWindows[window].shownHeight = 8;
    }
    if (fieldWindows[window].height < fieldWindows[window].shownHeight) {
        fieldWindows[window].shownHeight = fieldWindows[window].height;
    }
    if (fieldWindows[window].shownWidth == fieldWindows[window].width
        && fieldWindows[window].shownHeight == fieldWindows[window].height) {
        fieldWindows[window].state = WINDOW_WRITES;
    }
}

/* Puts the letter the text stands at on the page. */
#define COPY_LETTER(w) \
    window_pages[w][fieldWindows[w].textLength] = *window_text_from[w]; \
    window_text_from[w]++; \
    fieldWindows[w].textLength++

/* Puts a letter of a name or a number on the page. */
#define PUT_LETTER(w, letter, at) \
    window_pages[w][fieldWindows[w].textLength] = (letter); \
    fieldWindows[w].textLength++; \
    (at)++; \
    fieldWindows[w].shownLength++; \
    window_letter_credit[w] -= step

/* Puts two letters on the page that one code stands for. */
#define PUT_PAIR(w, letter, next) \
    window_pages[w][fieldWindows[w].textLength] = (letter); \
    fieldWindows[w].textLength++; \
    window_pages[w][fieldWindows[w].textLength] = (next); \
    fieldWindows[w].textLength++; \
    fieldWindows[w].shownLength += 2

/*
 * @routine field 800D5C9C WriteFieldWindowText
 * WHAT IT DOES: Writes the next letters of a message into its window.
 * HOW: Each frame gives some credit, by the option for the speed and by how long the button is held; each letter costs a
 *      part of it. Names, numbers and saved text stand in the text as codes and are put on the page letter by letter,
 *      so the text stays at the code until they are done. E0 and E1 are ten and four spaces, E2 to E4 stand for two
 *      letters. A full window waits, and so does the end of a page or of the text. Code FE leads another code: DC and E0
 *      wait in their own way, DD waits a time, DE, DF and E1 are three ways to write a number, E2 a piece of the saved
 *      variables, D2 to DB and E9 are kept for the drawing.
 *      In the Japanese release E0 to E4 are letters like others.
 * Entry: the window. Exit: nothing.
 */
void WriteFieldWindowText(s16 window)
{
    u16 count;
    s16 i;
    s16 credit;
    s16 step;
    u8 *name;
    u16 value;

    if (windowOwner[window] != currentEntity) {
        TRACE_VALUE("mes busy=", window, 1)
        return;
    }
    if (fieldWindows[window].lockFlags & 2) {
        credit = 256;
        step = 1;
    } else {
        if (fieldState->mappedKeysHeld & BUTTON) {
            window_hold_frames[window]++;
            if (window_hold_frames[window] > 128) {
                window_hold_frames[window] = 128;
            }
        } else {
            window_hold_frames[window]--;
            if (window_hold_frames[window] <= 1) {
                window_hold_frames[window] = 1;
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
    window_letter_credit[window] += credit + (window_hold_frames[window] >> 4) * step;
    while (window_letter_credit[window] > step) {
        switch (*window_text_from[window]) {
        case END:
            fieldWindows[window].state = WINDOW_ENDED;
            window_letter_credit[window] = 0;
            goto done;
        case NEW_LINE:
            if (fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 - 1 + window_lines_up[window]) {
                fieldWindows[window].state = WINDOW_FULL;
                window_hold_frames[window] = 1;
                window_letter_credit[window] = 0;
                goto done;
            }
            COPY_LETTER(window);
            fieldWindows[window].lineCount++;
            break;
        case 0xE8:
        case 0xE9:
            window_text_from[window]++;
            fieldWindows[window].state = WINDOW_ASKS_PAGE;
            window_hold_frames[window] = 1;
            window_letter_credit[window] = 0;
            goto done;
#ifndef JAPAN
        case 0xE1:
            window_text_from[window]++;
            for (i = 0; i < 4; i++) {
                window_pages[window][fieldWindows[window].textLength] = 0;
                fieldWindows[window].textLength++;
                fieldWindows[window].shownLength++;
            }
            break;
        case 0xE0:
            window_text_from[window]++;
            for (i = 0; i < 10; i++) {
                window_pages[window][fieldWindows[window].textLength] = 0;
                fieldWindows[window].textLength++;
                fieldWindows[window].shownLength++;
            }
            break;
        case 0xE2:
            window_text_from[window]++;
            PUT_PAIR(window, 12, 0);
            break;
        case 0xE3:
            window_text_from[window]++;
            PUT_PAIR(window, 14, 2);
            break;
        case 0xE4:
            window_text_from[window]++;
            PUT_PAIR(window, 169, 2);
            break;
#endif
        case 0xEA:
        case 0xEB:
        case 0xEC:
        case 0xED:
        case 0xEE:
        case 0xEF:
        case 0xF0:
        case 0xF1:
        case 0xF2:
            value = *window_text_from[window] - FIRST_NAME;
            name = GetCharacterName(value);
            if (name[window_name_at[window]] == END || window_name_at[window] >= NAME_LENGTH) {
                window_text_from[window]++;
                window_name_at[window] = 0;
            } else {
                PUT_LETTER(window, name[window_name_at[window]], window_name_at[window]);
            }
            break;
        case 0xF3:
        case 0xF4:
        case 0xF5:
            value = fieldParty[*window_text_from[window] - FIRST_MEMBER];
            if (value == NOBODY) {
                if (window_name_at[window] >= NAME_LENGTH) {
                    window_text_from[window]++;
                    window_name_at[window] = 0;
                } else {
                    PUT_LETTER(window, UNKNOWN_LETTER, window_name_at[window]);
                }
            } else {
                name = GetCharacterName(value);
                if (name[window_name_at[window]] == END || window_name_at[window] >= NAME_LENGTH) {
                    window_text_from[window]++;
                    window_name_at[window] = 0;
                } else {
                    PUT_LETTER(window, name[window_name_at[window]], window_name_at[window]);
                }
            }
            break;
        case 0xFE:
            COPY_LETTER(window);
            switch (*window_text_from[window]) {
            case 0xDC:
                fieldWindows[window].textLength--;
                window_text_from[window]++;
                fieldWindows[window].state = WINDOW_ASKS_ON;
                window_hold_frames[window] = 1;
                window_letter_credit[window] = 0;
                goto done;
            case 0xE0:
                fieldWindows[window].textLength--;
                window_text_from[window]++;
                fieldWindows[window].state = WINDOW_ASKS_UP;
                window_hold_frames[window] = 1;
                window_letter_credit[window] = 0;
                goto done;
            case 0xDE:
            case 0xDF:
            case 0xE1:
                fieldWindows[window].textLength--;
                window_text_from[window]--;
                if (window_number_at[window] == -1) {
                    value = ReadMessageVariable(window);
                    TRACE_VALUE("mpara=", value, 4)
                    switch (window_text_from[window][1]) {
                    case 0xDE:
                        NumberToFieldText(value, window_number_text[window]);
                        break;
                    case 0xE1:
                        NumberToPaddedFieldText(value, window_number_text[window]);
                        break;
                    case 0xDF:
                        NumberToHexFieldText(value, window_number_text[window]);
                    }
                    window_number_at[window]++;
                } else if (window_number_text[window][window_number_at[window]] == END || window_number_at[window] >= 16) {
                    window_text_from[window] += 2;
                    window_number_at[window] = -1;
                    window_number[window]++;
                } else {
                    PUT_LETTER(window, window_number_text[window][window_number_at[window]], window_number_at[window]);
                }
                break;
            case 0xE2:
                fieldWindows[window].textLength--;
                window_text_from[window]--;
                if (window_number_at[window] == -1) {
                    value = window_text_from[window][2];
                    value |= window_text_from[window][3] << 8;
                    count = window_text_from[window][4];
                    count |= window_text_from[window][5] << 8;
                    TRACE_VALUE("gstr=", value, 4)
                    TRACE_VALUE("glen=", count, 4)
                    for (i = 0; i < count; i++) {
                        window_number_text[window][i] = savedVars[value + i];
                    }
                    window_number_text[window][i] = END;
                    window_number_at[window]++;
                } else if (window_number_text[window][window_number_at[window]] == END) {
                    window_text_from[window] += 6;
                    window_number_at[window] = -1;
                } else {
                    PUT_LETTER(window, window_number_text[window][window_number_at[window]], window_number_at[window]);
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
                fieldWindows[window].state = WINDOW_RESTS;
                window_text_from[window]++;
                fieldWindows[window].textLength++;
                window_rest_frames[window] = *window_text_from[window];
                window_text_from[window]++;
                fieldWindows[window].textLength++;
                window_rest_frames[window] |= *window_text_from[window] << 8;
                window_text_from[window]++;
                fieldWindows[window].textLength++;
                goto done;
            default:
                COPY_LETTER(window);
                fieldWindows[window].shownLength++;
                window_letter_credit[window] -= step;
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
            window_letter_credit[window] -= step;
        }
    }
done:
    window_pages[window][fieldWindows[window].textLength] = END;
}

/*
 * @routine field 800D6D44 ScrollFieldWindowLine
 * WHAT IT DOES: Moves the text of a full window up by one line.
 * HOW: Two points each frame until a multiple of 16 is reached. Then the writing goes on.
 * Entry: the window. Exit: nothing.
 */
void ScrollFieldWindowLine(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        TRACE_VALUE("mes busy=", window, 1)
        return;
    }
    if (fieldWindows[window].textScroll & 0xF) {
        fieldWindows[window].textScroll -= 2;
    } else {
        fieldWindows[window].state = WINDOW_WRITES;
    }
}

/*
 * @routine field 800D6E0C ScrollFieldWindowPage
 * WHAT IT DOES: Moves a whole page up and out of its window.
 * HOW: The speed is a quarter of how long the button has been held. When the page is out a new one begins.
 * Entry: the window. Exit: nothing.
 */
void ScrollFieldWindowPage(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        TRACE_VALUE("mes busy=", window, 1)
        return;
    }
    if (fieldWindows[window].textScroll + window_page_way[window] > 0) {
        fieldWindows[window].textScroll -= window_hold_frames[window] >> 2;
        if (fieldState->mappedKeysHeld & BUTTON) {
            window_hold_frames[window]++;
            if (window_hold_frames[window] > 128) {
                window_hold_frames[window] = 128;
            }
        } else {
            window_hold_frames[window]--;
            if (window_hold_frames[window] <= 1) {
                window_hold_frames[window] = 1;
            }
        }
    } else {
        fieldWindows[window].state = WINDOW_NEW_PAGE;
    }
}

/*
 * @routine field 800D6F6C StartFieldWindowPage
 * WHAT IT DOES: Begins an empty page in a window.
 * HOW: Clears the lengths and the place of the text, and goes on writing.
 * Entry: the window. Exit: nothing.
 */
void StartFieldWindowPage(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        TRACE_VALUE("mes busy=", window, 1)
        return;
    }
    fieldWindows[window].state = WINDOW_WRITES;
    fieldWindows[window].textLength = 0;
    fieldWindows[window].shownLength = 0;
    fieldWindows[window].textScroll = 0;
    fieldWindows[window].lineCount = 0;
    window_pages[window][0] = END;
    window_lines_up[window] = 0;
    window_hold_frames[window] = 1;
}

/*
 * @routine field 800D707C ShrinkFieldWindow
 * WHAT IT DOES: Closes a window by one step.
 * HOW: Each step takes a quarter of the full size away, down to 8. Then the window is free again.
 * Entry: the window. Exit: 1 when it is closed, else 0. When another entity holds the
 *      window no result is set; it is 0 while the trace is off.
 */
s32 ShrinkFieldWindow(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        TRACE_VALUE("mes busy=", window, 1)
        return;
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
        fieldWindows[window].state = WINDOW_CLOSED;
        windowOwner[window] = NOBODY;
        openWindowCount--;
        return 1;
    }
    return 0;
}

/*
 * @routine field 800D726C ReadMessageVariable
 * WHAT IT DOES: Gives the number a text shows next.
 * HOW: Each of the window's eight numbers has a kind: 0 is the number itself, the others name one or two bytes of the
 *      saved variables, by five blocks of 256, or of the variables that are not saved.
 * Entry: the window. Exit: the number, 0 for another kind.
 */
u16 ReadMessageVariable(s16 window)
{
    u16 value;
    u16 at;

    switch (messageVarBank[window][window_number[window]]) {
    case 0:
        value = messageVarPlace[window][window_number[window]];
        break;
    case 1:
        at = messageVarPlace[window][window_number[window]];
        value = savedVars[at];
        break;
    case 2:
        at = messageVarPlace[window][window_number[window]];
        value = savedVars[at];
        value |= savedVars[at + 1] << 8;
        break;
    case 3:
        at = messageVarPlace[window][window_number[window]] + 0x100;
        value = savedVars[at];
        break;
    case 4:
        at = messageVarPlace[window][window_number[window]] + 0x100;
        value = savedVars[at];
        value |= savedVars[at + 1] << 8;
        break;
    case 11:
        at = messageVarPlace[window][window_number[window]] + 0x200;
        value = savedVars[at];
        break;
    case 12:
        at = messageVarPlace[window][window_number[window]] + 0x200;
        value = savedVars[at];
        value |= savedVars[at + 1] << 8;
        break;
    case 13:
        at = messageVarPlace[window][window_number[window]] + 0x300;
        value = savedVars[at];
        break;
    case 15:
        at = messageVarPlace[window][window_number[window]] + 0x400;
        value = savedVars[at];
        break;
    case 14:
        at = messageVarPlace[window][window_number[window]] + 0x300;
        value = savedVars[at];
        value |= savedVars[at + 1] << 8;
        break;
    case 7:
        at = messageVarPlace[window][window_number[window]] + 0x400;
        value = savedVars[at];
        value |= savedVars[at + 1] << 8;
        break;
    case 5:
        at = messageVarPlace[window][window_number[window]];
        value = tempVars[at];
        break;
    case 6:
        at = messageVarPlace[window][window_number[window]];
        value = tempVars[at];
        value |= tempVars[at + 1] << 8;
        break;
    default:
        value = 0;
    }
    return value;
}
