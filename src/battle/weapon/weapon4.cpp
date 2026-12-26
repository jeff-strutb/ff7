#include "game.h"

/* WHAT IT DOES: Loads the models and sprites of the attack Aire Tam Storm.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two sprites and seven models of the folder weapon/weapon4 with keep kind 0: an
 *      electric spark, smoke, a pillar of the blast, and three rocks, each solid and as a form
 *      that fades.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x004446A0 ff7 LoadAireTamEffect */
void LoadAireTamEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !aireTamSet) {
        myDrawingCount = 9;
        drawings = aireTamFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("weapon/weapon4", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&aireTamSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attack Aire Tam Storm of Emerald Weapon.
 * HOW: Loads the set if needed and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00444730 ff7 StartAireTamEffect */
void StartAireTamEffect(int targets, int user)
{
    LoadAireTamEffect();
    StartAireTamTasks(targets, user);
}

/* WHAT IT DOES: Starts the tasks of Aire Tam Storm.
 * HOW: Starts the task that changes the packet buffers of the effects and the one that prepares
 *      the attack, writes the targets into a list and takes the camera for the effect.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: targets and attacker are noted. */
/* @implements 0x0044474A ff7 StartAireTamTasks */
void StartAireTamTasks(int targets, int user)
{
    int i;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PrepareAireTam);
    aireTamTargets = targets;
    i = 0;
    for (aireTamTargetCount = 0; i < 10; i++) {
        if (targets & 1 << i) {
            aireTamTargetList[aireTamTargetCount] = i;
            aireTamTargetCount++;
        }
    }
    aireTamUser = user;
    cinematicEffectActive = 1;
}

/* WHAT IT DOES: Works out the middle of the targets and starts the task that runs the attack.
 * HOW: Ends at once.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004447EB ff7 PrepareAireTam */
void PrepareAireTam(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = &effectTasks[StartEffectTask((int)RunAireTam)];
    task->target = 0;
    GetTargetsCentre(aireTamTargets, (PointWork *)aireTamCentre);
}

/* WHAT IT DOES: Runs Aire Tam Storm: smoke and sparks, the light, the blast, the thrown targets
 *      and the sounds.
 * HOW: On the first frame the smoke and the sparks on both sides of the attacker start. On frame
 *      92 three rows of strips of light, white, blue and green, are laid side by side across
 *      6000, 5600 and 5200 units at the attacker, each strip with a random width. On frame 126
 *      the blast starts: one pillar at each target and the rest of six around the attacker. For
 *      the targets it takes the places of the first actors of the battle, not of those in the
 *      list. From frame 128 to 132 ten rocks a frame fly up, and on frame 128 the targets are
 *      thrown into the air. The screen turns white on frame 124 and the white goes again from
 *      frame 125. On frame 160 the camera is given back and the task ends. Halts while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00444846 ff7 RunAireTam */
void RunAireTam(void)
{
    MovingEffectTask *rock;
    EffectTask *task;
    MovingEffectTask *part;
    int myRandom;
    int restCount;
    int amount;
    int random;
    int covered;
    int theI;
    s16 theRowX[2];
    s16 curRowZ;

    GetActorBonePosition(aireTamUser, battleActorStates[aireTamUser].centerPart, (PointWork *)&aireTamUserX);
    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (!task->frame) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunAireTamSmoke)];
            part->target = task->target;
            task->target++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunAireTamPlusSparks)];
            part->target = task->target;
            task->target++;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunAireTamMinusSparks)];
            part->target = task->target;
            task->target++;
        }
        if (task->frame == 92) {
            theRowX[0] = aireTamUserX - 0xbb8;
            theRowX[1] = aireTamUserY + 200;
            curRowZ = aireTamUserZ + 200;
            theI = 0;
            for (covered = 0; covered < 0x1770; theI++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAireTamWhiteLight)];
                random = rand() % 500 + 400 & ~0x1;
                if (covered + random > 0x1770) {
                    random = 0x1770 - covered + 2;
                }
                covered += random;
                part->valueC = random;
                part->x = theRowX[0] + (random >> 1);
                part->y = theRowX[1];
                part->z = curRowZ;
                theRowX[0] += random;
                part->valueD = rand() % 8 + 20;
                part->stepD = part->valueC / (30 - part->valueD);
            }
            theRowX[0] = aireTamUserX - 0xaf0;
            theRowX[1] = aireTamUserY + 300;
            curRowZ = aireTamUserZ + 300;
            theI = 0;
            for (covered = 0; covered < 0x15e0; theI++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAireTamBlueLight)];
                random = rand() % 300 + 200 & ~0x1;
                if (covered + random > 0x15e0) {
                    random = 0x15e0 - covered + 2;
                }
                covered += random;
                part->valueC = random;
                part->x = theRowX[0] + (random >> 1);
                part->y = theRowX[1];
                part->z = curRowZ;
                theRowX[0] += random;
                part->valueD = rand() % 6 + 18;
                part->stepD = part->valueC / (26 - part->valueD);
            }
            theRowX[0] = aireTamUserX - 0xa28;
            theRowX[1] = aireTamUserY + 300;
            curRowZ = aireTamUserZ + 100;
            theI = 0;
            for (covered = 0; covered < 0x1450; theI++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAireTamGreenLight)];
                random = rand() % 220 + 180 & ~0x1;
                if (covered + random > 0x1450) {
                    random = 0x1450 - covered + 2;
                }
                covered += random;
                part->valueC = random;
                part->x = theRowX[0] + (random >> 1);
                part->y = theRowX[1];
                part->z = curRowZ;
                theRowX[0] += random;
                part->valueD = rand() % 6 + 18;
                part->stepD = part->valueC / (26 - part->valueD);
                amount = rand() % 160 + 60;
                if (aireTamUserX > theRowX[0]) {
                    part->stepC = amount;
                } else {
                    part->stepC = -amount;
                }
            }
        }
        if (task->frame == 126) {
            covered = 0x2a1a;
            for (theI = 0; theI < aireTamTargetCount; theI++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAireTamBlast)];
                GetActorBonePosition(theI, battleActorStates[theI].centerPart, (PointWork *)((int)part + 4));
                random = battleActorStates[theI].bodyRadius * 3;
                part->x += rand() % (random * 2) - random;
                part->y = 0;
                part->z += rand() % (random * 2) - random;
                part->stepX = rand() % 0x1000;
                random = rand() % 20 + 10;
                if (part->stepX & 1) {
                    part->stepY = random;
                } else {
                    part->stepY = -random;
                }
                random = rand() % 0x600 + 0xc00;
                amount = covered * random >> 12;
                part->valueC = amount;
                part->valueD = 0;
                part->stepD = amount / 2;
                part->target = rand() % 6;
            }
            restCount = 6 - theI;
            for (theI = 0; theI < restCount; theI++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAireTamBlast)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)&aireTamUserX;
                part->x += rand() % 0x157c - 0xabe;
                part->y = 0;
                part->z += rand() % 0xbb8 - 0x5dc;
                part->stepX = rand() % 0x1000;
                random = rand() % 20 + 10;
                if (part->stepX & 1) {
                    part->stepY = random;
                } else {
                    part->stepY = -random;
                }
                random = rand() % 0x600 + 0xc00;
                amount = covered * random >> 12;
                part->valueC = amount;
                part->valueD = 0;
                part->stepD = amount / 2;
                part->target = rand() % 6;
            }
        }
        if (task->frame >= 128 && task->frame <= 132) {
            covered = 0xbb8;
            random = covered * 2;
            for (theI = 0; theI < 10; theI++) {
                amount = rand() % 3;
                rock = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAireTamRock)];
                *(Block8 *)((char *)rock + 4) = *(Block8 *)&aireTamUserX;
                rock->x += rand() % random - covered;
                rock->y = -(rand() % (covered >> 2) + 450);
                rock->z += rand() % random - covered;
                rock->stepY = -(rand() % 350 + 190);
                rock->valueB = rand() % 32 + 18;
                rock->stepZ = rand() % 0x1000;
                rock->stepX = rock->stepZ;
                rock->valueA = rock->stepX;
                rock->stepC = rand() % 180 + 96;
                rock->stepD = rand() % 200 + 78;
                restCount = (aireTamRockSizes[amount] << 12) / aireTamRockModelSizes[amount];
                myRandom = rand() % 0xc00 + 0x500;
                rock->valueC = restCount * myRandom >> 12;
                rock->valueD = amount;
                rock->target = rand() % 10 + 12;
                rock->otherActor = rock->target - 6;
            }
        }
        if (task->frame == 128) {
            for (theI = 0; theI < aireTamTargetCount; theI++) {
                covered = aireTamTargetList[theI];
                rock = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunAireTamThrownTarget)];
                rock->target = covered;
            }
        }
        if (task->frame == 124) {
            FadeScreenToWhite(1);
        }
        if (task->frame == 125) {
            FadeScreenFromWhite(4);
        }
        if (task->frame == 1) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&aireTamUserX), 396);
        }
        if (task->frame == 92) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&aireTamUserX), 304);
        }
        if (task->frame == 126) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)aireTamCentre), 374);
        }
        if (task->frame >= 160) {
            task->state = 0xffff;
            cinematicEffectActive = 0;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Throws one target into the air, lets it fall on its back and puts it back.
 * HOW: On the first frame it keeps the place, the turn and the flags of the actor, takes away
 *      its cursor and shadow and picks random speeds. Then the actor flies up, slows down and
 *      falls while it tumbles about its middle. When it is back at its first height, it lies
 *      upside down with a random turn and shows its hit. After 30 frames place, turn and flags
 *      are set back. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044534C ff7 RunAireTamThrownTarget */
void RunAireTamThrownTarget(void)
{
    ShownEffectTask *thisTask;
    int turnMatrix[8];
    int actor;
    int unusedHeld[3];
    s16 toMiddle[2];
    s16 middleZ;
    s16 newPlace[2];
    s16 placeZ;
    s16 turned[2];
    s16 turnedMiddleZ;

    if (battlePaused) {
        return;
    }
    thisTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    actor = thisTask->valueE;
    if (!thisTask->frame) {
        *(Block8 *)((char *)aireTamKeptPlaces + actor * 8) = *(Block8 *)((char *)battleActorStates + actor * 6892 + 358);
        *(Block8 *)((char *)aireTamKeptTurns + actor * 8) = *(Block8 *)((char *)battleActorStates + actor * 6892 + 350);
        aireTamKeptFlags[actor] = battleActorStates[actor].displayFlags;
        battleActorStates[actor].displayFlags |= 0x11;
        GetAireTamActorHeights(actor, (s16 *)((int)thisTask + 12), toMiddle);
        GetActorBonePosition(actor, battleActorStates[actor].centerPart, (PointWork *)((int)thisTask + 4));
        thisTask->valueC = rand() % 180 + 168;
        thisTask->stepC = rand() % 208 + 150;
        thisTask->valueD = -(rand() % 200 + 550);
        thisTask->stepD = rand() % 14 + 34;
        thisTask->valueB = aireTamKeptPlaces[actor].y;
        thisTask->frame++;
    } else {
        thisTask->valueB += thisTask->valueD;
        thisTask->valueD += thisTask->stepD;
        thisTask->stepD += thisTask->stepD >> 4;
        battleActorStates[actor].turnX += thisTask->valueC;
        battleActorStates[actor].turnZ += thisTask->stepC;
        PsxRotMatrixYXZ((EffectScratchVector *)(actor * 0x1aec + (int)&battleActorStates[0].turnX), (PsxMatrix *)turnMatrix);
        toMiddle[0] = thisTask->x - aireTamKeptPlaces[actor].x;
        toMiddle[1] = thisTask->y - aireTamKeptPlaces[actor].y;
        middleZ = thisTask->z - aireTamKeptPlaces[actor].z;
        PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)toMiddle, (PointWork *)turned);
        newPlace[0] = aireTamKeptPlaces[actor].x + toMiddle[0] - turned[0];
        newPlace[1] = aireTamKeptPlaces[actor].y + toMiddle[1] - turned[1] + thisTask->valueB - thisTask->y;
        placeZ = aireTamKeptPlaces[actor].z + middleZ - turnedMiddleZ;
        if (thisTask->valueB < aireTamKeptPlaces[actor].y && thisTask->valueC) {
            *(Block8 *)((char *)battleActorStates + actor * 6892 + 358) = *(Block8 *)newPlace;
        } else if (thisTask->valueC && thisTask->stepC) {
            *(Block8 *)((char *)battleActorStates + actor * 6892 + 358) = *(Block8 *)((char *)aireTamKeptPlaces + actor * 8);
            battleActorStates[actor].y = thisTask->y;
            battleActorStates[actor].turnX = 0x800;
            battleActorStates[actor].turnY = (thisTask->valueC + thisTask->stepC) * 4;
            battleActorStates[actor].turnZ = 0;
            thisTask->stepC = 0;
            thisTask->valueC = 0;
            ShowTargetHit(actor);
        }
        if (thisTask->frame >= 30) {
            *(Block8 *)((char *)battleActorStates + actor * 6892 + 358) = *(Block8 *)((char *)aireTamKeptPlaces + actor * 8);
            *(Block8 *)((char *)battleActorStates + actor * 6892 + 350) = *(Block8 *)((char *)aireTamKeptTurns + actor * 8);
            if (!(aireTamKeptFlags[actor] & 0x10)) {
                battleActorStates[actor].displayFlags &= 0xef;
            }
            if (!(aireTamKeptFlags[actor] & 1)) {
                battleActorStates[actor].displayFlags &= 0xfe;
            }
            thisTask->state = 0xffff;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Finds the highest and the lowest body part of an actor.
 * HOW: Goes through all body parts and compares their places along y. The caller does not use
 *      the result.
 * Entry: the actor and two numbers to fill.
 * Exit: the first number is the y of the highest part, the second that of the lowest. */
/* @implements 0x00445824 ff7 GetAireTamActorHeights */
void GetAireTamActorHeights(s16 actor, s16 *highestY, s16 *lowestY)
{
    int lowest;
    int index;
    int top;
    s16 place[4];

    top = 0x7fff;
    lowest = -0x8000;
    for (index = 0; index < battleActorStates[actor].partCount; index++) {
        GetActorBonePosition(actor, index, (PointWork *)place);
        if (place[1] < top) {
            top = place[1];
        }
        if (place[1] > lowest) {
            lowest = place[1];
        }
    }
    *highestY = top;
    *lowestY = lowest;
}

/* WHAT IT DOES: Moves and draws one rock that flies up from the ground.
 * HOW: It is one of three kinds and tumbles about x and z. It rises, slows down and then goes
 *      on rising by 50 units a frame. In its last 6 frames it is drawn with the form that
 *      fades. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004458AF ff7 DrawAireTamRock */
void DrawAireTamRock(void)
{
    MovingEffectTask *running;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int thisUnused[2];
    s16 myTurns[2];
    s16 turnZ;
    int unused[9];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    running = (MovingEffectTask *)&effectTasks[currentEffectTask];
    myTurns[0] = running->stepX;
    myTurns[1] = 0;
    turnZ = running->stepZ;
    PsxRotMatrix((EffectScratchVector *)myTurns, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = running->x;
    *(int *)((char *)placeXY + 6) = running->y;
    *(int *)((char *)placeZ + 2) = running->z;
    scaleZ = running->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(aireTamRockModels[running->valueD], aireTamSet);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (running->frame >= running->otherActor) {
        request->flags |= 8;
        request->model = GetDrawingOfSet(aireTamFadingRockModels[running->valueD], aireTamSet);
        request->fade = 128 - (running->frame - running->otherActor) * 21;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (running->frame >= running->target) {
        running->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        running->y += running->stepY;
        running->stepY += running->valueB;
        if (running->stepY > -50) {
            running->stepY = 0xffce;
        } else {
            running->valueB += running->valueB >> 4;
        }
        running->stepX += running->stepC;
        running->stepZ += running->stepD;
        running->frame++;
    }
}

/* WHAT IT DOES: Draws one pillar of the blast.
 * HOW: Waits its own number of frames first. The model stands on the ground and turns about the
 *      upright axis. Its height grows from 0 by half of the size, then by half of that and so
 *      on, while its width stays. It fades from frame 12 on and ends after frame 20. Nothing
 *      moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00445B10 ff7 DrawAireTamBlast */
void DrawAireTamBlast(void)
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
        myTurns[0] = 0;
        myTurns[1] = theTask->stepX;
        turnZ = 0;
        PsxRotMatrix((EffectScratchVector *)myTurns, (PsxTurnMatrix *)matrix);
        *(int *)((char *)placeXY + 2) = theTask->x;
        *(int *)((char *)placeXY + 6) = theTask->y;
        *(int *)((char *)placeZ + 2) = theTask->z;
        scaleZ = theTask->valueC;
        scaleX = scaleZ;
        curScaleY = theTask->valueD;
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = GetDrawingOfSet(2, aireTamSet);
        request->flags = 8;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 32;
        request->palette = 0;
        if (theTask->frame >= 12) {
            request->fade = 128 - (theTask->frame - 12) * 16;
        }
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
        if (theTask->frame >= 20) {
            theTask->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            theTask->stepX += theTask->stepY;
            theTask->valueD += theTask->stepD;
            theTask->stepD -= theTask->stepD / 2;
            if (theTask->valueD < 0) {
                theTask->valueD = 0;
            }
            theTask->frame++;
        }
    }
}

/* WHAT IT DOES: Draws one green strip of light at the attacker.
 * HOW: Two upright shaded quads that are added to the picture: one from the ground up to its
 *      height, brighter at the top, and one 500 units above it that fades to nothing. When its
 *      own time has come, it gets narrower, faster and faster, down to 2 units, and moves
 *      toward the middle of the row. It ends after frame 26. Nothing moves while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00445D1F ff7 DrawAireTamGreenLight */
void DrawAireTamGreenLight(void)
{
    int ownUnused;
    int lowerLeft[4];
    ShownEffectTask *strip;
    int lowerRight[4];
    s16 ownTopRight[2];
    s16 topRightZ;
    int topLeftCornerRoom[4];
    s16 myTopLeft[2];
    s16 upperLeftZ;
    int theTopRightCorner[4];
    int oneScreenDepth;
    s16 ownLowerRightPoint[2];
    s16 ground_right_z_var;
    int unusedWord;
    s16 myGroundLeft[2];
    s16 thisGroundLeftZ;
    int notUsed;
    s16 middleRight[2];
    s16 middleRightZ;
    int middleLeftCornerNow[4];
    s16 middleLeftNow[2];
    s16 middleLeftZ;
    int middleRightCorner[4];
    PsxShadedQuad *lowerPacket;
    int rawDepth;
    PsxShadedQuad *thisUpperPacket;
    int spareVar;

    strip = (ShownEffectTask *)&effectTasks[currentEffectTask];
    myTopLeft[0] = strip->x - (strip->valueC >> 1);
    myGroundLeft[0] = myTopLeft[0];
    middleLeftNow[0] = myGroundLeft[0];
    ownTopRight[0] = strip->x + (strip->valueC >> 1);
    ownLowerRightPoint[0] = ownTopRight[0];
    middleRight[0] = ownLowerRightPoint[0];
    middleRight[1] = strip->y;
    middleLeftNow[1] = middleRight[1];
    ownLowerRightPoint[1] = 0;
    myGroundLeft[1] = ownLowerRightPoint[1];
    ownTopRight[1] = strip->y - 500;
    myTopLeft[1] = ownTopRight[1];
    topRightZ = strip->z;
    upperLeftZ = topRightZ;
    ground_right_z_var = upperLeftZ;
    thisGroundLeftZ = ground_right_z_var;
    middleRightZ = thisGroundLeftZ;
    middleLeftZ = middleRightZ;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    lowerPacket = GetPrimitiveBuffer();
    thisUpperPacket = (PsxShadedQuad *)((int)lowerPacket + 36);
    GteLoadVertices((ScratchCorners *)middleLeftNow, (TracedPoint *)middleRight, (TracedPoint *)myGroundLeft);
    GteTransformTriangle();
    GteStoreVertexDepth(&rawDepth);
    ReadClipCorner(0, (int)middleLeftCornerNow);
    ReadClipCorner(1, (int)middleRightCorner);
    ReadClipCorner(2, (int)lowerLeft);
    oneScreenDepth = rawDepth >> 2;
    if (oneScreenDepth > 0) {
        GteLoadVertices((ScratchCorners *)ownLowerRightPoint, (TracedPoint *)myTopLeft, (TracedPoint *)ownTopRight);
        GteTransformTriangle();
        ReadClipCorner(0, (int)lowerRight);
        ReadClipCorner(1, (int)topLeftCornerRoom);
        ReadClipCorner(2, (int)theTopRightCorner);
        lowerPacket->colour0 = 0x70a060;
        lowerPacket->colour1 = 0x70a060;
        lowerPacket->colour2 = 0x305020;
        lowerPacket->colour3 = 0x305020;
        thisUpperPacket->colour0 = 0;
        thisUpperPacket->colour1 = 0;
        thisUpperPacket->colour2 = 0x70a060;
        thisUpperPacket->colour3 = 0x70a060;
        lowerPacket->tag = lowerPacket->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)lowerPacket + 7) = 58;
        StoreClipCorner(0, (int)middleLeftCornerNow);
        StoreClipCorner(1, (int)middleRightCorner);
        StoreClipCorner(2, (int)lowerLeft);
        StoreClipCorner(3, (int)lowerRight);
        DrawPsxPrimitive((PsxPacket *)lowerPacket);
        StoreClipCorner(0, (int)topLeftCornerRoom);
        StoreClipCorner(1, (int)theTopRightCorner);
        StoreClipCorner(2, (int)middleLeftCornerNow);
        StoreClipCorner(3, (int)middleRightCorner);
        thisUpperPacket->tag = thisUpperPacket->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)thisUpperPacket + 7) = 58;
        DrawPsxPrimitive((PsxPacket *)thisUpperPacket);
    }
    effectPacketPointer = (PsxTexturedPacket *)thisUpperPacket;
    if (strip->frame >= 26) {
        strip->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (strip->frame >= strip->valueD) {
            strip->valueC -= strip->stepD;
            strip->stepD += strip->stepD >> 5;
            if (strip->valueC < 2) {
                strip->valueC = 2;
            }
            strip->x += strip->stepC;
            strip->stepC += strip->stepC >> 5;
        }
        strip->frame++;
    }
}

