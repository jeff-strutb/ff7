/* The timetable of the summon Leviathan, and how it is set up. */
#include "leviathan.h"

/* The messages to the battle about the summon. */
#define SHOW_SUMMON 1
#define END_SUMMON 2

/* A way of a given length in a new direction. */
#define TURN_DROP_WAY(matrix) \
    leviathan_drop_turn.vx += 0x456; \
    leviathan_drop_turn.vy += 0x567; \
    leviathan_drop_turn.vz += 0x678; \
    RotMatrixYXZ(&leviathan_drop_turn, matrix)

/*
 * @routine m_riva 801B29B0 LeadLeviathanSummon
 * WHAT IT DOES: Runs the summon: starts each part at its frame.
 * HOW: A timetable of sections, each counted from its own start: for 60 frames drops gather, two a frame from ever farther away, and the ball of
 *      water grows; it bursts into 300 drops, Leviathan is shown and with him the model that pulses; a pause; the sounds; a pause; the two rising
 *      waves; Leviathan goes; the tidal wave; the hits, with splashes at every target for 20 frames.
 * Entry: nothing; the running task counts the frames. Exit: the parts run as tasks.
 */
void LeadLeviathanSummon(void)
{
    MATRIX matrix;
    SVECTOR way;
    MovingEffectTask *task;
    MovingEffectTask *part;
    EffectMessage *message;
    s32 frame;
    s32 aside;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &leviathan_matrix, &leviathan_view_matrix);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 60) {
            if (!frame) {
                PlayEffectSound(42, 64, 19);
            }
            if (task->frame == 15) {
                part = &effect_tasks[StartEffectTask(DrawLeviathanWaterBallTask)];
                part->place = task->place;
            }
            if (task->frame < 45) {
                for (i = 0; i < 2; i++) {
                    part = &effect_tasks[StartEffectTask(DrawLeviathanGatheringDropTask)];
                    TURN_DROP_WAY(&matrix);
                    leviathan_drop_offset.vx = ((frame * 0x1800 / 45 + 0x600) * 1000 >> 12) + 3000;
                    ApplyMatrixSV(&matrix, &leviathan_drop_offset, &way);
                    part->place.vx = task->place.vx + way.vx;
                    part->place.vy = task->place.vy + way.vy;
                    part->place.vz = task->place.vz + way.vz;
                    part->step.vx = -way.vx / 15;
                    part->step.vy = -way.vy / 15;
                    part->step.vz = -way.vz / 15;
                }
            }
        } else {
            frame -= 60;
            if (frame < 15) {
                if (!frame) {
                    for (i = 0; i < BURST_DROPS; i++) {
                        leviathan_burst_drops[i].state = 0;
                        TURN_DROP_WAY(&matrix);
                        leviathan_drop_offset.vx = 1500;
                        ApplyMatrixSV(&matrix, &leviathan_drop_offset, &way);
                        leviathan_burst_drops[i].place.vx = task->place.vx + way.vx;
                        leviathan_burst_drops[i].place.vy = task->place.vy + way.vy;
                        leviathan_burst_drops[i].place.vz = task->place.vz + way.vz;
                        leviathan_burst_drops[i].step.vx = way.vx >> 2;
                        leviathan_burst_drops[i].step.vy = way.vy >> 2;
                        leviathan_burst_drops[i].step.vz = way.vz >> 2;
                    }
                    StartEffectTask(DrawLeviathanBurstDropsTask);
                    leviathan_pulsing_model_task = &effect_tasks[StartEffectTask(DrawLeviathanPulsingModelTask)];
                    message = NewEffectMessage(SHOW_SUMMON);
                    message->x = 0;
                    message->y = 0;
                    message->z = leviathan_matrix.t[2];
                    message->angle = leviathan_turn.vy + 0x800;
                }
            } else {
                frame -= 15;
                if (frame < 20) {
                } else {
                    frame -= 20;
                    if (frame < 10) {
                    } else {
                        frame -= 10;
                        if (frame < 30) {
                            if (!frame) {
                                PlayEffectSound(40, 64, 14);
                                PlayEffectSound(41, 64, 17);
                            }
                        } else {
                            frame -= 30;
                            if (frame < 15) {
                            } else {
                                frame -= 15;
                                if (frame < 30) {
                                    if (!frame) {
                                        leviathan_rising_waves_task = part = &effect_tasks[StartEffectTask(DrawLeviathanRisingWavesTask)];
                                        part->place.vx = 0;
                                        part->place.vy = 0;
                                        part->place.vz = -5000;
                                        part->step.vx = 0;
                                        part->step.vz = 80;
                                        part->target = task->target;
                                        part->otherActor = task->otherActor;
                                    }
                                } else {
                                    frame -= 30;
                                    if (frame < 15) {
                                        if (frame == 13) {
                                            NewEffectMessage(END_SUMMON);
                                        }
                                    } else {
                                        frame -= 15;
                                        if (frame < 27) {
                                            if (!frame) {
                                                part = &effect_tasks[StartEffectTask(DrawLeviathanTidalWaveTask)];
                                                part->place.vx = 0;
                                                part->place.vy = -200;
                                                part->place.vz = -15000;
                                                part->step.vx = 0;
                                                part->step.vy = 0;
                                                part->step.vz = 500;
                                            }
                                        } else {
                                            frame -= 27;
                                            if (frame < 35) {
                                                if (!frame) {
                                                    for (i = 0; i < ACTORS; i++) {
                                                        if (leviathan_targets & 1 << i) {
                                                            ShowTargetHit(i);
                                                        }
                                                    }
                                                }
                                                if (frame < 20) {
                                                    for (i = 0; i < ACTORS; i++) {
                                                        if (leviathan_targets & 1 << i) {
                                                            part = &effect_tasks[StartEffectTask(DrawLeviathanSplashTask)];
                                                            GetActorBonePosition(i, battleModels[i].centerPart, &part->place);
                                                            aside = (rand() & 0x3FF) + 0x600;
                                                            angle = leviathan_caster_model->turn.vy + aside & 0xFFF;
                                                            part->place.vx += rsin(angle) * battleModels[i].bodyRadius >> 12;
                                                            part->place.vy = -800;
                                                            part->place.vz -= rcos(angle) * battleModels[i].bodyRadius >> 12;
                                                        }
                                                    }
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
        task->frame++;
    }
}

/*
 * @routine m_riva 801B309C StageLeviathanSummon
 * WHAT IT DOES: Sets the summon up: its textures, its place, its timetable and its camera.
 * HOW: The summon's space lies in the middle between the targets, 5000 before them, and is turned round when they are on the near side of the
 *      caster. One of two camera scripts is taken by chance.
 * Entry: the targets, one bit for each actor; the caster. Exit: the matrix of the summon's own space, and the running tasks.
 */
void StageLeviathanSummon(s16 targets, s32 caster)
{
    SVECTOR center;
    MovingEffectTask *task;

    EffectTexturesLoad(leviathan_textures, 0, 0, 0);
    leviathan_matrix.t[0] = 0;
    leviathan_matrix.t[1] = 0;
    leviathan_targets = targets;
    GetTargetsCentre(targets, &center);
    if (center.vz > battleModels[caster].place.vz) {
        leviathan_matrix.t[2] = center.vz - 5000;
    } else {
        leviathan_turn.vy = 0x800;
        leviathan_matrix.t[2] = center.vz + 5000;
    }
    RotMatrixYXZ(&leviathan_turn, &leviathan_matrix);
    leviathan_targets = targets;
    leviathan_caster_model = &battleModels[leviathan_caster = caster];
    leviathan_actor = SUMMON_ACTOR;
    leviathan_actor_model = &battleModels[leviathan_actor];
    task = &effect_tasks[StartEffectTask(LeadLeviathanSummon)];
    task->place.vx = 0;
    task->place.vy = -2000;
    task->place.vz = 0;
    task->target = singleTargetActor;
    task->otherActor = caster;
    if (rand() & 0x100) {
        StartLeviathanCameraScript(leviathan_camera_script, &leviathan_matrix, caster);
    } else {
        StartLeviathanCameraScript(leviathan_other_camera_script, &leviathan_matrix, caster);
    }
    stage_hide_flags |= 8;
}
