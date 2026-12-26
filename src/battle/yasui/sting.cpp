#include "game.h"

/* WHAT IT DOES: Loads the sprite of the smoke of the coming of Ruby WEAPON's tentacles.
 * HOW: Loads the set of drawings from the folder weapon/weapon1, with keep kind 0, unless it is
 *      there already or the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the set is noted. */
/* @implements 0x0044A480 ff7 LoadRubyTentacleDrawings */
void LoadRubyTentacleDrawings(void)
{
    int entryCount;
    int pathBuffer[50];
    int pool;
    int optionWords[3];
    TextureSetOptions *options;
    void *tableHeld;

    if (battleResources && !rubyTentacleDrawings) {
        entryCount = 1;
        tableHeld = rubyTentacleDrawingFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("weapon/weapon1", pathBuffer);
        LoadDrawingSet((void *)entryCount, tableHeld, options, (int *)&rubyTentacleDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the scene in which the two tentacles of Ruby WEAPON come out of the
 *      ground.
 * HOW: Puts a fresh copy of the ground's mesh in its place, because the scene bulges it, clears
 *      turns and counters, and starts the scene. The meshes of the tentacle are loaded last.
 * Entry: the mask of the targets, the slot of the attacker.
 * Exit: nothing; the scene is running. */
/* @implements 0x0044A510 ff7 StartRubyTentacleRise */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StartRubyTentacleRise(int targetMask, int attacker)
{
    memcpy(rubyTentacleGroundMesh, (const void *)rubyTentacleGroundCopy, 0x268c);
    rubyTentacleGroundTurnZ = 0;
    rubyTentacleGroundTurnY = rubyTentacleGroundTurnZ;
    rubyTentacleGroundTurnX = rubyTentacleGroundTurnY;
    rubyTentacleGroundDebt = 0;
    rubyTentacleOtherSide = 0;
    rubyTentacleRiseDebt = 0;
    rubyTentacleSinkDebt = 0;
    rubyTentacleFirstDebt = 0;
    rubyTentacleLastDebt = 0;
    memset(&rubyTentacleSceneMatrix, 0, 30);
    rubyTentacleSceneTurnZ = 0;
    rubyTentacleSceneTurnY = rubyTentacleSceneTurnZ;
    rubyTentacleSceneTurnX = rubyTentacleSceneTurnY;
    StageRubyTentacleRise(targetMask, attacker);
    rubyTentacleMeshes = LoadRubyTentacleMeshes();
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the scene in which the two tentacles of Ruby WEAPON go back into the
 *      ground.
 * HOW: Clears turns and counters, starts the scene and loads the meshes of the tentacle.
 * Entry: the mask of the targets, the slot of the attacker.
 * Exit: nothing; the scene is running. */
/* @implements 0x0044A5D6 ff7 StartRubyTentacleSink */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StartRubyTentacleSink(int targetMask, int attacker)
{
    rubyTentacleGroundTurnZ = 0;
    rubyTentacleGroundTurnY = rubyTentacleGroundTurnZ;
    rubyTentacleGroundTurnX = rubyTentacleGroundTurnY;
    rubyTentacleGroundDebt = 0;
    rubyTentacleOtherSide = 0;
    rubyTentacleRiseDebt = 0;
    rubyTentacleSinkDebt = 0;
    rubyTentacleFirstDebt = 0;
    rubyTentacleLastDebt = 0;
    memset(&rubyTentacleSceneMatrix, 0, 30);
    rubyTentacleSceneTurnZ = 0;
    rubyTentacleSceneTurnY = rubyTentacleSceneTurnZ;
    rubyTentacleSceneTurnX = rubyTentacleSceneTurnY;
    StageRubyTentacleSink(targetMask, attacker);
    rubyTentacleMeshes = LoadRubyTentacleMeshes();
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the camera and the leading task of the tentacles' coming.
 * HOW: The scene is the battle itself, without a turn. Two camera scripts would be picked from
 *      at random, but both are the same one. The menu text goes away.
 * Entry: the mask of the targets, which is not used, the slot of the attacker.
 * Exit: nothing; the tasks are running. */
/* @implements 0x0044A689 ff7 StageRubyTentacleRise */
void StageRubyTentacleRise(int targetMask, int attacker)
{
    int unused;

    battlePacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadRubyTentacleDrawings();
    PsxRotMatrixYXZ((EffectScratchVector *)&rubyTentacleSceneTurnX, (PsxMatrix *)&rubyTentacleSceneMatrix);
    if (rand() & 0x100) {
        StartRubyTentacleCameraScript((int)rubyTentacleCameraScript, (int)&rubyTentacleSceneMatrix, attacker);
    } else {
        StartRubyTentacleCameraScript((int)rubyTentacleCameraScript, (int)&rubyTentacleSceneMatrix, attacker);
    }
    StartEffectTask((int)LeadRubyTentacleRise);
    cinematicEffectActive = 1;
}

/* WHAT IT DOES: Starts the task that moves the camera through the coming of Ruby WEAPON's
 *      tentacles.
 * HOW: Gives the task the script, the matrix that turns the scene's own places into battle
 *      places, and the slot of the attacker.
 * Entry: the script, the matrix, the slot of the attacker.
 * Exit: nothing; the task is running. */
/* @implements 0x0044A702 ff7 StartRubyTentacleCameraScript */
void StartRubyTentacleCameraScript(int scriptArg, int sceneMatrix, int attacker)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunRubyTentacleCameraScript)];
    task->script = (s16 *)scriptArg;
    task->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    task->actorOrPage = attacker;
}

/* WHAT IT DOES: Task that moves the camera and the point it looks at through the coming of Ruby
 *      WEAPON's tentacles, after a script.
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
/* @implements 0x0044A742 ff7 RunRubyTentacleCameraScript */
void RunRubyTentacleCameraScript(void)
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
            rubyTentacleCameraEyeFramesLeft = 0;
            rubyTentacleCameraTargetFramesLeft = 0;
            rubyTentacleCameraEyeActor = 0xffff;
            rubyTentacleCameraTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!rubyTentacleCameraEyeFramesLeft || !rubyTentacleCameraTargetFramesLeft) {
            scriptWord = *cameraTask->script;
            cameraTask->script++;
            if (scriptWord & 0x40) {
                rubyTentacleCameraTrack = (RubyTentacleCameraTrack *)&rubyTentacleCameraEyeCommand;
                rubyTentacleOtherCameraTrack = (RubyTentacleCameraTrack *)&rubyTentacleCameraTargetCommand;
            } else {
                rubyTentacleCameraTrack = (RubyTentacleCameraTrack *)&rubyTentacleCameraTargetCommand;
                rubyTentacleOtherCameraTrack = (RubyTentacleCameraTrack *)&rubyTentacleCameraEyeCommand;
            }
            rubyTentacleCameraTrack->command = scriptWord & ~0xc0;
            switch ((u32)rubyTentacleCameraTrack->command) {
            case 0:
                rubyTentacleCameraTrack->framesLeft = ReadRubyTentacleCameraFrames((int *)((int)cameraTask + 12));
                break;
            case 1:
                rubyTentacleCameraTrack->x = *cameraTask->script;
                cameraTask->script++;
                rubyTentacleCameraTrack->y = *cameraTask->script;
                cameraTask->script++;
                rubyTentacleCameraTrack->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                rubyTentacleCameraTrack->framesLeft = ReadRubyTentacleCameraFrames((int *)((int)cameraTask + 12));
                rubyTentacleCameraTrack->stepX = (*cameraTask->script - rubyTentacleCameraTrack->x) / rubyTentacleCameraTrack->framesLeft;
                cameraTask->script++;
                rubyTentacleCameraTrack->stepY = (*cameraTask->script - rubyTentacleCameraTrack->y) / rubyTentacleCameraTrack->framesLeft;
                cameraTask->script++;
                rubyTentacleCameraTrack->stepZ = (*cameraTask->script - rubyTentacleCameraTrack->z) / rubyTentacleCameraTrack->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                direction->x = rubyTentacleOtherCameraTrack->x - rubyTentacleCameraTrack->x;
                direction->y = rubyTentacleOtherCameraTrack->y - rubyTentacleCameraTrack->y;
                direction->z = rubyTentacleOtherCameraTrack->z - rubyTentacleCameraTrack->z;
                rubyTentacleCameraTrack->progress = PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
                *(Block8 *)((char *)rubyTentacleCameraTrack + 24) = *(Block8 *)((char *)rubyTentacleCameraTrack + 16);
                rubyTentacleCameraTrack->framesLeft = ReadRubyTentacleCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script;
                cameraTask->script++;
                direction->y = *cameraTask->script;
                cameraTask->script++;
                direction->z = *cameraTask->script;
                cameraTask->script++;
                rubyTentacleCameraTrack->stepX = (direction->x - rubyTentacleCameraTrack->x) / rubyTentacleCameraTrack->framesLeft;
                rubyTentacleCameraTrack->stepY = (direction->y - rubyTentacleCameraTrack->y) / rubyTentacleCameraTrack->framesLeft;
                rubyTentacleCameraTrack->stepZ = (direction->z - rubyTentacleCameraTrack->z) / rubyTentacleCameraTrack->framesLeft;
                switch (rubyTentacleOtherCameraTrack->command) {
                case 2:
                    otherEnd->x = rubyTentacleOtherCameraTrack->x + rubyTentacleOtherCameraTrack->stepX * rubyTentacleCameraTrack->framesLeft;
                    otherEnd->y = rubyTentacleOtherCameraTrack->y + rubyTentacleOtherCameraTrack->stepY * rubyTentacleCameraTrack->framesLeft;
                    otherEnd->z = rubyTentacleOtherCameraTrack->z + rubyTentacleOtherCameraTrack->stepZ * rubyTentacleCameraTrack->framesLeft;
                    break;
                default:
                    otherEnd->x = rubyTentacleOtherCameraTrack->x;
                    otherEnd->y = rubyTentacleOtherCameraTrack->y;
                    otherEnd->z = rubyTentacleOtherCameraTrack->z;
                }
                direction->x -= otherEnd->x;
                direction->y -= otherEnd->y;
                direction->z -= otherEnd->z;
                rubyTentacleCameraTrack->progressStep = (PsxSquareRoot0(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z) - rubyTentacleCameraTrack->progress) / rubyTentacleCameraTrack->framesLeft;
                break;
            case 4:
                rubyTentacleCameraTrack->framesLeft = ReadRubyTentacleCameraFrames((int *)((int)cameraTask + 12));
                direction->x = *cameraTask->script - rubyTentacleCameraTrack->x;
                cameraTask->script++;
                direction->y = *cameraTask->script - rubyTentacleCameraTrack->y;
                cameraTask->script++;
                direction->z = *cameraTask->script - rubyTentacleCameraTrack->z;
                cameraTask->script++;
                rubyTentacleCameraTrack->baseX = (direction->x - rubyTentacleCameraTrack->stepX * rubyTentacleCameraTrack->framesLeft) * 2 / (rubyTentacleCameraTrack->framesLeft * rubyTentacleCameraTrack->framesLeft);
                rubyTentacleCameraTrack->baseY = (direction->y - rubyTentacleCameraTrack->stepY * rubyTentacleCameraTrack->framesLeft) * 2 / (rubyTentacleCameraTrack->framesLeft * rubyTentacleCameraTrack->framesLeft);
                rubyTentacleCameraTrack->baseZ = (direction->z - rubyTentacleCameraTrack->stepZ * rubyTentacleCameraTrack->framesLeft) * 2 / (rubyTentacleCameraTrack->framesLeft * rubyTentacleCameraTrack->framesLeft);
                break;
            case 5:
                rubyTentacleCameraTrack->framesLeft = ReadRubyTentacleCameraFrames((int *)((int)cameraTask + 12));
                rubyTentacleCameraTrack->easing = *cameraTask->script;
                cameraTask->script++;
                rubyTentacleCameraTrack->progress = 0;
                rubyTentacleCameraTrack->progressStep = 0x1000 / rubyTentacleCameraTrack->framesLeft;
                rubyTentacleCameraTrack->baseX = rubyTentacleCameraTrack->x;
                rubyTentacleCameraTrack->baseY = rubyTentacleCameraTrack->y;
                rubyTentacleCameraTrack->baseZ = rubyTentacleCameraTrack->z;
                rubyTentacleCameraTrack->stepX = *cameraTask->script - rubyTentacleCameraTrack->x;
                cameraTask->script++;
                rubyTentacleCameraTrack->stepY = *cameraTask->script - rubyTentacleCameraTrack->y;
                cameraTask->script++;
                rubyTentacleCameraTrack->stepZ = *cameraTask->script - rubyTentacleCameraTrack->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(rubyTentacleCameraTrack->actor = *cameraTask->script++)) {
                    rubyTentacleCameraTrack->actor = cameraTask->actorOrPage;
                }
                rubyTentacleCameraTrack->bone = *cameraTask->script;
                cameraTask->script++;
                GetRubyTentacleScenePlace(rubyTentacleCameraTrack->actor, rubyTentacleCameraTrack->bone, (RubyTentacleSceneMatrix *)cameraTask->parentMatrix, (PointWork *)direction);
                rubyTentacleCameraTrack->x -= direction->x;
                rubyTentacleCameraTrack->y -= direction->y;
                rubyTentacleCameraTrack->z -= direction->z;
                break;
            case 7:
                GetRubyTentacleScenePlace(rubyTentacleCameraTrack->actor, rubyTentacleCameraTrack->bone, (RubyTentacleSceneMatrix *)cameraTask->parentMatrix, (PointWork *)direction);
                rubyTentacleCameraTrack->x += direction->x;
                rubyTentacleCameraTrack->y += direction->y;
                rubyTentacleCameraTrack->z += direction->z;
                rubyTentacleCameraTrack->actor = 0xffff;
                break;
            case 9:
                rubyTentacleCameraTrack->framesLeft = ReadRubyTentacleCameraFrames((int *)((int)cameraTask + 12));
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
        rubyTentacleCameraTrack = (RubyTentacleCameraTrack *)&rubyTentacleCameraEyeCommand;
        rubyTentacleOtherCameraTrack = (RubyTentacleCameraTrack *)&rubyTentacleCameraTargetCommand;
        for (trackIndex = 0; trackIndex < 2; trackIndex++) {
            switch ((u32)rubyTentacleCameraTrack->command) {
            case 0:
                break;
            case 4:
                rubyTentacleCameraTrack->stepX += rubyTentacleCameraTrack->baseX;
                rubyTentacleCameraTrack->stepY += rubyTentacleCameraTrack->baseY;
                rubyTentacleCameraTrack->stepZ += rubyTentacleCameraTrack->baseZ;
            case 2:
                rubyTentacleCameraTrack->x += rubyTentacleCameraTrack->stepX;
                rubyTentacleCameraTrack->y += rubyTentacleCameraTrack->stepY;
                rubyTentacleCameraTrack->z += rubyTentacleCameraTrack->stepZ;
                break;
            case 3:
                rubyTentacleCameraTrack->baseX += rubyTentacleCameraTrack->stepX;
                rubyTentacleCameraTrack->baseY += rubyTentacleCameraTrack->stepY;
                rubyTentacleCameraTrack->baseZ += rubyTentacleCameraTrack->stepZ;
                rubyTentacleCameraTrack->progress += rubyTentacleCameraTrack->progressStep;
                *(int *)turned = rubyTentacleOtherCameraTrack->x - rubyTentacleCameraTrack->baseX;
                *(int *)((char *)turned + 4) = rubyTentacleOtherCameraTrack->y - rubyTentacleCameraTrack->baseY;
                *(int *)((char *)turned + 8) = rubyTentacleOtherCameraTrack->z - rubyTentacleCameraTrack->baseZ;
                PsxVectorNormalS((EffectScratchWork *)turned, direction);
                rubyTentacleCameraTrack->x = rubyTentacleOtherCameraTrack->x - (direction->x * rubyTentacleCameraTrack->progress >> 12);
                rubyTentacleCameraTrack->y = rubyTentacleOtherCameraTrack->y - (direction->y * rubyTentacleCameraTrack->progress >> 12);
                rubyTentacleCameraTrack->z = rubyTentacleOtherCameraTrack->z - (direction->z * rubyTentacleCameraTrack->progress >> 12);
                break;
            case 5:
                rubyTentacleCameraTrack->progress += rubyTentacleCameraTrack->progressStep;
                progress = rubyTentacleCameraTrack->progress;
                progress = EaseRubyTentacleProgress(progress, rubyTentacleCameraTrack->easing);
                rubyTentacleCameraTrack->x = rubyTentacleCameraTrack->baseX + (rubyTentacleCameraTrack->stepX * progress >> 12);
                rubyTentacleCameraTrack->y = rubyTentacleCameraTrack->baseY + (rubyTentacleCameraTrack->stepY * progress >> 12);
                rubyTentacleCameraTrack->z = rubyTentacleCameraTrack->baseZ + (rubyTentacleCameraTrack->stepZ * progress >> 12);
            }
            rubyTentacleCameraTrack->framesLeft--;
            rubyTentacleCameraTrack = (RubyTentacleCameraTrack *)&rubyTentacleCameraTargetCommand;
            rubyTentacleOtherCameraTrack = (RubyTentacleCameraTrack *)&rubyTentacleCameraEyeCommand;
        }
    }
    if (cameraTask->parentMatrix) {
        if (rubyTentacleCameraEyeCommand != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (rubyTentacleCameraEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&rubyTentacleCameraEyeX, (EffectScratchWork *)turned, &flag);
            } else {
                GetRubyTentacleScenePlace(rubyTentacleCameraEyeActor, rubyTentacleCameraEyeBone, (RubyTentacleSceneMatrix *)cameraTask->parentMatrix, (PointWork *)direction);
                direction->x += rubyTentacleCameraEyeX;
                direction->y += rubyTentacleCameraEyeY;
                direction->z += rubyTentacleCameraEyeZ;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                PsxRotTrans(direction, (EffectScratchWork *)turned, &flag);
            }
            cameraEyeX = turned->corner0X;
            cameraEyeY = turned->corner0Z;
            cameraEyeZ = turned->corner1X;
        }
        if (rubyTentacleCameraTargetCommand != 9) {
            if (rubyTentacleCameraTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&rubyTentacleCameraTargetX, (EffectScratchWork *)turned, &flag);
            } else {
                GetRubyTentacleScenePlace(rubyTentacleCameraTargetActor, rubyTentacleCameraTargetBone, (RubyTentacleSceneMatrix *)cameraTask->parentMatrix, (PointWork *)direction);
                direction->x += rubyTentacleCameraTargetX;
                direction->y += rubyTentacleCameraTargetY;
                direction->z += rubyTentacleCameraTargetZ;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
                PsxRotTrans(direction, (EffectScratchWork *)turned, &flag);
            }
            cameraTargetX = turned->corner0X;
            cameraTargetY = turned->corner0Z;
            cameraTargetZ = turned->corner1X;
        }
    } else {
        if (rubyTentacleCameraEyeCommand != 9) {
            *(int *)&cameraEyeX = rubyTentacleCameraEyeX;
            *(int *)&cameraEyeZ = rubyTentacleCameraEyeZ;
        }
        if (rubyTentacleCameraTargetCommand != 9) {
            *(int *)&cameraTargetX = rubyTentacleCameraTargetX;
            *(int *)&cameraTargetZ = rubyTentacleCameraTargetZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script of the coming of Ruby WEAPON's
 *      tentacles.
 * HOW: A word below 0 is not the number itself but picks one of the values kept for the script.
 *      Nothing sets those values.
 * Entry: the address of the script pointer, which moves on by one word.
 * Exit: the number of frames. */
/* @implements 0x0044B6F4 ff7 ReadRubyTentacleCameraFrames */
s16 ReadRubyTentacleCameraFrames(int *scriptPointer)
{
    int frames;

    frames = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (frames < 0) {
        frames = rubyTentacleCameraScriptValues[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress so that a movement of the coming of Ruby WEAPON's
 *      tentacles ends or starts softly.
 * HOW: Puts the progress through a quarter of a sine as often as the high byte of the strength
 *      says, and mixes the result with the even progress by the low byte. Above 0 the movement
 *      slows down at its end, below 0 it starts slowly. With strength 0 the part comes back as
 *      it is.
 * Entry: the progress, 0x1000 being the whole; the strength.
 * Exit: the new progress. */
/* @implements 0x0044B72E ff7 EaseRubyTentacleProgress */
int EaseRubyTentacleProgress(int progress, int strength)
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

/* WHAT IT DOES: Gives the place of an actor, or of one of its bones, as seen from the
 *      tentacles' scene.
 * HOW: Takes off the place of the scene and turns the rest back by the scene's matrix. The
 *      shift of the matrix is read as short words.
 * Entry: the actor, the bone or -1 for the actor's own place, the matrix of the scene, the
 *        vector for the result.
 * Exit: nothing; the vector is set. */
/* @implements 0x0044B81A ff7 GetRubyTentacleScenePlace */
void GetRubyTentacleScenePlace(int actor, int bone, RubyTentacleSceneMatrix *sceneMatrix, PointWork *place)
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

/* WHAT IT DOES: Task that leads the coming of the tentacles: it starts every part of the scene
 *      at its time.
 * HOW: Frame 0: the ground of the stage is copied into textures. Frame 1: the camera shakes and
 *      smoke rises at the two places. Frame 11: the ground bulges. Frame 39: actors 5 and 6
 *      shoot up. Frame 84: the camera goes to its first fixed place, and textures and model
 *      file are freed. It stands still while the battle is paused. The part in if (0) is left
 *      out by the compiler: it would show the copied ground on the screen for testing.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the parts of the scene are started. */
/* @implements 0x0044B8E5 ff7 LeadRubyTentacleRise */
void LeadRubyTentacleRise(void)
{
    int testHeight;
    int testTopHeld;
    int testY;
    int testX;
    int thisTestLeft;
    int ownTestCorner;
    int testColour;
    int curTestWidth;
    EffectTask *mySmoke;
    EffectTask *theScene;
    int time;

    theScene = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&rubyTentacleSceneMatrix, (PsxMatrixNode *)rubyTentacleToCamera);
    if (battlePaused) {
        return;
    }
    if (0) {
        testX = rubyTentacleTestStep % 512;
        rubyTentacleTestStep++;
        testY = 100;
        curTestWidth = 256;
        testHeight = 256;
        ownTestCorner = 0;
        thisTestLeft = 0;
        testTopHeld = 0;
        testColour = -1;
        if (GetEffectTexture(rubyTentacleQuadTexture)) {
            AddFlatTexturedRect(testX, testY, curTestWidth, testHeight, ownTestCorner, thisTestLeft, testTopHeld, 0x3f800000, testColour, 0, GetEffectTexture(rubyTentacleQuadTexture));
        }
    }
    time = theScene->frame;
    if (time < 1) {
        if (!time) {
            ViewRubyTentacleGround();
        }
    } else {
        time--;
        if (time < 10) {
            if (!time) {
                ShakeRubyTentacleCamera(50, 0, 10, 0);
                mySmoke = &effectTasks[StartEffectTask((int)SmokeRubyTentacleRiseTask)];
                mySmoke->x = 0x9c4;
                mySmoke->z = 0xf254;
                mySmoke = &effectTasks[StartEffectTask((int)SmokeRubyTentacleRiseTask)];
                mySmoke->x = 0xf63c;
                mySmoke->z = 0xf254;
                PlayEffectSound(32, 64, 332);
            }
        } else {
            time -= 10;
            if (time < 28) {
                if (!time) {
                    mySmoke = &effectTasks[StartEffectTask((int)BulgeRubyTentacleGroundTask)];
                    ShakeRubyTentacleCamera(20, 0, 28, 15);
                }
            } else {
                time -= 28;
                if (time < 15) {
                    if (!time) {
                        ForEachTarget(96, 0, 0, (int)RaiseRubyTentacle);
                        PlayEffectSound(32, 64, 338);
                    }
                } else {
                    time -= 15;
                    if (time < 30) {
                    } else {
                        theScene->state = 0xffff;
                        cinematicEffectActive = 0;
                        fixedCameraNumber = 1;
                        if (rubyTentacleTriangleTexture >= 0) {
                            ReleaseEffectTexture(rubyTentacleTriangleTexture);
                            rubyTentacleTriangleTexture = -1;
                        }
                        if (rubyTentacleQuadTexture >= 0) {
                            ReleaseEffectTexture(rubyTentacleQuadTexture);
                            rubyTentacleQuadTexture = -1;
                        }
                        FreeMemory(rubyTentacleMeshes, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 838);
                        FreeMemory((int)rubyTentacleFile, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 839);
                        rubyTentacleMeshes = 0;
                        rubyTentacleFile = 0;
                        return;
                    }
                }
            }
        }
    }
    theScene->frame++;
}

/* WHAT IT DOES: Starts a shaking of the camera in the tentacles' scenes.
 * HOW: Starts a task and gives it the four values.
 * Entry: the strength, the frames it grows, the frames it stays, the frames it dies down.
 * Exit: nothing; the task is running. */
/* @implements 0x0044BBDE ff7 ShakeRubyTentacleCamera */
void ShakeRubyTentacleCamera(s16 strength, s16 growFrames, s16 holdFrames, s16 fadeFrames)
{
    EffectTask *shake;

    shake = &effectTasks[StartEffectTask((int)ShakeRubyTentacleCameraTask)];
    shake->x = strength;
    shake->y = growFrames;
    shake->z = holdFrames;
    shake->valueA = fadeFrames;
}

/* WHAT IT DOES: Task that shakes the camera up and down.
 * HOW: The strength grows evenly, stays and dies down evenly. The offset of the camera is plus
 *      the strength in odd frames and minus in even ones, and 0 at the end.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the offset of the camera is set. */
/* @implements 0x0044BC2D ff7 ShakeRubyTentacleCameraTask */
void ShakeRubyTentacleCameraTask(void)
{
    int theProgress;
    EffectTask *shake;
    int time;
    int strengthNow;

    shake = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        time = shake->frame;
        if (time < shake->y) {
            theProgress = (time << 12) / shake->y;
            strengthNow = shake->x * theProgress >> 12;
        } else {
            time -= shake->y;
            if (time < shake->z) {
                strengthNow = shake->x;
            } else {
                time -= shake->z;
                if (time < shake->valueA) {
                    theProgress = (time << 12) / shake->valueA;
                    strengthNow = shake->x * (0x1000 - theProgress) >> 12;
                } else {
                    shake->state = 0xffff;
                    cameraShakeY = 0;
                    return;
                }
            }
        }
        cameraShakeY = shake->frame & 1 ? strengthNow : -strengthNow;
        shake->frame++;
    }
}

/* WHAT IT DOES: Sets the view for the picture of the ground from above that is laid on the
 *      bulging ground.
 * HOW: Copies a part of the screen of 64 by 128 pixels, or 128 by 255 in the high resolution.
 *      The view is moved by the scene's place along z, whose sign depends on the turn of the
 *      scene.
 * Entry: nothing.
 * Exit: nothing; the copy is asked for. */
/* @implements 0x0044BD56 ff7 ViewRubyTentacleGround */
void ViewRubyTentacleGround(void)
{
    int view[8];

    if (battleResolutionMode != 2) {
        rubyTentacleCopyLeft = battleViewX;
        rubyTentacleCopyTop = battleViewY;
        rubyTentacleCopyWidth = 64;
        rubyTentacleCopyHeight = 128;
    } else {
        rubyTentacleCopyLeft = battleViewX;
        rubyTentacleCopyTop = battleViewY;
        rubyTentacleCopyWidth = 128;
        rubyTentacleCopyHeight = 255;
    }
    rubyTentacleViewScaleZ = rubyTentacleSceneMatrix;
    rubyTentacleViewScaleX = rubyTentacleViewScaleZ;
    if (*(s16 *)&rubyTentacleSceneTurnY) {
        rubyTentacleViewZ = rubyTentacleSceneZ;
    } else {
        rubyTentacleViewZ = -rubyTentacleSceneZ;
    }
    PsxCompMatrix((PsxMatrix *)rubyTentacleDownView, (char *)&rubyTentacleViewScaleX, (PsxMatrixNode *)view);
    CopyRubyTentacleGround((PsxTurnMatrix *)view, (PsxShortVector *)&rubyTentacleCopyLeft);
}

/* WHAT IT DOES: Asks for two textures with the ground of the stage as seen from above.
 * HOW: Draws the second part of the stage into two texture places, one for triangles and one
 *      for quads. The first keep kind that is set is replaced at once.
 * Entry: the matrix of the view, the part of the screen to copy.
 * Exit: nothing; the numbers of the textures are noted. */
/* @implements 0x0044BE2D ff7 CopyRubyTentacleGround */
void CopyRubyTentacleGround(PsxTurnMatrix *viewMatrix, PsxShortVector *copyArea)
{
    int theStage;
    PictureCopyRequest *request;

    PsxSetRotMatrix(viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    if (battleResources && *(int *)battleResources) {
        theStage = *(int *)battleResources;
        request = TakeEffectTexture();
        if (request) {
            request->source = 1;
            request->model = GetStagePart(1, theStage);
            PsxMatrixToTransposedFloat(viewMatrix, (Matrix4 *)((int)request + 136));
            request->colourKeyOn = 0;
            request->textureKind = 4;
            request->blendKind = 1;
            request->blendKind = 4;
            request->left = copyArea->x;
            request->top = copyArea->y;
            request->width = copyArea->z;
            request->height = copyArea->height;
            request->stepX = 1;
            request->stepY = 1;
            rubyTentacleTriangleTexture = request->slot;
        }
        request = TakeEffectTexture();
        if (request) {
            request->source = 1;
            request->model = GetStagePart(1, theStage);
            PsxMatrixToTransposedFloat(viewMatrix, (Matrix4 *)((int)request + 136));
            request->colourKeyOn = 0;
            request->textureKind = 12;
            request->blendKind = 1;
            request->blendKind = 4;
            request->left = copyArea->x;
            request->top = copyArea->y;
            request->width = copyArea->z;
            request->height = copyArea->height;
            request->stepX = 1;
            request->stepY = 1;
            rubyTentacleQuadTexture = request->slot;
        }
    }
}

/* WHAT IT DOES: Task that draws the ground as it bulges where the two tentacles will break
 *      through.
 * HOW: For 28 frames the corners go through seven shapes, four frames for each, and come out of
 *      a grey fade while smoke rises from them; then the last shape stays for 45 frames. The
 *      mesh is drawn twice, once on each side of the middle, the first one mirrored and turned
 *      the other way.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the ground is drawn. */
/* @implements 0x0044C035 ff7 BulgeRubyTentacleGroundTask */
void BulgeRubyTentacleGroundTask(void)
{
    s16 matrix;
    s16 theMatrixTurn[2];
    int notUsed;
    s16 matrixCornerUsed;
    int placeXY[2];
    int placeZ[2];
    int progress;
    EffectTask *taskNow;
    int time;
    int curStep;

    taskNow = &effectTasks[currentEffectTask];
    if (!battlePaused) {
        time = taskNow->frame;
        if (time < 28) {
            progress = (time << 12) / 28;
            curStep = time % 4;
            if (!curStep) {
                StartRubyTentacleShape((int *)rubyTentacleGroundMesh, (RubyTentacleShapeCorner *)rubyTentacleShapes[time / 4], (RubyTentacleShapeDifference *)rubyTentacleDifferences);
            }
            MixRubyTentacleShape((int *)rubyTentacleGroundMesh, (RubyTentacleShapeCorner *)rubyTentacleShapes[time / 4], (RubyTentacleShapeDifference *)rubyTentacleDifferences, (curStep + 1 << 12) / 4);
            rubyTentacleGroundFade = 0x1000 - progress;
            SmokeRubyTentacleGround();
        } else {
            time -= 28;
            if (time < 45) {
                rubyTentacleGroundFade = 0;
            } else {
                taskNow->state = 0xffff;
                return;
            }
        }
        taskNow->frame++;
    }
    PsxSetFarColour(128, 128, 128);
    rubyTentacleGroundTurnY = 128;
    PsxRotMatrixYXZ((EffectScratchVector *)&rubyTentacleGroundTurnX, (PsxMatrix *)&matrix);
    PsxScaleMatrix((PsxMatrix *)&matrix, (ScaleWork *)rubyTentacleGroundScale);
    *(int *)((char *)placeXY + 2) = -1000;
    *(int *)((char *)placeXY + 6) = 0;
    *(int *)((char *)placeZ + 2) = 0;
    PsxCompMatrix((PsxMatrix *)rubyTentacleToCamera, (char *)&matrix, (PsxMatrixNode *)&matrix);
    matrix = -matrix;
    theMatrixTurn[1] = -theMatrixTurn[1];
    matrixCornerUsed = -matrixCornerUsed;
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    rubyTentacleGroundFlags |= 1;
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 4, (int)GetEffectTexture(rubyTentacleTriangleTexture));
    SetPrimitiveSprite(9, 1, (int)GetEffectTexture(rubyTentacleTriangleTexture));
    SetPrimitiveSprite(11, 4, (int)GetEffectTexture(rubyTentacleQuadTexture));
    SetPrimitiveSprite(11, 1, (int)GetEffectTexture(rubyTentacleQuadTexture));
    battlePacketPointer = (PsxTexturedPacket *)DrawRubyTentacleGround((RubyTentacleGroundRequest *)rubyTentacleGroundRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    rubyTentacleGroundTurnY = 0xff80;
    PsxRotMatrixYXZ((EffectScratchVector *)&rubyTentacleGroundTurnX, (PsxMatrix *)&matrix);
    PsxScaleMatrix((PsxMatrix *)&matrix, (ScaleWork *)rubyTentacleGroundScale);
    *(int *)((char *)placeXY + 2) = 1000;
    *(int *)((char *)placeXY + 6) = 0;
    *(int *)((char *)placeZ + 2) = 0;
    PsxCompMatrix((PsxMatrix *)rubyTentacleToCamera, (char *)&matrix, (PsxMatrixNode *)&matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    rubyTentacleGroundFlags &= ~0x1;
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 4, (int)GetEffectTexture(rubyTentacleTriangleTexture));
    SetPrimitiveSprite(9, 1, (int)GetEffectTexture(rubyTentacleTriangleTexture));
    SetPrimitiveSprite(11, 4, (int)GetEffectTexture(rubyTentacleQuadTexture));
    SetPrimitiveSprite(11, 1, (int)GetEffectTexture(rubyTentacleQuadTexture));
    battlePacketPointer = (PsxTexturedPacket *)DrawMirroredRubyTentacleGround((RubyTentacleGroundRequest *)rubyTentacleGroundRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
}

/* WHAT IT DOES: Draws the bulging ground's mesh with the copied ground on it.
 * HOW: The mesh holds four lists: textured triangles, textured quads, shaded triangles and
 *      shaded quads. The corners of the next face are read ahead. In the low resolutions the
 *      texture places are halved. The fade brings the colours nearer to the far colour. A
 *      textured triangle without a shade of its own takes a shade that is not set yet.
 * Entry: the request, three values that are not used.
 * Exit: the buffer of the last packet. */
/* @implements 0x0044C3A9 ff7 DrawRubyTentacleGround */
PsxShadedQuad *DrawRubyTentacleGround(RubyTentacleGroundRequest *request, int depthTable, int depthShift, int packets)
{
    int theDepth;
    PsxTexturedQuad *quadPacket;
    int notUsed;
    PsxTexturedQuad *trianglePacketHere;
    int i;
    RubyTentacleGroundFace *thisFace;
    PsxShadedQuad *shaded_quad_at;
    int thisFlag;
    int facing;
    PsxShadedQuad *shadedTriangle;
    int shadeHere[2];
    int count;
    TracedPoint *corner2;
    int corners;
    s16 pageNow;
    TracedPoint *theCorner1;
    int unusedNow;
    ScratchCorners *corner0;

    corners = (int)request->mesh + 4;
    thisFace = (RubyTentacleGroundFace *)(corners + *request->mesh);
    trianglePacketHere = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = thisFace->corner0;
    *(int *)&thisFace += 2;
    pageNow = thisFace->corner0 & 0x19f | request->texturePage;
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
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing > 0) {
                trianglePacketHere->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                *(int *)((char *)trianglePacketHere + 12) = thisFace->uv0OrColour0;
                *(s16 *)((char *)trianglePacketHere + 20) = thisFace->uv1OrColour1;
                *(s16 *)((char *)trianglePacketHere + 28) = *(s16 *)((char *)thisFace + 14);
                trianglePacketHere->texturePage = pageNow;
                if (battleResolutionMode != 2) {
                    trianglePacketHere->u0 >>= 1;
                    trianglePacketHere->v0 >>= 1;
                    trianglePacketHere->u1 >>= 1;
                    trianglePacketHere->v1 >>= 1;
                    trianglePacketHere->u2 >>= 1;
                    trianglePacketHere->v2 >>= 1;
                }
                if (request->flags & 0x80) {
                    shadeHere[0] = thisFace->corner3OrShade & 0xff;
                    shadeHere[0] = shadeHere[0] << 16 | 0x24000000 | shadeHere[0] * 256 | shadeHere[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)shadeHere, request->fade, (ColourBytes *)((int)trianglePacketHere + 4));
                        *(u8 *)((char *)trianglePacketHere + 7) = 36;
                    } else {
                        trianglePacketHere->colour = shadeHere[0];
                    }
                } else {
                    trianglePacketHere->colour = shadeHere[0] << 16 | 0x24000000 | shadeHere[0] * 256 | shadeHere[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)trianglePacketHere + 7) |= 2;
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
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(corners + thisFace->corner3OrShade));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                quadPacket->tag = 0x9000000;
                *(int *)((char *)quadPacket + 12) = thisFace->uv0OrColour0;
                *(s16 *)((char *)quadPacket + 20) = thisFace->uv1OrColour1;
                *(s16 *)((char *)quadPacket + 28) = *(s16 *)((char *)thisFace + 14);
                *(s16 *)((char *)quadPacket + 36) = thisFace->uv3OrColour2;
                quadPacket->texturePage = pageNow;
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
                    shadeHere[0] = *(s16 *)((char *)thisFace + 18) & 0xff;
                    shadeHere[0] = shadeHere[0] << 16 | 0x2c000000 | shadeHere[0] * 256 | shadeHere[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)shadeHere, request->fade, (ColourBytes *)((int)quadPacket + 4));
                        *(u8 *)((char *)quadPacket + 7) = 44;
                    } else {
                        quadPacket->colour = shadeHere[0];
                    }
                } else {
                    shadeHere[0] = request->fade & 0xff;
                    quadPacket->colour = shadeHere[0] << 16 | 0x2c000000 | shadeHere[0] * 256 | shadeHere[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)quadPacket + 7) |= 2;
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
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)thisFace + 8), (ColourBytes *)((int)thisFace + 12), (ColourBytes *)((int)thisFace + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                } else {
                    shadedTriangle->colour0 = thisFace->uv0OrColour0;
                    shadedTriangle->colour1 = thisFace->uv1OrColour1;
                    shadedTriangle->colour2 = thisFace->uv3OrColour2;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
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
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(corners + thisFace->corner3OrShade));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                shaded_quad_at->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)thisFace + 8), (ColourBytes *)((int)thisFace + 12), (ColourBytes *)((int)thisFace + 16), request->fade, (ColourBytes *)((int)shaded_quad_at + 4), (ColourBytes *)((int)shaded_quad_at + 12), (ColourBytes *)((int)shaded_quad_at + 20));
                    PsxDpqColour((ColourBytes *)((int)thisFace + 20), request->fade, (ColourBytes *)((int)shaded_quad_at + 28));
                } else {
                    shaded_quad_at->colour0 = thisFace->uv0OrColour0;
                    shaded_quad_at->colour1 = thisFace->uv1OrColour1;
                    shaded_quad_at->colour2 = thisFace->uv3OrColour2;
                    shaded_quad_at->colour3 = *(int *)((char *)thisFace + 20);
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shaded_quad_at + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shaded_quad_at);
            }
        }
        *(int *)&thisFace += 24;
    }
    return shaded_quad_at;
}

