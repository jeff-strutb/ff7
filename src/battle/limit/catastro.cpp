#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 6 models and sprites from the folder
 *      LIMIT/CATASTRO.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0. The sounds of the effect are loaded as well.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00468560 ff7 LoadCatastropheDrawings */
void LoadCatastropheDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !catastropheDrawings) {
        fileCount = 6;
        files = catastropheFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/CATASTRO", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&catastropheDrawings, (void *)drawResources);
        LoadSoundSets(catastropheSounds);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Barret's limit break Catastrophe.
 * HOW: Sets the sweep of the beam, the smoke, the number of the hit and the turn of the scene
 *      to their beginnings, loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00468601 ff7 PlayCatastrophe */
int PlayCatastrophe(int targetMask, int actor)
{
    catastrophePacketPointer = (PsxTexturedQuad *)GetPrimitiveBuffer();
    catastropheSweepStarted = 0;
    catastropheTarget = -1;
    catastropheNextTarget = 0;
    catastropheLastSmokeZ = 0;
    catastropheLastSmokeY = catastropheLastSmokeZ;
    catastropheLastSmokeX = catastropheLastSmokeY;
    catastropheHitCount = 0;
    catastropheSceneTurnZ = 0;
    catastropheSceneTurnY = catastropheSceneTurnZ;
    catastropheSceneTurn = catastropheSceneTurnY;
    LoadCatastropheDrawings();
    StartCatastrophe(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of Catastrophe: the camera, the leap, the beam and the one
 *      that waits for the end.
 * HOW: The scene has its middle at the depth of the targets, on the line x = 0, and is turned
 *      round when they stand on the other side of the actor. The beam has 90 frames for all
 *      targets together, and half of the time of each target goes to the way to it, the rest to
 *      the turn towards the next one. The effect takes the camera and bit 8 of the stage's hide
 *      flags is set.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing; the list of the hits is filled. */
/* @implements 0x00468695 ff7 StartCatastrophe */
void StartCatastrophe(int targetMask, int actor)
{
    int curTargetCount;
    int task;

    StartEffectTask((int)WaitForCatastropheEnd);
    catastropheTargetMask = targetMask;
    catastropheActor = actor;
    GetTargetsCentre(catastropheTargetMask, (PointWork *)catastropheTargetsCentre);
    if (catastropheTargetsCentreZ < battleActorStates[actor].z) {
        catastropheSceneTurnY = 0x800;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&catastropheSceneTurn, (PsxMatrix *)catastropheSceneMatrix);
    catastropheSceneX = 0;
    catastropheSceneY = 0;
    catastropheSceneZ = catastropheTargetsCentreZ;
    curTargetCount = CountTargets(targetMask);
    catastropheFramesPerTarget = 90 / curTargetCount;
    catastropheReachFrames = catastropheFramesPerTarget / 2;
    catastropheTurnFrames = catastropheFramesPerTarget - catastropheReachFrames;
    ListCatastropheHits();
    task = StartEffectTask((int)RunCatastrophe) * 32 + (int)&effectTasks[0].state;
    *(Block8 *)((char *)task + 4) = *(Block8 *)catastropheTargetsCentre;
    StartEffectTask((int)MoveCatastropheActor);
    StartCatastropheCamera((int)catastropheCameraScript, (int)catastropheSceneMatrix, actor);
    cinematicEffectActive = 1;
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names no actor.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x004687D2 ff7 StartCatastropheCamera */
void StartCatastropheCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunCatastropheCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of
 *      Catastrophe.
 * HOW: Eye and target each have a record with a command that runs for some frames. When one has
 *      no frames left, words are read from the script; bit 0x40 of a command is for the eye. 0
 *      waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance to the other
 *      point changes evenly, 4 goes there with a steady pull, 5 goes there along an ease curve,
 *      6 hangs the point on an actor and a part of its body, 7 lets go of it, 8 sets the
 *      distance of the projection, 9 leaves the camera alone; any other word ends the task.
 *      Then both points move on by a frame. The places are carried through the matrix of the
 *      scene; a point that hangs on an actor is only turned by it and then added to the actor's
 *      place. Without a matrix the places are used as they are.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; cameraEye and cameraTarget are set. */
/* @implements 0x00468812 ff7 RunCatastropheCamera */
void RunCatastropheCamera(void)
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
            catastropheEyeCommandFrames = 0;
            catastropheTargetCommandFrames = 0;
            catastropheCameraEyeActor = 0xffff;
            catastropheCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!catastropheEyeCommandFrames || !catastropheTargetCommandFrames) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                catastropheMovingPoint = (CatastropheCameraPoint *)&catastropheCameraEye;
                catastropheOtherPoint = (CatastropheCameraPoint *)&catastropheCameraTarget;
            } else {
                catastropheMovingPoint = (CatastropheCameraPoint *)&catastropheCameraTarget;
                catastropheOtherPoint = (CatastropheCameraPoint *)&catastropheCameraEye;
            }
            catastropheMovingPoint->command = word & ~0xc0;
            switch ((u32)catastropheMovingPoint->command) {
            case 0:
                catastropheMovingPoint->framesLeft = ReadCatastropheFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                catastropheMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                catastropheMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                catastropheMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                catastropheMovingPoint->framesLeft = ReadCatastropheFrames((int *)((int)cameraTask + 12));
                catastropheMovingPoint->stepX = (*cameraTask->script - catastropheMovingPoint->x) / catastropheMovingPoint->framesLeft;
                cameraTask->script++;
                catastropheMovingPoint->stepY = (*cameraTask->script - catastropheMovingPoint->y) / catastropheMovingPoint->framesLeft;
                cameraTask->script++;
                catastropheMovingPoint->stepZ = (*cameraTask->script - catastropheMovingPoint->z) / catastropheMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = catastropheOtherPoint->x - catastropheMovingPoint->x;
                place->y = catastropheOtherPoint->y - catastropheMovingPoint->y;
                place->z = catastropheOtherPoint->z - catastropheMovingPoint->z;
                catastropheMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)catastropheMovingPoint + 24) = *(Block8 *)((char *)catastropheMovingPoint + 16);
                catastropheMovingPoint->framesLeft = ReadCatastropheFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                catastropheMovingPoint->stepX = (place->x - catastropheMovingPoint->x) / catastropheMovingPoint->framesLeft;
                catastropheMovingPoint->stepY = (place->y - catastropheMovingPoint->y) / catastropheMovingPoint->framesLeft;
                catastropheMovingPoint->stepZ = (place->z - catastropheMovingPoint->z) / catastropheMovingPoint->framesLeft;
                switch (catastropheOtherPoint->command) {
                case 2:
                    otherEnd->x = catastropheOtherPoint->x + catastropheOtherPoint->stepX * catastropheOtherPoint->framesLeft;
                    otherEnd->y = catastropheOtherPoint->y + catastropheOtherPoint->stepY * catastropheOtherPoint->framesLeft;
                    otherEnd->z = catastropheOtherPoint->z + catastropheOtherPoint->stepZ * catastropheOtherPoint->framesLeft;
                    break;
                default:
                    otherEnd->x = catastropheOtherPoint->x;
                    otherEnd->y = catastropheOtherPoint->y;
                    otherEnd->z = catastropheOtherPoint->z;
                }
                place->x -= otherEnd->x;
                place->y -= otherEnd->y;
                place->z -= otherEnd->z;
                catastropheMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - catastropheMovingPoint->progress) / catastropheMovingPoint->framesLeft;
                break;
            case 4:
                catastropheMovingPoint->framesLeft = ReadCatastropheFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - catastropheMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - catastropheMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - catastropheMovingPoint->z;
                cameraTask->script++;
                catastropheMovingPoint->baseX = (place->x - catastropheMovingPoint->stepX * catastropheMovingPoint->framesLeft) * 2 / (catastropheMovingPoint->framesLeft * catastropheMovingPoint->framesLeft);
                catastropheMovingPoint->baseY = (place->y - catastropheMovingPoint->stepY * catastropheMovingPoint->framesLeft) * 2 / (catastropheMovingPoint->framesLeft * catastropheMovingPoint->framesLeft);
                catastropheMovingPoint->baseZ = (place->z - catastropheMovingPoint->stepZ * catastropheMovingPoint->framesLeft) * 2 / (catastropheMovingPoint->framesLeft * catastropheMovingPoint->framesLeft);
                break;
            case 5:
                catastropheMovingPoint->framesLeft = ReadCatastropheFrames((int *)((int)cameraTask + 12));
                catastropheMovingPoint->easeCurve = *cameraTask->script;
                cameraTask->script++;
                catastropheMovingPoint->progress = 0;
                catastropheMovingPoint->progressStep = 0x1000 / catastropheMovingPoint->framesLeft;
                catastropheMovingPoint->baseX = catastropheMovingPoint->x;
                catastropheMovingPoint->baseY = catastropheMovingPoint->y;
                catastropheMovingPoint->baseZ = catastropheMovingPoint->z;
                catastropheMovingPoint->stepX = *cameraTask->script - catastropheMovingPoint->x;
                cameraTask->script++;
                catastropheMovingPoint->stepY = *cameraTask->script - catastropheMovingPoint->y;
                cameraTask->script++;
                catastropheMovingPoint->stepZ = *cameraTask->script - catastropheMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(catastropheMovingPoint->actor = *cameraTask->script++)) {
                    catastropheMovingPoint->actor = cameraTask->actorOrPage;
                }
                catastropheMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                catastropheMovingPoint->actor = 0xffff;
                break;
            case 9:
                catastropheMovingPoint->framesLeft = ReadCatastropheFrames((int *)((int)cameraTask + 12));
                break;
            case 8:
                battleViewDistance = *cameraTask->script;
                cameraTask->script++;
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        catastropheMovingPoint = (CatastropheCameraPoint *)&catastropheCameraEye;
        catastropheOtherPoint = (CatastropheCameraPoint *)&catastropheCameraTarget;
        for (side = 0; side < 2; side++) {
            switch ((u32)catastropheMovingPoint->command) {
            case 0:
                break;
            case 4:
                catastropheMovingPoint->stepX += catastropheMovingPoint->baseX;
                catastropheMovingPoint->stepY += catastropheMovingPoint->baseY;
                catastropheMovingPoint->stepZ += catastropheMovingPoint->baseZ;
            case 2:
                catastropheMovingPoint->x += catastropheMovingPoint->stepX;
                catastropheMovingPoint->y += catastropheMovingPoint->stepY;
                catastropheMovingPoint->z += catastropheMovingPoint->stepZ;
                break;
            case 3:
                catastropheMovingPoint->baseX += catastropheMovingPoint->stepX;
                catastropheMovingPoint->baseY += catastropheMovingPoint->stepY;
                catastropheMovingPoint->baseZ += catastropheMovingPoint->stepZ;
                catastropheMovingPoint->progress += catastropheMovingPoint->progressStep;
                thisWide->x = catastropheOtherPoint->x - catastropheMovingPoint->baseX;
                thisWide->y = catastropheOtherPoint->y - catastropheMovingPoint->baseY;
                thisWide->z = catastropheOtherPoint->z - catastropheMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                catastropheMovingPoint->x = catastropheOtherPoint->x - (place->x * catastropheMovingPoint->progress >> 12);
                catastropheMovingPoint->y = catastropheOtherPoint->y - (place->y * catastropheMovingPoint->progress >> 12);
                catastropheMovingPoint->z = catastropheOtherPoint->z - (place->z * catastropheMovingPoint->progress >> 12);
                break;
            case 5:
                catastropheMovingPoint->progress += catastropheMovingPoint->progressStep;
                progress = catastropheMovingPoint->progress;
                progress = EaseCatastropheMove(progress, catastropheMovingPoint->easeCurve);
                catastropheMovingPoint->x = catastropheMovingPoint->baseX + (catastropheMovingPoint->stepX * progress >> 12);
                catastropheMovingPoint->y = catastropheMovingPoint->baseY + (catastropheMovingPoint->stepY * progress >> 12);
                catastropheMovingPoint->z = catastropheMovingPoint->baseZ + (catastropheMovingPoint->stepZ * progress >> 12);
            }
            catastropheMovingPoint->framesLeft--;
            catastropheMovingPoint = (CatastropheCameraPoint *)&catastropheCameraTarget;
            catastropheOtherPoint = (CatastropheCameraPoint *)&catastropheCameraEye;
        }
    }
    if (cameraTask->parentMatrix) {
        if (catastropheCameraEye != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (catastropheCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&catastropheCameraEyeX, thisWide, &projectionFlags);
                cameraEyeX = thisWide->x;
                cameraEyeY = thisWide->y;
                cameraEyeZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&catastropheCameraEyeX, thisWide);
                if (catastropheCameraEyeBone != -1) {
                    GetActorBonePosition(catastropheCameraEyeActor, catastropheCameraEyeBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[catastropheCameraEyeActor].x;
                    place->y = battleActorStates[catastropheCameraEyeActor].y;
                    place->z = battleActorStates[catastropheCameraEyeActor].z;
                }
                cameraEyeX = thisWide->x + place->x;
                cameraEyeY = thisWide->y + place->y;
                cameraEyeZ = thisWide->z + place->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (catastropheCameraTarget != 9) {
            if (catastropheCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&catastropheCameraTargetX, thisWide, &projectionFlags);
                cameraTargetX = thisWide->x;
                cameraTargetY = thisWide->y;
                cameraTargetZ = thisWide->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&catastropheCameraTargetX, thisWide);
                if (catastropheCameraTargetBone != -1) {
                    GetActorBonePosition(catastropheCameraTargetActor, catastropheCameraTargetBone, (PointWork *)place);
                } else {
                    place->x = battleActorStates[catastropheCameraTargetActor].x;
                    place->y = battleActorStates[catastropheCameraTargetActor].y;
                    place->z = battleActorStates[catastropheCameraTargetActor].z;
                }
                cameraTargetX = thisWide->x + place->x;
                cameraTargetY = thisWide->y + place->y;
                cameraTargetZ = thisWide->z + place->z;
            }
        }
    } else {
        if (catastropheCameraEye != 9) {
            *(int *)&cameraEyeX = catastropheCameraEyeX;
            *(int *)&cameraEyeZ = catastropheCameraEyeZ;
        }
        if (catastropheCameraTarget != 9) {
            *(int *)&cameraTargetX = catastropheCameraTargetX;
            *(int *)&cameraTargetZ = catastropheCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table the effect can fill; the table is
 *      not filled here.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x00469758 ff7 ReadCatastropheFrames */
s16 ReadCatastropheFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = catastropheScriptFrames[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress of 0 to 0x1000 into one that speeds up or slows down.
 * HOW: The high byte of the curve says how often a quarter of a sine wave is put on it:
 *      positive slows down at the end, negative is done from the other end and slows down at
 *      the start. The low byte mixes the bent progress with the even one, in 256ths.
 * Entry: the progress and the curve.
 * Exit: the bent progress. */
/* @implements 0x00469792 ff7 EaseCatastropheMove */
int EaseCatastropheMove(int progress, int curve)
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

/* WHAT IT DOES: Makes Barret leap high up, hang there while he fires, and fall down again.
 * HOW: From frame 54 on he rises 10,000 units in 10 frames, slower and slower. His animation is
 *      held from 49 frames after the beam starts until the last frame before the fall, 65
 *      frames later. He falls in 10 frames, faster and faster, and is put on the ground. Dust
 *      is started at the leap and at the landing.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046985F ff7 MoveCatastropheActor */
void MoveCatastropheActor(void)
{
    int notUsed;
    EffectTask *leap;
    int frames;

    leap = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        frames = leap->frame + 1;
        if (frames < 54) {
        } else {
            frames -= 54;
            if (frames < 10) {
                if (!frames) {
                    StartEffectTask((int)StartCatastropheDust);
                }
                battleActorStates[catastropheActor].y = frames * frames * 200 / 2 + frames * -0x7d0;
            } else {
                frames -= 10;
                if (frames < 19) {
                } else {
                    frames -= 19;
                    if (frames < 115) {
                        if (frames == 49) {
                            actorLooks[catastropheActor].flags |= 2;
                        } else if (frames == 114) {
                            actorLooks[catastropheActor].flags &= 0xfffd;
                        }
                    } else {
                        frames -= 115;
                        if (frames < 10) {
                            battleActorStates[catastropheActor].y = frames * frames * 200 / 2 - 0x2710;
                        } else {
                            StartEffectTask((int)StartCatastropheDust);
                            battleActorStates[catastropheActor].y = 0;
                            leap->state = 0xffff;
                            return;
                        }
                    }
                }
            }
        }
        leap->frame++;
    }
}

/* WHAT IT DOES: Starts two puffs of smoke at the actor for each of four frames.
 * HOW: Each puff stands within 500 units of the actor and 100 units off its place along y, with
 *      a random size of 0x1000 to 0x17FF. The test of a constant 0 keeps a second, unused size
 *      in the code.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004699EC ff7 StartCatastropheDust */
void StartCatastropheDust(void)
{
    int dustSize;
    int index;
    EffectTask *task;
    int size;

    task = &effectTasks[currentEffectTask];
    if (!(catastropheDustPlaceReady & 1)) {
        catastropheDustPlaceReady |= 1;
        catastropheDustPlace = GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    for (index = 0; index < 2; index++) {
        catastropheDustPlace->corner0X = battleActorStates[catastropheActor].x + rand() % 1000 + (-500);
        catastropheDustPlace->corner0Y = battleActorStates[catastropheActor].y + 100;
        catastropheDustPlace->corner0Z = battleActorStates[catastropheActor].z + rand() % 1000 + (-500);
        if (0) {
            dustSize = 0x1800;
        } else {
            dustSize = rand() % 0x800 + 0x1000;
        }
        size = dustSize;
        StartDustPuff((int)catastropheDustPlace, size, size);
    }
    task->frame++;
    if (task->frame >= 4) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Runs Catastrophe frame by frame: the charge at the gun, the beam with its hits,
 *      and the end.
 * HOW: Each frame works out where the mouth of the gun is. Frame 0 fades the stage towards a
 *      dark red, frame 30 starts the smoke of the charge, frame 64 a ground task that draws
 *      nothing. Frame 83 starts the beam with a flash; 15 frames later the camera shakes, and
 *      from then on the battle is told of a hit every ninth frame, ten in all, taken from the
 *      list of the hits. At frame 198 the screen goes dark and light again, at 208 the landing
 *      is heard, and at 218 the stage is whole again and the sounds are freed.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00469B55 ff7 RunCatastrophe */
void RunCatastrophe(void)
{
    int ownUnused;
    int newTask;
    ImpactRecord *message;
    EffectTask *theTask;
    int frames;

    theTask = &effectTasks[currentEffectTask];
    if (!(catastropheMuzzleWorkReady & 1)) {
        catastropheMuzzleWorkReady |= 1;
        catastropheMuzzleWork = GetScratchpad(0);
    }
    MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)(catastropheActor * 64 + (int)actorWeaponMatrices), (PsxTurnMatrix *)catastropheMuzzleWork);
    PsxApplyMatrixSV((PsxMatrix *)catastropheMuzzleWork, (EffectScratchVector *)catastropheMuzzlePoint, (PointWork *)&catastropheMuzzleX);
    catastropheMuzzleX += catastropheMuzzleWork->corner2Y;
    catastropheMuzzleY += catastropheMuzzleWork->corner2Pad;
    catastropheMuzzleZ += catastropheMuzzleWork->corner3Y;
    if (battlePaused) {
    } else {
        frames = theTask->frame;
        if (frames < 54) {
            if (!frames) {
                stageColourRed = 64;
                stageColourGreen = 16;
                stageColourBlue = 0;
                FadeStageBrightness(0x500, 10);
            }
            if (frames == 30) {
                newTask = StartEffectTask((int)StartCatastropheSmoke) * 32 + (int)&effectTasks[0].state;
                PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(catastropheActor * 0x1aec + (int)&battleActorStates[0].x)), 396);
            }
        } else {
            frames -= 54;
            if (frames < 10) {
            } else {
                frames -= 10;
                if (frames < 19) {
                    if (!frames) {
                        catastropheGroundTask = StartEffectTask((int)RunCatastropheGround) * 32 + (int)&effectTasks[0].state;
                    }
                } else {
                    frames -= 19;
                    if (frames < 115) {
                        if (!frames) {
                            StartEffectTask((int)DrawCatastropheBeam);
                            newTask = StartEffectTask((int)DrawCatastropheMuzzleFlash) * 32 + (int)&effectTasks[0].state;
                            *(Block8 *)((char *)newTask + 4) = *(Block8 *)&catastropheMuzzleX;
                            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&catastropheMuzzleX), 386);
                        }
                        if (frames == 15) {
                            StartEffectTask((int)ShakeCatastropheCamera);
                        }
                        if (frames >= 15) {
                            frames -= 15;
                            if (frames % 9 == 4 && catastropheHitCount < 10) {
                                message = NewEffectMessage(10);
                                message->target = catastropheHits[catastropheHitCount].target;
                                message->angle = catastropheHits[catastropheHitCount].hitNumber;
                                catastropheHitCount++;
                            }
                        }
                    } else {
                        frames -= 115;
                        if (frames < 10) {
                            if (!frames) {
                                StartEffectTask((int)DarkenCatastropheScreen);
                            }
                        } else {
                            frames -= 10;
                            if (frames < 10) {
                                if (!frames) {
                                    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(catastropheActor * 0x1aec + (int)&battleActorStates[0].x)), 56);
                                }
                            } else {
                                stageHideFlags = 0;
                                theTask->state = 0xffff;
                                UnloadSoundEffect(396, 15);
                                UnloadSoundEffect(386, 15);
                                UnloadSoundEffect(56, 15);
                            }
                        }
                    }
                }
            }
        }
        theTask->frame++;
    }
}

