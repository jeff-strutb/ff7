#include "game.h"

/* WHAT IT DOES: Loads the models, sprites and sounds of the summon Bahamut ZERO.
 * HOW: Loads the set of drawings from the folder SUMMON/VAHAMUT3, with keep kind 0, unless it
 *      is there already or the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the set is noted. */
/* @implements 0x00483490 ff7 LoadBahamutZeroDrawings */
void LoadBahamutZeroDrawings(void)
{
    int entryCount;
    int pathBuffer[50];
    int pool;
    int optionWords[3];
    TextureSetOptions *options;
    void *tableHeld;

    if (battleResources && !bahamutZeroDrawings) {
        entryCount = 34;
        tableHeld = bahamutZeroDrawingFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("SUMMON/VAHAMUT3", pathBuffer);
        LoadDrawingSet((void *)entryCount, tableHeld, options, (int *)&bahamutZeroDrawings, (void *)pool);
        LoadSoundSets(bahamutZeroSoundSets);
    }
}

/* WHAT IT DOES: Starts the summon Bahamut ZERO.
 * HOW: Clears the counters, sets the matrices of the scene and of the two layers of the sky,
 *      their turns and the first place of the creature, loads the drawings and starts the
 *      scene.
 * Entry: the mask of the targets, the slot of the attacker.
 * Exit: 0; the scene is running. */
/* @implements 0x00483531 ff7 StartBahamutZeroSummon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartBahamutZeroSummon(int targetMask, int attacker)
{
    bahamutZeroBreathRingDebt = 0;
    bahamutZeroSunPartCount = 0;
    bahamutZeroStreakAngle = 0;
    bahamutZeroSceneTurnZ = 0;
    bahamutZeroSceneTurnY = bahamutZeroSceneTurnZ;
    bahamutZeroSceneTurnX = bahamutZeroSceneTurnY;
    memset(bahamutZeroSceneMatrix, 0, 30);
    memset(bahamutZeroToCamera, 0, 30);
    memset(bahamutZeroFirstSkyMatrix, 0, 30);
    bahamutZeroFirstSkyX = -40;
    bahamutZeroFirstSkyY = -552;
    bahamutZeroFirstSkyZ = 0x1000;
    memset(bahamutZeroSecondSkyMatrix, 0, 30);
    bahamutZeroSecondSkyX = -40;
    bahamutZeroSecondSkyY = -552;
    bahamutZeroSecondSkyZ = 0x1000;
    memset(&bahamutZeroSpriteScaleX, 0, 30);
    bahamutZeroX = 0xf740;
    bahamutZeroY = 0xec78;
    bahamutZeroZ = 360;
    memset(&bahamutZeroBlastLineScaleX, 0, 30);
    bahamutZeroFirstSkyTurnZ = 0x400;
    bahamutZeroFirstSkyTurnY = bahamutZeroFirstSkyTurnZ;
    bahamutZeroFirstSkyTurnX = bahamutZeroFirstSkyTurnY;
    bahamutZeroSecondSkyTurnZ = 0x400;
    bahamutZeroSecondSkyTurnY = bahamutZeroSecondSkyTurnZ;
    bahamutZeroSecondSkyTurnX = bahamutZeroSecondSkyTurnY;
    memset(&bahamutZeroBreathTipScaleX, 0, 30);
    bahamutZeroBreathTipScaleZ = 512;
    bahamutZeroBreathTipScaleY = bahamutZeroBreathTipScaleZ;
    bahamutZeroBreathTipScaleX = bahamutZeroBreathTipScaleY;
    memset(&bahamutZeroBreathBallScaleX, 0, 30);
    LoadBahamutZeroDrawings();
    StageBahamutZeroSummon(targetMask, attacker);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the scene on the targets' place and starts its tasks and its camera.
 * HOW: The scene lies on the z of the targets' centre and on 0 along x and y. It is turned half
 *      round when the attacker stands at a greater z. Two camera scripts would be picked from
 *      at random, but both are the same one.
 * Entry: the mask of the targets, the slot of the attacker.
 * Exit: nothing; the tasks are running. */
/* @implements 0x004836D2 ff7 StageBahamutZeroSummon */
void StageBahamutZeroSummon(int targetMask, int attacker)
{
    int notUsed;
    int centreXY;
    s16 centreZ;

    GetTargetsCentre(bahamutZeroTargetMask = targetMask, (PointWork *)&centreXY);
    if (centreZ < battleActorStates[attacker].z) {
        bahamutZeroSceneTurnY = 0x800;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&bahamutZeroSceneTurnX, (PsxMatrix *)bahamutZeroSceneMatrix);
    bahamutZeroSceneZ = centreZ;
    StartEffectTask((int)LeadBahamutZeroSummon);
    StartEffectTask((int)MoveBahamutZeroTask);
    if (rand() & 0x100) {
        StartBahamutZeroCameraScript((int)bahamutZeroCameraScript, (int)bahamutZeroSceneMatrix, attacker);
    } else {
        StartBahamutZeroCameraScript((int)bahamutZeroCameraScript, (int)bahamutZeroSceneMatrix, attacker);
    }
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that moves the camera through the summon Bahamut ZERO.
 * HOW: Gives the task the script, the matrix that turns the scene's own places into battle
 *      places, and the slot of the attacker.
 * Entry: the script, the matrix, the slot of the attacker.
 * Exit: nothing; the task is running. */
/* @implements 0x00483796 ff7 StartBahamutZeroCameraScript */
void StartBahamutZeroCameraScript(int scriptArg, int sceneMatrix, int attacker)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunBahamutZeroCameraScript)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = attacker;
}

/* WHAT IT DOES: Task that moves the camera and the point it looks at through the summon Bahamut
 *      ZERO, after a script.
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
/* @implements 0x004837D6 ff7 RunBahamutZeroCameraScript */
void RunBahamutZeroCameraScript(void)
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
            bahamutZeroCameraEyeFramesLeft = 0;
            bahamutZeroCameraTargetFramesLeft = 0;
            bahamutZeroCameraEyeActor = 0xffff;
            bahamutZeroCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!bahamutZeroCameraEyeFramesLeft || !bahamutZeroCameraTargetFramesLeft) {
            scriptWord = *cameraTask->script;
            cameraTask->script++;
            if (scriptWord & 0x40) {
                bahamutZeroCameraTrack = (BahamutZeroCameraTrack *)&bahamutZeroCameraEyeCommand;
                bahamutZeroOtherCameraTrack = (BahamutZeroCameraTrack *)&bahamutZeroCameraTargetCommand;
            } else {
                bahamutZeroCameraTrack = (BahamutZeroCameraTrack *)&bahamutZeroCameraTargetCommand;
                bahamutZeroOtherCameraTrack = (BahamutZeroCameraTrack *)&bahamutZeroCameraEyeCommand;
            }
            bahamutZeroCameraTrack->command = scriptWord & ~0xc0;
            switch ((u32)bahamutZeroCameraTrack->command) {
            case 0:
                bahamutZeroCameraTrack->framesLeft = ReadBahamutZeroCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                bahamutZeroCameraTrack->x = *cameraTask->script;
                cameraTask->script++;
                bahamutZeroCameraTrack->y = *cameraTask->script;
                cameraTask->script++;
                bahamutZeroCameraTrack->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                bahamutZeroCameraTrack->framesLeft = ReadBahamutZeroCameraFrames((int *)((int)cameraTask + 12));
                bahamutZeroCameraTrack->stepX = (*cameraTask->script - bahamutZeroCameraTrack->x) / bahamutZeroCameraTrack->framesLeft;
                cameraTask->script++;
                bahamutZeroCameraTrack->stepY = (*cameraTask->script - bahamutZeroCameraTrack->y) / bahamutZeroCameraTrack->framesLeft;
                cameraTask->script++;
                bahamutZeroCameraTrack->stepZ = (*cameraTask->script - bahamutZeroCameraTrack->z) / bahamutZeroCameraTrack->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                direction->x = bahamutZeroOtherCameraTrack->x - bahamutZeroCameraTrack->x;
                direction->y = bahamutZeroOtherCameraTrack->y - bahamutZeroCameraTrack->y;
                direction->z = bahamutZeroOtherCameraTrack->z - bahamutZeroCameraTrack->z;
                bahamutZeroCameraTrack->progress = PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
                *(Block8 *)((char *)bahamutZeroCameraTrack + 24) = *(Block8 *)((char *)bahamutZeroCameraTrack + 16);
                bahamutZeroCameraTrack->framesLeft = ReadBahamutZeroCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script;
                cameraTask->script++;
                direction->y = *cameraTask->script;
                cameraTask->script++;
                direction->z = *cameraTask->script;
                cameraTask->script++;
                bahamutZeroCameraTrack->stepX = (direction->x - bahamutZeroCameraTrack->x) / bahamutZeroCameraTrack->framesLeft;
                bahamutZeroCameraTrack->stepY = (direction->y - bahamutZeroCameraTrack->y) / bahamutZeroCameraTrack->framesLeft;
                bahamutZeroCameraTrack->stepZ = (direction->z - bahamutZeroCameraTrack->z) / bahamutZeroCameraTrack->framesLeft;
                switch (bahamutZeroOtherCameraTrack->command) {
                case 2:
                    otherEnd->x = bahamutZeroOtherCameraTrack->x + bahamutZeroOtherCameraTrack->stepX * bahamutZeroCameraTrack->framesLeft;
                    otherEnd->y = bahamutZeroOtherCameraTrack->y + bahamutZeroOtherCameraTrack->stepY * bahamutZeroCameraTrack->framesLeft;
                    otherEnd->z = bahamutZeroOtherCameraTrack->z + bahamutZeroOtherCameraTrack->stepZ * bahamutZeroCameraTrack->framesLeft;
                    break;
                default:
                    otherEnd->x = bahamutZeroOtherCameraTrack->x;
                    otherEnd->y = bahamutZeroOtherCameraTrack->y;
                    otherEnd->z = bahamutZeroOtherCameraTrack->z;
                }
                direction->x -= otherEnd->x;
                direction->y -= otherEnd->y;
                direction->z -= otherEnd->z;
                bahamutZeroCameraTrack->progressStep = (PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z) - bahamutZeroCameraTrack->progress) / bahamutZeroCameraTrack->framesLeft;
                break;
            case 4:
                bahamutZeroCameraTrack->framesLeft = ReadBahamutZeroCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script - bahamutZeroCameraTrack->x;
                cameraTask->script++;
                direction->y = *cameraTask->script - bahamutZeroCameraTrack->y;
                cameraTask->script++;
                direction->z = *cameraTask->script - bahamutZeroCameraTrack->z;
                cameraTask->script++;
                bahamutZeroCameraTrack->baseX = (direction->x - bahamutZeroCameraTrack->stepX * bahamutZeroCameraTrack->framesLeft) * 2 / (bahamutZeroCameraTrack->framesLeft * bahamutZeroCameraTrack->framesLeft);
                bahamutZeroCameraTrack->baseY = (direction->y - bahamutZeroCameraTrack->stepY * bahamutZeroCameraTrack->framesLeft) * 2 / (bahamutZeroCameraTrack->framesLeft * bahamutZeroCameraTrack->framesLeft);
                bahamutZeroCameraTrack->baseZ = (direction->z - bahamutZeroCameraTrack->stepZ * bahamutZeroCameraTrack->framesLeft) * 2 / (bahamutZeroCameraTrack->framesLeft * bahamutZeroCameraTrack->framesLeft);
                break;
            case 5:
                bahamutZeroCameraTrack->framesLeft = ReadBahamutZeroCameraFrames((int *)((int)cameraTask + 12));
                bahamutZeroCameraTrack->easing = *cameraTask->script;
                cameraTask->script++;
                bahamutZeroCameraTrack->progress = 0;
                bahamutZeroCameraTrack->progressStep = 0x1000 / bahamutZeroCameraTrack->framesLeft;
                bahamutZeroCameraTrack->baseX = bahamutZeroCameraTrack->x;
                bahamutZeroCameraTrack->baseY = bahamutZeroCameraTrack->y;
                bahamutZeroCameraTrack->baseZ = bahamutZeroCameraTrack->z;
                bahamutZeroCameraTrack->stepX = *cameraTask->script - bahamutZeroCameraTrack->x;
                cameraTask->script++;
                bahamutZeroCameraTrack->stepY = *cameraTask->script - bahamutZeroCameraTrack->y;
                cameraTask->script++;
                bahamutZeroCameraTrack->stepZ = *cameraTask->script - bahamutZeroCameraTrack->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(bahamutZeroCameraTrack->actor = *cameraTask->script++)) {
                    bahamutZeroCameraTrack->actor = cameraTask->actorOrPage;
                }
                bahamutZeroCameraTrack->bone = *cameraTask->script;
                cameraTask->script++;
                GetBahamutZeroScenePlace(bahamutZeroCameraTrack->actor, bahamutZeroCameraTrack->bone, (BahamutZeroSceneMatrix *)cameraTask->parentMatrix, (PointWork *)direction);
                bahamutZeroCameraTrack->x -= direction->x;
                bahamutZeroCameraTrack->y -= direction->y;
                bahamutZeroCameraTrack->z -= direction->z;
                break;
            case 7:
                bahamutZeroCameraTrack->actor = 0xffff;
                break;
            case 9:
                bahamutZeroCameraTrack->framesLeft = ReadBahamutZeroCameraFrames((int *)((int)cameraTask + 12));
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
        bahamutZeroCameraTrack = (BahamutZeroCameraTrack *)&bahamutZeroCameraEyeCommand;
        bahamutZeroOtherCameraTrack = (BahamutZeroCameraTrack *)&bahamutZeroCameraTargetCommand;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch ((u32)bahamutZeroCameraTrack->command) {
            case 0:
                break;
            case 4:
                bahamutZeroCameraTrack->stepX += bahamutZeroCameraTrack->baseX;
                bahamutZeroCameraTrack->stepY += bahamutZeroCameraTrack->baseY;
                bahamutZeroCameraTrack->stepZ += bahamutZeroCameraTrack->baseZ;
            case 2:
                bahamutZeroCameraTrack->x += bahamutZeroCameraTrack->stepX;
                bahamutZeroCameraTrack->y += bahamutZeroCameraTrack->stepY;
                bahamutZeroCameraTrack->z += bahamutZeroCameraTrack->stepZ;
                break;
            case 3:
                bahamutZeroCameraTrack->baseX += bahamutZeroCameraTrack->stepX;
                bahamutZeroCameraTrack->baseY += bahamutZeroCameraTrack->stepY;
                bahamutZeroCameraTrack->baseZ += bahamutZeroCameraTrack->stepZ;
                bahamutZeroCameraTrack->progress += bahamutZeroCameraTrack->progressStep;
                *(int *)turned = bahamutZeroOtherCameraTrack->x - bahamutZeroCameraTrack->baseX;
                *(int *)((char *)turned + 4) = bahamutZeroOtherCameraTrack->y - bahamutZeroCameraTrack->baseY;
                *(int *)((char *)turned + 8) = bahamutZeroOtherCameraTrack->z - bahamutZeroCameraTrack->baseZ;
                PsxVectorNormalS((EffectScratchWork *)turned, direction);
                bahamutZeroCameraTrack->x = bahamutZeroOtherCameraTrack->x - (direction->x * bahamutZeroCameraTrack->progress >> 12);
                bahamutZeroCameraTrack->y = bahamutZeroOtherCameraTrack->y - (direction->y * bahamutZeroCameraTrack->progress >> 12);
                bahamutZeroCameraTrack->z = bahamutZeroOtherCameraTrack->z - (direction->z * bahamutZeroCameraTrack->progress >> 12);
                break;
            case 5:
                bahamutZeroCameraTrack->progress += bahamutZeroCameraTrack->progressStep;
                progress = bahamutZeroCameraTrack->progress;
                progress = EaseBahamutZeroProgress(progress, bahamutZeroCameraTrack->easing);
                bahamutZeroCameraTrack->x = bahamutZeroCameraTrack->baseX + (bahamutZeroCameraTrack->stepX * progress >> 12);
                bahamutZeroCameraTrack->y = bahamutZeroCameraTrack->baseY + (bahamutZeroCameraTrack->stepY * progress >> 12);
                bahamutZeroCameraTrack->z = bahamutZeroCameraTrack->baseZ + (bahamutZeroCameraTrack->stepZ * progress >> 12);
            }
            bahamutZeroCameraTrack->framesLeft--;
            bahamutZeroCameraTrack = (BahamutZeroCameraTrack *)&bahamutZeroCameraTargetCommand;
            bahamutZeroOtherCameraTrack = (BahamutZeroCameraTrack *)&bahamutZeroCameraEyeCommand;
        }
    }
    if (cameraTask->parentMatrix) {
        if (bahamutZeroCameraEyeCommand != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (bahamutZeroCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&bahamutZeroCameraEyeX, (EffectScratchWork *)turned, &flag);
                cameraEyeX = turned->corner0X;
                cameraEyeY = turned->corner0Z;
                cameraEyeZ = turned->corner1X;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&bahamutZeroCameraEyeX, (EffectScratchWork *)turned);
                if (bahamutZeroCameraEyeBone != -1) {
                    GetActorBonePosition(bahamutZeroCameraEyeActor, bahamutZeroCameraEyeBone, (PointWork *)direction);
                } else {
                    direction->x = battleActorStates[bahamutZeroCameraEyeActor].x;
                    direction->y = battleActorStates[bahamutZeroCameraEyeActor].y;
                    direction->z = battleActorStates[bahamutZeroCameraEyeActor].z;
                }
                cameraEyeX = *(int *)turned + direction->x;
                cameraEyeY = *(int *)((char *)turned + 4) + direction->y;
                cameraEyeZ = *(int *)((char *)turned + 8) + direction->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (bahamutZeroCameraTargetCommand != 9) {
            if (bahamutZeroCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&bahamutZeroCameraTargetX, (EffectScratchWork *)turned, &flag);
                cameraTargetX = turned->corner0X;
                cameraTargetY = turned->corner0Z;
                cameraTargetZ = turned->corner1X;
            } else {
                GetBahamutZeroScenePlace(bahamutZeroCameraTargetActor, bahamutZeroCameraTargetBone, (BahamutZeroSceneMatrix *)cameraTask->parentMatrix, (PointWork *)direction);
                direction->x += bahamutZeroCameraTargetX;
                direction->y += bahamutZeroCameraTargetY;
                direction->z += bahamutZeroCameraTargetZ;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                PsxRotTrans(direction, (EffectScratchWork *)turned, &flag);
                cameraTargetX = turned->corner0X;
                cameraTargetY = turned->corner0Z;
                cameraTargetZ = turned->corner1X;
            }
        }
    } else {
        if (bahamutZeroCameraEyeCommand != 9) {
            *(int *)&cameraEyeX = bahamutZeroCameraEyeX;
            *(int *)&cameraEyeZ = bahamutZeroCameraEyeZ;
        }
        if (bahamutZeroCameraTargetCommand != 9) {
            *(int *)&cameraTargetX = bahamutZeroCameraTargetX;
            *(int *)&cameraTargetZ = bahamutZeroCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script of the summon Bahamut ZERO.
 * HOW: A word below 0 is not the number itself but picks one of the values kept for the script.
 *      Nothing sets those values.
 * Entry: the address of the script pointer, which moves on by one word.
 * Exit: the number of frames. */
/* @implements 0x00484795 ff7 ReadBahamutZeroCameraFrames */
s16 ReadBahamutZeroCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = bahamutZeroCameraScriptValues[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress so that a movement of the summon Bahamut ZERO ends or
 *      starts softly.
 * HOW: Puts the progress through a quarter of a sine as often as the high byte of the strength
 *      says, and mixes the result with the even progress by the low byte. Above 0 the movement
 *      slows down at its end, below 0 it starts slowly. With strength 0 the part comes back as
 *      it is.
 * Entry: the progress, 0x1000 being the whole; the strength.
 * Exit: the new progress. */
/* @implements 0x004847CF ff7 EaseBahamutZeroProgress */
int EaseBahamutZeroProgress(int progress, int strength)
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
 *      Bahamut ZERO.
 * HOW: Takes off the place of the scene and turns the rest back by the scene's matrix. The
 *      shift of the matrix is read as short words.
 * Entry: the actor, the bone or -1 for the actor's own place, the matrix of the scene, the
 *        vector for the result.
 * Exit: nothing; the vector is set. */
/* @implements 0x004848BB ff7 GetBahamutZeroScenePlace */
void GetBahamutZeroScenePlace(int actor, int bone, BahamutZeroSceneMatrix *sceneMatrix, PointWork *place)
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

/* WHAT IT DOES: Task that leads the summon Bahamut ZERO: it starts every part of the scene at
 *      its time.
 * HOW: Frame 0 loads the four files of the sky. From 5 the screen turns white; at 34 the stage
 *      and actors 4 to 9 are hidden. 35: earth, stars and nebulae. 55 to 234: the view rolls
 *      round once. 235: the sun with its lens flares. 395: light gathers for the breath. 440:
 *      rings, ball and streaks at the mouth, at 515 the breath. 545: the breath hits the earth.
 *      585: the sky over the stage, which bursts open. 655: the stage is seen again for a moment.
 *      665: the breath hits the ground and explodes. 755: the targets show their hits, the stage
 *      comes back and files and sounds are freed. It stands still while the battle is paused, but
 *      works out the matrix to the camera each frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the parts of the scene are started. */
/* @implements 0x00484986 ff7 LeadBahamutZeroSummon */
void LeadBahamutZeroSummon(void)
{
    int ownUnused[50];
    int fileSize;
    int pathBuffer[50];
    MovingEffectTask *part;
    int unused;
    ImpactRecord *messageRef;
    int slot;
    EffectTask *theScene;
    int time;

    theScene = &effectTasks[currentEffectTask];
    if (!(bahamutZeroLeadScratchSet & 1)) {
        bahamutZeroLeadScratchSet |= 1;
        bahamutZeroLeadScratch = (EffectScratchWork *)GetScratchpad(0);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, bahamutZeroSceneMatrix, (PsxMatrixNode *)bahamutZeroToCamera);
    if (battlePaused) {
    } else {
        time = theScene->frame;
        if (time < 5) {
            if (!theScene->frame) {
                sprintf((int)pathBuffer, (int)"%s/SKY_A.LMD", (int)battleDataPath);
                bahamutZeroFirstSkyMeshFile = LoadWholeFile(&fileSize, (char *)pathBuffer);
                sprintf((int)pathBuffer, (int)"%s/SKY_C.LMD", (int)battleDataPath);
                bahamutZeroSecondSkyMeshFile = LoadWholeFile(&fileSize, (char *)pathBuffer);
                sprintf((int)pathBuffer, (int)"%s/SKY_B.PLY", (int)battleDataPath);
                bahamutZeroFirstSkyChangeFile = LoadWholeFile(&fileSize, (char *)pathBuffer);
                sprintf((int)pathBuffer, (int)"%s/SKY_D.PLY", (int)battleDataPath);
                bahamutZeroSecondSkyChangeFile = LoadWholeFile(&fileSize, (char *)pathBuffer);
            }
        } else {
            time -= 5;
            if (time < 30) {
                if (!time) {
                    messageRef = NewEffectMessage(7);
                    messageRef->angle = 7;
                }
                if (!time) {
                    FadeScreenToWhite(25);
                }
                if (time == 29) {
                    stageHideFlags |= 7;
                    for (slot = 4; slot < 10; slot++) {
                        bahamutZeroKeptDisplayFlags[slot] = battleActorStates[slot].displayFlags;
                        battleActorStates[slot].displayFlags |= 2;
                        battleActorStates[slot].displayFlags |= 4;
                    }
                }
                if (!time) {
                    PlayEffectSound(34, 64, 0);
                }
            } else {
                time -= 30;
                if (time < 20) {
                    if (time == 5) {
                        FadeScreenFromWhite(15);
                    }
                    if (!time) {
                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroEarthTask)];
                        part->z = 0;
                        part->y = 0;
                        part->x = 0;
                        part->stepZ = 0;
                        part->stepY = 0;
                        part->stepX = 0;
                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroStarsTask)];
                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroNebulaeTask)];
                    }
                } else {
                    time -= 20;
                    if (time < 180) {
                        RollBahamutZeroView(time);
                    } else {
                        time -= 180;
                        if (time < 30) {
                            if (!time) {
                                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBahamutZeroSunTask)];
                            }
                            if (time == 5) {
                                PlayEffectSound(34, 64, 1);
                            }
                        } else {
                            time -= 30;
                            if (time < 15) {
                            } else {
                                time -= 15;
                                if (time < 10) {
                                } else {
                                    time -= 10;
                                    if (time < 15) {
                                    } else {
                                        time -= 15;
                                        if (time < 20) {
                                        } else {
                                            time -= 20;
                                            if (time < 20) {
                                            } else {
                                                time -= 20;
                                                if (time < 20) {
                                                } else {
                                                    time -= 20;
                                                    if (time < 30) {
                                                    } else {
                                                        time -= 30;
                                                        if (time < 30) {
                                                            if (!time) {
                                                                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBahamutZeroGatherRaysTask)];
                                                                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroGatherGlowTask)];
                                                            }
                                                        } else {
                                                            time -= 30;
                                                            if (time < 15) {
                                                            } else {
                                                                time -= 15;
                                                                if (time < 90) {
                                                                    if (!time) {
                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBahamutZeroBreathRingsTask)];
                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroBreathBallTask)];
                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBahamutZeroBreathStreaksTask)];
                                                                    }
                                                                    if (time == 75) {
                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroBreathTask)];
                                                                    }
                                                                    if (!time) {
                                                                        PlayEffectSound(34, 64, 2);
                                                                        UnloadSoundEffect(674, 0);
                                                                        UnloadSoundEffect(675, 0);
                                                                        UnloadSoundEffect(676, 0);
                                                                    }
                                                                } else {
                                                                    time -= 90;
                                                                    if (time < 55) {
                                                                        if (time == 15) {
                                                                            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroFirstImpactTask)];
                                                                        }
                                                                        if (time == 15) {
                                                                            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroSecondImpactTask)];
                                                                        }
                                                                        if (time == 35) {
                                                                            messageRef = NewEffectMessage(7);
                                                                            messageRef->angle = 8;
                                                                        }
                                                                        if (time == 46) {
                                                                            FadeScreenToWhite(6);
                                                                        }
                                                                    } else {
                                                                        time -= 55;
                                                                        if (time < 70) {
                                                                            if (!time) {
                                                                                messageRef = NewEffectMessage(7);
                                                                                messageRef->angle = 9;
                                                                            }
                                                                            if (!time) {
                                                                                FadeScreenFromWhite(6);
                                                                            }
                                                                            if (!time) {
                                                                                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroSkyTask)];
                                                                                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)BlackenBahamutZeroViewTask)];
                                                                                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroSkyGlintTask)];
                                                                            }
                                                                            if (time == 25) {
                                                                                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroSkyGlowTask)];
                                                                            }
                                                                            if (time == 57) {
                                                                                messageRef = NewEffectMessage(7);
                                                                                messageRef->angle = 10;
                                                                            }
                                                                            if (time == 10) {
                                                                                PlayEffectSound(34, 64, 3);
                                                                                UnloadSoundEffect(677, 1);
                                                                                UnloadSoundEffect(678, 1);
                                                                                UnloadSoundEffect(679, 1);
                                                                            }
                                                                        } else {
                                                                            time -= 70;
                                                                            if (time < 10) {
                                                                                if (!time) {
                                                                                    stageHideFlags &= 0xf8;
                                                                                    stageColourBlue = 0;
                                                                                    stageColourGreen = stageColourBlue;
                                                                                    stageColourRed = stageColourGreen;
                                                                                    stageFadeLevel = 0;
                                                                                    FadeStageBrightness(0x1000, 10);
                                                                                }
                                                                                if (!time) {
                                                                                    for (slot = 4; slot < 10; slot++) {
                                                                                        battleActorStates[slot].displayFlags = bahamutZeroKeptDisplayFlags[slot];
                                                                                    }
                                                                                }
                                                                                if (time == 9) {
                                                                                    stageHideFlags |= 7;
                                                                                }
                                                                            } else {
                                                                                time -= 10;
                                                                                if (time < 90) {
                                                                                    if (!time) {
                                                                                        bahamutZeroSparks = (BahamutZeroSpark *)bahamutZeroSparkMemory;
                                                                                        ClearBahamutZeroSparks();
                                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroStrikeTask)];
                                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBahamutZeroBombsTask)];
                                                                                        StartEffectTask((int)RunBahamutZeroSparksTask);
                                                                                    }
                                                                                    if (time == 1) {
                                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroBlastGlowTask)];
                                                                                    }
                                                                                    if (time == 1) {
                                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroBlastShellTask)];
                                                                                    }
                                                                                    if (time == 1) {
                                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroBlastTask)];
                                                                                    }
                                                                                    if (time == 1) {
                                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBahamutZeroBlastRingsTask)];
                                                                                    }
                                                                                    if (time == 1) {
                                                                                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartBahamutZeroBlastLinesTask)];
                                                                                    }
                                                                                    if (time == 60) {
                                                                                        FadeScreenToWhite(15);
                                                                                    }
                                                                                    if (!time) {
                                                                                        PlayEffectSound(34, 64, 4);
                                                                                        UnloadSoundEffect(680, 2);
                                                                                        UnloadSoundEffect(681, 2);
                                                                                        UnloadSoundEffect(682, 2);
                                                                                    }
                                                                                } else {
                                                                                    FadeScreenFromWhite(15);
                                                                                    stageHideFlags &= 0xf8;
                                                                                    stageFadeLevel = 0;
                                                                                    for (slot = 0; slot < 10; slot++) {
                                                                                        if (bahamutZeroTargetMask & 1 << slot) {
                                                                                            ShowTargetHit(slot);
                                                                                        }
                                                                                    }
                                                                                    stageHideFlags = 0;
                                                                                    theScene->state = 0xffff;
                                                                                    if (bahamutZeroBlast) {
                                                                                        FreeMemory((int)bahamutZeroBlast, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0xc20);
                                                                                        bahamutZeroBlast = 0;
                                                                                    }
                                                                                    if (bahamutZeroFirstSkyMeshFile) {
                                                                                        FreeMemory((int)bahamutZeroFirstSkyMeshFile, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0xc26);
                                                                                        bahamutZeroFirstSkyMeshFile = 0;
                                                                                    }
                                                                                    if (bahamutZeroSecondSkyMeshFile) {
                                                                                        FreeMemory((int)bahamutZeroSecondSkyMeshFile, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0xc2b);
                                                                                        bahamutZeroSecondSkyMeshFile = 0;
                                                                                    }
                                                                                    if (bahamutZeroFirstSkyChangeFile) {
                                                                                        FreeMemory((int)bahamutZeroFirstSkyChangeFile, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0xc30);
                                                                                        bahamutZeroFirstSkyChangeFile = 0;
                                                                                    }
                                                                                    if (bahamutZeroSecondSkyChangeFile) {
                                                                                        FreeMemory((int)bahamutZeroSecondSkyChangeFile, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0xc35);
                                                                                        bahamutZeroSecondSkyChangeFile = 0;
                                                                                    }
                                                                                    UnloadSoundEffect(683, 3);
                                                                                    UnloadSoundEffect(684, 3);
                                                                                    UnloadSoundEffect(685, 3);
                                                                                    UnloadSoundEffect(686, 4);
                                                                                    UnloadSoundEffect(687, 4);
                                                                                    UnloadSoundEffect(688, 4);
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
                    }
                }
            }
        }
        theScene->frame++;
    }
}

