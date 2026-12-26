#include "game.h"

/* WHAT IT DOES: Loads the models, pictures and sounds of the summon Hades.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 12 files of the folder summon/hardeath with keep kind 0 and then for the sounds.
 * Entry: nothing.
 * Exit: the set of the summon is loaded. */
/* @implements 0x004B6220 ff7 LoadHadesSummonFiles */
void LoadHadesSummonFiles(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !hadesSet) {
        myDrawingCount = 12;
        drawings = hadesFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("summon/hardeath", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&hadesSet, (void *)resourcePart);
        LoadSoundSets(hadesSounds);
    }
}

/* WHAT IT DOES: Starts the summon Hades.
 * HOW: Loads the files if needed and starts the scene.
 * Entry: the mask of the targets and the actor that summons.
 * Exit: 0 always. */
/* @implements 0x004B62C1 ff7 StartHadesSummon */
int StartHadesSummon(int targets, int summoner)
{
    LoadHadesSummonFiles();
    PrepareHadesScene(targets, summoner);
    return 0;
}

/* WHAT IT DOES: Notes who summons Hades and against whom, and starts the task that sets the
 *      scene up.
 * HOW: The memory of the particles lies over data that is no longer needed once the scene is
 *      set up. The sign that the scene ends is cleared.
 * Entry: the mask of the targets and the actor that summons.
 * Exit: nothing. */
/* @implements 0x004B62DD ff7 PrepareHadesScene */
void PrepareHadesScene(int targets, int summoner)
{
    StartEffectTask((int)SetUpHadesScene);
    hadesParticles = (HadesSmokePuff *)hadesParticleMemory;
    hadesTargets = targets;
    hadesSummoner = summoner;
    hadesSceneEnded = 0;
}

/* WHAT IT DOES: Puts the scene of Hades before the targets and starts its tasks.
 * HOW: The scene stands 5500 units from the middle of the targets towards the summoner, turned
 *      by half a turn when the summoner is on the far side. The matrix of the cauldron is 1665
 *      units up and 0xE00 in size. Fifteen palettes are made, each with the same 15 colours
 *      moved on by one place; nothing in this file reads them. Then the scene and the camera
 *      script start. Runs once.
 * Entry: none; reads the targets and the summoner noted before.
 * Exit: nothing. */
/* @implements 0x004B6314 ff7 SetUpHadesScene */
void SetUpHadesScene(void)
{
    EffectTask *scene;
    s16 *colours;
    int thePalette;
    int colourIndex;
    s16 myTurnAngles[2];
    s16 turnZ;
    s16 oneColour;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    scene = &effectTasks[currentEffectTask];
    scene->state = 0xffff;
    scene = &effectTasks[StartEffectTask((int)RunHadesSummon)];
    GetTargetsCentre(hadesTargets, (PointWork *)((int)scene + 4));
    PsxRotMatrixYXZ((EffectScratchVector *)hadesSceneAngles, (PsxMatrix *)hadesCauldronMatrix);
    scaleZ = 0xe00;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)hadesCauldronMatrix, (ScaleWork *)&scaleX);
    hadesCauldronX = 0;
    hadesCauldronY = -0x681;
    hadesCauldronZ = 0;
    if (scene->z < battleActorStates[hadesSummoner].z) {
        hadesSceneZ = scene->z + 0x157c;
    } else {
        hadesSceneYaw = 0x800;
        hadesSceneZ = scene->z - 0x157c;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)hadesSceneAngles, (PsxMatrix *)hadesSceneMatrix);
    myTurnAngles[0] = 0;
    myTurnAngles[1] = 100;
    turnZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)myTurnAngles, (PsxMatrix *)hadesGroundMatrix);
    colours = (s16 *)hadesPaletteColours;
    for (colourIndex = 0; colourIndex < 15; colourIndex++) {
        oneColour = *colours;
        colours++;
        hadesTurnedPalettes[colourIndex].firstColour = 0;
        for (thePalette = 0; thePalette < 15; thePalette++) {
            *(s16 *)((char *)hadesTurnedPalettes + thePalette * 32 + ((thePalette + colourIndex) % 15) * 2 + 2) = oneColour;
        }
    }
    StartHadesCameraScript((int)hadesCameraScript, (int)hadesSceneMatrix, hadesSummoner);
}

/* WHAT IT DOES: Starts the task that leads the camera through the summon Hades.
 * HOW: Gives the new task its script, the matrix of the scene and the actor that is used when
 *      the script names none.
 * Entry: the script, the matrix its places are turned by, and the actor.
 * Exit: nothing. */
/* @implements 0x004B64D8 ff7 StartHadesCameraScript */
void StartHadesCameraScript(int scriptArg, int sceneMatrix, int summoner)
{
    ScriptedEffectTask *cameraTask;

    cameraTask = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunHadesCameraScript)];
    cameraTask->script = (s16 *)scriptArg;
    cameraTask->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    cameraTask->actorOrPage = summoner;
}

/* WHAT IT DOES: Leads the camera through the summon Hades: moves its eye and the point it looks
 *      at as a script tells.
 * HOW: Eye and point looked at are two tracks, each with a command and the frames it still
 *      lasts. When one of them has run out, commands are read until both are busy again; bit
 *      0x40 of a command means the eye. 0 waits, 1 sets a place, 2 moves in a straight line, 3
 *      moves and lets the distance to the other track change evenly, 4 moves with a steady
 *      acceleration, 5 moves with a softened start or end, 6 ties the track to an actor or one
 *      of its bones, 7 unties it, 8 sets the distance of the projection, 9 leaves the camera
 *      alone for a time. Any other command ends the task. For command 3 the other track is
 *      followed for as many frames as this command lasts. Then both tracks go one step on, and
 *      the places are turned by the scene's matrix and given to the camera. Without a matrix
 *      they are copied as they are. While the battle is paused nothing moves, but the camera is
 *      still set.
 * Entry: none; reads the running effect task. Its field for the texture page holds the actor
 *        that is used when command 6 gives actor 0.
 * Exit: the eye of the camera and the point it looks at are set. */
/* @implements 0x004B6518 ff7 RunHadesCameraScript */
void RunHadesCameraScript(void)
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
            hadesEyeFrames = 0;
            hadesTargetFrames = 0;
            hadesEyeActor = 0xffff;
            hadesTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!hadesEyeFrames || !hadesTargetFrames) {
            opcode = *cameraTask->script;
            cameraTask->script++;
            if (opcode & 0x40) {
                hadesCameraTrack = (HadesCameraTrack *)&hadesEyeTrack;
                hadesOtherTrack = (HadesCameraTrack *)&hadesTargetTrack;
            } else {
                hadesCameraTrack = (HadesCameraTrack *)&hadesTargetTrack;
                hadesOtherTrack = (HadesCameraTrack *)&hadesEyeTrack;
            }
            hadesCameraTrack->command = opcode & ~0xc0;
            switch ((u32)hadesCameraTrack->command) {
            case 0:
                hadesCameraTrack->framesLeft = ReadHadesCameraLength((int *)((int)cameraTask + 12));
                break;
            case 1:
                hadesCameraTrack->x = *cameraTask->script;
                cameraTask->script++;
                hadesCameraTrack->y = *cameraTask->script;
                cameraTask->script++;
                hadesCameraTrack->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                hadesCameraTrack->framesLeft = ReadHadesCameraLength((int *)((int)cameraTask + 12));
                hadesCameraTrack->stepX = (*cameraTask->script - hadesCameraTrack->x) / hadesCameraTrack->framesLeft;
                cameraTask->script++;
                hadesCameraTrack->stepY = (*cameraTask->script - hadesCameraTrack->y) / hadesCameraTrack->framesLeft;
                cameraTask->script++;
                hadesCameraTrack->stepZ = (*cameraTask->script - hadesCameraTrack->z) / hadesCameraTrack->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                vectorHeld->x = hadesOtherTrack->x - hadesCameraTrack->x;
                vectorHeld->y = hadesOtherTrack->y - hadesCameraTrack->y;
                vectorHeld->z = hadesOtherTrack->z - hadesCameraTrack->z;
                hadesCameraTrack->distance = PsxSquareRoot0(vectorHeld->x * vectorHeld->x + vectorHeld->y * vectorHeld->y + vectorHeld->z * vectorHeld->z);
                *(Block8 *)((char *)hadesCameraTrack + 24) = *(Block8 *)((char *)hadesCameraTrack + 16);
                hadesCameraTrack->framesLeft = ReadHadesCameraLength((int *)((int)cameraTask + 12));
                vectorHeld->x = *cameraTask->script;
                cameraTask->script++;
                vectorHeld->y = *cameraTask->script;
                cameraTask->script++;
                vectorHeld->z = *cameraTask->script;
                cameraTask->script++;
                hadesCameraTrack->stepX = (vectorHeld->x - hadesCameraTrack->x) / hadesCameraTrack->framesLeft;
                hadesCameraTrack->stepY = (vectorHeld->y - hadesCameraTrack->y) / hadesCameraTrack->framesLeft;
                hadesCameraTrack->stepZ = (vectorHeld->z - hadesCameraTrack->z) / hadesCameraTrack->framesLeft;
                switch (hadesOtherTrack->command) {
                case 2:
                    targetPoint->x = hadesOtherTrack->x + hadesOtherTrack->stepX * hadesCameraTrack->framesLeft;
                    targetPoint->y = hadesOtherTrack->y + hadesOtherTrack->stepY * hadesCameraTrack->framesLeft;
                    targetPoint->z = hadesOtherTrack->z + hadesOtherTrack->stepZ * hadesCameraTrack->framesLeft;
                    break;
                default:
                    targetPoint->x = hadesOtherTrack->x;
                    targetPoint->y = hadesOtherTrack->y;
                    targetPoint->z = hadesOtherTrack->z;
                }
                vectorHeld->x -= targetPoint->x;
                vectorHeld->y -= targetPoint->y;
                vectorHeld->z -= targetPoint->z;
                hadesCameraTrack->distanceStep = (PsxSquareRoot0(vectorHeld->x * vectorHeld->x + vectorHeld->y * vectorHeld->y + vectorHeld->z * vectorHeld->z) - hadesCameraTrack->distance) / hadesCameraTrack->framesLeft;
                break;
            case 4:
                hadesCameraTrack->framesLeft = ReadHadesCameraLength((int *)((int)cameraTask + 12));
                vectorHeld->x = *cameraTask->script - hadesCameraTrack->x;
                cameraTask->script++;
                vectorHeld->y = *cameraTask->script - hadesCameraTrack->y;
                cameraTask->script++;
                vectorHeld->z = *cameraTask->script - hadesCameraTrack->z;
                cameraTask->script++;
                hadesCameraTrack->baseX = (vectorHeld->x - hadesCameraTrack->stepX * hadesCameraTrack->framesLeft) * 2 / (hadesCameraTrack->framesLeft * hadesCameraTrack->framesLeft);
                hadesCameraTrack->baseY = (vectorHeld->y - hadesCameraTrack->stepY * hadesCameraTrack->framesLeft) * 2 / (hadesCameraTrack->framesLeft * hadesCameraTrack->framesLeft);
                hadesCameraTrack->baseZ = (vectorHeld->z - hadesCameraTrack->stepZ * hadesCameraTrack->framesLeft) * 2 / (hadesCameraTrack->framesLeft * hadesCameraTrack->framesLeft);
                break;
            case 5:
                hadesCameraTrack->framesLeft = ReadHadesCameraLength((int *)((int)cameraTask + 12));
                hadesCameraTrack->easeStrength = *cameraTask->script;
                cameraTask->script++;
                hadesCameraTrack->distance = 0;
                hadesCameraTrack->distanceStep = 0x1000 / hadesCameraTrack->framesLeft;
                hadesCameraTrack->baseX = hadesCameraTrack->x;
                hadesCameraTrack->baseY = hadesCameraTrack->y;
                hadesCameraTrack->baseZ = hadesCameraTrack->z;
                hadesCameraTrack->stepX = *cameraTask->script - hadesCameraTrack->x;
                cameraTask->script++;
                hadesCameraTrack->stepY = *cameraTask->script - hadesCameraTrack->y;
                cameraTask->script++;
                hadesCameraTrack->stepZ = *cameraTask->script - hadesCameraTrack->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(hadesCameraTrack->actor = *cameraTask->script++)) {
                    hadesCameraTrack->actor = cameraTask->actorOrPage;
                }
                hadesCameraTrack->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                hadesCameraTrack->actor = 0xffff;
                break;
            case 9:
                hadesCameraTrack->framesLeft = ReadHadesCameraLength((int *)((int)cameraTask + 12));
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
        hadesCameraTrack = (HadesCameraTrack *)&hadesEyeTrack;
        hadesOtherTrack = (HadesCameraTrack *)&hadesTargetTrack;
        for (track = 0; track < 2; track++) {
            switch ((u32)hadesCameraTrack->command) {
            case 0:
                break;
            case 4:
                hadesCameraTrack->stepX += hadesCameraTrack->baseX;
                hadesCameraTrack->stepY += hadesCameraTrack->baseY;
                hadesCameraTrack->stepZ += hadesCameraTrack->baseZ;
            case 2:
                hadesCameraTrack->x += hadesCameraTrack->stepX;
                hadesCameraTrack->y += hadesCameraTrack->stepY;
                hadesCameraTrack->z += hadesCameraTrack->stepZ;
                break;
            case 3:
                hadesCameraTrack->baseX += hadesCameraTrack->stepX;
                hadesCameraTrack->baseY += hadesCameraTrack->stepY;
                hadesCameraTrack->baseZ += hadesCameraTrack->stepZ;
                hadesCameraTrack->distance += hadesCameraTrack->distanceStep;
                rotated->x = hadesOtherTrack->x - hadesCameraTrack->baseX;
                rotated->y = hadesOtherTrack->y - hadesCameraTrack->baseY;
                rotated->z = hadesOtherTrack->z - hadesCameraTrack->baseZ;
                PsxVectorNormalS(rotated, vectorHeld);
                hadesCameraTrack->x = hadesOtherTrack->x - (vectorHeld->x * hadesCameraTrack->distance >> 12);
                hadesCameraTrack->y = hadesOtherTrack->y - (vectorHeld->y * hadesCameraTrack->distance >> 12);
                hadesCameraTrack->z = hadesOtherTrack->z - (vectorHeld->z * hadesCameraTrack->distance >> 12);
                break;
            case 5:
                hadesCameraTrack->distance += hadesCameraTrack->distanceStep;
                eased = hadesCameraTrack->distance;
                eased = EaseHadesCamera(eased, hadesCameraTrack->easeStrength);
                hadesCameraTrack->x = hadesCameraTrack->baseX + (hadesCameraTrack->stepX * eased >> 12);
                hadesCameraTrack->y = hadesCameraTrack->baseY + (hadesCameraTrack->stepY * eased >> 12);
                hadesCameraTrack->z = hadesCameraTrack->baseZ + (hadesCameraTrack->stepZ * eased >> 12);
            }
            hadesCameraTrack->framesLeft--;
            hadesCameraTrack = (HadesCameraTrack *)&hadesTargetTrack;
            hadesOtherTrack = (HadesCameraTrack *)&hadesEyeTrack;
        }
    }
    if (cameraTask->parentMatrix) {
        if (hadesEyeTrack != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (hadesEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&hadesEyePoint, rotated, &projectionFlags);
                cameraEyeX = rotated->x;
                cameraEyeY = rotated->y;
                cameraEyeZ = rotated->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&hadesEyePoint, rotated);
                if (hadesEyeBone != -1) {
                    GetActorBonePosition(hadesEyeActor, hadesEyeBone, (PointWork *)vectorHeld);
                } else {
                    vectorHeld->x = battleActorStates[hadesEyeActor].x;
                    vectorHeld->y = battleActorStates[hadesEyeActor].y;
                    vectorHeld->z = battleActorStates[hadesEyeActor].z;
                }
                cameraEyeX = rotated->x + vectorHeld->x;
                cameraEyeY = rotated->y + vectorHeld->y;
                cameraEyeZ = rotated->z + vectorHeld->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (hadesTargetTrack != 9) {
            if (hadesTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&hadesTargetPoint, rotated, &projectionFlags);
                cameraTargetX = rotated->x;
                cameraTargetY = rotated->y;
                cameraTargetZ = rotated->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&hadesTargetPoint, rotated);
                if (hadesTargetBone != -1) {
                    GetActorBonePosition(hadesTargetActor, hadesTargetBone, (PointWork *)vectorHeld);
                } else {
                    vectorHeld->x = battleActorStates[hadesTargetActor].x;
                    vectorHeld->y = battleActorStates[hadesTargetActor].y;
                    vectorHeld->z = battleActorStates[hadesTargetActor].z;
                }
                cameraTargetX = rotated->x + vectorHeld->x;
                cameraTargetY = rotated->y + vectorHeld->y;
                cameraTargetZ = rotated->z + vectorHeld->z;
            }
        }
    } else {
        if (hadesEyeTrack != 9) {
            *(int *)&cameraEyeX = hadesEyePoint;
            *(int *)&cameraEyeZ = hadesEyePointZ;
        }
        if (hadesTargetTrack != 9) {
            *(int *)&cameraTargetX = hadesTargetPoint;
            *(int *)&cameraTargetZ = hadesTargetPointZ;
        }
    }
}

