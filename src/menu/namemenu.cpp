#include "game.h"

/* WHAT IT DOES: Lets the player type a name on the keyboard.
 * HOW: Takes all waiting key events. The space bar adds a space and the back space key takes a
 *      letter away. For the other keys a table gives column and row on the page of letters;
 *      with shift the capital is three rows higher, and the keys for semicolon and equals sign
 *      have steps of their own, to colon and plus. The state of shift stays from the last event
 *      when the keyboard cannot be read, and is not set at first.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070E8D0 ff7 ReadNameKeys */
void ReadNameKeys(void)
{
    InputEvent *keyEvent;
    int rowShift;
    int columnMove;
    u8 *keyStates;
    u8 myShiftHeld;

    keyStates = ReadKeyboardState();
    columnMove = 0;
    rowShift = 0;
    do {
        keyEvent = ReadKeyboardEvent();
        if (keyEvent && (keyEvent->inputValue & 0x80 && keyEvent->inputCode < 59)) {
            if (keyStates) {
                myShiftHeld = keyStates[42] & 0x80 || keyStates[54] & 0x80;
            }
            if (keyLetterCells[keyEvent->inputCode].keyUse) {
                switch (keyEvent->inputCode) {
                case 57:
                    PlaySoundEffect(1);
                    AddNameLetter(0);
                    break;
                case 14:
                    PlaySoundEffect(4);
                    DeleteNameLetter();
                    break;
                default:
                    if (myShiftHeld && keyLetterCells[keyEvent->inputCode].keyUse & 2) {
                        switch (keyEvent->inputCode) {
                        case 39:
                            columnMove = -1;
                            rowShift = 0;
                            break;
                        case 13:
                            columnMove = 8;
                            rowShift = 2;
                            break;
                        default:
                            columnMove = 0;
                            rowShift = -3;
                        }
                        nameCursors[0].column = keyLetterCells[keyEvent->inputCode].column + columnMove;
                        nameCursors[0].row = keyLetterCells[keyEvent->inputCode].row + rowShift;
                        PlaySoundEffect(1);
                        AddNameLetter(GetPageLetter(letterPage, nameCursors[0].column, nameCursors[0].row));
                    } else if (keyLetterCells[keyEvent->inputCode].keyUse & 1 && !myShiftHeld) {
                        nameCursors[0].column = keyLetterCells[keyEvent->inputCode].column + columnMove;
                        nameCursors[0].row = keyLetterCells[keyEvent->inputCode].row + rowShift;
                        PlaySoundEffect(1);
                        AddNameLetter(GetPageLetter(letterPage, nameCursors[0].column, nameCursors[0].row));
                    }
                }
            }
        }
    } while (keyEvent);
}

/* WHAT IT DOES: Sets the start values of the screen that names a character.
 * HOW: Two cursors, one for ten columns and nine rows of letters and one for four choices. For
 *      Cait Sith and Vincent the record of the start of the game is put back first, as young
 *      Cloud and Sephiroth have used it. Numbers from 100 on are a chocobo, which gets the
 *      number 9. Then the portraits, the first name and the standard keys are set.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070EB0B ff7 OpenNameScreen */
