/* The same code as magic/m_dejon/remove_hole.c, with the addresses of m_heart2 (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern s16 current_effect_task;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern s32 StartEffectTask(void (*task)(void));
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern s32 StartDrawTask(void (*task)(void));
#define PULL_FRAMES 30
extern void EndActorSpecialLook(u8 actor);

/*
 * @routine m_heart2 801B1518 PullTargetIntoHeartVortex
 * WHAT IT DOES: Draws one actor into the vortex.
 * HOW: Over 30 frames the actor gets smaller down to nothing and moves on by the step. Then its place and size are put back and its special
 *      look ends.
 * Entry: nothing; the running task holds the first place, the step, the first size in valueC and the actor in stepC. Exit: the actor's record.
 */
void PullTargetIntoHeartVortex(void)
{
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    if (battle_paused) {
        return;
    }
    frame = task->frame;
    if (frame < PULL_FRAMES) {
        battleModels[task->stepC].scale = task->valueC + (0 - task->valueC) * frame / PULL_FRAMES;
    } else {
        battleModels[task->stepC].place = task->place;
        battleModels[task->stepC].scale = task->valueC;
        EndActorSpecialLook(task->stepC);
        task->state = -1;
        return;
    }
    battleModels[task->stepC].place.vx += task->step.vx;
    battleModels[task->stepC].place.vy += task->step.vy;
    battleModels[task->stepC].place.vz += task->step.vz;
    task->frame++;
}
