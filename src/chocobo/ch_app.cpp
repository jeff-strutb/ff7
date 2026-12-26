#include "game.h"

/* WHAT IT DOES: Sets the chocobo race up for the size of the screen.
 * HOW: Size 2 draws the 320 by 240 layout doubled on 640 by 480; sizes 0 and 1 draw it as it
 *      is, 1 in the middle of the bigger screen. Each size has its own tables of pictures, its
 *      own size of scenery picture and its own routine for numbers.
 * Entry: 1 for the software driver, else 0, and the size of the screen from 0 to 2.
 * Exit: nothing; the screen settings of the race are set. */
/* @implements 0x007634D0 ff7 SetChocoboScreen */
void SetChocoboScreen(int driverIsKind1, int screenSize)
{
    raceSoftwareCards = driverIsKind1;
    raceScreenSize = screenSize;
    if (screenSize == 2) {
        SetRaceView(0, 8, 640, 464);
        raceScreenScale = 2;
        raceProjectionSize = 232.0f;
        raceScreenLeft = 0;
        raceScreenTop = 0;
        raceScreenMargin = 8;
        betTexts = (int)betTextsLarge;
        resultTexts = (int)resultTextsLarge;
        betPanels = (int)&betPanelsLarge[0].sprite;
        resultPanels = (int)resultPanelsLarge;
        racerDigits = (int)racerDigitsLarge;
        raceOverPictures = (RaceOverPicturePair *)raceOverPicturesLarge;
        ridingModePictures = (RacePicture *)ridingModePicturesLarge;
        betTextCount = 11;
        drawRaceNumber = (int)DrawRaceNumberLarge;
        pairDigits = (RacePairDigitPicture *)pairDigitsLarge;
        scenerySize = 32;
    } else {
        betTexts = (int)betTextsSmall;
        resultTexts = (int)resultTextsSmall;
        betPanels = (int)betPanelsSmall;
        resultPanels = (int)resultPanelsSmall;
        racerDigits = (int)racerDigitsSmall;
        raceOverPictures = (RaceOverPicturePair *)raceOverPicturesSmall;
        ridingModePictures = (RacePicture *)ridingModePicturesSmall;
        betTextCount = 10;
        drawRaceNumber = (int)DrawRaceNumberSmall;
        pairDigits = (RacePairDigitPicture *)pairDigitsSmall;
        scenerySize = 16;
        raceScreenScale = 1;
        raceProjectionSize = 232.0f;
        raceScreenMargin = 4;
        if (!screenSize) {
            SetRaceView(0, 4, 320, 232);
            raceScreenLeft = 0;
            raceScreenTop = 0;
        } else {
            SetRaceView(160, 124, 320, 232);
            raceScreenLeft = 160;
            raceScreenTop = 120;
        }
    }
}

/* WHAT IT DOES: Keeps the part of the screen that the race draws to.
 * HOW: Stores the four numbers.
 * Entry: left edge, top edge, width and height.
 * Exit: nothing. */
/* @implements 0x00763696 ff7 SetRaceView */
void SetRaceView(int left, int top, int width, int height)
{
    raceViewX = left;
    raceViewWidth = width;
    raceViewY = top;
    raceViewHeight = height;
}

/* WHAT IT DOES: Frees a record that holds a model, together with the model.
 * HOW: Does nothing when there is no record.
 * Entry: the record and the graphics record.
 * Exit: nothing. */
/* @implements 0x007636BD ff7 FreeRaceModelHolder */
void FreeRaceModelHolder(RaceModelHolder *holder, GraphicsState *graphics)
{
    if (holder) {
        FreeModel(holder->model, graphics);
        FreeMemory((int)holder, "C:\\FF7\\chocobo\\ch_app.cpp", 171);
    }
}

/* WHAT IT DOES: Makes an empty record for a model.
 * HOW: Takes 16 cleared bytes and sets the first three values to 1, 1 and 4; what they mean is
 *      not known.
 * Entry: nothing.
 * Exit: the record, or 0 when there is no memory. */
/* @implements 0x007636F1 ff7 CreateRaceModelHolder */
RaceModelHolderStart *CreateRaceModelHolder(void)
{
    RaceModelHolderStart *holder;

    holder = (RaceModelHolderStart *)AllocateClearedMemory(1, 16, "C:\\FF7\\chocobo\\ch_app.cpp", 179);
    if (holder) {
        holder->settingA = 1;
        holder->settingB = 1;
        holder->settingC = 4;
    }
    return holder;
}

