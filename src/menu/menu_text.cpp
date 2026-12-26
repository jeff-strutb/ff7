#include "game.h"

/* WHAT IT DOES: Turns the plain name of a key into letters of the menu.
 * HOW: Each letter is 32 less than in ASCII; 255 ends the text.
 * Entry: place for the letters, the plain text.
 * Exit: nothing. */
/* @implements 0x006C3DE0 ff7 EncodeInputName */
void EncodeInputName(u8 *letters, s8 *plainText)
{
    int letter;

    letter = 0;
    while (plainText[letter]) {
        letters[letter] = *(u8 *)((char *)plainText + letter) - 32;
        letter++;
    }
    letters[letter] = 255;
}

/* WHAT IT DOES: Copies the current assignment of keys and buttons to the one that is changed.
 * HOW: 300 bytes from the second number on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C3E25 ff7 StartBindingEdit */
void StartBindingEdit(void)
{
    *(Block300 *)((char *)editedBindings + 4) = *(Block300 *)((char *)inputBindings + 4);
}

/* WHAT IT DOES: Makes the changed assignment the current one and the player's own.
 * HOW: Copies 300 bytes to both.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C3E3F ff7 ApplyBindingEdit */
void ApplyBindingEdit(void)
{
    *(Block300 *)((char *)inputBindings + 4) = *(Block300 *)((char *)editedBindings + 4);
    *(Block300 *)customBindings = *(Block300 *)((char *)editedBindings + 4);
}

/* WHAT IT DOES: Reads the key or pad button the player wants to assign.
 * HOW: For the keyboard it takes the first key that went down among the waiting events. For the
 *      pad it asks two buttons through the current assignment and the four directions and
 *      buttons 2 to 10 from the state of the joystick. Codes of the pad begin at 227.
 * Entry: 1 for the keyboard, 2 for the pad.
 * Exit: the code, or 0 when nothing was pressed. */
/* @implements 0x006C3E6A ff7 ReadBindingInput */
int ReadBindingInput(int device)
{
    JoystickState *joystick;
    InputEvent *keyEvent;
    int eventNumber;

    switch (device) {
    case 1:
        for (eventNumber = 0; eventNumber < CountKeyboardEvents(); eventNumber++) {
            keyEvent = ReadKeyboardEvent();
            if (keyEvent && keyEvent->inputValue & 0x80) {
                return keyEvent->inputCode;
            }
        }
        break;
    case 2:
        joystick = ReadJoystickState();
        if (AreButtonsPressed(0x800000)) {
            return 235;
        }
        if (AreButtonsPressed(0x1000000)) {
            return 237;
        }
        if (joystick) {
            if (joystick->isUp) {
                return 227;
            }
            if (joystick->isDown) {
                return 228;
            }
            if (joystick->isLeft) {
                return 229;
            }
            if (joystick->isRight) {
                return 230;
            }
            if (joystick->button2) {
                return 236;
            }
            if (joystick->button4) {
                return 238;
            }
            if (joystick->button5) {
                return 239;
            }
            if (joystick->button6) {
                return 240;
            }
            if (joystick->button7) {
                return 241;
            }
            if (joystick->button8) {
                return 242;
            }
            if (joystick->button9) {
                return 243;
            }
            if (joystick->button10) {
                return 244;
            }
        }
    }
    return 0;
}

/* WHAT IT DOES: Sets the start values of the screen that assigns keys and pad buttons.
 * HOW: A cursor of two columns and 14 rows, and a copy of the current assignment.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C3FEB ff7 OpenButtonScreen */
void OpenButtonScreen(void)
{
    InitMenuCursor((MenuCursor *)&bindingCursorColumn, 0, 0, 2, 14, 0, 0, 2, 14, 0, 0, 0, 1, 0, 0);
    bindingState = 0;
    bindingFrames = 0;
    StartBindingEdit();
}

/* WHAT IT DOES: Draws the screen that assigns keys and pad buttons and reads its input.
 * HOW: For each of the 14 buttons it shows the name of the key and of the pad button; the one
 *      that waits for input has a raised box. The button that confirms starts waiting; the next
 *      key or pad button is taken. When that code belonged to another button already, the two
 *      are exchanged, and both columns are searched for it. The button that cancels takes the
 *      assignment over and leaves. The number of a button is found by shifting its bit down.
 * Entry: place for the answer.
 * Exit: nothing; the answer is set to 1 when the screen is left. */
