/* The shafts of light that shoot up round the summon Hades. */
#include "hades.h"

#define MOST_SHAFTS 31
#define SHAFT_POINTS 14
#define LAST_START 18

extern u32 shaft_colour_start;
extern u32 shaft_colour_end;

/*
 * @routine m_hades 801B6D74 RunHadesLightShaft
 * WHAT IT DOES: A task that draws a shaft of light which stands on the ground, gets broader and thinner again.
 * HOW: The first frame puts the whole trail in place, straight up at a distance from the middle. After that only the width changes.
 *      Pausing does not hold back the end.
 * Entry: nothing; the running task holds place, angle (stepY), width (valueC) with its step (stepC), distance (valueD),
 *        height of a piece (stepD), trail (valueE) and frames (valueF). Exit: the task ends one frame early and counts itself off.
 */
void RunHadesLightShaft(void)
{
    ShownEffectTask *task;
    HadesTrail *trail;
    SVECTOR *points;
    HadesWork *work;
    s32 from;
    s32 to;
    s32 piece;
    s32 pieces;
    s32 i;

    work = FAST_WORK;
    task = RUNNING_TASK;
    trail = &trails[task->valueE];
    points = trail_points[task->valueE];
    work->turn.vx = 0;
    work->turn.vy = task->stepY;
    work->turn.vz = 0;
    RotMatrix(&work->turn, &work->matrix);
    if (!task->frame) {
        work->corners[0].vx = 0;
        work->corners[0].vy = 0;
        work->corners[0].vz = -task->valueD;
        ApplyMatrixSV(&work->matrix, &work->corners[0], &work->corners[0]);
        work->corners[0].vx += task->place.vx;
        work->corners[0].vy += task->place.vy;
        work->corners[0].vz += task->place.vz;
        for (i = 0; i < trail->size - 1; i++) {
            points[trail->next].vx = work->corners[0].vx;
            points[trail->next].vy = work->corners[0].vy;
            points[trail->next].vz = work->corners[0].vz;
            AddHadesTrailPoint(trail, &points[trail->next]);
            work->corners[0].vy += task->stepD;
        }
    }
    work->corners[0].vx = -(task->valueC >> 1);
    work->corners[0].vy = 0;
    work->corners[0].vz = 0;
    work->corners[1].vx = task->valueC >> 1;
    work->corners[1].vy = 0;
    work->corners[1].vz = 0;
    ApplyMatrixSV(&work->matrix, &work->corners[0], &work->corners[0]);
    ApplyMatrixSV(&work->matrix, &work->corners[1], &work->corners[1]);
    SetRotMatrix(&summon_view);
    SetTransMatrix(&ground_view);
    work->outer.end.word = shaft_colour_end;
    work->outer.start.word = work->outer.now.word = shaft_colour_start;
    from = trail->first;
    pieces = trail->count - 1;
    work->corners[2] = *trail->points[from];
    work->edge[0].vx = work->corners[2].vx + work->corners[0].vx;
    work->edge[0].vy = work->corners[2].vy + work->corners[0].vy;
    work->edge[0].vz = work->corners[2].vz + work->corners[0].vz;
    work->edge[1].vx = work->corners[2].vx + work->corners[1].vx;
    work->edge[1].vy = work->corners[2].vy + work->corners[1].vy;
    work->edge[1].vz = work->corners[2].vz + work->corners[1].vz;
    ProjectHadesRibbonEdge(work, &work->edge[0], &work->edge[1], &work->edge[0]);
    for (piece = 1; piece <= pieces; piece++) {
        if (from >= trail->size) {
            from = 0;
        }
        to = from + 1;
        if (to >= trail->size) {
            to = 0;
        }
        work->lastScreen[0] = work->screen[0];
        work->lastScreen[1] = work->screen[1];
        work->lastDepth = work->depth;
        work->outer.last = work->outer.now;
        work->corners[2] = *trail->points[to];
        work->edge[0].vx = work->corners[2].vx + work->corners[0].vx;
        work->edge[0].vy = work->corners[2].vy + work->corners[0].vy;
        work->edge[0].vz = work->corners[2].vz + work->corners[0].vz;
        work->edge[1].vx = work->corners[2].vx + work->corners[1].vx;
        work->edge[1].vy = work->corners[2].vy + work->corners[1].vy;
        work->edge[1].vz = work->corners[2].vz + work->corners[1].vz;
        ProjectHadesRibbonEdge(work, &work->edge[0], &work->edge[1], &work->edge[0]);
        DrawHadesShaftPiece(work, piece, pieces);
        from++;
    }
    if (task->frame >= task->valueF - 1) {
        task->state = -1;
        shafts_started--;
    }
    if (!battle_paused) {
        if (task->frame < task->valueF / 2) {
            task->valueC += task->stepC;
        } else {
            task->valueC -= task->stepC;
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B7270 StartHadesLightShafts
 * WHAT IT DOES: A task that starts shafts of light all round, more and more of them.
 * HOW: From frame 2 to 18 it starts one to five in a frame, as long as fewer than 31 are there. Angle, width, distance,
 *      height and time come by chance.
 * Entry: nothing; the running task counts in valueF. Exit: the task ends after its last start.
 */
void StartHadesLightShafts(void)
{
    ShownEffectTask *task;
    ShownEffectTask *shaft;
    s32 width;                  /* at first what is left of the frame divided by 3 */
    s32 count;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (!task->frame) {
            task->valueF = 1;
        }
        if (task->frame >= 2 && task->frame <= LAST_START) {
            count = task->valueF;
            width = task->frame % 3;
            if (!width) {
                task->valueF++;
            }
            if (count > 5) {
                count = 5;
            }
            for (i = 0; i < count; i++) {
                if (shafts_started >= MOST_SHAFTS) {
                    break;
                }
                shaft = START_TASK(RunHadesLightShaft);
                shaft->place.vx = shaft->place.vz = 0;
                shaft->place.vy = 0;
                shaft->stepY = rand() % 2048 + shafts_started * 300;
                width = rand() % 370 + 130 + task->frame;
                shaft->valueC = shaft->stepC = width / 2;
                shaft->valueD = rand() % 1250 + 1550;
                shaft->stepD = -(rand() % 250 + 250);
                shaft->valueE = shafts_started;
                shaft->valueF = rand() % 4 + 4;
                trails[shafts_started].next = trails[shafts_started].first = trails[shafts_started].count = 0;
                trails[shafts_started].size = SHAFT_POINTS;
                shafts_started++;
            }
        }
        if (task->frame >= LAST_START) {
            task->state = -1;
        }
        task->frame++;
    }
}
