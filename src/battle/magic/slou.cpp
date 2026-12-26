#include "game.h"

/* WHAT IT DOES: Loads the clock and its hand, each in a solid and a see-through form, of the
 *      spell Slow.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/SLOU with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Slow is loaded. */
/* @implements 0x005B4CF0 ff7 LoadSlowEffect */
void LoadSlowEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !slowDrawings) {
        fileCount = 4;
        files = slowFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/SLOU", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&slowDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Slow.
 * HOW: Loads the models if needed and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B4D80 ff7 StartSlowEffect */
void StartSlowEffect(int targets, int caster)
{
    LoadSlowEffect();
    StartSlowTasks(targets, caster);
}

/* WHAT IT DOES: Moves one corner of the clock of Slow while the clock changes its shape.
 * HOW: The first 30 steps lead from the model's own place to the second shape. The next 15
 *      steps add a part of the way to the third shape; that way is measured from where the
 *      corner was drawn last, not from the second shape.
 * Entry: the number of the corner, its place in the model, and the corner that is drawn.
 * Exit: the corner that is drawn is moved. */
/* @implements 0x005B4D9A ff7 BendSlowClockVertex */
void BendSlowClockVertex(int vertexIndex, FloatVector *basePlace, FloatVector *shownPlace)
{
    PsxShortVector *middleShape;
    float lastPart;
    PsxShortVector *thirdShape;
    float theFirstPart;

    theFirstPart = (float)slowSecondShapeStep / 30.0f;
    lastPart = (float)slowThirdShapeStep / 15.0f;
    middleShape = (PsxShortVector *)((int)slowClockSecondShape + vertexIndex * 8);
    thirdShape = (PsxShortVector *)((int)slowClockThirdShape + vertexIndex * 8);
    shownPlace->x = ((float)middleShape->x - basePlace->x) * theFirstPart + basePlace->x + ((float)thirdShape->x - shownPlace->x) * lastPart;
    shownPlace->y = ((float)middleShape->y - basePlace->y) * theFirstPart + basePlace->y + ((float)thirdShape->y - shownPlace->y) * lastPart;
    shownPlace->z = ((float)middleShape->z - basePlace->z) * theFirstPart + basePlace->z + ((float)thirdShape->z - shownPlace->z) * lastPart;
}

/* WHAT IT DOES: Starts the clock of Slow at the edge of the screen and plays its sound.
 * HOW: Puts the clock back to its first shape. One clock serves all targets. It starts 2000 to
 *      the side and 1000 up or down as the camera sees it, on the side of the screen the middle
 *      of the targets is not on, and flies to 1000 above that middle in 30 frames. Its matrix
 *      looks the way it flies.
 * Entry: the mask of the targets and the actor that casts the spell; the actor is not used.
 * Exit: nothing. */
/* @implements 0x005B4E84 ff7 StartSlowTasks */
void StartSlowTasks(int targets, int caster)
{
    DrawingList *clockModelNow;
    int ownUnused;
    int worldMatrix[8];
    int thisSeenX;
    int thisSeenY;
    int notUsed[3];
    MovingEffectTask *clock;
    int oneNotUsed;
    s16 flight[2];
    s16 ownFlightZ;
    int spare;
    int flag;
    s16 startPlace[2];
    s16 startZ;

    slowSecondShapeStep = 0;
    slowThirdShapeStep = 0;
    clockModelNow = GetDrawingOfSet(0, slowDrawings);
    if (clockModelNow) {
        ForEachVertexWithNormal((int)BendSlowClockVertex, (DrawnPolygonSet *)clockModelNow->contents);
    }
    slowTargets = targets;
    GetTargetsCentre(targets, (PointWork *)&slowTargetsCentreX);
    clock = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunSlowClock)];
    PsxRotTrans((EffectScratchVector *)&slowTargetsCentreX, (EffectScratchWork *)&thisSeenX, &flag);
    if (thisSeenX < 0) {
        startPlace[0] = 0x7d0;
    } else {
        startPlace[0] = 0xf830;
    }
    if (thisSeenY < 0) {
        startPlace[1] = 1000;
    } else {
        startPlace[1] = 0xfc18;
    }
    startPlace[0] -= battleCameraTransX;
    startPlace[1] -= battleCameraTransY;
    startZ = -battleCameraTransZ;
    PsxTransposeMatrix((int)battleCameraMatrix, (PsxTurnMatrix *)worldMatrix);
    PsxApplyMatrixSV((PsxMatrix *)worldMatrix, (EffectScratchVector *)startPlace, (PointWork *)((int)clock + 4));
    clock->stepX = (slowTargetsCentreX - clock->x) / 30;
    flight[0] = clock->stepX;
    clock->stepY = (slowTargetsCentreY - 1000 - clock->y) / 30;
    flight[1] = clock->stepY;
    clock->stepZ = (slowTargetsCentreZ - clock->z) / 30;
    ownFlightZ = clock->stepZ;
    BuildDirectionMatrix((PsxMatrix *)flight, (PsxMatrix *)slowClockMatrix);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 65);
}

