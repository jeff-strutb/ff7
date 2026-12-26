#include "game.h"

/* WHAT IT DOES: Loads the drawings of the second club card: 19 models and 3 sprites from the
 *      folder SPECIAL/CLUB2.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004F1D90 ff7 LoadClubBeamDrawings */
void LoadClubBeamDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !clubBeamDrawings) {
        fileCount = 23;
        files = clubBeamFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/CLUB2", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&clubBeamDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the second club card, an attack of an enemy that throws a playing card:
 *      after the hit a dark ball at the attacker sends beams and stones at the target.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F1E20 ff7 PlayClubBeam */
void PlayClubBeam(int targetMask, int attacker)
{
    LoadClubBeamDrawings();
    StartClubBeam(targetMask, attacker);
}

/* WHAT IT DOES: Remembers who throws the card at whom and starts the first task of the second
 *      club card.
 * HOW: Starts the task that changes the packet buffer of the effects each frame. The card is
 *      thrown at the lowest slot of the mask only.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F1E3A ff7 StartClubBeam */
void StartClubBeam(int targetMask, int attacker)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    clubBeamTargets = targetMask;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targetMask & 1 << slot) {
            found++;
            if (found == 1) {
                clubBeamTarget = slot;
            }
        }
    }
    clubBeamAttacker = attacker;
    StartEffectTask((int)BeginClubBeam);
}

/* WHAT IT DOES: Starts the task that throws the card and the task that waits for its end.
 * HOW: Runs once and ends itself. Both tasks get the place of the target; the places at the
 *      attacker are noted as well.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F1ECB ff7 BeginClubBeam */
void BeginClubBeam(void)
{
    s16 *newTask;
    int targetPlace;
    int targetPlaceZ;

    newTask = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *newTask = 0xffff;
    GetActorBonePosition(clubBeamTarget, battleActorStates[clubBeamTarget].centerPart, (PointWork *)&targetPlace);
    newTask = (s16 *)(StartEffectTask((int)RunClubBeamCard) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetPlace;
    NoteClubBeamPlaces();
    newTask = (s16 *)(StartEffectTask((int)RunClubBeamStage) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetPlace;
}

/* WHAT IT DOES: Runs the throw of the card of the second club card.
 * HOW: Frame 2 shows the card at the attacker, frame 24 brings it before the camera, frame 72
 *      sends it from the camera to the target. The way from the camera to the target gives the
 *      turn of the card and a step of a twelfth of the distance. Each part has its own sound.
 *      The task ends at 90.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F1F6F ff7 RunClubBeamCard */
void RunClubBeamCard(void)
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
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamDrawnCard)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)&clubBeamHandX;
            distance_word = battleActorStates[clubBeamAttacker].y - clubBeamHandY;
            if (distance_word < 0) {
                distance_word *= -1;
            }
            newTask->valueA = distance_word;
            newTask->stepY = 0xfed4;
            newTask->valueD = 0x2000;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&clubBeamHandX), 469);
        }
        if (task->frame == 24) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamScreenCard)];
            newTask->y = 0xfef6;
            newTask->stepY = 33;
            newTask->valueC = 0;
            PlayEffectSound(32, 64, 470);
        }
        if (task->frame == 72) {
            GetActorBonePosition(clubBeamTarget, battleActorStates[clubBeamTarget].centerPart, (PointWork *)((int)task + 4));
            directionX = task->x - cameraEyeX;
            directionY = 0;
            myDirectionZ = task->z - cameraEyeZ;
            distance_word = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            distance_word = PsxSquareRoot0(distance_word) / 12;
            angle = AngleBetweenVectors((ScaleWork *)clubBeamFrontVector, (ScaleWork *)&directionX, (EffectScratchWork *)&turnAxis);
            BuildAxisAngleMatrix(angle, (PsxMatrix *)turnMatrix, (EffectScratchWork *)&turnAxis);
            PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)clubBeamFrontVector, (EffectScratchWork *)&directionX);
            if (oneAxisY < 0) {
                angle *= -1;
            }
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamFlyingCard)];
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
/* @implements 0x004F2240 ff7 DrawClubBeamDrawnCard */
void DrawClubBeamDrawnCard(void)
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
    angles[1] = clubBeamAttackerTurn;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrixNow);
    BuildAxisAngleMatrix(-tipAngle, (PsxMatrix *)swingMatrix, (EffectScratchWork *)clubBeamSideVector);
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
    modelRequestNow->model = GetDrawingOfSet(0, clubBeamDrawings);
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
/* @implements 0x004F2495 ff7 DrawClubBeamScreenCard */
void DrawClubBeamScreenCard(void)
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
    request->model = GetDrawingOfSet(0, clubBeamDrawings);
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
/* @implements 0x004F26D0 ff7 DrawClubBeamFlyingCard */
void DrawClubBeamFlyingCard(void)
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
    request->model = GetDrawingOfSet(0, clubBeamDrawings);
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
                StartHitMark(clubBeamTarget, 280);
            } else {
                StartHitMark(clubBeamTarget, 24);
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
/* @implements 0x004F291C ff7 NoteClubBeamPlaces */
void NoteClubBeamPlaces(void)
{
    int turnMatrix[8];
    s16 theTurn[2];
    s16 turnZ;

    GetActorBonePosition(clubBeamAttacker, battleActorStates[clubBeamAttacker].attachPart10, (PointWork *)&clubBeamHandX);
    clubBeamHandY -= 224;
    clubBeamAttackerTurn = battleActorStates[clubBeamAttacker].turnY;
    theTurn[0] = 0;
    theTurn[1] = clubBeamAttackerTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)clubBeamFrontVector, (EffectScratchWork *)clubBeamFrontAxis);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)clubBeamSideVector, (EffectScratchWork *)clubBeamSideAxis);
}

