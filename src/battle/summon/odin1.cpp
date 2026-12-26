#include "game.h"

/* WHAT IT DOES: Loads the drawings of this summon: 12 models and sprites from the folder
 *      SUMMON/odin1.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0. The sounds of the summon are loaded as well.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004A09B0 ff7 LoadOdinLanceDrawings */
void LoadOdinLanceDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !odinLanceDrawings) {
        fileCount = 12;
        files = odinLanceFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SUMMON/odin1", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&odinLanceDrawings, (void *)drawResources);
        LoadSoundSets(odinLanceSounds);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of the summon Odin in the form in which he
 *      throws his lance.
 * HOW: Clears the turn and the matrix of the scene, the view matrix and the matrix of the
 *      lance, gives the lance a half turn about x to begin with, and starts the scene.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x004A0A51 ff7 StartOdinLanceSummon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartOdinLanceSummon(int targetMask, int actor)
{
    odinLanceSceneTurnZ = 0;
    odinLanceSceneTurnY = odinLanceSceneTurnZ;
    odinLanceSceneTurn = odinLanceSceneTurnY;
    memset(odinLanceSceneMatrix, 0, 30);
    memset(odinLanceViewMatrix, 0, 30);
    memset(&odinLanceMatrix, 0, 30);
    odinLanceMatrix = 0x1000;
    odinLanceMatrixZ = 0xf000;
    odinLanceMatrixY = odinLanceMatrixZ;
    StartOdinLanceScene(targetMask, actor);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the scene and the camera of Odin's lance.
 * HOW: The attack has one target, the first of the mask. The scene has its middle 3400 units
 *      from the target on the actor's side, and is turned round when the actor has the larger
 *      z. The two layers of the sky are set to their closed state. One of two camera scripts is
 *      taken at random. Bit 8 of the stage's hide flags is set.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing; the tasks run. */
/* @implements 0x004A0ADD ff7 StartOdinLanceScene */
void StartOdinLanceScene(int targetMask, int actor)
{
    DrawingList *oneSkyLayer;
    int newTask;
    int target;
    s16 targetX;
    s16 targetZ;

    battlePacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadOdinLanceDrawings();
    for (target = 0; target < 10; target++) {
        if (targetMask & 1 << target) {
            odinLanceTarget = target;
            break;
        }
    }
    GetActorBonePosition(odinLanceTarget, battleActorStates[odinLanceTarget].centerPart, (PointWork *)&targetX);
    if (targetZ > battleActorStates[actor].z) {
        odinLanceSceneZ = targetZ - 0xd48;
    } else {
        odinLanceSceneTurnY = 0x800;
        odinLanceSceneZ = targetZ + 0xd48;
    }
    odinLanceSceneX = targetX;
    PsxRotMatrixYXZ((EffectScratchVector *)&odinLanceSceneTurn, (PsxMatrix *)odinLanceSceneMatrix);
    PrepareOdinLanceSkyShifts((int *)odinLanceSkyClosedA, (OdinLanceOpenPoint *)odinLanceSkyOpenA, (OdinLancePointShift *)odinLanceSkyShiftsA);
    PrepareOdinLanceSkyShifts((int *)odinLanceSkyClosedB, (OdinLanceOpenPoint *)odinLanceSkyOpenB, (OdinLancePointShift *)odinLanceSkyShiftsB);
    odinLanceSkyOpening = 0;
    oneSkyLayer = GetDrawingOfSet(0, odinLanceDrawings);
    if (oneSkyLayer) {
        ForEachVertexWithNormal((int)PlaceOdinLanceSkyPoint, (DrawnPolygonSet *)oneSkyLayer->contents);
    }
    oneSkyLayer = GetDrawingOfSet(1, odinLanceDrawings);
    if (oneSkyLayer) {
        ForEachVertexWithNormal((int)PlaceOdinLanceSkyPointB, (DrawnPolygonSet *)oneSkyLayer->contents);
    }
    newTask = StartEffectTask((int)RunOdinLanceScene) * 32 + (int)&effectTasks[0].state;
    *(Block8 *)((char *)newTask + 4) = *(Block8 *)&targetX;
    if (rand() & 0x100) {
        StartOdinLanceCamera((int)odinLanceCameraScriptA, (int)odinLanceSceneMatrix, actor);
    } else {
        StartOdinLanceCamera((int)odinLanceCameraScriptB, (int)odinLanceSceneMatrix, actor);
    }
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Gives one point of the first layer of the sky its place while the sky opens.
 * HOW: The place is the open one with a part of the way back to the closed one; the part is
 *      what is left of the progress.
 * Entry: the number of the point, a value that is not used, and the place to fill.
 * Exit: nothing; the three floats are set. */
/* @implements 0x004A0CB5 ff7 PlaceOdinLanceSkyPoint */
void PlaceOdinLanceSkyPoint(int pointNumber, int normal, FloatVector *placeOut)
{
    int unused;
    PsxShortVector *openPoint;
    int closedShare;
    PsxShortVector *pointShift;

    openPoint = (PsxShortVector *)((int)odinLanceSkyOpenA + pointNumber * 8);
    pointShift = (PsxShortVector *)((int)odinLanceSkyShiftsA + pointNumber * 8);
    closedShare = 0x1000 - odinLanceSkyOpening;
    placeOut->x = (float)(openPoint->x + (pointShift->x * closedShare >> 12));
    placeOut->y = (float)(openPoint->y + (pointShift->y * closedShare >> 12));
    placeOut->z = (float)(openPoint->z + (pointShift->z * closedShare >> 12));
}

/* WHAT IT DOES: Gives one point of the second layer of the sky its place while the sky opens.
 * HOW: The same as for the first layer, with the points of the second one.
 * Entry: the number of the point, a value that is not used, and the place to fill.
 * Exit: nothing; the three floats are set. */
/* @implements 0x004A0D4D ff7 PlaceOdinLanceSkyPointB */
void PlaceOdinLanceSkyPointB(int pointNumber, int normal, FloatVector *placeOut)
{
    int unused;
    PsxShortVector *openPoint;
    int closedShare;
    PsxShortVector *pointShift;

    openPoint = (PsxShortVector *)((int)odinLanceSkyOpenB + pointNumber * 8);
    pointShift = (PsxShortVector *)((int)odinLanceSkyShiftsB + pointNumber * 8);
    closedShare = 0x1000 - odinLanceSkyOpening;
    placeOut->x = (float)(openPoint->x + (pointShift->x * closedShare >> 12));
    placeOut->y = (float)(openPoint->y + (pointShift->y * closedShare >> 12));
    placeOut->z = (float)(openPoint->z + (pointShift->z * closedShare >> 12));
}

/* WHAT IT DOES: Works out the way of every point of a sky layer from its open to its closed
 *      place.
 * HOW: The closed points have their size in bytes before them; a point takes 8 bytes.
 * Entry: the closed points, the open points and the ways to fill.
 * Exit: nothing; the ways are set. */
/* @implements 0x004A0DE5 ff7 PrepareOdinLanceSkyShifts */
void PrepareOdinLanceSkyShifts(int *closedPoints, OdinLanceOpenPoint *openPoints, OdinLancePointShift *shifts)
{
    int index;
    int pointCount;
    OdinLanceClosedPoint *closedPointHere;

    pointCount = *closedPoints / 8;
    closedPointHere = (OdinLanceClosedPoint *)((int)closedPoints + 4);
    for (index = 0; index < pointCount; index++) {
        shifts->x = closedPointHere->x - openPoints->x;
        shifts->y = closedPointHere->y - openPoints->y;
        shifts->z = closedPointHere->z - openPoints->z;
        closedPointHere++;
        openPoints++;
        shifts++;
    }
}

/* WHAT IT DOES: Starts the task that moves the camera of Odin's lance by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names no actor.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x004A0E82 ff7 StartOdinLanceCamera */
void StartOdinLanceCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunOdinLanceCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of Odin's
 *      lance.
 * HOW: Eye and target each have a record with a command that runs for some frames. When one has
 *      no frames left, words are read from the script; bit 0x40 of a command is for the eye. 0
 *      waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance to the other
 *      point changes evenly, 4 goes there with a steady pull, 5 goes there along an ease curve,
 *      6 hangs the point on an actor and a part of its body, 7 lets go of it, 8 leaves the
 *      camera alone for some frames; any other word ends the task. Then both points move on by
 *      a frame. The places are carried through the matrix of the scene; a point that hangs on
 *      an actor is only turned by it and then added to the actor's place. Without a matrix the
 *      places are used as they are.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; cameraEye and cameraTarget are set. */
/* @implements 0x004A0EC2 ff7 RunOdinLanceCamera */
void RunOdinLanceCamera(void)
{
    s16 word;
    int curUnused[66];
    PsxShortVector *otherEnd;
    int notUsed;
    EffectScratchVector *place;
    int side;
    int projectionFlags;
    ScriptedEffectTask *cameraTask;
    EffectScratchWork *thisWide;
    int progress;

    cameraTask = (ScriptedEffectTask *)&effectTasks[currentEffectTask];
    place = (EffectScratchVector *)GetScratchpad(0);
    otherEnd = (PsxShortVector *)((int)place + 8);
    thisWide = (EffectScratchWork *)((int)otherEnd + 8);
    if (!battlePaused) {
        if (!cameraTask->frame) {
            odinLanceCameraEyeCommandFrames = 0;
            odinLanceCameraTargetCommandFrames = 0;
            odinLanceCameraEyeActor = 0xffff;
            odinLanceCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!odinLanceCameraEyeCommandFrames || !odinLanceCameraTargetCommandFrames) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                odinLanceMovingPoint = (OdinLanceCameraPoint *)&odinLanceCameraEye;
                odinLanceOtherPoint = (OdinLanceCameraPoint *)&odinLanceCameraTarget;
            } else {
                odinLanceMovingPoint = (OdinLanceCameraPoint *)&odinLanceCameraTarget;
                odinLanceOtherPoint = (OdinLanceCameraPoint *)&odinLanceCameraEye;
            }
            odinLanceMovingPoint->command = word & ~0xc0;
            switch ((u32)odinLanceMovingPoint->command) {
            case 0:
                odinLanceMovingPoint->framesLeft = ReadOdinLanceCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                odinLanceMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                odinLanceMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                odinLanceMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                odinLanceMovingPoint->framesLeft = ReadOdinLanceCameraFrames((int *)((int)cameraTask + 12));
                odinLanceMovingPoint->stepX = (*cameraTask->script - odinLanceMovingPoint->x) / odinLanceMovingPoint->framesLeft;
                cameraTask->script++;
                odinLanceMovingPoint->stepY = (*cameraTask->script - odinLanceMovingPoint->y) / odinLanceMovingPoint->framesLeft;
                cameraTask->script++;
                odinLanceMovingPoint->stepZ = (*cameraTask->script - odinLanceMovingPoint->z) / odinLanceMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = odinLanceOtherPoint->x - odinLanceMovingPoint->x;
                place->y = odinLanceOtherPoint->y - odinLanceMovingPoint->y;
                place->z = odinLanceOtherPoint->z - odinLanceMovingPoint->z;
                odinLanceMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)odinLanceMovingPoint + 24) = *(Block8 *)((char *)odinLanceMovingPoint + 16);
                odinLanceMovingPoint->framesLeft = ReadOdinLanceCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                odinLanceMovingPoint->stepX = (place->x - odinLanceMovingPoint->x) / odinLanceMovingPoint->framesLeft;
                odinLanceMovingPoint->stepY = (place->y - odinLanceMovingPoint->y) / odinLanceMovingPoint->framesLeft;
                odinLanceMovingPoint->stepZ = (place->z - odinLanceMovingPoint->z) / odinLanceMovingPoint->framesLeft;
                switch (odinLanceOtherPoint->command) {
                case 2:
                    otherEnd->x = odinLanceOtherPoint->x + odinLanceOtherPoint->stepX * odinLanceOtherPoint->framesLeft;
                    otherEnd->y = odinLanceOtherPoint->y + odinLanceOtherPoint->stepY * odinLanceOtherPoint->framesLeft;
                    otherEnd->z = odinLanceOtherPoint->z + odinLanceOtherPoint->stepZ * odinLanceOtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = odinLanceOtherPoint->x;
                    otherEnd->y = odinLanceOtherPoint->y;
                    otherEnd->z = odinLanceOtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                odinLanceMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - odinLanceMovingPoint->progress) / odinLanceMovingPoint->framesLeft;
                break;
            case 4:
                odinLanceMovingPoint->framesLeft = ReadOdinLanceCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - odinLanceMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - odinLanceMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - odinLanceMovingPoint->z;
                cameraTask->script++;
                odinLanceMovingPoint->baseX = (place->x - odinLanceMovingPoint->stepX * odinLanceMovingPoint->framesLeft) * 2 / (odinLanceMovingPoint->framesLeft * odinLanceMovingPoint->framesLeft);
                odinLanceMovingPoint->baseY = (place->y - odinLanceMovingPoint->stepY * odinLanceMovingPoint->framesLeft) * 2 / (odinLanceMovingPoint->framesLeft * odinLanceMovingPoint->framesLeft);
                odinLanceMovingPoint->baseZ = (place->z - odinLanceMovingPoint->stepZ * odinLanceMovingPoint->framesLeft) * 2 / (odinLanceMovingPoint->framesLeft * odinLanceMovingPoint->framesLeft);
                break;
            case 5:
                odinLanceMovingPoint->framesLeft = ReadOdinLanceCameraFrames((int *)((int)cameraTask + 12));
                odinLanceMovingPoint->easeCurve = *cameraTask->script;
                cameraTask->script++;
                odinLanceMovingPoint->progress = 0;
                odinLanceMovingPoint->progressStep = 0x1000 / odinLanceMovingPoint->framesLeft;
                odinLanceMovingPoint->baseX = odinLanceMovingPoint->x;
                odinLanceMovingPoint->baseY = odinLanceMovingPoint->y;
                odinLanceMovingPoint->baseZ = odinLanceMovingPoint->z;
                odinLanceMovingPoint->stepX = *cameraTask->script - odinLanceMovingPoint->x;
                cameraTask->script++;
                odinLanceMovingPoint->stepY = *cameraTask->script - odinLanceMovingPoint->y;
                cameraTask->script++;
                odinLanceMovingPoint->stepZ = *cameraTask->script - odinLanceMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(odinLanceMovingPoint->actor = *cameraTask->script++)) {
                    odinLanceMovingPoint->actor = cameraTask->actorOrPage;
                }
                odinLanceMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                odinLanceMovingPoint->actor = 0xffff;
                break;
            case 8:
                odinLanceMovingPoint->framesLeft = ReadOdinLanceCameraFrames((int *)((int)cameraTask + 12));
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        odinLanceMovingPoint = (OdinLanceCameraPoint *)&odinLanceCameraEye;
        odinLanceOtherPoint = (OdinLanceCameraPoint *)&odinLanceCameraTarget;
        for (side = 0; side < 2; side++) {
            switch ((u32)odinLanceMovingPoint->command) {
            case 0:
                break;
            case 4:
                odinLanceMovingPoint->stepX += odinLanceMovingPoint->baseX;
                odinLanceMovingPoint->stepY += odinLanceMovingPoint->baseY;
                odinLanceMovingPoint->stepZ += odinLanceMovingPoint->baseZ;
            case 2:
                odinLanceMovingPoint->x += odinLanceMovingPoint->stepX;
                odinLanceMovingPoint->y += odinLanceMovingPoint->stepY;
                odinLanceMovingPoint->z += odinLanceMovingPoint->stepZ;
                break;
            case 3:
                odinLanceMovingPoint->baseX += odinLanceMovingPoint->stepX;
                odinLanceMovingPoint->baseY += odinLanceMovingPoint->stepY;
                odinLanceMovingPoint->baseZ += odinLanceMovingPoint->stepZ;
                odinLanceMovingPoint->progress += odinLanceMovingPoint->progressStep;
                thisWide->x = odinLanceOtherPoint->x - odinLanceMovingPoint->baseX;
                thisWide->y = odinLanceOtherPoint->y - odinLanceMovingPoint->baseY;
                thisWide->z = odinLanceOtherPoint->z - odinLanceMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                odinLanceMovingPoint->x = odinLanceOtherPoint->x - (place->x * odinLanceMovingPoint->progress >> 12);
                odinLanceMovingPoint->y = odinLanceOtherPoint->y - (place->y * odinLanceMovingPoint->progress >> 12);
                odinLanceMovingPoint->z = odinLanceOtherPoint->z - (place->z * odinLanceMovingPoint->progress >> 12);
                break;
            case 5:
                odinLanceMovingPoint->progress += odinLanceMovingPoint->progressStep;
                progress = odinLanceMovingPoint->progress;
                progress = EaseOdinLanceMove(progress, odinLanceMovingPoint->easeCurve);
                odinLanceMovingPoint->x = odinLanceMovingPoint->baseX + (odinLanceMovingPoint->stepX * progress >> 12);
                odinLanceMovingPoint->y = odinLanceMovingPoint->baseY + (odinLanceMovingPoint->stepY * progress >> 12);
                odinLanceMovingPoint->z = odinLanceMovingPoint->baseZ + (odinLanceMovingPoint->stepZ * progress >> 12);
            }
            odinLanceMovingPoint->framesLeft--;
            odinLanceMovingPoint = (OdinLanceCameraPoint *)&odinLanceCameraTarget;
            odinLanceOtherPoint = (OdinLanceCameraPoint *)&odinLanceCameraEye;
        }
    }
    if (!battlePaused) {
        if (cameraTask->parentMatrix) {
            if (odinLanceCameraEye != 8) {
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                if (odinLanceCameraEyeActor == -1) {
                    PsxRotTrans((EffectScratchVector *)&odinLanceCameraEyeX, thisWide, &projectionFlags);
                    cameraEyeX = thisWide->x;
                    cameraEyeY = thisWide->y;
                    cameraEyeZ = thisWide->z;
                } else {
                    PsxApplyRotMatrix((EffectScratchVector *)&odinLanceCameraEyeX, thisWide);
                    if (odinLanceCameraEyeBone != -1) {
                        GetActorBonePosition(odinLanceCameraEyeActor, odinLanceCameraEyeBone, (PointWork *)place);
                    } else {
                        place->x = battleActorStates[odinLanceCameraEyeActor].x;
                        place->y = battleActorStates[odinLanceCameraEyeActor].y;
                        place->z = battleActorStates[odinLanceCameraEyeActor].z;
                    }
                    cameraEyeX = thisWide->x + place->x;
                    cameraEyeY = thisWide->y + place->y;
                    cameraEyeZ = thisWide->z + place->z;
                    PsxSetRotMatrix(cameraTask->parentMatrix);
                    PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                }
            }
            if (odinLanceCameraTarget != 8) {
                if (odinLanceCameraTargetActor == -1) {
                    PsxRotTrans((EffectScratchVector *)&odinLanceCameraTargetX, thisWide, &projectionFlags);
                    cameraTargetX = thisWide->x;
                    cameraTargetY = thisWide->y;
                    cameraTargetZ = thisWide->z;
                } else {
                    PsxApplyRotMatrix((EffectScratchVector *)&odinLanceCameraTargetX, thisWide);
                    if (odinLanceCameraTargetBone != -1) {
                        GetActorBonePosition(odinLanceCameraTargetActor, odinLanceCameraTargetBone, (PointWork *)place);
                    } else {
                        place->x = battleActorStates[odinLanceCameraTargetActor].x;
                        place->y = battleActorStates[odinLanceCameraTargetActor].y;
                        place->z = battleActorStates[odinLanceCameraTargetActor].z;
                    }
                    cameraTargetX = thisWide->x + place->x;
                    cameraTargetY = thisWide->y + place->y;
                    cameraTargetZ = thisWide->z + place->z;
                }
            }
        } else {
            if (odinLanceCameraEye != 8) {
                *(int *)&cameraEyeX = odinLanceCameraEyeX;
                *(int *)&cameraEyeZ = odinLanceCameraEyeZ;
            }
            if (odinLanceCameraTarget != 8) {
                *(int *)&cameraTargetX = odinLanceCameraTargetX;
                *(int *)&cameraTargetZ = odinLanceCameraTargetZ;
            }
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table the effect can fill; the table is
 *      not filled here.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x004A1DF3 ff7 ReadOdinLanceCameraFrames */
s16 ReadOdinLanceCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = odinLanceScriptFrames[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress of 0 to 0x1000 into one that speeds up or slows down.
 * HOW: The high byte of the curve says how often a quarter of a sine wave is put on it:
 *      positive slows down at the end, negative is done from the other end and slows down at
 *      the start. The low byte mixes the bent progress with the even one, in 256ths.
 * Entry: the progress and the curve.
 * Exit: the bent progress. */
/* @implements 0x004A1E2D ff7 EaseOdinLanceMove */
int EaseOdinLanceMove(int progress, int curve)
{
    int evenProgress;
    int thePasses;
    int pass;

    evenProgress = progress;
    thePasses = curve >> 8;
    if (thePasses > 0) {
        for (pass = 0; pass < thePasses; pass++) {
            progress = PsxSin(progress / 4);
        }
    } else {
        progress = 0x1000 - progress;
        for (pass = 0; pass < -thePasses; pass++) {
            progress = PsxSin(progress / 4);
        }
        progress = 0x1000 - progress;
    }
    thePasses = curve & 0xff;
    progress = progress * thePasses + evenProgress * (256 - thePasses) >> 8;
    return progress;
}

/* WHAT IT DOES: Runs the summon Odin with the lance frame by frame: rain and lightning, Odin
 *      comes riding, throws his lance up into the sky, the sky opens and the lance falls on the
 *      enemy.
 * HOW: Frame 5 starts the rain, the lightning, the sound and a model in the middle of the
 *      scene, frame 20 the whirl of smoke, while the stage gets nearly dark. Frame 99 brings
 *      Odin, 100 his lance and the vapour round him, 130 the dust below him. From 261 to 279
 *      the view is wide. Frame 280 shows the sky; from 300 it opens in 15 frames along a bent
 *      curve, with a ray of light each frame, and from 315 on 25 rays point at the falling
 *      lance while the stage goes white. From 339 to 354 the view is wide a second time, though
 *      less. Frame 355 starts four rings of wind, and frame 365 the hit: a ring, a flash, 20
 *      puffs of smoke, a shake of the camera and the damage. At 395 the stage is whole again
 *      and the last sounds are freed.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A1EFA ff7 RunOdinLanceScene */
void RunOdinLanceScene(void)
{
    MovingEffectTask *newTask;
    int index;
    int notUsed;
    int puffSpeed;
    EffectTask *theTask;
    int ownFrames;
    int angle;

    theTask = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, odinLanceSceneMatrix, (PsxMatrixNode *)odinLanceViewMatrix);
    if (battlePaused) {
        return;
    }
    ownFrames = theTask->frame;
    if (ownFrames < 5) {
    } else {
        ownFrames -= 5;
        if (ownFrames < 65) {
            if (!ownFrames) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOdinLanceCentreModel)];
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunOdinLanceRain)];
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)FlashOdinLanceLightning)];
                newTask->state = 0;
            }
            if (ownFrames == 15) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunOdinLanceWhirl)];
                FadeStageBrightness(0xff0, 110);
                stageColourRed = 16;
                stageColourGreen = 16;
                stageColourBlue = 0;
            }
            if (!ownFrames) {
                PlayEffectSound(34, 64, 0);
            }
        } else {
            ownFrames -= 65;
            if (ownFrames < 15) {
            } else {
                ownFrames -= 15;
                if (ownFrames < 15) {
                    if (ownFrames == 14) {
                        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveOdinLanceRider)];
                    }
                } else {
                    ownFrames -= 15;
                    if (ownFrames < 15) {
                        if (!ownFrames) {
                            StartEffectTask((int)MoveOdinLance);
                            StartEffectTask((int)StartOdinLanceVapour);
                        }
                    } else {
                        ownFrames -= 15;
                        if (ownFrames < 15) {
                        } else {
                            ownFrames -= 15;
                            if (ownFrames < 60) {
                                if (!ownFrames) {
                                    StartEffectTask((int)StartOdinLanceDust);
                                }
                                if (!ownFrames) {
                                    PlayEffectSound(33, 64, 1);
                                }
                            } else {
                                ownFrames -= 60;
                                if (ownFrames < 15) {
                                    if (!ownFrames) {
                                        PlayEffectSound(34, 64, 2);
                                        UnloadSoundEffect(595, 0);
                                        UnloadSoundEffect(596, 0);
                                        UnloadSoundEffect(597, 0);
                                    }
                                } else {
                                    ownFrames -= 15;
                                    if (ownFrames < 25) {
                                    } else {
                                        ownFrames -= 25;
                                        if (ownFrames < 20) {
                                        } else {
                                            ownFrames -= 20;
                                            if (ownFrames < 12) {
                                                if (ownFrames == 11) {
                                                    StartOdinLanceZoom(128, 128, 18);
                                                }
                                            } else {
                                                ownFrames -= 12;
                                                if (ownFrames < 18) {
                                                    if (ownFrames == 17) {
                                                        battleViewDistance = 512;
                                                    }
                                                } else {
                                                    ownFrames -= 18;
                                                    if (ownFrames < 20) {
                                                        if (!ownFrames) {
                                                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOdinLanceSky)];
                                                            odinLanceSkyOpening = 0;
                                                        }
                                                    } else {
                                                        ownFrames -= 20;
                                                        if (ownFrames < 15) {
                                                            odinLanceSkyOpening = (ownFrames << 12) / 15;
                                                            odinLanceSkyOpening = PsxSin(PsxSin(PsxSin(PsxSin(odinLanceSkyOpening / 4) / 4) / 4) / 4);
                                                            odinLanceRayTilt = (odinLanceSkyOpening * -256 >> 12) + 0x400;
                                                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOdinLanceSkyRay)];
                                                            newTask->state = ownFrames;
                                                            newTask->x = 0;
                                                            newTask->y = 0xaa10;
                                                            newTask->z = 0;
                                                            newTask->stepX = 0;
                                                            odinLanceRayTurn = odinLanceRayTurn + (rand() & 0x7ff) + 0x400;
                                                            newTask->stepY = odinLanceRayTurn;
                                                            newTask->stepZ = 896;
                                                            newTask->valueC = 0x1000;
                                                            newTask->stepC = rand() % 200 + 100;
                                                            if (!ownFrames) {
                                                                PlayEffectSound(34, 64, 3);
                                                                UnloadSoundEffect(598, 1);
                                                                UnloadSoundEffect(599, 1);
                                                            }
                                                        } else {
                                                            ownFrames -= 15;
                                                            if (ownFrames < 25) {
                                                                if (!ownFrames) {
                                                                    StartEffectTask((int)LightOdinLanceStage);
                                                                }
                                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOdinLanceFallRay)];
                                                                newTask->state = ownFrames;
                                                                newTask->x = 0;
                                                                newTask->y = 0xdcd8;
                                                                newTask->z = 0xd48;
                                                                newTask->stepX = 0;
                                                                odinLanceRayTurn = odinLanceRayTurn + (rand() & 0x7ff) + 0x400;
                                                                newTask->stepY = odinLanceRayTurn;
                                                                newTask->stepZ = (rand() & 0x7f) + 640;
                                                                newTask->valueC = 0x4000;
                                                                newTask->stepC = rand() % 200 + 100;
                                                                if (ownFrames == 24) {
                                                                    StartOdinLanceZoom(256, 256, 15);
                                                                }
                                                            } else {
                                                                ownFrames -= 25;
                                                                if (ownFrames < 15) {
                                                                    if (ownFrames == 14) {
                                                                        battleViewDistance = 512;
                                                                    }
                                                                } else {
                                                                    ownFrames -= 15;
                                                                    if (ownFrames < 10) {
                                                                        if (!ownFrames) {
                                                                            for (index = 0; index < 4; index++) {
                                                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOdinLanceWind)];
                                                                                *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)odinLanceWindPlaces + index * 8);
                                                                                newTask->stepX = 0;
                                                                                newTask->stepY = rand() & 0xfff;
                                                                                newTask->stepZ = 0;
                                                                                newTask->valueC = odinLanceWindSizes[index];
                                                                            }
                                                                        }
                                                                    } else {
                                                                        ownFrames -= 10;
                                                                        if (ownFrames < 30) {
                                                                            if (!ownFrames) {
                                                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOdinLanceRing)];
                                                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOdinLanceFlash)];
                                                                                *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)theTask + 4);
                                                                                for (index = 0; index < 20; index++) {
                                                                                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOdinLanceImpactSmoke)];
                                                                                    newTask->x = 0;
                                                                                    newTask->y = 0;
                                                                                    newTask->z = 0xd48;
                                                                                    angle = (index << 12) / 20 + rand() % 204;
                                                                                    puffSpeed = rand() % 200 + 200;
                                                                                    newTask->stepX = PsxSin(angle) * puffSpeed >> 12;
                                                                                    newTask->stepY = 0;
                                                                                    newTask->stepZ = PsxCos(angle) * puffSpeed >> 12;
                                                                                    newTask->valueC = 0x4000;
                                                                                }
                                                                                StartOdinLanceShake(200, 0, 0, 10);
                                                                                ShowTargetHit(odinLanceTarget);
                                                                            }
                                                                            if (!ownFrames) {
                                                                                PlayEffectSound(34, 64, 4);
                                                                                UnloadSoundEffect(600, 2);
                                                                                UnloadSoundEffect(601, 2);
                                                                                UnloadSoundEffect(602, 2);
                                                                            }
                                                                        } else {
                                                                            stageHideFlags = 0;
                                                                            theTask->state = 0xffff;
                                                                            UnloadSoundEffect(603, 3);
                                                                            UnloadSoundEffect(604, 3);
                                                                            UnloadSoundEffect(605, 3);
                                                                            UnloadSoundEffect(606, 4);
                                                                            UnloadSoundEffect(607, 4);
                                                                            UnloadSoundEffect(608, 4);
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
    theTask->frame++;
}

