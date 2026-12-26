#include "game.h"

/* WHAT IT DOES: Loads the two sprites and four models of the spell Bolt3 on one target.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/THUNDER3 with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Bolt3 on one target is loaded. */
/* @implements 0x005B76A0 ff7 LoadBolt3OneEffect */
void LoadBolt3OneEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !bolt3OneDrawings) {
        fileCount = 6;
        files = bolt3OneFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/THUNDER3", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&bolt3OneDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Bolt3 on one target.
 * HOW: Loads the drawings if needed, takes the memory for the drawing packets and starts the
 *      tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B7730 ff7 StartBolt3OneEffect */
void StartBolt3OneEffect(int targets, int caster)
{
    LoadBolt3OneEffect();
    bolt3OnePacketPointer = (PsxTexturedQuad *)GetPrimitiveBuffer();
    StartBolt3OneTasks(targets, caster);
}

/* WHAT IT DOES: Starts Bolt3 on the target and plays its sound in the middle.
 * HOW: It goes through the mask, so several targets would all begin together.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B7754 ff7 StartBolt3OneTasks */
void StartBolt3OneTasks(int targets, int caster)
{
    ForEachTarget(targets, caster, 0, (int)StartBolt3OneOnTarget);
    PlayEffectSound(32, 64, 70);
}

/* WHAT IT DOES: Starts the lightning of Bolt3 on one target.
 * HOW: Notes the target, the caster and the place of the body part effects are aimed at. The
 *      caster is not used later.
 * Entry: the target and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B777E ff7 StartBolt3OneOnTarget */
void StartBolt3OneOnTarget(int target, s16 caster)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunBolt3One)];
    task->x = target;
    task->y = caster;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 8));
}

/* WHAT IT DOES: Directs Bolt3 on one target: the stage gets dark, one large bolt strikes,
 *      stones and dust fly up, and light spreads.
 * HOW: Fades the stage half to black over 4 frames. The bolt strikes on frame 4. Two frames
 *      later ten stones, the dome of lightning and the ring on the ground start; on frame 8 the
 *      hit is shown. For 16 frames three puffs of dust a frame rise within 800 of the target,
 *      and from the second of them a spark a frame within 1000. On frame 34 the stage gets its
 *      light back and the task ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B77DB ff7 RunBolt3One */
