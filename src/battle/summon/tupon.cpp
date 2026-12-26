#include "game.h"

/* WHAT IT DOES: Loads the drawings of this summon: 25 drawings (eyes, sky, wind, smoke and the
 *      pictures of the funnel) from the folder SUMMON/tupon.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0. The sounds of the summon are loaded as well.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004D5620 ff7 LoadTyphonDrawings */
void LoadTyphonDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !typhonDrawings) {
        fileCount = 25;
        files = typhonDrawingFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SUMMON/tupon", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&typhonDrawings, (void *)drawResources);
        LoadSoundSets(typhonSounds);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of the summon Typhon.
 * HOW: Clears the matrix and the turn of the scene, the sway of the lowest ring of the funnel
 *      and the number of holes in the ground, then starts the scene.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x004D56C1 ff7 StartTyphonSummon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartTyphonSummon(int targetMask, int actor)
{
    memset(&typhonSceneMatrix, 0, 30);
    typhonSceneTurnZ = 0;
    typhonSceneTurnY = typhonSceneTurnZ;
    typhonSceneTurnX = typhonSceneTurnY;
    typhonTiltPhaseZ = 0;
    typhonTiltPhaseY = typhonTiltPhaseZ;
    typhonTiltPhaseX = typhonTiltPhaseY;
    typhonTiltSpeedPhaseZ = 0;
    typhonTiltSpeedPhaseY = typhonTiltSpeedPhaseZ;
    typhonTiltSpeedPhaseX = typhonTiltSpeedPhaseY;
    typhonHoleCount = 0;
    StartTyphonScene(targetMask, actor);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the scene, the ground pieces and the camera of Typhon.
 * HOW: The scene has its middle on the line x = 0, 7000 units from the middle of the targets on
 *      the actor's side, and is turned round when the actor has the larger z. The heights of
 *      all ten actors are saved, because the targets fall to the sky later. When a target is
 *      not hit, 15 frames are put in the table of the camera script, otherwise 0. Bit 8 of the
 *      stage's hide flags is set.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing; the tasks run. */
/* @implements 0x004D575F ff7 StartTyphonScene */
void StartTyphonScene(int targetMask, int actor)
{
    int actorIndex;
    int thisCentre;
    s16 centreZ;

    LoadTyphonDrawings();
    GetTargetsCentre(typhonTargetMask = targetMask, (PointWork *)&thisCentre);
    if (centreZ < battleActorStates[actor].z) {
        typhonSceneTurnY = 0x800;
        typhonSceneZ = centreZ + 0x1b58;
    } else {
        typhonSceneZ = centreZ - 0x1b58;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&typhonSceneTurnX, (PsxMatrix *)&typhonSceneMatrix);
    for (actorIndex = 0; actorIndex < 10; actorIndex++) {
        typhonActorHeights[actorIndex] = battleActorStates[actorIndex].y;
    }
    ClearTyphonPieces();
    StartEffectTask((int)RunTyphonPieces);
    if (typhonTargetMask & ~hitTargetMask) {
        typhonMissFrames = 15;
    } else {
        typhonMissFrames = 0;
    }
    StartTyphonCamera((int)typhonCameraScript, (int)&typhonSceneMatrix, actor);
    StartEffectTask((int)RunTyphonScene);
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera of Typhon by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names no actor.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x004D587C ff7 StartTyphonCamera */
void StartTyphonCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunTyphonCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of Typhon.
 * HOW: Eye and target each have a record with a command that runs for some frames. When one has
 *      no frames left, words are read from the script; bit 0x40 of a command is for the eye. 0
 *      waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance to the other
 *      point changes evenly, 4 goes there with a steady pull, 5 goes there along a sine curve
 *      that slows down at the end, bent once more for each pass the script asks for, 6 hangs
 *      the point on an actor and a part of its body, 7 lets go of it, 8 leaves the camera alone
 *      for some frames; any other word ends the task. Then both points move on by a frame. The
 *      places are carried through the matrix of the scene; a point that hangs on an actor is
 *      only turned by it and then added to the actor's place. Without a matrix the places are
 *      used as they are.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; cameraEye and cameraTarget are set. */
/* @implements 0x004D58BC ff7 RunTyphonCamera */
void RunTyphonCamera(void)
{
    s16 word;
    int curUnused[64];
    PsxShortVector *otherEnd;
    int pass;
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
            typhonCameraEyeCommandFrames = 0;
            typhonCameraTargetCommandFrames = 0;
            typhonCameraEyeActor = 0xffff;
            typhonCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!typhonCameraEyeCommandFrames || !typhonCameraTargetCommandFrames) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                typhonMovingPoint = (TyphonCameraPoint *)&typhonCameraEye;
                typhonOtherPoint = (TyphonCameraPoint *)&typhonCameraTarget;
            } else {
                typhonMovingPoint = (TyphonCameraPoint *)&typhonCameraTarget;
                typhonOtherPoint = (TyphonCameraPoint *)&typhonCameraEye;
            }
            typhonMovingPoint->command = word & ~0xc0;
            switch ((u32)typhonMovingPoint->command) {
            case 0:
                typhonMovingPoint->framesLeft = ReadTyphonCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                typhonMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                typhonMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                typhonMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                typhonMovingPoint->framesLeft = ReadTyphonCameraFrames((int *)((int)cameraTask + 12));
                typhonMovingPoint->stepX = (*cameraTask->script - typhonMovingPoint->x) / typhonMovingPoint->framesLeft;
                cameraTask->script++;
                typhonMovingPoint->stepY = (*cameraTask->script - typhonMovingPoint->y) / typhonMovingPoint->framesLeft;
                cameraTask->script++;
                typhonMovingPoint->stepZ = (*cameraTask->script - typhonMovingPoint->z) / typhonMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = typhonOtherPoint->x - typhonMovingPoint->x;
                place->y = typhonOtherPoint->y - typhonMovingPoint->y;
                place->z = typhonOtherPoint->z - typhonMovingPoint->z;
                typhonMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)typhonMovingPoint + 24) = *(Block8 *)((char *)typhonMovingPoint + 16);
                typhonMovingPoint->framesLeft = ReadTyphonCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                typhonMovingPoint->stepX = (place->x - typhonMovingPoint->x) / typhonMovingPoint->framesLeft;
                typhonMovingPoint->stepY = (place->y - typhonMovingPoint->y) / typhonMovingPoint->framesLeft;
                typhonMovingPoint->stepZ = (place->z - typhonMovingPoint->z) / typhonMovingPoint->framesLeft;
                switch (typhonOtherPoint->command) {
                case 2:
                    otherEnd->x = typhonOtherPoint->x + typhonOtherPoint->stepX * typhonOtherPoint->framesLeft;
                    otherEnd->y = typhonOtherPoint->y + typhonOtherPoint->stepY * typhonOtherPoint->framesLeft;
                    otherEnd->z = typhonOtherPoint->z + typhonOtherPoint->stepZ * typhonOtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = typhonOtherPoint->x;
                    otherEnd->y = typhonOtherPoint->y;
                    otherEnd->z = typhonOtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                typhonMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - typhonMovingPoint->progress) / typhonMovingPoint->framesLeft;
                break;
            case 4:
                typhonMovingPoint->framesLeft = ReadTyphonCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - typhonMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - typhonMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - typhonMovingPoint->z;
                cameraTask->script++;
                typhonMovingPoint->baseX = (place->x - typhonMovingPoint->stepX * typhonMovingPoint->framesLeft) * 2 / (typhonMovingPoint->framesLeft * typhonMovingPoint->framesLeft);
                typhonMovingPoint->baseY = (place->y - typhonMovingPoint->stepY * typhonMovingPoint->framesLeft) * 2 / (typhonMovingPoint->framesLeft * typhonMovingPoint->framesLeft);
                typhonMovingPoint->baseZ = (place->z - typhonMovingPoint->stepZ * typhonMovingPoint->framesLeft) * 2 / (typhonMovingPoint->framesLeft * typhonMovingPoint->framesLeft);
                break;
            case 5:
                typhonMovingPoint->framesLeft = ReadTyphonCameraFrames((int *)((int)cameraTask + 12));
                typhonMovingPoint->easePasses = *cameraTask->script;
                cameraTask->script++;
                typhonMovingPoint->progress = 0;
                typhonMovingPoint->progressStep = 0x1000 / typhonMovingPoint->framesLeft;
                typhonMovingPoint->baseX = typhonMovingPoint->x;
                typhonMovingPoint->baseY = typhonMovingPoint->y;
                typhonMovingPoint->baseZ = typhonMovingPoint->z;
                typhonMovingPoint->stepX = *cameraTask->script - typhonMovingPoint->x;
                cameraTask->script++;
                typhonMovingPoint->stepY = *cameraTask->script - typhonMovingPoint->y;
                cameraTask->script++;
                typhonMovingPoint->stepZ = *cameraTask->script - typhonMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(typhonMovingPoint->actor = *cameraTask->script++)) {
                    typhonMovingPoint->actor = cameraTask->actorOrPage;
                }
                typhonMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                typhonMovingPoint->actor = 0xffff;
                break;
            case 8:
                typhonMovingPoint->framesLeft = ReadTyphonCameraFrames((int *)((int)cameraTask + 12));
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        typhonMovingPoint = (TyphonCameraPoint *)&typhonCameraEye;
        typhonOtherPoint = (TyphonCameraPoint *)&typhonCameraTarget;
        for (side = 0; side < 2; side++) {
            switch ((u32)typhonMovingPoint->command) {
            case 0:
                break;
            case 4:
                typhonMovingPoint->stepX += typhonMovingPoint->baseX;
                typhonMovingPoint->stepY += typhonMovingPoint->baseY;
                typhonMovingPoint->stepZ += typhonMovingPoint->baseZ;
            case 2:
                typhonMovingPoint->x += typhonMovingPoint->stepX;
                typhonMovingPoint->y += typhonMovingPoint->stepY;
                typhonMovingPoint->z += typhonMovingPoint->stepZ;
                break;
            case 3:
                typhonMovingPoint->baseX += typhonMovingPoint->stepX;
                typhonMovingPoint->baseY += typhonMovingPoint->stepY;
                typhonMovingPoint->baseZ += typhonMovingPoint->stepZ;
                typhonMovingPoint->progress += typhonMovingPoint->progressStep;
                thisWide->x = typhonOtherPoint->x - typhonMovingPoint->baseX;
                thisWide->y = typhonOtherPoint->y - typhonMovingPoint->baseY;
                thisWide->z = typhonOtherPoint->z - typhonMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                typhonMovingPoint->x = typhonOtherPoint->x - (place->x * typhonMovingPoint->progress >> 12);
                typhonMovingPoint->y = typhonOtherPoint->y - (place->y * typhonMovingPoint->progress >> 12);
                typhonMovingPoint->z = typhonOtherPoint->z - (place->z * typhonMovingPoint->progress >> 12);
                break;
            case 5:
                typhonMovingPoint->progress += typhonMovingPoint->progressStep;
                progress = typhonMovingPoint->progress;
                for (pass = 0; pass < typhonMovingPoint->easePasses; pass++) {
                    progress = PsxSin(progress / 4);
                }
                typhonMovingPoint->x = typhonMovingPoint->baseX + (typhonMovingPoint->stepX * progress >> 12);
                typhonMovingPoint->y = typhonMovingPoint->baseY + (typhonMovingPoint->stepY * progress >> 12);
                typhonMovingPoint->z = typhonMovingPoint->baseZ + (typhonMovingPoint->stepZ * progress >> 12);
            }
            typhonMovingPoint->framesLeft--;
            typhonMovingPoint = (TyphonCameraPoint *)&typhonCameraTarget;
            typhonOtherPoint = (TyphonCameraPoint *)&typhonCameraEye;
        }
    }
    if (cameraTask->parentMatrix) {
        if (typhonCameraEye != 8) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (typhonCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&typhonCameraEyeX, thisWide, &projectionFlags);
                cameraEyeX = thisWide->x;
                cameraEyeY = thisWide->y;
                cameraEyeZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&typhonCameraEyeX, thisWide);
                if (typhonCameraEyeBone != -1) {
                    GetActorBonePosition(typhonCameraEyeActor, typhonCameraEyeBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[typhonCameraEyeActor].x;
                    place->y = battleActorStates[typhonCameraEyeActor].y;
                    place->z = battleActorStates[typhonCameraEyeActor].z;
                }
                cameraEyeX = thisWide->x + place->x;
                cameraEyeY = thisWide->y + place->y;
                cameraEyeZ = thisWide->z + place->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (typhonCameraTarget != 8) {
            if (typhonCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&typhonCameraTargetX, thisWide, &projectionFlags);
                cameraTargetX = thisWide->x;
                cameraTargetY = thisWide->y;
                cameraTargetZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&typhonCameraTargetX, thisWide);
                if (typhonCameraTargetBone != -1) {
                    GetActorBonePosition(typhonCameraTargetActor, typhonCameraTargetBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[typhonCameraTargetActor].x;
                    place->y = battleActorStates[typhonCameraTargetActor].y;
                    place->z = battleActorStates[typhonCameraTargetActor].z;
                }
                cameraTargetX = thisWide->x + place->x;
                cameraTargetY = thisWide->y + place->y;
                cameraTargetZ = thisWide->z + place->z;
            }
        }
    } else {
        if (typhonCameraEye != 8) {
            *(int *)&cameraEyeX = typhonCameraEyeX;
            *(int *)&cameraEyeZ = typhonCameraEyeZ;
        }
        if (typhonCameraTarget != 8) {
            *(int *)&cameraTargetX = typhonCameraTargetX;
            *(int *)&cameraTargetZ = typhonCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table the effect can fill; here its first
 *      entry is 15 when a target is not hit, otherwise 0.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x004D67FE ff7 ReadTyphonCameraFrames */
s16 ReadTyphonCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = typhonCameraFrames[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Frees all 300 places for the pieces of the ground and their smoke.
 * HOW: Sets the routine of each place to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004D6838 ff7 ClearTyphonPieces */
void ClearTyphonPieces(void)
{
    int piece;

    for (piece = 0; piece < 300; piece++) {
        typhonPieceRoutines[piece] = 0;
    }
}

/* WHAT IT DOES: Runs the pieces of the ground and the puffs of smoke of Typhon, which are too
 *      many for the effect tasks.
 * HOW: Calls the routine of every place that has one and frees the place when the state of its
 *      record is -1. The task ends when no piece is left and no other effect runs.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D686B ff7 RunTyphonPieces */
void RunTyphonPieces(void)
{
    int index;
    s16 *taskState;
    int pieceCount;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    pieceCount = 0;
    for (index = 0; index < 300; index++) {
        if (typhonPieceRoutines[index]) {
            ((int (*)(int))typhonPieceRoutines[index])(index * 28 + (int)&typhonPieces[0].state);
            if (typhonPieces[index].state == -1) {
                typhonPieceRoutines[index] = 0;
            } else {
                pieceCount++;
            }
        }
    }
    if (!pieceCount && effectTaskCount <= 1) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Runs the summon Typhon frame by frame: wind brings him, his breath makes a
 *      whirling funnel, the world is turned upside down and the enemies fall to the sky.
 * HOW: The stage begins to change its colour at frame 0 and gets dark in 5 frames. At 5 the
 *      wind column and its rings start, at 74 the battle is asked for the summon 20000 units
 *      up, at 75 his two eyes flash, at 154 the picture of the ground is copied, at 155 he
 *      breathes, and at 170 the funnel and the shards of the ground start. At 280 the screen
 *      flashes white, at 284 the world begins to turn over, at 285 the sky appears, and at 308
 *      Typhon is taken away. At 310 pieces break out of the ground and leave holes before a
 *      backdrop that gets white, and from 320 on the targets that are hit fall one after the
 *      other, 2 frames apart. The screen gets white from 380 on. At 404 the targets are put
 *      back to their old heights and the stage is shown again; at 405 the white goes away, the
 *      targets that are not hit are reported to the battle too, the pictures of the ground are
 *      released and the last sounds are freed.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D6916 ff7 RunTyphonScene */
void RunTyphonScene(void)
{
    MovingEffectTask *newTask;
    int target;
    ImpactRecord *message;
    EffectTask *theTask;
    int frames;

    theTask = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&typhonSceneMatrix, (PsxMatrixNode *)typhonViewMatrix);
    if (battlePaused) {
    } else {
        frames = theTask->frame;
        if (frames < 5) {
            if (!frames) {
                StartEffectTask((int)CycleTyphonStageColour);
                FadeStageBrightness(0x1000, 5);
            }
        } else {
            frames -= 5;
            if (frames < 50) {
                if (!frames) {
                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartTyphonWind)];
                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartTyphonWindRings)];
                }
                if (!frames) {
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                frames -= 50;
                if (frames < 10) {
                } else {
                    frames -= 10;
                    if (frames < 10) {
                        if (frames == 9) {
                            message = NewEffectMessage(1);
                            message->x = 0;
                            message->y = 0xb1e0;
                            message->z = typhonSceneZ;
                            message->angle = typhonSceneTurnY + 0x800;
                            StartEffectTask((int)ShowTyphon);
                        }
                    } else {
                        frames -= 10;
                        if (frames < 15) {
                            if (!frames) {
                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTyphonEyes)];
                                *(Block8 *)((char *)newTask + 4) = *(Block8 *)typhonFirstEye;
                                *(Block8 *)((char *)newTask + 12) = *(Block8 *)typhonSecondEye;
                            }
                        } else {
                            frames -= 15;
                            if (frames < 30) {
                            } else {
                                frames -= 30;
                                if (frames < 35) {
                                    if (!frames) {
                                        PlayEffectSound(34, 64, 1);
                                    }
                                    if (frames == 34) {
                                        PrepareTyphonGroundPicture();
                                    }
                                } else {
                                    frames -= 35;
                                    if (frames < 15) {
                                        if (!frames) {
                                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartTyphonBreath)];
                                        }
                                    } else {
                                        frames -= 15;
                                        if (frames < 30) {
                                            if (!frames) {
                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunTyphonFunnel)];
                                                newTask->x = rand() & 0xfff;
                                                newTask->y = rand() & 0xfff;
                                                newTask->z = rand() & 0xfff;
                                                newTask->stepZ = 0;
                                                newTask->stepY = 0;
                                                newTask->stepX = 0;
                                            }
                                            if (!frames) {
                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartTyphonShards)];
                                            }
                                        } else {
                                            frames -= 30;
                                            if (frames < 20) {
                                            } else {
                                                frames -= 20;
                                                if (frames < 30) {
                                                } else {
                                                    frames -= 30;
                                                    if (frames < 35) {
                                                        if (frames == 34) {
                                                            StartEffectTask((int)TurnTyphonWorldOver);
                                                        }
                                                        if (frames == 30) {
                                                            StartEffectTask((int)FlashTyphonWhite);
                                                        }
                                                        if (frames == 30) {
                                                            PlayEffectSound(34, 64, 2);
                                                            UnloadSoundEffect(538, 0);
                                                            UnloadSoundEffect(539, 0);
                                                            UnloadSoundEffect(540, 0);
                                                        }
                                                    } else {
                                                        frames -= 35;
                                                        if (frames < 25) {
                                                            if (!frames) {
                                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTyphonSky)];
                                                            }
                                                            if (frames == 23) {
                                                                NewEffectMessage(2);
                                                            }
                                                        } else {
                                                            frames -= 25;
                                                            if (frames < 45) {
                                                                if (!frames) {
                                                                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartTyphonGroundPieces)];
                                                                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTyphonHoles)];
                                                                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTyphonBackdrop)];
                                                                }
                                                                if (!frames) {
                                                                    PlayEffectSound(34, 64, 3);
                                                                    UnloadSoundEffect(541, 1);
                                                                    UnloadSoundEffect(542, 1);
                                                                    UnloadSoundEffect(543, 1);
                                                                }
                                                                if (frames == 10 && hitTargetMask) {
                                                                    ForEachTarget(hitTargetMask, 0, 2, (int)StartTyphonTargetFall);
                                                                }
                                                            } else {
                                                                frames -= 45;
                                                                if (frames < 50) {
                                                                    if (frames == 25) {
                                                                        StartTyphonWhite(15);
                                                                    }
                                                                    if (frames == 49) {
                                                                        for (target = 0; target < 10; target++) {
                                                                            if (typhonTargetMask & 1 << target) {
                                                                                battleActorStates[target].y = typhonActorHeights[target];
                                                                            }
                                                                        }
                                                                        stageFadeLevel = 0;
                                                                        stageHideFlags &= 0xfb;
                                                                    }
                                                                } else {
                                                                    EndTyphonWhite(5);
                                                                    if (typhonTargetMask & ~hitTargetMask) {
                                                                        for (target = 0; target < 10; target++) {
                                                                            if (typhonTargetMask & ~hitTargetMask & 1 << target) {
                                                                                ShowTargetHit(target);
                                                                            }
                                                                        }
                                                                    }
                                                                    stageHideFlags = 0;
                                                                    theTask->state = 0xffff;
                                                                    if (typhonPlainGroundPicture >= 0) {
                                                                        ReleaseEffectTexture(typhonPlainGroundPicture);
                                                                        typhonPlainGroundPicture = -1;
                                                                    }
                                                                    if (typhonGroundPicture >= 0) {
                                                                        ReleaseEffectTexture(typhonGroundPicture);
                                                                        typhonGroundPicture = -1;
                                                                    }
                                                                    UnloadSoundEffect(544, 2);
                                                                    UnloadSoundEffect(545, 2);
                                                                    UnloadSoundEffect(546, 2);
                                                                    UnloadSoundEffect(547, 3);
                                                                    UnloadSoundEffect(548, 3);
                                                                    UnloadSoundEffect(549, 3);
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
}

/* WHAT IT DOES: Starts to cover the screen with white.
 * HOW: The level goes up from 0 by the same amount each frame until it is full, and then stays.
 *      Does nothing when the white is there already.
 * Entry: the number of frames.
 * Exit: nothing. */
/* @implements 0x004D6F68 ff7 StartTyphonWhite */
void StartTyphonWhite(int frameCount)
{
    if (typhonWhiteTask) {
    } else {
        typhonWhiteTask = (FadeEffectTask *)&effectTasks[StartEffectTask((int)DrawTyphonWhite)];
        typhonWhiteTask->level = 0;
        typhonWhiteTask->script = 0x10000 / frameCount;
    }
}

/* WHAT IT DOES: Draws the white over the whole view and changes its level.
 * HOW: The level is held at 0xFFFF; its high byte is the brightness. When it falls to 0 the
 *      task ends and is forgotten. The rectangle lies in front of everything.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D6FB4 ff7 DrawTyphonWhite */
void DrawTyphonWhite(void)
{
    int brightness;
    FadeEffectTask *white;

    white = (FadeEffectTask *)&effectTasks[currentEffectTask];
    typhonWhiteX = battleViewX;
    typhonWhiteY = battleViewY;
    typhonWhiteWidth = battleViewWidth;
    typhonWhiteHeight = battleViewHeight;
    if (!battlePaused && white->script) {
        white->level += white->script;
        if (white->level <= 0) {
            white->state = 0xffff;
            typhonWhiteTask = 0;
            return;
        }
        if (white->level > 0xffff) {
            white->level = 0xffff;
            white->script = 0;
        }
    }
    brightness = (u8)(white->level >> 8);
    typhonWhiteBlue = brightness;
    typhonWhiteGreen = typhonWhiteBlue;
    typhonWhiteRed = typhonWhiteGreen;
    SetPrimitiveDepth(0.1f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)typhonWhitePacket);
}

