/* What the four programs of the gravity spells share: Demi, Demi2, Demi3 on one target and Demi3 on all. */
#ifndef DEMI_H
#define DEMI_H

#include "../m_hado/attack_effects.h"

#define FAST_RAM 0x1F800000

/* The texture page's part that says how a half clear packet is mixed with the picture. */
#define PAGE_ADDS 0x20
#define PAGE_TAKES_AWAY 0x40

/* A running task of the spells that keep a target in front of the place. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that what the picture's clock is ahead of the frames */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 attacker;               /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10: a way, a turn or a distance from the place on the screen */
    s16 nearer;                 /* 18: how far towards the camera it is drawn; for the ring its radius */
    s16 size;                   /* 1A */
    s16 unk1C[2];               /* 1C */
} DemiEffectTask;

#define RUNNING_DEMI_TASK ((DemiEffectTask *)&effect_tasks[current_effect_task])
#define START_DEMI_TASK(run) ((DemiEffectTask *)&effect_tasks[StartEffectTask(run)])

/* Draws a sprite, a part of a texture or a model at the place that was set before, and moves the packet pointer on. */
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
#define DRAW_RECT(request, packets) \
    packets = DrawEffectSprite(request, battle_frame->depths, 12, packets)
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)

extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern void ChangeTexturePage(u32 *order, s32 texturePage);

#endif