void RunBolt3One(void)
{
    DebrisEffectTask *ownStone;
    MovingEffectTask *curPart;
    int index;
    EffectTask *task;
    s16 dustPlace[2];
    s16 dustZ;
    int time;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            FadeStageBrightness(0x800, 4);
            stageColourRed = 0;
            stageColourGreen = 0;
            stageColourBlue = 0;
        }
        time = task->frame - 4;
        if (!time) {
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt3OneBolt)];
            curPart->z = task->z;
            curPart->valueA = 0;
            curPart->stepX = task->stepX;
            curPart->valueD = -battleActorStates[task->x].bodyRadius;
        }
        if (time == 4) {
            ShowTargetHit(task->x);
        }
        if (time >= 2 && time < 3) {
            for (index = 0; index < 10; index++) {
                ownStone = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt3OneStone)];
                ownStone->x = task->z;
                ownStone->y = 0;
                ownStone->z = task->stepX;
                ownStone->stepX = rand() % 200 - 100;
                ownStone->stepY = -(rand() % 200 + 200);
                ownStone->stepZ = rand() % 200 - 100;
                ownStone->turnStepX = rand() % 40 - 20;
                ownStone->turnStepY = rand() % 20 - 10;
                ownStone->turnStepZ = rand() % 10 - 5;
                ownStone->size = rand() % 0x1e00 + 512;
                ownStone->state = 0;
            }
        }
        if (time >= 0 && time < 16) {
            for (index = 0; index < 3; index++) {
                dustPlace[0] = task->z + rand() % 0x640 + (-800);
                dustPlace[1] = 0;
                dustZ = task->stepX + rand() % 0x640 + (-800);
                StartDustPuff((int)dustPlace, 0x3000, 0x3000);
            }
        }
        if (time >= 1 && time < 16) {
            for (index = 0; index < 1; index++) {
                curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt3OneSpark)];
                curPart->z = task->z + rand() % 0x7d0 + (-1000);
                curPart->valueA = task->valueA + rand() % 0x7d0 + (-1000);
                curPart->stepX = task->stepX + rand() % 0x7d0 + (-1000);
            }
        }
        if (time == 2) {
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt3OneDome)];
            *(Block8 *)((char *)curPart + 8) = *(Block8 *)((char *)task + 8);
            curPart->valueC = 0;
            curPart->valueB = 0;
            curPart->stepZ = 0;
        }
        if (time == 2) {
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBolt3OneRing)];
            curPart->z = task->z;
            curPart->valueA = 0;
            curPart->stepX = task->stepX;
        }
        if (time == 30) {
            FadeStageBrightness(0, 4);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the large bolt of lightning.
 * HOW: Faces the camera, moved towards it by the target's radius. Shown at 2.3 times its size
 *      for one frame, then it fades over 8 frames and the task ends. The steps that would let
 *      it grow before that take no time at all.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B7BDA ff7 DrawBolt3OneBolt */
void DrawBolt3OneBolt(void)
{
    DrawingList *animationAt;
    DrawingList *texture;
    u8 colour[4];
    ShownEffectTask *boltHere;
    int time;

    boltHere = (ShownEffectTask *)&effectTasks[currentEffectTask];
    animationAt = 0;
    texture = 0;
    colour[0] = 128;
    colour[1] = 128;
    colour[2] = 128;
    colour[3] = 46;
    s16 frameWords[2] = {0};
    animationAt = GetSecondOfSet(0, bolt3OneDrawings);
    texture = GetSpriteOfSet(0, bolt3OneDrawings);
    time = boltHere->frame;
    if (time < 0) {
        bolt3OneBoltMatrix = 256;
    } else {
        time = time;
        if (time < 0) {
            bolt3OneBoltMatrix = time * 0x2400 / 0 + 256;
        } else {
            time = time;
            if (time < 1) {
                bolt3OneBoltMatrix = 0x2500;
            } else {
                time--;
                if (time < 8) {
                    bolt3OneBoltMatrix = 0 * time / 8 + 0x2500;
                    colour[2] = 128 - time * 128 / 8;
                    colour[1] = colour[2];
                    colour[0] = colour[1];
                } else {
                    boltHere->state = 0xffff;
                    return;
                }
            }
        }
    }
    PlaceBillboard((EffectScratchVector *)((int)boltHere + 8), boltHere->valueD, (PsxMatrix *)&bolt3OneBoltMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&bolt3OneBoltMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&bolt3OneBoltMatrix);
    bolt3OnePacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&animationAt, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bolt3OnePacketPointer);
    if (!battlePaused) {
        boltHere->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a stone thrown up by the bolt, with its shadow on the ground.
 * HOW: Flies up, is pulled down by 30 each frame and turns. When it reaches the ground it
 *      bounces with a quarter of its speed and half of its other movements; from then on it is
 *      drawn see-through, fades over 8 frames, and the task ends. The shadow lies straight
 *      below and fades with it. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B7D70 ff7 DrawBolt3OneStone */
void DrawBolt3OneStone(void)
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
    if (stone->state < 1) {
        bolt3OneStoneFlags = 128;
        bolt3OneStoneFade = 0;
        bolt3OneStoneModel = GetDrawingOfSet(1, bolt3OneDrawings);
    } else {
        bolt3OneStoneFlags = 136;
        bolt3OneStoneFade = (stone->frame << 12) / 8;
        bolt3OneStoneModel = GetDrawingOfSet(2, bolt3OneDrawings);
    }
    if (battleResources) {
        bolt3OneShadowModel = *(int *)((char *)battleResources + 8);
    } else {
        bolt3OneShadowModel = 0;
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
    bolt3OnePacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bolt3OneStoneModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bolt3OnePacketPointer);
    bolt3OneShadowMatrixX = stone->x;
    bolt3OneShadowMatrixY = 0;
    bolt3OneShadowMatrixZ = stone->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, bolt3OneShadowMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    bolt3OneShadowFade = bolt3OneStoneFade;
    bolt3OnePacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bolt3OneShadowModel, battleOrderingTable + 0x4078, 1, (PsxTexturedPacket *)bolt3OnePacketPointer);
    if (!battlePaused) {
        if (stone->state >= 1 && (++stone->frame) >= 8) {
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

/* WHAT IT DOES: Draws one spark near the target.
 * HOW: Shows one picture of the sprite each frame at twice its size, facing the camera; the
 *      frame is counted in 256ths. The task ends after the last picture.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B80E5 ff7 DrawBolt3OneSpark */
void DrawBolt3OneSpark(void)
{
    EffectTask *spark;

    spark = &effectTasks[currentEffectTask];
    bolt3OneSparkAnimation = GetSecondOfSet(3, bolt3OneDrawings);
    bolt3OneSparkTexture = GetSpriteOfSet(3, bolt3OneDrawings);
    bolt3OneSparkFrame = spark->frame >> 8;
    PlaceScaledBillboard((EffectScratchVector *)((int)spark + 8), 0x2000, 0);
    bolt3OnePacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&bolt3OneSparkAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bolt3OnePacketPointer);
    if (!battlePaused) {
        spark->frame += 256;
        if (bolt3OneSparkAnimation && spark->frame >> 8 >= bolt3OneSparkAnimation->kind->frameCount) {
            spark->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the shape covered with running lightning that spreads round the target.
 * HOW: The lightning runs through 16 pictures: eight places in each of two textures, reached by
 *      shifting the texture. Grows evenly to two and a half times the model over 23 frames and
 *      fades over the last 8 of them; then the task ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B81BD ff7 DrawBolt3OneDome */
void DrawBolt3OneDome(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    int picture;
    MovingEffectTask *dome;
    int time;
    int curScaleX;
    int myScaleY;
    int scaleZ;
    int unusedKept;

    dome = (MovingEffectTask *)&effectTasks[currentEffectTask];
    bolt3OneDomeModel = GetDrawingOfSet(4, bolt3OneDrawings);
    picture = dome->frame & 0xf;
    bolt3OneDomeScroll = (picture & 1) * 128 | (picture >> 1 & 3) * 64 * 256;
    bolt3OneDomeTexturePage = picture >> 3 | 0x20;
    scaleZ = dome->frame * 0x2800 / 23;
    myScaleY = scaleZ;
    curScaleX = myScaleY;
    time = dome->frame;
    if (time < 15) {
        bolt3OneDomeFade = 128;
    } else {
        time -= 15;
        if (time < 8) {
            bolt3OneDomeFade = time * -128 / 8 + 128;
        } else {
            dome->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)dome + 16), (PsxMatrix *)myModelMatrix);
    *(int *)((char *)shiftXY + 2) = dome->z;
    *(int *)((char *)shiftXY + 6) = dome->valueA;
    *(int *)((char *)matrixDepth + 2) = dome->stepX;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&curScaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    bolt3OnePacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bolt3OneDomeModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bolt3OnePacketPointer);
    if (!battlePaused) {
        dome->stepZ = dome->stepZ;
        dome->valueB = dome->valueB;
        dome->valueC = dome->valueC;
        dome->frame++;
    }
}

/* WHAT IT DOES: Draws the ring of light that spreads over the ground.
 * HOW: The matrix lays the model flat and holds its size, which grows by three eighths of the
 *      model each frame. Full light for 8 frames, then it fades over 8 frames and the task
 *      ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B837B ff7 DrawBolt3OneRing */
void DrawBolt3OneRing(void)
{
    EffectTask *task;
    int viewMatrix[8];
    int time;
    int size;

    task = &effectTasks[currentEffectTask];
    bolt3OneRingModel = GetDrawingOfSet(5, bolt3OneDrawings);
    time = task->frame;
    if (time < 8) {
        bolt3OneRingFade = 128;
    } else {
        time -= 8;
        if (time < 8) {
            bolt3OneRingFade = time * -128 / 8 + 128;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    size = task->frame * 0x6000 / 16;
    bolt3OneRingMatrixM21 = size;
    bolt3OneRingMatrix = bolt3OneRingMatrixM21;
    bolt3OneRingMatrixM12 = -size;
    bolt3OneRingMatrixX = task->z;
    bolt3OneRingMatrixY = task->valueA;
    bolt3OneRingMatrixZ = task->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&bolt3OneRingMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    bolt3OnePacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&bolt3OneRingModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)bolt3OnePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}
