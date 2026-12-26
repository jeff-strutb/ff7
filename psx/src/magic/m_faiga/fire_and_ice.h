/* What the spells Fire, Fire 2, Fire 3, Flare, Freeze and Esuna and the attack Flame Thrower need of the battle beside effect_more.h: an actor's
 * record with its body parts, the colour of the stage, the drawing macros and more of the battle's routines. */
#ifndef FIRE_AND_ICE_H
#define FIRE_AND_ICE_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define ACTORS 10
#define LARGEST_SIZE 0x7000             /* a size that has grown past what fits is set to this */
#define LARGEST_TARGET 1900             /* a blast is never made for a larger one */
#define DARK_STAGE 0xE00                /* how far the stage is faded behind a spell of fire */
#define MIDDLE_BRIGHTNESS 0x80          /* a texture has its own colours at this brightness */

/* A body part of an actor. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} SpellActorPart;

/* Everything that shows one actor in the battle. */
typedef struct {
    u8 unk000[0x10];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[7];
    u8 attachPart8;             /* 033: body parts an effect may hang on */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x12B];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    SpellActorPart parts[50];   /* 174 */
} SpellActor;

/* A part of a texture that is drawn at a place in the battle. */
typedef struct {
    s16 left, top;              /* 00: from the place */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    CVECTOR colour;             /* 08: and the kind of the packet */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} SpriteRectRequest;

/* The task that is running, and a new one, as a task of a given kind. */
#define THIS_TASK(kind) ((kind *)&effect_tasks[current_effect_task])
#define NEW_TASK(kind, run) ((kind *)&effect_tasks[StartEffectTask(run)])

/* How the stage is faded behind an effect. effect_more.h knows only the parts of its colour. */
typedef struct {
    u8 red, green, blue;        /* 00: the colour it goes to */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: how far, 0x1000 is all */
} StageFade;

#define STAGE_FADE ((StageFade *)&stage_colour_red)

/* The request for a model that is made in the fast RAM each time. */
#define WORK_REQUEST ((ModelDrawRequest *)0x1F800000)

/* A model or a sprite goes into the picture at the place that was set before; the packet pointer moves on. */
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
#define DRAW_SPRITE_RECT(request, packets) \
    packets = DrawEffectSprite(request, battle_frame->depths, 12, packets)

extern s32 battle_frame_side;
extern s16 actionTargets;
extern SpellActor battleModels[];
extern s16 effect_task_count;

extern s32 RotTransPers(SVECTOR *v, DVECTOR *screen, s32 *cue, s32 *flag);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern s32 ReadGeomScreen(void);

extern void MakeMatrixRelative(MATRIX *base, MATRIX *matrix, MATRIX *result);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void ForEachTarget(s32 targets, s32 attacker, s32 pause, void (*start)());
extern s32 CountTargets(s32 targets);
extern s32 GetActorScaledRadius(s32 actor);
extern s32 GetTargetsSoundPan(s32 targets);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

#endif
