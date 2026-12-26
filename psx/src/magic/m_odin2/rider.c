/* Odin on his horse, from the sky to the enemies and away again. */
#include "sword.h"

#define PLAIN_PART 0x08                 /* what the flags of a part are set to when the summon goes */

extern SVECTOR odin_sword_rider_place;
extern ActorModel *odin_sword_summon_actor;
extern MATRIX odin_sword_shade_matrix;
extern ModelDrawRequest odin_sword_shade_request;
extern ModelDrawRequest odin_sword_glow_request;
extern s32 odin_sword_glow_shown;
extern s32 odin_sword_glow_count;
extern ScaledWork *odin_sword_rider_work;

/*
 * @routine m_odin2 801B447C MoveOdinSwordRider
 * WHAT IT DOES: Moves the summon through his whole appearance and draws the glow of his sword.
 * HOW: The frames are counted in sections, each taking its length from the count. He is called up unseen after 84 frames and shown 60 later. He
 *      comes down from the sky with smoke round him; then he is shown three times close to the enemies, going forward, and each time his sword
 *      leaves copies and a trail. While the targets are cut he stands still. At last he rides on, takes off, is less and less seen, and a model
 *      lies on the ground under him. His place is counted in the summon's space and brought into the battle's.
 * Entry: nothing; the running task counts the frames and has his speed upwards in the step. Exit: the summon's place and look.
 */