/* WHAT IT DOES: Empties the 500 places for the small parts of Bahamut ZERO's explosion.
 * HOW: A place is free when it has no routine.
 * Entry: nothing.
 * Exit: nothing; all places are free. */
/* @implements 0x00485431 ff7 ClearBahamutZeroSparks */
void ClearBahamutZeroSparks(void)
{
    int i;

    for (i = 0; i < 500; i++) {
        bahamutZeroSparkRoutines[i] = 0;
    }
}

/* WHAT IT DOES: Task that runs the small parts of Bahamut ZERO's explosion.
 * HOW: Calls the routine of each used place with the place's data. A part whose state has
 *      become -1 is freed. The task ends when no part is left and no other effect task runs.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the parts are moved and drawn. */
/* @implements 0x00485464 ff7 RunBahamutZeroSparksTask */
void RunBahamutZeroSparksTask(void)
{
    int spark;
    s16 *taskState;
    int theLiveCount;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    theLiveCount = 0;
    for (spark = 0; spark < 500; spark++) {
        if (bahamutZeroSparkRoutines[spark]) {
            ((int (*)(int))bahamutZeroSparkRoutines[spark])((int)bahamutZeroSparks + spark * 32);
            if (bahamutZeroSparks[spark].state == -1) {
                bahamutZeroSparkRoutines[spark] = 0;
            } else {
                theLiveCount++;
            }
        }
    }
    if (!theLiveCount && effectTaskCount <= 1) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Task that draws the earth in the scene of Bahamut ZERO.
 * HOW: Two models at three times their size: the earth and a blended layer that turns slowly on
 *      it. Seen for 110 frames, black for 90, coming back over 55, seen for 295 more.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the earth is drawn. */
/* @implements 0x00485515 ff7 DrawBahamutZeroEarthTask */
void DrawBahamutZeroEarthTask(void)
{
    int progress;
    EffectTask *earth;
    int time;

    earth = &effectTasks[currentEffectTask];
    if (!(bahamutZeroEarthScratchSet & 1)) {
        bahamutZeroEarthScratchSet |= 1;
        bahamutZeroEarthScratch = (BahamutZeroEarthScratch *)GetScratchpad(0);
    }
    bahamutZeroEarthModel = GetDrawingOfSet(4, bahamutZeroDrawings);
    bahamutZeroEarthLayerModel = GetDrawingOfSet(5, bahamutZeroDrawings);
    time = earth->frame;
    if (time < 110) {
        bahamutZeroEarthLayerFade = 0;
        bahamutZeroEarthFade = bahamutZeroEarthLayerFade;
    } else {
        time -= 110;
        if (time < 90) {
            bahamutZeroEarthLayerFade = 0x1000;
            bahamutZeroEarthFade = bahamutZeroEarthLayerFade;
        } else {
            time -= 90;
            if (time < 55) {
                progress = (time << 12) / 55;
                bahamutZeroEarthLayerFade = 0x1000 - progress;
                bahamutZeroEarthFade = bahamutZeroEarthLayerFade;
            } else {
                time -= 55;
                if (time < 295) {
                    bahamutZeroEarthLayerFade = 0;
                    bahamutZeroEarthFade = bahamutZeroEarthLayerFade;
                } else {
                    earth->state = 0xffff;
                    return;
                }
            }
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)earth + 4), (PsxMatrix *)((int)bahamutZeroEarthScratch + 16));
    bahamutZeroEarthScratch->shiftZ = 0;
    bahamutZeroEarthScratch->shiftY = 0;
    bahamutZeroEarthScratch->shiftX = 0;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroEarthScratch + 16), (ScaleWork *)bahamutZeroEarthScale);
    PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)((int)bahamutZeroEarthScratch + 16), (PsxMatrixNode *)((int)bahamutZeroEarthScratch + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroEarthScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroEarthScratch + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroEarthModel, battleOrderingTable + 0x4060, 0, battlePacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)earth + 12), (PsxMatrix *)((int)bahamutZeroEarthScratch + 16));
    bahamutZeroEarthScratch->shiftZ = 0;
    bahamutZeroEarthScratch->shiftY = 0;
    bahamutZeroEarthScratch->shiftX = 0;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroEarthScratch + 16), (ScaleWork *)bahamutZeroEarthLayerScale);
    PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)((int)bahamutZeroEarthScratch + 16), (PsxMatrixNode *)((int)bahamutZeroEarthScratch + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroEarthScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroEarthScratch + 16));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroEarthLayerModel, battleOrderingTable + 0x405c, 0, battlePacketPointer);
    if (!battlePaused) {
        earth->frame++;
        earth->y = earth->y;
        earth->stepY += 0xfffc;
    }
}

/* WHAT IT DOES: Task that draws the stars in the scene of Bahamut ZERO.
 * HOW: The model turns with the camera but stays at a fixed distance before it, for 550 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the stars are drawn. */
