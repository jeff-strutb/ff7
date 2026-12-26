#include "game.h"

/* WHAT IT DOES: Loads the drawings of the second diamond card: 3 models from the folder
 *      SPECIAL/DIA2.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004EF610 ff7 LoadDiamondSilenceDrawings */
void LoadDiamondSilenceDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !diamondSilenceDrawings) {
        fileCount = 3;
        files = diamondSilenceFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/DIA2", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&diamondSilenceDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the second diamond card, an attack of an enemy that throws a playing
 *      card: after the hit the sign of silence turns in before the target.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004EF6A0 ff7 PlayDiamondSilence */
void PlayDiamondSilence(int targetMask, int attacker)
{
    LoadDiamondSilenceDrawings();
    StartDiamondSilence(targetMask, attacker);
}

/* WHAT IT DOES: Remembers who throws the card at whom and starts the first task of the second
 *      diamond card.
 * HOW: Starts the task that changes the packet buffer of the effects each frame. The card is
 *      thrown at the lowest slot of the mask only.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004EF6BA ff7 StartDiamondSilence */
void StartDiamondSilence(int targetMask, int attacker)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    diamondSilenceTargets = targetMask;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targetMask & 1 << slot) {
            found++;
            if (found == 1) {
                diamondSilenceTarget = slot;
            }
        }
    }
    diamondSilenceAttacker = attacker;
    StartEffectTask((int)BeginDiamondSilence);
}

/* WHAT IT DOES: Starts the task that throws the card and the task that waits for its end.
 * HOW: Runs once and ends itself. Both tasks get the place of the target; the places at the
 *      attacker are noted as well.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EF74B ff7 BeginDiamondSilence */
void BeginDiamondSilence(void)
{
    s16 *newTask;
    int targetPlace;
    int targetPlaceZ;

    newTask = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *newTask = 0xffff;
    GetActorBonePosition(diamondSilenceTarget, battleActorStates[diamondSilenceTarget].centerPart, (PointWork *)&targetPlace);
    newTask = (s16 *)(StartEffectTask((int)RunDiamondSilenceCard) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetPlace;
    NoteDiamondSilencePlaces();
    newTask = (s16 *)(StartEffectTask((int)AwaitDiamondSilenceEnd) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetPlace;
}

/* WHAT IT DOES: Runs the throw of the card of the second diamond card.
 * HOW: Frame 2 shows the card at the attacker, frame 24 brings it before the camera, frame 72
 *      sends it from the camera to the target. The way from the camera to the target gives the
 *      turn of the card and a step of a twelfth of the distance. Each part has its own sound.
 *      The task ends at 90.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EF7EF ff7 RunDiamondSilenceCard */
void RunDiamondSilenceCard(void)
{
    MovingEffectTask *newTask;
    int turnMatrix[8];
    EffectTask *task;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unusedStore[2];
    int angle;
    int distance_word;
    int spare[2];
    int turnAxis;
    int oneAxisY;
    int unused[2];

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 2) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondSilenceDrawnCard)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)diamondSilenceHandX;
            distance_word = battleActorStates[diamondSilenceAttacker].y - diamondSilenceHandY;
            if (distance_word < 0) {
                distance_word *= -1;
            }
            newTask->valueA = distance_word;
            newTask->stepY = 0xfed4;
            newTask->valueD = 0x2000;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)diamondSilenceHandX), 469);
        }
        if (task->frame == 24) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondSilenceScreenCard)];
            newTask->y = 0xfef6;
            newTask->stepY = 33;
            newTask->valueC = 0;
            PlayEffectSound(32, 64, 470);
        }
        if (task->frame == 72) {
            GetActorBonePosition(diamondSilenceTarget, battleActorStates[diamondSilenceTarget].centerPart, (PointWork *)((int)task + 4));
            directionX = task->x - cameraEyeX;
            directionY = 0;
            myDirectionZ = task->z - cameraEyeZ;
            distance_word = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            distance_word = PsxSquareRoot0(distance_word) / 12;
            angle = AngleBetweenVectors((ScaleWork *)diamondSilenceFrontVector, (ScaleWork *)&directionX, (EffectScratchWork *)&turnAxis);
            BuildAxisAngleMatrix(angle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)&turnAxis);
            PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)diamondSilenceFrontVector, (EffectScratchWork *)&directionX);
            if (oneAxisY < 0) {
                angle *= -1;
            }
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondSilenceFlyingCard)];
            newTask->x = cameraEyeX;
            newTask->y = task->y;
            newTask->z = cameraEyeZ;
            newTask->stepX = distance_word * directionX >> 12;
            newTask->stepY = 0;
            newTask->stepZ = distance_word * myDirectionZ >> 12;
            newTask->valueC = angle;
            newTask->valueD = 0x2666;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 471);
        }
        if (task->frame >= 90) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the card that the attacker brings up and throws into the air.
 * HOW: For 8 frames the card swings up from the ground under the hand of the attacker by a
 *      quarter turn around the hand. Then it flies up, faster by a sixth each frame. Ends at
 *      18.
 * Entry: none; reads the running effect task; valueA is the height of the hand over the ground.
 * Exit: nothing. */
