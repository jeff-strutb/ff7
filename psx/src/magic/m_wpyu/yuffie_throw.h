/* What the throw of Yuffie's weapons and the command Coin work with. */
#ifndef YUFFIE_THROW_H
#define YUFFIE_THROW_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../m_wpba/weapon_throw.h"
#undef battleModels

#define EFFECT_SOUND 32
#define QUARTER_TURN 0x400
#define COINS 24                        /* shared among the targets */
#define COIN_SIZE 0xCCC
#define MOST_TARGETS 6

/* coin_throw_step, the step of the coin throw */
#define COINS_THROW 0
#define COINS_MIX 1                     /* the order of the targets is mixed for a new round */
#define COINS_DONE 2

/* The frame a blade or a coin should end in. */
#define LIFE(weapon) ((weapon)->target)

/* Everything that shows one actor in the battle, with the fields the throws use. */
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012 */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[0x134];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ThrowActor;

/* A target of the coins. */
typedef struct {
    s32 actor;                  /* 00 */
    SVECTOR place;              /* 04: the spare word is the radius of its body, at most 1200 */
    s32 coinsThrown;            /* 0C: at it so far */
    s32 unk10;                  /* 10 */
} CoinTarget;

#define RADIUS(coinTarget) ((coinTarget).place.pad)

extern ThrowActor battleModels[];
extern s32 coin_model[];
extern VECTOR yuffie_throw_model_axis;
extern void *yuffie_packet_pointer;
extern s32 coin_throw_target_count;
extern s32 yuffie_throw_target_mask;
extern s32 yuffie_throw_target;
extern s32 yuffie_throw_thrower;
extern SVECTOR yuffie_throw_target_place;
extern SVECTOR yuffie_throw_start_place;
extern VECTOR yuffie_throw_facing;
extern VECTOR yuffie_throw_direction;
extern s32 *yuffie_throw_model;
extern s32 yuffie_throw_motion;
extern CoinTarget coin_throw_targets[MOST_TARGETS];
extern s32 coin_throw_order[MOST_TARGETS];
extern s32 coin_throw_turn;
extern s32 coin_throw_step;
extern s32 coin_throw_share;

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern void DrawYuffieThroughWeapon(void);
extern void DrawYuffieReturnWeapon(void);
extern void DrawYuffieSwarmWeapon(void);
extern void DrawYuffieSwarmBlade(void);
extern void DrawThrownCoin(void);
extern void RunCoinThrow(void);
extern void StartYuffieWeaponThrow(s32 targets, s32 thrower);

#endif
