/* The timetable of the summon Ifrit, and how it is set up. */
#include "ifrit.h"

/*
 * @routine m_ifleet 801B35FC RunIfritSummon
 * WHAT IT DOES: Runs the summon: starts each part at its frame.
 * HOW: A timetable of ten sections, each counted from its own start: the stage goes dark and red, the opening flame, Ifrit in his column of fire,
 *      a pause, the rings of flames, a pause, his breath, the gathering fire, the rush, the pillars of fire, and last the blow on every target with
 *      the waving picture. Then the stage comes back.
 * Entry: nothing; the running task counts the frames. Exit: the parts run as tasks.
 */
void RunIfritSummon(void)
{
    ShownEffectTask *part;
    s32 i;
    EffectMessage *message;
    ShownEffectTask *task;
    s32 frame;

    task = RUNNING_TASK;
    CompMatrix(&battle_camera_matrix, &ifrit_summon_matrix, &ifrit_summon_view_matrix);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 4) {
            if (!frame) {
                FadeStageBrightness(0x400, 4);
                stage_colour_red = 128;
                stage_colour_green = 0;
                stage_colour_blue = 0;
            }
        } else {
            frame -= 4;
            if (frame < 10) {
                if (!frame) {
                    StartEffectTask(RunIfritOpeningFlame);
                    PlayEffectSound(34, 64, 428, 429, 430);
                }
            } else {
                frame -= 10;
                if (frame < 10) {
                    if (!frame) {
                        message = NewEffectMessage(1);
                        message->x = ifrit_summon_matrix.t[0];
                        message->y = ifrit_summon_matrix.t[1];
                        message->z = ifrit_summon_matrix.t[2];
                        message->angle = ifrit_summon_turn.vy ^ 0x800;
                        StartEffectTask(RunIfritFireColumn);
                        StartEffectTask(RunIfritTurningFlames);
                        StartEffectTask(MoveIfrit);
                    }
                } else {
                    frame -= 10;
                    if (frame < 20) {
                    } else {
                        frame -= 20;
                        if (frame < 50) {
                            if (!frame) {
                                PlayEffectSound(34, 64, 431, 432, 433);
                            }
                            if (frame < 5) {
                                part = START_TASK(RunIfritFlameRing);
                                part->place.vx = 0;
                                part->place.vy = rand() % 1000 - 3500;
                                part->place.vz = 0;
                                part->stepX = 0;
                                part->stepY = rand() & 0xFFF;
                                part->stepZ = 0;
                                part->valueC = rand() % 128 + 384;
                            }
                        } else {
                            frame -= 50;
                            if (frame < 21) {
                                if (!frame) {
                                    PlayEffectSound(34, 64, 434, 435, 436);
                                }
                            } else {
                                frame -= 21;
                                if (frame < 29) {
                                    MakeMatrixRelative(&battle_camera_matrix, &((JointedActor *)battleModels)[SUMMON_ACTOR].parts[JAW_PART].matrix, &ifrit_mouth_work->matrix);
                                    SetRotMatrix(&ifrit_mouth_work->matrix);
                                    SetTransMatrix(&ifrit_mouth_work->matrix);
                                    RotTrans(&ifrit_mouth_offset, &ifrit_mouth_work->vector, &ifrit_mouth_work->flag);
                                    for (i = 0; i < 2; i++) {
                                        part = START_TASK(RunIfritBreathSpark);
                                        part->place.vx = ifrit_mouth_work->vector.vx;
                                        part->place.vy = ifrit_mouth_work->vector.vy;
                                        part->place.vz = ifrit_mouth_work->vector.vz;
                                        part->stepX = ifrit_breath_ways[i].vx + rand() % 10 - 5;
                                        part->stepY = ifrit_breath_ways[i].vy + rand() % 10 - 5;
                                        part->stepZ = ifrit_breath_ways[i].vz + rand() % 10 - 5;
                                        part->valueC = rand() % 512 + 512;
                                    }
                                } else {
                                    frame -= 29;
                                    if (frame < 18) {
                                        if (!frame) {
                                            StartEffectTask(RunIfritGatheringFire);
                                        }
                                    } else {
                                        frame -= 18;
                                        if (frame < 20) {
                                            if (!frame) {
                                                StartEffectTask(RunIfritFireRush);
                                                PlayEffectSound(34, 64, 437, 438, 439);
                                            }
                                        } else {
                                            frame -= 20;
                                            if (frame < 15) {
                                                if (!frame) {
                                                    StartEffectTask(RunIfritFirePillars);
                                                    NewEffectMessage(2);
                                                }
                                            } else {
                                                frame -= 15;
                                                if (frame < 15) {
                                                    if (!frame) {
                                                        for (i = 0; i < 10; i++) {
                                                            if (ifrit_targets >> i & 1) {
                                                                ShowTargetHit(i);
                                                            }
                                                        }
                                                        StartEffectTask(RunIfritScreenWave);
                                                    }
                                                } else {
                                                    FadeStageBrightness(0, 4);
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
        task->frame++;
    }
}

/*
 * @routine m_ifleet 801B3BB0 SetUpIfritScene
 * WHAT IT DOES: Sets the summon up: its textures, its place, its timetable and its camera.
 * HOW: Ifrit stands in the middle between the targets, 5000 before them, and turns round when they are on the far side of the caster. One of two
 *      camera scripts is taken by chance.
 * Entry: the targets, one bit for each actor; the caster. Exit: the matrix of the summon's own space, and the running tasks.
 */
void SetUpIfritScene(s32 targets, s32 caster)
{
    SVECTOR *center;

    center = (SVECTOR *)FAST_RAM;
    EffectTexturesLoad(ifrit_textures, 0, 0, 0);
    ifrit_summon_matrix.t[0] = ifrit_summon_matrix.t[1] = 0;
    GetTargetsCentre(ifrit_targets = targets, center);
    if (center->vz < battleModels[caster].z) {
        ifrit_summon_matrix.t[2] = center->vz + 5000;
        ifrit_summon_turn.vy = 0x800;
    } else {
        ifrit_summon_matrix.t[2] = center->vz - 5000;
    }
    RotMatrixYXZ(&ifrit_summon_turn, &ifrit_summon_matrix);
    StartEffectTask(RunIfritSummon);
    if (rand() & 0x100) {
        StartIfritCameraScript(ifrit_camera_script_one, &ifrit_summon_matrix, caster);
    } else {
        StartIfritCameraScript(ifrit_camera_script_other, &ifrit_summon_matrix, caster);
    }
    stage_hide_flags |= 8;
}