/* @implements 0x0048581A ff7 DrawBahamutZeroStarsTask */
void DrawBahamutZeroStarsTask(void)
{
    EffectTask *stars;

    stars = &effectTasks[currentEffectTask];
    if (!(bahamutZeroStarScratchSet & 1)) {
        bahamutZeroStarScratchSet |= 1;
        bahamutZeroStarScratch = (EffectScratchWork *)GetScratchpad(0);
    }
    bahamutZeroStarModel = GetDrawingOfSet(17, bahamutZeroDrawings);
    PsxMulMatrix0((PsxMatrix *)bahamutZeroToCamera, (PsxMatrix *)bahamutZeroStarMatrix, (PsxTurnMatrix *)bahamutZeroStarScratch);
    PsxScaleMatrixL((PsxMatrix *)bahamutZeroStarScratch, (ScaleWork *)bahamutZeroStarScale);
    PsxSetRotMatrix((PsxTurnMatrix *)bahamutZeroStarScratch);
    PsxSetTransMatrix((PsxMatrixNode *)bahamutZeroStarMatrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroStarModel, battleOrderingTable + 0x406c, 0, battlePacketPointer);
    if (!battlePaused) {
        stars->frame++;
        if (stars->frame >= 550) {
            stars->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that draws the backdrop of space: six tiles of one picture and three
 *      nebulae on it.
 * HOW: Works out from the matrix to the camera how far the camera is turned to the side and up
 *      or down, and shifts the pictures by that. The tiles repeat every 256 dots, the nebulae
 *      every 768, and they are shifted twice as much. Lasts 550 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the backdrop is drawn. */
/* @implements 0x0048591A ff7 DrawBahamutZeroNebulaeTask */
void DrawBahamutZeroNebulaeTask(void)
{
    int firstNebula;
    int curNebulaSprite1;
    int curNebulaSprite2;
    int pitchShift;
    int i;
    int y;
    int x;
    int angle;
    int shiftX;
    EffectTask *backdropHeld;
    int flatLengthHeld;

    backdropHeld = &effectTasks[currentEffectTask];
    firstNebula = 30;
    curNebulaSprite1 = 31;
    curNebulaSprite2 = 32;
    if (!(bahamutZeroNebulaScratchSet & 1)) {
        bahamutZeroNebulaScratchSet |= 1;
        bahamutZeroNebulaScratch = (BahamutZeroNebulaScratch *)GetScratchpad(0);
    }
    bahamutZeroNebulaScratch->tilt00 = 0x1000;
    bahamutZeroNebulaScratch->tilt01 = 0;
    bahamutZeroNebulaScratch->tilt02 = 0;
    bahamutZeroNebulaScratch->tilt10 = 0;
    bahamutZeroNebulaScratch->tilt11 = bahamutZeroToCamera11;
    bahamutZeroNebulaScratch->tilt12 = -bahamutZeroToCamera12;
    bahamutZeroNebulaScratch->tilt20 = 0;
    bahamutZeroNebulaScratch->tilt21 = bahamutZeroToCamera12;
    bahamutZeroNebulaScratch->tilt22 = bahamutZeroToCamera11;
    PsxMulMatrix2((PsxMatrix *)bahamutZeroToCamera, (PsxMatrixNode *)((int)bahamutZeroNebulaScratch + 24));
    angle = PsxArcTan(bahamutZeroNebulaScratch->tilt22, bahamutZeroNebulaScratch->tilt02);
    shiftX = angle * 0x800 >> 12;
    bahamutZeroNebulaScratch->sightX = bahamutZeroToCamera02;
    bahamutZeroNebulaScratch->sightY = 0;
    bahamutZeroNebulaScratch->sightZ = bahamutZeroToCamera22;
    bahamutZeroSightLengthSquared = PsxVectorNormal((EffectScratchWork *)((int)bahamutZeroNebulaScratch + 8), (EffectScratchWork *)((int)bahamutZeroNebulaScratch + 8));
    flatLengthHeld = PsxSquareRoot0(bahamutZeroSightLengthSquared);
    angle = PsxArcTan(bahamutZeroToCamera12, flatLengthHeld);
    pitchShift = angle * 0x800 >> 12;
    x = shiftX & 0xff;
    y = pitchShift & 0xff;
    bahamutZeroBackdropX = -x;
    bahamutZeroBackdropY = -y;
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(29, bahamutZeroDrawings));
    battlePacketPointer = (PsxTexturedPacket *)DrawBahamutZeroBackdropSprite((BahamutZeroBackdropPicture *)&bahamutZeroBackdropX, 0x3f7ff972, (int)battlePacketPointer);
    bahamutZeroBackdropX += 256;
    battlePacketPointer = (PsxTexturedPacket *)DrawBahamutZeroBackdropSprite((BahamutZeroBackdropPicture *)&bahamutZeroBackdropX, 0x3f7ff972, (int)battlePacketPointer);
    bahamutZeroBackdropX += 256;
    battlePacketPointer = (PsxTexturedPacket *)DrawBahamutZeroBackdropSprite((BahamutZeroBackdropPicture *)&bahamutZeroBackdropX, 0x3f7ff972, (int)battlePacketPointer);
    bahamutZeroBackdropY += 256;
    battlePacketPointer = (PsxTexturedPacket *)DrawBahamutZeroBackdropSprite((BahamutZeroBackdropPicture *)&bahamutZeroBackdropX, 0x3f7ff972, (int)battlePacketPointer);
    bahamutZeroBackdropX -= 256;
    battlePacketPointer = (PsxTexturedPacket *)DrawBahamutZeroBackdropSprite((BahamutZeroBackdropPicture *)&bahamutZeroBackdropX, 0x3f7ff972, (int)battlePacketPointer);
    bahamutZeroBackdropX -= 256;
    battlePacketPointer = (PsxTexturedPacket *)DrawBahamutZeroBackdropSprite((BahamutZeroBackdropPicture *)&bahamutZeroBackdropX, 0x3f7ff972, (int)battlePacketPointer);
    for (i = 0; i < 3; i++) {
        x = bahamutZeroNebulaPlaces[i].x - shiftX;
        x = (x % 768 + 768) % 768 - 128;
        y = bahamutZeroNebulaPlaces[i].y - pitchShift;
        y = (y % 768 + 768) % 768 - 128;
        x *= 2;
        y *= 2;
        bahamutZeroNebulaPictures[i].x = x;
        bahamutZeroNebulaPictures[i].y = y;
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(*(int *)((char *)&firstNebula + i * 4), bahamutZeroDrawings));
        battlePacketPointer = (PsxTexturedPacket *)DrawBahamutZeroBackdropSprite((BahamutZeroBackdropPicture *)&bahamutZeroNebulaPictures[i], 0x3f7fbe77, (int)battlePacketPointer);
    }
    if (!battlePaused) {
        backdropHeld->frame++;
        if (backdropHeld->frame >= 550) {
            backdropHeld->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one picture of the backdrop of space.
 * HOW: Fills an upright rectangle packet, blended, with a fixed depth.
 * Entry: the picture with place, size and texture, the depth as a float's bits, the packet
 *        pointer, which is not used.
 * Exit: the packet. */
/* @implements 0x00485D4A ff7 DrawBahamutZeroBackdropSprite */
PsxSpritePacket *DrawBahamutZeroBackdropSprite(BahamutZeroBackdropPicture *picture, int depth, int packets)
{
    PsxSpritePacket *packet;

    packet = (PsxSpritePacket *)GetPrimitiveBuffer();
    packet->tag = 0x4000000;
    packet->colour = picture->colour;
    packet->position = picture->position;
    packet->u = picture->u;
    packet->v = picture->v;
    packet->palette = picture->palette;
    packet->size = picture->size;
    ((int (*)(int, int))SetPrimitiveDepth)(depth, 0x3f800000);
    *(u8 *)((char *)packet + 7) |= 2;
    DrawPsxPrimitive((PsxPacket *)packet);
    return packet;
}

/* WHAT IT DOES: Task that starts the parts of the sun.
 * HOW: The first glow at frame 0, the second at 6, the lens flares at 23. Then it ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the parts are running. */
/* @implements 0x00485DDA ff7 StartBahamutZeroSunTask */
void StartBahamutZeroSunTask(void)
{
    int part;
    EffectTask *sun;

    sun = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!sun->frame) {
            part = StartEffectTask((int)DrawBahamutZeroFirstSunTask) * 32 + (int)&effectTasks[0].state;
            bahamutZeroSunPartCount++;
        }
        if (sun->frame == 6) {
            part = StartEffectTask((int)DrawBahamutZeroSecondSunTask) * 32 + (int)&effectTasks[0].state;
            bahamutZeroSunPartCount++;
        }
        if (sun->frame == 23) {
            part = StartEffectTask((int)DrawBahamutZeroLensFlareTask) * 32 + (int)&effectTasks[0].state;
            bahamutZeroSunPartCount++;
        }
        if (bahamutZeroSunPartCount >= 3) {
            sun->state = 0xffff;
        }
        sun->frame++;
    }
}

/* WHAT IT DOES: Task that draws the first glow of the sun.
 * HOW: Faces the camera at a fixed distance from the scene's middle on the screen; moves up and
 *      to the left for 30 frames, ever slower, and stays for 80.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the glow is drawn. */
/* @implements 0x00485ECB ff7 DrawBahamutZeroFirstSunTask */
void DrawBahamutZeroFirstSunTask(void)
{
    PsxTurnMatrix *matrix;
    int progress;
    EffectTask *thisGlow;
    int time;

    thisGlow = &effectTasks[currentEffectTask];
    bahamutZeroFirstSunModel = GetDrawingOfSet(6, bahamutZeroDrawings);
    matrix = PlaceBahamutZeroSprite((EffectScratchVector *)bahamutZeroFirstSunPlace, 0x2800, 0);
    time = thisGlow->frame;
    if (time < 30) {
        progress = (time << 12) / 30;
        progress = EaseBahamutZeroProgress(progress, 384);
        matrix->transX = matrix->transX + (progress * -500 >> 12) + (-400);
        matrix->transY = matrix->transY + (progress * -700 >> 12) + (-500);
    } else {
        time -= 30;
        if (time < 80) {
            matrix->transX -= 900;
            matrix->transY -= 0x4b0;
        } else {
            thisGlow->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroFirstSunModel, battleOrderingTable + 0x4060, 0, battlePacketPointer);
    if (!battlePaused) {
        thisGlow->frame++;
    }
}

/* WHAT IT DOES: Sets the matrix for a model of Bahamut ZERO's scene that faces the camera.
 * HOW: Puts the size in the matrix, turns the point by the matrix from the scene to the camera
 *      and moves it along z by the given depth, as far as the line of sight goes that way.
 * Entry: the point, the size (0x1000 is 1), the depth to add, 0 for none.
 * Exit: the address of the matrix, which is also set for the drawing. */
/* @implements 0x00486022 ff7 PlaceBahamutZeroSprite */
PsxTurnMatrix *PlaceBahamutZeroSprite(EffectScratchVector *point, s16 size, int depth)
{
    int sight[2];
    int sightZ;
    int unused;
    int transformFlag;

    bahamutZeroSpriteScaleZ = size;
    bahamutZeroSpriteScaleY = bahamutZeroSpriteScaleZ;
    bahamutZeroSpriteScaleX = bahamutZeroSpriteScaleY;
    PsxSetRotMatrix((PsxTurnMatrix *)bahamutZeroToCamera);
    PsxSetTransMatrix((PsxMatrixNode *)bahamutZeroToCamera);
    PsxRotTrans(point, (EffectScratchWork *)bahamutZeroSpritePlace, &transformFlag);
    if (depth) {
        PsxVectorNormal((EffectScratchWork *)bahamutZeroSpritePlace, (EffectScratchWork *)sight);
        bahamutZeroSpriteZ += sightZ * depth >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&bahamutZeroSpriteScaleX);
    PsxSetTransMatrix((PsxMatrixNode *)&bahamutZeroSpriteScaleX);
    return (PsxTurnMatrix *)&bahamutZeroSpriteScaleX;
}

/* WHAT IT DOES: Task that draws the second glow of the sun.
 * HOW: Faces the camera, away from the scene's middle on the screen; moves up and to the left
 *      for 60 frames, ever slower, and stays for 44.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the glow is drawn. */
/* @implements 0x004860CF ff7 DrawBahamutZeroSecondSunTask */
void DrawBahamutZeroSecondSunTask(void)
{
    PsxTurnMatrix *matrix;
    int progress;
    EffectTask *thisGlow;
    int time;

    thisGlow = &effectTasks[currentEffectTask];
    bahamutZeroSecondSunModel = GetDrawingOfSet(7, bahamutZeroDrawings);
    matrix = PlaceBahamutZeroSprite((EffectScratchVector *)bahamutZeroSecondSunPlace, 0x3000, 0);
    time = thisGlow->frame;
    if (time < 60) {
        progress = (time << 12) / 60;
        progress = EaseBahamutZeroProgress(progress, 384);
        matrix->transX = matrix->transX + (progress * -0x4e2 >> 12) + (-0x4b0);
        matrix->transY = matrix->transY + (progress * -0x5dc >> 12) + (-0xbb8);
    } else {
        time -= 60;
        if (time < 44) {
            matrix->transX -= 0x992;
            matrix->transY -= 0x1194;
        } else {
            thisGlow->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroSecondSunModel, battleOrderingTable + 0x4060, 0, battlePacketPointer);
    if (!battlePaused) {
        thisGlow->frame++;
    }
}

/* WHAT IT DOES: Task that draws the lens flares of the sun.
 * HOW: Five pictures of four lenses lie on a slanted line away from the sun. They spread out in
 *      3 frames and fade to black in 22.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the lens flares are drawn. */
/* @implements 0x00486226 ff7 DrawBahamutZeroLensFlareTask */
void DrawBahamutZeroLensFlareTask(void)
{
    PsxTurnMatrix *matrix;
    int curSpread;
    int i;
    int directionY;
    EffectTask *flares;
    int fadeHeld;
    int time;
    int directionXUsed;

    flares = &effectTasks[currentEffectTask];
    if (!(bahamutZeroLensScratchSet & 1)) {
        bahamutZeroLensScratchSet |= 1;
        bahamutZeroLensScratch = (PsxMatrixNode *)GetScratchpad(0);
    }
    time = flares->frame;
    if (time < 3) {
        curSpread = (time << 12) / 3;
        fadeHeld = 0;
    } else {
        time -= 3;
        if (time < 22) {
            curSpread = 0x1000;
            fadeHeld = (time << 12) / 22;
        } else {
            flares->state = 0xffff;
            return;
        }
    }
    PsxSetFarColour(0, 0, 0);
    PsxDpqColour((ColourBytes *)bahamutZeroLensFullColour, fadeHeld, (ColourBytes *)bahamutZeroLensColour);
    matrix = PlaceBahamutZeroSprite((EffectScratchVector *)bahamutZeroLensFlarePlace, 0x2000, -0x1388);
    bahamutZeroLensScratch->transZ = matrix->transZ;
    directionXUsed = PsxSin(640);
    directionY = PsxCos(640);
    for (i = 0; i < 5; i++) {
        bahamutZeroLensScratch->transX = matrix->transX + ((bahamutZeroLensFlares[i].distance * directionXUsed >> 12) * curSpread >> 12) + (-0x6a4);
        bahamutZeroLensScratch->transY = matrix->transY + ((bahamutZeroLensFlares[i].distance * directionY >> 12) * curSpread >> 12) + (-0x1194);
        PsxSetTransMatrix(bahamutZeroLensScratch);
        bahamutZeroLensAnimation = GetSecondOfSet(bahamutZeroLensDrawings[bahamutZeroLensFlares[i].lens], bahamutZeroDrawings);
        bahamutZeroLensTexture = GetSpriteOfSet(bahamutZeroLensDrawings[bahamutZeroLensFlares[i].lens], bahamutZeroDrawings);
        battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bahamutZeroLensAnimation, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    }
    if (!battlePaused) {
        flares->frame++;
    }
}

/* WHAT IT DOES: Task that lets rays run together at the place where the breath will start.
 * HOW: Eight rays a frame for 35 frames, each from a random direction round the place. The
 *      branch of if (0) is left out by the compiler; it holds a fixed distance.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the rays are started. */
/* @implements 0x0048645B ff7 StartBahamutZeroGatherRaysTask */
void StartBahamutZeroGatherRaysTask(void)
{
    int curRandomDistance;
    MovingEffectTask *ray;
    int budget;
    EffectTask *gather;
    int distance;
    int oneAngle;

    gather = &effectTasks[currentEffectTask];
    if (!(bahamutZeroGatherScratchSet & 1)) {
        bahamutZeroGatherScratchSet |= 1;
        bahamutZeroGatherScratch = (EffectScratchWork *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    budget = (gather->frame * 0x800 & 0xff) + 0x800;
    while (budget >= 256) {
        ray = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroGatherRayTask)];
        ray->valueC = 0;
        ray->stepC = 0;
        oneAngle = rand() & 0xfff;
        ray->valueD = oneAngle;
        if (0) {
            curRandomDistance = 0x7d0;
        } else {
            curRandomDistance = rand() % 600 + 0x578;
        }
        distance = curRandomDistance;
        ray->stepX = distance * PsxSin(oneAngle) >> 12;
        ray->stepY = -distance * PsxCos(oneAngle) >> 12;
        ray->stepZ = 0;
        ray->x = 0;
        ray->y = 0xd8f0;
        ray->z = 0xd8f0;
        budget -= 256;
    }
    gather->frame++;
    if (gather->frame >= 35) {
        gather->state = 0xffff;
    }
}

/* WHAT IT DOES: Task that draws one ray running to the place where the breath will start.
 * HOW: For 10 frames it comes nearer to the place and grows shorter, turned to its direction.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ray is drawn. */
/* @implements 0x004865E0 ff7 DrawBahamutZeroGatherRayTask */
void DrawBahamutZeroGatherRayTask(void)
{
    int distancePart;
    int part;
    MovingEffectTask *theRay;
    int unused;

    theRay = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(bahamutZeroGatherRayScratchSet & 1)) {
        bahamutZeroGatherRayScratchSet |= 1;
        bahamutZeroGatherRayScratch = (ScaleWork *)GetScratchpad(0);
    }
    bahamutZeroGatherRayModel = GetDrawingOfSet(8, bahamutZeroDrawings);
    part = (theRay->frame << 12) / 10;
    distancePart = 0x1000 - EaseBahamutZeroProgress(part, 0) + 767;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)theRay + 20), (PsxMatrix *)((int)bahamutZeroGatherRayScratch + 16));
    bahamutZeroGatherRayScratch->transX = theRay->x + (theRay->stepX * distancePart >> 12);
    bahamutZeroGatherRayScratch->transY = theRay->y + (theRay->stepY * distancePart >> 12);
    bahamutZeroGatherRayScratch->transZ = theRay->z + (theRay->stepZ * distancePart >> 12);
    bahamutZeroGatherRayScratch->scaleZ = 0x400;
    bahamutZeroGatherRayScratch->scaleX = 0x400;
    bahamutZeroGatherRayScratch->scaleY = (0x1000 - part) * 0x5000 >> 12;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroGatherRayScratch + 16), bahamutZeroGatherRayScratch);
    PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)((int)bahamutZeroGatherRayScratch + 16), (PsxMatrixNode *)((int)bahamutZeroGatherRayScratch + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroGatherRayScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroGatherRayScratch + 16));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroGatherRayModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        theRay->frame++;
        if (theRay->frame >= 10) {
            theRay->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that draws the glow where the rays run together.
 * HOW: Grows evenly for 45 frames, facing the camera; fades to black from frame 10 on.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the glow is drawn. */
/* @implements 0x004867CC ff7 DrawBahamutZeroGatherGlowTask */
void DrawBahamutZeroGatherGlowTask(void)
{
    int progress;
    EffectTask *thisGlow;
    int time;
    int size;

    thisGlow = &effectTasks[currentEffectTask];
    bahamutZeroGatherGlowModel = GetDrawingOfSet(9, bahamutZeroDrawings);
    time = thisGlow->frame;
    if (time < 10) {
        bahamutZeroGatherGlowFade = 0;
    } else {
        time -= 10;
        if (time < 35) {
            progress = (time << 12) / 35;
            bahamutZeroGatherGlowFade = progress;
        } else {
            thisGlow->state = 0xffff;
            return;
        }
    }
    progress = (thisGlow->frame << 12) / 45;
    progress = EaseBahamutZeroProgress(progress, 0);
    size = progress * 0xa00 >> 12;
    PlaceBahamutZeroSprite((EffectScratchVector *)bahamutZeroGatherPlace, size, 0);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroGatherGlowModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        thisGlow->frame++;
    }
}

/* WHAT IT DOES: Task that lets rings close in on the mouth of Bahamut ZERO.
 * HOW: For 65 frames, first 4 of 256 parts of a ring a frame, at the end about half a ring.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the rings are started. */