void OpenNameScreen(void)
{
    nameCursorNumber = 0;
    letterPage = 2;
    nameCursors[0].column = 0;
    nameCursors[0].row = 0;
    nameCursors[0].firstColumn = 0;
    nameCursors[0].firstRow = 0;
    nameCursors[0].visibleColumns = 10;
    nameCursors[0].visibleRows = 9;
    nameCursors[0].totalColumns = 10;
    nameCursors[0].totalRows = 9;
    nameCursors[0].columnWrap = 0;
    nameCursors[0].rowWrap = 0;
    nameCursors[0].columnStep = 0;
    nameCursors[0].rowStep = 0;
    nameCursors[0].scrollState = 0;
    nameCursors[0].turnsPages = 0;
    nameChoiceColumn = 0;
    nameChoiceRow = 0;
    nameChoiceFirstColumn = 0;
    nameChoiceFirstRow = 0;
    nameChoiceVisibleColumns = 1;
    nameChoiceVisibleRows = 4;
    nameChoiceTotalColumns = 1;
    nameChoiceTotalRows = 4;
    nameChoiceColumnWrap = 0;
    nameChoiceRowWrap = 1;
    nameChoiceColumnStep = 0;
    nameChoiceRowStep = 0;
    nameChoiceScrollState = 0;
    nameChoiceTurnsPages = 0;
    if (namedCharacter == 6) {
        ResetSharedRecord(6);
    }
    if (namedCharacter == 7) {
        ResetSharedRecord(7);
    }
    if (namedCharacter >= 100) {
        namedCharacter = 9;
        LoadCharacterPortraits(1);
    } else {
        LoadCharacterPortraits(0);
    }
    SetDefaultName();
    ClearKeyboardEvents();
    UseStandardKeys();
}

/* WHAT IT DOES: Puts back the record a character has at the start of the game.
 * HOW: Copies 132 bytes.
 * Entry: number of the record.
 * Exit: nothing. */
/* @implements 0x0070EC9A ff7 ResetSharedRecord */
void ResetSharedRecord(int record)
{
    int startRecords;

    startRecords = (int)startCharacterRecords;
    *(Block132 *)((char *)characterRecords + record * 132) = *(Block132 *)((char *)startRecords + record * 132);
}

/* WHAT IT DOES: Puts the first name of the character in the line that is typed.
 * HOW: Copies the letters up to 255 and counts them; the count is held at 8.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070ECD1 ff7 SetDefaultName */
void SetDefaultName(void)
{
    int letter;

    letter = 0;
    for (typedNameLength = letter; letter < 15; letter++, typedNameLength++) {
        typedName[letter] = *(u8 *)((char *)defaultNames + namedCharacter * 12 + letter);
        if (*(u8 *)((char *)defaultNames + namedCharacter * 12 + letter) == 255) {
            typedNameSecond[letter] = 255;
            if (letter > 8) {
                typedNameLength = 8;
            }
            break;
        }
    }
}

/* WHAT IT DOES: Gives the letter at a place on one of the three pages.
 * HOW: Pages 0 and 1 have Japanese letters, page 2 the Latin ones. Ten letters are in a row.
 * Entry: page, column, row.
 * Exit: the letter; not set for any other page. */
/* @implements 0x0070ED5A ff7 GetPageLetter */
int GetPageLetter(int page, int column, int row)
{
    int letter;

    switch (page) {
    case 0:
        letter = *(u8 *)((char *)kanaLetterPageOne + column + row * 10);
        break;
    case 1:
        letter = *(u8 *)((char *)kanaLetterPageTwo + column + row * 10);
        break;
    case 2:
        letter = *(u8 *)((char *)latinLetterPage + column + row * 10);
    }
    return letter;
}

/* WHAT IT DOES: Adds a letter to the name that is typed.
 * HOW: A character has room for nine letters, a chocobo for six. At the last place a new letter
 *      replaces the one there.
 * Entry: the letter.
 * Exit: nothing. */
/* @implements 0x0070EDC4 ff7 AddNameLetter */
void AddNameLetter(u8 letter)
{
    if (namedCharacter != 9) {
        if (typedNameLength != 8) {
            typedName[typedNameLength] = letter;
            typedNameLength++;
            typedName[typedNameLength] = 255;
        } else {
            typedName[typedNameLength] = letter;
            typedNameSecond[typedNameLength] = 255;
        }
    } else if (typedNameLength != 5) {
        typedName[typedNameLength] = letter;
        typedNameLength++;
        typedName[typedNameLength] = 255;
    } else {
        typedName[typedNameLength] = letter;
        typedNameSecond[typedNameLength] = 255;
    }
}

