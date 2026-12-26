/* The course of Sephiroth's end, and its start. */
#include "dead_sephiroth.h"

/*
 * @routine m_deadsef 801B361C LeadDeadSephirothScene
 * WHAT IT DOES: Runs the scene by its timetable.
 * HOW: At first the stage goes darker and the flashes start. In 200 frames the body goes halfway to white and back three times; from frame 60 on rays
 *      and glints come out of it. In frame 199 the body is taken apart, and in frame 200 its faces begin to fly away. In frame 650 the screen starts
 *      to go white, and in frame 710 the party and Sephiroth are hidden and the scene is over.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void LeadDeadSephirothScene(void)
{
    MovingEffectTask *task;
    s32 n;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        n = task->frame;
        if (n < 200) {
            if (n == 0) {
                stage_colour_red = 0;
                stage_colour_green = 0;
                stage_colour_blue = 0;
                FadeStageBrightness(0x400, 10);
                first_enemy_look_flags[0] |= 2;
                StartEffectTask(FlashDeadSephirothTask);
                battleModels[SEPHIROTH].red = 255;
                battleModels[SEPHIROTH].green = 255;
                battleModels[SEPHIROTH].blue = 255;
                battleModels[SEPHIROTH].transparency = 0;
            }
            if (n == 60) {
                StartEffectTask(StartDeadSephirothRaysTask);
            }
            if (n == 60) {
                StartEffectTask(StartDeadSephirothGlintsTask);
            }
            if (n == 199) {
                CutDeadSephiroth();
                battleModels[SEPHIROTH].displayFlags |= ACTOR_HALTED;
                first_enemy_look_flags[0] &= ~2;
            }
            battleModels[SEPHIROTH].transparency = (rsin((n << 12) * 3 / 200 + 0xC00) + 0x1000) / 2 * 0x800 >> 12;
        } else {
            n -= 200;
            if (n < 510) {
                if (n == 0) {
                    StartEffectTask(DissolveDeadSephirothTask);
                }
                if (n == 450) {
                    StartDrawTask(WhitenDeadSephirothScreenTask);
                }
            } else {
                battleModels[SEPHIROTH].displayFlags &= ~ACTOR_HALTED;
                battleModels[SEPHIROTH].displayFlags |= ACTOR_HIDDEN;
                for (i = 0; i < PARTY_ACTORS; i++) {
                    battleModels[i].displayFlags &= ~ACTOR_HALTED;
                    battleModels[i].displayFlags |= ACTOR_HIDDEN;
                }
                cinematicEffectActive = 0;
                task->state = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_deadsef 801B384C StageDeadSephirothScene
 * WHAT IT DOES: Starts the scene of Sephiroth's end.
 * HOW: Takes the middle of his body as the middle of all that follows, starts the timetable and the camera script, and halts the party.
 * Entry: nothing. Exit: nothing.
 */
void StageDeadSephirothScene(void)
{
    s32 i;

    GetActorBonePosition(SEPHIROTH, battleModels[SEPHIROTH].centerPart, &dead_sephiroth_middle);
    dead_sephiroth_scene_matrix.t[0] = dead_sephiroth_light_place.vx = dead_sephiroth_middle.vx;
    dead_sephiroth_scene_matrix.t[1] = dead_sephiroth_light_place.vy = dead_sephiroth_middle.vy;
    dead_sephiroth_scene_matrix.t[2] = dead_sephiroth_light_place.vz = dead_sephiroth_middle.vz;
    StartEffectTask(LeadDeadSephirothScene);
    for (i = 0; i < PARTY_ACTORS; i++) {
        battleModels[i].displayFlags |= ACTOR_HALTED;
    }
    StartDeadSephirothCameraScript(dead_sephiroth_camera_script, &dead_sephiroth_scene_matrix, 0);
    cinematicEffectActive = 1;
    PlayEffectSound(33, 64, 730, 731);
}
