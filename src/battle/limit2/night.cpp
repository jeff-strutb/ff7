#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of Nightmare into the battle's drawings, unless
 *      they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004615D0 ff7 LoadNightmareDrawings */
void LoadNightmareDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !nightmareDrawings) {
        setSize = 8;
        fileTable = nightmareFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("limit2/night", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&nightmareDrawings, (void *)owner);
    }
}

/* WHAT IT DOES: Starts the effect of Nightmare, the attack that brings ghosts and a dark whirl
 *      over one enemy.
 * HOW: Loads the drawings, then starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x00461660 ff7 StartNightmare */
int StartNightmare(int targetMask, int actor)
{
    LoadNightmareDrawings();
    StartNightmareTasks(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of Nightmare and notes the attacker and the target.
 * HOW: One task changes the packet buffer of the effects each frame. The target is the lowest
 *      actor in the mask.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0046167C ff7 StartNightmareTasks */
void StartNightmareTasks(int targetMask, int actor)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    nightmareTargetMask = targetMask;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targetMask & 1 << slot) {
            found++;
            if (found == 1) {
                nightmareTarget = slot;
            }
        }
    }
    nightmareActor = actor;
    StartEffectTask((int)SetUpNightmare);
}

/* WHAT IT DOES: Task that sets Nightmare up in one frame and starts the task that runs it.
 * HOW: Ends itself, puts the next task at the middle of the target's body with the size of the
 *      body plus 432, 1900 at the most, and lays the picture of the wind round the model of the
 *      whirl.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00461717 ff7 SetUpNightmare */
void SetUpNightmare(void)
{
    ShownEffectTask *task;
    EffectScratchWork *work;
    int size;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunNightmare)];
    GetActorBonePosition(nightmareTarget, battleActorStates[nightmareTarget].centerPart, (PointWork *)((int)task + 4));
    size = battleActorStates[nightmareTarget].bodyRadius + 432;
    if (size > 0x76c) {
        size = 0x76c;
    }
    task->valueD = size;
    work = (EffectScratchWork *)GetScratchpad(0);
    work->x = (int)nightmareWhirlModel;
    PrepareNightmareWind((NightmareWindWork *)work);
}

/* WHAT IT DOES: Lays the picture of the wind round the model of the whirl of Nightmare.
 * HOW: The faces stand after the points; the length word at the start of the model tells where.
 *      The upper half of the first face word is the texture page.
 * Entry: the work area with the model.
 * Exit: the packet word of the work area, which nothing uses. */
/* @implements 0x004617D9 ff7 PrepareNightmareWind */
int PrepareNightmareWind(NightmareWindWork *work)
{
    int points;
    int *faces;

    points = (int)work->model + 4;
    faces = (int *)(points + *work->model);
    work->textureBits = *faces & ~0xffff;
    faces++;
    faces = MapNightmareWindFaces(work, points, faces);
    return work->packet;
}

/* WHAT IT DOES: Gives every face of the whirl of Nightmare its strip of the picture of the
 *      wind, so that the picture goes once round.
 * HOW: The model has two rows of faces with as many in each; a face whose middle lies higher
 *      than 555 is in the upper row. In each row the faces are sorted by the angle of their
 *      middle round the axis and the 256 columns of the picture are dealt out from the right
 *      edge in equal strips; the last strips take one column more when the division leaves a
 *      rest. The rows of the picture go from 128 to 192 above and from 192 to 255 below.
 * Entry: the work area, the points and the list of faces, with the number of faces first.
 * Exit: the start of the first face; the texture places of all faces are set. */
