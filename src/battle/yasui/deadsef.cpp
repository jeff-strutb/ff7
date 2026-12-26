#include "game.h"

/* WHAT IT DOES: Loads the models, sprites and sounds of the death of the last boss.
 * HOW: Loads the set of drawings from the folder SUMMON/LASTBOSS, with keep kind 0, unless it
 *      is there already or the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the set is noted. */
/* @implements 0x00451F90 ff7 LoadDeadSephirothDrawings */
void LoadDeadSephirothDrawings(void)
{
    int entryCount;
    int pathBuffer[50];
    int pool;
    int optionWords[3];
    TextureSetOptions *options;
    void *tableHeld;

    if (battleResources && !deadSephirothDrawings) {
        entryCount = 6;
        tableHeld = deadSephirothDrawingFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("SUMMON/LASTBOSS", pathBuffer);
        LoadDrawingSet((void *)entryCount, tableHeld, options, (int *)&deadSephirothDrawings, (void *)pool);
        LoadSoundSets(deadSephirothSoundSets);
    }
}

/* WHAT IT DOES: Starts the scene in which Sephiroth, the last boss, breaks up into light.
 * HOW: Sets the matrices of the scene to no turn, loads the drawings and the boss's model file
 *      and starts the scene.
 * Entry: the mask of the targets, the slot of the attacker; neither changes the scene.
 * Exit: nothing; the scene is running. */
/* @implements 0x00452031 ff7 StartDeadSephirothScene */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StartDeadSephirothScene(int targetMask, int attacker)
{
    memset(&deadSephirothSceneMatrix, 0, 30);
    deadSephirothSceneScaleZ = 0x1000;
    deadSephirothSceneScaleY = deadSephirothSceneScaleZ;
    deadSephirothSceneMatrix = deadSephirothSceneScaleY;
    deadSephirothRayZ = 0;
    deadSephirothRayY = deadSephirothRayZ;
    deadSephirothRayX = deadSephirothRayY;
    *(Block30 *)deadSephirothBodyMatrix = *(Block30 *)&deadSephirothSceneMatrix;
    deadSephirothRayDebt = 0;
    deadSephirothRayAngle = 0;
    deadSephirothGlintDebt = 0;
    LoadDeadSephirothDrawings();
    deadSephirothMeshes = LoadDeadSephirothMeshes();
    StageDeadSephirothScene(targetMask, attacker);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the scene at the boss's body and starts its tasks.
 * HOW: The middle body part of actor 4 is the place of the scene. The party's scripts are
 *      halted and the party is hidden. The menu text goes away and a sound is played.
 * Entry: two values that are not used.
 * Exit: nothing; the tasks are running. */
/* @implements 0x004520E0 ff7 StageDeadSephirothScene */
void StageDeadSephirothScene(int targetMask, int attacker)
{
    int member;

    GetActorBonePosition(4, firstEnemyCentrePart, (PointWork *)&deadSephirothMiddleX);
    deadSephirothRayX = deadSephirothMiddleX;
    deadSephirothSceneX = deadSephirothRayX;
    deadSephirothRayY = deadSephirothMiddleY;
    deadSephirothSceneY = deadSephirothRayY;
    deadSephirothRayZ = deadSephirothMiddleZ;
    deadSephirothSceneZ = deadSephirothRayZ;
    StartEffectTask((int)LeadDeadSephirothScene);
    for (member = 0; member < 3; member++) {
        battleActorStates[member].displayFlags |= 2;
        battleActorStates[member].displayFlags |= 4;
    }
    StartDeadSephirothCameraScript((int)deadSephirothCameraScript, (int)&deadSephirothSceneMatrix, 0);
    cinematicEffectActive = 1;
    PlayEffectSound(33, 64, 0);
}

/* WHAT IT DOES: Starts the task that moves the camera through the death of the last boss.
 * HOW: Gives the task the script, the matrix that turns the scene's own places into battle
 *      places, and the slot of the attacker.
 * Entry: the script, the matrix, the slot of the attacker.
 * Exit: nothing; the task is running. */
/* @implements 0x004521DD ff7 StartDeadSephirothCameraScript */
void StartDeadSephirothCameraScript(int scriptArg, int sceneMatrix, s16 attacker)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunDeadSephirothCameraScript)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = attacker;
}

/* WHAT IT DOES: Task that moves the camera and the point it looks at through the death of the
 *      last boss, after a script.
 * HOW: The eye and the point looked at each have a track. Words are read until both tracks have
 *      frames left; bit 0x40 of a command picks the eye. Commands: 0 wait, 1 set the place, 2
 *      move in a straight line, 3 move so that the distance to the other point changes evenly,
 *      4 move with a constant change of speed so that the goal is reached, 5 move with a soft
 *      start or end, 6 follow an actor or one of its bones (actor 0 stands for the attacker),
 *      counting the place from there without a jump, 7 follow nothing, 8 set the distance of
 *      the projection, 9 leave the point alone for a time. Any other word ends the task. At
 *      last both places are turned by the scene's matrix and handed to the battle camera, with
 *      the followed actor's place added. While the battle is paused the script stands still,
 *      but the camera is still set.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the camera of the battle is set. */
