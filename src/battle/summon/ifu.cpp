#include "game.h"

/* WHAT IT DOES: Loads the models, pictures and sounds of the summon Ifrit.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 23 files of the folder SUMMON/IFU with keep kind 0 and then for the sounds.
 * Entry: nothing.
 * Exit: the set of the summon is loaded. */
/* @implements 0x00592690 ff7 LoadIfritSummonFiles */
void LoadIfritSummonFiles(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !ifritSet) {
        myDrawingCount = 23;
        drawings = ifritFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SUMMON/IFU", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&ifritSet, (void *)resourcePart);
        LoadSoundSets(ifritSounds);
    }
}

/* WHAT IT DOES: Starts the summon Ifrit.
 * HOW: Takes a fresh copy of the mesh that changes its shape, because the effect moves its
 *      corners. Then sets the turns, places and matrices of the scene, loads the files and
 *      starts the scene.
 * Entry: the mask of the targets and the actor that summons.
 * Exit: 0 always. */
/* @implements 0x00592731 ff7 StartIfritSummon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartIfritSummon(int targets, int summoner)
{
    memcpy(ifritFlameMesh, (const void *)ifritFlameMeshOriginal, 0x1308);
    ifritSceneRoll = 0;
    ifritSceneYaw = ifritSceneRoll;
    ifritScenePitch = ifritSceneYaw;
    memset(&ifritRushMatrix, 0, 30);
    ifritRushScaleZ = 0xfd00;
    ifritRushMatrix = ifritRushScaleZ;
    ifritRushScaleY = 768;
    ifritRushY = -1000;
    ifritZ = 0;
    ifritY = ifritZ;
    ifritX = ifritY;
    ifritGatheringSizeY = 0x400;
    ifritGatheringSizeX = ifritGatheringSizeY;
    ifritGatheringSizeZ = 256;
    ifritGatheringPitch = 256;
    ifritGatheringYaw = 0x800;
    ifritGatheringRoll = 0;
    memset(&ifritGatheringMatrix, 0, 30);
    ifritGatheringScaleZ = 0x400;
    ifritGatheringScaleY = ifritGatheringScaleZ;
    ifritGatheringMatrix = ifritGatheringScaleY;
    ifritGatheringX = 0;
    ifritGatheringY = -0x9c4;
    ifritGatheringZ = 0x5dc;
    LoadIfritSummonFiles();
    SetUpIfritScene(targets, summoner);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the scene of Ifrit before the targets and starts its tasks.
 * HOW: The middle of the scene is on the ground, 5000 units from the middle of the targets
 *      towards the summoner. The scene is turned by half a turn when the summoner stands on the
 *      far side. One of two camera scripts is taken by chance. The backdrop of the stage is
 *      hidden.
 * Entry: the mask of the targets and the actor that summons.
 * Exit: nothing. */
/* @implements 0x0059286E ff7 SetUpIfritScene */
void SetUpIfritScene(int targets, int summoner)
{
    PointWork *centre;

    centre = (PointWork *)GetScratchpad(0);
    ifritSceneY = 0;
    ifritSceneX = ifritSceneY;
    GetTargetsCentre(ifritTargets = targets, centre);
    if (centre->z < battleActorStates[summoner].z) {
        ifritSceneZ = centre->z + 0x1388;
        ifritSceneYaw = 0x800;
    } else {
        ifritSceneZ = centre->z - 0x1388;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&ifritScenePitch, (PsxMatrix *)ifritSceneMatrix);
    StartEffectTask((int)RunIfritSummon);
    if (rand() & 0x100) {
        StartIfritCameraScript((int)ifritCameraScriptA, (int)ifritSceneMatrix, summoner);
    } else {
        StartIfritCameraScript((int)ifritCameraScriptB, (int)ifritSceneMatrix, summoner);
    }
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that leads the camera through the summon Ifrit.
 * HOW: Gives the new task its script, the matrix of the scene and the actor that is used when
 *      the script names none.
 * Entry: the script, the matrix its places are turned by, and the actor.
 * Exit: nothing. */
/* @implements 0x00592966 ff7 StartIfritCameraScript */
void StartIfritCameraScript(int scriptArg, int sceneMatrix, int summoner)
{
    ScriptedEffectTask *cameraTask;

    cameraTask = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunIfritCameraScript)];
    cameraTask->script = (s16 *)scriptArg;
    cameraTask->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    cameraTask->actorOrPage = summoner;
}

/* WHAT IT DOES: Leads the camera through the summon Ifrit: moves its eye and the point it looks
 *      at as a script tells.
 * HOW: Eye and point looked at are two tracks, each with a command and the frames it still
 *      lasts. When one of them has run out, commands are read until both are busy again; bit
 *      0x40 of a command means the eye. 0 waits, 1 sets a place, 2 moves in a straight line, 3
 *      moves and lets the distance to the other track change evenly, 4 moves with a steady
 *      acceleration, 5 moves with a softened start or end, 6 ties the track to an actor or one
 *      of its bones, 7 unties it, 8 sets the distance of the projection, 9 leaves the camera
 *      alone for a time. Any other command ends the task. Then both tracks go one step on, and
 *      the places are turned by the scene's matrix and given to the camera. Without a matrix
 *      they are copied as they are. While the battle is paused nothing moves, but the camera is
 *      still set.
 * Entry: none; reads the running effect task. Its field for the texture page holds the actor
 *        that is used when command 6 gives actor 0.
 * Exit: the eye of the camera and the point it looks at are set. */