/* WHAT IT DOES: Reads how many frames a command of Hades's camera script lasts.
 * HOW: A number below 0 stands for a value from a list, taken with the number without its sign.
 * Entry: where the pointer to the script is kept.
 * Exit: the number of frames; the pointer stands behind the word. */
/* @implements 0x004B745E ff7 ReadHadesCameraLength */
s16 ReadHadesCameraLength(int *scriptPointer)
{
    int length;

    length = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (length < 0) {
        length = hadesCameraLengths[-length];
    }
    return length;
}

/* WHAT IT DOES: Softens the start or the end of a movement of Hades's camera.
 * HOW: Puts the progress through a quarter of a sine wave as many times as the high byte of the
 *      strength says: from the end when the strength is below 0, so that the start is soft, and
 *      from the start when it is above 0, so that the end is soft. The low byte then mixes this
 *      with the even progress. Strength 0 changes nothing.
 * Entry: the progress from 0 to 0x1000 and the strength.
 * Exit: the softened progress. */
/* @implements 0x004B7498 ff7 EaseHadesCamera */
int EaseHadesCamera(int progress, int strength)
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
    } else if (strength < 0) {
        strength = -strength;
        thisRounds = strength >> 8;
        progress = 0x1000 - progress;
        for (round = 0; round < thisRounds; round++) {
            progress = PsxSin(progress / 4);
        }
        progress = 0x1000 - progress;
    } else {
        return progress;
    }
    thisRounds = (strength & 0xff) + 1;
    progress = progress * thisRounds + evenProgress * (256 - thisRounds) >> 8;
    return progress;
}

/* WHAT IT DOES: Leads the whole scene of the summon Hades: starts each part on its frame.
 * HOW: The stage goes dark first. On frame 5 the flames and the bands of light start, on 55 the
 *      ground opens, on 115 the pillars rise, on 175 the holder with four flames comes, on 205
 *      shafts of light shoot up and Hades is made ready, on 345 columns of light and sparks
 *      come out of the cauldron, and on 375 the smoke goes to the targets. The effect ends 68
 *      frames later: the stage gets its light back and the sounds are freed. The matrices of
 *      the scene are worked out in every frame, also while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B7584 ff7 RunHadesSummon */
