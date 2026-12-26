/* The lance of Odin as a whole: its start, its timetable and the distance of the view. */
#include "lance.h"

#define TARGETS 10
#define WINDS 4

/* One of the summon's sound messages has only two sounds and is told no third one. */
#define PlayTwoSounds(kind, pan, sound0, sound1) \
    ((void (*)(s32, s32, s32, s32))PlayEffectSound)(kind, pan, sound0, sound1)

extern s16 odin_lance_camera_script_1[];
extern s16 odin_lance_camera_script_2[];
extern SVECTOR odin_lance_wind_places[WINDS];
extern s16 odin_lance_wind_sizes[WINDS];
extern s32 odin_lance_ray_angle;

/*
 * @routine m_odin1 801B5088 RunOdinLanceZoom
 * WHAT IT DOES: A task that takes the distance of the screen from one value to another.
 * HOW: In equal steps.
 * Entry: nothing; the running task has the first value, the last one and the number of frames in place, and the frame. Exit: battleViewDistance.
 */
void RunOdinLanceZoom(void)
{
    MovingEffectTask *task;
    s32 part;

    task = &effect_tasks[current_effect_task];
    part = (task->frame << 12) / task->place.vz;
    battleViewDistance = task->place.vx + ((task->place.vy - task->place.vx) * part >> 12);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= task->place.vz) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_odin1 801B5148 StartOdinLanceZoom
 * WHAT IT DOES: Starts the task that takes the distance of the screen from one value to another.
 * HOW: The task keeps the three numbers in its place.
 * Entry: the first value, the last one, the number of frames. Exit: nothing.
 */
void StartOdinLanceZoom(s32 from, s32 to, s32 frames)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunOdinLanceZoom)];
    task->place.vx = from;
    task->place.vy = to;
    task->place.vz = frames;
}

/*
 * @routine m_odin1 801B5D14 RunOdinLanceScene
 * WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
 * HOW: The frames are counted in sections, each taking its length from the count. Rain and lightning come and the stage goes dark; Odin rides in
 *      with his lance and the dust rises; he throws it. The sky opens with rays of light, the stage goes white and the lance comes down: winds, a
 *      ring, a flash and smoke, and the target is hit. In every frame it also works out the view of the summon's own space.
 * Entry: nothing; the running task counts the frames and has the target's place. Exit: the matrix odin_lance_view_matrix, the tasks it starts.
 */
