#include "game.h"

/* WHAT IT DOES: Clears the name of a unit and the numbers that are shown in the windows.
 * HOW: Sets the 15 digits of each of the eight numbers to 0 and marks them as not shown.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F7610 ff7 ClearFortNumbers */
void ClearFortNumbers(void)
{
    u16 digit;
    u16 number;

    unitTitleKind = 0;
    unitTitleTens = 0;
    unitTitleOnes = 0;
    unitTitleShown = 0;
    for (number = 0; number < 8; number++) {
        for (digit = 0; digit < 15; digit++) {
            *(int *)((char *)fortNumbers + number * 72 + digit * 4) = 0;
        }
        fortNumbers[number].isShown = 0;
    }
}

/* WHAT IT DOES: Is called after each frame of the fort battle and does nothing.
 * HOW: The body is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F76BE ff7 DoNothingForFortNumbers */
void DoNothingForFortNumbers(void)
{
    int unused;
}

/* WHAT IT DOES: Takes the settings of the fort battle from the saved game, loads its files and
 *      starts it.
 * HOW: Reads the number of the battle, which is 0 when it is 7 or more, the kinds of units that
 *      can be hired and the gil. The battle starts with the placing of the units and music 54.
 * Entry: the graphics record and the options for loading.
 * Exit: nothing. */
/* @implements 0x005F76C6 ff7 SetupFortBattle */
void SetupFortBattle(GraphicsState *graphics, GraphicsLoadOptions *loadOptions)
{
    int *savedMoney;
    u8 battleNumber;
    FortSavedGame *curSave;

    fortModelDivisor = 10;
    fortPhase = 1;
    curSave = (FortSavedGame *)&savedGame;
    battleNumber = curSave->battleNumber;
    fortBattleNumber = battleNumber & 0xff;
    if (fortBattleNumber >= 7) {
        fortBattleNumber = 0;
    }
    fortHireChoice = curSave->hireChoice;
    savedMoney = (int *)((int)curSave + 0xb7c);
    fortMoney = *savedMoney;
    newFortUnit = (NewFortUnit *)newFortUnitRecord;
    fortRequest = 0;
    LoadFortFiles(graphics, loadOptions, 160, 120);
    ClearFortNumbers();
    StartFortBattle();
    PlayFortMusic(20);
}

/* WHAT IT DOES: Writes the result of the fort battle to the saved game for the field script.
 * HOW: Stores the units of both sides that are left, how many enemies were beaten, whether the
 *      battle was lost, and the gil.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F7788 ff7 SaveFortResult */
void SaveFortResult(void)
{
    int *savedMoney;
    FortSavedGame *theSave;

    theSave = (FortSavedGame *)&savedGame;
    theSave->alliesLeft = fortAllyCount;
    theSave->enemiesLeft = fortEnemyCount;
    theSave->enemiesBeaten = *(u8 *)&fortEnemiesSent - fortEnemyCount;
    if (fortRequest == 4) {
        theSave->wasLost = 1;
    } else {
        theSave->wasLost = 0;
    }
    savedMoney = (int *)((int)theSave + 0xb7c);
    *savedMoney = fortMoney;
}

/* WHAT IT DOES: Does what is asked of the fort battle in this frame.
 * HOW: 0 runs one frame. 1 starts the battle anew. 2 changes between the placing of units and
 *      the battle and starts anew. 3 keeps the places of the units and starts the real battle
 *      with them. Any other number, which means the end, stops the music. After a restart the
 *      music is 80 while units are placed and 54 in the battle; after a change of phase it is
 *      the other way round.
 * Entry: the number of the request.
 * Exit: nothing. */
/* @implements 0x005F7803 ff7 RunFortRequest */
void RunFortRequest(s16 request)
{
    switch (request) {
    case 0:
        UpdateFortBattle();
        break;
    case 1:
        StopFortMusic();
        StartFortBattle();
        if (fortPhase == 1) {
            PlayFortMusic(0);
        } else {
            PlayFortMusic(20);
        }
        break;
    case 2:
        StopFortMusic();
        if (fortPhase == 1) {
            fortPhase = 0;
        } else {
            fortPhase = 1;
        }
        StartFortBattle();
        if (fortPhase == 1) {
            PlayFortMusic(20);
        } else {
            PlayFortMusic(0);
        }
        SetFortMessage(12);
        break;
    case 3:
        StopFortMusic();
        SaveFortPlacement();
        PlayFortMusic(0);
        StartFortBattle();
        PlayFortMusic(0);
        break;
    default:
        StopFortMusic();
    }
}

/* WHAT IT DOES: Sets everything to the start of the fort battle.
 * HOW: Clears the counters, the camera and the view, sets the speed to 2, the cursor to the
 *      choice of a unit and the state to the opening move over the map. Then it clears the
 *      field, puts the first units on it and sets up the pictures and the markers. After the
 *      placing was confirmed the phase becomes 2, which takes the kept places.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F78E9 ff7 StartFortBattle */
