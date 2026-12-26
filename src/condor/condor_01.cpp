#include "game.h"

/* WHAT IT DOES: Sets the graphics record the program uses.
 * HOW: A plain call. Nothing calls it.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005F4BE0 ff7 SetCondorGraphics */
void SetCondorGraphics(GraphicsState *graphics)
{
    SetGraphicsState(graphics);
}

/* WHAT IT DOES: Asks for the graphics record.
 * HOW: A plain call whose result goes back by itself. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F4BF1 ff7 GetCondorGraphics */
void GetCondorGraphics(void)
{
    GetGraphicsState();
}

/* WHAT IT DOES: Asks the main loop to end.
 * HOW: A plain call. Nothing calls it.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005F4BFB ff7 EndCondorProgram */
void EndCondorProgram(GraphicsState *graphics)
{
    RequestProgramEnd(graphics);
}

/* WHAT IT DOES: Frees the graphics record.
 * HOW: A plain call. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F4C0C ff7 FreeCondorGraphics */
void FreeCondorGraphics(void)
{
    FreeGraphicsState();
}

/* WHAT IT DOES: Waits until the time of a frame has passed.
 * HOW: Reads the clock again and again until a 60th of a second has gone by since the start of
 *      the frame. When the frame took too long, it waits not at all, notes how much too long
 *      and sets the late flag. After a late frame it waits only for the time that is left once
 *      the delay is taken off.
 * Entry: the graphics record, which is not used.
 * Exit: nothing; the late flag and the delay are set. */
/* @implements 0x005F4C16 ff7 WaitForCondorFrame */
void WaitForCondorFrame(int graphics)
{
    int elapsedClock[2];
    double elapsedTicks[1];

    *(int *)elapsedTicks = 0;
    *(int *)((char *)elapsedTicks + 4) = 0;
    ReadClockCounter((int)condorPresentClock);
    SubtractClockTime((int)condorPresentClock, (int)condorFrameStart, (int)elapsedClock);
    elapsedTicks[0] = ClockTimeToDouble((ClockReading *)elapsedClock);
    if (!condorFrameIsLate) {
        if (elapsedTicks[0] <= condorTicksPerFrame) {
            while (elapsedTicks[0] < condorTicksPerFrame) {
                ReadClockCounter((int)condorPresentClock);
                SubtractClockTime((int)condorPresentClock, (int)condorFrameStart, (int)elapsedClock);
                elapsedTicks[0] = ClockTimeToDouble((ClockReading *)elapsedClock);
            }
            condorFrameIsLate = 0;
            *(int *)&condorLateTicks = 0;
            condorLateTicksHigh = 0;
        } else {
            condorLateTicks = elapsedTicks[0] - condorTicksPerFrame;
            condorFrameIsLate = 1;
        }
    } else {
        while (condorTicksPerFrame - condorLateTicks > elapsedTicks[0]) {
            ReadClockCounter((int)condorPresentClock);
            SubtractClockTime((int)condorPresentClock, (int)condorFrameStart, (int)elapsedClock);
            elapsedTicks[0] = ClockTimeToDouble((ClockReading *)elapsedClock);
        }
        condorFrameIsLate = 0;
        *(int *)&condorLateTicks = 0;
        condorLateTicksHigh = 0;
    }
}

/* WHAT IT DOES: Draws the frame of the fort battle, waits for its time and shows it.
 * HOW: When the frame before was late, one more step of the battle is run without showing it.
 *      Does nothing once the battle has ended. Nothing calls it; the main loop shows the
 *      picture itself.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005F4D64 ff7 ShowCondorFrame */
void ShowCondorFrame(GraphicsState *graphics)
{
    int request;

    if (fortRequest < 4) {
        DrawFortScene(graphics);
        if (!condorKeepsTime) {
            DoNothingWithCondorFrame((int)graphics);
        } else {
            if (!condorFrameIsLate) {
                DoNothingWithCondorFrame((int)graphics);
                condorFrameIsLate = 0;
            } else {
                WaitForCondorFrame((int)graphics);
                condorFrameIsLate = 0;
                ResetFortSheets(graphics);
                DoNothingForFortNumbers();
                ClearFortButtons();
                graphics->framesCounted += 1.0;
                ReadClockCounter((int)condorFrameStart);
                request = ControlFortBattle((PsxTurnMatrix *)&fortMapMatrix[0].turn, (int)fortCameraMatrix);
                RunFortRequest(request);
                if (fortRequest >= 4) {
                    return;
                }
                DrawFortScene(graphics);
                DoNothingWithCondorFrame((int)graphics);
            }
            WaitForCondorFrame((int)graphics);
        }
        FlipScreen(graphics);
        ResetFortSheets(graphics);
        DoNothingForFortNumbers();
        ClearFortButtons();
    }
}

