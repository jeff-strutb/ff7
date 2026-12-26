#include "game.h"

/* WHAT IT DOES: Loads the models, pictures and sounds of the summon Kjata.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 31 files of the folder SUMMON/KJATA with keep kind 0 and then for the sounds.
 * Entry: nothing.
 * Exit: the set of the summon is loaded. */
/* @implements 0x004F9760 ff7 LoadKjataSummonFiles */
void LoadKjataSummonFiles(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !kjataSet) {
        myDrawingCount = 31;
        drawings = kjataFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SUMMON/KJATA", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&kjataSet, (void *)resourcePart);
        LoadSoundSets(kjataSounds);
    }
}

/* WHAT IT DOES: Starts the summon Kjata.
 * HOW: Takes a fresh copy of the model of the shell, sets the place and the turns of the scene
 *      and all counters of the lightning and the trails to 0, loads the files and starts the
 *      scene.
 * Entry: the mask of the targets and the actor that summons.
 * Exit: 0 always. */
/* @implements 0x004F9801 ff7 StartKjataSummon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartKjataSummon(int targets, int summoner)
{
    memcpy(&kjataShellModel, (const void *)kjataShellOriginal, 0x1624);
    kjataSceneZ = 0;
    kjataSceneY = kjataSceneZ;
    kjataSceneX = kjataSceneY;
    kjataSceneRoll = 0;
    kjataSceneYaw = kjataSceneRoll;
    kjataScenePitch = kjataSceneYaw;
    kjataNodeCount = 0;
    kjataBoltCount = 0;
    kjataNextTrailLight = 0;
    kjataWavePacketSet = 0;
    kjataBoltDirection = 0;
    LoadKjataSummonFiles();
    SetUpKjataScene(targets, summoner);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the scene of Kjata on the place of the targets and starts its tasks.
 * HOW: The scene stands on the middle of the targets along z and is turned by half a turn when
 *      the summoner is on the far side. Memory whose data is no longer needed holds the
 *      directions of the shell's triangles. One of two camera scripts is taken by chance. The
 *      backdrop of the stage is hidden.
 * Entry: the mask of the targets and the actor that summons.
 * Exit: nothing. */
/* @implements 0x004F98A7 ff7 SetUpKjataScene */
void SetUpKjataScene(int targets, int summoner)
{
    int middle;
    s16 centreZ;

    GetTargetsCentre(kjataTargets = targets, (PointWork *)&middle);
    if (centreZ < battleActorStates[summoner].z) {
        kjataSceneYaw = 0x800;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&kjataScenePitch, (PsxMatrix *)&kjataSceneMatrix);
    kjataSceneZ = centreZ;
    kjataShellDirections = (KjataTriangleVector *)kjataDirectionMemory;
    kjataScatterDirections = kjataShellDirections + 280;
    if (rand() & 0x100) {
        StartKjataCameraScript((int)kjataCameraScriptA, (int)&kjataSceneMatrix, summoner);
    } else {
        StartKjataCameraScript((int)kjataCameraScriptB, (int)&kjataSceneMatrix, summoner);
    }
    StartEffectTask((int)RunKjataSummon);
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that leads the camera through the summon Kjata.
 * HOW: Gives the new task its script, the matrix of the scene and the actor that is used when
 *      the script names none.
 * Entry: the script, the matrix its places are turned by, and the actor.
 * Exit: nothing. */
/* @implements 0x004F997D ff7 StartKjataCameraScript */
void StartKjataCameraScript(int scriptArg, int sceneMatrix, int summoner)
{
    ScriptedEffectTask *cameraTask;

    cameraTask = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunKjataCameraScript)];
    cameraTask->script = (s16 *)scriptArg;
    cameraTask->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    cameraTask->actorOrPage = summoner;
}

/* WHAT IT DOES: Leads the camera through the summon Kjata: moves its eye and the point it looks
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
/* @implements 0x004F99BD ff7 RunKjataCameraScript */
void RunKjataCameraScript(void)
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
            kjataEyeFrames = 0;
            kjataTargetFrames = 0;
            kjataEyeActor = 0xffff;
            kjataTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!kjataEyeFrames || !kjataTargetFrames) {
            opcode = *cameraTask->script;
            cameraTask->script++;
            if (opcode & 0x40) {
                kjataCameraTrack = (KjataCameraTrack *)&kjataEyeTrack;
                kjataOtherTrack = (KjataCameraTrack *)&kjataTargetTrack;
            } else {
                kjataCameraTrack = (KjataCameraTrack *)&kjataTargetTrack;
                kjataOtherTrack = (KjataCameraTrack *)&kjataEyeTrack;
            }
            kjataCameraTrack->command = opcode & ~0xc0;
            switch ((u32)kjataCameraTrack->command) {
            case 0:
                kjataCameraTrack->framesLeft = ReadKjataCameraLength((int *)((int)cameraTask + 12));
                break;
            case 1:
                kjataCameraTrack->x = *cameraTask->script;
                cameraTask->script++;
                kjataCameraTrack->y = *cameraTask->script;
                cameraTask->script++;
                kjataCameraTrack->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                kjataCameraTrack->framesLeft = ReadKjataCameraLength((int *)((int)cameraTask + 12));
                kjataCameraTrack->stepX = (*cameraTask->script - kjataCameraTrack->x) / kjataCameraTrack->framesLeft;
                cameraTask->script++;
                kjataCameraTrack->stepY = (*cameraTask->script - kjataCameraTrack->y) / kjataCameraTrack->framesLeft;
                cameraTask->script++;
                kjataCameraTrack->stepZ = (*cameraTask->script - kjataCameraTrack->z) / kjataCameraTrack->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                vectorHeld->x = kjataOtherTrack->x - kjataCameraTrack->x;
                vectorHeld->y = kjataOtherTrack->y - kjataCameraTrack->y;
                vectorHeld->z = kjataOtherTrack->z - kjataCameraTrack->z;
                kjataCameraTrack->distance = PsxSquareRoot0(vectorHeld->x * vectorHeld->x + vectorHeld->y * vectorHeld->y + vectorHeld->z * vectorHeld->z);
                *(Block8 *)((char *)kjataCameraTrack + 24) = *(Block8 *)((char *)kjataCameraTrack + 16);
                kjataCameraTrack->framesLeft = ReadKjataCameraLength((int *)((int)cameraTask + 12));
                vectorHeld->x = *cameraTask->script;
                cameraTask->script++;
                vectorHeld->y = *cameraTask->script;
                cameraTask->script++;
                vectorHeld->z = *cameraTask->script;
                cameraTask->script++;
                kjataCameraTrack->stepX = (vectorHeld->x - kjataCameraTrack->x) / kjataCameraTrack->framesLeft;
                kjataCameraTrack->stepY = (vectorHeld->y - kjataCameraTrack->y) / kjataCameraTrack->framesLeft;
                kjataCameraTrack->stepZ = (vectorHeld->z - kjataCameraTrack->z) / kjataCameraTrack->framesLeft;
                switch (kjataOtherTrack->command) {
                case 2:
                    targetPoint->x = kjataOtherTrack->x + kjataOtherTrack->stepX * kjataOtherTrack->framesLeft;
                    targetPoint->y = kjataOtherTrack->y + kjataOtherTrack->stepY * kjataOtherTrack->framesLeft;
                    targetPoint->z = kjataOtherTrack->z + kjataOtherTrack->stepZ * kjataOtherTrack->framesLeft;
                    break;
                default:
                    targetPoint->x = kjataOtherTrack->x;
                    targetPoint->y = kjataOtherTrack->y;
                    targetPoint->z = kjataOtherTrack->z;
                }
                vectorHeld->x -= targetPoint->x;
                vectorHeld->y -= targetPoint->y;
                vectorHeld->z -= targetPoint->z;
                kjataCameraTrack->distanceStep = (PsxSquareRoot0(vectorHeld->x * vectorHeld->x + vectorHeld->y * vectorHeld->y + vectorHeld->z * vectorHeld->z) - kjataCameraTrack->distance) / kjataCameraTrack->framesLeft;
                break;
            case 4:
                kjataCameraTrack->framesLeft = ReadKjataCameraLength((int *)((int)cameraTask + 12));
                vectorHeld->x = *cameraTask->script - kjataCameraTrack->x;
                cameraTask->script++;
                vectorHeld->y = *cameraTask->script - kjataCameraTrack->y;
                cameraTask->script++;
                vectorHeld->z = *cameraTask->script - kjataCameraTrack->z;
                cameraTask->script++;
                kjataCameraTrack->baseX = (vectorHeld->x - kjataCameraTrack->stepX * kjataCameraTrack->framesLeft) * 2 / (kjataCameraTrack->framesLeft * kjataCameraTrack->framesLeft);
                kjataCameraTrack->baseY = (vectorHeld->y - kjataCameraTrack->stepY * kjataCameraTrack->framesLeft) * 2 / (kjataCameraTrack->framesLeft * kjataCameraTrack->framesLeft);
                kjataCameraTrack->baseZ = (vectorHeld->z - kjataCameraTrack->stepZ * kjataCameraTrack->framesLeft) * 2 / (kjataCameraTrack->framesLeft * kjataCameraTrack->framesLeft);
                break;
            case 5:
                kjataCameraTrack->framesLeft = ReadKjataCameraLength((int *)((int)cameraTask + 12));
                kjataCameraTrack->easeStrength = *cameraTask->script;
                cameraTask->script++;
                kjataCameraTrack->distance = 0;
                kjataCameraTrack->distanceStep = 0x1000 / kjataCameraTrack->framesLeft;
                kjataCameraTrack->baseX = kjataCameraTrack->x;
                kjataCameraTrack->baseY = kjataCameraTrack->y;
                kjataCameraTrack->baseZ = kjataCameraTrack->z;
                kjataCameraTrack->stepX = *cameraTask->script - kjataCameraTrack->x;
                cameraTask->script++;
                kjataCameraTrack->stepY = *cameraTask->script - kjataCameraTrack->y;
                cameraTask->script++;
                kjataCameraTrack->stepZ = *cameraTask->script - kjataCameraTrack->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(kjataCameraTrack->actor = *cameraTask->script++)) {
                    kjataCameraTrack->actor = cameraTask->actorOrPage;
                }
                kjataCameraTrack->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                kjataCameraTrack->actor = 0xffff;
                break;
            case 9:
                kjataCameraTrack->framesLeft = ReadKjataCameraLength((int *)((int)cameraTask + 12));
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
        kjataCameraTrack = (KjataCameraTrack *)&kjataEyeTrack;
        kjataOtherTrack = (KjataCameraTrack *)&kjataTargetTrack;
        for (track = 0; track < 2; track++) {
            switch ((u32)kjataCameraTrack->command) {
            case 0:
                break;
            case 4:
                kjataCameraTrack->stepX += kjataCameraTrack->baseX;
                kjataCameraTrack->stepY += kjataCameraTrack->baseY;
                kjataCameraTrack->stepZ += kjataCameraTrack->baseZ;
            case 2:
                kjataCameraTrack->x += kjataCameraTrack->stepX;
                kjataCameraTrack->y += kjataCameraTrack->stepY;
                kjataCameraTrack->z += kjataCameraTrack->stepZ;
                break;
            case 3:
                kjataCameraTrack->baseX += kjataCameraTrack->stepX;
                kjataCameraTrack->baseY += kjataCameraTrack->stepY;
                kjataCameraTrack->baseZ += kjataCameraTrack->stepZ;
                kjataCameraTrack->distance += kjataCameraTrack->distanceStep;
                rotated->x = kjataOtherTrack->x - kjataCameraTrack->baseX;
                rotated->y = kjataOtherTrack->y - kjataCameraTrack->baseY;
                rotated->z = kjataOtherTrack->z - kjataCameraTrack->baseZ;
                PsxVectorNormalS(rotated, vectorHeld);
                kjataCameraTrack->x = kjataOtherTrack->x - (vectorHeld->x * kjataCameraTrack->distance >> 12);
                kjataCameraTrack->y = kjataOtherTrack->y - (vectorHeld->y * kjataCameraTrack->distance >> 12);
                kjataCameraTrack->z = kjataOtherTrack->z - (vectorHeld->z * kjataCameraTrack->distance >> 12);
                break;
            case 5:
                kjataCameraTrack->distance += kjataCameraTrack->distanceStep;
                eased = kjataCameraTrack->distance;
                eased = EaseKjataValue(eased, kjataCameraTrack->easeStrength);
                kjataCameraTrack->x = kjataCameraTrack->baseX + (kjataCameraTrack->stepX * eased >> 12);
                kjataCameraTrack->y = kjataCameraTrack->baseY + (kjataCameraTrack->stepY * eased >> 12);
                kjataCameraTrack->z = kjataCameraTrack->baseZ + (kjataCameraTrack->stepZ * eased >> 12);
            }
            kjataCameraTrack->framesLeft--;
            kjataCameraTrack = (KjataCameraTrack *)&kjataTargetTrack;
            kjataOtherTrack = (KjataCameraTrack *)&kjataEyeTrack;
        }
    }
    if (cameraTask->parentMatrix) {
        if (kjataEyeTrack != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (kjataEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&kjataEyePoint, rotated, &projectionFlags);
                cameraEyeX = rotated->x;
                cameraEyeY = rotated->y;
                cameraEyeZ = rotated->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&kjataEyePoint, rotated);
                if (kjataEyeBone != -1) {
                    GetActorBonePosition(kjataEyeActor, kjataEyeBone, (PointWork *)vectorHeld);
                } else {
                    vectorHeld->x = battleActorStates[kjataEyeActor].x;
                    vectorHeld->y = battleActorStates[kjataEyeActor].y;
                    vectorHeld->z = battleActorStates[kjataEyeActor].z;
                }
                cameraEyeX = rotated->x + vectorHeld->x;
                cameraEyeY = rotated->y + vectorHeld->y;
                cameraEyeZ = rotated->z + vectorHeld->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (kjataTargetTrack != 9) {
            if (kjataTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&kjataTargetPoint, rotated, &projectionFlags);
                cameraTargetX = rotated->x;
                cameraTargetY = rotated->y;
                cameraTargetZ = rotated->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&kjataTargetPoint, rotated);
                if (kjataTargetBone != -1) {
                    GetActorBonePosition(kjataTargetActor, kjataTargetBone, (PointWork *)vectorHeld);
                } else {
                    vectorHeld->x = battleActorStates[kjataTargetActor].x;
                    vectorHeld->y = battleActorStates[kjataTargetActor].y;
                    vectorHeld->z = battleActorStates[kjataTargetActor].z;
                }
                cameraTargetX = rotated->x + vectorHeld->x;
                cameraTargetY = rotated->y + vectorHeld->y;
                cameraTargetZ = rotated->z + vectorHeld->z;
            }
        }
    } else {
        if (kjataEyeTrack != 9) {
            *(int *)&cameraEyeX = kjataEyePoint;
            *(int *)&cameraEyeZ = kjataEyePointZ;
        }
        if (kjataTargetTrack != 9) {
            *(int *)&cameraTargetX = kjataTargetPoint;
            *(int *)&cameraTargetZ = kjataTargetPointZ;
        }
    }
}

/* WHAT IT DOES: Reads how many frames a command of Kjata's camera script lasts.
 * HOW: A number below 0 stands for a value from a list, taken with the number without its sign.
 * Entry: where the pointer to the script is kept.
 * Exit: the number of frames; the pointer stands behind the word. */
