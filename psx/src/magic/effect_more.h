/* More of what the programs in magic share, beside effect.h: the messages to the battle, a task with every value on its own, the stack in the
   fast RAM, and further routines and globals of the battle. Programs written before it have the same in headers of their own. */
#ifndef EFFECT_MORE_H
#define EFFECT_MORE_H

#include "effect.h"

/* ModelDrawRequest.flags, beside those of effect.h */
#define DRAW_BOTH_SIDES 0x20

/* A running effect task with every value on its own. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX;                  /* 0C */
    s16 stepY;                  /* 0E: often an angle */
    s16 stepZ;                  /* 10 */
    s16 valueB;                 /* 12: often how fast that angle grows */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18 */
    s16 stepD;                  /* 1A */
    s16 valueE;                 /* 1C: often which one of several it is */
    s16 valueF;                 /* 1E */
} ShownEffectTask;

#define RUNNING_TASK ((ShownEffectTask *)&effect_tasks[current_effect_task])
#define START_TASK(run) ((ShownEffectTask *)&effect_tasks[StartEffectTask(run)])

/* The distance from an actor's middle to its outside. */
#define BODY_RADIUS(actor) (*(s16 *)&battleModels[actor].unk008[0xA])

/* What the battle is told while an effect runs. */
typedef struct {
    s16 target;                 /* 00 */
    s16 unk02;                  /* 02 */
    s16 x, y, z;                /* 04 */
    s16 unk0A;                  /* 0A */
    void *data;                 /* 0C: the textures, for most kinds */
    s16 angle;                  /* 10 */
    s16 unk12;                  /* 12 */
} EffectMessage;

/* A request for an animated sprite whose colour is set byte by byte. */
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;

/* Colour and kind of such a request, set as one word. */
#define setSpriteColour(request, c) (*(u32 *)&(request).colour = (c))

/* The stack goes to the end of the fast RAM while a mesh is drawn, and back. */
#define SetFastStack(top) \
    __asm__ volatile("move $8,%0" : : "r"(top) : "$8", "memory"); \
    __asm__ volatile("sw $29,0($8)" : : : "$8", "memory"); \
    __asm__ volatile("addiu $8,$8,-4" : : : "$8", "memory"); \
    __asm__ volatile("move $29,$8" : : : "$8", "memory")
#define ResetStack() \
    __asm__ volatile("addiu $29,$29,4" : : : "$8", "memory"); \
    __asm__ volatile("lw $29,0($29)" : : : "$8", "memory")
#define FAST_STACK_TOP 0x1F8003FC

extern s32 SquareRoot0(s32 n);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v, VECTOR *result);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *result);
extern MATRIX *MulMatrix2(MATRIX *a, MATRIX *b);
extern void DpqColor(CVECTOR *colour, s32 part, CVECTOR *result);

extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern EffectMessage *NewEffectMessage(s32 kind);

/* ActorState with the turn the actor stands in. */
typedef struct {
    u8 unk000[0x160];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorBody;

#define ACTOR_BODIES ((ActorBody *)battleModels)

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
extern void FadeStageBrightness(s32 level, s32 frames);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern void ShowTargetHit(s32 target);
extern s32 GetSoundPan(SVECTOR *place);

#endif
