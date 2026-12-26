#include "game.h"

/* WHAT IT DOES: Prepares the message windows of a field that was just loaded.
 * HOW: Puts all four windows back and finds the texts by the offset in the header of the
 *      script. An offset of 0 means that there are none.
 * Entry: nothing.
 * Exit: nothing; fieldTexts is set. */
/* @implements 0x006308B0 ff7 InitFieldMessages */
void InitFieldMessages(void)
{
    int window;

    openWindowCount = 0;
    for (window = 0; window < 4; window++) {
        ResetFieldWindow(window);
    }
    if (*(u16 *)((char *)fieldScript + 4)) {
        fieldTexts = (FieldTexts *)((int)fieldScript + *(u16 *)((char *)fieldScript + 4));
    } else {
        fieldTexts = 0;
    }
}

/* WHAT IT DOES: Finds the texts of the loaded field again without touching the windows.
 * HOW: Adds the offset in the header of the script to its address; 0 means that there are none.
 * Entry: nothing.
 * Exit: nothing; fieldTexts is set. */
/* @implements 0x0063091A ff7 FindFieldTexts */
void FindFieldTexts(void)
{
    if (*(u16 *)((char *)fieldScript + 4)) {
        fieldTexts = (FieldTexts *)((int)fieldScript + *(u16 *)((char *)fieldScript + 4));
    } else {
        fieldTexts = 0;
    }
}

/* WHAT IT DOES: Puts one message window back to its first place, size and state.
 * HOW: Window 1 lies at the top of the screen, the others at the bottom. The size is 304 by 74.
 *      The window belongs to nobody, and the eight numbers its text can show are forgotten.
 * Entry: number of the window.
 * Exit: nothing. */
/* @implements 0x00630954 ff7 ResetFieldWindow */
void ResetFieldWindow(s16 window)
{
    int variable;

    switch (window) {
    case 1:
        fieldWindows[window].y = 8;
        break;
    default:
        fieldWindows[window].y = 149;
    }
    fieldWindows[window].state = 0;
    fieldWindows[window].style = 0;
    fieldWindows[window].x = 8;
    fieldWindows[window].width = 304;
    fieldWindows[window].height = 74;
    fieldWindows[window].shownWidth = 1;
    fieldWindows[window].shownHeight = 1;
    fieldWindows[window].extraKind = 0;
    fieldWindows[window].numberOption = 0;
    fieldWindows[window].numberDigits = 6;
    fieldWindows[window].extraX = 0;
    fieldWindows[window].extraY = 0;
    fieldWindows[window].lockFlags = 0;
    windowOwner[window] = 255;
    for (variable = 0; variable < 8; variable++) {
        *(u8 *)((char *)messageVarBank + variable + window * 8) = 0;
        *(s16 *)((char *)messageVarPlace + window * 16 + variable * 2) = 0;
    }
    windowPauseFrames[window] = 0;
}

/* WHAT IT DOES: Tells a message window to close.
 * HOW: Only a window that is writing or waiting is set to closing. One that still opens has to
 *      be asked again.
 * Entry: number of the window.
 * Exit: 0 while the window opens, else 1. */
/* @implements 0x00630AAD ff7 RequestFieldWindowClose */
int RequestFieldWindowClose(s16 window)
{
    switch (fieldWindows[window].state) {
    case 1:
        return 0;
        break;
    case 2:
    case 4:
    case 6:
    case 8:
    case 11:
    case 13:
        fieldWindows[window].state = 7;
        return 1;
        break;
    default:
        return 1;
    }
}

/* WHAT IT DOES: Sets how a message window is drawn and whether the player may close it.
 * HOW: Stores both values.
 * Entry: number of the window, style, lock flags.
 * Exit: nothing. */
/* @implements 0x00630B33 ff7 SetFieldWindowMode */
void SetFieldWindowMode(s16 window, s16 windowStyle, s16 locks)
{
    fieldWindows[window].style = windowStyle;
    fieldWindows[window].lockFlags = locks;
}

/* WHAT IT DOES: Closes all message windows at once.
 * HOW: Sets the state of all four to closed and takes them from their owners, without the
 *      shrinking.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00630B5A ff7 CloseAllFieldWindows */
void CloseAllFieldWindows(void)
{
    int window;

    for (window = 0; window < 4; window++) {
        fieldWindows[window].state = 0;
        fieldWindows[window].shownLength = 0;
        windowOwner[window] = 255;
        windowPauseFrames[window] = 0;
    }
    openWindowCount = 0;
}

/* WHAT IT DOES: Sets the place and size of a message window and keeps it on the screen.
 * HOW: The left edge is held between 8 and 312 less the width, the upper edge between 8 and 224
 *      less the height.
 * Entry: number of the window, left edge, upper edge, width, height.
 * Exit: nothing. */
