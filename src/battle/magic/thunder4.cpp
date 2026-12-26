#include "game.h"

/* WHAT IT DOES: Loads the four sprites and three models of the spell Bolt3 on many targets.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/THUNDER4 with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Bolt3 on many targets is loaded. */
/* @implements 0x005B6810 ff7 LoadBolt3AllEffect */
void LoadBolt3AllEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !bolt3AllDrawings) {
        fileCount = 7;
        files = bolt3AllFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/THUNDER4", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&bolt3AllDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Bolt3 on many targets.
 * HOW: Loads the drawings if needed and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B68A0 ff7 StartBolt3AllEffect */
void StartBolt3AllEffect(int targets, int caster)
{
    LoadBolt3AllEffect();
    StartBolt3AllTasks(targets, caster);
}

/* WHAT IT DOES: Starts Bolt3 on many targets.
 * HOW: Keeps the target mask, works out the middle of the targets, starts the task that directs
 *      the effect and plays the sound in the middle. Each empty if (0) is a test the compiler
 *      left out: no code of it is left, only a gap in the order the registers are used.
 * Entry: the mask of the targets and the actor that casts the spell, which the task keeps but
 *        does not use.
 * Exit: nothing; bolt3AllTargets and the middle of the targets are set. */
/* @implements 0x005B68BA ff7 StartBolt3AllTasks */
void StartBolt3AllTasks(int targets, int caster)
{
    EffectTask *task;
    if (0) {
        /* left out by the compiler */
    }

    bolt3AllTargets = targets;
    GetTargetsCentre(targets, (PointWork *)&bolt3AllCentreX);
    task = &effectTasks[StartEffectTask((int)RunBolt3All)];
    task->x = singleTargetActor;
    task->y = caster;
    PlayEffectSound(32, 64, 86);
}

/* WHAT IT DOES: Directs Bolt3 on many targets: the stage gets dark, five bolts strike at random
 *      places, sparks cover the targets, and electricity fills the screen.
 * HOW: Fades the stage half to black over 4 frames. Frames 6, 10, 14, 18 and 22 each start a
 *      bolt up to 3000 to the side and 1500 in depth from the middle of the targets, with three
 *      stones and a ring on the ground. Frames 24 to 27 start a spark on every target, up to
 *      1200 away. Frame 36 starts the electricity over the screen, frame 40 shows the hits of
 *      all targets, and on frame 68 the stage gets its light back and the task ends. Halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task and bolt3AllTargets.
 * Exit: nothing. */
/* @implements 0x005B691F ff7 RunBolt3All */
void RunBolt3All(void)
{
    int spareUsed[2];
    DebrisEffectTask *thisStone;
    int notUsed[8];
    EffectTask *part;
    int slot;
    int indexValue;
    int thisUnused;
    EffectTask *oneEffect;
    int unused[2];
    int ring;

    oneEffect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneEffect->frame) {
            stageColourRed = 0;
            stageColourGreen = 0;
            stageColourBlue = 0;
            FadeStageBrightness(0x800, 4);
        }
        if (oneEffect->frame >= 6 && (oneEffect->frame < 26 && !((oneEffect->frame - 6) % 4))) {
            part = &effectTasks[StartEffectTask((int)DrawBolt3AllBolt)];
            part->z = bolt3AllCentreX + rand() % 0xbb8 * 2 + (-0xbb8);
            part->valueA = 0;
            part->stepX = bolt3AllCentreZ + rand() % 0x5dc * 2 + (-0x5dc);
            for (indexValue = 0; indexValue < 3; indexValue++) {
                thisStone = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt3AllStone)];
                *(Block8 *)((char *)thisStone + 4) = *(Block8 *)((char *)part + 8);
                thisStone->stepX = rand() % 200 - 100;
                thisStone->stepY = -(rand() % 200 + 200);
                thisStone->stepZ = rand() % 200 - 100;
                thisStone->turnStepX = rand() % 10 - 5;
                thisStone->turnStepY = rand() % 20 - 10;
                thisStone->turnStepZ = rand() % 40 - 20;
                thisStone->size = rand() % 0x2400 + 0x400;
                thisStone->state = 0;
            }
            ring = StartEffectTask((int)DrawBolt3AllRing) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)ring + 8) = *(Block8 *)((char *)part + 8);
        }
        if (oneEffect->frame == 40) {
            for (indexValue = 0; indexValue < 10; indexValue++) {
                if (bolt3AllTargets & 1 << indexValue) {
                    ShowTargetHit(indexValue);
                }
            }
        }
        if (oneEffect->frame >= 24 && oneEffect->frame < 28) {
            for (indexValue = 0; indexValue < 1; indexValue++) {
                for (slot = 0; slot < 10; slot++) {
                    if (bolt3AllTargets & 1 << slot) {
                        part = &effectTasks[StartEffectTask((int)DrawBolt3AllSpark)];
                        GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)part + 8));
                        part->z += rand() % 0x960 - 0x4b0;
                        part->valueA += rand() % 0x960 - 0x4b0;
                        part->stepX += rand() % 0x960 - 0x4b0;
                    }
                }
            }
        }
        if (oneEffect->frame == 36) {
            StartEffectTask((int)DrawBolt3AllScreenSparks);
        }
        if (oneEffect->frame == 68) {
            FadeStageBrightness(0, 4);
        }
        if (oneEffect->frame == 68) {
            oneEffect->state = 0xffff;
        }
        oneEffect->frame++;
    }
}

