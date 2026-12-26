#include "game.h"

/* WHAT IT DOES: Loads the drawings of the confusion spell and Chocobuckle, unless they are
 *      loaded already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/chyobo and asks for 2 drawings; confusionDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; confusionDrawings holds the set. */
/* @implements 0x0055FD40 ff7 LoadConfusionDrawings */
void LoadConfusionDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !confusionDrawings) {
        fileCount = 2;
        theFileList = confusionFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/chyobo", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&confusionDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the confusion spell on the targets.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: 0. */
/* @implements 0x0055FDD0 ff7 StartConfusionEffect */
int StartConfusionEffect(int targets, int attacker)
{
    LoadConfusionDrawings();
    BeginConfusionEffect(targets, attacker, 0);
    return 0;
}

/* WHAT IT DOES: Starts the effect of the enemy skill Chocobuckle.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: 0. */
/* @implements 0x0055FDEE ff7 StartChocobuckleEffect */
int StartChocobuckleEffect(int targets, int attacker)
{
    LoadConfusionDrawings();
    BeginConfusionEffect(targets, attacker, 1);
    return 0;
}

/* WHAT IT DOES: Starts the first task of the confusion spell or of Chocobuckle and notes the
 *      actors.
 * HOW: The first task changes the packet buffer each frame.
 * Entry: the mask of the targets, the actor that acts, and not 0 for Chocobuckle.
 * Exit: nothing. */
/* @implements 0x0055FE0C ff7 BeginConfusionEffect */
void BeginConfusionEffect(int targets, int attacker, int isChocobuckle)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    if (isChocobuckle) {
        StartEffectTask((int)SetUpChocobuckle);
    } else {
        StartEffectTask((int)SetUpConfusion);
    }
    confusionTargets = targets;
    confusionAttacker = attacker;
}

/* WHAT IT DOES: Sets up the confusion spell: the creature above the targets and the pictures
 *      that turn or scatter there.
 * HOW: Ends itself at once. With one target the creature comes to its head and the pictures
 *      form a ring; with several it comes to the middle of them and the pictures scatter. The
 *      creature begins 672 higher and looks the other way from the actor that casts.
 * Entry: confusionTargets and confusionAttacker.
 * Exit: nothing; the tasks are started. */
/* @implements 0x0055FE62 ff7 SetUpConfusion */
void SetUpConfusion(void)
{
    MovingEffectTask *curCreatureTask;
    ShownEffectTask *pictureTask;
    int firstTarget;
    int count;
    int slot;
    int pictureRadius;
    s16 headPlace[4];

    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (confusionTargets & 1 << slot) {
            count++;
            if (count == 1) {
                firstTarget = slot;
            }
        }
    }
    curCreatureTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curCreatureTask->state = 0xffff;
    curCreatureTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunConfusionCreature)];
    if (count == 1) {
        GetActorBonePosition(firstTarget, battleActorStates[firstTarget].centerPart, (PointWork *)((int)curCreatureTask + 4));
        GetActorBonePosition(firstTarget, battleActorStates[firstTarget].attachPart10, (PointWork *)headPlace);
        curCreatureTask->y = headPlace[1] - 448;
        pictureRadius = 0x460;
        pictureTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)StartConfusionRing)];
        *(Block8 *)((char *)pictureTask + 4) = *(Block8 *)((char *)curCreatureTask + 4);
        pictureTask->stepZ = pictureRadius;
    } else {
        GetTargetsCentre(confusionTargets, (PointWork *)((int)curCreatureTask + 4));
        curCreatureTask->y = 0xf9e0;
        pictureRadius = 0xa80;
        pictureTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ScatterConfusionPictures)];
        *(Block8 *)((char *)pictureTask + 4) = *(Block8 *)((char *)curCreatureTask + 4);
        pictureTask->stepZ = pictureRadius;
    }
    curCreatureTask->y -= 672;
    curCreatureTask->stepX = battleActorStates[confusionAttacker].turnY + 0x800 & 0xfff;
    curCreatureTask->stepC = 42;
}