/* WHAT IT DOES: Lets rain fall over the scene.
 * HOW: There are 360 drops at most; a new one takes the place of the oldest. A new drop begins
 *      at a random place 9000 units wide, 5000 deep and about 5000 high and falls 500 units per
 *      frame. The number of drops per frame is held in 256ths: one half at first, up to 15
 *      after 110 frames in the course of 15 more. After 245 frames the task ends. Two tests of
 *      a constant 0 keep second, unused places in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A273C ff7 RunOdinLanceRain */
void RunOdinLanceRain(void)
{
    int dropZ;
    int randomX;
    OdinLanceRainDrop *drop;
    int rate;
    int share;
    int thisIndex;
    int unused;
    EffectTask *thisRain;
    int frames;
    int unusedNow[2];

    thisRain = &effectTasks[currentEffectTask];
    if (!battlePaused) {
        if (!thisRain->frame) {
            for (thisIndex = 0; thisIndex < 360; thisIndex++) {
                odinLanceRainDrops[thisIndex].state = 0xffff;
            }
        }
        frames = thisRain->frame;
        if (frames < 110) {
            rate = 128;
        } else {
            frames -= 110;
            if (frames < 15) {
                share = (frames << 12) / 15;
                rate = (share * 0xe80 >> 12) + 128;
            } else {
                frames -= 15;
                if (frames < 120) {
                    rate = 0xf00;
                } else {
                    thisRain->state = 0xffff;
                    return;
                }
            }
        }
        rate = (rate * thisRain->frame & 0xff) + rate;
        while (rate >= 256) {
            drop = &odinLanceRainDrops[odinLanceNextDrop];
            odinLanceNextDrop = (odinLanceNextDrop + 1) % 360;
            drop->state = 0;
            drop->frame = 0;
            if (0) {
                randomX = 0x1194;
            } else {
                randomX = rand() % 0x2328 - 0x1194;
            }
            drop->x = randomX;
            drop->y = rand() % 500 - 0x1388;
            if (0) {
                dropZ = 0x1388;
            } else {
                dropZ = rand() % 0x1388;
            }
            drop->z = dropZ;
            drop->stepX = 0;
            drop->stepY = 500;
            drop->stepZ = 0xffce;
            rate -= 256;
        }
        thisRain->frame++;
    }
    for (thisIndex = 0; thisIndex < 360; thisIndex++) {
        if (odinLanceRainDrops[thisIndex].state != -1) {
            DrawOdinLanceRainDrop(&odinLanceRainDrops[thisIndex]);
        }
    }
}