/* @implements 0x004EFAC0 ff7 DrawDiamondSilenceDrawnCard */
void DrawDiamondSilenceDrawnCard(void)
{
    ShownEffectTask *card;
    s16 rollKept[2];
    s16 rollZ;
    s16 offsetNow[2];
    s16 liftZ;
    int notUsed;
    int tipAngle;
    int swingMatrix[8];
    int matrixNow[4];
    int matrixPlace[2];
    int shiftZ[2];
    s16 angles[2];
    s16 oneTurnZ;
    ModelDrawRequest *modelRequestNow;
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    card = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (card->frame <= 8) {
        tipAngle = card->frame * 128;
    } else {
        tipAngle = 0x400;
    }
    angles[0] = 0;
    angles[1] = diamondSilenceAttackerTurn;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrixNow);
    BuildAxisAngleMatrix(-tipAngle, (PsxMatrix *)swingMatrix, (EffectScratchWork *)diamondSilenceSideVector);
    PsxMulMatrix2((PsxMatrix *)matrixNow, (PsxMatrixNode *)swingMatrix);
    offsetNow[0] = 0;
    offsetNow[1] = card->valueA;
    liftZ = 0;
    PsxApplyMatrixSV((PsxMatrix *)swingMatrix, (EffectScratchVector *)offsetNow, (PointWork *)offsetNow);
    rollKept[0] = 0;
    rollKept[1] = 0;
    rollZ = 0x800;
    PsxRotMatrix((EffectScratchVector *)rollKept, (PsxTurnMatrix *)matrixNow);
    PsxMulMatrix2((PsxMatrix *)swingMatrix, (PsxMatrixNode *)matrixNow);
    *(int *)((char *)matrixPlace + 2) = card->x + offsetNow[0];
    *(int *)((char *)matrixPlace + 6) = card->y + offsetNow[1];
    *(int *)((char *)shiftZ + 2) = card->z + liftZ;
    curScaleZ = card->valueD;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)&scale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrixNow, (PsxMatrixNode *)matrixNow);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
    modelRequestNow = (ModelDrawRequest *)GetScratchpad(0);
    modelRequestNow->model = GetDrawingOfSet(0, diamondSilenceDrawings);
    modelRequestNow->flags = 0;
    modelRequestNow->textureScroll = 0;
    modelRequestNow->fade = 128;
    modelRequestNow->texturePage = 32;
    modelRequestNow->palette = 0;
    effectPacketPointer = DrawEffectModel(modelRequestNow, battleOrderingTable + 112, 12, effectPacketPointer);
    if (card->frame >= 18) {
        card->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (card->frame >= 8) {
            card->y += card->stepY;
            card->stepY += card->stepY / 6;
        }
        card->frame++;
    }
}

/* WHAT IT DOES: Draws the card large in front of the camera and turns it over.
 * HOW: The place is counted from the camera, not from the battle. The card comes down from the
 *      top in 8 frames, hangs swaying for 32 frames, turns half around in twelve of them, then
 *      falls out of the picture faster and faster. Ends at 48.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EFD15 ff7 DrawDiamondSilenceScreenCard */
