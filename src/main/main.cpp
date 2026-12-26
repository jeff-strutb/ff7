#include "game.h"

/* WHAT IT DOES: Forgets the field that was read ahead, as when a new game starts.
 * HOW: Clears how far the reading ahead is and the field of the nearest exit.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00407F50 ff7 ResetFieldPreload */
void ResetFieldPreload(void)
{
    preloadState = 0;
    nearestExitField = 0;
}

/* WHAT IT DOES: Plays the sound with which a battle opens.
 * HOW: Stops all other sound effects first and plays it in the middle at full volume. Nothing
 *      happens while one of two bits, 0x30, is set in a saved variable of the field scripts.
 * Entry: number of the sound effect.
 * Exit: nothing. */
/* @implements 0x00407F67 ff7 PlaySwirlSound */
void PlaySwirlSound(u16 soundEffect)
{
    if (!(swirlSoundBlockFlags & 0x30)) {
        RunSoundCommand(241, 0, 0, 0, 0, 0, 0, 0, 0);
        PlaySoundEffectAt(soundEffect, 64, 127, 0);
    }
}

/* WHAT IT DOES: Does nothing. It is run for game mode 16, which goes straight back to the
 *      field.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00407FAF ff7 EmptyFieldOrder */
void EmptyFieldOrder(void)
{
}

/* WHAT IT DOES: Takes the place of the party out of the savemap when a new or saved game
 *      starts.
 * HOW: Sets the mode, the field, the place, the triangle and the direction the party begins
 *      with, and the two numbers that decide the battles by chance. Without a mode the field is
 *      taken. The saved variables are marked as loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00407FB4 ff7 LoadPositionFromSavemap */
void LoadPositionFromSavemap(void)
{
    savedVarsLoaded = 1;
    worldMapExit = savedWorldMapExit;
    currentGameMode = savedGameMode;
    if (!currentGameMode) {
        currentGameMode = 1;
    }
    currentFieldId = savedFieldId;
    previousField = savedFieldId;
    entryX = savedPlaceX;
    entryY = savedPlaceY;
    entryTriangle = savedTriangle;
    entryDirection = savedDirection;
    encounterRandomIndex = savedEncounterIndex;
    encounterRandomOffset = savedEncounterOffset;
}

/* WHAT IT DOES: Puts the place of the party into the savemap, so that a saved game starts
 *      there.
 * HOW: On the world map it only notes the mode; else it notes the field. The place comes from
 *      the model of the player, divided by 4096. The two numbers for the battles by chance are
 *      stored too.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00408056 ff7 StorePositionInSavemap */
void StorePositionInSavemap(void)
{
    if (currentGameMode == 3) {
        savedWorldMapExit = 2;
        savedGameMode = 3;
    } else {
        savedWorldMapExit = 0;
        savedGameMode = 1;
    }
    savedFieldId = currentFieldId;
    savedPlaceX = fieldModelStates[playerModelSlot].x >> 12;
    savedPlaceY = fieldModelStates[playerModelSlot].y >> 12;
    savedTriangle = fieldModelStates[playerModelSlot].triangle;
    savedDirection = fieldModelStates[playerModelSlot].moveDirection;
    savedEncounterIndex = encounterRandomIndex;
    savedEncounterOffset = encounterRandomOffset;
}

/* WHAT IT DOES: Writes the place where a new game starts into the savemap.
 * HOW: Sets disc 1, field 116 and place 0, and marks the saved variables as not loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00408121 ff7 SetNewGamePosition */
void SetNewGamePosition(void)
{
    savedVarsLoaded = 0;
    requiredDisc = 1;
    savedWorldMapExit = 0;
    savedGameMode = 1;
    savedFieldId = 116;
    savedPlaceX = 0;
    savedPlaceY = 0;
    savedTriangle = 0;
    savedDirection = 0;
    savedEncounterIndex = 0;
    savedEncounterOffset = 0;
}

/* WHAT IT DOES: Gets a battle ready that comes from the field or the world map.
 * HOW: Remembers the looping sounds and hands over the number of the battle and its flags:
 *      whether the party strikes first and whether the time can run out. The sound commands 244
 *      and 245 around it do nothing in this version.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00408183 ff7 PrepareBattleStart */
