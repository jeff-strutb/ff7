#include "game.h"

/* WHAT IT DOES: Loads the one model of the spell Reflect.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/RIFREK with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Reflect is loaded. */
/* @implements 0x005B38E0 ff7 LoadReflectEffect */
void LoadReflectEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !reflectDrawings) {
        fileCount = 1;
        files = reflectFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/RIFREK", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&reflectDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Reflect.
 * HOW: Loads the model if needed and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B3970 ff7 StartReflectEffect */
void StartReflectEffect(int targets, int caster)
{
    LoadReflectEffect();
    StartReflectTasks(targets, caster);
}

/* WHAT IT DOES: Starts Reflect on all targets at once and plays its sound in the middle.
 * HOW: Sets the common size to twice the model and the lowest fade to none.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B398A ff7 StartReflectTasks */
void StartReflectTasks(int targets, int caster)
{
    reflectSize = 0x2000;
    reflectFadeFloor = 0;
    ForEachTarget(targets, caster, 0, (int)StartReflectOnTarget);
    PlayEffectSound(32, 64, 72);
}

/* WHAT IT DOES: Starts the shields of Reflect in front of one target.
 * HOW: The place is the body part effects are aimed at, moved by the target's radius the way
 *      the target looks. The shields take the target's turn.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005B39C8 ff7 StartReflectOnTarget */
void StartReflectOnTarget(int target)
{
    ShownEffectTask *task;
    ActorState *state;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunReflect)];
    state = &battleActorStates[target];
    GetActorBonePosition(target, state->centerPart, (PointWork *)((int)task + 4));
    task->x -= PsxSin(state->turnY) * state->bodyRadius >> 12;
    task->z -= PsxCos(state->turnY) * state->bodyRadius >> 12;
    *(Block8 *)((char *)task + 12) = *(Block8 *)((char *)state + 350);
    task->valueD = target;
}

/* WHAT IT DOES: Starts three shields one after the other and shows the hit.
 * HOW: Shields start on frames 0, 8 and 16, each one growing faster than the one before: by
 *      352, 384 and 416 a frame. The hit is shown on frame 24 and the task ends. Halts while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B3A9F ff7 RunReflect */
void RunReflect(void)
{
    ShownEffectTask *shield;
    int notUsed;
    ShownEffectTask *effect;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            shield = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawReflectShield)];
            *(Block8 *)((char *)shield + 4) = *(Block8 *)((char *)effect + 4);
            *(Block8 *)((char *)shield + 12) = *(Block8 *)((char *)effect + 12);
            shield->valueC = 512;
            shield->stepC = 352;
        }
        if (effect->frame == 8) {
            shield = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawReflectShield)];
            *(Block8 *)((char *)shield + 4) = *(Block8 *)((char *)effect + 4);
            *(Block8 *)((char *)shield + 12) = *(Block8 *)((char *)effect + 12);
            shield->valueC = 512;
            shield->stepC = 384;
        }
        if (effect->frame == 16) {
            shield = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawReflectShield)];
            *(Block8 *)((char *)shield + 4) = *(Block8 *)((char *)effect + 4);
            *(Block8 *)((char *)shield + 12) = *(Block8 *)((char *)effect + 12);
            shield->valueC = 512;
            shield->stepC = 416;
        }
        if (effect->frame == 24) {
            ShowTargetHit(effect->valueD);
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one shield of Reflect, which grows and fades.
 * HOW: Begins at an eighth of the common size. Fades to black from frame 8 and ends on frame
 *      16.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B3C1A ff7 DrawReflectShield */
void DrawReflectShield(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    int fadeLevel;
    ShownEffectTask *shieldLocal;
    int unused;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    shieldLocal = (ShownEffectTask *)&effectTasks[currentEffectTask];
    reflectModel = GetDrawingOfSet(0, reflectDrawings);
    scaleZ = shieldLocal->valueC * reflectSize >> 12;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    if (shieldLocal->frame < 8) {
        fadeLevel = 0;
    } else {
        fadeLevel = (shieldLocal->frame - 8 << 12) / 8;
    }
    fadeLevel += (0x1000 - fadeLevel) * reflectFadeFloor >> 12;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)shieldLocal + 12), (PsxMatrix *)myModelMatrix);
    *(int *)((char *)shiftXY + 2) = shieldLocal->x;
    *(int *)((char *)shiftXY + 6) = shieldLocal->y;
    *(int *)((char *)matrixDepth + 2) = shieldLocal->z;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    PsxSetFarColour(0, 0, 0);
    reflectFade = fadeLevel;
    reflectPacketPointer = DrawEffectModel((ModelDrawRequest *)&reflectModel, battleOrderingTable + 112, 12, reflectPacketPointer);
    if (!battlePaused) {
        shieldLocal->frame++;
        if (shieldLocal->frame >= 16) {
            shieldLocal->state = 0xffff;
        } else {
            shieldLocal->valueC += shieldLocal->stepC;
        }
    }
}
