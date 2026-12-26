#include "game.h"

/* WHAT IT DOES: Sets the graphics record that the program uses.
 * HOW: Hands the record on.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0076FE40 ff7 SetRaceGraphicsState */
void SetRaceGraphicsState(GraphicsState *graphics)
{
    SetGraphicsState(graphics);
}

/* WHAT IT DOES: Asks for the graphics record.
 * HOW: Hands the answer on in the register, though the routine is written as one that returns
 *      nothing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076FE51 ff7 FetchRaceGraphicsState */
void FetchRaceGraphicsState(void)
{
    GetGraphicsState();
}

/* WHAT IT DOES: Asks the program to end.
 * HOW: Hands the request on.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0076FE5B ff7 EndRaceProgram */
void EndRaceProgram(GraphicsState *graphics)
{
    RequestProgramEnd(graphics);
}

/* WHAT IT DOES: Frees the graphics record.
 * HOW: Hands the work on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076FE6C ff7 FreeRaceGraphicsState */
void FreeRaceGraphicsState(void)
{
    FreeGraphicsState();
}

/* WHAT IT DOES: Holds the race at thirty frames a second.
 * HOW: Measures the time since the start of the frame. When it is short of a thirtieth of a
 *      second it waits for the rest. When it is over, it keeps the lag and marks the frame as
 *      late; the next frame is then run without a picture and waits only until the lag is made
 *      up.
 * Entry: the graphics record, which is not used.
 * Exit: nothing; the mark for a late frame and the lag are set. */
/* @implements 0x0076FE76 ff7 WaitForRaceFrame */
void WaitForRaceFrame(int graphics)
{
    int elapsed[2];
    double ticks[1];

    *(int *)ticks = 0;
    *(int *)((char *)ticks + 4) = 0;
    ReadClockCounter((int)raceClockNow);
    SubtractClockTime((int)raceClockNow, (int)&raceFrameStart, (int)elapsed);
    ticks[0] = ClockTimeToDouble((ClockReading *)elapsed);
    if (!raceFrameLate) {
        if (ticks[0] <= raceTicksPerFrame) {
            while (ticks[0] < raceTicksPerFrame) {
                ReadClockCounter((int)raceClockNow);
                SubtractClockTime((int)raceClockNow, (int)&raceFrameStart, (int)elapsed);
                ticks[0] = ClockTimeToDouble((ClockReading *)elapsed);
            }
            raceFrameLate = 0;
            *(int *)&raceLag = 0;
            raceLagHigh = 0;
        } else {
            raceLag = ticks[0] - raceTicksPerFrame;
            raceFrameLate = 1;
        }
    } else {
        while (raceTicksPerFrame - raceLag > ticks[0]) {
            ReadClockCounter((int)raceClockNow);
            SubtractClockTime((int)raceClockNow, (int)&raceFrameStart, (int)elapsed);
            ticks[0] = ClockTimeToDouble((ClockReading *)elapsed);
        }
        raceFrameLate = 0;
        *(int *)&raceLag = 0;
        raceLagHigh = 0;
    }
}

/* WHAT IT DOES: Ends a frame of the race and makes everything ready for the next.
 * HOW: Waits for the end of the frame, clears the lists of drawings, the marks of the shown
 *      models and the buttons. When the frame before was late, one more frame is run without a
 *      picture first and counted.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0076FFC4 ff7 FinishRaceFrame */
void FinishRaceFrame(GraphicsState *graphics)
{
    int model;

    raceClearedByte = 0;
    if (!raceKeepsPace) {
        DrawRaceDebugInfo((int)graphics);
    } else {
        if (!raceFrameLate) {
            DrawRaceDebugInfo((int)graphics);
            raceFrameLate = 0;
        } else {
            WaitForRaceFrame((int)graphics);
            raceFrameLate = 0;
            ClearRaceDrawings(graphics);
            for (model = 0; model < raceModelCount; model++) {
                raceModels[model].shown = 0;
            }
            ClearRaceButtons();
            graphics->framesCounted += 1.0;
            raceFrameStart = 0;
            RunLateRaceFrame(graphics);
            if (raceLeaves) {
                return;
            }
            DrawRaceDebugInfo((int)graphics);
        }
        WaitForRaceFrame((int)graphics);
    }
    ClearRaceDrawings(graphics);
    for (model = 0; model < raceModelCount; model++) {
        raceModels[model].shown = 0;
    }
    ClearRaceButtons();
    raceFrameStart = 0;
}

/* WHAT IT DOES: Starts the random numbers.
 * HOW: Takes the start value from the graphics record, or the time when it is 0.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00770109 ff7 SeedRaceRandom */
void SeedRaceRandom(RandomSeedOwner *graphics)
{
    int now;

    if (graphics->randomSeed) {
        srand(graphics->randomSeed);
    } else {
        time((int)&now);
        srand(now);
    }
}

/* WHAT IT DOES: Makes a graphics record with the default settings.
 * HOW: Hands the work on; the record is not kept.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00770149 ff7 CreateRaceGraphicsState */
void CreateRaceGraphicsState(void)
{
    NewDefaultGraphicsState();
}

/* WHAT IT DOES: Prepares the graphics for a race that runs as a program of its own.
 * HOW: Hands both values on.
 * Entry: two values that are not used.
 * Exit: nothing. */
/* @implements 0x00770153 ff7 StartStandaloneRace */
void StartStandaloneRace(int unusedFirst, int unusedSecond)
{
    SetUpStandaloneRace(unusedFirst, unusedSecond);
}

/* WHAT IT DOES: Sets three values that lie one after the other in a record.
 * HOW: Does nothing when there is no record; what the values mean there is not known.
 * Entry: the record and the three values.
 * Exit: nothing. */
/* @implements 0x00770168 ff7 SetPlacedDrawing */
void SetPlacedDrawing(PlacedDrawing *drawing, int firstValue, int secondValue, int thirdValue)
{
    if (drawing) {
        drawing->x = firstValue;
        drawing->y = secondValue;
        drawing->z = thirdValue;
    }
}

/* WHAT IT DOES: Sets the camera matrix of the graphics record.
 * HOW: Takes the matrix straight from the stack, where the caller has put it as a value.
 * Entry: the graphics record and the matrix.
 * Exit: always 1. */
/* @implements 0x0077018E ff7 SetRaceCameraMatrix */
int SetRaceCameraMatrix(GraphicsState *graphics, int matrix)
{
    SetCameraMatrix((int)&matrix, graphics);
    return 1;
}

/* WHAT IT DOES: Loads the animated model of a list of files, unless it is there already.
 * HOW: Fills the options with the blend kind and loads the model with the frame rate of the
 *      list.
 * Entry: the graphics record, the list of files and the blend kind.
 * Exit: 1, or 0 when there is no list. */
/* @implements 0x007701A8 ff7 LoadRaceAnimatedModel */
int LoadRaceAnimatedModel(GraphicsState *graphics, ModelAnimationList *files, int blendMode)
{
    GraphicsLoadOptions *loadOptions;
    int curFrameRate;
    int firstFlags;
    AnimatedModel *model;
    int optionsMemory[29];

    if (!files) {
        return 0;
    }
    model = (AnimatedModel *)files->animatedModel;
    if (!model) {
        loadOptions = (GraphicsLoadOptions *)optionsMemory;
        InitLoadOptions(loadOptions);
        SetLoadBlendMode(blendMode, loadOptions);
        firstFlags = 0;
        curFrameRate = files->frameRate;
        model = LoadAnimatedModel(curFrameRate, firstFlags, files, loadOptions, graphics);
        if (model) {
            files->animatedModel = (int)model;
        }
    }
    return 1;
}

/* WHAT IT DOES: Loads a skeleton with the parts of its bones.
 * HOW: Reads it as a single file or from the archive, then prepares its bones and switches all
 *      parts on.
 * Entry: the name of the file, the folder of the parts, the options and the graphics record.
 * Exit: the skeleton, or 0. */
/* @implements 0x00770242 ff7 LoadRaceSkeleton */
int LoadRaceSkeleton(int skeletonName, int folder, GraphicsLoadOptions *options, GraphicsState *graphics)
{
    int skeletonFlags;
    Skeleton *skeleton;

    skeletonFlags = 0;
    if (!raceUsesArchive) {
        skeleton = (Skeleton *)LoadSkeletonByName(skeletonFlags, skeletonName);
    } else {
        skeleton = (Skeleton *)LoadSkeletonText((int)options + 64, skeletonFlags, skeletonName);
    }
    if (skeleton) {
        PrepareSkeleton(folder, (int)skeleton, (int)options, (int)graphics);
        ShowSkeleton(1, (int)skeleton);
    }
    return (int)skeleton;
}

