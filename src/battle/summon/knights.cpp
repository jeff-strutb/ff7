#include "game.h"

/* WHAT IT DOES: Loads the drawings, the knights and the sounds of the summon Knights of the
 *      Round.
 * HOW: Does nothing about the drawings before the battle resources are there or when the set is
 *      loaded already. Asks for the 19 drawings of the folder SUMMON/KNIGHTS with keep kind 0
 *      and room for 1500 faces: beams, rings, spheres, ice, a meteor, explosions, hits, the
 *      tube and the backdrop. The knights and the sounds are asked for every time.
 * Entry: none; reads battleResources.
 * Exit: nothing; knightsDrawings remembers the set. */
/* @implements 0x00476630 ff7 LoadKnightsDrawings */
void LoadKnightsDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *options;
    void *drawingFilesRef;

    if (battleResources && !knightsDrawings) {
        fileCount = 19;
        drawingFilesRef = knightsDrawingFiles;
        drawResources = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->keepRounds = 0x5dc;
        options->folder = MakeBattleDataPath("SUMMON/KNIGHTS", folderPath);
        LoadDrawingSet((void *)fileCount, drawingFilesRef, options, (int *)&knightsDrawings, (void *)drawResources);
    }
    LoadKnightModels();
    LoadSoundSets(knightsSounds);
}

/* WHAT IT DOES: Frees the models of the thirteen knights.
 * HOW: Sets each entry of the list to 0 after it is freed.
 * Entry: nothing.
 * Exit: nothing; the list is empty. */
/* @implements 0x004766E0 ff7 FreeKnightModels */
void FreeKnightModels(void)
{
    int i;

    for (i = 0; i < 13; i++) {
        FreeBattleModel((int *)knightModels[i]);
        knightModels[i] = 0;
    }
}

/* WHAT IT DOES: Loads the models of the thirteen knights.
 * HOW: Reads the files KNIGHT01.DAT to KNIGHT13.DAT of the summon's folder, unless the first
 *      one is loaded already.
 * Entry: nothing.
 * Exit: nothing; the list of models is filled. */
/* @implements 0x00476723 ff7 LoadKnightModels */
void LoadKnightModels(void)
{
    int folderPath[50];
    int knight;
    int fileName[50];

    if (!knightModels[0]) {
        for (knight = 0; knight < 13; knight++) {
            sprintf((int)fileName, (int)"%s/KNIGHT%02d.DAT", (int)MakeBattleDataPath("SUMMON/KNIGHTS", folderPath), knight + 1);
            knightModels[knight] = LoadEffectCreature(0, 6, (MemoryBlock *)fileName);
        }
    }
}

/* WHAT IT DOES: Starts the summon Knights of the Round, Ultimate End.
 * HOW: Only hands its two values on.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004767B2 ff7 StartKnightsOfTheRoundSummon */
void StartKnightsOfTheRoundSummon(int targetMask, int actor)
{
    StartKnightsScene(targetMask, actor);
}

/* WHAT IT DOES: Prepares the summon Knights of the Round and starts its tasks.
 * HOW: Clears what the last cast left, loads everything, puts the scene at the middle of the
 *      targets and turns it round when they have the smaller z than the acting actor. The
 *      display flags of the enemies are kept for later. An enemy that stands on exactly the
 *      same place as a target is noted as its double: it is shown with the targets and moves
 *      with the one it stands on. Bit 8 of the stage's hide flags is set until the end.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004767C7 ff7 StartKnightsScene */
void StartKnightsScene(int targetMask, int actor)
{
    int notUsed;
    int other;
    int first;
    int targetsCentreHeld;
    s16 centreZ;

    ClearKnightsScene();
    LoadKnightsDrawings();
    LoadKnightModels();
    GetTargetsCentre(knightsTargetMask = targetMask, (PointWork *)&targetsCentreHeld);
    if (centreZ < battleActorStates[actor].z) {
        knightsSceneTurnY = 0x800;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)knightsSceneTurn, (PsxMatrix *)&knightsSceneMatrix);
    knightsSceneZ = centreZ;
    knightsShownMask = knightsTargetMask;
    knightsDoubleMask = 0;
    for (first = 4; first < 10; first++) {
        knightsSavedFlags[first] = battleActorStates[first].displayFlags;
        if (knightsTargetMask & 1 << first && !(knightsDoubleMask & 1 << first)) {
            for (other = 4; other < 10; other++) {
                if (first != other && (battleActorStates[first].x == battleActorStates[other].x && battleActorStates[first].z == battleActorStates[other].z)) {
                    knightsDoubleOf[other] = first;
                    knightsShownMask |= 1 << other;
                    knightsDoubleMask |= 1 << other;
                }
            }
        }
    }
    StartEffectTask((int)RunKnightsScene);
    StartKnightsCamera((int)knightsCameraScript, (int)&knightsSceneMatrix, actor);
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Clears the values of the summon Knights of the Round before a new cast.
 * HOW: Clears the two places of the knights, the turn and the two matrices of the scene, the
 *      masks of the targets and the number of the next place.
 * Entry: nothing.
 * Exit: nothing; all are 0. */
/* @implements 0x004769A8 ff7 ClearKnightsScene */
void ClearKnightsScene(void)
{
    ClearMemory(264, (int)knightsPlaces);
    ClearMemory(8, (int)knightsSceneTurn);
    ClearMemory(30, (int)&knightsSceneMatrix);
    ClearMemory(30, (int)knightsViewMatrix);
    knightsTargetMask = 0;
    knightsShownMask = 0;
    knightsDoubleMask = 0;
    knightsNextHit = 0;
    knightsNextPlace = 0;
}

/* WHAT IT DOES: Starts the task that moves the camera of the summon by a script.
 * HOW: Writes the task into a fixed place of the list of effect tasks and counts it itself,
 *      instead of taking a free one.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x00476A1B ff7 StartKnightsCamera */
