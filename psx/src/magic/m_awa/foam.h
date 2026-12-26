/* The foam: a stream of bubbles from one actor to another, a bubble of water round the target, and splashes. */
#ifndef FOAM_H
#define FOAM_H

#include "../m_altema/battle_calls.h"

#define FOAM_BUBBLES 200

/* One bubble of the stream, placed round the stream's middle. */
typedef struct {
    s16 used;                   /* 00 */
    s16 distance;               /* 02 */
    s16 angle;                  /* 04 */
    s16 age;                    /* 06 */
} FoamBubble;

extern FoamBubble foam_bubbles[];
extern void *foam_packet;

extern void RunFoamWaterBubble(void);
extern void DrawFoamSplash(void);
extern void RunFoamBubbles(void);
extern void DrawFoamSwirl(void);

#endif