/* WHAT IT DOES: Takes the last letter off the name that is typed.
 * HOW: At the last place it clears that letter first and only then goes back a place.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070EE83 ff7 DeleteNameLetter */
void DeleteNameLetter(void)
{
    if (!typedNameLength) {
    } else if (namedCharacter != 9) {
        if (typedNameLength != 8) {
            typedNameLength--;
            typedName[typedNameLength] = 255;
        } else if (typedName[typedNameLength] == 255) {
            typedNameLength--;
            typedName[typedNameLength] = 255;
        } else {
            typedName[typedNameLength] = 255;
        }
    } else if (typedNameLength != 5) {
        typedNameLength--;
        typedName[typedNameLength] = 255;
    } else if (typedName[typedNameLength] == 255) {
        typedNameLength--;
        typedName[typedNameLength] = 255;
    } else {
        typedName[typedNameLength] = 255;
    }
}

/* WHAT IT DOES: Draws the screen where a name is typed in and handles its input, for one frame.
 * HOW: Fades in and out, moves the cursor over the letters or over the four choices beside
 *      them, and draws both for the 640 by 480 or the 320 by 240 screen. The choices are a
 *      space, taking a letter away, the end, and the first name again; the start button goes to
 *      the end. The choice that ends it copies the name to the character's record, or to that
 *      of the chocobo for number 9, and does so only when there is a letter. The name of Cloud
 *      also goes to the record young Cloud uses.
 * Entry: frame counter, for the blinking.
 * Exit: nothing; the state becomes -1 when the screen has faded out. */