/* WHAT IT DOES: Makes the white on the screen go away.
 * HOW: Sets the step so that the level falls to 0. Does nothing when there is no white.
 * Entry: the number of frames.
 * Exit: nothing. */
/* @implements 0x004D70BB ff7 EndTyphonWhite */
void EndTyphonWhite(int frameCount)
{
    if (!typhonWhiteTask) {
    } else {
        typhonWhiteTask->script = (0 - typhonWhiteTask->level) / frameCount;
    }
}

/* WHAT IT DOES: Changes the colour of the stage all the time while Typhon is there.
 * HOW: Goes round six colours, 16 frames from one to the next. After 405 frames the colour is 0
 *      again and the task ends.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D70E4 ff7 CycleTyphonStageColour */
void CycleTyphonStageColour(void)
{
    int theProgress;
    int next;
    int thisColourIndex;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        frames = task->frame % 16;
        theProgress = (frames << 12) / 16;
        thisColourIndex = task->frame / 16 % 6;
        next = (thisColourIndex + 1) % 6;
        stageColourRed = typhonStageColours[thisColourIndex].red + ((typhonStageColours[next].red - typhonStageColours[thisColourIndex].red) * theProgress >> 12);
        stageColourGreen = typhonStageColours[thisColourIndex].green + ((typhonStageColours[next].green - typhonStageColours[thisColourIndex].green) * theProgress >> 12);
        stageColourBlue = typhonStageColours[thisColourIndex].blue + ((typhonStageColours[next].blue - typhonStageColours[thisColourIndex].blue) * theProgress >> 12);
        task->frame++;
        if (task->frame >= 405) {
            stageColourRed = 0;
            stageColourGreen = 0;
            stageColourBlue = 0;
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Makes the parts of the whirling wind column.
 * HOW: The number per frame is kept in 256ths. It grows over the first 60 frames from a half to
 *      one, as do the heights and the sizes, and stays for 25 more. A part starts at a random
 *      place within 300 units of the axis, up to 8000 units high, and moves down by 30 to 49
 *      units per frame when the wind is full. Four tests of a constant 0 keep second, unused
 *      values in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D7240 ff7 StartTyphonWind */
void StartTyphonWind(void)
{
    int randomSize;
    int randomSpeed;
    int partHeight;
    int curRandomRadius;
    int growth;
    TumblingEffectTask *part;
    int partCount;
    int unused;
    int progress;
    int sizeScaleHeld;
    EffectTask *taskNow;
    int distance;
    int framesUsed;
    int turn;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    framesUsed = taskNow->frame;
    if (framesUsed < 60) {
        progress = (framesUsed << 12) / 60;
        partCount = (progress * 128 >> 12) + 128;
        growth = progress;
        sizeScaleHeld = (progress * 0xc00 >> 12) + 0x400;
    } else {
        framesUsed -= 60;
        if (framesUsed < 25) {
            partCount = 256;
            growth = 0x1000;
            sizeScaleHeld = 0x1000;
        } else {
            taskNow->state = 0xffff;
            return;
        }
    }
    partCount = (partCount * taskNow->frame & 0xff) + partCount;
    while (partCount >= 256) {
        part = (TumblingEffectTask *)&effectTasks[StartEffectTask((int)DrawTyphonWind)];
        part->state = taskNow->frame;
        turn = rand() & 0xfff;
        if (0) {
            curRandomRadius = 300;
        } else {
            curRandomRadius = rand() % 300;
        }
        distance = curRandomRadius;
        part->x = distance * PsxSin(turn) >> 12;
        if (0) {
            partHeight = -0xfa0;
        } else {
            partHeight = rand() % 0xfa0 - 0x1f40;
        }
        part->y = partHeight * growth >> 12;
        part->z = distance * PsxCos(turn) >> 12;
        if (0) {
            randomSpeed = 50;
        } else {
            randomSpeed = rand() % 20 + 30;
        }
        part->stepY = randomSpeed * growth >> 12;
        part->turnX = rand() % 64 - 32 >> 4;
        part->turnY = rand() & 0xff;
        part->turnZ = rand() % 64 - 32 >> 4;
        if (0) {
            randomSize = 0x900;
        } else {
            randomSize = rand() % 512 + 0x700;
        }
        part->size = randomSize * sizeScaleHeld >> 12;
        partCount -= 256;
    }
    taskNow->frame++;
}

/* WHAT IT DOES: Draws one part of the wind column.
 * HOW: The state of the task holds the frame of the storm in which the part began. Before frame
 *      90 of the storm the part comes in over 5 frames, stays 5 and goes in 5, while it shrinks
 *      to half its size. From frame 90 on it gets up to twice as wide along a steep sine curve
 *      and fades away in 10 frames. It turns about y all the time.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D74B9 ff7 DrawTyphonWind */
void DrawTyphonWind(void)
{
    int theProgress;
    int pass;
    TumblingEffectTask *task;
    int frames;

    task = (TumblingEffectTask *)&effectTasks[currentEffectTask];
    if (!(typhonWindWorkReady & 1)) {
        typhonWindWorkReady |= 1;
        typhonWindWork = (EffectScratchVector *)GetScratchpad(0);
    }
    typhonWindModel = GetDrawingOfSet(2, typhonDrawings);
    if (task->frame + task->state >= 90) {
        frames = task->frame + task->state + (-90);
        if (frames >= 10) {
            task->state = 0xffff;
            return;
        }
        theProgress = (frames << 12) / 10;
        typhonWindFade = theProgress;
        for (pass = 0; pass < 3; pass++) {
            theProgress = PsxSin(theProgress / 4);
        }
        typhonWindWork->scaleZ = task->size * ((theProgress << 12 >> 12) + 0x1000) >> 12;
        typhonWindWork->scaleX = typhonWindWork->scaleZ;
        typhonWindWork->scaleY = task->size;
    } else {
        frames = task->frame;
        if (frames < 5) {
            theProgress = (frames << 12) / 5;
            typhonWindFade = 0x1000 - theProgress;
        } else {
            frames -= 5;
            if (frames < 5) {
                typhonWindFade = 0;
            } else {
                frames -= 5;
                if (frames < 5) {
                    theProgress = (frames << 12) / 5;
                    typhonWindFade = theProgress;
                } else {
                    task->state = 0xffff;
                    return;
                }
            }
        }
        theProgress = (task->frame << 12) / 15;
        typhonWindWork->scaleZ = task->size * ((theProgress * -0x800 >> 12) + 0x1000) >> 12;
        typhonWindWork->scaleY = typhonWindWork->scaleZ;
        typhonWindWork->scaleX = typhonWindWork->scaleY;
    }
    typhonWindWork->x = task->turnX * 16;
    typhonWindWork->y = task->turnY * 16;
    typhonWindWork->z = task->turnZ * 16;
    PsxRotMatrixYXZ(typhonWindWork, (PsxMatrix *)((int)typhonWindWork + 24));
    PsxScaleMatrix((PsxMatrix *)((int)typhonWindWork + 24), (ScaleWork *)((int)typhonWindWork + 8));
    typhonWindWork->farMatrixX = task->x;
    typhonWindWork->farMatrixY = task->y;
    typhonWindWork->farMatrixZ = task->z;
    PsxCompMatrix((PsxMatrix *)typhonViewMatrix, (char *)((int)typhonWindWork + 24), (PsxMatrixNode *)((int)typhonWindWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)typhonWindWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)typhonWindWork + 24));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&typhonWindModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->y += task->stepY;
        task->turnY += 16;
    }
}