/* @implements 0x004868EC ff7 StartBahamutZeroBreathRingsTask */
void StartBahamutZeroBreathRingsTask(void)
{
    int newTask;
    int part;
    EffectTask *rings;

    rings = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        part = (rings->frame << 12) / 65;
        bahamutZeroBreathRingDebt = bahamutZeroBreathRingDebt + (part * 124 >> 12) + 4;
        while (bahamutZeroBreathRingDebt >= 256) {
            newTask = StartEffectTask((int)DrawBahamutZeroBreathRingTask) * 32 + (int)&effectTasks[0].state;
            bahamutZeroBreathRingDebt -= 256;
        }
        rings->frame++;
        if (rings->frame >= 65) {
            rings->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that draws one ring at the mouth of Bahamut ZERO.
 * HOW: Sits on bone 6 of the creature, a little before it. Comes out of the black in 5 frames,
 *      stays for 5 and shrinks to nothing on the way.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ring is drawn. */
/* @implements 0x004869A5 ff7 DrawBahamutZeroBreathRingTask */
void DrawBahamutZeroBreathRingTask(void)
{
    int progress;
    EffectTask *ring;
    int time;

    ring = &effectTasks[currentEffectTask];
    if (!(bahamutZeroBreathRingScratchSet & 1)) {
        bahamutZeroBreathRingScratchSet |= 1;
        bahamutZeroBreathRingScratch = (EffectScratchWork *)GetScratchpad(0);
    }
    bahamutZeroBreathRingModel = GetDrawingOfSet(10, bahamutZeroDrawings);
    time = ring->frame;
    if (time < 5) {
        progress = (time << 12) / 5;
        bahamutZeroBreathRingFade = 0x1000 - progress;
    } else {
        time -= 5;
        if (time < 5) {
            bahamutZeroBreathRingFade = 0;
        } else {
            ring->state = 0xffff;
            return;
        }
    }
    progress = (ring->frame << 12) / 10;
    progress = EaseBahamutZeroProgress(progress, -767);
    bahamutZeroBreathRingScaleZ = (progress * -0x1000 >> 12) + 0x1000;
    bahamutZeroBreathRingScaleY = bahamutZeroBreathRingScaleZ;
    bahamutZeroBreathRingScaleX = bahamutZeroBreathRingScaleY;
    GetActorBoneMatrix(3, 6, (PsxTurnMatrix *)summonMouthMatrix);
    PsxCompMatrix((PsxMatrix *)summonMouthMatrix, (char *)&bahamutZeroBreathRingScaleX, (PsxMatrixNode *)bahamutZeroBreathRingScratch);
    PsxSetRotMatrix((PsxTurnMatrix *)bahamutZeroBreathRingScratch);
    PsxSetTransMatrix((PsxMatrixNode *)bahamutZeroBreathRingScratch);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBreathRingModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        ring->frame++;
    }
}

/* WHAT IT DOES: Task that draws the ball of light at the mouth of Bahamut ZERO.
 * HOW: Grows to a quarter of its size in 75 frames, to twice its size in 8, shrinks to three
 *      eighths in 2 and stays for 5. It faces the camera. The line of sight is worked out, but
 *      its part in the place is 0.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ball is drawn. */
/* @implements 0x00486B4F ff7 DrawBahamutZeroBreathBallTask */
void DrawBahamutZeroBreathBallTask(void)
{
    int sight[4];
    int part;
    int flag;
    EffectTask *ballHeld;
    int time;
    int size;

    ballHeld = &effectTasks[currentEffectTask];
    bahamutZeroBreathBallModel = GetDrawingOfSet(11, bahamutZeroDrawings);
    time = ballHeld->frame;
    if (time < 75) {
        part = (time << 12) / 75;
        part = EaseBahamutZeroProgress(part, 0);
        size = part * 0x400 >> 12;
    } else {
        time -= 75;
        if (time < 8) {
            part = (time << 12) / 8;
            part = EaseBahamutZeroProgress(part, 0x4ff);
            size = (part * 0x1c00 >> 12) + 0x400;
        } else {
            time -= 8;
            if (time < 2) {
                part = (time << 12) / 2;
                part = EaseBahamutZeroProgress(part, 511);
                size = (part * -0x1a00 >> 12) + 0x2000;
            } else {
                time -= 2;
                if (time < 5) {
                    size = 0x600;
                } else {
                    ballHeld->state = 0xffff;
                    return;
                }
            }
        }
    }
    bahamutZeroBreathBallScaleZ = size;
    bahamutZeroBreathBallScaleY = bahamutZeroBreathBallScaleZ;
    bahamutZeroBreathBallScaleX = bahamutZeroBreathBallScaleY;
    GetActorBoneMatrix(3, 6, (PsxTurnMatrix *)summonMouthMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)summonMouthMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)summonMouthMatrix);
    PsxRotTrans((EffectScratchVector *)bahamutZeroBreathBallPlace, (EffectScratchWork *)&bahamutZeroBreathBallX, &flag);
    PsxVectorNormal((EffectScratchWork *)&bahamutZeroBreathBallX, (EffectScratchWork *)sight);
    bahamutZeroBreathBallX += 0 * size >> 12;
    bahamutZeroBreathBallY += 0 * size >> 12;
    bahamutZeroBreathBallZ += 0 * size >> 12;
    PsxSetRotMatrix((PsxTurnMatrix *)&bahamutZeroBreathBallScaleX);
    PsxSetTransMatrix((PsxMatrixNode *)&bahamutZeroBreathBallScaleX);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBreathBallModel, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        ballHeld->frame++;
    }
}

/* WHAT IT DOES: Task that lets streaks of light shoot out of the ball at Bahamut ZERO's mouth.
 * HOW: One streak a frame for 63 frames, each a random step further round, with a random width
 *      and a slow turn to one side or the other. The branches of if (0) are left out by the
 *      compiler; they hold fixed values in place of the random ones.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the streaks are started. */
/* @implements 0x00486D88 ff7 StartBahamutZeroBreathStreaksTask */
void StartBahamutZeroBreathStreaksTask(void)
{
    int myWidth;
    int thisTurnSpeed;
    MovingEffectTask *streak;
    int budget;
    EffectTask *streaks;

    streaks = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    budget = (streaks->frame * 256 & 0xff) + 256;
    while (budget >= 256) {
        streak = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroBreathStreakTask)];
        streak->state = streaks->frame;
        streak->x = 0;
        streak->y = 150;
        streak->z = 0xfd12;
        streak->stepY = 0;
        streak->stepX = 0;
        bahamutZeroStreakAngle = bahamutZeroStreakAngle + (rand() & 0x7ff) + 0x400;
        streak->stepZ = bahamutZeroStreakAngle;
        if (0) {
            thisTurnSpeed = 64;
        } else {
            thisTurnSpeed = rand() % 32 + 32;
        }
        streak->otherActor = thisTurnSpeed;
        if (rand() & 0x800) {
            streak->otherActor = -streak->otherActor;
        }
        if (0) {
            myWidth = 0x1000;
        } else {
            myWidth = rand() % 0xa00 + 0x600;
        }
        streak->target = myWidth;
        budget -= 256;
    }
    streaks->frame++;
    if (streaks->frame >= 63) {
        streaks->state = 0xffff;
    }
}

/* WHAT IT DOES: Task that draws one streak of light at Bahamut ZERO's mouth.
 * HOW: A shaded triangle with its tip at the mouth, as it is on the screen, bright at the tip
 *      and dark blue at the other end. Widens for 3 frames, stays for 6, narrows for 3 and
 *      turns slowly.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the streak is drawn when it is in front of the camera. */
/* @implements 0x00486F10 ff7 DrawBahamutZeroBreathStreakTask */
void DrawBahamutZeroBreathStreakTask(void)
{
    PsxShadedQuad *packet;
    int theDepth;
    int progress;
    ShownEffectTask *curStreak;
    int time;

    curStreak = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(bahamutZeroStreakScratchSet & 1)) {
        bahamutZeroStreakScratchSet |= 1;
        bahamutZeroStreakScratch = (ScaleWork *)GetScratchpad(0);
    }
    time = curStreak->frame;
    if (time < 3) {
        progress = (time << 12) / 3;
        bahamutZeroStreakScratch->scaleX = curStreak->valueE * progress >> 12;
    } else {
        time -= 3;
        if (time < 6) {
            bahamutZeroStreakScratch->scaleX = curStreak->valueE;
        } else {
            time -= 6;
            if (time < 3) {
                progress = (time << 12) / 3;
                bahamutZeroStreakScratch->scaleX = curStreak->valueE * (0x1000 - progress) >> 12;
            } else {
                curStreak->state = 0xffff;
                return;
            }
        }
    }
    GetActorBoneMatrix(3, 6, (PsxTurnMatrix *)summonMouthMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)summonMouthMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)summonMouthMatrix);
    bahamutZeroStreakScratch->screenDepth = PsxRotTransPers((EffectScratchVector *)((int)curStreak + 4), (EffectScratchVector *)((int)bahamutZeroStreakScratch + 46), (int *)((int)bahamutZeroStreakScratch + 56), (int *)((int)bahamutZeroStreakScratch + 60));
    PsxRotMatrixYXZ((EffectScratchVector *)((int)curStreak + 12), (PsxMatrix *)((int)bahamutZeroStreakScratch + 16));
    PsxReadGeomOffset((int *)((int)bahamutZeroStreakScratch + 64), (int *)((int)bahamutZeroStreakScratch + 68));
    bahamutZeroStreakScratch->transX = bahamutZeroStreakScratch->screenX - bahamutZeroStreakScratch->centerX;
    bahamutZeroStreakScratch->transY = bahamutZeroStreakScratch->screenY - bahamutZeroStreakScratch->centerY;
    bahamutZeroStreakScratch->transZ = PsxReadGeomScreen();
    bahamutZeroStreakScratch->scaleZ = 0x1000;
    bahamutZeroStreakScratch->scaleY = 0x1000;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroStreakScratch + 16), bahamutZeroStreakScratch);
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroStreakScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroStreakScratch + 16));
    UpdateGteMatrices();
    packet = ProjectBahamutZeroBreathStreak();
    packet->colour0 = 0x32808080;
    packet->colour1 = 0x802020;
    packet->colour2 = 0x802020;
    theDepth = bahamutZeroStreakScratch->screenDepth >> 2;
    if (theDepth > 0) {
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    if (!battlePaused) {
        curStreak->frame++;
        curStreak->stepZ += curStreak->valueF;
    }
}

/* WHAT IT DOES: Makes the packet of a streak of light at Bahamut ZERO's mouth.
 * HOW: Turns the three corners of the streak into places on the screen with the matrix that is
 *      set.
 * Entry: nothing.
 * Exit: the packet, still without colours. */
/* @implements 0x004871AA ff7 ProjectBahamutZeroBreathStreak */
PsxShadedQuad *ProjectBahamutZeroBreathStreak(void)
{
    PsxTexturedQuad *packet;
    int spare;
    int flag;
    int depthPart;

    packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
    PsxRotAverage3Again((ScratchCorners *)bahamutZeroStreakTip, (TracedPoint *)bahamutZeroStreakLeft, (TracedPoint *)bahamutZeroStreakRight, (int)&depthPart, &flag);
    packet->tag = 0x6000000;
    return (PsxShadedQuad *)packet;
}

/* WHAT IT DOES: Task that draws the breath of Bahamut ZERO on its way to the earth.
 * HOW: Grows longer for 30 frames and stays for 40, flickering every second frame. For 15
 *      frames it is thick and starts at the mouth; then it is thin and is seen from afar, first
 *      with a tip at its end, from frame 30 on with a glow that grows where it hits.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the breath is drawn. */
/* @implements 0x004871E7 ff7 DrawBahamutZeroBreathTask */
void DrawBahamutZeroBreathTask(void)
{
    int length;
    int progress;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (!(bahamutZeroBreathScratchSet & 1)) {
        bahamutZeroBreathScratchSet |= 1;
        bahamutZeroBreathScratch = (EffectScratchVector *)GetScratchpad(0);
    }
    bahamutZeroBreathModel = GetDrawingOfSet(12, bahamutZeroDrawings);
    bahamutZeroBreathTipModel = GetDrawingOfSet(13, bahamutZeroDrawings);
    bahamutZeroBreathGlowModel = GetDrawingOfSet(16, bahamutZeroDrawings);
    time = taskNow->frame;
    if (time < 30) {
        progress = (time << 12) / 30;
        length = progress * 0x23b5 >> 12;
    } else {
        time -= 30;
        if (time < 40) {
            length = 0x23b5;
        } else {
            taskNow->state = 0xffff;
            return;
        }
    }
    bahamutZeroBreathTipFade = taskNow->frame & 1 ? 0 : 128;
    bahamutZeroBreathFade = bahamutZeroBreathTipFade;
    PsxSetFarColour(0, 0, 0);
    if (taskNow->frame < 15) {
        PsxRotMatrixYXZ((EffectScratchVector *)bahamutZeroNoTurn, (PsxMatrix *)((int)bahamutZeroBreathScratch + 24));
        bahamutZeroBreathScratch->farMatrixX = 0;
        bahamutZeroBreathScratch->farMatrixY = -50;
        bahamutZeroBreathScratch->farMatrixZ = -950;
        bahamutZeroBreathScratch->scaleY = 0x900;
        bahamutZeroBreathScratch->scaleX = 0x900;
        bahamutZeroBreathScratch->scaleZ = ((length << 12) / 0x13ef << 12) / 512 * 0xc00 >> 12;
        PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroBreathScratch + 24), (ScaleWork *)((int)bahamutZeroBreathScratch + 8));
        GetActorBoneMatrix(3, 6, (PsxTurnMatrix *)summonMouthMatrix);
        PsxCompMatrix((PsxMatrix *)summonMouthMatrix, (char *)((int)bahamutZeroBreathScratch + 24), (PsxMatrixNode *)((int)bahamutZeroBreathScratch + 54));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroBreathScratch + 54));
        PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroBreathScratch + 54));
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBreathModel, battleOrderingTable + 112, 12, battlePacketPointer);
    } else {
        PsxRotMatrixYXZ((EffectScratchVector *)&bahamutZeroBreathTurnX, (PsxMatrix *)((int)bahamutZeroBreathScratch + 24));
        bahamutZeroBreathScratch->farMatrixX = 0;
        bahamutZeroBreathScratch->farMatrixY = -0x2710;
        bahamutZeroBreathScratch->farMatrixZ = -0x2710;
        bahamutZeroBreathScratch->scaleY = 384;
        bahamutZeroBreathScratch->scaleX = 384;
        bahamutZeroBreathScratch->scaleZ = (length << 12) / 0x13ef;
        PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroBreathScratch + 24), (ScaleWork *)((int)bahamutZeroBreathScratch + 8));
        PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)((int)bahamutZeroBreathScratch + 24), (PsxMatrixNode *)((int)bahamutZeroBreathScratch + 54));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroBreathScratch + 54));
        PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroBreathScratch + 54));
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBreathModel, battleOrderingTable + 112, 12, battlePacketPointer);
        if (taskNow->frame < 30) {
            PsxRotMatrixYXZ((EffectScratchVector *)&bahamutZeroBreathTurnX, (PsxMatrix *)((int)bahamutZeroBreathScratch + 24));
            bahamutZeroBreathTipZ = -(length - 637);
            PsxCompMatrix((PsxMatrix *)((int)bahamutZeroBreathScratch + 24), (char *)&bahamutZeroBreathTipScaleX, (PsxMatrixNode *)((int)bahamutZeroBreathScratch + 54));
            PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)((int)bahamutZeroBreathScratch + 54), (PsxMatrixNode *)((int)bahamutZeroBreathScratch + 54));
            PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroBreathScratch + 54));
            PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroBreathScratch + 54));
            battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBreathTipModel, battleOrderingTable + 112, 12, battlePacketPointer);
        } else {
            time = taskNow->frame - 30;
            progress = (time << 12) / 40;
            progress = EaseBahamutZeroProgress(progress, 767);
            PsxRotMatrixYXZ((EffectScratchVector *)bahamutZeroNoTurn, (PsxMatrix *)((int)bahamutZeroBreathScratch + 54));
            bahamutZeroBreathScratch->scaleZ = progress * 32 >> 12;
            bahamutZeroBreathScratch->scaleY = bahamutZeroBreathScratch->scaleZ;
            bahamutZeroBreathScratch->scaleX = bahamutZeroBreathScratch->scaleY;
            PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroBreathScratch + 54), (ScaleWork *)((int)bahamutZeroBreathScratch + 8));
            bahamutZeroBreathScratch->x = bahamutZeroBreathTurnX;
            bahamutZeroBreathScratch->y = bahamutZeroBreathTurnY;
            bahamutZeroBreathScratch->z = 0;
            PsxRotMatrixYXZ(bahamutZeroBreathScratch, (PsxMatrix *)((int)bahamutZeroBreathScratch + 24));
            PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)((int)bahamutZeroBreathScratch + 24), (PsxMatrixNode *)((int)bahamutZeroBreathScratch + 24));
            bahamutZeroBreathScratch->y = 0;
            bahamutZeroBreathScratch->x = 0;
            bahamutZeroBreathScratch->z = -length + 300;
            PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroBreathScratch + 24));
            PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroBreathScratch + 24));
            PsxRotTrans(bahamutZeroBreathScratch, (EffectScratchWork *)((int)bahamutZeroBreathScratch + 72), (int *)((int)bahamutZeroBreathScratch + 84));
            PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroBreathScratch + 54));
            PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroBreathScratch + 54));
            battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBreathGlowModel, battleOrderingTable + 112, 12, battlePacketPointer);
        }
    }
    if (!battlePaused) {
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Task that draws the first ring of light where the breath hits the earth.
 * HOW: Lies on the earth and grows evenly to one and a half times its size in 30 frames, fading
 *      to black from frame 5 on.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ring is drawn. */
/* @implements 0x004877B2 ff7 DrawBahamutZeroFirstImpactTask */
void DrawBahamutZeroFirstImpactTask(void)
{
    int progress;
    EffectTask *theImpact;
    int time;

    theImpact = &effectTasks[currentEffectTask];
    if (!(bahamutZeroFirstImpactScratchSet & 1)) {
        bahamutZeroFirstImpactScratchSet |= 1;
        bahamutZeroFirstImpactScratch = (ScaleWork *)GetScratchpad(0);
    }
    bahamutZeroFirstImpactModel = GetDrawingOfSet(14, bahamutZeroDrawings);
    time = theImpact->frame;
    if (time < 5) {
        bahamutZeroFirstImpactFade = 0;
    } else {
        time -= 5;
        if (time < 25) {
            progress = (time << 12) / 25;
            bahamutZeroFirstImpactFade = progress;
        } else {
            theImpact->state = 0xffff;
            return;
        }
    }
    progress = (theImpact->frame << 12) / 30;
    bahamutZeroFirstImpactScratch->scaleZ = progress * 0x1800 >> 12;
    bahamutZeroFirstImpactScratch->scaleY = bahamutZeroFirstImpactScratch->scaleZ;
    bahamutZeroFirstImpactScratch->scaleX = bahamutZeroFirstImpactScratch->scaleY;
    PsxRotMatrixYXZ((EffectScratchVector *)bahamutZeroFirstImpactAngles, (PsxMatrix *)((int)bahamutZeroFirstImpactScratch + 16));
    bahamutZeroFirstImpactScratch->transX = 0;
    bahamutZeroFirstImpactScratch->transY = -0xdd0;
    bahamutZeroFirstImpactScratch->transZ = -0xdd0;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroFirstImpactScratch + 16), bahamutZeroFirstImpactScratch);
    PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)((int)bahamutZeroFirstImpactScratch + 16), (PsxMatrixNode *)((int)bahamutZeroFirstImpactScratch + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroFirstImpactScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroFirstImpactScratch + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroFirstImpactModel, battleOrderingTable + 0x4054, 0, battlePacketPointer);
    if (!battlePaused) {
        theImpact->frame++;
    }
}

/* WHAT IT DOES: Task that draws the second ring of light where the breath hits the earth.
 * HOW: Lies on the earth and grows evenly to twice its size in 40 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ring is drawn. */
