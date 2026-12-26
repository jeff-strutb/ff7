#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named JOKER1,
 *      the joker of a pack of cards, unless they are there already.
 * HOW: Asks for the 2 files of the folder SPECIAL/JOKER1 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004EE7E0 ff7 LoadJoker1Drawings */
void LoadJoker1Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !joker1Set) {
        fileCount = 2;
        drawings = joker1Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/joker1", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&joker1Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy attack number 50, a joker drawn from a pack of
 *      cards that calls a creature to the target. The game's name for its files is JOKER1.
 * HOW: Loads the drawings when needed and starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: always 0. */
/* @implements 0x004EE870 ff7 StartJokerEffect */
int StartJokerEffect(int targets, int attacker)
{
    LoadJoker1Drawings();
    StartJoker1Tasks(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of the Joker1 attack and notes who takes part.
 * HOW: Starts the task that swaps the packet buffers. The first target of the mask is the one
 *      the card flies to.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004EE88C ff7 StartJoker1Tasks */
void StartJoker1Tasks(int targets, int attacker)
{
    int found;
    int i;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    joker1Targets = targets;
    i = 0;
    for (found = 0; i < 10; i++) {
        if (targets & 1 << i) {
            found++;
            if (found == 1) {
                joker1Target = i;
            }
        }
    }
    joker1Attacker = attacker;
    StartEffectTask((int)PlaceJoker1);
}

/* WHAT IT DOES: Finds the places for the Joker1 attack and starts its two tasks.
 * HOW: Both tasks, the card and the wait for the creature, get the middle of the target. The
 *      task runs only once.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EE91D ff7 PlaceJoker1 */
void PlaceJoker1(void)
{
    s16 *task;
    int placeXY;
    int restOfPlace;

    task = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *task = 0xffff;
    GetActorBonePosition(joker1Target, battleActorStates[joker1Target].centerPart, (PointWork *)&placeXY);
    task = (s16 *)(StartEffectTask((int)RunJoker1Card) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)task + 4) = *(Block8 *)&placeXY;
    PlaceJoker1Hand();
    task = (s16 *)(StartEffectTask((int)WaitForJoker1Creature) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)task + 4) = *(Block8 *)&placeXY;
}

/* WHAT IT DOES: Runs the card of the Joker1 attack frame by frame.
 * HOW: Frame 2 throws the card up from the attacker's hand with sound 469. Frame 24 lets it
 *      fall in front of the camera, where it turns over, with sound 470. Frame 72 sends it from
 *      the camera to the target with sound 471, a twelfth of the way a frame and turned along
 *      the way. Ends on frame 90. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EE9C1 ff7 RunJoker1Card */
void RunJoker1Card(void)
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
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker1Rise)];
            *(Block8 *)((char *)child + 4) = *(Block8 *)joker1HandX;
            ownDistance = battleActorStates[joker1Attacker].y - joker1HandY;
            if (ownDistance < 0) {
                ownDistance *= -1;
            }
            child->valueA = ownDistance;
            child->stepY = 0xfed4;
            child->valueD = 0x2000;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)joker1HandX), 469);
        }
        if (task->frame == 24) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker1Close)];
            child->y = 0xfef6;
            child->stepY = 33;
            child->valueC = 0;
            PlayEffectSound(32, 64, 470);
        }
        if (task->frame == 72) {
            GetActorBonePosition(joker1Target, battleActorStates[joker1Target].centerPart, (PointWork *)((int)task + 4));
            directionX = task->x - cameraEyeX;
            directionY = 0;
            wayZ = task->z - cameraEyeZ;
            ownDistance = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            ownDistance = PsxSquareRoot0(ownDistance) / 12;
            angle = AngleBetweenVectors((ScaleWork *)joker1Forward, (ScaleWork *)&directionX, (EffectScratchWork *)&myAxisX);
            BuildAxisAngleMatrix(angle, (PsxMatrix *)matrix, (EffectScratchWork *)&myAxisX);
            PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)joker1Forward, (EffectScratchWork *)&directionX);
            if (oneAxisY < 0) {
                angle *= -1;
            }
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJoker1Flight)];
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

/* WHAT IT DOES: Draws the card of the Joker1 attack as it is thrown up by the attacker.
 * HOW: For 8 frames the card swings up from the ground about the attacker's hand by a quarter
 *      turn, then it flies straight up faster and faster. Ends on frame 18. Stands still while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EEC92 ff7 DrawJoker1Rise */
void DrawJoker1Rise(void)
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
    curTurn[1] = joker1HandTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)curTurn, (PsxTurnMatrix *)matrixNow);
    BuildAxisAngleMatrix(-swing, (PsxMatrix *)swingMatrix, (EffectScratchWork *)joker1SwingAxis);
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
    request->model = GetDrawingOfSet(0, joker1Set);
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

