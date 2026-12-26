/* The same code as magic/m_blaver/braver.c, with the addresses of m_m_break (tools/clone.py). */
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
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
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
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02: for the sprites the picture is in the upper byte */
    s16 target;                 /* 04 */
    s16 attacker;               /* 06 */
    SVECTOR place;              /* 08 */
    s16 distance;               /* 10: towards the camera, below 0 */
    u8 unk12[0xE];              /* 12 */
} BraverTask;
#define BRAVER_TASKS ((BraverTask *)effect_tasks)
void RunMindblow(void);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern u8 mindblow_textures[];
extern void MindblowPacketBufferTask(void);
void StartMindblowOnTarget(s32 target, s32 attacker);

/*
 * @routine m_m_break 801B09A0 StartMindblowOnTarget
 * WHAT IT DOES: Starts the limit break at one target.
 * HOW: The task gets the numbers of both actors.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartMindblowOnTarget(s32 target, s32 attacker)
{
    BraverTask *task;

    task = &BRAVER_TASKS[StartEffectTask(RunMindblow)];
    task->target = target;
    task->attacker = attacker;
}

/*
 * @routine m_m_break 801B0A54 StartMindblowTargets
 * WHAT IT DOES: Starts the limit break.
 * HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start it at every target.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartMindblowTargets(s32 targets, s32 attacker)
{
    EffectTexturesLoad(mindblow_textures, 0, 0, 0);
    StartEffectTask(MindblowPacketBufferTask);
    ForEachTarget(targets, attacker, 0, StartMindblowOnTarget);
}