/* WHAT IT DOES: Makes the rings of wind round the wind column.
 * HOW: The number per frame is kept in 256ths. It grows over the first 60 frames from a
 *      sixteenth to a quarter, as do the heights and the sizes, and stays for 25 more. A ring
 *      starts within 200 units of the axis, up to 8000 units high, with a random turn. Three
 *      tests of a constant 0 keep second, unused values in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D7829 ff7 StartTyphonWindRings */
void StartTyphonWindRings(void)
{
    int ringSize;
    int randomHeight;
    int ringRadius;
    int growth;
    MovingEffectTask *thisRing;
    int count;
    int unused;
    int progress;
    int sizeScaleHeld;
    EffectTask *taskNow;
    int distance;
    int framesUsed;
    int turn;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    framesUsed = taskNow->frame;
    if (framesUsed < 60) {
        progress = (framesUsed << 12) / 60;
        count = (progress * 48 >> 12) + 16;
        growth = progress;
        sizeScaleHeld = (progress * 0xc00 >> 12) + 0x400;
    } else {
        framesUsed -= 60;
        if (framesUsed < 25) {
            count = 64;
            growth = 0x1000;
            sizeScaleHeld = 0x1000;
        } else {
            taskNow->state = 0xffff;
            return;
        }
    }
    count = (count * taskNow->frame & 0xff) + count;
    while (count >= 256) {
        thisRing = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTyphonWindRing)];
        thisRing->state = taskNow->frame;
        turn = rand() & 0xfff;
        if (0) {
            ringRadius = 200;
        } else {
            ringRadius = rand() % 200;
        }
        distance = ringRadius;
        thisRing->x = distance * PsxSin(turn) >> 12;
        if (0) {
            randomHeight = -0xfa0;
        } else {
            randomHeight = rand() % 0xfa0 - 0x1f40;
        }
        thisRing->y = randomHeight * growth >> 12;
        thisRing->z = distance * PsxCos(turn) >> 12;
        thisRing->stepX = 0;
        thisRing->stepY = rand() & 0xfff;
        thisRing->stepZ = 0;
        if (0) {
            ringSize = 0x850;
        } else {
            ringSize = rand() % 592 + 0x600;
        }
        thisRing->valueD = ringSize * sizeScaleHeld >> 12;
        count -= 256;
    }
    taskNow->frame++;
}

/* WHAT IT DOES: Draws one ring of the wind.
 * HOW: The state of the task holds the frame of the storm in which the ring began. Before frame
 *      90 of the storm the ring comes in over 10 frames, stays 10 and goes in 10. From frame 90
 *      on it gets up to twice as wide along a steep sine curve and fades away in 10 frames. Its
 *      height is always a quarter, and it turns about y.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D7A40 ff7 DrawTyphonWindRing */
