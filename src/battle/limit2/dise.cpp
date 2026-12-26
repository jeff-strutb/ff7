#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the limit break Dice into the battle's
 *      drawings, unless they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0049F9B0 ff7 LoadDiceDrawings */
void LoadDiceDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !diceDrawings) {
        setSize = 2;
        fileTable = diceFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("limit2/dise", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&diceDrawings, (void *)owner);
    }
}

/* WHAT IT DOES: Starts the effect of the limit break Dice, in which up to six dice are thrown
 *      at the target.
 * HOW: Loads the drawings, then starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x0049FA40 ff7 StartDice */
int StartDice(int targetMask, int actor)
{
    LoadDiceDrawings();
    StartDiceTasks(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of Dice and notes the attacker and the first target.
 * HOW: One task changes the packet buffer of the effects each frame. The target is the lowest
 *      actor in the mask.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0049FA5C ff7 StartDiceTasks */
void StartDiceTasks(int targetMask, int actor)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    diceTargetMask = targetMask;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targetMask & 1 << slot) {
            found++;
            if (found == 1) {
                diceTarget = slot;
            }
        }
    }
    diceActor = actor;
    StartEffectTask((int)SetUpDice);
}

/* WHAT IT DOES: Task that sets the dice up in one frame and starts the task that throws them.
 * HOW: Ends itself and marks the places of all six dice as empty.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049FAF7 ff7 SetUpDice */
void SetUpDice(void)
{
    ShownEffectTask *task;
    int i;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowDice)];
    task->valueC = 0;
    for (i = 0; i < 6; i++) {
        diePlaces[i].empty = 1;
    }
}

/* WHAT IT DOES: Task that throws the dice on frame 9, shows the hit on frame 55 and ends on
 *      frame 60.
 * HOW: The faces the dice have to show are in the slot results, four bits for each of six dice;
 *      15 is a die that is not thrown. Each die starts at a body part of the attacker, up to
 *      100 to the side, and flies the way the attacker looks, up to about 31 degrees off, with
 *      chance speeds and spins.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049FB67 ff7 ThrowDice */
void ThrowDice(void)
{
    int turnMatrix[8];
    EffectTask *task;
    MovingEffectTask *thisStarted;
    int notUsed[2];
    int directionX;
    int directionY;
    int myDirectionZ;
    int spareWord;
    int speed;
    int dieNumber;
    int faces;
    int indexKept;
    s16 angles[2];
    s16 oneTurnZ;
    int heading;
    int wantedFaceNow;
    int startXHeld;
    int ownStartZ;

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (task->frame == 9) {
            GetActorBonePosition(diceActor, battleActorStates[diceActor].attachPart6, (PointWork *)&startXHeld);
            heading = battleActorStates[diceActor].turnY;
            faces = *(int *)slotResults;
            indexKept = 0;
            for (dieNumber = 0; indexKept < 6; indexKept++) {
                wantedFaceNow = faces & 0xf;
                faces >>= 4;
                if (wantedFaceNow == 15) {
                    continue;
                }
                thisStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateDie)];
                *(Block8 *)((char *)thisStarted + 4) = *(Block8 *)&startXHeld;
                thisStarted->x += rand() % 200 - 100;
                thisStarted->z += rand() % 200 - 100;
                thisStarted->valueA = 0;
                thisStarted->stepX = 0x5d1;
                thisStarted->valueC = 0;
                thisStarted->stepC = dieNumber;
                angles[1] = heading + rand() % 700 + (-350);
                oneTurnZ = 0;
                angles[0] = oneTurnZ;
                PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)turnMatrix);
                PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)diceForward, (EffectScratchWork *)&directionX);
                speed = rand() % 30 + 80;
                dieMotions[dieNumber].speedX = speed * directionX >> 12;
                dieMotions[dieNumber].speedY = -(rand() % 90 + 320);
                dieMotions[dieNumber].speedZ = speed * myDirectionZ >> 12;
                dieMotions[dieNumber].pull = rand() % 20 + 80;
                dieMotions[dieNumber].tipStep = 0;
                dieMotions[dieNumber].tipAngle = 0;
                dieMotions[dieNumber].turnZ = 0;
                dieMotions[dieNumber].turnX = 0;
                dieMotions[dieNumber].spinX = rand() % 100 + 400;
                dieMotions[dieNumber].spinZ = rand() % 90 + 340;
                *(Block16 *)((char *)dieFlightDirections + dieNumber * 64) = *(Block16 *)&directionX;
                dieMotions[dieNumber].wantedFace = wantedFaceNow;
                dieNumber++;
            }
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&startXHeld), 21);
        }
        if (task->frame == 55) {
            ShowTargetHit(diceTarget);
        }
        if (task->frame >= 60) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of one die: it flies, bumps into other dice, rolls, and comes to rest with
 *      the wanted face up.
 * HOW: From frame 8 a die nearer than 150 to another one is turned away from it by 35 to 53
 *      degrees. In phase 0 it falls, 100 above the ground being the lowest place. When it
 *      lands, the angle between the wanted face and straight up decides: over 45 degrees it
 *      either bounces up in any direction or rolls along the ground, as the angle is odd or
 *      even, and tips by part of that angle each frame; below that it is turned flat. Phase 1
 *      moves it on, and goes on into phase 2, which tips it and looks again: if the face is
 *      still not up, the die makes a small bounce. From frame 42 it fades, and at 50 the task
 *      ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049FE9E ff7 UpdateDie */