void StartKnightsCamera(int script, int sceneMatrix, int actor)
{
    KnightsCameraTask *task;

    knightsCameraRoutine = (int)RunKnightsCamera;
    task = (KnightsCameraTask *)knightsCameraTask;
    task->state = 0;
    effectTaskCount++;
    task->script = script;
    task->parentMatrix = sceneMatrix;
    task->actor = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of the
 *      summon.
 * HOW: Eye and target each have a record with a command that runs for some frames. While one of
 *      them has no frames left, words are read from the script; bit 0x40 of a command is for
 *      the eye. 0 waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance
 *      to the other point changes evenly, 4 goes there with a steady pull, 5 goes there with a
 *      way of easing the script names, 6 and 7 do the same on a bow to the side, 8 hangs the
 *      point on a knight's place or on a part of the knight that is shown, keeping it where it
 *      is, 9 lets go of it, 10 sets the distance of the projection, 11 leaves the camera alone
 *      for some frames; any other word ends the task. Then both points move on by a frame. The
 *      places are carried through the matrix of the scene; without one they are used as they
 *      are.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the eye and the target of the camera are set. */
/* @implements 0x00476A6B ff7 RunKnightsCamera */
void RunKnightsCamera(void)
{
    s16 word;
    int bow;
    int notUsed[65];
    int workEnd;
    PsxShortVector *otherPoint;
    int unusedHere;
    EffectScratchVector *place;
    int side;
    int projectionFlags;
    FadeEffectTask *cameraTask;
    ScratchCorners *thisWide;
    int progress;

    cameraTask = (FadeEffectTask *)&effectTasks[currentEffectTask];
    place = (EffectScratchVector *)GetScratchpad(0);
    otherPoint = (PsxShortVector *)((int)place + 8);
    thisWide = (ScratchCorners *)((int)otherPoint + 8);
    workEnd = (int)thisWide + 16;
    if (!battlePaused) {
        if (!cameraTask->frame) {
            knightsCameraEyeFramesLeft = 0;
            knightsCameraTargetFramesLeft = 0;
            knightsCameraEyePlaceNumber = 0xffff;
            knightsCameraTargetPlaceNumber = 0xffff;
            cameraTask->frame = 1;
        }
        while (!knightsCameraEyeFramesLeft || !knightsCameraTargetFramesLeft) {
            word = *(s16 *)cameraTask->script;
            (*(s16 **)&cameraTask->script)++;
            if (word & 0x40) {
                knightsMovingPoint = (KnightsCameraPoint *)&knightsCameraEyeCommand;
                knightsOtherPoint = (KnightsCameraPoint *)&knightsCameraTargetCommand;
            } else {
                knightsMovingPoint = (KnightsCameraPoint *)&knightsCameraTargetCommand;
                knightsOtherPoint = (KnightsCameraPoint *)&knightsCameraEyeCommand;
            }
            knightsMovingPoint->command = word & ~0xc0;
            switch (knightsMovingPoint->command) {
            case 0:
                knightsMovingPoint->framesLeft = ReadKnightsCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                knightsMovingPoint->x = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->y = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->z = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                break;
            case 2:
                knightsMovingPoint->framesLeft = ReadKnightsCameraFrames((int *)((int)cameraTask + 12));
                knightsMovingPoint->stepX = (*(s16 *)cameraTask->script - knightsMovingPoint->x) / knightsMovingPoint->framesLeft;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->stepY = (*(s16 *)cameraTask->script - knightsMovingPoint->y) / knightsMovingPoint->framesLeft;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->stepZ = (*(s16 *)cameraTask->script - knightsMovingPoint->z) / knightsMovingPoint->framesLeft;
                (*(s16 **)&cameraTask->script)++;
                break;
            case 3:
                place->x = knightsOtherPoint->x - knightsMovingPoint->x;
                place->y = knightsOtherPoint->y - knightsMovingPoint->y;
                place->z = knightsOtherPoint->z - knightsMovingPoint->z;
                knightsMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)knightsMovingPoint + 24) = *(Block8 *)((char *)knightsMovingPoint + 16);
                knightsMovingPoint->framesLeft = ReadKnightsCameraFrames((int *)((int)cameraTask + 12));
                place->x = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                place->y = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                place->z = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->stepX = (place->x - knightsMovingPoint->x) / knightsMovingPoint->framesLeft;
                knightsMovingPoint->stepY = (place->y - knightsMovingPoint->y) / knightsMovingPoint->framesLeft;
                knightsMovingPoint->stepZ = (place->z - knightsMovingPoint->z) / knightsMovingPoint->framesLeft;
                switch (knightsOtherPoint->command) {
                case 2:
                    otherPoint->x = knightsOtherPoint->x + knightsOtherPoint->stepX * knightsMovingPoint->framesLeft;
                    otherPoint->y = knightsOtherPoint->y + knightsOtherPoint->stepY * knightsMovingPoint->framesLeft;
                    otherPoint->z = knightsOtherPoint->z + knightsOtherPoint->stepZ * knightsMovingPoint->framesLeft;
                    break;
                default:
                    otherPoint->x = knightsOtherPoint->x;
                    otherPoint->y = knightsOtherPoint->y;
                    otherPoint->z = knightsOtherPoint->z;
                }
                place->x -= otherPoint->x;
                place->y -= otherPoint->y;
                place->z -= otherPoint->z;
                knightsMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - knightsMovingPoint->progress) / knightsMovingPoint->framesLeft;
                break;
            case 4:
                knightsMovingPoint->framesLeft = ReadKnightsCameraFrames((int *)((int)cameraTask + 12));
                place->x = *(s16 *)cameraTask->script - knightsMovingPoint->x;
                (*(s16 **)&cameraTask->script)++;
                place->y = *(s16 *)cameraTask->script - knightsMovingPoint->y;
                (*(s16 **)&cameraTask->script)++;
                place->z = *(s16 *)cameraTask->script - knightsMovingPoint->z;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->baseX = (place->x - knightsMovingPoint->stepX * knightsMovingPoint->framesLeft) * 2 / (knightsMovingPoint->framesLeft * knightsMovingPoint->framesLeft);
                knightsMovingPoint->baseY = (place->y - knightsMovingPoint->stepY * knightsMovingPoint->framesLeft) * 2 / (knightsMovingPoint->framesLeft * knightsMovingPoint->framesLeft);
                knightsMovingPoint->baseZ = (place->z - knightsMovingPoint->stepZ * knightsMovingPoint->framesLeft) * 2 / (knightsMovingPoint->framesLeft * knightsMovingPoint->framesLeft);
                break;
            case 5:
                knightsMovingPoint->framesLeft = ReadKnightsCameraFrames((int *)((int)cameraTask + 12));
                knightsMovingPoint->easeWay = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->progress = 0;
                knightsMovingPoint->progressStep = 0x1000 / knightsMovingPoint->framesLeft;
                knightsMovingPoint->baseX = knightsMovingPoint->x;
                knightsMovingPoint->baseY = knightsMovingPoint->y;
                knightsMovingPoint->baseZ = knightsMovingPoint->z;
                knightsMovingPoint->stepX = *(s16 *)cameraTask->script - knightsMovingPoint->x;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->stepY = *(s16 *)cameraTask->script - knightsMovingPoint->y;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->stepZ = *(s16 *)cameraTask->script - knightsMovingPoint->z;
                (*(s16 **)&cameraTask->script)++;
                break;
            case 6:
            case 7:
                knightsMovingPoint->framesLeft = ReadKnightsCameraFrames((int *)((int)cameraTask + 12));
                knightsMovingPoint->easeWay = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->bow = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->progress = 0;
                knightsMovingPoint->progressStep = 0x1000 / knightsMovingPoint->framesLeft;
                knightsMovingPoint->baseX = knightsMovingPoint->x;
                knightsMovingPoint->baseY = knightsMovingPoint->y;
                knightsMovingPoint->baseZ = knightsMovingPoint->z;
                knightsMovingPoint->stepX = *(s16 *)cameraTask->script - knightsMovingPoint->x;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->stepY = *(s16 *)cameraTask->script - knightsMovingPoint->y;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->stepZ = *(s16 *)cameraTask->script - knightsMovingPoint->z;
                (*(s16 **)&cameraTask->script)++;
                break;
            case 8:
                knightsMovingPoint->placeNumber = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                knightsMovingPoint->part = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                GetKnightsCameraAnchor(knightsMovingPoint->placeNumber, knightsMovingPoint->part, (int)cameraTask->parentMatrix, place);
                knightsMovingPoint->x -= place->x;
                knightsMovingPoint->y -= place->y;
                knightsMovingPoint->z -= place->z;
                break;
            case 9:
                GetKnightsCameraAnchor(knightsMovingPoint->placeNumber, knightsMovingPoint->part, (int)cameraTask->parentMatrix, place);
                knightsMovingPoint->x += place->x;
                knightsMovingPoint->y += place->y;
                knightsMovingPoint->z += place->z;
                knightsMovingPoint->placeNumber = 0xffff;
                break;
            case 11:
                knightsMovingPoint->framesLeft = ReadKnightsCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 10:
                battleViewDistance = *(s16 *)cameraTask->script;
                (*(s16 **)&cameraTask->script)++;
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        knightsMovingPoint = (KnightsCameraPoint *)&knightsCameraEyeCommand;
        knightsOtherPoint = (KnightsCameraPoint *)&knightsCameraTargetCommand;
        for (side = 0; side < 2; side++) {
            switch (knightsMovingPoint->command) {
            case 0:
                break;
            case 4:
                knightsMovingPoint->stepX += knightsMovingPoint->baseX;
                knightsMovingPoint->stepY += knightsMovingPoint->baseY;
                knightsMovingPoint->stepZ += knightsMovingPoint->baseZ;
            case 2:
                knightsMovingPoint->x += knightsMovingPoint->stepX;
                knightsMovingPoint->y += knightsMovingPoint->stepY;
                knightsMovingPoint->z += knightsMovingPoint->stepZ;
                break;
            case 3:
                knightsMovingPoint->baseX += knightsMovingPoint->stepX;
                knightsMovingPoint->baseY += knightsMovingPoint->stepY;
                knightsMovingPoint->baseZ += knightsMovingPoint->stepZ;
                knightsMovingPoint->progress += knightsMovingPoint->progressStep;
                *(int *)thisWide = knightsOtherPoint->x - knightsMovingPoint->baseX;
                *(int *)((char *)thisWide + 4) = knightsOtherPoint->y - knightsMovingPoint->baseY;
                *(int *)((char *)thisWide + 8) = knightsOtherPoint->z - knightsMovingPoint->baseZ;
                PsxVectorNormalS((EffectScratchWork *)thisWide, place);
                knightsMovingPoint->x = knightsOtherPoint->x - (place->x * knightsMovingPoint->progress >> 12);
                knightsMovingPoint->y = knightsOtherPoint->y - (place->y * knightsMovingPoint->progress >> 12);
                knightsMovingPoint->z = knightsOtherPoint->z - (place->z * knightsMovingPoint->progress >> 12);
                break;
            case 5:
                knightsMovingPoint->progress += knightsMovingPoint->progressStep;
                progress = knightsMovingPoint->progress;
                progress = EaseKnightsShare(progress, knightsMovingPoint->easeWay);
                knightsMovingPoint->x = knightsMovingPoint->baseX + (knightsMovingPoint->stepX * progress >> 12);
                knightsMovingPoint->y = knightsMovingPoint->baseY + (knightsMovingPoint->stepY * progress >> 12);
                knightsMovingPoint->z = knightsMovingPoint->baseZ + (knightsMovingPoint->stepZ * progress >> 12);
                break;
            case 6:
                knightsMovingPoint->progress += knightsMovingPoint->progressStep;
                progress = knightsMovingPoint->progress;
                bow = PsxSin(EaseKnightsShare(progress, knightsMovingPoint->easeWay) / 2);
                bow = bow * knightsMovingPoint->bow >> 12;
                progress = EaseKnightsShare(progress, knightsMovingPoint->easeWay);
                knightsMovingPoint->x = knightsMovingPoint->baseX + (knightsMovingPoint->stepX * progress >> 12) - (knightsMovingPoint->stepZ * bow >> 12);
                knightsMovingPoint->y = knightsMovingPoint->baseY + (knightsMovingPoint->stepY * progress >> 12);
                knightsMovingPoint->z = knightsMovingPoint->baseZ + (knightsMovingPoint->stepZ * progress >> 12) + (knightsMovingPoint->stepX * bow >> 12);
                break;
            case 7:
                knightsMovingPoint->progress += knightsMovingPoint->progressStep;
                progress = knightsMovingPoint->progress;
                bow = PsxSin(EaseKnightsShare(progress, -knightsMovingPoint->easeWay) / 2);
                bow = bow * knightsMovingPoint->bow >> 12;
                progress = EaseKnightsShare(progress, knightsMovingPoint->easeWay);
                knightsMovingPoint->x = knightsMovingPoint->baseX + (knightsMovingPoint->stepX * progress >> 12) - (knightsMovingPoint->stepZ * bow >> 12);
                knightsMovingPoint->y = knightsMovingPoint->baseY + (knightsMovingPoint->stepY * progress >> 12);
                knightsMovingPoint->z = knightsMovingPoint->baseZ + (knightsMovingPoint->stepZ * progress >> 12) + (knightsMovingPoint->stepX * bow >> 12);
            }
            knightsMovingPoint->framesLeft--;
            knightsMovingPoint = (KnightsCameraPoint *)&knightsCameraTargetCommand;
            knightsOtherPoint = (KnightsCameraPoint *)&knightsCameraEyeCommand;
        }
    }
    if (cameraTask->parentMatrix) {
        if (knightsCameraEyeCommand != 11) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (knightsCameraEyePlaceNumber == -1) {
                PsxRotTrans((EffectScratchVector *)&knightsCameraEyeX, (EffectScratchWork *)thisWide, &projectionFlags);
            } else {
                GetKnightsCameraAnchor(knightsCameraEyePlaceNumber, knightsCameraEyePart, (int)cameraTask->parentMatrix, place);
                place->x += knightsCameraEyeX;
                place->y += knightsCameraEyeY;
                place->z += knightsCameraEyePlaceZ;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                PsxRotTrans(place, (EffectScratchWork *)thisWide, &projectionFlags);
            }
            cameraEyeX = thisWide->corner0X;
            cameraEyeY = thisWide->corner0Z;
            cameraEyeZ = thisWide->corner1X;
        }
        if (knightsCameraTargetCommand != 11) {
            if (knightsCameraTargetPlaceNumber == -1) {
                PsxRotTrans((EffectScratchVector *)&knightsCameraTargetX, (EffectScratchWork *)thisWide, &projectionFlags);
            } else {
                GetKnightsCameraAnchor(knightsCameraTargetPlaceNumber, knightsCameraTargetPart, (int)cameraTask->parentMatrix, place);
                place->x += knightsCameraTargetX;
                place->y += knightsCameraTargetY;
                place->z += knightsCameraTargetPlaceZ;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                PsxRotTrans(place, (EffectScratchWork *)thisWide, &projectionFlags);
            }
            cameraTargetX = thisWide->corner0X;
            cameraTargetY = thisWide->corner0Z;
            cameraTargetZ = thisWide->corner1X;
        }
    } else {
        if (knightsCameraEyeCommand != 11) {
            *(int *)&cameraEyeX = knightsCameraEyeX;
            *(int *)&cameraEyeZ = knightsCameraEyePlaceZ;
        }
        if (knightsCameraTargetCommand != 11) {
            *(int *)&cameraTargetX = knightsCameraTargetX;
            *(int *)&cameraTargetZ = knightsCameraTargetPlaceZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table, counted from 1, that an effect can
 *      fill; nothing fills it in this one.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x00477DA5 ff7 ReadKnightsCameraFrames */
s16 ReadKnightsCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = knightsCameraFrameTable[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even share so that something starts or ends slowly in the summon
 *      Knights of the Round.
 * HOW: The high byte of the way says how often a quarter of a sine is put on the share; a
 *      negative way turns it round, so that the start is slow. The low byte says how much of
 *      the bent share is mixed with the even one. A way of 0 changes nothing.
 * Entry: the share, 0 to 0x1000, and the way.
 * Exit: the bent share. */
/* @implements 0x00477DDF ff7 EaseKnightsShare */
int EaseKnightsShare(int share, int way)
{
    int plainShare;
    int weight;
    int i;

    plainShare = share;
    if (way > 0) {
        weight = way >> 8;
        for (i = 0; i < weight; i++) {
            share = PsxSin(share / 4);
        }
    } else if (way < 0) {
        way = -way;
        weight = way >> 8;
        share = 0x1000 - share;
        for (i = 0; i < weight; i++) {
            share = PsxSin(share / 4);
        }
        share = 0x1000 - share;
    } else {
        return share;
    }
    weight = (way & 0xff) + 1;
    share = share * weight + plainShare * (256 - weight) >> 8;
    return share;
}

/* WHAT IT DOES: Gives the place the camera hangs on.
 * HOW: With a part number it is that part of the knight that is shown, otherwise the place kept
 *      in one of the two records of the knights. The matrix is not used.
 * Entry: the number of the record, the part or -1, the matrix of the scene and the vector to
 *        fill.
 * Exit: nothing; the vector holds the place in the scene. */
/* @implements 0x00477ECB ff7 GetKnightsCameraAnchor */
void GetKnightsCameraAnchor(int placeNumber, int part, int sceneMatrix, EffectScratchVector *result)
{
    int unused[8];

    if (part != -1) {
        GetKnightPartPlace(part, (PointWork *)result);
    } else {
        result->x = knightsKeptPlaces[placeNumber].x;
        result->y = knightsKeptPlaces[placeNumber].y;
        result->z = knightsKeptPlaces[placeNumber].z;
    }
}

/* WHAT IT DOES: Gives the place of a part of the knight that is shown, in the scene.
 * HOW: Takes the matrix of the part of actor 3 as the camera sees it, takes the shift of the
 *      scene away and turns the rest back.
 * Entry: the number of the part and the point to fill.
 * Exit: nothing; the point holds the place. */
/* @implements 0x00477F31 ff7 GetKnightPartPlace */
void GetKnightPartPlace(int part, PointWork *result)
{
    int thePartMatrix[4];
    int myShiftWords[2];
    int shiftEnd[2];
    int inverseTurn[8];

    GetActorBoneMatrix(3, part, (PsxTurnMatrix *)thePartMatrix);
    result->x = *(int *)((char *)myShiftWords + 2) - knightsViewX;
    result->y = *(int *)((char *)myShiftWords + 6) - knightsViewY;
    result->z = *(int *)((char *)shiftEnd + 2) - knightsViewZ;
    PsxTransposeMatrix((int)knightsViewMatrix, (PsxTurnMatrix *)inverseTurn);
    PsxApplyMatrixSV((PsxMatrix *)inverseTurn, (EffectScratchVector *)result, result);
}

/* WHAT IT DOES: Runs the scene of the summon Knights of the Round from the first frame to the
 *      end.
 * HOW: Every frame the halves of the packet memory change places and the matrix of the scene is
 *      put into the camera's view. By the frame it starts the parts: 15 the crater, its flying
 *      bits, the task of each target and a shake; 25 the tube of light; 55 the stage gets dark
 *      over 30 frames; 84 the stage and the other enemies are hidden; from 85 the flight
 *      through the backdrop, with new parts at 201, 306, 392, 500, 544 and 661. The knights
 *      come at 115, 169, 228, 272, 336, 387, 429, 493, 536, 652, 718, 779 and 895. At 1040 all
 *      is shown again behind a ball that breaks. At 1130 the special action ends and the
 *      knights, the picture and the sounds are freed.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00477FA1 ff7 RunKnightsScene */
void RunKnightsScene(void)
{
    int curPart;
    int notUsed[2];
    int i;
    EffectTask *sceneTask;
    int phaseFrame;
    int delay;

    sceneTask = &effectTasks[currentEffectTask];
    knightsPacketPointer = (PsxTexturedPacket *)(knightsPacketHalf * 0x5a00 + (int)knightsPacketMemory);
    knightsPacketHalf ^= 1;
    knightsTunnelPieceCount = 0;
    GetDrawingOfSet(15, knightsDrawings);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&knightsSceneMatrix, (PsxMatrixNode *)knightsViewMatrix);
    if (battlePaused) {
    } else {
        phaseFrame = sceneTask->frame;
        if (phaseFrame < 5) {
        } else {
            phaseFrame -= 5;
            if (phaseFrame < 20) {
                if (phaseFrame == 10) {
                    curPart = StartEffectTask((int)RunKnightsCrater) * 32 + (int)&effectTasks[0].state;
                    curPart = StartEffectTask((int)StartKnightsGroundBits) * 32 + (int)&effectTasks[0].state;
                    ForEachTarget(knightsTargetMask, 0, 0, (int)StartKnightsTargetTask);
                    if (knightsShownMask & ~knightsTargetMask) {
                        ForEachTarget(knightsShownMask & ~knightsTargetMask, 0, 0, (int)StartKnightsTargetTask);
                    }
                    StartKnightsShake(50, 0, 10, 30);
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                phaseFrame -= 20;
                if (phaseFrame < 30) {
                    if (!phaseFrame) {
                        curPart = StartEffectTask((int)RunKnightsTube) * 32 + (int)&effectTasks[0].state;
                    }
                } else {
                    phaseFrame -= 30;
                    if (phaseFrame < 30) {
                        if (!phaseFrame) {
                            stageColourBlue = 0;
                            stageColourGreen = stageColourBlue;
                            stageColourRed = stageColourGreen;
                            FadeStageBrightness(0x1000, 30);
                        }
                        if (phaseFrame == 29) {
                            stageHideFlags |= 7;
                            for (i = 4; i < 10; i++) {
                                if (!(knightsShownMask & 1 << i)) {
                                    battleActorStates[i].displayFlags |= 4;
                                }
                            }
                        }
                        if (phaseFrame == 28) {
                            KnightsUnusedHook();
                        }
                    } else {
                        phaseFrame -= 30;
                        if (phaseFrame < 25) {
                            if (!phaseFrame) {
                                curPart = StartEffectTask((int)StartKnightsFlight1) * 32 + (int)&effectTasks[0].state;
                                delay = 20;
                                StartKnightsDelayedSound(delay, 1, 693, 722);
                            }
                        } else {
                            phaseFrame -= 25;
                            if (phaseFrame < 5) {
                            } else {
                                phaseFrame -= 5;
                                if (phaseFrame < 5) {
                                    if (!phaseFrame) {
                                        StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight1, 1);
                                        knightsNextPlace ^= 1;
                                    }
                                } else {
                                    phaseFrame -= 5;
                                    if (phaseFrame < 49) {
                                    } else {
                                        phaseFrame -= 49;
                                        if (phaseFrame < 0) {
                                        } else {
                                            phaseFrame = phaseFrame;
                                            if (phaseFrame < 32) {
                                                if (!phaseFrame) {
                                                    StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight2, 2);
                                                    knightsNextPlace ^= 1;
                                                    delay = 20;
                                                    StartKnightsDelayedSound(delay, 2, 695, 0);
                                                    UnloadSoundEffect(689, 0);
                                                }
                                            } else {
                                                phaseFrame -= 32;
                                                if (phaseFrame < 27) {
                                                    if (!phaseFrame) {
                                                        curPart = StartEffectTask((int)StartKnightsFlight2) * 32 + (int)&effectTasks[0].state;
                                                    }
                                                } else {
                                                    phaseFrame -= 27;
                                                    if (phaseFrame < 33) {
                                                        if (!phaseFrame) {
                                                            StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight3, 3);
                                                            knightsNextPlace ^= 1;
                                                            delay = 5;
                                                            StartKnightsDelayedSound(delay, 3, 697, 723);
                                                            UnloadSoundEffect(692, 1);
                                                        }
                                                    } else {
                                                        phaseFrame -= 33;
                                                        if (phaseFrame < 11) {
                                                        } else {
                                                            phaseFrame -= 11;
                                                            if (phaseFrame < 34) {
                                                                if (!phaseFrame) {
                                                                    StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight4, 4);
                                                                    knightsNextPlace ^= 1;
                                                                    delay = 35;
                                                                    StartKnightsDelayedSound(delay, 4, 699, 0);
                                                                    UnloadSoundEffect(694, 2);
                                                                }
                                                            } else {
                                                                phaseFrame -= 34;
                                                                if (phaseFrame < 30) {
                                                                    if (!phaseFrame) {
                                                                        curPart = StartEffectTask((int)StartKnightsFlight3) * 32 + (int)&effectTasks[0].state;
                                                                    }
                                                                } else {
                                                                    phaseFrame -= 30;
                                                                    if (phaseFrame < 0) {
                                                                    } else {
                                                                        phaseFrame = phaseFrame;
                                                                        if (phaseFrame < 35) {
                                                                            if (!phaseFrame) {
                                                                                StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight5, 5);
                                                                                knightsNextPlace ^= 1;
                                                                                delay = 0;
                                                                                StartKnightsDelayedSound(delay, 5, 701, 0);
                                                                                UnloadSoundEffect(696, 3);
                                                                            }
                                                                        } else {
                                                                            phaseFrame -= 35;
                                                                            if (phaseFrame < 16) {
                                                                            } else {
                                                                                phaseFrame -= 16;
                                                                                if (phaseFrame < 5) {
                                                                                    if (!phaseFrame) {
                                                                                        StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight6, 6);
                                                                                        knightsNextPlace ^= 1;
                                                                                        delay = 0;
                                                                                        StartKnightsDelayedSound(delay, 6, 703, 0);
                                                                                        UnloadSoundEffect(698, 4);
                                                                                    }
                                                                                } else {
                                                                                    phaseFrame -= 5;
                                                                                    if (phaseFrame < 37) {
                                                                                        if (!phaseFrame) {
                                                                                            curPart = StartEffectTask((int)StartKnightsFlight4) * 32 + (int)&effectTasks[0].state;
                                                                                        }
                                                                                    } else {
                                                                                        phaseFrame -= 37;
                                                                                        if (phaseFrame < 6) {
                                                                                            if (!phaseFrame) {
                                                                                                StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight7, 7);
                                                                                                knightsNextPlace ^= 1;
                                                                                                delay = 0;
                                                                                                StartKnightsDelayedSound(delay, 7, 705, 724);
                                                                                                UnloadSoundEffect(700, 5);
                                                                                            }
                                                                                        } else {
                                                                                            phaseFrame -= 6;
                                                                                            if (phaseFrame < 58) {
                                                                                            } else {
                                                                                                phaseFrame -= 58;
                                                                                                if (phaseFrame < 7) {
                                                                                                    if (!phaseFrame) {
                                                                                                        StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight8, 8);
                                                                                                        knightsNextPlace ^= 1;
                                                                                                        delay = 10;
                                                                                                        StartKnightsDelayedSound(delay, 8, 707, 0);
                                                                                                        UnloadSoundEffect(702, 6);
                                                                                                    }
                                                                                                } else {
                                                                                                    phaseFrame -= 7;
                                                                                                    if (phaseFrame < 36) {
                                                                                                        if (!phaseFrame) {
                                                                                                            curPart = StartEffectTask((int)StartKnightsFlight5) * 32 + (int)&effectTasks[0].state;
                                                                                                        }
                                                                                                    } else {
                                                                                                        phaseFrame -= 36;
                                                                                                        if (phaseFrame < 8) {
                                                                                                            if (!phaseFrame) {
                                                                                                                StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight9, 9);
                                                                                                                knightsNextPlace ^= 1;
                                                                                                                delay = 0;
                                                                                                                StartKnightsDelayedSound(delay, 9, 709, 0);
                                                                                                                UnloadSoundEffect(724, 7);
                                                                                                            }
                                                                                                        } else {
                                                                                                            phaseFrame -= 8;
                                                                                                            if (phaseFrame < 108) {
                                                                                                                if (!phaseFrame) {
                                                                                                                    curPart = StartEffectTask((int)StartKnightsFlight6) * 32 + (int)&effectTasks[0].state;
                                                                                                                }
                                                                                                            } else {
                                                                                                                phaseFrame -= 108;
                                                                                                                if (phaseFrame < 0) {
                                                                                                                } else {
                                                                                                                    phaseFrame = phaseFrame;
                                                                                                                    if (phaseFrame < 0) {
                                                                                                                    } else {
                                                                                                                        phaseFrame = phaseFrame;
                                                                                                                        if (phaseFrame < 9) {
                                                                                                                            if (!phaseFrame) {
                                                                                                                                StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight10, 10);
                                                                                                                                knightsNextPlace ^= 1;
                                                                                                                                delay = 15;
                                                                                                                                StartKnightsDelayedSound(delay, 10, 711, 0);
                                                                                                                                UnloadSoundEffect(706, 8);
                                                                                                                            }
                                                                                                                        } else {
                                                                                                                            phaseFrame -= 9;
                                                                                                                            if (phaseFrame < 57) {
                                                                                                                                if (!phaseFrame) {
                                                                                                                                    curPart = StartEffectTask((int)StartKnightsFlight7) * 32 + (int)&effectTasks[0].state;
                                                                                                                                }
                                                                                                                            } else {
                                                                                                                                phaseFrame -= 57;
                                                                                                                                if (phaseFrame < 0) {
                                                                                                                                } else {
                                                                                                                                    phaseFrame = phaseFrame;
                                                                                                                                    if (phaseFrame < 0) {
                                                                                                                                    } else {
                                                                                                                                        phaseFrame = phaseFrame;
                                                                                                                                        if (phaseFrame < 10) {
                                                                                                                                            if (!phaseFrame) {
                                                                                                                                                StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight11, 11);
                                                                                                                                                knightsNextPlace ^= 1;
                                                                                                                                                delay = 20;
                                                                                                                                                StartKnightsDelayedSound(delay, 11, 713, 0);
                                                                                                                                                UnloadSoundEffect(708, 9);
                                                                                                                                            }
                                                                                                                                        } else {
                                                                                                                                            phaseFrame -= 10;
                                                                                                                                            if (phaseFrame < 51) {
                                                                                                                                            } else {
                                                                                                                                                phaseFrame -= 51;
                                                                                                                                                if (phaseFrame < 0) {
                                                                                                                                                } else {
                                                                                                                                                    phaseFrame = phaseFrame;
                                                                                                                                                    if (phaseFrame < 11) {
                                                                                                                                                        if (!phaseFrame) {
                                                                                                                                                            StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight12, 12);
                                                                                                                                                            knightsNextPlace ^= 1;
                                                                                                                                                            delay = 30;
                                                                                                                                                            StartKnightsDelayedSound(delay, 12, 715, 0);
                                                                                                                                                            UnloadSoundEffect(710, 10);
                                                                                                                                                        }
                                                                                                                                                    } else {
                                                                                                                                                        phaseFrame -= 11;
                                                                                                                                                        if (phaseFrame < 60) {
                                                                                                                                                        } else {
                                                                                                                                                            phaseFrame -= 60;
                                                                                                                                                            if (phaseFrame < 15) {
                                                                                                                                                                if (!phaseFrame) {
                                                                                                                                                                    PlayEffectSound(34, 64, 13);
                                                                                                                                                                    UnloadSoundEffect(712, 11);
                                                                                                                                                                }
                                                                                                                                                            } else {
                                                                                                                                                                phaseFrame -= 15;
                                                                                                                                                                if (phaseFrame < 15) {
                                                                                                                                                                } else {
                                                                                                                                                                    phaseFrame -= 15;
                                                                                                                                                                    if (phaseFrame < 15) {
                                                                                                                                                                    } else {
                                                                                                                                                                        phaseFrame -= 15;
                                                                                                                                                                        if (phaseFrame < 48) {
                                                                                                                                                                            if (!phaseFrame) {
                                                                                                                                                                                StartKnight((PointWork *)(knightsNextPlace * 132 + (int)knightsPlaces), (int)RunKnight13, 13);
                                                                                                                                                                                knightsNextPlace ^= 1;
                                                                                                                                                                                delay = 5;
                                                                                                                                                                                StartKnightsDelayedSound(delay, 14, 720, 721);
                                                                                                                                                                                UnloadSoundEffect(714, 12);
                                                                                                                                                                            }
                                                                                                                                                                        } else {
                                                                                                                                                                            phaseFrame -= 48;
                                                                                                                                                                            if (phaseFrame < 18) {
                                                                                                                                                                            } else {
                                                                                                                                                                                phaseFrame -= 18;
                                                                                                                                                                                if (phaseFrame < 54) {
                                                                                                                                                                                } else {
                                                                                                                                                                                    phaseFrame -= 54;
                                                                                                                                                                                    if (phaseFrame < 10) {
                                                                                                                                                                                    } else {
                                                                                                                                                                                        phaseFrame -= 10;
                                                                                                                                                                                        if (phaseFrame < 5) {
                                                                                                                                                                                        } else {
                                                                                                                                                                                            phaseFrame -= 5;
                                                                                                                                                                                            if (phaseFrame < 5) {
                                                                                                                                                                                            } else {
                                                                                                                                                                                                phaseFrame -= 5;
                                                                                                                                                                                                if (phaseFrame < 5) {
                                                                                                                                                                                                } else {
                                                                                                                                                                                                    phaseFrame -= 5;
                                                                                                                                                                                                    if (phaseFrame < 10) {
                                                                                                                                                                                                        if (!phaseFrame) {
                                                                                                                                                                                                            stageFadeLevel = 0;
                                                                                                                                                                                                            stageHideFlags &= 0xf8;
                                                                                                                                                                                                            for (i = 4; i < 10; i++) {
                                                                                                                                                                                                                if (!(knightsShownMask & 1 << i)) {
                                                                                                                                                                                                                    battleActorStates[i].displayFlags = battleActorStates[i].displayFlags & ~0x4 | knightsSavedFlags[i] & 4;
                                                                                                                                                                                                                }
                                                                                                                                                                                                            }
                                                                                                                                                                                                            curPart = StartEffectTask((int)RunKnightsShell) * 32 + (int)&effectTasks[0].state;
                                                                                                                                                                                                        }
                                                                                                                                                                                                    } else {
                                                                                                                                                                                                        phaseFrame -= 10;
                                                                                                                                                                                                        if (phaseFrame < 10) {
                                                                                                                                                                                                        } else {
                                                                                                                                                                                                            phaseFrame -= 10;
                                                                                                                                                                                                            if (phaseFrame < 10) {
                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                phaseFrame -= 10;
                                                                                                                                                                                                                if (phaseFrame < 45) {
                                                                                                                                                                                                                    if (phaseFrame == 10) {
                                                                                                                                                                                                                        PlayEffectSound(34, 64, 15);
                                                                                                                                                                                                                        UnloadSoundEffect(716, 13);
                                                                                                                                                                                                                    }
                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                    phaseFrame -= 45;
                                                                                                                                                                                                                    if (phaseFrame < 15) {
                                                                                                                                                                                                                        if (phaseFrame == 13) {
                                                                                                                                                                                                                            KnightsUnusedHook();
                                                                                                                                                                                                                        }
                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                        StartDrawTask((int)EndSpecialActionTask);
                                                                                                                                                                                                                        stageHideFlags = 0;
                                                                                                                                                                                                                        sceneTask->state = 0xffff;
                                                                                                                                                                                                                        FreeKnightModels();
                                                                                                                                                                                                                        if (knightsGroundPicture >= 0) {
                                                                                                                                                                                                                            ReleaseEffectTexture(knightsGroundPicture);
                                                                                                                                                                                                                            knightsGroundPicture = -1;
                                                                                                                                                                                                                        }
                                                                                                                                                                                                                        UnloadSoundEffect(719, 14);
                                                                                                                                                                                                                        UnloadSoundEffect(728, 15);
                                                                                                                                                                                                                    }
                                                                                                                                                                                                                }
                                                                                                                                                                                                            }
                                                                                                                                                                                                        }
                                                                                                                                                                                                    }
                                                                                                                                                                                                }
                                                                                                                                                                                            }
                                                                                                                                                                                        }
                                                                                                                                                                                    }
                                                                                                                                                                                }
                                                                                                                                                                            }
                                                                                                                                                                        }
                                                                                                                                                                    }
                                                                                                                                                                }
                                                                                                                                                            }
                                                                                                                                                        }
                                                                                                                                                    }
                                                                                                                                                }
                                                                                                                                            }
                                                                                                                                        }
                                                                                                                                    }
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        sceneTask->frame++;
    }
}

/* WHAT IT DOES: Starts a shake of the camera in the summon Knights of the Round.
 * HOW: Puts the strength and the three lengths in the task: x is the strength, y, z and valueA
 *      the lengths.
 * Entry: the strength, and the frames it grows, stays and dies away.
 * Exit: nothing. */
/* @implements 0x00478CD7 ff7 StartKnightsShake */
void StartKnightsShake(s16 strength, s16 growFrames, s16 holdFrames, s16 fadeFrames)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunKnightsShake)];
    task->x = strength;
    task->y = growFrames;
    task->z = holdFrames;
    task->valueA = fadeFrames;
}

/* WHAT IT DOES: Shakes the camera up and down.
 * HOW: The strength grows, stays and dies away in the three lengths of the task. The camera is
 *      shifted one way on odd frames and the other way on even ones.
 * Entry: none; reads the running effect task.
 * Exit: nothing; cameraShakeY is set, and is 0 at the end. */
/* @implements 0x00478D26 ff7 RunKnightsShake */
void RunKnightsShake(void)
{
    int theShare;
    EffectTask *task;
    int phaseFrame;
    int shift;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        phaseFrame = task->frame;
        if (phaseFrame < task->y) {
            theShare = (phaseFrame << 12) / task->y;
            shift = task->x * theShare >> 12;
        } else {
            phaseFrame -= task->y;
            if (phaseFrame < task->z) {
                shift = task->x;
            } else {
                phaseFrame -= task->z;
                if (phaseFrame < task->valueA) {
                    theShare = (phaseFrame << 12) / task->valueA;
                    shift = task->x * (0x1000 - theShare) >> 12;
                } else {
                    task->state = 0xffff;
                    cameraShakeY = 0;
                    return;
                }
            }
        }
        cameraShakeY = task->frame & 1 ? shift : -shift;
        task->frame++;
    }
}

/* The surface at knightsCraterMesh: 17 rings of 32 points, one record of 30 words for each quad between two
 * rings, then a colour for each ring. */
struct RingMesh {
    /* 0x00000 */ s16 points[17][32][4];
    /* 0x01100 */ int prims[16][32][30];
    /* 0x10100 */ int colors[17];
};

/* WHAT IT DOES: Lets the ground under the targets sink in a round crater.
 * HOW: The first frame takes the picture of the ground and builds the mesh. For 10 frames and
 *      then for 30 more the depth and the brightness at the middle and at the edge move from
 *      one set to the next. All 16 rings of 32 quads are drawn with the colours of their rings,
 *      from one of two sets of packets that take turns. After that a circle is projected for 30
 *      frames, whose triangles are filled in but never handed on, and the task waits 40 more
 *      and ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the task is ended or its frame count goes up. */
/* @implements 0x00478E4F ff7 RunKnightsCrater */
void RunKnightsCrater(void)
{
    int middleBrightness;
    PsxTexturedQuad *triangle;
    int angleAfter;
    int angle;
    int column;
    KnightsDrawnCraterFace *face;
    int ringHere;
    int progress;
    int outer_brightness_cur;
    EffectTask *craterTask;
    int time;

    craterTask = &effectTasks[currentEffectTask];
    if (!(knightsCraterWorkReady & 1)) {
        knightsCraterWorkReady |= 1;
        knightsCraterWork = (KnightsCraterWork *)GetScratchpad(0);
    }
    if (!craterTask->frame) {
        PhotographKnightsGround();
        BuildKnightsCrater();
        craterTask->frame++;
    } else {
        time = craterTask->frame;
        if (time < 40) {
            if (time < 10) {
                progress = (time << 12) / 10;
                if (!battlePaused) {
                    progress = EaseKnightsShare(progress, 767);
                    middleBrightness = (progress * -32 >> 12) + 128;
                    outer_brightness_cur = (progress * -96 >> 12) + 128;
                    SetKnightsCrater(progress * 1000 >> 12, middleBrightness, outer_brightness_cur);
                }
            } else {
                progress = (time - 10 << 12) / 30;
                if (!battlePaused) {
                    progress = EaseKnightsShare(progress, 0);
                    middleBrightness = (progress * -96 >> 12) + 96;
                    outer_brightness_cur = (progress * -32 >> 12) + 32;
                    SetKnightsCrater((progress * 500 >> 12) + 1000, middleBrightness, outer_brightness_cur);
                }
            }
            PsxSetRotMatrix((PsxTurnMatrix *)knightsViewMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)knightsViewMatrix);
            SetPrimitiveSprite(15, 4, (int)GetEffectTexture(knightsGroundPicture));
            UpdateGteMatrices();
            for (ringHere = 0; ringHere < 16; ringHere++) {
                for (column = 0; column < 32; column++) {
                    face = (KnightsDrawnCraterFace *)((RingMesh *)knightsCraterMesh)->prims[ringHere][column];
                    knightsCraterWork->averageDepth = (int)PsxRotAverage4((QuadCorners *)face->corner0, (SmokeEffectTask *)face->corner1, (TrailEdge *)face->corner2, (SmokeEffectTask *)face->corner3, (int)knightsCraterWork + 28, (int *)((int)knightsCraterWork + 32));
                    if (!(knightsCraterWork->projectionFlags & 0x60000)) {
                        *(int *)((char *)face + knightsCraterPacketSet * 52 + 32) = *(int *)((char *)knightsCraterMesh + ringHere * 4 + 0x10100);
                        *(int *)((char *)face + knightsCraterPacketSet * 52 + 20) = *(int *)((char *)face + knightsCraterPacketSet * 52 + 32);
                        *(int *)((char *)face + knightsCraterPacketSet * 52 + 56) = *(int *)((char *)knightsCraterMesh + ringHere * 4 + 0x10104);
                        *(int *)((char *)face + knightsCraterPacketSet * 52 + 44) = *(int *)((char *)face + knightsCraterPacketSet * 52 + 56);
                        DrawPsxPrimitive((PsxPacket *)((int)face + knightsCraterPacketSet * 52 + 16));
                    }
                }
            }
            knightsCraterPacketSet ^= 1;
        } else {
            time -= 40;
            if (time < 30) {
                triangle = (PsxTexturedQuad *)GetPrimitiveBuffer();
                knightsCraterWork->corner2Y = 0;
                knightsCraterWork->corner1Y = 0;
                knightsCraterWork->corner0Z = 0;
                knightsCraterWork->corner0Y = 0;
                knightsCraterWork->corner0X = 0;
                PsxSetRotMatrix((PsxTurnMatrix *)knightsViewMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)knightsViewMatrix);
                UpdateGteMatrices();
                for (ringHere = 0; ringHere < 32; ringHere++) {
                    angle = (ringHere << 12) / 32;
                    angleAfter = (ringHere + 1 << 12) / 32;
                    knightsCraterWork->corner1X = PsxSin(angle) * 0x11d0 >> 12;
                    knightsCraterWork->corner1Z = PsxCos(angle) * 0x11d0 >> 12;
                    knightsCraterWork->corner2X = PsxSin(angleAfter) * 0x11d0 >> 12;
                    knightsCraterWork->corner2Z = PsxCos(angleAfter) * 0x11d0 >> 12;
                    PsxRotAverage3Again((ScratchCorners *)knightsCraterWork, (TracedPoint *)((int)knightsCraterWork + 8), (TracedPoint *)((int)knightsCraterWork + 16), (int)knightsCraterWork + 28, (int *)((int)knightsCraterWork + 32));
                    if (!(knightsCraterWork->projectionFlags & 0x60000)) {
                        triangle->tag = 0x4000000;
                        triangle->colour = 0x20000000;
                    }
                }
                battlePacketPointer = (PsxTexturedPacket *)triangle;
            } else {
                time -= 10;
                if (time < 30) {
                } else {
                    time -= 30;
                    if (time < 30) {
                    } else {
                        craterTask->state = 0xffff;
                        return;
                    }
                }
            }
        }
        if (!battlePaused) {
            craterTask->frame++;
        }
    }
}

/* WHAT IT DOES: Takes the picture of the stage's ground that the crater is covered with.
 * HOW: Works out a matrix that looks at the place of the scene, and the corner of the part of
 *      the screen.
 * Entry: nothing.
 * Exit: nothing; the picture is asked for. */
/* @implements 0x00479349 ff7 PhotographKnightsGround */
void PhotographKnightsGround(void)
{
    int viewMatrix[8];

    knightsPictureLeft = battleViewX;
    knightsPictureTop = battleViewY;
    knightsGroundTurnM22 = knightsSceneMatrix;
    knightsGroundTurnM00 = knightsGroundTurnM22;
    if (knightsSceneTurnY) {
        knightsGroundTurnZ = knightsSceneZ;
    } else {
        knightsGroundTurnZ = -knightsSceneZ;
    }
    PsxCompMatrix((PsxMatrix *)knightsGroundCamera, (char *)&knightsGroundTurnM00, (PsxMatrixNode *)viewMatrix);
    TakeKnightsGroundPicture((PsxTurnMatrix *)viewMatrix, (PsxShortVector *)&knightsPictureLeft);
}

/* WHAT IT DOES: Has the ground of the stage drawn into a texture.
 * HOW: Asks for part 1 of the stage. The first keep kind that is set, 1, is replaced by 4 at
 *      once. Nothing happens when the stage is not loaded.
 * Entry: the matrix to look with and the part of the screen: left, top, width and height.
 * Exit: nothing; the number of the texture is remembered. */
/* @implements 0x004793D3 ff7 TakeKnightsGroundPicture */
void TakeKnightsGroundPicture(PsxTurnMatrix *viewMatrix, PsxShortVector *screenPart)
{
    int stageModel;
    PictureCopyRequest *copy;

    PsxSetRotMatrix(viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    if (battleResources && *(int *)battleResources) {
        stageModel = *(int *)battleResources;
        copy = TakeEffectTexture();
        if (copy) {
            copy->source = 1;
            copy->model = GetStagePart(1, stageModel);
            PsxMatrixToTransposedFloat(viewMatrix, (Matrix4 *)((int)copy + 136));
            copy->colourKeyOn = 1;
            copy->textureKind = 14;
            copy->blendKind = 1;
            copy->blendKind = 4;
            copy->left = screenPart->x;
            copy->top = screenPart->y;
            copy->width = screenPart->z;
            copy->height = screenPart->height;
            copy->stepX = 1;
            copy->stepY = 1;
            knightsGroundPicture = copy->slot;
        }
    }
}

/* WHAT IT DOES: Builds the mesh of the crater: the quads of 16 rings and the points of 17.
 * HOW: Each quad gets the addresses of its four points, texture coordinates from a circle that
 *      grows with the ring, six texels each, and its colours, which are darker in the last
 *      ring. It is done for both sets of packets. The points lie on circles in one plane, 48
 *      units for a texel.
 * Entry: nothing.
 * Exit: nothing; the mesh is filled in. */
/* @implements 0x004794FC ff7 BuildKnightsCrater */
void BuildKnightsCrater(void)
{
    int nextAngle;
    int packetSet;
    int angle;
    int column;
    KnightsCraterFace *face;
    int ring;
    int thisOuterRadius;
    int thisRadius;

    for (ring = 0; ring < 16; ring++) {
        thisRadius = ring * 6;
        thisOuterRadius = thisRadius + 6 < 96 ? thisRadius + 6 : 95;
        for (column = 0; column < 32; column++) {
            face = (KnightsCraterFace *)((RingMesh *)knightsCraterMesh)->prims[ring][column];
            face->corner0 = (int)knightsCraterMesh + ring * 256 + column * 8;
            face->corner1 = (int)knightsCraterMesh + ring * 256 + (column + 1) % 32 * 8;
            face->corner2 = (int)knightsCraterMesh + (ring + 1) * 256 + column * 8;
            face->corner3 = (int)knightsCraterMesh + (ring + 1) * 256 + (column + 1) % 32 * 8;
            angle = (column << 12) / 32;
            nextAngle = (column + 1 << 12) / 32;
            for (packetSet = 0; packetSet < 2; packetSet++) {
                *(int *)((char *)face + packetSet * 52 + 16) = 0xc000000;
                *(u8 *)((char *)face + packetSet * 52 + 28) = (thisRadius * PsxSin(angle) >> 12) + 96;
                *(u8 *)((char *)face + packetSet * 52 + 29) = (thisRadius * PsxCos(angle) >> 12) + 96;
                *(u8 *)((char *)face + packetSet * 52 + 40) = (thisRadius * PsxSin(nextAngle) >> 12) + 96;
                *(u8 *)((char *)face + packetSet * 52 + 41) = (thisRadius * PsxCos(nextAngle) >> 12) + 96;
                *(u8 *)((char *)face + packetSet * 52 + 52) = (thisOuterRadius * PsxSin(angle) >> 12) + 96;
                *(u8 *)((char *)face + packetSet * 52 + 53) = (thisOuterRadius * PsxCos(angle) >> 12) + 96;
                *(u8 *)((char *)face + packetSet * 52 + 64) = (thisOuterRadius * PsxSin(nextAngle) >> 12) + 96;
                *(u8 *)((char *)face + packetSet * 52 + 65) = (thisOuterRadius * PsxCos(nextAngle) >> 12) + 96;
                *(s16 *)((char *)face + packetSet * 52 + 42) = 333;
                if (ring < 15) {
                    *(int *)((char *)face + packetSet * 52 + 20) = 0x3c808080;
                    *(int *)((char *)face + packetSet * 52 + 32) = 0x3c808080;
                    *(int *)((char *)face + packetSet * 52 + 44) = 0x3c808080;
                    *(int *)((char *)face + packetSet * 52 + 56) = 0x3c808080;
                } else {
                    *(int *)((char *)face + packetSet * 52 + 20) = 0x3c202020;
                    *(int *)((char *)face + packetSet * 52 + 32) = 0x3c202020;
                    *(int *)((char *)face + packetSet * 52 + 44) = 0x3c202020;
                    *(int *)((char *)face + packetSet * 52 + 56) = 0x3c202020;
                }
            }
        }
    }
    for (ring = 0; ring < 17; ring++) {
        thisRadius = ring < 16 ? ring * 6 * 48 : 0x11d0;
        for (column = 0; column < 32; column++) {
            angle = (column << 12) / 32;
            *(s16 *)((char *)knightsCraterMesh + ring * 256 + column * 8) = thisRadius * PsxSin(angle) >> 12;
            *(s16 *)((char *)knightsCraterMesh + ring * 256 + column * 8 + 2) = 0;
            *(s16 *)((char *)knightsCraterMesh + ring * 256 + column * 8 + 4) = -thisRadius * PsxCos(angle) >> 12;
        }
        *(int *)((char *)knightsCraterMesh + ring * 4 + 0x10100) = 0x3c808080;
    }
}

/* WHAT IT DOES: Sets the depth and the colours of the crater.
 * HOW: The middle is deepest; the way up to the edge is bent by a sine put on three times. The
 *      brightness goes from the first value to the second with the ring and with the depth, of
 *      which 2500 counts as full. The last ring of points is not changed.
 * Entry: the depth of the middle, the brightness in the middle and at the edge.
 * Exit: nothing; points and colours are set. */
/* @implements 0x0047993A ff7 SetKnightsCrater */
void SetKnightsCrater(int depth, int innerBrightness, int outerBrightness)
{
    int share;
    int column;
    int ring;
    int theDepthShare;
    int brightnessNow;

    theDepthShare = (depth << 12) / 0x9c4;
    for (ring = 0; ring < 16; ring++) {
        share = (ring << 12) / 15;
        share = EaseKnightsShare(share, -0x3ff);
        for (column = 0; column < 32; column++) {
            *(s16 *)((char *)knightsCraterMesh + ring * 256 + column * 8 + 2) = depth * (0x1000 - share) >> 12;
        }
        brightnessNow = innerBrightness + ((outerBrightness - innerBrightness) * (theDepthShare * share >> 12) >> 12);
        *(int *)((char *)knightsCraterMesh + ring * 4 + 0x10100) = brightnessNow | 0x3c000000 | brightnessNow * 256 | brightnessNow << 16;
    }
}

/* WHAT IT DOES: Draws the turning tube of light around the targets.
 * HOW: Grows upwards for 30 frames, then stays for 28 and gets dark in the last ten. In the
 *      second part it is drawn three times with the texture upside down every other time. A
 *      shift that goes down 500 a frame and is 8000 less for each piece is handed to the
 *      drawing routine, where nothing reads it. The place in the depth table handed over there
 *      is a value that was never set.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00479A22 ff7 RunKnightsTube */
void RunKnightsTube(void)
{
    int mirrored;
    int spare[2];
    int share;
    int ownI;
    int orderingTable;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knightsTubeWorkReady & 1)) {
        knightsTubeWorkReady |= 1;
        knightsTubeWork = (EffectScratchVector *)GetScratchpad(0);
    }
    knightsTubeModel = 0;
    PsxSetFarColour(0, 0, 0);
    time = taskNow->frame;
    if (time < 30) {
        knightsTubeWork->z = 0;
        knightsTubeWork->x = 0;
        knightsTubeWork->y = taskNow->frame * 32;
        PsxRotMatrixYXZ(knightsTubeWork, (PsxMatrix *)((int)knightsTubeWork + 38));
        knightsTubeWork->lastValueC = 0;
        knightsTubeWork->lastValueB = 0;
        knightsTubeWork->lastValueA = 0;
        PsxCompMatrix((PsxMatrix *)knightsViewMatrix, (char *)((int)knightsTubeWork + 38), (PsxMatrixNode *)((int)knightsTubeWork + 38));
        share = (time << 12) / 30;
        knightsTubeHeight = share << 13 >> 12;
        PsxCompMatrix((PsxMatrix *)((int)knightsTubeWork + 38), knightsTubeMatrix, (PsxMatrixNode *)((int)knightsTubeWork + 8));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)knightsTubeWork + 8));
        PsxSetTransMatrix((PsxMatrixNode *)((int)knightsTubeWork + 8));
        knightsTubeFade = 0;
        knightsTubeModel = GetDrawingOfSet(15, knightsDrawings);
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knightsTubeModel, battleOrderingTable + 112, 12, battlePacketPointer);
    } else {
        time -= 30;
        if (time < 28) {
            knightsTubeWork->z = 0;
            knightsTubeWork->x = 0;
            knightsTubeWork->y = taskNow->frame * 32;
            PsxRotMatrixYXZ(knightsTubeWork, (PsxMatrix *)((int)knightsTubeWork + 38));
            knightsTubeWork->lastValueC = 0;
            knightsTubeWork->lastValueB = 0;
            knightsTubeWork->lastValueA = 0;
            PsxCompMatrix((PsxMatrix *)knightsViewMatrix, (char *)((int)knightsTubeWork + 38), (PsxMatrixNode *)((int)knightsTubeWork + 38));
            if (time < 18) {
            } else {
                time -= 18;
                share = (time << 12) / 10;
                knightsTubeFade = share;
                PsxSetFarColour(0, 0, 0);
            }
            knightsTubeShift = (float)(0x3e80 - taskNow->frame * 500 % 0x3e80);
            if (knightsTubeShift < 8000.0f) {
                mirrored = 0;
            } else {
                knightsTubeShift -= 8000.0f;
                mirrored = 1;
            }
            knightsTubeHeight = 0x1000;
            PsxCompMatrix((PsxMatrix *)((int)knightsTubeWork + 38), knightsTubeMatrix, (PsxMatrixNode *)((int)knightsTubeWork + 8));
            PsxSetRotMatrix((PsxTurnMatrix *)((int)knightsTubeWork + 8));
            PsxSetTransMatrix((PsxMatrixNode *)((int)knightsTubeWork + 8));
            for (ownI = 0; ownI < 3; ownI++) {
                knightsTubeModel = GetDrawingOfSet(15, knightsDrawings);
                SetNextModelVector(0, *(int *)&knightsTubeShift, 0);
                if (mirrored) {
                    SetNextModelTextureMirror(2, 0x3f7b0000);
                } else {
                    SetNextModelTextureMirror(1, 0);
                }
                battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knightsTubeModel, orderingTable, 0, battlePacketPointer);
                knightsTubeShift -= 8000.0f;
                mirrored ^= 1;
            }
        } else {
            taskNow->state = 0xffff;
            return;
        }
    }
    if (!battlePaused) {
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Lets small bits of ground fly up out of the crater.
 * HOW: Starts seven a frame for ten frames, then fewer and fewer for 30. Each gets a random
 *      place, mostly near the edge, on the height of the crater there, and flies up and slowly
 *      outwards. The texture place is worked out from the place of this task instead of the
 *      bit's, so all bits show the same spot. The angle covers only half a turn. The sum of the
 *      counts is kept and not used.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x00479E1A ff7 StartKnightsGroundBits */
void StartKnightsGroundBits(void)
{
    int myRiseRandom;
    DriftingEffectTask *bit;
    int budget;
    int theShare;
    EffectTask *task;
    int range;
    int phaseFrame;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
        budget = 0x700;
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 30) {
            theShare = (phaseFrame << 12) / 30;
            budget = (0x1000 - theShare) * 0x700 >> 12;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    knightsBitCount += budget;
    while (budget >= 256) {
        bit = (DriftingEffectTask *)&effectTasks[StartEffectTask((int)RunKnightsGroundBit)];
        bit->state = (rand() & 1) + 1;
        angle = rand() & 0x7ff;
        range = rand() & 0xfff;
        range = (EaseKnightsShare(range, 511) * 0x800 >> 12) + 0x800;
        range = range * 0x1200 >> 12;
        bit->x = PsxSin(angle) * range >> 12;
        bit->y = GetKnightsCraterDepth(range);
        bit->z = PsxCos(angle) * range >> 12;
        bit->stepX = bit->x * 64 >> 12;
        if (0) {
            myRiseRandom = 300;
        } else {
            myRiseRandom = rand() % 100 + 200;
        }
        bit->stepY = -myRiseRandom;
        bit->stepZ = bit->z * 64 >> 12;
        bit->textureColumn = (task->x + 0x1200) * 189 / 0x2400;
        bit->textureRow = (task->z + 0x1200) * 189 / 0x2400;
        budget -= 256;
    }
    task->frame++;
}

/* WHAT IT DOES: Gives the depth of the crater at a distance from its middle.
 * HOW: Finds the two rings of points beside the distance and takes the value between them.
 * Entry: the distance in units of the scene.
 * Exit: the depth, 0 outside the crater. */
/* @implements 0x0047A036 ff7 GetKnightsCraterDepth */
int GetKnightsCraterDepth(int distance)
{
    int outerDepth;
    int innerDepth;
    int curBetweenShare;

    distance /= 48;
    if (distance / 6 < 16) {
        innerDepth = *(s16 *)((char *)knightsCraterMesh + (distance / 6) * 256 + 2);
        outerDepth = *(s16 *)((char *)knightsCraterMesh + (distance / 6 + 1) * 256 + 2);
        curBetweenShare = (distance % 6 << 12) / 6;
        return innerDepth + ((outerDepth - innerDepth) * curBetweenShare >> 12);
    }
    return 0;
}

/* WHAT IT DOES: Draws and moves one small bit of ground.
 * HOW: A square of one or two pixels with a piece of the picture of the ground. Stands in full
 *      colour for five frames and gets dark in five. All its speeds lose three sixteenths a
 *      frame. The depth of the projected place is set for the corners by hand.
 * Entry: none; reads the running effect task. Its state is the size in pixels.
 * Exit: nothing. */
/* @implements 0x0047A0CA ff7 RunKnightsGroundBit */
void RunKnightsGroundBit(void)
{
    float oneDepth;
    float inverseWHere;
    KnightsGroundBitPacket *packet;
    int myShare;
    int grey;
    DriftingEffectTask *task;
    int phaseFrame;
    int size;

    task = (DriftingEffectTask *)&effectTasks[currentEffectTask];
    if (!(knightsBitWorkReady & 1)) {
        knightsBitWorkReady |= 1;
        knightsBitWork = (EffectScratchWork *)GetScratchpad(0);
    }
    packet = (KnightsGroundBitPacket *)GetPrimitiveBuffer();
    phaseFrame = task->frame;
    if (phaseFrame < 5) {
        packet->colour0 = 0x2c808080;
        packet->colour1 = 0x808080;
        packet->colour2 = 0x808080;
        packet->colour3 = 0x808080;
    } else {
        phaseFrame -= 5;
        if (phaseFrame < 5) {
            myShare = (phaseFrame << 12) / 5;
            grey = (0x1000 - myShare) * 128 >> 12;
            packet->colour0 = grey | 0x2c000000 | grey * 256 | grey << 16;
            packet->colour1 = grey | grey * 256 | grey << 16;
            packet->colour2 = grey | grey * 256 | grey << 16;
            packet->colour3 = grey | grey * 256 | grey << 16;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)knightsViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)knightsViewMatrix);
    knightsBitWork->x = PsxRotTransPersKeepDepth((EffectScratchVector *)((int)task + 4), (ScratchCorners *)((int)packet + 8), (EffectScratchWork *)((int)knightsBitWork + 4), (int *)((int)knightsBitWork + 8));
    if (!(knightsBitWork->z & 0x60000)) {
        size = task->state;
        packet->tag = 0x9000000;
        packet->x2 = packet->x0;
        packet->x3 = packet->x2 + size;
        packet->x1 = packet->x3;
        packet->y1 = packet->y0;
        packet->y3 = packet->y1 + size;
        packet->y2 = packet->y3;
        packet->u2 = task->textureColumn;
        packet->u0 = packet->u2;
        packet->u3 = packet->u0 + size;
        packet->u1 = packet->u3;
        packet->v1 = task->textureRow;
        packet->v0 = packet->v1;
        packet->v3 = packet->v0 + size;
        packet->v2 = packet->v3;
        packet->texturePage = 301;
        *(u8 *)((char *)packet + 7) = 60;
        oneDepth = PsxGetLastDepth();
        inverseWHere = PsxGetLastInverseW();
        SetPrimitiveCornerDepths(*(int *)&oneDepth, *(int *)&inverseWHere, *(int *)&oneDepth, *(int *)&inverseWHere, *(int *)&oneDepth, *(int *)&inverseWHere, *(int *)&oneDepth, *(int *)&inverseWHere);
        SetPrimitiveSprite(15, 4, (int)GetEffectTexture(knightsGroundPicture));
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    if (!battlePaused) {
        task->frame++;
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepX = task->stepX * 0xd00 >> 12;
        task->stepY = task->stepY * 0xd00 >> 12;
        task->stepZ = task->stepZ * 0xd00 >> 12;
    }
}

/* WHAT IT DOES: Starts the task that moves one target of the summon.
 * HOW: Gives it a random angle, where its swaying begins, and remembers the address of the task
 *      for a double that follows it.
 * Entry: the number of the target.
 * Exit: nothing; a task is started. */
/* @implements 0x0047A452 ff7 StartKnightsTargetTask */
void StartKnightsTargetTask(int target)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)MoveKnightsTarget)];
    task->state = target;
    task->stepX = rand() & 0xfff;
    knightsTargetTasks[target] = (int)task;
}

/* WHAT IT DOES: Moves one target through the whole summon and puts it back at the end.
 * HOW: For 39 frames it sinks with the crater. Its distance from the middle is divided by 48
 *      here and once more in the routine for the depth, so nearly every target gets the depth
 *      of the middle. As its own shadow is switched off, a shadow is drawn on the crater. Then
 *      it falls faster and faster for 30 frames, down to 25000 at the most. For 955 frames it
 *      floats with its middle at the height 0, swaying by 50; a double sways with the one it
 *      stands on. Then it is hidden for 75 frames, and at last it gets back its place and its
 *      display flags 4 and 0x10.
 * Entry: none; reads the running effect task, whose state is the number of the target at first.
 * Exit: nothing; the state of the actor is changed. */
/* @implements 0x0047A49D ff7 MoveKnightsTarget */
void MoveKnightsTarget(void)
{
    int ownPartMatrix[8];
    int floatHeight;
    ActorState *actor;
    int unusedHeld[2];
    int distanceZ;
    int curUnused;
    int distanceX;
    int swayAngleValue;
    MovingEffectTask *task;
    int range;
    int phaseFrame;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    actor = &battleActorStates[task->state];
    if (!(knightsTargetWorkReady & 1)) {
        knightsTargetWorkReady |= 1;
        knightsTargetWork = (EffectScratchVector *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        knightsTargetShadowModel = 0;
        if (battleResources) {
            knightsTargetShadowModel = *(int *)((char *)battleResources + 8);
        }
        if (!task->frame) {
            *(Block8 *)((char *)task + 4) = *(Block8 *)((char *)actor + 358);
            task->target = actor->displayFlags;
            actor->displayFlags |= 0x10;
            GetActorBoneMatrix(task->state, actor->centerPart, (PsxTurnMatrix *)ownPartMatrix);
            ViewMatrixToWorldPos((PsxTurnMatrix *)ownPartMatrix, (PointWork *)knightsTargetWork);
            task->stepZ = task->y - knightsTargetWork->y;
        }
        if (!(knightsDoubleMask & 1 << task->state)) {
            swayAngleValue = task->stepX;
            floatHeight = task->stepZ;
        } else {
            swayAngleValue = *(s16 *)((char *)knightsTargetTasks[knightsDoubleOf[task->state]] + 12);
            floatHeight = *(s16 *)((char *)knightsTargetTasks[knightsDoubleOf[task->state]] + 16);
        }
        phaseFrame = task->frame;
        if (phaseFrame < 39) {
            distanceX = actor->x - *(int *)&knightsSceneX;
            distanceZ = actor->z - knightsSceneZ;
            range = PsxSquareRoot0(distanceX * distanceX + distanceZ * distanceZ) / 48;
            actor->y = task->y + GetKnightsCraterDepth(range);
            if (!(task->target & 0x10)) {
                knightsTargetWork->z = 0;
                knightsTargetWork->y = 0;
                knightsTargetWork->x = 0;
                PsxRotMatrixYXZ(knightsTargetWork, (PsxMatrix *)((int)knightsTargetWork + 24));
                if (actor->shadowOffsetZ == -1) {
                    knightsTargetWork->farMatrixY = -task->y;
                    knightsTargetWork->farMatrixX = knightsTargetWork->farMatrixY;
                    knightsTargetWork->farMatrixZ = 0;
                } else {
                    knightsTargetWork->farMatrixX = actor->firstPartX;
                    knightsTargetWork->farMatrixY = -task->y;
                    knightsTargetWork->farMatrixZ = actor->firstPartZ + actor->shadowOffsetZ;
                }
                knightsTargetWork->scaleX = actor->shadowScaleX;
                knightsTargetWork->scaleY = 0;
                knightsTargetWork->scaleZ = actor->shadowScaleZ;
                PsxScaleMatrix((PsxMatrix *)((int)knightsTargetWork + 24), (ScaleWork *)((int)knightsTargetWork + 8));
                PsxCompMatrix((PsxMatrix *)((int)actor + 320), (char *)((int)knightsTargetWork + 24), (PsxMatrixNode *)((int)knightsTargetWork + 24));
                PsxSetRotMatrix((PsxTurnMatrix *)((int)knightsTargetWork + 24));
                PsxSetTransMatrix((PsxMatrixNode *)((int)knightsTargetWork + 24));
                battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knightsTargetShadowModel, battleOrderingTable + 0x406c, 0, battlePacketPointer);
            }
        } else {
            phaseFrame -= 39;
            if (phaseFrame < 30) {
                if (!phaseFrame) {
                    task->stepY = 0;
                }
                actor->y += task->stepY;
                if (actor->y > 0x61a8) {
                    actor->y = 0x61a8;
                }
                task->stepY += 50;
            } else {
                phaseFrame -= 30;
                if (phaseFrame < 955) {
                    actor->y = floatHeight + (PsxSin(swayAngleValue + phaseFrame * 128) * 50 >> 12);
                } else {
                    phaseFrame -= 955;
                    if (phaseFrame < 75) {
                        if (!phaseFrame) {
                            actor->y = floatHeight;
                            actor->displayFlags |= 4;
                        }
                    } else {
                        *(Block8 *)((char *)actor + 358) = *(Block8 *)((char *)task + 4);
                        actor->displayFlags = actor->displayFlags & ~0x14 | task->target & 0x14;
                        task->state = 0xffff;
                        return;
                    }
                }
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Brings one of the thirteen knights into the scene.
 * HOW: Starts its routine, clears its record and fills in its number, the part that holds the
 *      weapon and a colour from two tables. Each knight moves as seen from a view of its own:
 *      its eye and the point it looks at come from a table, are turned with the scene and make
 *      the matrix that stands 92 bytes into the record.
 * Entry: the record to use, the routine of the knight and its number from 1.
 * Exit: nothing; a task is started. */
/* @implements 0x0047A957 ff7 StartKnight */
void StartKnight(PointWork *knight, int routine, int number)
{
    EffectScratchVector *lookPointAt;
    s16 lookPlace[2];
    s16 lookPlaceZHere;
    EffectTask *knightTask;
    s16 eyePlace[2];
    s16 secondZ;
    int viewMatrix[8];
    int myIndex;
    EffectScratchVector *eyePoint;

    knightTask = &effectTasks[StartEffectTask(routine)];
    KnightsUnusedHook();
    KnightStartHook(0, (int)knight);
    knight->animationFrame = 0;
    knight->knightNumber = number - 1;
    myIndex = number - 1;
    knight->clearedValue = 0;
    knight->originZ = 0;
    knight->originY = 0;
    knight->originX = 0;
    knight->facingMode = 0;
    knight->turnZ = 0;
    knight->turnY = 0;
    knight->turnX = 0;
    knight->size = 0x1000;
    knight->weaponPart = knightWeaponParts[myIndex];
    knight->lightShare = 0;
    knight->tableColour = knightTableColours[myIndex];
    knight->x = 0;
    knightTask->valueC = (int)knight;
    lookPointAt = (EffectScratchVector *)((int)knightLookPoints + myIndex * 2 * 8);
    PsxApplyMatrixSV((PsxMatrix *)&knightsSceneMatrix, lookPointAt, (PointWork *)lookPlace);
    lookPlace[0] += knightsSceneX;
    lookPlace[1] += knightsSceneY;
    lookPlaceZHere += knightsSceneZ;
    eyePoint = (EffectScratchVector *)((int)knightEyePoints + myIndex * 2 * 8);
    PsxApplyMatrixSV((PsxMatrix *)&knightsSceneMatrix, eyePoint, (PointWork *)eyePlace);
    eyePlace[0] += knightsSceneX;
    eyePlace[1] += knightsSceneY;
    secondZ += knightsSceneZ;
    BuildCameraMatrix((PsxTurnMatrix *)viewMatrix, (EffectScratchVector *)eyePlace, (PointWork *)lookPlace, (ScaleWork *)cameraUpDirection);
    PsxCompMatrix((PsxMatrix *)viewMatrix, (char *)&knightsSceneMatrix, (PsxMatrixNode *)((int)knight + 92));
    myIndex++;
}

/* WHAT IT DOES: Does nothing; it is called when a knight is brought into the scene.
 * HOW: Empty. Its two values are not used.
 * Entry: 0 and the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047AB1B ff7 KnightStartHook */
void KnightStartHook(int mode, int knight)
{
}

/* WHAT IT DOES: Leads the first knight: it comes, strikes and goes.
 * HOW: Appears out of the light in 30 frames, turning upright, growing and coming nearer on a
 *      bow. Stays for 26 with its blow at frame 50, which shows sparks, the hit, a dark moment
 *      and the damage. Then it goes on along the bow for 30, shrinking and turning into light.
 *      It always faces along its way.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047AB20 ff7 RunKnight1 */
void RunKnight1(void)
{
    PointWork *thisKnight;
    int bentShare;
    int share;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight1WorkReady & 1)) {
        knight1WorkReady |= 1;
        knight1Work = (EffectScratchVector *)GetScratchpad(0);
    }
    thisKnight = (PointWork *)taskNow->valueC;
    if (taskNow->frame) {
        DrawKnight(thisKnight);
    } else {
        StartKnightTrail(thisKnight, 86, (int)knight1Trail);
    }
    if (!battlePaused) {
        if (taskNow->frame == 50) {
            StartKnightSparks(thisKnight);
            StartEffectTask((int)StartKnight1Hit);
            StartEffectTask((int)FlashKnightHit);
            ShowKnightDamage();
        }
        time = taskNow->frame;
        if (time < 30) {
            if (!time) {
                thisKnight->facingMode = 1;
                thisKnight->originX = 0;
                thisKnight->originY = 0xfe0c;
                thisKnight->originZ = 0x2710;
            }
            share = (time << 12) / 30;
            bentShare = EaseKnightsShare(share, -976);
            knight1Radius = (0 * time >> 12) + 0xbb8;
            knight1Angle = bentShare * 0x800 >> 12;
            thisKnight->size = bentShare << 12 >> 12;
            thisKnight->lightShare = 0x1000 - bentShare;
            knight1Work->scaleY = 0x1000;
            thisKnight->turnZ = (bentShare * -0x400 >> 12) + 0x400;
            thisKnight->turnX = thisKnight->turnZ;
        } else {
            time -= 30;
            if (time < 26) {
                if (!time) {
                    thisKnight->size = 0x1000;
                    thisKnight->lightShare = 0;
                    thisKnight->turnZ = 0;
                    thisKnight->turnX = 0;
                }
                knight1Angle = 0x800;
                knight1Radius = 0xbb8;
                knight1Work->scaleY = 0x1000;
            } else {
                time -= 26;
                if (time < 30) {
                    if (!time) {
                        thisKnight->facingMode = 2;
                        thisKnight->originX = 0 - thisKnight->placeX;
                        thisKnight->originY = -500 - thisKnight->placeY;
                        thisKnight->originZ = 0x2710 - thisKnight->placeZ;
                    }
                    share = (time << 12) / 30;
                    bentShare = EaseKnightsShare(share, -480);
                    knight1Angle = (bentShare * 0x800 >> 12) + 0x800;
                    knight1Radius = (bentShare * 0x1b58 >> 12) + 0xbb8;
                    thisKnight->size = (bentShare * -0x1000 >> 12) + 0x1000;
                    thisKnight->lightShare = bentShare;
                    knight1Work->scaleY = 0x400;
                } else {
                    taskNow->state = 0xffff;
                    return;
                }
            }
        }
        knight1Work->x = 0xfd00;
        knight1Work->y = 0xfd80;
        knight1Work->z = 0xff00;
        PsxRotMatrixYXZ(knight1Work, (PsxMatrix *)((int)knight1Work + 24));
        knight1Work->scaleZ = 0x1000;
        knight1Work->scaleX = 0x1000;
        PsxScaleMatrix((PsxMatrix *)((int)knight1Work + 24), (ScaleWork *)((int)knight1Work + 8));
        knight1Work->x = PsxCos(knight1Angle) * knight1Radius >> 12;
        knight1Work->y = PsxSin(knight1Angle) * knight1Radius >> 12;
        knight1Work->z = 0;
        PsxApplyMatrixSV((PsxMatrix *)((int)knight1Work + 24), knight1Work, (PointWork *)((int)thisKnight + 42));
        thisKnight->placeX = thisKnight->placeX;
        thisKnight->placeY += 0xfe0c;
        thisKnight->placeZ += 0x2710;
        AdvanceKnight(thisKnight);
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Starts the trail that a knight's weapon draws in the air.
 * HOW: Puts the record of the knight, the length in frames and the settings of the trail in the
 *      task.
 * Entry: the record of the knight, the number of frames, and the settings: two points on the
 *        weapon and a colour.
 * Exit: nothing; a task is started. */
/* @implements 0x0047AF3A ff7 StartKnightTrail */
void StartKnightTrail(PointWork *knight, s16 frameCount, int settings)
{
    TargetSequenceTask *task;

    task = (TargetSequenceTask *)&effectTasks[StartEffectTask((int)RunKnightTrail)];
    task->texture = (DrawingList *)knight;
    task->size = frameCount;
    task->picture = settings;
}

/* WHAT IT DOES: Draws the trail of a knight's weapon for one frame.
 * HOW: Works out where the two points of the weapon are now and joins them to where they were a
 *      frame ago by eight strips. The corners between are not on straight lines: the place of
 *      the hand is worked out from the two lengths, and each corner is brought back to its
 *      right distance from it, which makes the trail round. The colour goes to black towards
 *      the older end, and is added to the picture. For a knight with bit 1 of its flags the
 *      places are kept as the camera sees them. Nothing is drawn on the first two frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0047AF7A ff7 RunKnightTrail */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void RunKnightTrail(void)
{
    int firstPartMatrix[8];
    int viewPartMatrix[8];
    PsxShadedQuad *packetNow;
    int stepShare;
    KnightTrailOwner *record;
    int theStep;
    int secondLength;
    int nearLength;
    KnightTrailTask *trail;
    int farWeight;
    int theLastShare;
    int oneNearWeight;
    KnightTrailSettings *settings;

    trail = (KnightTrailTask *)&effectTasks[currentEffectTask];
    if (!(knightTrailWorkReady & 1)) {
        knightTrailWorkReady |= 1;
        knightTrailWork = (KnightTrailWork *)GetScratchpad(0);
    }
    record = trail->knight;
    settings = trail->settings;
    if (record->flags & 1) {
        GetActorBoneMatrix(3, record->weaponPart, (PsxTurnMatrix *)viewPartMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)viewPartMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)viewPartMatrix);
    } else {
        GetActorBoneMatrix(3, record->weaponPart, (PsxTurnMatrix *)firstPartMatrix);
        MakeMatrixRelative((PsxTurnMatrix *)knightsViewMatrix, (PsxTurnMatrix *)firstPartMatrix, (PsxTurnMatrix *)((int)knightTrailWork + 100));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)knightTrailWork + 100));
        PsxSetTransMatrix((PsxMatrixNode *)((int)knightTrailWork + 100));
    }
    PsxRotTrans((EffectScratchVector *)settings, (EffectScratchWork *)((int)knightTrailWork + 68), (int *)((int)knightTrailWork + 8));
    knightTrailWork->firstX = knightTrailWork->directionX;
    knightTrailWork->firstY = knightTrailWork->directionY;
    knightTrailWork->firstZ = knightTrailWork->directionZ;
    PsxRotTrans((EffectScratchVector *)((int)settings + 8), (EffectScratchWork *)((int)knightTrailWork + 68), (int *)((int)knightTrailWork + 8));
    knightTrailWork->secondX = knightTrailWork->directionX;
    knightTrailWork->secondY = knightTrailWork->directionY;
    knightTrailWork->secondZ = knightTrailWork->directionZ;
    nearLength = abs(settings->firstZ) * record->size >> 12;
    secondLength = abs(settings->secondZ) * record->size >> 12;
    if (nearLength + secondLength) {
        oneNearWeight = abs((nearLength << 12) / (nearLength + secondLength));
        farWeight = abs((secondLength << 12) / (nearLength + secondLength));
    } else {
        farWeight = 0;
        oneNearWeight = farWeight;
    }
    *(Block8 *)((char *)knightTrailWork + 52) = *(Block8 *)((char *)trail + 4);
    *(Block8 *)((char *)knightTrailWork + 60) = *(Block8 *)((char *)trail + 12);
    theLastShare = 0;
    PsxSetFarColour(0, 0, 0);
    if (trail->frame > 1) {
        if (record->flags & 1) {
            PsxSetRotMatrix((PsxTurnMatrix *)knightsTrailViewMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)knightsTrailViewMatrix);
        } else {
            PsxSetRotMatrix((PsxTurnMatrix *)knightsViewMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)knightsViewMatrix);
        }
        UpdateGteMatrices();
        packetNow = GetPrimitiveBuffer();
        for (theStep = 1; theStep <= 8; theStep++) {
            stepShare = (theStep << 12) / 8;
            knightTrailWork->stripFirstX = trail->lastFirstX + ((knightTrailWork->firstX - trail->lastFirstX) * stepShare >> 12);
            knightTrailWork->stripFirstY = trail->lastFirstY + ((knightTrailWork->firstY - trail->lastFirstY) * stepShare >> 12);
            knightTrailWork->stripFirstZ = trail->lastFirstZ + ((knightTrailWork->firstZ - trail->lastFirstZ) * stepShare >> 12);
            knightTrailWork->stripSecondX = trail->lastSecondX + ((knightTrailWork->secondX - trail->lastSecondX) * stepShare >> 12);
            knightTrailWork->stripSecondY = trail->lastSecondY + ((knightTrailWork->secondY - trail->lastSecondY) * stepShare >> 12);
            knightTrailWork->stripSecondZ = trail->lastSecondZ + ((knightTrailWork->secondZ - trail->lastSecondZ) * stepShare >> 12);
            knightTrailWork->handX = knightTrailWork->stripFirstX * farWeight + knightTrailWork->stripSecondX * oneNearWeight >> 12;
            knightTrailWork->handY = knightTrailWork->stripFirstY * farWeight + knightTrailWork->stripSecondY * oneNearWeight >> 12;
            knightTrailWork->handZ = knightTrailWork->stripFirstZ * farWeight + knightTrailWork->stripSecondZ * oneNearWeight >> 12;
            knightTrailWork->directionX = knightTrailWork->stripFirstX - knightTrailWork->handX;
            knightTrailWork->directionY = knightTrailWork->stripFirstY - knightTrailWork->handY;
            knightTrailWork->directionZ = knightTrailWork->stripFirstZ - knightTrailWork->handZ;
            PsxVectorNormal((EffectScratchWork *)((int)knightTrailWork + 68), (EffectScratchWork *)((int)knightTrailWork + 68));
            knightTrailWork->stripFirstX = knightTrailWork->handX + (knightTrailWork->directionX * nearLength >> 12);
            knightTrailWork->stripFirstY = knightTrailWork->handY + (knightTrailWork->directionY * nearLength >> 12);
            knightTrailWork->stripFirstZ = knightTrailWork->handZ + (knightTrailWork->directionZ * nearLength >> 12);
            knightTrailWork->directionX = knightTrailWork->stripSecondX - knightTrailWork->handX;
            knightTrailWork->directionY = knightTrailWork->stripSecondY - knightTrailWork->handY;
            knightTrailWork->directionZ = knightTrailWork->stripSecondZ - knightTrailWork->handZ;
            PsxVectorNormal((EffectScratchWork *)((int)knightTrailWork + 68), (EffectScratchWork *)((int)knightTrailWork + 68));
            knightTrailWork->stripSecondX = knightTrailWork->handX + (knightTrailWork->directionX * secondLength >> 12);
            knightTrailWork->stripSecondY = knightTrailWork->handY + (knightTrailWork->directionY * secondLength >> 12);
            knightTrailWork->stripSecondZ = knightTrailWork->handZ + (knightTrailWork->directionZ * secondLength >> 12);
            knightTrailWork->averageDepth = (int)PsxRotAverage4((QuadCorners *)((int)knightTrailWork + 52), (SmokeEffectTask *)((int)knightTrailWork + 60), (TrailEdge *)((int)knightTrailWork + 28), (SmokeEffectTask *)((int)knightTrailWork + 36), (int)knightTrailWork + 4, (int *)((int)knightTrailWork + 8));
            if (!(knightTrailWork->projectionFlags & 0x60000)) {
                packetNow->tag = 0x8000000;
                PsxDpqColour((ColourBytes *)((int)settings + 16), 0x1000 - theLastShare, (ColourBytes *)((int)knightTrailWork + 130));
                packetNow->colour1 = knightTrailWork->fadedColour & 0xffffff | 0x3a000000;
                packetNow->colour0 = packetNow->colour1;
                PsxDpqColour((ColourBytes *)((int)settings + 16), 0x1000 - stepShare, (ColourBytes *)((int)knightTrailWork + 130));
                packetNow->colour3 = knightTrailWork->fadedColour;
                packetNow->colour2 = packetNow->colour3;
                DrawPsxPrimitive((PsxPacket *)packetNow);
            }
            *(Block8 *)((char *)knightTrailWork + 52) = *(Block8 *)((char *)knightTrailWork + 28);
            *(Block8 *)((char *)knightTrailWork + 60) = *(Block8 *)((char *)knightTrailWork + 36);
            theLastShare = stepShare;
        }
        battlePacketPointer = (PsxTexturedPacket *)packetNow;
    }
    if (!battlePaused) {
        trail->frame++;
        if (trail->frame >= trail->frameCount - 1) {
            trail->state = 0xffff;
        }
        *(Block8 *)((char *)trail + 4) = *(Block8 *)((char *)knightTrailWork + 12);
        *(Block8 *)((char *)trail + 12) = *(Block8 *)((char *)knightTrailWork + 20);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws a knight at its place.
 * HOW: The way it faces comes from its mode: along the line from its second point, a fixed
 *      direction, or three angles; its own turn is put on top. The place is taken from the
 *      knight's own view into the scene, where it is kept for the camera, and then into the
 *      camera's view; a knight with bit 1 of its flags stays in the camera's view as it is. The
 *      size and the turn, in degrees, go into the model. A knight that is turning into light
 *      leaves two sparkles a frame within 200 of its place.
 * Entry: the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047B75D ff7 DrawKnight */
void DrawKnight(PointWork *knight)
{
    KnightPlacement *placement;
    int drawMatrix[16];
    int model;
    MovingEffectTask *ownNewSparkle;
    int theI;

    if (!(knightDrawWorkReady & 1)) {
        knightDrawWorkReady |= 1;
        knightDrawWork = (PsxMatrix *)GetScratchpad(0);
    }
    switch (knight->facingMode) {
    case 1:
        knightDrawWork->m00 = knight->placeX - knight->originX;
        knightDrawWork->m01 = knight->placeY - knight->originY;
        knightDrawWork->m02 = knight->placeZ - knight->originZ;
        BuildDirectionMatrix(knightDrawWork, (PsxMatrix *)((int)knightDrawWork + 24));
        break;
    case 2:
        knightDrawWork->m00 = -knight->originX;
        knightDrawWork->m01 = -knight->originY;
        knightDrawWork->m02 = -knight->originZ;
        BuildDirectionMatrix(knightDrawWork, (PsxMatrix *)((int)knightDrawWork + 24));
        break;
    default:
        PsxRotMatrixYXZ((EffectScratchVector *)((int)knight + 34), (PsxMatrix *)((int)knightDrawWork + 24));
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)knight + 64), (PsxMatrix *)((int)knightDrawWork + 54));
    PsxMulMatrix((PsxTurnMatrix *)((int)knightDrawWork + 24), (PsxMatrix *)((int)knightDrawWork + 54));
    knightDrawWork->secondTransX = knight->placeX;
    knightDrawWork->secondTransY = knight->placeY;
    knightDrawWork->secondTransZ = knight->placeZ;
    if (!(knight->x & 1)) {
        MakeMatrixRelative((PsxTurnMatrix *)((int)knight + 92), (PsxTurnMatrix *)((int)knightDrawWork + 24), (PsxTurnMatrix *)((int)knightDrawWork + 54));
        knight->keptX = knightDrawWork->thirdTransX;
        knight->keptY = knightDrawWork->thirdTransY;
        knight->keptZ = knightDrawWork->thirdTransZ;
        PsxCompMatrix((PsxMatrix *)knightsViewMatrix, (char *)((int)knightDrawWork + 54), (PsxMatrixNode *)((int)knightDrawWork + 24));
    }
    PsxSetFarColour(255, 255, 255);
    model = knightModels[knight->knightNumber];
    if (model) {
        placement = (KnightPlacement *)(model + 32);
        placement->scaleX = (float)knight->size / 4096.0f;
        placement->scaleY = (float)knight->size / 4096.0f;
        placement->scaleZ = (float)knight->size / 4096.0f;
        placement->turnX = (float)knight->turnX * 0.087890625f;
        placement->turnY = (float)knight->turnY * 0.087890625f;
        placement->turnZ = (float)knight->turnZ * 0.087890625f;
        placement->x = 0;
        placement->y = 0;
        placement->z = 0;
        PsxMatrixToTransposedFloat((PsxTurnMatrix *)((int)knightDrawWork + 24), (Matrix4 *)drawMatrix);
        DrawEffectCreature(knight->lightShare, (int)drawMatrix, knight->animationFrame, knightModels[knight->knightNumber]);
    }
    if (!battlePaused && knight->lightShare) {
        MakeMatrixRelative((PsxTurnMatrix *)knightsViewMatrix, (PsxTurnMatrix *)((int)knightDrawWork + 24), (PsxTurnMatrix *)((int)knightDrawWork + 24));
        for (theI = 0; theI < 2; theI++) {
            ownNewSparkle = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKnightSparkle)];
            ownNewSparkle->x = knightDrawWork->secondTransX + rand() % 400 + (-200);
            ownNewSparkle->y = knightDrawWork->secondTransY + rand() % 400 + (-200);
            ownNewSparkle->z = knightDrawWork->secondTransZ + rand() % 400 + (-200);
            ownNewSparkle->stepY = 0;
            ownNewSparkle->stepX = 0;
            ownNewSparkle->stepZ = rand();
        }
    }
}

/* WHAT IT DOES: Draws one sparkle of a knight that turns into light.
 * HOW: A bent line of three points that faces the camera, white at one point and black at the
 *      other two. Its width swells and shrinks with half a sine in eight frames, while it turns
 *      by a random step each frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0047BB9C ff7 RunKnightSparkle */
void RunKnightSparkle(void)
{
    int turnRandom;
    ShownEffectTask *sparkle;
    PsxShadedQuad *line;

    sparkle = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(knightSparkleWorkReady & 1)) {
        knightSparkleWorkReady |= 1;
        knightSparkleWork = (EffectScratchWork *)GetScratchpad(0);
    }
    knightSparkleCorner2Y = PsxSin((sparkle->frame << 12) / 8) * 100 >> 12;
    knightSparkleCorner0Y = -knightSparkleCorner2Y;
    line = GetPrimitiveBuffer();
    PsxRotMatrixYXZ((EffectScratchVector *)((int)sparkle + 12), (PsxMatrix *)knightSparkleWork);
    PsxSetRotMatrix((PsxTurnMatrix *)knightsViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)knightsViewMatrix);
    PsxRotTrans((EffectScratchVector *)((int)sparkle + 4), (EffectScratchWork *)((int)knightSparkleWork + 18), (int *)((int)knightSparkleWork + 40));
    PsxSetRotMatrix((PsxTurnMatrix *)knightSparkleWork);
    PsxSetTransMatrix((PsxMatrixNode *)knightSparkleWork);
    UpdateGteMatrices();
    knightSparkleWork->thirdX = (int)PsxRotAverage3Again((ScratchCorners *)knightSparkleCorner0, (TracedPoint *)knightSparkleCorner1, (TracedPoint *)knightSparkleCorner2, (int)knightSparkleWork + 36, (int *)((int)knightSparkleWork + 40));
    if (!(knightSparkleWork->thirdZ & 0x60000)) {
        line->tag = line->tag & 0xffffff | 0x7000000;
        *(u8 *)((char *)line + 7) = 88;
        line->colour3 = 0x55555555;
        line->colour0 = 0x5a000000;
        line->colour1 = 0x808080;
        line->colour2 = 0;
        DrawPsxPrimitive((PsxPacket *)line);
    }
    if (!battlePaused) {
        sparkle->frame++;
        if (sparkle->frame >= 8) {
            sparkle->state = 0xffff;
        } else {
            if (0) {
                turnRandom = 0x600;
            } else {
                turnRandom = rand() % 0x400 + 512;
            }
            sparkle->stepZ += turnRandom;
        }
    }
}

/* WHAT IT DOES: Moves a knight on to the next frame of its animation.
 * HOW: Adds 1 to the frame in its record.
 * Entry: the record of the knight.
 * Exit: nothing; the frame is one higher. */
/* @implements 0x0047BD9F ff7 AdvanceKnight */
void AdvanceKnight(PointWork *knight)
{
    knight->animationFrame++;
}

/* WHAT IT DOES: Lets the battle show the damage of one knight's blow.
 * HOW: Sends message 10 for one target after the other. The lists of targets of all blows stand
 *      one behind the other, each in rising order; the next blow begins where a number is not
 *      larger than the one before it.
 * Entry: nothing.
 * Exit: nothing; the place in the list is after this blow. */
/* @implements 0x0047BDB3 ff7 ShowKnightDamage */
void ShowKnightDamage(void)
{
    int actor;
    ImpactRecord *message;

    if (battlePaused) {
    } else {
        do {
            actor = effectTargetList[knightsNextHit];
            if (actor != 255) {
                message = NewEffectMessage(10);
                message->target = actor;
                message->angle = knightsNextHit;
                knightsNextHit++;
            } else {
                break;
            }
        } while (effectTargetList[knightsNextHit] > knightsTargetBefore[knightsNextHit]);
    }
}

/* WHAT IT DOES: Turns the screen white for a moment at a knight's blow.
 * HOW: White in one frame, then the white goes again in seven.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0047BE3B ff7 FlashKnightHit */
void FlashKnightHit(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            FadeScreenToWhite(1);
        } else if (task->frame == 1) {
            FadeScreenFromWhite(7);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Lets sparks fly from the targets away from the knight's weapon.
 * HOW: Takes the place of the part that holds the weapon as the point the sparks fly away from.
 * Entry: the record of the knight.
 * Exit: nothing; tasks are started. */
/* @implements 0x0047BEAA ff7 StartKnightSparks */
void StartKnightSparks(PointWork *knight)
{
    int unused;
    int weaponPlace[2];

    GetKnightPartPlace(knight->weaponPart, (PointWork *)weaponPlace);
    StartSparksFromPoint((PointWork *)weaponPlace);
}

/* WHAT IT DOES: Lets three sparks fly from every target of the summon, away from a point.
 * HOW: Each starts at the middle part of the target and gets a speed of 256 along the line from
 *      the point, turned by up to a sixteenth of a circle at random.
 * Entry: the point.
 * Exit: nothing; tasks are started. */
/* @implements 0x0047BED4 ff7 StartSparksFromPoint */
void StartSparksFromPoint(PointWork *source)
{
    int thisSpark;
    int turnMatrix[8];
    int i;
    s16 oneSpread[2];
    s16 thirdAngle;
    int targetNow;
    s16 place[2];
    s16 placeZ;
    int wayX;
    int theAwayY;
    int theAwayZ;
    int unused;

    if (battlePaused) {
    } else {
        for (targetNow = 0; targetNow < 10; targetNow++) {
            if (knightsTargetMask & 1 << targetNow) {
                for (i = 0; i < 3; i++) {
                    thisSpark = StartEffectTask((int)RunKnightSpark) * 32 + (int)&effectTasks[0].state;
                    GetKnightsTargetPartPlace(targetNow, battleActorStates[targetNow].centerPart, (PointWork *)place);
                    *(Block8 *)((char *)thisSpark + 4) = *(Block8 *)place;
                    wayX = place[0] - source->x;
                    theAwayY = place[1] - source->y;
                    theAwayZ = placeZ - source->z;
                    PsxVectorNormalS((EffectScratchWork *)&wayX, (EffectScratchVector *)place);
                    place[0] >>= 4;
                    place[1] >>= 4;
                    placeZ >>= 4;
                    oneSpread[0] = rand() % 512 - 256;
                    oneSpread[1] = rand() % 512 - 256;
                    thirdAngle = rand() % 512 - 256;
                    PsxRotMatrixYXZ((EffectScratchVector *)oneSpread, (PsxMatrix *)turnMatrix);
                    PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)place, (PointWork *)(thisSpark + 12));
                }
            }
        }
    }
}

