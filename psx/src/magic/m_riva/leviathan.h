/* The summon Leviathan: the records, globals and routines its files share. */
#ifndef LEVIATHAN_H
#define LEVIATHAN_H

#include "../m_dokufuki/battle_effect_calls.h"

#define SUMMON_ACTOR 3                  /* the battle keeps the summoned one behind the three in the party */
#define BURST_DROPS 300
#define WAVE_POINTS 480
#define WAVE_SHAPE_FRAMES 4             /* how long the tidal wave takes from one shape to the next */

/* A model that flies apart: each face is moved by a step of its own. */
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
    SVECTOR *steps;             /* 10: one for each face */
} ScatteredModelRequest;

/* A drop of the burst ball. */
typedef struct {
    s16 state;                  /* 00: -1 for one that has fallen to the ground */
    s16 frame;                  /* 02: nothing in this program changes it */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
} BurstDrop;

/* The ball of water. */
extern s32 leviathan_ball_point_bytes;
extern SVECTOR leviathan_ball_points[];
extern SVECTOR leviathan_ball_turn;
extern SVECTOR leviathan_ball_other_turn;
extern ModelDrawRequest leviathan_ball_request;
extern ScatteredModelRequest leviathan_ball_shards_request;
extern SVECTOR leviathan_shard_ways[];
extern SVECTOR leviathan_shard_steps[];
extern s32 leviathan_shard_count;

/* The drops. */
extern BurstDrop *leviathan_burst_drops;
extern SpriteRectRequest leviathan_gathering_drop_request;
extern MATRIX leviathan_gathering_drop_matrix;
extern SpriteRectRequest leviathan_burst_drop_request;
extern MATRIX leviathan_burst_drop_matrix;
extern SVECTOR leviathan_drop_turn;
extern SVECTOR leviathan_drop_offset;

/* The model that pulses, the waves and the splashes. */
extern SVECTOR leviathan_tidal_wave_points[];
extern SVECTOR *leviathan_tidal_wave_shapes[];
extern s32 leviathan_splash_frames;
extern SVECTOR *leviathan_tidal_wave_steps;
extern ModelDrawRequest leviathan_pulsing_model_request;
extern MATRIX leviathan_pulsing_model_matrix;
extern ModelDrawRequest leviathan_turning_wave_request;
extern ModelDrawRequest leviathan_standing_wave_request;
extern SVECTOR leviathan_turning_wave_turn;
extern SVECTOR leviathan_standing_wave_turn;
extern SVECTOR leviathan_rising_wave_middle;
extern ModelDrawRequest leviathan_tidal_wave_request;
extern SVECTOR leviathan_tidal_wave_turn;
extern SpriteFrameRequest leviathan_splash_request;

/* The summon. */
extern u8 singleTargetActor;
extern u8 leviathan_textures[];
extern SVECTOR leviathan_turn;
extern s16 leviathan_camera_script[];
extern s16 leviathan_other_camera_script[];
extern MovingEffectTask *leviathan_pulsing_model_task;
extern MovingEffectTask *leviathan_rising_waves_task;
extern s16 leviathan_targets;
extern s16 leviathan_caster;
extern s16 leviathan_actor;
extern JointedFigure *leviathan_caster_model;
extern JointedFigure *leviathan_actor_model;
extern MATRIX leviathan_matrix;
extern MATRIX leviathan_view_matrix;

extern s32 abs(s32 n);
extern void OuterProduct0(VECTOR *a, VECTOR *b, VECTOR *result);
extern void *DrawScatteredModel(ScatteredModelRequest *request, u32 *order, s32 shift, void *packet);

extern void StartLeviathanCameraScript(s16 *script, MATRIX *parentMatrix, s32 actor);
extern MATRIX *PlaceLeviathanSprite(SVECTOR *place, s32 nearer, MATRIX *m);
extern void DrawLeviathanWaterBallTask(void);
extern void DrawLeviathanGatheringDropTask(void);
extern void DrawLeviathanBurstDropsTask(void);
extern void DrawLeviathanPulsingModelTask(void);
extern void DrawLeviathanRisingWavesTask(void);
extern void DrawLeviathanTidalWaveTask(void);
extern void DrawLeviathanSplashTask(void);

#endif
