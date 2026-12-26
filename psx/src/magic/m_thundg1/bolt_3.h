/* What the two forms of the spell Bolt 3 share, on one target and on all: their tasks and more of the battle. */
#ifndef BOLT_3_H
#define BOLT_3_H

#include "../m_raise/spell_calls.h"

/* The tasks of the spell. The stones have a record of their own. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02: of a spark in steps of 1/256 */
    s16 target;                 /* 04 */
    s16 action;                 /* 06: what the battle gives the effect beside the targets; not used */
    SVECTOR place;              /* 08 */
    SVECTOR turn;               /* 10 */
    s16 farther;                /* 18: how far the picture is moved away from the camera; below 0 it comes nearer */
    s16 unk1A[3];               /* 1A */
} Bolt3Task;

/* A stone that jumps off the ground. */
typedef struct {
    s16 state;                  /* 00: how often it has touched the ground, -1 ends the task */
    s16 frame;                  /* 02: counts from the first touch on */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    u8 turnX, turnY, turnZ;     /* 14: 256 to the full turn */
    u8 unk17;                   /* 17 */
    u8 turnStepX, turnStepY, turnStepZ; /* 18 */
    u8 unk1B;                   /* 1B */
    s16 size;                   /* 1C: 0x1000 is 1 */
    s16 unk1E;                  /* 1E */
} StoneTask;

#define BOLT3_TASK(number) ((Bolt3Task *)&effect_tasks[number])
#define STONE_TASK(number) ((StoneTask *)&effect_tasks[number])

/* The layer the shadows go into, behind all that has a depth. */
#define UNDER_GROUND ((u32 *)&battle_frame->layers[8])

#define RING_STAYS 8
#define RING_FADES 8

extern s16 effect_task_count;

extern void StartDustPuff(SVECTOR *place, s32 width, s32 height);
extern void PlaceBillboard(SVECTOR *place, s32 farther, MATRIX *matrix);

#endif