/* WHAT IT DOES: Gives the place of a part of an actor, in the scene of the summon.
 * HOW: Takes the matrix of the part as the camera sees it, takes the shift of the scene away
 *      and turns the rest back.
 * Entry: the actor, the number of the part and the point to fill.
 * Exit: nothing; the point holds the place. */
/* @implements 0x0047C075 ff7 GetKnightsTargetPartPlace */
void GetKnightsTargetPartPlace(int actor, int part, PointWork *result)
{
    int thePartMatrix[4];
    int myShiftWords[2];
    int shiftEnd[2];
    int inverseTurn[8];

    GetActorBoneMatrix(actor, part, (PsxTurnMatrix *)thePartMatrix);
    result->x = *(int *)((char *)myShiftWords + 2) - knightsViewX;
    result->y = *(int *)((char *)myShiftWords + 6) - knightsViewY;
    result->z = *(int *)((char *)shiftEnd + 2) - knightsViewZ;
    PsxTransposeMatrix((int)knightsViewMatrix, (PsxTurnMatrix *)inverseTurn);
    PsxApplyMatrixSV((PsxMatrix *)inverseTurn, (EffectScratchVector *)result, result);
}

/* WHAT IT DOES: Moves one spark of a knight's blow.
 * HOW: Draws the picture HIT_1 six times its size and runs through its frames once. The speed
 *      loses a sixteenth a frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0047C0E7 ff7 RunKnightSpark */