/* @implements 0x00630BB8 ff7 PlaceFieldWindow */
void PlaceFieldWindow(s16 window, s16 left, s16 top, s16 newWidth, s16 newHeight)
{
    if (left < 8) {
        left = 8;
    }
    if (left + newWidth > 312) {
        left = 312 - newWidth;
    }
    if (top < 8) {
        top = 8;
    }
    if (top + newHeight > 224) {
        top = 224 - newHeight;
    }
    fieldWindows[window].x = left;
    fieldWindows[window].y = top;
    fieldWindows[window].width = newWidth;
    fieldWindows[window].height = newHeight;
}

/* WHAT IT DOES: Moves a message window by a distance.
 * HOW: Adds both distances; the edges of the screen are not checked.
 * Entry: number of the window, distance across, distance down.
 * Exit: nothing. */
/* @implements 0x00630C64 ff7 MoveFieldWindow */
void MoveFieldWindow(s16 window, s16 moveX, s16 moveY)
{
    fieldWindows[window].x += moveX;
    fieldWindows[window].y += moveY;
}

/* WHAT IT DOES: Sets the height of a message window.
 * HOW: Stores the value.
 * Entry: number of the window, height.
 * Exit: nothing. */
/* @implements 0x00630CA9 ff7 SetFieldWindowHeight */
void SetFieldWindowHeight(s16 window, s16 newHeight)
{
    fieldWindows[window].height = newHeight;
}

/* WHAT IT DOES: Shows a message in a window, one step a frame, until it is closed.
 * HOW: The state of the window tells what comes: 0 open it, 1 let it grow, 2 write, 3 wait some
 *      frames, 4 full and waiting for the button, 5 and 7 let it shrink, 6 all written and
 *      waiting, 8 move up by a line, 9 start a new page, 11 wait before the page moves away, 12
 *      move the page away, 13 wait in the middle of the text, 14 wait before a new page. Only
 *      the confirm button moves it on; a locked window does not close by it.
 * Entry: number of the window, number of the text.
 * Exit: 1 when the message is over or there are no texts, else 0. */
/* @implements 0x00630CC0 ff7 RunFieldMessage */
int RunFieldMessage(u8 window, u8 textNumber)
{
    switch (fieldWindows[window].state) {
    case 0:
        if (OpenFieldWindow(window, textNumber)) {
            return 1;
        }
        break;
    case 1:
        GrowFieldWindow(window);
        break;
    case 2:
        WriteFieldWindowText(window);
        break;
    case 8:
        ScrollFieldWindowLine(window);
        break;
    case 12:
        ScrollFieldWindowPage(window);
        break;
    case 13:
        if (fieldState->mappedKeysPressed & 0x20) {
            fieldWindows[window].state = 2;
        }
        break;
    case 3:
        if (!windowPauseFrames[window]) {
            fieldWindows[window].state = 2;
        } else {
            windowPauseFrames[window]--;
        }
        break;
    case 4:
        if (fieldState->mappedKeysPressed & 0x20 && fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 + windowScrolledLines[window] + (-1)) {
            fieldWindows[window].state = 8;
            fieldWindows[window].textScroll -= 2;
            windowScrolledLines[window]++;
        }
        break;
    case 6:
        if (fieldWindows[window].lockFlags & 1) {
        } else if (fieldState->mappedKeysPressed & 0x20) {
            fieldWindows[window].state = 7;
            ShrinkFieldWindow(window);
        }
        break;
    case 14:
        if (fieldState->mappedKeysPressed & 0x20) {
            StartFieldWindowPage(window);
        }
        break;
    case 11:
        if (fieldState->mappedKeysPressed & 0x20) {
            fieldWindows[window].state = 12;
            windowPageLength[window] = fieldWindows[window].lineCount * 16 + 17;
            fieldWindows[window].textScroll -= 2;
        }
        break;
    case 9:
        StartFieldWindowPage(window);
        break;
    case 5:
    case 7:
        if (ShrinkFieldWindow(window)) {
            return 1;
        }
    }
    return 0;
}

/* WHAT IT DOES: Shows a message with answers in a window, one step a frame, and gives the
 *      chosen one.
 * HOW: Works like RunFieldMessage. Once all is written the hand is shown; up and down move the
 *      choice, which stays between the first and the last line with answers, and the confirm
 *      button takes it with a sound. The hand stands 16 lower for each line. While the window
 *      shrinks the hand flickers.
 * Entry: number of the window, number of the text, first and last line with an answer, address
 *        of the choice.
 * Exit: 1 when the question is over or there are no texts, else 0; the choice is changed. */
