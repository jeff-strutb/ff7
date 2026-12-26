#include "game.h"

/* WHAT IT DOES: Writes a text straight onto the picture of the coaster; the game never does it.
 * HOW: Asks the surface for a device context, writes in yellow on black with the text routine
 *      of Windows, and gives the context back.
 * Entry: the place on the screen, the text, and the record that holds the surface.
 * Exit: nothing. */
/* @implements 0x005E89E0 ff7 WriteCoasterText */
void WriteCoasterText(int left, int top, int text, CoasterTextScreen *screen)
{
    int deviceContext;

    ((Com17_1 *)screen->surface)->m17((int)&deviceContext);
    SetBkColor(deviceContext, 0);
    SetTextColor(deviceContext, 0xffff);
    TextOutA(deviceContext, left, top, text, lstrlenA(text));
    ((Com26_1 *)screen->surface)->m26(deviceContext);
}

/* WHAT IT DOES: Sets the camera and the projection of the coaster.
 * HOW: The view angle is 45 degrees and the depth goes from 10 to 14300. The middle of the
 *      picture is moved by 40 points, times the scale of the screen. Camera and view matrix
 *      become the identity, as the coaster turns its own models.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005E8A5C ff7 SetUpCoasterView */
void SetUpCoasterView(GraphicsState *graphics)
{
    int camera[16];
    int view[16];

    graphics->viewAngle = 45.0f;
    graphics->nearPlane = 0x41200000;
    graphics->farPlane = 14300.0f;
    graphics->viewCenterX = 0.0f;
    SetUpCoasterScreenSize(graphics);
    graphics->viewCenterY = (float)coasterScaleY * 40.0f;
    MakeIdentityMatrix((Matrix4 *)camera);
    SetCameraMatrix((int)camera, graphics);
    MakeIdentityMatrix((Matrix4 *)view);
    SetViewMatrix((int)view, graphics);
    SetProjection(*(int *)((char *)graphics + 0x99c), graphics->nearPlane, *(int *)((char *)graphics + 0x9a4), *(int *)((char *)graphics + 0x9a8), *(int *)((char *)graphics + 0x9ac), (float)graphics->viewportWidth, (float)graphics->viewportHeight, graphics);
}

/* WHAT IT DOES: Sets the viewport of the coaster and the scale of its flat pictures.
 * HOW: The pictures are laid out for 320 by 240 points and are doubled for the full 640 by 480.
 *      The size of the sight follows from the scale.
 * Entry: the graphics record.
 * Exit: nothing; the scales, the corner of the viewport and the size of the sight are set. */
/* @implements 0x005E8B4E ff7 SetUpCoasterScreenSize */
void SetUpCoasterScreenSize(GraphicsState *graphics)
{
    int sizeMode;

    sizeMode = ReadScreenSizeMode();
    switch (sizeMode) {
    case 0:
        SetViewport(0, 0, 320, 240, graphics);
        coasterScaleY = 1;
        coasterScaleX = coasterScaleY;
        break;
    case 1:
        SetViewport(160, 120, 320, 240, graphics);
        coasterScaleY = 1;
        coasterScaleX = coasterScaleY;
        break;
    case 2:
        SetViewport(0, 0, 640, 480, graphics);
        coasterScaleY = 2;
        coasterScaleX = coasterScaleY;
        break;
    default:
        SetViewport(0, 0, 320, 240, graphics);
        coasterScaleY = 1;
        coasterScaleX = coasterScaleY;
    }
    coasterViewLeft = graphics->viewportX;
    coasterViewTop = graphics->viewportY;
    sightSize = coasterScaleX * 32;
}

/* WHAT IT DOES: Clears the picture of the coaster in one colour.
 * HOW: Puts the four parts in the order the driver wants, sets them as the background and
 *      clears.
 * Entry: the four parts of the colour as floating point numbers; the third is taken first.
 * Exit: nothing. */
/* @implements 0x005E8C73 ff7 ClearCoasterScreen */
void ClearCoasterScreen(int partOne, int partTwo, int partThree, int partFour)
{
    int colour;
    int middlePart;
    int thirdPart;
    int alpha;
    GraphicsState *graphics_held;

    graphics_held = GetGraphicsState();
    thirdPart = partOne;
    middlePart = partTwo;
    colour = partThree;
    alpha = partFour;
    SetBackgroundColour((int)&colour, graphics_held);
    ClearScreen(graphics_held);
}

/* WHAT IT DOES: Sets up the roller coaster when the game goes into it.
 * HOW: Sets the view, switches all 22 settings of the renderer off and four of them on again,
 *      and loads the game.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005E8CB9 ff7 EnterCoaster */
void EnterCoaster(GraphicsState *graphics)
{
    int feature;

    PsxSetColumnOrder(0);
    SetUpCoasterView(graphics);
    for (feature = 0; feature < 22; feature++) {
        SetRenderFeature(feature, 0, graphics);
    }
    SetRenderFeature(15, 1, graphics);
    SetRenderFeature(16, 1, graphics);
    SetRenderFeature(9, 1, graphics);
    SetRenderFeature(3, 1, graphics);
    StartCoaster();
}

/* WHAT IT DOES: Ends the roller coaster and frees it.
 * HOW: Clears both pictures of the screen first.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005E8D48 ff7 LeaveCoaster */
void LeaveCoaster(GraphicsState *graphics)
{
    ClearScreen(graphics);
    FlipScreen(graphics);
    ClearScreen(graphics);
    CloseCoaster();
}

/* WHAT IT DOES: Does nothing at the end of a frame of the coaster.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E8D76 ff7 FinishCoasterFrame */
void FinishCoasterFrame(void)
{
}

