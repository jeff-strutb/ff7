/* The same code as magic/m_chikasui/ground_water.c, with the addresses of m_magma (tools/clone.py). */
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
#undef battleModels
typedef struct {
    u8 unk000[8];
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    s16 shadowOffsetZ;          /* 00C: -1 for a shadow in the actor's middle */
    s16 unk00E;
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xF];
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028: the colour it goes to as it fades */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0xA];
    u8 partFlags[0x101];        /* 03F: one for each part; how many there can be is not known */
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0x2C];
    s16 firstPartX;             /* 19C */
    s16 firstPartY;             /* 19E */
    s16 firstPartZ;             /* 1A0 */
    u8 unk1A2[0x9FA];
} ActorBody;
extern ActorBody battleModels[];
#define DROPS 300
typedef struct {
    s16 used;                   /* 00 */
    s16 fadeFrame;              /* 02: 0 until it begins to fall */
    s16 size;                   /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10 */
} WaterDrop;
extern WaterDrop magma_drops[];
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
extern s32 StartEffectTask(void (*task)(void));
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
#define FOUNTAIN_PART(actor) (battleModels[actor].unk02C[8])
extern SVECTOR magma_fountain_place;
void RunMagma(void);

/*
 * @routine m_magma 801B008C TakeMagmaDrop
 * WHAT IT DOES: Finds a free place for a drop and marks it as used.
 * HOW: Goes through the table from the front.
 * Entry: nothing. Exit: the drop, not fading yet, or NULL when all are used.
 */
WaterDrop *TakeMagmaDrop(void)
{
    s16 i;

    for (i = 0; i < DROPS; i++) {
        if (!magma_drops[i].used) {
            magma_drops[i].used = 1;
            magma_drops[i].fadeFrame = 0;
            return &magma_drops[i];
        }
    }
    return NULL;
}

/*
 * @routine m_magma 801B071C StartMagmaOnTarget
 * WHAT IT DOES: Starts the attack against one target.
 * HOW: Keeps the place of the attacker's part for the fountain, and the target's middle in the task's step.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartMagmaOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunMagma)];
    GetActorBonePosition(attacker, FOUNTAIN_PART(attacker), &magma_fountain_place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->valueD = target;
}