void DrawTyphonWindRing(void)
{
    int theProgress;
    int pass;
    ShownEffectTask *task;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(typhonWindRingWorkReady & 1)) {
        typhonWindRingWorkReady |= 1;
        typhonWindRingWork = (ScaleWork *)GetScratchpad(0);
    }
    typhonWindRingModel = GetDrawingOfSet(3, typhonDrawings);
    if (task->frame + task->state >= 90) {
        frames = task->frame + task->state + (-90);
        if (frames >= 10) {
            task->state = 0xffff;
            return;
        }
        theProgress = (frames << 12) / 10;
        typhonWindRingFade = theProgress;
        for (pass = 0; pass < 3; pass++) {
            theProgress = PsxSin(theProgress / 4);
        }
        typhonWindRingWork->scaleZ = task->valueD * ((theProgress << 12 >> 12) + 0x1000) >> 12;
        typhonWindRingWork->scaleX = typhonWindRingWork->scaleZ;
        typhonWindRingWork->scaleY = 0x400;
    } else {
        frames = task->frame;
        if (frames < 10) {
            theProgress = (frames << 12) / 10;
            typhonWindRingFade = 0x1000 - theProgress;
        } else {
            frames -= 10;
            if (frames < 10) {
                typhonWindRingFade = 0;
            } else {
                frames -= 10;
                if (frames < 10) {
                    theProgress = (frames << 12) / 10;
                    typhonWindRingFade = theProgress;
                } else {
                    task->state = 0xffff;
                    return;
                }
            }
        }
        typhonWindRingWork->scaleZ = task->valueD;
        typhonWindRingWork->scaleX = typhonWindRingWork->scaleZ;
        typhonWindRingWork->scaleY = 0x400;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)((int)typhonWindRingWork + 16));
    typhonWindRingWork->transX = task->x;
    typhonWindRingWork->transY = task->y;
    typhonWindRingWork->transZ = task->z;
    PsxScaleMatrix((PsxMatrix *)((int)typhonWindRingWork + 16), typhonWindRingWork);
    PsxCompMatrix((PsxMatrix *)typhonViewMatrix, (char *)((int)typhonWindRingWork + 16), (PsxMatrixNode *)((int)typhonWindRingWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)typhonWindRingWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)typhonWindRingWork + 16));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&typhonWindRingModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->stepY += 64;
    }
}

/* WHAT IT DOES: Draws the flash of Typhon's two eyes.
 * HOW: The two lights grow in 3 frames to half the size of the model, then shrink and fade away
 *      in 12. Their places stand in the task, one after the other.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D7D1A ff7 DrawTyphonEyes */
void DrawTyphonEyes(void)
{
    int theProgress;
    EffectTask *task;
    int frames;
    int size;

    task = &effectTasks[currentEffectTask];
    typhonEyeModel = GetDrawingOfSet(0, typhonDrawings);
    frames = task->frame;
    if (frames < 3) {
        theProgress = (frames << 12) / 3;
        size = theProgress * 0x800 >> 12;
        typhonEyeFade = 0;
    } else {
        frames -= 3;
        if (frames < 12) {
            theProgress = (frames << 12) / 12;
            size = (0x1000 - theProgress) * 0x800 >> 12;
            typhonEyeFade = theProgress;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxSetFarColour(0, 0, 0);
    PlaceTyphonBillboard((EffectScratchVector *)((int)task + 4), size, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&typhonEyeModel, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    PlaceTyphonBillboard((EffectScratchVector *)((int)task + 12), size, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&typhonEyeModel, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Sets the matrix for a picture that faces the camera at a point of the scene.
 * HOW: The size goes into the diagonal, the point is carried to the camera, and it is moved
 *      along the line from the camera when a shift is given.
 * Entry: the point, the size and the shift along the line of sight.
 * Exit: the matrix; it is also set for the next points. */
/* @implements 0x004D7E74 ff7 PlaceTyphonBillboard */
int PlaceTyphonBillboard(EffectScratchVector *place, s16 size, int depthShift)
{
    int directionX;
    int directionY;
    int myDirectionZ;
    int spare;
    int projectionFlags;

    typhonBillboardSizeZ = size;
    typhonBillboardSizeY = typhonBillboardSizeZ;
    typhonBillboardMatrix = typhonBillboardSizeY;
    PsxSetRotMatrix((PsxTurnMatrix *)typhonViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)typhonViewMatrix);
    PsxRotTrans(place, (EffectScratchWork *)&typhonBillboardX, &projectionFlags);
    if (depthShift) {
        PsxVectorNormal((EffectScratchWork *)&typhonBillboardX, (EffectScratchWork *)&directionX);
        typhonBillboardX += directionX * depthShift >> 12;
        typhonBillboardY += directionY * depthShift >> 12;
        typhonBillboardZ += myDirectionZ * depthShift >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&typhonBillboardMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&typhonBillboardMatrix);
    return (int)&typhonBillboardMatrix;
}

/* WHAT IT DOES: Makes the smoke of Typhon's breath.
 * HOW: Two puffs per frame for 40 frames. Each goes from one place high up to a random point of
 *      the ground within 2000 units of the place of the funnel. Two tests of a constant 0 keep
 *      second, unused values in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D7F4F ff7 StartTyphonBreath */
void StartTyphonBreath(void)
{
    int randomSize;
    int randomRadius;
    MovingEffectTask *myNewTask;
    int puffIndex;
    EffectTask *taskNow;
    int distance;
    int turn;

    taskNow = &effectTasks[currentEffectTask];
    if (!(typhonBreathSpareWorkReady & 1)) {
        typhonBreathSpareWorkReady |= 1;
        typhonBreathSpareWork = (EffectScratchWork *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    for (puffIndex = 0; puffIndex < 2; puffIndex++) {
        myNewTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTyphonBreath)];
        *(Block8 *)((char *)myNewTask + 4) = *(Block8 *)&typhonMouthX;
        turn = rand() & 0xfff;
        if (0) {
            randomRadius = 0x7d0;
        } else {
            randomRadius = rand() % 0x7d0;
        }
        distance = randomRadius;
        myNewTask->stepX = (distance * PsxSin(turn) >> 12) - typhonMouthX;
        myNewTask->stepY = -typhonMouthY;
        myNewTask->stepZ = (distance * PsxCos(turn) >> 12) + 0x1b58 - typhonMouthZ;
        if (0) {
            randomSize = 0x3000;
        } else {
            randomSize = rand() % 0x1000 + 0x2000;
        }
        myNewTask->valueD = randomSize;
    }
    taskNow->frame++;
    if (taskNow->frame >= 40) {
        taskNow->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one puff of Typhon's breath.
 * HOW: It goes its way in 16 frames. Half a sine wave bends the way sideways by up to 640
 *      4096ths of its length. Each of the 16 frames has a picture of its own.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D80E7 ff7 DrawTyphonBreath */
void DrawTyphonBreath(void)
{
    int picture;
    int progress;
    MovingEffectTask *puff;
    int myFrames;

    puff = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(typhonBreathPlaceWorkReady & 1)) {
        typhonBreathPlaceWorkReady |= 1;
        typhonBreathPlaceWork = (EffectScratchVector *)GetScratchpad(0);
    }
    myFrames = puff->frame;
    if (myFrames < 16) {
        progress = (myFrames << 12) / 16;
        typhonBreathPlaceWork->x = puff->x + (puff->stepX * progress >> 12);
        typhonBreathPlaceWork->y = puff->y + (puff->stepY * progress >> 12);
        typhonBreathPlaceWork->z = puff->z + (puff->stepZ * progress >> 12);
        typhonBreathPlaceWork->y += (puff->stepZ * PsxSin(progress / 2) >> 12) * 640 >> 12;
        typhonBreathPlaceWork->z -= (puff->stepY * PsxSin(progress / 2) >> 12) * 640 >> 12;
        picture = progress * 16 >> 12;
    } else {
        puff->state = 0xffff;
        return;
    }
    PlaceTyphonBillboard(typhonBreathPlaceWork, puff->valueD, 0);
    typhonBreathAnimation = GetSecondOfSet(typhonBreathPictures[picture], typhonDrawings);
    typhonBreathTexture = GetSpriteOfSet(typhonBreathPictures[picture], typhonDrawings);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&typhonBreathAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        puff->frame++;
    }
}

/* WHAT IT DOES: Runs the funnel that whirls over the ground.
 * HOW: The packets are made in the first frame. The funnel grows in 50 frames from 1000 to
 *      20000 units high while it gets wider and sways more, stays for 120 and goes dark in 15.
 *      It gets bright in the first 10 frames. The height grows evenly, the wave along the
 *      funnel by a sine curve that starts slowly. The funnel turns by 128 per frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D82E6 ff7 RunTyphonFunnel */
void RunTyphonFunnel(void)
{
    int height;
    int curSway;
    int easedProgress;
    int pass;
    int thisProgress;
    int wavePhase;
    int brightness;
    EffectTask *theTask;
    int frames;
    int funnelRadius;

    theTask = &effectTasks[currentEffectTask];
    if (!(typhonFunnelSpareWorkReady & 1)) {
        typhonFunnelSpareWorkReady |= 1;
        typhonFunnelSpareWork = (EffectScratchWork *)GetScratchpad(0);
    }
    if (!theTask->frame && !battlePaused) {
        InitTyphonFunnelPackets();
    }
    if (theTask->frame < 10) {
        brightness = theTask->frame * 128 / 10;
    } else {
        brightness = 128;
    }
    if (!battlePaused) {
        frames = theTask->frame;
        if (frames < 50) {
            thisProgress = (frames << 12) / 50;
            height = (thisProgress * 0x4a38 >> 12) + 1000;
            funnelRadius = (thisProgress * 0xbb8 >> 12) + 1000;
            curSway = (thisProgress * 900 >> 12) + 100;
            easedProgress = 0x1000 - thisProgress;
            for (pass = 0; pass < 1; pass++) {
                easedProgress = PsxSin(easedProgress / 4);
            }
            easedProgress = 0x1000 - easedProgress;
            thisProgress = easedProgress << 12 >> 12;
            wavePhase = (thisProgress * -0x800 >> 12) + 0x800;
        } else {
            frames -= 50;
            if (frames < 120) {
                height = 0x4e20;
                funnelRadius = 0xfa0;
                curSway = 1000;
                wavePhase = 0;
            } else {
                frames -= 120;
                if (frames < 15) {
                    thisProgress = (frames << 12) / 15;
                    brightness = (thisProgress * -128 >> 12) + 128;
                    height = 0x4e20;
                    funnelRadius = 0xfa0;
                    curSway = 1000;
                    wavePhase = 0;
                } else {
                    theTask->state = 0xffff;
                    return;
                }
            }
        }
        MoveTyphonFunnel(height, funnelRadius, curSway, wavePhase);
    }
    DrawTyphonFunnel(theTask->frame * 128, brightness);
    if (!battlePaused) {
        theTask->frame++;
    }
}

/* WHAT IT DOES: Fills in the packets of the funnel and puts its rings in their first places.
 * HOW: There are places for 16 bands of 16 quads, each twice, because two sets of packets take
 *      turns. The texture runs up through eight bands and starts again in the second eight;
 *      round the funnel it goes forwards for four quads and backwards for four. The rings lie
 *      one above the other up to 1000 units high with a radius of 1000.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004D8526 ff7 InitTyphonFunnelPackets */
void InitTyphonFunnelPackets(void)
{
    TyphonFunnelPacket *packet;
    int step;
    u8 theFarU;
    u8 leftU;
    s16 paletteBits;
    int packetSet;
    int side;
    int band;
    u8 theFirstU;
    int progress;
    u8 topV;
    u8 lower_v_kept;

    for (band = 0; band < 16; band++) {
        if (band < 8) {
            step = band;
            theFirstU = 0;
            paletteBits = 0x3fb0;
        } else {
            step = band - 8;
            theFirstU = 0;
            paletteBits = 0x3f70;
        }
        progress = (step << 12) / 8;
        lower_v_kept = 127 - step * 16;
        progress = (step + 1 << 12) / 8;
        topV = 128 - (step + 1) * 16;
        for (side = 0; side < 16; side++) {
            step = side % 8;
            if (step < 4) {
                leftU = step * 16 + theFirstU;
                theFarU = leftU + 15;
            } else {
                step = 8 - step;
                leftU = step * 16 + theFirstU + (-1);
                theFarU = leftU - 15;
            }
            for (packetSet = 0; packetSet < 2; packetSet++) {
                packet = (TyphonFunnelPacket *)((int)typhonFunnelPackets + band * 0x500 + side * 80 + packetSet * 40);
                packet->tag = 0x9000000;
                packet->colour = 0x2e808080;
                packet->u2 = leftU;
                packet->u0 = leftU;
                packet->u3 = theFarU;
                packet->u1 = theFarU;
                packet->v1 = topV;
                packet->v0 = topV;
                packet->v3 = lower_v_kept;
                packet->v2 = lower_v_kept;
                packet->palette = paletteBits;
                packet->texturePage = 175;
            }
        }
    }
    for (band = 0; band < 16; band++) {
        typhonFunnelRings[band].x = 0;
        typhonFunnelRings[band].y = band * 1000 / 15;
        typhonFunnelRings[band].z = 0x1b58;
        typhonFunnelRings[band].radius = 1000;
    }
}

/* The scratch record at typhonFunnelRingWork: the centre of a ring and the points of the last two rings. */
struct FunnelWork {
    /* 0x000 */ s16 centre[4];
    /* 0x008 */ s16 _08[4];
    /* 0x010 */ s16 ring[2][16][4];
};

/* WHAT IT DOES: Draws the funnel: a tube of 15 bands of 16 quads around a line of centres.
 * HOW: Two rings of points are kept in the scratch record. Each step works out the next ring
 *      from a list of centres and radii, turned by a small angle, and draws the band between it
 *      and the one before. The first seven bands have other textures than the rest.
 * Entry: the angle and the brightness.
 * Exit: nothing; the set of packets is swapped. */
/* @implements 0x004D8769 ff7 DrawTyphonFunnel */
void DrawTyphonFunnel(int turn, int brightness)
{
    int presentRing;
    PsxShadedQuad *ownQuad;
    int colour;
    int side;
    int band;
    int thisRadius;

    if (!(typhonFunnelRingWorkReady & 1)) {
        typhonFunnelRingWorkReady |= 1;
        typhonFunnelRingWork = GetScratchpad(0);
    }
    PsxSetRotMatrix((PsxTurnMatrix *)typhonViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)typhonViewMatrix);
    UpdateGteMatrices();
    colour = brightness | brightness * 256 | brightness << 16 | 0x2e000000;
    *(Block8 *)typhonFunnelRingWork = *(Block8 *)typhonFunnelRings;
    thisRadius = typhonFunnelRings[0].radius;
    presentRing = 0;
    for (band = 0; band < 16; band++) {
        ((FunnelWork *)typhonFunnelRingWork)->ring[presentRing][band][0] = typhonFunnelRingWork->corner0X + (thisRadius * PsxSin((band << 12) / 16 + turn) >> 12);
        ((FunnelWork *)typhonFunnelRingWork)->ring[presentRing][band][1] = typhonFunnelRingWork->corner0Y;
        ((FunnelWork *)typhonFunnelRingWork)->ring[presentRing][band][2] = typhonFunnelRingWork->corner0Z + (thisRadius * PsxCos((band << 12) / 16 + turn) >> 12);
    }
    for (band = 1; band < 16; band++) {
        *(Block8 *)typhonFunnelRingWork = *(Block8 *)((char *)typhonFunnelRings + band * 20);
        thisRadius = typhonFunnelRings[band].radius;
        presentRing ^= 1;
        turn -= 64;
        for (side = 0; side < 16; side++) {
            ((FunnelWork *)typhonFunnelRingWork)->ring[presentRing][side][0] = typhonFunnelRingWork->corner0X + (thisRadius * PsxSin((side << 12) / 16 + turn) >> 12);
            ((FunnelWork *)typhonFunnelRingWork)->ring[presentRing][side][1] = typhonFunnelRingWork->corner0Y;
            ((FunnelWork *)typhonFunnelRingWork)->ring[presentRing][side][2] = typhonFunnelRingWork->corner0Z + (thisRadius * PsxCos((side << 12) / 16 + turn) >> 12);
        }
        for (side = 0; side < 16; side++) {
            ownQuad = (PsxShadedQuad *)((int)typhonFunnelPackets + (band - 1) * 0x500 + side * 80 + typhonFunnelSet * 40);
            typhonFunnelRingWork->ringDepth = (int)PsxRotAverage4((QuadCorners *)((FunnelWork *)typhonFunnelRingWork)->ring[presentRing][side], (SmokeEffectTask *)((FunnelWork *)typhonFunnelRingWork)->ring[presentRing][(side + 1) % 16], (TrailEdge *)((FunnelWork *)typhonFunnelRingWork)->ring[presentRing ^ 1][side], (SmokeEffectTask *)((FunnelWork *)typhonFunnelRingWork)->ring[presentRing ^ 1][(side + 1) % 16], (int)typhonFunnelRingWork + 276, (int *)((int)typhonFunnelRingWork + 280));
            if (!(typhonFunnelRingWork->ringFlags & 0x60000)) {
                ownQuad->colour0 = colour;
                if (band < 8) {
                    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(23, typhonDrawings));
                    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(24, typhonDrawings));
                    DrawPsxPrimitive((PsxPacket *)ownQuad);
                } else {
                    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(21, typhonDrawings));
                    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(22, typhonDrawings));
                    DrawPsxPrimitive((PsxPacket *)ownQuad);
                }
            }
        }
    }
    typhonFunnelSet ^= 1;
}

