#include "game.h"

/* WHAT IT DOES: Loads the models and sprites of the attacks Tail Laser, Lapis Laser and Wide
 *      Grazer.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for three models and ten sprites of the folder SPECIAL/TELE with keep kind 0: the blast,
 *      the ball of light, the beam, the light, splinters, two hits, two kinds of sparks of
 *      electricity, an explosion, two kinds of smoke and a flying spark.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x00526D10 ff7 LoadTailLaserEffect */
void LoadTailLaserEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !tailLaserSet) {
        myDrawingCount = 13;
        drawings = tailLaserFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/TELE", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&tailLaserSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attacks Tail Laser of the Guard Scorpion and Jenova
 *      BIRTH, Lapis Laser of the Carry Armor and Wide Grazer of the Ice Golem.
 * HOW: Loads the set if needed and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00526DA0 ff7 StartTailLaserEffect */
void StartTailLaserEffect(int targets, int user)
{
    LoadTailLaserEffect();
    AimTailLaser(targets, user);
}

/* WHAT IT DOES: Notes who fires and at whom, and starts the task that runs the effect.
 * HOW: The beam comes from the last attach part of the attacker. The task gets the middle of
 *      the places of the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00526DBA ff7 AimTailLaser */
void AimTailLaser(int targets, int user)
{
    EffectTask *task;

    tailLaserTargets = targets;
    task = &effectTasks[StartEffectTask((int)RunTailLaser)];
    task->otherActor = user;
    GetActorBonePosition(user, battleActorStates[user].attachPart15, (PointWork *)&tailLaserMuzzleX);
    GetTargetsCentre(targets, (PointWork *)((int)task + 4));
}

/* WHAT IT DOES: Runs the attack: darkens the stage and starts the beam.
 * HOW: On the first frame the beam starts to sweep over the ground 4096 units beside the middle
 *      of the targets and moves by 546 a frame toward the other side. The stage goes dark by
 *      three quarters over 10 frames. On frame 45 the light comes back and the task ends. Halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00526E28 ff7 RunTailLaser */
void RunTailLaser(void)
{
    MovingEffectTask *sweep;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            sweep = (MovingEffectTask *)&effectTasks[StartEffectTask((int)SweepTailLaser)];
            sweep->x = task->x + 0x1000;
            sweep->y = 0;
            sweep->z = task->z;
            sweep->stepX = 0xfdde;
            sweep->stepZ = 0;
            sweep->stepY = 0;
            RunSoundCommand(40, 64, 371, 0, 0, 0, 0, 0, 0);
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            FadeStageBrightness(0xc00, 10);
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = 0xffff;
            FadeStageBrightness(0, 10);
        }
    }
}

/* WHAT IT DOES: Sweeps the beam over the ground and strikes the targets it reaches.
 * HOW: Draws the light and the ball of light at the muzzle. Each frame it starts one picture of
 *      the beam to the present point of the ground and a puff of smoke there, and every second
 *      frame it throws up a splinter. When the point is less than 600 units from a target along
 *      x, the hit of that target starts and it is taken out of the mask, so that each one is
 *      struck once. Ends after 15 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00526F40 ff7 SweepTailLaser */
void SweepTailLaser(void)
{
    s16 targetPlace[4];
    MovingEffectTask *child;
    s16 i;
    s16 angle;
    EffectTask *taskNow;
    int distance;

    taskNow = &effectTasks[currentEffectTask];
    tailLaserLightAnimation = GetSecondOfSet(3, tailLaserSet);
    tailLaserLightTexture = GetSpriteOfSet(3, tailLaserSet);
    tailLaserBallRequest = GetDrawingOfSet(1, tailLaserSet);
    PlaceScaledBillboard((EffectScratchVector *)&tailLaserMuzzleX, 0x3000, 0);
    if (tailLaserLightAnimation) {
        tailLaserLightFrame = taskNow->frame % tailLaserLightAnimation->kind->frameCount;
    }
    tailLaserPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&tailLaserLightAnimation, battleOrderingTable + 112, 12, tailLaserPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)&tailLaserMuzzleX, 0x1000, 0);
    PsxSetFarColour(0, 0, 0);
    tailLaserPacketPointer = DrawEffectModel((ModelDrawRequest *)&tailLaserBallRequest, battleOrderingTable + 112, 12, tailLaserPacketPointer);
    if (battlePaused) {
    } else {
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTailLaserBeam)];
        child->stepX = taskNow->x;
        child->stepZ = taskNow->z;
        child->stepY = 0;
        child->stepC = taskNow->frame % 2 + 3;
        taskNow->x += taskNow->stepX;
        if (!(taskNow->frame % 2)) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTailLaserFragment)];
            child->x = taskNow->x;
            child->z = taskNow->z;
            child->y = 0;
            angle = rand() % 0x1000;
            child->stepX = PsxCos(angle) * 100 >> 12;
            child->stepZ = PsxSin(angle) * 100 >> 12;
            child->stepY = -rand() % 200 - 100;
            child->stepC = rand() % 16 + 4;
        }
        child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawTailLaserPicture)];
        child->x = taskNow->x + rand() % 200 + (-100);
        child->z = taskNow->z + rand() % 200 + (-100);
        child->y = 0;
        child->stepC = 5;
        for (i = 0; i < 10; i++) {
            if (tailLaserTargets & 1 << i) {
                GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)targetPlace);
                distance = targetPlace[0] - taskNow->x;
                if (distance < 0) {
                    distance = -distance;
                }
                if (distance < 600) {
                    child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunTailLaserHit)];
                    GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)child + 12));
                    tailLaserTargets ^= 1 << i;
                    child->target = i;
                    RunSoundCommand(41, 64, 374, 0, 0, 0, 0, 0, 0);
                }
            }
        }
        taskNow->frame++;
        if (taskNow->frame == 15) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of six short pictures of the attack: two hits, two kinds of
 *      electricity, an explosion or a puff of smoke.
 * HOW: A sprite that faces the camera at twice its size. The smoke takes its texture from the
 *      first effect sheet of the battle. It ends after its last picture. Nothing moves while
 *      the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00527344 ff7 DrawTailLaserPicture */