/* WHAT IT DOES: Draws the bulging ground's mesh with the copied ground upside down on it, for
 *      the second place.
 * HOW: The same as DrawRubyTentacleGround, but the rows of the texture are counted from the
 *      other end (254 less the row).
 * Entry: the request, three values that are not used.
 * Exit: the buffer of the last packet. */
/* @implements 0x0044CC8B ff7 DrawMirroredRubyTentacleGround */
PsxShadedQuad *DrawMirroredRubyTentacleGround(RubyTentacleGroundRequest *request, int depthTable, int depthShift, int packets)
{
    int theDepth;
    PsxTexturedQuad *quadPacket;
    int notUsed;
    PsxTexturedQuad *trianglePacketHere;
    int i;
    MirroredTentacleGroundFace *thisFace;
    PsxShadedQuad *shaded_quad_at;
    int thisFlag;
    int facing;
    PsxShadedQuad *shadedTriangle;
    int shadeHere[2];
    int count;
    TracedPoint *corner2;
    int corners;
    s16 pageNow;
    TracedPoint *theCorner1;
    int unusedNow;
    ScratchCorners *corner0;

    corners = (int)request->mesh + 4;
    thisFace = (MirroredTentacleGroundFace *)(corners + *request->mesh);
    trianglePacketHere = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = thisFace->corner0;
    *(int *)&thisFace += 2;
    pageNow = thisFace->corner0 & 0x19f | request->texturePage;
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
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing > 0) {
                trianglePacketHere->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                *(int *)((char *)trianglePacketHere + 12) = thisFace->uv0OrColour0;
                *(s16 *)((char *)trianglePacketHere + 20) = thisFace->uv1OrColour1;
                *(s16 *)((char *)trianglePacketHere + 28) = *(s16 *)((char *)thisFace + 14);
                trianglePacketHere->texturePage = pageNow;
                trianglePacketHere->v0 = 254 - trianglePacketHere->v0;
                trianglePacketHere->v1 = 254 - trianglePacketHere->v1;
                trianglePacketHere->v2 = 254 - trianglePacketHere->v2;
                if (battleResolutionMode != 2) {
                    trianglePacketHere->u0 >>= 1;
                    trianglePacketHere->v0 >>= 1;
                    trianglePacketHere->u1 >>= 1;
                    trianglePacketHere->v1 >>= 1;
                    trianglePacketHere->u2 >>= 1;
                    trianglePacketHere->v2 >>= 1;
                }
                if (request->flags & 0x80) {
                    shadeHere[0] = thisFace->corner3OrShade & 0xff;
                    shadeHere[0] = shadeHere[0] << 16 | 0x24000000 | shadeHere[0] * 256 | shadeHere[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)shadeHere, request->fade, (ColourBytes *)((int)trianglePacketHere + 4));
                        *(u8 *)((char *)trianglePacketHere + 7) = 36;
                    } else {
                        trianglePacketHere->colour = shadeHere[0];
                    }
                } else {
                    trianglePacketHere->colour = shadeHere[0] << 16 | 0x24000000 | shadeHere[0] * 256 | shadeHere[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)trianglePacketHere + 7) |= 2;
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
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(corners + thisFace->corner3OrShade));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                quadPacket->tag = 0x9000000;
                *(int *)((char *)quadPacket + 12) = thisFace->uv0OrColour0;
                *(s16 *)((char *)quadPacket + 20) = thisFace->uv1OrColour1;
                *(s16 *)((char *)quadPacket + 28) = *(s16 *)((char *)thisFace + 14);
                *(s16 *)((char *)quadPacket + 36) = thisFace->uv3OrColour2;
                quadPacket->texturePage = pageNow;
                quadPacket->v0 = 254 - quadPacket->v0;
                quadPacket->v1 = 254 - quadPacket->v1;
                quadPacket->v2 = 254 - quadPacket->v2;
                quadPacket->v3 = 254 - quadPacket->v3;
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
                    shadeHere[0] = *(s16 *)((char *)thisFace + 18) & 0xff;
                    shadeHere[0] = shadeHere[0] << 16 | 0x2c000000 | shadeHere[0] * 256 | shadeHere[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)shadeHere, request->fade, (ColourBytes *)((int)quadPacket + 4));
                        *(u8 *)((char *)quadPacket + 7) = 44;
                    } else {
                        quadPacket->colour = shadeHere[0];
                    }
                } else {
                    shadeHere[0] = request->fade & 0xff;
                    quadPacket->colour = shadeHere[0] << 16 | 0x2c000000 | shadeHere[0] * 256 | shadeHere[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)quadPacket + 7) |= 2;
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
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)thisFace + 8), (ColourBytes *)((int)thisFace + 12), (ColourBytes *)((int)thisFace + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                } else {
                    shadedTriangle->colour0 = thisFace->uv0OrColour0;
                    shadedTriangle->colour1 = thisFace->uv1OrColour1;
                    shadedTriangle->colour2 = thisFace->uv3OrColour2;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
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
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(corners + thisFace->corner3OrShade));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                shaded_quad_at->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)thisFace + 8), (ColourBytes *)((int)thisFace + 12), (ColourBytes *)((int)thisFace + 16), request->fade, (ColourBytes *)((int)shaded_quad_at + 4), (ColourBytes *)((int)shaded_quad_at + 12), (ColourBytes *)((int)shaded_quad_at + 20));
                    PsxDpqColour((ColourBytes *)((int)thisFace + 20), request->fade, (ColourBytes *)((int)shaded_quad_at + 28));
                } else {
                    shaded_quad_at->colour0 = thisFace->uv0OrColour0;
                    shaded_quad_at->colour1 = thisFace->uv1OrColour1;
                    shaded_quad_at->colour2 = thisFace->uv3OrColour2;
                    shaded_quad_at->colour3 = *(int *)((char *)thisFace + 20);
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shaded_quad_at + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shaded_quad_at);
            }
        }
        *(int *)&thisFace += 24;
    }
    return shaded_quad_at;
}