/* @implements 0x005929A6 ff7 RunIfritCameraScript */
void RunIfritCameraScript(void)
{
    s16 opcode;
    int curUnused[66];
    PsxShortVector *targetPoint;
    int notUsed;
    EffectScratchVector *vectorHeld;
    int track;
    int projectionFlags;
    ScriptedEffectTask *cameraTask;
    EffectScratchWork *rotated;
    int eased;

    cameraTask = (ScriptedEffectTask *)&effectTasks[currentEffectTask];
    vectorHeld = (EffectScratchVector *)GetScratchpad(0);
    targetPoint = (PsxShortVector *)((int)vectorHeld + 8);
    rotated = (EffectScratchWork *)((int)targetPoint + 8);
    if (!battlePaused) {
        if (!cameraTask->frame) {
            ifritEyeFrames = 0;
            ifritTargetFrames = 0;
            ifritEyeActor = 0xffff;
            ifritTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!ifritEyeFrames || !ifritTargetFrames) {
            opcode = *cameraTask->script;
            cameraTask->script++;
            if (opcode & 0x40) {
                ifritCameraTrack = (IfritCameraTrack *)&ifritEyeTrack;
                ifritOtherTrack = (IfritCameraTrack *)&ifritTargetTrack;
            } else {
                ifritCameraTrack = (IfritCameraTrack *)&ifritTargetTrack;
                ifritOtherTrack = (IfritCameraTrack *)&ifritEyeTrack;
            }
            ifritCameraTrack->command = opcode & ~0xc0;
            switch ((u32)ifritCameraTrack->command) {
            case 0:
                ifritCameraTrack->framesLeft = ReadIfritCameraLength((int *)((int)cameraTask + 12));
                break;
            case 1:
                ifritCameraTrack->x = *cameraTask->script;
                cameraTask->script++;
                ifritCameraTrack->y = *cameraTask->script;
                cameraTask->script++;
                ifritCameraTrack->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                ifritCameraTrack->framesLeft = ReadIfritCameraLength((int *)((int)cameraTask + 12));
                ifritCameraTrack->stepX = (*cameraTask->script - ifritCameraTrack->x) / ifritCameraTrack->framesLeft;
                cameraTask->script++;
                ifritCameraTrack->stepY = (*cameraTask->script - ifritCameraTrack->y) / ifritCameraTrack->framesLeft;
                cameraTask->script++;
                ifritCameraTrack->stepZ = (*cameraTask->script - ifritCameraTrack->z) / ifritCameraTrack->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                vectorHeld->x = ifritOtherTrack->x - ifritCameraTrack->x;
                vectorHeld->y = ifritOtherTrack->y - ifritCameraTrack->y;
                vectorHeld->z = ifritOtherTrack->z - ifritCameraTrack->z;
                ifritCameraTrack->distance = PsxSquareRoot0(vectorHeld->x * vectorHeld->x + vectorHeld->y * vectorHeld->y + vectorHeld->z * vectorHeld->z);
                *(Block8 *)((char *)ifritCameraTrack + 24) = *(Block8 *)((char *)ifritCameraTrack + 16);
                ifritCameraTrack->framesLeft = ReadIfritCameraLength((int *)((int)cameraTask + 12));
                vectorHeld->x = *cameraTask->script;
                cameraTask->script++;
                vectorHeld->y = *cameraTask->script;
                cameraTask->script++;
                vectorHeld->z = *cameraTask->script;
                cameraTask->script++;
                ifritCameraTrack->stepX = (vectorHeld->x - ifritCameraTrack->x) / ifritCameraTrack->framesLeft;
                ifritCameraTrack->stepY = (vectorHeld->y - ifritCameraTrack->y) / ifritCameraTrack->framesLeft;
                ifritCameraTrack->stepZ = (vectorHeld->z - ifritCameraTrack->z) / ifritCameraTrack->framesLeft;
                switch (ifritOtherTrack->command) {
                case 2:
                    targetPoint->x = ifritOtherTrack->x + ifritOtherTrack->stepX * ifritOtherTrack->framesLeft;
                    targetPoint->y = ifritOtherTrack->y + ifritOtherTrack->stepY * ifritOtherTrack->framesLeft;
                    targetPoint->z = ifritOtherTrack->z + ifritOtherTrack->stepZ * ifritOtherTrack->framesLeft;
                    break;
                default:
                    targetPoint->x = ifritOtherTrack->x;
                    targetPoint->y = ifritOtherTrack->y;
                    targetPoint->z = ifritOtherTrack->z;
                }
                vectorHeld->x -= targetPoint->x;
                vectorHeld->y -= targetPoint->y;
                vectorHeld->z -= targetPoint->z;
                ifritCameraTrack->distanceStep = (PsxSquareRoot0(vectorHeld->x * vectorHeld->x + vectorHeld->y * vectorHeld->y + vectorHeld->z * vectorHeld->z) - ifritCameraTrack->distance) / ifritCameraTrack->framesLeft;
                break;
            case 4:
                ifritCameraTrack->framesLeft = ReadIfritCameraLength((int *)((int)cameraTask + 12));
                vectorHeld->x = *cameraTask->script - ifritCameraTrack->x;
                cameraTask->script++;
                vectorHeld->y = *cameraTask->script - ifritCameraTrack->y;
                cameraTask->script++;
                vectorHeld->z = *cameraTask->script - ifritCameraTrack->z;
                cameraTask->script++;
                ifritCameraTrack->baseX = (vectorHeld->x - ifritCameraTrack->stepX * ifritCameraTrack->framesLeft) * 2 / (ifritCameraTrack->framesLeft * ifritCameraTrack->framesLeft);
                ifritCameraTrack->baseY = (vectorHeld->y - ifritCameraTrack->stepY * ifritCameraTrack->framesLeft) * 2 / (ifritCameraTrack->framesLeft * ifritCameraTrack->framesLeft);
                ifritCameraTrack->baseZ = (vectorHeld->z - ifritCameraTrack->stepZ * ifritCameraTrack->framesLeft) * 2 / (ifritCameraTrack->framesLeft * ifritCameraTrack->framesLeft);
                break;
            case 5:
                ifritCameraTrack->framesLeft = ReadIfritCameraLength((int *)((int)cameraTask + 12));
                ifritCameraTrack->easeStrength = *cameraTask->script;
                cameraTask->script++;
                ifritCameraTrack->distance = 0;
                ifritCameraTrack->distanceStep = 0x1000 / ifritCameraTrack->framesLeft;
                ifritCameraTrack->baseX = ifritCameraTrack->x;
                ifritCameraTrack->baseY = ifritCameraTrack->y;
                ifritCameraTrack->baseZ = ifritCameraTrack->z;
                ifritCameraTrack->stepX = *cameraTask->script - ifritCameraTrack->x;
                cameraTask->script++;
                ifritCameraTrack->stepY = *cameraTask->script - ifritCameraTrack->y;
                cameraTask->script++;
                ifritCameraTrack->stepZ = *cameraTask->script - ifritCameraTrack->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(ifritCameraTrack->actor = *cameraTask->script++)) {
                    ifritCameraTrack->actor = cameraTask->actorOrPage;
                }
                ifritCameraTrack->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                ifritCameraTrack->actor = 0xffff;
                break;
            case 9:
                ifritCameraTrack->framesLeft = ReadIfritCameraLength((int *)((int)cameraTask + 12));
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
        ifritCameraTrack = (IfritCameraTrack *)&ifritEyeTrack;
        ifritOtherTrack = (IfritCameraTrack *)&ifritTargetTrack;
        for (track = 0; track < 2; track++) {
            switch ((u32)ifritCameraTrack->command) {
            case 0:
                break;
            case 4:
                ifritCameraTrack->stepX += ifritCameraTrack->baseX;
                ifritCameraTrack->stepY += ifritCameraTrack->baseY;
                ifritCameraTrack->stepZ += ifritCameraTrack->baseZ;
            case 2:
                ifritCameraTrack->x += ifritCameraTrack->stepX;
                ifritCameraTrack->y += ifritCameraTrack->stepY;
                ifritCameraTrack->z += ifritCameraTrack->stepZ;
                break;
            case 3:
                ifritCameraTrack->baseX += ifritCameraTrack->stepX;
                ifritCameraTrack->baseY += ifritCameraTrack->stepY;
                ifritCameraTrack->baseZ += ifritCameraTrack->stepZ;
                ifritCameraTrack->distance += ifritCameraTrack->distanceStep;
                rotated->x = ifritOtherTrack->x - ifritCameraTrack->baseX;
                rotated->y = ifritOtherTrack->y - ifritCameraTrack->baseY;
                rotated->z = ifritOtherTrack->z - ifritCameraTrack->baseZ;
                PsxVectorNormalS(rotated, vectorHeld);
                ifritCameraTrack->x = ifritOtherTrack->x - (vectorHeld->x * ifritCameraTrack->distance >> 12);
                ifritCameraTrack->y = ifritOtherTrack->y - (vectorHeld->y * ifritCameraTrack->distance >> 12);
                ifritCameraTrack->z = ifritOtherTrack->z - (vectorHeld->z * ifritCameraTrack->distance >> 12);
                break;
            case 5:
                ifritCameraTrack->distance += ifritCameraTrack->distanceStep;
                eased = ifritCameraTrack->distance;
                eased = EaseIfritCamera(eased, ifritCameraTrack->easeStrength);
                ifritCameraTrack->x = ifritCameraTrack->baseX + (ifritCameraTrack->stepX * eased >> 12);
                ifritCameraTrack->y = ifritCameraTrack->baseY + (ifritCameraTrack->stepY * eased >> 12);
                ifritCameraTrack->z = ifritCameraTrack->baseZ + (ifritCameraTrack->stepZ * eased >> 12);
            }
            ifritCameraTrack->framesLeft--;
            ifritCameraTrack = (IfritCameraTrack *)&ifritTargetTrack;
            ifritOtherTrack = (IfritCameraTrack *)&ifritEyeTrack;
        }
    }
    if (cameraTask->parentMatrix) {
        if (ifritEyeTrack != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (ifritEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&ifritEyePoint, rotated, &projectionFlags);
                cameraEyeX = rotated->x;
                cameraEyeY = rotated->y;
                cameraEyeZ = rotated->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&ifritEyePoint, rotated);
                if (ifritEyeBone != -1) {
                    GetActorBonePosition(ifritEyeActor, ifritEyeBone, (PointWork *)vectorHeld);
                } else {
                    vectorHeld->x = battleActorStates[ifritEyeActor].x;
                    vectorHeld->y = battleActorStates[ifritEyeActor].y;
                    vectorHeld->z = battleActorStates[ifritEyeActor].z;
                }
                cameraEyeX = rotated->x + vectorHeld->x;
                cameraEyeY = rotated->y + vectorHeld->y;
                cameraEyeZ = rotated->z + vectorHeld->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (ifritTargetTrack != 9) {
            if (ifritTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&ifritTargetPoint, rotated, &projectionFlags);
                cameraTargetX = rotated->x;
                cameraTargetY = rotated->y;
                cameraTargetZ = rotated->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&ifritTargetPoint, rotated);
                if (ifritTargetBone != -1) {
                    GetActorBonePosition(ifritTargetActor, ifritTargetBone, (PointWork *)vectorHeld);
                } else {
                    vectorHeld->x = battleActorStates[ifritTargetActor].x;
                    vectorHeld->y = battleActorStates[ifritTargetActor].y;
                    vectorHeld->z = battleActorStates[ifritTargetActor].z;
                }
                cameraTargetX = rotated->x + vectorHeld->x;
                cameraTargetY = rotated->y + vectorHeld->y;
                cameraTargetZ = rotated->z + vectorHeld->z;
            }
        }
    } else {
        if (ifritEyeTrack != 9) {
            *(int *)&cameraEyeX = ifritEyePoint;
            *(int *)&cameraEyeZ = ifritEyePointZ;
        }
        if (ifritTargetTrack != 9) {
            *(int *)&cameraTargetX = ifritTargetPoint;
            *(int *)&cameraTargetZ = ifritTargetPointZ;
        }
    }
}

/* WHAT IT DOES: Reads how many frames a command of Ifrit's camera script lasts.
 * HOW: A number below 0 stands for a value from a list, taken with the number without its sign.
 * Entry: where the pointer to the script is kept.
 * Exit: the number of frames; the pointer stands behind the word. */
