/* The same code as magic/m_flame/flame_thrower.c, with the addresses of m_rollfire (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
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
extern s32 StartEffectTask(void (*task)(void));
#undef battleModels
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} SpellActorPart;
typedef struct {
    u8 unk000[0x10];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[7];
    u8 attachPart8;             /* 033: body parts an effect may hang on */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x12B];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    SpellActorPart parts[50];   /* 174 */
} SpellActor;
#define THIS_TASK(kind) ((kind *)&effect_tasks[current_effect_task])
extern SpellActor battleModels[];
extern s16 effect_task_count;
#define FLAME_BITS 200
typedef struct {
    s16 state;                  /* 00: -1 when it is free */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: where it began */
    SVECTOR way;                /* 0C: how far it flies */
    s16 height;                 /* 14: added to its height */
    s16 heightStep;             /* 16 */
    s16 heightGrowth;           /* 18 */
    s16 angle;                  /* 1A: how much of a wave it passes in twenty frames */
    s16 palette;                /* 1C */
    s16 life;                   /* 1E: its number of frames */
} FlameBit;
typedef struct {
    s16 actor;                  /* 00: the target of a single stream, the attacker of a double one; -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR way;                /* 0C */
    s16 angle;                  /* 14: how far two streams are turned apart */
    s16 angleStep;              /* 16 */
    s16 unk18[4];               /* 18 */
} StreamTask;
extern FlameBit four_flames_bits[];
void DrawFourFlamesBit(FlameBit *bit);

/*
 * @routine m_rollfire 801B0230 UpdateFourFlames
 * WHAT IT DOES: Draws all the bits of fire in each frame.
 * HOW: Goes through the list. The task ends when no bit is left and fewer than three effects' tasks are.
 * Entry: nothing. Exit: nothing.
 */
void UpdateFourFlames(void)
{
    StreamTask *task;
    s32 count;
    s32 i;

    count = 0;
    task = THIS_TASK(StreamTask);
    for (i = 0; i < FLAME_BITS; i++) {
        if (four_flames_bits[i].state != -1) {
            DrawFourFlamesBit(&four_flames_bits[i]);
            count++;
        }
    }
    if (!count && effect_task_count < 3) {
        task->actor = -1;
    }
}

/*
 * @routine m_rollfire 801B02F4 ClearFourFlames
 * WHAT IT DOES: Makes all bits of fire free.
 * HOW: Sets the state of each to -1.
 * Entry: nothing. Exit: the list is empty.
 */
void ClearFourFlames(void)
{
    s32 i;

    for (i = 0; i < FLAME_BITS; i++) {
        four_flames_bits[i].state = -1;
    }
}

/*
 * @routine m_rollfire 801B0320 TakeFourFlamesBit
 * WHAT IT DOES: Takes a free bit of fire.
 * HOW: The first one in the list whose state is -1.
 * Entry: nothing. Exit: the bit, or 0 when all are in use.
 */
FlameBit *TakeFourFlamesBit(void)
{
    s32 i;

    for (i = 0; i < FLAME_BITS; i++) {
        if (four_flames_bits[i].state == -1) {
            four_flames_bits[i].state = 0;
            four_flames_bits[i].frame = 0;
            return &four_flames_bits[i];
        }
    }
    return 0;
}
