/* Ifrit himself: how he moves, and the fire he gathers and breathes. */
#include "ifrit.h"

/*
 * @routine m_ifleet 801B2E1C MoveIfrit
 * WHAT IT DOES: Moves Ifrit through the summon.
 * HOW: He rises for 30 frames, waits for 100, draws back a little for 15, jumps down and forward in three, and then goes past the enemies in 20.
 *      His place is worked out in the summon's own space and given to his actor through its matrix.
 * Entry: nothing; the running task counts the frames. Exit: the place of the summoned actor.
 */
void MoveIfrit(void)
{
    ShownEffectTask *task;
    s32 frame;

    task = RUNNING_TASK;
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 30) {
            ifrit_place.vy = frame * -2000 / 30;
        } else {
            frame -= 30;
            if (frame < 100) {
            } else {
                frame -= 100;
                if (frame < 15) {
                    ifrit_place.vx += 0;
                    ifrit_place.vy += -10;
                    ifrit_place.vz += -20;
                } else {
                    frame -= 15;
                    if (frame < 3) {
                        ifrit_place.vx += 0;
                        ifrit_place.vy += 1000;
                        ifrit_place.vz += 2000;
                    } else {
                        frame -= 3;
                        if (frame < 20) {
                            ifrit_place.vx = 0;
                            ifrit_place.vy = 500;
                            ifrit_place.vz = frame * 30000 / 20 - 5000;
                        } else {
                            task->state = -1;
                            return;
                        }
                    }
                }
            }
        }
        SetRotMatrix(&ifrit_summon_matrix);
        SetTransMatrix(&ifrit_summon_matrix);
        RotTrans(&ifrit_place, &ifrit_place_work->place, &ifrit_place_work->flag);
        battleModels[SUMMON_ACTOR].x = ifrit_place_work->place.vx;
        battleModels[SUMMON_ACTOR].y = ifrit_place_work->place.vy;
        battleModels[SUMMON_ACTOR].z = ifrit_place_work->place.vz;
        task->frame++;
    }
}

/*
 * @routine m_ifleet 801B301C RunIfritGatheringFire
 * WHAT IT DOES: Draws the fire that gathers round Ifrit before his rush.
 * HOW: It flickers: every other frame starts from half black. In 15 frames it comes near black, whatever it started from, and in the last three it is
 *      drawn plain. It moves as he does, turns faster and faster and gets longer.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunIfritGatheringFire(void)
{
    ShownEffectTask *task;
    s32 fade;
    s32 frame;

    task = RUNNING_TASK;
    fade = task->frame & 1 ? 0 : 0x800;
    frame = task->frame;
    if (frame < 15) {
        fade = (fade - 0x1000) * frame / 15 + 0x1000;
        if (!battle_paused) {
            ifrit_gathering_fire_matrix.t[0] += 0;
            ifrit_gathering_fire_matrix.t[1] += -10;
            ifrit_gathering_fire_matrix.t[2] += -20;
        }
    } else {
        frame -= 15;
        if (frame < 3) {
            fade = 0;
            if (!battle_paused) {
                ifrit_gathering_fire_matrix.t[0] += 0;
                ifrit_gathering_fire_matrix.t[1] += 1000;
                ifrit_gathering_fire_matrix.t[2] += 2000;
            }
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&ifrit_gathering_fire_turn, &ifrit_gathering_fire_matrix);
    ScaleMatrix(&ifrit_gathering_fire_matrix, &ifrit_gathering_fire_scale);
    CompMatrix(&ifrit_summon_view_matrix, &ifrit_gathering_fire_matrix, ifrit_gathering_fire_work);
    SetRotMatrix(ifrit_gathering_fire_work);
    SetTransMatrix(ifrit_gathering_fire_work);
    SetFarColor(0, 0, 0);
    ifrit_gathering_fire_request.fade = fade;
    battle_packet_pointer = DrawEffectModel(&ifrit_gathering_fire_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        ifrit_gathering_fire_turn.vz += task->frame * 48 / 18 + 16;
        ifrit_gathering_fire_scale.vz = task->frame * 0x700 / 15 + 0x100;
    }
}

/*
 * @routine m_ifleet 801B32A0 RunIfritFlameRing
 * WHAT IT DOES: Draws one ring of flames round Ifrit.
 * HOW: It comes out of the black in 10 frames and goes back in 10. Its width swells to four times by a sine while its height stays.
 * Entry: nothing; the running task is the ring. Exit: the packet pointer moves on.
 */
void RunIfritFlameRing(void)
{
    ShownEffectTask *task;
    s32 part;
    s32 frame;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 10) {
        ifrit_ring_request.fade = frame * -0x1000 / 10 + 0x1000;
    } else {
        frame -= 10;
        if (frame < 10) {
            ifrit_ring_request.fade = (frame << 12) / 10;
        } else {
            task->state = -1;
            return;
        }
    }
    part = (task->frame << 12) / 20;
    ifrit_ring_work->vector.vx = ifrit_ring_work->vector.vz = task->valueC * ((rsin(part / 4) * 0x3000 >> 12) + 0x1000) >> 12;
    ifrit_ring_work->vector.vy = task->valueC;
    RotMatrixYXZ((SVECTOR *)&task->stepX, &ifrit_ring_work->matrix);
    ifrit_ring_work->matrix.t[0] = task->place.vx;
    ifrit_ring_work->matrix.t[1] = task->place.vy;
    ifrit_ring_work->matrix.t[2] = task->place.vz;
    ScaleMatrix(&ifrit_ring_work->matrix, &ifrit_ring_work->vector);
    CompMatrix(&ifrit_summon_view_matrix, &ifrit_ring_work->matrix, &ifrit_ring_work->matrix);
    SetRotMatrix(&ifrit_ring_work->matrix);
    SetTransMatrix(&ifrit_ring_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&ifrit_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->stepY += 128;
    }
}

/*
 * @routine m_ifleet 801B34AC RunIfritBreathSpark
 * WHAT IT DOES: Draws one flame of Ifrit's breath and moves it on.
 * HOW: A sprite of 16 pictures that faces the camera. Its way is told in the summon's own space, where forward and sideways count the other way. It
 *      loses a sixteenth of its speed each frame and is pushed forward a little.
 * Entry: nothing; the running task is the flame. Exit: the packet pointer moves on.
 */
void RunIfritBreathSpark(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, task->valueC, 0);
    ifrit_breath_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&ifrit_breath_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 16) {
            task->state = -1;
        } else {
            ApplyMatrixSV(&ifrit_summon_matrix, (SVECTOR *)&task->stepX, ifrit_breath_work);
            task->place.vx -= ifrit_breath_work->vx;
            task->place.vy += ifrit_breath_work->vy;
            task->place.vz -= ifrit_breath_work->vz;
            task->stepX = task->stepX * 15 >> 4;
            task->stepY = task->stepY * 15 >> 4;
            task->stepZ = (task->stepZ * 15 >> 4) + 5;
        }
    }
}
