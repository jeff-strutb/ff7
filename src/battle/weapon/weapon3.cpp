#include "game.h"

/* WHAT IT DOES: Loads the models and sprites of the attack Emerald Beam.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for four sprites and three models of the folder weapon/weapon3 with keep kind 0:
 *      bubbles, an explosion, a line, the ball of a shot, a flash, a ring and a tumbling ball.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x004489D0 ff7 LoadEmeraldBeamEffect */
void LoadEmeraldBeamEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !emeraldBeamSet) {
        myDrawingCount = 7;
        drawings = emeraldBeamFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("weapon/weapon3", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&emeraldBeamSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attack Emerald Beam of Emerald Weapon.
 * HOW: Loads the set if needed and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00448A60 ff7 StartEmeraldBeamEffect */
void StartEmeraldBeamEffect(int targets, int user)
{
    LoadEmeraldBeamEffect();
    StartEmeraldBeamTasks(targets, user);
}

/* WHAT IT DOES: Starts the tasks of Emerald Beam.
 * HOW: Starts the task that changes the packet buffers of the effects and the one that prepares
 *      the attack.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: targets and attacker are noted. */
/* @implements 0x00448A7A ff7 StartEmeraldBeamTasks */
void StartEmeraldBeamTasks(int targets, int user)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PrepareEmeraldBeam);
    emeraldBeamTargets = targets;
    emeraldBeamUser = user;
}

/* WHAT IT DOES: Works out the middle of the targets and starts the task that runs the attack.
 * HOW: Ends at once.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00448ABB ff7 PrepareEmeraldBeam */
void PrepareEmeraldBeam(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = &effectTasks[StartEffectTask((int)RunEmeraldBeam)];
    task->target = 0;
    GetTargetsCentre(emeraldBeamTargets, (PointWork *)&emeraldBeamCentreX);
}

/* WHAT IT DOES: Runs Emerald Beam: the charge, the shots, the shaking, the light of the stage,
 *      the sounds and the hits.
 * HOW: Until frame 64 the place of the tenth attach part of the attacker and the direction to
 *      the targets are taken anew each frame. From frame 6 to 40 bubbles rise around that part,
 *      first three a frame, then two, then one. On frame 14 three balls start in front of it,
 *      and on frame 20 the lines. The stage goes to half its light from frame 20 to 60. On
 *      frame 60 a flash starts. From frame 64 to 94 a shot starts every second frame at a
 *      random place around the targets, and from frame 66 to 110 the camera shakes by 80 units.
 *      On frame 120 all targets show their hit, from frame 122 the stage gets its light back,
 *      and on frame 130 the task ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00448B16 ff7 RunEmeraldBeam */
