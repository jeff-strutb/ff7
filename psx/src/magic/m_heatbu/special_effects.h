/* What some spells, special attacks and limit breaks need of the battle beside effect_more.h: more of an actor's record, the sprite that is a
 * part of a texture, the sound driver's command, and further routines and globals. */
#ifndef SPECIAL_EFFECTS_H
#define SPECIAL_EFFECTS_H

/* effect.h knows fewer fields of an actor than are used here, and effect_more.h gives the sound routine five arguments where the calls
 * here have three. Both declarations are kept out of the way of those below. */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "../effect_more.h"
#undef battleModels
#undef PlayEffectSound

#define ACTORS 10
#define SOUND_IN_THE_MIDDLE 64
#define STAGE_DARK 0x1000

/* Working memory in the fast RAM. */
#define FAST_REQUEST ((ModelDrawRequest *)0x1F800000)

/* The bits of ActorFigure.displayFlags. */
#define ACTOR_HALTED 0x02

/* Everything that shows one actor in the battle, with the fields these effects use. */
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    u8 unk00C[6];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x11];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[6];
    u8 attachPart7;             /* 032: body parts an effect may hang on */
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x10B];
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;

/* An actor's weapon, from its matrix on. */
typedef struct {
    MATRIX matrix;              /* 00 */
    u8 unk20[0x20];             /* 20 */
} WeaponPlace;

/* The head of an animated sprite's data, with the number of its pictures as a whole word. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;

/* A part of a texture that is drawn at a place in the battle. */
typedef struct {
    s16 left, top;              /* 00: from the place */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    CVECTOR colour;             /* 08: and the kind of the packet */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} SpriteRectRequest;

extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s16 stage_fade_level;
extern WeaponPlace actorWeapons[];
extern u8 cinematicEffectActive;
extern u8 effectTargetList[];
extern ActorFigure battleModels[];
extern s16 deathTargets;

extern s32 ratan2(s32 y, s32 x);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern MATRIX *TransposeMatrix(MATRIX *matrix, MATRIX *result);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);

extern void RunSoundCommand(void);
extern void EndActorSpecialLook(u8 actor);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern void MakeMatrixRelative(MATRIX *base, MATRIX *matrix, MATRIX *result);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void OrthonormalizeFromSecondColumn(MATRIX *matrix);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void ForEachTarget(s32 targets, s32 action, s32 pause, void (*start)());
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetTargetsSoundPan(s32 targets);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

#endif