/* @implements 0x004FA903 ff7 ReadKjataCameraLength */
s16 ReadKjataCameraLength(int *scriptPointer)
{
    int length;

    length = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (length < 0) {
        length = kjataCameraLengths[-length];
    }
    return length;
}

/* WHAT IT DOES: Softens the start or the end of a movement in the summon Kjata, of the camera
 *      and of the effects.
 * HOW: Puts the progress through a quarter of a sine wave as many times as the high byte of the
 *      strength says: from the end when the strength is below 0, so that the start is soft, and
 *      from the start otherwise, so that the end is soft. The low byte then mixes this with the
 *      even progress.
 * Entry: the progress from 0 to 0x1000 and the strength.
 * Exit: the softened progress. */
/* @implements 0x004FA93D ff7 EaseKjataValue */
int EaseKjataValue(int progress, int strength)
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

/* WHAT IT DOES: Leads the whole scene of the summon Kjata: starts each part on its frame.
 * HOW: The stage goes dark yellow while the screen turns white for a moment. On frame 5
 *      lightning starts to fall, on 65 it has become a shell of triangles, on 90 and 95 rays
 *      and a flash come out of it, on 120 its lights run together, on 135 a glow turns on the
 *      ground with bursts around it, on 165 ten lights jump away from it, on 215 the circle
 *      opens and on 229 Kjata appears in it. On 260 the wave starts, with every enemy place
 *      riding on it, and on 268 the ground shakes. On 305 the targets show the hit. Frame 335
 *      brings the stage back, frees the picture of the ground and the sounds and ends the task.
 *      Between the parts the colour the stage fades to is changed three times. Nothing starts
 *      while the battle is paused, but the matrix of the scene is still worked out for the
 *      other tasks.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FAA1C ff7 RunKjataSummon */
void RunKjataSummon(void)
{
    int curNotUsed;
    MovingEffectTask *newTask;
    int ownUnused;
    int actor;
    ImpactRecord *message;
    EffectTask *sceneTask;
    int oneTime;
    int unused[2];

    sceneTask = &effectTasks[currentEffectTask];
    if (!(kjataSceneWorkReady & 1)) {
        kjataSceneWorkReady |= 1;
        kjataSceneWork = GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&kjataSceneMatrix, (PsxMatrixNode *)kjataSceneView);
    if (battlePaused) {
    } else {
        oneTime = sceneTask->frame;
        if (oneTime < 5) {
            if (!oneTime) {
                stageColourRed = 64;
                stageColourGreen = 64;
                stageColourBlue = 0;
                FadeStageBrightness(0xa00, 5);
                StartEffectTask((int)FlashKjataScreenWhite);
            }
        } else {
            oneTime -= 5;
            if (oneTime < 10) {
                if (!oneTime) {
                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartKjataLightning)];
                    newTask->state = 10;
                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataLightning)];
                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartKjataFlashes)];
                }
                if (oneTime == 5) {
                    PlayEffectSound(34, 64, 1);
                }
            } else {
                oneTime -= 10;
                if (oneTime < 35) {
                    if (!oneTime) {
                        StartEffectTask((int)MeasureKjataShell);
                    }
                } else {
                    oneTime -= 35;
                    if (oneTime < 30) {
                        if (oneTime == 15) {
                            StartKjataStageColour((int *)kjataShellStageColour, 5);
                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataShell)];
                        }
                    } else {
                        oneTime -= 30;
                        if (oneTime < 20) {
                            if (oneTime == 10) {
                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartKjataRays)];
                                PlayEffectSound(34, 64, 0);
                            }
                            if (oneTime == 15) {
                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataShellFlash)];
                                newTask->x = 0;
                                newTask->y = 0xfc18;
                                newTask->z = 0;
                            }
                        } else {
                            oneTime -= 20;
                            if (oneTime < 20) {
                            } else {
                                oneTime -= 20;
                                if (oneTime < 15) {
                                    if (!oneTime) {
                                        StartKjataStageColour((int *)kjataGroundStageColour, 5);
                                        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataGatheringLights)];
                                    }
                                } else {
                                    oneTime -= 15;
                                    if (oneTime < 30) {
                                        if (!oneTime) {
                                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataGroundGlow)];
                                            newTask->z = 0;
                                            newTask->y = 0;
                                            newTask->x = 0;
                                            newTask->stepZ = 0;
                                            newTask->stepY = 0;
                                            newTask->stepX = 0;
                                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartKjataGroundBursts)];
                                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartKjataGlints)];
                                        }
                                    } else {
                                        oneTime -= 30;
                                        if (oneTime < 25) {
                                            if (!oneTime) {
                                                StartKjataStageColour((int *)kjataJumperStageColour, 5);
                                                ClearKjataTrailLights();
                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartKjataJumpingLights)];
                                            }
                                            if (oneTime == 1) {
                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataTrailLights)];
                                            }
                                            if (!oneTime) {
                                                message = NewEffectMessage(7);
                                                message->angle = 4;
                                                message->pattern = (int)kjataDirectionMemory;
                                            }
                                            if (oneTime == 15) {
                                                PlayEffectSound(34, 64, 2);
                                                UnloadSoundEffect(623, 1);
                                                UnloadSoundEffect(624, 1);
                                                UnloadSoundEffect(625, 1);
                                            }
                                        } else {
                                            oneTime -= 25;
                                            if (oneTime < 25) {
                                            } else {
                                                oneTime -= 25;
                                                if (oneTime < 15) {
                                                    if (!oneTime) {
                                                        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataCircle)];
                                                        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartKjataCircleRays)];
                                                    }
                                                    if (oneTime == 14) {
                                                        message = NewEffectMessage(1);
                                                        PsxSetRotMatrix((PsxTurnMatrix *)&kjataSceneMatrix);
                                                        PsxSetTransMatrix((PsxMatrixNode *)&kjataSceneMatrix);
                                                        PsxRotTrans((EffectScratchVector *)kjataAppearPlace, (EffectScratchWork *)kjataSceneWork, (int *)((int)kjataSceneWork + 16));
                                                        message->x = kjataSceneWork->corner0X;
                                                        message->y = kjataSceneWork->corner0Z;
                                                        message->z = kjataSceneWork->corner1X;
                                                        message->angle = kjataSceneYaw + 0x800;
                                                        summonActorScale = 0xd00;
                                                    }
                                                } else {
                                                    oneTime -= 15;
                                                    if (oneTime < 30) {
                                                        if (!oneTime) {
                                                            FadeStageBrightness(0, 10);
                                                        }
                                                    } else {
                                                        oneTime -= 30;
                                                        if (oneTime < 45) {
                                                            if (!oneTime) {
                                                                StartEffectTask((int)RunKjataGroundWave);
                                                                ForEachTarget(0x3f0, 0, 0, (int)StartKjataWaveRider);
                                                            }
                                                            if (oneTime == 8) {
                                                                StartKjataShake(120, 0, 20, 10);
                                                                PlayEffectSound(34, 64, 3);
                                                                UnloadSoundEffect(626, 0);
                                                                UnloadSoundEffect(627, 0);
                                                                UnloadSoundEffect(628, 0);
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
        oneTime -= 45;
        if (oneTime < 30) {
            if (!oneTime) {
                for (actor = 0; actor < 10; actor++) {
                    if (kjataTargets & 1 << actor) {
                        ShowTargetHit(actor);
                    }
                }
            }
            if (oneTime == 28) {
                message = NewEffectMessage(2);
            }
        } else {
            stageHideFlags = 0;
            sceneTask->state = 0xffff;
            if (kjataGroundPictureSlot >= 0) {
                ReleaseEffectTexture(kjataGroundPictureSlot);
                kjataGroundPictureSlot = -1;
            }
            UnloadSoundEffect(629, 2);
            UnloadSoundEffect(630, 2);
            UnloadSoundEffect(631, 2);
            UnloadSoundEffect(632, 3);
            UnloadSoundEffect(633, 3);
            UnloadSoundEffect(634, 3);
        }
        sceneTask->frame++;
    }
}

/* Four bytes that are copied whole. */
struct TaskWord {
    u8 bytes[4];
};

/* WHAT IT DOES: Starts a task that moves the shared colour to a new one.
 * HOW: The task gets the present colour, the new one as one word, and a step so that it takes
 *      the given number of frames. The shared colour is the one the stage fades to.
 * Entry: the colour, the number of frames.
 * Exit: nothing. */
/* @implements 0x004FB0DF ff7 StartKjataStageColour */
void StartKjataStageColour(int *goalColour, int frames)
{
    SlashEffectTask *colourTask;

    colourTask = (SlashEffectTask *)&effectTasks[StartEffectTask((int)RunKjataStageColour)];
    colourTask->red = stageColourRed;
    colourTask->green = stageColourGreen;
    colourTask->blue = stageColourBlue;
    *(TaskWord *)&colourTask->goalColour = *(TaskWord *)goalColour;
    colourTask->progress = 0;
    colourTask->progressStep = 0x1000 / frames;
}

/* WHAT IT DOES: Moves the colour the stage fades to one step on.
 * HOW: Mixes the old colour with the new one. Ends when the new colour is reached.
 * Entry: none; reads the running effect task.
 * Exit: the colour the stage fades to is set. */
/* @implements 0x004FB149 ff7 RunKjataStageColour */
void RunKjataStageColour(void)
{
    u8 mixedColour[4];
    RisingSpriteTask *colourTask;

    colourTask = (RisingSpriteTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        colourTask->progress += colourTask->progressStep;
        if (colourTask->progress >= 0x1000) {
            colourTask->progress = 0x1000;
            colourTask->state = 0xffff;
        }
        PsxSetFarColour(colourTask->goalRed, colourTask->goalGreen, colourTask->goalBlue);
        PsxDpqColour((ColourBytes *)((int)colourTask + 4), colourTask->progress, (ColourBytes *)mixedColour);
        stageColourRed = mixedColour[0];
        stageColourGreen = mixedColour[1];
        stageColourBlue = mixedColour[2];
    }
}

/* WHAT IT DOES: Starts the bolts of lightning that fall down.
 * HOW: Two in each frame until ten have started; the count is kept in the word that ends the
 *      task. Each starts 10,000 units up and falls 1000 a step. The direction it leans to goes
 *      round by 512 to 1535 from one bolt to the next, and how far it leans is left to chance.
 * Entry: none; reads the running effect task; its state is the number of bolts left.
 * Exit: nothing. */
/* @implements 0x004FB203 ff7 StartKjataLightning */
void StartKjataLightning(void)
{
    int randomSlantWord;
    MovingEffectTask *newTask;
    int index;
    EffectTask *starter;
    int sideSpeed;

    starter = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (!(starter->frame % 1)) {
        for (index = 0; index < 2; index++) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)GrowKjataLightning)];
            newTask->z = 0;
            newTask->x = 0;
            newTask->y = 0xd8f0;
            kjataBoltDirection = kjataBoltDirection + (rand() & 0x3ff) + 512;
            if (0) {
                randomSlantWord = 800;
            } else {
                randomSlantWord = rand() % 700 + 100;
            }
            sideSpeed = randomSlantWord;
            newTask->stepX = sideSpeed * PsxSin(kjataBoltDirection) >> 12;
            newTask->stepY = 1000;
            newTask->stepZ = sideSpeed * PsxCos(kjataBoltDirection) >> 12;
            newTask->stepC = 10;
            starter->state--;
            if (!starter->state) {
                starter->state = 0xffff;
                return;
            }
        }
    }
    starter->frame++;
}

/* WHAT IT DOES: Lets one bolt of lightning grow by two pieces a frame.
 * HOW: A bolt is a chain of nodes, each knowing the one before it. The first node gives the
 *      bolt its own swing record. Each new node takes the bolt's place, which slows down
 *      sideways by an eighth, and gets a chance picture, swing and width; the mark for a tip is
 *      taken off the node before. When the tenth node touches the ground it starts to throw
 *      sparks. Then, and each time a branch is finished, the bolt goes back a chance number of
 *      nodes and grows on from there, turned to the side by a chance angle. It ends after 14
 *      nodes behind the first. The word that ends the task holds the number of the last node.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FB36C ff7 GrowKjataLightning */
void GrowKjataLightning(void)
{
    int curSideTurn;
    int nodeWidth;
    int nodeSwing;
    int firstWidthHere;
    int startSwing;
    int unused;
    int piece;
    KjataLightningNode *nodeHeld;
    MovingEffectTask *ownBolt;
    KjataNewSwing *swingRecord;
    int nodesBackNow;

    ownBolt = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(kjataGrowWorkReady & 1)) {
        kjataGrowWorkReady |= 1;
        kjataGrowWork = GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    nodeHeld = &kjataLightningNodes[kjataNodeCount];
    if (!ownBolt->frame) {
        nodeHeld->previousNode = 0;
        nodeHeld->picture = (rand() & 0xf) + 16;
        nodeHeld->bolt = kjataBoltCount;
        nodeHeld->x = ownBolt->x;
        nodeHeld->y = ownBolt->y;
        nodeHeld->z = ownBolt->z;
        nodeHeld->swingAngleB = 0;
        nodeHeld->swingAngleA = 0;
        if (0) {
            startSwing = 500;
        } else {
            startSwing = rand() % 500;
        }
        nodeHeld->swingDistance = startSwing;
        if (0) {
            firstWidthHere = 0x5dc;
        } else {
            firstWidthHere = rand() % 300 + 0x4b0;
        }
        nodeHeld->width = firstWidthHere;
        nodeHeld->sparkTime = 0;
        nodeHeld++;
        swingRecord = (KjataNewSwing *)(kjataBoltCount * 12 + (int)kjataBoltSwings);
        swingRecord->speedAngleB = 0;
        swingRecord->speedAngleA = 0;
        swingRecord->distanceSpeedAngle = 0;
        swingRecord->widthSpeedAngle = 0;
        ownBolt->state = kjataNodeCount;
        kjataNodeCount++;
        kjataBoltCount++;
    }
    for (piece = 0; piece < 2; piece++) {
        ownBolt->x += ownBolt->stepX;
        ownBolt->y += ownBolt->stepY;
        ownBolt->z += ownBolt->stepZ;
        ownBolt->stepX = ownBolt->stepX * 0xe00 >> 12;
        ownBolt->stepZ = ownBolt->stepZ * 0xe00 >> 12;
        nodeHeld->previousNode = ownBolt->state;
        nodeHeld->picture = rand() & 0xf | 0x10;
        nodeHeld->x = ownBolt->x;
        nodeHeld->y = ownBolt->y;
        nodeHeld->z = ownBolt->z;
        nodeHeld->swingAngleB = 0;
        nodeHeld->swingAngleA = 0;
        if (0) {
            nodeSwing = 500;
        } else {
            nodeSwing = rand() % 500;
        }
        nodeHeld->swingDistance = nodeSwing;
        if (0) {
            nodeWidth = 0x5dc;
        } else {
            nodeWidth = rand() % 300 + 0x4b0;
        }
        nodeHeld->width = nodeWidth;
        nodeHeld->sparkTime = 0;
        kjataLightningNodes[ownBolt->state].picture &= 0xf;
        ownBolt->state = kjataNodeCount;
        kjataNodeCount++;
        ownBolt->frame++;
        if (ownBolt->frame >= 14) {
            ownBolt->state = 0xffff;
            break;
        }
        ownBolt->stepC--;
        if (!ownBolt->stepC) {
            if (ownBolt->frame == 10) {
                nodeHeld->picture &= 0xf;
                nodeHeld->sparkTime = 128;
            }
            nodesBackNow = rand() % (14 - ownBolt->frame) + 1;
            for (piece = 0; piece < nodesBackNow + 1; piece++) {
                ownBolt->state = kjataLightningNodes[ownBolt->state].previousNode;
            }
            ownBolt->x = kjataLightningNodes[ownBolt->state].x;
            ownBolt->y = kjataLightningNodes[ownBolt->state].y;
            ownBolt->z = kjataLightningNodes[ownBolt->state].z;
            kjataGrowWork->corner0X = ownBolt->x - kjataLightningNodes[kjataLightningNodes[ownBolt->state].previousNode].x;
            kjataGrowWork->corner0Y = ownBolt->y - kjataLightningNodes[kjataLightningNodes[ownBolt->state].previousNode].y;
            kjataGrowWork->corner0Z = ownBolt->z - kjataLightningNodes[kjataLightningNodes[ownBolt->state].previousNode].z;
            kjataGrowWork->corner1X = 0;
            kjataGrowWork->corner1Y = 0;
            if (0) {
                curSideTurn = 512;
            } else {
                curSideTurn = rand() % 384 + 128;
            }
            kjataGrowWork->corner1Z = curSideTurn;
            if (kjataGrowWork->corner0X < 0) {
                kjataGrowWork->corner1Z = -kjataGrowWork->corner1Z;
            }
            PsxRotMatrixYXZ((EffectScratchVector *)((int)kjataGrowWork + 8), (PsxMatrix *)((int)kjataGrowWork + 16));
            PsxApplyMatrixSV((PsxMatrix *)((int)kjataGrowWork + 16), (EffectScratchVector *)kjataGrowWork, (PointWork *)((int)ownBolt + 12));
            ownBolt->stepC = nodesBackNow;
        }
        nodeHeld++;
    }
}

