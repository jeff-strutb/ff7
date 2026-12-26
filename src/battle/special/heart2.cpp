#include "game.h"

/* WHAT IT DOES: Loads the drawings of the second heart card: 2 models, 2 sprites and a picture
 *      from the folder special/heart2.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004F5240 ff7 LoadHeartVortexDrawings */
void LoadHeartVortexDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !heartVortexDrawings) {
        fileCount = 5;
        files = heartVortexFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("special/heart2", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&heartVortexDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the second heart card, an attack of an enemy that throws a playing card:
 *      after the hit a vortex on the ground swallows the targets.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F52D0 ff7 PlayHeartVortex */
void PlayHeartVortex(int targetMask, int attacker)
{
    LoadHeartVortexDrawings();
    StartHeartVortex(targetMask, attacker);
}

/* WHAT IT DOES: Remembers who throws the card at whom and starts the first task of the second
 *      heart card.
 * HOW: Starts the task that changes the packet buffer of the effects each frame. The card is
 *      thrown at the lowest slot of the mask only.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F52EA ff7 StartHeartVortex */
void StartHeartVortex(int targetMask, int attacker)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    heartVortexTargets = targetMask;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targetMask & 1 << slot) {
            found++;
            if (found == 1) {
                heartVortexTarget = slot;
            }
        }
    }
    heartVortexAttacker = attacker;
    StartEffectTask((int)BeginHeartVortex);
}

/* WHAT IT DOES: Starts the task that throws the card and the task that waits for its end.
 * HOW: Runs once and ends itself. Both tasks get the place of the target; the places at the
 *      attacker are noted as well.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F537B ff7 BeginHeartVortex */
void BeginHeartVortex(void)
{
    s16 *newTask;
    int targetPlace;
    int targetPlaceZ;

    newTask = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *newTask = 0xffff;
    GetActorBonePosition(heartVortexTarget, battleActorStates[heartVortexTarget].centerPart, (PointWork *)&targetPlace);
    newTask = (s16 *)(StartEffectTask((int)RunHeartVortexCard) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetPlace;
    NoteHeartVortexPlaces();
    newTask = (s16 *)(StartEffectTask((int)AwaitHeartVortexEnd) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetPlace;
}

/* WHAT IT DOES: Runs the throw of the card of the second heart card.
 * HOW: Frame 2 shows the card at the attacker, frame 24 brings it before the camera, frame 72
 *      sends it from the camera to the target. The way from the camera to the target gives the
 *      turn of the card and a step of a twelfth of the distance. Each part has its own sound.
 *      The task ends at 90.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F541F ff7 RunHeartVortexCard */
void RunHeartVortexCard(void)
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
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeartVortexDrawnCard)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)heartVortexHandX;
            distance_word = battleActorStates[heartVortexAttacker].y - heartVortexHandY;
            if (distance_word < 0) {
                distance_word *= -1;
            }
            newTask->valueA = distance_word;
            newTask->stepY = 0xfed4;
            newTask->valueD = 0x2000;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)heartVortexHandX), 469);
        }
        if (task->frame == 24) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeartVortexScreenCard)];
            newTask->y = 0xfef6;
            newTask->stepY = 33;
            newTask->valueC = 0;
            PlayEffectSound(32, 64, 470);
        }
        if (task->frame == 72) {
            GetActorBonePosition(heartVortexTarget, battleActorStates[heartVortexTarget].centerPart, (PointWork *)((int)task + 4));
            directionX = task->x - cameraEyeX;
            directionY = 0;
            myDirectionZ = task->z - cameraEyeZ;
            distance_word = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            distance_word = PsxSquareRoot0(distance_word) / 12;
            angle = AngleBetweenVectors((ScaleWork *)heartVortexFrontVector, (ScaleWork *)&directionX, (EffectScratchWork *)&turnAxis);
            BuildAxisAngleMatrix(angle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)&turnAxis);
            PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)heartVortexFrontVector, (EffectScratchWork *)&directionX);
            if (oneAxisY < 0) {
                angle *= -1;
            }
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeartVortexFlyingCard)];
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
/* @implements 0x004F56F0 ff7 DrawHeartVortexDrawnCard */
void DrawHeartVortexDrawnCard(void)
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
    angles[1] = heartVortexAttackerTurn;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrixNow);
    BuildAxisAngleMatrix(-tipAngle, (PsxMatrix *)swingMatrix, (EffectScratchWork *)heartVortexSideVector);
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
    modelRequestNow->model = GetDrawingOfSet(0, heartVortexDrawings);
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
/* @implements 0x004F5945 ff7 DrawHeartVortexScreenCard */
void DrawHeartVortexScreenCard(void)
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
    request->model = GetDrawingOfSet(0, heartVortexDrawings);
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
/* @implements 0x004F5B80 ff7 DrawHeartVortexFlyingCard */
void DrawHeartVortexFlyingCard(void)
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
    request->model = GetDrawingOfSet(0, heartVortexDrawings);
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
                StartHitMark(heartVortexTarget, 280);
            } else {
                StartHitMark(heartVortexTarget, 24);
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
/* @implements 0x004F5DCC ff7 NoteHeartVortexPlaces */
void NoteHeartVortexPlaces(void)
{
    int turnMatrix[8];
    s16 theTurn[2];
    s16 turnZ;

    GetActorBonePosition(heartVortexAttacker, battleActorStates[heartVortexAttacker].attachPart10, (PointWork *)heartVortexHandX);
    heartVortexHandY -= 224;
    heartVortexAttackerTurn = battleActorStates[heartVortexAttacker].turnY;
    theTurn[0] = 0;
    theTurn[1] = heartVortexAttackerTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)heartVortexFrontVector, (EffectScratchWork *)heartVortexFrontAxis);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)heartVortexSideVector, (EffectScratchWork *)heartVortexSideAxis);
}