void UpdateDie(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *task;
    DieMotion *motion;
    int vectorX;
    int thisGapY;
    int gapZ;
    int spareWord;
    int distance;
    int myMeasure;
    int indexKept;
    s16 angles[2];
    s16 oneTurnZ;
    int tipMatrix[8];
    int axis[4];
    ModelDrawRequest *this_request;
    int sizeXHere;
    int scaleY;
    int curScaleZ;
    int spareVar;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    motion = &dieMotions[task->stepC];
    *(Block8 *)((char *)diePlaces + task->stepC * 8) = *(Block8 *)((char *)task + 4);
    if (task->frame > 7) {
        for (indexKept = 0; indexKept < 6; indexKept++) {
            if (diePlaces[indexKept].empty || indexKept == task->stepC) {
                continue;
            }
            vectorX = diePlaces[indexKept].x - task->x;
            thisGapY = diePlaces[indexKept].y - task->y;
            gapZ = diePlaces[indexKept].z - task->z;
            myMeasure = PsxVectorNormal((EffectScratchWork *)&vectorX, (EffectScratchWork *)&vectorX);
            distance = PsxSquareRoot0(myMeasure);
            if (distance > 150) {
                continue;
            }
            thisGapY = 0;
            PsxVectorNormal((EffectScratchWork *)&vectorX, (EffectScratchWork *)&vectorX);
            myMeasure = AngleBetweenVectors((ScaleWork *)((int)motion + 48), (ScaleWork *)&vectorX, (EffectScratchWork *)axis);
            distance = -(rand() % 200 + 400);
            BuildAxisAngleMatrix(distance, (PsxMatrix *)tipMatrix, (EffectScratchWork *)axis);
            vectorX = motion->speedX;
            thisGapY = 0;
            gapZ = motion->speedZ;
            PsxApplyMatrixLV((PsxMatrix *)tipMatrix, (EffectScratchWork *)&vectorX, (EffectScratchWork *)&vectorX);
            motion->speedX = vectorX;
            motion->speedZ = gapZ;
            PsxVectorNormal((EffectScratchWork *)&vectorX, (EffectScratchWork *)&vectorX);
            *(Block16 *)((char *)motion + 48) = *(Block16 *)&vectorX;
            task->x += motion->speedX + (motion->speedX >> 1);
            task->z += motion->speedZ + (motion->speedZ >> 1);
        }
    }
    angles[0] = motion->turnX;
    angles[1] = 0;
    oneTurnZ = motion->turnZ;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    switch (task->valueC) {
    case 0:
        if (battlePaused) {
            break;
        }
        if (task->y < -100) {
            task->x += motion->speedX;
            task->y += motion->speedY;
            task->z += motion->speedZ;
            motion->speedY += motion->pull;
            motion->pull -= motion->pull >> 4;
            motion->turnX += motion->spinX;
            motion->turnZ += motion->spinZ;
            if (task->y > -100) {
                task->y = 0xff9c;
            }
        } else {
            PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)(motion->wantedFace * 16 + (int)dieFaceDirections), (EffectScratchWork *)&vectorX);
            indexKept = AngleBetweenVectors((ScaleWork *)&vectorX, (ScaleWork *)diceUpDirection, (EffectScratchWork *)((int)motion + 32));
            if (indexKept > 512) {
                task->valueC = 1;
                if (indexKept & 1) {
                    distance = rand() % 0x1000;
                    angles[0] = 0;
                    angles[1] = distance;
                    oneTurnZ = 0;
                    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)tipMatrix);
                    PsxApplyMatrixSV((PsxMatrix *)tipMatrix, (EffectScratchVector *)motion, (PointWork *)motion);
                    motion->speedX = motion->speedX / 3 * 2;
                    motion->speedZ = motion->speedZ / 3 * 2;
                    motion->speedY = -(rand() % 40 + 100);
                    motion->pull = rand() % 16 + 32;
                    myMeasure = CountDieFlightFrames(0, motion->speedY, motion->pull, 0);
                    motion->tipAngle = 0;
                    if (indexKept > 0x400) {
                        indexKept = 0x400;
                    }
                    motion->tipStep = (indexKept + 0x1000) / myMeasure;
                    motion->tipFrames = myMeasure;
                    task->y += motion->speedY;
                    motion->speedY += motion->pull;
                    motion->pull -= motion->pull >> 4;
                } else {
                    distance = rand() % 600 - 300;
                    angles[0] = 0;
                    angles[1] = distance;
                    oneTurnZ = 0;
                    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)tipMatrix);
                    PsxApplyMatrixSV((PsxMatrix *)tipMatrix, (EffectScratchVector *)motion, (PointWork *)motion);
                    motion->speedX = motion->speedX / 3 * 2;
                    motion->speedZ = motion->speedZ / 3 * 2;
                    task->y = 0xff9b;
                    motion->pull = 0;
                    motion->speedY = 0;
                    myMeasure = rand() % 4 + 6;
                    motion->tipAngle = 0;
                    motion->tipStep = (indexKept + 0x2000) / myMeasure;
                    motion->tipFrames = myMeasure;
                    task->x += motion->speedX;
                    task->z += motion->speedZ;
                    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 550);
                }
            } else {
                task->valueC = 2;
                motion->tipAngle = indexKept;
                motion->tipStep = 0;
                motion->tipFrames = 1;
            }
        }
        break;
    case 1:
        if (!battlePaused) {
            if (task->y < -100 && motion->tipFrames > 0) {
                task->x += motion->speedX;
                task->y += motion->speedY;
                task->z += motion->speedZ;
                motion->speedY += motion->pull;
                motion->pull -= motion->pull >> 4;
                if (task->y > -100) {
                    task->y = 0xff9c;
                }
            } else {
                task->valueC = 2;
            }
        }
    case 2:
        BuildAxisAngleMatrix(motion->tipAngle, (PsxMatrix *)tipMatrix, (EffectScratchWork *)((int)motion + 32));
        PsxMulMatrix2((PsxMatrix *)tipMatrix, (PsxMatrixNode *)turnMatrix);
        if (motion->tipFrames > 0) {
            motion->tipAngle += motion->tipStep;
            motion->tipFrames--;
        } else {
            PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)(motion->wantedFace * 16 + (int)dieFaceDirections), (EffectScratchWork *)&vectorX);
            indexKept = AngleBetweenVectors((ScaleWork *)&vectorX, (ScaleWork *)diceUpDirection, (EffectScratchWork *)axis);
            if (indexKept > 512) {
                distance = rand() % 0x1000;
                angles[0] = 0;
                angles[1] = distance;
                oneTurnZ = 0;
                PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)tipMatrix);
                PsxApplyMatrixSV((PsxMatrix *)tipMatrix, (EffectScratchVector *)motion, (PointWork *)motion);
                task->valueC = 1;
                motion->speedX = motion->speedX / 3 * 2;
                motion->speedZ = motion->speedZ / 3 * 2;
                motion->speedY = -(rand() % 30 + 80);
                motion->pull = rand() % 10 + 26;
                myMeasure = CountDieFlightFrames(0, motion->speedY, motion->pull, 0);
                motion->tipStep = indexKept / myMeasure;
                motion->tipFrames = myMeasure;
                task->y += motion->speedY;
                motion->speedY += motion->pull;
                motion->pull -= motion->pull >> 4;
            } else {
                motion->tipAngle += indexKept;
                motion->tipStep = 0;
                motion->tipFrames = 1;
                task->y = 0xff9c;
            }
        }
    }
    curScaleZ = task->stepX;
    scaleY = curScaleZ;
    sizeXHere = scaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&sizeXHere);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    this_request = (ModelDrawRequest *)GetScratchpad(0);
    this_request->model = GetDrawingOfSet(0, diceDrawings);
    this_request->flags = 0;
    this_request->textureScroll = 0;
    this_request->fade = 128;
    this_request->texturePage = 32;
    this_request->palette = 0;
    if (task->frame >= 42) {
        this_request->flags |= 8;
        this_request->fade -= (task->frame - 42) * 16;
        this_request->model = GetDrawingOfSet(1, diceDrawings);
    }
    if (motion->wantedFace > 6) {
        this_request->fade = 0;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(this_request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 50) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Works out how many frames a die is in the air when it bounces.
 * HOW: Plays the flight through: the speed is added to the height and the pull to the speed,
 *      and the pull itself drops by a sixteenth each frame. Stops when the die has come down to
 *      the ground, after 99 frames at the most.
 * Entry: the height, the speed upwards, the pull and the height of the ground.
 * Exit: the number of frames. */
/* @implements 0x004A0949 ff7 CountDieFlightFrames */
int CountDieFlightFrames(int height, int speed, int pull, int ground)
{
    int frames;

    height += speed;
    speed += pull;
    for (frames = 0; frames < 99; frames++) {
        height += speed;
        speed += pull;
        pull -= pull >> 4;
        if (height >= ground && speed > 0) {
            break;
        }
    }
    return frames;
}
