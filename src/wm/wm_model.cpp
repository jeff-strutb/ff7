#include "game.h"

/* WHAT IT DOES: Clears the effects of the world map before it starts.
 * HOW: Chains the 32 records into the free list and stops the two timers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00750E30 ff7 ResetWorldEffects */
void ResetWorldEffects(void)
{
    int i;

    for (i = 0; i < 31; i++) {
        worldEffectRecords[i].next = (i + 1) * 84 + (int)&worldEffectRecords[0].next;
    }
    worldEffectRecords[i].next = 0;
    freeWorldEffects = (WorldEffect *)&worldEffectRecords[0].next;
    lastEndedWorldEffect = 0;
    endedWorldEffects = lastEndedWorldEffect;
    runningWorldEffects = endedWorldEffects;
    worldEffectFrames = 0;
    for (i = 0; i < 2; i++) {
        worldEffectTimerIntervals[i].interval = 0;
    }
}

/* WHAT IT DOES: Adds the dust, wake and exhaust of an entity for this frame.
 * HOW: The model, the kind of ground and the picture of the animation say what is added: the
 *      flames of the airship's jets in flight, spray when it flies low over water, dust and
 *      footprints of figures and chocobos on sand and snow, splashes in water and swamp, leaves
 *      in the forest, the wake of the Tiny Bronco and the ship, dust or spray behind the wheels
 *      of the buggy, bubbles or a wake of the submarine, and bubbles on both sides of model 30.
 *      The places for the buggy lean with it.
 * Entry: the entity and whether it moves.
 * Exit: nothing. */
