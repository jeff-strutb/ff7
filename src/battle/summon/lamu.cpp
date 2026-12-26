#include "game.h"

/* WHAT IT DOES: Loads the drawings of this summon: 18 lightning sprites, stones, smoke and
 *      pictures of rock from the folder SUMMON/LAMU.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0. The sounds of the summon are loaded as well.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00596EC0 ff7 LoadRamuhDrawings */
void LoadRamuhDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !ramuhDrawings) {
        fileCount = 18;
        files = ramuhFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SUMMON/LAMU", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&ramuhDrawings, (void *)drawResources);
        LoadSoundSets(ramuhSounds);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of the summon Ramuh.
 * HOW: Makes a fresh copy of the rock model, whose points are moved later, sets the point the
 *      lightning strikes to the top of the rock, the turn of the scene to 0 and the tip of the
 *      staff to a point 6500 high, loads the drawings when needed and starts the scene.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x00596F61 ff7 StartRamuhSummon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartRamuhSummon(int targetMask, int actor)
{
    memcpy(ramuhRockModel, (const void *)ramuhRockStart, 0x1524);
    ramuhBoltPoint = (PsxShortVector *)ramuhRockTop;
    ramuhSceneTurnZ = 0;
    ramuhSceneTurnY = ramuhSceneTurnZ;
    ramuhSceneTurn = ramuhSceneTurnY;
    ramuhStaffTipZ = 0;
    ramuhStaffTipX = ramuhStaffTipZ;
    ramuhStaffTipY = 0xe69c;
    LoadRamuhDrawings();
    StartRamuhScene(targetMask, actor);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the scene and the camera of Ramuh.
 * HOW: The scene has its middle on the line x = 0, 5000 units from the middle of the targets on
 *      the actor's side, and is turned round when the actor has the larger z. The places of the
 *      targets are saved, for they are shaken later. One of two camera scripts is taken at
 *      random. Bit 8 of the stage's hide flags is set.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing; the tasks run. */
/* @implements 0x00596FDF ff7 StartRamuhScene */
void StartRamuhScene(int targetMask, int actor)
{
    PointWork *targetsCentre;
    int index;

    targetsCentre = (PointWork *)GetScratchpad(0);
    ramuhSceneY = 0;
    ramuhSceneX = ramuhSceneY;
    GetTargetsCentre(ramuhTargetMask = targetMask, targetsCentre);
    if (targetsCentre->z < battleActorStates[actor].z) {
        ramuhSceneZ = targetsCentre->z + 0x1388;
        ramuhSceneTurnY = 0x800;
    } else {
        ramuhSceneZ = targetsCentre->z - 0x1388;
        ramuhSceneTurnY = 0;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&ramuhSceneTurn, (PsxMatrix *)ramuhSceneMatrix);
    for (index = 0; index < 10; index++) {
        if (ramuhTargetMask & 1 << index) {
            *(Block8 *)((char *)ramuhTargetPlaces + index * 8) = *(Block8 *)((char *)battleActorStates + index * 6892 + 358);
        }
    }
    StartEffectTask((int)RunRamuhScene);
    if (rand() & 0x100) {
        StartRamuhCamera((int)ramuhCameraScriptA, (int)ramuhSceneMatrix, actor);
    } else {
        StartRamuhCamera((int)ramuhCameraScriptB, (int)ramuhSceneMatrix, actor);
    }
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera of Ramuh by a script.
 * HOW: The number of the acting actor is kept in the texturePage of the task; the script uses
 *      it where it names no actor.
 * Entry: the script, the matrix the places of the script are seen from, and the acting actor.
 * Exit: nothing. */
/* @implements 0x00597136 ff7 StartRamuhCamera */
void StartRamuhCamera(int scriptArg, int sceneMatrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunRamuhCamera)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the eye of the camera and the point it looks at by the script of Ramuh.
 * HOW: Eye and target each have a record with a command that runs for some frames. When one has
 *      no frames left, words are read from the script; bit 0x40 of a command is for the eye. 0
 *      waits, 1 sets a place, 2 goes there evenly, 3 goes there while the distance to the other
 *      point changes evenly, 4 goes there with a steady pull, 5 goes there along a sine curve
 *      that slows down at the end, 6 hangs the point on an actor and a part of its body, 7 lets
 *      go of it; any other word ends the task. Then both points move on by a frame. The places
 *      are carried through the matrix of the scene; a point that hangs on an actor is only
 *      turned by it and then added to the actor's place. Without a matrix the places are used
 *      as they are.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; cameraEye and cameraTarget are set. */
/* @implements 0x00597176 ff7 RunRamuhCamera */
void RunRamuhCamera(void)
{
    s16 word;
    int notUsed[64];
    PsxShortVector *otherPoint;
    EffectScratchVector *place;
    int side;
    int projectionFlags;
    ScriptedEffectTask *cameraTask;
    EffectScratchWork *thisWide;
    int progress;

    cameraTask = (ScriptedEffectTask *)&effectTasks[currentEffectTask];
    place = (EffectScratchVector *)GetScratchpad(0);
    otherPoint = (PsxShortVector *)((int)place + 8);
    thisWide = (EffectScratchWork *)((int)otherPoint + 8);
    if (!battlePaused) {
        if (!cameraTask->frame) {
            ramuhCameraEyeCommandFrames = 0;
            ramuhCameraTargetCommandFrames = 0;
            ramuhCameraEyeActor = 0xffff;
            ramuhCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!ramuhCameraEyeCommandFrames || !ramuhCameraTargetCommandFrames) {
            word = *cameraTask->script;
            cameraTask->script++;
            if (word & 0x40) {
                ramuhMovingPoint = (RamuhCameraPoint *)ramuhCameraEye;
                ramuhOtherPoint = (RamuhCameraPoint *)ramuhCameraTarget;
            } else {
                ramuhMovingPoint = (RamuhCameraPoint *)ramuhCameraTarget;
                ramuhOtherPoint = (RamuhCameraPoint *)ramuhCameraEye;
            }
            ramuhMovingPoint->command = word & ~0xc0;
            switch ((u32)ramuhMovingPoint->command) {
            case 0:
                ramuhMovingPoint->framesLeft = ReadRamuhCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                ramuhMovingPoint->x = *cameraTask->script;
                cameraTask->script++;
                ramuhMovingPoint->y = *cameraTask->script;
                cameraTask->script++;
                ramuhMovingPoint->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                ramuhMovingPoint->framesLeft = ReadRamuhCameraFrames((int *)((int)cameraTask + 12));
                ramuhMovingPoint->stepX = (*cameraTask->script - ramuhMovingPoint->x) / ramuhMovingPoint->framesLeft;
                cameraTask->script++;
                ramuhMovingPoint->stepY = (*cameraTask->script - ramuhMovingPoint->y) / ramuhMovingPoint->framesLeft;
                cameraTask->script++;
                ramuhMovingPoint->stepZ = (*cameraTask->script - ramuhMovingPoint->z) / ramuhMovingPoint->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                place->x = ramuhOtherPoint->x - ramuhMovingPoint->x;
                place->y = ramuhOtherPoint->y - ramuhMovingPoint->y;
                place->z = ramuhOtherPoint->z - ramuhMovingPoint->z;
                ramuhMovingPoint->progress = PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z);
                *(Block8 *)((char *)ramuhMovingPoint + 24) = *(Block8 *)((char *)ramuhMovingPoint + 16);
                ramuhMovingPoint->framesLeft = ReadRamuhCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script;
                cameraTask->script++;
                place->y = *cameraTask->script;
                cameraTask->script++;
                place->z = *cameraTask->script;
                cameraTask->script++;
                ramuhMovingPoint->stepX = (place->x - ramuhMovingPoint->x) / ramuhMovingPoint->framesLeft;
                ramuhMovingPoint->stepY = (place->y - ramuhMovingPoint->y) / ramuhMovingPoint->framesLeft;
                ramuhMovingPoint->stepZ = (place->z - ramuhMovingPoint->z) / ramuhMovingPoint->framesLeft;
                switch (ramuhOtherPoint->command) {
                case 2:
                    otherPoint->x = ramuhOtherPoint->x + ramuhOtherPoint->stepX * ramuhOtherPoint->framesLeft;
                    otherPoint->y = ramuhOtherPoint->y + ramuhOtherPoint->stepY * ramuhOtherPoint->framesLeft;
                    otherPoint->z = ramuhOtherPoint->z + ramuhOtherPoint->stepZ * ramuhOtherPoint->framesLeft;
                    break;
                default:
                    otherPoint->x = ramuhOtherPoint->x;
                    otherPoint->y = ramuhOtherPoint->y;
                    otherPoint->z = ramuhOtherPoint->z;
                }
                place->x -= otherPoint->x;
                place->y -= otherPoint->y;
                place->z -= otherPoint->z;
                ramuhMovingPoint->progressStep = (PsxSquareRoot0(place->x * place->x + place->y * place->y + place->z * place->z) - ramuhMovingPoint->progress) / ramuhMovingPoint->framesLeft;
                break;
            case 4:
                ramuhMovingPoint->framesLeft = ReadRamuhCameraFrames((int *)((int)cameraTask + 12));
                place->x = *cameraTask->script - ramuhMovingPoint->x;
                cameraTask->script++;
                place->y = *cameraTask->script - ramuhMovingPoint->y;
                cameraTask->script++;
                place->z = *cameraTask->script - ramuhMovingPoint->z;
                cameraTask->script++;
                ramuhMovingPoint->baseX = (place->x - ramuhMovingPoint->stepX * ramuhMovingPoint->framesLeft) * 2 / (ramuhMovingPoint->framesLeft * ramuhMovingPoint->framesLeft);
                ramuhMovingPoint->baseY = (place->y - ramuhMovingPoint->stepY * ramuhMovingPoint->framesLeft) * 2 / (ramuhMovingPoint->framesLeft * ramuhMovingPoint->framesLeft);
                ramuhMovingPoint->baseZ = (place->z - ramuhMovingPoint->stepZ * ramuhMovingPoint->framesLeft) * 2 / (ramuhMovingPoint->framesLeft * ramuhMovingPoint->framesLeft);
                break;
            case 5:
                ramuhMovingPoint->framesLeft = ReadRamuhCameraFrames((int *)((int)cameraTask + 12));
                ramuhMovingPoint->progress = 0;
                ramuhMovingPoint->progressStep = 0x1000 / ramuhMovingPoint->framesLeft;
                ramuhMovingPoint->baseX = ramuhMovingPoint->x;
                ramuhMovingPoint->baseY = ramuhMovingPoint->y;
                ramuhMovingPoint->baseZ = ramuhMovingPoint->z;
                ramuhMovingPoint->stepX = *cameraTask->script - ramuhMovingPoint->x;
                cameraTask->script++;
                ramuhMovingPoint->stepY = *cameraTask->script - ramuhMovingPoint->y;
                cameraTask->script++;
                ramuhMovingPoint->stepZ = *cameraTask->script - ramuhMovingPoint->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(ramuhMovingPoint->actor = *cameraTask->script++)) {
                    ramuhMovingPoint->actor = cameraTask->actorOrPage;
                }
                ramuhMovingPoint->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                ramuhMovingPoint->actor = 0xffff;
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        ramuhMovingPoint = (RamuhCameraPoint *)ramuhCameraEye;
        ramuhOtherPoint = (RamuhCameraPoint *)ramuhCameraTarget;
        for (side = 0; side < 2; side++) {
            switch ((u32)ramuhMovingPoint->command) {
            case 0:
                break;
            case 4:
                ramuhMovingPoint->stepX += ramuhMovingPoint->baseX;
                ramuhMovingPoint->stepY += ramuhMovingPoint->baseY;
                ramuhMovingPoint->stepZ += ramuhMovingPoint->baseZ;
            case 2:
                ramuhMovingPoint->x += ramuhMovingPoint->stepX;
                ramuhMovingPoint->y += ramuhMovingPoint->stepY;
                ramuhMovingPoint->z += ramuhMovingPoint->stepZ;
                break;
            case 3:
                ramuhMovingPoint->baseX += ramuhMovingPoint->stepX;
                ramuhMovingPoint->baseY += ramuhMovingPoint->stepY;
                ramuhMovingPoint->baseZ += ramuhMovingPoint->stepZ;
                ramuhMovingPoint->progress += ramuhMovingPoint->progressStep;
                thisWide->x = ramuhOtherPoint->x - ramuhMovingPoint->baseX;
                thisWide->y = ramuhOtherPoint->y - ramuhMovingPoint->baseY;
                thisWide->z = ramuhOtherPoint->z - ramuhMovingPoint->baseZ;
                PsxVectorNormalS(thisWide, place);
                ramuhMovingPoint->x = ramuhOtherPoint->x - (place->x * ramuhMovingPoint->progress >> 12);
                ramuhMovingPoint->y = ramuhOtherPoint->y - (place->y * ramuhMovingPoint->progress >> 12);
                ramuhMovingPoint->z = ramuhOtherPoint->z - (place->z * ramuhMovingPoint->progress >> 12);
                break;
            case 5:
                ramuhMovingPoint->progress += ramuhMovingPoint->progressStep;
                progress = ramuhMovingPoint->progress;
                progress = PsxSin(PsxSin(progress / 4) / 4);
                ramuhMovingPoint->x = ramuhMovingPoint->baseX + (ramuhMovingPoint->stepX * progress >> 12);
                ramuhMovingPoint->y = ramuhMovingPoint->baseY + (ramuhMovingPoint->stepY * progress >> 12);
                ramuhMovingPoint->z = ramuhMovingPoint->baseZ + (ramuhMovingPoint->stepZ * progress >> 12);
            }
            ramuhMovingPoint->framesLeft--;
            ramuhMovingPoint = (RamuhCameraPoint *)ramuhCameraTarget;
            ramuhOtherPoint = (RamuhCameraPoint *)ramuhCameraEye;
        }
    } else {
        return;
    }
    if (cameraTask->parentMatrix) {
        PsxSetRotMatrix(cameraTask->parentMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
        if (ramuhCameraEyeActor == -1) {
            PsxRotTrans((EffectScratchVector *)&ramuhCameraEyeX, thisWide, &projectionFlags);
            cameraEyeX = thisWide->x;
            cameraEyeY = thisWide->y;
            cameraEyeZ = thisWide->z;
        } else {
            PsxApplyRotMatrix((EffectScratchVector *)&ramuhCameraEyeX, thisWide);
            if (ramuhCameraEyeBone != -1) {
                GetActorBonePosition(ramuhCameraEyeActor, ramuhCameraEyeBone, (PointWork *)place);
            } else {
                place->x = battleActorStates[ramuhCameraEyeActor].x;
                place->y = battleActorStates[ramuhCameraEyeActor].y;
                place->z = battleActorStates[ramuhCameraEyeActor].z;
            }
            cameraEyeX = thisWide->x + place->x;
            cameraEyeY = thisWide->y + place->y;
            cameraEyeZ = thisWide->z + place->z;
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
        }
        if (ramuhCameraTargetActor == -1) {
            PsxRotTrans((EffectScratchVector *)&ramuhCameraTargetX, thisWide, &projectionFlags);
            cameraTargetX = thisWide->x;
            cameraTargetY = thisWide->y;
            cameraTargetZ = thisWide->z;
        } else {
            PsxApplyRotMatrix((EffectScratchVector *)&ramuhCameraTargetX, thisWide);
            if (ramuhCameraTargetBone != -1) {
                GetActorBonePosition(ramuhCameraTargetActor, ramuhCameraTargetBone, (PointWork *)place);
            } else {
                place->x = battleActorStates[ramuhCameraTargetActor].x;
                place->y = battleActorStates[ramuhCameraTargetActor].y;
                place->z = battleActorStates[ramuhCameraTargetActor].z;
            }
            cameraTargetX = thisWide->x + place->x;
            cameraTargetY = thisWide->y + place->y;
            cameraTargetZ = thisWide->z + place->z;
        }
    } else {
        *(int *)&cameraEyeX = ramuhCameraEyeX;
        *(int *)&cameraEyeZ = ramuhCameraEyeZ;
        *(int *)&cameraTargetX = ramuhCameraTargetX;
        *(int *)&cameraTargetZ = ramuhCameraTargetZ;
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A negative word is the number of an entry in a table the effect can fill; the table is
 *      not filled here.
 * Entry: the place of the pointer to the script.
 * Exit: the number of frames; the pointer is one word further. */
/* @implements 0x00598037 ff7 ReadRamuhCameraFrames */
s16 ReadRamuhCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = ramuhScriptFrames[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Runs the summon Ramuh frame by frame: lightning breaks up the ground, a rock
 *      rises with Ramuh on it, and his staff sends lightning over the enemies.
 * HOW: The stage gets half dark in frames 0 to 3. Frame 4 sends a bolt of 15 frames with sparks
 *      every fourth frame, frame 24 starts the storm of bolts and frame 34 the rising rock with a
 *      shake of the camera of 50, then 30 and 10. At frame 103 the screen turns white, and at 104
 *      the white begins to go, with Ramuh shown. From frame 154 on the tip of his staff is
 *      followed. At 184 a burst and a glow start there, at 194 the lightning to the enemies and
 *      the sparks before the camera. At 209 Ramuh is taken away and the targets begin to shake.
 *      At 239 the shake ends, each target gets its hit and its old place, and at 259 the stage is
 *      whole again and the sounds are freed.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00598071 ff7 RunRamuhScene */
void RunRamuhScene(void)
{
    MovingEffectTask *newTask;
    int target;
    EffectScratchVector *point;
    ImpactRecord *message;
    int projectionFlags;
    EffectTask *taskUsed;
    ScratchCorners *resultHere;
    int frames;

    taskUsed = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    point = (EffectScratchVector *)GetScratchpad(0);
    resultHere = (ScratchCorners *)((int)point + 8);
    frames = taskUsed->frame;
    if (frames < 4) {
        if (!frames) {
            FadeStageBrightness(0x800, 4);
            stageColourRed = 0;
            stageColourGreen = 0;
            stageColourBlue = 0;
        }
    } else {
        frames -= 4;
        if (frames < 15) {
            if (!frames) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRamuhStrike)];
                newTask->z = 0;
                newTask->y = 0;
                newTask->x = 0;
                newTask->stepZ = 0;
                newTask->stepY = 0;
                newTask->stepX = 0;
                newTask->frame = 15;
                PlayEffectSound(34, 64, 1);
            }
            if (!(frames % 4)) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRamuhGroundSpark)];
                point->x = ramuhBoltPoint->x + rand() % 100 + (-50);
                point->y = ramuhBoltPoint->y;
                point->z = ramuhBoltPoint->z + rand() % 100 + (-50);
                PsxSetRotMatrix((PsxTurnMatrix *)ramuhSceneMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)ramuhSceneMatrix);
                PsxRotTrans(point, (EffectScratchWork *)resultHere, &projectionFlags);
                newTask->x = resultHere->corner0X;
                newTask->y = resultHere->corner0Z;
                newTask->z = resultHere->corner1X;
            }
        } else {
            frames -= 15;
            if (frames < 5) {
            } else {
                frames -= 5;
                if (frames < 10) {
                    if (!frames) {
                        StartEffectTask((int)RunRamuhStorm);
                        PlayEffectSound(34, 64, 0);
                    }
                } else {
                    frames -= 10;
                    if (frames < 10) {
                        if (!frames) {
                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunRamuhRock)];
                            newTask->state = 0;
                            SetRamuhCameraShake(50);
                        }
                    } else {
                        frames -= 10;
                        if (frames < 45) {
                            if (!frames) {
                                SetRamuhCameraShake(30);
                            }
                        } else {
                            frames -= 45;
                            if (frames < 15) {
                                if (!frames) {
                                    SetRamuhCameraShake(10);
                                }
                                if (frames == 14) {
                                    FadeScreenToWhite(1);
                                }
                            } else {
                                frames -= 15;
                                if (frames < 50) {
                                    if (!frames) {
                                        SetRamuhCameraShake(0);
                                        FadeScreenFromWhite(10);
                                        message = NewEffectMessage(1);
                                        message->x = ramuhSceneX;
                                        message->y = ramuhBoltPoint->y;
                                        message->z = ramuhSceneZ;
                                        message->angle = ramuhSceneTurnY ^ 0x800;
                                        PlayEffectSound(34, 64, 2);
                                    }
                                    if (frames == 10) {
                                        PlayEffectSound(34, 64, 3);
                                    }
                                } else {
                                    frames -= 50;
                                    if (frames < 30) {
                                        if (!frames) {
                                            ramuhBoltPoint = (PsxShortVector *)&ramuhStaffTipX;
                                        }
                                        FindRamuhStaffTip();
                                    } else {
                                        frames -= 30;
                                        if (frames < 10) {
                                            FindRamuhStaffTip();
                                            if (!frames) {
                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRamuhStaffBurst)];
                                                point->x = ramuhStaffTipX;
                                                point->y = ramuhStaffTipY;
                                                point->z = ramuhStaffTipZ;
                                                PsxSetRotMatrix((PsxTurnMatrix *)ramuhSceneMatrix);
                                                PsxSetTransMatrix((PsxMatrixNode *)ramuhSceneMatrix);
                                                PsxRotTrans(point, (EffectScratchWork *)resultHere, &projectionFlags);
                                                newTask->x = resultHere->corner0X;
                                                newTask->y = resultHere->corner0Z;
                                                newTask->z = resultHere->corner1X;
                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunRamuhStaffGlow)];
                                                newTask->x = resultHere->corner0X;
                                                newTask->y = resultHere->corner0Z;
                                                newTask->z = resultHere->corner1X;
                                                PlayEffectSound(34, 64, 4);
                                            }
                                        } else {
                                            frames -= 10;
                                            if (frames < 15) {
                                                if (!frames) {
                                                    StartEffectTask((int)StartRamuhJudgmentBolts);
                                                    StartEffectTask((int)StartRamuhScreenSparks);
                                                }
                                            } else {
                                                frames -= 15;
                                                if (frames < 30) {
                                                    if (!frames) {
                                                        message = NewEffectMessage(2);
                                                        SetRamuhTargetShake(50);
                                                    }
                                                } else {
                                                    frames -= 30;
                                                    if (frames < 20) {
                                                        if (!frames) {
                                                            SetRamuhTargetShake(0);
                                                            for (target = 0; target < 10; target++) {
                                                                if (ramuhTargetMask & 1 << target) {
                                                                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRamuhTargetShock)];
                                                                    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)newTask + 4));
                                                                    ShowTargetHit(target);
                                                                    *(Block8 *)((char *)battleActorStates + target * 6892 + 358) = *(Block8 *)((char *)ramuhTargetPlaces + target * 8);
                                                                }
                                                            }
                                                        }
                                                    } else {
                                                        FadeStageBrightness(0, 4);
                                                        stageHideFlags = 0;
                                                        taskUsed->state = 0xffff;
                                                        UnloadSoundEffect(314, 15);
                                                        UnloadSoundEffect(315, 15);
                                                        UnloadSoundEffect(316, 15);
                                                        UnloadSoundEffect(317, 15);
                                                        UnloadSoundEffect(318, 15);
                                                        UnloadSoundEffect(319, 15);
                                                        UnloadSoundEffect(320, 15);
                                                        UnloadSoundEffect(321, 15);
                                                        UnloadSoundEffect(322, 15);
                                                        UnloadSoundEffect(323, 15);
                                                        UnloadSoundEffect(324, 15);
                                                        UnloadSoundEffect(325, 15);
                                                        UnloadSoundEffect(326, 15);
                                                        UnloadSoundEffect(327, 15);
                                                        UnloadSoundEffect(328, 15);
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
    taskUsed->frame++;
}

/* WHAT IT DOES: Sets how strongly the camera shakes, or ends the shake.
 * HOW: The task of the shake is started with the first call and its strength is written
 *      straight into its state. 0 ends the task. The address of the state is not forgotten
 *      then, unlike in the shake of the targets.
 * Entry: the strength, 0 for the end.
 * Exit: nothing. */
/* @implements 0x00598763 ff7 SetRamuhCameraShake */
void SetRamuhCameraShake(int strength)
{
    if (strength) {
        if (!ramuhCameraShakeState) {
            ramuhCameraShakeState = (s16 *)(StartEffectTask((int)ShakeRamuhCamera) * 32 + (int)&effectTasks[0].state);
        }
        *ramuhCameraShakeState = strength;
    } else if (ramuhCameraShakeState) {
        *ramuhCameraShakeState = 0xffff;
    }
}

/* WHAT IT DOES: Shakes the camera sideways while the rock rises.
 * HOW: Eye and target are moved along x by the strength in the state of the task, to one side
 *      in odd frames and to the other in even ones.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x005987B6 ff7 ShakeRamuhCamera */
void ShakeRamuhCamera(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (task->frame & 1) {
        cameraEyeX += task->state;
        cameraTargetX += task->state;
    } else {
        cameraEyeX -= task->state;
        cameraTargetX -= task->state;
    }
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a spark where a bolt strikes the rock.
 * HOW: A picture that faces the camera at four times its size. Its height is that of the point
 *      the lightning strikes. The picture moves on 32 columns in the texture each frame; the
 *      task ends after 8.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0059884C ff7 DrawRamuhGroundSpark */
void DrawRamuhGroundSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    ramuhGroundSparkTexture = GetBattleTexture(3, battleResources);
    task->y = ramuhBoltPoint->y;
    ramuhGroundSparkColumn = task->frame * 32;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, -128);
    battlePacketPointer = DrawEffectSprite((SpriteRectRequest *)ramuhGroundSparkRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 8) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a bolt that strikes the rock from the sky.
 * HOW: The bolt stands at the point of the strike with the turn of the task. The matrix is
 *      squared up from its second column, so that the flat pictures keep their long axis and
 *      still face the viewer. The four frames of the bolt run backwards. The task counts its
 *      frames down and ends at 0.
 * Entry: the task slot of the running effect (currentEffectTask); frame holds the frames that
 *        are left, the step fields the turn.
 * Exit: nothing. */
/* @implements 0x00598907 ff7 DrawRamuhStrike */
void DrawRamuhStrike(void)
{
    PsxTurnMatrix *matrix;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 12), (PsxMatrix *)matrix);
    matrix->transX = ramuhBoltPoint->x;
    matrix->transY = ramuhBoltPoint->y;
    matrix->transZ = ramuhBoltPoint->z;
    PsxCompMatrix((PsxMatrix *)ramuhSceneMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)ramuhStrikeScale);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    UpdateGteMatrices();
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(0, ramuhDrawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(1, ramuhDrawings));
    ramuhStrikeFrame = 3 - (task->frame & 3);
    battlePacketPointer = (PsxTexturedPacket *)DrawRamuhBoltFrame((RamuhBoltRequest *)ramuhStrikeRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    if (!battlePaused) {
        task->frame--;
        if (!task->frame) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one frame of a bolt of Ramuh as flat textured pieces in its own plane.
 * HOW: Goes over the frames before it, each of which is a head of 4 bytes and pieces of 20
 *      bytes. A piece is made 8 times larger than its pixels and lies in the plane z = 0 of the
 *      present matrix, so that it can be turned freely. Flag 1 turns the picture round
 *      sideways, flag 2 upside down, and with flag 0x200 the size in the texture differs from
 *      the size on the screen. Pieces behind the camera are left out. The depth is worked out
 *      but not used, and all pieces are built in the same packet. The depth table, the shift
 *      and the packet that come in are not used.
 * Entry: the request, a depth table, a shift and a packet; the matrix is set already.
 * Exit: the packet. */
/* @implements 0x00598A7A ff7 DrawRamuhBoltFrame */
PsxTexturedQuad *DrawRamuhBoltFrame(RamuhBoltRequest *request, int depthTable, int depthShift, int packetIn)
{
    int ownUnused;
    PsxTexturedQuad *packet;
    DrawingList *theDepth;
    int pieceCount;
    int i;
    QuadCorners *corners;
    RamuhBoltPiece *piece;
    s16 pieceHeight;
    s16 width;
    int flags;
    int interpolation;

    corners = (QuadCorners *)GetScratchpad(192);
    packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
    piece = (RamuhBoltPiece *)(request->frames + 8);
    for (i = 0; i < request->frame; i++) {
        piece = (RamuhBoltPiece *)(piece->pieceCount * 10 * 2 + (int)piece + 4);
    }
    pieceCount = piece->pieceCount;
    *(int *)&piece += 4;
    for (i = 0; i < pieceCount; i++) {
        width = piece->width & 0xff;
        pieceHeight = piece->height & 0xff;
        corners->corner2X = piece->x * 8;
        corners->corner0X = corners->corner2X;
        corners->corner3X = (piece->x + width) * 8;
        corners->corner1X = corners->corner3X;
        corners->corner1Y = piece->y * 8;
        corners->corner0Y = corners->corner1Y;
        corners->corner3Y = (piece->y + pieceHeight) * 8;
        corners->corner2Y = corners->corner3Y;
        corners->corner3Z = 0;
        corners->corner2Z = 0;
        corners->corner1Z = 0;
        corners->corner0Z = 0;
        theDepth = PsxRotAverage4(corners, (SmokeEffectTask *)((int)corners + 8), (TrailEdge *)((int)corners + 16), (SmokeEffectTask *)((int)corners + 24), (int)&interpolation, &flags);
        if (!(flags & 0x60000)) {
            packet->tag = 0x9000000;
            packet->colour = request->colour;
            packet->palette = piece->palette;
            packet->texturePage = piece->texturePage;
            flags = piece->flags;
            if (flags & 0x200) {
                width = piece->width >> 8 & 0xff;
                pieceHeight = piece->height >> 8 & 0xff;
            }
            if (flags & 1) {
                packet->u2 = piece->u + width + (-1);
                packet->u0 = packet->u2;
                packet->u3 = piece->u;
                packet->u1 = packet->u3;
            } else {
                packet->u2 = piece->u;
                packet->u0 = packet->u2;
                packet->u3 = piece->u + width;
                packet->u1 = packet->u3;
            }
            if (flags & 2) {
                packet->v1 = piece->v + pieceHeight + (-1);
                packet->v0 = packet->v1;
                packet->v3 = piece->v;
                packet->v2 = packet->v3;
            } else {
                packet->v1 = piece->v;
                packet->v0 = packet->v1;
                packet->v3 = piece->v + pieceHeight;
                packet->v2 = packet->v3;
            }
            DrawPsxPrimitive((PsxPacket *)packet);
        }
        piece++;
    }
    return packet;
}

/* WHAT IT DOES: Lets bolts strike the rock for 157 frames while it rises.
 * HOW: Each frame starts a bolt of 3 frames that is tilted at random by up to 45 degrees about
 *      x and z; the test of the frame number by 1 is always true. Every fourth frame a spark is
 *      started within 50 units of the point of the strike.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00598D99 ff7 RunRamuhStorm */
void RunRamuhStorm(void)
{
    MovingEffectTask *newTask;
    EffectScratchVector *point;
    int projectionFlags;
    EffectTask *oneTask;
    ScratchCorners *result;

    oneTask = &effectTasks[currentEffectTask];
    point = (EffectScratchVector *)GetScratchpad(0);
    result = (ScratchCorners *)((int)point + 8);
    if (battlePaused) {
    } else {
        if (!(oneTask->frame % 1)) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRamuhStrike)];
            newTask->z = 0;
            newTask->y = 0;
            newTask->x = 0;
            newTask->stepX = (rand() & 0x3ff) - 512;
            newTask->stepY = 0;
            newTask->stepZ = (rand() & 0x3ff) - 512;
            newTask->frame = 3;
        }
        if (!(oneTask->frame % 4)) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRamuhGroundSpark)];
            point->x = ramuhBoltPoint->x + rand() % 100 + (-50);
            point->y = ramuhBoltPoint->y;
            point->z = ramuhBoltPoint->z + rand() % 100 + (-50);
            PsxSetRotMatrix((PsxTurnMatrix *)ramuhSceneMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)ramuhSceneMatrix);
            PsxRotTrans(point, (EffectScratchWork *)result, &projectionFlags);
            newTask->x = result->corner0X;
            newTask->y = result->corner0Z;
            newTask->z = result->corner1X;
        }
        oneTask->frame++;
        if (oneTask->frame >= 157) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Raises the rock Ramuh stands on, and throws stones and dust while it does.
 * HOW: The rock has 136 points and four shapes, each higher than the last. A list gives in turn
 *      the frames to reach a shape and the frames to rest in it: 15 and 5, none for the second
 *      shape, 15 and 5, then 15 and 119. In odd states the points move by an even step per
 *      frame. While the state is below 8, each frame starts three stones at random points of
 *      the rock, which fly up and outwards, and three clouds of dust on a circle of 2500 units
 *      round it. After the last rest the task ends.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00598F74 ff7 RunRamuhRock */
