#include "game.h"

/* WHAT IT DOES: Loads the pictures of Boost Jump, Cid's first limit break.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 2 entries from the folder `limit3/b_jump` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004B29C0 ff7 LoadBoostJumpDrawings */
void LoadBoostJumpDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !boostJumpDrawings) {
        fileCount = 2;
        theFileList = boostJumpFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT3/B_JUMP", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&boostJumpDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Boost Jump; it stands in the table of limit break effects.
 * HOW: Loads the drawings and starts the effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004B2A50 ff7 StartBoostJumpAction */
int StartBoostJumpAction(int targets, int attacker)
{
    LoadBoostJumpDrawings();
    StartBoostJump(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Boost Jump for every target.
 * HOW: The targets follow one another with a pause of four frames.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the tasks run. */
/* @implements 0x004B2A6C ff7 StartBoostJump */
void StartBoostJump(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 4, (int)StartBoostJumpOnTarget);
}

/* WHAT IT DOES: Starts the effect of Boost Jump on one target.
 * HOW: The task is given the middle of the target's body, the target and the attacker.
 * Entry: the target; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004B2A88 ff7 StartBoostJumpOnTarget */
void StartBoostJumpOnTarget(int victim, s16 attacker)
{
    EffectTask *newTask;

    newTask = &effectTasks[StartEffectTask((int)DirectBoostJumpTask)];
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)newTask + 12));
    newTask->target = victim;
    newTask->otherActor = attacker;
}

/* WHAT IT DOES: Directs Boost Jump on one target: the sounds, the ring of dust, the mark and
 *      the burst of the hit.
 * HOW: The jump sounds at frame 32. At frame 58, when the spear strikes, sixteen puffs of dust
 *      go off in all directions and the hit mark 33 is shown. The burst and the hit follow at
 *      frame 68, and the task ends at frame 100.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B2AE5 ff7 DirectBoostJumpTask */
void DirectBoostJumpTask(void)
{
    MovingEffectTask *newTask;
    s16 i;
    MovingEffectTask *effect;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (effect->frame == 32) {
            PlayBattleSoundAtActor(48, effect->otherActor, 0);
        }
        if (effect->frame == 58) {
            for (i = 0; i < 16; i++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBoostJumpDustTask)];
                newTask->x = effect->stepX;
                newTask->y = 0;
                newTask->z = effect->stepZ;
                newTask->stepX = PsxSin(i * 256) * 200 >> 12;
                newTask->stepZ = PsxCos(i * 256) * 200 >> 12;
                newTask->stepY = -rand() % 200;
            }
            StartHitMarkScaled(effect->target, 33, 0x1000);
            PlayBattleSoundAtActor(346, effect->otherActor, 0);
        }
        if (effect->frame == 68) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBoostJumpHitTask)];
            newTask->x = effect->stepX;
            newTask->y = effect->stepY;
            newTask->z = effect->stepZ;
            ShowTargetHit(effect->target);
            PlayBattleSoundAtActor(321, effect->otherActor, 0);
        }
        effect->frame++;
        if (effect->frame == 100) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the burst of a hit of Boost Jump.
 * HOW: The picture faces the camera at a fixed size and runs until its animation is over.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B2CCC ff7 DrawBoostJumpHitTask */
void DrawBoostJumpHitTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    boostJumpHitAnimation = GetSecondOfSet(1, boostJumpDrawings);
    boostJumpHitTexture = GetSpriteOfSet(1, boostJumpDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    boostJumpHitFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&boostJumpHitAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && boostJumpHitAnimation) {
        task->frame++;
        if (task->frame == boostJumpHitAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a puff of dust of Boost Jump and moves it on.
 * HOW: The picture faces the camera at a fixed size, moves in a straight line and runs until
 *      its animation is over.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B2D9D ff7 DrawBoostJumpDustTask */
void DrawBoostJumpDustTask(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    boostJumpDustAnimation = GetSecondOfSet(0, boostJumpDrawings);
    boostJumpDustTexture = GetSpriteOfSet(0, boostJumpDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    boostJumpDustFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&boostJumpDustAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (boostJumpDustAnimation) {
            task->frame++;
            if (task->frame == boostJumpDustAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}