void RunKnightSpark(void)
{
    MovingEffectTask *spark;

    spark = (MovingEffectTask *)&effectTasks[currentEffectTask];
    knightsSparkCuts = GetSecondOfSet(17, knightsDrawings);
    knightsSparkPicture = GetSpriteOfSet(17, knightsDrawings);
    SetKnightsSpriteMatrix((EffectScratchVector *)((int)spark + 4), 0x6000, 0);
    knightsSparkFrame = spark->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&knightsSparkCuts, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        if (knightsSparkCuts) {
            spark->frame++;
            if (spark->frame >= knightsSparkCuts->kind->frameCount) {
                spark->state = 0xffff;
                return;
            }
        } else {
            spark->state = 0xffff;
            return;
        }
        spark->x += spark->stepX;
        spark->y += spark->stepY;
        spark->z += spark->stepZ;
        spark->stepX = spark->stepX * 0xf00 >> 12;
        spark->stepY = spark->stepY * 0xf00 >> 12;
        spark->stepZ = spark->stepZ * 0xf00 >> 12;
    }
}

/* WHAT IT DOES: Sets the matrix for a scaled picture of the Knights of the Round that faces the
 *      camera at a point.
 * HOW: The turn has only the scale on its diagonal. The point goes through the matrix of the
 *      scene and can be moved along the line of sight. The matrix is then made the present one.
 * Entry: the point, the scale with 0x1000 for 1, and how far to move the point from the camera,
 *        below 0 for nearer.
 * Exit: the matrix, which the next call uses again. */
/* @implements 0x0047C254 ff7 SetKnightsSpriteMatrix */
PsxTurnMatrix *SetKnightsSpriteMatrix(EffectScratchVector *place, s16 scale, int pushBack)
{
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int flags;

    knightsSpriteM22 = scale;
    knightsSpriteM11 = knightsSpriteM22;
    knightsSpriteM00 = knightsSpriteM11;
    PsxSetRotMatrix((PsxTurnMatrix *)knightsViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)knightsViewMatrix);
    PsxRotTrans(place, (EffectScratchWork *)&knightsSpriteX, &flags);
    if (pushBack) {
        PsxVectorNormal((EffectScratchWork *)&knightsSpriteX, (EffectScratchWork *)&directionX);
        knightsSpriteX += directionX * pushBack >> 12;
        knightsSpriteY += directionY * pushBack >> 12;
        knightsSpriteZ += oneSightZ * pushBack >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&knightsSpriteM00);
    PsxSetTransMatrix((PsxMatrixNode *)&knightsSpriteM00);
    return (PsxTurnMatrix *)&knightsSpriteM00;
}

/* WHAT IT DOES: Shows the blow of the first knight on every target.
 * HOW: Remembers the place of the middle part of each target, then starts the model of the blow
 *      there for each. Runs one frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0047C32F ff7 StartKnight1Hit */
void StartKnight1Hit(void)
{
    int target;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            for (target = 0; target < 10; target++) {
                if (knightsTargetMask & 1 << target) {
                    GetKnightsTargetPartPlace(target, battleActorStates[target].centerPart, (PointWork *)((int)knightsHitPlaces + target * 8));
                }
            }
        }
        ForEachTarget(knightsTargetMask, 0, 0, (int)ShowKnight1Hit);
        task->frame++;
        if (task->frame >= 1) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Shows the blow of the first knight on one target.
 * HOW: Puts the model HIT1 in the settings and starts it at the kept place of the target.
 * Entry: the number of the target.
 * Exit: nothing; a task is started. */
/* @implements 0x0047C3FF ff7 ShowKnight1Hit */
void ShowKnight1Hit(int target)
{
    knight1HitSettings = GetDrawingOfSet(4, knightsDrawings);
    StartKnightHitModel((int)&knight1HitSettings, (PointWork *)((int)knightsHitPlaces + target * 8));
}

/* WHAT IT DOES: Starts the model of a blow at a place.
 * HOW: The task keeps the place in the fields for the mask, the attacker and the interval, and
 *      the settings in the field for the routine.
 * Entry: the settings of the model and its place.
 * Exit: nothing; a task is started. */
/* @implements 0x0047C431 ff7 StartKnightHitModel */
void StartKnightHitModel(int settings, PointWork *place)
{
    TargetSequenceTask *task;

    task = (TargetSequenceTask *)&effectTasks[StartEffectTask((int)RunKnightHitModel)];
    task->targetMask = place->x;
    task->attacker = place->y;
    task->interval = place->z;
    task->routine = settings;
}

/* WHAT IT DOES: Draws the model of a blow, which grows, turns and fades.
 * HOW: The settings hold the number of frames, the size at the start and at the end, the turn
 *      over the whole time and a tilt; size, fade and turn each have a way of easing of their
 *      own.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0047C486 ff7 RunKnightHitModel */
void RunKnightHitModel(void)
{
    int bentShare;
    int share;
    TargetSequenceTask *taskUsed;
    int unused;
    KnightHitSettings *settings;

    taskUsed = (TargetSequenceTask *)&effectTasks[currentEffectTask];
    settings = (KnightHitSettings *)taskUsed->routine;
    if (!(knightHitWorkReady & 1)) {
        knightHitWorkReady |= 1;
        knightHitWork = (EffectScratchVector *)GetScratchpad(0);
    }
    share = (taskUsed->frame << 12) / settings->frameCount;
    bentShare = EaseKnightsShare(share, settings->turnEase);
    knightHitWork->z = 0;
    knightHitWork->x = 0;
    knightHitWork->y = settings->turn * bentShare >> 12;
    PsxRotMatrixYXZ(knightHitWork, (PsxMatrix *)((int)knightHitWork + 24));
    PsxRotMatrixYXZ((EffectScratchVector *)((int)settings + 20), (PsxMatrix *)((int)knightHitWork + 54));
    PsxMulMatrix2((PsxMatrix *)((int)knightHitWork + 54), (PsxMatrixNode *)((int)knightHitWork + 24));
    knightHitWork->farMatrixX = taskUsed->targetMask;
    knightHitWork->farMatrixY = taskUsed->attacker;
    knightHitWork->farMatrixZ = taskUsed->interval;
    bentShare = EaseKnightsShare(share, settings->sizeEase);
    knightHitWork->scaleZ = settings->startSize + ((settings->endSize - settings->startSize) * bentShare >> 12);
    knightHitWork->scaleY = knightHitWork->scaleZ;
    knightHitWork->scaleX = knightHitWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)knightHitWork + 24), (ScaleWork *)((int)knightHitWork + 8));
    bentShare = EaseKnightsShare(share, settings->fadeEase);
    knightsHitFade = bentShare;
    PsxCompMatrix((PsxMatrix *)knightsViewMatrix, (char *)((int)knightHitWork + 24), (PsxMatrixNode *)((int)knightHitWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)knightHitWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)knightHitWork + 24));
    knightsHitModel = settings->model;
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knightsHitModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        taskUsed->frame++;
        if (taskUsed->frame >= settings->frameCount) {
            taskUsed->target = 0xffff;
        }
    }
}

/* WHAT IT DOES: Leads the second knight: it comes, strikes and goes.
 * HOW: Comes from 5000 below its middle to 7000 above it in 56 frames while it grows from
 *      almost nothing, and gets out of the light in the first 40. Its blow is at frame 50, with
 *      sparks, the hit, a dark moment and the damage. Then it flies on for 16 frames, shrinks
 *      and turns into light. The way is tilted by a fixed turn.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047C703 ff7 RunKnight2 */
