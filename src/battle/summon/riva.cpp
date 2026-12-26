#include "game.h"

/* WHAT IT DOES: Loads the models, sprites and sounds of Leviathan's summon.
 * HOW: Loads the set of drawings from the folder SUMMON/riva, with keep kind 0, unless it is
 *      there already or the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the set is noted. */
/* @implements 0x005B0250 ff7 LoadLeviathanDrawings */
void LoadLeviathanDrawings(void)
{
    int entryCount;
    int pathBuffer[50];
    int pool;
    int optionWords[3];
    TextureSetOptions *options;
    void *tableHeld;

    if (battleResources && !leviathanDrawings) {
        entryCount = 9;
        tableHeld = leviathanDrawingFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("SUMMON/riva", pathBuffer);
        LoadDrawingSet((void *)entryCount, tableHeld, options, (int *)&leviathanDrawings, (void *)pool);
        LoadSoundSets(leviathanSoundSets);
    }
}

/* WHAT IT DOES: Works out how far one corner of the tidal wave is moved to come nearer to the
 *      wave's next shape.
 * HOW: Takes half of the way from the corner's own place to its place in the shape that is set.
 *      ForEachVertexWithNormal calls it for every corner.
 * Entry: the number of the corner in the shape, its own place.
 * Exit: nothing; the step of that corner is set. */
/* @implements 0x005B02F1 ff7 AimLeviathanWaveCorner */
void AimLeviathanWaveCorner(int corner, FloatVector *place)
{
    PsxShortVector *shapeCorner;
    int shape;
    float half;

    half = 0.5f;
    shape = leviathanWaveShapes[leviathanWaveShape];
    shapeCorner = (PsxShortVector *)(shape + corner * 8);
    leviathanWaveSteps[corner].x = (int)(((float)shapeCorner->x - place->x) * half);
    leviathanWaveSteps[corner].y = (int)(((float)shapeCorner->y - place->y) * half);
    leviathanWaveSteps[corner].z = (int)(((float)shapeCorner->z - place->z) * half);
}

/* WHAT IT DOES: Moves one corner of the tidal wave by the step worked out for it.
 * HOW: Adds the step to the corner's own place. ForEachVertexWithNormal calls it for every
 *      corner.
 * Entry: the number of the corner, its own place, the corner that is drawn.
 * Exit: nothing; the corner is set. */
/* @implements 0x005B0395 ff7 MoveLeviathanWaveCorner */
void MoveLeviathanWaveCorner(int corner, FloatVector *place, FloatVector *vertex)
{
    vertex->x = (float)leviathanWaveSteps[corner].x + place->x;
    vertex->y = (float)leviathanWaveSteps[corner].y + place->y;
    vertex->z = (float)leviathanWaveSteps[corner].z + place->z;
}

/* WHAT IT DOES: Starts the summon Leviathan.
 * HOW: Loads the drawings, gives the solid and the fading model of the tidal wave their first
 *      shape and starts the scene.
 * Entry: the mask of the targets, the slot of the attacker.
 * Exit: 0. */
/* @implements 0x005B03FB ff7 StartLeviathanSummon */
int StartLeviathanSummon(int targetMask, int attacker)
{
    DrawingList *waveModel;

    battlePacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    leviathanSceneTurnZ = 0;
    leviathanSceneTurnY = leviathanSceneTurnZ;
    leviathanSceneTurnX = leviathanSceneTurnY;
    LoadLeviathanDrawings();
    waveModel = GetDrawingOfSet(4, leviathanDrawings);
    if (waveModel) {
        leviathanWaveShape = 0;
        ForEachVertexWithNormal((int)AimLeviathanWaveCorner, (DrawnPolygonSet *)waveModel->contents);
        ForEachVertexWithNormal((int)MoveLeviathanWaveCorner, (DrawnPolygonSet *)waveModel->contents);
    }
    waveModel = GetDrawingOfSet(5, leviathanDrawings);
    if (waveModel) {
        leviathanWaveShape = 0;
        ForEachVertexWithNormal((int)MoveLeviathanWaveCorner, (DrawnPolygonSet *)waveModel->contents);
    }
    StageLeviathanSummon(targetMask, attacker);
    return 0;
}

/* WHAT IT DOES: Picks the place of Leviathan's summon and starts its tasks.
 * HOW: The scene stands 5000 behind the middle of the targets, seen from the attacker, and is
 *      turned by half a turn when the attacker is on the other side. Starts the leading task
 *      and one of two camera scripts at random, and hides a part of the stage. The mask is
 *      noted twice.
 * Entry: the mask of the targets, the slot of the attacker.
 * Exit: nothing; the scene is running. */
/* @implements 0x005B04CB ff7 StageLeviathanSummon */
void StageLeviathanSummon(int targetMask, int attacker)
{
    EffectTask *scene;
    int targetsCentre;
    s16 middleZ;
    int unused;

    leviathanSceneX = 0;
    leviathanSceneY = 0;
    GetTargetsCentre(leviathanTargetMask = targetMask, (PointWork *)&targetsCentre);
    if (middleZ > battleActorStates[attacker].z) {
        leviathanSceneZ = middleZ - 0x1388;
    } else {
        leviathanSceneTurnY = 0x800;
        leviathanSceneZ = middleZ + 0x1388;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&leviathanSceneTurnX, (PsxMatrix *)leviathanSceneMatrix);
    leviathanTargetMask = targetMask;
    leviathanAttackerSlot = attacker;
    leviathanAttacker = &battleActorStates[leviathanAttackerSlot];
    leviathanSummonSlot = 3;
    leviathanSummonState = leviathanSummonSlot * 0x1aec + (int)&battleActorStates[0].modelId;
    scene = &effectTasks[StartEffectTask((int)LeadLeviathanSummon)];
    scene->x = 0;
    scene->y = 0xf830;
    scene->z = 0;
    scene->target = singleTargetActor;
    scene->otherActor = attacker;
    if (rand() & 0x100) {
        StartLeviathanCameraScript((int)leviathanCameraScriptA, (int)leviathanSceneMatrix, attacker);
    } else {
        StartLeviathanCameraScript((int)leviathanCameraScriptB, (int)leviathanSceneMatrix, attacker);
    }
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera through Leviathan's summon.
 * HOW: Gives the task the script, the matrix that turns the scene's own places into battle
 *      places, and the slot of the attacker.
 * Entry: the script, the matrix, the slot of the attacker.
 * Exit: nothing; the task is running. */
/* @implements 0x005B0646 ff7 StartLeviathanCameraScript */
void StartLeviathanCameraScript(int scriptArg, int sceneMatrix, int attacker)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunLeviathanCameraScript)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = attacker;
}

