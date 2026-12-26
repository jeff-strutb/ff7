#include "game.h"

/* WHAT IT DOES: Frees all models of the race.
 * HOW: Goes through the list and frees skeleton, animated model and animations of each, then
 *      the list.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x007651A0 ff7 FreeRaceModels */
int FreeRaceModels(void)
{
    int animation;
    int model;

    if (raceModels) {
        for (model = 0; model < raceModelCount; model++) {
            if (raceModels[model].animatedModel) {
                if (raceModels[model].animatedModel->skeleton) {
                    FreeSkeleton(raceModels[model].animatedModel->skeleton);
                }
                FreeMemory((int)raceModels[model].animatedModel, "C:\\FF7\\chocobo\\ch_chr.cpp", 139);
                raceModels[model].animatedModel = 0;
            }
            for (animation = 0; animation < raceModels[model].animationCount; animation++) {
                if (raceModels[model].animations && raceModels[model].animations[animation]) {
                    FreeAnimation(raceModels[model].animations[animation]);
                    raceModels[model].animations[animation] = 0;
                }
            }
            if (raceModels[model].animations) {
                FreeMemory((int)raceModels[model].animations, "C:\\FF7\\chocobo\\ch_chr.cpp", 153);
                raceModels[model].animations = 0;
            }
        }
        FreeMemory((int)raceModels, "C:\\FF7\\chocobo\\ch_chr.cpp", 158);
        raceModels = 0;
    }
    return 1;
}

/* WHAT IT DOES: Loads the models of a race: six chocobos, ten riders and the things that stand
 *      in the course.
 * HOW: The long course has 31 models, the short one 35. Each gets its starting values, a size
 *      of 640 in 4096, and blend kind 4, or 1 when it shines through. The animations are loaded
 *      and scaled, then the skeleton with its parts, and the matrices of all frames are worked
 *      out ahead. Models 6 to 15, the riders, are marked to be drawn 10 units off their height.
 *      Four models of the short course are turned by a further half turn.
 * Entry: options for loading, the graphics record, and nonzero for the short course.
 * Exit: 1, or 0 when memory or a model is missing. */
