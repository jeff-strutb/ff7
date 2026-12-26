/* The enemy skill Shadow Flare: what its files share. */
#ifndef SHADOW_FLARE_H
#define SHADOW_FLARE_H

/* effect.h knows fewer fields of an actor than are used here, and effect_more.h gives the sound routine five arguments where the calls
 * here have three. Both declarations are kept out of the way of those below. */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound soundWithThreeSounds
#include "../effect_more.h"
#undef battleModels
#undef PlayEffectSound

#define ACTORS 10
#define LARGEST_SIZE 0x7000             /* a size that has grown past what fits is set to this */
#define FADE_FRAME 22                   /* from here on the parts of the blast fade */
#define LAST_FRAME 30

/* BattleActor.displayFlags */
#define ACTOR_FADED 0x01                /* the actor goes to its fade colour */

/* Everything that shows one actor in the battle. */
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 all the way to the fade colour */
    u8 unk016[0xE];
    u8 pulseTimer;              /* 024 */
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028: the colour it fades to */
    u8 centerPart;              /* 02B */
    u8 unk02C[0xB70];
} BattleActor;

/* What an actor's colour was before the attack. */
typedef struct {
    s16 transparency;           /* 00 */
    s16 pulseTimer;             /* 02 */
    u8 red, green, blue;        /* 04 */
    u8 unk07;                   /* 07 */
} SavedActorColour;

/* How the stage is faded behind an effect. effect_more.h knows only the parts of its colour. */
typedef struct {
    u8 red, green, blue;        /* 00: the colour it goes to */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: how far, 0x1000 is all */
} StageFade;

#define STAGE_FADE ((StageFade *)&stage_colour_red)

/* The colour that stands behind the actors in place of the stage. */
typedef struct {
    u8 red, green, blue;        /* 00 */
    u8 shown;                   /* 03 */
    s16 level;                  /* 04: how far it is darkened, 0x1000 is all */
} FlashColour;

/* A textured face whose picture coordinates are set in pairs. */
typedef struct {
    u32 tag, colour;            /* 00 */
    u32 point0;                 /* 08 */
    u16 uv0, palette;           /* 0C */
    u32 point1;                 /* 10 */
    u16 uv1, texturePage;       /* 14 */
    u32 point2;                 /* 18 */
    u16 uv2, unk1E;             /* 1C */
    u32 point3;                 /* 20 */
    u16 uv3, unk26;             /* 24 */
} PairedTexturedQuad;

/* The request for a model is made in the fast RAM each time. */
#define WORK_REQUEST ((ModelDrawRequest *)0x1F800000)

#define NEW_TASK(run) (&effect_tasks[StartEffectTask(run)])

extern s16 barrier_targets;
extern BattleActor battleModels[];
extern u8 shadow_flare_textures[];
extern s32 shadow_flare_model[];
extern s32 shadow_flare_second_model[];
extern TintedSpriteRequest shadow_flare_flame_sprite;
extern TintedSpriteRequest shadow_flare_ground_sprite;
extern s16 shadow_flare_orb_angles[];
extern s16 shadow_flare_orb_second_angles[];
extern void *shadow_flare_packets;
extern MovingEffectTask *shadow_flare_buffer_task;
extern s32 shadow_flare_target;
extern FlashColour shadow_flare_flash;
extern SavedActorColour shadow_flare_saved_colours[];

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);
extern void PlayEffectSound(s32 kind, s32 pan, ...);

extern void ShadowFlarePacketBufferTask(void);
extern void FillShadowFlareBackground(u8 red, u8 green, u8 blue);
extern void DrawShadowFlareBlast(void);
extern void DrawShadowFlareRing(void);
extern void DrawShadowFlareFlicker(void);
extern void DrawShadowFlareOrb(void);
extern void StartShadowFlareBlast(void);
extern void RunShadowFlareOrbs(void);
extern void SetUpShadowFlare(void);
extern void RunShadowFlareScene(void);

#endif
