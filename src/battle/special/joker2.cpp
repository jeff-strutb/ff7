#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named JOKER2,
 *      the joker of a pack of cards, unless they are there already.
 * HOW: Asks for the 5 files of the folder SPECIAL/JOKER2 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004ECDE0 ff7 LoadJoker2Drawings */
void LoadJoker2Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !joker2Set) {
        fileCount = 5;
        drawings = joker2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/joker2", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&joker2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack with a joker drawn from a pack of cards,
 *      which shows turning models at the target. The game's name for its files is JOKER2.
 * HOW: Loads the drawings when needed and starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004ECE70 ff7 StartJoker2Effect */
void StartJoker2Effect(int targets, int attacker)
{
    LoadJoker2Drawings();
    StartJoker2Tasks(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of the Joker2 attack and notes who takes part.
 * HOW: Starts the task that swaps the packet buffers. The first target of the mask is the one
 *      the card flies to.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004ECE8A ff7 StartJoker2Tasks */
void StartJoker2Tasks(int targets, int attacker)
{
    int found;
    int i;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    joker2Targets = targets;
    i = 0;
    for (found = 0; i < 10; i++) {
        if (targets & 1 << i) {
            found++;
            if (found == 1) {
                joker2Target = i;
            }
        }
    }
    joker2Attacker = attacker;
    StartEffectTask((int)PlaceJoker2);
}

/* WHAT IT DOES: Finds the places for the Joker2 attack and starts its two tasks.
 * HOW: Both tasks, the card and the wait for the second part, get the middle of the target. The
 *      task runs only once.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004ECF1B ff7 PlaceJoker2 */
void PlaceJoker2(void)
{
    s16 *task;
    int placeXY;
    int restOfPlace;

    task = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *task = 0xffff;
    GetActorBonePosition(joker2Target, battleActorStates[joker2Target].centerPart, (PointWork *)&placeXY);
    task = (s16 *)(StartEffectTask((int)RunJoker2Card) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)task + 4) = *(Block8 *)&placeXY;
    PlaceJoker2Hand();
    task = (s16 *)(StartEffectTask((int)WaitForJoker2Models) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)task + 4) = *(Block8 *)&placeXY;
}

/* WHAT IT DOES: Runs the card of the Joker2 attack frame by frame.
 * HOW: Frame 2 throws the card up from the attacker's hand with sound 469. Frame 24 lets it
 *      fall in front of the camera, where it turns over, with sound 470. Frame 72 sends it from
 *      the camera to the target with sound 471, a twelfth of the way a frame and turned along
 *      the way. Ends on frame 90. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004ECFBF ff7 RunJoker2Card */
void RunJoker2Card(void)
{
    MovingEffectTask *child;
    int matrix[8];
    EffectTask *task;
    int directionX;
    int directionY;
    int wayZ;
    int spare[2];
    int angle;
    int ownDistance;
    int thisUnused[2];
    int myAxisX;
    int oneAxisY;
    int unused[2];

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 2) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker2Rise)];
            *(Block8 *)((char *)child + 4) = *(Block8 *)joker2HandX;
            ownDistance = battleActorStates[joker2Attacker].y - joker2HandY;
            if (ownDistance < 0) {
                ownDistance *= -1;
            }
            child->valueA = ownDistance;
            child->stepY = 0xfed4;
            child->valueD = 0x2000;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)joker2HandX), 469);
        }
        if (task->frame == 24) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker2Close)];
            child->y = 0xfef6;
            child->stepY = 33;
            child->valueC = 0;
            PlayEffectSound(32, 64, 470);
        }
        if (task->frame == 72) {
            GetActorBonePosition(joker2Target, battleActorStates[joker2Target].centerPart, (PointWork *)((int)task + 4));
            directionX = task->x - cameraEyeX;
            directionY = 0;
            wayZ = task->z - cameraEyeZ;
            ownDistance = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            ownDistance = PsxSquareRoot0(ownDistance) / 12;
            angle = AngleBetweenVectors((ScaleWork *)joker2Forward, (ScaleWork *)&directionX, (EffectScratchWork *)&myAxisX);
            BuildAxisAngleMatrix(angle, (PsxMatrix *)matrix, (EffectScratchWork *)&myAxisX);
            PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)joker2Forward, (EffectScratchWork *)&directionX);
            if (oneAxisY < 0) {
                angle *= -1;
            }
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker2Flight)];
            child->x = cameraEyeX;
            child->y = task->y;
            child->z = cameraEyeZ;
            child->stepX = ownDistance * directionX >> 12;
            child->stepY = 0;
            child->stepZ = ownDistance * wayZ >> 12;
            child->valueC = angle;
            child->valueD = 0x2666;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 471);
        }
        if (task->frame >= 90) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the card of the Joker2 attack as it is thrown up by the attacker.
 * HOW: For 8 frames the card swings up from the ground about the attacker's hand by a quarter
 *      turn, then it flies straight up faster and faster. Ends on frame 18. Stands still while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004ED290 ff7 DrawJoker2Rise */