/* WHAT IT DOES: Draws one drop of rain as a line and moves it on.
 * HOW: The line goes from the present place to that of the next frame and gets lighter towards
 *      it. A drop that would go below the ground ends. The ripple sprite is fetched but not
 *      drawn.
 * Entry: the drop.
 * Exit: nothing; the drop has moved. */
/* @implements 0x004A2969 ff7 DrawOdinLanceRainDrop */
void DrawOdinLanceRainDrop(OdinLanceRainDrop *drop)
{
    PsxShadedQuad *line;

    if (!(odinLanceDropWorkReady & 1)) {
        odinLanceDropWorkReady |= 1;
        odinLanceDropEnd = (TracedPoint *)GetScratchpad(0);
    }
    odinLanceRippleAnimation = GetSecondOfSet(10, odinLanceDrawings);
    odinLanceRippleTexture = GetSpriteOfSet(10, odinLanceDrawings);
    odinLanceDropEnd->x = drop->x + drop->stepX;
    odinLanceDropEnd->y = drop->y + drop->stepY;
    odinLanceDropEnd->z = drop->z + drop->stepZ;
    if (odinLanceDropEnd->y > 0) {
        drop->state = 0xffff;
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)odinLanceViewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)odinLanceViewMatrix);
        UpdateGteMatrices();
        line = GetPrimitiveBuffer();
        odinLanceDropEnd->averageDepth = (int)PsxRotAverage3Again((ScratchCorners *)((int)drop + 4), odinLanceDropEnd, odinLanceDropEnd, (int)odinLanceDropEnd + 44, (int *)((int)odinLanceDropEnd + 48));
        if (!(odinLanceDropEnd->screenPoint & 0x60000)) {
            line->tag = 0x4000000;
            line->colour0 = 0x52000000;
            line->colour1 = 0x808080;
            DrawPsxPrimitive((PsxPacket *)line);
        }
        if (!battlePaused) {
            drop->y = odinLanceDropEnd->y;
            drop->x = odinLanceDropEnd->x;
            drop->z = odinLanceDropEnd->z;
        }
    }
}

