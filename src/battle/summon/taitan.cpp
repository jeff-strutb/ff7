#include "game.h"

/* WHAT IT DOES: Loads the models, sprites and sounds of Titan's summon.
 * HOW: Loads the set of drawings from the folder SUMMON/TAITAN, with keep kind 0, unless it is
 *      there already or the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the set is noted. */
/* @implements 0x0059B000 ff7 LoadTitanDrawings */
void LoadTitanDrawings(void)
{
    int entryCount;
    int pathBuffer[50];
    int pool;
    int optionWords[3];
    TextureSetOptions *options;
    void *tableHeld;

    if (battleResources && !titanDrawings) {
        entryCount = 3;
        tableHeld = titanDrawingFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("SUMMON/TAITAN", pathBuffer);
        LoadDrawingSet((void *)entryCount, tableHeld, options, (int *)&titanDrawings, (void *)pool);
        LoadSoundSets(titanSoundSets);
    }
}

/* WHAT IT DOES: Mixes two points, for the bulging ground of Titan's summon.
 * HOW: Adds both after each was multiplied by its weight.
 * Entry: the two points, their weights (0x1000 is 1), the place for the result.
 * Exit: nothing; the result is set. */
/* @implements 0x0059B0A1 ff7 MixTitanPoints */
void MixTitanPoints(PsxShortVector *first, PsxShortVector *second, int firstWeight, int secondWeight, PsxShortVector *result)
{
    float secondPart;
    float firstPart;

    firstPart = (float)firstWeight / 4096.0f;
    secondPart = (float)secondWeight / 4096.0f;
    result->x = (int)((float)first->x * firstPart + (float)second->x * secondPart);
    result->y = (int)((float)first->y * firstPart + (float)second->y * secondPart);
    result->z = (int)((float)first->z * firstPart + (float)second->z * secondPart);
}

/* WHAT IT DOES: Starts the summon Titan.
 * HOW: Puts fresh copies of the three meshes (ground, slab and pit) in their places, because
 *      the scene changes them, loads the drawings and starts the scene.
 * Entry: the mask of the targets, the slot of the attacker.
 * Exit: 0. */
/* @implements 0x0059B14A ff7 StartTitanSummon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartTitanSummon(int targetMask, int attacker)
{
    memcpy(&titanGroundMesh, (const void *)titanGroundMeshCopy, 0xdec);
    memcpy(&titanSlabMesh, (const void *)titanSlabMeshCopy, 0x1054);
    memcpy(&titanPitMesh, (const void *)titanPitMeshCopy, 896);
    titanSlabAngleZ = 0;
    titanSlabAngleY = titanSlabAngleZ;
    titanSlabAngleX = titanSlabAngleY;
    titanSceneTurnZ = 0;
    titanSceneTurnY = titanSceneTurnZ;
    titanSceneTurnX = titanSceneTurnY;
    LoadTitanDrawings();
    StageTitanSummon(targetMask, attacker);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Picks the place of Titan's summon, notes who stands on the slab and starts the
 *      tasks.
 * HOW: The scene stands 3000 behind the middle of the targets, seen from the attacker, and is
 *      turned by half a turn when the attacker is on the other side. The places of all enemies
 *      are kept. An enemy that is no target but stands on the very place of one is lifted too.
 *      Starts the leading task and one of two camera scripts at random, and hides a part of the
 *      stage.
 * Entry: the mask of the targets, the slot of the attacker.
 * Exit: nothing; the scene is running. */
/* @implements 0x0059B1E3 ff7 StageTitanSummon */
void StageTitanSummon(int targetMask, int attacker)
{
    int notUsed[16];
    int other;
    int slot;
    int targetsCentreHeld;
    s16 centreZ;

    titanSceneY = 0;
    titanSceneX = titanSceneY;
    GetTargetsCentre(titanTargetMask = targetMask, (PointWork *)&targetsCentreHeld);
    if (centreZ < battleActorStates[attacker].z) {
        titanSceneZ = centreZ + 0xbb8;
        titanSceneTurnY = 0x800;
    } else {
        titanSceneZ = centreZ - 0xbb8;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&titanSceneTurnX, (PsxMatrix *)titanSceneMatrix);
    PrepareTitanGroundPieces();
    PrepareTitanSlabPieces();
    StartEffectTask((int)LeadTitanSummon);
    titanLiftedMask = hitTargetMask;
    for (slot = 4; slot < 10; slot++) {
        *(Block8 *)((char *)titanEnemyPlaces + slot * 8) = *(Block8 *)((char *)battleActorStates + slot * 6892 + 358);
        if (!(hitTargetMask & 1 << slot)) {
            for (other = 4; other < 10; other++) {
                if (slot != other && (hitTargetMask & 1 << other && (battleActorStates[slot].x == battleActorStates[other].x && battleActorStates[slot].z == battleActorStates[other].z))) {
                    titanLiftedMask |= 1 << slot;
                }
            }
        }
    }
    if (rand() & 0x100) {
        StartTitanCameraScript((int)titanCameraScriptA, (int)titanSceneMatrix, attacker);
    } else {
        StartTitanCameraScript((int)titanCameraScriptB, (int)titanSceneMatrix, attacker);
    }
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera through Titan's summon.
 * HOW: Gives the task the script, the matrix that turns the scene's own places into battle
 *      places, and the slot of the attacker.
 * Entry: the script, the matrix, the slot of the attacker.
 * Exit: nothing; the task is running. */
/* @implements 0x0059B3E0 ff7 StartTitanCameraScript */
void StartTitanCameraScript(int scriptArg, int sceneMatrix, int attacker)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunTitanCameraScript)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = attacker;
}

/* WHAT IT DOES: Task that moves the camera and the point it looks at through Titan's summon,
 *      after a script.
 * HOW: The eye and the point looked at each have a track. Words are read until both tracks have
 *      frames left; bit 0x40 of a command picks the eye. Commands: 0 wait, 1 set the place, 2
 *      move in a straight line, 3 move so that the distance to the other point changes evenly,
 *      4 move with a constant change of speed so that the goal is reached, 5 move with a soft
 *      start or end, 6 follow an actor or one of its bones (actor 0 stands for the attacker), 7
 *      follow nothing, 8 set the distance of the projection, 9 leave the point alone for a
 *      time. Any other word ends the task. At last both places are turned by the scene's matrix
 *      and handed to the battle camera, with the followed actor's place added. While the battle
 *      is paused the script stands still, but the camera is still set.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the camera of the battle is set. */