/* WHAT IT DOES: Draws the lightning and turns it into the shell.
 * HOW: For 45 frames the bolts swing and are drawn. Then they are cut into triangles, which fly
 *      to their places around the shell in 15 frames, turning once. While they fly, the picture
 *      of the lightning fades and that of the shell comes; nothing is drawn in the first half
 *      of this, before the change of the picture starts.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FB8D3 ff7 RunKjataLightning */
void RunKjataLightning(void)
{
    int blend;
    int unused;
    int progress;
    int eased;
    EffectTask *lightningAt;
    int time;

    lightningAt = &effectTasks[currentEffectTask];
    if (!(kjataLightningWorkReady & 1)) {
        kjataLightningWorkReady |= 1;
        kjataLightningWork = (EffectScratchVector *)GetScratchpad(0);
    }
    time = lightningAt->frame;
    if (time < 45) {
        if (!battlePaused) {
            SwingKjataLightning();
        }
        DrawKjataLightning();
    } else {
        time -= 45;
        if (time < 15) {
            if (!time) {
                CutKjataLightning();
            }
            progress = (time << 12) / 15;
            eased = EaseKjataValue(progress, 960);
            blend = progress < 0x800 ? 0 : progress - 0x800;
            PsxCompMatrix((PsxMatrix *)kjataSceneView, kjataShellMatrix, (PsxMatrixNode *)((int)kjataLightningWork + 24));
            kjataLightningWork->x = 0 * time >> 12;
            kjataLightningWork->y = progress << 12 >> 12;
            kjataLightningWork->z = 0 * time >> 12;
            PsxRotMatrixYXZ(kjataLightningWork, (PsxMatrix *)((int)kjataLightningWork + 54));
            kjataLightningWork->scaleZ = (0 * time >> 12) + 0x1000;
            kjataLightningWork->scaleY = kjataLightningWork->scaleZ;
            kjataLightningWork->scaleX = kjataLightningWork->scaleY;
            PsxScaleMatrix((PsxMatrix *)((int)kjataLightningWork + 54), (ScaleWork *)((int)kjataLightningWork + 8));
            SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(29, kjataSet));
            SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(30, kjataSet));
            battlePacketPointer = DrawKjataLightningShell((KjataMeshRequest *)kjataShellRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer, kjataBoltPlaces, kjataScatterDirections, kjataBoltTextures, eased, blend, (PsxMatrix *)((int)kjataLightningWork + 24), (PsxMatrix *)((int)kjataLightningWork + 54));
        } else {
            lightningAt->state = 0xffff;
            return;
        }
    }
    if (!battlePaused) {
        lightningAt->frame++;
    }
}

/* WHAT IT DOES: Draws the triangles of the shell on their way from the lightning.
 * HOW: Each triangle is drawn round its own middle with one common turn. Its place is mixed
 *      from its place in the lightning and its place at the shell with the direction added. It
 *      is drawn twice, once with the picture of the lightning and once with its own, each as
 *      bright as the change of the picture says. When that change is 0 the triangle is left out
 *      altogether.
 * Entry: the request, the depth table, the depth shift and the next packet, which are not used;
 *        the places in the lightning, the directions, the texture places of the lightning, how
 *        far the way and the change of the picture have gone, the matrix of the shell and the
 *        matrix of one triangle.
 * Exit: the place behind the last packet. */
/* @implements 0x004FBB1C ff7 DrawKjataLightningShell */
PsxTexturedPacket *DrawKjataLightningShell(KjataMeshRequest *request, int orderingTable, int depthShift, int nextPacket, KjataBoltPlace *boltPlaces, KjataTriangleVector *directions, KjataTriangleVector *boltTextures, s16 progress, s16 blend, PsxMatrix *shellMatrix, PsxMatrix *triangleMatrix)
{
    int oneAverageDepth;
    PsxTurnMatrix *matrix;
    int notUsed;
    PsxTexturedPacket *trianglePacket;
    int triangleHeld;
    ScratchCorners *cornersNow;
    KjataFlyingTriangle *faceDataUsed;
    int projectionFlags[2];
    int ownColour[2];
    int count;
    PsxShortVector *corner2;
    int cornerBase;
    s16 onePage;
    PsxShortVector *secondCorner;
    int unusedNow;
    PsxShortVector *corner0;

    PsxSetFarColour(0, 0, 0);
    cornersNow = GetScratchpad(192);
    matrix = (PsxTurnMatrix *)((int)cornersNow + 40);
    cornerBase = (int)request->model + 4;
    faceDataUsed = (KjataFlyingTriangle *)(cornerBase + *request->model);
    trianglePacket = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = faceDataUsed->corner0;
    *(int *)&faceDataUsed += 2;
    onePage = faceDataUsed->corner0 & 0x19f | request->texturePage;
    *(int *)&faceDataUsed += 2;
    corner0 = (PsxShortVector *)(cornerBase + faceDataUsed->corner0);
    secondCorner = (PsxShortVector *)(cornerBase + faceDataUsed->corner1);
    corner2 = (PsxShortVector *)(cornerBase + faceDataUsed->corner2);
    for (triangleHeld = 0; triangleHeld < count; triangleHeld++) {
        cornersNow->centerX = (corner0->x + secondCorner->x + corner2->x) / 3;
        cornersNow->centerY = (corner0->y + secondCorner->y + corner2->y) / 3;
        cornersNow->centerZ = (corner0->z + secondCorner->z + corner2->z) / 3;
        cornersNow->corner0X = corner0->x - cornersNow->centerX;
        cornersNow->corner0Y = corner0->y - cornersNow->centerY;
        cornersNow->corner0Z = corner0->z - cornersNow->centerZ;
        cornersNow->corner1X = secondCorner->x - cornersNow->centerX;
        cornersNow->corner1Y = secondCorner->y - cornersNow->centerY;
        cornersNow->corner1Z = secondCorner->z - cornersNow->centerZ;
        cornersNow->corner2X = corner2->x - cornersNow->centerX;
        cornersNow->corner2Y = corner2->y - cornersNow->centerY;
        cornersNow->corner2Z = corner2->z - cornersNow->centerZ;
        triangleMatrix->transX = (cornersNow->centerX + directions->x) * progress + boltPlaces->x * (0x1000 - progress) >> 12;
        triangleMatrix->transY = (cornersNow->centerY + directions->y) * progress + boltPlaces->y * (0x1000 - progress) >> 12;
        triangleMatrix->transZ = (cornersNow->centerZ + directions->z) * progress + boltPlaces->z * (0x1000 - progress) >> 12;
        boltPlaces++;
        directions++;
        PsxCompMatrix(shellMatrix, (char *)triangleMatrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        GteLoadVertices(cornersNow, (TracedPoint *)((int)cornersNow + 8), (TracedPoint *)((int)cornersNow + 16));
        GteTransformTriangle();
        corner0 = (PsxShortVector *)(cornerBase + faceDataUsed->nextCorner0);
        secondCorner = (PsxShortVector *)(cornerBase + faceDataUsed->nextCorner1);
        corner2 = (PsxShortVector *)(cornerBase + faceDataUsed->nextCorner2);
        GteStoreFlag(projectionFlags);
        if (!(projectionFlags[0] & 0x60000)) {
            trianglePacket->tag = 0x7000000;
            GteStoreAverageDepth(&oneAverageDepth);
            trianglePacket->texturePage = 44;
            ownColour[0] = 0x808080;
            PsxDpqColour((ColourBytes *)ownColour, blend, (ColourBytes *)ownColour);
            trianglePacket->colour = ownColour[0] | 0x26000000;
            trianglePacket->uv0 = *(u16 *)&boltTextures->x | 0x78080000;
            trianglePacket->uv1 = boltTextures->y;
            trianglePacket->uv2 = boltTextures->z;
            if (blend) {
                trianglePacket->tag = 0x7000000;
                DrawPsxPrimitive((PsxPacket *)trianglePacket);
                trianglePacket->texturePage = onePage;
                ownColour[0] = faceDataUsed->brightness;
                ownColour[0] = ownColour[0] | ownColour[0] * 256 | ownColour[0] << 16;
                PsxDpqColour((ColourBytes *)ownColour, 0x1000 - blend, (ColourBytes *)ownColour);
                trianglePacket->colour = ownColour[0] | 0x26000000;
                trianglePacket->uv0 = faceDataUsed->uv0;
                trianglePacket->uv1 = faceDataUsed->uv1;
                trianglePacket->uv2 = faceDataUsed->uv2;
                DrawPsxPrimitive((PsxPacket *)trianglePacket);
            }
        }
        *(int *)&faceDataUsed += 16;
        *(int *)&boltTextures += 6;
    }
    return trianglePacket;
}

/* WHAT IT DOES: Draws all bolts of lightning and lets their tips throw sparks.
 * HOW: The middle of each node is moved by two circular swings and kept in a list of 150
 *      places. A node with one before it is drawn as an upright textured quad between the two,
 *      its picture taken from a table of 32. Every third frame a node that touches the ground
 *      starts a spark at the end of its quad.
 * Entry: none; reads the nodes.
 * Exit: the next packet is set. */
/* @implements 0x004FBFB8 ff7 DrawKjataLightning */
void DrawKjataLightning(void)
{
    int sparkSizeNow;
    PsxFacePacket *packet;
    ShownEffectTask *spark;
    int notUsed;
    int oneIndex;
    int nodeBefore;
    s16 myPlaces[2];
    s16 swungPlacesZ[598];
    u8 textureRow;
    int picture;
    u8 pictureColumnKept;
    KjataLightningNode *nodeAt;
    int previous;

    if (!(kjataBoltWorkReady & 1)) {
        kjataBoltWorkReady |= 1;
        kjataBoltWork = (QuadCorners *)GetScratchpad(0);
    }
    packet = (PsxFacePacket *)GetPrimitiveBuffer();
    PsxSetRotMatrix((PsxTurnMatrix *)kjataSceneView);
    PsxSetTransMatrix((PsxMatrixNode *)kjataSceneView);
    UpdateGteMatrices();
    nodeAt = (KjataLightningNode *)&kjataLightningNodes[0].previousNode;
    for (oneIndex = 0; oneIndex < kjataNodeCount; oneIndex++) {
        *(s16 *)((char *)myPlaces + oneIndex * 8) = nodeAt->x + (PsxSin(nodeAt->swingAngleA) * nodeAt->swingDistance >> 12) + (PsxSin(nodeAt->swingAngleB) * nodeAt->swingDistance >> 12);
        *(s16 *)((char *)myPlaces + oneIndex * 8 + 2) = nodeAt->y;
        *(s16 *)((char *)swungPlacesZ + oneIndex * 8) = nodeAt->z + (PsxCos(nodeAt->swingAngleA) * nodeAt->swingDistance >> 12) + (PsxCos(nodeAt->swingAngleB) * nodeAt->swingDistance >> 12);
        previous = nodeAt->previousNode;
        if (previous) {
            nodeBefore = previous * 20 + (int)&kjataLightningNodes[0].previousNode;
            kjataBoltWork->corner0X = *(s16 *)((char *)myPlaces + previous * 8) - nodeAt->width / 2;
            kjataBoltWork->corner1X = kjataBoltWork->corner0X + nodeAt->width;
            kjataBoltWork->corner1Y = *(s16 *)((char *)myPlaces + previous * 8 + 2);
            kjataBoltWork->corner0Y = kjataBoltWork->corner1Y;
            kjataBoltWork->corner1Z = *(s16 *)((char *)swungPlacesZ + previous * 8);
            kjataBoltWork->corner0Z = kjataBoltWork->corner1Z;
            kjataBoltWork->corner2X = *(s16 *)((char *)myPlaces + oneIndex * 8) - nodeAt->width / 2;
            kjataBoltWork->corner3X = kjataBoltWork->corner2X + nodeAt->width;
            kjataBoltWork->corner3Y = *(s16 *)((char *)myPlaces + oneIndex * 8 + 2);
            kjataBoltWork->corner2Y = kjataBoltWork->corner3Y;
            kjataBoltWork->corner3Z = *(s16 *)((char *)swungPlacesZ + oneIndex * 8);
            kjataBoltWork->corner2Z = kjataBoltWork->corner3Z;
            kjataBoltWork->meanDepth = (int)PsxRotAverage4(kjataBoltWork, (SmokeEffectTask *)((int)kjataBoltWork + 8), (TrailEdge *)((int)kjataBoltWork + 16), (SmokeEffectTask *)((int)kjataBoltWork + 24), (int)kjataBoltWork + 84, (int *)((int)kjataBoltWork + 88));
            if (!(kjataBoltWork->cornerFlags & 0x60000)) {
                picture = nodeAt->picture;
                pictureColumnKept = (nodeAt->picture & 3) * 64;
                textureRow = (nodeAt->picture & 4) * 16;
                packet->tag = 0x9000000;
                packet->colour = 0x2e808080;
                packet->uv0 = kjataLightningPictures[picture].uv0 | 0x78080000;
                packet->uv1 = kjataLightningPictures[picture].uv1 | 0x2c0000;
                packet->uv2 = kjataLightningPictures[picture].uv2;
                packet->uv3 = kjataLightningPictures[picture].uv3;
                SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(28, kjataSet));
                DrawPsxPrimitive((PsxPacket *)packet);
            }
        }
        if (nodeAt->sparkTime && !battlePaused) {
            if (!((nodeAt->sparkTime & 0x7f) % 3)) {
                spark = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunKjataSpark)];
                spark->x = (kjataBoltWork->corner2X + kjataBoltWork->corner3X) / 2;
                spark->y = kjataBoltWork->corner2Y;
                spark->z = kjataBoltWork->corner2Z;
                if (0) {
                    sparkSizeNow = 0x7000;
                } else {
                    sparkSizeNow = rand() % 0x1000 + 0x6000;
                }
                spark->valueC = sparkSizeNow;
            }
            nodeAt->sparkTime = nodeAt->sparkTime + 1 | 0x80;
        }
        nodeAt++;
    }
    battlePacketPointer = (PsxTexturedPacket *)packet;
}

