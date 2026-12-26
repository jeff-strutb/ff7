/* Somersault: Tifa turns over in the air and her foot hits the target. */
#include "tifa.h"

extern void DrawSomersaultTrailTask(void);

/*
 * @routine m_tifa 801B416C DrawSomersaultTrailTask
 * WHAT IT DOES: Draws the trail of Tifa's foot in the somersault.
 * HOW: Until the frame in stepD the way from her body to the foot gives a point 600 away for the middle line and one 300 away for each of
 *      the sides; the points in between are filled in. From then on the oldest point goes in each frame, and with the last one the task
 *      ends. The frame it was made in draws nothing.
 * Entry: nothing; the running task has the first of its three lines in valueD. Exit: the packet pointer moves on.
 */
void DrawSomersaultTrailTask(void)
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
    if (!battle_paused && task->frame < task->stepD) {
        work->offset.vx = 0;
        work->offset.vy = 0;
        work->offset.vz = 0;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_BODY], &work->offset, &work->middle);
        work->offset.vx = 0;
        work->offset.vy = 0;
        work->offset.vz = 0;
        GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_OTHER_FOOT], &work->offset, &work->foot);
        way.vx = work->foot.vx - work->middle.vx;
        way.vy = work->foot.vy - work->middle.vy;
        way.vz = work->foot.vz - work->middle.vz;
        VectorNormal(&way, &way);
        work->point.vx = work->middle.vx + (way.vx * 600 >> 12);
        work->point.vy = work->middle.vy + (way.vy * 600 >> 12);
        work->point.vz = work->middle.vz + (way.vz * 600 >> 12);
        SomersaultTrailPointAdd(middle, middlePoints, &work->point, &work->middle, 192);
        work->point.vx = work->middle.vx + (way.vx * 300 >> 12);
        work->point.vy = work->middle.vy + (way.vy * 300 >> 12);
        work->point.vz = work->middle.vz + (way.vz * 300 >> 12);
        SomersaultTrailPointAdd(side, sidePoints, &work->point, &work->middle, 192);
        work->point.vx = work->middle.vx + (way.vx * 300 >> 12);
        work->point.vy = work->middle.vy + (way.vy * 300 >> 12);
        work->point.vz = work->middle.vz + (way.vz * 300 >> 12);
        SomersaultTrailPointAdd(otherSide, otherSidePoints, &work->point, &work->middle, 192);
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
 * @routine m_tifa 801B4798 DirectSomersaultTask
 * WHAT IT DOES: The timetable of the somersault.
 * HOW: The trail starts at frame 11. At 12 the picture of a hit, its sounds and the sparks start at the middle of the target, not higher
 *      than the foot. Frames 12 and 13 send out eight rays each into random ways, with a side way at a right angle to each. The target is
 *      hit at 13; at 14 comes the flash, and dust rises. The task ends at frame 28.
 * Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
 */
void DirectSomersaultTask(void)
{
    SVECTOR spare;              /* not used */
    VECTOR way;
    VECTOR across;
    MATRIX turn;
    MovingEffectTask *task;
    MovingEffectTask *made;
    MovingEffectTask *ray;
    TrailWork *work;
    s32 pan;
    s32 amount;
    s32 i;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        work = (TrailWork *)FAST_RAM;
        if (task->frame == 12) {
            GetActorBonePosition(task->valueC, FIGHTERS[task->valueC].centerPart, &task->place);
            made = &effect_tasks[StartEffectTask(HitPictureTask)];
            work->offset.vx = 0;
            work->offset.vy = 0;
            work->offset.vz = 0;
            GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_OTHER_FOOT], &work->offset, &work->point);
            if (task->place.vy < work->point.vy) {
                task->place.vy = work->point.vy;
            }
            made->place = task->place;
            made->place.vx += rand() % 100 - 50;
            made->place.vy += rand() % 100 - 50;
            made->place.vz += rand() % 100 - 50;
            i = 0x1400;
            amount = rand() % 0x800 + 0x1000;
            made->step.vx = i * amount >> 12;
            made->valueD = 1;
            PlayEffectSound(33, GetSoundPan(&task->place), 293, 231);
            if (task->frame == 12) {
                made = &effect_tasks[StartEffectTask(TifaSparkBurstTask)];
                made->place = task->place;
                made->step.vx = 50;
                made->step.vy = 140;
                made->step.vz = 3;
                made->step.pad = 20;
                made->valueD = 8;
                made->stepD = 5;
                for (i = 0; i < SPARKS; i++) {
                    hit_sparks[i].inUse = 0;
                }
            }
        }
        if (task->frame >= 12 && task->frame <= 13) {
            rays_middle = task->place;
            for (i = 0; i < 8; i++) {
                made = &effect_tasks[StartEffectTask(DrawTifaRayTask)];
                made->target = 3;
                made->otherActor = 0;
                way.vx = rand() % 0x1000 - 0x800;
                way.vy = rand() % 0x1000 - 0x800;
                way.vz = rand() % 0x1000 - 0x800;
                VectorNormal(&way, &way);
                made->place.vx = way.vx;
                made->place.vy = way.vy;
                made->place.vz = way.vz;
                made->place.pad = rand() % 32 + 16;
                made->valueC = made->stepC = rand() % 100 + 400;
                made->valueD = made->stepD = rand() % 200 + 900;
                across.vx = -way.vy - way.vz;
                across.vy = way.vx - way.vz;
                across.vz = way.vx + way.vy;
                VectorNormal(&across, &across);
                amount = rand() % 0x1000;
                BuildAxisAngleMatrix(amount, &turn, &way);
                ApplyMatrixLV(&turn, &across, &across);
                made->step.vx = across.vx;
                made->step.vy = across.vy;
                made->step.vz = across.vz;
            }
        }
        if (task->frame == 14) {
            made = &effect_tasks[StartEffectTask(HitFlashTask)];
            made->place = task->place;
            made->step.vx = 0x1000;
        }
        if (task->frame == 11) {
            made = &effect_tasks[StartEffectTask(DrawSomersaultTrailTask)];
            made->stepD = 6;
            made->valueD = trail_next_line;
            START_TRAIL_LINE(10);
            START_TRAIL_LINE(10);
            START_TRAIL_LINE(10);
        }
        if (task->frame == 14) {
            StartFootDust(tifa_actor);
        }
        if (task->frame == 13) {
            ShowTargetHit(task->valueC);
        }
        if (task->frame >= 28) {
            task->state = -1;
        }
        task->frame++;
    }
}
