#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Magic Breath, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/magikal and asks for one drawing; magicBreathDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; magicBreathDrawings holds the set. */
/* @implements 0x00573CF0 ff7 LoadMagicBreathDrawings */
void LoadMagicBreathDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !magicBreathDrawings) {
        fileCount = 1;
        theFileList = magicBreathFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/magikal", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&magicBreathDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Magic Breath.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00573D80 ff7 StartMagicBreathEffect */
void StartMagicBreathEffect(int targets, int attacker)
{
    LoadMagicBreathDrawings();
    BeginMagicBreath(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of Magic Breath, notes the actors and plays its sound.
 * HOW: The first task changes the packet buffer each frame.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00573D9A ff7 BeginMagicBreath */
void BeginMagicBreath(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpMagicBreath);
    magicBreathTargets = targets;
    magicBreathAttacker = attacker;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 156);
}

/* WHAT IT DOES: Sets up the task that runs Magic Breath, in the middle of the targets, and
 *      notes where the breath comes from.
 * HOW: Ends itself at once. The breath comes from body part 8 of the attacker. The new task
 *      gets the middle of the targets, a height of 1536 above the ground, the half and the full
 *      width of the breath there, its height and the size of a cloud.
 * Entry: magicBreathTargets and magicBreathAttacker.
 * Exit: nothing; the running task is started. */
/* @implements 0x00573DF7 ff7 SetUpMagicBreath */
void SetUpMagicBreath(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(magicBreathAttacker, battleActorStates[magicBreathAttacker].attachPart8, (PointWork *)&magicBreathSourceX);
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunMagicBreath)];
    GetTargetsCentre(magicBreathTargets, (PointWork *)((int)task + 4));
    task->y = 0xfa00;
    task->stepX = 0x800;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->y >> 1);
    task->valueB = task->stepZ * 2 + task->stepZ;
    task->stepZ += task->stepZ;
    task->valueC = 0xa3d;
}

/* WHAT IT DOES: Runs Magic Breath: sends clouds from the attacker to the targets, darkens the
 *      stage and shows the hits.
 * HOW: Frames 2 to 32 each start one cloud that goes to a random place around the targets in 17
 *      frames, always upwards. The stage gets half dark over 8 frames and light again from
 *      frame 47. The hits are shown at frame 45 and the effect ends at 55.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x00573EDD ff7 RunMagicBreath */
void RunMagicBreath(void)
{
    MovingEffectTask *running;
    MovingEffectTask *thisCloudTask;
    int sizeFactor;
    int curI;
    int goalZ;
    int goalY;
    int goalX;
    s16 fade;

    if (battlePaused) {
    } else {
        running = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (running->frame > 1 && running->frame < 33) {
            for (curI = 0; curI < 1; curI++) {
                thisCloudTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMagicBreathCloud)];
                *(Block8 *)((char *)thisCloudTask + 4) = *(Block8 *)&magicBreathSourceX;
                goalX = running->x + rand() % running->stepY - running->stepX;
                goalY = running->y - rand() % running->valueB + running->stepZ;
                goalZ = running->z + rand() % running->stepY - running->stepX;
                thisCloudTask->stepX = (goalX - magicBreathSourceX) / 17;
                thisCloudTask->stepY = (goalY - magicBreathSourceY) / 9;
                thisCloudTask->stepZ = (goalZ - magicBreathSourceZ) / 17;
                if (thisCloudTask->stepY > 0) {
                    thisCloudTask->stepY = -thisCloudTask->stepY;
                }
                thisCloudTask->valueC = 0;
                sizeFactor = rand() % 0x1000 + 0x800;
                thisCloudTask->stepC = (running->valueC * sizeFactor >> 12) / 11;
            }
        }
        if (running->frame < 8) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            fade = running->frame * 256;
        } else if (running->frame >= 47) {
            fade = 0x800 - (running->frame - 47) * 256;
            if (fade < 0) {
                fade = 0;
            }
        } else {
            fade = 0x800;
        }
        if (running->frame == 45) {
            for (curI = 0; curI < 10; curI++) {
                if (magicBreathTargets & 1 << curI) {
                    ShowTargetHit(curI);
                }
            }
        }
        if (running->frame >= 55) {
            fade = 0;
            running->state = 0xffff;
        }
        stageFadeLevel = fade;
        running->frame++;
    }
}

/* WHAT IT DOES: Draws one cloud of Magic Breath on its way to the targets.
 * HOW: The cloud moves over the ground for 17 frames and rises from frame 7, ever more slowly
 *      from frame 16. It grows for 11 frames, gets dark from frame 10 and ends at 18.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0057418B ff7 DrawMagicBreathCloud */
void DrawMagicBreathCloud(void)
{
    MovingEffectTask *task;
    u8 brightness;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame >= 10) {
        brightness = 128 - (task->frame - 10) * 16;
    } else {
        brightness = 128;
    }
    magicBreathCloudBlue = brightness;
    magicBreathCloudGreen = magicBreathCloudBlue;
    magicBreathCloudRed = magicBreathCloudGreen;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -(task->valueC >> 2));
    magicBreathCloudAnimation = GetSecondOfSet(0, magicBreathDrawings);
    magicBreathCloudTexture = GetSpriteOfSet(0, magicBreathDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&magicBreathCloudAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 18) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < 17) {
            task->x += task->stepX;
            task->z += task->stepZ;
        }
        if (task->frame >= 7) {
            task->y += task->stepY;
            if (task->frame >= 16) {
                task->stepY >>= 1;
            }
        }
        if (task->frame < 11) {
            task->valueC += task->stepC;
        }
        task->frame++;
    }
}