/* @implements 0x0059B420 ff7 RunTitanCameraScript */
void RunTitanCameraScript(void)
{
    s16 scriptWord;
    int curUnused[66];
    PsxShortVector *otherEnd;
    int notUsed;
    EffectScratchVector *direction;
    int trackIndex;
    int flag;
    ScriptedEffectTask *cameraTask;
    EffectScratchWork *turned;
    int progress;

    cameraTask = (ScriptedEffectTask *)&effectTasks[currentEffectTask];
    direction = (EffectScratchVector *)GetScratchpad(0);
    otherEnd = (PsxShortVector *)((int)direction + 8);
    turned = (EffectScratchWork *)((int)otherEnd + 8);
    if (!battlePaused) {
        if (!cameraTask->frame) {
            titanCameraEyeFramesLeft = 0;
            titanCameraTargetFramesLeft = 0;
            titanCameraEyeActor = 0xffff;
            titanCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!titanCameraEyeFramesLeft || !titanCameraTargetFramesLeft) {
            scriptWord = *cameraTask->script;
            cameraTask->script++;
            if (scriptWord & 0x40) {
                titanCameraTrack = (TitanCameraTrack *)&titanCameraEyeCommand;
                titanOtherCameraTrack = (TitanCameraTrack *)&titanCameraTargetCommand;
            } else {
                titanCameraTrack = (TitanCameraTrack *)&titanCameraTargetCommand;
                titanOtherCameraTrack = (TitanCameraTrack *)&titanCameraEyeCommand;
            }
            titanCameraTrack->command = scriptWord & ~0xc0;
            switch ((u32)titanCameraTrack->command) {
            case 0:
                titanCameraTrack->framesLeft = ReadTitanCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                titanCameraTrack->x = *cameraTask->script;
                cameraTask->script++;
                titanCameraTrack->y = *cameraTask->script;
                cameraTask->script++;
                titanCameraTrack->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                titanCameraTrack->framesLeft = ReadTitanCameraFrames((int *)((int)cameraTask + 12));
                titanCameraTrack->stepX = (*cameraTask->script - titanCameraTrack->x) / titanCameraTrack->framesLeft;
                cameraTask->script++;
                titanCameraTrack->stepY = (*cameraTask->script - titanCameraTrack->y) / titanCameraTrack->framesLeft;
                cameraTask->script++;
                titanCameraTrack->stepZ = (*cameraTask->script - titanCameraTrack->z) / titanCameraTrack->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                direction->x = titanOtherCameraTrack->x - titanCameraTrack->x;
                direction->y = titanOtherCameraTrack->y - titanCameraTrack->y;
                direction->z = titanOtherCameraTrack->z - titanCameraTrack->z;
                titanCameraTrack->progress = PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
                *(Block8 *)((char *)titanCameraTrack + 24) = *(Block8 *)((char *)titanCameraTrack + 16);
                titanCameraTrack->framesLeft = ReadTitanCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script;
                cameraTask->script++;
                direction->y = *cameraTask->script;
                cameraTask->script++;
                direction->z = *cameraTask->script;
                cameraTask->script++;
                titanCameraTrack->stepX = (direction->x - titanCameraTrack->x) / titanCameraTrack->framesLeft;
                titanCameraTrack->stepY = (direction->y - titanCameraTrack->y) / titanCameraTrack->framesLeft;
                titanCameraTrack->stepZ = (direction->z - titanCameraTrack->z) / titanCameraTrack->framesLeft;
                switch (titanOtherCameraTrack->command) {
                case 2:
                    otherEnd->x = titanOtherCameraTrack->x + titanOtherCameraTrack->stepX * titanOtherCameraTrack->framesLeft;
                    otherEnd->y = titanOtherCameraTrack->y + titanOtherCameraTrack->stepY * titanOtherCameraTrack->framesLeft;
                    otherEnd->z = titanOtherCameraTrack->z + titanOtherCameraTrack->stepZ * titanOtherCameraTrack->framesLeft;
                    break;
                default:
                    otherEnd->x = titanOtherCameraTrack->x;
                    otherEnd->y = titanOtherCameraTrack->y;
                    otherEnd->z = titanOtherCameraTrack->z;
                }
                direction->x -= otherEnd->x;
                direction->y -= otherEnd->y;
                direction->z -= otherEnd->z;
                titanCameraTrack->progressStep = (PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z) - titanCameraTrack->progress) / titanCameraTrack->framesLeft;
                break;
            case 4:
                titanCameraTrack->framesLeft = ReadTitanCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script - titanCameraTrack->x;
                cameraTask->script++;
                direction->y = *cameraTask->script - titanCameraTrack->y;
                cameraTask->script++;
                direction->z = *cameraTask->script - titanCameraTrack->z;
                cameraTask->script++;
                titanCameraTrack->baseX = (direction->x - titanCameraTrack->stepX * titanCameraTrack->framesLeft) * 2 / (titanCameraTrack->framesLeft * titanCameraTrack->framesLeft);
                titanCameraTrack->baseY = (direction->y - titanCameraTrack->stepY * titanCameraTrack->framesLeft) * 2 / (titanCameraTrack->framesLeft * titanCameraTrack->framesLeft);
                titanCameraTrack->baseZ = (direction->z - titanCameraTrack->stepZ * titanCameraTrack->framesLeft) * 2 / (titanCameraTrack->framesLeft * titanCameraTrack->framesLeft);
                break;
            case 5:
                titanCameraTrack->framesLeft = ReadTitanCameraFrames((int *)((int)cameraTask + 12));
                titanCameraTrack->easing = *cameraTask->script;
                cameraTask->script++;
                titanCameraTrack->progress = 0;
                titanCameraTrack->progressStep = 0x1000 / titanCameraTrack->framesLeft;
                titanCameraTrack->baseX = titanCameraTrack->x;
                titanCameraTrack->baseY = titanCameraTrack->y;
                titanCameraTrack->baseZ = titanCameraTrack->z;
                titanCameraTrack->stepX = *cameraTask->script - titanCameraTrack->x;
                cameraTask->script++;
                titanCameraTrack->stepY = *cameraTask->script - titanCameraTrack->y;
                cameraTask->script++;
                titanCameraTrack->stepZ = *cameraTask->script - titanCameraTrack->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(titanCameraTrack->actor = *cameraTask->script++)) {
                    titanCameraTrack->actor = cameraTask->actorOrPage;
                }
                titanCameraTrack->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                titanCameraTrack->actor = 0xffff;
                break;
            case 9:
                titanCameraTrack->framesLeft = ReadTitanCameraFrames((int *)((int)cameraTask + 12));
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
        titanCameraTrack = (TitanCameraTrack *)&titanCameraEyeCommand;
        titanOtherCameraTrack = (TitanCameraTrack *)&titanCameraTargetCommand;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch ((u32)titanCameraTrack->command) {
            case 0:
                break;
            case 4:
                titanCameraTrack->stepX += titanCameraTrack->baseX;
                titanCameraTrack->stepY += titanCameraTrack->baseY;
                titanCameraTrack->stepZ += titanCameraTrack->baseZ;
            case 2:
                titanCameraTrack->x += titanCameraTrack->stepX;
                titanCameraTrack->y += titanCameraTrack->stepY;
                titanCameraTrack->z += titanCameraTrack->stepZ;
                break;
            case 3:
                titanCameraTrack->baseX += titanCameraTrack->stepX;
                titanCameraTrack->baseY += titanCameraTrack->stepY;
                titanCameraTrack->baseZ += titanCameraTrack->stepZ;
                titanCameraTrack->progress += titanCameraTrack->progressStep;
                turned->x = titanOtherCameraTrack->x - titanCameraTrack->baseX;
                turned->y = titanOtherCameraTrack->y - titanCameraTrack->baseY;
                turned->z = titanOtherCameraTrack->z - titanCameraTrack->baseZ;
                PsxVectorNormalS(turned, direction);
                titanCameraTrack->x = titanOtherCameraTrack->x - (direction->x * titanCameraTrack->progress >> 12);
                titanCameraTrack->y = titanOtherCameraTrack->y - (direction->y * titanCameraTrack->progress >> 12);
                titanCameraTrack->z = titanOtherCameraTrack->z - (direction->z * titanCameraTrack->progress >> 12);
                break;
            case 5:
                titanCameraTrack->progress += titanCameraTrack->progressStep;
                progress = titanCameraTrack->progress;
                progress = EaseTitanProgress(progress, titanCameraTrack->easing);
                titanCameraTrack->x = titanCameraTrack->baseX + (titanCameraTrack->stepX * progress >> 12);
                titanCameraTrack->y = titanCameraTrack->baseY + (titanCameraTrack->stepY * progress >> 12);
                titanCameraTrack->z = titanCameraTrack->baseZ + (titanCameraTrack->stepZ * progress >> 12);
            }
            titanCameraTrack->framesLeft--;
            titanCameraTrack = (TitanCameraTrack *)&titanCameraTargetCommand;
            titanOtherCameraTrack = (TitanCameraTrack *)&titanCameraEyeCommand;
        }
    }
    if (cameraTask->parentMatrix) {
        if (titanCameraEyeCommand != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (titanCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&titanCameraEyeX, turned, &flag);
                cameraEyeX = turned->x;
                cameraEyeY = turned->y;
                cameraEyeZ = turned->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&titanCameraEyeX, turned);
                if (titanCameraEyeBone != -1) {
                    GetActorBonePosition(titanCameraEyeActor, titanCameraEyeBone, (PointWork *)direction);
                } else {
                    direction->x = battleActorStates[titanCameraEyeActor].x;
                    direction->y = battleActorStates[titanCameraEyeActor].y;
                    direction->z = battleActorStates[titanCameraEyeActor].z;
                }
                cameraEyeX = turned->x + direction->x;
                cameraEyeY = turned->y + direction->y;
                cameraEyeZ = turned->z + direction->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (titanCameraTargetCommand != 9) {
            if (titanCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&titanCameraTargetX, turned, &flag);
                cameraTargetX = turned->x;
                cameraTargetY = turned->y;
                cameraTargetZ = turned->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&titanCameraTargetX, turned);
                if (titanCameraTargetBone != -1) {
                    GetActorBonePosition(titanCameraTargetActor, titanCameraTargetBone, (PointWork *)direction);
                } else {
                    direction->x = battleActorStates[titanCameraTargetActor].x;
                    direction->y = battleActorStates[titanCameraTargetActor].y;
                    direction->z = battleActorStates[titanCameraTargetActor].z;
                }
                cameraTargetX = turned->x + direction->x;
                cameraTargetY = turned->y + direction->y;
                cameraTargetZ = turned->z + direction->z;
            }
        }
    } else {
        if (titanCameraEyeCommand != 9) {
            *(int *)&cameraEyeX = titanCameraEyeX;
            *(int *)&cameraEyeZ = titanCameraEyeZ;
        }
        if (titanCameraTargetCommand != 9) {
            *(int *)&cameraTargetX = titanCameraTargetX;
            *(int *)&cameraTargetZ = titanCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script of Titan's summon.
 * HOW: A word below 0 is not the number itself but picks one of the values kept for the script.
 *      Nothing sets those values.
 * Entry: the address of the script pointer, which moves on by one word.
 * Exit: the number of frames. */
/* @implements 0x0059C366 ff7 ReadTitanCameraFrames */
s16 ReadTitanCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = titanCameraScriptValues[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress so that a movement of Titan's summon ends or starts
 *      softly.
 * HOW: Puts the progress through a quarter of a sine as often as the high byte of the strength
 *      says, and mixes the result with the even progress by the low byte. Above 0 the movement
 *      slows down at its end, below 0 it starts slowly.
 * Entry: the progress, 0x1000 being the whole; the strength.
 * Exit: the new progress. */
/* @implements 0x0059C3A0 ff7 EaseTitanProgress */
int EaseTitanProgress(int progress, int strength)
{
    int evenProgress;
    int weight;
    int i;

    evenProgress = progress;
    if (strength > 0) {
        weight = strength >> 8;
        for (i = 0; i < weight; i++) {
            progress = PsxSin(progress / 4);
        }
    } else {
        strength = -strength;
        weight = strength >> 8;
        progress = 0x1000 - progress;
        for (i = 0; i < weight; i++) {
            progress = PsxSin(progress / 4);
        }
        progress = 0x1000 - progress;
    }
    weight = (strength & 0xff) + 1;
    progress = progress * weight + evenProgress * (256 - weight) >> 8;
    return progress;
}

/* WHAT IT DOES: Task that leads Titan's summon: it starts every part of the scene at its time.
 * HOW: Frame 3: the ground of the stage is copied from above into textures. Frame 4: the ground
 *      bulges and breaks, the camera shakes. Frame 19: the creature is called, facing the
 *      targets. Frame 98: the ground is to be copied a second time, but the first copy still
 *      holds all four texture places, so nothing happens. Frame 99: the slab with the targets
 *      is lifted. Frame 134: the creature is sent away. Frame 164: the enemies stand on their
 *      old places again, with a strong shake that dies down. Frame 184: every target is hit.
 *      Frame 204: the stage is shown again, and the textures and sounds are freed. It stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the parts of the scene are started. */
/* @implements 0x0059C47F ff7 LeadTitanSummon */
void LeadTitanSummon(void)
{
    EffectTask *newTask;
    int actor;
    ImpactRecord *message;
    int nextScratch;
    EffectTask *leader;
    EffectScratchWork *scratch;
    int thisTime;

    leader = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    scratch = (EffectScratchWork *)GetScratchpad(0);
    nextScratch = (int)scratch + 16;
    thisTime = leader->frame;
    if (thisTime < 4) {
        if (thisTime == 3) {
            if (battleResolutionMode != 2) {
                titanCopyLeft = battleViewX;
                titanCopyTop = battleViewY;
                titanCopyWidth = 96;
                titanCopyHeight = 128;
            } else {
                titanCopyLeft = battleViewX;
                titanCopyTop = battleViewY;
                titanCopyWidth = 192;
                titanCopyHeight = 256;
            }
            CopyTitanGroundTextures((PsxShortVector *)titanFirstView, (PsxShortVector *)&titanCopyLeft);
        }
    } else {
        thisTime -= 4;
        if (thisTime < 15) {
            if (!thisTime) {
                StartEffectTask((int)BreakTitanGroundTask);
                ShakeTitanCamera(10, 0);
                PlayEffectSound(34, 64, 1);
            }
            if (thisTime == 10) {
                ShakeTitanCamera(0, 0);
            }
        } else {
            thisTime -= 15;
            if (thisTime < 25) {
                if (!thisTime) {
                    message = NewEffectMessage(1);
                    message->x = titanSceneX;
                    message->y = 0;
                    message->z = titanSceneZ;
                    message->angle = titanSceneTurnY ^ 0x800;
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                thisTime -= 25;
                if (thisTime < 20) {
                } else {
                    thisTime -= 20;
                    if (thisTime < 15) {
                        if (thisTime == 10) {
                            ShakeTitanCamera(10, 0);
                        }
                    } else {
                        thisTime -= 15;
                        if (thisTime < 10) {
                        } else {
                            thisTime -= 10;
                            if (thisTime < 10) {
                                if (thisTime == 9) {
                                    CopyTitanGroundTextures((PsxShortVector *)titanSecondView, (PsxShortVector *)&titanCopyLeft);
                                }
                            } else {
                                thisTime -= 10;
                                if (thisTime < 30) {
                                    if (!thisTime) {
                                        newTask = &effectTasks[StartEffectTask((int)LiftTitanSlabTask)];
                                        newTask->x = 0;
                                        newTask->y = 0;
                                        newTask->z = 0x1388;
                                    }
                                    if (thisTime == 10) {
                                        ShakeTitanCamera(0, 0);
                                    }
                                } else {
                                    thisTime -= 30;
                                    if (thisTime < 5) {
                                    } else {
                                        thisTime -= 5;
                                        if (thisTime < 15) {
                                            if (!thisTime) {
                                                message = NewEffectMessage(2);
                                                PlayEffectSound(34, 64, 2);
                                                UnloadSoundEffect(332, 1);
                                                UnloadSoundEffect(333, 1);
                                                UnloadSoundEffect(334, 1);
                                            }
                                        } else {
                                            thisTime -= 15;
                                            if (thisTime < 10) {
                                            } else {
                                                thisTime -= 10;
                                                if (thisTime < 5) {
                                                } else {
                                                    thisTime -= 5;
                                                    if (thisTime < 15) {
                                                        if (!thisTime) {
                                                            for (actor = 0; actor < 10; actor++) {
                                                                if (titanLiftedMask & 1 << actor) {
                                                                    *(Block8 *)((char *)battleActorStates + actor * 6892 + 358) = *(Block8 *)((char *)titanEnemyPlaces + actor * 8);
                                                                    battleActorStates[actor].turnX = 0;
                                                                }
                                                            }
                                                            ShakeTitanCamera(100, 6);
                                                            PlayEffectSound(34, 64, 3);
                                                            UnloadSoundEffect(329, 0);
                                                            UnloadSoundEffect(330, 0);
                                                            UnloadSoundEffect(331, 0);
                                                        }
                                                    } else {
                                                        thisTime -= 20;
                                                        if (thisTime < 20) {
                                                            if (!thisTime) {
                                                                for (actor = 0; actor < 10; actor++) {
                                                                    if (titanTargetMask & 1 << actor) {
                                                                        ShowTargetHit(actor);
                                                                    }
                                                                }
                                                            }
                                                        } else {
                                                            ShakeTitanCamera(0, 0);
                                                            stageHideFlags = 0;
                                                            leader->state = 0xffff;
                                                            if (titanSolidQuadTexture >= 0) {
                                                                ReleaseEffectTexture(titanSolidQuadTexture);
                                                                titanSolidQuadTexture = -1;
                                                            }
                                                            if (titanSolidTriangleTexture >= 0) {
                                                                ReleaseEffectTexture(titanSolidTriangleTexture);
                                                                titanSolidTriangleTexture = -1;
                                                            }
                                                            if (titanBlendedQuadTexture >= 0) {
                                                                ReleaseEffectTexture(titanBlendedQuadTexture);
                                                                titanBlendedQuadTexture = -1;
                                                            }
                                                            if (titanBlendedTriangleTexture >= 0) {
                                                                ReleaseEffectTexture(titanBlendedTriangleTexture);
                                                                titanBlendedTriangleTexture = -1;
                                                            }
                                                            UnloadSoundEffect(335, 2);
                                                            UnloadSoundEffect(336, 2);
                                                            UnloadSoundEffect(337, 2);
                                                            UnloadSoundEffect(338, 3);
                                                            UnloadSoundEffect(339, 3);
                                                            UnloadSoundEffect(340, 3);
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
    leader->frame++;
}

/* WHAT IT DOES: Starts, changes or stops the shaking of the camera in Titan's summon.
 * HOW: There is one task for it, which is started when needed. Strength 0 ends it.
 * Entry: the strength, the amount it falls by per frame.
 * Exit: nothing; the task is set. */
/* @implements 0x0059C9C6 ff7 ShakeTitanCamera */
void ShakeTitanCamera(int strength, s16 decay)
{
    if (strength) {
        if (!titanShakeTask) {
            titanShakeTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ShakeTitanCameraTask)];
        }
        titanShakeTask->state = strength;
        titanShakeTask->stepC = decay;
    } else if (titanShakeTask) {
        titanShakeTask->state = 0xffff;
        titanShakeTask = 0;
    }
}

/* WHAT IT DOES: Task that shakes the camera up and down.
 * HOW: Adds the strength to the height of the camera and of the point it looks at in odd frames
 *      and takes it off in even ones. The strength stands in the state of the task and falls to
 *      0, which does not end the task.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the camera is moved. */
/* @implements 0x0059CA31 ff7 ShakeTitanCameraTask */
void ShakeTitanCameraTask(void)
{
    ShownEffectTask *shake;

    shake = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (shake->state == -1) {
    } else {
        if (shake->frame & 1) {
            cameraEyeY += shake->state;
            cameraTargetY += shake->state;
        } else {
            cameraEyeY -= shake->state;
            cameraTargetY -= shake->state;
        }
        if (!battlePaused) {
            shake->state -= shake->stepC;
            if (shake->state < 0) {
                shake->state = 0;
            }
            shake->frame++;
        }
    }
}

/* WHAT IT DOES: Asks for four textures with the ground of the stage as seen from above, which
 *      are laid on the breaking ground.
 * HOW: Looks straight down on the place of the scene from the given height, with one of two
 *      matrices by the side the attacker is on. Draws the second part of the stage into four
 *      texture places: for quads and for triangles, each without and with blending.
 * Entry: the place of the camera over the scene, the part of the screen to copy.
 * Exit: nothing; the numbers of the textures are noted. */
/* @implements 0x0059CAFA ff7 CopyTitanGroundTextures */
void CopyTitanGroundTextures(PsxShortVector *viewPoint, PsxShortVector *copyArea)
{
    int theStage;
    PictureCopyRequest *request;
    PsxTurnMatrix *curViewMatrix;

    if (!titanSceneTurnY) {
        titanViewAX = -viewPoint->x - titanSceneX;
        titanViewAY = -viewPoint->z - titanSceneZ;
        titanViewAZ = viewPoint->y;
        curViewMatrix = (PsxTurnMatrix *)titanViewMatrixA;
    } else {
        titanViewBX = viewPoint->x - titanSceneX;
        titanViewBY = viewPoint->z - titanSceneZ;
        titanViewBZ = viewPoint->y;
        curViewMatrix = (PsxTurnMatrix *)titanViewMatrixB;
    }
    PsxSetRotMatrix(curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    if (battleResources && *(int *)battleResources) {
        theStage = *(int *)battleResources;
        request = TakeEffectTexture();
        if (request) {
            request->source = 1;
            request->model = GetStagePart(1, theStage);
            PsxMatrixToTransposedFloat(curViewMatrix, (Matrix4 *)((int)request + 136));
            request->colourKeyOn = 0;
            request->textureKind = 12;
            request->blendKind = 4;
            request->left = copyArea->x;
            request->top = copyArea->y;
            request->width = copyArea->z;
            request->height = copyArea->height;
            request->stepX = 1;
            request->stepY = 1;
            titanSolidQuadTexture = request->slot;
        }
        request = TakeEffectTexture();
        if (request) {
            request->source = 1;
            request->model = GetStagePart(1, theStage);
            PsxMatrixToTransposedFloat(curViewMatrix, (Matrix4 *)((int)request + 136));
            request->colourKeyOn = 0;
            request->textureKind = 12;
            request->blendKind = 1;
            request->left = copyArea->x;
            request->top = copyArea->y;
            request->width = copyArea->z;
            request->height = copyArea->height;
            request->stepX = 1;
            request->stepY = 1;
            titanBlendedQuadTexture = request->slot;
        }
        request = TakeEffectTexture();
        if (request) {
            request->source = 1;
            request->model = GetStagePart(1, theStage);
            PsxMatrixToTransposedFloat(curViewMatrix, (Matrix4 *)((int)request + 136));
            request->colourKeyOn = 1;
            request->textureKind = 4;
            request->blendKind = 4;
            request->left = copyArea->x;
            request->top = copyArea->y;
            request->width = copyArea->z;
            request->height = copyArea->height;
            request->stepX = 1;
            request->stepY = 1;
            titanSolidTriangleTexture = request->slot;
        }
        request = TakeEffectTexture();
        if (request) {
            request->source = 1;
            request->model = GetStagePart(1, theStage);
            PsxMatrixToTransposedFloat(curViewMatrix, (Matrix4 *)((int)request + 136));
            request->colourKeyOn = 1;
            request->textureKind = 4;
            request->blendKind = 1;
            request->left = copyArea->x;
            request->top = copyArea->y;
            request->width = copyArea->z;
            request->height = copyArea->height;
            request->stepX = 1;
            request->stepY = 1;
            titanBlendedTriangleTexture = request->slot;
        }
    }
}

/* WHAT IT DOES: Task that draws the ground as it bulges and breaks when Titan comes out of it.
 * HOW: For 10 frames the corners of the ground move from their flat places to the bulging ones,
 *      faster and slower again, and go past them. After 15 frames the triangles fly off, a
 *      quarter of them each frame, tumble and fall until frame 75, while dust puffs up, and the
 *      hollow ground is drawn below them. The second pair of textures, for blended faces, is
 *      used from the 20th frame of that on.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ground is drawn. */
/* @implements 0x0059CF0F ff7 BreakTitanGroundTask */
void BreakTitanGroundTask(void)
{
    int curUnused;
    int cornerList;
    EffectScratchWork *matrix;
    int i;
    EffectTask *theTask;
    int time;

    theTask = &effectTasks[currentEffectTask];
    titanHollowModel = GetDrawingOfSet(0, titanDrawings);
    matrix = (EffectScratchWork *)GetScratchpad(0);
    if (!theTask->frame) {
        cornerList = (int)titanGroundCorners;
        for (i = 0; i < 101; i++) {
            *(Block8 *)((char *)titanFlatCorners + i * 8) = ((Block8 *)cornerList)[i];
        }
        theTask->stepX = 0x1000;
        theTask->stepY = 0x500;
    }
    PsxCompMatrix((PsxMatrix *)titanSceneMatrix, titanGroundMatrix, (PsxMatrixNode *)matrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    time = theTask->frame;
    if (time < 15) {
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(titanSolidTriangleTexture));
        SetPrimitiveSprite(9, 1, (int)GetEffectTexture(titanSolidTriangleTexture));
        battlePacketPointer = (PsxTexturedPacket *)DrawTitanMesh((TitanMeshRequest *)titanGroundRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    } else {
        time -= 15;
        if (time < 60) {
            PsxSetFarColour(0, 0, 0);
            if (time > 19) {
                SetPrimitiveSprite(9, 4, (int)GetEffectTexture(titanBlendedTriangleTexture));
                SetPrimitiveSprite(9, 1, (int)GetEffectTexture(titanBlendedTriangleTexture));
            } else {
                SetPrimitiveSprite(9, 4, (int)GetEffectTexture(titanSolidTriangleTexture));
                SetPrimitiveSprite(9, 1, (int)GetEffectTexture(titanSolidTriangleTexture));
            }
            battlePacketPointer = (PsxTexturedPacket *)DrawTitanGroundPieces((TitanMeshRequest *)titanGroundRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer, (PsxMatrix *)matrix, (TitanGroundPiece *)&titanGroundPieces[0].fade);
            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&titanHollowModel, battleOrderingTable + 0x406c, 0, battlePacketPointer);
        } else {
            theTask->state = 0xffff;
            return;
        }
    }
    if (!battlePaused) {
        time = theTask->frame;
        if (time < 10) {
            theTask->stepX -= theTask->stepY;
            theTask->stepY += 0xff6c;
            cornerList = (int)titanGroundCorners;
            for (i = 0; i < 101; i++) {
                MixTitanPoints((PsxShortVector *)((int)titanFlatCorners + i * 8), (PsxShortVector *)((int)titanBulgeCorners + i * 8), theTask->stepX, 0x1000 - theTask->stepX, (PsxShortVector *)(i * 8 + cornerList));
            }
        } else {
            time -= 10;
            if (time < 5) {
            } else {
                time -= 5;
                if (time < 41) {
                    RaiseTitanDust();
                }
                if (time < 4) {
                    for (i = time; i < 171; i += 4) {
                        titanGroundPieces[i].fade = 99;
                    }
                }
                for (i = 0; i < 171; i++) {
                    if (titanGroundPieces[i].fade) {
                        titanGroundPieces[i].x += titanGroundPieces[i].speedX;
                        titanGroundPieces[i].y += titanGroundPieces[i].speedY;
                        titanGroundPieces[i].z += titanGroundPieces[i].speedZ;
                        titanGroundPieces[i].speedY += 50;
                        titanGroundPieces[i].turnX += titanGroundPieces[i].turnSpeedX;
                        titanGroundPieces[i].turnY += titanGroundPieces[i].turnSpeedY;
                        titanGroundPieces[i].turnZ += titanGroundPieces[i].turnSpeedZ;
                        if (titanGroundPieces[i].fade < 0x1000) {
                            titanGroundPieces[i].fade += 99;
                        }
                    }
                }
            }
        }
        theTask->frame++;
    }
}

/* WHAT IT DOES: Draws a mesh of Titan's summon: the whole ground, the slab, the pit or a clod.
 * HOW: The mesh holds four lists: textured triangles, textured quads, shaded triangles and
 *      shaded quads. The corners of the next face are read ahead. In the low resolutions the
 *      texture places are halved, because the copied ground is half as large. Without flag 0x80
 *      textured faces are drawn in plain grey.
 * Entry: the request, three values that are not used.
 * Exit: the buffer of the last packet. */
/* @implements 0x0059D404 ff7 DrawTitanMesh */
PsxShadedQuad *DrawTitanMesh(TitanMeshRequest *request, int depthTable, int depthShift, int packets)
{
    int theDepth;
    PsxTexturedQuad *quadPacket;
    int notUsed;
    PsxTexturedQuad *trianglePacketHere;
    int i;
    TitanMeshFace *thisFace;
    PsxShadedQuad *shaded_quad_at;
    int thisFlag;
    int facing;
    PsxShadedQuad *shadedTriangle;
    s16 shadeHere;
    int spare;
    int count;
    TracedPoint *corner2;
    int corners;
    s16 curTexturePage;
    TracedPoint *theCorner1;
    int unusedNow;
    ScratchCorners *corner0;

    corners = (int)request->mesh + 4;
    thisFace = (TitanMeshFace *)(corners + *request->mesh);
    trianglePacketHere = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = thisFace->corner0;
    *(int *)&thisFace += 2;
    curTexturePage = thisFace->corner0 & 0x19f | request->texturePage;
    *(int *)&thisFace += 2;
    corner0 = (ScratchCorners *)(corners + thisFace->corner0);
    theCorner1 = (TracedPoint *)(corners + thisFace->corner1);
    corner2 = (TracedPoint *)(corners + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, theCorner1, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(corners + *(s16 *)((char *)thisFace + 16));
        theCorner1 = (TracedPoint *)(corners + *(s16 *)((char *)thisFace + 18));
        corner2 = (TracedPoint *)(corners + thisFace->aheadA);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing > 0) {
                trianglePacketHere->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                *(int *)((char *)trianglePacketHere + 12) = thisFace->uv0OrColour0;
                *(s16 *)((char *)trianglePacketHere + 20) = thisFace->uv1OrColour1;
                *(s16 *)((char *)trianglePacketHere + 28) = *(s16 *)((char *)thisFace + 14);
                trianglePacketHere->texturePage = curTexturePage;
                if (battleResolutionMode != 2) {
                    trianglePacketHere->u0 >>= 1;
                    trianglePacketHere->v0 >>= 1;
                    trianglePacketHere->u1 >>= 1;
                    trianglePacketHere->v1 >>= 1;
                    trianglePacketHere->u2 >>= 1;
                    trianglePacketHere->v2 >>= 1;
                }
                if (request->flags & 0x80) {
                    shadeHere = thisFace->corner3OrShade & 0xff;
                    trianglePacketHere->colour = shadeHere << 16 | 0x24000000 | shadeHere * 256 | shadeHere;
                } else {
                    trianglePacketHere->colour = 0x24808080;
                }
                DrawPsxPrimitive((PsxPacket *)trianglePacketHere);
            }
        }
        *(int *)&thisFace += 16;
    }
    count = thisFace->corner0;
    *(int *)&thisFace += 4;
    quadPacket = trianglePacketHere;
    corner0 = (ScratchCorners *)(corners + thisFace->corner0);
    theCorner1 = (TracedPoint *)(corners + thisFace->corner1);
    corner2 = (TracedPoint *)(corners + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, theCorner1, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(corners + thisFace->aheadA);
        theCorner1 = (TracedPoint *)(corners + thisFace->aheadB);
        corner2 = (TracedPoint *)(corners + thisFace->aheadC);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(corners + thisFace->corner3OrShade));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                quadPacket->tag = 0x9000000;
                *(int *)((char *)quadPacket + 12) = thisFace->uv0OrColour0;
                *(s16 *)((char *)quadPacket + 20) = thisFace->uv1OrColour1;
                *(s16 *)((char *)quadPacket + 28) = *(s16 *)((char *)thisFace + 14);
                *(s16 *)((char *)quadPacket + 36) = thisFace->uv3OrColour2;
                quadPacket->texturePage = curTexturePage;
                if (battleResolutionMode != 2) {
                    quadPacket->u0 >>= 1;
                    quadPacket->v0 >>= 1;
                    quadPacket->u1 >>= 1;
                    quadPacket->v1 >>= 1;
                    quadPacket->u2 >>= 1;
                    quadPacket->v2 >>= 1;
                    quadPacket->u3 >>= 1;
                    quadPacket->v3 >>= 1;
                }
                if (request->flags & 0x80) {
                    shadeHere = *(s16 *)((char *)thisFace + 18) & 0xff;
                    quadPacket->colour = shadeHere << 16 | 0x2c000000 | shadeHere * 256 | shadeHere;
                } else {
                    quadPacket->colour = 0x2c808080;
                }
                DrawPsxPrimitive((PsxPacket *)quadPacket);
            }
        }
        *(int *)&thisFace += 20;
    }
    count = thisFace->corner0;
    *(int *)&thisFace += 4;
    shadedTriangle = (PsxShadedQuad *)quadPacket;
    corner0 = (ScratchCorners *)(corners + thisFace->corner0);
    theCorner1 = (TracedPoint *)(corners + thisFace->corner1);
    corner2 = (TracedPoint *)(corners + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, theCorner1, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(corners + thisFace->aheadA);
        theCorner1 = (TracedPoint *)(corners + thisFace->aheadB);
        corner2 = (TracedPoint *)(corners + thisFace->aheadC);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                shadedTriangle->colour0 = thisFace->uv0OrColour0;
                shadedTriangle->colour1 = thisFace->uv1OrColour1;
                shadedTriangle->colour2 = thisFace->uv3OrColour2;
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&thisFace += 20;
    }
    count = thisFace->corner0;
    *(int *)&thisFace += 4;
    shaded_quad_at = shadedTriangle;
    corner0 = (ScratchCorners *)(corners + thisFace->corner0);
    theCorner1 = (TracedPoint *)(corners + thisFace->corner1);
    corner2 = (TracedPoint *)(corners + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, theCorner1, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(corners + thisFace->aheadC);
        theCorner1 = (TracedPoint *)(corners + thisFace->aheadD);
        corner2 = (TracedPoint *)(corners + thisFace->aheadE);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(corners + thisFace->corner3OrShade));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                shaded_quad_at->tag = 0x8000000;
                shaded_quad_at->colour0 = thisFace->uv0OrColour0;
                shaded_quad_at->colour1 = thisFace->uv1OrColour1;
                shaded_quad_at->colour2 = thisFace->uv3OrColour2;
                shaded_quad_at->colour3 = *(int *)((char *)thisFace + 20);
                DrawPsxPrimitive((PsxPacket *)shaded_quad_at);
            }
        }
        *(int *)&thisFace += 24;
    }
    return shaded_quad_at;
}

/* WHAT IT DOES: Draws the pieces of the broken ground, each triangle with its own turn and
 *      place.
 * HOW: Moves each triangle to its middle, turns it, puts it at its own offset and keeps it
 *      above the ground. It darkens with the value of its record from the half on and is not
 *      drawn when that is full. In the low resolutions the texture places are halved. The part
 *      behind the first return is never reached: it would draw the quads of the mesh whole, in
 *      the usual way.
 * Entry: the request with the mesh, three values that are not read, the camera matrix, the
 *        state of the pieces.
 * Exit: the buffer of the packet. */
/* @implements 0x0059DAD1 ff7 DrawTitanGroundPieces */
PsxTexturedQuad *DrawTitanGroundPieces(TitanMeshRequest *request, int depthTable, int depthShift, int packets, PsxMatrix *cameraMatrix, TitanGroundPiece *piece)
{
    int oneDepth;
    PsxTexturedQuad *myQuadPacket;
    int unusedHeld;
    PsxTexturedQuad *packet;
    PsxTurnMatrix *matrix;
    int j;
    int iUsed;
    ScratchCorners *centredCorners;
    TitanGroundFace *thisFace;
    int *curCorners;
    int thisFlag;
    int facing;
    int colourNow;
    int faceCountNow;
    int meshCorners;
    s16 curPageBits;
    int unused;

    centredCorners = GetScratchpad(128);
    matrix = (PsxTurnMatrix *)((int)centredCorners + 40);
    curCorners = (int *)((int)matrix + 30);
    meshCorners = (int)request->mesh + 4;
    thisFace = (TitanGroundFace *)(meshCorners + *request->mesh);
    packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
    faceCountNow = thisFace->corner0;
    *(int *)&thisFace += 2;
    curPageBits = thisFace->corner0 & 0x19f | request->texturePage;
    *(int *)&thisFace += 2;
    *curCorners = meshCorners + thisFace->corner0;
    curCorners[1] = meshCorners + thisFace->corner1;
    curCorners[2] = meshCorners + thisFace->corner2;
    for (iUsed = 0; iUsed < faceCountNow; iUsed++) {
        centredCorners->centerX = (*(s16 *)*curCorners + *(s16 *)curCorners[1] + *(s16 *)curCorners[2]) / 3;
        centredCorners->centerY = (*(s16 *)((char *)*curCorners + 2) + *(s16 *)((char *)curCorners[1] + 2) + *(s16 *)((char *)curCorners[2] + 2)) / 3;
        centredCorners->centerZ = (*(s16 *)((char *)*curCorners + 4) + *(s16 *)((char *)curCorners[1] + 4) + *(s16 *)((char *)curCorners[2] + 4)) / 3;
        for (j = 0; j < 3; j++) {
            *(s16 *)((char *)centredCorners + j * 8) = *(s16 *)curCorners[j] - centredCorners->centerX;
            *(s16 *)((char *)centredCorners + j * 8 + 2) = *(s16 *)((char *)curCorners[j] + 2) - centredCorners->centerY;
            *(s16 *)((char *)centredCorners + j * 8 + 4) = *(s16 *)((char *)curCorners[j] + 4) - centredCorners->centerZ;
        }
        PsxRotMatrixYXZ((EffectScratchVector *)((int)piece + 20), (PsxMatrix *)matrix);
        matrix->transX = centredCorners->centerX + piece->x;
        matrix->transY = centredCorners->centerY + piece->y;
        matrix->transZ = centredCorners->centerZ + piece->z;
        if (matrix->transY > 0) {
            piece->speedX = 0;
            piece->speedY = 0;
            matrix->transY = 0;
        }
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)titanPieceScale);
        PsxCompMatrix(cameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        GteLoadVertices(centredCorners, (TracedPoint *)((int)centredCorners + 8), (TracedPoint *)((int)centredCorners + 16));
        GteTransformTriangle();
        *curCorners = meshCorners + thisFace->aheadA;
        curCorners[1] = meshCorners + thisFace->aheadB;
        curCorners[2] = meshCorners + thisFace->aheadC;
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000) && piece->fade < 0x1000) {
            packet->tag = 0x7000000;
            GteStoreAverageDepth(&oneDepth);
            *(int *)((char *)packet + 12) = thisFace->uv0;
            *(s16 *)((char *)packet + 20) = thisFace->uv1;
            *(s16 *)((char *)packet + 28) = thisFace->uv2;
            packet->texturePage = curPageBits;
            if (battleResolutionMode != 2) {
                packet->u0 >>= 1;
                packet->v0 >>= 1;
                packet->u1 >>= 1;
                packet->v1 >>= 1;
                packet->u2 >>= 1;
                packet->v2 >>= 1;
            }
            colourNow = thisFace->corner3OrShade;
            colourNow = colourNow << 16 | colourNow * 256 | colourNow;
            if (piece->fade < 0x800) {
                packet->colour = colourNow | 0x24000000;
            } else {
                PsxDpqColour((ColourBytes *)&colourNow, piece->fade, (ColourBytes *)((int)packet + 4));
                *(u8 *)((char *)packet + 7) = 38;
            }
            DrawPsxPrimitive((PsxPacket *)packet);
        }
        *(int *)&piece += 36;
        *(int *)&thisFace += 16;
    }
    return packet;
    myQuadPacket = packet;
    for (iUsed = 0; iUsed < faceCountNow; iUsed++) {
        GteLoadVertices((ScratchCorners *)*curCorners, (TracedPoint *)curCorners[1], (TracedPoint *)curCorners[2]);
        GteTransformTriangle();
        *curCorners = meshCorners + thisFace->aheadC;
        curCorners[1] = meshCorners + thisFace->aheadD;
        curCorners[2] = meshCorners + thisFace->aheadE;
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(meshCorners + thisFace->corner3OrShade));
                GteTransformVertex3();
                GteStoreAverageDepth(&oneDepth);
                myQuadPacket->tag = 0x9000000;
                *(int *)((char *)myQuadPacket + 12) = thisFace->uv0;
                *(s16 *)((char *)myQuadPacket + 20) = thisFace->uv1;
                *(s16 *)((char *)myQuadPacket + 28) = thisFace->uv2;
                *(s16 *)((char *)myQuadPacket + 36) = thisFace->aheadA;
                myQuadPacket->texturePage = curPageBits;
                if (battleResolutionMode != 2) {
                    myQuadPacket->u0 >>= 1;
                    myQuadPacket->v0 >>= 1;
                    myQuadPacket->u1 >>= 1;
                    myQuadPacket->v1 >>= 1;
                    myQuadPacket->u2 >>= 1;
                    myQuadPacket->v2 >>= 1;
                    myQuadPacket->u3 >>= 1;
                    myQuadPacket->v3 >>= 1;
                }
                if (request->flags & 0x80) {
                    colourNow = thisFace->aheadB & 0xff;
                    myQuadPacket->colour = colourNow << 16 | 0x2c000000 | colourNow * 256 | colourNow;
                } else {
                    myQuadPacket->colour = 0x2c808080;
                }
                DrawPsxPrimitive((PsxPacket *)myQuadPacket);
            }
        }
        *(int *)&thisFace += 20;
    }
    return myQuadPacket;
}

/* WHAT IT DOES: Lets five puffs of dust rise round the place where Titan comes out.
 * HOW: Each stands on the ground in a random direction, 500 to 1999 from the middle, with a
 *      random size.
 * Entry: nothing.
 * Exit: nothing; the tasks of the puffs are started. */
/* @implements 0x0059E102 ff7 RaiseTitanDust */
void RaiseTitanDust(void)
{
    int theDistance;
    ShownEffectTask *thePuff;
    int i;
    EffectScratchVector *place;
    int *flag;
    ScratchCorners *turnedPlace;
    int angle;

    turnedPlace = GetScratchpad(192);
    flag = (int *)((int)turnedPlace + 16);
    place = (EffectScratchVector *)((int)flag + 4);
    PsxSetRotMatrix((PsxTurnMatrix *)titanSceneMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)titanSceneMatrix);
    place->y = 0;
    for (i = 0; i < 5; i++) {
        thePuff = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawTitanDustTask)];
        theDistance = rand() % 0x5dc + 500;
        angle = rand() & 0xfff;
        place->x = theDistance * PsxSin(angle) >> 12;
        place->z = theDistance * PsxCos(angle) >> 12;
        PsxRotTrans(place, (EffectScratchWork *)turnedPlace, flag);
        thePuff->x = turnedPlace->corner0X;
        thePuff->y = turnedPlace->corner0Z;
        thePuff->z = turnedPlace->corner1X;
        thePuff->valueC = rand() % 0x5000 + 0x3000;
    }
}

