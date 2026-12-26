#include "game.h"

/* WHAT IT DOES: Frees a battle stage with its parts and its header data.
 * HOW: Frees the list of models, the header data and the record.
 * Entry: the stage, or 0.
 * Exit: nothing. */
/* @implements 0x005E2E70 ff7 FreeBattleStage */
void FreeBattleStage(int stageArg)
{
    if (stageArg) {
        FreeModelList((ModelList *)*(int *)((char *)stageArg + 8), GetGraphicsState());
        FreeMemory(*(int *)((char *)stageArg + 4), stageSourceName, 59);
        FreeMemory(stageArg, "C:\\FF7\\src\\battle\\battle3d\\stage.cpp", 61);
    }
}

/* WHAT IT DOES: Reads the data file of a battle stage and makes its parts.
 * HOW: The file starts with the number of its sections and their offsets. The first section is
 *      the header data, the last one the picture, all others are the polygons of the parts. The
 *      picture is written to a TIM file and loaded from there. The parts are read twice, first
 *      to collect the textures and then to build the models. The highest bit of an offset marks
 *      a part that is mixed with what is behind it; it sets blend mode 1, which is not set back
 *      for the parts after it. When converted files are to be written, a summary of kind 1 goes
 *      to a file as well. The texts for the log are never written.
 * Entry: the number of the stage, the options for the model, the options for the driver, the
 *        name of the file.
 * Exit: the stage, or 0. */
/* @implements 0x005E2EB9 ff7 LoadStageDatFile */
int LoadStageDatFile(int stageNumber, ModelLoadOptions *options, GraphicsLoadOptions *loadOptions, MemoryBlock *fileName)
{
    RenderState *summaryHeld;
    int *polygonSource;
    int thePolygonOffset;
    int seeThrough;
    int *oneGatherData;
    int gatherOffset;
    int pictureSize;
    int part;
    int curBaseName[50];
    int partCount;
    int sectionCountUsed;
    int *offsets;
    int pictureName[50];
    int logTextHeld[50];
    ModelTextureList *textures;
    int textureCountWord;
    int *cursor;
    int stageKept;
    int fileSizeUsed;
    MemoryBlock *fileData;
    TimImage *timImage;
    int headerSizeUsed;
    MemoryBlock *thisBase;
    int thisOldFolder[51];

    textureCountWord = 0;
    timImage = 0;
    stageKept = 0;
    EnterBattleDataDir(thisOldFolder);
    MarkDepthTestedStageFloors();
    fileData = LoadWholeFile(&fileSizeUsed, (char *)fileName);
    if (fileData) {
        partCount = 0;
        textures = CreateModelTextureList(2, (int)timImage);
        if (textures) {
            *(int *)((char *)textures + 4) = (int)fileName;
            textures->isStage = 1;
            textures->loadOptions = loadOptions;
            stageKept = (int)AllocateClearedMemory(1, 12, "C:\\FF7\\src\\battle\\battle3d\\stage.cpp", 113);
            if (stageKept) {
                *(int *)stageKept = stageNumber;
                thisBase = fileData;
                cursor = (int *)thisBase;
                sectionCountUsed = *cursor;
                cursor++;
                offsets = cursor;
                if (0) {
                    sprintf((int)logTextHeld, (int)"%s  TOTAL DATA %d \n", (int)fileName, sectionCountUsed);
                    LogText((char *)logTextHeld);
                }
                for (part = 0; part < sectionCountUsed; part++) {
                    if (0) {
                        if (offsets[part] & ~0x7fffffff) {
                            sprintf((int)logTextHeld, (int)"OFFSET %d %d (SEMI-TRANSPARENT) \n", part, offsets[part] & 0x7fffffff);
                        } else {
                            sprintf((int)logTextHeld, (int)"OFFSET %d %d \n", part, offsets[part]);
                        }
                        LogText((char *)logTextHeld);
                    }
                }
                *(int *)&cursor += sectionCountUsed * 4;
                headerSizeUsed = offsets[1] - *offsets;
                *(int *)((char *)stageKept + 4) = (int)DuplicateMemory(headerSizeUsed, (int)thisBase + *offsets);
                if (options->writeConverted) {
                    SaveModelHeaderFile(headerSizeUsed, *(int *)((char *)stageKept + 4), (int)fileName);
                }
                RemoveFileExtension(fileName, (s8 *)curBaseName);
                sprintf((int)pictureName, (int)"%s.TIM", (int)curBaseName);
                pictureSize = fileSizeUsed - offsets[sectionCountUsed - 1];
                SaveWholeFile(pictureSize, pictureName, (int)thisBase + offsets[sectionCountUsed - 1]);
                timImage = LoadTimImage((MemoryBlock *)pictureName);
                if (timImage) {
                    partCount = sectionCountUsed - 2;
                    *(int *)((char *)stageKept + 8) = CreateModelList(partCount, GetGraphicsState());
                    if (*(int *)((char *)stageKept + 8)) {
                        textures->buildStep = 0.0f;
                        for (part = 0; part < partCount; part++) {
                            gatherOffset = offsets[part + 1] & 0x7fffffff;
                            oneGatherData = (int *)((int)thisBase + gatherOffset);
                            options->partNumber = part;
                            ReadModelPolygons(options, oneGatherData, textures, timImage);
                        }
                        CutModelTextures(textures, (TimPicture *)timImage);
                        textures->buildStep = 1;
                        for (part = 0; part < partCount; part++) {
                            seeThrough = 0;
                            if (offsets[part + 1] & ~0x7fffffff) {
                                SetLoadBlendMode(1, loadOptions);
                                seeThrough = 1;
                            }
                            thePolygonOffset = offsets[part + 1] & 0x7fffffff;
                            polygonSource = (int *)((int)thisBase + thePolygonOffset);
                            options->partNumber = part;
                            *(int *)((char *)*(int *)((char *)*(int *)((char *)stageKept + 8) + 4) + part * 4) = BuildModelFromLmd(options, polygonSource, timImage, loadOptions, textures, fileName);
                        }
                        textureCountWord = options->textureCount;
                    }
                    FreeTimImage(timImage);
                }
                if (options->writeConverted) {
                    summaryHeld = CreateModelSummary(1, 0);
                    if (summaryHeld) {
                        summaryHeld->hasHeaderFile = 1;
                        summaryHeld->summaryZero = 0.0f;
                        *(int *)((char *)summaryHeld + 20) = partCount;
                        *(int *)((char *)summaryHeld + 24) = textureCountWord;
                        SaveModelSummary(summaryHeld, (int)fileName);
                        FreeCreatedModelSummary(summaryHeld);
                    }
                }
            }
            FreeModelTextureList(textures);
        }
        FreeMemory((int)fileData, "C:\\FF7\\src\\battle\\battle3d\\stage.cpp", 266);
    }
    LeaveBattleDataDir(thisOldFolder);
    return stageKept;
}

