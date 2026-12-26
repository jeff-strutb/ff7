/* The sparks that burst from a hit, and the rays of light that shoot out of it. */
#include "tifa.h"

/*
 * @routine m_tifa 801B2F08 TifaSparkBurstTask
 * WHAT IT DOES: Draws all sparks there are and sends out new ones from a hit.
 * HOW: A spark is a disc of light. It flies straight on, gets smaller, faster and faster, and ends at the age in stepD. In its first
 *      frames, step.vz of them, the task sends out step.pad sparks in each, into random ways. A spark has step.vy to one and a half times
 *      that as speed; its size and its shade are random too. Without a free place no more are sent.
 * Entry: nothing; the running task has the place, the size in step.vx, and its own last frame in valueD. Exit: the packet
 *        pointer moves on.
 */
void TifaSparkBurstTask(void)
{
    MovingEffectTask *task;
    SparkWork *work;
    MATRIX *matrix;
    s32 size;
    s32 free;
    s32 amount;
    s32 i;

    task = &effect_tasks[current_effect_task];
    work = (SparkWork *)FAST_RAM;
    work->colour = 0x523020;
    work->edgeColour = 0x100402;
    for (i = 0; i < SPARKS; i++) {
        if (hit_sparks[i].inUse) {
            matrix = PlaceScaledBillboard(&hit_sparks[i].place, hit_sparks[i].size, -(hit_sparks[i].size >> 3));
            amount = hit_sparks[i].colour + work->colour;
            if (matrix->t[2] > 0) {
                DrawTifaDisc((DiscWork *)work, CIRCLE_POINTS, amount, work->edgeColour);
            }
            if (!battle_paused) {
                hit_sparks[i].place.vx += hit_sparks[i].stepX;
                hit_sparks[i].place.vy += hit_sparks[i].stepY;
                hit_sparks[i].place.vz += hit_sparks[i].stepZ;
                hit_sparks[i].size -= hit_sparks[i].frame << 1;
                if (hit_sparks[i].frame >= task->stepD) {
                    hit_sparks[i].inUse = 0;
                }
                hit_sparks[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= task->valueD) {
            task->state = -1;
        }
        if (task->frame < task->step.vz) {
            size = task->step.vx * 0x1000 / 256;
            for (i = 0; i < task->step.pad; i++) {
                for (free = 0; free < SPARKS; free++) {
                    if (!hit_sparks[free].inUse) {
                        break;
                    }
                }
                if (free >= SPARKS) {
                    break;
                }
                hit_sparks[free].inUse = 1;
                hit_sparks[free].frame = 0;
                hit_sparks[free].place = task->place;
                work->way.vx = rand() % 0x1000 - 0x800;
                work->way.vy = rand() % 0x1000 - 0x800;
                work->way.vz = rand() % 0x1000 - 0x800;
                VectorNormal(&work->way, &work->way);
                amount = task->step.vy + rand() % (task->step.vy >> 1);
                hit_sparks[free].stepX = amount * work->way.vx >> 12;
                hit_sparks[free].stepY = amount * work->way.vy >> 12;
                hit_sparks[free].stepZ = amount * work->way.vz >> 12;
                hit_sparks[free].colour = rand() % 48;
                amount = rand() % 0x800 + 0xA00;
                hit_sparks[free].size = size * amount >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B3354 DrawTifaRayTask
 * WHAT IT DOES: Draws one ray of light and turns it on.
 * HOW: A half clear triangle that begins at the middle of the rays: its point is valueD away from there along the task's place,
 *      its width valueC along the task's step. The width grows in the first half of its life and shrinks in the second, the length
 *      always grows. In each frame the width turns round the ray by a random angle, and with otherActor set the ray itself
 *      also bends that way, by place.pad.
 * Entry: nothing; the running task is the ray, its last frame is in target. Exit: the packet pointer moves on.
 */
void DrawTifaRayTask(void)
{
    MovingEffectTask *task;
    POLY_G3 *packet;
    SVECTOR tip;
    SVECTOR side;
    VECTOR axis;
    MATRIX turn;
    s32 cue;
    s32 flag;
    s32 depth;
    s32 length;

    task = &effect_tasks[current_effect_task];
    length = task->valueD;
    tip.vx = rays_middle.vx + (length * task->place.vx >> 12);
    tip.vy = rays_middle.vy + (length * task->place.vy >> 12);
    tip.vz = rays_middle.vz + (length * task->place.vz >> 12);
    length = task->valueC;
    side.vx = tip.vx + (length * task->step.vx >> 12);
    side.vy = tip.vy + (length * task->step.vy >> 12);
    side.vz = tip.vz + (length * task->step.vz >> 12);
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    packet = tifa_next_packet;
    depth = RotAverage3(&rays_middle, &tip, &side, &packet->x0, &packet->x1, &packet->x2, &cue, &flag);
    if (depth > 0) {
        setColour0(packet, 0xA08080);
        setColour1(packet, 0x40404);
        setColour2(packet, 0x40404);
        setlen(packet, 6);
        setcode(packet, 0x32);
        addPrim(&battle_frame->depths[depth >> 2], packet);
        packet++;
    }
    tifa_next_packet = packet;
    if (task->frame >= task->target) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < task->target >> 1) {
            task->valueC += task->stepC;
        } else {
            task->valueC -= task->stepC;
        }
        task->valueD += task->stepD;
        axis.vx = task->place.vx;
        axis.vy = task->place.vy;
        axis.vz = task->place.vz;
        BuildAxisAngleMatrix(rand() % 60 + 30, &turn, &axis);
        ApplyMatrixSV(&turn, &task->step, &task->step);
        if (task->otherActor) {
            length = task->place.pad;
            tip.vx += length * task->step.vx >> 12;
            tip.vy += length * task->step.vy >> 12;
            tip.vz += length * task->step.vz >> 12;
            tip.vx -= rays_middle.vx;
            tip.vy -= rays_middle.vy;
            tip.vz -= rays_middle.vz;
            VectorNormalSS(&tip, &task->place);
        }
        task->frame++;
    }
}
