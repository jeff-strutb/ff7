#include "game.h"

/* WHAT IT DOES: Starts the submarine game: loads its pictures and sounds, makes its drawing
 *      lists and sets up the stage that is asked for.
 * HOW: Clears the state, takes the number of the stage, opens sub.lgp and makes five kinds of
 *      drawing lists for the pictures, each once for the whole small picture and once for each
 *      quarter of the big one, then the lists for ground, lines, models, mines and torpedoes.
 *      Loads eight sounds, starts the noises and the music, and places the player, the enemies
 *      and the mines, of which there are 500 at most. The first frame is worked out here
 *      already. Last come the clocks: the time limit of the stage, and 15 seconds for the
 *      messages at the end, or 20 outside the story.
 * Entry: the graphics record.
 * Exit: nothing; the game is ready for its first frame. */
/* @implements 0x007731E0 ff7 StartSubmarine */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StartSubmarine(GraphicsState *graphics)
{
    int messageTime;
    int theWallOptions[11];
    int wallState;
    int thisUnusedBuffer[17];
    int helpOptionsHeld[9];
    int theHelpFolder;
    int not_used_buffer[7];
    int helpInArchive;
    int helpArchiveNow;
    int helpNameRoutineVal;
    int spare_here[8];
    int helpBitsCur;
    int ownGroundOptions[11];
    int groundStateNow;
    int unused_room[17];
    int flatOptionsRoom[11];
    int ownFlatState;
    int notUsedArea[17];
    int curFlatCutOptions[11];
    int one_flat_cut_state;
    int ownNotUsed[17];
    int myHudOptions[9];
    int hud_folder_cur;
    int spareUsed[7];
    int hud_in_archive_var;
    int hudArchiveVal;
    int myHudNameRoutine;
    int notUsed[8];
    int hudBits;
    int groundCutOptionsHeld[11];
    int groundCutState;
    int unusedHere[17];
    int hullBarOptions[29];
    int mineOptions[11];
    int oneMineState;
    int unusedStore[17];
    int thisTorpedoOptions[29];
    int curModelOptions[11];
    int theModelState;
    int spare[17];
    int curLineOptions[11];
    int lineState;
    int thisNotUsed[17];
    int markerOptionsHeld[9];
    int markerFolderKept;
    int spareHeld[7];
    int marker_in_archive_held;
    int oneMarkerArchive;
    int markerNameRoutineWord;
    int curSpare[8];
    int markerBitsWord;
    int thisTraceOptions[9];
    int traceFolder;
    int thisUnused[7];
    int traceInArchiveKept;
    int traceArchiveVal;
    int myTraceNameRoutine;
    int unused[8];
    int oneTraceBits;
    int redScreenOptions[29];
    int path[64];
    int message_options_used[9];
    int oneMessageFolder;
    int unusedUsed[7];
    int messageInArchive;
    int message_archive;
    int theMessageNameRoutine;
    int unusedNow[8];
    int messageBits;

    LogText("----- Submarine Mini Game BEGIN -----\n");
    InitSubmarineGame();
    subStage = subStageAsked;
    SetProjection(0x42340000, 0x40400000, 0x47800000, 0, 0, 640.0f, 480.0f, graphics);
    PsxSetColumnOrder(1);
    SetSourceConversion(0);
    strcpy((char *)path, (const char *)GetSubmarinePath());
    strcat((char *)path, (const char *)"sub.lgp");
    OpenArchive((char *)path, 17);
    InitBlendLoadOptions(1, (GraphicsLoadOptions *)myHudOptions);
    hud_in_archive_var = 1;
    hudArchiveVal = 17;
    myHudNameRoutine = 0;
    hud_folder_cur = (int)subHudFolder;
    myHudOptions[0] |= 0x10;
    hudBits |= 0x20;
    InitBlendLoadOptions(1, (GraphicsLoadOptions *)helpOptionsHeld);
    helpInArchive = 1;
    helpArchiveNow = 17;
    helpNameRoutineVal = 0;
    theHelpFolder = (int)subHelpFolder;
    helpOptionsHeld[0] |= 0x10;
    helpBitsCur |= 0x20;
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)message_options_used);
    messageInArchive = 1;
    message_archive = 17;
    theMessageNameRoutine = 0;
    oneMessageFolder = (int)subMessageFolder;
    message_options_used[0] |= 0x10;
    messageBits |= 0x20;
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)markerOptionsHeld);
    marker_in_archive_held = 1;
    oneMarkerArchive = 17;
    markerNameRoutineWord = 0;
    markerFolderKept = (int)subMarkerFolder;
    markerOptionsHeld[0] |= 0x10;
    markerBitsWord |= 0x20;
    InitBlendLoadOptions(1, (GraphicsLoadOptions *)hullBarOptions);
    InitBlendLoadOptions(1, (GraphicsLoadOptions *)thisTraceOptions);
    traceInArchiveKept = 1;
    traceArchiveVal = 17;
    myTraceNameRoutine = 0;
    traceFolder = (int)subTraceFolder;
    oneTraceBits |= 0x20;
    InitBlendLoadOptions(0, (GraphicsLoadOptions *)redScreenOptions);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)ownGroundOptions);
    groundStateNow |= 2;
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)groundCutOptionsHeld);
    groundCutState |= 2;
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)flatOptionsRoom);
    ownFlatState |= 2;
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)curFlatCutOptions);
    one_flat_cut_state |= 2;
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)curModelOptions);
    theModelState |= 2;
    InitBlendLoadOptions(0, (GraphicsLoadOptions *)mineOptions);
    oneMineState |= 2;
    InitBlendLoadOptions(0, (GraphicsLoadOptions *)theWallOptions);
    wallState |= 2;
    InitLoadOptions((GraphicsLoadOptions *)curLineOptions);
    lineState |= 2;
    InitBlendLoadOptions(0, (GraphicsLoadOptions *)thisTorpedoOptions);
    subHudWholeList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)myHudOptions, "hud.tim", (SoftwareRenderer *)graphics->spriteKit);
    subHudUpperLeftList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)myHudOptions, "huda.tim", (SoftwareRenderer *)graphics->spriteKit);
    subHudUpperRightList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)myHudOptions, "hudb.tim", (SoftwareRenderer *)graphics->spriteKit);
    subHudLowerLeftList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)myHudOptions, "hudc.tim", (SoftwareRenderer *)graphics->spriteKit);
    subHudLowerRightList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)myHudOptions, "hudd.tim", (SoftwareRenderer *)graphics->spriteKit);
    subMarkerWholeList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)markerOptionsHeld, "hud.tim", (SoftwareRenderer *)graphics->spriteKit);
    subMarkerUpperLeftList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)markerOptionsHeld, "huda.tim", (SoftwareRenderer *)graphics->spriteKit);
    subMarkerUpperRightList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)markerOptionsHeld, "hudb.tim", (SoftwareRenderer *)graphics->spriteKit);
    subMarkerLowerLeftList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)markerOptionsHeld, "hudc.tim", (SoftwareRenderer *)graphics->spriteKit);
    subMarkerLowerRightList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)markerOptionsHeld, "hudd.tim", (SoftwareRenderer *)graphics->spriteKit);
    subTraceWholeList = (int)CreateSprite(1, 14, (GraphicsLoadOptions *)thisTraceOptions, "hud.tim", (SoftwareRenderer *)graphics->spriteKit);
    subTraceUpperLeftList = (int)CreateSprite(1, 14, (GraphicsLoadOptions *)thisTraceOptions, "huda.tim", (SoftwareRenderer *)graphics->spriteKit);
    subTraceUpperRightList = (int)CreateSprite(1, 14, (GraphicsLoadOptions *)thisTraceOptions, "hudb.tim", (SoftwareRenderer *)graphics->spriteKit);
    subTraceLowerLeftList = (int)CreateSprite(1, 14, (GraphicsLoadOptions *)thisTraceOptions, "hudc.tim", (SoftwareRenderer *)graphics->spriteKit);
    subTraceLowerRightList = (int)CreateSprite(1, 14, (GraphicsLoadOptions *)thisTraceOptions, "hudd.tim", (SoftwareRenderer *)graphics->spriteKit);
    subHelpWholeList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)helpOptionsHeld, "text.tim", (SoftwareRenderer *)graphics->spriteKit);
    subHelpUpperLeftList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)helpOptionsHeld, "texta.tim", (SoftwareRenderer *)graphics->spriteKit);
    subHelpUpperRightList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)helpOptionsHeld, "textb.tim", (SoftwareRenderer *)graphics->spriteKit);
    subHelpLowerLeftList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)helpOptionsHeld, "textc.tim", (SoftwareRenderer *)graphics->spriteKit);
    subHelpLowerRightList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)helpOptionsHeld, "textd.tim", (SoftwareRenderer *)graphics->spriteKit);
    subMessageWholeList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)message_options_used, "text.tim", (SoftwareRenderer *)graphics->spriteKit);
    subMessageUpperLeftList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)message_options_used, "texta.tim", (SoftwareRenderer *)graphics->spriteKit);
    subMessageUpperRightList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)message_options_used, "textb.tim", (SoftwareRenderer *)graphics->spriteKit);
    subMessageLowerLeftList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)message_options_used, "textc.tim", (SoftwareRenderer *)graphics->spriteKit);
    subMessageLowerRightList = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)message_options_used, "textd.tim", (SoftwareRenderer *)graphics->spriteKit);
    seaGroundList = CreateSprite(1, 2, (GraphicsLoadOptions *)ownGroundOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    seaGroundCutList = CreateSprite(1, 3, (GraphicsLoadOptions *)groundCutOptionsHeld, 0, (SoftwareRenderer *)graphics->spriteKit);
    seaFlatList = CreateSprite(1, 0, (GraphicsLoadOptions *)flatOptionsRoom, 0, (SoftwareRenderer *)graphics->spriteKit);
    seaFlatCutList = CreateSprite(1, 1, (GraphicsLoadOptions *)curFlatCutOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    subHullBarList = (int)CreateSprite(1, 10, (GraphicsLoadOptions *)hullBarOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    subRedScreenList = (int)CreateSprite(1, 8, (GraphicsLoadOptions *)redScreenOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    subModelList = CreateSprite(1, 2, (GraphicsLoadOptions *)curModelOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    mineList = CreateSprite(1, 2, (GraphicsLoadOptions *)mineOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    mineWallList = CreateSprite(1, 2, (GraphicsLoadOptions *)theWallOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    subLineList = CreateSprite(1, 18, (GraphicsLoadOptions *)curLineOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    torpedoList = CreateSprite(1, 10, (GraphicsLoadOptions *)thisTorpedoOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    CloseArchive(17);
    SetUpSubHud();
    LoadSoundEffect(1, 0);
    LoadSoundEffect(405, 0);
    LoadSoundEffect(466, 0);
    LoadSoundEffect(553, 0);
    LoadSoundEffect(554, 0);
    LoadSoundEffect(560, 0);
    LoadSoundEffect(568, 0);
    LoadSoundEffect(579, 0);
    PsxSetViewSize(0, 0x406e0000);
    subStageWon = 0;
    subPauseFlags = 0;
    subStageRuns = 1;
    StartSubNoises(subStage);
    if (!subStage) {
        RunSoundCommand(194, 0x3fc, 64, 1, 0, 0, 0, 0, 0);
        RunSoundCommand(16, 70, 0, 0, 0, 0, 0, 0, 0);
    } else {
        RunSoundCommand(16, 88, 0, 0, 0, 0, 0, 0, 0);
    }
    PrepareSubMatrices();
    LoadSubStage(subStage);
    PlacePlayerSub((PlayerSubStart *)seaStagePlayer);
    PrepareSubTexts();
    subDrawBuffer = 0;
    if (subMineCount > 500) {
        subMineCount = 500;
    }
    ScatterSubMines(subMineCount);
    ResetTorpedoes();
    ListSubMines(subMineCount);
    MovePlayerSub();
    UpdateSubCamera();
    AimEnemySubs();
    UpdateEnemySubs();
    UpdateSubHud();
    enemiesMayShoot = 0;
    subClockBefore = timeGetTime() / 1000 * 60;
    subTimeAllowed = seaStageTime;
    messageTime = 900;
    if (subStage) {
        messageTime = 0x4b0;
    }
    subEndTimer = messageTime;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Ends the submarine game: frees its drawing lists and sounds and keeps whether
 *      the stage was won.
 * HOW: Frees each list and clears its place. The stage counts as won when its outcome is 1, in
 *      the story and outside it alike. The result is stored in two bytes for the field, the
 *      module that ran is noted as 10, and the game goes back to mode 1, the field.
 * Entry: nothing.
 * Exit: nothing; the result and the next mode are set. */
/* @implements 0x00773C9D ff7 EndSubmarine */
void EndSubmarine(void)
{
    FreeSprite((DrawingList *)subHudWholeList);
    subHudWholeList = 0;
    FreeSprite((DrawingList *)subHudUpperLeftList);
    subHudUpperLeftList = 0;
    FreeSprite((DrawingList *)subHudUpperRightList);
    subHudUpperRightList = 0;
    FreeSprite((DrawingList *)subHudLowerLeftList);
    subHudLowerLeftList = 0;
    FreeSprite((DrawingList *)subHudLowerRightList);
    subHudLowerRightList = 0;
    FreeSprite((DrawingList *)subMarkerWholeList);
    subMarkerWholeList = 0;
    FreeSprite((DrawingList *)subMarkerUpperLeftList);
    subMarkerUpperLeftList = 0;
    FreeSprite((DrawingList *)subMarkerUpperRightList);
    subMarkerUpperRightList = 0;
    FreeSprite((DrawingList *)subMarkerLowerLeftList);
    subMarkerLowerLeftList = 0;
    FreeSprite((DrawingList *)subMarkerLowerRightList);
    subMarkerLowerRightList = 0;
    FreeSprite((DrawingList *)subTraceWholeList);
    subTraceWholeList = 0;
    FreeSprite((DrawingList *)subTraceUpperLeftList);
    subTraceUpperLeftList = 0;
    FreeSprite((DrawingList *)subTraceUpperRightList);
    subTraceUpperRightList = 0;
    FreeSprite((DrawingList *)subTraceLowerLeftList);
    subTraceLowerLeftList = 0;
    FreeSprite((DrawingList *)subTraceLowerRightList);
    subTraceLowerRightList = 0;
    FreeSprite((DrawingList *)subHelpWholeList);
    subHelpWholeList = 0;
    FreeSprite((DrawingList *)subHelpUpperLeftList);
    subHelpUpperLeftList = 0;
    FreeSprite((DrawingList *)subHelpUpperRightList);
    subHelpUpperRightList = 0;
    FreeSprite((DrawingList *)subHelpLowerLeftList);
    subHelpLowerLeftList = 0;
    FreeSprite((DrawingList *)subHelpLowerRightList);
    subHelpLowerRightList = 0;
    FreeSprite((DrawingList *)subMessageWholeList);
    subMessageWholeList = 0;
    FreeSprite((DrawingList *)subMessageUpperLeftList);
    subMessageUpperLeftList = 0;
    FreeSprite((DrawingList *)subMessageUpperRightList);
    subMessageUpperRightList = 0;
    FreeSprite((DrawingList *)subMessageLowerLeftList);
    subMessageLowerLeftList = 0;
    FreeSprite((DrawingList *)subMessageLowerRightList);
    subMessageLowerRightList = 0;
    FreeSprite(seaGroundList);
    seaGroundList = 0;
    FreeSprite(seaGroundCutList);
    seaGroundCutList = 0;
    FreeSprite(seaFlatList);
    seaFlatList = 0;
    FreeSprite(seaFlatCutList);
    seaFlatCutList = 0;
    FreeSprite((DrawingList *)subHullBarList);
    subHullBarList = 0;
    FreeSprite((DrawingList *)subRedScreenList);
    subRedScreenList = 0;
    FreeSprite(subModelList);
    subModelList = 0;
    FreeSprite(mineList);
    mineList = 0;
    FreeSprite(mineWallList);
    mineWallList = 0;
    FreeSprite(subLineList);
    subLineList = 0;
    FreeSprite(torpedoList);
    torpedoList = 0;
    UnloadSoundEffect(1, 15);
    UnloadSoundEffect(405, 15);
    UnloadSoundEffect(466, 15);
    UnloadSoundEffect(553, 15);
    UnloadSoundEffect(554, 15);
    UnloadSoundEffect(560, 15);
    UnloadSoundEffect(568, 15);
    UnloadSoundEffect(579, 15);
    if (!subStage) {
        if (subOutcome == 1) {
            subStageWon = 1;
        } else {
            subStageWon = 0;
        }
    } else if (subOutcome == 1) {
        subStageWon = 1;
    } else {
        subStageWon = 0;
    }
    subResultLow = subStageWon & 0xff;
    subResultHigh = subStageWon >> 8 & 0xff;
    previousModule = 10;
    currentGameMode = 1;
    LogText("----- Submarine Mini Game END -----\n");
}

/* WHAT IT DOES: Runs one frame of the submarine game.
 * HOW: Catches up with the clock step by step: the window size and the pause keys, the quit
 *      question, the player, the ground, the enemies, the torpedoes, the warnings, the timer
 *      and the test for the end of the stage, which plays its message for a while before the
 *      mode is left. Drawing is skipped in the steps that only catch up. Then the lists are
 *      sent to the screen, with the rate and the places as text where the test flags ask for
 *      them, and another set of callbacks is installed when the game is over. The stage is lost
 *      when the hull is gone (2) or the time is up (3). It is won (1) when all enemies sink; in
 *      stage 0 it is enough that the first enemy is gone. Quitting is outcome 5 and is only
 *      offered outside stage 0. The enemies hold their fire for 17 seconds. After that the
 *      music follows the loudness of the warnings; in stage 0 another piece begins at that
 *      moment.
 * Entry: the application's record.
 * Exit: nothing. */
/* @implements 0x00774122 ff7 UpdateSubmarine */
void UpdateSubmarine(SubmarineGraphics *graphics)
{
    int nextModeHeld[2];
    int thisEntering;
    int oneLeaveRoutine;
    int frameRoutine;
    int mouse;
    int keyRoutineUsed;
    int textY;
    int textLeft;
    int textDevice;
    int text[50];
    int endProgress;
    int theOutcome;
    int clock;
    int introStep;
    int questionClosed;
    int boxKind;
    u16 soundCommand;
    int pauseBoxUsed;
    int ownIsPaused;
    int ringMayStartKept;
    int sceneMode;
    int gameIsOverWord;
    int textsOnVal;
    int backRedNow;
    int curGreen;
    int backBlueKept;
    int alpha;

    gameIsOverWord = 0;
    textsOnVal = 1;
    backBlueKept = 0;
    curGreen = 0;
    backRedNow = 0;
    alpha = 0x3f800000;
    SetBackgroundColour((int)&backRedNow, (GraphicsState *)graphics);
    ClearScreenParts(1, 1, 1, (GraphicsState *)graphics);
    sceneMode = 0;
    ResetInstancePool((GraphicsState *)graphics);
    ResetSpritePools((GraphicsState *)graphics);
    if (!subKeepsStepTime) {
        subStepsDone = 0;
        subStepIsDrawn = 1;
    } else {
        KeepSubStepTime(graphics);
    }
    while (!subStepsDone) {
        ReadClockCounter((int)subStepStartClock);
        ReadInputDevices(0);
        PsxSetScreenCentre(subPictureShiftX, subPictureShiftY);
        if (subStageRuns) {
            if (subScreenSizeMode == 2) {
                if (IsKeyDown(12)) {
                    subPictureShrink++;
                    if (subPictureShrink > 60) {
                        subPictureShrink = 60;
                    }
                    subViewportWidth = graphics->screenWidth - subPictureShrink * 8;
                    subViewportHeight = graphics->screenHeight - subPictureShrink * 6;
                    subViewportX = graphics->screenWidth / 2 - subViewportWidth / 2;
                    subViewportY = graphics->screenHeight / 2 - subViewportHeight / 2;
                }
                if (IsKeyDown(13)) {
                    subPictureShrink--;
                    if (subPictureShrink < 0) {
                        subPictureShrink = 0;
                    }
                    subViewportWidth = graphics->screenWidth - subPictureShrink * 8;
                    subViewportHeight = graphics->screenHeight - subPictureShrink * 6;
                    subViewportX = graphics->screenWidth / 2 - subViewportWidth / 2;
                    subViewportY = graphics->screenHeight / 2 - subViewportHeight / 2;
                }
            }
            if (IsKeyDown(60)) {
                if (!subGridKeyDown) {
                    subTestFlags ^= 0x40;
                    subGridKeyDown = 1;
                }
            } else {
                subGridKeyDown = 0;
            }
            SetViewport(subViewportX, subViewportY, subViewportWidth, subViewportHeight, (GraphicsState *)graphics);
            if (!(subPauseFlags & 2)) {
                ringMayStartKept = 0;
                if (!(subPauseFlags & 1) && !sonarRingActive) {
                    ringMayStartKept = 1;
                }
                if (ringMayStartKept) {
                    sonarRingActive = 1;
                    RunSoundCommand(40, 64, 405, 0, 0, 0, 0, 0, 0);
                    sonarRingAge = 0;
                    subSonarTraceStep = 16;
                }
            }
            if (!(subPauseFlags & 2) && AreButtonsPressed(0x800)) {
                pauseBoxUsed = 4;
                soundCommand = 153;
                ownIsPaused = 0;
                subPauseFlags ^= 1;
                ownIsPaused = subPauseFlags & 1;
                if (!ownIsPaused) {
                    soundCommand = 152;
                    pauseBoxUsed = 0;
                }
                subShownMessages = 5;
                RunSoundCommand(soundCommand, 0, 0, 0, 0, 0, 0, 0, 0);
                switch (soundCommand) {
                case 153:
                    PauseWaveMusic();
                    PauseSoundEffect(579);
                    break;
                case 152:
                    ResumeWaveMusic();
                    ResumeSoundEffect(579);
                }
                subPauseFlags &= ~0xc;
            }
            if (subStage && (subPauseFlags & 1 && AreButtonsPressed(256))) {
                questionClosed = 0;
                boxKind = 5;
                subPauseFlags ^= 4;
                subPauseFlags &= ~0x8;
                SetSubQuitAnswer(0);
                if (!(subPauseFlags & 4)) {
                    questionClosed = 1;
                    boxKind = 4;
                }
                switch (boxKind) {
                case 5:
                    subShownMessages = 2;
                    break;
                case 4:
                    subShownMessages = 5;
                }
            }
            if ((subPauseFlags & 5) == 5 && AreButtonsPressed(0x8000) | AreButtonsPressed(0x2000) | AreButtonsPressed(32)) {
                PlaySoundEffectAt(1, 64, 127, 0);
                if (AreButtonsPressed(0x8000)) {
                    subPauseFlags |= 8;
                } else {
                    if (AreButtonsPressed(0x2000)) {
                        subPauseFlags &= ~0x8;
                    } else {
                        if (AreButtonsPressed(32)) {
                            if (subPauseFlags & 8) {
                                subOutcome = 5;
                                gameIsOverWord = 1;
                            } else {
                                subPauseFlags &= ~0xc;
                                subShownMessages = 5;
                            }
                        }
                    }
                }
                SetSubQuitAnswer(subPauseFlags & 8);
            }
            if (!(subPauseFlags & 1)) {
                subShownMessages &= ~0x2;
                subShownMessages &= ~0x4;
                subShownMessages &= ~0x1;
                SteerPlayerSub();
            }
            UpdateSubCamera();
            PsxSetGeomScreen(subViewLength);
            if (subStepIsDrawn) {
                DrawPlayerDepthLine();
            }
            subModelX = playerSubX >> 12;
            subModelY = playerSubY >> 12;
            subModelZ = playerSubZ >> 12;
            subModelPitch = playerSubPitch;
            subModelYaw = playerSubYaw;
            subModelRoll = playerSubRoll;
            if (subStepIsDrawn) {
                DrawSubModel(playerSubModel);
            }
            if (!(subPauseFlags & 3)) {
                MovePlayerSub();
            }
            PsxSetRotMatrix((PsxTurnMatrix *)subCameraMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)subCameraMatrix);
            if (!(subPauseFlags & 1)) {
                UpdateSeaCells();
            }
            if (subStepIsDrawn) {
                DrawSeaGround();
                DrawSubMines();
            }
            AimEnemySubs();
            PsxSetRotMatrix((PsxTurnMatrix *)subCameraMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)subCameraMatrix);
            if (!(subPauseFlags & 3)) {
                UpdateEnemySubs();
            }
            LockEnemySub();
            if (subStepIsDrawn) {
                DrawEnemyDepthLines();
                DrawEnemySubs();
            }
            if (subStepIsDrawn) {
                if (!(subPauseFlags & 2)) {
                    DrawEnemyFrames();
                }
                if (!(subPauseFlags & 3)) {
                    UpdateTorpedoes();
                }
                DrawTorpedoes();
            }
            if (!(subPauseFlags & 1)) {
                ShakeSubPicture();
            }
            if (!(subPauseFlags & 1)) {
                if (!(subPauseFlags & 2)) {
                    PlayTorpedoNoise();
                    PlayEnemySubNoise();
                }
                UpdateSubHud();
            }
            if (subStepIsDrawn && !(subPauseFlags & 2)) {
                UpdateSubWarnings();
            }
            if (!subStage) {
                if (subSecondsPlayed == 16) {
                    RunSoundCommand(193, 30, 1, 0, 0, 0, 0, 0, 0);
                }
                if (subSecondsPlayed == 17) {
                    RunSoundCommand(16, 88, 0, 0, 0, 0, 0, 0, 0);
                }
            }
            if (!(subPauseFlags & 2) && subSecondsPlayed > 17) {
                RunSoundCommand(193, 8, subWarningVolume, 0, 0, 0, 0, 0, 0);
            }
            if (subSecondsPlayed == 17) {
                enemiesMayShoot = 1;
            }
            if (subTimePlayed >= 0 && subTimePlayed < 240) {
                introStep = subTimePlayed / 16;
            }
            clock = timeGetTime() / 1000 * 60;
            subClockNow = clock;
            clock -= subClockBefore;
            if (subPauseFlags & 1) {
                clock = 0;
            }
            if (subTestFlags & 0x10) {
                clock = 0;
            }
            subClockStep = clock;
            subTimePlayed += clock;
            subTimeLeft = subTimeAllowed - subTimePlayed;
            subSecondsPlayed = subTimePlayed / 60;
            subMinutesPlayed = subTimePlayed / 0xe10;
            subClockBefore = subClockNow;
            if (!(subPauseFlags & 2)) {
                theOutcome = 0;
                if (!subStage) {
                    if (playerSubHull <= 0) {
                        theOutcome = 2;
                    }
                    if (subTimePlayed > subTimeAllowed) {
                        theOutcome = 3;
                    }
                    if (!(leaderSubFlags & 3)) {
                        theOutcome = 1;
                    }
                    if (enemySubsSunk + enemySubsSinking >= enemySubTotal) {
                        theOutcome = 1;
                    }
                    if (enemySubsSunk >= enemySubTotal) {
                        theOutcome = 1;
                    }
                } else {
                    if (playerSubHull <= 0) {
                        theOutcome = 2;
                    }
                    if (subTimePlayed > subTimeAllowed) {
                        theOutcome = 3;
                    }
                    if (enemySubsSunk + enemySubsSinking >= enemySubTotal) {
                        theOutcome = 1;
                    }
                }
                subOutcome = theOutcome;
                if (theOutcome == 1) {
                    subTimeBonus = subTimeLeft;
                } else {
                    subTimeBonus = 0;
                }
                switch (theOutcome) {
                case 2:
                    subShake = subShakeStep * 2 + subShake;
                    subShakeFade = -16;
                    subShownMessages = 272;
                    subShownMessages &= ~0x20;
                    subShownMessages &= ~0x8;
                    StartSubEndView();
                    enemiesMayShoot = 0;
                    RunSoundCommand(185, 300, 0, 0, 0, 0, 0, 0, 0);
                    RunSoundCommand(193, 300, 0, 0, 0, 0, 0, 0, 0);
                    subPauseFlags |= 2;
                    break;
                case 3:
                    subShownMessages = 288;
                    subShownMessages &= ~0x8;
                    subShownMessages &= ~0x10;
                    StartSubEndView();
                    enemiesMayShoot = 0;
                    RunSoundCommand(185, 300, 0, 0, 0, 0, 0, 0, 0);
                    RunSoundCommand(193, 300, 0, 0, 0, 0, 0, 0, 0);
                    subPauseFlags |= 2;
                    break;
                case 1:
                    subShownMessages = 8;
                    subShownMessages &= ~0x100;
                    subShownMessages &= ~0x20;
                    subShownMessages &= ~0x10;
                    StartSubEndView();
                    enemiesMayShoot = 0;
                    RunSoundCommand(185, 300, 0, 0, 0, 0, 0, 0, 0);
                    RunSoundCommand(193, 300, 0, 0, 0, 0, 0, 0, 0);
                    subPauseFlags |= 2;
                }
            } else {
                subEndTimer -= subClockStep;
                if (subEndTimer <= 0) {
                    subStageRuns = 0;
                }
                if (!subStage) {
                    if (subOutcome == 3 && subEndTimer <= 450) {
                        subShownMessages = 16;
                        subShownMessages &= ~0x8;
                        subShownMessages &= ~0x20;
                    }
                } else {
                    if (subEndTimer <= 600) {
                        SetSubTargetDigits();
                        subShownMessages |= 0x40;
                        subShownMessages &= ~0x10;
                        subShownMessages &= ~0x8;
                        subShownMessages &= ~0x20;
                    }
                    if (subEndTimer <= 450) {
                        SetSubScoreDigits();
                        subShownMessages |= 0x80;
                        subShownMessages &= ~0x10;
                        subShownMessages &= ~0x8;
                        subShownMessages &= ~0x20;
                    }
                }
                if (subStage) {
                    endProgress = 0x4b0 - subEndTimer;
                    endProgress = endProgress * 80 / 0x4b0;
                } else {
                    endProgress = 900 - subEndTimer;
                    endProgress = endProgress * 80 / 900;
                }
            }
        } else {
            gameIsOverWord = 1;
        }
        if (!subKeepsStepTime) {
            subStepsDone = 1;
            subStepIsDrawn = 1;
        } else {
            KeepSubStepTime(graphics);
        }
        if (subStepIsDrawn && subKeepsStepTime) {
            subStepIsDrawn = 0;
        }
    }
    if (BeginScene(sceneMode, (GraphicsState *)graphics)) {
        ResetDepthSortedDrawings((GraphicsState *)graphics);
        ResetDeferredDrawings((GraphicsState *)graphics);
        FlushSeaGround((GraphicsState *)graphics);
        FlushSubLines((GraphicsState *)graphics);
        FlushSubModels((GraphicsState *)graphics);
        FlushSubMines((GraphicsState *)graphics);
        FlushTorpedoes((GraphicsState *)graphics);
        if (subScreenSizeMode == 2 && subViewportHeight < 480) {
            SetViewport(0, 0, 640, 480, (GraphicsState *)graphics);
        }
        AddSubHudParts();
        FlushSubHud((GraphicsState *)graphics);
        EndScene((GraphicsState *)graphics);
        subStepIsDrawn = 1;
    }
    if (!graphics->windowMinimized && (graphics->backSurface && 1)) {
        if (textsOnVal && !((Com17_1 *)graphics->backSurface)->m17((int)&textDevice)) {
            textLeft = 0;
            textY = 0;
            if (subTestFlags & 1) {
                sprintf((int)text, (int)"fps: %.2f", *(double *)&graphics->framesPerSecond);
                DrawGdiText(textLeft, 464, (int)text, textDevice);
            }
            if (subTestFlags & 2) {
                sprintf((int)text, (int)subTestPlaceText, playerSubX, playerSubY, playerSubZ, playerSubPitch, playerSubYaw, playerSubRoll, playerSubAheadX, playerSubAheadY, playerSubAheadZ);
                DrawGdiText(textLeft, textY, (int)text, textDevice);
                textY += 16;
                sprintf((int)text, (int)subTestAxesText, playerSubDownX, playerSubDownY, playerSubDownZ, playerSubSideX, playerSubSideY, playerSubSideZ, (playerSubX >> 12) + 0x800 >> 6, (playerSubZ >> 12) + 0x800 >> 6);
                DrawGdiText(textLeft, textY, (int)text, textDevice);
                textY += 16;
                sprintf((int)text, (int)"cam offset: %i", subCameraOffset);
                DrawGdiText(450, 464, (int)text, textDevice);
            }
            if (subTestFlags & 4) {
                sprintf((int)text, (int)subTestCameraText, subCameraPitch, subCameraYaw, subCameraRoll);
                DrawGdiText(textLeft, textY, (int)text, textDevice);
            }
            ((Com26_1 *)graphics->backSurface)->m26(textDevice);
        }
        ClearDrawStats(graphics->drawStats);
    }
    if (gameIsOverWord) {
        ReadGameModeHandlers((GameModeRoutines *)nextModeHeld, (GraphicsState *)graphics);
        frameRoutine = (int)RunMainMode;
        thisEntering = (int)EnterMainMode;
        oneLeaveRoutine = (int)LeaveMainMode;
        mouse = (int)OnMainMouseMove;
        keyRoutineUsed = (int)OnMainKey;
        RequestGameMode((int)nextModeHeld, (GraphicsState *)graphics);
    }
}

/* WHAT IT DOES: Starts the random numbers anew and sets the vector and the matrix the submarine
 *      game begins with.
 * HOW: The seed of the random numbers is a random number itself. The vector along the y axis is
 *      copied to the place the turning routines read. The present matrix is set to zeros until
 *      the camera is worked out.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00775292 ff7 PrepareSubMatrices */
void PrepareSubMatrices(void)
{
    srand(rand());
    subDownAxisX = subFirstAxisX;
    subDownAxisY = subFirstAxisY;
    subDownAxisZ = subFirstAxisZ;
    PsxSetRotMatrix((PsxTurnMatrix *)subZeroMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)subZeroMatrix);
}

/* WHAT IT DOES: Sets up the map, the routes and the enemies of one stage of the submarine game.
 * HOW: Each of the six stages builds the ground, takes over the depths of its cells, the points
 *      of the enemies' routes and the enemies themselves. Then the limit of the player's way up
 *      is turned from cells of 64 into fine units and the shift of the map is checked; both
 *      fall back to 0 outside 0 to 15.
 * Entry: the number of the stage, 0 to 5; another number loads nothing.
 * Exit: nothing. */
/* @implements 0x007752E1 ff7 LoadSubStage */
void LoadSubStage(u8 stage)
{
    int shift;
    int cells;

    switch (stage) {
    case 0:
        BuildSeaGround((s8 *)seaMapZero);
        LoadSeaHeights((s8 *)seaMapZero);
        LoadEnemyRoutes((EnemyRoutePoint *)enemyRoutePoints, 0);
        PlaceEnemySubs((EnemySubStart *)seaStageEnemiesZero);
        break;
    case 1:
        BuildSeaGround((s8 *)seaMapOne);
        LoadSeaHeights((s8 *)seaMapOne);
        LoadEnemyRoutes((EnemyRoutePoint *)enemyRoutePoints, 1);
        PlaceEnemySubs((EnemySubStart *)seaStageEnemiesOne);
        break;
    case 2:
        BuildSeaGround((s8 *)seaMapTwo);
        LoadSeaHeights((s8 *)seaMapTwo);
        LoadEnemyRoutes((EnemyRoutePoint *)enemyRoutePoints, 2);
        PlaceEnemySubs((EnemySubStart *)seaStageEnemiesTwo);
        break;
    case 3:
        BuildSeaGround((s8 *)seaMapThree);
        LoadSeaHeights((s8 *)seaMapThree);
        LoadEnemyRoutes((EnemyRoutePoint *)enemyRoutePoints, 3);
        PlaceEnemySubs((EnemySubStart *)seaStageEnemiesThree);
        break;
    case 4:
        BuildSeaGround((s8 *)seaMapFour);
        LoadSeaHeights((s8 *)seaMapFour);
        LoadEnemyRoutes((EnemyRoutePoint *)enemyRoutePoints, 4);
        PlaceEnemySubs((EnemySubStart *)seaStageEnemiesFour);
        break;
    case 5:
        BuildSeaGround((s8 *)seaMapFive);
        LoadSeaHeights((s8 *)seaMapFive);
        LoadEnemyRoutes((EnemyRoutePoint *)enemyRoutePoints, 5);
        PlaceEnemySubs((EnemySubStart *)seaStageEnemiesFive);
    }
    cells = seaLeastDepth;
    if (cells < 0 || cells > 15) {
        cells = 0;
    }
    cells *= 64;
    cells <<= 12;
    seaLeastDepth = cells;
    shift = seaHeightShift;
    if (shift < 0 || shift > 15) {
        shift = 0;
    }
    seaHeightShift = shift;
}

/* WHAT IT DOES: Asks for the submarine game to be the next mode, with the given stage.
 * HOW: The number of the stage is held at 5. Takes the present set of handlers, puts in those
 *      of the submarine game, without mouse and keyboard, and hands the set over. Nothing calls
 *      it: StartSubmarine takes the stage from the field's bytes.
 * Entry: the number of the stage.
 * Exit: nothing. */
/* @implements 0x007754D4 ff7 RequestSubmarineStage */
void RequestSubmarineStage(u8 stage)
{
    int nextModeHeld[2];
    int thisEntering;
    int oneLeaveRoutine;
    int frameRoutine;
    int mouse;
    int keyRoutine;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (stage > 5) {
        subStage = 5;
    } else {
        subStage = stage;
    }
    ReadGameModeHandlers((GameModeRoutines *)nextModeHeld, graphics);
    frameRoutine = (int)UpdateSubmarine;
    thisEntering = (int)StartSubmarine;
    oneLeaveRoutine = (int)EndSubmarine;
    mouse = 0;
    keyRoutine = 0;
    RequestGameMode((int)nextModeHeld, graphics);
}

/* WHAT IT DOES: Sets the volumes for the submarine game and starts its two lasting noises.
 * HOW: Turns the music down to 1 and sets the four sound channels. The noise of the enemies
 *      runs on channel 2 and the noise of the torpedoes on channel 3, both nearly silent until
 *      something comes near.
 * Entry: the number of the stage, which is not used.
 * Exit: nothing. */
/* @implements 0x00775548 ff7 StartSubNoises */
void StartSubNoises(u8 stage)
{
    RunSoundCommand(192, 1, 0, 0, 0, 0, 0, 0, 0);
    RunSoundCommand(160, 126, 0, 0, 0, 0, 0, 0, 0);
    RunSoundCommand(161, 1, 0, 0, 0, 0, 0, 0, 0);
    RunSoundCommand(162, 1, 0, 0, 0, 0, 0, 0, 0);
    RunSoundCommand(163, 126, 0, 0, 0, 0, 0, 0, 0);
    RunSoundCommand(41, 64, 568, 0, 0, 0, 0, 0, 0);
    RunSoundCommand(42, 64, 560, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Begins the slow move of the camera away from the player's submarine when a
 *      stage is over.
 * HOW: Sets the start, the end and the difference of each value of the view: the tilt goes to
 *      -512, the turn makes one full round, the distance grows to 10,240 and the length of the
 *      projection to 512. The change takes 256 frames.
 * Entry: nothing.
 * Exit: nothing; the change of the view is running. */
/* @implements 0x00775618 ff7 StartSubEndView */
void StartSubEndView(void)
{
    int target;
    int start;

    start = subViewPitch;
    viewStartPitch = start;
    target = -512;
    viewEndPitch = target;
    viewChangePitch = target - start;
    start = subViewYaw;
    viewStartYaw = start;
    viewEndYaw = start;
    viewChangeYaw = 0x1000;
    start = subViewRoll;
    viewStartRoll = start;
    viewEndRoll = start;
    viewChangeRoll = 0;
    start = subCameraOffset;
    viewStartOffset = start;
    target = 0x2800;
    viewEndOffset = target;
    viewChangeOffset = target - start;
    start = subViewLength;
    viewStartLength = start;
    target = 512;
    viewEndLength = target;
    viewChangeLength = target - start;
    viewProgress = 0;
    viewProgressStep = 16;
    viewIsChanging = 1;
}

#pragma pack(push, 1)

struct SubShortVec {
    s16 x, y, z, pad;
};

struct SubLongVec {
    int x, y, z, pad;
};

struct SubMatrix {
    s16 m[3][3];
    int t[3];
};

struct SubColor {
    u8 r, g, b, pad;
};

/* One enemy submarine, as it is while a stage runs. */
struct SubEnemy {
    /* 0x00 */ SubLongVec pos;
    /* 0x10 */ int hull;
    /* 0x14 */ SubShortVec heading;
    /* 0x1C */ SubShortVec rot;
    /* 0x24 */ SubShortVec targetRot;
    /* 0x2C */ int speed;
    /* 0x30 */ int targetSpeed;
    /* 0x34 */ int flags;
    /* 0x38 */ int alert;
    /* 0x3C */ int alertTimer;
    /* 0x40 */ int distance;
    /* 0x44 */ int _44;
    /* 0x48 */ int _48;
    /* 0x4C */ SubShortVec toPlayer;
    /* 0x54 */ int model;
    /* 0x58 */ int waypoint;
    /* 0x5C */ int waypointDistance;
    /* 0x60 */ int tubes[4];
};

/* Where a submarine starts in a stage, in cells of the map. */
struct SubStart {
    /* 0x00 */ SubLongVec cell;
    /* 0x10 */ int hull;
    /* 0x14 */ SubShortVec rot;
    /* 0x1C */ int speed;
    /* 0x20 */ int targetSpeed;
    /* 0x24 */ int flags;
    /* 0x28 */ int model;
    /* 0x2C */ int waypoint;
};

struct SubPlayerStart {
    /* 0x00 */ SubLongVec cell;
    /* 0x10 */ int hull;
    /* 0x14 */ SubShortVec rot;
    /* 0x1C */ int speed;
    /* 0x20 */ int _20;
    /* 0x24 */ int model;
};

struct SubStage {
    /* 0x00 */ int timeLimit;
    /* 0x04 */ int _04;
    /* 0x08 */ int floorCell;
    /* 0x0C */ int markerCount;
    /* 0x10 */ int _10;
    /* 0x14 */ int _14;
    /* 0x18 */ int playerTorpedoSpeed;
    /* 0x1C */ int _1C;
    /* 0x20 */ int _20;
    /* 0x24 */ int enemyTorpedoSpeed;
    /* 0x28 */ int _28;
    /* 0x2C */ SubPlayerStart player;
    /* 0x54 */ SubStart enemies[12];
    /* 0x294 */ char unused[0x56C];
};

struct SubWaypoint {
    /* 0x00 */ SubLongVec cell;
    /* 0x10 */ int radius;
    /* 0x14 */ int speed;
    /* 0x18 */ int next;
    /* 0x1C */ int _1C;
};

struct SubView {
    /* 0x00 */ SubLongVec rot;
    /* 0x10 */ int _10;
    /* 0x14 */ int _14;
    /* 0x18 */ int _18;
    /* 0x1C */ int _1C;
    /* 0x20 */ int _20;
    /* 0x24 */ int _24;
    /* 0x28 */ int _28;
    /* 0x2C */ int _2C;
    /* 0x30 */ int _30;
    /* 0x34 */ int _34;
};

/* The player's submarine. */
struct SubPlayer {
    /* 0x00 */ SubLongVec pos;
    /* 0x10 */ int hull;
    /* 0x14 */ SubShortVec rot;
    /* 0x1C */ SubShortVec right;
    /* 0x24 */ SubShortVec up;
    /* 0x2C */ SubShortVec direction;
    /* 0x34 */ SubShortVec steer;
    /* 0x3C */ SubShortVec turnRate;
    /* 0x44 */ SubShortVec cameraRot;
    /* 0x4C */ SubShortVec _4C;
    /* 0x54 */ SubShortVec _54;
    /* 0x5C */ SubShortVec _5C;
    /* 0x64 */ SubShortVec _64;
    /* 0x6C */ int view;
    /* 0x70 */ int _70;
    /* 0x74 */ int cameraOffset;
    /* 0x78 */ SubLongVec _78;
    /* 0x88 */ SubShortVec _88;
    /* 0x90 */ int cell;
    /* 0x94 */ int _94;
    /* 0x98 */ int _98;
    /* 0x9C */ int warnings;
    /* 0xA0 */ int throttle;
    /* 0xA4 */ int speed;
    /* 0xA8 */ int model;
    /* 0xAC */ int tubes[4];
};

#pragma pack(pop)

/* WHAT IT DOES: Sets up the submarine game: the screen's size, the clock, the state words, and
 *      every table that a stage is played from.
 * HOW: Takes the screen from the display mode. Each table is built in a local and copied over
 *      its global, one part of the game to a block: vectors and matrices, the sonar marker, the
 *      enemies, then the map, the start values and the routes of six stages, the player with
 *      its steering tables and views, and the colours of the torpedo effects. A bug: the last
 *      copy takes its six colours from the wrong table, so the ones made for it are never used.
 * Entry: nothing.
 * Exit: nothing; the globals of the game are set. */
/* @implements 0x0077571D ff7 InitSubmarineGame */
#pragma intrinsic(memcpy)
void InitSubmarineGame(void)
{
    GraphicsState *app;

    app = GetGraphicsState();
    subStepTicks = app->clockFrequency / 30.0 - 10000.0;
    subStepsDone = 0;
    subStepIsDrawn = 1;
    subScreenSizeMode = ReadScreenSizeMode();
    switch (subScreenSizeMode) {
    case 2:
        subScreenWidth = 640;
        subScreenHeight = 480;
        subHudShiftY = 30;
        subHudCentreX = subScreenWidth / 2;
        subHudCentreY = subScreenHeight / 2 + subHudShiftY;
        subViewportX = 0;
        subViewportY = 0;
        subViewportWidth = 640;
        subViewportHeight = 480;
        break;
    case 1:
        subScreenWidth = 320;
        subScreenHeight = 240;
        subHudShiftY = 15;
        subHudCentreX = subScreenWidth;
        subHudCentreY = subScreenHeight + subHudShiftY;
        subViewportX = 160;
        subViewportY = 120;
        subViewportWidth = 320;
        subViewportHeight = 240;
        break;
    case 0:
        subScreenWidth = 320;
        subScreenHeight = 240;
        subHudShiftY = 15;
        subHudCentreX = subScreenWidth / 2;
        subHudCentreY = subScreenHeight / 2 + subHudShiftY;
        subViewportX = 0;
        subViewportY = 0;
        subViewportWidth = 320;
        subViewportHeight = 240;
    }
    subShownMessages = 0;
    subTestFlags = 0;
    subStageWon = 0;
    subOutcome = 0;
    subStageRuns = 1;
    subPauseFlags = 0;
    subClockSpare = 0;
    subClockBefore = 0;
    subClockNow = 0;
    subClockStep = 0;
    subSecondsPlayed = 0;
    subMinutesPlayed = 0;
    subTimePlayed = 0;
    subTimeLeft = 0;
    subTimeAllowed = 0x8ca0;
    subEndTimer = 900;
    subTimeBonus = 0;
    sonarMarkFirstLow = 0xfff8;
    sonarMarkFirstHigh = 8;
    sonarMarkSecondLow = 0xfff8;
    sonarMarkSecondHigh = 8;
    sonarMarkSettingOne = 896;
    sonarMarkSettingTwo = 0x484;
    /* The compiler places these tables by their names, so the names of the
     * tables of one stage do not all follow one pattern. */
    {
        SubShortVec origin = {0, 0, 0};
        SubShortVec angles = {0, 0, 0};
        SubColor color = {255, 255, 255};
        CopyBytes(sizeof(origin), (int)subZeroPoint, (int)&origin);
        CopyBytes(sizeof(angles), (int)subZeroAngles, (int)&angles);
        CopyBytes(sizeof(color), (int)sonarMarkColour, (int)&color);
    }
    {
        SubMatrix matrix = {{{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}}, {0, 0, 0}};
        SubMatrix zero = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 0, 0}};
        subViewLength = 128;
        SubLongVec leftAxis = {-4096, 0, 0};
        SubLongVec negY = {0, -4096, 0};
        SubLongVec negZ = {0, 0, -4096};
        CopyBytes(sizeof(matrix), (int)subUnitMatrix, (int)&matrix);
        CopyBytes(sizeof(zero), (int)subZeroMatrix, (int)&zero);
        CopyBytes(sizeof(leftAxis), (int)&subLeftAxis, (int)&leftAxis);
        CopyBytes(sizeof(negY), (int)&subFirstAxisX, (int)&negY);
        CopyBytes(sizeof(negZ), (int)&subBackAxis, (int)&negZ);
    }
    sonarRingActive = 0;
    sonarRange = 512;
    sonarRingWidth = 512;
    sonarRingStep = 16;
    sonarRingRadius = 0;
    {
        SubShortVec points[6] = {
            {-16, 0, 16},
            {16, 0, 16},
            {-16, 0, -16},
            {16, 0, -16},
            {0, 32, 0},
            {0, -32, 0},
        };
        u8 faces[8][4] = {
            {5, 0, 1, 0},
            {4, 1, 0, 0},
            {5, 1, 3, 0},
            {4, 3, 1, 0},
            {5, 3, 2, 0},
            {4, 2, 3, 0},
            {5, 2, 0, 0},
            {4, 0, 2, 0},
        };
        u32 colors[8] = {
            0x000000FF, 0x00008080, 0x00008080, 0x000000FF,
            0x000000FF, 0x00008080, 0x00008080, 0x000000FF,
        };
        CopyBytes(sizeof(points), (int)subMinePoints, (int)points);
        CopyBytes(sizeof(faces), (int)subMineFaces, (int)faces);
        CopyBytes(sizeof(colors), (int)&subMineColours[0], (int)colors);
    }
    playerSightLimit = 0xa00;
    enemySightLimit = 0xb50;
    enemySubTotal = 0;
    enemySubsSunk = 0;
    enemySubsSinking = 0;
    enemyHullTotal = 0;
    enemySubSpareCount = 0;
    enemiesMayShoot = 1;
    {
        SubEnemy enemies[12] = {
            {{-8, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 4096, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 2, 0, 0, 0, 0, 0, 0},
            {{-6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 4608, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 5, 0, 0, 0, 0, 0},
            {{-4, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 2048, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 10, 0, 0, 0, 0, 0},
            {{-2, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 6144, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 14, 0, 0, 0, 0, 0},
            {{0, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 3072, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 0},
            {{2, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 4096, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 5, 0, 0, 0, 0, 0},
            {{4, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 0, 8192, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 10, 0, 0, 0, 0, 0},
            {{6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 4096, 4096, 1, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 15, 0, 0, 0, 0, 0},
            {{6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 4096, 4096, 0, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 15, 0, 0, 0, 0, 0},
            {{6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 4096, 4096, 0, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 15, 0, 0, 0, 0, 0},
            {{6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 4096, 4096, 0, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 15, 0, 0, 0, 0, 0},
            {{6, 8, -16}, 4096, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 4096, 4096, 0, 0, 0, 0, 0, 0, {0, 0, 0}, 0, 15, 0, 0, 0, 0, 0},
        };
        CopyBytes(sizeof(enemies), (int)enemySubs, (int)enemies);
    }
    tubeLoadTime = 96;
    subWarningSpare = 1;
    subWarningVolume = 1;
    subHudSpareCounter = 0;
    subSonarTraceStep = 0;
    subWaveTraceStep = 0;
    subWaveTraceShape = 0;
    subPulseTimer = 0;
    subRingsTimer = 0;
    subConeTimer = 0;
    subShakeRestart = 0;
    subShakeStartX = 0x400;
    subShakeStartY = 1000;
    subShakeStep = 512;
    subShakeFade = -128;
    subShakeTurnX = 0x673;
    subShakeAngleX = 0;
    subShakeTurnY = 0x623;
    subShakeAngleY = 0;
    subShake = 0;
    subPictureShiftX = 0;
    subPictureShiftY = 0;
    FillLeadingZeroTable();
    FillLeadingOneTable();
    {
        char map0[0x1001];
        memcpy(map0, (const void *)seaMapTextZero, sizeof(map0));
        SubStage mission0 = {
            36000, 8, 0, 200, 1, 640, 24576, 0, 640, 16384, 0,
            {{-27, 11, -28}, 16384, {0, 0, 0}, 12288, 0, 1},
            {
                {{-27, 8, -28}, 6000, {0, 0, 0}, 300, 14000, 1, 2, 0},
                {{-28, 10, -15}, 2000, {0, 0, 0}, 300, 10000, 1, 0, 2},
                {{-28, 4, 0}, 2000, {0, 0, 0}, 300, 6000, 1, 0, 16},
                {{0, 10, -4}, 2000, {0, -1024, 0}, 0, 10000, 1, 0, 29},
                {{20, 10, -2}, 2000, {0, 1536, 0}, 0, 4096, 1, 0, 35},
                {{-2, 10, 11}, 2000, {0, 0, 0}, 0, 6144, 0, 0, 40},
                {{-9, 13, 17}, 2000, {0, 0, 0}, 0, 3000, 1, 0, 47},
                {{-2, 12, 0}, 2000, {0, 1024, 0}, 4096, 10000, 0, 0, 58},
                {{12, 10, 3}, 2000, {0, -1024, 0}, 0, 2000, 1, 0, 62},
                {{25, 12, -9}, 2000, {0, 2048, 0}, 4096, 4096, 0, 3, 70},
                {{20, 5, 27}, 100, {0, 2048, 0}, 6192, 20000, 1, 0, 87},
                {{25, 12, -9}, 3000, {0, -1024, 0}, 4096, 10000, 0, 3, 98},
            },
        };
        SubWaypoint route0[128] = {
            {{-27, 10, -6}, 128, 21000, 1, 0},
            {{-24, 12, 9}, 128, 20000, 2, 0},
            {{-25, 8, 25}, 128, 14000, 3, 0},
            {{-15, 13, 27}, 128, 10000, 4, 0},
            {{-7, 8, 14}, 128, 10000, 5, 0},
            {{3, 6, 4}, 128, 10000, 6, 0},
            {{-2, 14, -18}, 128, 16000, 7, 0},
            {{23, 8, -19}, 128, 10000, 8, 0},
            {{27, 6, -13}, 128, 16432, 9, 0},
            {{15, 10, -6}, 128, 16432, 10, 0},
            {{23, 6, 16}, 128, 10000, 11, 0},
            {{19, 13, 27}, 128, 10000, 12, 0},
            {{-9, 10, 29}, 128, 10000, 13, 0},
            {{-7, 6, 14}, 128, 16000, 14, 0},
            {{3, 6, 4}, 128, 16000, 15, 0},
            {{-24, 10, -6}, 128, 6192, 2, 0},
            {{-25, 8, 25}, 128, 14000, 17, 0},
            {{-15, 13, 27}, 128, 10000, 18, 0},
            {{-7, 8, 14}, 128, 10000, 19, 0},
            {{3, 8, 4}, 128, 10000, 20, 0},
            {{-2, 14, -18}, 128, 16000, 21, 0},
            {{23, 7, -19}, 128, 10000, 22, 0},
            {{27, 8, -13}, 128, 16432, 23, 0},
            {{15, 10, -6}, 128, 16432, 24, 0},
            {{23, 8, 16}, 128, 10000, 25, 0},
            {{19, 8, 27}, 128, 10000, 26, 0},
            {{-9, 8, 29}, 128, 10000, 27, 0},
            {{-7, 12, 14}, 128, 16000, 28, 0},
            {{3, 8, 4}, 128, 10000, 100, 0},
            {{-26, 9, -3}, 128, 10000, 30, 0},
            {{-25, 9, 25}, 128, 10000, 31, 0},
            {{-17, 14, 28}, 128, 6192, 32, 0},
            {{19, 14, 28}, 128, 10000, 33, 0},
            {{22, 6, 8}, 128, 10000, 34, 0},
            {{0, 10, -4}, 128, 10000, 29, 0},
            {{25, 8, -10}, 128, 10000, 36, 0},
            {{24, 13, -20}, 128, 10000, 37, 0},
            {{-2, 7, -14}, 128, 10000, 38, 0},
            {{0, 13, -4}, 128, 10000, 39, 0},
            {{16, 14, -1}, 128, 6192, 35, 0},
            {{-9, 10, 26}, 192, 6192, 41, 0},
            {{-9, 10, 27}, 192, 10000, 42, 0},
            {{-23, 10, 27}, 128, 10000, 43, 0},
            {{-27, 8, 22}, 128, 6192, 44, 0},
            {{-27, 10, -4}, 256, 18000, 45, 0},
            {{0, 13, -4}, 256, 16432, 46, 0},
            {{-2, 13, 11}, 256, 16432, 41, 0},
            {{-9, 10, 27}, 192, 10000, 48, 0},
            {{-23, 10, 27}, 128, 10000, 49, 0},
            {{-27, 8, 22}, 128, 6192, 50, 0},
            {{-27, 10, -4}, 256, 18000, 51, 0},
            {{0, 10, -4}, 256, 16432, 52, 0},
            {{0, 10, -19}, 256, 16432, 53, 0},
            {{25, 10, -19}, 256, 16432, 54, 0},
            {{25, 10, -10}, 256, 16432, 55, 0},
            {{14, 10, 1}, 256, 16432, 56, 0},
            {{2, 10, 1}, 256, 16432, 47, 0},
            {{-2, 10, 11}, 256, 16432, 47, 0},
            {{13, 9, 3}, 128, 6000, 59, 0},
            {{7, 11, -1}, 256, 6192, 60, 0},
            {{-3, 9, -8}, 256, 6000, 61, 0},
            {{-2, 11, 0}, 256, 6000, 58, 0},
            {{2, 9, 3}, 128, 6000, 63, 0},
            {{-4, 11, 16}, 128, 16432, 64, 0},
            {{-9, 9, 20}, 128, 16432, 65, 0},
            {{-11, 11, 27}, 128, 6192, 66, 0},
            {{20, 11, 27}, 128, 6192, 67, 0},
            {{22, 11, 27}, 128, 16000, 68, 0},
            {{22, 11, 9}, 128, 16000, 69, 0},
            {{12, 10, 3}, 128, 16432, 62, 0},
            {{25, 12, 7}, 128, 10000, 71, 0},
            {{15, 13, -4}, 128, 10000, 72, 0},
            {{27, 12, -13}, 128, 6000, 73, 0},
            {{23, 11, -19}, 128, 10000, 74, 0},
            {{-2, 8, -18}, 128, 10000, 75, 0},
            {{-2, 12, 4}, 128, 16000, 76, 0},
            {{-4, 11, 14}, 128, 16432, 77, 0},
            {{-15, 10, 27}, 128, 16432, 78, 0},
            {{-25, 8, 27}, 128, 6192, 79, 0},
            {{-26, 6, 4}, 128, 10000, 80, 0},
            {{-26, 6, -4}, 128, 10000, 81, 0},
            {{-3, 13, -4}, 128, 16000, 82, 0},
            {{3, 8, 4}, 128, 10000, 16, 0},
            {{3, 12, 4}, 128, 16000, 84, 0},
            {{-7, 6, 14}, 128, 16432, 85, 0},
            {{-15, 13, 27}, 128, 16432, 86, 0},
            {{25, 6, 25}, 128, 10000, 70, 0},
            {{-16, 5, 14}, 256, 18000, 88, 0},
            {{18, 5, 4}, 256, 18000, 89, 0},
            {{-18, 5, -8}, 256, 18000, 90, 0},
            {{18, 5, -18}, 256, 18000, 91, 0},
            {{-18, 5, -18}, 256, 18000, 92, 0},
            {{18, 5, -5}, 256, 18000, 93, 0},
            {{-18, 5, 5}, 256, 18000, 94, 0},
            {{18, 5, 15}, 256, 18000, 95, 0},
            {{-18, 5, 18}, 256, 18000, 96, 0},
            {{18, 5, 18}, 256, 18000, 87, 0},
            {{18, 5, 18}, 128, 16000, 87, 0},
            {{20, 6, 27}, 128, 16000, 98, 0},
            {{20, 6, 27}, 128, 16000, 99, 0},
            {{-24, 6, -6}, 128, 6192, 101, 0},
            {{-28, 6, 0}, 128, 10000, 16, 0},
        };
        CopyBytes(sizeof(map0), (int)seaMapZero, (int)map0);
        CopyBytes(sizeof(mission0), (int)seaStageZero, (int)&mission0);
        CopyBytes(sizeof(route0), (int)seaRoutesZero, (int)route0);
    }
    {
        char grid1[0x1001];
        memcpy(grid1, (const void *)seaMapTextOne, sizeof(grid1));
        SubStage stage1 = {
            36000, 8, 0, 200, 1, 640, 24576, 0, 640, 16384, 0,
            {{-27, 11, -28}, 16384, {0, 0, 0}, 12288, 0, 1},
            {
                {{-27, 8, -28}, 6000, {0, 0, 0}, 300, 14000, 1, 2, 0},
                {{-28, 10, -15}, 2000, {0, 0, 0}, 300, 11000, 1, 3, 2},
                {{-28, 4, 0}, 2000, {0, 0, 0}, 300, 7000, 1, 3, 16},
                {{0, 10, -4}, 2000, {0, -1024, 0}, 0, 12000, 1, 0, 29},
                {{20, 10, -2}, 2000, {0, 1536, 0}, 0, 4096, 1, 0, 35},
                {{-2, 10, 11}, 2000, {0, 0, 0}, 0, 6144, 0, 0, 40},
                {{-9, 13, 17}, 2000, {0, 0, 0}, 0, 3000, 1, 0, 47},
                {{-2, 12, 0}, 2000, {0, 1024, 0}, 4096, 16000, 0, 0, 58},
                {{12, 10, 3}, 2000, {0, -1024, 0}, 0, 2000, 1, 0, 62},
                {{25, 12, -9}, 2000, {0, 2048, 0}, 4096, 4096, 0, 3, 70},
                {{20, 5, 27}, 100, {0, 2048, 0}, 8192, 19000, 1, 3, 87},
                {{25, 12, -9}, 2000, {0, -1024, 0}, 4096, 16000, 0, 3, 98},
            },
        };
        SubWaypoint route1[128] = {
            {{-27, 10, -6}, 128, 19000, 1, 0},
            {{-24, 12, 9}, 128, 19000, 2, 0},
            {{-25, 8, 25}, 128, 16000, 3, 0},
            {{-15, 13, 27}, 128, 14000, 4, 0},
            {{-7, 8, 14}, 128, 16000, 5, 0},
            {{3, 6, 4}, 128, 14000, 6, 0},
            {{-2, 14, -18}, 128, 19000, 7, 0},
            {{23, 8, -19}, 128, 14000, 8, 0},
            {{27, 6, -13}, 128, 16432, 9, 0},
            {{15, 10, -6}, 128, 16432, 10, 0},
            {{23, 6, 16}, 128, 16000, 11, 0},
            {{19, 13, 27}, 128, 16000, 12, 0},
            {{-9, 10, 29}, 128, 14000, 13, 0},
            {{-7, 6, 14}, 128, 19000, 14, 0},
            {{3, 6, 4}, 128, 19000, 15, 0},
            {{-24, 10, -6}, 128, 8192, 2, 0},
            {{-25, 8, 25}, 128, 16000, 17, 0},
            {{-15, 13, 27}, 128, 14000, 18, 0},
            {{-7, 8, 14}, 128, 16000, 19, 0},
            {{3, 8, 4}, 128, 14000, 20, 0},
            {{-2, 14, -18}, 128, 19000, 21, 0},
            {{23, 7, -19}, 128, 14000, 22, 0},
            {{27, 8, -13}, 128, 16432, 23, 0},
            {{15, 10, -6}, 128, 16432, 24, 0},
            {{23, 8, 16}, 128, 16000, 25, 0},
            {{19, 8, 27}, 128, 16000, 26, 0},
            {{-9, 8, 29}, 128, 14000, 27, 0},
            {{-7, 12, 14}, 128, 19000, 28, 0},
            {{3, 8, 4}, 128, 16000, 100, 0},
            {{-26, 9, -3}, 128, 14000, 30, 0},
            {{-25, 9, 25}, 128, 14000, 31, 0},
            {{-17, 14, 28}, 128, 8192, 32, 0},
            {{19, 14, 28}, 128, 16000, 33, 0},
            {{22, 6, 8}, 128, 16000, 34, 0},
            {{0, 10, -4}, 128, 16000, 29, 0},
            {{25, 8, -10}, 128, 16000, 36, 0},
            {{24, 13, -20}, 128, 16000, 37, 0},
            {{-2, 7, -14}, 128, 14000, 38, 0},
            {{0, 13, -4}, 128, 14000, 39, 0},
            {{16, 13, -1}, 128, 8192, 35, 0},
            {{-9, 10, 26}, 192, 8192, 41, 0},
            {{-9, 10, 27}, 192, 16000, 42, 0},
            {{-23, 10, 27}, 128, 16000, 43, 0},
            {{-27, 8, 22}, 128, 8192, 44, 0},
            {{-27, 10, -4}, 256, 18000, 45, 0},
            {{0, 13, -4}, 256, 16432, 46, 0},
            {{-2, 13, 11}, 256, 16432, 41, 0},
            {{-9, 10, 27}, 192, 16000, 48, 0},
            {{-23, 10, 27}, 128, 16000, 49, 0},
            {{-27, 8, 22}, 128, 8192, 50, 0},
            {{-27, 10, -4}, 256, 18000, 51, 0},
            {{0, 10, -4}, 256, 16432, 52, 0},
            {{0, 10, -19}, 256, 16432, 53, 0},
            {{25, 10, -19}, 256, 16432, 54, 0},
            {{25, 10, -10}, 256, 16432, 55, 0},
            {{14, 10, 1}, 256, 16432, 56, 0},
            {{2, 10, 1}, 256, 16432, 47, 0},
            {{-2, 10, 11}, 256, 16432, 47, 0},
            {{13, 9, 3}, 128, 12288, 59, 0},
            {{7, 11, -1}, 256, 8192, 60, 0},
            {{-3, 9, -8}, 256, 12288, 61, 0},
            {{-2, 11, 0}, 256, 12288, 58, 0},
            {{2, 9, 3}, 128, 12288, 63, 0},
            {{-4, 11, 16}, 128, 16432, 64, 0},
            {{-9, 9, 20}, 128, 16432, 65, 0},
            {{-11, 11, 27}, 128, 8192, 66, 0},
            {{20, 11, 27}, 128, 8192, 67, 0},
            {{22, 11, 27}, 128, 19000, 68, 0},
            {{22, 11, 9}, 128, 19000, 69, 0},
            {{12, 10, 3}, 128, 16432, 62, 0},
            {{25, 12, 7}, 128, 16000, 71, 0},
            {{15, 13, -4}, 128, 14000, 72, 0},
            {{27, 12, -13}, 128, 12288, 73, 0},
            {{23, 11, -19}, 128, 14000, 74, 0},
            {{-2, 8, -18}, 128, 14000, 75, 0},
            {{-2, 12, 4}, 128, 19000, 76, 0},
            {{-4, 11, 14}, 128, 16432, 77, 0},
            {{-15, 10, 27}, 128, 16432, 78, 0},
            {{-25, 8, 27}, 128, 8192, 79, 0},
            {{-26, 6, 4}, 128, 16000, 80, 0},
            {{-26, 6, -4}, 128, 14000, 81, 0},
            {{-3, 13, -4}, 128, 19000, 82, 0},
            {{3, 8, 4}, 128, 16000, 16, 0},
            {{3, 12, 4}, 128, 19000, 84, 0},
            {{-7, 6, 14}, 128, 16432, 85, 0},
            {{-15, 13, 27}, 128, 16432, 86, 0},
            {{25, 6, 25}, 128, 16000, 70, 0},
            {{-16, 5, 14}, 256, 19000, 88, 0},
            {{18, 5, 4}, 256, 19000, 89, 0},
            {{-18, 5, -8}, 256, 19000, 90, 0},
            {{18, 5, -18}, 256, 19000, 91, 0},
            {{-18, 5, -18}, 256, 19000, 92, 0},
            {{18, 5, -5}, 256, 19000, 93, 0},
            {{-18, 5, 5}, 256, 19000, 94, 0},
            {{18, 5, 15}, 256, 19000, 95, 0},
            {{-18, 5, 18}, 256, 19000, 96, 0},
            {{18, 5, 18}, 256, 19000, 87, 0},
            {{18, 5, 18}, 128, 19000, 87, 0},
            {{20, 6, 27}, 128, 19000, 98, 0},
            {{20, 6, 27}, 128, 19000, 99, 0},
            {{-24, 6, -6}, 128, 8192, 101, 0},
            {{-28, 6, 0}, 128, 16000, 16, 0},
        };
        CopyBytes(sizeof(grid1), (int)seaMapOne, (int)grid1);
        CopyBytes(sizeof(stage1), (int)seaStageOne, (int)&stage1);
        CopyBytes(sizeof(route1), (int)seaRoutesOne, (int)route1);
    }
    {
        char map2[0x1001];
        memcpy(map2, (const void *)seaMapTextTwo, sizeof(map2));
        SubStage setup2 = {
            36000, 8, 0, 200, 0, 640, 24576, 0, 640, 16384, 0,
            {{0, 11, -28}, 16384, {0, 0, 0}, 12288, 0, 1},
            {
                {{-22, 16, -15}, 2000, {0, 2048, 0}, 0, 8192, 1, 0, 0},
                {{21, 14, -18}, 2000, {0, -512, 0}, 0, 8192, 1, 0, 5},
                {{-28, 14, 22}, 2000, {0, 2048, 0}, 0, 12000, 1, 3, 36},
                {{0, 13, -26}, 3000, {0, 0, 0}, 0, 8192, 1, 0, 20},
                {{2, 12, 1}, 2000, {0, 2048, 0}, 0, 8192, 1, 0, 26},
                {{0, 14, -2}, 2000, {0, -1024, 0}, 0, 8192, 1, 0, 30},
                {{-9, 6, 22}, 2000, {2048, -1024, 0}, 0, 8192, 0, 0, 33},
                {{-28, 12, 22}, 6000, {0, 2048, 0}, 4096, 16000, 1, 2, 36},
                {{25, 12, 22}, 2000, {0, 2048, 0}, 4096, 4096, 0, 0, 44},
                {{0, 15, 20}, 3000, {0, 1024, 0}, 0, 4096, 1, 0, 44},
                {{-28, 12, 22}, 2000, {0, 2048, 0}, 4096, 16000, 1, 0, 49},
                {{27, 13, 18}, 3000, {0, 2048, 0}, 4096, 16000, 1, 3, 57},
            },
        };
        SubWaypoint path2[128] = {
            {{-20, 14, -27}, 128, 16000, 1, 0},
            {{-7, 12, -26}, 128, 8192, 2, 0},
            {{-8, 12, -16}, 128, 16000, 3, 0},
            {{-10, 12, -12}, 128, 8192, 4, 0},
            {{-22, 14, -15}, 128, 16000, 0, 0},
            {{16, 12, -27}, 128, 8192, 6, 0},
            {{0, 12, -27}, 128, 16000, 7, 0},
            {{-5, 10, -22}, 128, 16000, 20, 0},
            {{-10, 12, -12}, 128, 8192, 9, 0},
            {{2, 12, -9}, 128, 16000, 10, 0},
            {{22, 13, -8}, 128, 16000, 11, 0},
            {{21, 12, -18}, 128, 16000, 5, 0},
            {{-28, 6, 7}, 128, 16000, 37, 0},
            {{-8, 6, 4}, 128, 14000, 14, 0},
            {{-7, 8, 0}, 128, 16000, 15, 0},
            {{23, 8, -7}, 128, 14000, 16, 0},
            {{25, 14, 18}, 128, 16000, 17, 0},
            {{-10, 8, 20}, 128, 14000, 18, 0},
            {{-17, 10, 28}, 128, 14000, 19, 0},
            {{-28, 14, 22}, 128, 16000, 12, 0},
            {{-8, 12, -13}, 128, 12288, 21, 0},
            {{12, 13, -7}, 128, 12288, 22, 0},
            {{22, 13, -9}, 128, 12000, 23, 0},
            {{22, 13, -24}, 128, 12288, 5, 0},
            {{22, 14, -13}, 128, 12000, 25, 0},
            {{24, 14, -24}, 128, 8192, 11, 0},
            {{-6, 10, -6}, 128, 14000, 27, 0},
            {{-24, 14, -3}, 128, 16000, 28, 0},
            {{-26, 12, 6}, 128, 16000, 29, 0},
            {{2, 14, 1}, 128, 14000, 26, 0},
            {{-15, 14, 4}, 128, 8192, 31, 0},
            {{-15, 14, 16}, 128, 16000, 32, 0},
            {{-2, 14, 16}, 128, 16000, 33, 0},
            {{-2, 14, 4}, 128, 16000, 30, 0},
            {{1, 12, 18}, 128, 4096, 35, 0},
            {{-10, 12, 23}, 128, 8192, 26, 0},
            {{-28, 12, 7}, 128, 16000, 37, 0},
            {{-8, 10, 4}, 128, 14000, 38, 0},
            {{-7, 12, -2}, 128, 16000, 39, 0},
            {{24, 13, -7}, 128, 19000, 40, 0},
            {{25, 14, 18}, 128, 16000, 41, 0},
            {{-10, 12, 20}, 128, 14000, 42, 0},
            {{-17, 10, 28}, 128, 14000, 43, 0},
            {{-28, 14, 22}, 128, 16000, 36, 0},
            {{24, 15, 20}, 128, 8192, 45, 0},
            {{24, 15, 26}, 128, 4096, 46, 0},
            {{-9, 15, 28}, 128, 16000, 47, 0},
            {{-9, 15, 20}, 128, 4096, 44, 0},
            {{0, 12, 19}, 128, 4096, 46, 0},
            {{-28, 12, 22}, 128, 8192, 50, 0},
            {{-17, 11, 28}, 128, 8192, 51, 0},
            {{-10, 10, 20}, 128, 8192, 52, 0},
            {{25, 13, 18}, 128, 16000, 53, 0},
            {{24, 10, -7}, 128, 4096, 54, 0},
            {{-7, 11, 0}, 128, 16000, 55, 0},
            {{-8, 11, 4}, 128, 8192, 56, 0},
            {{-28, 10, 7}, 128, 8192, 49, 0},
            {{27, 13, 7}, 128, 12288, 58, 0},
            {{14, 13, 7}, 128, 8192, 59, 0},
            {{15, 13, 18}, 128, 12288, 60, 0},
            {{1, 13, 18}, 128, 8192, 61, 0},
            {{1, 13, 7}, 128, 12288, 62, 0},
            {{14, 13, 8}, 128, 8192, 63, 0},
            {{15, 13, 18}, 128, 12288, 64, 0},
            {{27, 13, 18}, 128, 8192, 57, 0},
        };
        CopyBytes(sizeof(map2), (int)seaMapTwo, (int)map2);
        CopyBytes(sizeof(setup2), (int)seaStageTwo, (int)&setup2);
        CopyBytes(sizeof(path2), (int)seaRoutesTwo, (int)path2);
    }
    {
        char map3[0x1001];
        memcpy(map3, (const void *)seaMapTextThree, sizeof(map3));
        SubStage mission3 = {
            36000, 8, 0, 256, 1, 640, 36000, 0, 640, 33000, 0,
            {{0, 9, 0}, 16384, {0, 0, 0}, 16500, 0, 1},
            {
                {{0, 4, 16}, 700, {0, 2048, 0}, 2000, 26000, 1, 2, 0},
                {{3, 4, 16}, 700, {0, 2048, 0}, 700, 26000, 1, 3, 8},
                {{-28, 4, 0}, 700, {0, 0, 0}, 700, 26000, 1, 0, 16},
                {{0, 4, 20}, 700, {0, -1024, 0}, 0, 26000, 1, 3, 0},
                {{3, 4, 27}, 700, {0, 1536, 0}, 0, 26000, 1, 3, 8},
                {{-2, 10, 11}, 700, {0, 0, 0}, 0, 26000, 1, 0, 16},
                {{-14, 13, -14}, 700, {0, 0, 0}, 0, 26000, 1, 3, 25},
                {{-15, 12, -21}, 700, {0, 0, 0}, 700, 26000, 1, 3, 25},
                {{12, 10, 3}, 3000, {0, -1024, 0}, 0, 2000, 0, 0, 0},
                {{25, 12, -9}, 3000, {0, 2048, 0}, 4096, 4096, 0, 0, 0},
                {{20, 5, 27}, 100, {0, 2048, 0}, 8192, 24000, 0, 0, 0},
                {{25, 12, -9}, 3000, {0, -1024, 0}, 4096, 16000, 0, 0, 0},
            },
        };
        SubWaypoint route3[128] = {
            {{0, 10, 0}, 320, 26000, 1, 0},
            {{-15, 4, -15}, 320, 26000, 2, 0},
            {{15, 4, -20}, 320, 26000, 3, 0},
            {{15, 12, -4}, 320, 26000, 4, 0},
            {{-15, 4, 8}, 320, 26000, 5, 0},
            {{0, 12, 20}, 320, 26000, 6, 0},
            {{20, 4, 14}, 320, 26000, 7, 0},
            {{0, 10, 0}, 320, 26000, 0, 0},
            {{0, 10, 0}, 320, 26000, 9, 0},
            {{0, 6, 20}, 320, 26000, 10, 0},
            {{20, 4, 14}, 320, 26000, 11, 0},
            {{-15, 8, 8}, 320, 26000, 12, 0},
            {{-15, 6, -15}, 320, 26000, 13, 0},
            {{15, 8, -4}, 320, 26000, 14, 0},
            {{15, 12, -20}, 320, 26000, 15, 0},
            {{2, 9, 0}, 320, 26000, 8, 0},
            {{-14, 6, 14}, 320, 26000, 17, 0},
            {{14, 9, 4}, 320, 26000, 18, 0},
            {{14, 7, -14}, 320, 26000, 19, 0},
            {{-14, 9, -14}, 320, 26000, 20, 0},
            {{14, 9, -5}, 320, 26000, 21, 0},
            {{-14, 6, 5}, 320, 26000, 22, 0},
            {{14, 8, 14}, 320, 26000, 23, 0},
            {{-14, 7, 14}, 320, 26000, 24, 0},
            {{14, 5, 14}, 320, 26000, 16, 0},
            {{-10, 8, 10}, 320, 26000, 26, 0},
            {{10, 10, 14}, 320, 26000, 27, 0},
            {{18, 9, 8}, 320, 26000, 28, 0},
            {{0, 10, 0}, 320, 26000, 29, 0},
            {{16, 8, -14}, 320, 26000, 30, 0},
            {{14, 9, -15}, 320, 26000, 31, 0},
            {{-14, 6, 12}, 320, 26000, 32, 0},
            {{0, 10, 15}, 320, 26000, 25, 0},
            {{14, 5, 14}, 320, 26000, 25, 0},
            {{14, 5, 14}, 320, 26000, 35, 0},
            {{14, 8, 14}, 320, 26000, 36, 0},
            {{-14, 6, 14}, 320, 26000, 37, 0},
            {{-14, 5, 5}, 320, 26000, 38, 0},
            {{-14, 10, -14}, 320, 26000, 39, 0},
            {{14, 4, -14}, 320, 26000, 40, 0},
            {{14, 10, 4}, 320, 26000, 41, 0},
            {{14, 10, -5}, 320, 26000, 42, 0},
            {{-10, 5, 10}, 320, 26000, 34, 0},
        };
        CopyBytes(sizeof(map3), (int)seaMapThree, (int)map3);
        CopyBytes(sizeof(mission3), (int)seaStageThree, (int)&mission3);
        CopyBytes(sizeof(route3), (int)seaRoutesThree, (int)route3);
    }
    {
        char map4[0x1001];
        memcpy(map4, (const void *)seaMapTextFour, sizeof(map4));
        SubStage settings4 = {
            36000, 8, 0, 400, 0, 624, 25600, 0, 576, 23776, 0,
            {{0, 8, -13}, 16384, {0, 0, 0}, 12288, 1, 1},
            {
                {{6, 12, 30}, 4100, {0, 1024, 0}, 0, 8192, 1, 2, 26},
                {{-3, 11, 26}, 3100, {0, 512, 0}, 0, 9830, 1, 3, 40},
                {{-8, 13, -16}, 2100, {0, 1024, 0}, 0, 8192, 1, 0, 2},
                {{-22, 13, -27}, 1900, {0, 1024, 0}, 0, 8192, 1, 0, 4},
                {{0, 10, -15}, 2400, {0, -1024, 0}, 0, 8192, 1, 0, 6},
                {{19, 12, -5}, 2600, {0, -1024, 0}, 0, 9830, 1, 0, 8},
                {{0, 8, 7}, 1800, {0, -1024, 0}, 0, 12288, 1, 0, 12},
                {{30, 13, 6}, 1900, {0, 0, 0}, 0, 6144, 1, 0, 21},
                {{20, 13, -26}, 2049, {0, -512, 0}, 0, 8192, 1, 0, 0},
                {{29, 12, 23}, 2049, {0, -1024, 0}, 0, 8192, 1, 0, 41},
                {{-20, 10, 9}, 2049, {0, 0, 0}, 4096, 8192, 1, 3, 45},
                {{0, 9, 19}, 3073, {0, 1024, 0}, 4096, 12288, 1, 0, 16},
            },
        };
        SubWaypoint route4[128] = {
            {{-6, 15, -23}, 128, 9830, 1, 0},
            {{-6, 12, -17}, 128, 6144, 2, 0},
            {{22, 15, -15}, 128, 8192, 3, 0},
            {{22, 12, -25}, 128, 6144, 0, 0},
            {{7, 14, -26}, 128, 9830, 5, 0},
            {{4, 12, -15}, 128, 9830, 6, 0},
            {{-25, 9, -16}, 128, 8192, 7, 0},
            {{-26, 13, -25}, 128, 9830, 4, 0},
            {{-4, 14, -5}, 128, 12288, 9, 0},
            {{-4, 8, -14}, 128, 9830, 10, 0},
            {{18, 9, -14}, 128, 9830, 11, 0},
            {{13, 15, -5}, 128, 6144, 8, 0},
            {{-16, 8, 7}, 192, 9830, 13, 0},
            {{16, 8, -21}, 192, 12288, 14, 0},
            {{-16, 8, -21}, 192, 9830, 15, 0},
            {{16, 8, 7}, 192, 12288, 12, 0},
            {{16, 9, 19}, 192, 12288, 17, 0},
            {{-16, 9, -9}, 192, 14000, 18, 0},
            {{16, 9, -9}, 192, 12288, 19, 0},
            {{-16, 9, 19}, 192, 14000, 16, 0},
            {{30, 13, 9}, 128, 6144, 21, 0},
            {{18, 14, 9}, 128, 6144, 22, 0},
            {{11, 13, 9}, 128, 14000, 23, 0},
            {{-3, 13, 9}, 128, 6144, 24, 0},
            {{-3, 13, 3}, 128, 8192, 25, 0},
            {{29, 13, 3}, 128, 6144, 20, 0},
            {{11, 15, 29}, 128, 12288, 27, 0},
            {{18, 14, 22}, 128, 12288, 28, 0},
            {{16, 15, 17}, 128, 9830, 29, 0},
            {{12, 16, 12}, 128, 9830, 30, 0},
            {{15, 15, 8}, 128, 9830, 31, 0},
            {{14, 16, 5}, 128, 9830, 32, 0},
            {{13, 14, 0}, 128, 9830, 33, 0},
            {{8, 13, -4}, 128, 12288, 34, 0},
            {{-5, 12, -5}, 128, 14000, 35, 0},
            {{-7, 10, 0}, 128, 12288, 36, 0},
            {{-3, 12, 11}, 128, 9830, 37, 0},
            {{-5, 13, 16}, 128, 16000, 38, 0},
            {{-3, 12, 22}, 128, 16000, 39, 0},
            {{-3, 11, 26}, 128, 12288, 40, 0},
            {{6, 13, 28}, 128, 12288, 26, 0},
            {{12, 11, 21}, 128, 8192, 42, 0},
            {{0, 10, 22}, 128, 9830, 43, 0},
            {{0, 10, 16}, 128, 8192, 44, 0},
            {{15, 11, 17}, 128, 9830, 41, 0},
            {{-19, 12, 13}, 128, 8192, 46, 0},
            {{-22, 12, 21}, 128, 6144, 47, 0},
            {{-17, 13, 23}, 128, 2457, 48, 0},
            {{-20, 14, 25}, 128, 2457, 49, 0},
            {{-22, 14, 26}, 128, 2457, 50, 0},
            {{-21, 15, 29}, 128, 2457, 51, 0},
            {{-18, 12, 29}, 128, 2457, 52, 0},
            {{-4, 12, 29}, 128, 4096, 53, 0},
            {{-1, 15, 19}, 128, 8192, 54, 0},
            {{-7, 15, -2}, 128, 9830, 55, 0},
            {{-17, 15, -2}, 128, 8192, 56, 0},
            {{-16, 14, 7}, 128, 9830, 45, 0},
        };
        CopyBytes(sizeof(map4), (int)seaMapFour, (int)map4);
        CopyBytes(sizeof(settings4), (int)seaStageFour, (int)&settings4);
        CopyBytes(sizeof(route4), (int)seaRoutesFour, (int)route4);
    }
    {
        char map5[0x1001];
        memcpy(map5, (const void *)seaMapTextFive, sizeof(map5));
        SubStage stage5 = {
            36000, 8, 0, 300, 1, 1024, 34816, 0, 1024, 34816, 0,
            {{0, 8, -12}, 16384, {0, 0, 0}, 17408, 0, 1},
            {
                {{-28, 12, 0}, 5000, {0, 2048, 0}, 8192, 16384, 1, 2, 12},
                {{-10, 14, 8}, 2100, {0, 1024, 0}, 8192, 20480, 1, 0, 0},
                {{12, 14, 10}, 2100, {0, 2048, 0}, 8192, 20480, 1, 0, 1},
                {{10, 12, -8}, 2100, {0, -1024, 0}, 12288, 20480, 1, 0, 3},
                {{-14, 14, -10}, 2100, {0, 0, 0}, 12288, 20480, 1, 0, 4},
                {{15, 8, -12}, 2305, {0, 0, 0}, 12288, 24576, 1, 0, 8},
                {{-15, 8, 18}, 2305, {0, 2048, 0}, 12288, 24576, 1, 0, 11},
                {{-18, 8, -8}, 2305, {0, 1024, 0}, 12288, 24576, 1, 0, 9},
                {{-28, 12, 8}, 3400, {0, 2048, 0}, 8192, 16384, 1, 3, 12},
                {{-28, 14, 30}, 3400, {0, 2048, 0}, 0, 6144, 1, 3, 39},
                {{-20, 10, 10}, 4096, {0, 0, 0}, 4096, 8192, 0, 0, 45},
                {{0, 9, 20}, 4096, {0, 1024, 0}, 4096, 12288, 0, 0, 16},
            },
        };
        SubWaypoint routes5[128] = {
            {{0, 14, 10}, 128, 24576, 1, 0},
            {{14, 14, 3}, 128, 20480, 2, 0},
            {{14, 14, -3}, 128, 20480, 3, 0},
            {{0, 14, -10}, 128, 24576, 4, 0},
            {{-14, 14, -3}, 128, 20480, 5, 0},
            {{-14, 14, 3}, 128, 20480, 0, 0},
            {{0, 10, 9}, 128, 24576, 11, 0},
            {{11, 8, 4}, 128, 20480, 6, 0},
            {{11, 8, -4}, 128, 24576, 7, 0},
            {{0, 10, -9}, 128, 24576, 8, 0},
            {{-11, 8, -4}, 128, 20480, 9, 0},
            {{-11, 8, 4}, 128, 24576, 10, 0},
            {{-28, 15, -29}, 128, 8192, 13, 0},
            {{-6, 15, -28}, 128, 8192, 14, 0},
            {{-6, 15, -26}, 64, 6144, 15, 0},
            {{24, 15, -25}, 128, 8192, 16, 0},
            {{27, 11, -23}, 128, 9830, 17, 0},
            {{27, 11, -20}, 128, 6144, 18, 0},
            {{27, 13, -17}, 128, 8192, 19, 0},
            {{24, 14, -17}, 128, 8192, 20, 0},
            {{0, 15, -17}, 128, 24576, 21, 0},
            {{-10, 15, -10}, 128, 20480, 22, 0},
            {{-17, 15, -9}, 128, 14000, 23, 0},
            {{-19, 15, -7}, 128, 16384, 24, 0},
            {{-28, 15, -8}, 128, 12288, 25, 0},
            {{-28, 15, -20}, 128, 8192, 26, 0},
            {{-17, 9, -21}, 128, 6144, 27, 0},
            {{-10, 10, -22}, 128, 9830, 28, 0},
            {{-9, 11, -24}, 128, 9830, 29, 0},
            {{0, 12, -24}, 128, 14000, 30, 0},
            {{25, 12, -24}, 128, 16384, 31, 0},
            {{27, 11, -22}, 128, 6144, 32, 0},
            {{26, 11, -19}, 128, 6144, 33, 0},
            {{22, 13, -17}, 128, 8192, 34, 0},
            {{0, 14, -17}, 128, 24576, 35, 0},
            {{-9, 15, -11}, 128, 16384, 36, 0},
            {{-17, 15, -9}, 128, 14000, 37, 0},
            {{-19, 15, -7}, 128, 12288, 38, 0},
            {{-28, 15, -8}, 128, 9830, 12, 0},
            {{-26, 14, 28}, 128, 8192, 40, 0},
            {{-25, 14, 24}, 128, 6144, 41, 0},
            {{-24, 14, 21}, 128, 12288, 42, 0},
            {{-24, 13, 19}, 128, 8192, 43, 0},
            {{-25, 13, 15}, 128, 9830, 44, 0},
            {{-25, 14, 13}, 128, 6144, 45, 0},
            {{-26, 14, 10}, 128, 12288, 46, 0},
            {{-26, 14, 7}, 128, 6144, 47, 0},
            {{-25, 15, -7}, 128, 16384, 48, 0},
            {{-18, 15, -7}, 128, 12288, 49, 0},
            {{-14, 12, 10}, 128, 24576, 50, 0},
            {{-2, 11, 18}, 128, 24576, 51, 0},
            {{5, 12, 21}, 128, 20480, 52, 0},
            {{10, 13, 21}, 128, 12288, 53, 0},
            {{10, 15, 28}, 128, 12288, 54, 0},
            {{7, 12, 29}, 128, 9830, 55, 0},
            {{-13, 15, 28}, 128, 8192, 56, 0},
            {{-21, 15, 28}, 128, 12288, 39, 0},
        };
        CopyBytes(sizeof(map5), (int)seaMapFive, (int)map5);
        CopyBytes(sizeof(stage5), (int)seaStageFive, (int)&stage5);
        CopyBytes(sizeof(routes5), (int)seaRoutesFive, (int)routes5);
    }
    {
        int speeds[19] = {
            -32, -16, -12, -9, -6, -4, -3, -2, -1, 0,
            1, 2, 3, 4, 6, 9, 12, 16, 32,
        };
        s16 pitchGain[33] = {
            -64, -60, -56, -52, -48, -44, -40, -36, -32, -28, -24,
            -20, -16, -12, -8, -4, 0, 4, 8, 12, 16, 20,
            24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64,
        };
        s16 yawSpeed[33] = {
            -128, -120, -112, -104, -96, -88, -80, -72, -64, -56, -48,
            -40, -32, -24, -16, -8, 0, 8, 16, 24, 32, 40,
            48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 128,
        };
        s16 rollTurn[33] = {
            -32, -30, -28, -26, -24, -22, -20, -18, -16, -14, -12,
            -10, -8, -6, -4, -2, 0, 2, 4, 6, 8, 10,
            12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
        };
        s16 bankAngles[33] = {
            -128, -120, -112, -104, -96, -88, -80, -72, -64, -56, -48,
            -40, -32, -24, -16, -8, 0, 8, 16, 24, 32, 40,
            48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 128,
        };
        SubView views[5] = {
            {{-341, 0, 0}, 256, 128, 1, 0, 16, 4, 512, 512, 16},
            {{-170, 0, 0}, 128, 144, 1, 0, 16, 4, 512, 512, 16},
            {{-910, 0, 0}, 128, 80, 0, 1, 16, 4, 512, 512, 16},
            {{-113, 0, 0}, 0, 144, 0, 0, 64, 48, 512, 512, 16},
            {{-967, 0, 0}, 2048, 128, 0, 1, 16, 4, 4096, 512, 16},
        };
        SubPlayer player = {
            {0, 11, -28},
            16384,
            {0, 0, 0},
            {4096, 0, 0},
            {0, 4096, 0},
            {0, 0, 4096},
            {0, 0, 0},
            {0, 0, 0},
            {-341, 0, 0},
            {0, 0, 0},
            {0, 0, 0},
            {-682, 0, 0},
            {0, 0, 0},
            0,
            0,
            256,
            {0, 0, 0},
            {0, 0, 0},
            0,
            1,
            0,
            0,
            9,
            0,
            1,
            0,
            0,
            0,
            0,
        };
        CopyBytes(sizeof(speeds), (int)&subSpeeds[0], (int)speeds);
        CopyBytes(sizeof(pitchGain), (int)cameraPitchLeanTable, (int)pitchGain);
        CopyBytes(sizeof(yawSpeed), (int)cameraYawLeanTable, (int)yawSpeed);
        CopyBytes(sizeof(rollTurn), (int)cameraRollLeanTable, (int)rollTurn);
        CopyBytes(sizeof(bankAngles), (int)playerSubLeanTable, (int)bankAngles);
        CopyBytes(sizeof(views), (int)&subViews[0].rotation, (int)views);
        CopyBytes(sizeof(player), (int)&playerSubX, (int)&player);
    }
    {
        u32 wakeColors[20] = {
            0x7FC0C0C0, 0x7F606060, 0x7F606060, 0x7F202020,
            0x7F808000, 0x7F404000, 0x7F404000, 0x7F202000,
            0x7F0000FF, 0x7F000080, 0x7F000080, 0x7F000020,
            0x7FFF0000, 0x7F800000, 0x7F800000, 0x7F200000,
            0x7F00A000, 0x7F005000, 0x7F005000, 0x7F002800,
        };
        u32 burstColors[6] = {
            0x7FC0C0C0, 0x7F606000, 0x7F404000, 0x7F202000, 0x7F101000, 0x7F000000,
        };
        torpedoesMissed = 0;
        torpedoStartSide = 16;
        torpedoStartDown = 4;
        torpedoTrailTime = 16;
        CopyBytes(sizeof(wakeColors), (int)torpedoTrailColours, (int)wakeColors);
        CopyBytes(sizeof(burstColors), (int)torpedoTrailShades, (int)wakeColors);
    }
}
#pragma function(memcpy)

/* WHAT IT DOES: Holds the steps of the submarine game to the clock and decides whether another
 *      step is due before the picture is drawn.
 * HOW: Measures the time since the last step began. When it is shorter than a step the routine
 *      waits in a loop and ends the steps for this picture. When it is longer the first time,
 *      one more step is run to catch up and the delay is counted; the second time in a row the
 *      steps end all the same, so at most two are run for one picture.
 * Entry: the graphics record.
 * Exit: nothing; subStepsDone tells whether the picture is due. */
/* @implements 0x00782B91 ff7 KeepSubStepTime */
void KeepSubStepTime(SubmarineGraphics *graphics)
{
    int elapsed[2];
    double ticks[1];

    *(int *)ticks = 0;
    *(int *)((char *)ticks + 4) = 0;
    ReadClockCounter((int)subStepEndClock);
    SubtractClockTime((int)subStepEndClock, (int)subStepStartClock, (int)elapsed);
    ticks[0] = ClockTimeToDouble((ClockReading *)elapsed);
    if (subStepsDone) {
        if (ticks[0] <= subStepTicks) {
            while (ticks[0] < subStepTicks) {
                ReadClockCounter((int)subStepEndClock);
                SubtractClockTime((int)subStepEndClock, (int)subStepStartClock, (int)elapsed);
                ticks[0] = ClockTimeToDouble((ClockReading *)elapsed);
            }
            subStepsDone = 1;
            *(int *)&subLateTicks = 0;
            subLateTicksUpper = 0;
        } else {
            subLateTicks = ticks[0] - subStepTicks;
            subStepsDone = 0;
            graphics->framesCounted += 1.0;
        }
        subStepRepeated = 0;
    } else if (ticks[0] <= subStepTicks) {
        while (ticks[0] < subStepTicks) {
            ReadClockCounter((int)subStepEndClock);
            SubtractClockTime((int)subStepEndClock, (int)subStepStartClock, (int)elapsed);
            ticks[0] = ClockTimeToDouble((ClockReading *)elapsed);
        }
        subStepsDone = 1;
        *(int *)&subLateTicks = 0;
        subLateTicksUpper = 0;
    } else if (!subStepRepeated) {
        subLateTicks = ticks[0] - subStepTicks;
        subStepsDone = 0;
        subStepRepeated = 1;
        graphics->framesCounted += 1.0;
    } else {
        subStepsDone = 1;
        subStepRepeated = 0;
        *(int *)&subLateTicks = 0;
        subLateTicksUpper = 0;
    }
}
