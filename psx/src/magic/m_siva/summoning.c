/* Shiva: the timetable of the summon, her own moves, and its start. */
#include "shiva.h"

#define SHIVA_ACTOR SUMMON_ACTOR

/* The messages to the battle about the summon. */
#define SHOW_SUMMON 1
#define END_SUMMON 2

/*
 * @routine m_siva 801B4334 CentreShivaSwirlTask
 * WHAT IT DOES: Keeps the snow's swirl at a joint of Shiva's model for 60 frames.
 * HOW: The joint's place in the summon's space goes into the first two forces of the list; the second one's axis is turned with the joint.
 * Entry: the running task. Exit: the list of forces.
 */
void CentreShivaSwirlTask(void)
{
    ShivaTask *task;

    task = SHIVA_TASK;
    MakeMatrixRelative(&shiva_view_matrix, &ACTORS[SHIVA_ACTOR].parts[SNOW_JOINT].matrix, shiva_swirl_matrix_work);
    shiva_snow_forces[0].place.vx = shiva_snow_forces[1].place.vx = shiva_swirl_matrix_work->t[0];
    shiva_snow_forces[0].place.vy = shiva_snow_forces[1].place.vy = shiva_swirl_matrix_work->t[1];
    shiva_snow_forces[0].place.vz = shiva_snow_forces[1].place.vz = shiva_swirl_matrix_work->t[2];
    ApplyMatrixSV(shiva_swirl_matrix_work, &shiva_swirl_axis, &shiva_snow_forces[1].force);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_siva 801B440C LeadShivaSummon
 * WHAT IT DOES: Runs the summon from the dark stage to the hit.
 * HOW: Works out where Shiva's hand is in her space, then goes by a timetable: the stage darkens in 5 frames, then come the snow and the light,
 *      the swirl, the cold in her hand, the breath, the blocks of ice with the smoke, and the hits. At the end the stage comes back.
 * Entry: the running task. Exit: the place of the hand and the matrix of the summon's space as the camera sees it.
 */
void LeadShivaSummon(void)
{
    ShivaTask *task;
    ShivaTask *shown;
    MATRIX unusedMatrix;
    s32 frame;
    s32 i;

    task = SHIVA_TASK;
    CompMatrix(&battle_camera_matrix, &shiva_matrix, &shiva_view_matrix);
    MakeMatrixRelative(&shiva_view_matrix, &ACTORS[SHIVA_ACTOR].parts[HAND_JOINT].matrix, &shiva_hand_work->matrix);
    ApplyMatrixSV(&shiva_hand_work->matrix, &shiva_hand_offset, &shiva_hand_work->point);
    shiva_hand_place.vx = shiva_hand_work->point.vx + shiva_hand_work->matrix.t[0];
    shiva_hand_place.vy = shiva_hand_work->point.vy + shiva_hand_work->matrix.t[1];
    shiva_hand_place.vz = shiva_hand_work->point.vz + shiva_hand_work->matrix.t[2];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 5) {
            FadeStageBrightness(0x800, 5);
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
        } else {
            frame -= 5;
            if (frame < 30) {
                if (!frame) {
                    SetShivaSnowForces(shiva_falling_forces);
                    StartEffectTask(MakeShivaSnowTask);
                    shown = NEW_SHIVA_TASK(DrawShivaSpotlightTask);
                    shown->place.vx = 0;
                    shown->place.vy = 0;
                    shown->place.vz = 0;
                }
                if (!frame) {
                    PlayEffectSound(34, 64, 612, 613, 614);
                }
            } else {
                frame -= 30;
                if (frame < 30) {
                } else {
                    frame -= 30;
                    if (frame < 20) {
                    } else {
                        frame -= 20;
                        if (frame < 25) {
                            if (!frame) {
                                PlayEffectSound(33, 64, 615, 616);
                            }
                        } else {
                            frame -= 25;
                            if (frame < 10) {
                                if (!frame) {
                                    SetShivaSnowForces(shiva_swirl_forces);
                                    StartEffectTask(CentreShivaSwirlTask);
                                }
                            } else {
                                frame -= 10;
                                if (frame < 0) {
                                } else if (frame < 50) {
                                    if (!frame) {
                                        StartEffectTask(GatherShivaColdTask);
                                    }
                                } else {
                                    frame -= 50;
                                    if (frame < 30) {
                                        if (!frame) {
                                            SetShivaSnowForces(shiva_breath_forces);
                                            StartEffectTask(BreatheShivaIceTask);
                                        }
                                        if (!frame) {
                                            PlayEffectSound(34, 64, 617, 618, 619);
                                        }
                                    } else {
                                        frame -= 30;
                                        if (frame < 35) {
                                            if (!frame) {
                                                StartEffectTask(StartShivaIceBlocksTask);
                                                StartEffectTask(SpreadShivaSmokeTask);
                                            }
                                            if (!frame) {
                                                PlayEffectSound(34, 64, 620, 621, 622);
                                            }
                                        } else {
                                            frame -= 35;
                                            if (frame < 20) {
                                                if (!frame) {
                                                    for (i = 0; i < TARGETS; i++) {
                                                        if (shiva_targets & 1 << i) {
                                                            ShowTargetHit(i);
                                                        }
                                                    }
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
        task->frame++;
    }
}

/*
 * @routine m_siva 801B47B4 MoveShivaTask
 * WHAT IT DOES: Shows Shiva, lets her sink down, and takes her away again.
 * HOW: She appears after 34 frames, comes down from 3000 to 1000 units above the ground in 75 frames, and goes 90 frames later.
 * Entry: the running task. Exit: her place among the actors.
 */
void MoveShivaTask(void)
{
    ShivaTask *task;
    ActorModel *shiva;
    EffectMessage *message;
    s32 frame;
    s32 part;

    task = SHIVA_TASK;
    shiva = &ACTORS[SHIVA_ACTOR];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 34) {
        } else {
            frame -= 34;
            if (frame < 75) {
                if (!frame) {
                    message = NewEffectMessage(SHOW_SUMMON);
                    ApplyMatrixSV(&shiva_matrix, &shiva_own_place, shiva_own_place_work);
                    message->x = shiva_own_place_work->vx + shiva_matrix.t[0];
                    message->y = shiva_own_place_work->vy + shiva_matrix.t[1];
                    message->z = shiva_own_place_work->vz + shiva_matrix.t[2];
                    message->angle = shiva_turn.vy + 0x800;
                    battleModels[SHIVA_ACTOR].scale = 0x1800;
                }
                part = (frame << 12) / 75;
                shiva_own_place.vy = (part * 2000 >> 12) - 3000;
            } else {
                frame -= 75;
                if (frame < 90 && frame == 89) {
                    NewEffectMessage(END_SUMMON);
                    task->state = -1;
                }
            }
        }
        ApplyMatrixSV(&shiva_matrix, &shiva_own_place, shiva_own_place_work);
        shiva->place.vx = shiva_own_place_work->vx + shiva_matrix.t[0];
        shiva->place.vy = shiva_own_place_work->vy + shiva_matrix.t[1];
        shiva->place.vz = shiva_own_place_work->vz + shiva_matrix.t[2];
        task->frame++;
    }
}

/*
 * @routine m_siva 801B49CC StageShivaSummon
 * WHAT IT DOES: Starts the summon Shiva.
 * HOW: Loads the textures, puts the summon's space 5000 units before the targets, turned to them from the attacker's side, and starts her moves,
 *      one of two camera scripts, the timetable and the glitter.
 * Entry: a bit for each target, the attacker. Exit: nothing.
 */
void StageShivaSummon(s32 targets, s32 attacker)
{
    SVECTOR center;
    SVECTOR unusedPlace;

    EffectTexturesLoad(shiva_textures, 0, 0, 0);
    GetTargetsCentre(shiva_targets = targets, &center);
    if (center.vz < battleModels[attacker].z) {
        shiva_turn.vy = 0x800;
        shiva_matrix.t[2] = center.vz + 5000;
    } else {
        shiva_matrix.t[2] = center.vz - 5000;
    }
    RotMatrixYXZ(&shiva_turn, &shiva_matrix);
    ClearShivaSnow();
    StartEffectTask(MoveShivaTask);
    if (rand() & 0x100) {
        CameraScriptStart(shiva_camera_script, &shiva_matrix, attacker);
    } else {
        CameraScriptStart(shiva_other_camera_script, &shiva_matrix, attacker);
    }
    StartEffectTask(LeadShivaSummon);
    ClearShivaGlitters();
    StartEffectTask(RunShivaGlitterTask);
    stage_hide_flags |= HIDE_RAIN;
}