/* @implements 0x00461831 ff7 MapNightmareWindFaces */
int *MapNightmareWindFaces(NightmareWindWork *work, int points, int *faces)
{
    int myFaceCount;
    int oneSpareColumns;
    int lowerCountHere;
    int rowLength;
    int ownUpperCount;
    int indexCur;
    PsxShortVector *point;
    int middleZ;
    int middleY;
    int upperFace;
    NightmareWindFace *face;

    work->startDirectionX = 0;
    work->startDirectionY = 0;
    work->startDirectionZ = -0x1000;
    myFaceCount = *faces;
    ownUpperCount = 0;
    lowerCountHere = 0;
    face = (NightmareWindFace *)((int)faces + 4);
    for (indexCur = 0; indexCur < myFaceCount; indexCur++, face++) {
        point = (PsxShortVector *)(points + face->corner0);
        upperFace = point->x;
        middleY = point->y;
        middleZ = point->z;
        point = (PsxShortVector *)(points + face->corner1);
        upperFace += point->x;
        middleY += point->y;
        middleZ += point->z;
        point = (PsxShortVector *)(points + face->corner2);
        upperFace += point->x;
        middleY += point->y;
        middleZ += point->z;
        point = (PsxShortVector *)(points + face->corner3);
        upperFace += point->x;
        middleY += point->y;
        middleZ += point->z;
        face->u3 = 0;
        face->u2 = 0;
        face->u1 = 0;
        face->u0 = 0;
        upperFace /= 4;
        middleY /= 4;
        middleZ /= 4;
        work->faceDirectionX = upperFace;
        work->faceDirectionY = 0;
        work->faceDirectionZ = middleZ;
        PsxVectorNormal((EffectScratchWork *)((int)work + 168), (EffectScratchWork *)((int)work + 168));
        rowLength = AngleBetweenVectors((ScaleWork *)((int)work + 152), (ScaleWork *)((int)work + 168), (EffectScratchWork *)((int)work + 184));
        if (work->axisY > 0) {
            rowLength = 0x1000 - rowLength;
        }
        if (middleY < -555) {
            *(s16 *)((char *)nightmareUpperOrder + ownUpperCount * 4) = rowLength;
            *(u8 *)((char *)nightmareUpperOrder + ownUpperCount * 4 + 2) = indexCur;
            *(u8 *)((char *)nightmareUpperOrder + ownUpperCount * 4 + 3) = 1;
            ownUpperCount++;
        } else {
            *(s16 *)((char *)nightmareLowerOrder + lowerCountHere * 4) = rowLength;
            *(u8 *)((char *)nightmareLowerOrder + lowerCountHere * 4 + 2) = indexCur;
            *(u8 *)((char *)nightmareLowerOrder + lowerCountHere * 4 + 3) = 0;
            lowerCountHere++;
        }
    }
    rowLength = myFaceCount / 2;
    for (indexCur = 0; indexCur < rowLength - 1; indexCur++) {
        for (ownUpperCount = indexCur + 1; ownUpperCount < rowLength; ownUpperCount++) {
            if (*(s16 *)((char *)nightmareUpperOrder + indexCur * 4) > *(s16 *)((char *)nightmareUpperOrder + ownUpperCount * 4)) {
                lowerCountHere = nightmareUpperOrder[indexCur];
                nightmareUpperOrder[indexCur] = nightmareUpperOrder[ownUpperCount];
                nightmareUpperOrder[ownUpperCount] = lowerCountHere;
            }
            if (*(s16 *)((char *)nightmareLowerOrder + indexCur * 4) > *(s16 *)((char *)nightmareLowerOrder + ownUpperCount * 4)) {
                lowerCountHere = nightmareLowerOrder[indexCur];
                nightmareLowerOrder[indexCur] = nightmareLowerOrder[ownUpperCount];
                nightmareLowerOrder[ownUpperCount] = lowerCountHere;
            }
        }
    }
    ownUpperCount = 255;
    oneSpareColumns = 256 % rowLength;
    face = (NightmareWindFace *)((int)faces + 4);
    for (indexCur = 0; indexCur < rowLength; indexCur++) {
        upperFace = *(u8 *)((char *)nightmareUpperOrder + indexCur * 4 + 2);
        middleY = *(u8 *)((char *)nightmareLowerOrder + indexCur * 4 + 2);
        if (indexCur < rowLength - oneSpareColumns) {
            lowerCountHere = ownUpperCount - 256 / rowLength;
        } else {
            lowerCountHere = ownUpperCount - 256 / rowLength - 1;
            if (lowerCountHere < 0) {
                lowerCountHere = 0;
            }
        }
        face[upperFace].u2 = lowerCountHere;
        face[upperFace].u0 = lowerCountHere;
        face[upperFace].u3 = ownUpperCount;
        face[upperFace].u1 = ownUpperCount;
        face[upperFace].v1 = 192;
        face[upperFace].v0 = 192;
        face[upperFace].v3 = 128;
        face[upperFace].v2 = 128;
        face[middleY].u2 = ownUpperCount;
        face[middleY].u0 = ownUpperCount;
        face[middleY].u3 = lowerCountHere;
        face[middleY].u1 = lowerCountHere;
        face[middleY].v1 = 192;
        face[middleY].v0 = 192;
        face[middleY].v3 = 255;
        face[middleY].v2 = 255;
        ownUpperCount = lowerCountHere;
    }
    return (int *)face;
}

/* WHAT IT DOES: Task that runs Nightmare from the darkening of the stage to its end.
 * HOW: The stage goes dark over 6 frames and gets its light back from frame 77. On frame 13 the
 *      screen turns white for a moment. Frame 21: the whirl. Frames 36 to 56: two sparks a frame
 *      round the target. Frames 50 to 64: on every second one a coloured streak. Frame 60: four
 *      ghosts with trails of eight places. The target shows the hit on frame 65; the task ends at
 *      85.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00461D3F ff7 RunNightmare */