/* WHAT IT DOES: Task that plays one puff of dust in Titan's summon.
 * HOW: Draws one frame of the sprite after the other, facing the camera and 128 nearer to it,
 *      until the last one.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the puff is drawn. */
/* @implements 0x0059E23F ff7 DrawTitanDustTask */
void DrawTitanDustTask(void)
{
    ShownEffectTask *puff;

    puff = (ShownEffectTask *)&effectTasks[currentEffectTask];
    titanDustAnimation = GetSecondOfSet(1, titanDrawings);
    titanDustTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)puff + 4), puff->valueC, -128);
    titanDustFrame = puff->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&titanDustAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        puff->frame++;
        if (titanDustAnimation && puff->frame >= titanDustAnimation->kind->frameCount) {
            puff->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that lifts the slab of ground with the targets on it, throws it over and
 *      lets it burst.
 * HOW: The slab turns about an edge 5000 from the middle of the scene: 15 degrees in 10 frames,
 *      a rest of 20 frames, then ever faster for 35 frames, while the enemies on it slide down.
 *      Then its faces fly apart for 15 frames and fade. The pit below it is drawn all the time;
 *      a fade is worked out for it too, but the drawing does not use it. Until the burst two
 *      clods a frame fall from random corners.
 * Entry: none; reads the running effect task.
 * Exit: nothing; slab, pit and enemies are moved, the slab and the pit are drawn. */
/* @implements 0x0059E313 ff7 LiftTitanSlabTask */
void LiftTitanSlabTask(void)
{
    int oneSlabCorners;
    PsxTurnMatrix *cameraMatrix;
    TitanClodTask *theClod;
    PsxTurnMatrix *matrix;
    int i;
    int *flag;
    EffectTask *taskUsed;
    ScratchCorners *turnedPlace;
    int time;

    taskUsed = &effectTasks[currentEffectTask];
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    cameraMatrix = (PsxTurnMatrix *)((int)matrix + 30);
    turnedPlace = (ScratchCorners *)((int)cameraMatrix + 30);
    flag = (int *)((int)turnedPlace + 16);
    time = taskUsed->frame;
    if (time < 10) {
        if (!time) {
            theClod = (TitanClodTask *)&effectTasks[StartEffectTask((int)RaiseTitanSlabDustTask)];
            *(Block8 *)((char *)theClod + 4) = *(Block8 *)((char *)taskUsed + 4);
        }
        titanSlabAngleX = -((time + 1) * 176 / 10);
        TiltTitanTargets((EffectScratchVector *)&titanSlabAngleX, 0);
        titanSlabAngleX = -(time * 176 / 10);
    } else {
        time -= 10;
        if (time < 20) {
            titanSlabAngleX = 0xff50;
            TiltTitanTargets((EffectScratchVector *)&titanSlabAngleX, 0);
        } else {
            time -= 20;
            if (time < 35) {
                titanSlabAngleX = -((time + 1) * (time + 1) * 3 / 2 + 176);
                TiltTitanTargets((EffectScratchVector *)&titanSlabAngleX, time);
                titanSlabAngleX = -(time * time * 3 / 2 + 176);
            } else {
                time -= 35;
                if (!time) {
                    theClod = (TitanClodTask *)&effectTasks[StartEffectTask((int)BlowTitanSmokeTask)];
                    *(Block8 *)((char *)theClod + 4) = *(Block8 *)((char *)taskUsed + 4);
                }
            }
        }
    }
    PsxRotMatrix((EffectScratchVector *)&titanSlabAngleX, matrix);
    matrix->transX = taskUsed->x;
    titanPitX = matrix->transX;
    matrix->transY = taskUsed->y;
    titanPitY = matrix->transY;
    matrix->transZ = taskUsed->z;
    titanPitZ = matrix->transZ;
    PsxCompMatrix((PsxMatrix *)titanSceneMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)cameraMatrix);
    time = taskUsed->frame;
    if (time < 65) {
        PsxSetRotMatrix(cameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)cameraMatrix);
        UpdateGteMatrices();
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(titanSolidTriangleTexture));
        SetPrimitiveSprite(11, 4, (int)GetEffectTexture(titanSolidQuadTexture));
        battlePacketPointer = (PsxTexturedPacket *)DrawTitanMesh((TitanMeshRequest *)titanSlabRequest, battleOrderingTable + 176, 12, (int)battlePacketPointer);
        titanPitFade = 0;
    } else {
        time -= 65;
        if (time < 15) {
            PsxSetFarColour(0, 0, 0);
            SetPrimitiveSprite(9, 1, (int)GetEffectTexture(titanBlendedTriangleTexture));
            SetPrimitiveSprite(11, 1, (int)GetEffectTexture(titanBlendedQuadTexture));
            battlePacketPointer = (PsxTexturedPacket *)DrawTitanSlabPieces((TitanMeshRequest *)titanSlabRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer, (PsxMatrix *)cameraMatrix, (TitanSlabShard *)&titanSlabPieces[0].fade);
            titanPitFade = (time << 12) / 15;
        } else {
            taskUsed->state = 0xffff;
        }
    }
    PsxCompMatrix((PsxMatrix *)titanSceneMatrix, titanPitMatrix, (PsxMatrixNode *)cameraMatrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)cameraMatrix, (PsxMatrixNode *)cameraMatrix);
    PsxSetRotMatrix(cameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrix);
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 1, (int)GetEffectTexture(titanBlendedTriangleTexture));
    SetPrimitiveSprite(11, 1, (int)GetEffectTexture(titanBlendedQuadTexture));
    battlePacketPointer = (PsxTexturedPacket *)DrawTitanMesh((TitanMeshRequest *)titanPitRequest, battleOrderingTable + 0x406c, 0, (int)battlePacketPointer);
    if (!battlePaused) {
        time = taskUsed->frame;
        if (time < 64) {
            PsxSetRotMatrix(matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            oneSlabCorners = (int)titanSlabCorners;
            for (i = 0; i < 2; i++) {
                theClod = (TitanClodTask *)&effectTasks[StartEffectTask((int)DrawTitanClodTask)];
                PsxRotTrans((EffectScratchVector *)(rand() % 108 * 8 + oneSlabCorners), (EffectScratchWork *)turnedPlace, flag);
                theClod->x = turnedPlace->corner0X;
                theClod->y = turnedPlace->corner0Z;
                theClod->z = turnedPlace->corner1X;
                theClod->speedX = 0;
                theClod->speedY = 0;
                theClod->speedZ = 0;
                theClod->turnX = rand() & 0xff;
                theClod->turnY = rand() & 0xff;
                theClod->turnZ = rand() & 0xff;
                theClod->turnSpeedX = rand() & 0xf;
                theClod->turnSpeedY = rand() & 0xf;
                theClod->turnSpeedZ = rand() & 0xf;
                theClod->size = rand() % 0xc00 + 0x400;
            }
        } else {
            time -= 64;
            if (time < 15) {
                for (i = 0; i < 204; i++) {
                    titanSlabPieces[i].x += titanSlabPieces[i].speedX;
                    titanSlabPieces[i].y += titanSlabPieces[i].speedY;
                    titanSlabPieces[i].z += titanSlabPieces[i].speedZ;
                    titanSlabPieces[i].speedX = titanSlabPieces[i].speedX * 0xf00 >> 12;
                    titanSlabPieces[i].speedY = titanSlabPieces[i].speedY * 0xf00 >> 12;
                    titanSlabPieces[i].speedZ = titanSlabPieces[i].speedZ * 0xf00 >> 12;
                    titanSlabPieces[i].turnX += titanSlabPieces[i].turnSpeedX;
                    titanSlabPieces[i].turnY += titanSlabPieces[i].turnSpeedY;
                    titanSlabPieces[i].turnZ += titanSlabPieces[i].turnSpeedZ;
                    titanSlabPieces[i].fade += 273;
                }
            }
        }
        taskUsed->frame++;
    }
}