/* WHAT IT DOES: Makes an animated model of a skeleton and gives it an animation.
 * HOW: The race sets the frame itself, so the model is told not to go on by itself.
 * Entry: the frame rate, the skeleton, the graphics record and the animation.
 * Exit: the animated model, or 0. */
/* @implements 0x007702BA ff7 CreateRaceAnimatedModel */
AnimatedModel *CreateRaceAnimatedModel(int frameRate, int skeleton, GraphicsState *graphics, SkeletonAnimation *animation)
{
    AnimatedModel *model;

    model = CreateAnimatedModel(frameRate, 0, skeleton, graphics);
    if (model) {
        GiveModelAnimation(0, animation, model);
        model->catchesUpFrames = 0;
    }
    return model;
}

/* WHAT IT DOES: Loads an animation of a model of the race.
 * HOW: Changes the ending of the name to .a, has the text file turned into the binary one, and
 *      reads that as a single file or from the archive.
 * Entry: the options for loading and the name of the file.
 * Exit: the animation, or 0. */
/* @implements 0x00770300 ff7 LoadRaceAnimation */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
SkeletonAnimation *LoadRaceAnimation(GraphicsLoadOptions *options, PathBuffer *fileName)
{
    int drive;
    int namePart[64];
    int folderPart[64];
    int ending[64];
    int curBinaryPath[64];
    SkeletonAnimation *animation;

    animation = 0;
    _splitpath((int)fileName, (int)&drive, (int)folderPart, (int)namePart, (int)ending);
    strcpy((char *)ending, (const char *)".a");
    strcpy((char *)curBinaryPath, (const char *)&drive);
    strcat((char *)curBinaryPath, (const char *)folderPart);
    strcat((char *)curBinaryPath, (const char *)namePart);
    strcat((char *)curBinaryPath, (const char *)ending);
    if (ConvertAnimationText(fileName, curBinaryPath)) {
        if (!raceUsesArchive) {
            animation = LoadAnimationByName(curBinaryPath);
        } else {
            animation = LoadAnimation((GraphicsLoadOptions *)((int)options + 64), curBinaryPath);
        }
    }
    return animation;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives an animated model an animation.
 * HOW: Starts it from the first frame; the first value is not used.
 * Entry: a value that is not used, the animation and the animated model.
 * Exit: nothing. */
/* @implements 0x00770482 ff7 GiveModelAnimation */
void GiveModelAnimation(int unusedValue, SkeletonAnimation *animation, AnimatedModel *model)
{
    SetModelAnimation(1, animation, model);
}

/* WHAT IT DOES: Loads a skeleton and makes an animated model of it.
 * HOW: Does both steps one after the other.
 * Entry: the frame rate, the first animation, the options, the graphics record, the name of the
 *        skeleton and the folder of the parts.
 * Exit: the animated model, or 0. */
/* @implements 0x00770499 ff7 LoadRaceModel */
AnimatedModel *LoadRaceModel(int frameRate, SkeletonAnimation *animation, GraphicsLoadOptions *options, GraphicsState *graphics, int skeletonName, int folder)
{
    int skeleton;
    AnimatedModel *model;

    model = 0;
    skeleton = LoadRaceSkeleton(skeletonName, folder, options, graphics);
    if (skeleton) {
        model = CreateRaceAnimatedModel(frameRate, skeleton, graphics, animation);
    }
    return model;
}

/* WHAT IT DOES: Lets a model of the race play one of its animations.
 * HOW: Does nothing when there is no such animation. Notes the number twice and the length of
 *      the animation.
 * Entry: the model and the number of the animation.
 * Exit: 1, or 0 when it was not possible. */
/* @implements 0x007704E9 ff7 SelectRaceModelAnimation */
int SelectRaceModelAnimation(RaceModel *raceModel, int animation)
{
    if (!raceModel) {
        return 0;
    }
    if (animation >= raceModel->animationCount) {
        return 0;
    }
    GiveModelAnimation(0, (SkeletonAnimation *)raceModel->animations[animation], raceModel->animatedModel);
    raceModel->lastAnimation = animation;
    raceModel->animation = animation;
    raceModel->frameCount = raceModel->animatedModel->frameCount;
    return 1;
}

/* WHAT IT DOES: Puts a picture as a plain rectangle into its sprite.
 * HOW: Brings the place from the 320 by 240 layout to the screen and marks the sprite as used
 *      and made of rectangles.
 * Entry: the picture.
 * Exit: nothing. */
/* @implements 0x00770552 ff7 DrawTexturedRacePicture */
void DrawTexturedRacePicture(RaceTexturedPicture *picture)
{
    AddTexturedRect(raceScreenLeft + picture->x0 * raceScreenScale, raceScreenTop + picture->y0 * raceScreenScale + raceScreenMargin, picture->width * raceScreenScale, picture->height * raceScreenScale, picture->sourceX, picture->sourceY, picture->width, picture->height, picture->palette, picture->depth, 0x3f800000, (DrawingList *)raceSprites[picture->sprite].drawings);
    raceSprites[picture->sprite].used = 1;
    raceSprites[picture->sprite].holdsRects = 1;
}

/* WHAT IT DOES: Puts a picture into its sprite with its own place in the texture.
 * HOW: Fills the four corners by hand: place on the screen, depth, half bright white and the
 *      place in the texture. Marks the sprite as used and made of free corners.
 * Entry: the picture.
 * Exit: nothing. */
/* @implements 0x00770619 ff7 DrawRacePicture */
void DrawRacePicture(RacePicture *picture)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;

    if (ReserveSpritePrimitives(1, (DrawingList *)raceSprites[picture->sprite].drawings)) {
        *(u8 *)*(int *)((char *)raceSprites[picture->sprite].drawings + 120) = picture->palette;
        *(int *)((char *)raceSprites[picture->sprite].drawings + 124) = picture->palette;
        upperLeft = (ScreenVertex *)*(int *)((char *)raceSprites[picture->sprite].drawings + 112);
        upperLeft->x = (float)(raceScreenLeft + picture->x0 * raceScreenScale);
        upperLeft->y = (float)(raceScreenTop + picture->y0 * raceScreenScale + raceScreenMargin);
        upperLeft->z = picture->depth;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = -0x7f000001;
        upperLeft->specular = -0x1000000;
        upperLeft->u = *(int *)((char *)picture + 12);
        upperLeft->v = *(int *)((char *)picture + 16);
        cornerB = (ScreenVertex *)(*(int *)((char *)raceSprites[picture->sprite].drawings + 112) + 32);
        cornerB->x = (float)(raceScreenLeft + picture->x0 * raceScreenScale);
        cornerB->y = (float)(raceScreenTop + picture->y0 * raceScreenScale + picture->height * raceScreenScale + raceScreenMargin);
        cornerB->z = picture->depth;
        cornerB->rhw = 0x3f800000;
        cornerB->colour = -0x7f000001;
        cornerB->specular = -0x1000000;
        cornerB->u = *(int *)((char *)picture + 12);
        *(float *)&cornerB->v = *(float *)&picture->sourceV + *(float *)&picture->sourceHeight;
        curUpperRight = (ScreenVertex *)(*(int *)((char *)raceSprites[picture->sprite].drawings + 112) + 64);
        curUpperRight->x = (float)(raceScreenLeft + picture->x0 * raceScreenScale + picture->width * raceScreenScale);
        curUpperRight->y = (float)(raceScreenTop + picture->y0 * raceScreenScale + raceScreenMargin);
        curUpperRight->z = picture->depth;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = -0x7f000001;
        curUpperRight->specular = -0x1000000;
        *(float *)&curUpperRight->u = *(float *)&picture->sourceU + *(float *)&picture->sourceWidth;
        curUpperRight->v = *(int *)((char *)picture + 16);
        lowerRight = (ScreenVertex *)(*(int *)((char *)raceSprites[picture->sprite].drawings + 112) + 96);
        lowerRight->x = (float)(raceScreenLeft + picture->x0 * raceScreenScale + picture->width * raceScreenScale);
        lowerRight->y = (float)(raceScreenTop + picture->y0 * raceScreenScale + picture->height * raceScreenScale + raceScreenMargin);
        lowerRight->z = picture->depth;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = -0x7f000001;
        lowerRight->specular = -0x1000000;
        *(float *)&lowerRight->u = *(float *)&picture->sourceU + *(float *)&picture->sourceWidth;
        *(float *)&lowerRight->v = *(float *)&picture->sourceV + *(float *)&picture->sourceHeight;
        raceSprites[picture->sprite].used = 1;
    }
    raceSprites[picture->sprite].holdsRects = 0;
}

