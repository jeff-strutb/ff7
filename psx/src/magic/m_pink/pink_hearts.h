/* What the parts of the effect with the pink hearts share: its records, and the globals and routines more than one part uses. */
#ifndef PINK_HEARTS_H
#define PINK_HEARTS_H

#include "../effect_more.h"

#define RING_COUNT 200
#define PARTICLE_COUNT 150
#define TARGET_COUNT 10                 /* places among the actors */

/* One ring of the stream from the caster to the targets. */
typedef struct {
    s16 used;                   /* 00 */
    s16 distance;               /* 02: from the middle of the stream */
    s16 angle;                  /* 04: round the middle */
    s16 age;                    /* 06: in frames */
} PinkRing;

/* One heart that rises from a target. */
typedef struct {
    s16 state;                  /* 00: 0 free, 1 at work, -1 done */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 unk14;                  /* 14 */
    s16 kind;                   /* 16: which of the two sprites; the second is twice as large */
    u8 unk18[8];                /* 18 */
} PinkParticle;

extern void *pink_hearts_packet_pointer;
extern s16 pink_hearts_targets;
extern PinkRing pink_rings[RING_COUNT];
extern PinkParticle pink_particles[PARTICLE_COUNT];

extern void RunPinkRings(void);
extern void DrawPinkSwirl(void);
extern void DrawPinkTargetLight(void);

#endif