/* @implements 0x005938EC ff7 ReadIfritCameraLength */
s16 ReadIfritCameraLength(int *scriptPointer)
{
    int length;

    length = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (length < 0) {
        length = ifritCameraLengths[-length];
    }
    return length;
}

/* WHAT IT DOES: Softens the start or the end of a movement of Ifrit's camera.
 * HOW: Puts the progress through a quarter of a sine wave as many times as the high byte of the
 *      strength says: from the end when the strength is below 0, so that the start is soft, and
 *      from the start otherwise, so that the end is soft. The low byte then mixes this with the
 *      even progress.
 * Entry: the progress from 0 to 0x1000 and the strength.
 * Exit: the softened progress. */
/* @implements 0x00593926 ff7 EaseIfritCamera */
int EaseIfritCamera(int progress, int strength)
{
    int evenProgress;
    int thisRounds;
    int round;

    evenProgress = progress;
    if (strength > 0) {
        thisRounds = strength >> 8;
        for (round = 0; round < thisRounds; round++) {
            progress = PsxSin(progress / 4);
        }
    } else {
        strength = -strength;
        thisRounds = strength >> 8;
        progress = 0x1000 - progress;
        for (round = 0; round < thisRounds; round++) {
            progress = PsxSin(progress / 4);
        }
        progress = 0x1000 - progress;
    }
    thisRounds = (strength & 0xff) + 1;
    progress = progress * thisRounds + evenProgress * (256 - thisRounds) >> 8;
    return progress;
}

/* WHAT IT DOES: Leads the whole scene of the summon Ifrit: starts each part on its frame.
 * HOW: The stage goes dark red in 4 frames. Then the opening flame starts with the first sound.
 *      On frame 14 Ifrit appears and starts to move, with a column of fire and turning flames.
 *      From frame 44 five flames start round him, from frame 115 two sparks a frame come out of
 *      his bone 5, on frame 144 the fire gathers, on frame 162 it runs at the targets, on frame
 *      182 pillars of fire start, and on frame 197 the targets show the hit while the picture
 *      of the screen waves. Frame 212 brings the stage back, frees the three copies of the
 *      screen and the sounds, and ends the task. Nothing moves while the battle is paused, but
 *      the matrix of the scene is still worked out for the other tasks.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00593A05 ff7 RunIfritSummon */