void RunHadesSummon(void)
{
    EffectTask *scene;
    int time;

    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, hadesSceneMatrix, (PsxMatrixNode *)hadesSceneView);
    PsxCompMatrix((PsxMatrix *)hadesSceneView, hadesCauldronMatrix, (PsxMatrixNode *)hadesCauldronView);
    if (battlePaused) {
    } else {
        scene = &effectTasks[currentEffectTask];
        time = scene->frame;
        if (time < 5) {
            if (!time) {
                StartEffectTask((int)DarkenHadesStage);
            }
        } else {
            time -= 5;
            if (time < 40) {
                if (!time) {
                    StartEffectTask((int)StartHadesFlames);
                    StartEffectTask((int)StartHadesLightBands);
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                time -= 40;
                if (time < 10) {
                } else {
                    time -= 10;
                    if (time < 60) {
                        if (!time) {
                            StartEffectTask((int)StartHadesGround);
                        }
                    } else {
                        time -= 60;
                        if (time < 60) {
                            if (!time) {
                                StartEffectTask((int)StartHadesPillars);
                            }
                        } else {
                            time -= 60;
                            if (time < 30) {
                                if (!time) {
                                    StartEffectTask((int)StartHadesFlameHolder);
                                }
                                if (time == 3) {
                                    PlayEffectSound(34, 64, 1);
                                }
                            } else {
                                time -= 30;
                                if (time < 30) {
                                    if (!time) {
                                        hadesShaftCount = 0;
                                        StartEffectTask((int)StartHadesLightShafts);
                                        StartEffectTask((int)StartHadesLightWall);
                                        StartEffectTask((int)ShowHades);
                                    }
                                } else {
                                    time -= 30;
                                    if (time < 48) {
                                        if (time == 41) {
                                            PlayEffectSound(34, 64, 2);
                                            UnloadSoundEffect(660, 0);
                                            UnloadSoundEffect(661, 0);
                                            UnloadSoundEffect(662, 0);
                                        }
                                    } else {
                                        time -= 48;
                                        if (time < 62) {
                                        } else {
                                            time -= 62;
                                            if (time < 30) {
                                                if (!time) {
                                                    StartEffectTask((int)StartHadesLightColumns);
                                                    StartEffectTask((int)StartHadesCauldronSpray);
                                                }
                                                if (time == 3) {
                                                    PlayEffectSound(34, 64, 3);
                                                    UnloadSoundEffect(663, 1);
                                                    UnloadSoundEffect(664, 1);
                                                    UnloadSoundEffect(665, 1);
                                                }
                                            } else {
                                                time -= 30;
                                                if (time < 999) {
                                                    if (!time) {
                                                        StartEffectTask((int)StartHadesSmokeCloud);
                                                        StartEffectTask((int)StartHadesTargetRings);
                                                        StartEffectTask((int)ShowHadesHits);
                                                    }
                                                    if (time == 68) {
                                                        StartEffectTask((int)LightenHadesStage);
                                                        scene->state = 0xffff;
                                                        UnloadSoundEffect(666, 2);
                                                        UnloadSoundEffect(667, 2);
                                                        UnloadSoundEffect(668, 2);
                                                        UnloadSoundEffect(669, 3);
                                                        UnloadSoundEffect(670, 3);
                                                        UnloadSoundEffect(671, 3);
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
        scene->frame++;
    }
}

/* WHAT IT DOES: Darkens the stage for the summon Hades.
 * HOW: Sets the colour the stage fades to and goes up by 384 a frame for 8 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B78D9 ff7 DarkenHadesStage */
void DarkenHadesStage(void)
{
    EffectTask *darkening;

    if (battlePaused) {
    } else {
        darkening = &effectTasks[currentEffectTask];
        if (!darkening->frame) {
            *(int *)&stageColourRed = hadesStageColour;
        }
        stageFadeLevel = darkening->frame * 384;
        if (darkening->frame >= 7) {
            darkening->state = 0xffff;
        }
        darkening->frame++;
    }
}

/* WHAT IT DOES: Gives the stage its light back at the end of the summon Hades.
 * HOW: Goes down from 0xC00 by 384 a frame for 8 frames and then clears the colour. It also
 *      works out the matrices of the scene, because the leading task has ended.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B7951 ff7 LightenHadesStage */
void LightenHadesStage(void)
{
    EffectTask *lightening;

    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, hadesSceneMatrix, (PsxMatrixNode *)hadesSceneView);
    PsxCompMatrix((PsxMatrix *)hadesSceneView, hadesCauldronMatrix, (PsxMatrixNode *)hadesCauldronView);
    if (battlePaused) {
    } else {
        lightening = &effectTasks[currentEffectTask];
        stageFadeLevel = 0xc00 - lightening->frame * 384;
        if (lightening->frame >= 7) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            lightening->state = 0xffff;
        }
        lightening->frame++;
    }
}

/* WHAT IT DOES: Lights the four flames that stand around the scene at the start.
 * HOW: Each has its own frame in a list. The side of its picture, its first picture and the
 *      beat of its glow are left to chance. Ends with the frame of the last flame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B7A07 ff7 StartHadesFlames */
void StartHadesFlames(void)
{
    EffectTask *starter;
    ShownEffectTask *flame;
    int notUsed[2];
    int flameIndex;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        for (flameIndex = 0; flameIndex < 4; flameIndex++) {
            if (starter->frame == hadesFlameStarts[flameIndex]) {
                flame = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunHadesFlame)];
                flame->valueC = rand() % 2;
                flame->stepC = flame->valueC ^ 1;
                flame->valueD = rand() % 8;
                flame->stepD = rand() % 4 * 0x400;
                flame->valueE = flameIndex;
            }
        }
        if (starter->frame >= hadesLastFlameStart) {
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Draws one of the flames that stand around the scene.
 * HOW: It stands 2600 units from the middle, 200 up, and is drawn a little nearer to the
 *      camera. A picture of 8 frames is drawn twice, half a round apart, each mirrored by
 *      chance whenever its round starts again. A glow behind it gets brighter and darker with a
 *      sine wave. The flame comes and goes in 8 frames. The test for the end of the scene comes
 *      before the pause.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B7B17 ff7 RunHadesFlame */
void RunHadesFlame(void)
{
    int theSpriteMatrix[4];
    int turnedX[1];
    int turnedYZ[2];
    int curUnused;
    ShownEffectTask *flame;
    s16 offsetHere[2];
    s16 offsetZ;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unusedValue;
    int glowHeld;
    int amount;
    int thisUnused;
    s16 turnAnglesKept[2];
    s16 turnZ;
    int viewMatrixRoom[4];
    int viewShiftRoom[2];
    int curShiftZ[2];
    int theFlameIndex;
    int scale_x;
    int scaleYUsed;
    int scaleZLocal;
    int unused;
    u8 light;
    ModelDrawRequest *request;

    flame = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theFlameIndex = flame->valueE;
    turnAnglesKept[0] = 0;
    turnAnglesKept[1] = hadesFlameAngles[theFlameIndex].angle;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)turnAnglesKept, (PsxTurnMatrix *)theSpriteMatrix);
    offsetHere[0] = 0;
    offsetHere[1] = 0xff38;
    offsetZ = 0xf5d8;
    PsxApplyMatrix((PsxMatrix *)theSpriteMatrix, (EffectScratchVector *)offsetHere, (PsxVectorResult *)((char *)turnedX + 2));
    PsxCompMatrix((PsxMatrix *)hadesSceneView, hadesGroundMatrix, (PsxMatrixNode *)viewMatrixRoom);
    PsxCompMatrix((PsxMatrix *)viewMatrixRoom, (char *)theSpriteMatrix, (PsxMatrixNode *)theSpriteMatrix);
    hadesFlameFrame = (flame->frame + flame->valueD) % 8;
    if (flame->frame < 8) {
        light = flame->frame * 10;
    } else if (flame->frame >= hadesFlameTimes[theFlameIndex] - 8) {
        light = 80 - (flame->frame - (hadesFlameTimes[theFlameIndex] - 8)) * 10;
    } else {
        light = 80;
    }
    hadesFlameBlue = light;
    hadesFlameGreen = hadesFlameBlue;
    hadesFlameRed = hadesFlameGreen;
    amount = 0x1c20;
    scaleZLocal = amount;
    scaleYUsed = scaleZLocal;
    scale_x = scaleYUsed;
    turnAnglesKept[0] = 0;
    turnAnglesKept[1] = flame->valueC * 0x800;
    turnZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAnglesKept, (PsxMatrix *)theSpriteMatrix);
    PsxScaleMatrix((PsxMatrix *)theSpriteMatrix, (ScaleWork *)&scale_x);
    PsxSetRotMatrix((PsxTurnMatrix *)theSpriteMatrix);
    PsxVectorNormal((EffectScratchWork *)((char *)turnedX + 2), (EffectScratchWork *)&directionX);
    amount = -(amount >> 3);
    *(int *)((char *)viewShiftRoom + 2) = *(int *)((char *)turnedX + 2) + (amount * directionX >> 12);
    *(int *)((char *)viewShiftRoom + 6) = *(int *)((char *)turnedYZ + 2) + (amount * directionY >> 12);
    *(int *)((char *)curShiftZ + 2) = *(int *)((char *)turnedYZ + 6) + (amount * myDirectionZ >> 12);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    hadesFlameRequest = GetSecondOfSet(4, hadesSet);
    hadesFlameTexture = GetSpriteOfSet(4, hadesSet);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hadesFlameRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    hadesFlameFrame = (hadesFlameFrame + 4) % 8;
    turnAnglesKept[1] = flame->stepC * 0x800;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAnglesKept, (PsxMatrix *)theSpriteMatrix);
    PsxScaleMatrix((PsxMatrix *)theSpriteMatrix, (ScaleWork *)&scale_x);
    PsxSetRotMatrix((PsxTurnMatrix *)theSpriteMatrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hadesFlameRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(10, hadesSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0x1000 - light * 32;
    request->texturePage = 0;
    request->palette = 0;
    amount = PsxSin(flame->stepD);
    if (amount < 0) {
        amount = -amount;
    }
    amount += 768;
    if (amount > 0x1000) {
        amount = 0x1000;
    }
    glowHeld = 0x1000 - request->fade;
    request->fade = 0x1000 - (amount * glowHeld >> 12);
    if (request->fade < 0) {
        request->fade = 0;
    }
    if (request->fade > 0x1000) {
        request->fade = 0x1000;
    }
    amount = 0x2000;
    hadesGlowScaleZ = amount;
    hadesGlowScaleY = hadesGlowScaleZ;
    hadesGlowMatrix = hadesGlowScaleY;
    PsxSetRotMatrix((PsxTurnMatrix *)&hadesGlowMatrix);
    *(int *)((char *)viewShiftRoom + 2) = *(int *)((char *)viewShiftRoom + 2);
    *(int *)((char *)viewShiftRoom + 6) -= 50;
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, battlePacketPointer);
    if (hadesSceneEnded < 0) {
        flame->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (!hadesFlameFrame) {
            flame->stepC = rand() % 2;
        }
        if (hadesFlameFrame == 4) {
            flame->valueC = rand() % 2;
        }
        flame->stepD += hadesFlameBeats[theFlameIndex].angleStep;
        flame->frame++;
    }
}

/* WHAT IT DOES: Starts the two bands of light that run round the scene.
 * HOW: Each has its own frame in a list and an empty trail of 44 points. Ends with the frame of
 *      the second band.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B800D ff7 StartHadesLightBands */
void StartHadesLightBands(void)
{
    EffectTask *starter;
    EffectTask *band;
    int unused[2];
    int indexKept;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        for (indexKept = 0; indexKept < 2; indexKept++) {
            if (starter->frame == hadesBandStarts[indexKept]) {
                band = &effectTasks[StartEffectTask((int)RunHadesLightBand)];
                band->stepY = 0;
                band->target = indexKept;
                hadesTrails[indexKept].count = 0;
                hadesTrails[indexKept].first = 0;
                hadesTrails[indexKept].head = 0;
                hadesTrails[indexKept].capacity = 44;
            }
        }
        if (starter->frame >= hadesLastBandStart) {
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one band of light that runs round the scene.
 * HOW: The head goes round at a distance of 3000 by 80 in each frame and its places are kept in
 *      a ring of points. Between each point and the next a piece 1000 units high is drawn; the
 *      lower edge gets its full colour towards the head. From frame 40 on two points are taken
 *      from the end in each frame; the band ends with frame 60 or when 2 points are left.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B8112 ff7 RunHadesLightBand */
void RunHadesLightBand(void)
{
    EffectTask *task;
    int pieceCount;
    int *curTrail;
    int notUsed[2];
    int thisPiece;
    int thePoints;
    int following;
    HadesRibbonWork *work;
    int slot;
    int thisBandIndex;

    task = &effectTasks[currentEffectTask];
    thisBandIndex = task->target;
    work = (HadesRibbonWork *)GetScratchpad(0);
    curTrail = (int *)(thisBandIndex * 276 + (int)&hadesTrails[0].head);
    thePoints = thisBandIndex * 512 + (int)hadesTrailPoints;
    work->turnX = 0;
    work->turnY = hadesBandAngles[thisBandIndex] + task->stepY;
    work->turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)((int)work + 200), (PsxTurnMatrix *)((int)work + 208));
    if (!battlePaused) {
        work->sideAX = 0;
        work->sideAY = 0;
        work->sideAZ = 0xf448;
        PsxApplyMatrixSV((PsxMatrix *)((int)work + 208), (EffectScratchVector *)((int)work + 40), (PointWork *)(thePoints + *curTrail * 8));
        AddHadesTrailPoint(curTrail, thePoints + *curTrail * 8);
    }
    if (!task->frame) {
        task->frame++;
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)hadesSceneView);
        PsxSetTransMatrix((PsxMatrixNode *)hadesSceneView);
        UpdateGteMatrices();
        work->headColourA = hadesBandHeadColour;
        work->colourA = hadesBandTailColour;
        work->tailColourA = hadesBandTailColour;
        work->headColourB = hadesBandUpperHeadColour;
        work->colourB = hadesBandUpperTailColour;
        work->tailColourB = hadesBandUpperTailColour;
        slot = curTrail[1];
        pieceCount = curTrail[2] - 1;
        *(Block8 *)((char *)work + 72) = *(Block8 *)curTrail[slot + 5];
        work->cornerBX = work->cornerAX;
        work->cornerBY = work->cornerAY - 1000;
        work->cornerBZ = work->cornerAZ;
        ProjectHadesRibbonEdge(work, (ScratchCorners *)((int)work + 72), (TracedPoint *)((int)work + 80), (TracedPoint *)((int)work + 72));
        for (thisPiece = 1; thisPiece <= pieceCount; slot++, thisPiece++) {
            if (slot >= curTrail[3]) {
                slot = 0;
            }
            following = slot + 1;
            if (following >= curTrail[3]) {
                following = 0;
            }
            work->oldScreenA = work->screenA;
            work->oldScreenB = work->screenB;
            work->oldCornerDepthA = work->cornerDepthA;
            work->oldCornerDepthB = work->cornerDepthB;
            work->oldInverseWA = work->inverseWA;
            work->oldInverseWB = work->inverseWB;
            work->oldDepth = work->depth;
            work->oldColourA = work->colourA;
            work->oldColourB = work->colourB;
            *(Block8 *)((char *)work + 72) = *(Block8 *)curTrail[following + 5];
            work->cornerBX = work->cornerAX;
            work->cornerBY = work->cornerAY - 1000;
            work->cornerBZ = work->cornerAZ;
            ProjectHadesRibbonEdge(work, (ScratchCorners *)((int)work + 72), (TracedPoint *)((int)work + 80), (TracedPoint *)((int)work + 72));
            DrawHadesBandPiece(work, thisPiece, pieceCount);
        }
        if (task->frame >= 60) {
            task->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            if (task->frame >= 40) {
                for (slot = 0; slot < 2; slot++) {
                    curTrail[1]++;
                    if (curTrail[1] >= curTrail[3]) {
                        curTrail[1] = 0;
                    }
                    curTrail[2]--;
                    if (curTrail[2] <= 2) {
                        task->state = 0xffff;
                        break;
                    }
                }
            }
            task->stepY += 80;
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Draws one piece of a band of light as a shaded quad.
 * HOW: Works out the colours of the new lower and upper corner from the number of the piece;
 *      the colours of the piece before are used for the other two corners. Nothing is drawn
 *      when the average depth is not above 0.
 * Entry: the work memory of the band, the number of the piece and how many there are.
 * Exit: the next packet is set. */
/* @implements 0x004B8551 ff7 DrawHadesBandPiece */
void DrawHadesBandPiece(HadesRibbonWork *ribbon, int piece, int pieceCount)
{
    int depthHere;
    int ownUnused;
    int blend;
    HadesBandColour *farColour;
    PsxShadedQuad *ownQuad;
    int lowerBefore;
    int upperBefore;
    int lowerColour;
    int newUpper;

    blend = 0x1000 / pieceCount * piece;
    farColour = (HadesBandColour *)((int)ribbon + 168);
    PsxSetFarColour(farColour->red, farColour->green, farColour->blue);
    PsxDpqColour((ColourBytes *)((int)ribbon + 172), blend, (ColourBytes *)((int)ribbon + 176));
    lowerColour = ribbon->colourA;
    lowerBefore = ribbon->oldColourA;
    farColour = (HadesBandColour *)((int)ribbon + 184);
    PsxSetFarColour(farColour->red, farColour->green, farColour->blue);
    PsxDpqColour((ColourBytes *)((int)ribbon + 188), blend, (ColourBytes *)((int)ribbon + 192));
    newUpper = ribbon->colourB;
    upperBefore = ribbon->oldColourB;
    ownQuad = GetPrimitiveBuffer();
    depthHere = ribbon->depth + ribbon->oldDepth >> 1 >> 2;
    if (depthHere > 0) {
        ownQuad->point0 = ribbon->screenA;
        ownQuad->point1 = ribbon->screenB;
        ownQuad->point2 = ribbon->oldScreenA;
        ownQuad->point3 = ribbon->oldScreenB;
        ownQuad->colour0 = lowerColour;
        ownQuad->colour1 = newUpper;
        ownQuad->colour2 = lowerBefore;
        ownQuad->colour3 = upperBefore;
        ownQuad->tag = ownQuad->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)ownQuad + 7) = 58;
        SetPrimitiveCornerDepths(ribbon->cornerDepthA, ribbon->inverseWA, ribbon->cornerDepthB, ribbon->inverseWB, ribbon->oldCornerDepthA, ribbon->oldInverseWA, ribbon->oldCornerDepthB, ribbon->oldInverseWB);
        DrawPsxPrimitive((PsxPacket *)ownQuad);
    }
    battlePacketPointer = (PsxTexturedPacket *)ownQuad;
}

/* WHAT IT DOES: Projects the edge between two pieces of a band or shaft of light.
 * HOW: Projects three points at once, because the routine takes a triangle; the third is the
 *      first again. The places on the screen, the depths and the inverse of the fourth number
 *      are kept in the work memory.
 * Entry: the work memory and the three points.
 * Exit: the screen places and depths of the edge are set. */
/* @implements 0x004B873D ff7 ProjectHadesRibbonEdge */
void ProjectHadesRibbonEdge(HadesRibbonWork *ribbon, ScratchCorners *pointA, TracedPoint *pointB, TracedPoint *pointC)
{
    int ownFlags;
    int shade;
    ScreenPoint *screenCorner;

    ribbon->depth = PsxRotAverage3ToScreenAgain(pointA, pointB, pointC, (int *)((int)ribbon + 104), (int *)((int)ribbon + 108), (int *)((int)ribbon + 112), (int)&shade, &ownFlags);
    screenCorner = GetScreenCorner(0);
    ribbon->cornerDepthA = screenCorner->screenZ;
    ribbon->inverseWA = screenCorner->inverseW;
    screenCorner = GetScreenCorner(1);
    ribbon->cornerDepthB = screenCorner->screenZ;
    ribbon->inverseWB = screenCorner->inverseW;
    screenCorner = GetScreenCorner(2);
    ribbon->cornerDepthC = screenCorner->screenZ;
    ribbon->inverseWC = screenCorner->inverseW;
}

/* WHAT IT DOES: Puts a new point at the head of a trail.
 * HOW: The trail is a ring of pointers. When it is full, the oldest point is dropped.
 * Entry: the trail and the address of the point.
 * Exit: the counters of the trail are changed. */
/* @implements 0x004B87FF ff7 AddHadesTrailPoint */
void AddHadesTrailPoint(int *trail, int point)
{
    int capacity;
    int count;
    int first;
    int head;

    trail[4] = *trail;
    head = trail[4];
    first = trail[1];
    count = trail[2];
    capacity = trail[3];
    trail[head + 5] = point;
    head++;
    count++;
    if (head >= capacity) {
        head = 0;
    }
    if (count >= capacity) {
        count = capacity;
    }
    if (head == first) {
        first++;
        count--;
        if (first >= capacity) {
            first = 0;
        }
    }
    *trail = head;
    trail[1] = first;
    trail[2] = count;
    trail[3] = capacity;
}

/* WHAT IT DOES: Starts the ground that opens in the middle of the scene, with its dust.
 * HOW: Waits until frame 6, sets the values of both tasks and empties the first 300 particles.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B88C0 ff7 StartHadesGround */
void StartHadesGround(void)
{
    EffectTask *starter;
    MovingEffectTask *part;
    int unused[2];
    int indexKept;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        if (starter->frame == 6) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunHadesGround)];
            part->stepX = 0;
            part->valueB = 250;
            part->stepY = 0;
            part->stepZ = 76;
            part->valueD = 0;
            part->valueC = 0;
            part->stepC = 120;
            part->stepD = 157;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunHadesGroundDust)];
            part->z = 0;
            part->x = 0;
            part->y = 0xff92;
            part->stepY = 190;
            part->valueB = 0xfff8;
            part->valueD = 4;
            part->target = 0;
            for (indexKept = 0; indexKept < 300; indexKept++) {
                *(s16 *)((char *)hadesParticles + indexKept * 24) = 0;
            }
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Moves and draws the dust round the edge of the ground that opens.
 * HOW: Up to 300 puffs of 16 frames, which run outwards, lose an eighth of their speed a frame
 *      and grow. For 54 frames 5 to 25 new ones a frame start round the edge of the ground,
 *      which gets wider. The task ends after 72 frames.
 * Entry: none; reads the running effect task; its value E is the number of the block of
 *        particles.
 * Exit: nothing. */
/* @implements 0x004B8A05 ff7 RunHadesGroundDust */
void RunHadesGroundDust(void)
{
    int viewMatrix[8];
    ShownEffectTask *task;
    int oneDistance;
    int curAngle;
    int baseSize;
    int slot;
    int unused;
    HadesGroundDust *curPuffs;
    int puff;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    curPuffs = (HadesGroundDust *)((int)hadesParticles + task->valueE * 0x1c20);
    hadesGroundDustRequest = GetSecondOfSet(6, hadesSet);
    hadesGroundDustTexture = GetSpriteOfSet(6, hadesSet);
    for (puff = 0; puff < 300; puff++) {
        if (curPuffs[puff].active) {
            hadesGroundDustFrame = curPuffs[puff].frame | 0x8000;
            hadesGroundDustPalette = 64;
            hadesGroundDustScaleZ = curPuffs[puff].size;
            hadesGroundDustScaleY = hadesGroundDustScaleZ;
            hadesGroundDustMatrix = hadesGroundDustScaleY;
            hadesGroundDustX = curPuffs[puff].x;
            hadesGroundDustY = curPuffs[puff].y;
            hadesGroundDustZ = curPuffs[puff].z;
            PsxCompMatrix((PsxMatrix *)hadesSceneView, (char *)&hadesGroundDustMatrix, (PsxMatrixNode *)viewMatrix);
            PsxSetRotMatrix((PsxTurnMatrix *)&hadesGroundDustMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
            battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hadesGroundDustRequest, battleOrderingTable + 112, 12, battlePacketPointer);
            if (!battlePaused) {
                curPuffs[puff].x += curPuffs[puff].stepX;
                curPuffs[puff].z += curPuffs[puff].stepZ;
                curPuffs[puff].stepX -= curPuffs[puff].stepX >> 3;
                curPuffs[puff].stepZ -= curPuffs[puff].stepZ >> 3;
                curPuffs[puff].size += 16;
                if (curPuffs[puff].frame >= 15) {
                    curPuffs[puff].active = 0;
                }
                curPuffs[puff].frame++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 72) {
            task->state = 0xffff;
        }
        if (task->frame < 54) {
            baseSize = 0x1900;
            if (task->valueD > 24) {
                task->valueD = 24;
            }
            task->valueD++;
            for (puff = 0; puff < task->valueD; puff++) {
                for (slot = 0; slot < 300 && curPuffs[slot].active; slot++) {
                }
                if (slot >= 300) {
                    break;
                }
                curPuffs[slot].active = 1;
                curPuffs[slot].frame = 0;
                curAngle = rand() % 0x1000;
                oneDistance = hadesGroundEdge + rand() % 240;
                curPuffs[slot].x = task->x + (PsxCos(curAngle) * oneDistance >> 12);
                curPuffs[slot].y = task->y - rand() % 40;
                curPuffs[slot].z = task->z - (PsxSin(curAngle) * oneDistance >> 12);
                oneDistance = task->stepY + rand() % 95 + 190;
                curPuffs[slot].stepX = PsxCos(curAngle) * oneDistance >> 12;
                curPuffs[slot].stepZ = -(PsxSin(curAngle) * oneDistance >> 12);
                curAngle = rand() % 0xd00 + 0x600;
                curPuffs[slot].size = baseSize * curAngle >> 12;
            }
            task->stepY += task->valueB;
            if (task->stepY < 0) {
                task->stepY = 0;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws the ground that opens and rises in the middle of the scene.
 * HOW: The model is a round piece whose triangles are cut to a radius. The radius grows for 14
 *      frames and stays at 1550. Then the ground turns more and more slowly for 32 frames,
 *      rises to its height and shakes the camera, and stands still. It ends when the scene
 *      ends. The place of its edge is kept for the dust.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B8EF9 ff7 RunHadesGround */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void RunHadesGround(void)
{
    int drawMatrixNow[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    MovingEffectTask *ground;
    ModelDrawWork *drawing;
    s16 myTurnAngles[2];
    s16 turnZ;
    int time;
    int curScaleX;
    int myScaleY;
    int scaleZ;
    int unusedKept;

    ground = (MovingEffectTask *)&effectTasks[currentEffectTask];
    myTurnAngles[0] = 0;
    myTurnAngles[1] = ground->stepY + 100;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)myTurnAngles, (PsxTurnMatrix *)hadesGroundMatrix);
    memcpy(drawMatrixNow, (const void *)hadesGroundMatrix, 30);
    *(int *)((char *)shiftZBuffer + 2) = 0;
    *(int *)((char *)shiftXY + 6) = *(int *)((char *)shiftZBuffer + 2);
    *(int *)((char *)shiftXY + 2) = *(int *)((char *)shiftXY + 6);
    scaleZ = 0x2000;
    curScaleX = scaleZ;
    myScaleY = ground->valueD;
    PsxScaleMatrix((PsxMatrix *)drawMatrixNow, (ScaleWork *)&curScaleX);
    PsxCompMatrix((PsxMatrix *)hadesSceneView, hadesGroundMatrix, (PsxMatrixNode *)hadesGroundView);
    PsxCompMatrix((PsxMatrix *)hadesSceneView, (char *)drawMatrixNow, (PsxMatrixNode *)drawMatrixNow);
    PsxSetRotMatrix((PsxTurnMatrix *)drawMatrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)drawMatrixNow);
    UpdateGteMatrices();
    drawing = (ModelDrawWork *)GetScratchpad(0);
    drawing->model = (int *)hadesGroundModel;
    drawing->orderingTable = battleOrderingTable + 112;
    drawing->depthShift = 12;
    drawing->packet = (int)GetPrimitiveBuffer();
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(0, hadesSet));
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(1, hadesSet));
    battlePacketPointer = DrawHadesGround(drawing, ground->valueC);
    if (battlePaused) {
        return;
    }
    time = ground->frame;
    if (time < 2) {
        ground->stepX += ground->valueB;
        hadesGroundEdge = ground->stepX / 3 * 2 + (-100);
    } else {
        time -= 2;
        if (time < 12) {
            ground->valueC += ground->stepC;
            ground->stepX += ground->valueB;
            hadesGroundEdge = ground->stepX / 3 * 2 + (-100);
        } else {
            time -= 12;
            if (time < 8) {
                ground->valueC = 0x60e;
                cameraShakeY = (ground->frame & 1) * 35;
                hadesGroundEdge = ground->stepX / 3 * 2 + (-100);
            } else {
                time -= 8;
                if (time < 32) {
                    ground->stepY += ground->stepZ;
                    ground->stepZ -= ground->stepZ >> 3;
                    hadesGroundY = -(time * 12);
                    ground->valueD += ground->stepD;
                    cameraShakeY = (ground->frame & 1) * 70;
                } else {
                    time -= 32;
                    if (time < 34) {
                        cameraShakeY = (ground->frame & 1) * 70;
                    } else {
                        time -= 34;
                        if (time < 99) {
                            cameraShakeY = 0;
                        } else if (hadesSceneEnded < 0) {
                            ground->state = 0xffff;
                        }
                    }
                }
            }
        }
    }
    ground->frame++;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws the model of the ground, cut to a radius.
 * HOW: The corners stand behind the size word of the model, then the triangles and the quads.
 * Entry: the drawing state and the radius.
 * Exit: the place for the next packet. */
/* @implements 0x004B9234 ff7 DrawHadesGround */
PsxTexturedPacket *DrawHadesGround(ModelDrawWork *drawing, int radius)
{
    int corners;
    int *faces;

    corners = (int)drawing->model + 4;
    faces = (int *)(corners + *drawing->model);
    drawing->textureBits = (u32)(*faces & ~0xffff) >> 16;
    faces = DrawHadesGroundTriangles((HadesGroundTriangleWork *)drawing, corners, faces, radius);
    faces = DrawHadesGroundQuads((HadesGroundQuadWork *)drawing, corners, faces, radius);
    return (PsxTexturedPacket *)drawing->packet;
}

/* WHAT IT DOES: Draws a list of textured triangles that shrink towards one corner.
 * HOW: Copies the corners of each triangle and gives the length of two sides. When the first
 *      side is longer than the limit, both sides and their texture coordinates are cut down to
 *      it. Triangles that are clipped or face away are left out.
 * Entry: the drawing state, the vertices, the list, the length the sides are cut to.
 * Exit: the end of the list; the packet pointer in the state is advanced. */
/* @implements 0x004B92A5 ff7 DrawHadesGroundTriangles */
int *DrawHadesGroundTriangles(HadesGroundTriangleWork *drawing, int corners, int *list, int limit)
{
    int count;
    int spare;
    int secondLength;
    int ownFirstLength;
    int thisIndex;
    PsxQuadShorts *myPacket;
    HadesGroundTriangle *face;
    int theShift;
    int value;

    count = *list & 0xffff;
    theShift = 14 - drawing->depthShift;
    face = (HadesGroundTriangle *)((int)list + 4);
    myPacket = drawing->packet;
    for (thisIndex = 0; thisIndex < count; thisIndex++, face++) {
        *(Block8 *)((char *)drawing + 40) = *(Block8 *)((char *)corners + face->corner0);
        *(Block8 *)((char *)drawing + 48) = *(Block8 *)((char *)corners + face->corner1);
        *(Block8 *)((char *)drawing + 56) = *(Block8 *)((char *)corners + face->corner2);
        drawing->uv0 = face->uv0;
        drawing->uv1 = face->uv1;
        *(s16 *)((char *)drawing + 304) = face->uv2;
        drawing->firstSideX = drawing->corner0X - drawing->corner2X;
        drawing->firstSideY = 0;
        drawing->firstSideZ = drawing->corner0Z - drawing->corner2Z;
        ownFirstLength = PsxSquareRoot0(PsxVectorNormal((EffectScratchWork *)((int)drawing + 268), (EffectScratchWork *)((int)drawing + 268)));
        drawing->secondSideX = drawing->corner1X - drawing->corner2X;
        drawing->secondSideY = 0;
        drawing->secondSideZ = drawing->corner1Z - drawing->corner2Z;
        secondLength = PsxSquareRoot0(PsxVectorNormal((EffectScratchWork *)((int)drawing + 284), (EffectScratchWork *)((int)drawing + 284)));
        if (ownFirstLength > limit) {
            drawing->corner0X = drawing->corner2X + (limit * drawing->firstSideX >> 12);
            drawing->corner0Z = drawing->corner2Z + (limit * drawing->firstSideZ >> 12);
            drawing->corner1X = drawing->corner2X + (limit * drawing->secondSideX >> 12);
            drawing->corner1Z = drawing->corner2Z + (limit * drawing->secondSideZ >> 12);
            value = limit * (*(u8 *)((char *)drawing + 300) - drawing->u2) / ownFirstLength;
            *(u8 *)((char *)drawing + 300) = drawing->u2 + value;
            value = limit * (*(u8 *)((char *)drawing + 301) - drawing->v2) / ownFirstLength;
            *(u8 *)((char *)drawing + 301) = drawing->v2 + value;
            value = limit * (*(u8 *)((char *)drawing + 302) - drawing->u2) / secondLength;
            *(u8 *)((char *)drawing + 302) = drawing->u2 + value;
            value = limit * (*(u8 *)((char *)drawing + 303) - drawing->v2) / secondLength;
            *(u8 *)((char *)drawing + 303) = drawing->v2 + value;
        }
        GteLoadVertices((ScratchCorners *)((int)drawing + 40), (TracedPoint *)((int)drawing + 48), (TracedPoint *)((int)drawing + 56));
        GteTransformTriangle();
        value = face->brightness & 0xff;
        myPacket->colour = value << 16 | value * 256 | value;
        myPacket->texturePage = drawing->texturePage;
        myPacket->palette = face->palette;
        myPacket->uv0 = drawing->uv0;
        myPacket->uv1 = drawing->uv1;
        myPacket->uv2 = *(s16 *)((char *)drawing + 304);
        myPacket->tag = myPacket->tag & 0xffffff | 0x7000000;
        *(u8 *)((char *)myPacket + 7) = 36;
        GteStoreFlag((int *)((int)drawing + 36));
        if (drawing->projectionFlags & 0x60000) {
            continue;
        }
        GteStoreFacing((int *)((int)drawing + 20));
        if (drawing->facing > 0) {
            GteStoreAverageDepth((int *)((int)drawing + 28));
            DrawPsxPrimitive((PsxPacket *)myPacket);
        }
    }
    drawing->packet = myPacket;
    return (int *)face;
}

/* WHAT IT DOES: Draws the textured quads of the ground.
 * HOW: Copies the four corners of each quad, projects them and adds a packet with the
 *      brightness of the face. Quads that are clipped or face away are left out. The limit is
 *      not used.
 * Entry: the drawing state, the corners, the list and a limit.
 * Exit: the end of the list; the packet pointer in the state is advanced. */
/* @implements 0x004B96F0 ff7 DrawHadesGroundQuads */
int *DrawHadesGroundQuads(HadesGroundQuadWork *drawing, int corners, int *list, int limit)
{
    int myQuadCount;
    int ownUnused[2];
    int index;
    PsxQuadShorts *quadPacket;
    HadesGroundQuad *quadData;
    int shift;
    int theBrightness;

    myQuadCount = *list;
    shift = 14 - drawing->depthShift;
    quadData = (HadesGroundQuad *)((int)list + 4);
    quadPacket = drawing->packet;
    for (index = 0; index < myQuadCount; index++, quadData++) {
        *(Block8 *)((char *)drawing + 40) = *(Block8 *)((char *)corners + quadData->corner0);
        *(Block8 *)((char *)drawing + 48) = *(Block8 *)((char *)corners + quadData->corner1);
        *(Block8 *)((char *)drawing + 56) = *(Block8 *)((char *)corners + quadData->corner2);
        *(Block8 *)((char *)drawing + 64) = *(Block8 *)((char *)corners + quadData->corner3);
        GteLoadVertices((ScratchCorners *)((int)drawing + 40), (TracedPoint *)((int)drawing + 48), (TracedPoint *)((int)drawing + 56));
        GteTransformTriangle();
        theBrightness = quadData->brightness & 0xff;
        quadPacket->colour = theBrightness << 16 | theBrightness * 256 | theBrightness;
        quadPacket->texturePage = drawing->texturePage;
        quadPacket->palette = quadData->palette;
        quadPacket->uv0 = quadData->uv0;
        quadPacket->uv1 = quadData->uv1;
        quadPacket->uv2 = quadData->uv2;
        quadPacket->uv3 = quadData->uv3;
        quadPacket->tag = quadPacket->tag & 0xffffff | 0x9000000;
        *(u8 *)((char *)quadPacket + 7) = 44;
        GteStoreFlag((int *)((int)drawing + 36));
        if (drawing->projectionFlags & 0x60000) {
            continue;
        }
        GteStoreFacing((int *)((int)drawing + 20));
        if (drawing->facing > 0) {
            GteLoadVertex3((ScratchCorners *)((int)drawing + 64));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)drawing + 28));
            DrawPsxPrimitive((PsxPacket *)quadPacket);
        }
    }
    drawing->packet = quadPacket;
    return (int *)quadData;
}

/* WHAT IT DOES: Starts the four pillars that rise around the middle, each with its dust.
 * HOW: Each has its frame, place, depth and time in lists. The way it rises in a frame is a
 *      seventh of the way left. Its block of 300 particles is emptied. Ends with the frame of
 *      the last pillar.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B98EF ff7 StartHadesPillars */
void StartHadesPillars(void)
{
    ShownEffectTask *dust;
    EffectTask *starter;
    ShownEffectTask *myPillar;
    int notUsed;
    int particle;
    int pillarIndex;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        for (pillarIndex = 0; pillarIndex < 4; pillarIndex++) {
            if (starter->frame == hadesPillarStarts[pillarIndex]) {
                myPillar = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunHadesPillar)];
                myPillar->x = hadesPillarX[pillarIndex].x;
                myPillar->y = hadesPillarDepths[pillarIndex].y;
                myPillar->z = hadesPillarZ[pillarIndex].z;
                myPillar->stepY = -(myPillar->y / 7);
                myPillar->valueD = 0xf50b;
                myPillar->stepD = -(myPillar->valueD / 7);
                myPillar->valueE = pillarIndex;
                myPillar->valueF = hadesPillarRiseTimes[pillarIndex].frames;
                dust = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunHadesPillarDust)];
                *(Block8 *)((char *)dust + 4) = *(Block8 *)((char *)myPillar + 4);
                dust->y = 0xffba;
                dust->stepY = 110;
                dust->valueB = 0xfff8;
                dust->valueD = 2;
                dust->valueE = pillarIndex + 1;
                for (particle = 0; particle < 300; particle++) {
                    *(s16 *)((char *)hadesParticles + (pillarIndex + 1) * 7200 + particle * 24) = 0;
                }
            }
        }
        if (starter->frame >= hadesLastPillarStart) {
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Moves and draws the dust round the foot of a pillar that rises.
 * HOW: Up to 300 puffs of 16 frames, which run outwards, lose an eighth of their speed a frame
 *      and shrink. For 20 frames 3 to 6 new ones a frame start 180 to 270 units from the
 *      pillar. The task ends after 36 frames.
 * Entry: none; reads the running effect task; its value E is the number of the block of
 *        particles.
 * Exit: nothing. */
/* @implements 0x004B9ABF ff7 RunHadesPillarDust */
void RunHadesPillarDust(void)
{
    int viewMatrix[8];
    ShownEffectTask *task;
    int oneDistance;
    int curAngle;
    int baseSize;
    int slot;
    int unused;
    HadesPillarDust *curPuffs;
    int puff;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    curPuffs = (HadesPillarDust *)((int)hadesParticles + task->valueE * 0x1c20);
    hadesPillarDustRequest = GetSecondOfSet(6, hadesSet);
    hadesPillarDustTexture = GetSpriteOfSet(6, hadesSet);
    for (puff = 0; puff < 300; puff++) {
        if (curPuffs[puff].active) {
            hadesPillarDustFrame = curPuffs[puff].frame | 0x8000;
            hadesPillarDustPalette = 64;
            hadesPillarDustScaleZ = curPuffs[puff].size;
            hadesPillarDustScaleY = hadesPillarDustScaleZ;
            hadesPillarDustMatrix = hadesPillarDustScaleY;
            hadesPillarDustX = curPuffs[puff].x;
            hadesPillarDustY = curPuffs[puff].y;
            hadesPillarDustZ = curPuffs[puff].z;
            PsxCompMatrix((PsxMatrix *)hadesSceneView, (char *)&hadesPillarDustMatrix, (PsxMatrixNode *)viewMatrix);
            PsxSetRotMatrix((PsxTurnMatrix *)&hadesPillarDustMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
            battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hadesPillarDustRequest, battleOrderingTable + 112, 12, battlePacketPointer);
            if (!battlePaused) {
                curPuffs[puff].x += curPuffs[puff].stepX;
                curPuffs[puff].z += curPuffs[puff].stepZ;
                curPuffs[puff].stepX -= curPuffs[puff].stepX >> 3;
                curPuffs[puff].stepZ -= curPuffs[puff].stepZ >> 3;
                curPuffs[puff].size -= 8;
                if (curPuffs[puff].frame >= 15) {
                    curPuffs[puff].active = 0;
                }
                curPuffs[puff].frame++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 36) {
            task->state = 0xffff;
        }
        if (task->frame < 20) {
            baseSize = 0x1900;
            if (task->valueD > 5) {
                task->valueD = 5;
            }
            task->valueD++;
            for (puff = 0; puff < task->valueD; puff++) {
                for (slot = 0; slot < 300 && curPuffs[slot].active; slot++) {
                }
                if (slot >= 300) {
                    break;
                }
                curPuffs[slot].active = 1;
                curPuffs[slot].frame = 0;
                curAngle = rand() % 0x1000;
                oneDistance = rand() % 90 + 180;
                curPuffs[slot].x = task->x + (PsxCos(curAngle) * oneDistance >> 12);
                curPuffs[slot].y = task->y - rand() % 30;
                curPuffs[slot].z = task->z - (PsxSin(curAngle) * oneDistance >> 12);
                oneDistance = task->stepY + rand() % 55 + 110;
                curPuffs[slot].stepX = PsxCos(curAngle) * oneDistance >> 12;
                curPuffs[slot].stepZ = -(PsxSin(curAngle) * oneDistance >> 12);
                curAngle = rand() % 0xb80 + 0x580;
                curPuffs[slot].size = baseSize * curAngle >> 12;
            }
            task->stepY += task->valueB;
            if (task->stepY < 0) {
                task->stepY = 0;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one pillar that rises out of the ground.
 * HOW: Its size comes from lists, 320 wide and 2805 high being the size of the model. What is
 *      still under the ground is cut off by a limit that goes down the model as the pillar
 *      rises. Both go fast first and then more slowly. It ends when the scene ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004B9FAF ff7 RunHadesPillar */
void RunHadesPillar(void)
{
    int drawMatrixNow[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    ShownEffectTask *task;
    ModelDrawWork *drawing;
    s16 myTurnAngles[2];
    s16 turnZ;
    int pillarIndexValue;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    pillarIndexValue = task->valueE;
    myTurnAngles[0] = 0;
    myTurnAngles[1] = hadesPillarTurns[pillarIndexValue].angle;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)myTurnAngles, (PsxTurnMatrix *)drawMatrixNow);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    scaleZ = (hadesPillarWidths[pillarIndexValue] << 12) / 320;
    scaleX = scaleZ;
    curScaleY = (hadesPillarHeights[pillarIndexValue] << 12) / 0xaf5;
    PsxScaleMatrix((PsxMatrix *)drawMatrixNow, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)hadesSceneView, (char *)drawMatrixNow, (PsxMatrixNode *)drawMatrixNow);
    PsxSetRotMatrix((PsxTurnMatrix *)drawMatrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)drawMatrixNow);
    UpdateGteMatrices();
    drawing = (ModelDrawWork *)GetScratchpad(0);
    drawing->model = (int *)hadesPillarModel;
    drawing->orderingTable = battleOrderingTable + 112;
    drawing->depthShift = 12;
    drawing->packet = (int)GetPrimitiveBuffer();
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(2, hadesSet));
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(3, hadesSet));
    battlePacketPointer = DrawHadesPillar(drawing, task->valueD);
    if (hadesSceneEnded < 0) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < task->valueF) {
            task->y += task->stepY;
            task->stepY -= task->stepY >> 3;
            if (task->y < 0) {
                task->y = 0;
            }
            task->valueD += task->stepD;
            task->stepD -= task->stepD >> 3;
            if (task->valueD > 0) {
                task->valueD = 0;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the model of a pillar without the part that is still under the ground.
 * HOW: The corners stand behind the size word of the model, then the triangles and the quads.
 * Entry: the drawing state and the height below which nothing is drawn.
 * Exit: the place for the next packet. */
/* @implements 0x004BA1F5 ff7 DrawHadesPillar */
PsxTexturedPacket *DrawHadesPillar(ModelDrawWork *drawing, int limit)
{
    int corners;
    int *faces;

    corners = (int)drawing->model + 4;
    faces = (int *)(corners + *drawing->model);
    drawing->textureBits = (u32)(*faces & ~0xffff) >> 16;
    faces = DrawHadesPillarTriangles((HadesPillarTriangleWork *)drawing, corners, faces, limit);
    faces = DrawHadesPillarQuads((HadesPillarQuadWork *)drawing, corners, faces, limit);
    return (PsxTexturedPacket *)drawing->packet;
}

/* WHAT IT DOES: Draws the textured triangles of a pillar that are above the ground.
 * HOW: A triangle is left out as a whole when its first corner is at the limit or below it, and
 *      also when it is clipped or faces away.
 * Entry: the drawing state, the corners, the list and the limit.
 * Exit: the end of the list; the packet pointer in the state is advanced. */
/* @implements 0x004BA266 ff7 DrawHadesPillarTriangles */
int *DrawHadesPillarTriangles(HadesPillarTriangleWork *drawing, int corners, int *list, int limit)
{
    int ownTriangleCount;
    int ownUnused[2];
    int index;
    PsxQuadShorts *trianglePacket;
    HadesPillarTriangle *triangleData;
    int shift;
    int theBrightness;

    ownTriangleCount = *list & 0xffff;
    shift = 14 - drawing->depthShift;
    triangleData = (HadesPillarTriangle *)((int)list + 4);
    trianglePacket = drawing->packet;
    for (index = 0; index < ownTriangleCount; index++, triangleData++) {
        *(Block8 *)((char *)drawing + 40) = *(Block8 *)((char *)corners + triangleData->corner0);
        if (drawing->corner0Y >= limit) {
            continue;
        }
        *(Block8 *)((char *)drawing + 48) = *(Block8 *)((char *)corners + triangleData->corner1);
        *(Block8 *)((char *)drawing + 56) = *(Block8 *)((char *)corners + triangleData->corner2);
        GteLoadVertices((ScratchCorners *)((int)drawing + 40), (TracedPoint *)((int)drawing + 48), (TracedPoint *)((int)drawing + 56));
        GteTransformTriangle();
        theBrightness = triangleData->brightness & 0xff;
        trianglePacket->colour = theBrightness << 16 | theBrightness * 256 | theBrightness;
        trianglePacket->texturePage = drawing->texturePage;
        trianglePacket->palette = triangleData->palette;
        trianglePacket->uv0 = triangleData->uv0;
        trianglePacket->uv1 = triangleData->uv1;
        trianglePacket->uv2 = triangleData->uv2;
        trianglePacket->tag = trianglePacket->tag & 0xffffff | 0x7000000;
        *(u8 *)((char *)trianglePacket + 7) = 36;
        GteStoreFlag((int *)((int)drawing + 36));
        if (drawing->projectionFlags & 0x60000) {
            continue;
        }
        GteStoreFacing((int *)((int)drawing + 20));
        if (drawing->facing > 0) {
            GteStoreAverageDepth((int *)((int)drawing + 28));
            DrawPsxPrimitive((PsxPacket *)trianglePacket);
        }
    }
    drawing->packet = trianglePacket;
    return (int *)triangleData;
}

/* WHAT IT DOES: Draws the textured quads of a pillar and cuts them off at the ground.
 * HOW: Corners 0 and 1 are at one height, corners 2 and 3 at the other. A quad below the limit
 *      on both sides is left out. When one side is below it, that side is moved up to the limit
 *      and the rows of its texture are changed in proportion. Quads that are clipped or face
 *      away are left out.
 * Entry: the drawing state, the corners, the list and the limit.
 * Exit: the end of the list; the packet pointer in the state is advanced. */
/* @implements 0x004BA43A ff7 DrawHadesPillarQuads */
int *DrawHadesPillarQuads(HadesPillarQuadWork *drawing, int corners, int *list, int limit)
{
    int curQuadCount;
    int belowSidesNow;
    int heightB;
    int myFirstHeight;
    int index;
    PsxQuadShorts *quadPacket;
    HadesPillarQuad *quadData;
    int shift;
    int value;

    curQuadCount = *list;
    shift = 14 - drawing->depthShift;
    quadData = (HadesPillarQuad *)((int)list + 4);
    quadPacket = drawing->packet;
    for (index = 0; index < curQuadCount; index++, quadData++) {
        *(Block8 *)((char *)drawing + 40) = *(Block8 *)((char *)corners + quadData->corner0);
        *(Block8 *)((char *)drawing + 48) = *(Block8 *)((char *)corners + quadData->corner1);
        *(Block8 *)((char *)drawing + 56) = *(Block8 *)((char *)corners + quadData->corner2);
        *(Block8 *)((char *)drawing + 64) = *(Block8 *)((char *)corners + quadData->corner3);
        belowSidesNow = 0;
        myFirstHeight = drawing->corner0Y;
        heightB = drawing->corner2Y;
        if (myFirstHeight >= limit) {
            belowSidesNow |= 1;
        }
        if (heightB >= limit) {
            belowSidesNow |= 2;
        }
        if (belowSidesNow == 3) {
            continue;
        }
        drawing->uv0 = quadData->uv0;
        drawing->uv1 = quadData->uv1;
        drawing->uv2 = quadData->uv2;
        drawing->uv3 = quadData->uv3;
        if (belowSidesNow == 1) {
            drawing->corner1Y = limit + 1;
            drawing->corner0Y = drawing->corner1Y;
            value = (limit - heightB) * (*(u8 *)((char *)drawing + 301) - *(u8 *)((char *)drawing + 305)) / (myFirstHeight - heightB);
            *(u8 *)((char *)drawing + 301) = *(u8 *)((char *)drawing + 305) + value;
            value = (limit - heightB) * (*(u8 *)((char *)drawing + 303) - *(u8 *)((char *)drawing + 307)) / (myFirstHeight - heightB);
            *(u8 *)((char *)drawing + 303) = *(u8 *)((char *)drawing + 307) + value;
        } else if (belowSidesNow == 2) {
            drawing->corner3Y = limit + 1;
            drawing->corner2Y = drawing->corner3Y;
            value = (limit - myFirstHeight) * (*(u8 *)((char *)drawing + 305) - *(u8 *)((char *)drawing + 301)) / (heightB - myFirstHeight);
            *(u8 *)((char *)drawing + 305) = *(u8 *)((char *)drawing + 301) + value;
            value = (limit - myFirstHeight) * (*(u8 *)((char *)drawing + 307) - *(u8 *)((char *)drawing + 303)) / (heightB - myFirstHeight);
            *(u8 *)((char *)drawing + 307) = *(u8 *)((char *)drawing + 303) + value;
        }
        GteLoadVertices((ScratchCorners *)((int)drawing + 40), (TracedPoint *)((int)drawing + 48), (TracedPoint *)((int)drawing + 56));
        GteTransformTriangle();
        value = quadData->brightness & 0xff;
        quadPacket->colour = value << 16 | value * 256 | value;
        quadPacket->texturePage = drawing->texturePage;
        quadPacket->palette = quadData->palette;
        quadPacket->uv0 = drawing->uv0;
        quadPacket->uv1 = drawing->uv1;
        quadPacket->uv2 = drawing->uv2;
        quadPacket->uv3 = drawing->uv3;
        quadPacket->tag = quadPacket->tag & 0xffffff | 0x9000000;
        *(u8 *)((char *)quadPacket + 7) = 44;
        GteStoreFlag((int *)((int)drawing + 36));
        if (drawing->projectionFlags & 0x60000) {
            continue;
        }
        GteStoreFacing((int *)((int)drawing + 20));
        if (drawing->facing > 0) {
            GteLoadVertex3((ScratchCorners *)((int)drawing + 64));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)drawing + 28));
            DrawPsxPrimitive((PsxPacket *)quadPacket);
        }
    }
    drawing->packet = quadPacket;
    return (int *)quadData;
}