void RunRamuhRock(void)
{
    int ownUnused;
    DebrisEffectTask *newTask;
    EffectScratchWork *matrix;
    EffectScratchVector *thisCirclePoint;
    PsxShortVector *rockPoint;
    int i;
    int projectionFlags;
    EffectTask *taskUsed;
    ScratchCorners *resultHere;
    int unused;
    int amount;

    taskUsed = &effectTasks[currentEffectTask];
    matrix = (EffectScratchWork *)GetScratchpad(0);
    thisCirclePoint = (EffectScratchVector *)((int)matrix + 30);
    resultHere = (ScratchCorners *)((int)thisCirclePoint + 8);
    PsxCompMatrix((PsxMatrix *)ramuhSceneMatrix, ramuhRockMatrix, (PsxMatrixNode *)matrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(14, ramuhDrawings));
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(15, ramuhDrawings));
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(16, ramuhDrawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(17, ramuhDrawings));
    battlePacketPointer = (PsxTexturedPacket *)DrawRamuhRock((RamuhRockRequest *)ramuhRockRequestData, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    if (!battlePaused) {
        while (!taskUsed->frame) {
            if (taskUsed->state == 8) {
                taskUsed->state = 0xffff;
                return;
            }
            taskUsed->frame = ramuhRockFrames[taskUsed->state];
            if (taskUsed->frame && !(taskUsed->state & 1)) {
                PrepareRamuhRockSteps((RamuhRockPoint *)ramuhRockPoints, (RamuhRockGoal *)ramuhRockShapes[taskUsed->state >> 1], (RamuhRockStep *)ramuhRockSteps, ramuhRockFrames[taskUsed->state]);
            }
            taskUsed->state++;
        }
        if ((taskUsed->state & 1) == 1) {
            MoveRamuhRockPoints((RamuhRockPoint *)ramuhRockPoints, (RamuhRockStep *)ramuhRockSteps);
        }
        taskUsed->frame--;
        if (taskUsed->state < 8) {
            for (i = 0; i < 3; i++) {
                rockPoint = (PsxShortVector *)((int)ramuhRockPoints + rand() % 136 * 8);
                newTask = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawRamuhStone)];
                newTask->x = rockPoint->x;
                newTask->y = rockPoint->y;
                newTask->z = rockPoint->z;
                amount = rand() % 256;
                newTask->stepX = rockPoint->x * amount >> 12;
                newTask->stepY = -(rand() % 100 + 200);
                newTask->stepZ = rockPoint->z * amount >> 12;
                newTask->turnStepX = (rand() & 0xf) - 8;
                newTask->turnStepY = (rand() & 0xf) - 8;
                newTask->turnStepZ = (rand() & 0xf) - 8;
                newTask->size = rand() % 0x1000 + 0x1000;
            }
            PsxSetRotMatrix((PsxTurnMatrix *)ramuhSceneMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)ramuhSceneMatrix);
            for (i = 0; i < 3; i++) {
                newTask = (DebrisEffectTask *)&effectTasks[StartEffectTask((int)DrawRamuhDust)];
                amount = rand() & 0xfff;
                thisCirclePoint->x = PsxSin(amount) * 0x9c4 >> 12;
                thisCirclePoint->y = 0;
                thisCirclePoint->z = PsxCos(amount) * 0x9c4 >> 12;
                PsxRotTrans(thisCirclePoint, (EffectScratchWork *)resultHere, &projectionFlags);
                newTask->x = resultHere->corner0X;
                newTask->y = resultHere->corner0Z;
                newTask->z = resultHere->corner1X;
                newTask->size = rand() % 0x3000 + 0x1000;
            }
        }
    }
}

