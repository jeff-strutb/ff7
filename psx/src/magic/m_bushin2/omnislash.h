/* What the parts of Cloud's limit break Omnislash share: more of an actor's record, the ways to start a part and to put it on an actor, the
 * program's globals and its routines. */
#ifndef OMNISLASH_H
#define OMNISLASH_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define BLOWS 15
#define LAST_BLOW 14
#define RUSH_STREAKS 200

/* A body part of an actor, or the actor itself: where it is and how it is turned. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} BodyPart;

/* Everything that shows one actor in the battle, with the fields used here. */
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032[4];
    u8 attachPart11;            /* 036 */
    u8 unk037[0x109];
    MATRIX matrix;              /* 140: a BodyPart begins here */
    s16 turnX, turnY, turnZ;    /* 160 */
    s16 unk166;                 /* 166 */
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} OmnislashActor;

/* An actor's place and turn as vectors, and the actor as a body part. */
#define ACTOR_PLACE(actor) ((SVECTOR *)&battleModels[actor].x)
#define ACTOR_TURN(actor) ((SVECTOR *)&battleModels[actor].turnX)
#define ACTOR_ROOT(actor) ((BodyPart *)&battleModels[actor].matrix)

/* The task that runs, and a new one for a part of the effect. */
#define RUNNING_PART (&effect_tasks[current_effect_task])
#define START_PART(run) (&effect_tasks[StartEffectTask(run)])

/* Puts a part of the effect on the middle of an actor's body. */
#define PUT_ON_ACTOR(part, actor) GetActorBonePosition(actor, battleModels[actor].centerPart, &(part)->place)

/* A model or a sprite goes into the picture; the packet pointer moves on. */
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame(request, battle_frame->depths, 12, packets)

/* Turns, sizes and places a matrix in the battle and makes it the present one. */
#define SET_PART_MATRIX(own, view, position) \
    (own).t[0] = (position).vx; \
    (own).t[1] = (position).vy; \
    (own).t[2] = (position).vz; \
    CompMatrix(&battle_camera_matrix, &(own), &(view)); \
    SetRotMatrix(&(view)); \
    SetTransMatrix(&(view))

extern OmnislashActor battleModels[];

/* The program's globals. */
extern void *omnislash_packet_pointer;                /* where the next packet of Omnislash goes */
extern s16 omnislash_actor;                  /* the actor */

extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);

/* The program's routines. */
extern void DrawOmnislashCut(void);
extern void DrawOmnislashLastCut(void);
extern void DrawOmnislashStreak(void);
extern void DrawOmnislashGlowRay(void);
extern void DrawOmnislashLeapRay(void);
extern void DrawOmnislashBackdrop(void);
extern void DrawOmnislashGlow(void);
extern void DrawOmnislashWave(void);
extern void StartOmnislashDust(SVECTOR *place, s16 speed, s16 rise, s16 count);
extern void StartOmnislashSparks(void);
extern void DrawOmnislashAura(void);
extern void DrawOmnislashLeapRing(void);
extern void DrawOmnislashTargetRing(void);
extern void DrawOmnislashLeapGlow(void);
extern void FlashOmnislashScreen(void);
extern void StartOmnislashStreaks(void);

#endif
