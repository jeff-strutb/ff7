/* The spell Fire 3 on all targets: what drawing its blast works with. */
#ifndef FIRE_3_ALL_H
#define FIRE_3_ALL_H

#include "../m_faiga/fire_3.h"

/* What the routines that draw the blast's model work with. It lies in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00 */
    u32 *order;                 /* 04 */
    s32 depthShift;             /* 08 */
    void *packet;               /* 0C: where the next packet goes */
    u32 textureBits;            /* 10: the texture page, in the upper half */
    s32 facing;                 /* 14: over 0 when the face shows its front */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    s32 unk20;                  /* 20 */
    u32 shade;                  /* 24: a face's brightness as a colour */
    s32 alwaysZero;                  /* 28: set to 0 and not used */
    SVECTOR corner0;            /* 2C */
    SVECTOR corner1;            /* 34 */
    SVECTOR corner2;            /* 3C */
    SVECTOR corner3;            /* 44 */
} BlastDrawWork;

extern void *DrawFire3AllModel(BlastDrawWork *work, s32 fade);

#endif
