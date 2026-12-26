/* What the parts of the limit break Seal Evil share. */
#ifndef SEAL_EVIL_H
#define SEAL_EVIL_H

/* effect_more.h gives the sound routine five numbers where this program passes three. Its declaration is kept out of the way of the one below. */
#define PlayEffectSound playSoundsAsInEffectHeader
#include "../effect_more.h"
#undef PlayEffectSound

#define PARTICLES 150

/* A spark or a streak of light that flies to the target. It is not a task: it has a list of its own. */
typedef struct {
    s16 kind;                   /* 00: which picture of the animation; -1 ends it */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    MATRIX *matrix;             /* 14: how a streak lies */
    s16 size;                   /* 18 */
    u8 unk1A[2];                /* 1A */
} Particle;

/* The task of one target. */
typedef struct {
    s16 target;                 /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[0x14];             /* 0C */
} TargetTask;

extern s16 effect_task_count;

extern s32 seal_evil_next_matrix;
extern u8 seal_evil_textures[];
extern TintedSpriteRequest seal_evil_spark_request;
extern TintedSpriteRequest seal_evil_streak_request;
extern MATRIX seal_evil_streak_turn;
extern MATRIX seal_evil_streak_matrices[];
extern void *seal_evil_next_packet;
extern s32 seal_evil_sparks_per_frame;
extern s32 seal_evil_streaks_per_frame;
extern s32 seal_evil_targets;
extern Particle seal_evil_particles[];
extern void (*seal_evil_particle_routines[])(Particle *particle);

extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *m);
extern void OrthonormalizeFromSecondColumn(MATRIX *m);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void ForEachTarget(s32 targets, s32 actor, s32 pause, void (*start)(s32 target, s32 actor));
extern s32 CountTargets(s32 targets);
extern s32 GetTargetsSoundPan(s32 targets);
extern void PlayEffectSound(s32 kind, s32 pan, ...);

extern void ClearSealEvilParticles(void);
extern Particle *TakeSealEvilParticle(void (*run)(Particle *particle));
extern void RunSealEvilParticles(void);
extern void DrawSealEvilSpark(Particle *particle);
extern void DrawSealEvilStreak(Particle *particle);
extern void StartSealEvilParticles(void);
extern void StartSealEvilOnTarget(s32 target, s32 actor);
extern void RunSealEvilLights(void);
extern void SealEvilPacketBufferTask(void);

#endif
