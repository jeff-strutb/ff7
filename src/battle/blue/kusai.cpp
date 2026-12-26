#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Bad Breath, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/kusai and asks for one drawing; badBreathDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; badBreathDrawings holds the set. */
/* @implements 0x005718B0 ff7 LoadBadBreathDrawings */
void LoadBadBreathDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !badBreathDrawings) {
        fileCount = 1;
        theFileList = badBreathFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/kusai", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&badBreathDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Bad Breath.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00571940 ff7 StartBadBreathEffect */
void StartBadBreathEffect(int targets, int attacker)
{
    LoadBadBreathDrawings();
    BeginBadBreath(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of Bad Breath, notes its targets and plays its sound.
 * HOW: The first task changes the packet buffer each frame. The ring of clouds begins again at
 *      its first place. The actor that uses the skill is not used.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0057195A ff7 BeginBadBreath */
void BeginBadBreath(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpBadBreath);
    badBreathTargets = targets;
    badBreathNextCloud = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 162);
}

/* WHAT IT DOES: Sets up the task that runs Bad Breath, in the middle of the targets.
 * HOW: Ends itself at once. The new task gets the middle of the targets, a height of 1344 above
 *      the ground, the half and the full width of the smell, its height and the size of a
 *      cloud.
 * Entry: badBreathTargets.
 * Exit: nothing; the running task is started. */
/* @implements 0x005719B8 ff7 SetUpBadBreath */
void SetUpBadBreath(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBadBreath)];
    GetTargetsCentre(badBreathTargets, (PointWork *)((int)task + 4));
    task->y = 0xfac0;
    task->stepX = 0x8c0;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->y >> 1);
    task->valueB = task->stepZ * 2 + task->stepZ;
    task->stepZ += task->stepZ;
    task->valueC = 0x27d2;
}

/* WHAT IT DOES: Runs Bad Breath: makes the clouds around the targets and shows the hits.
 * HOW: Frames 2 to 32 each write four clouds into the ring of 222, at a random place and with a
 *      random size, and start a task that draws them. The hits are shown at frame 40 and the
 *      effect ends at 48.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x00571A76 ff7 RunBadBreath */
void RunBadBreath(void)
{
    MovingEffectTask *task;
    ShownEffectTask *drawTask;
    int mySize;
    int factorValue;
    int cloud;
    int i;
    int unused;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame > 1 && task->frame < 33) {
            cloud = badBreathNextCloud;
            drawTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBadBreathClouds)];
            drawTask->valueD = cloud;
            for (i = 0; i < 4; i++) {
                factorValue = rand() % 0x1000 + 0x800;
                badBreathClouds[cloud].x = task->x + rand() % task->stepY - task->stepX;
                badBreathClouds[cloud].y = task->y - rand() % task->valueB + task->stepZ;
                badBreathClouds[cloud].z = task->z + rand() % task->stepY - task->stepX;
                mySize = task->valueC * factorValue >> 12;
                badBreathClouds[cloud].size = mySize;
                cloud++;
                if (cloud >= 222) {
                    cloud = 0;
                }
            }
            badBreathNextCloud = cloud;
        }
        if (task->frame == 40) {
            for (i = 0; i < 10; i++) {
                if (badBreathTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 48) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the four clouds of one frame of Bad Breath.
 * HOW: Plays one frame of the animation each frame and ends at frame 11.
 * Entry: the running task, which holds the first of its clouds.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00571C6B ff7 DrawBadBreathClouds */
void DrawBadBreathClouds(void)
{
    ShownEffectTask *task;
    int cloud;
    int i;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    badBreathCloudFrame = task->frame;
    cloud = task->valueD;
    badBreathCloudAnimation = GetSecondOfSet(0, badBreathDrawings);
    badBreathCloudTexture = GetSpriteOfSet(0, badBreathDrawings);
    for (i = 0; i < 4; i++) {
        PlaceScaledBillboard((EffectScratchVector *)(cloud * 16 + (int)&badBreathClouds[0].x), badBreathClouds[cloud].size, -(badBreathClouds[cloud].size >> 2));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&badBreathCloudAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        cloud++;
        if (cloud >= 222) {
            cloud = 0;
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