void DrawJoker2Rise(void)
{
    ShownEffectTask *thisTask;
    s16 leanRoom[2];
    s16 cardTurnZ;
    s16 arm[2];
    s16 offsetZ;
    int notUsed;
    int swing;
    int swingMatrix[8];
    int matrixNow[4];
    int shiftXYBuffer[2];
    int matrixDepth[2];
    s16 curTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    thisTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (thisTask->frame <= 8) {
        swing = thisTask->frame * 128;
    } else {
        swing = 0x400;
    }
    curTurn[0] = 0;
    curTurn[1] = joker2HandTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)curTurn, (PsxTurnMatrix *)matrixNow);
    BuildAxisAngleMatrix(-swing, (PsxMatrix *)swingMatrix, (EffectScratchWork *)joker2SwingAxis);
    PsxMulMatrix2((PsxMatrix *)matrixNow, (PsxMatrixNode *)swingMatrix);
    arm[0] = 0;
    arm[1] = thisTask->valueA;
    offsetZ = 0;
    PsxApplyMatrixSV((PsxMatrix *)swingMatrix, (EffectScratchVector *)arm, (PointWork *)arm);
    leanRoom[0] = 0;
    leanRoom[1] = 0;
    cardTurnZ = 0x800;
    PsxRotMatrix((EffectScratchVector *)leanRoom, (PsxTurnMatrix *)matrixNow);
    PsxMulMatrix2((PsxMatrix *)swingMatrix, (PsxMatrixNode *)matrixNow);
    *(int *)((char *)shiftXYBuffer + 2) = thisTask->x + arm[0];
    *(int *)((char *)shiftXYBuffer + 6) = thisTask->y + arm[1];
    *(int *)((char *)matrixDepth + 2) = thisTask->z + offsetZ;
    scaleZ = thisTask->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrixNow, (PsxMatrixNode *)matrixNow);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, joker2Set);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (thisTask->frame >= 18) {
        thisTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (thisTask->frame >= 8) {
            thisTask->y += thisTask->stepY;
            thisTask->stepY += thisTask->stepY / 6;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Shows the card of the Joker2 attack close in front of the camera.
 * HOW: The card comes down from above for 8 frames, more and more slowly, and floats up and
 *      down until frame 40. From frame 22 to 33 it turns about its upright axis by half a turn.
 *      Then it falls out of the picture and the task ends on frame 48. The matrix is not joined
 *      with the camera's. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004ED4E5 ff7 DrawJoker2Close */
void DrawJoker2Close(void)
{
    ShownEffectTask *thisTask;
    s16 leanRoom[2];
    s16 cardTurnZ;
    int unusedHeld[3];
    int myAngle;
    int turnMatrix[8];
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int unused[4];

    thisTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    leanRoom[0] = 0x400;
    leanRoom[1] = 0;
    cardTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)leanRoom, (PsxTurnMatrix *)matrix);
    *(int *)((char *)theShiftXY + 2) = 0;
    *(int *)((char *)theShiftXY + 6) = thisTask->y - 40;
    *(int *)((char *)shiftDepth + 2) = 896;
    thisTurn[0] = 0;
    thisTurn[1] = thisTask->valueC;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix2((PsxMatrix *)turnMatrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, joker2Set);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (thisTask->frame >= 48) {
        thisTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (thisTask->frame < 8) {
            thisTask->y += thisTask->stepY;
            thisTask->stepY -= thisTask->stepY >> 5;
            if (thisTask->stepY < 2) {
                thisTask->stepY = 1;
            }
        } else if (thisTask->frame < 40) {
            myAngle = (thisTask->frame - 8) * 128;
            thisTask->y = PsxSin(myAngle) * 24 >> 12;
            if (thisTask->frame >= 22 && thisTask->frame < 34) {
                thisTask->valueC -= 170;
            }
        } else {
            thisTask->y += thisTask->stepY;
            thisTask->stepY += thisTask->stepY >> 2;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws the card of the Joker2 attack as it flies from the camera to the target.
 * HOW: Moves faster by a sixteenth a frame. On frame 10 the target gets a hit mark, whose kind
 *      goes by the side of the screen, and sound 472 is played. From frame 12 the card fades
 *      out; the task ends on frame 20. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004ED720 ff7 DrawJoker2Flight */
void DrawJoker2Flight(void)
{
    MovingEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    int curSpare[3];
    int soundPan;
    int thisUnused[8];
    int matrixSpace[4];
    int oneShiftXY[2];
    int myShiftDepth[2];
    int unused[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = 0;
    thisTurn[1] = task->valueC;
    turnZ = 0x800;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)matrixSpace);
    *(int *)((char *)oneShiftXY + 2) = task->x;
    *(int *)((char *)oneShiftXY + 6) = task->y;
    *(int *)((char *)myShiftDepth + 2) = task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrixSpace, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrixSpace, (PsxMatrixNode *)matrixSpace);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixSpace);
    PsxSetTransMatrix((PsxMatrixNode *)matrixSpace);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, joker2Set);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 12) {
        request->flags = 8;
        request->fade = 128 - (task->frame - 12) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 20) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame == 10) {
            soundPan = GetSoundPan((EffectScratchVector *)((int)task + 4));
            if (soundPan > 64) {
                StartHitMark(joker2Target, 280);
            } else {
                StartHitMark(joker2Target, 24);
            }
            PlayEffectSound(32, soundPan, 472);
        }
        task->x += task->stepX;
        task->z += task->stepZ;
        task->stepX += task->stepX >> 4;
        task->stepZ += task->stepZ >> 4;
        task->frame++;
    }
}

