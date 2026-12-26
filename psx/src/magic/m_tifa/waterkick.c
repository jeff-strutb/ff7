/* Waterkick: a kick that goes round low over the ground, with water that splashes. */
#include "tifa.h"

extern s32 tifa_targets;

extern s32 GetTargetsSoundPan(s32 targets);
extern void DrawWaterkickTrailTask(void);

/*
 * @routine m_tifa 801B4F70 DrawWaterkickTrailTask
 * WHAT IT DOES: Draws the trail of Tifa's foot in the water kick.
 * HOW: The foot goes round her other foot, both taken at the height of the ground. The point for the middle line lies 300 beyond the
 *      foot, those of the sides at the foot, 60 and 10 above the ground; the points in between are filled in. From the
 *      frame in stepD on five points go in each frame. The task ends with the last one, at the latest at frame 12. The frame it was made
 *      in draws nothing.
 * Entry: nothing; the running task has the first of its three lines in valueD. Exit: the packet pointer moves on.
 */
void DrawWaterkickTrailTask(void)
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
    VECTOR way;

    task = &effect_tasks[current_effect_task];
    work = (TrailWork *)FAST_RAM;
    middle = &trail_lines[task->valueD];
    side = &trail_lines[task->valueD + 1];
    otherSide = &trail_lines[task->valueD + 2];
    middlePoints = trail_line_points[task->valueD];
    sidePoints = trail_line_points[task->valueD + 1];
    otherSidePoints = trail_line_points[task->valueD + 2];
    if (!battle_paused) {
        work->offset.vx = 0;
        work->offset.vy = 0;
        work->offset.vz = 0;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_ONE_FOOT], &work->offset, &work->middle);
        work->middle.vy = 0;
        work->offset.vx = 0;
        work->offset.vy = 0;
        work->offset.vz = 0;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_OTHER_FOOT], &work->offset, &work->foot);
        way.vx = work->foot.vx - work->middle.vx;
        way.vy = 0;
        way.vz = work->foot.vz - work->middle.vz;
        VectorNormal(&way, &way);
        work->foot.vx += way.vx * 300 >> 12;
        work->foot.vz += way.vz * 300 >> 12;
        WaterkickTrailPointAdd(middle, middlePoints, &work->foot, &work->middle, 128);
        work->offset.vx = 0;
        work->offset.vy = 0;
        work->offset.vz = 0;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_OTHER_FOOT], &work->offset, &work->foot);
        work->foot.vy = -60;
        WaterkickTrailPointAdd(side, sidePoints, &work->foot, &work->middle, 128);
        work->foot.vy = -10;
        WaterkickTrailPointAdd(otherSide, otherSidePoints, &work->foot, &work->middle, 128);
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
        if (task->frame >= 12) {
            task->state = -1;
        }
        if (!battle_paused) {
            if (task->frame >= task->stepD) {
                for (at = 0; at < 5; at++) {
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
                        break;
                    }
                }
            }
            task->frame++;
        }
    }
}

/*
 * @routine m_tifa 801B54E8 DirectWaterkickTask
 * WHAT IT DOES: The timetable of the water kick.
 * HOW: The trail and its sound start at frame 0. At 5 the place of the hit is taken, 320 above the foot, and the sparks start. At 6 come the
 *      picture of the hit, six to nine splashes round it, the sound, a ring of light and the hit on the target; at 8 a second, smaller
 *      ring. The task ends at frame 16.
 * Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
 */
void DirectWaterkickTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    TrailWork *work;
    s32 size;
    s32 splashSize;
    s32 amount;
    s32 i;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        work = (TrailWork *)FAST_RAM;
        if (task->frame == 6) {
            made = &effect_tasks[StartEffectTask(HitPictureTask)];
            made->place = task->place;
            made->place.vx += rand() % 100 - 50;
            made->place.vy += rand() % 100 - 50;
            made->place.vz += rand() % 100 - 50;
            i = 0x1400;
            amount = rand() % 0x800 + 0x1100;
            made->step.vx = i * amount >> 12;
            made->valueD = 1;
            amount = rand() % 4 + 6;
            for (i = 0; i < amount; i++) {
                made = &effect_tasks[StartEffectTask(SplashPictureTask)];
                made->place = task->place;
                made->place.vx += rand() % 700 - 350;
                made->place.vy += rand() % 700 - 350;
                made->place.vz += rand() % 700 - 350;
                size = 0xDC0;
                splashSize = rand() % 0x500 + 0xA00;
                made->step.vx = size * splashSize >> 12;
                made->valueD = 1;
            }
            PlayEffectSound(32, GetSoundPan(&task->place), 293);
        }
        if (task->frame == 5) {
            work->offset.vx = 0;
            work->offset.vy = 200;
            work->offset.vz = 0;
            GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_OTHER_FOOT], &work->offset, &rays_middle);
            GetActorBonePosition(task->valueC, FIGHTERS[task->valueC].centerPart, &task->place);
            task->place.vy = rays_middle.vy - 320;
            made = &effect_tasks[StartEffectTask(TifaSparkBurstTask)];
            made->place = task->place;
            made->step.vx = 50;
            made->step.vy = 270;
            made->step.vz = 3;
            made->step.pad = 20;
            made->valueD = 10;
            made->stepD = 6;
            for (i = 0; i < SPARKS; i++) {
                hit_sparks[i].inUse = 0;
            }
        }
        if (task->frame == 6) {
            made = &effect_tasks[StartEffectTask(DrawWaterkickRingTask)];
            made->place = task->place;
            made->step.vx = made->step.vy = 2933;
            made->valueD = 9;
            made->stepD = 5;
        }
        if (task->frame == 8) {
            made = &effect_tasks[StartEffectTask(DrawWaterkickRingTask)];
            made->place = task->place;
            made->step.vx = made->step.vy = 2200;
            made->valueD = 7;
            made->stepD = 3;
        }
        if (!task->frame) {
            made = &effect_tasks[StartEffectTask(DrawWaterkickTrailTask)];
            made->stepD = 7;
            made->valueD = trail_next_line;
            START_TRAIL_LINE(20);
            START_TRAIL_LINE(20);
            START_TRAIL_LINE(20);
            PlayEffectSound(32, GetTargetsSoundPan(tifa_targets), 231);
        }
        if (task->frame == 6) {
            ShowTargetHit(task->valueC);
        }
        if (task->frame >= 16) {
            task->state = -1;
        }
        task->frame++;
    }
}
