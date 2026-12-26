#include "game.h"

/* WHAT IT DOES: Loads the model of the spell Ice.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for one model of the folder MAGIC/BRIZAD.
 * Entry: nothing.
 * Exit: the set of Ice is loaded. */
/* @implements 0x005B64B0 ff7 LoadIceSpell */
void LoadIceSpell(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !iceSpellSet) {
        myDrawingCount = 1;
        drawings = iceSpellFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->folder = MakeBattleDataPath("MAGIC/BRIZAD", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&iceSpellSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Ice.
 * HOW: Loads the model if needed and starts the targets 4 frames apart. The side of the sound
 *      is taken from the targets of the running action, not from the mask that comes in.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005B6537 ff7 StartIceSpell */
void StartIceSpell(int targets, int caster)
{
    LoadIceSpell();
    ForEachTarget(targets, caster, 4, (int)StartIceSpellOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(actionTargets), 24);
}

/* WHAT IT DOES: Starts the effect of Ice on one target.
 * HOW: Only the target is handed to the task.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005B6575 ff7 StartIceSpellOnTarget */
void StartIceSpellOnTarget(s16 target)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunIceSpell)];
    task->x = target;
}

/* WHAT IT DOES: Task that starts the ice on one target and shows the hit in its first frame,
 *      then ends.
 * HOW: The ice stands at the middle of the body and takes its size from the radius of the
 *      target. It stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005B65A3 ff7 RunIceSpell */
void RunIceSpell(void)
{
    MovingEffectTask *crystalTask;
    int notUsed;
    EffectTask *ice;
    int unused;

    ice = &effectTasks[currentEffectTask];
    if (!battlePaused) {
        if (!ice->frame) {
            crystalTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIceSpellCrystal)];
            GetActorBonePosition(ice->x, battleActorStates[ice->x].centerPart, (PointWork *)((int)crystalTask + 16));
            crystalTask->stepX = 0;
            crystalTask->valueA = 0;
            crystalTask->z = 0;
            crystalTask->valueD = GetActorScaledRadius(ice->x);
            ShowTargetHit(ice->x);
        }
        if (!ice->frame) {
            ice->state = 0xffff;
        }
        ice->frame++;
    }
}

/* WHAT IT DOES: Task that draws the ice of the spell, a model that grows quickly and fades.
 * HOW: The size grows from 0 by 877 a frame, multiplied by the size of the target and held to
 *      0x7FFF. The fade grows by 292 a frame from the start. The task ends after 15 frames.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005B668D ff7 RunIceSpellCrystal */
void RunIceSpellCrystal(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int thisSize;
    int thisUnused;
    int fadeLevel;
    int unused[2];
    ShownEffectTask *crystalKept;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    crystalKept = (ShownEffectTask *)&effectTasks[currentEffectTask];
    thisSize = crystalKept->frame * 877 * crystalKept->valueD >> 12;
    scaleZ = thisSize <= 0x7fff ? thisSize : 0x7fff;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    if (crystalKept->frame < 0) {
        fadeLevel = 0;
    } else {
        fadeLevel = crystalKept->frame * 292;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)crystalKept + 8), (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)placeXY + 2) = crystalKept->stepZ;
    *(int *)((char *)placeXY + 6) = crystalKept->valueB;
    *(int *)((char *)placeZ + 2) = crystalKept->valueC;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    iceSpellFade = fadeLevel;
    iceSpellRequest = GetDrawingOfSet(0, iceSpellSet);
    iceSpellPacketPointer = DrawEffectModel((ModelDrawRequest *)&iceSpellRequest, battleOrderingTable + 112, 12, iceSpellPacketPointer);
    if (!battlePaused) {
        crystalKept->frame++;
        if (crystalKept->frame >= 15) {
            crystalKept->state = 0xffff;
        }
    }
}