/* WHAT IT DOES: Draws the pieces of the burst slab, each triangle and quad with its own turn
 *      and place.
 * HOW: Moves each face to its middle, turns it and puts it at its own offset. It darkens with
 *      the value of its record from the half on; a triangle is not drawn when that is full. In
 *      the low resolutions the texture places are halved.
 * Entry: the request with the mesh, three values that are not read, the camera matrix, the
 *        state of the pieces.
 * Exit: the buffer of the last packet. */
/* @implements 0x0059EA33 ff7 DrawTitanSlabPieces */
PsxTexturedQuad *DrawTitanSlabPieces(TitanMeshRequest *request, int depthTable, int depthShift, int packets, PsxMatrix *cameraMatrix, TitanSlabShard *piece)
{
    int theDepth;
    PsxTexturedQuad *quadPacket;
    int notUsed;
    PsxTexturedQuad *trianglePacket;
    PsxTurnMatrix *pieceMatrix;
    int corner;
    int theI;
    ScratchCorners *scratch;
    TitanSlabFace *nextFace;
    int *ownCorners;
    int transformFlag[2];
    int colourVar;
    int countWord;
    int thisMeshCorners;
    s16 thisPageBits;
    int spareVar;

    scratch = GetScratchpad(128);
    pieceMatrix = (PsxTurnMatrix *)((int)scratch + 40);
    ownCorners = (int *)((int)pieceMatrix + 30);
    thisMeshCorners = (int)request->mesh + 4;
    nextFace = (TitanSlabFace *)(thisMeshCorners + *request->mesh);
    trianglePacket = (PsxTexturedQuad *)GetPrimitiveBuffer();
    countWord = nextFace->corner0;
    *(int *)&nextFace += 2;
    thisPageBits = nextFace->corner0 & 0x19f | request->texturePage;
    *(int *)&nextFace += 2;
    *ownCorners = thisMeshCorners + nextFace->corner0;
    ownCorners[1] = thisMeshCorners + nextFace->corner1;
    ownCorners[2] = thisMeshCorners + nextFace->corner2;
    for (theI = 0; theI < countWord; theI++) {
        scratch->centerX = (*(s16 *)*ownCorners + *(s16 *)ownCorners[1] + *(s16 *)ownCorners[2]) / 3;
        scratch->centerY = (*(s16 *)((char *)*ownCorners + 2) + *(s16 *)((char *)ownCorners[1] + 2) + *(s16 *)((char *)ownCorners[2] + 2)) / 3;
        scratch->centerZ = (*(s16 *)((char *)*ownCorners + 4) + *(s16 *)((char *)ownCorners[1] + 4) + *(s16 *)((char *)ownCorners[2] + 4)) / 3;
        for (corner = 0; corner < 3; corner++) {
            *(s16 *)((char *)scratch + corner * 8) = *(s16 *)ownCorners[corner] - scratch->centerX;
            *(s16 *)((char *)scratch + corner * 8 + 2) = *(s16 *)((char *)ownCorners[corner] + 2) - scratch->centerY;
            *(s16 *)((char *)scratch + corner * 8 + 4) = *(s16 *)((char *)ownCorners[corner] + 4) - scratch->centerZ;
        }
        PsxRotMatrixYXZ((EffectScratchVector *)((int)piece + 20), (PsxMatrix *)pieceMatrix);
        pieceMatrix->transX = scratch->centerX + piece->x;
        pieceMatrix->transY = scratch->centerY + piece->y;
        pieceMatrix->transZ = scratch->centerZ + piece->z;
        PsxCompMatrix(cameraMatrix, (char *)pieceMatrix, (PsxMatrixNode *)pieceMatrix);
        PsxSetRotMatrix(pieceMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)pieceMatrix);
        UpdateGteMatrices();
        GteLoadVertices(scratch, (TracedPoint *)((int)scratch + 8), (TracedPoint *)((int)scratch + 16));
        GteTransformTriangle();
        *ownCorners = thisMeshCorners + nextFace->aheadA;
        ownCorners[1] = thisMeshCorners + nextFace->aheadB;
        ownCorners[2] = thisMeshCorners + nextFace->aheadC;
        GteStoreFlag(transformFlag);
        if (!(transformFlag[0] & 0x60000) && piece->fade < 0x1000) {
            trianglePacket->tag = 0x7000000;
            GteStoreAverageDepth(&theDepth);
            *(int *)((char *)trianglePacket + 12) = nextFace->uv0;
            *(s16 *)((char *)trianglePacket + 20) = nextFace->uv1;
            *(s16 *)((char *)trianglePacket + 28) = nextFace->uv2;
            trianglePacket->texturePage = thisPageBits;
            if (battleResolutionMode != 2) {
                trianglePacket->u0 >>= 1;
                trianglePacket->v0 >>= 1;
                trianglePacket->u1 >>= 1;
                trianglePacket->v1 >>= 1;
                trianglePacket->u2 >>= 1;
                trianglePacket->v2 >>= 1;
            }
            colourVar = nextFace->corner3OrShade;
            colourVar = colourVar << 16 | colourVar * 256 | colourVar;
            if (piece->fade < 0x800) {
                trianglePacket->colour = colourVar | 0x24000000;
            } else {
                PsxDpqColour((ColourBytes *)&colourVar, piece->fade, (ColourBytes *)((int)trianglePacket + 4));
                *(u8 *)((char *)trianglePacket + 7) = 38;
            }
            DrawPsxPrimitive((PsxPacket *)trianglePacket);
        }
        piece += 3;
        *(int *)&nextFace += 16;
    }
    countWord = nextFace->corner0;
    *(int *)&nextFace += 4;
    quadPacket = trianglePacket;
    *ownCorners = thisMeshCorners + nextFace->corner0;
    ownCorners[1] = thisMeshCorners + nextFace->corner1;
    ownCorners[2] = thisMeshCorners + nextFace->corner2;
    ownCorners[3] = thisMeshCorners + nextFace->corner3OrShade;
    for (theI = 0; theI < countWord; theI++) {
        scratch->centerX = (*(s16 *)*ownCorners + *(s16 *)ownCorners[1] + *(s16 *)ownCorners[2] + *(s16 *)ownCorners[3]) / 4;
        scratch->centerY = (*(s16 *)((char *)*ownCorners + 2) + *(s16 *)((char *)ownCorners[1] + 2) + *(s16 *)((char *)ownCorners[2] + 2) + *(s16 *)((char *)ownCorners[3] + 2)) / 4;
        scratch->centerZ = (*(s16 *)((char *)*ownCorners + 4) + *(s16 *)((char *)ownCorners[1] + 4) + *(s16 *)((char *)ownCorners[2] + 4) + *(s16 *)((char *)ownCorners[3] + 4)) / 4;
        for (corner = 0; corner < 4; corner++) {
            *(s16 *)((char *)scratch + corner * 8) = *(s16 *)ownCorners[corner] - scratch->centerX;
            *(s16 *)((char *)scratch + corner * 8 + 2) = *(s16 *)((char *)ownCorners[corner] + 2) - scratch->centerY;
            *(s16 *)((char *)scratch + corner * 8 + 4) = *(s16 *)((char *)ownCorners[corner] + 4) - scratch->centerZ;
        }
        PsxRotMatrixYXZ((EffectScratchVector *)((int)piece + 20), (PsxMatrix *)pieceMatrix);
        pieceMatrix->transX = scratch->centerX + piece->x;
        pieceMatrix->transY = scratch->centerY + piece->y;
        pieceMatrix->transZ = scratch->centerZ + piece->z;
        PsxCompMatrix(cameraMatrix, (char *)pieceMatrix, (PsxMatrixNode *)pieceMatrix);
        PsxSetRotMatrix(pieceMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)pieceMatrix);
        UpdateGteMatrices();
        GteLoadVertices(scratch, (TracedPoint *)((int)scratch + 8), (TracedPoint *)((int)scratch + 16));
        GteTransformTriangle();
        *ownCorners = thisMeshCorners + nextFace->aheadC;
        ownCorners[1] = thisMeshCorners + nextFace->aheadD;
        ownCorners[2] = thisMeshCorners + nextFace->aheadE;
        ownCorners[3] = thisMeshCorners + nextFace->aheadF;
        GteStoreFlag(transformFlag);
        if (!(transformFlag[0] & 0x60000)) {
            GteLoadVertex3((ScratchCorners *)((int)scratch + 24));
            GteTransformVertex3();
            GteStoreAverageDepth(&theDepth);
            quadPacket->tag = 0x9000000;
            *(int *)((char *)quadPacket + 12) = nextFace->uv0;
            *(s16 *)((char *)quadPacket + 20) = nextFace->uv1;
            *(s16 *)((char *)quadPacket + 28) = nextFace->uv2;
            *(s16 *)((char *)quadPacket + 36) = nextFace->aheadA;
            quadPacket->texturePage = thisPageBits;
            if (battleResolutionMode != 2) {
                quadPacket->u0 >>= 1;
                quadPacket->v0 >>= 1;
                quadPacket->u1 >>= 1;
                quadPacket->v1 >>= 1;
                quadPacket->u2 >>= 1;
                quadPacket->v2 >>= 1;
                quadPacket->u3 >>= 1;
                quadPacket->v3 >>= 1;
            }
            colourVar = nextFace->aheadB & 0xff;
            colourVar = colourVar << 16 | colourVar * 256 | colourVar;
            if (piece->fade < 0x800) {
                quadPacket->colour = colourVar | 0x2c000000;
            } else {
                PsxDpqColour((ColourBytes *)&colourVar, piece->fade, (ColourBytes *)((int)quadPacket + 4));
                *(u8 *)((char *)quadPacket + 7) = 46;
            }
            DrawPsxPrimitive((PsxPacket *)quadPacket);
        }
        *(int *)&nextFace += 20;
        piece += 3;
    }
    return quadPacket;
}

