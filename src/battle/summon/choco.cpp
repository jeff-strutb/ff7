#include "game.h"

/* WHAT IT DOES: Takes the eyes out of one part of the model of the chocobo and Mog.
 * HOW: Goes through the groups of polygons of the part and counts those with a texture over all
 *      parts. The third and the fourth of them lose their drawing; what stood there and where
 *      it stood is remembered. The pictures of turning eyes are drawn there instead.
 * Entry: the record of the hidden eyes and the polygon set of the part.
 * Exit: nothing. */
/* @implements 0x00509730 ff7 HideChocoboMogEyes */
void HideChocoboMogEyes(ChocoboMogHiddenEyes *record, ChocoboMogPolygonSet *polygonSet)
{
    ChocoboMogPolygonGroup *polygonGroup;
    int i;
    ChocoboMogHiddenEyes *hidden;

    hidden = record;
    if (polygonSet) {
        polygonGroup = polygonSet->polygons->groups;
        if (polygonGroup) {
            for (i = 0; i < polygonSet->polygons->groupCount; i++) {
                if (polygonGroup->hasTexture) {
                    if (hidden->texturedCount == 2) {
                        hidden->firstDrawing = polygonSet->groupDrawings[i];
                        hidden->firstPlace = (int)polygonSet->groupDrawings + i * 4;
                        polygonSet->groupDrawings[i] = 0;
                        hidden->isHidden = 1;
                    }
                    if (hidden->texturedCount == 3) {
                        hidden->secondDrawing = polygonSet->groupDrawings[i];
                        hidden->secondPlace = (int)polygonSet->groupDrawings + i * 4;
                        polygonSet->groupDrawings[i] = 0;
                        hidden->isHidden = 1;
                    }
                    hidden->texturedCount++;
                }
                *(int *)&polygonGroup += 56;
            }
        }
    }
}

/* WHAT IT DOES: Puts the eyes back into the model of the chocobo and Mog.
 * HOW: Does so only when they were taken out.
 * Entry: nothing.
 * Exit: nothing; the two drawings stand in the model again. */
/* @implements 0x0050983A ff7 RestoreChocoboMogEyes */
void RestoreChocoboMogEyes(void)
{
    if (chocoboMogEyesHidden) {
        *chocoboMogFirstEyePlace = chocoboMogFirstEye;
        *chocoboMogSecondEyePlace = chocoboMogSecondEye;
        chocoboMogEyesHidden = 0;
    }
}

/* WHAT IT DOES: Takes the eyes out of the model of the chocobo and Mog, once.
 * HOW: Does nothing when they are out already. Starts the count at 0 and calls the routine for
 *      every part of the skeleton.
 * Entry: the skeleton of the summon's model.
 * Exit: nothing. */
/* @implements 0x0050986C ff7 TakeChocoboMogEyes */
void TakeChocoboMogEyes(int skeleton)
{
    int notUsed;
    int record;

    if (!chocoboMogEyesHidden) {
        chocoboMogTexturedCount = 0;
        record = (int)&chocoboMogEyesHidden;
        ForEachSkeletonPart(record, (int)HideChocoboMogEyes, (Skeleton *)skeleton);
    }
}

/* WHAT IT DOES: Loads the drawings and the sounds of the summon of the chocobo and Mog.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      Asks for the 19 drawings of the folder SUMMON/CHOCO with keep kind 0: 16 pictures of
 *      smoke, the stars, the turning eyes and the picture of the crash.
 * Entry: none; reads battleResources.
 * Exit: nothing; chocoboMogDrawings remembers the set. */
/* @implements 0x005098A5 ff7 LoadChocoboMogDrawings */
void LoadChocoboMogDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *options;
    void *drawingFilesRef;

    if (battleResources && !chocoboMogDrawings) {
        fileCount = 19;
        drawingFilesRef = chocoboMogDrawingFiles;
        drawResources = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("SUMMON/CHOCO", folderPath);
        LoadDrawingSet((void *)fileCount, drawingFilesRef, options, (int *)&chocoboMogDrawings, (void *)drawResources);
        LoadSoundSets(chocoboMogSounds);
    }
}

/* WHAT IT DOES: Starts the summon Choco/Mog, DeathBlow.
 * HOW: Loads the drawings when needed, puts the chocobo 15000 before the targets and starts the
 *      scene.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00509946 ff7 StartChocoboMogSummon */
