/* What Confusion and Chocobuckle share: both are in this program, and both send a creature into the battle. */
#ifndef CREATURE_H
#define CREATURE_H

#include "effect_draws.h"

#define EFFECT_SOUND 32

/* The kinds of message to the battle about the creature. */
#define CREATURE_COMES 1
#define CREATURE_GOES 2

/* A task that throws out pictures round a place. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 unk0C[2];               /* 0C */
    s16 reach;                  /* 10: how far the pictures fly at the least */
    s16 size;                   /* 12: 0x1000 is 1 */
    s16 unk14[6];               /* 14 */
} ScatterTask;

/* One picture that flies. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX, stepY, stepZ;    /* 0C */
    s16 unk12;                  /* 12 */
    s16 turn;                   /* 14 */
    s16 turnStep;               /* 16 */
    s16 size;                   /* 18 */
    s16 flicker;                /* 1A: in which of four frames it is twice as bright */
    s16 fall;                   /* 1C: how much faster it falls in each frame */
    s16 unk1E;                  /* 1E */
} PictureTask;

/* The creature's place and turn are those of the actor behind the three of the party. */
extern s16 battle_creature_turn_x;
extern s16 battle_creature_turn_z;
extern SVECTOR battle_creature_place;

extern s32 confusion_creature_data[];
extern TintedSpriteRequest chocobuckle_dust_request;
extern TintedSpriteRequest chocobuckle_burst_request;
extern TintedSpriteRequest confusion_ring_request;
extern TintedSpriteRequest confusion_scatter_request;
extern void *confusion_packet_pointer;
extern s32 *confusion_packet_task;
extern s32 confusion_targets;
extern s32 chocobuckle_target;
extern s32 confusion_attacker;

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);

extern void ConfusionPacketBufferTask(void);
extern void DrawChocobuckleDust(void);
extern void StartChocobuckleDust(void);
extern void DrawChocobuckleBurst(void);
extern void StartChocobuckleBurst(void);
extern void RunConfusionCreature(void);
extern s32 CountChocobuckleFall(s32 height, s32 speed, s32 gravity, s32 floor);
extern void RunChocobuckle(void);
extern void DrawConfusionRingPicture(void);
extern void DrawConfusionScatterPicture(void);
extern void StartConfusionRing(void);
extern void ScatterConfusionPictures(void);
extern void SetUpConfusion(void);
extern void SetUpChocobuckle(void);
extern void ConfusionOrChocobuckleStart(s32 targets, s32 attacker, s32 isChocobuckle);

#endif