/* WHAT IT DOES: Puts a rectangle in one colour into its sprite.
 * HOW: Joins the three parts of the colour with a transparency of 128, brings the place to the
 *      screen, and marks the sprite as used and made of rectangles.
 * Entry: the picture.
 * Exit: nothing. */
/* @implements 0x00770980 ff7 DrawPlainRacePicture */
void DrawPlainRacePicture(RaceRectPicture *picture)
{
    int colour;

    colour = picture->red << 16 | ~0x7fffffff | picture->green * 256 | picture->blue;
    AddPlainRect(raceScreenLeft + *(u16 *)&picture->x0 * raceScreenScale, raceScreenTop + picture->y0 * raceScreenScale + raceScreenMargin, picture->width * raceScreenScale, picture->height * raceScreenScale, colour, 0, picture->depth, (DrawingList *)raceSprites[picture->sprite].drawings);
    raceSprites[picture->sprite].used = 1;
    raceSprites[picture->sprite].holdsRects = 1;
}

/* WHAT IT DOES: Puts a picture with four free corners into its sprite; the turning betting
 *      cards are drawn so.
 * HOW: Doubles the three parts of the colour up to 255, then fills the four corners with place,
 *      depth, colour and place in the texture.
 * Entry: the picture.
 * Exit: nothing. */
/* @implements 0x00770A4F ff7 DrawCornerRacePicture */
void DrawCornerRacePicture(RaceCornerPicture *picture)
{
    ScreenVertex *cornerFour;
    ScreenVertex *cornerTwo;
    ScreenVertex *cornerB;
    ScreenVertex *cornerA;
    int greenPart;
    int colourVar;
    int oneRedPart;
    int blueHeld;

    if (ReserveSpritePrimitives(1, (DrawingList *)raceSprites[picture->sprite].drawings)) {
        oneRedPart = picture->red * 2;
        if (oneRedPart > 255) {
            oneRedPart = 255;
        }
        greenPart = picture->green * 2;
        if (greenPart > 255) {
            greenPart = 255;
        }
        blueHeld = picture->blue * 2;
        if (blueHeld > 255) {
            blueHeld = 255;
        }
        colourVar = oneRedPart << 16 | ~0x7fffffff | greenPart * 256 | blueHeld;
        *(u8 *)*(int *)((char *)raceSprites[picture->sprite].drawings + 120) = picture->palette;
        *(int *)((char *)raceSprites[picture->sprite].drawings + 124) = picture->palette;
        cornerA = (ScreenVertex *)*(int *)((char *)raceSprites[picture->sprite].drawings + 112);
        cornerA->x = (float)(raceScreenLeft + picture->x0 * raceScreenScale);
        cornerA->y = (float)(raceScreenTop + picture->y0 * raceScreenScale) + (float)raceScreenMargin;
        cornerA->z = picture->depth;
        cornerA->rhw = 0x3f800000;
        cornerA->colour = colourVar;
        cornerA->specular = -0x1000000;
        cornerA->u = *(int *)((char *)picture + 12);
        cornerA->v = *(int *)((char *)picture + 16);
        cornerB = (ScreenVertex *)(*(int *)((char *)raceSprites[picture->sprite].drawings + 112) + 32);
        cornerB->x = (float)(raceScreenLeft + picture->x2 * raceScreenScale);
        cornerB->y = (float)(raceScreenTop + picture->y2 * raceScreenScale) + (float)raceScreenMargin;
        cornerB->z = picture->depth;
        cornerB->rhw = 0x3f800000;
        cornerB->colour = colourVar;
        cornerB->specular = -0x1000000;
        cornerB->u = *(int *)((char *)picture + 12);
        *(float *)&cornerB->v = picture->sourceV + picture->sourceHeight;
        cornerTwo = (ScreenVertex *)(*(int *)((char *)raceSprites[picture->sprite].drawings + 112) + 64);
        cornerTwo->x = (float)(raceScreenLeft + picture->x1 * raceScreenScale);
        cornerTwo->y = (float)(raceScreenTop + picture->y1 * raceScreenScale) + (float)raceScreenMargin;
        cornerTwo->z = picture->depth;
        cornerTwo->rhw = 0x3f800000;
        cornerTwo->colour = colourVar;
        cornerTwo->specular = -0x1000000;
        *(float *)&cornerTwo->u = picture->sourceU + picture->sourceWidth;
        cornerTwo->v = *(int *)((char *)picture + 16);
        cornerFour = (ScreenVertex *)(*(int *)((char *)raceSprites[picture->sprite].drawings + 112) + 96);
        cornerFour->x = (float)(raceScreenLeft + picture->x3 * raceScreenScale);
        cornerFour->y = (float)(raceScreenTop + picture->y3 * raceScreenScale) + (float)raceScreenMargin;
        cornerFour->z = picture->depth;
        cornerFour->rhw = 0x3f800000;
        cornerFour->colour = colourVar;
        cornerFour->specular = -0x1000000;
        *(float *)&cornerFour->u = picture->sourceU + picture->sourceWidth;
        *(float *)&cornerFour->v = picture->sourceV + picture->sourceHeight;
        raceSprites[picture->sprite].used = 1;
        raceSprites[picture->sprite].holdsRects = 0;
    }
}

/* WHAT IT DOES: Lays a half transparent grey over a betting card that is not bright.
 * HOW: Only for a card that is not at its full brightness and has its full width, less two
 *      points. The shade is smaller than the card by a few points. Used with the software
 *      driver, which does not tint the card.
 * Entry: the picture of the card.
 * Exit: nothing. */
/* @implements 0x00770DE5 ff7 DrawCardShade */
void DrawCardShade(RaceCardShadePicture *picture)
{
    int greenNow;
    u8 shade[4];
    int redPart;
    int bluePart;

    redPart = picture->red * 2;
    if (redPart > 255) {
        redPart = 255;
    }
    greenNow = picture->green * 2;
    if (greenNow > 255) {
        greenNow = 255;
    }
    bluePart = picture->blue * 2;
    if (bluePart > 255) {
        bluePart = 255;
    }
    if (redPart == 255 && (greenNow == 255 && bluePart == 255)) {
        return;
    }
    if (picture->x1 - picture->x0 != picture->width - 2) {
        return;
    }
    if (ReserveSpritePrimitives(1, (DrawingList *)cardShadeSprite)) {
        shade[0] = 64;
        shade[1] = 64;
        shade[2] = 64;
        shade[3] = 128;
        AddPlainRect(raceScreenLeft + (picture->x0 + 2) * raceScreenScale, raceScreenTop + (picture->y0 + 2) * raceScreenScale + raceScreenMargin, (picture->width - 7) * raceScreenScale, (picture->height - 7) * raceScreenScale, *(int *)shade, 0, 0x3b83126f, (DrawingList *)cardShadeSprite);
        cardShadeUsed = 1;
    }
}

/* WHAT IT DOES: Puts a picture that stands in the course into its sprite.
 * HOW: Fills the four corners from the places that were worked out on the screen, with one
 *      depth, and marks the picture as used.
 * Entry: the picture.
 * Exit: nothing. */
/* @implements 0x00770F39 ff7 DrawSceneryPicture */
void DrawSceneryPicture(ScenerySprite *picture)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;
    int unusedNow[4];

    if (ReserveSpritePrimitives(1, picture->drawings)) {
        *picture->drawings->currentPalette = picture->palette;
        picture->drawings->lastPalette = picture->palette;
        upperLeft = picture->drawings->currentVertices;
        upperLeft->x = (float)(raceScreenLeft + picture->x0 * raceScreenScale);
        upperLeft->y = (float)picture->y0 * (float)raceScreenScale + (float)raceScreenTop + (float)raceScreenMargin;
        upperLeft->z = *(int *)((char *)picture + 52);
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = -0x5f000001;
        upperLeft->specular = -0x1000000;
        upperLeft->u = picture->u0;
        upperLeft->v = picture->v0;
        cornerB = picture->drawings->currentVertices + 1;
        cornerB->x = (float)(raceScreenLeft + picture->x2 * raceScreenScale);
        cornerB->y = (float)picture->y2 * (float)raceScreenScale + (float)raceScreenTop + (float)raceScreenMargin;
        cornerB->z = *(int *)((char *)picture + 52);
        cornerB->rhw = 0x3f800000;
        cornerB->colour = -0x5f000001;
        cornerB->specular = -0x1000000;
        cornerB->u = picture->u2;
        cornerB->v = picture->v2;
        curUpperRight = picture->drawings->currentVertices + 2;
        curUpperRight->x = (float)(raceScreenLeft + picture->x1 * raceScreenScale);
        curUpperRight->y = (float)picture->y1 * (float)raceScreenScale + (float)raceScreenTop + (float)raceScreenMargin;
        curUpperRight->z = *(int *)((char *)picture + 52);
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = -0x5f000001;
        curUpperRight->specular = -0x1000000;
        curUpperRight->u = picture->u1;
        curUpperRight->v = picture->v1;
        lowerRight = picture->drawings->currentVertices + 3;
        lowerRight->x = (float)(raceScreenLeft + picture->x3 * raceScreenScale);
        lowerRight->y = (float)picture->y3 * (float)raceScreenScale + (float)raceScreenTop + (float)raceScreenMargin;
        lowerRight->z = *(int *)((char *)picture + 52);
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = -0x5f000001;
        lowerRight->specular = -0x1000000;
        lowerRight->u = picture->u3;
        lowerRight->v = picture->v3;
        picture->used = 1;
    }
}

