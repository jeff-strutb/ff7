/* Pandora's Box from its start to its end. */
#include "pandora.h"

/* ActorLook.displayFlags */
#define ACTOR_HIDDEN 2

/* The steps of the show, in valueE of its task. */
#define SHOW_LIGHT 0
#define SHOW_STARS 1
#define SHOW_METEORS 2
#define SHOW_QUESTION_MARK 3
#define SHOW_STAGE_AGAIN 4
#define SHOW_OVER 5

extern s32 pandoras_box_targets;

/*
 * @routine m_nanntoka 801B14B8 RunPandorasBox
 * WHAT IT DOES: Runs Pandora's Box frame by frame.
 * HOW: The light of the box comes first. In frame 23 the stage and all actors vanish and in 24 two layers of stars start; meteors come in 34, 35
 *      and 37, the question mark in 90. Frame 225 shows the stage and the actors again, 250 tells the battle of the hit on each target, and the
 *      task ends at 255.
 * Entry: nothing. Exit: the flags of the stage and of the actors.
 */
void RunPandorasBox(void)
{
    ShownEffectTask *task;
    ShownEffectTask *layer;
    ShownEffectTask *piece;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        switch (task->valueE) {
        case SHOW_LIGHT:
            layer = START_TASK(DrawPandorasBoxLight);
            layer->valueC = 0;
            layer->stepC = 163;
            task->valueE++;
            break;
        case SHOW_STARS:
            if (task->frame == 23) {
                stage_hide_flags |= 7;
                for (i = 0; i < ACTORS; i++) {
                    battleModels[i].displayFlags |= ACTOR_HIDDEN;
                }
            }
            if (task->frame == 24) {
                layer = START_TASK(DrawPandorasBoxStars);
                layer->place.vx = 0;
                layer->place.vy = -1140;
                layer->place.vz = 19400;
                layer->stepX = 256;
                layer->stepY = 4;
                layer->stepZ = 0;
                layer->valueB = 6;
                layer->valueC = 3686;
                layer = START_TASK(DrawPandorasBoxStars);
                layer->place.vx = 0;
                layer->place.vy = -1120;
                layer->place.vz = 19100;
                layer->stepX = 0;
                layer->stepY = 3;
                layer->stepZ = 0;
                layer->valueB = 4;
                layer->valueC = 3481;
                task->valueE++;
            }
            break;
        case SHOW_METEORS:
            if (task->frame == 34) {
                piece = START_TASK(DrawPandorasBoxMeteor);
                piece->place.vx = -1300;
                piece->place.vy = 100;
                piece->place.vz = 2000;
                piece->stepX = 63;
                piece->stepY = -11;
                piece->stepZ = -34;
                piece->valueC = 0;
                piece->stepC = 32;
                piece->valueD = 0;
                piece->stepD = 24;
                piece->valueE = 512;
                piece->valueF = 0;
            }
            if (task->frame == 35) {
                piece = START_TASK(DrawPandorasBoxMeteor);
                piece->place.vx = -1300;
                piece->place.vy = -100;
                piece->place.vz = 2200;
                piece->stepX = 52;
                piece->stepY = 3;
                piece->stepZ = -64;
                piece->valueC = 0;
                piece->stepC = 20;
                piece->valueD = 0;
                piece->stepD = 38;
                piece->valueE = 500;
                piece->valueF = 1;
            }
            if (task->frame == 37) {
                piece = START_TASK(DrawPandorasBoxMeteor);
                piece->place.vx = 1300;
                piece->place.vy = 80;
                piece->place.vz = 1800;
                piece->stepX = -39;
                piece->stepY = -4;
                piece->stepZ = -22;
                piece->valueC = 0;
                piece->stepC = 28;
                piece->valueD = 0;
                piece->stepD = 36;
                piece->valueE = 409;
                piece->valueF = 2;
                task->valueE++;
            }
            break;
        case SHOW_QUESTION_MARK:
            if (task->frame == 90) {
                piece = START_TASK(DrawPandorasBoxQuestionMark);
                piece->place.vx = -200;
                piece->place.vy = -40;
                piece->place.vz = 512;
                piece->valueC = -0x400;
                piece->stepC = 17;
                piece->valueE = 2912;
                task->valueE++;
            }
            break;
        case SHOW_STAGE_AGAIN:
            if (task->frame == 225) {
                stage_hide_flags &= 0xF8;
                for (i = 0; i < ACTORS; i++) {
                    battleModels[i].displayFlags &= ~ACTOR_HIDDEN;
                }
                task->valueE++;
            }
            break;
        case SHOW_OVER:
            break;
        }
        if (task->frame == 250) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & pandoras_box_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 255) {
            task->state = -1;
        }
        task->frame++;
    }
}
