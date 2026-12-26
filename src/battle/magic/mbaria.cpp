#include "game.h"

/* WHAT IT DOES: Loads the model for the spell MBarrier.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for one model from the folder MAGIC/MBARIA with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005B3DB0 ff7 LoadMBarrierEffect */
void LoadMBarrierEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !mBarrierSet) {
        myDrawingCount = 1;
        drawings = mBarrierFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/MBARIA", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&mBarrierSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell MBarrier.
 * HOW: Loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B3E40 ff7 StartMBarrierEffect */
void StartMBarrierEffect(int targets, int user)
{
    LoadMBarrierEffect();
    StartMBarrierOnTargets(targets, user);
}

/* WHAT IT DOES: Starts MBarrier on every target and plays its sound.
 * HOW: All targets start on the same frame. The size is set to twice the model and the extra
 *      darkness to none; nothing else sets these two.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B3E5A ff7 StartMBarrierOnTargets */
void StartMBarrierOnTargets(int targets, int user)
{
    mBarrierScale = 0x2000;
    mBarrierDarkness = 0;
    ForEachTarget(targets, user, 0, (int)StartMBarrierOnTarget);
    PlayEffectSound(32, 64, 67);
}

/* WHAT IT DOES: Starts MBarrier on one actor.
 * HOW: The shield stands at the middle of the actor, moved by the radius of its body along the
 *      line the actor faces, and turned as the actor is.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x005B3E98 ff7 StartMBarrierOnTarget */
void StartMBarrierOnTarget(int target)
{
    ShownEffectTask *effect;

    effect = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunMBarrier)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)effect + 4));
    effect->x -= PsxSin(battleActorStates[target].turnY) * battleActorStates[target].bodyRadius >> 12;
    effect->z -= PsxCos(battleActorStates[target].turnY) * battleActorStates[target].bodyRadius >> 12;
    *(Block8 *)((char *)effect + 12) = *(Block8 *)((char *)battleActorStates + target * 6892 + 350);
    effect->valueC = target;
}

/* WHAT IT DOES: Starts three shields of MBarrier one after the other on one actor and shows
 *      that the spell works.
 * HOW: They start on frames 0, 4 and 8 at the same place. On frame 16 the result shows and the
 *      task ends. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B3F87 ff7 RunMBarrier */
void RunMBarrier(void)
{
    int shield;
    ShownEffectTask *effect;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            shield = StartEffectTask((int)DrawMBarrierShield) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)shield + 4) = *(Block8 *)((char *)effect + 4);
            *(Block8 *)((char *)shield + 12) = *(Block8 *)((char *)effect + 12);
        }
        if (effect->frame == 4) {
            shield = StartEffectTask((int)DrawMBarrierShield) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)shield + 4) = *(Block8 *)((char *)effect + 4);
            *(Block8 *)((char *)shield + 12) = *(Block8 *)((char *)effect + 12);
        }
        if (effect->frame == 8) {
            shield = StartEffectTask((int)DrawMBarrierShield) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)shield + 4) = *(Block8 *)((char *)effect + 4);
            *(Block8 *)((char *)shield + 12) = *(Block8 *)((char *)effect + 12);
        }
        if (effect->frame == 16) {
            ShowTargetHit(effect->valueC);
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one shield of MBarrier that spreads.
 * HOW: In 16 frames it grows from half the size of the model to nearly eight times its size,
 *      and fades to black in the last 8.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B40CC ff7 DrawMBarrierShield */
void DrawMBarrierShield(void)
{
    int myMatrix[4];
    int matrixShiftXY[2];
    int matrixShiftZ[2];
    int fade;
    EffectTask *effect;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = &effectTasks[currentEffectTask];
    mBarrierShieldModel = GetDrawingOfSet(0, mBarrierSet);
    scaleZ = (effect->frame * 0x3bff / 16 + 0x400) * mBarrierScale >> 12;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    if (effect->frame < 8) {
        fade = 0;
    } else {
        fade = (effect->frame - 8 << 12) / 8;
    }
    fade += (0x1000 - fade) * mBarrierDarkness >> 12;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)effect + 12), (PsxMatrix *)myMatrix);
    *(int *)((char *)matrixShiftXY + 2) = effect->x;
    *(int *)((char *)matrixShiftXY + 6) = effect->y;
    *(int *)((char *)matrixShiftZ + 2) = effect->z;
    PsxScaleMatrix((PsxMatrix *)myMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myMatrix, (PsxMatrixNode *)myMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myMatrix);
    PsxSetFarColour(0, 0, 0);
    mBarrierShieldFade = fade;
    mBarrierPacketPointer = DrawEffectModel((ModelDrawRequest *)&mBarrierShieldModel, battleOrderingTable + 112, 12, mBarrierPacketPointer);
    if (!battlePaused) {
        effect->frame++;
        if (effect->frame >= 16) {
            effect->state = 0xffff;
        }
    }
}