/* WHAT IT DOES: Shows the creature of the confusion spell, lowers and lifts it, and shows the
 *      hits.
 * HOW: Message 1 shows the creature at frame 1 with its sound, message 2 lets it fade at frame
 *      42. It comes down by 42 a frame for 16 frames and goes up again from frame 42. The hits
 *      are shown at frame 54 and the task ends at 60. It does not stop while the battle is
 *      paused.
 * Entry: the running task.
 * Exit: nothing; summonActorY is changed. */
/* @implements 0x0056002E ff7 RunConfusionCreature */
void RunConfusionCreature(void)
{
    MovingEffectTask *task;
    int slot;
    ImpactRecord *note;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame == 1) {
        note = NewEffectMessage(1);
        *(Block8 *)((char *)note + 4) = *(Block8 *)((char *)task + 4);
        note->angle = task->stepX;
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 415);
    } else if (task->frame == 42) {
        NewEffectMessage(2);
    }
    if (task->frame >= 1 && task->frame < 17) {
        summonActorY += task->stepC;
    }
    if (task->frame >= 42 && task->frame < 58) {
        summonActorY -= task->stepC;
    }
    if (task->frame == 54) {
        for (slot = 0; slot < 10; slot++) {
            if (confusionTargets & 1 << slot) {
                ShowTargetHit(slot);
            }
        }
    }
    if (task->frame >= 60) {
        task->state = 0xffff;
    }
    task->frame++;
}

/* WHAT IT DOES: Starts the ring of eight pictures that turns around a confused target.
 * HOW: At frame 17 it starts the eight at equal angles and plays the sound. The task ends at
 *      frame 60.
 * Entry: the running task, with the radius of the ring.
 * Exit: nothing. */
/* @implements 0x0056017D ff7 StartConfusionRing */
void StartConfusionRing(void)
{
    ShownEffectTask *running;
    MovingEffectTask *pictureTask;
    int notUsed;
    int pictureSize;
    int number;

    running = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (running->frame == 17) {
        pictureSize = 0xaaa;
        for (number = 0; number < 8; number++) {
            pictureTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawConfusionRingPicture)];
            *(Block8 *)((char *)pictureTask + 4) = *(Block8 *)((char *)running + 4);
            pictureTask->stepX = number * 512;
            pictureTask->stepY = 85;
            pictureTask->stepZ = pictureSize;
            pictureTask->valueC = running->stepZ;
        }
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)running + 4)), 414);
    }
    if (running->frame >= 60) {
        running->state = 0xffff;
    }
    running->frame++;
}

/* WHAT IT DOES: Draws one picture of the ring around a confused target.
 * HOW: The place lies on a level circle around the target and moves on by 85 a frame. The
 *      picture gets bright in 8 frames and dark again from frame 21. The task ends at 29.
 * Entry: the running task, with the angle, the radius and the size.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0056026C ff7 DrawConfusionRingPicture */
void DrawConfusionRingPicture(void)
{
    int matrix[4];
    int shiftXNow[1];
    int placeYZ[2];
    int notUsed;
    MovingEffectTask *effect;
    s16 offset[2];
    s16 thisOffsetZ;
    s16 myTurns[2];
    s16 turnZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    u8 level;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    myTurns[0] = 0;
    myTurns[1] = effect->stepX;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)myTurns, (PsxTurnMatrix *)matrix);
    offset[0] = 0;
    offset[1] = 0;
    thisOffsetZ = effect->valueC;
    PsxApplyMatrix((PsxMatrix *)matrix, (EffectScratchVector *)offset, (PsxVectorResult *)((char *)shiftXNow + 2));
    *(int *)((char *)shiftXNow + 2) += effect->x;
    *(int *)((char *)placeYZ + 2) += effect->y;
    *(int *)((char *)placeYZ + 6) += effect->z;
    scaleZ = effect->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    if (effect->frame < 8) {
        level = effect->frame * 13;
    } else if (effect->frame >= 21) {
        level = 104 - (effect->frame - 21) * 13;
    } else {
        level = 104;
    }
    confusionRingBlue = level;
    confusionRingGreen = confusionRingBlue;
    confusionRingRed = confusionRingGreen;
    confusionRingAnimation = GetSecondOfSet(0, confusionDrawings);
    confusionRingTexture = GetSpriteOfSet(0, confusionDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&confusionRingAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 29) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepX += effect->stepY;
        effect->frame++;
    }
}