/* @implements 0x00631011 ff7 RunFieldQuestion */
int RunFieldQuestion(u8 window, u8 textNumber, u8 firstLine, u8 lastLine, s16 *choice)
{
    switch (fieldWindows[window].state) {
    case 0:
        if (OpenFieldWindow(window, textNumber)) {
            return 1;
        }
        break;
    case 1:
        GrowFieldWindow(window);
        break;
    case 2:
        WriteFieldWindowText(window);
        break;
    case 8:
        ScrollFieldWindowLine(window);
        break;
    case 12:
        ScrollFieldWindowPage(window);
        break;
    case 13:
        if (fieldState->mappedKeysPressed & 0x20) {
            fieldWindows[window].state = 2;
        }
        break;
    case 3:
        if (!windowPauseFrames[window]) {
            fieldWindows[window].state = 2;
        } else {
            windowPauseFrames[window]--;
        }
        break;
    case 4:
        if (fieldState->mappedKeysPressed & 0x20 && fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 + windowScrolledLines[window] + (-1)) {
            fieldWindows[window].state = 8;
            fieldWindows[window].textScroll -= 2;
            windowScrolledLines[window]++;
        }
        break;
    case 6:
        if (fieldWindows[window].lockFlags & 1) {
        } else {
            fieldWindows[window].cursorShown = 1;
            if (fieldState->keysPressed & 0x1000) {
                if (*choice > firstLine) {
                    PlayQuestionSound();
                }
                (*choice)--;
            }
            if (fieldState->keysPressed & 0x4000) {
                if (*choice < lastLine) {
                    PlayQuestionSound();
                }
                (*choice)++;
            }
            if (*choice < firstLine) {
                *choice = firstLine;
            }
            if (*choice > lastLine) {
                *choice = lastLine;
            }
            fieldWindows[window].cursorX = 5;
            fieldWindows[window].cursorY = *choice * 16 + 6;
            if (fieldState->mappedKeysPressed & 0x20) {
                PlayQuestionSound();
                fieldWindows[window].state = 7;
                ShrinkFieldWindow(window);
            }
        }
        break;
    case 14:
        if (fieldState->mappedKeysPressed & 0x20) {
            StartFieldWindowPage(window);
        }
        break;
    case 11:
        if (fieldState->mappedKeysPressed & 0x20) {
            fieldWindows[window].state = 12;
            windowPageLength[window] = fieldWindows[window].lineCount * 16 + 17;
            fieldWindows[window].textScroll -= 2;
        }
        break;
    case 9:
        StartFieldWindowPage(window);
        break;
    case 5:
    case 7:
        if (ShrinkFieldWindow(window)) {
            fieldWindows[window].cursorShown = 0;
            return 1;
        }
        fieldWindows[window].cursorShown ^= 1;
    }
    return 0;
}

/* WHAT IT DOES: Plays the sound of the hand that moves or takes an answer.
 * HOW: Sends sound command 48 with sound 1.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00631497 ff7 PlayQuestionSound */
