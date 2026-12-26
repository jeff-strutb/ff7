#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KEMU1,
 *      smoke, unless they are there already.
 * HOW: Asks for the one file of the folder SPECIAL/KEMU1 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x005AFEE0 ff7 LoadKemu1Drawings */
void LoadKemu1Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !kemu1Set) {
        fileCount = 1;
        drawings = kemu1Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KEMU1", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&kemu1Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that sends a trail of smoke to its
 *      target. The game's name for its files is KEMU1, smoke.
 * HOW: Loads the drawing, starts the effect on each target with 4 frames between them and plays
 *      sound 49 from the side of the attacker.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005AFF70 ff7 StartKemu1Effect */
void StartKemu1Effect(int targets, int attacker)
{
    LoadKemu1Drawings();
    ForEachTarget(targets, attacker, 4, (int)StartKemu1OnTarget);
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(attacker * 0x1aec + (int)&battleActorStates[0].x)), 49);
}

/* WHAT IT DOES: Starts the trail of smoke of the Kemu1 attack for one target.
 * HOW: The task gets the place of the attacker's ninth attach part, a sixteenth of the way to
 *      the middle of the target and the number of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005AFFB6 ff7 StartKemu1OnTarget */
void StartKemu1OnTarget(int target, int attacker)
{
    MovingEffectTask *started;
    s16 aim[2];
    s16 placeZ;

    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKemu1)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)started + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)aim);
    started->stepX = (aim[0] - started->x) / 16;
    started->stepY = (aim[1] - started->y) / 16;
    started->stepZ = (placeZ - started->z) / 16;
    started->stepC = target;
}

/* WHAT IT DOES: Moves the head of the smoke of the Kemu1 attack to the target and hits it.
 * HOW: Each frame moves on and leaves a puff behind. After 16 frames the target gets mark 50
 *      and is hit, and the task ends. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B0082 ff7 RunKemu1 */
void RunKemu1(void)
{
    ShownEffectTask *started;
    int unused;
    MovingEffectTask *head;

    head = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    head->x += head->stepX;
    head->y += head->stepY;
    head->z += head->stepZ;
    started = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawKemu1Puff)];
    *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)head + 4);
    started->valueC = 0x2000;
    head->frame++;
    if (head->frame >= 16) {
        StartHitMark(head->stepC, 50);
        ShowTargetHit(head->stepC);
        head->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one puff of smoke of the Kemu1 attack.
 * HOW: The picture faces the camera at twice its size, shows one frame after the other and ends
 *      after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B016D ff7 DrawKemu1Puff */
void DrawKemu1Puff(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    kemu1PuffSprite = GetSecondOfSet(0, kemu1Set);
    kemu1PuffTexture = GetSpriteOfSet(0, kemu1Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, 0);
    kemu1PuffFrame = task->frame;
    kemu1PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kemu1PuffSprite, battleOrderingTable + 112, 12, kemu1PacketPointer);
    if (!battlePaused && kemu1PuffSprite) {
        task->frame++;
        if (task->frame >= kemu1PuffSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
