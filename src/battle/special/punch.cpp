#include "game.h"

/* WHAT IT DOES: Loads the models of the enemy attack that shoots its fists.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the four files of the folder SPECIAL/PUNCH with keep kind 0: the left and the right
 *      fist, each as a blended and as a solid model.
 * Entry: nothing.
 * Exit: the set of the flying fist is loaded. */
/* @implements 0x0045B810 ff7 LoadFlyingFistEffect */
void LoadFlyingFistEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !flyingFistSet) {
        myDrawingCount = 4;
        drawings = flyingFistFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/PUNCH", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&flyingFistSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that shoots both fists.
 * HOW: Sets a flight of six frames, both fists and the full red of the flash.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0045B8A0 ff7 StartBothFistsEffect */
void StartBothFistsEffect(int targets, int attacker)
{
    flyingFistFrames = 6;
    flyingFistBoth = 1;
    LoadFlyingFistEffect();
    flyingFistFlashRed = 8;
    StartFlyingFistOnTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the enemy attack that shoots one fist.
 * HOW: Sets a flight of six frames, only the left fist and the full red of the flash. Loads the
 *      models once more after the start, which does nothing.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0045B8D5 ff7 StartOneFistEffect */
void StartOneFistEffect(int targets, int attacker)
{
    flyingFistBoth = 0;
    flyingFistFlashRed = 8;
    flyingFistFrames = 6;
    StartFlyingFistOnTargets(targets, attacker);
    LoadFlyingFistEffect();
}

/* WHAT IT DOES: Shoots the fists at every target, with their sound.
 * HOW: Starts the attack for each target, four frames apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0045B90A ff7 StartFlyingFistOnTargets */
void StartFlyingFistOnTargets(int targets, int attacker)
{
    LoadFlyingFistEffect();
    ForEachTarget(targets, attacker, 4, (int)StartFlyingFistOnTarget);
    PlayBattleSoundAtActor(355, attacker, 0);
}

/* WHAT IT DOES: Starts the fists for one target.
 * HOW: Notes the middle of the target, the target and the attacker.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0045B93F ff7 StartFlyingFistOnTarget */
void StartFlyingFistOnTarget(int targetArg, s16 attacker)
{
    EffectTask *newTask;

    newTask = &effectTasks[StartEffectTask((int)RunFlyingFist)];
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)newTask + 12));
    newTask->otherActor = attacker;
    newTask->target = targetArg;
}

/* WHAT IT DOES: Directs the flight of the fists and the blow.
 * HOW: Frame 0 starts one fist, or both, from two body parts of the attacker, each with a small
 *      hit mark. When the flight is over it starts the flash, a large hit mark, the hit and its
 *      sound. Ends on frame 30; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0045B99C ff7 RunFlyingFist */
void RunFlyingFist(void)
{
    int curUnused[11];
    MovingEffectTask *fist;
    int notUsed;
    MovingEffectTask *ownTask;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            fist = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveFlyingFist)];
            GetActorBonePosition(ownTask->otherActor, battleActorStates[ownTask->otherActor].attachPart6, (PointWork *)((int)fist + 4));
            fist->stepX = (ownTask->stepX - fist->x) / flyingFistFrames;
            fist->stepY = (ownTask->stepY - fist->y) / flyingFistFrames;
            fist->stepZ = (ownTask->stepZ - fist->z) / flyingFistFrames;
            fist->stepC = 0;
            StartHitMarkAt((int)fist + 4, 39, 0);
            if (flyingFistBoth == 1) {
                fist = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveFlyingFist)];
                GetActorBonePosition(ownTask->otherActor, battleActorStates[ownTask->otherActor].attachPart7, (PointWork *)((int)fist + 4));
                fist->stepX = (ownTask->stepX - fist->x) / flyingFistFrames;
                fist->stepY = (ownTask->stepY - fist->y) / flyingFistFrames;
                fist->stepZ = (ownTask->stepZ - fist->z) / flyingFistFrames;
                fist->stepC = 1;
                StartHitMarkAt((int)fist + 4, 39, 0);
            }
        }
        if (ownTask->frame == flyingFistFrames) {
            StartEffectTask((int)RunFlyingFistFlash);
            StartHitMarkScaled(ownTask->target, 58, 0x1000);
            ShowTargetHit(ownTask->target);
            PlayBattleSoundAtActor(20, ownTask->target, 0);
        }
        ownTask->frame++;
        if (ownTask->frame == 30) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Flashes the screen red and shakes the camera when a fist lands.
 * HOW: For four frames the point the camera looks at jumps up and down, less on each frame, and
 *      the red goes down by 32.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0045BBF5 ff7 RunFlyingFistFlash */
void RunFlyingFistFlash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(flyingFistFlashRed * 16, 0, 0);
    if (battlePaused) {
    } else {
        cameraTargetY += (4 - task->frame) * 20 * (1 - task->frame % 2 * 2);
        flyingFistFlashRed -= 2;
        task->frame++;
        if (task->frame == 4) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves one flying fist.
 * HOW: On every frame it goes one step on and leaves a picture of the fist at its new place.
 *      Ends after the frames of the flight.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0045BCB2 ff7 MoveFlyingFist */
void MoveFlyingFist(void)
{
    MovingEffectTask *image;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        image = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFlyingFistImage)];
        image->x = task->x;
        image->y = task->y;
        image->z = task->z;
        image->stepX = task->stepX;
        image->stepY = task->stepY;
        image->stepZ = task->stepZ;
        image->stepC = task->stepC;
        task->frame++;
        if (task->frame == flyingFistFrames) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one picture of a flying fist, which stays behind as a trail.
 * HOW: On its first frame the solid model is shown, after that the blended one, which fades
 *      until it is gone after four frames. The model points along its way.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0045BDC8 ff7 DrawFlyingFistImage */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawFlyingFistImage(void)
{
    int myModelMatrix[4];
    int shiftUsed[2];
    int matrixShiftZ[2];
    int leftBlended;
    int rightBlendedValue;
    int leftSolid;
    int fourthModel;
    int theUnused[2];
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
    leftBlended = 0;
    rightBlendedValue = 1;
    leftSolid = 2;
    fourthModel = 3;
    BuildDirectionMatrix((PsxMatrix *)((int)ownTask + 12), (PsxMatrix *)wayMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)flyingFistAngles, (PsxMatrix *)myModelMatrix);
    PsxMulMatrix0((PsxMatrix *)wayMatrix, (PsxMatrix *)myModelMatrix, (PsxTurnMatrix *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scale);
    *(int *)((char *)shiftUsed + 2) = ownTask->x;
    *(int *)((char *)shiftUsed + 6) = ownTask->y;
    *(int *)((char *)matrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    flyingFistFlags = 128;
    flyingFistFlags |= ownTask->frame ? 8 : 0;
    flyingFistFade = ownTask->frame * 768;
    flyingFistModel = GetDrawingOfSet(*(int *)((char *)&leftBlended + (ownTask->stepC + (ownTask->frame ? 0 : 2)) * 4), flyingFistSet);
    flyingFistPacketPointer = DrawEffectModel((ModelDrawRequest *)&flyingFistModel, battleOrderingTable + 112, 12, flyingFistPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->frame++;
        if (ownTask->frame == 4) {
            ownTask->state = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
