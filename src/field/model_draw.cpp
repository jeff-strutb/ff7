#include "game.h"

/* WHAT IT DOES: Sets the graphics record that the whole program uses.
 * HOW: Hands the call on to SetGraphicsState. Nothing calls it.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00638420 ff7 SetFieldGraphics */
void SetFieldGraphics(GraphicsState *graphics)
{
    SetGraphicsState(graphics);
}

/* WHAT IT DOES: Gives the graphics record that the whole program uses.
 * HOW: Hands the call on to GetGraphicsState. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00638431 ff7 GetFieldGraphics */
void GetFieldGraphics(void)
{
    GetGraphicsState();
}

/* WHAT IT DOES: Asks the program to end.
 * HOW: Hands the call on to RequestProgramEnd. Nothing calls it.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0063843B ff7 EndProgramFromField */
void EndProgramFromField(GraphicsState *graphics)
{
    RequestProgramEnd(graphics);
}

/* WHAT IT DOES: Frees the graphics record.
 * HOW: Hands the call on to FreeGraphicsState. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063844C ff7 FreeFieldGraphics */
void FreeFieldGraphics(void)
{
    FreeGraphicsState();
}

/* WHAT IT DOES: Waits until the time of a frame of the field is over and notes when the frame
 *      took too long.
 * HOW: Reads the clock over and over until the length of a frame has passed since its start. A
 *      frame that is late is marked, with the time it is over; the next one then gets that much
 *      less time and the mark is taken away. Nothing is waited for while a movie plays that
 *      hides the field.
 * Entry: a value that is not used.
 * Exit: nothing; fieldFrameLate and fieldFrameOvertime are set. */
/* @implements 0x00638456 ff7 WaitForFieldFrameEnd */
void WaitForFieldFrameEnd(int unusedGraphics)
{
    int passedClock[2];
    double elapsedTicks[1];

    *(int *)elapsedTicks = 0;
    *(int *)((char *)elapsedTicks + 4) = 0;
    if (!IsMovieStopped() && !fieldShownUnderMovie) {
        fieldFrameLate = 0;
    } else {
        ReadClockCounter((int)fieldFrameClock);
        SubtractClockTime((int)fieldFrameClock, (int)fieldFrameStart, (int)passedClock);
        elapsedTicks[0] = ClockTimeToDouble((ClockReading *)passedClock);
        if (!fieldFrameLate) {
            if (elapsedTicks[0] <= fieldFrameTicks) {
                while (elapsedTicks[0] < fieldFrameTicks) {
                    ReadClockCounter((int)fieldFrameClock);
                    SubtractClockTime((int)fieldFrameClock, (int)fieldFrameStart, (int)passedClock);
                    elapsedTicks[0] = ClockTimeToDouble((ClockReading *)passedClock);
                }
                fieldFrameLate = 0;
                *(int *)&fieldFrameOvertime = 0;
                fieldFrameOvertimeHigh = 0;
            } else {
                fieldFrameOvertime = elapsedTicks[0] - fieldFrameTicks;
                fieldFrameLate = 1;
            }
        } else {
            while (fieldFrameTicks - fieldFrameOvertime > elapsedTicks[0]) {
                ReadClockCounter((int)fieldFrameClock);
                SubtractClockTime((int)fieldFrameClock, (int)fieldFrameStart, (int)passedClock);
                elapsedTicks[0] = ClockTimeToDouble((ClockReading *)passedClock);
            }
            fieldFrameLate = 0;
            *(int *)&fieldFrameOvertime = 0;
            fieldFrameOvertimeHigh = 0;
        }
    }
}

/* WHAT IT DOES: Waits for the end of a frame like WaitForFieldFrameEnd, but lets a long delay
 *      be made good over several frames.
 * HOW: When the frames are behind by more than a frame and 2,000,000 ticks of the clock, the
 *      time over is counted on and the frame stays marked as late. Its check sets this apart
 *      from the other routine.
 * Entry: a value that is not used.
 * Exit: nothing; fieldFrameLate and fieldFrameOvertime are set. */
/* @implements 0x006385C5 ff7 WaitForLateFieldFrame */
void WaitForLateFieldFrame(int unusedGraphics)
{
    int passedClock[2];
    double elapsedTicks[1];

    *(int *)elapsedTicks = 0;
    *(int *)((char *)elapsedTicks + 4) = 0;
    if (!IsMovieStopped() && !fieldShownUnderMovie) {
        fieldFrameLate = 0;
    } else {
        ReadClockCounter((int)fieldFrameClock);
        SubtractClockTime((int)fieldFrameClock, (int)fieldFrameStart, (int)passedClock);
        elapsedTicks[0] = ClockTimeToDouble((ClockReading *)passedClock);
        if (!fieldFrameLate) {
            if (elapsedTicks[0] <= fieldFrameTicks) {
                while (elapsedTicks[0] < fieldFrameTicks) {
                    ReadClockCounter((int)fieldFrameClock);
                    SubtractClockTime((int)fieldFrameClock, (int)fieldFrameStart, (int)passedClock);
                    elapsedTicks[0] = ClockTimeToDouble((ClockReading *)passedClock);
                }
                fieldFrameLate = 0;
                *(int *)&fieldFrameOvertime = 0;
                fieldFrameOvertimeHigh = 0;
            } else {
                fieldFrameOvertime = elapsedTicks[0] - fieldFrameTicks;
                fieldFrameLate = 1;
            }
        } else if (fieldFrameOvertime - 2000000.0 <= fieldFrameTicks) {
            while (fieldFrameTicks - fieldFrameOvertime > elapsedTicks[0]) {
                ReadClockCounter((int)fieldFrameClock);
                SubtractClockTime((int)fieldFrameClock, (int)fieldFrameStart, (int)passedClock);
                elapsedTicks[0] = ClockTimeToDouble((ClockReading *)passedClock);
            }
            fieldFrameLate = 0;
            *(int *)&fieldFrameOvertime = 0;
            fieldFrameOvertimeHigh = 0;
        } else {
            fieldFrameOvertime = fieldFrameOvertime + elapsedTicks[0] - fieldFrameTicks;
            fieldFrameLate = 1;
        }
    }
}

/* WHAT IT DOES: Ends the frame that is still being drawn, without waiting.
 * HOW: Draws it, then forgets the buttons, the drawing lists and the tiles.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00638771 ff7 FinishLastFieldFrame */
