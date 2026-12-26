/* The beam of Catastrophe: how it is aimed, how it goes from target to target, and the streaks and rings along it. */
#include "catastrophe.h"

#define BEAM_WIDTH 0xD00
#define BEAM_LENGTH 12500               /* of the model */
#define EASE_BETWEEN_TARGETS 304

/*
 * @routine m_catastro 801B1E94 AimCatastropheBeam
 * WHAT IT DOES: Makes a matrix that stands at one place and points its second axis at another.
 * HOW: The way between the two is one axis; a second one lies across it, with no part along z; the third comes from the two.
 * Entry: the two places, room for the matrix. Exit: the distance between the places.
 */
s32 AimCatastropheBeam(SVECTOR *from, SVECTOR *to, MATRIX *matrix)
{
    VECTOR side;
    VECTOR way = {0, -0x1000, 0};
    VECTOR depth;
    s32 distance;

    way.vx = to->vx - from->vx;
    way.vy = to->vy - from->vy;
    way.vz = to->vz - from->vz;
    distance = SquareRoot0(VectorNormal(&way, &way));
    side.vx = way.vy;
    side.vy = -way.vx;
    side.vz = 0;
    VectorNormal(&side, &side);
    OuterProduct12(&side, &way, &depth);
    VectorNormal(&depth, &depth);
    matrix->m[0][0] = side.vx;
    matrix->m[1][0] = side.vy;
    matrix->m[2][0] = side.vz;
    matrix->m[0][1] = way.vx;
    matrix->m[1][1] = way.vy;
    matrix->m[2][1] = way.vz;
    matrix->m[0][2] = depth.vx;
    matrix->m[1][2] = depth.vy;
    matrix->m[2][2] = depth.vz;
    matrix->t[0] = from->vx;
    matrix->t[1] = from->vy;
    matrix->t[2] = from->vz;
    return distance;
}

/*
 * @routine m_catastro 801B2D74 DrawCatastropheRing
 * WHAT IT DOES: Draws one ring before the gun while the beam gathers.
 * HOW: It grows to three times its size and fades to black in ten frames.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void DrawCatastropheRing(void)
{
    MovingEffectTask *task;
    s32 part;

    task = &effect_tasks[current_effect_task];
    part = (task->frame << 12) / 10;
    catastrophe_ring_work->scale.vx = catastrophe_ring_work->scale.vy = catastrophe_ring_work->scale.vz = part * 0x3000 >> 12;
    catastrophe_ring_request.fade = part;
    CompMatrix(&actor_weapons[catastrophe_actor].matrix, &catastrophe_ring_matrix, &catastrophe_ring_work->matrix);
    ScaleMatrix(&catastrophe_ring_work->matrix, &catastrophe_ring_work->scale);
    SetRotMatrix(&catastrophe_ring_work->matrix);
    SetTransMatrix(&catastrophe_ring_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&catastrophe_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_catastro 801B2ECC DrawCatastropheStreak
 * WHAT IT DOES: Draws one streak that runs along the beam.
 * HOW: A line in the beam's own space. For three frames its far end moves out from the start, then the near end follows for three frames.
 * Entry: nothing; the running task holds the start in place and the end in step. Exit: the packet pointer moves on.
 */
