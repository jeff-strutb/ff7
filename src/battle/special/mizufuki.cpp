#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      MIZUFUKI, spouting water, unless they are there already.
 * HOW: Asks for the 10 files of the folder SPECIAL/MIZUFUKI with keep kind 0. Does nothing
 *      while the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00513520 ff7 LoadMizufukiDrawings */
void LoadMizufukiDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !mizufukiSet) {
        fileCount = 10;
        drawings = mizufukiFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/MIZUFUKI", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&mizufukiSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that spits water at its target, where a
 *      fountain rises. The game's name for its files is MIZUFUKI, spouting water.
 * HOW: Sets the brightness of the fountain to 0 and starts the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005135B0 ff7 StartMizufukiEffect */
void StartMizufukiEffect(int targets, int attacker)
{
    mizufukiFountainBrightness = 0;
    StartMizufukiTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Mizufuki attack on all its targets.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and lets
 *      the stage get dark by three quarters in 10 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005135CE ff7 StartMizufukiTargets */
void StartMizufukiTargets(int targets, int attacker)
{
    LoadMizufukiDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartMizufukiOnTarget);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0xc00, 10);
}

/* WHAT IT DOES: Starts the water of the Mizufuki attack for one target.
 * HOW: The task gets the place of the attacker's ninth attach part, a step of 1000 towards the
 *      middle of the target and its number. The frames the water needs are worked out along z,
 *      1 when it does not move along z. Plays sound 235 for the attacker. The frames and the
 *      target are kept for all targets together.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051361B ff7 StartMizufukiOnTarget */
void StartMizufukiOnTarget(int victim, int attacker)
{
    int theWayX;
    int theWayY;
    int thisWayZ;
    int notUsed;
    int directionX;
    int directionY;
    int theUnitZ;
    int thisSpare;
    MovingEffectTask *started;
    int unusedHere;
    s16 aim[2];
    s16 placeZ;

    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunMizufuki)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)aim);
    theWayX = aim[0] - started->x;
    theWayY = aim[1] - started->y;
    thisWayZ = placeZ - started->z;
    PsxVectorNormal((EffectScratchWork *)&theWayX, (EffectScratchWork *)&directionX);
    started->stepX = directionX * 1000 >> 12;
    started->stepY = directionY * 1000 >> 12;
    started->stepZ = theUnitZ * 1000 >> 12;
    mizufukiFlightFrames = !started->stepZ ? 1 : thisWayZ / started->stepZ;
    mizufukiTarget = victim;
    started->target = mizufukiTarget;
    PlayBattleSoundAtActor(235, attacker, 0);
}

/* WHAT IT DOES: Runs the Mizufuki attack on one target frame by frame.
 * HOW: Frame 0 shows a splash at the attacker's attach part. For 5 frames eight pieces of water
 *      a frame leave there, spread over one step. From frame 10 to 17 splashes appear one after
 *      the other on a circle round the target. Frame 15 starts the fountain on the ground below
 *      it with sound 446. The target is hit on frame 55. After 70 frames the stage gets its
 *      light back and the task ends. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00513759 ff7 RunMizufuki */
