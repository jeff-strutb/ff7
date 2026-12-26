/* What the parts of the enemy skill that jams all its targets at once share. */
#ifndef JAMMER2_H
#define JAMMER2_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define RUNNING (&effect_tasks[current_effect_task])
#define START(run) (&effect_tasks[StartEffectTask(run)])
#define ACTORS 10
#define FULL_BRIGHTNESS 8

/* Everything that shows one actor, with the parts this effect starts and ends at. */
typedef struct {
    u8 unk000[0x2B];
    u8 centerPart;              /* 02B */
    u8 unk02C[8];
    u8 launchPart;              /* 034: where what it throws starts */
    u8 unk035[0xB67];
} ActorParts;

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

extern ActorParts battleModels[];

extern u8 jammer2_textures[];
extern CountedFrameRequest jammer2_spark_request;
extern CountedAnimation *jammer2_spark_animations[];
extern s16 jammer2_pattern_brightness;
extern VECTOR jammer2_pattern_scale;
extern ModelDrawRequest jammer2_pattern_request;
extern s16 jammer2_saved_center_x;
extern s16 jammer2_saved_center_y;
extern void *jammer2_next_packet;
extern s32 jammer2_targets;

extern s32 ratan2(s32 y, s32 x);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);

extern void Jammer2PacketBufferTask(void);
extern void DrawJammer2Spark(void);
extern void DrawJammer2Burst(void);
extern void DrawJammer2Pattern(void);
extern void DrawJammer2Picture(void);
extern void RunJammer2(void);

#endif
