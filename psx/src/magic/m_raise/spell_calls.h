/* What the smaller spells and enemy skills use of the battle beyond effect_more.h: more of an actor's record, the drawing tasks, the sprite that
 * is a part of a texture, and further routines and globals. */
#ifndef SPELL_CALLS_H
#define SPELL_CALLS_H

/* effect.h knows fewer fields of an actor than are used here, and effect_more.h gives the sound routine five arguments where the calls here have
 * three. Both declarations are kept out of the way of those below. */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "../effect_more.h"
#undef battleModels
#undef PlayEffectSound

#define ACTORS 10

/* Everything that shows one actor in the battle. The parts are numbers of bones; what each stands for differs from model to model. */
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xE];
    u8 pulseTimer;              /* 024 */
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[4];
    u8 attachPart5;             /* 030: a part, where Falling Rock starts */
    u8 unk031[2];
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorLook;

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

/* A model or a sprite goes into the picture; the packet pointer moves on. */
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
#define DRAW_SPRITE_RECT(request, packets) \
    packets = DrawEffectSprite(request, battle_frame->depths, 12, packets)

extern ActorLook battleModels[];
extern MovingEffectTask drawTasks[];

extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern s32 StartDrawTask(void (*task)(void));
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern void ChangeTexturePage(u32 *order, s32 texturePage);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void ForEachTarget(s32 targets, s32 attacker, s32 pause, void (*start)());
extern s32 CountTargets(s32 targets);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetTargetsSoundPan(s32 targets);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

#endif