/* WHAT IT DOES: Task that lets smoke shoot out from under the slab when it bursts on the
 *      ground.
 * HOW: Starts ten jets a frame for six frames, each near a random corner of the pit's mesh,
 *      flying outwards. The mirrored signs of the direction depend on the side the attacker is
 *      on.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the jets are started. */
/* @implements 0x0059F258 ff7 BlowTitanSmokeTask */
void BlowTitanSmokeTask(void)
{
    MovingEffectTask *theJet;
    PsxTurnMatrix *matrix;
    int cornerList;
    int i;
    EffectScratchVector *place;
    int count;
    int flag;
    EffectTask *taskUsed;
    ScratchCorners *turned;
    TitanPitCorner *corner;

    taskUsed = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        matrix = (PsxTurnMatrix *)GetScratchpad(0);
        turned = (ScratchCorners *)((int)matrix + 30);
        place = (EffectScratchVector *)((int)turned + 16);
        cornerList = (int)titanPitCorners;
        count = titanPitMesh / 8;
        PsxRotMatrixYXZ((EffectScratchVector *)titanPitAngles, (PsxMatrix *)matrix);
        matrix->transX = taskUsed->x;
        matrix->transY = taskUsed->y;
        matrix->transZ = taskUsed->z;
        PsxCompMatrix((PsxMatrix *)titanSceneMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)titanPitScale);
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        for (i = 0; i < 10; i++) {
            theJet = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTitanSmokeTask)];
            corner = (TitanPitCorner *)(cornerList + rand() % count * 8);
            place->x = corner->x + rand() % 600 + (-300);
            place->y = 0;
            place->z = corner->z + rand() % 600 + (-300);
            if (!titanSceneTurnY) {
                theJet->stepX = place->x;
                theJet->stepY = 0;
                theJet->stepZ = -place->z;
            } else {
                theJet->stepX = -place->x;
                theJet->stepY = 0;
                theJet->stepZ = place->z;
            }
            PsxRotTrans(place, (EffectScratchWork *)turned, &flag);
            theJet->x = turned->corner0X;
            theJet->y = turned->corner0Z;
            theJet->z = turned->corner1X;
            theJet->valueC = rand() % 0x2800 + 0x2800;
            theJet->stepC = -(rand() % 512 + 512);
        }
        taskUsed->frame++;
        if (taskUsed->frame >= 6) {
            taskUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that plays one jet of smoke in Titan's summon.
 * HOW: The sprite points along the direction of the jet, raised by a random angle, and is
 *      turned to the camera as far as that allows. It plays its frames once.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the smoke is drawn. */
/* @implements 0x0059F4C5 ff7 DrawTitanSmokeTask */
void DrawTitanSmokeTask(void)
{
    ScaleWork *theSize;
    PsxMatrix *tilt;
    PsxTurnMatrix *matrix;
    ShownEffectTask *jet;

    jet = (ShownEffectTask *)&effectTasks[currentEffectTask];
    titanSmokeAnimation = GetSecondOfSet(2, titanDrawings);
    titanSmokeTexture = GetSpriteOfSet(2, titanDrawings);
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    tilt = (PsxMatrix *)((int)matrix + 30);
    theSize = (ScaleWork *)((int)tilt + 30);
    BuildDirectionMatrix((PsxMatrix *)((int)jet + 12), (PsxMatrix *)matrix);
    titanSmokeAngle = jet->stepC;
    PsxRotMatrixYXZ((EffectScratchVector *)&titanSmokeAngle, tilt);
    PsxMulMatrix(matrix, tilt);
    matrix->transX = jet->x;
    matrix->transY = jet->y;
    matrix->transZ = jet->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)matrix);
    theSize->scaleZ = jet->valueC;
    theSize->scaleY = theSize->scaleZ;
    theSize->scaleX = theSize->scaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, theSize);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    titanSmokeFrame = jet->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&titanSmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        jet->frame++;
        if (titanSmokeAnimation && jet->frame >= titanSmokeAnimation->kind->frameCount) {
            jet->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that drops one clod of earth from the lifted slab.
 * HOW: Falls faster by 20 a frame and tumbles. At the ground it is thrown back up with a
 *      quarter of its speed. It ends after 15 frames. For the last 5 a fade is worked out,
 *      which the drawing does not use. The clod carries a piece of the copied ground as its
 *      texture.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the clod is moved and drawn. */
/* @implements 0x0059F677 ff7 DrawTitanClodTask */
void DrawTitanClodTask(void)
{
    PsxTurnMatrix *matrix;
    EffectScratchVector *curAngles;
    TitanClodTask *clod;
    ScaleWork *scale;
    int thisTime;

    clod = (TitanClodTask *)&effectTasks[currentEffectTask];
    curAngles = (EffectScratchVector *)GetScratchpad(0);
    matrix = (PsxTurnMatrix *)((int)curAngles + 8);
    scale = (ScaleWork *)((int)matrix + 30);
    if (!battlePaused) {
        clod->turnX += clod->turnSpeedX;
        clod->turnY += clod->turnSpeedY;
        clod->turnZ += clod->turnSpeedZ;
        clod->x += clod->speedX;
        clod->y += clod->speedY;
        if (clod->y > 0) {
            clod->y = -clod->y;
            clod->speedY = -clod->speedY >> 2;
        }
        clod->speedY += 20;
    }
    thisTime = clod->frame;
    if (thisTime < 10) {
        titanClodFlags = 128;
        titanClodFade = 0;
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(titanSolidTriangleTexture));
        SetPrimitiveSprite(11, 4, (int)GetEffectTexture(titanSolidQuadTexture));
    } else {
        thisTime -= 10;
        if (thisTime < 5) {
            titanClodFlags = 136;
            titanClodFade = thisTime * 0x800 / 5 + 0x800;
            SetPrimitiveSprite(9, 1, (int)GetEffectTexture(titanBlendedTriangleTexture));
            SetPrimitiveSprite(11, 1, (int)GetEffectTexture(titanBlendedQuadTexture));
        } else {
            clod->state = 0xffff;
            return;
        }
    }
    curAngles->x = clod->turnX * 16;
    curAngles->y = clod->turnY * 16;
    curAngles->z = clod->turnZ * 16;
    PsxRotMatrixYXZ(curAngles, (PsxMatrix *)matrix);
    scale->scaleZ = clod->size;
    scale->scaleY = scale->scaleZ;
    scale->scaleX = scale->scaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, scale);
    matrix->transX = clod->x;
    matrix->transY = clod->y;
    matrix->transZ = clod->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    UpdateGteMatrices();
    battlePacketPointer = (PsxTexturedPacket *)DrawTitanMesh((TitanMeshRequest *)titanClodRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    if (!battlePaused) {
        clod->frame++;
    }
}

