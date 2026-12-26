#include "game.h"

/* WHAT IT DOES: Loads the skeleton of a rider or a vehicle with the models of its bones.
 * HOW: Reads the skeleton file from the disk or, with the archive, through the settings for
 *      files inside the options. Then gets it ready for drawing and shows it.
 * Entry: the name of the skeleton file; the folder of the models or 0; the options for loading;
 *        the graphics record.
 * Exit: returns 1, or 0 when the file is missing. */
/* @implements 0x0065B7B0 ff7 Object::LoadHighwaySkeleton */
int Object::LoadHighwaySkeleton(int fileName, int modelFolder, int options, GraphicsState *graphics)
{
    int folder;

    folder = 0;
    if (!highwayUsesArchive) {
        *(int *)this = LoadSkeletonByName(folder, fileName);
    } else {
        *(int *)this = LoadSkeletonText(options + 64, folder, fileName);
    }
    if (*(int *)this) {
        PrepareSkeleton(modelFolder, *(int *)this, options, (int)graphics);
        ShowSkeleton(1, *(int *)this);
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Makes the record that plays the animations of a rider or a vehicle.
 * HOW: Gives it the skeleton and its first animation.
 * Entry: the frames in a second; the graphics record; the first animation.
 * Exit: returns 1, or 0 without memory. */
/* @implements 0x0065B83F ff7 Object::MakeHighwayAnimatedModel */
int Object::MakeHighwayAnimatedModel(int frameRate, GraphicsState *graphics, SkeletonAnimation *animation)
{
    ((HighwayModelPlayer *)this)->animated = CreateAnimatedModel(frameRate, 0, ((HighwayModelPlayer *)this)->skeleton, graphics);
    if (((HighwayModelPlayer *)this)->animated) {
        SetModelAnimation(0, animation, ((HighwayModelPlayer *)this)->animated);
        ((HighwayModelPlayer *)this)->animated->catchesUpFrames = 0;
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Loads one animation by its name.
 * HOW: ConvertAnimationText gets the name with ".anm" and the name with ".A"; when it answers 0
 *      nothing is loaded. Whether the archive is used decides which of the two loaders reads
 *      the second name.
 * Entry: options = the options for loading; baseName = the name
 * Exit: returns the animation, or 0 */
/* @implements 0x0065B89E ff7 Object::LoadHighwayAnimation */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
SkeletonAnimation *Object::LoadHighwayAnimation(int options, int baseName)
{
    SkeletonAnimation *theAnimation;
    int textName[64];
    int binaryName[64];

    strcpy((char *)textName, (const char *)baseName);
    strcat((char *)textName, (const char *)".anm");
    strcpy((char *)binaryName, (const char *)baseName);
    strcat((char *)binaryName, (const char *)".A");
    if (!ConvertAnimationText((PathBuffer *)textName, binaryName)) {
        return 0;
    }
    if (!highwayUsesArchive) {
        theAnimation = LoadAnimationByName(binaryName);
    } else {
        theAnimation = LoadAnimation((GraphicsLoadOptions *)(options + 64), binaryName);
    }
    return theAnimation;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads a list of animations.
 * HOW: Counts the names up to the first zero, takes memory for as many, and loads them one
 *      after the other. A name that starts with a star is left out.
 * Entry: this = the model whose list is filled; folder = the folder, or 0; names = the names;
 *        options = the options for loading
 * Exit: returns 1, or 0 when memory or a file is missing */
/* @implements 0x0065B9AA ff7 Object::LoadHighwayAnimations */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int Object::LoadHighwayAnimations(int folder, int *names, int options)
{
    int i;
    int count;
    SkeletonAnimation *animation;
    int path[64];

    count = 0;
    animation = 0;
    while (names[count]) {
        count++;
    }
    ((HighwayModelAnimations *)this)->animationCount = count;
    ((HighwayModelAnimations *)this)->animations = (int *)AllocSnowboardMemory(((HighwayModelAnimations *)this)->animationCount * 4);
    if (!((HighwayModelAnimations *)this)->animations) {
        return 0;
    }
    count = 0;
    for (i = 0; i < ((HighwayModelAnimations *)this)->animationCount; i++) {
        if (*(s8 *)names[i] == 42) {
            continue;
        }
        if (folder && strlen((const char *)folder) > 0) {
            strcpy((char *)path, (const char *)folder);
            strcat((char *)path, (const char *)"\\");
            strcat((char *)path, (const char *)names[i]);
        } else {
            strcpy((char *)path, (const char *)names[i]);
        }
        animation = this->LoadHighwayAnimation(options, (int)path);
        if (animation) {
            ((HighwayModelAnimations *)this)->animations[count] = (int)animation;
            count++;
        } else {
            return 0;
        }
    }
    ((HighwayModelAnimations *)this)->animationCount = count;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads one model of a rider or a vehicle with all its animations.
 * HOW: Loads the skeleton, then the animations, then makes the record that plays them, starting
 *      with the first.
 * Entry: the row of the table of models; the options for loading; the graphics record.
 * Exit: returns 1, or 0 when something is missing. */
/* @implements 0x0065BBBB ff7 Object::LoadHighwayActorModel */
int Object::LoadHighwayActorModel(HighwayModelRow *tableRow, GraphicsLoadOptions *options, GraphicsState *graphics)
{
    if (!this->LoadHighwaySkeleton(tableRow->skeletonFile, tableRow->modelFolder, (int)options, graphics)) {
        return 0;
    }
    if (!this->LoadHighwayAnimations(tableRow->animationFolder, (int *)((int)tableRow + 16), (int)options)) {
        return 0;
    }
    if (!this->MakeHighwayAnimatedModel(tableRow->frameRate, graphics, (SkeletonAnimation *)*((HighwayLoadedModel *)this)->animations)) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Frees one model of a rider or a vehicle.
 * HOW: Frees the skeleton and each animation, takes both out of the playing record so that they
 *      are not freed twice, then frees that record and the list.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065BC39 ff7 Object::FreeHighwayActorModel */
void Object::FreeHighwayActorModel(void)
{
    int *animations;
    int theI;

    FreeSkeleton((Skeleton *)((HighwayFreedModel *)this)->skeleton);
    ((HighwayFreedModel *)this)->skeleton = 0;
    for (theI = 0; theI < ((HighwayFreedModel *)this)->animationCount; theI++) {
        FreeAnimation(((HighwayFreedModel *)this)->animations[theI]);
        ((HighwayFreedModel *)this)->animations[theI] = 0;
    }
    ((HighwayFreedModel *)this)->animated->animation = 0;
    ((HighwayFreedModel *)this)->animated->skeleton = 0;
    FreeAnimatedModel(((HighwayFreedModel *)this)->animated);
    ((HighwayFreedModel *)this)->animated = 0;
    animations = ((HighwayFreedModel *)this)->animations;
    FreeSnowboardMemory((int)animations);
}

/* WHAT IT DOES: Shows or hides one model of a rider or a vehicle.
 * HOW: Sets the mark that it is played and switches the parts of its skeleton.
 * Entry: 1 to show it, 0 to hide it.
 * Exit: returns this. */
/* @implements 0x0065BCEC ff7 Object::ShowHighwayActorModel */
HighwaySwitchedModel *Object::ShowHighwayActorModel(int isShown)
{
    ((HighwaySwitchedModel *)this)->animated->isPlaying = isShown;
    ShowSkeleton(isShown, ((HighwaySwitchedModel *)this)->animated->skeleton);
    return (HighwaySwitchedModel *)this;
}

/* WHAT IT DOES: Starts another animation of a model.
 * HOW: Takes the wished number, or goes on from the present one by a step, and holds it within
 *      the list. Then sets the playing record to it with one repeat and the present frame,
 *      takes the time of the first frame, and multiplies the root places by the scale. Nothing
 *      calls it.
 * Entry: the number of the animation; the step, or 0 to use the number; the mark that all
 *        matrices are to be worked out ahead.
 * Exit: nothing. */
/* @implements 0x0065BD20 ff7 Object::PlayHighwayAnimation */
void Object::PlayHighwayAnimation(int animationNumber, int step, int storesMatrices)
{
    int animation;

    if (step) {
        ((HighwayStartedModel *)this)->animationNumber += step;
    } else {
        ((HighwayStartedModel *)this)->animationNumber = animationNumber;
    }
    if (((HighwayStartedModel *)this)->animationNumber < 0) {
        ((HighwayStartedModel *)this)->animationNumber = 0;
    }
    if (((HighwayStartedModel *)this)->animationNumber >= ((HighwayStartedModel *)this)->animationCount) {
        ((HighwayStartedModel *)this)->animationNumber = ((HighwayStartedModel *)this)->animationCount - 1;
    }
    animation = ((HighwayStartedModel *)this)->animations[((HighwayStartedModel *)this)->animationNumber];
    if (animation) {
        ((HighwayStartedModel *)this)->animated->isPlaying = 1;
        ((HighwayStartedModel *)this)->animated->startFrame = 0;
        ((HighwayStartedModel *)this)->animated->frameStep = 1;
        ((HighwayStartedModel *)this)->animated->catchesUp = 0;
        ((HighwayStartedModel *)this)->animated->repeatsLeft = 1;
        ((HighwayStartedModel *)this)->animated->repeats = 1;
        ((HighwayStartedModel *)this)->animated->nextFrame = ((HighwayStartedModel *)this)->frame;
        ((HighwayStartedModel *)this)->animated->animation = (SkeletonAnimation *)animation;
        ((HighwayStartedModel *)this)->animated->frameCount = *(int *)((char *)animation + 4);
        ReadClockCounter((int)((HighwayStartedModel *)this)->animated + 196);
        AddClockTime((int)((HighwayStartedModel *)this)->animated + 188, (int)((HighwayStartedModel *)this)->animated + 196);
        ((int (*)(int, int))ScaleAnimation)(((HighwayStartedModel *)this)->animated->scale, animation);
        if (storesMatrices) {
            StoreAnimationMatrices(((HighwayStartedModel *)this)->animated->animation, ((HighwayStartedModel *)this)->animated->skeleton);
        }
    }
}

/* WHAT IT DOES: Draws one model of a rider or a vehicle in its present frame.
 * HOW: A wrong number of the animation becomes 0, and the frame is held within the animation.
 *      Nothing is drawn when the model is hidden.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0065BE83 ff7 Object::DrawHighwayActorModel */
void Object::DrawHighwayActorModel(GraphicsState *graphics)
{
    HighwayDrawnPlayer *drawnModel;
    HighwayDrawnPlayer *animated;
    int lastFrame;

    if (((HighwayDrawnModel *)this)->animationNumber < 0 || ((HighwayDrawnModel *)this)->animationNumber >= ((HighwayDrawnModel *)this)->animationCount) {
        ((HighwayDrawnModel *)this)->animationNumber = 0;
    }
    lastFrame = *(int *)((char *)((HighwayDrawnModel *)this)->animations[((HighwayDrawnModel *)this)->animationNumber] + 4) - 1;
    if (((HighwayDrawnModel *)this)->frame < 0) {
        ((HighwayDrawnModel *)this)->frame = 0;
    }
    if (((HighwayDrawnModel *)this)->frame > lastFrame) {
        ((HighwayDrawnModel *)this)->frame = lastFrame;
    }
    animated = ((HighwayDrawnModel *)this)->animated;
    animated->nextFrame = ((HighwayDrawnModel *)this)->frame;
    if (((HighwayDrawnModel *)this)->animated->isPlaying) {
        drawnModel = ((HighwayDrawnModel *)this)->animated;
        DrawSkeletonFrame(((HighwayDrawnModel *)this)->frame, (SkeletonAnimation *)((HighwayDrawnModel *)this)->animations[((HighwayDrawnModel *)this)->animationNumber], (ModelStance *)((int)drawnModel + 56), ((HighwayDrawnModel *)this)->skeleton, graphics);
    }
}

/* WHAT IT DOES: Loads the models of all ten actor kinds.
 * HOW: Each row of the table has 60 bytes; its first word says how many models the kind has.
 *      They are the same files loaded again, one for each of the three enemies.
 * Entry: this = the list to fill; options = the options for loading; graphics = the graphics
 *        record
 * Exit: returns 1, or 0 when memory or a model is missing */
/* @implements 0x0065BF4B ff7 Object::LoadHighwayActorModelList */
int Object::LoadHighwayActorModelList(GraphicsLoadOptions *options, GraphicsState *graphics)
{
    int curResult;
    int copyIndex;
    int rowCount;
    int *table;
    int row;
    int ownModelNumber;

    table = (int *)highwayActorModelTable;
    rowCount = 10;
    ((HighwayModelsLoad *)this)->modelCount = 0;
    for (row = 0; row < rowCount; row++) {
        ((HighwayModelsLoad *)this)->modelCount += *(int *)((char *)table + row * 60);
    }
    ((HighwayModelsLoad *)this)->models = (int)AllocSnowboardMemory(((HighwayModelsLoad *)this)->modelCount * 24);
    if (!((HighwayModelsLoad *)this)->models) {
        return 0;
    }
    ownModelNumber = 0;
    for (row = 0; row < rowCount; row++) {
        for (copyIndex = 0; copyIndex < *(int *)((char *)table + row * 60); copyIndex++) {
            curResult = ((Object *)&((Block24 *)((HighwayModelsLoad *)this)->models)[ownModelNumber])->LoadHighwayActorModel((HighwayModelRow *)((int)table + row * 60), options, graphics);
            if (!curResult) {
                return 0;
            }
            ownModelNumber++;
        }
    }
    return 1;
}

/* WHAT IT DOES: Frees the models of the riders and the vehicles.
 * HOW: Frees one after the other and then the list.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065C054 ff7 Object::FreeHighwayActorModelList */
void Object::FreeHighwayActorModelList(void)
{
    int models;
    int i;

    for (i = 0; i < ((HighwayActorModelsFree *)this)->modelCount; i++) {
        ((Object *)(((HighwayActorModelsFree *)this)->models + i * 24))->FreeHighwayActorModel();
    }
    models = ((HighwayActorModelsFree *)this)->models;
    FreeSnowboardMemory(models);
}

/* WHAT IT DOES: Moves the animations of all models on by the clock and draws them.
 * HOW: For each model that is played it compares the clock with the time of the next frame.
 *      With catching up on, all frames that are due are counted, unless more than a second was
 *      missed. At the end an animation holds its last frame, starts again, counts a repeat down
 *      or calls its own routine; if none of these is set the model is hidden. Nothing calls it:
 *      the chase chooses the frames itself and draws with DrawHighwayActorModels.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0065C0A7 ff7 Object::PlayHighwayActorModels */
void Object::PlayHighwayActorModels(GraphicsState *graphics)
{
    int thisDifference[2];
    int makesUp;
    int isDrawn;
    HighwayTimedPlayer *player;
    int clockNow[2];
    ClockTime *oneNow;
    int theI;

    oneNow = (ClockTime *)clockNow;
    ReadClockCounter((int)oneNow);
    for (theI = 0; theI < ((HighwayTimedModels *)this)->modelCount; theI++) {
        isDrawn = 0;
        player = ((HighwayTimedModel *)((HighwayTimedModels *)this)->models)[theI].animated;
        if (!player || !player->isPlaying) {
            continue;
        }
        if (CompareClockTimes(oneNow, (ClockTimeSecond *)((int)player + 196)) >= 0) {
            if (player->catchesUp) {
                makesUp = 1;
                if (!player->isHalted) {
                    player->nextFrame += player->frameStep;
                }
                SubtractClockTime((int)oneNow, (int)player + 196, (int)thisDifference);
                if ((float)(u32)thisDifference[0] > graphics->clockFrequency) {
                    makesUp = 0;
                    *(Block8 *)((char *)player + 196) = *(Block8 *)oneNow;
                    AddClockTime((int)player + 188, (int)player + 196);
                }
                if (makesUp) {
                    while (CompareClockTimes(oneNow, (ClockTimeSecond *)((int)player + 196)) >= 0) {
                        AddClockTime((int)player + 188, (int)player + 196);
                        if (!player->isHalted) {
                            player->nextFrame += player->frameStep;
                        } else {
                            break;
                        }
                    }
                }
            } else {
                if (CompareClockTimes(oneNow, (ClockTimeSecond *)((int)player + 196)) >= 0) {
                    *(Block8 *)((char *)player + 196) = *(Block8 *)oneNow;
                    AddClockTime((int)player + 188, (int)player + 196);
                }
                if (!player->isHalted) {
                    player->nextFrame += player->frameStep;
                }
            }
            if (player->nextFrame >= player->frameCount) {
                if (player->holdsLastFrame) {
                    player->nextFrame = player->frameCount - 1;
                    isDrawn = 1;
                } else {
                    player->nextFrame = player->startFrame;
                    if (player->loops) {
                        isDrawn = 1;
                    } else if (player->repeatsLeft > 0) {
                        player->repeatsLeft--;
                        isDrawn = 1;
                    } else if (player->endRoutine) {
                        isDrawn = ((int (*)(int))player->endRoutine)((int)player);
                    } else {
                        ShowSkeleton(0, player->skeleton);
                    }
                }
            } else {
                isDrawn = 1;
            }
        } else {
            isDrawn = 1;
        }
        if (isDrawn) {
            ((Object *)(((HighwayTimedModels *)this)->models + theI * 24))->DrawHighwayActorModel(graphics);
        }
    }
}

/* WHAT IT DOES: Draws all models of the riders and the vehicles that are shown.
 * HOW: Goes through the list and leaves out the hidden ones.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0065C370 ff7 Object::DrawHighwayActorModels */
void Object::DrawHighwayActorModels(GraphicsState *graphics)
{
    int *animated;
    int theI;

    for (theI = 0; theI < ((HighwayModelsDraw *)this)->modelCount; theI++) {
        animated = ((HighwayListedModel *)((HighwayModelsDraw *)this)->models)[theI].animated;
        if (animated && *animated) {
            ((Object *)(((HighwayModelsDraw *)this)->models + theI * 24))->DrawHighwayActorModel(graphics);
        }
    }
}
