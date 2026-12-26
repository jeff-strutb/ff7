#include "game.h"

/* WHAT IT DOES: Loads the drawings of the first heart card: 2 models from the folder
 *      special/heart1.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004F6A60 ff7 LoadHeartSparkleDrawings */
void LoadHeartSparkleDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !heartSparkleDrawings) {
        fileCount = 2;
        files = heartSparkleFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("special/heart1", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&heartSparkleDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the first heart card, an attack of an enemy that throws a playing card:
 *      after the hit the target sparkles all over.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F6AF0 ff7 PlayHeartSparkle */
void PlayHeartSparkle(int targetMask, int attacker)
{
    LoadHeartSparkleDrawings();
    StartHeartSparkle(targetMask, attacker);
}

/* WHAT IT DOES: Remembers who throws the card at whom and starts the first task of the first
 *      heart card.
 * HOW: Starts the task that changes the packet buffer of the effects each frame. The card is
 *      thrown at the lowest slot of the mask only.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F6B0A ff7 StartHeartSparkle */
void StartHeartSparkle(int targetMask, int attacker)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    heartSparkleTargets = targetMask;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targetMask & 1 << slot) {
            found++;
            if (found == 1) {
                heartSparkleTarget = slot;
            }
        }
    }
    heartSparkleAttacker = attacker;
    StartEffectTask((int)BeginHeartSparkle);
}

/* WHAT IT DOES: Starts the task that throws the card and the task that waits for its end.
 * HOW: Runs once and ends itself. Both tasks get the place of the target; the places at the
 *      attacker are noted as well.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F6B9B ff7 BeginHeartSparkle */
void BeginHeartSparkle(void)
{
    s16 *newTask;
    int targetPlace;
    int targetPlaceZ;

    newTask = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *newTask = 0xffff;
    GetActorBonePosition(heartSparkleTarget, battleActorStates[heartSparkleTarget].centerPart, (PointWork *)&targetPlace);
    newTask = (s16 *)(StartEffectTask((int)RunHeartSparkleCard) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetPlace;
    NoteHeartSparklePlaces();
    newTask = (s16 *)(StartEffectTask((int)AwaitHeartSparkleEnd) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetPlace;
}

/* WHAT IT DOES: Runs the throw of the card of the first heart card.
 * HOW: Frame 2 shows the card at the attacker, frame 24 brings it before the camera, frame 72
 *      sends it from the camera to the target. The way from the camera to the target gives the
 *      turn of the card and a step of a twelfth of the distance. Each part has its own sound.
 *      The task ends at 90.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F6C3F ff7 RunHeartSparkleCard */
void RunHeartSparkleCard(void)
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
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeartSparkleDrawnCard)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)heartSparkleHandX;
            distance_word = battleActorStates[heartSparkleAttacker].y - heartSparkleHandY;
            if (distance_word < 0) {
                distance_word *= -1;
            }
            newTask->valueA = distance_word;
            newTask->stepY = 0xfed4;
            newTask->valueD = 0x2000;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)heartSparkleHandX), 469);
        }
        if (task->frame == 24) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeartSparkleScreenCard)];
            newTask->y = 0xfef6;
            newTask->stepY = 33;
            newTask->valueC = 0;
            PlayEffectSound(32, 64, 470);
        }
        if (task->frame == 72) {
            GetActorBonePosition(heartSparkleTarget, battleActorStates[heartSparkleTarget].centerPart, (PointWork *)((int)task + 4));
            directionX = task->x - cameraEyeX;
            directionY = 0;
            myDirectionZ = task->z - cameraEyeZ;
            distance_word = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            distance_word = PsxSquareRoot0(distance_word) / 12;
            angle = AngleBetweenVectors((ScaleWork *)heartSparkleFrontVector, (ScaleWork *)&directionX, (EffectScratchWork *)&turnAxis);
            BuildAxisAngleMatrix(angle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)&turnAxis);
            PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)heartSparkleFrontVector, (EffectScratchWork *)&directionX);
            if (oneAxisY < 0) {
                angle *= -1;
            }
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeartSparkleFlyingCard)];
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
/* @implements 0x004F6F10 ff7 DrawHeartSparkleDrawnCard */
void DrawHeartSparkleDrawnCard(void)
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
    angles[1] = heartSparkleAttackerTurn;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrixNow);
    BuildAxisAngleMatrix(-tipAngle, (PsxMatrix *)swingMatrix, (EffectScratchWork *)heartSparkleSideVector);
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
    modelRequestNow->model = GetDrawingOfSet(0, heartSparkleDrawings);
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
/* @implements 0x004F7165 ff7 DrawHeartSparkleScreenCard */
void DrawHeartSparkleScreenCard(void)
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
    request->model = GetDrawingOfSet(0, heartSparkleDrawings);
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
 *      depending on the side of the screen, with its sound. The card fades from frame 12 on,
 *      drawn as a second model that can fade, and ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F73A0 ff7 DrawHeartSparkleFlyingCard */