/* WHAT IT DOES: Starts the holder that swings above the scene, with four flames on it.
 * HOW: Waits until frame 2. The side of each flame's picture, its first picture and the beat of
 *      its glow are left to chance.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BA831 ff7 StartHadesFlameHolder */
void StartHadesFlameHolder(void)
{
    EffectTask *starter;
    MovingEffectTask *part;
    int unused[2];
    int indexKept;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        if (starter->frame == 2) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunHadesFlameHolder)];
            part->stepX = 200;
            part->valueB = 64;
            for (indexKept = 0; indexKept < 4; indexKept++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunHadesHolderFlame)];
                part->valueC = rand() % 2;
                part->stepC = part->valueC ^ 1;
                part->valueD = rand() % 8;
                part->stepD = rand() % 4 * 0x400;
                part->target = indexKept;
            }
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Draws one of the four flames on the holder.
 * HOW: Its place comes from lists and is turned with the holder's matrix. Otherwise it is like
 *      the flames that stand around the scene: a picture of 8 frames drawn twice, half a round
 *      apart, mirrored by chance, with a glow that beats with a sine wave. It comes in 8 frames
 *      and ends when the scene ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BA95A ff7 RunHadesHolderFlame */
void RunHadesHolderFlame(void)
{
    int theSpriteMatrix[4];
    int turnedX[1];
    int turnedYZ[2];
    int curUnused;
    ShownEffectTask *flame;
    s16 offsetHere[2];
    s16 offsetZ;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unusedValue;
    int glowHeld;
    int amount;
    int thisUnused;
    s16 turnAnglesKept[2];
    s16 turnZ;
    int viewMatrixRoom[4];
    int viewShiftRoom[2];
    int curShiftZ[2];
    int theFlameIndex;
    int scale_x;
    int scaleYUsed;
    int scaleZLocal;
    int unused;
    u8 light;
    ModelDrawRequest *request;

    flame = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theFlameIndex = flame->valueE;
    offsetHere[0] = hadesHolderFlameX[theFlameIndex].x;
    offsetHere[1] = 10;
    offsetZ = hadesHolderFlameZ[theFlameIndex].z;
    PsxApplyMatrix((PsxMatrix *)hadesHolderView, (EffectScratchVector *)offsetHere, (PsxVectorResult *)((char *)turnedX + 2));
    *(int *)((char *)turnedX + 2) += hadesHolderViewX;
    *(int *)((char *)turnedYZ + 2) += hadesHolderViewY;
    *(int *)((char *)turnedYZ + 6) += hadesHolderViewZ;
    hadesHolderFlameFrame = (flame->frame + flame->valueD) % 8;
    if (flame->frame < 8) {
        light = flame->frame * 10;
    } else {
        light = 80;
    }
    hadesHolderFlameBlue = light;
    hadesHolderFlameGreen = hadesHolderFlameBlue;
    hadesHolderFlameRed = hadesHolderFlameGreen;
    amount = 0x1900;
    scaleZLocal = amount;
    scaleYUsed = scaleZLocal;
    scale_x = scaleYUsed;
    turnAnglesKept[0] = 0;
    turnAnglesKept[1] = flame->valueC * 0x800;
    turnZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAnglesKept, (PsxMatrix *)theSpriteMatrix);
    PsxScaleMatrix((PsxMatrix *)theSpriteMatrix, (ScaleWork *)&scale_x);
    PsxSetRotMatrix((PsxTurnMatrix *)theSpriteMatrix);
    PsxVectorNormal((EffectScratchWork *)((char *)turnedX + 2), (EffectScratchWork *)&directionX);
    amount = -(amount >> 3);
    *(int *)((char *)viewShiftRoom + 2) = *(int *)((char *)turnedX + 2) + (amount * directionX >> 12);
    *(int *)((char *)viewShiftRoom + 6) = *(int *)((char *)turnedYZ + 2) + (amount * directionY >> 12);
    *(int *)((char *)curShiftZ + 2) = *(int *)((char *)turnedYZ + 6) + (amount * myDirectionZ >> 12);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    hadesHolderFlameRequest = GetSecondOfSet(4, hadesSet);
    hadesHolderFlameTexture = GetSpriteOfSet(4, hadesSet);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hadesHolderFlameRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    hadesHolderFlameFrame = (hadesHolderFlameFrame + 4) % 8;
    turnAnglesKept[1] = flame->stepC * 0x800;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAnglesKept, (PsxMatrix *)theSpriteMatrix);
    PsxScaleMatrix((PsxMatrix *)theSpriteMatrix, (ScaleWork *)&scale_x);
    PsxSetRotMatrix((PsxTurnMatrix *)theSpriteMatrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hadesHolderFlameRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(10, hadesSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0x1000 - light * 64;
    request->texturePage = 0;
    request->palette = 0;
    if (request->fade < 0) {
        request->fade = 0;
    }
    amount = PsxSin(flame->stepD);
    if (amount < 0) {
        amount = -amount;
    }
    amount += 768;
    if (amount > 0x1000) {
        amount = 0x1000;
    }
    glowHeld = 0x1000 - request->fade;
    request->fade = 0x1000 - (amount * glowHeld >> 12);
    if (request->fade < 0) {
        request->fade = 0;
    }
    amount = 0x1ccc;
    hadesHolderGlowScaleZ = amount;
    hadesHolderGlowScaleY = hadesHolderGlowScaleZ;
    hadesHolderGlowMatrix = hadesHolderGlowScaleY;
    PsxSetRotMatrix((PsxTurnMatrix *)&hadesHolderGlowMatrix);
    *(int *)((char *)viewShiftRoom + 2) = *(int *)((char *)viewShiftRoom + 2);
    *(int *)((char *)viewShiftRoom + 6) -= 50;
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, battlePacketPointer);
    if (hadesSceneEnded < 0) {
        flame->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (!hadesHolderFlameFrame) {
            flame->stepC = rand() % 2;
        }
        if (hadesHolderFlameFrame == 4) {
            flame->valueC = rand() % 2;
        }
        flame->stepD += hadesHolderFlameBeats[theFlameIndex].angleStep;
        flame->frame++;
    }
}