/* WHAT IT DOES: Darkens the stage for the second part of the second club card and starts that
 *      part.
 * HOW: The stage gets black in frames 78 to 89, stays so and gets light again in frames 142 to
 *      149. The beams start in frame 90; the task ends at 150.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the level goes to stageFadeLevel. */
/* @implements 0x004F29C9 ff7 RunClubBeamStage */
void RunClubBeamStage(void)
{
    EffectTask *task;
    s16 level;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 90) {
            StartClubBeamStorm(clubBeamTarget, clubBeamAttacker);
        }
        if (task->frame < 78) {
            level = 0;
        } else if (task->frame < 90) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            level = (task->frame - 78) * 341;
        } else if (task->frame >= 142) {
            level = 0x1000 - (task->frame - 142) * 512;
        } else {
            level = 0x1000;
        }
        if (task->frame >= 150) {
            level = 0;
            task->state = 0xffff;
        }
        stageFadeLevel = level;
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the task of the beams, notes where the ball floats and plays the sound.
 * HOW: The ball floats 504 over a body part of the attacker. The beams spread as wide as the
 *      body of the target and 672 more, but not over 1900.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x004F2AD8 ff7 StartClubBeamStorm */
void StartClubBeamStorm(int targetArg, int attacker)
{
    EffectTask *task;
    int spread;
    int unused[2];

    task = &effectTasks[StartEffectTask((int)RunClubBeamStorm)];
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 4));
    spread = battleActorStates[targetArg].bodyRadius + 672;
    if (spread > 0x76c) {
        spread = 0x76c;
    }
    task->target = spread;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart10, (PointWork *)&clubBeamHandX);
    clubBeamHandY -= 504;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 473);
}

/* WHAT IT DOES: Runs the ball with its beams, stones and explosions frame by frame.
 * HOW: Each frame a matrix is made that turns the beams to the camera as seen from the middle
 *      between ball and target. Frame 0 starts the dark ball, its glow and its lightning. Frame
 *      6 sends out five beams of each of two kinds to random places on the ground at the
 *      target. Frames 10 to 49 show an explosion each. In every other frame from 15 to 39 a
 *      stone flies off, for 12 to 15 frames. Frame 55 tells the battle of the hit; the task
 *      ends at 60.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004F2BA5 ff7 RunClubBeamStorm */