/* @implements 0x00750ED8 ff7 AddWorldEntityEffects */
void AddWorldEntityEffects(WorldEntity *entity, int isMoving)
{
    int mySmallStepX;
    int stepZ;
    int stepX;
    s16 buggyMatrix[2];
    s16 myMatrixB[2];
    s16 rowB[2];
    s16 matrixD[2];
    s16 matrixE[4];
    int shiftArea[2];
    s16 wheelXKept;
    s16 wheelY;
    s16 myWheelZ;
    int unusedNow;
    s16 myWheelEffect;
    s16 myBuggyPitch;
    s16 roll;
    int smokePictureValue;
    int myFlamePicture;
    s16 ownFlameAngle;
    int viewRollUsed;
    s16 angle_kept;
    int terrain;
    int flags;

    terrain = entity->groundInfo & 0x1f;
    *(int *)&angle_kept = entity->facing + entity->turnOffset;
    nextEffectAngle = angle_kept;
    *(Block16 *)&nextEffectX = *(Block16 *)((char *)entity + 28);
    nextEffectSpeedZ = 0;
    nextEffectSpeedY = nextEffectSpeedZ;
    nextEffectSpeedX = nextEffectSpeedY;
    nextEffectOffsetZ = 0;
    nextEffectOffsetY = nextEffectOffsetZ;
    nextEffectOffsetX = nextEffectOffsetY;
    if (entity->modelId == 3) {
        if (isMoving && (IsHighwindUpgraded() && GetWorldLiftDirection() >= 0)) {
            if (entity->x - entity->lastX > 0) {
                stepX = entity->x - entity->lastX;
            } else {
                stepX = -(entity->x - entity->lastX);
            }
            if (entity->z - entity->lastZ > 0) {
                stepZ = entity->z - entity->lastZ;
            } else {
                stepZ = -(entity->z - entity->lastZ);
            }
            if (stepX + stepZ > 100) {
                myFlamePicture = worldEffectFrames % 3;
                smokePictureValue = worldEffectFrames % 6;
                viewRollUsed = GetWorldViewRoll();
                *(int *)&ownFlameAngle = *(int *)&angle_kept + viewRollUsed * 4;
                *(Block16 *)&nextEffectX = *(Block16 *)((char *)entity + 12);
                nextEffectOffsetX = 300;
                nextEffectOffsetY = 400 - (viewRollUsed >= 0 ? viewRollUsed : 0);
                nextEffectOffsetZ = 0xffa6;
                AddWorldEffect(ownFlameAngle, 0, (viewRollUsed * 4 < 200 ? 36 : 39) + myFlamePicture, 0);
                AddWorldEffect(ownFlameAngle, 0, smokePictureValue + 50, 0);
                nextEffectOffsetX = 0xfed4;
                nextEffectOffsetY = (viewRollUsed <= 0 ? viewRollUsed : 0) + 400;
                AddWorldEffect(ownFlameAngle, 0, (viewRollUsed * 4 > -200 ? 39 : 36) + myFlamePicture, 0);
                AddWorldEffect(ownFlameAngle, 0, smokePictureValue + 50, 0);
                nextEffectOffsetX = 0;
                nextEffectOffsetY = 300;
                nextEffectOffsetZ = 0xfed4;
                AddWorldEffect(ownFlameAngle, 0, myFlamePicture + 42, 0);
                AddWorldEffect(ownFlameAngle, 0, smokePictureValue + 50, 0);
            }
        }
        if (terrain >= 3 && (terrain <= 7 && (entity->y < entity->groundHeight + 1000 && !(entity->animationFrame % 3)))) {
            nextEffectOffsetZ = 0;
            nextEffectOffsetY = nextEffectOffsetZ;
            nextEffectOffsetX = nextEffectOffsetY;
            nextEffectSpeedX = entity->x - entity->lastX >> 1;
            nextEffectSpeedY = 50;
            nextEffectSpeedZ = entity->z - entity->lastZ >> 1;
            if (nextEffectSpeedX > 0) {
                mySmallStepX = nextEffectSpeedX;
            } else {
                mySmallStepX = -nextEffectSpeedX;
            }
            if (mySmallStepX + (nextEffectSpeedZ > 0 ? nextEffectSpeedZ : -nextEffectSpeedZ) > 25) {
                nextEffectX -= nextEffectSpeedX * 4;
                nextEffectHeight = entity->groundHeight;
                nextEffectZ -= nextEffectSpeedZ * 4;
                AddWorldEffect(0, 0x700, 0, 0);
                AddWorldEffect(0, 0x900, 1, 0);
            }
        }
    } else {
        if (isMoving && (IsChocoboModel(entity->modelId) && ((entity->animationFrame == 2 || entity->animationFrame == 14) && 0x1110701 >> terrain & 1))) {
            nextEffectSpeedX = entity->x - entity->lastX;
            nextEffectSpeedY = 100;
            nextEffectSpeedZ = entity->z - entity->lastZ;
            nextEffectX -= nextEffectSpeedX;
            nextEffectHeight += 100;
            nextEffectZ -= nextEffectSpeedZ;
            AddWorldEffect(0, 0x800, (terrain != 10) + 5, 50);
        } else {
            if (terrain == 10 && (GetWorldMapKind() != 3 && isMoving)) {
                if (IsWorldModelInMask(7, entity->modelId) && (entity->animationFrame == 1 || entity->animationFrame == 8)) {
                    nextEffectOffsetZ = 40;
                    AddWorldEffect((entity->animationFrame >> 3 ? 0x400 : 0xc00) + *(int *)&angle_kept, 0, entity->animationFrame >> 3 ? 2 : 3, 0);
                } else {
                    if (IsChocoboModel(entity->modelId) && (entity->animationFrame == 1 || entity->animationFrame == 13)) {
                        nextEffectOffsetZ = 120;
                        AddWorldEffect((entity->animationFrame >> 3 ? 0xc00 : 0x400) + *(int *)&angle_kept, 0, 4, 0);
                    }
                }
            } else {
                if (IsWorldModelInMask(7, entity->modelId) && (((terrain & 0xf) == 8 || terrain == 28) && (entity->animationFrame == 1 || entity->animationFrame == 8))) {
                    nextEffectSpeedX = 0;
                    nextEffectSpeedY = 20;
                    nextEffectSpeedZ = 0;
                    AddWorldEffect(0, 0, 8, 0);
                } else {
                    if (IsWorldModelInMask(32, entity->modelId) && !HasPlayerEntityFreeHeight()) {
                        if (isMoving && !(entity->animationFrame % 3)) {
                            nextEffectOffsetX = 400;
                            AddWorldEffect(angle_kept, 0, 9, 0);
                            nextEffectOffsetX = 0xfe0c;
                            AddWorldEffect(angle_kept, 0, 9, 0);
                        }
                    } else {
                        if (isMoving && ((IsWorldModelInMask(7, entity->modelId) || IsChocoboModel(entity->modelId)) && ((terrain == 1 || terrain == 25) && !(entity->animationFrame % 3)))) {
                            nextEffectHeight += 300;
                            AddWorldEffect(angle_kept, 0, 10, 0);
                        } else {
                            if (IsWorldModelInMask(7, entity->modelId) && terrain == 7) {
                                if (isMoving && (entity->animationFrame == 1 || entity->animationFrame == 8)) {
                                    nextEffectSpeedX = entity->x - entity->lastX;
                                    nextEffectSpeedZ = entity->z - entity->lastZ;
                                    AddWorldEffect(0, 0x800, 12, 0);
                                }
                            } else {
                                if (isMoving && (IsChocoboModel(entity->modelId) && (terrain >= 3 && (terrain <= 7 && (entity->animationFrame == 1 || entity->animationFrame == 13))))) {
                                    nextEffectOffsetZ = 0xff9c;
                                    AddWorldEffect(angle_kept, 0, 13, 0);
                                } else if (isMoving && entity->modelId == 6) {
                                    if ((terrain == 1 || terrain == 25) && !(entity->animationFrame % 3)) {
                                        nextEffectHeight += 300;
                                        AddWorldEffect(0, 0, 14, 0);
                                    } else if (!(entity->animationFrame % 3)) {
                                        myWheelEffect = (terrain != 4) + 15;
                                        nextEffectSpeedY = 20;
                                        nextEffectOffsetY = 100;
                                        nextEffectOffsetZ = 0xfed4;
                                        nextEffectOffsetX = 150;
                                        *(int *)((char *)shiftArea + 2) = 0;
                                        *(int *)((char *)matrixE + 6) = *(int *)((char *)shiftArea + 2);
                                        *(int *)((char *)matrixE + 2) = *(int *)((char *)matrixE + 6);
                                        PsxSetTransMatrix((PsxMatrixNode *)buggyMatrix);
                                        matrixE[0] = 0x1000;
                                        rowB[0] = matrixE[0];
                                        buggyMatrix[0] = rowB[0];
                                        matrixD[1] = 0;
                                        matrixD[0] = matrixD[1];
                                        rowB[1] = matrixD[0];
                                        myMatrixB[1] = rowB[1];
                                        myMatrixB[0] = myMatrixB[1];
                                        buggyMatrix[1] = myMatrixB[0];
                                        GetBuggyTilt((PsxShortVector *)&myBuggyPitch);
                                        PsxRotMatrixY(*(int *)&angle_kept, (PsxMatrix *)buggyMatrix);
                                        PsxRotMatrixX(myBuggyPitch, (PsxMatrix *)buggyMatrix);
                                        PsxRotMatrixZ(roll, (PsxMatrix *)buggyMatrix);
                                        PsxSetRotMatrix((PsxTurnMatrix *)buggyMatrix);
                                        PsxRotTrans((EffectScratchVector *)&nextEffectOffsetX, (EffectScratchWork *)&wheelXKept, &flags);
                                        nextEffectOffsetX = wheelXKept;
                                        nextEffectOffsetY = wheelY;
                                        nextEffectOffsetZ = myWheelZ;
                                        AddWorldEffect(0, 0, myWheelEffect, 10);
                                        PsxSetRotMatrix((PsxTurnMatrix *)buggyMatrix);
                                        nextEffectOffsetX = 0xff6a;
                                        nextEffectOffsetY = 100;
                                        nextEffectOffsetZ = 0xfed4;
                                        PsxRotTrans((EffectScratchVector *)&nextEffectOffsetX, (EffectScratchWork *)&wheelXKept, &flags);
                                        nextEffectOffsetX = wheelXKept;
                                        nextEffectOffsetY = wheelY;
                                        nextEffectOffsetZ = myWheelZ;
                                        AddWorldEffect(0, 0, myWheelEffect, 10);
                                    }
                                } else if (isMoving && entity->modelId == 13) {
                                    if (GetWorldMapKind() == 2 && !(entity->animationFrame & 7)) {
                                        nextEffectOffsetY = 200;
                                        nextEffectOffsetZ = 0xfe70;
                                        nextEffectSpeedY = 50;
                                        AddWorldEffect(angle_kept, angle_kept, 17, 0);
                                    } else {
                                        if (!GetWorldMapKind()) {
                                            nextEffectOffsetY = 240;
                                            nextEffectOffsetZ = 0xfe0c;
                                            AddWorldEffect(angle_kept, 0, (worldEffectFrames & 3) + 45, 0);
                                        }
                                    }
                                } else if (isMoving && (entity->modelId == 30 && !(entity->animationFrame & 0xf))) {
                                    nextEffectOffsetX = 600;
                                    nextEffectOffsetY = 1000;
                                    nextEffectOffsetZ = 0xfe70;
                                    nextEffectSpeedY = 50;
                                    AddWorldEffect(angle_kept, angle_kept, 17, 0);
                                    nextEffectOffsetX = 0xfda8;
                                    nextEffectOffsetY = 1000;
                                    nextEffectOffsetZ = 0xfe70;
                                    nextEffectSpeedY = 50;
                                    AddWorldEffect(angle_kept, angle_kept, 17, 0);
                                } else if (isMoving && (entity->modelId == 8 && !(entity->animationFrame & 3))) {
                                    nextEffectOffsetZ = 0xfd44;
                                    AddWorldEffect(angle_kept, 0, 18, 0);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Starts one effect picture near a place on the world map.
 * HOW: Takes a record from the free list to the used list, turns two offsets by the given
 *      angles, and fills in the place, the movement, the kind and the colour. An effect that
 *      fades in starts dark, the others at half brightness. Nothing happens when no record is
 *      free.
 * Entry: the angle for the place, the angle for the movement, the kind, and the pull downwards.
 *        The place, the offset, the movement and the angle of the picture come from the globals
 *        for the next effect.
 * Exit: nothing. */
/* @implements 0x00751AA3 ff7 AddWorldEffect */
void AddWorldEffect(s16 placeAngle, s16 moveAngle, s16 kind, u8 gravity)
{
    int turnedX;
    int turnedY;
    int resultZ;
    int unused;
    int theMatrix[4];
    int matrixB[2];
    int matrixC[2];
    int flags;
    s16 angles[2];
    s16 anglesZUsed;
    int indexKept;
    WorldEffect *effectNow;

    effectNow = freeWorldEffects;
    if (effectNow) {
        freeWorldEffects = (WorldEffect *)effectNow->next;
        effectNow->next = (int)runningWorldEffects;
        runningWorldEffects = effectNow;
        *(int *)((char *)matrixC + 2) = 0;
        *(int *)((char *)matrixB + 6) = *(int *)((char *)matrixC + 2);
        *(int *)((char *)matrixB + 2) = *(int *)((char *)matrixB + 6);
        PsxSetTransMatrix((PsxMatrixNode *)theMatrix);
        anglesZUsed = 0;
        angles[0] = anglesZUsed;
        angles[1] = moveAngle;
        PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)theMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)theMatrix);
        PsxRotTrans((EffectScratchVector *)&nextEffectSpeedX, (EffectScratchWork *)&turnedX, &flags);
        effectNow->speedX = turnedX;
        effectNow->speedY = turnedY;
        effectNow->speedZ = resultZ;
        *(Block16 *)((char *)effectNow + 4) = *(Block16 *)&nextEffectX;
        angles[1] = placeAngle;
        PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)theMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)theMatrix);
        PsxRotTrans((EffectScratchVector *)&nextEffectOffsetX, (EffectScratchWork *)&turnedX, &flags);
        effectNow->x = nextEffectX + turnedX;
        effectNow->y = nextEffectHeight + turnedY;
        effectNow->z = nextEffectZ + resultZ;
        effectNow->angle = nextEffectAngle ^ 0x800;
        effectNow->gravity = gravity;
        effectNow->picture = worldEffectKinds[kind].firstPicture;
        effectNow->isFlat = worldEffectKinds[kind].isFlat;
        effectNow->pictureFrames = worldEffectPictures[effectNow->picture].frames & ~0x80;
        effectNow->stage = 0;
        for (indexKept = 0; indexKept < 2; indexKept++) {
            effectNow->brightness = (worldEffectPictures[effectNow->picture].flags & 0x1c) - 8 ? 128 : 0;
            effectNow->colour = (worldEffectPictures[effectNow->picture].flags & 0x1c) - 8 ? 0x80808080 : 0x80000000;
            effectNow->list = (int)worldEffectListMixed;
        }
    }
}

/* WHAT IT DOES: Shows the effect of a ring that grows, when the player gets on the airship.
 * HOW: It is effect 7 at the player's place. Its picture entry is set back to its first size,
 *      as it grows while it is shown.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00751CD5 ff7 StartHighwindBoardEffect */
void StartHighwindBoardEffect(void)
{
    WorldEffectPicture *picture;

    nextEffectSpeedX = 0;
    nextEffectSpeedY = 50;
    nextEffectSpeedZ = 0;
    nextEffectAngle = 0;
    GetPlayerEntityPosition((int)&nextEffectX);
    nextEffectOffsetZ = 0;
    nextEffectOffsetY = nextEffectOffsetZ;
    nextEffectOffsetX = nextEffectOffsetY;
    AddWorldEffect(0, 0, 7, 0);
    picture = &worldEffectPictures[worldGrowingRingPicture];
    picture->height = 16;
    picture->width = 16;
}

/* WHAT IT DOES: Shows one of the effects that scripts and timers ask for at an entity.
 * HOW: 1 throws eight pictures to all sides, 2 one at a random angle, 3 one behind the entity
 *      at a random angle, 4 and 5 one before it, 6 the ring that grows, and 20 to 23 one
 *      picture above it, higher in the first of the views from above.
 * Entry: the entity and the number of the effect.
 * Exit: nothing. */
/* @implements 0x00751D63 ff7 StartWorldEntityEffect */
void StartWorldEntityEffect(WorldEntity *entity, int effect)
{
    int randomAngle;
    int entityAngle;
    WorldEffectPicture *picture;

    entityAngle = entity->facing + entity->turnOffset;
    nextEffectAngle = entity->facing;
    *(Block16 *)&nextEffectX = *(Block16 *)((char *)entity + 28);
    nextEffectSpeedZ = 0;
    nextEffectSpeedY = nextEffectSpeedZ;
    nextEffectSpeedX = nextEffectSpeedY;
    nextEffectOffsetZ = 0;
    nextEffectOffsetY = nextEffectOffsetZ;
    nextEffectOffsetX = nextEffectOffsetY;
    switch (effect) {
    case 20:
    case 21:
    case 22:
        nextEffectOffsetY = GetWorldViewMode() ? 300 : 600;
        nextEffectOffsetZ = 0xff38;
        AddWorldEffect(entity->facing, 0, effect, 0);
        break;
    case 23:
        nextEffectOffsetY = GetWorldViewMode() ? 300 : 600;
        nextEffectOffsetZ = 0xff38;
        nextEffectSpeedY = 50;
        AddWorldEffect(entity->facing, 0, effect, 0);
        break;
    case 1:
        nextEffectAngle = 0;
        nextEffectOffsetZ = 500;
        nextEffectSpeedZ = 30;
        AddWorldEffect(0, 0, 28, 0);
        nextEffectOffsetZ = 0xfe0c;
        nextEffectSpeedZ = 0xffe2;
        AddWorldEffect(0, 0, 32, 0);
        nextEffectOffsetZ = 353;
        nextEffectSpeedZ = 21;
        nextEffectOffsetX = 353;
        nextEffectSpeedX = 21;
        AddWorldEffect(0, 0, 35, 0);
        nextEffectOffsetX = 0xfe9f;
        nextEffectSpeedX = 0xffeb;
        AddWorldEffect(0, 0, 29, 0);
        nextEffectOffsetZ = 0xfe9f;
        nextEffectSpeedZ = 0xffeb;
        AddWorldEffect(0, 0, 31, 0);
        nextEffectOffsetX = 353;
        nextEffectSpeedX = 21;
        AddWorldEffect(0, 0, 33, 0);
        nextEffectOffsetZ = 0;
        nextEffectSpeedZ = 0;
        nextEffectOffsetX = 500;
        nextEffectSpeedX = 30;
        AddWorldEffect(0, 0, 34, 0);
        nextEffectOffsetX = 0xfe0c;
        nextEffectSpeedX = 0xffe2;
        AddWorldEffect(0, 0, 30, 0);
        break;
    case 2:
        randomAngle = GetWorldRandom() * 16;
        nextEffectSpeedX = PsxCos(randomAngle) >> 6;
        nextEffectSpeedY = 120;
        nextEffectOffsetZ = 500;
        AddWorldEffect(randomAngle, 0, 49, 20);
        break;
    case 3:
        nextEffectOffsetY = 300;
        nextEffectOffsetZ = 0xfc18;
        nextEffectSpeedY = 20;
        nextEffectSpeedZ = 0xfff6;
        AddWorldEffect(entity->facing, entity->facing + GetWorldRandom() * 8 + (-0x400), 56, 1);
        break;
    case 4:
        nextEffectOffsetX = 30;
        nextEffectOffsetY = 400;
        nextEffectOffsetZ = 500;
        AddWorldEffect(entity->facing, 0, 57, 0);
        picture = &worldEffectPictures[worldEffectFiftySevenPicture];
        picture->height = 11;
        picture->width = 11;
        break;
    case 5:
        nextEffectOffsetX = 30;
        nextEffectOffsetY = 400;
        nextEffectOffsetZ = 500;
        AddWorldEffect(entity->facing, 0, 58, 0);
        break;
    case 6:
        nextEffectSpeedY = 50;
        nextEffectAngle = 0;
        AddWorldEffect(0, 0, 7, 0);
        picture = &worldEffectPictures[worldGrowingRingPicture];
        picture->height = 16;
        picture->width = 16;
    }
}

/* WHAT IT DOES: Lets an effect come again and again at a model.
 * HOW: Fills one of the two timers.
 * Entry: the timer, the model, the effect and the frames between two of them.
 * Exit: nothing. */
/* @implements 0x00752195 ff7 SetWorldEffectTimer */
void SetWorldEffectTimer(int timerNumber, int model, int effect, int interval)
{
    WorldEffectTimer *timer;

    timer = (WorldEffectTimer *)((int)worldEffectTimers + timerNumber * 4);
    timer->model = model;
    timer->effect = effect;
    timer->interval = interval;
    timer->framesLeft = 0;
}

/* WHAT IT DOES: Stops one of the two timers for effects.
 * HOW: Clears the frames between two effects.
 * Entry: the timer.
 * Exit: nothing. */
/* @implements 0x007521CB ff7 StopWorldEffectTimer */
void StopWorldEffectTimer(int timerNumber)
{
    worldEffectTimerIntervals[timerNumber].interval = 0;
}

/* WHAT IT DOES: Draws and moves the effects and runs the two timers.
 * HOW: First gives back the records that ended in the last frame. A timer whose model is not on
 *      the map any more stops.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007521DB ff7 UpdateWorldEffects */
void UpdateWorldEffects(void)
{
    RunningWorldEffectTimer *timer;

    if (endedWorldEffects && lastEndedWorldEffect) {
        lastEndedWorldEffect->next = (int)freeWorldEffects;
        freeWorldEffects = endedWorldEffects;
        lastEndedWorldEffect = 0;
        endedWorldEffects = lastEndedWorldEffect;
    }
    DrawWorldEffects();
    MoveWorldEffects();
    for (timer = (RunningWorldEffectTimer *)worldEffectTimers; (u32)timer < (int)&freeWorldEffects; timer++) {
        if (timer->interval > 0 && timer->framesLeft-- <= 1) {
            if (SelectEntityByModel(timer->model)) {
                timer->framesLeft = timer->interval;
                StartWorldEntityEffect(GetActiveWorldEntity(), timer->effect);
            } else {
                timer->interval = 0;
            }
        }
    }
}

/* WHAT IT DOES: Draws all effects that run.
 * HOW: Leaves out those more than 30000 away. A flat one is turned by its own angle and lies on
 *      the ground; the others stand up and face the view. Both sink behind the horizon like the
 *      ground.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007522AD ff7 DrawWorldEffects */
void DrawWorldEffects(void)
{
    int ownMatrix[8];
    int turnMatrix[8];
    int offsetZ;
    int facingMatrix[8];
    int ownOffsetY;
    int offsetX;
    s16 place[2];
    s16 placeZ;
    s16 angles[2];
    s16 roll;
    int centre[2];
    int viewCentreZKept;
    int spareVar;
    WorldEffect *effectNow;

    angles[0] = 0;
    angles[1] = -GetWorldViewAngle();
    roll = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)angles, (PsxMatrix *)turnMatrix);
    angles[0] = -GetWorldViewPitch();
    PsxRotMatrixYXZ((EffectScratchVector *)angles, (PsxMatrix *)facingMatrix);
    GetWorldViewCentre((int)centre);
    for (effectNow = runningWorldEffects; effectNow; effectNow = (WorldEffect *)effectNow->next) {
        offsetX = effectNow->x - centre[0];
        ownOffsetY = effectNow->y - worldViewHeight;
        offsetZ = effectNow->z - viewCentreZKept;
        if (offsetX > -0x7530 && (offsetX < 0x7530 && (offsetZ > -0x7530 && offsetZ < 0x7530))) {
            place[0] = offsetX;
            place[1] = ownOffsetY - GetHorizonDrop(offsetX, offsetZ);
            placeZ = offsetZ;
            if (effectNow->isFlat) {
                roll = 0;
                angles[0] = roll;
                angles[1] = effectNow->angle;
                PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)ownMatrix);
                PsxSetRotMatrix((PsxTurnMatrix *)ownMatrix);
            } else {
                PsxSetRotMatrix((PsxTurnMatrix *)facingMatrix);
            }
            DrawWorldEffectPicture((WorldEffectQuad *)((int)effectNow + 36), &worldEffectPictures[effectNow->picture], (EffectScratchVector *)place, effectNow->isFlat);
        }
    }
}

