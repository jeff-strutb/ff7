/* The summon Ramuh as a whole: its start, its timetable, the tip of the staff and the shaking targets. */
#include "ramuh.h"

/*
 * @routine m_lamu 801B2FF0 FindRamuhStaffTip
 * WHAT IT DOES: Finds the tip of the summon's staff.
 * HOW: A place fixed to the part that holds the staff goes through that part's matrix, and from there back into the summon's own space.
 * Entry: nothing. Exit: the place in ramuh_staff_tip.
 */
void FindRamuhStaffTip(void)
{
    VECTOR place;
    MATRIX matrix;
    s32 flag;

    MakeMatrixRelative(&battle_camera_matrix, &battleModels[SUMMON_ACTOR].parts[STAFF_PART].matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&ramuh_staff_tip_offset, &place, &flag);
    place.vx -= ramuh_scene_matrix.t[0];
    place.vy -= ramuh_scene_matrix.t[1];
    place.vz -= ramuh_scene_matrix.t[2];
    TransposeMatrix(&ramuh_scene_matrix, &matrix);
    ApplyMatrixLV(&matrix, &place, &place);
    ramuh_staff_tip.vx = place.vx;
    ramuh_staff_tip.vy = place.vy;
    ramuh_staff_tip.vz = place.vz;
}

/*
 * @routine m_lamu 801B30D0 ShakeRamuhTargets
 * WHAT IT DOES: A task that shakes the targets from side to side.
 * HOW: They move one way in one frame and the other way in the next.
 * Entry: nothing; the running task's state is how far they move, and -1 ends it. Exit: nothing.
 */