/* WHAT IT DOES: Draws one bolt of lightning and starts the dust where it strikes.
 * HOW: Faces the camera, moved 500 towards it. Shown at 2.3 times its size for one frame, then
 *      it fades over 4 frames and the task ends. Each frame starts three puffs of dust within
 *      800. The steps that would let it grow before that take no time at all.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B6D13 ff7 DrawBolt3AllBolt */
void DrawBolt3AllBolt(void)
{
    DrawingList *animationAt;
    DrawingList *texture;
    u8 colourHeld[4];
    int index;
    EffectTask *task;
    s16 dustPlace[2];
    s16 dustZ;
    int time;

    task = &effectTasks[currentEffectTask];
    animationAt = 0;
    texture = 0;
    colourHeld[0] = 128;
    colourHeld[1] = 128;
    colourHeld[2] = 128;
    colourHeld[3] = 46;
    s16 pictureFrame[2] = {0};
    animationAt = GetSecondOfSet(0, bolt3AllDrawings);
    texture = GetSpriteOfSet(0, bolt3AllDrawings);
    time = task->frame;
    if (time < 0) {
        bolt3AllBoltMatrix = 0;
    } else {
        time = time;
        if (time < 0) {
            bolt3AllBoltMatrix = time * 0x2500 / 0;
        } else {
            time = time;
            if (time < 1) {
                bolt3AllBoltMatrix = 0x2500;
            } else {
                time--;
                if (time < 4) {
                    bolt3AllBoltMatrix = 0 * time / 4 + 0x2500;
                    colourHeld[2] = 128 - time * 128 / 4;
                    colourHeld[1] = colourHeld[2];
                    colourHeld[0] = colourHeld[1];
                } else {
                    task->state = 0xffff;
                    return;
                }
            }
        }
    }
    PlaceBillboard((EffectScratchVector *)((int)task + 8), -500, (PsxMatrix *)&bolt3AllBoltMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&bolt3AllBoltMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&bolt3AllBoltMatrix);
    bolt3AllPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&animationAt, battleOrderingTable + 112, 12, bolt3AllPacketPointer);
    if (!battlePaused) {
        for (index = 0; index < 3; index++) {
            dustPlace[0] = task->z + rand() % 0x640 + (-800);
            dustPlace[1] = 0;
            dustZ = task->stepX + rand() % 0x640 + (-800);
            StartDustPuff((int)dustPlace, 0x3000, 0x3000);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a stone thrown up by a bolt, with its shadow on the ground.
 * HOW: Flies up, is pulled down by 30 each frame and turns. When it reaches the ground it
 *      bounces with a quarter of its speed and half of its other movements; from then on it is
 *      drawn see-through, fades over 4 frames, and the task ends. The shadow lies straight
 *      below and fades with it. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B6F1D ff7 DrawBolt3AllStone */
void DrawBolt3AllStone(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    DebrisEffectTask *stone;
    int theScaleX;
    int sizeYWord;
    int scaleZ;
    int unusedKept;

    stone = (DebrisEffectTask *)&effectTasks[currentEffectTask];
    if (battleResources) {
        bolt3AllShadowModel = *(int *)((char *)battleResources + 8);
    } else {
        bolt3AllShadowModel = 0;
    }
    if (stone->state < 1) {
        bolt3AllStoneModel = GetDrawingOfSet(1, bolt3AllDrawings);
        bolt3AllStoneFlags = 128;
        bolt3AllStoneFade = 0;
    } else {
        bolt3AllStoneModel = GetDrawingOfSet(2, bolt3AllDrawings);
        bolt3AllStoneFlags = 136;
        bolt3AllStoneFade = (stone->frame << 12) / 4;
    }
    theTurn[0] = stone->turnX * 16;
    theTurn[1] = stone->turnY * 16;
    angleZ = stone->turnZ * 16;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)modelMatrix);
    *(int *)((char *)matrixShift + 2) = stone->x;
    *(int *)((char *)matrixShift + 6) = stone->y;
    *(int *)((char *)shiftZ + 2) = stone->z;
    scaleZ = stone->size;
    sizeYWord = scaleZ;
    theScaleX = sizeYWord;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&theScaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    PsxSetFarColour(0, 0, 0);
    bolt3AllPacketPointer = DrawEffectModel((ModelDrawRequest *)&bolt3AllStoneModel, battleOrderingTable + 112, 12, bolt3AllPacketPointer);
    bolt3AllShadowMatrixX = stone->x;
    bolt3AllShadowMatrixY = 0;
    bolt3AllShadowMatrixZ = stone->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, bolt3AllShadowMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    bolt3AllShadowFade = bolt3AllStoneFade;
    bolt3AllPacketPointer = DrawEffectModel((ModelDrawRequest *)&bolt3AllShadowModel, battleOrderingTable + 0x4078, 1, bolt3AllPacketPointer);
    if (!battlePaused) {
        if (stone->state >= 1 && (++stone->frame) >= 4) {
            stone->state = 0xffff;
        } else {
            stone->x += stone->stepX;
            stone->y += stone->stepY;
            stone->z += stone->stepZ;
            stone->stepY += 30;
            if (stone->y > 0) {
                stone->y = -stone->y;
                stone->stepY = -stone->stepY / 4;
                stone->stepX >>= 1;
                stone->stepZ >>= 1;
                stone->turnStepX >>= 1;
                stone->turnStepY >>= 1;
                stone->turnStepZ >>= 1;
                stone->state++;
            }
            stone->turnX += stone->turnStepX;
            stone->turnY += stone->turnStepY;
            stone->turnZ += stone->turnStepZ;
        }
    }
}