/* @implements 0x0048799C ff7 DrawBahamutZeroSecondImpactTask */
void DrawBahamutZeroSecondImpactTask(void)
{
    int theProgress;
    EffectTask *impact;
    int unused;

    impact = &effectTasks[currentEffectTask];
    if (!(bahamutZeroSecondImpactScratchSet & 1)) {
        bahamutZeroSecondImpactScratchSet |= 1;
        bahamutZeroSecondImpactScratch = (ScaleWork *)GetScratchpad(0);
    }
    bahamutZeroSecondImpactModel = GetDrawingOfSet(15, bahamutZeroDrawings);
    theProgress = (impact->frame << 12) / 40;
    bahamutZeroSecondImpactScratch->scaleZ = theProgress << 13 >> 12;
    bahamutZeroSecondImpactScratch->scaleY = bahamutZeroSecondImpactScratch->scaleZ;
    bahamutZeroSecondImpactScratch->scaleX = bahamutZeroSecondImpactScratch->scaleY;
    PsxRotMatrixYXZ((EffectScratchVector *)bahamutZeroSecondImpactAngles, (PsxMatrix *)((int)bahamutZeroSecondImpactScratch + 16));
    bahamutZeroSecondImpactScratch->transX = 0;
    bahamutZeroSecondImpactScratch->transY = -0xdd0;
    bahamutZeroSecondImpactScratch->transZ = -0xdd0;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroSecondImpactScratch + 16), bahamutZeroSecondImpactScratch);
    PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)((int)bahamutZeroSecondImpactScratch + 16), (PsxMatrixNode *)((int)bahamutZeroSecondImpactScratch + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroSecondImpactScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroSecondImpactScratch + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroSecondImpactModel, battleOrderingTable + 0x4058, 0, battlePacketPointer);
    if (!battlePaused) {
        impact->frame++;
        if (impact->frame >= 40) {
            impact->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that lays a black rectangle behind the sky of Bahamut ZERO's scene.
 * HOW: Fills the whole view at the greatest depth for 70 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the rectangle is drawn. */
/* @implements 0x00487B42 ff7 BlackenBahamutZeroViewTask */
void BlackenBahamutZeroViewTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    bahamutZeroBlackLeft = battleViewX;
    bahamutZeroBlackTop = battleViewY;
    bahamutZeroBlackWidth = battleViewWidth;
    bahamutZeroBlackHeight = battleViewHeight;
    SetPrimitiveDepth(0.9999f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)bahamutZeroBlackPacket);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 70) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that draws the sky before the breath breaks through it, and lets it burst
 *      open.
 * HOW: Two meshes in the same place, each with two pictures of its texture: solid and blended.
 *      For 40 frames the sky moves a little; in the next 15 it grows by three eighths, both
 *      layers turn by different amounts and the corners move towards the opened shape by a
 *      growing weight.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the sky is drawn. */
/* @implements 0x00487BE3 ff7 DrawBahamutZeroSkyTask */
void DrawBahamutZeroSkyTask(void)
{
    int weight;
    int part;
    EffectTask *sky;
    int time;
    int size;

    sky = &effectTasks[currentEffectTask];
    if (!(bahamutZeroSkyScratchSet & 1)) {
        bahamutZeroSkyScratchSet |= 1;
        bahamutZeroSkyScratch = (EffectScratchWork *)GetScratchpad(0);
    }
    if (!sky->frame) {
        bahamutZeroFirstSkyMesh = bahamutZeroFirstSkyMeshFile;
        bahamutZeroSecondSkyMesh = bahamutZeroSecondSkyMeshFile;
        bahamutZeroFirstSkyChanges = bahamutZeroFirstSkyChangeFile;
        bahamutZeroSecondSkyChanges = bahamutZeroSecondSkyChangeFile;
    }
    time = sky->frame;
    if (time < 40) {
        part = (time << 12) / 40;
        bahamutZeroFirstSkyX = (part * 40 >> 12) - 40;
        bahamutZeroFirstSkyY = (part * -40 >> 12) - 552;
        bahamutZeroFirstSkyZ = (0 * size >> 12) + 0x1000;
        bahamutZeroSecondSkyX = (part * 40 >> 12) - 40;
        bahamutZeroSecondSkyY = (part * -40 >> 12) - 552;
        bahamutZeroSecondSkyZ = (0 * size >> 12) + 0x1000;
        weight = 0;
        size = 0x1000;
    } else {
        time -= 40;
        if (time < 15) {
            if (!time) {
                bahamutZeroSecondSkyX = 0;
                bahamutZeroFirstSkyX = bahamutZeroSecondSkyX;
                bahamutZeroSecondSkyY = -592;
                bahamutZeroFirstSkyY = bahamutZeroSecondSkyY;
                bahamutZeroSecondSkyZ = 0x1000;
                bahamutZeroFirstSkyZ = bahamutZeroSecondSkyZ;
            }
            part = (time << 12) / 15;
            size = (part * 0x600 >> 12) + 0x1000;
            weight = EaseBahamutZeroProgress(part, -752);
            bahamutZeroFirstSkyTurnX = (weight * 0x800 >> 12) + 0x400;
            weight = EaseBahamutZeroProgress(part, -752);
            bahamutZeroSecondSkyTurnX = (weight * 0x600 >> 12) + 0x400;
            weight = EaseBahamutZeroProgress(part, 0x3ff);
        } else {
            sky->state = 0xffff;
            return;
        }
    }
    bahamutZeroSkyScratch->z = size;
    bahamutZeroSkyScratch->y = size;
    bahamutZeroSkyScratch->x = size;
    PsxRotMatrixYXZ((EffectScratchVector *)&bahamutZeroFirstSkyTurnX, (PsxMatrix *)bahamutZeroFirstSkyMatrix);
    PsxScaleMatrix((PsxMatrix *)bahamutZeroFirstSkyMatrix, (ScaleWork *)bahamutZeroSkyScratch);
    PsxSetRotMatrix((PsxTurnMatrix *)bahamutZeroFirstSkyMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)bahamutZeroFirstSkyMatrix);
    UpdateGteMatrices();
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(23, bahamutZeroDrawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(24, bahamutZeroDrawings));
    battlePacketPointer = (PsxTexturedPacket *)DrawBahamutZeroFirstSky((BahamutZeroFirstSkyRequest *)&bahamutZeroFirstSkyMesh, battleOrderingTable + 0x406c, 0, (int)battlePacketPointer, bahamutZeroFirstSkyChanges, weight);
    bahamutZeroSkyScratch->z = size;
    bahamutZeroSkyScratch->y = size;
    bahamutZeroSkyScratch->x = size;
    PsxRotMatrixYXZ((EffectScratchVector *)&bahamutZeroSecondSkyTurnX, (PsxMatrix *)bahamutZeroSecondSkyMatrix);
    PsxScaleMatrix((PsxMatrix *)bahamutZeroSecondSkyMatrix, (ScaleWork *)bahamutZeroSkyScratch);
    PsxSetRotMatrix((PsxTurnMatrix *)bahamutZeroSecondSkyMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)bahamutZeroSecondSkyMatrix);
    UpdateGteMatrices();
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(25, bahamutZeroDrawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(26, bahamutZeroDrawings));
    battlePacketPointer = (PsxTexturedPacket *)DrawBahamutZeroSecondSky((BahamutZeroSecondSkyRequest *)&bahamutZeroSecondSkyMesh, battleOrderingTable + 0x406c, 0, (int)battlePacketPointer, bahamutZeroSecondSkyChanges, weight);
    if (!battlePaused) {
        sky->frame++;
    }
}

/* WHAT IT DOES: Draws the first layer of the sky, with its corners moved part of the way to
 *      another shape.
 * HOW: To each corner is added its change times the weight. The mesh holds four lists: textured
 *      triangles, textured quads, shaded triangles and shaded quads. Only the textured quads
 *      are drawn; of the others the packets are filled but not handed on. The last 22 quads get
 *      no texture places of their own and keep what the packet holds.
 * Entry: the request with the mesh, three values that are not used, the list of changes, their
 *        weight (0x1000 is all).
 * Exit: the buffer of the last packet. */