/* WHAT IT DOES: Moves the enemies along with the slab they stand on.
 * HOW: Takes the place an enemy had at the start into the scene, 5000 before the edge the slab
 *      turns about, lets it slide 100 a frame towards that edge, turns it with the slab and
 *      takes it back into the battle. One that has slid past the edge stays where it is. The
 *      enemy's body leans with the slab.
 * Entry: the angles of the slab, the number of frames the enemies have slid.
 * Exit: nothing; places and turns of the enemies are set. */
/* @implements 0x0059F958 ff7 TiltTitanTargets */
void TiltTitanTargets(EffectScratchVector *angles, int slideFrames)
{
    PsxMatrix *slabMatrix;
    EffectScratchWork *sceneInverse;
    int slot;
    PointWork *curPlace;

    sceneInverse = (EffectScratchWork *)GetScratchpad(192);
    slabMatrix = (PsxMatrix *)((int)sceneInverse + 30);
    curPlace = (PointWork *)((int)slabMatrix + 30);
    PsxTransposeMatrix((int)titanSceneMatrix, (PsxTurnMatrix *)sceneInverse);
    PsxRotMatrixYXZ(angles, slabMatrix);
    for (slot = 4; slot < 10; slot++) {
        if (titanLiftedMask & 1 << slot) {
            curPlace->x = titanEnemyPlaces[slot].x - titanSceneX;
            curPlace->y = titanEnemyPlaces[slot].y - titanSceneY;
            curPlace->z = titanEnemyPlaces[slot].z - titanSceneZ;
            PsxApplyMatrixSV((PsxMatrix *)sceneInverse, (EffectScratchVector *)curPlace, curPlace);
            curPlace->z += slideFrames * 100 - 0x1388;
            if (curPlace->z < 0) {
                PsxApplyMatrixSV(slabMatrix, (EffectScratchVector *)curPlace, curPlace);
                curPlace->z += 0x1388;
                PsxApplyMatrixSV((PsxMatrix *)titanSceneMatrix, (EffectScratchVector *)curPlace, curPlace);
                battleActorStates[slot].x = curPlace->x + titanSceneX;
                battleActorStates[slot].y = curPlace->y + titanSceneY;
                battleActorStates[slot].z = curPlace->z + titanSceneZ;
            }
            battleActorStates[slot].turnX = -angles->x;
        }
    }
}