/* @implements 0x006C4032 ff7 RunButtonScreen */
void RunButtonScreen(int *isFinished)
{
    int otherRow;
    int myOtherButton;
    int rowLow;
    int lowLabel;
    int columnLow;
    int cellRow;
    int labelNow;
    int column;
    int pressedCode;
    int nameLettersUsed[7];
    int labelX;
    int curButton;
    int curUnusedMargin;
    int oneNameWidth;
    int window;
    s16 boxPlace[2];
    s16 boxSizeKept[2];

    labelX = 50;
    curUnusedMargin = 50;
    if (isLowResolution != 1) {
        for (window = 0; window < 2; window++) {
            DrawMenuWindow((MenuRects *)((int)buttonScreenWindows + window * 8), 0.2f);
        }
        DrawMenuText(200, 75, keyboardColumnTitle, 4, 0x3dcccccd);
        DrawMenuText(400, 75, joystickColumnTitle, 4, 0x3dcccccd);
        for (labelNow = 0; labelNow < 14; labelNow++) {
            DrawMenuText(labelX, labelNow * 24 + 124, (char *)((labelNow + 3) * 50 + (int)("0RESS")), 3, 0x3dcccccd);
        }
        for (column = 0; column < 2; column++) {
            for (cellRow = 0; cellRow < 14; cellRow++) {
                curButton = 0;
                while (*(int *)((char *)bindingCells + column * 168 + cellRow * 12 + 8) >> curButton) {
                    curButton++;
                }
                EncodeInputName((u8 *)nameLettersUsed, (s8 *)inputNames[*(int *)((char *)editedBindings + column * 100 + curButton * 4)]);
                if (column == bindingCursorColumn && (cellRow == bindingCursorRow && bindingState)) {
                    oneNameWidth = GetTextWidth((char *)nameLettersUsed);
                    boxPlace[0] = *(int *)((char *)bindingCells + column * 168 + cellRow * 12) - 4;
                    boxPlace[1] = cellRow * 24 + 122;
                    boxSizeKept[0] = oneNameWidth + 6;
                    boxSizeKept[1] = 26;
                    DrawRaisedBox((PsxShortVector *)boxPlace, 0x3dcccccd);
                }
                DrawMenuText(*(int *)((char *)bindingCells + column * 168 + cellRow * 12), cellRow * 24 + 124, (char *)nameLettersUsed, 7, 0x3dcccccd);
            }
        }
        DrawMenuHand(bindingCursorColumn * 200 + 155, bindingCursorRow * 24 + 129, 0);
        switch (bindingState) {
        case 0:
            if (bindingFrames & 0x80) {
                DrawMenuText(26, 13, "0RESS", 7, 0x3dcccccd);
            } else {
                DrawMenuText(26, 13, "0RESS", 7, 0x3dcccccd);
            }
            break;
        case 1:
        case 2:
            DrawMenuText(26, 13, ".OW", 7, 0x3dcccccd);
        }
    } else {
        for (window = 0; window < 2; window++) {
            DrawMenuWindowLow((MenuRects *)((int)buttonScreenWindowsLow + window * 8), 0.2f);
        }
        DrawMenuTextLow(100, 38, keyboardColumnTitle, 4, 0x3dcccccd);
        DrawMenuTextLow(200, 38, joystickColumnTitle, 4, 0x3dcccccd);
        for (lowLabel = 0; lowLabel < 14; lowLabel++) {
            DrawMenuTextLow(labelX >> 1, lowLabel * 12 + 58, (char *)((lowLabel + 3) * 50 + (int)("0RESS")), 3, 0x3dcccccd);
        }
        for (columnLow = 0; columnLow < 2; columnLow++) {
            for (rowLow = 0; rowLow < 14; rowLow++) {
                curButton = 0;
                while (*(int *)((char *)bindingCells + columnLow * 168 + rowLow * 12 + 8) >> curButton) {
                    curButton++;
                }
                EncodeInputName((u8 *)nameLettersUsed, (s8 *)inputNames[*(int *)((char *)editedBindings + columnLow * 100 + curButton * 4)]);
                if (columnLow == bindingCursorColumn && (rowLow == bindingCursorRow && bindingState)) {
                    oneNameWidth = GetTextWidthLow((char *)nameLettersUsed);
                    boxPlace[0] = (*(int *)((char *)bindingCells + columnLow * 168 + rowLow * 12) >> 1) - 2;
                    boxPlace[1] = rowLow * 12 + 57;
                    boxSizeKept[0] = oneNameWidth + 3;
                    boxSizeKept[1] = 13;
                    DrawRaisedBoxLow((PsxShortVector *)boxPlace, 0x3dcccccd);
                }
                DrawMenuTextLow(*(int *)((char *)bindingCells + columnLow * 168 + rowLow * 12) >> 1, rowLow * 12 + 58, (char *)nameLettersUsed, 7, 0x3dcccccd);
            }
        }
        DrawMenuHandLow(bindingCursorColumn * 100 + 77, bindingCursorRow * 12 + 61, 0);
        switch (bindingState) {
        case 0:
            if (bindingFrames & 0x80) {
                DrawMenuTextLow(13, 7, "0RESS", 7, 0x3dcccccd);
            } else {
                DrawMenuTextLow(13, 7, "0RESS", 7, 0x3dcccccd);
            }
            break;
        case 1:
        case 2:
            DrawMenuTextLow(13, 7, ".OW", 7, 0x3dcccccd);
        }
    }
    switch (bindingState) {
    case 0:
        MoveMenuCursor((MenuCursor *)&bindingCursorColumn);
        if (AreButtonsPressed(32)) {
            PlaySoundEffect(1);
            bindingState = bindingCursorColumn ? 2 : 1;
            ClearKeyboardEvents();
            ReadInputDevices(0);
        } else {
            if (AreButtonsPressed(32)) {
                PlaySoundEffect(1);
                bindingState = bindingCursorColumn ? 2 : 1;
                ClearKeyboardEvents();
                ReadInputDevices(0);
            } else {
                if (AreButtonsPressed(64)) {
                    if (1) {
                        *isFinished = 1;
                        PlaySoundEffect(4);
                        ApplyBindingEdit();
                        ReadInputDevices(0);
                    } else {
                        PlaySoundEffect(3);
                    }
                }
            }
        }
        break;
    case 1:
    case 2:
        pressedCode = ReadBindingInput(bindingState);
        if (pressedCode) {
            curButton = 0;
            while (*(int *)((char *)bindingCells + bindingCursorColumn * 168 + bindingCursorRow * 12 + 8) >> curButton) {
                curButton++;
            }
            curButton--;
            for (otherRow = 0; otherRow < 14; otherRow++) {
                myOtherButton = 0;
                while (*(int *)((char *)bindingCells + otherRow * 12 + 8) >> myOtherButton) {
                    myOtherButton++;
                }
                myOtherButton--;
                if (*(int *)((char *)editedBindings + myOtherButton * 4 + 4) == pressedCode) {
                    *(int *)((char *)editedBindings + myOtherButton * 4 + 4) = *(int *)((char *)editedBindings + bindingCursorColumn * 100 + curButton * 4 + 4);
                }
                myOtherButton = 0;
                while (joystickBindingButtons[otherRow].buttonMask >> myOtherButton) {
                    myOtherButton++;
                }
                myOtherButton--;
                if (editedPadBindings[myOtherButton] == pressedCode) {
                    editedPadBindings[myOtherButton] = *(int *)((char *)editedBindings + bindingCursorColumn * 100 + curButton * 4 + 4);
                }
            }
            *(int *)((char *)editedBindings + bindingCursorColumn * 100 + curButton * 4 + 4) = pressedCode;
            ClearKeyboardEvents();
            ReadInputDevices(0);
            bindingState = 0;
            bindingsChanged = 1;
            PlaySoundEffect(2);
            bindingFrames = 0;
        }
    }
    bindingFrames++;
}

