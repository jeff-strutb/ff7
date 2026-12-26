/* What the parts of the enemy skill that jams its target share. */
#ifndef JAMMER_H
#define JAMMER_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define RUNNING (&effect_tasks[current_effect_task])
#define START(run) (&effect_tasks[StartEffectTask(run)])

/* Everything that shows one actor, with the parts this effect starts and ends at. */
typedef struct {
    u8 unk000[0x2B];
    u8 centerPart;              /* 02B */
    u8 unk02C[8];
    u8 launchPart;              /* 034: where what it throws starts */
    u8 unk035[0xB67];
} ActorParts;

extern ActorParts battleModels[];

extern s32 ratan2(s32 y, s32 x);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);

extern void DrawJammerSpark(void);
extern void DrawJammerBurst(void);
extern void DrawJammerPicture(void);
extern void RunJammer(void);

#endif