/* @implements 0x0045221D ff7 RunDeadSephirothCameraScript */
void RunDeadSephirothCameraScript(void)
{
    s16 scriptWord;
    int curUnused[66];
    int flagPlace;
    PsxShortVector *otherEnd;
    int notUsed;
    EffectScratchVector *direction;
    int trackIndex;
    int flag;
    ScriptedEffectTask *cameraTask;
    ScratchCorners *turned;
    int progress;

    cameraTask = (ScriptedEffectTask *)&effectTasks[currentEffectTask];
    direction = (EffectScratchVector *)GetScratchpad(0);
    otherEnd = (PsxShortVector *)((int)direction + 8);
    turned = (ScratchCorners *)((int)otherEnd + 8);
    flagPlace = (int)turned + 16;
    if (!battlePaused) {
        if (!cameraTask->frame) {
            deadSephirothCameraEyeFramesLeft = 0;
            deadSephirothCameraTargetFramesLeft = 0;
            deadSephirothCameraEyeActor = 0xffff;
            deadSephirothCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!deadSephirothCameraEyeFramesLeft || !deadSephirothCameraTargetFramesLeft) {
            scriptWord = *cameraTask->script;
            cameraTask->script++;
            if (scriptWord & 0x40) {
                deadSephirothCameraTrack = (DeadSephirothCameraTrack *)&deadSephirothCameraEyeCommand;
                deadSephirothOtherCameraTrack = (DeadSephirothCameraTrack *)&deadSephirothCameraTargetCommand;
            } else {
                deadSephirothCameraTrack = (DeadSephirothCameraTrack *)&deadSephirothCameraTargetCommand;
                deadSephirothOtherCameraTrack = (DeadSephirothCameraTrack *)&deadSephirothCameraEyeCommand;
            }
            deadSephirothCameraTrack->command = scriptWord & ~0xc0;
            switch ((u32)deadSephirothCameraTrack->command) {
            case 0:
                deadSephirothCameraTrack->framesLeft = ReadDeadSephirothCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                deadSephirothCameraTrack->x = *cameraTask->script;
                cameraTask->script++;
                deadSephirothCameraTrack->y = *cameraTask->script;
                cameraTask->script++;
                deadSephirothCameraTrack->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                deadSephirothCameraTrack->framesLeft = ReadDeadSephirothCameraFrames((int *)((int)cameraTask + 12));
                deadSephirothCameraTrack->stepX = (*cameraTask->script - deadSephirothCameraTrack->x) / deadSephirothCameraTrack->framesLeft;
                cameraTask->script++;
                deadSephirothCameraTrack->stepY = (*cameraTask->script - deadSephirothCameraTrack->y) / deadSephirothCameraTrack->framesLeft;
                cameraTask->script++;
                deadSephirothCameraTrack->stepZ = (*cameraTask->script - deadSephirothCameraTrack->z) / deadSephirothCameraTrack->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                direction->x = deadSephirothOtherCameraTrack->x - deadSephirothCameraTrack->x;
                direction->y = deadSephirothOtherCameraTrack->y - deadSephirothCameraTrack->y;
                direction->z = deadSephirothOtherCameraTrack->z - deadSephirothCameraTrack->z;
                deadSephirothCameraTrack->progress = PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
                *(Block8 *)((char *)deadSephirothCameraTrack + 24) = *(Block8 *)((char *)deadSephirothCameraTrack + 16);
                deadSephirothCameraTrack->framesLeft = ReadDeadSephirothCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script;
                cameraTask->script++;
                direction->y = *cameraTask->script;
                cameraTask->script++;
                direction->z = *cameraTask->script;
                cameraTask->script++;
                deadSephirothCameraTrack->stepX = (direction->x - deadSephirothCameraTrack->x) / deadSephirothCameraTrack->framesLeft;
                deadSephirothCameraTrack->stepY = (direction->y - deadSephirothCameraTrack->y) / deadSephirothCameraTrack->framesLeft;
                deadSephirothCameraTrack->stepZ = (direction->z - deadSephirothCameraTrack->z) / deadSephirothCameraTrack->framesLeft;
                switch (deadSephirothOtherCameraTrack->command) {
                case 2:
                    otherEnd->x = deadSephirothOtherCameraTrack->x + deadSephirothOtherCameraTrack->stepX * deadSephirothCameraTrack->framesLeft;
                    otherEnd->y = deadSephirothOtherCameraTrack->y + deadSephirothOtherCameraTrack->stepY * deadSephirothCameraTrack->framesLeft;
                    otherEnd->z = deadSephirothOtherCameraTrack->z + deadSephirothOtherCameraTrack->stepZ * deadSephirothCameraTrack->framesLeft;
                    break;
                default:
                    otherEnd->x = deadSephirothOtherCameraTrack->x;
                    otherEnd->y = deadSephirothOtherCameraTrack->y;
                    otherEnd->z = deadSephirothOtherCameraTrack->z;
                }
                direction->x -= otherEnd->x;
                direction->y -= otherEnd->y;
                direction->z -= otherEnd->z;
                deadSephirothCameraTrack->progressStep = (PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z) - deadSephirothCameraTrack->progress) / deadSephirothCameraTrack->framesLeft;
                break;
            case 4:
                deadSephirothCameraTrack->framesLeft = ReadDeadSephirothCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script - deadSephirothCameraTrack->x;
                cameraTask->script++;
                direction->y = *cameraTask->script - deadSephirothCameraTrack->y;
                cameraTask->script++;
                direction->z = *cameraTask->script - deadSephirothCameraTrack->z;
                cameraTask->script++;
                deadSephirothCameraTrack->baseX = (direction->x - deadSephirothCameraTrack->stepX * deadSephirothCameraTrack->framesLeft) * 2 / (deadSephirothCameraTrack->framesLeft * deadSephirothCameraTrack->framesLeft);
                deadSephirothCameraTrack->baseY = (direction->y - deadSephirothCameraTrack->stepY * deadSephirothCameraTrack->framesLeft) * 2 / (deadSephirothCameraTrack->framesLeft * deadSephirothCameraTrack->framesLeft);
                deadSephirothCameraTrack->baseZ = (direction->z - deadSephirothCameraTrack->stepZ * deadSephirothCameraTrack->framesLeft) * 2 / (deadSephirothCameraTrack->framesLeft * deadSephirothCameraTrack->framesLeft);
                break;
            case 5:
                deadSephirothCameraTrack->framesLeft = ReadDeadSephirothCameraFrames((int *)((int)cameraTask + 12));
                deadSephirothCameraTrack->easing = *cameraTask->script;
                cameraTask->script++;
                deadSephirothCameraTrack->progress = 0;
                deadSephirothCameraTrack->progressStep = 0x1000 / deadSephirothCameraTrack->framesLeft;
                deadSephirothCameraTrack->baseX = deadSephirothCameraTrack->x;
                deadSephirothCameraTrack->baseY = deadSephirothCameraTrack->y;
                deadSephirothCameraTrack->baseZ = deadSephirothCameraTrack->z;
                deadSephirothCameraTrack->stepX = *cameraTask->script - deadSephirothCameraTrack->x;
                cameraTask->script++;
                deadSephirothCameraTrack->stepY = *cameraTask->script - deadSephirothCameraTrack->y;
                cameraTask->script++;
                deadSephirothCameraTrack->stepZ = *cameraTask->script - deadSephirothCameraTrack->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(deadSephirothCameraTrack->actor = *cameraTask->script++)) {
                    deadSephirothCameraTrack->actor = cameraTask->actorOrPage;
                }
                deadSephirothCameraTrack->bone = *cameraTask->script;
                cameraTask->script++;
                GetDeadSephirothScenePlace(deadSephirothCameraTrack->actor, deadSephirothCameraTrack->bone, (DeadSephirothSceneMatrix *)cameraTask->parentMatrix, (PointWork *)direction);
                deadSephirothCameraTrack->x -= direction->x;
                deadSephirothCameraTrack->y -= direction->y;
                deadSephirothCameraTrack->z -= direction->z;
                break;
            case 7:
                GetDeadSephirothScenePlace(deadSephirothCameraTrack->actor, deadSephirothCameraTrack->bone, (DeadSephirothSceneMatrix *)cameraTask->parentMatrix, (PointWork *)direction);
                deadSephirothCameraTrack->x += direction->x;
                deadSephirothCameraTrack->y += direction->y;
                deadSephirothCameraTrack->z += direction->z;
                deadSephirothCameraTrack->actor = 0xffff;
                break;
            case 9:
                deadSephirothCameraTrack->framesLeft = ReadDeadSephirothCameraFrames((int *)((int)cameraTask + 12));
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
        deadSephirothCameraTrack = (DeadSephirothCameraTrack *)&deadSephirothCameraEyeCommand;
        deadSephirothOtherCameraTrack = (DeadSephirothCameraTrack *)&deadSephirothCameraTargetCommand;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch ((u32)deadSephirothCameraTrack->command) {
            case 0:
                break;
            case 4:
                deadSephirothCameraTrack->stepX += deadSephirothCameraTrack->baseX;
                deadSephirothCameraTrack->stepY += deadSephirothCameraTrack->baseY;
                deadSephirothCameraTrack->stepZ += deadSephirothCameraTrack->baseZ;
            case 2:
                deadSephirothCameraTrack->x += deadSephirothCameraTrack->stepX;
                deadSephirothCameraTrack->y += deadSephirothCameraTrack->stepY;
                deadSephirothCameraTrack->z += deadSephirothCameraTrack->stepZ;
                break;
            case 3:
                deadSephirothCameraTrack->baseX += deadSephirothCameraTrack->stepX;
                deadSephirothCameraTrack->baseY += deadSephirothCameraTrack->stepY;
                deadSephirothCameraTrack->baseZ += deadSephirothCameraTrack->stepZ;
                deadSephirothCameraTrack->progress += deadSephirothCameraTrack->progressStep;
                *(int *)turned = deadSephirothOtherCameraTrack->x - deadSephirothCameraTrack->baseX;
                *(int *)((char *)turned + 4) = deadSephirothOtherCameraTrack->y - deadSephirothCameraTrack->baseY;
                *(int *)((char *)turned + 8) = deadSephirothOtherCameraTrack->z - deadSephirothCameraTrack->baseZ;
                PsxVectorNormalS((EffectScratchWork *)turned, direction);
                deadSephirothCameraTrack->x = deadSephirothOtherCameraTrack->x - (direction->x * deadSephirothCameraTrack->progress >> 12);
                deadSephirothCameraTrack->y = deadSephirothOtherCameraTrack->y - (direction->y * deadSephirothCameraTrack->progress >> 12);
                deadSephirothCameraTrack->z = deadSephirothOtherCameraTrack->z - (direction->z * deadSephirothCameraTrack->progress >> 12);
                break;
            case 5:
                deadSephirothCameraTrack->progress += deadSephirothCameraTrack->progressStep;
                progress = deadSephirothCameraTrack->progress;
                progress = EaseDeadSephirothProgress(progress, deadSephirothCameraTrack->easing);
                deadSephirothCameraTrack->x = deadSephirothCameraTrack->baseX + (deadSephirothCameraTrack->stepX * progress >> 12);
                deadSephirothCameraTrack->y = deadSephirothCameraTrack->baseY + (deadSephirothCameraTrack->stepY * progress >> 12);
                deadSephirothCameraTrack->z = deadSephirothCameraTrack->baseZ + (deadSephirothCameraTrack->stepZ * progress >> 12);
            }
            deadSephirothCameraTrack->framesLeft--;
            deadSephirothCameraTrack = (DeadSephirothCameraTrack *)&deadSephirothCameraTargetCommand;
            deadSephirothOtherCameraTrack = (DeadSephirothCameraTrack *)&deadSephirothCameraEyeCommand;
        }
    }
    if (cameraTask->parentMatrix) {
        if (deadSephirothCameraEyeCommand != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (deadSephirothCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&deadSephirothCameraEyeX, (EffectScratchWork *)turned, &flag);
            } else {
                GetDeadSephirothScenePlace(deadSephirothCameraEyeActor, deadSephirothCameraEyeBone, (DeadSephirothSceneMatrix *)cameraTask->parentMatrix, (PointWork *)direction);
                direction->x += deadSephirothCameraEyeX;
                direction->y += deadSephirothCameraEyeY;
                direction->z += deadSephirothCameraEyeZ;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                PsxRotTrans(direction, (EffectScratchWork *)turned, &flag);
            }
            cameraEyeX = turned->corner0X;
            cameraEyeY = turned->corner0Z;
            cameraEyeZ = turned->corner1X;
        }
        if (deadSephirothCameraTargetCommand != 9) {
            if (deadSephirothCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&deadSephirothCameraTargetX, (EffectScratchWork *)turned, &flag);
            } else {
                GetDeadSephirothScenePlace(deadSephirothCameraTargetActor, deadSephirothCameraTargetBone, (DeadSephirothSceneMatrix *)cameraTask->parentMatrix, (PointWork *)direction);
                direction->x += deadSephirothCameraTargetX;
                direction->y += deadSephirothCameraTargetY;
                direction->z += deadSephirothCameraTargetZ;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                PsxRotTrans(direction, (EffectScratchWork *)turned, &flag);
            }
            cameraTargetX = turned->corner0X;
            cameraTargetY = turned->corner0Z;
            cameraTargetZ = turned->corner1X;
        }
    } else {
        if (deadSephirothCameraEyeCommand != 9) {
            *(int *)&cameraEyeX = deadSephirothCameraEyeX;
            *(int *)&cameraEyeZ = deadSephirothCameraEyeZ;
        }
        if (deadSephirothCameraTargetCommand != 9) {
            *(int *)&cameraTargetX = deadSephirothCameraTargetX;
            *(int *)&cameraTargetZ = deadSephirothCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script of the death of the last boss.
 * HOW: A word below 0 is not the number itself but picks one of the values kept for the script.
 *      Nothing sets those values.
 * Entry: the address of the script pointer, which moves on by one word.
 * Exit: the number of frames. */
/* @implements 0x004531CF ff7 ReadDeadSephirothCameraFrames */
s16 ReadDeadSephirothCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = deadSephirothCameraScriptValues[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress so that a movement of the death of the last boss ends or
 *      starts softly.
 * HOW: Puts the progress through a quarter of a sine as often as the high byte of the strength
 *      says, and mixes the result with the even progress by the low byte. Above 0 the movement
 *      slows down at its end, below 0 it starts slowly. With strength 0 the part comes back as
 *      it is.
 * Entry: the progress, 0x1000 being the whole; the strength.
 * Exit: the new progress. */
/* @implements 0x00453209 ff7 EaseDeadSephirothProgress */
int EaseDeadSephirothProgress(int progress, int strength)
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
    } else if (strength < 0) {
        strength = -strength;
        weight = strength >> 8;
        progress = 0x1000 - progress;
        for (i = 0; i < weight; i++) {
            progress = PsxSin(progress / 4);
        }
        progress = 0x1000 - progress;
    } else {
        return progress;
    }
    weight = (strength & 0xff) + 1;
    progress = progress * weight + evenProgress * (256 - weight) >> 8;
    return progress;
}

/* WHAT IT DOES: Gives the place of an actor, or of one of its bones, as seen from the scene of
 *      the last boss.
 * HOW: Takes off the place of the scene and turns the rest back by the scene's matrix. The
 *      shift of the matrix is read as short words.
 * Entry: the actor, the bone or -1 for the actor's own place, the matrix of the scene, the
 *        vector for the result.
 * Exit: nothing; the vector is set. */
/* @implements 0x004532F5 ff7 GetDeadSephirothScenePlace */
void GetDeadSephirothScenePlace(int actor, int bone, DeadSephirothSceneMatrix *sceneMatrix, PointWork *place)
{
    int inverse[8];

    if (bone != -1) {
        GetActorBonePosition(actor, bone, place);
    } else {
        place->x = battleActorStates[actor].x;
        place->y = battleActorStates[actor].y;
        place->z = battleActorStates[actor].z;
    }
    place->x -= sceneMatrix->shiftX;
    place->y -= sceneMatrix->shiftY;
    place->z -= sceneMatrix->shiftZ;
    PsxTransposeMatrix((int)sceneMatrix, (PsxTurnMatrix *)inverse);
    PsxApplyMatrixSV((PsxMatrix *)inverse, (EffectScratchVector *)place, place);
}

/* WHAT IT DOES: Task that leads the death of the last boss: it starts every part of the scene
 *      at its time.
 * HOW: Frame 0: the stage grows dark, flashes begin and the boss glows white, brighter and
 *      weaker three times in 200 frames. Frame 60: rays of light and glints. Frame 199: the
 *      boss is cut into single faces and hidden. Frame 200: the faces drift away. Frame 650:
 *      the screen turns white. Frame 710: the actors' scripts go on, but the actors stay
 *      hidden, and the model file and the sounds are freed. It stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the parts of the scene are started. */
/* @implements 0x004533C0 ff7 LeadDeadSephirothScene */
void LeadDeadSephirothScene(void)
{
    int newTask;
    int member;
    EffectTask *theScene;
    int time;

    theScene = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        time = theScene->frame;
        if (time < 200) {
            if (!time) {
                stageColourRed = 0;
                stageColourGreen = 0;
                stageColourBlue = 0;
                FadeStageBrightness(0x400, 10);
                firstEnemyVisualFlags |= 2;
                StartEffectTask((int)FlashDeadSephirothTask);
                firstEnemyRed = 255;
                firstEnemyGreen = 255;
                firstEnemyBlue = 255;
                firstEnemyTransparency = 0;
            }
            if (time == 60) {
                StartEffectTask((int)StartDeadSephirothRaysTask);
            }
            if (time == 60) {
                StartEffectTask((int)StartDeadSephirothGlintsTask);
            }
            if (time == 199) {
                CutDeadSephiroth();
                firstEnemyDisplayFlags |= 2;
                firstEnemyDisplayFlags |= 4;
                firstEnemyVisualFlags &= 0xfffd;
            }
            firstEnemyTransparency = (PsxSin((time << 12) * 3 / 200 + 0xc00) + 0x1000) / 2 * 0x800 >> 12;
        } else {
            time -= 200;
            if (time < 510) {
                if (!time) {
                    newTask = StartEffectTask((int)DissolveDeadSephirothTask) * 32 + (int)&effectTasks[0].state;
                }
                if (time == 450) {
                    StartDrawTask((int)WhitenDeadSephirothScreenTask);
                }
            } else {
                firstEnemyDisplayFlags &= 0xfd;
                firstEnemyDisplayFlags |= 4;
                for (member = 0; member < 3; member++) {
                    battleActorStates[member].displayFlags &= 0xfd;
                    battleActorStates[member].displayFlags |= 4;
                }
                cinematicEffectActive = 0;
                theScene->state = 0xffff;
                FreeMemory((int)deadSephirothFile, "C:\\FF7\\src\\battle\\yasui\\deadsef.cpp", 719);
                FreeMemory(deadSephirothMeshes, "C:\\FF7\\src\\battle\\yasui\\deadsef.cpp", 720);
                deadSephirothFile = 0;
                deadSephirothMeshes = 0;
                UnloadSoundEffect(730, 15);
                UnloadSoundEffect(731, 15);
            }
        }
        theScene->frame++;
    }
}

