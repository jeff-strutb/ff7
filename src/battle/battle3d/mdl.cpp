#include "game.h"

/* The compare against this zero is in the original though nothing uses its result. The compiler
 * drops such a compare unless one side is volatile. */
static volatile const float g_rest_angle = 0.0f;

/* WHAT IT DOES: Builds a model and its parts from the hierarchy data of a battle model file.
 * HOW: Reads the number of bones and makes a skeleton. With bones, a first pass reads the
 *      polygons of every one just to collect the textures they use, which are then cut out of
 *      the picture. A second pass fills in the parent, the length and the part of each bone. A
 *      bone record in the data has the parent plus one, the length and the offset of the
 *      polygons, 0 for none. A count of zero or less gives a skeleton of one bone without a
 *      parent, as weapons have. The number that belongs to the whole model is compared with
 *      zero and the result is not used.
 * Entry: the options for the model, two values that are not read, the data of the skeleton, the
 *        picture, the options for the driver, the name of the model file.
 * Exit: the skeleton, or 0 when there is no data or no memory. */
/* @implements 0x005E84C0 ff7 BuildBattleSkeleton */
int BuildBattleSkeleton(ModelLoadOptions *options, int unusedPageMode, int unusedForm, int *skeletonData, TimImage *picture, GraphicsLoadOptions *loadOptions, int modelName)
{
    int prepareMode;
    int *onlyPolygonData;
    int singlePart;
    PolygonData *onlyGathered;
    int *singleGatherSource;
    int *curOnlyStart;
    int *polygonData;
    int part;
    PolygonData *gatheredPolygonsAt;
    int *ownGatherSource;
    int *recordStart;
    int thisHeaderNumber;
    float wholeNumberNow;
    int boneIndex;
    ModelTextureList *textures;
    int *cursor;
    int result;
    BattleModelBone *oneTarget;
    int ownTotal;
    int polygonOffsetNow;

    result = 0;
    ownTotal = 0;
    if (skeletonData) {
        cursor = skeletonData;
        ownTotal = *cursor;
        cursor++;
        if (ownTotal > 0) {
            result = (int)CreateSkeleton(ownTotal);
        } else {
            result = (int)CreateSkeleton(ownTotal + 1);
        }
        if (result) {
            textures = CreateModelTextureList(2, (int)picture);
            if (textures) {
                *(int *)((char *)textures + 4) = modelName;
                textures->loadOptions = loadOptions;
            }
            if (ownTotal > 0) {
                thisHeaderNumber = *(s16 *)cursor;
                *(int *)&cursor += 2;
                wholeNumberNow = (float)*(s16 *)cursor;
                *(int *)&cursor += 2;
                polygonOffsetNow = *cursor;
                cursor++;
                if (wholeNumberNow == g_rest_angle) {
                }
                textures->buildStep = 0.0f;
                recordStart = cursor;
                for (boneIndex = 0; boneIndex < *(int *)((char *)result + 16); boneIndex++) {
                    *(int *)&cursor += 2;
                    *(int *)&cursor += 2;
                    polygonOffsetNow = *cursor;
                    cursor++;
                    if (polygonOffsetNow) {
                        ownGatherSource = (int *)((int)skeletonData + polygonOffsetNow);
                        options->partNumber = boneIndex;
                        gatheredPolygonsAt = ReadModelPolygons(options, ownGatherSource, textures, picture);
                    }
                }
                cursor = recordStart;
                CutModelTextures(textures, (TimPicture *)picture);
                textures->buildStep = 1;
                oneTarget = (BattleModelBone *)*(int *)((char *)result + 20);
                for (boneIndex = 0; boneIndex < *(int *)((char *)result + 16); boneIndex++) {
                    oneTarget->clearedFirst = 0.0f;
                    oneTarget->clearedSecond = 0.0f;
                    *(int *)((char *)oneTarget + 8) = *(s16 *)cursor;
                    *(int *)&cursor += 2;
                    (*(int *)((char *)oneTarget + 8))--;
                    oneTarget->length = (float)*(s16 *)cursor;
                    *(int *)&cursor += 2;
                    polygonOffsetNow = *cursor;
                    cursor++;
                    oneTarget->clearedThird = 0.0f;
                    if (polygonOffsetNow) {
                        oneTarget->partCount = 1;
                    } else {
                        oneTarget->partCount = 0.0f;
                    }
                    if (*(int *)((char *)oneTarget + 16) > 0) {
                        *(int *)((char *)oneTarget + 24) = (int)AllocateClearedMemory(1, 8, "C:\\FF7\\src\\battle\\battle3d\\mdl.cpp", 167);
                        if (*(int *)((char *)oneTarget + 24)) {
                            part = *(int *)((char *)oneTarget + 24);
                            polygonData = (int *)((int)skeletonData + polygonOffsetNow);
                            if (!options->readsWeapon) {
                                options->partNumber = boneIndex;
                            }
                            *(int *)((char *)part + 4) = BuildModelFromLmd(options, polygonData, picture, loadOptions, textures, (MemoryBlock *)modelName);
                        }
                    }
                    *(int *)&oneTarget += 28;
                }
            } else {
                oneTarget = (BattleModelBone *)*(int *)((char *)result + 20);
                if (oneTarget) {
                    textures->buildStep = 0.0f;
                    curOnlyStart = cursor;
                    *(int *)&cursor += 2;
                    *(int *)&cursor += 2;
                    polygonOffsetNow = *cursor;
                    cursor++;
                    if (polygonOffsetNow) {
                        singleGatherSource = (int *)((int)skeletonData + polygonOffsetNow);
                        if (!options->readsWeapon) {
                            options->partNumber = 0;
                        }
                        onlyGathered = ReadModelPolygons(options, singleGatherSource, textures, picture);
                    }
                    cursor = curOnlyStart;
                    CutModelTextures(textures, (TimPicture *)picture);
                    textures->buildStep = 1;
                    oneTarget->clearedFirst = 0.0f;
                    oneTarget->clearedSecond = 0.0f;
                    *(int *)((char *)oneTarget + 8) = -1;
                    *(int *)&cursor += 2;
                    oneTarget->length = (float)*(s16 *)cursor;
                    oneTarget->length = 0.0f;
                    *(int *)&cursor += 2;
                    polygonOffsetNow = *cursor;
                    cursor++;
                    oneTarget->partCount = 1;
                    *(int *)((char *)oneTarget + 24) = (int)AllocateClearedMemory(1, 8, "C:\\FF7\\src\\battle\\battle3d\\mdl.cpp", 259);
                    if (*(int *)((char *)oneTarget + 24)) {
                        singlePart = *(int *)((char *)oneTarget + 24);
                        onlyPolygonData = (int *)((int)skeletonData + polygonOffsetNow);
                        *(int *)((char *)singlePart + 4) = BuildModelFromLmd(options, onlyPolygonData, picture, loadOptions, textures, (MemoryBlock *)modelName);
                    }
                }
            }
            FreeModelTextureList(textures);
            prepareMode = 0;
            PrepareSkeleton(prepareMode, result, (int)loadOptions, (int)GetGraphicsState());
        }
    }
    return result;
}