/* WHAT IT DOES: Starts a shake of the camera.
 * HOW: The strength and the three lengths are kept in the task.
 * Entry: the strength and the frames in which it rises, stays and falls.
 * Exit: nothing. */
/* @implements 0x004A2B06 ff7 StartOdinLanceShake */
void StartOdinLanceShake(s16 strength, s16 riseFrames, s16 holdFrames, s16 fallFrames)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)ShakeOdinLanceCamera)];
    task->x = strength;
    task->y = riseFrames;
    task->z = holdFrames;
    task->valueA = fallFrames;
}

/* WHAT IT DOES: Shakes the camera along z with a strength that rises, stays and falls.
 * HOW: The sign changes every frame. At the end the shift of the camera is set to 0.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A2B55 ff7 ShakeOdinLanceCamera */
void ShakeOdinLanceCamera(void)
{
    int theProgress;
    EffectTask *task;
    int frames;
    int theStrength;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        frames = task->frame;
        if (frames < task->y) {
            theProgress = (frames << 12) / task->y;
            theStrength = task->x * theProgress >> 12;
        } else {
            frames -= task->y;
            if (frames < task->z) {
                theStrength = task->x;
            } else {
                frames -= task->z;
                if (frames < task->valueA) {
                    theProgress = (frames << 12) / task->valueA;
                    theStrength = task->x * (0x1000 - theProgress) >> 12;
                } else {
                    task->state = 0xffff;
                    cameraShakeZ = 0;
                    return;
                }
            }
        }
        cameraShakeZ = task->frame & 1 ? theStrength : -theStrength;
        task->frame++;
    }
}

/* WHAT IT DOES: Lets smoke whirl out from the place where Odin will appear.
 * HOW: The first call empties the pool of puffs and starts the task that runs it. There are 15
 *      streams, of which 5 work in each frame. A stream turns by 256 of 4096 units each time,
 *      and gets a new start, tilt, speed and length after 4 or 5 of its turns. Each stream
 *      starts a puff near a point 2000 high and 3000 before the middle, which flies off in the
 *      direction of the stream. The task lasts 80 frames. Three tests of a constant 0 keep
 *      second, unused values in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A2C7E ff7 RunOdinLanceWhirl */
void RunOdinLanceWhirl(void)
{
    int theRandomFrames;
    int randomSpeed;
    int theRandomTilt;
    int firstStream;
    PointWork *newPuff;
    int unused;
    int stream;
    EffectTask *taskNow;
    int myFrames;

    taskNow = &effectTasks[currentEffectTask];
    if (!(odinLanceStreamReady & 1)) {
        odinLanceStreamReady |= 1;
        odinLanceStreamVector = (EffectScratchVector *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    if (!taskNow->frame) {
        for (stream = 0; stream < 15; stream++) {
            odinLanceStreams[stream].framesLeft = 0;
        }
        ClearOdinLancePuffs();
        StartEffectTask((int)RunOdinLancePuffs);
    }
    myFrames = taskNow->frame;
    if (myFrames < 80) {
        firstStream = taskNow->frame % 3 * 5;
        for (stream = firstStream; stream < firstStream + 5; stream++) {
            newPuff = TakeOdinLancePuff((int)DrawOdinLanceWhirlPuff);
            newPuff->x = taskNow->frame;
            newPuff->z = rand() % 200 - 100;
            newPuff->pad = rand() % 200 - 0x834;
            newPuff->secondX = rand() % 200 - 0xc1c;
            if (!odinLanceStreams[stream].framesLeft--) {
                odinLanceStreamTurn = odinLanceStreamTurn + (rand() & 0x7ff) + 0x400;
                odinLanceStreams[stream].turnX = odinLanceStreamTurn;
                odinLanceStreams[stream].turnY = 0x400;
                if (0) {
                    theRandomTilt = 512;
                } else {
                    theRandomTilt = rand() % 128 + 384;
                }
                odinLanceStreams[stream].turnZ = theRandomTilt;
                if (0) {
                    randomSpeed = 150;
                } else {
                    randomSpeed = rand() % 50 + 100;
                }
                odinLanceStreams[stream].speed = *(u16 *)&randomSpeed;
                if (0) {
                    theRandomFrames = 5;
                } else {
                    theRandomFrames = rand() % 2 + 3;
                }
                odinLanceStreams[stream].framesLeft = theRandomFrames;
            }
            PsxRotMatrixYXZ((EffectScratchVector *)(stream * 12 + (int)&odinLanceStreams[0].turnX), (PsxMatrix *)((int)odinLanceStreamVector + 8));
            odinLanceStreamVector->x = 0;
            odinLanceStreamVector->y = odinLanceStreams[stream].speed;
            odinLanceStreamVector->z = 0;
            PsxApplyMatrixSV((PsxMatrix *)((int)odinLanceStreamVector + 8), odinLanceStreamVector, (PointWork *)((int)newPuff + 12));
            odinLanceStreams[stream].turnX += 256;
        }
    } else {
        taskNow->state = 0xffff;
    }
    taskNow->frame++;
}

/* WHAT IT DOES: Empties the pool of 500 puffs.
 * HOW: Sets the routine of every place to 0.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x004A2F8E ff7 ClearOdinLancePuffs */
void ClearOdinLancePuffs(void)
{
    int index;

    for (index = 0; index < 500; index++) {
        odinLancePuffRoutines[index] = 0;
    }
}

/* WHAT IT DOES: Takes a free place in the pool of puffs.
 * HOW: Looks for the first place without a routine, notes the routine there and sets the two
 *      counters of the puff to 0.
 * Entry: the routine that is to draw and move the puff.
 * Exit: the puff, or 0 when all 500 places are taken; the callers do not test for that. */
/* @implements 0x004A2FC1 ff7 TakeOdinLancePuff */
PointWork *TakeOdinLancePuff(int routine)
{
    int index;

    for (index = 0; index < 500; index++) {
        if (!odinLancePuffRoutines[index]) {
            odinLancePuffRoutines[index] = routine;
            odinLancePuffs[index].state = 0;
            odinLancePuffs[index].frame = 0;
            return (PointWork *)((int)odinLancePuffs + index * 20);
        }
    }
    return 0;
}

/* WHAT IT DOES: Runs all puffs of the pool.
 * HOW: Calls the routine of every place that is taken and frees those whose state is -1. The
 *      task ends when no puff is left and no other effect task runs.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A3036 ff7 RunOdinLancePuffs */
void RunOdinLancePuffs(void)
{
    int index;
    s16 *taskState;
    int theLiveCount;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    theLiveCount = 0;
    for (index = 0; index < 500; index++) {
        if (odinLancePuffRoutines[index]) {
            ((int (*)(int))odinLancePuffRoutines[index])((int)odinLancePuffs + index * 20);
            if (odinLancePuffs[index].state == -1) {
                odinLancePuffRoutines[index] = 0;
            } else {
                theLiveCount++;
            }
        }
    }
    if (!theLiveCount && effectTaskCount <= 1) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Draws one puff of the whirl of smoke and moves it on.
 * HOW: The first word holds the frame in which the puff was started. All puffs get dark from
 *      the 80th frame of the whirl on, in 15 frames, whatever their own age is; a puff also
 *      ends after 45 frames of its own. It gets slower along x and y and a little faster along
 *      z. The frame of the sprite is not set, so the picture stays the same.
 * Entry: the puff.
 * Exit: nothing; the puff has moved. */
/* @implements 0x004A30E7 ff7 DrawOdinLanceWhirlPuff */
void DrawOdinLanceWhirlPuff(OdinLanceWhirlPuff *puff)
{
    int share;
    int projectionFlags;
    int whirlFrame;
    int unused;

    odinLanceWhirlAnimation = GetSecondOfSet(6, odinLanceDrawings);
    odinLanceWhirlTexture = GetSpriteOfSet(6, odinLanceDrawings);
    PsxSetRotMatrix((PsxTurnMatrix *)odinLanceViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinLanceViewMatrix);
    PsxRotTrans((EffectScratchVector *)((int)puff + 4), (EffectScratchWork *)odinLanceWhirlPlace, &projectionFlags);
    PsxSetRotMatrix((PsxTurnMatrix *)odinLanceWhirlMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinLanceWhirlMatrix);
    whirlFrame = puff->frame + puff->state;
    if (whirlFrame >= 80) {
        whirlFrame -= 80;
        share = (whirlFrame << 12) / 15;
        odinLanceWhirlBlue = (share * -32 >> 12) + 32;
        odinLanceWhirlGreen = odinLanceWhirlBlue;
        *(u8 *)&odinLanceWhirlRed = odinLanceWhirlGreen;
    } else {
        odinLanceWhirlRed = 0x2e202020;
    }
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinLanceWhirlAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        puff->frame++;
        if (puff->frame >= 45) {
            puff->state = 0xffff;
        } else if (puff->frame + puff->state >= 95) {
            puff->state = 0xffff;
        } else {
            puff->x += puff->stepX;
            puff->y += puff->stepY;
            puff->z += puff->stepZ;
            puff->stepX = puff->stepX * 0xff0 >> 12;
            puff->stepY = puff->stepY * 0xff0 >> 12;
            puff->stepZ = puff->stepZ * 0x1040 >> 12;
        }
    }
}

/* WHAT IT DOES: Starts three puffs of vapour per frame at Odin's body for 30 frames.
 * HOW: Each time a random body part of the summon is taken and its place is carried from the
 *      camera back into the scene; the puff starts there with a random shift.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A32D2 ff7 StartOdinLanceVapour */
void StartOdinLanceVapour(void)
{
    int partNumber;
    PointWork *puffHeld;
    int index;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(odinLanceVapourWorkReady & 1)) {
        odinLanceVapourWorkReady |= 1;
        odinLanceVapourWork = (EffectScratchVector *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        PsxTransposeMatrix((int)odinLanceViewMatrix, (PsxTurnMatrix *)((int)odinLanceVapourWork + 24));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)odinLanceVapourWork + 24));
        PsxSetTransMatrix((PsxMatrixNode *)((int)odinLanceVapourWork + 24));
        for (index = 0; index < 3; index++) {
            puffHeld = TakeOdinLancePuff((int)DrawOdinLanceVapour);
            if (summonActorPartCount) {
                partNumber = rand() % summonActorPartCount;
            } else {
                partNumber = 0;
            }
            GetActorBoneMatrix(3, partNumber, (PsxTurnMatrix *)(partNumber * 52 + (int)summonPartMatrices));
            odinLanceVapourWork->x = summonPartPlaces[partNumber].x - odinLanceViewX;
            odinLanceVapourWork->y = summonPartPlaces[partNumber].y - odinLanceViewY;
            odinLanceVapourWork->z = summonPartPlaces[partNumber].z - odinLanceViewZ;
            PsxApplyRotMatrix(odinLanceVapourWork, (EffectScratchWork *)((int)odinLanceVapourWork + 8));
            puffHeld->z = odinLanceVapourWork->scaleX + rand() % 400 + (-0x4b0);
            puffHeld->pad = odinLanceVapourWork->scaleY + rand() % 400 + (-200);
            puffHeld->secondX = odinLanceVapourWork->scaleZ + rand() % 400 + 300;
        }
        task->frame++;
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of vapour from Odin's body and moves it on.
 * HOW: Plays the sprite frame by frame, facing the camera. The puff goes up by 20 and back by
 *      40 units per frame and ends after the last frame of the sprite.
 * Entry: the puff.
 * Exit: nothing; the puff has moved. */
/* @implements 0x004A34CF ff7 DrawOdinLanceVapour */
void DrawOdinLanceVapour(OdinLanceVapourPuff *puff)
{
    int spare;
    int projectionFlags[3];

    odinLanceVapourAnimation = GetSecondOfSet(6, odinLanceDrawings);
    odinLanceVapourTexture = GetSpriteOfSet(6, odinLanceDrawings);
    PsxSetRotMatrix((PsxTurnMatrix *)odinLanceViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinLanceViewMatrix);
    PsxRotTrans((EffectScratchVector *)((int)puff + 4), (EffectScratchWork *)odinLanceVapourPlace, projectionFlags);
    PsxSetRotMatrix((PsxTurnMatrix *)odinLanceVapourMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinLanceVapourMatrix);
    odinLanceVapourFrame = puff->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinLanceVapourAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        if (odinLanceVapourAnimation && (++puff->frame) == odinLanceVapourAnimation->kind->frameCount) {
            puff->state = 0xffff;
        } else {
            puff->x = puff->x;
            puff->y += 0xffec;
            puff->z += 0xffd8;
        }
    }
}

