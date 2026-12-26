/* What the three forms of the summon Bahamut share: records of their effects, and routines and globals of the battle that effect.h
 * leaves out. The addresses of a form's own program are in a header of their own (bahamut_program.h for the first form). */
#ifndef BAHAMUT_H
#define BAHAMUT_H

#include "../effect.h"

#define SUMMON_ACTOR 3                  /* the summon's place among the actors */
#define TARGETS 10
#define FAST_RAM 0x1F800000

/* ModelDrawRequest.flags, beside those of effect.h */
#define DRAW_BOTH_SIDES 0x20

/* What the battle is told while an effect runs. */
typedef struct {
    s16 target;                 /* 00 */
    s16 unk02;                  /* 02 */
    s16 x, y, z;                /* 04 */
    s16 unk0A;                  /* 0A */
    u8 *textures;               /* 0C */
    s16 angle;                  /* 10 */
    s16 unk12;                  /* 12 */
} EffectMessage;

/* A sprite request whose colour is set part by part. */
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04: and the kind of the packets */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} ShadedSpriteRequest;

/* Working memory for a model with a size of its own, in the fast RAM. */
typedef struct {
    SVECTOR turn;               /* 00 */
    VECTOR scale;               /* 08 */
    MATRIX matrix;              /* 18 */
} ModelWork;

/* The battle's globals. */
extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern u8 stage_hide_flags;
extern MATRIX battle_camera_matrix;

extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern MATRIX *RotMatrixX(s32 angle, MATRIX *m);
extern MATRIX *RotMatrixY(s32 angle, MATRIX *m);
extern MATRIX *RotMatrixZ(s32 angle, MATRIX *m);
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);

extern void WaitForEffectLoad(void);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern EffectMessage *NewEffectMessage(s32 kind);
extern void FadeStageBrightness(s32 level, s32 frames);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
extern void PlayEffectSound(s32 kind, s32 pan, s32 sound0, s32 sound1, s32 sound2);
extern void ShowTargetHit(s32 target);

#endif