/* WHAT IT DOES: Draws and shows a frame while the list of units at one place is open.
 * HOW: Draws, waits for the time of the frame, flips the screen and marks all sheets as unused.
 *      When the frame before was late, one more step is run without showing it: the buttons,
 *      the list, the animations and the panels.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005F4E81 ff7 ShowFortListFrame */
void ShowFortListFrame(GraphicsState *graphics)
{
    if (fortRequest < 4) {
        DrawFortScene(graphics);
        if (!condorKeepsTime) {
            DoNothingWithCondorFrame((int)graphics);
        } else {
            if (!condorFrameIsLate) {
                DoNothingWithCondorFrame((int)graphics);
                condorFrameIsLate = 0;
            } else {
                WaitForCondorFrame((int)graphics);
                condorFrameIsLate = 0;
                ResetFortSheets(graphics);
                DoNothingForFortNumbers();
                ClearFortButtons();
                graphics->framesCounted += 1.0;
                ReadClockCounter((int)condorFrameStart);
                ClearScreen(graphics);
                ControlFortBattle((PsxTurnMatrix *)&fortMapMatrix[0].turn, (int)fortCameraMatrix);
                BeginFortFrame();
                UpdateFortUnitList();
                AnimateFortUnits();
                DrawFortPanels();
                graphics->roundsCounted += 1.0;
                DrawFortScene(graphics);
                DoNothingWithCondorFrame((int)graphics);
            }
            WaitForCondorFrame((int)graphics);
        }
        FlipScreen(graphics);
        ResetFortSheets(graphics);
        DoNothingForFortNumbers();
        ClearFortButtons();
    }
}

/* WHAT IT DOES: Draws the frame of the fort battle and waits for its time.
 * HOW: Does not show the picture, as the main loop does that. When the frame before was late,
 *      one more step of the battle is run without showing it. Does nothing once the battle has
 *      ended.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005F4FB2 ff7 DrawCondorFrame */
void DrawCondorFrame(GraphicsState *graphics)
{
    int request;

    if (fortRequest < 4) {
        DrawFortScene(graphics);
        if (!condorKeepsTime) {
            DoNothingWithCondorFrame((int)graphics);
        } else {
            if (!condorFrameIsLate) {
                DoNothingWithCondorFrame((int)graphics);
                condorFrameIsLate = 0;
            } else {
                WaitForCondorFrame((int)graphics);
                condorFrameIsLate = 0;
                ResetFortSheets(graphics);
                DoNothingForFortNumbers();
                ClearFortButtons();
                ReadClockCounter((int)condorFrameStart);
                graphics->framesCounted += 1.0;
                request = ControlFortBattle((PsxTurnMatrix *)&fortMapMatrix[0].turn, (int)fortCameraMatrix);
                RunFortRequest(request);
                if (fortRequest >= 4) {
                    return;
                }
                DrawFortScene(graphics);
                DoNothingWithCondorFrame((int)graphics);
            }
            WaitForCondorFrame((int)graphics);
        }
        ResetFortSheets(graphics);
        DoNothingForFortNumbers();
        ClearFortButtons();
    }
}

/* WHAT IT DOES: Starts the random numbers.
 * HOW: Uses the number in the record, or the present time when it is 0. Nothing calls it.
 * Entry: the record with the number to start from.
 * Exit: nothing. */
/* @implements 0x005F50C3 ff7 SeedCondorRandom */
void SeedCondorRandom(CondorSeedSettings *seedSettings)
{
    int presentTime;

    if (seedSettings->randomSeed) {
        srand(seedSettings->randomSeed);
    } else {
        time((int)&presentTime);
        srand(presentTime);
    }
}

/* WHAT IT DOES: Makes a graphics record with the default settings.
 * HOW: A plain call. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F5103 ff7 CreateDefaultCondorGraphics */
void CreateDefaultCondorGraphics(void)
{
    NewDefaultGraphicsState();
}

/* WHAT IT DOES: Makes the graphics record for a fort battle that runs as a program of its own.
 * HOW: Passes its two values on. Nothing calls it.
 * Entry: two values that are not used in the end.
 * Exit: nothing. */
/* @implements 0x005F510D ff7 StartCondorGraphics */
void StartCondorGraphics(int unusedFirst, int unusedSecond)
{
    CreateCondorGraphics(unusedFirst, unusedSecond);
}