/* WHAT IT DOES: Draws a spark where lightning touches the ground.
 * HOW: Shows each frame of picture 23 once with one of the battle's shared textures, 1000 units
 *      nearer to the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FC49C ff7 RunKjataSpark */
void RunKjataSpark(void)
{
    ShownEffectTask *spark;

    spark = (ShownEffectTask *)&effectTasks[currentEffectTask];
    kjataSparkRequest = GetSecondOfSet(23, kjataSet);
    kjataSparkTexture = GetBattleTexture(3, battleResources);
    PlaceKjataBillboard((EffectScratchVector *)((int)spark + 4), spark->valueC, -1000);
    kjataSparkFrame = spark->frame | 0x8000;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kjataSparkRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && kjataSparkRequest) {
        spark->frame++;
        if (spark->frame >= kjataSparkRequest->kind->frameCount) {
            spark->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for a picture that faces the camera at a point of the scene.
 * HOW: The matrix has only the size on its middle line. The place can be moved along the line
 *      to the camera; below 0 brings it nearer.
 * Entry: the place in the scene, the size and how far to move it.
 * Exit: the address of the matrix, which is also the present one. */
/* @implements 0x004FC576 ff7 PlaceKjataBillboard */
int PlaceKjataBillboard(EffectScratchVector *place, s16 size, int shift)
{
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;
    int flags;

    kjataBillboardScaleZ = size;
    kjataBillboardScaleY = kjataBillboardScaleZ;
    kjataBillboardMatrix = kjataBillboardScaleY;
    PsxSetRotMatrix((PsxTurnMatrix *)kjataSceneView);
    PsxSetTransMatrix((PsxMatrixNode *)kjataSceneView);
    PsxRotTrans(place, (EffectScratchWork *)&kjataBillboardX, &flags);
    if (shift) {
        PsxVectorNormal((EffectScratchWork *)&kjataBillboardX, (EffectScratchWork *)&directionX);
        kjataBillboardX += directionX * shift >> 12;
        kjataBillboardY += directionY * shift >> 12;
        kjataBillboardZ += myDirectionZ * shift >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&kjataBillboardMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&kjataBillboardMatrix);
    return (int)&kjataBillboardMatrix;
}

/* WHAT IT DOES: Lets the bolts of lightning swing and flicker.
 * HOW: Goes through the nodes from the last to the first. The first node of a bolt gets new
 *      angles, distance and width from sine waves whose own angles wander by chance. Every
 *      other node takes the values its forerunner had in the frame before, with 100 more
 *      distance, so that the swing runs down the bolt and gets wider.
 * Entry: nothing.
 * Exit: the nodes are changed. */
/* @implements 0x004FC651 ff7 SwingKjataLightning */
void SwingKjataLightning(void)
{
    int index;
    KjataLightningNode *nodeBefore;
    KjataLightningNode *lightningNode;
    KjataBoltSwing *sway;
    int previous;

    lightningNode = &kjataLightningNodes[kjataNodeCount];
    for (index = 0; index < kjataNodeCount; index++) {
        *(int *)&lightningNode -= 20;
        previous = lightningNode->previousNode;
        if (!previous) {
            sway = (KjataBoltSwing *)(lightningNode->bolt * 12 + (int)kjataBoltSwings);
            sway->speedAngleA += rand() % 512 - 256;
            sway->speedAngleB += rand() % 512 - 256;
            sway->distanceSpeedAngle += rand() % 512 - 256;
            sway->distanceAngle += PsxSin(sway->distanceSpeedAngle) * 256 >> 12;
            sway->widthSpeedAngle += rand() % 32 - 16;
            sway->widthAngle += PsxSin(sway->widthSpeedAngle) * 256 >> 12;
            lightningNode->picture = rand() & 0xf;
            lightningNode->swingAngleA += PsxSin(sway->speedAngleA) * 256 >> 12;
            lightningNode->swingAngleB += PsxSin(sway->speedAngleB) * 256 >> 12;
            lightningNode->swingDistance = (PsxSin(sway->distanceAngle) * 250 >> 12) + 250;
            lightningNode->width = (PsxSin(sway->widthAngle) * 150 >> 12) + 0x546;
        } else {
            nodeBefore = &kjataLightningNodes[previous];
            lightningNode->swingAngleA = nodeBefore->swingAngleA;
            lightningNode->swingAngleB = nodeBefore->swingAngleB;
            lightningNode->swingDistance = nodeBefore->swingDistance + 100;
            lightningNode->width = nodeBefore->width;
            lightningNode->picture = lightningNode->picture & 0x10 | nodeBefore->picture & 0xf;
        }
    }
}

/* WHAT IT DOES: Cuts the lightning into the triangles that become the shell.
 * HOW: Each node with one before it gives two triangles. For each it notes the place in the
 *      lightning, the direction from the shell with a quarter of that place added, and the
 *      texture places of the three corners. Eight more numbers are set that nothing in this
 *      file reads.
 * Entry: nothing.
 * Exit: the lists of places, directions and texture places are filled in. */
/* @implements 0x004FC8BD ff7 CutKjataLightning */
void CutKjataLightning(void)
{
    KjataTriangleVector *scatter;
    int thisCorner;
    u16 pictureBase;
    int curHalf;
    int nodeIndex;
    int unused[301];
    s16 picture;
    KjataLightningNode *nodeHeld;
    KjataBoltPlace *boltPlace;
    KjataTriangleVector *theDirection;
    KjataTriangleVector *texturePlaceNow;
    int unusedKept;

    kjataUnusedNumberA = 0;
    kjataUnusedNumberB = 0xfda8;
    kjataUnusedNumberC = 0;
    kjataUnusedNumberD = 600;
    kjataUnusedNumberE = 0xfc18;
    kjataUnusedNumberF = 0xfe0c;
    kjataUnusedNumberG = 0;
    kjataUnusedNumberH = 0xfe0c;
    kjataBoltPlaces = (KjataBoltPlace *)kjataBoltPlaceMemory;
    boltPlace = kjataBoltPlaces;
    kjataScatterDirections = (KjataTriangleVector *)kjataScatterMemory;
    scatter = kjataScatterDirections;
    theDirection = kjataShellDirections;
    kjataBoltTextures = kjataScatterDirections + 840;
    texturePlaceNow = kjataBoltTextures;
    nodeHeld = (KjataLightningNode *)&kjataLightningNodes[0].previousNode;
    for (nodeIndex = 0; nodeIndex < kjataNodeCount; nodeIndex++) {
        if (nodeHeld->previousNode) {
            for (curHalf = 0; curHalf < 2; curHalf++) {
                boltPlace->x = nodeHeld->x + (PsxSin(nodeHeld->swingAngleA) * nodeHeld->swingDistance >> 12) + (PsxSin(nodeHeld->swingAngleB) * nodeHeld->swingDistance >> 12);
                boltPlace->y = nodeHeld->y;
                boltPlace->z = nodeHeld->z + (PsxCos(nodeHeld->swingAngleA) * nodeHeld->swingDistance >> 12) + (PsxCos(nodeHeld->swingAngleB) * nodeHeld->swingDistance >> 12);
                scatter->x = theDirection->x + (boltPlace->x * 0x400 >> 12);
                scatter->y = theDirection->y + (boltPlace->y * 0x400 >> 12);
                scatter->z = theDirection->z + (boltPlace->z * 0x400 >> 12);
                picture = kjataLightningNodes[nodeIndex].picture;
                pictureBase = (picture & 3) * 64 + ((picture & 4) << 12);
                for (thisCorner = 0; thisCorner < 3; thisCorner++) {
                    texturePlaceNow->x = *(u16 *)((char *)kjataLightningCorners + curHalf * 6 + thisCorner * 2) + pictureBase;
                    *(int *)&texturePlaceNow += 2;
                }
                boltPlace++;
                scatter++;
                theDirection++;
            }
        }
        nodeHeld++;
    }
}

/* WHAT IT DOES: Starts the flashes in front of the picture while the lightning falls.
 * HOW: Waits 10 frames, then starts one every second frame for 62 frames, at a chance place in
 *      the middle of the picture and in a chance size.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FCB8C ff7 StartKjataFlashes */
void StartKjataFlashes(void)
{
    int oneChanceSize;
    ShownEffectTask *newTask;
    EffectTask *starter;
    int unused;
    int time;
    int unusedNow;

    starter = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    time = starter->frame;
    if (time < 10) {
    } else {
        time -= 10;
        if (time < 62) {
            if (!(time % 2)) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunKjataFlash)];
                newTask->x = rand() % 400 - 200;
                newTask->y = rand() % 400 - 200;
                if (0) {
                    oneChanceSize = 128;
                } else {
                    oneChanceSize = rand() % 96 + 32;
                }
                newTask->valueC = oneChanceSize;
            }
        } else {
            starter->state = 0xffff;
        }
    }
    starter->frame++;
}

/* WHAT IT DOES: Draws one flash in front of the picture.
 * HOW: Its place is given before the camera, not in the scene. It is there from the second
 *      frame and fades in the third.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FCC8D ff7 RunKjataFlash */
void RunKjataFlash(void)
{
    int part;
    ShownEffectTask *flash;
    int time;
    int size;

    flash = (ShownEffectTask *)&effectTasks[currentEffectTask];
    kjataFlashRequest = GetDrawingOfSet(3, kjataSet);
    time = flash->frame;
    if (time < 1) {
        part = time << 12;
        size = flash->valueC * part >> 12;
        kjataFlashFade = 0;
    } else {
        time--;
        if (time < 2) {
            part = (time << 12) / 2;
            size = flash->valueC;
            kjataFlashFade = part;
        } else {
            flash->state = 0xffff;
            return;
        }
    }
    kjataFlashScaleZ = size;
    kjataFlashScaleY = kjataFlashScaleZ;
    kjataFlashMatrix = kjataFlashScaleY;
    kjataFlashX = flash->x;
    kjataFlashY = flash->y;
    PsxSetRotMatrix((PsxTurnMatrix *)&kjataFlashMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&kjataFlashMatrix);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&kjataFlashRequest, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        flash->frame++;
    }
}

/* WHAT IT DOES: Works out in which direction each triangle of the shell flies.
 * HOW: Takes the outer product of two sides, halves it until it fits, and brings it to the
 *      length 2000. Runs once.
 * Entry: nothing.
 * Exit: the list of directions is filled in. */
/* @implements 0x004FCDE1 ff7 MeasureKjataShell */
void MeasureKjataShell(void)
{
    int fixedLength;
    KjataTriangleVector *direction;
    s16 myTriangleCount;
    int length;
    int vertices;
    int thisIndex;
    s16 *taskStateKept;
    KjataShellTriangle *theFaceData;
    PsxShortVector *corner2;
    PsxShortVector *secondCorner;
    PsxShortVector *corner0;

    taskStateKept = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    if (!(kjataMeasureWorkReady & 1)) {
        kjataMeasureWorkReady |= 1;
        kjataMeasureWork = (EffectScratchWork *)GetScratchpad(0);
    }
    vertices = (int)kjataShellCorners;
    theFaceData = (KjataShellTriangle *)(vertices + kjataShellModel);
    kjataShellDirections = (KjataTriangleVector *)kjataDirectionMemory;
    direction = kjataShellDirections;
    myTriangleCount = theFaceData->corner0;
    *(int *)&theFaceData += 4;
    for (thisIndex = 0; thisIndex < myTriangleCount; thisIndex++) {
        corner0 = (PsxShortVector *)(vertices + theFaceData->corner0);
        secondCorner = (PsxShortVector *)(vertices + theFaceData->corner1);
        corner2 = (PsxShortVector *)(vertices + theFaceData->corner2);
        kjataMeasureWork->x = corner2->x - secondCorner->x;
        kjataMeasureWork->y = corner2->y - secondCorner->y;
        kjataMeasureWork->z = corner2->z - secondCorner->z;
        kjataMeasureWork->secondX = secondCorner->x - corner0->x;
        kjataMeasureWork->secondY = secondCorner->y - corner0->y;
        kjataMeasureWork->secondZ = secondCorner->z - corner0->z;
        PsxOuterProduct0(kjataMeasureWork, (EffectScratchWork *)((int)kjataMeasureWork + 16), (EffectScratchWork *)((int)kjataMeasureWork + 32));
        while (kjataMeasureWork->thirdX < -0x4000 || (kjataMeasureWork->thirdX > 0x4000 || (kjataMeasureWork->thirdY < -0x4000 || (kjataMeasureWork->thirdY > 0x4000 || (kjataMeasureWork->thirdZ < -0x4000 || kjataMeasureWork->thirdZ > 0x4000))))) {
            *(int *)((char *)kjataMeasureWork + 32) >>= 1;
            kjataMeasureWork->thirdY >>= 1;
            kjataMeasureWork->thirdZ >>= 1;
        }
        PsxVectorNormal((EffectScratchWork *)((int)kjataMeasureWork + 32), (EffectScratchWork *)((int)kjataMeasureWork + 32));
        if (1) {
            fixedLength = 0x7d0;
        } else {
            fixedLength = rand() % 0 + 0x7d0;
        }
        length = fixedLength;
        direction->x = kjataMeasureWork->thirdX * length >> 12;
        direction->y = kjataMeasureWork->thirdY * length >> 12;
        direction->z = kjataMeasureWork->thirdZ * length >> 12;
        theFaceData += 2;
        direction++;
    }
    *taskStateKept = 0xffff;
}

/* WHAT IT DOES: Closes the shell, shows it whole and lets it burst.
 * HOW: For 15 frames the triangles come together while they turn and lose the picture of the
 *      lightning. For 20 frames the whole model is drawn. For 20 frames the triangles fly
 *      apart, turn, get smaller and fade, and every second one becomes a light. In the frames
 *      the shell is whole its matrix is taken as it is.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FD098 ff7 RunKjataShell */