/* WHAT IT DOES: Marks the battle stages whose first part is drawn with the depth test.
 * HOW: Sets the entries of fourteen stages in the table to 1. The entry of stage 40 also tells
 *      the drawing that the table is filled in.
 * Entry: nothing.
 * Exit: the table is filled in. */
/* @implements 0x005E349B ff7 MarkDepthTestedStageFloors */
void MarkDepthTestedStageFloors(void)
{
    stage18FloorTested = 1;
    stage40FloorTested = 1;
    stage70FloorTested = 1;
    stage71FloorTested = 1;
    stage80FloorTested = 1;
    stage81FloorTested = 1;
    stage1FloorTested = 1;
    stage68FloorTested = 1;
    stage69FloorTested = 1;
    stage10FloorTested = 1;
    stage11FloorTested = 1;
    stage27FloorTested = 1;
    stage28FloorTested = 1;
    stage85FloorTested = 1;
}

/* WHAT IT DOES: Tells whether the first part of a stage is drawn with the depth test.
 * HOW: Looks it up in the table.
 * Entry: the number of the stage.
 * Exit: 1 when it is, 0 when it is drawn without the test. */
/* @implements 0x005E3502 ff7 IsStageFloorDepthTested */
int IsStageFloorDepthTested(int stageNumber)
{
    int isTested;

    isTested = stageFloorDepthTested[stageNumber];
    return isTested;
}

/* WHAT IT DOES: Draws one part of the battle stage in a colour, with its alpha for fading.
 * HOW: The software driver gets the colour mixed with white by the alpha and draws with effect
 *      13, or 12 when the colour is black; the other drivers take effect 9, or 10 for black.
 *      The part is drawn with the present matrix of the PSX library, moved by 10 along y. The
 *      first part is drawn with settings 15 and 16 switched off, unless the table asks for the
 *      depth test; both are switched on again afterwards. The table is filled in when that has
 *      not been done.
 * Entry: the colour with the alpha in the top byte, the number of the part from 1, the stage or
 *        0. One number, 0 throughout the game, is never drawn.
 * Exit: the part is drawn. */
