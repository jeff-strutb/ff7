#include "game.h"

/* WHAT IT DOES: Loads the models and the sprite of the attack Seed Shot of the Search Crown.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two models and a sprite of the folder SPECIAL/TANE with keep kind 0: two kinds of
 *      seeds and the mark of a hit.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x0055D1B0 ff7 LoadSeedShotEffect */
void LoadSeedShotEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !seedShotSet) {
        myDrawingCount = 3;
        drawings = seedShotFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/TANE", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&seedShotSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attack Seed Shot.
 * HOW: Loads the set if needed, starts one burst for each target with four frames between them,
 *      and plays the sound at the attacker.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055D240 ff7 StartSeedShotEffect */
void StartSeedShotEffect(int targets, int user)
{
    LoadSeedShotEffect();
    ForEachTarget(targets, user, 4, (int)ShootSeedsAtTarget);
    PlayBattleSoundAtActor(100, user, 64);
}

/* WHAT IT DOES: Starts the burst of seeds at one target.
 * HOW: Notes the ninth attach part of the attacker as the muzzle and the middle of the target
 *      as the aim.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055D272 ff7 ShootSeedsAtTarget */
void ShootSeedsAtTarget(int targetArg, int user)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunSeedShot)];
    GetActorBonePosition(user, battleActorStates[user].attachPart8, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the burst at one target: the seeds, the hit and the hit marks.
 * HOW: For 15 frames two seeds a frame leave the muzzle. They start at random places of a field
 *      300 wide, 300 high and 100 deep that is turned toward the target, and cover an eighth of
 *      the way each frame. Their kind is random. On frame 15 the target shows its hit. From
 *      frame 9 to 27 one hit mark a frame appears within 400 units of the target, moved toward
 *      the camera by the radius of the body. The body part and the radius for these are taken
 *      from the record of the single target, so with several targets, when that number is 15,
 *      they are read from behind the ten actors. Ends on frame 40. Halts while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055D2E8 ff7 RunSeedShot */
void RunSeedShot(void)
{
    s16 turns[2];
    s16 angleZ;
    int projectionFlagsNow;
    int matrix[4];
    int matrixEnd[2];
    int thisShiftZ[2];
    MovingEffectTask *part;
    int oneNotUsed;
    s16 iNow;
    s16 flight[2];
    s16 ownFlightZ;
    MovingEffectTask *taskUsed;
    int spare;
    s16 spread[2];
    s16 scatterZHeld;
    int unused;

    taskUsed = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (taskUsed->frame < 15) {
            turns[1] = PsxArcTan(taskUsed->stepX - taskUsed->x, taskUsed->stepZ - taskUsed->z);
            angleZ = 0;
            turns[0] = angleZ;
            PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
            *(int *)((char *)thisShiftZ + 2) = 0;
            *(int *)((char *)matrixEnd + 6) = *(int *)((char *)thisShiftZ + 2);
            *(int *)((char *)matrixEnd + 2) = *(int *)((char *)matrixEnd + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            flight[0] = (taskUsed->stepX - taskUsed->x) / 8;
            flight[1] = (taskUsed->stepY - taskUsed->y) / 8;
            ownFlightZ = (taskUsed->stepZ - taskUsed->z) / 8;
            for (iNow = 0; iNow < 2; iNow++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunShotSeed)];
                spread[0] = rand() % 300 - 150;
                spread[1] = rand() % 300 - 150;
                scatterZHeld = rand() % 100 - 50;
                PsxRotTransSV((EffectScratchVector *)spread, (EffectScratchVector *)spread, &projectionFlagsNow);
                part->x = taskUsed->x + spread[0];
                part->y = taskUsed->y + spread[1];
                part->z = taskUsed->z + scatterZHeld;
                part->stepX = flight[0];
                part->stepY = flight[1];
                part->stepZ = ownFlightZ;
                part->valueD = turns[1];
                part->stepD = 0xfc00;
                part->valueC = rand() % 2;
            }
        }
        if (taskUsed->frame == 15) {
            ShowTargetHit(taskUsed->target);
        }
        if (taskUsed->frame > 8 && taskUsed->frame < 28) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSeedShotHitMark)];
            GetActorBonePosition(taskUsed->target, battleActorStates[singleTargetActor].centerPart, (PointWork *)((int)part + 4));
            part->x += rand() % 800 - 400;
            part->y += rand() % 800 - 400;
            part->z += rand() % 800 - 400;
            part->valueC = 0x3000;
            part->stepC = -battleActorStates[singleTargetActor].bodyRadius;
        }
        taskUsed->frame++;
        if (taskUsed->frame == 40) {
            taskUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one hit mark of the seeds.
 * HOW: A sprite in its normal size that faces the camera, moved toward it. It ends after its
 *      last picture. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055D650 ff7 DrawSeedShotHitMark */
void DrawSeedShotHitMark(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    seedShotHitMarkAnimation = GetSecondOfSet(2, seedShotSet);
    seedShotHitMarkTexture = GetSpriteOfSet(2, seedShotSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, task->stepC);
    seedShotHitMarkFrame = task->frame;
    seedShotPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&seedShotHitMarkAnimation, battleOrderingTable + 112, 12, seedShotPacketPointer);
    if (!battlePaused && seedShotHitMarkAnimation) {
        task->frame++;
        if (task->frame >= seedShotHitMarkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one seed.
 * HOW: The model is an eighth of its size and points along its flight. On frame 8, when it has
 *      reached the target, it bounces off: it jumps up by 256 in a random direction with a
 *      random turn. From then on it spins by 128 a frame, falls by 52 more each frame, and
 *      bounces off the ground with half its speed. It ends after 30 frames. Each frame gives a
 *      brightness of 128 only to the request of the first kind of seed; the one of the second
 *      kind keeps 0. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055D727 ff7 RunShotSeed */
void RunShotSeed(void)
{
    s16 turns[2];
    s16 angleZ;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int unused[4];
    MovingEffectTask *taskNow;
    s16 speed;
    int ownViewMatrix[8];
    s16 oneAngle;

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    seedShotFirstSeedRequest = GetDrawingOfSet(0, seedShotSet);
    seedShotSecondSeedRequest = GetDrawingOfSet(1, seedShotSet);
    turns[0] = taskNow->stepD;
    turns[1] = taskNow->valueD;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)seedShotSeedScale);
    *(int *)((char *)placeXY + 2) = taskNow->x;
    *(int *)((char *)placeXY + 6) = taskNow->y;
    *(int *)((char *)placeZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    seedShotFirstSeedPalette = 0;
    seedShotFirstSeedFade = 128;
    if (taskNow->valueC) {
        seedShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&seedShotFirstSeedRequest, battleOrderingTable + 112, 12, seedShotPacketPointer);
    } else {
        seedShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&seedShotSecondSeedRequest, battleOrderingTable + 112, 12, seedShotPacketPointer);
    }
    if (battlePaused) {
    } else {
        if (taskNow->frame == 8) {
            oneAngle = rand() & 0xfff;
            speed = rand() % 6;
            taskNow->stepX = PsxCos(oneAngle) * speed >> 8;
            taskNow->stepZ = PsxSin(oneAngle) * speed >> 8;
            taskNow->stepY = 0xff00;
            taskNow->stepD = rand() & 0xfff;
            taskNow->valueD = rand() & 0xfff;
        }
        if (taskNow->frame > 8) {
            taskNow->stepD += 128;
            taskNow->stepY += 52;
        }
        taskNow->x += taskNow->stepX;
        taskNow->y += taskNow->stepY;
        taskNow->z += taskNow->stepZ;
        if (taskNow->y > 0) {
            taskNow->stepY = -(taskNow->stepY >> 1);
            taskNow->y = 0;
        }
        taskNow->frame++;
        if (taskNow->frame == 30) {
            taskNow->state = 0xffff;
        }
    }
}
