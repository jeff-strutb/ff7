#include "game.h"

/* WHAT IT DOES: Loads the drawings of the electric shock: 5 sprites and pictures from the
 *      folder SPECIAL/DENGEKI.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00528170 ff7 LoadElectricShockDrawings */
void LoadElectricShockDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !electricShockDrawings) {
        fileCount = 5;
        files = electricShockFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/DENGEKI", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&electricShockDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the electric shock, an attack of an enemy: the attacker crackles, then a
 *      bolt flies to every target and wraps it in electricity.
 * HOW: Loads the drawings when needed and starts the main task, which keeps the targets and the
 *      attacker.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00528200 ff7 PlayElectricShock */
void PlayElectricShock(s16 targetMask, s16 attacker)
{
    EffectTask *task;

    LoadElectricShockDrawings();
    task = &effectTasks[StartEffectTask((int)RunElectricShock)];
    task->x = targetMask;
    task->y = attacker;
}

/* WHAT IT DOES: Runs the first part of the electric shock at the attacker.
 * HOW: Frame 0 starts the electricity at the attacker with its sound. Frame 15 starts the shock
 *      at all targets at once and ends the task.
 * Entry: none; reads the running effect task; x holds the mask of the targets, y the attacker.
 * Exit: nothing. */
/* @implements 0x0052823E ff7 RunElectricShock */
void RunElectricShock(void)
{
    ShownEffectTask *newTask;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawElectricShockCharge)];
            GetActorBonePosition(task->y, battleActorStates[task->y].attachPart8, (PointWork *)((int)newTask + 8));
            newTask->valueD = -battleActorStates[task->y].bodyRadius;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)newTask + 8)), 319);
        }
        if (task->frame == 15) {
            ForEachTarget(task->x, task->y, 0, (int)StartElectricShockOnTarget);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the task of the electric shock for one target.
 * HOW: The task keeps the target in x and the attacker in y.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x00528343 ff7 StartElectricShockOnTarget */
void StartElectricShockOnTarget(s16 target, s16 attacker)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunElectricShockOnTarget)];
    task->x = target;
    task->y = attacker;
}

/* WHAT IT DOES: Runs the electric shock on one target.
 * HOW: Frame 0 sends out the bolt, which needs 8 frames to the target. Frame 8 starts the glow,
 *      two rings of sparks across each other and the electricity at the target, tells the
 *      battle of the hit and ends the task. All of it is shifted towards the camera by the size
 *      of the body. The place of the bolt lies in z, valueA and stepX, its movement in the
 *      three values after them.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052837C ff7 RunElectricShockOnTarget */
void RunElectricShockOnTarget(void)
{
    MovingEffectTask *newTask;
    EffectTask *task;
    s16 place[2];
    s16 targetPlaceZ;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunElectricShockBolt)];
            GetActorBonePosition(task->y, battleActorStates[task->y].attachPart8, (PointWork *)((int)newTask + 8));
            GetActorBonePosition(task->x, battleActorStates[task->x].centerPart, (PointWork *)place);
            newTask->stepZ = (place[0] - newTask->z) / 8;
            newTask->valueB = (place[1] - newTask->valueA) / 8;
            newTask->valueC = (targetPlaceZ - newTask->stepX) / 8;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)newTask + 8)), 80);
        }
        if (task->frame == 8) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawElectricShockGlow)];
            GetActorBonePosition(task->x, battleActorStates[task->x].centerPart, (PointWork *)((int)newTask + 8));
            newTask->valueD = -battleActorStates[task->x].bodyRadius;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)newTask + 8)), 75);
        }
        if (task->frame == 8) {
            GetActorBonePosition(task->x, battleActorStates[task->x].centerPart, (PointWork *)place);
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawElectricShockSparkRing)];
            *(Block8 *)((char *)newTask + 8) = *(Block8 *)place;
            newTask->valueD = -battleActorStates[task->x].bodyRadius;
            newTask->valueC = 0;
            newTask->valueB = 0;
            newTask->stepZ = 0;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawElectricShockSparkRing)];
            *(Block8 *)((char *)newTask + 8) = *(Block8 *)place;
            newTask->valueD = -battleActorStates[task->x].bodyRadius;
            newTask->stepZ = 0;
            newTask->valueB = 0x400;
            newTask->valueC = 0;
        }
        if (task->frame == 8) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawElectricShockCrackle)];
            GetActorBonePosition(task->x, battleActorStates[task->x].centerPart, (PointWork *)((int)newTask + 8));
            newTask->valueD = -battleActorStates[task->x].bodyRadius;
        }
        if (task->frame == 8) {
            ShowTargetHit(task->x);
        }
        if (task->frame >= 8) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves the head of the bolt from the attacker to the target.
 * HOW: Leaves a spark behind at every step. Ends after 8 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005286DE ff7 RunElectricShockBolt */