void RunKnight2(void)
{
    PointWork *thisKnight;
    int bentShare;
    int share;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight2WorkReady & 1)) {
        knight2WorkReady |= 1;
        knight2Work = (EffectScratchVector *)GetScratchpad(0);
    }
    thisKnight = (PointWork *)taskNow->valueC;
    if (taskNow->frame) {
        DrawKnight(thisKnight);
    } else {
        StartKnightTrail(thisKnight, 72, (int)knight2TrailA);
        StartKnightTrail(thisKnight, 72, (int)knight2TrailB);
    }
    if (!battlePaused) {
        if (taskNow->frame == 50) {
            StartKnightSparks(thisKnight);
            StartEffectTask((int)StartKnight2Hit);
            StartEffectTask((int)FlashKnightHit);
            ShowKnightDamage();
        }
        time = taskNow->frame;
        if (time < 56) {
            if (!time) {
                taskNow->x = 0;
                taskNow->y = 0x1388;
                taskNow->z = 0;
                thisKnight->originX = 0x480;
                thisKnight->originY = 0x800;
                thisKnight->originZ = 0x800;
            }
            if (time < 40) {
                share = (time << 12) / 40;
                bentShare = EaseKnightsShare(share, -976);
                thisKnight->lightShare = 0x1000 - bentShare;
            } else {
                thisKnight->lightShare = 0;
            }
            share = (time << 12) / 56;
            bentShare = EaseKnightsShare(share, -976);
            thisKnight->size = (bentShare * 0xf00 >> 12) + 256;
            bentShare = EaseKnightsShare(share, -976);
            taskNow->y = (bentShare * -0x2ee0 >> 12) + 0x1388;
        } else {
            time -= 56;
            if (time < 16) {
                share = (time << 12) / 16;
                thisKnight->lightShare = EaseKnightsShare(share, 511);
                thisKnight->size = (EaseKnightsShare(share, 511) * -0x1000 >> 12) + 0x1000;
                taskNow->y = (EaseKnightsShare(share, 511) * -0x1f40 >> 12) - 0x1b58;
            } else {
                taskNow->state = 0xffff;
                return;
            }
        }
        knight2Work->x = 896;
        knight2Work->y = 0x800;
        knight2Work->z = 0x800;
        PsxRotMatrixYXZ(knight2Work, (PsxMatrix *)((int)knight2Work + 8));
        PsxApplyMatrixSV((PsxMatrix *)((int)knight2Work + 8), (EffectScratchVector *)((int)taskNow + 4), (PointWork *)((int)thisKnight + 42));
        thisKnight->placeX = thisKnight->placeX;
        thisKnight->placeY += 0xfe0c;
        thisKnight->placeZ += 0x2710;
        AdvanceKnight(thisKnight);
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Shows the blow of the second knight on every target.
 * HOW: Remembers the place of the middle part of each target, then starts the model of the blow
 *      there for each. Runs one frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0047CA1C ff7 StartKnight2Hit */
void StartKnight2Hit(void)
{
    int target;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            for (target = 0; target < 10; target++) {
                if (knightsTargetMask & 1 << target) {
                    GetKnightsTargetPartPlace(target, battleActorStates[target].centerPart, (PointWork *)((int)knightsHitPlaces + target * 8));
                }
            }
        }
        ForEachTarget(knightsTargetMask, 0, 0, (int)ShowKnight2Hit);
        task->frame++;
        if (task->frame >= 1) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Shows the blow of the second knight on one target.
 * HOW: Puts the model HIT1 in the settings and starts it at the kept place of the target.
 * Entry: the number of the target.
 * Exit: nothing; a task is started. */
/* @implements 0x0047CAEC ff7 ShowKnight2Hit */
void ShowKnight2Hit(int target)
{
    knight2HitSettings = GetDrawingOfSet(4, knightsDrawings);
    StartKnightHitModel((int)&knight2HitSettings, (PointWork *)((int)knightsHitPlaces + target * 8));
}

/* WHAT IT DOES: Leads the third knight: it comes, strikes and goes.
 * HOW: Drawn straight in the view of the camera. Comes out of the light in 15 frames on a bow
 *      that gets narrower, stays for 28 and starts its attack at frame 26, then goes on along
 *      the bow for 25, shrinking and turning into light. It always faces along its way.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047CB1E ff7 RunKnight3 */
void RunKnight3(void)
{
    PointWork *thisKnight;
    int bentShare;
    int share;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight3WorkReady & 1)) {
        knight3WorkReady |= 1;
        knight3Work = (PointWork *)GetScratchpad(0);
    }
    thisKnight = (PointWork *)taskNow->valueC;
    if (taskNow->frame) {
        DrawKnight(thisKnight);
    } else {
        StartKnightTrail(thisKnight, 68, (int)knight3TrailA);
        StartKnightTrail(thisKnight, 68, (int)knight3TrailB);
        thisKnight->x |= 1;
    }
    if (!battlePaused) {
        if (taskNow->frame == 26) {
            StartEffectTask((int)RunKnight3Attack);
        }
        time = taskNow->frame;
        if (time < 15) {
            if (!time) {
                thisKnight->facingMode = 1;
                thisKnight->originX = 0;
                thisKnight->originY = 0xfe0c;
                thisKnight->originZ = 0x3a98;
                thisKnight->turnY = 0xfd00;
            }
            share = (time << 12) / 15;
            share = EaseKnightsShare(share, 511);
            knight3Radius = (share * -0x7d0 >> 12) + 0x1f40;
            knight3Angle = (share * 128 >> 12) + 768;
            thisKnight->size = share << 12 >> 12;
            thisKnight->lightShare = 0x1000 - share;
        } else {
            time -= 15;
            if (time < 28) {
                if (!time) {
                    thisKnight->size = 0x1000;
                    thisKnight->lightShare = 0;
                }
                knight3Angle = 896;
                knight3Radius = 0x1770;
            } else {
                time -= 28;
                if (time < 25) {
                    if (!time) {
                        thisKnight->facingMode = 2;
                        thisKnight->originX = 0 - thisKnight->placeX;
                        thisKnight->originY = -500 - thisKnight->placeY;
                        thisKnight->originZ = 0x3a98 - thisKnight->placeZ;
                    }
                    share = (time << 12) / 25;
                    bentShare = EaseKnightsShare(share, -960);
                    knight3Angle = (bentShare * 640 >> 12) + 896;
                    knight3Radius = (bentShare * 0xfa0 >> 12) + 0x1770;
                    thisKnight->turnY = (bentShare * 0x400 >> 12) - 0x400;
                    bentShare = EaseKnightsShare(share, -0x4ff);
                    thisKnight->size = (bentShare * -0x1000 >> 12) + 0x1000;
                    thisKnight->lightShare = bentShare;
                } else {
                    taskNow->state = 0xffff;
                    return;
                }
            }
        }
        knight3Work->x = 0xfc80;
        knight3Work->y = 0x400;
        knight3Work->z = 0xfc00;
        PsxRotMatrixYXZ((EffectScratchVector *)knight3Work, (PsxMatrix *)((int)knight3Work + 8));
        knight3Work->x = PsxCos(knight3Angle) * knight3Radius >> 12;
        knight3Work->y = PsxSin(knight3Angle) * knight3Radius >> 12;
        knight3Work->z = 0;
        PsxApplyMatrixSV((PsxMatrix *)((int)knight3Work + 8), (EffectScratchVector *)knight3Work, knight3Work);
        thisKnight->placeX = knight3Work->x;
        thisKnight->placeY = knight3Work->y - 500;
        thisKnight->placeZ = knight3Work->z + 0x3a98;
        AdvanceKnight(thisKnight);
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Lets the third knight's attack burst in the scene.
 * HOW: For five frames five clouds a frame fly from the place of part 30 of the knight to the
 *      middle, each a little off the line. At frames 15, 18, 21 and 24 an explosion starts at
 *      the next of four fixed places, and at 15, 20 and 25 a ring of clouds. The damage is
 *      shown at frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0047CEF4 ff7 RunKnight3Attack */
void RunKnight3Attack(void)
{
    int boneMatrixStore[8];
    MovingEffectTask *newTask;
    int index;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(knight3AttackWorkReady & 1)) {
        knight3AttackWorkReady |= 1;
        knight3AttackWork = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 0 && task->frame < 5) {
            GetActorBoneMatrix(3, 30, (PsxTurnMatrix *)boneMatrixStore);
            MakeMatrixRelative((PsxTurnMatrix *)knightsViewMatrix, (PsxTurnMatrix *)boneMatrixStore, (PsxTurnMatrix *)((int)knight3AttackWork + 24));
            knight3AttackWork->y = 0;
            knight3AttackWork->x = 0;
            knight3AttackWork->z = 0;
            PsxApplyMatrixSV((PsxMatrix *)((int)knight3AttackWork + 24), (EffectScratchVector *)knight3AttackWork, knight3AttackWork);
            knight3AttackWork->x += knight3AttackWork->placeX;
            knight3AttackWork->y += knight3AttackWork->placeZ;
            knight3AttackWork->z += knight3AttackWork->lineZ;
            knight3AttackWork->secondX = -knight3AttackWork->x / 16;
            knight3AttackWork->secondY = -knight3AttackWork->y / 16;
            knight3AttackWork->secondZ = -knight3AttackWork->z / 16;
            for (index = 0; index < 5; index++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKnight3Cloud)];
                *(Block8 *)((char *)newTask + 4) = *(Block8 *)knight3AttackWork;
                knight3AttackWork->thirdX = rand() % 64 - 32;
                knight3AttackWork->thirdY = rand() % 64 - 32;
                knight3AttackWork->thirdZ = rand() % 64 - 32;
                PsxRotMatrixYXZ((EffectScratchVector *)((int)knight3AttackWork + 16), (PsxMatrix *)((int)knight3AttackWork + 24));
                PsxApplyMatrixSV((PsxMatrix *)((int)knight3AttackWork + 24), (EffectScratchVector *)((int)knight3AttackWork + 8), (PointWork *)((int)newTask + 12));
            }
        }
        if (task->frame >= 15 && (task->frame < 27 && !((task->frame - 15) % 3))) {
            index = (task->frame - 15) / 3;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKnight3Explosion)];
            newTask->x = knight3ExplosionPlaces[index].x;
            newTask->y = knight3ExplosionPlaces[index].y;
            newTask->z = knight3ExplosionPlaces[index].z;
            newTask->stepX = rand() & 0xfff;
            newTask->stepY = rand() & 0xfff;
            newTask->stepZ = rand() & 0xfff;
        }
        if (task->frame == 15 || (task->frame == 20 || task->frame == 25)) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKnight3CloudRing)];
            newTask->stepX = 512;
            newTask->stepY = 0x400;
            newTask->stepZ = rand() % 512 - 256;
        }
        if (task->frame == 20) {
            ShowKnightDamage();
        }
        if (task->frame == 25) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves one cloud of the third knight's attack.
 * HOW: Draws the picture BOMB_A at its place, runs through its frames once and moves on evenly.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0047D2EB ff7 RunKnight3Cloud */
void RunKnight3Cloud(void)
{
    MovingEffectTask *cloud;

    cloud = (MovingEffectTask *)&effectTasks[currentEffectTask];
    knight3CloudCuts = GetSecondOfSet(16, knightsDrawings);
    knight3CloudPicture = GetSpriteOfSet(16, knightsDrawings);
    SetKnightsSpriteMatrix((EffectScratchVector *)((int)cloud + 4), 0x1000, 0);
    knight3CloudFrame = cloud->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&knight3CloudCuts, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        if (knight3CloudCuts) {
            cloud->frame++;
            if (cloud->frame >= knight3CloudCuts->kind->frameCount) {
                cloud->state = 0xffff;
                return;
            }
        } else {
            cloud->state = 0xffff;
            return;
        }
        cloud->x += cloud->stepX;
        cloud->y += cloud->stepY;
        cloud->z += cloud->stepZ;
    }
}

/* WHAT IT DOES: Draws one explosion of the third knight's attack.
 * HOW: The model EXP_1 grows to twice its size in 20 frames, turns, and fades in the last ten.
 *      The settings are shared by all explosions; the first ten frames do not touch the
 *      see-through flag of one that fades.
 * Entry: none; reads the running effect task, whose place and turn are those of the explosion.
 * Exit: nothing. */
/* @implements 0x0047D40D ff7 RunKnight3Explosion */
void RunKnight3Explosion(void)
{
    int theShare;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    if (!(knight3ExplosionWorkReady & 1)) {
        knight3ExplosionWorkReady |= 1;
        knight3ExplosionWork = (EffectScratchVector *)GetScratchpad(0);
    }
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
        knight3ExplosionFlags = 128;
        knight3ExplosionFade = 0;
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 10) {
            theShare = (phaseFrame << 12) / 10;
            knight3ExplosionFlags |= 8;
            knight3ExplosionFade = theShare;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    theShare = (task->frame << 12) / 20;
    theShare = EaseKnightsShare(theShare, 0x3ff);
    knight3ExplosionWork->scaleZ = theShare << 13 >> 12;
    knight3ExplosionWork->scaleY = knight3ExplosionWork->scaleZ;
    knight3ExplosionWork->scaleX = knight3ExplosionWork->scaleY;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)((int)knight3ExplosionWork + 24));
    knight3ExplosionWork->x = 0;
    knight3ExplosionWork->y = task->frame * 32;
    knight3ExplosionWork->z = 0;
    PsxRotMatrixYXZ(knight3ExplosionWork, (PsxMatrix *)((int)knight3ExplosionWork + 54));
    PsxMulMatrix0((PsxMatrix *)((int)knight3ExplosionWork + 24), (PsxMatrix *)((int)knight3ExplosionWork + 54), (PsxTurnMatrix *)((int)knight3ExplosionWork + 54));
    knight3ExplosionWork->thirdMatrixX = task->x;
    knight3ExplosionWork->thirdMatrixY = task->y;
    knight3ExplosionWork->thirdMatrixZ = task->z;
    PsxCompMatrix((PsxMatrix *)knightsViewMatrix, (char *)((int)knight3ExplosionWork + 54), (PsxMatrixNode *)((int)knight3ExplosionWork + 54));
    PsxScaleMatrix((PsxMatrix *)((int)knight3ExplosionWork + 54), (ScaleWork *)((int)knight3ExplosionWork + 8));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)knight3ExplosionWork + 54));
    PsxSetTransMatrix((PsxMatrixNode *)((int)knight3ExplosionWork + 54));
    PsxSetFarColour(0, 0, 0);
    knight3ExplosionModel = GetDrawingOfSet(3, knightsDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knight3ExplosionModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a growing ring of clouds of the third knight's attack.
 * HOW: 16 pictures stand on a tilted circle that grows to 5000 in 15 frames. Their distance
 *      from the middle along the line of sight is made four times as large; both ways of the
 *      test there do the same. Clouds behind the camera or too far away are left out.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0047D696 ff7 RunKnight3CloudRing */
void RunKnight3CloudRing(void)
{
    PsxMatrixNode *spriteMatrix;
    int i;
    int share;
    int unused;
    EffectTask *ringTask;
    int distance;

    ringTask = &effectTasks[currentEffectTask];
    if (!(knight3CloudRingWorkReady & 1)) {
        knight3CloudRingWorkReady |= 1;
        knight3CloudRingWork = (PointWork *)GetScratchpad(0);
    }
    knight3CloudRingCuts = GetSecondOfSet(16, knightsDrawings);
    knight3CloudRingPicture = GetSpriteOfSet(16, knightsDrawings);
    share = (ringTask->frame << 12) / 15;
    share = EaseKnightsShare(share, 0x3ff);
    distance = share * 0x1388 >> 12;
    knight3CloudRingFrame = ringTask->frame;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)ringTask + 12), (PsxMatrix *)((int)knight3CloudRingWork + 24));
    for (i = 0; i < 16; i++) {
        knight3CloudRingWork->x = distance * PsxSin((i << 12) / 16) >> 12;
        knight3CloudRingWork->y = 0;
        knight3CloudRingWork->z = distance * PsxCos((i << 12) / 16) >> 12;
        PsxApplyMatrixSV((PsxMatrix *)((int)knight3CloudRingWork + 24), (EffectScratchVector *)knight3CloudRingWork, knight3CloudRingWork);
        spriteMatrix = (PsxMatrixNode *)SetKnightsSpriteMatrix((EffectScratchVector *)knight3CloudRingWork, 0x2000, 0);
        if (spriteMatrix->transZ < knightsViewZ) {
            spriteMatrix->transZ = knightsViewZ + (spriteMatrix->transZ - knightsViewZ << 14 >> 12);
        } else {
            spriteMatrix->transZ = knightsViewZ + (spriteMatrix->transZ - knightsViewZ << 14 >> 12);
        }
        if (spriteMatrix->transZ > 0 && spriteMatrix->transZ < 0x8000) {
            PsxSetTransMatrix(spriteMatrix);
            battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&knight3CloudRingCuts, battleOrderingTable + 112, 12, battlePacketPointer);
        }
    }
    if (!battlePaused) {
        ringTask->frame++;
        if (ringTask->frame >= 16) {
            ringTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Leads the fourth knight: it comes, strikes and goes.
 * HOW: Comes out of the light in 24 frames on a bow of half a turn, always facing along its
 *      way. Stays for 6. Then it goes in a straight line through the middle for 54 frames,
 *      slowly at first. Its blow is at frame 52, with sparks, the hit, a dark moment and the
 *      damage. It does not shrink at the end; a last share is worked out and not used.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047D8E6 ff7 RunKnight4 */
void RunKnight4(void)
{
    PointWork *record;
    int share;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight4WorkReady & 1)) {
        knight4WorkReady |= 1;
        knight4Work = (PointWork *)GetScratchpad(0);
    }
    record = (PointWork *)taskNow->valueC;
    if (taskNow->frame) {
        DrawKnight(record);
    } else {
        StartKnightTrail(record, 84, (int)knight4Trail);
    }
    if (!battlePaused) {
        if (taskNow->frame == 52) {
            StartKnightSparks(record);
            ForEachTarget(knightsTargetMask, 0, 0, (int)ShowKnight4Hit);
            StartEffectTask((int)FlashKnightHit);
            ShowKnightDamage();
        }
        time = taskNow->frame;
        if (time < 24) {
            if (!time) {
                record->facingMode = 1;
                record->originX = 0;
                record->originY = 0xfc18;
                record->originZ = 0x2710;
            }
            share = (time << 12) / 24;
            share = EaseKnightsShare(share, -976);
            knight4Radius = (0 * time >> 12) + 0xbb8;
            knight4Angle = share * -0x800 >> 12;
            record->size = share << 12 >> 12;
            record->lightShare = 0x1000 - share;
        } else {
            time -= 24;
            if (time < 6) {
                if (!time) {
                    record->size = 0x1000;
                    record->lightShare = 0;
                }
                knight4Angle = -0x800;
                knight4Radius = 0xbb8;
            } else {
                time -= 6;
                if (time < 54) {
                    if (!time) {
                        record->facingMode = 2;
                        record->originX = 0 - record->placeX;
                        record->originY = -1000 - record->placeY;
                        record->originZ = 0x2710 - record->placeZ;
                    }
                    share = (time << 12) / 54;
                    share = EaseKnightsShare(share, -976);
                    knight4Angle = (0 * time >> 12) - 0x800;
                    knight4Radius = (share * -0x3a98 >> 12) + 0xbb8;
                    if (time > 24) {
                        share = (time - 24 << 12) / 30;
                        share = EaseKnightsShare(share, -511);
                    }
                } else {
                    taskNow->state = 0xffff;
                    return;
                }
            }
        }
        knight4Work->x = 0;
        knight4Work->y = 0xfb80;
        knight4Work->z = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)knight4Work, (PsxMatrix *)((int)knight4Work + 8));
        knight4Work->x = PsxCos(knight4Angle) * knight4Radius >> 12;
        knight4Work->y = PsxSin(knight4Angle) * knight4Radius >> 12;
        knight4Work->z = 0;
        PsxApplyMatrixSV((PsxMatrix *)((int)knight4Work + 8), (EffectScratchVector *)knight4Work, knight4Work);
        record->placeX = knight4Work->x;
        record->placeY = knight4Work->y - 1000;
        record->placeZ = knight4Work->z + 0x2710;
        AdvanceKnight(record);
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Shows the blow of the fourth knight on one target.
 * HOW: Starts the model RING1 at the middle part of the target.
 * Entry: the number of the target.
 * Exit: nothing; a task is started. */
/* @implements 0x0047DC89 ff7 ShowKnight4Hit */
void ShowKnight4Hit(int target)
{
    int place[2];

    knight4HitSettings = GetDrawingOfSet(10, knightsDrawings);
    GetKnightsTargetPartPlace(target, battleActorStates[target].centerPart, (PointWork *)place);
    StartKnightHitModel((int)&knight4HitSettings, (PointWork *)place);
}

/* WHAT IT DOES: Leads the fifth knight: it comes, strikes and goes.
 * HOW: Rises out of the light from 5000 below in 15 frames, then moves away and a little up for
 *      41, getting faster, and turns into light in the last 15. Its blow is at frame 35, with
 *      sparks, the hit, a dark moment and the damage. The scratch memory it asks for is not
 *      used.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047DCDA ff7 RunKnight5 */
void RunKnight5(void)
{
    PointWork *thisKnight;
    int theEased;
    int theShare;
    EffectTask *task;
    int phaseFrame;
    int unused[2];

    task = &effectTasks[currentEffectTask];
    if (!(knight5WorkReady & 1)) {
        knight5WorkReady |= 1;
        knight5Work = (EffectScratchWork *)GetScratchpad(0);
    }
    thisKnight = (PointWork *)task->valueC;
    if (task->frame) {
        DrawKnight(thisKnight);
    } else {
        StartKnightTrail(thisKnight, 56, (int)knight5Trail);
    }
    if (!battlePaused) {
        if (task->frame == 35) {
            StartKnightSparks(thisKnight);
            ForEachTarget(knightsTargetMask, 0, 0, (int)ShowKnight5Hit);
            StartEffectTask((int)FlashKnightHit);
            ShowKnightDamage();
        }
        phaseFrame = task->frame;
        if (phaseFrame < 15) {
            if (!phaseFrame) {
                thisKnight->originY = 0x800;
            }
            theShare = (phaseFrame << 12) / 15;
            theEased = EaseKnightsShare(theShare, -511);
            thisKnight->size = theEased << 12 >> 12;
            thisKnight->lightShare = 0x1000 - theShare;
            theEased = EaseKnightsShare(theShare, 511);
            thisKnight->placeX = (0 * phaseFrame >> 12) + 0x7d0;
            thisKnight->placeY = (theEased * -0x1388 >> 12) + 0x1388;
            thisKnight->placeZ = (0 * phaseFrame >> 12) + 0x1f40;
        } else {
            phaseFrame -= 15;
            if (phaseFrame < 41) {
                theShare = (phaseFrame << 12) / 41;
                theEased = EaseKnightsShare(theShare, -511);
                thisKnight->placeX = (theEased * -0xbb8 >> 12) + 0x7d0;
                thisKnight->placeY = theEased * -0x7d0 >> 12;
                thisKnight->placeZ = (theEased * 0x2ee0 >> 12) + 0x1f40;
                if (phaseFrame < 26) {
                    if (!phaseFrame) {
                        thisKnight->size = 0x1000;
                        thisKnight->lightShare = 0;
                    }
                } else {
                    phaseFrame -= 26;
                    theShare = (phaseFrame << 12) / 15;
                    theEased = EaseKnightsShare(theShare, -511);
                    thisKnight->size = (theEased * -0x1000 >> 12) + 0x1000;
                    thisKnight->lightShare = theEased;
                }
            } else {
                task->state = 0xffff;
                return;
            }
        }
        AdvanceKnight(thisKnight);
        task->frame++;
    }
}

/* WHAT IT DOES: Shows the blow of the fifth knight on one target.
 * HOW: Starts the model HIT2 at the middle part of the target.
 * Entry: the number of the target.
 * Exit: nothing; a task is started. */
/* @implements 0x0047DF7D ff7 ShowKnight5Hit */
void ShowKnight5Hit(int target)
{
    int place[2];

    knight5HitSettings = GetDrawingOfSet(5, knightsDrawings);
    GetKnightsTargetPartPlace(target, battleActorStates[target].centerPart, (PointWork *)place);
    StartKnightHitModel((int)&knight5HitSettings, (PointWork *)place);
}

/* WHAT IT DOES: Leads the sixth knight: it comes, strikes and goes.
 * HOW: Flies along one tilted straight line for 48 frames. It is there at full size at once;
 *      only in the last 14 frames it shrinks and turns into light. Its blow is at frame 14,
 *      with sparks, two rings, a dark moment and the damage.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047DFCE ff7 RunKnight6 */
void RunKnight6(void)
{
    PointWork *thisKnight;
    int theEased;
    int theShare;
    EffectTask *task;
    int phaseFrame;
    int unused[2];

    task = &effectTasks[currentEffectTask];
    if (!(knight6WorkReady & 1)) {
        knight6WorkReady |= 1;
        knight6Work = (PointWork *)GetScratchpad(0);
    }
    thisKnight = (PointWork *)task->valueC;
    if (task->frame) {
        DrawKnight(thisKnight);
    } else {
        StartKnightTrail(thisKnight, 48, (int)knight6Trail);
    }
    if (!battlePaused) {
        if (task->frame == 14) {
            StartKnightSparks(thisKnight);
            ForEachTarget(knightsTargetMask, 0, 0, (int)ShowKnight6Hit);
            StartEffectTask((int)FlashKnightHit);
            ShowKnightDamage();
        }
        phaseFrame = task->frame;
        if (phaseFrame < 7) {
            if (!phaseFrame) {
                thisKnight->originY = 0x900;
            }
        } else {
            phaseFrame -= 7;
            if (phaseFrame < 27) {
                if (!phaseFrame) {
                    thisKnight->size = 0x1000;
                    thisKnight->lightShare = 0;
                }
            } else {
                phaseFrame -= 27;
                if (phaseFrame < 14) {
                    theShare = (phaseFrame << 12) / 14;
                    theEased = EaseKnightsShare(theShare, -511);
                    thisKnight->size = (theEased * -0xff0 >> 12) + 0x1000;
                    thisKnight->lightShare = theEased;
                } else {
                    task->state = 0xffff;
                    return;
                }
            }
        }
        theShare = (task->frame << 12) / 48;
        theEased = EaseKnightsShare(theShare, 448);
        knight6Work->x = 256;
        knight6Work->y = 256;
        knight6Work->z = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)knight6Work, (PsxMatrix *)((int)knight6Work + 8));
        knight6Work->y = 0;
        knight6Work->x = 0;
        knight6Work->z = (theEased * 0x36b0 >> 12) - 0x7d0;
        PsxApplyMatrixSV((PsxMatrix *)((int)knight6Work + 8), (EffectScratchVector *)knight6Work, knight6Work);
        thisKnight->placeX = knight6Work->x - 0x5dc;
        thisKnight->placeY = knight6Work->y;
        thisKnight->placeZ = knight6Work->z + 0x2710;
        AdvanceKnight(thisKnight);
        task->frame++;
    }
}

/* WHAT IT DOES: Shows the blow of the sixth knight on one target.
 * HOW: Starts the model RING1 twice, a quarter of a turn apart, at the middle part of the
 *      target.
 * Entry: the number of the target.
 * Exit: nothing; two tasks are started. */
/* @implements 0x0047E25F ff7 ShowKnight6Hit */
void ShowKnight6Hit(int target)
{
    int place[2];

    knight6HitSettingsA = GetDrawingOfSet(10, knightsDrawings);
    knight6HitSettingsB = GetDrawingOfSet(10, knightsDrawings);
    GetKnightsTargetPartPlace(target, battleActorStates[target].centerPart, (PointWork *)place);
    StartKnightHitModel((int)&knight6HitSettingsA, (PointWork *)place);
    StartKnightHitModel((int)&knight6HitSettingsB, (PointWork *)place);
}

/* WHAT IT DOES: Leads the seventh knight: it comes, strikes and goes.
 * HOW: Comes on a flat bow in 15 frames, rolling upright and growing out of the light. Stays
 *      for 31, turning over in the second half, and starts its attack of ice at frame 30. Then
 *      it goes away outwards in 25 frames, shrinking and turning into light.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047E2D7 ff7 RunKnight7 */
void RunKnight7(void)
{
    PointWork *thisKnight;
    int bentShare;
    int share;
    EffectTask *taskNow;
    int time;
    int distance;
    int oneAngle;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight7WorkReady & 1)) {
        knight7WorkReady |= 1;
        knight7Work = (EffectScratchVector *)GetScratchpad(0);
    }
    thisKnight = (PointWork *)taskNow->valueC;
    if (taskNow->frame) {
        DrawKnight(thisKnight);
    } else {
        StartKnightTrail(thisKnight, 71, (int)knight7TrailA);
        StartKnightTrail(thisKnight, 71, (int)knight7TrailB);
    }
    if (!battlePaused) {
        if (taskNow->frame == 30) {
            StartEffectTask((int)RunKnight7Attack);
        }
        time = taskNow->frame;
        if (time < 15) {
            if (!time) {
                thisKnight->facingMode = 1;
                thisKnight->originX = 0;
                thisKnight->originY = 0;
                thisKnight->originZ = 0x3a98;
            }
            share = (time << 12) / 15;
            bentShare = EaseKnightsShare(share, -511);
            oneAngle = bentShare * 0x600 >> 12;
            distance = (0 * oneAngle >> 12) + 0x1388;
            thisKnight->turnZ = (share * 0x400 >> 12) - 0x400;
            bentShare = EaseKnightsShare(share, -511);
            thisKnight->size = (bentShare * 0xff8 >> 12) + 8;
            thisKnight->lightShare = 0x1000 - bentShare;
        } else {
            time -= 15;
            if (time < 31) {
                if (!time) {
                    thisKnight->size = 0x1000;
                    thisKnight->lightShare = 0;
                    thisKnight->turnZ = 0;
                }
                if (time > 15) {
                    share = (time - 15 << 12) / 16;
                    thisKnight->turnY = share * 0x800 >> 12;
                    thisKnight->turnX = share * 768 >> 12;
                }
                oneAngle = 0x600;
                distance = 0x1388;
            } else {
                time -= 31;
                if (time < 25) {
                    share = (time << 12) / 25;
                    bentShare = EaseKnightsShare(share, 767);
                    oneAngle = (0 * oneAngle >> 12) + 0x600;
                    distance = (bentShare * 0x1388 >> 12) + 0x1388;
                    bentShare = EaseKnightsShare(share, -511);
                    thisKnight->size = (bentShare * -0xff8 >> 12) + 0x1000;
                    thisKnight->lightShare = bentShare;
                } else {
                    taskNow->state = 0xffff;
                    return;
                }
            }
        }
        PsxRotMatrixYXZ((EffectScratchVector *)knight7BowTurn, (PsxMatrix *)((int)knight7Work + 24));
        knight7Work->x = PsxCos(oneAngle) * distance >> 12;
        knight7Work->y = PsxSin(oneAngle) * distance >> 12;
        knight7Work->z = 0;
        knight7Work->scaleZ = 0x1000;
        knight7Work->scaleX = 0x1000;
        knight7Work->scaleY = 0x800;
        PsxScaleMatrix((PsxMatrix *)((int)knight7Work + 24), (ScaleWork *)((int)knight7Work + 8));
        PsxApplyMatrixSV((PsxMatrix *)((int)knight7Work + 24), knight7Work, (PointWork *)knight7Work);
        thisKnight->placeX = knight7Work->x;
        thisKnight->placeY = knight7Work->y;
        thisKnight->placeZ = knight7Work->z + 0x3a98;
        AdvanceKnight(thisKnight);
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Lets the seventh knight's ice grow over the targets.
 * HOW: Starts a circle of light at once and the ice at frame 10; the damage is shown at frame
 *      20.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0047E695 ff7 RunKnight7Attack */
void RunKnight7Attack(void)
{
    MovingEffectTask *newTask;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKnight7Circle)];
        }
        if (task->frame == 10) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKnight7Ice)];
            newTask->stepZ = 0;
            newTask->stepY = 0;
            newTask->stepX = 0;
        }
        if (task->frame == 20) {
            ShowKnightDamage();
        }
        if (task->frame == 20) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the circle of light before the seventh knight's ice.
 * HOW: Shrinks from three times its size to a sixteenth in ten frames and to nothing in ten
 *      more. It stands 1000 nearer to the camera than its point.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0047E763 ff7 RunKnight7Circle */