void RunIfritSummon(void)
{
    MovingEffectTask *newTask;
    int index;
    ImpactRecord *message;
    EffectTask *sceneTask;
    int time;

    sceneTask = &effectTasks[currentEffectTask];
    if (!(ifritSceneWorkReady & 1)) {
        ifritSceneWorkReady |= 1;
        ifritSceneWork = (PsxTurnMatrix *)GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, ifritSceneMatrix, (PsxMatrixNode *)ifritSceneView);
    if (battlePaused) {
    } else {
        time = sceneTask->frame;
        if (time < 4) {
            if (!time) {
                FadeStageBrightness(0x400, 4);
                stageColourRed = 128;
                stageColourGreen = 0;
                stageColourBlue = 0;
            }
        } else {
            time -= 4;
            if (time < 10) {
                if (!time) {
                    StartEffectTask((int)RunIfritOpeningFlame);
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                time -= 10;
                if (time < 10) {
                    if (!time) {
                        message = NewEffectMessage(1);
                        message->x = ifritSceneX;
                        message->y = ifritSceneY;
                        message->z = ifritSceneZ;
                        message->angle = ifritSceneYaw ^ 0x800;
                        StartEffectTask((int)RunIfritFireColumn);
                        StartEffectTask((int)RunIfritTurningFlames);
                        StartEffectTask((int)MoveIfrit);
                    }
                } else {
                    time -= 10;
                    if (time < 20) {
                    } else {
                        time -= 20;
                        if (time < 50) {
                            if (!time) {
                                PlayEffectSound(34, 64, 1);
                            }
                            if (time < 5) {
                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIfritFlameRing)];
                                newTask->x = 0;
                                newTask->y = rand() % 1000 - 0xdac;
                                newTask->z = 0;
                                newTask->stepX = 0;
                                newTask->stepY = rand() & 0xfff;
                                newTask->stepZ = 0;
                                newTask->valueC = rand() % 128 + 384;
                            }
                        } else {
                            time -= 50;
                            if (time < 21) {
                                if (!time) {
                                    PlayEffectSound(34, 64, 2);
                                    UnloadSoundEffect(428, 0);
                                    UnloadSoundEffect(429, 0);
                                    UnloadSoundEffect(430, 0);
                                }
                            } else {
                                time -= 21;
                                if (time < 29) {
                                    GetActorBoneMatrix(3, 5, (PsxTurnMatrix *)ifritBoneMatrix);
                                    MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)ifritBoneMatrix, ifritSceneWork);
                                    PsxSetRotMatrix(ifritSceneWork);
                                    PsxSetTransMatrix((PsxMatrixNode *)ifritSceneWork);
                                    PsxRotTrans((EffectScratchVector *)ifritSparkOrigin, (EffectScratchWork *)((int)ifritSceneWork + 30), (int *)((int)ifritSceneWork + 48));
                                    for (index = 0; index < 2; index++) {
                                        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIfritBreathSpark)];
                                        newTask->x = ifritSceneWork->pointX;
                                        newTask->y = ifritSceneWork->pointY;
                                        newTask->z = ifritSceneWork->pointZ;
                                        newTask->stepX = ifritSparkSpeeds[index].x + rand() % 10 + (-5);
                                        newTask->stepY = ifritSparkSpeeds[index].y + rand() % 10 + (-5);
                                        newTask->stepZ = ifritSparkSpeeds[index].z + rand() % 10 + (-5);
                                        newTask->valueC = rand() % 512 + 512;
                                    }
                                } else {
                                    time -= 29;
                                    if (time < 18) {
                                        if (!time) {
                                            StartEffectTask((int)RunIfritGatheringFire);
                                        }
                                    } else {
                                        time -= 18;
                                        if (time < 20) {
                                            if (!time) {
                                                StartEffectTask((int)RunIfritFireRush);
                                            }
                                            if (!time) {
                                                PlayEffectSound(34, 64, 3);
                                                UnloadSoundEffect(431, 1);
                                                UnloadSoundEffect(432, 1);
                                                UnloadSoundEffect(433, 1);
                                            }
                                        } else {
                                            time -= 20;
                                            if (time < 15) {
                                                if (!time) {
                                                    StartEffectTask((int)RunIfritFirePillars);
                                                    message = NewEffectMessage(2);
                                                }
                                            } else {
                                                time -= 15;
                                                if (time < 15) {
                                                    if (!time) {
                                                        for (index = 0; index < 10; index++) {
                                                            if (ifritTargets & 1 << index) {
                                                                ShowTargetHit(index);
                                                            }
                                                        }
                                                        StartEffectTask((int)RunIfritScreenWave);
                                                    }
                                                } else {
                                                    FadeStageBrightness(0, 4);
                                                    stageHideFlags = 0;
                                                    sceneTask->state = 0xffff;
                                                    if (ifritLeftCopySlot >= 0) {
                                                        ReleaseEffectTexture(ifritLeftCopySlot);
                                                        ifritLeftCopySlot = -1;
                                                    }
                                                    if (ifritUpperCopySlot >= 0) {
                                                        ReleaseEffectTexture(ifritUpperCopySlot);
                                                        ifritUpperCopySlot = -1;
                                                    }
                                                    if (ifritLowerCopySlot >= 0) {
                                                        ReleaseEffectTexture(ifritLowerCopySlot);
                                                        ifritLowerCopySlot = -1;
                                                    }
                                                    UnloadSoundEffect(434, 2);
                                                    UnloadSoundEffect(435, 2);
                                                    UnloadSoundEffect(436, 2);
                                                    UnloadSoundEffect(437, 3);
                                                    UnloadSoundEffect(438, 3);
                                                    UnloadSoundEffect(439, 3);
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

/* WHAT IT DOES: Draws the flame at the start of the summon Ifrit: a mesh that changes its shape
 *      and a model around it.
 * HOW: Both grow from nothing in 10 frames and stay for 30. Every fourth frame of the first 36
 *      the next of nine shapes is taken, and the 202 corners of the mesh go a quarter of the
 *      way to it in each frame. The shape is not updated while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00594022 ff7 RunIfritOpeningFlame */
void RunIfritOpeningFlame(void)
{
    IfritFlameCorner *oneCorner;
    EffectScratchWork *thisMatrix;
    IfritFlameShapeCorner *shape;
    int index;
    EffectTask *flame;
    int time;

    flame = &effectTasks[currentEffectTask];
    thisMatrix = (EffectScratchWork *)GetScratchpad(0);
    time = flame->frame;
    if (time < 10) {
        ifritFlameScaleZ = (time << 12) / 10;
        ifritFlameScaleY = ifritFlameScaleZ;
        ifritFlameScaleX = ifritFlameScaleY;
    } else {
        time -= 10;
        if (time < 30) {
            ifritFlameScaleZ = 0x1000;
            ifritFlameScaleY = ifritFlameScaleZ;
            ifritFlameScaleX = ifritFlameScaleY;
        } else {
            flame->state = 0xffff;
            return;
        }
    }
    PsxCompMatrix((PsxMatrix *)ifritSceneMatrix, (char *)&ifritFlameScaleX, (PsxMatrixNode *)thisMatrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)thisMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisMatrix);
    ifritFlameModelRequest = GetDrawingOfSet(0, ifritSet);
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(19, ifritSet));
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(20, ifritSet));
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(21, ifritSet));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(22, ifritSet));
    battlePacketPointer = (PsxTexturedPacket *)DrawIfritMesh((IfritMeshRequest *)ifritFlameMeshRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&ifritFlameModelRequest, battleOrderingTable + 0x406c, 0, battlePacketPointer);
    if (!battlePaused) {
        time = flame->frame;
        if (time < 36) {
            if (!(time % 4)) {
                shape = (IfritFlameShapeCorner *)ifritFlameShapes[time / 4];
                oneCorner = (IfritFlameCorner *)ifritFlameCorners;
                for (index = 0; index < 202; index++) {
                    ifritFlameCornerSteps[index].x = (shape->x - oneCorner->x) / 4;
                    ifritFlameCornerSteps[index].y = (shape->y - oneCorner->y) / 4;
                    ifritFlameCornerSteps[index].z = (shape->z - oneCorner->z) / 4;
                    shape++;
                    oneCorner++;
                }
            }
            oneCorner = (IfritFlameCorner *)ifritFlameCorners;
            for (index = 0; index < 202; index++) {
                oneCorner->x += ifritFlameCornerSteps[index].x;
                oneCorner->y += ifritFlameCornerSteps[index].y;
                oneCorner->z += ifritFlameCornerSteps[index].z;
                oneCorner++;
            }
        }
        flame->frame++;
    }
}

/* WHAT IT DOES: Draws a model of the summon Ifrit face by face as PSX primitives.
 * HOW: The corners stand behind the size word of the model, the faces behind the corners. There
 *      are four lists, each with its count in front: textured triangles, textured quads, shaded
 *      triangles, shaded quads. A face outside the screen is left out, and one that looks away
 *      too, unless flag 0x20 is set. With flag 0x80 a textured face has a brightness of its
 *      own; the fade takes the colours to the far colour. Flag 8 makes the faces see-through.
 *      The places of the next face's corners are read before the present one is drawn. A bug:
 *      for textured triangles without flag 0x80 the colour is made from a value that has not
 *      been set; the quads take it from the fade.
 * Entry: the request, the depth table, the depth shift and the next packet; the last three are
 *        not used, because the primitives are drawn at once.
 * Exit: the place behind the last packet. */
/* @implements 0x0059436B ff7 DrawIfritMesh */
PsxShadedQuad *DrawIfritMesh(IfritMeshRequest *request, int orderingTable, int depthShift, int packet)
{
    int averageDepthHere;
    PsxTexturedPacket *texturedQuad;
    int notUsed;
    PsxTexturedPacket *texturedTriangle;
    int faceIndexHeld;
    IfritMeshFace *curFaceData;
    PsxShadedQuad *ownShadedPacket;
    int thisFlags;
    int facing;
    PsxShadedQuad *shadedTriangle;
    int ownColour[2];
    int count;
    TracedPoint *corner2;
    int cornerBase;
    s16 onePage;
    TracedPoint *secondCorner;
    int unusedNow;
    ScratchCorners *corner0;

    cornerBase = (int)request->model + 4;
    curFaceData = (IfritMeshFace *)(cornerBase + *request->model);
    texturedTriangle = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = curFaceData->corner0;
    *(int *)&curFaceData += 2;
    onePage = curFaceData->corner0 & 0x19f | request->texturePage;
    *(int *)&curFaceData += 2;
    corner0 = (ScratchCorners *)(cornerBase + curFaceData->corner0);
    secondCorner = (TracedPoint *)(cornerBase + curFaceData->corner1);
    corner2 = (TracedPoint *)(cornerBase + curFaceData->corner2);
    for (faceIndexHeld = 0; faceIndexHeld < count; faceIndexHeld++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(cornerBase + *(s16 *)((char *)curFaceData + 16));
        secondCorner = (TracedPoint *)(cornerBase + *(s16 *)((char *)curFaceData + 18));
        corner2 = (TracedPoint *)(cornerBase + curFaceData->nextCornerA);
        GteStoreFlag(&thisFlags);
        if (!(thisFlags & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing > 0) {
                texturedTriangle->tag = 0x7000000;
                GteStoreAverageDepth(&averageDepthHere);
                texturedTriangle->uv0 = curFaceData->uvOrColour0;
                texturedTriangle->uv1 = curFaceData->uvOrColour1;
                texturedTriangle->uv2 = *(s16 *)((char *)curFaceData + 14);
                texturedTriangle->texturePage = onePage;
                if (request->flags & 0x80) {
                    ownColour[0] = curFaceData->corner3 & 0xff;
                    ownColour[0] = ownColour[0] << 16 | 0x24000000 | ownColour[0] * 256 | ownColour[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)ownColour, request->fade, (ColourBytes *)((int)texturedTriangle + 4));
                        *(u8 *)((char *)texturedTriangle + 7) = 36;
                    } else {
                        texturedTriangle->colour = ownColour[0];
                    }
                } else {
                    texturedTriangle->colour = ownColour[0] << 16 | 0x24000000 | ownColour[0] * 256 | ownColour[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedTriangle);
            }
        }
        *(int *)&curFaceData += 16;
    }
    count = curFaceData->corner0;
    *(int *)&curFaceData += 4;
    texturedQuad = texturedTriangle;
    corner0 = (ScratchCorners *)(cornerBase + curFaceData->corner0);
    secondCorner = (TracedPoint *)(cornerBase + curFaceData->corner1);
    corner2 = (TracedPoint *)(cornerBase + curFaceData->corner2);
    for (faceIndexHeld = 0; faceIndexHeld < count; faceIndexHeld++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(cornerBase + curFaceData->nextCornerA);
        secondCorner = (TracedPoint *)(cornerBase + curFaceData->nextCornerB);
        corner2 = (TracedPoint *)(cornerBase + curFaceData->nextCornerC);
        GteStoreFlag(&thisFlags);
        if (!(thisFlags & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(cornerBase + curFaceData->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&averageDepthHere);
                texturedQuad->tag = 0x9000000;
                texturedQuad->uv0 = curFaceData->uvOrColour0;
                texturedQuad->uv1 = curFaceData->uvOrColour1;
                texturedQuad->uv2 = *(s16 *)((char *)curFaceData + 14);
                texturedQuad->uv3 = curFaceData->uvOrColour2;
                texturedQuad->texturePage = onePage;
                if (request->flags & 0x80) {
                    ownColour[0] = *(s16 *)((char *)curFaceData + 18) & 0xff;
                    ownColour[0] = ownColour[0] << 16 | 0x2c000000 | ownColour[0] * 256 | ownColour[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)ownColour, request->fade, (ColourBytes *)((int)texturedQuad + 4));
                        *(u8 *)((char *)texturedQuad + 7) = 44;
                    } else {
                        texturedQuad->colour = ownColour[0];
                    }
                } else {
                    ownColour[0] = request->fade & 0xff;
                    texturedQuad->colour = ownColour[0] << 16 | 0x2c000000 | ownColour[0] * 256 | ownColour[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&curFaceData += 20;
    }
    count = curFaceData->corner0;
    *(int *)&curFaceData += 4;
    shadedTriangle = (PsxShadedQuad *)texturedQuad;
    corner0 = (ScratchCorners *)(cornerBase + curFaceData->corner0);
    secondCorner = (TracedPoint *)(cornerBase + curFaceData->corner1);
    corner2 = (TracedPoint *)(cornerBase + curFaceData->corner2);
    for (faceIndexHeld = 0; faceIndexHeld < count; faceIndexHeld++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(cornerBase + curFaceData->nextCornerA);
        secondCorner = (TracedPoint *)(cornerBase + curFaceData->nextCornerB);
        corner2 = (TracedPoint *)(cornerBase + curFaceData->nextCornerC);
        GteStoreFlag(&thisFlags);
        if (!(thisFlags & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&averageDepthHere);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)curFaceData + 8), (ColourBytes *)((int)curFaceData + 12), (ColourBytes *)((int)curFaceData + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                } else {
                    shadedTriangle->colour0 = curFaceData->uvOrColour0;
                    shadedTriangle->colour1 = curFaceData->uvOrColour1;
                    shadedTriangle->colour2 = curFaceData->uvOrColour2;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&curFaceData += 20;
    }
    count = curFaceData->corner0;
    *(int *)&curFaceData += 4;
    ownShadedPacket = shadedTriangle;
    corner0 = (ScratchCorners *)(cornerBase + curFaceData->corner0);
    secondCorner = (TracedPoint *)(cornerBase + curFaceData->corner1);
    corner2 = (TracedPoint *)(cornerBase + curFaceData->corner2);
    for (faceIndexHeld = 0; faceIndexHeld < count; faceIndexHeld++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(cornerBase + curFaceData->nextCornerC);
        secondCorner = (TracedPoint *)(cornerBase + curFaceData->nextCornerD);
        corner2 = (TracedPoint *)(cornerBase + curFaceData->nextCornerE);
        GteStoreFlag(&thisFlags);
        if (!(thisFlags & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(cornerBase + curFaceData->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&averageDepthHere);
                ownShadedPacket->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)curFaceData + 8), (ColourBytes *)((int)curFaceData + 12), (ColourBytes *)((int)curFaceData + 16), request->fade, (ColourBytes *)((int)ownShadedPacket + 4), (ColourBytes *)((int)ownShadedPacket + 12), (ColourBytes *)((int)ownShadedPacket + 20));
                    PsxDpqColour((ColourBytes *)((int)curFaceData + 20), request->fade, (ColourBytes *)((int)ownShadedPacket + 28));
                } else {
                    ownShadedPacket->colour0 = curFaceData->uvOrColour0;
                    ownShadedPacket->colour1 = curFaceData->uvOrColour1;
                    ownShadedPacket->colour2 = curFaceData->uvOrColour2;
                    ownShadedPacket->colour3 = *(int *)((char *)curFaceData + 20);
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)ownShadedPacket + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)ownShadedPacket);
            }
        }
        *(int *)&curFaceData += 24;
    }
    return ownShadedPacket;
}

