/* The same code as magic/m_kona/powder.c, with the addresses of m_pink (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern s16 current_effect_task;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern s32 StartEffectTask(void (*task)(void));
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern s32 StartDrawTask(void (*task)(void));
#define PUFFS 150
typedef struct {
    s16 state;                  /* 00: 0 free, 1 at work, -1 done */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 angle;                  /* 14: where the second sprite is on its circle */
    s16 radius;                 /* 16: of that circle */
    s16 size;                   /* 18: of the second sprite */
    s16 picture;                /* 1A: the one the first sprite shows */
    u8 unk1C[4];                /* 1C */
} KonaPuff;
extern s16 pink_hearts_done;
extern KonaPuff pink_particles[PUFFS];
extern s16 pink_particle_number;
void DrawPinkParticle(void);
extern void StartPinkParticles(void);
void RunPinkParticles(void);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern s16 TakePinkParticle(void);

/*
 * @routine m_pink 801B1030 RunPinkParticles
 * WHAT IT DOES: Draws and moves all hearts.
 * HOW: Goes through the 150 places and frees those that are done. It ends when the pink of the screen is over.
 * Entry: nothing. Exit: the global with the heart's number is 150.
 */
void RunPinkParticles(void)
{
    MovingEffectTask *task;
    KonaPuff *puff;

    task = &effect_tasks[current_effect_task];
    puff = pink_particles;
    for (pink_particle_number = 0; pink_particle_number < PUFFS; pink_particle_number++) {
        if (puff->state == 1) {
            DrawPinkParticle();
            if (puff->state == -1) {
                puff->state = puff->frame = 0;
            }
        }
        puff++;
    }
    if (pink_hearts_done == 1) {
        task->state = -1;
    }
}

/*
 * @routine m_pink 801B110C StartPinkParticles
 * WHAT IT DOES: Frees all places for hearts and starts the task that draws them.
 * HOW: Clears the state and the frame of each.
 * Entry: nothing. Exit: nothing.
 */
void StartPinkParticles(void)
{
    KonaPuff *puff;
    s16 i;

    puff = pink_particles;
    for (i = 0; i < PUFFS; i++) {
        puff->state = puff->frame = 0;
        puff++;
    }
    StartEffectTask(RunPinkParticles);
}

/*
 * @routine m_pink 801B1164 TakePinkParticle
 * WHAT IT DOES: Takes a free place for a heart.
 * HOW: The first one that is free is marked as used. When there is none it plays a sound and gives back no number of its own: the caller gets
 *      whatever the sound routine left behind.
 * Entry: nothing. Exit: the heart's number.
 */
s16 TakePinkParticle(void)
{
    KonaPuff *puff;
    s16 i;

    puff = pink_particles;
    for (i = 0; i < PUFFS; i++) {
        if (!puff->state) {
            puff->state = 1;
            return i;
        }
        puff++;
    }
    PlayBattleSoundAtActor(6, -1, 64);
}