void RunNightmare(void)
{
    ShownEffectTask *task;
    MovingEffectTask *started;
    int part;
    int baseSize;
    int thisReach;
    int thisIndex;
    s16 fadeLevel;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame >= 13 && task->frame < 21) {
            if (task->frame == 13) {
                FadeScreenToWhite(1);
            }
            if (task->frame == 15) {
                FadeScreenFromWhite(2);
            }
        }
        if (task->frame == 21) {
            started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateNightmareWhirl)];
            *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)task + 4);
            started->y = 0;
            started->stepX = 0;
            started->stepY = 288;
            started->stepZ = (task->valueD << 12) / 655;
            started->valueB = (started->stepZ >> 1) / 22;
            started->valueC = 0;
            started->stepC = started->stepZ / 3 * 2 / 22;
        }
        if (task->frame >= 36 && task->frame <= 56) {
            baseSize = task->valueD / 3 * 2;
            thisReach = baseSize;
            if (baseSize > 0x4f2) {
                baseSize = 0x4f2;
            }
            baseSize = (baseSize << 12) / 256;
            for (thisIndex = 0; thisIndex < 2; thisIndex++) {
                started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateNightmareSpark)];
                *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)task + 4);
                started->x += rand() % (thisReach * 2) - thisReach;
                started->y += rand() % (thisReach * 2) - thisReach;
                started->z += rand() % (thisReach * 2) - thisReach;
                part = rand() % 0x900 + 0x600;
                started->valueD = baseSize * part >> 12;
                started->stepD = rand() % 3 * 64;
            }
        }
        if (task->frame >= 50 && (task->frame <= 64 && task->frame & 1)) {
            started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateNightmareStreak)];
            *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)task + 4);
            started->stepX = rand() % 0x1000;
            started->stepY = rand() % 170 + 128;
            if (started->stepX & 1) {
                started->stepY = -started->stepY;
            }
            started->stepZ = rand() % 0x400 - 512;
            started->valueC = (task->frame * 700 & 0xfff) + rand() % 500;
            baseSize = (task->valueD << 12) / 0x546;
            part = rand() % 0x600 + 0xb00;
            started->valueD = baseSize * part >> 12;
            started->stepD = baseSize >> 4;
            started->target = rand() % 9 + 17;
        }
        if (task->frame == 60) {
            thisReach = task->valueD + (task->valueD >> 1);
            for (thisIndex = 0; thisIndex < 4; thisIndex++) {
                started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateNightmareGhost)];
                *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)task + 4);
                started->y = 0xff94;
                started->valueA = rand() % 8 + thisIndex;
                started->stepX = rand() % 0x1000;
                started->stepY = rand() % 120 + 70;
                if (started->stepX & 1) {
                    started->stepY = -started->stepY;
                }
                started->stepZ = thisReach + rand() % 200;
                started->valueD = 0x1851;
                started->stepD = -(rand() % 50 + 28);
                started->target = thisIndex;
                started->otherActor = 0;
                nightmareTrails[thisIndex].placeCount = 0;
                nightmareTrails[thisIndex].oldestPlace = 0;
                nightmareTrails[thisIndex].nextPlace = 0;
                nightmareTrails[thisIndex].placeLimit = 8;
                nightmareTrails[thisIndex].newestPlace = -1;
            }
        }
        if (task->frame == 50) {
            PlayEffectSound(40, GetSoundPan((EffectScratchVector *)((int)task + 4)), 362);
        } else if (task->frame == 60) {
            PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)task + 4)), 379);
        } else if (task->frame == 85) {
            PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)task + 4)), 0);
        }
        if (task->frame < 6) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            fadeLevel = task->frame * 341;
        } else if (task->frame >= 77) {
            fadeLevel = 0x800 - (task->frame - 77) * 256;
        } else {
            fadeLevel = 0x800;
        }
        if (task->frame == 65) {
            ShowTargetHit(nightmareTarget);
        }
        if (task->frame >= 85) {
            fadeLevel = 0;
            task->state = 0xffff;
        }
        stageFadeLevel = fadeLevel;
        task->frame++;
    }
}

/* WHAT IT DOES: Flies one ghost of Nightmare round a centre that rises, and draws it with its
 *      trail.
 * HOW: The task waits for its delay first. The place is put into a ring of eight, and two of
 *      the last places give the direction that the ghost is turned to. The brightness goes up
 *      for 4 frames and down from frame 20. The trail is one picture of smoke for each place in
 *      the ring. The slot is freed at frame 28.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004623CF ff7 UpdateNightmareGhost */