/* WHAT IT DOES: Shakes the camera while the beam burns.
 * HOW: The camera is moved by 100 up and down in turn for 100 frames, then put back.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00469EAA ff7 ShakeCatastropheCamera */
void ShakeCatastropheCamera(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame & 1) {
            cameraShakeY = 100;
        } else {
            cameraShakeY = 0xff9c;
        }
        task->frame++;
        if (task->frame >= 100) {
            cameraShakeY = 0;
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash at the mouth of the gun when the beam starts.
 * HOW: It faces the camera, grows for 3 frames to twice its size and fades in 5 more. It is
 *      drawn in front of everything.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00469F23 ff7 DrawCatastropheMuzzleFlash */
void DrawCatastropheMuzzleFlash(void)
{
    EffectTask *task;
    int frames;
    int size;

    task = &effectTasks[currentEffectTask];
    catastropheFlashModel = GetDrawingOfSet(1, catastropheDrawings);
    frames = task->frame;
    if (frames < 3) {
        size = (frames << 13) / 3;
        catastropheFlashFade = 0;
    } else {
        frames -= 3;
        if (frames < 5) {
            size = 0x2000;
            catastropheFlashFade = (frames << 12) / 5;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), size, 0);
    catastrophePacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&catastropheFlashModel, battleOrderingTable + 0x4084, 0, (PsxTexturedPacket *)catastrophePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: A task for a picture on the ground that was taken out: it only counts 138
 *      frames.
 * HOW: In its first frame it hands a place and four numbers (896, 0, 128 and 256) to one
 *      routine, and in each frame the place to another; both are empty.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046A011 ff7 RunCatastropheGround */
void RunCatastropheGround(void)
{
    int curUnused[2];
    EffectTask *task;
    int area;
    int areaY;
    int areaWidthUsed;
    int theAreaHeight;

    task = &effectTasks[currentEffectTask];
    area = 896;
    areaY = 0;
    areaWidthUsed = 128;
    theAreaHeight = 256;
    if (!task->frame) {
        catastropheGroundPlaceZ = catastropheSceneZ;
        InitCatastropheGround((int)catastropheGroundPlace, (int)&area);
        catastropheGroundPlaceY = 0;
    }
    DrawCatastropheGround((int)catastropheGroundPlace);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 138) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty; it is called once with a place and four numbers.
 * Entry: the place and the numbers, both unused.
 * Exit: nothing. */
/* @implements 0x0046A0BC ff7 InitCatastropheGround */
void InitCatastropheGround(int place, int area)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty; it is called each frame with a place.
 * Entry: the place, unused.
 * Exit: nothing. */
/* @implements 0x0046A0C1 ff7 DrawCatastropheGround */
void DrawCatastropheGround(int place)
{
}

/* WHAT IT DOES: Draws the ball of energy at the gun and then the beam that sweeps over the
 *      enemies.
 * HOW: For 15 frames the model grows at the mouth of the gun, and a ring is started at it every
 *      5 frames. For the next 100 the beam is stretched from the gun to a point on the ground
 *      that wanders from target to target; the model is 12,500 long. Each of these frames
 *      starts three explosions and two rising flames round that point. Five short streaks along
 *      the beam are started each frame until frame 109. Three tests of a constant 0 keep
 *      second, unused values in the code; the choice between two widths by odd and even frames
 *      gives the same width.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046A0C6 ff7 DrawCatastropheBeam */
void DrawCatastropheBeam(void)
{
    int along;
    int curStreakLength;
    int streakSide;
    int theRiseSpeed;
    int flameSize;
    MovingEffectTask *part;
    int beamLength;
    int indexValue;
    int unused;
    EffectTask *curBeam;
    int frames;
    int distance;
    int oneAngle;

    curBeam = &effectTasks[currentEffectTask];
    if (!(catastropheBeamWorkReady & 1)) {
        catastropheBeamWorkReady |= 1;
        catastropheBeamWork = (EffectScratchWork *)GetScratchpad(0);
    }
    catastropheBeamModel = GetDrawingOfSet(0, catastropheDrawings);
    frames = curBeam->frame;
    if (frames < 15) {
        if (!battlePaused && !(curBeam->frame % 5)) {
            StartEffectTask((int)DrawCatastropheRing);
        }
        PsxCompMatrix((PsxMatrix *)(catastropheActor * 64 + (int)actorWeaponMatrices), catastropheBallMatrix, (PsxMatrixNode *)catastropheBeamViewMatrix);
        OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)catastropheBeamViewMatrix);
        catastropheBeamScaleX = frames * 0xd00 / 15;
        PsxScaleMatrix((PsxMatrix *)catastropheBeamViewMatrix, (ScaleWork *)&catastropheBeamScaleX);
    } else {
        frames -= 15;
        if (frames < 100) {
            if (!battlePaused) {
                SweepCatastropheBeam((PsxShortVector *)&catastropheBeamEndX);
                MarkCatastropheGround((int)&catastropheBeamEndX);
                for (indexValue = 0; indexValue < 3; indexValue++) {
                    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCatastropheExplosion)];
                    oneAngle = (indexValue << 12) / 3 + rand() % 0x555;
                    part->x = catastropheBeamEndX + (PsxSin(oneAngle) * 1000 >> 12);
                    part->y = 0;
                    part->z = catastropheBeamEndZ + (PsxCos(oneAngle) * 1000 >> 12);
                }
                for (indexValue = 0; indexValue < 2; indexValue++) {
                    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCatastropheFlame)];
                    oneAngle = (indexValue << 12) / 2 + rand() % 0x800;
                    distance = rand() % 700 + 500;
                    part->x = catastropheBeamEndX + (PsxSin(oneAngle) * distance >> 12);
                    part->y = 0;
                    part->z = catastropheBeamEndZ + (PsxCos(oneAngle) * distance >> 12);
                    if (0) {
                        flameSize = 0x6000;
                    } else {
                        flameSize = rand() % 0x2000 + 0x4000;
                    }
                    part->valueC = flameSize;
                    if (0) {
                        theRiseSpeed = 100;
                    } else {
                        theRiseSpeed = rand() % 50 + 50;
                    }
                    part->stepY = theRiseSpeed;
                }
            }
            beamLength = AimCatastropheBeam((PointWork *)&catastropheMuzzleX, (PsxShortVector *)&catastropheBeamEndX, (PsxTurnMatrix *)catastropheBeamMatrix);
            catastropheBeamScaleX = curBeam->frame & 1 ? 0xd00 : 0xd00;
            catastropheBeamScaleY = (beamLength << 12) / 0x30d4;
            PsxCompMatrix((PsxMatrix *)battleCameraMatrix, catastropheBeamMatrix, (PsxMatrixNode *)catastropheBeamViewMatrix);
            OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)catastropheBeamViewMatrix);
            PsxScaleMatrix((PsxMatrix *)catastropheBeamViewMatrix, (ScaleWork *)&catastropheBeamScaleX);
        } else {
            curBeam->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)catastropheBeamViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)catastropheBeamViewMatrix);
    catastrophePacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&catastropheBeamModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)catastrophePacketPointer);
    if (!battlePaused) {
        curBeam->frame++;
        if (curBeam->frame < 109) {
            for (indexValue = 0; indexValue < 5; indexValue++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCatastropheStreak)];
                if (0) {
                    streakSide = 0x5dc;
                } else {
                    streakSide = rand() % 0xbb8 - 0x5dc;
                }
                part->stepX = streakSide;
                part->x = streakSide;
                if (0) {
                    curStreakLength = 0x7d0;
                } else {
                    curStreakLength = rand() % 0x5dc + 500;
                }
                oneAngle = curStreakLength;
                if (0x30d4 - oneAngle == 1000) {
                    along = 0x30d4 - oneAngle;
                } else {
                    along = rand() % (0x30d4 - oneAngle - 1000) + 1000;
                }
                part->y = along;
                part->stepY = *(s16 *)&along + oneAngle;
                part->stepZ = 0;
                part->z = 0;
            }
        }
    }
}

