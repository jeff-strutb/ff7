#include "game.h"

/* WHAT IT DOES: Loads the one model of the spell Quake.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder magic/queik with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Quake is loaded. */
/* @implements 0x00581940 ff7 LoadQuake1Effect */
void LoadQuake1Effect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !quake1Drawings) {
        fileCount = 1;
        files = quake1Files;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("magic/queik", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&quake1Drawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Quake.
 * HOW: Loads the model if needed and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005819D0 ff7 StartQuake1Effect */
void StartQuake1Effect(int targets, int caster)
{
    LoadQuake1Effect();
    StartQuake1Tasks(targets, caster);
}

/* WHAT IT DOES: Starts Quake on every target of the spell and plays its sound.
 * HOW: The targets follow each other with a pause of one frame. One task changes the packet
 *      buffer of the effects each frame. The sound comes from the side where the targets stand.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005819EA ff7 StartQuake1Tasks */
void StartQuake1Tasks(int targets, int caster)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    ForEachTarget(targets, caster, 1, (int)StartQuake1OnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 71);
}

/* WHAT IT DOES: Starts the ground breaking up under one target.
 * HOW: Puts the task on the ground below the body part effects are aimed at. The full size is
 *      the target's radius plus 224, 1900 at most, and is reached in eight steps.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x00581A3C ff7 StartQuake1OnTarget */
void StartQuake1OnTarget(int target)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuake1Ground)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 4));
    task->y = 0;
    task->stepX = 0;
    task->stepY = battleActorStates[target].bodyRadius + 224;
    if (task->stepY > 0x76c) {
        task->stepY = 0x76c;
    }
    task->stepY = task->stepY / 8;
    task->stepZ = target;
}

/* WHAT IT DOES: Draws the broken ground of Quake, which swells up under the target and sinks
 *      back.
 * HOW: Grows for 8 frames, stands still until frame 14, then shrinks at the same speed. The hit
 *      is shown on frame 14 and the task ends on frame 22. A size of 600 draws the model as it
 *      is. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00581AEC ff7 DrawQuake1Ground */
void DrawQuake1Ground(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *ground;
    int myScale;
    int thisModelMatrix[4];
    int oneMatrixShift[2];
    int matrixDepth[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    ground = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)thisModelMatrix);
    *(int *)((char *)oneMatrixShift + 2) = ground->x;
    *(int *)((char *)oneMatrixShift + 6) = ground->y;
    *(int *)((char *)matrixDepth + 2) = ground->z;
    myScale = (ground->stepX << 12) / 600;
    scaleZ = myScale;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)thisModelMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisModelMatrix, (PsxMatrixNode *)thisModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisModelMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, quake1Drawings);
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (ground->frame >= 22) {
        ground->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (ground->frame == 14) {
            ShowTargetHit(ground->stepZ);
        }
        if (ground->frame < 8) {
            ground->stepX += ground->stepY;
        } else if (ground->frame >= 14) {
            ground->stepX -= ground->stepY;
        }
        ground->frame++;
    }
}