/* WHAT IT DOES: Hands the points to the field script and asks for the change back to the field.
 * HOW: Writes the points as two bytes, the lower first, into the saved variables. Notes 11 as
 *      the module that ran last and asks for the handlers of the main mode.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005E8D7B ff7 ReturnFromCoaster */
void ReturnFromCoaster(GraphicsState *graphics)
{
    int handlers[2];
    int enterHandler;
    int leaveRoutine;
    int thisFrameHandler;
    int mouseRoutine;
    int keyHandlerHeld;

    savedCoasterPoints = coasterPoints & 0xff;
    savedCoasterPointsHigh = coasterPoints >> 8 & 0xff;
    previousModule = 11;
    currentGameMode = 1;
    thisFrameHandler = (int)RunMainMode;
    mouseRoutine = (int)OnMainMouseMove;
    keyHandlerHeld = (int)OnMainKey;
    enterHandler = (int)EnterMainMode;
    leaveRoutine = (int)LeaveMainMode;
    RequestGameMode((int)handlers, graphics);
}

/* WHAT IT DOES: Runs one frame of the roller coaster.
 * HOW: The ride ends when the last sixteen points of the track are reached or the fade out is
 *      done. Else the game is moved on once for every sixtieth of a second that has passed, and
 *      only the last of these steps is drawn.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005E8DEE ff7 RunCoaster */
void RunCoaster(GraphicsState *graphics)
{
    ClearCoasterScreen(0, 0, 0, 0x3f800000);
    if (rideStep * 4 > trackLength - 16 || coasterIsOver == 1) {
        StopCoasterSounds();
        ReturnFromCoaster(graphics);
    } else {
        MeasureCoasterTime(graphics);
        ReadInputDevices(graphics);
        if (BeginScene(0, graphics)) {
            ResetInstancePool(graphics);
            ResetSpritePools(graphics);
            ResetDeferredDrawings(graphics);
            while (coasterStepsDone + 1.0f < coasterStepsDue) {
                coasterStepIsDrawn = 0;
                UpdateCoaster((int)graphics);
                coasterStepsDone += 1.0f;
            }
            coasterStepIsDrawn = 1;
            UpdateCoaster((int)graphics);
            coasterStepsDone += 1.0f;
            EndScene(graphics);
        }
        FinishCoasterFrame();
    }
}

/* WHAT IT DOES: Works out how many steps of a sixtieth of a second the coaster has to make.
 * HOW: Takes the time since the last frame and adds it to the steps that are due, at most 32 at
 *      once. The first frame only starts the clock.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005E8F0B ff7 MeasureCoasterTime */
void MeasureCoasterTime(GraphicsState *graphics)
{
    float steps;
    double seconds;
    int difference[2];
    int clockLow;
    int curNowHigh;

    if (coasterClockUnset) {
        ReadClockCounter((int)&coasterLastClock);
        coasterStepsDue = 0.0f;
        coasterStepsDone = 0.0f;
        coasterClockUnset = 0;
    } else {
        ReadClockCounter((int)&clockLow);
        SubtractClockTime((int)&clockLow, (int)&coasterLastClock, (int)difference);
        seconds = ClockTimeToDouble((ClockReading *)difference) / graphics->clockFrequency;
        steps = seconds * 60.0;
        if (steps >= 32.0f) {
            steps = 32.0f;
        }
        coasterStepsDue += steps;
        coasterLastClock = clockLow;
        coasterLastClockHigh = curNowHigh;
    }
}

/* WHAT IT DOES: Moves the coaster on by one step and draws it when it is the last step of the
 *      frame.
 * HOW: Reads the buttons first. Then come the camera, the pieces of track and scenery that come
 *      into view, the drawing of both, the model that was hit last, the pieces that go out of
 *      view, the targets, and the display. While the ride is slower than 0x4000 its noise is
 *      silent. In a pause only the pause sign is drawn and both noises are silent.
 * Entry: the graphics record, which is not used.
 * Exit: nothing. */
/* @implements 0x005E8FC1 ff7 UpdateCoaster */
void UpdateCoaster(int graphics)
{
    ReadCoasterButtons();
    if (!coasterIsPaused) {
        SetCoasterViewShift((PsxTurnMatrix *)coasterViewMatrix);
        MoveCoasterCamera();
        AddCoasterScenery(rideSpeed);
        DrawCoasterTrack();
        DrawCoasterScenery();
        ShowCoasterHit(shownHitModel, 5, 40, 0);
        RemoveCoasterScenery();
        RunCoasterTargets();
        ShowCoasterDisplay();
        if (rideSpeed < 0x4000) {
            rideNoiseVolume = 0;
        } else {
            rideNoiseVolume = 127;
        }
    } else {
        ShowCoasterPause();
        rideNoiseVolume = 0;
        beamNoiseVolume = 0;
    }
    SetCoasterVolumes();
    if (coasterIsShown) {
        ShowCoasterPicture();
    }
}

/* WHAT IT DOES: Does nothing with the mouse.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E9078 ff7 OnCoasterMouse */
void OnCoasterMouse(void)
{
}

/* WHAT IT DOES: Looks at two kinds of key messages and does nothing with them.
 * HOW: Only copies the key, for a key that goes down and for a letter.
 * Entry: the number of the message and the key.
 * Exit: nothing. */
/* @implements 0x005E907D ff7 OnCoasterKey */
void OnCoasterKey(int message, int keyCode)
{
    u8 letter;
    int theKey;

    switch (message) {
    case 256:
        theKey = keyCode;
        switch (theKey) {
    default:
        break;
    };
        break;
    case 258:
        letter = keyCode;
    }
}