void RunKnight7Circle(void)
{
    int theShare;
    EffectTask *task;
    int phaseFrame;
    int size;

    task = &effectTasks[currentEffectTask];
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
        theShare = (phaseFrame << 12) / 10;
        theShare = EaseKnightsShare(theShare, 511);
        size = (theShare * -0x2f00 >> 12) + 0x3000;
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 10) {
            theShare = (phaseFrame << 12) / 10;
            theShare = EaseKnightsShare(theShare, 0);
            size = (theShare * -256 >> 12) + 256;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    SetKnightsSpriteMatrix((EffectScratchVector *)knight7CirclePlace, size, -1000);
    knight7CircleModel = GetDrawingOfSet(1, knightsDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knight7CircleModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the seventh knight's ice.
 * HOW: Grows to one and a quarter of its size in 20 frames. After ten the other copy of the
 *      model, loaded for being see-through, takes its place and fades. The three angles are
 *      written back unchanged.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0047E889 ff7 RunKnight7Ice */
void RunKnight7Ice(void)
{
    int theShare;
    MovingEffectTask *task;
    int phaseFrame;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(knight7IceWorkReady & 1)) {
        knight7IceWorkReady |= 1;
        knight7IceWork = (ScaleWork *)GetScratchpad(0);
    }
    if (task->frame <= 1) {
        knight7IceFlags &= ~0x8;
        knight7IceFade = 0;
    }
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 10) {
            if (!phaseFrame) {
                knight7IceFlags |= 8;
            }
            theShare = (phaseFrame << 12) / 10;
            knight7IceFade = theShare;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    if (knight7IceFlags & 8) {
        knight7IceModel = GetDrawingOfSet(8, knightsDrawings);
    } else {
        knight7IceModel = GetDrawingOfSet(7, knightsDrawings);
    }
    theShare = (task->frame << 12) / 20;
    theShare = EaseKnightsShare(theShare, 752);
    knight7IceWork->scaleZ = theShare * 0x1400 >> 12;
    knight7IceWork->scaleY = knight7IceWork->scaleZ;
    knight7IceWork->scaleX = knight7IceWork->scaleY;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)((int)knight7IceWork + 16));
    knight7IceWork->transZ = 0;
    knight7IceWork->transY = 0;
    knight7IceWork->transX = 0;
    PsxScaleMatrix((PsxMatrix *)((int)knight7IceWork + 16), knight7IceWork);
    PsxCompMatrix((PsxMatrix *)knightsViewMatrix, (char *)((int)knight7IceWork + 16), (PsxMatrixNode *)((int)knight7IceWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)knight7IceWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)knight7IceWork + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knight7IceModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->stepX = task->stepX;
        task->stepY = task->stepY;
        task->stepZ = task->stepZ;
        task->frame++;
    }
}

/* WHAT IT DOES: Leads the eighth knight: it comes, strikes and goes.
 * HOW: Drawn straight in the view of the camera. Flies along one tilted straight line for 37
 *      frames and comes out of the light in the first 12; its two trails begin at frame 5. Its
 *      blow is at frame 26, with sparks, the hit, a dark moment and the damage. For 14 frames
 *      it flies on, shrinks and turns into light.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047EB02 ff7 RunKnight8 */
void RunKnight8(void)
{
    PointWork *thisKnight;
    int bentShare;
    int share;
    EffectTask *taskNow;
    int time;
    int distance;
    int unusedNow;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight8WorkReady & 1)) {
        knight8WorkReady |= 1;
        knight8Work = (PointWork *)GetScratchpad(0);
    }
    thisKnight = (PointWork *)taskNow->valueC;
    if (taskNow->frame) {
        DrawKnight(thisKnight);
    } else {
        thisKnight->x |= 1;
    }
    if (taskNow->frame == 5) {
        StartKnightTrail(thisKnight, 46, (int)knight8TrailA);
        StartKnightTrail(thisKnight, 46, (int)knight8TrailB);
    }
    if (!battlePaused) {
        if (taskNow->frame == 26) {
            StartKnightSparks(thisKnight);
            StartEffectTask((int)StartKnight8Hit);
            StartEffectTask((int)FlashKnightHit);
            ShowKnightDamage();
        }
        time = taskNow->frame;
        if (time < 37) {
            share = (taskNow->frame << 12) / 37;
            bentShare = EaseKnightsShare(share, -976);
            distance = (bentShare * -0x3a98 >> 12) + 0x2710;
            if (time < 12) {
                if (!time) {
                    thisKnight->originX = 512;
                }
                share = (time << 12) / 12;
                bentShare = EaseKnightsShare(share, -511);
                thisKnight->size = bentShare << 12 >> 12;
                thisKnight->lightShare = 0x1000 - bentShare;
            } else {
                time -= 12;
                if (time < 25 && !time) {
                    thisKnight->size = 0x1000;
                    thisKnight->lightShare = 0;
                }
            }
        } else {
            time -= 37;
            if (time < 14) {
                share = (time << 12) / 14;
                bentShare = EaseKnightsShare(share, -511);
                thisKnight->size = (bentShare * -0x1000 >> 12) + 0x1000;
                thisKnight->lightShare = bentShare;
                bentShare = EaseKnightsShare(share, 0x3ff);
                distance = (bentShare * -0x2710 >> 12) - 0x1388;
            } else {
                taskNow->state = 0xffff;
                return;
            }
        }
        PsxRotMatrixYXZ((EffectScratchVector *)knight8WayTurn, (PsxMatrix *)((int)knight8Work + 24));
        knight8Work->x = 0;
        knight8Work->y = 0;
        knight8Work->z = distance;
        PsxApplyMatrixSV((PsxMatrix *)((int)knight8Work + 24), (EffectScratchVector *)knight8Work, knight8Work);
        thisKnight->placeX = knight8Work->x;
        thisKnight->placeY = knight8Work->y - 500;
        thisKnight->placeZ = knight8Work->z + 0x2710;
        AdvanceKnight(thisKnight);
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Shows the blow of the eighth knight on every target.
 * HOW: Remembers the place of the middle part of each target, then starts the model of the blow
 *      there for each. Runs one frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0047EE0E ff7 StartKnight8Hit */
void StartKnight8Hit(void)
{
    int target;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            for (target = 0; target < 10; target++) {
                if (knightsTargetMask & 1 << target) {
                    GetKnightsTargetPartPlace(target, battleActorStates[target].centerPart, (PointWork *)((int)knightsHitPlaces + target * 8));
                }
            }
        }
        ForEachTarget(knightsTargetMask, 0, 0, (int)ShowKnight8Hit);
        task->frame++;
        if (task->frame >= 1) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Shows the blow of the eighth knight on one target.
 * HOW: Puts the model HIT1 in the settings and starts it at the kept place of the target.
 * Entry: the number of the target.
 * Exit: nothing; a task is started. */
/* @implements 0x0047EEDE ff7 ShowKnight8Hit */
void ShowKnight8Hit(int target)
{
    knight8HitSettings = GetDrawingOfSet(4, knightsDrawings);
    StartKnightHitModel((int)&knight8HitSettings, (PointWork *)((int)knightsHitPlaces + target * 8));
}

/* WHAT IT DOES: Leads the ninth knight: it comes, strikes and goes.
 * HOW: Comes on a wide flat bow in 40 frames, growing out of the light, stays for 40 and starts
 *      its attack of meteors at frame 71 from the place of part 30. Then it goes away outwards
 *      for 15 without shrinking. It is turned upside down while it is behind the middle of its
 *      bow.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047EF10 ff7 RunKnight9 */
void RunKnight9(void)
{
    int attack;
    PointWork *record;
    int curEased;
    int share;
    EffectTask *taskNow;
    int time;
    int distance;
    int oneAngle;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight9WorkReady & 1)) {
        knight9WorkReady |= 1;
        knight9Work = (EffectScratchVector *)GetScratchpad(0);
    }
    record = (PointWork *)taskNow->valueC;
    if (taskNow->frame) {
        DrawKnight(record);
    } else {
        StartKnightTrail(record, 95, (int)knight9TrailA);
        StartKnightTrail(record, 95, (int)knight9TrailB);
    }
    if (!battlePaused) {
        if (taskNow->frame == 71) {
            attack = StartEffectTask((int)RunKnight9Attack) * 32 + (int)&effectTasks[0].state;
            GetKnightPartPlace(30, (PointWork *)(attack + 4));
        }
        time = taskNow->frame;
        if (time < 40) {
            if (!time) {
                record->facingMode = 1;
                record->originX = 0;
                record->originY = 0;
                record->originZ = 0x4e20;
            }
            share = (time << 12) / 40;
            curEased = EaseKnightsShare(share, -976);
            oneAngle = (curEased * 896 >> 12) + 768;
            distance = (curEased * 0x1b58 >> 12) + 0x1388;
            curEased = EaseKnightsShare(share, -511);
            record->size = (curEased * 0xff8 >> 12) + 8;
            record->lightShare = 0x1000 - curEased;
        } else {
            time -= 40;
            if (time < 40) {
                if (!time) {
                    record->size = 0x1000;
                    record->lightShare = 0;
                }
                oneAngle = 0x680;
                distance = 0x2ee0;
            } else {
                time -= 40;
                if (time < 15) {
                    share = (time << 12) / 15;
                    curEased = EaseKnightsShare(share, 767);
                    oneAngle = (0 * oneAngle >> 12) + 0x680;
                    distance = (curEased * 0x1f40 >> 12) + 0x2ee0;
                } else {
                    taskNow->state = 0xffff;
                    return;
                }
            }
        }
        PsxRotMatrixYXZ((EffectScratchVector *)knight9BowTurn, (PsxMatrix *)((int)knight9Work + 24));
        knight9Work->x = PsxCos(oneAngle) * distance >> 12;
        knight9Work->y = PsxSin(oneAngle) * distance >> 12;
        knight9Work->z = 0;
        knight9Work->scaleZ = 0x1000;
        knight9Work->scaleX = 0x1000;
        knight9Work->scaleY = 0x800;
        PsxScaleMatrix((PsxMatrix *)((int)knight9Work + 24), (ScaleWork *)((int)knight9Work + 8));
        PsxApplyMatrixSV((PsxMatrix *)((int)knight9Work + 24), knight9Work, (PointWork *)knight9Work);
        record->placeX = knight9Work->x;
        record->placeY = knight9Work->y;
        record->placeZ = knight9Work->z + 0x4e20;
        if (record->placeZ > 0x4e20) {
            record->turnZ = 0x800;
        } else {
            record->turnZ = 0;
        }
        AdvanceKnight(record);
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Lets the ninth knight's meteors fall on the targets.
 * HOW: Starts the task that sends the meteors, with a place and a speed it never reads. From
 *      frame 30 on a flash of random size starts every other frame at a random place within
 *      3000 of the middle. The damage is shown at frame 30, the end is at 35.
 * Entry: none; reads the running effect task, whose place is where the attack comes from.
 * Exit: nothing; tasks are started. */
/* @implements 0x0047F280 ff7 RunKnight9Attack */
void RunKnight9Attack(void)
{
    int sizeRandomVal;
    MovingEffectTask *newTask;
    int budget;
    EffectTask *task;
    int flashFrame;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (!task->frame) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)SendKnight9Meteors)];
        newTask->x = task->x << 13 >> 12;
        newTask->y = task->y << 13 >> 12;
        newTask->z = task->z << 13 >> 12;
        newTask->stepX = -newTask->x / 30;
        newTask->stepY = -newTask->y / 30;
        newTask->stepZ = -newTask->z / 30;
    }
    if (task->frame >= 30 && task->frame < 40) {
        flashFrame = task->frame - 30;
        budget = (flashFrame * 128 & 0xff) + 128;
        while (budget >= 256) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKnight9Flash)];
            newTask->x = rand() % 0x1770 - 0xbb8;
            newTask->y = 0;
            newTask->z = rand() % 0x1770 - 0xbb8;
            if (0) {
                sizeRandomVal = 0x1000;
            } else {
                sizeRandomVal = rand() % 0x800 + 0x800;
            }
            newTask->target = sizeRandomVal;
            budget -= 256;
        }
    }
    if (task->frame == 30) {
        ShowKnightDamage();
    }
    if (task->frame == 35) {
        task->state = 0xffff;
    }
    task->frame++;
}

/* WHAT IT DOES: Sends the meteors of the ninth knight, one a frame for ten frames.
 * HOW: Each begins at a random place within 4000 of a fixed point above and gets a way to the
 *      middle that is a quarter to a half too long. Its angles, their steps and its size are
 *      random.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0047F47F ff7 SendKnight9Meteors */
void SendKnight9Meteors(void)
{
    int sizeRandom;
    int lengthRandomHere;
    KnightMeteorTask *meteor;
    int meteorBudget;
    EffectTask *taskNow;
    int wayLength;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight9AttackWorkReady & 1)) {
        knight9AttackWorkReady |= 1;
        knight9AttackWork = GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    meteorBudget = (taskNow->frame * 256 & 0xff) + 256;
    while (meteorBudget >= 256) {
        meteor = (KnightMeteorTask *)&effectTasks[StartEffectTask((int)RunKnight9Meteor)];
        knight9AttackWork->corner0X = rand() % 0x1f40 - 0xfa0;
        knight9AttackWork->corner0Y = 0;
        knight9AttackWork->corner0Z = rand() % 0x1f40 - 0xfa0;
        meteor->x = knight9MeteorStartX + knight9AttackWork->corner0X;
        meteor->y = knight9MeteorStartY;
        meteor->z = knight9MeteorStartZ + knight9AttackWork->corner0Z;
        knight9AttackWork->corner0X = knight9MeteorEndX - knight9MeteorStartX + (0 * wayLength >> 12);
        knight9AttackWork->corner0Y = knight9MeteorEndY - knight9MeteorStartY;
        knight9AttackWork->corner0Z = knight9MeteorEndZ - knight9MeteorStartZ + (0 * wayLength >> 12);
        if (0) {
            lengthRandomHere = 0x1800;
        } else {
            lengthRandomHere = rand() % 0x400 + 0x1400;
        }
        wayLength = lengthRandomHere;
        meteor->wayX = knight9AttackWork->corner0X * wayLength >> 12;
        meteor->wayY = knight9AttackWork->corner0Y * wayLength >> 12;
        meteor->wayZ = knight9AttackWork->corner0Z * wayLength >> 12;
        meteor->turn = rand() & 0xffffff;
        meteor->turnStepX = rand() % 4 - 2;
        meteor->turnStepY = rand() % 4 - 2;
        meteor->turnStepZ = rand() % 4 - 2;
        if (0) {
            sizeRandom = 0x3000;
        } else {
            sizeRandom = rand() % 0x1000 + 0x2000;
        }
        meteor->size = sizeRandom;
        meteorBudget -= 256;
    }
    taskNow->frame++;
    if (taskNow->frame >= 10) {
        taskNow->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves one meteor of the ninth knight.
 * HOW: Goes its whole way in 30 frames, turns by its steps and shrinks to nothing, slowly at
 *      first.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0047F737 ff7 RunKnight9Meteor */
void RunKnight9Meteor(void)
{
    int bentShare;
    int thisShare;
    DebrisEffectTask *meteor;

    meteor = (DebrisEffectTask *)&effectTasks[currentEffectTask];
    if (!(knight9MeteorWorkReady & 1)) {
        knight9MeteorWorkReady |= 1;
        knight9MeteorWork = (EffectScratchVector *)GetScratchpad(0);
    }
    thisShare = (meteor->frame << 12) / 30;
    bentShare = EaseKnightsShare(thisShare, 480);
    knight9MeteorWork->x = meteor->turnX * 16;
    knight9MeteorWork->y = meteor->turnY * 16;
    knight9MeteorWork->z = meteor->turnZ * 16;
    PsxRotMatrixYXZ(knight9MeteorWork, (PsxMatrix *)((int)knight9MeteorWork + 24));
    knight9MeteorWork->farMatrixX = meteor->x + (meteor->stepX * bentShare >> 12);
    knight9MeteorWork->farMatrixY = meteor->y + (meteor->stepY * bentShare >> 12);
    knight9MeteorWork->farMatrixZ = meteor->z + (meteor->stepZ * bentShare >> 12);
    bentShare = EaseKnightsShare(thisShare, -480);
    knight9MeteorWork->scaleZ = meteor->size * ((bentShare * -0x1000 >> 12) + 0x1000) >> 12;
    knight9MeteorWork->scaleY = knight9MeteorWork->scaleZ;
    knight9MeteorWork->scaleX = knight9MeteorWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)knight9MeteorWork + 24), (ScaleWork *)((int)knight9MeteorWork + 8));
    PsxCompMatrix((PsxMatrix *)knightsViewMatrix, (char *)((int)knight9MeteorWork + 24), (PsxMatrixNode *)((int)knight9MeteorWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)knight9MeteorWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)knight9MeteorWork + 24));
    knight9MeteorModel = GetDrawingOfSet(9, knightsDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knight9MeteorModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        meteor->frame++;
        if (meteor->frame >= 30) {
            meteor->state = 0xffff;
        } else {
            meteor->turnX += meteor->turnStepX;
            meteor->turnY += meteor->turnStepY;
            meteor->turnZ += meteor->turnStepZ;
        }
    }
}

/* WHAT IT DOES: Draws one flash where the ninth knight's meteors strike.
 * HOW: The circle grows to its size in five frames and shrinks in five. It stands 500 nearer to
 *      the camera than its point.
 * Entry: none; reads the running effect task, which holds the size.
 * Exit: nothing. */