void RunKjataShell(void)
{
    int spin;
    int fade;
    int part;
    int distanceHere;
    int spare;
    EffectTask *shell;
    int time;

    shell = &effectTasks[currentEffectTask];
    if (!(kjataShellWorkReady & 1)) {
        kjataShellWorkReady |= 1;
        kjataShellWork = (EffectScratchVector *)GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)kjataSceneView, kjataShellMatrix, (PsxMatrixNode *)((int)kjataShellWork + 24));
    time = shell->frame;
    if (time < 15) {
        part = (time << 12) / 15;
        distanceHere = 0x1000 - EaseKjataValue(part, -767);
        fade = part < 0x800 ? 0x800 - part : 0;
        if (part >= 0xc00) {
            kjataShellWork->z = 0;
            kjataShellWork->y = 0;
            kjataShellWork->x = 0;
        } else {
            spin = 0x800 - (part << 12) / 0xc00;
            kjataShellWork->x = 0 * time >> 12;
            kjataShellWork->y = spin << 12 >> 12;
            kjataShellWork->z = 0 * time >> 12;
        }
        PsxRotMatrixYXZ(kjataShellWork, (PsxMatrix *)((int)kjataShellWork + 54));
        kjataShellWork->scaleZ = (0 * time >> 12) + 0x1000;
        kjataShellWork->scaleY = kjataShellWork->scaleZ;
        kjataShellWork->scaleX = kjataShellWork->scaleY;
        PsxScaleMatrix((PsxMatrix *)((int)kjataShellWork + 54), (ScaleWork *)((int)kjataShellWork + 8));
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(24, kjataSet));
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(25, kjataSet));
        battlePacketPointer = DrawKjataClosingShell((KjataMeshRequest *)kjataShellRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer, kjataScatterDirections, kjataBoltTextures, distanceHere, fade, (PsxMatrix *)((int)kjataShellWork + 24), (PsxMatrix *)((int)kjataShellWork + 54));
    } else {
        time -= 15;
        if (time < 20) {
            PsxSetRotMatrix((PsxTurnMatrix *)((int)kjataShellWork + 24));
            PsxSetTransMatrix((PsxMatrixNode *)((int)kjataShellWork + 24));
            UpdateGteMatrices();
            SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(24, kjataSet));
            SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(25, kjataSet));
            SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(26, kjataSet));
            SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(27, kjataSet));
            battlePacketPointer = (PsxTexturedPacket *)DrawKjataMesh((KjataMeshRequest *)kjataShellRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
        } else {
            time -= 20;
            if (time < 20) {
                part = (time << 12) / 20;
                distanceHere = EaseKjataValue(part, 767);
                fade = part < 0x800 ? 0 : part * 2 + (-0x1000);
                kjataShellWork->x = part << 12 >> 12;
                kjataShellWork->y = part << 13 >> 12;
                kjataShellWork->z = 0 * time >> 12;
                PsxRotMatrixYXZ(kjataShellWork, (PsxMatrix *)((int)kjataShellWork + 54));
                kjataShellWork->scaleZ = (fade * -0x800 >> 12) + 0x1000;
                kjataShellWork->scaleY = kjataShellWork->scaleZ;
                kjataShellWork->scaleX = kjataShellWork->scaleY;
                PsxScaleMatrix((PsxMatrix *)((int)kjataShellWork + 54), (ScaleWork *)((int)kjataShellWork + 8));
                SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(24, kjataSet));
                SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(25, kjataSet));
                battlePacketPointer = DrawKjataBurstingShell((KjataMeshRequest *)kjataShellRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer, kjataShellDirections, distanceHere, fade, (PsxMatrix *)((int)kjataShellWork + 24), (PsxMatrix *)((int)kjataShellWork + 54));
            } else {
                shell->state = 0xffff;
                return;
            }
        }
    }
    if (!battlePaused) {
        shell->frame++;
    }
}

/* WHAT IT DOES: Draws the triangles of the shell while they come together.
 * HOW: Each triangle is drawn round its own middle with one common turn, moved out along its
 *      direction. While there is still some of the lightning's picture left, that picture is
 *      drawn over it.
 * Entry: the request, the depth table, the depth shift and the next packet, which are not used
 *        but for the model; the directions, the texture places of the lightning, how far out
 *        the triangles are, how much of the lightning is left, the matrix of the shell and the
 *        matrix of one triangle.
 * Exit: the place behind the last packet. */
/* @implements 0x004FD556 ff7 DrawKjataClosingShell */
PsxTexturedPacket *DrawKjataClosingShell(KjataMeshRequest *request, int orderingTable, int depthShift, int nextPacket, KjataTriangleVector *directions, KjataTriangleVector *boltTextures, s16 distance, s16 blend, PsxMatrix *shellMatrix, PsxMatrix *triangleMatrix)
{
    int oneAverageDepth;
    PsxTurnMatrix *matrix;
    int notUsed;
    PsxTexturedPacket *trianglePacket;
    int triangleHeld;
    ScratchCorners *cornersNow;
    KjataClosingTriangle *faceDataUsed;
    int projectionFlags[2];
    int ownColour[2];
    int count;
    PsxShortVector *corner2;
    int cornerBase;
    s16 onePage;
    PsxShortVector *secondCorner;
    int unusedNow;
    PsxShortVector *corner0;

    PsxSetFarColour(0, 0, 0);
    cornersNow = GetScratchpad(192);
    matrix = (PsxTurnMatrix *)((int)cornersNow + 40);
    cornerBase = (int)request->model + 4;
    faceDataUsed = (KjataClosingTriangle *)(cornerBase + *request->model);
    trianglePacket = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = faceDataUsed->corner0;
    *(int *)&faceDataUsed += 2;
    onePage = faceDataUsed->corner0 & 0x19f | request->texturePage;
    *(int *)&faceDataUsed += 2;
    corner0 = (PsxShortVector *)(cornerBase + faceDataUsed->corner0);
    secondCorner = (PsxShortVector *)(cornerBase + faceDataUsed->corner1);
    corner2 = (PsxShortVector *)(cornerBase + faceDataUsed->corner2);
    for (triangleHeld = 0; triangleHeld < count; triangleHeld++) {
        cornersNow->centerX = (corner0->x + secondCorner->x + corner2->x) / 3;
        cornersNow->centerY = (corner0->y + secondCorner->y + corner2->y) / 3;
        cornersNow->centerZ = (corner0->z + secondCorner->z + corner2->z) / 3;
        cornersNow->corner0X = corner0->x - cornersNow->centerX;
        cornersNow->corner0Y = corner0->y - cornersNow->centerY;
        cornersNow->corner0Z = corner0->z - cornersNow->centerZ;
        cornersNow->corner1X = secondCorner->x - cornersNow->centerX;
        cornersNow->corner1Y = secondCorner->y - cornersNow->centerY;
        cornersNow->corner1Z = secondCorner->z - cornersNow->centerZ;
        cornersNow->corner2X = corner2->x - cornersNow->centerX;
        cornersNow->corner2Y = corner2->y - cornersNow->centerY;
        cornersNow->corner2Z = corner2->z - cornersNow->centerZ;
        triangleMatrix->transX = cornersNow->centerX + (directions->x * distance >> 12);
        triangleMatrix->transY = cornersNow->centerY + (directions->y * distance >> 12);
        triangleMatrix->transZ = cornersNow->centerZ + (directions->z * distance >> 12);
        directions++;
        PsxCompMatrix(shellMatrix, (char *)triangleMatrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        GteLoadVertices(cornersNow, (TracedPoint *)((int)cornersNow + 8), (TracedPoint *)((int)cornersNow + 16));
        GteTransformTriangle();
        corner0 = (PsxShortVector *)(cornerBase + faceDataUsed->nextCorner0);
        secondCorner = (PsxShortVector *)(cornerBase + faceDataUsed->nextCorner1);
        corner2 = (PsxShortVector *)(cornerBase + faceDataUsed->nextCorner2);
        GteStoreFlag(projectionFlags);
        if (!(projectionFlags[0] & 0x60000)) {
            trianglePacket->tag = 0x7000000;
            GteStoreAverageDepth(&oneAverageDepth);
            trianglePacket->texturePage = onePage;
            ownColour[0] = faceDataUsed->brightness;
            ownColour[0] = ownColour[0] | ownColour[0] * 256 | ownColour[0] << 16;
            PsxDpqColour((ColourBytes *)ownColour, blend, (ColourBytes *)ownColour);
            trianglePacket->colour = ownColour[0] | 0x26000000;
            trianglePacket->uv0 = faceDataUsed->uv0;
            trianglePacket->uv1 = faceDataUsed->uv1;
            trianglePacket->uv2 = faceDataUsed->uv2;
            DrawPsxPrimitive((PsxPacket *)trianglePacket);
            if (blend) {
                trianglePacket->tag = 0x7000000;
                trianglePacket->texturePage = 44;
                ownColour[0] = 0x808080;
                PsxDpqColour((ColourBytes *)ownColour, 0x1000 - blend, (ColourBytes *)ownColour);
                trianglePacket->colour = ownColour[0] | 0x26000000;
                trianglePacket->uv0 = *(u16 *)&boltTextures->x | 0x78080000;
                trianglePacket->uv1 = boltTextures->y;
                trianglePacket->uv2 = boltTextures->z;
                DrawPsxPrimitive((PsxPacket *)trianglePacket);
            }
        }
        *(int *)&faceDataUsed += 16;
        *(int *)&boltTextures += 6;
    }
    return trianglePacket;
}

/* WHAT IT DOES: Draws the triangles of the shell while they fly apart.
 * HOW: Each triangle is drawn round its own middle with one common turn, moved out along its
 *      direction, and fades. Once the fading has begun, every second one also shows a picture
 *      of light that faces the camera and grows.
 * Entry: the request, the depth table, the depth shift and the next packet, which are not used
 *        but for the model; the directions, how far out the triangles are, how far they are
 *        faded, the matrix of the shell and the matrix of one triangle.
 * Exit: the place behind the last packet. */
/* @implements 0x004FD99F ff7 DrawKjataBurstingShell */
PsxTexturedPacket *DrawKjataBurstingShell(KjataMeshRequest *request, int orderingTable, int depthShift, int nextPacket, KjataTriangleVector *directions, s16 distance, s16 fade, PsxMatrix *shellMatrix, PsxMatrix *triangleMatrix)
{
    int oneAverageDepth;
    PsxTurnMatrix *matrix;
    int notUsed;
    PsxTexturedPacket *trianglePacket;
    int triangleHeld;
    ScratchCorners *cornersNow;
    KjataBurstingTriangle *faceDataUsed;
    int projectionFlags[2];
    int ownColour[2];
    int count;
    PsxShortVector *corner2;
    int cornerBase;
    s16 onePage;
    PsxShortVector *secondCorner;
    int unusedNow;
    PsxShortVector *corner0;

    kjataBurstLightRequest = GetSecondOfSet(7, kjataSet);
    kjataBurstLightTexture = GetSpriteOfSet(7, kjataSet);
    PsxSetFarColour(0, 0, 0);
    cornersNow = GetScratchpad(192);
    matrix = (PsxTurnMatrix *)((int)cornersNow + 40);
    cornerBase = (int)request->model + 4;
    faceDataUsed = (KjataBurstingTriangle *)(cornerBase + *request->model);
    trianglePacket = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = faceDataUsed->corner0;
    *(int *)&faceDataUsed += 2;
    onePage = faceDataUsed->corner0 & 0x19f | request->texturePage;
    *(int *)&faceDataUsed += 2;
    corner0 = (PsxShortVector *)(cornerBase + faceDataUsed->corner0);
    secondCorner = (PsxShortVector *)(cornerBase + faceDataUsed->corner1);
    corner2 = (PsxShortVector *)(cornerBase + faceDataUsed->corner2);
    for (triangleHeld = 0; triangleHeld < count; triangleHeld++) {
        cornersNow->centerX = (corner0->x + secondCorner->x + corner2->x) / 3;
        cornersNow->centerY = (corner0->y + secondCorner->y + corner2->y) / 3;
        cornersNow->centerZ = (corner0->z + secondCorner->z + corner2->z) / 3;
        cornersNow->corner0X = corner0->x - cornersNow->centerX;
        cornersNow->corner0Y = corner0->y - cornersNow->centerY;
        cornersNow->corner0Z = corner0->z - cornersNow->centerZ;
        cornersNow->corner1X = secondCorner->x - cornersNow->centerX;
        cornersNow->corner1Y = secondCorner->y - cornersNow->centerY;
        cornersNow->corner1Z = secondCorner->z - cornersNow->centerZ;
        cornersNow->corner2X = corner2->x - cornersNow->centerX;
        cornersNow->corner2Y = corner2->y - cornersNow->centerY;
        cornersNow->corner2Z = corner2->z - cornersNow->centerZ;
        triangleMatrix->transX = cornersNow->centerX + (directions->x * distance >> 12);
        triangleMatrix->transY = cornersNow->centerY + (directions->y * distance >> 12);
        triangleMatrix->transZ = cornersNow->centerZ + (directions->z * distance >> 12);
        directions++;
        PsxCompMatrix(shellMatrix, (char *)triangleMatrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        GteLoadVertices(cornersNow, (TracedPoint *)((int)cornersNow + 8), (TracedPoint *)((int)cornersNow + 16));
        GteTransformTriangle();
        corner0 = (PsxShortVector *)(cornerBase + faceDataUsed->nextCorner0);
        secondCorner = (PsxShortVector *)(cornerBase + faceDataUsed->nextCorner1);
        corner2 = (PsxShortVector *)(cornerBase + faceDataUsed->nextCorner2);
        GteStoreFlag(projectionFlags);
        if (!(projectionFlags[0] & 0x60000)) {
            trianglePacket->tag = 0x7000000;
            GteStoreAverageDepth(&oneAverageDepth);
            trianglePacket->texturePage = onePage;
            ownColour[0] = faceDataUsed->brightness;
            ownColour[0] = ownColour[0] | ownColour[0] * 256 | ownColour[0] << 16;
            PsxDpqColour((ColourBytes *)ownColour, fade, (ColourBytes *)ownColour);
            trianglePacket->colour = ownColour[0] | 0x26000000;
            trianglePacket->uv0 = faceDataUsed->uv0;
            trianglePacket->uv1 = faceDataUsed->uv1;
            trianglePacket->uv2 = faceDataUsed->uv2;
            DrawPsxPrimitive((PsxPacket *)trianglePacket);
            if (fade && !(triangleHeld & 1)) {
                matrix->m22 = fade << 13 >> 12;
                matrix->m11 = matrix->m22;
                matrix->m00 = matrix->m11;
                matrix->m21 = 0;
                matrix->m20 = 0;
                matrix->m12 = 0;
                matrix->m10 = 0;
                matrix->m02 = 0;
                matrix->m01 = 0;
                PsxSetRotMatrix(matrix);
                UpdateGteMatrices();
                trianglePacket = DrawEffectSpriteFrame((SpriteFrameRequest *)&kjataBurstLightRequest, battleOrderingTable + 112, 12, trianglePacket);
            }
        }
        *(int *)&faceDataUsed += 16;
    }
    return trianglePacket;
}

/* WHAT IT DOES: Draws a model of the summon Kjata face by face as PSX primitives.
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
/* @implements 0x004FDE30 ff7 DrawKjataMesh */
PsxShadedQuad *DrawKjataMesh(KjataMeshRequest *request, int orderingTable, int depthShift, int packet)
{
    int averageDepthHere;
    PsxTexturedPacket *texturedQuad;
    int notUsed;
    PsxTexturedPacket *texturedTriangle;
    int faceIndexHeld;
    KjataMeshFace *curFaceData;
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
    curFaceData = (KjataMeshFace *)(cornerBase + *request->model);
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

/* WHAT IT DOES: Starts the rays that shoot out of the shell.
 * HOW: Three a frame for 5 frames, 1000 units up, with chance turns.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FE63C ff7 StartKjataRays */
void StartKjataRays(void)
{
    int tilt;
    MovingEffectTask *ray;
    int index;
    EffectTask *starter;

    starter = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (index = 0; index < 3; index++) {
        ray = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataRay)];
        ray->x = 0;
        ray->y = 0xfc18;
        ray->z = 0;
        if (0) {
            tilt = 0x500;
        } else {
            tilt = rand() % 0x400 + 256;
        }
        ray->stepX = tilt;
        ray->stepY = rand() & 0xfff;
        ray->stepZ = 0;
    }
    starter->frame++;
    if (starter->frame >= 5) {
        starter->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one ray that shoots out of the shell.
 * HOW: Gets longer for 3 frames and fades for 3.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FE735 ff7 RunKjataRay */
void RunKjataRay(void)
{
    int theProgress;
    EffectTask *ray;
    int time;

    ray = &effectTasks[currentEffectTask];
    if (!(kjataRayWorkReady & 1)) {
        kjataRayWorkReady |= 1;
        kjataRayWork = (ScaleWork *)GetScratchpad(0);
    }
    kjataRayRequest = GetDrawingOfSet(4, kjataSet);
    kjataRayWork->scaleZ = 0x4000;
    kjataRayWork->scaleY = 0x4000;
    time = ray->frame;
    if (time < 3) {
        theProgress = (time << 12) / 3;
        kjataRayWork->scaleX = theProgress << 14 >> 12;
        kjataRayFade = 0;
    } else {
        time -= 3;
        if (time < 3) {
            theProgress = (time << 12) / 3;
            kjataRayWork->scaleX = 0x4000;
            kjataRayFade = theProgress;
        } else {
            ray->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)ray + 12), (PsxMatrix *)((int)kjataRayWork + 16));
    kjataRayWork->transX = ray->x;
    kjataRayWork->transY = ray->y;
    kjataRayWork->transZ = ray->z;
    PsxScaleMatrix((PsxMatrix *)((int)kjataRayWork + 16), kjataRayWork);
    PsxCompMatrix((PsxMatrix *)kjataSceneView, (char *)((int)kjataRayWork + 16), (PsxMatrixNode *)((int)kjataRayWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)kjataRayWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)kjataRayWork + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&kjataRayRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        ray->frame++;
    }
}

/* WHAT IT DOES: Draws the great flash when the shell bursts.
 * HOW: Faces the camera, grows to 6 times its size in 5 frames and fades in 5. It is drawn in
 *      front of everything else.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FE920 ff7 RunKjataShellFlash */
void RunKjataShellFlash(void)
{
    int fade;
    int part;
    EffectTask *flash;
    int time;
    int size;

    flash = &effectTasks[currentEffectTask];
    kjataShellFlashRequest = GetDrawingOfSet(3, kjataSet);
    time = flash->frame;
    if (time < 5) {
        part = (time << 12) / 5;
        size = (part * 0x5800 >> 12) + 0x800;
        fade = 0;
    } else {
        time -= 5;
        if (time < 5) {
            part = (time << 12) / 5;
            size = 0x6000;
            fade = part;
        } else {
            flash->state = 0xffff;
            return;
        }
    }
    PsxSetFarColour(0, 0, 0);
    kjataShellFlashFade = fade;
    PlaceKjataBillboard((EffectScratchVector *)((int)flash + 4), size, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&kjataShellFlashRequest, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        flash->frame++;
    }
}

/* WHAT IT DOES: Lets the lights of the burst shell run together in the middle.
 * HOW: Takes 25 frames, slowly at first.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FEA3E ff7 RunKjataGatheringLights */
void RunKjataGatheringLights(void)
{
    int progress;
    int distanceWord;
    EffectTask *lights;
    int time;

    lights = &effectTasks[currentEffectTask];
    if (!(kjataGatheringWorkReady & 1)) {
        kjataGatheringWorkReady |= 1;
        kjataGatheringWork = (EffectScratchVector *)GetScratchpad(0);
    }
    kjataGatheringRequest = GetSecondOfSet(7, kjataSet);
    kjataGatheringTexture = GetSpriteOfSet(7, kjataSet);
    time = lights->frame;
    if (time < 25) {
        progress = (time << 12) / 25;
        distanceWord = 0x1000 - EaseKjataValue(progress, -384);
    } else {
        lights->state = 0xffff;
        return;
    }
    PsxCompMatrix((PsxMatrix *)kjataSceneView, kjataShellMatrix, (PsxMatrixNode *)((int)kjataGatheringWork + 8));
    kjataGatheringWork->x = 0;
    kjataGatheringWork->y = 0;
    kjataGatheringWork->z = 0;
    PsxRotMatrixYXZ(kjataGatheringWork, (PsxMatrix *)((int)kjataGatheringWork + 38));
    battlePacketPointer = DrawKjataGatheringLights((KjataMeshRequest *)kjataShellRequest, battleOrderingTable + 112, 12, battlePacketPointer, kjataShellDirections, distanceWord, (PsxMatrix *)((int)kjataGatheringWork + 8), (PsxMatrix *)((int)kjataGatheringWork + 38), (SpriteFrameRequest *)&kjataGatheringRequest);
    if (!battlePaused) {
        lights->frame++;
    }
}

/* WHAT IT DOES: Draws one light for every second triangle of the shell on its way to the
 *      middle.
 * HOW: The place is the middle of the triangle with its direction added, taken down with the
 *      distance that is left. The picture always faces the camera at twice its size.
 * Entry: the request, whose model gives the triangles; the depth table and the depth shift,
 *        which are not used; the next packet, the directions, the distance left, the matrix of
 *        the shell, the matrix of one light and the request of the picture.
 * Exit: the place behind the last packet. */
/* @implements 0x004FEBB8 ff7 DrawKjataGatheringLights */
PsxTexturedPacket *DrawKjataGatheringLights(KjataMeshRequest *request, int orderingTable, int depthShift, PsxTexturedPacket *nextPacket, KjataTriangleVector *directions, s16 distance, PsxMatrix *shellMatrix, PsxMatrix *lightMatrix, SpriteFrameRequest *lightRequest)
{
    int unusedValue;
    PsxTurnMatrix *ownDrawMatrix;
    int thisUnused;
    int theTriangle;
    ScratchCorners *work;
    KjataLightTriangle *theFaceData;
    int unused[4];
    int triangleCountUsed;
    PsxShortVector *corner2;
    int cornerBase;
    s16 texturePage;
    PsxShortVector *secondCornerHeld;
    int unusedKept;
    PsxShortVector *corner0;

    work = GetScratchpad(192);
    ownDrawMatrix = (PsxTurnMatrix *)((int)work + 40);
    cornerBase = (int)request->model + 4;
    theFaceData = (KjataLightTriangle *)(cornerBase + *request->model);
    triangleCountUsed = theFaceData->corner0;
    *(int *)&theFaceData += 2;
    texturePage = theFaceData->corner0 & 0x19f | request->texturePage;
    *(int *)&theFaceData += 2;
    for (theTriangle = 0; theTriangle < triangleCountUsed; theTriangle += 2) {
        corner0 = (PsxShortVector *)(cornerBase + theFaceData->corner0);
        secondCornerHeld = (PsxShortVector *)(cornerBase + theFaceData->corner1);
        corner2 = (PsxShortVector *)(cornerBase + theFaceData->corner2);
        work->centerX = (corner0->x + secondCornerHeld->x + corner2->x) / 3;
        work->centerY = (corner0->y + secondCornerHeld->y + corner2->y) / 3;
        work->centerZ = (corner0->z + secondCornerHeld->z + corner2->z) / 3;
        work->corner0X = corner0->x - work->centerX;
        work->corner0Y = corner0->y - work->centerY;
        work->corner0Z = corner0->z - work->centerZ;
        work->corner1X = secondCornerHeld->x - work->centerX;
        work->corner1Y = secondCornerHeld->y - work->centerY;
        work->corner1Z = secondCornerHeld->z - work->centerZ;
        work->corner2X = corner2->x - work->centerX;
        work->corner2Y = corner2->y - work->centerY;
        work->corner2Z = corner2->z - work->centerZ;
        lightMatrix->transX = (work->centerX + directions->x) * distance >> 12;
        lightMatrix->transY = (work->centerY + directions->y) * distance >> 12;
        lightMatrix->transZ = (work->centerZ + directions->z) * distance >> 12;
        directions += 2;
        PsxCompMatrix(shellMatrix, (char *)lightMatrix, (PsxMatrixNode *)ownDrawMatrix);
        ownDrawMatrix->m22 = 0x2000;
        ownDrawMatrix->m11 = 0x2000;
        ownDrawMatrix->m00 = 0x2000;
        ownDrawMatrix->m21 = 0;
        ownDrawMatrix->m20 = 0;
        ownDrawMatrix->m12 = 0;
        ownDrawMatrix->m10 = 0;
        ownDrawMatrix->m02 = 0;
        ownDrawMatrix->m01 = 0;
        PsxSetRotMatrix(ownDrawMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)ownDrawMatrix);
        UpdateGteMatrices();
        nextPacket = DrawEffectSpriteFrame(lightRequest, battleOrderingTable + 112, 12, nextPacket);
        theFaceData += 4;
    }
    return nextPacket;
}