/* WHAT IT DOES: Draws the faces of the rock that rises below Ramuh.
 * HOW: The model holds the points, then four lists of faces: textured triangles, textured
 *      quads, shaded triangles and shaded quads, of 16, 20, 20 and 24 bytes each. The corners
 *      of the next face are read before the present one is drawn. A texture page stands before
 *      the first list and is joined with the one of the request. With flag 0x20 no test is made
 *      which side of a face is seen, with flag 8 the faces are blended, with flag 0x80 textured
 *      faces take their grey from the model, and a fade level takes the colours to the far
 *      colour. Without flag 0x80 the quads take the fade level as their grey, and the triangles
 *      use a grey that is not set yet. The depth is read but not used, and all faces are built
 *      in the same packet. The last three values that come in are not used.
 * Entry: the request, a depth table, a shift and a packet.
 * Exit: the packet. */
/* @implements 0x005993A1 ff7 DrawRamuhRock */
PsxShadedQuad *DrawRamuhRock(RamuhRockRequest *request, int depthTable, int depthShift, int packetIn)
{
    int theDepth;
    PsxTexturedPacket *texturedQuad;
    int notUsed;
    PsxTexturedPacket *texturedTriangle;
    int i;
    RamuhRockFace *faceWords;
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
    faceWords = (RamuhRockFace *)(modelBaseWord + *request->model);
    texturedTriangle = (PsxTexturedPacket *)GetPrimitiveBuffer();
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
                texturedTriangle->uv0 = faceWords->colourA;
                texturedTriangle->uv1 = faceWords->colourB;
                texturedTriangle->uv2 = *(s16 *)((char *)faceWords + 14);
                texturedTriangle->texturePage = thePageBits;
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
                texturedQuad->uv0 = faceWords->colourA;
                texturedQuad->uv1 = faceWords->colourB;
                texturedQuad->uv2 = *(s16 *)((char *)faceWords + 14);
                texturedQuad->uv3 = faceWords->colourC;
                texturedQuad->texturePage = thePageBits;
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

/* WHAT IT DOES: Draws a stone that flies off the rising rock and moves it on.
 * HOW: It is solid for 8 frames and fades with a second, blended drawing for 4 more. It turns
 *      about three axes and keeps its speed.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00599BAD ff7 DrawRamuhStone */
void DrawRamuhStone(void)
{
    PsxTurnMatrix *matrix;
    EffectScratchVector *turn;
    DebrisEffectTask *stone;
    ScaleWork *scale;
    int frames_used;

    stone = (DebrisEffectTask *)&effectTasks[currentEffectTask];
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    turn = (EffectScratchVector *)((int)matrix + 30);
    scale = (ScaleWork *)((int)turn + 8);
    frames_used = stone->frame;
    if (frames_used < 8) {
        ramuhStoneFlags = 128;
        ramuhStoneFade = 0;
        ramuhStoneModel = GetDrawingOfSet(2, ramuhDrawings);
    } else {
        frames_used -= 8;
        if (frames_used < 4) {
            ramuhStoneFlags = 136;
            ramuhStoneFade = (frames_used << 12) / 4;
            ramuhStoneModel = GetDrawingOfSet(3, ramuhDrawings);
        } else {
            stone->state = 0xffff;
            return;
        }
    }
    turn->x = stone->turnX * 16;
    turn->y = stone->turnY * 16;
    turn->z = stone->turnZ * 16;
    PsxRotMatrixYXZ(turn, (PsxMatrix *)matrix);
    scale->scaleZ = stone->size;
    scale->scaleY = scale->scaleZ;
    scale->scaleX = scale->scaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, scale);
    matrix->transX = stone->x;
    matrix->transY = stone->y;
    matrix->transZ = stone->z;
    PsxCompMatrix((PsxMatrix *)ramuhSceneMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&ramuhStoneModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        stone->frame++;
        stone->x += stone->stepX;
        stone->y += stone->stepY;
        stone->z += stone->stepZ;
        stone->turnX += stone->turnStepX;
        stone->turnY += stone->turnStepY;
        stone->turnZ += stone->turnStepZ;
    }
}