void RunEmeraldBeam(void)
{
    MovingEffectTask *bubble;
    EffectTask *task;
    MovingEffectTask *part;
    int bubbleCount;
    int distance;
    int factor;
    int size;
    int theI;
    s16 darkness;

    if (battlePaused) {
        return;
    }
    task = &effectTasks[currentEffectTask];
    if (task->frame < 64) {
        GetActorBonePosition(emeraldBeamUser, battleActorStates[emeraldBeamUser].attachPart9, (PointWork *)&emeraldBeamMuzzleX);
        emeraldBeamUserRadius = battleActorStates[emeraldBeamUser].bodyRadius + 256;
        emeraldBeamDirectionX = emeraldBeamCentreX - emeraldBeamMuzzleX;
        emeraldBeamDirectionY = emeraldBeamCentreY - emeraldBeamMuzzleY;
        emeraldBeamDirectionZ = emeraldBeamCentreZ - emeraldBeamMuzzleZ;
        PsxVectorNormal((EffectScratchWork *)&emeraldBeamDirectionX, (EffectScratchWork *)&emeraldBeamDirectionX);
    }
    if (task->frame >= 6 && task->frame <= 40) {
        if (task->frame < 20) {
            bubbleCount = 3;
        } else if (task->frame < 30) {
            bubbleCount = 2;
        } else {
            bubbleCount = 1;
        }
        size = 0x4cc;
        for (theI = 0; theI < bubbleCount; theI++) {
            bubble = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawEmeraldBeamBubble)];
            factor = rand() % 0x1000;
            distance = emeraldBeamUserRadius / 3 * 2 + rand() % 100;
            bubble->x = emeraldBeamMuzzleX + (PsxCos(factor) * distance >> 12);
            bubble->y = emeraldBeamMuzzleY + (200 - rand() % 400);
            bubble->z = emeraldBeamMuzzleZ + (PsxSin(factor) * distance >> 12);
            distance = rand() % 90 + 90;
            bubble->stepX = PsxCos(factor) * distance >> 12;
            bubble->stepY = -(rand() % 20 + 26);
            bubble->stepZ = PsxSin(factor) * distance >> 12;
            factor = rand() % 0x600 + 0xd00;
            bubble->valueC = size * factor >> 12;
        }
    }
    if (task->frame == 14) {
        size = 0x14cc;
        emeraldBeamFrontX = emeraldBeamMuzzleX + (emeraldBeamDirectionX * 240 >> 12);
        emeraldBeamFrontY = emeraldBeamMuzzleY + (emeraldBeamDirectionY * 240 >> 12);
        emeraldBeamFrontZ = emeraldBeamMuzzleZ + (emeraldBeamDirectionZ * 240 >> 12);
        for (theI = 0; theI < 3; theI++) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawEmeraldBeamBall)];
            factor = (rand() % 0x400 + 512) * theI;
            distance = 280 - rand() % 560;
            distance += theI * 70;
            part->x = emeraldBeamFrontX + (PsxCos(factor) * distance >> 12);
            part->y = emeraldBeamFrontY + -(rand() % 160 + 80);
            part->z = emeraldBeamFrontZ + (PsxSin(factor) * distance >> 12);
            factor = rand() % 0x900 + 0xb00;
            part->stepX = rand() % 0x1000;
            part->stepY = rand() % 128 + 64;
            part->stepZ = part->stepX >> 1;
            part->valueB = rand() % 96 + 32;
            part->valueC = 0;
            part->stepC = size * factor >> 12;
            part->target = rand() % 6;
            part->otherActor = rand() % 14 + 28;
            part->stepC = part->stepC / part->otherActor;
        }
    }
    if (task->frame == 20) {
        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartEmeraldBeamLines)];
        part->target = 0;
    }
    if (task->frame >= 64 && (task->frame <= 94 && !(task->frame & 1))) {
        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunEmeraldBeamShot)];
        *(Block8 *)((char *)part + 4) = *(Block8 *)&emeraldBeamCentreX;
        part->x += 0x898 - rand() % 0x1130;
        part->y = -(rand() % 700 + 150);
        part->z += 0x44c - rand() % 0x898;
        part->target = task->target;
        task->target++;
        if (task->target >= 8) {
            task->target = 0;
        }
    }
    if (task->frame == 60) {
        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawEmeraldBeamFlash)];
        *(Block8 *)((char *)part + 4) = *(Block8 *)&emeraldBeamMuzzleX;
        part->stepC = 0xaaa;
        part->valueC = 0xaaa;
    }
    if (task->frame >= 66 && task->frame <= 110) {
        cameraShakeY = (task->frame & 1) * 80;
    }
    if (task->frame == 6) {
        PlayEffectSound(40, GetSoundPan((EffectScratchVector *)&emeraldBeamMuzzleX), 463);
    }
    if (task->frame == 44) {
        PlayEffectSound(40, GetSoundPan((EffectScratchVector *)&emeraldBeamMuzzleX), 120);
    }
    if (task->frame == 20) {
        PlayEffectSound(41, GetSoundPan((EffectScratchVector *)&emeraldBeamMuzzleX), 535);
    }
    if (task->frame < 20) {
        stageColourBlue = 0;
        stageColourGreen = stageColourBlue;
        stageColourRed = stageColourGreen;
        darkness = 0;
    } else if (task->frame >= 20 && task->frame < 60) {
        darkness = (task->frame - 20) * 51;
    } else if (task->frame >= 122) {
        darkness = 0x800 - (task->frame - 122) * 256;
    } else {
        darkness = 0x800;
    }
    if (task->frame == 120) {
        for (theI = 0; theI < 10; theI++) {
            if (emeraldBeamTargets & 1 << theI) {
                ShowTargetHit(theI);
            }
        }
    }
    if (task->frame >= 130) {
        cameraShakeY = 0;
        darkness = 0;
        task->state = 0xffff;
    }
    stageFadeLevel = darkness;
    task->frame++;
}