/* WHAT IT DOES: Draws the column of fire that comes out of the ground when Ifrit appears.
 * HOW: Rises to three times its height and grows a little wider in 10 frames, then fades to
 *      black in 5.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00594B77 ff7 RunIfritFireColumn */
void RunIfritFireColumn(void)
{
    EffectScratchWork *matrix;
    EffectTask *column;
    int time;

    column = &effectTasks[currentEffectTask];
    matrix = (EffectScratchWork *)GetScratchpad(0);
    ifritColumnRequest = GetDrawingOfSet(1, ifritSet);
    time = column->frame;
    if (time < 10) {
        ifritColumnScaleZ = time * 0x800 / 10 + 0x2000;
        ifritColumnScaleX = ifritColumnScaleZ;
        ifritColumnScaleY = time * 0x3000 / 10;
        ifritColumnFade = 0;
    } else {
        time -= 10;
        if (time < 5) {
            ifritColumnScaleZ = 0x2800;
            ifritColumnScaleX = ifritColumnScaleZ;
            ifritColumnScaleY = 0x3000;
            ifritColumnFade = (time << 12) / 5;
        } else {
            column->state = 0xffff;
            return;
        }
    }
    PsxCompMatrix((PsxMatrix *)ifritSceneMatrix, (char *)&ifritColumnScaleX, (PsxMatrixNode *)matrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&ifritColumnRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        column->frame++;
    }
}

/* WHAT IT DOES: Draws the flames that turn around Ifrit while he rises.
 * HOW: One model is drawn twice in slightly different sizes, turned by 64 a frame. For 30
 *      frames both go up with Ifrit from 1200 to 3200. Then they burst for 50 frames while they
 *      fade: the first grows up to 6 times along y, the second along x.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00594CF2 ff7 RunIfritTurningFlames */
void RunIfritTurningFlames(void)
{
    PsxTurnMatrix *matrix;
    EffectTask *flames;
    ScaleWork *outerScaleHeld;
    ScaleWork *innerScale;
    int flameY;
    int time;

    flames = &effectTasks[currentEffectTask];
    ifritTurningFlamesRequest = GetDrawingOfSet(2, ifritSet);
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    innerScale = (ScaleWork *)((int)matrix + 30);
    outerScaleHeld = (ScaleWork *)((int)innerScale + 16);
    time = flames->frame;
    if (time < 30) {
        innerScale->scaleZ = 0x1a00;
        innerScale->scaleY = 0x1a00;
        innerScale->scaleX = 0x1a00;
        outerScaleHeld->scaleZ = 0x1c00;
        outerScaleHeld->scaleY = 0x1c00;
        outerScaleHeld->scaleX = 0x1c00;
        ifritTurningFlamesFade = 0;
        flameY = time * -0x7d0 / 30 - 0x4b0;
    } else {
        time -= 30;
        if (time < 50) {
            innerScale->scaleY = (time * 0x5000 / 50 + 0x1000) * 0x1a00 >> 12;
            innerScale->scaleZ = ((time << 12) / 50 + 0x1000) * 0x1a00 >> 12;
            innerScale->scaleX = innerScale->scaleZ;
            outerScaleHeld->scaleX = (time * 0x5000 / 50 + 0x1000) * 0x1c00 >> 12;
            outerScaleHeld->scaleZ = ((time << 12) / 50 + 0x1000) * 0x1c00 >> 12;
            outerScaleHeld->scaleY = outerScaleHeld->scaleZ;
            ifritTurningFlamesFade = (time << 12) / 50;
            flameY = -0xc80;
        } else {
            flames->state = 0xffff;
            return;
        }
    }
    PsxSetFarColour(0, 0, 0);
    ifritTurningFlamesYaw = flames->frame * 64;
    PsxRotMatrixYXZ((EffectScratchVector *)ifritTurningFlamesTurn, (PsxMatrix *)matrix);
    PsxScaleMatrixL((PsxMatrix *)matrix, innerScale);
    matrix->transX = 0;
    matrix->transY = flameY;
    matrix->transZ = 0;
    PsxCompMatrix((PsxMatrix *)ifritSceneView, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&ifritTurningFlamesRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    ifritTurningFlamesYaw = flames->frame * 64;
    PsxRotMatrixYXZ((EffectScratchVector *)ifritTurningFlamesTurn, (PsxMatrix *)matrix);
    PsxScaleMatrixL((PsxMatrix *)matrix, outerScaleHeld);
    matrix->transX = 0;
    matrix->transY = flameY;
    matrix->transZ = 0;
    PsxCompMatrix((PsxMatrix *)ifritSceneView, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&ifritTurningFlamesRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        flames->frame++;
    }
}

/* WHAT IT DOES: Moves and draws the fire that runs through the targets.
 * HOW: For 20 frames it goes 30,000 units along the scene and gets longer. Every second frame
 *      leaves a puff of fire behind it, and every frame throws 15 sparks from corners of the
 *      mesh taken by chance, moving away from its middle.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00595002 ff7 RunIfritFireRush */
void RunIfritFireRush(void)
{
    PsxTurnMatrix *cameraMatrix;
    MovingEffectTask *spark;
    EffectScratchWork *matrix;
    int myIndex;
    EffectScratchVector *direction;
    EffectScratchVector *curCorner;
    int projectionFlags;
    EffectTask *rushHere;
    ScratchCorners *turned;
    int time;

    rushHere = &effectTasks[currentEffectTask];
    matrix = (EffectScratchWork *)GetScratchpad(0);
    cameraMatrix = (PsxTurnMatrix *)((int)matrix + 30);
    direction = (EffectScratchVector *)((int)cameraMatrix + 30);
    turned = (ScratchCorners *)((int)direction + 8);
    time = rushHere->frame;
    if (time < 20) {
        ifritRushScaleZ = -(time * 0x1500 / 20 + 768);
        ifritRushZ = time * 0x7530 / 20 - 0x1388;
    } else {
        rushHere->state = 0xffff;
        return;
    }
    PsxCompMatrix((PsxMatrix *)ifritSceneMatrix, (char *)&ifritRushMatrix, (PsxMatrixNode *)matrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)cameraMatrix);
    PsxSetRotMatrix(cameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrix);
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(15, ifritSet));
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(16, ifritSet));
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(17, ifritSet));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(18, ifritSet));
    battlePacketPointer = (PsxTexturedPacket *)DrawIfritMesh((IfritMeshRequest *)ifritRushRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    if (!battlePaused) {
        if (!(rushHere->frame % 2)) {
            spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIfritFirePuff)];
            spark->x = ifritRushX;
            spark->y = ifritRushY;
            spark->z = ifritRushZ - 1000;
            spark->stepX = rand() % 256 + 768;
            spark->stepY = rand() % 512 + 0x400;
        }
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        for (myIndex = 0; myIndex < 15; myIndex++) {
            spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIfritSpark)];
            curCorner = (EffectScratchVector *)ifritRushCorners;
            *(int *)&curCorner += rand() % 137 * 8;
            PsxRotTrans(curCorner, (EffectScratchWork *)turned, &projectionFlags);
            spark->x = turned->corner0X;
            spark->y = turned->corner0Z;
            spark->z = turned->corner1X;
            direction->x = curCorner->x / 2;
            direction->y = curCorner->y / 2;
            direction->z = rand() % 50;
            PsxApplyRotMatrix(direction, (EffectScratchWork *)turned);
            spark->stepX = turned->corner0X;
            spark->stepY = turned->corner0Z;
            spark->stepZ = turned->corner1X;
            spark->frame = 15;
        }
        rushHere->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one spark of the fire that runs through the targets.
 * HOW: A single pixel, red with a chance amount of green in each frame. Its speed falls by an
 *      eighth a frame. It ends after 15 frames, or as soon as it is outside the battle picture.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0059536D ff7 RunIfritSpark */
