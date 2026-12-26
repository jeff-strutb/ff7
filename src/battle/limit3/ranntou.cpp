#include "game.h"

/* WHAT IT DOES: Loads the picture of Big Brawl, one of Cid's limit breaks.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 1 entries from the folder `limit3/ranntou` of the battle data, with keep kind
 *      0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004AEAD0 ff7 LoadBigBrawlDrawings */
void LoadBigBrawlDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !bigBrawlDrawings) {
        fileCount = 1;
        theFileList = bigBrawlFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT3/RANNTOU", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&bigBrawlDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Big Brawl; it stands in the table of limit break effects.
 * HOW: Loads the drawings and starts the effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004AEB60 ff7 StartBigBrawlAction */
int StartBigBrawlAction(int targets, int attacker)
{
    LoadBigBrawlDrawings();
    StartBigBrawl(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Big Brawl.
 * HOW: Notes the targets and their middle; the task is given the attacker.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004AEB7C ff7 StartBigBrawl */
void StartBigBrawl(int targets, int attacker)
{
    EffectTask *newTask;

    bigBrawlTargets = targets;
    GetTargetsCentre(targets, (PointWork *)&bigBrawlTargetX);
    newTask = &effectTasks[StartEffectTask((int)DirectBigBrawlTask)];
    newTask->otherActor = attacker;
}

/* WHAT IT DOES: Directs Big Brawl: the attacker appears beside one target after the other and
 *      strikes eight times in a cloud of dust.
 * HOW: At the eight frames of a table he is put in a random direction 1500 and the target's
 *      radius away from the next target of the list, looks at it, and the hit is shown with its
 *      number and a sound. From frame 31 to 70 two puffs of dust a frame go off from him and
 *      two more start somewhere within 4000 of the middle of the targets. The task ends at
 *      frame 80. The count of the blows is not set back here.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004AEBC6 ff7 DirectBigBrawlTask */
void DirectBigBrawlTask(void)
{
    s16 thisTarget;
    s16 targetPlace[2];
    s16 besideZ;
    MovingEffectTask *newTaskRef;
    int notUsed;
    ImpactRecord *message;
    s16 i;
    s16 oneDistance;
    EffectTask *effect;
    s16 direction;
    s16 standPlace[2];
    s16 standPlaceZ;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (bigBrawlBlowCount < 8 && effect->frame == bigBrawlBlowFrames[bigBrawlBlowCount]) {
            thisTarget = effectTargetList[bigBrawlBlowCount];
            targetPlace[0] = battleActorStates[thisTarget].x;
            targetPlace[1] = battleActorStates[thisTarget].y;
            besideZ = battleActorStates[thisTarget].z;
            direction = rand() % 0x1000;
            oneDistance = battleActorStates[thisTarget].bodyRadius + 0x5dc;
            targetPlace[0] += PsxSin(direction) * oneDistance >> 12;
            standPlace[0] = targetPlace[0];
            standPlace[1] = 0;
            besideZ += PsxCos(direction) * oneDistance >> 12;
            standPlaceZ = besideZ;
            battleActorStates[effect->otherActor].x = standPlace[0];
            battleActorStates[effect->otherActor].y = standPlace[1];
            battleActorStates[effect->otherActor].z = standPlaceZ;
            battleActorStates[effect->otherActor].turnX = 0;
            battleActorStates[effect->otherActor].turnY = direction;
            battleActorStates[effect->otherActor].turnZ = 0;
            message = NewEffectMessage(10);
            message->target = thisTarget;
            message->angle = bigBrawlBlowCount;
            PlayBattleSoundAtActor(346, thisTarget, 0);
            bigBrawlBlowCount++;
        }
        if (effect->frame >= 31 && effect->frame < 71) {
            for (i = 0; i < 2; i++) {
                newTaskRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBigBrawlDustTask)];
                newTaskRef->x = battleActorStates[effect->otherActor].x;
                newTaskRef->y = battleActorStates[effect->otherActor].y;
                newTaskRef->z = battleActorStates[effect->otherActor].z;
                direction = rand() % 0x1000;
                newTaskRef->stepX = PsxSin(direction) * 200 >> 12;
                newTaskRef->stepY = -rand() % 100;
                newTaskRef->stepZ = PsxCos(direction) * 200 >> 12;
            }
            for (i = 0; i < 2; i++) {
                newTaskRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBigBrawlDustTask)];
                direction = rand() % 0x1000;
                oneDistance = rand() % 0xfa0;
                newTaskRef->x = bigBrawlTargetX + (PsxSin(direction) * oneDistance >> 12);
                newTaskRef->y = 0;
                newTaskRef->z = bigBrawlTargetZ + (PsxCos(direction) * oneDistance >> 12);
                direction = rand() % 0x1000;
                newTaskRef->stepX = PsxSin(direction) * 100 >> 12;
                newTaskRef->stepY = -rand() % 100;
                newTaskRef->stepZ = PsxCos(direction) * 100 >> 12;
            }
        }
        effect->frame++;
        if (effect->frame == 80) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a puff of dust of Big Brawl and moves it on.
 * HOW: The picture faces the camera at a fixed size, moves in a straight line and runs until
 *      its animation is over.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004AF038 ff7 DrawBigBrawlDustTask */
void DrawBigBrawlDustTask(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    bigBrawlDustAnimation = GetSecondOfSet(0, bigBrawlDrawings);
    bigBrawlDustTexture = GetSpriteOfSet(0, bigBrawlDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    bigBrawlDustFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bigBrawlDustAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (bigBrawlDustAnimation) {
            task->frame++;
            if (task->frame >= bigBrawlDustAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}
