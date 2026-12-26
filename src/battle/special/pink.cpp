#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that blows pink rings and
 *      hearts at the targets.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the six files of the folder SPECIAL/PINK with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the pink hearts is loaded. */
/* @implements 0x00520200 ff7 LoadPinkHeartsEffect */
void LoadPinkHeartsEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !pinkHeartsSet) {
        myDrawingCount = 6;
        drawings = pinkHeartsFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/PINK", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&pinkHeartsSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that blows pink rings and hearts at the targets.
 * HOW: Sets the end mark, the light of the swirl and the light of the screen to 0 and starts
 *      the attack.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00520290 ff7 StartPinkHeartsEffect */
void StartPinkHeartsEffect(int targets, int attacker)
{
    pinkHeartsDone = 0;
    pinkSwirlLight = 0;
    pinkScreenLight = 0;
    StartPinkHeartsTask(targets, attacker);
}

/* WHAT IT DOES: Loads the pink hearts and starts the task that directs them, with their sound.
 * HOW: Notes the targets, a point on the attacker and the middle of the targets, frees the 200
 *      rings and starts the task of the hearts.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005202C2 ff7 StartPinkHeartsTask */
void StartPinkHeartsTask(int targets, int attacker)
{
    int newTask;
    s16 ring;

    pinkHeartsTargets = targets;
    LoadPinkHeartsEffect();
    newTask = StartEffectTask((int)RunPinkHeartsEffect) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)(newTask + 4));
    GetTargetsCentre(targets, (PointWork *)(newTask + 12));
    for (ring = 0; ring < 200; ring++) {
        pinkRings[ring].used = 0;
    }
    StartPinkParticles();
    PlayBattleSoundAtActor(287, attacker, 64);
}

/* WHAT IT DOES: Directs the pink hearts and colours the screen.
 * HOW: The screen turns pink by 4 a frame for 16 frames and back after frame 94. Frame 0 starts
 *      the rings and the swirl from the attacker to the targets, the swirl as long as the way.
 *      Frame 48 starts a light on each target with a sound, frame 80 shows the hits. Frame 110
 *      sets the end mark for the hearts and ends the task; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00520376 ff7 RunPinkHeartsEffect */