/* @implements 0x0047F9C1 ff7 RunKnight9Flash */
void RunKnight9Flash(void)
{
    int theShare;
    EffectTask *task;
    int phaseFrame;
    int size;

    task = &effectTasks[currentEffectTask];
    phaseFrame = task->frame;
    if (phaseFrame < 5) {
        theShare = (phaseFrame << 12) / 5;
        theShare = EaseKnightsShare(theShare, 511);
        size = task->target * theShare >> 12;
    } else {
        phaseFrame -= 5;
        if (phaseFrame < 5) {
            theShare = (phaseFrame << 12) / 5;
            theShare = EaseKnightsShare(theShare, -511);
            size = task->target * (0x1000 - theShare) >> 12;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    SetKnightsSpriteMatrix((EffectScratchVector *)((int)task + 4), size, -500);
    knight9FlashModel = GetDrawingOfSet(1, knightsDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knight9FlashModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Leads the tenth knight: it comes, strikes and goes.
 * HOW: Comes on a tilted bow in 25 frames, growing out of the light, and turns to the targets
 *      in 10. Then it goes in a straight line through the middle for 41 frames, slowly at
 *      first, and turns into light in the last 15. Its blow is at frame 51, with sparks, the
 *      hit, a dark moment and the damage.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047FAED ff7 RunKnight10 */
void RunKnight10(void)
{
    PointWork *thisKnight;
    int bentShare;
    int share;
    EffectTask *taskNow;
    int time;
    int distance;
    int oneAngle;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight10WorkReady & 1)) {
        knight10WorkReady |= 1;
        knight10Work = (EffectScratchVector *)GetScratchpad(0);
    }
    thisKnight = (PointWork *)taskNow->valueC;
    if (taskNow->frame) {
        DrawKnight(thisKnight);
    } else {
        StartKnightTrail(thisKnight, 76, (int)knight10TrailA);
        StartKnightTrail(thisKnight, 76, (int)knight10TrailB);
    }
    if (!battlePaused) {
        if (taskNow->frame == 51) {
            StartKnightSparks(thisKnight);
            ForEachTarget(knightsTargetMask, 0, 0, (int)ShowKnight10Hit);
            StartEffectTask((int)FlashKnightHit);
            ShowKnightDamage();
        }
        time = taskNow->frame;
        if (time < 25) {
            if (!time) {
                thisKnight->originX = 0xfc00;
                thisKnight->originY = 0;
                thisKnight->originZ = 0x800;
            }
            share = (time << 12) / 25;
            bentShare = EaseKnightsShare(share, 752);
            oneAngle = (bentShare * 0x600 >> 12) + 512;
            distance = (bentShare * -1000 >> 12) + 0x1388;
            bentShare = EaseKnightsShare(share, -511);
            thisKnight->size = (bentShare * 0xff8 >> 12) + 8;
            thisKnight->lightShare = 0x1000 - bentShare;
        } else {
            time -= 25;
            if (time < 10) {
                if (!time) {
                    thisKnight->size = 0x1000;
                    thisKnight->lightShare = 0;
                }
                oneAngle = 0x800;
                distance = 0xfa0;
                share = (time << 12) / 10;
                bentShare = EaseKnightsShare(share, 767);
                thisKnight->originX = (bentShare * -0x400 >> 12) - 0x400;
            } else {
                time -= 10;
                if (time < 41) {
                    if (!time) {
                        thisKnight->originX = 0xf800;
                    }
                    share = (time << 12) / 41;
                    bentShare = EaseKnightsShare(share, -752);
                    oneAngle = (0 * oneAngle >> 12) + 0x800;
                    distance = (bentShare * -0x36b0 >> 12) + 0xfa0;
                    if (time > 26) {
                        share = (time - 26 << 12) / 15;
                        bentShare = EaseKnightsShare(share, -511);
                        thisKnight->size = (bentShare * -0xff8 >> 12) + 0x1000;
                        thisKnight->lightShare = bentShare;
                    }
                } else {
                    taskNow->state = 0xffff;
                    return;
                }
            }
        }
        PsxRotMatrixYXZ((EffectScratchVector *)knight10BowTurn, (PsxMatrix *)((int)knight10Work + 24));
        knight10Work->x = PsxCos(oneAngle) * distance >> 12;
        knight10Work->y = PsxSin(oneAngle) * distance >> 12;
        knight10Work->z = 0;
        knight10Work->scaleZ = 0x1000;
        knight10Work->scaleX = 0x1000;
        knight10Work->scaleY = 0x1000;
        PsxScaleMatrix((PsxMatrix *)((int)knight10Work + 24), (ScaleWork *)((int)knight10Work + 8));
        PsxApplyMatrixSV((PsxMatrix *)((int)knight10Work + 24), knight10Work, (PointWork *)knight10Work);
        thisKnight->placeX = knight10Work->x;
        thisKnight->placeY = knight10Work->y;
        thisKnight->placeZ = knight10Work->z + 0x2710;
        AdvanceKnight(thisKnight);
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Shows the blow of the tenth knight on one target.
 * HOW: Starts the model HIT2 at the middle part of the target.
 * Entry: the number of the target.
 * Exit: nothing; a task is started. */
/* @implements 0x0047FEE1 ff7 ShowKnight10Hit */
void ShowKnight10Hit(int target)
{
    int place[2];

    knight10HitSettings = GetDrawingOfSet(5, knightsDrawings);
    GetKnightsTargetPartPlace(target, battleActorStates[target].centerPart, (PointWork *)place);
    StartKnightHitModel((int)&knight10HitSettings, (PointWork *)place);
}

/* WHAT IT DOES: Leads the eleventh knight: it comes, strikes and goes.
 * HOW: Rises out of the light from below in 18 frames, stays for 38 and goes straight up in 16,
 *      shrinking and turning into light. Its blow is at frame 56, with sparks, the hits, a dark
 *      moment and the damage.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x0047FF32 ff7 RunKnight11 */
void RunKnight11(void)
{
    PointWork *thisKnight;
    int theEased;
    int theShare;
    EffectTask *task;
    int phaseFrame;
    int unused[2];

    task = &effectTasks[currentEffectTask];
    if (!(knight11WorkReady & 1)) {
        knight11WorkReady |= 1;
        knight11Work = GetScratchpad(0);
    }
    thisKnight = (PointWork *)task->valueC;
    if (task->frame) {
        DrawKnight(thisKnight);
    } else {
        StartKnightTrail(thisKnight, 72, (int)knight11Trail);
    }
    if (!battlePaused) {
        if (task->frame == 56) {
            StartKnightSparks(thisKnight);
            StartKnight11Hit();
            StartEffectTask((int)FlashKnightHit);
            ShowKnightDamage();
        }
        phaseFrame = task->frame;
        if (phaseFrame < 18) {
            theShare = (phaseFrame << 12) / 18;
            theEased = EaseKnightsShare(theShare, 976);
            knight11Work->corner0X = 0 * phaseFrame >> 12;
            knight11Work->corner0Y = (theEased * -0x1770 >> 12) + 0x1388;
            knight11Work->corner0Z = (0 * phaseFrame >> 12) + 0xbb8;
            theEased = EaseKnightsShare(theShare, 976);
            thisKnight->size = (theEased * 0xff8 >> 12) + 8;
            thisKnight->lightShare = 0x1000 - theEased;
        } else {
            phaseFrame -= 18;
            if (phaseFrame < 38) {
                if (!phaseFrame) {
                    thisKnight->size = 0x1000;
                    thisKnight->lightShare = 0;
                }
                knight11Work->corner0X = 0;
                knight11Work->corner0Y = 0xfc18;
                knight11Work->corner0Z = 0xbb8;
            } else {
                phaseFrame -= 38;
                if (phaseFrame < 16) {
                    theShare = (phaseFrame << 12) / 16;
                    theEased = EaseKnightsShare(theShare, -976);
                    knight11Work->corner0X = 0 * phaseFrame >> 12;
                    knight11Work->corner0Y = (theEased * -0x2328 >> 12) - 1000;
                    knight11Work->corner0Z = (0 * phaseFrame >> 12) + 0xbb8;
                    theEased = EaseKnightsShare(theShare, -976);
                    thisKnight->size = (theEased * -0xff8 >> 12) + 0x1000;
                    thisKnight->lightShare = theEased;
                } else {
                    task->state = 0xffff;
                    return;
                }
            }
        }
        thisKnight->placeX = knight11Work->corner0X;
        thisKnight->placeY = knight11Work->corner0Y;
        thisKnight->placeZ = knight11Work->corner0Z + 0x2710;
        AdvanceKnight(thisKnight);
        task->frame++;
    }
}

/* WHAT IT DOES: Shows the blow of the eleventh knight.
 * HOW: Starts one ring at a fixed point near the middle of the scene and the hits on every
 *      target.
 * Entry: nothing.
 * Exit: nothing; tasks are started. */
/* @implements 0x00480201 ff7 StartKnight11Hit */
void StartKnight11Hit(void)
{
    knight11RingSettings = GetDrawingOfSet(10, knightsDrawings);
    StartKnightHitModel((int)&knight11RingSettings, (PointWork *)knight11RingPlace);
    ForEachTarget(knightsTargetMask, 0, 0, (int)ShowKnight11Hit);
}

/* WHAT IT DOES: Shows the blow of the eleventh knight on one target.
 * HOW: Starts the model HIT2 twice, a quarter of a turn apart, at the middle part of the
 *      target.
 * Entry: the number of the target.
 * Exit: nothing; two tasks are started. */
/* @implements 0x00480246 ff7 ShowKnight11Hit */
void ShowKnight11Hit(int target)
{
    int place[2];

    knight11HitSettingsA = GetDrawingOfSet(5, knightsDrawings);
    knight11HitSettingsB = GetDrawingOfSet(5, knightsDrawings);
    GetKnightsTargetPartPlace(target, battleActorStates[target].centerPart, (PointWork *)place);
    StartKnightHitModel((int)&knight11HitSettingsA, (PointWork *)place);
    StartKnightHitModel((int)&knight11HitSettingsB, (PointWork *)place);
}

/* WHAT IT DOES: Leads the twelfth knight: it comes, strikes and goes.
 * HOW: Comes on a flat tilted bow of half a turn in 30 frames, turning upright and growing out
 *      of the light. Stays for 11, then goes in a straight line through the middle for 30,
 *      slowly at first, without shrinking. Its blow is at frame 56, with sparks, the hits, a
 *      dark moment and the damage.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x004802BE ff7 RunKnight12 */
void RunKnight12(void)
{
    PointWork *thisKnight;
    int bentShare;
    int share;
    EffectTask *taskNow;
    int time;
    int distance;
    int oneAngle;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight12WorkReady & 1)) {
        knight12WorkReady |= 1;
        knight12Work = (EffectScratchVector *)GetScratchpad(0);
    }
    thisKnight = (PointWork *)taskNow->valueC;
    if (taskNow->frame) {
        DrawKnight(thisKnight);
    } else {
        StartKnightTrail(thisKnight, 71, (int)knight12Trail);
    }
    if (!battlePaused) {
        if (taskNow->frame == 56) {
            StartKnightSparks(thisKnight);
            ForEachTarget(knightsTargetMask, 0, 0, (int)ShowKnight12Hit);
            StartEffectTask((int)FlashKnightHit);
            ShowKnightDamage();
        }
        time = taskNow->frame;
        if (time < 30) {
            if (!time) {
                thisKnight->facingMode = 1;
                thisKnight->originX = 0;
                thisKnight->originY = 0;
                thisKnight->originZ = 0x3a98;
            }
            share = (time << 12) / 30;
            bentShare = EaseKnightsShare(share, -752);
            oneAngle = bentShare * 0x800 >> 12;
            distance = (0 * oneAngle >> 12) + 0x1388;
            thisKnight->turnZ = (bentShare * -0x400 >> 12) + 0x400;
            thisKnight->turnX = thisKnight->turnZ;
            bentShare = EaseKnightsShare(share, -752);
            thisKnight->size = (bentShare * 0xff8 >> 12) + 8;
            thisKnight->lightShare = 0x1000 - bentShare;
        } else {
            time -= 30;
            if (time < 11) {
                if (!time) {
                    thisKnight->facingMode = 2;
                    thisKnight->originX = 0 - thisKnight->placeX;
                    thisKnight->originY = 0 - thisKnight->placeY;
                    thisKnight->originZ = 0x3a98 - thisKnight->placeZ;
                    thisKnight->turnZ = 0;
                    thisKnight->turnX = 0;
                    thisKnight->size = 0x1000;
                    thisKnight->lightShare = 0;
                }
                oneAngle = 0x800;
                distance = 0x1388;
            } else {
                time -= 11;
                if (time < 30) {
                    share = (time << 12) / 30;
                    bentShare = EaseKnightsShare(share, -0x3f0);
                    oneAngle = (0 * oneAngle >> 12) + 0x800;
                    distance = (bentShare * -0x3a98 >> 12) + 0x1388;
                } else {
                    taskNow->state = 0xffff;
                    return;
                }
            }
        }
        PsxRotMatrixYXZ((EffectScratchVector *)knight12BowTurn, (PsxMatrix *)((int)knight12Work + 24));
        knight12Work->x = PsxCos(oneAngle) * distance >> 12;
        knight12Work->y = PsxSin(oneAngle) * distance >> 12;
        knight12Work->z = 0;
        knight12Work->scaleZ = 0x1000;
        knight12Work->scaleX = 0x1000;
        knight12Work->scaleY = 0x800;
        PsxScaleMatrix((PsxMatrix *)((int)knight12Work + 24), (ScaleWork *)((int)knight12Work + 8));
        PsxApplyMatrixSV((PsxMatrix *)((int)knight12Work + 24), knight12Work, (PointWork *)knight12Work);
        thisKnight->placeX = knight12Work->x;
        thisKnight->placeY = knight12Work->y;
        thisKnight->placeZ = knight12Work->z + 0x3a98;
        AdvanceKnight(thisKnight);
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Shows the blow of the twelfth knight on one target.
 * HOW: Starts the model HIT2 twice, a quarter of a turn apart, at the middle part of the
 *      target.
 * Entry: the number of the target.
 * Exit: nothing; two tasks are started. */
/* @implements 0x0048066E ff7 ShowKnight12Hit */
void ShowKnight12Hit(int target)
{
    int place[2];

    knight12HitSettingsA = GetDrawingOfSet(5, knightsDrawings);
    knight12HitSettingsB = GetDrawingOfSet(5, knightsDrawings);
    GetKnightsTargetPartPlace(target, battleActorStates[target].centerPart, (PointWork *)place);
    StartKnightHitModel((int)&knight12HitSettingsA, (PointWork *)place);
    StartKnightHitModel((int)&knight12HitSettingsB, (PointWork *)place);
}

/* WHAT IT DOES: Leads the thirteenth knight: it comes, strikes and goes.
 * HOW: Rises out of the light far in front of the targets in 48 frames. Then its animation
 *      stands still for 18, in which two glints appear, and runs on for 54 with the stroke of
 *      the sword: a flash of the whole screen at frame 110, and the rings, the sparks and the
 *      damage at 112.
 * Entry: none; reads the running effect task, whose valueC holds the record of the knight.
 * Exit: nothing. */
/* @implements 0x004806E6 ff7 RunKnight13 */
void RunKnight13(void)
{
    PointWork *thisKnight;
    int theShare;
    EffectTask *task;
    int phaseFrame;
    int unused[2];

    task = &effectTasks[currentEffectTask];
    thisKnight = (PointWork *)task->valueC;
    if (task->frame) {
        DrawKnight(thisKnight);
    } else {
        StartKnightTrail(thisKnight, 120, (int)knight13Trail);
    }
    if (!battlePaused) {
        if (task->frame == 110) {
            StartEffectTask((int)RunKnight13Flash);
        }
        if (task->frame == 112) {
            ForEachTarget(knightsTargetMask, 0, 0, (int)ShowKnight13Hit);
            StartKnightSparks(thisKnight);
            ShowKnightDamage();
        }
        phaseFrame = task->frame;
        if (phaseFrame < 48) {
            if (!phaseFrame) {
                thisKnight->placeX = 0;
                thisKnight->placeZ = 0xec78;
                thisKnight->originY = 0x800;
            }
            theShare = (phaseFrame << 12) / 48;
            theShare = EaseKnightsShare(theShare, 384);
            thisKnight->placeY = (theShare * -0x2ee0 >> 12) + 0x2710;
            thisKnight->lightShare = 0x1000 - theShare;
            thisKnight->size = theShare;
        } else {
            phaseFrame -= 48;
            if (phaseFrame < 18) {
                if (!phaseFrame) {
                    thisKnight->placeY = 0xf830;
                    thisKnight->lightShare = 0;
                    thisKnight->size = 0x1000;
                }
                if (phaseFrame == 5) {
                    StartEffectTask((int)RunKnight13Glints);
                }
            } else {
                phaseFrame -= 18;
                if (phaseFrame < 54) {
                } else {
                    task->state = 0xffff;
                    return;
                }
            }
        }
        if (task->frame < 48 || task->frame >= 66) {
            AdvanceKnight(thisKnight);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the flash of the last knight's stroke in the middle of the screen.
 * HOW: The model HIT3 grows for four frames, stays for four and gets twelve times as wide in 15.
 *      The screen turns white over four frames near the end, and the white goes again over five.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004808B6 ff7 RunKnight13Flash */
void RunKnight13Flash(void)
{
    int theShare;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    phaseFrame = task->frame;
    if (phaseFrame < 4) {
        theShare = (phaseFrame << 12) / 4;
        knight13FlashDepth = theShare * 512 >> 12;
        knight13FlashHeight = knight13FlashDepth;
        knight13FlashWidth = knight13FlashHeight;
    } else {
        phaseFrame -= 4;
        if (phaseFrame < 4) {
            knight13FlashDepth = 512;
            knight13FlashHeight = knight13FlashDepth;
            knight13FlashWidth = knight13FlashHeight;
        } else {
            phaseFrame -= 4;
            if (phaseFrame < 15) {
                theShare = (phaseFrame << 12) / 15;
                theShare = EaseKnightsShare(theShare, 0x3ff);
                knight13FlashWidth = (theShare * 0x1600 >> 12) + 512;
                knight13FlashDepth = 512;
                knight13FlashHeight = knight13FlashDepth;
                if (phaseFrame == 11) {
                    FadeScreenToWhite(4);
                }
            } else {
                FadeScreenFromWhite(5);
                task->state = 0xffff;
                return;
            }
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&knight13FlashWidth);
    PsxSetTransMatrix((PsxMatrixNode *)&knight13FlashWidth);
    knight13FlashModel = GetDrawingOfSet(6, knightsDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knight13FlashModel, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Shows the blow of the thirteenth knight on one target.
 * HOW: Starts the model RING1 at the middle part of the target.
 * Entry: the number of the target.
 * Exit: nothing; a task is started. */
/* @implements 0x00480A59 ff7 ShowKnight13Hit */
void ShowKnight13Hit(int target)
{
    int place[2];

    knight13HitSettings = GetDrawingOfSet(10, knightsDrawings);
    GetKnightsTargetPartPlace(target, battleActorStates[target].centerPart, (PointWork *)place);
    StartKnightHitModel((int)&knight13HitSettings, (PointWork *)place);
}

/* WHAT IT DOES: Draws the two glints before the last knight's stroke.
 * HOW: Two circles at fixed points beside each other grow for five frames to a quarter of their
 *      size, then get very wide and flat in 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00480AAA ff7 RunKnight13Glints */
void RunKnight13Glints(void)
{
    int bentShare;
    int share;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (!(knight13GlintWorkReady & 1)) {
        knight13GlintWorkReady |= 1;
        knight13GlintWork = (EffectScratchWork *)GetScratchpad(0);
    }
    time = taskNow->frame;
    if (time < 5) {
        share = (time << 12) / 5;
        bentShare = EaseKnightsShare(share, 496);
        knight13GlintDepth = bentShare * 0x400 >> 12;
        knight13GlintHeight = knight13GlintDepth;
        knight13GlintWidth = knight13GlintHeight;
    } else {
        time -= 5;
        if (time < 20) {
            share = (time << 12) / 20;
            bentShare = EaseKnightsShare(share, -496);
            knight13GlintWidth = (bentShare * 0x7c00 >> 12) + 0x400;
            bentShare = EaseKnightsShare(share, 0x4ff);
            knight13GlintHeight = (bentShare * -0x400 >> 12) + 0x400;
        } else {
            taskNow->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)knightsViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)knightsViewMatrix);
    PsxRotTrans((EffectScratchVector *)knight13GlintPlaceA, (EffectScratchWork *)((int)knight13GlintWork + 18), (int *)((int)knight13GlintWork + 60));
    PsxRotTrans((EffectScratchVector *)knight13GlintPlaceB, (EffectScratchWork *)((int)knight13GlintWork + 48), (int *)((int)knight13GlintWork + 60));
    PsxSetRotMatrix((PsxTurnMatrix *)&knight13GlintWidth);
    PsxSetTransMatrix((PsxMatrixNode *)knight13GlintWork);
    knight13GlintModel = GetDrawingOfSet(1, knightsDrawings);
    SetNextModelMode(2, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knight13GlintModel, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    PsxSetTransMatrix((PsxMatrixNode *)((int)knight13GlintWork + 30));
    SetNextModelMode(2, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knight13GlintModel, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Starts the first two tunnels of the flight through the backdrop.
 * HOW: Starts both and ends its own task at once.
 * Entry: nothing.
 * Exit: nothing; the task that called it is ended. */
/* @implements 0x00480D01 ff7 StartKnightsFlight1 */
void StartKnightsFlight1(void)
{
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    StartKnightsTunnel((int)knightsTunnel1);
    StartKnightsTunnel((int)knightsTunnel2);
    *taskState = 0xffff;
}

/* WHAT IT DOES: Starts one tunnel the camera flies through.
 * HOW: The settings are kept in the field for the level of the task.
 * Entry: the settings of the tunnel.
 * Exit: nothing; a task is started. */
/* @implements 0x00480D3D ff7 StartKnightsTunnel */
void StartKnightsTunnel(int settings)
{
    FadeEffectTask *task;

    task = (FadeEffectTask *)&effectTasks[StartEffectTask((int)RunKnightsTunnel)];
    task->level = settings;
}

/* A colour, copied whole. */
struct ColorWord {
    u8 r;
    u8 g;
    u8 b;
    u8 code;
};

/* WHAT IT DOES: Fades a tunnel in, holds it and fades it out while it turns and moves past the
 *      camera.
 * HOW: The three phases have their lengths in the record of the tunnel. The colour is blended
 *      from and to black, or copied whole while it is held, and then set as the far colour that
 *      the model is painted with. The angles move on by their speed every frame, and the tunnel
 *      moves on by its own. The middle of the picture is put at 160, 46 while it is drawn.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the task is ended or its frame count goes up. */
/* @implements 0x00480D69 ff7 RunKnightsTunnel */
void RunKnightsTunnel(void)
{
    int share;
    KnightsTunnel *tunnel;
    FadeEffectTask *taskNow;
    int time;

    taskNow = (FadeEffectTask *)&effectTasks[currentEffectTask];
    if (!(knightsTunnelWorkReady & 1)) {
        knightsTunnelWorkReady |= 1;
        knightsTunnelWork = (ColourBytes *)GetScratchpad(0);
    }
    tunnel = (KnightsTunnel *)taskNow->level;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)tunnel + 4), (PsxMatrix *)((int)knightsTunnelWork + 12));
    PsxScaleMatrix((PsxMatrix *)((int)knightsTunnelWork + 12), (ScaleWork *)((int)tunnel + 20));
    time = taskNow->frame;
    if (time < tunnel->fadeInFrames) {
        share = (time << 12) / tunnel->fadeInFrames;
        PsxSetFarColour(0, 0, 0);
        PsxDpqColour((ColourBytes *)tunnel, 0x1000 - share, knightsTunnelWork);
    } else {
        time -= tunnel->fadeInFrames;
        if (time < tunnel->holdFrames) {
            *(ColorWord *)knightsTunnelWork = *(ColorWord *)tunnel;
        } else {
            time -= tunnel->holdFrames;
            if (time < tunnel->fadeOutFrames) {
                share = (time << 12) / tunnel->fadeOutFrames;
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)tunnel, share, knightsTunnelWork);
            } else {
                taskNow->state = 0xffff;
                return;
            }
        }
    }
    knightsTunnelWork->matrixX = 0;
    knightsTunnelWork->matrixY = 0;
    knightsTunnelWork->matrixZ = 256;
    PsxSetFarColour(knightsTunnelWork->red, knightsTunnelWork->green, knightsTunnelWork->blue);
    PsxReadGeomOffset((int *)((int)knightsTunnelWork + 44), (int *)((int)knightsTunnelWork + 48));
    PsxSetGeomOffset(160, 46);
    DrawKnightsTunnel((PsxMatrix *)((int)knightsTunnelWork + 12), taskNow->frame * tunnel->speed + tunnel->startShift, tunnel->startDepth, tunnel->pieceCount, tunnel->kind);
    PsxSetGeomOffset(knightsTunnelWork->savedCentreX, knightsTunnelWork->savedCentreY);
    if (!battlePaused) {
        tunnel->turnX += tunnel->turnStepX;
        tunnel->turnY += tunnel->turnStepY;
        tunnel->turnZ += tunnel->turnStepZ;
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Draws the pieces of a tunnel one behind the other.
 * HOW: The shift is taken within two lengths of a piece, 4924. In its second half and for every
 *      other piece the texture is upside down, so that the pieces fit together. All are drawn
 *      with the same matrix; a shift of 2462 for each piece is handed to the drawing routine,
 *      where nothing reads it. The distance of the picture is 256 while it draws. Which packet
 *      memory is used depends on the kind and on how many pieces were drawn in this frame. The
 *      shift of the texture is set to 0 before each piece, whatever it was.
 * Entry: the matrix of the tunnel, how far it has moved, where the first piece begins, how many
 *        pieces there are, and the kind: 0, 1 or another number.
 * Exit: nothing; the pieces are drawn. */
/* @implements 0x00481006 ff7 DrawKnightsTunnel */
void DrawKnightsTunnel(PsxMatrix *tunnelMatrix, int travel, int startDepth, int pieceCount, int kind)
{
    int pieceShift;
    int theDrawMatrix[9];
    int i;
    KnightsTunnelSecondRequest *secondRequest;
    int theSavedDistance;
    ModelDrawRequest *request;

    switch (kind) {
    case 0:
        request = (ModelDrawRequest *)knightsTunnelRequest0;
        secondRequest = (KnightsTunnelSecondRequest *)knightsTunnelSecondRequest0;
        break;
    case 1:
        request = (ModelDrawRequest *)knightsTunnelRequest1;
        secondRequest = (KnightsTunnelSecondRequest *)knightsTunnelSecondRequest1;
        break;
    default:
        request = (ModelDrawRequest *)knightsTunnelRequest2;
        secondRequest = (KnightsTunnelSecondRequest *)knightsTunnelSecondRequest2;
    }
    pieceShift = travel % 0x133c;
    if (pieceShift < 0x99e) {
        request->flags &= ~0x200;
        request->textureScroll = request->textureScroll & 0xff;
        secondRequest->flags &= ~0x200;
        secondRequest->textureScroll = secondRequest->textureScroll & 0xff;
    } else {
        pieceShift -= 0x99e;
        request->flags |= 0x200;
        request->textureScroll = request->textureScroll & 0xff | 0x200;
        secondRequest->flags |= 0x200;
        secondRequest->textureScroll = secondRequest->textureScroll & 0xff | 0x200;
    }
    knightsTunnelPieceY = 0;
    knightsTunnelPieceX = knightsTunnelPieceY;
    knightsTunnelPieceZ = pieceShift + startDepth;
    knightsTunnelPieceShift = 0.0f;
    theSavedDistance = PsxReadGeomScreen();
    PsxSetGeomScreen(256);
    PsxCompMatrix(tunnelMatrix, knightsTunnelPieceMatrix, (PsxMatrixNode *)theDrawMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)theDrawMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)theDrawMatrix);
    for (i = 0; i < pieceCount; i++) {
        request->model = GetDrawingOfSet(2, knightsDrawings);
        SetNextModelVector(0, 0, *(int *)&knightsTunnelPieceShift);
        SetNextModelMode(2, 0x3f7fbe77);
        if (request->flags & 0x200) {
            SetNextModelTextureMirror(2, 0x3f7b0000);
        } else {
            SetNextModelTextureMirror(1, 0);
        }
        request->textureScroll = 0;
        if (kind < 2) {
            if (knightsTunnelPieceCount >= 2) {
                battlePacketPointer = DrawEffectModel(request, battleOrderingTable + 0x4068, 0, battlePacketPointer);
            } else {
                battlePacketPointer = DrawEffectModel(request, battleOrderingTable + 0x4068, 0, battlePacketPointer);
            }
        } else if (knightsTunnelPieceCount >= 2) {
            battlePacketPointer = DrawEffectModel(request, battleOrderingTable + 0x4068, 0, battlePacketPointer);
        } else {
            knightsPacketPointer = DrawEffectModel(request, battleOrderingTable + 0x4068, 0, knightsPacketPointer);
        }
        request->flags ^= 0x200;
        request->textureScroll ^= 0x200;
        secondRequest->flags ^= 0x200;
        secondRequest->textureScroll ^= 0x200;
        knightsTunnelPieceShift += 2462.0f;
        knightsTunnelPieceCount++;
    }
    PsxSetGeomScreen(theSavedDistance);
}

/* WHAT IT DOES: Starts two more tunnels of the flight, which replace the first ones.
 * HOW: Starts both and ends its own task at once; the first ones fade out meanwhile.
 * Entry: nothing.
 * Exit: nothing; the task that called it is ended. */
/* @implements 0x0048132F ff7 StartKnightsFlight2 */
void StartKnightsFlight2(void)
{
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    StartKnightsTunnel((int)knightsTunnel3);
    StartKnightsTunnel((int)knightsTunnel4);
    *taskState = 0xffff;
}

/* WHAT IT DOES: Starts the next tunnel of the flight and the rays that run to its middle.
 * HOW: Starts both and ends its own task at once.
 * Entry: nothing.
 * Exit: nothing; the task that called it is ended. */
/* @implements 0x0048136B ff7 StartKnightsFlight3 */
void StartKnightsFlight3(void)
{
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    StartKnightsTunnel((int)knightsTunnel5);
    StartEffectTask((int)StartKnightsInwardRays);
    *taskState = 0xffff;
}

/* WHAT IT DOES: Sends rays of light to the middle of the screen.
 * HOW: The number a frame grows to four in 30 frames, stays for 56 and goes back to none in 37;
 *      parts of a ray are kept for the next frame. Each starts at a random angle, 300 to 499
 *      from the middle.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x004813A7 ff7 StartKnightsInwardRays */
void StartKnightsInwardRays(void)
{
    int distanceRandom;
    MovingEffectTask *ray;
    int rate;
    int share;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    time = taskNow->frame;
    if (time < 30) {
        share = (time << 12) / 30;
        rate = share * 0x400 >> 12;
    } else {
        time -= 30;
        if (time < 56) {
            share = (time << 12) / 56;
            rate = 0x400;
        } else {
            time -= 56;
            if (time < 37) {
                share = (time << 12) / 37;
                rate = (share * -0x400 >> 12) + 0x400;
            } else {
                taskNow->state = 0xffff;
                return;
            }
        }
    }
    knightsInwardRayBudget += rate;
    while (knightsInwardRayBudget >= 256) {
        ray = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKnightsInwardRay)];
        if (0) {
            distanceRandom = 500;
        } else {
            distanceRandom = rand() % 200 + 300;
        }
        ray->stepX = *(u16 *)&distanceRandom;
        ray->stepY = -ray->stepX / 10;
        ray->stepZ = rand() & 0xfff;
        knightsInwardRayBudget -= 256;
    }
    taskNow->frame++;
}

/* WHAT IT DOES: Moves one ray of light to the middle of the screen.
 * HOW: Goes the whole way in ten frames and gets shorter on it. It lies in the view of the
 *      camera at the depth 512.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0048152D ff7 RunKnightsInwardRay */
void RunKnightsInwardRay(void)
{
    int rayDistance;
    int share;
    MovingEffectTask *thisRay;

    thisRay = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(knightsInwardRayWorkReady & 1)) {
        knightsInwardRayWorkReady |= 1;
        knightsInwardRayWork = (EffectScratchVector *)GetScratchpad(0);
    }
    knightsInwardRayWork->x = 0;
    knightsInwardRayWork->y = 0;
    knightsInwardRayWork->z = thisRay->stepZ;
    PsxRotMatrixYXZ(knightsInwardRayWork, (PsxMatrix *)((int)knightsInwardRayWork + 24));
    share = (thisRay->frame << 12) / 10;
    share = EaseKnightsShare(share, 0x4e0);
    rayDistance = thisRay->stepX * (0x1000 - share) >> 12;
    knightsInwardRayWork->farMatrixX = 0 - (rayDistance * PsxSin(thisRay->stepZ) >> 12);
    knightsInwardRayWork->farMatrixY = rayDistance * PsxCos(thisRay->stepZ) >> 12;
    knightsInwardRayWork->farMatrixZ = 512;
    knightsInwardRayWork->scaleX = 32;
    knightsInwardRayWork->scaleY = (0x1000 - share) * 256 >> 12;
    knightsInwardRayWork->scaleZ = 0;
    PsxScaleMatrix((PsxMatrix *)((int)knightsInwardRayWork + 24), (ScaleWork *)((int)knightsInwardRayWork + 8));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)knightsInwardRayWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)knightsInwardRayWork + 24));
    knightsInwardRayModel = GetDrawingOfSet(0, knightsDrawings);
    SetNextModelMode(2, 0x3f7f3b64);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knightsInwardRayModel, battleOrderingTable + 0x4064, 0, battlePacketPointer);
    if (!battlePaused) {
        thisRay->frame++;
        if (thisRay->frame >= 10) {
            thisRay->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the moving background picture of the flight and 37 frames later a tunnel
 *      in front of it.
 * HOW: Gives the picture its three lengths: 37 frames to get light, 115 to stay and 108 to get
 *      dark.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x00481736 ff7 StartKnightsFlight4 */
void StartKnightsFlight4(void)
{
    EffectTask *backdrop;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            backdrop = &effectTasks[StartEffectTask((int)RunKnightsBackdrop)];
            backdrop->x = 37;
            backdrop->y = 115;
            backdrop->z = 108;
        } else if (task->frame == 37) {
            StartKnightsTunnel((int)knightsTunnel6);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the background picture of the flight, which moves to the right.
 * HOW: Its brightness goes up, stays and goes down in the three lengths of the task. Three
 *      copies 256 apart cover the screen while the picture moves by 4 a frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004817D7 ff7 RunKnightsBackdrop */
void RunKnightsBackdrop(void)
{
    int theShare;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    phaseFrame = task->frame;
    if (phaseFrame < task->x) {
        theShare = (phaseFrame << 12) / task->x;
        knightsBackdropBlue = theShare * 128 >> 12;
        knightsBackdropGreen = knightsBackdropBlue;
        knightsBackdropRed = knightsBackdropGreen;
    } else {
        phaseFrame -= task->x;
        if (phaseFrame < task->y) {
            knightsBackdropBlue = 128;
            knightsBackdropGreen = knightsBackdropBlue;
            knightsBackdropRed = knightsBackdropGreen;
        } else {
            phaseFrame -= task->y;
            if (phaseFrame < task->z) {
                theShare = (phaseFrame << 12) / task->z;
                knightsBackdropBlue = (theShare * -128 >> 12) + 128;
                knightsBackdropGreen = knightsBackdropBlue;
                knightsBackdropRed = knightsBackdropGreen;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    knightsBackdropSettings = knightsBackdropShift - 256;
    battlePacketPointer = DrawKnightsBackdropPiece((KnightsBackdropSettings *)&knightsBackdropSettings, (PsxTexturedPacket *)(battleOrderingTable + 0x406c), (int)battlePacketPointer);
    knightsBackdropSettings += 256;
    battlePacketPointer = DrawKnightsBackdropPiece((KnightsBackdropSettings *)&knightsBackdropSettings, (PsxTexturedPacket *)(battleOrderingTable + 0x406c), (int)battlePacketPointer);
    knightsBackdropSettings += 256;
    battlePacketPointer = DrawKnightsBackdropPiece((KnightsBackdropSettings *)&knightsBackdropSettings, (PsxTexturedPacket *)(battleOrderingTable + 0x406c), (int)battlePacketPointer);
    if (!battlePaused) {
        knightsBackdropShift = (u8)(knightsBackdropShift + 4);
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one copy of the background picture.
 * HOW: Fills in a packet for a sprite and draws it at once, far behind all else. The same
 *      packet is then drawn again at the height 256 with 76 lines, which covers the lower part
 *      of the screen.
 * Entry: the settings of the picture, the place in the depth table, and the packet memory,
 *        which is not used.
 * Exit: the second value, the place in the depth table; the callers put it into the packet
 *        pointer. */
/* @implements 0x004819BE ff7 DrawKnightsBackdropPiece */
PsxTexturedPacket *DrawKnightsBackdropPiece(KnightsBackdropSettings *settings, PsxTexturedPacket *depthEntry, int packetMemory)
{
    PsxSpritePacket *packet;

    packet = (PsxSpritePacket *)GetPrimitiveBuffer();
    packet->tag = 0x4000000;
    packet->colour = settings->colour;
    packet->position = settings->position;
    packet->u = settings->u;
    packet->v = settings->v;
    packet->palette = settings->palette;
    packet->size = settings->size;
    *(u8 *)((char *)packet + 7) |= 2;
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(18, knightsDrawings));
    SetPrimitiveDepth(0.999f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)packet);
    *(s16 *)((char *)packet + 10) = 256;
    *(s16 *)((char *)packet + 18) = 76;
    *(u8 *)((char *)packet + 7) |= 2;
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(18, knightsDrawings));
    SetPrimitiveDepth(0.999f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)packet);
    return depthEntry;
}

/* WHAT IT DOES: Starts the light in the middle, a tunnel and the first glowing ball of the
 *      flight.
 * HOW: The ball gets its record and its place, 512 in front of the camera; the light is started
 *      without values.
 * Entry: nothing.
 * Exit: nothing; the task that called it is ended. */
/* @implements 0x00481ACA ff7 StartKnightsFlight5 */
void StartKnightsFlight5(void)
{
    EffectTask *ball;
    int light;
    s16 *thisTaskState;

    thisTaskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    light = StartEffectTask((int)RunKnightsLight) * 32 + (int)&effectTasks[0].state;
    StartKnightsTunnel((int)knightsTunnel7);
    ball = &effectTasks[StartEffectTask((int)RunKnightsBall)];
    ball->valueC = (int)knightsBall1;
    ball->x = 0;
    ball->y = 0xffb6;
    ball->z = 512;
    *thisTaskState = 0xffff;
}

/* WHAT IT DOES: Draws a glowing ball in front of the camera, which fades in, stays, fades out
 *      and turns.
 * HOW: The record holds the turn, the turn per frame, the three lengths and which of two models
 *      is drawn. The size is three sixteenths.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00481B58 ff7 RunKnightsBall */
void RunKnightsBall(void)
{
    int theShare;
    PointWork *ball;
    EffectTask *ballTask;
    int phaseFrame;

    ballTask = &effectTasks[currentEffectTask];
    ball = (PointWork *)ballTask->valueC;
    if (!(knightsBallWorkReady & 1)) {
        knightsBallWorkReady |= 1;
        knightsBallWork = (ScaleWork *)GetScratchpad(0);
    }
    if (!ball->thirdExtra) {
        knightsBallModelA = GetDrawingOfSet(12, knightsDrawings);
        knightsBallRequest = (ModelDrawRequest *)&knightsBallModelA;
    } else {
        knightsBallModelB = GetDrawingOfSet(14, knightsDrawings);
        knightsBallRequest = (ModelDrawRequest *)&knightsBallModelB;
    }
    phaseFrame = ballTask->frame;
    if (phaseFrame < ball->thirdX) {
        theShare = (phaseFrame << 12) / ball->thirdX;
        knightsBallRequest->fade = 0x1000 - theShare;
    } else {
        phaseFrame -= ball->thirdX;
        if (phaseFrame < ball->thirdY) {
            knightsBallRequest->fade = 0;
        } else {
            phaseFrame -= ball->thirdY;
            if (phaseFrame < ball->thirdZ) {
                theShare = (phaseFrame << 12) / ball->thirdZ;
                knightsBallRequest->fade = theShare;
            } else {
                ballTask->state = 0xffff;
                return;
            }
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)ball, (PsxMatrix *)((int)knightsBallWork + 16));
    knightsBallWork->scaleZ = 768;
    knightsBallWork->scaleY = 768;
    knightsBallWork->scaleX = 768;
    PsxScaleMatrix((PsxMatrix *)((int)knightsBallWork + 16), knightsBallWork);
    knightsBallWork->transX = ballTask->x;
    knightsBallWork->transY = ballTask->y;
    knightsBallWork->transZ = ballTask->z;
    PsxSetRotMatrix((PsxTurnMatrix *)((int)knightsBallWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)knightsBallWork + 16));
    PsxSetFarColour(0, 0, 0);
    SetNextModelMode(2, 0x3f7fbe77);
    battlePacketPointer = DrawEffectModel(knightsBallRequest, battleOrderingTable + 0x4068, 0, battlePacketPointer);
    if (!battlePaused) {
        ball->x += ball->secondX;
        ball->y += ball->secondY;
        ball->z += ball->secondZ;
        ballTask->frame++;
    }
}

/* WHAT IT DOES: Draws the beating light in the middle of the flight.
 * HOW: Fades in over 36 frames, stays for 329 and fades out over 30. It grows a little, and
 *      swells and shrinks every 15 frames, more and more. The model SENKOU turns about three
 *      axes; a circle of the same size that does not turn is drawn behind it.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00481DEC ff7 RunKnightsLight */
void RunKnightsLight(void)
{
    int beatSize;
    int beat;
    int share;
    EffectTask *lightTask;
    int time;
    int size;

    lightTask = &effectTasks[currentEffectTask];
    if (!(knightsLightWorkReady & 1)) {
        knightsLightWorkReady |= 1;
        knightsLightWork = (EffectScratchVector *)GetScratchpad(0);
    }
    time = lightTask->frame;
    if (time < 36) {
        share = (time << 12) / 36;
        knightsLightFade = 0x1000 - share;
        size = 64;
    } else {
        time -= 36;
        if (time < 359) {
            share = (time << 12) / 359;
            size = (share * 16 >> 12) + 64;
            beat = (PsxSin((time % 15 << 12) / 15) + 0x1000) / 2;
            beatSize = (beat * 0x1800 >> 12) + 0x800;
            size = size * (((beatSize - 0x1000) * share >> 12) + 0x1000) >> 12;
            if (time < 329) {
                knightsLightFade = 0;
            } else {
                share = (time - 329 << 12) / 30;
                knightsLightFade = share;
            }
        } else {
            lightTask->state = 0xffff;
            return;
        }
    }
    knightsLightWork->x = lightTask->frame * 128;
    knightsLightWork->y = lightTask->frame * 64;
    knightsLightWork->z = lightTask->frame * 32;
    PsxRotMatrixYXZ(knightsLightWork, (PsxMatrix *)((int)knightsLightWork + 24));
    knightsLightWork->farMatrixX = 0;
    knightsLightWork->farMatrixY = 0;
    knightsLightWork->farMatrixZ = 512;
    knightsLightWork->scaleZ = size;
    knightsLightWork->scaleY = size;
    knightsLightWork->scaleX = size;
    PsxScaleMatrix((PsxMatrix *)((int)knightsLightWork + 24), (ScaleWork *)((int)knightsLightWork + 8));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)knightsLightWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)knightsLightWork + 24));
    PsxSetFarColour(0, 0, 0);
    knightsLightModel = GetDrawingOfSet(11, knightsDrawings);
    SetNextModelMode(2, 0x3f7f3b64);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knightsLightModel, battleOrderingTable + 0x4064, 0, battlePacketPointer);
    knightsLightWork->z = 0;
    knightsLightWork->y = 0;
    knightsLightWork->x = 0;
    PsxRotMatrixYXZ(knightsLightWork, (PsxMatrix *)((int)knightsLightWork + 24));
    PsxScaleMatrix((PsxMatrix *)((int)knightsLightWork + 24), (ScaleWork *)((int)knightsLightWork + 8));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)knightsLightWork + 24));
    knightsLightModel = GetDrawingOfSet(1, knightsDrawings);
    SetNextModelMode(2, 0x3f7eb852);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knightsLightModel, battleOrderingTable + 0x4060, 0, battlePacketPointer);
    if (!battlePaused) {
        lightTask->frame++;
    }
}

