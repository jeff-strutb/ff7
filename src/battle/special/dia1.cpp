#include "game.h"

/* WHAT IT DOES: Loads the drawings of the first diamond card: 4 models and 2 sprites from the
 *      folder SPECIAL/DIA1.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004F0660 ff7 LoadDiamondCoinDrawings */
void LoadDiamondCoinDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !diamondCoinDrawings) {
        fileCount = 6;
        files = diamondCoinFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/DIA1", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&diamondCoinDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the first diamond card, an attack of an enemy that throws a playing
 *      card: after the hit coins and light rain on the target.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F06F0 ff7 PlayDiamondCoin */
void PlayDiamondCoin(int targetMask, int attacker)
{
    LoadDiamondCoinDrawings();
    StartDiamondCoin(targetMask, attacker);
}

/* WHAT IT DOES: Remembers who throws the card at whom and starts the first task of the first
 *      diamond card.
 * HOW: Starts the task that changes the packet buffer of the effects each frame. The card is
 *      thrown at the lowest slot of the mask only.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F070A ff7 StartDiamondCoin */
void StartDiamondCoin(int targetMask, int attacker)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    diamondCoinTargets = targetMask;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targetMask & 1 << slot) {
            found++;
            if (found == 1) {
                diamondCoinTarget = slot;
            }
        }
    }
    diamondCoinAttacker = attacker;
    StartEffectTask((int)BeginDiamondCoin);
}

/* WHAT IT DOES: Starts the task that throws the card and the task that waits for its end.
 * HOW: Runs once and ends itself. Both tasks get the place of the target; the places at the
 *      attacker are noted as well.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F079B ff7 BeginDiamondCoin */
void BeginDiamondCoin(void)
{
    s16 *newTask;
    int targetPlace;
    int targetPlaceZ;

    newTask = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *newTask = 0xffff;
    GetActorBonePosition(diamondCoinTarget, battleActorStates[diamondCoinTarget].centerPart, (PointWork *)&targetPlace);
    newTask = (s16 *)(StartEffectTask((int)RunDiamondCoinCard) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetPlace;
    NoteDiamondCoinPlaces();
    newTask = (s16 *)(StartEffectTask((int)AwaitDiamondCoinEnd) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetPlace;
}

/* WHAT IT DOES: Runs the throw of the card of the first diamond card.
 * HOW: Frame 2 shows the card at the attacker, frame 24 brings it before the camera, frame 72
 *      sends it from the camera to the target. The way from the camera to the target gives the
 *      turn of the card and a step of a twelfth of the distance. Each part has its own sound.
 *      The task ends at 90.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F083F ff7 RunDiamondCoinCard */
void RunDiamondCoinCard(void)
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
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondCoinDrawnCard)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)diamondCoinHandX;
            distance_word = battleActorStates[diamondCoinAttacker].y - diamondCoinHandY;
            if (distance_word < 0) {
                distance_word *= -1;
            }
            newTask->valueA = distance_word;
            newTask->stepY = 0xfed4;
            newTask->valueD = 0x2000;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)diamondCoinHandX), 469);
        }
        if (task->frame == 24) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondCoinScreenCard)];
            newTask->y = 0xfef6;
            newTask->stepY = 33;
            newTask->valueC = 0;
            PlayEffectSound(32, 64, 470);
        }
        if (task->frame == 72) {
            GetActorBonePosition(diamondCoinTarget, battleActorStates[diamondCoinTarget].centerPart, (PointWork *)((int)task + 4));
            directionX = task->x - cameraEyeX;
            directionY = 0;
            myDirectionZ = task->z - cameraEyeZ;
            distance_word = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            distance_word = PsxSquareRoot0(distance_word) / 12;
            angle = AngleBetweenVectors((ScaleWork *)diamondCoinFrontVector, (ScaleWork *)&directionX, (EffectScratchWork *)&turnAxis);
            BuildAxisAngleMatrix(angle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)&turnAxis);
            PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)diamondCoinFrontVector, (EffectScratchWork *)&directionX);
            if (oneAxisY < 0) {
                angle *= -1;
            }
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondCoinFlyingCard)];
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
/* @implements 0x004F0B10 ff7 DrawDiamondCoinDrawnCard */
void DrawDiamondCoinDrawnCard(void)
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
    angles[1] = diamondCoinAttackerTurn;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrixNow);
    BuildAxisAngleMatrix(-tipAngle, (PsxMatrix *)swingMatrix, (EffectScratchWork *)diamondCoinSideVector);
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
    modelRequestNow->model = GetDrawingOfSet(0, diamondCoinDrawings);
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
/* @implements 0x004F0D65 ff7 DrawDiamondCoinScreenCard */
void DrawDiamondCoinScreenCard(void)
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
    request->model = GetDrawingOfSet(0, diamondCoinDrawings);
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
/* @implements 0x004F0FA0 ff7 DrawDiamondCoinFlyingCard */
void DrawDiamondCoinFlyingCard(void)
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
    request->model = GetDrawingOfSet(0, diamondCoinDrawings);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 12) {
        request->flags = 8;
        request->fade = 128 - (task->frame - 12) * 16;
        request->model = GetDrawingOfSet(1, diamondCoinDrawings);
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
                StartHitMark(diamondCoinTarget, 280);
            } else {
                StartHitMark(diamondCoinTarget, 24);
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
/* @implements 0x004F1202 ff7 NoteDiamondCoinPlaces */
void NoteDiamondCoinPlaces(void)
{
    int turnMatrix[8];
    s16 theTurn[2];
    s16 turnZ;

    GetActorBonePosition(diamondCoinAttacker, battleActorStates[diamondCoinAttacker].attachPart10, (PointWork *)diamondCoinHandX);
    diamondCoinHandY -= 224;
    diamondCoinAttackerTurn = battleActorStates[diamondCoinAttacker].turnY;
    theTurn[0] = 0;
    theTurn[1] = diamondCoinAttackerTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)diamondCoinFrontVector, (EffectScratchWork *)diamondCoinFrontAxis);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)diamondCoinSideVector, (EffectScratchWork *)diamondCoinSideAxis);
}

