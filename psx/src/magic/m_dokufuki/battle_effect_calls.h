/* What the effects from Poison Breath to Escape need of the battle beside effect_more.h: an actor's record with its body parts, the draw tasks,
 * the drawing macros, and further routines and globals. */
#ifndef BATTLE_EFFECT_CALLS_H
#define BATTLE_EFFECT_CALLS_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define ACTORS 10

/* Draws a sprite or a model at the place that was set before, and moves the packet pointer on. */
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
#define DRAW_TEXTURE_PART(request, packets) \
    packets = DrawEffectSprite(request, battle_frame->depths, 12, packets)

/* The request a routine fills in the fast RAM. */
#define FAST_REQUEST ((ModelDrawRequest *)0x1F800000)

/* A body part of an actor. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} FigurePart;

/* Everything that shows one actor in the battle. The attach parts are numbers of bones; what each stands for differs from model to model. */
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[4];
    s16 homeTurn;               /* 018 */
    u8 unk01A[0xB];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    FigurePart parts[50];       /* 174 */
} JointedFigure;

/* A part of a texture that is drawn at a place in the battle. */
typedef struct {
    s16 left, top;              /* 00: from the place */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    CVECTOR colour;             /* 08: and the kind of the packet */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} SpriteRectRequest;

/* The head of an animated sprite's data, with the number of its pictures as a whole word. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;

extern JointedFigure battleModels[];
extern MovingEffectTask drawTasks[];
extern s16 effect_task_count;

/* The sound driver's command and its values. */
extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s32 sound_third_value;

extern s32 ratan2(s32 y, s32 x);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);

extern void RunSoundCommand(void);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern s32 StartDrawTask(void (*task)(void));
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern void StartFootDust(s32 actor);
extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);
extern void ChangeTexturePage(u32 *order, s32 texturePage);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void ForEachTarget(s32 targets, s32 action, s32 pause, void (*start)());
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

#endif