/* WHAT IT DOES: Puts a picture as a rectangle into its sprite and tints it.
 * HOW: Doubles the three parts of the colour up to 255 and writes them over the colours of the
 *      four corners.
 * Entry: the picture.
 * Exit: nothing. */
/* @implements 0x007711EE ff7 DrawTintedRacePicture */
void DrawTintedRacePicture(RaceTintedPicture *picture)
{
    u16 index;
    int own_green;
    SpritePaletteChoice *rectangle;
    int redPart;
    int bluePart;

    redPart = picture->red * 2;
    if (redPart > 255) {
        redPart = 255;
    }
    own_green = picture->green * 2;
    if (own_green > 255) {
        own_green = 255;
    }
    bluePart = picture->blue * 2;
    if (bluePart > 255) {
        bluePart = 255;
    }
    rectangle = AddTexturedRect(raceScreenLeft + picture->x0 * raceScreenScale, raceScreenTop + picture->y0 * raceScreenScale + raceScreenMargin, picture->width * raceScreenScale, picture->height * raceScreenScale, picture->sourceX, picture->sourceY, picture->width, picture->height, picture->palette, picture->depth, 0x3f800000, (DrawingList *)raceSprites[picture->sprite].drawings);
    for (index = 0; index < 4; index++) {
        *(u8 *)((char *)rectangle + index * 4 + 94) = redPart;
        *(u8 *)((char *)rectangle + index * 4 + 93) = own_green;
        *(u8 *)((char *)rectangle + index * 4 + 92) = bluePart;
        *(u8 *)((char *)rectangle + index * 4 + 95) = 255;
    }
    raceSprites[picture->sprite].used = 1;
    raceSprites[picture->sprite].holdsRects = 1;
}

/* WHAT IT DOES: Lays black over the screen to fade it in and out.
 * HOW: Uses the darkness as the transparency of a black rectangle. The test for more than 255
 *      never holds, as the value is one byte.
 * Entry: the rectangle with its darkness.
 * Exit: nothing. */
/* @implements 0x0077137E ff7 DrawRaceFade */
void DrawRaceFade(RaceFadePicture *picture)
{
    u8 colour[4];

    colour[0] = 0;
    colour[1] = 0;
    colour[2] = 0;
    if (picture->darkness > 255) {
        picture->darkness = 255;
    }
    colour[3] = picture->darkness;
    AddPlainRect(raceScreenLeft + picture->x0 * raceScreenScale, raceScreenTop + picture->y0 * raceScreenScale + raceScreenMargin, picture->width * raceScreenScale, picture->height * raceScreenScale, *(int *)colour, 0, picture->depth, (DrawingList *)raceSprites[picture->sprite].drawings);
    raceSprites[picture->sprite].used = 1;
    raceSprites[picture->sprite].holdsRects = 1;
}

/* WHAT IT DOES: Empties all lists of drawings for the next frame.
 * HOW: Clears the sprites of the screens, the shapes and the scenery of the course, then the
 *      pools of the graphics record.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0077144E ff7 ClearRaceDrawings */
void ClearRaceDrawings(GraphicsState *graphics)
{
    ClearRaceSprites();
    ClearCourseLists();
    ClearScenerySpriteUse();
    ResetInstancePool(graphics);
    ResetSpritePools(graphics);
}

/* WHAT IT DOES: Draws everything that was collected in the frame.
 * HOW: Leaves the picture out when the race is late. The first pass draws the sprites of the
 *      screens, the texts, the backdrop, the solid shapes, the scenery and the solid models.
 *      The second pass draws the shapes that shine through, the shades of the cards, fire and
 *      the like, the sprites that lie over everything, and the models that shine through.
 *      Measures the time when the drawing times are kept.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0077147A ff7 DrawRaceScene */
void DrawRaceScene(void)
{
    u16 indexNow;
    int startTime[2];
    int thisEndTime[2];
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    ReadClockCounter((int)startTime);
    if (raceFrameLate) {
    } else {
        BeginScene(0, graphics);
        StartDrawPass(0, graphics);
        SetRenderFeature(2, 0, graphics);
        for (indexNow = 0; indexNow < 40; indexNow++) {
            if (raceSprites[indexNow].loaded && (raceSprites[indexNow].used && !raceSprites[indexNow].drawnLate)) {
                if (raceSprites[indexNow].holdsRects) {
                    DrawSprite(raceSprites[indexNow].drawings, graphics);
                } else {
                    DrawSpriteBlocks((DrawingList *)raceSprites[indexNow].drawings, graphics);
                }
            }
        }
        FlushMenuFont(graphics);
        if (backdropUsed) {
            DrawSpriteBlocks((DrawingList *)backdropSprite, graphics);
        }
        if (solidTriangleUsed) {
            DrawSpriteBlocks((DrawingList *)solidTriangleSprite, graphics);
        }
        if (solidQuadUsed) {
            DrawSpriteBlocks((DrawingList *)solidQuadSprite, graphics);
        }
        DrawSolidScenery(graphics);
        SetRenderFeature(2, 1, graphics);
        for (indexNow = 0; indexNow < raceModelCount; indexNow++) {
            if (raceModels[indexNow].shown && !raceModels[indexNow].blended) {
                DrawSkeletonFrame(raceModels[indexNow].animatedModel->nextFrame, raceModels[indexNow].animatedModel->animation, (ModelStance *)((int)raceModels[indexNow].animatedModel + 56), raceModels[indexNow].animatedModel->skeleton, raceModels[indexNow].animatedModel->graphics);
            }
        }
        StartDrawPass(1, graphics);
        SetRenderFeature(2, 0, graphics);
        if (blendedTriangleUsed) {
            DrawSpriteBlocks((DrawingList *)blendedTriangleSprite, graphics);
        }
        if (blendedQuadUsed) {
            DrawSpriteBlocks((DrawingList *)blendedQuadSprite, graphics);
        }
        if (raceSoftwareCards && cardShadeUsed) {
            DrawSprite(cardShadeSprite, graphics);
        }
        DrawBlendedScenery(graphics);
        for (indexNow = 0; indexNow < 40; indexNow++) {
            if (raceSprites[indexNow].loaded && (raceSprites[indexNow].used && raceSprites[indexNow].drawnLate)) {
                if (raceSprites[indexNow].holdsRects) {
                    DrawSprite(raceSprites[indexNow].drawings, graphics);
                } else {
                    DrawSpriteBlocks((DrawingList *)raceSprites[indexNow].drawings, graphics);
                }
            }
        }
        SetRenderFeature(2, 1, graphics);
        for (indexNow = 0; indexNow < raceModelCount; indexNow++) {
            if (raceModels[indexNow].shown && raceModels[indexNow].blended) {
                DrawSkeletonFrame(raceModels[indexNow].animatedModel->nextFrame, raceModels[indexNow].animatedModel->animation, (ModelStance *)((int)raceModels[indexNow].animatedModel + 56), raceModels[indexNow].animatedModel->skeleton, raceModels[indexNow].animatedModel->graphics);
            }
        }
        EndScene(graphics);
        ReadClockCounter((int)thisEndTime);
        if (graphics->drawStats) {
            SubtractClockTime((int)thisEndTime, (int)startTime, (int)graphics->drawStats + 160);
        }
    }
}

