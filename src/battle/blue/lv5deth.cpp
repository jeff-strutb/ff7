#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill L5 Death, unless they are loaded already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/lv5deth and asks for 2 drawings; level5DeathDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; level5DeathDrawings holds the set. */
/* @implements 0x0056EC60 ff7 LoadLevel5DeathDrawings */
void LoadLevel5DeathDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !level5DeathDrawings) {
        fileCount = 2;
        theFileList = level5DeathFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/lv5deth", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&level5DeathDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill that kills targets whose level divides by
 *      5.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0056ECF0 ff7 StartLevel5DeathEffect */
void StartLevel5DeathEffect(int targets, int attacker)
{
    LoadLevel5DeathDrawings();
    BeginLevel5Death(targets, attacker);
}

/* WHAT IT DOES: Starts the dark stage and the pictures at each target of L5 Death, and counts
 *      the targets.
 * HOW: The first task changes the packet buffer each frame. The targets follow each other by
 *      two frames.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing; level5DeathRemaining is set. */
/* @implements 0x0056ED0A ff7 BeginLevel5Death */
void BeginLevel5Death(int targets, int attacker)
{
    EffectTask *fadeTask;
    int count;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    fadeTask = &effectTasks[StartEffectTask((int)FadeStageForLevel5Death)];
    fadeTask->stepY = 0;
    ForEachTarget(targets, attacker, 2, (int)StartLevel5DeathOnTarget);
    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            count++;
        }
    }
    level5DeathRemaining = count;
}

/* WHAT IT DOES: Makes the stage dark while L5 Death is shown.
 * HOW: The stage gets darker for 8 frames and stays so until the pictures of all targets are
 *      gone; then it gets light again. Frame 53 ends the task and gives the stage its full
 *      light, whatever is still shown.
 * Entry: the running task.
 * Exit: nothing; stageFadeLevel is set. */
/* @implements 0x0056EDB2 ff7 FadeStageForLevel5Death */
void FadeStageForLevel5Death(void)
{
    EffectTask *task;
    s16 fade;

    task = &effectTasks[currentEffectTask];
    if (task->frame < 8) {
        stageColourBlue = 0;
        stageColourGreen = stageColourBlue;
        stageColourRed = stageColourGreen;
        fade = task->frame * 320;
    } else if (level5DeathRemaining <= 0) {
        if (!task->stepY) {
            task->stepY = task->frame;
        }
        fade = 0xa00 - (task->frame - task->stepY) * 320;
    } else {
        fade = 0xa00;
    }
    if (task->frame >= 53) {
        fade = 0;
        task->state = 0xffff;
    }
    stageFadeLevel = fade;
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the picture and the light of L5 Death at one target and plays the sound.
 * HOW: Both have the same size for every target.
 * Entry: the target.
 * Exit: nothing; the two tasks are started. */
/* @implements 0x0056EE99 ff7 StartLevel5DeathOnTarget */
void StartLevel5DeathOnTarget(int target)
{
    EffectTask *pictureTask;
    EffectTask *lightTask;
    int curScaledSize;
    int size;

    pictureTask = &effectTasks[StartEffectTask((int)DrawLevel5DeathPicture)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)pictureTask + 4));
    size = 900;
    curScaledSize = size << 12;
    pictureTask->stepX = curScaledSize / 500;
    pictureTask->stepY = target;
    lightTask = &effectTasks[StartEffectTask((int)DrawLevel5DeathLight)];
    *(Block8 *)((char *)lightTask + 4) = *(Block8 *)((char *)pictureTask + 4);
    lightTask->stepX = curScaledSize / 725;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)pictureTask + 4)), 170);
}

/* WHAT IT DOES: Draws the light behind the picture of L5 Death.
 * HOW: The model faces the camera. It fades in to half its strength over 8 frames, fades out
 *      from frame 37 and ends at 45.
 * Entry: the running task, with the size.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0056EF6E ff7 DrawLevel5DeathLight */
void DrawLevel5DeathLight(void)
{
    int notUsed[2];
    EffectTask *effect;
    int thisUnused[8];
    ModelDrawRequest *request;
    int unused[4];

    effect = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)effect + 4), effect->stepX, -(effect->stepX >> 3));
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, level5DeathDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0x800;
    request->texturePage = 0;
    request->palette = 0;
    if (effect->frame < 8) {
        request->fade = 0x1000 - effect->frame * 256;
    } else if (effect->frame >= 37) {
        request->fade += (effect->frame - 37) * 256;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 45) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the picture of L5 Death at one target and shows the hit.
 * HOW: Plays the eight frames of the animation over and over. The picture gets bright over 8
 *      frames and dark from frame 37. Frame 35 shows the hit; frame 45 ends the task and takes
 *      one from the number of targets that remain.
 * Entry: the running task, with the size and the target.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0056F0B3 ff7 DrawLevel5DeathPicture */
void DrawLevel5DeathPicture(void)
{
    EffectTask *task;
    u8 brightness;

    task = &effectTasks[currentEffectTask];
    level5DeathFrame = task->frame & 7;
    if (task->frame < 8) {
        brightness = task->frame * 16;
    } else if (task->frame >= 37) {
        brightness = 128 - (task->frame - 37) * 16;
    } else {
        brightness = 128;
    }
    level5DeathBlue = brightness;
    level5DeathGreen = level5DeathBlue;
    level5DeathRed = level5DeathGreen;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, -(task->stepX >> 2));
    level5DeathAnimation = GetSecondOfSet(0, level5DeathDrawings);
    level5DeathTexture = GetSpriteOfSet(0, level5DeathDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&level5DeathAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 45) {
        level5DeathRemaining--;
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame == 35) {
            ShowTargetHit(task->stepY);
        }
        task->frame++;
    }
}
