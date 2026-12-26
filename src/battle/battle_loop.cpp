#include "game.h"

/* WHAT IT DOES: Sets up drawing, sound and memory when a battle starts.
 * HOW: Clears the battle's records, chooses whether models come from converted files, and sets
 *      the projection to 90 degrees with depths from 250 to 64,000. The screen mode gives the
 *      place and size of the battle picture and of the view centre; in mode 1 the small picture
 *      stands in the middle of a 640 by 480 screen. The pictures of the battle menu are loaded
 *      last.
 * Entry: the graphics state.
 * Exit: nothing; the graphics state and the settings of the battle picture are set. */
/* @implements 0x0041B270 ff7 EnterBattle */
void EnterBattle(GraphicsState *graphics)
{
    int skeletonFlags;

    LogText("[BATTLE] Entering FRAME_INITIALIZE\n");
    InitBattleState(graphics);
    if (battleFilesConverted) {
        SetSourceConversion(0);
    } else {
        SetSourceConversion(1);
    }
    PsxSetColumnOrder(1);
    PsxSetViewSize(0, 0x406e0000);
    skeletonFlags = 0x8051;
    SetSkeletonFlags(&skeletonFlags);
    graphics->viewCenterX = 0.0f;
    graphics->viewCenterY = 0.0f;
    graphics->viewAngle = 90.0f;
    graphics->nearPlane = 0x437a0000;
    graphics->farPlane = 64000.0f;
    SetProjection(*(int *)((char *)graphics + 0x99c), graphics->nearPlane, *(int *)((char *)graphics + 0x9a4), *(int *)((char *)graphics + 0x9a8), *(int *)((char *)graphics + 0x9ac), (float)graphics->viewportWidth, (float)graphics->viewportHeight, graphics);
    battleResolutionMode = ReadScreenSizeMode();
    switch (battleResolutionMode) {
    case 0:
        battleCentreX = 0;
        battleCentreY = 37;
        *(int *)&battleViewX = 0;
        *(int *)&battleViewY = 0;
        battleViewWidth = 320;
        battleScreenHeight = 240;
        *(int *)&battleViewHeight = 166;
        battlePixelScale = 1;
        break;
    case 1:
        battleCentreX = 0;
        battleCentreY = 37;
        *(int *)&battleViewX = 160;
        *(int *)&battleViewY = 120;
        battleViewWidth = 320;
        battleScreenHeight = 240;
        *(int *)&battleViewHeight = 166;
        battlePixelScale = 1;
        break;
    case 2:
        battleCentreX = 0;
        battleCentreY = 74;
        *(int *)&battleViewX = 0;
        *(int *)&battleViewY = 0;
        battleViewWidth = 640;
        battleScreenHeight = 480;
        *(int *)&battleViewHeight = 332;
        battlePixelScale = 2;
    }
    battleViewRight = *(int *)&battleViewX + battleViewWidth + (-1);
    battleViewBottom = *(int *)&battleViewY + *(int *)&battleViewHeight + (-1);
    battleScreenCopyOption = graphics->useSystemMemory;
    LoadBattleMenuTextures();
    LogText("[BATTLE] Exitting FRAME_INITIALIZE\n");
}

/* WHAT IT DOES: Sets the steps, clocks and paths of a new battle to their start.
 * HOW: Keeps the party, takes over the number of the scene and the mode, and clears the marks
 *      by which the parts of the battle tell that they are done. It works out the time of a
 *      frame from the clock, 15 frames in a second, and sets the folders of the battle data and
 *      of the menu pictures.
 * Entry: the graphics state, for the speed of the clock.
 * Exit: nothing; the records of the battle are empty. */