/* WHAT IT DOES: Marks a model of the race to be drawn and sets its place, turn and frame.
 * HOW: Chooses the animation and holds the frame within its length. The turn is given in parts
 *      of 250; it is turned about, and a further half turn is added for some models. The model
 *      is turned upside down against the PSX by -180 degrees, and 10 is taken off the height of
 *      the riders.
 * Entry: the model.
 * Exit: nothing. */
/* @implements 0x00771992 ff7 PrepareRaceModel */
void PrepareRaceModel(RaceModel *raceModel)
{
    int unused[84];
    float turnDegrees;
    int unusedKept[16];

    if (raceModel->active) {
        raceModel->shown = 1;
        SelectRaceModelAnimation(raceModel, raceModel->animation);
        raceModel->animatedModel->isPlaying = 1;
        raceModel->animatedModel->isPaused = 1;
        raceModel->animatedModel->holdsLastFrame = 1;
        if (raceModel->frame >= raceModel->frameCount) {
            raceModel->animatedModel->nextFrame = raceModel->frameCount - 1;
        } else {
            raceModel->animatedModel->nextFrame = raceModel->frame;
        }
        turnDegrees = (float)raceModel->angleY * 360.0f / 250.0f;
        raceModel->animatedModel->angleX = 0;
        if (!raceModel->turnedAround) {
            *(float *)&raceModel->animatedModel->angleY = -turnDegrees;
        } else {
            *(float *)&raceModel->animatedModel->angleY = -turnDegrees + 180.0f;
        }
        raceModel->animatedModel->angleZ = -0x3ccc0000;
        raceModel->animatedModel->x = (float)raceModel->x;
        if (raceModel->atOwnHeight) {
            raceModel->animatedModel->y = (float)raceModel->y;
        } else {
            raceModel->animatedModel->y = (float)(raceModel->y - 10);
        }
        raceModel->animatedModel->z = (float)raceModel->z;
        raceModel->shown = 1;
    }
}

/* WHAT IT DOES: Turns a PSX matrix into one of floating point numbers.
 * HOW: Hands the work on.
 * Entry: the PSX matrix and the place for the other.
 * Exit: nothing. */
/* @implements 0x00771B14 ff7 ConvertRaceMatrix */
void ConvertRaceMatrix(PsxMatrix *psxMatrix, Matrix4 *floatMatrix)
{
    PsxMatrixToFloat(psxMatrix, floatMatrix);
}

/* WHAT IT DOES: Brings a point through a matrix.
 * HOW: Puts the three coordinates one after the other and hands them on.
 * Entry: the matrix, the three coordinates and the place for the four results.
 * Exit: nothing. */
/* @implements 0x00771B29 ff7 TransformRacePoint */
void TransformRacePoint(int matrix, int xIn, int yIn, int zIn, int result)
{
    int pointX;
    int y;
    int pointZ;

    pointX = xIn;
    y = yIn;
    pointZ = zIn;
    TransformPointToClip(matrix, (int)&pointX, result);
}

/* WHAT IT DOES: Gives the camera of the race to the graphics record.
 * HOW: Keeps a copy of the camera matrix and hands that over.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00771B59 ff7 UseRaceCamera */
void UseRaceCamera(GraphicsState *graphics)
{
    *(Block64 *)raceCameraKept = *(Block64 *)raceCameraFloat;
    SetCameraMatrix((int)raceCameraKept, graphics);
}

/* WHAT IT DOES: Puts a triangle of the course into a list.
 * HOW: Brings the three points to the screen. The triangle is left out when one of them lies
 *      behind the camera. Each corner is divided by its depth and gets its own colour.
 * Entry: the three colours, the three points, the matrix to the screen and the list.
 * Exit: nothing. */
/* @implements 0x00771B84 ff7 DrawCourseTriangle */
void DrawCourseTriangle(int colourOne, int colourTwo, int colourThree, CourseTriangle *pointOne, int pointTwo, int pointThree, int matrix, DrawingList *list)
{
    ScreenVertex *vertexC;
    float myInvertedThree;
    ScreenVertex *vertexB;
    float invertedTwo;
    ScreenVertex *cornerOnePtr;
    float invertedOneNow;
    float myThirdX;
    float y2;
    float thirdZ;
    float curThirdW;
    float theFirstX;
    float y0;
    float ownFirstZ;
    float firstW;
    float x1;
    float secondY;
    float ownSecondZ;
    float w1;

    TransformPointToClip(matrix, (int)pointOne, (int)&theFirstX);
    if (firstW > 0.0) {
        TransformPointToClip(matrix, pointTwo, (int)&x1);
        if (w1 > 0.0) {
            TransformPointToClip(matrix, pointThree, (int)&myThirdX);
            if (curThirdW > 0.0 && ReserveSpritePrimitives(1, list)) {
                invertedOneNow = 1.0f / firstW;
                cornerOnePtr = list->currentVertices;
                cornerOnePtr->x = theFirstX * invertedOneNow;
                cornerOnePtr->y = y0 * invertedOneNow;
                *(float *)&cornerOnePtr->z = ownFirstZ * invertedOneNow;
                cornerOnePtr->rhw = *(int *)&invertedOneNow;
                cornerOnePtr->colour = colourOne;
                invertedTwo = 1.0f / w1;
                vertexB = list->currentVertices + 1;
                vertexB->x = x1 * invertedTwo;
                vertexB->y = secondY * invertedTwo;
                *(float *)&vertexB->z = ownSecondZ * invertedTwo;
                vertexB->rhw = *(int *)&invertedTwo;
                vertexB->colour = colourTwo;
                myInvertedThree = 1.0f / curThirdW;
                vertexC = list->currentVertices + 2;
                vertexC->x = myThirdX * myInvertedThree;
                vertexC->y = y2 * myInvertedThree;
                *(float *)&vertexC->z = thirdZ * myInvertedThree;
                vertexC->rhw = *(int *)&myInvertedThree;
                vertexC->colour = colourThree;
            }
        }
    }
}

/* WHAT IT DOES: Puts a triangle of the course that is ready to draw into a list.
 * HOW: The three points and their colours lie one after the other in the record.
 * Entry: the matrix to the screen, the list and the triangle.
 * Exit: nothing. */
/* @implements 0x00771D00 ff7 DrawReadyCourseTriangle */
void DrawReadyCourseTriangle(int matrix, DrawingList *list, CourseTriangle *triangle)
{
    DrawCourseTriangle(triangle->colour0, triangle->colour1, triangle->colour2, triangle, (int)triangle + 12, (int)triangle + 24, matrix, list);
}

/* WHAT IT DOES: Puts a triangle given in PSX form into a list.
 * HOW: Swaps red and blue in the three colours and makes them solid, turns the points into
 *      floating point numbers and hands them on.
 * Entry: the matrix to the screen, the list, the three points and their colours.
 * Exit: nothing. */
/* @implements 0x00771D3C ff7 DrawShortCourseTriangle */
void DrawShortCourseTriangle(int matrix, DrawingList *list, PsxShortVector *pointOne, PsxShortVector *pointTwo, PsxShortVector *pointThree, int colourOne, int colourTwo, int colourThree)
{
    float firstXValue;
    float firstY;
    float z0;
    float myThirdX;
    float y2;
    float thirdZ;
    int colourC[1];
    float secondXUsed;
    float y1Held;
    float secondZ;
    int firstColour[1];
    int secondColour[1];
    u8 swapByte;

    firstColour[0] = colourOne | ~0xffffff;
    swapByte = firstColour[0];
    *(u8 *)firstColour = *(u8 *)((char *)firstColour + 2);
    *(u8 *)((char *)firstColour + 2) = swapByte;
    secondColour[0] = colourTwo | ~0xffffff;
    swapByte = secondColour[0];
    *(u8 *)secondColour = *(u8 *)((char *)secondColour + 2);
    *(u8 *)((char *)secondColour + 2) = swapByte;
    colourC[0] = colourThree | ~0xffffff;
    swapByte = colourC[0];
    *(u8 *)colourC = *(u8 *)((char *)colourC + 2);
    *(u8 *)((char *)colourC + 2) = swapByte;
    firstXValue = (float)pointOne->x;
    firstY = (float)pointOne->y;
    z0 = (float)pointOne->z;
    secondXUsed = (float)pointTwo->x;
    y1Held = (float)pointTwo->y;
    secondZ = (float)pointTwo->z;
    myThirdX = (float)pointThree->x;
    y2 = (float)pointThree->y;
    thirdZ = (float)pointThree->z;
    DrawCourseTriangle(firstColour[0], secondColour[0], colourC[0], (CourseTriangle *)&firstXValue, (int)&secondXUsed, (int)&myThirdX, matrix, list);
}

