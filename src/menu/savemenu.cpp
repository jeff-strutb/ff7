#include "game.h"

/* WHAT IT DOES: Loads the portraits of the party again when the save screen goes back to the
 *      main menu.
 * HOW: Leaves out empty places.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F4CE0 ff7 ReloadPortraitsAfterSave */
void ReloadPortraitsAfterSave(void)
{
    int theCharacter;
    int member;

    for (member = 0; member < 3; member++) {
        theCharacter = partyMembers[member];
        if (theCharacter == 255) {
            continue;
        }
        LoadPartyPortrait(theCharacter, member);
    }
}

/* WHAT IT DOES: Saves the game in one place of a save file.
 * HOW: Fills the preview, works out the checksum and copies the game to its place among the
 *      fifteen in memory. Then the whole file is written: a mark of four bytes, one byte with
 *      the place of the cursor, the bits of the used places, and all fifteen games. A new file
 *      is created, one that exists is opened for writing.
 * Entry: the place in the lower four bits, the number of the file above them.
 * Exit: 0 when it was written, 1 when the file could not be opened. */
/* @implements 0x006F4D2D ff7 WriteSaveFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
s16 WriteSaveFile(int packedPlaceArg)
{
    int thisUsedPlaces;
    int openMode;
    int curFile;
    int saveFile;
    u8 cursorByte;
    int ownFileMark;

    curFile = 0;
    saveFile = (packedPlaceArg & 0xf0) >> 4;
    packedPlaceArg &= 0xf;
    cursorByte = savePlaceFirstRow * 16 | savePlaceRow;
    FillSavePreview();
    isBattlePaused = 1;
    savedGame = ComputeSaveChecksum(0x10f0, &previewLevel);
    memcpy((void *)(saveFileData + packedPlaceArg * 0x10f4), (const void *)&savedGame, 0x10f4);
    CopySavePreview(0, packedPlaceArg);
    isBattlePaused = 0;
    ownFileMark = 0x6277371;
    openMode = IsSaveFileNew(saveFile) ? 3 : 2;
    sprintf((int)menuFilePath, (int)"%ssave/save%02d.ff7", (int)installPath, saveFile);
    curFile = (int)OpenGameFile(openMode, menuFilePath);
    if (curFile) {
        usedSavePlaces |= 1 << packedPlaceArg;
        thisUsedPlaces = usedSavePlaces;
        WriteGameFile(4, (int)&ownFileMark, (WrittenGameFile *)curFile);
        WriteGameFile(1, (int)&cursorByte, (WrittenGameFile *)curFile);
        WriteGameFile(4, (int)&thisUsedPlaces, (WrittenGameFile *)curFile);
        WriteGameFile(0xfe4c, saveFileData, (WrittenGameFile *)curFile);
        CloseGameFile((void *)curFile);
        saveFileStates[saveFile].state = 1;
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Sets the start values of the save screen.
 * HOW: A cursor of five columns and two rows over the ten files, the rectangles for the screen
 *      size, the portraits of all characters and the state of the files.
 * Entry: 1 when the field opened the screen, 0 for the main menu.
 * Exit: nothing. */
/* @implements 0x006F4EB6 ff7 OpenSaveScreen */
void OpenSaveScreen(int fromField)
{
    saveHintWait = 240;
    saveFromField = fromField;
    saveScreenStep = 0;
    InitMenuCursor((MenuCursor *)&saveFileColumn, 0, 0, 5, 2, 0, 0, 5, 2, 0, 0, 0, 1, 0, 0);
    if (isLowResolution != 1) {
        saveListRects = (int)savePlaceRects;
    } else {
        saveListRects = (int)savePlaceRectsLow;
    }
    SelectSavePreviewLayout();
    if (saveFromField) {
        LoadCharacterPortraits(0);
    } else {
        LoadCharacterPortraits(2);
    }
    FindSaveFiles(1);
    separateScreenOpen = 1;
}

/* WHAT IT DOES: Frees what the save screen has loaded.
 * HOW: The nine portraits and the memory of the save file.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F4F57 ff7 CloseSaveScreen */
void CloseSaveScreen(void)
{
    FreeCharacterPortraits();
    FreeSaveFileData();
    separateScreenOpen = 0;
}