/* @implements 0x00487FC5 ff7 DrawBahamutZeroFirstSky */
BahamutZeroFirstSkyShadedPacket *DrawBahamutZeroFirstSky(BahamutZeroFirstSkyRequest *request, int depthTable, int depthShift, int packets, MemoryBlock *changes, int weight)
{
    int theDepth;
    PsxTexturedPacket *quadPacket;
    int ownNotUsed;
    PsxTexturedPacket *trianglePacketHere;
    int spareUsed[2];
    int i;
    int unusedWord;
    BahamutZeroFirstSkyFace *thisFace;
    int notUsed;
    BahamutZeroFirstSkyShadedPacket *shaded_quad_ref;
    PsxShortVector *change3Used;
    int thisFlag;
    int facing;
    BahamutZeroFirstSkyShadedPacket *shadedTriangle;
    PsxShortVector *thirdChange;
    int theShade;
    PsxShortVector *change1;
    PsxShortVector *fourth;
    PsxShortVector *firstChange;
    int faceCount;
    PsxShortVector *ownCorner2;
    int ownCorners;
    s16 thisPageBits;
    PsxShortVector *corner1;
    int spareVar;
    PsxShortVector *corner0Pointer;

    if (!(bahamutZeroFirstSkyCornersSet & 1)) {
        bahamutZeroFirstSkyCornersSet |= 1;
        bahamutZeroFirstSkyCorners = GetScratchpad(0);
    }
    ownCorners = (int)request->mesh + 4;
    thisFace = (BahamutZeroFirstSkyFace *)(ownCorners + *request->mesh);
    trianglePacketHere = (PsxTexturedPacket *)GetPrimitiveBuffer();
    faceCount = thisFace->corner0;
    *(int *)&thisFace += 2;
    thisPageBits = thisFace->corner0 & 0x19f | request->texturePage;
    *(int *)&thisFace += 2;
    corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->corner0);
    corner1 = (PsxShortVector *)(ownCorners + thisFace->corner1);
    ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->corner2);
    firstChange = (PsxShortVector *)((int)changes + thisFace->corner0);
    change1 = (PsxShortVector *)((int)changes + thisFace->corner1);
    thirdChange = (PsxShortVector *)((int)changes + thisFace->corner2);
    for (i = 0; i < faceCount; i++) {
        bahamutZeroFirstSkyCorners->corner0X = corner0Pointer->x + (firstChange->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner0Y = corner0Pointer->y + (firstChange->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner0Z = corner0Pointer->z + (firstChange->z * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1X = corner1->x + (change1->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1Y = corner1->y + (change1->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1Z = corner1->z + (change1->z * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2X = ownCorner2->x + (thirdChange->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2Y = ownCorner2->y + (thirdChange->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2Z = ownCorner2->z + (thirdChange->z * weight >> 12);
        GteLoadVertices(bahamutZeroFirstSkyCorners, (TracedPoint *)((int)bahamutZeroFirstSkyCorners + 8), (TracedPoint *)((int)bahamutZeroFirstSkyCorners + 16));
        GteTransformTriangle();
        corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->uv3OrAhead);
        corner1 = (PsxShortVector *)(ownCorners + thisFace->shadeOrAhead);
        ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->aheadA);
        firstChange = (PsxShortVector *)((int)changes + thisFace->uv3OrAhead);
        change1 = (PsxShortVector *)((int)changes + thisFace->shadeOrAhead);
        thirdChange = (PsxShortVector *)((int)changes + thisFace->aheadA);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing > 0) {
                trianglePacketHere->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                trianglePacketHere->uv0 = thisFace->uv0OrColour0;
                trianglePacketHere->uv1 = thisFace->uv1OrColour1;
                trianglePacketHere->uv2 = *(s16 *)((char *)thisFace + 14);
                trianglePacketHere->texturePage = thisPageBits;
                if (request->flags & 0x80) {
                    theShade = thisFace->corner3OrShade & 0xff;
                    theShade = theShade << 16 | 0x24000000 | theShade * 256 | theShade;
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)&theShade, request->fade, (ColourBytes *)((int)trianglePacketHere + 4));
                        *(u8 *)((char *)trianglePacketHere + 7) = 36;
                    } else {
                        trianglePacketHere->colour = theShade;
                    }
                } else {
                    trianglePacketHere->colour = theShade << 16 | 0x24000000 | theShade * 256 | theShade;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)trianglePacketHere + 7) |= 2;
                }
            }
        }
        *(int *)&thisFace += 16;
    }
    faceCount = thisFace->corner0;
    *(int *)&thisFace += 4;
    quadPacket = trianglePacketHere;
    corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->corner0);
    corner1 = (PsxShortVector *)(ownCorners + thisFace->corner1);
    ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->corner2);
    firstChange = (PsxShortVector *)((int)changes + thisFace->corner0);
    change1 = (PsxShortVector *)((int)changes + thisFace->corner1);
    thirdChange = (PsxShortVector *)((int)changes + thisFace->corner2);
    for (i = 0; i < faceCount; i++) {
        bahamutZeroFirstSkyCorners->corner0X = corner0Pointer->x + (firstChange->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner0Y = corner0Pointer->y + (firstChange->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner0Z = corner0Pointer->z + (firstChange->z * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1X = corner1->x + (change1->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1Y = corner1->y + (change1->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1Z = corner1->z + (change1->z * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2X = ownCorner2->x + (thirdChange->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2Y = ownCorner2->y + (thirdChange->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2Z = ownCorner2->z + (thirdChange->z * weight >> 12);
        GteLoadVertices(bahamutZeroFirstSkyCorners, (TracedPoint *)((int)bahamutZeroFirstSkyCorners + 8), (TracedPoint *)((int)bahamutZeroFirstSkyCorners + 16));
        GteTransformTriangle();
        corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->aheadA);
        corner1 = (PsxShortVector *)(ownCorners + thisFace->aheadB);
        ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->aheadC);
        firstChange = (PsxShortVector *)((int)changes + thisFace->aheadA);
        change1 = (PsxShortVector *)((int)changes + thisFace->aheadB);
        thirdChange = (PsxShortVector *)((int)changes + thisFace->aheadC);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                fourth = (PsxShortVector *)(ownCorners + thisFace->corner3OrShade);
                change3Used = (PsxShortVector *)((int)changes + thisFace->corner3OrShade);
                bahamutZeroFirstSkyCorners->corner3X = fourth->x + (change3Used->x * weight >> 12);
                bahamutZeroFirstSkyCorners->corner3Y = fourth->y + (change3Used->y * weight >> 12);
                bahamutZeroFirstSkyCorners->corner3Z = fourth->z + (change3Used->z * weight >> 12);
                GteLoadVertex3((ScratchCorners *)((int)bahamutZeroFirstSkyCorners + 24));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                quadPacket->tag = 0x9000000;
                if (i < faceCount - 22) {
                    quadPacket->uv0 = thisFace->uv0OrColour0;
                    quadPacket->uv1 = thisFace->uv1OrColour1;
                    quadPacket->uv2 = *(s16 *)((char *)thisFace + 14);
                    quadPacket->uv3 = thisFace->uv3OrAhead;
                }
                quadPacket->texturePage = thisPageBits;
                if (request->flags & 0x80) {
                    theShade = thisFace->shadeOrAhead & 0xff;
                    theShade = theShade << 16 | 0x2c000000 | theShade * 256 | theShade;
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)&theShade, request->fade, (ColourBytes *)((int)quadPacket + 4));
                        *(u8 *)((char *)quadPacket + 7) = 44;
                    } else {
                        quadPacket->colour = theShade;
                    }
                } else {
                    theShade = request->fade & 0xff;
                    quadPacket->colour = theShade << 16 | 0x2c000000 | theShade * 256 | theShade;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)quadPacket + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)quadPacket);
            }
        }
        *(int *)&thisFace += 20;
    }
    faceCount = thisFace->corner0;
    *(int *)&thisFace += 4;
    shadedTriangle = (BahamutZeroFirstSkyShadedPacket *)quadPacket;
    corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->corner0);
    corner1 = (PsxShortVector *)(ownCorners + thisFace->corner1);
    ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->corner2);
    firstChange = (PsxShortVector *)((int)changes + thisFace->corner0);
    change1 = (PsxShortVector *)((int)changes + thisFace->corner1);
    thirdChange = (PsxShortVector *)((int)changes + thisFace->corner2);
    for (i = 0; i < faceCount; i++) {
        bahamutZeroFirstSkyCorners->corner0X = corner0Pointer->x + (firstChange->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner0Y = corner0Pointer->y + (firstChange->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner0Z = corner0Pointer->z + (firstChange->z * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1X = corner1->x + (change1->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1Y = corner1->y + (change1->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1Z = corner1->z + (change1->z * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2X = ownCorner2->x + (thirdChange->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2Y = ownCorner2->y + (thirdChange->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2Z = ownCorner2->z + (thirdChange->z * weight >> 12);
        GteLoadVertices(bahamutZeroFirstSkyCorners, (TracedPoint *)((int)bahamutZeroFirstSkyCorners + 8), (TracedPoint *)((int)bahamutZeroFirstSkyCorners + 16));
        GteTransformTriangle();
        corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->aheadA);
        corner1 = (PsxShortVector *)(ownCorners + thisFace->aheadB);
        ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->aheadC);
        firstChange = (PsxShortVector *)((int)changes + thisFace->aheadA);
        change1 = (PsxShortVector *)((int)changes + thisFace->aheadB);
        thirdChange = (PsxShortVector *)((int)changes + thisFace->aheadC);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing > 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                shadedTriangle->colour0 = thisFace->uv0OrColour0;
                shadedTriangle->colour1 = thisFace->uv1OrColour1;
                shadedTriangle->colour2 = *(int *)((char *)thisFace + 16);
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
            }
        }
        *(int *)&thisFace += 20;
    }
    faceCount = thisFace->corner0;
    *(int *)&thisFace += 4;
    shaded_quad_ref = shadedTriangle;
    corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->corner0);
    corner1 = (PsxShortVector *)(ownCorners + thisFace->corner1);
    ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->corner2);
    firstChange = (PsxShortVector *)((int)changes + thisFace->corner0);
    change1 = (PsxShortVector *)((int)changes + thisFace->corner1);
    thirdChange = (PsxShortVector *)((int)changes + thisFace->corner2);
    for (i = 0; i < faceCount; i++) {
        bahamutZeroFirstSkyCorners->corner0X = corner0Pointer->x + (firstChange->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner0Y = corner0Pointer->y + (firstChange->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner0Z = corner0Pointer->z + (firstChange->z * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1X = corner1->x + (change1->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1Y = corner1->y + (change1->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner1Z = corner1->z + (change1->z * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2X = ownCorner2->x + (thirdChange->x * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2Y = ownCorner2->y + (thirdChange->y * weight >> 12);
        bahamutZeroFirstSkyCorners->corner2Z = ownCorner2->z + (thirdChange->z * weight >> 12);
        GteLoadVertices(bahamutZeroFirstSkyCorners, (TracedPoint *)((int)bahamutZeroFirstSkyCorners + 8), (TracedPoint *)((int)bahamutZeroFirstSkyCorners + 16));
        GteTransformTriangle();
        corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->aheadC);
        corner1 = (PsxShortVector *)(ownCorners + thisFace->aheadD);
        ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->aheadE);
        firstChange = (PsxShortVector *)((int)changes + thisFace->aheadC);
        change1 = (PsxShortVector *)((int)changes + thisFace->aheadD);
        thirdChange = (PsxShortVector *)((int)changes + thisFace->aheadE);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing >= 0) {
                fourth = (PsxShortVector *)(ownCorners + thisFace->corner3OrShade);
                change3Used = (PsxShortVector *)((int)changes + thisFace->corner3OrShade);
                bahamutZeroFirstSkyCorners->corner3X = fourth->x + (change3Used->x * weight >> 12);
                bahamutZeroFirstSkyCorners->corner3Y = fourth->y + (change3Used->y * weight >> 12);
                bahamutZeroFirstSkyCorners->corner3Z = fourth->z + (change3Used->z * weight >> 12);
                GteLoadVertex3((ScratchCorners *)((int)bahamutZeroFirstSkyCorners + 24));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                shaded_quad_ref->tag = 0x8000000;
                shaded_quad_ref->colour0 = thisFace->uv0OrColour0;
                shaded_quad_ref->colour1 = thisFace->uv1OrColour1;
                shaded_quad_ref->colour2 = *(int *)((char *)thisFace + 16);
                shaded_quad_ref->colour3 = *(int *)((char *)thisFace + 20);
                if (request->flags & 8) {
                    *(u8 *)((char *)shaded_quad_ref + 7) |= 2;
                }
            }
        }
        *(int *)&thisFace += 24;
    }
    return shaded_quad_ref;
}

/* WHAT IT DOES: Draws the second layer of the sky, with its corners moved part of the way to
 *      another shape.
 * HOW: The same as DrawBahamutZeroFirstSky, but every textured quad gets its own texture
 *      places.
 * Entry: the request with the mesh, three values that are not used, the list of changes, their
 *        weight (0x1000 is all).
 * Exit: the buffer of the last packet. */
/* @implements 0x00488E12 ff7 DrawBahamutZeroSecondSky */
BahamutZeroSecondSkyShadedPacket *DrawBahamutZeroSecondSky(BahamutZeroSecondSkyRequest *request, int depthTable, int depthShift, int packets, MemoryBlock *changes, int weight)
{
    int theDepth;
    PsxTexturedPacket *quadPacket;
    int ownNotUsed;
    PsxTexturedPacket *trianglePacketHere;
    int spareUsed[2];
    int i;
    int unusedWord;
    BahamutZeroSecondSkyFace *thisFace;
    int notUsed;
    BahamutZeroSecondSkyShadedPacket *shaded_quad_ref;
    PsxShortVector *change3Used;
    int thisFlag;
    int facing;
    BahamutZeroSecondSkyShadedPacket *shadedTriangle;
    PsxShortVector *thirdChange;
    int theShade;
    PsxShortVector *change1;
    PsxShortVector *fourth;
    PsxShortVector *firstChange;
    int faceCount;
    PsxShortVector *ownCorner2;
    int ownCorners;
    s16 thisPageBits;
    PsxShortVector *corner1;
    int spareVar;
    PsxShortVector *corner0Pointer;

    if (!(bahamutZeroSecondSkyCornersSet & 1)) {
        bahamutZeroSecondSkyCornersSet |= 1;
        bahamutZeroSecondSkyCorners = GetScratchpad(0);
    }
    ownCorners = (int)request->mesh + 4;
    thisFace = (BahamutZeroSecondSkyFace *)(ownCorners + *request->mesh);
    trianglePacketHere = (PsxTexturedPacket *)GetPrimitiveBuffer();
    faceCount = thisFace->corner0;
    *(int *)&thisFace += 2;
    thisPageBits = thisFace->corner0 & 0x19f | request->texturePage;
    *(int *)&thisFace += 2;
    corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->corner0);
    corner1 = (PsxShortVector *)(ownCorners + thisFace->corner1);
    ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->corner2);
    firstChange = (PsxShortVector *)((int)changes + thisFace->corner0);
    change1 = (PsxShortVector *)((int)changes + thisFace->corner1);
    thirdChange = (PsxShortVector *)((int)changes + thisFace->corner2);
    for (i = 0; i < faceCount; i++) {
        bahamutZeroSecondSkyCorners->corner0X = corner0Pointer->x + (firstChange->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner0Y = corner0Pointer->y + (firstChange->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner0Z = corner0Pointer->z + (firstChange->z * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1X = corner1->x + (change1->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1Y = corner1->y + (change1->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1Z = corner1->z + (change1->z * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2X = ownCorner2->x + (thirdChange->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2Y = ownCorner2->y + (thirdChange->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2Z = ownCorner2->z + (thirdChange->z * weight >> 12);
        GteLoadVertices(bahamutZeroSecondSkyCorners, (TracedPoint *)((int)bahamutZeroSecondSkyCorners + 8), (TracedPoint *)((int)bahamutZeroSecondSkyCorners + 16));
        GteTransformTriangle();
        corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->uv3OrAhead);
        corner1 = (PsxShortVector *)(ownCorners + thisFace->shadeOrAhead);
        ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->aheadA);
        firstChange = (PsxShortVector *)((int)changes + thisFace->uv3OrAhead);
        change1 = (PsxShortVector *)((int)changes + thisFace->shadeOrAhead);
        thirdChange = (PsxShortVector *)((int)changes + thisFace->aheadA);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing > 0) {
                trianglePacketHere->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                trianglePacketHere->uv0 = thisFace->uv0OrColour0;
                trianglePacketHere->uv1 = thisFace->uv1OrColour1;
                trianglePacketHere->uv2 = *(s16 *)((char *)thisFace + 14);
                trianglePacketHere->texturePage = thisPageBits;
                if (request->flags & 0x80) {
                    theShade = thisFace->corner3OrShade & 0xff;
                    theShade = theShade << 16 | 0x24000000 | theShade * 256 | theShade;
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)&theShade, request->fade, (ColourBytes *)((int)trianglePacketHere + 4));
                        *(u8 *)((char *)trianglePacketHere + 7) = 36;
                    } else {
                        trianglePacketHere->colour = theShade;
                    }
                } else {
                    trianglePacketHere->colour = theShade << 16 | 0x24000000 | theShade * 256 | theShade;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)trianglePacketHere + 7) |= 2;
                }
            }
        }
        *(int *)&thisFace += 16;
    }
    faceCount = thisFace->corner0;
    *(int *)&thisFace += 4;
    quadPacket = trianglePacketHere;
    corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->corner0);
    corner1 = (PsxShortVector *)(ownCorners + thisFace->corner1);
    ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->corner2);
    firstChange = (PsxShortVector *)((int)changes + thisFace->corner0);
    change1 = (PsxShortVector *)((int)changes + thisFace->corner1);
    thirdChange = (PsxShortVector *)((int)changes + thisFace->corner2);
    for (i = 0; i < faceCount; i++) {
        bahamutZeroSecondSkyCorners->corner0X = corner0Pointer->x + (firstChange->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner0Y = corner0Pointer->y + (firstChange->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner0Z = corner0Pointer->z + (firstChange->z * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1X = corner1->x + (change1->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1Y = corner1->y + (change1->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1Z = corner1->z + (change1->z * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2X = ownCorner2->x + (thirdChange->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2Y = ownCorner2->y + (thirdChange->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2Z = ownCorner2->z + (thirdChange->z * weight >> 12);
        GteLoadVertices(bahamutZeroSecondSkyCorners, (TracedPoint *)((int)bahamutZeroSecondSkyCorners + 8), (TracedPoint *)((int)bahamutZeroSecondSkyCorners + 16));
        GteTransformTriangle();
        corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->aheadA);
        corner1 = (PsxShortVector *)(ownCorners + thisFace->aheadB);
        ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->aheadC);
        firstChange = (PsxShortVector *)((int)changes + thisFace->aheadA);
        change1 = (PsxShortVector *)((int)changes + thisFace->aheadB);
        thirdChange = (PsxShortVector *)((int)changes + thisFace->aheadC);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                fourth = (PsxShortVector *)(ownCorners + thisFace->corner3OrShade);
                change3Used = (PsxShortVector *)((int)changes + thisFace->corner3OrShade);
                bahamutZeroSecondSkyCorners->corner3X = fourth->x + (change3Used->x * weight >> 12);
                bahamutZeroSecondSkyCorners->corner3Y = fourth->y + (change3Used->y * weight >> 12);
                bahamutZeroSecondSkyCorners->corner3Z = fourth->z + (change3Used->z * weight >> 12);
                GteLoadVertex3((ScratchCorners *)((int)bahamutZeroSecondSkyCorners + 24));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                quadPacket->tag = 0x9000000;
                quadPacket->uv0 = thisFace->uv0OrColour0;
                quadPacket->uv1 = thisFace->uv1OrColour1;
                quadPacket->uv2 = *(s16 *)((char *)thisFace + 14);
                quadPacket->uv3 = thisFace->uv3OrAhead;
                quadPacket->texturePage = thisPageBits;
                if (request->flags & 0x80) {
                    theShade = thisFace->shadeOrAhead & 0xff;
                    theShade = theShade << 16 | 0x2c000000 | theShade * 256 | theShade;
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)&theShade, request->fade, (ColourBytes *)((int)quadPacket + 4));
                        *(u8 *)((char *)quadPacket + 7) = 44;
                    } else {
                        quadPacket->colour = theShade;
                    }
                } else {
                    theShade = request->fade & 0xff;
                    quadPacket->colour = theShade << 16 | 0x2c000000 | theShade * 256 | theShade;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)quadPacket + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)quadPacket);
            }
        }
        *(int *)&thisFace += 20;
    }
    faceCount = thisFace->corner0;
    *(int *)&thisFace += 4;
    shadedTriangle = (BahamutZeroSecondSkyShadedPacket *)quadPacket;
    corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->corner0);
    corner1 = (PsxShortVector *)(ownCorners + thisFace->corner1);
    ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->corner2);
    firstChange = (PsxShortVector *)((int)changes + thisFace->corner0);
    change1 = (PsxShortVector *)((int)changes + thisFace->corner1);
    thirdChange = (PsxShortVector *)((int)changes + thisFace->corner2);
    for (i = 0; i < faceCount; i++) {
        bahamutZeroSecondSkyCorners->corner0X = corner0Pointer->x + (firstChange->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner0Y = corner0Pointer->y + (firstChange->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner0Z = corner0Pointer->z + (firstChange->z * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1X = corner1->x + (change1->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1Y = corner1->y + (change1->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1Z = corner1->z + (change1->z * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2X = ownCorner2->x + (thirdChange->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2Y = ownCorner2->y + (thirdChange->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2Z = ownCorner2->z + (thirdChange->z * weight >> 12);
        GteLoadVertices(bahamutZeroSecondSkyCorners, (TracedPoint *)((int)bahamutZeroSecondSkyCorners + 8), (TracedPoint *)((int)bahamutZeroSecondSkyCorners + 16));
        GteTransformTriangle();
        corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->aheadA);
        corner1 = (PsxShortVector *)(ownCorners + thisFace->aheadB);
        ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->aheadC);
        firstChange = (PsxShortVector *)((int)changes + thisFace->aheadA);
        change1 = (PsxShortVector *)((int)changes + thisFace->aheadB);
        thirdChange = (PsxShortVector *)((int)changes + thisFace->aheadC);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing > 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                shadedTriangle->colour0 = thisFace->uv0OrColour0;
                shadedTriangle->colour1 = thisFace->uv1OrColour1;
                shadedTriangle->colour2 = *(int *)((char *)thisFace + 16);
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
            }
        }
        *(int *)&thisFace += 20;
    }
    faceCount = thisFace->corner0;
    *(int *)&thisFace += 4;
    shaded_quad_ref = shadedTriangle;
    corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->corner0);
    corner1 = (PsxShortVector *)(ownCorners + thisFace->corner1);
    ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->corner2);
    firstChange = (PsxShortVector *)((int)changes + thisFace->corner0);
    change1 = (PsxShortVector *)((int)changes + thisFace->corner1);
    thirdChange = (PsxShortVector *)((int)changes + thisFace->corner2);
    for (i = 0; i < faceCount; i++) {
        bahamutZeroSecondSkyCorners->corner0X = corner0Pointer->x + (firstChange->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner0Y = corner0Pointer->y + (firstChange->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner0Z = corner0Pointer->z + (firstChange->z * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1X = corner1->x + (change1->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1Y = corner1->y + (change1->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner1Z = corner1->z + (change1->z * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2X = ownCorner2->x + (thirdChange->x * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2Y = ownCorner2->y + (thirdChange->y * weight >> 12);
        bahamutZeroSecondSkyCorners->corner2Z = ownCorner2->z + (thirdChange->z * weight >> 12);
        GteLoadVertices(bahamutZeroSecondSkyCorners, (TracedPoint *)((int)bahamutZeroSecondSkyCorners + 8), (TracedPoint *)((int)bahamutZeroSecondSkyCorners + 16));
        GteTransformTriangle();
        corner0Pointer = (PsxShortVector *)(ownCorners + thisFace->aheadC);
        corner1 = (PsxShortVector *)(ownCorners + thisFace->aheadD);
        ownCorner2 = (PsxShortVector *)(ownCorners + thisFace->aheadE);
        firstChange = (PsxShortVector *)((int)changes + thisFace->aheadC);
        change1 = (PsxShortVector *)((int)changes + thisFace->aheadD);
        thirdChange = (PsxShortVector *)((int)changes + thisFace->aheadE);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing >= 0) {
                fourth = (PsxShortVector *)(ownCorners + thisFace->corner3OrShade);
                change3Used = (PsxShortVector *)((int)changes + thisFace->corner3OrShade);
                bahamutZeroSecondSkyCorners->corner3X = fourth->x + (change3Used->x * weight >> 12);
                bahamutZeroSecondSkyCorners->corner3Y = fourth->y + (change3Used->y * weight >> 12);
                bahamutZeroSecondSkyCorners->corner3Z = fourth->z + (change3Used->z * weight >> 12);
                GteLoadVertex3((ScratchCorners *)((int)bahamutZeroSecondSkyCorners + 24));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                shaded_quad_ref->tag = 0x8000000;
                shaded_quad_ref->colour0 = thisFace->uv0OrColour0;
                shaded_quad_ref->colour1 = thisFace->uv1OrColour1;
                shaded_quad_ref->colour2 = *(int *)((char *)thisFace + 16);
                shaded_quad_ref->colour3 = *(int *)((char *)thisFace + 20);
                if (request->flags & 8) {
                    *(u8 *)((char *)shaded_quad_ref + 7) |= 2;
                }
            }
        }
        *(int *)&thisFace += 24;
    }
    return shaded_quad_ref;
}

/* WHAT IT DOES: Task that draws a glint in the sky, model 18 of the effect.
 * HOW: After 10 frames of waiting it opens in 5 and closes in 5, and is turned with the frame
 *      number. Each empty if (0) is a test the compiler left out: no code of it is left, only a
 *      gap in the order the registers are used.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the glint is drawn. */
/* @implements 0x00489C60 ff7 DrawBahamutZeroSkyGlintTask */
void DrawBahamutZeroSkyGlintTask(void)
{
    int progress;
    EffectTask *theGlint;
    int time;

    theGlint = &effectTasks[currentEffectTask];
    if (!(bahamutZeroSkyGlintScratchSet & 1)) {
        bahamutZeroSkyGlintScratchSet |= 1;
        bahamutZeroSkyGlintScratch = (EffectScratchVector *)GetScratchpad(0);
    }
    bahamutZeroSkyGlintModel = GetDrawingOfSet(18, bahamutZeroDrawings);
    if (0) {
        /* left out by the compiler */
    }
    if (0) {
        /* left out by the compiler */
    }
    time = theGlint->frame;
    if (time < 10) {
        if (!battlePaused) {
            theGlint->frame++;
        }
    } else {
        time -= 10;
        if (time < 5) {
            progress = (time << 12) / 5;
            bahamutZeroSkyGlintScratch->scaleZ = progress * 0x400 >> 12;
            bahamutZeroSkyGlintScratch->scaleY = bahamutZeroSkyGlintScratch->scaleZ;
            bahamutZeroSkyGlintScratch->scaleX = bahamutZeroSkyGlintScratch->scaleY;
        } else {
            time -= 5;
            if (time < 5) {
                progress = (time << 12) / 5;
                bahamutZeroSkyGlintScratch->scaleZ = (0x1000 - progress) * 0x400 >> 12;
                bahamutZeroSkyGlintScratch->scaleY = bahamutZeroSkyGlintScratch->scaleZ;
                bahamutZeroSkyGlintScratch->scaleX = bahamutZeroSkyGlintScratch->scaleY;
            } else {
                theGlint->state = 0xffff;
                return;
            }
        }
        progress = (theGlint->frame << 12) / 10;
        bahamutZeroSkyGlintScratch->x = 0;
        bahamutZeroSkyGlintScratch->z = progress * 0x600 >> 12;
        bahamutZeroSkyGlintScratch->y = 0;
        PsxRotMatrixYXZ(bahamutZeroSkyGlintScratch, (PsxMatrix *)((int)bahamutZeroSkyGlintScratch + 24));
        bahamutZeroSkyGlintScratch->farMatrixX = 0;
        bahamutZeroSkyGlintScratch->farMatrixY = -592;
        bahamutZeroSkyGlintScratch->farMatrixZ = 0x1000;
        PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroSkyGlintScratch + 24), (ScaleWork *)((int)bahamutZeroSkyGlintScratch + 8));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroSkyGlintScratch + 24));
        PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroSkyGlintScratch + 24));
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroSkyGlintModel, battleOrderingTable + 0x4068, 0, battlePacketPointer);
        if (!battlePaused) {
            theGlint->frame++;
        }
    }
}

/* WHAT IT DOES: Task that draws the glow in the sky that grows as the breath comes near.
 * HOW: Grows for 45 frames, slowly first, from almost nothing to a quarter of its size.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the glow is drawn. */
/* @implements 0x00489EB5 ff7 DrawBahamutZeroSkyGlowTask */
void DrawBahamutZeroSkyGlowTask(void)
{
    int progress;
    EffectTask *thisGlow;
    int time;

    thisGlow = &effectTasks[currentEffectTask];
    if (!(bahamutZeroSkyGlowScratchSet & 1)) {
        bahamutZeroSkyGlowScratchSet |= 1;
        bahamutZeroSkyGlowScratch = (EffectScratchWork *)GetScratchpad(0);
    }
    bahamutZeroSkyGlowModel = GetDrawingOfSet(16, bahamutZeroDrawings);
    time = thisGlow->frame;
    if (time < 45) {
        progress = (time << 12) / 45;
        progress = EaseBahamutZeroProgress(progress, -752);
        bahamutZeroSkyGlowScaleZ = (progress * 992 >> 12) + 16;
        bahamutZeroSkyGlowScaleY = bahamutZeroSkyGlowScaleZ;
        bahamutZeroSkyGlowScaleX = bahamutZeroSkyGlowScaleY;
    } else {
        thisGlow->state = 0xffff;
        return;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&bahamutZeroSkyGlowScaleX);
    PsxSetTransMatrix((PsxMatrixNode *)&bahamutZeroSkyGlowScaleX);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroSkyGlowModel, battleOrderingTable + 0x4068, 0, battlePacketPointer);
    if (!battlePaused) {
        thisGlow->frame++;
    }
}

/* WHAT IT DOES: Task that draws the blast on the ground: 32 rings of 16 quads that are thrown
 *      up and widen.
 * HOW: The mesh is built in frame 0 and gets one great push up. The rings widen to three times
 *      their size over 89 frames. Each quad takes the colours of its ring and is drawn when it
 *      can be projected. The task ends at frame 89.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the blast is drawn. */
