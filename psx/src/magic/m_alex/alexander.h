/* The records and globals the parts of the summon Alexander share. */
#ifndef ALEXANDER_H
#define ALEXANDER_H

#include "../effect.h"

#define SUMMON_ACTOR 3                  /* the summon's place among the actors */

/* A particle of this summon's own list. */
typedef struct {
    s16 state;                  /* 00: -1 ends the particle */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 size;                   /* 14 */
    s16 unk16;                  /* 16 */
} EffectParticle;

/* The summon's own globals. */
extern SpriteAnimation puff_animation;
extern MATRIX summon_space;
extern SVECTOR summon_turn;
extern MATRIX summon_view;

extern MATRIX *SetAlexanderSpriteMatrix(SVECTOR *place, s16 size, s32 nearer);
extern EffectParticle *StartAlexanderParticle(void (*run)(EffectParticle *particle));

#endif