/* WHAT IT DOES: Cuts the boss's body as it stands into its single faces.
 * HOW: Goes through all body parts and works out the corners of their faces in the battle. Each
 *      of the 2428 faces gets the frame at which it comes loose, later the greater its place
 *      along z is and with a random part of up to 24 frames, and a small speed.
 * Entry: nothing.
 * Exit: nothing; the lists of the faces are set. */
/* @implements 0x00453655 ff7 CutDeadSephiroth */
void CutDeadSephiroth(void)
{
    DeadSephirothBody *boss;
    int partMatrix[8];
    int faceCount;
    int theI;

    boss = (DeadSephirothBody *)firstEnemyState;
    faceCount = 0;
    for (theI = 0; theI < boss->partCount; theI++) {
        if (*(int *)((char *)deadSephirothMeshes + theI * 4)) {
            GetActorBoneMatrix(4, theI + 1, (PsxTurnMatrix *)((int)boss + theI * 52 + 372));
            MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)((int)boss + theI * 52 + 372), (PsxTurnMatrix *)partMatrix);
            PsxSetRotMatrix((PsxTurnMatrix *)partMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)partMatrix);
            faceCount = CutDeadSephirothPart((int *)*(int *)((char *)deadSephirothMeshes + theI * 4), faceCount);
        }
    }
    for (theI = 0; theI < 0x97c; theI++) {
        deadSephirothFaceTimings[theI].startFrame = (deadSephirothFacePlaces[theI].z + rand() % 200 + 0xe74) * 450 / 0xe74;
        deadSephirothFaceTimings[theI].speedZ = -(rand() % 5);
        deadSephirothFaceFades[theI] = 0;
    }
}

