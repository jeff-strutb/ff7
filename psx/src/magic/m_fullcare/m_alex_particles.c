/* The same code as magic/m_alex/particles.c, with the addresses of m_fullcare (tools/clone.py). */
#include "ff7.h"
#define PARTICLES 200
typedef struct {
    s16 state;                  /* 00: -1 ends the particle */
    s16 frame;                  /* 02 */
    s16 x, y, z, unk0A;         /* 04 */
    s16 stepX, stepY, stepZ;    /* 0C */
    s16 unk12;                  /* 12 */
    s16 size;                   /* 14 */
    s16 unk16;                  /* 16 */
} EffectParticle;
extern void (*full_cure_light_routines[PARTICLES])(EffectParticle *particle);

/*
 * @routine m_fullcare 801B0020 ParticlesClear
 * WHAT IT DOES: Empties the list of particles.
 * HOW: A particle without a routine is free.
 * Entry: nothing. Exit: nothing.
 */
void ParticlesClear(void)
{
    s32 i;

    for (i = 0; i < PARTICLES; i++) {
        full_cure_light_routines[i] = 0;
    }
}
