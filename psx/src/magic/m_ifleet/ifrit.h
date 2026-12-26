/* What the parts of the summon Ifrit share: its records, its globals and its routines. */
#ifndef IFRIT_H
#define IFRIT_H

#include "../effect_more.h"

#define FAST_RAM 0x1F800000
#define SUMMON_ACTOR 3                  /* the battle keeps the summoned one behind the three in the party */
#define JAW_PART 5                      /* the part of Ifrit his breath comes from */
#define FLAME_POINTS 202
#define FLAME_SHAPES 9
#define RUSH_POINTS 137
#define PILLAR_PICTURES 9
#define SPARK_FRAMES 15

/* The points of a model in this program begin one word into it. */
#define MODEL_POINTS(model) ((SVECTOR *)((model) + 1))

/* A body part of an actor. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} BodyPart;

/* An actor with its body parts. */
typedef struct {
    u8 unk000[0x174];
    BodyPart parts[50];         /* 174 */
} JointedActor;

/* A place moved through a matrix, in the fast RAM. */
typedef struct {
    VECTOR place;               /* 00 */
    s32 flag;                   /* 10 */
} MovedPlace;

/* What the ring of flames and the breath work with, in the fast RAM. */
typedef struct {
    MATRIX matrix;              /* 00 */
    VECTOR vector;              /* 20: a size, or a place */
    s32 flag;                   /* 30 */
} MatrixWork;

/* A command that copies a part of the picture memory. */
typedef struct {
    u32 tag;                    /* 00 */
    u32 code[2];                /* 04 */
    s16 fromX, fromY;           /* 0C */
    s16 toX, toY;               /* 10 */
    s16 width, height;          /* 14 */
} PictureMove;

/* The three pieces the finished picture is copied in. */
typedef struct {
    PictureMove left;           /* 00 */
    PictureMove rightTop;       /* 18 */
    PictureMove rightBottom;    /* 30 */
} ScreenCopy;

extern u8 ifrit_textures[];
extern s32 ifrit_opening_flame_model[];
extern s32 ifrit_rush_model[];
extern SVECTOR *ifrit_flame_steps;
extern SVECTOR ifrit_summon_turn;
extern s16 ifrit_camera_script_one[];
extern s16 ifrit_camera_script_other[];
extern ModelDrawRequest ifrit_opening_flame_request;
extern ModelDrawRequest ifrit_backdrop_request;
extern MATRIX ifrit_opening_flame_size;
extern SVECTOR *ifrit_flame_shapes[];
extern ModelDrawRequest ifrit_column_request;
extern MATRIX ifrit_column_matrix;
extern ModelDrawRequest ifrit_turning_flames_request;
extern SVECTOR ifrit_turning_flames_turn;
extern ModelDrawRequest ifrit_puff_request;
extern MATRIX ifrit_puff_matrix;
extern ModelDrawRequest ifrit_rush_request;
extern MATRIX ifrit_rush_matrix;
extern SpriteFrameRequest ifrit_pillar_request;
extern SpriteAnimation *ifrit_pillar_pictures[];
extern MATRIX ifrit_pillar_matrix;
extern POLY_FT4 *ifrit_wave_strips;
extern RECT ifrit_cover_dots_area;
extern u16 ifrit_cover_dots[];
extern SVECTOR ifrit_place;
extern MovedPlace *ifrit_place_work;
extern ModelDrawRequest ifrit_gathering_fire_request;
extern SVECTOR ifrit_gathering_fire_turn;
extern VECTOR ifrit_gathering_fire_scale;
extern MATRIX ifrit_gathering_fire_matrix;
extern MATRIX *ifrit_gathering_fire_work;
extern ModelDrawRequest ifrit_ring_request;
extern MatrixWork *ifrit_ring_work;
extern SpriteFrameRequest ifrit_breath_request;
extern SVECTOR *ifrit_breath_work;
extern SVECTOR ifrit_breath_ways[];
extern SVECTOR ifrit_mouth_offset;
extern MatrixWork *ifrit_mouth_work;
extern ScreenCopy ifrit_screen_copies[];
extern POLY_FT4 *ifrit_next_strip;
extern POLY_FT4 ifrit_screen_covers[];
extern MATRIX ifrit_summon_matrix;
extern MATRIX ifrit_summon_view_matrix;
extern s32 ifrit_targets;

extern volatile s32 battle_frame_side;

extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern MATRIX *ScaleMatrixL(MATRIX *m, VECTOR *scale);
extern void SetTile(TILE *tile);

extern void SetPictureMove(PictureMove *move);
extern void ImageQueueLoad(RECT *area, void *picture);
extern void MakeMatrixRelative(MATRIX *base, MATRIX *m, MATRIX *result);
extern void ChangeTexturePage(u32 *order, s32 page);

extern void StartIfritCameraScript(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void RunIfritSpark(void);
extern void RunIfritOpeningFlame(void);
extern void RunIfritFireColumn(void);
extern void RunIfritTurningFlames(void);
extern void RunIfritFirePuff(void);
extern void RunIfritFireRush(void);
extern void RunIfritFirePillar(void);
extern void RunIfritFirePillars(void);
extern void RunIfritScreenWave(void);
extern void MoveIfrit(void);
extern void RunIfritGatheringFire(void);
extern void RunIfritFlameRing(void);
extern void RunIfritBreathSpark(void);
extern void RunIfritSummon(void);

#endif
