/* The limit break Finishing Touch: its records, its globals and what its files share. */
#ifndef FINISHING_TOUCH_H
#define FINISHING_TOUCH_H

#include "../m_gas/attack_calls.h"

#define PACKET_BYTES 0xE000             /* the two halves of the packet buffer lie this far apart */

/* The bits of the limit break's state. Below bit 7 and at bit 7 stand the two parts the battle waits for. */
#define FIRST_PART_OVER 0x40
#define SECOND_PART_OVER 0x80
#define KILLS_ITSELF 0x20000000         /* the attacker is the only target */
#define WAITS_FOR_SECOND_PART 0x40000000
#define EFFECT_OVER 0x80000000

/* The wind: a tube of rings that stand one above the other. */
#define WIND_RINGS 16
#define RING_POINTS 16

#define DUST_PUFFS 140
#define LANDING_PUFFS 48

typedef struct {
    SVECTOR center;             /* 00 */
    SVECTOR sway;               /* 08: three angles; the ring is off the middle by them */
    s32 radius;                 /* 10 */
} WindRing;

/* A puff of dust that slides over the ground. */
typedef struct {
    s16 inUse;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 unk14;                  /* 14 */
    s16 size;                   /* 16 */
} DustPuff;

/* A target the wind lifts. The parts of a large enemy are actors of their own that stand at one place: they follow the one that is lifted. */
typedef struct {
    s16 wait;                   /* 00: frames before it is lifted, -1 when it is not lifted */
    s16 followerCount;          /* 02 */
    s32 followers[ACTORS];      /* 04 */
} LiftedTarget;

/* The drawing task that lifts one target. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    u8 unk04[2];                /* 04 */
    s16 speed;                  /* 06: upwards, below 0; on the way down the height */
    u8 unk08[2];                /* 08 */
    s16 fallStep;               /* 0A */
    s16 turnSpeed;              /* 0C */
    s16 turnStep;               /* 0E */
    u8 unk10[4];                /* 10 */
    s16 actor;                  /* 14 */
    s16 wait;                   /* 16 */
    s16 headHeight;             /* 18: added while it falls head down */
    s16 dies;                   /* 1A: it does not come down again */
    s16 waited;                 /* 1C */
    u8 unk1E[2];                /* 1E */
} LiftTask;

/* A task that was just started, with either way to fill it in. */
typedef union {
    MovingEffectTask effect;
    LiftTask lift;
} StartedTask;

/* The task of the dust where a target lands. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 slowest;                /* 0C */
    s16 speedRange;             /* 0E */
    s16 size;                   /* 10 */
    u8 unk12[2];                /* 12 */
    s16 nearest;                /* 14: from the place to where a puff starts */
    s16 distanceRange;          /* 16 */
    s16 sendingFrames;          /* 18 */
    s16 puffsPerFrame;          /* 1A */
    s16 actor;                  /* 1C */
    u8 unk1E[2];                /* 1E */
} LandingTask;

/* A character's weapon. */
typedef struct {
    u8 unk00[8];                /* 00 */
    MATRIX matrix;              /* 08 */
    u8 unk28[0x18];             /* 28 */
} ActorWeapon;

extern ActorWeapon actor_weapons[];
extern u16 deathTargets;
extern s16 drawTaskCount;

extern u8 *finishing_touch_packet_buffers;
extern void *finishing_touch_packets;
extern s32 *finishing_touch_packet_task;
extern u32 finishing_touch_targets;
extern s32 finishing_touch_attacker;
extern SVECTOR finishing_touch_sword_place;
extern SVECTOR finishing_touch_home_places[ACTORS];
extern SVECTOR finishing_touch_home_turns[ACTORS];
extern u8 finishing_touch_home_flags[ACTORS];
extern DustPuff finishing_touch_landing_puffs[ACTORS][LANDING_PUFFS];
extern DustPuff finishing_touch_dust_puffs[DUST_PUFFS];
extern SVECTOR finishing_touch_wind_place;
extern LiftedTarget finishing_touch_lifted[ACTORS];
extern s32 finishing_touch_state;

extern void UpdateFinishingTouchRock(void);
extern void UpdateFinishingTouchWind(void);
extern void GetPointOnBone(MATRIX *part, SVECTOR *offset, SVECTOR *place);
extern void UpdateFinishingTouchDust(void);
extern void UpdateFinishingTouchLanding(void);
extern void LiftFinishingTouchTarget(void);
extern void FinishingTouchPuffUnused(void);
extern void UpdateFinishingTouchFlash(void);
extern void UpdateFinishingTouchGlint(void);

extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *m);

#endif