/* WHAT IT DOES: Notes how far the corners of the ground are from the next shape.
 * HOW: Takes the shape off the present place of each corner.
 * Entry: the mesh, the shape to change to, the list for the differences.
 * Exit: nothing; the differences are set. */
/* @implements 0x0044D5FE ff7 StartRubyTentacleShape */
void StartRubyTentacleShape(int *mesh, RubyTentacleShapeCorner *shape, RubyTentacleShapeDifference *difference)
{
    int index;
    int cornerCount;
    RubyTentacleGroundCorner *corner;

    cornerCount = *mesh / 8;
    corner = (RubyTentacleGroundCorner *)((int)mesh + 4);
    for (index = 0; index < cornerCount; index++) {
        difference->x = corner->x - shape->x;
        difference->y = corner->y - shape->y;
        difference->z = corner->z - shape->z;
        corner++;
        shape++;
        difference++;
    }
}

/* WHAT IT DOES: Moves the corners of the ground part of the way to the next shape.
 * HOW: Adds to the shape the part of the noted difference that is still left.
 * Entry: the mesh, the shape, the differences, the part of the way that is done (0x1000 is
 *        all).
 * Exit: nothing; the corners of the mesh are set. */
/* @implements 0x0044D69B ff7 MixRubyTentacleShape */
void MixRubyTentacleShape(int *mesh, RubyTentacleShapeCorner *shape, RubyTentacleShapeDifference *difference, int part)
{
    int index;
    int cornerCount;
    MovedTentacleGroundCorner *corner;

    cornerCount = *mesh / 8;
    corner = (MovedTentacleGroundCorner *)((int)mesh + 4);
    part = 0x1000 - part;
    for (index = 0; index < cornerCount; index++) {
        corner->x = shape->x + (difference->x * part >> 12);
        corner->y = shape->y + (difference->y * part >> 12);
        corner->z = shape->z + (difference->z * part >> 12);
        corner++;
        shape++;
        difference++;
    }
}