/* WHAT IT DOES: Shows the card of the Joker1 attack close in front of the camera.
 * HOW: The card comes down from above for 8 frames, more and more slowly, and floats up and
 *      down until frame 40. From frame 22 to 33 it turns about its upright axis by half a turn.
 *      Then it falls out of the picture and the task ends on frame 48. The matrix is not joined
 *      with the camera's. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EEEE7 ff7 DrawJoker1Close */
void DrawJoker1Close(void)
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
    request->model = GetDrawingOfSet(0, joker1Set);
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

/* WHAT IT DOES: Draws the card of the Joker1 attack as it flies from the camera to the target.
 * HOW: Moves faster by a sixteenth a frame. On frame 10 the target gets a hit mark, whose kind
 *      goes by the side of the screen, and sound 472 is played. From frame 12 the second model
 *      takes the place of the card and fades out; the task ends on frame 20. Stands still while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EF122 ff7 DrawJoker1Flight */
void DrawJoker1Flight(void)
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
    request->model = GetDrawingOfSet(0, joker1Set);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 12) {
        request->flags = 8;
        request->fade = 128 - (task->frame - 12) * 16;
        request->model = GetDrawingOfSet(1, joker1Set);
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
                StartHitMark(joker1Target, 280);
            } else {
                StartHitMark(joker1Target, 24);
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

/* WHAT IT DOES: Finds the place and the turn of the attacker's hand in the Joker1 attack.
 * HOW: Takes the eleventh attach part and goes 224 up. Also turns two fixed directions with the
 *      attacker, which nothing reads.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004EF384 ff7 PlaceJoker1Hand */
void PlaceJoker1Hand(void)
{
    int matrix[8];
    s16 thisTurn[2];
    s16 turnZ;

    GetActorBonePosition(joker1Attacker, battleActorStates[joker1Attacker].attachPart10, (PointWork *)joker1HandX);
    joker1HandY -= 224;
    joker1HandTurn = battleActorStates[joker1Attacker].turnY;
    thisTurn[0] = 0;
    thisTurn[1] = joker1HandTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)matrix);
    PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)joker1Forward, (EffectScratchWork *)joker1TurnedForward);
    PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)joker1SwingAxis, (EffectScratchWork *)joker1TurnedAxis);
}

/* WHAT IT DOES: Waits until the card of the Joker1 attack has flown and then starts its
 *      creature.
 * HOW: Counts 90 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EF431 ff7 WaitForJoker1Creature */
void WaitForJoker1Creature(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 90) {
            StartJoker1Creature(joker1Target, joker1Attacker);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the creature of the Joker1 attack.
 * HOW: Starts one task; what is given is not used.
 * Entry: the target and the actor that attacks; neither is used.
 * Exit: nothing. */
/* @implements 0x004EF495 ff7 StartJoker1Creature */
void StartJoker1Creature(int target, int attacker)
{
    StartEffectTask((int)PlaceJoker1Creature);
}

/* WHAT IT DOES: Finds the place for the creature of the Joker1 attack and starts its task.
 * HOW: The creature gets the place of the target's eleventh attach part and the turn of the
 *      target. The task runs only once.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EF4A7 ff7 PlaceJoker1Creature */
void PlaceJoker1Creature(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = &effectTasks[StartEffectTask((int)RunJoker1Creature)];
    GetActorBonePosition(joker1Target, battleActorStates[joker1Target].attachPart10, (PointWork *)((int)task + 4));
    task->stepX = battleActorStates[joker1Target].turnY;
}

/* WHAT IT DOES: Runs the creature of the Joker1 attack frame by frame.
 * HOW: Message 1 on frame 1 lets the effect creature appear at the target, message 2 on frame
 *      32 sends it away. Sound 420 comes on frame 17 and the target is hit on frame 36. Ends on
 *      frame 50. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EF528 ff7 RunJoker1Creature */
void RunJoker1Creature(void)
{
    EffectTask *task;
    ImpactRecord *message;

    task = &effectTasks[currentEffectTask];
    if (task->frame == 1) {
        message = NewEffectMessage(1);
        *(Block8 *)((char *)message + 4) = *(Block8 *)((char *)task + 4);
        message->angle = task->stepX;
    } else if (task->frame == 17) {
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 420);
    } else if (task->frame == 32) {
        NewEffectMessage(2);
    }
    if (task->frame >= 50) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame == 36) {
            ShowTargetHit(joker1Target);
        }
        task->frame++;
    }
}