void RunElectricShockBolt(void)
{
    int spark;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        task->z += task->stepZ;
        task->valueA += task->valueB;
        task->stepX += task->valueC;
        spark = StartEffectTask((int)DrawElectricShockBoltSpark) * 32 + (int)&effectTasks[0].state;
        *(Block8 *)((char *)spark + 8) = *(Block8 *)((char *)task + 8);
        task->frame++;
        if (task->frame >= 8) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a spark of the bolt.
 * HOW: Plays the first 5 frames of the sprite. Only shown in front of the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052879E ff7 DrawElectricShockBoltSpark */
void DrawElectricShockBoltSpark(void)
{
    PsxTurnMatrix *matrix;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    electricShockBoltSparkAnimation = GetSecondOfSet(0, electricShockDrawings);
    electricShockBoltSparkTexture = GetSpriteOfSet(0, electricShockDrawings);
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), 0xd00, 0);
    if (matrix->transZ > 0) {
        electricShockBoltSparkFrame = task->frame;
        electricShockPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&electricShockBoltSparkAnimation, battleOrderingTable + 112, 12, electricShockPacketPointer);
    }
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 5) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the glow behind the electricity at the target.
 * HOW: Gets brighter for 20 frames and smaller for 40, then ends. Only shown in front of the
 *      camera.
 * Entry: none; reads the running effect task; valueD is the shift towards the camera.
 * Exit: nothing. */
