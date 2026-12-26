#include "game.h"

/* WHAT IT DOES: Loads the drawings of the crackle of destruction: 2 sprites from the folder
 *      SPECIAL/HAKAI.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x005396E0 ff7 LoadDestructionCrackleDrawings */
void LoadDestructionCrackleDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !destructionCrackleDrawings) {
        fileCount = 2;
        files = destructionCrackleFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/HAKAI", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&destructionCrackleDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the crackle of destruction, an attack of an enemy: electricity crackles
 *      all over the target while the screen flickers blue.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00539770 ff7 PlayDestructionCrackle */
void PlayDestructionCrackle(int targetMask, int attacker)
{
    LoadDestructionCrackleDrawings();
    StartDestructionCrackle(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task of every target and the sound of the crackle of destruction.
 * HOW: The targets follow each other with a pause of 4.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0053978A ff7 StartDestructionCrackle */
void StartDestructionCrackle(int targetMask, int attacker)
{
    ForEachTarget(targetMask, attacker, 4, (int)StartDestructionCrackleOnTarget);
    PlayBattleSoundAtActor(390, attacker, 0);
}

/* WHAT IT DOES: Starts the task of the crackle of destruction for one target.
 * HOW: The task keeps the target and the attacker.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x005397BA ff7 StartDestructionCrackleOnTarget */
void StartDestructionCrackleOnTarget(s16 targetArg, s16 attacker)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunDestructionCrackle)];
    task->target = targetArg;
    task->otherActor = attacker;
}

/* WHAT IT DOES: Runs the crackle of destruction on one target frame by frame.
 * HOW: Brightens the screen with blue, 32 and 64 in turn, also while the battle is paused. In
 *      each of the first 22 frames a spark of random size starts near a random body part of the
 *      target. Frame 30 tells the battle of the hit and ends the task.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005397F3 ff7 RunDestructionCrackle */
void RunDestructionCrackle(void)
{
    s16 theBlueLight;
    ShownEffectTask *spark;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    theBlueLight = task->frame % 2 * 32 + 32;
    battlePacketPointer = AddScreenColour(0, 0, theBlueLight);
    if (battlePaused) {
        return;
    }
    if (task->frame < 22) {
        spark = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDestructionCrackleSpark)];
        GetActorBonePosition(task->target, rand() % battleActorStates[task->target].partCount, (PointWork *)((int)spark + 4));
        spark->x += rand() % 400 - 200;
        spark->y += rand() % 400 - 200;
        spark->z += rand() % 400 - 200;
        spark->valueD = rand() % 0x1000 + 0x1800;
        spark->stepC = rand() % 2;
    }
    task->frame++;
    if (task->frame == 30) {
        ShowTargetHit(task->target);
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one spark of electricity on the target.
 * HOW: One of two sprites. Goes on even while the battle is paused. Ends after the last frame
 *      of the sprite.
 * Entry: none; reads the running effect task; valueD is the size, stepC the sprite.
 * Exit: nothing. */
/* @implements 0x00539989 ff7 DrawDestructionCrackleSpark */
void DrawDestructionCrackleSpark(void)
{
    int pictures;
    int secondPicture;
    ShownEffectTask *theTask;

    theTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    pictures = 0;
    secondPicture = 1;
    PlaceScaledBillboard((EffectScratchVector *)((int)theTask + 4), theTask->valueD, 0);
    destructionCrackleSparkAnimation = GetSecondOfSet(*(int *)((char *)&pictures + theTask->stepC * 4), destructionCrackleDrawings);
    destructionCrackleSparkTexture = GetSpriteOfSet(*(int *)((char *)&pictures + theTask->stepC * 4), destructionCrackleDrawings);
    destructionCrackleSparkFrame = theTask->frame;
    destructionCracklePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&destructionCrackleSparkAnimation, battleOrderingTable + 112, 12, destructionCracklePacketPointer);
    if (destructionCrackleSparkAnimation) {
        theTask->frame++;
        if (theTask->frame >= destructionCrackleSparkAnimation->kind->frameCount) {
            theTask->state = 0xffff;
        }
    }
}
