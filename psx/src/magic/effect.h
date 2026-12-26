/* What the programs in magic share with the battle: the records of an effect at work, how a model or a sprite is drawn, and the battle's own
   routines and globals. A program's own records belong in a header beside its sources. */
#ifndef EFFECT_H
#define EFFECT_H

#include "ff7.h"

#define TOO_FAR_OUT 0x60000             /* the bits of the geometry processor's flag that spoil a face */
#define FARTHEST_DEPTH 0xFFF

/* ModelDrawRequest.flags */
#define DRAW_HALF_CLEAR 0x08
#define DRAW_OWN_SHADE 0x80

/* The state every running effect task has in the battle. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;

typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;

/* The head of an animated sprite's data. */
typedef struct {
    u8 unk00[4];                /* 00 */
    u8 frames;                  /* 04: how many it has */
    u8 unk05[3];                /* 05 */
} SpriteAnimation;

typedef struct {
    SpriteAnimation *animation;              /* 00 */
    u32 colour;                 /* 04: and the kind of the packets */
    s16 frame;                  /* 08: 0x8000 takes the palette given here */
    s16 palette;                /* 0A */
} SpriteFrameRequest;

/* What one picture of the battle is drawn with. */
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;

/* Everything that shows one actor in the battle. */
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;

/* Two drawing commands, with their colours and points as words. */
typedef struct {
    u32 tag, colour;
    u32 point0, point1, point2;
} PsxFlatTriangle;

typedef struct {
    u32 tag, colour;
    u32 point0, point1, point2, point3;
} PsxFlatQuad;

/* A colour of a drawing command and the byte after it, set as one word. */
#define setColour0(p, c) (*(u32 *)&(p)->r0 = (c))
#define setColour1(p, c) (*(u32 *)&(p)->r1 = (c))
#define setColour2(p, c) (*(u32 *)&(p)->r2 = (c))
#define setColour3(p, c) (*(u32 *)&(p)->r3 = (c))

/* The battle's globals. */
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern void *battle_packet_pointer;
extern volatile u8 battle_paused;
extern SVECTOR camera_eye;
extern SVECTOR camera_target;

extern s32 rand(void);
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void SetFarColor(s32 r, s32 g, s32 b);
extern void AddPrim(u32 *order, void *packet);
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern s32 RotTransPers3(SVECTOR *a, SVECTOR *b, SVECTOR *c, u32 *sa, u32 *sb, u32 *sc, s32 *cue, s32 *flag);
extern s32 RotTransPers4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);

extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);

#endif