/* WHAT IT DOES: Lets smoke rise from the parts of the ground that are going up.
 * HOW: Three puffs a frame. For each it looks from a random corner on for one that rises to the
 *      next shape. Every second puff goes to the mirrored place. The branches of if (0) are
 *      left out by the compiler; they hold fixed values in place of the random ones.
 * Entry: nothing.
 * Exit: nothing; the tasks of the puffs are started. */
/* @implements 0x0044D75B ff7 SmokeRubyTentacleGround */
void SmokeRubyTentacleGround(void)
{
    int theSize;
    int firstCorner;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    s16 turned;
    s16 turnedYHere;
    s16 turned_z_var;
    int unused;
    int corner;
    EffectTask *puff;
    int theI;
    int transformFlag;
    int ownCorners;

    ownCorners = (int)rubyTentacleGroundCorners;
    PsxRotMatrix((EffectScratchVector *)rubyTentacleSmokeAngles, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)rubyTentacleSmokeScale);
    *(int *)((char *)placeXY + 2) = 1000;
    *(int *)((char *)placeXY + 6) = 0;
    *(int *)((char *)placeZ + 2) = 0;
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    rubyTentacleGroundDebt += 768;
    while (rubyTentacleGroundDebt >= 256) {
        firstCorner = rand() % 341;
        for (theI = 0; theI < 341; theI++) {
            corner = (firstCorner + theI) % 341;
            corner = (firstCorner + theI) % 341;
            if (rubyTentacleRiseAmounts[corner].height > 0) {
                puff = &effectTasks[StartEffectTask((int)DrawRubyTentacleSmokeTask)];
                PsxRotTrans((EffectScratchVector *)(corner * 8 + ownCorners), (EffectScratchWork *)&turned, &transformFlag);
                puff->x = turned;
                puff->y = turnedYHere;
                puff->z = turned_z_var;
                if (rubyTentacleOtherSide) {
                    puff->x = -puff->x;
                }
                rubyTentacleOtherSide ^= 1;
                if (0) {
                    theSize = 0x2000;
                } else {
                    theSize = rand() % 0x800 + 0x1800;
                }
                puff->stepX = theSize;
                break;
            }
        }
        rubyTentacleGroundDebt -= 256;
    }
}