/* WHAT IT DOES: Moves and draws the clock of Slow: it flies in, turns to the camera, then
 *      spins, grows and fades.
 * HOW: Frames 0 to 29 fly in and bend the clock into its second shape. Frames 30 to 44 lead the
 *      turn over to one that faces the camera; the columns are brought back to full length and
 *      the third one is made from the other two. On frame 45 the hits of all targets are shown.
 *      Until frame 59 the clock spins about x and y, grows to four times its size, bends into
 *      its third shape and fades to black, drawn with the see-through models. The hand is drawn
 *      with the clock's matrix and goes round by a sixteenth of a circle each frame. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B5042 ff7 RunSlowClock */
void RunSlowClock(void)
{
    int columnYx;
    int secondColumnY;
    int secondColumnZ;
    int notUsed;
    int firstColumnX;
    int firstColumnY;
    int firstColumnZ;
    int unusedValue;
    int fadeLevel;
    s16 theClockRow0[2];
    s16 termsB[2];
    s16 clockTerms2Local[2];
    s16 clockTerms3Space[2];
    s16 thisTermLast;
    int thisUnused[3];
    int drawFlagsWord;
    int turnMatrixSpace[4];
    int oneTurnMatrixShift[2];
    int thisHandDepth[2];
    int unused;
    int slot;
    s16 handAngles[2];
    s16 handTurnZ;
    MovingEffectTask *oneClock;
    int time;
    int curScaleX;
    int myScaleY;
    int scaleZ;
    int ownSpare;
    s16 thisColumnZx;
    s16 thirdColumnYValue;
    s16 columnZzValue;
    int unusedKept;

    oneClock = (MovingEffectTask *)&effectTasks[currentEffectTask];
    time = oneClock->frame;
    if (time < 30) {
        if (!battlePaused) {
            slowSecondShapeStep = time + 1;
            oneClock->x += oneClock->stepX;
            oneClock->y += oneClock->stepY;
            oneClock->z += oneClock->stepZ;
        }
        fadeLevel = 0;
        drawFlagsWord = 0;
        scaleZ = 0x1000;
        myScaleY = scaleZ;
        curScaleX = myScaleY;
    } else {
        time -= 30;
        if (time < 15) {
            fadeLevel = 0;
            drawFlagsWord = 0;
            scaleZ = 0x1000;
            myScaleY = scaleZ;
            curScaleX = myScaleY;
        } else {
            time -= 15;
            if (time < 15) {
                if (!battlePaused) {
                    if (!time) {
                        for (slot = 0; slot < 10; slot++) {
                            if (slowTargets & 1 << slot) {
                                ShowTargetHit(slot);
                            }
                        }
                        slowClockSpinZ = 0;
                        slowClockSpinY = slowClockSpinZ;
                        slowClockSpinX = slowClockSpinY;
                    }
                    slowThirdShapeStep = time + 1;
                    slowClockSpinX += 260;
                    slowClockSpinY += 135;
                }
                fadeLevel = (time << 12) / 15;
                drawFlagsWord = 8;
                scaleZ = time * 0x3000 / 15 + 0x1000;
                myScaleY = scaleZ;
                curScaleX = myScaleY;
            } else {
                oneClock->state = 0xffff;
                return;
            }
        }
    }
    slowClockMatrixX = oneClock->x;
    slowClockMatrixY = oneClock->y;
    slowClockMatrixZ = oneClock->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, slowClockMatrix, (PsxMatrixNode *)theClockRow0);
    time = oneClock->frame;
    if (time < 30) {
    } else {
        time -= 30;
        if (time < 15) {
            firstColumnX = ((time << 12) + theClockRow0[0] * (15 - time)) / 15;
            firstColumnY = termsB[1] * (15 - time) / 15;
            firstColumnZ = clockTerms3Space[0] * (15 - time) / 15;
            PsxVectorNormal((EffectScratchWork *)&firstColumnX, (EffectScratchWork *)&firstColumnX);
            theClockRow0[0] = firstColumnX;
            termsB[1] = firstColumnY;
            clockTerms3Space[0] = firstColumnZ;
            columnYx = theClockRow0[1] * (15 - time) / 15;
            secondColumnY = clockTerms2Local[0];
            secondColumnZ = clockTerms3Space[1];
            PsxVectorNormal((EffectScratchWork *)&columnYx, (EffectScratchWork *)&columnYx);
            theClockRow0[1] = columnYx;
            clockTerms2Local[0] = secondColumnY;
            clockTerms3Space[1] = secondColumnZ;
            PsxOuterProduct12((ScaleWork *)&firstColumnX, (ScaleWork *)&columnYx, (EffectScratchWork *)&thisColumnZx);
            PsxVectorNormal((EffectScratchWork *)&thisColumnZx, (EffectScratchWork *)&thisColumnZx);
            termsB[0] = thisColumnZx;
            clockTerms2Local[1] = thirdColumnYValue;
            thisTermLast = columnZzValue;
        } else {
            theClockRow0[0] = 0x1000;
            firstColumnX = theClockRow0[0];
            clockTerms3Space[0] = 0;
            firstColumnZ = clockTerms3Space[0];
            termsB[1] = firstColumnZ;
            firstColumnY = termsB[1];
            columnYx = 0;
            secondColumnY = clockTerms2Local[0];
            secondColumnZ = clockTerms3Space[1];
            PsxVectorNormal((EffectScratchWork *)&columnYx, (EffectScratchWork *)&columnYx);
            theClockRow0[1] = columnYx;
            clockTerms2Local[0] = secondColumnY;
            clockTerms3Space[1] = secondColumnZ;
            PsxOuterProduct12((ScaleWork *)&firstColumnX, (ScaleWork *)&columnYx, (EffectScratchWork *)&thisColumnZx);
            PsxVectorNormal((EffectScratchWork *)&thisColumnZx, (EffectScratchWork *)&thisColumnZx);
            termsB[0] = thisColumnZx;
            clockTerms2Local[1] = thirdColumnYValue;
            thisTermLast = columnZzValue;
            PsxRotMatrixYXZ((EffectScratchVector *)&slowClockSpinX, (PsxMatrix *)turnMatrixSpace);
            PsxMulMatrix((PsxTurnMatrix *)theClockRow0, (PsxMatrix *)turnMatrixSpace);
        }
    }
    PsxScaleMatrix((PsxMatrix *)theClockRow0, (ScaleWork *)&curScaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)theClockRow0);
    PsxSetTransMatrix((PsxMatrixNode *)theClockRow0);
    PsxSetFarColour(0, 0, 0);
    slowClockFlags = drawFlagsWord | 0x80;
    slowClockFade = fadeLevel;
    if (drawFlagsWord & 8) {
        slowClockModel = GetDrawingOfSet(1, slowDrawings);
        slowHandModel = GetDrawingOfSet(3, slowDrawings);
    } else {
        slowClockModel = GetDrawingOfSet(0, slowDrawings);
        slowHandModel = GetDrawingOfSet(2, slowDrawings);
    }
    if (slowClockModel) {
        ForEachVertexWithNormal((int)BendSlowClockVertex, (DrawnPolygonSet *)slowClockModel->contents);
    }
    slowPacketPointer = DrawEffectModel((ModelDrawRequest *)&slowClockModel, battleOrderingTable + 112, 12, slowPacketPointer);
    handAngles[1] = 0;
    handAngles[0] = handAngles[1];
    handTurnZ = -(oneClock->frame * 256);
    PsxRotMatrixYXZ((EffectScratchVector *)handAngles, (PsxMatrix *)turnMatrixSpace);
    *(int *)((char *)thisHandDepth + 2) = 0;
    *(int *)((char *)oneTurnMatrixShift + 6) = *(int *)((char *)thisHandDepth + 2);
    *(int *)((char *)oneTurnMatrixShift + 2) = *(int *)((char *)oneTurnMatrixShift + 6);
    PsxCompMatrix((PsxMatrix *)theClockRow0, (char *)turnMatrixSpace, (PsxMatrixNode *)turnMatrixSpace);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrixSpace);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrixSpace);
    PsxSetFarColour(0, 0, 0);
    slowHandFlags = drawFlagsWord | 0x80;
    slowHandFade = fadeLevel;
    slowPacketPointer = DrawEffectModel((ModelDrawRequest *)&slowHandModel, battleOrderingTable + 112, 12, slowPacketPointer);
    if (!battlePaused) {
        oneClock->frame++;
    }
}