void RunClubBeamStorm(void)
{
    EffectTask *thisTask;
    MovingEffectTask *newTask;
    int curUnused;
    int sizeFactor;
    int baseSizeHere;
    int directionX;
    int directionY;
    int toCameraZ;
    int unused;
    int myRange;
    int halfWidth;
    int indexKept;
    int axis[4];

    thisTask = &effectTasks[currentEffectTask];
    directionX = cameraEyeX - (clubBeamHandX + thisTask->x >> 1);
    directionY = 0;
    toCameraZ = cameraEyeZ - (clubBeamHandZ + thisTask->z >> 1);
    PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    indexKept = AngleBetweenVectors((ScaleWork *)clubBeamFaceVector, (ScaleWork *)&directionX, (EffectScratchWork *)axis);
    BuildAxisAngleMatrix(indexKept, (PsxMatrix *)clubBeamFaceMatrix, (EffectScratchWork *)axis);
    if (battlePaused) {
    } else {
        if (!thisTask->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamLightning)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)&clubBeamHandX;
            newTask->valueC = 0;
            newTask->stepC = rand() % 72 + 64;
            newTask->valueD = 0;
            newTask->stepD = rand() % 58 + 44;
            newTask->target = 0x5b6;
        }
        if (!thisTask->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamGlow)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)&clubBeamHandX;
            newTask->valueC = 224;
            newTask->stepC = -(rand() % 30 + 24);
            newTask->valueD = 0xff9c;
            newTask->stepD = rand() % 20 + 12;
            newTask->target = 0x560;
        }
        if (!thisTask->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamBall)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)&clubBeamHandX;
            newTask->valueC = 18;
            newTask->stepC = -(rand() % 40 + 36);
            newTask->valueD = 36;
            newTask->stepD = rand() % 32 + 22;
            newTask->target = 0x53b;
        }
        if (thisTask->frame == 6) {
            halfWidth = thisTask->target;
            myRange = halfWidth * 2;
            for (indexKept = 0; indexKept < 5; indexKept++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamRay)];
                *(Block8 *)((char *)newTask + 4) = *(Block8 *)&clubBeamHandX;
                *(Block8 *)((char *)newTask + 12) = *(Block8 *)((char *)thisTask + 4);
                newTask->stepX += rand() % myRange - halfWidth;
                newTask->stepY = 0;
                newTask->stepZ += rand() % myRange - halfWidth;
            }
            for (indexKept = 0; indexKept < 5; indexKept++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamThinRay)];
                *(Block8 *)((char *)newTask + 4) = *(Block8 *)&clubBeamHandX;
                *(Block8 *)((char *)newTask + 12) = *(Block8 *)((char *)thisTask + 4);
                newTask->stepX += rand() % myRange - halfWidth;
                newTask->stepY = 0;
                newTask->stepZ += rand() % myRange - halfWidth;
            }
        }
        if (thisTask->frame >= 10 && thisTask->frame <= 49) {
            myRange = thisTask->target;
            halfWidth = myRange >> 1;
            baseSizeHere = 0xc80;
            for (indexKept = 0; indexKept < 1; indexKept++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamExplosion)];
                *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)thisTask + 4);
                newTask->x += rand() % myRange - halfWidth;
                newTask->y += rand() % myRange - halfWidth;
                newTask->z += rand() % myRange - halfWidth;
                sizeFactor = rand() % 0xe00 + 0xa00;
                newTask->target = baseSizeHere * sizeFactor >> 12;
            }
        }
        if (thisTask->frame >= 14 && (thisTask->frame <= 39 && thisTask->frame & 1)) {
            indexKept = rand() % 4 + 12;
            halfWidth = thisTask->target / 3 * 2;
            myRange = halfWidth * 2;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamStone)];
            *(Block8 *)((char *)newTask + 4) = *(Block8 *)&clubBeamHandX;
            newTask->valueA = indexKept;
            *(Block8 *)((char *)newTask + 12) = *(Block8 *)((char *)thisTask + 4);
            newTask->stepX += rand() % myRange - halfWidth;
            newTask->stepY = 0;
            newTask->stepZ += rand() % myRange - halfWidth;
            newTask->stepX = (newTask->stepX - newTask->x) / indexKept;
            newTask->stepY = (newTask->stepY - newTask->y) / indexKept;
            newTask->stepZ = (newTask->stepZ - newTask->z) / indexKept;
            newTask->valueB = rand() % 6;
            newTask->valueD = 0;
            newTask->valueC = 0;
            newTask->stepC = rand() % 96 + 48;
            newTask->stepD = newTask->stepC >> 1;
            baseSizeHere = rand() % 0xe00 + 0xa00;
            sizeFactor = baseSizeHere * 0x6e4 >> 12;
            newTask->target = sizeFactor >> 1;
            newTask->otherActor = (sizeFactor >> 1) / indexKept;
        }
        if (thisTask->frame == 55) {
            ShowTargetHit(clubBeamTarget);
        }
        if (thisTask->frame >= 60) {
            thisTask->state = 0xffff;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one stone that flies from the ball to the target.
 * HOW: One of six models, spinning and growing on its way. When its time is over by 4 frames or
 *      it is less than 120 over the ground it bursts: a ring of dust starts at that place and
 *      the task ends.
 * Entry: none; reads the running effect task; valueA is the time of flight, valueB the model,
 *        target the size and otherActor its growth.
 * Exit: nothing. */
/* @implements 0x004F326D ff7 DrawClubBeamStone */
void DrawClubBeamStone(void)
{
    int matrix[4];
    int matrixPlace[2];
    int shiftZ[2];
    MovingEffectTask *stone;
    ShownEffectTask *burstNow;
    s16 angles[2];
    s16 oneTurnZ;
    ModelDrawRequest *modelRequestNow;
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    stone = (MovingEffectTask *)&effectTasks[currentEffectTask];
    angles[0] = stone->valueC;
    angles[1] = 0;
    oneTurnZ = stone->valueD;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrix);
    *(int *)((char *)matrixPlace + 2) = stone->x;
    *(int *)((char *)matrixPlace + 6) = stone->y;
    *(int *)((char *)shiftZ + 2) = stone->z;
    curScaleZ = stone->target;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    modelRequestNow = (ModelDrawRequest *)GetScratchpad(0);
    modelRequestNow->model = GetDrawingOfSet(clubBeamStones[stone->valueB], clubBeamDrawings);
    modelRequestNow->flags = 0;
    modelRequestNow->textureScroll = 0;
    modelRequestNow->fade = 128;
    modelRequestNow->texturePage = 32;
    modelRequestNow->palette = 0;
    effectPacketPointer = DrawEffectModel(modelRequestNow, battleOrderingTable + 112, 12, effectPacketPointer);
    if (stone->frame >= stone->valueA + 4 || stone->y >= -120) {
        burstNow = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawClubBeamBurst)];
        *(Block8 *)((char *)burstNow + 4) = *(Block8 *)((char *)stone + 4);
        burstNow->y = 0;
        burstNow->valueC = stone->valueC;
        burstNow->stepC = rand() % 68 + 78;
        burstNow->valueE = stone->target + rand() % 512 + 256;
        burstNow->valueF = stone->target * 2;
        stone->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        stone->x += stone->stepX;
        stone->y += stone->stepY;
        stone->z += stone->stepZ;
        stone->stepX -= stone->stepX >> 6;
        stone->stepY -= stone->stepY >> 6;
        stone->stepZ -= stone->stepZ >> 6;
        stone->valueC += stone->stepC;
        stone->valueD += stone->stepD;
        stone->target += stone->otherActor;
        stone->otherActor += stone->otherActor >> 6;
        stone->frame++;
    }
}