/* WHAT IT DOES: Task that plays one puff of smoke in the tentacles' scenes.
 * HOW: Draws one frame of the sprite after the other with the size of the puff, until the last
 *      one.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the puff is drawn. */
/* @implements 0x0044D913 ff7 DrawRubyTentacleSmokeTask */
void DrawRubyTentacleSmokeTask(void)
{
    EffectTask *puff;

    puff = &effectTasks[currentEffectTask];
    rubyTentaclePuffAnimation = GetSecondOfSet(0, rubyTentacleDrawings);
    rubyTentaclePuffTexture = GetSpriteOfSet(0, rubyTentacleDrawings);
    DrawRubyTentacleSmoke((EffectScratchVector *)((int)puff + 4), puff->frame, puff->stepX);
    if (!battlePaused && rubyTentaclePuffAnimation) {
        puff->frame++;
        if (puff->frame == rubyTentaclePuffAnimation->kind->frameCount) {
            puff->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one frame of the smoke.
 * HOW: The picture faces the camera and is moved 1000 nearer to it.
 * Entry: the place, the frame, the size.
 * Exit: nothing; the frame is drawn. */
/* @implements 0x0044D9BB ff7 DrawRubyTentacleSmoke */
void DrawRubyTentacleSmoke(EffectScratchVector *place, int frame, int size)
{
    rubyTentacleSmokeAnimation = GetSecondOfSet(0, rubyTentacleDrawings);
    rubyTentacleSmokeTexture = GetSpriteOfSet(0, rubyTentacleDrawings);
    PlaceRubyTentacleSprite(place, size, -1000);
    rubyTentacleSmokeFrame = frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&rubyTentacleSmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
}

/* WHAT IT DOES: Sets the matrix for a picture of the tentacles' scenes that faces the camera.
 * HOW: Puts the size in the matrix, turns the point by the matrix from the scene to the camera
 *      and moves it along the line of sight by the given depth.
 * Entry: the point, the size (0x1000 is 1), the depth to add, 0 for none.
 * Exit: the address of the matrix, which is also set for the drawing. */
/* @implements 0x0044DA30 ff7 PlaceRubyTentacleSprite */
int PlaceRubyTentacleSprite(EffectScratchVector *point, s16 size, int depth)
{
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int unusedFlag;

    rubyTentacleSpriteScaleZ = size;
    rubyTentacleSpriteScaleY = rubyTentacleSpriteScaleZ;
    rubyTentacleSpriteScaleX = rubyTentacleSpriteScaleY;
    PsxSetRotMatrix((PsxTurnMatrix *)rubyTentacleToCamera);
    PsxSetTransMatrix((PsxMatrixNode *)rubyTentacleToCamera);
    PsxRotTrans(point, (EffectScratchWork *)&rubyTentacleSpriteX, &unusedFlag);
    if (depth) {
        PsxVectorNormal((EffectScratchWork *)&rubyTentacleSpriteX, (EffectScratchWork *)&directionX);
        rubyTentacleSpriteX += directionX * depth >> 12;
        rubyTentacleSpriteY += directionY * depth >> 12;
        rubyTentacleSpriteZ += oneSightZ * depth >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&rubyTentacleSpriteScaleX);
    PsxSetTransMatrix((PsxMatrixNode *)&rubyTentacleSpriteScaleX);
    return (int)&rubyTentacleSpriteScaleX;
}

/* WHAT IT DOES: Starts the task that raises one tentacle.
 * HOW: Is called once for each of actors 5 and 6. The slot of the actor goes in the state of
 *      the task.
 * Entry: the slot of the tentacle.
 * Exit: nothing; the task is running. */
/* @implements 0x0044DB0B ff7 RaiseRubyTentacle */
void RaiseRubyTentacle(s16 tentacle)
{
    s16 *taskState;

    taskState = (s16 *)(StartEffectTask((int)RaiseRubyTentacleTask) * 32 + (int)&effectTasks[0].state);
    *taskState = tentacle;
}

/* WHAT IT DOES: Task that lets one tentacle shoot out of the ground.
 * HOW: Puts the actor 5000 under the ground and raises it by 333 a frame for 14 frames; then it
 *      stands on the ground and is shown in the usual way. Until then the task draws it itself.
 *      One puff of smoke a frame rises round it.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tentacle is moved and drawn. */
/* @implements 0x0044DB38 ff7 RaiseRubyTentacleTask */
void RaiseRubyTentacleTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!battlePaused) {
        if (!task->frame) {
            battleActorStates[task->state].y = 0x1388;
            task->frame++;
            return;
        }
        if (task->frame < 15) {
            battleActorStates[task->state].y -= 333;
            if (task->frame == 14) {
                battleActorStates[task->state].displayFlags &= 0xfb;
                battleActorStates[task->state].y = 0;
            }
            rubyTentacleRiseDebt += 256;
            rubyTentacleRiseDebt = SmokeRoundRubyTentacle((RubyTentaclePlace *)(task->state * 0x1aec + (int)&battleActorStates[0].x), rubyTentacleRiseDebt);
        } else {
            task->state = 0xffff;
        }
        task->frame++;
    }
    battlePacketPointer = DrawRubyTentacle(task->state, battleOrderingTable + 112, 12, (PsxShadedQuad *)battlePacketPointer);
}

/* WHAT IT DOES: Draws a tentacle that is partly in the ground.
 * HOW: Draws each body part from the meshes of the model file, with the matrix of its bone.
 * Entry: the slot of the tentacle, two values that are passed on, the packet pointer.
 * Exit: the packet pointer. */
/* @implements 0x0044DC97 ff7 DrawRubyTentacle */
PsxTexturedPacket *DrawRubyTentacle(int tentacle, int depthTable, int depthShift, PsxShadedQuad *packets)
{
    ActorState *actor;
    int matrix[8];
    int part;
    int requestMesh;
    int requestFlagsHere;
    s16 requestFade[2];
    s16 pageAndPalette[2];

    actor = &battleActorStates[tentacle];
    for (part = 0; part < actor->partCount; part++) {
        if (*(int *)((char *)rubyTentacleMeshes + part * 4)) {
            GetActorBoneMatrix(tentacle, part + 1, (PsxTurnMatrix *)((int)actor + part * 52 + 372));
            MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)((int)actor + part * 52 + 372), (PsxTurnMatrix *)matrix);
            requestMesh = *(int *)((char *)rubyTentacleMeshes + part * 4);
            requestFlagsHere = 128;
            requestFade[0] = 0;
            requestFade[1] = 0;
            pageAndPalette[0] = 32;
            pageAndPalette[1] = actor->slotOffset;
            packets = DrawRubyTentaclePart((RubyTentaclePartRequest *)&requestMesh, depthTable, depthShift, (int)packets, (PsxTurnMatrix *)matrix, (PsxTurnMatrix *)battleCameraMatrix);
        }
    }
    return (PsxTexturedPacket *)packets;
}