/* @implements 0x00489FE4 ff7 DrawBahamutZeroBlastTask */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawBahamutZeroBlastTask(void)
{
    int ownUnused;
    int packetSet;
    int notUsed;
    int side;
    BahamutZeroBlastQuad *quadData;
    int curRing;
    int ownProgress;
    int unused;
    EffectTask *blast;
    int unusedKept[2];

    blast = &effectTasks[currentEffectTask];
    packetSet = 0;
    if (!(bahamutZeroBlastScratchSet & 1)) {
        bahamutZeroBlastScratchSet |= 1;
        bahamutZeroBlastScratch = (BahamutZeroBlastScratch *)GetScratchpad(0);
    }
    if (!battlePaused) {
        if (!blast->frame) {
            BuildBahamutZeroBlast();
        }
        if (!blast->frame) {
            PushBahamutZeroBlast(0x27100);
        }
        MoveBahamutZeroBlast();
    }
    memcpy(bahamutZeroBlastScratch, (const void *)bahamutZeroToCamera, 30);
    ownProgress = (blast->frame << 12) / 89;
    bahamutZeroBlastScratch->scaleZ = (ownProgress << 13 >> 12) + 0x1000;
    bahamutZeroBlastScratch->scaleY = bahamutZeroBlastScratch->scaleZ;
    bahamutZeroBlastScratch->scaleX = bahamutZeroBlastScratch->scaleY;
    PsxScaleMatrix((PsxMatrix *)bahamutZeroBlastScratch, (ScaleWork *)((int)bahamutZeroBlastScratch + 30));
    PsxSetRotMatrix((PsxTurnMatrix *)bahamutZeroBlastScratch);
    PsxSetTransMatrix((PsxMatrixNode *)bahamutZeroToCamera);
    UpdateGteMatrices();
    SetPrimitiveSprite(15, 1, (int)GetSpriteOfSet(33, bahamutZeroDrawings));
    for (curRing = 0; curRing < 32; curRing++) {
        for (side = 0; side < 16; side++) {
            quadData = (BahamutZeroBlastQuad *)((int)bahamutZeroBlast + 0x1080 + curRing * 0x440 + side * 68);
            bahamutZeroBlastScratch->depth = (int)PsxRotAverage4((QuadCorners *)quadData->point0, (SmokeEffectTask *)quadData->point1, (TrailEdge *)quadData->point2, (SmokeEffectTask *)quadData->point3, (int)bahamutZeroBlastScratch + 52, (int *)((int)bahamutZeroBlastScratch + 56));
            if (!(bahamutZeroBlastScratch->projectionFlags & 0x60000)) {
                *(int *)((char *)quadData + packetSet * 52 + 32) = *(int *)((char *)bahamutZeroBlast + curRing * 4 + 0x9988);
                *(int *)((char *)quadData + packetSet * 52 + 20) = *(int *)((char *)quadData + packetSet * 52 + 32);
                *(int *)((char *)quadData + packetSet * 52 + 56) = *(int *)((char *)bahamutZeroBlast + curRing * 4 + 0x998c);
                *(int *)((char *)quadData + packetSet * 52 + 44) = *(int *)((char *)quadData + packetSet * 52 + 56);
                *(int *)((char *)quadData + packetSet * 52 + 16) = *(int *)((char *)quadData + packetSet * 52 + 16) & 0xffffff | 0xc000000;
                *(u8 *)((char *)quadData + packetSet * 52 + 23) = 60;
                *(u8 *)((char *)quadData + packetSet * 52 + 23) |= 2;
                DrawPsxPrimitive((PsxPacket *)((int)quadData + packetSet * 52 + 16));
            }
        }
    }
    if (!battlePaused) {
        blast->frame++;
        if (blast->frame >= 89) {
            blast->state = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Builds the mesh of the blast: 32 rings of 16 quads and 33 circles of 16 points.
 * HOW: Each quad keeps pointers to its four points. The texture runs up to 255 over half the
 *      circle and back again over the other half. The circles lie flat, 256 apart. Heights and
 *      speeds of all circles start at 0.
 * Entry: nothing.
 * Exit: the new mesh is noted. */
/* @implements 0x0048A2E8 ff7 BuildBahamutZeroBlast */
void BuildBahamutZeroBlast(void)
{
    u16 textureRight;
    int notUsed;
    u16 textureLeft;
    int set;
    int angle;
    int sideUsed;
    NewBahamutZeroBlastQuad *quadCorners;
    int ring;
    int thisOuterStep;
    int innerStepHere;

    bahamutZeroBlast = AllocateClearedMemory(1, 0x9a0c, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0x813);
    for (ring = 0; ring < 32; ring++) {
        innerStepHere = ring * 4;
        thisOuterStep = innerStepHere + 4 < 128 ? innerStepHere + 4 : 127;
        for (sideUsed = 0; sideUsed < 16; sideUsed++) {
            quadCorners = (NewBahamutZeroBlastQuad *)((int)bahamutZeroBlast + 0x1080 + ring * 0x440 + sideUsed * 68);
            quadCorners->point0 = (int)bahamutZeroBlast + ring * 128 + sideUsed * 8;
            quadCorners->point1 = (int)bahamutZeroBlast + ring * 128 + (sideUsed + 1) % 16 * 8;
            quadCorners->point2 = (int)bahamutZeroBlast + (ring + 1) * 128 + sideUsed * 8;
            quadCorners->point3 = (int)bahamutZeroBlast + (ring + 1) * 128 + (sideUsed + 1) % 16 * 8;
            if (sideUsed < 8) {
                textureLeft = sideUsed;
                textureRight = sideUsed + 1;
            } else {
                textureLeft = 16 - sideUsed;
                textureRight = textureLeft - 1;
            }
            textureLeft = textureLeft * 255 / 8;
            textureRight = textureRight * 255 / 8;
            set = 0;
            *(int *)((char *)quadCorners + set * 52 + 16) = 0xc000000;
            *(int *)((char *)quadCorners + set * 52 + 20) = 0x3c808080;
            *(int *)((char *)quadCorners + set * 52 + 32) = 0x3c808080;
            *(int *)((char *)quadCorners + set * 52 + 44) = 0x3c808080;
            *(int *)((char *)quadCorners + set * 52 + 56) = 0x3c808080;
            *(u8 *)((char *)quadCorners + set * 52 + 28) = textureLeft;
            *(u8 *)((char *)quadCorners + set * 52 + 29) = innerStepHere * 2;
            *(u8 *)((char *)quadCorners + set * 52 + 40) = textureRight;
            *(u8 *)((char *)quadCorners + set * 52 + 41) = innerStepHere * 2;
            *(u8 *)((char *)quadCorners + set * 52 + 52) = textureLeft;
            *(u8 *)((char *)quadCorners + set * 52 + 53) = thisOuterStep * 2;
            *(u8 *)((char *)quadCorners + set * 52 + 64) = textureRight;
            *(u8 *)((char *)quadCorners + set * 52 + 65) = thisOuterStep * 2;
            *(s16 *)((char *)quadCorners + set * 52 + 42) = 174;
            *(s16 *)((char *)quadCorners + set * 52 + 30) = 0x3fb0;
        }
    }
    for (ring = 0; ring < 33; ring++) {
        innerStepHere = ring < 32 ? ring * 4 * 64 : 0x1fc0;
        for (sideUsed = 0; sideUsed < 16; sideUsed++) {
            angle = (sideUsed << 12) / 16;
            *(s16 *)((char *)bahamutZeroBlast + ring * 128 + sideUsed * 8) = innerStepHere * PsxSin(angle) >> 12;
            *(s16 *)((char *)bahamutZeroBlast + ring * 128 + sideUsed * 8 + 2) = 0;
            *(s16 *)((char *)bahamutZeroBlast + ring * 128 + sideUsed * 8 + 4) = -innerStepHere * PsxCos(angle) >> 12;
        }
        *(int *)((char *)bahamutZeroBlast + ring * 4 + 0x9880) = 0;
        *(int *)((char *)bahamutZeroBlast + ring * 4 + 0x9904) = 0;
    }
}

/* WHAT IT DOES: Moves the circles of the blast by one frame.
 * HOW: Each circle has a height and a speed. It is pulled back down by an even pull and one
 *      that is strongest in the middle, and never goes under the ground. A circle less than 500
 *      above the ground is the darker the lower it is.
 * Entry: nothing.
 * Exit: nothing; heights, speeds and colours are set. */
/* @implements 0x0048A6AA ff7 MoveBahamutZeroBlast */
void MoveBahamutZeroBlast(void)
{
    int side;
    int circle;
    int thePull;
    int fade;

    for (circle = 0; circle < 33; circle++) {
        *(int *)((char *)bahamutZeroBlast + circle * 4 + 0x9880) += *(int *)((char *)bahamutZeroBlast + circle * 4 + 0x9904);
        if (*(int *)((char *)bahamutZeroBlast + circle * 4 + 0x9880) > 0) {
            *(int *)((char *)bahamutZeroBlast + circle * 4 + 0x9880) = 0;
        }
        for (side = 0; side < 16; side++) {
            *(s16 *)((char *)bahamutZeroBlast + circle * 128 + side * 8 + 2) = *(int *)((char *)bahamutZeroBlast + circle * 4 + 0x9880) >> 10;
        }
        *(int *)((char *)bahamutZeroBlast + circle * 4 + 0x9904) += 0x5dc;
        thePull = PsxSin(circle * 0x400 / 32 + 0x400);
        thePull = EaseBahamutZeroProgress(thePull, -960);
        *(int *)((char *)bahamutZeroBlast + circle * 4 + 0x9904) += thePull * 0x1388 >> 12;
        if (-*(s16 *)((char *)bahamutZeroBlast + circle * 128 + 2) < 500) {
            fade = (*(s16 *)((char *)bahamutZeroBlast + circle * 128 + 2) << 12) / 500 + 0x1000;
        } else {
            fade = 0;
        }
        PsxDpqColour((ColourBytes *)bahamutZeroBlastColour, fade, (ColourBytes *)((int)bahamutZeroBlast + circle * 4 + 0x9988));
    }
}

/* WHAT IT DOES: Pushes the circles of the blast up.
 * HOW: The middle gets the whole push, each circle further out less, the outermost nothing.
 * Entry: the push.
 * Exit: nothing; the speeds are changed. */
/* @implements 0x0048A85B ff7 PushBahamutZeroBlast */
void PushBahamutZeroBlast(int push)
{
    int circle;

    for (circle = 0; circle < 33; circle++) {
        *(int *)((char *)bahamutZeroBlast + circle * 4 + 0x9904) -= PsxSin(circle * 0x400 / 32 + 0x400) * push >> 12;
    }
}

/* WHAT IT DOES: Task that draws the glow in the middle of the explosion.
 * HOW: Grows evenly to its full size in 15 frames, facing the camera, and fades to black from
 *      frame 5 on.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the glow is drawn. */
/* @implements 0x0048A8C2 ff7 DrawBahamutZeroBlastGlowTask */
void DrawBahamutZeroBlastGlowTask(void)
{
    int progress;
    EffectTask *thisGlow;
    int time;
    int size;

    thisGlow = &effectTasks[currentEffectTask];
    bahamutZeroBlastGlowModel = GetDrawingOfSet(16, bahamutZeroDrawings);
    time = thisGlow->frame;
    if (time < 5) {
        bahamutZeroBlastGlowFade = 0;
    } else {
        time -= 5;
        if (time < 10) {
            progress = (time << 12) / 10;
            bahamutZeroBlastGlowFade = progress;
        } else {
            thisGlow->state = 0xffff;
            return;
        }
    }
    progress = (thisGlow->frame << 12) / 15;
    size = progress << 12 >> 12;
    PlaceBahamutZeroSprite((EffectScratchVector *)bahamutZeroBlastGlowPlace, size, 0);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBlastGlowModel, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        thisGlow->frame++;
    }
}

/* WHAT IT DOES: Task that draws the shell of the explosion, model 19 of the effect, twice, the
 *      second time a little smaller.
 * HOW: The model grows to twice its size over 89 frames, then the task ends. The second copy
 *      has 0xF00 of 0x1000 of its size. Each empty if (0) is a test the compiler left out: no
 *      code of it is left, only a gap in the order the registers are used.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the shell is drawn. */
/* @implements 0x0048A9D1 ff7 DrawBahamutZeroBlastShellTask */
void DrawBahamutZeroBlastShellTask(void)
{
    s16 ownScaleRowX[2];
    s16 matrixPart1Room[2];
    s16 oneScaleRowY[2];
    s16 matrixPart2[2];
    s16 scaleRowZBuffer[4];
    int matrixEnd[2];
    int part;
    EffectTask *shell;
    int time;

    shell = &effectTasks[currentEffectTask];
    ownScaleRowX[0] = 0;
    ownScaleRowX[1] = 0;
    matrixPart1Room[0] = 0;
    matrixPart1Room[1] = 0;
    oneScaleRowY[0] = 0;
    oneScaleRowY[1] = 0;
    matrixPart2[0] = 0;
    matrixPart2[1] = 0;
    scaleRowZBuffer[0] = 0;
    *(int *)((char *)scaleRowZBuffer + 2) = 0;
    *(int *)((char *)scaleRowZBuffer + 6) = 0;
    *(int *)((char *)matrixEnd + 2) = 0;
    if (!(bahamutZeroBlastShellScratchSet & 1)) {
        bahamutZeroBlastShellScratchSet |= 1;
        bahamutZeroBlastShellScratch = (EffectScratchWork *)GetScratchpad(0);
    }
    bahamutZeroBlastShellModel = GetDrawingOfSet(19, bahamutZeroDrawings);
    if (0) {
        /* left out by the compiler */
    }
    if (0) {
        /* left out by the compiler */
    }
    time = shell->frame;
    if (time < 89) {
        part = (time << 12) / 89;
        part = EaseBahamutZeroProgress(part, -640);
        scaleRowZBuffer[0] = part << 13 >> 12;
        oneScaleRowY[0] = scaleRowZBuffer[0];
        ownScaleRowX[0] = oneScaleRowY[0];
    } else {
        shell->state = 0xffff;
        return;
    }
    PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)ownScaleRowX, (PsxMatrixNode *)((int)bahamutZeroBlastShellScratch + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroBlastShellScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroBlastShellScratch + 16));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBlastShellModel, battleOrderingTable + 112, 12, battlePacketPointer);
    bahamutZeroBlastShellScratch->z = 0xf00;
    bahamutZeroBlastShellScratch->y = 0xf00;
    bahamutZeroBlastShellScratch->x = 0xf00;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroBlastShellScratch + 16), (ScaleWork *)bahamutZeroBlastShellScratch);
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroBlastShellScratch + 16));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBlastShellModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        shell->frame++;
    }
}

/* WHAT IT DOES: Task that starts five rings of light over the explosion.
 * HOW: One above the other, 2000 apart from 5000 up, each smaller than the one below and turned
 *      at random. Then it ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the rings are started. */
/* @implements 0x0048ABCE ff7 StartBahamutZeroBlastRingsTask */
void StartBahamutZeroBlastRingsTask(void)
{
    MovingEffectTask *newTask;
    int ringNumber;
    s16 *taskState;
    int width;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    if (battlePaused) {
    } else {
        width = 0x6000;
        for (ringNumber = 0; ringNumber < 5; ringNumber++) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBahamutZeroBlastRingTask)];
            newTask->z = 0;
            newTask->x = 0;
            newTask->y = ringNumber * -0x7d0 - 0x1388;
            newTask->stepZ = 0;
            newTask->stepX = 0;
            newTask->stepY = rand() & 0xfff;
            newTask->target = width + 0x1000;
            width = width * 0x800 >> 12;
        }
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Task that draws one ring of light over the explosion.
 * HOW: Lies flat and widens for 15 frames, slowly first; fades to black in the last 5.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ring is drawn. */
/* @implements 0x0048ACAC ff7 DrawBahamutZeroBlastRingTask */
void DrawBahamutZeroBlastRingTask(void)
{
    int progress;
    EffectTask *ring;
    int time;

    ring = &effectTasks[currentEffectTask];
    if (!(bahamutZeroBlastRingScratchSet & 1)) {
        bahamutZeroBlastRingScratchSet |= 1;
        bahamutZeroBlastRingScratch = (ScaleWork *)GetScratchpad(0);
    }
    bahamutZeroBlastRingModel = GetDrawingOfSet(20, bahamutZeroDrawings);
    time = ring->frame;
    if (time < 10) {
        bahamutZeroBlastRingFade = 0;
    } else {
        time -= 10;
        if (time < 5) {
            progress = (time << 12) / 5;
            bahamutZeroBlastRingFade = progress;
        } else {
            ring->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)ring + 12), (PsxMatrix *)((int)bahamutZeroBlastRingScratch + 16));
    bahamutZeroBlastRingScratch->transX = ring->x;
    bahamutZeroBlastRingScratch->transY = ring->y;
    bahamutZeroBlastRingScratch->transZ = ring->z;
    progress = (ring->frame << 12) / 15;
    progress = EaseBahamutZeroProgress(progress, -640);
    bahamutZeroBlastRingScratch->scaleZ = ring->target * progress >> 12;
    bahamutZeroBlastRingScratch->scaleX = bahamutZeroBlastRingScratch->scaleZ;
    bahamutZeroBlastRingScratch->scaleY = 0x1000;
    PsxScaleMatrix((PsxMatrix *)((int)bahamutZeroBlastRingScratch + 16), bahamutZeroBlastRingScratch);
    PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)((int)bahamutZeroBlastRingScratch + 16), (PsxMatrixNode *)((int)bahamutZeroBlastRingScratch + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)bahamutZeroBlastRingScratch + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)bahamutZeroBlastRingScratch + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBlastRingModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        ring->frame++;
    }
}

/* WHAT IT DOES: Task that lets lines of light shoot out of the explosion.
 * HOW: For 30 frames, ten a frame first, two at the end, in random directions with random
 *      speeds. The branch of if (0) is left out by the compiler; it holds a fixed speed. The
 *      answer of AddBahamutZeroSpark is not checked for a full list.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the lines are added to the small parts of the explosion. */
/* @implements 0x0048AEB0 ff7 StartBahamutZeroBlastLinesTask */
void StartBahamutZeroBlastLinesTask(void)
{
    int curSpeed;
    BahamutZeroSparkData *spark;
    int budget;
    int unused;
    int progress;
    EffectTask *thisLines;

    thisLines = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    progress = (thisLines->frame << 12) / 30;
    budget = (progress * -0x800 >> 12) + 0xa00;
    budget = (budget * thisLines->frame & 0xff) + budget;
    while (budget >= 256) {
        spark = AddBahamutZeroSpark((int)DrawBahamutZeroBlastLine);
        spark->turnX = -rand() & 0x3ff;
        spark->turnY = rand() & 0xfff;
        spark->turnZ = 0;
        spark->distanceOrZ = 0;
        if (0) {
            curSpeed = 1000;
        } else {
            curSpeed = rand() % 200 + 800;
        }
        spark->speedOrX = curSpeed;
        budget -= 256;
    }
    thisLines->frame++;
    if (thisLines->frame >= 30) {
        thisLines->state = 0xffff;
    }
}

/* WHAT IT DOES: Takes a free place for a small part of Bahamut ZERO's explosion.
 * HOW: Looks for the first of 500 places without a routine and clears its state and its frame.
 * Entry: the routine that moves and draws the part.
 * Exit: the data of the part, or 0 when all places are used. */
/* @implements 0x0048AFDA ff7 AddBahamutZeroSpark */
BahamutZeroSparkData *AddBahamutZeroSpark(int routine)
{
    int i;

    for (i = 0; i < 500; i++) {
        if (!bahamutZeroSparkRoutines[i]) {
            bahamutZeroSparkRoutines[i] = routine;
            bahamutZeroSparks[i].state = 0;
            bahamutZeroSparks[i].frame = 0;
            return (BahamutZeroSparkData *)((int)bahamutZeroSparks + i * 32);
        }
    }
    return 0;
}

/* WHAT IT DOES: Moves and draws one line of light of the explosion.
 * HOW: Starts 2000 from the middle and flies out in its direction, growing to its full length
 *      in 15 frames; fades to black in the last 5.
 * Entry: the data of the line.
 * Exit: nothing; the line is drawn. */