/* @implements 0x0052886B ff7 DrawElectricShockGlow */
void DrawElectricShockGlow(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *task;
    int phaseFrame;
    int size;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    electricShockGlowTexture = GetSpriteOfSet(4, electricShockDrawings);
    size = task->frame * -0x3000 / 40 + 0x3000;
    phaseFrame = task->frame;
    if (phaseFrame < 20) {
        electricShockGlowBlue = phaseFrame * 128 / 20;
        electricShockGlowGreen = electricShockGlowBlue;
        electricShockGlowRed = electricShockGlowGreen;
    } else {
        phaseFrame -= 20;
        if (phaseFrame < 20) {
            electricShockGlowBlue = 128;
            electricShockGlowGreen = electricShockGlowBlue;
            electricShockGlowRed = electricShockGlowGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), size, task->valueD);
    if (matrix->transZ > 0) {
        electricShockPacketPointer = DrawEffectSprite((SpriteRectRequest *)electricShockGlowPictureRequest, battleOrderingTable + 112, 12, electricShockPacketPointer);
    }
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a ring of 16 sparks that tumbles around the target.
 * HOW: The ring has a radius of 500 and turns about all three axes. It comes in for 5 frames,
 *      stays 15 and goes in 5.
 * Entry: none; reads the running effect task; stepZ, valueB and valueC are the angles, valueD
 *        is the shift towards the camera.
 * Exit: nothing. */
/* @implements 0x00528997 ff7 DrawElectricShockSparkRing */
void DrawElectricShockSparkRing(void)
{
    int matrix[8];
    int spark;
    MovingEffectTask *task;
    s16 place[2];
    s16 pointZ;
    int curStep;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    electricShockRingSparkTexture = GetSpriteOfSet(4, electricShockDrawings);
    curStep = task->frame;
    if (curStep < 5) {
        electricShockRingSparkBlue = curStep * 128 / 5;
        electricShockRingSparkGreen = electricShockRingSparkBlue;
        electricShockRingSparkRed = electricShockRingSparkGreen;
    } else {
        curStep -= 5;
        if (curStep < 15) {
            electricShockRingSparkBlue = 128;
            electricShockRingSparkGreen = electricShockRingSparkBlue;
            electricShockRingSparkRed = electricShockRingSparkGreen;
        } else {
            curStep -= 15;
            if (curStep < 5) {
                electricShockRingSparkBlue = curStep * -128 / 5 + 128;
                electricShockRingSparkGreen = electricShockRingSparkBlue;
                electricShockRingSparkRed = electricShockRingSparkGreen;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    for (spark = 0; spark < 16; spark++) {
        place[0] = PsxSin((spark << 12) / 16) * 500 >> 12;
        place[1] = PsxCos((spark << 12) / 16) * 500 >> 12;
        pointZ = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 16), (PsxMatrix *)matrix);
        PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)place, (PointWork *)place);
        place[0] += task->z;
        place[1] += task->valueA;
        pointZ += task->stepX;
        PlaceScaledBillboard((EffectScratchVector *)place, 0x600, task->valueD);
        electricShockPacketPointer = DrawEffectSprite((SpriteRectRequest *)electricShockRingSparkPictureRequest, battleOrderingTable + 112, 12, electricShockPacketPointer);
    }
    if (!battlePaused) {
        task->stepZ += 80;
        task->valueB += 64;
        task->valueC += 80;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the electricity that wraps the target.
 * HOW: Plays the 12 frames of the sprite over and over. The pictures of the sprite are spread
 *      over three textures, which are put into the sprite each frame. Comes in for 5 frames,
 *      stays 35 and goes in 5.
 * Entry: none; reads the running effect task; valueD is the shift towards the camera.
 * Exit: nothing. */
/* @implements 0x00528BD4 ff7 DrawElectricShockCrackle */
void DrawElectricShockCrackle(void)
{
    ShownEffectTask *task;
    int phaseFrame;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    phaseFrame = task->frame;
    if (phaseFrame < 5) {
        electricShockCrackleBlue = phaseFrame * 128 / 5;
        electricShockCrackleGreen = electricShockCrackleBlue;
        electricShockCrackleRed = electricShockCrackleGreen;
    } else {
        phaseFrame -= 5;
        if (phaseFrame < 35) {
            electricShockCrackleBlue = 128;
            electricShockCrackleGreen = electricShockCrackleBlue;
            electricShockCrackleRed = electricShockCrackleGreen;
        } else {
            phaseFrame -= 35;
            if (phaseFrame < 5) {
                electricShockCrackleBlue = phaseFrame * -128 / 5 + 128;
                electricShockCrackleGreen = electricShockCrackleBlue;
                electricShockCrackleRed = electricShockCrackleGreen;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    electricShockCrackleFrame = task->frame % 12;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), 0x2000, task->valueD);
    electricShockCrackleAnimation = GetSecondOfSet(1, electricShockDrawings);
    electricShockCrackleTexture = GetSpriteOfSet(1, electricShockDrawings);
    if (electricShockCrackleAnimation) {
        electricShockCrackleAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(1, electricShockDrawings);
        *(int *)((char *)electricShockCrackleAnimation + 36) = (int)GetSpriteOfSet(2, electricShockDrawings);
        *(int *)((char *)electricShockCrackleAnimation + 40) = (int)GetSpriteOfSet(3, electricShockDrawings);
    }
    electricShockPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&electricShockCrackleAnimation, battleOrderingTable + 112, 12, electricShockPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the electricity at the attacker before the bolt.
 * HOW: The same sprite as at the target at half the size. Comes in for 5 frames, stays 10 and
 *      goes in 5.
 * Entry: none; reads the running effect task; valueD is the shift towards the camera.
 * Exit: nothing. */
/* @implements 0x00528D9A ff7 DrawElectricShockCharge */
void DrawElectricShockCharge(void)
{
    ShownEffectTask *task;
    int phaseFrame;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    phaseFrame = task->frame;
    if (phaseFrame < 5) {
        electricShockChargeBlue = phaseFrame * 128 / 5;
        electricShockChargeGreen = electricShockChargeBlue;
        electricShockChargeRed = electricShockChargeGreen;
    } else {
        phaseFrame -= 5;
        if (phaseFrame < 10) {
            electricShockChargeBlue = 128;
            electricShockChargeGreen = electricShockChargeBlue;
            electricShockChargeRed = electricShockChargeGreen;
        } else {
            phaseFrame -= 10;
            if (phaseFrame < 5) {
                electricShockChargeBlue = phaseFrame * -128 / 5 + 128;
                electricShockChargeGreen = electricShockChargeBlue;
                electricShockChargeRed = electricShockChargeGreen;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    electricShockChargeFrame = task->frame % 12;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), 0x1000, task->valueD);
    electricShockChargeAnimation = GetSecondOfSet(1, electricShockDrawings);
    electricShockChargeTexture = GetSpriteOfSet(1, electricShockDrawings);
    if (electricShockChargeAnimation) {
        electricShockChargeAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(1, electricShockDrawings);
        *(int *)((char *)electricShockChargeAnimation + 36) = (int)GetSpriteOfSet(2, electricShockDrawings);
        *(int *)((char *)electricShockChargeAnimation + 40) = (int)GetSpriteOfSet(3, electricShockDrawings);
    }
    electricShockPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&electricShockChargeAnimation, battleOrderingTable + 112, 12, electricShockPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}
