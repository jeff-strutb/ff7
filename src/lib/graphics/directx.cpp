#include "game.h"

/* WHAT IT DOES: Fills the options for the program's log with the default settings.
 * HOW: Clears the two words, turns the log on and names the file APP.LOG.
 * Entry: the options to fill.
 * Exit: the options hold the defaults. */
/* @implements 0x00675B10 ff7 InitLogOptions */
void InitLogOptions(LogOptions *options)
{
    ClearMemory(8, (int)options);
    options->logOn = 1;
    options->fileName = (int)"APP.LOG";
}

/* WHAT IT DOES: Makes the graphics record and opens the log of the program.
 * HOW: Takes 2704 cleared bytes. The log file lies in the present folder when that is known,
 *      otherwise only its name is used. The speed of the clock is measured, and the projection
 *      starts with a view angle of 90 degrees and planes at 5 and 2000. The name of the file is
 *      read before the options are tested for 0, so options have to be given.
 * Entry: the options for the log.
 * Exit: the record, or 0 without memory. It is not yet set as the record of the program. */
/* @implements 0x00675B36 ff7 NewGraphicsState */
GraphicsState *NewGraphicsState(LogOptions *options)
{
    int folderPath[50];
    GraphicsState *state;

    state = (GraphicsState *)AllocateClearedMemory(1, 0xa90, "C:\\lib\\src\\graphics\\directx.cpp", 55);
    if (state) {
        state->debugOutput = 1;
        state->logEnabled = 1;
        sprintf((int)logFilePath, (int)"%s", options->fileName);
        if (_getcwd((int)folderPath, 200)) {
            sprintf((int)logFilePath, (int)logPathFormat, (int)folderPath, options->fileName);
        }
        if (options) {
            state->logEnabled = options->logOn;
            if (options->logOn) {
                state->logFile = OpenLogFile(logFilePath);
            }
        }
        state->clockFrequency = MeasureClockRate((ClockReading *)((int)state + 56));
        state->viewAngle = 90.0f;
        state->nearPlane = 0x40a00000;
        state->farPlane = 2000.0f;
        state->flipOn = 1;
        state->helperRoutines = (int)dllHelperRoutines;
    }
    return state;
}

/* WHAT IT DOES: Makes a graphics record with the default options for the log and drops it.
 *      Nothing calls it.
 * HOW: Fills the options and makes the record; the address of the record is neither stored nor
 *      given back.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00675C5C ff7 MakeUnusedGraphicsState */
void MakeUnusedGraphicsState(void)
{
    int options[2];

    InitLogOptions((LogOptions *)options);
    NewGraphicsState((LogOptions *)options);
}

/* WHAT IT DOES: Sets the graphics record that the whole program uses.
 * HOW: Stores the address.
 * Entry: the record, or 0 for none.
 * Exit: the record is the current one. */
/* @implements 0x00675C7E ff7 SetGraphicsState */
void SetGraphicsState(GraphicsState *state)
{
    currentGraphicsState = state;
}

/* WHAT IT DOES: Gives the graphics record that the whole program uses.
 * HOW: Reads the stored address.
 * Entry: nothing.
 * Exit: the record, or 0 before it is set. */
/* @implements 0x00675C8B ff7 GetGraphicsState */
GraphicsState *GetGraphicsState(void)
{
    return currentGraphicsState;
}

/* WHAT IT DOES: Turns the graphics record into the value that DirectX hands on to a callback.
 * HOW: Gives back what it gets; the value is the address itself.
 * Entry: the graphics record.
 * Exit: the value for the callback. */
/* @implements 0x00675C95 ff7 PackCallbackContext */
GraphicsState *PackCallbackContext(GraphicsState *state)
{
    return state;
}

/* WHAT IT DOES: Turns the value that a callback of DirectX receives back into the graphics
 *      record.
 * HOW: Gives back what it gets; the value is the address itself.
 * Entry: the value the callback received.
 * Exit: the graphics record. */
/* @implements 0x00675C9D ff7 UnpackCallbackContext */
GraphicsState *UnpackCallbackContext(GraphicsState *context)
{
    return context;
}

/* WHAT IT DOES: Gives the handle of the window of the game.
 * HOW: Reads it from the current graphics record.
 * Entry: nothing.
 * Exit: the handle, or 0 when there is no graphics record. */
/* @implements 0x00675CA5 ff7 GetGameWindow */
int GetGameWindow(void)
{
    int handle;
    GraphicsState *state;

    handle = 0;
    state = GetGraphicsState();
    if (state) {
        handle = state->window;
    }
    return handle;
}

/* WHAT IT DOES: Closes the log file, frees the graphics record and forgets it.
 * HOW: Does nothing when no record is set.
 * Entry: nothing.
 * Exit: the program has no graphics record. */
/* @implements 0x00675CD0 ff7 FreeGraphicsState */
void FreeGraphicsState(void)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state) {
        CloseLogFile(state->logFile);
        FreeMemory((int)state, "C:\\lib\\src\\graphics\\directx.cpp", 143);
        SetGraphicsState(0);
    }
}

/* WHAT IT DOES: Asks the main loop to end.
 * HOW: Sets the mark that the loop looks at.
 * Entry: the graphics record; it may be 0.
 * Exit: nothing. */
/* @implements 0x00675D18 ff7 RequestProgramEnd */
void RequestProgramEnd(GraphicsState *state)
{
    if (state) {
        state->endRequested = 1;
    }
}

/* WHAT IT DOES: Is the window procedure of the game.
 * HOW: The window is noted in the graphics record, then the message is sorted. Keyboard, mouse,
 *      activation (28) and changed devices (537) go to their handlers when they are set. Moving
 *      and sizing store the new place and size, and a size of kind 1 notes that the window is
 *      minimized. Painting only validates the window. Closing asks the main loop to end and
 *      posts the end of the program. Letting go of Q while Ctrl was pressed marks that the
 *      player wants to quit, after asking the handler that may forbid it when there is one.
 *      What is not known goes to DefWindowProcA.
 * Entry: the window, the message and its two parameters.
 * Exit: what DefWindowProcA answers for a message that is not handled here, 0 otherwise. */
/* @implements 0x00675D2C ff7 HandleWindowMessage */
int __stdcall HandleWindowMessage(int windowArg, int message, int firstParameter, int secondParameter)
{
    int keyCode;
    int paintInfo[16];
    int result;
    GraphicsState *stateRef;

    result = 0;
    stateRef = GetGraphicsState();
    if (stateRef) {
        stateRef->window = windowArg;
        switch ((u32)message) {
        case 6:
            break;
        case 28:
            if (stateRef->activateHandler) {
                ((int (*)(int, int))stateRef->activateHandler)(firstParameter, (int)stateRef);
            }
            break;
        case 537:
            if (stateRef->deviceChangeHandler) {
                ((int (*)(int, int, int))stateRef->deviceChangeHandler)(firstParameter, secondParameter, (int)stateRef);
            }
            break;
        case 275:
            break;
        case 3:
            stateRef->windowX = *(s16 *)&secondParameter;
            stateRef->windowY = (s16)(secondParameter >> 16 & 0xffff);
            break;
        case 15:
            BeginPaint(windowArg, (int)paintInfo);
            EndPaint(windowArg, (int)paintInfo);
            break;
        case 512:
        case 513:
        case 514:
        case 515:
        case 516:
        case 517:
        case 518:
        case 519:
        case 520:
        case 521:
            if (stateRef->mouseHandler) {
                ((int (*)(int, int, int, int))stateRef->mouseHandler)(message, firstParameter, secondParameter, (int)stateRef);
            }
            break;
        case 256:
        case 257:
        case 258:
            if (stateRef->keyboardHandler) {
                ((int (*)(int, int, int, int))stateRef->keyboardHandler)(message, firstParameter, secondParameter, (int)stateRef);
            }
            if (message == 257) {
                keyCode = firstParameter;
                if (keyCode == 81 && ((s16)GetAsyncKeyState(17) & 1) == 1) {
                    if (stateRef->mayQuitHandler) {
                        if (((int (*)(int))stateRef->mayQuitHandler)((int)stateRef)) {
                            stateRef->quitRequested = 1;
                        }
                    } else {
                        stateRef->quitRequested = 1;
                    }
                }
            }
            break;
        case 5:
            stateRef->windowWidth = secondParameter & 0xffff;
            stateRef->windowHeight = (u16)((u32)secondParameter >> 16 & 0xffff);
            stateRef->windowMinimized = 0;
            switch (firstParameter) {
            case 1:
                stateRef->windowMinimized = 1;
            case 0:
                ;
            }
            break;
        case 16:
            LogText("WM_CLOSE \n");
            RequestProgramEnd(stateRef);
            PostQuitMessage(0);
            break;
        case 18:
            LogText("WM_QUIT \n");
            stateRef->quitCode = firstParameter;
            break;
        case 2:
            break;
        default:
            result = 1;
        }
    }
    if (result) {
        result = DefWindowProcA(windowArg, message, firstParameter, secondParameter);
    }
    return result;
}

/* WHAT IT DOES: Registers the window class and opens the window of the game.
 * HOW: Uses the window class of the graphics record when it brings one, otherwise a plain one
 *      with an arrow and a black background. The full screen takes a window without a frame, a
 *      window gets a title bar, unless the record brings a style of its own. The size with the
 *      frame is worked out for a window but not used: the window is made with the size of the
 *      screen. The size and depth of the desktop are noted; in a window the asked depth has to
 *      be that of the desktop. At the end the handler that starts the program and the one that
 *      enters the first game mode are called.
 * Entry: the handle of the program and the graphics record.
 * Exit: 1 when the window is open and the program has started, 0 otherwise. */