/* WHAT IT DOES: Draws a cloud of dust at the foot of the rising rock.
 * HOW: Plays the sprite frame by frame, facing the camera, moved 1000 units along the line to
 *      it, and ends after its last frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00599E13 ff7 DrawRamuhDust */
void DrawRamuhDust(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    ramuhDustAnimation = GetSecondOfSet(5, ramuhDrawings);
    ramuhDustTexture = GetSpriteOfSet(5, ramuhDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->target, -1000);
    ramuhDustFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ramuhDustAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && ramuhDustAnimation) {
        task->frame++;
        if (task->frame >= ramuhDustAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Works out how far each point of the rock moves per frame to reach its next
 *      shape.
 * HOW: Takes the way from the present place to the goal for each of the 136 points and divides
 *      it by the frames.
 * Entry: the points now, the points of the goal, the steps to fill and the number of frames.
 * Exit: nothing; the steps are set. */
/* @implements 0x00599EEA ff7 PrepareRamuhRockSteps */
void PrepareRamuhRockSteps(RamuhRockPoint *points, RamuhRockGoal *goals, RamuhRockStep *steps, int frames)
{
    int index;

    for (index = 0; index < 136; index++) {
        steps->x = (goals->x - points->x) / frames;
        steps->y = (goals->y - points->y) / frames;
        steps->z = (goals->z - points->z) / frames;
        points++;
        goals++;
        steps++;
    }
}

/* WHAT IT DOES: Moves the 136 points of the rock on by one frame.
 * HOW: Adds to each point its step.
 * Entry: the points and the steps.
 * Exit: nothing; the points are changed. */
/* @implements 0x00599F78 ff7 MoveRamuhRockPoints */
void MoveRamuhRockPoints(RamuhRockPoint *points, RamuhRockStep *steps)
{
    int index;

    for (index = 0; index < 136; index++) {
        points->x += steps->x;
        points->y += steps->y;
        points->z += steps->z;
        points++;
        steps++;
    }
}

/* WHAT IT DOES: Draws the burst of lightning at the tip of Ramuh's staff.
 * HOW: It faces the camera, grows evenly from nothing to 0.4 of its size in 5 frames and ends.
 *      It is drawn in front of everything.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00599FEB ff7 DrawRamuhStaffBurst */
void DrawRamuhStaffBurst(void)
{
    EffectTask *task;
    int frames;
    int size;

    task = &effectTasks[currentEffectTask];
    frames = task->frame;
    if (frames < 5) {
        size = frames * 0x800 / 5;
    } else {
        task->state = 0xffff;
        return;
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), size, 0);
    UpdateGteMatrices();
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(11, ramuhDrawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(12, ramuhDrawings));
    ramuhBurstFrame = task->frame % ramuhBurstFrameCount;
    battlePacketPointer = (PsxTexturedPacket *)DrawRamuhBurstFrame((RamuhBurstRequest *)ramuhBurstRequestData, battleOrderingTable + 0x4084, 0, (int)battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one frame of the burst at Ramuh's staff as flat textured pieces in its
 *      own plane.
 * HOW: Goes over the frames before it, each of which is a head of 4 bytes and pieces of 20
 *      bytes. A piece is made 32 times larger than its pixels and lies in the plane z = 0 of
 *      the present matrix, so that it can be turned freely. Flag 1 turns the picture round
 *      sideways, flag 2 upside down, and with flag 0x200 the size in the texture differs from
 *      the size on the screen. Pieces behind the camera are left out. The depth is worked out
 *      but not used, and all pieces are built in the same packet. The depth table, the shift
 *      and the packet that come in are not used.
 * Entry: the request, a depth table, a shift and a packet; the matrix is set already.
 * Exit: the packet. */
/* @implements 0x0059A0E9 ff7 DrawRamuhBurstFrame */
PsxTexturedQuad *DrawRamuhBurstFrame(RamuhBurstRequest *request, int depthTable, int depthShift, int packetIn)
{
    int ownUnused;
    PsxTexturedQuad *packet;
    DrawingList *theDepth;
    int pieceCount;
    int i;
    QuadCorners *corners;
    RamuhBurstPiece *piece;
    s16 pieceHeight;
    s16 width;
    int flags;
    int interpolation;

    corners = (QuadCorners *)GetScratchpad(192);
    packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
    piece = (RamuhBurstPiece *)(request->frames + 8);
    for (i = 0; i < request->frame; i++) {
        piece = (RamuhBurstPiece *)(piece->pieceCount * 10 * 2 + (int)piece + 4);
    }
    pieceCount = piece->pieceCount;
    *(int *)&piece += 4;
    for (i = 0; i < pieceCount; i++) {
        width = piece->width & 0xff;
        pieceHeight = piece->height & 0xff;
        corners->corner2X = piece->x * 32;
        corners->corner0X = corners->corner2X;
        corners->corner3X = (piece->x + width) * 32;
        corners->corner1X = corners->corner3X;
        corners->corner1Y = piece->y * 32;
        corners->corner0Y = corners->corner1Y;
        corners->corner3Y = (piece->y + pieceHeight) * 32;
        corners->corner2Y = corners->corner3Y;
        corners->corner3Z = 0;
        corners->corner2Z = 0;
        corners->corner1Z = 0;
        corners->corner0Z = 0;
        theDepth = PsxRotAverage4(corners, (SmokeEffectTask *)((int)corners + 8), (TrailEdge *)((int)corners + 16), (SmokeEffectTask *)((int)corners + 24), (int)&interpolation, &flags);
        if (!(flags & 0x60000)) {
            packet->tag = 0x9000000;
            packet->colour = request->colour;
            packet->palette = piece->palette;
            packet->texturePage = piece->texturePage;
            flags = piece->flags;
            if (flags & 0x200) {
                width = piece->width >> 8 & 0xff;
                pieceHeight = piece->height >> 8 & 0xff;
            }
            if (flags & 1) {
                packet->u2 = piece->u + width + (-1);
                packet->u0 = packet->u2;
                packet->u3 = piece->u;
                packet->u1 = packet->u3;
            } else {
                packet->u2 = piece->u;
                packet->u0 = packet->u2;
                packet->u3 = piece->u + width;
                packet->u1 = packet->u3;
            }
            if (flags & 2) {
                packet->v1 = piece->v + pieceHeight + (-1);
                packet->v0 = packet->v1;
                packet->v3 = piece->v;
                packet->v2 = packet->v3;
            } else {
                packet->v1 = piece->v;
                packet->v0 = packet->v1;
                packet->v3 = piece->v + pieceHeight;
                packet->v2 = packet->v3;
            }
            DrawPsxPrimitive((PsxPacket *)packet);
        }
        piece++;
    }
    return packet;
}

/* WHAT IT DOES: Lets a round glow grow at the tip of Ramuh's staff and fade away.
 * HOW: It grows to nearly its full size in 10 frames, then stays at twice its size and fades to
 *      black in 5. Its colour is red and green, no blue.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0059A408 ff7 RunRamuhStaffGlow */
void RunRamuhStaffGlow(void)
{
    int glowColour;
    EffectTask *task;
    int frames;
    int size;

    task = &effectTasks[currentEffectTask];
    frames = task->frame;
    if (frames < 10) {
        size = frames * 0x800 / 5;
        glowColour = 0x3200ffff;
    } else {
        frames -= 10;
        if (frames < 5) {
            glowColour = frames * -255 / 5 + 255;
            glowColour = glowColour * 256 | 0x32000000 | glowColour;
            size = 0x2000;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), size, 0);
    UpdateGteMatrices();
    DrawRamuhStaffGlow(glowColour);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the round glow as a fan of 16 triangles.
 * HOW: The colour stands in the middle and goes to black at the edge, 1600 units away. The
 *      middle and the edge points are taken through the matrix that is set already.
 * Entry: the colour of the middle with the kind of the packet.
 * Exit: nothing; battlePacketPointer is set to the packet. */
/* @implements 0x0059A4E0 ff7 DrawRamuhStaffGlow */
void DrawRamuhStaffGlow(int colour)
{
    int oneDepth;
    int indexNow;
    EffectScratchVector *point;
    PsxShadedQuad *triangle;
    int projectionFlags;
    int angle;
    int *edge;
    int *curMiddlePoint;
    int interpolation;

    point = (EffectScratchVector *)GetScratchpad(0);
    curMiddlePoint = (int *)((int)point + 8);
    edge = (int *)((int)curMiddlePoint + 4);
    angle = 0;
    point->x = 0;
    point->y = 0;
    point->z = 0;
    oneDepth = PsxRotTransPersKeepDepth(point, (ScratchCorners *)curMiddlePoint, (EffectScratchWork *)&interpolation, &projectionFlags) >> 2;
    point->y = 0x640;
    PsxRotTransPersKeepDepth(point, (ScratchCorners *)edge, (EffectScratchWork *)&interpolation, &projectionFlags);
    triangle = GetPrimitiveBuffer();
    for (indexNow = 0; indexNow < 16; indexNow++) {
        angle += 256;
        triangle->tag = 0x6000000;
        triangle->colour0 = colour;
        triangle->colour2 = 0;
        triangle->colour1 = 0;
        triangle->point0 = *curMiddlePoint;
        triangle->point1 = *edge;
        point->x = PsxSin(angle) * 0x640 >> 12;
        point->y = PsxCos(angle) * 0x640 >> 12;
        PsxRotTransPersKeepDepth(point, (ScratchCorners *)edge, (EffectScratchWork *)&interpolation, &projectionFlags);
        triangle->point2 = *edge;
        SetPrimitiveDepth(PsxGetLastDepth(), PsxGetLastInverseW());
        DrawPsxPrimitive((PsxPacket *)triangle);
    }
    battlePacketPointer = (PsxTexturedPacket *)triangle;
}

/* WHAT IT DOES: Starts the eight bolts that go out from Ramuh's staff over the enemies.
 * HOW: They are spread round the staff in even steps with a random part of up to 256, and lean
 *      by 98 to 135 degrees from the upright. The task ends at once.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0059A662 ff7 StartRamuhJudgmentBolts */
void StartRamuhJudgmentBolts(void)
{
    MovingEffectTask *newTask;
    int index;
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    if (battlePaused) {
    } else {
        for (index = 0; index < 8; index++) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRamuhJudgmentBolt)];
            newTask->z = 0;
            newTask->y = 0;
            newTask->x = 0;
            newTask->stepX = rand() % 432 - 0x600;
            newTask->stepY = (index << 12) / 8 + rand() % 256;
            newTask->stepZ = 0;
        }
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Draws one of the eight bolts from the staff, with a spark at its end, and turns
 *      it round.
 * HOW: It grows to seven times its size in 2 frames, stays for 38 and fades to black in 5. Its
 *      pictures change every frame among two sets of four. The end of the bolt, 1984 units
 *      along it, is carried to the camera, where a picture that faces the viewer is drawn. The
 *      bolt goes round the staff by 80 of 4096 units per frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0059A740 ff7 DrawRamuhJudgmentBolt */
void DrawRamuhJudgmentBolt(void)
{
    PsxTurnMatrix *matrix;
    EffectScratchVector *endPoint;
    int projectionFlags;
    EffectTask *taskUsed;
    ScaleWork *curScale;
    int frames;

    taskUsed = &effectTasks[currentEffectTask];
    ramuhBoltEndTexture = GetBattleTexture(3, battleResources);
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    curScale = (ScaleWork *)((int)matrix + 30);
    endPoint = (EffectScratchVector *)((int)curScale + 16);
    frames = taskUsed->frame;
    if (frames < 2) {
        curScale->scaleZ = frames * 0x7000 / 2;
        curScale->scaleY = curScale->scaleZ;
        curScale->scaleX = curScale->scaleY;
        ramuhJudgmentBlue = 128;
        ramuhJudgmentGreen = ramuhJudgmentBlue;
        ramuhJudgmentRed = ramuhJudgmentGreen;
    } else {
        frames -= 2;
        if (frames < 38) {
            curScale->scaleZ = 0x7000;
            curScale->scaleY = 0x7000;
            curScale->scaleX = 0x7000;
            ramuhJudgmentBlue = 128;
            ramuhJudgmentGreen = ramuhJudgmentBlue;
            ramuhJudgmentRed = ramuhJudgmentGreen;
        } else {
            frames -= 38;
            if (frames < 5) {
                curScale->scaleZ = 0x7000;
                curScale->scaleY = 0x7000;
                curScale->scaleX = 0x7000;
                ramuhJudgmentBlue = frames * -128 / 5 + 128;
                ramuhJudgmentGreen = ramuhJudgmentBlue;
                ramuhJudgmentRed = ramuhJudgmentGreen;
            } else {
                taskUsed->state = 0xffff;
                return;
            }
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)taskUsed + 12), (PsxMatrix *)matrix);
    matrix->transX = ramuhBoltPoint->x;
    matrix->transY = ramuhBoltPoint->y;
    matrix->transZ = ramuhBoltPoint->z;
    PsxCompMatrix((PsxMatrix *)ramuhSceneMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, curScale);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    UpdateGteMatrices();
    ramuhJudgmentFrame = taskUsed->frame & 7;
    if (ramuhJudgmentFrame < 4) {
        ramuhJudgmentFrames = (int)ramuhBoltFramesA;
        SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(6, ramuhDrawings));
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(7, ramuhDrawings));
    } else {
        ramuhJudgmentFrames = (int)ramuhBoltFramesB;
        ramuhJudgmentFrame -= 4;
        SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(8, ramuhDrawings));
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(9, ramuhDrawings));
    }
    battlePacketPointer = (PsxTexturedPacket *)DrawRamuhBoltFrame((RamuhBoltRequest *)&ramuhJudgmentFrames, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    endPoint->x = 0;
    endPoint->y = 0xf840;
    endPoint->z = 0;
    PsxRotTrans(endPoint, (EffectScratchWork *)ramuhBoltEndPlace, &projectionFlags);
    PsxSetRotMatrix((PsxTurnMatrix *)ramuhBoltEndMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ramuhBoltEndMatrix);
    battlePacketPointer = DrawEffectSprite((SpriteRectRequest *)ramuhBoltEndRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        taskUsed->stepY += 80;
        taskUsed->frame++;
    }
}