/* WHAT IT DOES: Task that lets dust rise along the edge of the slab when it comes loose.
 * HOW: Starts 30 puffs, each at a random corner of the pit's mesh, and ends at once.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the puffs are started. */
/* @implements 0x0059FB10 ff7 RaiseTitanSlabDustTask */
void RaiseTitanSlabDustTask(void)
{
    ShownEffectTask *thePuff;
    EffectScratchWork *matrix;
    int curI;
    int cornerList;
    int *curFlag;
    EffectTask *task;
    ScratchCorners *place;
    int count;

    task = &effectTasks[currentEffectTask];
    matrix = (EffectScratchWork *)GetScratchpad(0);
    place = (ScratchCorners *)((int)matrix + 30);
    curFlag = (int *)((int)place + 16);
    count = titanPitMesh / 8;
    cornerList = (int)titanPitCorners;
    titanSlabDustX = task->x;
    titanSlabDustY = task->y;
    titanSlabDustZ = task->z;
    PsxCompMatrix((PsxMatrix *)titanSceneMatrix, titanSlabDustMatrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    for (curI = 0; curI < 30; curI++) {
        thePuff = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawTitanDustTask)];
        PsxRotTrans((EffectScratchVector *)(cornerList + rand() % count * 8), (EffectScratchWork *)place, curFlag);
        thePuff->x = place->corner0X;
        thePuff->y = place->corner0Z;
        thePuff->z = place->corner1X;
        thePuff->valueC = rand() % 0x1000 + 0x2000;
    }
    task->state = 0xffff;
}