void StartFortBattle(void)
{
    s16 kind;

    if (fortRequest == 3) {
        fortPhase = 2;
    }
    nextEnemyTime = 0;
    fortWaveValue = nextEnemyTime;
    fortFrameCount = 0;
    fortFrameTime = 0;
    fortMinuteFrames = fortFrameTime;
    fortMinutes = fortMinuteFrames;
    fortWaveTime = 0;
    fortRequest = 0;
    fortOutcome = 0;
    fortUnusedResult = 0;
    fortWarningTime = 0;
    fortOrderMarkTime = 0;
    fortSpeed = 2;
    fortUnitFading = 0;
    fortHireRequest = fortUnitFading;
    fortPoseChanges = fortHireRequest;
    fortFadeSecondBuffer = 0;
    fortFadeFirstBuffer = fortFadeSecondBuffer;
    fortFade = fortFadeFirstBuffer;
    lastFortFade = 0;
    fortAimRange = 0;
    damageNumberAdded = 0;
    nextFortMessage = 0xffff;
    fortCursorHoldTime = 0;
    fortEnemiesSent = 0;
    fortEnemyCount = fortEnemiesSent;
    fortAllyCount = fortEnemyCount;
    fortPictureValue = 0;
    fortLimitGlow = 0;
    fortEnemyAdvance = fortLimitGlow;
    fortCameraPitch = 0;
    fortCameraYaw = 0;
    fortCameraRoll = 0;
    fortUnusedX = 0;
    fortUnusedY = 0;
    fortUnusedZ = 0;
    fortCameraX = 0;
    fortCameraY = 0;
    fortCameraZ = 0;
    fortUnusedScaleX = 0;
    fortUnusedScaleY = 0;
    fortUnusedScaleZ = 256;
    fortUnusedZoom = 256;
    fortAimAngle = 0;
    fortUnusedAngle = 0;
    fortModelScaleX = fortCameraDistance / fortModelDivisor;
    fortModelScaleY = fortCameraDistance / fortModelDivisor;
    fortModelScaleZ = fortCameraDistance / fortModelDivisor;
    fortRepeatTime = 10;
    fortCursorMode = 1;
    fortStateTime = 0;
    fortNotice = fortStateTime;
    fortMessageY = 96;
    fortState = 4;
    fortLastButtons = 0;
    fortPaused = 0;
    fortNoUnit = 0xffff;
    fortTargetUnit = fortNoUnit;
    chosenFortUnit = fortTargetUnit;
    fortCursorMoved = 0;
    fortMapMode = 0;
    fortChoiceScale = 256;
    fortChoiceValue = 0;
    fortUnusedCountB = 0;
    fortUnusedCountA = 0;
    fortUnusedCountC = fortUnusedCountA;
    fortPlaceAllowed = 0;
    hireWheelFirst = fortPlaceAllowed;
    fortHireTurn = 0;
    for (kind = 0; kind < 32; kind++) {
        nextFortUnitNumbers[kind] = 1;
    }
    ClearFortField();
    PlaceFirstFortUnits();
    SetupFortPictures();
    CreateFortMarkers();
    if (fortPhase == 1) {
        SetFortMessage(12);
    } else {
        SetFortMessage(1);
    }
}

/* WHAT IT DOES: Prepares the end of the fort battle.
 * HOW: Silences the four channels, drops the choice of a unit, halts the battle, dims the map
 *      and moves the message window above the screen.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F7C45 ff7 BeginFortEnding */
void BeginFortEnding(void)
{
    PlayFortSound(0, 1);
    PlayFortSound(0, 2);
    PlayFortSound(0, 3);
    PlayFortSound(0, 4);
    chosenFortUnit = 0xffff;
    fortPaused = 1;
    fortStateTime = 0;
    fortMessageY = 0xffe0;
    DimFort();
}

/* WHAT IT DOES: Starts the end of a battle that is won.
 * HOW: Prepares the end, shows message 2 with music 59 and sets the state 12.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F7CA3 ff7 BeginFortVictory */
void BeginFortVictory(void)
{
    BeginFortEnding();
    SetFortMessage(2);
    PlayFortMusic(10);
    fortState = 12;
}

/* WHAT IT DOES: Starts the end of a battle that is lost.
 * HOW: Prepares the end and shows message 7. The last battle, number 6, has music 10, the
 *      others 7. Sets the state 11.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F7CCB ff7 BeginFortDefeat */
void BeginFortDefeat(void)
{
    BeginFortEnding();
    SetFortMessage(7);
    if (fortBattleNumber == 6) {
        PlayFortMusic(11);
    } else {
        PlayFortMusic(12);
    }
    fortState = 11;
}

/* WHAT IT DOES: Does what every frame of the fort battle begins with.
 * HOW: Passes on whether a new number of damage has appeared, takes over the next line of text,
 *      counts the frame twice and moves the brightness of the map on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F7D0B ff7 BeginFortFrame */
void BeginFortFrame(void)
{
    if (damageNumberAdded) {
        damageNumberAdded = 0;
        damageNumberSeen = 1;
    } else {
        damageNumberSeen = 0;
    }
    if (nextFortMessage != -1) {
        fortMessage = nextFortMessage;
        nextFortMessage = 0xffff;
    }
    fortFrameCount++;
    fortFrameTime++;
    UpdateFortBrightness();
}

/* WHAT IT DOES: Runs one frame of the fort battle and finds out whether it has ended.
 * HOW: Enemies come and units can be hired only while nothing else goes on. Units and shots
 *      move in the battle; while units are placed they only play their animations. The battle
 *      is won when no enemy is left on the field. It is lost when the player has no unit left
 *      and less than 400 gil. At the end the panels are drawn. A clock of minutes runs along;
 *      nothing reads it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F7D80 ff7 UpdateFortBattle */