/* WHAT IT DOES: Adds a rectangle with a texture to a sprite.
 * HOW: Fills the four corners: upper left, lower left, upper right and lower right. All have
 *      the same colour and depth and no fog. Nothing calls it.
 * Entry: place and size on the screen, place and size in the picture, colour, palette, depth, a
 *        value that is not used, and the sprite.
 * Exit: nothing. */
/* @implements 0x005F5122 ff7 AddFortTexturedQuad */
void AddFortTexturedQuad(int screenX, int screenY, int screenWidth, int screenHeight, int sourceX, int sourceY, int sourceWidth, int sourceHeight, int colourArg, int palette, int depth, int unusedValue, DrawingList *sprite)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *corner2;
    ScreenVertex *upperLeft;

    if (ReserveSpritePrimitives(1, sprite)) {
        *sprite->currentPalette = palette;
        sprite->lastPalette = palette;
        upperLeft = sprite->currentVertices;
        upperLeft->x = (float)screenX;
        upperLeft->y = (float)screenY;
        upperLeft->z = depth;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = colourArg;
        upperLeft->specular = -0x1000000;
        *(float *)&upperLeft->u = (float)sourceX;
        *(float *)&upperLeft->v = (float)sourceY;
        corner2 = sprite->currentVertices + 1;
        corner2->x = (float)screenX;
        corner2->y = (float)screenY + (float)screenHeight;
        corner2->z = depth;
        corner2->rhw = 0x3f800000;
        corner2->colour = colourArg;
        corner2->specular = -0x1000000;
        *(float *)&corner2->u = (float)sourceX;
        *(float *)&corner2->v = (float)sourceY + (float)sourceHeight;
        curUpperRight = sprite->currentVertices + 2;
        curUpperRight->x = (float)screenX + (float)screenWidth;
        curUpperRight->y = (float)screenY;
        curUpperRight->z = depth;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = colourArg;
        curUpperRight->specular = -0x1000000;
        *(float *)&curUpperRight->u = (float)sourceX + (float)sourceWidth;
        *(float *)&curUpperRight->v = (float)sourceY;
        lowerRight = sprite->currentVertices + 3;
        lowerRight->x = (float)screenX + (float)screenWidth;
        lowerRight->y = (float)screenY + (float)screenHeight;
        lowerRight->z = depth;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = colourArg;
        lowerRight->specular = -0x1000000;
        *(float *)&lowerRight->u = (float)sourceX + (float)sourceWidth;
        *(float *)&lowerRight->v = (float)sourceY + (float)sourceHeight;
    }
}

/* WHAT IT DOES: Hands a matrix over as the camera.
 * HOW: Passes on the address of its own second parameter and not the matrix itself. Nothing
 *      calls it.
 * Entry: the graphics record and the matrix.
 * Exit: always 1. */
/* @implements 0x005F52BF ff7 SetCondorCamera */
int SetCondorCamera(GraphicsState *graphics, int cameraMatrix)
{
    SetCameraMatrix((int)&cameraMatrix, graphics);
    return 1;
}

/* WHAT IT DOES: Loads the animated model of a list of animations unless it is loaded already.
 * HOW: Loads it with the default options and the given blend mode and stores it in the list.
 *      Nothing calls it.
 * Entry: the graphics record, the list of animations and the blend mode.
 * Exit: 1, or 0 without a list. */
/* @implements 0x005F52D9 ff7 LoadCondorAnimatedModel */
int LoadCondorAnimatedModel(GraphicsState *graphics, ModelAnimationList *animationList, int blendMode)
{
    GraphicsLoadOptions *loadOptions;
    int curFrameRate;
    int firstAnimation;
    AnimatedModel *animatedModelHere;
    int optionStore[29];

    if (!animationList) {
        return 0;
    }
    animatedModelHere = (AnimatedModel *)animationList->animatedModel;
    if (!animatedModelHere) {
        loadOptions = (GraphicsLoadOptions *)optionStore;
        InitLoadOptions(loadOptions);
        SetLoadBlendMode(blendMode, loadOptions);
        firstAnimation = 0;
        curFrameRate = animationList->frameRate;
        animatedModelHere = LoadAnimatedModel(curFrameRate, firstAnimation, animationList, loadOptions, graphics);
        if (animatedModelHere) {
            animationList->animatedModel = (int)animatedModelHere;
        }
    }
    return 1;
}

/* WHAT IT DOES: Loads a skeleton with its models and shows all its parts.
 * HOW: Reads the skeleton from the default place, prepares it and switches its parts on.
 * Entry: the name of the skeleton, the folder of its models, the options for loading and the
 *        graphics record.
 * Exit: the skeleton, or 0 when it cannot be loaded. */
