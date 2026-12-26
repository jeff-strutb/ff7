#include "game.h"

/* The work memory of the swirl: a grid of 10 by 8 textured quads and its 11 by 9 corners. */
#pragma pack(push, 1)
struct PrimTag {
    u32 addr : 24;
    u32 len : 8;
};
struct SwirlQuad {
    PrimTag tag;
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    struct {
        s16 x;
        s16 y;
        u8 u;
        u8 v;
        u16 extra;
    } corner[4];
};
struct SwirlPoint {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
};
struct SwirlScreen {
    s16 x;
    s16 y;
};
struct SwirlWork {
    int spareStart;
    SwirlQuad quad[10][8];
    int spareMiddle;
    SwirlPoint point[11][9];
    SwirlScreen screen[11][9];
};
#pragma pack(pop)

/* Sets or clears one bit of the code byte of a primitive. The value is the code byte, read back. */
#define SET_CODE_BIT(p, bit, on) ((on) ? ((p)->code = (p)->code | (bit)) : ((p)->code = (p)->code & ~(bit)))

/* WHAT IT DOES: Waits until the time for one frame of the swirl is over, and notes when the
 *      computer was too slow.
 * HOW: Reads the clock again and again until the time since the start of the frame is reached.
 *      When the frame took too long, the lost time is noted and the next frame is shortened by
 *      it. The low and the high half of the lost time are cleared on their own. RunSwirl only
 *      calls it while a frame is marked as late, and only this routine sets that mark, so it
 *      never runs.
 * Entry: the graphics record, which is not used.
 * Exit: nothing. */
/* @implements 0x00401500 ff7 WaitSwirlFrame */
void WaitSwirlFrame(int graphics)
{
    int theElapsedTime[2];
    double elapsedTicks[1];

    *(int *)elapsedTicks = 0;
    *(int *)((char *)elapsedTicks + 4) = 0;
    ReadClockCounter((int)swirlClockNow);
    SubtractClockTime((int)swirlClockNow, (int)swirlFrameStart, (int)theElapsedTime);
    elapsedTicks[0] = ClockTimeToDouble((ClockReading *)theElapsedTime);
    if (!swirlFrameLate) {
        if (elapsedTicks[0] <= swirlFrameTicks) {
            while (elapsedTicks[0] < swirlFrameTicks) {
                ReadClockCounter((int)swirlClockNow);
                SubtractClockTime((int)swirlClockNow, (int)swirlFrameStart, (int)theElapsedTime);
                elapsedTicks[0] = ClockTimeToDouble((ClockReading *)theElapsedTime);
            }
            swirlFrameLate = 0;
            *(int *)&swirlLostTicks = 0;
            swirlLostTicksHigh = 0;
        } else {
            swirlLostTicks = elapsedTicks[0] - swirlFrameTicks;
            swirlFrameLate = 1;
        }
    } else {
        while (swirlFrameTicks - swirlLostTicks > elapsedTicks[0]) {
            ReadClockCounter((int)swirlClockNow);
            SubtractClockTime((int)swirlClockNow, (int)swirlFrameStart, (int)theElapsedTime);
            elapsedTicks[0] = ClockTimeToDouble((ClockReading *)theElapsedTime);
        }
        swirlFrameLate = 0;
        *(int *)&swirlLostTicks = 0;
        swirlLostTicksHigh = 0;
    }
}

/* WHAT IT DOES: Begins the swirl that leads from the field or the world map into a battle.
 * HOW: Sets the size, the place and the scale for the size of the picture, and the two halves
 *      of the screen that are copied, each 160 by 240 pixels before scaling. Then it fills the
 *      grid, clears the counters, works out the time of a frame from 30 frames a second and
 *      clears the depth buffer.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0040164E ff7 EnterSwirl */
