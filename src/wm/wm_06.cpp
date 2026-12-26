#include "game.h"

/* WHAT IT DOES: Does nothing.
 * HOW: Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075EE20 ff7 WorldWindowIdle */
void WorldWindowIdle(void)
{
}

/* WHAT IT DOES: Gets a message about a missing text file and drops it.
 * HOW: Empty here; it comes from the time the game was made.
 * Entry: the message.
 * Exit: nothing. */
/* @implements 0x0075EE25 ff7 ReportWorldWindowError */
void ReportWorldWindowError(char *message)
{
}

/* WHAT IT DOES: Closes the four message windows and finds the file with the texts.
 * HOW: The texts lie where the field script would have them, at the place written 4 bytes
 *      behind its start. With 0 there is no text file.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075EE2A ff7 ResetWorldWindows */
void ResetWorldWindows(void)
{
    int window;

    openWindowCount = 0;
    for (window = 0; window < 4; window++) {
        ResetWorldWindow(window);
    }
    if (*(u16 *)((char *)fieldScript + 4)) {
        worldTextFile = (WorldTextFile *)((int)fieldScript + *(u16 *)((char *)fieldScript + 4));
    } else {
        worldTextFile = 0;
    }
}

/* WHAT IT DOES: Gives one message window its usual place, size and look.
 * HOW: 8 from the left, 304 wide and 73 high; window 1 lies at the top, all others at the
 *      bottom. Clears the numbers that can go into its text.
 * Entry: the window, 0 to 3.
 * Exit: nothing. */
/* @implements 0x0075EE94 ff7 ResetWorldWindow */
void ResetWorldWindow(s16 window)
{
    int i;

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
    fieldWindows[window].height = 73;
    fieldWindows[window].shownWidth = 1;
    fieldWindows[window].shownHeight = 1;
    fieldWindows[window].extraKind = 0;
    fieldWindows[window].numberOption = 0;
    fieldWindows[window].numberDigits = 6;
    fieldWindows[window].extraX = 0;
    fieldWindows[window].extraY = 0;
    fieldWindows[window].lockFlags = 0;
    windowOwner[window] = 255;
    for (i = 0; i < 8; i++) {
        *(u8 *)((char *)worldWindowNumberKinds + i + window * 8) = 0;
        *(s16 *)((char *)worldWindowNumbers + window * 16 + i * 2) = 0;
    }
    worldWindowWaitFrames[window] = 0;
}

/* WHAT IT DOES: Starts to close a message window.
 * HOW: A window that is still growing goes on. All states in which text is shown or waits go to
 *      the closing one.
 * Entry: the window.
 * Exit: 0 while it still grows, else 1. */
/* @implements 0x0075EFED ff7 AskWorldWindowToClose */
int AskWorldWindowToClose(s16 window)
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

/* WHAT IT DOES: Sets the look of a message window and what the player may do with it.
 * HOW: Lock bit 0 keeps the player from closing it, bit 1 from making the text faster.
 * Entry: the window, the style and the lock bits.
 * Exit: nothing. */
/* @implements 0x0075F073 ff7 SetWorldWindowStyle */
void SetWorldWindowStyle(s16 window, s16 styleArg, s16 lockFlagsArg)
{
    fieldWindows[window].style = styleArg;
    fieldWindows[window].lockFlags = lockFlagsArg;
}

/* WHAT IT DOES: Closes all four message windows at once.
 * HOW: Clears their state, owner and wait. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075F09A ff7 CloseAllWorldWindows */
void CloseAllWorldWindows(void)
{
    int window;

    for (window = 0; window < 4; window++) {
        fieldWindows[window].state = 0;
        fieldWindows[window].shownLength = 0;
        windowOwner[window] = 255;
        worldWindowWaitFrames[window] = 0;
    }
    openWindowCount = 0;
}

/* WHAT IT DOES: Sets place and size of a message window.
 * HOW: The place is moved so that the window keeps 8 from the edges; the picture counts as 320
 *      by 232.
 * Entry: the window, left edge, upper edge, width and height.
 * Exit: nothing. */