/* WHAT IT DOES: Draws the electricity over the whole screen.
 * HOW: Runs through a round of 8 frames: two sprites with two pictures each, first the right
 *      way round, then mirrored. It stands straight in front of the camera at eight times the
 *      distance of the screen. Gets bright over 4 frames, stays so for 15 and fades over 4;
 *      then the task ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B7293 ff7 DrawBolt3AllScreenSparks */
void DrawBolt3AllScreenSparks(void)
{
    int picture;
    EffectTask *sparks;
    int time;

    sparks = &effectTasks[currentEffectTask];
    picture = sparks->frame & 7;
    if (picture < 4) {
        bolt3AllScreenSparksMatrix = 0x1800;
    } else {
        picture -= 4;
        bolt3AllScreenSparksMatrix = 0xe800;
    }
    if (picture < 2) {
        bolt3AllScreenSparksAnimation = GetSecondOfSet(4, bolt3AllDrawings);
        bolt3AllScreenSparksTexture = GetSpriteOfSet(4, bolt3AllDrawings);
    } else {
        bolt3AllScreenSparksAnimation = GetSecondOfSet(5, bolt3AllDrawings);
        bolt3AllScreenSparksTexture = GetSpriteOfSet(5, bolt3AllDrawings);
    }
    bolt3AllScreenSparksFrame = picture & 1;
    time = sparks->frame;
    if (time < 4) {
        bolt3AllScreenSparksBlue = time * 128 / 4;
        bolt3AllScreenSparksGreen = bolt3AllScreenSparksBlue;
        bolt3AllScreenSparksRed = bolt3AllScreenSparksGreen;
    } else {
        time -= 4;
        if (time < 15) {
            bolt3AllScreenSparksBlue = 128;
            bolt3AllScreenSparksGreen = bolt3AllScreenSparksBlue;
            bolt3AllScreenSparksRed = bolt3AllScreenSparksGreen;
        } else {
            time -= 15;
            if (time < 4) {
                bolt3AllScreenSparksBlue = time * -128 / 4 + 128;
                bolt3AllScreenSparksGreen = bolt3AllScreenSparksBlue;
                bolt3AllScreenSparksRed = bolt3AllScreenSparksGreen;
            } else {
                sparks->state = 0xffff;
                return;
            }
        }
    }
    bolt3AllScreenSparksDepth = PsxReadGeomScreen() * 8;
    PsxSetRotMatrix((PsxTurnMatrix *)&bolt3AllScreenSparksMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&bolt3AllScreenSparksMatrix);
    bolt3AllPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bolt3AllScreenSparksAnimation, battleOrderingTable + 0x4084, 3, bolt3AllPacketPointer);
    if (!battlePaused) {
        sparks->frame++;
    }
}

