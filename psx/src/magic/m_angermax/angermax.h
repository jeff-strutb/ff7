/* The limit break Angermax: its records and what its files share. */
#ifndef ANGERMAX_H
#define ANGERMAX_H

#include "../m_altema/battle_calls.h"

/* The course of the attack. */
typedef struct {
    s16 shot;                   /* 00: number of the next shot, -1 ends the task */
    s16 frame;                  /* 02 */
    s16 unk04[14];              /* 04 */
} AngermaxTask;

/* A flash, a cloud or a spark at a target. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    CVECTOR colour;             /* 14 */
    s16 nearer;                 /* 18: how much nearer to the camera it is drawn, below 0 */
    s16 unk1A[3];               /* 1A */
} HitTask;

/* What one point is drawn with. */
typedef struct {
    s32 depth;                  /* 00 */
    s32 cue;                    /* 04 */
    s32 flag;                   /* 08 */
} PointWork;

/* What a hit is started with. */
typedef struct {
    SVECTOR place;              /* 00 */
    SVECTOR way;                /* 08: first a turn, then a way */
    MATRIX matrix;              /* 10 */
} HitWork;

/* What the glow at the weapon is placed with. */
typedef struct {
    SVECTOR place;              /* 00 */
    MATRIX matrix;              /* 08 */
} GlowWork;

extern s32 angermax_targets;
extern s32 angermax_attacker;
extern void *angermax_packet;

extern void StartAngermaxBurst(s32 target);
extern void DrawAngermaxMuzzleFlash(void);

#endif
