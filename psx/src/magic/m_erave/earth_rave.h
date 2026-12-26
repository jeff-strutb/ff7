/* What the sources of the limit break Earth Rave share. */
#ifndef EARTH_RAVE_H
#define EARTH_RAVE_H

#include "../m_dokufuki/battle_effect_calls.h"

#define BLOWS 5
#define LAVA_DROPS 100

/* One drop of the lava that a blow throws up. */
typedef struct {
    s16 used;                   /* 00 */
    s16 time;                   /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX;                  /* 0C */
    s16 stepY;                  /* 0E */
    s16 stepZ;                  /* 10 */
    s16 fall;                   /* 12: added to stepY each frame */
    s16 unk14;
    s16 size;                   /* 16 */
} LavaDrop;

/* A cloud of smoke that flies in any direction. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: its last value is the speed */
    VECTOR way;                 /* 0C: at length one */
    s16 width;                  /* 1C */
    s16 height;                 /* 1E */
} SmokeTask;

/* The result of one blow, worked out before the attack is shown. */
typedef struct {
    s16 amount;                 /* 00: below 0 the blow does not hit */
    u8 unk02[0xA];
} BlowResult;

extern void *earth_rave_packets;

extern void EarthRaveLavaTask(void);
extern void DrawEarthRaveSmokeTask(void);
extern void DrawEarthRaveWhirlTask(void);
extern void DrawEarthRaveRockTask(void);
extern void EarthRaveBurstTask(void);

#endif
