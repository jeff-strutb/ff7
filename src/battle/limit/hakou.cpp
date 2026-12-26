#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 4 models and sprites from the folder
 *      LIMIT/HAKOU.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0046E760 ff7 LoadBladeBeamDrawings */
void LoadBladeBeamDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !bladeBeamDrawings) {
        fileCount = 4;
        files = bladeBeamFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/HAKOU", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&bladeBeamDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the first part of Cloud's limit break Blade Beam, the beam that hits the
 *      first target.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x0046E7F0 ff7 PlayBladeBeam */
int PlayBladeBeam(int targetMask, int actor)
{
    LoadBladeBeamDrawings();
    StartBladeBeam(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the second part of Blade Beam, the smaller beams that go from the first
 *      target to the others.
 * HOW: Loads the drawings when needed and starts the beams.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x0046E80C ff7 PlayBladeBeamSplit */
int PlayBladeBeamSplit(int targetMask, int actor)
{
    LoadBladeBeamDrawings();
    StartBladeBeamSplit(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the task of the first beam.
 * HOW: Only the first actor of the mask is taken as the target, and it is remembered as the
 *      place the smaller beams start from. The list of matrices is set back to its beginning.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0046E828 ff7 StartBladeBeam */
void StartBladeBeam(int targetMask, int actor)
{
    int spare;
    ActorPairTask *waitTask;
    int slot;

    bladeBeamOver = 0;
    bladeBeamIsFirst = 1;
    for (slot = 0; slot < 10; slot++) {
        if (targetMask & 1 << slot) {
            break;
        }
    }
    bladeBeamFirstTarget = slot;
    waitTask = (ActorPairTask *)&drawTasks[StartDrawTask((int)WaitForBladeBeam)];
    waitTask->target = slot;
    waitTask->actor = actor;
    bladeBeamNextMatrix = (PsxMatrix *)bladeBeamMatrices;
}

/* WHAT IT DOES: Waits 30 frames and then sends the beam off.
 * HOW: In the 30th frame the task of the flight is started for the same two actors, the sound
 *      is played and this task ends.
 * Entry: the slot of the running draw task (currentDrawTask).
 * Exit: nothing. */
/* @implements 0x0046E8B6 ff7 WaitForBladeBeam */
void WaitForBladeBeam(void)
{
    ActorPairTask *flight;
    ActorPairTask *waitTask;

    waitTask = (ActorPairTask *)&drawTasks[currentDrawTask];
    if (battlePaused) {
    } else {
        waitTask->frame++;
        if (waitTask->frame == 30) {
            flight = (ActorPairTask *)&drawTasks[StartDrawTask((int)RunBladeBeam)];
            flight->target = *(u8 *)&waitTask->target;
            flight->actor = waitTask->actor;
            waitTask->state = 0xffff;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(waitTask->actor * 0x1aec + (int)&battleActorStates[0].x)), 371);
        }
    }
}

/* WHAT IT DOES: Runs the flight of the first beam and its burst on the target.
 * HOW: Frame 0 starts the beam at the actor with an eighth of the way to the target as its
 *      step. In frame 8 it is there: flashes of light are started and either 50 puffs that
 *      spread and stop, or, when the beam is to split, 100 short lines that fly on evenly.
 *      hakouActorNotThirdTarget makes the choice. In both cases the pieces fly in random
 *      directions, mostly upwards, at 200 to 799 units per frame. The battle is told of the hit
 *      in the same frame, and the task ends after frame 20.
 * Entry: the slot of the running draw task (currentDrawTask).
 * Exit: nothing. */
/* @implements 0x0046E969 ff7 RunBladeBeam */
void RunBladeBeam(void)
{
    DriftingEffectTask *newTask;
    PsxMatrix *turnMatrix;
    EffectScratchVector *theTurn;
    int index;
    PointWork *vector;
    s16 direction[2];
    s16 myDirectionZ;
    ActorPairTask *theTask;
    int unused[2];
    BladeBeamPiece *piece;

    theTask = (ActorPairTask *)&drawTasks[currentDrawTask];
    vector = (PointWork *)GetScratchpad(0);
    theTurn = (EffectScratchVector *)((int)vector + 8);
    turnMatrix = (PsxMatrix *)((int)theTurn + 8);
    if (battlePaused) {
    } else {
        if (!theTask->frame) {
            newTask = (DriftingEffectTask *)&drawTasks[StartDrawTask((int)DrawBladeBeam)];
            GetActorBonePosition(theTask->actor, battleActorStates[theTask->actor].centerPart, (PointWork *)((int)newTask + 8));
            GetActorBonePosition(theTask->target, battleActorStates[theTask->target].centerPart, (PointWork *)&bladeBeamHitX);
            bladeBeamSplitX = bladeBeamHitX;
            bladeBeamSplitZ = bladeBeamHitZ;
            newTask->stepZ = (*(s16 *)&bladeBeamHitX - newTask->z) / 8;
            newTask->flightY = (bladeBeamHitY - newTask->placeY) / 8;
            newTask->flightZ = (*(s16 *)&bladeBeamHitZ - newTask->stepX) / 8;
            direction[0] = -newTask->stepZ;
            direction[1] = -newTask->flightY;
            myDirectionZ = -newTask->flightZ;
            BuildDirectionMatrix((PsxMatrix *)direction, bladeBeamNextMatrix);
            newTask->matrix = bladeBeamNextMatrix;
            *(int *)&bladeBeamNextMatrix += 30;
        }
        if (theTask->frame == 8) {
            if (!hakouActorNotThirdTarget) {
                for (index = 0; index < 50; index++) {
                    piece = (BladeBeamPiece *)(index * 20 + (int)bladeBeamPieces);
                    piece->picture = (rand() & 1) + 1;
                    piece->size = rand() % 0x1000 + 0x2000;
                    *(Block8 *)((char *)piece + 4) = *(Block8 *)&bladeBeamHitX;
                    vector->x = 0;
                    vector->y = 0;
                    vector->z = rand() % 600 + 200;
                    theTurn->x = rand() % 0x900 - 128;
                    theTurn->y = rand() & 0xfff;
                    theTurn->z = 0;
                    PsxRotMatrixYXZ(theTurn, turnMatrix);
                    PsxApplyMatrixSV(turnMatrix, (EffectScratchVector *)vector, (PointWork *)((int)piece + 12));
                }
                StartDrawTask((int)DrawBladeBeamPuffs);
                newTask = (DriftingEffectTask *)&drawTasks[StartDrawTask((int)StartBladeBeamFlashes)];
                GetActorBonePosition(theTask->target, battleActorStates[theTask->target].centerPart, (PointWork *)((int)newTask + 8));
            } else {
                for (index = 0; index < 100; index++) {
                    piece = (BladeBeamPiece *)(index * 20 + (int)bladeBeamPieces);
                    *(Block8 *)((char *)piece + 4) = *(Block8 *)&bladeBeamHitX;
                    piece->picture = 0;
                    piece->size = 0;
                    vector->x = 0;
                    vector->y = 0;
                    vector->z = rand() % 600 + 200;
                    theTurn->x = rand() % 0x900 - 128;
                    theTurn->y = rand() & 0xfff;
                    theTurn->z = 0;
                    PsxRotMatrixYXZ(theTurn, turnMatrix);
                    PsxApplyMatrixSV(turnMatrix, (EffectScratchVector *)vector, (PointWork *)((int)piece + 12));
                }
                StartDrawTask((int)DrawBladeBeamSparks);
                GetActorBonePosition(theTask->target, battleActorStates[theTask->target].centerPart, vector);
                newTask = (DriftingEffectTask *)&drawTasks[StartDrawTask((int)StartBladeBeamFlashes)];
                *(Block8 *)((char *)newTask + 8) = *(Block8 *)vector;
            }
        }
        if (theTask->frame == 8) {
            ShowTargetHit(theTask->target);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(theTask->target * 0x1aec + (int)&battleActorStates[0].x)), 27);
        }
        if (theTask->frame == 20) {
            theTask->state = 0xffff;
        }
        theTask->frame++;
    }
}

/* WHAT IT DOES: Draws a flying beam, moves it on and leaves a wave and shreds of light behind
 *      it.
 * HOW: The beam flies for 8 frames, half faded. The first beam ends there; a smaller one fades
 *      further for 4 frames. Each frame starts two waves on the ground, the second one half a
 *      step further back, and for the first beam six shreds at random places of the last step.
 *      The further a shred is from the middle, the further its time has run already.
 * Entry: the slot of the running draw task (currentDrawTask).
 * Exit: nothing. */
/* @implements 0x0046EE16 ff7 DrawBladeBeam */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawBladeBeam(void)
{
    int notUsed[2];
    int fade;
    int offset;
    DriftingEffectTask *part;
    EffectScratchWork *cameraMatrixHere;
    int afterMatrix;
    int theI;
    DriftingEffectTask *beam;
    int myFrames;
    int shareCur;

    beam = (DriftingEffectTask *)&drawTasks[currentDrawTask];
    bladeBeamModel = GetDrawingOfSet(0, bladeBeamDrawings);
    cameraMatrixHere = (EffectScratchWork *)GetScratchpad(0);
    afterMatrix = (int)cameraMatrixHere + 30;
    myFrames = beam->frame;
    if (myFrames < 8) {
        fade = 0;
    } else {
        myFrames -= 8;
        if (myFrames < 4) {
            if (bladeBeamIsFirst >= 1) {
                beam->state = 0xffff;
                return;
            }
            fade = (myFrames << 12) / 4;
        } else {
            beam->state = 0xffff;
            return;
        }
    }
    beam->matrix->transX = beam->z;
    beam->matrix->transY = beam->placeY;
    beam->matrix->transZ = beam->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)beam->matrix, (PsxMatrixNode *)cameraMatrixHere);
    PsxSetRotMatrix((PsxTurnMatrix *)cameraMatrixHere);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrixHere);
    PsxSetFarColour(0, 0, 0);
    bladeBeamFade = fade / 2 + 0x800;
    bladeBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&bladeBeamModel, battleOrderingTable + 112, 12, bladeBeamPacketPointer);
    if (!battlePaused) {
        for (theI = 0; theI < 2; theI++) {
            part = (DriftingEffectTask *)&effectTasks[StartEffectTask((int)DrawBladeBeamWave)];
            part->frame = theI;
            part->z = beam->z - beam->stepZ * theI / 2;
            part->placeY = 0;
            part->stepX = beam->stepX - beam->flightZ * theI / 2;
            part->stepZ = -beam->stepZ;
            part->flightY = 0;
            part->flightZ = -beam->flightZ;
            part->y = rand() % 0x800 + 0x1000;
        }
        if (beam->frame > 0 && bladeBeamIsFirst >= 1) {
            for (theI = 0; theI < 6; theI++) {
                part = (DriftingEffectTask *)&drawTasks[StartDrawTask((int)DrawBladeBeamShred)];
                part->state = rand() % 3;
                shareCur = rand() & 0xfff;
                part->z = beam->z - (beam->stepZ * shareCur >> 12);
                part->stepX = beam->stepX - (beam->flightZ * shareCur >> 12);
                offset = rand() % 600 - 300;
                part->placeY = beam->placeY + offset;
                part->frame = abs(offset) * 5 / 300;
                part->matrix = beam->matrix;
            }
        }
        beam->frame++;
        beam->z += beam->stepZ;
        beam->placeY += beam->flightY;
        beam->stepX += beam->flightZ;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws the wave of the effect twice, once on each side of its path.
 * HOW: The side vector is the direction of the flight, scaled down. The model is turned by an
 *      eighth of a circle one way, moved to one side and drawn, then the same the other way.
 *      The frame number goes up by 2 and the slot is freed at 10.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046F19D ff7 DrawBladeBeamWave */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawBladeBeamWave(void)
{
    int scratchEnd;
    int thisSpareMatrix;
    PsxTurnMatrix *waveMatrix;
    PsxMatrix *pathMatrix;
    PsxShortVector *sideVector;
    EffectTask *oneTask;
    ScaleWork *scale;

    oneTask = &effectTasks[currentEffectTask];
    s16 leftTurnStore[4] = {0, 0, 512};
    s16 rightTurn[4] = {0, 0, -512};
    bladeBeamWaveAnimation = GetSecondOfSet(2, bladeBeamDrawings);
    bladeBeamWaveTexture = GetSpriteOfSet(2, bladeBeamDrawings);
    pathMatrix = (PsxMatrix *)GetScratchpad(0);
    waveMatrix = (PsxTurnMatrix *)((int)pathMatrix + 30);
    thisSpareMatrix = (int)waveMatrix + 30;
    scratchEnd = thisSpareMatrix + 30;
    scale = (ScaleWork *)(scratchEnd + 16);
    sideVector = (PsxShortVector *)((int)scale + 16);
    scale->scaleZ = oneTask->y;
    scale->scaleY = scale->scaleZ;
    scale->scaleX = scale->scaleY;
    BuildDirectionMatrix((PsxMatrix *)((int)oneTask + 16), pathMatrix);
    sideVector->x = pathMatrix->m20 >> 6;
    sideVector->y = 0;
    sideVector->z = pathMatrix->m22 >> 6;
    PsxRotMatrixYXZ((EffectScratchVector *)leftTurnStore, (PsxMatrix *)waveMatrix);
    PsxMulMatrix2(pathMatrix, (PsxMatrixNode *)waveMatrix);
    waveMatrix->transX = oneTask->z + sideVector->z;
    waveMatrix->transY = oneTask->valueA;
    waveMatrix->transZ = oneTask->stepX + sideVector->x;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)waveMatrix, (PsxMatrixNode *)waveMatrix);
    OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)waveMatrix);
    PsxScaleMatrix((PsxMatrix *)waveMatrix, scale);
    PsxSetRotMatrix(waveMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)waveMatrix);
    bladeBeamWaveFrame = oneTask->frame / 2;
    bladeBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bladeBeamWaveAnimation, battleOrderingTable + 112, 12, bladeBeamPacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)rightTurn, (PsxMatrix *)waveMatrix);
    PsxMulMatrix2(pathMatrix, (PsxMatrixNode *)waveMatrix);
    waveMatrix->transX = oneTask->z - sideVector->z;
    waveMatrix->transY = oneTask->valueA;
    waveMatrix->transZ = oneTask->stepX - sideVector->x;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)waveMatrix, (PsxMatrixNode *)waveMatrix);
    OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)waveMatrix);
    PsxScaleMatrix((PsxMatrix *)waveMatrix, scale);
    PsxSetRotMatrix(waveMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)waveMatrix);
    bladeBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bladeBeamWaveAnimation, battleOrderingTable + 112, 12, bladeBeamPacketPointer);
    if (!battlePaused) {
        oneTask->frame += 2;
        if (oneTask->frame >= 10) {
            oneTask->state = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws a shred of light that stays behind the first beam.
 * HOW: It lies like the beam, turned by a fixed angle, and shows one of three pictures for 5
 *      frames at most.
 * Entry: the slot of the running draw task (currentDrawTask); its state is the picture.
 * Exit: nothing. */
/* @implements 0x0046F47E ff7 DrawBladeBeamShred */
void DrawBladeBeamShred(void)
{
    PsxTurnMatrix *shredMatrix;
    SmokeEffectTask *task;

    task = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    bladeBeamShredAnimation = GetSecondOfSet(1, bladeBeamDrawings);
    bladeBeamShredTexture = GetSpriteOfSet(1, bladeBeamDrawings);
    shredMatrix = (PsxTurnMatrix *)GetScratchpad(0);
    PsxRotMatrixYXZ((EffectScratchVector *)bladeBeamShredTurn, (PsxMatrix *)shredMatrix);
    PsxMulMatrix2((PsxMatrix *)task->matrix, (PsxMatrixNode *)shredMatrix);
    shredMatrix->transX = task->z;
    shredMatrix->transY = task->placeY;
    shredMatrix->transZ = task->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)shredMatrix, (PsxMatrixNode *)shredMatrix);
    PsxSetRotMatrix(shredMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)shredMatrix);
    bladeBeamShredFrame = task->state;
    bladeBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bladeBeamShredAnimation, battleOrderingTable + 112, 12, bladeBeamPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 5) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the 100 short lines that burst from the first target when the beam
 *      splits.
 * HOW: Their light falls from 255 to 0 in 10 frames, then the task ends.
 * Entry: the slot of the running draw task (currentDrawTask).
 * Exit: nothing. */
