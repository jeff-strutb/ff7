/* The summon Fat Chocobo: a very big chocobo falls out of the sky onto the targets and fades away. */
#ifndef FAT_CHOCOBO_H
#define FAT_CHOCOBO_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define ACTORS 10
#define SUMMON_ACTOR 3                  /* the summon's place among the actors */
#define SMOKE_PICTURES 16
#define FALL_FRAMES 15
#define PART_HALF_CLEAR 8               /* a bit of ChocoboActor.partFlags */

/* A random number from low on, below high. */
#define RANDOM_BETWEEN(low, high) ((high) == (low) ? (high) : rand() % ((high) - (low)) + (low))

/* Everything that shows one actor in the battle, with the fields used here. */
typedef struct {
    u8 unk000[0x10];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012 */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028: the colour it goes to as it fades */
    u8 centerPart;              /* 02B */
    u8 unk02C[0x13];
    u8 partFlags[0x129];        /* 03F: one for each part; how many there can be is not known */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ChocoboActor;

extern ChocoboActor battleModels[];

extern u8 fat_chocobo_textures[];
extern MATRIX fat_chocobo_space;
extern SVECTOR fat_chocobo_turn;
extern s16 fat_chocobo_camera_script_a[];
extern s16 fat_chocobo_camera_script_b[];
extern ModelDrawRequest fat_chocobo_shadow_request;
extern MATRIX fat_chocobo_shadow_matrix;
extern MATRIX *fat_chocobo_shadow_view;
extern ModelDrawRequest fat_chocobo_ring_request;
extern MATRIX fat_chocobo_ring_matrix;
extern MATRIX *fat_chocobo_ring_view;
extern SpriteAnimation *fat_chocobo_smoke_pictures[SMOKE_PICTURES];
extern SpriteFrameRequest fat_chocobo_smoke_request;
extern TILE fat_chocobo_sky_tiles[2];
extern s32 fat_chocobo_sky_side;
extern MATRIX fat_chocobo_view;
extern s32 fat_chocobo_targets;

extern MATRIX *SetFatChocoboSpriteMatrix(SVECTOR *place, s32 scale, s32 nearer);
extern void StartFatChocoboCamera(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void RunFatChocoboShadow(void);
extern void RunFatChocoboRing(void);
extern void StartFatChocoboSmoke(void);
extern void ShakeFatChocoboCamera(void);
extern void DropFatChocobo(void);
extern void DrawFatChocoboSky(void);

#endif
