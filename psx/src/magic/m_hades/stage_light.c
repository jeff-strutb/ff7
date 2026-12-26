/* The stage goes dark for the summon Hades and light again after it. */
#include "hades.h"

#define FADE_FRAMES 7
#define FADE_STEP 0x180
#define FADE_ALL 0xC00

/* How the battle darkens the stage. */
typedef struct {
    CVECTOR colour;             /* 0: the far colour */
    s16 level;                  /* 4: how far the stage goes to it, 0x1000 is all */
} StageFade;

extern CVECTOR stage_colour;
extern StageFade stage_colour_red;
extern s16 model_faces_drawn;

/*
 * @routine m_hades 801B4600 DarkenHadesStage
 * WHAT IT DOES: A task that darkens the stage.
 * HOW: Gives the stage the far colour in the first frame and brings it three thirty-seconds nearer to it each time. A
 *      second value of the battle gets the same number.
 * Entry: nothing; the running task. Exit: the task ends once the stage is three quarters there or more.
 */
void DarkenHadesStage(void)
{
    ShownEffectTask *task;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (!task->frame) {
            stage_colour_red.colour = stage_colour;
        }
        model_faces_drawn = stage_colour_red.level = task->frame * FADE_STEP;
        if (task->frame >= FADE_FRAMES) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B46B0 LightenHadesStage
 * WHAT IT DOES: A task that lights the stage again and gives Hades his place meanwhile.
 * HOW: The view of the summon's space and of Hades himself follow the camera also while the game is paused. The stage goes
 *      back the way it came; at the end its far colour is black.
 * Entry: nothing; the running task. Exit: the task ends after eight frames.
 */
void LightenHadesStage(void)
{
    ShownEffectTask *task;

    CompMatrix(&battle_camera_matrix, &summon_space, &summon_view);
    CompMatrix(&summon_view, &hades_matrix, &hades_view);
    if (!battle_paused) {
        task = RUNNING_TASK;
        stage_colour_red.level = FADE_ALL - task->frame * FADE_STEP;
        if (task->frame >= FADE_FRAMES) {
            stage_colour_red.colour.r = stage_colour_red.colour.g = stage_colour_red.colour.b = 0;
            task->state = -1;
        }
        task->frame++;
    }
}
