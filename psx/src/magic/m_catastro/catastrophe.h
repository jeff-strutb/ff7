/* Barret's limit break Catastrophe: he jumps, burns the ground under the targets with a beam from his gun, and comes down again. */
#ifndef CATASTROPHE_H
#define CATASTROPHE_H

#include "../m_altema/battle_calls.h"

/* A random number from low on, below high. */
#define RANDOM_BETWEEN(low, high) ((high) == (low) ? (high) : rand() % ((high) - (low)) + (low))

#define GROUND_ROWS 32
#define GROUND_TILES 16                 /* in a row */

/* The numbers of the timetable, in frames. */
#define JUMP_FRAME 54
#define JUMP_FRAMES 10
#define WAIT_FRAMES 19
#define BEAM_FRAMES 115
#define BEAM_GROW_FRAMES 15

/* One tile of the ground, with a drawing command for each of the two pictures. */
typedef struct {
    SVECTOR *corners[4];        /* 00 */
    POLY_GT4 packets[2];        /* 10 */
} GroundTile;

/* Working memory of the ground, in the fast RAM. */
typedef struct {
    MATRIX matrix;              /* 00 */
    u8 unk20[0xC];              /* 20 */
    s32 flag;                   /* 2C */
} GroundWork;

/* Working memory of a ring, in the fast RAM. */
typedef struct {
    MATRIX matrix;              /* 00 */
    VECTOR scale;               /* 20 */
} RingWork;

/* Working memory of a streak, in the fast RAM. */
typedef struct {
    SVECTOR ends[2];            /* 00 */
    u8 unk10[0x20];             /* 10 */
    s32 depth;                  /* 30 */
    s32 cue;                    /* 34 */
    s32 flag;                   /* 38 */
} StreakWork;

/* A target and which of the hits it is. */
typedef struct {
    s16 target;                 /* 00 */
    s16 number;                 /* 02 */
} CatastropheHit;

/* What one picture of the battle is drawn with, in its whole length. */
typedef struct {
    DRAWENV drawing;            /* 0000 */
    u8 unk005C[0x4098];         /* 005C */
} DrawnFrame;

/* A drawing command that sets the area or the offset. */
typedef struct {
    u32 tag;                    /* 00 */
    u32 code[2];                /* 04 */
} DrawSetting;

/* What the show keeps of each actor beside its model. */
typedef struct {
    u8 unk00[0xC];              /* 00 */
    u16 flags;                  /* 0C: 2 for looks that are not known better */
    u8 unk0E[0x66];             /* 0E */
} ActorLook;

/* The battle's globals. */
extern s16 cameraShakeY;
extern DrawnFrame battle_frames[];
extern ActorLook actorLooks[];
extern s16 effect_task_count;
extern s32 *stage_ground_model;

/* The program's globals. */
extern u8 catastrophe_textures[];
extern SpriteAnimation catastrophe_flame_animation;
extern SpriteAnimation catastrophe_explosion_animation;
extern s16 catastrophe_camera_script[];
extern ModelDrawRequest muzzle_flash_request;
extern ModelDrawRequest stage_ground_request;
extern MATRIX catastrophe_ground_view;
extern TILE black_tile;
extern MATRIX burning_ground_matrix;
extern GroundWork *burning_ground_work;
extern s32 burning_ground_side;
extern SVECTOR burning_ground_place;
extern SpriteFrameRequest catastrophe_explosion_request;
extern SpriteFrameRequest catastrophe_flame_request;
extern ModelDrawRequest catastrophe_ring_request;
extern MATRIX catastrophe_ring_matrix;
extern RingWork *catastrophe_ring_work;
extern StreakWork *beam_streak_work;
extern s32 beam_sweep_begun;
extern s32 beam_target;
extern s32 beam_next_target;
extern ModelDrawRequest catastrophe_beam_request;
extern MATRIX catastrophe_beam_matrix;
extern VECTOR catastrophe_beam_scale;
extern SpriteFrameRequest catastrophe_smoke_request;
extern SVECTOR smoke_last_place;
extern SVECTOR *smoke_work_place;
extern SVECTOR *dust_work_place;
extern SVECTOR muzzle_offset;
extern s32 catastrophe_next_hit;
extern MATRIX *catastrophe_work_matrix;
extern SVECTOR catastrophe_turn;
extern DR_ENV ground_draw_environment;
extern DrawSetting ground_draw_area;
extern DrawSetting ground_draw_offset_packet;
extern s16 ground_draw_offset[2];
extern s32 beam_sweep_frames;
extern s32 beam_sweep_speed;
extern s32 beam_sweep_next_speed;
extern VECTOR beam_sweep_way;
extern VECTOR beam_sweep_next_way;
extern SVECTOR beam_end;
extern MovingEffectTask *burning_ground_task;
extern s32 catastrophe_targets;
extern s32 catastrophe_actor;
extern SVECTOR catastrophe_centre;
extern SVECTOR catastrophe_muzzle;
extern u8 catastrophe_packets[2][0x8000];
extern void *catastrophe_packet;
extern MATRIX catastrophe_beam_world;
extern MATRIX catastrophe_beam_screen;
extern MATRIX catastrophe_space;
extern s32 catastrophe_second_frames;
extern s32 catastrophe_first_frames;
extern s32 catastrophe_target_frames;
extern CatastropheHit catastrophe_hits[];
extern SVECTOR burning_ground_points[GROUND_ROWS + 1][GROUND_TILES + 1];
extern GroundTile burning_ground_tiles[GROUND_ROWS][GROUND_TILES];

extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *result);
extern s32 ReadGeomScreen(void);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern void SetDrawEnv(DR_ENV *packet, DRAWENV *env);
extern void SetDrawArea(DrawSetting *packet, RECT *area);
extern void SetDrawOffset(DrawSetting *packet, s16 *offset);

extern void StartDustPuff(SVECTOR *place, s16 width, s16 height);
extern void OrthonormalizeFromSecondColumn(MATRIX *matrix);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern s32 CountTargets(s32 targets);

extern void *DrawEffectMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern s32 EaseCatastropheMove(s32 part, s32 amount);
extern void StartCatastropheCamera(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void ShakeCatastropheCamera(void);
extern void DrawCatastropheMuzzleFlash(void);
extern s32 AimCatastropheBeam(SVECTOR *from, SVECTOR *to, MATRIX *matrix);
extern void BurnCatastropheGround(SVECTOR *spot);
extern void RunCatastropheGround(void);
extern void DrawCatastropheExplosion(void);
extern void DrawCatastropheFlame(void);
extern void DrawCatastropheRing(void);
extern void DrawCatastropheStreak(void);
extern void DrawCatastropheBeam(void);
extern void StartCatastropheSmoke(void);
extern void StartCatastropheDust(void);
extern void WhitenCatastropheScreen(void);

#endif