/* WHAT IT DOES: Draws one body part of a tentacle, cut off at the ground.
 * HOW: Turns all corners into the battle first, and sets every corner that is under the ground
 *      to the height of the ground. Then draws the shaded triangles and the shaded quads; the
 *      lists of textured faces are taken for empty. There is room for about 1000 corners less
 *      two.
 * Entry: the request with the mesh, three values that are not used, the matrix from the part to
 *        the battle, the matrix of the camera.
 * Exit: the buffer of the last packet. */
/* @implements 0x0044DD8C ff7 DrawRubyTentaclePart */
PsxShadedQuad *DrawRubyTentaclePart(RubyTentaclePartRequest *request, int depthTable, int depthShift, int packets, PsxTurnMatrix *partMatrix, PsxTurnMatrix *cameraMatrix)
{
    int theDepth[4];
    int cornerSpace[1024];
    int i;
    RubyTentacleFace *thisFace;
    PsxShadedQuad *quadPacket;
    int thisFlag;
    int facing;
    PsxShadedQuad *trianglePacket;
    int unused[2];
    RubyTentacleTurnedCorner *turned;
    int thisFaceCount;
    TracedPoint *corner2;
    EffectScratchVector *corners;
    int spareHere;
    TracedPoint *theCorner1;
    int unusedNow;
    ScratchCorners *corner0;

    turned = (RubyTentacleTurnedCorner *)cornerSpace;
    corners = (EffectScratchVector *)((int)request->mesh + 4);
    thisFace = (RubyTentacleFace *)((int)corners + *request->mesh);
    PsxSetRotMatrix(partMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)partMatrix);
    for (i = 0; i < *request->mesh / 8; i++) {
        PsxRotTrans(corners, (EffectScratchWork *)turned, &thisFlag);
        *(s16 *)((char *)turned + i * 8 + 16) = turned->x;
        *(s16 *)((char *)turned + i * 8 + 18) = turned->y < 0 ? turned->y : 0;
        *(s16 *)((char *)turned + i * 8 + 20) = turned->z;
        *(int *)&corners += 8;
    }
    corners = (EffectScratchVector *)((int)turned + 16);
    *(int *)&thisFace += 8;
    PsxSetRotMatrix(cameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrix);
    thisFaceCount = thisFace->corner0;
    *(int *)&thisFace += 4;
    UpdateGteMatrices();
    trianglePacket = GetPrimitiveBuffer();
    corner0 = (ScratchCorners *)((int)corners + thisFace->corner0);
    theCorner1 = (TracedPoint *)((int)corners + thisFace->corner1);
    corner2 = (TracedPoint *)((int)corners + thisFace->corner2);
    for (i = 0; i < thisFaceCount; i++) {
        GteLoadVertices(corner0, theCorner1, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)((int)corners + *(s16 *)((char *)thisFace + 20));
        theCorner1 = (TracedPoint *)((int)corners + *(s16 *)((char *)thisFace + 22));
        corner2 = (TracedPoint *)((int)corners + thisFace->aheadA);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing > 0) {
                trianglePacket->tag = 0x6000000;
                GteStoreAverageDepth(theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)thisFace + 8), (ColourBytes *)((int)thisFace + 12), (ColourBytes *)((int)thisFace + 16), request->fade, (ColourBytes *)((int)trianglePacket + 4), (ColourBytes *)((int)trianglePacket + 12), (ColourBytes *)((int)trianglePacket + 20));
                } else {
                    trianglePacket->colour0 = thisFace->colour0;
                    trianglePacket->colour1 = thisFace->colour1;
                    trianglePacket->colour2 = thisFace->colour2;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)trianglePacket + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)trianglePacket);
            }
        }
        *(int *)&thisFace += 20;
    }
    thisFaceCount = thisFace->corner0;
    *(int *)&thisFace += 4;
    quadPacket = trianglePacket;
    corner0 = (ScratchCorners *)((int)corners + thisFace->corner0);
    theCorner1 = (TracedPoint *)((int)corners + thisFace->corner1);
    corner2 = (TracedPoint *)((int)corners + thisFace->corner2);
    for (i = 0; i < thisFaceCount; i++) {
        GteLoadVertices(corner0, theCorner1, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)((int)corners + thisFace->aheadA);
        theCorner1 = (TracedPoint *)((int)corners + thisFace->aheadB);
        corner2 = (TracedPoint *)((int)corners + thisFace->aheadC);
        GteStoreFlag(&thisFlag);
        if (!(thisFlag & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing > 0) {
                GteLoadVertex3((ScratchCorners *)((int)corners + thisFace->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(theDepth);
                quadPacket->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)thisFace + 8), (ColourBytes *)((int)thisFace + 12), (ColourBytes *)((int)thisFace + 16), request->fade, (ColourBytes *)((int)quadPacket + 4), (ColourBytes *)((int)quadPacket + 12), (ColourBytes *)((int)quadPacket + 20));
                    PsxDpqColour((ColourBytes *)((int)thisFace + 20), request->fade, (ColourBytes *)((int)quadPacket + 28));
                } else {
                    quadPacket->colour0 = thisFace->colour0;
                    quadPacket->colour1 = thisFace->colour1;
                    quadPacket->colour2 = thisFace->colour2;
                    quadPacket->colour3 = thisFace->colour3;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)quadPacket + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)quadPacket);
            }
        }
        *(int *)&thisFace += 24;
    }
    return quadPacket;
}