/* @implements 0x0075F0F8 ff7 SetWorldWindowFrame */
void SetWorldWindowFrame(s16 window, s16 left, s16 top, s16 widthArg, s16 heightArg)
{
    if (left < 8) {
        left = 8;
    }
    if (left + widthArg > 312) {
        left = 312 - widthArg;
    }
    if (top < 8) {
        top = 8;
    }
    if (top + heightArg > 224) {
        top = 224 - heightArg;
    }
    fieldWindows[window].x = left;
    fieldWindows[window].y = top;
    fieldWindows[window].width = widthArg;
    fieldWindows[window].height = heightArg;
}

/* WHAT IT DOES: Moves a message window.
 * HOW: Adds to its place without a check. Nothing calls it.
 * Entry: the window and the way to the right and down.
 * Exit: nothing. */
/* @implements 0x0075F1A4 ff7 MoveWorldWindow */
void MoveWorldWindow(s16 window, s16 stepX, s16 stepY)
{
    fieldWindows[window].x += stepX;
    fieldWindows[window].y += stepY;
}

/* WHAT IT DOES: Sets the height of a message window.
 * HOW: Writes the number without a check. Nothing calls it.
 * Entry: the window and the height.
 * Exit: nothing. */
/* @implements 0x0075F1E9 ff7 SetWorldWindowHeight */
void SetWorldWindowHeight(s16 window, s16 heightArg)
{
    fieldWindows[window].height = heightArg;
}

/* WHAT IT DOES: Moves a message window without a choice on by one frame.
 * HOW: The states: 0 closed, 1 growing, 2 text is written, 3 waits for some frames, 4 full, the
 *      OK button moves on by a line, 5 and 7 closing, 6 the text is done, the OK button closes,
 *      8 moves up by a line, 9 clears the page, 11 the OK button moves the whole page up, 12
 *      the page moves up, 13 the OK button goes on with the text, 14 the OK button starts a new
 *      page.
 * Entry: the window and the number of the text.
 * Exit: 1 when the window has closed or could not open, else 0. */
/* @implements 0x0075F200 ff7 RunWorldWindow */
int RunWorldWindow(u8 window, u8 textNumber)
{
    switch (fieldWindows[window].state) {
    case 0:
        if (OpenWorldWindow(window, textNumber)) {
            return 1;
        }
        break;
    case 1:
        GrowWorldWindow(window);
        break;
    case 2:
        WriteWorldWindowText(window);
        break;
    case 8:
        ScrollWorldWindowLine(window);
        break;
    case 12:
        ScrollWorldWindowPage(window);
        break;
    case 13:
        if (fieldState->mappedKeysPressed & 0x20) {
            fieldWindows[window].state = 2;
        }
        break;
    case 3:
        if (!worldWindowWaitFrames[window]) {
            fieldWindows[window].state = 2;
        } else {
            worldWindowWaitFrames[window]--;
        }
        break;
    case 4:
        if (fieldState->mappedKeysPressed & 0x20 && fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 + worldWindowLinesGone[window] + (-1)) {
            fieldWindows[window].state = 8;
            fieldWindows[window].textScroll -= 2;
            worldWindowLinesGone[window]++;
        }
        break;
    case 6:
        if (fieldWindows[window].lockFlags & 1) {
        } else if (fieldState->mappedKeysPressed & 0x20) {
            fieldWindows[window].state = 7;
            ShrinkWorldWindow(window);
        }
        break;
    case 14:
        if (fieldState->mappedKeysPressed & 0x20) {
            ClearWorldWindowPage(window);
        }
        break;
    case 11:
        if (fieldState->mappedKeysPressed & 0x20) {
            fieldWindows[window].state = 12;
            worldWindowScrollLength[window] = fieldWindows[window].lineCount * 16 + 17;
            fieldWindows[window].textScroll -= 2;
        }
        break;
    case 9:
        ClearWorldWindowPage(window);
        break;
    case 5:
    case 7:
        if (ShrinkWorldWindow(window)) {
            return 1;
        }
    }
    return 0;
}

/* WHAT IT DOES: Moves a message window with a choice on by one frame.
 * HOW: Has the same states as a window without a choice. When the text is done the up and down
 *      buttons move the hand between the first and the last line, 16 apart, and the OK button
 *      takes the line. While the window closes the hand blinks.
 * Entry: the window, the number of the text, the first and last line and where the chosen line
 *        is.
 * Exit: 1 when the window has closed or could not open, else 0; the chosen line is changed. */