void DrawTailLaserPicture(void)
{
    PictureEffectTask *task;

    task = (PictureEffectTask *)&drawTasks[currentDrawTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    tailLaserPictureAnimation = GetSecondOfSet(tailLaserPictureNumbers[task->pictureIndex], tailLaserSet);
    if (task->pictureIndex != 5) {
        tailLaserPictureTexture = GetSpriteOfSet(tailLaserPictureNumbers[task->pictureIndex], tailLaserSet);
    } else {
        tailLaserPictureTexture = GetBattleTexture(1, battleResources);
    }
    tailLaserPictureFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&tailLaserPictureAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && tailLaserPictureAnimation) {
        task->frame++;
        if (task->frame == tailLaserPictureAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one splinter that jumps from the ground under the beam.
 * HOW: The sprite faces the camera and spins by 512 a frame. It falls by 20 more each frame and
 *      bounces off the ground with its full speed. From frame 7 on it gets darker and is
 *      blended with the picture. Numbers under 4 would be drawn smaller, but the beam gives
 *      only 4 to 19. It ends after 15 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00527452 ff7 DrawTailLaserFragment */
void DrawTailLaserFragment(void)
{
    s16 turns[2];
    s16 angleZ;
    int turnMatrixKept[8];
    s16 curBrightness;
    s16 matrix;
    s16 theMatrixRow1[2];
    s16 scaleYYKept;
    s16 scaleRow2;
    s16 scaleZZ[8];
    s16 column;
    int projectionFlags;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    tailLaserFragmentAnimation = GetSecondOfSet(4, tailLaserSet);
    tailLaserFragmentTexture = GetSpriteOfSet(4, tailLaserSet);
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&scaleRow2 + column * 2) = 0;
        theMatrixRow1[column + 1] = 0;
        *(s16 *)((char *)&matrix + column * 2) = 0;
    }
    curBrightness = oneTask->frame < 7 ? 8 : 15 - oneTask->frame;
    turns[1] = 0;
    turns[0] = turns[1];
    angleZ = oneTask->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)scaleZZ + 2), &projectionFlags);
    scaleZZ[0] = oneTask->stepC < 4 ? 0x1400 : 0x2000;
    scaleYYKept = scaleZZ[0];
    matrix = scaleYYKept;
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)turnMatrixKept);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)turnMatrixKept);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    tailLaserFragmentFrame = oneTask->stepC;
    tailLaserFragmentCode = curBrightness - 8 ? 46 : 44;
    tailLaserFragmentBlue = curBrightness * 16;
    tailLaserFragmentGreen = tailLaserFragmentBlue;
    tailLaserFragmentRed = tailLaserFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&tailLaserFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        if (oneTask->y > 0) {
            oneTask->y = 0;
            oneTask->stepY *= -1;
        }
        oneTask->stepY += 20;
        oneTask->valueC += 512;
        oneTask->frame++;
        if (oneTask->frame == 15) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the beam from the muzzle to one point of the ground.
 * HOW: The model is laid along the way and stretched to its length; 2600 is the length of the
 *      model. It is shown for four frames and faded by a quarter each frame, so that the sweep
 *      leaves a fan behind. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005276E6 ff7 DrawTailLaserBeam */