void EnterSwirl(GraphicsState *graphics)
{
    LogText(swirlStartMessage);
    switch (ReadScreenSizeMode()) {
    case 0:
        swirlScreenWidth = 320;
        swirlScreenHeight = 240;
        swirlScreenLeft = 0;
        swirlScreenTop = 0;
        swirlScale = 1;
        swirlSquareSize = 32;
        break;
    case 1:
        swirlScreenWidth = 320;
        swirlScreenHeight = 240;
        swirlScreenLeft = 160;
        swirlScreenTop = 120;
        swirlScale = 1;
        swirlSquareSize = 32;
        break;
    case 2:
        swirlScreenWidth = 640;
        swirlScreenHeight = 480;
        swirlScreenLeft = 0;
        swirlScreenTop = 0;
        swirlScale = 2;
        swirlSquareSize = 64;
    }
    leftHalfLeft = swirlScreenLeft;
    leftHalfTop = swirlScreenTop;
    rightHalfLeft = swirlScreenWidth / 2 + swirlScreenLeft;
    rightHalfTop = swirlScreenTop;
    rightHalfWidth = 160;
    leftHalfWidth = rightHalfWidth;
    rightHalfHeight = 240;
    leftHalfHeight = rightHalfHeight;
    swirlSquareTexels = 32;
    SetUpSwirlGrid();
    swirlFrameCount = 0;
    swirlIsMoving = 0;
    swirlFrameTicks = graphics->clockFrequency / swirlFrameRate;
    PsxSetColumnOrder(1);
    ClearScreenParts(0, 1, 0, graphics);
    swirlIsDone = 0;
    LogText("Exitting FRAME_INITIALIZE SWIRL\n");
}

/* WHAT IT DOES: Sets up the swirl that opens a battle: a grid of 10 by 8 textured quads over
 *      the screen.
 * HOW: The corners stand one square apart; the middle of the turn lies 25 pixels, times the
 *      scale, right of and below the middle of the screen. The quads get their length, code,
 *      colour and texture places: the picture is cut into two halves of 5 columns. The first
 *      column of the right half starts one texel further in. A test for a column 5 in the left
 *      half can never be true. The macro for the code bits tests a constant at run time, and
 *      the comma keeps the compiler from working it out.
 * Entry: the screen size, the scale and the size of a square.
 * Exit: the work memory of the swirl is filled. */
