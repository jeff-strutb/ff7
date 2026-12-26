/* The summon Typhon: the changing colour of the stage while he is at work. */

/* effect_more.h has the three bytes of the stage's colour one by one. */
#define stage_colour_red redAsInEffectHeader
#include "typhon.h"
#undef stage_colour_red

#define COLOURS 6
#define COLOUR_FRAMES 16                /* how long one colour takes to become the next */

extern CVECTOR stage_colour_red;
extern CVECTOR typhon_stage_colours[COLOURS];

/*
 * @routine m_tupon 801B22B4 CycleTyphonStageColour
 * WHAT IT DOES: Takes the stage through six colours, one after the other and round again.
 * HOW: Mixes the colour at hand with the next in sixteen steps. It ends after 405 frames.
 * Entry: nothing; the running task counts the frames. Exit: the stage's colour.
 */
void CycleTyphonStageColour(void)
{
    MovingEffectTask *task;
    s32 part;
    s32 from;
    s32 to;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        part = (task->frame % COLOUR_FRAMES << 12) / COLOUR_FRAMES;
        from = task->frame / COLOUR_FRAMES % COLOURS;
        to = (from + 1) % COLOURS;
        stage_colour_red.r = typhon_stage_colours[from].r + PART_OF(typhon_stage_colours[to].r - typhon_stage_colours[from].r, part);
        stage_colour_red.g = typhon_stage_colours[from].g + PART_OF(typhon_stage_colours[to].g - typhon_stage_colours[from].g, part);
        stage_colour_red.b = typhon_stage_colours[from].b + PART_OF(typhon_stage_colours[to].b - typhon_stage_colours[from].b, part);
        task->frame++;
        if (task->frame >= 405) {
            task->state = -1;
        }
    }
}
