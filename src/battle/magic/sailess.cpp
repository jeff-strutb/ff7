#include "game.h"

/* WHAT IT DOES: Loads the model in two forms, solid and see-through, of the spell Silence.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder magic/sailess with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Silence is loaded. */
/* @implements 0x005814C0 ff7 LoadSilenceEffect */
void LoadSilenceEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !silenceDrawings) {
        fileCount = 2;
        files = silenceFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("magic/sailess", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&silenceDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Silence.
 * HOW: Loads the models if needed and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00581550 ff7 StartSilenceEffect */
void StartSilenceEffect(int targets, int caster)
{
    LoadSilenceEffect();
    StartSilenceTasks(targets, caster);
}

/* WHAT IT DOES: Starts Silence on every target of the spell and plays its sound.
 * HOW: The targets follow each other with a pause of one frame. One task changes the packet
 *      buffer of the effects each frame. The sound comes from the side where the targets stand.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x0058156A ff7 StartSilenceTasks */
void StartSilenceTasks(int targets, int caster)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    ForEachTarget(targets, caster, 1, (int)StartSilenceOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 84);
}

/* WHAT IT DOES: Starts the sign of Silence in front of one target.
 * HOW: The sign stands the target's radius plus 224 away, 1900 at most, and will cover that way
 *      in 16 steps. Its size follows the same length, but is held at 1266, and is reached in
 *      eight steps.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005815BC ff7 StartSilenceOnTarget */
void StartSilenceOnTarget(int target)
{
    MovingEffectTask *sign;
    int reach;

    sign = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSilenceSign)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)sign + 4));
    sign->stepX = 0;
    sign->stepY = battleActorStates[target].turnY;
    reach = battleActorStates[target].bodyRadius + 224;
    if (reach > 0x76c) {
        reach = 0x76c;
    }
    sign->stepZ = reach;
    sign->valueB = reach / 16;
    if (reach > 0x4f2) {
        reach = 0x4f2;
    }
    sign->valueC = 0;
    sign->stepC = (reach << 12) / 250 / 8;
    sign->valueD = target;
}

/* WHAT IT DOES: Draws the sign of Silence, which spins up in front of the target and then sinks
 *      into it.
 * HOW: For 8 frames it grows and makes one full turn. It stands until frame 12, then moves to
 *      the target and fades by 8 each frame, using the see-through model. The hit is shown on
 *      frame 20 and the task ends on frame 28. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005816AE ff7 DrawSilenceSign */
void DrawSilenceSign(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 ahead[2];
    s16 aheadZ;
    int unusedWord;
    int facingMatrix[8];
    int curMatrix[4];
    int matrixShiftHere[1];
    int shiftYZSpace[2];
    int notUsed;
    s16 facing[2];
    s16 theFacingZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = task->stepY;
    angleZ = task->stepX;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)curMatrix);
    facing[0] = 0;
    facing[1] = task->stepY;
    theFacingZ = 0;
    PsxRotMatrix((EffectScratchVector *)facing, (PsxTurnMatrix *)facingMatrix);
    ahead[0] = 0;
    ahead[1] = 0;
    aheadZ = -task->stepZ;
    PsxApplyMatrix((PsxMatrix *)facingMatrix, (EffectScratchVector *)ahead, (PsxVectorResult *)((char *)matrixShiftHere + 2));
    *(int *)((char *)matrixShiftHere + 2) += task->x;
    *(int *)((char *)shiftYZSpace + 2) += task->y;
    *(int *)((char *)shiftYZSpace + 6) += task->z;
    scaleZ = task->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, silenceDrawings);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 12) {
        request->flags = 8;
        request->fade -= task->frame * 8 + (-96);
        request->model = GetDrawingOfSet(1, silenceDrawings);
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 28) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame == 20) {
            ShowTargetHit(task->valueD);
        }
        if (task->frame < 8) {
            task->stepX += 512;
            task->valueC += task->stepC;
        } else if (task->frame >= 12) {
            task->stepZ -= task->valueB;
        }
        task->frame++;
    }
}