/* WHAT IT DOES: Draws one blue strip of light at the attacker.
 * HOW: Two upright shaded quads that are added to the picture: one from the ground up to its
 *      height, brighter at the top, and one 500 units above it that fades to nothing. When its
 *      own time has come, it gets narrower, faster and faster, down to 2 units. It ends after
 *      frame 26. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00446120 ff7 DrawAireTamBlueLight */
void DrawAireTamBlueLight(void)
{
    int ownUnused;
    int lowerLeft[4];
    ShownEffectTask *strip;
    int lowerRight[4];
    s16 ownTopRight[2];
    s16 topRightZ;
    int topLeftCornerRoom[4];
    s16 myTopLeft[2];
    s16 upperLeftZ;
    int theTopRightCorner[4];
    int oneScreenDepth;
    s16 ownLowerRightPoint[2];
    s16 ground_right_z_var;
    int unusedWord;
    s16 myGroundLeft[2];
    s16 thisGroundLeftZ;
    int notUsed;
    s16 middleRight[2];
    s16 middleRightZ;
    int middleLeftCornerNow[4];
    s16 middleLeftNow[2];
    s16 middleLeftZ;
    int middleRightCorner[4];
    PsxShadedQuad *lowerPacket;
    int rawDepth;
    PsxShadedQuad *thisUpperPacket;
    int spareVar;

    strip = (ShownEffectTask *)&effectTasks[currentEffectTask];
    myTopLeft[0] = strip->x - (strip->valueC >> 1);
    myGroundLeft[0] = myTopLeft[0];
    middleLeftNow[0] = myGroundLeft[0];
    ownTopRight[0] = strip->x + (strip->valueC >> 1);
    ownLowerRightPoint[0] = ownTopRight[0];
    middleRight[0] = ownLowerRightPoint[0];
    middleRight[1] = strip->y;
    middleLeftNow[1] = middleRight[1];
    ownLowerRightPoint[1] = 0;
    myGroundLeft[1] = ownLowerRightPoint[1];
    ownTopRight[1] = strip->y - 500;
    myTopLeft[1] = ownTopRight[1];
    topRightZ = strip->z;
    upperLeftZ = topRightZ;
    ground_right_z_var = upperLeftZ;
    thisGroundLeftZ = ground_right_z_var;
    middleRightZ = thisGroundLeftZ;
    middleLeftZ = middleRightZ;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    lowerPacket = GetPrimitiveBuffer();
    thisUpperPacket = (PsxShadedQuad *)((int)lowerPacket + 36);
    GteLoadVertices((ScratchCorners *)middleLeftNow, (TracedPoint *)middleRight, (TracedPoint *)myGroundLeft);
    GteTransformTriangle();
    GteStoreVertexDepth(&rawDepth);
    ReadClipCorner(0, (int)middleLeftCornerNow);
    ReadClipCorner(1, (int)middleRightCorner);
    ReadClipCorner(2, (int)lowerLeft);
    oneScreenDepth = rawDepth >> 2;
    if (oneScreenDepth > 0) {
        GteLoadVertices((ScratchCorners *)ownLowerRightPoint, (TracedPoint *)myTopLeft, (TracedPoint *)ownTopRight);
        GteTransformTriangle();
        ReadClipCorner(0, (int)lowerRight);
        ReadClipCorner(1, (int)topLeftCornerRoom);
        ReadClipCorner(2, (int)theTopRightCorner);
        lowerPacket->colour0 = 0xb07070;
        lowerPacket->colour1 = 0xb07070;
        lowerPacket->colour2 = 0x603030;
        lowerPacket->colour3 = 0x603030;
        thisUpperPacket->colour0 = 0;
        thisUpperPacket->colour1 = 0;
        thisUpperPacket->colour2 = 0xb07070;
        thisUpperPacket->colour3 = 0xb07070;
        lowerPacket->tag = lowerPacket->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)lowerPacket + 7) = 58;
        StoreClipCorner(0, (int)middleLeftCornerNow);
        StoreClipCorner(1, (int)middleRightCorner);
        StoreClipCorner(2, (int)lowerLeft);
        StoreClipCorner(3, (int)lowerRight);
        DrawPsxPrimitive((PsxPacket *)lowerPacket);
        StoreClipCorner(0, (int)topLeftCornerRoom);
        StoreClipCorner(1, (int)theTopRightCorner);
        StoreClipCorner(2, (int)middleLeftCornerNow);
        StoreClipCorner(3, (int)middleRightCorner);
        thisUpperPacket->tag = thisUpperPacket->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)thisUpperPacket + 7) = 58;
        DrawPsxPrimitive((PsxPacket *)thisUpperPacket);
    }
    effectPacketPointer = (PsxTexturedPacket *)thisUpperPacket;
    if (strip->frame >= 26) {
        strip->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (strip->frame >= strip->valueD) {
            strip->valueC -= strip->stepD;
            strip->stepD += strip->stepD >> 5;
            if (strip->valueC < 2) {
                strip->valueC = 2;
            }
        }
        strip->frame++;
    }
}