/* WHAT IT DOES: Prepares the place for the sound commands of the race.
 * HOW: Points the sound command at its fixed memory.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00763738 ff7 SetUpRaceSound */
void SetUpRaceSound(void)
{
    raceSound = (RaceSoundCommand *)raceSoundBuffer;
}

/* WHAT IT DOES: Sets up the chocobo race when the game goes into it.
 * HOW: Sets the nearest and farthest depth, the projection, the flags for skeletons and the way
 *      matrices are ordered, then keeps the DirectDraw surfaces, makes the colours, sets the
 *      volume and the length of a frame, and loads the race. The files come from the archive.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00763747 ff7 EnterChocoboRace */
void EnterChocoboRace(GraphicsState *graphics)
{
    int skeletonFlags[33];
    int isReady;
    int unused[32];

    isReady = 0;
    raceUsesArchive = 1;
    raceFrameLate = 0;
    if (1) {
        graphics->nearPlane = 0x42c80000;
        graphics->farPlane = 80000.0f;
        graphics->useDirect3d2 = 1;
        ((int (*)(double))PsxSetViewSize)(raceProjectionSize);
        GetDefaultSkeletonFlags(skeletonFlags);
        skeletonFlags[0] = 0x8051;
        SetSkeletonFlags(skeletonFlags);
        PsxSetColumnOrder(0);
        isReady = 1;
        raceLeaves = 0;
        SetDefaultLoadFlags(0x100000);
        StartDrawPass(0, graphics);
        KeepRaceSurfaces(graphics);
        BuildChocoboColours();
        SetUpRaceSound();
        SetAllChannelVolumes(127);
        raceTicksPerFrame = graphics->clockFrequency / 30.0;
        ReadScreenPixelLayout(graphics);
        SetViewport(raceViewX, raceViewY, raceViewWidth, raceViewHeight, graphics);
        raceKeepsPace = 1;
        LoadRaceScreens();
    }
}

/* WHAT IT DOES: Loads all that a race needs and places the camera for the first screen.
 * HOW: Asks for models with blend kind 4, loads the race, then builds a camera that is turned
 *      by half a turn and stands 900 units off the middle of the screen.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076388F ff7 LoadRaceScreens */
void LoadRaceScreens(void)
{
    s16 theCameraAngles[2];
    s16 angleRoll;
    int offsetX;
    int moveY;
    int ownMoveZ;
    int unused;
    GraphicsLoadOptions *options;
    GraphicsState *this_graphics;
    int optionsMemory[29];

    this_graphics = GetGraphicsState();
    options = (GraphicsLoadOptions *)optionsMemory;
    InitLoadOptions(options);
    options->flags |= 0x100000;
    SetLoadBlendMode(4, options);
    StartRace(this_graphics, options);
    PsxSetScreenCentre(0, 0);
    theCameraAngles[0] = 0;
    theCameraAngles[1] = 0;
    angleRoll = 0x800;
    PsxRotMatrix((EffectScratchVector *)theCameraAngles, (PsxTurnMatrix *)raceCameraPsx);
    offsetX = 320;
    moveY = 240;
    ownMoveZ = 900;
    PsxTransMatrix((PsxMatrixNode *)raceCameraPsx, (EffectScratchWork *)&offsetX);
    PsxSetRotMatrix((PsxTurnMatrix *)raceCameraPsx);
    PsxSetTransMatrix((PsxMatrixNode *)raceCameraPsx);
    PsxMatrixToFloat((PsxMatrix *)raceCameraPsx, (Matrix4 *)raceCameraFloat);
    UseRaceCamera(this_graphics);
}

/* WHAT IT DOES: Frees the race course and its sound effects.
 * HOW: Single files were read into a piece of memory for each part, so each part is freed; from
 *      the archive the whole file lies in one piece. The shapes made ready to draw are freed in
 *      both cases. The scenery and the lanes are among the parts.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00763988 ff7 FreeRaceCourse */