/* @implements 0x00401810 ff7 SetUpSwirlGrid */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetUpSwirlGrid(void)
{
    SwirlWork *work;
    int row;
    int columnHeld;

    swirlState = (SwirlState *)swirlMemory;
    memset(swirlMemory, 0, 0x1158);
    swirlCentreX = swirlScreenWidth / 2 + swirlScale * 25;
    swirlCentreY = swirlScreenHeight / 2 + swirlScale * 25;
    swirlState->scaleX = 0x1040;
    swirlState->scaleY = 0x1040;
    swirlState->scaleZ = 0x1000;
    swirlState->growth = 4;
    swirlState->stepCount = 0;
    swirlState->brightness = 128;
    for (row = 0; row < 9; row++) {
        for (columnHeld = 0; columnHeld < 11; columnHeld++) {
            ((SwirlWork *)swirlState)->point[columnHeld][row].x = columnHeld * swirlSquareSize - swirlCentreX;
            ((SwirlWork *)swirlState)->point[columnHeld][row].y = row * swirlSquareSize - swirlCentreY;
            ((SwirlWork *)swirlState)->point[columnHeld][row].z = 0;
        }
    }
    work = (SwirlWork *)swirlState;
    for (row = 0; row < 8; row++) {
        for (columnHeld = 0; columnHeld < 10; columnHeld++) {
            work->quad[columnHeld][row].tag.len = 9;
            work->quad[columnHeld][row].code = 44;
            SET_CODE_BIT(&work->quad[columnHeld][row], 2, (0, 1));
            SET_CODE_BIT(&work->quad[columnHeld][row], 1, (0, 0));
            work->quad[columnHeld][row].r = 128;
            work->quad[columnHeld][row].g = 128;
            work->quad[columnHeld][row].b = 128;
            if (columnHeld < 5) {
                if (columnHeld != 5) {
                    work->quad[columnHeld][row].corner[0].u = columnHeld * swirlSquareTexels;
                    work->quad[columnHeld][row].corner[0].v = row * swirlSquareTexels;
                    work->quad[columnHeld][row].corner[1].u = columnHeld * swirlSquareTexels + swirlSquareTexels + (-1);
                    work->quad[columnHeld][row].corner[1].v = row * swirlSquareTexels;
                    work->quad[columnHeld][row].corner[2].u = columnHeld * swirlSquareTexels;
                    work->quad[columnHeld][row].corner[2].v = row * swirlSquareTexels + swirlSquareTexels + (-1);
                    work->quad[columnHeld][row].corner[3].u = columnHeld * swirlSquareTexels + swirlSquareTexels + (-1);
                    work->quad[columnHeld][row].corner[3].v = row * swirlSquareTexels + swirlSquareTexels + (-1);
                } else {
                    work->quad[columnHeld][row].corner[0].u = columnHeld * swirlSquareTexels;
                    work->quad[columnHeld][row].corner[0].v = row * swirlSquareTexels;
                    work->quad[columnHeld][row].corner[1].u = columnHeld * swirlSquareTexels + swirlSquareTexels + (-2);
                    work->quad[columnHeld][row].corner[1].v = row * swirlSquareTexels;
                    work->quad[columnHeld][row].corner[2].u = columnHeld * swirlSquareTexels;
                    work->quad[columnHeld][row].corner[2].v = row * swirlSquareTexels + swirlSquareTexels + (-1);
                    work->quad[columnHeld][row].corner[3].u = columnHeld * swirlSquareTexels + swirlSquareTexels + (-2);
                    work->quad[columnHeld][row].corner[3].v = row * swirlSquareTexels + swirlSquareTexels + (-1);
                }
            } else if (columnHeld != 5) {
                work->quad[columnHeld][row].corner[0].u = (columnHeld - 5) * swirlSquareTexels;
                work->quad[columnHeld][row].corner[0].v = row * swirlSquareTexels;
                work->quad[columnHeld][row].corner[1].u = (columnHeld - 5) * swirlSquareTexels + swirlSquareTexels + (-1);
                work->quad[columnHeld][row].corner[1].v = row * swirlSquareTexels;
                work->quad[columnHeld][row].corner[2].u = (columnHeld - 5) * swirlSquareTexels;
                work->quad[columnHeld][row].corner[2].v = row * swirlSquareTexels + swirlSquareTexels + (-1);
                work->quad[columnHeld][row].corner[3].u = (columnHeld - 5) * swirlSquareTexels + swirlSquareTexels + (-1);
                work->quad[columnHeld][row].corner[3].v = row * swirlSquareTexels + swirlSquareTexels + (-1);
            } else {
                work->quad[columnHeld][row].corner[0].u = (columnHeld - 5) * swirlSquareTexels + 1;
                work->quad[columnHeld][row].corner[0].v = row * swirlSquareTexels;
                work->quad[columnHeld][row].corner[1].u = (columnHeld - 5) * swirlSquareTexels + swirlSquareTexels + (-1);
                work->quad[columnHeld][row].corner[1].v = row * swirlSquareTexels;
                work->quad[columnHeld][row].corner[2].u = (columnHeld - 5) * swirlSquareTexels + 1;
                work->quad[columnHeld][row].corner[2].v = row * swirlSquareTexels + swirlSquareTexels + (-1);
                work->quad[columnHeld][row].corner[3].u = (columnHeld - 5) * swirlSquareTexels + swirlSquareTexels + (-1);
                work->quad[columnHeld][row].corner[3].v = row * swirlSquareTexels + swirlSquareTexels + (-1);
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Ends the swirl and lets the battle begin.
 * HOW: Frees the four copies of the screen and chooses mode 2.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0040213B ff7 LeaveSwirl */
void LeaveSwirl(void)
{
    LogText("Entering FRAME_QUIT SWIRL\n");
    if (leftSwirlShot >= 0) {
        FreeSwirlShot(leftSwirlShot);
        leftSwirlShot = -1;
    }
    if (rightSwirlShot >= 0) {
        FreeSwirlShot(rightSwirlShot);
        rightSwirlShot = -1;
    }
    if (leftStillShot >= 0) {
        FreeSwirlShot(leftStillShot);
        leftStillShot = -1;
    }
    if (rightStillShot >= 0) {
        FreeSwirlShot(rightStillShot);
        rightStillShot = -1;
    }
    currentGameMode = 2;
    LogText("Exitting FRAME_QUIT SWIRL\n");
}

/* WHAT IT DOES: Shows one frame of the swirl before a battle.
 * HOW: In the first frame it asks for copies of the screen. The first three frames show the
 *      picture without moving it; with the fourth the sound plays and from then on each frame
 *      makes a step. When the swirl is done the whole screen is cleared to black. If a frame
 *      were late, one step would be made without drawing it; that never happens, as nothing
 *      marks a frame as late.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x004021E9 ff7 RunSwirl */
void RunSwirl(GraphicsState *graphics)
{
    int backgroundRed;
    int green;
    int backgroundBlue;
    int alpha;

    ReadClockCounter((int)swirlFrameStart);
    ResetInstancePool(graphics);
    ResetSpritePools(graphics);
    ResetDepthSortedDrawings(graphics);
    ResetDeferredDrawings(graphics);
    if (!swirlFrameCount) {
        RequestSwirlPictures(graphics);
    }
    MakeSwirlShots();
    if (BeginScene(0, graphics)) {
        if (swirlFrameCount == 3) {
            LogText("Swirl sound_effect1\n");
            PlaySwirlSound(43);
            LogText("End of Swirl sound_effect1\n");
        }
        if (swirlFrameLate) {
            SetPrimitiveDrawing(0);
        } else {
            SetPrimitiveDrawing(1);
        }
        StepSwirl(graphics, swirlIsMoving);
        if (swirlFrameLate) {
            WaitSwirlFrame((int)graphics);
            swirlFrameLate = 0;
            SetPrimitiveDrawing(1);
            graphics->framesCounted += 1.0;
            ReadClockCounter((int)swirlFrameStart);
            StepSwirl(graphics, swirlIsMoving);
        }
        if (!swirlIsMoving) {
            DrawSwirlShots(0);
        }
        StartDrawPass(1, graphics);
        DrawDeferredDrawings(graphics);
        DrawDepthSortedDrawings(graphics);
        DrawSwirlShots(1);
        swirlFrameCount++;
        if (swirlFrameCount == 3) {
            swirlIsMoving = 1;
        }
        EndScene(graphics);
    }
    if (swirlIsDone) {
        backgroundBlue = 0;
        green = 0;
        backgroundRed = 0;
        alpha = 0x3f800000;
        SetViewport(swirlScreenLeft, swirlScreenTop, swirlScreenWidth, swirlScreenHeight, graphics);
        SetBackgroundColour((int)&backgroundRed, graphics);
        ClearScreenParts(1, 1, 1, graphics);
    }
}

/* WHAT IT DOES: Asks for the four copies of the screen that the swirl turns: the left and the
 *      right half, each in two forms.
 * HOW: One form is read in the first way and blended by mode 0, for the moving swirl; the other
 *      is read in the second way and not blended, for the still picture at the start. A copy
 *      for which no place is free is left out.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x004023F8 ff7 RequestSwirlPictures */
void RequestSwirlPictures(GraphicsState *graphics)
{
    PictureCopyRequest *request;

    request = RequestSwirlShot(graphics);
    if (request) {
        request->source = 0;
        request->colourKeyOn = 1;
        request->textureKind = 12;
        request->blendKind = 0;
        request->left = leftHalfLeft;
        request->top = leftHalfTop;
        request->width = leftHalfWidth;
        request->height = leftHalfHeight;
        request->stepX = swirlScale;
        request->stepY = swirlScale;
        leftSwirlShot = request->slot;
    }
    request = RequestSwirlShot(graphics);
    if (request) {
        request->source = 0;
        request->colourKeyOn = 0;
        request->textureKind = 12;
        request->blendKind = 4;
        request->left = leftHalfLeft;
        request->top = leftHalfTop;
        request->width = leftHalfWidth;
        request->height = leftHalfHeight;
        request->stepX = swirlScale;
        request->stepY = swirlScale;
        leftStillShot = request->slot;
    }
    request = RequestSwirlShot(graphics);
    if (request) {
        request->source = 0;
        request->colourKeyOn = 1;
        request->textureKind = 12;
        request->blendKind = 0;
        request->left = rightHalfLeft;
        request->top = rightHalfTop;
        request->width = rightHalfWidth;
        request->height = rightHalfHeight;
        request->stepX = swirlScale;
        request->stepY = swirlScale;
        rightSwirlShot = request->slot;
    }
    request = RequestSwirlShot(graphics);
    if (request) {
        request->source = 0;
        request->colourKeyOn = 0;
        request->textureKind = 12;
        request->blendKind = 4;
        request->left = rightHalfLeft;
        request->top = rightHalfTop;
        request->width = rightHalfWidth;
        request->height = rightHalfHeight;
        request->stepX = swirlScale;
        request->stepY = swirlScale;
        rightStillShot = request->slot;
    }
}

/* WHAT IT DOES: Turns, grows and fades the swirl by one step and draws it.
 * HOW: The step is only made when asked for: the counter goes up, the turn and the growth get
 *      faster, and from step 47 the brightness falls. After step 78 the next set of handlers
 *      takes over. The corners are turned, projected and copied into the quads, and each half
 *      of the picture is drawn with its own texture.
 * Entry: the application record, whether to make a step.
 * Exit: the mark that the swirl is done is 1 at the end. */
/* @implements 0x004026D4 ff7 StepSwirl */
void StepSwirl(GraphicsState *graphics, int makesStep)
{
    int drawFlagsNow;
    int turnMatrix[16];
    float ownPointX;
    float pointY;
    float pointZUsed;
    float screenX;
    float turnedY;
    int notUsed;
    int routines[2];
    int oneEnterRoutine;
    int onLeave;
    int ownFrameRoutine;
    int onMouse;
    int thisKeyRoutine;
    u8 curColourAndCode[4];
    SwirlWork *work;
    int row;
    int columnHeld;
    int curGrowth;

    work = (SwirlWork *)swirlState;
    if (makesStep) {
        swirlState->stepCount++;
    }
    if (swirlState->stepCount > 46) {
        if (swirlState->brightness >= 0) {
            swirlState->brightness -= 4;
        } else {
            swirlState->brightness = 0;
        }
        curColourAndCode[3] = work->quad[0][0].code;
        curColourAndCode[0] = swirlState->brightness;
        curColourAndCode[1] = swirlState->brightness;
        curColourAndCode[2] = swirlState->brightness;
        for (row = 0; row < 8; row++) {
            for (columnHeld = 0; columnHeld < 10; columnHeld++) {
                *(int *)&work->quad[columnHeld][row].r = *(int *)curColourAndCode;
            }
        }
        if (swirlState->stepCount > 78) {
            oneEnterRoutine = (int)EnterMainMode;
            ownFrameRoutine = (int)RunMainMode;
            onLeave = (int)LeaveMainMode;
            thisKeyRoutine = (int)OnMainKey;
            onMouse = (int)OnMainMouseMove;
            RequestGameMode((int)routines, graphics);
            swirlIsDone = 1;
        }
    }
    PsxRotMatrix((EffectScratchVector *)((int)swirlState + 0x112c), (PsxTurnMatrix *)swirlMatrix);
    PsxScaleMatrix((PsxMatrix *)swirlMatrix, (ScaleWork *)((int)swirlState + 0x1134));
    if (makesStep) {
        curGrowth = swirlState->growth;
        swirlState->turnAngle -= (int)((float)swirlState->stepCount * 0.75 + 5.0);
        swirlState->growth += (s16)(int)((float)swirlState->stepCount * 0.1 + 8.0);
        swirlState->scaleX += curGrowth;
        swirlState->scaleY += curGrowth;
    }
    for (row = 0; row < 9; row++) {
        for (columnHeld = 0; columnHeld < 11; columnHeld++) {
            PsxMatrixToFloatColumns((PsxTurnMatrix *)swirlMatrix, (Matrix4 *)turnMatrix);
            ownPointX = (float)((SwirlWork *)swirlState)->point[columnHeld][row].x;
            pointY = (float)((SwirlWork *)swirlState)->point[columnHeld][row].y;
            pointZUsed = (float)((SwirlWork *)swirlState)->point[columnHeld][row].z;
            RotateVectorBack((int)turnMatrix, (int)&ownPointX, (int)&screenX);
            ((SwirlWork *)swirlState)->screen[columnHeld][row].x = (s16)(int)screenX + swirlCentreX + swirlScreenLeft;
            ((SwirlWork *)swirlState)->screen[columnHeld][row].y = (s16)(int)turnedY + swirlCentreY + swirlScreenTop;
        }
    }
    drawFlagsNow = 0x100000;
    SetSpriteDrawFlags(drawFlagsNow, GetSwirlPicture(leftSwirlShot));
    SetSpriteDrawFlags(drawFlagsNow, GetSwirlPicture(rightSwirlShot));
    for (row = 0; row < 8; row++) {
        for (columnHeld = 0; columnHeld < 10; columnHeld++) {
            work->quad[columnHeld][row].corner[0].x = ((SwirlWork *)swirlState)->screen[columnHeld][row].x;
            work->quad[columnHeld][row].corner[0].y = ((SwirlWork *)swirlState)->screen[columnHeld][row].y;
            work->quad[columnHeld][row].corner[1].x = ((SwirlWork *)swirlState)->screen[columnHeld + 1][row].x;
            work->quad[columnHeld][row].corner[1].y = ((SwirlWork *)swirlState)->screen[columnHeld + 1][row].y;
            work->quad[columnHeld][row].corner[2].x = ((SwirlWork *)swirlState)->screen[columnHeld][row + 1].x;
            work->quad[columnHeld][row].corner[2].y = ((SwirlWork *)swirlState)->screen[columnHeld][row + 1].y;
            work->quad[columnHeld][row].corner[3].x = ((SwirlWork *)swirlState)->screen[columnHeld + 1][row + 1].x;
            work->quad[columnHeld][row].corner[3].y = ((SwirlWork *)swirlState)->screen[columnHeld + 1][row + 1].y;
            if (IsPrimitiveDrawingOn()) {
                if (makesStep) {
                    if (columnHeld < 5) {
                        DrawSwirlQuad((SwirlPrimitive *)&work->quad[columnHeld][row], (DrawingList *)GetSwirlPicture(leftSwirlShot));
                    } else {
                        DrawSwirlQuad((SwirlPrimitive *)&work->quad[columnHeld][row], (DrawingList *)GetSwirlPicture(rightSwirlShot));
                    }
                } else if (columnHeld < 5) {
                    DrawSwirlQuad((SwirlPrimitive *)&work->quad[columnHeld][row], (DrawingList *)GetSwirlPicture(leftStillShot));
                } else {
                    DrawSwirlQuad((SwirlPrimitive *)&work->quad[columnHeld][row], (DrawingList *)GetSwirlPicture(rightStillShot));
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws one square of the swirl.
 * HOW: Turns the colour of the PSX primitive into bytes with blue first, with a transparency of
 *      64, takes the texture words apart and adds the four corners with their texture places to
 *      the drawing list.
 * Entry: the primitive, the drawing list of its half of the picture.
 * Exit: nothing. */
/* @implements 0x00402D92 ff7 DrawSwirlQuad */
void DrawSwirlQuad(SwirlPrimitive *quad, DrawingList *picture)
{
    int paletteNumber;
    int textureWords[4];
    int foundPalette;
    int colour;
    int transparency;

    transparency = 64;
    SplitTexturePageWords(quad->pageWord, quad->paletteWord, (int)picture, (TexturePageWords *)textureWords);
    paletteNumber = foundPalette;
    PsxColourToBgra(quad->red, quad->green, quad->blue, transparency, (BgraColour *)&colour);
    AddFlatTexturedQuad(colour, (float)quad->topLeftX, (float)quad->topLeftY, (float)quad->topRightX, (float)quad->topRightY, (float)quad->bottomLeftX, (float)quad->bottomLeftY, (float)quad->bottomRightX, (float)quad->bottomRightY, quad->topLeftU, quad->topLeftV, quad->topRightU, quad->topRightV, quad->bottomLeftU, quad->bottomLeftV, quad->bottomRightU, quad->bottomRightV, paletteNumber, 0, 0x3f800000, picture);
}

/* WHAT IT DOES: Does nothing with the keys during the swirl.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00402EDD ff7 OnSwirlKey */
void OnSwirlKey(void)
{
}

/* WHAT IT DOES: Does nothing with the mouse during the swirl.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00402EE2 ff7 OnSwirlMouse */
void OnSwirlMouse(void)
{
}