/* @implements 0x005F5373 ff7 LoadCondorSkeleton */
int LoadCondorSkeleton(int skeletonName, int modelFolder, int loadOptions, GraphicsState *graphics)
{
    int skeletonFolder;
    Skeleton *skeleton;

    skeletonFolder = 0;
    skeleton = (Skeleton *)LoadSkeletonByName(skeletonFolder, skeletonName);
    if (skeleton) {
        PrepareSkeleton(modelFolder, (int)skeleton, loadOptions, (int)graphics);
        ShowSkeleton(1, (int)skeleton);
    }
    return (int)skeleton;
}

/* WHAT IT DOES: Makes an animated model from a skeleton and gives it an animation.
 * HOW: Starts the animation at its first frame and leaves the frames to the caller.
 * Entry: the frame rate, the skeleton, the graphics record and the animation.
 * Exit: the animated model, or 0. */
/* @implements 0x005F53C6 ff7 CreateCondorAnimatedModel */
AnimatedModel *CreateCondorAnimatedModel(int frameRate, int skeleton, GraphicsState *graphics, SkeletonAnimation *animation)
{
    AnimatedModel *animatedModel;

    animatedModel = CreateAnimatedModel(frameRate, 0, skeleton, graphics);
    if (animatedModel) {
        SetCondorAnimation(0, animation, animatedModel);
        animatedModel->catchesUpFrames = 0;
    }
    return animatedModel;
}

/* WHAT IT DOES: Turns an animation text file into a binary one and loads that.
 * HOW: The binary file gets the same name with the ending .a. Nothing calls it.
 * Entry: the path of the text file.
 * Exit: the animation, or 0 when it cannot be made. */
