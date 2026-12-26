/* The summon Bahamut as a whole: its start and its timetable. */
#include "bahamut_program.h"

/* stage_hide_flags: parts of the stage that are not drawn. */
#define HIDE_STAGE 0x07
#define HIDE_RAIN 0x08

extern s16 bahamut_camera_script_a[];
extern s16 bahamut_camera_script_b[];

/*
 * @routine m_vahamut 801B31D8 RunBahamutScene
 * WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
 * HOW: The frames are counted in sections, each taking its length from the count. The stage goes dark and is hidden; the sky opens and
 *      flashes; the whirl brings the summon down; the stage comes back at half its light; light gathers before the summon's mouth, the
 *      beam goes out, and for fifteen frames bursts go off, with a ball of fire, a blast wave and a flash together in every other of the
 *      first ten. Then all targets are hit, and 30 frames later the stage is bright again. In every frame it also works out the view of the
 *      summon's own space.
 * Entry: nothing; the running task counts the frames. Exit: the matrix summon_view, the tasks it starts.
 */
void RunBahamutScene(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    MovingEffectTask *second;
    EffectMessage *message;
    s32 frame;
    s32 i;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &summon_space, &summon_view);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 10) {
            if (!frame) {
                stage_colour_red = stage_colour_green = stage_colour_blue = 0;
                FadeStageBrightness(0x1000, 5);
            }
            if (frame == 9) {
                stage_hide_flags |= HIDE_STAGE;
            }
        } else {
            frame -= 10;
            if (frame < 45) {
                if (!frame) {
                    StartEffectTask(StartBahamutFlashes);
                    StartEffectTask(DrawBahamutSky);
                }
                if (!frame) {
                    PlayEffectSound(34, 64, 636, 637, 638);
                }
            } else {
                frame -= 45;
                if (frame < 30) {
                } else {
                    frame -= 30;
                    if (frame < 10) {
                        if (!frame) {
                            StartEffectTask(DrawBahamutWind);
                        }
                    } else {
                        frame -= 10;
                        if (frame < 60) {
                            if (frame == 50) {
                                PlayEffectSound(34, 64, 639, 640, 641);
                            }
                        } else {
                            frame -= 60;
                            if (frame < 55) {
                                if (!frame) {
                                    message = NewEffectMessage(7);
                                    message->angle = 0;
                                    message->textures = bahamut_textures;
                                }
                                if (frame == 54) {
                                    WaitForEffectLoad();
                                    EffectTexturesLoad(bahamut_textures, 0, 0, 0);
                                }
                                if (!frame) {
                                    stage_hide_flags &= 0xFF - HIDE_STAGE;
                                    FadeStageBrightness(0x800, 55);
                                    stage_colour_red = 0;
                                    stage_colour_green = 0;
                                    stage_colour_blue = 0;
                                }
                            } else {
                                frame -= 55;
                                if (frame < 35) {
                                } else {
                                    frame -= 35;
                                    if (frame < 40) {
                                        if (frame == 10) {
                                            StartEffectTask(DrawBahamutCharge);
                                        }
                                        if (frame == 5) {
                                            StartEffectTask(StartBahamutStreaks);
                                        }
                                        if (frame == 10) {
                                            PlayEffectSound(34, 64, 642, 643, 644);
                                        }
                                    } else {
                                        frame -= 40;
                                        if (frame < 5) {
                                            if (!frame) {
                                                made = &effect_tasks[StartEffectTask(DrawBahamutBreath)];
                                                made->step.vx = made->step.vy = made->step.vz = 0;
                                            }
                                        } else {
                                            frame -= 5;
                                            if (frame < 15) {
                                            } else {
                                                frame -= 15;
                                                if (frame < 10) {
                                                } else {
                                                    frame -= 10;
                                                    if (frame < 15) {
                                                        if (!frame) {
                                                            StartEffectTask(StartBahamutBombs);
                                                            StartBahamutCameraShake(100, 0, 15, 30);
                                                        }
                                                        if (frame < 10 && !(frame & 1)) {
                                                            made = &effect_tasks[StartEffectTask(DrawBahamutBlast)];
                                                            made->place.vx = rand() % 6000 - 3000;
                                                            made->place.vy = rand() % 5000 - 5000;
                                                            made->place.vz = rand() % 6000 + 7000;
                                                            made->step.vx = rand() & 0xFFF;
                                                            made->step.vy = rand() & 0xFFF;
                                                            made->step.vz = rand() & 0xFFF;
                                                            made->valueC = made->stepC = rand() % 128 + 256;
                                                            second = &effect_tasks[StartEffectTask(DrawBahamutBlastRing)];
                                                            second->place = made->place;
                                                            second->step = made->step;
                                                            second->valueC = second->stepC = rand() % 512 + 0x400;
                                                            second = &effect_tasks[StartEffectTask(DrawBahamutLight)];
                                                            second->place = made->place;
                                                            second->valueC = 0x1000;
                                                        }
                                                        if (!frame) {
                                                            PlayEffectSound(34, 64, 645, 646, 647);
                                                        }
                                                    } else {
                                                        frame -= 15;
                                                        if (frame < 30) {
                                                            if (!frame) {
                                                                for (i = 0; i < TARGETS; i++) {
                                                                    if (summon_targets >> i & 1) {
                                                                        ShowTargetHit(i);
                                                                    }
                                                                }
                                                            }
                                                        } else {
                                                            FadeStageBrightness(0, 5);
                                                            stage_hide_flags = 0;
                                                            task->state = -1;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_vahamut 801B3AB8 StartBahamutScene
 * WHAT IT DOES: Starts the summon.
 * HOW: The summon stands 10000 away from the middle of the targets, on the side of the actor that called it, and is turned round for one of the
 *      two sides. The flight and the timetable start, one of two camera scripts is taken by chance, and the stage's rain is hidden.
 * Entry: the targets as bits, the actor that called it. Exit: the matrix of the summon's own space.
 */
void StartBahamutScene(s32 targets, s32 actor)
{
    SVECTOR center;

    EffectTexturesLoad(bahamut_textures, 0, 0, 0);
    GetTargetsCentre(summon_targets = targets, &center);
    if (center.vz < battleModels[actor].z) {
        summon_space.t[2] = center.vz + 10000;
        summon_turn.vy = 0x800;
    } else {
        summon_space.t[2] = center.vz - 10000;
    }
    RotMatrixYXZ(&summon_turn, &summon_space);
    StartEffectTask(MoveBahamut);
    StartEffectTask(RunBahamutScene);
    if (rand() & 0x100) {
        CameraScriptStart(bahamut_camera_script_a, &summon_space, actor);
    } else {
        CameraScriptStart(bahamut_camera_script_b, &summon_space, actor);
    }
    stage_hide_flags |= HIDE_RAIN;
}