/* WHAT IT DOES: Puts a shape with four corners of the course into a list.
 * HOW: Brings the four points to the screen. The shape is left out when one of them lies behind
 *      the camera. Each corner is divided by its depth and gets its own colour.
 * Entry: the four colours, the four points, the matrix to the screen and the list.
 * Exit: nothing. */
/* @implements 0x00771E54 ff7 DrawCourseQuad */
void DrawCourseQuad(int colourOne, int colourTwo, int colourThree, int colourFour, CourseQuad *pointOne, int pointTwo, int pointThree, int pointFour, int matrix, DrawingList *list)
{
    ScreenVertex *vertexDPtr;
    float myRhwD;
    ScreenVertex *vertexC;
    float myInvertedThree;
    ScreenVertex *vertexB;
    float invertedTwo;
    ScreenVertex *cornerOnePtr;
    float invertedOneNow;
    float myThirdX;
    float y2;
    float thirdZ;
    float curThirdW;
    float x3;
    float fourthY;
    float fourthZ;
    float fourthW;
    float firstXHere;
    float curY0;
    float firstZHere;
    float ownW0;
    float secondX;
    float curSecondY;
    float secondZLocal;
    float w1;

    TransformPointToClip(matrix, (int)pointOne, (int)&firstXHere);
    if (ownW0 > 0.0) {
        TransformPointToClip(matrix, pointTwo, (int)&secondX);
        if (w1 > 0.0) {
            TransformPointToClip(matrix, pointThree, (int)&myThirdX);
            if (curThirdW > 0.0) {
                TransformPointToClip(matrix, pointFour, (int)&x3);
                if (fourthW > 0.0 && ReserveSpritePrimitives(1, list)) {
                    invertedOneNow = 1.0f / ownW0;
                    cornerOnePtr = list->currentVertices;
                    cornerOnePtr->x = firstXHere * invertedOneNow;
                    cornerOnePtr->y = curY0 * invertedOneNow;
                    *(float *)&cornerOnePtr->z = firstZHere * invertedOneNow;
                    cornerOnePtr->rhw = *(int *)&invertedOneNow;
                    cornerOnePtr->colour = colourOne;
                    invertedTwo = 1.0f / w1;
                    vertexB = list->currentVertices + 1;
                    vertexB->x = secondX * invertedTwo;
                    vertexB->y = curSecondY * invertedTwo;
                    *(float *)&vertexB->z = secondZLocal * invertedTwo;
                    vertexB->rhw = *(int *)&invertedTwo;
                    vertexB->colour = colourTwo;
                    myInvertedThree = 1.0f / curThirdW;
                    vertexC = list->currentVertices + 2;
                    vertexC->x = myThirdX * myInvertedThree;
                    vertexC->y = y2 * myInvertedThree;
                    *(float *)&vertexC->z = thirdZ * myInvertedThree;
                    vertexC->rhw = *(int *)&myInvertedThree;
                    vertexC->colour = colourThree;
                    myRhwD = 1.0f / fourthW;
                    vertexDPtr = list->currentVertices + 3;
                    vertexDPtr->x = x3 * myRhwD;
                    vertexDPtr->y = fourthY * myRhwD;
                    *(float *)&vertexDPtr->z = fourthZ * myRhwD;
                    vertexDPtr->rhw = *(int *)&myRhwD;
                    vertexDPtr->colour = colourFour;
                }
            }
        }
    }
}

/* WHAT IT DOES: Puts a shape with four corners that is ready to draw into a list.
 * HOW: The four points and their colours lie one after the other in the record.
 * Entry: the matrix to the screen, the list and the shape.
 * Exit: nothing. */
/* @implements 0x00772045 ff7 DrawReadyCourseQuad */
void DrawReadyCourseQuad(int matrix, DrawingList *list, CourseQuad *quad)
{
    DrawCourseQuad(quad->colour0, quad->colour1, quad->colour2, quad->colour3, quad, (int)quad + 12, (int)quad + 24, (int)quad + 36, matrix, list);
}

/* WHAT IT DOES: Puts a shape with four corners given in PSX form into a list.
 * HOW: Swaps red and blue in the four colours and makes them solid, turns the points into
 *      floating point numbers and hands them on.
 * Entry: the matrix to the screen, the list, the four points and their colours.
 * Exit: nothing. */
/* @implements 0x0077208F ff7 DrawShortCourseQuad */
void DrawShortCourseQuad(int matrix, DrawingList *list, PsxShortVector *pointOne, PsxShortVector *pointTwo, PsxShortVector *pointThree, PsxShortVector *pointFour, int colourOne, int colourTwo, int colourThree, int colourFour)
{
    float firstXValue;
    float firstY;
    float z0;
    float myThirdX;
    float y2;
    float thirdZ;
    int colourC[1];
    float secondXUsed;
    float y1Held;
    float secondZ;
    int thisFourthColour[1];
    int firstColour[1];
    int secondColour[1];
    u8 swapByte;
    float fourthX;
    float curFourthY;
    float z3;

    firstColour[0] = colourOne | ~0xffffff;
    swapByte = firstColour[0];
    *(u8 *)firstColour = *(u8 *)((char *)firstColour + 2);
    *(u8 *)((char *)firstColour + 2) = swapByte;
    secondColour[0] = colourTwo | ~0xffffff;
    swapByte = secondColour[0];
    *(u8 *)secondColour = *(u8 *)((char *)secondColour + 2);
    *(u8 *)((char *)secondColour + 2) = swapByte;
    colourC[0] = colourThree | ~0xffffff;
    swapByte = colourC[0];
    *(u8 *)colourC = *(u8 *)((char *)colourC + 2);
    *(u8 *)((char *)colourC + 2) = swapByte;
    thisFourthColour[0] = colourFour | ~0xffffff;
    swapByte = thisFourthColour[0];
    *(u8 *)thisFourthColour = *(u8 *)((char *)thisFourthColour + 2);
    *(u8 *)((char *)thisFourthColour + 2) = swapByte;
    firstXValue = (float)pointOne->x;
    firstY = (float)pointOne->y;
    z0 = (float)pointOne->z;
    secondXUsed = (float)pointTwo->x;
    y1Held = (float)pointTwo->y;
    secondZ = (float)pointTwo->z;
    myThirdX = (float)pointThree->x;
    y2 = (float)pointThree->y;
    thirdZ = (float)pointThree->z;
    fourthX = (float)pointFour->x;
    curFourthY = (float)pointFour->y;
    z3 = (float)pointFour->z;
    DrawCourseQuad(firstColour[0], secondColour[0], colourC[0], thisFourthColour[0], (CourseQuad *)&firstXValue, (int)&secondXUsed, (int)&myThirdX, (int)&fourthX, matrix, list);
}

/* WHAT IT DOES: Puts a textured shape with four corners into a list.
 * HOW: Brings the four points to the screen. The shape is left out when one of them lies behind
 *      the camera. All corners are white and get their place in the picture.
 * Entry: the shape, the matrix to the screen and the list.
 * Exit: nothing. */