/* WHAT IT DOES: Task that moves the camera and the point it looks at through Leviathan's
 *      summon, after a script.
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
/* @implements 0x005B0686 ff7 RunLeviathanCameraScript */
void RunLeviathanCameraScript(void)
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
            leviathanCameraEyeFramesLeft = 0;
            leviathanCameraTargetFramesLeft = 0;
            leviathanCameraEyeActor = 0xffff;
            leviathanCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!leviathanCameraEyeFramesLeft || !leviathanCameraTargetFramesLeft) {
            scriptWord = *cameraTask->script;
            cameraTask->script++;
            if (scriptWord & 0x40) {
                leviathanCameraTrack = (LeviathanCameraTrack *)&leviathanCameraEyeCommand;
                leviathanOtherCameraTrack = (LeviathanCameraTrack *)&leviathanCameraTargetCommand;
            } else {
                leviathanCameraTrack = (LeviathanCameraTrack *)&leviathanCameraTargetCommand;
                leviathanOtherCameraTrack = (LeviathanCameraTrack *)&leviathanCameraEyeCommand;
            }
            leviathanCameraTrack->command = scriptWord & ~0xc0;
            switch ((u32)leviathanCameraTrack->command) {
            case 0:
                leviathanCameraTrack->framesLeft = ReadLeviathanCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                leviathanCameraTrack->x = *cameraTask->script;
                cameraTask->script++;
                leviathanCameraTrack->y = *cameraTask->script;
                cameraTask->script++;
                leviathanCameraTrack->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                leviathanCameraTrack->framesLeft = ReadLeviathanCameraFrames((int *)((int)cameraTask + 12));
                leviathanCameraTrack->stepX = (*cameraTask->script - leviathanCameraTrack->x) / leviathanCameraTrack->framesLeft;
                cameraTask->script++;
                leviathanCameraTrack->stepY = (*cameraTask->script - leviathanCameraTrack->y) / leviathanCameraTrack->framesLeft;
                cameraTask->script++;
                leviathanCameraTrack->stepZ = (*cameraTask->script - leviathanCameraTrack->z) / leviathanCameraTrack->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                direction->x = leviathanOtherCameraTrack->x - leviathanCameraTrack->x;
                direction->y = leviathanOtherCameraTrack->y - leviathanCameraTrack->y;
                direction->z = leviathanOtherCameraTrack->z - leviathanCameraTrack->z;
                leviathanCameraTrack->progress = PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
                *(Block8 *)((char *)leviathanCameraTrack + 24) = *(Block8 *)((char *)leviathanCameraTrack + 16);
                leviathanCameraTrack->framesLeft = ReadLeviathanCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script;
                cameraTask->script++;
                direction->y = *cameraTask->script;
                cameraTask->script++;
                direction->z = *cameraTask->script;
                cameraTask->script++;
                leviathanCameraTrack->stepX = (direction->x - leviathanCameraTrack->x) / leviathanCameraTrack->framesLeft;
                leviathanCameraTrack->stepY = (direction->y - leviathanCameraTrack->y) / leviathanCameraTrack->framesLeft;
                leviathanCameraTrack->stepZ = (direction->z - leviathanCameraTrack->z) / leviathanCameraTrack->framesLeft;
                switch (leviathanOtherCameraTrack->command) {
                case 2:
                    otherEnd->x = leviathanOtherCameraTrack->x + leviathanOtherCameraTrack->stepX * leviathanOtherCameraTrack->framesLeft;
                    otherEnd->y = leviathanOtherCameraTrack->y + leviathanOtherCameraTrack->stepY * leviathanOtherCameraTrack->framesLeft;
                    otherEnd->z = leviathanOtherCameraTrack->z + leviathanOtherCameraTrack->stepZ * leviathanOtherCameraTrack->framesLeft;
                    break;
                default:
                    otherEnd->x = leviathanOtherCameraTrack->x;
                    otherEnd->y = leviathanOtherCameraTrack->y;
                    otherEnd->z = leviathanOtherCameraTrack->z;
                }
                direction->x -= otherEnd->x;
                direction->y -= otherEnd->y;
                direction->z -= otherEnd->z;
                leviathanCameraTrack->progressStep = (PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z) - leviathanCameraTrack->progress) / leviathanCameraTrack->framesLeft;
                break;
            case 4:
                leviathanCameraTrack->framesLeft = ReadLeviathanCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script - leviathanCameraTrack->x;
                cameraTask->script++;
                direction->y = *cameraTask->script - leviathanCameraTrack->y;
                cameraTask->script++;
                direction->z = *cameraTask->script - leviathanCameraTrack->z;
                cameraTask->script++;
                leviathanCameraTrack->baseX = (direction->x - leviathanCameraTrack->stepX * leviathanCameraTrack->framesLeft) * 2 / (leviathanCameraTrack->framesLeft * leviathanCameraTrack->framesLeft);
                leviathanCameraTrack->baseY = (direction->y - leviathanCameraTrack->stepY * leviathanCameraTrack->framesLeft) * 2 / (leviathanCameraTrack->framesLeft * leviathanCameraTrack->framesLeft);
                leviathanCameraTrack->baseZ = (direction->z - leviathanCameraTrack->stepZ * leviathanCameraTrack->framesLeft) * 2 / (leviathanCameraTrack->framesLeft * leviathanCameraTrack->framesLeft);
                break;
            case 5:
                leviathanCameraTrack->framesLeft = ReadLeviathanCameraFrames((int *)((int)cameraTask + 12));
                leviathanCameraTrack->easing = *cameraTask->script;
                cameraTask->script++;
                leviathanCameraTrack->progress = 0;
                leviathanCameraTrack->progressStep = 0x1000 / leviathanCameraTrack->framesLeft;
                leviathanCameraTrack->baseX = leviathanCameraTrack->x;
                leviathanCameraTrack->baseY = leviathanCameraTrack->y;
                leviathanCameraTrack->baseZ = leviathanCameraTrack->z;
                leviathanCameraTrack->stepX = *cameraTask->script - leviathanCameraTrack->x;
                cameraTask->script++;
                leviathanCameraTrack->stepY = *cameraTask->script - leviathanCameraTrack->y;
                cameraTask->script++;
                leviathanCameraTrack->stepZ = *cameraTask->script - leviathanCameraTrack->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(leviathanCameraTrack->actor = *cameraTask->script++)) {
                    leviathanCameraTrack->actor = cameraTask->actorOrPage;
                }
                leviathanCameraTrack->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                leviathanCameraTrack->actor = 0xffff;
                break;
            case 9:
                leviathanCameraTrack->framesLeft = ReadLeviathanCameraFrames((int *)((int)cameraTask + 12));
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
        leviathanCameraTrack = (LeviathanCameraTrack *)&leviathanCameraEyeCommand;
        leviathanOtherCameraTrack = (LeviathanCameraTrack *)&leviathanCameraTargetCommand;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch ((u32)leviathanCameraTrack->command) {
            case 0:
                break;
            case 4:
                leviathanCameraTrack->stepX += leviathanCameraTrack->baseX;
                leviathanCameraTrack->stepY += leviathanCameraTrack->baseY;
                leviathanCameraTrack->stepZ += leviathanCameraTrack->baseZ;
            case 2:
                leviathanCameraTrack->x += leviathanCameraTrack->stepX;
                leviathanCameraTrack->y += leviathanCameraTrack->stepY;
                leviathanCameraTrack->z += leviathanCameraTrack->stepZ;
                break;
            case 3:
                leviathanCameraTrack->baseX += leviathanCameraTrack->stepX;
                leviathanCameraTrack->baseY += leviathanCameraTrack->stepY;
                leviathanCameraTrack->baseZ += leviathanCameraTrack->stepZ;
                leviathanCameraTrack->progress += leviathanCameraTrack->progressStep;
                turned->x = leviathanOtherCameraTrack->x - leviathanCameraTrack->baseX;
                turned->y = leviathanOtherCameraTrack->y - leviathanCameraTrack->baseY;
                turned->z = leviathanOtherCameraTrack->z - leviathanCameraTrack->baseZ;
                PsxVectorNormalS(turned, direction);
                leviathanCameraTrack->x = leviathanOtherCameraTrack->x - (direction->x * leviathanCameraTrack->progress >> 12);
                leviathanCameraTrack->y = leviathanOtherCameraTrack->y - (direction->y * leviathanCameraTrack->progress >> 12);
                leviathanCameraTrack->z = leviathanOtherCameraTrack->z - (direction->z * leviathanCameraTrack->progress >> 12);
                break;
            case 5:
                leviathanCameraTrack->progress += leviathanCameraTrack->progressStep;
                progress = leviathanCameraTrack->progress;
                progress = EaseLeviathanProgress(progress, leviathanCameraTrack->easing);
                leviathanCameraTrack->x = leviathanCameraTrack->baseX + (leviathanCameraTrack->stepX * progress >> 12);
                leviathanCameraTrack->y = leviathanCameraTrack->baseY + (leviathanCameraTrack->stepY * progress >> 12);
                leviathanCameraTrack->z = leviathanCameraTrack->baseZ + (leviathanCameraTrack->stepZ * progress >> 12);
            }
            leviathanCameraTrack->framesLeft--;
            leviathanCameraTrack = (LeviathanCameraTrack *)&leviathanCameraTargetCommand;
            leviathanOtherCameraTrack = (LeviathanCameraTrack *)&leviathanCameraEyeCommand;
        }
    }
    if (cameraTask->parentMatrix) {
        if (leviathanCameraEyeCommand != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (leviathanCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&leviathanCameraEyeX, turned, &flag);
                cameraEyeX = turned->x;
                cameraEyeY = turned->y;
                cameraEyeZ = turned->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&leviathanCameraEyeX, turned);
                if (leviathanCameraEyeBone != -1) {
                    GetActorBonePosition(leviathanCameraEyeActor, leviathanCameraEyeBone, (PointWork *)direction);
                } else {
                    direction->x = battleActorStates[leviathanCameraEyeActor].x;
                    direction->y = battleActorStates[leviathanCameraEyeActor].y;
                    direction->z = battleActorStates[leviathanCameraEyeActor].z;
                }
                cameraEyeX = turned->x + direction->x;
                cameraEyeY = turned->y + direction->y;
                cameraEyeZ = turned->z + direction->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (leviathanCameraTargetCommand != 9) {
            if (leviathanCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&leviathanCameraTargetX, turned, &flag);
                cameraTargetX = turned->x;
                cameraTargetY = turned->y;
                cameraTargetZ = turned->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&leviathanCameraTargetX, turned);
                if (leviathanCameraTargetBone != -1) {
                    GetActorBonePosition(leviathanCameraTargetActor, leviathanCameraTargetBone, (PointWork *)direction);
                } else {
                    direction->x = battleActorStates[leviathanCameraTargetActor].x;
                    direction->y = battleActorStates[leviathanCameraTargetActor].y;
                    direction->z = battleActorStates[leviathanCameraTargetActor].z;
                }
                cameraTargetX = turned->x + direction->x;
                cameraTargetY = turned->y + direction->y;
                cameraTargetZ = turned->z + direction->z;
            }
        }
    } else {
        if (leviathanCameraEyeCommand != 9) {
            *(int *)&cameraEyeX = leviathanCameraEyeX;
            *(int *)&cameraEyeZ = leviathanCameraEyeZ;
        }
        if (leviathanCameraTargetCommand != 9) {
            *(int *)&cameraTargetX = leviathanCameraTargetX;
            *(int *)&cameraTargetZ = leviathanCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script of Leviathan's summon.
 * HOW: A word below 0 is not the number itself but picks one of the values kept for the script.
 *      Nothing sets those values.
 * Entry: the address of the script pointer, which moves on by one word.
 * Exit: the number of frames. */
/* @implements 0x005B15CC ff7 ReadLeviathanCameraFrames */
s16 ReadLeviathanCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = leviathanCameraScriptValues[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress so that a movement of Leviathan's summon ends or starts
 *      softly.
 * HOW: Puts the progress through a quarter of a sine as often as the high byte of the strength
 *      says, and mixes the result with the even progress by the low byte. Above 0 the movement
 *      slows down at its end, below 0 it starts slowly.
 * Entry: the progress, 0x1000 being the whole; the strength.
 * Exit: the new progress. */
/* @implements 0x005B1606 ff7 EaseLeviathanProgress */
int EaseLeviathanProgress(int progress, int strength)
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

/* WHAT IT DOES: Task that leads Leviathan's summon: it starts every part of the scene at its
 *      time.
 * HOW: Frames 0 to 44: two drops a frame fly to the middle, from ever farther away. Frame 15:
 *      the ball of water. Frame 60: the ball bursts into 300 drops, and the creature is called,
 *      facing the targets. Frame 105: sounds. Frame 150: the rising waves. Frame 193: the
 *      creature is sent away. Frame 195: the tidal wave. Frame 208: every target is hit, and
 *      for 20 frames each one gets a splash per frame at a random place on its side. Frame 243:
 *      the stage is shown again and the sounds are freed. It stands still while the battle is
 *      paused, but the matrix from the scene to the camera is worked out all the time.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the parts of the scene are started. */
/* @implements 0x005B16E5 ff7 LeadLeviathanSummon */
void LeadLeviathanSummon(void)
{
    int turnMatrix[8];
    int curAttackerState;
    MovingEffectTask *task;
    int i;
    ImpactRecord *message;
    int direction;
    EffectTask *myScene;
    s16 offset[2];
    s16 thisOffsetZ;
    int time;

    myScene = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, leviathanSceneMatrix, (PsxMatrixNode *)leviathanToCamera);
    if (battlePaused) {
    } else {
        time = myScene->frame;
        if (time < 60) {
            if (!time) {
                PlayEffectSound(42, 64, 19);
            }
            if (myScene->frame == 15) {
                task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLeviathanWaterBallTask)];
                *(Block8 *)((char *)task + 4) = *(Block8 *)((char *)myScene + 4);
            }
            if (myScene->frame < 45) {
                for (i = 0; i < 2; i++) {
                    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLeviathanGatheringDropTask)];
                    leviathanDropTurnX += 0x456;
                    leviathanDropTurnY += 0x567;
                    leviathanDropTurnZ += 0x678;
                    PsxRotMatrixYXZ((EffectScratchVector *)&leviathanDropTurnX, (PsxMatrix *)turnMatrix);
                    leviathanDropDistance = ((time * 0x1800 / 45 + 0x600) * 1000 >> 12) + 0xbb8;
                    PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)&leviathanDropDistance, (PointWork *)offset);
                    task->x = myScene->x + offset[0];
                    task->y = myScene->y + offset[1];
                    task->z = myScene->z + thisOffsetZ;
                    task->stepX = -offset[0] / 15;
                    task->stepY = -offset[1] / 15;
                    task->stepZ = -thisOffsetZ / 15;
                }
            }
        } else {
            time -= 60;
            if (time < 15) {
                if (!time) {
                    for (i = 0; i < 300; i++) {
                        leviathanBurstDrops[i].state = 0;
                        leviathanDropTurnX += 0x456;
                        leviathanDropTurnY += 0x567;
                        leviathanDropTurnZ += 0x678;
                        PsxRotMatrixYXZ((EffectScratchVector *)&leviathanDropTurnX, (PsxMatrix *)turnMatrix);
                        leviathanDropDistance = 0x5dc;
                        PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)&leviathanDropDistance, (PointWork *)offset);
                        leviathanBurstDrops[i].x = myScene->x + offset[0];
                        leviathanBurstDrops[i].y = myScene->y + offset[1];
                        leviathanBurstDrops[i].z = myScene->z + thisOffsetZ;
                        leviathanBurstDrops[i].speedX = offset[0] >> 2;
                        leviathanBurstDrops[i].speedY = offset[1] >> 2;
                        leviathanBurstDrops[i].speedZ = thisOffsetZ >> 2;
                    }
                    StartEffectTask((int)DrawLeviathanBurstDropsTask);
                    leviathanPulsingTask = StartEffectTask((int)DrawLeviathanPulsingModelTask) * 32 + (int)&effectTasks[0].state;
                    message = NewEffectMessage(1);
                    message->x = 0;
                    message->y = 0;
                    message->z = leviathanSceneZ;
                    message->angle = leviathanSceneTurnY + 0x800;
                }
            } else {
                time -= 15;
                if (time < 20) {
                } else {
                    time -= 20;
                    if (time < 10) {
                    } else {
                        time -= 10;
                        if (time < 30) {
                            if (!time) {
                                PlayEffectSound(40, 64, 14);
                                PlayEffectSound(41, 64, 17);
                            }
                        } else {
                            time -= 30;
                            if (time < 15) {
                            } else {
                                time -= 15;
                                if (time < 30) {
                                    if (!time) {
                                        task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLeviathanRisingWavesTask)];
                                        leviathanWavesTask = task;
                                        curAttackerState = myScene->otherActor * 0x1aec + (int)&battleActorStates[0].modelId;
                                        task->x = 0;
                                        task->y = 0;
                                        task->z = 0xec78;
                                        task->stepX = 0;
                                        task->stepZ = 80;
                                        task->target = myScene->target;
                                        task->otherActor = myScene->otherActor;
                                    }
                                } else {
                                    time -= 30;
                                    if (time < 15) {
                                        if (time == 13) {
                                            message = NewEffectMessage(2);
                                        }
                                    } else {
                                        time -= 15;
                                        if (time < 13) {
                                            if (!time) {
                                                task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLeviathanTidalWaveTask)];
                                                task->x = 0;
                                                task->y = 0xff38;
                                                task->z = 0xc568;
                                                task->stepX = 0;
                                                task->stepY = 0;
                                                task->stepZ = 500;
                                            }
                                        } else {
                                            time -= 13;
                                            if (time < 35) {
                                                if (!time) {
                                                    for (i = 0; i < 10; i++) {
                                                        if (leviathanTargetMask & 1 << i) {
                                                            ShowTargetHit(i);
                                                        }
                                                    }
                                                }
                                                if (time < 20) {
                                                    for (i = 0; i < 10; i++) {
                                                        if (leviathanTargetMask & 1 << i) {
                                                            task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLeviathanSplashTask)];
                                                            GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)task + 4));
                                                            direction = leviathanAttacker->turnY + (rand() & 0x3ff) + 0x600 & 0xfff;
                                                            task->x += PsxSin(direction) * battleActorStates[i].bodyRadius >> 12;
                                                            task->y = 0xfce0;
                                                            task->z -= PsxCos(direction) * battleActorStates[i].bodyRadius >> 12;
                                                        }
                                                    }
                                                }
                                            } else {
                                                stageHideFlags = 0;
                                                myScene->state = 0xffff;
                                                UnloadSoundEffect(14, 15);
                                                UnloadSoundEffect(17, 15);
                                                UnloadSoundEffect(19, 15);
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
        myScene->frame++;
    }
}

