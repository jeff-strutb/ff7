/* The summon Choco/Mog: a chocobo with a moogle on its back runs at the targets, crashes and sees stars. */
#ifndef CHOCOBO_H
#define CHOCOBO_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define SUMMON_ACTOR 3                  /* the summon's place among the actors */
#define HEAD_PART 13                    /* the part of the chocobo that has the eyes */
#define RUN_DISTANCE 15000
#define RUN_FRAMES 60
#define SMOKE_PICTURES 16

/* A random number from low on, below high. */
#define RANDOM_BETWEEN(low, high) ((high) == (low) ? (high) : rand() % ((high) - (low)) + (low))

/* One part of an actor's body. */
typedef struct {
    MATRIX matrix;              /* 00 */
    u8 unk20[0x14];             /* 20 */
} ChocoboPart;

/* Everything that shows one actor in the battle, with the fields used here. */
typedef struct {
    u8 unk000[0x160];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    ChocoboPart parts[50];      /* 174 */
} ChocoboActor;

/* A part of a texture that is drawn at a place in the battle. */
typedef struct {
    s16 left, top;              /* 00: from the place */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    CVECTOR colour;             /* 08: and the kind of the packet */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} SpriteRectRequest;

/* A place in the battle and the flag the geometry processor leaves. */
typedef struct {
    VECTOR place;               /* 00 */
    s32 flag;                   /* 10 */
} ChocoboWork;

extern ChocoboActor battleModels[];

extern u8 chocobo_mog_textures[];
extern SpriteAnimation *chocobo_smoke_pictures[];
extern SVECTOR chocobo_mog_turn;
extern SVECTOR chocobo_mog_place;
extern s16 chocobo_mog_camera_script_a[];
extern s16 chocobo_mog_camera_script_b[];
extern SpriteFrameRequest chocobo_run_smoke_request;
extern SpriteRectRequest chocobo_crash_picture_request;
extern MATRIX chocobo_crash_picture_matrix;
extern ChocoboWork *chocobo_work;
extern SpriteFrameRequest chocobo_star_request;
extern SVECTOR *chocobo_star_place;
extern SpriteFrameRequest chocobo_crash_smoke_request;
extern SVECTOR chocobo_eye_place_a;
extern SVECTOR chocobo_eye_place_b;
extern MATRIX chocobo_eye_matrix_a;
extern MATRIX chocobo_eye_matrix_b;
extern SpriteFrameRequest chocobo_eye_request;
extern RECT chocobo_cleared_area;
extern MATRIX chocobo_mog_space;
extern MATRIX chocobo_mog_view;
extern s32 chocobo_mog_targets;

extern s32 ReadGeomScreen(void);
extern void ImageQueueClear(RECT *area, s32 red, s32 green, s32 blue);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

extern void StartChocoboMogCamera(s16 *script, MATRIX *parentMatrix, s32 actor);
extern MATRIX *SetChocoboMogSpriteMatrix(SVECTOR *place, s16 size, s32 nearer);
extern void StartChocoboMogRunSmoke(void);
extern void RunChocoboMogCrashPicture(void);
extern void StartChocoboMogCrashSmoke(void);

#endif