/* WHAT IT DOES: Draws one white strip of light at the attacker.
 * HOW: Two upright shaded quads that are added to the picture: one from the ground up to its
 *      height, brighter at the top, and one 400 units above it that fades to nothing. When its
 *      own time has come, it gets narrower, faster and faster, down to 2 units. It ends after
 *      frame 30. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004464DB ff7 DrawAireTamWhiteLight */
void DrawAireTamWhiteLight(void)
{
    int ownUnused;
    int lowerLeft[4];
    ShownEffectTask *strip;
    int lowerRight[4];
    s16 ownTopRight[2];
    s16 topRightZ;
    int topLeftCornerRoom[4];
    s16 myTopLeft[2];
    s16 upperLeftZ;
    int theTopRightCorner[4];
    int oneScreenDepth;
    s16 ownLowerRightPoint[2];
    s16 ground_right_z_var;
    int unusedWord;
    s16 myGroundLeft[2];
    s16 thisGroundLeftZ;
    int notUsed;
    s16 middleRight[2];
    s16 middleRightZ;
    int middleLeftCornerNow[4];
    s16 middleLeftNow[2];
    s16 middleLeftZ;
    int middleRightCorner[4];
    PsxShadedQuad *lowerPacket;
    int rawDepth;
    PsxShadedQuad *thisUpperPacket;
    int spareVar;

    strip = (ShownEffectTask *)&effectTasks[currentEffectTask];
    myTopLeft[0] = strip->x - (strip->valueC >> 1);
    myGroundLeft[0] = myTopLeft[0];
    middleLeftNow[0] = myGroundLeft[0];
    ownTopRight[0] = strip->x + (strip->valueC >> 1);
    ownLowerRightPoint[0] = ownTopRight[0];
    middleRight[0] = ownLowerRightPoint[0];
    middleRight[1] = strip->y;
    middleLeftNow[1] = middleRight[1];
    ownLowerRightPoint[1] = 0;
    myGroundLeft[1] = ownLowerRightPoint[1];
    ownTopRight[1] = strip->y - 400;
    myTopLeft[1] = ownTopRight[1];
    topRightZ = strip->z;
    upperLeftZ = topRightZ;
    ground_right_z_var = upperLeftZ;
    thisGroundLeftZ = ground_right_z_var;
    middleRightZ = thisGroundLeftZ;
    middleLeftZ = middleRightZ;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    lowerPacket = GetPrimitiveBuffer();
    thisUpperPacket = (PsxShadedQuad *)((int)lowerPacket + 36);
    GteLoadVertices((ScratchCorners *)middleLeftNow, (TracedPoint *)middleRight, (TracedPoint *)myGroundLeft);
    GteTransformTriangle();
    GteStoreVertexDepth(&rawDepth);
    ReadClipCorner(0, (int)middleLeftCornerNow);
    ReadClipCorner(1, (int)middleRightCorner);
    ReadClipCorner(2, (int)lowerLeft);
    oneScreenDepth = rawDepth >> 2;
    if (oneScreenDepth > 0) {
        GteLoadVertices((ScratchCorners *)ownLowerRightPoint, (TracedPoint *)myTopLeft, (TracedPoint *)ownTopRight);
        GteTransformTriangle();
        ReadClipCorner(0, (int)lowerRight);
        ReadClipCorner(1, (int)topLeftCornerRoom);
        ReadClipCorner(2, (int)theTopRightCorner);
        lowerPacket->colour0 = 0xb0b0b0;
        lowerPacket->colour1 = 0xb0b0b0;
        lowerPacket->colour2 = 0x707070;
        lowerPacket->colour3 = 0x707070;
        thisUpperPacket->colour0 = 0;
        thisUpperPacket->colour1 = 0;
        thisUpperPacket->colour2 = 0xb0b0b0;
        thisUpperPacket->colour3 = 0xb0b0b0;
        lowerPacket->tag = lowerPacket->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)lowerPacket + 7) = 58;
        StoreClipCorner(0, (int)middleLeftCornerNow);
        StoreClipCorner(1, (int)middleRightCorner);
        StoreClipCorner(2, (int)lowerLeft);
        StoreClipCorner(3, (int)lowerRight);
        DrawPsxPrimitive((PsxPacket *)lowerPacket);
        StoreClipCorner(0, (int)topLeftCornerRoom);
        StoreClipCorner(1, (int)theTopRightCorner);
        StoreClipCorner(2, (int)middleLeftCornerNow);
        StoreClipCorner(3, (int)middleRightCorner);
        thisUpperPacket->tag = thisUpperPacket->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)thisUpperPacket + 7) = 58;
        DrawPsxPrimitive((PsxPacket *)thisUpperPacket);
    }
    effectPacketPointer = (PsxTexturedPacket *)thisUpperPacket;
    if (strip->frame >= 30) {
        strip->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (strip->frame >= strip->valueD) {
            strip->valueC -= strip->stepD;
            strip->stepD += strip->stepD >> 4;
            if (strip->valueC < 2) {
                strip->valueC = 2;
            }
        }
        strip->frame++;
    }
}