/* WHAT IT DOES: Makes the matrix that lays the beam between two points.
 * HOW: The y axis goes along the beam. The x axis is flat to the depth and square to it, and
 *      the z axis is the product of the two.
 * Entry: the start, the end and the matrix to fill.
 * Exit: the distance of the two points. */
/* @implements 0x0046A5DF ff7 AimCatastropheBeam */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int AimCatastropheBeam(PointWork *start, PsxShortVector *end, PsxTurnMatrix *matrix)
{
    int theDistance;
    s16 ownDepthX;
    s16 thirdY;
    s16 thisDepthZ;
    int notUsed;
    int directionX;
    int directionY;
    int alongZKept;
    int directionRest;
    int curSideX;
    int sideY;
    int ownSideZ;
    int unused;

    directionX = 0;
    directionY = -0x1000;
    alongZKept = 0;
    memset(&directionRest, 0, 4);
    directionX = end->x - start->x;
    directionY = end->y - start->y;
    alongZKept = end->z - start->z;
    theDistance = PsxSquareRoot0(PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX));
    curSideX = directionY;
    sideY = -directionX;
    ownSideZ = 0;
    PsxVectorNormal((EffectScratchWork *)&curSideX, (EffectScratchWork *)&curSideX);
    PsxOuterProduct12((ScaleWork *)&curSideX, (ScaleWork *)&directionX, (EffectScratchWork *)&ownDepthX);
    PsxVectorNormal((EffectScratchWork *)&ownDepthX, (EffectScratchWork *)&ownDepthX);
    matrix->m00 = curSideX;
    matrix->m10 = sideY;
    matrix->m20 = ownSideZ;
    matrix->m01 = directionX;
    matrix->m11 = directionY;
    matrix->m21 = alongZKept;
    matrix->m02 = ownDepthX;
    matrix->m12 = thirdY;
    matrix->m22 = thisDepthZ;
    matrix->transX = start->x;
    matrix->transY = start->y;
    matrix->transZ = start->z;
    return theDistance;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty; it is called each frame with the point where the beam meets the
 *      ground.
 * Entry: the point, unused.
 * Exit: nothing. */