/* @implements 0x00676034 ff7 CreateGameWindow */
int CreateGameWindow(int program, GraphicsState *state)
{
    int textHeld[50];
    int thisScreenContext;
    int left;
    int myFrameTop;
    int frameRight;
    int frameBottom;
    int outerHeightNow;
    int ownOuterWidth;
    int height;
    int handle;
    int widthUsed;
    int curStyle;
    int windowClass;
    int procedure;
    int classExtraHeld;
    int windowExtra;
    int thisClassProgram;
    int icon;
    int cursor;
    int classBrush;
    int classMenuHere;
    int curClassName;
    int startedHeld;

    startedHeld = 0;
    if (state->hasWindowClass) {
        *(Block40 *)&windowClass = *(Block40 *)((char *)state + 0x9c0);
        procedure = (int)HandleWindowMessage;
    } else {
        windowClass = 11;
        procedure = (int)HandleWindowMessage;
        classExtraHeld = 0;
        windowExtra = 0;
        thisClassProgram = program;
        icon = 0;
        cursor = LoadCursorA(0, 0x7f00);
        classBrush = GetStockObject(4);
        classMenuHere = 0;
        curClassName = state->windowClassName;
    }
    if ((u16)RegisterClassA((int)&windowClass)) {
        if (state->fullScreen) {
            curStyle = -0x80000000;
        } else {
            curStyle = -0x7f360000;
        }
        if (state->hasWindowStyle) {
            curStyle = state->windowStyle;
        }
        widthUsed = state->screenWidth;
        height = state->screenHeight;
        if (!state->fullScreen) {
            left = 0;
            myFrameTop = 0;
            frameRight = widthUsed;
            frameBottom = height;
            AdjustWindowRect((int)&left, curStyle, curStyle & 0x80000 ? 1 : 0);
            ownOuterWidth = frameRight - left + 1;
            outerHeightNow = frameBottom - myFrameTop + 1;
        }
        handle = CreateWindowExA(0x40000, state->windowClassName, state->windowTitle, curStyle, -0x80000000, -0x80000000, widthUsed, height, 0, 0, program, 0);
        if (!state->showCursor) {
            ShowCursor(0);
        }
        state->window = handle;
        if (handle) {
            startedHeld = 1;
            ShowWindow(handle, 1);
            UpdateWindow(handle);
            thisScreenContext = GetDC(state->window);
            if (thisScreenContext) {
                state->desktopWidth = GetDeviceCaps(thisScreenContext, 8);
                state->desktopHeight = GetDeviceCaps(thisScreenContext, 10);
                state->desktopBits = GetDeviceCaps(thisScreenContext, 12);
                if (!state->fullScreen && (state->screenBits > 0 && state->screenBits != state->desktopBits)) {
                    sprintf((int)textHeld, (int)"Requested bits per pixel (%d) doesn't match desktop bits per pixel (%d)", state->screenBits, state->desktopBits);
                    ShowGraphicsMessage(state, (char *)textHeld, "ERROR", 0);
                    startedHeld = 0;
                }
                if (!state->screenBits) {
                    state->screenBits = state->desktopBits;
                }
                ReleaseDC(state->window, thisScreenContext);
            }
            if (startedHeld && state->startProgram) {
                if (!((int (*)(int))state->startProgram)((int)state)) {
                    startedHeld = 0;
                } else if (state->enterMode) {
                    ((int (*)(int))state->enterMode)((int)state);
                }
            }
        }
    }
    return startedHeld;
}

/* WHAT IT DOES: Writes a title and a text to the log and shows them in a message box when the
 *      game runs in a window.
 * HOW: Nothing is shown on the full screen or when the log is off.
 * Entry: the graphics record, the text, the title and the kind of the box.
 * Exit: the button that was pressed; 1 when no box was shown and 2 without a graphics record. */
/* @implements 0x00676349 ff7 ShowGraphicsMessage */
int ShowGraphicsMessage(GraphicsState *state, char *message, char *title, int boxKind)
{
    int text[50];
    int answer;

    answer = 2;
    if (state) {
        sprintf((int)text, (int)messageTitleFormat, (int)title);
        LogText((char *)text);
        sprintf((int)text, (int)messageTextFormat, (int)message);
        LogText((char *)text);
        if (state->fullScreen) {
            answer = 1;
        } else if (state->logEnabled) {
            answer = MessageBoxA(state->window, (int)message, (int)title, boxKind);
        } else {
            answer = 1;
        }
    }
    return answer;
}

/* WHAT IT DOES: Makes a graphics record with the default settings from given options for the
 *      log.
 * HOW: 640 by 480 pixels with 16 bits on the full screen, two surfaces, the first display
 *      device, a 3D device that works in software with the RGB colour model, a depth buffer and
 *      stacks of 32 matrices. The window and its class are called DEFAULT.
 * Entry: the options for the log.
 * Exit: the record, or 0 without memory. */
/* @implements 0x006763FE ff7 NewGraphicsStateWithLog */
GraphicsState *NewGraphicsStateWithLog(LogOptions *options)
{
    GraphicsState *state;

    state = NewGraphicsState(options);
    if (state) {
        state->screenWidth = 640;
        state->screenHeight = 480;
        state->viewportX = 0;
        state->viewportY = 0;
        state->viewportWidth = 640;
        state->viewportHeight = 480;
        state->viewportRight = state->viewportX + state->viewportWidth + (-1);
        state->viewportBottom = state->viewportY + state->viewportHeight + (-1);
        state->screenBits = 16;
        state->fullScreen = 1;
        state->usePrimaryDevice = 1;
        state->useSystemMemory = 0;
        state->surfaceCount = 2;
        state->driverKind = 0;
        state->use3dDevice = 1;
        state->useSoftware3d = 1;
        state->useZBuffer = 1;
        state->useRgbColourModel = 1;
        state->matrixStackDepth = 32;
        state->windowTitle = (int)"DEFAULT";
        state->windowClassName = (int)"DEFAULT CLASS";
        state->endProgram = (int)RequestProgramEnd;
        state->flipOn = 1;
    }
    return state;
}

/* WHAT IT DOES: Makes a graphics record with the default settings.
 * HOW: Fills the options for the log with their defaults and makes the record with them.
 * Entry: nothing.
 * Exit: the record, or 0 without memory. */
/* @implements 0x00676571 ff7 NewDefaultGraphicsState */
GraphicsState *NewDefaultGraphicsState(void)
{
    int options[2];

    InitLogOptions((LogOptions *)options);
    return NewGraphicsStateWithLog((LogOptions *)options);
}

/* WHAT IT DOES: Measures how many frames are shown in a second.
 * HOW: The clock is read, and when a second has passed since the last reading the number of
 *      counted frames becomes the frame rate, the counter starts again at 0 and the reading is
 *      taken anew. The time over the second is worked out and not used.
 * Entry: the graphics record.
 * Exit: the counter, the frame rate and the reading are renewed when the second is over. */
/* @implements 0x00676593 ff7 UpdateFrameRate */
void UpdateFrameRate(GraphicsState *state)
{
    int nowTime[2];
    double excess;
    int elapsed[2];
    double ticks;

    ReadClockCounter((int)nowTime);
    SubtractClockTime((int)nowTime, (int)state + 80, (int)elapsed);
    ticks = ClockTimeToDouble((ClockReading *)elapsed);
    if (ticks >= state->clockFrequency) {
        excess = ticks - state->clockFrequency;
        *(double *)((char *)state + 72) = *(double *)((char *)state + 64);
        *(double *)((char *)state + 64) = 0.0;
        ReadClockCounter((int)state + 80);
    }
}

/* WHAT IT DOES: Restores the surfaces of the screen when they were lost.
 * HOW: With the Direct3D driver each of the front surface, the drawn surface and the depth
 *      buffer that reports itself lost (0x887601C2) is restored. The result of the depth buffer
 *      is read the wrong way round: when it is restored well the function reports a failure.
 * Entry: the graphics record.
 * Exit: 1 when all went well, 0 when a surface could not be restored. */
/* @implements 0x0067661D ff7 RestoreLostSurfaces */
int RestoreLostSurfaces(GraphicsState *state)
{
    int failed;

    failed = 0;
    if (!state->driverKind) {
        if (state->frontSurface && ((Com24_0 *)state->frontSurface)->m24() == -0x7789fe3e) {
            failed |= !CheckDirectXResult(((Com27_0 *)state->frontSurface)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 618);
        }
        if (state->backSurface && ((Com24_0 *)state->backSurface)->m24() == -0x7789fe3e) {
            failed |= !CheckDirectXResult(((Com27_0 *)state->backSurface)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 626);
        }
        if (state->zBufferSurface && ((Com24_0 *)state->zBufferSurface)->m24() == -0x7789fe3e) {
            failed |= CheckDirectXResult(((Com27_0 *)state->zBufferSurface)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 635);
        }
    }
    return !failed;
}

/* WHAT IT DOES: Shows the finished picture by a flip, or by a copy when the game runs in a
 *      window.
 * HOW: On the full screen the flip is tried again as long as the last one is still being drawn
 *      (0x8876021C). A lost surface (0x887601C2) is restored, but this picture is then not
 *      shown. In a window both surfaces are restored when they are lost, then the drawn picture
 *      is copied to the place of the window. The frame rate is measured last.
 * Entry: the graphics record.
 * Exit: the picture is shown. */