/* WHAT IT DOES: Works out the corners of all faces of one body part of the boss.
 * HOW: Goes through the four lists of the mesh: triangles, quads, triangles, quads, of 16, 20,
 *      20 and 24 bytes. The middle of a face is kept as its place, the corners as distances
 *      from the middle.
 * Entry: the mesh, the number of its first face.
 * Exit: the number after the last face. */
/* @implements 0x00453799 ff7 CutDeadSephirothPart */
int CutDeadSephirothPart(int *mesh, int face)
{
    int j;
    int i;
    s16 *faceWords;
    int spare;
    int count;
    int thisUnused;
    int thisCorners;
    int unused[2];

    if (!(deadSephirothCutScratchSet & 1)) {
        deadSephirothCutScratchSet |= 1;
        deadSephirothCutScratch = (EffectScratchWork *)GetScratchpad(192);
    }
    thisCorners = (int)mesh + 4;
    faceWords = (s16 *)(thisCorners + *mesh);
    count = *faceWords;
    faceWords += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 3; j++) {
            PsxRotTrans((EffectScratchVector *)(thisCorners + faceWords[j]), (EffectScratchWork *)((int)deadSephirothCutScratch + j * 16), (int *)((int)deadSephirothCutScratch + 64));
        }
        deadSephirothFacePlaces[face].x = (deadSephirothCutScratch->x + deadSephirothCutScratch->secondX + deadSephirothCutScratch->thirdX) / 3;
        deadSephirothFacePlaces[face].y = (deadSephirothCutScratch->y + deadSephirothCutScratch->secondY + deadSephirothCutScratch->thirdY) / 3;
        deadSephirothFacePlaces[face].z = (deadSephirothCutScratch->z + deadSephirothCutScratch->secondZ + deadSephirothCutScratch->thirdZ) / 3;
        for (j = 0; j < 3; j++) {
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8) = *(int *)((char *)deadSephirothCutScratch + j * 16) - deadSephirothFacePlaces[face].x;
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 2) = *(int *)((char *)deadSephirothCutScratch + j * 16 + 4) - deadSephirothFacePlaces[face].y;
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 4) = *(int *)((char *)deadSephirothCutScratch + j * 16 + 8) - deadSephirothFacePlaces[face].z;
        }
        faceWords += 8;
        face++;
    }
    count = *faceWords;
    faceWords += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 4; j++) {
            PsxRotTrans((EffectScratchVector *)(thisCorners + faceWords[j]), (EffectScratchWork *)((int)deadSephirothCutScratch + j * 16), (int *)((int)deadSephirothCutScratch + 64));
        }
        deadSephirothFacePlaces[face].x = (deadSephirothCutScratch->x + deadSephirothCutScratch->secondX + deadSephirothCutScratch->thirdX + deadSephirothCutScratch->fourthX) / 4;
        deadSephirothFacePlaces[face].y = (deadSephirothCutScratch->y + deadSephirothCutScratch->secondY + deadSephirothCutScratch->thirdY + deadSephirothCutScratch->fourthY) / 4;
        deadSephirothFacePlaces[face].z = (deadSephirothCutScratch->z + deadSephirothCutScratch->secondZ + deadSephirothCutScratch->thirdZ + deadSephirothCutScratch->fourthZ) / 4;
        for (j = 0; j < 4; j++) {
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8) = *(int *)((char *)deadSephirothCutScratch + j * 16) - deadSephirothFacePlaces[face].x;
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 2) = *(int *)((char *)deadSephirothCutScratch + j * 16 + 4) - deadSephirothFacePlaces[face].y;
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 4) = *(int *)((char *)deadSephirothCutScratch + j * 16 + 8) - deadSephirothFacePlaces[face].z;
        }
        faceWords += 10;
        face++;
    }
    count = *faceWords;
    faceWords += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 3; j++) {
            PsxRotTrans((EffectScratchVector *)(thisCorners + faceWords[j]), (EffectScratchWork *)((int)deadSephirothCutScratch + j * 16), (int *)((int)deadSephirothCutScratch + 64));
        }
        deadSephirothFacePlaces[face].x = (deadSephirothCutScratch->x + deadSephirothCutScratch->secondX + deadSephirothCutScratch->thirdX) / 3;
        deadSephirothFacePlaces[face].y = (deadSephirothCutScratch->y + deadSephirothCutScratch->secondY + deadSephirothCutScratch->thirdY) / 3;
        deadSephirothFacePlaces[face].z = (deadSephirothCutScratch->z + deadSephirothCutScratch->secondZ + deadSephirothCutScratch->thirdZ) / 3;
        for (j = 0; j < 3; j++) {
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8) = *(int *)((char *)deadSephirothCutScratch + j * 16) - deadSephirothFacePlaces[face].x;
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 2) = *(int *)((char *)deadSephirothCutScratch + j * 16 + 4) - deadSephirothFacePlaces[face].y;
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 4) = *(int *)((char *)deadSephirothCutScratch + j * 16 + 8) - deadSephirothFacePlaces[face].z;
        }
        faceWords += 10;
        face++;
    }
    count = *faceWords;
    faceWords += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 4; j++) {
            PsxRotTrans((EffectScratchVector *)(thisCorners + faceWords[j]), (EffectScratchWork *)((int)deadSephirothCutScratch + j * 16), (int *)((int)deadSephirothCutScratch + 64));
        }
        deadSephirothFacePlaces[face].x = (deadSephirothCutScratch->x + deadSephirothCutScratch->secondX + deadSephirothCutScratch->thirdX + deadSephirothCutScratch->fourthX) / 4;
        deadSephirothFacePlaces[face].y = (deadSephirothCutScratch->y + deadSephirothCutScratch->secondY + deadSephirothCutScratch->thirdY + deadSephirothCutScratch->fourthY) / 4;
        deadSephirothFacePlaces[face].z = (deadSephirothCutScratch->z + deadSephirothCutScratch->secondZ + deadSephirothCutScratch->thirdZ + deadSephirothCutScratch->fourthZ) / 4;
        for (j = 0; j < 4; j++) {
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8) = *(int *)((char *)deadSephirothCutScratch + j * 16) - deadSephirothFacePlaces[face].x;
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 2) = *(int *)((char *)deadSephirothCutScratch + j * 16 + 4) - deadSephirothFacePlaces[face].y;
            *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 4) = *(int *)((char *)deadSephirothCutScratch + j * 16 + 8) - deadSephirothFacePlaces[face].z;
        }
        faceWords += 12;
        face++;
    }
    return face;
}