/* WHAT IT DOES: Draws the burst where a stone comes down.
 * HOW: Stands on the ground, gets wider and lower by an eighth each frame, turns slower and
 *      slower and fades. Ends at 10.
 * Entry: none; reads the running effect task; valueE is the width, valueF the height.
 * Exit: nothing. */
/* @implements 0x004F3578 ff7 DrawClubBeamBurst */
void DrawClubBeamBurst(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    ShownEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = 0;
    thisTurn[1] = task->valueC;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)thisMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    scaleZ = task->valueE;
    scaleX = scaleZ;
    curScaleY = task->valueF;
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)thisMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(3, clubBeamDrawings);
    request->flags = 40;
    request->textureScroll = 0;
    request->fade = 128 - task->frame * 12;
    request->texturePage = 32;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 10) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueC += task->stepC;
        task->stepC -= task->stepC >> 3;
        task->valueE += task->valueE >> 3;
        task->valueF -= task->valueF >> 3;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one beam of the first kind from the ball to a place at the target.
 * HOW: The sprite is turned to the camera, then along the way to its end, and stretched to the
 *      distance. Its first 12 frames play once, the last four over and over. Fades from frame
 *      36 on and ends at 48.
 * Entry: none; reads the running effect task; the step values hold the end of the beam.
 * Exit: nothing. */
