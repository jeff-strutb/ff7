/* The course of the summon Fat Chocobo, and its start. */
#include "fat_chocobo.h"

/*
 * @routine m_debucho 801B1A98 RunFatChocoboScene
 * WHAT IT DOES: Runs the summon by its timetable.
 * HOW: Frame 1 starts the shadow and the sounds. In frame 30 the battle is told to show the chocobo 10000 above the ground. It falls from
 *      frame 31 on, and in frame 46 the ring, the smoke and the shaking start. From frame 76 on it fades out in 15 frames. Then the targets show
 *      their damage and the stage comes back.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void RunFatChocoboScene(void)
{
    MovingEffectTask *task;
    EffectMessage *message;
    s32 n;
    s32 i;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &fat_chocobo_space, &fat_chocobo_view);
    if (!battle_paused) {
        n = task->frame;
        if (n >= 1) {
            n -= 1;
            if (n < 15) {
                if (n == 0) {
                    StartEffectTask(RunFatChocoboShadow);
                    PlayEffectSound(34, 64, 507, 508, 509);
                }
            } else {
                n -= 15;
                if (n < 15) {
                    if (n == 14) {
                        message = NewEffectMessage(1);
                        message->x = 0;
                        message->y = -10000;
                        message->z = fat_chocobo_space.t[2];
                        message->angle = fat_chocobo_turn.vy;
                    }
                } else {
                    n -= 15;
                    if (n < 12) {
                        if (n == 0) {
                            StartEffectTask(DropFatChocobo);
                            StartEffectTask(DrawFatChocoboSky);
                        }
                    } else {
                        n -= 12;
                        if (n < 48) {
                            if (n >= 3) {
                                n -= 3;
                                if (n < 30) {
                                    if (n == 0) {
                                        StartEffectTask(RunFatChocoboRing);
                                        StartEffectTask(StartFatChocoboSmoke);
                                        StartEffectTask(ShakeFatChocoboCamera);
                                    }
                                } else {
                                    n -= 30;
                                    if (n < 15) {
                                        if (n == 0) {
                                            battleModels[SUMMON_ACTOR].red = battleModels[SUMMON_ACTOR].green = battleModels[SUMMON_ACTOR].blue = 0;
                                            for (i = 0; i < battleModels[SUMMON_ACTOR].partCount; i++) {
                                                battleModels[SUMMON_ACTOR].partFlags[i] |= PART_HALF_CLEAR;
                                            }
                                        }
                                        battleModels[SUMMON_ACTOR].transparency = (n << 12) / 15;
                                        if (n == 14) {
                                            NewEffectMessage(2);
                                        }
                                    }
                                }
                            }
                        } else {
                            for (i = 0; i < ACTORS; i++) {
                                if (fat_chocobo_targets >> i & 1) {
                                    ShowTargetHit(i);
                                }
                            }
                            stage_hide_flags = 0;
                            task->state = -1;
                        }
                    }
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_debucho 801B1D64 StartFatChocoboScene
 * WHAT IT DOES: Starts the summon.
 * HOW: Loads the textures, puts the scene at the depth of the targets' middle, turned round when they stand on the near side of the actor
 *      that summons, and starts the timetable and one of two camera scripts by chance. A part of the stage is hidden.
 * Entry: the targets as bits, the actor that summons. Exit: nothing.
 */
void StartFatChocoboScene(s32 targets, s32 actor)
{
    SVECTOR middle;

    EffectTexturesLoad(fat_chocobo_textures, 0, 0, 0);
    fat_chocobo_targets = targets;
    GetTargetsCentre(targets, &middle);
    if (middle.vz < battleModels[actor].place.vz) {
        fat_chocobo_turn.vy = 0x800;
    }
    fat_chocobo_space.t[2] = middle.vz;
    RotMatrix(&fat_chocobo_turn, &fat_chocobo_space);
    StartEffectTask(RunFatChocoboScene);
    if (rand() & 0x100) {
        StartFatChocoboCamera(fat_chocobo_camera_script_a, &fat_chocobo_space, actor);
    } else {
        StartFatChocoboCamera(fat_chocobo_camera_script_b, &fat_chocobo_space, actor);
    }
    stage_hide_flags |= 8;
}
