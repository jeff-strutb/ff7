/* What the two files of Meteorain share: the model of the wind and the memory it is worked on in. */
#ifndef METEORAIN_H
#define METEORAIN_H

#include "../m_mizu/effect_calls.h"

/* Working memory for the wind, in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00: the corners begin one word into it */
    u8 unk04[8];                /* 04 */
    s32 result;                 /* 0C */
    s32 textureBits;            /* 10 */
    u8 unk14[0x88];             /* 14 */
    VECTOR start;               /* 9C: the way angles are counted from */
    VECTOR way;                 /* AC: from the middle to a face */
    VECTOR axis;                /* BC: what the one is turned round to become the other */
} WindWork;

#define WIND_WORK ((WindWork *)0x1F800000)

extern s32 meteorain_wind_model[];

extern s32 PrepareMeteorainWind(WindWork *work);

#endif