void DrawDiamondSilenceScreenCard(void)
{
    ShownEffectTask *card;
    s16 tilt[2];
    s16 tiltAngleZ;
    int oneSpare[3];
    int swayAngleNow;
    int turnMatrixHere[8];
    int cardMatrix[4];
    int shiftXY[2];
    int theShiftZ[2];
    s16 curTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int unused[4];

    card = (ShownEffectTask *)&effectTasks[currentEffectTask];
    tilt[0] = 0x400;
    tilt[1] = 0;
    tiltAngleZ = 0;
    PsxRotMatrix((EffectScratchVector *)tilt, (PsxTurnMatrix *)cardMatrix);
    *(int *)((char *)shiftXY + 2) = 0;
    *(int *)((char *)shiftXY + 6) = card->y - 40;
    *(int *)((char *)theShiftZ + 2) = 896;
    curTurn[0] = 0;
    curTurn[1] = card->valueC;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)curTurn, (PsxTurnMatrix *)turnMatrixHere);
    PsxMulMatrix2((PsxMatrix *)turnMatrixHere, (PsxMatrixNode *)cardMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)cardMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)cardMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, diamondSilenceDrawings);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (card->frame >= 48) {
        card->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (card->frame < 8) {
            card->y += card->stepY;
            card->stepY -= card->stepY >> 5;
            if (card->stepY < 2) {
                card->stepY = 1;
            }
        } else if (card->frame < 40) {
            swayAngleNow = (card->frame - 8) * 128;
            card->y = PsxSin(swayAngleNow) * 24 >> 12;
            if (card->frame >= 22 && card->frame < 34) {
                card->valueC -= 170;
            }
        } else {
            card->y += card->stepY;
            card->stepY += card->stepY >> 2;
        }
        card->frame++;
    }
}

/* WHAT IT DOES: Draws the card that flies from the camera to the target.
 * HOW: Its step grows by a sixteenth each frame. In frame 10 the hit mark shows, 280 or 24
 *      depending on the side of the screen, with its sound. The card fades from frame 12 on and
 *      ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004EFF50 ff7 DrawDiamondSilenceFlyingCard */
void DrawDiamondSilenceFlyingCard(void)
{
    MovingEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    int curSpare[3];
    int soundPan;
    int thisUnused[8];
    int matrixSpace[4];
    int matrixPlace[2];
    int curShiftZ[2];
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
    *(int *)((char *)matrixPlace + 2) = task->x;
    *(int *)((char *)matrixPlace + 6) = task->y;
    *(int *)((char *)curShiftZ + 2) = task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrixSpace, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrixSpace, (PsxMatrixNode *)matrixSpace);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixSpace);
    PsxSetTransMatrix((PsxMatrixNode *)matrixSpace);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, diamondSilenceDrawings);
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
                StartHitMark(diamondSilenceTarget, 280);
            } else {
                StartHitMark(diamondSilenceTarget, 24);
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

/* WHAT IT DOES: Notes where the attacker holds the card and which way the attacker faces.
 * HOW: The place lies 224 over a body part of the attacker. The axes to the front and to the
 *      side are turned with the attacker; nothing reads those two again.
 * Entry: none; reads who the attacker is.
 * Exit: nothing; the places are in globals. */
/* @implements 0x004F019C ff7 NoteDiamondSilencePlaces */
void NoteDiamondSilencePlaces(void)
{
    int turnMatrix[8];
    s16 theTurn[2];
    s16 turnZ;

    GetActorBonePosition(diamondSilenceAttacker, battleActorStates[diamondSilenceAttacker].attachPart10, (PointWork *)diamondSilenceHandX);
    diamondSilenceHandY -= 224;
    diamondSilenceAttackerTurn = battleActorStates[diamondSilenceAttacker].turnY;
    theTurn[0] = 0;
    theTurn[1] = diamondSilenceAttackerTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)diamondSilenceFrontVector, (EffectScratchWork *)diamondSilenceFrontAxis);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)diamondSilenceSideVector, (EffectScratchWork *)diamondSilenceSideAxis);
}