/* @implements 0x005F540C ff7 LoadCondorAnimation */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
SkeletonAnimation *LoadCondorAnimation(int textPath)
{
    int driveName;
    int nameText[64];
    int folderName[64];
    int ending[64];
    int outputPath[64];
    SkeletonAnimation *animation;

    animation = 0;
    _splitpath(textPath, (int)&driveName, (int)folderName, (int)nameText, (int)ending);
    strcpy((char *)ending, (const char *)condorAnimationEnding);
    strcpy((char *)outputPath, (const char *)&driveName);
    strcat((char *)outputPath, (const char *)folderName);
    strcat((char *)outputPath, (const char *)nameText);
    strcat((char *)outputPath, (const char *)ending);
    if (ConvertAnimationText((PathBuffer *)textPath, outputPath)) {
        animation = LoadAnimationByName(outputPath);
    }
    return animation;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives an animated model an animation.
 * HOW: A plain call that passes its three arguments on. Each empty if (0) is a test the
 *      compiler left out: no code of it is left, only a gap in the order the registers are
 *      used.
 * Entry: a value that is passed on and not used there, the animation and the animated model.
 * Exit: nothing. */
/* @implements 0x005F556A ff7 SetCondorAnimation */
void SetCondorAnimation(int unusedValue, SkeletonAnimation *animation, AnimatedModel *animatedModel)
{
    if (0) {
        /* left out by the compiler */
    }
    SetModelAnimation(unusedValue, animation, animatedModel);
}

/* WHAT IT DOES: Loads a skeleton and makes an animated model of it with an animation.
 * HOW: Makes the model only when the skeleton could be loaded. Nothing calls it.
 * Entry: the frame rate, the animation, the options for loading, the graphics record, the name
 *        of the skeleton and the folder of its models.
 * Exit: the animated model, or 0. */
/* @implements 0x005F5583 ff7 LoadCondorModelWithAnimation */
AnimatedModel *LoadCondorModelWithAnimation(int frameRate, SkeletonAnimation *animation, int loadOptions, GraphicsState *graphics, int skeletonName, int modelFolder)
{
    int skeleton;
    AnimatedModel *animatedModel;

    animatedModel = 0;
    skeleton = LoadCondorSkeleton(skeletonName, modelFolder, loadOptions, graphics);
    if (skeleton) {
        animatedModel = CreateCondorAnimatedModel(frameRate, skeleton, graphics, animation);
    }
    return animatedModel;
}

/* WHAT IT DOES: Turns a matrix of the PSX into one of floats.
 * HOW: A plain call; the move goes into the fourth column. Nothing calls it.
 * Entry: the matrix and the place for the result.
 * Exit: nothing. */
/* @implements 0x005F55D3 ff7 ConvertCondorMatrix */
void ConvertCondorMatrix(PsxTurnMatrix *psxMatrix, Matrix4 *floatMatrix)
{
    PsxMatrixToFloatColumns(psxMatrix, floatMatrix);
}

/* WHAT IT DOES: Empties all sheets so that the next frame can be collected.
 * HOW: Empties the eight pictures of the map, each of the 13 sheets that was drawn with, and
 *      each used part of the large sheets. Then it starts the pools of the graphics record
 *      anew.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005F55E8 ff7 ResetFortSheets */
void ResetFortSheets(GraphicsState *graphics)
{
    u16 part;
    u16 sheet;

    for (sheet = 0; sheet < 8; sheet++) {
        ResetSprite((DrawingList *)fortMapPictures[sheet].graphic);
        fortMapPictures[sheet].isUsed = 0;
    }
    for (sheet = 0; sheet < 13; sheet++) {
        if (fortSheets[sheet].isUsed) {
            ResetSprite(fortSheets[sheet].graphic);
            fortSheets[sheet].isUsed = 0;
        }
    }
    for (sheet = 0; sheet < 7; sheet++) {
        if (fortLargeSheets[sheet].isLoaded) {
            for (part = 0; part < 4; part++) {
                if (*(int *)((char *)fortLargeSheets + sheet * 56 + part * 12 + 4)) {
                    ResetSprite((DrawingList *)*(int *)((char *)fortLargeSheets + sheet * 56 + part * 12));
                    *(int *)((char *)fortLargeSheets + sheet * 56 + part * 12 + 4) = 0;
                }
            }
        }
    }
    ResetInstancePool(graphics);
    ResetSpritePools(graphics);
}

/* WHAT IT DOES: Draws all that was collected for a frame of the fort battle.
 * HOW: Draws nothing when the frame before was late, or while the help is shown. First comes
 *      the map without depth, then the units, the ring of units and the sheets of the first
 *      pass, then in a second pass the blended sheets. Notes the time it took in the record of
 *      the drawing times.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005F5798 ff7 DrawFortScene */
void DrawFortScene(GraphicsState *graphics)
{
    u16 quarter;
    u16 index;
    int startClock[2];
    int endClock[2];

    if (condorFrameIsLate) {
    } else {
        ReadClockCounter((int)startClock);
        if (fortState == 14) {
        } else {
            BeginScene(0, graphics);
            SetRenderFeature(2, 0, graphics);
            SetRenderFeature(16, 0, graphics);
            for (index = 0; index < 8; index++) {
                if (fortMapPictures[index].isUsed) {
                    DrawSpriteBlocks((DrawingList *)fortMapPictures[index].graphic, graphics);
                }
            }
            SetRenderFeature(16, 1, graphics);
            SetRenderFeature(2, 1, graphics);
            DrawFortUnits(graphics, fortDrawBuffer);
            fortDrawDepth = 0;
            DrawHireWheel(graphics, fortDrawBuffer);
            SetRenderFeature(2, 0, graphics);
            for (index = 0; index < 13; index++) {
                if (!fortSheets[index].drawPass && (fortSheets[index].isUsed && fortSheets[index].graphic)) {
                    DrawSprite((int)fortSheets[index].graphic, graphics);
                }
            }
            for (index = 0; index < 7; index++) {
                if (fortLargeSheets[index].isLoaded && !fortLargeSheets[index].drawPass) {
                    for (quarter = 0; quarter < 4; quarter++) {
                        if (*(int *)((char *)fortLargeSheets + index * 56 + quarter * 12 + 4)) {
                            DrawSprite(*(int *)((char *)fortLargeSheets + index * 56 + quarter * 12), graphics);
                        }
                    }
                }
            }
            StartDrawPass(1, graphics);
            SetRenderFeature(2, 0, graphics);
            for (index = 0; index < 13; index++) {
                if (fortSheets[index].drawPass == 1 && (fortSheets[index].isUsed && fortSheets[index].graphic)) {
                    DrawSprite((int)fortSheets[index].graphic, graphics);
                }
            }
            for (index = 0; index < 7; index++) {
                if (fortLargeSheets[index].isLoaded && fortLargeSheets[index].drawPass == 1) {
                    for (quarter = 0; quarter < 4; quarter++) {
                        if (*(int *)((char *)fortLargeSheets + index * 56 + quarter * 12 + 4)) {
                            DrawSprite(*(int *)((char *)fortLargeSheets + index * 56 + quarter * 12), graphics);
                        }
                    }
                }
            }
            EndScene(graphics);
            ReadClockCounter((int)endClock);
            if (graphics->drawStats) {
                SubtractClockTime((int)endClock, (int)startClock, (int)graphics->drawStats + 160);
            }
        }
    }
}