/* WHAT IT DOES: Swings and draws the holder with the four flames.
 * HOW: It hangs 2100 units below a point 6600 units up and swings by a cosine wave of 200. For
 *      12 frames a second form of the model fades it in. Another model is drawn with it. Its
 *      matrix is kept for the flames. It ends when the scene ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BADE4 ff7 RunHadesFlameHolder */
void RunHadesFlameHolder(void)
{
    int holderMatrix[4];
    int matrixShiftX[1];
    int shiftYZSpace[2];
    int notUsed;
    MovingEffectTask *holder;
    s16 theArm[2];
    s16 hangingZ;
    s16 myTurnAngles[2];
    s16 turnZ;
    int oneSwingMatrix[8];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    holder = (MovingEffectTask *)&effectTasks[currentEffectTask];
    myTurnAngles[0] = 0;
    myTurnAngles[1] = 612;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)myTurnAngles, (PsxTurnMatrix *)holderMatrix);
    theArm[0] = 0;
    theArm[1] = 0x834;
    hangingZ = 0;
    myTurnAngles[0] = holder->stepX;
    myTurnAngles[1] = 300;
    turnZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)myTurnAngles, (PsxMatrix *)oneSwingMatrix);
    PsxMulMatrix2((PsxMatrix *)oneSwingMatrix, (PsxMatrixNode *)holderMatrix);
    PsxApplyMatrix((PsxMatrix *)oneSwingMatrix, (EffectScratchVector *)theArm, (PsxVectorResult *)((char *)matrixShiftX + 2));
    *(int *)((char *)shiftYZSpace + 2) -= 0x19c8;
    scaleZ = 0x1656;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)holderMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)hadesSceneView, (char *)holderMatrix, (PsxMatrixNode *)hadesHolderView);
    PsxSetRotMatrix((PsxTurnMatrix *)hadesHolderView);
    PsxSetTransMatrix((PsxMatrixNode *)hadesHolderView);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(8, hadesSet);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 32;
    request->palette = 0;
    if (holder->frame < 12) {
        request->flags |= 8;
        request->fade = 0x1000 - holder->frame * 341;
        request->model = GetDrawingOfSet(9, hadesSet);
    }
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, battlePacketPointer);
    request->model = GetDrawingOfSet(11, hadesSet);
    request->flags = 160;
    battlePacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, battlePacketPointer);
    if (hadesSceneEnded < 0) {
        holder->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        holder->stepX = PsxCos(holder->valueB) * 200 >> 12;
        holder->valueB += 64;
        holder->frame++;
    }
}

/* WHAT IT DOES: Starts the shafts of light that shoot up around the middle.
 * HOW: From frame 2 to 18 starts one a frame, and one more every third frame up to 5. Never
 *      more than 31 at once. The angle grows with the number of shafts, with chance added;
 *      distance, width, height and time are left to chance.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BB04F ff7 StartHadesLightShafts */