void FreeRaceCourse(void)
{
    if (raceCourse) {
        if (!raceUsesArchive) {
            if (raceCourse->segments) {
                FreeMemory(raceCourse->segments, "C:\\FF7\\chocobo\\ch_app.cpp", 377);
                raceCourse->segments = 0;
            }
            if (raceCourse->quads) {
                FreeMemory(raceCourse->quads, "C:\\FF7\\chocobo\\ch_app.cpp", 382);
                raceCourse->quads = 0;
            }
            if (raceCourse->triangles) {
                FreeMemory(raceCourse->triangles, "C:\\FF7\\chocobo\\ch_app.cpp", 387);
                raceCourse->triangles = 0;
            }
            if (raceCourse->drawStarts) {
                FreeMemory(raceCourse->drawStarts, "C:\\FF7\\chocobo\\ch_app.cpp", 392);
                raceCourse->drawStarts = 0;
            }
            if (raceCourse->drawList) {
                FreeMemory(raceCourse->drawList, "C:\\FF7\\chocobo\\ch_app.cpp", 397);
                raceCourse->drawList = 0;
            }
            if (raceCourse->backdrop) {
                FreeMemory(raceCourse->backdrop, "C:\\FF7\\chocobo\\ch_app.cpp", 402);
                raceCourse->backdrop = 0;
            }
            if (raceCourse->scenery) {
                FreeMemory(raceCourse->scenery, "C:\\FF7\\chocobo\\ch_app.cpp", 407);
                raceCourse->scenery = 0;
            }
            if (raceCourse->lanes) {
                FreeMemory(raceCourse->lanes, "C:\\FF7\\chocobo\\ch_app.cpp", 412);
                raceCourse->lanes = 0;
            }
        } else if (raceCourseFile) {
            FreeMemory((int)raceCourseFile, "C:\\FF7\\chocobo\\ch_app.cpp", 419);
            raceCourseFile = 0;
        }
        if (raceCourse->quadShapes) {
            FreeMemory(raceCourse->quadShapes, "C:\\FF7\\chocobo\\ch_app.cpp", 425);
            raceCourse->quadShapes = 0;
        }
        if (raceCourse->triangleShapes) {
            FreeMemory(raceCourse->triangleShapes, "C:\\FF7\\chocobo\\ch_app.cpp", 430);
            raceCourse->triangleShapes = 0;
        }
        if (raceCourse->backdropShapes) {
            FreeMemory(raceCourse->backdropShapes, "C:\\FF7\\chocobo\\ch_app.cpp", 435);
            raceCourse->backdropShapes = 0;
        }
        FreeMemory((int)raceCourse, "C:\\FF7\\chocobo\\ch_app.cpp", 439);
        raceCourse = 0;
    }
    UnloadCourseEffects();
}

/* WHAT IT DOES: Ends the chocobo race and frees it.
 * HOW: Frees the models, the sprites, the course, the scenery and the lists of shapes, forgets
 *      the DirectDraw object and the surface that is shown, and sets the mark for the way back
 *      to the field.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00763C38 ff7 LeaveChocoboRace */
void LeaveChocoboRace(void)
{
    FreeRaceModels();
    FreeRaceSprites();
    FreeRaceCourse();
    if (raceExtraMemory) {
        FreeMemory(raceExtraMemory, "C:\\FF7\\chocobo\\ch_app.cpp", 458);
        raceExtraMemory = 0;
    }
    FreeScenerySprites();
    FreeCourseLists();
    raceDirectDraw = 0;
    raceFrontSurface = 0;
    raceLeaves = 1;
}

/* WHAT IT DOES: Writes a text on the window with the drawing routines of Windows.
 * HOW: Yellow letters on a blue background.
 * Entry: place, text and the device to draw on.
 * Exit: nothing. */
/* @implements 0x00763C9F ff7 DrawRaceDebugText */
void DrawRaceDebugText(int left, int top, int text, int device)
{
    SetBkColor(device, 0xff0000);
    SetTextColor(device, 0xffff);
    TextOutA(device, left, top, text, lstrlenA(text));
}

/* WHAT IT DOES: Goes back to the field once the race is over.
 * HOW: Does nothing until the race wants to leave. Clears the screen to black, notes the race
 *      as the module that ran before (7), asks for the main mode with its handlers, and clears
 *      the wish.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00763CE3 ff7 ReturnFromRace */
void ReturnFromRace(GraphicsState *graphics)
{
    int nextMode[2];
    int enterHandlerUsed;
    int leaveHandler;
    int runHandlerNow;
    int mouse_handler_here;
    int keyHandler;
    int clearRed;
    int clearGreen;
    int clearBlue;
    int clearAlpha;

    if (raceLeaves) {
        clearBlue = 0;
        clearGreen = 0;
        clearRed = 0;
        clearAlpha = 0x3f800000;
        SetBackgroundColour((int)&clearRed, graphics);
        ClearScreen(graphics);
        previousModule = 7;
        currentGameMode = 1;
        runHandlerNow = (int)RunMainMode;
        mouse_handler_here = (int)OnMainMouseMove;
        keyHandler = (int)OnMainKey;
        enterHandlerUsed = (int)EnterMainMode;
        leaveHandler = (int)LeaveMainMode;
        RequestGameMode((int)nextMode, graphics);
        raceLeaves = 0;
    }
}

