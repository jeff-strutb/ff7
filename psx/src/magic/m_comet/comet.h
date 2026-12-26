/* What Comet and Comet 2 share: the task of their pictures and more of the battle. */
#ifndef COMET_H
#define COMET_H

#include "../m_hado/attack_effects.h"

#define FAST_RAM 0x1F800000
#define UNDER_GROUND ((u32 *)&battle_frame->layers[8])

#define SPARKS_A_FRAME 3

/* The task of the pictures of a comet. All have state, frame and place; the rest is for the stones that jump off the place of the hit, and the
 * rock uses step too. */
typedef struct {
    s16 state;                  /* 00: how often a stone has touched the ground, -1 ends the task */
    s16 frame;                  /* 02: a stone counts from the second touch on */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    u8 turnX, turnY, turnZ;     /* 14: 256 to the full turn */
    u8 unk17;                   /* 17 */
    u8 turnStepX, turnStepY, turnStepZ; /* 18 */
    u8 unk1B;                   /* 1B */
    s16 size;                   /* 1C */
    s16 kind;                   /* 1E: which of the two models */
} CometTask;

/* 1 when the battle keeps the textures of the last effect. */
extern u8 actionEffectWaiting;

extern VECTOR *ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern void SetTile1(TILE_1 *tile);
extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);

#endif