void StartHadesLightShafts(void)
{
    EffectTask *starter;
    ShownEffectTask *theShaft;
    int remainder;
    int count;
    int thisIndex;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        if (!starter->frame) {
            starter->otherActor = 1;
        }
        if (starter->frame >= 2 && starter->frame <= 18) {
            count = starter->otherActor;
            remainder = starter->frame % 3;
            if (!remainder) {
                starter->otherActor++;
            }
            if (count > 5) {
                count = 5;
            }
            for (thisIndex = 0; thisIndex < count; thisIndex++) {
                if (hadesShaftCount >= 31) {
                    break;
                }
                theShaft = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunHadesLightShaft)];
                theShaft->z = 0;
                theShaft->x = 0;
                theShaft->y = 0;
                theShaft->stepY = rand() % 0x800 + hadesShaftCount * 300;
                remainder = rand() % 370 + starter->frame + 130;
                theShaft->stepC = remainder / 2;
                theShaft->valueC = theShaft->stepC;
                theShaft->valueD = rand() % 0x4e2 + 0x60e;
                theShaft->stepD = -(rand() % 250 + 250);
                theShaft->valueE = hadesShaftCount;
                theShaft->valueF = rand() % 4 + 4;
                hadesTrails[hadesShaftCount].count = 0;
                hadesTrails[hadesShaftCount].first = 0;
                hadesTrails[hadesShaftCount].head = 0;
                hadesTrails[hadesShaftCount].capacity = 14;
                hadesShaftCount++;
            }
        }
        if (starter->frame >= 18) {
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Draws one shaft of light and lets it get wider and narrower.
 * HOW: On the first frame the whole trail is filled with points one above the other. Then a
 *      flat band is drawn through them, square to the direction of the middle. The width grows
 *      for half of its 4 to 7 frames and shrinks for the rest. When it ends, the number of
 *      shafts goes down.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BB2A5 ff7 RunHadesLightShaft */
void RunHadesLightShaft(void)
{
    ShownEffectTask *task;
    int pieceCount;
    int *curTrail;
    int notUsed[2];
    int thisPiece;
    HadesShaftPoint *trailPointsAt;
    int following;
    HadesRibbonWork *work;
    int slot;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    work = (HadesRibbonWork *)GetScratchpad(0);
    curTrail = (int *)(task->valueE * 276 + (int)&hadesTrails[0].head);
    trailPointsAt = (HadesShaftPoint *)(task->valueE * 512 + (int)hadesTrailPoints);
    work->turnX = 0;
    work->turnY = task->stepY;
    work->turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)((int)work + 200), (PsxTurnMatrix *)((int)work + 208));
    if (!task->frame) {
        work->sideAX = 0;
        work->sideAY = 0;
        work->sideAZ = -task->valueD;
        PsxApplyMatrixSV((PsxMatrix *)((int)work + 208), (EffectScratchVector *)((int)work + 40), (PointWork *)((int)work + 40));
        work->sideAX += task->x;
        work->sideAY += task->y;
        work->sideAZ += task->z;
        for (slot = 0; slot < curTrail[3] - 1; slot++) {
            trailPointsAt[*curTrail].x = work->sideAX;
            trailPointsAt[*curTrail].y = work->sideAY;
            trailPointsAt[*curTrail].z = work->sideAZ;
            AddHadesTrailPoint(curTrail, (int)trailPointsAt + *curTrail * 8);
            work->sideAY += task->stepD;
        }
    }
    work->sideAX = -(task->valueC >> 1);
    work->sideAY = 0;
    work->sideAZ = 0;
    work->sideBX = task->valueC >> 1;
    work->sideBY = 0;
    work->sideBZ = 0;
    PsxApplyMatrixSV((PsxMatrix *)((int)work + 208), (EffectScratchVector *)((int)work + 40), (PointWork *)((int)work + 40));
    PsxApplyMatrixSV((PsxMatrix *)((int)work + 208), (EffectScratchVector *)((int)work + 48), (PointWork *)((int)work + 48));
    PsxSetRotMatrix((PsxTurnMatrix *)hadesSceneView);
    PsxSetTransMatrix((PsxMatrixNode *)hadesGroundView);
    UpdateGteMatrices();
    work->headColourA = hadesShaftHighColour;
    work->colourA = hadesShaftLowColour;
    work->tailColourA = hadesShaftLowColour;
    slot = curTrail[1];
    pieceCount = curTrail[2] - 1;
    *(Block8 *)((char *)work + 56) = *(Block8 *)curTrail[slot + 5];
    work->cornerAX = work->lineX + work->sideAX;
    work->cornerAY = work->lineY + work->sideAY;
    work->cornerAZ = work->lineZ + work->sideAZ;
    work->cornerBX = work->lineX + work->sideBX;
    work->cornerBY = work->lineY + work->sideBY;
    work->cornerBZ = work->lineZ + work->sideBZ;
    ProjectHadesRibbonEdge(work, (ScratchCorners *)((int)work + 72), (TracedPoint *)((int)work + 80), (TracedPoint *)((int)work + 72));
    for (thisPiece = 1; thisPiece <= pieceCount; slot++, thisPiece++) {
        if (slot >= curTrail[3]) {
            slot = 0;
        }
        following = slot + 1;
        if (following >= curTrail[3]) {
            following = 0;
        }
        work->oldScreenA = work->screenA;
        work->oldScreenB = work->screenB;
        work->oldCornerDepthA = work->cornerDepthA;
        work->oldCornerDepthB = work->cornerDepthB;
        work->oldInverseWA = work->inverseWA;
        work->oldInverseWB = work->inverseWB;
        work->oldDepth = work->depth;
        work->oldColourA = work->colourA;
        *(Block8 *)((char *)work + 56) = *(Block8 *)curTrail[following + 5];
        work->cornerAX = work->lineX + work->sideAX;
        work->cornerAY = work->lineY + work->sideAY;
        work->cornerAZ = work->lineZ + work->sideAZ;
        work->cornerBX = work->lineX + work->sideBX;
        work->cornerBY = work->lineY + work->sideBY;
        work->cornerBZ = work->lineZ + work->sideBZ;
        ProjectHadesRibbonEdge(work, (ScratchCorners *)((int)work + 72), (TracedPoint *)((int)work + 80), (TracedPoint *)((int)work + 72));
        DrawHadesShaftPiece(work, thisPiece, pieceCount);
    }
    if (task->frame >= task->valueF - 1) {
        hadesShaftCount--;
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < task->valueF / 2) {
            task->valueC += task->stepC;
        } else {
            task->valueC -= task->stepC;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one piece of a shaft of light as a shaded quad.
 * HOW: Works out the colour of the upper edge from the number of the piece; the lower edge has
 *      the colour of the piece before. Nothing is drawn when the average depth is not above 0.
 * Entry: the work memory of the shaft, the number of the piece and how many there are.
 * Exit: the next packet is set. */
/* @implements 0x004BB844 ff7 DrawHadesShaftPiece */
void DrawHadesShaftPiece(HadesRibbonWork *ribbon, int piece, int pieceCount)
{
    int averageDepth;
    int unused;
    int progress;
    HadesShaftColour *myFarColour;
    PsxShadedQuad *quad;
    int theOldColour;
    int newColour;

    progress = 0x1000 / pieceCount * piece;
    myFarColour = (HadesShaftColour *)((int)ribbon + 168);
    PsxSetFarColour(myFarColour->red, myFarColour->green, myFarColour->blue);
    PsxDpqColour((ColourBytes *)((int)ribbon + 172), progress, (ColourBytes *)((int)ribbon + 176));
    newColour = ribbon->colourA;
    theOldColour = ribbon->oldColourA;
    quad = GetPrimitiveBuffer();
    averageDepth = ribbon->depth + ribbon->oldDepth >> 1 >> 2;
    if (averageDepth > 0) {
        quad->point0 = ribbon->screenA;
        quad->point1 = ribbon->screenB;
        quad->point2 = ribbon->oldScreenA;
        quad->point3 = ribbon->oldScreenB;
        quad->colour0 = newColour;
        quad->colour1 = newColour;
        quad->colour2 = theOldColour;
        quad->colour3 = theOldColour;
        quad->tag = quad->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)quad + 7) = 58;
        SetPrimitiveCornerDepths(ribbon->cornerDepthA, ribbon->inverseWA, ribbon->cornerDepthB, ribbon->inverseWB, ribbon->oldCornerDepthA, ribbon->oldInverseWA, ribbon->oldCornerDepthB, ribbon->oldInverseWB);
        DrawPsxPrimitive((PsxPacket *)quad);
    }
    battlePacketPointer = (PsxTexturedPacket *)quad;
}

/* WHAT IT DOES: Starts the round wall of light that rises around the scene.
 * HOW: Waits until frame 8 and gives the wall the last trail, emptied, with room for 5 points.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BB9CC ff7 StartHadesLightWall */