/* WHAT IT DOES: Works out the centres and the radii of the 16 rings of the funnel.
 * HOW: Goes from the highest ring to the lowest. Each ring takes over the tilt of the one below
 *      it, changed by a small random amount, so that a movement runs up the funnel; the lowest
 *      one gets a new tilt whose speed changes at random. The tilt moves the centre sideways,
 *      more the higher the ring lies. The radius gets up to half as large along half a sine
 *      wave.
 * Entry: the height of the funnel, its radius, how far it sways, and where the wave along it
 *        begins.
 * Exit: nothing. */
/* @implements 0x004D8BB9 ff7 MoveTyphonFunnel */
void MoveTyphonFunnel(int height, int radius, int sway, int wavePhase)
{
    int theHeightShare;
    int pass;
    int ringHeld;
    int narrowing;

    if (!(typhonFunnelTiltWorkReady & 1)) {
        typhonFunnelTiltWorkReady |= 1;
        typhonFunnelTiltWork = (PointWork *)GetScratchpad(0);
    }
    for (ringHeld = 15; ringHeld >= 0; ringHeld--) {
        theHeightShare = (ringHeld << 12) / 15;
        if (ringHeld > 0) {
            typhonFunnelRings[ringHeld].tiltPhaseX = typhonFunnelRings[ringHeld - 1].tiltPhaseX + rand() % 32 + (-16);
            typhonFunnelRings[ringHeld].tiltPhaseY = typhonFunnelRings[ringHeld - 1].tiltPhaseY + rand() % 32 + (-16);
            typhonFunnelRings[ringHeld].tiltPhaseZ = typhonFunnelRings[ringHeld - 1].tiltPhaseZ + rand() % 32 + (-16);
        } else {
            typhonFunnelRings[ringHeld].tiltPhaseX = typhonTiltPhaseX;
            typhonFunnelRings[ringHeld].tiltPhaseY = typhonTiltPhaseY;
            typhonFunnelRings[ringHeld].tiltPhaseZ = typhonTiltPhaseZ;
            typhonTiltSpeedPhaseX += rand() % 256 - 128;
            typhonTiltSpeedPhaseY += rand() % 256 - 128;
            typhonTiltSpeedPhaseZ += rand() % 256 - 128;
            typhonTiltPhaseX += PsxSin(typhonTiltSpeedPhaseX) * 512 >> 12;
            typhonTiltPhaseY += PsxSin(typhonTiltSpeedPhaseY) * 512 >> 12;
            typhonTiltPhaseZ += PsxSin(typhonTiltSpeedPhaseZ) * 512 >> 12;
        }
        typhonFunnelTiltWork->x = PsxSin(typhonFunnelRings[ringHeld].tiltPhaseX) * 512 >> 12;
        typhonFunnelTiltWork->y = PsxSin(typhonFunnelRings[ringHeld].tiltPhaseY) * 512 >> 12;
        typhonFunnelTiltWork->z = PsxSin(typhonFunnelRings[ringHeld].tiltPhaseZ) * 512 >> 12;
        PsxRotMatrixYXZ((EffectScratchVector *)typhonFunnelTiltWork, (PsxMatrix *)((int)typhonFunnelTiltWork + 24));
        typhonFunnelTiltWork->x = sway * ((theHeightShare * 0xe00 >> 12) + 512) >> 12;
        typhonFunnelTiltWork->y = 0;
        typhonFunnelTiltWork->z = 0;
        PsxApplyMatrixSV((PsxMatrix *)((int)typhonFunnelTiltWork + 24), (EffectScratchVector *)typhonFunnelTiltWork, typhonFunnelTiltWork);
        typhonFunnelRings[ringHeld].x = typhonFunnelTiltWork->x;
        typhonFunnelRings[ringHeld].y = -(height * theHeightShare >> 12) + (typhonFunnelTiltWork->y >> 4);
        typhonFunnelRings[ringHeld].z = typhonFunnelTiltWork->z + 0x1b58;
        narrowing = PsxSin((theHeightShare * 0x800 >> 12) + wavePhase);
        for (pass = 0; pass < 1; pass++) {
            narrowing = PsxSin(narrowing / 4);
        }
        typhonFunnelRings[ringHeld].radius = radius * (0x1000 - (narrowing * 0x800 >> 12)) >> 12;
    }
}

/* WHAT IT DOES: Takes a picture of the ground of the stage for the pieces that fly up.
 * HOW: The picture is square, 128 points wide, or 256 in resolution mode 2. The ground is
 *      looked at straight from above, over the middle of the scene and with its turn.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004D8F9F ff7 PrepareTyphonGroundPicture */
void PrepareTyphonGroundPicture(void)
{
    int pictureMatrix[8];

    if (battleResolutionMode != 2) {
        typhonPictureX = battleViewX;
        typhonPictureY = battleViewY;
        typhonPictureHeight = 128;
        typhonPictureWidth = typhonPictureHeight;
    } else {
        typhonPictureX = battleViewX;
        typhonPictureY = battleViewY;
        typhonPictureHeight = 256;
        typhonPictureWidth = typhonPictureHeight;
    }
    typhonGroundTurn = typhonSceneMatrix;
    typhonGroundMatrix = typhonGroundTurn;
    if (typhonSceneTurnY) {
        typhonGroundZ = typhonSceneZ;
    } else {
        typhonGroundZ = -typhonSceneZ;
    }
    PsxCompMatrix((PsxMatrix *)typhonAboveMatrix, (char *)&typhonGroundMatrix, (PsxMatrixNode *)pictureMatrix);
    CopyTyphonGround((PsxTurnMatrix *)pictureMatrix, (PsxShortVector *)&typhonPictureX);
}

/* WHAT IT DOES: Asks for two pictures of the ground, one for faces with blending and one for
 *      faces without.
 * HOW: Both are made from part 1 of the stage. They differ only in the kind of texture. The
 *      keep kind is set twice; the second value stays.
 * Entry: the matrix the ground is seen with, and the place and size of the picture.
 * Exit: nothing; the slots of the two pictures are remembered. */