void UpdateFortBattle(void)
{
    BeginFortFrame();
    switch (fortState) {
    case 2:
    case 3:
    case 7:
    case 8:
    case 16:
        break;
    default:
        if (!(fortState | fortPaused) && fortCursorMode <= 1) {
            fortMinuteFrames++;
            if (fortMinuteFrames >= 0xe10) {
                fortMinuteFrames = 0;
                fortMinutes++;
            }
            SendFortEnemies();
            UpdateFortHiring();
        }
        if (fortState != 9 && !fortNotice) {
            if (fortPhase != 1) {
                UpdateFortUnits();
                UpdateFortShots();
            } else {
                AnimateFortUnits();
            }
        }
    }
    if (!fortState && (!fortNotice && fortPhase != 1)) {
        if (!fortEnemyCount && !fortOutcome) {
            fortOutcome = 1;
        }
        if (!fortAllyCount && (!fortOutcome && fortMoney < 400)) {
            fortOutcome = 2;
        }
    }
    if (!fortState && !fortNotice) {
        if (fortOutcome == 1) {
            BeginFortVictory();
        }
        if (fortOutcome == 2) {
            BeginFortDefeat();
        }
    }
    DrawFortPanels();
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F7F08 ff7 DoNothingForFortPanels */
void DoNothingForFortPanels(void)
{
}

/* WHAT IT DOES: Draws the menu of orders with the hand beside the window of the unit.
 * HOW: Each line has a ground in the colour of the side and a word whose place on the sheet is
 *      the number of the order times 16. Without any order only the window of the unit is
 *      drawn.
 * Entry: nothing.
 * Exit: always 0. */
/* @implements 0x005F7F0D ff7 DrawFortOrderMenu */
int DrawFortOrderMenu(void)
{
    if (!fortOrderCount) {
        DrawFortUnitWindow(-40, 16);
        return 0;
    }
    DrawFortPicture(6, fortHandOffsetX + 56, fortHandOffsetY + 16);
    DrawFortUnitWindow(-40, 16);
    SetFortPictureSource(11, 192, fortOrderFirst * 16);
    DrawFortPicture(11, 64, 16);
    SetFortPicturePalette(14, fortChosenSide + 2);
    DrawFortPicture(14, 56, 16);
    if (fortOrderCount == 1) {
        return 0;
    }
    SetFortPictureSource(12, 192, fortOrderSecond * 16);
    DrawFortPicture(12, 64, 32);
    SetFortPicturePalette(15, fortChosenSide + 2);
    DrawFortPicture(15, 56, 32);
    if (fortOrderCount == 2) {
        return 0;
    }
    SetFortPictureSource(13, 192, fortOrderThird * 16);
    DrawFortPicture(13, 64, 48);
    SetFortPicturePalette(16, fortChosenSide + 2);
    DrawFortPicture(16, 56, 48);
    return 0;
}

/* WHAT IT DOES: Draws the window of the chosen unit: name, health and three signs for what it
 *      does.
 * HOW: The signs stand for walking, fighting and healing; each takes palette 0 when the bit is
 *      set and 1 when it is not. The ground has the colour of the side.
 * Entry: x and y of the window, counted from the place of the panel.
 * Exit: nothing. */
/* @implements 0x005F8061 ff7 DrawFortUnitWindow */
void DrawFortUnitWindow(s16 windowX, s16 windowY)
{
    u16 idleBits;

    idleBits = -fortUnits[chosenFortUnit].actionFlags;
    idleBits--;
    DrawFortUnitTitle(windowX + fortSignOrigin->x, windowY + fortSignOrigin->y + 2);
    DrawFortNumber(windowX + fortSignOrigin->x + 10, windowY + fortSignOrigin->y + 21, 2);
    SetFortPicturePalette(22, idleBits & 1);
    DrawFortPicture(22, windowX, windowY + 32);
    idleBits = idleBits >> 1;
    SetFortPicturePalette(23, idleBits & 1);
    DrawFortPicture(23, windowX + 16, windowY + 32);
    idleBits = idleBits >> 1;
    SetFortPicturePalette(24, idleBits & 1);
    DrawFortPicture(24, windowX + 32, windowY + 32);
    SetFortPicturePalette(4, fortChosenSide + 2);
    DrawFortPicture(4, windowX, windowY);
}

/* WHAT IT DOES: Draws the map and runs one frame of the fort battle's panels and pictures over
 *      the field.
 * HOW: Works out the place of the panel and moves two counters. What is drawn then depends on
 *      the state in fortState and on fortCursorMode: the message at the end, the pause, the
 *      cursor, the window of the chosen unit with its markers, or the orders. The value for the
 *      side of the chosen unit becomes 0 when the unit has a number below 20, and 1 when it has
 *      a higher one. At last come the status, the numbers of damage and the explosions.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x005F81BA ff7 DrawFortPanels */
void DrawFortPanels(void)
{
    HoldFortView();
    switch (fortMapMode) {
    case 0:
    case 1:
        DrawFortMap();
        break;
    case 3:
        DrawFortMap();
    }
    DrawFortLimitLine();
    HideFortMarkers();
    if (!fortDrawBuffer) {
        fortBufferY = 248;
    } else {
        fortBufferY = 8;
    }
    fortPanelX = fortCursorX;
    fortPanelY = fortCursorY;
    if (fortPanelX - fortViewX < 40) {
        fortPanelX = fortViewX + 40;
    }
    if (fortPanelX - fortViewX > 200) {
        fortPanelX = fortViewX + 200;
    }
    if (fortPanelY - fortViewY >= 160) {
        fortPanelY -= 112;
    }
    fortPanelX = fortViewX + 198;
    fortPanelY = fortViewY - 14;
    if (fortWarningTime >= 16) {
        fortWarningTime = -1;
    }
    fortWarningTime++;
    if (fortOrderMarkTime) {
        fortOrderMarkTime--;
        DrawFortPicture(10, 0xffff, 0xffe8);
    }
    switch (fortState) {
    case 11:
        if (fortMessageY == 64) {
            DrawFortButtonPrompt(79);
        }
        DrawFortMessage(fortMessageY);
        break;
    case 12:
        DrawFortMessage(fortMessageY);
        break;
    case 4:
        if (fortPhase != 1) {
            DrawFortMessage(fortMessageY);
        }
    }
    if (fortState == 9) {
        if (fortFrameTime & 0x20) {
            fortPauseSignX = fortViewX + 136;
            fortPauseSignY = fortViewY + 104;
            DrawFortPicture(44, 0xffff, 0);
        }
        DrawFortStatus();
        DrawDamageNumbers();
    } else {
        SetFortPictureSource(1, 32, 48);
        switch ((u32)fortCursorMode) {
        case 0:
            break;
        case 1:
            if (!fortOutcome && (fortState != 10 && fortState != 14)) {
                if (chosenFortUnit != -1) {
                    if (!fortUnits[chosenFortUnit].flags || fortUnits[chosenFortUnit].fadeTime) {
                        chosenFortUnit = 0xffff;
                    } else if (!fortNotice) {
                        if (chosenFortUnit >= 20) {
                            fortChosenSide = 1;
                        } else {
                            fortChosenSide = 0;
                        }
                        DrawFortUnitWindow(-40, 16);
                        PlaceFortMarkers();
                    }
                } else if (fortState == 5 || fortState == 6) {
                    PlaceFortMarkers();
                } else {
                    if (!fortPlaceAllowed) {
                        fortForbiddenOrigin = (int)&fortCursorX;
                        DrawFortPicture(5, 0xfffc, 0xffe0);
                    }
                    DrawFortPicture(1, 0xfffc, 0xffe0);
                }
            }
            break;
        case 2:
            if (!fortOutcome) {
                if (chosenFortUnit >= 20) {
                    fortChosenSide = 1;
                } else {
                    fortChosenSide = 0;
                }
                PlaceFortMarkers();
                DrawFortOrderMenu();
            }
            break;
        case 3:
            if (fortState != 15) {
                if (!fortPlaceAllowed) {
                    fortForbiddenOrigin = (int)&fortTargetX;
                    DrawFortPicture(5, 0xfffc, 0xffe0);
                }
                SetFortPictureSource(9, 144, fortOrder * 16);
                DrawFortPicture(9, 14, 0xffe0);
                DrawFortPicture(46, 0xfffc, 0xffe0);
            } else if (chosenFortUnit != -1) {
                if (chosenFortUnit >= 20) {
                    fortChosenSide = 1;
                } else {
                    fortChosenSide = 0;
                }
                DrawFortUnitWindow(-40, 16);
                PlaceFortMarkers();
            }
        }
        DrawFortStatus();
        DrawDamageNumbers();
    }
    fortDrawDepth = 0;
    UpdateFortExplosions();
}

/* WHAT IT DOES: Draws the message window with its line of text.
 * HOW: Sets the window to 256 by 32 and draws the text over it; the text is one of the pictures
 *      from 75 on. Draws nothing when no line is set. Notes the height that was given.
 * Entry: the height of the window; the window itself is drawn at fortMessageY.
 * Exit: nothing. */
/* @implements 0x005F8654 ff7 DrawFortMessage */
void DrawFortMessage(s16 windowY)
{
    int textPicture;

    fortMessageStop = windowY;
    fortWindowX = fortViewX + 32;
    fortWindowY = fortViewY + fortMessageY + (-8);
    fortTextX = fortViewX + 32;
    fortTextY = fortViewY + fortMessageY + 6;
    fortTextWidth = 256;
    fortWindowWidth = fortTextWidth;
    fortWindowHeight = 32;
    fortTextHeight = 16;
    if (fortMessage < 0) {
    } else {
        SetFortPictureSource(17, 0, 136);
        textPicture = fortMessage + 75;
        fortPictures[textPicture].x = fortViewX + 32;
        fortPictures[textPicture].y = fortViewY + fortMessageY + 6;
        DrawFortPicture(textPicture, 0xffff, 0);
        DrawFortPicture(17, 0xffff, 0);
    }
}

/* WHAT IT DOES: Draws the blinking sign that asks for a button.
 * HOW: Two small pictures beside each other change their places on the sheet every 16 frames.
 * Entry: the height on the screen.
 * Exit: nothing. */
/* @implements 0x005F876F ff7 DrawFortButtonPrompt */
void DrawFortButtonPrompt(s16 promptY)
{
    if (fortFrameTime >> 4 & 1) {
        SetFortPictureSource(21, 240, 168);
    } else {
        SetFortPictureSource(21, 240, 184);
    }
    if (fortFrameTime >> 4 & 1) {
        SetFortPictureSource(51, 224, 184);
    } else {
        SetFortPictureSource(51, 224, 168);
    }
    fortPromptLeftX = fortViewX + 136;
    fortPromptLeftY = fortViewY + promptY;
    DrawFortPicture(21, 0xffff, 0);
    fortPromptRightX = fortViewX + 152;
    fortPromptRightY = fortViewY + promptY;
    DrawFortPicture(51, 0xffff, 0);
}

/* WHAT IT DOES: Draws the gauge, the numbers of units, the speed, the notices, the windows of
 *      the ring and the question that starts the battle.
 * HOW: In the battle the gauge at the left grows with the way the enemy has come, in up to six
 *      pieces of 16; from 88 on a warning blinks, with a sound that is only started when the
 *      counter is a multiple of 8. A notice halts the battle, dims the map and goes away by
 *      itself after 480 frames. With the ring open it draws gil, price, name, health, attack
 *      and range with the picture of the unit. While units are placed it shows either the
 *      question with its two answers or the message at the lower edge.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F8863 ff7 DrawFortStatus */
void DrawFortStatus(void)
{
    s16 gaugeLeft;

    if (fortPhase != 1 && fortState != 14) {
        if (fortEnemyAdvance >= 88 && (!fortOutcome && fortWarningTime & 8)) {
            if (!(fortWarningTime & 7)) {
                PlayFortSound(222, 1);
            }
            fortWarningX = fortViewX + 12;
            fortWarningY = fortViewY + 83;
            DrawFortPicture(30, 0xffff, 0);
        }
        fortGaugeX = fortViewX + 12;
        fortGaugeY = fortViewY + 80;
        DrawFortPicture(27, 0xffff, 0);
        fortAllyPanelX = fortViewX + 16;
        fortAllyPanelY = fortViewY + 66;
        DrawFortPicture(28, 0xffff, 0);
        fortEnemyPanelX = fortViewX + 16;
        fortEnemyPanelY = fortViewY + 181;
        DrawFortPicture(29, 0xffff, 0);
        DrawFortUnitCounts(fortViewX + 16, fortViewY + 66, fortViewX + 16, fortViewY + 189);
        fortGaugePart1X = fortViewX + 12;
        fortGaugePart2X = fortViewX + 12;
        fortGaugePart3X = fortViewX + 12;
        fortGaugePart4X = fortViewX + 12;
        fortGaugePart5X = fortViewX + 12;
        fortGaugeTipX = fortViewX + 12;
        gaugeLeft = fortEnemyAdvance;
        if (gaugeLeft >= 16) {
            SetFortPictureSource(31, 16, 32);
            DrawFortPictureAtHeight(31, 163);
            SetFortPictureSource(36, 16, 16);
            DrawFortPictureAtHeight(36, 179 - gaugeLeft);
        } else {
            if (gaugeLeft >= 2) {
                SetFortPictureSource(31, 16, 47);
                DrawFortPictureAtHeight(31, 178);
            }
            SetFortPictureSource(36, 16, gaugeLeft);
            DrawFortPictureAtHeight(36, 163);
        }
        gaugeLeft -= 16;
        if (gaugeLeft >= 16) {
            DrawFortPictureAtHeight(32, 179 - gaugeLeft);
        }
        gaugeLeft -= 16;
        if (gaugeLeft >= 16) {
            DrawFortPictureAtHeight(33, 179 - gaugeLeft);
        }
        gaugeLeft -= 16;
        if (gaugeLeft >= 16) {
            DrawFortPictureAtHeight(34, 179 - gaugeLeft);
        }
        gaugeLeft -= 16;
        if (gaugeLeft >= 16) {
            DrawFortPictureAtHeight(35, 179 - gaugeLeft);
        }
        if (fortSpeed >= 2) {
            SetFortPicturePalette(53, 0);
        } else {
            SetFortPicturePalette(53, 2);
        }
        if (fortSpeed >= 3) {
            SetFortPicturePalette(54, 0);
        } else {
            SetFortPicturePalette(54, 2);
        }
        if (fortSpeed >= 4) {
            SetFortPicturePalette(55, 0);
        } else {
            SetFortPicturePalette(55, 2);
        }
        DrawFortPictureAt(56, 272, 136);
        DrawFortPictureAt(52, 280, 176);
        DrawFortPictureAt(53, 280, 168);
        DrawFortPictureAt(54, 280, 160);
        DrawFortPictureAt(55, 280, 152);
        DrawFortPictureAt(57, 272, 184);
    }
    if (fortNotice) {
        if (!fortPaused) {
            fortPaused++;
            DimFort();
        }
        if (fortState != 17) {
            DrawFortButtonPrompt(63);
        }
        fortNoticeWindowX = fortViewX + 32;
        fortNoticeWindowY = fortViewY + fortMessageY + (-24);
        DrawFortUnitTitle(fortViewX + 32, fortViewY + fortMessageY + (-21));
        DrawFortPicture(19, 0xffff, 0);
        DrawFortMessage(48);
        fortStateTime++;
        if (fortStateTime >= 480) {
            fortNotice = 0;
            fortPaused = 0;
            BrightenFort();
            SetFortUnitTitle(fortUnits[chosenFortUnit].kind, chosenFortUnit);
        }
    }
    if (fortState == 7) {
        DrawFortNumber(fortViewX + 136, fortViewY + 21, 0);
        DrawFortNumber(fortViewX + 136, fortViewY + 33, 1);
        fortWindowX = fortViewX + 104;
        fortWindowY = fortViewY + 16;
        fortWindowWidth = 112;
        fortWindowHeight = 32;
        SetFortPictureSource(17, 0, 200);
        DrawFortPicture(17, 0xffff, 0);
        DrawFortUnitTitle(fortViewX + 64, fortViewY + 141);
        hireHealthX = fortViewX + 100 - hireHealthShift + 32;
        hireHealthY = fortViewY + 159;
        DrawFortNumber(hireHealthX, hireHealthY, 2);
        hireAttackX = fortViewX + 104 - hireAttackShift + 32;
        hireAttackY = fortViewY + 172;
        DrawFortNumber(hireAttackX, hireAttackY, 3);
        hireRangeX = fortViewX + 132;
        hireRangeY = fortViewY + 185;
        DrawFortNumber(hireRangeX, hireRangeY, 4);
        if (hirePictureKind != -1) {
            fortPictures[hirePictureKind + 130].x = fortViewX + 166;
            fortPictures[hirePictureKind + 130].y = fortViewY + 170;
            DrawFortPicture(hirePictureKind + 130, 0xffff, 0);
        }
        hireWindowTopX = fortViewX + 64;
        hireWindowTopY = fortViewY + 136;
        DrawFortPicture(37, 0xffff, 0);
        hireWindowLowX = fortViewX + 64;
        hireWindowLowY = fortViewY + 168;
        DrawFortPicture(38, 0xffff, 0);
        hirePictureWindowX = fortViewX + 160;
        hirePictureWindowY = fortViewY + 136;
        DrawFortPicture(47, 0xffff, 0);
        gaugeLeft = fortFrameTime >> 3 & 3;
        if (gaugeLeft == 3) {
            gaugeLeft = 1;
        }
        SetFortPictureSource(58, 96, gaugeLeft * 32 + 16);
        hireArrowX = fortViewX + 144;
        hireArrowY = fortViewY + 100;
        DrawFortPicture(58, 0xffff, 0);
    } else if (fortPhase == 1) {
        if (fortState == 10) {
            fortHandOrigin = 0;
            DrawFortPicture(6, 0xffff, 0);
            fortHandOrigin = (int)&fortPanelX;
            fortQuestionX = fortViewX + 28;
            fortQuestionY = fortViewY + 64;
            fortQuestionOrigin = 0;
            DrawFortPicture(49, 0xffff, 0);
            fortStartAnswerX = fortViewX + 64;
            fortStartAnswerY = fortViewY + 75;
            fortStayAnswerX = fortViewX + 64;
            fortStayAnswerY = fortViewY + 89;
            DrawFortPicture(42, 0xffff, 0);
            DrawFortPicture(43, 0xffff, 0);
            DrawFortMessage(48);
            fortMessageY = fortMessageStop;
        } else {
            if (fortBrightness > 8) {
                DrawFortButtonPrompt(192);
            }
            if (!fortHireRequest || fortState != 7) {
                if (fortBrightness > 8) {
                    DrawFortMessage(176);
                } else {
                    fortMessageStop = 176;
                }
                fortMessageY = fortMessageStop;
            }
        }
    }
}

/* WHAT IT DOES: Draws a picture at a given height of the screen.
 * HOW: Keeps the place from the left the picture has.
 * Entry: the number of the picture and the height on the screen.
 * Exit: nothing. */
/* @implements 0x005F9229 ff7 DrawFortPictureAtHeight */
void DrawFortPictureAtHeight(s16 picture, s16 screenY)
{
    fortPictures[picture].y = fortViewY + screenY;
    DrawFortPicture(picture, 0xffff, 0);
}

/* WHAT IT DOES: Draws a picture at a place on the screen.
 * HOW: Adds the place of the view, since pictures are placed on the map.
 * Entry: the number of the picture and its place on the screen.
 * Exit: nothing. */
/* @implements 0x005F925E ff7 DrawFortPictureAt */
void DrawFortPictureAt(s16 picture, s16 screenX, s16 screenY)
{
    fortPictures[picture].x = fortViewX + screenX;
    fortPictures[picture].y = fortViewY + screenY;
    DrawFortPicture(picture, 0xffff, 0);
}

/* WHAT IT DOES: Sets the cursor to the middle and fills the records of all pictures of the fort
 *      battle.
 * HOW: Pictures 1 to 58 are set one by one. After them come 16 small digits from 59, 19 lines
 *      of text from 75, 24 names of units from 95, 14 pictures of units from 130, 10 large
 *      digits from 145 and 14 small signs from 155. The places of the 14 pictures of units on
 *      their sheet stand in a list of column and row, in steps of 16.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F92AF ff7 SetupFortPictures */
void SetupFortPictures(void)
{
    u8 myPortraitPlaces[4];
    u8 places2To3Used[4];
    u8 places4To5[4];
    u8 fourthPlaces[4];
    u8 onePlaces8To9[4];
    u8 myPlaces10To11[4];
    u8 seventhPlaces[4];
    int entry;
    int portraitY;
    int portraitX;

    myPortraitPlaces[0] = 10;
    myPortraitPlaces[1] = 6;
    myPortraitPlaces[2] = 0;
    myPortraitPlaces[3] = 0;
    places2To3Used[0] = 0;
    places2To3Used[1] = 2;
    places2To3Used[2] = 0;
    places2To3Used[3] = 4;
    places4To5[0] = 0;
    places4To5[1] = 6;
    places4To5[2] = 5;
    places4To5[3] = 0;
    fourthPlaces[0] = 5;
    fourthPlaces[1] = 2;
    fourthPlaces[2] = 5;
    fourthPlaces[3] = 4;
    onePlaces8To9[0] = 5;
    onePlaces8To9[1] = 6;
    onePlaces8To9[2] = 10;
    onePlaces8To9[3] = 6;
    myPlaces10To11[0] = 10;
    myPlaces10To11[1] = 6;
    myPlaces10To11[2] = 10;
    myPlaces10To11[3] = 6;
    seventhPlaces[0] = 10;
    seventhPlaces[1] = 0;
    seventhPlaces[2] = 10;
    seventhPlaces[3] = 2;
    fortCursorX = fortViewX + 152;
    fortCursorY = fortViewY + 96;
    SetupFortPicture(1, 32, 32, 0, 48, 6, 0, (int)&fortCursorX, 2, 0x3e19999a);
    SetupFortPicture(2, 96, 16, 160, 0, 7, 0, (int)&fortPanelX, 1, 0x3f000000);
    SetupFortPicture(3, 96, 16, 0, 208, 0, 0, (int)&fortPanelX, 2, 0x3f000000);
    SetupFortPicture(4, 96, 48, 0, 0, 2, 1, (int)&fortPanelX, 1, 0x3f000000);
    SetupFortPicture(5, 32, 32, 64, 48, 6, 0, (int)&fortCursorX, 2, 0x3dcccccd);
    SetupFortPicture(6, 16, 16, 208, 120, 0, 0, (int)&fortPanelX, 1, 0x3e19999a);
    SetupFortPicture(7, 16, 16, 0, 48, 6, 0, (int)&fortTargetX, 2, 0x3e19999a);
    SetupFortPicture(9, 48, 16, 160, 8, 0, 0, (int)&fortTargetX, 2, 0x3e99999a);
    SetupFortPicture(10, 16, 32, 32, 80, 6, 0, (int)&fortTargetX, 2, 0x3e99999a);
    SetupFortPicture(11, 48, 16, 0, 0, 7, 0, (int)&fortPanelX, 2, 0x3f000000);
    SetupFortPicture(12, 48, 16, 0, 0, 7, 0, (int)&fortPanelX, 2, 0x3f000000);
    SetupFortPicture(13, 48, 16, 0, 0, 7, 0, (int)&fortPanelX, 2, 0x3f000000);
    SetupFortPicture(14, 64, 16, 96, 0, 2, 1, (int)&fortPanelX, 1, 0x3f000000);
    SetupFortPicture(15, 64, 16, 96, 0, 2, 1, (int)&fortPanelX, 1, 0x3f000000);
    SetupFortPicture(16, 64, 16, 96, 0, 2, 1, (int)&fortPanelX, 1, 0x3f000000);
    SetupFortPicture(17, 256, 32, 0, 136, 2, 1, 0, 1, 0x3ecccccd);
    SetupFortPicture(18, 256, 16, 0, 224, 7, 0, 0, 2, 0x3e99999a);
    SetupFortPicture(19, 128, 32, 0, 112, 2, 1, 0, 1, 0x3f000000);
    SetupFortPicture(20, 96, 16, 160, 0, 7, 0, 0, 1, 0x3e99999a);
    SetupFortPicture(21, 16, 16, 240, 112, 5, 0, 0, 1, 0x3e4ccccd);
    SetupFortPicture(22, 16, 16, 128, 120, 0, 0, (int)&fortPanelX, 1, 0x3e99999a);
    SetupFortPicture(23, 16, 16, 144, 120, 0, 0, (int)&fortPanelX, 1, 0x3e99999a);
    SetupFortPicture(24, 16, 16, 160, 120, 0, 0, (int)&fortPanelX, 1, 0x3e99999a);
    SetupFortPicture(25, 16, 16, 176, 120, 0, 0, (int)&fortPanelX, 1, 0x3e99999a);
    SetupFortPicture(26, 16, 16, 192, 120, 0, 0, (int)&fortPanelX, 1, 0x3e99999a);
    SetupFortPicture(27, 16, 112, 0, 16, 0, 0, 0, 2, 0x3e4ccccd);
    SetupFortPicture(28, 32, 16, 32, 16, 0, 0, 0, 2, 0x3e800000);
    SetupFortPicture(29, 32, 16, 32, 32, 0, 0, 0, 2, 0x3e4ccccd);
    SetupFortPicture(30, 48, 16, 32, 0, 0, 0, 0, 2, 0x3e3851ec);
    SetupFortPicture(31, 16, 16, 16, 32, 0, 0, 0, 2, 0x3e99999a);
    SetupFortPicture(32, 16, 16, 16, 24, 0, 0, 0, 2, 0x3e99999a);
    SetupFortPicture(33, 16, 16, 16, 24, 0, 0, 0, 2, 0x3e99999a);
    SetupFortPicture(34, 16, 16, 16, 24, 0, 0, 0, 2, 0x3e99999a);
    SetupFortPicture(35, 16, 16, 16, 24, 0, 0, 0, 2, 0x3e99999a);
    SetupFortPicture(36, 16, 16, 16, 16, 0, 0, 0, 2, 0x3e99999a);
    SetupFortPicture(37, 96, 32, 0, 168, 2, 1, 0, 1, 0x3f000000);
    SetupFortPicture(38, 96, 32, 96, 168, 2, 1, 0, 1, 0x3f000000);
    SetupFortPicture(39, 32, 16, 96, 192, 0, 0, 0, 2, 0x3f000000);
    SetupFortPicture(40, 32, 16, 96, 208, 0, 0, 0, 2, 0x3f000000);
    SetupFortPicture(41, 32, 16, 96, 224, 0, 0, 0, 2, 0x3f000000);
    SetupFortPicture(42, 40, 16, 0, 224, 0, 0, 0, 5, 0x3e99999a);
    SetupFortPicture(43, 40, 16, 40, 224, 0, 0, 0, 5, 0x3e99999a);
    SetupFortPicture(44, 48, 16, 0, 128, 7, 0, 0, 2, 0x3e99999a);
    SetupFortPicture(45, 64, 32, 0, 144, 258, 1, 0, 2, 0x3e99999a);
    SetupFortPicture(46, 32, 32, 32, 80, 6, 0, (int)&fortTargetX, 2, 0x3e4ccccd);
    SetupFortPicture(47, 96, 64, 0, 48, 2, 1, 0, 1, 0x3f73b646);
    SetupFortPicture(48, 80, 32, 0, 192, 0, 0, 0, 2, 0x3f000000);
    SetupFortPicture(49, 96, 48, 96, 64, 2, 1, 0, 1, 0x3f000000);
    SetupFortPicture(50, 16, 16, 0, 224, 0, 0, 0, 1, 0x3f000000);
    SetupFortPicture(51, 16, 16, 224, 112, 5, 0, 0, 1, 0x3e4ccccd);
    SetupFortPicture(52, 16, 16, 240, 120, 0, 0, 0, 1, 0x3e4ccccd);
    SetupFortPicture(53, 16, 16, 240, 120, 0, 0, 0, 1, 0x3e4ccccd);
    SetupFortPicture(54, 16, 16, 240, 120, 0, 0, 0, 1, 0x3e4ccccd);
    SetupFortPicture(55, 16, 16, 240, 120, 0, 0, 0, 1, 0x3e4ccccd);
    SetupFortPicture(56, 48, 16, 208, 80, 0, 0, 0, 1, 0x3e4ccccd);
    SetupFortPicture(57, 48, 16, 208, 96, 0, 0, 0, 1, 0x3e4ccccd);
    SetupFortPicture(58, 32, 32, 96, 16, 6, 0, 0, 2, 0x3e4ccccd);
    for (entry = 0; entry < 16; entry++) {
        SetupFortPicture(entry + 59, 8, 8, entry * 8 + 128, 16, 0, 0, 0, 6, 0x3e99999a);
    }
    for (entry = 0; entry < 14; entry++) {
        portraitX = *(u8 *)((char *)myPortraitPlaces + entry * 2) * 16;
        portraitY = *(u8 *)((char *)myPortraitPlaces + entry * 2 + 1) * 16 * 16 / 8 / 2;
        SetupFortPicture(entry + 130, 80, 32, portraitX, portraitY, 0, 0, 0, 8, 0x3e99999a);
    }
    for (entry = 0; entry < 24; entry++) {
        SetupFortPicture(entry + 95, 64, 16, entry / 6 * 64, entry % 6 * 16 + 32, 0, 0, 0, 6, 0x3e99999a);
    }
    for (entry = 0; entry < 10; entry++) {
        SetupFortPicture(entry + 145, 8, 16, entry * 8 + 128, 0, 0, 0, 0, 6, 0x3e99999a);
    }
    for (entry = 0; entry < 14; entry++) {
        SetupFortPicture(entry + 155, 8, 7, entry * 8 + 128, 25, 0, 0, 0, 6, 0x3e99999a);
    }
    for (entry = 0; entry < 19; entry++) {
        if (entry < 16) {
            SetupFortPicture(entry + 75, 256, 16, 0, entry * 16, 0, 0, 0, 5, 0x3e99999a);
        } else {
            switch (entry) {
            case 16:
                SetupFortPicture(entry + 75, 256, 16, 0, 16, 0, 0, 0, 7, 0x3e99999a);
                break;
            case 17:
                SetupFortPicture(entry + 75, 256, 16, 0, 32, 0, 0, 0, 7, 0x3e99999a);
                break;
            case 18:
                SetupFortPicture(entry + 75, 256, 16, 0, 128, 0, 0, 0, 7, 0x3e99999a);
            }
        }
    }
}

/* WHAT IT DOES: Draws the numbers of the units on both sides.
 * HOW: Each has two digits; a ten of 0 is left out.
 * Entry: the places on the map of the player's number and of the enemy's number.
 * Exit: nothing. */
/* @implements 0x005F9D79 ff7 DrawFortUnitCounts */
void DrawFortUnitCounts(int allyX, s16 allyY, int enemyX, s16 enemyY)
{
    if (allyCountShown) {
        if (allyCountTens) {
            fortPictures[allyCountTens + 59].x = allyX;
            fortPictures[allyCountTens + 59].y = allyY;
            DrawFortPicture(allyCountTens + 59, 0xffff, 0);
        }
        fortPictures[allyCountOnes + 59].x = allyX + 8;
        fortPictures[allyCountOnes + 59].y = allyY;
        DrawFortPicture(allyCountOnes + 59, 0xffff, 0);
    }
    if (enemyCountShown) {
        if (enemyCountTens) {
            fortPictures[enemyCountTens + 59].x = enemyX;
            fortPictures[enemyCountTens + 59].y = enemyY;
            DrawFortPicture(enemyCountTens + 59, 0xffff, 0);
        }
        fortPictures[enemyCountOnes + 59].x = enemyX + 8;
        fortPictures[enemyCountOnes + 59].y = enemyY;
        DrawFortPicture(enemyCountOnes + 59, 0xffff, 0);
    }
}

/* WHAT IT DOES: Draws one of the numbers of the windows.
 * HOW: Digits are 8 wide. Zeros in front of the first digit are left out, but the last one is
 *      always drawn. Values of 16 and more are signs from another set of pictures. A blank has
 *      the value 255 and leads to a record far behind those that are set up.
 * Entry: the place on the map and which number.
 * Exit: nothing. */
/* @implements 0x005F9EC6 ff7 DrawFortNumber */
void DrawFortNumber(int mapX, int mapY, int number)
{
    int started;
    u16 digit;
    int isDrawn;

    started = 0;
    if (fortNumbers[number].isShown) {
        for (digit = 0; digit < fortNumbers[number].digitCount; digit++) {
            isDrawn = *(int *)((char *)fortNumbers + number * 72 + digit * 4) || (digit == fortNumbers[number].digitCount - 1 || started);
            if (isDrawn) {
                if (*(int *)((char *)fortNumbers + number * 72 + digit * 4) < 16) {
                    fortPictures[*(int *)((char *)fortNumbers + number * 72 + digit * 4) + 59].x = mapX + digit * 8;
                    fortPictures[*(int *)((char *)fortNumbers + number * 72 + digit * 4) + 59].y = mapY;
                    DrawFortPicture(*(int *)((char *)fortNumbers + number * 72 + digit * 4) + 59, 0xffff, 0);
                    started = 1;
                } else {
                    fortPictures[*(int *)((char *)fortNumbers + number * 72 + digit * 4) + 27].x = mapX + digit * 8;
                    fortPictures[*(int *)((char *)fortNumbers + number * 72 + digit * 4) + 27].y = mapY;
                    DrawFortPicture(*(int *)((char *)fortNumbers + number * 72 + digit * 4) + 27, 0xffff, 0);
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the name of a unit and its number, three pictures side by side.
 * HOW: Does nothing while unitTitleShown is 0. Each picture starts where the one before it
 *      ends: the place is the sum of the widths so far, plus 8. The numbers of the pictures
 *      come from unitTitleKind, unitTitleTens and unitTitleOnes.
 * Entry: x and y of the row.
 * Exit: nothing; the places in the three picture records are changed. */
/* @implements 0x005FA0A2 ff7 DrawFortUnitTitle */
void DrawFortUnitTitle(int mapX, int mapY)
{
    if (unitTitleShown) {
        fortPictures[unitTitleKind + 95].x = mapX + 8;
        fortPictures[unitTitleKind + 95].y = mapY + 4;
        DrawFortPicture(unitTitleKind + 95, 0xffff, 0);
        fortPictures[unitTitleTens + 145].x = mapX + fortPictures[unitTitleKind + 95].width + 8;
        fortPictures[unitTitleTens + 145].y = mapY + 4;
        DrawFortPicture(unitTitleTens + 145, 0xffff, 0);
        fortPictures[unitTitleOnes + 145].x = mapX + 8 + fortPictures[unitTitleKind + 95].width + fortPictures[unitTitleTens + 145].width;
        fortPictures[unitTitleOnes + 145].y = mapY + 4;
        DrawFortPicture(unitTitleOnes + 145, 0xffff, 0);
    }
}