/* WHAT IT DOES: Draws the glow that turns on the ground after the shell has gone.
 * HOW: Comes and grows in 10 frames, stays for 20 and fades in 10, turning by 80 a frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FEECA ff7 RunKjataGroundGlow */
void RunKjataGroundGlow(void)
{
    int progress;
    EffectTask *thisGlow;
    int time;
    int size;

    thisGlow = &effectTasks[currentEffectTask];
    if (!(kjataGlowWorkReady & 1)) {
        kjataGlowWorkReady |= 1;
        kjataGlowWork = (ScaleWork *)GetScratchpad(0);
    }
    kjataGlowRequest = GetDrawingOfSet(1, kjataSet);
    time = thisGlow->frame;
    if (time < 10) {
        progress = (time << 12) / 10;
        kjataGlowFade = 0x1000 - progress;
    } else {
        time -= 10;
        if (time < 20) {
            kjataGlowFade = 0;
        } else {
            time -= 20;
            if (time < 10) {
                progress = (time << 12) / 10;
                kjataGlowFade = progress;
            } else {
                thisGlow->state = 0xffff;
                return;
            }
        }
    }
    time = thisGlow->frame;
    if (time < 10) {
        progress = (time << 12) / 10;
        size = progress * 0x1200 >> 12;
    } else {
        time -= 10;
        if (time < 30) {
            size = 0x1200;
        } else {
            time -= 30;
            if (time < 0) {
                progress = (time << 12) / 0;
                size = (progress * -0x1200 >> 12) + 0x1200;
            }
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)thisGlow + 12), (PsxMatrix *)((int)kjataGlowWork + 16));
    kjataGlowWork->transX = thisGlow->x;
    kjataGlowWork->transY = thisGlow->y;
    kjataGlowWork->transZ = thisGlow->z;
    kjataGlowWork->scaleZ = size;
    kjataGlowWork->scaleY = size;
    kjataGlowWork->scaleX = size;
    PsxScaleMatrix((PsxMatrix *)((int)kjataGlowWork + 16), kjataGlowWork);
    PsxCompMatrix((PsxMatrix *)kjataSceneView, (char *)((int)kjataGlowWork + 16), (PsxMatrixNode *)((int)kjataGlowWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)kjataGlowWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)kjataGlowWork + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&kjataGlowRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        thisGlow->stepY += 80;
        thisGlow->frame++;
    }
}

/* WHAT IT DOES: Starts the bursts around the glow on the ground.
 * HOW: One every second frame for 30 frames, 1000 to 1500 units from the middle.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FF152 ff7 StartKjataGroundBursts */
void StartKjataGroundBursts(void)
{
    int chanceDistance;
    MovingEffectTask *burst;
    EffectTask *starter;
    int distance;
    int oneAngle;

    starter = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (!(starter->frame % 2)) {
        burst = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataGroundBurst)];
        oneAngle = rand() & 0xfff;
        if (0) {
            chanceDistance = 0x5dc;
        } else {
            chanceDistance = rand() % 500 + 1000;
        }
        distance = chanceDistance;
        burst->x = distance * PsxSin(oneAngle) >> 12;
        burst->y = 0;
        burst->z = distance * PsxCos(oneAngle) >> 12;
        burst->stepZ = 0;
        burst->stepY = 0;
        burst->stepX = 0;
    }
    starter->frame++;
    if (starter->frame >= 30) {
        starter->stepY += 64;
        starter->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one burst that comes out of the ground.
 * HOW: Grows for all of its 15 frames, to twice its width and one and a half of its height, and
 *      turns by 80 a frame. It comes in 5 frames, stays for 5 and fades in 5.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FF281 ff7 RunKjataGroundBurst */
void RunKjataGroundBurst(void)
{
    int theProgress;
    EffectTask *burst;
    int scaleUp;
    int width;
    int time;

    burst = &effectTasks[currentEffectTask];
    if (!(kjataBurstWorkReady & 1)) {
        kjataBurstWorkReady |= 1;
        kjataBurstWork = (ScaleWork *)GetScratchpad(0);
    }
    kjataBurstRequest = GetDrawingOfSet(2, kjataSet);
    time = burst->frame;
    if (time < 5) {
        theProgress = (time << 12) / 5;
        kjataBurstFade = 0x1000 - theProgress;
    } else {
        time -= 5;
        if (time < 5) {
            kjataBurstFade = 0;
        } else {
            time -= 5;
            if (time < 5) {
                theProgress = (time << 12) / 5;
                kjataBurstFade = theProgress;
            } else {
                burst->state = 0xffff;
                return;
            }
        }
    }
    time = burst->frame;
    if (time < 15) {
        theProgress = (time << 12) / 15;
        width = theProgress << 13 >> 12;
        scaleUp = theProgress * 0x1800 >> 12;
    } else {
        time -= 15;
        if (time < 0) {
            width = 0x2000;
            scaleUp = 0x1800;
        } else {
            time = time;
            if (time < 0) {
                theProgress = (time << 12) / 0;
                width = (theProgress * -0x2000 >> 12) + 0x2000;
                scaleUp = (theProgress * -0x1800 >> 12) + 0x1800;
            }
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)burst + 12), (PsxMatrix *)((int)kjataBurstWork + 16));
    kjataBurstWork->transX = burst->x;
    kjataBurstWork->transY = burst->y;
    kjataBurstWork->transZ = burst->z;
    kjataBurstWork->scaleZ = width;
    kjataBurstWork->scaleX = width;
    kjataBurstWork->scaleY = scaleUp;
    PsxScaleMatrix((PsxMatrix *)((int)kjataBurstWork + 16), kjataBurstWork);
    PsxCompMatrix((PsxMatrix *)kjataSceneView, (char *)((int)kjataBurstWork + 16), (PsxMatrixNode *)((int)kjataBurstWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)kjataBurstWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)kjataBurstWork + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&kjataBurstRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        burst->stepY += 80;
        burst->frame++;
    }
}

/* WHAT IT DOES: Empties the 160 places for the lights that are left behind.
 * HOW: Clears the first word of each record.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004FF52E ff7 ClearKjataTrailLights */
void ClearKjataTrailLights(void)
{
    int index;

    for (index = 0; index < 160; index++) {
        kjataTrailLights[index].active = 0;
    }
}

/* WHAT IT DOES: Moves and draws the lights that the jumping lights leave behind.
 * HOW: Each shows 16 pictures from a list, one a frame, faces the camera and rises by 50 a
 *      frame. The task ends when none is left.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FF562 ff7 RunKjataTrailLights */
