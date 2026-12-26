#include "game.h"

/* WHAT IT DOES: Loads the models, sprites and sounds of Shiva's summon.
 * HOW: Loads the set of drawings from the folder SUMMON/SIVA, with keep kind 0, unless it is
 *      there already or the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the set is noted. */
/* @implements 0x0058E2E0 ff7 LoadShivaDrawings */
void LoadShivaDrawings(void)
{
    int entryCount;
    int pathBuffer[50];
    int pool;
    int optionWords[3];
    TextureSetOptions *options;
    void *tableHeld;

    if (battleResources && !shivaDrawings) {
        entryCount = 14;
        tableHeld = shivaDrawingFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("SUMMON/SIVA", pathBuffer);
        LoadDrawingSet((void *)entryCount, tableHeld, options, (int *)&shivaDrawings, (void *)pool);
        LoadSoundSets(shivaSoundSets);
    }
}

/* WHAT IT DOES: Starts the summon Shiva.
 * HOW: Loads the drawings, sets all turns, places and counters of the scene to 0, puts Shiva
 *      3000 above the ground and starts the scene.
 * Entry: the mask of the targets, the slot of the attacker.
 * Exit: 0. */
/* @implements 0x0058E381 ff7 StartShivaSummon */
int StartShivaSummon(int targetMask, int attacker)
{
    LoadShivaDrawings();
    shivaSceneTurnZ = 0;
    shivaSceneTurnY = shivaSceneTurnZ;
    shivaSceneTurnX = shivaSceneTurnY;
    shivaNoSpeedZ = 0;
    shivaNoSpeedY = shivaNoSpeedZ;
    shivaNoSpeedX = shivaNoSpeedY;
    shivaPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    shivaGlitterDebt = 0;
    shivaSceneZ = 0;
    shivaSceneY = shivaSceneZ;
    shivaSceneX = shivaSceneY;
    shivaNextParticle = 0;
    shivaNextPuff = 0;
    shivaPlaceX = 0;
    shivaPlaceY = 0xf448;
    shivaPlaceZ = 0;
    StageShivaSummon(targetMask, attacker);
    return 0;
}

/* WHAT IT DOES: Picks the place of Shiva's summon and starts its tasks.
 * HOW: The scene stands 5000 behind the middle of the targets, seen from the attacker, and is
 *      turned by half a turn when the attacker is on the other side. Empties the lists of
 *      snowflakes and glitter, starts the tasks and one of two camera scripts at random, and
 *      hides a part of the stage.
 * Entry: the mask of the targets, the slot of the attacker.
 * Exit: nothing; the scene is running. */
/* @implements 0x0058E448 ff7 StageShivaSummon */
void StageShivaSummon(int targetMask, int attacker)
{
    int ownUnused[3];
    int targetsCentre;
    s16 centreZ;

    GetTargetsCentre(shivaTargetMask = targetMask, (PointWork *)&targetsCentre);
    if (centreZ < battleActorStates[attacker].z) {
        shivaSceneTurnY = 0x800;
        shivaSceneZ = centreZ + 0x1388;
    } else {
        shivaSceneZ = centreZ - 0x1388;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&shivaSceneTurnX, (PsxMatrix *)shivaSceneMatrix);
    ClearShivaSnow();
    StartEffectTask((int)MoveShivaTask);
    if (rand() & 0x100) {
        StartShivaCameraScript((int)shivaCameraScriptA, (int)shivaSceneMatrix, attacker);
    } else {
        StartShivaCameraScript((int)shivaCameraScriptB, (int)shivaSceneMatrix, attacker);
    }
    StartEffectTask((int)LeadShivaSummon);
    ClearShivaGlitter();
    StartEffectTask((int)RunShivaGlitterTask);
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera through Shiva's summon.
 * HOW: Gives the task the script, the matrix that turns the scene's own places into battle
 *      places, and the slot of the attacker.
 * Entry: the script, the matrix, the slot of the attacker.
 * Exit: nothing; the task is running. */
/* @implements 0x0058E53D ff7 StartShivaCameraScript */
void StartShivaCameraScript(int scriptArg, int sceneMatrix, int attacker)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunShivaCameraScript)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = attacker;
}

/* WHAT IT DOES: Task that moves the camera and the point it looks at through Shiva's summon,
 *      after a script.
 * HOW: The eye and the point looked at each have a track. Words are read until both tracks have
 *      frames left; bit 0x40 of a command picks the eye. Commands: 0 wait, 1 set the place, 2
 *      move in a straight line, 3 move so that the distance to the other point changes evenly,
 *      4 move with a constant change of speed so that the goal is reached, 5 move with a soft
 *      start or end, 6 follow an actor or one of its bones (actor 0 stands for the attacker), 7
 *      follow nothing, 8 set the distance of the projection, 9 leave the point alone for a
 *      time. Any other word ends the task. At last both places are turned by the scene's matrix
 *      and handed to the battle camera, with the followed actor's place added. While the battle
 *      is paused nothing is done.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the camera of the battle is set. */