void RunOdinLanceScene(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    EffectMessage *message;
    s32 frame;
    s32 angle;
    s32 speed;
    s32 i;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &odin_lance_summon_matrix, &odin_lance_view_matrix);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 5) {
        } else {
            frame -= 5;
            if (frame < 65) {
                if (!frame) {
                    StartEffectTask(DrawOdinLanceCentreModel);
                    StartEffectTask(RunOdinLanceRain);
                    made = &effect_tasks[StartEffectTask(FlashOdinLanceLightning)];
                    made->state = 0;
                }
                if (frame == 15) {
                    StartEffectTask(RunOdinLanceWhirl);
                    FadeStageBrightness(0xFF0, 110);
                    stage_colour_red = 16;
                    stage_colour_green = 16;
                    stage_colour_blue = 0;
                }
                if (!frame) {
                    PlayEffectSound(34, 64, 595, 596, 597);
                }
            } else {
                frame -= 65;
                if (frame < 15) {
                } else {
                    frame -= 15;
                    if (frame < 15) {
                        if (frame == 14) {
                            StartEffectTask(MoveOdinLanceRider);
                        }
                    } else {
                        frame -= 15;
                        if (frame < 15) {
                            if (!frame) {
                                StartEffectTask(MoveOdinLance);
                                StartEffectTask(StartOdinLanceVapour);
                            }
                        } else {
                            frame -= 15;
                            if (frame < 15) {
                            } else {
                                frame -= 15;
                                if (frame < 60) {
                                    if (!frame) {
                                        StartEffectTask(StartOdinLanceDust);
                                    }
                                    if (!frame) {
                                        PlayTwoSounds(33, 64, 598, 599);
                                    }
                                } else {
                                    frame -= 60;
                                    if (frame < 15) {
                                        if (!frame) {
                                            PlayEffectSound(34, 64, 600, 601, 602);
                                        }
                                    } else {
                                        frame -= 15;
                                        if (frame < 25) {
                                        } else {
                                            frame -= 25;
                                            if (frame < 20) {
                                            } else {
                                                frame -= 20;
                                                if (frame < 12) {
                                                    if (frame == 11) {
                                                        StartOdinLanceZoom(0x80, 0x80, 18);
                                                    }
                                                } else {
                                                    frame -= 12;
                                                    if (frame < 18) {
                                                        if (!frame) {
                                                            message = NewEffectMessage(7);
                                                            message->angle = 2;
                                                            message->data = odin_lance_textures;
                                                        }
                                                        if (frame == 17) {
                                                            EffectTexturesLoad(odin_lance_textures, 0, 0, 0);
                                                            battleViewDistance = 0x200;
                                                        }
                                                    } else {
                                                        frame -= 18;
                                                        if (frame < 20) {
                                                            if (!frame) {
                                                                StartEffectTask(DrawOdinLanceSky);
                                                                odin_lance_sky_opening = 0;
                                                            }
                                                        } else {
                                                            frame -= 20;
                                                            if (frame < 15) {
                                                                odin_lance_sky_opening = (frame << 12) / 15;
                                                                odin_lance_sky_opening = rsin(rsin(rsin(rsin(odin_lance_sky_opening / 4) / 4) / 4) / 4);
                                                                odin_lance_ray_tilt = (odin_lance_sky_opening * -0x100 >> 12) + 0x400;
                                                                made = &effect_tasks[StartEffectTask(DrawOdinLanceSkyRay)];
                                                                made->state = frame;
                                                                made->place.vx = 0;
                                                                made->place.vy = -22000;
                                                                made->place.vz = 0;
                                                                made->step.vx = 0;
                                                                made->step.vy = odin_lance_ray_angle += (rand() & 0x7FF) + 0x400;
                                                                made->step.vz = 0x380;
                                                                made->valueC = 0x1000;
                                                                made->stepC = rand() % 200 + 100;
                                                                if (!frame) {
                                                                    PlayEffectSound(34, 64, 603, 604, 605);
                                                                }
                                                            } else {
                                                                frame -= 15;
                                                                if (frame < 25) {
                                                                    if (!frame) {
                                                                        StartEffectTask(LightOdinLanceStage);
                                                                    }
                                                                    made = &effect_tasks[StartEffectTask(DrawOdinLanceFallRay)];
                                                                    made->state = frame;
                                                                    made->place.vx = 0;
                                                                    made->place.vy = -9000;
                                                                    made->place.vz = 3400;
                                                                    made->step.vx = 0;
                                                                    made->step.vy = odin_lance_ray_angle += (rand() & 0x7FF) + 0x400;
                                                                    made->step.vz = (rand() & 0x7F) + 0x280;
                                                                    made->valueC = 0x4000;
                                                                    made->stepC = rand() % 200 + 100;
                                                                    if (frame == 24) {
                                                                        StartOdinLanceZoom(0x100, 0x100, 15);
                                                                    }
                                                                } else {
                                                                    frame -= 25;
                                                                    if (frame < 15) {
                                                                        if (frame == 14) {
                                                                            battleViewDistance = 0x200;
                                                                        }
                                                                    } else {
                                                                        frame -= 15;
                                                                        if (frame < 10) {
                                                                            if (!frame) {
                                                                                for (i = 0; i < WINDS; i++) {
                                                                                    made = &effect_tasks[StartEffectTask(DrawOdinLanceWind)];
                                                                                    made->place = odin_lance_wind_places[i];
                                                                                    made->step.vx = 0;
                                                                                    made->step.vy = rand() & 0xFFF;
                                                                                    made->step.vz = 0;
                                                                                    made->valueC = odin_lance_wind_sizes[i];
                                                                                }
                                                                            }
                                                                        } else {
                                                                            frame -= 10;
                                                                            if (frame < 30) {
                                                                                if (!frame) {
                                                                                    StartEffectTask(DrawOdinLanceRing);
                                                                                    made = &effect_tasks[StartEffectTask(DrawOdinLanceFlash)];
                                                                                    made->place = task->place;
                                                                                    for (i = 0; i < 20; i++) {
                                                                                        made = &effect_tasks[StartEffectTask(DrawOdinLanceImpactSmoke)];
                                                                                        made->place.vx = 0;
                                                                                        made->place.vy = 0;
                                                                                        made->place.vz = 3400;
                                                                                        angle = (i << 12) / 20 + rand() % 204;
                                                                                        speed = rand() % 200 + 200;
                                                                                        made->step.vx = rsin(angle) * speed >> 12;
                                                                                        made->step.vy = 0;
                                                                                        made->step.vz = rcos(angle) * speed >> 12;
                                                                                        made->valueC = 0x4000;
                                                                                    }
                                                                                    StartOdinLanceShake(200, 0, 0, 10);
                                                                                    ShowTargetHit(odin_lance_target);
                                                                                }
                                                                                if (!frame) {
                                                                                    PlayEffectSound(34, 64, 606, 607, 608);
                                                                                }
                                                                            } else {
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
                        }
                    }
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_odin1 801B65A0 StartOdinLanceScene
 * WHAT IT DOES: Starts the summon Odin with his lance on one target.
 * HOW: The first target of the set is taken. The summon's space is laid 3400 before it, on the side of the actor who calls him. The ways between
 *      the two shapes of the sky are worked out, the timetable starts, and one of two camera scripts is taken by chance.
 * Entry: the targets as a set of bits, the actor who summons. Exit: the rain of the stage is not drawn any more.
 */
void StartOdinLanceScene(s32 targets, s32 actor)
{
    MovingEffectTask *task;
    SVECTOR place;
    s32 i;

    EffectTexturesLoad(odin_lance_textures, 0, 0, 0);
    for (i = 0; i < TARGETS; i++) {
        if (targets >> i & 1) {
            odin_lance_target = i;
            break;
        }
    }
    GetActorBonePosition(odin_lance_target, battleModels[odin_lance_target].centerPart, &place);
    if (place.vz > battleModels[actor].z) {
        odin_lance_summon_matrix.t[2] = place.vz - 3400;
    } else {
        odin_lance_summon_turn.vy = 0x800;
        odin_lance_summon_matrix.t[2] = place.vz + 3400;
    }
    odin_lance_summon_matrix.t[0] = place.vx;
    RotMatrixYXZ(&odin_lance_summon_turn, &odin_lance_summon_matrix);
    PrepareOdinLanceSkyShifts(odin_lance_left_sky_mesh, odin_lance_left_sky_shape, odin_lance_left_sky_ways);
    PrepareOdinLanceSkyShifts(odin_lance_right_sky_mesh, odin_lance_right_sky_shape, odin_lance_right_sky_ways);
    task = &effect_tasks[StartEffectTask(RunOdinLanceScene)];
    task->place = place;
    if (rand() & 0x100) {
        StartOdinLanceCamera(odin_lance_camera_script_1, &odin_lance_summon_matrix, actor);
    } else {
        StartOdinLanceCamera(odin_lance_camera_script_2, &odin_lance_summon_matrix, actor);
    }
    stage_hide_flags |= HIDE_RAIN;
}
