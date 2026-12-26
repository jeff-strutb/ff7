/* The summon Shiva: the records and globals its files share. */
#ifndef SHIVA_H
#define SHIVA_H

/* effect_more.h gives this routine five arguments. It takes as many sounds as its kind needs. */
#define PlayEffectSound soundWithThreeSounds
#include "../m_odin1/odin.h"
#undef PlayEffectSound

#define TARGETS 10

/* The joints of Shiva's model the effects are tied to. */
#define SNOW_JOINT 48
#define HAND_JOINT 47

/* The numbers of the lists below. */
#define SNOWFLAKES 200
#define GLITTERS 500
#define BREATH_PIECES 60
#define ICE_BLOCKS 4
#define SMOKE_CLOUDS 60

#define ICE_SCALE 0x1200

/* A running task that is drawn through a matrix of its own. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task; for a block of ice its number */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: for a block of ice its turn */
    SVECTOR step;               /* 0C */
    MATRIX *matrix;             /* 14 */
    s16 size;                   /* 18 */
    s16 firstPiece;             /* 1A: where the block's pieces begin in the list */
    u8 unk1C[4];                /* 1C */
} ShivaTask;

#define SHIVA_TASK ((ShivaTask *)&effect_tasks[current_effect_task])
#define NEW_SHIVA_TASK(run) ((ShivaTask *)&effect_tasks[StartEffectTask(run)])

/* Something that pushes the snow. A list of them ends with the kind -1. */
typedef struct {
    s16 kind;                   /* 00 */
    s16 alwaysZero;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR force;              /* 0C */
} SnowForce;

/* A flake of snow. */
typedef struct {
    s16 forces;                 /* 00: a bit for each force of the list that moves it */
    s16 framesLeft;             /* 02: 0 for a free place */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    void (*draw)(SVECTOR *place, SVECTOR *before, s32 framesLeft);  /* 14 */
} Snowflake;

/* A piece of glitter. Its routine stands in a list beside this one. */
typedef struct {
    s16 state;                  /* 00: -1 ends it */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
} Glitter;

/* A triangle of a block of ice that flies off on its own. */
typedef struct {
    SVECTOR place;              /* 00: its middle */
    SVECTOR step;               /* 08 */
    SVECTOR turn;               /* 10 */
    SVECTOR turnStep;           /* 18 */
} IcePiece;

/* Working memory in the fast RAM. */
typedef struct {
    VECTOR scale;               /* 00 */
    MATRIX matrix;              /* 10 */
} GrownWork;

typedef struct {
    SVECTOR unk00;              /* 00 */
    VECTOR scale;               /* 08 */
    MATRIX matrix;              /* 18 */
    MATRIX space;               /* 38 */
} IceWork;

typedef struct {
    SVECTOR corners[4];         /* 00: from the middle; the last one is not used */
    SVECTOR middle;             /* 20 */
} IceFaceWork;

typedef struct {
    VECTOR side0;               /* 00 */
    VECTOR side1;               /* 10 */
    VECTOR facing;              /* 20 */
} IceSideWork;

/* The effect's data and pointers into the fast RAM. */
extern s32 *shiva_ice_meshes[ICE_BLOCKS];
extern SVECTOR shiva_turn;
extern MATRIX shiva_matrix;
extern s16 shiva_camera_script[];
extern s16 shiva_other_camera_script[];
extern IceFaceWork *shiva_ice_face_work;
extern SnowForce shiva_falling_forces[];
extern SnowForce shiva_swirl_forces[];
extern SnowForce shiva_breath_forces[];
extern SpriteFrameRequest shiva_flake_request;
extern SVECTOR shiva_flake_start_step;
extern SVECTOR *shiva_flake_place_work;
extern ModelDrawRequest shiva_spotlight_request;
extern ModelDrawRequest shiva_cold_ball_request;
extern ModelDrawRequest shiva_cold_shell_request;
extern GrownWork *shiva_cold_shell_work;
extern s32 shiva_glitter_owed;
extern SpriteFrameRequest shiva_glitter_request;
extern ModelDrawRequest shiva_breath_request;
extern ModelWork *shiva_breath_work;
extern s32 shiva_next_breath_matrix;
extern PlaceWork *shiva_breath_start_work;
extern SVECTOR shiva_ice_places[ICE_BLOCKS];
extern IceSideWork *shiva_ice_side_work;
extern ModelDrawRequest shiva_ice_request;
extern IceWork *shiva_ice_block_work;
extern SpriteFrameRequest shiva_smoke_request;
extern GrownWork *shiva_smoke_work;
extern s32 shiva_smoke_count;
extern SVECTOR shiva_smoke_turn;
extern PlaceWork *shiva_smoke_start_work;
extern SVECTOR shiva_swirl_axis;
extern MATRIX *shiva_swirl_matrix_work;
extern SVECTOR shiva_hand_offset;
extern PlaceWork *shiva_hand_work;
extern SVECTOR shiva_own_place;
extern SVECTOR *shiva_own_place_work;

/* What it fills as it runs. */
extern MATRIX shiva_breath_matrices[BREATH_PIECES];
extern MATRIX shiva_ice_matrices[ICE_BLOCKS];
extern MATRIX shiva_smoke_matrices[SMOKE_CLOUDS];
extern MATRIX shiva_view_matrix;
extern s32 shiva_targets;
extern SVECTOR shiva_hand_place;
extern Snowflake shiva_snowflakes[SNOWFLAKES];
extern SnowForce *shiva_snow_forces;
extern Glitter shiva_glitters[GLITTERS];
extern void (*shiva_glitter_routines[GLITTERS])(Glitter *glitter);
extern MATRIX shiva_ice_piece_matrices[];
extern IcePiece shiva_ice_pieces[];

/* The heads of the animations of the glitter and the smoke, and all textures. */
extern SpriteAnimation shiva_glitter_animation;
extern SpriteAnimation shiva_smoke_animation;
extern u8 shiva_textures[];

extern s32 abs(s32 n);
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern void OuterProduct0(VECTOR *a, VECTOR *b, VECTOR *result);
extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *result);
extern void SetPolyF4(void *packet);
extern void SetLineG2(void *packet);

extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void OrthonormalizeFromSecondColumn(MATRIX *matrix);
extern void PlayEffectSound(s32 kind, s32 pan, ...);

extern MATRIX *PlaceShivaBillboard(SVECTOR *place, s16 size, s32 nearer);
extern s32 ReadShivaCameraFrames(s16 **script);
extern s32 EaseShivaProgress(s32 part, s32 softness);
extern void CameraScriptStart(s16 *script, MATRIX *space, s32 actor);
extern void *DrawShivaIceMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void *DrawShivaIcePieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *matrix);
extern void ClearShivaSnow(void);
extern void ClearShivaGlitters(void);
extern Glitter *AddShivaGlitter(void (*run)(Glitter *glitter));
extern void RunShivaGlitterTask(void);
extern void SetShivaSnowForces(SnowForce *forces);
extern void MakeShivaSnowTask(void);
extern void DrawShivaSpotlightTask(void);
extern void GatherShivaColdTask(void);
extern void DrawShivaGlitter(Glitter *glitter);
extern void BreatheShivaIceTask(void);
extern void StartShivaIceBlocksTask(void);
extern void SpreadShivaSmokeTask(void);
extern void CentreShivaSwirlTask(void);

#endif