void RunKjataTrailLights(void)
{
    int liveCount;
    KjataTrailLight *trailLight;
    int index;
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    if (!(kjataTrailWorkReady & 1)) {
        kjataTrailWorkReady |= 1;
        kjataTrailWork = (KjataTrailWork *)GetScratchpad(0);
    }
    kjataTrailWork->m22 = 0x2800;
    kjataTrailWork->m11 = 0x2800;
    kjataTrailWork->m00 = 0x2800;
    kjataTrailWork->m21 = 0;
    kjataTrailWork->m20 = 0;
    kjataTrailWork->m12 = 0;
    kjataTrailWork->m10 = 0;
    kjataTrailWork->m02 = 0;
    kjataTrailWork->m01 = 0;
    kjataTrailWork->colour = 0x2e808080;
    kjataTrailWork->pictureFrame = 0;
    liveCount = 0;
    trailLight = (KjataTrailLight *)&kjataTrailLights[0].active;
    for (index = 0; index < 160; index++) {
        if (trailLight->active) {
            PsxSetRotMatrix((PsxTurnMatrix *)kjataSceneView);
            PsxSetTransMatrix((PsxMatrixNode *)kjataSceneView);
            PsxRotTrans((EffectScratchVector *)((int)trailLight + 4), (EffectScratchWork *)((int)kjataTrailWork + 18), (int *)((int)kjataTrailWork + 32));
            PsxSetRotMatrix((PsxTurnMatrix *)kjataTrailWork);
            PsxSetTransMatrix((PsxMatrixNode *)kjataTrailWork);
            kjataTrailWork->cutTable = (int)GetSecondOfSet(kjataTrailPictures[trailLight->frame], kjataSet);
            kjataTrailWork->texture = (int)GetSpriteOfSet(kjataTrailPictures[trailLight->frame], kjataSet);
            battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)((int)kjataTrailWork + 36), battleOrderingTable + 112, 12, battlePacketPointer);
            if (!battlePaused) {
                trailLight->frame++;
                if (trailLight->frame >= 16) {
                    trailLight->active = 0;
                }
                trailLight->y -= 50;
            }
            liveCount++;
        }
        *(int *)&trailLight += 12;
    }
    if (!liveCount) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Starts the ten lights that jump away from the middle.
 * HOW: One a frame, each in a chance direction.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FF79E ff7 StartKjataJumpingLights */
void StartKjataJumpingLights(void)
{
    MovingEffectTask *newTask;
    EffectTask *starter;
    int angle;

    starter = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(starter->frame % 1)) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataJumpingLight)];
            newTask->state = 0;
            newTask->z = 0;
            newTask->y = 0;
            newTask->x = 0;
            angle = rand() & 0xfff;
            newTask->stepX = PsxSin(angle);
            newTask->stepY = 0;
            newTask->stepZ = PsxCos(angle);
        }
        starter->frame++;
        if (starter->frame >= 10) {
            starter->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one light that jumps to the place where Kjata will appear.
 * HOW: Three jumps of 10 frames with 2 on the ground between. The first goes in its own
 *      direction, the second half towards the goal and the third straight to it, 5000 units
 *      along the scene. The length of a jump is shared out so that the last one arrives. Its
 *      height follows half a sine wave of 2000 to 3000. In each frame it leaves a light behind.
 *      The word that ends the task counts the jumps.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FF882 ff7 RunKjataJumpingLight */
void RunKjataJumpingLight(void)
{
    int chanceHeight;
    int goalDistance;
    int part;
    MovingEffectTask *jumper;
    int time;

    jumper = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(kjataJumperWorkReady & 1)) {
        kjataJumperWorkReady |= 1;
        kjataJumperWork = (EffectScratchVector *)GetScratchpad(0);
    }
    kjataJumperRequest = GetSecondOfSet(7, kjataSet);
    kjataJumperTexture = GetSpriteOfSet(7, kjataSet);
    if (!battlePaused) {
        time = jumper->frame % 12;
        if (!time) {
            if (jumper->state >= 3) {
                jumper->state = 0xffff;
                return;
            }
            part = (jumper->state << 12) / 2;
            kjataJumperWork->scaleX = -jumper->x;
            kjataJumperWork->scaleY = 0;
            kjataJumperWork->scaleZ = -0x1388 - jumper->z;
            goalDistance = PsxSquareRoot0(PsxVectorNormalS((EffectScratchWork *)((int)kjataJumperWork + 8), kjataJumperWork));
            goalDistance = goalDistance * (0x2000 - part) >> 12;
            jumper->stepX = jumper->stepX * (0x1000 - part) + kjataJumperWork->x * part >> 12;
            jumper->stepY = jumper->stepY * (0x1000 - part) + kjataJumperWork->y * part >> 12;
            jumper->stepZ = jumper->stepZ * (0x1000 - part) + kjataJumperWork->z * part >> 12;
            part = 0x1000 / (3 - jumper->state);
            jumper->stepC = goalDistance * part / 10 >> 12;
            if (0) {
                chanceHeight = 0xbb8;
            } else {
                chanceHeight = rand() % 1000 + 0x7d0;
            }
            jumper->valueC = *(u16 *)&chanceHeight;
            jumper->state++;
        }
        if (time < 10) {
            part = (time << 12) / 10;
            jumper->x += jumper->stepX * jumper->stepC >> 12;
            jumper->y = -jumper->valueC * PsxSin(part / 2) >> 12;
            jumper->z += jumper->stepZ * jumper->stepC >> 12;
        } else {
            jumper->y = 0;
        }
        AddKjataTrailLight((int)jumper + 4);
    }
    PlaceKjataBillboard((EffectScratchVector *)((int)jumper + 4), 0x2800, 0);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kjataJumperRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        jumper->frame++;
    }
}

/* WHAT IT DOES: Leaves a light behind at a place.
 * HOW: Takes the next of 160 records, round and round.
 * Entry: the place, four short words.
 * Exit: the record of the light. */
/* @implements 0x004FFBAB ff7 AddKjataTrailLight */
KjataTrailLight *AddKjataTrailLight(int place)
{
    KjataTrailLight *light;

    light = &kjataTrailLights[kjataNextTrailLight];
    kjataNextTrailLight++;
    kjataNextTrailLight %= 160;
    light->active = 1;
    light->frame = 0;
    *(Block8 *)((char *)light + 4) = *(Block8 *)place;
    return light;
}

/* WHAT IT DOES: Draws the circle on the ground out of which Kjata comes.
 * HOW: Grows for 30 frames to 1.25 of its size, slower and slower, and fades in the last 10.
 *      Three models are drawn, each with a matrix of its own: two are the same and turn by 64 a
 *      frame in opposite ways, the second one darker; the third stands still. The size is kept
 *      for the rays.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FFC0A ff7 RunKjataCircle */
void RunKjataCircle(void)
{
    int fade;
    int part;
    int unused;
    EffectTask *circleHere;
    int time;
    int size;

    circleHere = &effectTasks[currentEffectTask];
    if (!(kjataCircleWorkReady & 1)) {
        kjataCircleWorkReady |= 1;
        kjataCircleWork = (EffectScratchWork *)GetScratchpad(0);
    }
    kjataCircleRequest = GetDrawingOfSet(0, kjataSet);
    kjataInnerCircleRequest = GetDrawingOfSet(6, kjataSet);
    time = circleHere->frame;
    if (time < 0) {
        part = (time << 12) / 0;
        fade = 0x1000 - part;
    } else {
        time = time;
        if (time < 20) {
            fade = 0;
        } else {
            time -= 20;
            if (time < 10) {
                part = (time << 12) / 10;
                fade = part;
            } else {
                circleHere->state = 0xffff;
                return;
            }
        }
    }
    time = circleHere->frame;
    if (time < 30) {
        part = (time << 12) / 30;
        part = EaseKjataValue(part, 767);
        size = part * 0x1400 >> 12;
    } else {
        time -= 30;
        if (time < 0) {
            size = 0x1400;
        } else {
            time = time;
            if (time < 0) {
                part = (time << 12) / 0;
                size = (part * -0x1400 >> 12) + 0x1400;
            }
        }
    }
    PsxSetFarColour(0, 0, 0);
    kjataCircleWork->z = size;
    kjataCircleWork->y = size;
    kjataCircleWork->x = size;
    kjataCircleSize = size;
    PsxCompMatrix((PsxMatrix *)kjataSceneView, kjataCircleMatrixA, (PsxMatrixNode *)((int)kjataCircleWork + 16));
    PsxScaleMatrix((PsxMatrix *)((int)kjataCircleWork + 16), (ScaleWork *)kjataCircleWork);
    kjataCircleFade = fade;
    PsxSetRotMatrix((PsxTurnMatrix *)((int)kjataCircleWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)kjataCircleWork + 16));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&kjataCircleRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxCompMatrix((PsxMatrix *)kjataSceneView, kjataCircleMatrixB, (PsxMatrixNode *)((int)kjataCircleWork + 16));
    PsxScaleMatrix((PsxMatrix *)((int)kjataCircleWork + 16), (ScaleWork *)kjataCircleWork);
    kjataCircleFade = fade / 2 + 0x800;
    PsxSetRotMatrix((PsxTurnMatrix *)((int)kjataCircleWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)kjataCircleWork + 16));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&kjataCircleRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxCompMatrix((PsxMatrix *)kjataSceneView, kjataInnerCircleMatrix, (PsxMatrixNode *)((int)kjataCircleWork + 16));
    PsxScaleMatrix((PsxMatrix *)((int)kjataCircleWork + 16), (ScaleWork *)kjataCircleWork);
    kjataInnerCircleFade = fade;
    PsxSetRotMatrix((PsxTurnMatrix *)((int)kjataCircleWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)kjataCircleWork + 16));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&kjataInnerCircleRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        PsxRotMatrixY(64, (PsxMatrix *)kjataCircleMatrixA);
        PsxRotMatrixY(-64, (PsxMatrix *)kjataCircleMatrixB);
        circleHere->frame++;
    }
}

/* WHAT IT DOES: Starts the rays that stand up round the edge of the circle.
 * HOW: One a frame for 20 frames, at a chance place on the edge, leaning outwards.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004FFF8F ff7 StartKjataCircleRays */
void StartKjataCircleRays(void)
{
    MovingEffectTask *ray;
    int index;
    EffectTask *starter;
    int angle;

    starter = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (index = 0; index < 1; index++) {
            ray = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKjataCircleRay)];
            angle = rand() & 0xfff;
            ray->x = PsxSin(angle) * 0x111c >> 12;
            ray->z = PsxCos(angle) * 0x111c >> 12;
            ray->stepX = 0xff00;
            ray->stepY = angle;
            ray->stepZ = 0;
        }
        starter->frame++;
        if (starter->frame >= 20) {
            starter->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ray on the edge of the circle.
 * HOW: Gets longer for 3 frames and fades for 5. Its place follows the size of the circle, 5000
 *      units along the scene.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00500080 ff7 RunKjataCircleRay */
void RunKjataCircleRay(void)
{
    int theProgress;
    EffectTask *ray;
    int theTime;
    int unused;

    ray = &effectTasks[currentEffectTask];
    if (!(kjataCircleRayWorkReady & 1)) {
        kjataCircleRayWorkReady |= 1;
        kjataCircleRayWork = (ScaleWork *)GetScratchpad(0);
    }
    kjataCircleRayRequest = GetDrawingOfSet(5, kjataSet);
    kjataCircleRayWork->scaleZ = 0x2000;
    kjataCircleRayWork->scaleY = 0x2000;
    theTime = ray->frame;
    if (theTime < 3) {
        theProgress = (theTime << 12) / 3;
        kjataCircleRayWork->scaleX = theProgress << 13 >> 12;
        kjataCircleRayFade = 0;
    } else {
        theTime -= 3;
        if (theTime < 5) {
            theProgress = (theTime << 12) / 5;
            kjataCircleRayWork->scaleX = 0x2000;
            kjataCircleRayFade = theProgress;
        } else {
            ray->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)ray + 12), (PsxMatrix *)((int)kjataCircleRayWork + 16));
    kjataCircleRayWork->transX = ray->x * kjataCircleSize >> 12;
    kjataCircleRayWork->transY = 0;
    kjataCircleRayWork->transZ = (ray->z * kjataCircleSize >> 12) - 0x1388;
    PsxCompMatrix((PsxMatrix *)kjataSceneView, (char *)((int)kjataCircleRayWork + 16), (PsxMatrixNode *)((int)kjataCircleRayWork + 16));
    PsxScaleMatrix((PsxMatrix *)((int)kjataCircleRayWork + 16), kjataCircleRayWork);
    PsxSetRotMatrix((PsxTurnMatrix *)((int)kjataCircleRayWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)kjataCircleRayWork + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&kjataCircleRayRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        ray->frame++;
    }
}

/* WHAT IT DOES: Starts the glints above the glow on the ground.
 * HOW: One every second frame for 30 frames, 500 to 1500 units from the middle and up to 1000
 *      above the ground, in chance sizes.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00500283 ff7 StartKjataGlints */
void StartKjataGlints(void)
{
    int sizeChance;
    int chanceHeight;
    int distanceChance;
    ShownEffectTask *glint;
    EffectTask *starter;
    int distance;
    int oneAngle;

    starter = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (!(starter->frame % 2)) {
        glint = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunKjataGlint)];
        oneAngle = rand() & 0xfff;
        if (0) {
            distanceChance = 0x5dc;
        } else {
            distanceChance = rand() % 1000 + 500;
        }
        distance = distanceChance;
        glint->x = distance * PsxSin(oneAngle) >> 12;
        if (0) {
            chanceHeight = 0;
        } else {
            chanceHeight = rand() % 1000 - 1000;
        }
        glint->y = *(u16 *)&chanceHeight;
        glint->z = distance * PsxCos(oneAngle) >> 12;
        if (0) {
            sizeChance = 0x1000;
        } else {
            sizeChance = rand() % 0xe00 + 512;
        }
        glint->valueC = sizeChance;
    }
    starter->frame++;
    if (starter->frame >= 30) {
        starter->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one glint above the glow on the ground.
 * HOW: Faces the camera, comes in 2 frames and fades in 4.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005003DC ff7 RunKjataGlint */
void RunKjataGlint(void)
{
    int progress;
    ShownEffectTask *theGlint;
    int time;
    int size;

    theGlint = (ShownEffectTask *)&effectTasks[currentEffectTask];
    kjataGlintRequest = GetDrawingOfSet(3, kjataSet);
    time = theGlint->frame;
    if (time < 2) {
        progress = (time << 12) / 2;
        size = theGlint->valueC * progress >> 12;
        kjataGlintFade = 0;
    } else {
        time -= 2;
        if (time < 4) {
            progress = (time << 12) / 4;
            size = theGlint->valueC;
            kjataGlintFade = progress;
        } else {
            theGlint->state = 0xffff;
            return;
        }
    }
    PlaceKjataBillboard((EffectScratchVector *)((int)theGlint + 4), size, 0);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&kjataGlintRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        theGlint->frame++;
    }
}

/* The round surface at kjataWaveMesh: 33 rings of 16 points, then one record of 24 words for each quad
 * between two rings. */
struct WaveMesh {
    /* 0x0000 */ s16 points[33][16][4];
    /* 0x1080 */ int prims[32][16][24];
};

/* WHAT IT DOES: Draws a round surface whose waves die down: the ground that Kjata sets moving.
 * HOW: Waits 13 frames, building the mesh on the first. Then the waves get lower over 30 frames
 *      and stay flat for 32 more. All 32 rings of 16 quads are drawn in one colour, from one of
 *      two sets of packets. The number of the set is put back to 0 before each drawing, so only
 *      the first set is ever used. The surface shows a picture of the ground of the stage.
 * Entry: nothing.
 * Exit: nothing; the task is ended or its frame count goes up. */