/* WHAT IT DOES: Waits until the card has hit and starts the second part of the first diamond
 *      card.
 * HOW: Starts it in frame 90 and ends itself.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F12AF ff7 AwaitDiamondCoinEnd */
void AwaitDiamondCoinEnd(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 90) {
            StartDiamondCoinShower(diamondCoinTarget, diamondCoinAttacker);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the task of the coins over the target and its sound.
 * HOW: The coins come from a point 512 over a body part of the target. The light is spread as
 *      wide as the body and 768 more, but not over 1900.
 * Entry: the target and the acting actor, who is not used.
 * Exit: nothing. */
/* @implements 0x004F1313 ff7 StartDiamondCoinShower */
void StartDiamondCoinShower(int targetArg, int attacker)
{
    EffectTask *task;
    int spread;
    s16 topPlace[4];

    task = &effectTasks[StartEffectTask((int)RunDiamondCoinShower)];
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].attachPart10, (PointWork *)topPlace);
    task->y = topPlace[1] - 512;
    spread = battleActorStates[targetArg].bodyRadius + 768;
    if (spread > 0x76c) {
        spread = 0x76c;
    }
    task->target = spread;
    diamondCoinNextPlace = 0;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 475);
}

/* WHAT IT DOES: Runs the shower of coins over the target frame by frame.
 * HOW: In frames 4 to 10 six coins a frame are thrown out in all directions with a random spin.
 *      In frames 1 to 13 two sparks a frame burst near the point the coins come from, in frames
 *      8 to 19 four lights a frame glitter between that point and the ground. Both take their
 *      places from one list of 200 that is used round and round. Frame 35 tells the battle of
 *      the hit; the task ends at 40.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F13E9 ff7 RunDiamondCoinShower */