/* @implements 0x004D907C ff7 CopyTyphonGround */
void CopyTyphonGround(PsxTurnMatrix *viewMatrix, PsxShortVector *pictureArea)
{
    int stageModel;
    PictureCopyRequest *picture;

    PsxSetRotMatrix(viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    if (battleResources && *(int *)battleResources) {
        stageModel = *(int *)battleResources;
        picture = TakeEffectTexture();
        if (picture) {
            picture->source = 1;
            picture->model = GetStagePart(1, stageModel);
            PsxMatrixToTransposedFloat(viewMatrix, (Matrix4 *)((int)picture + 136));
            picture->colourKeyOn = 1;
            picture->textureKind = 12;
            picture->blendKind = 1;
            picture->blendKind = 4;
            picture->left = pictureArea->x;
            picture->top = pictureArea->y;
            picture->width = pictureArea->z;
            picture->height = pictureArea->height;
            picture->stepX = 1;
            picture->stepY = 1;
            typhonGroundPicture = picture->slot;
        }
        picture = TakeEffectTexture();
        if (picture) {
            picture->source = 1;
            picture->model = GetStagePart(1, stageModel);
            PsxMatrixToTransposedFloat(viewMatrix, (Matrix4 *)((int)picture + 136));
            picture->colourKeyOn = 1;
            picture->textureKind = 4;
            picture->blendKind = 1;
            picture->blendKind = 4;
            picture->left = pictureArea->x;
            picture->top = pictureArea->y;
            picture->width = pictureArea->z;
            picture->height = pictureArea->height;
            picture->stepX = 1;
            picture->stepY = 1;
            typhonPlainGroundPicture = picture->slot;
        }
    }
}

/* WHAT IT DOES: Lets shards of the ground fly up round the funnel.
 * HOW: Two per frame for 50 frames, each one of three models, 1000 to 4999 units from the
 *      funnel, with a random speed upwards, turn and size. The place in the picture of the
 *      ground is worked out from its place. Three tests of a constant 0 keep second, unused
 *      values in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D9284 ff7 StartTyphonShards */
void StartTyphonShards(void)
{
    int randomSize;
    int randomSpeed;
    int curRandomRadius;
    ShardEffectTask *newTaskRef;
    int shardIndex;
    int ownOffsetZ;
    int offsetX;
    u8 textureV;
    u8 columnU;
    EffectTask *taskNow;
    int distance;
    int turn;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (shardIndex = 0; shardIndex < 2; shardIndex++) {
        newTaskRef = (ShardEffectTask *)&effectTasks[StartEffectTask((int)DrawTyphonShard)];
        newTaskRef->state = rand() % 3;
        turn = rand() & 0xfff;
        if (0) {
            curRandomRadius = 0x1388;
        } else {
            curRandomRadius = rand() % 0xfa0 + 1000;
        }
        distance = curRandomRadius;
        offsetX = distance * PsxSin(turn) >> 12;
        ownOffsetZ = distance * PsxCos(turn) >> 12;
        newTaskRef->x = offsetX;
        newTaskRef->y = 0;
        newTaskRef->z = ownOffsetZ + 0x1b58;
        if (0) {
            randomSpeed = 600;
        } else {
            randomSpeed = rand() % 200 + 400;
        }
        newTaskRef->stepY = -randomSpeed;
        newTaskRef->matrix = (PsxMatrix *)(rand() & 0xffffff);
        if (0) {
            randomSize = 512;
        } else {
            randomSize = rand() % 384 + 128;
        }
        newTaskRef->valueA = randomSize;
        columnU = (offsetX + 0x1388) * 40 / 0x2710 + 20;
        textureV = (ownOffsetZ + 0x1388) * 40 / 0x2710 + 20;
        newTaskRef->amount = textureV * 256 | columnU;
    }
    taskNow->frame++;
    if (taskNow->frame >= 50) {
        taskNow->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one shard of the ground that is sucked up.
 * HOW: It lives 15 frames, rises evenly and turns about all three axes.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D9472 ff7 DrawTyphonShard */
void DrawTyphonShard(void)
{
    TumblingEffectTask *task;

    task = (TumblingEffectTask *)&effectTasks[currentEffectTask];
    if (!(typhonShardWorkReady & 1)) {
        typhonShardWorkReady |= 1;
        typhonShardWork = (EffectScratchVector *)GetScratchpad(0);
    }
    typhonShardWork->x = task->turnX * 16;
    typhonShardWork->y = task->turnY * 16;
    typhonShardWork->z = task->turnZ * 16;
    PsxRotMatrixYXZ(typhonShardWork, (PsxMatrix *)((int)typhonShardWork + 24));
    typhonShardWork->farMatrixX = task->x;
    typhonShardWork->farMatrixY = task->y;
    typhonShardWork->farMatrixZ = task->z;
    typhonShardWork->scaleZ = task->size;
    typhonShardWork->scaleY = typhonShardWork->scaleZ;
    typhonShardWork->scaleX = typhonShardWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)typhonShardWork + 24), (ScaleWork *)((int)typhonShardWork + 8));
    PsxCompMatrix((PsxMatrix *)typhonViewMatrix, (char *)((int)typhonShardWork + 24), (PsxMatrixNode *)((int)typhonShardWork + 24));
    DrawTyphonGroundPiece((PsxTurnMatrix *)((int)typhonShardWork + 24), task->state, task->valueA);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 15) {
            task->state = 0xffff;
        } else {
            task->y += task->stepY;
            task->turnX++;
            task->turnY += 16;
            task->turnZ += 32;
        }
    }
}

/* WHAT IT DOES: Draws a piece of the ground with the picture of the ground on it.
 * HOW: The two pictures of the ground are put on for the faces with and without blending. The
 *      place in the picture is put in the drawing request, but the drawing routine does not
 *      read it.
 * Entry: the matrix, the number of the model and the place in the picture.
 * Exit: nothing. */
/* @implements 0x004D9644 ff7 DrawTyphonGroundPiece */
void DrawTyphonGroundPiece(PsxTurnMatrix *matrix, int modelNumber, s16 texturePlace)
{
    typhonPieceModel = typhonPieceModels[modelNumber];
    typhonPieceTexturePlace = texturePlace;
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 4, (int)GetEffectTexture(typhonPlainGroundPicture));
    SetPrimitiveSprite(9, 1, (int)GetEffectTexture(typhonPlainGroundPicture));
    SetPrimitiveSprite(11, 4, (int)GetEffectTexture(typhonGroundPicture));
    SetPrimitiveSprite(11, 1, (int)GetEffectTexture(typhonGroundPicture));
    battlePacketPointer = (PsxTexturedPacket *)DrawTyphonPieceModel((TyphonPieceRequest *)&typhonPieceModel, battleOrderingTable + 112, 12, (int)battlePacketPointer);
}

/* WHAT IT DOES: Draws the faces of a piece of the ground.
 * HOW: The model holds the points, then four lists of faces: textured triangles, textured
 *      quads, shaded triangles and shaded quads, of 16, 20, 20 and 24 bytes each. The corners
 *      of the next face are read before the present one is drawn. A texture page stands before
 *      the first list and is joined with the one of the request. With flag 0x20 no test is made
 *      which side of a face is seen, with flag 8 the faces are blended, with flag 0x80 textured
 *      faces take their grey from the model, and a fade level takes the colours to the far
 *      colour. Without flag 0x80 the quads take the fade level as their grey, and the triangles
 *      use a grey that is not set yet. The depth is read but not used, and all faces are built
 *      in the same packet. The texture places are halved outside resolution mode 2, because the
 *      picture of the ground is half as large then. The last three values that come in are not
 *      used.
 * Entry: the request, a depth table, a shift and a packet.
 * Exit: the packet. */
/* @implements 0x004D9714 ff7 DrawTyphonPieceModel */
PsxShadedQuad *DrawTyphonPieceModel(TyphonPieceRequest *request, int depthTable, int depthShift, int packetIn)
{
    int theDepth;
    PsxTexturedQuad *texturedQuad;
    int notUsed;
    PsxTexturedQuad *texturedTriangle;
    int i;
    TyphonPieceFace *faceWords;
    PsxShadedQuad *myShadedQuad;
    int pointFlags;
    int ownFacing;
    PsxShadedQuad *shadedTriangle;
    int theGrey[2];
    int count;
    TracedPoint *thisCornerC;
    int modelBaseWord;
    s16 thePageBits;
    TracedPoint *cornerB;
    int unusedNow;
    ScratchCorners *cornerA;

    modelBaseWord = (int)request->model + 4;
    faceWords = (TyphonPieceFace *)(modelBaseWord + *request->model);
    texturedTriangle = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = faceWords->cornerA;
    *(int *)&faceWords += 2;
    thePageBits = faceWords->cornerA & 0x19f | request->texturePage;
    *(int *)&faceWords += 2;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + *(s16 *)((char *)faceWords + 16));
        cornerB = (TracedPoint *)(modelBaseWord + *(s16 *)((char *)faceWords + 18));
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerA);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing > 0) {
                texturedTriangle->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                *(int *)((char *)texturedTriangle + 12) = faceWords->colourA;
                *(s16 *)((char *)texturedTriangle + 20) = faceWords->colourB;
                *(s16 *)((char *)texturedTriangle + 28) = *(s16 *)((char *)faceWords + 14);
                texturedTriangle->texturePage = thePageBits;
                if (battleResolutionMode != 2) {
                    texturedTriangle->u0 >>= 1;
                    texturedTriangle->v0 >>= 1;
                    texturedTriangle->u1 >>= 1;
                    texturedTriangle->v1 >>= 1;
                    texturedTriangle->u2 >>= 1;
                    texturedTriangle->v2 >>= 1;
                }
                if (request->flags & 0x80) {
                    theGrey[0] = faceWords->cornerD & 0xff;
                    theGrey[0] = theGrey[0] << 16 | 0x24000000 | theGrey[0] * 256 | theGrey[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)theGrey, request->fade, (ColourBytes *)((int)texturedTriangle + 4));
                        *(u8 *)((char *)texturedTriangle + 7) = 36;
                    } else {
                        texturedTriangle->colour = theGrey[0];
                    }
                } else {
                    texturedTriangle->colour = theGrey[0] << 16 | 0x24000000 | theGrey[0] * 256 | theGrey[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedTriangle);
            }
        }
        *(int *)&faceWords += 16;
    }
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    texturedQuad = texturedTriangle;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + faceWords->nextCornerA);
        cornerB = (TracedPoint *)(modelBaseWord + faceWords->nextCornerB);
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerC);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(modelBaseWord + faceWords->cornerD));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                texturedQuad->tag = 0x9000000;
                *(int *)((char *)texturedQuad + 12) = faceWords->colourA;
                *(s16 *)((char *)texturedQuad + 20) = faceWords->colourB;
                *(s16 *)((char *)texturedQuad + 28) = *(s16 *)((char *)faceWords + 14);
                *(s16 *)((char *)texturedQuad + 36) = faceWords->colourC;
                texturedQuad->texturePage = thePageBits;
                if (battleResolutionMode != 2) {
                    texturedQuad->u0 >>= 1;
                    texturedQuad->v0 >>= 1;
                    texturedQuad->u1 >>= 1;
                    texturedQuad->v1 >>= 1;
                    texturedQuad->u2 >>= 1;
                    texturedQuad->v2 >>= 1;
                    texturedQuad->u3 >>= 1;
                    texturedQuad->v3 >>= 1;
                }
                if (request->flags & 0x80) {
                    theGrey[0] = *(s16 *)((char *)faceWords + 18) & 0xff;
                    theGrey[0] = theGrey[0] << 16 | 0x2c000000 | theGrey[0] * 256 | theGrey[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)theGrey, request->fade, (ColourBytes *)((int)texturedQuad + 4));
                        *(u8 *)((char *)texturedQuad + 7) = 44;
                    } else {
                        texturedQuad->colour = theGrey[0];
                    }
                } else {
                    theGrey[0] = request->fade & 0xff;
                    texturedQuad->colour = theGrey[0] << 16 | 0x2c000000 | theGrey[0] * 256 | theGrey[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&faceWords += 20;
    }
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    shadedTriangle = (PsxShadedQuad *)texturedQuad;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + faceWords->nextCornerA);
        cornerB = (TracedPoint *)(modelBaseWord + faceWords->nextCornerB);
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerC);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                } else {
                    shadedTriangle->colour0 = faceWords->colourA;
                    shadedTriangle->colour1 = faceWords->colourB;
                    shadedTriangle->colour2 = faceWords->colourC;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&faceWords += 20;
    }
    count = faceWords->cornerA;
    *(int *)&faceWords += 4;
    myShadedQuad = shadedTriangle;
    cornerA = (ScratchCorners *)(modelBaseWord + faceWords->cornerA);
    cornerB = (TracedPoint *)(modelBaseWord + faceWords->cornerB);
    thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->cornerC);
    for (i = 0; i < count; i++) {
        GteLoadVertices(cornerA, cornerB, thisCornerC);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(modelBaseWord + faceWords->nextCornerC);
        cornerB = (TracedPoint *)(modelBaseWord + faceWords->nextCornerD);
        thisCornerC = (TracedPoint *)(modelBaseWord + faceWords->nextCornerE);
        GteStoreFlag(&pointFlags);
        if (!(pointFlags & 0x60000)) {
            if (request->flags & 0x20) {
                ownFacing = 1;
            } else {
                GteStoreFacing(&ownFacing);
            }
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(modelBaseWord + faceWords->cornerD));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                myShadedQuad->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), request->fade, (ColourBytes *)((int)myShadedQuad + 4), (ColourBytes *)((int)myShadedQuad + 12), (ColourBytes *)((int)myShadedQuad + 20));
                    PsxDpqColour((ColourBytes *)((int)faceWords + 20), request->fade, (ColourBytes *)((int)myShadedQuad + 28));
                } else {
                    myShadedQuad->colour0 = faceWords->colourA;
                    myShadedQuad->colour1 = faceWords->colourB;
                    myShadedQuad->colour2 = faceWords->colourC;
                    myShadedQuad->colour3 = *(int *)((char *)faceWords + 20);
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)myShadedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)myShadedQuad);
            }
        }
        *(int *)&faceWords += 24;
    }
    return myShadedQuad;
}