/* WHAT IT DOES: Throws the pictures of the confusion spell out over several targets.
 * HOW: Frames 17 to 20 each start 18 pictures. Each gets a random level direction and a speed
 *      that takes it just outside the radius in 16 frames; it faces its way and jumps up first.
 *      Frame 17 plays the sound; the task ends at 60.
 * Entry: the running task, with the radius.
 * Exit: nothing. */
/* @implements 0x00560455 ff7 ScatterConfusionPictures */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ScatterConfusionPictures(void)
{
    ShownEffectTask *running;
    int oneForwardX;
    int frontY;
    int forwardZKept;
    int theForwardW;
    MovingEffectTask *pictureTask;
    int axisX;
    int curAxisY;
    int unusedRoom[2];
    int reach;
    int thePictureSize;
    int i;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;

    oneForwardX = 0;
    frontY = 0;
    forwardZKept = 0x1000;
    memset(&theForwardW, 0, 4);
    running = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (running->frame >= 17 && running->frame <= 20) {
        thePictureSize = 0xaaa;
        for (i = 0; i < 18; i++) {
            pictureTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawConfusionScatterPicture)];
            *(Block8 *)((char *)pictureTask + 4) = *(Block8 *)((char *)running + 4);
            directionX = rand() % 0x1000 - 0x800;
            directionY = 0;
            myDirectionZ = rand() % 0x1000 - 0x800;
            PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            pictureTask->valueC = AngleBetweenVectors((ScaleWork *)&oneForwardX, (ScaleWork *)&directionX, (EffectScratchWork *)&axisX);
            if (curAxisY < 0) {
                pictureTask->valueC = -pictureTask->valueC;
            }
            pictureTask->stepC = 0;
            reach = running->stepZ + rand() % 448;
            pictureTask->stepX = pictureTask->x + (reach * directionX >> 12);
            pictureTask->stepY = 0;
            pictureTask->stepZ = pictureTask->z + (reach * myDirectionZ >> 12);
            pictureTask->stepX = (pictureTask->stepX - pictureTask->x) / 16;
            pictureTask->stepY = -(rand() % 60 + 250);
            pictureTask->stepZ = (pictureTask->stepZ - pictureTask->z) / 16;
            pictureTask->valueD = thePictureSize;
            pictureTask->target = -pictureTask->y / 24;
        }
    }
    if (running->frame == 17) {
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)running + 4)), 414);
    }
    if (running->frame >= 60) {
        running->state = 0xffff;
    }
    running->frame++;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws one scattered picture of the confusion spell and lets it bounce on the
 *      ground.
 * HOW: The picture gets bright in 6 frames and dark from frame 21; the task ends at 29. Its
 *      fall gets faster, and the change of its speed dies down by a sixteenth each frame. On
 *      the ground it jumps up again with a random speed and begins to turn.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x005606B1 ff7 DrawConfusionScatterPicture */
void DrawConfusionScatterPicture(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int unused[2];
    MovingEffectTask *oneEffect;
    s16 myTurns[2];
    s16 turnZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    u8 level;

    oneEffect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    myTurns[0] = 0;
    myTurns[1] = oneEffect->valueC;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)myTurns, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = oneEffect->x;
    *(int *)((char *)placeXY + 6) = oneEffect->y;
    *(int *)((char *)placeZ + 2) = oneEffect->z;
    scaleZ = oneEffect->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    if (oneEffect->frame < 6) {
        level = oneEffect->frame * 17;
    } else if (oneEffect->frame >= 21) {
        level = 104 - (oneEffect->frame - 21) * 13;
    } else {
        level = 104;
    }
    confusionScatterBlue = level;
    confusionScatterGreen = confusionScatterBlue;
    confusionScatterRed = confusionScatterGreen;
    confusionScatterAnimation = GetSecondOfSet(0, confusionDrawings);
    confusionScatterTexture = GetSpriteOfSet(0, confusionDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&confusionScatterAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (oneEffect->frame >= 29) {
        oneEffect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        oneEffect->x += oneEffect->stepX;
        oneEffect->y += oneEffect->stepY;
        oneEffect->z += oneEffect->stepZ;
        oneEffect->stepY += oneEffect->target;
        oneEffect->target -= oneEffect->target >> 4;
        oneEffect->valueC += oneEffect->stepC;
        if (oneEffect->y >= 0) {
            oneEffect->stepY = -(rand() % 80 + 250);
            oneEffect->target = oneEffect->target + rand() % 50;
            oneEffect->stepC = rand() % 48 + 16;
            if (oneEffect->valueC < 0) {
                oneEffect->stepC = -oneEffect->stepC;
            }
        }
        oneEffect->frame++;
    }
}