/* WHAT IT DOES: Finds the place and the turn of the attacker's hand in the Joker2 attack.
 * HOW: Takes the eleventh attach part and goes 224 up. Also turns two fixed directions with the
 *      attacker, which nothing reads.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004ED96C ff7 PlaceJoker2Hand */
void PlaceJoker2Hand(void)
{
    int matrix[8];
    s16 thisTurn[2];
    s16 turnZ;

    GetActorBonePosition(joker2Attacker, battleActorStates[joker2Attacker].attachPart10, (PointWork *)joker2HandX);
    joker2HandY -= 224;
    joker2HandTurn = battleActorStates[joker2Attacker].turnY;
    thisTurn[0] = 0;
    thisTurn[1] = joker2HandTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)matrix);
    PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)joker2Forward, (EffectScratchWork *)joker2TurnedForward);
    PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)joker2SwingAxis, (EffectScratchWork *)joker2TurnedAxis);
}

/* WHAT IT DOES: Waits until the card of the Joker2 attack has flown and then starts its second
 *      part.
 * HOW: Counts 90 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EDA19 ff7 WaitForJoker2Models */
void WaitForJoker2Models(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 90) {
            StartJoker2Models(joker2Target, joker2Attacker);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the second part of the Joker2 attack at the target with its sound.
 * HOW: Plays sound 87 from the side of the targets.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004EDA7D ff7 StartJoker2Models */
void StartJoker2Models(int target, int attacker)
{
    PlaceJoker2Models(target, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(joker2Targets), 87);
}

/* WHAT IT DOES: Starts the five tasks that show the models of the second part of the Joker2
 *      attack.
 * HOW: The distance to the target and the sizes go by the radius of its body plus 256, held at
 *      1900 for the distance and at 1266 for the sizes. One model stands in the direction the
 *      target looks; two rims and two rings stand a little farther out and a little nearer.
 *      Each task gets its size, the change of it and the way it moves in at the end.
 * Entry: the target and the actor that attacks; the attacker is not used.
 * Exit: nothing. */
/* @implements 0x004EDAAE ff7 PlaceJoker2Models */
void PlaceJoker2Models(int victim, int attacker)
{
    MovingEffectTask *middle;
    MovingEffectTask *started;
    int sizeLimit;
    int distance;

    middle = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker2Core)];
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)middle + 4));
    middle->stepX = 0;
    middle->stepY = battleActorStates[victim].turnY;
    distance = battleActorStates[victim].bodyRadius + 256;
    if (distance > 0x76c) {
        distance = 0x76c;
    }
    middle->stepZ = distance;
    if (distance > 0x4f2) {
        distance = 0x4f2;
    }
    sizeLimit = distance << 12;
    middle->valueC = 0;
    middle->stepD = sizeLimit / 1000;
    middle->stepC = middle->stepD;
    middle->stepC = middle->stepC / 4;
    middle->stepD = middle->stepD / 10;
    middle->target = victim;
    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker2Rim)];
    *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)middle + 4);
    started->stepX = 0;
    started->stepY = middle->stepY;
    started->valueB = distance * 200 / 1000;
    started->stepZ = middle->stepZ + started->valueB;
    started->valueB = started->valueB / 10;
    started->valueC = 0;
    started->stepD = sizeLimit / 0x460;
    started->stepC = started->stepD;
    started->stepC = started->stepC / 8;
    started->stepD = started->stepD / 10;
    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker2Ring)];
    *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)middle + 4);
    started->stepX = 0x800;
    started->stepY = middle->stepY;
    started->valueB = distance * 264 / 1000;
    started->stepZ = middle->stepZ + started->valueB;
    started->valueB = started->valueB / 10;
    started->stepD = sizeLimit / 1000;
    started->valueC = started->stepD;
    started->stepC = started->valueC / 8;
    started->valueC <<= 1;
    started->valueD = started->valueC;
    started->stepD = started->stepD / 10;
    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker2Rim)];
    *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)middle + 4);
    started->stepX = 0;
    started->stepY = middle->stepY;
    started->valueB = distance * 200 / 1000;
    started->stepZ = middle->stepZ - started->valueB;
    started->valueB = started->valueB / 10;
    started->valueC = 0;
    started->stepD = sizeLimit / 0x460;
    started->stepC = started->stepD;
    started->stepC = started->stepC / 8;
    started->stepD = started->stepD / 10;
    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker2Ring)];
    *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)middle + 4);
    started->stepX = 0x800;
    started->stepY = middle->stepY;
    started->valueB = distance * 264 / 1000;
    started->stepZ = middle->stepZ - started->valueB;
    started->valueB = started->valueB / 10;
    started->stepD = sizeLimit / 1000;
    started->valueC = started->stepD;
    started->stepC = started->valueC / 8;
    started->valueC <<= 1;
    started->valueD = started->valueC;
    started->stepD = started->stepD / 10;
}

