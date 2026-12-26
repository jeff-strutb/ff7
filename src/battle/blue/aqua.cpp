#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Aqualung, unless they are loaded already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/aqua and asks for one drawing; aqualungDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; aqualungDrawings holds the set. */
/* @implements 0x00573690 ff7 LoadAqualungDrawings */
void LoadAqualungDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !aqualungDrawings) {
        fileCount = 1;
        theFileList = aqualungFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/aqua", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&aqualungDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Aqualung.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00573720 ff7 StartAqualungEffect */
void StartAqualungEffect(int targets, int attacker)
{
    LoadAqualungDrawings();
    BeginAqualung(targets, attacker);
}

/* WHAT IT DOES: Notes the targets of Aqualung, starts its first task and plays its sound.
 * HOW: The ring of bubbles begins again at its first place. The actor that uses the skill is
 *      not used.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0057373A ff7 BeginAqualung */
void BeginAqualung(int targets, int attacker)
{
    StartEffectTask((int)SetUpAqualung);
    aqualungTargets = targets;
    aqualungNextBubble = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 157);
}

/* WHAT IT DOES: Sets up the task that runs Aqualung, in the middle of the targets.
 * HOW: Ends itself at once. The new task gets the middle of the targets, a height of 1536 above
 *      the ground, the half and the full width of the cloud of bubbles, its height and the size
 *      of a bubble.
 * Entry: aqualungTargets.
 * Exit: nothing; the running task is started. */
/* @implements 0x0057377A ff7 SetUpAqualung */
void SetUpAqualung(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunAqualung)];
    GetTargetsCentre(aqualungTargets, (PointWork *)((int)task + 4));
    task->y = 0xfa00;
    task->stepX = 0xa00;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->y >> 1);
    task->valueB = task->stepZ * 2 + task->stepZ;
    task->stepZ += task->stepZ;
    task->valueC = 0xbb3;
}

/* WHAT IT DOES: Runs Aqualung: makes the bubbles, colours the stage blue and shows the hits.
 * HOW: Frames 2 to 32 each write two bubbles into the ring of 222, at a random place around the
 *      targets and with a random size, and start a task that draws them. The stage fades to
 *      dark blue in 8 frames and back from frame 40, when the hits are shown. Frame 48 ends the
 *      effect.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x00573838 ff7 RunAqualung */
void RunAqualung(void)
{
    MovingEffectTask *thisTask;
    ShownEffectTask *bubbleTaskHeld;
    int fullSize;
    int sizeFactor;
    int place;
    int number;
    s16 fadeLevel;

    if (battlePaused) {
    } else {
        thisTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (thisTask->frame > 1 && thisTask->frame < 33) {
            place = aqualungNextBubble;
            bubbleTaskHeld = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawAqualungBubbles)];
            bubbleTaskHeld->valueD = place;
            for (number = 0; number < 2; number++) {
                sizeFactor = rand() % 0x1000 + 0x800;
                aqualungBubbles[place].x = thisTask->x + rand() % thisTask->stepY - thisTask->stepX;
                aqualungBubbles[place].y = thisTask->y - rand() % thisTask->valueB + thisTask->stepZ;
                aqualungBubbles[place].z = thisTask->z + rand() % thisTask->stepY - thisTask->stepX;
                fullSize = thisTask->valueC * sizeFactor >> 12;
                aqualungBubbles[place].fullSize = fullSize;
                aqualungBubbles[place].size = 0;
                aqualungBubbles[place].growStep = fullSize / 6;
                aqualungBubbles[place].shrinkStep = fullSize / 6;
                place++;
                if (place >= 222) {
                    place = 0;
                }
            }
            aqualungNextBubble = place;
        }
        if (thisTask->frame < 8) {
            stageColourGreen = 0;
            stageColourRed = stageColourGreen;
            stageColourBlue = 48;
            fadeLevel = thisTask->frame * 384;
        } else if (thisTask->frame >= 40) {
            fadeLevel = 0xc00 - (thisTask->frame - 40) * 384;
            if (fadeLevel < 0) {
                fadeLevel = 0;
            }
        } else {
            fadeLevel = 0xc00;
        }
        if (thisTask->frame == 40) {
            for (number = 0; number < 10; number++) {
                if (aqualungTargets & 1 << number) {
                    ShowTargetHit(number);
                }
            }
        }
        if (thisTask->frame >= 48) {
            fadeLevel = 0;
            stageColourBlue = fadeLevel;
            thisTask->state = 0xffff;
        }
        stageFadeLevel = fadeLevel;
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws the two bubbles of one frame while they grow and shrink.
 * HOW: Each bubble grows for 6 frames, has its full size in the next one and shrinks after
 *      that. The size is held between 0 and 0x7000. The task ends after 13 frames.
 * Entry: the running task, which holds the first of its bubbles.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00573AFB ff7 DrawAqualungBubbles */
void DrawAqualungBubbles(void)
{
    ShownEffectTask *running;
    int bubble;
    int i;

    running = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bubble = running->valueD;
    aqualungBubbleAnimation = GetSecondOfSet(0, aqualungDrawings);
    aqualungBubbleTexture = GetSpriteOfSet(0, aqualungDrawings);
    for (i = 0; i < 2; i++) {
        PlaceScaledBillboard((EffectScratchVector *)(bubble * 16 + (int)&aqualungBubbles[0].x), aqualungBubbles[bubble].size, -(aqualungBubbles[bubble].size >> 2));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&aqualungBubbleAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        if (!battlePaused) {
            if (running->frame < 6) {
                aqualungBubbles[bubble].size += aqualungBubbles[bubble].growStep;
                if (aqualungBubbles[bubble].size > 0x7000) {
                    aqualungBubbles[bubble].size = 0x7000;
                }
            } else if (running->frame >= 7) {
                aqualungBubbles[bubble].size -= aqualungBubbles[bubble].shrinkStep;
                if (aqualungBubbles[bubble].size < 0) {
                    aqualungBubbles[bubble].size = 0;
                }
            } else {
                aqualungBubbles[bubble].size = aqualungBubbles[bubble].fullSize;
            }
        }
        bubble++;
        if (bubble >= 222) {
            bubble = 0;
        }
    }
    if (running->frame >= 13) {
        running->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        running->frame++;
    }
}
