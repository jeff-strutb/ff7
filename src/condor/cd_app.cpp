#include "game.h"

/* WHAT IT DOES: Takes the driver kind and the size of the screen and works out where the fort
 *      battle is drawn.
 * HOW: Size 2 is the double size: everything is doubled and the view is 640 by 440 with a black
 *      strip of 20 lines above. Size 0 is 320 by 220 with a strip of 10 lines. Any other size
 *      puts that small picture in the middle of a 640 by 480 screen.
 * Entry: the driver kind (0 when the picture is drawn through a surface) and the size of the
 *        screen.
 * Exit: nothing; the view, the scale and the origin are set. */
/* @implements 0x005F45A0 ff7 SetCondorScreen */
void SetCondorScreen(int driverKind, int screenMode)
{
    condorDriverKind = driverKind;
    condorScreenMode = screenMode;
    if (screenMode == 2) {
        SetCondorView(0, 20, 640, 440);
        condorScale = 2;
        condorViewSize = 220.0f;
        condorOriginX = 0;
        condorOriginY = 0;
        condorTopMargin = 20;
    } else {
        condorScale = 1;
        condorViewSize = 220.0f;
        condorTopMargin = 10;
        if (!screenMode) {
            SetCondorView(0, 10, 320, 220);
            condorOriginX = 0;
            condorOriginY = 0;
        } else {
            SetCondorView(160, 130, 320, 220);
            condorOriginX = 160;
            condorOriginY = 120;
        }
    }
}

/* WHAT IT DOES: Sets the drawing area of the fort battle.
 * HOW: Stores the left and upper edge, the width and the height.
 * Entry: left edge, upper edge, width and height in points of the screen.
 * Exit: nothing; the four globals of the view are set. */
/* @implements 0x005F4689 ff7 SetCondorView */
void SetCondorView(int left, int top, int width, int height)
{
    condorViewLeft = left;
    condorViewWidth = width;
    condorViewTop = top;
    condorViewHeight = height;
}

/* WHAT IT DOES: Frees a record of the fort battle that holds a model.
 * HOW: Frees the model first and then the record. Does nothing without a record. Nothing calls
 *      it.
 * Entry: the record and the graphics record.
 * Exit: nothing. */
/* @implements 0x005F46B0 ff7 FreeCondorModelHolder */
void FreeCondorModelHolder(CondorModelHolder *holder, GraphicsState *graphics)
{
    if (holder) {
        FreeModel(holder->model, graphics);
        FreeMemory((int)holder, "C:\\FF7\\condor\\cd_app.cpp", 119);
    }
}

/* WHAT IT DOES: Makes a cleared record of 16 bytes and writes three numbers to its start.
 * HOW: The numbers have the bits of the whole numbers 1, 1 and 4, seen here as very small
 *      floats. Nothing calls it.
 * Entry: nothing.
 * Exit: the record, or 0 when there is no memory. */
/* @implements 0x005F46E1 ff7 CreateCondorVector */
FloatVector *CreateCondorVector(void)
{
    FloatVector *vector;

    vector = (FloatVector *)AllocateClearedMemory(1, 16, "C:\\FF7\\condor\\cd_app.cpp", 127);
    if (vector) {
        *(int *)&vector->x = 1;
        *(int *)&vector->y = 1;
        *(int *)&vector->z = 4;
    }
    return vector;
}

/* WHAT IT DOES: Sets up the fort battle when the game goes into it.
 * HOW: Works out the clock ticks of one frame at 60 frames a second, sets the depths and the
 *      size of the view, takes over the surfaces of the screen and loads the sounds. Then it
 *      loads the models of the units and starts the battle. The files come from an archive, as
 *      the flag for it is always switched on here.
 * Entry: the graphics record of the program.
 * Exit: nothing. */
/* @implements 0x005F4725 ff7 EnterCondor */
void EnterCondor(GraphicsState *graphics)
{
    int skeletonFlags;
    GraphicsLoadOptions *loadOptions;
    int done;
    int ownCurrentFolder[32];
    int optionStore[29];

    done = 0;
    loadOptions = (GraphicsLoadOptions *)optionStore;
    condorTicksPerFrame = graphics->clockFrequency / 60.0;
    condorKeepsTime = 1;
    condorUsesArchive = 1;
    if (1) {
        graphics->nearPlane = 0x42c80000;
        graphics->farPlane = 32000.0f;
        graphics->useDirect3d2 = 1;
        ((int (*)(double))PsxSetViewSize)(condorViewSize);
        GetDefaultSkeletonFlags(&skeletonFlags);
        skeletonFlags = 0x4051;
        SetSkeletonFlags(&skeletonFlags);
        done = 1;
        condorHasEnded = 0;
        SetDefaultLoadFlags(0x100000);
        StartDrawPass(0, graphics);
        TakeCondorSurfaces(graphics);
        GetCurrentDirectoryA(256, (int)ownCurrentFolder);
        InitFortSound();
        LoadFortSounds();
        SetAllChannelVolumes(127);
        InitFortMouse();
        ReadCondorPixelFormat(graphics);
        SetViewport(condorViewLeft, condorViewTop, condorViewWidth, condorViewHeight, graphics);
        InitLoadOptions(loadOptions);
        loadOptions->flags |= 0x2000000;
        SetLoadBlendMode(4, loadOptions);
        LoadFortModels(loadOptions, graphics);
        InitBlendLoadOptions(4, loadOptions);
        SetupFortBattle(graphics, loadOptions);
    }
}

/* WHAT IT DOES: Asks for the main mode so that the game goes back to the field after the fort
 *      battle.
 * HOW: Notes module 9 as the one that ran last and field as the game mode. Then it fills a
 *      record with the five routines of the main mode and hands it over.
 * Entry: the graphics record of the program.
 * Exit: nothing. */