/* WHAT IT DOES: Runs the electric sparks on the side of negative x.
 * HOW: Draws the sparks that are in use, moves them, slows them by an eighth a frame and frees
 *      them after 8 pictures. From frame 32 to 111 two new ones a frame start at the ninth body
 *      part of the attacker and two at the eleventh, at random places around them, and fly
 *      toward negative x and down. All stand at the depth of the attacker: the random depth is
 *      written to the place, which is then replaced, and not to the shift it is worked out
 *      from. Ends after frame 118. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00446896 ff7 RunAireTamMinusSparks */
void RunAireTamMinusSparks(void)
{
    int turnMatrix[8];
    EffectTask *running;
    int newCount;
    int randomNow;
    int thisBaseSize;
    int theSlot;
    int depthShift;
    AireTamMinusSpark *sparkListKept;
    int i;
    int notUsed;
    s16 secondPlace[4];
    s16 thisFirstPart[4];
    s16 curAngles[2];
    s16 turnZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    running = &effectTasks[currentEffectTask];
    sparkListKept = (AireTamMinusSpark *)(running->target * 0x960 + (int)aireTamParticles);
    GetActorBonePosition(aireTamUser, 8, (PointWork *)thisFirstPart);
    GetActorBonePosition(aireTamUser, 10, (PointWork *)secondPlace);
    curAngles[0] = 0;
    curAngles[1] = 0x800;
    turnZ = 0;
    aireTamMinusSparkAnimation = GetSecondOfSet(0, aireTamSet);
    aireTamMinusSparkTexture = GetSpriteOfSet(0, aireTamSet);
    for (i = 0; i < 100; i++) {
        if (sparkListKept[i].inUse) {
            aireTamMinusSparkFrame = sparkListKept[i].frame;
            depthShift = sparkListKept[i].depthShift;
            if (depthShift & 1) {
                sparkListKept[i].z = aireTamUserZ + depthShift;
            } else {
                sparkListKept[i].z = aireTamUserZ - depthShift;
            }
            PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
            scaleZ = sparkListKept[i].size;
            curScaleY = scaleZ;
            scaleX = curScaleY;
            PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
            PlaceScaledBillboard((EffectScratchVector *)((int)sparkListKept + i * 24 + 4), sparkListKept[i].size, -(sparkListKept[i].size >> 3));
            effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&aireTamMinusSparkAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
            if (!battlePaused) {
                sparkListKept[i].x += sparkListKept[i].stepX;
                sparkListKept[i].y += sparkListKept[i].stepY;
                sparkListKept[i].stepX -= sparkListKept[i].stepX >> 3;
                sparkListKept[i].stepY -= sparkListKept[i].stepY >> 3;
                if (sparkListKept[i].frame >= 7) {
                    sparkListKept[i].inUse = 0;
                }
                sparkListKept[i].frame++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (running->frame >= 118) {
            running->state = 0xffff;
        }
        if (running->frame >= 32 && running->frame <= 111) {
            thisBaseSize = 0x1900;
            newCount = running->frame >> 4;
            if (!newCount) {
                newCount = 1;
            }
            if (newCount >= 2) {
                newCount = 2;
            }
            for (i = 0; i < newCount; i++) {
                for (theSlot = 0; theSlot < 100 && sparkListKept[theSlot].inUse; theSlot++) {
                }
                if (theSlot >= 100) {
                    break;
                }
                sparkListKept[theSlot].inUse = 1;
                sparkListKept[theSlot].frame = 0;
                sparkListKept[theSlot].x = thisFirstPart[0] - (rand() % 0x44c - 700);
                sparkListKept[theSlot].y = thisFirstPart[1] + rand() % 0x578 + (-900);
                sparkListKept[theSlot].z = rand() % 1000 + 700;
                sparkListKept[theSlot].stepX = -(rand() % 55 + 30);
                sparkListKept[theSlot].stepY = rand() % 40 + 28;
                randomNow = rand() % 0xb00 + 0xb00;
                sparkListKept[theSlot].size = thisBaseSize * randomNow >> 12;
            }
            for (i = 0; i < newCount; i++) {
                for (theSlot = 0; theSlot < 100 && sparkListKept[theSlot].inUse; theSlot++) {
                }
                if (theSlot >= 100) {
                    break;
                }
                sparkListKept[theSlot].inUse = 1;
                sparkListKept[theSlot].frame = 0;
                sparkListKept[theSlot].x = secondPlace[0] - (rand() % 0x834 - 0x514) + 700;
                sparkListKept[theSlot].y = secondPlace[1] + rand() % 0x4b0 + (-600);
                sparkListKept[theSlot].z = rand() % 900 + 700;
                sparkListKept[theSlot].stepX = -(rand() % 105 + 60);
                sparkListKept[theSlot].stepY = rand() % 40 + 28;
                randomNow = rand() % 0x800 + 0xa00;
                sparkListKept[theSlot].size = thisBaseSize * randomNow >> 12;
            }
        }
        running->frame++;
    }
}

/* WHAT IT DOES: Runs the electric sparks on the side of positive x.
 * HOW: Draws the sparks that are in use, moves them, slows them by an eighth a frame and frees
 *      them after 8 pictures. From frame 32 to 111 two new ones a frame start at the 22nd body
 *      part of the attacker and two at the 24th, at random places around them, and fly toward
 *      positive x and down. All stand at the depth of the attacker: the random depth is written
 *      to the place, which is then replaced, and not to the shift it is worked out from. Ends
 *      after frame 118. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00446E9B ff7 RunAireTamPlusSparks */
void RunAireTamPlusSparks(void)
{
    EffectTask *running;
    int newCount;
    int randomNow;
    int thisBaseSize;
    int theSlot;
    int depthShift;
    AireTamPlusSpark *sparkListKept;
    int i;
    int notUsed;
    s16 secondPlace[4];
    s16 firstPart[4];

    running = &effectTasks[currentEffectTask];
    sparkListKept = (AireTamPlusSpark *)(running->target * 0x960 + (int)aireTamParticles);
    GetActorBonePosition(aireTamUser, 21, (PointWork *)firstPart);
    GetActorBonePosition(aireTamUser, 23, (PointWork *)secondPlace);
    aireTamPlusSparkAnimation = GetSecondOfSet(0, aireTamSet);
    aireTamPlusSparkTexture = GetSpriteOfSet(0, aireTamSet);
    for (i = 0; i < 100; i++) {
        if (sparkListKept[i].inUse) {
            aireTamPlusSparkFrame = sparkListKept[i].frame;
            depthShift = sparkListKept[i].depthShift;
            if (depthShift & 1) {
                sparkListKept[i].z = aireTamUserZ + depthShift;
            } else {
                sparkListKept[i].z = aireTamUserZ - depthShift;
            }
            PlaceScaledBillboard((EffectScratchVector *)((int)sparkListKept + i * 24 + 4), sparkListKept[i].size, -(sparkListKept[i].size >> 3));
            effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&aireTamPlusSparkAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
            if (!battlePaused) {
                sparkListKept[i].x += sparkListKept[i].stepX;
                sparkListKept[i].y += sparkListKept[i].stepY;
                sparkListKept[i].stepX -= sparkListKept[i].stepX >> 3;
                sparkListKept[i].stepY -= sparkListKept[i].stepY >> 3;
                if (sparkListKept[i].frame >= 7) {
                    sparkListKept[i].inUse = 0;
                }
                sparkListKept[i].frame++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (running->frame >= 118) {
            running->state = 0xffff;
        }
        if (running->frame >= 32 && running->frame <= 111) {
            thisBaseSize = 0x1900;
            newCount = running->frame >> 4;
            if (!newCount) {
                newCount = 1;
            }
            if (newCount >= 2) {
                newCount = 2;
            }
            for (i = 0; i < newCount; i++) {
                for (theSlot = 0; theSlot < 100 && sparkListKept[theSlot].inUse; theSlot++) {
                }
                if (theSlot >= 100) {
                    break;
                }
                sparkListKept[theSlot].inUse = 1;
                sparkListKept[theSlot].frame = 0;
                sparkListKept[theSlot].x = firstPart[0] + rand() % 0x44c + (-700);
                sparkListKept[theSlot].y = firstPart[1] + rand() % 0x578 + (-900);
                sparkListKept[theSlot].z = rand() % 1000 + 700;
                sparkListKept[theSlot].stepX = rand() % 55 + 30;
                sparkListKept[theSlot].stepY = rand() % 40 + 28;
                randomNow = rand() % 0xb00 + 0xb00;
                sparkListKept[theSlot].size = thisBaseSize * randomNow >> 12;
            }
            for (i = 0; i < newCount; i++) {
                for (theSlot = 0; theSlot < 100 && sparkListKept[theSlot].inUse; theSlot++) {
                }
                if (theSlot >= 100) {
                    break;
                }
                sparkListKept[theSlot].inUse = 1;
                sparkListKept[theSlot].frame = 0;
                sparkListKept[theSlot].x = secondPlace[0] + rand() % 0x834 + (-0x7d0);
                sparkListKept[theSlot].y = secondPlace[1] + rand() % 0x4b0 + (-600);
                sparkListKept[theSlot].z = rand() % 900 + 700;
                sparkListKept[theSlot].stepX = rand() % 105 + 60;
                sparkListKept[theSlot].stepY = rand() % 40 + 28;
                randomNow = rand() % 0x800 + 0xa00;
                sparkListKept[theSlot].size = thisBaseSize * randomNow >> 12;
            }
        }
        running->frame++;
    }
}

/* WHAT IT DOES: Runs the smoke that comes out on both sides.
 * HOW: Draws the puffs that are in use, moves them, slows them by a sixteenth a frame and frees
 *      them after 16 pictures. From frame 1 to 76 one to three new puffs a frame start on each
 *      side, 400 to 3000 units from the middle of the stage and 400 above the middle of the
 *      attacker, and fly outward and down. Ends after frame 91. Nothing moves while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00447445 ff7 RunAireTamSmoke */
void RunAireTamSmoke(void)
{
    EffectTask *running;
    int newCount;
    int ownRandom;
    int baseSize;
    int slot;
    int thisUnused;
    AireTamSmokePuff *curPuffs;
    int ownI;
    int unused;

    running = &effectTasks[currentEffectTask];
    curPuffs = (AireTamSmokePuff *)(running->target * 0x960 + (int)aireTamParticles);
    aireTamSmokeAnimation = GetSecondOfSet(1, aireTamSet);
    aireTamSmokeTexture = GetSpriteOfSet(1, aireTamSet);
    for (ownI = 0; ownI < 100; ownI++) {
        if (curPuffs[ownI].inUse) {
            aireTamSmokeFrame = curPuffs[ownI].frame;
            PlaceScaledBillboard((EffectScratchVector *)((int)curPuffs + ownI * 24 + 4), curPuffs[ownI].size, -(curPuffs[ownI].size >> 3));
            effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&aireTamSmokeAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
            if (!battlePaused) {
                curPuffs[ownI].x += curPuffs[ownI].stepX;
                curPuffs[ownI].y += curPuffs[ownI].stepY;
                curPuffs[ownI].z += curPuffs[ownI].stepZ;
                curPuffs[ownI].stepX -= curPuffs[ownI].stepX >> 4;
                curPuffs[ownI].stepY -= curPuffs[ownI].stepY >> 4;
                curPuffs[ownI].stepZ -= curPuffs[ownI].stepZ >> 4;
                if (curPuffs[ownI].frame >= 15) {
                    curPuffs[ownI].inUse = 0;
                }
                curPuffs[ownI].frame++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (running->frame >= 91) {
            running->state = 0xffff;
        }
        if (running->frame >= 1 && running->frame <= 76) {
            baseSize = 0x1900;
            newCount = running->frame >> 3;
            if (!newCount) {
                newCount = 1;
            }
            if (newCount >= 3) {
                newCount = 3;
            }
            for (ownI = 0; ownI < newCount; ownI++) {
                for (slot = 0; slot < 100 && curPuffs[slot].inUse; slot++) {
                }
                if (slot >= 100) {
                    break;
                }
                curPuffs[slot].inUse = 1;
                curPuffs[slot].frame = 0;
                curPuffs[slot].x = rand() % 0xa28 + 400;
                curPuffs[slot].y = aireTamUserY - 400;
                curPuffs[slot].z = aireTamUserZ + rand() % 300 + (-150);
                curPuffs[slot].stepX = rand() % 55 + 30;
                curPuffs[slot].stepY = rand() % 80 + 160;
                curPuffs[slot].stepZ = -(rand() % 60 + 20);
                ownRandom = rand() % 0x800 + 0xb00;
                curPuffs[slot].size = baseSize * ownRandom >> 12;
            }
            for (ownI = 0; ownI < newCount; ownI++) {
                for (slot = 0; slot < 100 && curPuffs[slot].inUse; slot++) {
                }
                if (slot >= 100) {
                    break;
                }
                curPuffs[slot].inUse = 1;
                curPuffs[slot].frame = 0;
                curPuffs[slot].x = -(rand() % 0xa28 + 400);
                curPuffs[slot].y = aireTamUserY - 400;
                curPuffs[slot].z = aireTamUserZ - (rand() % 300 - 150);
                curPuffs[slot].stepX = -(rand() % 55 + 30);
                curPuffs[slot].stepY = rand() % 80 + 160;
                curPuffs[slot].stepZ = rand() % 60 + 20;
                ownRandom = rand() % 0x800 + 0xb00;
                curPuffs[slot].size = baseSize * ownRandom >> 12;
            }
        }
        running->frame++;
    }
}