/* WHAT IT DOES: Starts the second glowing ball of the flight.
 * HOW: Gives it its record and the same place as the first one.
 * Entry: nothing.
 * Exit: nothing; the task that called it is ended. */
/* @implements 0x00482150 ff7 StartKnightsFlight6 */
void StartKnightsFlight6(void)
{
    EffectTask *ball;
    int unused;
    s16 *thisTaskState;

    thisTaskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    ball = &effectTasks[StartEffectTask((int)RunKnightsBall)];
    ball->valueC = (int)knightsBall2;
    ball->x = 0;
    ball->y = 0xffb6;
    ball->z = 512;
    *thisTaskState = 0xffff;
}

/* WHAT IT DOES: Starts the rays that run from the middle of the screen outwards.
 * HOW: Starts the task that sends them and ends its own.
 * Entry: nothing.
 * Exit: nothing; the task that called it is ended. */
/* @implements 0x004821B5 ff7 StartKnightsFlight7 */
void StartKnightsFlight7(void)
{
    int theRays;
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    theRays = StartEffectTask((int)StartKnightsOutwardRays) * 32 + (int)&effectTasks[0].state;
    *taskState = 0xffff;
}

/* WHAT IT DOES: Sends rays of light from the middle of the screen outwards.
 * HOW: The number a frame grows to three in 57 frames, stays for 132 and goes back to none in
 *      15; parts of a ray are kept for the next frame. Each gets a random angle and ends 300 to
 *      499 from the middle.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x004821F5 ff7 StartKnightsOutwardRays */
void StartKnightsOutwardRays(void)
{
    int distanceRandom;
    MovingEffectTask *ray;
    int rate;
    int share;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    time = taskNow->frame;
    if (time < 57) {
        share = (time << 12) / 57;
        rate = share * 768 >> 12;
    } else {
        time -= 57;
        if (time < 132) {
            rate = 768;
        } else {
            time -= 132;
            if (time < 15) {
                share = (time << 12) / 15;
                rate = (share * -768 >> 12) + 768;
            } else {
                taskNow->state = 0xffff;
                return;
            }
        }
    }
    knightsOutwardRayBudget += rate;
    while (knightsOutwardRayBudget >= 256) {
        ray = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKnightsOutwardRay)];
        if (0) {
            distanceRandom = 500;
        } else {
            distanceRandom = rand() % 200 + 300;
        }
        ray->stepX = *(u16 *)&distanceRandom;
        ray->stepZ = rand() & 0xfff;
        knightsOutwardRayBudget -= 256;
    }
    taskNow->frame++;
}

/* WHAT IT DOES: Moves one ray of light from the middle of the screen outwards.
 * HOW: Goes the whole way in ten frames, faster and faster, and gets longer on it. It lies in
 *      the view of the camera at the depth 512.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00482354 ff7 RunKnightsOutwardRay */
void RunKnightsOutwardRay(void)
{
    int rayDistance;
    int share;
    MovingEffectTask *thisRay;

    thisRay = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(knightsOutwardRayWorkReady & 1)) {
        knightsOutwardRayWorkReady |= 1;
        knightsOutwardRayWork = (EffectScratchVector *)GetScratchpad(0);
    }
    knightsOutwardRayWork->x = 0;
    knightsOutwardRayWork->y = 0;
    knightsOutwardRayWork->z = thisRay->stepZ;
    PsxRotMatrixYXZ(knightsOutwardRayWork, (PsxMatrix *)((int)knightsOutwardRayWork + 24));
    share = (thisRay->frame << 12) / 10;
    share = EaseKnightsShare(share, -0x4e0);
    rayDistance = thisRay->stepX * share >> 12;
    knightsOutwardRayWork->farMatrixX = 0 - (rayDistance * PsxSin(thisRay->stepZ) >> 12);
    knightsOutwardRayWork->farMatrixY = rayDistance * PsxCos(thisRay->stepZ) >> 12;
    knightsOutwardRayWork->farMatrixZ = 512;
    knightsOutwardRayWork->scaleX = 32;
    knightsOutwardRayWork->scaleY = share * 256 >> 12;
    knightsOutwardRayWork->scaleZ = 0;
    PsxScaleMatrix((PsxMatrix *)((int)knightsOutwardRayWork + 24), (ScaleWork *)((int)knightsOutwardRayWork + 8));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)knightsOutwardRayWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)knightsOutwardRayWork + 24));
    knightsOutwardRayModel = GetDrawingOfSet(0, knightsDrawings);
    SetNextModelMode(2, 0x3f7f3b64);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&knightsOutwardRayModel, battleOrderingTable + 0x4064, 0, battlePacketPointer);
    if (!battlePaused) {
        thisRay->frame++;
        if (thisRay->frame >= 10) {
            thisRay->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the half ball in front of the stage when it is shown again, and lets it
 *      break.
 * HOW: The first frame builds the pieces. For 30 frames they stand and get thinner one after
 *      the other from the bottom up. Then they fly off for 45 frames, with new random turns,
 *      while a light over the whole view goes from half to none. The packets and the depth
 *      table are in a memory of its own with two halves that take turns.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00482550 ff7 RunKnightsShell */
void RunKnightsShell(void)
{
    int myShare;
    int actor;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    if (!(knightsShellWorkReady & 1)) {
        knightsShellWorkReady |= 1;
        knightsShellWork = (EffectScratchVector *)GetScratchpad(0);
    }
    knightsViewLightX = battleViewX;
    knightsViewLightColours[0].x = knightsViewLightX;
    knightsViewLightY = battleViewY;
    knightsViewLightColours[0].y = knightsViewLightY;
    knightsViewLightWidth = battleViewWidth;
    knightsViewLightColours[0].width = knightsViewLightWidth;
    knightsViewLightHeight = battleViewHeight;
    knightsViewLightColours[0].height = knightsViewLightHeight;
    if (!task->frame) {
        BuildKnightsShell((int *)knightsShellModel);
    }
    for (actor = 0; actor < 10; actor++) {
        if (knightsShownMask & 1 << actor && (battleActorStates[actor].displayFlags & 0x80 && !(knightsSavedFlags[actor] & 0x46))) {
            battlePacketPointer = KnightsShellTargetHook(actor, knightsShellDepthTables + (knightsShellHalf << 14), 12, battlePacketPointer);
        }
    }
    knightsShellWork->x = 0;
    knightsShellWork->y = 0x400;
    knightsShellWork->z = 0;
    PsxRotMatrixYXZ(knightsShellWork, (PsxMatrix *)((int)knightsShellWork + 24));
    knightsShellWork->farMatrixZ = 0;
    knightsShellWork->farMatrixX = 0;
    knightsShellWork->farMatrixY = -0x7d0;
    PsxCompMatrix((PsxMatrix *)knightsViewMatrix, (char *)((int)knightsShellWork + 24), (PsxMatrixNode *)((int)knightsShellWork + 24));
    phaseFrame = task->frame;
    if (phaseFrame < 30) {
        ThinKnightsShell((PsxMatrix *)((int)knightsShellWork + 24), task->frame);
        knightsViewLightColours[knightsShellHalf].colour = 0x62808080;
    } else {
        phaseFrame -= 30;
        if (phaseFrame < 45) {
            if (!phaseFrame) {
                for (actor = 0; actor < 273; actor++) {
                    knightsShellPieces[actor].turnStepX = rand() % 512 - 256;
                    knightsShellPieces[actor].turnStepY = rand() % 512 - 256;
                    knightsShellPieces[actor].turnStepZ = rand() % 512 - 256;
                }
            }
            myShare = (phaseFrame << 12) / 45;
            ScatterKnightsShell((PsxMatrix *)((int)knightsShellWork + 24), phaseFrame, 0x1000);
            *(u8 *)((char *)knightsViewLightColours + knightsShellHalf * 16 + 2) = (0x1000 - myShare) * 128 >> 12;
            *(u8 *)((char *)knightsViewLightColours + knightsShellHalf * 16 + 1) = *(u8 *)((char *)knightsViewLightColours + knightsShellHalf * 16 + 2);
            *(u8 *)((char *)knightsViewLightColours + knightsShellHalf * 16) = *(u8 *)((char *)knightsViewLightColours + knightsShellHalf * 16 + 1);
            if (phaseFrame == 44) {
                task->state = 0xffff;
            }
        }
    }
    knightsShellRequest = (int)knightsShellModel;
    battlePacketPointer = (PsxTexturedPacket *)DrawKnightsShellPieces(&knightsShellRequest, knightsShellDepthTables + (knightsShellHalf << 14) + 0x3ff8, 0, (int)battlePacketPointer, knightsShellMatrices, knightsShellColours);
    DrawPsxPrimitive((PsxPacket *)(knightsShellHalf * 16 + (int)knightsViewLights));
    knightsShellHalf ^= 1;
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the triangles of the broken half ball, each with a matrix and a colour of
 *      its own.
 * HOW: The corners are taken from the middle of the triangle, so that it turns about itself.
 *      Triangles that lie outside or show their back are left out. The numbers of the corners
 *      of the next triangle are read before the present one is drawn.
 * Entry: the request with the model, the place in the depth table, a value and the packet
 *        memory, which are not used, the matrices and the colours.
 * Exit: the packet that was filled last. */
/* @implements 0x0048293E ff7 DrawKnightsShellPieces */
PsxTexturedQuad *DrawKnightsShellPieces(int *request, int depthEntry, int depthShift, int packetMemory, PsxTurnMatrix *pieceMatrix, int *pieceColour)
{
    int theDepth[2];
    int i;
    KnightsShellDrawnFace *thisFace;
    int ownProjectionFlags;
    int facing;
    int count;
    PsxShortVector *thisCorner2;
    int modelData;
    int thisUnused;
    PsxTexturedQuad *theTriangle;
    PsxShortVector *corner1Used;
    int unused;
    PsxShortVector *corner0;

    if (!(knightsShellDrawWorkReady & 1)) {
        knightsShellDrawWorkReady |= 1;
        knightsShellDrawWork = GetScratchpad(192);
    }
    modelData = *request + 4;
    thisFace = (KnightsShellDrawnFace *)(modelData + *(int *)*request);
    theTriangle = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = thisFace->corner0;
    *(int *)&thisFace += 4;
    corner0 = (PsxShortVector *)(modelData + thisFace->corner0);
    corner1Used = (PsxShortVector *)(modelData + thisFace->corner1);
    thisCorner2 = (PsxShortVector *)(modelData + thisFace->corner2);
    for (i = 0; i < count; i++) {
        knightsShellDrawWork->centerX = (corner0->x + corner1Used->x + thisCorner2->x) / 3;
        knightsShellDrawWork->centerY = (corner0->y + corner1Used->y + thisCorner2->y) / 3;
        knightsShellDrawWork->centerZ = (corner0->z + corner1Used->z + thisCorner2->z) / 3;
        knightsShellDrawWork->corner0X = corner0->x - knightsShellDrawWork->centerX;
        knightsShellDrawWork->corner0Y = corner0->y - knightsShellDrawWork->centerY;
        knightsShellDrawWork->corner0Z = corner0->z - knightsShellDrawWork->centerZ;
        knightsShellDrawWork->corner1X = corner1Used->x - knightsShellDrawWork->centerX;
        knightsShellDrawWork->corner1Y = corner1Used->y - knightsShellDrawWork->centerY;
        knightsShellDrawWork->corner1Z = corner1Used->z - knightsShellDrawWork->centerZ;
        knightsShellDrawWork->corner2X = thisCorner2->x - knightsShellDrawWork->centerX;
        knightsShellDrawWork->corner2Y = thisCorner2->y - knightsShellDrawWork->centerY;
        knightsShellDrawWork->corner2Z = thisCorner2->z - knightsShellDrawWork->centerZ;
        PsxSetRotMatrix(pieceMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)pieceMatrix);
        *(int *)&pieceMatrix += 30;
        UpdateGteMatrices();
        GteLoadVertices(knightsShellDrawWork, (TracedPoint *)((int)knightsShellDrawWork + 8), (TracedPoint *)((int)knightsShellDrawWork + 16));
        GteTransformTriangle();
        corner0 = (PsxShortVector *)(modelData + thisFace->nextCorner0);
        corner1Used = (PsxShortVector *)(modelData + thisFace->nextCorner1);
        thisCorner2 = (PsxShortVector *)(modelData + thisFace->nextCorner2);
        GteStoreFlag(&ownProjectionFlags);
        if (!(ownProjectionFlags & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing > 0) {
                theTriangle->tag = 0x4000000;
                GteStoreAverageDepth(theDepth);
                theTriangle->colour = *pieceColour;
                DrawPsxPrimitive((PsxPacket *)theTriangle);
            }
        }
        pieceColour++;
        *(int *)&thisFace += 16;
    }
    return theTriangle;
}

/* WHAT IT DOES: Does nothing; it is called for each target that is shown while the half ball is
 *      there.
 * HOW: Hands the packet pointer back as it came. The other values are not used.
 * Entry: the actor, the place in the depth table, a shift and the packet pointer.
 * Exit: the packet pointer. */
/* @implements 0x00482C5D ff7 KnightsShellTargetHook */
PsxTexturedPacket *KnightsShellTargetHook(int actor, int depthEntry, int depthShift, PsxTexturedPacket *packets)
{
    return packets;
}

/* WHAT IT DOES: Prepares the pieces of the half ball that breaks.
 * HOW: Shares the memory out: the pieces, then their matrices, their colours and the depth
 *      tables. For each triangle it works out the middle, a speed of 1000 to 1499 away from its
 *      face, when it begins to move by its height, a random turn and how fast it gets thinner.
 *      All start white.
 * Entry: the model, or 0 to share out the memory only.
 * Exit: nothing; the pieces are ready. */
/* @implements 0x00482C65 ff7 BuildKnightsShell */
void BuildKnightsShell(int *model)
{
    int theThinRandom;
    int randomSpeed;
    KnightsShellPiece *myPiece;
    int curUnused;
    int faceIndex;
    KnightsShellFace *triangle;
    int curSpeed;
    int theFaceCount;
    int normalXUsed;
    int normalYHere;
    int normalZ;
    int theUnused;
    int sideBX;
    int secondSideYUsed;
    int sideBZ;
    int unused;
    int myFirstSideX;
    int sideAY;
    int theFirstSideZ;
    int unusedUsed[2];
    PsxShortVector *corner2;
    int model_data_kept;
    PsxShortVector *secondCorner;
    PsxShortVector *corner0;

    knightsShellPieces = (KnightsShellPiece *)knightsShellMemory;
    knightsShellMatrices = (PsxTurnMatrix *)((int)knightsShellPieces + 0x2aa8);
    knightsShellColours = (int *)((int)knightsShellMatrices + 0x1ffe);
    knightsShellDepthTables = (int)knightsShellColours + 0x444;
    if (model) {
        model_data_kept = (int)model + 4;
        triangle = (KnightsShellFace *)(model_data_kept + *model);
    }
    myPiece = knightsShellPieces;
    if (model) {
        theFaceCount = triangle->corner0;
        *(int *)&triangle += 4;
        for (faceIndex = 0; faceIndex < theFaceCount; faceIndex++) {
            corner0 = (PsxShortVector *)(model_data_kept + triangle->corner0);
            secondCorner = (PsxShortVector *)(model_data_kept + triangle->corner1);
            corner2 = (PsxShortVector *)(model_data_kept + triangle->corner2);
            myPiece->x = (corner0->x + secondCorner->x + corner2->x) / 3;
            myPiece->y = (corner0->y + secondCorner->y + corner2->y) / 3;
            myPiece->z = (corner0->z + secondCorner->z + corner2->z) / 3;
            myFirstSideX = corner0->x - secondCorner->x;
            sideAY = corner0->y - secondCorner->y;
            theFirstSideZ = corner0->z - secondCorner->z;
            sideBX = secondCorner->x - corner2->x;
            secondSideYUsed = secondCorner->y - corner2->y;
            sideBZ = secondCorner->z - corner2->z;
            PsxOuterProduct0((EffectScratchWork *)&myFirstSideX, (EffectScratchWork *)&sideBX, (EffectScratchWork *)&normalXUsed);
            while (normalXUsed < -0x4000 || (normalXUsed > 0x4000 || (normalYHere < -0x4000 || (normalYHere > 0x4000 || (normalZ < -0x4000 || normalZ > 0x4000))))) {
                normalXUsed >>= 1;
                normalYHere >>= 1;
                normalZ >>= 1;
            }
            PsxVectorNormal((EffectScratchWork *)&normalXUsed, (EffectScratchWork *)&normalXUsed);
            if (0) {
                randomSpeed = 0x5dc;
            } else {
                randomSpeed = rand() % 500 + 1000;
            }
            curSpeed = randomSpeed;
            myPiece->stepX = normalXUsed * curSpeed >> 12;
            myPiece->stepY = normalYHere * curSpeed >> 12;
            myPiece->stepZ = normalZ * curSpeed >> 12;
            myPiece->startFrame = 25 - (myPiece->y + 0x300c) * 25 / 0x6018;
            myPiece->turnX = 0;
            myPiece->turnY = 0;
            myPiece->turnZ = 0;
            myPiece->turnStepX = rand() % 16 - 8;
            myPiece->turnStepY = rand() % 16 - 8;
            myPiece->turnStepZ = rand() % 16 - 8;
            myPiece->thickness = 0x1000;
            if (0) {
                theThinRandom = 24;
            } else {
                theThinRandom = rand() % 20 + 4;
            }
            myPiece->thinStep = *(u16 *)&theThinRandom;
            myPiece++;
            triangle += 2;
            knightsShellColours[faceIndex] = 0x22ffffff;
        }
    }
}

/* WHAT IT DOES: Lets the pieces of the half ball turn a little and get thinner, and works out
 *      their matrices.
 * HOW: Each piece moves for five frames, beginning at its own frame. Its size along z goes down
 *      by its own step.
 * Entry: the matrix of the half ball and the frame.
 * Exit: nothing; the matrices are filled in. */
/* @implements 0x00482FD6 ff7 ThinKnightsShell */
void ThinKnightsShell(PsxMatrix *shellMatrix, int frame)
{
    int unused;
    PsxTurnMatrix *pieceMatrix;
    KnightsShellPiece *piece;
    int pieceIndex;
    int unusedNow;

    if (!(knightsShellThinWorkReady & 1)) {
        knightsShellThinWorkReady |= 1;
        knightsShellThinWork = (ScaleWork *)GetScratchpad(192);
    }
    piece = knightsShellPieces;
    pieceMatrix = knightsShellMatrices;
    for (pieceIndex = 0; pieceIndex < 273; pieceIndex++) {
        if (!battlePaused && (piece->startFrame >= frame && piece->startFrame < frame + 5)) {
            piece->turnX += piece->turnStepX;
            piece->turnY += piece->turnStepY;
            piece->turnZ += piece->turnStepZ;
            piece->thickness -= piece->thinStep;
        }
        PsxRotMatrix((EffectScratchVector *)((int)piece + 24), (PsxTurnMatrix *)((int)knightsShellThinWork + 16));
        knightsShellThinWork->transX = piece->x;
        knightsShellThinWork->transY = piece->y;
        knightsShellThinWork->transZ = piece->z;
        knightsShellThinWork->scaleY = 0x1000;
        knightsShellThinWork->scaleX = 0x1000;
        knightsShellThinWork->scaleZ = piece->thickness;
        PsxScaleMatrix((PsxMatrix *)((int)knightsShellThinWork + 16), knightsShellThinWork);
        PsxCompMatrix(shellMatrix, (char *)((int)knightsShellThinWork + 16), (PsxMatrixNode *)pieceMatrix);
        piece++;
        *(int *)&pieceMatrix += 30;
    }
}

/* WHAT IT DOES: Lets the pieces of the half ball fly off, and works out their matrices.
 * HOW: The highest pieces begin first. The speed loses a sixteenth a frame and gains a little
 *      upwards, the piece turns, and its colour goes to black in 30 frames. The size that got
 *      smaller before along z is used along x here.
 * Entry: the matrix of the half ball, the frame of this part and the size.
 * Exit: nothing; matrices and colours are filled in. */
/* @implements 0x00483173 ff7 ScatterKnightsShell */
void ScatterKnightsShell(PsxMatrix *shellMatrix, int frame, int size)
{
    int curPieceFrame;
    PsxTurnMatrix *curPieceMatrix;
    KnightsShellPiece *shellPiece;
    int i;
    int brightness;
    int unused;

    if (!(knightsShellScatterWorkReady & 1)) {
        knightsShellScatterWorkReady |= 1;
        knightsShellScatterWork = (ScaleWork *)GetScratchpad(192);
    }
    shellPiece = knightsShellPieces;
    curPieceMatrix = knightsShellMatrices;
    for (i = 0; i < 273; i++) {
        if (!battlePaused && 25 - shellPiece->startFrame < frame) {
            shellPiece->x += shellPiece->stepX;
            shellPiece->y += shellPiece->stepY;
            shellPiece->z += shellPiece->stepZ;
            shellPiece->stepX = shellPiece->stepX * 0xf00 >> 12;
            shellPiece->stepY = (shellPiece->stepY * 0xf00 >> 12) - 10;
            shellPiece->stepZ = shellPiece->stepZ * 0xf00 >> 12;
            shellPiece->turnX += shellPiece->turnStepX;
            shellPiece->turnY += shellPiece->turnStepY;
            shellPiece->turnZ += shellPiece->turnStepZ;
            curPieceFrame = frame - (25 - shellPiece->startFrame);
            if (curPieceFrame < 30) {
                brightness = 255 - curPieceFrame * 256 / 30;
                brightness = brightness | 0x22000000 | brightness * 256 | brightness << 16;
            } else {
                brightness = 0x22000000;
            }
            knightsShellColours[i] = brightness;
        }
        PsxRotMatrix((EffectScratchVector *)((int)shellPiece + 24), (PsxTurnMatrix *)((int)knightsShellScatterWork + 16));
        knightsShellScatterWork->transX = shellPiece->x;
        knightsShellScatterWork->transY = shellPiece->y;
        knightsShellScatterWork->transZ = shellPiece->z;
        knightsShellScatterWork->scaleX = shellPiece->thickness * size >> 12;
        knightsShellScatterWork->scaleY = size;
        knightsShellScatterWork->scaleZ = size;
        PsxScaleMatrix((PsxMatrix *)((int)knightsShellScatterWork + 16), knightsShellScatterWork);
        PsxCompMatrix(shellMatrix, (char *)((int)knightsShellScatterWork + 16), (PsxMatrixNode *)curPieceMatrix);
        shellPiece++;
        *(int *)&curPieceMatrix += 30;
    }
}

/* WHAT IT DOES: Starts a task that plays a sound of the summon after some frames.
 * HOW: The last two values are not used.
 * Entry: the number of frames, the number of the sound and two values.
 * Exit: nothing; a task is started. */
/* @implements 0x004833EC ff7 StartKnightsDelayedSound */
void StartKnightsDelayedSound(int delay, s16 sound, int thirdValue, int fourthValue)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunKnightsDelayedSound)];
    task->state = delay;
    task->x = sound;
}

/* WHAT IT DOES: Plays a sound when its frame has come.
 * HOW: The state of the task holds the frame until then.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the task is ended after the sound. */
/* @implements 0x00483424 ff7 RunKnightsDelayedSound */
void RunKnightsDelayedSound(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == task->state) {
            PlayEffectSound(34, 64, task->x);
            task->state = 0xffff;
        }
        task->frame++;
    }
}
