#include "game.h"

/* WHAT IT DOES: Gives one of the seven textures that the whole battle shares.
 * HOW: 1 to 3 are the effect sheets of the first set, 4 to 7 the window pictures of the battle
 *      menu.
 * Entry: number of the texture, the battle resources.
 * Exit: the texture, or 0 for another number or when nothing is loaded. */
/* @implements 0x00428470 ff7 GetBattleTexture */
DrawingList *GetBattleTexture(int textureNumber, BattleResources *resources)
{
    DrawingList *texture;

    texture = 0;
    if (resources) {
        switch (textureNumber) {
        case 1:
            texture = resources->effectSheet1;
            break;
        case 2:
            texture = resources->effectSheet2;
            break;
        case 3:
            texture = resources->effectSheet3;
            break;
        case 4:
            texture = resources->windowPictureA;
            break;
        case 5:
            texture = resources->windowPictureB;
            break;
        case 6:
            texture = resources->windowPictureC;
            break;
        case 7:
            texture = resources->windowPictureD;
        }
    }
    return texture;
}

/* WHAT IT DOES: Gives a shared battle texture by its number, with the effect sheets taken from
 *      the second set.
 * HOW: Like GetBattleTexture, but 1 to 3 are the sheets that were loaded a second time for
 *      another way of drawing.
 * Entry: number of the texture, the battle resources.
 * Exit: the texture, or 0 for another number or when nothing is loaded. */
/* @implements 0x00428510 ff7 GetEffectSheetSecondBlend */
int GetEffectSheetSecondBlend(int textureNumber, BattleResources *resources)
{
    int texture;

    texture = 0;
    if (resources) {
        switch (textureNumber) {
        case 1:
            texture = (int)resources->blendedSheet1;
            break;
        case 2:
            texture = (int)resources->blendedSheet2;
            break;
        case 3:
            texture = (int)resources->blendedSheet3;
            break;
        case 4:
            texture = (int)resources->windowPictureA;
            break;
        case 5:
            texture = (int)resources->windowPictureB;
            break;
        case 6:
            texture = (int)resources->windowPictureC;
            break;
        case 7:
            texture = (int)resources->windowPictureD;
        }
    }
    return texture;
}

/* WHAT IT DOES: Frees all fifteen shared pictures of the battle.
 * HOW: These are the effect sheets, the windows and letters of the menu, its faces without a
 *      picture and the rain.
 * Entry: the battle resources, or 0.
 * Exit: nothing. */
/* @implements 0x004285B0 ff7 FreeBattlePictures */
void FreeBattlePictures(BattleResources *p)
{
    if (p != 0) {
        FreeSpriteAt((int *)&p->effectSheet1);
        FreeSpriteAt((int *)&p->effectSheet2);
        FreeSpriteAt((int *)&p->effectSheet3);
        FreeSpriteAt((int *)&p->blendedSheet1);
        FreeSpriteAt((int *)&p->blendedSheet2);
        FreeSpriteAt((int *)&p->blendedSheet3);
        FreeSpriteAt((int *)&p->windowPictureA);
        FreeSpriteAt((int *)&p->windowPictureB);
        FreeSpriteAt((int *)&p->windowPictureC);
        FreeSpriteAt((int *)&p->windowPictureD);
        FreeSpriteAt((int *)&p->letterPictureA);
        FreeSpriteAt((int *)&p->letterPictureB);
        FreeSpriteAt((int *)&p->plainMenuFaces);
        FreeSpriteAt((int *)&p->glowMenuFaces);
        FreeSpriteAt((int *)&p->rainPicture);
    }
}

/* WHAT IT DOES: Loads the pictures the whole battle shares: the three effect sheets in both
 *      sets and the letters and windows of the battle menu.
 * HOW: The effect sheets come from the battle folder and are drawn a little darkened
 *      (0xDBDBDB). The menu pictures come from the menu folder. All of them are made in the
 *      sprite kit of the battle's drawing pool; without a pool nothing is done.
 * Entry: the battle resources.
 * Exit: nothing; the pictures are noted in the resources. */
