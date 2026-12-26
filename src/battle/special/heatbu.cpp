#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named HEATBU,
 *      unless they are there already.
 * HOW: Asks for the one file of the folder SPECIAL/HEATBU with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00532410 ff7 LoadHeatbuDrawings */
void LoadHeatbuDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !heatbuSet) {
        fileCount = 1;
        drawings = heatbuFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/heatbu", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&heatbuSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that breathes a stream of glowing puffs
 *      at its targets. The game's name for its files is HEATBU.
 * HOW: Loads the drawing first when it is not there, then starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005324A0 ff7 StartHeatbuEffect */
void StartHeatbuEffect(int targets, int attacker)
{
    LoadHeatbuDrawings();
    StartHeatbuTasks(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks and the sound of the Heatbu attack and notes who takes part.
 * HOW: Starts the task that swaps the packet buffers and the one that places the stream. Plays
 *      sound 357 from the side of the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005324BA ff7 StartHeatbuTasks */
void StartHeatbuTasks(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PlaceHeatbuStream);
    heatbuTargets = targets;
    heatbuAttacker = attacker;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 357);
}

/* WHAT IT DOES: Finds where the stream of the Heatbu attack comes from and where it goes.
 * HOW: Notes the place of the attacker's ninth attach part. The new task gets the middle of the
 *      targets, a height of 0x600 above the ground, a field 0x1000 wide to spread over and the
 *      size of a puff. The task runs only once.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00532517 ff7 PlaceHeatbuStream */
void PlaceHeatbuStream(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(heatbuAttacker, battleActorStates[heatbuAttacker].attachPart8, (PointWork *)&heatbuMouthX);
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunHeatbu)];
    GetTargetsCentre(heatbuTargets, (PointWork *)((int)task + 4));
    task->y = 0xfa00;
    task->stepX = 0x800;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->y >> 1);
    task->valueB = task->stepZ * 2 + task->stepZ;
    task->stepZ += task->stepZ;
    task->valueC = 0xa3d;
}

/* WHAT IT DOES: Runs the Heatbu attack frame by frame: the puffs, the red light and the hits.
 * HOW: Between frames 2 and 32 one puff a frame leaves the attacker for a random place over the
 *      targets. It gets there along the ground in 17 frames, and its rise is always turned
 *      upwards. The stage goes red in the first 8 frames and gets its light back from frame 47.
 *      All targets are hit on frame 45. On frame 55 sound 0 is played and the task ends. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005325FD ff7 RunHeatbu */
void RunHeatbu(void)
{
    MovingEffectTask *thisTask;
    MovingEffectTask *thePuff;
    int ownChance;
    int index;
    int goalZ;
    int goalY;
    int goalX;
    s16 fadeLevel;

    if (battlePaused) {
    } else {
        thisTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (thisTask->frame > 1 && thisTask->frame < 33) {
            for (index = 0; index < 1; index++) {
                thePuff = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeatbuPuff)];
                *(Block8 *)((char *)thePuff + 4) = *(Block8 *)&heatbuMouthX;
                goalX = thisTask->x + rand() % thisTask->stepY - thisTask->stepX;
                goalY = thisTask->y - rand() % thisTask->valueB + thisTask->stepZ;
                goalZ = thisTask->z + rand() % thisTask->stepY - thisTask->stepX;
                thePuff->stepX = (goalX - heatbuMouthX) / 17;
                thePuff->stepY = (goalY - heatbuMouthY) / 9;
                thePuff->stepZ = (goalZ - heatbuMouthZ) / 17;
                if (thePuff->stepY > 0) {
                    thePuff->stepY = -thePuff->stepY;
                }
                thePuff->valueC = 0;
                ownChance = rand() % 0x1000 + 0x800;
                thePuff->stepC = (thisTask->valueC * ownChance >> 12) / 11;
            }
        }
        if (thisTask->frame < 8) {
            stageColourRed = 32;
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            fadeLevel = thisTask->frame * 320;
        } else if (thisTask->frame >= 47) {
            fadeLevel = 0xa00 - (thisTask->frame - 47) * 320;
            if (fadeLevel < 0) {
                fadeLevel = 0;
            }
        } else {
            fadeLevel = 0xa00;
        }
        if (thisTask->frame == 45) {
            for (index = 0; index < 10; index++) {
                if (heatbuTargets & 1 << index) {
                    ShowTargetHit(index);
                }
            }
        }
        if (thisTask->frame >= 55) {
            PlayEffectSound(32, GetTargetsSoundPan(heatbuTargets), 0);
            fadeLevel = 0;
            stageColourRed = fadeLevel;
            thisTask->state = 0xffff;
        }
        stageFadeLevel = fadeLevel;
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws one puff of the Heatbu attack and moves it on.
 * HOW: Shows one fixed picture that faces the camera and is brought nearer by a quarter of its
 *      size. It flies level, starts to rise on frame 7 and slows its rise at the end. It grows
 *      for 11 frames, gets darker from frame 10 and ends on frame 18. Stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005328D3 ff7 DrawHeatbuPuff */
void DrawHeatbuPuff(void)
{
    MovingEffectTask *puff;
    u8 level;

    puff = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (puff->frame >= 10) {
        level = 128 - (puff->frame - 10) * 16;
    } else {
        level = 128;
    }
    heatbuPuffBlue = level;
    heatbuPuffGreen = heatbuPuffBlue;
    heatbuPuffRed = heatbuPuffGreen;
    PlaceScaledBillboard((EffectScratchVector *)((int)puff + 4), puff->valueC, -(puff->valueC >> 2));
    heatbuPuffSprite = GetSecondOfSet(0, heatbuSet);
    heatbuPuffTexture = GetSpriteOfSet(0, heatbuSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&heatbuPuffSprite, battleOrderingTable + 112, 12, effectPacketPointer);
    if (puff->frame >= 18) {
        puff->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (puff->frame < 17) {
            puff->x += puff->stepX;
            puff->z += puff->stepZ;
        }
        if (puff->frame >= 7) {
            puff->y += puff->stepY;
            if (puff->frame >= 16) {
                puff->stepY >>= 1;
            }
        }
        if (puff->frame < 11) {
            puff->valueC += puff->stepC;
        }
        puff->frame++;
    }
}