/* WHAT IT DOES: Draws the sky the enemies fall into.
 * HOW: It is there for 120 frames and turns slowly about y.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004D9FF6 ff7 DrawTyphonSky */
void DrawTyphonSky(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(typhonSkyMatrixWorkReady & 1)) {
        typhonSkyMatrixWorkReady |= 1;
        typhonSkyMatrixWork = (EffectScratchWork *)GetScratchpad(0);
    }
    typhonSkyModel = GetDrawingOfSet(1, typhonDrawings);
    PsxCompMatrix((PsxMatrix *)typhonViewMatrix, typhonSkyMatrix, (PsxMatrixNode *)typhonSkyMatrixWork);
    PsxSetRotMatrix((PsxTurnMatrix *)typhonSkyMatrixWork);
    PsxSetTransMatrix((PsxMatrixNode *)typhonSkyMatrixWork);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&typhonSkyModel, battleOrderingTable + 0x406c, 0, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 120) {
            task->state = 0xffff;
        } else {
            PsxRotMatrixY(16, (PsxMatrix *)typhonSkyMatrix);
        }
    }
}

/* WHAT IT DOES: Turns the world upside down and back again.
 * HOW: The eye and the target of the camera are turned about x round the origin. In 10 frames
 *      the turn goes to a half circle, mostly along a curve that starts slowly; then it shakes
 *      for 10 frames, stays for 100 and is taken back at once. When the summon hangs on the
 *      matrix of the camera, his place and turn are turned the other way, so that he seems to
 *      stand still.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004DA0F2 ff7 TurnTyphonWorldOver */
void TurnTyphonWorldOver(void)
{
    int easedProgress;
    int curProgress;
    int pass;
    int shake;
    EffectTask *theTask;
    int frames;

    theTask = &effectTasks[currentEffectTask];
    if (!(typhonTurnOverWorkReady & 1)) {
        typhonTurnOverWorkReady |= 1;
        typhonTurnOverWork = GetScratchpad(0);
    }
    if (!battlePaused) {
        if (!theTask->frame) {
            typhonSavedPlaceX = *(int *)&summonActorX;
            typhonSavedPlaceZ = *(int *)&summonActorZ;
        }
        frames = theTask->frame;
        if (frames < 10) {
            curProgress = (theTask->frame + 1 << 12) / 10;
            easedProgress = 0x1000 - curProgress;
            for (pass = 0; pass < 2; pass++) {
                easedProgress = PsxSin(easedProgress / 4);
            }
            easedProgress = 0x1000 - easedProgress;
            curProgress = easedProgress * 0xa00 + curProgress * 0x600 >> 12;
            battleWorldTurnX = curProgress * 0x800 >> 12;
        } else {
            frames -= 10;
            if (frames < 10) {
                curProgress = 0x1000 - (frames << 12) / 15 - 5;
                shake = curProgress * 32 >> 12;
                battleWorldTurnX = (frames & 1 ? shake : -shake) + 0x800;
            } else {
                frames -= 10;
                if (frames < 100) {
                    battleWorldTurnX = 0x800;
                } else {
                    battleWorldTurnX = 0;
                    theTask->state = 0xffff;
                }
            }
        }
    }
    if (summonParentMatrix == (int)battleCameraMatrix) {
        typhonTurnOverWork->corner0X = -battleWorldTurnX;
        summonActorTurnX = typhonTurnOverWork->corner0X;
        typhonTurnOverWork->corner0Z = 0;
        typhonTurnOverWork->corner0Y = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)typhonTurnOverWork, (PsxMatrix *)((int)typhonTurnOverWork + 24));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)typhonTurnOverWork + 24));
        typhonTurnOverWork->corner0X = *(s16 *)&typhonSavedPlaceX - cameraTargetX;
        typhonTurnOverWork->corner0Y = typhonSavedPlaceY - cameraTargetY;
        typhonTurnOverWork->corner0Z = *(s16 *)&typhonSavedPlaceZ - cameraTargetZ;
        PsxApplyRotMatrix((EffectScratchVector *)&typhonSavedPlaceX, (EffectScratchWork *)((int)typhonTurnOverWork + 8));
        summonActorX = cameraTargetX + *(int *)((char *)typhonTurnOverWork + 8);
        summonActorY = cameraTargetY + *(int *)((char *)typhonTurnOverWork + 12);
        summonActorZ = cameraTargetZ + *(int *)((char *)typhonTurnOverWork + 16);
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&battleWorldTurnX, (PsxMatrix *)((int)typhonTurnOverWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)typhonTurnOverWork + 24));
    PsxApplyRotMatrix((EffectScratchVector *)&cameraTargetX, (EffectScratchWork *)((int)typhonTurnOverWork + 8));
    cameraTargetX = typhonTurnOverWork->corner1X;
    cameraTargetY = typhonTurnOverWork->corner1Z;
    cameraTargetZ = typhonTurnOverWork->corner2X;
    PsxApplyRotMatrix((EffectScratchVector *)&cameraEyeX, (EffectScratchWork *)((int)typhonTurnOverWork + 8));
    cameraEyeX = typhonTurnOverWork->corner1X;
    cameraEyeY = typhonTurnOverWork->corner1Z;
    cameraEyeZ = typhonTurnOverWork->corner2X;
    if (!battlePaused) {
        theTask->frame++;
    }
}

/* WHAT IT DOES: Draws the holes the pieces leave in the ground.
 * HOW: Each hole is a black hexagon of two quads. All of them are drawn for 45 frames. Both
 *      quads are built in the same packet.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004DA486 ff7 DrawTyphonHoles */
