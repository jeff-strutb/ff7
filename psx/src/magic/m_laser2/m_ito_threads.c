/* The same code as magic/m_ito/threads.c, with the addresses of m_laser2 (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#include "ff7.h"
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
extern ActorState battleModels[];
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern s32 StartEffectTask(void (*task)(void));
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX;                  /* 0C */
    s16 stepY;                  /* 0E: often an angle */
    s16 stepZ;                  /* 10 */
    s16 valueB;                 /* 12: often how fast that angle grows */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18 */
    s16 stepD;                  /* 1A */
    s16 valueE;                 /* 1C: often which one of several it is */
    s16 valueF;                 /* 1E */
} ShownEffectTask;
#undef battleModels
typedef struct {
    u8 unk000[0x2B];
    u8 centerPart;              /* 02B */
    u8 unk02C[7];
    u8 launchPart;              /* 033: where what it throws starts */
    u8 unk034;                  /* 034 */
    u8 heldPart;                /* 035: the part it is held by */
    u8 unk036[0xB66];
} ActorParts;
extern ActorParts battleModels[];
extern void GetBlueLaserRayPlace(ShownEffectTask *task, SVECTOR *end);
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
extern MovingEffectTask effect_tasks[];
#define START_TASK(run) ((ShownEffectTask *)&effect_tasks[StartEffectTask(run)])
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern s16 blue_laser_winding_side;
extern void RunBlueLaserPieces(void);
extern void RunBlueLaserEffect(void);
extern void StartBlueLaserOnTarget(s32 target, s32 caster);
void RunBlueLaserPieces(void);
void RunBlueLaserEffect(void);

/*
 * @routine m_laser2 801B065C GetBlueLaserRayPlace
 * WHAT IT DOES: Gives the place of a ray's tip.
 * HOW: The tip goes round the ray's middle, level with it, at the angle and the distance the task holds.
 * Entry: the ray, where to put the place. Exit: the place.
 */
void GetBlueLaserRayPlace(ShownEffectTask *task, SVECTOR *end)
{
    end->vx = task->place.vx + (rcos(task->valueC) * task->valueD >> 12);
    end->vy = task->place.vy;
    end->vz = task->place.vz + (rsin(task->valueC) * task->valueD >> 12);
}

/*
 * @routine m_laser2 801B0D30 StartBlueLaserOnTarget
 * WHAT IT DOES: Starts the effect on one target.
 * HOW: It goes from the part the caster throws from to the target's middle. When that is forward, the rays go round the other way.
 * Entry: the target, the caster. Exit: two running tasks.
 */
void StartBlueLaserOnTarget(s32 target, s32 caster)
{
    ShownEffectTask *task;

    task = START_TASK(RunBlueLaserEffect);
    GetActorBonePosition(caster, battleModels[caster].launchPart, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, (SVECTOR *)&task->stepX);
    task->valueE = target;
    if (task->place.vz > task->stepZ) {
        blue_laser_winding_side = -1;
    }
    StartEffectTask(RunBlueLaserPieces);
}
