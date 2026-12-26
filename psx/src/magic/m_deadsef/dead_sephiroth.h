/* The end of the last battle: Sephiroth's body goes white in rays of light, breaks into its faces, and these fly away. */
#ifndef DEAD_SEPHIROTH_H
#define DEAD_SEPHIROTH_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define PARTY_ACTORS 3
#define SEPHIROTH 4                     /* his place among the actors */
#define FACES 2428                      /* all faces of his body */
#define ACTOR_PARTS 50

/* The bits of SephirothActor.displayFlags. */
#define ACTOR_HALTED 0x02
#define ACTOR_HIDDEN 0x04

/* A random number from low on, below high. */
#define RANDOM_BETWEEN(low, high) ((high) == (low) ? (high) : rand() % ((high) - (low)) + (low))

/* One part of an actor's body. */
typedef struct {
    MATRIX matrix;              /* 00 */
    u8 unk20[0x14];             /* 20 */
} SephirothPart;

/* Everything that shows one actor in the battle, with the fields used here. */
typedef struct {
    u8 unk000[0x10];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012 */
    s16 transparency;           /* 014: also how far the actor has gone to its colour, 0x1000 is all */
    u8 unk016[0xF];
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028: the colour it goes to */
    u8 centerPart;              /* 02B */
    u8 unk02C[0x4C];
    s32 *models[ACTOR_PARTS];   /* 078: one for each part, or 0 */
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    SephirothPart parts[ACTOR_PARTS]; /* 174 */
} SephirothActor;

/* A face's corners in the battle while the body is taken apart. */
typedef struct {
    VECTOR corners[4];          /* 00 */
    s32 flag;                   /* 40 */
} FaceWork;

/* When a face comes off, and its speed. */
typedef struct {
    s16 start;                  /* 00: the frame */
    s16 step;                   /* 02 */
} FaceMove;

typedef struct {
    u8 unk00[0x10];             /* 00 */
    MATRIX matrix;              /* 10 */
} RayWork;

extern SephirothActor battleModels[];
extern u16 first_enemy_look_flags[];
extern u8 cinematicEffectActive;
extern s16 currentDrawTask;
extern MovingEffectTask drawTasks[];

extern MATRIX dead_sephiroth_scene_matrix;
extern SVECTOR *dead_sephiroth_face_corners;
extern s16 dead_sephiroth_camera_script[];
extern FaceWork *dead_sephiroth_cut_work;
extern ModelWork *dead_sephiroth_move_work;
extern MATRIX dead_sephiroth_body_matrix;
extern ModelDrawRequest dead_sephiroth_part_request;
extern MATRIX *dead_sephiroth_body_view;
extern s16 dead_sephiroth_flash_frames[];
extern ModelDrawRequest dead_sephiroth_ray_request;
extern MATRIX dead_sephiroth_ray_view;
extern MATRIX dead_sephiroth_ray_shape;
extern RayWork *dead_sephiroth_ray_work;
extern s32 dead_sephiroth_ray_count;
extern ModelDrawRequest dead_sephiroth_glint_request;
extern s32 dead_sephiroth_glint_count;
extern s32 dead_sephiroth_ray_angle;
extern SVECTOR dead_sephiroth_middle;
extern SVECTOR dead_sephiroth_light_place;
extern SVECTOR dead_sephiroth_faces[FACES][4];
extern SVECTOR dead_sephiroth_face_middles[FACES];
extern s16 dead_sephiroth_face_whiteness[FACES];
extern FaceMove dead_sephiroth_face_moves[FACES];

extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);
extern s32 StartDrawTask(void (*task)(void));
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern void MakeMatrixRelative(MATRIX *base, MATRIX *matrix, MATRIX *result);
extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

extern void *DrawDeadSephirothPart(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR **corners, SVECTOR **middles, s16 **whitening);
extern s32 ReadDeadSephirothCameraFrames(s16 **script);
extern s32 EaseDeadSephirothProgress(s32 part, s32 amount);
extern void GetDeadSephirothScenePlace(s32 actor, s32 part, MATRIX *matrix, SVECTOR *place);
extern void StartDeadSephirothCameraScript(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void CutDeadSephiroth(void);
extern void DissolveDeadSephirothTask(void);
extern void FlashDeadSephirothTask(void);
extern void StartDeadSephirothRaysTask(void);
extern void StartDeadSephirothGlintsTask(void);
extern void WhitenDeadSephirothScreenTask(void);

#endif