void RunPinkHeartsEffect(void)
{
    MovingEffectTask *newTask;
    int ownUnused[2];
    s16 target;
    s16 theDistance;
    MovingEffectTask *task;
    s16 curWayX;
    s16 wayZ;
    s16 direction;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(pinkScreenLight, 0, pinkScreenLight);
    if (battlePaused) {
    } else {
        if (task->frame < 16) {
            pinkScreenLight += 4;
        }
        if (task->frame > 94) {
            pinkScreenLight -= 4;
        }
        if (!task->frame) {
            direction = PsxArcTan(task->stepX - task->x, task->stepZ - task->z);
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunPinkRings)];
            newTask->x = task->x;
            newTask->y = task->y;
            newTask->z = task->z;
            newTask->stepX = (task->stepX - task->x) / 20;
            newTask->stepY = 0;
            newTask->stepZ = (task->stepZ - task->z) / 20;
            newTask->valueC = direction;
            newTask->stepD = 0;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPinkSwirl)];
            newTask->x = task->x;
            newTask->y = task->y;
            newTask->z = task->z;
            newTask->stepZ = 0x400;
            newTask->stepY = direction - 0x400;
            curWayX = task->stepX - task->x;
            wayZ = task->stepZ - task->z;
            theDistance = PsxSquareRoot0(curWayX * curWayX + wayZ * wayZ);
            newTask->valueD = theDistance * 0x1500 / 0xaf0;
            newTask->stepD = 0;
        }
        if (task->frame == 48) {
            for (target = 0; target < 10; target++) {
                if (pinkHeartsTargets & 1 << target) {
                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPinkTargetLight)];
                    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)newTask + 4));
                }
            }
            PlayBattleSoundAtActor(411, -1, 64);
        }
        if (task->frame == 80) {
            for (target = 0; target < 10; target++) {
                if (pinkHeartsTargets & 1 << target) {
                    ShowTargetHit(target);
                }
            }
        }
        task->frame++;
        if (task->frame == 110) {
            pinkHeartsDone = 1;
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves the pink rings that fly from the attacker to the targets.
 * HOW: Frames 1 to 24 add four rings each, at a random angle and distance around the way. Every
 *      ring turns by 128 a frame around the way and is freed after 25 frames. The task ends
 *      when no ring is left.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005206B6 ff7 RunPinkRings */
void RunPinkRings(void)
{
    PinkRing *ownRing;
    s16 liveCount;
    s16 i;
    MovingEffectTask *ownTask;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    DrawPinkRings(ownTask);
    if (battlePaused) {
    } else {
        ownTask->stepD += 10;
        if (ownTask->frame > 0 && ownTask->frame < 25) {
            for (i = 0; i < 4; i++) {
                ownRing = TakePinkRing();
                if (ownRing) {
                    ownRing->radius = rand() % 800;
                    ownRing->angle = rand() & 0xfff;
                }
            }
        }
        i = 0;
        for (liveCount = 0; i < 200; i++) {
            if (pinkRings[i].used) {
                liveCount++;
                pinkRings[i].angle -= 128;
                pinkRings[i].age++;
                if (pinkRings[i].age == 25) {
                    pinkRings[i].used = 0;
                }
            }
        }
        ownTask->frame++;
        if (ownTask->frame > 25 && !liveCount) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Finds a free pink ring and takes it.
 * HOW: Looks through the 200 rings from the start, marks the first free one as used and clears
 *      its age.
 * Entry: none.
 * Exit: the ring, or 0 when all are in use. */
/* @implements 0x00520836 ff7 TakePinkRing */
PinkRing *TakePinkRing(void)
{
    s16 ring;

    for (ring = 0; ring < 200; ring++) {
        if (!pinkRings[ring].used) {
            pinkRings[ring].used = 1;
            pinkRings[ring].age = 0;
            return &pinkRings[ring];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws all pink rings in flight.
 * HOW: Works out the place of each ring from its angle, its distance and its age: it goes away
 *      from the way as it gets older, and the cone gets wider with time. A ring grows and fades
 *      in the last eight of its 25 frames. The count of the rings drawn is not used.
 * Entry: the task of the rings, with the start, the movement, the direction and the width of
 *        the cone.
 * Exit: nothing. */
/* @implements 0x0052089B ff7 DrawPinkRings */
void DrawPinkRings(MovingEffectTask *ringTask)
{
    s16 turnAngles[2];
    s16 angleZ;
    int depthFlag;
    s16 ringPlace[2];
    s16 placeZ;
    s16 shownCount;
    int unused;
    s16 light;
    int thisWayMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    s16 theI;
    int unusedKept;

    pinkRingAnimation = GetSecondOfSet(2, pinkHeartsSet);
    pinkRingTexture = GetSpriteOfSet(2, pinkHeartsSet);
    angleZ = 0;
    turnAngles[0] = angleZ;
    turnAngles[1] = ringTask->valueC;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)thisWayMatrix);
    *(int *)((char *)shiftZ + 2) = 0;
    *(int *)((char *)matrixShift + 6) = *(int *)((char *)shiftZ + 2);
    *(int *)((char *)matrixShift + 2) = *(int *)((char *)matrixShift + 6);
    theI = 0;
    for (shownCount = 0; theI < 200; theI++) {
        if (pinkRings[theI].used) {
            shownCount++;
            ringPlace[0] = PsxCos(pinkRings[theI].angle) * pinkRings[theI].radius * pinkRings[theI].age / 20 * (ringTask->stepD + 256) >> 20;
            ringPlace[1] = PsxSin(pinkRings[theI].angle) * pinkRings[theI].radius * pinkRings[theI].age / 20 * (ringTask->stepD + 256) >> 20;
            placeZ = 0;
            PsxSetRotMatrix((PsxTurnMatrix *)thisWayMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)thisWayMatrix);
            PsxRotTransSV((EffectScratchVector *)ringPlace, (EffectScratchVector *)ringPlace, &depthFlag);
            ringPlace[0] += ringTask->x + ringTask->stepX * pinkRings[theI].age;
            ringPlace[1] += ringTask->y + ringTask->stepY * pinkRings[theI].age;
            placeZ += ringTask->z + ringTask->stepZ * pinkRings[theI].age;
            light = pinkRings[theI].age < 17 ? 8 : 25 - pinkRings[theI].age;
            PlaceScaledBillboard((EffectScratchVector *)ringPlace, pinkRings[theI].age * 64 + 0x800, 0);
            pinkRingBlue = light * 16;
            pinkRingGreen = pinkRingBlue;
            pinkRingRed = pinkRingGreen;
            pinkHeartsPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pinkRingAnimation, battleOrderingTable + 112, 12, pinkHeartsPacketPointer);
        }
    }
}

/* WHAT IT DOES: Draws the pink swirl between the attacker and the targets.
 * HOW: The model lies along the way and is as long as it. It spins around it and gets wider.
 *      The brightness goes up for eight frames and down after frame 37. Ends on frame 45.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00520B53 ff7 DrawPinkSwirl */
void DrawPinkSwirl(void)
{
    int modelMatrix[4];
    int shift[2];
    int curShiftZ[2];
    int unused[4];
    MovingEffectTask *taskNow;
    int screenMatrix[8];

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    pinkSwirlModel = GetDrawingOfSet(0, pinkHeartsSet);
    taskNow->stepX = -taskNow->frame * 128;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)taskNow + 12), (PsxMatrix *)modelMatrix);
    pinkSwirlScaleY = taskNow->valueD;
    pinkSwirlScaleZ = (taskNow->stepD + 256) * 0x1a00 >> 8;
    pinkSwirlScaleX = pinkSwirlScaleZ;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&pinkSwirlScaleX);
    *(int *)((char *)shift + 2) = taskNow->x;
    *(int *)((char *)shift + 6) = taskNow->y;
    *(int *)((char *)curShiftZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    pinkSwirlFade = pinkSwirlLight * 16;
    pinkHeartsPacketPointer = DrawEffectModel((ModelDrawRequest *)&pinkSwirlModel, battleOrderingTable + 112, 12, pinkHeartsPacketPointer);
    if (battlePaused) {
    } else {
        taskNow->stepD += 10;
        if (taskNow->frame < 8) {
            pinkSwirlLight++;
        }
        if (taskNow->frame > 37) {
            pinkSwirlLight--;
        }
        taskNow->frame++;
        if (taskNow->frame == 45) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light on a target and throws up the hearts there.
 * HOW: The light faces the camera, grows and fades by 100 a frame. For 20 frames each frame
 *      throws one heart or one ball up from the ground in a random direction. The matrix is set
 *      up by hand: its turn is cleared to the size on the diagonal. Ends on frame 40.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00520CEC ff7 DrawPinkTargetLight */
void DrawPinkTargetLight(void)
{
    int curDepthFlag;
    int turnMatrix[9];
    s16 matrix;
    s16 matrixRowLocal[2];
    s16 ownMiddleScale;
    s16 lastRow;
    s16 lastScale[8];
    PinkParticleStart *particle;
    s16 i;
    int notUsed;
    EffectTask *ownTask;
    int spare;
    s16 angle;

    ownTask = &effectTasks[currentEffectTask];
    pinkTargetLightModel = GetDrawingOfSet(1, pinkHeartsSet);
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&lastRow + i * 2) = 0;
        matrixRowLocal[i + 1] = 0;
        *(s16 *)((char *)&matrix + i * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)ownTask + 4), (EffectScratchWork *)((char *)lastScale + 2), &curDepthFlag);
    lastScale[0] = ownTask->frame * 240 + 0x800;
    ownMiddleScale = lastScale[0];
    matrix = ownMiddleScale;
    PsxRotMatrixYXZ((EffectScratchVector *)pinkTargetLightAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    PsxSetFarColour(0, 0, 0);
    pinkTargetLightFade = ownTask->frame * 100;
    pinkHeartsPacketPointer = DrawEffectModel((ModelDrawRequest *)&pinkTargetLightModel, battleOrderingTable + 112, 12, pinkHeartsPacketPointer);
    if (battlePaused) {
    } else {
        if (ownTask->frame < 20) {
            particle = (PinkParticleStart *)(TakePinkParticle() * 32 + (int)pinkParticles);
            particle->x = ownTask->x;
            particle->y = -rand() % 100;
            particle->z = ownTask->z;
            angle = rand() % 0x1000;
            particle->stepX = PsxSin(angle) * 60 >> 12;
            particle->stepZ = PsxCos(angle) * 60 >> 12;
            particle->stepY = -150 - rand() % 50;
            particle->kind = rand() % 2;
        }
        ownTask->frame++;
        if (ownTask->frame == 40) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Frees the 150 hearts and balls and starts the task that draws them.
 * HOW: Sets state and age of each to 0.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x00520F3D ff7 StartPinkParticles */
void StartPinkParticles(void)
{
    s16 i;
    PinkParticleHead *particle;

    particle = (PinkParticleHead *)pinkParticles;
    for (i = 0; i < 150; i++) {
        particle->age = 0;
        particle->state = 0;
        particle += 8;
    }
    StartEffectTask((int)RunPinkParticles);
}

/* WHAT IT DOES: Runs the hearts and balls in flight.
 * HOW: Goes through all 150, lets each used one be drawn and moved, and frees the ones that are
 *      finished. The task ends when the end mark is set, even if some still fly.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00520F97 ff7 RunPinkParticles */
void RunPinkParticles(void)
{
    PinkParticleHead *heart;
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    heart = (PinkParticleHead *)pinkParticles;
    for (pinkParticleNumber = 0; pinkParticleNumber < 150; pinkParticleNumber++) {
        if (heart->state == 1) {
            DrawPinkParticle();
            if (heart->state == -1) {
                heart->age = 0;
                heart->state = 0;
            }
        }
        heart += 8;
    }
    if (pinkHeartsDone == 1) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Draws and moves one heart or ball.
 * HOW: The kind picks the sprite and the size: the heart is twice as large as the ball. It is
 *      pulled down by 10 a frame, fades in the last eight of its 30 frames and then marks
 *      itself as finished.
 * Entry: none; reads the number of the running heart or ball.
 * Exit: the heart or ball is moved. */
/* @implements 0x00521031 ff7 DrawPinkParticle */
void DrawPinkParticle(void)
{
    int firstSprite;
    int heartSprite;
    PinkParticle *particle;

    particle = (PinkParticle *)(pinkParticleNumber * 32 + (int)pinkParticles);
    firstSprite = 3;
    heartSprite = 4;
    PlaceScaledBillboard((EffectScratchVector *)((int)particle + 4), particle->kind * 0x800 + 0x800, 0);
    pinkParticleAnimation = GetSecondOfSet(*(int *)((char *)&firstSprite + particle->kind * 4), pinkHeartsSet);
    pinkParticleTexture = GetSpriteOfSet(*(int *)((char *)&firstSprite + particle->kind * 4), pinkHeartsSet);
    pinkParticleBlue = (particle->age < 22 ? 8 : 30 - particle->age) * 16;
    pinkParticleGreen = pinkParticleBlue;
    pinkParticleRed = pinkParticleGreen;
    pinkHeartsPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pinkParticleAnimation, battleOrderingTable + 112, 12, pinkHeartsPacketPointer);
    if (battlePaused) {
    } else {
        particle->x += particle->stepX;
        particle->y += particle->stepY;
        particle->z += particle->stepZ;
        particle->stepY += 10;
        particle->age++;
        if (particle->age == 30) {
            particle->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Finds a free heart or ball and takes it.
 * HOW: Looks through the 150 from the start and marks the first free one as used. When all are
 *      in use it plays sound 6 and gives the first one, so that one is overwritten.
 * Entry: none.
 * Exit: the number of the heart or ball. */
/* @implements 0x005211AE ff7 TakePinkParticle */
s16 TakePinkParticle(void)
{
    s16 i;
    s16 *particleState;

    particleState = (s16 *)pinkParticles;
    for (i = 0; i < 150; i++) {
        if (!*particleState) {
            *particleState = 1;
            return i;
        }
        particleState += 16;
    }
    i = 0;
    PlayBattleSoundAtActor(6, -1, 64);
    return 0;
}