/* WHAT IT DOES: Lets smoke rise round a tentacle.
 * HOW: Starts one puff for each 256 in the counter, at a random direction 300 to 799 from the
 *      place. The branches of if (0) are left out by the compiler; they hold fixed values in
 *      place of the random ones.
 * Entry: the place, the counter.
 * Exit: what is left of the counter. */
/* @implements 0x0044E240 ff7 SmokeRoundRubyTentacle */
int SmokeRoundRubyTentacle(RubyTentaclePlace *place, int debt)
{
    int theSize;
    int randomDistance;
    EffectTask *thisPuff;
    int distance;
    int oneAngle;

    while (debt >= 256) {
        oneAngle = rand() & 0xfff;
        if (0) {
            randomDistance = 800;
        } else {
            randomDistance = rand() % 500 + 300;
        }
        distance = randomDistance;
        thisPuff = &effectTasks[StartEffectTask((int)DrawRubyTentacleSmokeTask)];
        thisPuff->x = place->x + (PsxSin(oneAngle) * distance >> 12);
        thisPuff->y = 0;
        thisPuff->z = place->z + (PsxCos(oneAngle) * distance >> 12);
        if (0) {
            theSize = 0x2000;
        } else {
            theSize = rand() % 0x800 + 0x1800;
        }
        thisPuff->stepX = theSize;
        debt -= 256;
    }
    return debt;
}