void FinishLastFieldFrame(GraphicsState *graphics)
{
    fieldFrameLate = 0;
    DrawFieldFrame(graphics);
    ClearFieldKeys();
    ResetFieldDrawLists(graphics);
    ClearTileLists();
}

/* WHAT IT DOES: Draws a frame of the field and makes good the whole delay when it is late.
 * HOW: As long as the frame is marked as late, further frames are run without drawing. It ends
 *      at once when the field is left or was just changed. Nothing calls it.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006387A2 ff7 ShowFieldFrameInTime */
void ShowFieldFrameInTime(GraphicsState *graphics)
{
    int notUsed;
    int zero;

    zero = 0;
    DrawFieldFrame(graphics);
    if (!fieldFrameLate) {
        fieldFrameLate = 0;
    } else {
        while (fieldFrameLate) {
            WaitForLateFieldFrame((int)graphics);
            ClearFieldKeys();
            ResetFieldDrawLists(graphics);
            ClearTileLists();
            graphics->framesCounted += 1.0;
            if (!RunCatchUpFieldFrame(graphics)) {
                return;
            }
            if (fieldJustChanged) {
                return;
            }
            DrawFieldFrame(graphics);
        }
    }
    WaitForLateFieldFrame((int)graphics);
    ClearFieldKeys();
    ResetFieldDrawLists(graphics);
    ClearTileLists();
}

/* WHAT IT DOES: Draws a frame, waits for its time and catches up when it is late.
 * HOW: A late frame is followed by one more frame that is run without drawing, and never by
 *      more. It ends at once when the field is left or was just changed. With frameWaitOn at 0
 *      there is no waiting.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0063885E ff7 ShowFieldFrame */
void ShowFieldFrame(GraphicsState *graphics)
{
    int notUsed;
    int zero;

    zero = 0;
    DrawFieldFrame(graphics);
    if (!frameWaitOn) {
        FieldFrameStub((int)graphics);
    } else {
        if (!fieldFrameLate) {
            FieldFrameStub((int)graphics);
            fieldFrameLate = 0;
        } else {
            WaitForFieldFrameEnd((int)graphics);
            fieldFrameLate = 0;
            ClearFieldKeys();
            ResetFieldDrawLists(graphics);
            ClearTileLists();
            graphics->framesCounted += 1.0;
            if (!RunCatchUpFieldFrame(graphics)) {
                return;
            }
            if (fieldJustChanged) {
                return;
            }
            DrawFieldFrame(graphics);
            FieldFrameStub((int)graphics);
        }
        WaitForFieldFrameEnd((int)graphics);
    }
    ClearFieldKeys();
    ResetFieldDrawLists(graphics);
    ClearTileLists();
}

/* WHAT IT DOES: Starts the random numbers.
 * HOW: Takes the number that is set in the graphics record, or the time when it is 0. Nothing
 *      calls it.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0063894B ff7 SeedFieldRandom */
void SeedFieldRandom(SeededGraphicsState *graphics)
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
 * HOW: Hands the call on to NewDefaultGraphicsState. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063898B ff7 MakeFieldGraphics */
void MakeFieldGraphics(void)
{
    NewDefaultGraphicsState();
}

/* WHAT IT DOES: Sets the renderer's states for drawing a field.
 * HOW: Hands the call on to ConfigureFieldRenderer. Nothing calls it.
 * Entry: the two values that ConfigureFieldRenderer takes.
 * Exit: nothing. */
/* @implements 0x00638995 ff7 PrepareFieldRenderer */
void PrepareFieldRenderer(int firstOption, int secondOption)
{
    ConfigureFieldRenderer(firstOption, secondOption);
}

/* WHAT IT DOES: Moves a model or the camera by a step in one of the directions.
 * HOW: Multiplies the three directions by the step. The camera is moved by a matrix, a model by
 *      adding to its place. Nothing calls it.
 * Entry: the owner of the camera, the model, three whole numbers for the direction, nonzero for
 *        the camera, length of the step.
 * Exit: always 1. */
/* @implements 0x006389AA ff7 MoveModelOrCamera */
int MoveModelOrCamera(ViewOwner *graphics, MovedModel *model, int directionX, int directionY, int directionZ, int movesCamera, float stepLength)
{
    int moveMatrix[16];
    float stepX;
    float moveY;
    float theMoveZ;

    stepX = (float)directionX * stepLength;
    moveY = (float)directionY * stepLength;
    theMoveZ = (float)directionZ * stepLength;
    MakeMoveMatrix((MoveVector *)&stepX, (Matrix4 *)moveMatrix);
    if (movesCamera) {
        MultiplyCameraMatrix((int)moveMatrix, graphics);
    } else if (model) {
        model->placeX += stepX;
        model->placeY += moveY;
        model->placeZ += theMoveZ;
    }
    return 1;
}

/* WHAT IT DOES: Sets the scale of a model.
 * HOW: Hands the call on to SetModelScale. Nothing calls it.
 * Entry: the model, the scale.
 * Exit: always 1. */
/* @implements 0x00638A2F ff7 ScaleFieldModel */
int ScaleFieldModel(AnimatedModel *model, int modelSize)
{
    SetModelScale(modelSize, model);
    return 1;
}

/* WHAT IT DOES: Sets the turn of a model about y.
 * HOW: Takes 360 off an angle of 360 or more, once. Nothing calls it.
 * Entry: the model, the angle in degrees as a float.
 * Exit: always 1. */
/* @implements 0x00638A49 ff7 TurnFieldModel */
int TurnFieldModel(AnimatedModel *model, int angleBits)
{
    float angle;

    angle = 0.0f;
    *(int *)&angle = angleBits;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    SetModelAngleY(*(int *)&angle, model);
    return 1;
}

/* WHAT IT DOES: Holds the animation of a model or lets it go on.
 * HOW: Stores the value when there is a model. Nothing calls it.
 * Entry: the model, nonzero to hold it.
 * Exit: always 1. */
/* @implements 0x00638A8F ff7 PauseFieldModel */
int PauseFieldModel(PausedModel *model, int isHeld)
{
    if (model) {
        model->isPaused = isHeld;
    }
    return 1;
}

/* WHAT IT DOES: Sets the frame of a model's animation.
 * HOW: Numbers past the last frame are left out. Nothing calls it.
 * Entry: the model, the frame.
 * Exit: always 1. */
/* @implements 0x00638AA8 ff7 SetFieldModelFrame */
int SetFieldModelFrame(FramedModel *model, u16 wantedFrame)
{
    if (model && wantedFrame < model->frameCount) {
        model->frame = wantedFrame;
    }
    return 1;
}

