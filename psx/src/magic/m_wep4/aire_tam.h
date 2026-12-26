/* What the sources of Aire Tam Storm share: the actor's record as far as it needs it, the particles, and the storm's globals. */
#ifndef AIRE_TAM_H
#define AIRE_TAM_H

#include "../effect.h"

#define ACTORS 10
#define PARTICLES 100                   /* in one of the three lists */

/* ActorState.displayFlags */
#define HIDE_SHADOW 0x01
#define HIDE_CURSOR 0x10

typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    u8 unk30[4];                /* 30 */
} StormBodyPart;

/* What ActorState leaves out. It starts 0x10 bytes into an actor's record; the numbers count from the record's start. */
typedef struct {
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012 */
    u8 unk014[0x11];
    u8 displayFlags;            /* 025 */
    u8 unk026[0x11A];
    StormBodyPart parts[51];    /* 140: the first one is the root */
    u8 unkB9C[0x10];            /* B9C: the head of the next record */
} StormActor;

/* A spark or a puff of smoke. */
typedef struct {
    s16 inUse;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 unk14;                  /* 14 */
    s16 size;                   /* 16: 0x1000 is 1 */
} StormParticle;

extern MATRIX battle_camera_matrix;
extern StormActor actor_bodies[];

extern SpriteFrameRequest aire_tam_minus_spark_request;
extern SpriteFrameRequest aire_tam_plus_spark_request;
extern SpriteFrameRequest aire_tam_smoke_request;
extern SpriteFrameRequest aire_tam_unused_puff_request;

extern void *aire_tam_packet_pointer;
extern MovingEffectTask *aire_tam_packet_task;
extern s32 aire_tam_targets;
extern s32 aire_tam_user;
extern SVECTOR aire_tam_centre;
extern SVECTOR aire_tam_user_place;
extern StormParticle aire_tam_particles[][PARTICLES];
extern s32 aire_tam_target_list[];
extern s32 aire_tam_target_count;
extern SVECTOR aire_tam_kept_places[];
extern SVECTOR aire_tam_kept_turns[];
extern u8 aire_tam_kept_flags[];

extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *m);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s32 size, s32 nearer);
extern void ShowTargetHit(s32 target);

#endif