/* WHAT IT DOES: Task that moves and draws the loose faces of the boss for 510 frames.
 * HOW: All faces are drawn part by part with the textures of the boss; the lists of the faces
 *      run on from part to part. The whole body and the start of the rays move by 30 a frame
 *      against the z axis.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the faces are drawn. */
/* @implements 0x00453F2F ff7 DissolveDeadSephirothTask */
void DissolveDeadSephirothTask(void)
{
    DeadSephirothBody *theBoss;
    int curPart;
    int theCorners;
    EffectTask *task;
    int middles;
    int fades;

    task = &effectTasks[currentEffectTask];
    if (!(deadSephirothDissolveScratchSet & 1)) {
        deadSephirothDissolveScratchSet |= 1;
        deadSephirothDissolveScratch = (EffectScratchWork *)GetScratchpad(0);
    }
    if (!battlePaused) {
        MoveDeadSephirothFaces(task->frame);
    }
    theCorners = (int)&deadSephirothFaceCorners[0].corner0X;
    middles = (int)&deadSephirothFacePlaces[0].x;
    fades = (int)&deadSephirothFaceFades[0];
    theBoss = (DeadSephirothBody *)firstEnemyState;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, deadSephirothBodyMatrix, (PsxMatrixNode *)deadSephirothDissolveScratch);
    PsxSetRotMatrix((PsxTurnMatrix *)deadSephirothDissolveScratch);
    PsxSetTransMatrix((PsxMatrixNode *)deadSephirothDissolveScratch);
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(2, deadSephirothDrawings));
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(3, deadSephirothDrawings));
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(4, deadSephirothDrawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(5, deadSephirothDrawings));
    PsxSetFarColour(255, 255, 255);
    for (curPart = 0; curPart < theBoss->partCount; curPart++) {
        deadSephirothPartMesh = *(int *)((char *)deadSephirothMeshes + curPart * 4);
        if (deadSephirothPartMesh) {
            battlePacketPointer = (PsxTexturedPacket *)DrawDeadSephirothPart((DeadSephirothPartRequest *)&deadSephirothPartMesh, battleOrderingTable + 112, 12, (int)battlePacketPointer, &theCorners, &middles, &fades);
        }
    }
    if (!battlePaused) {
        deadSephirothBodyZ -= 30;
        deadSephirothRayZ -= 30;
        task->frame++;
        if (task->frame >= 510) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the loose faces of one body part of the boss.
 * HOW: Goes through the four lists of the mesh: textured triangles, textured quads, shaded
 *      triangles and shaded quads. The corners do not come from the mesh but from the list of
 *      loose faces: middle and distance. Each face goes to the far colour, white, by its own
 *      amount. A textured triangle without a shade of its own takes a shade that is not set
 *      yet.
 * Entry: the request with the mesh, three values that are not used, the addresses of the
 *        pointers into the lists of corners, middles and fades, which move on.
 * Exit: the buffer of the last packet. */
/* @implements 0x00454137 ff7 DrawDeadSephirothPart */
PsxShadedQuad *DrawDeadSephirothPart(DeadSephirothPartRequest *request, int depthTable, int depthShift, int packets, int *nextCorners, int *nextMiddle, int *nextFade)
{
    int oneDepth;
    PsxTexturedPacket *myQuadPacket;
    s16 *oneFade;
    int unusedHeld;
    PsxTexturedPacket *packet;
    int index;
    DeadSephirothCorners *theCorners;
    DeadSephirothFace *myFace;
    DeadSephirothMiddle *curMiddle;
    PsxShadedQuad *shadedQuad;
    int thisFlag[2];
    PsxShadedQuad *shadedTriangle;
    int shadeHere[2];
    int count;
    int spare;
    int meshCornersHeld;
    s16 thePage;
    int unused[3];

    if (!(deadSephirothFaceScratchSet & 1)) {
        deadSephirothFaceScratchSet |= 1;
        deadSephirothFaceScratch = GetScratchpad(192);
    }
    meshCornersHeld = (int)request->mesh + 4;
    myFace = (DeadSephirothFace *)(meshCornersHeld + *request->mesh);
    theCorners = (DeadSephirothCorners *)*nextCorners;
    curMiddle = (DeadSephirothMiddle *)*nextMiddle;
    oneFade = (s16 *)*nextFade;
    packet = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = myFace->listHead;
    *(int *)&myFace += 2;
    thePage = myFace->listHead & 0x19f | request->texturePage;
    *(int *)&myFace += 2;
    for (index = 0; index < count; index++) {
        deadSephirothFaceScratch->corner0X = theCorners->corner0X + curMiddle->x;
        deadSephirothFaceScratch->corner0Y = theCorners->corner0Y + curMiddle->y;
        deadSephirothFaceScratch->corner0Z = theCorners->corner0Z + curMiddle->z;
        deadSephirothFaceScratch->corner1X = theCorners->corner1X + curMiddle->x;
        deadSephirothFaceScratch->corner1Y = theCorners->corner1Y + curMiddle->y;
        deadSephirothFaceScratch->corner1Z = theCorners->corner1Z + curMiddle->z;
        deadSephirothFaceScratch->corner2X = theCorners->corner2X + curMiddle->x;
        deadSephirothFaceScratch->corner2Y = theCorners->corner2Y + curMiddle->y;
        deadSephirothFaceScratch->corner2Z = theCorners->corner2Z + curMiddle->z;
        GteLoadVertices(deadSephirothFaceScratch, (TracedPoint *)((int)deadSephirothFaceScratch + 8), (TracedPoint *)((int)deadSephirothFaceScratch + 16));
        GteTransformTriangle();
        theCorners++;
        curMiddle++;
        GteStoreFlag(thisFlag);
        if (!(thisFlag[0] & 0x60000)) {
            packet->tag = 0x7000000;
            GteStoreAverageDepth(&oneDepth);
            packet->uv0 = myFace->uv0OrColour0;
            packet->uv1 = myFace->uv1OrColour1;
            packet->uv2 = *(s16 *)((char *)myFace + 14);
            packet->texturePage = thePage;
            if (request->flags & 0x80) {
                shadeHere[0] = myFace->shade & 0xff;
                shadeHere[0] = shadeHere[0] << 16 | 0x24000000 | shadeHere[0] * 256 | shadeHere[0];
                if (*oneFade) {
                    PsxDpqColour((ColourBytes *)shadeHere, *oneFade, (ColourBytes *)((int)packet + 4));
                    *(u8 *)((char *)packet + 7) = 36;
                } else {
                    packet->colour = shadeHere[0];
                }
            } else {
                packet->colour = shadeHere[0] << 16 | 0x24000000 | shadeHere[0] * 256 | shadeHere[0];
            }
            if (request->flags & 8) {
                *(u8 *)((char *)packet + 7) |= 2;
            }
            DrawPsxPrimitive((PsxPacket *)packet);
        }
        oneFade++;
        *(int *)&myFace += 16;
    }
    count = myFace->listHead;
    *(int *)&myFace += 4;
    myQuadPacket = packet;
    for (index = 0; index < count; index++) {
        deadSephirothFaceScratch->corner0X = theCorners->corner0X + curMiddle->x;
        deadSephirothFaceScratch->corner0Y = theCorners->corner0Y + curMiddle->y;
        deadSephirothFaceScratch->corner0Z = theCorners->corner0Z + curMiddle->z;
        deadSephirothFaceScratch->corner1X = theCorners->corner1X + curMiddle->x;
        deadSephirothFaceScratch->corner1Y = theCorners->corner1Y + curMiddle->y;
        deadSephirothFaceScratch->corner1Z = theCorners->corner1Z + curMiddle->z;
        deadSephirothFaceScratch->corner2X = theCorners->corner2X + curMiddle->x;
        deadSephirothFaceScratch->corner2Y = theCorners->corner2Y + curMiddle->y;
        deadSephirothFaceScratch->corner2Z = theCorners->corner2Z + curMiddle->z;
        GteLoadVertices(deadSephirothFaceScratch, (TracedPoint *)((int)deadSephirothFaceScratch + 8), (TracedPoint *)((int)deadSephirothFaceScratch + 16));
        GteTransformTriangle();
        GteStoreFlag(thisFlag);
        if (!(thisFlag[0] & 0x60000)) {
            deadSephirothFaceScratch->corner2X = theCorners->corner3X + curMiddle->x;
            deadSephirothFaceScratch->corner2Y = theCorners->corner3Y + curMiddle->y;
            deadSephirothFaceScratch->corner2Z = theCorners->corner3Z + curMiddle->z;
            GteLoadVertex3((ScratchCorners *)((int)deadSephirothFaceScratch + 16));
            GteTransformVertex3();
            GteStoreAverageDepth(&oneDepth);
            myQuadPacket->tag = 0x9000000;
            myQuadPacket->uv0 = myFace->uv0OrColour0;
            myQuadPacket->uv1 = myFace->uv1OrColour1;
            myQuadPacket->uv2 = *(s16 *)((char *)myFace + 14);
            myQuadPacket->uv3 = myFace->uv3OrColour2;
            myQuadPacket->texturePage = thePage;
            if (request->flags & 0x80) {
                shadeHere[0] = *(s16 *)((char *)myFace + 18) & 0xff;
                shadeHere[0] = shadeHere[0] << 16 | 0x2c000000 | shadeHere[0] * 256 | shadeHere[0];
                if (*oneFade) {
                    PsxDpqColour((ColourBytes *)shadeHere, *oneFade, (ColourBytes *)((int)myQuadPacket + 4));
                    *(u8 *)((char *)myQuadPacket + 7) = 44;
                } else {
                    myQuadPacket->colour = shadeHere[0];
                }
            } else {
                shadeHere[0] = request->shade & 0xff;
                myQuadPacket->colour = shadeHere[0] << 16 | 0x2c000000 | shadeHere[0] * 256 | shadeHere[0];
            }
            if (request->flags & 8) {
                *(u8 *)((char *)myQuadPacket + 7) |= 2;
            }
            DrawPsxPrimitive((PsxPacket *)myQuadPacket);
        }
        theCorners++;
        curMiddle++;
        oneFade++;
        *(int *)&myFace += 20;
    }
    count = myFace->listHead;
    *(int *)&myFace += 4;
    shadedTriangle = (PsxShadedQuad *)myQuadPacket;
    for (index = 0; index < count; index++) {
        deadSephirothFaceScratch->corner0X = theCorners->corner0X + curMiddle->x;
        deadSephirothFaceScratch->corner0Y = theCorners->corner0Y + curMiddle->y;
        deadSephirothFaceScratch->corner0Z = theCorners->corner0Z + curMiddle->z;
        deadSephirothFaceScratch->corner1X = theCorners->corner1X + curMiddle->x;
        deadSephirothFaceScratch->corner1Y = theCorners->corner1Y + curMiddle->y;
        deadSephirothFaceScratch->corner1Z = theCorners->corner1Z + curMiddle->z;
        deadSephirothFaceScratch->corner2X = theCorners->corner2X + curMiddle->x;
        deadSephirothFaceScratch->corner2Y = theCorners->corner2Y + curMiddle->y;
        deadSephirothFaceScratch->corner2Z = theCorners->corner2Z + curMiddle->z;
        GteLoadVertices(deadSephirothFaceScratch, (TracedPoint *)((int)deadSephirothFaceScratch + 8), (TracedPoint *)((int)deadSephirothFaceScratch + 16));
        GteTransformTriangle();
        theCorners++;
        curMiddle++;
        GteStoreFlag(thisFlag);
        if (!(thisFlag[0] & 0x60000)) {
            shadedTriangle->tag = 0x6000000;
            GteStoreAverageDepth(&oneDepth);
            if (*oneFade) {
                PsxDpqColour3((ColourBytes *)((int)myFace + 8), (ColourBytes *)((int)myFace + 12), (ColourBytes *)((int)myFace + 16), *oneFade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                *(u8 *)((char *)shadedTriangle + 7) = 48;
            } else {
                shadedTriangle->colour0 = myFace->uv0OrColour0;
                shadedTriangle->colour1 = myFace->uv1OrColour1;
                shadedTriangle->colour2 = myFace->uv3OrColour2;
            }
            if (request->flags & 8) {
                *(u8 *)((char *)shadedTriangle + 7) |= 2;
            }
            DrawPsxPrimitive((PsxPacket *)shadedTriangle);
        }
        oneFade++;
        *(int *)&myFace += 20;
    }
    count = myFace->listHead;
    *(int *)&myFace += 4;
    shadedQuad = shadedTriangle;
    for (index = 0; index < count; index++) {
        deadSephirothFaceScratch->corner0X = theCorners->corner0X + curMiddle->x;
        deadSephirothFaceScratch->corner0Y = theCorners->corner0Y + curMiddle->y;
        deadSephirothFaceScratch->corner0Z = theCorners->corner0Z + curMiddle->z;
        deadSephirothFaceScratch->corner1X = theCorners->corner1X + curMiddle->x;
        deadSephirothFaceScratch->corner1Y = theCorners->corner1Y + curMiddle->y;
        deadSephirothFaceScratch->corner1Z = theCorners->corner1Z + curMiddle->z;
        deadSephirothFaceScratch->corner2X = theCorners->corner2X + curMiddle->x;
        deadSephirothFaceScratch->corner2Y = theCorners->corner2Y + curMiddle->y;
        deadSephirothFaceScratch->corner2Z = theCorners->corner2Z + curMiddle->z;
        GteLoadVertices(deadSephirothFaceScratch, (TracedPoint *)((int)deadSephirothFaceScratch + 8), (TracedPoint *)((int)deadSephirothFaceScratch + 16));
        GteTransformTriangle();
        GteStoreFlag(thisFlag);
        if (!(thisFlag[0] & 0x60000)) {
            deadSephirothFaceScratch->corner2X = theCorners->corner3X + curMiddle->x;
            deadSephirothFaceScratch->corner2Y = theCorners->corner3Y + curMiddle->y;
            deadSephirothFaceScratch->corner2Z = theCorners->corner3Z + curMiddle->z;
            GteLoadVertex3((ScratchCorners *)((int)deadSephirothFaceScratch + 16));
            GteTransformVertex3();
            GteStoreAverageDepth(&oneDepth);
            shadedQuad->tag = 0x8000000;
            if (*oneFade) {
                PsxDpqColour3((ColourBytes *)((int)myFace + 8), (ColourBytes *)((int)myFace + 12), (ColourBytes *)((int)myFace + 16), *oneFade, (ColourBytes *)((int)shadedQuad + 4), (ColourBytes *)((int)shadedQuad + 12), (ColourBytes *)((int)shadedQuad + 20));
                PsxDpqColour((ColourBytes *)((int)myFace + 20), *oneFade, (ColourBytes *)((int)shadedQuad + 28));
                *(u8 *)((char *)shadedQuad + 7) = 56;
            } else {
                shadedQuad->colour0 = myFace->uv0OrColour0;
                shadedQuad->colour1 = myFace->uv1OrColour1;
                shadedQuad->colour2 = myFace->uv3OrColour2;
                shadedQuad->colour3 = myFace->colour3;
            }
            if (request->flags & 8) {
                *(u8 *)((char *)shadedQuad + 7) |= 2;
            }
            DrawPsxPrimitive((PsxPacket *)shadedQuad);
        }
        theCorners++;
        curMiddle++;
        oneFade++;
        myFace++;
    }
    *nextCorners = (int)theCorners;
    *nextMiddle = (int)curMiddle;
    *nextFade = (int)oneFade;
    return shadedQuad;
}

/* WHAT IT DOES: Moves the loose faces of the boss by one frame.
 * HOW: Once its frame has come, a face drifts against the z axis for 40 frames, ever faster,
 *      shrinks by a sixteenth each frame, tips over and turns white. Then it shoots away by 500
 *      a frame for 20 frames and shrinks to nothing. The turn and the size the middles go
 *      through are none and 1.
 * Entry: the frames since the start.
 * Exit: nothing; middles, corners and fades of the faces are changed. */
/* @implements 0x00454C56 ff7 MoveDeadSephirothFaces */
void MoveDeadSephirothFaces(int frame)
{
    int j;
    int face;
    int time;

    if (!(deadSephirothMoveScratchSet & 1)) {
        deadSephirothMoveScratchSet |= 1;
        deadSephirothMoveScratch = (EffectScratchVector *)GetScratchpad(192);
    }
    deadSephirothMoveScratch->y = 0;
    deadSephirothMoveScratch->x = 0;
    deadSephirothMoveScratch->z = 0;
    PsxRotMatrixYXZ(deadSephirothMoveScratch, (PsxMatrix *)((int)deadSephirothMoveScratch + 24));
    deadSephirothMoveScratch->scaleY = 0x1000;
    deadSephirothMoveScratch->scaleX = 0x1000;
    deadSephirothMoveScratch->scaleZ = 0x1000;
    PsxScaleMatrix((PsxMatrix *)((int)deadSephirothMoveScratch + 24), (ScaleWork *)((int)deadSephirothMoveScratch + 8));
    for (face = 0; face < 0x97c; face++) {
        time = frame - deadSephirothFaceTimings[face].startFrame;
        if (time >= 0) {
            if (time < 40) {
                deadSephirothFaceTimings[face].speedZ = (deadSephirothFaceTimings[face].speedZ * 0xf00 >> 12) - 5;
                deadSephirothFacePlaces[face].z += deadSephirothFaceTimings[face].speedZ;
                deadSephirothMoveScratch->x = deadSephirothFacePlaces[face].x - deadSephirothMiddleX;
                deadSephirothMoveScratch->y = deadSephirothFacePlaces[face].y - deadSephirothMiddleY;
                PsxApplyMatrixSV((PsxMatrix *)((int)deadSephirothMoveScratch + 24), deadSephirothMoveScratch, (PointWork *)deadSephirothMoveScratch);
                deadSephirothFacePlaces[face].x = deadSephirothMoveScratch->x + deadSephirothMiddleX;
                deadSephirothFacePlaces[face].y = deadSephirothMoveScratch->y + deadSephirothMiddleY;
                for (j = 0; j < 4; j++) {
                    *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8) = *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8) * 0xf00 >> 12;
                    *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 2) = *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 2) * 0xf00 >> 12;
                }
                deadSephirothFaceCorners[face].corner0Z += 20;
                deadSephirothFaceCorners[face].corner2Z -= 20;
                deadSephirothFaceFades[face] = (time << 12) / 40;
            } else {
                time -= 40;
                if (time < 20) {
                    deadSephirothFacePlaces[face].z -= 500;
                } else if (time == 20) {
                    for (j = 0; j < 4; j++) {
                        *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 4) = 0;
                        *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8 + 2) = 0;
                        *(s16 *)((char *)deadSephirothFaceCorners + face * 32 + j * 8) = 0;
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Task that lets the screen flash at set times while the boss dies.
 * HOW: Brightens the screen over 2 frames and brings it back over 6. The times stand in a list
 *      ended by -1.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the flashes are started. */
/* @implements 0x00454F7C ff7 FlashDeadSephirothTask */
void FlashDeadSephirothTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            task->state = 0;
        }
        if (task->frame == deadSephirothFlashTimes[task->state]) {
            FadeScreenToWhite(2);
        }
        if (task->frame == deadSephirothFlashTimes[task->state] + 2) {
            FadeScreenFromWhite(6);
            task->state++;
            if (deadSephirothFlashTimes[task->state] == -1) {
                task->state = 0xffff;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task that lets rays of light shoot out of the boss.
 * HOW: For 140 frames, 160 of 256 parts of a ray per frame. Each ray stands at an angle a
 *      random step on from the last one, with a random width and distance. The branches of if
 *      (0) are left out by the compiler; they hold fixed values in place of the random ones.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the rays are started. */
/* @implements 0x00455040 ff7 StartDeadSephirothRaysTask */
void StartDeadSephirothRaysTask(void)
{
    int theDistance;
    int theWidth;
    MovingEffectTask *ray;
    int curUnused[2];
    EffectTask *task;
    int unused;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    deadSephirothRayDebt += 160;
    while (deadSephirothRayDebt >= 256) {
        ray = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDeadSephirothRayTask)];
        ray->stepX = 0;
        ray->stepY = 0;
        deadSephirothRayAngle = deadSephirothRayAngle + (rand() & 0x7ff) + 0x400;
        ray->stepZ = deadSephirothRayAngle;
        if (0) {
            theWidth = 0x800;
        } else {
            theWidth = rand() % 0x400 + 0x400;
        }
        ray->valueC = theWidth;
        if (0) {
            theDistance = 300;
        } else {
            theDistance = rand() % 200 + 100;
        }
        ray->stepC = -theDistance;
        deadSephirothRayDebt -= 256;
    }
    task->frame++;
    if (task->frame >= 140) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Task that draws one ray of light out of the boss.
 * HOW: Comes in 20 frames, stays for 5 and goes in 20. It faces the camera, turned about the
 *      line of sight by its angle, and starts a little away from the middle.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ray is drawn. */
/* @implements 0x00455189 ff7 DrawDeadSephirothRayTask */
void DrawDeadSephirothRayTask(void)
{
    int theProgress;
    int fade;
    ShownEffectTask *theRay;
    int time;

    theRay = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(deadSephirothRayScratchSet & 1)) {
        deadSephirothRayScratchSet |= 1;
        deadSephirothRayScratch = (DeadSephirothRayScratch *)GetScratchpad(0);
    }
    time = theRay->frame;
    if (time < 20) {
        theProgress = (time << 12) / 20;
        fade = 0x1000 - theProgress;
    } else {
        time -= 20;
        if (time < 5) {
            fade = 0;
        } else {
            time -= 5;
            if (time < 20) {
                theProgress = (time << 12) / 20;
                fade = theProgress;
            } else {
                theRay->state = 0xffff;
                return;
            }
        }
    }
    PlaceBillboard((EffectScratchVector *)&deadSephirothRayX, 0, (PsxMatrix *)deadSephirothRayMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)theRay + 12), (PsxMatrix *)((int)deadSephirothRayScratch + 16));
    deadSephirothRayScratch->shiftZ = 0;
    deadSephirothRayScratch->shiftY = 0;
    deadSephirothRayScratch->shiftX = 0;
    PsxCompMatrix((PsxMatrix *)deadSephirothRayMatrix, (char *)((int)deadSephirothRayScratch + 16), (PsxMatrixNode *)((int)deadSephirothRayScratch + 16));
    deadSephirothRayWidth = theRay->valueC;
    deadSephirothRayDistance = theRay->stepC;
    PsxCompMatrix((PsxMatrix *)((int)deadSephirothRayScratch + 16), (char *)&deadSephirothRayWidth, (PsxMatrixNode *)((int)deadSephirothRayScratch + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)deadSephirothRayScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)deadSephirothRayScratch + 16));
    DrawDeadSephirothRay(fade);
    if (!battlePaused) {
        theRay->frame++;
    }
}