/* @implements 0x0058E57D ff7 RunShivaCameraScript */
void RunShivaCameraScript(void)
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
            shivaCameraEyeFramesLeft = 0;
            shivaCameraTargetFramesLeft = 0;
            shivaCameraEyeActor = 0xffff;
            shivaCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!shivaCameraEyeFramesLeft || !shivaCameraTargetFramesLeft) {
            scriptWord = *cameraTask->script;
            cameraTask->script++;
            if (scriptWord & 0x40) {
                shivaCameraTrack = (ShivaCameraTrack *)&shivaCameraEyeCommand;
                shivaOtherCameraTrack = (ShivaCameraTrack *)&shivaCameraTargetCommand;
            } else {
                shivaCameraTrack = (ShivaCameraTrack *)&shivaCameraTargetCommand;
                shivaOtherCameraTrack = (ShivaCameraTrack *)&shivaCameraEyeCommand;
            }
            shivaCameraTrack->command = scriptWord & ~0xc0;
            switch ((u32)shivaCameraTrack->command) {
            case 0:
                shivaCameraTrack->framesLeft = ReadShivaCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                shivaCameraTrack->x = *cameraTask->script;
                cameraTask->script++;
                shivaCameraTrack->y = *cameraTask->script;
                cameraTask->script++;
                shivaCameraTrack->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                shivaCameraTrack->framesLeft = ReadShivaCameraFrames((int *)((int)cameraTask + 12));
                shivaCameraTrack->stepX = (*cameraTask->script - shivaCameraTrack->x) / shivaCameraTrack->framesLeft;
                cameraTask->script++;
                shivaCameraTrack->stepY = (*cameraTask->script - shivaCameraTrack->y) / shivaCameraTrack->framesLeft;
                cameraTask->script++;
                shivaCameraTrack->stepZ = (*cameraTask->script - shivaCameraTrack->z) / shivaCameraTrack->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                direction->x = shivaOtherCameraTrack->x - shivaCameraTrack->x;
                direction->y = shivaOtherCameraTrack->y - shivaCameraTrack->y;
                direction->z = shivaOtherCameraTrack->z - shivaCameraTrack->z;
                shivaCameraTrack->progress = PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
                *(Block8 *)((char *)shivaCameraTrack + 24) = *(Block8 *)((char *)shivaCameraTrack + 16);
                shivaCameraTrack->framesLeft = ReadShivaCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script;
                cameraTask->script++;
                direction->y = *cameraTask->script;
                cameraTask->script++;
                direction->z = *cameraTask->script;
                cameraTask->script++;
                shivaCameraTrack->stepX = (direction->x - shivaCameraTrack->x) / shivaCameraTrack->framesLeft;
                shivaCameraTrack->stepY = (direction->y - shivaCameraTrack->y) / shivaCameraTrack->framesLeft;
                shivaCameraTrack->stepZ = (direction->z - shivaCameraTrack->z) / shivaCameraTrack->framesLeft;
                switch (shivaOtherCameraTrack->command) {
                case 2:
                    otherEnd->x = shivaOtherCameraTrack->x + shivaOtherCameraTrack->stepX * shivaOtherCameraTrack->framesLeft;
                    otherEnd->y = shivaOtherCameraTrack->y + shivaOtherCameraTrack->stepY * shivaOtherCameraTrack->framesLeft;
                    otherEnd->z = shivaOtherCameraTrack->z + shivaOtherCameraTrack->stepZ * shivaOtherCameraTrack->framesLeft;
                    break;
                default:
                    otherEnd->x = shivaOtherCameraTrack->x;
                    otherEnd->y = shivaOtherCameraTrack->y;
                    otherEnd->z = shivaOtherCameraTrack->z;
                }
                direction->x -= otherEnd->x;
                direction->y -= otherEnd->y;
                direction->z -= otherEnd->z;
                shivaCameraTrack->progressStep = (PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z) - shivaCameraTrack->progress) / shivaCameraTrack->framesLeft;
                break;
            case 4:
                shivaCameraTrack->framesLeft = ReadShivaCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script - shivaCameraTrack->x;
                cameraTask->script++;
                direction->y = *cameraTask->script - shivaCameraTrack->y;
                cameraTask->script++;
                direction->z = *cameraTask->script - shivaCameraTrack->z;
                cameraTask->script++;
                shivaCameraTrack->baseX = (direction->x - shivaCameraTrack->stepX * shivaCameraTrack->framesLeft) * 2 / (shivaCameraTrack->framesLeft * shivaCameraTrack->framesLeft);
                shivaCameraTrack->baseY = (direction->y - shivaCameraTrack->stepY * shivaCameraTrack->framesLeft) * 2 / (shivaCameraTrack->framesLeft * shivaCameraTrack->framesLeft);
                shivaCameraTrack->baseZ = (direction->z - shivaCameraTrack->stepZ * shivaCameraTrack->framesLeft) * 2 / (shivaCameraTrack->framesLeft * shivaCameraTrack->framesLeft);
                break;
            case 5:
                shivaCameraTrack->framesLeft = ReadShivaCameraFrames((int *)((int)cameraTask + 12));
                shivaCameraTrack->easing = *cameraTask->script;
                cameraTask->script++;
                shivaCameraTrack->progress = 0;
                shivaCameraTrack->progressStep = 0x1000 / shivaCameraTrack->framesLeft;
                shivaCameraTrack->baseX = shivaCameraTrack->x;
                shivaCameraTrack->baseY = shivaCameraTrack->y;
                shivaCameraTrack->baseZ = shivaCameraTrack->z;
                shivaCameraTrack->stepX = *cameraTask->script - shivaCameraTrack->x;
                cameraTask->script++;
                shivaCameraTrack->stepY = *cameraTask->script - shivaCameraTrack->y;
                cameraTask->script++;
                shivaCameraTrack->stepZ = *cameraTask->script - shivaCameraTrack->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(shivaCameraTrack->actor = *cameraTask->script++)) {
                    shivaCameraTrack->actor = cameraTask->actorOrPage;
                }
                shivaCameraTrack->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                shivaCameraTrack->actor = 0xffff;
                break;
            case 9:
                shivaCameraTrack->framesLeft = ReadShivaCameraFrames((int *)((int)cameraTask + 12));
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
        shivaCameraTrack = (ShivaCameraTrack *)&shivaCameraEyeCommand;
        shivaOtherCameraTrack = (ShivaCameraTrack *)&shivaCameraTargetCommand;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch ((u32)shivaCameraTrack->command) {
            case 0:
                break;
            case 4:
                shivaCameraTrack->stepX += shivaCameraTrack->baseX;
                shivaCameraTrack->stepY += shivaCameraTrack->baseY;
                shivaCameraTrack->stepZ += shivaCameraTrack->baseZ;
            case 2:
                shivaCameraTrack->x += shivaCameraTrack->stepX;
                shivaCameraTrack->y += shivaCameraTrack->stepY;
                shivaCameraTrack->z += shivaCameraTrack->stepZ;
                break;
            case 3:
                shivaCameraTrack->baseX += shivaCameraTrack->stepX;
                shivaCameraTrack->baseY += shivaCameraTrack->stepY;
                shivaCameraTrack->baseZ += shivaCameraTrack->stepZ;
                shivaCameraTrack->progress += shivaCameraTrack->progressStep;
                turned->x = shivaOtherCameraTrack->x - shivaCameraTrack->baseX;
                turned->y = shivaOtherCameraTrack->y - shivaCameraTrack->baseY;
                turned->z = shivaOtherCameraTrack->z - shivaCameraTrack->baseZ;
                PsxVectorNormalS(turned, direction);
                shivaCameraTrack->x = shivaOtherCameraTrack->x - (direction->x * shivaCameraTrack->progress >> 12);
                shivaCameraTrack->y = shivaOtherCameraTrack->y - (direction->y * shivaCameraTrack->progress >> 12);
                shivaCameraTrack->z = shivaOtherCameraTrack->z - (direction->z * shivaCameraTrack->progress >> 12);
                break;
            case 5:
                shivaCameraTrack->progress += shivaCameraTrack->progressStep;
                progress = shivaCameraTrack->progress;
                progress = EaseShivaProgress(progress, shivaCameraTrack->easing);
                shivaCameraTrack->x = shivaCameraTrack->baseX + (shivaCameraTrack->stepX * progress >> 12);
                shivaCameraTrack->y = shivaCameraTrack->baseY + (shivaCameraTrack->stepY * progress >> 12);
                shivaCameraTrack->z = shivaCameraTrack->baseZ + (shivaCameraTrack->stepZ * progress >> 12);
            }
            shivaCameraTrack->framesLeft--;
            shivaCameraTrack = (ShivaCameraTrack *)&shivaCameraTargetCommand;
            shivaOtherCameraTrack = (ShivaCameraTrack *)&shivaCameraEyeCommand;
        }
    }
    if (!battlePaused) {
        if (cameraTask->parentMatrix) {
            if (shivaCameraEyeCommand != 9) {
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                if (shivaCameraEyeActor == -1) {
                    PsxRotTrans((EffectScratchVector *)&shivaCameraEyeX, turned, &flag);
                    cameraEyeX = turned->x;
                    cameraEyeY = turned->y;
                    cameraEyeZ = turned->z;
                } else {
                    PsxApplyRotMatrix((EffectScratchVector *)&shivaCameraEyeX, turned);
                    if (shivaCameraEyeBone != -1) {
                        GetActorBonePosition(shivaCameraEyeActor, shivaCameraEyeBone, (PointWork *)direction);
                    } else {
                        direction->x = battleActorStates[shivaCameraEyeActor].x;
                        direction->y = battleActorStates[shivaCameraEyeActor].y;
                        direction->z = battleActorStates[shivaCameraEyeActor].z;
                    }
                    cameraEyeX = turned->x + direction->x;
                    cameraEyeY = turned->y + direction->y;
                    cameraEyeZ = turned->z + direction->z;
                    PsxSetRotMatrix(cameraTask->parentMatrix);
                    PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                }
            }
            if (shivaCameraTargetCommand != 9) {
                if (shivaCameraTargetActor == -1) {
                    PsxRotTrans((EffectScratchVector *)&shivaCameraTargetX, turned, &flag);
                    cameraTargetX = turned->x;
                    cameraTargetY = turned->y;
                    cameraTargetZ = turned->z;
                } else {
                    PsxApplyRotMatrix((EffectScratchVector *)&shivaCameraTargetX, turned);
                    if (shivaCameraTargetBone != -1) {
                        GetActorBonePosition(shivaCameraTargetActor, shivaCameraTargetBone, (PointWork *)direction);
                    } else {
                        direction->x = battleActorStates[shivaCameraTargetActor].x;
                        direction->y = battleActorStates[shivaCameraTargetActor].y;
                        direction->z = battleActorStates[shivaCameraTargetActor].z;
                    }
                    cameraTargetX = turned->x + direction->x;
                    cameraTargetY = turned->y + direction->y;
                    cameraTargetZ = turned->z + direction->z;
                }
            }
        } else {
            if (shivaCameraEyeCommand != 9) {
                *(int *)&cameraEyeX = shivaCameraEyeX;
                *(int *)&cameraEyeZ = shivaCameraEyeZ;
            }
            if (shivaCameraTargetCommand != 9) {
                *(int *)&cameraTargetX = shivaCameraTargetX;
                *(int *)&cameraTargetZ = shivaCameraTargetZ;
            }
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script of Shiva's summon.
 * HOW: A word below 0 is not the number itself but picks one of the values kept for the script.
 *      Nothing sets those values.
 * Entry: the address of the script pointer, which moves on by one word.
 * Exit: the number of frames. */
/* @implements 0x0058F4D3 ff7 ReadShivaCameraFrames */
s16 ReadShivaCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = shivaCameraScriptValues[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress so that a movement of Shiva's summon ends or starts
 *      softly.
 * HOW: Puts the progress through a quarter of a sine as often as the high byte of the strength
 *      says, and mixes the result with the even progress by the low byte. Above 0 the movement
 *      slows down at its end, below 0 it starts slowly.
 * Entry: the progress, 0x1000 being the whole; the strength.
 * Exit: the new progress. */
/* @implements 0x0058F50D ff7 EaseShivaProgress */
int EaseShivaProgress(int progress, int strength)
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

/* WHAT IT DOES: Empties the list of 200 snowflakes.
 * HOW: A flake without frames left is a free place.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0058F5EC ff7 ClearShivaSnow */
void ClearShivaSnow(void)
{
    int i;

    for (i = 0; i < 200; i++) {
        shivaSnowflakes[i].framesLeft = 0;
    }
}

/* WHAT IT DOES: Empties the list of 500 sparks of glitter.
 * HOW: A spark without a routine is a free place.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0058F620 ff7 ClearShivaGlitter */
void ClearShivaGlitter(void)
{
    int i;

    for (i = 0; i < 500; i++) {
        shivaGlitterRoutines[i] = 0;
    }
}

/* WHAT IT DOES: Task that calls the routine of every spark of glitter and frees the places of
 *      those that are done.
 * HOW: Goes through all 500 places. It ends when no spark is left and it is the only effect
 *      task still running.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the sparks are drawn. */
/* @implements 0x0058F653 ff7 RunShivaGlitterTask */
void RunShivaGlitterTask(void)
{
    int spark;
    s16 *taskState;
    int sparksLeft;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    sparksLeft = 0;
    for (spark = 0; spark < 500; spark++) {
        if (shivaGlitterRoutines[spark]) {
            ((int (*)(int))shivaGlitterRoutines[spark])(spark * 12 + (int)&shivaGlitterSparks[0].state);
            if (shivaGlitterSparks[spark].state == -1) {
                shivaGlitterRoutines[spark] = 0;
            } else {
                sparksLeft++;
            }
        }
    }
    if (!sparksLeft && effectTaskCount <= 1) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Task that leads Shiva's summon: it starts every part of the scene at its time.
 * HOW: Works out in every frame where the cold gathers, a point before bone 47 of the creature.
 *      Frames 0 to 4: the stage grows half dark. Frame 5: snow and the light on the ground.
 *      Frame 85: a sound. Frame 110: the snow is drawn to bone 48 and swirls round it. Frame
 *      120: the cold gathers. Frame 170: the breath of ice, with a wind that drives the snow to
 *      the targets. Frame 200: blocks of ice and smoke. Frame 235: every target is hit. Frame
 *      255: the stage gets its light back and the sounds are freed. It stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the parts of the scene are started. */
/* @implements 0x0058F6FE ff7 LeadShivaSummon */
void LeadShivaSummon(void)
{
    int summon;
    EffectTask *part;
    int slot;
    int thisUnused[3];
    EffectTask *oneScene;
    int unused[9];
    int time;

    oneScene = &effectTasks[currentEffectTask];
    summon = (int)summonActor;
    if (!(shivaColdScratchSet & 1)) {
        shivaColdScratchSet |= 1;
        shivaColdScratch = (ShivaColdScratch *)GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, shivaSceneMatrix, (PsxMatrixNode *)shivaToCamera);
    GetActorBoneMatrix(3, 47, (PsxTurnMatrix *)(summon + 0xb00));
    MakeMatrixRelative((PsxTurnMatrix *)shivaToCamera, (PsxTurnMatrix *)(summon + 0xb00), (PsxTurnMatrix *)((int)shivaColdScratch + 8));
    PsxApplyMatrixSV((PsxMatrix *)((int)shivaColdScratch + 8), (EffectScratchVector *)shivaColdPoint, (PointWork *)shivaColdScratch);
    shivaColdX = shivaColdScratch->x + shivaColdScratch->boneX;
    shivaColdY = shivaColdScratch->y + shivaColdScratch->boneY;
    shivaColdZ = shivaColdScratch->z + shivaColdScratch->boneZ;
    if (battlePaused) {
    } else {
        time = oneScene->frame;
        if (time < 5) {
            FadeStageBrightness(0x800, 5);
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
        } else {
            time -= 5;
            if (time < 30) {
                if (!time) {
                    SetShivaSnowForces((PointWork *)shivaFallForces);
                    StartEffectTask((int)MakeShivaSnowTask);
                    part = &effectTasks[StartEffectTask((int)DrawShivaSpotlightTask)];
                    part->x = 0;
                    part->y = 0;
                    part->z = 0;
                }
                if (!time) {
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                time -= 30;
                if (time < 30) {
                } else {
                    time -= 30;
                    if (time < 20) {
                    } else {
                        time -= 20;
                        if (time < 25) {
                            if (!time) {
                                PlayEffectSound(33, 64, 1);
                            }
                        } else {
                            time -= 25;
                            if (time < 10) {
                                if (!time) {
                                    SetShivaSnowForces((PointWork *)shivaSwirlForces);
                                    StartEffectTask((int)CentreShivaSwirlTask);
                                }
                            } else {
                                time -= 10;
                                if (time < 0) {
                                } else {
                                    time = time;
                                    if (time < 50) {
                                        if (!time) {
                                            part = &effectTasks[StartEffectTask((int)GatherShivaColdTask)];
                                        }
                                    } else {
                                        time -= 50;
                                        if (time < 30) {
                                            if (!time) {
                                                SetShivaSnowForces((PointWork *)shivaBreathForces);
                                                part = &effectTasks[StartEffectTask((int)BreatheShivaIceTask)];
                                            }
                                            if (!time) {
                                                PlayEffectSound(34, 64, 2);
                                                UnloadSoundEffect(612, 0);
                                                UnloadSoundEffect(613, 0);
                                                UnloadSoundEffect(614, 0);
                                            }
                                        } else {
                                            time -= 30;
                                            if (time < 35) {
                                                if (!time) {
                                                    part = &effectTasks[StartEffectTask((int)StartShivaIceBlocksTask)];
                                                    part = &effectTasks[StartEffectTask((int)SpreadShivaSmokeTask)];
                                                }
                                                if (!time) {
                                                    PlayEffectSound(34, 64, 3);
                                                    UnloadSoundEffect(615, 1);
                                                    UnloadSoundEffect(616, 1);
                                                }
                                            } else {
                                                time -= 35;
                                                if (time < 20) {
                                                    if (!time) {
                                                        for (slot = 0; slot < 10; slot++) {
                                                            if (shivaTargetMask & 1 << slot) {
                                                                ShowTargetHit(slot);
                                                            }
                                                        }
                                                    }
                                                } else {
                                                    FadeStageBrightness(0, 4);
                                                    stageHideFlags = 0;
                                                    oneScene->state = 0xffff;
                                                    UnloadSoundEffect(617, 2);
                                                    UnloadSoundEffect(618, 2);
                                                    UnloadSoundEffect(619, 2);
                                                    UnloadSoundEffect(620, 3);
                                                    UnloadSoundEffect(621, 3);
                                                    UnloadSoundEffect(622, 3);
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
        oneScene->frame++;
    }
}

/* WHAT IT DOES: Sets the list of forces that move the snow.
 * HOW: Notes the address; the list is read anew for every flake.
 * Entry: the list of forces, 20 bytes each, ended by the kind -1.
 * Exit: nothing; the list is set. */
/* @implements 0x0058FB7E ff7 SetShivaSnowForces */
void SetShivaSnowForces(PointWork *forces)
{
    shivaSnowForces = forces;
}

/* WHAT IT DOES: Task that lets the snow fall in Shiva's summon.
 * HOW: For 165 frames one flake a frame starts 5000 above the ground, at a random place, and
 *      lives 100 frames. In the last 60 of them five bright dots a frame are added all around,
 *      which live 20 frames. Afterwards it only moves and draws the flakes, and ends when none
 *      is left.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the snow is drawn. */
/* @implements 0x0058FB8B ff7 MakeShivaSnowTask */
void MakeShivaSnowTask(void)
{
    int i;
    ShivaSnowflake *flakePointer;
    int spare;
    EffectTask *taskUsed;
    int unused;

    taskUsed = &effectTasks[currentEffectTask];
    if (!(shivaSnowScratchSet & 1)) {
        shivaSnowScratchSet |= 1;
        shivaSnowScratch = GetScratchpad(0);
    }
    if (!battlePaused) {
        if (taskUsed->frame < 165) {
            for (i = 0; i < 1; i++) {
                shivaSnowScratch->corner0X = rand() % 0x1770 - 0xbb8;
                shivaSnowScratch->corner0Y = 0xec78;
                shivaSnowScratch->corner0Z = rand() % 0x1770 - 0xbb8;
                flakePointer = AddShivaSnowflake(shivaSnowScratch, (int)&shivaNoSpeedX, 100);
                flakePointer->drawRoutine = (int)DrawShivaSnowflake;
            }
        }
        if (taskUsed->frame >= 105 && taskUsed->frame < 165) {
            for (i = 0; i < 5; i++) {
                shivaSnowScratch->corner0X = rand() % 0x2710 - 0x1388;
                shivaSnowScratch->corner0Y = rand() % 0x2710 - 0x1b58;
                shivaSnowScratch->corner0Z = rand() % 0x2710 - 0x1388;
                flakePointer = AddShivaSnowflake(shivaSnowScratch, (int)&shivaNoSpeedX, 20);
                flakePointer->drawRoutine = (int)DrawShivaSnowDot;
            }
        }
        taskUsed->frame++;
    }
    if (!DrawShivaSnow()) {
        taskUsed->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves and draws all snowflakes of Shiva's summon.
 * HOW: Lets the forces act on each flake, adds its speed, calls its drawing routine and takes a
 *      quarter off the speed. A flake that is farther than 20,000 away or below the ground is
 *      gone. While the battle is paused the flakes are only drawn, but one step ahead of their
 *      place.
 * Entry: nothing.
 * Exit: the number of flakes. */
/* @implements 0x0058FD4E ff7 DrawShivaSnow */
int DrawShivaSnow(void)
{
    int flakes;
    int notUsed;
    int nextScratchHeld;
    int i;
    ScratchCorners *place;
    int unused[2];

    flakes = 0;
    place = GetScratchpad(0);
    nextScratchHeld = (int)place + 8;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    for (i = 0; i < 200; i++) {
        if (shivaSnowflakes[i].framesLeft) {
            if (!battlePaused) {
                PushShivaSnowflake(&shivaSnowflakes[i]);
            }
            place->corner0X = shivaSnowflakes[i].x + shivaSnowflakes[i].speedX;
            place->corner0Y = shivaSnowflakes[i].y + shivaSnowflakes[i].speedY;
            place->corner0Z = shivaSnowflakes[i].z + shivaSnowflakes[i].speedZ;
            ((int (*)(int, int, int))shivaSnowflakes[i].drawRoutine)((int)place, i * 24 + (int)&shivaSnowflakes[0].x, shivaSnowflakes[i].framesLeft);
            if (!battlePaused) {
                *(Block8 *)((char *)shivaSnowflakes + i * 24 + 4) = *(Block8 *)place;
                shivaSnowflakes[i].speedX -= shivaSnowflakes[i].speedX >> 2;
                shivaSnowflakes[i].speedY -= shivaSnowflakes[i].speedY >> 2;
                shivaSnowflakes[i].speedZ -= shivaSnowflakes[i].speedZ >> 2;
                shivaSnowflakes[i].framesLeft--;
                if (shivaSnowflakes[i].x > 0x4e20 || (shivaSnowflakes[i].x < -0x4e20 || (shivaSnowflakes[i].z > 0x4e20 || (shivaSnowflakes[i].z < -0x4e20 || shivaSnowflakes[i].y > 0)))) {
                    shivaSnowflakes[i].framesLeft = 0;
                }
            }
            flakes++;
        }
    }
    return flakes;
}

/* WHAT IT DOES: Lets the forces of the scene act on the speed of one snowflake.
 * HOW: Goes through the list of forces; the flake's mask says which of the first ones count.
 *      Kind 1 blows out of a point into one half of space, weaker with the distance; 2 draws to
 *      a point; 3 pushes the same everywhere; 4 turns round an axis through a point. In kind 1
 *      long distances are halved until they fit; the counter of the halvings is never read.
 * Entry: the flake.
 * Exit: nothing; the speed of the flake is changed. */
/* @implements 0x0058FFCB ff7 PushShivaSnowflake */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void PushShivaSnowflake(ShivaSnowflake *flake)
{
    EffectScratchWork *way;
    int push;
    int force;
    EffectScratchVector *theDirection;
    int halvings;
    int thisDistance;
    ScaleWork *axis;

    theDirection = (EffectScratchVector *)GetScratchpad(0);
    way = (EffectScratchWork *)((int)theDirection + 8);
    axis = (ScaleWork *)((int)way + 16);
    force = 0;
    while (*(s16 *)((char *)shivaSnowForces + force * 20) != -1) {
        if (flake->forceMask & 1 << force) {
            switch (*(s16 *)((char *)shivaSnowForces + force * 20)) {
            case 0:
                break;
            case 1:
                way->x = flake->x - *(s16 *)((char *)shivaSnowForces + force * 20 + 4);
                way->y = flake->y - *(s16 *)((char *)shivaSnowForces + force * 20 + 6);
                way->z = flake->z - *(s16 *)((char *)shivaSnowForces + force * 20 + 8);
                while (abs(way->x) > 0x7fff || (abs(way->y) > 0x7fff || abs(way->z) > 0x7fff)) {
                    way->x /= 2;
                    way->y /= 2;
                    way->z /= 2;
                    halvings++;
                }
                thisDistance = PsxVectorNormalS(way, theDirection);
                if (thisDistance > 0) {
                    push = theDirection->x * *(s16 *)((char *)shivaSnowForces + force * 20 + 12) + theDirection->y * *(s16 *)((char *)shivaSnowForces + force * 20 + 14) + theDirection->z * *(s16 *)((char *)shivaSnowForces + force * 20 + 16);
                    if (push > 0) {
                        push = (push >> 8) / PsxSquareRoot0(thisDistance);
                        flake->speedX += (*(s16 *)((char *)shivaSnowForces + force * 20 + 12) + theDirection->x) * push >> 10;
                        flake->speedY += (*(s16 *)((char *)shivaSnowForces + force * 20 + 14) + theDirection->y) * push >> 10;
                        flake->speedZ += (*(s16 *)((char *)shivaSnowForces + force * 20 + 16) + theDirection->z) * push >> 10;
                    }
                }
                break;
            case 2:
                way->x = *(s16 *)((char *)shivaSnowForces + force * 20 + 4) - flake->x;
                way->y = *(s16 *)((char *)shivaSnowForces + force * 20 + 6) - flake->y;
                way->z = *(s16 *)((char *)shivaSnowForces + force * 20 + 8) - flake->z;
                PsxVectorNormalS(way, theDirection);
                flake->speedX += theDirection->x * *(s16 *)((char *)shivaSnowForces + force * 20 + 12) >> 12;
                flake->speedY += theDirection->y * *(s16 *)((char *)shivaSnowForces + force * 20 + 14) >> 12;
                flake->speedZ += theDirection->z * *(s16 *)((char *)shivaSnowForces + force * 20 + 16) >> 12;
                break;
            case 3:
                flake->speedX += *(s16 *)((char *)shivaSnowForces + force * 20 + 12);
                flake->speedY += *(s16 *)((char *)shivaSnowForces + force * 20 + 14);
                flake->speedZ += *(s16 *)((char *)shivaSnowForces + force * 20 + 16);
                break;
            case 4:
                way->x = *(s16 *)((char *)shivaSnowForces + force * 20 + 4) - flake->x;
                way->y = *(s16 *)((char *)shivaSnowForces + force * 20 + 6) - flake->y;
                way->z = *(s16 *)((char *)shivaSnowForces + force * 20 + 8) - flake->z;
                PsxVectorNormal(way, way);
                axis->scaleX = *(s16 *)((char *)shivaSnowForces + force * 20 + 12);
                axis->scaleY = *(s16 *)((char *)shivaSnowForces + force * 20 + 14);
                axis->scaleZ = *(s16 *)((char *)shivaSnowForces + force * 20 + 16);
                PsxOuterProduct12((ScaleWork *)way, axis, way);
                flake->speedX += way->x >> 4;
                flake->speedY += way->y >> 4;
                flake->speedZ += way->z >> 4;
            }
        }
        force++;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts a new flake in the list of snowflakes.
 * HOW: Takes the first of 200 places that has no frames left. All forces act on the flake. The
 *      caller sets the routine that draws it, even when there was no room.
 * Entry: the place, the speed, the number of frames it lives.
 * Exit: the flake, or 0 when there is no room. */
/* @implements 0x005904EC ff7 AddShivaSnowflake */
ShivaSnowflake *AddShivaSnowflake(ScratchCorners *place, int speed, s16 frames)
{
    int i;

    for (i = 0; i < 200; i++) {
        if (!shivaSnowflakes[i].framesLeft) {
            *(Block8 *)((char *)shivaSnowflakes + i * 24 + 4) = *(Block8 *)place;
            *(Block8 *)((char *)shivaSnowflakes + i * 24 + 12) = *(Block8 *)speed;
            shivaSnowflakes[i].forceMask = 0xffff;
            shivaSnowflakes[i].framesLeft = frames;
            return &shivaSnowflakes[i];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws one snowflake.
 * HOW: Always draws the same frame of its sprite, facing the camera.
 * Entry: the place of the flake.
 * Exit: nothing; the flake is drawn. */
/* @implements 0x00590585 ff7 DrawShivaSnowflake */
void DrawShivaSnowflake(EffectScratchVector *place)
{
    shivaSnowAnimation = GetSecondOfSet(11, shivaDrawings);
    shivaSnowTexture = GetSpriteOfSet(11, shivaDrawings);
    PlaceShivaBillboard(place, 0x1000, 0);
    shivaPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&shivaSnowAnimation, battleOrderingTable + 112, 12, shivaPacketPointer);
}

/* WHAT IT DOES: Sets the matrix for a picture of Shiva's scene that faces the camera.
 * HOW: Puts the size in the matrix, turns the point by the matrix from the scene to the camera
 *      and moves it along the line of sight by the given depth.
 * Entry: the point, the size (0x1000 is 1), the depth to add, 0 for none.
 * Exit: the address of the matrix, which is also set for the drawing. */
/* @implements 0x005905EC ff7 PlaceShivaBillboard */
int PlaceShivaBillboard(EffectScratchVector *point, s16 size, int depth)
{
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int unusedFlag;

    shivaBillboardScaleZ = size;
    shivaBillboardScaleY = shivaBillboardScaleZ;
    shivaBillboardScaleX = shivaBillboardScaleY;
    PsxSetRotMatrix((PsxTurnMatrix *)shivaToCamera);
    PsxSetTransMatrix((PsxMatrixNode *)shivaToCamera);
    PsxRotTrans(point, (EffectScratchWork *)&shivaBillboardX, &unusedFlag);
    if (depth) {
        PsxVectorNormal((EffectScratchWork *)&shivaBillboardX, (EffectScratchWork *)&directionX);
        shivaBillboardX += directionX * depth >> 12;
        shivaBillboardY += directionY * depth >> 12;
        shivaBillboardZ += oneSightZ * depth >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&shivaBillboardScaleX);
    PsxSetTransMatrix((PsxMatrixNode *)&shivaBillboardScaleX);
    return (int)&shivaBillboardScaleX;
}

/* WHAT IT DOES: Draws one of the small bright dots among the snow.
 * HOW: Draws a grey square of 2 by 2 pixels that is added to the picture and grows brighter
 *      with its age.
 * Entry: the place, the place of the last frame, which is not used, the frames left.
 * Exit: nothing; the dot is drawn. */
/* @implements 0x005906C7 ff7 DrawShivaSnowDot */
void DrawShivaSnowDot(ScratchCorners *place, int lastPlace, int framesLeft)
{
    PsxTexturedPacket *packet;
    int depth;
    int transformFlag;
    int oneGrey;
    int screen;

    packet = shivaPacketPointer;
    PsxSetRotMatrix((PsxTurnMatrix *)shivaToCamera);
    PsxSetTransMatrix((PsxMatrixNode *)shivaToCamera);
    UpdateGteMatrices();
    depth = PsxTransformCorner0(place, (int)&screen, &transformFlag);
    if (!(transformFlag & 0x60000)) {
        packet->tag = 0x3000000;
        oneGrey = (20 - framesLeft) * 8 + 20;
        oneGrey = oneGrey | oneGrey * 256 | oneGrey << 16;
        packet->colour = oneGrey | 0x62000000;
        packet->uv0 = 0x20002;
        SetPrimitiveDepth(0.0f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)packet);
    }
}

/* WHAT IT DOES: Task that draws the light on the ground below Shiva.
 * HOW: The model comes out of the dark in 30 frames, stays for 50 and goes in 20. It is three
 *      times its size and faces the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the light is drawn. */
/* @implements 0x00590781 ff7 DrawShivaSpotlightTask */
void DrawShivaSpotlightTask(void)
{
    int theProgress;
    EffectTask *task;
    int time;

    task = &effectTasks[currentEffectTask];
    shivaSpotlightModel = GetDrawingOfSet(6, shivaDrawings);
    time = task->frame;
    if (time < 30) {
        theProgress = (time << 12) / 30;
        shivaSpotlightFade = 0x1000 - theProgress;
    } else {
        time -= 30;
        if (time < 50) {
            shivaSpotlightFade = 0;
        } else {
            time -= 50;
            if (time < 20) {
                theProgress = (time << 12) / 20;
                shivaSpotlightFade = theProgress;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    PlaceShivaBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 500);
    PsxSetFarColour(0, 0, 0);
    shivaPacketPointer = DrawEffectModel((ModelDrawRequest *)&shivaSpotlightModel, battleOrderingTable + 0x4084, 0, shivaPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Task that lets the cold gather before Shiva.
 * HOW: Starts the growing ball in the first frame and a shrinking shell with a random turn
 *      every fourth frame, for 40 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005908A1 ff7 GatherShivaColdTask */
void GatherShivaColdTask(void)
{
    MovingEffectTask *newTask;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawShivaColdBallTask)];
            newTask->x = 0;
            newTask->y = 0xf448;
            newTask->z = 1000;
        }
        if (!(task->frame % 4)) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawShivaColdShellTask)];
            newTask->x = shivaColdX;
            newTask->y = shivaColdY;
            newTask->z = shivaColdZ;
            newTask->stepX = rand() & 0xfff;
            newTask->stepY = rand() & 0xfff;
            newTask->stepZ = rand() & 0xfff;
        }
        task->frame++;
        if (task->frame >= 40) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that draws the ball of cold before Shiva.
 * HOW: It grows for 50 frames to three quarters of its size, then to four times its size within
 *      15 frames, fast at first, while it fades.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ball is drawn. */
/* @implements 0x005909C4 ff7 DrawShivaColdBallTask */
void DrawShivaColdBallTask(void)
{
    int theProgress;
    EffectTask *task;
    int time;
    int size;

    task = &effectTasks[currentEffectTask];
    shivaColdBallModel = GetDrawingOfSet(7, shivaDrawings);
    time = task->frame;
    if (time < 50) {
        theProgress = (time << 12) / 50;
        size = (theProgress * 0xb80 >> 12) + 128;
        shivaColdBallFade = 0;
    } else {
        time -= 50;
        if (time < 15) {
            theProgress = (time << 12) / 15;
            shivaColdBallFade = theProgress;
            theProgress = EaseShivaProgress(theProgress, 960);
            size = (theProgress * 0x3400 >> 12) + 0xc00;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PlaceShivaBillboard((EffectScratchVector *)&shivaColdX, size, -500);
    PsxSetFarColour(0, 0, 0);
    shivaPacketPointer = DrawEffectModel((ModelDrawRequest *)&shivaColdBallModel, battleOrderingTable + 112, 12, shivaPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Task that draws one shell that shrinks into the ball of cold.
 * HOW: Shrinks in 10 frames from three times its size to nothing and comes out of the dark in
 *      the first eight. It follows the ball.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the shell is drawn. */
/* @implements 0x00590AFE ff7 DrawShivaColdShellTask */
void DrawShivaColdShellTask(void)
{
    int part;
    EffectTask *shell;
    int time;

    shell = &effectTasks[currentEffectTask];
    if (!(shivaChargeScratchSet & 1)) {
        shivaChargeScratchSet |= 1;
        shivaChargeScratch = (ScaleWork *)GetScratchpad(0);
    }
    shivaColdShellModel = GetDrawingOfSet(8, shivaDrawings);
    time = shell->frame;
    if (time < 8) {
        part = (time << 12) / 8;
        shivaColdShellFade = 0x1000 - part;
    } else {
        time -= 8;
        if (time < 2) {
            shivaColdShellFade = 0;
        } else {
            shell->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)shell + 12), (PsxMatrix *)((int)shivaChargeScratch + 16));
    shivaChargeScratch->transX = shivaColdX;
    shivaChargeScratch->transY = shivaColdY;
    shivaChargeScratch->transZ = shivaColdZ;
    part = (shell->frame << 12) / 10;
    shivaChargeScratch->scaleZ = (part * -0x3000 >> 12) + 0x3000;
    shivaChargeScratch->scaleY = shivaChargeScratch->scaleZ;
    shivaChargeScratch->scaleX = shivaChargeScratch->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)shivaChargeScratch + 16), shivaChargeScratch);
    PsxCompMatrix((PsxMatrix *)shivaToCamera, (char *)((int)shivaChargeScratch + 16), (PsxMatrixNode *)((int)shivaChargeScratch + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)shivaChargeScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)shivaChargeScratch + 16));
    PsxSetFarColour(0, 0, 0);
    shivaPacketPointer = DrawEffectModel((ModelDrawRequest *)&shivaColdShellModel, battleOrderingTable + 112, 12, shivaPacketPointer);
    if (!battlePaused) {
        shell->frame++;
    }
}

/* WHAT IT DOES: Task that sends out the particles of Shiva's breath of ice.
 * HOW: Starts four particles a frame for 30 frames, each in a random direction up to an eighth
 *      of a turn away from the z axis, with a random speed and size. The matrices for the
 *      directions are used in turn, sixty in all. The branches of if (0) are left out by the
 *      compiler; they hold fixed values in place of the random ones.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the particles are started. */
/* @implements 0x00590CFA ff7 BreatheShivaIceTask */
void BreatheShivaIceTask(void)
{
    int ownSize;
    int speedUsed;
    int tilt;
    ShardEffectTask *particle;
    int amount;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    if (!(shivaBreathScratchSet & 1)) {
        shivaBreathScratchSet |= 1;
        shivaBreathScratch = (EffectScratchVector *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    amount = (oneTask->frame * 0x400 & 0xff) + 0x400;
    while (amount >= 256) {
        particle = (ShardEffectTask *)&effectTasks[StartEffectTask((int)DrawShivaBreathParticleTask)];
        particle->x = 0;
        particle->y = 0xf448;
        particle->z = 1000;
        shivaBreathScratch->x = rand() & 0xfff;
        shivaBreathScratch->y = 0x400;
        if (0) {
            tilt = 512;
        } else {
            tilt = rand() % 0x400 - 512;
        }
        shivaBreathScratch->z = tilt;
        PsxRotMatrixYXZ(shivaBreathScratch, (PsxMatrix *)((int)shivaBreathScratch + 8));
        if (0) {
            speedUsed = 0x7d0;
        } else {
            speedUsed = rand() % 500 + 0x5dc;
        }
        shivaBreathScratch->x = speedUsed;
        shivaBreathScratch->y = 0;
        shivaBreathScratch->z = 0;
        PsxApplyMatrixSV((PsxMatrix *)((int)shivaBreathScratch + 8), shivaBreathScratch, (PointWork *)((int)particle + 12));
        BuildDirectionMatrix((PsxMatrix *)((int)particle + 12), (PsxMatrix *)(shivaNextParticle * 30 + (int)shivaParticleMatrices));
        particle->matrix = (PsxMatrix *)(shivaNextParticle * 30 + (int)shivaParticleMatrices);
        shivaNextParticle = (shivaNextParticle + 1) % 60;
        if (0) {
            ownSize = 256;
        } else {
            ownSize = rand() % 192 + 64;
        }
        particle->valueA = ownSize;
        amount -= 256;
    }
    oneTask->frame++;
    if (oneTask->frame >= 30) {
        oneTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Task that moves and draws one particle of the breath of ice.
 * HOW: Flies for 15 frames, away from the way it was given, and leaves sparks of glitter
 *      behind: 160 of 256 parts of a spark per particle and frame, at a random place near it.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the particle is drawn. */
/* @implements 0x00590F34 ff7 DrawShivaBreathParticleTask */
void DrawShivaBreathParticleTask(void)
{
    int unusedWord;
    ShivaGlitter *glitter;
    int notUsed;
    ShardEffectTask *particle;

    particle = (ShardEffectTask *)&effectTasks[currentEffectTask];
    if (!(shivaParticleScratchSet & 1)) {
        shivaParticleScratchSet |= 1;
        shivaParticleScratch = (ShivaParticleScratch *)GetScratchpad(0);
    }
    shivaParticleModel = GetDrawingOfSet(4, shivaDrawings);
    particle->matrix->transX = particle->x;
    particle->matrix->transY = particle->y;
    particle->matrix->transZ = particle->z;
    PsxCompMatrix((PsxMatrix *)shivaToCamera, (char *)particle->matrix, (PsxMatrixNode *)((int)shivaParticleScratch + 24));
    shivaParticleScratch->scaleZ = particle->valueA;
    shivaParticleScratch->scaleY = shivaParticleScratch->scaleZ;
    shivaParticleScratch->scaleX = shivaParticleScratch->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)shivaParticleScratch + 24), (ScaleWork *)((int)shivaParticleScratch + 8));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)shivaParticleScratch + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)shivaParticleScratch + 24));
    shivaPacketPointer = DrawEffectModel((ModelDrawRequest *)&shivaParticleModel, battleOrderingTable + 112, 12, shivaPacketPointer);
    if (!battlePaused) {
        particle->frame++;
        if (particle->frame >= 15) {
            particle->state = 0xffff;
        } else {
            particle->x -= particle->stepX;
            particle->y -= particle->stepY;
            particle->z -= particle->stepZ;
            shivaGlitterDebt += 160;
            while (shivaGlitterDebt >= 256) {
                glitter = AddShivaGlitter((int)DrawShivaGlitter);
                glitter->x = particle->x + rand() % 200 + (-100);
                glitter->y = particle->y + rand() % 200 + (-100);
                glitter->z = particle->z + rand() % 200 + (-100);
                shivaGlitterDebt -= 256;
            }
        }
    }
}

/* WHAT IT DOES: Takes a free place in the list of the sparks of glitter.
 * HOW: Takes the first of 500 places without a routine. When there is no room the caller writes
 *      to the address 0.
 * Entry: the routine that draws the spark.
 * Exit: the spark, or 0 when there is no room. */
/* @implements 0x00591198 ff7 AddShivaGlitter */
ShivaGlitter *AddShivaGlitter(int routine)
{
    int i;

    for (i = 0; i < 500; i++) {
        if (!shivaGlitterRoutines[i]) {
            shivaGlitterRoutines[i] = routine;
            shivaGlitterSparks[i].state = 0;
            shivaGlitterSparks[i].frame = 0;
            return &shivaGlitterSparks[i];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws one spark of glitter.
 * HOW: Draws one frame of its sprite after the other, at twice the size, and marks the spark as
 *      done after the last one.
 * Entry: the spark.
 * Exit: nothing; the spark is drawn. */
/* @implements 0x00591204 ff7 DrawShivaGlitter */
void DrawShivaGlitter(ShivaGlitterState *spark)
{
    shivaGlitterAnimation = GetSecondOfSet(9, shivaDrawings);
    shivaGlitterTexture = GetSpriteOfSet(9, shivaDrawings);
    PlaceShivaBillboard((EffectScratchVector *)((int)spark + 4), 0x2000, 0);
    shivaGlitterFrame = spark->frame;
    shivaPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&shivaGlitterAnimation, battleOrderingTable + 112, 12, shivaPacketPointer);
    if (!battlePaused && shivaGlitterAnimation) {
        spark->frame++;
        if (spark->frame >= shivaGlitterAnimation->kind->frameCount) {
            spark->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that lets the four blocks of ice grow out of the ground.
 * HOW: Gives each block its model, its place, a matrix that leans away from the middle and
 *      random turning speeds for its burst, and prepares its pieces. It ends at once.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the blocks are started. */
/* @implements 0x005912BF ff7 StartShivaIceBlocksTask */
void StartShivaIceBlocksTask(void)
{
    ShardEffectTask *block;
    int pieces;
    int i;
    s16 *thisState;

    thisState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    if (battlePaused) {
    } else {
        pieces = 0;
        for (i = 0; i < 4; i++) {
            block = (ShardEffectTask *)&effectTasks[StartEffectTask((int)DrawShivaIceBlockTask)];
            block->state = i;
            block->z = 0;
            block->y = 0;
            block->x = 0;
            block->stepX = rand() % 256 - 128;
            block->stepY = rand() % 256 - 128;
            block->stepZ = rand() % 256 - 128;
            BuildDirectionMatrix((PsxMatrix *)((int)&shivaBlockPlaces[0].x + i * 8), (PsxMatrix *)(i * 30 + (int)shivaBlockMatrices));
            shivaBlockShifts[i].x = shivaBlockPlaces[i].x;
            shivaBlockShifts[i].y = shivaBlockPlaces[i].y;
            shivaBlockShifts[i].z = shivaBlockPlaces[i].z;
            block->matrix = (PsxMatrix *)(i * 30 + (int)shivaBlockMatrices);
            block->amount = pieces;
            pieces = PrepareShivaIcePieces((int *)shivaBlockMeshes[i], pieces);
        }
        *thisState = 0xffff;
    }
}

/* WHAT IT DOES: Works out how the triangles of an ice block fly when it bursts.
 * HOW: The place of a piece is the middle of its triangle, its speed goes against the outer
 *      product of two edges. The random turning speeds are not used later.
 * Entry: the mesh of the block, the number of its first piece.
 * Exit: the number after the last piece. */
/* @implements 0x00591455 ff7 PrepareShivaIcePieces */
int PrepareShivaIcePieces(int *mesh, int piece)
{
    int i;
    PsxShortVector *face;
    int unused;
    int thisFaceCount;
    PsxShortVector *corner2;
    int corners;
    PsxShortVector *theCorner1;
    PsxShortVector *corner0;

    if (!(shivaSplitScratchSet & 1)) {
        shivaSplitScratchSet |= 1;
        shivaSplitScratch = (EffectScratchWork *)GetScratchpad(192);
    }
    corners = (int)mesh + 4;
    face = (PsxShortVector *)(corners + *mesh);
    thisFaceCount = face->x;
    *(int *)&face += 4;
    for (i = 0; i < thisFaceCount; i++) {
        corner0 = (PsxShortVector *)(corners + face->x);
        theCorner1 = (PsxShortVector *)(corners + face->y);
        corner2 = (PsxShortVector *)(corners + face->z);
        shivaIcePieces[piece].x = (corner0->x + theCorner1->x + corner2->x) / 3;
        shivaIcePieces[piece].y = (corner0->y + theCorner1->y + corner2->y) / 3;
        shivaIcePieces[piece].z = (corner0->z + theCorner1->z + corner2->z) / 3;
        shivaSplitScratch->x = theCorner1->x - corner0->x;
        shivaSplitScratch->y = theCorner1->y - corner0->y;
        shivaSplitScratch->z = theCorner1->z - corner0->z;
        shivaSplitScratch->secondX = corner2->x - theCorner1->x;
        shivaSplitScratch->secondY = corner2->y - theCorner1->y;
        shivaSplitScratch->secondZ = corner2->z - theCorner1->z;
        PsxOuterProduct0(shivaSplitScratch, (EffectScratchWork *)((int)shivaSplitScratch + 16), (EffectScratchWork *)((int)shivaSplitScratch + 32));
        shivaIcePieces[piece].speedX = -shivaSplitScratch->thirdX * 96 >> 12;
        shivaIcePieces[piece].speedY = -shivaSplitScratch->thirdY * 96 >> 12;
        shivaIcePieces[piece].speedZ = -shivaSplitScratch->thirdZ * 96 >> 12;
        shivaIcePieces[piece].turnZ = 0;
        shivaIcePieces[piece].turnY = 0;
        shivaIcePieces[piece].turnX = 0;
        shivaIcePieces[piece].turnSpeedX = rand() % 256 - 128;
        shivaIcePieces[piece].turnSpeedY = rand() % 256 - 128;
        shivaIcePieces[piece].turnSpeedZ = rand() % 256 - 128;
        piece++;
        *(int *)&face += 20;
    }
    return piece;
}

/* WHAT IT DOES: Task that draws one block of ice, from its growth to its burst.
 * HOW: Grows in 5 frames to 1.125 of its size and stands for 20. Then its triangles fly apart
 *      for 30 frames, all with the same turn, and fade.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the block is drawn. */
/* @implements 0x00591745 ff7 DrawShivaIceBlockTask */
void DrawShivaIceBlockTask(void)
{
    int notUsed[3];
    int part;
    ShardEffectTask *theBlock;
    int unused;
    int time;

    theBlock = (ShardEffectTask *)&effectTasks[currentEffectTask];
    if (!(shivaIceScratchSet & 1)) {
        shivaIceScratchSet |= 1;
        shivaIceScratch = (ShivaIceScratch *)GetScratchpad(0);
    }
    shivaBurstMesh = (int *)shivaBlockMeshes[theBlock->state];
    shivaBlockModel = GetDrawingOfSet(shivaBlockModels[theBlock->state], shivaDrawings);
    time = theBlock->frame;
    if (time < 25) {
        shivaBlockFade = 0;
        shivaBurstFade = 0;
        if (time < 5) {
            part = (time << 12) / 5;
            shivaIceScratch->scaleZ = part * 0x1200 >> 12;
            shivaIceScratch->scaleY = shivaIceScratch->scaleZ;
            shivaIceScratch->scaleX = shivaIceScratch->scaleY;
        } else {
            shivaIceScratch->scaleZ = 0x1200;
            shivaIceScratch->scaleY = 0x1200;
            shivaIceScratch->scaleX = 0x1200;
        }
        PsxCompMatrix((PsxMatrix *)shivaToCamera, (char *)theBlock->matrix, (PsxMatrixNode *)((int)shivaIceScratch + 24));
        PsxScaleMatrix((PsxMatrix *)((int)shivaIceScratch + 24), (ScaleWork *)((int)shivaIceScratch + 8));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)shivaIceScratch + 24));
        PsxSetTransMatrix((PsxMatrixNode *)((int)shivaIceScratch + 24));
        shivaPacketPointer = DrawEffectModel((ModelDrawRequest *)&shivaBlockModel, battleOrderingTable + 112, 12, shivaPacketPointer);
    } else {
        time -= 25;
        if (time < 30) {
            part = (time << 12) / 30;
            if (!time) {
                shivaIceScratch->scaleZ = 0x1200;
                shivaIceScratch->scaleY = 0x1200;
                shivaIceScratch->scaleX = 0x1200;
                PsxScaleMatrix(theBlock->matrix, (ScaleWork *)((int)shivaIceScratch + 8));
            }
            PsxRotMatrixYXZ((EffectScratchVector *)((int)theBlock + 4), (PsxMatrix *)((int)shivaIceScratch + 24));
            if (!battlePaused) {
                theBlock->x += theBlock->stepX;
                theBlock->y += theBlock->stepY;
                theBlock->z += theBlock->stepZ;
            }
            PsxCompMatrix((PsxMatrix *)shivaToCamera, (char *)theBlock->matrix, (PsxMatrixNode *)((int)shivaIceScratch + 54));
            MoveShivaIcePieces((int *)shivaBlockMeshes[theBlock->state], theBlock->amount, (PsxMatrix *)((int)shivaIceScratch + 24), (PsxMatrix *)((int)shivaIceScratch + 54));
            PsxSetFarColour(0, 0, 0);
            shivaBlockFade = part;
            shivaBurstFade = part;
            SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(12, shivaDrawings));
            SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(13, shivaDrawings));
            shivaPacketPointer = (PsxTexturedPacket *)DrawShivaIcePieces((ShivaIceRequest *)&shivaBurstMesh, battleOrderingTable + 112, 12, (int)shivaPacketPointer, (PsxTurnMatrix *)(theBlock->amount * 30 + (int)shivaPieceMatrices));
        } else {
            theBlock->state = 0xffff;
            return;
        }
    }
    if (!battlePaused) {
        theBlock->frame++;
    }
}

/* WHAT IT DOES: Draws the triangles of a burst block of ice, each with its own matrix.
 * HOW: Moves each triangle to its middle before it is turned. The corners of the next triangle
 *      are read ahead. The colour goes to the far colour with the fade of the request. The
 *      triangles are shiny with a water texture and are blended.
 * Entry: the request with mesh and fade, three values that are not used, the matrices of the
 *        pieces.
 * Exit: the buffer of the packet. */
/* @implements 0x00591ABD ff7 DrawShivaIcePieces */
ShivaIcePacket *DrawShivaIcePieces(ShivaIceRequest *request, int depthTable, int depthShift, int packets, PsxTurnMatrix *matrix)
{
    int oneDepth[2];
    ShivaIcePacket *packet;
    int triangle;
    ShivaIceFace *curFace;
    int curFlag[3];
    int theFaceCount;
    PsxShortVector *oneCorner2;
    int cornerList;
    int notUsed;
    PsxShortVector *second;
    int unused;
    PsxShortVector *corner0;

    if (!(shivaPieceScratchSet & 1)) {
        shivaPieceScratchSet |= 1;
        shivaPieceScratch = GetScratchpad(192);
    }
    cornerList = (int)request->mesh + 4;
    curFace = (ShivaIceFace *)(cornerList + *request->mesh);
    packet = (ShivaIcePacket *)GetPrimitiveBuffer();
    theFaceCount = curFace->corner0;
    *(int *)&curFace += 4;
    corner0 = (PsxShortVector *)(cornerList + curFace->corner0);
    second = (PsxShortVector *)(cornerList + curFace->corner1);
    oneCorner2 = (PsxShortVector *)(cornerList + curFace->corner2);
    for (triangle = 0; triangle < theFaceCount; triangle++) {
        shivaPieceScratch->centerX = (corner0->x + second->x + oneCorner2->x) / 3;
        shivaPieceScratch->centerY = (corner0->y + second->y + oneCorner2->y) / 3;
        shivaPieceScratch->centerZ = (corner0->z + second->z + oneCorner2->z) / 3;
        shivaPieceScratch->corner0X = corner0->x - shivaPieceScratch->centerX;
        shivaPieceScratch->corner0Y = corner0->y - shivaPieceScratch->centerY;
        shivaPieceScratch->corner0Z = corner0->z - shivaPieceScratch->centerZ;
        shivaPieceScratch->corner1X = second->x - shivaPieceScratch->centerX;
        shivaPieceScratch->corner1Y = second->y - shivaPieceScratch->centerY;
        shivaPieceScratch->corner1Z = second->z - shivaPieceScratch->centerZ;
        shivaPieceScratch->corner2X = oneCorner2->x - shivaPieceScratch->centerX;
        shivaPieceScratch->corner2Y = oneCorner2->y - shivaPieceScratch->centerY;
        shivaPieceScratch->corner2Z = oneCorner2->z - shivaPieceScratch->centerZ;
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        *(int *)&matrix += 30;
        UpdateGteMatrices();
        GteLoadVertices(shivaPieceScratch, (TracedPoint *)((int)shivaPieceScratch + 8), (TracedPoint *)((int)shivaPieceScratch + 16));
        GteTransformTriangle();
        corner0 = (PsxShortVector *)(cornerList + curFace->nextCorner0);
        second = (PsxShortVector *)(cornerList + curFace->nextCorner1);
        oneCorner2 = (PsxShortVector *)(cornerList + curFace->nextCorner2);
        GteStoreFlag(curFlag);
        if (!(curFlag[0] & 0x60000)) {
            packet->tag = 0x7000000;
            GteStoreAverageDepth(oneDepth);
            packet->texturePage = curFace->texturePage | 0x20;
            PsxDpqColour((ColourBytes *)((int)curFace + 16), request->fade, (ColourBytes *)((int)packet + 4));
            packet->code = 38;
            packet->uv0 = curFace->uv0;
            packet->uv1 = curFace->uv1;
            packet->uv2 = curFace->uv2;
            DrawPsxPrimitive((PsxPacket *)packet);
        }
        *(int *)&curFace += 20;
    }
    return packet;
}

/* WHAT IT DOES: Moves the pieces of a burst block of ice and works out their matrices.
 * HOW: Adds the speed of each piece and slows it down to seven eighths. All pieces share one
 *      turn. While the battle is paused they stand still.
 * Entry: the mesh of the block, the number of its first piece, the matrix with the turn, the
 *        matrix from the block to the camera.
 * Exit: nothing; places, speeds and matrices are set. */
/* @implements 0x00591E14 ff7 MoveShivaIcePieces */
void MoveShivaIcePieces(int *mesh, int firstPiece, PsxMatrix *turnMatrix, PsxMatrix *blockToCamera)
{
    int piece;
    s16 *faces;
    int faceCount;
    int ownCorners;

    if (!(shivaMoveScratchSet & 1)) {
        shivaMoveScratchSet |= 1;
        shivaMoveScratch = (EffectScratchWork *)GetScratchpad(192);
    }
    ownCorners = (int)mesh + 4;
    faces = (s16 *)(ownCorners + *mesh);
    faceCount = *faces;
    for (piece = firstPiece; piece < firstPiece + faceCount; piece++) {
        if (!battlePaused) {
            shivaIcePieces[piece].x += shivaIcePieces[piece].speedX;
            shivaIcePieces[piece].y += shivaIcePieces[piece].speedY;
            shivaIcePieces[piece].z += shivaIcePieces[piece].speedZ;
            shivaIcePieces[piece].speedX = shivaIcePieces[piece].speedX * 0xe00 >> 12;
            shivaIcePieces[piece].speedY = shivaIcePieces[piece].speedY * 0xe00 >> 12;
            shivaIcePieces[piece].speedZ = shivaIcePieces[piece].speedZ * 0xe00 >> 12;
        }
        turnMatrix->transX = shivaIcePieces[piece].x;
        turnMatrix->transY = shivaIcePieces[piece].y;
        turnMatrix->transZ = shivaIcePieces[piece].z;
        PsxCompMatrix(blockToCamera, (char *)turnMatrix, (PsxMatrixNode *)(piece * 30 + (int)shivaPieceMatrices));
    }
}

/* WHAT IT DOES: Task that lets smoke puff out where the blocks of ice stand.
 * HOW: Starts four puffs a frame for 15 frames, one near each block, each with a random
 *      direction, size and a matrix of its own. The branch of if (0) is left out by the
 *      compiler; it holds a fixed size.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the puffs are started. */
/* @implements 0x00591FD3 ff7 SpreadShivaSmokeTask */
void SpreadShivaSmokeTask(void)
{
    int size;
    SlashEffectTask *puff;
    int theI;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    if (!(shivaSmokeAimScratchSet & 1)) {
        shivaSmokeAimScratchSet |= 1;
        shivaSmokeAimScratch = (PsxMatrix *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    for (theI = 0; theI < 4; theI++) {
        puff = (SlashEffectTask *)&effectTasks[StartEffectTask((int)DrawShivaSmokeTask)];
        shivaSmokeAimScratch->m00 = shivaBlockPlaces[theI].x + rand() % 0x640 + (-800);
        shivaSmokeAimScratch->m01 = 0;
        shivaSmokeAimScratch->m02 = shivaBlockPlaces[theI].z + rand() % 0x640 + (-800);
        BuildDirectionMatrix(shivaSmokeAimScratch, (PsxMatrix *)(shivaNextPuff * 30 + (int)shivaSmokeMatrices));
        PsxRotMatrixYXZ((EffectScratchVector *)shivaSmokeTilt, (PsxMatrix *)((int)shivaSmokeAimScratch + 8));
        PsxMulMatrix((PsxTurnMatrix *)(shivaNextPuff * 30 + (int)shivaSmokeMatrices), (PsxMatrix *)((int)shivaSmokeAimScratch + 8));
        shivaSmokeShifts[shivaNextPuff].x = shivaSmokeAimScratch->m00;
        shivaSmokeShifts[shivaNextPuff].y = shivaSmokeAimScratch->m01;
        shivaSmokeShifts[shivaNextPuff].z = shivaSmokeAimScratch->m02;
        puff->textureOrMatrix = shivaNextPuff * 30 + (int)shivaSmokeMatrices;
        if (0) {
            size = 0x6000;
        } else {
            size = rand() % 0x2000 + 0x4000;
        }
        puff->offsetOrSize = size;
        shivaNextPuff++;
    }
    oneTask->frame++;
    if (oneTask->frame >= 15) {
        oneTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Task that draws one puff of smoke in Shiva's summon.
 * HOW: The sprite points along the direction of the puff and is turned to the camera as far as
 *      that allows. It plays its frames once.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the puff is drawn. */
/* @implements 0x005921E1 ff7 DrawShivaSmokeTask */
void DrawShivaSmokeTask(void)
{
    SlashEffectTask *puff;

    puff = (SlashEffectTask *)&effectTasks[currentEffectTask];
    if (!(shivaSmokeScratchSet & 1)) {
        shivaSmokeScratchSet |= 1;
        shivaSmokeScratch = (EffectScratchWork *)GetScratchpad(0);
    }
    shivaSmokeAnimation = GetSecondOfSet(10, shivaDrawings);
    shivaSmokeTexture = GetSpriteOfSet(10, shivaDrawings);
    PsxCompMatrix((PsxMatrix *)shivaToCamera, (char *)puff->textureOrMatrix, (PsxMatrixNode *)((int)shivaSmokeScratch + 16));
    OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)((int)shivaSmokeScratch + 16));
    shivaSmokeScratch->z = puff->offsetOrSize;
    shivaSmokeScratch->y = shivaSmokeScratch->z;
    shivaSmokeScratch->x = shivaSmokeScratch->y;
    PsxScaleMatrix((PsxMatrix *)((int)shivaSmokeScratch + 16), (ScaleWork *)shivaSmokeScratch);
    PsxSetRotMatrix((PsxTurnMatrix *)((int)shivaSmokeScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)shivaSmokeScratch + 16));
    shivaSmokeFrame = puff->frame;
    shivaPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&shivaSmokeAnimation, battleOrderingTable + 112, 12, shivaPacketPointer);
    if (!battlePaused && shivaSmokeAnimation) {
        puff->frame++;
        if (puff->frame >= shivaSmokeAnimation->kind->frameCount) {
            puff->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that keeps the swirl of the snow at a bone of Shiva.
 * HOW: For 60 frames it takes the place of bone 48 as the middle of the first two forces and
 *      its direction as the axis of the second one.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the forces are changed. */
/* @implements 0x00592364 ff7 CentreShivaSwirlTask */
void CentreShivaSwirlTask(void)
{
    int summonState;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    summonState = (int)summonActor;
    if (!(shivaSwirlScratchSet & 1)) {
        shivaSwirlScratchSet |= 1;
        shivaSwirlScratch = GetScratchpad(0);
    }
    GetActorBoneMatrix(3, 48, (PsxTurnMatrix *)(summonState + 0xb34));
    MakeMatrixRelative((PsxTurnMatrix *)shivaToCamera, (PsxTurnMatrix *)(summonState + 0xb34), (PsxTurnMatrix *)shivaSwirlScratch);
    shivaSnowForces->fourthX = shivaSwirlScratch->corner2Y;
    shivaSnowForces->z = shivaSnowForces->fourthX;
    shivaSnowForces->fourthY = shivaSwirlScratch->corner2Pad;
    shivaSnowForces->pad = shivaSnowForces->fourthY;
    shivaSnowForces->fourthZ = shivaSwirlScratch->corner3Y;
    shivaSnowForces->secondX = shivaSnowForces->fourthZ;
    PsxApplyMatrixSV((PsxMatrix *)shivaSwirlScratch, (EffectScratchVector *)shivaSwirlAxis, (PointWork *)((int)shivaSnowForces + 32));
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 60) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that calls Shiva, lets her come down and sends her away.
 * HOW: Frame 34: tells the battle to show the creature, facing the targets, at one and a half
 *      times her size. For 75 frames she comes down from 3000 to 1000 above the ground. Frame
 *      198: tells the battle to take her away, and ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing; Shiva is moved. */
/* @implements 0x005924A8 ff7 MoveShivaTask */
void MoveShivaTask(void)
{
    ShownActor *summon;
    int part;
    int unused;
    ImpactRecord *messageUsed;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    summon = (ShownActor *)summonActor;
    if (!(shivaPlaceScratchSet & 1)) {
        shivaPlaceScratchSet |= 1;
        shivaPlaceScratch = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        time = taskNow->frame;
        if (time < 34) {
        } else {
            time -= 34;
            if (time < 75) {
                if (!time) {
                    messageUsed = NewEffectMessage(1);
                    PsxApplyMatrixSV((PsxMatrix *)shivaSceneMatrix, (EffectScratchVector *)&shivaPlaceX, shivaPlaceScratch);
                    messageUsed->x = shivaPlaceScratch->x + shivaSceneX;
                    messageUsed->y = shivaPlaceScratch->y + shivaSceneY;
                    messageUsed->z = shivaPlaceScratch->z + shivaSceneZ;
                    messageUsed->angle = shivaSceneTurnY + 0x800;
                    summon->scale = 0x1800;
                }
                part = (time << 12) / 75;
                shivaPlaceY = (part * 0x7d0 >> 12) - 0xbb8;
            } else {
                time -= 75;
                if (time < 90 && time == 89) {
                    NewEffectMessage(2);
                    taskNow->state = 0xffff;
                }
            }
        }
        PsxApplyMatrixSV((PsxMatrix *)shivaSceneMatrix, (EffectScratchVector *)&shivaPlaceX, shivaPlaceScratch);
        summon->x = shivaPlaceScratch->x + shivaSceneX;
        summon->y = shivaPlaceScratch->y + shivaSceneY;
        summon->z = shivaPlaceScratch->z + shivaSceneZ;
        taskNow->frame++;
    }
}