void RunDiamondCoinShower(void)
{
    EffectTask *thisTask;
    MovingEffectTask *newTask;
    int sizeFactor;
    int mySize;
    int range;
    int directionX;
    int directionY;
    int myDirectionZ;
    int spare;
    int spread;
    int ownSpin;
    int count;
    int thisHeight;

    if (battlePaused) {
    } else {
        thisTask = &effectTasks[currentEffectTask];
        if (thisTask->frame >= 4 && thisTask->frame <= 10) {
            for (count = 0; count < 6; count++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondCoin)];
                *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)thisTask + 4);
                directionX = rand() % 0x1000 - 0x800;
                directionY = 0;
                myDirectionZ = rand() % 0x1000 - 0x800;
                PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
                spread = rand() % 80 + 60;
                newTask->stepX = spread * directionX >> 12;
                newTask->stepY = -(rand() % 60 + 165);
                newTask->stepZ = spread * myDirectionZ >> 12;
                newTask->valueB = rand() % 22 + 26;
                ownSpin = rand() % 6 - 3;
                if (!ownSpin) {
                    ownSpin = 3;
                }
                newTask->stepC = (rand() % 72 + 84) * ownSpin;
                newTask->valueC = newTask->stepC * 2;
                newTask->stepD = (rand() % 67 + 46) * ownSpin;
                newTask->valueD = newTask->stepD;
                newTask->target = 0x492;
            }
        }
        if (thisTask->frame >= 1 && thisTask->frame <= 13) {
            ownSpin = diamondCoinNextPlace;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondCoinSparks)];
            newTask->target = ownSpin;
            spread = 256;
            range = spread * 2;
            mySize = 0x1400;
            for (count = 0; count < 2; count++) {
                diamondCoinPlaces[ownSpin].x = thisTask->x + (rand() % range - spread);
                diamondCoinPlaces[ownSpin].y = thisTask->y + (rand() % range - spread);
                diamondCoinPlaces[ownSpin].z = thisTask->z + (rand() % range - spread);
                sizeFactor = rand() % 0x1000 + 0xa00;
                diamondCoinPlaces[ownSpin].size = mySize * sizeFactor >> 12;
                ownSpin++;
                if (ownSpin >= 200) {
                    ownSpin = 0;
                }
            }
            diamondCoinNextPlace = ownSpin;
        }
        if (thisTask->frame >= 8 && thisTask->frame <= 19) {
            ownSpin = diamondCoinNextPlace;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondCoinLights)];
            newTask->target = ownSpin;
            spread = thisTask->target;
            range = spread * 2;
            mySize = 0x1400;
            thisHeight = -thisTask->y;
            thisHeight = thisHeight;
            for (count = 0; count < 4; count++) {
                diamondCoinPlaces[ownSpin].x = thisTask->x + (rand() % range - spread);
                diamondCoinPlaces[ownSpin].y = thisTask->y + rand() % thisHeight;
                diamondCoinPlaces[ownSpin].z = thisTask->z + (rand() % range - spread);
                sizeFactor = rand() % 0xe00 + 0x800;
                diamondCoinPlaces[ownSpin].size = mySize * sizeFactor >> 12;
                ownSpin++;
                if (ownSpin >= 200) {
                    ownSpin = 0;
                }
            }
            diamondCoinNextPlace = ownSpin;
        }
        if (thisTask->frame == 35) {
            ShowTargetHit(diamondCoinTarget);
        }
        if (thisTask->frame >= 40) {
            thisTask->state = 0xffff;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws four lights that glitter around the target.
 * HOW: Plays the first 3 frames of the sprite at the four places that belong to the task.
 * Entry: none; reads the running effect task; target is the first of the places.
 * Exit: nothing. */
/* @implements 0x004F1876 ff7 DrawDiamondCoinLights */
void DrawDiamondCoinLights(void)
{
    EffectTask *task;
    int place;
    int count;

    task = &effectTasks[currentEffectTask];
    diamondCoinLightFrame = task->frame;
    place = task->target;
    diamondCoinLightAnimation = GetSecondOfSet(2, diamondCoinDrawings);
    diamondCoinLightTexture = GetSpriteOfSet(2, diamondCoinDrawings);
    for (count = 0; count < 4; count++) {
        PlaceScaledBillboard((EffectScratchVector *)((int)&diamondCoinPlaces[0].x + place * 8), diamondCoinPlaces[place].size, -(diamondCoinPlaces[place].size >> 3));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&diamondCoinLightAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        place++;
        if (place >= 200) {
            place = 0;
        }
    }
    if (task->frame >= 2) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws two sparks where the coins come from.
 * HOW: Plays the first 8 frames of the sprite at the two places that belong to the task.
 * Entry: none; reads the running effect task; target is the first of the places.
 * Exit: nothing. */
/* @implements 0x004F1990 ff7 DrawDiamondCoinSparks */
void DrawDiamondCoinSparks(void)
{
    EffectTask *task;
    int place;
    int count;

    task = &effectTasks[currentEffectTask];
    diamondCoinSparkFrame = task->frame;
    place = task->target;
    diamondCoinSparkAnimation = GetSecondOfSet(3, diamondCoinDrawings);
    diamondCoinSparkTexture = GetSpriteOfSet(3, diamondCoinDrawings);
    for (count = 0; count < 2; count++) {
        PlaceScaledBillboard((EffectScratchVector *)((int)&diamondCoinPlaces[0].x + place * 8), diamondCoinPlaces[place].size, -(diamondCoinPlaces[place].size >> 3));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&diamondCoinSparkAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        place++;
        if (place >= 200) {
            place = 0;
        }
    }
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one coin that spins, falls and jumps on the ground.
 * HOW: The pull downwards gets weaker by a sixteenth each frame. On the ground the coin loses a
 *      third of its speed and is thrown up again with a quarter of its fall and a random part.
 *      From frame 24 on a second model that can fade takes its place; the task ends at 30.
 * Entry: none; reads the running effect task; valueB is the pull downwards, valueC and valueD
 *        are the spin, target the size.
 * Exit: nothing. */
/* @implements 0x004F1AAA ff7 DrawDiamondCoin */
void DrawDiamondCoin(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    MovingEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = task->valueC;
    thisTurn[1] = 0;
    turnZ = task->valueD;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)thisMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    scaleZ = task->target;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)thisMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, diamondCoinDrawings);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 24) {
        request->flags = 8;
        request->fade = 128 - (task->frame - 24) * 21;
        request->model = GetDrawingOfSet(5, diamondCoinDrawings);
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 30) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->z += task->stepZ;
        if (task->y < 0) {
            task->y += task->stepY;
            task->stepY += task->valueB;
            task->valueB -= task->valueB >> 4;
        } else {
            task->stepX = task->stepX / 3 * 2;
            task->stepZ = task->stepZ / 3 * 2;
            task->stepY = -((task->stepY >> 2) + rand() % 45);
            task->valueB = (task->valueB >> 3) + rand() % 25;
            task->y += task->stepY;
        }
        task->valueC += task->stepC;
        task->valueD += task->stepD;
        task->frame++;
    }
}
