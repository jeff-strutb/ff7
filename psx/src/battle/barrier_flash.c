/* The barrier that lights up in front of a unit when it stops an attack. */
#include "actor_effects.h"

extern s32 barrier_model[];
extern s32 magic_barrier_model[];
extern s32 stopping_barrier_model[];
extern ModelDrawRequest barrier_request;

/*
 * @routine battle 800D6394 DrawBarrierModel
 * WHAT IT DOES: Draws a barrier from the model of one quarter of it.
 * HOW: Four times, turned over from left to right, then from top to bottom too, then only from top to bottom. The first
 *      three keep the matrix that is set.
 * Entry: the model, how far it goes to black (0x1000 is all). Exit: nothing.
 */
void DrawBarrierModel(s32 *model, s16 fade)
{
    barrier_request.model = model;
    barrier_request.fade = fade;
    SetFarColor(0, 0, 0);
    PushMatrix();
    battle_packet_pointer = DrawEffectModel(&barrier_request, battle_frame->depths, 12, battle_packet_pointer);
    PopMatrix();
    PushMatrix();
    barrier_request.flags |= DRAW_MIRROR_X;
    battle_packet_pointer = DrawEffectModel(&barrier_request, battle_frame->depths, 12, battle_packet_pointer);
    PopMatrix();
    PushMatrix();
    barrier_request.flags |= DRAW_MIRROR_Y;
    battle_packet_pointer = DrawEffectModel(&barrier_request, battle_frame->depths, 12, battle_packet_pointer);
    PopMatrix();
    barrier_request.flags &= ~DRAW_MIRROR_X;
    battle_packet_pointer = DrawEffectModel(&barrier_request, battle_frame->depths, 12, battle_packet_pointer);
    barrier_request.flags &= ~DRAW_MIRROR_Y;
}

/*
 * @routine battle 800D650C RunBarrier
 * WHAT IT DOES: The task of a barrier: places it in front of the unit and draws it.
 * HOW: It stands 100 before the unit's body, turned and sized like the unit. It lights up in 4 frames, stays for 8 and
 *      goes out in 4.
 * Entry: nothing. Exit: nothing; the task ends after 16 frames.
 */
void RunBarrier(void)
{
    BarrierTask *task;
    ActorState *actor;
    s32 frame;
    s16 fade;
    SVECTOR place;
    MATRIX m;
    VECTOR scale;

    task = &BARRIER_TASKS[currentDrawTask];
    actor = &battleModels[task->actor];
    RotMatrixYXZ(&actor->root.turn, &m);
    scale.vx = scale.vy = scale.vz = actor->scale;
    ScaleMatrix(&m, &scale);
    GetActorBonePosition(task->actor, actor->bones[0], &place);
    place.vx -= rsin(actor->root.turn.vy) * (actor->bodyRadius + 100) >> 12;
    place.vz -= rcos(actor->root.turn.vy) * (actor->bodyRadius + 100) >> 12;
    m.t[0] = place.vx * actor->scale >> 12;
    m.t[1] = place.vy * actor->scale >> 12;
    m.t[2] = place.vz * actor->scale >> 12;
    CompMatrix(&battle_camera_matrix.m, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    frame = task->frame;
    if (frame < 4) {
        fade = 0x1000 - (frame << 12) / 4;
    } else {
        frame -= 4;
        if (frame < 8) {
            fade = 0;
        } else {
            frame -= 8;
            if (frame < 4) {
                fade = (frame << 12) / 4;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    if (battle_paused == 0) {
        task->frame++;
    }
    DrawBarrierModel(task->model, fade);
}

/*
 * @routine battle 800D6734 StartBarrierTask
 * WHAT IT DOES: Starts the task of a barrier on a unit.
 * HOW: Picks one of three models: against blows, against magic, and the one of an attack that comes to nothing.
 * Entry: the unit, the number of the model. Exit: nothing.
 */
void StartBarrierTask(s32 actor, s32 kind)
{
    s32 *models[3] = { barrier_model, magic_barrier_model, stopping_barrier_model };
    BarrierTask *task;

    task = &BARRIER_TASKS[StartDrawTask(RunBarrier)];
    task->actor = actor;
    task->model = models[kind];
}

/*
 * @routine battle 800D67BC StartBarrierFlash
 * WHAT IT DOES: Shows the barrier that weakens a blow.
 * HOW: Half clear, in the colours of its own model, seen from the front only.
 * Entry: the unit. Exit: nothing.
 */
void StartBarrierFlash(s32 actor)
{
    barrier_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    StartBarrierTask(actor, 0);
}

/*
 * @routine battle 800D67E8 StartMagicBarrierFlash
 * WHAT IT DOES: Shows the barrier that weakens magic.
 * HOW: As the one against blows, but both sides of its faces are drawn.
 * Entry: the unit. Exit: nothing.
 */
void StartMagicBarrierFlash(s32 actor)
{
    barrier_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    StartBarrierTask(actor, 1);
}

/*
 * @routine battle 800D6814 StartBarrierEffect
 * WHAT IT DOES: Shows the barrier of an attack that is stopped altogether.
 * HOW: As the one against blows, with the third model.
 * Entry: the unit. Exit: nothing.
 */
void StartBarrierEffect(s32 actor)
{
    barrier_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    StartBarrierTask(actor, 2);
}