/* @implements 0x0048B04F ff7 DrawBahamutZeroBlastLine */
void DrawBahamutZeroBlastLine(BahamutZeroBlastLine *line)
{
    int progress;
    int time;

    if (!(bahamutZeroBlastLineScratchSet & 1)) {
        bahamutZeroBlastLineScratchSet |= 1;
        bahamutZeroBlastLineScratch = (PsxTurnMatrix *)GetScratchpad(0);
    }
    bahamutZeroBlastLineModel = GetDrawingOfSet(21, bahamutZeroDrawings);
    time = line->frame;
    if (time < 10) {
        bahamutZeroBlastLineFade = 0;
    } else {
        time -= 10;
        if (time < 5) {
            progress = (time << 12) / 5;
            bahamutZeroBlastLineFade = progress;
        } else {
            line->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)line + 12), (PsxMatrix *)bahamutZeroBlastLineScratch);
    bahamutZeroBlastLineScratch->transZ = 0;
    bahamutZeroBlastLineScratch->transY = 0;
    bahamutZeroBlastLineScratch->transX = 0;
    PsxCompMatrix((PsxMatrix *)bahamutZeroToCamera, (char *)bahamutZeroBlastLineScratch, (PsxMatrixNode *)bahamutZeroBlastLineScratch);
    progress = (line->frame << 12) / 15;
    bahamutZeroBlastLineScaleY = 0x1000;
    bahamutZeroBlastLineScaleX = bahamutZeroBlastLineScaleY;
    bahamutZeroBlastLineLength = progress << 12 >> 12;
    bahamutZeroBlastLineDistance = line->distance + 0x7d0;
    PsxCompMatrix((PsxMatrix *)bahamutZeroBlastLineScratch, (char *)&bahamutZeroBlastLineScaleX, (PsxMatrixNode *)bahamutZeroBlastLineScratch);
    PsxSetRotMatrix(bahamutZeroBlastLineScratch);
    PsxSetTransMatrix((PsxMatrixNode *)bahamutZeroBlastLineScratch);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroBlastLineModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        line->frame++;
        line->distance += line->speed;
    }
}

/* WHAT IT DOES: Task that lets small explosions go off round the middle.
 * HOW: For 30 frames, ten a frame first, two at the end, in random directions; the distance
 *      grows with time up to 10000. The branch of if (0) is left out by the compiler; it holds
 *      a fixed size.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the explosions are added to the small parts. */
/* @implements 0x0048B230 ff7 StartBahamutZeroBombsTask */
void StartBahamutZeroBombsTask(void)
{
    int bombSize;
    BahamutZeroSparkData *spark;
    int budget;
    int progress;
    EffectTask *curBombs;
    int distance;
    int oneAngle;

    curBombs = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    progress = (curBombs->frame << 12) / 30;
    budget = (progress * -0x800 >> 12) + 0xa00;
    budget = (budget * curBombs->frame & 0xff) + budget;
    distance = progress * 0x2710 >> 12;
    while (budget >= 256) {
        spark = AddBahamutZeroSpark((int)DrawBahamutZeroBomb);
        oneAngle = rand() & 0xfff;
        spark->speedOrX = distance * PsxSin(oneAngle) >> 12;
        spark->y = 0;
        spark->distanceOrZ = distance * PsxCos(oneAngle) >> 12;
        if (0) {
            bombSize = 0x1600;
        } else {
            bombSize = rand() % 0x600 + 0x1000;
        }
        spark->size = *(u16 *)&bombSize;
        budget -= 256;
    }
    curBombs->frame++;
    if (curBombs->frame >= 30) {
        curBombs->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one small explosion.
 * HOW: Plays its animation once, a frame at a time, facing the camera; solid parts and blended
 *      parts have a picture each.
 * Entry: the data of the explosion.
 * Exit: nothing; the explosion is drawn. */
/* @implements 0x0048B381 ff7 DrawBahamutZeroBomb */
void DrawBahamutZeroBomb(BahamutZeroBomb *bomb)
{
    PlaceBahamutZeroSprite((EffectScratchVector *)((int)bomb + 4), bomb->size, 0);
    bahamutZeroBombFrame = bomb->frame;
    UpdateGteMatrices();
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(27, bahamutZeroDrawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(28, bahamutZeroDrawings));
    battlePacketPointer = (PsxTexturedPacket *)DrawBahamutZeroBombFrame((BahamutZeroBombRequest *)bahamutZeroBombRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    if (!battlePaused) {
        bomb->frame++;
        if (bomb->frame >= bahamutZeroBombFrameCount) {
            bomb->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one frame of the animation of a small explosion.
 * HOW: Skips the frames before it, then makes a textured quad for each piece of the frame, 32
 *      units to a dot, and draws those that can be projected.
 * Entry: the request, three values that are not used.
 * Exit: the packet that was filled. */
/* @implements 0x0048B449 ff7 DrawBahamutZeroBombFrame */
PsxTexturedQuad *DrawBahamutZeroBombFrame(BahamutZeroBombRequest *request, int depthTable, int depthShift, int packets)
{
    int ownUnused;
    PsxTexturedQuad *packet;
    DrawingList *theDepth;
    int pieceCount;
    int i;
    int unusedWord;
    BahamutZeroBombPiece *thisPiece;
    int notUsed;
    s16 textureHeightHere;
    s16 the_height;
    s16 textureWidth;
    s16 width;

    if (!(bahamutZeroBombCornersSet & 1)) {
        bahamutZeroBombCornersSet |= 1;
        bahamutZeroBombCorners = (QuadCorners *)GetScratchpad(192);
    }
    packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
    thisPiece = (BahamutZeroBombPiece *)(request->animation + 8);
    for (i = 0; i < request->frame; i++) {
        thisPiece = (BahamutZeroBombPiece *)(thisPiece->pieceCount * 10 * 2 + (int)thisPiece + 4);
    }
    pieceCount = thisPiece->pieceCount;
    *(int *)&thisPiece += 4;
    bahamutZeroBombCorners->corner3Z = 0;
    bahamutZeroBombCorners->corner2Z = 0;
    bahamutZeroBombCorners->corner1Z = 0;
    bahamutZeroBombCorners->corner0Z = 0;
    for (i = 0; i < pieceCount; i++) {
        width = thisPiece->widths & 0xff;
        textureWidth = thisPiece->widths >> 8 & 0xff;
        the_height = thisPiece->heights & 0xff;
        textureHeightHere = thisPiece->heights >> 8 & 0xff;
        bahamutZeroBombCorners->corner2X = thisPiece->x * 32;
        bahamutZeroBombCorners->corner0X = bahamutZeroBombCorners->corner2X;
        bahamutZeroBombCorners->corner3X = (thisPiece->x + width) * 32;
        bahamutZeroBombCorners->corner1X = bahamutZeroBombCorners->corner3X;
        bahamutZeroBombCorners->corner1Y = thisPiece->y * 32;
        bahamutZeroBombCorners->corner0Y = bahamutZeroBombCorners->corner1Y;
        bahamutZeroBombCorners->corner3Y = (thisPiece->y + the_height) * 32;
        bahamutZeroBombCorners->corner2Y = bahamutZeroBombCorners->corner3Y;
        theDepth = PsxRotAverage4(bahamutZeroBombCorners, (SmokeEffectTask *)((int)bahamutZeroBombCorners + 8), (TrailEdge *)((int)bahamutZeroBombCorners + 16), (SmokeEffectTask *)((int)bahamutZeroBombCorners + 24), (int)bahamutZeroBombCorners + 32, (int *)((int)bahamutZeroBombCorners + 36));
        if (!(bahamutZeroBombCorners->projectionFlags & 0x60000)) {
            packet->tag = 0x9000000;
            packet->colour = request->colour;
            packet->palette = thisPiece->palette;
            packet->texturePage = thisPiece->texturePage;
            packet->u2 = thisPiece->u;
            packet->u0 = packet->u2;
            packet->u3 = packet->u0 + textureWidth;
            packet->u1 = packet->u3;
            packet->v1 = thisPiece->v;
            packet->v0 = packet->v1;
            packet->v3 = packet->v0 + textureHeightHere;
            packet->v2 = packet->v3;
            DrawPsxPrimitive((PsxPacket *)packet);
        }
        thisPiece++;
    }
    return packet;
}

/* WHAT IT DOES: Task that draws the breath as it strikes the ground.
 * HOW: For 15 frames a pillar of light that narrows to nothing, and a glow at its foot. The
 *      branch for frames below 0 never runs.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the pillar and the glow are drawn. */
/* @implements 0x0048B730 ff7 DrawBahamutZeroStrikeTask */
void DrawBahamutZeroStrikeTask(void)
{
    int progress;
    EffectTask *strike;
    int thisTime;

    strike = &effectTasks[currentEffectTask];
    if (!(bahamutZeroStrikeScratchSet & 1)) {
        bahamutZeroStrikeScratchSet |= 1;
        bahamutZeroStrikeScratch = (EffectScratchWork *)GetScratchpad(0);
    }
    bahamutZeroStrikeGlowModel = GetDrawingOfSet(16, bahamutZeroDrawings);
    bahamutZeroPillarModel = GetDrawingOfSet(22, bahamutZeroDrawings);
    if (!strike->frame) {
        strike->z = 0;
        strike->y = 0;
        strike->x = 0;
    }
    thisTime = strike->frame;
    if (thisTime < 0) {
        progress = (thisTime << 12) / 0;
        bahamutZeroPillarWidth = 0x7000;
    } else {
        thisTime = thisTime;
        if (thisTime < 15) {
            progress = (thisTime << 12) / 15;
            bahamutZeroPillarWidth = (progress * -0x7000 >> 12) + 0x7000;
        } else {
            strike->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)bahamutZeroToCamera);
    PsxSetTransMatrix((PsxMatrixNode *)bahamutZeroToCamera);
    PsxRotTrans((EffectScratchVector *)((int)strike + 4), (EffectScratchWork *)bahamutZeroPillarPlace, (int *)((int)bahamutZeroStrikeScratch + 40));
    PsxSetRotMatrix((PsxTurnMatrix *)&bahamutZeroPillarWidth);
    PsxSetTransMatrix((PsxMatrixNode *)&bahamutZeroPillarWidth);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroPillarModel, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxSetRotMatrix((PsxTurnMatrix *)bahamutZeroStrikeGlowMatrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&bahamutZeroStrikeGlowModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        strike->frame++;
    }
}

/* WHAT IT DOES: Turns the view of Bahamut ZERO's scene round once.
 * HOW: Four quarter turns of 45 frames, each eased in its own way, about the camera's y axis.
 *      Tilts about x and z are worked out too, but set to 0 before use. The turn is put before
 *      the matrix from the scene to the camera.
 * Entry: the frames since the start of the turn.
 * Exit: nothing; the matrix from the scene to the camera is changed. */
/* @implements 0x0048B8FD ff7 RollBahamutZeroView */
void RollBahamutZeroView(int time)
{
    int part;
    int unused;

    if (!(bahamutZeroRollScratchSet & 1)) {
        bahamutZeroRollScratchSet |= 1;
        bahamutZeroRollScratch = (EffectScratchVector *)GetScratchpad(0);
    }
    if (time < 45) {
        part = (time << 12) / 45;
        part = EaseBahamutZeroProgress(part, -511);
        bahamutZeroRollScratch->x = 0 * part >> 12;
        bahamutZeroRollScratch->y = part * 0x400 >> 12;
        bahamutZeroRollScratch->z = 0 * part >> 12;
    } else {
        time -= 45;
        if (time < 45) {
            part = (time << 12) / 45;
            part = EaseBahamutZeroProgress(part, 767);
            bahamutZeroRollScratch->x = 0 * part >> 12;
            bahamutZeroRollScratch->y = (part * 0x400 >> 12) + 0x400;
            bahamutZeroRollScratch->z = part * 512 >> 12;
        } else {
            time -= 45;
            if (time < 45) {
                part = (time << 12) / 45;
                part = EaseBahamutZeroProgress(part, -0x3ff);
                bahamutZeroRollScratch->x = part * 0x600 >> 12;
                bahamutZeroRollScratch->y = (part * 0x400 >> 12) + 0x800;
                bahamutZeroRollScratch->z = (part * -768 >> 12) + 512;
            } else {
                time -= 45;
                part = (time << 12) / 45;
                part = EaseBahamutZeroProgress(part, 767);
                bahamutZeroRollScratch->x = (part * -0x600 >> 12) + 0x600;
                bahamutZeroRollScratch->y = (part * 0x400 >> 12) + 0xc00;
                bahamutZeroRollScratch->z = (part * 256 >> 12) - 256;
            }
        }
    }
    bahamutZeroRollScratch->z = 0;
    bahamutZeroRollScratch->x = 0;
    PsxRotMatrixYXZ(bahamutZeroRollScratch, (PsxMatrix *)((int)bahamutZeroRollScratch + 8));
    bahamutZeroRollScratch->nearMatrixZ = 0;
    bahamutZeroRollScratch->nearMatrixY = 0;
    bahamutZeroRollScratch->nearMatrixX = 0;
    PsxCompMatrix((PsxMatrix *)((int)bahamutZeroRollScratch + 8), bahamutZeroToCamera, (PsxMatrixNode *)bahamutZeroToCamera);
}

/* WHAT IT DOES: Task that shows the creature Bahamut ZERO and flies it through the scene.
 * HOW: Waits 264 frames. Comes out of the distance in 25, growing from almost nothing; flies on
 *      for 55 ever slower and turns half round. Then it stands before the camera for 50. For
 *      120 frames it gleams white at a quick beat, small for the first 45. 15 frames later it
 *      is tilted, small again, and after 35 more it is taken away.
 * Entry: none; reads the running effect task.
 * Exit: nothing; place, turn, size and colour of the creature are set. */
/* @implements 0x0048BB6C ff7 MoveBahamutZeroTask */
void MoveBahamutZeroTask(void)
{
    int slowTime;
    ImpactRecord *message;
    int part;
    ShownActor *creatureNow;
    EffectTask *flight;
    int time;

    flight = &effectTasks[currentEffectTask];
    creatureNow = (ShownActor *)summonActor;
    if (!(bahamutZeroFlightScratchSet & 1)) {
        bahamutZeroFlightScratchSet |= 1;
        bahamutZeroFlightScratch = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        time = flight->frame;
        if (time < 264) {
        } else {
            time -= 264;
            if (time < 25) {
                if (!time) {
                    message = NewEffectMessage(1);
                    PsxApplyMatrixSV((PsxMatrix *)bahamutZeroSceneMatrix, (EffectScratchVector *)&bahamutZeroX, bahamutZeroFlightScratch);
                    message->x = bahamutZeroFlightScratch->x + bahamutZeroSceneX;
                    message->y = bahamutZeroFlightScratch->y + bahamutZeroSceneY;
                    message->z = bahamutZeroFlightScratch->z + bahamutZeroSceneZ;
                    message->angle = bahamutZeroSceneTurnY;
                    creatureNow->scale = 16;
                }
                bahamutZeroFlightScratch->z = 0;
                bahamutZeroFlightScratch->x = 0;
                bahamutZeroFlightScratch->y = 0x1000;
                if (time > 1) {
                    PsxRotMatrixYXZ((EffectScratchVector *)bahamutZeroFlightScratch, (PsxMatrix *)((int)bahamutZeroFlightScratch + 8));
                    bahamutZeroFlightScratch->x = 40;
                    bahamutZeroFlightScratch->y = 0xff38;
                    bahamutZeroFlightScratch->z = 0xfe98;
                    PsxApplyMatrixSV((PsxMatrix *)((int)bahamutZeroFlightScratch + 8), (EffectScratchVector *)bahamutZeroFlightScratch, bahamutZeroFlightScratch);
                    bahamutZeroX += bahamutZeroFlightScratch->x;
                    bahamutZeroY += bahamutZeroFlightScratch->y;
                    bahamutZeroZ += bahamutZeroFlightScratch->z;
                }
                part = (time << 12) / 25;
                creatureNow->scale = (part * 496 >> 12) + 16;
            } else {
                time -= 25;
                if (time < 55) {
                    slowTime = time;
                    if (!time) {
                        creatureNow->scale = 512;
                    }
                    if (time < 15) {
                        part = (time << 12) / 15;
                        part = EaseBahamutZeroProgress(part, -511);
                        part = (part * -0xc00 >> 12) + 0x1000;
                    } else {
                        time -= 15;
                        if (time < 20) {
                            part = (time << 12) / 20;
                            creatureNow->turnY = bahamutZeroSceneTurnY + ((bahamutZeroSceneTurnY - 0x800 - bahamutZeroSceneTurnY) * part >> 12);
                            part = 0x400;
                        } else {
                            time -= 20;
                            part = (time << 12) / 20;
                            part = EaseBahamutZeroProgress(part, 511);
                            part = (part * -0x400 >> 12) + 0x400;
                            creatureNow->turnY = bahamutZeroSceneTurnY - 0x800;
                        }
                    }
                    bahamutZeroFlightScratch->z = 0;
                    bahamutZeroFlightScratch->x = 0;
                    bahamutZeroFlightScratch->y = creatureNow->turnY - bahamutZeroSceneTurnY;
                    PsxRotMatrixYXZ((EffectScratchVector *)bahamutZeroFlightScratch, (PsxMatrix *)((int)bahamutZeroFlightScratch + 8));
                    bahamutZeroFlightScratch->x = 40;
                    bahamutZeroFlightScratch->y = 0xff38;
                    bahamutZeroFlightScratch->z = 0xfe98;
                    PsxApplyMatrixSV((PsxMatrix *)((int)bahamutZeroFlightScratch + 8), (EffectScratchVector *)bahamutZeroFlightScratch, bahamutZeroFlightScratch);
                    part = (slowTime << 12) / 55;
                    part = 0x1000 - EaseBahamutZeroProgress(part, 704);
                    bahamutZeroX += bahamutZeroFlightScratch->x * part >> 12;
                    bahamutZeroY += bahamutZeroFlightScratch->y * part >> 12;
                    bahamutZeroZ += bahamutZeroFlightScratch->z * part >> 12;
                } else {
                    time -= 55;
                    if (time < 50) {
                        if (!time) {
                            bahamutZeroX = 0;
                            bahamutZeroY = 0xd9ea;
                            bahamutZeroZ = 0xd6fc;
                            creatureNow->scale = 0x1000;
                        }
                    } else {
                        time -= 50;
                        if (time < 120) {
                            if (!time) {
                                creatureNow->red = 255;
                                creatureNow->green = 255;
                                creatureNow->blue = 255;
                                creatureNow->scale = 512;
                            }
                            part = (PsxSin((time << 12) / 8) + 0x1000) / 2;
                            creatureNow->transparency = part * 0x400 >> 12;
                            if (time == 45) {
                                creatureNow->scale = 0x1000;
                            }
                        } else {
                            time -= 120;
                            if (time < 15) {
                                if (!time) {
                                    creatureNow->transparency = 0;
                                }
                            } else {
                                time -= 15;
                                if (time < 35) {
                                    if (!time) {
                                        bahamutZeroX = 0;
                                        bahamutZeroY = 0xd8be;
                                        bahamutZeroZ = 0xd666;
                                        creatureNow->turnX = 384;
                                        creatureNow->scale = 512;
                                    }
                                    if (time == 34) {
                                        NewEffectMessage(2);
                                        flight->state = 0xffff;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        PsxApplyMatrixSV((PsxMatrix *)bahamutZeroSceneMatrix, (EffectScratchVector *)&bahamutZeroX, bahamutZeroFlightScratch);
        creatureNow->x = bahamutZeroFlightScratch->x + bahamutZeroSceneX;
        creatureNow->y = bahamutZeroFlightScratch->y + bahamutZeroSceneY;
        creatureNow->z = bahamutZeroFlightScratch->z + bahamutZeroSceneZ;
        flight->frame++;
    }
}