void DrawHeartSparkleFlyingCard(void)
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
    request->model = GetDrawingOfSet(0, heartSparkleDrawings);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 12) {
        request->flags = 8;
        request->fade = 128 - (task->frame - 12) * 16;
        request->model = GetDrawingOfSet(1, heartSparkleDrawings);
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
                StartHitMark(heartSparkleTarget, 280);
            } else {
                StartHitMark(heartSparkleTarget, 24);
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
/* @implements 0x004F7602 ff7 NoteHeartSparklePlaces */
void NoteHeartSparklePlaces(void)
{
    int turnMatrix[8];
    s16 theTurn[2];
    s16 turnZ;

    GetActorBonePosition(heartSparkleAttacker, battleActorStates[heartSparkleAttacker].attachPart10, (PointWork *)heartSparkleHandX);
    heartSparkleHandY -= 224;
    heartSparkleAttackerTurn = battleActorStates[heartSparkleAttacker].turnY;
    theTurn[0] = 0;
    theTurn[1] = heartSparkleAttackerTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)heartSparkleFrontVector, (EffectScratchWork *)heartSparkleFrontAxis);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)heartSparkleSideVector, (EffectScratchWork *)heartSparkleSideAxis);
}

/* WHAT IT DOES: Waits until the card has hit and starts the second part of the first heart
 *      card.
 * HOW: Starts it in frame 90 and ends itself.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F76AF ff7 AwaitHeartSparkleEnd */
void AwaitHeartSparkleEnd(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 90) {
            PlayHeartSparkles(heartSparkleTarget, heartSparkleAttacker);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the sparkling of the target and its sound.
 * HOW: The sound comes from the side of the targets.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F7713 ff7 PlayHeartSparkles */
void PlayHeartSparkles(int target, int attacker)
{
    StartHeartSparkles(target, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(heartSparkleTargets), 6);
}

/* WHAT IT DOES: Starts the task that lets the target sparkle.
 * HOW: Sets the row of the picture, its palette and its texture page.
 * Entry: the target and the acting actor, who is not used.
 * Exit: nothing. */
/* @implements 0x004F7744 ff7 StartHeartSparkles */
void StartHeartSparkles(int target, int attacker)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunHeartSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->textureRow = 0;
    task->stepY = 0x7807;
    task->stepC = 58;
}

/* WHAT IT DOES: Lets the target sparkle all over its body.
 * HOW: Two sparks a frame, each 1 to 4 body parts on from the last one, up to 250 away from it
 *      and of a random size. Frame 30 tells the battle of the hit and ends the task.
 * Entry: none; reads the running effect task; valueB is the target, valueC the body part.
 * Exit: nothing. */
/* @implements 0x004F7794 ff7 RunHeartSparkles */
void RunHeartSparkles(void)
{
    ShownEffectTask *newTask;
    int index;
    int curUnused;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!battlePaused) {
        for (index = 0; index < 2; index++) {
            task->valueC = (task->valueC + (rand() & 3) + 1) % battleActorStates[task->valueB].partCount;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawHeartSparkle)];
            GetActorBonePosition(task->valueB, task->valueC, (PointWork *)((int)newTask + 4));
            newTask->x += rand() % 500 - 250;
            newTask->y += rand() % 500 - 250;
            newTask->z += rand() % 500 - 250;
            newTask->textureRow = task->textureRow;
            newTask->stepY = task->stepY;
            newTask->stepZ = (rand() & 0xfff) + 0x1000;
            newTask->stepC = task->stepC;
        }
        task->frame++;
        if (task->frame >= 30) {
            ShowTargetHit(task->valueB);
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark on the target.
 * HOW: Shows the eight pictures of a row of the first of the battle's effect sheets, 500 nearer
 *      to the camera. A row other than 128 gets one frame more, for which the table has no
 *      entry of its own.
 * Entry: none; reads the running effect task; stepZ is the size.
 * Exit: nothing. */
/* @implements 0x004F792F ff7 DrawHeartSparkle */
void DrawHeartSparkle(void)
{
    ShownEffectTask *task;
    ScreenSpriteRequest *request;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    request = (ScreenSpriteRequest *)GetScratchpad(0);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepZ, -500);
    request->y = 0xfff0;
    request->x = 0xfff0;
    request->u = heartSparkleColumns[task->frame];
    request->v = task->textureRow;
    request->width = 31;
    request->height = 31;
    request->texturePage = task->stepC;
    request->palette = task->stepY;
    request->colour = 0x2e808080;
    request->texture = (int)GetBattleTexture(1, battleResources);
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= (task->textureRow != 128) + 8) {
            task->state = 0xffff;
        }
    }
}