int StartChocoboMogSummon(int targetMask, int actor)
{
    LoadChocoboMogDrawings();
    chocoboMogY = 0;
    chocoboMogX = chocoboMogY;
    chocoboMogZ = 0xc568;
    StartChocoboMogScene(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Puts the scene of the chocobo and Mog in place and starts its tasks.
 * HOW: The scene stands at the middle of the targets and is turned round when they have the
 *      smaller z than the acting actor. The turn is not set back to 0 otherwise, so it stays as
 *      an earlier cast left it. One of two camera scripts is taken at random.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00509980 ff7 StartChocoboMogScene */
void StartChocoboMogScene(int targetMask, int actor)
{
    int targetsCentre;
    s16 centreZ;

    GetTargetsCentre(chocoboMogTargetMask = targetMask, (PointWork *)&targetsCentre);
    chocoboMogSceneY = 0;
    chocoboMogSceneX = chocoboMogSceneY;
    chocoboMogSceneZ = centreZ;
    if (centreZ < battleActorStates[actor].z) {
        chocoboMogSceneTurnY = 0x800;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)chocoboMogSceneTurn, (PsxMatrix *)chocoboMogSceneMatrix);
    StartEffectTask((int)RunChocoboMogScene);
    if (rand() & 0x100) {
        StartChocoboMogCamera((int)chocoboMogCameraScriptA, (int)chocoboMogSceneMatrix, actor);
    } else {
        StartChocoboMogCamera((int)chocoboMogCameraScriptB, (int)chocoboMogSceneMatrix, actor);
    }
}

/* WHAT IT DOES: Starts the task that moves the camera of the chocobo and Mog by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names actor 0.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x00509A40 ff7 StartChocoboMogCamera */
void StartChocoboMogCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunChocoboMogCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of the
 *      chocobo and Mog.
 * HOW: Eye and target each have a record with a command that runs for some frames. While one of
 *      them has no frames left, words are read from the script; bit 0x40 of a command is for
 *      the eye. 0 waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance
 *      to the other point changes evenly, 4 goes there with a steady pull, 5 goes there slower
 *      and slower by putting a quarter of a sine wave on the way twice, 6 hangs the point on an
 *      actor and a part of its body, 7 lets go of it; any other word ends the task. Then both
 *      points move on by a frame. The places are carried through the matrix of the scene; a
 *      point that hangs on an actor is only turned by it and then added to the actor's place.
 *      Without a matrix the places are used as they are.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the eye and the target of the camera are set. */
/* @implements 0x00509A80 ff7 RunChocoboMogCamera */
void RunChocoboMogCamera(void)
{
    s16 word;
    PsxShortVector *otherEnd;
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
            chocoboMogCameraEyeFramesLeft = 0;
            chocoboMogCameraTargetFramesLeft = 0;
            chocoboMogCameraEyeActor = 0xffff;
            chocoboMogCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!chocoboMogCameraEyeFramesLeft || !chocoboMogCameraTargetFramesLeft) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                chocoboMogMovingPoint = (ChocoboMogCameraPoint *)chocoboMogCameraEyeCommand;
                chocoboMogOtherPoint = (ChocoboMogCameraPoint *)chocoboMogCameraTargetCommand;
            } else {
                chocoboMogMovingPoint = (ChocoboMogCameraPoint *)chocoboMogCameraTargetCommand;
                chocoboMogOtherPoint = (ChocoboMogCameraPoint *)chocoboMogCameraEyeCommand;
            }
            chocoboMogMovingPoint->command = word & ~0xc0;
            switch ((u32)chocoboMogMovingPoint->command) {
            case 0:
                chocoboMogMovingPoint->framesLeft = ReadChocoboMogCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                chocoboMogMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                chocoboMogMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                chocoboMogMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                chocoboMogMovingPoint->framesLeft = ReadChocoboMogCameraFrames((int *)((int)cameraTask + 12));
                chocoboMogMovingPoint->stepX = (*cameraTask->script - chocoboMogMovingPoint->x) / chocoboMogMovingPoint->framesLeft;
                cameraTask->script++;
                chocoboMogMovingPoint->stepY = (*cameraTask->script - chocoboMogMovingPoint->y) / chocoboMogMovingPoint->framesLeft;
                cameraTask->script++;
                chocoboMogMovingPoint->stepZ = (*cameraTask->script - chocoboMogMovingPoint->z) / chocoboMogMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = chocoboMogOtherPoint->x - chocoboMogMovingPoint->x;
                place->y = chocoboMogOtherPoint->y - chocoboMogMovingPoint->y;
                place->z = chocoboMogOtherPoint->z - chocoboMogMovingPoint->z;
                chocoboMogMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)chocoboMogMovingPoint + 24) = *(Block8 *)((char *)chocoboMogMovingPoint + 16);
                chocoboMogMovingPoint->framesLeft = ReadChocoboMogCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                chocoboMogMovingPoint->stepX = (place->x - chocoboMogMovingPoint->x) / chocoboMogMovingPoint->framesLeft;
                chocoboMogMovingPoint->stepY = (place->y - chocoboMogMovingPoint->y) / chocoboMogMovingPoint->framesLeft;
                chocoboMogMovingPoint->stepZ = (place->z - chocoboMogMovingPoint->z) / chocoboMogMovingPoint->framesLeft;
                switch (chocoboMogOtherPoint->command) {
                case 2:
                    otherEnd->x = chocoboMogOtherPoint->x + chocoboMogOtherPoint->stepX * chocoboMogOtherPoint->framesLeft;
                    otherEnd->y = chocoboMogOtherPoint->y + chocoboMogOtherPoint->stepY * chocoboMogOtherPoint->framesLeft;
                    otherEnd->z = chocoboMogOtherPoint->z + chocoboMogOtherPoint->stepZ * chocoboMogOtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = chocoboMogOtherPoint->x;
                    otherEnd->y = chocoboMogOtherPoint->y;
                    otherEnd->z = chocoboMogOtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                chocoboMogMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - chocoboMogMovingPoint->progress) / chocoboMogMovingPoint->framesLeft;
                break;
            case 4:
                chocoboMogMovingPoint->framesLeft = ReadChocoboMogCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - chocoboMogMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - chocoboMogMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - chocoboMogMovingPoint->z;
                cameraTask->script++;
                chocoboMogMovingPoint->baseX = (place->x - chocoboMogMovingPoint->stepX * chocoboMogMovingPoint->framesLeft) * 2 / (chocoboMogMovingPoint->framesLeft * chocoboMogMovingPoint->framesLeft);
                chocoboMogMovingPoint->baseY = (place->y - chocoboMogMovingPoint->stepY * chocoboMogMovingPoint->framesLeft) * 2 / (chocoboMogMovingPoint->framesLeft * chocoboMogMovingPoint->framesLeft);
                chocoboMogMovingPoint->baseZ = (place->z - chocoboMogMovingPoint->stepZ * chocoboMogMovingPoint->framesLeft) * 2 / (chocoboMogMovingPoint->framesLeft * chocoboMogMovingPoint->framesLeft);
                break;
            case 5:
                chocoboMogMovingPoint->framesLeft = ReadChocoboMogCameraFrames((int *)((int)cameraTask + 12));
                chocoboMogMovingPoint->progress = 0;
                chocoboMogMovingPoint->progressStep = 0x1000 / chocoboMogMovingPoint->framesLeft;
                chocoboMogMovingPoint->baseX = chocoboMogMovingPoint->x;
                chocoboMogMovingPoint->baseY = chocoboMogMovingPoint->y;
                chocoboMogMovingPoint->baseZ = chocoboMogMovingPoint->z;
                chocoboMogMovingPoint->stepX = *cameraTask->script - chocoboMogMovingPoint->x;
                cameraTask->script++;
                chocoboMogMovingPoint->stepY = *cameraTask->script - chocoboMogMovingPoint->y;
                cameraTask->script++;
                chocoboMogMovingPoint->stepZ = *cameraTask->script - chocoboMogMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(chocoboMogMovingPoint->actor = *cameraTask->script++)) {
                    chocoboMogMovingPoint->actor = cameraTask->actorOrPage;
                }
                chocoboMogMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                chocoboMogMovingPoint->actor = 0xffff;
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        chocoboMogMovingPoint = (ChocoboMogCameraPoint *)chocoboMogCameraEyeCommand;
        chocoboMogOtherPoint = (ChocoboMogCameraPoint *)chocoboMogCameraTargetCommand;
        for (side = 0; side < 2; side++) {
            switch ((u32)chocoboMogMovingPoint->command) {
            case 0:
                break;
            case 4:
                chocoboMogMovingPoint->stepX += chocoboMogMovingPoint->baseX;
                chocoboMogMovingPoint->stepY += chocoboMogMovingPoint->baseY;
                chocoboMogMovingPoint->stepZ += chocoboMogMovingPoint->baseZ;
            case 2:
                chocoboMogMovingPoint->x += chocoboMogMovingPoint->stepX;
                chocoboMogMovingPoint->y += chocoboMogMovingPoint->stepY;
                chocoboMogMovingPoint->z += chocoboMogMovingPoint->stepZ;
                break;
            case 3:
                chocoboMogMovingPoint->baseX += chocoboMogMovingPoint->stepX;
                chocoboMogMovingPoint->baseY += chocoboMogMovingPoint->stepY;
                chocoboMogMovingPoint->baseZ += chocoboMogMovingPoint->stepZ;
                chocoboMogMovingPoint->progress += chocoboMogMovingPoint->progressStep;
                thisWide->x = chocoboMogOtherPoint->x - chocoboMogMovingPoint->baseX;
                thisWide->y = chocoboMogOtherPoint->y - chocoboMogMovingPoint->baseY;
                thisWide->z = chocoboMogOtherPoint->z - chocoboMogMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                chocoboMogMovingPoint->x = chocoboMogOtherPoint->x - (place->x * chocoboMogMovingPoint->progress >> 12);
                chocoboMogMovingPoint->y = chocoboMogOtherPoint->y - (place->y * chocoboMogMovingPoint->progress >> 12);
                chocoboMogMovingPoint->z = chocoboMogOtherPoint->z - (place->z * chocoboMogMovingPoint->progress >> 12);
                break;
            case 5:
                chocoboMogMovingPoint->progress += chocoboMogMovingPoint->progressStep;
                progress = chocoboMogMovingPoint->progress;
                progress = PsxSin(PsxSin(progress / 4) / 4);
                chocoboMogMovingPoint->x = chocoboMogMovingPoint->baseX + (chocoboMogMovingPoint->stepX * progress >> 12);
                chocoboMogMovingPoint->y = chocoboMogMovingPoint->baseY + (chocoboMogMovingPoint->stepY * progress >> 12);
                chocoboMogMovingPoint->z = chocoboMogMovingPoint->baseZ + (chocoboMogMovingPoint->stepZ * progress >> 12);
            }
            chocoboMogMovingPoint->framesLeft--;
            chocoboMogMovingPoint = (ChocoboMogCameraPoint *)chocoboMogCameraTargetCommand;
            chocoboMogOtherPoint = (ChocoboMogCameraPoint *)chocoboMogCameraEyeCommand;
        }
    }
    if (cameraTask->parentMatrix) {
        PsxSetRotMatrix(cameraTask->parentMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
        if (chocoboMogCameraEyeActor == -1) {
            PsxRotTrans((EffectScratchVector *)&chocoboMogCameraEyePlaceXY, thisWide, &projectionFlags);
            cameraEyeX = thisWide->x;
            cameraEyeY = thisWide->y;
            cameraEyeZ = thisWide->z;
        } else {
            PsxApplyRotMatrix((EffectScratchVector *)&chocoboMogCameraEyePlaceXY, thisWide);
            if (chocoboMogCameraEyeBone != -1) {
                GetActorBonePosition(chocoboMogCameraEyeActor, chocoboMogCameraEyeBone, (PointWork *)place);
            } else {
                place->x = battleActorStates[chocoboMogCameraEyeActor].x;
                place->y = battleActorStates[chocoboMogCameraEyeActor].y;
                place->z = battleActorStates[chocoboMogCameraEyeActor].z;
            }
            cameraEyeX = thisWide->x + place->x;
            cameraEyeY = thisWide->y + place->y;
            cameraEyeZ = thisWide->z + place->z;
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
        }
        if (chocoboMogCameraTargetActor == -1) {
            PsxRotTrans((EffectScratchVector *)&chocoboMogCameraTargetPlaceXY, thisWide, &projectionFlags);
            cameraTargetX = thisWide->x;
            cameraTargetY = thisWide->y;
            cameraTargetZ = thisWide->z;
        } else {
            PsxApplyRotMatrix((EffectScratchVector *)&chocoboMogCameraTargetPlaceXY, thisWide);
            if (chocoboMogCameraTargetBone != -1) {
                GetActorBonePosition(chocoboMogCameraTargetActor, chocoboMogCameraTargetBone, (PointWork *)place);
            } else {
                place->x = battleActorStates[chocoboMogCameraTargetActor].x;
                place->y = battleActorStates[chocoboMogCameraTargetActor].y;
                place->z = battleActorStates[chocoboMogCameraTargetActor].z;
            }
            cameraTargetX = thisWide->x + place->x;
            cameraTargetY = thisWide->y + place->y;
            cameraTargetZ = thisWide->z + place->z;
        }
    } else {
        *(int *)&cameraEyeX = chocoboMogCameraEyePlaceXY;
        *(int *)&cameraEyeZ = chocoboMogCameraEyePlaceZ;
        *(int *)&cameraTargetX = chocoboMogCameraTargetPlaceXY;
        *(int *)&cameraTargetZ = chocoboMogCameraTargetPlaceZ;
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table, counted from 1, that an effect can
 *      fill; nothing fills it in this one.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x0050A916 ff7 ReadChocoboMogCameraFrames */
s16 ReadChocoboMogCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = chocoboMogCameraFrameTable[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Leads the summon of the chocobo and Mog from the run to the damage.
 * HOW: Works out the matrix of the scene as the camera sees it, then starts the parts by the
 *      frame. 4 asks for the creature, 5 lets it run with dust and sound, 65 is the crash with
 *      its picture, smoke and sound, 85 shows the stars round the head and the turning eyes,
 *      133 sends the creature away, 135 hits the targets. 150 ends it, gives back the sounds
 *      and puts the eyes back into the model.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050A950 ff7 RunChocoboMogScene */
void RunChocoboMogScene(void)
{
    EffectTask *newTask;
    int target;
    ImpactRecord *message;
    EffectTask *sceneTask;
    int phaseFrame;

    sceneTask = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, chocoboMogSceneMatrix, (PsxMatrixNode *)chocoboMogViewMatrix);
    if (battlePaused) {
    } else {
        phaseFrame = sceneTask->frame;
        if (phaseFrame < 5) {
            if (phaseFrame == 4) {
                message = NewEffectMessage(1);
                message->x = 0;
                message->y = 0;
                message->z = chocoboMogSceneZ - 0x3a98;
                message->angle = chocoboMogSceneTurnY + 0x800;
            }
        } else {
            phaseFrame -= 5;
            if (phaseFrame < 20) {
                if (!phaseFrame) {
                    newTask = &effectTasks[StartEffectTask((int)StartChocoboMogRunSmoke)];
                    StartEffectTask((int)MoveChocoboMog);
                }
                if (!phaseFrame) {
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                phaseFrame -= 20;
                if (phaseFrame < 20) {
                } else {
                    phaseFrame -= 20;
                    if (phaseFrame < 20) {
                    } else {
                        phaseFrame -= 20;
                        if (phaseFrame < 20) {
                            if (!phaseFrame) {
                                newTask = &effectTasks[StartEffectTask((int)RunChocoboMogCrashPicture)];
                                newTask = &effectTasks[StartEffectTask((int)StartChocoboMogCrashSmoke)];
                            }
                            if (!phaseFrame) {
                                PlayEffectSound(34, 64, 1);
                            }
                        } else {
                            phaseFrame -= 20;
                            if (phaseFrame < 25) {
                                if (!phaseFrame) {
                                    newTask = &effectTasks[StartEffectTask((int)DrawChocoboMogStars)];
                                    newTask->x = 50;
                                    newTask->y = 0xfe0c;
                                    newTask->z = 0xec78;
                                    newTask = &effectTasks[StartEffectTask((int)DrawChocoboMogEyes)];
                                }
                            } else {
                                phaseFrame -= 25;
                                if (phaseFrame < 5) {
                                } else {
                                    phaseFrame -= 5;
                                    if (phaseFrame < 20) {
                                        if (phaseFrame == 18) {
                                            message = NewEffectMessage(2);
                                        }
                                    } else {
                                        phaseFrame -= 20;
                                        if (phaseFrame < 15) {
                                            if (!phaseFrame) {
                                                for (target = 0; target < 10; target++) {
                                                    if (chocoboMogTargetMask & 1 << target) {
                                                        ShowTargetHit(target);
                                                    }
                                                }
                                            }
                                        } else {
                                            sceneTask->state = 0xffff;
                                            UnloadSoundEffect(589, 15);
                                            UnloadSoundEffect(590, 15);
                                            UnloadSoundEffect(591, 15);
                                            UnloadSoundEffect(592, 15);
                                            UnloadSoundEffect(593, 15);
                                            UnloadSoundEffect(594, 15);
                                            RestoreChocoboMogEyes();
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

/* WHAT IT DOES: Lets dust fly up behind the running chocobo.
 * HOW: Starts three puffs a frame at the chocobo's place for 60 frames, with a random
 *      direction, speed, rise and size.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0050AC4A ff7 StartChocoboMogRunSmoke */
void StartChocoboMogRunSmoke(void)
{
    int thisSizeRandom;
    int riseRandom;
    int speedRandomHere;
    MovingEffectTask *puffHeld;
    int index;
    int outSpeed;
    EffectTask *task;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (index = 0; index < 3; index++) {
        puffHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunChocoboMogRunSmoke)];
        puffHeld->x = chocoboMogX;
        puffHeld->y = chocoboMogY;
        puffHeld->z = chocoboMogZ;
        if (0) {
            speedRandomHere = 200;
        } else {
            speedRandomHere = rand() % 100 + 100;
        }
        outSpeed = speedRandomHere;
        angle = rand() & 0x7ff;
        puffHeld->stepX = PsxCos(angle) * outSpeed >> 12;
        if (0) {
            riseRandom = 50;
        } else {
            riseRandom = rand() % 30 + 20;
        }
        puffHeld->stepY = -riseRandom;
        puffHeld->stepZ = -PsxSin(angle) * outSpeed >> 12;
        if (0) {
            thisSizeRandom = 0x1800;
        } else {
            thisSizeRandom = rand() % 0x800 + 0x1000;
        }
        puffHeld->valueC = thisSizeRandom;
    }
    task->frame++;
    if (task->frame >= 60) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves one puff of dust behind the running chocobo.
 * HOW: Shows one of 16 pictures a frame. Along the ground the puff loses an eighth of its speed
 *      each frame, its rise stays.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050ADD0 ff7 RunChocoboMogRunSmoke */
void RunChocoboMogRunSmoke(void)
{
    MovingEffectTask *puff;

    puff = (MovingEffectTask *)&effectTasks[currentEffectTask];
    SetChocoboMogSpriteMatrix((EffectScratchVector *)((int)puff + 4), puff->valueC, 0);
    chocoboMogRunSmokeCuts = GetSecondOfSet(chocoboMogSmokePictures[puff->frame], chocoboMogDrawings);
    chocoboMogRunSmokePicture = GetSpriteOfSet(chocoboMogSmokePictures[puff->frame], chocoboMogDrawings);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&chocoboMogRunSmokeCuts, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        puff->frame++;
        if (puff->frame >= 16) {
            puff->state = 0xffff;
        } else {
            puff->x += puff->stepX;
            puff->y += puff->stepY;
            puff->z += puff->stepZ;
            puff->stepX = puff->stepX * 0xe00 >> 12;
            puff->stepZ = puff->stepZ * 0xe00 >> 12;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for a scaled picture of the chocobo and Mog that faces the
 *      camera at a point.
 * HOW: The turn has only the scale on its diagonal. The point goes through the matrix of the
 *      scene and can be moved along the line of sight. The matrix is then made the present one.
 * Entry: the point, the scale with 0x1000 for 1, and how far to move the point from the camera,
 *        below 0 for nearer.
 * Exit: the matrix, which the next call uses again. */
/* @implements 0x0050AF12 ff7 SetChocoboMogSpriteMatrix */
int SetChocoboMogSpriteMatrix(EffectScratchVector *place, s16 scale, int pushBack)
{
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int flags;

    chocoboMogSpriteM22 = scale;
    chocoboMogSpriteM11 = chocoboMogSpriteM22;
    chocoboMogSpriteM00 = chocoboMogSpriteM11;
    PsxSetRotMatrix((PsxTurnMatrix *)chocoboMogViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)chocoboMogViewMatrix);
    PsxRotTrans(place, (EffectScratchWork *)&chocoboMogSpriteX, &flags);
    if (pushBack) {
        PsxVectorNormal((EffectScratchWork *)&chocoboMogSpriteX, (EffectScratchWork *)&directionX);
        chocoboMogSpriteX += directionX * pushBack >> 12;
        chocoboMogSpriteY += directionY * pushBack >> 12;
        chocoboMogSpriteZ += oneSightZ * pushBack >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&chocoboMogSpriteM00);
    PsxSetTransMatrix((PsxMatrixNode *)&chocoboMogSpriteM00);
    return (int)&chocoboMogSpriteM00;
}

/* WHAT IT DOES: Shows the picture of the crash over the screen.
 * HOW: Straight before the camera at eight times the distance of the screen. It grows to double
 *      size in three frames and back in four, over and over, for 20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050AFED ff7 RunChocoboMogCrashPicture */
void RunChocoboMogCrashPicture(void)
{
    EffectTask *task;
    int pulseFrame;

    task = &effectTasks[currentEffectTask];
    chocoboMogCrashPicture = GetSpriteOfSet(18, chocoboMogDrawings);
    pulseFrame = task->frame % 7;
    if (pulseFrame < 3) {
        chocoboMogCrashM11 = (pulseFrame << 12) / 3 + 0x1000;
        chocoboMogCrashM00 = chocoboMogCrashM11;
    } else {
        pulseFrame -= 3;
        chocoboMogCrashM11 = pulseFrame * -0x1000 / 4 + 0x2000;
        chocoboMogCrashM00 = chocoboMogCrashM11;
    }
    chocoboMogCrashZ = PsxReadGeomScreen() * 8;
    PsxSetRotMatrix((PsxTurnMatrix *)&chocoboMogCrashM00);
    PsxSetTransMatrix((PsxMatrixNode *)&chocoboMogCrashM00);
    battlePacketPointer = DrawEffectSprite((SpriteRectRequest *)chocoboMogCrashRequest, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Lets the chocobo run at the targets and then sit beside them.
 * HOW: Runs 15000 along z in 60 frames. 19 frames later it is turned by a quarter and put 5000
 *      before the targets and 750 to the side. Its place in the scene is turned into a place in
 *      the battle every frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the place of the summon is set. */
/* @implements 0x0050B113 ff7 MoveChocoboMog */
void MoveChocoboMog(void)
{
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    if (!(chocoboMogMoveWorkReady & 1)) {
        chocoboMogMoveWorkReady |= 1;
        chocoboMogMoveWork = GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        phaseFrame = task->frame;
        if (phaseFrame < 60) {
            chocoboMogZ = phaseFrame * 0x3a98 / 60 - 0x3a98;
        } else {
            phaseFrame -= 60;
            if (phaseFrame < 20) {
                if (phaseFrame == 19) {
                    effectCreatureTurnY += 0x400;
                    chocoboMogZ = 0xec78;
                    chocoboMogX = 0xfd12;
                }
            } else {
                phaseFrame -= 20;
                if (phaseFrame < 50) {
                } else {
                    task->state = 0xffff;
                    return;
                }
            }
        }
        PsxSetRotMatrix((PsxTurnMatrix *)chocoboMogSceneMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)chocoboMogSceneMatrix);
        PsxRotTrans((EffectScratchVector *)&chocoboMogX, (EffectScratchWork *)chocoboMogMoveWork, (int *)((int)chocoboMogMoveWork + 16));
        summonActorX = chocoboMogMoveWork->corner0X;
        summonActorY = chocoboMogMoveWork->corner0Z;
        summonActorZ = chocoboMogMoveWork->corner1X;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws four stars that circle over the chocobo's head after the crash.
 * HOW: They stand on a circle of 150 that turns by 64 a frame, for 35 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050B267 ff7 DrawChocoboMogStars */
void DrawChocoboMogStars(void)
{
    int index;
    EffectTask *task;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (!(chocoboMogStarWorkReady & 1)) {
        chocoboMogStarWorkReady |= 1;
        chocoboMogStarWork = (EffectScratchVector *)GetScratchpad(0);
    }
    chocoboMogStarCuts = GetSecondOfSet(16, chocoboMogDrawings);
    chocoboMogStarPicture = GetSpriteOfSet(16, chocoboMogDrawings);
    angle = task->stepY;
    for (index = 0; index < 4; index++) {
        chocoboMogStarWork->x = task->x + (PsxSin(angle) * 150 >> 12);
        chocoboMogStarWork->y = task->y;
        chocoboMogStarWork->z = task->z + (PsxCos(angle) * 150 >> 12);
        SetChocoboMogSpriteMatrix(chocoboMogStarWork, 0x500, 0);
        battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&chocoboMogStarCuts, battleOrderingTable + 112, 12, battlePacketPointer);
        angle += 0x400;
    }
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 35) {
            task->state = 0xffff;
        } else {
            task->stepY += 64;
        }
    }
}

/* WHAT IT DOES: Lets smoke rise where the chocobo crashed.
 * HOW: Starts three puffs a frame for 50 frames at random places before the targets, with a
 *      random rise and size.
 * Entry: none; reads the running effect task.
 * Exit: nothing; tasks are started. */
/* @implements 0x0050B3F3 ff7 StartChocoboMogCrashSmoke */
void StartChocoboMogCrashSmoke(void)
{
    int thisSizeRandom;
    int riseRandom;
    int puffZ;
    int randomX;
    MovingEffectTask *myPuff;
    int i;
    EffectTask *smokeTask;

    smokeTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (i = 0; i < 3; i++) {
        myPuff = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunChocoboMogCrashSmoke)];
        if (0) {
            randomX = 0x7d0;
        } else {
            randomX = rand() % 0xfa0 - 0x7d0;
        }
        myPuff->x = randomX;
        myPuff->y = 0;
        if (0) {
            puffZ = 0;
        } else {
            puffZ = rand() % 0xbb8 - 0xbb8;
        }
        myPuff->z = puffZ;
        myPuff->stepX = 0;
        if (0) {
            riseRandom = 50;
        } else {
            riseRandom = rand() % 30 + 20;
        }
        myPuff->stepY = -riseRandom;
        myPuff->stepZ = 0;
        if (0) {
            thisSizeRandom = 0x3000;
        } else {
            thisSizeRandom = rand() % 0x2000 + 0x1000;
        }
        myPuff->valueC = thisSizeRandom;
    }
    smokeTask->frame++;
    if (smokeTask->frame >= 50) {
        smokeTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Lets one puff of smoke of the crash rise.
 * HOW: Shows one of 16 pictures a frame and moves up evenly.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050B560 ff7 RunChocoboMogCrashSmoke */
void RunChocoboMogCrashSmoke(void)
{
    ShownEffectTask *puff;

    puff = (ShownEffectTask *)&effectTasks[currentEffectTask];
    SetChocoboMogSpriteMatrix((EffectScratchVector *)((int)puff + 4), puff->valueC, 0);
    chocoboMogCrashSmokeCuts = GetSecondOfSet(chocoboMogSmokePictures[puff->frame], chocoboMogDrawings);
    chocoboMogCrashSmokePicture = GetSpriteOfSet(chocoboMogSmokePictures[puff->frame], chocoboMogDrawings);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&chocoboMogCrashSmokeCuts, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        puff->frame++;
        if (puff->frame >= 16) {
            puff->state = 0xffff;
        } else {
            puff->y += puff->stepY;
        }
    }
}

/* WHAT IT DOES: Draws the turning eyes of the dizzy chocobo.
 * HOW: Takes the eyes out of the model first. The two places hang on bone 13 of the summon, 50
 *      to each side; the eight frames of the picture run over and over, for 50 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050B646 ff7 DrawChocoboMogEyes */
void DrawChocoboMogEyes(void)
{
    int headMatrix[8];
    int flags;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    if (summonActorModel) {
        TakeChocoboMogEyes(summonActorModel[1]);
    }
    chocoboMogEyeCuts = GetSecondOfSet(17, chocoboMogDrawings);
    chocoboMogEyePicture = GetSpriteOfSet(17, chocoboMogDrawings);
    GetActorBoneMatrix(3, 13, (PsxTurnMatrix *)headMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)headMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)headMatrix);
    PsxRotTrans((EffectScratchVector *)chocoboMogFirstEyePoint, (EffectScratchWork *)chocoboMogFirstEyeShift, &flags);
    PsxRotTrans((EffectScratchVector *)chocoboMogSecondEyePoint, (EffectScratchWork *)chocoboMogSecondEyeShift, &flags);
    chocoboMogEyeFrame = oneTask->frame & 7;
    PsxSetRotMatrix((PsxTurnMatrix *)chocoboMogFirstEyeMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)chocoboMogFirstEyeMatrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&chocoboMogEyeCuts, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    PsxSetRotMatrix((PsxTurnMatrix *)chocoboMogSecondEyeMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)chocoboMogSecondEyeMatrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&chocoboMogEyeCuts, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        oneTask->frame++;
        if (oneTask->frame >= 50) {
            oneTask->state = 0xffff;
        }
    }
}