void MoveOdinSwordRider(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    EffectMessage *message;
    s32 frame;
    s32 part;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (odin_sword_glow_shown) {
        frame = odin_sword_glow_count % 5;
        part = (frame << 12) / 5;
        odin_sword_glow_request.fade = (rsin(part) * 0x400 >> 12) + 0x400;
        SetRotMatrix(&battle_creature_parts[SWORD_PART].matrix);
        SetTransMatrix(&battle_creature_parts[SWORD_PART].matrix);
        SetFarColor(0, 0, 0);
        battle_packet_pointer = DrawOdinSwordGlow(&odin_sword_glow_request, battle_frame->depths, 12, battle_packet_pointer);
    }
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 84) {
        } else {
            frame -= 84;
            if (frame < 60) {
                if (!frame) {
                    message = NewEffectMessage(1);
                    message->x = 0;
                    message->y = -30000;
                    message->z = 0;
                    message->angle = odin_sword_summon_turn.vy + 0x800;
                    odin_sword_summon_actor->red = 0;
                    odin_sword_summon_actor->green = 0;
                    odin_sword_summon_actor->blue = 0;
                    odin_sword_summon_actor->transparency = 0x1000;
                    odin_sword_summon_actor->scale = 0x200;
                    odin_sword_glow_shown = 1;
                }
            } else {
                frame -= 60;
                if (frame < 25) {
                    if (!frame) {
                        odin_sword_summon_actor->transparency = 0;
                        odin_sword_summon_actor->scale = 0x1000;
                        odin_sword_rider_place.vy = -5000;
                        odin_sword_rider_place.vz = -4500;
                    }
                    odin_sword_glow_count++;
                } else {
                    frame -= 25;
                    if (frame < 35) {
                        if (!frame) {
                            task->step.vy = -150;
                        }
                        if (frame < 15) {
                            StartOdinSwordSmoke(3);
                        }
                        odin_sword_rider_place.vy += task->step.vy;
                        odin_sword_rider_place.vz += 100;
                        task->step.vy += 5;
                        odin_sword_glow_count++;
                    } else {
                        frame -= 35;
                        if (frame < 25) {
                            if (!frame) {
                                odin_sword_rider_place.vy = -300;
                                odin_sword_rider_place.vz = -3000;
                            }
                            if (frame < 19) {
                                if (odin_sword_rider_place.vy < 0) {
                                    odin_sword_rider_place.vy += 15;
                                    odin_sword_rider_place.vz += 300;
                                }
                                odin_sword_glow_count++;
                            }
                            if (frame == 10) {
                                StartEffectTask(StartOdinSwordAfterimages);
                                made = &effect_tasks[StartEffectTask(BuildOdinSwordTrail)];
                                made->state = 0;
                            }
                        } else {
                            frame -= 25;
                            if (frame < 15) {
                                if (!frame) {
                                    odin_sword_rider_place.vy = -150;
                                    odin_sword_rider_place.vz = 0;
                                }
                                if (frame < 9) {
                                    if (odin_sword_rider_place.vy < 0) {
                                        odin_sword_rider_place.vy += 15;
                                        odin_sword_rider_place.vz += 300;
                                    }
                                    odin_sword_glow_count++;
                                }
                                if (!frame) {
                                    StartEffectTask(StartOdinSwordAfterimages);
                                    made = &effect_tasks[StartEffectTask(BuildOdinSwordTrail)];
                                    made->state = 0;
                                }
                            } else {
                                frame -= 15;
                                if (frame < 15) {
                                    if (!frame) {
                                        odin_sword_rider_place.vy = -150;
                                        odin_sword_rider_place.vz = 0;
                                    }
                                    if (frame < 9) {
                                        if (odin_sword_rider_place.vy < 0) {
                                            odin_sword_rider_place.vy += 15;
                                            odin_sword_rider_place.vz += 300;
                                        }
                                        odin_sword_glow_count++;
                                    }
                                    if (!frame) {
                                        StartEffectTask(StartOdinSwordAfterimages);
                                        made = &effect_tasks[StartEffectTask(BuildOdinSwordTrail)];
                                        made->state = 0;
                                    }
                                } else {
                                    frame -= 15;
                                    if (frame < odin_sword_cut_frames) {
                                        if (!frame) {
                                            odin_sword_summon_actor->displayFlags |= SHOW_HALTED;
                                            odin_sword_glow_shown = 0;
                                        }
                                        task->frame++;
                                        return;
                                    }
                                    frame -= odin_sword_cut_frames;
                                    if (frame < 15) {
                                        if (!frame) {
                                            odin_sword_summon_actor->displayFlags &= ~(SHOW_NO_TURN_MARK | SHOW_HALTED);
                                            odin_sword_glow_shown = 1;
                                            odin_sword_rider_place.vy = -1600;
                                            odin_sword_rider_place.vz = 0;
                                        }
                                        if (frame < 8) {
                                            odin_sword_rider_place.vy += 200;
                                        } else if (frame == 8) {
                                            task->step.vy = -500;
                                            odin_sword_summon_actor->red = odin_sword_summon_actor->green = odin_sword_summon_actor->blue = 0;
                                            odin_sword_summon_actor->transparency = 0;
                                            for (i = 0; i < odin_sword_summon_actor->partCount; i++) {
                                                odin_sword_summon_actor->partFlags[i] = PLAIN_PART;
                                            }
                                        } else {
                                            odin_sword_summon_actor->transparency = (frame - 8 << 12) / 7;
                                            odin_sword_rider_place.vy += task->step.vy;
                                            task->step.vy += 50;
                                        }
                                        odin_sword_rider_place.vz += 500;
                                        if (frame) {
                                            odin_sword_shade_matrix.t[0] = odin_sword_rider_place.vx;
                                            odin_sword_shade_matrix.t[1] = 0;
                                            odin_sword_shade_matrix.t[2] = odin_sword_rider_place.vz - 1000;
                                            CompMatrix(&odin_sword_view_matrix, &odin_sword_shade_matrix, &odin_sword_rider_work->matrix);
                                            SetRotMatrix(&odin_sword_rider_work->matrix);
                                            SetTransMatrix(&odin_sword_rider_work->matrix);
                                            battle_packet_pointer = DrawEffectModel(&odin_sword_shade_request, (u32 *)&battle_frame->layers[8], 0, battle_packet_pointer);
                                        }
                                        if (frame == 14) {
                                            NewEffectMessage(2);
                                        }
                                        odin_sword_glow_count++;
                                    } else {
                                        task->state = -1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        ApplyMatrixSV(&odin_sword_summon_matrix, &odin_sword_rider_place, &odin_sword_rider_work->point);
        odin_sword_summon_actor->place.vx = odin_sword_summon_matrix.t[0] + odin_sword_rider_work->point.vx;
        odin_sword_summon_actor->place.vy = odin_sword_summon_matrix.t[1] + odin_sword_rider_work->point.vy;
        odin_sword_summon_actor->place.vz = odin_sword_summon_matrix.t[2] + odin_sword_rider_work->point.vz;
        task->frame++;
    }
}
