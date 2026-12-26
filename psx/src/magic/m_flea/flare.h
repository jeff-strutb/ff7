/* The spell Flare: what its files share. The enemy skill Shadow Flare has nearly the same code. */
#ifndef FLARE_H
#define FLARE_H

#include "../m_faiga/fire_and_ice.h"

#define FADE_FRAME 16                   /* from here on the parts of the blast fade */
#define LAST_FRAME 24

/* A part of the blast. All of them start at size 0 and grow. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 picture;                /* 0C: of the ball */
    s16 angle;                  /* 0E */
    s16 firstAngle;             /* 10 */
    s16 spin;                   /* 12: how fast the angle grows; for the ball how much nearer to the camera it is */
    s16 size;                   /* 14 */
    s16 growth;                 /* 16 */
    s16 unk18[4];               /* 18 */
} BlastTask;

/* A light that flies to the target or away from it. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 nearer;                 /* 14 */
    s16 size;                   /* 16: only for a light that flies away */
    s16 leaves;                 /* 18: 1 when it flies away */
    s16 unk1A[3];               /* 1A */
} LightTask;

/* What runs the spell at the target. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 light;                  /* 0C: the next line of the table of angles */
    s16 unk0E[3];               /* 0E */
    s16 size;                   /* 14 */
    s16 unk16[5];               /* 16 */
} FlareTask;

extern void *flare_packet_pointer;

#endif