/* @implements 0x005E351B ff7 DrawStagePart */
void DrawStagePart(int colourArg, int part, LoadedBattleStage *stage)
{
    float theRed;
    float mixedGreen;
    float blue;
    int oneAlphaValue;
    float amountVar;
    int shade;
    PsxTurnMatrix *psxMatrixNow;
    int worldMatrix[13];
    float worldY;
    int notUsed[2];
    int effectRoom[17];
    ModelDrawState *drawState;
    int partModel;
    StagePartList *partListHeld;
    GraphicsState *driver;

    driver = GetGraphicsState();
    if (part == undrawnStagePart) {
    } else if (stage) {
        if (!stage40FloorTested) {
            MarkDepthTestedStageFloors();
        }
        partListHeld = stage->parts;
        if (partListHeld) {
            part--;
            if (part >= 0 && part < partListHeld->count) {
                drawState = (ModelDrawState *)effectRoom;
                if (driver->driverKind == 1) {
                    shade = colourArg & 0xffffff;
                    if (shade) {
                        amountVar = (float)(*(int *)((char *)&colourArg + 3) & 0xff) * 0.003921569f;
                        theRed = (float)(colourArg & 0xff);
                        mixedGreen = (float)(*(int *)((char *)&colourArg + 1) & 0xff);
                        blue = (float)(*(int *)((char *)&colourArg + 2) & 0xff);
                        oneAlphaValue = 0x437f0000;
                        ((int (*)(int, float, int, int, int))MixColours)(*(int *)&amountVar, 1.0f - amountVar, (int)&theRed, (int)stageWhiteColour, (int)&colourArg);
                        InitVertexEffect(13, drawState);
                    } else {
                        InitVertexEffect(12, drawState);
                    }
                } else if (colourArg & 0xffffff) {
                    InitVertexEffect(9, drawState);
                } else {
                    InitVertexEffect(10, drawState);
                }
                drawState->colour = colourArg;
                partModel = partListHeld->models[part];
                if (partModel) {
                    ApplyPolygonSetEffect(drawState, (DrawnPolygonSet *)*(int *)((char *)partModel + 4));
                    psxMatrixNow = PsxGetMatrix();
                    PsxMatrixToTransposedFloat(psxMatrixNow, (Matrix4 *)worldMatrix);
                    worldY += 10.0f;
                    SetModelMatrix((int)worldMatrix, (int *)partModel, driver);
                    if (!part && !IsStageFloorDepthTested(stage->stageNumber)) {
                        SetRenderFeature(15, 0, driver);
                        SetRenderFeature(16, 0, driver);
                    }
                    DrawModelPolygonSet(partModel, driver);
                    if (!part && !IsStageFloorDepthTested(stage->stageNumber)) {
                        SetRenderFeature(15, 1, driver);
                        SetRenderFeature(16, 1, driver);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Gives the model of one part of a stage.
 * HOW: Looks it up in the list of models. A number outside the list gives nothing.
 * Entry: the number of the part from 1, the stage or 0.
 * Exit: the model, or 0. */
/* @implements 0x005E37AE ff7 GetStagePart */
int GetStagePart(int part, int stage)
{
    int model;

    model = 0;
    if (stage && *(int *)((char *)stage + 8)) {
        part--;
        if (part >= 0 && part < *(int *)*(int *)((char *)stage + 8)) {
            model = *(int *)((char *)*(int *)((char *)*(int *)((char *)stage + 8) + 4) + part * 4);
        }
    }
    return model;
}

/* WHAT IT DOES: Frees the model of one part of a stage, so that the part is gone from the
 *      picture.
 * HOW: Frees the model and sets its place in the list to 0.
 * Entry: the number of the part from 1, the stage or 0.
 * Exit: the part is no longer in the list. */
/* @implements 0x005E37FD ff7 FreeStagePart */
void FreeStagePart(int part, int stage)
{
    int *model;

    if (stage && *(int *)((char *)stage + 8)) {
        part--;
        if (part >= 0 && part < *(int *)*(int *)((char *)stage + 8)) {
            model = (int *)*(int *)((char *)*(int *)((char *)*(int *)((char *)stage + 8) + 4) + part * 4);
            if (model) {
                FreeModel(model, GetGraphicsState());
                *(int *)((char *)*(int *)((char *)*(int *)((char *)stage + 8) + 4) + part * 4) = 0;
            }
        }
    }
}