/* WHAT IT DOES: Draws the model of a ray with the matrix that is set.
 * HOW: Fades to black.
 * Entry: the fade, 0x1000 being fully faded.
 * Exit: nothing; the ray is drawn. */
/* @implements 0x00455347 ff7 DrawDeadSephirothRay */
void DrawDeadSephirothRay(int fade)
{
    deadSephirothRayModel = GetDrawingOfSet(1, deadSephirothDrawings);
    PsxSetFarColour(0, 0, 0);
    deadSephirothRayFade = fade;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&deadSephirothRayModel, battleOrderingTable + 120, 0, battlePacketPointer);
}

/* WHAT IT DOES: Task that lets glints of light appear round the boss.
 * HOW: For 140 frames one glint every second frame, at a random place up to 800 from the middle
 *      along each axis, with a random size. The branch of if (0) is left out by the compiler;
 *      it holds a fixed size.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the glints are started. */
/* @implements 0x0045539E ff7 StartDeadSephirothGlintsTask */
void StartDeadSephirothGlintsTask(void)
{
    int theSize;
    ShownEffectTask *glint;
    int curUnused[2];
    EffectTask *task;
    int unused;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    deadSephirothGlintDebt += 128;
    while (deadSephirothGlintDebt >= 256) {
        glint = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDeadSephirothGlintTask)];
        glint->x = rand() % 0x640 + deadSephirothMiddleX + (-800);
        glint->y = rand() % 0x640 + deadSephirothMiddleY + (-800);
        glint->z = rand() % 0x640 + deadSephirothMiddleZ + (-800);
        if (0) {
            theSize = 0x800;
        } else {
            theSize = rand() % 0x800;
        }
        glint->valueC = theSize;
        deadSephirothGlintDebt -= 256;
    }
    task->frame++;
    if (task->frame >= 140) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Task that draws one glint of light.
 * HOW: Grows to its size in 2 frames and shrinks to nothing in 2, facing the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the glint is drawn. */
