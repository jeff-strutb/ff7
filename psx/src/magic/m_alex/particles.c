/* A list of particles beside the battle's own effect tasks: each has a small record and a routine that runs it. */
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

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    u8 unk04[0x1C];             /* 04 */
} EffectTask;

extern s16 current_effect_task;
extern s16 effect_task_count;
extern EffectTask effect_tasks[];
extern EffectParticle effect_particles[PARTICLES];
extern void (*particle_routines[PARTICLES])(EffectParticle *particle);

/*
 * @routine m_alex 801B2AE4 ParticlesClear
 * WHAT IT DOES: Empties the list of particles.
 * HOW: A particle without a routine is free.
 * Entry: nothing. Exit: nothing.
 */
void ParticlesClear(void)
{
    s32 i;

    for (i = 0; i < PARTICLES; i++) {
        particle_routines[i] = 0;
    }
}

/*
 * @routine m_alex 801B2B08 StartAlexanderParticle
 * WHAT IT DOES: Starts a particle.
 * HOW: Takes the first free place, gives it the routine and sets its state and frame to 0.
 * Entry: the routine that runs it. Exit: its record, or 0 when the list is full.
 */
EffectParticle *StartAlexanderParticle(void (*run)(EffectParticle *particle))
{
    s32 i;

    for (i = 0; i < PARTICLES; i++) {
        if (!particle_routines[i]) {
            particle_routines[i] = run;
            effect_particles[i].state = 0;
            effect_particles[i].frame = 0;
            return &effect_particles[i];
        }
    }
    return 0;
}

/*
 * @routine m_alex 801B2B80 RunAlexanderParticles
 * WHAT IT DOES: Runs all particles, once in each frame.
 * HOW: A particle whose state has become -1 is taken out. The task ends when no particle is left and no other task runs.
 * Entry: nothing. Exit: nothing.
 */
void RunAlexanderParticles(void)
{
    EffectTask *task;
    s32 running;
    s32 i;

    task = &effect_tasks[current_effect_task];
    running = 0;
    for (i = 0; i < PARTICLES; i++) {
        if (particle_routines[i]) {
            particle_routines[i](&effect_particles[i]);
            if (effect_particles[i].state == -1) {
                particle_routines[i] = 0;
            } else {
                running++;
            }
        }
    }
    if (!running && effect_task_count < 2) {
        task->state = -1;
    }
}
