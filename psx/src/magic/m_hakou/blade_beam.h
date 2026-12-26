/* Cloud's limit break Blade Beam and what its files share. */
#ifndef BLADE_BEAM_H
#define BLADE_BEAM_H

#include "../m_hado/attack_effects.h"

#define PUFFS 50
#define SPARKS 100

/* A task that runs a beam from one actor to another. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    u8 target;                  /* 04 */
    u8 attacker;                /* 05 */
    u8 unk06[0x1A];             /* 06 */
} ActorPairTask;

/* A task that draws a beam or something it leaves behind. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task; for a shred its picture before that */
    s16 frame;                  /* 02 */
    s16 unk04;                  /* 04 */
    s16 size;                   /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10: a turn where nothing flies */
    MATRIX *direction;          /* 18 */
    u8 unk1C[4];                /* 1C */
} BeamTask;

/* One of the pieces that burst from the first target: a puff or a short line. */
typedef struct {
    s16 state;                  /* 00: the picture of a puff; -1 when a line is done */
    s16 size;                   /* 02: of a puff; for a line its age */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
} BurstPiece;

#define RUNNING_BEAM_TASK ((BeamTask *)&drawTasks[currentDrawTask])
#define RUNNING_PAIR_TASK ((ActorPairTask *)&drawTasks[currentDrawTask])
#define START_BEAM_TASK(run) ((BeamTask *)&drawTasks[StartDrawTask(run)])
#define START_PAIR_TASK(run) ((ActorPairTask *)&drawTasks[StartDrawTask(run)])

extern u8 blade_beam_textures[];
extern SpriteAnimation blade_beam_wave_animation;
extern s32 blade_beam_first_target;
extern MovingEffectTask *blade_beam_packet_task;
extern s32 blade_beam_over;
extern SpriteFrameRequest blade_beam_wave_request;
extern SpriteFrameRequest blade_beam_shred_request;
extern SVECTOR blade_beam_shred_turn;
extern ModelDrawRequest blade_beam_request;
extern TintedSpriteRequest blade_beam_flash_request;
extern TintedSpriteRequest blade_beam_puff_request;
extern SpriteFrameRequest blade_beam_ring_request;
extern VECTOR blade_beam_ring_scale;
extern MATRIX *blade_beam_ring_matrix;
extern SVECTOR blade_beam_hit_place;
extern SVECTOR blade_beam_split_hit_place;
extern MATRIX blade_beam_matrices[];
extern MATRIX *blade_beam_next_matrix;
extern s32 blade_beam_split_targets;
extern s32 blade_beam_is_first;
extern BurstPiece blade_beam_pieces[];
extern u8 blade_beam_packet_buffers[][0x10000];
extern void *blade_beam_packet_pointer;
extern SVECTOR blade_beam_split_start;

extern void DrawBladeBeamWave(void);
extern void DrawBladeBeamShred(void);
extern void DrawBladeBeam(void);
extern void DrawBladeBeamSpark(BurstPiece *line, CVECTOR *colour);
extern void DrawBladeBeamSparks(void);
extern void DrawBladeBeamFlash(void);
extern void StartBladeBeamFlashes(void);
extern void DrawBladeBeamPuff(BurstPiece *puff, CVECTOR *colour);
extern void DrawBladeBeamPuffs(void);
extern void DrawBladeBeamRingSprite(void);
extern void RunBladeBeam(void);
extern void RunBladeBeamSplit(void);
extern void WaitForBladeBeam(void);
extern void StartBladeBeamSplitOnTarget(s32 target);
extern void BladeBeamPacketTask(void);

#endif