/* @implements 0x0070EF7E ff7 StepNameScreen */
void StepNameScreen(int frame)
{
    int theRow;
    int column;
    int window[2];

    if (!nameScreenState) {
        if (!StepScreenFade(-10)) {
            nameScreenState = 1;
        }
    } else {
        if (nameScreenState == 2 && StepScreenFade(10) == 255) {
            nameScreenState = -1;
        }
    }
    if (isLowResolution != 1) {
        if (nameScreenState == 1) {
            column = nameCursors[nameCursorNumber].column;
            MoveMenuCursor((MenuCursor *)(nameCursorNumber * 56 + (int)&nameCursors[0].column));
            if (readsNameKeys) {
                ReadNameKeys();
            }
            if (IsMenuButtonRepeated(4)) {
                PlaySoundEffect(1);
            } else {
                if (IsMenuButtonRepeated(8)) {
                    PlaySoundEffect(1);
                }
            }
            if (letterPage == 2 && nameCursors[0].row > 6) {
                nameCursors[0].row = 6;
            }
            switch (nameCursorNumber) {
            case 0:
                DrawMenuHand(nameCursors[nameCursorNumber].column * 33 + 33, nameCursors[nameCursorNumber].row * 34 + 214, 0x3dcccccd);
                if (IsMenuInputRepeated(0x2000, 4) && (column == nameCursors[nameCursorNumber].column && !IsMenuInputHeld(0x5000, 3))) {
                    PlaySoundEffect(1);
                    nameCursorNumber = 1;
                } else {
                    if (IsMenuButtonRepeated(32)) {
                        PlaySoundEffect(1);
                        AddNameLetter(GetPageLetter(letterPage, nameCursors[0].column, nameCursors[0].row));
                    } else {
                        if (IsMenuButtonRepeated(64)) {
                            PlaySoundEffect(4);
                            DeleteNameLetter();
                        }
                    }
                }
                break;
            case 1:
                DrawMenuHand(460, nameCursors[nameCursorNumber].row * 34 + 332, 0x3dced917);
                if (IsMenuInputRepeated(0x8000, 8) && column == nameCursors[nameCursorNumber].column) {
                    PlaySoundEffect(1);
                    nameCursorNumber = 0;
                }
                if (IsMenuButtonRepeated(32)) {
                    PlaySoundEffect(1);
                    switch ((u32)nameCursors[nameCursorNumber].row) {
                    case 0:
                        AddNameLetter(0);
                        break;
                    case 1:
                        DeleteNameLetter();
                        break;
                    case 2:
                        if (typedNameLength) {
                            if (namedCharacter != 9) {
                                for (column = 0; column < 9; column++) {
                                    *(u8 *)((char *)characterRecords + namedCharacter * 132 + column + 16) = typedName[column];
                                    if (!namedCharacter) {
                                        caitSithRecordName[column] = typedName[column];
                                    }
                                }
                                *(u8 *)((char *)characterRecords + namedCharacter * 132 + column + 16) = 255;
                            } else {
                                for (column = 0; column < 6; column++) {
                                    chocoboName[column] = typedName[column];
                                }
                                chocoboName[column] = 255;
                            }
                            nameScreenState = 2;
                            SetMenuFrameSkip(0);
                        }
                        break;
                    case 3:
                        SetDefaultName();
                    }
                }
            }
            if (IsMenuButtonRepeated(0x800)) {
                nameCursorNumber = 1;
                nameCursors[nameCursorNumber].row = 2;
                PlaySoundEffect(1);
            }
        }
        for (theRow = 0; theRow < 9; theRow++) {
            for (column = 0; column < 10; column++) {
                switch (letterPage) {
                case 0:
                    break;
                case 2:
                    if (theRow < 7) {
                        DrawMenuLetter(column * 33 + 80, theRow * 34 + 210, 7, *(u8 *)((char *)latinLetterPage + column + theRow * 10), 0x3dced917);
                    }
                }
            }
        }
        for (theRow = 0; theRow < 4; theRow++) {
            DrawMenuText(507, theRow * 34 + 330, (char *)((int)nameChoiceTexts + theRow * 8), 7, 0x3dcccccd);
        }
        if (namedCharacter != 9) {
            for (column = 0; column < 9; column++) {
                if (column == typedNameLength) {
                    DrawNameUnderline(column * 22 + 167, column * 22 + 185, 141, frame & 4 ? 0xa0ffff00 : 0xa0808000);
                } else {
                    DrawNameUnderline(column * 22 + 167, column * 22 + 185, 141, -0x5f000001);
                }
            }
        } else {
            for (column = 0; column < 6; column++) {
                if (column == typedNameLength) {
                    DrawNameUnderline(column * 22 + 167, column * 22 + 185, 141, frame & 4 ? 0xa0ffff00 : 0xa0808000);
                } else {
                    DrawNameUnderline(column * 22 + 167, column * 22 + 185, 141, -0x5f000001);
                }
            }
        }
        for (column = 0; column < 9; column++) {
            if (typedName[column] == 255) {
                break;
            }
            DrawMenuLetter(column * 22 + 167, 111, 7, typedName[column], 0x3dcccccd);
        }
        DrawMenuText(53, 30, (char *)GetKernelText(8, 10, 8), 7, 0x3dced917);
        DrawCharacterPortrait(37, 77, 80, 96, namedCharacter, 0x3dced917);
        SetMenuRect((MenuRects *)window, 0, 0, 640, 67);
        DrawMenuWindow((MenuRects *)window, 0.101f);
        SetMenuRect((MenuRects *)window, 0, 67, 640, 120);
        DrawMenuWindow((MenuRects *)window, 0.2f);
        SetMenuRect((MenuRects *)window, 0, 187, 473, 293);
        DrawMenuWindow((MenuRects *)window, 0.2f);
        SetMenuRect((MenuRects *)window, 467, 187, 173, 293);
        DrawMenuWindow((MenuRects *)window, 0.3f);
    } else {
        if (nameScreenState == 1) {
            column = nameCursors[nameCursorNumber].column;
            MoveMenuCursor((MenuCursor *)(nameCursorNumber * 56 + (int)&nameCursors[0].column));
            if (readsNameKeys) {
                ReadNameKeys();
            }
            if (IsMenuButtonRepeated(4)) {
                PlaySoundEffect(1);
            } else {
                if (IsMenuButtonRepeated(8)) {
                    PlaySoundEffect(1);
                }
            }
            if (letterPage == 2 && nameCursors[0].row > 6) {
                nameCursors[0].row = 6;
            }
            switch (nameCursorNumber) {
            case 0:
                DrawMenuHandLow(nameCursors[nameCursorNumber].column * 17 + 17, nameCursors[nameCursorNumber].row * 17 + 107, 0x3dcccccd);
                if (IsMenuInputRepeated(0x2000, 4) && (column == nameCursors[nameCursorNumber].column && !IsMenuInputHeld(0x5000, 3))) {
                    PlaySoundEffect(1);
                    nameCursorNumber = 1;
                } else {
                    if (IsMenuButtonRepeated(32)) {
                        PlaySoundEffect(1);
                        AddNameLetter(GetPageLetter(letterPage, nameCursors[0].column, nameCursors[0].row));
                    } else {
                        if (IsMenuButtonRepeated(64)) {
                            PlaySoundEffect(4);
                            DeleteNameLetter();
                        }
                    }
                }
                break;
            case 1:
                DrawMenuHandLow(230, nameCursors[nameCursorNumber].row * 17 + 166, 0x3dced917);
                if (IsMenuInputRepeated(0x8000, 8) && column == nameCursors[nameCursorNumber].column) {
                    PlaySoundEffect(1);
                    nameCursorNumber = 0;
                }
                if (IsMenuButtonRepeated(32)) {
                    PlaySoundEffect(1);
                    switch ((u32)nameCursors[nameCursorNumber].row) {
                    case 0:
                        AddNameLetter(0);
                        break;
                    case 1:
                        DeleteNameLetter();
                        break;
                    case 2:
                        if (typedNameLength) {
                            if (namedCharacter != 9) {
                                for (column = 0; column < 9; column++) {
                                    *(u8 *)((char *)characterRecords + namedCharacter * 132 + column + 16) = typedName[column];
                                    if (!namedCharacter) {
                                        caitSithRecordName[column] = typedName[column];
                                    }
                                }
                                *(u8 *)((char *)characterRecords + namedCharacter * 132 + column + 16) = 255;
                            } else {
                                for (column = 0; column < 6; column++) {
                                    chocoboName[column] = typedName[column];
                                }
                                chocoboName[column] = 255;
                            }
                            nameScreenState = 2;
                            SetMenuFrameSkip(0);
                        }
                        break;
                    case 3:
                        SetDefaultName();
                    }
                }
            }
            if (IsMenuButtonRepeated(0x800)) {
                nameCursorNumber = 1;
                nameCursors[nameCursorNumber].row = 2;
                PlaySoundEffect(1);
            }
        }
        for (theRow = 0; theRow < 9; theRow++) {
            for (column = 0; column < 10; column++) {
                switch (letterPage) {
                case 0:
                    break;
                case 2:
                    if (theRow < 7) {
                        DrawMenuLetterLow(column * 17 + 40, theRow * 17 + 105, 7, *(u8 *)((char *)latinLetterPage + column + theRow * 10), 0x3dced917);
                    }
                }
            }
        }
        for (theRow = 0; theRow < 4; theRow++) {
            DrawMenuTextLow(254, theRow * 17 + 165, (char *)((int)nameChoiceTexts + theRow * 8), 7, 0x3dcccccd);
        }
        if (namedCharacter != 9) {
            for (column = 0; column < 9; column++) {
                if (column == typedNameLength) {
                    DrawNameUnderlineLow(column * 11 + 84, column * 11 + 93, 71, frame & 4 ? 0xa0ffff00 : 0xa0808000);
                } else {
                    DrawNameUnderlineLow(column * 11 + 84, column * 11 + 93, 71, -0x5f000001);
                }
            }
        } else {
            for (column = 0; column < 6; column++) {
                if (column == typedNameLength) {
                    DrawNameUnderlineLow(column * 11 + 84, column * 11 + 93, 71, frame & 4 ? 0xa0ffff00 : 0xa0808000);
                } else {
                    DrawNameUnderlineLow(column * 11 + 84, column * 11 + 93, 71, -0x5f000001);
                }
            }
        }
        for (column = 0; column < 9; column++) {
            if (typedName[column] == 255) {
                break;
            }
            DrawMenuLetterLow(column * 11 + 84, 56, 7, typedName[column], 0x3dcccccd);
        }
        DrawMenuTextLow(27, 15, (char *)GetKernelText(8, 10, 8), 7, 0x3dced917);
        DrawCharacterPortraitLow(19, 39, 40, 48, namedCharacter, 0x3dced917);
        SetMenuRect((MenuRects *)window, 0, 0, 320, 34);
        DrawMenuWindowLow((MenuRects *)window, 0.101f);
        SetMenuRect((MenuRects *)window, 0, 34, 320, 60);
        DrawMenuWindowLow((MenuRects *)window, 0.2f);
        SetMenuRect((MenuRects *)window, 0, 92, 236, 147);
        DrawMenuWindowLow((MenuRects *)window, 0.2f);
        SetMenuRect((MenuRects *)window, 233, 92, 87, 147);
        DrawMenuWindowLow((MenuRects *)window, 0.3f);
    }
}

