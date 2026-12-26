/* What the enemy attack of the program hikari2 has of its own beside that of hikari: the screen glows in blue, and its explosions. */
#include "../m_heatbu/special_effects.h"

extern s32 blue_glow_explosion_frames;
extern s16 blue_glow_level;
extern s16 blue_glow_step;
extern SpriteFrameRequest blue_glow_explosion_request;
extern void *blue_glow_packet_pointer;

/*
 * @routine m_hikari2 801B008C DrawBlueGlow
 * WHAT IT DOES: Lays the blue glow over the screen.
 * HOW: The glow changes by the same step each frame. The task ends when it is back at 0.
 * Entry: nothing. Exit: nothing.
 */
void DrawBlueGlow(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    battle_packet_pointer = AddScreenColour(0, 0, blue_glow_level);
    if (!battle_paused) {
        blue_glow_level += blue_glow_step;
        if (blue_glow_level == 0) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hikari2 801B0120 StartBlueGlow
 * WHAT IT DOES: Lets the glow come up and the stage go dark.
 * HOW: Starts the task that draws the glow, from 0. The stage takes 15 frames.
 * Entry: frames: how long the glow takes to its full strength. Exit: nothing.
 */
void StartBlueGlow(s16 frames)
{
    blue_glow_level = 0;
    blue_glow_step = 255 / frames;
    StartEffectTask(DrawBlueGlow);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(STAGE_DARK, 15);
}

/*
 * @routine m_hikari2 801B01B4 EndBlueGlow
 * WHAT IT DOES: Lets the glow go away and the stage get light again.
 * HOW: Turns the step round; the task that draws the glow ends itself at 0.
 * Entry: frames: how long the glow takes. Exit: nothing.
 */
void EndBlueGlow(s16 frames)
{
    blue_glow_level = 255;
    blue_glow_step = -(255 / frames);
    FadeStageBrightness(0, 15);
}

/*
 * @routine m_hikari2 801B02E0 DrawBlueGlowExplosion
 * WHAT IT DOES: Draws one explosion.
 * HOW: Shows one picture of its sprite each frame and ends the task after the last.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawBlueGlowExplosion(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, 0x1800, 0);
    blue_glow_explosion_request.frame = task->frame;
    blue_glow_packet_pointer = DrawEffectSpriteFrame(&blue_glow_explosion_request, battle_frame->depths, 12, blue_glow_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= blue_glow_explosion_frames) {
            task->state = -1;
        }
    }
}