/* @implements 0x004286A0 ff7 LoadSharedBattlePictures */
void LoadSharedBattlePictures(BattleResources *resources)
{
    GraphicsLoadOptions *sheetOptionsKept;
    int menuOptions[6];
    int menuFrameCounter;
    int menuBits;
    int spare;
    int folderWord;
    int thisUnused;
    int menuFlagWordWord;
    int unused[17];
    int sheetOptionWords[29];
    int drawingPool;

    if (resources) {
        drawingPool = resources->drawingPool;
        if (drawingPool) {
            sheetOptionsKept = (GraphicsLoadOptions *)sheetOptionWords;
            InitBlendLoadOptions(1, sheetOptionsKept);
            sheetOptionsKept->textureKind = 1;
            sheetOptionsKept->optionBits |= 1;
            sheetOptionsKept->frameCounter = *(int *)((char *)drawingPool + 24);
            sheetOptionsKept->path = GetBattleDataDir();
            sheetOptionsKept->textureMakeFlags |= 1;
            sheetOptionsKept->colour |= ~0xdbdbdb;
            *(int *)((char *)resources + 16) = (int)CreateSprite(1, 13, sheetOptionsKept, "SEFFECT1.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            *(int *)((char *)resources + 20) = (int)CreateSprite(1, 13, sheetOptionsKept, "SEFFECT2.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            *(int *)((char *)resources + 24) = (int)CreateSprite(1, 13, sheetOptionsKept, "SEFFECT3.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            *(int *)((char *)resources + 28) = (int)CreateSprite(1, 12, sheetOptionsKept, "SEFFECT1.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            resources->blendedSheet2 = CreateSprite(1, 12, sheetOptionsKept, "SEFFECT2.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            *(int *)((char *)resources + 36) = (int)CreateSprite(1, 12, sheetOptionsKept, "SEFFECT3.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            InitBlendLoadOptions(4, (GraphicsLoadOptions *)menuOptions);
            menuFlagWordWord |= 2;
            menuBits |= 1;
            menuFrameCounter = *(int *)((char *)drawingPool + 24);
            folderWord = GetMenuGraphicsDir();
            CreateBattleTextTextures((BattleMenuTextures *)((int)resources + 40), (GraphicsLoadOptions *)menuOptions, *(int *)((char *)drawingPool + 20));
        }
    }
}

/* WHAT IT DOES: Frees the three effect sheets in both sets.
 * HOW: Does so for an effect that needs the room; LoadEffectSheets brings them back.
 * Entry: the battle resources, or 0.
 * Exit: nothing. */
/* @implements 0x00428890 ff7 FreeEffectSheets */
void FreeEffectSheets(BattleResources *p)
{
    if (p != 0) {
        FreeSpriteAt((int *)&p->effectSheet1);
        FreeSpriteAt((int *)&p->effectSheet2);
        FreeSpriteAt((int *)&p->effectSheet3);
        FreeSpriteAt((int *)&p->blendedSheet1);
        FreeSpriteAt((int *)&p->blendedSheet2);
        FreeSpriteAt((int *)&p->blendedSheet3);
    }
}

/* WHAT IT DOES: Loads the three effect sheets again, each one in both sets.
 * HOW: Does the first half of LoadSharedBattlePictures. It is used after an effect that has
 *      thrown the sheets away to make room.
 * Entry: the battle resources.
 * Exit: nothing; the sheets are noted in the resources. */
/* @implements 0x004288F5 ff7 LoadEffectSheets */
void LoadEffectSheets(BattleResources *resources)
{
    GraphicsLoadOptions *sheetOptions;
    int unused[29];
    int sheetOptionWords[29];
    int drawingPool;

    if (resources) {
        drawingPool = resources->drawingPool;
        if (drawingPool) {
            sheetOptions = (GraphicsLoadOptions *)sheetOptionWords;
            InitBlendLoadOptions(1, sheetOptions);
            sheetOptions->textureKind = 1;
            sheetOptions->optionBits |= 1;
            sheetOptions->frameCounter = *(int *)((char *)drawingPool + 24);
            sheetOptions->path = GetBattleDataDir();
            sheetOptions->textureMakeFlags |= 1;
            sheetOptions->colour |= ~0xdbdbdb;
            *(int *)((char *)resources + 16) = (int)CreateSprite(1, 13, sheetOptions, "SEFFECT1.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            *(int *)((char *)resources + 20) = (int)CreateSprite(1, 13, sheetOptions, "SEFFECT2.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            *(int *)((char *)resources + 24) = (int)CreateSprite(1, 13, sheetOptions, "SEFFECT3.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            *(int *)((char *)resources + 28) = (int)CreateSprite(1, 12, sheetOptions, "SEFFECT1.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            resources->blendedSheet2 = CreateSprite(1, 12, sheetOptions, "SEFFECT2.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
            *(int *)((char *)resources + 36) = (int)CreateSprite(1, 12, sheetOptions, "SEFFECT3.TIM", (SoftwareRenderer *)*(int *)((char *)drawingPool + 20));
        }
    }
}

/* WHAT IT DOES: Makes the 3D state of the battle: shadows, turn mark, drawing pool, shared
 *      pictures, limit pictures and hit marks.
 * HOW: The drawing pool has 50 places. When it cannot be made only a line goes to the log, and
 *      the battle goes on without its pictures. At the end the draw requests of the actors are
 *      cleared.
 * Entry: nothing.
 * Exit: the battle resources, which are kept in battleResources too, or 0 when there is no
 *        memory. */
/* @implements 0x00428A82 ff7 CreateBattle3d */
BattleResources *CreateBattle3d(void)
{
    int pool;
    int poolSize;
    int poolOptionWords[11];
    DrawingPoolOptions *poolOptions;
    BattleResources *resourcesPointer;

    resourcesPointer = (BattleResources *)AllocateClearedMemory(1, 0x4f4, "C:\\FF7\\src\\Battle\\b3ddata.cpp", 299);
    if (resourcesPointer) {
        *(int *)((char *)resourcesPointer + 4) = LoadShadowModel(0);
        *(int *)((char *)resourcesPointer + 8) = LoadShadowModel(1);
        *(int *)((char *)resourcesPointer + 12) = LoadBattleMarkModel(0, 6, "MARK.DAT", 0);
        poolOptions = (DrawingPoolOptions *)poolOptionWords;
        ClearMemory(44, (int)poolOptions);
        poolOptions->wantsSpriteKit = 1;
        poolOptions->spriteRoom = 50;
        poolOptions->roomA = 100;
        poolOptions->roomB = 100;
        poolOptions->roomC = 128;
        poolOptions->wantsInstancePool = 1;
        poolOptions->instanceRoom = 100;
        poolOptions->fileMode = 0;
        if (battleFilesConverted) {
            poolOptions->fromArchive = 1;
        } else {
            poolOptions->fromArchive = 0;
        }
        poolOptions->archiveNumber = 3;
        poolOptions->nameRoutine = 0;
        poolSize = 50;
        pool = (int)NewDrawingSetPool((void *)poolSize, poolOptions);
        if (pool) {
            resourcesPointer->drawingPool = pool;
            if (CreatePrimitiveSprites(*(int *)((char *)pool + 24), *(int *)((char *)pool + 20))) {
            } else {
                LogText("BATTLE ERROR: COULD NOT CREATE PRIMITIVE SYSTEM \n");
            }
            LoadSharedBattlePictures(resourcesPointer);
        } else {
            LogText("BATTLE ERROR: COULD NOT CREATE RENDER SYSTEM LIST \n");
        }
        battleResources = resourcesPointer;
        LoadLimitEffects();
        LoadHitMarkEffects();
    }
    ResetActorDrawRequests();
    return resourcesPointer;
}

/* WHAT IT DOES: Frees everything that the battle resources hold, and the resources themselves.
 * HOW: Goes backwards through what CreateBattle3d and the loaders have made: primitives, effect
 *      creature, pictures, drawing pool, turn mark, both shadows and the stage.
 * Entry: the battle resources, or 0.
 * Exit: nothing. */
/* @implements 0x00428C09 ff7 FreeBattleResources */
void FreeBattleResources(BattleResources *resources)
{
    if (resources) {
        FreePrimitiveSprites();
        FreeBattleModel(resources->creatureModel);
        resources->creatureModel = 0;
        FreeBattlePictures(resources);
        FreeDrawingSetPool((DrawingSetPool *)resources->drawingPool);
        resources->drawingPool = 0;
        FreeModel(resources->turnMark, GetGraphicsState());
        resources->turnMark = 0;
        FreeModel(resources->shadowOrPicture, GetGraphicsState());
        resources->shadowOrPicture = 0;
        FreeModel((int *)resources->shadowOrNumber, GetGraphicsState());
        resources->shadowOrNumber = 0;
        FreeBattleStage(resources->stageOrState);
        resources->stageOrState = 0;
        FreeMemory((int)resources, "C:\\FF7\\src\\Battle\\b3ddata.cpp", 433);
    }
}

/* WHAT IT DOES: Gives the first data block of a battle stage.
 * HOW: Reads the pointer in the stage record.
 * Entry: the stage, or 0.
 * Exit: the header, or 0 without a stage. */
/* @implements 0x00428CE5 ff7 GetHeaderOfStage */
BattleStageHeader *GetHeaderOfStage(LoadedStage *stage)
{
    BattleStageHeader *header;

    header = 0;
    if (stage) {
        header = (BattleStageHeader *)stage->header;
    }
    return header;
}

/* WHAT IT DOES: Gives the number of parts of the loaded battle stage.
 * HOW: The number is the first word of the stage's list of models.
 * Entry: the place where the stage is kept.
 * Exit: the number of parts, or 0 when no stage is loaded. */
/* @implements 0x00428D06 ff7 GetStagePartCount */
int GetStagePartCount(int *stagePlace)
{
    int partCount;

    partCount = 0;
    if (stagePlace && (*stagePlace && *(int *)((char *)*stagePlace + 8))) {
        partCount = *(int *)*(int *)((char *)*stagePlace + 8);
    }
    return partCount;
}

/* WHAT IT DOES: Gives the first data block of the loaded battle stage.
 * HOW: Fetches the stage from its place and hands it to GetHeaderOfStage.
 * Entry: the place where the stage is kept.
 * Exit: the header, or 0 when no stage is loaded. */
/* @implements 0x00428D3E ff7 GetStageHeader */
BattleStageHeader *GetStageHeader(int *stagePlace)
{
    BattleStageHeader *header;

    header = 0;
    if (stagePlace) {
        header = GetHeaderOfStage((LoadedStage *)*stagePlace);
    }
    return header;
}

/* WHAT IT DOES: Loads a battle stage by its number.
 * HOW: The options say whether the stage is read from its data file, from converted files, or
 *      both. When both are asked for, the file is read first so that the converted files are
 *      written, then the stage is freed and built from them.
 * Entry: 1 to write converted files, the number of the stage, the place where the stage is
 *        kept.
 * Exit: nothing; the place holds the stage. */
/* @implements 0x00428D67 ff7 LoadBattleStage */
void LoadBattleStage(int convert, int stageNumber, int *stagePlace)
{
    GraphicsLoadOptions *graphicsOptions;
    int fileName[50];
    int modelOptionWords[17];
    ModelLoadOptions *options;
    int thisGraphicsOptionWords[29];

    graphicsOptions = (GraphicsLoadOptions *)thisGraphicsOptionWords;
    InitLoadOptions(graphicsOptions);
    graphicsOptions->flags |= 0x2000000;
    graphicsOptions->textureMakeFlags |= 2;
    graphicsOptions->textureMakeFlags |= 4;
    *(int *)((char *)graphicsOptions + 88) |= 1;
    *(int *)((char *)graphicsOptions + 88) |= 2;
    graphicsOptions->imageFlags |= 0x8000;
    options = (ModelLoadOptions *)modelOptionWords;
    InitModelOptions(options);
    SetModelLoadKind(convert, 1, options, graphicsOptions);
    if (stagePlace) {
        sprintf((int)fileName, (int)"STAGE%02d.DAT", stageNumber);
        if (options->writeConverted || !options->useConverted) {
            *stagePlace = LoadStageDatFile(stageNumber, options, graphicsOptions, (MemoryBlock *)fileName);
        }
        if (options->useConverted) {
            FreeBattleStage(*stagePlace);
            *stagePlace = (int)BuildStageFromSummary(convert, stageNumber, options, graphicsOptions, (MemoryBlock *)fileName);
        }
    }
}

/* WHAT IT DOES: Frees the models, the stage and the 3D state of the battle.
 * HOW: Frees the four scene pictures and seven models, clears the records of the actors, their
 *      looks and the targets, and sets the number of running tasks of all four lists to 0. The
 *      battle resources are freed last.
 * Entry: nothing.
 * Exit: nothing; battleResources is 0. */
/* @implements 0x00428EC9 ff7 FreeBattle3d */
void FreeBattle3d(void)
{
    int slot;

    FreeSceneShots(4, (BattleResources *)((int)battleResources + 84));
    for (slot = 0; slot < 7; slot++) {
        FreeBattleModel((int *)loadedModels[slot]);
        loadedModels[slot] = 0;
    }
    ClearMemory(0x10d38, (int)&battleActorStates[0].modelId);
    ClearMemory(0x488, (int)&actorLooks[0].statuses);
    ClearMemory(624, (int)&targetLooks[0].actor);
    ClearMemory(78, (int)&effectTargetList[0]);
    ClearMemory(10, (int)&savedActorDrawFlags[0]);
    effectTaskCount = 0;
    currentEffectTask = 0;
    drawTaskCount = 0;
    currentDrawTask = 0;
    actorTaskCount = 0;
    currentActorTask = 0;
    cameraTaskCount = 0;
    currentCameraTask = 0;
    FreeBattleResources(battleResources);
    battleResources = 0;
}

/* WHAT IT DOES: Makes the drawing pool of the battle ready for a new frame.
 * HOW: Starts a new round of the pool, when the battle resources are there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00428FD4 ff7 ResetBattleRenderList */
void ResetBattleRenderList(void)
{
    int pool;

    if (battleResources) {
        pool = battleResources->drawingPool;
        AdvanceDrawingSetPool(pool);
    }
}

/* WHAT IT DOES: Draws one of the four layers of the battle picture.
 * HOW: Every layer draws its drawing sets and PSX primitives. Layer 0 adds the scene pictures
 *      of its own and the windows and letters of the menu. Layer 1 adds the shadows, the rain,
 *      its scene pictures, the plain and glowing menu faces and the effect sheets. Two settings
 *      of the renderer (2 and 14) are switched for the menu and switched back.
 * Entry: the way the drawing sets are drawn, the layer 0 to 3.
 * Exit: nothing. */
/* @implements 0x00428FFC ff7 DrawBattleLayer */
void DrawBattleLayer(int drawMode, int layer)
{
    BattleResources *resources;
    DrawingSetPool *pool;
    GraphicsState *graphics;

    resources = battleResources;
    if (resources) {
        graphics = GetGraphicsState();
        pool = (DrawingSetPool *)resources->drawingPool;
        switch (layer) {
        case 0:
            DrawDrawingSets(drawMode, layer, pool);
            DrawPrimitiveSprites(layer);
            DrawSceneShots(0, 4, (BattleResources *)((int)resources + 84));
            SetRenderFeature(2, 0, graphics);
            SetRenderFeature(14, 1, graphics);
            DrawSpriteBlocks(resources->windowPictureA, graphics);
            DrawSpriteBlocks(resources->windowPictureB, graphics);
            DrawSpriteBlocks(resources->windowPictureC, graphics);
            DrawSpriteBlocks(resources->windowPictureD, graphics);
            DrawSpriteBlocks(resources->letterPictureA, graphics);
            DrawSpriteBlocks(resources->letterPictureB, graphics);
            SetRenderFeature(2, 1, graphics);
            SetRenderFeature(14, 0, graphics);
            break;
        case 1:
            DrawDrawingSets(drawMode, layer, pool);
            DrawModelPolygonSet((int)resources->shadowOrPicture, graphics);
            DrawPrimitiveSprites(layer);
            DrawSpriteBlocks(resources->rainPicture, graphics);
            DrawSceneShots(1, 4, (BattleResources *)((int)resources + 84));
            SetRenderFeature(14, 1, graphics);
            DrawSpriteBlocks((DrawingList *)resources->plainMenuFaces, graphics);
            DrawSpriteBlocks(resources->glowMenuFaces, graphics);
            DrawSprite((int)resources->effectSheet1, graphics);
            DrawSprite((int)resources->effectSheet2, graphics);
            DrawSprite((int)resources->effectSheet3, graphics);
            DrawSpriteBlocks(resources->blendedSheet1, graphics);
            DrawSpriteBlocks(resources->blendedSheet2, graphics);
            DrawSpriteBlocks(resources->blendedSheet3, graphics);
            SetRenderFeature(14, 0, graphics);
            break;
        case 2:
            DrawDrawingSets(drawMode, layer, pool);
            DrawPrimitiveSprites(layer);
            break;
        case 3:
            DrawDrawingSets(drawMode, layer, pool);
            DrawPrimitiveSprites(layer);
        }
    }
}

/* WHAT IT DOES: Frees the drawing sets of layer 0 before a special effect starts, to make room.
 * HOW: Frees all sets of kind 0 in the battle's drawing pool. Does nothing when the battle
 *      resources are not there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00429292 ff7 DropFirstLayerTextures */
void DropFirstLayerTextures(void)
{
    if (battleResources) {
        FreeDrawingSetsOfKind(0, (DrawingSetPool *)battleResources->drawingPool);
    }
}

/* WHAT IT DOES: Turns a fade level into the alpha of a model.
 * HOW: The level is divided by 16 and taken from 255. A level of 0x1000 or more gives 0.
 * Entry: fade level, 0 for solid to 0x1000 for invisible.
 * Exit: the alpha, 255 to 0. */
/* @implements 0x004292B3 ff7 FadeToAlpha */
int FadeToAlpha(int fadeLevel)
{
    int alpha;

    alpha = fadeLevel >> 4;
    if (alpha >= 256) {
        alpha = 0;
    } else {
        alpha = 255 - alpha;
    }
    return alpha;
}

/* WHAT IT DOES: Frees the model of the creature that a summon or special action has shown.
 * HOW: Clears its place in the battle resources too.
 * Entry: the battle resources, or 0.
 * Exit: nothing. */
/* @implements 0x004292E4 ff7 FreeEffectCreatureModel */
void FreeEffectCreatureModel(BattleResources *resources)
{
    if (resources) {
        FreeBattleModel(resources->creatureModel);
        resources->creatureModel = 0;
    }
}

/* WHAT IT DOES: Puts a new effect creature in the battle resources.
 * HOW: The old creature is freed first.
 * Entry: the model, the battle resources.
 * Exit: nothing. */
/* @implements 0x00429308 ff7 SetEffectCreatureModel */
void SetEffectCreatureModel(int *creatureModel, BattleResources *resources)
{
    if (resources) {
        FreeEffectCreatureModel(resources);
        resources->creatureModel = creatureModel;
    }
}

/* WHAT IT DOES: Gives the matrix of one bone of an actor, or of its weapon.
 * HOW: The weapon's matrix is copied as it is. The matrix of a bone is a matrix of floats,
 *      which is turned into a PSX matrix.
 * Entry: the actor, the bone or -1 for the weapon, the matrix to fill.
 * Exit: nothing; the matrix is filled. */
/* @implements 0x00429328 ff7 GetActorBoneMatrix */
void GetActorBoneMatrix(int actor, int bone, PsxTurnMatrix *matrix)
{
    Matrix4 *boneMatrix;

    if (bone == -1) {
        *(Block30 *)matrix = *(Block30 *)((char *)actorWeaponMatrices + actor * 64);
    } else {
        boneMatrix = (Matrix4 *)((int)actorBoneMatrices + actor * 0x1aec + bone * 64);
        TransposedFloatMatrixToPsx(matrix, boneMatrix);
    }
}

/* WHAT IT DOES: Gives how far an actor's weapon is turned in the frame that is shown.
 * HOW: Finds the weapon animation that belongs to the body's animation: 8 places on in the
 *      second list, 52 places on in the first list. The angle of the frame is in degrees and is
 *      multiplied by 11.38 to make a full circle 4096.
 * Entry: the actor.
 * Exit: the angle, or 0 without a model or animation. */
/* @implements 0x0042937D ff7 GetWeaponFrameAngle */
int GetWeaponFrameAngle(int actor)
{
    float degrees;
    int theAnimation;
    int firstWeaponAnimation;
    int place;
    int angle;
    int shownFrame;
    int ownModel;

    angle = 0;
    shownFrame = battleActorStates[actor].animationFrame;
    ownModel = battleActorStates[actor].model;
    if (ownModel) {
        theAnimation = 0;
        if (battleActorStates[actor].weaponAnimationSet) {
            firstWeaponAnimation = 8;
        } else {
            firstWeaponAnimation = 52;
        }
        place = battleActorStates[actor].animationIndex + firstWeaponAnimation;
        if (battleActorStates[actor].weaponAnimationSet) {
            if (place >= 0 && place < *(int *)((char *)ownModel + 16)) {
                theAnimation = *(int *)((char *)*(int *)((char *)ownModel + 20) + place * 4);
            }
        } else if (place >= 0 && place < *(int *)((char *)ownModel + 8)) {
            theAnimation = *(int *)((char *)*(int *)((char *)ownModel + 12) + place * 4);
        }
        if (theAnimation) {
            *(int *)&degrees = *(int *)((char *)*(int *)((char *)*(int *)((char *)theAnimation + 20) + battleActorStates[actor].animationFrame * 8) + 8);
            angle = (int)(degrees * 11.377778f);
        }
    }
    return angle;
}

/* WHAT IT DOES: Clears a number of draw requests.
 * HOW: A request has 16 bytes.
 * Entry: how many, the first one.
 * Exit: nothing. */
/* @implements 0x00429486 ff7 ClearActorDrawRequests */
void ClearActorDrawRequests(int count, int firstRequest)
{
    ClearMemory(count * 16, firstRequest);
}

/* WHAT IT DOES: Draws the models of the actors that are to be drawn in one pass, each with its
 *      weapon.
 * HOW: Leaves out slot 3, the effect creature, and every actor that was drawn already in this
 *      frame. The translucent pass sets the blend state before each model. When a party member
 *      hangs on another actor (flag 1 of its look) the actors are drawn from the last to the
 *      first.
 * Entry: the pass (0 solid, 1 translucent), the first actor, how many, their draw requests.
 * Exit: nothing. */
/* @implements 0x0042949E ff7 DrawRequestedActors */
void DrawRequestedActors(int translucentPass, int firstActor, int count, ActorDrawRequest *requests)
{
    ActorDrawEntry *request;
    int slot;
    int backwards;

    backwards = 0;
    for (slot = 0; slot < 3; slot++) {
        if (actorLooks[slot].flags & 1) {
            backwards = 1;
        }
    }
    if (backwards) {
        for (slot = count - 1; slot >= 0; slot--) {
            request = (ActorDrawEntry *)((int)requests + slot * 16);
            if (firstActor + slot != 3 && (request->isShown && (!actorDrawnThisFrame[firstActor + slot] && translucentPass == request->isTranslucent))) {
                if (translucentPass) {
                    UseBlendState(1, GetGraphicsState());
                }
                DrawBattleActor(firstActor + slot);
                if (request->hasWeapon) {
                    if (translucentPass) {
                        UseBlendState(1, GetGraphicsState());
                    }
                    if (request->usesSecondWeapon) {
                        DrawActorSecondWeapon(firstActor + slot);
                    } else {
                        DrawActorWeapon(firstActor + slot);
                    }
                }
            }
        }
    } else {
        for (slot = 0; slot < count; slot++) {
            request = (ActorDrawEntry *)((int)requests + slot * 16);
            if (firstActor + slot != 3 && (request->isShown && (!actorDrawnThisFrame[firstActor + slot] && translucentPass == request->isTranslucent))) {
                if (translucentPass) {
                    UseBlendState(1, GetGraphicsState());
                }
                DrawBattleActor(firstActor + slot);
                if (request->hasWeapon) {
                    if (translucentPass) {
                        UseBlendState(1, GetGraphicsState());
                    }
                    if (request->usesSecondWeapon) {
                        DrawActorSecondWeapon(firstActor + slot);
                    } else {
                        DrawActorWeapon(firstActor + slot);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the effect creature when it is to be drawn in this pass.
 * HOW: Draws it once in a frame, but always while the battle is paused. It has no weapon. The
 *      loop does not go on to the next request, so it is right for one actor only.
 * Entry: the pass (0 solid, 1 translucent), the first actor, how many, the draw request.
 * Exit: nothing. */
/* @implements 0x0042969D ff7 DrawRequestedCreature */
void DrawRequestedCreature(int translucentPass, int firstActor, int count, ActorDrawRequest *request)
{
    int slot;

    for (slot = 0; slot < count; slot++) {
        if (request->isShown && ((!actorDrawnThisFrame[firstActor + slot] || battlePaused) && translucentPass == request->isTranslucent)) {
            if (translucentPass) {
                UseBlendState(1, GetGraphicsState());
            }
            DrawBattleActor(firstActor + slot);
        }
    }
}

/* WHAT IT DOES: Clears the draw requests of all ten battle actors.
 * HOW: Hands the whole list to ClearActorDrawRequests.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00429715 ff7 ResetActorDrawRequests */
void ResetActorDrawRequests(void)
{
    ClearActorDrawRequests(10, (int)actorDrawRequests);
}

/* WHAT IT DOES: Draws the models of all battle actors in one pass, leaving out the effect
 *      creature.
 * HOW: Hands the ten draw requests to DrawRequestedActors.
 * Entry: the pass: 0 solid, 1 translucent.
 * Exit: nothing. */
/* @implements 0x00429729 ff7 DrawActorModels */
void DrawActorModels(int translucentPass)
{
    DrawRequestedActors(translucentPass, 0, 10, (ActorDrawRequest *)actorDrawRequests);
}

/* WHAT IT DOES: Draws the model in actor slot 3, the creature of a summon or special action.
 * HOW: Hands the one request of slot 3 to DrawRequestedCreature.
 * Entry: the pass: 0 solid, 1 translucent.
 * Exit: nothing. */
/* @implements 0x00429743 ff7 DrawEffectCreaturePass */
void DrawEffectCreaturePass(int translucentPass)
{
    DrawRequestedCreature(translucentPass, 3, 1, (ActorDrawRequest *)creatureDrawRequest);
}

/* WHAT IT DOES: Gives the draw request of an actor.
 * HOW: The requests stand one after the other, 16 bytes each.
 * Entry: the actor.
 * Exit: its request. */
/* @implements 0x0042975D ff7 GetActorDrawRequest */
ActorDrawRequest *GetActorDrawRequest(int actor)
{
    return (ActorDrawRequest *)(actor * 16 + (int)actorDrawRequests);
}

/* WHAT IT DOES: Notes that an actor is to be drawn in this frame; a solid one is drawn at once.
 * HOW: The request takes from the actor whether it has a weapon and whether it is translucent.
 *      Solid actors are drawn here and marked as drawn. Translucent ones wait for the pass that
 *      comes later.
 * Entry: 1 to draw the actor or 0 to leave it out, 1 when the second weapon is used, the actor.
 * Exit: nothing; the draw request of the actor is set. */
/* @implements 0x0042976D ff7 QueueActorModel */
void QueueActorModel(int isShown, int secondWeapon, int actor)
{
    ActorDrawRequest *request;

    actorDrawnThisFrame[actor] = 0;
    request = GetActorDrawRequest(actor);
    if (isShown) {
        request->isShown = 1;
    } else {
        request->isShown = 0;
    }
    if (request->isShown) {
        request->usesSecondWeapon = secondWeapon;
        if (battleActorStates[actor].modelFlags & 0x80) {
            request->hasWeapon = 1;
        } else {
            request->hasWeapon = 0;
        }
        if (battleActorStates[actor].renderFlags & 8) {
            request->isTranslucent = 1;
        } else {
            request->isTranslucent = 0;
        }
        if (request->isTranslucent) {
        } else {
            if (actor == 3) {
                DrawRequestedCreature(0, actor, 1, request);
            } else {
                DrawRequestedActors(0, actor, 1, request);
            }
            actorDrawnThisFrame[actor] = 1;
        }
    }
}

/* WHAT IT DOES: Frees one of the four texture places that effects can take while the battle
 *      runs.
 * HOW: Frees the scene picture in that place of the battle resources.
 * Entry: the place, 0 to 3; others are ignored.
 * Exit: nothing. */
/* @implements 0x00429868 ff7 ReleaseEffectTexture */
void ReleaseEffectTexture(int place)
{
    if (battleResources && (place >= 0 && place < 4)) {
        FreeSceneShot((BattleResources *)((int)battleResources + place * 292 + 84));
    }
}

/* WHAT IT DOES: Takes a free one of the four texture places and gives the request in which the
 *      effect says what is to be drawn into it.
 * HOW: The request is set to its start values and gets the sprite kit and instance pool of the
 *      battle and the number of the place.
 * Entry: nothing.
 * Exit: the request, or 0 when no place is free. */
/* @implements 0x0042989E ff7 TakeEffectTexture */
PictureCopyRequest *TakeEffectTexture(void)
{
    PictureCopyRequest *request;
    BattleResources *shot;

    request = 0;
    if (battleResources) {
        shot = TakeSceneShotSlot(4, (BattleResources *)((int)battleResources + 84));
        if (shot) {
            request = (PictureCopyRequest *)((int)shot + 12);
            ClearSceneShotRequest(request);
            request->spriteKit = *(int *)((char *)battleResources->drawingPool + 20);
            request->frameCounter = *(int *)((char *)battleResources->drawingPool + 24);
            request->slot = shot->shadowOrNumber;
        }
    }
    return request;
}

/* WHAT IT DOES: Gives the texture that was made for one of the four texture places.
 * HOW: Reads it out of the scene picture of that place.
 * Entry: the place, 0 to 3.
 * Exit: the texture, or 0 when it is not made or the place is wrong. */
/* @implements 0x00429924 ff7 GetEffectTexture */
DrawingList *GetEffectTexture(int place)
{
    int texture;

    texture = 0;
    if (battleResources && (place >= 0 && place < 4)) {
        texture = *(int *)((char *)battleResources + place * 292 + 92);
    }
    return (DrawingList *)texture;
}

/* WHAT IT DOES: Makes the textures that effects have asked for and frees those they gave back.
 * HOW: Goes through the four scene pictures of the battle resources.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00429961 ff7 UpdateEffectTextures */
void UpdateEffectTextures(void)
{
    if (battleResources) {
        RenderSceneShots(4, (BattleResources *)((int)battleResources + 84));
    }
}

/* WHAT IT DOES: Fills the options for loading a battle model of a given kind.
 * HOW: A table of six kinds says whether converted files are read or written, whether they are
 *      in an archive and in which one. Kinds 0 to 2 take the archive setting from the table,
 *      kinds 3 to 5 from the switch for converted files.
 * Entry: 1 to write converted files in any case, the kind 0 to 5 (1 is a stage, 3 the
 *        animations of a limit break), both options.
 * Exit: nothing; both options are filled. */
/* @implements 0x00429982 ff7 SetModelLoadKind */
void SetModelLoadKind(int convert, int kind, ModelLoadOptions *modelOptions, GraphicsLoadOptions *graphicsOptions)
{
    ModelLoadSetting *settings;

    settings = (ModelLoadSetting *)(kind * 20 + (int)modelLoadSettings);
    modelOptions->writeConverted = settings->writeConverted;
    if (convert) {
        modelOptions->writeConverted = 1;
    }
    modelOptions->useConverted = settings->useConverted;
    switch (kind) {
    case 0:
    case 1:
    case 2:
        graphicsOptions->fromArchive = settings->fromArchive;
        break;
    case 3:
    case 4:
    case 5:
        graphicsOptions->fromArchive = battleFilesConverted;
    }
    graphicsOptions->archiveNumber = settings->archiveNumber;
    graphicsOptions->nameRoutine = settings->nameRoutine;
}