/* WHAT IT DOES: Starts five clouds of dust per frame on the ground for 5 frames.
 * HOW: Each stands 300 to 499 units from the middle of the scene, within 45 degrees of the z
 *      axis, and flies outwards and up at 200 to 299 units per frame. Four tests of a constant
 *      0 keep second, unused values in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A35F9 ff7 StartOdinLanceDust */
void StartOdinLanceDust(void)
{
    int randomSpeed;
    int randomDistance;
    int turnY;
    int turnX;
    PointWork *puff;
    int indexKept;
    EffectTask *oneTask;
    int ownRadius;
    int spareVar;

    oneTask = &effectTasks[currentEffectTask];
    if (!(odinLanceDustWorkReady & 1)) {
        odinLanceDustWorkReady |= 1;
        odinLanceDustVector = (EffectScratchVector *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    for (indexKept = 0; indexKept < 5; indexKept++) {
        puff = TakeOdinLancePuff((int)DrawOdinLanceDust);
        if (0) {
            turnX = 512;
        } else {
            turnX = rand() % 256 + 256;
        }
        odinLanceDustVector->x = turnX;
        if (0) {
            turnY = 512;
        } else {
            turnY = rand() % 0x400 - 512;
        }
        odinLanceDustVector->y = turnY;
        odinLanceDustVector->z = 0;
        if (0) {
            randomDistance = 500;
        } else {
            randomDistance = rand() % 200 + 300;
        }
        ownRadius = randomDistance;
        puff->z = ownRadius * PsxSin(odinLanceDustVector->y) >> 12;
        puff->pad = 0;
        puff->secondX = ownRadius * PsxCos(odinLanceDustVector->y) >> 12;
        PsxRotMatrixYXZ(odinLanceDustVector, (PsxMatrix *)((int)odinLanceDustVector + 24));
        odinLanceDustVector->x = 0;
        odinLanceDustVector->y = 0;
        if (0) {
            randomSpeed = 300;
        } else {
            randomSpeed = rand() % 100 + 200;
        }
        odinLanceDustVector->z = randomSpeed;
        PsxApplyMatrixSV((PsxMatrix *)((int)odinLanceDustVector + 24), odinLanceDustVector, (PointWork *)((int)puff + 12));
    }
    oneTask->frame++;
    if (oneTask->frame >= 5) {
        oneTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one cloud of dust below Odin and moves it on.
 * HOW: Plays the sprite frame by frame, facing the camera. The cloud gets slower along x and z
 *      and a little faster along y, and ends after the last frame of the sprite.
 * Entry: the puff.
 * Exit: nothing; the puff has moved. */
/* @implements 0x004A381B ff7 DrawOdinLanceDust */
void DrawOdinLanceDust(OdinLanceDustPuff *puff)
{
    int spare;
    int projectionFlags[3];

    odinLanceDustAnimation = GetSecondOfSet(6, odinLanceDrawings);
    odinLanceDustTexture = GetSpriteOfSet(6, odinLanceDrawings);
    PsxSetRotMatrix((PsxTurnMatrix *)odinLanceViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinLanceViewMatrix);
    PsxRotTrans((EffectScratchVector *)((int)puff + 4), (EffectScratchWork *)odinLanceDustPlace, projectionFlags);
    PsxSetRotMatrix((PsxTurnMatrix *)odinLanceDustMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinLanceDustMatrix);
    odinLanceDustFrame = puff->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinLanceDustAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        if (odinLanceDustAnimation && (++puff->frame) == odinLanceDustAnimation->kind->frameCount) {
            puff->state = 0xffff;
        } else {
            puff->x += puff->stepX;
            puff->y += puff->stepY;
            puff->z += puff->stepZ;
            puff->stepX = puff->stepX * 0xf00 >> 12;
            puff->stepY = puff->stepY * 0x1080 >> 12;
            puff->stepZ = puff->stepZ * 0xf00 >> 12;
        }
    }
}

/* WHAT IT DOES: Draws the sky into which the lance has gone, with two layers of cloud that
 *      open.
 * HOW: The layers lie 20,000 units high. For 20 frames they are mostly faded and the second one
 *      slides 100 units sideways into place. In the next 5 frames they come out fully, and for
 *      15 frames they turn against each other and their points go to the open places by the
 *      progress the scene sets. A blue rectangle fills the view behind everything. The first
 *      call also fills 64 shaded packets with the same blue; nothing draws them.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A399E ff7 DrawOdinLanceSky */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawOdinLanceSky(void)
{
    int spareWork;
    EffectScratchWork *viewMatrix;
    int workB;
    int j;
    int theFadeProgress;
    int workA;
    int i;
    int share;
    int work;
    int unused;
    EffectTask *sky;
    int frames;
    int unusedNow[2];

    sky = &effectTasks[currentEffectTask];
    if (!(odinLanceBlueReady & 1)) {
        odinLanceBlueReady |= 1;
        odinLanceBlueX = battleViewX;
        odinLanceBlueY = battleViewY;
        odinLanceBlueWidth = battleViewWidth;
        odinLanceBlueHeight = battleViewHeight;
        memset(odinLanceBlueSecond, 0, 16);
    }
    odinLanceSkyAModel = GetDrawingOfSet(0, odinLanceDrawings);
    odinLanceSkyBModel = GetDrawingOfSet(1, odinLanceDrawings);
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    work = (int)viewMatrix + 30;
    workA = work + 8;
    workB = workA + 8;
    spareWork = workB + 8;
    if (!battlePaused && !sky->frame) {
        odinLanceSkySlide = -100;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 16; j++) {
                *(int *)((char *)odinLanceBluePackets + i * 576 + j * 36) = 0x8000000;
                *(int *)((char *)odinLanceBluePackets + i * 576 + j * 36 + 4) = 0x3affc040;
                *(int *)((char *)odinLanceBluePackets + i * 576 + j * 36 + 12) = 0;
                *(int *)((char *)odinLanceBluePackets + i * 576 + j * 36 + 20) = 0x3affc040;
                *(int *)((char *)odinLanceBluePackets + i * 576 + j * 36 + 28) = 0;
            }
        }
    }
    frames = sky->frame;
    if (frames < 20) {
        odinLanceSkySlide += 5;
        odinLanceSkyBFade = 0xc00;
        odinLanceSkyAFade = odinLanceSkyBFade;
    } else {
        frames -= 20;
        if (frames < 15) {
            share = (frames << 12) / 15;
            if (frames < 5) {
                theFadeProgress = (frames << 12) / 5;
                odinLanceSkyBFade = (theFadeProgress * -0xc00 >> 12) + 0xc00;
                odinLanceSkyAFade = odinLanceSkyBFade;
            } else {
                odinLanceSkyAFade = 0;
                odinLanceSkyBFade = 0;
            }
            if (!battlePaused) {
                PsxRotMatrixY(8, (PsxMatrix *)odinLanceSkyMatrixA);
                PsxRotMatrixY(-8, (PsxMatrix *)odinLanceSkyMatrixB);
                odinLanceBlueColour = 0xff8000;
                if (odinLanceSkyAModel) {
                    ForEachVertexWithNormal((int)PlaceOdinLanceSkyPoint, (DrawnPolygonSet *)odinLanceSkyAModel->contents);
                }
                if (odinLanceSkyBModel) {
                    ForEachVertexWithNormal((int)PlaceOdinLanceSkyPointB, (DrawnPolygonSet *)odinLanceSkyBModel->contents);
                }
            }
        } else {
            sky->state = 0xffff;
            return;
        }
    }
    PsxSetFarColour(0, 0, 0);
    PsxCompMatrix((PsxMatrix *)odinLanceViewMatrix, odinLanceSkyMatrixA, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&odinLanceSkyAModel, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxCompMatrix((PsxMatrix *)odinLanceViewMatrix, odinLanceSkyMatrixB, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&odinLanceSkyBModel, battleOrderingTable + 112, 12, battlePacketPointer);
    SetPrimitiveDepth(0.9999f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)(odinLanceBlueNumber * 16 + (int)odinLanceBlueRects));
    if (!battlePaused) {
        sky->frame++;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws one of the four rings of wind round the place where the lance has come
 *      down.
 * HOW: It comes out in 5 frames and fades in 5 more, grows by half in that time, turns by 128
 *      of 4096 units and rises 50 units per frame.
 * Entry: the task slot of the running effect (currentEffectTask); valueC is the size.
 * Exit: nothing. */
/* @implements 0x004A3D9B ff7 DrawOdinLanceWind */
void DrawOdinLanceWind(void)
{
    PsxTurnMatrix *matrix;
    int growthHere;
    ShownEffectTask *task;
    ScaleWork *sizes;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    odinLanceWindModel = GetDrawingOfSet(2, odinLanceDrawings);
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    sizes = (ScaleWork *)((int)matrix + 30);
    frames = task->frame;
    if (frames < 5) {
        odinLanceWindFade = frames * -0x1000 / 5 + 0x1000;
    } else {
        frames -= 5;
        if (frames < 0) {
            odinLanceWindFade = 0;
        } else {
            frames = frames;
            if (frames < 5) {
                odinLanceWindFade = (frames << 12) / 5;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    growthHere = task->frame * 0x800 / 10 + 0x1000;
    growthHere = task->valueC * growthHere >> 12;
    sizes->scaleZ = growthHere;
    sizes->scaleY = growthHere;
    sizes->scaleX = growthHere;
    PsxRotMatrix((EffectScratchVector *)((int)task + 12), matrix);
    matrix->transX = task->x;
    matrix->transY = task->y;
    matrix->transZ = task->z;
    PsxScaleMatrix((PsxMatrix *)matrix, sizes);
    PsxCompMatrix((PsxMatrix *)odinLanceViewMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&odinLanceWindModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->stepY += 128;
        task->y += -50;
    }
}

/* WHAT IT DOES: Draws the ring that spreads over the ground when the lance hits.
 * HOW: It grows to three times its size along a quarter of a sine in 15 frames, and fades in
 *      the last 10.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A3F8B ff7 DrawOdinLanceRing */
void DrawOdinLanceRing(void)
{
    EffectScratchWork *matrix;
    EffectTask *task;
    int frames;
    int size;

    task = &effectTasks[currentEffectTask];
    odinLanceRingModel = GetDrawingOfSet(4, odinLanceDrawings);
    matrix = (EffectScratchWork *)GetScratchpad(0);
    frames = task->frame;
    if (frames < 5) {
        odinLanceRingFade = 0;
    } else {
        frames -= 5;
        if (frames < 10) {
            odinLanceRingFade = (frames << 12) / 10;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    size = (task->frame << 12) / 15;
    size = PsxSin(size / 4);
    odinLanceRingScaleZ = size * 0x3000 >> 12;
    odinLanceRingScaleY = odinLanceRingScaleZ;
    odinLanceRingScaleX = odinLanceRingScaleY;
    PsxCompMatrix((PsxMatrix *)odinLanceViewMatrix, (char *)&odinLanceRingScaleX, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&odinLanceRingModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the flash on the target when the lance hits.
 * HOW: It faces the camera, grows to four times its size in 5 frames and fades in 5 more. It is
 *      drawn in front of everything.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A40E1 ff7 DrawOdinLanceFlash */
void DrawOdinLanceFlash(void)
{
    EffectTask *task;
    int frames;
    int size;

    task = &effectTasks[currentEffectTask];
    odinLanceFlashModel = GetDrawingOfSet(3, odinLanceDrawings);
    frames = task->frame;
    if (frames < 5) {
        odinLanceFlashFade = 0;
        size = (frames << 14) / 5;
    } else {
        frames -= 5;
        if (frames < 5) {
            odinLanceFlashFade = (frames << 12) / 5;
            size = 0x4000;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), size, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&odinLanceFlashModel, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the model that stands in the middle of the scene while Odin arrives. What
 *      it shows is not known.
 * HOW: It grows to three quarters of its size in 15 frames, stays for 110 and shrinks to
 *      nothing in 60.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A41CF ff7 DrawOdinLanceCentreModel */
void DrawOdinLanceCentreModel(void)
{
    int theProgress;
    EffectTask *task;
    int frames;
    int size;

    task = &effectTasks[currentEffectTask];
    if (!(odinLanceCentreWorkReady & 1)) {
        odinLanceCentreWorkReady |= 1;
        odinLanceCentreWork = (EffectScratchWork *)GetScratchpad(0);
    }
    odinLanceCentreModel = GetDrawingOfSet(8, odinLanceDrawings);
    frames = task->frame;
    if (frames < 15) {
        theProgress = (frames << 12) / 15;
        size = theProgress * 0xc00 >> 12;
    } else {
        frames -= 15;
        if (frames < 110) {
            size = 0xc00;
        } else {
            frames -= 110;
            if (frames < 60) {
                theProgress = (frames << 12) / 60;
                size = (0x1000 - theProgress) * 0xc00 >> 12;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    odinLanceCentreScaleZ = size;
    odinLanceCentreScaleY = odinLanceCentreScaleZ;
    odinLanceCentreScaleX = odinLanceCentreScaleY;
    PsxCompMatrix((PsxMatrix *)odinLanceViewMatrix, (char *)&odinLanceCentreScaleX, (PsxMatrixNode *)odinLanceCentreWork);
    PsxSetRotMatrix((PsxTurnMatrix *)odinLanceCentreWork);
    PsxSetTransMatrix((PsxMatrixNode *)odinLanceCentreWork);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&odinLanceCentreModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one of the rays of light that break through the opening sky.
 * HOW: The ray is a flat quad that is clear at its thin end and white at the wide one. It gets
 *      light in 5 frames and dark in 5, tilts with the opening of the sky, and ends with the
 *      fifteenth frame of the opening.
 * Entry: the task slot of the running effect (currentEffectTask); state holds the frame of the
 *        opening in which it was started.
 * Exit: nothing. */
/* @implements 0x004A4365 ff7 DrawOdinLanceSkyRay */
void DrawOdinLanceSkyRay(void)
{
    int theProgress;
    OdinLanceRayPacket *packet;
    ShownEffectTask *task;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(odinLanceSkyRayWorkReady & 1)) {
        odinLanceSkyRayWorkReady |= 1;
        odinLanceSkyRayMatrix = (PsxMatrixNode *)GetScratchpad(0);
    }
    packet = (OdinLanceRayPacket *)GetPrimitiveBuffer();
    frames = task->frame;
    if (frames < 5) {
        theProgress = (frames << 12) / 5;
        packet->red3 = theProgress * 255 >> 12;
        packet->red2 = packet->red3;
        packet->green3 = theProgress * 255 >> 12;
        packet->green2 = packet->green3;
        packet->blue3 = theProgress * 255 >> 12;
        packet->blue2 = packet->blue3;
    } else {
        frames -= 5;
        if (frames < 5) {
            theProgress = (frames << 12) / 5;
            packet->red3 = (theProgress * -255 >> 12) + 255;
            packet->red2 = packet->red3;
            packet->green3 = (theProgress * -255 >> 12) + 255;
            packet->green2 = packet->green3;
            packet->blue3 = (theProgress * -255 >> 12) + 255;
            packet->blue2 = packet->blue3;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    task->stepZ = odinLanceRayTilt;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)odinLanceSkyRayMatrix);
    odinLanceSkyRayMatrix->transX = task->x;
    odinLanceSkyRayMatrix->transY = task->y;
    odinLanceSkyRayMatrix->transZ = task->z;
    odinLanceSkyRayMatrix->scaleZ = task->valueC;
    odinLanceSkyRayMatrix->scaleY = odinLanceSkyRayMatrix->scaleZ;
    odinLanceSkyRayMatrix->scaleX = odinLanceSkyRayMatrix->scaleY;
    PsxScaleMatrix((PsxMatrix *)odinLanceSkyRayMatrix, (ScaleWork *)((int)odinLanceSkyRayMatrix + 30));
    PsxCompMatrix((PsxMatrix *)odinLanceViewMatrix, (char *)odinLanceSkyRayMatrix, odinLanceSkyRayMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)odinLanceSkyRayMatrix);
    PsxSetTransMatrix(odinLanceSkyRayMatrix);
    UpdateGteMatrices();
    odinLanceSkyRayMatrix->parent = (int)PsxRotAverage4((QuadCorners *)odinLanceSkyRayCorner0, (SmokeEffectTask *)odinLanceSkyRayCorner1, (TrailEdge *)odinLanceSkyRayCorner2, (SmokeEffectTask *)odinLanceSkyRayCorner3, (int)odinLanceSkyRayMatrix + 52, (int *)((int)odinLanceSkyRayMatrix + 56));
    if (!(odinLanceSkyRayMatrix->projectionFlags & 0x60000)) {
        packet->tag = 0x8000000;
        packet->colour1 = 0x3a000000;
        packet->colour0 = 0x3a000000;
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    if (!battlePaused) {
        task->frame++;
        if (task->frame + task->state >= 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the rays of light that come together above the target before the
 *      lance falls.
 * HOW: The ray is a flat triangle with its point at the light end; its width comes from the
 *      task. It gets light in 5 frames and dark in 5, and ends 25 frames after the first ray of
 *      its kind.
 * Entry: the task slot of the running effect (currentEffectTask); state holds the frame in
 *        which it was started, stepC the half width.
 * Exit: nothing. */
/* @implements 0x004A4657 ff7 DrawOdinLanceFallRay */
void DrawOdinLanceFallRay(void)
{
    int theProgress;
    PsxFaceBytes *packet;
    ShownEffectTask *task;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(odinLanceFallRayWorkReady & 1)) {
        odinLanceFallRayWorkReady |= 1;
        odinLanceFallRayMatrix = (PsxMatrixNode *)GetScratchpad(0);
    }
    packet = (PsxFaceBytes *)GetPrimitiveBuffer();
    frames = task->frame;
    if (frames < 5) {
        theProgress = (frames << 12) / 5;
        packet->red = theProgress * 255 >> 12;
        packet->green = theProgress * 255 >> 12;
        packet->blue = theProgress * 255 >> 12;
    } else {
        frames -= 5;
        if (frames < 5) {
            theProgress = (frames << 12) / 5;
            packet->red = (theProgress * -255 >> 12) + 255;
            packet->green = (theProgress * -255 >> 12) + 255;
            packet->blue = (theProgress * -255 >> 12) + 255;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)odinLanceFallRayMatrix);
    odinLanceFallRayMatrix->transX = task->x;
    odinLanceFallRayMatrix->transY = task->y;
    odinLanceFallRayMatrix->transZ = task->z;
    odinLanceFallRayMatrix->scaleZ = task->valueC;
    odinLanceFallRayMatrix->scaleY = odinLanceFallRayMatrix->scaleZ;
    odinLanceFallRayMatrix->scaleX = odinLanceFallRayMatrix->scaleY;
    PsxScaleMatrix((PsxMatrix *)odinLanceFallRayMatrix, (ScaleWork *)((int)odinLanceFallRayMatrix + 30));
    PsxCompMatrix((PsxMatrix *)odinLanceViewMatrix, (char *)odinLanceFallRayMatrix, odinLanceFallRayMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)odinLanceFallRayMatrix);
    PsxSetTransMatrix(odinLanceFallRayMatrix);
    UpdateGteMatrices();
    odinLanceFallRayWidthA = -task->stepC;
    odinLanceFallRayWidthB = task->stepC;
    odinLanceFallRayMatrix->parent = (int)PsxRotAverage3Again((ScratchCorners *)odinLanceFallRayPoint, (TracedPoint *)odinLanceFallRayCornerA, (TracedPoint *)odinLanceFallRayCornerB, (int)odinLanceFallRayMatrix + 52, (int *)((int)odinLanceFallRayMatrix + 56));
    if (!(odinLanceFallRayMatrix->projectionFlags & 0x60000)) {
        packet->tag = 0x6000000;
        packet->code = 50;
        packet->uv0 = 0x32000000;
        packet->uv1 = 0x32000000;
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    if (!battlePaused) {
        task->frame++;
        if (task->frame + task->state >= 25) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of the smoke that is thrown out where the lance hits.
 * HOW: Plays the sprite frame by frame, facing the camera and moved towards it by a 32nd of its
 *      size. The speed along the ground falls to seven eighths each frame, and the puff rises
 *      faster and faster.
 * Entry: the task slot of the running effect (currentEffectTask); valueC is the size.
 * Exit: nothing; the task ends after the last frame of the sprite. */
/* @implements 0x004A490F ff7 DrawOdinLanceImpactSmoke */
void DrawOdinLanceImpactSmoke(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    odinLanceSmokeAnimation = GetSecondOfSet(7, odinLanceDrawings);
    odinLanceSmokeTexture = GetSpriteOfSet(7, odinLanceDrawings);
    PlaceOdinLanceBillboard((EffectScratchVector *)((int)task + 4), task->valueC, task->valueC * -16 >> 9);
    odinLanceSmokeFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odinLanceSmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    odinLanceSmokeOption = 1;
    if (!battlePaused) {
        if (odinLanceSmokeAnimation && (++task->frame) == odinLanceSmokeAnimation->kind->frameCount) {
            task->state = 0xffff;
        } else {
            task->x += task->stepX;
            task->y += task->stepY;
            task->z += task->stepZ;
            task->stepX = task->stepX * 0xe00 >> 12;
            task->stepY += -15;
            task->stepZ = task->stepZ * 0xe00 >> 12;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for a picture that faces the camera at a point of the scene.
 * HOW: The size goes into the diagonal, the point is carried to the camera, and it is moved
 *      along the line from the camera when a shift is given.
 * Entry: the point, the size and the shift along the line of sight.
 * Exit: the matrix; it is also set for the next points. */
/* @implements 0x004A4A7B ff7 PlaceOdinLanceBillboard */
int PlaceOdinLanceBillboard(EffectScratchVector *place, s16 size, int depthShift)
{
    int directionX;
    int directionY;
    int myDirectionZ;
    int spare;
    int projectionFlags;

    odinLanceBillboardSizeZ = size;
    odinLanceBillboardSizeY = odinLanceBillboardSizeZ;
    odinLanceBillboardMatrix = odinLanceBillboardSizeY;
    PsxSetRotMatrix((PsxTurnMatrix *)odinLanceViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)odinLanceViewMatrix);
    PsxRotTrans(place, (EffectScratchWork *)&odinLanceBillboardX, &projectionFlags);
    if (depthShift) {
        PsxVectorNormal((EffectScratchWork *)&odinLanceBillboardX, (EffectScratchWork *)&directionX);
        odinLanceBillboardX += directionX * depthShift >> 12;
        odinLanceBillboardY += directionY * depthShift >> 12;
        odinLanceBillboardZ += myDirectionZ * depthShift >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&odinLanceBillboardMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&odinLanceBillboardMatrix);
    return (int)&odinLanceBillboardMatrix;
}

/* WHAT IT DOES: Lets lightning light up the whole picture seven times before and while Odin
 *      arrives.
 * HOW: A list gives the frames of the flashes. A flash is a rectangle over the view that is
 *      white at first, half as light in the next frame and gone after it.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A4B56 ff7 FlashOdinLanceLightning */
void FlashOdinLanceLightning(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(odinLanceLightningReady & 1)) {
        odinLanceLightningReady |= 1;
        odinLanceLightningRects[0].x = battleViewX;
        odinLanceLightningRects[0].y = battleViewY;
        odinLanceLightningRects[0].width = battleViewWidth;
        odinLanceLightningRects[0].height = battleViewHeight;
    }
    if (odinLanceLightningFrames[task->state] == -1) {
        if (!odinLanceLightningLevel) {
            task->state = 0xffff;
            return;
        }
    } else if (task->frame == odinLanceLightningFrames[task->state]) {
        odinLanceLightningLevel = 0xffff;
        task->state++;
    }
    if (odinLanceLightningLevel) {
        odinLanceLightningRects[odinLanceLightningNumber].blue = odinLanceLightningLevel >> 8;
        odinLanceLightningRects[odinLanceLightningNumber].green = odinLanceLightningRects[odinLanceLightningNumber].blue;
        odinLanceLightningRects[odinLanceLightningNumber].red = odinLanceLightningRects[odinLanceLightningNumber].green;
        SetPrimitiveDepth(0.2f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)(odinLanceLightningNumber * 16 + (int)odinLanceLightningPackets));
        odinLanceLightningLevel -= 0x8000;
        if (odinLanceLightningLevel < 0) {
            odinLanceLightningLevel = 0;
        }
    }
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Makes the stage go from dark to white and back when the sky has opened.
 * HOW: One level goes from 0xFF0 to -0x1000 in 15 frames, stays for 10 and comes back to 0 in
 *      40. Above 0 it is the fade to a dark yellow, below 0 the fade to white.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A4CEC ff7 LightOdinLanceStage */
void LightOdinLanceStage(void)
{
    int fadeLevel;
    int progress;
    EffectTask *thisStageLight;
    int frames;

    thisStageLight = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        frames = thisStageLight->frame;
        if (frames < 15) {
            progress = (frames << 12) / 15;
            fadeLevel = (progress * -0x1ff0 >> 12) + 0xff0;
        } else {
            frames -= 15;
            if (frames < 10) {
                fadeLevel = -0x1000;
            } else {
                frames -= 10;
                if (frames < 40) {
                    progress = (frames << 12) / 40;
                    fadeLevel = (progress << 12 >> 12) - 0x1000;
                } else {
                    stageFadeLevel = 0;
                    thisStageLight->state = 0xffff;
                    return;
                }
            }
        }
        if (fadeLevel > 0) {
            stageColourRed = 16;
            stageColourGreen = 16;
            stageColourBlue = 0;
            stageFadeLevel = fadeLevel;
        } else {
            stageColourRed = 255;
            stageColourGreen = 255;
            stageColourBlue = 255;
            stageFadeLevel = -fadeLevel;
        }
        if (!battlePaused) {
            thisStageLight->frame++;
        }
    }
}

/* WHAT IT DOES: Starts a change of the view distance.
 * HOW: The two distances and the length are kept in the task. A short distance gives a wide
 *      view.
 * Entry: the distance at the start, the distance at the end and the frames.
 * Exit: nothing. */
/* @implements 0x004A4E16 ff7 StartOdinLanceZoom */
void StartOdinLanceZoom(s16 startDistance, s16 endDistance, s16 frames)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunOdinLanceZoom)];
    task->x = startDistance;
    task->y = endDistance;
    task->z = frames;
}

/* WHAT IT DOES: Moves the view distance evenly from one value to another.
 * HOW: Works out the share of the frames that have passed. Both calls of this scene give the
 *      same value for start and end, so the distance only jumps.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A4E5A ff7 RunOdinLanceZoom */
void RunOdinLanceZoom(void)
{
    int theProgress;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    theProgress = (task->frame << 12) / task->z;
    battleViewDistance = task->x + ((task->y - task->x) * theProgress >> 12);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= task->z) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws Odin's lance with its trail: in his hand, thrown up into the sky, on its
 *      way over the camera and falling on the target.
 * HOW: For 162 frames it hangs on body part 8 of the summon. Then it leaves the hand: in 18
 *      frames it flies 30,000 units up and forwards, faster and faster, and grows to three
 *      times its size. For 35 frames it flies through the layers of the sky, 20,000 units high,
 *      slower and slower, while it shrinks from 15 times its size to nearly its own. After 45
 *      frames without a picture it falls on the target in 5 frames, 3000 units each, and stays
 *      there until 30 more have passed. The lance is made of two models. Two points of it are
 *      noted every frame, and a red quad from black to dark red is drawn between the present
 *      and the last pair, but not in the first frame after a jump.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A4EEB ff7 MoveOdinLance */
void MoveOdinLance(void)
{
    PsxTurnMatrix *theLanceMatrix;
    int share;
    int unused;
    PsxShadedQuad *trailQuad;
    MovingEffectTask *lance;
    PsxTurnMatrix *partMatrix;
    int myFrames;

    lance = (MovingEffectTask *)&effectTasks[currentEffectTask];
    partMatrix = (PsxTurnMatrix *)odinLanceHandMatrix;
    if (!(odinLanceWorkReady & 1)) {
        odinLanceWorkReady |= 1;
        odinLanceWork = (EffectScratchVector *)GetScratchpad(0);
    }
    battlePacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    odinLanceLightningRects[0].lanceModel = (int)GetDrawingOfSet(9, odinLanceDrawings);
    odinLanceSecondModel = GetDrawingOfSet(11, odinLanceDrawings);
    GetActorBoneMatrix(3, 8, partMatrix);
    myFrames = lance->frame;
    if (myFrames < 162) {
        theLanceMatrix = partMatrix;
    } else {
        myFrames -= 162;
        if (myFrames < 18) {
            if (!myFrames) {
                MakeMatrixRelative((PsxTurnMatrix *)odinLanceViewMatrix, partMatrix, (PsxTurnMatrix *)&odinLanceMatrix);
                lance->x = odinLanceX;
                lance->y = odinLanceY;
                lance->z = odinLanceZ;
                odinLanceWork->x = 0x7cb;
                odinLanceWork->y = 0;
                odinLanceWork->z = 0;
                PsxRotMatrixYXZ(odinLanceWork, (PsxMatrix *)&odinLanceMatrix);
                lance->stepX = 0;
                lance->stepY = PsxCos(0x7cb) * 0x7530 >> 12;
                lance->stepZ = PsxSin(0x7cb) * 0x7530 >> 12;
            }
            if (!battlePaused) {
                share = (myFrames << 12) / 18;
                share = EaseOdinLanceMove(share, -896);
                odinLanceX = lance->x + (lance->stepX * share >> 12);
                odinLanceY = lance->y + (lance->stepY * share >> 12);
                odinLanceZ = lance->z + (lance->stepZ * share >> 12);
            }
            PsxCompMatrix((PsxMatrix *)odinLanceViewMatrix, (char *)&odinLanceMatrix, (PsxMatrixNode *)((int)odinLanceWork + 24));
            share = (myFrames << 12) / 18;
            share = EaseOdinLanceMove(share, -640);
            odinLanceWork->scaleZ = (share << 13 >> 12) + 0x1000;
            odinLanceWork->scaleY = odinLanceWork->scaleZ;
            odinLanceWork->scaleX = odinLanceWork->scaleY;
            PsxScaleMatrix((PsxMatrix *)((int)odinLanceWork + 24), (ScaleWork *)((int)odinLanceWork + 8));
            theLanceMatrix = (PsxTurnMatrix *)((int)odinLanceWork + 24);
            odinLanceTrailOn = 0;
        } else {
            myFrames -= 18;
            if (myFrames < 35) {
                if (!myFrames) {
                    odinLanceWork->x = 0x540;
                    odinLanceWork->y = 0;
                    odinLanceWork->z = 0;
                    PsxRotMatrixYXZ(odinLanceWork, (PsxMatrix *)&odinLanceMatrix);
                    lance->stepX = 0;
                    lance->stepY = PsxCos(0x540) * 0x1b58 >> 12;
                    lance->stepZ = PsxSin(0x540) * 0x1b58 >> 12;
                    lance->x = 0;
                    lance->y = -0x4e20 - lance->stepY;
                    lance->z = 0 - lance->stepZ;
                    lance->stepX = 0;
                    lance->stepY = lance->stepY * 35 / 20;
                    lance->stepZ = lance->stepZ * 35 / 20;
                    odinLanceTrailOn = 0;
                }
                if (!battlePaused) {
                    share = (myFrames << 12) / 35;
                    share = EaseOdinLanceMove(share, 511);
                    odinLanceX = lance->x + (lance->stepX * share >> 12);
                    odinLanceY = lance->y + (lance->stepY * share >> 12);
                    odinLanceZ = lance->z + (lance->stepZ * share >> 12);
                }
                PsxCompMatrix((PsxMatrix *)odinLanceViewMatrix, (char *)&odinLanceMatrix, (PsxMatrixNode *)((int)odinLanceWork + 24));
                share = (myFrames << 12) / 35;
                share = EaseOdinLanceMove(share, 0x4ff);
                odinLanceWork->scaleZ = (share * -0xee00 >> 12) + 0xf000;
                odinLanceWork->scaleY = odinLanceWork->scaleZ;
                odinLanceWork->scaleX = odinLanceWork->scaleY;
                PsxScaleMatrix((PsxMatrix *)((int)odinLanceWork + 24), (ScaleWork *)((int)odinLanceWork + 8));
                odinLanceGripShift = 0xa79 - (odinLanceWork->scaleY * 0xa79 >> 12);
                PsxCompMatrix((PsxMatrix *)((int)odinLanceWork + 24), odinLanceGripMatrix, (PsxMatrixNode *)((int)odinLanceWork + 24));
                theLanceMatrix = (PsxTurnMatrix *)((int)odinLanceWork + 24);
            } else {
                myFrames -= 35;
                if (myFrames < 45) {
                    if (!battlePaused) {
                        lance->frame++;
                    }
                    return;
                }
                myFrames -= 45;
                if (myFrames < 35) {
                    if (!myFrames) {
                        odinLanceX = 0;
                        odinLanceY = -0x4524;
                        odinLanceZ = 0xd48;
                        odinLanceWork->x = 0;
                        odinLanceWork->y = 0;
                        odinLanceWork->z = 0;
                        PsxRotMatrixYXZ(odinLanceWork, (PsxMatrix *)&odinLanceMatrix);
                        odinLanceTrailOn = 0;
                    }
                    if (myFrames < 5 && !battlePaused) {
                        odinLanceY += 0xbb8;
                    }
                    PsxCompMatrix((PsxMatrix *)odinLanceViewMatrix, (char *)&odinLanceMatrix, (PsxMatrixNode *)((int)odinLanceWork + 24));
                    theLanceMatrix = (PsxTurnMatrix *)((int)odinLanceWork + 24);
                } else {
                    lance->state = 0xffff;
                    return;
                }
            }
        }
    }
    PsxSetRotMatrix(theLanceMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)theLanceMatrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&odinLanceLightningRects[0].lanceModel, battleOrderingTable + 112, 12, battlePacketPointer);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&odinLanceSecondModel, battleOrderingTable + 48, 12, battlePacketPointer);
    MakeMatrixRelative((PsxTurnMatrix *)odinLanceViewMatrix, theLanceMatrix, (PsxTurnMatrix *)((int)odinLanceWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)odinLanceWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)odinLanceWork + 24));
    UpdateGteMatrices();
    PsxRotTrans((EffectScratchVector *)odinLanceTrailPointA, (EffectScratchWork *)((int)odinLanceWork + 8), (int *)((int)odinLanceWork + 64));
    odinLanceTrailEdges[odinLanceTrailSide].point0X = odinLanceWork->scaleX;
    odinLanceTrailEdges[odinLanceTrailSide].point0Y = odinLanceWork->scaleY;
    odinLanceTrailEdges[odinLanceTrailSide].point0Z = odinLanceWork->scaleZ;
    PsxRotTrans((EffectScratchVector *)odinLanceTrailPointB, (EffectScratchWork *)((int)odinLanceWork + 8), (int *)((int)odinLanceWork + 64));
    odinLanceTrailEdges[odinLanceTrailSide].point1X = odinLanceWork->scaleX;
    odinLanceTrailEdges[odinLanceTrailSide].point1Y = odinLanceWork->scaleY;
    odinLanceTrailEdges[odinLanceTrailSide].point1Z = odinLanceWork->scaleZ;
    odinLanceTrailSide ^= 1;
    if (odinLanceTrailOn) {
        PsxSetRotMatrix((PsxTurnMatrix *)odinLanceViewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)odinLanceViewMatrix);
        UpdateGteMatrices();
        trailQuad = GetPrimitiveBuffer();
        odinLanceWork->lastValueA = (int)PsxRotAverage4((QuadCorners *)(odinLanceTrailSide * 16 + (int)&odinLanceTrailEdges[0].point0X), (SmokeEffectTask *)(odinLanceTrailSide * 16 + (int)&odinLanceTrailEdges[0].point1X), &odinLanceTrailEdges[odinLanceTrailSide ^ 1], (SmokeEffectTask *)((odinLanceTrailSide ^ 1) * 16 + (int)&odinLanceTrailEdges[0].point1X), (int)odinLanceWork + 60, (int *)((int)odinLanceWork + 64));
        if (!(odinLanceWork->lastValueC & 0x60000)) {
            trailQuad->tag = 0x8000000;
            trailQuad->colour1 = 0x3a000000;
            trailQuad->colour0 = 0x3a000000;
            trailQuad->colour3 = 0x3a400080;
            trailQuad->colour2 = 0x3a400080;
            DrawPsxPrimitive((PsxPacket *)trailQuad);
        }
    }
    odinLanceTrailOn = 1;
    if (!battlePaused) {
        lance->frame++;
    }
}

/* WHAT IT DOES: Shows Odin and his horse, moves them forwards and takes them away again.
 * HOW: The first frame asks the battle for the summon at a point 1000 high and 3000 before the
 *      middle of the scene. For 30 frames he comes out of nothing, sinks 33 and goes on 100
 *      units per frame. 150 frames later his animation is held for 35 frames, the time in which
 *      the lance is in the sky, and 24 frames after that he is taken away. The place is turned
 *      with the scene each frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004A57BD ff7 MoveOdinLanceRider */
void MoveOdinLanceRider(void)
{
    ShownActor *rider;
    ImpactRecord *report;
    EffectTask *theRiderTask;
    int frames;

    theRiderTask = &effectTasks[currentEffectTask];
    rider = (ShownActor *)summonActor;
    if (!(odinLanceRiderWorkReady & 1)) {
        odinLanceRiderWorkReady |= 1;
        odinLanceRiderWork = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        frames = theRiderTask->frame;
        if (!frames) {
            odinLanceRiderY = 0xfc18;
            odinLanceRiderZ = 0xf448;
            report = NewEffectMessage(1);
            PsxApplyMatrixSV((PsxMatrix *)odinLanceSceneMatrix, (EffectScratchVector *)odinLanceRiderPlace, odinLanceRiderWork);
            report->x = odinLanceSceneX + odinLanceRiderWork->x;
            report->y = odinLanceSceneY + odinLanceRiderWork->y;
            report->z = odinLanceSceneZ + odinLanceRiderWork->z;
            report->angle = odinLanceSceneTurnY + 0x800;
            rider->blue = 0;
            rider->green = 0;
            rider->red = 0;
        }
        if (frames < 30) {
            if (frames < 30) {
                rider->transparency = ((frames + 1 << 12) / 30 * -0x1000 >> 12) + 0x1000;
            }
            odinLanceRiderY += 33;
            odinLanceRiderZ += 100;
        } else {
            frames -= 30;
            if (frames < 150) {
            } else {
                frames -= 150;
                if (frames < 35) {
                    if (!frames) {
                        rider->displayFlags |= 2;
                    }
                } else {
                    frames -= 35;
                    if (frames < 40) {
                        if (!frames) {
                            rider->displayFlags &= 0xfd;
                        }
                        if (frames == 24) {
                            NewEffectMessage(2);
                            theRiderTask->state = 0xffff;
                        }
                    }
                }
            }
        }
        PsxApplyMatrixSV((PsxMatrix *)odinLanceSceneMatrix, (EffectScratchVector *)odinLanceRiderPlace, odinLanceRiderWork);
        rider->x = odinLanceSceneX + odinLanceRiderWork->x;
        rider->y = odinLanceSceneY + odinLanceRiderWork->y;
        rider->z = odinLanceSceneZ + odinLanceRiderWork->z;
        theRiderTask->frame++;
    }
}
