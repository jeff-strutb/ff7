/* The spell Freeze: what its files share. */
#ifndef FREEZE_H
#define FREEZE_H

#include "../m_faiga/fire_and_ice.h"

#define ICE_MIDDLE -1400                /* the height of the block of ice's middle */
#define FAST_MATRIX ((MATRIX *)0x1F800000)

/* A part of the spell. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task; of a snowflake the frame of the spell it began in */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 size;                   /* 14 */
    s16 growth;                 /* 16 */
    s16 unk18[4];               /* 18 */
} FreezeTask;

extern void *freeze_packet_pointer;
extern SVECTOR freeze_target_place;

#endif
