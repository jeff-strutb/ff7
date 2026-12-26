#include "game.h"

/* WHAT IT DOES: Loads the model for the spell Ice2.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the one model of the folder MAGIC/BRIZAR2 with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005B5D80 ff7 LoadIce2Effect */
void LoadIce2Effect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !ice2Set) {
        myDrawingCount = 1;
        drawings = ice2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/BRIZAR2", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&ice2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Ice2 on the targets.
 * HOW: Loads the model if needed, starts the effect on all targets on the same frame and plays
 *      one sound at the middle of them.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B5E10 ff7 StartIce2Effect */
void StartIce2Effect(int targets, int user)
{
    LoadIce2Effect();
    ForEachTarget(targets, user, 0, (int)StartIce2OnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(actionTargets), 29);
}

/* WHAT IT DOES: Starts Ice2 on one actor.
 * HOW: Keeps the actor in the task, and the place of the body part that effects are aimed at.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x005B5E4E ff7 StartIce2OnTarget */
void StartIce2OnTarget(int target)
{
    EffectTask *effect;

    effect = &effectTasks[StartEffectTask((int)RunIce2)];
    effect->x = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)effect + 16));
}

/* WHAT IT DOES: Lets three crystals of ice form round an actor and shows the hit of Ice2.
 * HOW: On frame 0 it starts three copies of the model that shrink, each turned another way: not
 *      at all, 512 one way and 512 the other. On frames 15, 17 and 19 it starts a crystal at
 *      each of the same three turns; the earlier ones stay 4 and 2 frames longer, so that all
 *      vanish together. On frame 25 the target shows its hit and the task ends. It halts while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B5EA0 ff7 RunIce2 */
void RunIce2(void)
{
    EffectTask *theCrystal;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            theCrystal = &effectTasks[StartEffectTask((int)DrawIce2Gathering)];
            *(Block8 *)((char *)theCrystal + 16) = *(Block8 *)((char *)effect + 16);
            theCrystal->stepX = 0;
            theCrystal->valueA = 0;
            theCrystal->z = 0;
            theCrystal = &effectTasks[StartEffectTask((int)DrawIce2Gathering)];
            *(Block8 *)((char *)theCrystal + 16) = *(Block8 *)((char *)effect + 16);
            theCrystal->valueA = 512;
            theCrystal->z = 512;
            theCrystal->stepX = 0xfe00;
            theCrystal = &effectTasks[StartEffectTask((int)DrawIce2Gathering)];
            *(Block8 *)((char *)theCrystal + 16) = *(Block8 *)((char *)effect + 16);
            theCrystal->valueA = 0xfe00;
            theCrystal->z = 0xfe00;
            theCrystal->stepX = 512;
        }
        if (effect->frame == 15) {
            theCrystal = &effectTasks[StartEffectTask((int)DrawIce2Crystal)];
            theCrystal->state = 4;
            *(Block8 *)((char *)theCrystal + 16) = *(Block8 *)((char *)effect + 16);
            theCrystal->stepX = 0;
            theCrystal->valueA = 0;
            theCrystal->z = 0;
        }
        if (effect->frame == 17) {
            theCrystal = &effectTasks[StartEffectTask((int)DrawIce2Crystal)];
            theCrystal->state = 2;
            *(Block8 *)((char *)theCrystal + 16) = *(Block8 *)((char *)effect + 16);
            theCrystal->valueA = 512;
            theCrystal->z = 512;
            theCrystal->stepX = 0xfe00;
        }
        if (effect->frame == 19) {
            theCrystal = &effectTasks[StartEffectTask((int)DrawIce2Crystal)];
            theCrystal->state = 0;
            *(Block8 *)((char *)theCrystal + 16) = *(Block8 *)((char *)effect + 16);
            theCrystal->valueA = 0xfe00;
            theCrystal->z = 0xfe00;
            theCrystal->stepX = 512;
        }
        if (effect->frame == 25) {
            ShowTargetHit(effect->x);
        }
        if (effect->frame == 25) {
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one copy of the ice model that turns and shrinks to nothing before the
 *      crystals form.
 * HOW: The scale falls from three quarters to nothing in 15 frames. The brightness rises for 5
 *      frames, then stays full for 10. The turns grow by 256, 128 and 64 a frame. The turn
 *      stands in the words after the frame, the place in the words after that.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B610E ff7 DrawIce2Gathering */
void DrawIce2Gathering(void)
{
    PsxTurnMatrix *matrix;
    MovingEffectTask *crystal;
    int theAge;
    EffectScratchWork *scale;

    crystal = (MovingEffectTask *)&effectTasks[currentEffectTask];
    ice2GatheringModel = GetDrawingOfSet(0, ice2Set);
    scale = (EffectScratchWork *)GetScratchpad(0);
    matrix = (PsxTurnMatrix *)((int)scale + 16);
    scale->z = crystal->frame * -0xc00 / 15 + 0xc00;
    scale->y = scale->z;
    scale->x = scale->y;
    theAge = crystal->frame;
    if (theAge < 5) {
        ice2GatheringFade = theAge * 128 / 5;
    } else {
        theAge -= 5;
        if (theAge < 10) {
            ice2GatheringFade = 128;
        } else {
            crystal->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)crystal + 8), (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)scale);
    matrix->transX = crystal->stepZ;
    matrix->transY = crystal->valueB;
    matrix->transZ = crystal->valueC;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    ice2PacketPointer = DrawEffectModel((ModelDrawRequest *)&ice2GatheringModel, battleOrderingTable + 112, 12, ice2PacketPointer);
    if (!battlePaused) {
        crystal->frame++;
        crystal->z += 256;
        crystal->valueA += 128;
        crystal->stepX += 64;
    }
}

/* WHAT IT DOES: Draws one crystal of Ice2 that grows, stands and fades.
 * HOW: It grows to half its size in 5 frames, stands for 5 frames and as many more as the state
 *      of the task says, and fades out in 5 frames. The state has this other use because it is
 *      only looked at for -1.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B62CB ff7 DrawIce2Crystal */
void DrawIce2Crystal(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *crystal;
    int theAge;
    EffectScratchWork *scale;

    crystal = (ShownEffectTask *)&effectTasks[currentEffectTask];
    ice2CrystalModel = GetDrawingOfSet(0, ice2Set);
    scale = (EffectScratchWork *)GetScratchpad(0);
    matrix = (PsxTurnMatrix *)((int)scale + 16);
    theAge = crystal->frame;
    if (theAge < 5) {
        ice2CrystalFade = 128;
        scale->z = theAge * 0x800 / 5;
        scale->y = scale->z;
        scale->x = scale->y;
    } else {
        theAge -= 5;
        if (theAge < crystal->state + 5) {
            ice2CrystalFade = 128;
            scale->z = 0x800;
            scale->y = 0x800;
            scale->x = 0x800;
        } else {
            theAge -= crystal->state + 5;
            if (theAge < 5) {
                ice2CrystalFade = theAge * -128 / 5 + 128;
                scale->z = 0x800;
                scale->y = 0x800;
                scale->x = 0x800;
            } else {
                crystal->state = 0xffff;
                return;
            }
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)crystal + 8), (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)scale);
    matrix->transX = crystal->stepZ;
    matrix->transY = crystal->valueB;
    matrix->transZ = crystal->valueC;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    ice2PacketPointer = DrawEffectModel((ModelDrawRequest *)&ice2CrystalModel, battleOrderingTable + 112, 12, ice2PacketPointer);
    if (!battlePaused) {
        crystal->frame++;
    }
}