void DrawTailLaserBeam(void)
{
    int turnMatrix[4];
    int curPlaceXY[2];
    int onePlaceZ[2];
    s16 way[2];
    s16 theWayZ;
    MovingEffectTask *running;
    int directionMatrix[8];
    int viewMatrix[8];
    s16 distance;

    running = (MovingEffectTask *)&effectTasks[currentEffectTask];
    tailLaserBeamRequest = GetDrawingOfSet(2, tailLaserSet);
    PsxRotMatrixYXZ((EffectScratchVector *)tailLaserBeamAngles, (PsxMatrix *)turnMatrix);
    way[0] = running->stepX - tailLaserMuzzleX;
    way[1] = running->stepY - tailLaserMuzzleY;
    theWayZ = running->stepZ - tailLaserMuzzleZ;
    distance = PsxSquareRoot0(way[0] * way[0] + way[1] * way[1] + theWayZ * theWayZ);
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)directionMatrix);
    PsxMulMatrix0((PsxMatrix *)directionMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    tailLaserBeamLength = (distance << 12) / 0xa28;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)tailLaserBeamScale);
    *(int *)((char *)curPlaceXY + 2) = tailLaserMuzzleX;
    *(int *)((char *)curPlaceXY + 6) = tailLaserMuzzleY;
    *(int *)((char *)onePlaceZ + 2) = tailLaserMuzzleZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    tailLaserBeamFade = running->frame * 0x400;
    tailLaserPacketPointer = DrawEffectModel((ModelDrawRequest *)&tailLaserBeamRequest, battleOrderingTable + 112, 12, tailLaserPacketPointer);
    if (battlePaused) {
    } else {
        running->frame++;
        if (running->frame == 4) {
            running->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Runs the hit on one target.
 * HOW: On the first frame twelve sparks fly from the ground in a circle, each at a random
 *      slope. On frames 0, 4 and 8 a blast rises from the ground at the edge of the body, a
 *      third of a turn apart. For six frames two puffs of smoke a frame rise around the target.
 *      From frame 19 to 29 one hit and one spark of electricity a frame flash up over it. On
 *      frame 20 the target shows its hit. Ends on frame 30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005278A2 ff7 RunTailLaserHit */
void RunTailLaserHit(void)
{
    s16 turns[2];
    s16 angleZ;
    s16 pushStore[2];
    s16 pushZ;
    int matrix[8];
    PictureEffectTask *child;
    s16 i;
    s16 angle;
    MovingEffectTask *hit;
    s16 ownRadius;

    hit = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!hit->frame) {
            for (i = 0; i < 12; i++) {
                child = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawTailLaserSpark)];
                child->x = hit->stepX;
                child->y = 0;
                child->z = hit->stepZ;
                angle = -rand() % 0x400;
                child->valueB = angle;
                pushStore[0] = PsxCos(angle) * 160 >> 12;
                pushStore[1] = PsxSin(angle) * 160 >> 12;
                pushZ = 0;
                angleZ = 0;
                turns[0] = angleZ;
                turns[1] = i * 256;
                child->pictureIndex = turns[1];
                PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
                PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)pushStore, (PointWork *)((int)child + 12));
            }
        }
        if (hit->frame < 12 && !(hit->frame % 4)) {
            angle = hit->frame >> 2;
            ownRadius = battleActorStates[hit->target].bodyRadius;
            child = (PictureEffectTask *)&effectTasks[StartEffectTask((int)DrawTailLaserBlast)];
            child->x = hit->stepX + (PsxSin(angle * 0x555) * ownRadius >> 12);
            child->y = 0;
            child->z = hit->stepZ + (PsxCos(angle * 0x555) * ownRadius >> 12);
        }
        if (hit->frame < 6) {
            for (i = 0; i < 2; i++) {
                child = (PictureEffectTask *)&effectTasks[StartEffectTask((int)DrawTailLaserSmoke)];
                child->x = hit->stepX + rand() % 0x640 + (-800);
                child->y = -rand() % 500;
                child->z = hit->stepZ + rand() % 0x640 + (-800);
            }
        }
        if (hit->frame > 18 && hit->frame < 30) {
            child = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawTailLaserPicture)];
            child->x = hit->stepX + rand() % 0x4b0 + (-600);
            child->y = hit->stepY + -rand() % 500 + (-200);
            child->z = hit->stepZ + rand() % 0x4b0 + (-600);
            child->pictureIndex = rand() % 2 + 2;
            child = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawTailLaserPicture)];
            child->x = hit->stepX + rand() % 0x4b0 + (-600);
            child->y = hit->stepY + -rand() % 500 + (-200);
            child->z = hit->stepZ + rand() % 0x4b0 + (-600);
            child->pictureIndex = rand() % 2;
        }
        if (hit->frame == 20) {
            ShowTargetHit(hit->target);
        }
        hit->frame++;
        if (hit->frame == 30) {
            hit->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of smoke around a target.
 * HOW: A sprite that faces the camera. It begins at twice its size, grows by 192 of 4096 a
 *      frame and gets darker by 4. It holds its eighth picture until it ends after 24 frames.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00527D04 ff7 DrawTailLaserSmoke */
void DrawTailLaserSmoke(void)
{
    s16 picture;
    EffectTask *puff;

    puff = &effectTasks[currentEffectTask];
    tailLaserSmokeAnimation = GetSecondOfSet(12, tailLaserSet);
    tailLaserSmokeTexture = GetSpriteOfSet(12, tailLaserSet);
    picture = puff->frame < 8 ? puff->frame : 7;
    PlaceScaledBillboard((EffectScratchVector *)((int)puff + 4), puff->frame * 192 + 0x2000, 0);
    tailLaserSmokeFrame = picture;
    tailLaserSmokeBlue = 96 - puff->frame * 4;
    tailLaserSmokeGreen = tailLaserSmokeBlue;
    tailLaserSmokeRed = tailLaserSmokeGreen;
    tailLaserPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&tailLaserSmokeAnimation, battleOrderingTable + 112, 12, tailLaserPacketPointer);
    if (!battlePaused) {
        puff->frame++;
        if (puff->frame == 24) {
            puff->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark that flies out of the ground.
 * HOW: The sprite is six times its size and is turned in space along its flight, not toward the
 *      camera. It gets darker by 16 a frame and ends after 8 frames. Nothing moves while the
 *      battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00527E25 ff7 DrawTailLaserSpark */
void DrawTailLaserSpark(void)
{
    s16 turns[2];
    s16 angleZ;
    int turnMatrixKept[8];
    s16 matrix;
    s16 theMatrixRow1[2];
    s16 scaleYYKept;
    s16 scaleRow2;
    s16 scaleZZ[8];
    s16 column;
    int projectionFlags;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&drawTasks[currentDrawTask];
    tailLaserSparkAnimation = GetSecondOfSet(11, tailLaserSet);
    tailLaserSparkTexture = GetSpriteOfSet(11, tailLaserSet);
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&scaleRow2 + column * 2) = 0;
        theMatrixRow1[column + 1] = 0;
        *(s16 *)((char *)&matrix + column * 2) = 0;
    }
    angleZ = oneTask->valueC + 0x400;
    turns[0] = 0;
    turns[1] = oneTask->stepC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)scaleZZ + 2), &projectionFlags);
    scaleZZ[0] = 0x6000;
    scaleYYKept = scaleZZ[0];
    matrix = scaleYYKept;
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)battleCameraMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)turnMatrixKept);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)turnMatrixKept);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    tailLaserSparkBlue = 128 - oneTask->frame * 16;
    tailLaserSparkGreen = tailLaserSparkBlue;
    tailLaserSparkRed = tailLaserSparkGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&tailLaserSparkAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        oneTask->frame++;
        if (oneTask->frame == 8) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one blast that rises at the edge of a target.
 * HOW: The model grows from two to four times its size in width while its height stays twice,
 *      along a quarter of a sine wave, and its brightness falls along the cosine. It ends after
 *      30 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00528022 ff7 DrawTailLaserBlast */
void DrawTailLaserBlast(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    EffectTask *blast;
    int ownViewMatrix[8];

    blast = &effectTasks[currentEffectTask];
    tailLaserBlastRequest = GetDrawingOfSet(0, tailLaserSet);
    PsxRotMatrixYXZ((EffectScratchVector *)tailLaserBlastAngles, (PsxMatrix *)matrix);
    tailLaserBlastScaleZ = (PsxSin(blast->frame * 34) << 13 >> 12) + 0x2000;
    tailLaserBlastScaleX = tailLaserBlastScaleZ;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&tailLaserBlastScaleX);
    *(int *)((char *)placeXY + 2) = blast->x;
    *(int *)((char *)placeXY + 6) = blast->y;
    *(int *)((char *)placeZ + 2) = blast->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    tailLaserBlastFade = PsxCos(blast->frame * 34) * 128 >> 12;
    tailLaserPacketPointer = DrawEffectModel((ModelDrawRequest *)&tailLaserBlastRequest, battleOrderingTable + 112, 12, tailLaserPacketPointer);
    if (battlePaused) {
    } else {
        blast->frame++;
        if (blast->frame == 30) {
            blast->state = 0xffff;
        }
    }
}