void StartHadesLightWall(void)
{
    EffectTask *starter;
    EffectTask *wall;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        if (starter->frame == 8) {
            wall = &effectTasks[StartEffectTask((int)RunHadesLightWall)];
            wall->z = 0;
            wall->x = 0;
            wall->y = 0;
            wall->pictureIndex = 0xf2b8;
            wall->target = 31;
            hadesWallTrailCount = 0;
            hadesWallTrailFirst = hadesWallTrailCount;
            hadesWallTrailHead = hadesWallTrailFirst;
            hadesWallTrailCapacity = 5;
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Moves and draws the round wall of light.
 * HOW: The wall is a ring of 32 corners at a distance of 3000. Its upper edge rises by 3400 a
 *      frame for 3 frames, and each height becomes a point of a trail; between two heights the
 *      wall is drawn as 32 quads. Then the upper colour goes to the end colour in 8 frames and
 *      stays for 6, and at last everything fades to black in 10.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BBA94 ff7 RunHadesLightWall */
void RunHadesLightWall(void)
{
    EffectTask *task;
    int pieceCount;
    int *curTrail;
    int notUsed;
    int ownCorner;
    int pieceKept;
    int onePoints;
    int following;
    TracedPoint *work;
    int slot;
    int time;

    task = &effectTasks[currentEffectTask];
    work = (TracedPoint *)GetScratchpad(0);
    curTrail = (int *)(task->target * 276 + (int)&hadesTrails[0].head);
    onePoints = task->target * 512 + (int)hadesTrailPoints;
    if (!battlePaused && (!task->frame || (task->frame >= 2 && task->frame < 5))) {
        *(Block8 *)((char *)onePoints + *curTrail * 8) = *(Block8 *)((char *)task + 4);
        AddHadesTrailPoint(curTrail, onePoints + *curTrail * 8);
    }
    if (!task->frame) {
        task->frame++;
    } else {
        work->headColour = hadesWallHighColour;
        work->edgeColourNow = hadesWallLowColour;
        work->tailColour = hadesWallLowColour;
        slot = curTrail[1];
        pieceCount = curTrail[2] - 1;
        *(Block8 *)((char *)work + 56) = *(Block8 *)curTrail[slot + 5];
        PlaceHadesWallRing(work, (PsxShortVector *)((int)work + 56), 32, 0xbb8);
        PsxSetRotMatrix((PsxTurnMatrix *)hadesSceneView);
        PsxSetTransMatrix((PsxMatrixNode *)hadesGroundView);
        UpdateGteMatrices();
        ProjectHadesWallRing(work, 32);
        for (pieceKept = 1; pieceKept <= pieceCount; slot++, pieceKept++) {
            if (slot >= curTrail[3]) {
                slot = 0;
            }
            following = slot + 1;
            if (following >= curTrail[3]) {
                following = 0;
            }
            work->oldEdgeDepth = work->edgeDepth;
            work->oldEdgeColour = work->edgeColourNow;
            *(Block8 *)((char *)work + 56) = *(Block8 *)curTrail[following + 5];
            for (ownCorner = 0; ownCorner < 32; ownCorner++) {
                hadesWallOldScreen[ownCorner] = hadesWallScreen[ownCorner];
                hadesWallOldScreenDepths[ownCorner] = *(int *)((char *)hadesWallScreenDepths + ownCorner * 4);
                hadesWallOldInverseW[ownCorner] = *(int *)((char *)hadesWallInverseW + ownCorner * 4);
                hadesWallCorners[ownCorner].y = work->lineY;
            }
            ProjectHadesWallRing(work, 32);
            DrawHadesWallPiece(work, pieceKept, pieceCount, 32);
        }
        if (battlePaused) {
        } else {
            time = task->frame;
            if (time < 2) {
            } else {
                time -= 2;
                if (time < 3) {
                    task->y += task->pictureIndex;
                } else {
                    time -= 3;
                    if (time < 8) {
                        slot = (time + 1) * 512;
                        if (slot > 0x1000) {
                            slot = 0x1000;
                        }
                        PsxSetFarColour(*(u8 *)&hadesWallEndColour, hadesWallEndGreen, hadesWallEndBlue);
                        PsxDpqColour((ColourBytes *)&hadesWallStartColour, slot, (ColourBytes *)&hadesWallHighColour);
                    } else {
                        time -= 8;
                        if (time < 6) {
                            hadesWallStartColour = hadesWallEndColour;
                        } else {
                            time -= 6;
                            if (time < 10) {
                                slot = time * 409;
                                PsxSetFarColour(0, 0, 0);
                                PsxDpqColour((ColourBytes *)&hadesWallEndColour, slot, (ColourBytes *)&hadesWallLowColour);
                                PsxDpqColour((ColourBytes *)&hadesWallStartColour, slot, (ColourBytes *)&hadesWallHighColour);
                            } else {
                                task->state = 0xffff;
                            }
                        }
                    }
                }
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Draws one ring of the wall of light as shaded quads.
 * HOW: Works out the colour of the upper edge from the number of the piece; the lower edge has
 *      the colour of the piece before. Corners are taken in pairs round the ring, the last one
 *      with the first. A quad whose average depth is not above 0 is left out.
 * Entry: the work memory, the number of the piece, how many there are and the number of
 *        corners.
 * Exit: the next packet is set. */
/* @implements 0x004BBE66 ff7 DrawHadesWallPiece */
void DrawHadesWallPiece(TracedPoint *ribbon, int piece, int pieceCount, int cornerCount)
{
    int averageDepth;
    int nextCorner;
    int corner;
    HadesWallColour *myFarColour;
    PsxShadedQuad *quad;
    int theOldColour;
    int newColour;

    corner = 0x1000 / pieceCount * piece;
    myFarColour = (HadesWallColour *)((int)ribbon + 168);
    PsxSetFarColour(myFarColour->red, myFarColour->green, myFarColour->blue);
    PsxDpqColour((ColourBytes *)((int)ribbon + 172), corner, (ColourBytes *)((int)ribbon + 176));
    newColour = ribbon->edgeColourNow;
    theOldColour = ribbon->oldEdgeColour;
    quad = GetPrimitiveBuffer();
    for (corner = 0; corner < cornerCount; corner++) {
        nextCorner = corner + 1;
        if (nextCorner >= cornerCount) {
            nextCorner = 0;
        }
        averageDepth = hadesWallCornerDepths[corner].depth + hadesWallCornerDepths[nextCorner].depth >> 1 >> 2;
        if (averageDepth > 0) {
            quad->point0 = hadesWallScreen[corner];
            quad->point1 = hadesWallScreen[nextCorner];
            quad->point2 = hadesWallOldScreen[corner];
            quad->point3 = hadesWallOldScreen[nextCorner];
            quad->colour0 = newColour;
            quad->colour1 = newColour;
            quad->colour2 = theOldColour;
            quad->colour3 = theOldColour;
            quad->tag = quad->tag & 0xffffff | 0x8000000;
            *(u8 *)((char *)quad + 7) = 58;
            SetPrimitiveCornerDepths(*(int *)((char *)hadesWallScreenDepths + corner * 4), *(int *)((char *)hadesWallInverseW + corner * 4), *(int *)((char *)hadesWallScreenDepths + nextCorner * 4), *(int *)((char *)hadesWallInverseW + nextCorner * 4), hadesWallOldScreenDepths[corner], hadesWallOldInverseW[corner], hadesWallOldScreenDepths[nextCorner], hadesWallOldInverseW[nextCorner]);
            DrawPsxPrimitive((PsxPacket *)quad);
        }
    }
    battlePacketPointer = (PsxTexturedPacket *)quad;
}

/* WHAT IT DOES: Projects the corners of one ring of the wall of light.
 * HOW: Keeps the place on the screen, the depth and the inverse of the fourth number of each
 *      corner. The depth of a corner is written into the record behind it.
 * Entry: the work memory and the number of corners.
 * Exit: the screen places and depths of the ring are set. */
/* @implements 0x004BC046 ff7 ProjectHadesWallRing */
void ProjectHadesWallRing(TracedPoint *ribbon, int cornerCount)
{
    int projectionFlags;
    int ownInterpolation[3];
    int corner;

    ribbon->edgeDepth = PsxRotTransPersKeepDepth((EffectScratchVector *)&hadesWallCorners[0].x, (ScratchCorners *)&hadesWallScreen[0], (EffectScratchWork *)ownInterpolation, &projectionFlags);
    hadesWallScreenDepths[0] = PsxGetLastDepth();
    hadesWallInverseW[0] = PsxGetLastInverseW();
    for (corner = 1; corner < cornerCount; corner++) {
        hadesWallCorners[corner].depthOfPrevious = ribbon->edgeDepth;
        ribbon->edgeDepth = PsxRotTransPersKeepDepth((EffectScratchVector *)((int)&hadesWallCorners[0].x + corner * 8), (ScratchCorners *)((int)&hadesWallScreen[0] + corner * 4), (EffectScratchWork *)ownInterpolation, &projectionFlags);
        hadesWallScreenDepths[corner] = PsxGetLastDepth();
        hadesWallInverseW[corner] = PsxGetLastInverseW();
    }
    hadesWallCorners[corner].depthOfPrevious = ribbon->edgeDepth;
}

/* WHAT IT DOES: Works out the corners of one ring of the wall of light.
 * HOW: Turns a point at the given distance round the y axis in even steps and adds the middle.
 * Entry: the work memory, the middle, the number of corners and the distance.
 * Exit: the places of the corners are set. */
/* @implements 0x004BC110 ff7 PlaceHadesWallRing */
void PlaceHadesWallRing(TracedPoint *ribbon, PsxShortVector *centre, int cornerCount, s16 distance)
{
    int notUsed;
    int stepAngle;
    int corner;

    ribbon->armY = 0;
    ribbon->armX = 0;
    ribbon->armZ = distance;
    ribbon->turnZ = 0;
    ribbon->turnY = 0;
    ribbon->turnX = 0;
    stepAngle = 0x1000 / cornerCount;
    for (corner = 0; corner < cornerCount; corner++) {
        ribbon->turnY += stepAngle;
        PsxRotMatrix((EffectScratchVector *)((int)ribbon + 200), (PsxTurnMatrix *)((int)ribbon + 208));
        PsxApplyMatrixSV((PsxMatrix *)((int)ribbon + 208), (EffectScratchVector *)((int)ribbon + 72), (PointWork *)((int)ribbon + 80));
        hadesWallCorners[corner].x = centre->x + ribbon->turnedX;
        hadesWallCorners[corner].y = centre->y + ribbon->turnedY;
        hadesWallCorners[corner].z = centre->z + ribbon->turnedZ;
    }
}

/* WHAT IT DOES: Lets Hades appear.
 * HOW: Waits until frame 26. He stands 875 units from the middle of the scene, 440 up, facing
 *      with the scene, at 0xE00 of his size. Then the smoke of his cauldron starts.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BC22D ff7 ShowHades */
void ShowHades(void)
{
    EffectTask *starter;
    int offsetZ;
    ImpactRecord *message;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        if (starter->frame == 26) {
            offsetZ = 875;
            message = NewEffectMessage(1);
            message->x = 0;
            message->y = 0xfe48;
            message->z = hadesSceneZ + (!hadesSceneYaw ? offsetZ : -offsetZ);
            message->angle = hadesSceneYaw;
            summonActorScale = 0xe00;
            StartEffectTask((int)StartHadesCauldronSmoke);
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Starts the smoke that comes out of the cauldron.
 * HOW: Ends itself, starts the task of the smoke and empties its 200 particles.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004BC2F3 ff7 StartHadesCauldronSmoke */
void StartHadesCauldronSmoke(void)
{
    s16 *taskState;
    int particle;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *taskState = 0xffff;
    taskState = (s16 *)(StartEffectTask((int)RunHadesCauldronSmoke) * 32 + (int)&effectTasks[0].state);
    for (particle = 0; particle < 200; particle++) {
        *(s16 *)((char *)hadesParticles + particle * 24 + 0x8ca0) = 0;
    }
}

/* WHAT IT DOES: Moves and draws the smoke that comes out of the cauldron.
 * HOW: Up to 200 puffs of 16 frames in one of 16 colours. They go outwards and up, slow down,
 *      sink again and shrink. 6 to 11 new ones start in each frame round the edge of the
 *      cauldron, 180 to 270 units from its middle. No new ones start and none is drawn any more
 *      when the scene ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BC366 ff7 RunHadesCauldronSmoke */
void RunHadesCauldronSmoke(void)
{
    int viewMatrix[8];
    EffectTask *smoke;
    int oneDistance;
    int curAngle;
    int baseSize;
    int slotHeld;
    int count;
    HadesSmokePuff *puffs;
    int puff;

    smoke = &effectTasks[currentEffectTask];
    puffs = hadesParticles + 1500;
    hadesSmokeRequest = GetSecondOfSet(6, hadesSet);
    hadesSmokeTexture = GetSpriteOfSet(6, hadesSet);
    for (puff = 0; puff < 200; puff++) {
        if (puffs[puff].active) {
            hadesSmokeFrame = puffs[puff].frame;
            hadesSmokeColour = hadesSmokeColours[puffs[puff].colourIndex];
            hadesSmokeScaleZ = puffs[puff].size;
            hadesSmokeScaleY = hadesSmokeScaleZ;
            hadesSmokeMatrix = hadesSmokeScaleY;
            hadesSmokeX = puffs[puff].x;
            hadesSmokeY = puffs[puff].y;
            hadesSmokeZ = puffs[puff].z;
            PsxCompMatrix((PsxMatrix *)hadesCauldronView, (char *)&hadesSmokeMatrix, (PsxMatrixNode *)viewMatrix);
            PsxSetRotMatrix((PsxTurnMatrix *)&hadesSmokeMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
            battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hadesSmokeRequest, battleOrderingTable + 112, 12, battlePacketPointer);
            if (!battlePaused) {
                puffs[puff].x += puffs[puff].stepX;
                puffs[puff].y += puffs[puff].stepY;
                puffs[puff].z += puffs[puff].stepZ;
                puffs[puff].stepX -= puffs[puff].stepX >> 4;
                puffs[puff].stepZ -= puffs[puff].stepZ >> 4;
                puffs[puff].size -= puffs[puff].shrinkStep;
                puffs[puff].stepY += puffs[puff].accelerationY;
                if (puffs[puff].frame < 5) {
                    puffs[puff].accelerationY++;
                }
                if (puffs[puff].frame >= 15 || puffs[puff].size < 0) {
                    puffs[puff].active = 0;
                }
                puffs[puff].frame++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (hadesSceneEnded < 0) {
            smoke->state = 0xffff;
        }
        baseSize = 0x1040;
        baseSize = baseSize * 0xe00 >> 12;
        count = rand() % 6 + 6;
        for (puff = 0; puff < count; puff++) {
            for (slotHeld = 0; slotHeld < 200 && puffs[slotHeld].active; slotHeld++) {
            }
            if (slotHeld >= 200) {
                break;
            }
            puffs[slotHeld].active = 1;
            puffs[slotHeld].frame = 0;
            curAngle = rand() % 0x1000;
            oneDistance = rand() % 90 + 180;
            puffs[slotHeld].x = PsxCos(curAngle) * oneDistance >> 12;
            puffs[slotHeld].y = -(rand() % 30 + 28);
            puffs[slotHeld].z = -(PsxSin(curAngle) * oneDistance >> 12);
            puffs[slotHeld].shrinkStep = rand() % 16 + 8;
            oneDistance = rand() % 26 + 55;
            puffs[slotHeld].stepX = PsxCos(curAngle) * oneDistance >> 12;
            puffs[slotHeld].stepY = -(rand() % 12 + 24);
            puffs[slotHeld].stepZ = -(PsxSin(curAngle) * oneDistance >> 12);
            puffs[slotHeld].accelerationY = rand() % 6 + 4;
            puffs[slotHeld].colourIndex = rand() % 16;
            curAngle = rand() % 0x680 + 0x840;
            puffs[slotHeld].size = baseSize * curAngle >> 12;
        }
        smoke->frame++;
    }
}

/* WHAT IT DOES: Starts the columns of light that shoot out of the cauldron.
 * HOW: One every 6 frames from frame 2 until the scene ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BC91D ff7 StartHadesLightColumns */
void StartHadesLightColumns(void)
{
    EffectTask *starter;
    ShownEffectTask *column;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        if (starter->frame >= 2 && starter->frame % 6 == 2) {
            column = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunHadesLightColumn)];
            column->stepY = 0;
            column->stepC = 0x400;
            column->valueC = 0x400;
        }
        if (hadesSceneEnded < 0) {
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Draws one column of light that shoots out of the cauldron.
 * HOW: Only its height grows, fast first and then more slowly. It is bright for 8 frames and
 *      fades for 6.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BC9C4 ff7 RunHadesLightColumn */
void RunHadesLightColumn(void)
{
    int oneColumnMatrix[4];
    int shiftXY[2];
    int theShiftZ[2];
    ShownEffectTask *column;
    s16 myTurnAngles[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    column = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (hadesSceneEnded < 0) {
        column->state = 0xffff;
    } else {
        myTurnAngles[0] = 0;
        myTurnAngles[1] = column->stepY;
        turnZ = 0;
        PsxRotMatrix((EffectScratchVector *)myTurnAngles, (PsxTurnMatrix *)oneColumnMatrix);
        *(int *)((char *)shiftXY + 2) = 0;
        *(int *)((char *)shiftXY + 6) = 0;
        *(int *)((char *)theShiftZ + 2) = 0;
        scaleZ = 0x1000;
        scaleX = scaleZ;
        curScaleY = column->valueC;
        PsxScaleMatrix((PsxMatrix *)oneColumnMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)hadesCauldronView, (char *)oneColumnMatrix, (PsxMatrixNode *)oneColumnMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)oneColumnMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)oneColumnMatrix);
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->flags = 8;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 32;
        request->palette = 0;
        if (column->frame >= 8) {
            request->fade -= (column->frame - 8) * 21;
        }
        request->model = GetDrawingOfSet(7, hadesSet);
        battlePacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, battlePacketPointer);
        if (column->frame >= 14) {
            column->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            column->stepY = column->stepY;
            column->valueC += column->stepC;
            column->stepC -= column->stepC >> 3;
            column->frame++;
        }
    }
}

/* WHAT IT DOES: Starts the clouds that are thrown up out of the cauldron.
 * HOW: Waits until frame 2 and empties 300 particles. The record of the new task is worked out
 *      but not used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BCB95 ff7 StartHadesCauldronSpray */
void StartHadesCauldronSpray(void)
{
    EffectTask *starter;
    int sprayTask;
    int particle;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        if (starter->frame == 2) {
            sprayTask = StartEffectTask((int)RunHadesCauldronSpray) * 32 + (int)&effectTasks[0].state;
            for (particle = 0; particle < 300; particle++) {
                *(s16 *)((char *)hadesParticles + particle * 32 + 0x9f60) = 0;
            }
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Moves and draws the clouds that are thrown up out of the cauldron.
 * HOW: Up to 300 puffs of 24 frames, which fly up, are pulled down again and grow. Their colour
 *      swings between red and blue. For 29 frames at least 10 new ones start in each frame; the
 *      task ends with frame 29, so the last ones are cut short.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BCC37 ff7 RunHadesCauldronSpray */
void RunHadesCauldronSpray(void)
{
    int viewMatrix[8];
    EffectTask *task;
    int oneDistance;
    int curAngle;
    int baseSize;
    int slot;
    int theNewCount;
    int puff;
    HadesSprayPuff *onePuffs;

    task = &effectTasks[currentEffectTask];
    onePuffs = (HadesSprayPuff *)((int)hadesParticles + 0x9f60);
    hadesSprayRequest = GetSecondOfSet(6, hadesSet);
    hadesSprayTexture = GetSpriteOfSet(6, hadesSet);
    for (puff = 0; puff < 300; puff++) {
        if (onePuffs[puff].active) {
            hadesSprayFrame = onePuffs[puff].frame & 0xf;
            hadesSprayColour = *(int *)((char *)onePuffs + puff * 32 + 20) | 0x2e000000;
            hadesSprayScaleZ = onePuffs[puff].size;
            hadesSprayScaleY = hadesSprayScaleZ;
            hadesSprayMatrix = hadesSprayScaleY;
            hadesSprayX = onePuffs[puff].x;
            hadesSprayY = onePuffs[puff].y;
            hadesSprayZ = onePuffs[puff].z;
            PsxCompMatrix((PsxMatrix *)hadesCauldronView, (char *)&hadesSprayMatrix, (PsxMatrixNode *)viewMatrix);
            PsxSetRotMatrix((PsxTurnMatrix *)&hadesSprayMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
            battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hadesSprayRequest, battleOrderingTable + 112, 12, battlePacketPointer);
            if (!battlePaused) {
                onePuffs[puff].x += onePuffs[puff].stepX;
                onePuffs[puff].y += onePuffs[puff].stepY;
                onePuffs[puff].z += onePuffs[puff].stepZ;
                onePuffs[puff].stepX -= onePuffs[puff].stepX >> 6;
                onePuffs[puff].stepZ -= onePuffs[puff].stepZ >> 6;
                onePuffs[puff].size += onePuffs[puff].growStep;
                onePuffs[puff].stepY += onePuffs[puff].accelerationY;
                onePuffs[puff].accelerationY -= onePuffs[puff].accelerationY >> 4;
                if (onePuffs[puff].turningBlue) {
                    onePuffs[puff].red -= onePuffs[puff].colourStep;
                    onePuffs[puff].blue += onePuffs[puff].colourStep;
                    if (onePuffs[puff].red < 0) {
                        onePuffs[puff].red = 0;
                        onePuffs[puff].turningBlue ^= 1;
                    }
                } else {
                    onePuffs[puff].red += onePuffs[puff].colourStep;
                    onePuffs[puff].blue -= onePuffs[puff].colourStep;
                    if (onePuffs[puff].blue < 0) {
                        onePuffs[puff].blue = 0;
                        onePuffs[puff].turningBlue ^= 1;
                    }
                }
                if (onePuffs[puff].frame >= 23) {
                    onePuffs[puff].active = 0;
                }
                onePuffs[puff].frame++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 29) {
            task->state = 0xffff;
        }
        if (task->frame < 29) {
            baseSize = 0x1b80;
            baseSize = baseSize * 0xe00 >> 12;
            theNewCount = (59 - task->frame) / 6 + rand() % 6;
            if (theNewCount < 10) {
                theNewCount = 10;
            }
            for (puff = 0; puff < theNewCount; puff++) {
                for (slot = 0; slot < 300 && onePuffs[slot].active; slot++) {
                }
                if (slot >= 300) {
                    break;
                }
                onePuffs[slot].active = 1;
                onePuffs[slot].frame = 0;
                curAngle = rand() % 0x1000;
                oneDistance = rand() % 400 + 60;
                onePuffs[slot].x = PsxCos(curAngle) * oneDistance >> 12;
                onePuffs[slot].y = -(rand() % 110 + 35);
                onePuffs[slot].z = -(PsxSin(curAngle) * oneDistance >> 12);
                onePuffs[slot].growStep = rand() % 16 + 32;
                oneDistance = rand() % 80 + 115;
                onePuffs[slot].stepX = PsxCos(curAngle) * oneDistance >> 12;
                onePuffs[slot].stepY = -(rand() % 150 + 400);
                onePuffs[slot].stepZ = -(PsxSin(curAngle) * oneDistance >> 12);
                onePuffs[slot].accelerationY = rand() % 14 + 28;
                oneDistance = rand() % 6 + 6;
                onePuffs[slot].red = 128;
                onePuffs[slot].blue = 0;
                onePuffs[slot].colourStep = 128 / oneDistance;
                onePuffs[slot].turningBlue = 0;
                curAngle = rand() % 0xb00 + 0x800;
                onePuffs[slot].size = baseSize * curAngle >> 12;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the smoke that goes over to the targets.
 * HOW: Waits until frame 2. It empties the first word of 300 records of 32 bytes in the block
 *      of the spray, although the cloud keeps its particles in the first blocks with 24 bytes
 *      each. The record of the new task is worked out but not used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BD38F ff7 StartHadesSmokeCloud */
void StartHadesSmokeCloud(void)
{
    EffectTask *starter;
    int cloudTask;
    int indexKept;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        if (starter->frame == 2) {
            cloudTask = StartEffectTask((int)RunHadesSmokeCloud) * 32 + (int)&effectTasks[0].state;
            for (indexKept = 0; indexKept < 300; indexKept++) {
                *(s16 *)((char *)hadesParticles + indexKept * 32 + 0x9f60) = 0;
            }
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Starts new puffs of the smoke that goes over to the targets, and has all of
 *      them moved and drawn.
 * HOW: Copies the matrix, the picture and the 20 points of the current to the scratch memory. For
 *      40 frames 6 to 18 new puffs start in each frame, in a box 8000 wide around the cauldron,
 *      with chance times, colours and sizes. The first picture a puff gets may be 0, which
 *      leaves its place free. The task ends after 68 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BD431 ff7 RunHadesSmokeCloud */
void RunHadesSmokeCloud(void)
{
    EffectTask *cloud;
    int colourFrames;
    int curChance;
    int baseSize;
    int slotHeld;
    int count;
    HadesSmokePuff *puffs;
    int thisIndex;
    HadesCloudWork *work;

    cloud = &effectTasks[currentEffectTask];
    puffs = hadesParticles;
    work = (HadesCloudWork *)GetScratchpad(0);
    *(Block30 *)((char *)work + 32) = *(Block30 *)hadesCauldronView;
    work->m21 = 0;
    work->m20 = 0;
    work->m12 = 0;
    work->m10 = 0;
    work->m02 = 0;
    work->m01 = 0;
    work->cutTable = (int)GetSecondOfSet(6, hadesSet);
    work->texture = (int)GetSpriteOfSet(6, hadesSet);
    work->colour = 0x2e686868;
    for (thisIndex = 0; thisIndex < 20; thisIndex++) {
        *(Block16 *)((char *)work + thisIndex * 16 + 140) = *(Block16 *)((char *)hadesCurrentPoints + thisIndex * 16);
    }
    DrawHadesSmokeCloud(puffs, work);
    if (cloud->frame >= 68) {
        cloud->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (cloud->frame < 40) {
            baseSize = 0x1b80;
            baseSize = baseSize * 0xe00 >> 12;
            count = (80 - cloud->frame) / 6 + rand() % 6;
            for (thisIndex = 0; thisIndex < count; thisIndex++) {
                for (slotHeld = 0; slotHeld < 430 && *(s16 *)((char *)puffs + slotHeld * 24); slotHeld++) {
                }
                if (slotHeld >= 430) {
                    break;
                }
                *(s16 *)((char *)puffs + slotHeld * 24) = rand() % 8;
                *(s16 *)((char *)puffs + slotHeld * 24 + 2) = *(s16 *)((char *)puffs + slotHeld * 24) + rand() % 14 + 16;
                *(s16 *)((char *)puffs + slotHeld * 24 + 4) = rand() % 0x1f40 - 0xfa0;
                *(s16 *)((char *)puffs + slotHeld * 24 + 6) = rand() % 0x834 - 940;
                *(s16 *)((char *)puffs + slotHeld * 24 + 8) = -(rand() % 0x5dc + 400);
                colourFrames = rand() % 6 + 6;
                *(s16 *)((char *)puffs + slotHeld * 24 + 12) = 128;
                *(s16 *)((char *)puffs + slotHeld * 24 + 14) = 0;
                *(s16 *)((char *)puffs + slotHeld * 24 + 16) = 128 / colourFrames;
                *(s16 *)((char *)puffs + slotHeld * 24 + 18) = 0;
                *(s16 *)((char *)puffs + slotHeld * 24 + 20) = rand() % 40 + 22;
                curChance = rand() % 0xe00 + 0x800;
                *(s16 *)((char *)puffs + slotHeld * 24 + 22) = baseSize * curChance >> 12;
            }
        }
        cloud->frame++;
    }
}

/* WHAT IT DOES: Moves and draws the puffs of the smoke that goes over to the targets.
 * HOW: For each puff the two nearest of the 20 points of the current are looked for, with the
 *      sum of the distances along the three axes. The puff moves with the current of the
 *      nearest and half that of the second, divided by its slowness, which gets less. Its
 *      picture goes on, its size grows by 1/32 a frame, and its colour swings between red and
 *      blue. At the end of its time it stays until its round of 16 pictures is over. All puffs
 *      are drawn with the turn left out, so that they face the camera.
 * Entry: the puffs and the work memory.
 * Exit: the next packet is set. */
/* @implements 0x004BD788 ff7 DrawHadesSmokeCloud */
void DrawHadesSmokeCloud(HadesSmokePuff *puffs, HadesCloudWork *work)
{
    int puffX;
    int stepY;
    int stepX;
    int unused[2];
    int slowness;
    int puff;
    int placeZValue;
    int placeY;
    int theStepZ;

    for (puff = 0; puff < 430; puff++) {
        if (!*(s16 *)((char *)puffs + puff * 24)) {
            continue;
        }
        puffX = *(s16 *)((char *)puffs + puff * 24 + 4);
        placeY = *(s16 *)((char *)puffs + puff * 24 + 6);
        placeZValue = *(s16 *)((char *)puffs + puff * 24 + 8);
        work->secondDistance = 0x7fffffff;
        work->nearestDistance = 0x7fffffff;
        work->secondPoint = 0;
        work->nearestPoint = 0;
        for (slowness = 0; slowness < 20; slowness++) {
            stepX = puffX - *(s16 *)((char *)work + slowness * 16 + 140);
            stepX = stepX < 0 ? -stepX : stepX;
            stepY = placeY - *(s16 *)((char *)work + slowness * 16 + 142);
            stepY = stepY < 0 ? -stepY : stepY;
            theStepZ = placeZValue - *(s16 *)((char *)work + slowness * 16 + 144);
            theStepZ = theStepZ < 0 ? -theStepZ : theStepZ;
            stepX = stepX + stepY + theStepZ;
            if (stepX < work->nearestDistance) {
                if (work->nearestDistance < work->secondDistance) {
                    work->secondDistance = work->nearestDistance;
                    work->secondPoint = work->nearestPoint;
                }
                work->nearestDistance = stepX;
                work->nearestPoint = slowness;
            }
        }
        slowness = *(s16 *)((char *)puffs + puff * 24 + 20);
        work->pictureFrame = *(s16 *)((char *)puffs + puff * 24) & 0xf;
        work->colour = *(int *)((char *)puffs + puff * 24 + 12) | 0x2e000000;
        if (battlePaused) {
            theStepZ = 0;
            stepY = theStepZ;
            stepX = stepY;
        } else {
            stepX = *(s16 *)((char *)work + work->nearestPoint * 16 + 148) / slowness + (*(s16 *)((char *)work + work->secondPoint * 16 + 148) >> 1) / slowness;
            stepY = *(s16 *)((char *)work + work->nearestPoint * 16 + 150) / slowness + (*(s16 *)((char *)work + work->secondPoint * 16 + 150) >> 1) / slowness;
            theStepZ = *(s16 *)((char *)work + work->nearestPoint * 16 + 152) / slowness + (*(s16 *)((char *)work + work->secondPoint * 16 + 152) >> 1) / slowness;
            (*(s16 *)((char *)puffs + puff * 24))++;
            if (*(s16 *)((char *)puffs + puff * 24) >= *(s16 *)((char *)puffs + puff * 24 + 2)) {
                if ((*(s16 *)((char *)puffs + puff * 24) & 0xf) == 15) {
                    *(s16 *)((char *)puffs + puff * 24) = 0;
                } else {
                    *(s16 *)((char *)puffs + puff * 24 + 2) += 15 - (*(s16 *)((char *)puffs + puff * 24) & 0xf);
                }
            }
            if (*(s16 *)((char *)puffs + puff * 24 + 20) > 5) {
                (*(s16 *)((char *)puffs + puff * 24 + 20))--;
            }
            *(s16 *)((char *)puffs + puff * 24 + 22) += *(s16 *)((char *)puffs + puff * 24 + 22) >> 5;
            if (*(s16 *)((char *)puffs + puff * 24 + 18)) {
                *(s16 *)((char *)puffs + puff * 24 + 12) -= *(s16 *)((char *)puffs + puff * 24 + 16);
                *(s16 *)((char *)puffs + puff * 24 + 14) += *(s16 *)((char *)puffs + puff * 24 + 16);
                if (*(s16 *)((char *)puffs + puff * 24 + 12) < 0) {
                    *(s16 *)((char *)puffs + puff * 24 + 12) = 0;
                    *(s16 *)((char *)puffs + puff * 24 + 18) ^= 1;
                }
            } else {
                *(s16 *)((char *)puffs + puff * 24 + 12) += *(s16 *)((char *)puffs + puff * 24 + 16);
                *(s16 *)((char *)puffs + puff * 24 + 14) -= *(s16 *)((char *)puffs + puff * 24 + 16);
                if (*(s16 *)((char *)puffs + puff * 24 + 14) < 0) {
                    *(s16 *)((char *)puffs + puff * 24 + 14) = 0;
                    *(s16 *)((char *)puffs + puff * 24 + 18) ^= 1;
                }
            }
        }
        work->m22 = *(s16 *)((char *)puffs + puff * 24 + 22);
        work->m11 = work->m22;
        work->m00 = work->m11;
        *(s16 *)((char *)puffs + puff * 24 + 4) = puffX + stepX;
        work->puffX = *(s16 *)((char *)puffs + puff * 24 + 4);
        *(s16 *)((char *)puffs + puff * 24 + 6) = placeY + stepY;
        work->puffY = *(s16 *)((char *)puffs + puff * 24 + 6);
        *(s16 *)((char *)puffs + puff * 24 + 8) = placeZValue + theStepZ;
        work->puffZ = *(s16 *)((char *)puffs + puff * 24 + 8);
        PsxApplyMatrixLV((PsxMatrix *)((int)work + 32), (EffectScratchWork *)((int)work + 80), (EffectScratchWork *)((int)work + 110));
        work->viewX += work->cauldronTransX;
        work->viewY += work->cauldronTransY;
        work->viewZ += work->cauldronTransZ;
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 62));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 92));
        battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)((int)work + 124), battleOrderingTable + 112, 12, battlePacketPointer);
    }
}

/* WHAT IT DOES: Ends the scene around Hades and starts the rings of light on the targets.
 * HOW: On frame 1 it sends the battle its second message and gives the sign that the other
 *      parts wait for. On frame 2 it starts the rings, target after target with 2 frames
 *      between.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BDDC8 ff7 StartHadesTargetRings */
void StartHadesTargetRings(void)
{
    EffectTask *starter;

    if (battlePaused) {
    } else {
        starter = &effectTasks[currentEffectTask];
        if (starter->frame == 1) {
            NewEffectMessage(2);
            hadesSceneEnded |= ~0x7fffffff;
        }
        if (starter->frame == 2) {
            ForEachTarget(hadesTargets, hadesSummoner, 2, (int)StartHadesRingsOnTarget);
            starter->state = 0xffff;
        }
        starter->frame++;
    }
}

/* WHAT IT DOES: Starts the rings of light on one target.
 * HOW: They come at the body part that effects are aimed at, over a height of the body's radius
 *      and 256, at most 1900.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x004BDE5B ff7 StartHadesRingsOnTarget */
void StartHadesRingsOnTarget(int target)
{
    ShownEffectTask *rings;
    int spread;

    rings = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunHadesTargetRings)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)rings + 4));
    spread = battleActorStates[target].bodyRadius + 256;
    if (spread > 0x76c) {
        spread = 0x76c;
    }
    rings->valueC = spread;
}

/* WHAT IT DOES: Sends rings of light out from one target.
 * HOW: One every 11 frames for 45 frames, at a chance height with a chance turn.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BDED7 ff7 RunHadesTargetRings */
void RunHadesTargetRings(void)
{
    ShownEffectTask *rings;
    ShownEffectTask *ring;

    if (battlePaused) {
    } else {
        rings = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (!(rings->frame % 11)) {
            ring = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunHadesTargetRing)];
            *(Block8 *)((char *)ring + 4) = *(Block8 *)((char *)rings + 4);
            ring->y += rand() % rings->valueC - (rings->valueC >> 1);
            ring->stepY = rand() % 0x1000;
            ring->valueB = rand() % 100 + 40;
            ring->valueC = 0xe14;
            ring->stepC = ring->valueC / 20;
            ring->valueD = 0;
            ring->stepD = 5;
        }
        if (rings->frame >= 44) {
            rings->state = 0xffff;
        }
        rings->frame++;
    }
}

/* WHAT IT DOES: Draws one ring of light that spreads from a target.
 * HOW: It turns and grows by a twentieth of its first size a frame. Its colour goes round
 *      through a list of four, 5 frames for each. From frame 22 on the colour is held and fades
 *      to black; it ends after 29 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BDFFC ff7 RunHadesTargetRing */
void RunHadesTargetRing(void)
{
    int drawMatrixNow[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    ShownEffectTask *task;
    int following;
    ModelDrawWork *drawing;
    int myColourIndex;
    int remainder;
    s16 myTurnAngles[2];
    s16 turnZ;
    int scaleX;
    int curScaleY;
    int theScaleZ;
    int unusedUsed;
    int progress;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    myTurnAngles[0] = 0;
    myTurnAngles[1] = task->stepY;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)myTurnAngles, (PsxTurnMatrix *)drawMatrixNow);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    theScaleZ = task->valueC;
    curScaleY = theScaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)drawMatrixNow, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)drawMatrixNow, (PsxMatrixNode *)drawMatrixNow);
    PsxSetRotMatrix((PsxTurnMatrix *)drawMatrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)drawMatrixNow);
    UpdateGteMatrices();
    drawing = (ModelDrawWork *)GetScratchpad(0);
    drawing->model = (int *)hadesRingModel;
    drawing->orderingTable = battleOrderingTable + 112;
    drawing->depthShift = 12;
    drawing->packet = (int)GetPrimitiveBuffer();
    if (task->frame < 22) {
        remainder = task->frame % task->stepD;
        myColourIndex = task->valueD;
        following = myColourIndex + 1;
        if (following >= 4) {
            following = 0;
        }
        progress = 0x1000 / task->stepD * remainder;
        drawing->ringColour = hadesRingColours[myColourIndex];
        drawing->nextRingColour = hadesRingColours[following];
        if (remainder == task->stepD - 1 && !battlePaused) {
            task->valueD++;
            if (task->valueD >= 4) {
                task->valueD = 0;
            }
        }
    } else {
        remainder = 22 % task->stepD;
        myColourIndex = task->valueD;
        following = myColourIndex + 1;
        if (following >= 4) {
            following = 0;
        }
        progress = 0x1000 / task->stepD * remainder;
        drawing->ringColour = hadesRingColours[myColourIndex];
        drawing->nextRingColour = hadesRingColours[following];
        PsxSetFarColour(*(u8 *)((char *)drawing + 312), *(u8 *)((char *)drawing + 313), *(u8 *)((char *)drawing + 314));
        PsxDpqColour((ColourBytes *)((int)drawing + 308), progress, (ColourBytes *)((int)drawing + 308));
        *(u8 *)((char *)drawing + 314) = 0;
        *(u8 *)((char *)drawing + 313) = 0;
        *(u8 *)((char *)drawing + 312) = 0;
        progress = (task->frame - 22) * 682;
    }
    battlePacketPointer = DrawHadesRing(drawing, progress);
    if (task->frame >= 28) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepY += task->valueB;
        task->valueC += task->stepC;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the model of a ring of light.
 * HOW: The corners stand behind the size word of the model, then three words that are passed
 *      over, then the quads.
 * Entry: the drawing state and how far the colour has gone to the next one.
 * Exit: the place for the next packet. */