/* WHAT IT DOES: Draws the flash at the attacker before the shots.
 * HOW: A model that faces the camera. It grows faster and faster up to seven times its size,
 *      fades from frame 2 on and ends after frame 6. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044930C ff7 DrawEmeraldBeamFlash */
void DrawEmeraldBeamFlash(void)
{
    int notUsed[8];
    ShownEffectTask *flash;
    int thisUnused[7];
    ModelDrawRequest *request;
    int unused[4];

    flash = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)flash + 4), flash->valueC, -(flash->valueC >> 4));
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, emeraldBeamSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (flash->frame >= 1) {
        request->fade = (flash->frame - 1) * 819;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (flash->frame >= 6) {
        flash->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        flash->valueC += flash->stepC;
        if (flash->valueC > 0x7000) {
            flash->valueC = 0x7000;
        }
        flash->stepC += flash->stepC >> 3;
        flash->frame++;
    }
}

/* WHAT IT DOES: Draws one of the three balls that tumble in front of the attacker.
 * HOW: Waits its own number of frames first. It turns about x and z, slower and slower, and
 *      grows for 28 to 41 frames to between 0.9 and 1.6 times its size. It fades from frame 36
 *      on and ends after frame 44. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044946A ff7 DrawEmeraldBeamBall */
void DrawEmeraldBeamBall(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    MovingEffectTask *theTask;
    int unused;
    s16 myTurns[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    theTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (theTask->target > 0) {
        if (!battlePaused) {
            theTask->target--;
        }
    } else {
        myTurns[0] = theTask->stepX;
        myTurns[1] = 0;
        turnZ = theTask->stepZ;
        PsxRotMatrix((EffectScratchVector *)myTurns, (PsxTurnMatrix *)matrix);
        *(int *)((char *)placeXY + 2) = theTask->x;
        *(int *)((char *)placeXY + 6) = theTask->y;
        *(int *)((char *)placeZ + 2) = theTask->z;
        scaleZ = theTask->valueC;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = GetDrawingOfSet(6, emeraldBeamSet);
        request->flags = 8;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 32;
        request->palette = 0;
        if (theTask->frame >= 36) {
            request->fade = 128 - (theTask->frame - 36) * 16;
        }
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
        if (theTask->frame >= 44) {
            theTask->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            theTask->stepX += theTask->stepY;
            theTask->stepZ += theTask->valueB;
            theTask->stepY--;
            if (theTask->stepY < 1) {
                theTask->stepY = 1;
            }
            theTask->valueB--;
            if (theTask->valueB < 1) {
                theTask->valueB = 1;
            }
            if (theTask->frame < theTask->otherActor) {
                theTask->valueC += theTask->stepC;
            }
            theTask->frame++;
        }
    }
}

/* WHAT IT DOES: Moves and draws one bubble that rises around the attacker.
 * HOW: A sprite that faces the camera. It moves by its speed, sideways slower by an eighth each
 *      frame and upward faster by an eighth. It gets dark from frame 10 on and ends after frame
 *      16. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004496C2 ff7 DrawEmeraldBeamBubble */
void DrawEmeraldBeamBubble(void)
{
    MovingEffectTask *task;
    u8 light;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame >= 10) {
        light = 128 - (task->frame - 10) * 21;
    } else {
        light = 128;
    }
    emeraldBeamBubbleBlue = light;
    emeraldBeamBubbleGreen = emeraldBeamBubbleBlue;
    emeraldBeamBubbleRed = emeraldBeamBubbleGreen;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -(task->valueC >> 3));
    emeraldBeamBubbleAnimation = GetSecondOfSet(0, emeraldBeamSet);
    emeraldBeamBubbleTexture = GetSpriteOfSet(0, emeraldBeamSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&emeraldBeamBubbleAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 16) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepX -= task->stepX >> 3;
        task->stepY += task->stepY >> 3;
        task->stepZ -= task->stepZ >> 3;
        task->frame++;
    }
}