/* @implements 0x005F48E1 ff7 ReturnFromCondor */
void ReturnFromCondor(GraphicsState *graphics)
{
    int modeRoutines[2];
    int enterRoutine;
    int leaveRoutine;
    int theFrameRoutine;
    int mouseRoutine;
    int keyRoutineHere;

    previousModule = 9;
    currentGameMode = 1;
    theFrameRoutine = (int)RunMainMode;
    mouseRoutine = (int)OnMainMouseMove;
    keyRoutineHere = (int)OnMainKey;
    enterRoutine = (int)EnterMainMode;
    leaveRoutine = (int)LeaveMainMode;
    RequestGameMode((int)modeRoutines, graphics);
}

/* WHAT IT DOES: Saves the result of the fort battle and frees all it used.
 * HOW: Writes the result to the saved game, then frees the pictures and files, the help
 *      picture, the sounds and the models, and forgets the surfaces.
 * Entry: the graphics record of the program.
 * Exit: nothing. */
/* @implements 0x005F4930 ff7 LeaveCondor */
void LeaveCondor(GraphicsState *graphics)
{
    SaveFortResult();
    FreeFortPictures();
    FreeFortHelpPicture();
    UnloadFortSounds();
    FreeFortModels(graphics);
    condorDirectDraw = 0;
    condorFrontSurface = 0;
    condorHasEnded = 1;
}

/* WHAT IT DOES: Writes a line of text in yellow on blue with the text routines of Windows.
 * HOW: Sets the two colours and draws the whole text. Nothing calls it.
 * Entry: the place, the text and the device context.
 * Exit: nothing. */
/* @implements 0x005F4973 ff7 DrawCondorText */
void DrawCondorText(int textX, int textY, int message, int deviceContext)
{
    SetBkColor(deviceContext, 0xff0000);
    SetTextColor(deviceContext, 0xffff);
    TextOutA(deviceContext, textX, textY, message, lstrlenA(message));
}

/* WHAT IT DOES: Runs one frame of the fort battle, or goes back when it has ended.
 * HOW: Notes the time at which the frame starts, clears the picture, reads the buttons and
 *      moves the battle on. When the request has the number 4 (lost) or 5 (won) the game goes
 *      back to the field, else the frame is drawn.
 * Entry: the graphics record of the program.
 * Exit: nothing. */
/* @implements 0x005F49B7 ff7 RunCondor */
void RunCondor(GraphicsState *graphics)
{
    int theRequest;
    int isRunning;

    ReadClockCounter((int)condorFrameStart);
    isRunning = 1;
    ClearScreenParts(0, 1, 1, graphics);
    theRequest = ControlFortBattle((PsxTurnMatrix *)&fortMapMatrix[0].turn, (int)fortCameraMatrix);
    RunFortRequest(theRequest);
    if (fortRequest >= 4) {
        ReturnFromCondor(graphics);
    } else {
        DrawCondorFrame(graphics);
    }
}

/* WHAT IT DOES: Takes the mouse movement of the fort battle and does nothing with it.
 * HOW: The body is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F4A2C ff7 OnCondorMouseMove */
void OnCondorMouseMove(void)
{
}

/* WHAT IT DOES: Takes the key messages of the fort battle: F11 switches a test flag, F12
 *      switches control by mouse.
 * HOW: Looks only at messages of the kind 256, a key that goes down. Switching the mouse on
 *      starts its place and speed anew. Nothing reads the test flag.
 * Entry: the kind of the message and the code of the key.
 * Exit: nothing. */
/* @implements 0x005F4A31 ff7 OnCondorKey */
void OnCondorKey(int messageKind, int keyCode)
{
    int pressedKey;

    switch (messageKind) {
    case 256:
        pressedKey = keyCode;
        switch (pressedKey) {
        case 16:
            break;
        case 122:
            if (condorTestFlag) {
                condorTestFlag = 0;
            } else {
                condorTestFlag = 1;
            }
            break;
        case 123:
            if (fortMouseOn) {
                fortMouseOn = 0;
            } else {
                fortMouseOn = 1;
                RestartFortMouse();
            }
        }
    }
}

/* WHAT IT DOES: Makes the graphics record for a fort battle that runs as a program of its own.
 * HOW: Asks for the full screen with 16 bits and the hardware, sets the depths, the size of the
 *      view and the flags for skeletons, then reads the display settings from APP.CFG. The game
 *      itself does not come here.
 * Entry: two values that are not used.
 * Exit: nothing; the record is the one the program uses. */
/* @implements 0x005F4AB3 ff7 CreateCondorGraphics */
void CreateCondorGraphics(int unusedFirst, int unusedSecond)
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
        graphics->farPlane = 32000.0f;
        graphics->useDirect3d2 = 1;
        ((int (*)(double))PsxSetViewSize)(condorViewSize);
        GetDefaultSkeletonFlags(&skeletonFlags);
        skeletonFlags = 0x4051;
        SetSkeletonFlags(&skeletonFlags);
        oneConfigName = (void *)"APP.CFG";
        LoadDisplayConfigFile(oneConfigName, graphics);
        SetGraphicsState(graphics);
    }
}

/* WHAT IT DOES: Is called with each finished frame of the fort battle and does nothing.
 * HOW: The body is empty, only its room for locals is left.
 * Entry: the graphics record of the program.
 * Exit: nothing. */
/* @implements 0x005F4BCA ff7 DoNothingWithCondorFrame */
void DoNothingWithCondorFrame(int graphics)
{
    int unused[53];
}