void UpdateNightmareGhost(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *task;
    s16 cur_place[2];
    s16 flightZHere;
    int *trailHere;
    int flatX;
    int headingY;
    int ownFlatZ;
    int notUsed;
    NightmareTrailPlace *trailPlaces;
    int curAngle;
    int thePreviousPlace;
    int newestPlace;
    s16 thisTurn[2];
    s16 leanZ;
    int tiltMatrixHere[8];
    int myAxisX;
    int oneAxisY;
    int axis_z_held;
    int unused;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    u8 oneLight;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    trailHere = (int *)(task->target * 104 + (int)&nightmareTrails[0].nextPlace);
    trailPlaces = (NightmareTrailPlace *)(task->target * 160 + (int)nightmareTrailPlaces);
    if (task->otherActor < task->valueA) {
        if (!battlePaused) {
            task->otherActor++;
        }
    } else {
        thisTurn[0] = 0;
        thisTurn[1] = task->stepX;
        leanZ = 0;
        PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
        cur_place[0] = 0;
        cur_place[1] = 0;
        flightZHere = -task->stepZ;
        PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)cur_place, (PointWork *)cur_place);
        cur_place[0] += task->x;
        cur_place[1] += task->y;
        flightZHere += task->z;
        if (!battlePaused) {
            *(Block8 *)((char *)trailPlaces + *trailHere * 8) = *(Block8 *)cur_place;
            AddNightmareTrailPlace(trailHere, (EffectScratchVector *)(*trailHere * 8 + (int)trailPlaces));
        }
        if (!task->frame) {
            if (!battlePaused) {
                task->frame++;
                task->stepX += task->stepY;
            }
        } else {
            newestPlace = trailHere[4];
            thePreviousPlace = trailHere[5];
            flatX = trailPlaces[newestPlace].x - trailPlaces[thePreviousPlace].x;
            headingY = 0;
            ownFlatZ = trailPlaces[newestPlace].z - trailPlaces[thePreviousPlace].z;
            PsxVectorNormal((EffectScratchWork *)&flatX, (EffectScratchWork *)&flatX);
            curAngle = AngleBetweenVectors((ScaleWork *)nightmareGhostForward, (ScaleWork *)&flatX, (EffectScratchWork *)&myAxisX);
            BuildAxisAngleMatrix(curAngle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)&myAxisX);
            myAxisX = trailPlaces[newestPlace].x - trailPlaces[thePreviousPlace].x;
            oneAxisY = trailPlaces[newestPlace].y - trailPlaces[thePreviousPlace].y;
            axis_z_held = trailPlaces[newestPlace].z - trailPlaces[thePreviousPlace].z;
            PsxVectorNormal((EffectScratchWork *)&myAxisX, (EffectScratchWork *)&myAxisX);
            curAngle = AngleBetweenVectors((ScaleWork *)&flatX, (ScaleWork *)&myAxisX, (EffectScratchWork *)&myAxisX);
            BuildAxisAngleMatrix(curAngle, (PsxMatrix *)tiltMatrixHere, (EffectScratchWork *)&myAxisX);
            PsxMulMatrix2((PsxMatrix *)tiltMatrixHere, (PsxMatrixNode *)turnMatrix);
            *(int *)((char *)shiftXY + 2) = trailPlaces[newestPlace].x;
            *(int *)((char *)shiftXY + 6) = trailPlaces[newestPlace].y;
            *(int *)((char *)shiftDepth + 2) = trailPlaces[newestPlace].z;
            scaleZ = task->valueD;
            curScaleY = scaleZ;
            scaleX = curScaleY;
            PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
            PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
            PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
            request = (ModelDrawRequest *)GetScratchpad(0);
            request->model = GetDrawingOfSet(2, nightmareDrawings);
            request->flags = 136;
            request->textureScroll = 0;
            request->fade = 0;
            request->texturePage = 0;
            request->palette = 0;
            if (task->frame < 4) {
                request->fade = 0x1000 - task->frame * 512;
                oneLight = task->frame * 14;
            } else if (task->frame >= 20) {
                newestPlace = task->frame - 20;
                request->fade = newestPlace * 512;
                oneLight = 112 - newestPlace * 14;
            } else {
                request->fade = 0;
                oneLight = 112;
            }
            PsxSetFarColour(0, 0, 0);
            effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
            nightmareSmokeBlue = oneLight;
            nightmareSmokeGreen = nightmareSmokeBlue;
            nightmareSmokeRed = nightmareSmokeGreen;
            thePreviousPlace = 0x1c20;
            nightmareSmokeSprite = GetSecondOfSet(1, nightmareDrawings);
            nightmareSmokeTexture = GetSpriteOfSet(1, nightmareDrawings);
            newestPlace = trailHere[1];
            for (curAngle = 0; curAngle < trailHere[2]; newestPlace++, curAngle++) {
                if (newestPlace >= 8) {
                    newestPlace = 0;
                }
                nightmareSmokeFrame = curAngle * 2;
                PlaceScaledBillboard((EffectScratchVector *)trailHere[newestPlace + 6], thePreviousPlace, -(thePreviousPlace >> 4));
                effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&nightmareSmokeSprite, battleOrderingTable + 112, 12, effectPacketPointer);
            }
            if (task->frame >= 28) {
                task->state = 0xffff;
            }
            if (battlePaused) {
                return;
            }
            task->stepX += task->stepY;
            task->stepY += task->stepY >> 6;
            task->y += task->stepD;
            if (task->frame < 12) {
                task->stepD += task->stepD >> 4;
            } else {
                task->stepD += task->stepD / 12;
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Adds a place to the ring of the last places of a ghost of Nightmare.
 * HOW: The number of the newest place becomes the number of the one before. When the ring is
 *      full, the oldest place is dropped, so that one less than the limit is kept.
 * Entry: the head of the ring and the place.
 * Exit: nothing; the ring is changed. */
/* @implements 0x004629AA ff7 AddNightmareTrailPlace */
void AddNightmareTrailPlace(int *trail, EffectScratchVector *place)
{
    int limit;
    int count;
    int thisOldest;
    int slot;

    trail[5] = trail[4];
    trail[4] = *trail;
    slot = trail[4];
    thisOldest = trail[1];
    count = trail[2];
    limit = trail[3];
    trail[slot + 6] = (int)place;
    slot++;
    count++;
    if (slot >= limit) {
        slot = 0;
    }
    if (count >= limit) {
        count = limit;
    }
    if (slot == thisOldest) {
        thisOldest++;
        count--;
        if (thisOldest >= limit) {
            thisOldest = 0;
        }
    }
    *trail = slot;
    trail[1] = thisOldest;
    trail[2] = count;
    trail[3] = limit;
}

/* WHAT IT DOES: Task of a coloured streak that runs round the target of Nightmare.
 * HOW: The life of 17 to 25 frames is cut in three: the colour goes from red to violet, then to
 *      blue, and in the last third it fades to black by the frames since the ninth. A step that
 *      would stay blue until frame 9 is never reached, as two thirds of the shortest life are
 *      longer. The model turns and grows faster and faster.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00462A77 ff7 UpdateNightmareStreak */
void UpdateNightmareStreak(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *task;
    int unused;
    ModelDrawWork *drawWork;
    int colourShare;
    int ownPartLength;
    s16 turn[2];
    s16 turnZNow;
    int tiltMatrix[8];
    int theScaleX;
    int sizeYWord;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turn[0] = 0;
    turn[1] = task->stepX;
    turnZNow = 0;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    turn[0] = task->stepZ;
    turn[1] = 0;
    turnZNow = task->valueC;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)tiltMatrix);
    PsxMulMatrix2((PsxMatrix *)tiltMatrix, (PsxMatrixNode *)turnMatrix);
    scaleZ = task->valueD;
    sizeYWord = scaleZ;
    theScaleX = sizeYWord;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&theScaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    UpdateGteMatrices();
    drawWork = (ModelDrawWork *)GetScratchpad(0);
    drawWork->model = (int *)nightmareStreakModel;
    drawWork->orderingTable = battleOrderingTable + 112;
    drawWork->depthShift = 12;
    drawWork->packet = (int)GetPrimitiveBuffer();
    ownPartLength = task->target / 3;
    if (task->frame < ownPartLength) {
        drawWork->baseRed = 128;
        drawWork->baseGreen = 8;
        drawWork->baseBlue = 16;
        drawWork->farRed = 96;
        drawWork->farGreen = 8;
        drawWork->farBlue = 128;
        colourShare = 0x1000 / ownPartLength * task->frame;
    } else if (task->frame < ownPartLength * 2) {
        drawWork->baseRed = 96;
        drawWork->baseGreen = 8;
        drawWork->baseBlue = 128;
        drawWork->farRed = 16;
        drawWork->farGreen = 8;
        drawWork->farBlue = 128;
        colourShare = 0x1000 / ownPartLength * (task->frame - ownPartLength);
    } else if (task->frame < 9) {
        drawWork->baseRed = 16;
        drawWork->baseGreen = 8;
        drawWork->baseBlue = 128;
        drawWork->farRed = 16;
        drawWork->farGreen = 8;
        drawWork->farBlue = 128;
        colourShare = 0;
    } else {
        drawWork->baseRed = 16;
        drawWork->baseGreen = 8;
        drawWork->baseBlue = 128;
        drawWork->farRed = 0;
        drawWork->farGreen = 0;
        drawWork->farBlue = 0;
        colourShare = (task->frame - 9) * 512;
    }
    effectPacketPointer = DrawNightmareStreak(drawWork, colourShare);
    if (task->frame >= task->target) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->valueD += task->stepD;
        task->stepD += task->stepD >> 4;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the model of a coloured streak of Nightmare.
 * HOW: The faces stand after the points; the length word at the start of the model tells where.
 *      The first three words of the face data are stepped over, as this model only has faces
 *      with four colours.
 * Entry: the work area with the model and its two colours, and how far the colour has gone from
 *        the first to the second.
 * Exit: the next free packet. */