/* WHAT IT DOES: Sets up Chocobuckle: the creature above the actor that uses the skill, and its
 *      way to the target.
 * HOW: Ends itself at once and takes the first target. The goal is the target's head, held at
 *      least 100 above the ground. The creature goes straight at it, or the way the actor looks
 *      when the actor is its own target. The front of the actor is worked out for later in its
 *      table itself, so it is turned again each time the effect is shown.
 * Entry: confusionTargets and confusionAttacker.
 * Exit: nothing; the running task is started. */
/* @implements 0x0056094B ff7 SetUpChocobuckle */
void SetUpChocobuckle(void)
{
    ShownEffectTask *creature;
    int matrix[8];
    s16 *theThisTask;
    int spare;
    int count;
    int slot;
    int unused;
    s16 theAngles[2];
    s16 rotationZ;
    s16 headPlace[4];

    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (confusionTargets & 1 << slot) {
            count++;
            if (count == 1) {
                chocobuckleTarget = slot;
            }
        }
    }
    theThisTask = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *theThisTask = 0xffff;
    creature = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunChocobuckle)];
    GetActorBonePosition(confusionAttacker, battleActorStates[confusionAttacker].centerPart, (PointWork *)((int)creature + 4));
    GetActorBonePosition(confusionAttacker, battleActorStates[confusionAttacker].attachPart10, (PointWork *)headPlace);
    creature->y = headPlace[1] - 448;
    creature->y -= 672;
    creature->valueC = battleActorStates[confusionAttacker].turnY;
    creature->valueD = 0x460;
    creature->stepD = 42;
    creature->valueE = 0;
    creature->valueF = 99;
    GetActorBonePosition(chocobuckleTarget, battleActorStates[chocobuckleTarget].attachPart10, (PointWork *)&chocobuckleGoalX);
    if (chocobuckleGoalY >= 0) {
        chocobuckleGoalY = 0xff9c;
    }
    if (confusionAttacker != chocobuckleTarget) {
        chocobuckleWayX = chocobuckleGoalX - creature->x;
        chocobuckleWayY = 0;
        chocobuckleWayZ = chocobuckleGoalZ - creature->z;
        PsxVectorNormal((EffectScratchWork *)&chocobuckleWayX, (EffectScratchWork *)&chocobuckleWayX);
    } else {
        theAngles[0] = 0;
        theAngles[1] = creature->valueC;
        rotationZ = 0;
        PsxRotMatrix((EffectScratchVector *)theAngles, (PsxTurnMatrix *)matrix);
        PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)chocobuckleForward, (EffectScratchWork *)&chocobuckleWayX);
    }
    chocobuckleHopSpeed = 90;
    theAngles[0] = 0;
    theAngles[1] = creature->valueC;
    rotationZ = 0;
    PsxRotMatrix((EffectScratchVector *)theAngles, (PsxTurnMatrix *)matrix);
    PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)&chocobuckleFrontX, (EffectScratchWork *)&chocobuckleFrontX);
}

/* WHAT IT DOES: Runs Chocobuckle: the creature comes down, hops to the target, leaps on it and
 *      bounces off.
 * HOW: Works in steps: show the creature, let it sink for 17 frames, hop until the target is
 *      near enough for one leap, leap, bounce away with a random spin, end. Each hop is faster
 *      than the one before. How far a hop goes is found by CountChocobuckleFall. When the leap
 *      comes down, the hit is shown four frames later. To choose the side of the spin the code
 *      adds the two y parts instead of multiplying them. Dust rises at every landing, and
 *      pictures burst at the hit.
 * Entry: the running task.
 * Exit: nothing; the place and the turns of the creature are set. */
