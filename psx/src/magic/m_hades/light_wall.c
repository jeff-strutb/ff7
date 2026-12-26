/* The round wall of light that shoots up round the summon Hades. */
#include "hades.h"

#define WALL_RADIUS 3000
#define WALL_TRAIL 31

extern CVECTOR wall_far_colour;
extern CVECTOR wall_base_colour;
extern Shade wall_colour_start;
extern Shade wall_colour_end;

/*
 * @routine m_hades 801B7594 RunHadesLightWall
 * WHAT IT DOES: A task that draws the wall of light, which shoots up, turns all white and goes out.
 * HOW: The trail gets four points, in the frames 0, 2, 3 and 4, and the wall stands on them, one storey between two. Then the
 *      upper colour goes to the lower one in eight frames, stays there for six, and both go to black in ten.
 * Entry: nothing; the running task holds the place, the height of a storey (stepD) and the trail (valueE). Exit: the task
 *        ends after 29 frames.
 */
void RunHadesLightWall(void)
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
    s32 frame;
    s32 amount;

    work = FAST_WORK;
    task = RUNNING_TASK;
    trail = &trails[task->valueE];
    points = trail_points[task->valueE];
    if (!battle_paused) {
        if (task->frame == 0 || (task->frame >= 2 && task->frame <= 4)) {
            points[trail->next] = task->place;
            AddHadesTrailPoint(trail, &points[trail->next]);
        }
    }
    if (!task->frame) {
        task->frame++;
        return;
    }
    work->outer.end.word = wall_colour_end.word;
    work->outer.start.word = work->outer.now.word = wall_colour_start.word;
    from = trail->first;
    pieces = trail->count - 1;
    work->corners[2] = *trail->points[from];
    PlaceHadesWallRing(work, &work->corners[2], WALL_SIDES, WALL_RADIUS);
    SetRotMatrix(&summon_view);
    SetTransMatrix(&ground_view);
    ProjectHadesWallRing(work, WALL_SIDES);
    for (piece = 1; piece <= pieces; piece++) {
        if (from >= trail->size) {
            from = 0;
        }
        to = from + 1;
        if (to >= trail->size) {
            to = 0;
        }
        work->lastDepth = work->depth;
        work->outer.last = work->outer.now;
        work->corners[2] = *trail->points[to];
        for (i = 0; i < WALL_SIDES; i++) {
            wall_screen_last[i] = wall_screen_now[i];
            wall_points[i].y = work->corners[2].vy;
        }
        ProjectHadesWallRing(work, WALL_SIDES);
        DrawHadesWallPiece(work, piece, pieces, WALL_SIDES);
        from++;
    }
    if (!battle_paused) {
        frame = task->frame;
        if (frame >= 2) {
            if ((frame -= 2) < 3) {
                task->place.vy += task->stepD;
            } else if ((frame -= 3) < 8) {
                amount = (frame + 1) * 512;
                if (amount > 0x1000) {
                    amount = 0x1000;
                }
                SetFarColor(wall_far_colour.r, wall_far_colour.g, wall_far_colour.b);
                DpqColor(&wall_base_colour, amount, &wall_colour_end.part);
            } else if ((frame -= 8) < 6) {
                wall_base_colour = wall_far_colour;
            } else if ((frame -= 6) < 10) {
                amount = frame * 409;
                SetFarColor(0, 0, 0);
                DpqColor(&wall_far_colour, amount, &wall_colour_start.part);
                DpqColor(&wall_base_colour, amount, &wall_colour_end.part);
            } else {
                task->state = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B79A4 StartHadesLightWall
 * WHAT IT DOES: A task that starts the wall of light after eight frames.
 * HOW: The wall takes the last trail, with room for five points.
 * Entry: nothing; the running task. Exit: the task ends with that start.
 */
void StartHadesLightWall(void)
{
    ShownEffectTask *task;
    ShownEffectTask *wall;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 8) {
            wall = START_TASK(RunHadesLightWall);
            wall->stepD = -3400;
            wall->place.vx = wall->place.vz = 0;
            wall->place.vy = 0;
            wall->valueE = WALL_TRAIL;
            trails[WALL_TRAIL].size = 5;
            trails[WALL_TRAIL].count = 0;
            trails[WALL_TRAIL].first = 0;
            trails[WALL_TRAIL].next = 0;
            task->state = -1;
        }
        task->frame++;
    }
}