void RunIfritSpark(void)
{
    PsxPacket *pixel;
    int averageDepth;
    EffectScratchWork *work;
    int flags;
    MovingEffectTask *theSpark;
    int interpolation;

    theSpark = (MovingEffectTask *)&effectTasks[currentEffectTask];
    work = (EffectScratchWork *)GetScratchpad(0);
    pixel = (PsxPacket *)GetPrimitiveBuffer();
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    averageDepth = PsxRotTransPersKeepDepth((EffectScratchVector *)((int)theSpark + 4), (ScratchCorners *)((int)pixel + 8), (EffectScratchWork *)&interpolation, &flags);
    if (pixel->x0 < *(int *)&battleViewX || (pixel->x0 > battleViewRight || (pixel->y0 < *(int *)&battleViewY || pixel->y0 > battleViewBottom))) {
        theSpark->state = 0xffff;
    } else {
        if (!(flags & 0x60000)) {
            SetPrimitiveDepth(PsxGetLastDepth(), PsxGetLastInverseW());
            pixel->tag = pixel->tag & 0xffffff | 0x3000000;
            pixel->code = 96;
            pixel->red = 255;
            pixel->green = rand() & 0xff;
            pixel->blue = 0;
            pixel->x1 = battlePixelScale;
            pixel->y1 = battlePixelScale;
            DrawPsxPrimitive(pixel);
            battlePacketPointer = (PsxTexturedPacket *)pixel;
        }
        if (!battlePaused) {
            theSpark->x += theSpark->stepX;
            theSpark->y += theSpark->stepY;
            theSpark->z += theSpark->stepZ;
            theSpark->stepX = theSpark->stepX * 0xe00 >> 12;
            theSpark->stepY = theSpark->stepY * 0xe00 >> 12;
            theSpark->stepZ = theSpark->stepZ * 0xe00 >> 12;
            theSpark->frame--;
            if (!theSpark->frame) {
                theSpark->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws a puff of fire that the running fire leaves behind.
 * HOW: Grows from a size of 768 to its own width and depth in 10 frames and fades to black in
 *      the last 5.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00595571 ff7 RunIfritFirePuff */
void RunIfritFirePuff(void)
{
    EffectScratchWork *matrix;
    EffectTask *task;
    int time;

    task = &effectTasks[currentEffectTask];
    matrix = (EffectScratchWork *)GetScratchpad(0);
    ifritPuffRequest = GetDrawingOfSet(3, ifritSet);
    time = task->frame;
    if (time < 5) {
        ifritPuffFade = 0;
    } else {
        time -= 5;
        if (time < 5) {
            ifritPuffFade = (time << 12) / 5;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    ifritPuffScaleY = (task->stepX - 768) * task->frame / 10 + 768;
    ifritPuffScaleX = ifritPuffScaleY;
    ifritPuffScaleZ = (task->stepY - 768) * task->frame / 10 + 768;
    ifritPuffX = task->x;
    ifritPuffY = task->y;
    ifritPuffZ = task->z;
    PsxCompMatrix((PsxMatrix *)ifritSceneView, (char *)&ifritPuffScaleX, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&ifritPuffRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the pillars of fire over the ground of the targets.
 * HOW: Three a frame for 6 frames, at chance places and in chance sizes.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00595701 ff7 RunIfritFirePillars */
void RunIfritFirePillars(void)
{
    EffectTask *pillar;
    int index;
    EffectTask *pillars;

    pillars = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (index = 0; index < 3; index++) {
            pillar = &effectTasks[StartEffectTask((int)RunIfritFirePillar)];
            pillar->x = rand() % 0x1770 - 0xbb8;
            pillar->z = rand() % 0x2710;
            pillar->stepX = rand() % 0x1000 + 0x1800;
            pillar->stepY = rand() % 0x1000 + 0x1800;
        }
        pillars->frame++;
        if (pillars->frame >= 6) {
            pillars->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one pillar of fire.
 * HOW: Shows the pictures 4 to 12 of the set, one a frame, standing across the scene, then
 *      ends. The picture numbers are nine locals in a row that are read as a list.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005957FC ff7 RunIfritFirePillar */
void RunIfritFirePillar(void)
{
    EffectScratchWork *matrix;
    int picture0;
    int secondPicture;
    int thirdPicture;
    int fourthPicture;
    int fifthPicture;
    int picture5Now;
    int picture6;
    int thePicture7;
    int picture8Value;
    EffectTask *pillarRef;

    pillarRef = &effectTasks[currentEffectTask];
    picture0 = 4;
    secondPicture = 5;
    thirdPicture = 6;
    fourthPicture = 7;
    fifthPicture = 8;
    picture5Now = 9;
    picture6 = 10;
    thePicture7 = 11;
    picture8Value = 12;
    matrix = (EffectScratchWork *)GetScratchpad(0);
    ifritPillarX = pillarRef->x;
    ifritPillarY = 0;
    ifritPillarZ = pillarRef->z;
    ifritPillarWidth = pillarRef->stepX;
    ifritPillarHeight = pillarRef->stepY;
    PsxCompMatrix((PsxMatrix *)ifritSceneView, ifritPillarMatrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    ifritPillarRequest = GetSecondOfSet(*(int *)((char *)&picture0 + (pillarRef->frame % 9) * 4), ifritSet);
    ifritPillarTexture = GetSpriteOfSet(*(int *)((char *)&picture0 + (pillarRef->frame % 9) * 4), ifritSet);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ifritPillarRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        pillarRef->frame++;
        if (pillarRef->frame >= 9) {
            pillarRef->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Makes the picture of the screen wave and glow red when Ifrit's fire hits.
 * HOW: On the first frame three copies of the screen are asked for, the left 256 columns and
 *      the rest in an upper and a lower part, and 42 strips of 8 rows are made for them. The
 *      places of the copies depend on the screen mode. From the second frame on each strip is
 *      shifted sideways by a sine wave of up to 4 pixels that runs down the picture. The red
 *      grows for 5 frames and falls for 5; the whole screen is brightened with it.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00595975 ff7 RunIfritScreenWave */
void RunIfritScreenWave(void)
{
    PictureCopyRequest *ownCopy;
    s16 lowerPlace[2];
    s16 lowerSize[2];
    s16 theUpperPlace[2];
    s16 upperSize[2];
    s16 leftCorner[2];
    s16 leftSize[2];
    s8 red;
    int bottomRow;
    int row;
    int stripNow;
    int drawnStrip;
    EffectTask *ownWave;
    int thisTime;

    ownWave = &effectTasks[currentEffectTask];
    if (!ownWave->frame) {
        ifritStripPointer = (IfritScreenStrip *)ifritScreenStrips;
        for (stripNow = 0; stripNow < 21; stripNow++) {
            row = stripNow * 8;
            bottomRow = stripNow < 20 ? stripNow * 8 + 8 : 166;
            ifritStripPointer->tag = 0x9000000;
            ifritStripPointer->colour = 0x2e8080ff;
            ifritStripPointer->texturePage = 268;
            ifritStripPointer->u2 = 1;
            ifritStripPointer->u0 = 1;
            ifritStripPointer->u3 = 254;
            ifritStripPointer->u1 = 254;
            ifritStripPointer->v1 = row;
            ifritStripPointer->v0 = row;
            ifritStripPointer->v3 = bottomRow;
            ifritStripPointer->v2 = bottomRow;
            ifritStripPointer->y1 = row * battlePixelScale + *(int *)&battleViewY;
            ifritStripPointer->y0 = ifritStripPointer->y1;
            ifritStripPointer->y3 = bottomRow * battlePixelScale + *(int *)&battleViewY;
            ifritStripPointer->y2 = ifritStripPointer->y3;
            ifritStripPointer++;
        }
        for (stripNow = 0; stripNow < 11; stripNow++) {
            row = stripNow * 8;
            bottomRow = stripNow * 8 + 8;
            ifritStripPointer->tag = 0x9000000;
            ifritStripPointer->colour = 0x2e8080ff;
            ifritStripPointer->texturePage = 268;
            ifritStripPointer->u2 = 1;
            ifritStripPointer->u0 = 1;
            ifritStripPointer->u3 = 64;
            ifritStripPointer->u1 = 64;
            if (!stripNow) {
                ifritStripPointer->v1 = 1;
                ifritStripPointer->v0 = 1;
            } else {
                ifritStripPointer->v1 = row;
                ifritStripPointer->v0 = row;
            }
            ifritStripPointer->v3 = bottomRow;
            ifritStripPointer->v2 = bottomRow;
            ifritStripPointer->y1 = row * battlePixelScale + *(int *)&battleViewY;
            ifritStripPointer->y0 = ifritStripPointer->y1;
            ifritStripPointer->y3 = bottomRow * battlePixelScale + *(int *)&battleViewY;
            ifritStripPointer->y2 = ifritStripPointer->y3;
            ifritStripPointer++;
        }
        for (stripNow = 0; stripNow < 10; stripNow++) {
            row = stripNow * 8;
            bottomRow = stripNow < 9 ? stripNow * 8 + 8 : 78;
            ifritStripPointer->tag = 0x9000000;
            ifritStripPointer->colour = 0x2e8080ff;
            ifritStripPointer->texturePage = 268;
            ifritStripPointer->u2 = 1;
            ifritStripPointer->u0 = 1;
            ifritStripPointer->u3 = 64;
            ifritStripPointer->u1 = 64;
            if (!stripNow) {
                ifritStripPointer->v1 = 1;
                ifritStripPointer->v0 = 1;
            } else {
                ifritStripPointer->v1 = row;
                ifritStripPointer->v0 = row;
            }
            ifritStripPointer->v3 = bottomRow;
            ifritStripPointer->v2 = bottomRow;
            ifritStripPointer->y1 = (row + 88) * battlePixelScale + *(int *)&battleViewY;
            ifritStripPointer->y0 = ifritStripPointer->y1;
            ifritStripPointer->y3 = (bottomRow + 88) * battlePixelScale + *(int *)&battleViewY;
            ifritStripPointer->y2 = ifritStripPointer->y3;
            ifritStripPointer++;
        }
        leftCorner[0] = 0;
        leftCorner[1] = 0;
        leftSize[0] = 256;
        leftSize[1] = 166;
        theUpperPlace[0] = 512;
        theUpperPlace[1] = 0;
        upperSize[0] = 65;
        upperSize[1] = 88;
        lowerPlace[0] = 512;
        lowerPlace[1] = 176;
        lowerSize[0] = 65;
        lowerSize[1] = 88;
        switch (battleResolutionMode) {
        case 0:
            theUpperPlace[0] = 256;
            lowerPlace[0] = 256;
            lowerPlace[1] = 88;
            break;
        case 1:
            leftCorner[0] = battleViewX;
            leftCorner[1] = battleViewY;
            theUpperPlace[0] = *(int *)&battleViewX + 256;
            theUpperPlace[1] = battleViewY;
            lowerPlace[0] = *(int *)&battleViewX + 256;
            lowerPlace[1] = *(int *)&battleViewY + 88;
            break;
        default:
            leftCorner[0] = 0;
            leftCorner[1] = 0;
            theUpperPlace[0] = 512;
            theUpperPlace[1] = 0;
            lowerPlace[0] = 512;
            lowerPlace[1] = 176;
        }
        if (battleResources) {
            ownCopy = TakeEffectTexture();
            if (ownCopy) {
                if (!battleScreenCopyOption) {
                    ownCopy->copyKind = 0;
                }
                ownCopy->source = 0;
                ownCopy->colourKeyOn = 1;
                ownCopy->textureKind = 12;
                ownCopy->blendKind = 4;
                ownCopy->left = leftCorner[0];
                ownCopy->top = leftCorner[1];
                ownCopy->width = leftSize[0];
                ownCopy->height = leftSize[1];
                ownCopy->stepX = battlePixelScale;
                ownCopy->stepY = battlePixelScale;
                ifritLeftCopySlot = ownCopy->slot;
            }
            ownCopy = TakeEffectTexture();
            if (ownCopy) {
                ownCopy->copyKind = 0;
                ownCopy->source = 0;
                ownCopy->colourKeyOn = 1;
                ownCopy->textureKind = 12;
                ownCopy->blendKind = 4;
                ownCopy->left = theUpperPlace[0];
                ownCopy->top = theUpperPlace[1];
                ownCopy->width = upperSize[0];
                ownCopy->height = upperSize[1];
                ownCopy->stepX = battlePixelScale;
                ownCopy->stepY = battlePixelScale;
                ifritUpperCopySlot = ownCopy->slot;
            }
            ownCopy = TakeEffectTexture();
            if (ownCopy) {
                ownCopy->copyKind = 0;
                ownCopy->source = 0;
                ownCopy->colourKeyOn = 1;
                ownCopy->textureKind = 12;
                ownCopy->blendKind = 1;
                ownCopy->blendKind = 4;
                ownCopy->left = lowerPlace[0];
                ownCopy->top = lowerPlace[1];
                ownCopy->width = lowerSize[0];
                ownCopy->height = lowerSize[1];
                ownCopy->stepX = battlePixelScale;
                ownCopy->stepY = battlePixelScale;
                ifritLowerCopySlot = ownCopy->slot;
            }
        }
    }
    thisTime = ownWave->frame;
    if (thisTime < 5) {
        red = thisTime * 127 / 5 + 128;
    } else {
        thisTime -= 5;
        if (thisTime < 5) {
            red = thisTime * -127 / 5 + 255;
        } else {
            ownWave->state = 0xffff;
            return;
        }
    }
    if (ownWave->frame) {
        AddScreenColour(red - 128, 0, 0);
        ifritStripPointer = (IfritScreenStrip *)ifritScreenStrips;
        for (drawnStrip = 0; drawnStrip < 21; drawnStrip++) {
            row = drawnStrip * 8;
            bottomRow = drawnStrip < 20 ? drawnStrip * 8 + 8 : 166;
            *(u8 *)((char *)ifritStripPointer + 4) = red;
            ifritStripPointer->x0 = PsxSin((row + ownWave->frame * 8) * 64) + 512 >> 10;
            ifritStripPointer->x1 = ifritStripPointer->x0 + 255;
            ifritStripPointer->x2 = PsxSin((bottomRow + ownWave->frame * 8) * 64) + 512 >> 10;
            ifritStripPointer->x3 = ifritStripPointer->x2 + 255;
            ifritStripPointer->x0 = ifritStripPointer->x0 * battlePixelScale + *(int *)&battleViewX;
            ifritStripPointer->x1 = ifritStripPointer->x1 * battlePixelScale + *(int *)&battleViewX;
            ifritStripPointer->x2 = ifritStripPointer->x2 * battlePixelScale + *(int *)&battleViewX;
            ifritStripPointer->x3 = ifritStripPointer->x3 * battlePixelScale + *(int *)&battleViewX;
            SetPrimitiveSprite(11, 4, (int)GetEffectTexture(ifritLeftCopySlot));
            SetPrimitiveSprite(11, 1, (int)GetEffectTexture(ifritLeftCopySlot));
            SetPrimitiveDepth(0.1f, 1.0f);
            DrawPsxPrimitive((PsxPacket *)ifritStripPointer);
            ifritStripPointer++;
        }
        for (drawnStrip = 0; drawnStrip < 11; drawnStrip++) {
            row = drawnStrip * 8;
            bottomRow = drawnStrip * 8 + 8;
            *(u8 *)((char *)ifritStripPointer + 4) = red;
            ifritStripPointer->x0 = (PsxSin((row + ownWave->frame * 8) * 64) + 512 >> 10) + 255;
            ifritStripPointer->x1 = ifritStripPointer->x0 + 65;
            ifritStripPointer->x2 = (PsxSin((bottomRow + ownWave->frame * 8) * 64) + 512 >> 10) + 255;
            ifritStripPointer->x3 = ifritStripPointer->x2 + 65;
            ifritStripPointer->x0 = ifritStripPointer->x0 * battlePixelScale + *(int *)&battleViewX;
            ifritStripPointer->x1 = ifritStripPointer->x1 * battlePixelScale + *(int *)&battleViewX;
            ifritStripPointer->x2 = ifritStripPointer->x2 * battlePixelScale + *(int *)&battleViewX;
            ifritStripPointer->x3 = ifritStripPointer->x3 * battlePixelScale + *(int *)&battleViewX;
            SetPrimitiveSprite(11, 4, (int)GetEffectTexture(ifritUpperCopySlot));
            SetPrimitiveSprite(11, 1, (int)GetEffectTexture(ifritUpperCopySlot));
            SetPrimitiveDepth(0.1f, 1.0f);
            DrawPsxPrimitive((PsxPacket *)ifritStripPointer);
            ifritStripPointer++;
        }
        for (drawnStrip = 0; drawnStrip < 10; drawnStrip++) {
            row = drawnStrip * 8 + 88;
            bottomRow = drawnStrip < 9 ? drawnStrip * 8 + 96 : 166;
            *(u8 *)((char *)ifritStripPointer + 4) = red;
            ifritStripPointer->x0 = (PsxSin((row + ownWave->frame * 8) * 64) + 512 >> 10) + 255;
            ifritStripPointer->x1 = ifritStripPointer->x0 + 65;
            ifritStripPointer->x2 = (PsxSin((bottomRow + ownWave->frame * 8) * 64) + 512 >> 10) + 255;
            ifritStripPointer->x3 = ifritStripPointer->x2 + 65;
            ifritStripPointer->x0 = ifritStripPointer->x0 * battlePixelScale + *(int *)&battleViewX;
            ifritStripPointer->x1 = ifritStripPointer->x1 * battlePixelScale + *(int *)&battleViewX;
            ifritStripPointer->x2 = ifritStripPointer->x2 * battlePixelScale + *(int *)&battleViewX;
            ifritStripPointer->x3 = ifritStripPointer->x3 * battlePixelScale + *(int *)&battleViewX;
            SetPrimitiveSprite(11, 4, (int)GetEffectTexture(ifritLowerCopySlot));
            SetPrimitiveSprite(11, 1, (int)GetEffectTexture(ifritLowerCopySlot));
            SetPrimitiveDepth(0.1f, 1.0f);
            DrawPsxPrimitive((PsxPacket *)ifritStripPointer);
            ifritStripPointer++;
        }
    }
    if (!battlePaused) {
        ownWave->frame++;
    }
}

/* WHAT IT DOES: Moves Ifrit through his scene.
 * HOW: He rises 2000 units in 30 frames and waits for 100. For 15 frames he draws back a
 *      little, for 3 he throws himself forward and down, and for 20 he runs 30,000 units
 *      through the targets together with the fire. The place is turned by the scene's matrix.
 * Entry: none; reads the running effect task.
 * Exit: the place of the summon is set. */
/* @implements 0x00596672 ff7 MoveIfrit */
void MoveIfrit(void)
{
    EffectTask *movement;
    int time;

    movement = &effectTasks[currentEffectTask];
    if (!(ifritMoveWorkReady & 1)) {
        ifritMoveWorkReady |= 1;
        ifritMoveWork = GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        time = movement->frame;
        if (time < 30) {
            ifritY = time * -0x7d0 / 30;
        } else {
            time -= 30;
            if (time < 100) {
            } else {
                time -= 100;
                if (time < 15) {
                    ifritX = ifritX;
                    ifritY += -10;
                    ifritZ += 0xffec;
                } else {
                    time -= 15;
                    if (time < 3) {
                        ifritX = ifritX;
                        ifritY += 1000;
                        ifritZ += 0x7d0;
                    } else {
                        time -= 3;
                        if (time < 20) {
                            ifritX = 0;
                            ifritY = 500;
                            ifritZ = time * 0x7530 / 20 - 0x1388;
                        } else {
                            movement->state = 0xffff;
                            return;
                        }
                    }
                }
            }
        }
        PsxSetRotMatrix((PsxTurnMatrix *)ifritSceneMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)ifritSceneMatrix);
        PsxRotTrans((EffectScratchVector *)&ifritX, (EffectScratchWork *)ifritMoveWork, (int *)((int)ifritMoveWork + 16));
        summonActorX = ifritMoveWork->corner0X;
        summonActorY = ifritMoveWork->corner0Z;
        summonActorZ = ifritMoveWork->corner1X;
        movement->frame++;
    }
}

/* WHAT IT DOES: Draws the fire that gathers around Ifrit before he runs at the targets.
 * HOW: For 15 frames it draws back with him and gets brighter, for 3 it goes forward with him.
 *      It turns faster and faster and gets longer. Every second frame is drawn darker, which
 *      makes it flicker.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00596853 ff7 RunIfritGatheringFire */
void RunIfritGatheringFire(void)
{
    int fade;
    EffectTask *fire;
    int time;

    fire = &effectTasks[currentEffectTask];
    if (!(ifritGatheringWorkReady & 1)) {
        ifritGatheringWorkReady |= 1;
        ifritGatheringWork = (EffectScratchWork *)GetScratchpad(0);
    }
    fade = fire->frame & 1 ? 0 : 0x800;
    time = fire->frame;
    if (time < 15) {
        fade = (fade - 0x1000) * time / 15 + 0x1000;
        if (!battlePaused) {
            ifritGatheringX = ifritGatheringX;
            ifritGatheringY -= 10;
            ifritGatheringZ -= 20;
        }
    } else {
        time -= 15;
        if (time < 3) {
            fade = 0;
            if (!battlePaused) {
                ifritGatheringX = ifritGatheringX;
                ifritGatheringY += 1000;
                ifritGatheringZ += 0x7d0;
            }
        } else {
            fire->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&ifritGatheringPitch, (PsxMatrix *)&ifritGatheringMatrix);
    PsxScaleMatrix((PsxMatrix *)&ifritGatheringMatrix, (ScaleWork *)&ifritGatheringSizeX);
    PsxCompMatrix((PsxMatrix *)ifritSceneView, (char *)&ifritGatheringMatrix, (PsxMatrixNode *)ifritGatheringWork);
    PsxSetRotMatrix((PsxTurnMatrix *)ifritGatheringWork);
    PsxSetTransMatrix((PsxMatrixNode *)ifritGatheringWork);
    PsxSetFarColour(0, 0, 0);
    ifritGatheringFade = fade;
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(15, ifritSet));
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(16, ifritSet));
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(17, ifritSet));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(18, ifritSet));
    battlePacketPointer = (PsxTexturedPacket *)DrawIfritMesh((IfritMeshRequest *)ifritGatheringRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    if (!battlePaused) {
        fire->frame++;
        ifritGatheringRoll += fire->frame * 48 / 18 + 16;
        ifritGatheringSizeZ = fire->frame * 0x700 / 15 + 256;
    }
}

/* WHAT IT DOES: Draws one of the five flames that turn at Ifrit's height.
 * HOW: Gets brighter for 10 frames and fades for 10. Its width follows half a sine wave up to
 *      four times its size, its height stays. It turns by 128 a frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00596AEE ff7 RunIfritFlameRing */
void RunIfritFlameRing(void)
{
    int theProgress;
    ShownEffectTask *flame;
    int time;

    flame = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(ifritRingWorkReady & 1)) {
        ifritRingWorkReady |= 1;
        ifritRingWork = (PsxMatrixNode *)GetScratchpad(0);
    }
    ifritRingRequest = GetDrawingOfSet(13, ifritSet);
    time = flame->frame;
    if (time < 10) {
        ifritRingFade = time * -0x1000 / 10 + 0x1000;
    } else {
        time -= 10;
        if (time < 10) {
            ifritRingFade = (time << 12) / 10;
        } else {
            flame->state = 0xffff;
            return;
        }
    }
    theProgress = (flame->frame << 12) / 20;
    ifritRingWork->scaleZ = flame->valueC * ((PsxSin(theProgress / 4) * 0x3000 >> 12) + 0x1000) >> 12;
    ifritRingWork->scaleX = ifritRingWork->scaleZ;
    ifritRingWork->scaleY = flame->valueC;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)flame + 12), (PsxMatrix *)ifritRingWork);
    ifritRingWork->transX = flame->x;
    ifritRingWork->transY = flame->y;
    ifritRingWork->transZ = flame->z;
    PsxScaleMatrix((PsxMatrix *)ifritRingWork, (ScaleWork *)((int)ifritRingWork + 30));
    PsxCompMatrix((PsxMatrix *)ifritSceneView, (char *)ifritRingWork, ifritRingWork);
    PsxSetRotMatrix((PsxTurnMatrix *)ifritRingWork);
    PsxSetTransMatrix(ifritRingWork);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&ifritRingRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        flame->frame++;
        flame->stepY += 128;
    }
}

/* WHAT IT DOES: Moves and draws a spark of fire that comes out of Ifrit.
 * HOW: A picture of 16 frames that faces the camera. Its movement is turned by the scene's
 *      matrix, loses a sixteenth a frame and is pushed a little along z.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00596D15 ff7 RunIfritBreathSpark */
void RunIfritBreathSpark(void)
{
    MovingEffectTask *spark;

    spark = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(ifritSparkWorkReady & 1)) {
        ifritSparkWorkReady |= 1;
        ifritSparkWork = (PointWork *)GetScratchpad(0);
    }
    ifritSparkRequest = GetSecondOfSet(14, ifritSet);
    ifritSparkTexture = GetSpriteOfSet(14, ifritSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)spark + 4), spark->valueC, 0);
    ifritSparkFrame = spark->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ifritSparkRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        spark->frame++;
        if (spark->frame >= 16) {
            spark->state = 0xffff;
        } else {
            PsxApplyMatrixSV((PsxMatrix *)ifritSceneMatrix, (EffectScratchVector *)((int)spark + 12), ifritSparkWork);
            spark->x -= ifritSparkWork->x;
            spark->y += ifritSparkWork->y;
            spark->z -= ifritSparkWork->z;
            spark->stepX = spark->stepX * 0xf00 >> 12;
            spark->stepY = spark->stepY * 0xf00 >> 12;
            spark->stepZ = (spark->stepZ * 0xf00 >> 12) + 5;
        }
    }
}