/* @implements 0x0075F551 ff7 RunWorldChoiceWindow */
int RunWorldChoiceWindow(u8 window, u8 textNumber, u8 firstLine, u8 lastLine, s16 *line)
{
    switch (fieldWindows[window].state) {
    case 0:
        if (OpenWorldWindow(window, textNumber)) {
            return 1;
        }
        break;
    case 1:
        GrowWorldWindow(window);
        break;
    case 2:
        WriteWorldWindowText(window);
        break;
    case 8:
        ScrollWorldWindowLine(window);
        break;
    case 12:
        ScrollWorldWindowPage(window);
        break;
    case 13:
        if (fieldState->mappedKeysPressed & 0x20) {
            fieldWindows[window].state = 2;
        }
        break;
    case 3:
        if (!worldWindowWaitFrames[window]) {
            fieldWindows[window].state = 2;
        } else {
            worldWindowWaitFrames[window]--;
        }
        break;
    case 4:
        if (fieldState->mappedKeysPressed & 0x20 && fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 + worldWindowLinesGone[window] + (-1)) {
            fieldWindows[window].state = 8;
            fieldWindows[window].textScroll -= 2;
            worldWindowLinesGone[window]++;
        }
        break;
    case 6:
        if (fieldWindows[window].lockFlags & 1) {
        } else {
            fieldWindows[window].cursorShown = 1;
            if (fieldState->keysPressed & 0x1000) {
                if (*line > firstLine) {
                    PlayWorldCursorSound();
                }
                (*line)--;
            }
            if (fieldState->keysPressed & 0x4000) {
                if (*line < lastLine) {
                    PlayWorldCursorSound();
                }
                (*line)++;
            }
            if (*line < firstLine) {
                *line = firstLine;
            }
            if (*line > lastLine) {
                *line = lastLine;
            }
            fieldWindows[window].cursorX = 5;
            fieldWindows[window].cursorY = *line * 16 + 6;
            if (fieldState->mappedKeysPressed & 0x20) {
                PlayWorldCursorSound();
                fieldWindows[window].state = 7;
                ShrinkWorldWindow(window);
            }
        }
        break;
    case 14:
        if (fieldState->mappedKeysPressed & 0x20) {
            ClearWorldWindowPage(window);
        }
        break;
    case 11:
        if (fieldState->mappedKeysPressed & 0x20) {
            fieldWindows[window].state = 12;
            worldWindowScrollLength[window] = fieldWindows[window].lineCount * 16 + 17;
            fieldWindows[window].textScroll -= 2;
        }
        break;
    case 9:
        ClearWorldWindowPage(window);
        break;
    case 5:
    case 7:
        if (ShrinkWorldWindow(window)) {
            fieldWindows[window].cursorShown = 0;
            return 1;
        }
        fieldWindows[window].cursorShown ^= 1;
    }
    return 0;
}

/* WHAT IT DOES: Plays the sound of the hand.
 * HOW: It is sound effect 1.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075F9D7 ff7 PlayWorldCursorSound */
void PlayWorldCursorSound(void)
{
    PlaySoundEffect(1);
}

/* WHAT IT DOES: Opens a message window and finds its text.
 * HOW: Does nothing when somebody owns the window. It starts at a quarter of its size, at least
 *      8. The text file has a table of places, 2 bytes each, from its third byte on.
 * Entry: the window and the number of the text.
 * Exit: 1 when there is no text file, else 0. */