/* @implements 0x004F374D ff7 DrawClubBeamRay */
void DrawClubBeamRay(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    MovingEffectTask *task;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused[2];
    int turnAngle;
    int distance;
    s16 turn[2];
    s16 turnZNow;
    int theTurnMatrix[8];
    int axis[4];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;
    u8 level;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turn[0] = 0;
    turn[1] = 0;
    turnZNow = 0;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)thisMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxMulMatrix2((PsxMatrix *)clubBeamFaceMatrix, (PsxMatrixNode *)thisMatrix);
    directionX = task->stepX - task->x;
    directionY = task->stepY - task->y;
    myDirectionZ = task->stepZ - task->z;
    distance = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    distance = PsxSquareRoot0(distance);
    turnAngle = AngleBetweenVectors((ScaleWork *)clubBeamRayVector, (ScaleWork *)&directionX, (EffectScratchWork *)axis);
    BuildAxisAngleMatrix(turnAngle, (PsxMatrix *)theTurnMatrix, (EffectScratchWork *)axis);
    PsxMulMatrix2((PsxMatrix *)theTurnMatrix, (PsxMatrixNode *)thisMatrix);
    curScaleZ = 0x2000;
    scale = curScaleZ;
    scaleY = (distance << 12) / 0x780;
    if (scaleY > 0x7fff) {
        scaleY = 0x7fff;
    }
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&scale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)thisMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisMatrix);
    if (task->frame < 12) {
        clubBeamRayFrame = task->frame;
    } else {
        clubBeamRayFrame = (task->frame - 12) % 4 + 12;
    }
    if (task->frame >= 36) {
        level = 128 - (task->frame - 36) * 10;
    } else {
        level = 128;
    }
    clubBeamRayBlue = level;
    clubBeamRayGreen = clubBeamRayBlue;
    clubBeamRayRed = clubBeamRayGreen;
    clubBeamRayAnimation = GetSecondOfSet(1, clubBeamDrawings);
    clubBeamRayTexture = GetSpriteOfSet(1, clubBeamDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&clubBeamRayAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 48) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one beam of the second kind from the ball to a place at the target.
 * HOW: Works like the first kind, but with another sprite, of which the first 4 frames play
 *      once and the next four over and over. Fades from frame 36 on and ends at 48.
 * Entry: none; reads the running effect task; the step values hold the end of the beam.
 * Exit: nothing. */
/* @implements 0x004F39DE ff7 DrawClubBeamThinRay */
void DrawClubBeamThinRay(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    MovingEffectTask *task;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused[2];
    int turnAngle;
    int distance;
    s16 turn[2];
    s16 turnZNow;
    int theTurnMatrix[8];
    int axis[4];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;
    u8 level;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turn[0] = 0;
    turn[1] = 0;
    turnZNow = 0;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)thisMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxMulMatrix2((PsxMatrix *)clubBeamFaceMatrix, (PsxMatrixNode *)thisMatrix);
    directionX = task->stepX - task->x;
    directionY = task->stepY - task->y;
    myDirectionZ = task->stepZ - task->z;
    distance = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    distance = PsxSquareRoot0(distance);
    turnAngle = AngleBetweenVectors((ScaleWork *)clubBeamRayVector, (ScaleWork *)&directionX, (EffectScratchWork *)axis);
    BuildAxisAngleMatrix(turnAngle, (PsxMatrix *)theTurnMatrix, (EffectScratchWork *)axis);
    PsxMulMatrix2((PsxMatrix *)theTurnMatrix, (PsxMatrixNode *)thisMatrix);
    curScaleZ = 0x2000;
    scale = curScaleZ;
    scaleY = (distance << 12) / 0x780;
    if (scaleY > 0x7fff) {
        scaleY = 0x7fff;
    }
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&scale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)thisMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisMatrix);
    if (task->frame < 4) {
        clubBeamThinRayFrame = task->frame;
    } else {
        clubBeamThinRayFrame = (task->frame - 4) % 4 + 4;
    }
    if (task->frame >= 36) {
        level = 128 - (task->frame - 36) * 10;
    } else {
        level = 128;
    }
    clubBeamThinRayBlue = level;
    clubBeamThinRayGreen = clubBeamThinRayBlue;
    clubBeamThinRayRed = clubBeamThinRayGreen;
    clubBeamThinRayAnimation = GetSecondOfSet(2, clubBeamDrawings);
    clubBeamThinRayTexture = GetSpriteOfSet(2, clubBeamDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&clubBeamThinRayAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 48) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one small explosion at the target.
 * HOW: Plays the first 4 frames of a sprite that uses the third of the battle's effect sheets.
 * Entry: none; reads the running effect task; target is the size.
 * Exit: nothing. */
