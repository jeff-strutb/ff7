/* Beat Rush: a quick row of blows, with trails behind Tifa's hand. */
#include "tifa.h"

extern void DrawBeatRushTrailTask(void);

/*
 * @routine m_tifa 801B36F4 DrawBeatRushTrailTask
 * WHAT IT DOES: Draws the trail of Tifa's hand in Beat Rush.
 * HOW: Until the frame in stepD each frame adds a point to the three lines, from places beside the hand. From then on the
 *      oldest point goes in each frame, and with the last one the task ends. The frame it was made in draws nothing.
 * Entry: nothing; the running task has the first of its three lines in valueD. Exit: the packet pointer moves on.
 */
void DrawBeatRushTrailTask(void)
{
    MovingEffectTask *task;
    TrailWork *work;
    TrailRing *middle;
    TrailRing *side;
    TrailRing *otherSide;
    SVECTOR *middlePoints;
    SVECTOR *sidePoints;
    SVECTOR *otherSidePoints;
    s32 at;
    s32 next;
    s32 step;
    s32 steps;

    task = &effect_tasks[current_effect_task];
    work = (TrailWork *)FAST_RAM;
    middle = &trail_lines[task->valueD];
    side = &trail_lines[task->valueD + 1];
    otherSide = &trail_lines[task->valueD + 2];
    middlePoints = trail_line_points[task->valueD];
    sidePoints = trail_line_points[task->valueD + 1];
    otherSidePoints = trail_line_points[task->valueD + 2];
    if (!battle_paused && task->frame < task->stepD) {
        work->offset.vx = -170;
        work->offset.vy = 0;
        work->offset.vz = -80;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_HAND], &work->offset, &middlePoints[middle->head]);
        AddTifaTrailRecordPoint(middle, &middlePoints[middle->head]);
        work->offset.vx = -110;
        work->offset.vy = -120;
        work->offset.vz = -80;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_HAND], &work->offset, &sidePoints[side->head]);
        AddTifaTrailRecordPoint(side, &sidePoints[side->head]);
        work->offset.vx = -110;
        work->offset.vy = 120;
        work->offset.vz = -80;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_HAND], &work->offset, &otherSidePoints[otherSide->head]);
        AddTifaTrailRecordPoint(otherSide, &otherSidePoints[otherSide->head]);
    }
    if (!task->frame) {
        task->frame++;
    } else {
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        work->edgeFarColour = 0x201010;
        work->edgeColour = work->edgeBlended = 0x60000;
        work->middleFarColour = 0x785858;
        work->middleColour = work->middleBlended = 0x280202;
        at = middle->first;
        steps = middle->count - 1;
        TransformBeatRushPoints(work, side->points[at], otherSide->points[at], middle->points[at]);
        for (step = 1; step <= steps; at++, step++) {
            if (at >= middle->capacity) {
                at = 0;
            }
            next = at + 1;
            if (next >= middle->capacity) {
                next = 0;
            }
            work->lastScreen[0] = work->screen[0];
            work->lastScreen[1] = work->screen[1];
            work->lastScreen[2] = work->screen[2];
            work->lastDepth = work->depth;
            work->lastEdgeBlended = work->edgeBlended;
            work->lastMiddleBlended = work->middleBlended;
            TransformBeatRushPoints(work, side->points[next], otherSide->points[next], middle->points[next]);
            DrawBeatRushTrailStep(work, step, steps);
        }
        if (!battle_paused) {
            if (task->frame >= task->stepD) {
                middle->first++;
                side->first++;
                otherSide->first++;
                middle->count--;
                side->count--;
                otherSide->count--;
                if (middle->first >= middle->capacity) {
                    middle->first = side->first = otherSide->first = 0;
                }
                if (!middle->count) {
                    task->state = -1;
                }
            }
            task->frame++;
        }
    }
}

/*
 * @routine m_tifa 801B3B84 DirectBeatRushTask
 * WHAT IT DOES: The timetable of Beat Rush.
 * HOW: Trails start at frames 1 and 7. At frames 5, 9 and 12 the picture of a hit shows near the hand with a sound, the last one
 *      larger. Dust rises at 5 and 12, and at 12 the target is hit. The task ends at frame 20.
 * Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
 */
void DirectBeatRushTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    TrailWork *work;
    s32 size;
    s32 amount;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        work = (TrailWork *)FAST_RAM;
        if (task->frame == 5 || task->frame == 9 || task->frame == 12) {
            made = &effect_tasks[StartEffectTask(HitPictureTask)];
            work->offset.vx = 0;
            work->offset.vy = 0;
            work->offset.vz = -300;
            GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_HAND], &work->offset, &made->place);
            made->place.vx += rand() % 100 - 50;
            made->place.vy += rand() % 100 - 50;
            made->place.vz += rand() % 100 - 50;
            size = 0x1400;
            if (task->frame == 12) {
                amount = rand() % 0x600 + 0x1000;
            } else {
                amount = rand() % 0x800 + 0xA00;
            }
            made->step.vx = size * amount >> 12;
            made->valueD = 2;
            PlayEffectSound(32, GetSoundPan(&made->place), 347);
        }
        if (task->frame == 1) {
            made = &effect_tasks[StartEffectTask(DrawBeatRushTrailTask)];
            made->stepD = 4;
            made->valueD = trail_next_line;
            START_TRAIL_LINE(5);
            START_TRAIL_LINE(5);
            START_TRAIL_LINE(5);
        }
        if (task->frame == 7) {
            made = &effect_tasks[StartEffectTask(DrawBeatRushTrailTask)];
            made->stepD = 6;
            made->valueD = trail_next_line;
            START_TRAIL_LINE(7);
            START_TRAIL_LINE(7);
            START_TRAIL_LINE(7);
        }
        if (task->frame == 5 || task->frame == 12) {
            StartFootDust(tifa_actor);
            if (task->frame == 12) {
                ShowTargetHit(task->valueC);
            }
        }
        if (task->frame >= 20) {
            task->state = -1;
        }
        task->frame++;
    }
}