void PrepareBattleStart(void)
{
    RunSoundCommand(244, 0, 0, 0, 0, 0, 0, 0, 0);
    SaveLoopingSounds();
    battleSceneNumber = fieldRequestValue;
    battleExitFlags = startingBattleFlags;
    battleExitFlags |= preemptiveBattle;
    preemptiveBattle = 0;
    RunSoundCommand(245, 0, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Opens the archives that the field, the world map, two minigames and the movies
 *      need.
 * HOW: Opens six of them in a row: the models of the field, the fields, the chocobo race, the
 *      fort battle, the world map and the cameras of the movies. When one cannot be opened,
 *      that is written to the log and the game is told to end.
 * Entry: nothing.
 * Exit: returns 1 when all are open, else 0. */
/* @implements 0x004081FF ff7 OpenGameArchives */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int OpenGameArchives(void)
{
    int ownUnused[64];
    int succeeded;
    int message[64];
    int path[64];

    succeeded = 0;
    strcpy((char *)path, (const char *)installDataPath);
    strcat((char *)path, (const char *)"field/char.lgp");
    if (!OpenArchive((char *)path, 0)) {
        sprintf((int)message, (int)"Failed to load: %s\n", (int)path);
        LogText((char *)message);
        currentGameMode = 19;
        return succeeded;
    }
    strcpy((char *)path, (const char *)installDataPath);
    strcat((char *)path, (const char *)"field/flevel.lgp");
    if (!OpenArchive((char *)path, 1)) {
        sprintf((int)message, (int)"Failed to load: %s\n", (int)path);
        LogText((char *)message);
        currentGameMode = 19;
        return succeeded;
    }
    strcpy((char *)path, (const char *)GetChocoboPath());
    strcat((char *)path, (const char *)"chocobo.lgp");
    if (!OpenArchive((char *)path, 7)) {
        sprintf((int)message, (int)"Failed to load: %s\n", (int)path);
        LogText((char *)message);
        currentGameMode = 19;
        return succeeded;
    }
    strcpy((char *)path, (const char *)GetCondorPath());
    strcat((char *)path, (const char *)"condor.lgp");
    if (!OpenArchive((char *)path, 6)) {
        sprintf((int)message, (int)"Failed to load: %s\n", (int)path);
        LogText((char *)message);
        currentGameMode = 19;
        return succeeded;
    }
    strcpy((char *)path, (const char *)installDataPath);
    strcat((char *)path, (const char *)"wm/world_us.lgp");
    if (!OpenArchive((char *)path, 5)) {
        sprintf((int)message, (int)"Failed to load: %s\n", (int)path);
        LogText((char *)message);
        currentGameMode = 19;
        return succeeded;
    }
    strcpy((char *)path, (const char *)dataPath);
    strcat((char *)path, (const char *)"cd/moviecam.lgp");
    if (!OpenArchive((char *)path, 14)) {
        sprintf((int)message, (int)"Failed to load: %s\n", (int)path);
        LogText((char *)message);
        currentGameMode = 19;
        return 0;
    }
    succeeded = 1;
    return succeeded;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Closes the archives that lie on the disc, so that the disc can be changed.
 * HOW: Closes the six that OpenGameArchives opens.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00408646 ff7 CloseGameArchives */
void CloseGameArchives(void)
{
    CloseArchive(0);
    CloseArchive(1);
    CloseArchive(7);
    CloseArchive(6);
    CloseArchive(5);
    CloseArchive(14);
}

/* WHAT IT DOES: Writes a line of yellow text on blue with the font of Windows. No place in the
 *      program calls it.
 * HOW: Sets both colours of the device context and writes the text.
 * Entry: the place across and down, the text, the device context.
 * Exit: nothing. */
/* @implements 0x00408687 ff7 DrawGdiText */
void DrawGdiText(int textX, int textY, int text, int deviceContext)
{
    SetBkColor(deviceContext, 0xff0000);
    SetTextColor(deviceContext, 0xffff);
    TextOutA(deviceContext, textX, textY, text, lstrlenA(text));
}

/* WHAT IT DOES: Frees the record of the test switches when the program ends.
 * HOW: Frees the model in it, of which there never is one, and the record.
 * Entry: the record or 0, the graphics record.
 * Exit: nothing. */
/* @implements 0x004086CB ff7 FreeTestState */
void FreeTestState(TestSwitchRecord *testRecord, GraphicsState *graphics)
{
    if (testRecord) {
        FreeModel((int *)testRecord->testModel, graphics);
        FreeMemory((int)testRecord, "C:\\FF7\\Src\\main\\main.cpp", 521);
    }
}

/* WHAT IT DOES: Sets the test switches to their first values.
 * HOW: Clears all 22 of them and sets five to 1. Only the first is ever used again, by the F1
 *      key.
 * Entry: the record or 0.
 * Exit: nothing. */
/* @implements 0x00408702 ff7 ResetTestSwitches */
void ResetTestSwitches(TestSwitchRecord *testRecord)
{
    int switchIndex;

    if (testRecord) {
        for (switchIndex = 0; switchIndex < 22; switchIndex++) {
            *(int *)((char *)testRecord + switchIndex * 4 + 52) = 0;
        }
        testRecord->thirdSwitch = 1;
        testRecord->fourthSwitch = 1;
        testRecord->tenthSwitch = 1;
        testRecord->sixteenthSwitch = 1;
        testRecord->seventeenthSwitch = 1;
    }
}

/* WHAT IT DOES: Makes the record with the test switches of the program.
 * HOW: Takes 144 cleared bytes, sets four numbers nothing reads, and sets the switches.
 * Entry: nothing.
 * Exit: returns the record, or 0. */
/* @implements 0x0040876A ff7 NewTestState */
TestSwitchRecord *NewTestState(void)
{
    TestSwitchRecord *testRecord;

    testRecord = (TestSwitchRecord *)AllocateClearedMemory(1, 144, "C:\\FF7\\Src\\main\\main.cpp", 556);
    if (testRecord) {
        testRecord->startOneFirst = 1;
        testRecord->startOneSecond = 1;
        testRecord->startFour = 4;
        testRecord->startOneThird = 1;
        ResetTestSwitches(testRecord);
    }
    return testRecord;
}

/* WHAT IT DOES: Sets the camera the program starts with.
 * HOW: Makes a matrix that only moves, by 1250 along y and 2500 along z.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x004087CA ff7 SetStartCamera */
void SetStartCamera(GraphicsState *graphics)
{
    int cameraMatrix[16];
    int move;
    int moveY;
    int depth;

    move = 0;
    moveY = 0x449c4000;
    depth = 0x451c4000;
    MakeMoveMatrix((MoveVector *)&move, (Matrix4 *)cameraMatrix);
    SetCameraMatrix((int)cameraMatrix, graphics);
}

/* WHAT IT DOES: Makes the screen black between two parts of the game.
 * HOW: Sets the viewport for the size of the picture and clears and shows both surfaces of the
 *      screen. Showing is switched on for that and off afterwards. A switch in the data could
 *      turn the clearing off; it always stands at 1.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00408809 ff7 BlankScreen */
void BlankScreen(GraphicsState *graphics)
{
    int backgroundRed;
    int green;
    int theBackgroundBlue;
    int backgroundAlpha;
    int sizeMode;

    sizeMode = ReadScreenSizeMode();
    graphics->flipOn = 1;
    if (blankScreenWanted) {
        theBackgroundBlue = 0;
        green = 0;
        backgroundRed = 0;
        backgroundAlpha = 0x3f800000;
        if (sizeMode == 2) {
            SetViewport(0, 0, 640, 480, graphics);
        } else if (sizeMode == 1) {
            SetViewport(160, 120, 320, 240, graphics);
        } else if (!sizeMode) {
            SetViewport(0, 0, 320, 240, graphics);
        }
        SetBackgroundColour((int)&backgroundRed, graphics);
        ClearScreen(graphics);
        FlipScreen(graphics);
        ClearScreen(graphics);
        FlipScreen(graphics);
    }
    graphics->flipOn = 0;
}

/* WHAT IT DOES: Starts the game once the window is there: graphics, input, sound, music,
 *      archives and all parts that need setting up once.
 * HOW: Goes through them one by one and tells the program to end when the sound or an archive
 *      fails. The menu, battle and magic archives are opened here, the others by
 *      OpenGameArchives. The first mode is 27, the closing part, which also shows the opening
 *      pictures. At the end it hides the pointer, sets the volumes and loads the texts and
 *      lists of the kernel file.
 * Entry: the graphics record.
 * Exit: returns 1 when all is ready, else 0. */
/* @implements 0x00408905 ff7 StartGame */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartGame(GraphicsState *graphics)
{
    int curStatus;
    int screenMode;
    int succeeded;
    int message[64];
    int theUsesSoftware;
    int path[64];

    theUsesSoftware = 0;
    battleDebugText = 0;
    endingMovieStarted = 0;
    if (currentGameMode == 19) {
        return 0;
    }
    if (reportsMemory) {
        PrintMemoryUsage();
    }
    testState = NewTestState();
    currentGameMode = 27;
    succeeded = 0;
    if (OpenGraphics(graphics)) {
        curStatus = 0;
        ClearMenuGraphics();
        StartInput(graphics);
        LoadButtonFile();
        SetInputRepeat(200, 50);
        SetNewGamePosition();
        if (isSoundOn) {
            if (!StartSoundSystem(soundPath, musicPath, graphics->window)) {
                currentGameMode = 19;
                return 0;
            }
            LoadSoundEffect(43, 0);
        }
        if (isMidiOn) {
            StartMidi(midiPath, graphics->window);
        }
        strcpy((char *)path, (const char *)dataPath);
        strcat((char *)path, (const char *)"menu/menu_us.lgp");
        if (!OpenArchive((char *)path, 4)) {
            sprintf((int)message, (int)"Failed to load: %s\n", (int)path);
            LogText((char *)message);
            currentGameMode = 19;
            return succeeded;
        }
        strcpy((char *)path, (const char *)dataPath);
        strcat((char *)path, (const char *)"battle/battle.lgp");
        if (!OpenArchive((char *)path, 2)) {
            sprintf((int)message, (int)"Failed to load: %s\n", (int)path);
            LogText((char *)message);
            currentGameMode = 19;
            return 0;
        }
        strcpy((char *)path, (const char *)dataPath);
        strcat((char *)path, (const char *)"battle/magic.lgp");
        if (!OpenArchive((char *)path, 3)) {
            sprintf((int)message, (int)"Failed to load: %s\n", (int)path);
            LogText((char *)message);
            currentGameMode = 19;
            return 0;
        }
        if (!OpenGameArchives()) {
            return succeeded;
        }
        screenMode = ReadScreenSizeMode();
        if (graphics->driverKind == 1) {
            theUsesSoftware = 1;
        }
        SetSourceConversion(0);
        SetFieldScreenMode(theUsesSoftware, screenMode);
        SetChocoboScreen(theUsesSoftware, screenMode);
        SetCondorScreen(theUsesSoftware, screenMode);
        SetChocoboPath(GetChocoboPath());
        SetCondorPath(GetCondorPath());
        strcpy((char *)path, (const char *)installDataPath);
        strcat((char *)path, (const char *)"field/");
        InitFieldSystem(graphics, (int)path, (int)path);
        SetDefaultLoadFlags(0x100000);
        DebugStartStub();
        curStatus = CoInitialize(0);
        if (curStatus < 0) {
            IgnoreDebugText("Failed to initialize COM (0x%8.8X)\n", curStatus);
        }
        while (ShowCursor(0) >= 0) {
        }
        if (reportsMemory) {
            PrintMemoryUsage();
        }
        SetStartCamera(graphics);
        succeeded = 1;
        screenChangeStep = 0;
        LoadKernelFiles();
        ResetMenuSettings();
        ResetFieldPreload();
        startingBattleFlags = 0;
        encountersOff = 0;
        ResetBattleStartFlags();
        RunSoundCommand(192, 127, 0, 0, 0, 0, 0, 0, 0);
    }
    previousModule = 0;
    LoadVolumeSettings();
    ShowCursor(0);
    return succeeded;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Ends the game: stops the timer and gives back sound, music, input, archives,
 *      field, world map, graphics and movies.
 * HOW: Closes the parts one by one. The pictures of the menu are left alone after the game
 *      over, which freed them already. Windows is told that no screen saver runs, which lets
 *      Ctrl, Alt and Del work as usual. The paths are freed before the archives are closed.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00408E1C ff7 EndGame */
void EndGame(GraphicsState *graphics)
{
    int previousSetting;

    currentGameMode = 19;
    FreeMovieCamera();
    SystemParametersInfoA(97, 0, (int)&previousSetting, 0);
    StopGameTimer();
    QuitFieldModule((int)graphics);
    FreeTestState(testState, graphics);
    FreeGamePaths();
    CloseAllArchives();
    if (isSoundOn) {
        UnloadSoundEffect(43, 15);
        ShutDownSoundSystem();
    }
    if (isMidiOn) {
        ShutDownMidi();
    }
    StopInput();
    if (previousModule != 26) {
        FreeMenuGraphics();
    }
    FreeFieldSystem();
    CloseWorldMapFromMenu();
    CloseGraphics(graphics);
    CloseMovie();
    CoUninitialize();
    DebugEndStub();
    if (reportsMemory) {
        PrintMemoryUsage();
        PrintMemoryBlocks();
    }
}

/* WHAT IT DOES: Begins the main mode, which stands between two parts of the game.
 * HOW: Asks for a disc change first when a saved game, a new game or a field needs another
 *      disc. Then it looks at what the part before left behind: after a lost battle the values
 *      of a new game are set and mode 26, the game over, comes next; after the last battle the
 *      ending movie, mode 25. The pictures are not shown from here on until the next part wants
 *      them.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00408EE6 ff7 EnterMainMode */
void EnterMainMode(MainEntryGraphics *graphics)
{
    LogText("Entering MAIN\n");
    if ((previousModule == 1 || (previousModule == 21 || (previousModule == 22 || previousModule == 20))) && requiredDisc != GetInsertedDisc()) {
        previousModule = currentGameMode;
        currentGameMode = 12;
    }
    graphics->flipOn = 0;
    if (fieldRequest == 5 || (fieldRequest == 26 || fieldRequest == 10)) {
        randomBattlePending = 0;
        encounterStepCount = 0;
        encounterDanger = 0;
    }
    if (fieldRequest == 26) {
        fieldRequest = 0;
        currentGameMode = 26;
        RunSoundCommand(192, 127, 0, 0, 0, 0, 0, 0, 0);
        SetNewGamePosition();
        LoadKernelFiles();
        ResetMenuSettings();
        ResetFieldPreload();
    } else if (fieldRequest == 10) {
        fieldRequest = 0;
        currentGameMode = 25;
    }
}

/* WHAT IT DOES: Ends the main mode.
 * HOW: Switches the showing of finished pictures on again.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00409007 ff7 LeaveMainMode */
void LeaveMainMode(MainExitGraphics *graphics)
{
    LogText("Exiting MAIN\n");
    graphics->flipOn = 1;
}

/* WHAT IT DOES: Hands over to the part of the game whose number stands in currentGameMode.
 * HOW: First it goes on with a movie that still runs. Then it gives the routines of the chosen
 *      part to the program: entering, leaving, one frame, mouse and keys. The modes are 1
 *      field, 2 battle, 3 world map, 5 menu, 6 motorcycle chase, 7 chocobo race, 8 and 14
 *      snowboard, 9 fort battle, 10 submarine, 11 roller coaster, 12 change of disc, 13 an
 *      order to the menu without a picture, 16 straight back to the field, 17 menu after a
 *      battle, 19 end of the program, 20 title menu, 21 saved game, 22 new game, 23 swirl
 *      before a battle, 25 ending movie, 26 game over, 27 opening pictures, 28 closing names.
 *      In mode 23 the number of fought battles goes up; a battle from the world map brings its
 *      flags in the high bits of its number. Nothing is done while the window is minimised.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00409026 ff7 RunMainMode */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void RunMainMode(GraphicsState *graphics)
{
    int curNamesMessage[64];
    int myNamesArchivePath[64];
    int openingMessageNow[64];
    int openingArchivePath[64];
    int *theDirectDraw;
    int *theDirectDraw2;
    int movieMessage[64];
    int oneMovieFile[64];
    int drawPass;
    int routines[2];
    int enterRoutine;
    int leaveRoutine;
    int theFrameRoutine;
    int mouseRoutine;
    int keyRoutineHere;
    int alwaysOneValue;

    ReadGameModeHandlers((GameModeRoutines *)routines, graphics);
    alwaysOneValue = 1;
    if (!graphics->windowMinimized) {
        if (!IsMovieStopped()) {
            drawPass = 0;
            BeginScene(drawPass, graphics);
            graphics->flipOn = 1;
            DrawMovieFrame(GetScreenSurface(1));
            EndScene(graphics);
        }
        if (IsMovieFinished()) {
            StopMovie();
        }
        switch ((u32)currentGameMode) {
        case 25:
            theDirectDraw = 0;
            theDirectDraw2 = 0;
            if (!endingMovieStarted) {
                BlankScreen(graphics);
                endingMovieStarted = 1;
                StopAllSoundEffects();
                currentGameMode = 25;
                strcpy((char *)oneMovieFile, (const char *)moviePath);
                strcat((char *)oneMovieFile, (const char *)"ending2.avi");
                sprintf((int)movieMessage, (int)"Opening movie: %s\n", (int)oneMovieFile);
                LogText((char *)movieMessage);
                theDirectDraw = graphics->directDraw;
                theDirectDraw2 = graphics->directDraw2;
                OpenMovie((int)oneMovieFile, 0, theDirectDraw, theDirectDraw2);
                StartMovie();
            } else {
                if (IsMovieStopped()) {
                    CloseMovie();
                    currentGameMode = 28;
                }
            }
            previousModule = 25;
            break;
        case 26:
            BlankScreen(graphics);
            StopGameTimer();
            enterRoutine = (int)EnterGameOver;
            theFrameRoutine = (int)RunGameOver;
            mouseRoutine = (int)OnGameOverMouse;
            keyRoutineHere = (int)OnGameOverKey;
            leaveRoutine = (int)LeaveGameOver;
            RequestGameMode((int)routines, graphics);
            break;
        case 16:
            EmptyFieldOrder();
            fieldRequestState = 2;
            previousModule = 16;
            currentGameMode = 1;
            break;
        case 23:
            enterRoutine = (int)EnterSwirl;
            theFrameRoutine = (int)RunSwirl;
            leaveRoutine = (int)LeaveSwirl;
            mouseRoutine = (int)OnSwirlMouse;
            keyRoutineHere = (int)OnSwirlKey;
            RequestGameMode((int)routines, graphics);
            battlesFoughtLow++;
            if (!battlesFoughtLow) {
                battlesFoughtHigh++;
            }
            if (isPartyChanged == 1) {
                ComputePartyStats();
                UpdatePartyLimits();
                isPartyChanged = 0;
            }
            if (previousModule == 1) {
                if (!battlesLocked) {
                    if (nextBattleMusic) {
                        RunSoundCommand(20, nextBattleMusic, 0, 0, 0, 0, 0, 0, 0);
                    }
                    PrepareBattleStart();
                }
            } else {
                if (worldEncounter & ~0x7fffffff) {
                    preemptiveBattle = 4;
                } else {
                    preemptiveBattle = 0;
                }
                if (worldEncounter & 0x20000000) {
                    preemptiveBattle |= 2;
                }
                fieldRequestValue = worldEncounter & 0x3fffffff;
                PrepareBattleStart();
            }
            break;
        case 12:
            BlankScreen(graphics);
            if (requiredDisc != GetInsertedDisc()) {
                CloseGameArchives();
                enterRoutine = (int)EnterDiscChange;
                theFrameRoutine = (int)RunDiscChange;
                mouseRoutine = (int)OnDiscChangeMouse;
                keyRoutineHere = (int)OnDiscChangeKey;
                leaveRoutine = (int)LeaveDiscChange;
                RequestGameMode((int)routines, graphics);
            } else {
                fieldRequestState = 2;
                previousModule = 12;
                currentGameMode = 1;
            }
            break;
        case 27:
            SetSourceConversion(0);
            strcpy((char *)openingArchivePath, (const char *)dataPath);
            strcat((char *)openingArchivePath, (const char *)"cd/cr_us.lgp");
            if (!OpenArchive((char *)openingArchivePath, 15)) {
                sprintf((int)openingMessageNow, (int)"Failed to load: %s\n", (int)openingArchivePath);
                LogText((char *)openingMessageNow);
                currentGameMode = 19;
                break;
            }
            if (previousModule == 26) {
                SetCreditsStart(0);
            } else {
                SetCreditsStart(7);
            }
            SetCreditsPart(0);
            enterRoutine = (int)EnterCredits;
            theFrameRoutine = (int)RunCredits;
            mouseRoutine = (int)OnCreditsMouse;
            keyRoutineHere = (int)OnCreditsKey;
            leaveRoutine = (int)LeaveCredits;
            RequestGameMode((int)routines, graphics);
            break;
        case 28:
            SetSourceConversion(0);
            strcpy((char *)myNamesArchivePath, (const char *)dataPath);
            strcat((char *)myNamesArchivePath, (const char *)"cd/cr_us.lgp");
            if (!OpenArchive((char *)myNamesArchivePath, 15)) {
                sprintf((int)curNamesMessage, (int)"Failed to load: %s\n", (int)myNamesArchivePath);
                LogText((char *)curNamesMessage);
                currentGameMode = 19;
                break;
            }
            BlankScreen(graphics);
            SetCreditsPart(1);
            enterRoutine = (int)EnterCredits;
            theFrameRoutine = (int)RunCredits;
            mouseRoutine = (int)OnCreditsMouse;
            keyRoutineHere = (int)OnCreditsKey;
            leaveRoutine = (int)LeaveCredits;
            RequestGameMode((int)routines, graphics);
            break;
        case 20:
            SetSourceConversion(0);
            RunSoundCommand(192, 127, 0, 0, 0, 0, 0, 0, 0);
            InitMenuGraphics();
            enterRoutine = (int)EnterMenuModule;
            theFrameRoutine = (int)RunMenuModule;
            mouseRoutine = (int)MenuModuleEventA;
            keyRoutineHere = (int)MenuModuleEventB;
            leaveRoutine = (int)LeaveMenuModule;
            RequestGameMode((int)routines, graphics);
            break;
        case 22:
            BlankScreen(graphics);
            SetSourceConversion(0);
            ResetMenuSettings();
            ResetSavedVars();
            SetNewGamePosition();
            LoadPositionFromSavemap();
            UpdatePartyLimits();
            previousModule = 0;
            if (!StartGameTimer()) {
                currentGameMode = 19;
            }
            break;
        case 21:
            BlankScreen(graphics);
            SetSourceConversion(0);
            if (IsMovieOpen()) {
                CloseMovie();
            }
            LoadPositionFromSavemap();
            UpdatePartyLimits();
            previousModule = 0;
            if (!StartGameTimer()) {
                currentGameMode = 19;
            }
            break;
        case 19:
            SendMessageA(graphics->window, 16, graphics->quitCode, 0);
            break;
        case 13:
            StorePositionInSavemap();
            switch ((u32)fieldRequest) {
            case 15:
                RunStealMateria();
                break;
            case 16:
                RunReturnMateria();
                break;
            case 17:
                RunUnequipCharacter(fieldRequestValue);
                break;
            case 21:
                RunScaleHitPoints();
                break;
            case 22:
                RunCheckMasteredMateria(fieldRequestValue);
                break;
            case 23:
                RunTradeMasteredMateria(fieldRequestValue);
                break;
            case 24:
                StoreCharacterLevels();
            }
            if (fieldRequest != 25) {
                SyncFieldParty();
            }
            fieldRequestState = 2;
            previousModule = 13;
            currentGameMode = 1;
            break;
        case 5:
            BlankScreen(graphics);
            SetSourceConversion(0);
            StorePositionInSavemap();
            if (isPartyChanged == 1) {
                ComputePartyStats();
                UpdatePartyLimits();
                isPartyChanged = 0;
            }
            enterRoutine = (int)EnterMenuModule;
            theFrameRoutine = (int)RunMenuModule;
            mouseRoutine = (int)MenuModuleEventA;
            keyRoutineHere = (int)MenuModuleEventB;
            leaveRoutine = (int)LeaveMenuModule;
            RequestGameMode((int)routines, graphics);
            break;
        case 17:
            SetSourceConversion(0);
            enterRoutine = (int)EnterMenuModule;
            theFrameRoutine = (int)RunMenuModule;
            mouseRoutine = (int)MenuModuleEventA;
            keyRoutineHere = (int)MenuModuleEventB;
            leaveRoutine = (int)LeaveMenuModule;
            RequestGameMode((int)routines, graphics);
            break;
        case 2:
            BlankScreen(graphics);
            SetSourceConversion(0);
            theFrameRoutine = (int)RunBattleFrame;
            enterRoutine = (int)EnterBattle;
            leaveRoutine = (int)LeaveBattle;
            keyRoutineHere = 0;
            mouseRoutine = 0;
            RequestGameMode((int)routines, graphics);
            break;
        case 1:
            BlankScreen(graphics);
            SetSourceConversion(0);
            SetRenderFeature(21, 1, graphics);
            theFrameRoutine = (int)RunFieldFrame;
            mouseRoutine = (int)StoreFieldMousePoint;
            keyRoutineHere = (int)FieldTestStub;
            enterRoutine = (int)StartFieldModule;
            leaveRoutine = 0;
            RequestGameMode((int)routines, graphics);
            break;
        case 3:
            SetSourceConversion(0);
            StorePositionInSavemap();
            if (worldMapExit != 2) {
                if (previousModule == 2) {
                    worldMapExit = 1;
                } else {
                    worldMapExit = 0;
                }
                worldStartPlace = currentFieldId;
            }
            theFrameRoutine = (int)UpdateWorldMap;
            mouseRoutine = (int)StartWorldMapIdle;
            keyRoutineHere = (int)StopWorldMapIdle;
            enterRoutine = (int)EnterWorldMap;
            leaveRoutine = (int)LeaveWorldMap;
            RequestGameMode((int)routines, graphics);
            break;
        case 7:
            SetSourceConversion(0);
            BlankScreen(graphics);
            theFrameRoutine = (int)RunChocoboRace;
            mouseRoutine = (int)OnChocoboMouse;
            keyRoutineHere = (int)OnChocoboKey;
            enterRoutine = (int)EnterChocoboRace;
            leaveRoutine = (int)LeaveChocoboRace;
            RequestGameMode((int)routines, graphics);
            break;
        case 9:
            SetSourceConversion(0);
            BlankScreen(graphics);
            theFrameRoutine = (int)RunCondor;
            mouseRoutine = (int)OnCondorMouseMove;
            keyRoutineHere = (int)OnCondorKey;
            enterRoutine = (int)EnterCondor;
            leaveRoutine = (int)LeaveCondor;
            RequestGameMode((int)routines, graphics);
            break;
        case 6:
            SetSourceConversion(0);
            BlankScreen(graphics);
            theFrameRoutine = (int)RunHighway;
            mouseRoutine = (int)OnHighwayMouse;
            keyRoutineHere = (int)OnHighwayKey;
            enterRoutine = (int)EnterHighway;
            leaveRoutine = (int)LeaveHighway;
            RequestGameMode((int)routines, graphics);
            break;
        case 11:
            SetSourceConversion(0);
            BlankScreen(graphics);
            theFrameRoutine = (int)RunCoaster;
            mouseRoutine = (int)OnCoasterMouse;
            keyRoutineHere = (int)OnCoasterKey;
            enterRoutine = (int)EnterCoaster;
            leaveRoutine = (int)LeaveCoaster;
            RequestGameMode((int)routines, graphics);
            break;
        case 10:
            SetSourceConversion(1);
            BlankScreen(graphics);
            theFrameRoutine = (int)UpdateSubmarine;
            mouseRoutine = 0;
            keyRoutineHere = 0;
            enterRoutine = (int)StartSubmarine;
            leaveRoutine = (int)EndSubmarine;
            RequestGameMode((int)routines, graphics);
            break;
        case 8:
        case 14:
            BlankScreen(graphics);
            theFrameRoutine = (int)RunSnowboard;
            mouseRoutine = (int)OnSnowboardMouse;
            keyRoutineHere = (int)OnSnowboardKey;
            enterRoutine = (int)EnterSnowboard;
            leaveRoutine = (int)LeaveSnowboard;
            RequestGameMode((int)routines, graphics);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reacts when the player goes to another program or comes back.
 * HOW: Coming back it restores the surface of a movie; going away it stops a movie that runs.
 * Entry: not 0 when the game becomes the active program.
 * Exit: nothing. */
/* @implements 0x00409C32 ff7 OnGameActivated */
void OnGameActivated(int isActivated)
{
    int stoppedMovie;
    int becomesActive;

    becomesActive = 0;
    stoppedMovie = 0;
    OutputDebugStringA((int)"WM_ACTIVATEAPP \n");
    becomesActive = isActivated;
    if (becomesActive) {
        IgnoreDebugText("Activating...\n");
        if (!RestoreMovieSurface()) {
            OutputDebugStringA((int)"Could not restore movie surface \n");
        }
    } else {
        IgnoreDebugText("Deactivating...\n");
        if (isMovieRunning) {
            stoppedMovie = 1;
            StopMovie();
        }
    }
}

/* WHAT IT DOES: Reacts when Windows tells that a disc was put in or taken out.
 * HOW: Hands the message on to the part that looks after the game disc. The second value goes
 *      unused.
 * Entry: the kind of change, the data of the message, the graphics record.
 * Exit: nothing. */
/* @implements 0x00409CA6 ff7 OnDeviceChanged */
void OnDeviceChanged(int changeKind, int changeData, int graphics)
{
    OnDiscMessage(changeKind, graphics);
}

/* WHAT IT DOES: Tells whether the keys that end the game work at this moment.
 * HOW: They do not during the swirl, mode 24, the ending movie, the opening pictures, the
 *      closing names and the submarine game, nor in the field while a movie runs.
 * Entry: nothing.
 * Exit: returns 1 when they work, else 0. */
/* @implements 0x00409CBB ff7 MayQuitNow */
int MayQuitNow(void)
{
    if (currentGameMode == 23 || (currentGameMode == 24 || (currentGameMode == 25 || (currentGameMode == 27 || (currentGameMode == 28 || currentGameMode == 10))))) {
        return 0;
    }
    if (currentGameMode == 1) {
        if (!IsMovieStopped()) {
            return 0;
        }
        return 1;
    }
    return 1;
}

/* WHAT IT DOES: Keeps the place of the mouse that Windows reports in the main mode.
 * HOW: The place comes as two 16 bit numbers in one word. The message number is read and not
 *      used.
 * Entry: the message, its keys, the place, the graphics record.
 * Exit: nothing. */
/* @implements 0x00409D31 ff7 OnMainMouseMove */
void OnMainMouseMove(int windowMessage, int messageKeys, u16 pointWord, MainMouseGraphics *graphics)
{
    int messageKind;
    int mouseY;
    int mouseX;

    mouseX = pointWord;
    mouseY = (u16)((u32)*(int *)&pointWord >> 16 & 0xffff);
    graphics->cursorX = mouseX;
    graphics->cursorY = mouseY;
    messageKind = windowMessage;
}

/* WHAT IT DOES: Takes the keys that Windows reports in the main mode.
 * HOW: Notes whether Ctrl and Shift are held. Shift and F1 turns the first test switch round,
 *      F1 alone shows a small message for testing. Ctrl and the typed character q should end
 *      the game, but Windows sends another character while Ctrl is held, so that does not
 *      happen.
 * Entry: the message, the key or character, a value nothing reads, the graphics record.
 * Exit: nothing. */
/* @implements 0x00409D79 ff7 OnMainKey */
void OnMainKey(int windowMessage, int keyCode, int keyData, GraphicsState *graphics)
{
    u8 character;
    int releasedKey;
    int keyDown;

    switch (windowMessage) {
    case 256:
        keyDown = keyCode;
        if (*(int *)((char *)testState + 44)) {
            switch (keyDown) {
            case 17:
                testState->isControlHeld = 1;
                break;
            case 16:
                testState->isShiftHeld = 1;
                break;
            case 13:
                break;
            case 112:
                *(int *)((char *)testState + 52) ^= 1;
            }
        } else {
            switch (keyDown) {
            case 17:
                testState->isControlHeld = 1;
                break;
            case 16:
                testState->isShiftHeld = 1;
                break;
            case 13:
                break;
            case 112:
                ShowGraphicsMessage(graphics, "F1", "KEYPRESS", 0);
            }
        }
        break;
    case 257:
        releasedKey = keyCode;
        switch (releasedKey) {
        case 17:
            testState->isControlHeld = 0.0f;
            break;
        case 16:
            testState->isShiftHeld = 0.0f;
        }
        break;
    case 258:
        character = keyCode;
        switch (character) {
        case 113:
            if (*(int *)((char *)testState + 40)) {
                currentGameMode = 19;
            }
        }
    }
}

/* WHAT IT DOES: Checks what the game needs before its window opens and makes the graphics
 *      record with all handlers of the game.
 * HOW: Reads the paths and looks for 50 million bytes of free swap memory. Looks in the
 *      registry whether display, MIDI and sound devices were chosen; if one is missing, it runs
 *      ff7config.exe, waits for it and ends the game when that reports an error. Then it asks
 *      for one of the three game discs. After an error it sets the mode for the end of the
 *      program and goes on all the same. The record gets a view of 90 degrees, a depth from 125
 *      to 50000, the settings of the registry and the routines for start, end, mode, messages
 *      and quitting.
 * Entry: two values that are always 0 and are not used.
 * Exit: nothing. */
/* @implements 0x00409FD1 ff7 SetUpGame */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetUpGame(int firstUnused, int secondUnused)
{
    int curStartupInfo;
    int startupRest;
    int startupDesktopHere;
    int spareStore[8];
    int processFlags;
    s16 windowShowUsed[2];
    int curReservedEnd;
    int oneSpare[3];
    int configResultVal;
    int configProcessHeld;
    int oneThreadHandle;
    int configProcessId;
    int configThreadIdKept;
    int programPath[64];
    int theRegistryKey;
    int curMidiDevice;
    int memoryStatus[5];
    u32 availableSwap;
    int curUnused[2];
    int valueType;
    int ownIsConfigured;
    GraphicsState *graphics;
    int notUsed[64];
    int dataSize;
    int deviceId[4];

    ownIsConfigured = 1;
    SetMemoryTracking(reportsMemory);
    ReadGamePaths();
    GlobalMemoryStatus((int)memoryStatus);
    if (availableSwap < 0x2faf080) {
        MessageBoxA(0, (int)"There is insufficient swap space to play FF7.", (int)"No Swap Space", 16);
        FreeGamePaths();
        currentGameMode = 19;
    }
    if (!RegOpenKeyExA(-0x7ffffffe, (int)setupDisplayKey, 0, 1, (int)&theRegistryKey)) {
        dataSize = 16;
        if (!RegQueryValueExA(theRegistryKey, (int)setupDisplayValueName, 0, (int)&valueType, (int)deviceId, (int)&dataSize) && !dataSize) {
            ownIsConfigured = 0;
        }
        RegCloseKey(theRegistryKey);
    } else {
        ownIsConfigured = 0;
    }
    if (!RegOpenKeyExA(-0x7ffffffe, (int)setupMidiKey, 0, 1, (int)&theRegistryKey)) {
        dataSize = 4;
        if (!RegQueryValueExA(theRegistryKey, (int)setupMidiValueName, 0, (int)&valueType, (int)&curMidiDevice, (int)&dataSize) && curMidiDevice == -1) {
            ownIsConfigured = 0;
        }
        RegCloseKey(theRegistryKey);
    } else {
        ownIsConfigured = 0;
    }
    if (!RegOpenKeyExA(-0x7ffffffe, (int)setupSoundKey, 0, 1, (int)&theRegistryKey)) {
        dataSize = 16;
        if (!RegQueryValueExA(theRegistryKey, (int)setupSoundValueName, 0, (int)&valueType, (int)deviceId, (int)&dataSize) && !dataSize) {
            ownIsConfigured = 0;
        }
        RegCloseKey(theRegistryKey);
    } else {
        ownIsConfigured = 0;
    }
    if (!ownIsConfigured) {
        curStartupInfo = 0;
        memset(&startupRest, 0, 64);
        configProcessHeld = 0;
        memset(&oneThreadHandle, 0, 12);
        curStartupInfo = 68;
        startupRest = 0;
        curReservedEnd = 0;
        windowShowUsed[1] = 0;
        startupDesktopHere = 0;
        processFlags = 0;
        strcpy((char *)programPath, (const char *)installPath);
        strcat((char *)programPath, (const char *)"ff7config.exe");
        CreateProcessA(0, (int)programPath, 0, 0, 1, 32, 0, 0, (int)&curStartupInfo, (int)&configProcessHeld);
        WaitForSingleObject(configProcessHeld, -1);
        GetExitCodeProcess(configProcessHeld, (int)&configResultVal);
        if (configResultVal) {
            currentGameMode = 19;
        }
    }
    if (!GetInsertedDisc()) {
        MessageBoxA(0, (int)"Please insert FF7 Game Disc 1, 2, or 3 and try again.", (int)"Insert Game Disc", 16);
        FreeGamePaths();
        currentGameMode = 19;
    }
    graphics = NewDefaultGraphicsState();
    if (graphics) {
        graphics->viewAngle = 90.0f;
        graphics->nearPlane = 0x42fa0000;
        graphics->farPlane = 50000.0f;
        ApplyGraphicsSettings(graphics);
        graphics->startProgram = (int)StartGame;
        graphics->runMode = (int)RunMainMode;
        graphics->endProgram = (int)EndGame;
        graphics->enterMode = (int)EnterMainMode;
        graphics->leaveMode = (int)LeaveMainMode;
        graphics->activateHandler = (int)OnGameActivated;
        graphics->deviceChangeHandler = (int)OnDeviceChanged;
        graphics->quitHandler = (int)RunQuitQuestion;
        graphics->mayQuitHandler = (int)MayQuitNow;
        graphics->mouseHandler = (int)OnMainMouseMove;
        graphics->keyboardHandler = (int)OnMainKey;
        SetGraphicsState(graphics);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