/* @implements 0x005004EF ff7 RunKjataGroundWave */
void RunKjataGroundWave(void)
{
    int colour;
    int column;
    KjataWaveQuad *waveQuad;
    int ringHere;
    int progress;
    int curWaveHeight;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (!(kjataWaveWorkReady & 1)) {
        kjataWaveWorkReady |= 1;
        kjataWaveWork = (EffectScratchWork *)GetScratchpad(0);
    }
    time = taskNow->frame;
    if (time < 13) {
        if (!time) {
            PrepareKjataGroundPicture();
            BuildKjataWaveMesh();
        }
    } else {
        if (!battlePaused) {
            time -= 13;
            if (time < 30) {
                for (ringHere = 0; ringHere < 1; ringHere++) {
                    progress = (time + ringHere << 12) / 30;
                    curWaveHeight = (progress * -1000 >> 12) + 1000;
                    PushKjataWave(-((PsxSin(progress * 5) + 0x1000) / 2) * curWaveHeight >> 12);
                }
            } else {
                time -= 30;
                if (time < 32) {
                    for (ringHere = 0; ringHere < 1; ringHere++) {
                        PushKjataWave(0);
                    }
                } else {
                    taskNow->state = 0xffff;
                    return;
                }
            }
        }
        PsxSetFarColour(stageColourRed, stageColourGreen, stageColourBlue);
        PsxDpqColour((ColourBytes *)kjataWaveColour, stageFadeLevel, (ColourBytes *)&colour);
        colour = colour & 0xffffff | 0x2c000000;
        PsxSetRotMatrix((PsxTurnMatrix *)kjataSceneView);
        PsxSetTransMatrix((PsxMatrixNode *)kjataSceneView);
        kjataWavePacketSet = 0;
        UpdateGteMatrices();
        SetPrimitiveSprite(11, 4, (int)GetEffectTexture(kjataGroundPictureSlot));
        for (ringHere = 0; ringHere < 32; ringHere++) {
            for (column = 0; column < 16; column++) {
                waveQuad = (KjataWaveQuad *)((WaveMesh *)kjataWaveMesh)->prims[ringHere][column];
                kjataWaveWork->x = (int)PsxRotAverage4((QuadCorners *)waveQuad->point0, (SmokeEffectTask *)waveQuad->point1, (TrailEdge *)waveQuad->point2, (SmokeEffectTask *)waveQuad->point3, (int)kjataWaveWork + 4, (int *)((int)kjataWaveWork + 8));
                if (!(kjataWaveWork->z & 0x60000)) {
                    waveQuad[kjataWavePacketSet].colour = colour;
                    DrawPsxPrimitive((PsxPacket *)((int)waveQuad + kjataWavePacketSet * 40 + 16));
                }
            }
        }
        kjataWavePacketSet ^= 1;
    }
    if (!battlePaused) {
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Chooses how the picture of the ground is taken for the wave.
 * HOW: 128 pixels wide and high, or 256 in the high screen mode. The ground is seen from
 *      straight above, moved so that the scene is in the middle and turned with the scene.
 * Entry: nothing.
 * Exit: the picture is asked for. */
/* @implements 0x005007C8 ff7 PrepareKjataGroundPicture */
void PrepareKjataGroundPicture(void)
{
    int groundMatrix[8];

    if (battleResolutionMode != 2) {
        kjataGroundPictureLeft = battleViewX;
        kjataGroundPictureTop = battleViewY;
        kjataGroundPictureHeight = 128;
        kjataGroundPictureWidth = kjataGroundPictureHeight;
    } else {
        kjataGroundPictureLeft = battleViewX;
        kjataGroundPictureTop = battleViewY;
        kjataGroundPictureHeight = 256;
        kjataGroundPictureWidth = kjataGroundPictureHeight;
    }
    kjataGroundPictureScaleZ = kjataSceneMatrix;
    kjataGroundPictureMatrix = kjataGroundPictureScaleZ;
    if (kjataSceneYaw) {
        kjataGroundPictureZ = kjataSceneZ;
    } else {
        kjataGroundPictureZ = -kjataSceneZ;
    }
    PsxCompMatrix((PsxMatrix *)kjataGroundViewMatrix, (char *)&kjataGroundPictureMatrix, (PsxMatrixNode *)groundMatrix);
    TakeKjataGroundPicture((PsxTurnMatrix *)groundMatrix, (PsxShortVector *)&kjataGroundPictureLeft);
}

/* WHAT IT DOES: Asks for a texture with the ground of the stage as seen through a matrix.
 * HOW: Does nothing when the battle's resources or its stage are missing. The texture is taken
 *      from the four run-time places.
 * Entry: the matrix and the part of the screen.
 * Exit: the texture place is kept. */
/* @implements 0x005008A5 ff7 TakeKjataGroundPicture */
void TakeKjataGroundPicture(PsxTurnMatrix *groundMatrix, PsxShortVector *area)
{
    int loadedStage;
    PictureCopyRequest *copy;

    PsxSetRotMatrix(groundMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)groundMatrix);
    if (battleResources && *(int *)battleResources) {
        loadedStage = *(int *)battleResources;
        copy = TakeEffectTexture();
        if (copy) {
            copy->source = 1;
            copy->model = GetStagePart(1, loadedStage);
            PsxMatrixToTransposedFloat(groundMatrix, (Matrix4 *)((int)copy + 136));
            copy->colourKeyOn = 1;
            copy->textureKind = 12;
            copy->blendKind = 1;
            copy->blendKind = 4;
            copy->left = area->x;
            copy->top = area->y;
            copy->width = area->z;
            copy->height = area->height;
            copy->stepX = 1;
            copy->stepY = 1;
            kjataGroundPictureSlot = copy->slot;
        }
    }
}

/* WHAT IT DOES: Builds the mesh of the round surface: the quads of 32 rings and the points of
 *      33.
 * HOW: Each quad gets the addresses of its four points and texture coordinates from a circle
 *      that grows with the ring. The coordinates are halved in low resolution. The points lie
 *      on circles in one plane, moved back by 5000.
 * Entry: nothing.
 * Exit: nothing; the mesh is filled in. */
/* @implements 0x005009CE ff7 BuildKjataWaveMesh */
void BuildKjataWaveMesh(void)
{
    int nextAngle;
    int packetSet;
    int angle;
    int column;
    KjataNewWaveQuad *waveQuad;
    int ring;
    int thisOuterRadius;
    int innerRadiusKept;

    for (ring = 0; ring < 32; ring++) {
        innerRadiusKept = ring * 4;
        thisOuterRadius = innerRadiusKept + 4 < 128 ? innerRadiusKept + 4 : 127;
        for (column = 0; column < 16; column++) {
            waveQuad = (KjataNewWaveQuad *)((WaveMesh *)kjataWaveMesh)->prims[ring][column];
            waveQuad->point0 = (int)kjataWaveMesh + ring * 128 + column * 8;
            waveQuad->point1 = (int)kjataWaveMesh + ring * 128 + (column + 1) % 16 * 8;
            waveQuad->point2 = (int)kjataWaveMesh + (ring + 1) * 128 + column * 8;
            waveQuad->point3 = (int)kjataWaveMesh + (ring + 1) * 128 + (column + 1) % 16 * 8;
            angle = (column << 12) / 16;
            nextAngle = (column + 1 << 12) / 16;
            for (packetSet = 0; packetSet < 1; packetSet++) {
                *(int *)((char *)waveQuad + packetSet * 40 + 16) = 0x9000000;
                *(u8 *)((char *)waveQuad + packetSet * 40 + 28) = (innerRadiusKept * PsxSin(angle) >> 12) + 128;
                *(u8 *)((char *)waveQuad + packetSet * 40 + 29) = (innerRadiusKept * PsxCos(angle) >> 12) + 128;
                *(u8 *)((char *)waveQuad + packetSet * 40 + 36) = (innerRadiusKept * PsxSin(nextAngle) >> 12) + 128;
                *(u8 *)((char *)waveQuad + packetSet * 40 + 37) = (innerRadiusKept * PsxCos(nextAngle) >> 12) + 128;
                *(u8 *)((char *)waveQuad + packetSet * 40 + 44) = (thisOuterRadius * PsxSin(angle) >> 12) + 128;
                *(u8 *)((char *)waveQuad + packetSet * 40 + 45) = (thisOuterRadius * PsxCos(angle) >> 12) + 128;
                *(u8 *)((char *)waveQuad + packetSet * 40 + 52) = (thisOuterRadius * PsxSin(nextAngle) >> 12) + 128;
                *(u8 *)((char *)waveQuad + packetSet * 40 + 53) = (thisOuterRadius * PsxCos(nextAngle) >> 12) + 128;
                *(s16 *)((char *)waveQuad + packetSet * 40 + 38) = 300;
                if (battleResolutionMode != 2) {
                    *(u8 *)((char *)waveQuad + packetSet * 40 + 28) >>= 1;
                    *(u8 *)((char *)waveQuad + packetSet * 40 + 29) >>= 1;
                    *(u8 *)((char *)waveQuad + packetSet * 40 + 36) >>= 1;
                    *(u8 *)((char *)waveQuad + packetSet * 40 + 37) >>= 1;
                    *(u8 *)((char *)waveQuad + packetSet * 40 + 44) >>= 1;
                    *(u8 *)((char *)waveQuad + packetSet * 40 + 45) >>= 1;
                    *(u8 *)((char *)waveQuad + packetSet * 40 + 52) >>= 1;
                    *(u8 *)((char *)waveQuad + packetSet * 40 + 53) >>= 1;
                }
            }
        }
    }
    for (ring = 0; ring < 33; ring++) {
        innerRadiusKept = ring < 32 ? ring * 4 * 96 : 0x2fa0;
        for (column = 0; column < 16; column++) {
            angle = (column << 12) / 16;
            *(s16 *)((char *)kjataWaveMesh + ring * 128 + column * 8) = innerRadiusKept * PsxSin(angle) >> 12;
            *(s16 *)((char *)kjataWaveMesh + ring * 128 + column * 8 + 2) = 0;
            *(s16 *)((char *)kjataWaveMesh + ring * 128 + column * 8 + 4) = (-innerRadiusKept * PsxCos(angle) >> 12) - 0x1388;
        }
    }
}

/* WHAT IT DOES: Lets the waves of the surface run outwards by one ring.
 * HOW: Each ring takes the heights of the ring inside it; the innermost one gets the new
 *      height.
 * Entry: the new height.
 * Exit: nothing. */
/* @implements 0x00500E76 ff7 PushKjataWave */
void PushKjataWave(s16 height)
{
    int column;
    int ring;

    for (ring = 32; ring > 0; ring--) {
        for (column = 0; column < 16; column++) {
            *(s16 *)((char *)kjataWaveMesh + ring * 128 + column * 8 + 2) = *(s16 *)((char *)kjataWaveMesh + (ring - 1) * 128 + column * 8 + 2);
        }
    }
    for (ring = 0; ring < 16; ring++) {
        *(s16 *)((char *)kjataWaveMesh + ring * 8 + 2) = height;
    }
}

/* WHAT IT DOES: Starts the task that lets one actor ride on the wave.
 * HOW: The number of the actor is kept in the word that ends the task.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00500F0F ff7 StartKjataWaveRider */
void StartKjataWaveRider(s16 actor)
{
    s16 *riderState;

    riderState = (s16 *)(StartEffectTask((int)RunKjataWaveRider) * 32 + (int)&effectTasks[0].state);
    *riderState = actor;
}

/* WHAT IT DOES: Moves one actor up and down with the wave.
 * HOW: Works out how far the actor stands from the middle of the wave and mixes the heights of
 *      the two rings beside it, which are 384 units apart. The shadow is switched off as soon
 *      as the height changes. After 75 frames height and shadow are put back.
 * Entry: none; reads the running effect task; its state is the actor.
 * Exit: the actor's height is set. */
/* @implements 0x00500F3C ff7 RunKjataWaveRider */
void RunKjataWaveRider(void)
{
    ActorState *actor;
    EffectTask *riderTask;
    int distance;
    int fraction;

    riderTask = &effectTasks[currentEffectTask];
    actor = &battleActorStates[riderTask->state];
    if (!(kjataRiderWorkReady & 1)) {
        kjataRiderWorkReady |= 1;
        kjataRiderWork = (EffectScratchVector *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        if (!riderTask->frame) {
            riderTask->y = actor->y;
            riderTask->x = actor->displayFlags;
        }
        kjataRiderWork->y = 0;
        kjataRiderWork->x = 0;
        kjataRiderWork->z = 0xec78;
        PsxApplyMatrixSV((PsxMatrix *)&kjataSceneMatrix, kjataRiderWork, (PointWork *)kjataRiderWork);
        kjataRiderWork->scaleX = actor->x - (kjataRiderWork->x + kjataSceneX);
        kjataRiderWork->scaleY = 0;
        kjataRiderWork->scaleZ = actor->z - (kjataRiderWork->z + kjataSceneZ);
        distance = PsxSquareRoot0(PsxVectorNormal((EffectScratchWork *)((int)kjataRiderWork + 8), (EffectScratchWork *)((int)kjataRiderWork + 8)));
        fraction = (distance % 384 << 12) / 384;
        distance /= 384;
        actor->y = kjataWaveMesh[distance].height * (0x1000 - fraction) + kjataWaveMesh[distance + 1].height * fraction >> 12;
        if (actor->y != riderTask->y) {
            actor->displayFlags |= 0x10;
        }
        riderTask->frame++;
        if (riderTask->frame >= 75) {
            actor->y = riderTask->y;
            actor->displayFlags = actor->displayFlags & ~0x10 | riderTask->x & 0x10;
            riderTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts a shake of the camera.
 * HOW: Only notes the four values in the new task.
 * Entry: how strong it is, and the frames it grows, stays and dies down.
 * Exit: nothing. */
/* @implements 0x0050116F ff7 StartKjataShake */
void StartKjataShake(s16 strength, s16 growFrames, s16 holdFrames, s16 fadeFrames)
{
    EffectTask *shake;

    shake = &effectTasks[StartEffectTask((int)RunKjataShake)];
    shake->x = strength;
    shake->y = growFrames;
    shake->z = holdFrames;
    shake->valueA = fadeFrames;
}

/* WHAT IT DOES: Shakes the camera up and down.
 * HOW: The strength grows, stays and dies down in the frames given; the direction changes in
 *      every frame.
 * Entry: none; reads the running effect task.
 * Exit: the camera's shake is set, and 0 at the end. */
/* @implements 0x005011BE ff7 RunKjataShake */
void RunKjataShake(void)
{
    int theProgress;
    EffectTask *shake;
    int time;
    int theStrength;

    shake = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        time = shake->frame;
        if (time < shake->y) {
            theProgress = (time << 12) / shake->y;
            theStrength = shake->x * theProgress >> 12;
        } else {
            time -= shake->y;
            if (time < shake->z) {
                theStrength = shake->x;
            } else {
                time -= shake->z;
                if (time < shake->valueA) {
                    theProgress = (time << 12) / shake->valueA;
                    theStrength = shake->x * (0x1000 - theProgress) >> 12;
                } else {
                    shake->state = 0xffff;
                    cameraShakeY = 0;
                    return;
                }
            }
        }
        cameraShakeY = shake->frame & 1 ? theStrength : -theStrength;
        shake->frame++;
    }
}

/* WHAT IT DOES: Turns the whole screen white for a moment at the start of the summon.
 * HOW: The white comes in 7 frames and, from frame 12 on, goes again in 10.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005012E7 ff7 FlashKjataScreenWhite */
void FlashKjataScreenWhite(void)
{
    EffectTask *whitening;

    whitening = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!whitening->frame) {
            FadeScreenToWhite(7);
        }
        if (whitening->frame == 12) {
            FadeScreenFromWhite(10);
            whitening->state = 0xffff;
        }
        whitening->frame++;
    }
}
