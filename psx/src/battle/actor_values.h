/* The values of an actor in full, for the routines that need places battle_rules.h leaves open. The table is the same
 * as battleActors in the script variables. */
#ifndef ACTOR_VALUES_H
#define ACTOR_VALUES_H

typedef struct {
    s32 statuses;                       /* 0x00 */
    s32 flags;                          /* 0x04 */
    s8 kind;                            /* 0x08 */
    u8 level;                           /* 0x09 */
    u8 unk0A[5];                        /* 0x0A */
    u8 evade;                           /* 0x0F */
    u8 idleAnimation;                   /* 0x10 */
    u8 hurtAnimation;                   /* 0x11 */
    u8 backDamageRate;                  /* 0x12 */
    u8 size;                            /* 0x13 */
    u8 speed;                           /* 0x14 */
    u8 luck;                            /* 0x15 */
    u8 forcedIdleAnimation;             /* 0x16 */
    u8 coveredNameNumber;               /* 0x17 */
    u16 scriptTargets;                  /* 0x18  the targets its script has chosen last */
    u8 unk1A[0xE];                      /* 0x1A */
    u16 mp;                             /* 0x28 */
    u16 maxMp;                          /* 0x2A */
    u32 hp;                             /* 0x2C */
    u32 maxHp;                          /* 0x30 */
    u8 unk34[0x10];                     /* 0x34 */
    s32 previousStatuses;               /* 0x44 */
    u8 unk48[0x20];                     /* 0x48 */
} ActorValues;

extern ActorValues actorValues[];

#endif