/* @implements 0x004BE313 ff7 DrawHadesRing */
PsxTexturedPacket *DrawHadesRing(ModelDrawWork *drawing, int blend)
{
    int corners;
    int *faces;

    corners = (int)drawing->model + 4;
    faces = (int *)(corners + *drawing->model);
    drawing->textureBits = *faces & ~0xffff;
    faces += 3;
    faces = DrawHadesRingQuads((HadesRingWork *)drawing, corners, faces, blend);
    return (PsxTexturedPacket *)drawing->packet;
}

/* WHAT IT DOES: Draws the shaded quads of a ring of light.
 * HOW: Each corner has a light level: 0 is black, otherwise the ring's colour is taken down to
 *      that level and then towards the next colour. Quads that face away are left out; the
 *      flags of the projection are not looked at.
 * Entry: the drawing state, the corners, the list and how far the colour has gone to the next
 *        one.
 * Exit: the end of the list; the packet pointer in the state is advanced. */
/* @implements 0x004BE36F ff7 DrawHadesRingQuads */
int *DrawHadesRingQuads(HadesRingWork *drawing, int corners, int *list, int blend)
{
    int curQuadCount;
    int myDarkness;
    int ownLevel;
    int index;
    PsxShadedQuad *quadPacket;
    HadesRingQuad *quadData;
    int shift;

    curQuadCount = *list;
    shift = 14 - drawing->depthShift;
    quadData = (HadesRingQuad *)((int)list + 4);
    quadPacket = drawing->packet;
    for (index = 0; index < curQuadCount; index++, quadData++) {
        *(Block8 *)((char *)drawing + 40) = *(Block8 *)((char *)corners + quadData->corner0);
        *(Block8 *)((char *)drawing + 48) = *(Block8 *)((char *)corners + quadData->corner1);
        *(Block8 *)((char *)drawing + 56) = *(Block8 *)((char *)corners + quadData->corner2);
        *(Block8 *)((char *)drawing + 64) = *(Block8 *)((char *)corners + quadData->corner3);
        GteLoadVertices((ScratchCorners *)((int)drawing + 40), (TracedPoint *)((int)drawing + 48), (TracedPoint *)((int)drawing + 56));
        GteTransformTriangle();
        GteStoreFacing((int *)((int)drawing + 20));
        if (drawing->facing) {
            GteLoadVertex3((ScratchCorners *)((int)drawing + 64));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)drawing + 28));
            ownLevel = quadData->light0 & 0xff;
            if (ownLevel) {
                myDarkness = 0x1000 - ownLevel * 32;
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)((int)drawing + 308), myDarkness, (ColourBytes *)((int)drawing + 176));
                PsxSetFarColour(drawing->nextRed, drawing->nextGreen, drawing->nextBlue);
                PsxDpqColour((ColourBytes *)((int)drawing + 176), blend, (ColourBytes *)((int)quadPacket + 4));
            } else {
                quadPacket->colour0 = 0;
            }
            ownLevel = quadData->light1 & 0xff;
            if (ownLevel) {
                myDarkness = 0x1000 - ownLevel * 32;
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)((int)drawing + 308), myDarkness, (ColourBytes *)((int)drawing + 176));
                PsxSetFarColour(drawing->nextRed, drawing->nextGreen, drawing->nextBlue);
                PsxDpqColour((ColourBytes *)((int)drawing + 176), blend, (ColourBytes *)((int)quadPacket + 12));
            } else {
                quadPacket->colour1 = 0;
            }
            ownLevel = quadData->light2 & 0xff;
            if (ownLevel) {
                myDarkness = 0x1000 - ownLevel * 32;
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)((int)drawing + 308), myDarkness, (ColourBytes *)((int)drawing + 176));
                PsxSetFarColour(drawing->nextRed, drawing->nextGreen, drawing->nextBlue);
                PsxDpqColour((ColourBytes *)((int)drawing + 176), blend, (ColourBytes *)((int)quadPacket + 20));
            } else {
                quadPacket->colour2 = 0;
            }
            ownLevel = quadData->light3 & 0xff;
            if (ownLevel) {
                myDarkness = 0x1000 - ownLevel * 32;
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)((int)drawing + 308), myDarkness, (ColourBytes *)((int)drawing + 176));
                PsxSetFarColour(drawing->nextRed, drawing->nextGreen, drawing->nextBlue);
                PsxDpqColour((ColourBytes *)((int)drawing + 176), blend, (ColourBytes *)((int)quadPacket + 28));
            } else {
                quadPacket->colour3 = 0;
            }
            quadPacket->tag = quadPacket->tag & 0xffffff | 0x8000000;
            *(u8 *)((char *)quadPacket + 7) = 58;
            DrawPsxPrimitive((PsxPacket *)quadPacket);
        }
    }
    drawing->packet = quadPacket;
    return (int *)quadData;
}

/* WHAT IT DOES: Shows on every target that Hades has hit it.
 * HOW: Waits until frame 42.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004BE77C ff7 ShowHadesHits */
void ShowHadesHits(void)
{
    EffectTask *waiter;
    int slot;

    if (battlePaused) {
    } else {
        waiter = &effectTasks[currentEffectTask];
        if (waiter->frame == 42) {
            for (slot = 0; slot < 10; slot++) {
                if (hadesTargets & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
            waiter->state = 0xffff;
        }
        waiter->frame++;
    }
}
