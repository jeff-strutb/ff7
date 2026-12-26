#include "game.h"

/* WHAT IT DOES: Makes one of the fifteen games of the file that was read the current game.
 * HOW: Copies it over the game's data and sets the window colours from its preview. The preview
 *      keeps the upper right corner before the lower left one, so these two change places.
 * Entry: the place in the file, 0 to 14.
 * Exit: always 0. */
/* @implements 0x00716240 ff7 TakeSavedGame */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
s16 TakeSavedGame(int place)
{
    int curCorner;
    int colourPart;

    memcpy(&savedGame, (const void *)(saveFileData + place * 0x10f4), 0x10f4);
    for (colourPart = 0; colourPart < 12; colourPart++) {
        if (colourPart > 2 && colourPart < 6) {
            chosenWindowRed[colourPart] = previewColourLowerLeft[colourPart];
        } else if (colourPart > 5 && colourPart < 9) {
            chosenWindowRed[colourPart] = previewColourUpperRight[colourPart];
        } else {
            chosenWindowRed[colourPart] = previewWindowColours[colourPart];
        }
    }
    curCorner = 0;
    SetWindowColour((WindowColour *)&windowColours[0], previewWindowColours[curCorner], previewWindowGreens[curCorner], previewWindowBlues[curCorner]);
    curCorner = 6;
    SetWindowColour((WindowColour *)&windowColourLowerLeft, previewWindowColours[curCorner], previewWindowGreens[curCorner], previewWindowBlues[curCorner]);
    curCorner = 3;
    SetWindowColour((WindowColour *)&windowColourUpperRight, previewWindowColours[curCorner], previewWindowGreens[curCorner], previewWindowBlues[curCorner]);
    curCorner = 9;
    SetWindowColour((WindowColour *)&windowColourLowerRight, previewWindowColours[curCorner], previewWindowGreens[curCorner], previewWindowBlues[curCorner]);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Moves the cursor of a list in the save and load screens by the buttons.
 * HOW: Up and down move the row, and scroll the list at its ends or go to the other end; left
 *      and right do the same with the column and may go on in the next row; the page buttons
 *      move the list by all visible rows. While the list scrolls no button counts: the step
 *      runs from -7 to 0 when it goes up and from 0 to -8 when it goes down.
 * Entry: the cursor.
 * Exit: nothing. */
/* @implements 0x007163A2 ff7 MoveSaveListCursor */
void MoveSaveListCursor(MenuCursor *cursor)
{
    if (!cursor->scrollState) {
        if (IsMenuButtonRepeated(0x1000)) {
            cursor->row--;
            switch (cursor->rowWrap) {
            case 0:
                if (cursor->row < 0) {
                    cursor->row = 0;
                    if (cursor->firstRow > 0) {
                        cursor->firstRow--;
                        cursor->rowStep = -7;
                        cursor->scrollState = 1;
                        PlaySoundEffect(1);
                    }
                } else {
                    PlaySoundEffect(1);
                }
                break;
            case 1:
            case 2:
                if (cursor->row < 0) {
                    cursor->row = cursor->visibleRows - 1;
                }
                PlaySoundEffect(1);
            }
        } else {
            if (IsMenuButtonRepeated(0x4000)) {
                cursor->row++;
                switch (cursor->rowWrap) {
                case 0:
                    if (cursor->row >= cursor->visibleRows) {
                        cursor->row = cursor->visibleRows - 1;
                        if (cursor->firstRow < cursor->totalRows - cursor->visibleRows) {
                            cursor->rowStep = -1;
                            cursor->scrollState = 2;
                            PlaySoundEffect(1);
                        }
                    } else {
                        PlaySoundEffect(1);
                    }
                    break;
                case 1:
                case 2:
                    if (cursor->row >= cursor->visibleRows) {
                        cursor->row = 0;
                    }
                    PlaySoundEffect(1);
                }
            } else {
                if (IsMenuButtonRepeated(0x8000)) {
                    switch (cursor->columnWrap) {
                    case 0:
                        cursor->column--;
                        if (cursor->column < 0) {
                            cursor->column = 0;
                        } else {
                            PlaySoundEffect(1);
                        }
                        break;
                    case 1:
                        cursor->column--;
                        if (cursor->column < 0) {
                            cursor->column = cursor->visibleColumns - 1;
                        }
                        PlaySoundEffect(1);
                        break;
                    case 2:
                        if (!cursor->column && (!cursor->row && !cursor->firstRow)) {
                        } else {
                            cursor->column--;
                            if (cursor->column < 0) {
                                cursor->column = cursor->visibleColumns - 1;
                                cursor->row--;
                                if (cursor->row < 0) {
                                    cursor->row = 0;
                                    if (cursor->firstRow > 0) {
                                        cursor->firstRow--;
                                        cursor->rowStep = -7;
                                        cursor->scrollState = 1;
                                    }
                                }
                            }
                            PlaySoundEffect(1);
                        }
                    }
                } else {
                    if (IsMenuButtonRepeated(0x2000)) {
                        switch (cursor->columnWrap) {
                        case 0:
                            cursor->column++;
                            if (cursor->column >= cursor->visibleColumns) {
                                cursor->column = cursor->visibleColumns - 1;
                            } else {
                                PlaySoundEffect(1);
                            }
                            break;
                        case 1:
                            cursor->column++;
                            if (cursor->column >= cursor->visibleColumns) {
                                cursor->column = 0;
                            }
                            PlaySoundEffect(1);
                            break;
                        case 2:
                            if (cursor->column == cursor->visibleColumns - 1 && (cursor->row == cursor->visibleRows - 1 && cursor->firstRow == cursor->totalRows - cursor->visibleRows)) {
                            } else {
                                cursor->column++;
                                if (cursor->column >= cursor->visibleColumns) {
                                    cursor->column = 0;
                                    if (cursor->row >= cursor->visibleColumns) {
                                        cursor->column = 0;
                                    }
                                    cursor->row++;
                                    if (cursor->row >= cursor->visibleRows) {
                                        cursor->row = cursor->visibleRows - 1;
                                        if (cursor->firstRow < cursor->totalRows - cursor->visibleRows) {
                                            cursor->rowStep = -1;
                                            cursor->scrollState = 2;
                                        }
                                    }
                                }
                                PlaySoundEffect(1);
                            }
                        }
                    } else {
                        if (IsMenuButtonRepeated(8)) {
                            cursor->firstRow += cursor->visibleRows;
                            if (cursor->firstRow > cursor->totalRows - cursor->visibleRows) {
                                cursor->firstRow = cursor->totalRows - cursor->visibleRows;
                            } else {
                                PlaySoundEffect(1);
                            }
                        } else {
                            if (IsMenuButtonRepeated(4)) {
                                cursor->firstRow -= cursor->visibleRows;
                                if (cursor->firstRow < 0) {
                                    cursor->firstRow = 0;
                                } else {
                                    PlaySoundEffect(1);
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        switch (cursor->scrollState) {
        case 1:
            cursor->rowStep++;
            if (!cursor->rowStep) {
                cursor->scrollState = 0;
                cursor->rowStep = 0;
            }
            break;
        case 2:
            cursor->rowStep--;
            if (cursor->rowStep == -8) {
                cursor->firstRow++;
                cursor->scrollState = 0;
                cursor->rowStep = 0;
            }
        }
    }
}

/* WHAT IT DOES: Copies the preview at the start of a saved game to the list that is shown.
 * HOW: 84 bytes from the game's place in the file that was read.
 * Entry: the file, which is not used; the place in the file.
 * Exit: always 0. */
/* @implements 0x00716906 ff7 CopySavePreview */
int CopySavePreview(int notUsed, int place)
{
    *(Block84 *)((char *)savePreviews + place * 84) = *(Block84 *)((char *)saveFileData + place * 4340);
    return 0;
}

/* WHAT IT DOES: Draws one saved game of the list on the 640 by 480 screen.
 * HOW: Draws the place, the portraits of the party, level, time, gil and name of the first
 *      member, and the three windows in the colours of that game.
 * Entry: a value that is only used as a counter here; y; the place in the file.
 * Exit: nothing. */
/* @implements 0x00716935 ff7 DrawSavePreview */
void DrawSavePreview(int partyPlace, int y, int place)
{
    int cornerColour;
    int j;
    int colourUpperLeft;
    int myColourLowerLeft;
    int colourUpperRight;
    int ownColourLowerRight;
    int window[2];
    SavePreview *thePreview;
    int textYKept;
    int curPenX;

    thePreview = (SavePreview *)(place * 84 + (int)savePreviews);
    curPenX = 344;
    textYKept = y + 86;
    DrawMenuText(curPenX + 8, textYKept + 13, (char *)((int)thePreview + 40), 7, 0x3ecccccd);
    for (partyPlace = 0; partyPlace < 3; partyPlace++) {
        if (*(u8 *)((char *)thePreview + partyPlace + 5) != 255) {
            DrawCharacterPortrait(partyPlace * 87 + 37, y + 13, 80, 96, *(u8 *)((char *)thePreview + partyPlace + 5), 0x3ecccccd);
        }
    }
    curPenX = 476;
    textYKept = y + 9;
    DrawNumber(GetTextWidth(previewLevelLabel) + 360, y + 60, thePreview->level, 2, 7, 0x3ecccccd);
    DrawMenuSign(curPenX + 118, textYKept + 17, 213, 7, 0x3ecccccd);
    DrawNumberZeros(curPenX + 96, textYKept + 15, GetHours(thePreview->playTime), 2, 7, 0x3ecccccd);
    DrawNumberZeros(curPenX + 130, textYKept + 15, GetMinutes(thePreview->playTime), 2, 7, 0x3ecccccd);
    DrawNumber(curPenX + 33, textYKept + 45, thePreview->gil, 10, 7, 0x3ecccccd);
    DrawMenuText(352, y + 56, previewLevelLabel, 5, 0x3ecccccd);
    DrawMenuText(344, y + 17, (char *)((int)thePreview + 8), 7, 0x3ecccccd);
    DrawMenuText(curPenX + 10, textYKept + 11, timeLabel, 7, 0x3ecccccd);
    DrawMenuText(curPenX + 10, textYKept + 41, (char *)&gilLabel[0], 7, 0x3ecccccd);
    cornerColour = 0;
    SetWindowColour((WindowColour *)&colourUpperLeft, *(u8 *)((char *)thePreview + cornerColour + 72), *(u8 *)((char *)thePreview + cornerColour + 73), *(u8 *)((char *)thePreview + cornerColour + 74));
    cornerColour = 6;
    SetWindowColour((WindowColour *)&myColourLowerLeft, *(u8 *)((char *)thePreview + cornerColour + 72), *(u8 *)((char *)thePreview + cornerColour + 73), *(u8 *)((char *)thePreview + cornerColour + 74));
    cornerColour = 3;
    SetWindowColour((WindowColour *)&colourUpperRight, *(u8 *)((char *)thePreview + cornerColour + 72), *(u8 *)((char *)thePreview + cornerColour + 73), *(u8 *)((char *)thePreview + cornerColour + 74));
    cornerColour = 9;
    SetWindowColour((WindowColour *)&ownColourLowerRight, *(u8 *)((char *)thePreview + cornerColour + 72), *(u8 *)((char *)thePreview + cornerColour + 73), *(u8 *)((char *)thePreview + cornerColour + 74));
    UseWindowColours(&colourUpperLeft);
    for (j = 0; j < 2; j++) {
        CopyMenuRect((MenuRects *)window, (PsxShortVector *)(previewWindows + j * 8));
        MoveMenuRect((MenuRects *)window, 0, y);
        DrawMenuWindow((MenuRects *)window, 0.5f);
    }
    CopyMenuRect((MenuRects *)window, (PsxShortVector *)(previewWindows + 16));
    MoveMenuRect((MenuRects *)window, 0, y);
    DrawMenuWindow((MenuRects *)window, 0.51f);
}

/* WHAT IT DOES: Draws one saved game of the list on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: a value that is only used as a counter here; y; the place in the file.
 * Exit: nothing. */
/* @implements 0x00716CAE ff7 DrawSavePreviewLow */
void DrawSavePreviewLow(int partyPlace, int y, int place)
{
    int cornerColour;
    int j;
    int colourUpperLeft;
    int myColourLowerLeft;
    int colourUpperRight;
    int ownColourLowerRight;
    int window[2];
    SavePreviewLow *thePreview;
    int textYKept;
    int curPenX;

    thePreview = (SavePreviewLow *)(place * 84 + (int)savePreviews);
    curPenX = 172;
    textYKept = y + 43;
    DrawMenuTextLow(curPenX + 4, textYKept + 7, (char *)((int)thePreview + 40), 7, 0x3ecccccd);
    for (partyPlace = 0; partyPlace < 3; partyPlace++) {
        if (*(u8 *)((char *)thePreview + partyPlace + 5) != 255) {
            DrawCharacterPortraitLow(partyPlace * 44 + 19, y + 7, 40, 48, *(u8 *)((char *)thePreview + partyPlace + 5), 0x3ecccccd);
        }
    }
    curPenX = 238;
    textYKept = y + 5;
    DrawNumberLow(GetTextWidthLow(previewLevelLabel) + 180, y + 30, thePreview->level, 2, 7, 0x3ecccccd);
    DrawMenuSignLow(curPenX + 59, textYKept + 9, 213, 7, 0x3ecccccd);
    DrawNumberZerosLow(curPenX + 48, textYKept + 8, GetHours(thePreview->playTime), 2, 7, 0x3ecccccd);
    DrawNumberZerosLow(curPenX + 65, textYKept + 8, GetMinutes(thePreview->playTime), 2, 7, 0x3ecccccd);
    DrawNumberLow(curPenX + 17, textYKept + 23, thePreview->gil, 10, 7, 0x3ecccccd);
    DrawMenuTextLow(176, y + 28, previewLevelLabel, 5, 0x3ecccccd);
    DrawMenuTextLow(172, y + 9, (char *)((int)thePreview + 8), 7, 0x3ecccccd);
    DrawMenuTextLow(curPenX + 13, textYKept + 6, timeLabel, 7, 0x3ecccccd);
    DrawMenuTextLow(curPenX + 13, textYKept + 21, (char *)&gilLabel[0], 7, 0x3ecccccd);
    cornerColour = 0;
    SetWindowColour((WindowColour *)&colourUpperLeft, *(u8 *)((char *)thePreview + cornerColour + 72), *(u8 *)((char *)thePreview + cornerColour + 73), *(u8 *)((char *)thePreview + cornerColour + 74));
    cornerColour = 6;
    SetWindowColour((WindowColour *)&myColourLowerLeft, *(u8 *)((char *)thePreview + cornerColour + 72), *(u8 *)((char *)thePreview + cornerColour + 73), *(u8 *)((char *)thePreview + cornerColour + 74));
    cornerColour = 3;
    SetWindowColour((WindowColour *)&colourUpperRight, *(u8 *)((char *)thePreview + cornerColour + 72), *(u8 *)((char *)thePreview + cornerColour + 73), *(u8 *)((char *)thePreview + cornerColour + 74));
    cornerColour = 9;
    SetWindowColour((WindowColour *)&ownColourLowerRight, *(u8 *)((char *)thePreview + cornerColour + 72), *(u8 *)((char *)thePreview + cornerColour + 73), *(u8 *)((char *)thePreview + cornerColour + 74));
    UseWindowColours(&colourUpperLeft);
    for (j = 0; j < 2; j++) {
        CopyMenuRect((MenuRects *)window, (PsxShortVector *)(previewWindows + j * 8));
        MoveMenuRect((MenuRects *)window, 0, y);
        DrawMenuWindowLow((MenuRects *)window, 0.5f);
    }
    CopyMenuRect((MenuRects *)window, (PsxShortVector *)(previewWindows + 16));
    MoveMenuRect((MenuRects *)window, 0, y);
    DrawMenuWindowLow((MenuRects *)window, 0.51f);
}

/* WHAT IT DOES: Prepares the start and load screen.
 * HOW: Starts with the choice between a new game and going on, takes the blue window colours,
 *      chooses the places of the preview's windows for the screen size, loads the portraits and
 *      the picture behind the choice, and looks which save files exist.
 * Entry: 0, not used.
 * Exit: nothing. */
/* @implements 0x00717024 ff7 StartLoadScreen */
void StartLoadScreen(int notUsed)
{
    newGameChosen = 0;
    loadStep = 7;
    UseWindowColours((int *)startWindowColours);
    InitMenuCursor((MenuCursor *)startChoiceCursor, 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
    if (isLowResolution != 1) {
        previewWindows = (int)previewWindowRects;
    } else {
        previewWindows = (int)previewWindowRectsLow;
    }
    LoadCharacterPortraits(0);
    LoadTitlePicture();
    anySaveFileExists = FindSaveFiles(0);
}

/* WHAT IT DOES: Takes memory for the fifteen games of a save file.
 * HOW: 0xFE4C bytes, cleared.
 * Entry: nothing.
 * Exit: 0 when it worked, 1 when there is no memory. */
/* @implements 0x007170B0 ff7 AllocateSaveFileData */
int AllocateSaveFileData(void)
{
    saveFileData = 0;
    saveFileData = (int)AllocateClearedMemory(0xfe4c, 1, loadMenuSourceName, 555);
    if (saveFileData) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Frees the memory of the save file that was read.
 * HOW: Does nothing when no file was read.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007170EF ff7 FreeSaveFileData */
void FreeSaveFileData(void)
{
    if (saveFileData) {
        FreeMemory(saveFileData, "C:\\FF7\\src\\menu\\English\\loadmenu.cpp", 566);
        saveFileData = 0;
    }
}

/* WHAT IT DOES: Tells whether a save file does not exist yet.
 * HOW: Looks it up in the marks that finding and reading the files set.
 * Entry: the number of the file.
 * Exit: 1 or 0. */
/* @implements 0x0071711F ff7 IsSaveFileNew */
int IsSaveFileNew(int file)
{
    return saveFileIsNew[file];
}

/* WHAT IT DOES: Looks which of the ten save files exist.
 * HOW: Makes the folder save when it is missing, then tries to open save/save00.ff7 to
 *      save09.ff7. In mode 1 a missing file is marked as new, so that it can be chosen.
 * Entry: 0 for the load screen, 1 for the save screen.
 * Exit: the bit of the last file that counts, not of all of them; 0 when there is none. */
/* @implements 0x0071712E ff7 FindSaveFiles */
int FindSaveFiles(int mode)
{
    int directory[64];
    int lastFileBit;
    int fileNumber;
    int theFile;

    theFile = 0;
    for (fileNumber = 0; fileNumber < 10; fileNumber++) {
        saveFileStates[fileNumber].state = 0;
    }
    lastFileBit = 0;
    sprintf((int)menuFilePath, (int)"%ssave", (int)installPath);
    if (!ChangeDiskDirectory((s8 *)menuFilePath, (u8 *)directory)) {
        _mkdir((int)menuFilePath);
    }
    ChangeDiskDirectory((s8 *)directory, 0);
    for (fileNumber = 0; fileNumber < 10; fileNumber++) {
        sprintf((int)menuFilePath, (int)"%ssave/save%02d.ff7", (int)installPath, fileNumber);
        theFile = (int)OpenGameFile(0, menuFilePath);
        if (theFile) {
            CloseGameFile((void *)theFile);
            saveFileStates[fileNumber].state = 1;
            lastFileBit = 1 << fileNumber;
            saveFileIsNew[fileNumber] = 0;
        } else if (mode) {
            saveFileStates[fileNumber].state = 2;
            lastFileBit = 1 << fileNumber;
            saveFileIsNew[fileNumber] = 1;
        }
    }
    return lastFileBit;
}

/* WHAT IT DOES: Reads one save file.
 * HOW: Builds the name save/saveNN.ff7, checks the mark 0x06277371 at the start, gets memory
 *      for the data, and reads one byte, four bytes and 0xFE4C bytes. With mode 1 a missing
 *      file is not an error: the place is marked as new.
 * Entry: mode (0 or 1), number of the file.
 * Exit: 1 when done, 0 when there is no file, 4 when there is no memory, 8 when the mark is
 *        wrong; the data at saveFileData. */
/* @implements 0x0071727C ff7 ReadSaveFile */
int ReadSaveFile(int mode, int fileNumber)
{
    int places;
    int resultKept;
    int file;
    int fileMark;

    file = 0;
    resultKept = 0;
    sprintf((int)menuFilePath, (int)"%ssave/save%02d.ff7", (int)installPath, fileNumber);
    switch (mode) {
    case 0:
        file = (int)OpenGameFile(0, menuFilePath);
        if (file) {
            ReadGameFile(4, (int)&fileMark, (GameFile *)file);
            if (fileMark == 0x6277371) {
                if (!AllocateSaveFileData()) {
                    ReadGameFile(1, (int)&lastSavePlace, (GameFile *)file);
                    ReadGameFile(4, (int)&places, (GameFile *)file);
                    ReadGameFile(0xfe4c, saveFileData, (GameFile *)file);
                    saveFileStates[fileNumber].state = 1;
                    resultKept = 1;
                    usedSavePlaces = places & 0xffff;
                    saveFileIsNew[fileNumber] = 0;
                } else {
                    resultKept = 4;
                }
            } else {
                resultKept = 8;
            }
            CloseGameFile((void *)file);
        }
        break;
    case 1:
        file = (int)OpenGameFile(0, menuFilePath);
        if (file) {
            ReadGameFile(4, (int)&fileMark, (GameFile *)file);
            if (fileMark == 0x6277371) {
                if (!AllocateSaveFileData()) {
                    ReadGameFile(1, (int)&lastSavePlace, (GameFile *)file);
                    ReadGameFile(4, (int)&places, (GameFile *)file);
                    ReadGameFile(0xfe4c, saveFileData, (GameFile *)file);
                    saveFileStates[fileNumber].state = 1;
                    resultKept = 1;
                    usedSavePlaces = places & 0xffff;
                    saveFileIsNew[fileNumber] = 0;
                } else {
                    resultKept = 4;
                }
            } else {
                resultKept = 8;
            }
            CloseGameFile((void *)file);
        } else {
            if (!AllocateSaveFileData()) {
                saveFileStates[fileNumber].state = 2;
                resultKept = 1;
                usedSavePlaces = 0;
                lastSavePlace = 0;
                saveFileIsNew[fileNumber] = 1;
            } else {
                resultKept = 4;
            }
        }
    }
    return resultKept;
}

/* WHAT IT DOES: Draws the start and load screen and handles its input, for one frame.
 * HOW: loadStep is the step: 7 the choice between a new game and going on, 0 the choice of a
 *      file, 2 its games are gone through one by one with a bar, 3 a short wait with the full
 *      bar, 1 the choice of a game, 4 the game is taken over. The drawing stands there twice,
 *      for the 640 by 480 and the 320 by 240 screen. A game whose checksum is wrong is refused
 *      with a message. An empty place is refused with the error sound.
 * Entry: frame counter, not used.
 * Exit: 1 when a new game was chosen, or 0. */
/* @implements 0x007174BB ff7 UpdateLoadScreen */
int UpdateLoadScreen(int frame)
{
    int rowY;
    int notUsed;
    int thisRows;
    int scrollOrResult;
    int colour;
    int ownTextX;
    int thisTextWidth;
    int myI;
    int fileNumber;
    int windowRect[2];
    int readResult;

    MarkMenuPart(128);
    if (!loadFadeState) {
        if (!StepScreenFade(-15)) {
            loadFadeState = 1;
        }
    } else {
        if (loadFadeState == 2 && StepScreenFade(15) == 255) {
            loadFadeState = -1;
        }
    }
    if (isLowResolution != 1) {
        switch (loadStep) {
        case 0:
            DrawMenuHand(loadFileRect + loadFileCursor * 92 + (-25), loadFileRectY + loadFileRow * 26 + 13, 0x3e4ccccd);
            DrawMenuText(10, 13, "3ELECT", 7, 0);
            rowY = 0;
            ownTextX = rowY;
            for (fileNumber = 0; fileNumber < 10; fileNumber++) {
                DrawMenuText(loadFileRect + ownTextX + 20, loadFileRectY + rowY + 11, (char *)(fileNumber * 12 + (int)("3AVE")), saveFileStates[fileNumber].state ? 7 : 0, 0x3e570a3d);
                ownTextX = ownTextX + GetTextWidth((char *)(fileNumber * 12 + (int)("3AVE"))) + 20;
                if (fileNumber == 4) {
                    ownTextX = 0;
                    rowY = 26;
                }
            }
            DrawMenuWindow((MenuRects *)&loadFileRect, 0.211f);
            break;
        case 1:
            if (!saveFileStates[loadFileRow * 5 + loadFileCursor].state) {
                loadStep = 0;
                break;
            }
            BeginMenuClip(0, 51, 640, 411);
            DrawMenuHand(8, loadPlaceRow * 137 + 120, 0);
            thisRows = (loadPlaceScroll != 0) + 3;
            for (myI = 0; myI < thisRows; myI++) {
                if (usedSavePlaces & 1 << myI + loadPlaceFirstRow) {
                    SaveWindowColours();
                    DrawSavePreview(0, myI * 137 + loadPlaceRowStep * 17 + 51, myI + loadPlaceFirstRow);
                    RestoreWindowColours();
                } else {
                    DrawMenuText(83, myI * 137 + loadPlaceRowStep * 17 + 113, emptySaveText, 6, 0x3ecccccd);
                    CopyMenuRect((MenuRects *)windowRect, (PsxShortVector *)(previewWindows + 16));
                    MoveMenuRect((MenuRects *)windowRect, 0, myI * 137 + loadPlaceRowStep * 17 + 51);
                    DrawMenuWindow((MenuRects *)windowRect, 0.4f);
                }
            }
            FlushCharacterPortraits();
            EndMenuClip();
            MarkMenuPart(128);
            DrawMenuText(10, 13, "3ELECT", 7, 0);
            DrawMenuText(343, 13, saveGameLabel, 6, 0);
            DrawMenuText(GetTextWidth(saveGameLabel) + 346, 13, (char *)((loadPlaceRow + loadPlaceFirstRow + 13) * 36 + (int)saveScreenTexts), 7, 0);
            SetMenuRect((MenuRects *)windowRect, 333, 0, 144, 51);
            DrawMenuWindow((MenuRects *)windowRect, 0.0f);
            break;
        case 2:
        case 3:
            if (loadStep == 2) {
                colour = -0x7fbfdf60;
            } else {
                colour = -0x7f1f8000;
            }
            DrawMenuText(10, 13, "#HECKING", 7, 0x3dcccccd);
            if (!loadCheckStarting) {
                DrawShadedBar(203, 255, (loadCheckedPlace + 1) * 13, 17, colour, 0x3dcccccd);
            }
            SetMenuRect((MenuRects *)windowRect, 187, 240, 233, 51);
            DrawMenuWindow((MenuRects *)windowRect, 0.101f);
            break;
        case 4:
            if (loadFadeState != 2) {
                thisTextWidth = GetTextWidth(loadingText);
                DrawMenuText(320 - (thisTextWidth + 27) / 2 + 13, 253, loadingText, 7, 0x3dcccccd);
                SetMenuRect((MenuRects *)windowRect, 320 - (thisTextWidth + 27) / 2, 240, thisTextWidth + 16, 51);
                DrawMenuWindow((MenuRects *)windowRect, 0.101f);
            }
            break;
        case 7:
            DrawMenuHand(startChoiceX - 51, startChoiceY + startChoiceRow * 26 + (-14), 0x3dcccccd);
            DrawMenuText(startChoiceX, startChoiceY - 14, newGameText, 7, 0x3dcccccd);
            DrawMenuText(startChoiceX, startChoiceY + 12, continueText, anySaveFileExists ? 7 : 0, 0x3dcccccd);
            DrawStartPicture();
        }
        if (loadStep != 7) {
            DrawMenuText(503, 13, saveScreenTexts, 7, 0x3dcccccd);
            SetMenuRect((MenuRects *)windowRect, 476, 0, 164, 51);
            DrawMenuWindow((MenuRects *)windowRect, 0.101f);
            SetMenuRect((MenuRects *)windowRect, 0, 0, 640, 51);
            DrawMenuWindow((MenuRects *)windowRect, 0.201f);
        }
    } else {
        switch (loadStep) {
        case 0:
            DrawMenuHandLow(loadFileRectLow + loadFileCursor * 43 + (-13), loadFileRectYLow + loadFileRow * 13 + 7, 0x3e4ccccd);
            DrawMenuTextLow(10, 7, "3ELECT", 7, 0);
            rowY = 0;
            ownTextX = rowY;
            for (fileNumber = 0; fileNumber < 10; fileNumber++) {
                DrawMenuTextLow(loadFileRectLow + ownTextX + 10, loadFileRectYLow + rowY + 6, (char *)(fileNumber * 12 + (int)("3AVE")), saveFileStates[fileNumber].state ? 7 : 0, 0x3e570a3d);
                ownTextX = ownTextX + GetTextWidthLow((char *)(fileNumber * 12 + (int)("3AVE"))) + 9;
                if (fileNumber == 4) {
                    ownTextX = 0;
                    rowY = 13;
                }
            }
            DrawMenuWindowLow((MenuRects *)&loadFileRectLow, 0.211f);
            break;
        case 1:
            if (!saveFileStates[loadFileRow * 5 + loadFileCursor].state) {
                loadStep = 0;
                break;
            }
            BeginMenuClipLow(0, 26, 320, 206);
            DrawMenuHandLow(4, loadPlaceRow * 69 + 60, 0);
            thisRows = (loadPlaceScroll != 0) + 3;
            for (myI = 0; myI < thisRows; myI++) {
                if (usedSavePlaces & 1 << myI + loadPlaceFirstRow) {
                    SaveWindowColours();
                    DrawSavePreviewLow(0, myI * 69 + loadPlaceRowStep * 8 + 26, myI + loadPlaceFirstRow);
                    RestoreWindowColours();
                } else {
                    DrawMenuTextLow(42, myI * 69 + loadPlaceRowStep * 8 + 57, emptySaveText, 6, 0x3ecccccd);
                    CopyMenuRect((MenuRects *)windowRect, (PsxShortVector *)(previewWindows + 16));
                    MoveMenuRect((MenuRects *)windowRect, 0, myI * 69 + loadPlaceRowStep * 8 + 26);
                    DrawMenuWindowLow((MenuRects *)windowRect, 0.4f);
                }
            }
            FlushCharacterPortraits();
            EndMenuClipLow();
            MarkMenuPart(128);
            DrawMenuTextLow(5, 7, "3ELECT", 7, 0);
            DrawMenuTextLow(184, 7, saveGameLabel, 6, 0);
            DrawMenuTextLow(GetTextWidthLow(saveGameLabel) + 186, 7, (char *)((loadPlaceRow + loadPlaceFirstRow + 13) * 36 + (int)saveScreenTexts), 7, 0);
            SetMenuRect((MenuRects *)windowRect, 179, 0, 67, 26);
            DrawMenuWindowLow((MenuRects *)windowRect, 0.0f);
            break;
        case 2:
        case 3:
            if (loadStep == 2) {
                colour = -0x7fbfdf60;
            } else {
                colour = -0x7f1f8000;
            }
            DrawMenuTextLow(5, 7, "#HECKING", 7, 0x3dcccccd);
            if (!loadCheckStarting) {
                DrawShadedBarLow(102, 128, (loadCheckedPlace + 1) * 7, 9, colour, 0x3dcccccd);
            }
            SetMenuRect((MenuRects *)windowRect, 94, 120, 117, 26);
            DrawMenuWindowLow((MenuRects *)windowRect, 0.101f);
            break;
        case 4:
            if (loadFadeState != 2) {
                thisTextWidth = GetTextWidthLow(loadingText);
                DrawMenuTextLow(160 - (thisTextWidth + 14) / 2 + 7, 127, loadingText, 7, 0x3dcccccd);
                SetMenuRect((MenuRects *)windowRect, 160 - (thisTextWidth + 14) / 2, 120, thisTextWidth + 8, 26);
                DrawMenuWindowLow((MenuRects *)windowRect, 0.101f);
            }
            break;
        case 7:
            DrawMenuHandLow(startChoiceXLow - 26, startChoiceYLow + startChoiceRow * 13 + (-7), 0x3dcccccd);
            DrawMenuTextLow(startChoiceXLow, startChoiceYLow - 7, newGameText, 7, 0x3dcccccd);
            DrawMenuTextLow(startChoiceXLow, startChoiceYLow + 6, continueText, anySaveFileExists ? 7 : 0, 0x3dcccccd);
            DrawStartPictureLow();
        }
        if (loadStep != 7) {
            DrawMenuTextLow(260, 7, saveScreenTexts, 7, 0x3dcccccd);
            SetMenuRect((MenuRects *)windowRect, 246, 0, 74, 26);
            DrawMenuWindowLow((MenuRects *)windowRect, 0.101f);
            SetMenuRect((MenuRects *)windowRect, 0, 0, 320, 26);
            DrawMenuWindowLow((MenuRects *)windowRect, 0.201f);
        }
    }
    if (!IsMenuMessageOpen() && loadFadeState == 1) {
        switch (loadStep) {
        case 0:
            if (AreButtonsPressed(32)) {
                if (saveFileStates[loadFileRow * 5 + loadFileCursor].state) {
                    loadWaitSteps = 10;
                    loadCheckedPlace = 0;
                    loadUnusedValue = loadCheckedPlace;
                    readResult = ReadSaveFile(0, loadFileRow * 5 + loadFileCursor);
                    if (readResult == 1) {
                        loadStep = 2;
                        loadCheckStarting = 1;
                        InitMenuCursor((MenuCursor *)loadPlaceCursor, 0, 0, 1, 3, 0, 0, 1, 15, 0, 0, 0, 0, 0, 1);
                        loadPlaceRow = lastSavePlace & 0xf;
                        loadPlaceFirstRow = (lastSavePlace & 0xf0) >> 4;
                        notUsed = 1;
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
                    OpenMenuMessage(".O", 7);
                }
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    loadStep = 7;
                } else {
                    MoveMenuCursor((MenuCursor *)&loadFileCursor);
                }
            }
            break;
        case 1:
            scrollOrResult = loadPlaceRowStep;
            MoveSaveListCursor((MenuCursor *)loadPlaceCursor);
            if (!loadPlaceRowStep && !scrollOrResult) {
                if (AreButtonsPressed(32)) {
                    if (!(usedSavePlaces & 1 << loadPlaceRow + loadPlaceFirstRow)) {
                        PlaySoundEffect(3);
                        break;
                    }
                    PlaySoundEffect(1);
                    loadStep = 4;
                    loadWaitSteps = 10;
                } else {
                    if (AreButtonsPressed(64)) {
                        PlaySoundEffect(4);
                        FreeSaveFileData();
                        loadStep = 0;
                    }
                }
            }
            break;
        case 2:
            if (loadWaitSteps) {
                if (loadWaitSteps) {
                    loadWaitSteps--;
                }
            } else if (loadCheckStarting) {
                loadWaitSteps = 0;
                loadCheckStarting = loadWaitSteps;
            } else {
                if (usedSavePlaces & 1 << loadCheckedPlace) {
                    scrollOrResult = CopySavePreview(loadFileRow, loadCheckedPlace);
                } else {
                    scrollOrResult = 0;
                }
                loadCheckedPlace++;
                if (scrollOrResult) {
                    loadStep = 0;
                    OpenMenuMessage(saveReadFailedText, 2);
                    PlaySoundEffect(3);
                }
                if (loadCheckedPlace == 15) {
                    loadCheckedPlace = 14;
                    loadStep = 3;
                    loadWaitSteps = 10;
                    PlaySoundEffect(2);
                }
            }
            break;
        case 3:
            if (!loadWaitSteps) {
                loadStep = 1;
            }
            loadWaitSteps--;
            break;
        case 4:
            if (loadWaitSteps) {
                loadWaitSteps--;
            } else {
                isBattlePaused = 1;
                scrollOrResult = TakeSavedGame(loadPlaceRow + loadPlaceFirstRow);
                if (!scrollOrResult) {
                    if (savedGame != ComputeSaveChecksum(0x10f0, &previewLevel)) {
                        loadStep = 1;
                        PlaySoundEffect(3);
                        OpenMenuMessage("$ATA", scrollOrResult);
                    } else {
                        PlaySoundEffect(208);
                        loadFadeState = 2;
                        SetMenuFrameSkip(0);
                        IgnoreLoadedSoundOption(optionFlags & 3);
                    }
                } else {
                    loadStep = 1;
                    PlaySoundEffect(3);
                    OpenMenuMessage(loadFailedText, scrollOrResult);
                }
                isBattlePaused = 0;
            }
            break;
        case 7:
            if (AreButtonsPressed(32)) {
                switch (startChoiceRow) {
                case 0:
                    PlaySoundEffect(208);
                    newGameChosen = 1;
                    loadFadeState = 2;
                    SetMenuFrameSkip(0);
                    break;
                case 1:
                    if (anySaveFileExists) {
                        PlaySoundEffect(1);
                        InitMenuCursor((MenuCursor *)&loadFileCursor, 0, 0, 5, 2, 0, 0, 5, 2, 0, 0, 0, 1, 0, 0);
                        loadStep = 0;
                    } else {
                        PlaySoundEffect(3);
                    }
                }
            } else {
                MoveMenuCursor((MenuCursor *)startChoiceCursor);
            }
        }
    }
    return newGameChosen;
}

/* WHAT IT DOES: Does nothing. It is given the lowest two option bits of the game that was
 *      loaded.
 * HOW: Empty.
 * Entry: the two bits.
 * Exit: nothing. */
/* @implements 0x0071853A ff7 IgnoreLoadedSoundOption */
void IgnoreLoadedSoundOption(int soundOption)
{
}

/* WHAT IT DOES: Clears up after the load screen.
 * HOW: Frees the portraits and the save file, and sets the buttons as the loaded game wants
 *      them.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071853F ff7 CloseLoadScreen */
void CloseLoadScreen(void)
{
    FreeSavePortraits();
    ApplyButtonMode();
    FreeSaveFileData();
}

/* WHAT IT DOES: Runs the start and load screen for one frame.
 * HOW: The first call prepares the screen. Then every call draws and handles one frame, with
 *      the short message over it, until the picture has faded out; then it works out the values
 *      of the party again and marks the menu as finished.
 * Entry: nothing.
 * Exit: 1 when a new game was chosen, or 0. */
/* @implements 0x00718553 ff7 RunLoadMenu */
int RunLoadMenu(void)
{
    u8 character;
    int isNewGame;
    int myMember;

    if (!loadScreenOpen) {
        loadFadeState = 0;
        loadFrame = loadFadeState;
        StartLoadScreen(0);
        loadFrameToggle = 0;
        menuTitleNumber = 16;
        SetInputRepeat(200, 50);
        separateScreenOpen = 1;
        loadScreenOpen = separateScreenOpen;
    }
    if (loadFadeState != -1) {
        if (isLowResolution != 1) {
            DrawMenuMessage();
        } else {
            DrawMenuMessageLow();
        }
        isNewGame = UpdateLoadScreen(loadFrame);
        if (loadFadeState == -1) {
            separateScreenOpen = 0;
            loadScreenOpen = separateScreenOpen;
        }
        loadFrameToggle ^= 1;
        loadFrame++;
    }
    if (loadScreenOpen != 1) {
        CloseLoadScreen();
        for (myMember = 0; myMember < 3; myMember++) {
            character = partyMembers[myMember];
            if (character == 255) {
                continue;
            }
            ComputeMemberStats(myMember);
            UpdateCharacterStats(myMember);
        }
        UpdatePartyWideBonuses();
        menuIsFinished = 1;
    }
    return isNewGame;
}

/* WHAT IT DOES: Draws the picture behind the start choice, on the 640 by 480 screen.
 * HOW: 300 by 321 points at x 185, y 180, from the upper left 0.586 of the texture.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00718697 ff7 DrawStartPicture */
void DrawStartPicture(void)
{
    ScreenVertex *bottomRightPicture;
    ScreenVertex *pictureUpperRight;
    ScreenVertex *pictureLowerLeft;
    ScreenVertex *pictureCorner;
    float ownTextureHeight;
    float widthU;
    int pictureZ;
    float topV;
    float leftUCur;

    if (!IsMenuDrawing()) {
    } else {
        if (ReserveSpritePrimitives(1, titlePicture)) {
            pictureZ = 0;
            topV = 0.0f;
            leftUCur = topV;
            widthU = 0.5859375f;
            ownTextureHeight = 0.5859375f;
            pictureCorner = titlePicture->currentVertices;
            *(int *)&pictureCorner->x = 0x43390000;
            *(int *)&pictureCorner->y = 0x43340000;
            pictureCorner->z = pictureZ;
            pictureCorner->rhw = 0x3f800000;
            pictureCorner->colour = -0x3f3f3f40;
            pictureCorner->specular = -0x1000000;
            pictureCorner->u = *(int *)&leftUCur;
            pictureCorner->v = *(int *)&topV;
            pictureLowerLeft = titlePicture->currentVertices + 1;
            *(int *)&pictureLowerLeft->x = 0x43390000;
            *(int *)&pictureLowerLeft->y = 0x43fa8000;
            pictureLowerLeft->z = pictureZ;
            pictureLowerLeft->rhw = 0x3f800000;
            pictureLowerLeft->colour = -0x3f3f3f40;
            pictureLowerLeft->specular = -0x1000000;
            pictureLowerLeft->u = *(int *)&leftUCur;
            *(float *)&pictureLowerLeft->v = topV + ownTextureHeight;
            pictureUpperRight = titlePicture->currentVertices + 2;
            *(int *)&pictureUpperRight->x = 0x43f28000;
            *(int *)&pictureUpperRight->y = 0x43340000;
            pictureUpperRight->z = pictureZ;
            pictureUpperRight->rhw = 0x3f800000;
            pictureUpperRight->colour = -0x3f3f3f40;
            pictureUpperRight->specular = -0x1000000;
            *(float *)&pictureUpperRight->u = leftUCur + widthU;
            pictureUpperRight->v = *(int *)&topV;
            bottomRightPicture = titlePicture->currentVertices + 3;
            *(int *)&bottomRightPicture->x = 0x43f28000;
            *(int *)&bottomRightPicture->y = 0x43fa8000;
            bottomRightPicture->z = pictureZ;
            bottomRightPicture->rhw = 0x3f800000;
            bottomRightPicture->colour = -0x3f3f3f40;
            bottomRightPicture->specular = -0x1000000;
            *(float *)&bottomRightPicture->u = leftUCur + widthU;
            *(float *)&bottomRightPicture->v = topV + ownTextureHeight;
        }
    }
}

/* WHAT IT DOES: Draws the picture behind the start choice, on the 320 by 240 screen.
 * HOW: 150 by 161 points at x 93, y 90, moved with the menu picture.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071885B ff7 DrawStartPictureLow */
void DrawStartPictureLow(void)
{
    ScreenVertex *bottomRightPicture;
    ScreenVertex *pictureUpperRight;
    ScreenVertex *pictureLowerLeft;
    ScreenVertex *pictureCorner;
    float ownTextureHeight;
    float widthU;
    int pictureZ;
    float pictureY;
    float pictureX;
    float topV;
    float leftUCur;

    if (!IsMenuDrawing()) {
    } else {
        if (ReserveSpritePrimitives(1, titlePicture)) {
            pictureZ = 0;
            pictureX = (float)menuOriginX + 93.0f;
            pictureY = (float)menuOriginY + 90.0f;
            topV = 0.0f;
            leftUCur = topV;
            widthU = 0.5859375f;
            ownTextureHeight = 0.5859375f;
            pictureCorner = titlePicture->currentVertices;
            *(int *)&pictureCorner->x = *(int *)&pictureX;
            *(int *)&pictureCorner->y = *(int *)&pictureY;
            pictureCorner->z = pictureZ;
            pictureCorner->rhw = 0x3f800000;
            pictureCorner->colour = -0x3f3f3f40;
            pictureCorner->specular = -0x1000000;
            pictureCorner->u = *(int *)&leftUCur;
            pictureCorner->v = *(int *)&topV;
            pictureLowerLeft = titlePicture->currentVertices + 1;
            *(int *)&pictureLowerLeft->x = *(int *)&pictureX;
            pictureLowerLeft->y = pictureY + 161.0f;
            pictureLowerLeft->z = pictureZ;
            pictureLowerLeft->rhw = 0x3f800000;
            pictureLowerLeft->colour = -0x3f3f3f40;
            pictureLowerLeft->specular = -0x1000000;
            pictureLowerLeft->u = *(int *)&leftUCur;
            *(float *)&pictureLowerLeft->v = topV + ownTextureHeight;
            pictureUpperRight = titlePicture->currentVertices + 2;
            pictureUpperRight->x = pictureX + 150.0f;
            *(int *)&pictureUpperRight->y = *(int *)&pictureY;
            pictureUpperRight->z = pictureZ;
            pictureUpperRight->rhw = 0x3f800000;
            pictureUpperRight->colour = -0x3f3f3f40;
            pictureUpperRight->specular = -0x1000000;
            *(float *)&pictureUpperRight->u = leftUCur + widthU;
            pictureUpperRight->v = *(int *)&topV;
            bottomRightPicture = titlePicture->currentVertices + 3;
            bottomRightPicture->x = pictureX + 150.0f;
            bottomRightPicture->y = pictureY + 161.0f;
            bottomRightPicture->z = pictureZ;
            bottomRightPicture->rhw = 0x3f800000;
            bottomRightPicture->colour = -0x3f3f3f40;
            bottomRightPicture->specular = -0x1000000;
            *(float *)&bottomRightPicture->u = leftUCur + widthU;
            *(float *)&bottomRightPicture->v = topV + ownTextureHeight;
        }
    }
}

/* WHAT IT DOES: Chooses the window places of a saved game for the screen size.
 * HOW: Sets the pointer to one of two tables.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00718A4F ff7 SelectSavePreviewLayout */
void SelectSavePreviewLayout(void)
{
    if (isLowResolution != 1) {
        previewWindows = (int)previewWindowRects;
    } else {
        previewWindows = (int)previewWindowRectsLow;
    }
}