/* WHAT IT DOES: Draws the crackling lightning on a target when it is hit.
 * HOW: The sprite faces the camera at four times its size and starts again after its last
 *      frame. It fades to black in 20 frames; a first part of the timing has a length of 0.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0059AAC4 ff7 DrawRamuhTargetShock */
void DrawRamuhTargetShock(void)
{
    EffectTask *task;
    int frames;

    task = &effectTasks[currentEffectTask];
    ramuhShockAnimation = GetSecondOfSet(10, ramuhDrawings);
    ramuhShockTexture = GetSpriteOfSet(10, ramuhDrawings);
    frames = task->frame;
    if (frames < 0) {
        ramuhShockBlue = 128;
        ramuhShockGreen = ramuhShockBlue;
        ramuhShockRed = ramuhShockGreen;
    } else {
        frames = frames;
        if (frames < 20) {
            ramuhShockBlue = frames * -128 / 20 + 128;
            ramuhShockGreen = ramuhShockBlue;
            ramuhShockRed = ramuhShockGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, -500);
    if (ramuhShockAnimation) {
        ramuhShockFrame = task->frame % ramuhShockAnimation->kind->frameCount;
    } else {
        ramuhShockFrame = 0;
    }
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ramuhShockAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Starts two sparks per frame before the camera for 45 frames.
 * HOW: Each gets a random place on the picture at the depth 0x1000 and a random size of 0x400
 *      to 0xFFF.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0059AC0D ff7 StartRamuhScreenSparks */
void StartRamuhScreenSparks(void)
{
    EffectTask *newTask;
    int index;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (index = 0; index < 2; index++) {
            newTask = &effectTasks[StartEffectTask((int)DrawRamuhScreenSpark)];
            newTask->x = rand() % 0xa00 - 0x500;
            newTask->y = rand() % 0x780 - 960;
            newTask->z = 0x1000;
            newTask->target = rand() % 0xc00 + 0x400;
        }
        task->frame++;
        if (task->frame >= 45) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark before the camera.
 * HOW: The matrix is written straight for the camera, so the spark does not depend on the
 *      scene. The sprite is played frame by frame in front of everything and the task ends
 *      after its last frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0059ACEF ff7 DrawRamuhScreenSpark */
void DrawRamuhScreenSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    ramuhScreenSparkAnimation = GetSecondOfSet(13, ramuhDrawings);
    ramuhScreenSparkTexture = GetSpriteOfSet(13, ramuhDrawings);
    ramuhScreenSparkSizeY = task->target;
    ramuhScreenSparkMatrix = ramuhScreenSparkSizeY;
    ramuhScreenSparkX = task->x;
    ramuhScreenSparkY = task->y;
    ramuhScreenSparkZ = task->z;
    PsxSetRotMatrix((PsxTurnMatrix *)&ramuhScreenSparkMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&ramuhScreenSparkMatrix);
    ramuhScreenSparkFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ramuhScreenSparkAnimation, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (ramuhScreenSparkAnimation && task->frame >= ramuhScreenSparkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Works out where the tip of Ramuh's staff is in the scene.
 * HOW: Takes a point 500 units along body part 45 of the summon, seen from the camera's matrix,
 *      takes away the middle of the scene and turns it back with the matrix of the scene.
 * Entry: none.
 * Exit: nothing; the place of the tip is set. */
/* @implements 0x0059AE08 ff7 FindRamuhStaffTip */
void FindRamuhStaffTip(void)
{
    int turnMatrix[8];
    int projectionFlags;
    int theTipX;
    int tipY;
    int pointZ;
    int unusedNow;

    GetActorBoneMatrix(3, 45, (PsxTurnMatrix *)ramuhStaffPartMatrix);
    MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)ramuhStaffPartMatrix, (PsxTurnMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    PsxRotTrans((EffectScratchVector *)ramuhStaffTipOffset, (EffectScratchWork *)&theTipX, &projectionFlags);
    theTipX -= ramuhSceneX;
    tipY -= ramuhSceneY;
    pointZ -= ramuhSceneZ;
    PsxTransposeMatrix((int)ramuhSceneMatrix, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)&theTipX, (EffectScratchWork *)&theTipX);
    ramuhStaffTipX = theTipX;
    ramuhStaffTipY = tipY;
    ramuhStaffTipZ = pointZ;
}

/* WHAT IT DOES: Sets how strongly the targets shake, or ends the shake.
 * HOW: The task of the shake is started with the first call and its strength is written
 *      straight into its state. 0 ends the task and forgets it.
 * Entry: the strength, 0 for the end.
 * Exit: nothing. */
/* @implements 0x0059AECF ff7 SetRamuhTargetShake */
void SetRamuhTargetShake(int strength)
{
    if (strength) {
        if (!ramuhTargetShakeState) {
            ramuhTargetShakeState = (s16 *)(StartEffectTask((int)ShakeRamuhTargets) * 32 + (int)&effectTasks[0].state);
        }
        *ramuhTargetShakeState = strength;
    } else if (ramuhTargetShakeState) {
        *ramuhTargetShakeState = 0xffff;
        ramuhTargetShakeState = 0;
    }
}

/* WHAT IT DOES: Shakes the targets sideways while the lightning goes over them.
 * HOW: Every target is moved along x by the strength in the state of the task, to one side in
 *      odd frames and back in even ones.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0059AF2C ff7 ShakeRamuhTargets */
void ShakeRamuhTargets(void)
{
    int target;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    for (target = 0; target < 10; target++) {
        if (ramuhTargetMask & 1 << target) {
            if (task->frame & 1) {
                battleActorStates[target].x += task->state;
            } else {
                battleActorStates[target].x -= task->state;
            }
        }
    }
    if (!battlePaused) {
        task->frame++;
    }
}