void ShakeRamuhTargets(void)
{
    ShownEffectTask *task;
    s32 i;

    task = RUNNING_TASK;
    for (i = 0; i < ACTORS; i++) {
        if (ramuh_targets & 1 << i) {
            if (task->frame & 1) {
                battleModels[i].place.vx += task->state;
            } else {
                battleModels[i].place.vx -= task->state;
            }
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_lamu 801B3180 SetRamuhTargetShake
 * WHAT IT DOES: Sets how strongly the targets shake.
 * HOW: Starts the task that shakes them when there is none yet. The task's state is the strength.
 * Entry: the strength; 0 ends the shaking. Exit: the task in ramuh_target_shake, 0 when it has ended.
 */
void SetRamuhTargetShake(s32 strength)
{
    if (strength) {
        if (!ramuh_target_shake) {
            ramuh_target_shake = &START_TASK(ShakeRamuhTargets)->state;
        }
        *ramuh_target_shake = strength;
    } else if (ramuh_target_shake) {
        *ramuh_target_shake = -1;
        ramuh_target_shake = 0;
    }
}

/*
 * @routine m_lamu 801B3214 RunRamuhScene
 * WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
 * HOW: The frames are counted in sections, each taking its length from the count. The stage goes dark and lightning strikes; the storm begins, and
 *      the rock rises while the camera shakes less and less. Behind a white screen the summon comes. Its staff begins to shine, the judgment bolts
 *      and the sparks come, the targets shake, and at last each of them is hit and stands where it stood before.
 * Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
 */
void RunRamuhScene(void)
{
    ShownEffectTask *task;
    ShownEffectTask *made;
    EffectMessage *message;
    SVECTOR *place;
    VECTOR *wide;
    s32 frame;
    s32 flag;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        place = (SVECTOR *)0x1F800000;
        wide = (VECTOR *)(place + 1);
        frame = task->frame;
        if (frame < 4) {
            if (!frame) {
                FadeStageBrightness(0x800, 4);
                stage_colour_red = 0;
                stage_colour_green = 0;
                stage_colour_blue = 0;
            }
        } else {
            frame -= 4;
            if (frame < 15) {
                if (!frame) {
                    made = START_TASK(DrawRamuhStrike);
                    made->place.vx = made->place.vy = made->place.vz = 0;
                    made->stepX = made->stepY = made->stepZ = 0;
                    made->frame = 15;
                    PlayEffectSound(34, 64, 314, 315, 316);
                }
                if (!(frame % 4)) {
                    made = START_TASK(DrawRamuhGroundSpark);
                    place->vx = ramuh_strike_place->vx + rand() % 100 - 50;
                    place->vy = ramuh_strike_place->vy;
                    place->vz = ramuh_strike_place->vz + rand() % 100 - 50;
                    SetRotMatrix(&ramuh_scene_matrix);
                    SetTransMatrix(&ramuh_scene_matrix);
                    RotTrans(place, wide, &flag);
                    made->place.vx = wide->vx;
                    made->place.vy = wide->vy;
                    made->place.vz = wide->vz;
                }
            } else {
                frame -= 15;
                if (frame < 5) {
                } else {
                    frame -= 5;
                    if (frame < 10) {
                        if (!frame) {
                            StartEffectTask(RunRamuhStorm);
                            PlayEffectSound(34, 64, 317, 318, 319);
                        }
                    } else {
                        frame -= 10;
                        if (frame < 10) {
                            if (!frame) {
                                made = START_TASK(RunRamuhRock);
                                made->state = 0;
                                SetRamuhCameraShake(50);
                            }
                        } else {
                            frame -= 10;
                            if (frame < 45) {
                                if (!frame) {
                                    SetRamuhCameraShake(30);
                                }
                            } else {
                                frame -= 45;
                                if (frame < 15) {
                                    if (!frame) {
                                        SetRamuhCameraShake(10);
                                    }
                                    if (frame == 14) {
                                        FadeScreenToWhite(1);
                                    }
                                } else {
                                    frame -= 15;
                                    if (frame < 50) {
                                        if (!frame) {
                                            SetRamuhCameraShake(0);
                                            FadeScreenFromWhite(10);
                                            message = NewEffectMessage(1);
                                            message->x = ramuh_scene_matrix.t[0];
                                            message->y = ramuh_strike_place->vy;
                                            message->z = ramuh_scene_matrix.t[2];
                                            message->angle = ramuh_scene_turn.vy ^ 0x800;
                                            PlayEffectSound(34, 64, 320, 321, 322);
                                        }
                                        if (frame == 10) {
                                            PlayEffectSound(34, 64, 323, 324, 325);
                                        }
                                    } else {
                                        frame -= 50;
                                        if (frame < 30) {
                                            if (!frame) {
                                                ramuh_strike_place = &ramuh_staff_tip;
                                            }
                                            FindRamuhStaffTip();
                                        } else {
                                            frame -= 30;
                                            if (frame < 10) {
                                                FindRamuhStaffTip();
                                                if (!frame) {
                                                    made = START_TASK(DrawRamuhStaffBurst);
                                                    place->vx = ramuh_staff_tip.vx;
                                                    place->vy = ramuh_staff_tip.vy;
                                                    place->vz = ramuh_staff_tip.vz;
                                                    SetRotMatrix(&ramuh_scene_matrix);
                                                    SetTransMatrix(&ramuh_scene_matrix);
                                                    RotTrans(place, wide, &flag);
                                                    made->place.vx = wide->vx;
                                                    made->place.vy = wide->vy;
                                                    made->place.vz = wide->vz;
                                                    made = START_TASK(RunRamuhStaffGlow);
                                                    made->place.vx = wide->vx;
                                                    made->place.vy = wide->vy;
                                                    made->place.vz = wide->vz;
                                                    PlayEffectSound(34, 64, 326, 327, 328);
                                                }
                                            } else {
                                                frame -= 10;
                                                if (frame < 15) {
                                                    if (!frame) {
                                                        StartEffectTask(StartRamuhJudgmentBolts);
                                                        StartEffectTask(StartRamuhScreenSparks);
                                                    }
                                                } else {
                                                    frame -= 15;
                                                    if (frame < 30) {
                                                        if (!frame) {
                                                            NewEffectMessage(2);
                                                            SetRamuhTargetShake(50);
                                                        }
                                                    } else {
                                                        frame -= 30;
                                                        if (frame < 20) {
                                                            if (!frame) {
                                                                SetRamuhTargetShake(0);
                                                                for (i = 0; i < ACTORS; i++) {
                                                                    if (ramuh_targets & 1 << i) {
                                                                        made = START_TASK(DrawRamuhTargetShock);
                                                                        GetActorBonePosition(i, battleModels[i].centerPart, &made->place);
                                                                        ShowTargetHit(i);
                                                                        battleModels[i].place = ramuh_actor_places[i];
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
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_lamu 801B38E8 StartRamuhScene
 * WHAT IT DOES: Starts the summon Ramuh.
 * HOW: Its space lies 5000 from the middle of the targets, on the caster's side, and is turned by that side. The places of the targets are
 *      kept, for they will shake. One of two camera scripts is taken by chance.
 * Entry: the targets, one bit each, and the caster. Exit: the summon's space, the tasks of the timetable and of the camera.
 */
void StartRamuhScene(s32 targets, s32 caster)
{
    SVECTOR *center;
    s32 i;

    EffectTexturesLoad(ramuh_textures, 0, 0, 0);
    center = (SVECTOR *)0x1F800000;
    ramuh_scene_matrix.t[0] = ramuh_scene_matrix.t[1] = 0;
    GetTargetsCentre(ramuh_targets = targets, center);
    if (center->vz < battleModels[caster].place.vz) {
        ramuh_scene_matrix.t[2] = center->vz + 5000;
        ramuh_scene_turn.vy = 0x800;
    } else {
        ramuh_scene_matrix.t[2] = center->vz - 5000;
        ramuh_scene_turn.vy = 0;
    }
    RotMatrixYXZ(&ramuh_scene_turn, &ramuh_scene_matrix);
    for (i = 0; i < ACTORS; i++) {
        if (ramuh_targets & 1 << i) {
            ramuh_actor_places[i] = battleModels[i].place;
        }
    }
    StartEffectTask(RunRamuhScene);
    if (rand() & 0x100) {
        CameraScriptStart(ramuh_camera_script_one, &ramuh_scene_matrix, caster);
    } else {
        CameraScriptStart(ramuh_camera_script_other, &ramuh_scene_matrix, caster);
    }
    stage_hide_flags |= 8;
}
