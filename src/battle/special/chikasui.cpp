#include "game.h"

/* WHAT IT DOES: Loads the drawings of the ground water: one sprite from the folder
 *      SPECIAL/CHIKASUI.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0053FE00 ff7 LoadGroundWaterDrawings */
void LoadGroundWaterDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !groundWaterDrawings) {
        fileCount = 1;
        files = groundWaterFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/CHIKASUI", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&groundWaterDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the ground water, an attack of an enemy: a fountain of drops sprays up
 *      at the attacker.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0053FE90 ff7 PlayGroundWater */
void PlayGroundWater(int targetMask, int attacker)
{
    LoadGroundWaterDrawings();
    StartGroundWater(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task of every target and the sound of the ground water.
 * HOW: The targets follow each other with a pause of 4. All 300 drops are marked as free.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0053FEAA ff7 StartGroundWater */
void StartGroundWater(int targetMask, int attacker)
{
    s16 index;

    ForEachTarget(targetMask, attacker, 4, (int)StartGroundWaterOnTarget);
    PlayBattleSoundAtActor(267, attacker, 64);
    for (index = 0; index < 300; index++) {
        groundWaterDrops[index].active = 0;
    }
}

/* WHAT IT DOES: Starts the task of the ground water for one target.
 * HOW: The place at the attacker where the fountain stands goes to a global that all targets
 *      share.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x0053FF0F ff7 StartGroundWaterOnTarget */
void StartGroundWaterOnTarget(int target, int attacker)
{
    ShownEffectTask *task;
    int unused;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunGroundWater)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)&groundWaterFountainX);
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 12));
    task->valueD = target;
}

/* WHAT IT DOES: Runs the ground water on one target.
 * HOW: Frame 0 starts the fountain, frame 60 tells the battle of the hit; the task ends at 70.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053FF85 ff7 RunGroundWater */
void RunGroundWater(void)
{
    int newTask;
    int curUnused[2];
    ShownEffectTask *task;
    int unused[2];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            newTask = StartEffectTask((int)RunGroundWaterFountain) * 32 + (int)&effectTasks[0].state;
        }
        if (task->frame == 60) {
            ShowTargetHit(task->valueD);
        }
        task->frame++;
        if (task->frame == 70) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws and moves the drops of the fountain and lets new ones start.
 * HOW: Draws all drops first. For 60 frames new drops start, 13 at first and fewer and fewer,
 *      at random places within 200 of the middle and with a random way outwards. A drop is
 *      pulled down by 20 a frame. Once it has passed its highest point it fades for 16 frames.
 *      The task ends when no drop is left.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00540018 ff7 RunGroundWaterFountain */
void RunGroundWaterFountain(void)
{
    s16 liveCount;
    GroundWaterDrop *drop;
    s16 slot;
    s16 oldSpeed;
    EffectTask *taskNow;
    s16 distance;
    s16 oneAngle;

    taskNow = &effectTasks[currentEffectTask];
    groundWaterDropAnimation = GetSecondOfSet(0, groundWaterDrawings);
    groundWaterDropTexture = GetSpriteOfSet(0, groundWaterDrawings);
    for (slot = 0; slot < 300; slot++) {
        if (groundWaterDrops[slot].active == 1) {
            groundWaterDropBlue = 128 - groundWaterDrops[slot].fadeAge * 8;
            groundWaterDropGreen = groundWaterDropBlue;
            groundWaterDropRed = groundWaterDropGreen;
            PlaceScaledBillboard((EffectScratchVector *)(slot * 24 + (int)groundWaterDropPlaces), groundWaterDrops[slot].size, 0);
            groundWaterPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&groundWaterDropAnimation, battleOrderingTable + 112, 12, groundWaterPacketPointer);
        }
    }
    if (battlePaused) {
    } else {
        if (taskNow->frame < 60) {
            for (slot = 0; slot < (60 - taskNow->frame) / 5 + 1; slot++) {
                drop = NewGroundWaterDrop();
                if ((u32)drop > 0) {
                    oneAngle = rand() % 0x1000;
                    distance = rand() % 200;
                    drop->x = groundWaterFountainX + (PsxCos(oneAngle) * distance >> 12);
                    drop->z = groundWaterFountainZ + (PsxSin(oneAngle) * distance >> 12);
                    drop->y = groundWaterFountainY;
                    oneAngle = rand() % 0x1000;
                    distance = rand() % 100;
                    drop->stepX = PsxCos(oneAngle) * distance >> 12;
                    drop->stepZ = PsxSin(oneAngle) * distance >> 12;
                    drop->stepY = (PsxSin(taskNow->frame * 0x400) * 20 >> 12) + taskNow->frame * 2 + (-350);
                    drop->size = rand() % 4 * 512 + 0x800;
                }
            }
        }
        slot = 0;
        liveCount = 0;
        for (drop = (GroundWaterDrop *)&groundWaterDrops[0].active; slot < 300; slot++) {
            if (drop->active == 1) {
                drop->x += drop->stepX;
                drop->y += drop->stepY;
                drop->z += drop->stepZ;
                oldSpeed = drop->stepY;
                drop->stepY += 20;
                if (!drop->fadeAge) {
                    if (oldSpeed < 0 && drop->stepY >= 0) {
                        drop->fadeAge = 1;
                    }
                } else {
                    drop->fadeAge++;
                    if (drop->fadeAge == 16) {
                        drop->active = 0;
                    }
                }
                liveCount++;
            }
            drop++;
        }
        taskNow->frame++;
        if (taskNow->frame > 60 && !liveCount) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Takes a free place in the list of drops.
 * HOW: Looks through the 300 places, marks the first free one as used and sets its fading to 0.
 * Entry: nothing.
 * Exit: the drop, or 0 when all places are taken. */
/* @implements 0x005403FD ff7 NewGroundWaterDrop */
GroundWaterDrop *NewGroundWaterDrop(void)
{
    s16 index;

    for (index = 0; index < 300; index++) {
        if (!groundWaterDrops[index].active) {
            groundWaterDrops[index].active = 1;
            groundWaterDrops[index].fadeAge = 0;
            return &groundWaterDrops[index];
        }
    }
    return 0;
}