/* WHAT IT DOES: Sets the camera matrix of the graphics record.
 * HOW: The matrix is handed over as a value and its address is taken from the stack. Nothing
 *      calls it.
 * Entry: the graphics record, the matrix.
 * Exit: always 1. */
/* @implements 0x00638AD7 ff7 SetFieldCamera */
int SetFieldCamera(GraphicsState *graphics, int cameraMatrix)
{
    SetCameraMatrix((int)&cameraMatrix, graphics);
    return 1;
}

/* WHAT IT DOES: Loads an animation of a model's list and sets it.
 * HOW: Hands the call on to SelectModelAnimation with 0 as its second value. Nothing calls it.
 * Entry: the model, the two values that choose the animation.
 * Exit: 1, or 0 without a model. */
/* @implements 0x00638AF1 ff7 ChooseFieldAnimation */
int ChooseFieldAnimation(AnimatedModel *model, int animationChoice, int animationNumber)
{
    if (!model) {
        return 0;
    }
    SelectModelAnimation(animationNumber, 0, animationChoice, model);
    return 1;
}

/* WHAT IT DOES: Gives a model of the field one of its animations.
 * HOW: Starts the animation at frame 0 and notes its number. Numbers past the last animation
 *      are left out.
 * Entry: the model, number of the animation.
 * Exit: 1, or 0 when there is no model or no such animation. */
/* @implements 0x00638B1B ff7 SetFieldModelAnim */
int SetFieldModelAnim(FieldModelSlot *model, int wantedAnim)
{
    if (!model) {
        return 0;
    }
    if (wantedAnim >= model->animCount) {
        return 0;
    }
    StartFieldAnimation(0, (SkeletonAnimation *)model->anims[wantedAnim], model->scene);
    model->anim = wantedAnim;
    return 1;
}

/* WHAT IT DOES: Empties all drawing lists of the field after a frame was drawn.
 * HOW: Starts with the texture pages, then the pointing hand if it was used, then the pools of
 *      the graphics record.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00638B73 ff7 ResetFieldDrawLists */
void ResetFieldDrawLists(GraphicsState *graphics)
{
    ResetTilePages();
    if (pointerQuadUsed) {
        ForgetSpriteBlocks((DrawingList *)pointerQuad);
        ResetSprite((DrawingList *)pointerQuad);
        pointerQuadUsed = 0;
    }
    ResetInstancePool(graphics);
    ResetSpritePools(graphics);
}

/* WHAT IT DOES: Loads the model of a list of animations if it is not loaded yet.
 * HOW: The load options get the wanted blend mode. Nothing calls it. It gives 1 even when the
 *      loading fails.
 * Entry: the graphics record, the list of the model's files, the blend mode.
 * Exit: 1, or 0 without a list; the list keeps the model. */
/* @implements 0x00638BC5 ff7 LoadListedFieldModel */
int LoadListedFieldModel(GraphicsState *graphics, ModelAnimationList *modelFiles, int blendMode)
{
    GraphicsLoadOptions *loadOptions;
    int rate;
    int thisNoFlags;
    AnimatedModel *model;
    int optionRecordBuffer[29];

    if (!modelFiles) {
        return 0;
    }
    model = (AnimatedModel *)modelFiles->animatedModel;
    if (!model) {
        loadOptions = (GraphicsLoadOptions *)optionRecordBuffer;
        InitLoadOptions(loadOptions);
        SetLoadBlendMode(blendMode, loadOptions);
        thisNoFlags = 0;
        rate = modelFiles->frameRate;
        model = LoadAnimatedModel(rate, thisNoFlags, modelFiles, loadOptions, graphics);
        if (model) {
            modelFiles->animatedModel = (int)model;
        }
    }
    return 1;
}

/* WHAT IT DOES: Loads a skeleton with the parts of its bones for a model of the field.
 * HOW: Reads the skeleton from the archive or from a single file, loads the parts and shows
 *      them all.
 * Entry: file name of the skeleton, a value for PrepareSkeleton, the load options, the graphics
 *        record.
 * Exit: the skeleton, 0 when it was not found. */
/* @implements 0x00638C5F ff7 LoadFieldSkeleton */
int LoadFieldSkeleton(int fileName, int partOption, int options, GraphicsState *graphics)
{
    int noFlags;
    Skeleton *skeleton;

    noFlags = 0;
    if (!fieldUsesArchives) {
        skeleton = (Skeleton *)LoadSkeletonByName(noFlags, fileName);
    } else {
        skeleton = (Skeleton *)LoadSkeletonText(options + 64, noFlags, fileName);
    }
    if (skeleton) {
        PrepareSkeleton(partOption, (int)skeleton, options, (int)graphics);
        ShowSkeleton(1, (int)skeleton);
    }
    return (int)skeleton;
}

/* WHAT IT DOES: Makes a model of the field from a skeleton and gives it its first animation.
 * HOW: The frames of the animation do not go on by themselves, as the field sets them.
 * Entry: frame rate, the skeleton, the graphics record, the animation.
 * Exit: the model, 0 when there is no memory. */
/* @implements 0x00638CD7 ff7 MakeFieldModel */
AnimatedModel *MakeFieldModel(int frameRate, int skeleton, GraphicsState *graphics, SkeletonAnimation *firstAnimation)
{
    AnimatedModel *model;

    model = CreateAnimatedModel(frameRate, 0, skeleton, graphics);
    if (model) {
        StartFieldAnimation(0, firstAnimation, model);
        model->catchesUpFrames = 0;
    }
    return model;
}

/* WHAT IT DOES: Loads an animation of a field model.
 * HOW: The name gets the ending of the binary files. The text file is turned into a binary one
 *      first; then this is read from the archive or as a single file.
 * Entry: the load options, file name of the text file.
 * Exit: the animation, 0 when it was not found. */
