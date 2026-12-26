/* What the missile, the water attacks, the avalanche, Big Guard, Mindblow, Meteorain and the dragon's limit break need of the battle beside
 * special_effects.h: the ways to draw, the tasks for drawing, and points of light. */
#ifndef EFFECT_CALLS_H
#define EFFECT_CALLS_H

#include "../m_heatbu/special_effects.h"

/* A model or a sprite goes into the picture; the packet pointer moves on. */
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
#define DRAW_SPRITE_RECT(request, packets) \
    packets = DrawEffectSprite(request, battle_frame->depths, 12, packets)

/* A command to the sound driver: what to do, where between left and right, which sound. */
#define SOUND_COMMAND(command, pan, sound) \
    sound_command = (command); \
    sound_first_value = (pan); \
    sound_second_value = (sound); \
    RunSoundCommand()

extern s16 currentDrawTask;
extern MovingEffectTask drawTasks[];

extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
extern void SetTile1(TILE_1 *tile);

extern s32 StartDrawTask(void (*task)(void));

#endif
