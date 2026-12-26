/* The summon Titan: how the show is set up, and its timetable. */
#include "titan.h"

#define SUMMON_SOUNDS 34
#define MIDDLE 64                       /* the sound comes from both sides */
#define STAGE_AWAY 3000                 /* how far from the targets the scene stands */

/*
 * @routine m_titan 801B4910 LeadTitanSummon
 * WHAT IT DOES: Leads the summon: starts each part of the show in its frame.
 * HOW: In frame 3 the ground is copied. Then the ground breaks and shakes, Titan appears, takes hold of the ground, which is copied again from
 *      another place, and lifts the slab with the enemies on it. When it is down they get their own places back, the ground shakes
 *      hard, and the targets are shown as hit. At the end the stage shows as before.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void LeadTitanSummon(void)
{
    MovingEffectTask *task;
    MovingEffectTask *slab;
    EffectMessage *message;
    s32 frame;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (battle_paused) {
        return;
    }
    frame = task->frame;
    if (frame < 4) {
        if (frame == 3) {
            CopyTitanGroundTextures(&titan_view_a, &titan_copy_area);
        }
    } else {
        frame -= 4;
        if (frame < 15) {
            if (!frame) {
                StartEffectTask(BreakTitanGroundTask);
                ShakeTitanCamera(10, 0);
                PlayEffectSound(SUMMON_SOUNDS, MIDDLE, 329, 330, 331);
            }
            if (frame == 10) {
                ShakeTitanCamera(0, 0);
            }
        } else {
            frame -= 15;
            if (frame < 25) {
                if (!frame) {
                    message = NewEffectMessage(1);
                    message->x = titan_scene_matrix.t[0];
                    message->y = 0;
                    message->z = titan_scene_matrix.t[2];
                    message->angle = titan_scene_turn.vy ^ 0x800;
                    PlayEffectSound(SUMMON_SOUNDS, MIDDLE, 332, 333, 334);
                }
            } else {
                frame -= 25;
                if (frame < 20) {
                } else {
                    frame -= 20;
                    if (frame < 15) {
                        if (frame == 10) {
                            ShakeTitanCamera(10, 0);
                        }
                    } else {
                        frame -= 15;
                        if (frame < 10) {
                        } else {
                            frame -= 10;
                            if (frame < 10) {
                                if (frame == 9) {
                                    CopyTitanGroundTextures(&titan_view_b, &titan_copy_area);
                                }
                            } else {
                                frame -= 10;
                                if (frame < 30) {
                                    if (!frame) {
                                        slab = &effect_tasks[StartEffectTask(LiftTitanSlabTask)];
                                        slab->place.vx = 0;
                                        slab->place.vy = 0;
                                        slab->place.vz = SLAB_HINGE;
                                    }
                                    if (frame == 10) {
                                        ShakeTitanCamera(0, 0);
                                    }
                                } else {
                                    frame -= 30;
                                    if (frame < 5) {
                                    } else {
                                        frame -= 5;
                                        if (frame < 15) {
                                            if (!frame) {
                                                NewEffectMessage(2);
                                                PlayEffectSound(SUMMON_SOUNDS, MIDDLE, 335, 336, 337);
                                            }
                                        } else {
                                            frame -= 15;
                                            if (frame < 10) {
                                            } else {
                                                frame -= 10;
                                                if (frame < 5) {
                                                } else {
                                                    frame -= 5;
                                                    if (frame < 15) {
                                                        if (!frame) {
                                                            for (i = 0; i < ACTOR_COUNT; i++) {
                                                                if (titan_lifted & 1 << i) {
                                                                    actor_stands[i].place = titan_actor_places[i];
                                                                    actor_stands[i].turn.vx = 0;
                                                                }
                                                            }
                                                            ShakeTitanCamera(100, 6);
                                                            PlayEffectSound(SUMMON_SOUNDS, MIDDLE, 338, 339, 340);
                                                        }
                                                    } else {
                                                        frame -= 20;
                                                        if (frame < 20) {
                                                            if (!frame) {
                                                                for (i = 0; i < ACTOR_COUNT; i++) {
                                                                    if (titan_targets & 1 << i) {
                                                                        ShowTargetHit(i);
                                                                    }
                                                                }
                                                            }
                                                        } else {
                                                            ShakeTitanCamera(0, 0);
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
    task->frame++;
}

/*
 * @routine m_titan 801B5190 StageTitanSummon
 * WHAT IT DOES: Sets the summon up.
 * HOW: The scene stands 3000 from the targets' middle, away from the attacker, and is turned round when the attacker is on the other side. Notes
 *      where every enemy stands, and which are lifted: those that are there, and those that share their place with one of them. Gets the pieces
 *      ready, starts the timetable and one of the two camera scripts by chance, and hides a part of the stage.
 * Entry: the targets as bits, who summons. Exit: nothing.
 */
void StageTitanSummon(s32 targets, s32 attacker)
{
    SVECTOR center;
    s32 unused[16];
    s32 i;
    s32 j;

    EffectTexturesLoad(titan_textures, 0, 0, 0);
    ImageQueueLoad(&titan_black_area, titan_black_pixels);
    titan_scene_matrix.t[0] = titan_scene_matrix.t[1] = 0;
    GetTargetsCentre(titan_targets = targets, &center);
    if (center.vz < actor_stands[attacker].place.vz) {
        titan_scene_matrix.t[2] = center.vz + STAGE_AWAY;
        titan_scene_turn.vy = 0x800;
    } else {
        titan_scene_matrix.t[2] = center.vz - STAGE_AWAY;
    }
    RotMatrixYXZ(&titan_scene_turn, &titan_scene_matrix);
    PrepareTitanGroundPieces();
    PrepareTitanSlabPieces();
    StartEffectTask(LeadTitanSummon);
    titan_lifted = hitTargetMask;
    for (i = FIRST_ENEMY; i < ACTOR_COUNT; i++) {
        titan_actor_places[i] = actor_stands[i].place;
        if (!(hitTargetMask & 1 << i)) {
            for (j = FIRST_ENEMY; j < ACTOR_COUNT; j++) {
                if (i != j && hitTargetMask & 1 << j && actor_stands[i].place.vx == actor_stands[j].place.vx
                    && actor_stands[i].place.vz == actor_stands[j].place.vz) {
                    titan_lifted |= 1 << i;
                }
            }
        }
    }
    if (rand() & 0x100) {
        StartTitanCameraScript(titan_camera_script_a, &titan_scene_matrix, attacker);
    } else {
        StartTitanCameraScript(titan_camera_script_b, &titan_scene_matrix, attacker);
    }
    stage_hide_flags |= 8;
    MagicNothing(titan_targets, hitTargetMask, titan_lifted);
}