/* @implements 0x0046A72A ff7 MarkCatastropheGround */
void MarkCatastropheGround(int place)
{
}

/* WHAT IT DOES: Draws an explosion where the beam meets the ground.
 * HOW: Plays the sprite frame by frame, facing the camera at five times its size, and ends the
 *      task after its last frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046A72F ff7 DrawCatastropheExplosion */
void DrawCatastropheExplosion(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    catastropheExplosionAnimation = GetSecondOfSet(4, catastropheDrawings);
    catastropheExplosionTexture = GetSpriteOfSet(4, catastropheDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x5000, 0);
    catastropheExplosionFrame = task->frame;
    catastrophePacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&catastropheExplosionAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)catastrophePacketPointer);
    if (!battlePaused && catastropheExplosionAnimation) {
        task->frame++;
        if (task->frame >= catastropheExplosionAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a flame that rises near the end of the beam.
 * HOW: Plays the sprite frame by frame, facing the camera; it is not drawn when it is behind
 *      the camera. It rises by an even step until the last frame.
 * Entry: the task slot of the running effect (currentEffectTask); valueC is the size, stepY the
 *        rise per frame.
 * Exit: nothing. */
/* @implements 0x0046A800 ff7 DrawCatastropheFlame */
void DrawCatastropheFlame(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    catastropheFlameAnimation = GetSecondOfSet(3, catastropheDrawings);
    catastropheFlameTexture = GetSpriteOfSet(3, catastropheDrawings);
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, 0);
    catastropheFlameFrame = task->frame;
    if (matrix->transZ > 0) {
        catastrophePacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&catastropheFlameAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)catastrophePacketPointer);
    }
    if (!battlePaused) {
        if (catastropheFlameAnimation && (++task->frame) >= catastropheFlameAnimation->kind->frameCount) {
            task->state = 0xffff;
        } else {
            task->y -= task->stepY;
        }
    }
}

