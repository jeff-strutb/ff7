/* What some effects use of the battle beyond effect.h: more of an actor's record, the sprite made of a
 * part of a texture, and more of the battle's routines and globals. */
#ifndef BATTLE_CALLS_H
#define BATTLE_CALLS_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect.h"
#undef battleModels

#define ACTORS 10

/* A part of a texture that is drawn at a place in the battle. */
typedef struct {
    u8 unk00[4];                /* 00 */
    u8 u;                       /* 04 */
    u8 v;                       /* 05 */
    u8 unk06[10];               /* 06 */
} SpriteRectRequest;

/* How the stage is faded behind an effect. */
typedef struct {
    u8 red, green, blue;        /* 00: the colour it goes to */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: how far, 0x1000 is all */
} StageFade;

/* A message an effect sends to the battle. */
typedef struct {
    s16 target;                 /* 00 */
    u8 unk02[0xE];              /* 02 */
    s16 number;                 /* 10: which of the hits it is */
    u8 unk12[2];                /* 12 */
} EffectMessage;

/* The bits of ActorBody.displayFlags. */
#define ACTOR_HALTED 0x02
#define ACTOR_HIDDEN 0x04
#define ACTOR_NO_SHADOW 0x10
#define ACTOR_PRESENT 0x80

/* Everything that shows one actor in the battle. */
typedef struct {
    u8 unk000[8];
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    s16 shadowOffsetZ;          /* 00C: -1 for a shadow in the actor's middle */
    s16 unk00E;
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xF];
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028: the colour it goes to as it fades */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0xA];
    u8 partFlags[0x101];        /* 03F: one for each part; how many there can be is not known */
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0x2C];
    s16 firstPartX;             /* 19C */
    s16 firstPartY;             /* 19E */
    s16 firstPartZ;             /* 1A0 */
    u8 unk1A2[0x9FA];
} ActorBody;

/* An actor's weapon. */
typedef struct {
    u8 unk00[8];                /* 00 */
    MATRIX matrix;              /* 08 */
    u8 unk28[0x14];             /* 28 */
    s16 partCount;              /* 3C */
    u8 partFlags[2];            /* 3E */
} ActorWeapon;

extern StageFade stage_colour_red;
extern s32 battle_frame_side;
extern u8 stage_hide_flags;
extern MATRIX battle_camera_matrix;
extern ActorWeapon actor_weapons[];
extern u8 cinematicEffectActive;
extern u8 effectTargetList[];
extern ActorBody battleModels[];

extern s32 SquareRoot0(s32 n);
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern void DpqColor(CVECTOR *colour, s32 cue, CVECTOR *result);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void MakeMatrixRelative(MATRIX *base, MATRIX *matrix, MATRIX *result);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void ChangeTexturePage(u32 *order, s32 texturePage);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern EffectMessage *NewEffectMessage(s32 kind);
extern void FadeStageBrightness(s32 level, s32 frames);
extern void ForEachTarget(s32 targets, s32 action, s32 pause, void (*start)());
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetSoundPan(SVECTOR *place);
extern s32 GetTargetsSoundPan(s32 targets);
extern void ShowTargetHit(s32 target);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

#endif