void PlayQuestionSound(void)
{
    ClearSoundCommand();
    soundCommand->command = 48;
    soundCommand->firstParam = 1;
    soundCommand->secondParam = 64;
    RunSoundCommand(soundCommand->command, soundCommand->firstParam, soundCommand->secondParam, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Opens a message window with a text of the field.
 * HOW: A window in use by another script is left alone and the caller has to try again. The
 *      window starts at a quarter of its size, at least 8. The place of the text is taken from
 *      the list at the start of the texts, and all counters of the writing are set to 0.
 * Entry: number of the window, number of the text.
 * Exit: 1 when the field has no texts, else 0; the window belongs to the running entity. */
/* @implements 0x006314F6 ff7 OpenFieldWindow */
int OpenFieldWindow(s16 window, s16 textNumber)
{
    if (!fieldTexts) {
        return 1;
    }
    if (windowOwner[window] != 255) {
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
    fieldWindows[window].textScroll = 0;
    fieldWindows[window].shownLength = 0;
    fieldWindows[window].textLength = 0;
    fieldWindows[window].lineCount = 0;
    fieldWindows[window].cursorShown = 0;
    fieldWindows[window].text = &windowTextBuffers[window];
    windowTextBuffers[window].firstLetter = 255;
    windowTextPlace[window] = (int)fieldTexts;
    windowTextPlace[window] += *(u8 *)((char *)fieldTexts + textNumber * 2 + 2);
    windowTextPlace[window] += *(u8 *)((char *)fieldTexts + textNumber * 2 + 3) * 256;
    windowWriteSpeed[window] = 1;
    windowLetterBudget[window] = 0;
    windowScrolledLines[window] = 0;
    windowNamePlace[window] = 0;
    windowVariableIndex[window] = 0;
    windowNumberPlace[window] = 0xffff;
    fieldWindows[window].state = 1;
    openWindowCount++;
    return 0;
}

/* WHAT IT DOES: Lets a message window grow by one step.
 * HOW: Adds a quarter of the full size to both sides, and starts to write when the full size is
 *      reached. Only the entity that opened the window can do it.
 * Entry: number of the window.
 * Exit: nothing. */
/* @implements 0x00631719 ff7 GrowFieldWindow */
void GrowFieldWindow(s16 window)
{
    if (windowOwner[window] != currentEntity) {
    } else {
        fieldWindows[window].shownWidth += fieldWindows[window].width / 4;
        if (fieldWindows[window].shownWidth < 8) {
            fieldWindows[window].shownWidth = 8;
        }
        if (fieldWindows[window].shownWidth > fieldWindows[window].width) {
            fieldWindows[window].shownWidth = fieldWindows[window].width;
        }
        fieldWindows[window].shownHeight += fieldWindows[window].height / 4;
        if (fieldWindows[window].shownHeight < 8) {
            fieldWindows[window].shownHeight = 8;
        }
        if (fieldWindows[window].shownHeight > fieldWindows[window].height) {
            fieldWindows[window].shownHeight = fieldWindows[window].height;
        }
        if (fieldWindows[window].shownWidth == fieldWindows[window].width && fieldWindows[window].shownHeight == fieldWindows[window].height) {
            fieldWindows[window].state = 2;
        }
    }
}

/* WHAT IT DOES: Writes the next letters of a message into its window.
 * HOW: The number of letters for this frame grows with the message speed and while the confirm
 *      button is held; a window with lock bit 2 writes 256 at once. Letters are copied from the
 *      field's text to the window's own. Codes in between are carried out: 0xFF ends the text,
 *      0xE7 is a new line, 0xE8 and 0xE9 a new page, 0xE0 and 0xE1 are ten and four spaces,
 *      0xE2 to 0xE4 pairs of marks, 0xEA to 0xF2 names of characters, 0xF3 to 0xF5 names of the
 *      party, with nine marks for an empty place. After 0xFE come 0xD2 to 0xDB and 0xE9 for
 *      colours, 0xDC and 0xE0 for a wait for the button, 0xDD for a wait in frames, 0xDE, 0xDF
 *      and 0xE1 for a number, plain, in hexadecimal and with a fixed width, 0xE2 for a piece of
 *      the saved variables. Codes 0xFA to 0xFD take one more byte. A name or number is written
 *      letter by letter.
 * Entry: number of the window.
 * Exit: nothing; the text, counters and state of the window are changed. */
/* @implements 0x006318B5 ff7 WriteFieldWindowText */
void WriteFieldWindowText(s16 window)
{
    u16 byteCount;
    s16 i;
    s16 baseLetters;
    s16 theLetterCost;
    int theZero;
    u8 *curName;
    u16 value;

    theZero = 0;
    if (windowOwner[window] != currentEntity) {
        return;
    }
    if (fieldWindows[window].lockFlags & 2) {
        baseLetters = 256;
        theLetterCost = 1;
    } else {
        if (fieldState->mappedKeysHeld & 0x20) {
            windowWriteSpeed[window]++;
            if (windowWriteSpeed[window] > 128) {
                windowWriteSpeed[window] = 128;
            }
        } else {
            windowWriteSpeed[window]--;
            if (windowWriteSpeed[window] <= 1) {
                windowWriteSpeed[window] = 1;
            }
        }
        if (fieldMessageSpeed < 128) {
            baseLetters = (128 - fieldMessageSpeed >> 5) + 2;
            theLetterCost = 1;
        } else {
            baseLetters = 2;
            theLetterCost = (fieldMessageSpeed - 128 >> 5) + 1;
        }
    }
    windowLetterBudget[window] += baseLetters + (windowWriteSpeed[window] >> 4) * theLetterCost;
    while (windowLetterBudget[window] > theLetterCost) {
        switch ((u32)*(u8 *)windowTextPlace[window]) {
        case 255:
            fieldWindows[window].state = 6;
            windowLetterBudget[window] = 0;
            goto endText;
        case 231:
            if (fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 + windowScrolledLines[window] + (-1)) {
                fieldWindows[window].state = 4;
                windowWriteSpeed[window] = 1;
                windowLetterBudget[window] = 0;
                goto endText;
            }
            *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = *(u8 *)windowTextPlace[window];
            windowTextPlace[window]++;
            fieldWindows[window].textLength++;
            fieldWindows[window].lineCount++;
            break;
        case 232:
        case 233:
            windowTextPlace[window]++;
            fieldWindows[window].state = 14;
            windowWriteSpeed[window] = 1;
            windowLetterBudget[window] = 0;
            goto endText;
        case 225:
            windowTextPlace[window]++;
            for (i = 0; i < 4; i++) {
                *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = 0;
                fieldWindows[window].textLength++;
                fieldWindows[window].shownLength++;
            }
            break;
        case 224:
            windowTextPlace[window]++;
            for (i = 0; i < 10; i++) {
                *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = 0;
                fieldWindows[window].textLength++;
                fieldWindows[window].shownLength++;
            }
            break;
        case 226:
            windowTextPlace[window]++;
            *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = 12;
            fieldWindows[window].textLength++;
            *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = 0;
            fieldWindows[window].textLength++;
            fieldWindows[window].shownLength += 2;
            break;
        case 227:
            windowTextPlace[window]++;
            *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = 14;
            fieldWindows[window].textLength++;
            *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = 2;
            fieldWindows[window].textLength++;
            fieldWindows[window].shownLength += 2;
            break;
        case 228:
            windowTextPlace[window]++;
            *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = 169;
            fieldWindows[window].textLength++;
            *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = 2;
            fieldWindows[window].textLength++;
            fieldWindows[window].shownLength += 2;
            break;
        case 234:
        case 235:
        case 236:
        case 237:
        case 238:
        case 239:
        case 240:
        case 241:
        case 242:
            value = *(u8 *)windowTextPlace[window] - 234;
            curName = GetCharacterName(value);
            if (curName[windowNamePlace[window]] == 255 || windowNamePlace[window] >= 9) {
                windowTextPlace[window]++;
                windowNamePlace[window] = 0;
            } else {
                *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = curName[windowNamePlace[window]];
                fieldWindows[window].textLength++;
                windowNamePlace[window]++;
                fieldWindows[window].shownLength++;
                windowLetterBudget[window] -= theLetterCost;
            }
            break;
        case 243:
        case 244:
        case 245:
            value = countdownSecondsShown[*(u8 *)windowTextPlace[window]];
            if (value == 255) {
                if (windowNamePlace[window] >= 9) {
                    windowTextPlace[window]++;
                    windowNamePlace[window] = 0;
                } else {
                    *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = 169;
                    fieldWindows[window].textLength++;
                    windowNamePlace[window]++;
                    fieldWindows[window].shownLength++;
                    windowLetterBudget[window] -= theLetterCost;
                }
            } else {
                curName = GetCharacterName(value);
                if (curName[windowNamePlace[window]] == 255 || windowNamePlace[window] >= 9) {
                    windowTextPlace[window]++;
                    windowNamePlace[window] = 0;
                } else {
                    *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = curName[windowNamePlace[window]];
                    fieldWindows[window].textLength++;
                    windowNamePlace[window]++;
                    fieldWindows[window].shownLength++;
                    windowLetterBudget[window] -= theLetterCost;
                }
            }
            break;
        case 254:
            *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = *(u8 *)windowTextPlace[window];
            windowTextPlace[window]++;
            fieldWindows[window].textLength++;
            switch ((u32)*(u8 *)windowTextPlace[window]) {
            case 220:
                fieldWindows[window].textLength--;
                windowTextPlace[window]++;
                fieldWindows[window].state = 13;
                windowWriteSpeed[window] = 1;
                windowLetterBudget[window] = 0;
                goto endText;
            case 224:
                fieldWindows[window].textLength--;
                windowTextPlace[window]++;
                fieldWindows[window].state = 11;
                windowWriteSpeed[window] = 1;
                windowLetterBudget[window] = 0;
                goto endText;
            case 222:
            case 223:
            case 225:
                fieldWindows[window].textLength--;
                windowTextPlace[window]--;
                if (windowNumberPlace[window] == -1) {
                    value = ReadMessageVariable(window);
                    switch (*(u8 *)((char *)windowTextPlace[window] + 1)) {
                    case 222:
                        NumberToFieldText(value, (u8 *)(window * 16 + (int)&windowNumberTexts[0].firstDigit));
                        break;
                    case 225:
                        NumberToPaddedFieldText(value, (u8 *)(window * 16 + (int)&windowNumberTexts[0].firstDigit));
                        break;
                    case 223:
                        NumberToHexFieldText(value, (u8 *)(window * 16 + (int)&windowNumberTexts[0].firstDigit));
                    }
                    windowNumberPlace[window]++;
                } else if (*(u8 *)((char *)windowNumberTexts + window * 16 + windowNumberPlace[window]) == 255 || windowNumberPlace[window] >= 16) {
                    windowTextPlace[window] += 2;
                    windowNumberPlace[window] = 0xffff;
                    windowVariableIndex[window]++;
                } else {
                    *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = *(u8 *)((char *)windowNumberTexts + window * 16 + windowNumberPlace[window]);
                    fieldWindows[window].textLength++;
                    windowNumberPlace[window]++;
                    fieldWindows[window].shownLength++;
                    windowLetterBudget[window] -= theLetterCost;
                }
                break;
            case 226:
                fieldWindows[window].textLength--;
                windowTextPlace[window]--;
                if (windowNumberPlace[window] == -1) {
                    value = *(u8 *)((char *)windowTextPlace[window] + 2);
                    value |= *(u8 *)((char *)windowTextPlace[window] + 3) * 256;
                    byteCount = *(u8 *)((char *)windowTextPlace[window] + 4);
                    byteCount |= *(u8 *)((char *)windowTextPlace[window] + 5) * 256;
                    for (i = 0; i < byteCount; i++) {
                        *(u8 *)((char *)windowNumberTexts + window * 16 + i) = *(u8 *)((char *)savedVars + value + i);
                    }
                    *(u8 *)((char *)windowNumberTexts + window * 16 + i) = 255;
                    windowNumberPlace[window]++;
                } else if (*(u8 *)((char *)windowNumberTexts + window * 16 + windowNumberPlace[window]) == 255) {
                    windowTextPlace[window] += 6;
                    windowNumberPlace[window] = 0xffff;
                } else {
                    *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = *(u8 *)((char *)windowNumberTexts + window * 16 + windowNumberPlace[window]);
                    fieldWindows[window].textLength++;
                    windowNumberPlace[window]++;
                    fieldWindows[window].shownLength++;
                    windowLetterBudget[window] -= theLetterCost;
                }
                break;
            case 210:
            case 211:
            case 212:
            case 213:
            case 214:
            case 215:
            case 216:
            case 217:
            case 218:
            case 219:
            case 233:
                *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = *(u8 *)windowTextPlace[window];
                windowTextPlace[window]++;
                fieldWindows[window].textLength++;
                break;
            case 221:
                fieldWindows[window].state = 3;
                windowTextPlace[window]++;
                fieldWindows[window].textLength++;
                windowPauseFrames[window] = *(u8 *)windowTextPlace[window];
                windowTextPlace[window]++;
                fieldWindows[window].textLength++;
                windowPauseFrames[window] |= *(u8 *)windowTextPlace[window] * 256;
                windowTextPlace[window]++;
                fieldWindows[window].textLength++;
                goto endText;
            default:
                *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = *(u8 *)windowTextPlace[window];
                windowTextPlace[window]++;
                fieldWindows[window].textLength++;
                fieldWindows[window].shownLength++;
                windowLetterBudget[window] -= theLetterCost;
            }
            break;
        case 250:
        case 251:
        case 252:
        case 253:
            *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = *(u8 *)windowTextPlace[window];
            windowTextPlace[window]++;
            fieldWindows[window].textLength++;
        default:
            *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = *(u8 *)windowTextPlace[window];
            windowTextPlace[window]++;
            fieldWindows[window].textLength++;
            fieldWindows[window].shownLength++;
            windowLetterBudget[window] -= theLetterCost;
        }
    }
endText:
    *(u8 *)((char *)windowTextBuffers + window * 256 + fieldWindows[window].textLength) = 255;
}

/* WHAT IT DOES: Moves the text of a message window up by one line, two steps a frame.
 * HOW: Goes on until the distance is a multiple of 16, then writes on.
 * Entry: number of the window.
 * Exit: nothing. */
/* @implements 0x00632C1A ff7 ScrollFieldWindowLine */
void ScrollFieldWindowLine(s16 window)
{
    if (windowOwner[window] != currentEntity) {
    } else if (fieldWindows[window].textScroll & 0xf) {
        fieldWindows[window].textScroll -= 2;
    } else {
        fieldWindows[window].state = 2;
    }
}

/* WHAT IT DOES: Moves the whole text of a message window up until it is gone.
 * HOW: The step is a quarter of the writing speed, which grows while the confirm button is held
 *      and falls otherwise. At a speed below 4 the text does not move. When the page is gone a
 *      new one is started.
 * Entry: number of the window.
 * Exit: nothing. */
/* @implements 0x00632C80 ff7 ScrollFieldWindowPage */
void ScrollFieldWindowPage(s16 window)
{
    if (windowOwner[window] != currentEntity) {
    } else if (fieldWindows[window].textScroll + windowPageLength[window] > 0) {
        fieldWindows[window].textScroll -= windowWriteSpeed[window] >> 2;
        if (fieldState->mappedKeysHeld & 0x20) {
            windowWriteSpeed[window]++;
            if (windowWriteSpeed[window] > 128) {
                windowWriteSpeed[window] = 128;
            }
        } else {
            windowWriteSpeed[window]--;
            if (windowWriteSpeed[window] <= 1) {
                windowWriteSpeed[window] = 1;
            }
        }
    } else {
        fieldWindows[window].state = 9;
    }
}

/* WHAT IT DOES: Empties a message window for the next page of its text.
 * HOW: Sets text, counters and scrolling back and goes on writing.
 * Entry: number of the window.
 * Exit: nothing. */
/* @implements 0x00632D8F ff7 StartFieldWindowPage */
void StartFieldWindowPage(s16 window)
{
    if (windowOwner[window] != currentEntity) {
    } else {
        fieldWindows[window].textLength = 0;
        fieldWindows[window].shownLength = 0;
        fieldWindows[window].textScroll = 0;
        fieldWindows[window].lineCount = 0;
        fieldWindows[window].state = 2;
        windowTextBuffers[window].firstLetter = 255;
        windowScrolledLines[window] = 0;
        windowWriteSpeed[window] = 1;
    }
}

/* WHAT IT DOES: Lets a message window shrink by one step and closes it at the end.
 * HOW: Takes a quarter of the full size off both sides. At 8 or less the window is closed and
 *      belongs to nobody.
 * Entry: number of the window.
 * Exit: 1 when the window is closed, else 0. */
/* @implements 0x00632E28 ff7 ShrinkFieldWindow */
int ShrinkFieldWindow(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        return 0;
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

/* WHAT IT DOES: Gives the next number that a message shows.
 * HOW: The script has set a bank and a place for each number. Bank 0 is the number itself; 1
 *      and 2, 3 and 4, 11 and 12, 13 and 14, 15 and 7 are the five blocks of saved variables of
 *      256 bytes, read as one byte or as two; 5 and 6 are the variables of the field.
 * Entry: number of the window.
 * Exit: the number, 0 for an unknown bank. */
/* @implements 0x00632F6B ff7 ReadMessageVariable */
s16 ReadMessageVariable(s16 window)
{
    s16 value;
    u16 curPlace;

    switch ((u32)*(u8 *)((char *)messageVarBank + window * 8 + windowVariableIndex[window])) {
    case 0:
        value = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2);
        break;
    case 1:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2);
        value = savedVars[curPlace];
        break;
    case 2:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2);
        value = savedVars[curPlace];
        value |= savedVarsHigh[curPlace] * 256;
        break;
    case 3:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2) + 256;
        value = savedVars[curPlace];
        break;
    case 4:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2) + 256;
        value = savedVars[curPlace];
        value |= savedVarsHigh[curPlace] * 256;
        break;
    case 11:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2) + 512;
        value = savedVars[curPlace];
        break;
    case 12:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2) + 512;
        value = savedVars[curPlace];
        value |= savedVarsHigh[curPlace] * 256;
        break;
    case 13:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2) + 768;
        value = savedVars[curPlace];
        break;
    case 15:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2) + 0x400;
        value = savedVars[curPlace];
        break;
    case 14:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2) + 768;
        value = savedVars[curPlace];
        value |= savedVarsHigh[curPlace] * 256;
        break;
    case 7:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2) + 0x400;
        value = savedVars[curPlace];
        value |= savedVarsHigh[curPlace] * 256;
        break;
    case 5:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2);
        value = tempVars[curPlace];
        break;
    case 6:
        curPlace = *(s16 *)((char *)messageVarPlace + window * 16 + windowVariableIndex[window] * 2);
        value = tempVars[curPlace];
        value |= tempVarsHigh[curPlace] * 256;
        break;
    default:
        value = 0;
    }
    return value;
}