/* WHAT IT DOES: Runs the save screen for one frame: picture and input.
 * HOW: A step number says what goes on. Step 0 shows the ten files, those that do not exist in
 *      grey, and reads the one that is chosen. Step 2 checks one place in each frame and shows
 *      a gauge, step 3 waits a moment. Step 1 shows the places, three at a time, with their
 *      previews or the word for an empty place, in a limited part of the screen; step 7 asks
 *      yes or no over it, step 4 shows that it saves and then writes the file. The list goes
 *      back to step 0 when the first or the second save file does not exist, whichever was
 *      chosen. For the field the screen fades itself, else the change of the main menu is used.
 *      The picture is drawn for the 640 by 480 or the 320 by 240 screen.
 * Entry: frame counter, for the blinking.
 * Exit: nothing. */
/* @implements 0x006F4F70 ff7 StepSaveScreen */
void StepSaveScreen(int frame)
{
    int thisLineTop;
    int stepDoneNow;
    int theShownRows;
    int oneOldStep;
    int gaugeColour;
    int nameX;
    int theTextWidth;
    int placeRow;
    int myFileNumber;
    int box[2];
    int readResult;

    if (isLowResolution != 1) {
        if (!saveFromField) {
            DrawMenuTitle(menuTitleNumber);
        } else if (!saveScreenFade) {
            if (!StepScreenFade(-15)) {
                saveScreenFade = 1;
            }
        } else {
            if (saveScreenFade == 2 && StepScreenFade(15) == 255) {
                saveScreenFade = -1;
            }
        }
        stepDoneNow = 0;
        if ((!GetMenuTransition() || (saveFromField && saveScreenFade == 1)) && (!IsMenuMessageOpen() && saveHintWait)) {
            saveHintWait--;
        }
        MarkMenuPart(128);
        switch (saveScreenStep) {
        case 0:
            DrawMenuHand(saveFileBoxLeft + saveFileColumn * 91 + (-25), saveFileBoxTop + saveFileRow * 26 + 13, 0x3e4ccccd);
            DrawMenuText(10, 13, "3ELECT", 7, 0x3e4ccccd);
            thisLineTop = 0;
            nameX = thisLineTop;
            for (myFileNumber = 0; myFileNumber < 10; myFileNumber++) {
                DrawMenuText(saveFileBoxLeft + nameX + 20, saveFileBoxTop + thisLineTop + 11, (char *)(myFileNumber * 12 + (int)("3AVE")), saveFileStates[myFileNumber].state - 1 ? 0 : 7, 0x3e570a3d);
                nameX = nameX + GetTextWidth((char *)(myFileNumber * 12 + (int)("3AVE"))) + 17;
                if (myFileNumber == 4) {
                    nameX = 0;
                    thisLineTop = 26;
                }
            }
            DrawMenuWindow((MenuRects *)&saveFileBoxLeft, 0.211f);
            break;
        case 7:
            DrawMenuHand(saveQuestionLeft + 35, saveQuestionTop + saveAnswerRow * 26 + 45, 0);
            DrawMenuText(saveQuestionLeft + 17, saveQuestionTop + 13, "!RE", 7, 0x3dcccccd);
            DrawMenuText(saveQuestionLeft + 80, saveQuestionTop + 41, saveYesText, 7, 0x3dcccccd);
            DrawMenuText(saveQuestionLeft + 80, saveQuestionTop + 66, saveNoText, 7, 0x3dcccccd);
            DrawMenuWindow((MenuRects *)&saveQuestionLeft, 0.1f);
        case 1:
            if (!saveFileStates[0].state || !secondSaveFileState) {
                saveScreenStep = 0;
                break;
            }
            BeginMenuClip(0, 51, 640, 411);
            if (saveScreenStep == 7) {
                if (frame & 2) {
                    DrawMenuHand(8, savePlaceRow * 137 + 120, 0);
                }
            } else {
                DrawMenuHand(8, savePlaceRow * 137 + 120, 0);
            }
            theShownRows = (savePlaceScrolls != 0) + 3;
            for (placeRow = 0; placeRow < theShownRows; placeRow++) {
                if (usedSavePlaces & 1 << placeRow + savePlaceFirstRow) {
                    SaveWindowColours();
                    DrawSavePreview(0, placeRow * 137 + savePlaceStep * 17 + 51, placeRow + savePlaceFirstRow);
                    RestoreWindowColours();
                } else {
                    DrawMenuText(83, placeRow * 137 + savePlaceStep * 17 + 106, emptySaveText, 6, 0x3ecccccd);
                    CopyMenuRect((MenuRects *)box, (PsxShortVector *)(saveListRects + 16));
                    MoveMenuRect((MenuRects *)box, 0, placeRow * 137 + savePlaceStep * 17 + 51);
                    DrawMenuWindow((MenuRects *)box, 0.4f);
                }
            }
            MarkMenuPart(128);
            FlushCharacterPortraits();
            EndMenuClip();
            DrawMenuText(10, 13, "3ELECT", 7, 0);
            DrawMenuText(343, 13, saveGameLabel, 6, 0);
            DrawMenuText(GetTextWidth(saveGameLabel) + 347, 13, (char *)((savePlaceRow + savePlaceFirstRow + 13) * 36 + (int)saveScreenTexts), 7, 0);
            SetMenuRect((MenuRects *)box, 333, 0, 144, 51);
            DrawMenuWindow((MenuRects *)box, 0.0f);
            break;
        case 2:
        case 3:
            if (saveScreenStep == 2) {
                gaugeColour = -0x7fbfdf60;
            } else {
                gaugeColour = -0x7f1f8000;
            }
            DrawMenuText(10, 13, "#HECKING", 7, 0x3dcccccd);
            if (!saveReadStarts) {
                DrawShadedBar(203, 255, (savePlacesRead + 1) * 13, 17, gaugeColour, 0x3dcccccd);
            }
            SetMenuRect((MenuRects *)box, 187, 240, 233, 51);
            DrawMenuWindow((MenuRects *)box, 0.101f);
            break;
        case 4:
            theTextWidth = GetTextWidth(savingText);
            DrawMenuText(320 - (theTextWidth + 27) / 2 + 13, 253, savingText, 7, 0x3dcccccd);
            SetMenuRect((MenuRects *)box, 320 - (theTextWidth + 27) / 2, 240, theTextWidth + 16, 51);
            DrawMenuWindow((MenuRects *)box, 0.101f);
        }
        if (saveFromField) {
            DrawMenuText(503, 13, saveTitleText, 7, 0);
            DrawMenuWindow((MenuRects *)saveTitleWindow, 0.1f);
        }
        SetMenuRect((MenuRects *)box, 0, 0, 640, 51);
        DrawMenuWindow((MenuRects *)box, 0.2f);
    } else {
        if (!saveFromField) {
            DrawMenuTitleLow(menuTitleNumber);
        } else if (!saveScreenFade) {
            if (!StepScreenFade(-15)) {
                saveScreenFade = 1;
            }
        } else {
            if (saveScreenFade == 2 && StepScreenFade(15) == 255) {
                saveScreenFade = -1;
            }
        }
        stepDoneNow = 0;
        if ((!GetMenuTransition() || (saveFromField && saveScreenFade == 1)) && (!IsMenuMessageOpen() && saveHintWait)) {
            saveHintWait--;
        }
        MarkMenuPart(128);
        switch (saveScreenStep) {
        case 0:
            DrawMenuHandLow(saveFileBoxLeftLow + saveFileColumn * 43 + (-13), saveFileBoxTopLow + saveFileRow * 13 + 7, 0x3e4ccccd);
            DrawMenuTextLow(10, 7, "3ELECT", 7, 0x3e4ccccd);
            thisLineTop = 0;
            nameX = thisLineTop;
            for (myFileNumber = 0; myFileNumber < 10; myFileNumber++) {
                DrawMenuTextLow(saveFileBoxLeftLow + nameX + 10, saveFileBoxTopLow + thisLineTop + 6, (char *)(myFileNumber * 12 + (int)("3AVE")), saveFileStates[myFileNumber].state - 1 ? 0 : 7, 0x3e570a3d);
                nameX = nameX + GetTextWidthLow((char *)(myFileNumber * 12 + (int)("3AVE"))) + 9;
                if (myFileNumber == 4) {
                    nameX = 0;
                    thisLineTop = 13;
                }
            }
            DrawMenuWindowLow((MenuRects *)&saveFileBoxLeftLow, 0.211f);
            break;
        case 7:
            DrawMenuHandLow(saveQuestionLeftLow + 18, saveQuestionTopLow + saveAnswerRow * 13 + 23, 0);
            DrawMenuTextLow(saveQuestionLeftLow + 9, saveQuestionTopLow + 7, "!RE", 7, 0x3dcccccd);
            DrawMenuTextLow(saveQuestionLeftLow + 40, saveQuestionTopLow + 21, saveYesText, 7, 0x3dcccccd);
            DrawMenuTextLow(saveQuestionLeftLow + 40, saveQuestionTopLow + 33, saveNoText, 7, 0x3dcccccd);
            DrawMenuWindowLow((MenuRects *)&saveQuestionLeftLow, 0.1f);
        case 1:
            if (!saveFileStates[0].state || !secondSaveFileState) {
                saveScreenStep = 0;
                break;
            }
            BeginMenuClipLow(0, 26, 320, 206);
            if (saveScreenStep == 7) {
                if (frame & 2) {
                    DrawMenuHandLow(4, savePlaceRow * 69 + 60, 0);
                }
            } else {
                DrawMenuHandLow(4, savePlaceRow * 69 + 60, 0);
            }
            theShownRows = (savePlaceScrolls != 0) + 3;
            for (placeRow = 0; placeRow < theShownRows; placeRow++) {
                if (usedSavePlaces & 1 << placeRow + savePlaceFirstRow) {
                    SaveWindowColours();
                    DrawSavePreviewLow(0, placeRow * 69 + savePlaceStep * 8 + 26, placeRow + savePlaceFirstRow);
                    RestoreWindowColours();
                } else {
                    DrawMenuTextLow(42, placeRow * 69 + savePlaceStep * 8 + 47, emptySaveText, 6, 0x3ecccccd);
                    CopyMenuRect((MenuRects *)box, (PsxShortVector *)(saveListRects + 16));
                    MoveMenuRect((MenuRects *)box, 0, placeRow * 69 + savePlaceStep * 8 + 26);
                    DrawMenuWindowLow((MenuRects *)box, 0.4f);
                }
            }
            MarkMenuPart(128);
            FlushCharacterPortraits();
            EndMenuClipLow();
            DrawMenuTextLow(5, 7, "3ELECT", 7, 0);
            DrawMenuTextLow(184, 7, saveGameLabel, 6, 0);
            DrawMenuTextLow(GetTextWidthLow(saveGameLabel) + 186, 7, (char *)((savePlaceRow + savePlaceFirstRow + 13) * 36 + (int)saveScreenTexts), 7, 0);
            SetMenuRect((MenuRects *)box, 179, 0, 67, 26);
            DrawMenuWindowLow((MenuRects *)box, 0.0f);
            break;
        case 2:
        case 3:
            if (saveScreenStep == 2) {
                gaugeColour = -0x7fbfdf60;
            } else {
                gaugeColour = -0x7f1f8000;
            }
            DrawMenuTextLow(5, 7, "#HECKING", 7, 0x3dcccccd);
            if (!saveReadStarts) {
                DrawShadedBarLow(102, 128, (savePlacesRead + 1) * 7, 9, gaugeColour, 0x3dcccccd);
            }
            SetMenuRect((MenuRects *)box, 94, 120, 117, 26);
            DrawMenuWindowLow((MenuRects *)box, 0.101f);
            break;
        case 4:
            theTextWidth = GetTextWidthLow(savingText);
            DrawMenuTextLow(160 - (theTextWidth + 14) / 2 + 7, 127, savingText, 7, 0x3dcccccd);
            SetMenuRect((MenuRects *)box, 160 - (theTextWidth + 14) / 2, 120, theTextWidth + 8, 26);
            DrawMenuWindowLow((MenuRects *)box, 0.101f);
        }
        if (saveFromField) {
            MarkMenuPart(128);
            DrawMenuTextLow(260, 7, saveTitleText, 7, 0);
            DrawMenuWindowLow((MenuRects *)saveTitleWindowLow, 0.1f);
        }
        SetMenuRect((MenuRects *)box, 0, 0, 320, 26);
        DrawMenuWindowLow((MenuRects *)box, 0.2f);
    }
    if (((!saveFromField && !GetMenuTransition()) || (saveFromField && saveScreenFade == 1)) && !IsMenuMessageOpen()) {
        switch (saveScreenStep) {
        case 0:
            if (AreButtonsPressed(32)) {
                if (saveFileStates[saveFileRow * 5 + saveFileColumn].state) {
                    PlaySoundEffect(1);
                    savePlacesRead = 0;
                    saveUnusedCount = savePlacesRead;
                    readResult = ReadSaveFile(1, saveFileRow * 5 + saveFileColumn);
                    if (readResult == 1) {
                        saveScreenStep = 2;
                        saveReadStarts = 1;
                        saveStepWait = 60;
                        InitMenuCursor((MenuCursor *)savePlaceCursor, 0, 0, 1, 3, 0, 0, 1, 15, 0, 0, 0, 0, 0, 1);
                    } else {
                        PlaySoundEffect(3);
                        switch (readResult) {
                        case 4:
                            OpenMenuMessage("#AN", 7);
                            break;
                        case 8:
                            OpenMenuMessage(")NVALID", 7);
                        }
                    }
                } else {
                    PlaySoundEffect(3);
                    if (!saveHintWait) {
                        OpenMenuMessage(".O", 7);
                    } else {
                        OpenMenuMessage(".O", 7);
                    }
                }
                stepDoneNow = 1;
            } else {
                MoveMenuCursor((MenuCursor *)&saveFileColumn);
                if (saveFromField) {
                    if (AreButtonsPressed(64)) {
                        PlaySoundEffect(4);
                        saveScreenFade = 2;
                        if (IsMenuDrawing()) {
                            SetMenuFrameSkip(0);
                        }
                    }
                } else {
                    if (AreButtonsPressed(64)) {
                        PlaySoundEffect(4);
                        CloseSaveScreen();
                        ReloadPortraitsAfterSave();
                        StartMenuTransition(5, 0);
                        SetMenuScreen(0);
                        stepDoneNow = 1;
                    }
                }
            }
            break;
        case 1:
            oneOldStep = savePlaceStep;
            MoveSaveListCursor((MenuCursor *)savePlaceCursor);
            if (!savePlaceStep && !oneOldStep) {
                if (AreButtonsPressed(32)) {
                    saveScreenStep = 7;
                    InitMenuCursor((MenuCursor *)saveAnswerCursor, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 0, 0, 0, 0);
                    PlaySoundEffect(1);
                } else {
                    if (AreButtonsPressed(64)) {
                        PlaySoundEffect(4);
                        FreeSaveFileData();
                        saveScreenStep = 0;
                    }
                }
            }
            break;
        case 2:
            if (saveStepWait) {
                if (saveStepWait) {
                    saveStepWait--;
                }
            } else if (saveReadStarts) {
                saveStepWait = 0;
                saveReadStarts = saveStepWait;
            } else {
                if (usedSavePlaces & 1 << savePlacesRead) {
                    oneOldStep = CopySavePreview(saveFileRow, savePlacesRead);
                } else {
                    oneOldStep = 0;
                }
                savePlacesRead++;
                if (oneOldStep) {
                    saveScreenStep = 0;
                    OpenMenuMessage(saveReadFailedText, 2);
                }
                if (savePlacesRead == 15) {
                    savePlacesRead = 14;
                    saveScreenStep = 3;
                    saveStepWait = 10;
                    PlaySoundEffect(2);
                }
            }
            break;
        case 3:
            if (!saveStepWait) {
                saveScreenStep = 1;
            }
            saveStepWait--;
            break;
        case 4:
            if (saveStepWait) {
                saveStepWait--;
            } else {
                saveScreenStep = 1;
                oneOldStep = WriteSaveFile(savePlaceRow + savePlaceFirstRow | (saveFileRow * 5 + saveFileColumn) * 16);
                if (!oneOldStep) {
                    PlaySoundEffect(208);
                    OpenMenuMessage(savedText, 7);
                    usedSavePlaces |= 1 << savePlaceRow + savePlaceFirstRow;
                } else {
                    PlaySoundEffect(3);
                    OpenMenuMessage(".OT", 7);
                }
            }
            break;
        case 7:
            if (AreButtonsPressed(32)) {
                switch (saveAnswerRow) {
                case 0:
                    PlaySoundEffect(1);
                    saveScreenStep = 4;
                    saveStepWait = 10;
                    break;
                case 1:
                    PlaySoundEffect(4);
                    saveScreenStep = 1;
                }
            } else {
                if (AreButtonsPressed(64)) {
                    saveScreenStep = 1;
                    PlaySoundEffect(4);
                } else {
                    MoveMenuCursor((MenuCursor *)saveAnswerCursor);
                }
            }
        }
    }
}

/* WHAT IT DOES: Runs the save screen for one frame, when the field opened it.
 * HOW: The first call sets the start values. Each frame draws the short message and the screen;
 *      when it has faded out, everything is freed and the menu is finished.
 * Entry: none.
 * Exit: always 0. */
/* @implements 0x006F616A ff7 RunSaveMenu */
int RunSaveMenu(void)
{
    if (!saveScreenOpen) {
        saveScreenFade = 0;
        saveScreenFrames = saveScreenFade;
        OpenSaveScreen(1);
        saveBlink = 0;
        menuTitleNumber = 10;
        SetInputRepeat(200, 50);
        separateScreenOpen = 1;
        saveScreenOpen = separateScreenOpen;
    }
    if (isLowResolution != 1) {
        DrawMenuMessage();
    } else {
        DrawMenuMessageLow();
    }
    StepSaveScreen(saveScreenFrames);
    if (saveScreenFade == -1) {
        separateScreenOpen = 0;
        saveScreenOpen = separateScreenOpen;
    }
    saveBlink ^= 1;
    saveScreenFrames++;
    if (saveScreenOpen != 1) {
        CloseSaveScreen();
        menuIsFinished = 1;
    }
    return 0;
}