/* @implements 0x0067675A ff7 FlipDirect3dScreen */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void FlipDirect3dScreen(GraphicsState *state)
{
    int effectsHere;
    int copyFlags;
    int ownUnused[23];
    int thisFailure;
    int sourceLeft;
    int sourceTop;
    int sourceRight;
    int curSourceBottom;
    int toLeft;
    int toTop;
    int theTargetRight;
    int toBottom;
    int result;

    if (state->fullScreen) {
        while (1) {
            result = ((Com11_2 *)state->frontSurface)->m11(0, 1);
            if (!result) {
                break;
            }
            if (result == -0x7789fe3e && (result = ((Com27_0 *)state->frontSurface)->m27()) != 0) {
                break;
            }
            if (result != -0x7789fde4) {
                break;
            }
        }
    } else if (state->frontSurface && state->backSurface) {
        sourceLeft = 0;
        sourceTop = 0;
        sourceRight = state->windowWidth;
        curSourceBottom = state->windowHeight;
        toLeft = state->windowX;
        toTop = state->windowY;
        theTargetRight = state->windowX + state->windowWidth;
        toBottom = state->windowY + state->windowHeight;
        thisFailure = 0;
        if (((Com24_0 *)state->frontSurface)->m24() == -0x7789fe3e) {
            thisFailure |= !CheckDirectXResult(((Com27_0 *)state->frontSurface)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 700);
        }
        if (((Com24_0 *)state->backSurface)->m24() == -0x7789fe3e) {
            thisFailure |= !CheckDirectXResult(((Com27_0 *)state->backSurface)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 704);
        }
        if (!thisFailure) {
            memset(&effectsHere, 0, 100);
            effectsHere = 100;
            copyFlags = 8;
            CheckDirectXResult(((Com5_5 *)state->frontSurface)->m5((int)&toLeft, (int)state->backSurface, (int)&sourceLeft, 0x1000000, (int)&effectsHere), "C:\\lib\\src\\graphics\\directx.cpp", 724);
        }
    }
    UpdateFrameRate(state);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a line for the log from a lead and a text.
 * HOW: Writes the two one after the other and ends the line.
 * Entry: the lead, the text and the place for the line.
 * Exit: the line is written. */
/* @implements 0x00676965 ff7 FormatDeviceLine */
void FormatDeviceLine(int lead, s8 *text, int line)
{
    sprintf(line, (int)deviceLineFormat, lead, (int)text);
}

/* WHAT IT DOES: Allocates an empty entry for the list of the display devices.
 * HOW: Takes 32 cleared bytes.
 * Entry: nothing.
 * Exit: the entry, or 0 without memory. */
/* @implements 0x00676983 ff7 NewDisplayDeviceEntry */
void *NewDisplayDeviceEntry(void)
{
    void *entry;

    entry = AllocateClearedMemory(1, 32, "C:\\lib\\src\\graphics\\directx.cpp", 752);
    return entry;
}

/* WHAT IT DOES: Frees an entry of the list of the display devices.
 * HOW: Frees the description, the name and the entry itself.
 * Entry: the entry; it may be 0.
 * Exit: nothing. */
/* @implements 0x006769A7 ff7 FreeDisplayDeviceEntry */
void FreeDisplayDeviceEntry(DisplayDeviceEntry *entry)
{
    if (entry) {
        FreeMemory(entry->description, "C:\\lib\\src\\graphics\\directx.cpp", 761);
        FreeMemory(entry->driverName, "C:\\lib\\src\\graphics\\directx.cpp", 762);
        FreeMemory((int)entry, "C:\\lib\\src\\graphics\\directx.cpp", 763);
    }
}

/* WHAT IT DOES: Puts a display device in the list of the graphics record.
 * HOW: Makes the list when it is not there yet, then adds the entry at its start.
 * Entry: the entry, which may be 0, and the graphics record.
 * Exit: the entry is the first of the list. */
/* @implements 0x006769FA ff7 AddDisplayDevice */
void AddDisplayDevice(void *entry, GraphicsState *state)
{
    if (entry) {
        if (!state->displayDevices) {
            state->displayDevices = MakeLinkedList((int)FreeDisplayDeviceEntry);
        }
        AddListItemFirst((int)entry, state->displayDevices);
    }
}

/* WHAT IT DOES: Is the callback that DirectDraw calls for each display device.
 * HOW: The first device has no number and is passed over. For the others the name and the
 *      description are logged, and an entry with copies of the 16-byte number and both texts
 *      goes in the list.
 * Entry: the number of the device or 0, its description, its name and the graphics record.
 * Exit: always 1, to go on with the next device. */
/* @implements 0x00676A34 ff7 NoteDisplayDevice */
int __stdcall NoteDisplayDevice(int deviceId, s8 *description, s8 *driverName, GraphicsState *context)
{
    void *entry;
    GraphicsState *graphics;
    int goOn;
    int line[50];

    goOn = 1;
    if (deviceId) {
        FormatDeviceLine((int)displayNameLead, driverName, (int)line);
        LogText((char *)line);
        FormatDeviceLine((int)displayDescriptionLead, description, (int)line);
        LogText((char *)line);
        graphics = UnpackCallbackContext(context);
        if (graphics) {
            entry = NewDisplayDeviceEntry();
            if (entry) {
                *(Block16 *)entry = *(Block16 *)deviceId;
                *(int *)((char *)entry + 16) = (int)DuplicateString(driverName);
                *(int *)((char *)entry + 20) = (int)DuplicateString(description);
                AddDisplayDevice(entry, graphics);
            }
        }
    }
    return goOn;
}

/* WHAT IT DOES: Is the callback that DirectDraw calls for each display mode.
 * HOW: A mode that tells its size, line length and pixel format is logged and counted. When it
 *      has the size and the depth of the graphics record and RGB pixels it is also counted as a
 *      match.
 * Entry: the description of the mode and the graphics record.
 * Exit: always 1, to go on with the next mode. */
/* @implements 0x00676B39 ff7 CountDisplayMode */
int __stdcall CountDisplayMode(DisplayModeInfo *mode, GraphicsState *context)
{
    GraphicsState *graphics;
    int myLine[50];
    int neededFlags;
    int goOn;

    goOn = 1;
    neededFlags = 0x100e;
    if (((mode->fieldFlags | 1) & neededFlags) == neededFlags) {
        sprintf((int)myLine, (int)"DD MODE: W %d H %d P %d RGB %d BPP %d \n", mode->width, mode->height, mode->pitch, mode->pixelFlags & 0x40 ? 1 : 0, mode->bitsPerPixel);
        LogText((char *)myLine);
        graphics = UnpackCallbackContext(context);
        if (graphics) {
            graphics->displayModeCount++;
            if (mode->width == graphics->screenWidth && (mode->height == graphics->screenHeight && (mode->pixelFlags & 0x40 && mode->bitsPerPixel == graphics->screenBits))) {
                graphics->matchingModeCount++;
                LogText("DISPLAY MODE MATCH \n");
            }
        }
    }
    return goOn;
}

/* WHAT IT DOES: Allocates an empty entry for the list of the Direct3D devices.
 * HOW: Takes 32 cleared bytes.
 * Entry: nothing.
 * Exit: the entry, or 0 without memory. */
/* @implements 0x00676C5C ff7 NewDirect3dDeviceEntry */
void *NewDirect3dDeviceEntry(void)
{
    void *entry;

    entry = AllocateClearedMemory(1, 32, "C:\\lib\\src\\graphics\\directx.cpp", 872);
    return entry;
}

/* WHAT IT DOES: Frees an entry of the list of the Direct3D devices.
 * HOW: Frees the name, the description, the two sets of abilities and the entry itself.
 * Entry: the entry; it may be 0.
 * Exit: nothing. */
/* @implements 0x00676C80 ff7 FreeDirect3dDeviceEntry */
void FreeDirect3dDeviceEntry(Direct3dDeviceEntry *entry)
{
    if (entry) {
        FreeMemory(entry->deviceName, "C:\\lib\\src\\graphics\\directx.cpp", 881);
        FreeMemory(entry->description, "C:\\lib\\src\\graphics\\directx.cpp", 882);
        FreeMemory(entry->hardwareCaps, "C:\\lib\\src\\graphics\\directx.cpp", 883);
        FreeMemory(entry->emulationCaps, "C:\\lib\\src\\graphics\\directx.cpp", 884);
        FreeMemory((int)entry, "C:\\lib\\src\\graphics\\directx.cpp", 886);
    }
}

/* WHAT IT DOES: Puts a Direct3D device in the list of the graphics record.
 * HOW: Makes the list when it is not there yet, then adds the entry at its start.
 * Entry: the entry, which may be 0, and the graphics record.
 * Exit: the entry is the first of the list. */
/* @implements 0x00676D05 ff7 AddDirect3dDevice */
void AddDirect3dDevice(void *entry, GraphicsState *state)
{
    if (entry) {
        if (!state->direct3dDevices) {
            state->direct3dDevices = MakeLinkedList((int)FreeDirect3dDeviceEntry);
        }
        AddListItemFirst((int)entry, state->direct3dDevices);
    }
}

/* WHAT IT DOES: Is the callback that Direct3D calls for each device.
 * HOW: Logs the name and the description. An entry with copies of the 16-byte number, both
 *      texts and the abilities of the hardware and of the emulation goes in the list; the
 *      abilities begin with their own size.
 * Entry: the number of the device, its description, its name, the abilities of the hardware,
 *        those of the emulation and the graphics record.
 * Exit: always 1, to go on with the next device. */
/* @implements 0x00676D48 ff7 NoteDirect3dDevice */
int __stdcall NoteDirect3dDevice(int deviceId, s8 *description, s8 *deviceName, int *hardwareCaps, int *emulationCaps, GraphicsState *context)
{
    void *entry;
    GraphicsState *graphics;
    int goOn;
    int line[50];

    goOn = 0;
    goOn = 1;
    if (deviceId) {
        FormatDeviceLine((int)direct3dNameLead, deviceName, (int)line);
        LogText((char *)line);
        FormatDeviceLine((int)direct3dDescriptionLead, description, (int)line);
        LogText((char *)line);
        graphics = UnpackCallbackContext(context);
        if (graphics) {
            entry = NewDirect3dDeviceEntry();
            if (entry) {
                *(Block16 *)entry = *(Block16 *)deviceId;
                *(int *)((char *)entry + 16) = (int)DuplicateString(deviceName);
                *(int *)((char *)entry + 20) = (int)DuplicateString(description);
                *(int *)((char *)entry + 24) = (int)DuplicateMemory(*hardwareCaps, (int)hardwareCaps);
                *(int *)((char *)entry + 28) = (int)DuplicateMemory(*emulationCaps, (int)emulationCaps);
                AddDirect3dDevice(entry, graphics);
            }
        }
    }
    return goOn;
}

/* WHAT IT DOES: Tells whether the abilities of a Direct3D device have certain parts filled in.
 * HOW: Tests the flags that say which parts count.
 * Entry: the flags asked for and the abilities.
 * Exit: 1 when at least one of the flags is set, 0 otherwise. */
/* @implements 0x00676E95 ff7 HasDeviceCaps */
int HasDeviceCaps(int wanted, Direct3dCapsHead *caps)
{
    int found;

    found = 0;
    if (caps->partFlags && caps->partFlags & wanted) {
        found = 1;
    }
    return found;
}

/* WHAT IT DOES: Tells whether a Direct3D device works with the colour model that was asked for.
 * HOW: Model 1 is one colour, model 2 is RGB; the graphics record says which one is wanted.
 * Entry: the abilities of the device and the graphics record.
 * Exit: 1 when the model is the wanted one, 0 otherwise. */
/* @implements 0x00676EC4 ff7 HasWantedColourModel */
int HasWantedColourModel(Direct3dCapsHead *caps, GraphicsState *state)
{
    int fits;

    fits = 0;
    if (HasDeviceCaps(1, caps)) {
        switch (caps->colourModel) {
        case 1:
            if (!state->useRgbColourModel) {
                fits = 1;
            }
            break;
        case 2:
            if (state->useRgbColourModel) {
                fits = 1;
            }
        }
    }
    return fits;
}

/* WHAT IT DOES: Is the callback that looks for the Direct3D device to use.
 * HOW: When a device in software is asked for, one without abilities of hardware and with the
 *      wanted colour model is taken. Otherwise the first device with abilities of hardware is
 *      taken.
 * Entry: the entry of the device and the place for the answer.
 * Exit: 0 to stop, with the entry stored, when it fits; 1 to go on. */
/* @implements 0x00676F29 ff7 PickDirect3dDevice */
int PickDirect3dDevice(Direct3dDeviceCandidate *entry, int *found)
{
    HardwareCapsHead *hardwareCaps;
    Direct3dCapsHead *emulationCaps;
    int myFits;
    int goOn;
    GraphicsState *state;

    goOn = 1;
    myFits = 0;
    state = GetGraphicsState();
    if (state) {
        hardwareCaps = entry->hardwareCaps;
        emulationCaps = (Direct3dCapsHead *)entry->emulationCaps;
        if (state->useSoftware3d) {
            if (!hardwareCaps->partFlags && HasWantedColourModel(emulationCaps, state)) {
                myFits = 1;
            }
        } else if (hardwareCaps->partFlags) {
            myFits = 1;
        }
        if (myFits) {
            *found = (int)entry;
            goOn = 0;
        }
    }
    return goOn;
}

/* WHAT IT DOES: Gives a surface of the screen by its number.
 * HOW: Reads the row of surfaces of the graphics record without looking whether the number is
 *      good.
 * Entry: the number: 0 is the surface that is shown, 1 the one that is drawn to.
 * Exit: the surface, or 0 when there is no graphics record. */
/* @implements 0x00676FBB ff7 GetScreenSurface */
int *GetScreenSurface(int number)
{
    int *found;
    GraphicsState *state;

    found = 0;
    state = GetGraphicsState();
    if (state) {
        found = (int *)*(int *)((char *)state + number * 4 + 124);
    }
    return found;
}

/* WHAT IT DOES: Gives the surface that is drawn to.
 * HOW: The surfaces stand in a row in the graphics record. With more than one of them the
 *      second is taken, the first back surface, otherwise the first.
 * Entry: the graphics record.
 * Exit: the surface. */
/* @implements 0x00676FEA ff7 GetDrawnSurface */
int *GetDrawnSurface(GraphicsState *state)
{
    int number;
    int *surface;

    if (state->surfaceCount > 1) {
        number = 1;
    } else {
        number = 0;
    }
    surface = (int *)*(int *)((char *)state + number * 4 + 124);
    return surface;
}

/* WHAT IT DOES: Asks a surface for a device of the first Direct3D interface that draws to it.
 * HOW: Direct3D 3 makes a device by asking the surface for the interface with the number of the
 *      device.
 * Entry: the surface and the number of the device.
 * Exit: the device, or 0 when it failed; the error is reported. */
/* @implements 0x00677020 ff7 QueryDirect3dDevice */
int *QueryDirect3dDevice(int *surface, int deviceId)
{
    int *device;

    device = 0;
    if (CheckDirectXResult(((Com0_2 *)surface)->m0(deviceId, (int)&device), "C:\\lib\\src\\graphics\\directx.cpp", 0x433)) {
    } else {
        device = 0;
    }
    return device;
}

/* WHAT IT DOES: Makes the device of the first Direct3D interface.
 * HOW: Asks the surface that is drawn to for the chosen device.
 * Entry: the entry of the chosen device, which begins with its number, and the graphics record.
 * Exit: 1 when the device is made, 0 otherwise. */
/* @implements 0x00677065 ff7 CreateDirect3dDevice */
int CreateDirect3dDevice(ChosenDirect3dDevice *chosen, GraphicsState *state)
{
    state->d3dDevice = QueryDirect3dDevice(GetDrawnSurface(state), (int)chosen);
    return state->d3dDevice != 0;
}

/* WHAT IT DOES: Asks the interface of Direct3D 5 for a device.
 * HOW: The device draws to the same surface as the first one.
 * Entry: the number of the device and the graphics record.
 * Exit: the device, or 0 when it failed; the error is reported. */
/* @implements 0x0067709D ff7 OpenDirect3d2Device */
int *OpenDirect3d2Device(int deviceId, GraphicsState *state)
{
    int *device;

    device = 0;
    if (CheckDirectXResult(((Com8_3 *)state->direct3d2)->m8(deviceId, (int)GetDrawnSurface(state), (int)&device), "C:\\lib\\src\\graphics\\directx.cpp", 0x44b)) {
    } else {
        device = 0;
    }
    return device;
}

/* WHAT IT DOES: Makes the device of Direct3D 5.
 * HOW: Opens the chosen device and notes it in the graphics record.
 * Entry: the entry of the chosen device, which begins with its number, and the graphics record.
 * Exit: 1 when the device is made, 0 otherwise. */
/* @implements 0x006770FC ff7 CreateDirect3d2Device */
int CreateDirect3d2Device(ChosenDirect3dDevice *chosen, GraphicsState *state)
{
    state->d3dDevice2 = OpenDirect3d2Device((int)chosen, state);
    return state->d3dDevice2 != 0;
}

/* WHAT IT DOES: Allocates an empty record for a texture format.
 * HOW: Takes 132 cleared bytes.
 * Entry: nothing.
 * Exit: the record, or 0 without memory. */
/* @implements 0x0067712B ff7 NewTextureFormat */
int NewTextureFormat(void)
{
    int format;

    format = (int)AllocateClearedMemory(1, 132, "C:\\lib\\src\\graphics\\directx.cpp", 0x462);
    return format;
}

/* WHAT IT DOES: Frees a texture format.
 * HOW: Frees the copy of the surface description that came from the device, then the record.
 * Entry: the format; it may be 0.
 * Exit: nothing. */
/* @implements 0x00677152 ff7 FreeTextureFormat */
void FreeTextureFormat(FreedTextureFormat *format)
{
    if (format) {
        FreeMemory(format->surfaceDescription, "C:\\lib\\src\\graphics\\directx.cpp", 0x46b);
        FreeMemory((int)format, "C:\\lib\\src\\graphics\\directx.cpp", 0x46c);
    }
}

/* WHAT IT DOES: Compares two texture formats for the order of their list.
 * HOW: Fewer bits per pixel come first; with the same number, fewer bits of alpha come first.
 * Entry: the two formats.
 * Exit: -1, 0 or 1 when the first one comes before, is equal to or comes after the second. */
/* @implements 0x0067718F ff7 CompareTextureFormats */
int CompareTextureFormats(FirstComparedFormat *firstFormat, SecondComparedFormat *secondFormat)
{
    int order;

    order = 0;
    if (firstFormat->bitsPerPixel == secondFormat->bitsPerPixel) {
        if (firstFormat->alphaBits == secondFormat->alphaBits) {
            order = 0;
        } else if (firstFormat->alphaBits < secondFormat->alphaBits) {
            order = -1;
        } else {
            order = 1;
        }
    } else if (firstFormat->bitsPerPixel < secondFormat->bitsPerPixel) {
        order = -1;
    } else {
        order = 1;
    }
    return order;
}

/* WHAT IT DOES: Puts a texture format in the list of the formats of the device.
 * HOW: Makes the list when it is not there yet, then puts the format in its place by bits per
 *      pixel and bits of alpha.
 * Entry: the format and the graphics record.
 * Exit: the list holds the format. */
/* @implements 0x00677204 ff7 AddTextureFormat */
void AddTextureFormat(TextureImage *format, GraphicsState *state)
{
    if (!state->textureFormats) {
        state->textureFormats = (TextureImage *)MakeLinkedList((int)FreeTextureFormat);
    }
    InsertListItemSorted((int)CompareTextureFormats, (int)format, state->textureFormats);
}

/* WHAT IT DOES: Is the callback that Direct3D calls for each texture format of the device.
 * HOW: Copies the description of the surface, works out the masks and bit counts of its pixels
 *      and adds the format to the list.
 * Entry: the description of a surface with the format, and the graphics record.
 * Exit: always 1, to go on with the next format. */
/* @implements 0x00677246 ff7 NoteTextureFormat */
int __stdcall NoteTextureFormat(int *surfaceDescription, GraphicsState *context)
{
    TextureImage *newFormat;
    TextureImage *format;
    GraphicsState *state;

    if (context) {
        state = UnpackCallbackContext(context);
        if (state) {
            newFormat = (TextureImage *)NewTextureFormat();
            format = newFormat;
            if (format) {
                format->surfaceDescription = DuplicateMemory(*surfaceDescription, (int)surfaceDescription);
                ReadPixelFormat((TextureOrDeviceCaps *)((int)surfaceDescription + 72), format);
                AddTextureFormat(format, state);
            }
            format = 0;
        }
    }
    return 1;
}

/* WHAT IT DOES: Writes a texture format to the log.
 * HOW: Prints whether it has a palette, its bits per pixel and the bits of red, green, blue and
 *      alpha.
 * Entry: the format; it may be 0.
 * Exit: always 1, to go on with the next format of the list. */
/* @implements 0x006772CB ff7 LogTextureFormat */
int LogTextureFormat(LoggedTextureFormat *format)
{
    int text[50];
    int answer;

    answer = 1;
    if (format) {
        sprintf((int)text, (int)"  PALETTE %d BITS %d RGBA %d:%d:%d:%d \n", format->hasPalette, format->bitsPerPixel, format->redBits, format->greenBits, format->blueBits, format->alphaBits);
        LogText((char *)text);
    }
    return answer;
}

/* WHAT IT DOES: Tells whether a device can make a depth buffer of a number of bits.
 * HOW: The mask has bit 0x100 for 32 bits, 0x200 for 24, 0x400 for 16 and 0x800 for 8.
 * Entry: the number of bits and the mask of the depths that the device supports.
 * Exit: 1 when the depth is supported, 0 otherwise. */
/* @implements 0x00677335 ff7 IsZBufferDepthSupported */
int IsZBufferDepthSupported(int depthBits, int depthMask)
{
    int supported;

    supported = 0;
    switch (depthBits) {
    case 8:
        if (depthMask & 0x800) {
            supported = 1;
        }
        break;
    case 16:
        if (depthMask & 0x400) {
            supported = 1;
        }
        break;
    case 24:
        if (depthMask & 0x200) {
            supported = 1;
        }
        break;
    case 32:
        if (depthMask & 0x100) {
            supported = 1;
        }
    }
    return supported;
}

/* WHAT IT DOES: Picks the depth for a depth buffer from the depths that a device supports.
 * HOW: The depths of a table are tried in their order: 16, 32, 8 and 24. The 0 at the end of
 *      the table stops the search.
 * Entry: the mask of the supported depths.
 * Exit: the first depth that fits, or 0 when none does. */
/* @implements 0x006773F2 ff7 FindZBufferDepth */
int FindZBufferDepth(int depthMask)
{
    int index;
    u32 depthBits;

    index = 0;
    do {
        depthBits = zBufferDepths[index];
        if (IsZBufferDepthSupported(depthBits, depthMask)) {
            break;
        }
        index++;
    } while (depthBits > 0);
    return depthBits;
}

/* WHAT IT DOES: Clears a record for the abilities of a Direct3D device.
 * HOW: Sets the sizes that Direct3D wants to find: 204 for the record, 56 for lines and for
 *      triangles, 8 for the transformation and 16 for the light.
 * Entry: the record.
 * Exit: the record is ready to be filled by the device. */
/* @implements 0x00677438 ff7 ClearDeviceCaps */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ClearDeviceCaps(TextureOrDeviceCaps *caps)
{
    memset(caps, 0, 204);
    caps->sizeOrSurface = 204;
    caps->triangleCapsSize = 56;
    caps->lineCapsSize = 56;
    caps->redMaskOrSize = 8;
    caps->alphaMaskOrSize = 16;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Clears a description of a surface.
 * HOW: Sets the sizes that DirectDraw wants to find: 108 for the description and 32 for the
 *      pixel format in it.
 * Entry: the description.
 * Exit: the description is empty and may be used. */
/* @implements 0x0067747C ff7 ClearSurfaceDescription */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ClearSurfaceDescription(TextureOrDeviceCaps *description)
{
    memset(description, 0, 108);
    description->sizeOrSurface = 108;
    description->pixelFormatSize = 32;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the Direct3D driver.
 * HOW: Has nothing to do: the devices are opened with the graphics. It is there for the
 *      driver's table.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x006774A2 ff7 StartDirect3dDriver */
int StartDirect3dDriver(void)
{
    return 1;
}

/* WHAT IT DOES: Ends the Direct3D driver.
 * HOW: Is empty; it is there for the driver's table.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006774AC ff7 EndDirect3dDriver */
void EndDirect3dDriver(void)
{
}

/* WHAT IT DOES: Makes the lists, stacks, pools and state blocks that drawing needs.
 * HOW: In order: the list of the layer, the state blocks, the polygon sets that start the
 *      passes, two records of drawing times, the registry of texture files, two stacks of
 *      matrices, the camera matrix, the list sorted by depth (2048 entries in 512 rows), the
 *      pool of drawing instances, the common sprite kit, a stack of 20 PSX matrices, the clock
 *      reading for the frame rate and the list of waiting drawings. What cannot be made is not
 *      noticed.
 * Entry: the graphics record; it may be 0.
 * Exit: 1, or 0 without a graphics record. */
/* @implements 0x006774B1 ff7 MakeGraphicsPools */
int MakeGraphicsPools(GraphicsState *state)
{
    int index;
    int columnScale;
    int sortRows;
    int myEntryCount;
    int matrixIndexValue;
    PointerStack *stack;
    int done;

    done = 0;
    if (state) {
        state->layer = (TextureImage *)MakeLinkedList((int)LayerItemCallback);
        state->featureStates = CreateFeatureStates(state);
        CreateBlendStates(state);
        CreatePassStartSets(state);
        state->drawStats = NewDrawStats();
        state->clearedDrawStats = (int)NewDrawStats();
        ClearMemory(252, state->clearedDrawStats);
        state->textureFiles = MakeObjectRegistry((void *)ReleaseFileEntry);
        LogText("MATRIX INITIALIZE \n");
        if (state->matrixStackDepth > 0) {
            stack = MakePointerStack(state->matrixStackDepth);
            if (stack) {
                state->matrixStack = stack;
                for (matrixIndexValue = 0; matrixIndexValue < stack->capacity; matrixIndexValue++) {
                    stack->items[matrixIndexValue] = (int)NewMatrix();
                }
            }
            stack = MakePointerStack(state->matrixStackDepth);
            if (stack) {
                state->spareMatrixStack = stack;
                for (matrixIndexValue = 0; matrixIndexValue < stack->capacity; matrixIndexValue++) {
                    stack->items[matrixIndexValue] = (int)NewMatrix();
                }
            }
        }
        state->cameraMatrix = NewMatrix();
        myEntryCount = 0x800;
        columnScale = 0x10000;
        sortRows = 512;
        state->depthSortList = NewDepthSortList(myEntryCount, columnScale, sortRows);
        state->instancePool = (int)NewInstancePool(512);
        state->spriteKit = (int)NewSpriteKit(50, 256, 50, 256, state);
        state->psxMatrixStack = MakePointerStack(20);
        if (state->psxMatrixStack) {
            for (index = 0; index < state->psxMatrixStack->capacity; index++) {
                state->psxMatrixStack->items[index] = (int)AllocateClearedMemory(1, 30, "C:\\lib\\src\\graphics\\directx.cpp", 0x590);
                if (state->psxMatrixStack->items[index]) {
                    PsxSetIdentityMatrix((PsxTurnMatrix *)state->psxMatrixStack->items[index]);
                }
            }
        }
        ReadClockCounter((int)state + 80);
        state->deferredDrawings = (DeferredList *)NewDeferredList(100);
        done = 1;
    }
    return done;
}

/* WHAT IT DOES: Opens the graphics: display mode, surfaces, device, viewport and tables. The
 *      steps are written to the log.
 * HOW: The kind of the driver picks its table: 0 is Direct3D, 1 the software renderer, 2 is
 *      made by the start routine of a DLL. The parts that the driver needs say what follows.
 *      Part 1: the display devices are listed and one is opened, the abilities of the hardware
 *      and of the emulation are copied to the graphics record, the display mode is set for the
 *      full screen, and the front surface with one or two back surfaces is made. In a window
 *      the back surfaces are made one by one, with a clipper. Part 2: a Direct3D device is
 *      chosen from the list, a depth buffer is made when it is asked for, the texture formats
 *      are listed and the two viewports are set up. At the end the surface is locked and
 *      unlocked once as a test, the three colour tables are filled, the driver is started and
 *      the screen is cleared twice. Each empty if (0) is a test the compiler left out: no code
 *      of it is left, only a gap in the order the registers are used.
 * Entry: the graphics record with the window, the size, the depth and the options filled in; it
 *        may be 0.
 * Exit: 0 when an early step failed that cannot be passed over. Otherwise what making the lists
 *        and pools answers, which is always 1; the graphics record tells whether the devices
 *        were set up. */
/* @implements 0x00677761 ff7 OpenGraphics */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int OpenGraphics(GraphicsState *state)
{
    int theClearBlue;
    int ownClearGreen;
    int theClearRed;
    int thisClearAlpha;
    DriverTable *driverTable;
    int secondViewport[11];
    int viewportDataRoom[11];
    int hardwareCapsNow[51];
    int emulationCaps[51];
    int depthSurface[6];
    int ownDepthBits;
    int notUsed[20];
    int thisDepthLine[50];
    int zDescription;
    int zFieldFlags;
    int thisZHeight;
    int oneZWidth;
    int curUnusedBuffer[2];
    int myZBits;
    int thisUnusedStore[19];
    int zSurfaceCapsValue;
    int theMemoryKind;
    int wantedFits;
    int drawnIndexLocal;
    int *ownDrawn;
    int curDepthMask;
    ChosenDirect3dDevice *chosenNow;
    ChosenDirect3dDevice *theFoundDevice;
    int backSurfaceNow;
    int backFieldFlags;
    int backRowsHere;
    int backWidth;
    int unused_space[22];
    int curBackSurfaceCaps;
    int surfaceIndexHeld;
    int backAbilitiesKept;
    int myFrontAbilities;
    int curVideoMemory;
    int frontDescriptionHere;
    int frontFlagsVal;
    int curFrontHeight;
    int frontWidthNow;
    int oneNotUsed;
    int backCountNow;
    int unusedStore[20];
    int thisFrontSurfaceCaps;
    int theAttachedCaps;
    int memory_free_here;
    int thisTotalMemory;
    int memoryCapsUsed;
    int hardwareReport;
    int myDriverCapsFlags;
    int spare[89];
    int *secondInterface;
    int emulatedCapsKept[91];
    int *draw;
    int *myPrimaryDraw;
    int startRoutine;
    int curDeviceId;
    int ready;
    int line[50];

    LogText("INITIALIZE DD/D3D START \n");
    ready = 0;
    if (state) {
        switch (state->driverKind) {
        case 0:
            state->driverTable = (int)CreateDirect3dDriver(state);
            state->driverParts = 3;
            break;
        case 1:
            state->driverTable = (int)CreateSoftwareDriver((int)state);
            state->driverParts = 1;
            state->use3dDevice = 0;
            break;
        case 2:
            startRoutine = state->driverStartRoutine;
            if (startRoutine) {
                state->driverTable = ((int (*)(int))startRoutine)((int)state);
                ready = 1;
            }
            break;
        default:
            return 0;
        }
        if (state->driverTable) {
        } else {
            return 0;
        }
        if (!state->usePrimaryDevice) {
            state->fullScreen = 1;
        }
        if (state->driverParts & 1) {
            curDeviceId = 0;
            if (CheckDirectXResult(DirectDrawEnumerateA((int)NoteDisplayDevice, (int)PackCallbackContext(state)), "C:\\lib\\src\\graphics\\directx.cpp", 0x5ec) && !state->usePrimaryDevice) {
                if (state->displayDevices && *(int *)((char *)state->displayDevices + 8) > 0) {
                    curDeviceId = *(int *)(*(int *)((char *)state->displayDevices + 12) + 4);
                } else {
                    state->usePrimaryDevice = 1;
                }
            }
            if (!state->usePrimaryDevice && (state->fullScreen && CheckDirectXResult(DirectDrawCreate(0, (int)state + 584, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x605))) {
                myPrimaryDraw = state->primaryDirectDraw;
                ClearSurfaceDescription((TextureOrDeviceCaps *)((int)state + 592));
                if (CheckDirectXResult(((Com12_1 *)myPrimaryDraw)->m12((int)state + 592), "C:\\lib\\src\\graphics\\directx.cpp", 0x60d)) {
                    state->primaryModeNoted = 1;
                }
                if (CheckDirectXResult(((Com20_2 *)myPrimaryDraw)->m20(state->window, 8), "C:\\lib\\src\\graphics\\directx.cpp", 0x612)) {
                    CheckDirectXResult(((Com21_3 *)myPrimaryDraw)->m21(state->screenWidth, state->screenHeight, state->screenBits), "C:\\lib\\src\\graphics\\directx.cpp", 0x614);
                }
            }
            if (CheckDirectXResult(DirectDrawCreate(curDeviceId, (int)state + 116, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x61d)) {
                draw = state->directDraw;
                if (state->fullScreen) {
                    ClearSurfaceDescription((TextureOrDeviceCaps *)((int)state + 476));
                    if (CheckDirectXResult(((Com12_1 *)draw)->m12((int)state + 476), "C:\\lib\\src\\graphics\\directx.cpp", 0x62a)) {
                        state->desktopModeNoted = 1;
                    }
                }
                memset(&hardwareReport, 0, 364);
                memset(emulatedCapsKept, 0, 364);
                hardwareReport = 364;
                emulatedCapsKept[0] = 364;
                if (CheckDirectXResult(((Com11_2 *)state->directDraw)->m11((int)&hardwareReport, (int)emulatedCapsKept), "C:\\lib\\src\\graphics\\directx.cpp", 0x637)) {
                    *(Block364 *)((char *)state + 0x4bc) = *(Block364 *)&hardwareReport;
                    *(Block364 *)((char *)state + 0x628) = *(Block364 *)emulatedCapsKept;
                    if (state->logCaps) {
                        LogText("HAL \n");
                        LogDriverCaps((DirectDrawCaps *)&hardwareReport);
                        LogText("HEL \n");
                        LogDriverCaps((DirectDrawCaps *)emulatedCapsKept);
                    }
                }
                secondInterface = 0;
                if (CheckDirectXResult(((Com0_2 *)draw)->m0((int)directDraw2InterfaceId, (int)state + 120), "C:\\lib\\src\\graphics\\directx.cpp", 0x648)) {
                    secondInterface = state->directDraw2;
                    LogText("DIRECT DRAW 2 \n");
                }
                if (secondInterface && !(myDriverCapsFlags & 0x2000000)) {
                    memoryCapsUsed = 64;
                    if (CheckDirectXResult(((Com23_3 *)secondInterface)->m23((int)&memoryCapsUsed, (int)&thisTotalMemory, (int)&memory_free_here), "C:\\lib\\src\\graphics\\directx.cpp", 0x656)) {
                        sprintf((int)line, (int)"TOTAL %d FREE %d \n", thisTotalMemory, memory_free_here);
                        LogText((char *)line);
                    }
                }
                CheckDirectXResult(((Com8_4 *)draw)->m8(0, 0, (int)PackCallbackContext(state), (int)CountDisplayMode), "C:\\lib\\src\\graphics\\directx.cpp", 0x664);
                if (CheckDirectXResult(((Com0_2 *)draw)->m0((int)direct3dInterfaceId, (int)state + 704), "C:\\lib\\src\\graphics\\directx.cpp", 0x670)) {
                    CheckDirectXResult(((Com4_2 *)state->direct3d)->m4((int)NoteDirect3dDevice, (int)PackCallbackContext(state)), "C:\\lib\\src\\graphics\\directx.cpp", 0x672);
                }
                if (0) {
                    /* left out by the compiler */
                }
                if (0) {
                    /* left out by the compiler */
                }
                if (state->fullScreen) {
                    if (state->matchingModeCount <= 0) {
                        LogText("NO REQUESTED DISPLAY MODES SUPPORTED \n");
                    }
                    if (CheckDirectXResult(((Com20_2 *)draw)->m20(state->window, 17), "C:\\lib\\src\\graphics\\directx.cpp", 0x68b)) {
                        LogText("EXCLUSIVE MODE \n");
                        if (CheckDirectXResult(((Com21_3 *)draw)->m21(state->screenWidth, state->screenHeight, state->screenBits), "C:\\lib\\src\\graphics\\directx.cpp", 0x69a)) {
                        } else {
                            return 0;
                        }
                    }
                } else {
                    CheckDirectXResult(((Com20_2 *)draw)->m20(state->window, 8), "C:\\lib\\src\\graphics\\directx.cpp", 0x6a9);
                }
                if (myDriverCapsFlags & 0x2000000) {
                    LogText("DIRECT DRAW: NO HARDWARE \n");
                    state->useSystemMemory = 1;
                }
                memset(&theAttachedCaps, 0, 4);
                ClearSurfaceDescription((TextureOrDeviceCaps *)&frontDescriptionHere);
                frontFlagsVal = 1;
                if (state->surfaceCount <= 0) {
                    state->surfaceCount = 1;
                }
                if (state->surfaceCount > 3) {
                    state->surfaceCount = 3;
                }
                frontWidthNow = state->screenWidth;
                curFrontHeight = state->screenHeight;
                if (state->fullScreen) {
                    if (state->surfaceCount > 1) {
                        frontFlagsVal |= 0x20;
                        thisFrontSurfaceCaps |= 0x18;
                    }
                } else {
                    thisFrontSurfaceCaps |= 0x20;
                }
                thisFrontSurfaceCaps |= 0x200;
                if (0) {
                    curVideoMemory = 0;
                    if (state->driverSurfaceCaps & 0x4000) {
                        curVideoMemory = 1;
                    }
                    if (state->useSystemMemory) {
                        thisFrontSurfaceCaps |= 0x800;
                    } else if (curVideoMemory) {
                        thisFrontSurfaceCaps |= 0x4000;
                    } else {
                        thisFrontSurfaceCaps |= 0x800;
                    }
                } else if (state->useSystemMemory) {
                    thisFrontSurfaceCaps |= 0x800;
                } else {
                    thisFrontSurfaceCaps |= 0x4000;
                }
                if (state->use3dDevice) {
                    thisFrontSurfaceCaps |= 0x2000;
                }
                backCountNow = state->surfaceCount - 1;
                if (CheckDirectXResult(((Com6_3 *)draw)->m6((int)&frontDescriptionHere, (int)state + 124, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x70b)) {
                    if (state->logCaps) {
                        LogText("DD FRONT SURFACE \n");
                        ((Com14_1 *)state->frontSurface)->m14((int)&myFrontAbilities);
                        LogSurfaceCaps(&myFrontAbilities);
                    }
                    ClearSurfaceDescription((TextureOrDeviceCaps *)((int)state + 136));
                    CheckDirectXResult(((Com22_1 *)state->frontSurface)->m22((int)state + 136), "C:\\lib\\src\\graphics\\directx.cpp", 0x71c);
                    if (state->fullScreen) {
                        for (surfaceIndexHeld = 1; surfaceIndexHeld < state->surfaceCount; surfaceIndexHeld++) {
                            theAttachedCaps = 4;
                            if (CheckDirectXResult(((Com12_2 *)state->frontSurface)->m12((int)&theAttachedCaps, surfaceIndexHeld * 4 + (int)state + 124), "C:\\lib\\src\\graphics\\directx.cpp", 0x728)) {
                                if (state->logCaps) {
                                    LogText("DD BACK SURFACE \n");
                                    ((Com14_1 *)*(int *)((char *)state + surfaceIndexHeld * 4 + 124))->m14((int)&backAbilitiesKept);
                                    LogSurfaceCaps(&backAbilitiesKept);
                                }
                                SetSurfaceColourKey(state->surfaceColourKey, (int *)*(int *)((char *)state + surfaceIndexHeld * 4 + 124));
                                ClearSurfaceDescription((TextureOrDeviceCaps *)((int)state + surfaceIndexHeld * 108 + 136));
                                CheckDirectXResult(((Com22_1 *)*(int *)((char *)state + surfaceIndexHeld * 4 + 124))->m22((int)state + surfaceIndexHeld * 108 + 136), "C:\\lib\\src\\graphics\\directx.cpp", 0x73a);
                                ready = 1;
                            } else {
                                ready = 0;
                                break;
                            }
                        }
                    } else {
                        if (CheckDirectXResult(((Com4_3 *)draw)->m4(0, (int)state + 468, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x74c) && CheckDirectXResult(((Com8_2 *)state->windowClipper)->m8(0, state->window), "C:\\lib\\src\\graphics\\directx.cpp", 0x74e)) {
                            CheckDirectXResult(((Com28_1 *)state->frontSurface)->m28((int)state->windowClipper), "C:\\lib\\src\\graphics\\directx.cpp", 0x751);
                        }
                        memset(&theAttachedCaps, 0, 4);
                        ClearSurfaceDescription((TextureOrDeviceCaps *)&backSurfaceNow);
                        backFieldFlags = 7;
                        backWidth = state->screenWidth;
                        backRowsHere = state->screenHeight;
                        curBackSurfaceCaps |= 0x40;
                        if (state->use3dDevice) {
                            curBackSurfaceCaps |= 0x2000;
                        }
                        if (state->windowSurfaceInMemory) {
                            curBackSurfaceCaps |= 0x800;
                        } else {
                            curBackSurfaceCaps |= 0x4000;
                        }
                        for (surfaceIndexHeld = 1; surfaceIndexHeld < state->surfaceCount; surfaceIndexHeld++) {
                            if (CheckDirectXResult(((Com6_3 *)draw)->m6((int)&backSurfaceNow, surfaceIndexHeld * 4 + (int)state + 124, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x775)) {
                                if (CheckDirectXResult(((Com28_1 *)state->frontSurface)->m28((int)state->windowClipper), "C:\\lib\\src\\graphics\\directx.cpp", 0x778)) {
                                    ClearSurfaceDescription((TextureOrDeviceCaps *)((int)state + surfaceIndexHeld * 108 + 136));
                                    CheckDirectXResult(((Com22_1 *)*(int *)((char *)state + surfaceIndexHeld * 4 + 124))->m22((int)state + surfaceIndexHeld * 108 + 136), "C:\\lib\\src\\graphics\\directx.cpp", 0x77b);
                                    SetSurfaceColourKey(state->surfaceColourKey, (int *)*(int *)((char *)state + surfaceIndexHeld * 4 + 124));
                                    ready = 1;
                                } else {
                                    ready = 0;
                                    break;
                                }
                            } else {
                                ready = 0;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (state->driverParts & 2) {
            if (ready && state->use3dDevice) {
                ready = 0;
                theFoundDevice = 0;
                ForEachListItemNested((void *)PickDirect3dDevice, (int)&theFoundDevice, state->direct3dDevices);
                if (theFoundDevice) {
                    ready = 1;
                    chosenNow = theFoundDevice;
                    if (!state->useSoftware3d) {
                        curDepthMask = chosenNow->hardwareCaps->zBufferDepths;
                        if (!curDepthMask) {
                            state->useZBuffer = 0;
                        }
                    }
                    if (state->use3dDevice && state->useZBuffer) {
                        ready = 0;
                        if (state->surfaceCount > 1) {
                            drawnIndexLocal = 1;
                        } else {
                            drawnIndexLocal = 0;
                        }
                        ownDrawn = GetScreenSurface(drawnIndexLocal);
                        if (ownDrawn) {
                            ClearSurfaceDescription((TextureOrDeviceCaps *)&zDescription);
                            zFieldFlags = 71;
                            oneZWidth = state->screenWidth;
                            thisZHeight = state->screenHeight;
                            zSurfaceCapsValue |= 0x20000;
                            if (state->useSoftware3d) {
                                curDepthMask = chosenNow->emulationCaps->zBufferDepths;
                                theMemoryKind = 1;
                            } else {
                                curDepthMask = chosenNow->hardwareCaps->zBufferDepths;
                                theMemoryKind = 0;
                            }
                            wantedFits = 0;
                            if (IsZBufferDepthSupported(state->zBufferBits, curDepthMask)) {
                                wantedFits = 1;
                            }
                            if (wantedFits) {
                                myZBits = state->zBufferBits;
                            } else {
                                myZBits = FindZBufferDepth(curDepthMask);
                            }
                            if (theMemoryKind) {
                                zSurfaceCapsValue |= 0x800;
                            } else {
                                zSurfaceCapsValue |= 0x4000;
                            }
                            if (CheckDirectXResult(((Com6_3 *)state->directDraw)->m6((int)&zDescription, (int)state + 460, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x7ff) && CheckDirectXResult(((Com3_1 *)ownDrawn)->m3((int)state->zBufferSurface), "C:\\lib\\src\\graphics\\directx.cpp", 0x801)) {
                                ClearSurfaceDescription((TextureOrDeviceCaps *)depthSurface);
                                CheckDirectXResult(((Com22_1 *)state->zBufferSurface)->m22((int)depthSurface), "C:\\lib\\src\\graphics\\directx.cpp", 0x80f);
                                sprintf((int)thisDepthLine, (int)"%d-BIT Z BUFFER CREATED IN %s \n", ownDepthBits, memoryKindNames[theMemoryKind]);
                                LogText((char *)thisDepthLine);
                                ready = 1;
                            }
                        }
                    }
                    if (ready && CreateDirect3dDevice(chosenNow, state)) {
                        ClearDeviceCaps((TextureOrDeviceCaps *)hardwareCapsNow);
                        ClearDeviceCaps((TextureOrDeviceCaps *)emulationCaps);
                        if (CheckDirectXResult(((Com4_2 *)state->d3dDevice)->m4((int)hardwareCapsNow, (int)emulationCaps), "C:\\lib\\src\\graphics\\directx.cpp", 0x827)) {
                            *(Block204 *)((char *)state + 804) = *(Block204 *)hardwareCapsNow;
                            *(Block204 *)((char *)state + 0x3f0) = *(Block204 *)emulationCaps;
                            LogText("HAL \n");
                            LogDirect3dCaps(state->logCaps, (TextureOrDeviceCaps *)hardwareCapsNow, (FoundFeatureFlags *)((int)state + 772), (FoundFeatureFlags *)((int)state + 780));
                            LogText("HEL \n");
                            LogDirect3dCaps(state->logCaps, (TextureOrDeviceCaps *)emulationCaps, (FoundFeatureFlags *)((int)state + 788), (FoundFeatureFlags *)((int)state + 796));
                        }
                        ready = 0;
                        if (CheckDirectXResult(((Com14_2 *)state->d3dDevice)->m14((int)NoteTextureFormat, (int)PackCallbackContext(state)), "C:\\lib\\src\\graphics\\directx.cpp", 0x835)) {
                            LogText("TEXTURE FORMATS: \n");
                            ForEachListItem((int)LogTextureFormat, 0, state->textureFormats);
                            state->chosenDevice = chosenNow;
                            ready = 1;
                        }
                    }
                    if (state->useDirect3d2) {
                        if (ready) {
                            LogText("INITIALIZE D3D 2 \n");
                            if (OpenDirect3d2Interface(state)) {
                                ready = 1;
                            } else {
                                ready = 0;
                            }
                        }
                        if (ready) {
                            ready = CreateDirect3d2Device(chosenNow, state);
                        }
                    }
                }
                if (!ready) {
                    return ready;
                }
                LogText("VIEWPORT INITIALIZE \n");
                CreateDirect3dViewport(state);
                FillScreenViewport((GraphicsPaletteOrRect *)viewportDataRoom, state);
                SetViewportData((int)viewportDataRoom, state);
                state->backgroundMaterial = CreateDirect3dMaterial(state);
                LogText("VIEWPORT 2 INITIALIZE \n");
                CreateDirect3dViewport2(state);
                FillScreenViewport2((Viewport2Data *)secondViewport, state);
                SetViewport2Data((int)secondViewport, state);
                if (state->useDirect3d2 && ready) {
                    if (SetDirect3d2Targets(1, 1, GetScreenSurface(1), state->viewport2, state)) {
                        ready = 1;
                    } else {
                        ready = 0;
                    }
                }
            }
            if (ready && state->triangleAlphaCaps & 2) {
                state->deviceFlags |= 1;
            }
        }
        state->graphicsReady = ready;
        if (ready) {
            LogText("LOCK UNLOCK TEST \n");
            if (LockSurface(4)) {
                UnlockSurface(1);
            }
        }
        if (ready) {
            FillColourTables((int *)(state->rendererMemory + 0x9000), (int *)(state->rendererMemory + 0x9410), (int *)(state->rendererMemory + 0x9820), (TextureImage *)((int)state + 0x79c));
            state->redPixels = (int *)(state->rendererMemory + 0x9008);
            state->greenPixels = (int *)(state->rendererMemory + 0x9418);
            state->bluePixels = (int *)(state->rendererMemory + 0x9828);
            driverTable = GetDriverTable(state);
            ((int (*)(int))driverTable->startDriver)((int)state);
        }
        if (ready) {
            theClearRed = 0;
            ownClearGreen = 0;
            theClearBlue = 0;
            thisClearAlpha = 0x3f800000;
            SetViewport(0, 0, state->screenWidth, state->screenHeight, state);
            SetBackgroundColour((int)&theClearBlue, state);
            ClearScreen(state);
            FlipScreen(state);
            ClearScreen(state);
        }
        ready = MakeGraphicsPools(state);
        LogText("INITIALIZE DD/D3D END \n");
    }
    return ready;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the lists, stacks, pools and state blocks that drawing needs.
 * HOW: Frees each of them with its matrices and clears most of the pointers. The layer list
 *      goes last.
 * Entry: the graphics record.
 * Exit: nothing can be drawn any more. */
/* @implements 0x00678CDA ff7 FreeGraphicsPools */
void FreeGraphicsPools(GraphicsState *state)
{
    int matrixIndex;
    PointerStack *stack;
    int psxIndex;

    FreeDeferredList(state->deferredDrawings);
    FreeDepthSortList(state->depthSortList);
    FreeBlendStates(state);
    FreeFeatureStates(state->featureStates, (int)state);
    state->featureStates = 0;
    FreePassStartSets(state);
    FreeDrawStats((DrawStats *)state->clearedDrawStats);
    state->clearedDrawStats = 0;
    FreeDrawStats(state->drawStats);
    state->drawStats = 0;
    if (state->psxMatrixStack) {
        for (psxIndex = 0; psxIndex < state->psxMatrixStack->capacity; psxIndex++) {
            FreeMemory(state->psxMatrixStack->items[psxIndex], "C:\\lib\\src\\graphics\\directx.cpp", 0x902);
        }
        FreePointerStack(state->psxMatrixStack);
    }
    stack = state->spareMatrixStack;
    if (stack) {
        for (matrixIndex = 0; matrixIndex < stack->capacity; matrixIndex++) {
            FreeMatrix(stack->items[matrixIndex]);
        }
        FreePointerStack(stack);
    }
    stack = state->matrixStack;
    if (stack) {
        for (matrixIndex = 0; matrixIndex < stack->capacity; matrixIndex++) {
            FreeMatrix(stack->items[matrixIndex]);
        }
        FreePointerStack(stack);
    }
    FreeMatrix((int)state->cameraMatrix);
    FreeInstancePool(state->instancePool);
    state->instancePool = 0;
    FreeSpriteKit((int *)state->spriteKit);
    state->spriteKit = 0;
    FreeObjectRegistry(state->textureFiles);
    state->textureFiles = 0;
    FreeLinkedListAt((GraphicsState *)((int)state + 744));
}

/* WHAT IT DOES: Closes the graphics and releases everything it holds.
 * HOW: Clears both pictures to black, frees the pools and ends the driver. The viewports, the
 *      material, the devices, the surfaces and the DirectDraw interfaces are released; on the
 *      full screen only the front surface, because the others hang on it. The old display mode
 *      is put back where it was noted. The lists of devices and formats, the DLL of the driver,
 *      its name and its table go last.
 * Entry: the graphics record; it may be 0.
 * Exit: the graphics are marked as not ready. The record itself stays. */
/* @implements 0x00678F0B ff7 CloseGraphics */
void CloseGraphics(GraphicsState *state)
{
    int surfaceIndex;
    DriverTable *driverTable;
    int clearBlue;
    int clearGreen;
    int blackRed;
    int clearAlpha;

    LogText("UNINITIALIZE DD \n");
    if (state) {
        blackRed = 0;
        clearGreen = 0;
        clearBlue = 0;
        clearAlpha = 0x3f800000;
        SetBackgroundColour((int)&clearBlue, state);
        ClearScreen(state);
        FlipScreen(state);
        ClearScreen(state);
        FreeGraphicsPools(state);
        driverTable = GetDriverTable(state);
        ((int (*)(int))driverTable->endDriver)((int)state);
        if (state->usePrimaryDevice && state->fullScreen) {
            ((Com10_0 *)state->directDraw)->m10();
        }
        ReleaseDirect3d2(state);
        ReleaseMaterialAt((int *)((int)state + 724));
        FreeViewport(state);
        if (state->d3dDevice) {
            ((Com2_0 *)state->d3dDevice)->m2();
            state->d3dDevice = 0;
        }
        if (state->direct3d) {
            ((Com2_0 *)state->direct3d)->m2();
            state->direct3d = 0;
        }
        if (state->zBufferSurface) {
            ((Com2_0 *)state->zBufferSurface)->m2();
            state->zBufferSurface = 0;
        }
        if (state->spareSurface) {
            CheckDirectXResult(((Com2_0 *)state->spareSurface)->m2(), "C:\\lib\\src\\graphics\\directx.cpp", 0x990);
            state->spareSurface = 0;
        }
        if (state->fullScreen) {
            if (state->frontSurface) {
                CheckDirectXResult(((Com2_0 *)state->frontSurface)->m2(), "C:\\lib\\src\\graphics\\directx.cpp", 0x9a0);
                state->frontSurface = 0;
            }
        } else {
            for (surfaceIndex = state->surfaceCount - 1; surfaceIndex >= 0; surfaceIndex--) {
                if (*(int *)((char *)state + surfaceIndex * 4 + 124)) {
                    CheckDirectXResult(((Com2_0 *)*(int *)((char *)state + surfaceIndex * 4 + 124))->m2(), "C:\\lib\\src\\graphics\\directx.cpp", 0x9af);
                    *(int *)((char *)state + surfaceIndex * 4 + 124) = 0;
                }
            }
        }
        if (state->directDraw2) {
            CheckDirectXResult(((Com2_0 *)state->directDraw2)->m2(), "C:\\lib\\src\\graphics\\directx.cpp", 0x9be);
            state->directDraw2 = 0;
        }
        if (state->desktopModeNoted) {
            CheckDirectXResult(((Com20_2 *)state->directDraw)->m20(state->window, 8), "C:\\lib\\src\\graphics\\directx.cpp", 0x9cb);
            CheckDirectXResult(((Com19_0 *)state->directDraw)->m19(), "C:\\lib\\src\\graphics\\directx.cpp", 0x9d4);
            state->desktopModeNoted = 0;
        }
        if (state->directDraw) {
            ((Com2_0 *)state->directDraw)->m2();
            state->directDraw = 0;
        }
        if (state->primaryDirectDraw) {
            if (state->primaryModeNoted) {
                CheckDirectXResult(((Com20_2 *)state->primaryDirectDraw)->m20(state->window, 8), "C:\\lib\\src\\graphics\\directx.cpp", 0x9ea);
                CheckDirectXResult(((Com19_0 *)state->primaryDirectDraw)->m19(), "C:\\lib\\src\\graphics\\directx.cpp", 0x9f3);
                state->primaryModeNoted = 0;
            }
            CheckDirectXResult(((Com2_0 *)state->primaryDirectDraw)->m2(), "C:\\lib\\src\\graphics\\directx.cpp", 0xa00);
            state->primaryDirectDraw = 0;
        }
        FreeLinkedListAt((GraphicsState *)((int)state + 104));
        FreeLinkedListAt((GraphicsState *)((int)state + 712));
        FreeLinkedListAt((GraphicsState *)((int)state + 700));
        if (state->driverDllLoaded && state->driverDll) {
            FreeLibrary(state->driverDll);
        }
        FreeMemory((int)state->driverFileName, "C:\\lib\\src\\graphics\\directx.cpp", 0xa1b);
        FreeDriverTable((DriverTable *)state->driverTable);
        state->graphicsReady = 0;
        LogText("END UNINITIALIZE DD \n");
    }
}

/* WHAT IT DOES: Locks a surface of the screen and notes the address and line length of its
 *      pixels.
 * HOW: Number 4 means the drawn surface with one thing more: its pixel format is worked out and
 *      noted as that of the screen. A lost surface is restored first; the result of that is
 *      read the wrong way round, so the surface is not locked in the call that restored it. The
 *      rectangle covers the screen or the window less its last row and column.
 * Entry: the number of the surface, or 4.
 * Exit: the description of the locked surface, or 0. The size, line length and address of the
 *        pixels stand in the graphics record. */
/* @implements 0x006793A7 ff7 LockDirect3dSurface */
LockedSurface *LockDirect3dSurface(int number)
{
    int restoreResult;
    int left;
    int top;
    int lockRightUsed;
    int lockBottom;
    int thisEvent;
    LockedSurface *description;
    GraphicsState *curState;
    int noteFormat;

    noteFormat = 0;
    if (number == 4) {
        number = 1;
        noteFormat = 1;
    }
    description = 0;
    curState = GetGraphicsState();
    if (curState && *(int *)((char *)curState + number * 4 + 124)) {
        restoreResult = 1;
        thisEvent = 0;
        if (curState->fullScreen) {
            left = 0;
            top = 0;
            lockRightUsed = curState->screenWidth - 1;
            lockBottom = curState->screenHeight - 1;
        } else {
            left = 0;
            top = 0;
            lockRightUsed = curState->windowWidth - 1;
            lockBottom = curState->windowHeight - 1;
        }
        *(int *)((char *)curState + number * 108 + 136) = 108;
        *(int *)((char *)curState + number * 108 + 208) = 32;
        restoreResult = 0;
        if (curState->fullScreen) {
            if (((Com24_0 *)curState->frontSurface)->m24() == -0x7789fe3e) {
                restoreResult |= CheckDirectXResult(((Com27_0 *)curState->frontSurface)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 0xa59);
            }
        } else {
            if (((Com24_0 *)*(int *)((char *)curState + number * 4 + 124))->m24() == -0x7789fe3e) {
                restoreResult |= CheckDirectXResult(((Com27_0 *)*(int *)((char *)curState + number * 4 + 124))->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 0xa60);
            }
        }
        if (!restoreResult && CheckDirectXResult(((Com25_4 *)*(int *)((char *)curState + number * 4 + 124))->m25((int)&left, (int)curState + number * 108 + 136, 1, thisEvent), "C:\\lib\\src\\graphics\\directx.cpp", 0xa6d)) {
            description = (LockedSurface *)((int)curState + number * 108 + 136);
            curState->lockedWidth = description->width;
            curState->lockedHeight = description->height;
            curState->surfacePitch = description->pitch;
            curState->surfacePixels = description->pixels;
            if (noteFormat) {
                ReadPixelFormat((TextureOrDeviceCaps *)((int)description + 72), (TextureImage *)((int)curState + 0x79c));
            }
        }
    }
    return description;
}

/* WHAT IT DOES: Unlocks a surface of the screen.
 * HOW: Hands back the address of the pixels that locking has noted for this surface.
 * Entry: the number of the surface.
 * Exit: 1 when it went well, 0 otherwise. */
/* @implements 0x00679603 ff7 UnlockDirect3dSurface */
int UnlockDirect3dSurface(int number)
{
    GraphicsState *state;
    int result;

    result = 0;
    state = GetGraphicsState();
    if (state && (*(int *)((char *)state + number * 4 + 124) && CheckDirectXResult(((Com32_1 *)*(int *)((char *)state + number * 4 + 124))->m32(*(int *)((char *)state + number * 108 + 172)), "C:\\lib\\src\\graphics\\directx.cpp", 0xa8e))) {
        result = 1;
    }
    return result;
}

/* WHAT IT DOES: Sets the colour of a surface that is not copied.
 * HOW: Gives one colour as both ends of the range that is transparent when the surface is the
 *      source of a copy.
 * Entry: the packed colour and the surface, which may be 0.
 * Exit: 1 when it went well, 0 otherwise. */
/* @implements 0x0067967E ff7 SetSurfaceColourKey */
int SetSurfaceColourKey(int keyColour, int *surface)
{
    int lowColour;
    int highColour;
    int done;
    int keyFlags;

    done = 0;
    if (surface) {
        keyFlags = 0;
        keyFlags |= 8;
        lowColour = keyColour;
        highColour = keyColour;
        if (CheckDirectXResult(((Com29_2 *)surface)->m29(keyFlags, (int)&lowColour), "C:\\lib\\src\\graphics\\directx.cpp", 0xaac)) {
            done = 1;
        }
    }
    return done;
}
