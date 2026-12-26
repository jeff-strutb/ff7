/* What Confusion, Chocobuckle, Cosmo Memory, Breath of the Earth, Great Sound Wave and Great Whirlwind share beside attack_effects.h: short forms for
 * tasks and drawing, and the sound driver's command. */
#ifndef EFFECT_DRAWS_H
#define EFFECT_DRAWS_H

#include "../m_hado/attack_effects.h"

#define RUNNING (&effect_tasks[current_effect_task])
#define START(run) (&effect_tasks[StartEffectTask(run)])
#define RUNNING_DRAW (&drawTasks[currentDrawTask])
#define START_DRAW(run) (&drawTasks[StartDrawTask(run)])

/* Draws a sprite or a model at the place that was set before, and moves the packet pointer on. */
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)

/* Gives the sound driver one of its commands, for a sound that comes from a place. */
#define PLAY_FROM(command, place, sound) \
    sound_command[0] = (command); \
    sound_first_value = GetSoundPan(place); \
    sound_second_value = (sound); \
    RunSoundCommand()

extern s16 sound_command[];
extern s32 sound_first_value;
extern s32 sound_second_value;
extern u8 cinematicEffectActive;

extern void RunSoundCommand(void);

#endif