void RunMizufuki(void)
{
    int curUnused[11];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 angle;
    MovingEffectTask *current;
    int unused[2];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (!current->frame) {
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMizufukiSpit)];
        child->x = current->x;
        child->y = current->y;
        child->z = current->z;
    }
    if (current->frame < 5) {
        for (i = 0; i < 8; i++) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMizufukiWater)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->x += current->stepX * (7 - i) / 8;
            child->y += current->stepY * (7 - i) / 8;
            child->z += current->stepZ * (7 - i) / 8;
            child->stepX = current->stepX;
            child->stepY = current->stepY;
            child->stepZ = current->stepZ;
            child->stepD = (5 - current->frame) * 8 - i;
            child->valueC = rand() % 0x1000;
            child->valueD = rand() % 2;
            child->stepC = child->stepD * 20 + rand() % 200;
            child->target = i;
        }
    }
    if (current->frame == 55) {
        ShowTargetHit(current->target);
    }
    if (current->frame >= 10 && current->frame < 18) {
        angle = (current->frame - 10) * 512 - 0x400;
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMizufukiSplash)];
        GetActorBonePosition(current->target, battleActorStates[current->target].centerPart, (PointWork *)((int)child + 4));
        child->x += PsxCos(angle) * 600 >> 12;
        child->y += PsxSin(angle) * 600 >> 12;
        child->stepD = 1;
    }
    if (current->frame == 15) {
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMizufukiFountain)];
        GetActorBonePosition(current->target, battleActorStates[current->target].centerPart, (PointWork *)((int)child + 4));
        child->y = 0;
        PlayBattleSoundAtActor(446, current->target, 0);
    }
    current->frame++;
    if (current->frame == 70) {
        FadeStageBrightness(0, 10);
        current->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one splash at the target of the Mizufuki attack.
 * HOW: One of two kinds, three times its size; the second uses a picture of the battle's own.
 *      Ends after the last frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00513B1D ff7 DrawMizufukiSplash */
void DrawMizufukiSplash(void)
{
    int firstDrawing;
    int secondDrawing;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    firstDrawing = 4;
    secondDrawing = 5;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), 0x3000, 0);
    mizufukiSplashFrame = oneTask->frame;
    mizufukiSplashSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->pictureIndex * 4), mizufukiSet);
    if (oneTask->pictureIndex != 1) {
        mizufukiSplashTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->pictureIndex * 4), mizufukiSet);
    } else {
        mizufukiSplashTexture = GetBattleTexture(3, battleResources);
    }
    mizufukiPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mizufukiSplashSprite, battleOrderingTable + 112, 12, mizufukiPacketPointer);
    if (battlePaused) {
    } else if (mizufukiSplashSprite) {
        oneTask->frame++;
        if (oneTask->frame >= mizufukiSplashSprite->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the splash where the water of the Mizufuki attack leaves the attacker.
 * HOW: The picture faces the camera at twice its size and ends after the last frame. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00513C37 ff7 DrawMizufukiSpit */
void DrawMizufukiSpit(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    mizufukiSpitSprite = GetSecondOfSet(1, mizufukiSet);
    mizufukiSpitTexture = GetSpriteOfSet(1, mizufukiSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    mizufukiSpitFrame = task->frame;
    mizufukiPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mizufukiSpitSprite, battleOrderingTable + 112, 12, mizufukiPacketPointer);
    if (battlePaused) {
    } else if (mizufukiSpitSprite) {
        task->frame++;
        if (task->frame >= mizufukiSpitSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the fountain of the Mizufuki attack.
 * HOW: The model turns about the upright axis and is drawn 400 lower. For 37 frames it throws
 *      out two sprays, one swirl and two drops a frame. It gets brighter for 16 frames and
 *      darker from frame 30, and ends after 45. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00513D0A ff7 DrawMizufukiFountain */
void DrawMizufukiFountain(void)
{
    int curUnused;
    s16 spin[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *child;
    s16 i;
    EffectTask *fountain;
    int screenMatrix[8];
    s16 heading;

    fountain = &effectTasks[currentEffectTask];
    mizufukiFountainModel = GetDrawingOfSet(0, mizufukiSet);
    angleZ = 0;
    spin[0] = angleZ;
    spin[1] = fountain->frame * 64;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)mizufukiFountainScale);
    *(int *)((char *)theShiftXY + 2) = fountain->x;
    *(int *)((char *)theShiftXY + 6) = fountain->y + 400;
    *(int *)((char *)shiftDepth + 2) = fountain->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    mizufukiFountainFade = mizufukiFountainBrightness * 8;
    mizufukiPacketPointer = DrawEffectModel((ModelDrawRequest *)&mizufukiFountainModel, battleOrderingTable + 112, 12, mizufukiPacketPointer);
    if (battlePaused) {
    } else {
        if (fountain->frame < 37) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMizufukiSpray)];
                child->x = fountain->x;
                child->y = fountain->y;
                child->z = fountain->z;
                child->stepX = PsxSin(fountain->frame * 192 + i * 0x800) * 70 >> 12;
                child->stepZ = PsxCos(fountain->frame * 192 + i * 0x800) * 70 >> 12;
                child->stepY = 0xff4c;
            }
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMizufukiSwirl)];
            child->x = fountain->x;
            child->y = fountain->y;
            child->z = fountain->z;
            child->valueC = rand() % 0x1000;
            child->stepC = 0;
            child->stepD = rand() % 2;
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMizufukiDrop)];
                child->x = fountain->x;
                child->y = fountain->y;
                child->z = fountain->z;
                heading = rand() % 0x1000;
                child->stepX = PsxSin(heading) * 120 >> 12;
                child->stepZ = PsxCos(heading) * 120 >> 12;
                child->stepY = -100 - rand() % 100;
            }
        }
        if (fountain->frame < 16) {
            mizufukiFountainBrightness++;
        }
        if (fountain->frame > 29) {
            mizufukiFountainBrightness--;
        }
        fountain->frame++;
        if (fountain->frame == 45) {
            fountain->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spray of the fountain in the Mizufuki attack.
 * HOW: The picture faces the camera at twice its size, moves outwards and up and ends after the
 *      last frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005140A1 ff7 DrawMizufukiSpray */
void DrawMizufukiSpray(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    mizufukiSpraySprite = GetSecondOfSet(3, mizufukiSet);
    mizufukiSprayTexture = GetSpriteOfSet(3, mizufukiSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    mizufukiSprayFrame = task->frame;
    mizufukiPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mizufukiSpraySprite, battleOrderingTable + 112, 12, mizufukiPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (mizufukiSpraySprite) {
            task->frame++;
            if (task->frame >= mizufukiSpraySprite->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws one piece of water that swirls up round the fountain in the Mizufuki
 *      attack.
 * HOW: Shows one of two pictures. It circles in a circle that grows by 100 a frame, rises by
 *      200 and ends after 16 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005141B3 ff7 DrawMizufukiSwirl */
void DrawMizufukiSwirl(void)
{
    s16 place[2];
    s16 placeZ;
    int drawings;
    int secondDrawing;
    ShownEffectTask *oneTask;

    oneTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    drawings = 7;
    secondDrawing = 9;
    place[0] = oneTask->x + (PsxSin(oneTask->valueC) * oneTask->stepC >> 12);
    placeZ = oneTask->z + (PsxCos(oneTask->valueC) * oneTask->stepC >> 12);
    place[1] = oneTask->y;
    PlaceScaledBillboard((EffectScratchVector *)place, 0x1000, 0);
    mizufukiSwirlSprite = GetSecondOfSet(*(int *)((char *)&drawings + oneTask->stepD * 4), mizufukiSet);
    mizufukiSwirlTexture = GetSpriteOfSet(*(int *)((char *)&drawings + oneTask->stepD * 4), mizufukiSet);
    mizufukiPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mizufukiSwirlSprite, battleOrderingTable + 112, 12, mizufukiPacketPointer);
    if (battlePaused) {
    } else {
        oneTask->y -= 200;
        oneTask->valueC += 256;
        oneTask->stepC += 100;
        oneTask->frame++;
        if (oneTask->frame == 16) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one drop that flies off the fountain in the Mizufuki attack.
 * HOW: The picture is half its size and flies up and falls. It gets darker from frame 13 and
 *      ends after 20. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051431E ff7 DrawMizufukiDrop */
void DrawMizufukiDrop(void)
{
    s16 brightness;
    MovingEffectTask *drop;

    drop = (MovingEffectTask *)&effectTasks[currentEffectTask];
    mizufukiDropSprite = GetSecondOfSet(9, mizufukiSet);
    mizufukiDropTexture = GetSpriteOfSet(9, mizufukiSet);
    brightness = drop->frame < 12 ? 8 : 20 - drop->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)drop + 4), 0x800, 0);
    mizufukiDropBlue = brightness * 16;
    mizufukiDropGreen = mizufukiDropBlue;
    mizufukiDropRed = mizufukiDropGreen;
    mizufukiPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mizufukiDropSprite, battleOrderingTable + 112, 12, mizufukiPacketPointer);
    if (battlePaused) {
    } else {
        drop->x += drop->stepX;
        drop->y += drop->stepY;
        drop->z += drop->stepZ;
        drop->stepY += 10;
        drop->frame++;
        if (drop->frame == 20) {
            drop->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one piece of the water that flies to the target in the Mizufuki attack.
 * HOW: Pieces that leave earlier are larger. A piece ends when it reaches the target, or after
 *      20 frames; the first of each eight makes a splash there. Stands still while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00514476 ff7 DrawMizufukiWater */
void DrawMizufukiWater(void)
{
    int notUsed[2];
    EffectTask *splash;
    MovingEffectTask *water;

    water = (MovingEffectTask *)&effectTasks[currentEffectTask];
    mizufukiWaterSprite = GetSecondOfSet(2, mizufukiSet);
    mizufukiWaterTexture = GetSpriteOfSet(2, mizufukiSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)water + 4), water->stepD * 200 + 0x1000, 0);
    mizufukiPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mizufukiWaterSprite, battleOrderingTable + 112, 12, mizufukiPacketPointer);
    if (battlePaused) {
    } else {
        water->x += water->stepX;
        water->y += water->stepY;
        water->z += water->stepZ;
        water->valueC += 128;
        if (water->frame == mizufukiFlightFrames) {
            if (!water->target) {
                splash = &effectTasks[StartEffectTask((int)DrawMizufukiSplash)];
                GetActorBonePosition(mizufukiTarget, battleActorStates[mizufukiTarget].centerPart, (PointWork *)((int)splash + 4));
                splash->x += rand() % 800 - 400;
                splash->y += rand() % 800 - 400;
                splash->z += rand() % 800 - 400;
                splash->pictureIndex = 0;
            }
            water->state = 0xffff;
        }
        water->frame++;
        if (water->frame == 20) {
            water->state = 0xffff;
        }
    }
}