/* WHAT IT DOES: Task that lets smoke rise where a tentacle will come out.
 * HOW: For 10 frames two puffs a frame, 500 to 999 from the place in a random direction. The
 *      counter is shared by both places. The branches of if (0) are left out by the compiler;
 *      they hold fixed values in place of the random ones.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the puffs are started. */
/* @implements 0x0044E343 ff7 SmokeRubyTentacleRiseTask */
void SmokeRubyTentacleRiseTask(void)
{
    int theSize;
    int randomDistance;
    EffectTask *curPuff;
    EffectTask *theTask;
    int distance;
    int oneAngle;

    theTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    rubyTentacleFirstDebt += 512;
    while (rubyTentacleFirstDebt >= 256) {
        oneAngle = rand() & 0xfff;
        if (0) {
            randomDistance = 1000;
        } else {
            randomDistance = rand() % 500 + 500;
        }
        distance = randomDistance;
        curPuff = &effectTasks[StartEffectTask((int)DrawRubyTentacleSmokeTask)];
        curPuff->x = theTask->x + (PsxSin(oneAngle) * distance >> 12);
        curPuff->y = 0;
        curPuff->z = theTask->z + (PsxCos(oneAngle) * distance >> 12);
        if (0) {
            theSize = 0x2800;
        } else {
            theSize = rand() % 0x1000 + 0x1800;
        }
        curPuff->stepX = theSize;
        rubyTentacleFirstDebt -= 256;
    }
    theTask->frame++;
    if (theTask->frame >= 10) {
        theTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Starts the leading task of the tentacles' going.
 * HOW: Loads the smoke and sets the matrix of the scene. The camera is left alone.
 * Entry: two values that are not used.
 * Exit: nothing; the task is running. */
/* @implements 0x0044E4A8 ff7 StageRubyTentacleSink */
void StageRubyTentacleSink(int targetMask, int attacker)
{
    battlePacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadRubyTentacleDrawings();
    PsxRotMatrixYXZ((EffectScratchVector *)&rubyTentacleSceneTurnX, (PsxMatrix *)&rubyTentacleSceneMatrix);
    StartEffectTask((int)LeadRubyTentacleSink);
}

/* WHAT IT DOES: Task that leads the going of the tentacles.
 * HOW: In the first frame the camera shakes, smoke rises at the two places, actors 5 and 6
 *      begin to sink and a sound is played. After 46 frames the model file is freed. It stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the parts of the scene are started. */
/* @implements 0x0044E4DB ff7 LeadRubyTentacleSink */
void LeadRubyTentacleSink(void)
{
    EffectTask *newTask;
    EffectTask *scene;
    int unused;

    scene = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&rubyTentacleSceneMatrix, (PsxMatrixNode *)rubyTentacleToCamera);
    if (battlePaused) {
        return;
    }
    if (!scene->frame) {
        ShakeRubyTentacleCamera(20, 0, 30, 10);
        newTask = &effectTasks[StartEffectTask((int)SmokeRubyTentacleSinkTask)];
        newTask->x = 0x9c4;
        newTask->z = 0xf254;
        newTask = &effectTasks[StartEffectTask((int)SmokeRubyTentacleSinkTask)];
        newTask->x = 0xf63c;
        newTask->z = 0xf254;
        ForEachTarget(96, 0, 0, (int)SinkRubyTentacle);
        PlayEffectSound(32, 64, 632);
    }
    if (scene->frame >= 46) {
        scene->state = 0xffff;
        FreeMemory(rubyTentacleMeshes, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 874);
        FreeMemory((int)rubyTentacleFile, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 875);
        rubyTentacleMeshes = 0;
        rubyTentacleFile = 0;
    } else {
        scene->frame++;
    }
}

/* WHAT IT DOES: Starts the task that sinks one tentacle.
 * HOW: Is called once for each of actors 5 and 6. The slot of the actor goes in the state of
 *      the task.
 * Entry: the slot of the tentacle.
 * Exit: nothing; the task is running. */
/* @implements 0x0044E62C ff7 SinkRubyTentacle */
void SinkRubyTentacle(s16 tentacle)
{
    s16 *taskState;

    taskState = (s16 *)(StartEffectTask((int)SinkRubyTentacleTask) * 32 + (int)&effectTasks[0].state);
    *taskState = tentacle;
}

/* WHAT IT DOES: Task that lets one tentacle sink into the ground.
 * HOW: Hides the actor and draws it itself while it goes down by 166 a frame for 29 frames,
 *      with one puff of smoke a frame round it.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tentacle is moved and drawn. */
/* @implements 0x0044E659 ff7 SinkRubyTentacleTask */
void SinkRubyTentacleTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!battlePaused) {
        if (!task->frame) {
            battleActorStates[task->state].displayFlags |= 4;
            task->frame++;
            return;
        }
        if (task->frame < 30) {
            battleActorStates[task->state].y += 166;
            rubyTentacleSinkDebt += 256;
            rubyTentacleSinkDebt = SmokeRoundRubyTentacle((RubyTentaclePlace *)(task->state * 0x1aec + (int)&battleActorStates[0].x), rubyTentacleSinkDebt);
        } else {
            task->state = 0xffff;
        }
        task->frame++;
    }
    battlePacketPointer = DrawRubyTentacle(task->state, battleOrderingTable + 112, 12, (PsxShadedQuad *)battlePacketPointer);
}

/* WHAT IT DOES: Task that lets smoke rise where a tentacle goes into the ground.
 * HOW: For 40 frames one puff a frame, 500 to 999 from the place in a random direction. The
 *      branches of if (0) are left out by the compiler; they hold fixed values in place of the
 *      random ones.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the tasks of the puffs are started. */
/* @implements 0x0044E77D ff7 SmokeRubyTentacleSinkTask */
void SmokeRubyTentacleSinkTask(void)
{
    int theSize;
    int randomDistance;
    EffectTask *curPuff;
    EffectTask *theTask;
    int distance;
    int oneAngle;

    theTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    rubyTentacleLastDebt += 256;
    while (rubyTentacleLastDebt >= 256) {
        oneAngle = rand() & 0xfff;
        if (0) {
            randomDistance = 1000;
        } else {
            randomDistance = rand() % 500 + 500;
        }
        distance = randomDistance;
        curPuff = &effectTasks[StartEffectTask((int)DrawRubyTentacleSmokeTask)];
        curPuff->x = theTask->x + (PsxSin(oneAngle) * distance >> 12);
        curPuff->y = 0;
        curPuff->z = theTask->z + (PsxCos(oneAngle) * distance >> 12);
        if (0) {
            theSize = 0x2800;
        } else {
            theSize = rand() % 0x1000 + 0x1800;
        }
        curPuff->stepX = theSize;
        rubyTentacleLastDebt -= 256;
    }
    theTask->frame++;
    if (theTask->frame >= 40) {
        theTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Loads the model file of Ruby WEAPON's tentacle and finds the mesh of each body
 *      part in it.
 * HOW: Reads ENEMY012.DAT from the battle data. Its first part is the skeleton: the number of
 *      bones, then for each bone two short words that are skipped and the offset of its mesh, 0
 *      for none. A model without bones has one mesh. When the file cannot be read the answer is
 *      not set.
 * Entry: nothing.
 * Exit: a list with the address of each part's mesh, 0 for a part without one; the file stays
 *        in memory. */
/* @implements 0x0044E8E2 ff7 LoadRubyTentacleMeshes */
int LoadRubyTentacleMeshes(void)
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
    rubyTentacleFile = LoadWholeFile(&fileSizeUsed, "ENEMY012.DAT");
    if (rubyTentacleFile) {
        fileData = rubyTentacleFile;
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
            meshList = (int)AllocateClearedMemory(bones_cur, 4, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 976);
        } else {
            meshList = (int)AllocateClearedMemory(bones_cur + 1, 4, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 980);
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