/* WHAT IT DOES: Waits until the card has hit, works out the sizes of the vortex and starts it.
 * HOW: In frame 90 the size of the target's body and 224 more, but not over 1900, gives the
 *      size of the vortex, the space it draws lights from, the size of the lights and that of
 *      the model on it. Then the task ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the sizes are in globals. */
/* @implements 0x004F5E79 ff7 AwaitHeartVortexEnd */
void AwaitHeartVortexEnd(void)
{
    EffectTask *task;
    int thisRadius;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 90) {
            thisRadius = battleActorStates[heartVortexTarget].bodyRadius + 224;
            if (thisRadius > 0x76c) {
                thisRadius = 0x76c;
            }
            heartVortexSize = (thisRadius << 12) / 560;
            heartVortexReach = thisRadius * 0x1388 / 0x50f;
            heartVortexColumnSize = heartVortexSize * 0x3000 / 0x2500;
            heartVortexSmallestLight = heartVortexSize * 0x500 / 0x2500;
            heartVortexLargestLight = heartVortexSize * 0x1200 / 0x2500;
            OpenHeartVortex(heartVortexTarget, heartVortexAttacker);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Prepares the turning colours of the vortex and starts its task and its sound.
 * HOW: Reads the palette of the vortex' second sprite and writes 14 palettes, in each of which
 *      14 colours stand one place further round; the first two colours stay the same. The
 *      vortex lies at the middle of the targets.
 * Entry: the target and the acting actor, who are not used.
 * Exit: nothing. */
/* @implements 0x004F5F82 ff7 OpenHeartVortex */
void OpenHeartVortex(int target, int attacker)
{
    PaletteColourPair *colourPair;
    DrawingList *drawing;
    int column;
    int row;
    int movingColour;
    int oneFixedColour;

    GetTargetsCentre(heartVortexTargets, (PointWork *)&heartVortexMiddleX);
    drawing = GetSpriteOfSet(2, heartVortexDrawings);
    colourPair = drawing->renderSet->texture->textureData->palette;
    oneFixedColour = colourPair->nextColour;
    colourPair++;
    for (row = 0; row < 14; row++) {
        movingColour = colourPair->colour;
        *(int *)&colourPair += 4;
        heartVortexPalettes[row].clearColour = 0;
        heartVortexPalettes[row].fixedColour = oneFixedColour;
        for (column = 0; column < 14; column++) {
            *(int *)((char *)heartVortexPalettes + column * 64 + ((column + row) % 14) * 4 + 8) = movingColour;
        }
    }
    StartEffectTask((int)RunHeartVortex);
    PlayEffectSound(32, GetTargetsSoundPan(heartVortexTargets), 79);
}

/* WHAT IT DOES: Runs the vortex frame by frame.
 * HOW: Frame 0 opens the vortex, frame 2 the model that turns on it. For 30 frames three lights
 *      a frame start at random places around it and are drawn in within 32 frames. In frame 20
 *      every target that the action hits is drawn in too; for the others the battle is told at
 *      once. The task ends at 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F6087 ff7 RunHeartVortex */
void RunHeartVortex(void)
{
    MovingEffectTask *newTask;
    int index;
    int curUnused;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeartVortex)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)&heartVortexMiddleX;
        }
        if (task->frame >= 0 && task->frame < 30) {
            for (index = 0; index < 3; index++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeartVortexLight)];
                newTask->x = heartVortexMiddleX + rand() % (heartVortexReach * 2) - heartVortexReach;
                newTask->y = -rand() % heartVortexReach;
                newTask->z = heartVortexMiddleZ + rand() % (heartVortexReach * 2) - heartVortexReach;
                newTask->stepX = (heartVortexMiddleX - newTask->x) / 32;
                newTask->stepY = -newTask->y / 32;
                newTask->stepZ = (heartVortexMiddleZ - newTask->z) / 32;
                newTask->valueC = heartVortexSmallestLight + rand() % (heartVortexLargestLight - heartVortexSmallestLight);
            }
        }
        if (task->frame == 2) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeartVortexColumn)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)&heartVortexMiddleX;
            newTask->y = 0;
        }
        if (task->frame == 20) {
            for (index = 0; index < 10; index++) {
                if (heartVortexTargets & 1 << index) {
                    if (hitTargetMask & 1 << index) {
                        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)PullTargetIntoHeartVortex)];
                        *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)battleActorStates + index * 6892 + 358);
                        newTask->valueC = battleActorStates[index].scale;
                        newTask->stepC = index;
                        newTask->stepX = (heartVortexMiddleX - newTask->x) / 30;
                        newTask->stepY = (heartVortexMiddleY - newTask->y) / 30;
                        newTask->stepZ = (heartVortexMiddleZ - newTask->z) / 30;
                    } else {
                        ShowTargetHit(index);
                    }
                }
            }
        }
        if (task->frame == 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the vortex on the ground.
 * HOW: Two sprites laid flat by a matrix that is written by hand. The palettes with the turning
 *      colours are put into the second one after the other, one a frame, so that it seems to
 *      spin. Opens for 20 frames, stays 40 and closes in 10.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F63C0 ff7 DrawHeartVortex */
void DrawHeartVortex(void)
{
    int viewMatrix[8];
    EffectTask *task;
    int phaseFrame;
    int size;

    task = &effectTasks[currentEffectTask];
    phaseFrame = task->frame;
    if (phaseFrame < 20) {
        size = heartVortexSize * phaseFrame / 20;
    } else {
        phaseFrame -= 20;
        if (phaseFrame < 40) {
            size = heartVortexSize;
        } else {
            phaseFrame -= 40;
            if (phaseFrame < 10) {
                size = heartVortexSize + (0 - heartVortexSize) * phaseFrame / 10;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    heartVortexSizeAcross = size;
    heartVortexMatrix = heartVortexSizeAcross;
    heartVortexSizeUp = -size;
    heartVortexPlaceX = task->x;
    heartVortexPlaceY = 0;
    heartVortexPlaceZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&heartVortexMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    heartVortexStillAnimation = GetSecondOfSet(1, heartVortexDrawings);
    heartVortexStillTexture = GetSpriteOfSet(1, heartVortexDrawings);
    heartVortexAnimation = GetSecondOfSet(2, heartVortexDrawings);
    heartVortexTexture = GetSpriteOfSet(2, heartVortexDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&heartVortexAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&heartVortexStillAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    WriteSpritePalette(0, 16, &heartVortexPalettes[task->frame % 14], 0, (int)heartVortexTexture);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a light that is drawn into the vortex.
 * HOW: Goes straight to the middle in 32 frames, but is shown higher by half a sine wave, up to
 *      1000, so that it flies in a bow.
 * Entry: none; reads the running effect task; valueC is the size.
 * Exit: nothing. */
/* @implements 0x004F65B9 ff7 DrawHeartVortexLight */
void DrawHeartVortexLight(void)
{
    MovingEffectTask *task;
    s16 place[2];
    s16 pointZ;
    int curStep;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curStep = task->frame;
    if (curStep < 2) {
        heartVortexLightBlue = curStep * 128 / 2;
        heartVortexLightGreen = heartVortexLightBlue;
        heartVortexLightRed = heartVortexLightGreen;
    } else {
        curStep -= 2;
        if (curStep < 30) {
            heartVortexLightBlue = 128;
            heartVortexLightGreen = heartVortexLightBlue;
            heartVortexLightRed = heartVortexLightGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    place[0] = task->x;
    place[1] = task->y - (PsxSin(task->frame * 0x800 / 32) * 1000 >> 12);
    pointZ = task->z;
    heartVortexLightTexture = GetSpriteOfSet(4, heartVortexDrawings);
    PlaceScaledBillboard((EffectScratchVector *)place, task->valueC, 0);
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)heartVortexLightPictureRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
    }
}

/* WHAT IT DOES: Draws the model that stands on the vortex.
 * HOW: Gets wider for 20 frames, stays 30 and gets dark in 10; its height stays the same. Turns
 *      by 32 a frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F673E ff7 DrawHeartVortexColumn */
void DrawHeartVortexColumn(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    EffectTask *task;
    int viewMatrix[8];
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    phaseFrame = task->frame;
    if (phaseFrame < 20) {
        heartVortexColumnScaleZ = heartVortexColumnSize * phaseFrame / 20;
        heartVortexColumnScaleX = heartVortexColumnScaleZ;
        heartVortexColumnFade = 128;
    } else {
        phaseFrame -= 20;
        if (phaseFrame < 30) {
            heartVortexColumnScaleZ = heartVortexColumnSize;
            heartVortexColumnScaleX = heartVortexColumnScaleZ;
            heartVortexColumnFade = 128;
        } else {
            phaseFrame -= 30;
            if (phaseFrame < 10) {
                heartVortexColumnScaleZ = heartVortexColumnSize;
                heartVortexColumnScaleX = heartVortexColumnScaleZ;
                heartVortexColumnFade = phaseFrame * -128 / 10 + 128;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    heartVortexColumnTurnY = task->frame * 32;
    PsxRotMatrixYXZ((EffectScratchVector *)heartVortexColumnTurn, (PsxMatrix *)thisMatrix);
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&heartVortexColumnScaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = 0;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    heartVortexColumnModel = GetDrawingOfSet(3, heartVortexDrawings);
    effectPacketPointer = DrawEffectModel((ModelDrawRequest *)&heartVortexColumnModel, battleOrderingTable + 112, 12, effectPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a target into the vortex.
 * HOW: For 30 frames the actor moves to the middle of the vortex and shrinks to nothing. Then
 *      place and size are set back to what they were and the special look of the actor is
 *      ended.
 * Entry: none; reads the running effect task; stepC is the actor, valueC its size, x, y and z
 *        its old place.
 * Exit: nothing; the state of the actor is changed. */
/* @implements 0x004F68ED ff7 PullTargetIntoHeartVortex */
void PullTargetIntoHeartVortex(void)
{
    int curUnused;
    MovingEffectTask *task;
    int phaseFrame;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    phaseFrame = task->frame;
    if (phaseFrame < 30) {
        battleActorStates[task->stepC].scale = task->valueC + (0 - task->valueC) * phaseFrame / 30;
    } else {
        *(Block8 *)((char *)battleActorStates + task->stepC * 6892 + 358) = *(Block8 *)((char *)task + 4);
        battleActorStates[task->stepC].scale = task->valueC;
        EndActorSpecialLook(task->stepC);
        task->state = 0xffff;
        return;
    }
    battleActorStates[task->stepC].x += task->stepX;
    battleActorStates[task->stepC].y += task->stepY;
    battleActorStates[task->stepC].z += task->stepZ;
    task->frame++;
}
