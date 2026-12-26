/* What the parts of the summon Ramuh share. A rock rises, the summon stands on it and sends its judgment bolts down on the targets. */
#ifndef RAMUH_H
#define RAMUH_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define ACTORS 10
#define SUMMON_ACTOR 3                  /* the summon's place among the actors */
#define STAFF_PART 45                   /* the part of the summon that holds the staff */
#define ROCK_POINTS 136
#define ROCK_STAGES 8

/* One part of an actor's body. */
typedef struct {
    MATRIX matrix;              /* 00 */
    u8 unk20[0x14];             /* 20 */
} RamuhPart;

/* Everything that shows one actor in the battle, with the fields used here. */
typedef struct {
    u8 unk000[0x2B];
    u8 centerPart;              /* 02B */
    u8 unk02C[0x13C];
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    RamuhPart parts[50];        /* 174 */
} RamuhActor;

/* An effect task of a stone that flies and turns. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    u8 turnX, turnY, turnZ;     /* 14: 256 is a whole turn */
    u8 unk17;                   /* 17 */
    u8 turnStepX, turnStepY, turnStepZ;      /* 18 */
    u8 unk1B;                   /* 1B */
    s16 size;                   /* 1C: 0x1000 is 1 */
    s16 unk1E;                  /* 1E */
} DebrisEffectTask;

/* A part of a texture that is drawn at a place in the battle. */
typedef struct {
    s16 left, top;              /* 00: from the place */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    CVECTOR colour;             /* 08: and the kind of the packet */
    u16 palette;                /* 0C */
    u16 texturePage;            /* 0E */
} SpriteRectRequest;

extern RamuhActor battleModels[];

extern u8 ramuh_textures[];
extern SpriteAnimation ramuh_dust_animation;
extern SpriteAnimation ramuh_judgment_bolt_animation_one;
extern SpriteAnimation ramuh_judgment_bolt_animation_other;
extern SpriteAnimation ramuh_shock_animation;
extern SpriteAnimation ramuh_screen_spark_animation;
extern SVECTOR ramuh_rock_points[ROCK_POINTS];
extern SVECTOR ramuh_scene_turn;
extern SVECTOR *ramuh_strike_place;
extern SVECTOR ramuh_staff_tip;
extern s16 ramuh_camera_script_one[];
extern s16 ramuh_camera_script_other[];
extern s16 *ramuh_camera_shake;
extern SpriteRectRequest ramuh_ground_spark_request;
extern TintedSpriteRequest ramuh_strike_request;
extern VECTOR ramuh_strike_scale;
extern ModelDrawRequest ramuh_stone_request;
extern SpriteFrameRequest ramuh_dust_request;
extern ModelDrawRequest ramuh_rock_request;
extern MATRIX ramuh_rock_matrix;
extern SVECTOR *ramuh_rock_shapes[];
extern s16 ramuh_rock_stage_frames[ROCK_STAGES];
extern TintedSpriteRequest ramuh_staff_burst_request;
extern TintedSpriteRequest ramuh_judgment_bolt_request;
extern SpriteRectRequest ramuh_judgment_spark_request;
extern MATRIX ramuh_judgment_spark_matrix;
extern TintedSpriteRequest ramuh_shock_request;
extern SpriteFrameRequest ramuh_screen_spark_request;
extern MATRIX ramuh_screen_spark_matrix;
extern SVECTOR ramuh_staff_tip_offset;
extern s16 *ramuh_target_shake;
extern SVECTOR ramuh_rock_steps[ROCK_POINTS];
extern MATRIX ramuh_scene_matrix;
extern s32 ramuh_targets;
extern SVECTOR ramuh_actor_places[ACTORS];

extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s16 *sa, s16 *sb, s16 *sc, s16 *sd, s32 *cue, s32 *flag);
extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);

extern void MakeMatrixRelative(MATRIX *parent, MATRIX *child, MATRIX *result);
extern void OrthonormalizeFromSecondColumn(MATRIX *matrix);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

extern void CameraScriptStart(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void *DrawRamuhBoltFrame(TintedSpriteRequest *request, u32 *order, s32 shift, void *packet);
extern void *DrawRamuhBurstFrame(TintedSpriteRequest *request, u32 *order, s32 shift, void *packet);
extern void ShakeRamuhCamera(void);
extern void SetRamuhCameraShake(s32 strength);
extern void DrawRamuhGroundSpark(void);
extern void DrawRamuhStrike(void);
extern void RunRamuhStorm(void);
extern void DrawRamuhStone(void);
extern void DrawRamuhDust(void);
extern void RunRamuhRock(void);
extern void DrawRamuhStaffGlow(u32 colour);
extern void DrawRamuhStaffBurst(void);
extern void RunRamuhStaffGlow(void);
extern void DrawRamuhJudgmentBolt(void);
extern void StartRamuhJudgmentBolts(void);
extern void DrawRamuhTargetShock(void);
extern void DrawRamuhScreenSpark(void);
extern void StartRamuhScreenSparks(void);
extern void FindRamuhStaffTip(void);
extern void ShakeRamuhTargets(void);
extern void SetRamuhTargetShake(s32 strength);
extern void RunRamuhScene(void);

#endif
