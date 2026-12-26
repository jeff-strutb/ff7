/* What the enemy attack of the program hikari3 has of its own beside those of hikari and hikari2: the screen glows in red. */
#include "../m_heatbu/special_effects.h"

extern s16 red_glow_level;
extern s16 red_glow_step;

/*
 * @routine m_hikari3 801B008C DrawRedGlow
 * WHAT IT DOES: Lays the red glow over the screen.
 * HOW: The glow changes by the same step each frame. The task ends when it is back at 0.
 * Entry: nothing. Exit: nothing.
 */
void DrawRedGlow(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    battle_packet_pointer = AddScreenColour(red_glow_level, 0, 0);
    if (!battle_paused) {
        red_glow_level += red_glow_step;
        if (red_glow_level == 0) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hikari3 801B0120 StartRedGlow
 * WHAT IT DOES: Lets the glow come up.
 * HOW: Starts the task that draws the glow, from 0.
 * Entry: frames: how long the glow takes to its full strength. Exit: nothing.
 */
void StartRedGlow(s16 frames)
{
    red_glow_level = 0;
    red_glow_step = 255 / frames;
    StartEffectTask(DrawRedGlow);
}

/*
 * @routine m_hikari3 801B0190 EndRedGlow
 * WHAT IT DOES: Lets the glow go away.
 * HOW: Turns the step round; the task that draws the glow ends itself at 0.
 * Entry: frames: how long the glow takes. Exit: nothing.
 */
void EndRedGlow(s16 frames)
{
    red_glow_level = 255;
    red_glow_step = -(255 / frames);
}