/* @implements 0x004554DB ff7 DrawDeadSephirothGlintTask */
void DrawDeadSephirothGlintTask(void)
{
    int easedPart;
    int progress;
    ShownEffectTask *theGlint;
    int time;
    int size;

    theGlint = (ShownEffectTask *)&effectTasks[currentEffectTask];
    deadSephirothGlintModel = GetDrawingOfSet(0, deadSephirothDrawings);
    time = theGlint->frame;
    if (time < 2) {
        progress = (time << 12) / 2;
        easedPart = EaseDeadSephirothProgress(progress, 511);
        size = theGlint->valueC * easedPart >> 12;
    } else {
        time -= 2;
        if (time < 2) {
            progress = (time << 12) / 2;
            easedPart = EaseDeadSephirothProgress(progress, -511);
            size = theGlint->valueC + ((0 - theGlint->valueC) * easedPart >> 12);
        } else {
            theGlint->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)theGlint + 4), size, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&deadSephirothGlintModel, battleOrderingTable + 116, 0, battlePacketPointer);
    if (!battlePaused) {
        theGlint->frame++;
    }
}

/* WHAT IT DOES: Drawing task that turns the screen white at the end of the scene.
 * HOW: The white grows for 60 frames and stays. The task does not end by itself.
 * Entry: none; reads the running drawing task.
 * Exit: nothing; the white is drawn. */