/* @implements 0x007721FB ff7 DrawTexturedCourseQuad */
void DrawTexturedCourseQuad(TexturedCourseQuad *quad, int matrix, DrawingList *list)
{
    ScreenVertex *vertexDPtr;
    float myRhwD;
    ScreenVertex *vertexC;
    float myInvertedThree;
    ScreenVertex *vertexB;
    float invertedTwo;
    ScreenVertex *cornerOnePtr;
    float invertedOneNow;
    float myThirdX;
    float y2;
    float thirdZ;
    float curThirdW;
    float x3;
    float fourthY;
    float fourthZ;
    float fourthW;
    float firstXHere;
    float curY0;
    float firstZHere;
    float ownW0;
    float secondX;
    float curSecondY;
    float secondZLocal;
    float w1;
    int white;

    white = -1;
    TransformPointToClip(matrix, (int)quad, (int)&firstXHere);
    if (ownW0 > 0.0) {
        TransformPointToClip(matrix, (int)quad + 12, (int)&secondX);
        if (w1 > 0.0) {
            TransformPointToClip(matrix, (int)quad + 24, (int)&myThirdX);
            if (curThirdW > 0.0) {
                TransformPointToClip(matrix, (int)quad + 36, (int)&x3);
                if (fourthW > 0.0 && ReserveSpritePrimitives(1, list)) {
                    invertedOneNow = 1.0f / ownW0;
                    cornerOnePtr = list->currentVertices;
                    cornerOnePtr->x = firstXHere * invertedOneNow;
                    cornerOnePtr->y = curY0 * invertedOneNow;
                    *(float *)&cornerOnePtr->z = firstZHere * invertedOneNow;
                    cornerOnePtr->rhw = *(int *)&invertedOneNow;
                    cornerOnePtr->colour = white;
                    cornerOnePtr->u = quad->u0;
                    cornerOnePtr->v = quad->v0;
                    invertedTwo = 1.0f / w1;
                    vertexB = list->currentVertices + 1;
                    vertexB->x = secondX * invertedTwo;
                    vertexB->y = curSecondY * invertedTwo;
                    *(float *)&vertexB->z = secondZLocal * invertedTwo;
                    vertexB->rhw = *(int *)&invertedTwo;
                    vertexB->colour = white;
                    vertexB->u = quad->u1;
                    vertexB->v = quad->v1;
                    myInvertedThree = 1.0f / curThirdW;
                    vertexC = list->currentVertices + 2;
                    vertexC->x = myThirdX * myInvertedThree;
                    vertexC->y = y2 * myInvertedThree;
                    *(float *)&vertexC->z = thirdZ * myInvertedThree;
                    vertexC->rhw = *(int *)&myInvertedThree;
                    vertexC->colour = white;
                    vertexC->u = quad->u2;
                    vertexC->v = quad->v2;
                    myRhwD = 1.0f / fourthW;
                    vertexDPtr = list->currentVertices + 3;
                    vertexDPtr->x = x3 * myRhwD;
                    vertexDPtr->y = fourthY * myRhwD;
                    *(float *)&vertexDPtr->z = fourthZ * myRhwD;
                    vertexDPtr->rhw = *(int *)&myRhwD;
                    vertexDPtr->colour = white;
                    vertexDPtr->u = quad->u3;
                    vertexDPtr->v = quad->v3;
                }
            }
        }
    }
}

/* WHAT IT DOES: Works out the depth of a point of the course on the screen.
 * HOW: Brings the point through the matrix and divides by its distance; a point behind the
 *      camera gets 0.999.
 * Entry: the point and the matrix to the screen.
 * Exit: the depth, 0 in front to 1. */
/* @implements 0x0077245C ff7 GetCoursePointDepth */
float GetCoursePointDepth(EffectScratchVector *point, int matrix)
{
    float ownPointX;
    float pointY;
    float pointZUsed;
    int clipPoint[2];
    float clipZ;
    float clipW;
    float inverted;

    ownPointX = (float)point->x;
    pointY = (float)point->y;
    pointZUsed = (float)point->z;
    TransformPointToClip(matrix, (int)&ownPointX, (int)clipPoint);
    if (clipW > 0.0) {
        inverted = 1.0f / clipW;
        return clipZ * inverted;
    }
    return 0.999f;
}

/* WHAT IT DOES: Puts a textured shape with four corners given in PSX form into a list.
 * HOW: Turns the points into floating point numbers, lays the places in the picture behind them
 *      and hands the record on.
 * Entry: the matrix to the screen, the list, the four points, and the place in the picture for
 *        each of them.
 * Exit: nothing. */
/* @implements 0x007724D3 ff7 DrawShortTexturedQuad */
void DrawShortTexturedQuad(int matrix, DrawingList *list, PsxShortVector *pointOne, PsxShortVector *pointTwo, PsxShortVector *pointThree, PsxShortVector *pointFour, int uOne, int vOne, int uTwo, int vTwo, int uThree, int vThree, int uFour, int vFour)
{
    float firstX;
    float theFirstY;
    float firstZ;
    float oneSecondX;
    float y1;
    float secondZ;
    float thirdXKept;
    float thirdY;
    float ownThirdZ;
    float x3;
    float fourthY;
    float fourthZ;
    int thisFirstU;
    int v0_kept;
    int thisU1;
    int secondV;
    int thirdU;
    int ownThirdV;
    int fourthU;
    int fourthV;

    firstX = (float)pointOne->x;
    theFirstY = (float)pointOne->y;
    firstZ = (float)pointOne->z;
    oneSecondX = (float)pointTwo->x;
    y1 = (float)pointTwo->y;
    secondZ = (float)pointTwo->z;
    thirdXKept = (float)pointThree->x;
    thirdY = (float)pointThree->y;
    ownThirdZ = (float)pointThree->z;
    x3 = (float)pointFour->x;
    fourthY = (float)pointFour->y;
    fourthZ = (float)pointFour->z;
    thisFirstU = uOne;
    v0_kept = vOne;
    thisU1 = uTwo;
    secondV = vTwo;
    thirdU = uThree;
    ownThirdV = vThree;
    fourthU = uFour;
    fourthV = vFour;
    DrawTexturedCourseQuad((TexturedCourseQuad *)&firstX, matrix, list);
}

/* WHAT IT DOES: Prepares a race from the beginning.
 * HOW: Reads the saved variables, loads everything, draws up the racers, puts the camera's
 *      racer on the starting line and stops the sound.
 * Entry: the graphics record and options for loading.
 * Exit: nothing. */
/* @implements 0x007725E0 ff7 StartRace */
void StartRace(GraphicsState *graphics, GraphicsLoadOptions *options)
{
    ReadRaceSettings();
    LoadRace(graphics, options);
    SetUpRacers();
    PlaceCameraRacer(0, 0, 0);
    StopRaceSounds();
}

/* WHAT IT DOES: Runs the present part of the race: betting, the race itself, the result.
 * HOW: Goes from part to part until one of them has made a frame. Part 0 goes to the betting
 *      screen, or straight on when the race has no betting. Part 2 starts the music and doubles
 *      the stamina of the racers that the game rides. Part 3 is the race: it draws course and
 *      racers (on the short course the backdrop always shows from segment 54 to 154), lets them
 *      run after 60 frames, and takes the buttons. Select gives the player's chocobo over to
 *      the game and back. The two right shoulder buttons pressed in turn, more than ten times,
 *      bring back a 150th of the stamina. Once two racers are in, start ends the race; it also
 *      ends when all stand still for long. Part 4 gives places to those still running, by the
 *      segment they reached. Part 5 is the result screen. Part 6 stores the place of the first
 *      racer and leaves.
 * Entry: nothing.
 * Exit: nothing; the part of the race may change. */