/* WHAT IT DOES: Draws a picture at a place on the world map.
 * HOW: Makes the four corners from the size in the picture's entry, brings them into view space
 *      and projects them. Goes on only when all four are in front of the camera and the depth,
 *      the smallest of the four, is in range. Then writes four finished vertices to the
 *      picture's list, which goes by the way it is blended.
 * Entry: the draw record, the picture's entry, the place, and whether the second side of the
 *        picture runs along z (not 0) or along y (0).
 * Exit: the draw record is changed. */
/* @implements 0x00752433 ff7 DrawWorldEffectPicture */
void DrawWorldEffectPicture(WorldEffectQuad *quad, WorldEffectPicture *picture, EffectScratchVector *place, s16 isFlat)
{
    ScreenVertex *theFourthVertex;
    ScreenVertex *thirdVertex;
    ScreenVertex *vertexB;
    ScreenVertex *firstVertexKept;
    float fourthVUsed;
    float thirdVUsed;
    float textureVb;
    float ownFirstV;
    float thisFourthU;
    float thirdUNow;
    float curTextureUb;
    float firstUHere;
    s16 oneCorner[2];
    s16 thisCornerZ;
    int theDepth;
    float fourthRhwKept;
    float thirdRhwWord;
    int thisMatrix[8];
    int ownFourthView[2];
    float depthD;
    float curSecondRhw;
    int thirdViewStore[2];
    float thirdDepthUsed;
    float firstRhwHere;
    int secondView[2];
    float thisSecondDepth;
    s16 placeD[2];
    s16 ownFourthPlaceZ;
    int firstView[2];
    float firstDepthNow;
    s16 thisThirdPlace[2];
    s16 thirdPlaceZ;
    int oneShiftX;
    int shiftYNow;
    int shiftZValue;
    int notUsed;
    s16 secondPlace[2];
    s16 placeZb;
    s16 firstPlaceBuffer[2];
    s16 placeZa;
    int flag;
    int curScreenMatrix[16];
    float fourthX;
    float curFourthY;
    float pointZdNow;
    float clipD;
    float thisFourthClipY;
    float curClipZd;
    float myFourthClipW;
    float screenZ;
    float pointXc;
    float thirdYKept;
    float thirdZVal;
    float clipC;
    float oneThirdClipY;
    float curClipZc;
    float thisThirdClipW;
    int curViewMatrix[16];
    float theSecondX;
    float pointYb;
    float secondZVal;
    float clipB;
    float clipYbHeld;
    float theSecondClipZ;
    float curClipWb;
    float myPointXa;
    float pointYa;
    float firstZVal;
    float clipA;
    float curFirstClipY;
    float firstClipZHeld;
    float ownFirstClipW;
    s16 turnedValue;
    s16 oneTurnedY;
    s16 turned_z_now;
    int spareVar;

    shiftZValue = 0;
    shiftYNow = shiftZValue;
    oneShiftX = shiftYNow;
    PsxTransMatrix((PsxMatrixNode *)thisMatrix, (EffectScratchWork *)&oneShiftX);
    PsxSetTransMatrix((PsxMatrixNode *)thisMatrix);
    oneCorner[0] = -picture->width * 8;
    if (isFlat) {
        oneCorner[1] = 0;
        thisCornerZ = -picture->height * 8;
    } else {
        oneCorner[1] = -picture->height * 8;
        thisCornerZ = 0;
    }
    PsxRotTrans((EffectScratchVector *)oneCorner, (EffectScratchWork *)&turnedValue, &flag);
    firstPlaceBuffer[0] = turnedValue;
    firstPlaceBuffer[1] = oneTurnedY;
    placeZa = turned_z_now;
    oneCorner[0] += picture->width * 16;
    PsxRotTrans((EffectScratchVector *)oneCorner, (EffectScratchWork *)&turnedValue, &flag);
    secondPlace[0] = turnedValue;
    secondPlace[1] = oneTurnedY;
    placeZb = turned_z_now;
    if (isFlat) {
        thisCornerZ += picture->height * 16;
    } else {
        oneCorner[1] += picture->height * 16;
    }
    PsxRotTrans((EffectScratchVector *)oneCorner, (EffectScratchWork *)&turnedValue, &flag);
    placeD[0] = turnedValue;
    placeD[1] = oneTurnedY;
    ownFourthPlaceZ = turned_z_now;
    oneCorner[0] -= picture->width * 16;
    PsxRotTrans((EffectScratchVector *)oneCorner, (EffectScratchWork *)&turnedValue, &flag);
    thisThirdPlace[0] = turnedValue;
    thisThirdPlace[1] = oneTurnedY;
    thirdPlaceZ = turned_z_now;
    quad->textureUc = picture->leftU;
    quad->textureUa = quad->textureUc;
    quad->textureUd = picture->rightU;
    quad->textureUb = quad->textureUd;
    quad->textureVb = picture->topV;
    quad->textureVa = quad->textureVb;
    quad->textureVd = picture->bottomV;
    quad->textureVc = quad->textureVd;
    quad->palette = picture->palette;
    switch ((u32)(picture->flags & 3)) {
    case 0:
        quad->list = worldEffectListMixed;
        break;
    case 1:
        quad->list = worldEffectListAdded;
        break;
    case 2:
        quad->list = picture->palette == 20 ? worldEffectListTaken : worldEffectListMixed;
        break;
    case 3:
        quad->list = worldEffectListQuarter;
        break;
    default:
        quad->list = worldEffectListMixed;
    }
    SetWorldViewMatrix();
    PsxRotTrans(place, (EffectScratchWork *)&turnedValue, &flag);
    PsxTransMatrix((PsxMatrixNode *)thisMatrix, (EffectScratchWork *)&turnedValue);
    PsxSetTransMatrix((PsxMatrixNode *)thisMatrix);
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)curViewMatrix);
    MakePointToScreenMatrix((int)curViewMatrix, (int)curScreenMatrix);
    myPointXa = (float)firstPlaceBuffer[0];
    pointYa = (float)firstPlaceBuffer[1];
    firstZVal = (float)placeZa;
    theSecondX = (float)secondPlace[0];
    pointYb = (float)secondPlace[1];
    secondZVal = (float)placeZb;
    pointXc = (float)thisThirdPlace[0];
    thirdYKept = (float)thisThirdPlace[1];
    thirdZVal = (float)thirdPlaceZ;
    fourthX = (float)placeD[0];
    curFourthY = (float)placeD[1];
    pointZdNow = (float)ownFourthPlaceZ;
    TransformPointToClip((int)curScreenMatrix, (int)&myPointXa, (int)&clipA);
    if (ownFirstClipW > 0.0f) {
        TransformPointDepth((int)curViewMatrix, (int)&myPointXa, (int)firstView);
        TransformPointToClip((int)curScreenMatrix, (int)&theSecondX, (int)&clipB);
        if (curClipWb > 0.0f) {
            TransformPointDepth((int)curViewMatrix, (int)&theSecondX, (int)secondView);
            TransformPointToClip((int)curScreenMatrix, (int)&pointXc, (int)&clipC);
            if (thisThirdClipW > 0.0f) {
                TransformPointDepth((int)curViewMatrix, (int)&pointXc, (int)thirdViewStore);
                TransformPointToClip((int)curScreenMatrix, (int)&fourthX, (int)&clipD);
                if (myFourthClipW > 0.0f) {
                    TransformPointDepth((int)curViewMatrix, (int)&fourthX, (int)ownFourthView);
                    theDepth = (int)((firstDepthNow < thisSecondDepth ? firstDepthNow : thisSecondDepth) < thirdDepthUsed ? (firstDepthNow < thisSecondDepth ? firstDepthNow : thisSecondDepth) : thirdDepthUsed);
                    theDepth = (theDepth < RoundToNearest(depthD) ? theDepth : RoundToNearest(depthD)) >> 4;
                    if (theDepth >= 0 && (theDepth < 0x1000 && (ReserveSpritePrimitives(1, quad->list) && IsWorldDrawingOn()))) {
                        firstUHere = (float)quad->textureUa * quad->list->texelWidth;
                        ownFirstV = (float)quad->textureVa * quad->list->texelHeight;
                        curTextureUb = (float)quad->textureUb * quad->list->texelWidth;
                        textureVb = (float)quad->textureVb * quad->list->texelHeight;
                        thirdUNow = (float)quad->textureUc * quad->list->texelWidth;
                        thirdVUsed = (float)quad->textureVc * quad->list->texelHeight;
                        thisFourthU = (float)quad->textureUd * quad->list->texelWidth;
                        fourthVUsed = (float)quad->textureVd * quad->list->texelHeight;
                        firstRhwHere = 1.0f / ownFirstClipW;
                        curSecondRhw = 1.0f / curClipWb;
                        thirdRhwWord = 1.0f / thisThirdClipW;
                        fourthRhwKept = 1.0f / myFourthClipW;
                        quad->screenXa = RoundToNearest(clipA * firstRhwHere);
                        quad->screenYa = RoundToNearest(curFirstClipY * firstRhwHere);
                        quad->screenXb = RoundToNearest(clipB * curSecondRhw);
                        quad->screenYb = RoundToNearest(clipYbHeld * curSecondRhw);
                        quad->screenXc = RoundToNearest(clipC * thirdRhwWord);
                        quad->screenYc = RoundToNearest(oneThirdClipY * thirdRhwWord);
                        quad->screenXd = RoundToNearest(clipD * fourthRhwKept);
                        quad->screenYd = RoundToNearest(thisFourthClipY * fourthRhwKept);
                        if (firstClipZHeld < theSecondClipZ) {
                            screenZ = firstClipZHeld;
                        } else {
                            screenZ = theSecondClipZ;
                            firstRhwHere = curSecondRhw;
                        }
                        if (screenZ > curClipZc) {
                            screenZ = curClipZc;
                            firstRhwHere = thirdRhwWord;
                        }
                        if (screenZ > curClipZd) {
                            screenZ = curClipZd;
                            firstRhwHere = fourthRhwKept;
                        }
                        screenZ *= firstRhwHere;
                        firstVertexKept = quad->list->currentVertices;
                        firstVertexKept->x = (float)quad->screenXa;
                        firstVertexKept->y = (float)quad->screenYa;
                        firstVertexKept->z = *(int *)&screenZ;
                        firstVertexKept->rhw = 0x3f800000;
                        firstVertexKept->colour = quad->colour;
                        firstVertexKept->specular = -0x1000000;
                        firstVertexKept->u = *(int *)&firstUHere;
                        firstVertexKept->v = *(int *)&ownFirstV;
                        vertexB = quad->list->currentVertices + 1;
                        vertexB->x = (float)quad->screenXb;
                        vertexB->y = (float)quad->screenYb;
                        vertexB->z = *(int *)&screenZ;
                        vertexB->rhw = 0x3f800000;
                        vertexB->colour = quad->colour;
                        vertexB->specular = -0x1000000;
                        vertexB->u = *(int *)&curTextureUb;
                        vertexB->v = *(int *)&textureVb;
                        thirdVertex = quad->list->currentVertices + 2;
                        thirdVertex->x = (float)quad->screenXc;
                        thirdVertex->y = (float)quad->screenYc;
                        thirdVertex->z = *(int *)&screenZ;
                        thirdVertex->rhw = 0x3f800000;
                        thirdVertex->colour = quad->colour;
                        thirdVertex->specular = -0x1000000;
                        thirdVertex->u = *(int *)&thirdUNow;
                        thirdVertex->v = *(int *)&thirdVUsed;
                        theFourthVertex = quad->list->currentVertices + 3;
                        theFourthVertex->x = (float)quad->screenXd;
                        theFourthVertex->y = (float)quad->screenYd;
                        theFourthVertex->z = *(int *)&screenZ;
                        theFourthVertex->rhw = 0x3f800000;
                        theFourthVertex->colour = quad->colour;
                        theFourthVertex->specular = -0x1000000;
                        theFourthVertex->u = *(int *)&thisFourthU;
                        theFourthVertex->v = *(int *)&fourthVUsed;
                        *quad->list->currentPalette = quad->palette;
                        quad->list->lastPalette = (int)((void *)quad->palette);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Moves all effects by a frame, lets them fade or grow and shows their next
 *      picture.
 * HOW: Adds the movement to the place and takes the pull off the speed upwards. The bits 2 to 4
 *      of the picture's flags say what else happens: 4 fades and grows, 8 gets bright and then
 *      fades, 12 jumps up once, 16 and 20 fade fast and slowly, 24 grows up to the size 32 and
 *      shows its pictures again and again. A plain picture with blend way 2 gets thinner. An
 *      effect ends after its last picture and waits one frame before its record is free again.
 *      The size is changed in the shared entry of the picture, so all effects of the kind
 *      change together.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075309D ff7 MoveWorldEffects */
void MoveWorldEffects(void)
{
    WorldEffectTint *thisQuad;
    u8 colour[4];
    WorldEffect *previous;
    WorldEffectPicture *picture;
    WorldEffect *effectNow;

    previous = 0;
    effectNow = runningWorldEffects;
    while (effectNow) {
        thisQuad = (WorldEffectTint *)((int)effectNow + 36);
        effectNow->x += effectNow->speedX;
        effectNow->y += effectNow->speedY;
        effectNow->z += effectNow->speedZ;
        effectNow->speedY -= effectNow->gravity;
        picture = &worldEffectPictures[effectNow->picture];
        if (picture->flags == 2) {
            effectNow->brightness--;
            thisQuad->brightnessC = effectNow->brightness;
            thisQuad->brightnessB = thisQuad->brightnessC;
            thisQuad->brightnessA = thisQuad->brightnessB;
            *(int *)colour = thisQuad->colour;
            if (effectNow->picture == 124) {
                colour[0]--;
                colour[1] = colour[0];
                colour[2] = colour[1];
                thisQuad->colour = *(int *)colour;
            } else {
                colour[0] = 0;
                colour[1] = colour[0];
                colour[2] = colour[1];
                colour[3]--;
                thisQuad->colour = *(int *)colour;
            }
        } else {
            switch (picture->flags & 0x1c) {
            case 4:
                effectNow->brightness -= 12;
                if (effectNow->brightness < 0) {
                    effectNow->brightness = 0;
                }
                thisQuad->brightnessC = effectNow->brightness;
                thisQuad->brightnessB = thisQuad->brightnessC;
                thisQuad->brightnessA = thisQuad->brightnessB;
                *(int *)colour = thisQuad->colour;
                colour[0] = effectNow->brightness;
                colour[1] = colour[0];
                colour[2] = colour[1];
                thisQuad->colour = *(int *)colour;
                picture->height += 16;
                picture->width = picture->height;
                break;
            case 8:
                if (effectNow->stage) {
                    effectNow->brightness -= 8;
                    if (effectNow->brightness < 0) {
                        effectNow->brightness = 0;
                    }
                    thisQuad->brightnessC = effectNow->brightness;
                    thisQuad->brightnessB = thisQuad->brightnessC;
                    thisQuad->brightnessA = thisQuad->brightnessB;
                    *(int *)colour = thisQuad->colour;
                    colour[0] = effectNow->brightness;
                    colour[1] = colour[0];
                    colour[2] = colour[1];
                    thisQuad->colour = *(int *)colour;
                } else {
                    effectNow->brightness += 8;
                    thisQuad->brightnessC = effectNow->brightness;
                    thisQuad->brightnessB = thisQuad->brightnessC;
                    thisQuad->brightnessA = thisQuad->brightnessB;
                    if (thisQuad->brightnessA >= 128) {
                        effectNow->stage = 1;
                    }
                }
                break;
            case 12:
                if (!effectNow->stage) {
                    effectNow->stage = 1;
                    effectNow->speedY = 200;
                    effectNow->gravity = 30;
                }
                break;
            case 16:
                effectNow->brightness -= 16;
                if (effectNow->brightness < 0) {
                    effectNow->brightness = 0;
                }
                thisQuad->brightnessC = effectNow->brightness;
                thisQuad->brightnessB = thisQuad->brightnessC;
                thisQuad->brightnessA = thisQuad->brightnessB;
                *(int *)colour = thisQuad->colour;
                colour[0] = effectNow->brightness;
                colour[1] = colour[0];
                colour[2] = colour[1];
                thisQuad->colour = *(int *)colour;
                break;
            case 20:
                effectNow->brightness -= 8;
                if (effectNow->brightness < 0) {
                    effectNow->brightness = 0;
                }
                thisQuad->brightnessC = effectNow->brightness;
                thisQuad->brightnessB = thisQuad->brightnessC;
                thisQuad->brightnessA = thisQuad->brightnessB;
                *(int *)colour = thisQuad->colour;
                colour[0] = effectNow->brightness;
                colour[1] = colour[0];
                colour[2] = colour[1];
                thisQuad->colour = *(int *)colour;
                break;
            case 24:
                picture->height += picture->width < 32 ? picture->width & 0xf ? 3 : -5 : 0;
                picture->width = picture->height;
            }
        }
        effectNow->pictureFrames--;
        if (!effectNow->pictureFrames && (effectNow->picture++, effectNow->pictureFrames = worldEffectPictures[effectNow->picture].frames, effectNow->pictureFrames & 0x80)) {
            if ((picture->flags & 0x1c) == 24) {
                while (effectNow->picture--, effectNow->pictureFrames = worldEffectPictures[effectNow->picture].frames, !(effectNow->pictureFrames & 0x80)) {
                }
                effectNow->pictureFrames &= 0x7f;
            } else {
                if (previous) {
                    previous->next = effectNow->next;
                } else {
                    runningWorldEffects = (WorldEffect *)effectNow->next;
                }
                effectNow->next = (int)endedWorldEffects;
                endedWorldEffects = effectNow;
                if (!lastEndedWorldEffect) {
                    lastEndedWorldEffect = effectNow;
                }
                effectNow = previous ? (WorldEffect *)previous->next : runningWorldEffects;
                continue;
            }
        }
        previous = effectNow;
        effectNow = (WorldEffect *)effectNow->next;
    }
    worldEffectFrames++;
}

/* WHAT IT DOES: Builds the quad of an entity's shadow.
 * HOW: Takes left edge, upper edge, width and height of a part of the shadow picture. The loop
 *      goes round only once.
 * Entry: the quad and the part; nothing is done when one is 0.
 * Exit: nothing. */
/* @implements 0x00753632 ff7 InitWorldShadow */
void InitWorldShadow(WorldShadowQuad *quad, PsxShortVector *picturePart)
{
    int i;

    if (quad && picturePart) {
        for (i = 0; i < 1; i++) {
            quad->colour = -0x7fbfbfc0;
            quad->palette = 0;
            quad->textureUc = picturePart->x;
            quad->textureUa = quad->textureUc;
            quad->textureVb = picturePart->y;
            quad->textureVa = quad->textureVb;
            quad->textureUd = picturePart->x + picturePart->z;
            quad->textureUb = quad->textureUd;
            quad->textureVd = picturePart->y + picturePart->height;
            quad->textureVc = quad->textureVd;
        }
    }
}

/* WHAT IT DOES: Draws a flat picture on the ground of the world map.
 * HOW: Makes the four corners from half width and half length, turns them by the angle and by
 *      the view, and projects them. Draws only when all four are in front of the camera and the
 *      depth, the smallest of the four, is in range.
 * Entry: half width, half length, height, angle, the draw record, and an offset for the screen
 *        y.
 * Exit: the draw record's screen places are changed. */
/* @implements 0x007536F4 ff7 DrawWorldGroundQuad */
void DrawWorldGroundQuad(s16 halfWidth, s16 halfLength, s16 height, s16 angle, WorldGroundQuad *quad, s16 screenOffset)
{
    ScreenVertex *theFourthVertex;
    ScreenVertex *thirdVertex;
    ScreenVertex *vertexB;
    ScreenVertex *firstVertexKept;
    float fourthVUsed;
    float thirdVUsed;
    float textureVb;
    float ownFirstV;
    float thisFourthU;
    float thirdUNow;
    float curTextureUb;
    float firstUHere;
    int theDepth;
    int oneSpare[2];
    float fourthRhwKept;
    float thirdRhwWord;
    int turnMatrixHere[8];
    int ownFourthView[2];
    float depthD;
    float curSecondRhw;
    int thirdViewStore[2];
    float thirdDepthUsed;
    float firstRhwHere;
    int thisMatrix[8];
    int secondView[2];
    float thisSecondDepth;
    int firstView[2];
    float firstDepthNow;
    s16 thisPlace[2];
    s16 offsetZ;
    int thisScreenMatrix[16];
    float fourthXHeld;
    float fourthYKept;
    float ownFourthZ;
    float fourthClipHere;
    float theClipYd;
    float clipZdKept;
    float clipWdHere;
    float nearestZ;
    float thirdXKept;
    int thirdY;
    float ownThirdZ;
    float curClipC;
    float thirdClipY;
    float clipZcHeld;
    float theThirdClipW;
    int viewMatrix[18];
    s16 anglesHere[2];
    s16 anglesZ;
    float secondXUsed;
    int secondYCur;
    float secondZ;
    float curSecondClip;
    float clipYb;
    float secondClipZ;
    float clipWbHere;
    int notUsed[3];
    int oneFirstX;
    int firstYUsed;
    int pointZa;
    float firstClipHeld;
    float clipYa;
    float theFirstClipZ;
    float myFirstClipW;
    int unused[3];

    thisPlace[0] = quad->offsetX;
    thisPlace[1] = -worldViewHeight;
    offsetZ = quad->offsetZ;
    SetWorldPointMatrix((int)thisPlace);
    fourthXHeld = (float)halfWidth;
    secondXUsed = fourthXHeld;
    ownFourthZ = (float)halfLength;
    ownThirdZ = ownFourthZ;
    thirdXKept = -secondXUsed;
    oneFirstX = *(int *)&thirdXKept;
    secondZ = -ownThirdZ;
    pointZa = *(int *)&secondZ;
    fourthYKept = (float)height;
    thirdY = *(int *)&fourthYKept;
    secondYCur = thirdY;
    firstYUsed = secondYCur;
    anglesZ = 0;
    anglesHere[0] = anglesZ;
    anglesHere[1] = angle;
    PsxRotMatrix((EffectScratchVector *)anglesHere, (PsxTurnMatrix *)turnMatrixHere);
    PsxMulRotMatrix0((PsxMatrix *)turnMatrixHere, (PsxMatrixNode *)thisMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisMatrix);
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)viewMatrix);
    MakePointToScreenMatrix((int)viewMatrix, (int)thisScreenMatrix);
    TransformPointToClip((int)thisScreenMatrix, (int)&oneFirstX, (int)&firstClipHeld);
    TransformPointToClip((int)thisScreenMatrix, (int)&secondXUsed, (int)&curSecondClip);
    TransformPointToClip((int)thisScreenMatrix, (int)&thirdXKept, (int)&curClipC);
    TransformPointToClip((int)thisScreenMatrix, (int)&fourthXHeld, (int)&fourthClipHere);
    firstRhwHere = 1.0f / myFirstClipW;
    curSecondRhw = 1.0f / clipWbHere;
    thirdRhwWord = 1.0f / theThirdClipW;
    fourthRhwKept = 1.0f / clipWdHere;
    quad->screenXa = RoundToNearest(firstClipHeld * firstRhwHere);
    quad->screenYa = RoundToNearest(clipYa * firstRhwHere);
    quad->screenXb = RoundToNearest(curSecondClip * curSecondRhw);
    quad->screenYb = RoundToNearest(clipYb * curSecondRhw);
    quad->screenXc = RoundToNearest(curClipC * thirdRhwWord);
    quad->screenYc = RoundToNearest(thirdClipY * thirdRhwWord);
    quad->screenXd = RoundToNearest(fourthClipHere * fourthRhwKept);
    quad->screenYd = RoundToNearest(theClipYd * fourthRhwKept);
    TransformPointDepth((int)viewMatrix, (int)&oneFirstX, (int)firstView);
    TransformPointDepth((int)viewMatrix, (int)&secondXUsed, (int)secondView);
    TransformPointDepth((int)viewMatrix, (int)&thirdXKept, (int)thirdViewStore);
    TransformPointDepth((int)viewMatrix, (int)&fourthXHeld, (int)ownFourthView);
    theDepth = (int)((firstDepthNow < thisSecondDepth ? firstDepthNow : thisSecondDepth) < thirdDepthUsed ? (firstDepthNow < thisSecondDepth ? firstDepthNow : thisSecondDepth) : thirdDepthUsed);
    quad->screenYa += screenOffset;
    quad->screenYb += screenOffset;
    quad->screenYc += screenOffset;
    quad->screenYd += screenOffset;
    theDepth = (theDepth < RoundToNearest(depthD) ? theDepth : RoundToNearest(depthD)) >> 4;
    if (theDepth >= 0 && (theDepth < 0x1000 && (RoundToNearest(myFirstClipW) > 0 && (RoundToNearest(clipWbHere) > 0 && (RoundToNearest(theThirdClipW) > 0 && (RoundToNearest(clipWdHere) > 0 && (ReserveSpritePrimitives(1, quad->list) && IsWorldDrawingOn()))))))) {
        firstUHere = (float)quad->textureUa * quad->list->texelWidth;
        ownFirstV = (float)quad->textureVa * quad->list->texelHeight;
        curTextureUb = (float)quad->textureUb * quad->list->texelWidth;
        textureVb = (float)quad->textureVb * quad->list->texelHeight;
        thirdUNow = (float)quad->textureUc * quad->list->texelWidth;
        thirdVUsed = (float)quad->textureVc * quad->list->texelHeight;
        thisFourthU = (float)quad->textureUd * quad->list->texelWidth;
        fourthVUsed = (float)quad->textureVd * quad->list->texelHeight;
        if (theFirstClipZ < secondClipZ) {
            nearestZ = theFirstClipZ;
        } else {
            nearestZ = secondClipZ;
            firstRhwHere = curSecondRhw;
        }
        if (nearestZ > clipZcHeld) {
            nearestZ = clipZcHeld;
            firstRhwHere = thirdRhwWord;
        }
        if (nearestZ > clipZdKept) {
            nearestZ = clipZdKept;
            firstRhwHere = fourthRhwKept;
        }
        nearestZ *= firstRhwHere;
        firstVertexKept = quad->list->currentVertices;
        firstVertexKept->x = (float)quad->screenXa;
        firstVertexKept->y = (float)quad->screenYa;
        firstVertexKept->z = *(int *)&nearestZ;
        firstVertexKept->rhw = 0x3f800000;
        firstVertexKept->colour = quad->colour;
        firstVertexKept->specular = -0x1000000;
        firstVertexKept->u = *(int *)&firstUHere;
        firstVertexKept->v = *(int *)&ownFirstV;
        vertexB = quad->list->currentVertices + 1;
        vertexB->x = (float)quad->screenXb;
        vertexB->y = (float)quad->screenYb;
        vertexB->z = *(int *)&nearestZ;
        vertexB->rhw = 0x3f800000;
        vertexB->colour = quad->colour;
        vertexB->specular = -0x1000000;
        vertexB->u = *(int *)&curTextureUb;
        vertexB->v = *(int *)&textureVb;
        thirdVertex = quad->list->currentVertices + 2;
        thirdVertex->x = (float)quad->screenXc;
        thirdVertex->y = (float)quad->screenYc;
        thirdVertex->z = *(int *)&nearestZ;
        thirdVertex->rhw = 0x3f800000;
        thirdVertex->colour = quad->colour;
        thirdVertex->specular = -0x1000000;
        thirdVertex->u = *(int *)&thirdUNow;
        thirdVertex->v = *(int *)&thirdVUsed;
        theFourthVertex = quad->list->currentVertices + 3;
        theFourthVertex->x = (float)quad->screenXd;
        theFourthVertex->y = (float)quad->screenYd;
        theFourthVertex->z = *(int *)&nearestZ;
        theFourthVertex->rhw = 0x3f800000;
        theFourthVertex->colour = quad->colour;
        theFourthVertex->specular = -0x1000000;
        theFourthVertex->u = *(int *)&thisFourthU;
        theFourthVertex->v = *(int *)&fourthVUsed;
        *quad->list->currentPalette = quad->palette;
        quad->list->lastPalette = (int)((void *)quad->palette);
    }
}

/* WHAT IT DOES: Draws the flat picture on the ground below a model on the world map.
 * HOW: The higher the model is above the ground, the smaller the picture. The older grey is
 *      made weaker too, but the colour that is drawn stays. The model's kind gives the ratio of
 *      width to length.
 * Entry: the model.
 * Exit: nothing. */
/* @implements 0x0075405A ff7 DrawWorldEntityShadow */
void DrawWorldEntityShadow(WorldEntity *entity)
{
    WorldGroundQuad *shadow;
    s16 halfWidth;
    s16 halfLength;
    int size;

    size = 32 - (entity->y - entity->shadowHeight >> 8);
    if (size < 0) {
        size = 0;
    }
    shadow = (WorldGroundQuad *)((int)entity + 144);
    shadow->brightnessC = size;
    shadow->brightnessB = size;
    shadow->brightnessA = size;
    size = 100 - (entity->y - entity->shadowHeight >> 6);
    switch ((u32)entity->modelId) {
    case 4:
    case 19:
    case 41:
    case 42:
        halfLength = size * 3 >> 1;
        halfWidth = halfLength;
        break;
    case 3:
        halfWidth = size * 2;
        halfLength = size * 3 * 2;
        break;
    case 11:
        halfWidth = size * 3 * 2;
        halfLength = size * 3 * 4;
        break;
    default:
        halfWidth = size;
        halfLength = size;
    }
    DrawWorldGroundQuad(halfWidth, halfLength, entity->shadowHeight, entity->facing + 0x800 + entity->turnOffset + GetWorldViewRoll() * 4, shadow, 0);
}

/* WHAT IT DOES: Does nothing.
 * HOW: It is called when a model gets its normal way of drawing back.
 * Entry: the model.
 * Exit: nothing. */
/* @implements 0x007541D4 ff7 RestoreWorldModel */
void RestoreWorldModel(int model)
{
}

/* WHAT IT DOES: Makes the matrix that turns the axes of a model into those of the map.
 * HOW: It is a quarter turn around the x axis.
 * Entry: the matrix.
 * Exit: nothing. */
/* @implements 0x007541D9 ff7 SetWorldAxisMatrix */
void SetWorldAxisMatrix(Matrix4 *matrix)
{
    MakeIdentityMatrix(matrix);
    matrix->m11 = 0.0f;
    matrix->m12 = 1.0f;
    matrix->m21 = -1.0f;
    matrix->m22 = 0.0f;
}

/* WHAT IT DOES: Brings a point into the space of a matrix.
 * HOW: Copies the point first, so that the result may go to the same place.
 * Entry: the matrix, the point and where the result goes.
 * Exit: nothing. */
/* @implements 0x00754212 ff7 TransformWorldPoint */
void TransformWorldPoint(Matrix4 *matrix, WorldModelPlace *point, TransformedPoint *result)
{
    int pointX;
    int y;
    int pointZ;

    pointX = point->x;
    y = point->y;
    pointZ = point->z;
    TransformPointByColumns(matrix, (FloatVector *)&pointX, result);
}

/* WHAT IT DOES: Tells whether a model is one of the three that lie fixed on the sea floor.
 * HOW: They are 17, 18 and 27. Their fog is added in another way.
 * Entry: the model number.
 * Exit: 1 or 0. */
/* @implements 0x0075424A ff7 IsBuiltUnderwaterModel */
int IsBuiltUnderwaterModel(int model)
{
    if (model == 18 || (model == 17 || model == 27)) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Prepares a model of the world map for drawing.
 * HOW: Builds its matrix from the place, the turn and the view, and sets the fields of the draw
 *      record. Its drawKind becomes 14 on some kinds of ground and for kind 29. The models 17,
 *      18, 26 to 28 and 30, which are met under water, also get an alpha that depends on depth,
 *      for the fog. Each empty if (0) is a test the compiler left out: no code of it is left,
 *      only a gap in the order the registers are used.
 * Entry: the draw record, the model or 0, the animation and its picture, and the angles.
 * Exit: nothing. */
/* @implements 0x0075426A ff7 PrepareWorldModel */
void PrepareWorldModel(WorldModelSlot *slot, WorldEntity *entity, s16 animation, s16 picture, EffectScratchVector *angles)
{
    int theFogColour;
    int colourEffectHeld[2];
    int curEffectColour[1];
    int mySpare[10];
    u8 effectOptionValue;
    int unusedHeld[3];
    int fogAlpha;
    int fogKind;
    s16 thisTerrain;
    int thisViewTurn[16];
    int ownTurnSpace[16];
    int finalTurn[16];
    int cameraMatrix[16];
    u8 model_used;
    int rollTurn[16];
    int placeMatrixNow[16];
    int viewPlacement[6];
    int shiftPart[2];
    int theTurnedX;
    int turnedY;
    int viewZ;
    int notUsed;
    int axisTurnNow[16];
    int pitchTurn[16];
    GraphicsState *graphics;
    int effectPlace;

    effectPlace = (int)&nextEffectX;
    model_used = entity ? entity->modelId : -1;
    PlaceWorldModelInView(slot, angles, (PsxMatrixNode *)viewPlacement, model_used == GetPlayerEntityModel());
    thisTerrain = entity ? entity->groundInfo & 0x1f : 0;
    graphics = GetGraphicsState();
    MakeIdentityMatrix((Matrix4 *)cameraMatrix);
    SetCameraMatrix((int)cameraMatrix, graphics);
    PsxMatrixToFloatColumns((PsxTurnMatrix *)viewPlacement, (Matrix4 *)placeMatrixNow);
    slot->pitch *= 1.40625f;
    slot->yaw *= 1.40625f;
    slot->roll *= 1.40625f;
    SetWorldAxisMatrix((Matrix4 *)axisTurnNow);
    TransformWorldPoint((Matrix4 *)placeMatrixNow, (WorldModelPlace *)((int)slot + 72), (TransformedPoint *)&theTurnedX);
    *(int *)((char *)slot + 72) = theTurnedX;
    *(int *)((char *)slot + 76) = turnedY;
    *(int *)((char *)slot + 80) = viewZ;
    ((int (*)(int, int))MakeColumnRotationMatrixX)(*(int *)((char *)slot + 84), (int)pitchTurn);
    ((int (*)(int, int))MakeColumnRotationMatrixZ)(*(int *)((char *)slot + 88), (int)rollTurn);
    MultiplyRotation((int)pitchTurn, (int)rollTurn, (int)ownTurnSpace);
    MultiplyRotation((int)placeMatrixNow, (int)ownTurnSpace, (int)thisViewTurn);
    MultiplyRotation((int)thisViewTurn, (int)axisTurnNow, (int)finalTurn);
    KeepMatrixRotation((Matrix4 *)((int)slot + 112));
    TransposeRotation((Matrix4 *)finalTurn, (Matrix4 *)((int)slot + 112));
    slot->pitch = 0.0f;
    slot->yaw = 0.0f;
    slot->roll = 0.0f;
    slot->animation = animation;
    slot->picture = picture;
    slot->isDrawn = 1;
    slot->drawKind = 0;
    if ((0x60400fa >> thisTerrain & 1 && (GetWorldMapKind() != 2 && (model_used != 3 && model_used != 25))) || model_used == 29) {
        slot->drawKind = 14;
    }
    if (entity && (entity->drawKind == 14 && slot->drawKind <= 0)) {
        RestoreWorldModel((int)slot);
    }
    if (entity) {
        entity->drawKind = slot->drawKind;
    }
    if (0) {
        /* left out by the compiler */
    }
    if (model_used == 18 || (model_used == 17 || (model_used == 26 || (model_used == 27 || (model_used == 28 || model_used == 30))))) {
        fogAlpha = 255 - (*(int *)((char *)shiftPart + 2) / 4 - 0xfa0 >> 3);
        if (fogAlpha < 0) {
            fogAlpha = 0;
        } else if (fogAlpha > 255) {
            fogAlpha = 255;
        }
        fogKind = IsBuiltUnderwaterModel(model_used) ? 11 : 9;
        InitVertexEffect(fogKind, (ModelDrawState *)colourEffectHeld);
        theFogColour = PsxGetFarColour();
        curEffectColour[0] = theFogColour;
        *(u8 *)((char *)curEffectColour + 3) = fogAlpha;
        if (fogKind == 11) {
            effectOptionValue = 0;
        }
        SetSkeletonColourEffect((ModelDrawState *)colourEffectHeld, (Skeleton *)slot->skeleton);
    }
}

/* WHAT IT DOES: Gives a model another colour, such as those of the chocobos.
 * HOW: Puts the first colours back, adds the wanted one from the table, and keeps the result as
 *      the new first colours.
 * Entry: the model and the number of the colour.
 * Exit: nothing. */
/* @implements 0x00754686 ff7 SetWorldModelColour */
void SetWorldModelColour(s16 model, s16 colour)
{
    float blue;
    float green;
    float red;
    int theAlpha;
    int unused;
    WorldModelSlot *slot;
    GraphicsState *oneGraphics;
    int unusedPlace;

    unusedPlace = (int)&nextEffectX;
    slot = GetWorldModel(model);
    oneGraphics = GetGraphicsState();
    if (slot) {
        red = (float)worldModelColours[colour].red * 0.003921569f;
        green = (float)worldModelColours[colour].green * 0.003921569f;
        blue = (float)worldModelColours[colour].blue * 0.003921569f;
        theAlpha = 0x3f800000;
        RestoreSkeletonColours(slot->skeleton, (int)oneGraphics);
        AddSkeletonColour((int)&blue, slot->skeleton, (int)oneGraphics);
        KeepSkeletonColours(slot->skeleton);
    }
}

/* WHAT IT DOES: Clears the piece of music and locks the change of music.
 * HOW: The start of the map takes the lock away again.
 * Entry: a number that is not used.
 * Exit: nothing. */
/* @implements 0x0075474A ff7 ResetWorldMusic */
void ResetWorldMusic(int unusedNumber)
{
    isWorldMusicChangeOn = 0;
    worldMusic = 0;
}

/* WHAT IT DOES: Lets scripts and vehicles change the music, or not.
 * HOW: While it is off a new piece is noted but not started.
 * Entry: 1 or 0.
 * Exit: nothing. */
/* @implements 0x00754763 ff7 SetWorldMusicChangeOn */
void SetWorldMusicChangeOn(int isOn)
{
    isWorldMusicChangeOn = isOn;
}

/* WHAT IT DOES: Starts a piece of music of the world map.
 * HOW: The list for the kind of map gives the number of the piece. The sound command depends on
 *      whether the map's own theme, 1, comes back, is left, or neither.
 * Entry: the piece, from 1 on.
 * Exit: nothing. */
/* @implements 0x00754770 ff7 PlayWorldMusic */
void PlayWorldMusic(int piece)
{
    int command;

    if (isWorldMusicChangeOn) {
        command = piece == 1 ? 24 : worldMusic - 1 ? 16 : 20;
        RunSoundCommand(command, worldMusicList[piece - 1], 4, 0, 0, 0, 0, 0, 0);
    }
    lastWorldMusic = worldMusic;
    worldMusic = piece;
}

/* WHAT IT DOES: Starts the present piece again.
 * HOW: Used when the map starts.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007547EA ff7 RestartWorldMusic */
void RestartWorldMusic(void)
{
    PlayWorldMusic(worldMusic);
}

/* WHAT IT DOES: Gives the piece of music that plays.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: the piece, or 0. */
/* @implements 0x007547FD ff7 GetWorldMusic */
int GetWorldMusic(void)
{
    return worldMusic;
}

/* WHAT IT DOES: Plays a sound effect.
 * HOW: Effects 11 and 433 also light the picture up for a moment.
 * Entry: the number of the effect.
 * Exit: nothing. */
/* @implements 0x00754807 ff7 PlayWorldSound */
void PlayWorldSound(int sound)
{
    PlaySoundEffect(sound);
    if (sound == 11) {
        StartWorldFlash();
    } else if (sound == 433) {
        StartMarkedWorldFlash();
    }
}

/* WHAT IT DOES: Stops all sound effects of the map.
 * HOW: Also brings the pitch of the channels back to normal.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00754833 ff7 StopWorldSounds */
void StopWorldSounds(void)
{
    StopAllSoundEffects();
    SetAllChannelPitches(0);
}

/* WHAT IT DOES: Sets how loud the music is.
 * HOW: Hands the number on.
 * Entry: 0 to 127.
 * Exit: nothing. */
/* @implements 0x00754847 ff7 SetWorldMusicVolume */
void SetWorldMusicVolume(int volume)
{
    SetMidiVolume(volume);
}

/* WHAT IT DOES: Changes the pitch of the sound effects over some frames, as when the buggy
 *      drives off or stops.
 * HOW: Hands both numbers on in the other order.
 * Entry: the frames and the pitch.
 * Exit: nothing. */
/* @implements 0x00754858 ff7 SlideWorldVehiclePitch */
void SlideWorldVehiclePitch(u8 frames, u8 pitch)
{
    SlideAllChannelPitches(pitch, frames);
}

/* WHAT IT DOES: Forgets the sound of the vehicle.
 * HOW: Stops nothing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075486D ff7 ResetWorldVehicleSound */
void ResetWorldVehicleSound(void)
{
    worldVehicleSound = 0;
}

/* WHAT IT DOES: Starts or stops the running sound of a vehicle.
 * HOW: Only starts a sound with a higher number than the present one. Its negative number stops
 *      it.
 * Entry: the number of the effect, or below 0 to stop.
 * Exit: nothing. */
/* @implements 0x0075487C ff7 SetWorldVehicleSound */
void SetWorldVehicleSound(int sound)
{
    if (sound > worldVehicleSound) {
        worldVehicleSound = sound;
        PlaySoundOnChannels(64, sound, 0, 0, 0);
    } else if (sound == -worldVehicleSound) {
        worldVehicleSound = 0;
        StopAllSoundEffects();
        SetAllChannelPitches(0);
    }
}

/* WHAT IT DOES: Chooses the list of music for a part of the story or a kind of map.
 * HOW: There are four lists: the start of the story, later, under water and the snowfield.
 * Entry: the set the map was loaded with, 0 to 12.
 * Exit: nothing. */
/* @implements 0x007548D0 ff7 ChooseWorldMusicList */
void ChooseWorldMusicList(int mapSet)
{
    switch (mapSet) {
    case 0:
    case 9:
        worldMusicList = (u8 *)worldMusicEarly;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        worldMusicList = (u8 *)worldMusicLate;
        break;
    case 11:
        worldMusicList = (u8 *)worldMusicUnderwater;
        break;
    case 12:
        worldMusicList = (u8 *)worldMusicSnow;
    }
}