/* @implements 0x00455605 ff7 WhitenDeadSephirothScreenTask */
void WhitenDeadSephirothScreenTask(void)
{
    int theProgress;
    u8 shade;
    OverlayTask *task;
    int time;

    task = &drawTasks[currentDrawTask];
    time = task->frame;
    if (time < 60) {
        theProgress = (time << 12) / 60;
        *(int *)&shade = theProgress * 255 >> 12;
    } else {
        *(int *)&shade = 255;
    }
    battlePacketPointer = AddScreenColour(shade, shade, shade);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Loads the model file of the last boss and finds the mesh of each body part in
 *      it.
 * HOW: Reads ENEMY331.DAT from the battle data. Its first part is the skeleton: the number of
 *      bones, then for each bone two short words that are skipped and the offset of its mesh, 0
 *      for none. A model without bones has one mesh. When the file cannot be read the answer is
 *      not set.
 * Entry: nothing.
 * Exit: a list with the address of each part's mesh, 0 for a part without one; the file stays
 *        in memory. */
/* @implements 0x00455690 ff7 LoadDeadSephirothMeshes */
int LoadDeadSephirothMeshes(void)
{
    int unusedWord;
    int *oneFirstBone;
    int *entry;
    int thisOffset;
    int bones_cur;
    int *skeletonData;
    int i;
    int notUsed[50];
    int theWordSize;
    int sectionCount;
    int *offsets;
    int spare[100];
    int meshList;
    int unusedFlag;
    int *cursor;
    int fileSizeUsed;
    MemoryBlock *fileData;
    int ownSavedFolder[51];

    EnterBattleDataDir(ownSavedFolder);
    unusedFlag = 1;
    deadSephirothFile = LoadWholeFile(&fileSizeUsed, "ENEMY331.DAT");
    if (deadSephirothFile) {
        fileData = deadSephirothFile;
        cursor = (int *)fileData;
        sectionCount = *cursor;
        cursor++;
        offsets = cursor;
        *(int *)&cursor += sectionCount * 4;
        theWordSize = 1;
        skeletonData = (int *)((int)fileData + *offsets * theWordSize);
        entry = skeletonData;
        bones_cur = *entry;
        entry++;
        if (bones_cur > 0) {
            meshList = (int)AllocateClearedMemory(bones_cur, 4, "C:\\FF7\\src\\battle\\yasui\\deadsef.cpp", 834);
        } else {
            meshList = (int)AllocateClearedMemory(bones_cur + 1, 4, "C:\\FF7\\src\\battle\\yasui\\deadsef.cpp", 838);
        }
        if (bones_cur > 0) {
            *(int *)&entry += 2;
            *(int *)&entry += 2;
            thisOffset = *entry;
            entry++;
            oneFirstBone = entry;
            for (i = 0; i < bones_cur; i++) {
                *(int *)&entry += 2;
                *(int *)&entry += 2;
                thisOffset = *entry;
                entry++;
                if (thisOffset) {
                    *(int *)((char *)meshList + i * 4) = (int)skeletonData + thisOffset;
                }
            }
        } else {
            *(int *)&entry += 2;
            *(int *)&entry += 2;
            thisOffset = *entry;
            entry++;
            if (thisOffset) {
                *(int *)meshList = (int)skeletonData + thisOffset;
            }
        }
    }
    LeaveBattleDataDir(ownSavedFolder);
    return meshList;
}
