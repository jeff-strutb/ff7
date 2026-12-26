#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of Earth Rave, one of the limit breaks of Red
 *      XIII.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 11 entries from the folder `limit3/e_r` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004C67D0 ff7 LoadEarthRaveDrawings */
void LoadEarthRaveDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !earthRaveDrawings) {
        fileCount = 11;
        theFileList = earthRaveFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("limit3/e_r", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&earthRaveDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Earth Rave; it stands in the table of limit break effects.
 * HOW: Loads the drawings and starts the effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004C6860 ff7 StartEarthRaveAction */
int StartEarthRaveAction(int targets, int attacker)
{
    LoadEarthRaveDrawings();
    StartEarthRave(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Earth Rave.
 * HOW: Starts the task that swaps the packet buffers and the one that sets the effect up, and
 *      notes the targets and the attacker.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the tasks run. */
/* @implements 0x004C687C ff7 StartEarthRave */
void StartEarthRave(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpEarthRaveTask);
    earthRaveTargets = targets;
    earthRaveAttacker = attacker;
}

/* WHAT IT DOES: Starts the directing task of Earth Rave with its three counts at 0.
 * HOW: Runs once.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the directing task runs and this one ends. */
/* @implements 0x004C68BD ff7 SetUpEarthRaveTask */
void SetUpEarthRaveTask(void)
{
    ShownEffectTask *task;
    int unused;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectEarthRaveTask)];
    task->valueC = 0;
    task->stepC = 0;
    task->stepD = 0;
}

/* WHAT IT DOES: Directs Earth Rave: the attacker goes from target to target and strikes five
 *      times, while the screen has a red light.
 * HOW: Five tables of frame numbers say when he goes to the next target, when a blow lands,
 *      when his feet raise dust and when which sound plays. To the first target he walks: from
 *      frame 15 on by 50 a frame for six frames, then the rest in three steps. To the others he
 *      is put at once. Each blow shows its hit with its number and starts a burst. From frame
 *      114 he goes back in eight steps, and the task ends at frame 135.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C6918 ff7 DirectEarthRaveTask */
void DirectEarthRaveTask(void)
{
    ShownEffectTask *thisTask;
    ShownEffectTask *newTask;
    int towardX;
    int directionY;
    int wayZ;
    int unused;
    ImpactRecord *messageRef;
    u8 light;

    thisTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (thisTask->frame < 1) {
        light = 0;
    } else if (thisTask->frame < 17) {
        light = thisTask->frame * 3;
    } else if (thisTask->frame >= 119) {
        light = 48 - (thisTask->frame - 119) * 3;
    } else {
        light = 48;
    }
    battlePacketPointer = AddScreenColour(light, 0, 0);
    if (battlePaused) {
    } else {
        if (!thisTask->frame) {
            *(Block8 *)&earthRaveHomeX = *(Block8 *)((char *)battleActorStates + earthRaveAttacker * 6892 + 358);
            *(int *)&earthRavePlaceX = earthRaveHomeX;
            *(int *)&earthRavePlaceZ = earthRaveHomeZ;
            *(Block8 *)earthRaveHomeTurn = *(Block8 *)((char *)battleActorStates + earthRaveAttacker * 6892 + 350);
            thisTask->valueD = PlaceEarthRaveFirstBlow(thisTask->stepD);
            battleActorStates[earthRaveAttacker].turnY = earthRaveGoalTurn;
        } else if (thisTask->frame >= 15 && thisTask->frame < 21) {
            if (thisTask->frame == 15) {
                towardX = earthRaveGoalX - earthRavePlaceX;
                directionY = 0;
                wayZ = earthRaveGoalZ - earthRavePlaceZ;
                PsxVectorNormal((EffectScratchWork *)&towardX, (EffectScratchWork *)&towardX);
                earthRaveStepX = towardX * 50 >> 12;
                earthRaveStepZ = wayZ * 50 >> 12;
            }
            earthRavePlaceX += earthRaveStepX;
            earthRavePlaceZ += earthRaveStepZ;
        } else if (thisTask->frame >= 21 && thisTask->frame < 24) {
            if (thisTask->frame == 21) {
                earthRaveStepX = (earthRaveGoalX - earthRavePlaceX) / 3;
                earthRaveStepZ = (earthRaveGoalZ - earthRavePlaceZ) / 3;
            }
            earthRavePlaceX += earthRaveStepX;
            earthRavePlaceZ += earthRaveStepZ;
        } else if (thisTask->frame >= 114 && thisTask->frame < 122) {
            if (thisTask->frame == 114) {
                earthRaveStepX = (*(s16 *)&earthRaveHomeX - earthRavePlaceX) / 8;
                earthRaveStepZ = (*(s16 *)&earthRaveHomeZ - earthRavePlaceZ) / 8;
            }
            earthRavePlaceX += earthRaveStepX;
            earthRavePlaceZ += earthRaveStepZ;
        } else if (thisTask->frame >= 122 && thisTask->frame < 126) {
            *(int *)&earthRavePlaceX = earthRaveHomeX;
            *(int *)&earthRavePlaceZ = earthRaveHomeZ;
        }
        if (thisTask->frame == earthRaveMoveFrames[thisTask->stepD] && thisTask->stepD < 5) {
            thisTask->valueD = PlaceEarthRaveAttacker(thisTask->stepD);
            earthRavePlaceX = earthRaveGoalX;
            earthRavePlaceZ = earthRaveGoalZ;
            battleActorStates[earthRaveAttacker].turnY = earthRaveGoalTurn;
        }
        if (thisTask->frame == earthRaveBlowFrames[thisTask->stepD] && thisTask->stepD < 5) {
            messageRef = NewEffectMessage(10);
            messageRef->target = thisTask->valueD;
            messageRef->angle = thisTask->stepD;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)EarthRaveBurstTask)];
            GetActorBonePosition(earthRaveAttacker, battleActorStates[earthRaveAttacker].attachPart10, (PointWork *)((int)newTask + 4));
            newTask->valueD = thisTask->stepD;
            newTask->stepD = pendingHits[thisTask->stepD].amount;
            thisTask->stepD++;
        }
        if (thisTask->frame == earthRaveStepFrames[thisTask->valueC]) {
            StartFootDust(earthRaveAttacker);
            thisTask->valueC++;
        }
        if (thisTask->frame == earthRaveSoundFrames[thisTask->stepC]) {
            GetActorBonePosition(earthRaveAttacker, battleActorStates[earthRaveAttacker].attachPart10, (PointWork *)((int)thisTask + 4));
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)thisTask + 4)), earthRaveSounds[thisTask->stepC]);
            thisTask->stepC++;
        }
        *(Block8 *)((char *)battleActorStates + earthRaveAttacker * 6892 + 358) = *(Block8 *)&earthRavePlaceX;
        if (thisTask->frame >= 135) {
            *(Block8 *)((char *)battleActorStates + earthRaveAttacker * 6892 + 358) = *(Block8 *)&earthRaveHomeX;
            thisTask->state = 0xffff;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Runs the burst of one blow of Earth Rave; the later blows have more in it.
 * HOW: Every blow throws up drops of lava, the first one smaller and slower ones. From the
 *      third blow on twelve streaks of smoke are added, from the fourth on a whirl of lava,
 *      rocks and a shaking camera, all a little larger with each blow. When the number to be
 *      shown over the target is negative, only the drops come.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C6EB2 ff7 EarthRaveBurstTask */
void EarthRaveBurstTask(void)
{
    TargetSequenceTask *child;
    ShownEffectTask *task;
    MovingEffectTask *thisPart;
    ShownEffectTask *followerPointer;
    int baseSize;
    int part;
    int wholeSize;
    int row;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            thisPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)EarthRaveLavaTask)];
            *(Block8 *)((char *)thisPart + 4) = *(Block8 *)((char *)task + 4);
            thisPart->valueD = task->valueD;
            if (!task->valueD) {
                thisPart->stepD = 0xffff;
            } else {
                thisPart->stepD = task->stepD;
            }
        }
        if (task->stepD < 0) {
            task->state = 0xffff;
        } else {
            if (task->frame == 1 && task->valueD >= 2) {
                for (row = 0; row < 12; row++) {
                    child = (TargetSequenceTask *)&effectTasks[StartEffectTask((int)DrawEarthRaveSmokeTask)];
                    *(Block8 *)((char *)child + 4) = *(Block8 *)((char *)task + 4);
                    child->speed = rand() % 280 + 68;
                    child->routine = rand() % 0x1000 - 0x800;
                    child->directionY = rand() % 0x1000 - 0x800;
                    child->picture = rand() % 0x1000 - 0x800;
                    PsxVectorNormal((EffectScratchWork *)((int)child + 12), (EffectScratchWork *)((int)child + 12));
                    wholeSize = 0x2580;
                    part = rand() % 0x600 + 0xa00;
                    child->size = wholeSize * part >> 12;
                    child->length = child->size;
                }
            }
            if (!task->frame && task->valueD >= 3) {
                thisPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawEarthRaveWhirlTask)];
                *(Block8 *)((char *)thisPart + 4) = *(Block8 *)((char *)task + 4);
                thisPart->y = 0;
                thisPart->stepX = rand() % 0x1000;
                thisPart->stepY = rand() % 220 + 240;
                thisPart->stepZ = ((task->valueD - 2) * 200 + 0x514 << 12) / 1000;
                thisPart->valueB = thisPart->stepZ / 7;
            }
            if (!task->frame && task->valueD >= 3) {
                baseSize = task->valueD * 16 + 200;
                for (row = 0; row < task->valueD + 8; row++) {
                    followerPointer = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEarthRaveRockTask)];
                    followerPointer->x = task->x + rand() % 0x708 + (-900);
                    followerPointer->y = -(rand() % 780 + (task->valueD - 2) * 30 + 70);
                    followerPointer->z = task->z + rand() % 0x708 + (-900);
                    followerPointer->stepY = -(rand() % 98 + (task->valueD - 2) * 10 + 16);
                    followerPointer->valueD = rand() % 0x1000;
                    followerPointer->valueC = followerPointer->valueD;
                    followerPointer->stepC = rand() % 72 + 96;
                    followerPointer->stepD = rand() % 128 + 74;
                    wholeSize = (baseSize << 12) / 600;
                    part = rand() % 0xa00 + 0x500;
                    followerPointer->valueE = wholeSize * part >> 12;
                    followerPointer->valueF = rand() % 4;
                }
            }
            if (task->frame >= 0 && (task->frame <= 2 && task->valueD >= 3)) {
                cameraShakeY = (task->frame + 1 & 1) * 140;
            }
            if (task->frame >= 3) {
                cameraShakeY = 0;
                task->state = 0xffff;
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Runs the drops of lava that a blow of Earth Rave throws up.
 * HOW: Each of the five blows has a hundred places. The first two frames fill twelve free ones
 *      each. A drop flies up, falls faster and faster, shrinks and gets darker; it is gone when
 *      it is below the ground or after sixteen frames. A blow without a positive number throws
 *      smaller and slower drops.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C737B ff7 EarthRaveLavaTask */
void EarthRaveLavaTask(void)
{
    ShownEffectTask *task;
    int thisSpeed;
    int curAngle;
    int baseSize;
    int slot;
    int thisUnused;
    EarthRaveLavaDrop *lavaDrops;
    int ownI;
    int unused;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    lavaDrops = (EarthRaveLavaDrop *)(task->valueD * 0x960 + (int)earthRaveLavaDrops);
    earthRaveLavaAnimation = GetSecondOfSet(1, earthRaveDrawings);
    earthRaveLavaTexture = GetSpriteOfSet(1, earthRaveDrawings);
    for (ownI = 0; ownI < 100; ownI++) {
        if (lavaDrops[ownI].inUse) {
            earthRaveLavaBlue = 128 - lavaDrops[ownI].age * 8;
            earthRaveLavaGreen = earthRaveLavaBlue;
            earthRaveLavaRed = earthRaveLavaGreen;
            PlaceScaledBillboard((EffectScratchVector *)((int)lavaDrops + ownI * 24 + 4), lavaDrops[ownI].size, -(lavaDrops[ownI].size >> 3));
            effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&earthRaveLavaAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
            if (!battlePaused) {
                lavaDrops[ownI].x += lavaDrops[ownI].stepX;
                lavaDrops[ownI].y += lavaDrops[ownI].stepY;
                lavaDrops[ownI].z += lavaDrops[ownI].stepZ;
                lavaDrops[ownI].stepY += lavaDrops[ownI].fallStep;
                lavaDrops[ownI].fallStep += lavaDrops[ownI].fallStep >> 4;
                lavaDrops[ownI].size -= 64;
                if (lavaDrops[ownI].y > 0 || lavaDrops[ownI].age >= 15) {
                    lavaDrops[ownI].inUse = 0;
                }
                lavaDrops[ownI].age++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 20) {
            task->state = 0xffff;
        }
        if (task->frame < 2) {
            baseSize = 0x1800;
            for (ownI = 0; ownI < 12; ownI++) {
                for (slot = 0; slot < 100 && lavaDrops[slot].inUse; slot++) {
                }
                if (slot >= 100) {
                    break;
                }
                lavaDrops[slot].inUse = 1;
                lavaDrops[slot].age = 0;
                lavaDrops[slot].x = task->x + rand() % 200 + (-100);
                lavaDrops[slot].y = task->y + rand() % 200 + (-100);
                lavaDrops[slot].z = task->z + rand() % 200 + (-100);
                if (task->stepD > 0) {
                    curAngle = rand() % 0x1000;
                    thisSpeed = rand() % 190 + 140;
                    lavaDrops[slot].stepX = -(PsxSin(curAngle) * thisSpeed >> 12);
                    lavaDrops[slot].stepY = -(rand() % 270 + 120);
                    lavaDrops[slot].stepZ = PsxCos(curAngle) * thisSpeed >> 12;
                    lavaDrops[slot].fallStep = rand() % 20 + 16;
                    curAngle = rand() % 0x900 + 0x600 - task->frame * 512;
                    lavaDrops[slot].size = baseSize * curAngle >> 12;
                } else {
                    curAngle = rand() % 0x1000;
                    thisSpeed = rand() % 90 + 70;
                    lavaDrops[slot].stepX = -(PsxSin(curAngle) * thisSpeed >> 12);
                    lavaDrops[slot].stepY = -(rand() % 140 + 60);
                    lavaDrops[slot].stepZ = PsxCos(curAngle) * thisSpeed >> 12;
                    lavaDrops[slot].fallStep = rand() % 10 + 8;
                    curAngle = rand() % 0x700 + 0x400 - task->frame * 384;
                    lavaDrops[slot].size = baseSize * curAngle >> 12;
                }
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a streak of smoke that shoots away from a blow.
 * HOW: The picture stands along its direction. It slows down by a sixteenth each frame and gets
 *      longer by the same part, and runs for sixteen frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C7917 ff7 DrawEarthRaveSmokeTask */
void DrawEarthRaveSmokeTask(void)
{
    EffectTask *thisTask;
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    int directionX;
    int directionY;
    int wayZ;
    int curDirectionSpare;
    int angle;
    int turnAxis[4];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept[2];

    thisTask = &effectTasks[currentEffectTask];
    *(Block16 *)&directionX = *(Block16 *)((char *)thisTask + 12);
    angle = AngleBetweenVectors((ScaleWork *)earthRaveSmokeAxis, (ScaleWork *)&directionX, (EffectScratchWork *)turnAxis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)turnAxis);
    *(int *)((char *)shiftXY + 2) = thisTask->x;
    *(int *)((char *)shiftXY + 6) = thisTask->y;
    *(int *)((char *)curMoveZ + 2) = thisTask->z;
    scaleZ = thisTask->target;
    scaleX = scaleZ;
    curScaleY = thisTask->otherActor;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    earthRaveSmokeFrame = thisTask->frame;
    earthRaveSmokeAnimation = GetSecondOfSet(0, earthRaveDrawings);
    earthRaveSmokeTexture = GetSpriteOfSet(0, earthRaveDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&earthRaveSmokeAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (thisTask->frame >= 15) {
        thisTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        thisTask->x += thisTask->valueA * directionX >> 12;
        thisTask->y += thisTask->valueA * directionY >> 12;
        thisTask->z += thisTask->valueA * wayZ >> 12;
        thisTask->valueA -= thisTask->valueA >> 4;
        thisTask->otherActor += thisTask->otherActor >> 4;
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws the whirl of lava on the ground at a blow.
 * HOW: It turns a little slower each frame and shrinks to almost nothing in nine frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C7B18 ff7 DrawEarthRaveWhirlTask */
void DrawEarthRaveWhirlTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    MovingEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = effect->stepX;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(10, earthRaveDrawings);
    request->flags = 40;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 8) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepX += effect->stepY;
        effect->stepY -= effect->stepY >> 5;
        effect->stepZ -= effect->valueB;
        effect->valueB -= effect->valueB >> 4;
        if (effect->stepZ < 0) {
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws a rock that rises from the ground at a blow.
 * HOW: It rises faster and faster and turns about two axes. From frame 10 on it uses the
 *      see-through model of the same rock, which gets darker.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C7CEA ff7 DrawEarthRaveRockTask */
void DrawEarthRaveRockTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    ShownEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = effect->valueC;
    curAngles[1] = 0;
    turnAboutZ = effect->valueD;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->valueE;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(earthRaveRockModels[effect->valueF], earthRaveDrawings);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (effect->frame >= 10) {
        request->flags |= 8;
        request->fade = 128 - (effect->frame - 10) * 21;
        request->model = GetDrawingOfSet(earthRaveFadingRocks[effect->valueF], earthRaveDrawings);
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 16) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->y += effect->stepY;
        effect->stepY += effect->stepY / 7;
        effect->valueC += effect->stepC;
        effect->valueD += effect->stepD;
        effect->frame++;
    }
}

/* WHAT IT DOES: Works out where the attacker stands for the next blow: in front of the target.
 * HOW: The distance is the radius of both bodies at their present size, in the direction the
 *      target looks when at rest; the part along x has the other sign, so the place is only
 *      right when it looks along z. The attacker is to look at it.
 * Entry: the number of the blow.
 * Exit: the target; the place and the turn are kept. */
/* @implements 0x004C7F0F ff7 PlaceEarthRaveAttacker */
int PlaceEarthRaveAttacker(int blow)
{
    int facing;
    int distance;
    int aimed;

    aimed = effectTargetList[blow];
    GetActorBonePosition(aimed, battleActorStates[aimed].centerPart, (PointWork *)&earthRaveGoalX);
    distance = (battleActorStates[earthRaveAttacker].bodyRadius * battleActorStates[earthRaveAttacker].scale >> 12) + (battleActorStates[aimed].bodyRadius * battleActorStates[aimed].scale >> 12);
    facing = battleActorStates[aimed].homeFacing;
    earthRaveGoalX += PsxSin(facing) * distance >> 12;
    earthRaveGoalZ -= PsxCos(facing) * distance >> 12;
    earthRaveGoalTurn = facing + 0x800;
    return aimed;
}

/* WHAT IT DOES: Works out where the attacker stands for the first blow: on his side of the
 *      first target.
 * HOW: The distance is the radius of both bodies at their present size, on the line from where
 *      he stands now. The attacker is to look at the target.
 * Entry: the number of the blow.
 * Exit: the target; the place and the turn are kept. */
/* @implements 0x004C800E ff7 PlaceEarthRaveFirstBlow */
int PlaceEarthRaveFirstBlow(int blow)
{
    int opposite;
    int angle;
    int distance;
    int aimed;

    aimed = effectTargetList[blow];
    GetActorBonePosition(aimed, battleActorStates[aimed].centerPart, (PointWork *)&earthRaveGoalX);
    distance = (battleActorStates[earthRaveAttacker].bodyRadius * battleActorStates[earthRaveAttacker].scale >> 12) + (battleActorStates[aimed].bodyRadius * battleActorStates[aimed].scale >> 12);
    angle = PsxArcTan(battleActorStates[aimed].x - battleActorStates[earthRaveAttacker].x, battleActorStates[aimed].z - battleActorStates[earthRaveAttacker].z);
    opposite = 0x1000 - (angle + 0x800);
    earthRaveGoalX -= PsxSin(opposite) * distance >> 12;
    earthRaveGoalZ += PsxCos(opposite) * distance >> 12;
    earthRaveGoalTurn = angle + 0x800;
    return aimed;
}
