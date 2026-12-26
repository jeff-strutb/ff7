/* What the parts of the limit break Healing Wind share. */
#ifndef HEALING_WIND_H
#define HEALING_WIND_H

/* effect.h knows fewer fields of an actor than are used here, and effect_more.h gives the sound routine five numbers where this program passes three.
   Their declarations are kept out of the way of the ones below. */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound playSoundsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels
#undef PlayEffectSound

#define ACTORS 10
#define RIBBONS 100
#define TRAIL_POINTS 8                  /* a power of two */
#define SPIRAL_FRAMES 30
#define PACKET_BYTES 0x10000

/* The two parts of the caster the light shines between. */
#define ONE_LIGHT_PART 12
#define OTHER_LIGHT_PART 17

/* A body part of an actor. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} BodyPart;

/* Everything that shows one actor, with its body parts. */
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012 */
    u8 unk014[0x12C];
    BodyPart root;              /* 140: the actor itself */
    BodyPart parts[50];         /* 174 */
} HealedActor;

/* The head of an animated sprite's data, with its count as a word. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} CountedAnimation;

typedef struct {
    CountedAnimation *animation;             /* 00 */
    u32 colour;                 /* 04 */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} CountedFrameRequest;

/* A request for a sprite that is one rectangle of a texture. */
typedef struct {
    s16 x, y;                   /* 00 */
    u8 u, v, width, height;     /* 04 */
    u32 colour;                 /* 08 */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} SpriteRectRequest;

/* A task that stands at one place: the light, a twinkle. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    u8 unk04[4];                /* 04 */
    SVECTOR place;              /* 08 */
    u8 unk10[4];                /* 10 */
    CountedAnimation *animation;             /* 14 */
    s16 size;                   /* 18 */
    u8 unk1A[6];                /* 1A */
} LightTask;

/* The twinkles that go round one target. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    u8 unk06[2];                /* 06 */
    SVECTOR offset;             /* 08: from the target, before it is turned */
    s16 angle;                  /* 10 */
    s16 angleStep;              /* 12 */
    u8 unk14[0xC];              /* 14 */
} SpiralTask;

/* A ribbon of light that flies away from the caster, and the places it has been at. */
typedef struct {
    s16 inUse;                  /* 00 */
    s16 next;                   /* 02: where in the trail the next place goes */
    s16 angle;                  /* 04 */
    s16 angleStep;              /* 06 */
    s16 age;                    /* 08 */
    u8 unk0A[2];                /* 0A */
    SVECTOR offset;             /* 0C: from the caster, before it is turned */
    u8 unk14[8];                /* 14 */
    SVECTOR trail[TRAIL_POINTS];             /* 1C */
} Ribbon;

extern HealedActor battleModels[];
extern s16 effect_task_count;

extern u8 healing_wind_textures[];
extern CountedAnimation healing_wind_twinkle_odd;
extern CountedAnimation healing_wind_twinkle_even;
extern SVECTOR healing_wind_hand_offset;
extern ModelDrawRequest healing_wind_light_request;
extern CountedFrameRequest healing_wind_twinkle_request;
extern SVECTOR healing_wind_spiral_turn;
extern SpriteRectRequest healing_wind_fleck_request;
extern SVECTOR healing_wind_ribbon_turn;
extern s32 healing_wind_caster;
extern HealedActor *healing_wind_caster_state;
extern SVECTOR *healing_wind_caster_place;
extern s32 healing_wind_targets;
extern Ribbon healing_wind_ribbons[];
extern u8 healing_wind_packets[][PACKET_BYTES];
extern void *healing_wind_next_packet;

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);

extern void MakeMatrixRelative(MATRIX *base, MATRIX *m, MATRIX *result);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

extern void DrawHealingWindLight(void);
extern void DrawHealingWindTwinkle(void);
extern void RunHealingWindSpiral(void);
extern void DrawHealingWindRibbon(Ribbon *ribbon);
extern void MoveHealingWindRibbon(Ribbon *ribbon);
extern void RunHealingWindRibbons(void);
extern Ribbon *TakeHealingWindRibbon(void);
extern void RunHealingWind(void);
extern void SwapHealingWindPackets(void);

#endif
