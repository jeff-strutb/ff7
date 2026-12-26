/* The tasks of the spell Fire 3, on one target and on all. */
#ifndef FIRE_3_H
#define FIRE_3_H

#include "fire_and_ice.h"

/* Flames, a blast or a light on the ground: a model that grows and may turn. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 angle;                  /* 0C */
    s16 firstAngle;             /* 0E */
    s16 angleStep;              /* 10 */
    s16 size;                   /* 12 */
    s16 growth;                 /* 14 */
    s16 unk16[5];               /* 16 */
} FlamesTask;

/* The flash the spell begins with. It shrinks, comes back once and shrinks again. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 unk0C[2];               /* 0C */
    s16 nearer;                 /* 10: how much nearer to the camera it is drawn */
    s16 size;                   /* 12 */
    s16 shrink;                 /* 14 */
    s16 firstSize;              /* 16 */
    s16 unk18[4];               /* 18 */
} FlashTask;

/* What starts the flames, or the explosions around the target. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 unk0C[3];               /* 0C */
    s16 size;                   /* 12: of the target */
    s16 extra;                  /* 14: added to the size of an explosion, 0x1000 is 1 */
    s16 extraStep;              /* 16 */
    s16 unk18[4];               /* 18 */
} FireSourceTask;

#endif