/* @implements 0x00638D1D ff7 LoadFieldAnim */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
SkeletonAnimation *LoadFieldAnim(GraphicsLoadOptions *options, int fileName)
{
    int driveName;
    int baseName[64];
    int folderName[64];
    int ending[64];
    int theBinaryName[64];
    SkeletonAnimation *animation;

    animation = 0;
    _splitpath(fileName, (int)&driveName, (int)folderName, (int)baseName, (int)ending);
    strcpy((char *)ending, (const char *)binaryAnimEnding);
    strcpy((char *)theBinaryName, (const char *)&driveName);
    strcat((char *)theBinaryName, (const char *)folderName);
    strcat((char *)theBinaryName, (const char *)baseName);
    strcat((char *)theBinaryName, (const char *)ending);
    if (ConvertAnimationText((PathBuffer *)fileName, theBinaryName)) {
        if (!fieldUsesArchives) {
            animation = LoadAnimationByName(theBinaryName);
        } else {
            animation = LoadAnimation((GraphicsLoadOptions *)((int)options + 64), theBinaryName);
        }
    }
    return animation;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives a model an animation and starts it at frame 0.
 * HOW: Hands the call on to SetModelAnimation.
 * Entry: a value for SetModelAnimation, the animation, the model.
 * Exit: nothing. */
/* @implements 0x00638E9F ff7 StartFieldAnimation */
void StartFieldAnimation(int animationOption, SkeletonAnimation *animation, AnimatedModel *model)
{
    SetModelAnimation(animationOption, animation, model);
}

/* WHAT IT DOES: Loads the skeleton and the parts of a field model.
 * HOW: Loads the skeleton and makes the model from it.
 * Entry: frame rate, the first animation, the load options, the graphics record, file name of
 *        the skeleton, a value for PrepareSkeleton.
 * Exit: the model, 0 when it was not found. */
/* @implements 0x00638EB8 ff7 LoadFieldModelScene */
AnimatedModel *LoadFieldModelScene(int frameRate, SkeletonAnimation *firstAnimation, GraphicsLoadOptions *options, GraphicsState *graphics, int fileName, int partOption)
{
    int skeleton;
    AnimatedModel *model;

    model = 0;
    skeleton = LoadFieldSkeleton(fileName, partOption, (int)options, graphics);
    if (skeleton) {
        model = MakeFieldModel(frameRate, skeleton, graphics, firstAnimation);
    }
    return model;
}

/* WHAT IT DOES: Makes a matrix treat y as z and z as y.
 * HOW: Exchanges the second and third row and then the second and third column. Nothing calls
 *      it.
 * Entry: the matrix.
 * Exit: nothing; the matrix is changed. */
/* @implements 0x00638F08 ff7 SwapMatrixAxesYZ */
void SwapMatrixAxesYZ(SwappedMatrix *matrix)
{
    int kept;

    kept = matrix->m10;
    matrix->m10 = matrix->m20;
    matrix->m20 = kept;
    kept = matrix->m11;
    matrix->m11 = matrix->m21;
    matrix->m21 = kept;
    kept = matrix->m12;
    matrix->m12 = matrix->m22;
    matrix->m22 = kept;
    kept = matrix->m13;
    matrix->m13 = matrix->m23;
    matrix->m23 = kept;
    kept = matrix->m01;
    matrix->m01 = matrix->m02;
    matrix->m02 = kept;
    kept = matrix->m11;
    matrix->m11 = matrix->m12;
    matrix->m12 = kept;
    kept = matrix->m21;
    matrix->m21 = matrix->m22;
    matrix->m22 = kept;
    kept = matrix->m31;
    matrix->m31 = matrix->m32;
    matrix->m32 = kept;
}

/* WHAT IT DOES: Turns a matrix of the field into one with floats.
 * HOW: Hands the call on to PsxMatrixToFloatColumns.
 * Entry: the matrix, the matrix that is written.
 * Exit: nothing. */
/* @implements 0x00639000 ff7 FieldMatrixToFloats */
void FieldMatrixToFloats(PsxTurnMatrix *source, Matrix4 *target)
{
    PsxMatrixToFloatColumns(source, target);
}

/* WHAT IT DOES: Takes a place of the field through a matrix.
 * HOW: Puts the three numbers into one record for TransformPointByColumns.
 * Entry: the matrix, the place, address of the result.
 * Exit: nothing; the result is written. */
/* @implements 0x00639015 ff7 TransformFieldPlace */
void TransformFieldPlace(Matrix4 *matrix, float x, float y, float z, TransformedPoint *result)
{
    int pointX;
    int thisPlaceY;
    int placeZ;

    pointX = *(int *)&x;
    thisPlaceY = *(int *)&y;
    placeZ = *(int *)&z;
    TransformPointByColumns(matrix, (FloatVector *)&pointX, result);
}

/* WHAT IT DOES: Fills the matrix that swaps the axes of the models, as these lie in another way
 *      than the field.
 * HOW: A plain matrix in which y becomes z and z becomes minus y: a quarter turn about x.
 * Entry: the matrix.
 * Exit: nothing. */
/* @implements 0x00639045 ff7 SetAxisSwapMatrix */
void SetAxisSwapMatrix(Matrix4 *matrix)
{
    MakeIdentityMatrix(matrix);
    matrix->m11 = 0.0f;
    matrix->m12 = 1.0f;
    matrix->m21 = -1.0f;
    matrix->m22 = 0.0f;
}

/* WHAT IT DOES: Makes the matrix of a model of the field with its axes swapped.
 * HOW: Multiplies the matrix, as floats, with the one that swaps the axes and clears the shift.
 *      Nothing calls it.
 * Entry: the matrix, the matrix that is written.
 * Exit: nothing. */
/* @implements 0x0063907E ff7 MakeFieldModelMatrix */
void MakeFieldModelMatrix(PsxTurnMatrix *source, Matrix4 *target)
{
    int axisMatrix[16];
    int floatMatrix[16];

    FieldMatrixToFloats(source, (Matrix4 *)floatMatrix);
    SetAxisSwapMatrix((Matrix4 *)axisMatrix);
    MultiplyMatrix((int)floatMatrix, (int)axisMatrix, (int)target);
    KeepMatrixRotation(target);
}

/* WHAT IT DOES: Makes the view matrices from the field's camera.
 * HOW: The camera of the renderer is left plain, as the field's models are placed in view space
 *      already. The camera of the field is kept as floats, and its inverse, turned over and
 *      without the shift.
 * Entry: the graphics record.
 * Exit: nothing; fieldViewMatrix, fieldInverseViewMatrix and axisSwapMatrix are set. */
/* @implements 0x006390C7 ff7 SetFieldCameraMatrices */
void SetFieldCameraMatrices(GraphicsState *graphics)
{
    int workMatrix[16];

    MakeIdentityMatrix((Matrix4 *)workMatrix);
    SetCameraMatrix((int)workMatrix, graphics);
    FieldMatrixToFloats((PsxTurnMatrix *)&fieldCamera[0].x, (Matrix4 *)fieldViewMatrix);
    InvertMatrix((float *)fieldViewMatrix, (Matrix4 *)workMatrix);
    TransposeMatrix((Matrix4 *)workMatrix, (Matrix4 *)fieldInverseViewMatrix);
    KeepMatrixRotation((Matrix4 *)fieldInverseViewMatrix);
    SetAxisSwapMatrix((Matrix4 *)axisSwapMatrix);
}

/* WHAT IT DOES: Sorts the models that are drawn by their depth, the farthest first.
 * HOW: Uses the sorting of the C library on records of 16 bytes.
 * Entry: nothing.
 * Exit: nothing; drawnModels is sorted. */
/* @implements 0x0063913B ff7 SortDrawnModels */
void SortDrawnModels(void)
{
    qsort((int)&drawnModels[0].model, drawnModelCount, 16, (int)CompareModelDepth);
}

/* WHAT IT DOES: Tells the sorting which of two models is drawn first.
 * HOW: The one that is farther away comes first.
 * Entry: the two entries of the list.
 * Exit: -1, 0 or 1. */
/* @implements 0x0063915D ff7 CompareModelDepth */
int CompareModelDepth(DrawnModelFirst *firstEntry, DrawnModelSecond *secondEntry)
{
    if (firstEntry->depth > secondEntry->depth) {
        return -1;
    }
    if (firstEntry->depth == secondEntry->depth) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Sets the place of a loaded model.
 * HOW: Stores the three numbers, which are floats, when there is a model.
 * Entry: the model, the place.
 * Exit: nothing. */
/* @implements 0x0063919C ff7 PlaceModelScene */
void PlaceModelScene(ModelScene *scene, int x, int y, int z)
{
    if (scene) {
        scene->placeX = x;
        scene->placeY = y;
        scene->placeZ = z;
    }
}

/* WHAT IT DOES: Tells whether a place is on the screen or near enough for a model to be seen.
 * HOW: While a script moves the view the answer is always yes. Otherwise the place may lie 40
 *      past the left and 80 past the right edge, 120 above the screen and up to 460 down.
 * Entry: place across and down the screen.
 * Exit: 1 when it is near, else 0. */
/* @implements 0x006391C2 ff7 IsModelNearScreen */
int IsModelNearScreen(s16 screenX, s16 screenY)
{
    if (scriptScrolls) {
        return 1;
    }
    if (screenY > fieldOriginY - 120 && (screenY < fieldOriginY + 460 && (screenX > fieldOriginX - 40 && screenX < fieldOriginX + 400))) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Places every shown model, turns it, lists it by depth, runs its effect and lets
 *      it blink.
 * HOW: Model places are sunk by 10. A model that is allowed to show, nearer than 0xF00 and near
 *      the screen gets its frame, tint, place in view space and its turn from its direction,
 *      256 for a full circle. Then the effects of the models are run, also for a model that is
 *      not shown. At last each shown model that may blink gets the shut eyes when its wait is
 *      over; the next wait is 64 to 95 frames.
 * Entry: nothing.
 * Exit: nothing; drawnModels and the models are changed. */
/* @implements 0x0063922B ff7 PlaceFieldModels */
void PlaceFieldModels(void)
{
    int oneStartClock[2];
    s16 myPlace[2];
    s16 height;
    int drawnCount;
    int index;
    int modelTurn[16];
    int curModel;
    int turnedMatrix[16];
    u8 effectLeft[8];
    int theSwappedMatrix[16];
    s16 oneScreenPlace[4];
    int viewX;
    int ownViewY;
    int oneViewZ;
    int spare;
    float angle;
    SkeletonAnimation *animation;
    int ownDepth;
    ModelScene *thisScene;

    ownDepth = 0;
    drawnCount = 0;
    if (fieldModels) {
        ReadClockCounter((int)oneStartClock);
        for (index = 0; index < fieldModelCount; index++) {
            myPlace[0] = (fieldModelStates[index].x >> 12) + fieldModelStates[index].offsetX;
            myPlace[1] = (fieldModelStates[index].y >> 12) + fieldModelStates[index].offsetY + modelShiftY[index];
            height = (fieldModelStates[index].z >> 12) + fieldModelStates[index].offsetZ + modelShiftZ[index] + (-10);
            fieldModels[index].placeX = myPlace[0];
            fieldModels[index].placeY = myPlace[1];
            fieldModels[index].placeZ = height;
            thisScene = fieldModels[index].scene;
            animation = thisScene->animation;
            if (fieldModels[index].shown && modelMayShow[index]) {
                ownDepth = ProjectFieldPoint((EffectScratchVector *)myPlace, (EffectScratchVector *)oneScreenPlace);
                if (ownDepth < 0xf00 && IsModelNearScreen(oneScreenPlace[0] + screenShiftX + 160, oneScreenPlace[1] + screenShiftY + 112)) {
                    drawnModels[drawnCount].model = index;
                    drawnModels[drawnCount].depth = ownDepth;
                    if (!thisScene->isShown) {
                        ShowSkeleton(1, (int)thisScene->skeleton);
                    }
                    thisScene->isShown = 1;
                    if (fieldTintColour != -0x7f000001 && fieldTintColour != -1) {
                        *(int *)modelLights[index] |= 4;
                        *(int *)((char *)modelLights[index] + 0x5a8) = fieldTintColour;
                    } else {
                        *(int *)modelLights[index] &= ~0x4;
                    }
                    if (fieldModels[index].effect == 1) {
                        *(int *)modelLights[index] &= ~0x1;
                    }
                    if (thisScene && thisScene->isShown) {
                        thisScene->isPaused = 1;
                        thisScene->frame = fieldModelStates[index].animFrame >> 4;
                        fieldModels[index].isDrawn = 1;
                        thisScene->holdsLastFrame = 1;
                    }
                    drawnCount++;
                    fieldModels[index].depth = ownDepth;
                    fieldModels[index].direction = fieldModelStates[index].direction;
                    TransformFieldPlace((Matrix4 *)fieldViewMatrix, (float)myPlace[0], (float)myPlace[1], (float)height, (TransformedPoint *)&viewX);
                    PlaceModelScene(thisScene, viewX, ownViewY, oneViewZ);
                    angle = (float)fieldModels[index].direction * directionToDegrees;
                    ((int (*)(int, int))MakeColumnRotationMatrixZ)(*(int *)&angle, (int)modelTurn);
                    MultiplyRotation((int)fieldViewMatrix, (int)modelTurn, (int)turnedMatrix);
                    MultiplyRotation((int)turnedMatrix, (int)axisSwapMatrix, (int)theSwappedMatrix);
                    KeepMatrixRotation((Matrix4 *)((int)thisScene + 100));
                    TransposeRotation((Matrix4 *)theSwappedMatrix, (Matrix4 *)((int)thisScene + 100));
                } else {
                    if (thisScene->isShown == 1) {
                        ShowSkeleton(0, (int)thisScene->skeleton);
                    }
                    thisScene->isShown = 0;
                    fieldModels[index].isDrawn = 0;
                }
            } else {
                if (thisScene->isShown == 1) {
                    ShowSkeleton(0, (int)thisScene->skeleton);
                }
                thisScene->isShown = 0;
                fieldModels[index].isDrawn = 0;
            }
        }
        for (curModel = 0; curModel < fieldModelCount; curModel++) {
            if (fieldModelStates[curModel].effectState != 1) {
                continue;
            }
            myPlace[0] = fieldModelStates[curModel].x >> 12;
            myPlace[1] = fieldModelStates[curModel].y >> 12;
            height = (fieldModelStates[curModel].z >> 12) - 10;
            ownDepth = ProjectFieldPoint((EffectScratchVector *)myPlace, (EffectScratchVector *)oneScreenPlace);
            if (ownDepth < 0xf00) {
                if (fieldModels[curModel].effect == 2 || fieldModels[curModel].effect == 6) {
                    *(int *)modelLights[curModel] &= ~0x1;
                }
                FindSplashFieldKind(fieldModels[curModel].effect, (EffectScratchVector *)oneScreenPlace);
                if (fieldModels[curModel].effect == 1) {
                    modelDrawnLate[curModel] = *(u8 *)fieldModelStates[curModel].effectArgs;
                }
                if (RunModelEffect(fieldModels[curModel].effect, fieldModels[curModel].scene, fieldModelStates[curModel].effectArgs, *(int *)myPlace, *(int *)&height, curModel, (int *)effectLeft) == 1) {
                    fieldModelStates[curModel].effectState = 2;
                }
                fieldModels[curModel].effect = effectLeft[0];
            }
        }
        for (curModel = 0; curModel < fieldModelCount; curModel++) {
            if (*(s8 *)&fieldModelStates[curModel].blinkOff == 1) {
                continue;
            }
            if (!fieldModels[curModel].isDrawn) {
                continue;
            }
            if (!fieldModelStates[curModel].blinkWait) {
                eyeCommand = 2;
                eyeCommandSecond = 2;
                eyeCommandMouth = 0;
                eyeCommandModel = curModel;
                fieldModelStates[curModel].blinkWait = (u8)((fieldRandomTable[blinkRandomPlace] & 0x1f) + 64);
                blinkRandomPlace++;
            } else {
                eyeCommand = 1;
                eyeCommandSecond = 1;
                eyeCommandMouth = 0;
                eyeCommandModel = curModel;
                fieldModelStates[curModel].blinkWait--;
            }
            SetModelEyes((EyeModel *)((int)fieldModels + curModel * 400), (EyeCommand *)&eyeCommand);
        }
        drawnModelCount = drawnCount;
        SortDrawnModels();
    }
}

/* WHAT IT DOES: Finds out which kind of water the field has when a splash effect runs.
 * HOW: Only for effects 8 and 9. Six fields have water, each a kind of its own; in three of
 *      them only a part of the screen counts.
 * Entry: number of the effect, place of the model on the screen.
 * Exit: 1 when the effect may run, else 0; splashFieldKind is set. */
/* @implements 0x00639AF5 ff7 FindSplashFieldKind */
int FindSplashFieldKind(int effect, EffectScratchVector *screenPlace)
{
    if (effect != 8 && effect != 9) {
        return 1;
    }
    splashFieldKind = 0;
    if (fieldNumber == 88) {
        if (screenPlace->x < 30) {
            return 0;
        }
        splashFieldKind = 2;
        return 1;
    }
    if (fieldNumber == 429) {
        if (screenPlace->y < -65) {
            return 0;
        }
        splashFieldKind = 3;
        return 1;
    }
    if (fieldNumber == 430) {
        splashFieldKind = 4;
        return 1;
    }
    if (fieldNumber == 435) {
        splashFieldKind = 5;
        return 1;
    }
    if (fieldNumber == 449) {
        if (screenPlace->y < 16) {
            return 0;
        }
        splashFieldKind = 1;
        return 1;
    }
    if (fieldNumber == 641) {
        splashFieldKind = 6;
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Adds a rectangle with a picture to those that are drawn.
 * HOW: Fills four corners: upper left, lower left, upper right, lower right. The palette is set
 *      only for images of a kind other than 2. The colour is grey of half strength, which
 *      leaves the picture as it is.
 * Entry: the drawing list, left and upper edge, depth, place in the picture, width and height
 *        in the picture, palette, width and height on the screen, kind of the images.
 * Exit: nothing. */
/* @implements 0x00639C1B ff7 AddFieldQuad */
void AddFieldQuad(DrawingList *drawingList, float left, float top, int depth, float pictureX, float pictureY, float pictureWidth, float pictureHeight, int palette, float width, float height, int imageKind)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;

    if (ReserveSpritePrimitives(1, drawingList)) {
        if (imageKind != 2) {
            *drawingList->currentPalette = palette;
            drawingList->lastPalette = palette;
        }
        upperLeft = drawingList->currentVertices;
        *(int *)&upperLeft->x = *(int *)&left;
        *(int *)&upperLeft->y = *(int *)&top;
        upperLeft->z = depth;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = -0x7f000001;
        upperLeft->specular = -0x1000000;
        upperLeft->u = *(int *)&pictureX;
        upperLeft->v = *(int *)&pictureY;
        cornerB = drawingList->currentVertices + 1;
        *(int *)&cornerB->x = *(int *)&left;
        cornerB->y = top + height;
        cornerB->z = depth;
        cornerB->rhw = 0x3f800000;
        cornerB->colour = -0x7f000001;
        cornerB->specular = -0x1000000;
        cornerB->u = *(int *)&pictureX;
        *(float *)&cornerB->v = pictureY + pictureHeight;
        curUpperRight = drawingList->currentVertices + 2;
        curUpperRight->x = left + width;
        *(int *)&curUpperRight->y = *(int *)&top;
        curUpperRight->z = depth;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = -0x7f000001;
        curUpperRight->specular = -0x1000000;
        *(float *)&curUpperRight->u = pictureX + pictureWidth;
        curUpperRight->v = *(int *)&pictureY;
        lowerRight = drawingList->currentVertices + 3;
        lowerRight->x = left + width;
        lowerRight->y = top + height;
        lowerRight->z = depth;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = -0x7f000001;
        lowerRight->specular = -0x1000000;
        *(float *)&lowerRight->u = pictureX + pictureWidth;
        *(float *)&lowerRight->v = pictureY + pictureHeight;
    }
}

/* WHAT IT DOES: Adds a rectangle with a picture and a colour to those that are drawn.
 * HOW: Works like AddFieldQuad, but the palette is always set and all corners get the given
 *      colour.
 * Entry: the drawing list, left and upper edge, depth, place in the picture, width and height
 *        in the picture, palette, width and height on the screen, the colour.
 * Exit: nothing. */
/* @implements 0x00639DC2 ff7 AddColouredFieldQuad */
void AddColouredFieldQuad(DrawingList *drawingList, float left, float top, int depth, float pictureX, float pictureY, float pictureWidth, float pictureHeight, int palette, float width, float height, int colourArg)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;

    if (ReserveSpritePrimitives(1, drawingList)) {
        *drawingList->currentPalette = palette;
        drawingList->lastPalette = palette;
        upperLeft = drawingList->currentVertices;
        *(int *)&upperLeft->x = *(int *)&left;
        *(int *)&upperLeft->y = *(int *)&top;
        upperLeft->z = depth;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = colourArg;
        upperLeft->specular = -0x1000000;
        upperLeft->u = *(int *)&pictureX;
        upperLeft->v = *(int *)&pictureY;
        cornerB = drawingList->currentVertices + 1;
        *(int *)&cornerB->x = *(int *)&left;
        cornerB->y = top + height;
        cornerB->z = depth;
        cornerB->rhw = 0x3f800000;
        cornerB->colour = colourArg;
        cornerB->specular = -0x1000000;
        cornerB->u = *(int *)&pictureX;
        *(float *)&cornerB->v = pictureY + pictureHeight;
        curUpperRight = drawingList->currentVertices + 2;
        curUpperRight->x = left + width;
        *(int *)&curUpperRight->y = *(int *)&top;
        curUpperRight->z = depth;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = colourArg;
        curUpperRight->specular = -0x1000000;
        *(float *)&curUpperRight->u = pictureX + pictureWidth;
        curUpperRight->v = *(int *)&pictureY;
        lowerRight = drawingList->currentVertices + 3;
        lowerRight->x = left + width;
        lowerRight->y = top + height;
        lowerRight->z = depth;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = colourArg;
        lowerRight->specular = -0x1000000;
        *(float *)&lowerRight->u = pictureX + pictureWidth;
        *(float *)&lowerRight->v = pictureY + pictureHeight;
    }
}

/* WHAT IT DOES: Adds a rectangle whose values stand in a record.
 * HOW: Copies the four corners with their places in the picture; they are drawn in full white.
 * Entry: the record.
 * Exit: nothing. */
/* @implements 0x00639F5F ff7 AddFieldQuadFromRecord */
void AddFieldQuadFromRecord(FieldQuad *quad)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;

    if (ReserveSpritePrimitives(1, quad->drawingList)) {
        *quad->drawingList->currentPalette = quad->palette;
        quad->drawingList->lastPalette = quad->palette;
        upperLeft = quad->drawingList->currentVertices;
        *(int *)&upperLeft->x = *(int *)&quad->upperLeftX;
        *(int *)&upperLeft->y = *(int *)&quad->upperLeftY;
        upperLeft->z = quad->depth;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = -1;
        upperLeft->specular = -0x1000000;
        upperLeft->u = quad->upperLeftU;
        upperLeft->v = quad->upperLeftV;
        cornerB = quad->drawingList->currentVertices + 1;
        *(int *)&cornerB->x = quad->lowerLeftX;
        *(int *)&cornerB->y = *(int *)&quad->lowerLeftY;
        cornerB->z = quad->depth;
        cornerB->rhw = 0x3f800000;
        cornerB->colour = -1;
        cornerB->specular = -0x1000000;
        cornerB->u = quad->lowerLeftU;
        cornerB->v = quad->lowerLeftV;
        curUpperRight = quad->drawingList->currentVertices + 2;
        *(int *)&curUpperRight->x = *(int *)&quad->upperRightX;
        *(int *)&curUpperRight->y = quad->upperRightY;
        curUpperRight->z = quad->depth;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = -1;
        curUpperRight->specular = -0x1000000;
        curUpperRight->u = quad->upperRightU;
        curUpperRight->v = quad->upperRightV;
        lowerRight = quad->drawingList->currentVertices + 3;
        *(int *)&lowerRight->x = quad->lowerRightX;
        *(int *)&lowerRight->y = quad->lowerRightY;
        lowerRight->z = quad->depth;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = -1;
        lowerRight->specular = -0x1000000;
        lowerRight->u = quad->lowerRightU;
        lowerRight->v = quad->lowerRightV;
    }
}

/* WHAT IT DOES: Gives the textures of the layers new colours.
 * HOW: Images of kind 2 have no palettes and are left alone. Otherwise the pages of layer 2,
 *      and of layers 3 and 4 when they are loaded, are gone through; pages without a texture
 *      are left out.
 * Entry: the first two and the last value for WriteSpritePalette, and the colours.
 * Exit: nothing. */
/* @implements 0x0063A138 ff7 UpdateTilePagePalettes */
void UpdateTilePagePalettes(int firstColour, int colourCount, int colours, int paletteOption)
{
    u16 page;

    if (fieldImageKind == 2) {
    } else {
        for (page = layer2FirstPage; page < layer2EndPage; page++) {
            if (*(int *)((char *)tilePages[page] + 12)) {
                WriteSpritePalette(firstColour, colourCount, (PaletteRow *)colours, paletteOption, *(int *)((char *)tilePages[page] + 8));
            }
        }
        if (layer3Loaded) {
            for (page = layer3FirstPage; page <= layer3LastPage; page++) {
                if (*(int *)((char *)tilePages[page] + 12)) {
                    WriteSpritePalette(firstColour, colourCount, (PaletteRow *)colours, paletteOption, *(int *)((char *)tilePages[page] + 8));
                }
            }
        }
        if (layer4Loaded) {
            for (page = layer4FirstPage; page < layer4EndPage; page++) {
                if (*(int *)((char *)tilePages[page] + 12)) {
                    WriteSpritePalette(firstColour, colourCount, (PaletteRow *)colours, paletteOption, *(int *)((char *)tilePages[page] + 8));
                }
            }
        }
    }
}

/* WHAT IT DOES: Takes the camera of a running movie in place of the field's, and gives the
 *      field's back afterwards.
 * HOW: The movie has a camera for each of its frames; its three axes and its place are copied.
 *      The field's own camera comes back from its copy once, when the movie is over or its
 *      camera is not wanted.
 * Entry: nothing.
 * Exit: nothing; the camera and the view matrices are set. */
/* @implements 0x0063A2B6 ff7 UseMovieCamera */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void UseMovieCamera(void)
{
    int j;
    FieldSection *frameCamera;
    int axis;

    if (!moviePlaying || movieCameraOff == 1) {
        if (fieldCameraReplaced) {
            fieldCameraReplaced = 0;
            memcpy(&fieldCamera[0].x, (const void *)savedFieldCamera, 30);
            SetFieldCameraMatrices(GetGraphicsState());
            activeCamera = fieldCameraSection;
        }
        movieCameraActive = 0;
    } else {
        fieldCameraReplaced = 1;
        frameCamera = GetMovieCameraFrame();
        activeCamera = frameCamera;
        for (axis = 0; axis < 3; axis++) {
            fieldCameraOffset[axis] = *(int *)((char *)activeCamera + axis * 4 + 20);
            for (j = 0; j < 3; j++) {
                *(s16 *)((char *)fieldCamera + axis * 6 + j * 2) = *(s16 *)((char *)activeCamera + axis * 6 + j * 2);
            }
        }
        SetFieldCameraMatrices(GetGraphicsState());
        movieCameraActive = 1;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws the tiles of the second layer from the back up to a depth.
 * HOW: Calls DrawLayer2Tiles for all tiles. Nothing calls it.
 * Entry: the depth.
 * Exit: nothing. */
/* @implements 0x0063A3CC ff7 DrawLayer2Behind */
void DrawLayer2Behind(s16 depth)
{
    DrawLayer2Tiles(0, layer2TileCount, layer2ViewX, layer2ViewY, 0, depth);
}

/* WHAT IT DOES: Draws the whole picture of the field for one frame.
 * HOW: The order is: the movie, the pages of the background behind, the models, the pointing
 *      hand, then in the second pass the splashes, the drawings that waited, the see-through
 *      models, the pages in front, the rain, the fade, and last the message windows. A late
 *      frame is not drawn. With fieldPictureHidden set only the movie and the windows are
 *      drawn.
 * Entry: the graphics record.
 * Exit: always 1. */
/* @implements 0x0063A3F9 ff7 DrawFieldFrame */
int DrawFieldFrame(GraphicsState *graphics)
{
    int oneSplash;
    int modelNumber;
    int zero;
    int i;
    int theFirstZero;
    int spareB;
    int startClock[2];
    int endClock[2];
    ModelScene *theScene;

    theFirstZero = 0;
    spareB = 0;
    zero = 0;
    if (fieldModels) {
        ReadClockCounter((int)startClock);
        ApplyFieldScreenShift();
        if (fieldFrameLate) {
            ToggleFieldPointer();
            return 1;
        }
        BeginScene(0, graphics);
        if (!IsMovieStopped()) {
            DrawMovieFrame(GetScreenSurface(1));
        }
        if (!fieldPictureHidden) {
            if (!moviePlaying || (moviesLocked == 1 || fieldShownUnderMovie == 1)) {
                SetRenderFeature(2, 0, graphics);
                BuildFieldTileLists(layer2ViewX, layer2ViewY);
                DrawTilePages(graphics, 0, 15);
                DrawTilePages(graphics, 26, 33);
            }
            SetRenderFeature(2, 1, graphics);
            for (i = 0; i < fieldModelCount; i++) {
                if (modelDrawnLate[i]) {
                    continue;
                }
                modelNumber = i;
                theScene = fieldModels[modelNumber].scene;
                if (theScene->isShown) {
                    DrawSkeletonFrame(theScene->frame, theScene->animation, (ModelStance *)((int)theScene + 56), theScene->skeleton, theScene->graphics);
                }
            }
            if (!moviePlaying || (moviesLocked == 1 || fieldShownUnderMovie == 1)) {
                UpdateFieldPointer();
                if (pointerQuadUsed) {
                    SetRenderFeature(2, 0, graphics);
                    DrawSpriteBlocks((DrawingList *)pointerQuad, graphics);
                }
            }
            StartDrawPass(1, graphics);
            SetRenderFeature(2, 0, graphics);
            for (oneSplash = 0; oneSplash < 4; oneSplash++) {
                DrawSpriteBlocks((DrawingList *)splashQuads[oneSplash], graphics);
            }
            DrawDeferredDrawings(graphics);
            UseBlendState(0, graphics);
            ForceBlendState(0, graphics);
            for (i = 0; i < fieldModelCount; i++) {
                if (modelDrawnLate[i]) {
                    modelNumber = i;
                    theScene = fieldModels[modelNumber].scene;
                    MakeModelSeeThrough((int)theScene->skeleton, (int)graphics);
                    if (theScene->isShown) {
                        DrawSkeletonFrame(theScene->frame, theScene->animation, (ModelStance *)((int)theScene + 56), theScene->skeleton, theScene->graphics);
                    }
                    *(int *)modelLights[i] |= 1;
                }
            }
            StopForcedBlendState(graphics);
            if (!moviePlaying || (moviesLocked == 1 || fieldShownUnderMovie == 1)) {
                DrawTilePages(graphics, 15, 26);
                DrawTilePages(graphics, 33, 42);
            }
            DrawFieldRain();
            DrawFieldFade(graphics);
        }
        if (openWindowCount) {
            SetFieldWindowOffsetY(0);
            DrawFieldWindows((MessageWindow *)&fieldWindows[0].text, 4, fieldState->drawBuffer ^ 1);
            FlushFieldWindows();
            SetViewport(fieldViewX, fieldViewY, fieldViewWidth, fieldViewHeight, graphics);
        }
        EndScene(graphics);
        ReadClockCounter((int)endClock);
        if (graphics->drawStats) {
            SubtractClockTime((int)endClock, (int)startClock, (int)graphics->drawStats + 160);
        }
    }
    return 1;
}