/* WHAT IT DOES: Draws a ring that spreads at the mouth of the gun while the energy gathers.
 * HOW: The ring hangs on the weapon at a fixed place, grows evenly to three times its size and
 *      fades to black in 10 frames.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046A8F9 ff7 DrawCatastropheRing */
void DrawCatastropheRing(void)
{
    int progress;
    EffectTask *ring;

    ring = &effectTasks[currentEffectTask];
    if (!(catastropheRingWorkReady & 1)) {
        catastropheRingWorkReady |= 1;
        catastropheRingWork = (PsxMatrixNode *)GetScratchpad(0);
    }
    catastropheRingModel = GetDrawingOfSet(2, catastropheDrawings);
    progress = (ring->frame << 12) / 10;
    catastropheRingWork->scaleZ = progress * 0x3000 >> 12;
    catastropheRingWork->scaleY = catastropheRingWork->scaleZ;
    catastropheRingWork->scaleX = catastropheRingWork->scaleY;
    catastropheRingFade = progress << 12 >> 12;
    PsxCompMatrix((PsxMatrix *)(catastropheActor * 64 + (int)actorWeaponMatrices), catastropheRingMatrix, catastropheRingWork);
    PsxScaleMatrix((PsxMatrix *)catastropheRingWork, (ScaleWork *)((int)catastropheRingWork + 30));
    PsxSetRotMatrix((PsxTurnMatrix *)catastropheRingWork);
    PsxSetTransMatrix(catastropheRingWork);
    PsxSetFarColour(0, 0, 0);
    catastrophePacketPointer = (PsxTexturedQuad *)DrawEffectModel((ModelDrawRequest *)&catastropheRingModel, battleOrderingTable + 112, 12, (PsxTexturedPacket *)catastrophePacketPointer);
    if (!battlePaused) {
        ring->frame++;
        if (ring->frame >= 10) {
            ring->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a short white line that shoots along the beam.
 * HOW: The line grows from its start to its end in 3 frames, then its start follows for 3
 *      frames. It is placed with the matrix of the beam.
 * Entry: the task slot of the running effect (currentEffectTask); the place is the start and
 *        the step fields are the end.
 * Exit: nothing. */
/* @implements 0x0046AA70 ff7 DrawCatastropheStreak */
void DrawCatastropheStreak(void)
{
    int theProgress;
    MovingEffectTask *task;
    int frames;
    PsxTexturedQuad *line;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(catastropheStreakCornersReady & 1)) {
        catastropheStreakCornersReady |= 1;
        catastropheStreakCorners = GetScratchpad(0);
    }
    frames = task->frame;
    if (frames < 3) {
        theProgress = (frames << 12) / 3;
        catastropheStreakCorners->corner0X = task->x;
        catastropheStreakCorners->corner0Y = task->y;
        catastropheStreakCorners->corner0Z = task->z;
        catastropheStreakCorners->corner1X = task->x + ((task->stepX - task->x) * theProgress >> 12);
        catastropheStreakCorners->corner1Y = task->y + ((task->stepY - task->y) * theProgress >> 12);
        catastropheStreakCorners->corner1Z = task->z + ((task->stepZ - task->z) * theProgress >> 12);
    } else {
        frames -= 3;
        if (frames < 3) {
            theProgress = 0x1000 - (frames << 12) / 3;
            catastropheStreakCorners->corner0X = task->x + ((task->stepX - task->x) * theProgress >> 12);
            catastropheStreakCorners->corner0Y = task->y + ((task->stepY - task->y) * theProgress >> 12);
            catastropheStreakCorners->corner0Z = task->z + ((task->stepZ - task->z) * theProgress >> 12);
            catastropheStreakCorners->corner1X = task->stepX;
            catastropheStreakCorners->corner1Y = task->stepY;
            catastropheStreakCorners->corner1Z = task->stepZ;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    line = catastrophePacketPointer;
    PsxSetRotMatrix((PsxTurnMatrix *)catastropheBeamViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)catastropheBeamViewMatrix);
    UpdateGteMatrices();
    catastropheStreakCorners->wideAZ = (int)PsxRotAverage3Again(catastropheStreakCorners, (TracedPoint *)((int)catastropheStreakCorners + 8), (TracedPoint *)((int)catastropheStreakCorners + 8), (int)catastropheStreakCorners + 52, (int *)((int)catastropheStreakCorners + 56));
    if (!(catastropheStreakCorners->wideBX & 0x60000)) {
        line->tag = 0x3000000;
        line->colour = 0x40ffffff;
        DrawPsxPrimitive((PsxPacket *)line);
    }
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Moves the end of the beam over the targets, one after the other.
 * HOW: It begins at a random point within 1000 units of the first target. For each target the
 *      direction and the speed are worked out so that the point reaches it in half of its time.
 *      In the rest of the time direction and speed go over to those for the next target along
 *      an ease curve. After the last target it keeps going straight on.
 * Entry: the point to move.
 * Exit: 0; the point is moved by one frame. */
/* @implements 0x0046AD2D ff7 SweepCatastropheBeam */
int SweepCatastropheBeam(PsxShortVector *place)
{
    s16 targetX;
    s16 spotZ;
    int ownNextShare;
    int share;

    if (!catastropheSweepStarted) {
        while (!(catastropheTargetMask & 1 << catastropheNextTarget)) {
            catastropheNextTarget++;
        }
        GetActorBonePosition(catastropheNextTarget, battleActorStates[catastropheNextTarget].centerPart, (PointWork *)&targetX);
        place->x = targetX + rand() % 0x7d0 + (-1000);
        place->y = 0;
        place->z = spotZ + rand() % 0x7d0 + (-1000);
        catastropheTargetFrames = 0;
        catastropheSweepStarted++;
    }
    if (!catastropheTargetFrames) {
        catastropheTarget = catastropheNextTarget;
        catastropheNextTarget++;
        if (catastropheTargetMask < 1 << catastropheNextTarget) {
            catastropheNextTarget = -1;
        } else {
            while (!(catastropheTargetMask & 1 << catastropheNextTarget)) {
                catastropheNextTarget++;
            }
        }
        GetActorBonePosition(catastropheTarget, battleActorStates[catastropheTarget].centerPart, (PointWork *)&targetX);
        catastropheSweepX = targetX - place->x;
        catastropheSweepY = 0;
        catastropheSweepZ = spotZ - place->z;
        catastropheSweepSpeed = PsxSquareRoot0(PsxVectorNormal((EffectScratchWork *)&catastropheSweepX, (EffectScratchWork *)&catastropheSweepX)) / catastropheReachFrames;
        catastropheTargetFrames = catastropheFramesPerTarget;
    }
    if (catastropheTargetFrames > catastropheTurnFrames) {
        place->x += catastropheSweepX * catastropheSweepSpeed >> 12;
        place->z += catastropheSweepZ * catastropheSweepSpeed >> 12;
    } else if (catastropheNextTarget != -1) {
        GetActorBonePosition(catastropheNextTarget, battleActorStates[catastropheNextTarget].centerPart, (PointWork *)&targetX);
        catastropheNextSweepX = targetX - place->x;
        catastropheNextSweepY = 0;
        catastropheNextSweepZ = spotZ - place->z;
        catastropheNextSweepSpeed = PsxSquareRoot0(PsxVectorNormal((EffectScratchWork *)&catastropheNextSweepX, (EffectScratchWork *)&catastropheNextSweepX)) / catastropheTurnFrames;
        share = (catastropheTargetFrames << 12) / catastropheTurnFrames;
        share = EaseCatastropheMove(share, 304);
        ownNextShare = 0x1000 - share;
        place->x += (catastropheSweepX * share + catastropheNextSweepX * ownNextShare >> 12) * (catastropheSweepSpeed * share + catastropheNextSweepSpeed * ownNextShare >> 12) >> 12;
        place->z += (catastropheSweepZ * share + catastropheNextSweepZ * ownNextShare >> 12) * (catastropheSweepSpeed * share + catastropheNextSweepSpeed * ownNextShare >> 12) >> 12;
    } else {
        place->x += catastropheSweepX * catastropheSweepSpeed >> 12;
        place->z += catastropheSweepZ * catastropheSweepSpeed >> 12;
        catastropheTargetFrames++;
    }
    catastropheTargetFrames--;
    return 0;
}

/* WHAT IT DOES: Starts four puffs of smoke per frame at the mouth of the gun while Barret
 *      gathers the energy.
 * HOW: The puffs are spread evenly between the present place of the gun and that of the frame
 *      before, so that they make a closed trail. Each one drifts in a random direction along
 *      the ground at 50 to 149 units per frame. The two tests of a constant 0 keep a second,
 *      unused speed and size in the code. The task ends after 35 frames.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; the place of the last puff is remembered. */
/* @implements 0x0046B0E5 ff7 StartCatastropheSmoke */
void StartCatastropheSmoke(void)
{
    int myPuffSize;
    int drift;
    int oneShare;
    MovingEffectTask *puffHeld;
    int index;
    int curSpeed;
    EffectTask *task;
    int angle;

    task = &effectTasks[currentEffectTask];
    if (!(catastropheSmokePlaceReady & 1)) {
        catastropheSmokePlaceReady |= 1;
        catastropheSmokePlace = GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    for (index = 0; index < 4; index++) {
        puffHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCatastropheSmoke)];
        catastropheSmokePlace->corner0X = catastropheMuzzleX;
        catastropheSmokePlace->corner0Y = catastropheMuzzleY;
        catastropheSmokePlace->corner0Z = catastropheMuzzleZ;
        if (task->frame) {
            oneShare = (index << 12) / 4;
            catastropheSmokePlace->corner0X = catastropheLastSmokeX * oneShare + catastropheSmokePlace->corner0X * (0x1000 - oneShare) >> 12;
            catastropheSmokePlace->corner0Y = catastropheLastSmokeY * oneShare + catastropheSmokePlace->corner0Y * (0x1000 - oneShare) >> 12;
            catastropheSmokePlace->corner0Z = catastropheLastSmokeZ * oneShare + catastropheSmokePlace->corner0Z * (0x1000 - oneShare) >> 12;
        }
        puffHeld->x = catastropheSmokePlace->corner0X;
        puffHeld->y = catastropheSmokePlace->corner0Y;
        puffHeld->z = catastropheSmokePlace->corner0Z;
        if (0) {
            drift = 150;
        } else {
            drift = rand() % 100 + 50;
        }
        curSpeed = drift;
        angle = rand() & 0xfff;
        puffHeld->stepX = curSpeed * PsxSin(angle) >> 12;
        puffHeld->stepY = 0;
        puffHeld->stepZ = curSpeed * PsxCos(angle) >> 12;
        if (0) {
            myPuffSize = 0x1000;
        } else {
            myPuffSize = rand() % 0x800 + 0x800;
        }
        puffHeld->valueC = myPuffSize;
    }
    catastropheLastSmokeX = puffHeld->x;
    catastropheLastSmokeY = puffHeld->y;
    catastropheLastSmokeZ = puffHeld->z;
    task->frame++;
    if (task->frame >= 35) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one puff of smoke and moves it on.
 * HOW: Plays the sprite frame by frame, facing the camera. The speed falls to five eighths each
 *      frame, with 10 more upwards.
 * Entry: the task slot of the running effect (currentEffectTask); valueC is the size.
 * Exit: nothing; the task ends after the last frame of the sprite. */
/* @implements 0x0046B37D ff7 DrawCatastropheSmoke */
void DrawCatastropheSmoke(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    catastropheSmokeAnimation = GetSecondOfSet(5, catastropheDrawings);
    catastropheSmokeTexture = GetSpriteOfSet(5, catastropheDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, 0);
    catastropheSmokeFrame = task->frame;
    catastropheSmokePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&catastropheSmokeAnimation, battleOrderingTable + 112, 12, catastropheSmokePacketPointer);
    if (!battlePaused) {
        if (catastropheSmokeAnimation && (++task->frame) >= catastropheSmokeAnimation->kind->frameCount) {
            task->state = 0xffff;
        } else {
            task->x += task->stepX;
            task->y += task->stepY;
            task->z += task->stepZ;
            task->stepX = task->stepX * 0xa00 >> 12;
            task->stepY = (task->stepY * 0xa00 >> 12) - 10;
            task->stepZ = task->stepZ * 0xa00 >> 12;
        }
    }
}

/* WHAT IT DOES: Darkens the screen for a moment after the beam, so that the stage can get its
 *      light back unseen.
 * HOW: The screen gets dark in 4 frames, then the fade of the stage is taken away, and in 5
 *      more frames the screen gets light again.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046B4E1 ff7 DarkenCatastropheScreen */
void DarkenCatastropheScreen(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            FadeScreenToWhite(4);
        }
        if (task->frame == 4) {
            stageFadeLevel = 0;
        }
        if (task->frame == 5) {
            FadeScreenFromWhite(5);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Gives the camera back when all other tasks of the effect are done.
 * HOW: Looks each frame whether it is the only effect task left.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046B563 ff7 WaitForCatastropheEnd */
void WaitForCatastropheEnd(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    task->frame ^= 1;
    if (effectTaskCount <= 1) {
        task->state = 0xffff;
        cinematicEffectActive = 0;
    }
}

/* WHAT IT DOES: Puts the ten hits in the order in which the beam passes the targets.
 * HOW: Goes through the actors 0 to 9 and for each one through the ten entries of the target
 *      list, and notes the actor and the number of the hit.
 * Entry: none; reads effectTargetList.
 * Exit: nothing; catastropheHits is filled. */
/* @implements 0x0046B5AA ff7 ListCatastropheHits */
void ListCatastropheHits(void)
{
    int hitCount;
    int theHit;
    int actor;

    hitCount = 0;
    for (actor = 0; actor < 10; actor++) {
        for (theHit = 0; theHit < 10; theHit++) {
            if (effectTargetList[theHit] == actor) {
                catastropheHits[hitCount].target = actor;
                catastropheHits[hitCount].hitNumber = theHit;
                hitCount++;
            }
        }
    }
}