void DrawTyphonHoles(void)
{
    PsxTexturedQuad *packet;
    int hole;
    EffectTask *holes;

    holes = &effectTasks[currentEffectTask];
    if (!(typhonHoleWorkReady & 1)) {
        typhonHoleWorkReady |= 1;
        typhonHoleWork = (EffectScratchWork *)GetScratchpad(0);
    }
    packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
    PsxSetRotMatrix((PsxTurnMatrix *)typhonViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)typhonViewMatrix);
    UpdateGteMatrices();
    for (hole = 0; hole < typhonHoleCount; hole++) {
        PsxRotAverage4Again((QuadCorners *)(hole * 48 + (int)typhonHoleSecondPoints), (SmokeEffectTask *)(hole * 48 + (int)typhonHoleThirdPoints), (TrailEdge *)(hole * 48 + (int)&typhonHoles[0].firstX), (SmokeEffectTask *)(hole * 48 + (int)typhonHoleFourthPoints), (int)typhonHoleWork, (int *)((int)typhonHoleWork + 4));
        if (!(typhonHoleWork->y & 0x60000)) {
            packet->tag = 0x5000000;
            packet->colour = 0x28000000;
            DrawPsxPrimitive((PsxPacket *)packet);
        }
        PsxRotAverage4Again((QuadCorners *)(hole * 48 + (int)&typhonHoles[0].firstX), (SmokeEffectTask *)(hole * 48 + (int)typhonHoleFourthPoints), (TrailEdge *)(hole * 48 + (int)typhonHoleSixthPoints), (SmokeEffectTask *)(hole * 48 + (int)typhonHoleFifthPoints), (int)typhonHoleWork, (int *)((int)typhonHoleWork + 4));
        if (!(typhonHoleWork->y & 0x60000)) {
            packet->tag = 0x5000000;
            packet->colour = 0x28000000;
            DrawPsxPrimitive((PsxPacket *)packet);
        }
    }
    battlePacketPointer = (PsxTexturedPacket *)packet;
    if (!battlePaused) {
        holes->frame++;
        if (holes->frame >= 45) {
            holes->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Breaks pieces out of the ground, which then fall to the sky.
 * HOW: Five per frame for 50 frames, 3000 to 9999 units from the middle, each one of three
 *      models with a random turn and size. Each piece leaves a hole with six points round its
 *      place, whose size goes with that of the piece. The place that is found for a piece is
 *      not tested. Two tests of a constant 0 keep second, unused values in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004DA64F ff7 StartTyphonGroundPieces */
void StartTyphonGroundPieces(void)
{
    int randomSize;
    int pieceRadius;
    TyphonPiece *curPiece;
    int j;
    int thisPieceIndex;
    int offsetZ;
    int offsetX;
    u8 textureV;
    u8 columnU;
    EffectTask *taskNow;
    int distance;
    int turn;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (thisPieceIndex = 0; thisPieceIndex < 5; thisPieceIndex++) {
        curPiece = TakeTyphonPiece((int)DrawTyphonFallingPiece);
        curPiece->state = rand() % 3;
        turn = rand() & 0xfff;
        if (0) {
            pieceRadius = 0x2710;
        } else {
            pieceRadius = rand() % 0x1b58 + 0xbb8;
        }
        distance = pieceRadius;
        offsetX = distance * PsxSin(turn) >> 12;
        offsetZ = distance * PsxCos(turn) >> 12;
        curPiece->x = offsetX;
        curPiece->y = 0;
        curPiece->z = offsetZ + 0x1b58;
        curPiece->stepY = 0;
        curPiece->turns = rand() & 0xffffff;
        if (0) {
            randomSize = 0x700;
        } else {
            randomSize = rand() % 0x600 + 256;
        }
        curPiece->size = *(u16 *)&randomSize;
        columnU = (offsetX + 0x2710) * 80 / 0x4e20;
        textureV = (offsetZ + 0x2710) * 80 / 0x4e20;
        curPiece->texturePlace = textureV * 256 | columnU;
        distance = curPiece->size * 0x1388 >> 12;
        for (j = 0; j < 6; j++) {
            turn = j * 682 + rand() % 512;
            *(s16 *)((char *)typhonHoles + typhonHoleCount * 48 + j * 8) = (distance * PsxSin(turn) >> 12) + offsetX;
            *(s16 *)((char *)typhonHoles + typhonHoleCount * 48 + j * 8 + 2) = 0;
            *(s16 *)((char *)typhonHoles + typhonHoleCount * 48 + j * 8 + 4) = (distance * PsxCos(turn) >> 12) + offsetZ + 0x1b58;
        }
        typhonHoleCount++;
    }
    taskNow->frame++;
    if (taskNow->frame >= 50) {
        taskNow->state = 0xffff;
    }
}

/* WHAT IT DOES: Finds a free place among the 300 pieces.
 * HOW: The first place without a routine gets the given one; state and frame of its record are
 *      set to 0.
 * Entry: the routine that draws the piece.
 * Exit: the record of the piece, or 0 when all places are taken. */
/* @implements 0x004DA8DD ff7 TakeTyphonPiece */
TyphonPiece *TakeTyphonPiece(int routine)
{
    int piece;

    for (piece = 0; piece < 300; piece++) {
        if (!typhonPieceRoutines[piece]) {
            typhonPieceRoutines[piece] = routine;
            typhonPieces[piece].state = 0;
            typhonPieces[piece].frame = 0;
            return &typhonPieces[piece];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws a piece of the ground that falls to the sky and moves it on.
 * HOW: Its speed gets larger towards the sky by 50 per frame and loses a 32nd each time. When
 *      it is 20000 units up it makes a puff of smoke; the first time it springs back, the
 *      second time it ends. The model number and the state are the same word. Two tests of a
 *      constant 0 keep second, unused values in the code.
 * Entry: the record of the piece.
 * Exit: nothing; the record is changed. */
/* @implements 0x004DA949 ff7 DrawTyphonFallingPiece */
void DrawTyphonFallingPiece(TyphonFallingPiece *piece)
{
    int randomSpeed;
    int randomSize;
    TyphonPiece *smoke;

    if (!(typhonPieceWorkReady & 1)) {
        typhonPieceWorkReady |= 1;
        typhonPieceWork = (EffectScratchVector *)GetScratchpad(0);
    }
    typhonPieceWork->x = piece->turnX * 16;
    typhonPieceWork->y = piece->turnY * 16;
    typhonPieceWork->z = piece->turnZ * 16;
    PsxRotMatrixYXZ(typhonPieceWork, (PsxMatrix *)((int)typhonPieceWork + 24));
    typhonPieceWork->farMatrixX = piece->x;
    typhonPieceWork->farMatrixY = piece->y;
    typhonPieceWork->farMatrixZ = piece->z;
    typhonPieceWork->scaleZ = piece->size;
    typhonPieceWork->scaleY = typhonPieceWork->scaleZ;
    typhonPieceWork->scaleX = typhonPieceWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)typhonPieceWork + 24), (ScaleWork *)((int)typhonPieceWork + 8));
    PsxCompMatrix((PsxMatrix *)typhonViewMatrix, (char *)((int)typhonPieceWork + 24), (PsxMatrixNode *)((int)typhonPieceWork + 24));
    DrawTyphonGroundPiece((PsxTurnMatrix *)((int)typhonPieceWork + 24), piece->state, piece->texturePlace);
    if (!battlePaused) {
        piece->y += piece->stepY;
        if (piece->y <= -0x4e20) {
            smoke = TakeTyphonPiece((int)DrawTyphonImpactSmoke);
            if (smoke) {
                smoke->x = piece->x;
                smoke->y = 0xb1e0;
                smoke->z = piece->z;
                if (0) {
                    randomSize = 0x8000;
                } else {
                    randomSize = rand() % 0x5000 + 0x3000;
                }
                smoke->size = *(u16 *)&randomSize;
            }
            if (!piece->bounceCount++) {
                piece->y = 0xb1e0;
                if (0) {
                    randomSpeed = 300;
                } else {
                    randomSpeed = rand() % 200 + 100;
                }
                piece->stepY = randomSpeed;
            } else {
                piece->state = 0xffff;
            }
        } else {
            piece->stepY = (piece->stepY * 0xf80 >> 12) - 50;
            piece->turnX++;
            piece->turnY += 8;
            piece->turnZ += 16;
        }
    }
}

/* WHAT IT DOES: Draws the smoke where a piece of the ground hits the sky.
 * HOW: The picture faces the camera and is moved 1000 units towards it. It ends with the last
 *      frame of the sprite.
 * Entry: the record of the smoke.
 * Exit: nothing; the record is changed. */
/* @implements 0x004DABD7 ff7 DrawTyphonImpactSmoke */
void DrawTyphonImpactSmoke(TyphonImpactSmoke *smoke)
{
    typhonImpactSmokeAnimation = GetSecondOfSet(20, typhonDrawings);
    typhonImpactSmokeTexture = GetSpriteOfSet(20, typhonDrawings);
    PlaceTyphonBillboard((EffectScratchVector *)((int)smoke + 4), smoke->size, -1000);
    typhonImpactSmokeFrame = smoke->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&typhonImpactSmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && typhonImpactSmokeAnimation) {
        smoke->frame++;
        if (smoke->frame == typhonImpactSmokeAnimation->kind->frameCount) {
            smoke->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Lets one target fall to the sky.
 * HOW: Starts the task that moves it; the state of the task holds the number of the target.
 * Entry: the number of the target.
 * Exit: nothing. */
/* @implements 0x004DAC96 ff7 StartTyphonTargetFall */
void StartTyphonTargetFall(s16 target)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)DropTyphonTarget)];
    task->state = target;
    task->stepY = 0;
}

/* WHAT IT DOES: Moves a target that falls to the sky and hits it.
 * HOW: The speed gets larger by 50 per frame. When the target is 20000 units up, less its
 *      radius, five puffs of smoke start round it. The first time it springs back; the second
 *      time the battle is told to show the hit and the task ends. Two tests of a constant 0
 *      keep second, unused values in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004DACCC ff7 DropTyphonTarget */
void DropTyphonTarget(void)
{
    int randomSpeed;
    int randomSize;
    ActorState *fallingTarget;
    TyphonPiece *newPiece;
    int puff;
    EffectTask *fall;
    int angle_kept;

    fall = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    fallingTarget = &battleActorStates[fall->state];
    fall->stepY -= 50;
    fallingTarget->y += fall->stepY;
    if (fallingTarget->y - fallingTarget->bodyRadius <= -0x4e20) {
        fallingTarget->y = fallingTarget->bodyRadius - 0x4e20;
        for (puff = 0; puff < 5; puff++) {
            newPiece = TakeTyphonPiece((int)DrawTyphonTargetSmoke);
            if (newPiece) {
                angle_kept = puff * 819 + rand() % 819;
                newPiece->x = fallingTarget->x + (fallingTarget->bodyRadius * PsxSin(angle_kept) >> 12);
                newPiece->y = 0xb1e0;
                newPiece->z = fallingTarget->z + (fallingTarget->bodyRadius * PsxCos(angle_kept) >> 12);
                if (0) {
                    randomSize = 0x8000;
                } else {
                    randomSize = rand() % 0x5000 + 0x3000;
                }
                newPiece->size = randomSize;
            }
        }
        if (!fall->frame) {
            if (0) {
                randomSpeed = 400;
            } else {
                randomSpeed = rand() % 200 + 200;
            }
            fall->stepY = *(u16 *)&randomSpeed;
            fall->frame++;
        } else {
            ShowTargetHit(fall->state);
            fall->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the smoke where a target hits the sky.
 * HOW: The picture faces the camera and is moved 1000 units towards it. The place is taken as
 *      one of the battle, not of the scene. It ends with the last frame of the sprite.
 * Entry: the record of the smoke.
 * Exit: nothing; the record is changed. */
/* @implements 0x004DAEC0 ff7 DrawTyphonTargetSmoke */
void DrawTyphonTargetSmoke(TyphonTargetSmoke *smoke)
{
    typhonTargetSmokeAnimation = GetSecondOfSet(20, typhonDrawings);
    typhonTargetSmokeTexture = GetSpriteOfSet(20, typhonDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)smoke + 4), smoke->size, -1000);
    typhonTargetSmokeFrame = smoke->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&typhonTargetSmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && typhonTargetSmokeAnimation) {
        smoke->frame++;
        if (smoke->frame == typhonTargetSmokeAnimation->kind->frameCount) {
            smoke->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Lets Typhon appear.
 * HOW: He is put 3000 units up at three quarters of his size, without colour and invisible,
 *      with a render flag of 8 for every body part. From frame 5 on he gets solid; at frame 15
 *      the flags are taken back.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004DAF7F ff7 ShowTyphon */
void ShowTyphon(void)
{
    int theProgress;
    int index;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else if (!task->frame) {
        task->frame++;
    } else {
        frames = task->frame;
        if (frames == 1) {
            summonActorY = 0xf448;
            summonActorBlue = 0;
            summonActorGreen = summonActorBlue;
            summonActorRed = summonActorGreen;
            summonActorTransparency = 0x1000;
            summonActorScale = 0xc00;
            for (index = 0; index < summonActorPartCount; index++) {
                summonActorRenderFlags[index] |= 8;
            }
        }
        if (frames >= 5) {
            theProgress = (frames - 5 << 12) / 10;
            summonActorTransparency = 0x1000 - theProgress;
        }
        task->frame++;
        if (task->frame >= 15) {
            for (index = 0; index < summonActorPartCount; index++) {
                summonActorRenderFlags[index] &= 0xf7;
            }
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a flat colour behind everything, which gets white in 20 frames.
 * HOW: After that the stage gets its hide flag 4 and the task ends. Of the two packets only the
 *      first is used, because the number of the set stays 0.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004DB0CF ff7 DrawTyphonBackdrop */
void DrawTyphonBackdrop(void)
{
    int packetSet;
    int curProgress;
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    packetSet = 0;
    typhonBackdropX = battleViewX;
    typhonBackdropY = battleViewY;
    typhonBackdropWidth = battleViewWidth;
    typhonBackdropHeight = battleViewHeight;
    frames = task->frame;
    if (frames < 20) {
        curProgress = (frames << 12) / 20;
        PsxSetFarColour(255, 255, 255);
        PsxDpqColour((ColourBytes *)typhonBackdropFirstColour, curProgress, (ColourBytes *)(packetSet * 16 + (int)typhonBackdropColour));
        SetPrimitiveDepth(0.9999f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)(packetSet * 16 + (int)typhonBackdropPackets));
    } else {
        stageHideFlags |= 4;
        task->state = 0xffff;
        return;
    }
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Flashes the screen white.
 * HOW: The white comes in 4 frames and goes in 4.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004DB1DE ff7 FlashTyphonWhite */
void FlashTyphonWhite(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            StartTyphonWhite(4);
        } else if (task->frame == 4) {
            EndTyphonWhite(4);
            task->state = 0xffff;
        }
        task->frame++;
    }
}
