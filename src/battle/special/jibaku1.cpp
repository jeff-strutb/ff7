#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      JIBAKU1, blowing oneself up, unless they are there already.
 * HOW: Asks for the one file of the folder SPECIAL/JIBAKU1 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00552960 ff7 LoadJibaku1Drawings */
void LoadJibaku1Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !jibaku1Set) {
        fileCount = 1;
        drawings = jibaku1Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/JIBAKU1", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&jibaku1Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy that blows itself up. The game's name for its
 *      files is JIBAKU1, blowing oneself up.
 * HOW: Loads the drawing, starts the effect on each target with 4 frames between them and plays
 *      sound 124 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005529F0 ff7 StartJibaku1Effect */
void StartJibaku1Effect(int targets, int attacker)
{
    LoadJibaku1Drawings();
    ForEachTarget(targets, attacker, 4, (int)StartJibaku1OnTarget);
    PlayBattleSoundAtActor(124, attacker, 0);
}

/* WHAT IT DOES: Starts the blast of the Jibaku1 attack for one target.
 * HOW: The task gets the middle of the attacker and the number of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00552A22 ff7 StartJibaku1OnTarget */
void StartJibaku1OnTarget(s16 target, int attacker)
{
    ShownEffectTask *started;

    started = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunJibaku1)];
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)((int)started + 4));
    started->valueC = target;
}

/* WHAT IT DOES: Runs the Jibaku1 attack on one target frame by frame.
 * HOW: The target is hit at once. For 10 frames one blast a frame appears round the attacker.
 *      Ends after 20 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00552A74 ff7 RunJibaku1 */
void RunJibaku1(void)
{
    EffectTask *started;
    int spare[2];
    ShownEffectTask *current;
    int unused;

    current = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (current->frame >= 0 && current->frame < 10) {
            started = &effectTasks[StartEffectTask((int)DrawJibaku1Blast)];
            started->x = current->x + rand() % 1000 + (-500);
            started->y = current->y + rand() % 1000 + (-500);
            started->z = current->z + rand() % 1000 + (-500);
        }
        if (!current->frame) {
            ShowTargetHit(current->valueC);
        }
        current->frame++;
        if (current->frame == 20) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one blast of the Jibaku1 attack.
 * HOW: The picture faces the camera at twice its size, shows one frame after the other and ends
 *      after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00552B84 ff7 DrawJibaku1Blast */
void DrawJibaku1Blast(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    jibaku1BlastSprite = GetSecondOfSet(0, jibaku1Set);
    jibaku1BlastTexture = GetSpriteOfSet(0, jibaku1Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    jibaku1BlastFrame = task->frame;
    jibaku1PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibaku1BlastSprite, battleOrderingTable + 112, 12, jibaku1PacketPointer);
    if (battlePaused) {
    } else if (jibaku1BlastSprite) {
        task->frame++;
        if (task->frame >= jibaku1BlastSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