/* WHAT IT DOES: Runs one shot: its ball, its ring and its explosions.
 * HOW: On the first frame a ball starts at the attacker with an eighth of the way for a frame,
 *      and its tail is emptied. Every second shot also starts a ring there. On frame 11 three
 *      explosions start within 600 units of the place the ball flew to, each up to five frames
 *      later, and the task ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00449861 ff7 RunEmeraldBeamShot */
void RunEmeraldBeamShot(void)
{
    MovingEffectTask *newBall;
    EffectTask *task;
    ShownEffectTask *part;
    int random;
    int size;
    int theI;

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (!task->frame) {
            if (!(task->target & 1)) {
                part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEmeraldBeamRing)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)&emeraldBeamMuzzleX;
                part->stepC = 0x61d;
                part->valueC = 0x61d;
            }
            newBall = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawEmeraldBeamShotBall)];
            *(Block8 *)((char *)newBall + 4) = *(Block8 *)&emeraldBeamMuzzleX;
            newBall->stepX = (task->x - newBall->x) / 8;
            newBall->stepY = (task->y - newBall->y) / 8;
            newBall->stepZ = (task->z - newBall->z) / 8;
            newBall->valueC = 0xc80;
            newBall->valueD = task->target;
            emeraldBeamTails[newBall->valueD].pointCount = 0;
            emeraldBeamTails[newBall->valueD].firstPoint = 0;
            emeraldBeamTails[newBall->valueD].nextPoint = 0;
            emeraldBeamTails[newBall->valueD].pointLimit = 6;
            emeraldBeamTails[newBall->valueD].lastPoint = -1;
            *(Block8 *)((char *)emeraldBeamTailPoints + newBall->valueD * 80) = *(Block8 *)((char *)newBall + 4);
            AddEmeraldBeamTailPoint((int *)(newBall->valueD * 64 + (int)&emeraldBeamTails[0].nextPoint), (EffectScratchVector *)(newBall->valueD * 80 + (int)emeraldBeamTailPoints));
        }
        if (task->frame == 11) {
            size = 0x30c0;
            for (theI = 0; theI < 3; theI++) {
                part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEmeraldBeamExplosion)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
                part->x += 600 - rand() % 0x4b0;
                part->y += 600 - rand() % 0x4b0;
                part->z += 600 - rand() % 0x4b0;
                random = rand() % 0xa00 + 0xc00;
                part->valueC = size * random >> 12;
                part->valueE = rand() % 6;
            }
            task->state = 0xffff;
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Adds a place to the tail of a shot.
 * HOW: The tail is a ring of six places. When it is full, the oldest one is left out, so it
 *      keeps five. The numbers of the last two places written are kept too, but nothing else
 *      uses them.
 * Entry: the tail and the address of the place.
 * Exit: nothing. */