/* WHAT IT DOES: Writes a number in the letters of the field's texts.
 * HOW: Takes the digits from 10,000 down and leaves out zeros at the front. The text ends with
 *      0xFF.
 * Entry: the number, address of the text.
 * Exit: nothing; the text is written. */
/* @implements 0x006333A3 ff7 NumberToFieldText */
void NumberToFieldText(u16 number, u8 *text)
{
    int started;
    s16 length;
    s16 divisor;
    s16 curDigit;

    started = 0;
    divisor = 0x2710;
    for (length = 0; divisor > 1; divisor = divisor / 10) {
        curDigit = number / divisor;
        if (started || curDigit) {
            started = 1;
            text[length] = fieldDigitLetters[curDigit];
            length++;
        }
        number -= curDigit * divisor;
    }
    text[length] = fieldDigitLetters[number];
    text[length + 1] = 255;
}

/* WHAT IT DOES: Writes a number with five places in the letters of the field's texts.
 * HOW: Works like NumberToFieldText but puts a space for each zero at the front.
 * Entry: the number, address of the text.
 * Exit: nothing; the text is written. */
/* @implements 0x00633460 ff7 NumberToPaddedFieldText */
void NumberToPaddedFieldText(u16 number, u8 *text)
{
    int started;
    s16 length;
    s16 divisor;
    s16 curDigit;

    started = 0;
    divisor = 0x2710;
    for (length = 0; divisor > 1; divisor = divisor / 10) {
        curDigit = number / divisor;
        if (started || curDigit) {
            started = 1;
            text[length] = fieldDigitLetters[curDigit];
            length++;
        } else if (!started) {
            text[length] = 0;
            length++;
        }
        number -= curDigit * divisor;
    }
    text[length] = fieldDigitLetters[number];
    text[length + 1] = 255;
}