/* WHAT IT DOES: Waits until the card has hit and starts the second part of the second diamond
 *      card.
 * HOW: Starts it in frame 90 and ends itself.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F0249 ff7 AwaitDiamondSilenceEnd */
void AwaitDiamondSilenceEnd(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 90) {
            PlayDiamondSilenceSign(diamondSilenceTarget, diamondSilenceAttacker);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the sign before the target and its sound.
 * HOW: The sound comes from the side of the targets.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F02AD ff7 PlayDiamondSilenceSign */
void PlayDiamondSilenceSign(int target, int attacker)
{
    StartDiamondSilenceSign(target, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(diamondSilenceTargets), 84);
}

/* WHAT IT DOES: Starts the task of the sign that shows before the target.
 * HOW: The sign stands before the target as far as its body reaches and 224 more, but not
 *      further than 1900. Its size goes with that distance too, but not over 1266.
 * Entry: the target and the acting actor, who is not used.
 * Exit: nothing. */
/* @implements 0x004F02DE ff7 StartDiamondSilenceSign */
void StartDiamondSilenceSign(int target, int attacker)
{
    MovingEffectTask *task;
    int distance;

    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondSilenceSign)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 4));
    task->stepX = 0;
    task->stepY = battleActorStates[target].turnY;
    distance = battleActorStates[target].bodyRadius + 224;
    if (distance > 0x76c) {
        distance = 0x76c;
    }
    task->stepZ = distance;
    task->valueB = distance / 16;
    if (distance > 0x4f2) {
        distance = 0x4f2;
    }
    task->valueC = 0;
    task->stepC = (distance << 12) / 250 / 8;
    task->valueD = target;
}

/* WHAT IT DOES: Draws the sign that turns in before the target and goes into it.
 * HOW: Grows for 8 frames while it makes a full turn, stays, then moves back into the target
 *      from frame 12 on. There a second model that can fade takes its place. Frame 20 tells the
 *      battle of the hit; the task ends at 28.
 * Entry: none; reads the running effect task; stepZ is the distance to the target, valueC the
 *        size.
 * Exit: nothing. */
/* @implements 0x004F03D0 ff7 DrawDiamondSilenceSign */
void DrawDiamondSilenceSign(void)
{
    s16 theTurn[2];
    s16 ownRoll;
    MovingEffectTask *sign;
    s16 myFront[2];
    s16 offsetZ;
    int notUsed;
    int facingMatrix[8];
    int signMatrix[4];
    int matrixPlace[1];
    int curShiftZ[2];
    int unused;
    s16 facingStore[2];
    s16 facingZLocal;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    sign = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = sign->stepY;
    ownRoll = sign->stepX;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)signMatrix);
    facingStore[0] = 0;
    facingStore[1] = sign->stepY;
    facingZLocal = 0;
    PsxRotMatrix((EffectScratchVector *)facingStore, (PsxTurnMatrix *)facingMatrix);
    myFront[0] = 0;
    myFront[1] = 0;
    offsetZ = -sign->stepZ;
    PsxApplyMatrix((PsxMatrix *)facingMatrix, (EffectScratchVector *)myFront, (PsxVectorResult *)((char *)matrixPlace + 2));
    *(int *)((char *)matrixPlace + 2) += sign->x;
    *(int *)((char *)curShiftZ + 2) += sign->y;
    *(int *)((char *)curShiftZ + 6) += sign->z;
    scaleZ = sign->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)signMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)signMatrix, (PsxMatrixNode *)signMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)signMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)signMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, diamondSilenceDrawings);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (sign->frame >= 12) {
        request->flags = 8;
        request->fade -= sign->frame * 8 + (-96);
        request->model = GetDrawingOfSet(2, diamondSilenceDrawings);
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (sign->frame >= 28) {
        sign->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (sign->frame == 20) {
            ShowTargetHit(sign->valueD);
        }
        if (sign->frame < 8) {
            sign->stepX += 512;
            sign->valueC += sign->stepC;
        } else if (sign->frame >= 12) {
            sign->stepZ -= sign->valueB;
        }
        sign->frame++;
    }
}