/* @implements 0x00772612 ff7 RunRaceStage */
void RunRaceStage(void)
{
    int inner;
    int runningCount;
    int place;
    int ownSwap;
    int reached[6];
    int ownUnplaced[6];
    RaceModel *rider;
    int theUnused;
    RaceModel *theChocobo;
    int racer;
    int animationFrameHeld;
    int theSetToZero;
    int setToWidthNow;
    int setToHeight;
    int setToNone;
    ChocoboRacer *current;
    int frameDoneCur;
    s16 animation;

    theSetToZero = 0;
    setToWidthNow = 400;
    setToHeight = 488;
    setToNone = 0;
    frameDoneCur = 0;
    while (!frameDoneCur) {
        switch (raceStage) {
        case 0:
            if (!raceSkipsBetting) {
                StartBettingScreen();
                raceStage = 1;
            } else {
                raceStage = 2;
            }
            frameDoneCur = 0;
            raceMusicFades = 0;
            break;
        case 1:
            frameDoneCur = 1;
            RunBettingScreen();
            break;
        case 2:
            frameDoneCur = 0;
            ResetRacerModelAngles();
            watchedRacer = 0;
            raceFadeLevel = 255;
            raceFadeStep = -16;
            for (racer = 0; racer < 6; racer++) {
                if (playerInRace && !chocoboRacers[racer].chocoboModel) {
                    continue;
                }
                chocoboRacers[racer].stamina *= 2;
                chocoboRacers[racer].maxStamina *= 2;
            }
            raceSound->command = 16;
            raceSound->value1 = 8;
            RunSoundCommand(raceSound->command, raceSound->value1, 0, 0, 0, 0, 0, 0, 0);
            raceClearedStartToo = 0;
            raceClearedStart = raceClearedStartToo;
            raceFrameCount = 0;
            raceStage = 3;
            raceMusicFades = 0;
            break;
        case 3:
            frameDoneCur = 1;
            if (raceStillCount > 0xbb8) {
                raceFadeStep = 16;
                if (!raceMusicFades) {
                    raceSound->command = 193;
                    raceSound->value1 = 60;
                    raceSound->value2 = 0;
                    RunSoundCommand(raceSound->command, raceSound->value1, raceSound->value2, 0, 0, 0, 0, 0, 0);
                    raceMusicFades = 1;
                }
            }
            raceClearedDraw = 0;
            UpdateRaceCamera();
            watchedSegment = (CourseSegmentBackdrop *)((int)courseSegments + chocoboRacers[watchedRacer].segment * 24);
            if (raceOnShortCourse == 1 && (chocoboRacers[watchedRacer].segment > 53 && chocoboRacers[watchedRacer].segment < 155)) {
                watchedSegment->flags = 1;
            }
            if (watchedSegment->flags & 1) {
                DrawBackdrop();
            }
            if (watchedSegment->flags & 2) {
                raceBackgroundRed = watchedSegment->red;
                raceBackgroundGreen = watchedSegment->green;
                raceBackgroundBlue = watchedSegment->blue;
                DrawPlainRacePicture((RaceRectPicture *)&raceBackgroundPicture);
            }
            MoveRacers();
            DrawCourseInView();
            DrawCourseModelsInView();
            for (racer = 0; racer < 6; racer++) {
                if (racersInView[racer]) {
                    current = &chocoboRacers[racer];
                    *(int *)&animation = current->animation;
                    animationFrameHeld = current->animationTime >> 8;
                    theChocobo = (RaceModel *)((int)raceModels + current->chocoboModel * 60);
                    rider = (RaceModel *)((int)raceModels + current->riderModel * 60);
                    theChocobo->lastAnimation = theChocobo->animation;
                    theChocobo->animation = animation;
                    theChocobo->frame = animationFrameHeld;
                    rider->lastAnimation = rider->lastAnimation;
                    rider->animation = animation;
                    rider->frame = animationFrameHeld;
                    PrepareRaceModel(theChocobo);
                    PrepareRaceModel(rider);
                }
            }
            raceRunFrames++;
            if (raceRunFrames == 60) {
                raceStarted = -1;
                for (racer = 0; racer < 6; racer++) {
                    if (chocoboRacers[racer].quickStart) {
                        chocoboRacers[racer].sprintTime = 60;
                    } else {
                        chocoboRacers[racer].sprintTime = 10;
                    }
                }
            }
            lastRaceButtons = raceButtons;
            if (raceButtons & 0x800 && raceDecided) {
                raceFadeStep = 16;
                raceSound->command = 193;
                raceSound->value1 = 60;
                raceSound->value2 = 0;
                RunSoundCommand(raceSound->command, raceSound->value1, raceSound->value2, 0, 0, 0, 0, 0, 0);
            }
            JoinRaceButtons();
            if (lastRaceButtons != raceButtons && (playerInRace && raceButtons & 0x100)) {
                chocoboRacers[0].ridesItself = !chocoboRacers[0].ridesItself;
            }
            if (staminaTrickSide) {
                if (raceButtons & 8) {
                    staminaTrickSide = !staminaTrickSide;
                    staminaTrickCount++;
                }
            } else if (raceButtons & 2) {
                staminaTrickSide = !staminaTrickSide;
                staminaTrickCount++;
            }
            if (playerInRace && staminaTrickCount > 10) {
                chocoboRacers[0].stamina += chocoboRacers[0].maxStamina / 150;
                if (chocoboRacers[0].stamina > chocoboRacers[0].maxStamina) {
                    chocoboRacers[0].stamina = chocoboRacers[0].maxStamina;
                }
                staminaTrickCount = 0;
            }
            if (raceFadeLevel > 255 && raceFadeStep > 0) {
                raceFadeStep = 0;
                raceStage = 4;
            }
            if (raceStage == 3) {
                chocoboRacers[0].bumpWait--;
                raceFrameCount++;
                DrawRaceStandings();
                FadeRaceScreen();
            }
            DrawRaceScene();
            break;
        case 4:
            place = 0;
            runningCount = 0;
            frameDoneCur = 0;
            for (racer = 0; racer < 6; racer++) {
                if (chocoboRacers[racer].place > place) {
                    place = chocoboRacers[racer].place;
                }
            }
            place++;
            for (racer = 0; racer < 6; racer++) {
                if (!chocoboRacers[racer].place) {
                    ownUnplaced[runningCount] = racer;
                    reached[runningCount] = chocoboRacers[racer].segment;
                    runningCount++;
                }
            }
            for (racer = 0; racer < runningCount; racer++) {
                for (inner = 0; inner < runningCount - 1; inner++) {
                    if (reached[inner] < reached[racer]) {
                        ownSwap = reached[inner];
                        reached[inner] = reached[racer];
                        reached[racer] = ownSwap;
                        ownSwap = ownUnplaced[inner];
                        ownUnplaced[inner] = ownUnplaced[racer];
                        ownUnplaced[racer] = ownSwap;
                    }
                }
            }
            for (racer = 0; racer < runningCount; racer++) {
                chocoboRacers[ownUnplaced[racer]].place = place;
                place++;
            }
            raceSound->command = 228;
            raceSound->value1 = 64;
            RunSoundCommand(raceSound->command, raceSound->value1, 0, 0, 0, 0, 0, 0, 0);
            if (!raceSkipsBetting) {
                StartResultScreen();
                raceStage = 5;
            } else {
                raceStage = 6;
            }
            break;
        case 5:
            RunResultScreen();
            frameDoneCur = 1;
            break;
        case 6:
            racePlaceResult = chocoboRacers[0].place - 1;
            raceLeaves = 1;
            frameDoneCur = 1;
        }
    }
}

/* WHAT IT DOES: Draws the models that stand in the part of the course that is seen.
 * HOW: Takes the first and the last segment that are drawn. When the view goes over the end of
 *      the course, it draws two pieces.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00772EAF ff7 DrawCourseModelsInView */
void DrawCourseModelsInView(void)
{
    int firstSegment;
    int lastSegment;
    int segmentCount;

    segmentCount = raceCourse->segmentCount;
    firstSegment = (courseViewStart + segmentCount) % segmentCount;
    lastSegment = (courseViewEnd + segmentCount) % segmentCount;
    if (firstSegment > lastSegment) {
        DrawCourseModels(0, lastSegment);
        DrawCourseModels(firstSegment, segmentCount);
    } else {
        DrawCourseModels(firstSegment, lastSegment);
    }
}

/* WHAT IT DOES: Draws the models that stand in a range of segments and moves their animation
 *      on.
 * HOW: Each segment may name one model. Its place, turn and frame go to the model of the race.
 *      The frame goes on by the step of the course model; at the end it starts over when flag 2
 *      is set, else it stays. A frame below 0 is held at 0, for doors that close again.
 * Entry: the first segment and the one behind the last.
 * Exit: nothing. */
/* @implements 0x00772F19 ff7 DrawCourseModels */
void DrawCourseModels(int firstSegment, int endSegment)
{
    int modelNumber;
    RaceModel *drawn;
    CourseModel *courseModel;
    int unused[2];
    int segment;
    int model;

    for (segment = firstSegment; segment < endSegment; segment++) {
        modelNumber = courseSegments[segment].modelNumber;
        if (modelNumber) {
            courseModel = (CourseModel *)(raceCourse->models + (modelNumber - 1) * 16);
            model = courseModel->model;
            drawn = (RaceModel *)((int)raceModels + model * 60);
            drawn->x = courseModel->x;
            drawn->y = courseModel->y;
            drawn->z = courseModel->z;
            drawn->angleX = courseModel->angleX;
            drawn->angleY = courseModel->angleY;
            drawn->angleZ = courseModel->angleZ;
            drawn->frame = courseModel->frame;
            PrepareRaceModel(drawn);
            courseModel->frame += courseModel->frameStep;
            if (courseModel->frame >= drawn->frameCount) {
                if (courseModel->flags & 2) {
                    courseModel->frame = 0;
                } else {
                    courseModel->frame = drawn->frameCount;
                }
            }
            if (courseModel->frame < 0) {
                courseModel->frame = 0;
            }
        }
    }
}

/* WHAT IT DOES: Gives the models of the six racers their angles for the race.
 * HOW: Sets chocobo and rider to 192, 0 and 128.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00773059 ff7 ResetRacerModelAngles */
void ResetRacerModelAngles(void)
{
    RiderModelAngles *riderAngles;
    ChocoboModelAngles *chocoboAngles;
    int racer;
    ChocoboRacer *current;

    for (racer = 0; racer < 6; racer++) {
        current = &chocoboRacers[racer];
        chocoboAngles = (ChocoboModelAngles *)((int)raceModels + current->chocoboModel * 60);
        riderAngles = (RiderModelAngles *)((int)raceModels + current->riderModel * 60);
        chocoboAngles->angleX = 192;
        riderAngles->angleX = 192;
        chocoboAngles->angleY = 0;
        riderAngles->angleY = 0;
        chocoboAngles->angleZ = 128;
        riderAngles->angleZ = 128;
    }
}