/* @implements 0x0046F5AD ff7 DrawBladeBeamSparks */
void DrawBladeBeamSparks(void)
{
    int index;
    u8 colour[4];
    OverlayTask *sparks;

    sparks = &drawTasks[currentDrawTask];
    colour[2] = sparks->frame * -255 / 10 + 255;
    colour[1] = colour[2];
    colour[0] = colour[1];
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    for (index = 0; index < 100; index++) {
        DrawBladeBeamSpark((BladeBeamSpark *)(index * 20 + (int)bladeBeamPieces), (BladeBeamSparkColour *)colour);
    }
    if (!battlePaused) {
        sparks->frame++;
        if (sparks->frame >= 10) {
            sparks->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the short lines and moves it on.
 * HOW: The line goes from the present place back along its flight, by as many steps as it is
 *      old but no more than 3, and gets black towards its end.
 * Entry: the line and its colour.
 * Exit: nothing; the state is -1 after 10 frames. */
/* @implements 0x0046F675 ff7 DrawBladeBeamSpark */
void DrawBladeBeamSpark(BladeBeamSpark *spark, BladeBeamSparkColour *colour)
{
    int tailSteps;
    int notUsed;
    TracedPoint *curTail;
    int i;
    int projectionFlags;
    PsxShadedQuadBytes *line;
    int interpolation;

    line = (PsxShadedQuadBytes *)GetPrimitiveBuffer();
    curTail = (TracedPoint *)GetScratchpad(0);
    curTail->x = spark->x;
    curTail->y = spark->y;
    curTail->z = spark->z;
    tailSteps = spark->frame;
    if (tailSteps > 3) {
        tailSteps = 3;
    }
    for (i = 0; i < tailSteps; i++) {
        curTail->x -= spark->stepX;
        curTail->y -= spark->stepY;
        curTail->z -= spark->stepZ;
    }
    PsxRotAverage3((ScratchCorners *)((int)spark + 4), curTail, curTail, (int)&interpolation, &projectionFlags);
    if (!(projectionFlags & 0x60000)) {
        line->tag = line->tag & 0xffffff | 0x4000000;
        line->code = 80;
        line->code |= 2;
        line->red0 = colour->red;
        line->green0 = colour->green;
        line->blue0 = colour->blue;
        line->red1 = 0;
        line->green1 = 0;
        line->blue1 = 0;
        DrawPsxPrimitive((PsxPacket *)line);
    }
    if (!battlePaused) {
        spark->frame++;
        if (spark->frame >= 10) {
            spark->state = 0xffff;
        } else {
            spark->x += spark->stepX;
            spark->y += spark->stepY;
            spark->z += spark->stepZ;
        }
    }
}

/* WHAT IT DOES: Starts three flashes of light at a target, one every second frame.
 * HOW: The task ends after 6 frames.
 * Entry: the slot of the running draw task (currentDrawTask).
 * Exit: nothing. */
/* @implements 0x0046F839 ff7 StartBladeBeamFlashes */
void StartBladeBeamFlashes(void)
{
    int flash;
    OverlayTask *source;

    source = &drawTasks[currentDrawTask];
    if (battlePaused) {
    } else {
        if (!(source->frame % 2)) {
            flash = StartDrawTask((int)DrawBladeBeamFlash) * 32 + (int)&drawTasks[0].state;
            *(Block8 *)((char *)flash + 8) = *(Block8 *)((char *)source + 8);
        }
        source->frame++;
        if (source->frame >= 6) {
            source->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one flash of light that spreads from a target.
 * HOW: It faces the camera, grows evenly to nearly four times its size and gets dark in 8
 *      frames.
 * Entry: the slot of the running draw task (currentDrawTask).
 * Exit: nothing. */
/* @implements 0x0046F8CD ff7 DrawBladeBeamFlash */
void DrawBladeBeamFlash(void)
{
    OverlayTask *task;
    int frames;
    int size;

    task = &drawTasks[currentDrawTask];
    bladeBeamFlashAnimation = GetSecondOfSet(3, bladeBeamDrawings);
    bladeBeamFlashTexture = GetSpriteOfSet(3, bladeBeamDrawings);
    size = (task->frame << 14) / 8;
    frames = task->frame;
    if (frames < 0) {
        bladeBeamFlashBlue = 128;
        bladeBeamFlashGreen = bladeBeamFlashBlue;
        bladeBeamFlashRed = bladeBeamFlashGreen;
    } else {
        frames = frames;
        if (frames < 8) {
            bladeBeamFlashBlue = frames * -128 / 8 + 128;
            bladeBeamFlashGreen = bladeBeamFlashBlue;
            bladeBeamFlashRed = bladeBeamFlashGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), size, 0);
    bladeBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bladeBeamFlashAnimation, battleOrderingTable + 112, 12, bladeBeamPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the 50 puffs that burst from the first target when the beam does not
 *      split.
 * HOW: Their light falls from 128 to 0 in 15 frames, then the task ends.
 * Entry: the slot of the running draw task (currentDrawTask).
 * Exit: nothing. */
/* @implements 0x0046F9F9 ff7 DrawBladeBeamPuffs */
void DrawBladeBeamPuffs(void)
{
    int index;
    u8 colour[4];
    OverlayTask *puffs;

    puffs = &drawTasks[currentDrawTask];
    colour[2] = puffs->frame * -128 / 15 + 128;
    colour[1] = colour[2];
    colour[0] = colour[1];
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    for (index = 0; index < 50; index++) {
        DrawBladeBeamPuff((BladeBeamPuff *)(index * 20 + (int)bladeBeamPieces), (BladeBeamPuffColour *)colour);
    }
    if (!battlePaused) {
        puffs->frame++;
        if (puffs->frame >= 15) {
            puffs->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the puffs and moves it on.
 * HOW: It faces the camera and loses a quarter of its speed each frame.
 * Entry: the puff and its colour.
 * Exit: nothing. */
/* @implements 0x0046FAB9 ff7 DrawBladeBeamPuff */
void DrawBladeBeamPuff(BladeBeamPuff *puff, BladeBeamPuffColour *colour)
{
    bladeBeamPuffAnimation = GetSecondOfSet(3, bladeBeamDrawings);
    bladeBeamPuffTexture = GetSpriteOfSet(3, bladeBeamDrawings);
    bladeBeamPuffFrame = puff->picture;
    bladeBeamPuffRed = colour->red;
    bladeBeamPuffGreen = colour->green;
    bladeBeamPuffBlue = colour->blue;
    PlaceScaledBillboard((EffectScratchVector *)((int)puff + 4), puff->size, 0);
    bladeBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bladeBeamPuffAnimation, battleOrderingTable + 112, 12, bladeBeamPacketPointer);
    if (!battlePaused) {
        puff->x += puff->stepX;
        puff->y += puff->stepY;
        puff->z += puff->stepZ;
        puff->stepX -= puff->stepX >> 2;
        puff->stepY -= puff->stepY >> 2;
        puff->stepZ -= puff->stepZ >> 2;
    }
}

/* WHAT IT DOES: Starts a smaller beam from the first target to every other target.
 * HOW: When the acting actor is among the targets nothing is shown and the effect counts as
 *      over. The first target is given as the actor the beams come from.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0046FBF4 ff7 StartBladeBeamSplit */
void StartBladeBeamSplit(int targetMask, int actor)
{
    int unused[3];

    if (targetMask & 1 << actor) {
        bladeBeamOver = 1;
    } else {
        bladeBeamIsFirst = 0;
        bladeBeamNextMatrix = (PsxMatrix *)bladeBeamMatrices;
        ForEachTarget(bladeBeamTargetMask = targetMask, bladeBeamFirstTarget, 0, (int)StartBladeBeamSplitOnTarget);
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(bladeBeamFirstTarget * 0x1aec + (int)&battleActorStates[0].x)), 419);
    }
}

/* WHAT IT DOES: Starts the task of one smaller beam.
 * HOW: The first target takes the place of the acting actor.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x0046FC81 ff7 StartBladeBeamSplitOnTarget */
void StartBladeBeamSplitOnTarget(u8 target)
{
    ActorPairTask *task;

    task = (ActorPairTask *)&drawTasks[StartDrawTask((int)RunBladeBeamSplit)];
    task->target = target;
    task->actor = bladeBeamFirstTarget;
}

/* WHAT IT DOES: Runs the flight of one smaller beam and tells the battle of its hit.
 * HOW: Frame 0 starts the beam where the first one ended, with an eighth of the way to its
 *      target as its step. Frame 8 is the hit; after frame 20 the effect counts as over.
 * Entry: the slot of the running draw task (currentDrawTask).
 * Exit: nothing. */
/* @implements 0x0046FCB9 ff7 RunBladeBeamSplit */
void RunBladeBeamSplit(void)
{
    DriftingEffectTask *newTask;
    int scratchEnd;
    int scratchVector;
    int unused;
    EffectScratchWork *scratch;
    s16 directionKept[2];
    s16 directionZNow;
    ActorPairTask *flightTask;
    int unused_kept[3];

    flightTask = (ActorPairTask *)&drawTasks[currentDrawTask];
    scratch = (EffectScratchWork *)GetScratchpad(0);
    scratchVector = (int)scratch + 8;
    scratchEnd = scratchVector + 8;
    if (battlePaused) {
    } else {
        if (!flightTask->frame) {
            newTask = (DriftingEffectTask *)&drawTasks[StartDrawTask((int)DrawBladeBeam)];
            *(Block8 *)((char *)newTask + 8) = *(Block8 *)&bladeBeamSplitX;
            GetActorBonePosition(flightTask->target, battleActorStates[flightTask->target].centerPart, (PointWork *)&bladeBeamSplitTargetX);
            newTask->stepZ = (bladeBeamSplitTargetX - newTask->z) / 8;
            newTask->flightY = (bladeBeamSplitTargetY - newTask->placeY) / 8;
            newTask->flightZ = (bladeBeamSplitTargetZ - newTask->stepX) / 8;
            directionKept[0] = -newTask->stepZ;
            directionKept[1] = -newTask->flightY;
            directionZNow = -newTask->flightZ;
            BuildDirectionMatrix((PsxMatrix *)directionKept, bladeBeamNextMatrix);
            newTask->matrix = bladeBeamNextMatrix;
            *(int *)&bladeBeamNextMatrix += 30;
        }
        if (flightTask->frame == 8) {
            ShowTargetHit(flightTask->target);
        }
        if (flightTask->frame == 20) {
            bladeBeamOver = 1;
            flightTask->state = 0xffff;
        }
        flightTask->frame++;
    }
}