/* @implements 0x00449B7A ff7 AddEmeraldBeamTailPoint */
void AddEmeraldBeamTailPoint(int *tail, EffectScratchVector *point)
{
    int limit;
    int count;
    int first;
    int oneNext;

    tail[5] = tail[4];
    tail[4] = *tail;
    oneNext = tail[4];
    first = tail[1];
    count = tail[2];
    limit = tail[3];
    tail[oneNext + 6] = (int)point;
    oneNext++;
    count++;
    if (oneNext >= limit) {
        oneNext = 0;
    }
    if (count >= limit) {
        count = limit;
    }
    if (oneNext == first) {
        first++;
        count--;
        if (first >= limit) {
            first = 0;
        }
    }
    *tail = oneNext;
    tail[1] = first;
    tail[2] = count;
    tail[3] = limit;
}

/* WHAT IT DOES: Draws one explosion around the targets.
 * HOW: Waits its own number of frames first. A sprite that faces the camera; it ends after 16
 *      frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00449C47 ff7 DrawEmeraldBeamExplosion */
void DrawEmeraldBeamExplosion(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (task->valueE > 0) {
        if (!battlePaused) {
            task->valueE--;
        }
    } else {
        emeraldBeamExplosionFrame = task->frame;
        PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -(task->valueC >> 3));
        emeraldBeamExplosionAnimation = GetSecondOfSet(1, emeraldBeamSet);
        emeraldBeamExplosionTexture = GetSpriteOfSet(1, emeraldBeamSet);
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&emeraldBeamExplosionAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        if (task->frame >= 15) {
            task->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Moves and draws the ball of a shot with its tail.
 * HOW: Draws a sprite at each place of the tail, each a third larger than the one before, so
 *      that the newest is the largest. Each frame its place is added to the tail. It flies for
 *      8 frames, stands still for 3 more and ends. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00449D43 ff7 DrawEmeraldBeamShotBall */
void DrawEmeraldBeamShotBall(void)
{
    MovingEffectTask *thisTask;
    int *places;
    int points;
    int i;
    int ballSize;
    int theIndex;
    int unused[5];

    thisTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    places = (int *)(thisTask->valueD * 64 + (int)&emeraldBeamTails[0].nextPoint);
    points = thisTask->valueD * 80 + (int)emeraldBeamTailPoints;
    ballSize = 0xc80;
    emeraldBeamShotBallAnimation = GetSecondOfSet(3, emeraldBeamSet);
    emeraldBeamShotBallTexture = GetSpriteOfSet(3, emeraldBeamSet);
    theIndex = places[1];
    for (i = 0; i < places[2]; theIndex++, i++) {
        if (theIndex >= places[3]) {
            theIndex = 0;
        }
        PlaceScaledBillboard((EffectScratchVector *)places[theIndex + 6], ballSize, -(ballSize >> 4));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&emeraldBeamShotBallAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        ballSize += ballSize / 3;
    }
    if (thisTask->frame >= 11) {
        thisTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        *(Block8 *)((char *)points + *places * 8) = *(Block8 *)((char *)thisTask + 4);
        AddEmeraldBeamTailPoint(places, (EffectScratchVector *)(points + *places * 8));
        if (thisTask->frame < 8) {
            thisTask->x += thisTask->stepX;
            thisTask->y += thisTask->stepY;
            thisTask->z += thisTask->stepZ;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws one ring at the attacker when a shot leaves.
 * HOW: The model lies across the direction to the targets. It grows faster and faster, fades
 *      from frame 4 on and ends after frame 10. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00449F08 ff7 DrawEmeraldBeamRing */
void DrawEmeraldBeamRing(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ShownEffectTask *theTask;
    int turnAxis[4];
    int angle;
    int unused[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    theTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    angle = AngleBetweenVectors((ScaleWork *)emeraldBeamRingAxis, (ScaleWork *)&emeraldBeamDirectionX, (EffectScratchWork *)turnAxis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)matrix, (EffectScratchWork *)turnAxis);
    *(int *)((char *)placeXY + 2) = theTask->x;
    *(int *)((char *)placeXY + 6) = theTask->y;
    *(int *)((char *)placeZ + 2) = theTask->z;
    scaleZ = theTask->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(5, emeraldBeamSet);
    request->flags = 168;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (theTask->frame >= 4) {
        request->fade = (theTask->frame - 4) * 682;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (theTask->frame >= 10) {
        theTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        theTask->valueC += theTask->stepC;
        theTask->stepC += theTask->stepC >> 4;
        theTask->frame++;
    }
}

/* WHAT IT DOES: Starts lines of light that shoot out of the attacker.
 * HOW: For 26 frames it starts lines each frame: one at first, four in the middle and one at
 *      the end. Each points in a random direction with a part toward positive z. Halts while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044A0C9 ff7 StartEmeraldBeamLines */
void StartEmeraldBeamLines(void)
{
    int ownLineCount;
    EffectTask *task;
    int random;
    int size;
    int theI;
    EmeraldBeamLineTask *line;

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (task->frame < 13) {
            ownLineCount = (task->frame >> 2) + 1;
        } else {
            ownLineCount = (26 - task->frame >> 2) + 1;
        }
        if (ownLineCount) {
            for (theI = 0; theI < ownLineCount; theI++) {
                line = (EmeraldBeamLineTask *)&effectTasks[StartEffectTask((int)DrawEmeraldBeamLine)];
                line->directionX = rand() % 0x1000 - 0x800;
                line->directionY = rand() % 0x1000 - 0x800;
                line->directionZ = rand() % 0x800;
                PsxVectorNormal((EffectScratchWork *)((int)line + 4), (EffectScratchWork *)((int)line + 4));
                size = 0x17c0;
                random = rand() % 0xa00 + 0xa00;
                size = size * random >> 12;
                line->length = 0;
                line->width = 0;
                line->widthStep = size / 5;
                line->lengthStep = size / 5;
            }
        }
        if (task->frame >= 26) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one line of light that shoots out of the attacker.
 * HOW: The sprite is laid along its direction. It gets longer all the time, up to seven times
 *      its size. It gets wider for 5 frames and then thinner, and ends after frame 10. Nothing
 *      moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044A265 ff7 DrawEmeraldBeamLine */
void DrawEmeraldBeamLine(void)
{
    int matrix[4];
    int matrixEnd[2];
    int placeZArea[2];
    int directionNow;
    int directionY;
    int wayZ;
    int directionRest;
    int angle;
    ShownEffectTask *taskUsed;
    int turnAxis[4];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept[2];

    taskUsed = (ShownEffectTask *)&effectTasks[currentEffectTask];
    *(Block16 *)&directionNow = *(Block16 *)((char *)taskUsed + 4);
    angle = AngleBetweenVectors((ScaleWork *)emeraldBeamLineAxis, (ScaleWork *)&directionNow, (EffectScratchWork *)turnAxis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)matrix, (EffectScratchWork *)turnAxis);
    *(int *)((char *)matrixEnd + 2) = emeraldBeamMuzzleX;
    *(int *)((char *)matrixEnd + 6) = emeraldBeamMuzzleY;
    *(int *)((char *)placeZArea + 2) = emeraldBeamMuzzleZ;
    scaleZ = taskUsed->valueC;
    scaleX = scaleZ;
    curScaleY = taskUsed->valueD;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    emeraldBeamLineAnimation = GetSecondOfSet(2, emeraldBeamSet);
    emeraldBeamLineTexture = GetSpriteOfSet(2, emeraldBeamSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&emeraldBeamLineAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (taskUsed->frame >= 10) {
        taskUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (taskUsed->frame < 5) {
            taskUsed->valueC += taskUsed->stepC;
        } else {
            taskUsed->valueC -= taskUsed->stepC;
            taskUsed->stepC += taskUsed->stepC >> 5;
            if (taskUsed->valueC < 0) {
                taskUsed->valueC = 0;
            }
        }
        taskUsed->valueD += taskUsed->stepD;
        taskUsed->stepD += taskUsed->stepD >> 5;
        if (taskUsed->valueD > 0x7000) {
            taskUsed->valueD = 0x7000;
        }
        taskUsed->frame++;
    }
}