/* WHAT IT DOES: Test routine that builds the skeleton in ARTHUR.MDL. Nothing calls it.
 * HOW: Reads the file, builds the skeleton with the default options and no picture and frees
 *      the file. The skeleton itself is never freed.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E891B ff7 TestSkeletonLoading */
void TestSkeletonLoading(void)
{
    int skeletonWord;
    GraphicsLoadOptions *graphicsOptions;
    MemoryBlock *start;
    int name;
    int ownOptionBlock[17];
    int fileSize;
    MemoryBlock *wholeFile;
    TimImage *image;
    int loadOptionRoom[29];
    ModelLoadOptions *options;

    graphicsOptions = (GraphicsLoadOptions *)loadOptionRoom;
    InitLoadOptions(graphicsOptions);
    options = (ModelLoadOptions *)ownOptionBlock;
    InitModelOptions(options);
    image = 0;
    name = (int)"ARTHUR.MDL";
    wholeFile = LoadWholeFile(&fileSize, (char *)name);
    if (wholeFile) {
        start = wholeFile;
        skeletonWord = BuildBattleSkeleton(options, 0, 0, (int *)start, image, graphicsOptions, name);
        FreeMemory((int)wholeFile, "C:\\FF7\\src\\battle\\battle3d\\mdl.cpp", 335);
    }
}