/* @implements 0x0075F9E6 ff7 OpenWorldWindow */
int OpenWorldWindow(s16 window, s16 textNumber)
{
    if (!worldTextFile) {
        ReportWorldWindowError(worldTextMissingMessage);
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
    fieldWindows[window].text = &worldWindowTexts[window];
    worldWindowTexts[window].firstLetter = 255;
    worldWindowSource[window] = (int)worldTextFile;
    worldWindowSource[window] += *(u8 *)((char *)worldTextFile + textNumber * 2 + 2);
    worldWindowSource[window] += *(u8 *)((char *)worldTextFile + textNumber * 2 + 3) * 256;
    worldWindowSpeed[window] = 1;
    worldWindowCredit[window] = 0;
    worldWindowLinesGone[window] = 0;
    worldWindowNameAt[window] = 0;
    worldWindowNumberIndex[window] = 0;
    worldWindowInsertAt[window] = 0xffff;
    fieldWindows[window].state = 1;
    openWindowCount++;
    return 0;
}

/* WHAT IT DOES: Lets a message window grow by a quarter of its size.
 * HOW: Only for its owner. At full size the text starts.
 * Entry: the window.
 * Exit: nothing. */
/* @implements 0x0075FC16 ff7 GrowWorldWindow */
void GrowWorldWindow(s16 window)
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

/* WHAT IT DOES: Writes the next letters of a text into a message window.
 * HOW: Each frame adds to a store of room and each letter takes from it. The message speed sets
 *      both; holding the OK button makes it faster, up to a limit, unless lock bit 1 is set.
 *      Special letters: 231 next line, 232 and 233 new page, 234 to 242 names of characters,
 *      243 to 245 names of the party's members, letter 210 nine times for an empty place, and
 *      255 the end. Behind 254: 220 waits for the OK button, 221 waits for some frames, 222,
 *      223 and 225 a number in decimal, in base 16 and with leading blanks, 224 moves the page
 *      away, 226 a text from the saved variables, 210 to 219 and 233 a colour or a look.
 *      Letters from 250 to 253 are the first of two. Names and numbers are written letter by
 *      letter, so the text stays on them until they are done.
 * Entry: the window.
 * Exit: the text of the window has grown and ends with 255; its state may have changed. */
/* @implements 0x0075FDB2 ff7 WriteWorldWindowText */
void WriteWorldWindowText(s16 window)
{
    u16 theLength;
    s16 i;
    s16 theCreditStep;
    s16 letterCost;
    u8 *myName;
    u16 character;

    if (windowOwner[window] != currentEntity) {
        return;
    }
    if (fieldWindows[window].lockFlags & 2) {
        theCreditStep = 256;
        letterCost = 1;
    } else {
        if (fieldState->mappedKeysHeld & 0x20) {
            worldWindowSpeed[window]++;
            if (worldWindowSpeed[window] > 128) {
                worldWindowSpeed[window] = 128;
            }
        } else {
            worldWindowSpeed[window]--;
            if (worldWindowSpeed[window] <= 1) {
                worldWindowSpeed[window] = 1;
            }
        }
        if (fieldMessageSpeed < 128) {
            theCreditStep = (128 - fieldMessageSpeed >> 5) + 2;
            letterCost = 1;
        } else {
            theCreditStep = 2;
            letterCost = (fieldMessageSpeed - 128 >> 5) + 1;
        }
    }
    worldWindowCredit[window] += theCreditStep + (worldWindowSpeed[window] >> 4) * letterCost;
    while (worldWindowCredit[window] > letterCost) {
        switch ((u32)*(u8 *)worldWindowSource[window]) {
        case 255:
            fieldWindows[window].state = 6;
            worldWindowCredit[window] = 0;
            goto endText;
        case 231:
            if (fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 + worldWindowLinesGone[window] + (-1)) {
                fieldWindows[window].state = 4;
                worldWindowSpeed[window] = 1;
                worldWindowCredit[window] = 0;
                goto endText;
            }
            *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = *(u8 *)worldWindowSource[window];
            worldWindowSource[window]++;
            fieldWindows[window].textLength++;
            fieldWindows[window].lineCount++;
            break;
        case 232:
        case 233:
            worldWindowSource[window]++;
            fieldWindows[window].state = 14;
            worldWindowSpeed[window] = 1;
            worldWindowCredit[window] = 0;
            goto endText;
        case 234:
        case 235:
        case 236:
        case 237:
        case 238:
        case 239:
        case 240:
        case 241:
        case 242:
            character = *(u8 *)worldWindowSource[window] - 234;
            myName = GetCharacterName(character);
            if (myName[worldWindowNameAt[window]] == 255 || worldWindowNameAt[window] >= 9) {
                worldWindowSource[window]++;
                worldWindowNameAt[window] = 0;
            } else {
                *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = myName[worldWindowNameAt[window]];
                fieldWindows[window].textLength++;
                worldWindowNameAt[window]++;
                fieldWindows[window].shownLength++;
                worldWindowCredit[window] -= letterCost;
            }
            break;
        case 243:
        case 244:
        case 245:
            character = countdownSecondsShown[*(u8 *)worldWindowSource[window]];
            if (character == 255) {
                if (worldWindowNameAt[window] >= 9) {
                    worldWindowSource[window]++;
                    worldWindowNameAt[window] = 0;
                } else {
                    *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = 210;
                    fieldWindows[window].textLength++;
                    worldWindowNameAt[window]++;
                    fieldWindows[window].shownLength++;
                    worldWindowCredit[window] -= letterCost;
                }
            } else {
                myName = GetCharacterName(character);
                if (myName[worldWindowNameAt[window]] == 255 || worldWindowNameAt[window] >= 9) {
                    worldWindowSource[window]++;
                    worldWindowNameAt[window] = 0;
                } else {
                    *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = myName[worldWindowNameAt[window]];
                    fieldWindows[window].textLength++;
                    worldWindowNameAt[window]++;
                    fieldWindows[window].shownLength++;
                    worldWindowCredit[window] -= letterCost;
                }
            }
            break;
        case 254:
            *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = *(u8 *)worldWindowSource[window];
            worldWindowSource[window]++;
            fieldWindows[window].textLength++;
            switch ((u32)*(u8 *)worldWindowSource[window]) {
            case 220:
                fieldWindows[window].textLength--;
                worldWindowSource[window]++;
                fieldWindows[window].state = 13;
                worldWindowSpeed[window] = 1;
                worldWindowCredit[window] = 0;
                goto endText;
            case 224:
                fieldWindows[window].textLength--;
                worldWindowSource[window]++;
                fieldWindows[window].state = 11;
                worldWindowSpeed[window] = 1;
                worldWindowCredit[window] = 0;
                goto endText;
            case 222:
            case 223:
            case 225:
                fieldWindows[window].textLength--;
                worldWindowSource[window]--;
                if (worldWindowInsertAt[window] == -1) {
                    character = GetWorldTextNumber(window);
                    switch (*(u8 *)((char *)worldWindowSource[window] + 1)) {
                    case 222:
                        WriteWorldNumber(character, (u8 *)(window * 16 + (int)&worldWindowInsert[0].firstLetter));
                        break;
                    case 225:
                        WriteWorldNumberPadded(character, (u8 *)(window * 16 + (int)&worldWindowInsert[0].firstLetter));
                        break;
                    case 223:
                        WriteWorldNumberBaseSixteen(character, (u8 *)(window * 16 + (int)&worldWindowInsert[0].firstLetter));
                    }
                    worldWindowInsertAt[window]++;
                } else if (*(u8 *)((char *)worldWindowInsert + window * 16 + worldWindowInsertAt[window]) == 255 || worldWindowInsertAt[window] >= 16) {
                    worldWindowSource[window] += 2;
                    worldWindowInsertAt[window] = 0xffff;
                    worldWindowNumberIndex[window]++;
                } else {
                    *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = *(u8 *)((char *)worldWindowInsert + window * 16 + worldWindowInsertAt[window]);
                    fieldWindows[window].textLength++;
                    worldWindowInsertAt[window]++;
                    fieldWindows[window].shownLength++;
                    worldWindowCredit[window] -= letterCost;
                }
                break;
            case 226:
                fieldWindows[window].textLength--;
                worldWindowSource[window]--;
                if (worldWindowInsertAt[window] == -1) {
                    character = *(u8 *)((char *)worldWindowSource[window] + 2);
                    character |= *(u8 *)((char *)worldWindowSource[window] + 3) * 256;
                    theLength = *(u8 *)((char *)worldWindowSource[window] + 4);
                    theLength |= *(u8 *)((char *)worldWindowSource[window] + 5) * 256;
                    for (i = 0; i < theLength; i++) {
                        *(u8 *)((char *)worldWindowInsert + window * 16 + i) = *(u8 *)((char *)savedVars + character + i);
                    }
                    *(u8 *)((char *)worldWindowInsert + window * 16 + i) = 255;
                    worldWindowInsertAt[window]++;
                } else if (*(u8 *)((char *)worldWindowInsert + window * 16 + worldWindowInsertAt[window]) == 255) {
                    worldWindowSource[window] += 6;
                    worldWindowInsertAt[window] = 0xffff;
                } else {
                    *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = *(u8 *)((char *)worldWindowInsert + window * 16 + worldWindowInsertAt[window]);
                    fieldWindows[window].textLength++;
                    worldWindowInsertAt[window]++;
                    fieldWindows[window].shownLength++;
                    worldWindowCredit[window] -= letterCost;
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
                *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = *(u8 *)worldWindowSource[window];
                worldWindowSource[window]++;
                fieldWindows[window].textLength++;
                break;
            case 221:
                fieldWindows[window].state = 3;
                worldWindowSource[window]++;
                fieldWindows[window].textLength++;
                worldWindowWaitFrames[window] = *(u8 *)worldWindowSource[window];
                worldWindowSource[window]++;
                fieldWindows[window].textLength++;
                worldWindowWaitFrames[window] |= *(u8 *)worldWindowSource[window] * 256;
                worldWindowSource[window]++;
                fieldWindows[window].textLength++;
                goto endText;
            default:
                *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = *(u8 *)worldWindowSource[window];
                worldWindowSource[window]++;
                fieldWindows[window].textLength++;
                fieldWindows[window].shownLength++;
                worldWindowCredit[window] -= letterCost;
            }
            break;
        case 250:
        case 251:
        case 252:
        case 253:
            *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = *(u8 *)worldWindowSource[window];
            worldWindowSource[window]++;
            fieldWindows[window].textLength++;
        default:
            *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = *(u8 *)worldWindowSource[window];
            worldWindowSource[window]++;
            fieldWindows[window].textLength++;
            fieldWindows[window].shownLength++;
            worldWindowCredit[window] -= letterCost;
        }
    }
endText:
    *(u8 *)((char *)worldWindowTexts + window * 256 + fieldWindows[window].textLength) = 255;
}

/* WHAT IT DOES: Moves the text of a window up until the next line has room.
 * HOW: 2 at a time until 16 are reached; then the text goes on.
 * Entry: the window.
 * Exit: nothing. */
/* @implements 0x00760D99 ff7 ScrollWorldWindowLine */
void ScrollWorldWindowLine(s16 window)
{
    if (windowOwner[window] != currentEntity) {
    } else if (fieldWindows[window].textScroll & 0xf) {
        fieldWindows[window].textScroll -= 2;
    } else {
        fieldWindows[window].state = 2;
    }
}

/* WHAT IT DOES: Moves the whole text of a window up and out.
 * HOW: The step is a quarter of the text speed, which grows while the OK button is held. As the
 *      speed starts at 1, nothing moves until it is 4. Then the page is cleared.
 * Entry: the window.
 * Exit: nothing. */
/* @implements 0x00760DFF ff7 ScrollWorldWindowPage */
void ScrollWorldWindowPage(s16 window)
{
    if (windowOwner[window] != currentEntity) {
    } else if (fieldWindows[window].textScroll + worldWindowScrollLength[window] > 0) {
        fieldWindows[window].textScroll -= worldWindowSpeed[window] >> 2;
        if (fieldState->mappedKeysHeld & 0x20) {
            worldWindowSpeed[window]++;
            if (worldWindowSpeed[window] > 128) {
                worldWindowSpeed[window] = 128;
            }
        } else {
            worldWindowSpeed[window]--;
            if (worldWindowSpeed[window] <= 1) {
                worldWindowSpeed[window] = 1;
            }
        }
    } else {
        fieldWindows[window].state = 9;
    }
}

/* WHAT IT DOES: Empties a message window for the next page.
 * HOW: Only for its owner. The text goes on where it stopped.
 * Entry: the window.
 * Exit: nothing. */
/* @implements 0x00760F0E ff7 ClearWorldWindowPage */
void ClearWorldWindowPage(s16 window)
{
    if (windowOwner[window] != currentEntity) {
    } else {
        fieldWindows[window].textLength = 0;
        fieldWindows[window].shownLength = 0;
        fieldWindows[window].textScroll = 0;
        fieldWindows[window].lineCount = 0;
        fieldWindows[window].state = 2;
        worldWindowTexts[window].firstLetter = 255;
        worldWindowLinesGone[window] = 0;
        worldWindowSpeed[window] = 1;
    }
}

/* WHAT IT DOES: Lets a message window shrink by a quarter of its size and closes it.
 * HOW: It is closed when both sides are 8 or less.
 * Entry: the window.
 * Exit: 1 when it is closed or belongs to somebody else, else 0. */
/* @implements 0x00760FA7 ff7 ShrinkWorldWindow */
int ShrinkWorldWindow(s16 window)
{
    if (windowOwner[window] != currentEntity) {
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

/* WHAT IT DOES: Gives the next number that goes into the text of a window.
 * HOW: The kind says where it is: 0 the number itself; 1 to 4, 7 and 11 to 15 a byte or two
 *      bytes in one of the five banks of saved variables; 5 and 6 a byte or two bytes of the
 *      temporary ones. All other kinds give 0.
 * Entry: the window.
 * Exit: the number. */
/* @implements 0x007610ED ff7 GetWorldTextNumber */
s16 GetWorldTextNumber(s16 window)
{
    s16 number;
    u16 theAt;

    switch ((u32)*(u8 *)((char *)worldWindowNumberKinds + window * 8 + worldWindowNumberIndex[window])) {
    case 0:
        number = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2);
        break;
    case 1:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2);
        number = savedVars[theAt];
        break;
    case 2:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2);
        number = savedVars[theAt];
        number |= savedVarsHigh[theAt] * 256;
        break;
    case 3:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2) + 256;
        number = savedVars[theAt];
        break;
    case 4:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2) + 256;
        number = savedVars[theAt];
        number |= savedVarsHigh[theAt] * 256;
        break;
    case 11:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2) + 512;
        number = savedVars[theAt];
        break;
    case 12:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2) + 512;
        number = savedVars[theAt];
        number |= savedVarsHigh[theAt] * 256;
        break;
    case 13:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2) + 768;
        number = savedVars[theAt];
        break;
    case 15:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2) + 0x400;
        number = savedVars[theAt];
        break;
    case 14:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2) + 768;
        number = savedVars[theAt];
        number |= savedVarsHigh[theAt] * 256;
        break;
    case 7:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2) + 0x400;
        number = savedVars[theAt];
        number |= savedVarsHigh[theAt] * 256;
        break;
    case 5:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2);
        number = tempVars[theAt];
        break;
    case 6:
        theAt = *(s16 *)((char *)worldWindowNumbers + window * 16 + worldWindowNumberIndex[window] * 2);
        number = tempVars[theAt];
        number |= tempVarsHigh[theAt] * 256;
        break;
    default:
        number = 0;
    }
    return number;
}