/* WHAT IT DOES: Works out how the triangles of the ground fly when Titan breaks through.
 * HOW: Each flies along the normal of its bulging triangle, with a speed of 200, and gets
 *      random turning speeds.
 * Entry: nothing.
 * Exit: nothing; the list of the pieces is set. */
/* @implements 0x0059FC64 ff7 PrepareTitanGroundPieces */
void PrepareTitanGroundPieces(void)
{
    TitanGroundPiece *onePiece;
    EffectScratchWork *normal;
    int i;
    TitanGroundTriangle *face;
    int unused;
    int thisFaceCount;
    PsxShortVector *corner2;
    int corners;
    PsxShortVector *theCorner1;
    PsxShortVector *corner0;

    normal = (EffectScratchWork *)GetScratchpad(0);
    corners = (int)titanBulgeCorners;
    face = (TitanGroundTriangle *)((int)titanGroundCorners + titanGroundMesh / 4 * 4);
    onePiece = (TitanGroundPiece *)&titanGroundPieces[0].fade;
    thisFaceCount = face->corner0;
    *(int *)&face += 4;
    for (i = 0; i < thisFaceCount; i++) {
        onePiece->z = 0;
        onePiece->y = 0;
        onePiece->x = 0;
        corner0 = (PsxShortVector *)(corners + face->corner0);
        theCorner1 = (PsxShortVector *)(corners + face->corner1);
        corner2 = (PsxShortVector *)(corners + face->corner2);
        normal->x = theCorner1->x - corner0->x;
        normal->y = theCorner1->y - corner0->y;
        normal->z = theCorner1->z - corner0->z;
        normal->secondX = corner2->x - theCorner1->x;
        normal->secondY = corner2->y - theCorner1->y;
        normal->secondZ = corner2->z - theCorner1->z;
        PsxOuterProduct0(normal, (EffectScratchWork *)((int)normal + 16), (EffectScratchWork *)((int)normal + 32));
        while (normal->thirdX < -0x4000 || (normal->thirdX > 0x4000 || (normal->thirdY < -0x4000 || (normal->thirdY > 0x4000 || (normal->thirdZ < -0x4000 || normal->thirdZ > 0x4000))))) {
            *(int *)((char *)normal + 32) >>= 1;
            normal->thirdY >>= 1;
            normal->thirdZ >>= 1;
        }
        PsxVectorNormal((EffectScratchWork *)((int)normal + 32), (EffectScratchWork *)((int)normal + 32));
        onePiece->speedX = -normal->thirdX * 200 >> 12;
        onePiece->speedY = -normal->thirdY * 200 >> 12;
        onePiece->speedZ = -normal->thirdZ * 200 >> 12;
        onePiece->fade = 0;
        onePiece->turnZ = 0;
        onePiece->turnY = 0;
        onePiece->turnX = 0;
        onePiece->turnSpeedX = rand() & 0xff;
        onePiece->turnSpeedY = rand() & 0xff;
        onePiece->turnSpeedZ = rand() & 0xff;
        onePiece++;
        face += 2;
    }
}

/* WHAT IT DOES: Works out how the faces of the slab fly when it bursts.
 * HOW: Each flies away from the middle of the slab, by a thirty-second part of its first
 *      corner's distance for a triangle and a sixteenth part for a quad, with a random speed
 *      downwards of 10 to 199, and gets random turning speeds.
 * Entry: nothing.
 * Exit: nothing; the list of the pieces is set. */
/* @implements 0x0059FEF0 ff7 PrepareTitanSlabPieces */
void PrepareTitanSlabPieces(void)
{
    TitanSlabPiece *thePiece;
    int i;
    s16 *faceWords;
    int count;
    int corners;
    TitanSlabCorner *corner;

    corners = (int)titanSlabCorners;
    faceWords = (s16 *)(corners + titanSlabMesh);
    thePiece = (TitanSlabPiece *)&titanSlabPieces[0].fade;
    count = *faceWords;
    faceWords += 2;
    for (i = 0; i < count; i++) {
        corner = (TitanSlabCorner *)(corners + *faceWords);
        thePiece->z = 0;
        thePiece->y = 0;
        thePiece->x = 0;
        thePiece->speedX = corner->x >> 5;
        thePiece->speedY = rand() % 190 + 10;
        thePiece->speedZ = corner->z >> 5;
        thePiece->turnZ = 0;
        thePiece->turnY = 0;
        thePiece->turnX = 0;
        thePiece->turnSpeedX = rand() & 0xff;
        thePiece->turnSpeedY = rand() & 0xff;
        thePiece->turnSpeedZ = rand() & 0xff;
        thePiece->fade = 0;
        thePiece++;
        faceWords += 8;
    }
    count = *faceWords;
    faceWords += 2;
    for (i = 0; i < count; i++) {
        corner = (TitanSlabCorner *)(corners + *faceWords);
        thePiece->z = 0;
        thePiece->y = 0;
        thePiece->x = 0;
        thePiece->speedX = corner->x >> 4;
        thePiece->speedY = rand() % 190 + 10;
        thePiece->speedZ = corner->z >> 4;
        thePiece->turnZ = 0;
        thePiece->turnY = 0;
        thePiece->turnX = 0;
        thePiece->turnSpeedX = rand() & 0xff;
        thePiece->turnSpeedY = rand() & 0xff;
        thePiece->turnSpeedZ = rand() & 0xff;
        thePiece->fade = 0;
        thePiece++;
        faceWords += 10;
    }
}
