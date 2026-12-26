#include "game.h"

/* WHAT IT DOES: Starts the dust at the feet of an actor.
 * HOW: Takes a draw task whose state is the number of the actor. The width and height of the
 *      puffs are the scale of the actor.
 * Entry: the actor.
 * Exit: nothing; a draw task is started. */
/* @implements 0x005BE400 ff7 StartFootDust */
void StartFootDust(int actor)
{
    SmokeEffectTask *task;

    task = (SmokeEffectTask *)&drawTasks[StartDrawTask((int)FootDustTask)];
    task->state = actor;
    task->stepZ = battleActorStates[actor].scale;
    task->stepY = task->stepZ;
}

/* WHAT IT DOES: Task that lets four puffs of dust rise at the feet of an actor.
 * HOW: Takes the left and the right foot in turn, one in each frame, from two body parts the
 *      model names; -1 means that there is no such part. Each puff starts at the place of the
 *      foot, but on the ground. The task ends after four frames. It also runs while the battle
 *      is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing; up to four draw tasks are started. */
/* @implements 0x005BE452 ff7 FootDustTask */
void FootDustTask(void)
{
    int footPart;
    SmokeEffectTask *puffTask;
    int theActor;
    SmokeEffectTask *dustTask;

    dustTask = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    theActor = dustTask->state;
    footPart = *(s8 *)((char *)battleActorStates + theActor * 6892 + (dustTask->frame & 1) + 54);
    if (footPart != -1) {
        puffTask = (SmokeEffectTask *)&drawTasks[StartDrawTask((int)FootPuffTask)];
        GetActorBonePosition(theActor, footPart, (PointWork *)((int)puffTask + 4));
        puffTask->y = 0;
        puffTask->stepY = dustTask->stepY;
        puffTask->stepZ = dustTask->stepZ;
    }
    dustTask->frame++;
    if (dustTask->frame == 4) {
        dustTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Task that draws one puff of dust at a foot for eight frames.
 * HOW: Shows the picture of the frame from the effect sheet, 32 pixels wide each, facing the
 *      camera. The puff grows from its size to nearly twice that size and is moved a little
 *      towards the camera.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the puff is drawn. */
/* @implements 0x005BE519 ff7 FootPuffTask */
void FootPuffTask(void)
{
    int flagWord;
    SmokeEffectTask *puff;

    puff = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    Matrix matrix = {0, 0, 0,  0, 0, 0,  0, 0, 0x1000};
    footDustTexture = GetBattleTexture(1, battleResources);
    footDustColumn = puff->frame * 32;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)puff + 4), (EffectScratchWork *)((char *)&matrix + 18), &flagWord);
    *(int *)((char *)&matrix + 26) -= puff->stepZ >> 4;
    *(s16 *)&matrix = puff->stepY + (puff->stepY * puff->frame >> 3);
    *(s16 *)((char *)&matrix + 8) = puff->stepZ + (puff->stepZ * puff->frame >> 3);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    DrawEffectSprite((SpriteRectRequest *)footDustSprite, battleOrderingTable + 112, 12, 0);
    if (!battlePaused && puff->frame++ >= 7) {
        puff->state = 0xffff;
    }
}

/* WHAT IT DOES: Starts a puff of dust at a point with a width and a height.
 * HOW: Copies the point into a new draw task.
 * Entry: the address of the point, the width, the height.
 * Exit: nothing; a draw task is started. */
/* @implements 0x005BE686 ff7 StartDustPuff */
void StartDustPuff(int place, s16 width, s16 height)
{
    SmokeEffectTask *task;

    task = (SmokeEffectTask *)&drawTasks[StartDrawTask((int)DustPuffTask)];
    *(Block8 *)((char *)task + 4) = *(Block8 *)place;
    task->stepY = width;
    task->stepZ = height;
}

/* WHAT IT DOES: Task that draws a puff of dust for eight frames.
 * HOW: Shows the picture of the frame from the effect sheet, 32 pixels wide each, facing the
 *      camera and moved towards it by a sixteenth of its width. The size stays the same.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the puff is drawn. */
/* @implements 0x005BE6D0 ff7 DustPuffTask */
void DustPuffTask(void)
{
    int unused;
    SmokeEffectTask *puff;

    puff = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    dustPuffTexture = GetBattleTexture(1, battleResources);
    dustPuffColumn = puff->frame * 32;
    dustPuffScaleX = puff->stepY;
    dustPuffScaleY = puff->stepZ;
    PlaceBillboard((EffectScratchVector *)((int)puff + 4), -puff->stepY >> 4, (PsxMatrix *)&dustPuffScaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)&dustPuffScaleX);
    PsxSetTransMatrix((PsxMatrixNode *)&dustPuffScaleX);
    DrawEffectSprite((SpriteRectRequest *)dustPuffSprite, battleOrderingTable + 112, 12, 0);
    if (!battlePaused && puff->frame++ >= 7) {
        puff->state = 0xffff;
    }
}

/* WHAT IT DOES: Starts a puff of dust that appears later at a place given from the actor.
 * HOW: Keeps the actor, the place, the frames to wait and the size in a new draw task.
 * Entry: the actor, the address of the place seen from the actor, the frames to wait, the
 *        width, the height.
 * Exit: nothing; a draw task is started. */
/* @implements 0x005BE7B4 ff7 StartActorDustPuff */
void StartActorDustPuff(int actor, int offset, s16 wait, s16 width, s16 height)
{
    SmokeEffectTask *task;

    task = (SmokeEffectTask *)&drawTasks[StartDrawTask((int)ActorDustPuffTask)];
    task->actor = actor;
    *(Block8 *)((char *)task + 4) = *(Block8 *)offset;
    task->stepX = wait;
    task->stepY = width;
    task->stepZ = height;
}

/* WHAT IT DOES: Task that waits and then starts a puff of dust near an actor.
 * HOW: When the frames are used up, the place is turned by the direction of the actor and added
 *      to where the actor stands at that moment. The wait stands still while the battle is
 *      paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing; a draw task is started and this one ends. */
/* @implements 0x005BE814 ff7 ActorDustPuffTask */
void ActorDustPuffTask(void)
{
    SmokeEffectTask *thePuff;
    PsxMatrix *turnMatrix;
    PointWork *offset;
    SmokeEffectTask *delayTask;

    delayTask = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    if (battlePaused) {
    } else if (!delayTask->stepX--) {
        offset = (PointWork *)GetScratchpad(0);
        turnMatrix = (PsxMatrix *)((int)offset + 8);
        thePuff = (SmokeEffectTask *)&drawTasks[StartDrawTask((int)DustPuffTask)];
        PsxRotMatrixYXZ((EffectScratchVector *)(delayTask->actor * 0x1aec + (int)&battleActorStates[0].turnX), turnMatrix);
        PsxApplyMatrixSV(turnMatrix, (EffectScratchVector *)((int)delayTask + 4), offset);
        thePuff->x = battleActorStates[delayTask->actor].x + offset->x;
        thePuff->y = battleActorStates[delayTask->actor].y + offset->y;
        thePuff->z = battleActorStates[delayTask->actor].z + offset->z;
        thePuff->stepY = delayTask->stepY;
        thePuff->stepZ = delayTask->stepZ;
        delayTask->state = 0xffff;
    }
}
