#include "game.h"

/* WHAT IT DOES: Loads the one sprite of the spell Toad.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/TODO with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Toad is loaded. */
/* @implements 0x00574A70 ff7 LoadToadEffect */
void LoadToadEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !toadDrawings) {
        fileCount = 1;
        files = toadFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/TODO", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&toadDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Toad.
 * HOW: Hands over to the routine that starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00574B00 ff7 StartToadEffect */
void StartToadEffect(int targets, int caster)
{
    StartToadTasks(targets, caster);
}

/* WHAT IT DOES: Starts Toad on every target of the spell and plays its sound.
 * HOW: Loads the sprite if needed. The targets follow each other with a pause of one frame. One
 *      task changes the packet buffer of the effects each frame. The sound comes from the side
 *      where the targets stand.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00574B15 ff7 StartToadTasks */
void StartToadTasks(int targets, int caster)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    LoadToadEffect();
    ForEachTarget(targets, caster, 1, (int)StartToadOnTarget);
    toadNextPuff = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 308);
}

/* WHAT IT DOES: Starts the puffs of Toad round one target.
 * HOW: They spread over the target's radius plus 224, 1266 at most, to all sides, and from the
 *      ground to twice the height of the body part effects are aimed at. Their size follows the
 *      same length.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x00574B79 ff7 StartToadOnTarget */
void StartToadOnTarget(int target)
{
    MovingEffectTask *task;
    int spread;

    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunToad)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 4));
    spread = battleActorStates[target].bodyRadius + 224;
    if (spread > 0x4f2) {
        spread = 0x4f2;
    }
    task->stepX = spread;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->y * 2);
    task->valueC = (spread << 12) / 450;
    task->valueD = target;
}

/* WHAT IT DOES: Hides one target behind puffs while it changes, and shows the hit.
 * HOW: Frames 2 to 27 each start four puffs at random places with chance sizes, half to one and
 *      a half times the usual one. Their places are written into a list that goes round after
 *      444; one task draws all four. The hit is shown on frame 12 and the task ends on frame
 *      40. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00574C37 ff7 RunToad */
void RunToad(void)
{
    MovingEffectTask *task;
    ShownEffectTask *puffs;
    int sizeFactorHeld;
    int slot;
    int indexValue;
    int unused;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame > 1 && task->frame < 28) {
            slot = toadNextPuff;
            puffs = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawToadPuffs)];
            puffs->valueD = slot;
            for (indexValue = 0; indexValue < 4; indexValue++) {
                sizeFactorHeld = rand() % 0x1000 + 0x800;
                toadPuffs[slot].x = task->x + rand() % task->stepY - task->stepX;
                toadPuffs[slot].y = -(rand() % task->stepZ);
                toadPuffs[slot].z = task->z + rand() % task->stepY - task->stepX;
                toadPuffs[slot].size = task->valueC * sizeFactorHeld >> 12;
                slot++;
                if (slot >= 444) {
                    slot = 0;
                }
            }
            toadNextPuff = slot;
        }
        if (task->frame == 12) {
            ShowTargetHit(task->valueD);
        }
        if (task->frame >= 40) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws four puffs of Toad that began on the same frame.
 * HOW: Each puff faces the camera, moved a quarter of its size towards it, and shows one
 *      picture of the sprite each frame. The task ends after 12 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00574DE1 ff7 DrawToadPuffs */
void DrawToadPuffs(void)
{
    ShownEffectTask *task;
    int slot;
    int indexKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    toadPuffAnimation = GetSecondOfSet(0, toadDrawings);
    toadPuffTexture = GetSpriteOfSet(0, toadDrawings);
    toadPuffFrame = task->frame;
    slot = task->valueD;
    for (indexKept = 0; indexKept < 4; indexKept++) {
        PlaceScaledBillboard((EffectScratchVector *)((int)&toadPuffs[0].x + slot * 8), toadPuffs[slot].size, -(toadPuffs[slot].size >> 2));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&toadPuffAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        slot++;
        if (slot >= 444) {
            slot = 0;
        }
    }
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}