void DrawCatastropheStreak(void)
{
    MovingEffectTask *task;
    LINE_F2 *packet;
    s32 part;
    s32 n;

    task = &effect_tasks[current_effect_task];
    n = task->frame;
    if (n < 3) {
        part = (n << 12) / 3;
        beam_streak_work->ends[0].vx = task->place.vx;
        beam_streak_work->ends[0].vy = task->place.vy;
        beam_streak_work->ends[0].vz = task->place.vz;
        beam_streak_work->ends[1].vx = task->place.vx + ((task->step.vx - task->place.vx) * part >> 12);
        beam_streak_work->ends[1].vy = task->place.vy + ((task->step.vy - task->place.vy) * part >> 12);
        beam_streak_work->ends[1].vz = task->place.vz + ((task->step.vz - task->place.vz) * part >> 12);
    } else {
        n -= 3;
        if (n < 3) {
            part = 0x1000 - (n << 12) / 3;
            beam_streak_work->ends[0].vx = task->place.vx + ((task->step.vx - task->place.vx) * part >> 12);
            beam_streak_work->ends[0].vy = task->place.vy + ((task->step.vy - task->place.vy) * part >> 12);
            beam_streak_work->ends[0].vz = task->place.vz + ((task->step.vz - task->place.vz) * part >> 12);
            beam_streak_work->ends[1].vx = task->step.vx;
            beam_streak_work->ends[1].vy = task->step.vy;
            beam_streak_work->ends[1].vz = task->step.vz;
        } else {
            task->state = -1;
            return;
        }
    }
    packet = battle_packet_pointer;
    SetRotMatrix(&catastrophe_beam_screen);
    SetTransMatrix(&catastrophe_beam_screen);
    beam_streak_work->depth = RotTransPers3(&beam_streak_work->ends[0], &beam_streak_work->ends[1], &beam_streak_work->ends[1], (u32 *)&packet->x0, (u32 *)&packet->x1,
                                      (u32 *)&packet->x1, &beam_streak_work->cue, &beam_streak_work->flag);
    if (!(beam_streak_work->flag & TOO_FAR_OUT)) {
        packet->tag = 0x03000000;
        setColour0(packet, 0x40FFFFFF);
        AddPrim(&battle_frame->depths[beam_streak_work->depth >> 2], packet);
        battle_packet_pointer = packet + 1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_catastro 801B3184 SweepCatastropheBeam
 * WHAT IT DOES: Moves the end of the beam from target to target.
 * HOW: It begins at a random place near the first target. Each target gets the same number of frames. In the first part of them the end
 *      goes straight on to the target's middle; in the second part its way and speed are mixed with those to the next
 *      target. After the last target it goes straight on for good.
 * Entry: the end of the beam. Exit: 0; the end has moved on.
 */
s32 SweepCatastropheBeam(SVECTOR *end)
{
    SVECTOR middle;
    s32 oldPart;
    s32 newPart;

    if (!beam_sweep_begun) {
        while (!(catastrophe_targets & 1 << beam_next_target)) {
            beam_next_target++;
        }
        GetActorBonePosition(beam_next_target, battleModels[beam_next_target].centerPart, &middle);
        end->vx = middle.vx + (rand() % 2000 - 1000);
        end->vy = 0;
        end->vz = middle.vz + (rand() % 2000 - 1000);
        beam_sweep_frames = 0;
        beam_sweep_begun++;
    }
    if (!beam_sweep_frames) {
        beam_target = beam_next_target++;
        if (catastrophe_targets < 1 << beam_next_target) {
            beam_next_target = -1;
        } else {
            while (!(catastrophe_targets & 1 << beam_next_target)) {
                beam_next_target++;
            }
        }
        GetActorBonePosition(beam_target, battleModels[beam_target].centerPart, &middle);
        beam_sweep_way.vx = middle.vx - end->vx;
        beam_sweep_way.vy = 0;
        beam_sweep_way.vz = middle.vz - end->vz;
        beam_sweep_speed = SquareRoot0(VectorNormal(&beam_sweep_way, &beam_sweep_way)) / catastrophe_first_frames;
        beam_sweep_frames = catastrophe_target_frames;
    }
    if (beam_sweep_frames > catastrophe_second_frames) {
        end->vx += beam_sweep_way.vx * beam_sweep_speed >> 12;
        end->vz += beam_sweep_way.vz * beam_sweep_speed >> 12;
    } else if (beam_next_target != -1) {
        GetActorBonePosition(beam_next_target, battleModels[beam_next_target].centerPart, &middle);
        beam_sweep_next_way.vx = middle.vx - end->vx;
        beam_sweep_next_way.vy = 0;
        beam_sweep_next_way.vz = middle.vz - end->vz;
        beam_sweep_next_speed = SquareRoot0(VectorNormal(&beam_sweep_next_way, &beam_sweep_next_way)) / catastrophe_second_frames;
        oldPart = (beam_sweep_frames << 12) / catastrophe_second_frames;
        oldPart = EaseCatastropheMove(oldPart, EASE_BETWEEN_TARGETS);
        newPart = 0x1000 - oldPart;
        end->vx += (beam_sweep_way.vx * oldPart + beam_sweep_next_way.vx * newPart >> 12) * (beam_sweep_speed * oldPart + beam_sweep_next_speed * newPart >> 12) >> 12;
        end->vz += (beam_sweep_way.vz * oldPart + beam_sweep_next_way.vz * newPart >> 12) * (beam_sweep_speed * oldPart + beam_sweep_next_speed * newPart >> 12) >> 12;
    } else {
        end->vx += beam_sweep_way.vx * beam_sweep_speed >> 12;
        end->vz += beam_sweep_way.vz * beam_sweep_speed >> 12;
        beam_sweep_frames++;
    }
    beam_sweep_frames--;
    return 0;
}

/*
 * @routine m_catastro 801B36E4 DrawCatastropheBeam
 * WHAT IT DOES: Draws the beam and starts what goes with it.
 * HOW: For fifteen frames the beam grows wide before the gun, with a ring every five frames. For a hundred frames it then reaches from the
 *      gun to its end on the ground, which goes from target to target; each frame burns the ground there and starts three
 *      explosions and two flames round it. Five streaks start in each frame but the last ones.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void DrawCatastropheBeam(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 amount;                 /* an angle, or the length of a streak */
    s32 distance;
    s32 length;
    s32 n;
    s32 i;

    task = &effect_tasks[current_effect_task];
    n = task->frame;
    if (n < BEAM_GROW_FRAMES) {
        if (!battle_paused && !(task->frame % 5)) {
            StartEffectTask(DrawCatastropheRing);
        }
        CompMatrix(&actor_weapons[catastrophe_actor].matrix, &catastrophe_beam_matrix, &catastrophe_beam_screen);
        OrthonormalizeFromSecondColumn(&catastrophe_beam_screen);
        catastrophe_beam_scale.vx = n * BEAM_WIDTH / BEAM_GROW_FRAMES;
        ScaleMatrix(&catastrophe_beam_screen, &catastrophe_beam_scale);
    } else {
        n -= BEAM_GROW_FRAMES;
        if (n < 100) {
            if (!battle_paused) {
                SweepCatastropheBeam(&beam_end);
                BurnCatastropheGround(&beam_end);
                for (i = 0; i < 3; i++) {
                    started = &effect_tasks[StartEffectTask(DrawCatastropheExplosion)];
                    amount = (i << 12) / 3 + rand() % 0x555;
                    started->place.vx = beam_end.vx + (rsin(amount) * 1000 >> 12);
                    started->place.vy = 0;
                    started->place.vz = beam_end.vz + (rcos(amount) * 1000 >> 12);
                }
                for (i = 0; i < 2; i++) {
                    started = &effect_tasks[StartEffectTask(DrawCatastropheFlame)];
                    amount = i * 0x1000 / 2 + rand() % 0x800;
                    distance = rand() % 700 + 500;
                    started->place.vx = beam_end.vx + (rsin(amount) * distance >> 12);
                    started->place.vy = 0;
                    started->place.vz = beam_end.vz + (rcos(amount) * distance >> 12);
                    started->valueC = RANDOM_BETWEEN(0x4000, 0x6000);
                    started->step.vy = RANDOM_BETWEEN(50, 100);
                }
            }
            length = AimCatastropheBeam(&catastrophe_muzzle, &beam_end, &catastrophe_beam_world);
            catastrophe_beam_scale.vx = BEAM_WIDTH;
            catastrophe_beam_scale.vy = (length << 12) / BEAM_LENGTH;
            CompMatrix(&battle_camera_matrix, &catastrophe_beam_world, &catastrophe_beam_screen);
            OrthonormalizeFromSecondColumn(&catastrophe_beam_screen);
            ScaleMatrix(&catastrophe_beam_screen, &catastrophe_beam_scale);
        } else {
            task->state = -1;
            return;
        }
    }
    SetRotMatrix(&catastrophe_beam_screen);
    SetTransMatrix(&catastrophe_beam_screen);
    battle_packet_pointer = DrawEffectModel(&catastrophe_beam_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame < BEAM_FRAMES - 6) {
            for (i = 0; i < 5; i++) {
                started = &effect_tasks[StartEffectTask(DrawCatastropheStreak)];
                started->place.vx = started->step.vx = RANDOM_BETWEEN(-1500, 1500);
                amount = RANDOM_BETWEEN(500, 2000);
                started->step.vy = (started->place.vy = RANDOM_BETWEEN(1000, BEAM_LENGTH - amount)) + amount;
                started->place.vz = started->step.vz = 0;
            }
        }
    }
}