/* @implements 0x00462DB5 ff7 DrawNightmareStreak */
PsxTexturedPacket *DrawNightmareStreak(ModelDrawWork *work, int blend)
{
    int points;
    int *faces;

    points = (int)work->model + 4;
    faces = (int *)(points + *work->model);
    work->textureBits = *faces & ~0xffff;
    faces += 3;
    faces = DrawNightmareStreakFaces(work, points, faces, blend);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Draws the faces with four corners of a coloured streak of Nightmare.
 * HOW: The model only holds a brightness for each corner, 128 being full. The first colour is
 *      made darker by it and then faded towards the second one. A corner with brightness 0
 *      stays black. All packets are blended, and every face is built in the same packet, as it
 *      is handed on at once.
 * Entry: the work area, the points, the list of faces, and how far the colour has gone from the
 *        first to the second.
 * Exit: where the list of faces ends. */
/* @implements 0x00462E11 ff7 DrawNightmareStreakFaces */
int *DrawNightmareStreakFaces(ModelDrawWork *work, int points, int *faces, int blend)
{
    int myFaceCount;
    int darkening;
    int brightness;
    int theIndex;
    PsxShadedQuad *myPacket;
    NightmareStreakFace *face;
    int depthDifference;

    myFaceCount = *faces;
    depthDifference = 14 - work->depthShift;
    face = (NightmareStreakFace *)((int)faces + 4);
    myPacket = (PsxShadedQuad *)work->packet;
    for (theIndex = 0; theIndex < myFaceCount; theIndex++, face++) {
        *(Block8 *)((char *)work + 96) = *(Block8 *)((char *)points + face->corner0);
        *(Block8 *)((char *)work + 104) = *(Block8 *)((char *)points + face->corner1);
        *(Block8 *)((char *)work + 112) = *(Block8 *)((char *)points + face->corner2);
        *(Block8 *)((char *)work + 120) = *(Block8 *)((char *)points + face->corner3);
        GteLoadVertices((ScratchCorners *)((int)work + 96), (TracedPoint *)((int)work + 104), (TracedPoint *)((int)work + 112));
        GteTransformTriangle();
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing) {
            GteLoadVertex3((ScratchCorners *)((int)work + 120));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 28));
            brightness = face->brightness0 & 0xff;
            if (brightness) {
                darkening = 0x1000 - brightness * 32;
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)((int)work + 216), darkening, (ColourBytes *)((int)work + 208));
                PsxSetFarColour(work->farRed, work->farGreen, work->farBlue);
                PsxDpqColour((ColourBytes *)((int)work + 208), blend, (ColourBytes *)((int)myPacket + 4));
            } else {
                myPacket->colour0 = 0;
            }
            brightness = face->brightness1 & 0xff;
            if (brightness) {
                darkening = 0x1000 - brightness * 32;
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)((int)work + 216), darkening, (ColourBytes *)((int)work + 208));
                PsxSetFarColour(work->farRed, work->farGreen, work->farBlue);
                PsxDpqColour((ColourBytes *)((int)work + 208), blend, (ColourBytes *)((int)myPacket + 12));
            } else {
                myPacket->colour1 = 0;
            }
            brightness = face->brightness2 & 0xff;
            if (brightness) {
                darkening = 0x1000 - brightness * 32;
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)((int)work + 216), darkening, (ColourBytes *)((int)work + 208));
                PsxSetFarColour(work->farRed, work->farGreen, work->farBlue);
                PsxDpqColour((ColourBytes *)((int)work + 208), blend, (ColourBytes *)((int)myPacket + 20));
            } else {
                myPacket->colour2 = 0;
            }
            brightness = face->brightness3 & 0xff;
            if (brightness) {
                darkening = 0x1000 - brightness * 32;
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)((int)work + 216), darkening, (ColourBytes *)((int)work + 208));
                PsxSetFarColour(work->farRed, work->farGreen, work->farBlue);
                PsxDpqColour((ColourBytes *)((int)work + 208), blend, (ColourBytes *)((int)myPacket + 28));
            } else {
                myPacket->colour3 = 0;
            }
            myPacket->tag = myPacket->tag & 0xffffff | 0x8000000;
            *(u8 *)((char *)myPacket + 7) = 58;
            DrawPsxPrimitive((PsxPacket *)myPacket);
        }
    }
    work->packet = (int)myPacket;
    return (int *)face;
}