/* WHAT IT DOES: Writes a number in hexadecimal in the letters of the field's texts.
 * HOW: Works like NumberToFieldText but divides by 16, from 0x1000 down.
 * Entry: the number, address of the text.
 * Exit: nothing; the text is written. */
/* @implements 0x00633543 ff7 NumberToHexFieldText */
void NumberToHexFieldText(u16 number, u8 *text)
{
    int started;
    s16 length;
    s16 divisor;
    s16 curDigit;

    started = 0;
    divisor = 0x1000;
    for (length = 0; divisor > 1; divisor = divisor / 16) {
        curDigit = number / divisor;
        if (started || curDigit) {
            started = 1;
            text[length] = fieldDigitLetters[curDigit];
            length++;
        }
        number -= curDigit * divisor;
    }
    text[length] = fieldDigitLetters[number];
    text[length + 1] = 255;
}

/* WHAT IT DOES: Copies a text of the field as the name of the place that the menu shows.
 * HOW: Copies up to 23 letters and ends with 0xFF. Pairs of marks and the names of characters
 *      are written out; codes that take one more byte are copied.
 * Entry: number of the text.
 * Exit: 1, or 0 when the field has no texts. */
/* @implements 0x00633601 ff7 SetMapName */
int SetMapName(s16 textNumber)
{
    FieldTexts *oneSource;
    s16 namePlace;
    s16 length;
    int zeroHere;
    u8 *myName;
    s16 character;

    zeroHere = 0;
    if (!fieldTexts) {
        return 0;
    }
    oneSource = fieldTexts;
    *(int *)&oneSource += *(u8 *)((char *)fieldTexts + textNumber * 2 + 2);
    *(int *)&oneSource += *(u8 *)((char *)fieldTexts + textNumber * 2 + 3) * 256;
    namePlace = 0;
    length = 0;
    while (length < 23) {
        switch (oneSource->letter) {
        case 255:
            goto endText;
        case 226:
            (*(int *)&oneSource)++;
            mapName[length] = 12;
            length++;
            mapName[length] = 0;
            length++;
            break;
        case 227:
            (*(int *)&oneSource)++;
            mapName[length] = 14;
            length++;
            mapName[length] = 2;
            length++;
            break;
        case 228:
            (*(int *)&oneSource)++;
            mapName[length] = 169;
            length++;
            mapName[length] = 2;
            length++;
            break;
        case 234:
        case 235:
        case 236:
        case 237:
        case 238:
        case 239:
        case 240:
        case 241:
        case 242:
            character = oneSource->letter - 234;
            myName = GetCharacterName(character);
            if (myName[namePlace] == 255 || namePlace >= 9) {
                (*(int *)&oneSource)++;
                namePlace = 0;
            } else {
                mapName[length] = myName[namePlace];
                namePlace++;
                length++;
            }
            break;
        case 250:
        case 251:
        case 252:
        case 253:
        case 254:
            mapName[length] = oneSource->letter;
            (*(int *)&oneSource)++;
            length++;
            break;
        default:
            mapName[length] = oneSource->letter;
            (*(int *)&oneSource)++;
            length++;
        }
    }
endText:
    mapName[length] = 255;
    return 1;
}

/* WHAT IT DOES: Copies a text of the field as the name of a character.
 * HOW: Copies letter by letter up to 0xFF. A name with nine letters or more gets no end mark,
 *      and the length is not checked.
 * Entry: number of the character, number of the text.
 * Exit: nothing; the name is changed. */
/* @implements 0x00633879 ff7 SetCharacterNameFromText */
void SetCharacterNameFromText(s16 character, s16 textNumber)
{
    FieldTexts *source;
    s16 thisLength;
    u8 *thisName;

    if (!fieldTexts) {
    } else {
        source = fieldTexts;
        *(int *)&source += *(u8 *)((char *)fieldTexts + textNumber * 2 + 2);
        *(int *)&source += *(u8 *)((char *)fieldTexts + textNumber * 2 + 3) * 256;
        thisLength = 0;
        thisName = GetCharacterName(character);
        while (source->letter != 255) {
            *thisName = source->letter;
            thisName++;
            (*(int *)&source)++;
            thisLength++;
        }
        if (thisLength < 9) {
            *thisName = 255;
        }
    }
}