/* @implements 0x004F3C6F ff7 DrawClubBeamExplosion */
void DrawClubBeamExplosion(void)
{
    EffectTask *task;
    int unused[3];

    task = &effectTasks[currentEffectTask];
    clubBeamExplosionFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->target, -(task->target >> 4));
    clubBeamExplosionAnimation = GetSecondOfSet(22, clubBeamDrawings);
    clubBeamExplosionTexture = GetBattleTexture(3, battleResources);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&clubBeamExplosionAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 3) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the dark ball that floats over the attacker.
 * HOW: Spins slowly, comes in from black in 8 frames, goes to black again from frame 46 on and
 *      ends at 54.
 * Entry: none; reads the running effect task; valueC and valueD are the turn, valueE the size.
 * Exit: nothing. */
/* @implements 0x004F3D40 ff7 DrawClubBeamBall */
void DrawClubBeamBall(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    ShownEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = task->valueC;
    thisTurn[1] = task->valueD;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)thisMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    scaleZ = task->valueE;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)thisMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(11, clubBeamDrawings);
    request->flags = 168;
    request->textureScroll = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame < 8) {
        request->fade = 0x1000 - task->frame * 512;
    } else if (task->frame >= 46) {
        request->fade = (task->frame - 46) * 512;
    } else {
        request->fade = 0;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 54) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueC += task->stepC;
        task->valueD += task->stepD;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the glow around the dark ball.
 * HOW: Ten models follow each other over and over while the glow spins. It comes in for 8
 *      frames, fades from frame 46 on and ends at 54.
 * Entry: none; reads the running effect task; valueC and valueD are the turn, valueE the size.
 * Exit: nothing. */
/* @implements 0x004F3F20 ff7 DrawClubBeamGlow */
void DrawClubBeamGlow(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    ShownEffectTask *task;
    int onePicture;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = task->valueC;
    thisTurn[1] = 0;
    turnZ = task->valueD;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)thisMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    scaleZ = task->valueE;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)thisMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisMatrix);
    onePicture = task->frame % 10;
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(clubBeamGlowOrder[onePicture], clubBeamDrawings);
    request->flags = 40;
    request->textureScroll = 0;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame < 8) {
        request->fade = task->frame * 24;
    } else if (task->frame >= 46) {
        request->fade = 192 - (task->frame - 46) * 24;
    } else {
        request->fade = 192;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 54) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueC += task->stepC;
        task->valueD += task->stepD;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the lightning around the dark ball.
 * HOW: Spins and gets bright and dark again every 6 frames. Ends at 54.
 * Entry: none; reads the running effect task; valueC and valueD are the turn, valueE the size.
 * Exit: nothing. */
/* @implements 0x004F410F ff7 DrawClubBeamLightning */
void DrawClubBeamLightning(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    ShownEffectTask *task;
    int flicker;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = task->valueC;
    thisTurn[1] = 0;
    turnZ = task->valueD;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)thisMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    scaleZ = task->valueE;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)thisMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, clubBeamDrawings);
    request->flags = 40;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    flicker = task->frame % 6;
    if (flicker < 3) {
        request->fade = flicker * 42;
    } else {
        request->fade = 128 - (flicker - 3) * 42;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 54) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueC += task->stepC;
        task->valueD += task->stepD;
        task->frame++;
    }
}