/* WHAT IT DOES: Writes a number as text without leading noughts.
 * HOW: Divides by 10000, 1000, 100 and 10.
 * Entry: the number and where the text goes.
 * Exit: the text ends with 255. */
/* @implements 0x00761525 ff7 WriteWorldNumber */
void WriteWorldNumber(u16 number, u8 *textOut)
{
    int started;
    s16 divisor;
    s16 length;
    s16 curDigit;

    started = 0;
    divisor = 0x2710;
    for (length = 0; divisor > 1; divisor = divisor / 10) {
        curDigit = number / divisor;
        if (started || curDigit) {
            started = 1;
            textOut[length] = worldTextDigits[curDigit];
            length++;
        }
        number -= curDigit * divisor;
    }
    textOut[length] = worldTextDigits[number];
    textOut[length + 1] = 255;
}

/* WHAT IT DOES: Writes a number as text of five letters.
 * HOW: Leading noughts are written as letter 63.
 * Entry: the number and where the text goes.
 * Exit: the text ends with 255. */
/* @implements 0x007615E2 ff7 WriteWorldNumberPadded */
void WriteWorldNumberPadded(u16 number, u8 *textOut)
{
    int started;
    s16 divisor;
    s16 length;
    s16 curDigit;

    started = 0;
    divisor = 0x2710;
    for (length = 0; divisor > 1; divisor = divisor / 10) {
        curDigit = number / divisor;
        if (started || curDigit) {
            started = 1;
            textOut[length] = worldTextDigits[curDigit];
            length++;
        } else if (!started) {
            textOut[length] = 63;
            length++;
        }
        number -= curDigit * divisor;
    }
    textOut[length] = worldTextDigits[number];
    textOut[length + 1] = 255;
}