/* WHAT IT DOES: Makes a character who just got a name ready to join, and puts the keys back.
 * HOW: All but Cloud and the chocobo are brought to the level of the party and get all their
 *      hit points and magic points.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070FD3B ff7 FinishNaming */
void FinishNaming(void)
{
    if (namedCharacter != 9 && namedCharacter) {
        LevelUpToParty(&characterRecords[characterRecordNumbers[namedCharacter]]);
        characterRecords[namedCharacter].hp = characterRecords[namedCharacter].baseHp;
        characterRecords[namedCharacter].mp = characterRecords[namedCharacter].baseMp;
    }
    RestorePlayerKeys();
}

/* WHAT IT DOES: Runs the screen that names a character for one frame.
 * HOW: The first call sets the start values. When the screen has faded out, the character is
 *      made ready and the menu is finished.
 * Entry: number of the character, 100 or more for a chocobo.
 * Exit: nothing. */
/* @implements 0x0070FDC2 ff7 RunNameMenu */
void RunNameMenu(int character)
{
    if (!nameScreenOpen) {
        namedCharacter = character;
        nameScreenState = 0;
        nameScreenFrames = nameScreenState;
        OpenNameScreen();
        readsNameKeys = 0;
        SetInputRepeat(200, 50);
        separateScreenOpen = 1;
        nameScreenOpen = separateScreenOpen;
    }
    if (nameScreenState != -1 && nameScreenOpen == 1) {
        StepNameScreen(nameScreenFrames);
        if (nameScreenState == -1) {
            separateScreenOpen = 0;
            nameScreenOpen = separateScreenOpen;
        }
        readsNameKeys ^= 1;
        nameScreenFrames++;
    }
    if (nameScreenOpen != 1 && nameScreenState == -1) {
        FinishNaming();
        menuIsFinished = 1;
    }
}

/* WHAT IT DOES: Keeps the assignment of keys and buttons aside and takes the standard one while
 *      a name is typed.
 * HOW: Copies 300 bytes.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070FE9E ff7 UseStandardKeys */
void UseStandardKeys(void)
{
    *(Block300 *)bindingsBeforeName = *(Block300 *)((char *)inputBindings + 4);
    SetDefaultKeyBindings();
}

/* WHAT IT DOES: Puts back the assignment of keys and buttons after a name was typed.
 * HOW: Copies 300 bytes.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070FEBD ff7 RestorePlayerKeys */
void RestorePlayerKeys(void)
{
    *(Block300 *)((char *)inputBindings + 4) = *(Block300 *)bindingsBeforeName;
}
