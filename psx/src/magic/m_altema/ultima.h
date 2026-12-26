/* The tasks of the spell Ultima. */
#ifndef ULTIMA_H
#define ULTIMA_H

#include "battle_calls.h"

/* One spark that flies at the camera. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX, stepY, stepZ;    /* 0C */
    s16 size;                   /* 12 */
    s16 unk14;                  /* 14 */
    s16 backwards;              /* 16: its pictures run from the last to the first */
    s16 unk18[4];               /* 18 */
} SparkTask;

/* The light in the middle. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR unk04;              /* 04 */
    s16 size;                   /* 0C */
    s16 growth;                 /* 0E */
    s16 unk10[3];               /* 10 */
    s16 alwaysZero;                  /* 16 */
    s16 unk18[4];               /* 18 */
} LightTask;

/* What the burst starts. */
typedef union {
    SparkTask spark;
    LightTask light;
} BurstPiece;

/* One piece of the tunnel. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR unk04;              /* 04 */
    s16 size;                   /* 0C */
    s16 depth;                  /* 0E */
    s16 place;                  /* 10: how far it has gone */
    s16 speed;                  /* 12 */
    s16 length;                 /* 14: where it ends */
    s16 last;                   /* 16: no piece follows it yet */
    s16 unk18[4];               /* 18 */
} TunnelTask;

/* The bands that cover the screen. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    s32 level;                  /* 04: colour of the bands that close the screen */
    s32 colourStep;             /* 08: how much brighter each band is when the screen opens */
    s16 unk0C[10];              /* 0C */
} ScreenBandsTask;

/* What the bands are drawn with, in the fast RAM. */
typedef struct {
    u32 *depths;                /* 00 */
    s32 unk04;                  /* 04 */
    POLY_G4 *packet;            /* 08 */
    u8 unk0C[0x30];             /* 0C */
    s32 height;                 /* 3C: lines of a band */
    s32 count;                  /* 40 */
    s32 colour;                 /* 44 */
} BandWork;

extern void *ultima_packet;

extern void RunUltimaSpark(void);
extern void RunUltimaTunnel(void);
extern void RunUltimaLight(void);
extern void RunUltimaScreen(void);

#endif
