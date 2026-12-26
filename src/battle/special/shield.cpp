#include "game.h"

/* WHAT IT DOES: Loads the models of the enemy attack that shoots from the arms of the attacker.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the four files of the folder SPECIAL/SHIELD with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the arm shot is loaded. */
/* @implements 0x004E0DB0 ff7 LoadArmShotEffect */
void LoadArmShotEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !armShotSet) {
        myDrawingCount = 4;
        drawings = armShotFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SHIELD", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&armShotSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that shoots at the target from two body parts at once.
 * HOW: Sets the flight to six frames and the mark for two shots, then starts the attack.
 *      Nothing clears the mark, so the single form also shoots twice after this.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004E0E40 ff7 StartDoubleArmShotEffect */
void StartDoubleArmShotEffect(int targets, int attacker)
{
    armShotFlightFrames = 6;
    armShotDouble = 1;
    StartArmShotOnTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the enemy attack that shoots at the target from one body part.
 * HOW: Sets the flight to six frames and starts the attack. The mark for two shots is left as
 *      it is.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004E0E67 ff7 StartSingleArmShotEffect */
void StartSingleArmShotEffect(int targets, int attacker)
{
    armShotFlightFrames = 6;
    StartArmShotOnTargets(targets, attacker);
}

/* WHAT IT DOES: Loads the arm shot and starts it for every target, with its sound.
 * HOW: Starts one attack for each target, four frames apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004E0E85 ff7 StartArmShotOnTargets */
void StartArmShotOnTargets(int targets, int attacker)
{
    LoadArmShotEffect();
    ForEachTarget(targets, attacker, 4, (int)StartArmShotOnTarget);
    PlayBattleSoundAtActor(322, attacker, 0);
}

/* WHAT IT DOES: Starts the arm shot for one target.
 * HOW: Notes the middle of the target, the attacker and the target in the new task.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004E0EBA ff7 StartArmShotOnTarget */
void StartArmShotOnTarget(int targetArg, s16 attacker)
{
    EffectTask *newTask;

    newTask = &effectTasks[StartEffectTask((int)RunArmShot)];
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)newTask + 12));
    newTask->otherActor = attacker;
    newTask->target = targetArg;
}

/* WHAT IT DOES: Directs one arm shot from the attacker to the hit.
 * HOW: Frame 0 lets a shot go from one body part of the attacker, and from a second one when
 *      two shots are asked for, each with a hit mark where it starts. When the shots arrive,
 *      the screen flashes and the target gets a hit mark, the hit and a sound. Ends on frame
 *      30; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004E0F17 ff7 RunArmShot */
void RunArmShot(void)
{
    int ownUnused[11];
    MovingEffectTask *newTask;
    int notUsed;
    MovingEffectTask *ownTask;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveArmShot)];
            GetActorBonePosition(ownTask->otherActor, battleActorStates[ownTask->otherActor].attachPart6, (PointWork *)((int)newTask + 4));
            newTask->stepX = (ownTask->stepX - newTask->x) / armShotFlightFrames;
            newTask->stepY = (ownTask->stepY - newTask->y) / armShotFlightFrames;
            newTask->stepZ = (ownTask->stepZ - newTask->z) / armShotFlightFrames;
            newTask->stepC = 0;
            StartHitMarkAt((int)newTask + 4, 39, 0);
            if (armShotDouble == 1) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveArmShot)];
                GetActorBonePosition(ownTask->otherActor, battleActorStates[ownTask->otherActor].attachPart7, (PointWork *)((int)newTask + 4));
                newTask->stepX = (ownTask->stepX - newTask->x) / armShotFlightFrames;
                newTask->stepY = (ownTask->stepY - newTask->y) / armShotFlightFrames;
                newTask->stepZ = (ownTask->stepZ - newTask->z) / armShotFlightFrames;
                newTask->stepC = 1;
                StartHitMarkAt((int)newTask + 4, 39, 0);
            }
        }
        if (ownTask->frame == armShotFlightFrames) {
            StartEffectTask((int)RunArmShotFlash);
            StartHitMarkScaled(ownTask->target, 70, 0x1000);
            ShowTargetHit(ownTask->target);
            PlayBattleSoundAtActor(20, ownTask->target, 0);
        }
        ownTask->frame++;
        if (ownTask->frame == 30) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Flashes the screen in green and blue and shakes the camera.
 * HOW: The light goes down by two steps of 16 a frame, and the point the camera looks at jumps
 *      up and down by less each time. Ends on frame 4. Nothing sets the light back, so the next
 *      flash starts from 0 and goes below it.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004E1170 ff7 RunArmShotFlash */
void RunArmShotFlash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(0, armShotFlashLight * 16, armShotFlashLight * 16);
    if (battlePaused) {
    } else {
        cameraTargetY += (4 - task->frame) * 20 * (1 - task->frame % 2 * 2);
        armShotFlashLight -= 2;
        task->frame++;
        if (task->frame == 4) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves one arm shot and leaves an image of it on every frame.
 * HOW: Each image gets the place, the movement and the kind of the shot. Ends when the shot
 *      arrives.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004E1233 ff7 MoveArmShot */
void MoveArmShot(void)
{
    MovingEffectTask *image;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        image = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawArmShotImage)];
        image->x = task->x;
        image->y = task->y;
        image->z = task->z;
        image->stepX = task->stepX;
        image->stepY = task->stepY;
        image->stepZ = task->stepZ;
        image->stepC = task->stepC;
        task->frame++;
        if (task->frame == armShotFlightFrames) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one image of an arm shot.
 * HOW: The model points along its flight. The first frame shows the solid model, the later ones
 *      the blended model of the same kind, which fades. Ends after four frames.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004E1349 ff7 DrawArmShotImage */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawArmShotImage(void)
{
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    int notUsed[2];
    ShownEffectTask *ownTask;
    int wayMatrix[8];
    int screenMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int ownScaleEnd;

    ownTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    scale = 0x1000;
    scaleY = 0x1000;
    curScaleZ = 0x1000;
    memset(&ownScaleEnd, 0, 4);
    BuildDirectionMatrix((PsxMatrix *)((int)ownTask + 12), (PsxMatrix *)wayMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)armShotAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)wayMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scale);
    *(int *)((char *)myShift + 2) = ownTask->x;
    *(int *)((char *)myShift + 6) = ownTask->y;
    *(int *)((char *)matrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    armShotFlags = 128;
    armShotFlags |= ownTask->frame ? 8 : 0;
    armShotFade = ownTask->frame * 768;
    armShotModel = GetDrawingOfSet(armShotModels[ownTask->stepC + (ownTask->frame ? 0 : 2)], armShotSet);
    armShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&armShotModel, battleOrderingTable + 112, 12, armShotPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->frame++;
        if (ownTask->frame == 4) {
            ownTask->state = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