/* @implements 0x0041B4E7 ff7 InitBattleState */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void InitBattleState(GraphicsState *graphics)
{
    int message[64];
    int member;

    ClearBattleRecords();
    for (member = 0; member < 4; member++) {
        savedPartyMembers[member] = partyMembers[member];
    }
    battlesFought = 0;
    currentScene = battleSceneNumber;
    battleModeFlags = battleExitFlags;
    mimicActionsLeft = 0;
    sprintf((int)message, (int)"[BATTLE] Scene# %d\n", currentScene);
    LogText((char *)message);
    entranceDone = 0;
    animRecordsDone = 0;
    battleSetupDone = 0;
    animationsDone = 0;
    pendingAnimationsDone = 0;
    pendingAnimationsStarted = 0;
    sceneLoadDone = 0;
    partySwitchPromptDone = 0;
    arenaIntervalDone = 0;
    arenaWaitFrame = 0;
    arenaPromptDone = 0;
    arenaPromptWaitFrame = 0;
    battleEndDone = 0;
    battleEndWaitFrame = 0;
    battleStep = 0;
    initStateSpare = 0;
    ((int (*)(double, int))DoubleToClockTime)(graphics->clockFrequency / battleFrameRate, (int)frameClockTime);
    frameTicks = graphics->clockFrequency / battleFrameRate;
    ReadClockCounter((int)nextFrameClock);
    AddClockTime((int)frameClockTime, (int)nextFrameClock);
    ((int (*)(double, int))DoubleToClockTime)(ClockTimeToDouble((ClockReading *)frameClockTime) * shortFrameShare, (int)shortFrameClock);
    clockStateSpare = 0;
    ReadClockCounter((int)battleStartClock);
    ((int (*)(double, int))DoubleToClockTime)(graphics->clockFrequency / timerRate, (int)timerClockTime);
    ReadClockCounter((int)nextTimerClock);
    AddClockTime((int)timerClockTime, (int)nextTimerClock);
    if (!frameLimitOn) {
        effectsAdvance = 1;
    }
    strcpy(battleDataPath, (const char *)dataPath);
    strcat(battleDataPath, (const char *)"BATTLE");
    SetBattleDataDir((s8 *)battleDataPath);
    if (battleFilesConverted) {
        SetBattleArchiveDir("/FF7/DATA/BATTLE");
    } else {
        SetBattleArchiveDir(battleDataPath);
    }
    strcpy(menuPicturePath, (const char *)dataPath);
    strcat(menuPicturePath, (const char *)"GRAPHICS/MENU");
    SetMenuGraphicsDir((int)menuPicturePath);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees everything when a battle is over.
 * HOW: Finishes the waiting loads, waits for the sounds and frees the camera file, the menu
 *      pictures and the 3D state. The view centre goes back to 0.
 * Entry: the graphics state.
 * Exit: nothing; the memory of the battle is free. */
/* @implements 0x0041B7ED ff7 LeaveBattle */
void LeaveBattle(BattleGraphicsState *graphics)
{
    LogText("[BATTLE] Entering FRAME_QUIT\n");
    WaitForEffectThread();
    WaitForSoundSet(15);
    CleanUpBattleState();
    FreeBattleMenuTextures();
    FreeBattle3d();
    PsxStoreScreenCentre(0, 0);
    graphics->projectionHeight = 0;
    LogText("[BATTLE] Exitting FRAME_QUIT\n");
}

/* WHAT IT DOES: Ends the state of a battle.
 * HOW: Sets the step and the count of battles to 0, frees the camera file and gives the party
 *      back its members.
 * Entry: nothing.
 * Exit: nothing; the party is as it was before the battle. */
/* @implements 0x0041B843 ff7 CleanUpBattleState */
void CleanUpBattleState(void)
{
    int message[64];
    int member;

    battleStep = 0;
    battlesFought = 0;
    FreeMemory((int)battleCameraFile, "C:\\FF7\\src\\Battle\\Battle.cpp", 323);
    battleCameraFile = 0;
    for (member = 0; member < 4; member++) {
        partyMembers[member] = savedPartyMembers[member];
    }
    sprintf((int)message, (int)"[BATTLE] endof battle.\n");
    LogText((char *)message);
}

/* WHAT IT DOES: Keeps the battle at its speed by waiting for the end of the frame.
 * HOW: Reads the clock until the time of a frame has passed. A frame that took too long is not
 *      waited for; the time that is too much is kept and the next frame is shortened by it.
 * Entry: a value that is not read.
 * Exit: nothing; the mark for a late frame is set or taken off. */
/* @implements 0x0041B8D5 ff7 WaitForFrameTime */
void WaitForFrameTime(int graphics)
{
    int elapsedClock[2];
    double elapsed[1];

    *(int *)elapsed = 0;
    *(int *)((char *)elapsed + 4) = 0;
    ReadClockCounter((int)frameEndClock);
    SubtractClockTime((int)frameEndClock, (int)frameStartClock, (int)elapsedClock);
    elapsed[0] = ClockTimeToDouble((ClockReading *)elapsedClock);
    if (!frameWasLate) {
        if (elapsed[0] <= frameTicks) {
            while (elapsed[0] < frameTicks) {
                ReadClockCounter((int)frameEndClock);
                SubtractClockTime((int)frameEndClock, (int)frameStartClock, (int)elapsedClock);
                elapsed[0] = ClockTimeToDouble((ClockReading *)elapsedClock);
            }
            frameWasLate = 0;
            *(int *)&lateTicks = 0;
            lateTicksHigh = 0;
        } else {
            lateTicks = elapsed[0] - frameTicks;
            frameWasLate = 1;
        }
    } else {
        while (frameTicks - lateTicks > elapsed[0]) {
            ReadClockCounter((int)frameEndClock);
            SubtractClockTime((int)frameEndClock, (int)frameStartClock, (int)elapsedClock);
            elapsed[0] = ClockTimeToDouble((ClockReading *)elapsedClock);
        }
        frameWasLate = 0;
        *(int *)&lateTicks = 0;
        lateTicksHigh = 0;
    }
}

/* WHAT IT DOES: Runs and draws one frame of the battle.
 * HOW: Checks the frame rate against its limits, clears the screen and draws the scene. When
 *      the rate is outside the limits and the last frame was late, the scene first runs without
 *      drawing and then a second time with it. The solid parts are drawn before the blended
 *      ones, and the camera is moved after them. The battle menu runs four steps in a frame and
 *      draws only the last. With the debug flag set it writes the scene number, the frame rate
 *      and its limits on the screen.
 * Entry: the graphics state.
 * Exit: nothing. */
/* @implements 0x0041BA23 ff7 RunBattleFrame */
void RunBattleFrame(GraphicsState *graphics)
{
    int textContext;
    int debugLine[50];
    int i;
    int notUsed[2];
    int red;
    int clearGreen;
    int clearBlue;
    int backAlpha;
    int steps;
    int oneSceneOption;
    int wrongRate;
    int unused[2];
    int theWasSkipped;

    ReadClockCounter((int)frameStartClock);
    if (frameLimitOn) {
        if (graphics->framesPerSecond < lowestFrameRate || graphics->framesPerSecond > highestFrameRate) {
            wrongRate = 1;
        } else {
            wrongRate = 0;
        }
    } else {
        wrongRate = 0;
    }
    UpdateEffectTextures();
    ResetInstancePool(graphics);
    ResetSpritePools(graphics);
    ResetDepthSortedDrawings(graphics);
    ResetDeferredDrawings(graphics);
    if (!battlePaused) {
        ResetBattleRenderList();
    }
    clearBlue = 0;
    clearGreen = 0;
    red = 0;
    backAlpha = 0x3f800000;
    SetViewport(*(int *)&battleViewX, *(int *)&battleViewY, battleViewWidth, battleScreenHeight, graphics);
    SetBackgroundColour((int)&red, graphics);
    ClearScreenParts(1, 1, 1, graphics);
    oneSceneOption = 0;
    if (BeginScene(oneSceneOption, graphics)) {
        PsxStoreScreenCentre(battleCentreX, battleCentreY);
        graphics->projectionHeight = battleScreenHeight;
        SetViewport(*(int *)&battleViewX, *(int *)&battleViewY, battleViewWidth, *(int *)&battleViewHeight, graphics);
        if (wrongRate) {
            theWasSkipped = 0;
            if (battlePaused) {
                effectsAdvance = 0;
            } else {
                effectsAdvance = 1;
            }
            if (frameWasLate) {
                SetPrimitiveDrawing(0);
            } else {
                SetPrimitiveDrawing(1);
            }
            RunBattleSteps(graphics);
            if (frameWasLate) {
                WaitForFrameTime((int)graphics);
                frameWasLate = 0;
                SetPrimitiveDrawing(1);
                graphics->framesCounted += 1.0;
                ReadClockCounter((int)frameStartClock);
                RunBattleSteps(graphics);
                theWasSkipped = 1;
            }
        } else {
            if (battlePaused) {
                effectsAdvance = 0;
            } else {
                effectsAdvance = 1;
            }
            rateStateSpareA = 0;
            rateStateSpareB = 0;
            SetPrimitiveDrawing(1);
            RunBattleSteps(graphics);
        }
        DrawBattleLayer(0, 3);
        DrawBattleLayer(0, 0);
        StartDrawPass(1, graphics);
        DrawDeferredDrawings(graphics);
        DrawActorModels(1);
        DrawEffectCreaturePass(1);
        DrawDepthSortedDrawings(graphics);
        DrawBattleLayer(0, 1);
        DrawBattleLayer(effectsAdvance, 2);
        if (effectsAdvance) {
            UpdateBattleCamera();
        }
        SetViewport(*(int *)&battleViewX, *(int *)&battleViewY, battleViewWidth, battleScreenHeight, graphics);
        if (screenChangeStep == 2) {
            SetMenuDrawing(0);
            steps = 4;
            for (i = 0; i < steps; i++) {
                if (i == steps - 1) {
                    SetMenuDrawing(1);
                }
                RunBattleMenu();
                if (i == steps - 1) {
                    FlushBattleMenu();
                }
            }
        }
        if (frameLimitOn) {
            WaitForFrameTime((int)graphics);
        }
        EndScene(graphics);
    }
    if (battleDebugText && !((Com17_1 *)graphics->backSurface)->m17((int)&textContext)) {
        SetBkColor(textContext, 0xff0000);
        SetTextColor(textContext, 0xffff);
        sprintf((int)debugLine, (int)"Scene: %d", currentScene);
        TextOutA(textContext, 100, 110, (int)debugLine, lstrlenA((int)debugLine));
        sprintf((int)debugLine, (int)"FPS: %.2f", graphics->framesPerSecond);
        TextOutA(textContext, 0, 110, (int)debugLine, lstrlenA((int)debugLine));
        if (frameLimitOn) {
            sprintf((int)debugLine, (int)"LOCKED");
            TextOutA(textContext, 0, 130, (int)debugLine, lstrlenA((int)debugLine));
            sprintf((int)debugLine, (int)"Min: %.2f", lowestFrameRate);
            TextOutA(textContext, 0, 150, (int)debugLine, lstrlenA((int)debugLine));
            sprintf((int)debugLine, (int)"Max: %.2f", highestFrameRate);
            TextOutA(textContext, 0, 170, (int)debugLine, lstrlenA((int)debugLine));
        }
        if (theWasSkipped) {
            sprintf((int)debugLine, (int)"Skip");
            TextOutA(textContext, 100, 130, (int)debugLine, lstrlenA((int)debugLine));
        }
        if (battleDebugText & 2) {
            ShowDrawStats(0, 0, textContext, (int)DrawGdiText, graphics->drawStats);
        }
        ClearDrawStats(graphics->drawStats);
        ((Com26_1 *)graphics->backSurface)->m26(textContext);
    }
    UpdateSound();
}

/* WHAT IT DOES: Leads the battle through its steps, from the loading of the scene to the change
 *      to the next game mode.
 * HOW: Runs steps until one of them needs a new frame. Step 0 chooses the routines for a first
 *      or a next battle, 1 waits for animations left over, 2 loads the scene, 3 copies the
 *      statuses, 4 runs the entrance and 5 starts the turn gauges. Step 6 plays animations of
 *      status changes. Step 7 takes actions from the queue: all of them normally, only the
 *      first ones when the end is near. Step 8 plays their animations. Step 9 applies the time
 *      that passed and the status changes, and 10 plays what came of them. Step 11 checks the
 *      end: nobody left on a side, or the time is over. Step 12 may ask whether to change to
 *      another party, and 13 goes back to step 7 or on. Steps 14 and 15 decide on a next
 *      battle, with the arena's screen between. Step 16 runs the end of the battle, counts an
 *      escape and chooses the game over, the spoils menu, the field or the world map.
 * Entry: the graphics state, for the request of the next game mode.
 * Exit: nothing; the state of the battle is moved on. */
/* @implements 0x0041C02B ff7 RunBattleSteps */
void RunBattleSteps(GraphicsState *graphics)
{
    int theModeHandlers[2];
    int enterHandlerUsed;
    int leaveHandler;
    int runRoutine;
    int myMouseRoutine;
    int keyHandler;
    int enemiesLeft;
    int changeParty;
    int slot;
    int thisActor;
    int finished;

    finished = 0;
    while (!finished) {
        switch (battleStep) {
        case 0:
            battleExitFlags = 0;
            if (battlesFought++) {
                entranceRoutine = (int)RunNextBattleEntrance;
                waitRoutine = (int)RunBattleAnimations;
                setupRoutine = (int)SetupNextBattle;
            } else {
                entranceRoutine = (int)RunBattleEntrance;
                waitRoutine = 0;
                setupRoutine = (int)SetupBattle;
            }
            battleStep = 1;
        case 1:
            if (waitRoutine) {
                ((int (*)())waitRoutine)();
                if (animationsDone) {
                    animationsDone = 0;
                    battleStep = 2;
                }
                finished = 1;
                break;
            }
            battleStep = 2;
        case 2:
            ((int (*)(int))setupRoutine)(currentScene);
            if (battleSetupDone) {
                battleSetupDone = 0;
                battleStep = 3;
                if (specialBattleFlags & 8) {
                    for (slot = 0; slot < 3; slot++) {
                        partyActors[slot].shownLimitGauge = 0;
                        partyActors[slot].limitGauge = 0;
                        ClearLimitCommand(slot);
                        memberStats[slot].limitGauge = 0;
                        limitReadyMembers &= ~(1 << slot);
                    }
                }
            } else {
                finished = 1;
                break;
            }
        case 3:
            specialBattleFlags &= 0xfffd;
            for (thisActor = 0; thisActor < 10; thisActor++) {
                shownActors[thisActor].statuses = battleActors[thisActor].statuses & 0xfffffff;
                shownActors[thisActor].shownStatuses = shownActors[thisActor].statuses;
                actorTimers[thisActor].menuPartsToRefresh |= 0xf;
            }
            battleStep = 4;
        case 4:
            ((int (*)())entranceRoutine)();
            if (entranceDone) {
                entranceDone = 0;
                battleStep = 5;
            }
            finished = 1;
            break;
        case 5:
            for (thisActor = 4; thisActor < 10; thisActor++) {
                if (battleActors[thisActor].aimBone != 255) {
                    SetActorAimBone(thisActor, battleActors[thisActor].aimBone);
                }
                actorTimers[thisActor].firstDeathEffect = shownActors[thisActor].deathEffect;
            }
            for (thisActor = 0; thisActor < 3; thisActor++) {
                if (actorTimers[thisActor].gaugeStep) {
                    QueueBattleEvent(0, thisActor, 6, 0);
                }
            }
            actionQueueResult = 0;
            battleEndFlags = 0;
            lastActiveActors = activeActors;
            battleStep = 6;
        case 6:
            RunPendingAnimations();
            if (pendingAnimationsDone) {
                pendingAnimationsDone = 0;
                battleStep = 7;
                LogText("[BATTLE] Begin main battle loop\n");
                if (pendingAnimationsStarted) {
                    pendingAnimationsStarted = 0;
                    finished = 1;
                    break;
                }
            } else {
                finished = 1;
                break;
            }
        case 7:
            if (!battleEndFlags || !actionQueueResult) {
                allowedPriority = battleEndFlags & 0x25 ? 1 : 7;
                actionQueueResult = RunActionQueue(allowedPriority);
                if (actionQueueIdle) {
                    actionQueueIdle = 0;
                    lastQueuedPriority = 0xffff;
                    for (thisActor = 0; thisActor < 10; thisActor++) {
                        shownActors[thisActor].statuses = battleActors[thisActor].statuses & 0xfffffff;
                    }
                    battleStep = 8;
                } else {
                    RunAnimRecords();
                    finished = 1;
                    break;
                }
            } else {
                battleStep = 14;
                break;
            }
        case 8:
            RunBattleAnimations();
            if (animationsDone) {
                animationsDone = 0;
                battleStep = 9;
            }
            finished = 1;
            break;
        case 9:
            ApplyBattleTimePassed();
            RunBattleEvents(2);
            while (HandleStatusChanges()) {
                LogText("[BATTLE] in while-loop!\n");
            }
            ReturnReservedItems(10);
            for (thisActor = 0; thisActor < 3; thisActor++) {
                partyActors[thisActor].shownLimitGauge = partyActors[thisActor].limitGauge;
            }
            for (thisActor = 0; thisActor < 10; thisActor++) {
                shownActors[thisActor].statuses = battleActors[thisActor].statuses & 0xfffffff;
                shownActors[thisActor].shownStatuses = shownActors[thisActor].statuses;
            }
            battleStep = 10;
        case 10:
            RunPendingAnimations();
            if (pendingAnimationsDone) {
                pendingAnimationsDone = 0;
                battleStep = 11;
                if (pendingAnimationsStarted) {
                    pendingAnimationsStarted = 0;
                    finished = 1;
                    break;
                }
            } else {
                finished = 1;
                break;
            }
        case 11:
            RunBattleEvents(2);
            UpdateTargetMasks();
            CopyHpMpToDisplay();
            if (lastQueuedPriority != -1) {
                actionQueueResult = 0;
            }
            for (thisActor = 0; thisActor < 3; thisActor++) {
                if (partyActors[thisActor].lastMp != battleActors[thisActor].mp) {
                    QueueBattleEvent(0, thisActor, 12, 15);
                }
                partyActors[thisActor].lastMp = battleActors[thisActor].mp;
            }
            battleEndFlags &= 0xffdd;
            if (!(activeActors & ~petrifiedActors & 0xf)) {
                battleEndFlags |= 0x22;
            } else if (!(activeActors & ~petrifiedActors & 0x3f0)) {
                battleEndFlags |= 0x20;
            }
            if (battleModeFlags & 2 && !countdownTime) {
                battleEndFlags |= 0x30;
                battleExitFlags |= 2;
                formationFlags &= 0xfff7;
            }
            battleStep = 12;
        case 12:
            switch (partySwitchQuestionStep) {
            case 0:
                if (specialBattleFlags & 4 && actionQueueWrite[0] == actionQueueRead[0]) {
                    enemiesLeft = activeActors & lastActiveActors & 0x3f0;
                    if ((lastActiveActors & 0x3f0) != enemiesLeft && enemiesLeft) {
                        partySwitchQuestionStep = 1;
                        break;
                    }
                    lastActiveActors = activeActors;
                }
                battleStep = 13;
                break;
            case 1:
                changeParty = RunPartySwitchPrompt();
                if (partySwitchPromptDone) {
                    partySwitchPromptDone = 0;
                    partySwitchQuestionStep = 0;
                    if (changeParty) {
                        battleStep = 14;
                        break;
                    }
                    lastActiveActors = activeActors;
                    battleStep = 13;
                }
                finished = 1;
            }
            break;
        case 13:
            if (battleEndFlags & 8) {
                battleStep = 14;
            } else {
                battleStep = 7;
                break;
            }
        case 14:
            LogText("[BATTLE] End of current battle\n");
            if (battleModeFlags & 0x40 && battleEndFlags & 4) {
                battleEndFlags &= 0xfffb;
                battleEndFlags |= 2;
            }
            battleStep = 15;
        case 15:
            switch (nextBattleStep) {
            case 0:
                currentScene = 0xffff;
                if (battleEndFlags & 0x1e) {
                    battleStep = 16;
                    break;
                }
                nextBattleStep = 1;
            case 1:
                currentScene = nextSceneNumber;
                if (battleModeFlags & 0x40) {
                    nextBattleStep = 2;
                } else {
                    nextBattleStep = 3;
                    break;
                }
            case 2:
                currentScene = RunBattleArenaInterval();
                if (arenaIntervalDone) {
                    arenaIntervalDone = 0;
                    nextBattleStep = 3;
                }
                if (arenaWaitFrame) {
                    arenaWaitFrame = 0;
                    finished = 1;
                }
                break;
            case 3:
                if (currentScene == 0xffff) {
                    battleStep = 16;
                } else {
                    battleStep = 0;
                    LogText("[BATTLE] next battle\n");
                }
                nextBattleStep = 0;
            }
            break;
        case 16:
            switch (battleClosingStep) {
            case 0:
                LogText("[BATTLE] Begin end battle stuff\n");
                RunBattleAnimations();
                if (animationsDone) {
                    animationsDone = 0;
                    battleClosingStep = 1;
                }
                finished = 1;
                break;
            case 1:
                RunBattleEnd();
                if (battleEndDone) {
                    battleEndDone = 0;
                    battleClosingStep = 0;
                    finished = 1;
                    if (previousModule == 1) {
                        if (battleExitFlags & 8) {
                            battlesEscapedLow++;
                            if (!battlesEscapedLow) {
                                battlesEscapedHigh++;
                            }
                        }
                        if ((battleExitFlags & 1) == 1 && !defeatContinues) {
                            fieldRequest = 26;
                            battleExitFlags = 0;
                        }
                        if (screenChangeStep == 4) {
                            currentGameMode = 17;
                            modeAfterBattle = 1;
                        } else {
                            currentGameMode = 1;
                        }
                        previousModule = 2;
                    } else {
                        if (battleExitFlags & 8) {
                            battlesEscapedLow++;
                            if (!battlesEscapedLow) {
                                battlesEscapedHigh++;
                            }
                            currentGameMode = 3;
                        } else if ((battleExitFlags & 1) == 1 || (!countdownTime && worldEncounter & 0x20000000)) {
                            battleExitFlags = 0;
                            fieldRequest = 26;
                            currentGameMode = 1;
                        } else {
                            if (worldEncounter & 0x40000000) {
                                modeAfterBattle = 1;
                            } else {
                                modeAfterBattle = 3;
                            }
                            if (screenChangeStep == 4) {
                                currentGameMode = 17;
                            } else {
                                currentGameMode = 1;
                            }
                        }
                        previousModule = 2;
                    }
                    enterHandlerUsed = (int)EnterMainMode;
                    leaveHandler = (int)LeaveMainMode;
                    runRoutine = (int)RunMainMode;
                    myMouseRoutine = (int)OnMainMouseMove;
                    keyHandler = (int)OnMainKey;
                    RequestGameMode((int)theModeHandlers, graphics);
                }
                if (battleEndWaitFrame) {
                    battleEndWaitFrame = 0;
                    finished = 1;
                }
            }
        }
    }
}

/* WHAT IT DOES: Empties the records of the battle before a new one.
 * HOW: Clears the scene, the animation records, the target results, the damage records, the
 *      values of the actors and their timers. The clock of the turn system starts anew.
 * Entry: nothing.
 * Exit: nothing; the records are 0. */
/* @implements 0x0041CC22 ff7 ClearBattleRecords */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ClearBattleRecords(void)
{
    memset(&sceneEnemyIds[0], 0, 376);
    memset(&animRecords[0].actor, 0, 768);
    memset(&targetResults[0].target, 0, 0x600);
    memset(&damageRecords[0].target, 0, 0x700);
    battleTimeStopped = 0;
    victoryPosePending = 0;
    battleEndMusicPending = 0;
    memset(&lastCommandId, 0, 0x94c);
    memset(&actorTimers[0].timeStep, 0, 0x222c);
    ResetBattleClock();
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Handles the test keys of the battle.
 * HOW: Key F11 changes the texts written on the screen. The square brackets change the lowest
 *      frame rate and the curly brackets the highest one, each kept on its side of the other.
 *      The letter l turns the frame limit on and off.
 * Entry: the message, 256 for a key and 258 for a letter, and the key or letter.
 * Exit: nothing; the settings are changed. */
/* @implements 0x0041CC9D ff7 OnBattleKey */
void OnBattleKey(int message, int keyValue)
{
    u8 letter;
    int theKey;

    switch (message) {
    case 256:
        theKey = keyValue;
        switch (theKey) {
        case 122:
            battleDebugText++;
            if (battleDebugText >= 3) {
                battleDebugText = 0;
            }
        }
        break;
    case 258:
        letter = keyValue;
        switch (letter) {
        case 91:
            lowestFrameRate -= 1.0;
            if (lowestFrameRate <= 0.0) {
                *(int *)&lowestFrameRate = 0;
                lowestFrameRateHigh = 0;
            }
            break;
        case 93:
            lowestFrameRate += 1.0;
            if (lowestFrameRate >= highestFrameRate) {
                *(int *)&lowestFrameRate = *(int *)&highestFrameRate;
                lowestFrameRateHigh = highestFrameRateHigh;
            }
            break;
        case 123:
            highestFrameRate -= 1.0;
            if (highestFrameRate <= lowestFrameRate) {
                *(int *)&highestFrameRate = *(int *)&lowestFrameRate;
                highestFrameRateHigh = lowestFrameRateHigh;
            }
            break;
        case 125:
            highestFrameRate += 1.0;
            if (highestFrameRate >= 60.0) {
                *(int *)&highestFrameRate = 0;
                highestFrameRateHigh = 0x404e0000;
            }
            break;
        case 108:
            frameLimitOn ^= 1;
        }
    }
}

/* WHAT IT DOES: Does nothing.
 * HOW: Stands after the key routine of the battle; what it was meant for is not known.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041CE74 ff7 EmptyBattleMouse */
void EmptyBattleMouse(void)
{
}