/* WHAT IT DOES: Task of a spark round the target of Nightmare.
 * HOW: Shows the pictures of the animation for 8 frames in one of three palettes.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0046321E ff7 UpdateNightmareSpark */
void UpdateNightmareSpark(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    nightmareSparkFrame = task->frame | 0x8000;
    nightmareSparkPalette = task->stepD;
    nightmareSparkSprite = GetSecondOfSet(0, nightmareDrawings);
    nightmareSparkTexture = GetSpriteOfSet(0, nightmareDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, -(task->valueD >> 4));
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&nightmareSparkSprite, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 8) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the whirl of wind round the target of Nightmare.
 * HOW: The model turns, gets wider each frame, and higher for the first 22 frames. The picture
 *      of the wind is set for all four kinds of blended face. The model is drawn twice: first
 *      with whatever options are left in the work memory, then with its own. It fades from
 *      frame 24 and ends at 36. The first frame plays its sound.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004632FE ff7 UpdateNightmareWhirl */
void UpdateNightmareWhirl(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = 0;
    thisTurn[1] = task->stepX;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    scaleZ = task->stepZ;
    scaleX = scaleZ;
    curScaleY = task->valueC;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = (DrawingList *)nightmareWhirlModel;
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(4, nightmareDrawings));
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(5, nightmareDrawings));
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(6, nightmareDrawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(7, nightmareDrawings));
    effectPacketPointer = (PsxTexturedPacket *)DrawNightmareWind(request, battleOrderingTable + 112, 12, (int)effectPacketPointer);
    request->flags = 40;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 24) {
        request->fade -= (task->frame - 24) * 10;
    }
    effectPacketPointer = (PsxTexturedPacket *)DrawNightmareWind(request, battleOrderingTable + 112, 12, (int)effectPacketPointer);
    if (task->frame >= 36) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepY -= task->stepY >> 6;
        task->stepZ += task->valueB;
        if (task->frame < 22) {
            task->valueC += task->stepC;
        }
        if (!task->frame) {
            PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)task + 4)), 539);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a model with options for its colours, used for the whirl of Meteorain.
 * HOW: Goes through the four lists of the model: textured triangles, textured faces with four
 *      corners, coloured triangles and coloured faces with four corners. With option 0x20 both
 *      sides are seen. With 0x80 the brightness comes from the model and is faded by the
 *      request; otherwise faces with four corners take the brightness of the request, and
 *      textured triangles whatever the last face left. With 8 the packets are blended.
 * Entry: the request; the depth table, the depth shift and the packet, none of them used.
 * Exit: the packet that was used last. */