/* WHAT IT DOES: Makes the player's own assignment of keys and buttons the current one.
 * HOW: Copies 300 bytes.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C480B ff7 UseCustomButtons */
void UseCustomButtons(void)
{
    *(Block300 *)((char *)inputBindings + 4) = *(Block300 *)customBindings;
}

/* WHAT IT DOES: Writes the assignment of keys and buttons to ff7input.cfg.
 * HOW: First one byte with the button option, then the 300 bytes. When the file cannot be
 *      opened nothing happens.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C4825 ff7 SaveButtonFile */
void SaveButtonFile(void)
{
    u8 buttonMode;
    int gameFile;

    gameFile = 0;
    buttonMode = optionFlags >> 2 & 3;
    sprintf((int)menuFilePath, (int)"%sff7input.cfg", (int)installPath);
    gameFile = (int)OpenGameFile(3, menuFilePath);
    if (gameFile) {
        WriteGameFile(1, (int)&buttonMode, (WrittenGameFile *)gameFile);
        WriteGameFile(300, (int)&inputBindings[0].buttonCodes, (WrittenGameFile *)gameFile);
        CloseGameFile((void *)gameFile);
    }
}

/* WHAT IT DOES: Reads the assignment of keys and buttons from ff7input.cfg, or takes the
 *      standard one.
 * HOW: The file counts only when its first byte is 1. Either way a copy is kept as the player's
 *      own.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C48AC ff7 LoadButtonFile */
void LoadButtonFile(void)
{
    u8 buttonMode;
    int gameFile;

    gameFile = 0;
    sprintf((int)menuFilePath, (int)"%sff7input.cfg", (int)installPath);
    gameFile = (int)OpenGameFile(0, menuFilePath);
    if (gameFile) {
        ReadGameFile(1, (int)&buttonMode, (GameFile *)gameFile);
        if (buttonMode == 1) {
            ReadGameFile(300, (int)&inputBindings[0].buttonCodes, (GameFile *)gameFile);
            customButtonsLoaded = 1;
        } else {
            SetDefaultKeyBindings();
        }
        CloseGameFile((void *)gameFile);
    } else {
        SetDefaultKeyBindings();
    }
    *(Block300 *)customBindings = *(Block300 *)((char *)inputBindings + 4);
}

/* WHAT IT DOES: Sets the option for standard or own buttons from what the file said.
 * HOW: Two bits of the options.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C495B ff7 ApplyButtonMode */
void ApplyButtonMode(void)
{
    optionFlags &= 0xfff3;
    optionFlags |= customButtonsLoaded * 4;
}