/* WHAT IT DOES: Draws the middle model of the second part of the Joker2 attack and hits the
 *      target.
 * HOW: The model turns with the target and grows for 4 frames. On frame 25 the target is hit;
 *      from then on the model rolls and shrinks. Ends on frame 35. Stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EDF6E ff7 DrawJoker2Core */
void DrawJoker2Core(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 offsetHere[2];
    s16 offsetZ;
    int notUsed;
    int facingMatrix[8];
    int curMatrix[4];
    int matrixEnd[1];
    int matrixDepth[2];
    int spare;
    s16 facingRoom[2];
    s16 facingZWord;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = task->stepY;
    angleZ = task->stepX;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)curMatrix);
    facingRoom[0] = 0;
    facingRoom[1] = task->stepY;
    facingZWord = 0;
    PsxRotMatrix((EffectScratchVector *)facingRoom, (PsxTurnMatrix *)facingMatrix);
    offsetHere[0] = 0;
    offsetHere[1] = 0;
    offsetZ = -task->stepZ;
    PsxApplyMatrix((PsxMatrix *)facingMatrix, (EffectScratchVector *)offsetHere, (PsxVectorResult *)((char *)matrixEnd + 2));
    *(int *)((char *)matrixEnd + 2) += task->x;
    *(int *)((char *)matrixDepth + 2) += task->y;
    *(int *)((char *)matrixDepth + 6) += task->z;
    scaleZ = task->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(3, joker2Set);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 35) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame == 25) {
            ShowTargetHit(task->target);
        }
        if (task->frame < 4) {
            task->valueC += task->stepC;
        }
        if (task->frame >= 25) {
            task->stepX += 128;
            task->valueC -= task->stepD;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one of the two rims of light in front of and behind the middle model of
 *      the Joker2 attack.
 * HOW: Waits 3 frames and grows until frame 11. From frame 25 it rolls, shrinks and moves in to
 *      the middle model. Ends on frame 35. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EE1A6 ff7 DrawJoker2Rim */
void DrawJoker2Rim(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 offsetHere[2];
    s16 offsetZ;
    int notUsed;
    int facingMatrix[8];
    int curMatrix[4];
    int matrixEnd[1];
    int matrixDepth[2];
    int spare[2];
    s16 facingRoom[2];
    s16 facingZWord;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame < 3) {
        if (!battlePaused) {
            task->frame++;
        }
    } else {
        theTurn[0] = 0;
        theTurn[1] = task->stepY;
        angleZ = task->stepX;
        PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)curMatrix);
        facingRoom[0] = 0;
        facingRoom[1] = task->stepY;
        facingZWord = 0;
        PsxRotMatrix((EffectScratchVector *)facingRoom, (PsxTurnMatrix *)facingMatrix);
        offsetHere[0] = 0;
        offsetHere[1] = 0;
        offsetZ = -task->stepZ;
        PsxApplyMatrix((PsxMatrix *)facingMatrix, (EffectScratchVector *)offsetHere, (PsxVectorResult *)((char *)matrixEnd + 2));
        *(int *)((char *)matrixEnd + 2) += task->x;
        *(int *)((char *)matrixDepth + 2) += task->y;
        *(int *)((char *)matrixDepth + 6) += task->z;
        scaleZ = task->valueC;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = GetDrawingOfSet(4, joker2Set);
        request->flags = 40;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 32;
        request->palette = 0;
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
        if (task->frame >= 35) {
            task->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            if (task->frame < 11) {
                task->valueC += task->stepC;
            }
            if (task->frame >= 25) {
                task->stepX += 128;
                task->valueC -= task->stepD;
                task->stepZ -= task->valueB;
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Draws one of the two rings in front of and behind the middle model of the
 *      Joker2 attack.
 * HOW: Waits until frame 15, then rolls and shrinks from twice its size. A second model is
 *      drawn up to four times behind it as an after-image, a little larger, each with its own
 *      lag and fade from two tables. From frame 25 the ring moves in to the middle model. Ends
 *      on frame 35. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EE403 ff7 DrawJoker2Ring */
void DrawJoker2Ring(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 offsetHere[2];
    s16 offsetZ;
    int notUsed;
    int oneValue;
    int i;
    int viewMatrixNow[8];
    int curMatrix[4];
    int matrixEnd[1];
    int matrixDepth[2];
    int spare[2];
    s16 facingRoom[2];
    s16 facingZWord;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame < 15) {
        if (!battlePaused) {
            task->frame++;
        }
    } else {
        theTurn[0] = 0;
        theTurn[1] = task->stepY;
        angleZ = task->stepX;
        PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)curMatrix);
        facingRoom[0] = 0;
        facingRoom[1] = task->stepY;
        facingZWord = 0;
        PsxRotMatrix((EffectScratchVector *)facingRoom, (PsxTurnMatrix *)viewMatrixNow);
        offsetHere[0] = 0;
        offsetHere[1] = 0;
        offsetZ = -task->stepZ;
        PsxApplyMatrix((PsxMatrix *)viewMatrixNow, (EffectScratchVector *)offsetHere, (PsxVectorResult *)((char *)matrixEnd + 2));
        *(int *)((char *)matrixEnd + 2) += task->x;
        *(int *)((char *)matrixDepth + 2) += task->y;
        *(int *)((char *)matrixDepth + 6) += task->z;
        scaleZ = task->valueC;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)viewMatrixNow);
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixNow);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrixNow);
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = GetDrawingOfSet(1, joker2Set);
        request->flags = 160;
        request->textureScroll = 0;
        request->fade = 0;
        request->texturePage = 0;
        request->palette = 0;
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
        request->flags = 168;
        request->model = GetDrawingOfSet(2, joker2Set);
        for (i = 0; i < 4; i++) {
            oneValue = joker2ImageLags[i] + (task->frame - 15) * 256;
            if (oneValue < 0x800 || oneValue >= 0x1000) {
                continue;
            }
            angleZ = oneValue;
            PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)curMatrix);
            oneValue = scaleX + task->stepC;
            oneValue = oneValue > task->valueD ? task->valueD : oneValue;
            scaleZ = oneValue;
            curScaleY = scaleZ;
            scaleX = curScaleY;
            PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
            PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)viewMatrixNow);
            PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixNow);
            PsxSetTransMatrix((PsxMatrixNode *)viewMatrixNow);
            PsxSetFarColour(0, 0, 0);
            request->fade = joker2ImageFades[i];
            effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
        }
        if (task->frame >= 35) {
            task->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            if (task->frame < 23) {
                task->stepX += 256;
                task->valueC -= task->stepC;
            }
            if (task->frame >= 25) {
                task->stepX += 128;
                task->valueC -= task->stepD;
                task->stepZ -= task->valueB;
            }
            task->frame++;
        }
    }
}