/* WHAT IT DOES: Runs one frame of the chocobo race.
 * HOW: Notes the clock, clears the screen to black, reads the buttons and runs the present part
 *      of the race. Then waits for the end of the frame, or goes back to the field when the
 *      race is over.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00763D81 ff7 RunChocoboRace */
void RunChocoboRace(GraphicsState *graphics)
{
    int curSetToOne;
    int theSetToZero;
    int clearRed;
    int clearGreen;
    int clearBlue;
    int clearAlpha;

    theSetToZero = 0;
    curSetToOne = 1;
    ReadClockCounter((int)&raceFrameStart);
    clearBlue = 0;
    clearGreen = 0;
    clearRed = 0;
    clearAlpha = 0x3f800000;
    SetBackgroundColour((int)&clearRed, graphics);
    ClearScreen(graphics);
    ReadRaceButtons();
    RunRaceStage();
    if (!raceLeaves) {
        FinishRaceFrame(graphics);
    } else {
        ReturnFromRace(graphics);
    }
}

/* WHAT IT DOES: Runs a frame of the race whose picture is left out because the race has fallen
 *      behind.
 * HOW: Reads the buttons and runs the present part of the race without clearing the screen,
 *      waits for the end of the frame, and looks whether the race is over.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00763E0B ff7 RunLateRaceFrame */
void RunLateRaceFrame(GraphicsState *graphics)
{
    int unusedOne;
    int unusedZero;
    int unused[4];

    unusedZero = 0;
    unusedOne = 1;
    ReadClockCounter((int)&raceFrameStart);
    ReadRaceButtons();
    RunRaceStage();
    if (!raceLeaves) {
        FinishRaceFrame(graphics);
    }
    ReturnFromRace(graphics);
}

/* WHAT IT DOES: Does nothing with the mouse.
 * HOW: Empty but for room on the stack.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00763E5B ff7 OnChocoboMouse */
void OnChocoboMouse(void)
{
    int unused[3];
}

/* WHAT IT DOES: Does nothing with the keys.
 * HOW: Empty but for room on the stack.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00763E65 ff7 OnChocoboKey */
void OnChocoboKey(void)
{
    int unused[3];
}

/* WHAT IT DOES: Prepares the graphics for a race that runs as a program of its own.
 * HOW: Makes a graphics record with 16 bits, full screen and a hardware device, sets the
 *      depths, the projection and the skeleton flags as for the race in the game, and reads the
 *      display settings from APP.CFG. The game itself does not go this way.
 * Entry: two values that are not used.
 * Exit: nothing; the graphics record of the program is set. */
/* @implements 0x00763E6F ff7 SetUpStandaloneRace */
void SetUpStandaloneRace(int unusedFirst, int unusedSecond)
{
    void *oneConfigName;
    int skeletonFlags;
    GraphicsState *graphics;

    SetMemoryTracking(0);
    graphics = NewDefaultGraphicsState();
    if (graphics) {
        graphics->screenBits = 16;
        graphics->fullScreen = 1;
        graphics->usePrimaryDevice = 1;
        graphics->useSystemMemory = 0;
        graphics->useSoftware3d = 1;
        if (graphics->useSoftware3d) {
            graphics->useRgbColourModel = 1;
        }
        graphics->logCaps = 0;
        graphics->showCursor = 1;
        graphics->nearPlane = 0x42c80000;
        graphics->farPlane = 80000.0f;
        graphics->useDirect3d2 = 1;
        ((int (*)(double))PsxSetViewSize)(raceProjectionSize);
        GetDefaultSkeletonFlags(&skeletonFlags);
        skeletonFlags = 0x8051;
        SetSkeletonFlags(&skeletonFlags);
        oneConfigName = (void *)"APP.CFG";
        LoadDisplayConfigFile(oneConfigName, graphics);
        SetGraphicsState(graphics);
    }
}

/* WHAT IT DOES: Does nothing; it is called each frame with the graphics record.
 * HOW: Empty but for room on the stack; what it once did is not known.
 * Entry: the graphics record, which is not used.
 * Exit: nothing. */
/* @implements 0x00763F86 ff7 DrawRaceDebugInfo */
void DrawRaceDebugInfo(int graphics)
{
    int unused[53];
}