/* @implements 0x00560BA2 ff7 RunChocobuckle */
void RunChocobuckle(void)
{
    MovingEffectTask *task;
    int unusedStore[8];
    ShownEffectTask *puffTask;
    int thisReach;
    int spare;
    int curLeapSpeed;
    int amount;
    int unused[2];
    int toTargetX;
    int curToTargetY;
    int toTargetZ;
    int thisToTargetW;
    ImpactRecord *note;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    switch (task->target) {
    case 0:
        note = NewEffectMessage(1);
        *(Block8 *)((char *)note + 4) = *(Block8 *)((char *)task + 4);
        note->angle = task->valueC;
        task->target = 1;
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 417);
        break;
    case 1:
        task->y += task->stepD;
        if (task->frame >= 17) {
            task->stepX = chocobuckleHopSpeed * chocobuckleWayX >> 12;
            task->stepY = 0xfed4;
            task->stepZ = chocobuckleHopSpeed * chocobuckleWayZ >> 12;
            task->valueB = 68;
            chocobuckleHopSpeed += 20;
            task->target = 2;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 415);
        }
        break;
    case 2:
        if (task->y < 0) {
            task->x += task->stepX;
            task->y += task->stepY;
            task->z += task->stepZ;
            task->stepY += task->valueB;
            task->valueB -= task->valueB >> 4;
            if (task->y > 0) {
                task->y = 0;
            }
        } else {
            if (chocobuckleTarget == confusionAttacker) {
                GetActorBonePosition(chocobuckleTarget, battleActorStates[chocobuckleTarget].attachPart10, (PointWork *)&chocobuckleGoalX);
            }
            thisReach = CountChocobuckleFall(0, -380, 96, 0);
            thisReach *= chocobuckleHopSpeed * 2;
            thisReach *= thisReach;
            toTargetX = chocobuckleGoalX - task->x;
            curToTargetY = 0;
            toTargetZ = chocobuckleGoalZ - task->z;
            amount = PsxVectorNormal((EffectScratchWork *)&toTargetX, (EffectScratchWork *)&toTargetX);
            chocobuckleWayX = toTargetX;
            chocobuckleWayY = curToTargetY;
            chocobuckleWayZ = toTargetZ;
            chocobuckleWayW = thisToTargetW;
            if (amount > thisReach) {
                task->stepX = chocobuckleHopSpeed * toTargetX >> 12;
                task->stepY = 0xfe84;
                task->stepZ = chocobuckleHopSpeed * toTargetZ >> 12;
                task->valueB = 96;
                task->y += task->stepY;
                task->stepY += task->valueB;
                chocobuckleHopSpeed += 20;
                PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 153);
            } else {
                thisReach = CountChocobuckleFall(0, -0x708, 220, chocobuckleGoalY);
                if (!thisReach) {
                    thisReach = 1;
                }
                curLeapSpeed = PsxSquareRoot0(amount) / thisReach;
                if (curLeapSpeed <= 0) {
                    amount = 2;
                }
                task->stepX = curLeapSpeed * toTargetX >> 12;
                task->stepY = 0xf8f8;
                task->stepZ = curLeapSpeed * toTargetZ >> 12;
                task->valueB = 220;
                task->y += task->stepY;
                task->stepY += task->valueB;
                task->target = 3;
                PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 425);
            }
        }
        break;
    case 3:
        if (task->y < chocobuckleGoalY || task->stepY < 0) {
            task->x += task->stepX;
            task->y += task->stepY;
            task->z += task->stepZ;
            task->stepY += task->valueB;
            task->valueB -= task->valueB >> 4;
            if (task->y > chocobuckleGoalY) {
                task->y = chocobuckleGoalY;
            }
        } else {
            chocobuckleSpinX = rand() % 66 + 132;
            amount = chocobuckleWayX * chocobuckleFrontX + (chocobuckleWayY + chocobuckleFrontY) + chocobuckleWayZ * chocobuckleFrontZ;
            if (amount < 0) {
                chocobuckleSpinX = -chocobuckleSpinX;
            }
            chocobuckleSpinZ = (rand() % 24 + 48) * (rand() % 2 - 1);
            amount = rand() % 80 + 160;
            task->stepX = amount * chocobuckleWayX >> 12;
            task->stepY = -(rand() % 120 + 400);
            task->stepZ = amount * chocobuckleWayZ >> 12;
            task->valueB = rand() % 40 + 70;
            task->y += task->stepY;
            task->stepY += task->valueB;
            task->target = 4;
            task->otherActor = 0;
        }
        break;
    case 4:
        if (task->otherActor < 20) {
            task->x += task->stepX;
            task->y += task->stepY;
            task->z += task->stepZ;
            task->stepY += task->valueB;
            task->valueB -= task->valueB >> 4;
            if (task->y > -160) {
                task->y = 0xff60;
            }
        } else {
            task->target = 5;
        }
        if (task->otherActor == 4) {
            NewEffectMessage(2);
            ShowTargetHit(chocobuckleTarget);
        }
        if (task->y >= -160) {
            task->stepY = -(rand() % 50 + 250);
            task->valueB = rand() % 30 + 50;
            task->y += task->stepY;
            task->stepY += task->valueB;
        }
        task->otherActor++;
        break;
    case 5:
        task->target = 6;
        task->state = 0xffff;
    }
    *(Block8 *)&summonActorX = *(Block8 *)((char *)task + 4);
    if (task->otherActor < 20) {
        summonActorTurnX += chocobuckleSpinX;
        effectCreatureTurnZ += chocobuckleSpinZ;
    }
    if (task->y >= 0) {
        puffTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)StartChocobuckleDust)];
        *(Block8 *)((char *)puffTask + 4) = *(Block8 *)((char *)task + 4);
        puffTask->stepZ = task->valueD;
        puffTask->valueB = 0x1555;
    }
    if (!task->otherActor) {
        puffTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)StartChocobuckleBurst)];
        *(Block8 *)((char *)puffTask + 4) = *(Block8 *)((char *)task + 4);
        puffTask->stepZ = task->valueD;
        puffTask->valueB = 0xaaa;
    }
    task->frame++;
}