/* WHAT IT DOES: Writes a number as text in base 16 without leading noughts.
 * HOW: Divides by 4096, 256 and 16.
 * Entry: the number and where the text goes.
 * Exit: the text ends with 255. */
/* @implements 0x007616C5 ff7 WriteWorldNumberBaseSixteen */
void WriteWorldNumberBaseSixteen(u16 number, u8 *textOut)
{
    int started;
    s16 divisor;
    s16 length;
    s16 curDigit;

    started = 0;
    divisor = 0x1000;
    for (length = 0; divisor > 1; divisor = divisor / 16) {
        curDigit = number / divisor;
        if (started || curDigit) {
            started = 1;
            textOut[length] = worldTextDigits[curDigit];
            length++;
        }
        number -= curDigit * divisor;
    }
    textOut[length] = worldTextDigits[number];
    textOut[length + 1] = 255;
}

/* WHAT IT DOES: Makes one of the map's texts the name of the place.
 * HOW: Writes up to 23 letters. Letters 234 to 242 are replaced by the names of characters,
 *      letters 250 to 254 are the first of two. Nothing calls it.
 * Entry: the number of the text.
 * Exit: 1, or 0 when there is no text file. */
/* @implements 0x00761783 ff7 SetMapNameFromWorldText */
int SetMapNameFromWorldText(s16 textNumber)
{
    WorldTextFile *letterUsed;
    s16 nameAt;
    s16 at;
    u8 *name;
    s16 character;

    if (!worldTextFile) {
        ReportWorldWindowError("No mes data!");
        return 0;
    }
    letterUsed = worldTextFile;
    *(int *)&letterUsed += *(u8 *)((char *)worldTextFile + textNumber * 2 + 2);
    *(int *)&letterUsed += *(u8 *)((char *)worldTextFile + textNumber * 2 + 3) * 256;
    nameAt = 0;
    at = 0;
    while (at < 23) {
        switch (letterUsed->letter) {
        case 255:
            goto endText;
        case 234:
        case 235:
        case 236:
        case 237:
        case 238:
        case 239:
        case 240:
        case 241:
        case 242:
            character = letterUsed->letter - 234;
            name = GetCharacterName(character);
            if (name[nameAt] == 255 || nameAt >= 9) {
                (*(int *)&letterUsed)++;
                nameAt = 0;
            } else {
                mapName[at] = name[nameAt];
                nameAt++;
                at++;
            }
            break;
        case 250:
        case 251:
        case 252:
        case 253:
        case 254:
            mapName[at] = letterUsed->letter;
            (*(int *)&letterUsed)++;
            at++;
        default:
            mapName[at] = letterUsed->letter;
            (*(int *)&letterUsed)++;
            at++;
        }
    }
endText:
    mapName[at] = 255;
    return 1;
}

/* WHAT IT DOES: Makes one of the map's texts the name of a character.
 * HOW: Copies the letters without a limit and writes the end mark when they are fewer than
 *      nine. Nothing calls it.
 * Entry: the character and the number of the text.
 * Exit: nothing. */
/* @implements 0x00761937 ff7 SetCharacterNameFromWorldText */
void SetCharacterNameFromWorldText(s16 character, s16 textNumber)
{
    WorldTextFile *text;
    s16 length;
    u8 *thisName;

    if (!worldTextFile) {
        ReportWorldWindowError("No mes data!");
    } else {
        text = worldTextFile;
        *(int *)&text += *(u8 *)((char *)worldTextFile + textNumber * 2 + 2);
        *(int *)&text += *(u8 *)((char *)worldTextFile + textNumber * 2 + 3) * 256;
        length = 0;
        thisName = GetCharacterName(character);
        while (text->letter != 255) {
            *thisName = text->letter;
            thisName++;
            (*(int *)&text)++;
            length++;
        }
        if (length < 9) {
            *thisName = 255;
        }
    }
}