/* @implements 0x00765360 ff7 LoadRaceModels */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadRaceModels(GraphicsLoadOptions *options, GraphicsState *graphics, int shortCourse)
{
    int drive;
    int namePart[64];
    RaceModelChoice *choicesHeld;
    int folderPart[64];
    int theEndingPart[64];
    u16 animationIndex;
    u16 thisModel;
    RaceModel *raceModel;
    int count;
    int theModelFolder[64];
    int filePath[64];

    if (!shortCourse) {
        count = 31;
        choicesHeld = (RaceModelChoice *)longCourseModels;
    } else {
        count = 35;
        choicesHeld = (RaceModelChoice *)shortCourseModels;
    }
    raceModelCount = count;
    raceModelCleared = 0;
    raceModels = (RaceModelList *)AllocateMemory(raceModelCount * 60, "C:\\FF7\\chocobo\\ch_chr.cpp", 187);
    if (!raceModels) {
        return 0;
    }
    if (raceUsesArchive) {
        options->fromArchive = 1;
        options->archiveNumber = 7;
        options->nameRoutine = 0;
    }
    for (thisModel = 0; thisModel < raceModelCount; thisModel++) {
        raceModel = (RaceModel *)((int)raceModels + thisModel * 60);
        raceModel->x = 0;
        raceModel->y = 0;
        raceModel->z = 0;
        raceModel->blue = 128;
        raceModel->green = 128;
        raceModel->red = 128;
        raceModel->size = 640;
        if (choicesHeld[thisModel].blended == 1) {
            raceModel->blended = 1;
        } else {
            raceModel->blended = 0;
        }
        if (!raceModel->blended) {
            InitLoadOptions(options);
            if (raceUsesArchive) {
                options->fromArchive = 1;
                options->archiveNumber = 7;
                options->nameRoutine = 0;
            }
            options->flags |= 0x2100000;
            SetLoadBlendMode(4, options);
        } else {
            InitLoadOptions(options);
            if (raceUsesArchive) {
                options->fromArchive = 1;
                options->archiveNumber = 7;
                options->nameRoutine = 0;
            }
            options->flags |= 0x2100000;
            SetLoadBlendMode(1, options);
        }
        options->scale = (float)raceModel->size / 4096.0f * 30.4309f;
        raceModel->number = thisModel;
        raceModel->animationCount = raceModelFiles[choicesHeld[thisModel].fileSet].animationCount;
        if (thisModel >= 16 || thisModel < 6) {
            raceModel->atOwnHeight = 1;
        } else {
            raceModel->atOwnHeight = 0;
        }
        raceModel->shown = 0;
        raceModel->active = 1;
        raceModel->animation = 0;
        raceModel->lastAnimation = 0;
        raceModel->turnedAround = 0;
        if (shortCourse && (thisModel == 17 || (thisModel == 19 || (thisModel == 22 || thisModel == 31)))) {
            raceModel->turnedAround = 1;
        }
        raceModel->animations = (int *)AllocateMemory(raceModel->animationCount * 4, "C:\\FF7\\chocobo\\ch_chr.cpp", 251);
        for (animationIndex = 0; animationIndex < raceModel->animationCount; animationIndex++) {
            strcpy((char *)filePath, (const char *)raceFilePath);
            if (!raceUsesArchive) {
                strcat((char *)filePath, (const char *)*(int *)((char *)raceModelFiles + choicesHeld[thisModel].fileSet * 48 + animationIndex * 4 + 8));
            } else {
                strcat((char *)filePath, (const char *)*(int *)((char *)raceModelArchiveFiles + choicesHeld[thisModel].fileSet * 48 + animationIndex * 4 + 4));
            }
            raceModel->animations[animationIndex] = (int)LoadRaceAnimation(options, (PathBuffer *)filePath);
            ScaleAnimation((float)raceModel->size / 4096.0f * 30.4309f, raceModel->animations[animationIndex]);
        }
        if (raceModel->animationCount > 0) {
            strcpy((char *)filePath, (const char *)raceFilePath);
            if (!raceUsesArchive) {
                strcat((char *)filePath, (const char *)raceModelFiles[choicesHeld[thisModel].fileSet].skeletonName);
            } else {
                strcat((char *)filePath, (const char *)raceModelArchiveFiles[choicesHeld[thisModel].fileSet].skeletonName);
            }
            _splitpath((int)filePath, (int)&drive, (int)folderPart, (int)namePart, (int)theEndingPart);
            strcpy((char *)theModelFolder, (const char *)&drive);
            strcat((char *)theModelFolder, (const char *)folderPart);
            raceModel->animatedModel = LoadRaceModel(30, (SkeletonAnimation *)*raceModel->animations, options, graphics, (int)filePath, (int)theModelFolder);
            for (animationIndex = 0; animationIndex < raceModel->animationCount; animationIndex++) {
                StoreAnimationMatrices((SkeletonAnimation *)raceModel->animations[animationIndex], raceModel->animatedModel->skeleton);
            }
            SelectRaceModelAnimation(raceModel, 0);
            if (!raceModel->animatedModel) {
                return 0;
            }
            raceModel->animatedModel->isPlaying = 1;
        }
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads the pictures that stand in the race course: plants, animals, boats, fire
 *      and the like.
 * HOW: 36 pictures for the long course, 7 for the short one, by names for single files or for
 *      the archive and for the size of the screen. Fire, bubbles and torches are loaded with
 *      blend kind 1 and marked to be drawn in the second pass; the others get kind 4.
 * Entry: options for loading, the graphics record, and nonzero for the short course.
 * Exit: nothing; the list of pictures is filled. */
/* @implements 0x00765AD0 ff7 LoadScenerySprites */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadScenerySprites(GraphicsLoadOptions *options, GraphicsState *graphics, int shortCourse)
{
    int *names;
    int picture;
    int theFolderPath[32];

    if (raceUsesArchive) {
        options->fromArchive = 1;
        options->archiveNumber = 7;
        options->nameRoutine = 0;
    }
    if (!shortCourse) {
        scenerySpriteCount = 36;
        if (!raceUsesArchive) {
            if (raceScreenSize == 2) {
                names = (int *)longSceneryNamesLarge;
            } else {
                names = (int *)longSceneryNamesSmall;
            }
        } else if (raceScreenSize == 2) {
            names = (int *)longSceneryArchiveLarge;
        } else {
            names = (int *)longSceneryArchiveSmall;
        }
        strcpy((char *)theFolderPath, (const char *)raceFilePath);
        strcat((char *)theFolderPath, (const char *)"data\\long\\lsprite");
        sceneryPictures = (int *)longSceneryPictures;
    } else {
        scenerySpriteCount = 7;
        if (!raceUsesArchive) {
            if (raceScreenSize == 2) {
                names = (int *)shortSceneryNamesLarge;
            } else {
                names = (int *)shortSceneryNamesSmall;
            }
        } else if (raceScreenSize == 2) {
            names = (int *)shortSceneryArchiveLarge;
        } else {
            names = (int *)shortSceneryArchiveSmall;
        }
        strcpy((char *)theFolderPath, (const char *)raceFilePath);
        strcat((char *)theFolderPath, (const char *)"data\\short\\ssprite");
        sceneryPictures = (int *)shortSceneryPictures;
    }
    for (picture = 0; picture < scenerySpriteCount; picture++) {
        if (!shortCourse) {
            if (picture != 3 && (picture != 6 && picture != 33)) {
                InitBlendLoadOptions(4, options);
                if (raceUsesArchive) {
                    options->fromArchive = 1;
                    options->archiveNumber = 7;
                    options->nameRoutine = 0;
                }
                scenerySprites[picture].blended = 0;
            } else {
                InitBlendLoadOptions(1, options);
                if (raceUsesArchive) {
                    options->fromArchive = 1;
                    options->archiveNumber = 7;
                    options->nameRoutine = 0;
                }
                scenerySprites[picture].blended = 1;
            }
            options->path = theFolderPath;
            options->flags |= 0x10;
        } else {
            if (picture) {
                InitBlendLoadOptions(4, options);
                if (raceUsesArchive) {
                    options->fromArchive = 1;
                    options->archiveNumber = 7;
                    options->nameRoutine = 0;
                }
                scenerySprites[picture].blended = 0;
            } else {
                InitBlendLoadOptions(1, options);
                if (raceUsesArchive) {
                    options->fromArchive = 1;
                    options->archiveNumber = 7;
                    options->nameRoutine = 0;
                }
                scenerySprites[picture].blended = 1;
            }
            options->path = theFolderPath;
            options->flags |= 0x10;
        }
        scenerySprites[picture].drawings = CreateSprite(1, 12, options, (char *)names[picture], (SoftwareRenderer *)graphics->spriteKit);
        scenerySprites[picture].loaded = 1;
        scenerySprites[picture].used = 0;
        scenerySprites[picture].pictureHeight = scenerySize;
        scenerySprites[picture].pictureWidth = scenerySize;
        scenerySprites[picture].blue = 128;
        scenerySprites[picture].green = 128;
        scenerySprites[picture].red = 128;
        scenerySprites[picture].palette = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the pictures that stand in the race course.
 * HOW: Frees those that were loaded and marks them as gone.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00765F18 ff7 FreeScenerySprites */
void FreeScenerySprites(void)
{
    int picture;

    for (picture = 0; picture < scenerySpriteCount; picture++) {
        if (scenerySprites[picture].loaded) {
            FreeSprite(scenerySprites[picture].drawings);
            scenerySprites[picture].drawings = 0;
            scenerySprites[picture].loaded = 0;
        }
    }
}

/* WHAT IT DOES: Starts a new frame for the pictures in the course.
 * HOW: Clears the mark that a picture is to be drawn.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00765F83 ff7 ClearScenerySpriteUse */
void ClearScenerySpriteUse(void)
{
    u16 picture;

    for (picture = 0; picture < scenerySpriteCount; picture++) {
        if (scenerySprites[picture].loaded && scenerySprites[picture].used) {
            scenerySprites[picture].used = 0;
        }
    }
}

/* WHAT IT DOES: Draws the pictures in the course that do not shine through.
 * HOW: Takes those that are loaded and were filled in this frame.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00765FF1 ff7 DrawSolidScenery */
void DrawSolidScenery(GraphicsState *graphics)
{
    u16 picture;

    for (picture = 0; picture < scenerySpriteCount; picture++) {
        if (scenerySprites[picture].loaded && (scenerySprites[picture].used && !scenerySprites[picture].blended)) {
            DrawSpriteBlocks(scenerySprites[picture].drawings, graphics);
        }
    }
}

/* WHAT IT DOES: Draws the pictures in the course that shine through, such as fire.
 * HOW: Takes those that are loaded and were filled in this frame.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0076607C ff7 DrawBlendedScenery */
void DrawBlendedScenery(GraphicsState *graphics)
{
    u16 picture;

    for (picture = 0; picture < scenerySpriteCount; picture++) {
        if (scenerySprites[picture].loaded && (scenerySprites[picture].used && scenerySprites[picture].blended)) {
            DrawSpriteBlocks(scenerySprites[picture].drawings, graphics);
        }
    }
}