/* WHAT IT DOES: Throws up dust where the creature of Chocobuckle lands.
 * HOW: Waits one frame, then starts up to 22 clouds in random level directions, as long as
 *      fewer than 96 tasks run.
 * Entry: the running task, with the place, the spread and the size.
 * Exit: nothing. */
/* @implements 0x0056140A ff7 StartChocobuckleDust */
void StartChocobuckleDust(void)
{
    ShownEffectTask *running;
    MovingEffectTask *cloudNow;
    int sizeFactor;
    int baseSizeHere;
    int i;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;

    running = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (running->frame < 1) {
        running->frame++;
    } else {
        baseSizeHere = running->valueB;
        for (i = 0; i < 22; i++) {
            if (effectTaskCount > 95) {
                break;
            }
            cloudNow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawChocobuckleDust)];
            *(Block8 *)((char *)cloudNow + 4) = *(Block8 *)((char *)running + 4);
            cloudNow->y -= 60;
            directionX = rand() % 0x1000 - 0x800;
            directionY = 0;
            myDirectionZ = rand() % 0x1000 - 0x800;
            PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            sizeFactor = running->stepZ + rand() % 448;
            cloudNow->stepX = (sizeFactor * directionX >> 12) / 12;
            cloudNow->stepY = 0;
            cloudNow->stepZ = (sizeFactor * myDirectionZ >> 12) / 12;
            sizeFactor = rand() % 0x800 + 0xa00;
            cloudNow->valueD = baseSizeHere * sizeFactor >> 12;
        }
        running->state = 0xffff;
        running->frame++;
    }
}

/* WHAT IT DOES: Draws one cloud of dust of Chocobuckle.
 * HOW: Plays the frames of the animation while the cloud drifts along the ground. The task ends
 *      at frame 11.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x005615AE ff7 DrawChocobuckleDust */
void DrawChocobuckleDust(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    chocobuckleDustFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, -(task->valueD >> 3));
    chocobuckleDustAnimation = GetSecondOfSet(1, confusionDrawings);
    chocobuckleDustTexture = GetSpriteOfSet(1, confusionDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&chocobuckleDustAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->z += task->stepZ;
        task->frame++;
    }
}