/* @implements 0x004635AC ff7 DrawNightmareWind */
PsxShadedQuad *DrawNightmareWind(ModelDrawRequest *request, int depthTable, int depthShiftBits, int packetPlace)
{
    int theDepth;
    PsxTexturedPacket *texturedQuad;
    int oneSpare;
    PsxTexturedPacket *trianglePacketUsed;
    int index;
    NightmareFace *myFace;
    PsxShadedQuad *colourQuad;
    int theProjection;
    int thisFacing;
    PsxShadedQuad *theColourTriangle;
    int shade[2];
    int theFaceCount;
    TracedPoint *pointC;
    int points;
    s16 pageBits;
    TracedPoint *thePointB;
    int spare;
    ScratchCorners *pointA;

    points = (int)request->model + 4;
    myFace = (NightmareFace *)(points + *(int *)request->model);
    trianglePacketUsed = (PsxTexturedPacket *)GetPrimitiveBuffer();
    theFaceCount = myFace->corner0;
    *(int *)&myFace += 2;
    pageBits = myFace->corner0 & 0x19f | request->texturePage;
    *(int *)&myFace += 2;
    pointA = (ScratchCorners *)(points + myFace->corner0);
    thePointB = (TracedPoint *)(points + myFace->corner1);
    pointC = (TracedPoint *)(points + myFace->corner2);
    for (index = 0; index < theFaceCount; index++) {
        GteLoadVertices(pointA, thePointB, pointC);
        GteTransformTriangle();
        pointA = (ScratchCorners *)(points + *(s16 *)((char *)myFace + 16));
        thePointB = (TracedPoint *)(points + *(s16 *)((char *)myFace + 18));
        pointC = (TracedPoint *)(points + myFace->nextCornerA);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            if (request->flags & 0x20) {
                thisFacing = 1;
            } else {
                GteStoreFacing(&thisFacing);
            }
            if (thisFacing > 0) {
                trianglePacketUsed->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                trianglePacketUsed->uv0 = myFace->colour0;
                trianglePacketUsed->uv1 = myFace->colour1;
                trianglePacketUsed->uv2 = *(s16 *)((char *)myFace + 14);
                trianglePacketUsed->texturePage = pageBits;
                if (request->flags & 0x80) {
                    shade[0] = myFace->corner3 & 0xff;
                    shade[0] = shade[0] << 16 | 0x24000000 | shade[0] * 256 | shade[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)shade, request->fade, (ColourBytes *)((int)trianglePacketUsed + 4));
                        *(u8 *)((char *)trianglePacketUsed + 7) = 36;
                    } else {
                        trianglePacketUsed->colour = shade[0];
                    }
                } else {
                    trianglePacketUsed->colour = shade[0] << 16 | 0x24000000 | shade[0] * 256 | shade[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)trianglePacketUsed + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)trianglePacketUsed);
            }
        }
        *(int *)&myFace += 16;
    }
    theFaceCount = myFace->corner0;
    *(int *)&myFace += 4;
    texturedQuad = trianglePacketUsed;
    pointA = (ScratchCorners *)(points + myFace->corner0);
    thePointB = (TracedPoint *)(points + myFace->corner1);
    pointC = (TracedPoint *)(points + myFace->corner2);
    for (index = 0; index < theFaceCount; index++) {
        GteLoadVertices(pointA, thePointB, pointC);
        GteTransformTriangle();
        pointA = (ScratchCorners *)(points + myFace->nextCornerA);
        thePointB = (TracedPoint *)(points + myFace->nextCornerB);
        pointC = (TracedPoint *)(points + myFace->nextCornerC);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            if (request->flags & 0x20) {
                thisFacing = 1;
            } else {
                GteStoreFacing(&thisFacing);
            }
            if (thisFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(points + myFace->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                texturedQuad->tag = 0x9000000;
                texturedQuad->uv0 = myFace->colour0;
                texturedQuad->uv1 = myFace->colour1;
                texturedQuad->uv2 = *(s16 *)((char *)myFace + 14);
                texturedQuad->uv3 = myFace->colour2;
                texturedQuad->texturePage = pageBits;
                if (request->flags & 0x80) {
                    shade[0] = *(s16 *)((char *)myFace + 18) & 0xff;
                    shade[0] = shade[0] << 16 | 0x2c000000 | shade[0] * 256 | shade[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)shade, request->fade, (ColourBytes *)((int)texturedQuad + 4));
                        *(u8 *)((char *)texturedQuad + 7) = 44;
                    } else {
                        texturedQuad->colour = shade[0];
                    }
                } else {
                    shade[0] = request->fade & 0xff;
                    texturedQuad->colour = shade[0] << 16 | 0x2c000000 | shade[0] * 256 | shade[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&myFace += 20;
    }
    theFaceCount = myFace->corner0;
    *(int *)&myFace += 4;
    theColourTriangle = (PsxShadedQuad *)texturedQuad;
    pointA = (ScratchCorners *)(points + myFace->corner0);
    thePointB = (TracedPoint *)(points + myFace->corner1);
    pointC = (TracedPoint *)(points + myFace->corner2);
    for (index = 0; index < theFaceCount; index++) {
        GteLoadVertices(pointA, thePointB, pointC);
        GteTransformTriangle();
        pointA = (ScratchCorners *)(points + myFace->nextCornerA);
        thePointB = (TracedPoint *)(points + myFace->nextCornerB);
        pointC = (TracedPoint *)(points + myFace->nextCornerC);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            if (request->flags & 0x20) {
                thisFacing = 1;
            } else {
                GteStoreFacing(&thisFacing);
            }
            if (thisFacing >= 0) {
                theColourTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)myFace + 8), (ColourBytes *)((int)myFace + 12), (ColourBytes *)((int)myFace + 16), request->fade, (ColourBytes *)((int)theColourTriangle + 4), (ColourBytes *)((int)theColourTriangle + 12), (ColourBytes *)((int)theColourTriangle + 20));
                } else {
                    theColourTriangle->colour0 = myFace->colour0;
                    theColourTriangle->colour1 = myFace->colour1;
                    theColourTriangle->colour2 = myFace->colour2;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)theColourTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)theColourTriangle);
            }
        }
        *(int *)&myFace += 20;
    }
    theFaceCount = myFace->corner0;
    *(int *)&myFace += 4;
    colourQuad = theColourTriangle;
    pointA = (ScratchCorners *)(points + myFace->corner0);
    thePointB = (TracedPoint *)(points + myFace->corner1);
    pointC = (TracedPoint *)(points + myFace->corner2);
    for (index = 0; index < theFaceCount; index++) {
        GteLoadVertices(pointA, thePointB, pointC);
        GteTransformTriangle();
        pointA = (ScratchCorners *)(points + myFace->nextCornerC);
        thePointB = (TracedPoint *)(points + myFace->nextCornerD);
        pointC = (TracedPoint *)(points + myFace->nextCornerE);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            if (request->flags & 0x20) {
                thisFacing = 1;
            } else {
                GteStoreFacing(&thisFacing);
            }
            if (thisFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(points + myFace->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                colourQuad->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)myFace + 8), (ColourBytes *)((int)myFace + 12), (ColourBytes *)((int)myFace + 16), request->fade, (ColourBytes *)((int)colourQuad + 4), (ColourBytes *)((int)colourQuad + 12), (ColourBytes *)((int)colourQuad + 20));
                    PsxDpqColour((ColourBytes *)((int)myFace + 20), request->fade, (ColourBytes *)((int)colourQuad + 28));
                } else {
                    colourQuad->colour0 = myFace->colour0;
                    colourQuad->colour1 = myFace->colour1;
                    colourQuad->colour2 = myFace->colour2;
                    colourQuad->colour3 = *(int *)((char *)myFace + 20);
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)colourQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)colourQuad);
            }
        }
        *(int *)&myFace += 24;
    }
    return colourQuad;
}
