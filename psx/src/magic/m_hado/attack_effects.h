/* What the programs of the enemy attacks need of the battle beside effect_more.h: more of an actor's record, the draw tasks, the sprite that is
 * a part of a texture, and further routines and globals. */
#ifndef ATTACK_EFFECTS_H
#define ATTACK_EFFECTS_H

/* effect.h knows fewer fields of an actor than are used here, and effect_more.h gives the sound routine five arguments where the calls
 * here have three. Both declarations are kept out of the way of those below. */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "../effect_more.h"
#undef battleModels
#undef PlayEffectSound

#define ACTORS 10

/* Everything that shows one actor in the battle. The parts are numbers of bones; what each stands for differs from model to model. */
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;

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

extern ActorFigure battleModels[];
extern MovingEffectTask drawTasks[];
extern s16 currentDrawTask;
extern s16 effect_task_count;
extern s16 hitTargetMask;
extern u8 singleTargetActor;

extern s32 ratan2(s32 y, s32 x);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern s32 StartDrawTask(void (*task)(void));
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern void ImageQueueLoad(RECT *area, u16 *picture);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void OrthonormalizeFromSecondColumn(MATRIX *matrix);
extern void ForEachTarget(s32 targets, s32 action, s32 pause, void (*start)());
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetTargetsSoundPan(s32 targets);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

#endif