/* WHAT IT DOES: Task that draws the ball of water in which Leviathan comes, and its bursting.
 * HOW: For 45 frames the ball is drawn twice, a smaller and a larger one, each with its own
 *      turn, while both grow and grow brighter. Then for 19 frames both are drawn as a mesh
 *      whose faces fly apart while they fade.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ball is drawn. */
/* @implements 0x005B1E05 ff7 DrawLeviathanWaterBallTask */
void DrawLeviathanWaterBallTask(void)
{
    int matrix[4];
    int ownMatrixPlace[2];
    int matrixEnd[2];
    int myI;
    s16 fade;
    EffectTask *ball;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    ball = &effectTasks[currentEffectTask];
    leviathanBallModel = GetDrawingOfSet(0, leviathanDrawings);
    if (ball->frame < 45) {
        fade = ball->frame * 240 / 45;
        if (fade < 0) {
            fade = 0;
        } else if (fade > 255) {
            fade = 255;
        }
        leviathanBallFade = fade;
        PsxRotMatrixYXZ((EffectScratchVector *)&leviathanInnerBallTurnX, (PsxMatrix *)matrix);
        scaleZ = ball->frame * 102 + 0x600;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
        *(int *)((char *)ownMatrixPlace + 2) = ball->x;
        *(int *)((char *)ownMatrixPlace + 6) = ball->y;
        *(int *)((char *)matrixEnd + 2) = ball->z;
        PsxCompMatrix((PsxMatrix *)leviathanToCamera, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&leviathanBallModel, battleOrderingTable + 112, 12, battlePacketPointer);
        PsxRotMatrixYXZ((EffectScratchVector *)&leviathanOuterBallTurnX, (PsxMatrix *)matrix);
        scaleZ = ball->frame * 136 + 0x800;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)leviathanToCamera, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&leviathanBallModel, battleOrderingTable + 112, 12, battlePacketPointer);
    } else {
        if (!battlePaused) {
            for (myI = 0; myI < leviathanShardCount; myI++) {
                leviathanShardOffsets[myI].x += leviathanShardSpeeds[myI].x;
                leviathanShardOffsets[myI].y += leviathanShardSpeeds[myI].y;
                leviathanShardOffsets[myI].z += leviathanShardSpeeds[myI].z;
            }
        }
        leviathanShardsFade = 255 - (ball->frame - 45) * 255 / 19;
        PsxRotMatrixYXZ((EffectScratchVector *)&leviathanInnerBallTurnX, (PsxMatrix *)matrix);
        scaleZ = 0x1800;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
        *(int *)((char *)ownMatrixPlace + 2) = ball->x;
        *(int *)((char *)ownMatrixPlace + 6) = ball->y;
        *(int *)((char *)matrixEnd + 2) = ball->z;
        PsxCompMatrix((PsxMatrix *)leviathanToCamera, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        battlePacketPointer = (PsxTexturedPacket *)DrawEffectMesh((ShatterDrawRequest *)leviathanShardsRequest, battleOrderingTable + 112, 12, battlePacketPointer, 0, 0, 0, (int)GetSpriteOfSet(8, leviathanDrawings));
        PsxRotMatrixYXZ((EffectScratchVector *)&leviathanOuterBallTurnX, (PsxMatrix *)matrix);
        scaleZ = 0x2000;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)leviathanToCamera, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        battlePacketPointer = (PsxTexturedPacket *)DrawEffectMesh((ShatterDrawRequest *)leviathanShardsRequest, battleOrderingTable + 112, 12, battlePacketPointer, 0, 0, 0, (int)GetSpriteOfSet(8, leviathanDrawings));
    }
    if (!battlePaused) {
        ball->frame++;
        if (ball->frame < 65) {
            leviathanInnerBallTurnX += 16;
            leviathanInnerBallTurnY += 32;
            leviathanInnerBallTurnZ += 64;
            leviathanOuterBallTurnX -= 16;
            leviathanOuterBallTurnY -= 32;
            leviathanOuterBallTurnZ -= 64;
        }
        if (ball->frame == 45) {
            PrepareLeviathanBallShards((int *)leviathanBallMesh);
        }
        if (ball->frame >= 65) {
            ball->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Works out in which direction each face of the water ball flies when it bursts.
 * HOW: The speed of a face is half of its middle, seen from the middle of the ball: a sixth of
 *      the sum of three corners, or an eighth of the sum of four. The places begin at 0. The
 *      mesh holds the corners, then the triangles and the quads, whose corners are given as
 *      offsets in bytes.
 * Entry: the mesh, or 0.
 * Exit: nothing; speeds, places and the number of faces are set. */
/* @implements 0x005B2290 ff7 PrepareLeviathanBallShards */
void PrepareLeviathanBallShards(int *mesh)
{
    int myFaceCount;
    int theCorner3;
    int shardCount;
    int oneCorner2;
    LeviathanMeshCorner *cornerList;
    int i;
    int second;
    int corner0;
    LeviathanMeshFace *nextFace;

    if (mesh) {
        cornerList = (LeviathanMeshCorner *)((int)mesh + 4);
        nextFace = (LeviathanMeshFace *)((int)cornerList + *mesh / 8 * 8);
        shardCount = 0;
        myFaceCount = nextFace->corner0;
        *(int *)&nextFace += 4;
        for (i = 0; i < myFaceCount; i++) {
            corner0 = nextFace->corner0 / 8;
            second = nextFace->corner1 / 8;
            oneCorner2 = nextFace->corner2 / 8;
            nextFace += 2;
            leviathanShardSpeeds[shardCount].x = (cornerList[corner0].x + cornerList[second].x + cornerList[oneCorner2].x) / 6;
            leviathanShardSpeeds[shardCount].y = (cornerList[corner0].y + cornerList[second].y + cornerList[oneCorner2].y) / 6;
            leviathanShardSpeeds[shardCount].z = (cornerList[corner0].z + cornerList[second].z + cornerList[oneCorner2].z) / 6;
            leviathanShardOffsets[shardCount].z = 0;
            leviathanShardOffsets[shardCount].y = 0;
            leviathanShardOffsets[shardCount].x = 0;
            shardCount++;
        }
        myFaceCount = nextFace->corner0;
        *(int *)&nextFace += 4;
        for (i = 0; i < myFaceCount; i++) {
            corner0 = nextFace->corner0 / 8;
            second = nextFace->corner1 / 8;
            oneCorner2 = nextFace->corner2 / 8;
            theCorner3 = nextFace->corner3 / 8;
            *(int *)&nextFace += 20;
            leviathanShardSpeeds[shardCount].x = (cornerList[corner0].x + cornerList[second].x + cornerList[oneCorner2].x + cornerList[theCorner3].x) / 8;
            leviathanShardSpeeds[shardCount].y = (cornerList[corner0].y + cornerList[second].y + cornerList[oneCorner2].y + cornerList[theCorner3].y) / 8;
            leviathanShardSpeeds[shardCount].z = (cornerList[corner0].z + cornerList[second].z + cornerList[oneCorner2].z + cornerList[theCorner3].z) / 8;
            leviathanShardOffsets[shardCount].z = 0;
            leviathanShardOffsets[shardCount].y = 0;
            leviathanShardOffsets[shardCount].x = 0;
            shardCount++;
        }
        leviathanShardCount = shardCount;
    }
}

/* WHAT IT DOES: Task that draws one drop of water flying to the middle where the ball forms.
 * HOW: The drop reaches the middle in 15 frames. It swings sideways, across its way and the z
 *      axis, by up to 1024. It grows brighter for 7 frames and its width and height pulse.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the drop is drawn. */
/* @implements 0x005B25A6 ff7 DrawLeviathanGatheringDropTask */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawLeviathanGatheringDropTask(void)
{
    int directionX;
    int directionY;
    int wayZ;
    int unusedHere;
    s16 place[2];
    s16 placeZ;
    MovingEffectTask *drop;
    int sideX;
    int ownSideY;
    int ownSideZ;
    int thisUnused;
    int myAxisX;
    int oneAxisY;
    int axis_z_held;
    int unused;

    drop = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!battlePaused) {
        drop->frame++;
        if (drop->frame >= 15) {
            drop->state = 0xffff;
            return;
        }
        drop->x += drop->stepX;
        drop->y += drop->stepY;
        drop->z += drop->stepZ;
    }
    directionX = drop->stepX;
    directionY = drop->stepY;
    wayZ = drop->stepZ;
    myAxisX = 0;
    oneAxisY = 0;
    axis_z_held = 0x1000;
    PsxOuterProduct0((EffectScratchWork *)&directionX, (EffectScratchWork *)&myAxisX, (EffectScratchWork *)&sideX);
    while (abs(sideX) > 0x4000 | abs(ownSideY) > 0x4000 | abs(ownSideZ) > 0x4000) {
        sideX /= 2;
        ownSideY /= 2;
        ownSideZ /= 2;
    }
    PsxVectorNormal((EffectScratchWork *)&sideX, (EffectScratchWork *)&sideX);
    place[0] = drop->x + (sideX * PsxSin(drop->frame * 136) >> 14);
    place[1] = drop->y + (ownSideY * PsxSin(drop->frame * 136) >> 14);
    placeZ = drop->z + (ownSideZ * PsxSin(drop->frame * 136) >> 14);
    leviathanDropBlue = drop->frame < 7 ? drop->frame * 18 : 128;
    leviathanDropGreen = leviathanDropBlue;
    leviathanDropRed = leviathanDropGreen;
    leviathanDropWidth = PsxSin(drop->frame * 500 & 0xfff) / 16 + 0x800;
    leviathanDropHeight = PsxCos(drop->frame * 500 & 0xfff) / 16 + 0x800;
    PlaceLeviathanSprite((EffectScratchVector *)place, 0, (PsxTurnMatrix *)&leviathanDropWidth);
    PsxSetRotMatrix((PsxTurnMatrix *)&leviathanDropWidth);
    PsxSetTransMatrix((PsxMatrixNode *)&leviathanDropWidth);
    leviathanDropTexture = GetSpriteOfSet(7, leviathanDrawings);
    battlePacketPointer = DrawEffectSprite((SpriteRectRequest *)leviathanDropRequest, battleOrderingTable + 112, 12, battlePacketPointer);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts a point of Leviathan's scene into a matrix, so that a picture there faces
 *      the camera.
 * HOW: Turns the point by the matrix from the scene to the camera and moves it along the line
 *      of sight by the given depth.
 * Entry: the point, the depth to add (0 for none), the matrix whose turn is set already.
 * Exit: the matrix with its place set. */
/* @implements 0x005B287E ff7 PlaceLeviathanSprite */
PsxTurnMatrix *PlaceLeviathanSprite(EffectScratchVector *point, int depth, PsxTurnMatrix *matrix)
{
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int unusedFlag;

    PsxSetRotMatrix((PsxTurnMatrix *)leviathanToCamera);
    PsxSetTransMatrix((PsxMatrixNode *)leviathanToCamera);
    PsxRotTrans(point, (EffectScratchWork *)((int)matrix + 18), &unusedFlag);
    if (depth) {
        PsxVectorNormal((EffectScratchWork *)((int)matrix + 18), (EffectScratchWork *)&directionX);
        matrix->transX += directionX * depth >> 12;
        matrix->transY += directionY * depth >> 12;
        matrix->transZ += oneSightZ * depth >> 12;
    }
    return matrix;
}

/* WHAT IT DOES: Task that moves and draws the 300 drops of the burst ball of water.
 * HOW: Goes through all drops that are not gone yet. It ends when none is left.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the drops are drawn. */
/* @implements 0x005B291D ff7 DrawLeviathanBurstDropsTask */
void DrawLeviathanBurstDropsTask(void)
{
    int left;
    int index;
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    left = 0;
    for (index = 0; index < 300; index++) {
        if (leviathanBurstDrops[index].state != -1) {
            DrawLeviathanBurstDrop((FallingLeviathanDrop *)((int)leviathanBurstDrops + index * 20));
            left++;
        }
    }
    if (!left) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Moves and draws one drop of the burst ball of water.
 * HOW: The drop falls faster by 12 a frame and loses an eighth of its sideways speed; it is
 *      gone when it reaches the ground. The speed also changes while the battle is paused, only
 *      the place does not. Its width and height are taken from a number that nothing changes,
 *      so they do not pulse.
 * Entry: the drop.
 * Exit: nothing; the drop is moved and drawn. */
/* @implements 0x005B299E ff7 DrawLeviathanBurstDrop */
void DrawLeviathanBurstDrop(FallingLeviathanDrop *drop)
{
    if (!battlePaused && (drop->x += drop->speedX, drop->y += drop->speedY, drop->z += drop->speedZ, drop->y >= 0)) {
        drop->state = 0xffff;
    } else {
        drop->speedY += 12;
        drop->speedX -= drop->speedX >> 3;
        drop->speedZ -= drop->speedZ >> 3;
        leviathanBurstDropWidth = PsxSin(drop->pulseTime * 500 & 0xfff) / 16 + 0x600;
        leviathanBurstDropHeight = PsxCos(drop->pulseTime * 500 & 0xfff) / 16 + 0x600;
        PlaceLeviathanSprite((EffectScratchVector *)((int)drop + 4), 0, (PsxTurnMatrix *)&leviathanBurstDropWidth);
        PsxSetRotMatrix((PsxTurnMatrix *)&leviathanBurstDropWidth);
        PsxSetTransMatrix((PsxMatrixNode *)&leviathanBurstDropWidth);
        leviathanBurstDropTexture = GetSpriteOfSet(7, leviathanDrawings);
        battlePacketPointer = DrawEffectSprite((SpriteRectRequest *)leviathanBurstDropRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    }
}

/* WHAT IT DOES: Task that draws the model test.rsd round the place where Leviathan stands, from
 *      the burst of the ball until the tidal wave.
 * HOW: The model grows and shrinks by a thirty-second part. After 135 frames it is drawn at the
 *      far end of the depth table, behind everything, and after 168 it ends. What the model
 *      shows is not known.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the model is drawn. */
/* @implements 0x005B2B16 ff7 DrawLeviathanPulsingModelTask */
void DrawLeviathanPulsingModelTask(void)
{
    EffectTask *thisTask;
    int matrix[8];
    int time;

    thisTask = &effectTasks[currentEffectTask];
    leviathanPulsingModel = GetDrawingOfSet(3, leviathanDrawings);
    leviathanPulsingScaleZ = (PsxSin(thisTask->frame * 64 & 0xfff) >> 5) + 0x1000;
    leviathanPulsingScaleY = leviathanPulsingScaleZ;
    leviathanPulsingScaleX = leviathanPulsingScaleY;
    PsxCompMatrix((PsxMatrix *)leviathanToCamera, (char *)&leviathanPulsingScaleX, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    time = thisTask->frame - 135;
    if (time < 0) {
        leviathanPulsingFlags = 0;
        leviathanPulsingFade = 128;
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&leviathanPulsingModel, battleOrderingTable + 112, 12, battlePacketPointer);
    } else {
        time -= 33;
        if (time < 0) {
            leviathanPulsingFlags = 0;
            leviathanPulsingFade = 128;
        } else {
            thisTask->state = 0xffff;
            return;
        }
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&leviathanPulsingModel, battleOrderingTable + 0x406c, 0, battlePacketPointer);
    }
    if (!battlePaused) {
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Task that draws the two waves that rise out of the ground and come nearer,
 *      before the tidal wave.
 * HOW: Both rise by 93 a frame for 45 frames; the first one also turns about the x axis, the
 *      second one rises a little higher. Their place in the depth table is that of the first
 *      wave's middle.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the waves are drawn. */
/* @implements 0x005B2C7A ff7 DrawLeviathanRisingWavesTask */
void DrawLeviathanRisingWavesTask(void)
{
    int theDepth;
    PsxTurnMatrix *cameraMatrix;
    PsxMatrix *matrix;
    int screenPlace;
    ShownEffectTask *oneTask;

    oneTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    leviathanFirstWaveModel = GetDrawingOfSet(1, leviathanDrawings);
    leviathanSecondWaveModel = GetDrawingOfSet(2, leviathanDrawings);
    matrix = (PsxMatrix *)GetScratchpad(0);
    cameraMatrix = (PsxTurnMatrix *)((int)matrix + 30);
    PsxSetRotMatrix((PsxTurnMatrix *)leviathanToCamera);
    PsxSetTransMatrix((PsxMatrixNode *)leviathanToCamera);
    PsxRotMatrixYXZ((EffectScratchVector *)&leviathanFirstWaveAngle, matrix);
    matrix->transX = oneTask->x;
    matrix->transY = 0x1000 - oneTask->frame * 93;
    matrix->transZ = oneTask->z;
    PsxCompMatrix((PsxMatrix *)leviathanToCamera, (char *)matrix, (PsxMatrixNode *)cameraMatrix);
    PsxSetRotMatrix(cameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrix);
    theDepth = PsxRotTransPers((EffectScratchVector *)leviathanWaveOrigin, (EffectScratchVector *)&screenPlace, &screenPlace, &screenPlace);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&leviathanFirstWaveModel, battleOrderingTable + (theDepth >> 2) * 4 + 116, 0, battlePacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)leviathanSecondWaveAngles, matrix);
    matrix->transY -= oneTask->frame * 100 / 45;
    PsxCompMatrix((PsxMatrix *)leviathanToCamera, (char *)matrix, (PsxMatrixNode *)cameraMatrix);
    PsxSetRotMatrix(cameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&leviathanSecondWaveModel, battleOrderingTable + (theDepth >> 2) * 4 + 112, 0, battlePacketPointer);
    if (!battlePaused) {
        leviathanFirstWaveAngle -= 64;
        oneTask->z += oneTask->stepZ;
        oneTask->frame++;
        if (oneTask->frame >= 45) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that draws the tidal wave that runs over the targets.
 * HOW: For 13 frames its corners change through the shapes of the wave, a new one every second
 *      frame. It moves by 500 a frame. After 33 frames the second model takes over and fades
 *      for 15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the wave is drawn. */
/* @implements 0x005B2E88 ff7 DrawLeviathanTidalWaveTask */
void DrawLeviathanTidalWaveTask(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int spare[4];
    ShownEffectTask *taskUsed;
    int cameraMatrixHere[9];
    ModelDrawRequest *request;

    taskUsed = (ShownEffectTask *)&effectTasks[currentEffectTask];
    leviathanTidalWaveModel = GetDrawingOfSet(4, leviathanDrawings);
    leviathanFadingWaveModel = GetDrawingOfSet(5, leviathanDrawings);
    if (!battlePaused && taskUsed->frame < 13) {
        if (!(taskUsed->frame % 2)) {
            leviathanWaveShape = taskUsed->frame / 2 + 1;
            ForEachVertexWithNormal((int)AimLeviathanWaveCorner, (DrawnPolygonSet *)leviathanTidalWaveModel->contents);
        }
        ForEachVertexWithNormal((int)MoveLeviathanWaveCorner, (DrawnPolygonSet *)leviathanTidalWaveModel->contents);
        ForEachVertexWithNormal((int)MoveLeviathanWaveCorner, (DrawnPolygonSet *)leviathanFadingWaveModel->contents);
    }
    PsxRotMatrixYXZ((EffectScratchVector *)leviathanTidalWaveAngles, (PsxMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = taskUsed->x;
    *(int *)((char *)placeXY + 6) = taskUsed->y;
    *(int *)((char *)placeZ + 2) = taskUsed->z;
    PsxCompMatrix((PsxMatrix *)leviathanToCamera, (char *)matrix, (PsxMatrixNode *)cameraMatrixHere);
    if (taskUsed->frame >= 33) {
        PsxSetFarColour(0, 0, 0);
        leviathanTidalWaveFlags = 200;
        leviathanTidalWaveFade = (taskUsed->frame - 33 << 12) / 15;
        request = (ModelDrawRequest *)&leviathanFadingWaveModel;
    } else {
        leviathanTidalWaveFlags = 192;
        leviathanTidalWaveFade = 0;
        request = (ModelDrawRequest *)&leviathanTidalWaveModel;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)cameraMatrixHere);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrixHere);
    battlePacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        taskUsed->z += taskUsed->stepZ;
        taskUsed->frame++;
        if (taskUsed->frame >= 48) {
            taskUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that plays the splash of the wave on a target.
 * HOW: Draws one frame of the sprite after the other, 500 nearer to the camera and at twice the
 *      size, until the last one.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the splash is drawn. */
/* @implements 0x005B307F ff7 DrawLeviathanSplashTask */
void DrawLeviathanSplashTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    leviathanSplashAnimation = GetSecondOfSet(6, leviathanDrawings);
    leviathanSplashTexture = GetSpriteOfSet(6, leviathanDrawings);
    leviathanSplashFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, -500);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&leviathanSplashAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && leviathanSplashAnimation) {
        task->frame++;
        if (task->frame >= leviathanSplashAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