/* WHAT IT DOES: Throws pictures out from the place where the creature of Chocobuckle hits its
 *      target.
 * HOW: Waits one frame, then starts up to 24 pictures in random directions, as long as fewer
 *      than 96 tasks run. Each gets a random size, speed upwards and fall, and a number from 0
 *      to 3 for its twinkling.
 * Entry: the running task, with the place, the spread and the size.
 * Exit: nothing. */
/* @implements 0x005616A7 ff7 StartChocobuckleBurst */
void StartChocobuckleBurst(void)
{
    ShownEffectTask *running;
    MovingEffectTask *pictureTask;
    int sizeFactor;
    int baseSizeHere;
    int i;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;

    running = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (running->frame < 1) {
        running->frame++;
    } else {
        baseSizeHere = running->valueB;
        for (i = 0; i < 24; i++) {
            if (effectTaskCount > 95) {
                break;
            }
            pictureTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawChocobuckleBurst)];
            *(Block8 *)((char *)pictureTask + 4) = *(Block8 *)((char *)running + 4);
            directionX = rand() % 0x1000 - 0x800;
            directionY = 0;
            myDirectionZ = rand() % 0x1000 - 0x800;
            PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            sizeFactor = running->stepZ + rand() % 672 + 224;
            pictureTask->stepX = (sizeFactor * directionX >> 12) / 10;
            pictureTask->stepY = -(rand() % 380 + 60);
            pictureTask->stepZ = (sizeFactor * myDirectionZ >> 12) / 10;
            sizeFactor = rand() % 0xc00 + 0xa00;
            pictureTask->valueD = baseSizeHere * sizeFactor >> 12;
            pictureTask->stepD = rand() % 4;
            pictureTask->target = rand() % 72 + 28;
        }
        running->state = 0xffff;
        running->frame++;
    }
}

/* WHAT IT DOES: Draws one picture that is thrown out by the hit of Chocobuckle.
 * HOW: The picture gets bright in 6 frames and dark from frame 12, and has double brightness in
 *      every fourth frame. It falls and bounces on the ground. The task ends at frame 20.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00561878 ff7 DrawChocobuckleBurst */
void DrawChocobuckleBurst(void)
{
    MovingEffectTask *task;
    u8 brightness;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, -(task->valueD >> 3));
    if (task->frame < 6) {
        brightness = task->frame * 17;
    } else if (task->frame >= 12) {
        brightness = 104 - (task->frame - 12) * 13;
    } else {
        brightness = 104;
    }
    if (task->frame % 4 == task->stepD) {
        brightness <<= 1;
    }
    chocobuckleBurstBlue = brightness;
    chocobuckleBurstGreen = chocobuckleBurstBlue;
    chocobuckleBurstRed = chocobuckleBurstGreen;
    chocobuckleBurstAnimation = GetSecondOfSet(0, confusionDrawings);
    chocobuckleBurstTexture = GetSpriteOfSet(0, confusionDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&chocobuckleBurstAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 20) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepY += task->target;
        task->target -= task->target >> 4;
        task->valueC += task->stepC;
        if (task->y >= 0) {
            task->stepY = -(rand() % 300 + 40);
            task->target = task->target + rand() % 50;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Works out how many frames a leap of Chocobuckle's creature takes.
 * HOW: Runs the leap step by step until the height reaches the goal while falling. The change
 *      of the speed dies down by a sixteenth each step. Stops after 99 steps.
 * Entry: the height at the start, the speed, its change per frame, and the height of the goal.
 *        Up is negative.
 * Exit: the number of steps. */
/* @implements 0x00561A8F ff7 CountChocobuckleFall */
int CountChocobuckleFall(int height, int speed, int speedStep, int goalHeight)
{
    int frames;

    height += speed;
    speed += speedStep;
    for (frames = 0; frames < 99; frames++) {
        height += speed;
        speed += speedStep;
        speedStep -= speedStep >> 4;
        if (height >= goalHeight && speed > 0) {
            break;
        }
    }
    return frames;
}