/* WHAT IT DOES: Draws one spark on a target.
 * HOW: Shows one picture of the sprite each frame at three times its size, facing the camera;
 *      the frame is counted in 256ths. The task ends after the last picture.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B746A ff7 DrawBolt3AllSpark */
void DrawBolt3AllSpark(void)
{
    EffectTask *spark;

    spark = &effectTasks[currentEffectTask];
    bolt3AllSparkAnimation = GetSecondOfSet(3, bolt3AllDrawings);
    bolt3AllSparkTexture = GetSpriteOfSet(3, bolt3AllDrawings);
    bolt3AllSparkFrame = spark->frame >> 8;
    PlaceScaledBillboard((EffectScratchVector *)((int)spark + 8), 0x3000, 0);
    bolt3AllPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bolt3AllSparkAnimation, battleOrderingTable + 112, 12, bolt3AllPacketPointer);
    if (!battlePaused) {
        spark->frame += 256;
        if (bolt3AllSparkAnimation && spark->frame >> 8 >= bolt3AllSparkAnimation->kind->frameCount) {
            spark->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring of light that spreads over the ground from a bolt.
 * HOW: The matrix lays the model flat and holds its size, which grows by 1152 each frame, 4096
 *      being the model as it is. Full light for 8 frames, then it fades over 8 frames and the
 *      task ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B7542 ff7 DrawBolt3AllRing */
void DrawBolt3AllRing(void)
{
    EffectTask *task;
    int viewMatrix[8];
    int time;
    int size;

    task = &effectTasks[currentEffectTask];
    bolt3AllRingModel = GetDrawingOfSet(6, bolt3AllDrawings);
    time = task->frame;
    if (time < 8) {
        bolt3AllRingFade = 128;
    } else {
        time -= 8;
        if (time < 8) {
            bolt3AllRingFade = time * -128 / 8 + 128;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    size = task->frame * 0x4800 / 16;
    bolt3AllRingMatrixM21 = size;
    bolt3AllRingMatrix = bolt3AllRingMatrixM21;
    bolt3AllRingMatrixM12 = -size;
    bolt3AllRingMatrixX = task->z;
    bolt3AllRingMatrixY = task->valueA;
    bolt3AllRingMatrixZ = task->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&bolt3AllRingMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    bolt3AllPacketPointer = DrawEffectModel((ModelDrawRequest *)&bolt3AllRingModel, battleOrderingTable + 112, 12, bolt3AllPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}
