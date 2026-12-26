/* The two bands of light that go round the place where the summon Hades comes. */
#include "hades.h"

#define BANDS 2
#define BAND_POINTS 44
#define BAND_RADIUS 3000
#define BAND_HEIGHT 1000

extern s32 band_angles[BANDS];
extern u32 band_outer_start;
extern u32 band_outer_end;
extern u32 band_inner_start;
extern u32 band_inner_end;
extern s32 band_starts[BANDS];

/*
 * @routine m_hades 801B4DFC RunHadesLightBand
 * WHAT IT DOES: A task that draws a band of light running round in a circle.
 * HOW: Its head goes on by 80 of 4096 in each frame and leaves a trail, along which the band stands upright. After 40 frames the
 *      band also gets shorter by two points in each frame. The first frame only sets the first point.
 * Entry: nothing; the running task holds the angle (stepY) and which band it is (valueE). Exit: the task ends after
 *        60 frames or when the band is shorter than three points.
 */
void RunHadesLightBand(void)
{
    ShownEffectTask *task;
    HadesTrail *trail;
    SVECTOR *points;
    HadesWork *work;
    s32 which;
    s32 i;                      /* a place in the trail, then a count */
    s32 to;
    s32 piece;
    s32 pieces;

    work = FAST_WORK;
    task = RUNNING_TASK;
    which = task->valueE;
    work->turn.vx = 0;
    work->turn.vy = band_angles[which] + task->stepY;
    work->turn.vz = 0;
    trail = &trails[which];
    points = trail_points[which];
    RotMatrix(&work->turn, &work->matrix);
    if (!battle_paused) {
        work->corners[0].vx = 0;
        work->corners[0].vy = 0;
        work->corners[0].vz = -BAND_RADIUS;
        ApplyMatrixSV(&work->matrix, &work->corners[0], &points[trail->next]);
        AddHadesTrailPoint(trail, &points[trail->next]);
    }
    if (!task->frame) {
        task->frame++;
        return;
    }
    SetRotMatrix(&summon_view);
    SetTransMatrix(&summon_view);
    work->outer.end.word = band_outer_end;
    work->outer.start.word = work->outer.now.word = band_outer_start;
    work->inner.end.word = band_inner_end;
    work->inner.start.word = work->inner.now.word = band_inner_start;
    i = trail->first;
    pieces = trail->count - 1;
    work->edge[0] = *trail->points[i];
    work->edge[1].vx = work->edge[0].vx;
    work->edge[1].vy = work->edge[0].vy - BAND_HEIGHT;
    work->edge[1].vz = work->edge[0].vz;
    ProjectHadesRibbonEdge(work, &work->edge[0], &work->edge[1], &work->edge[0]);
    for (piece = 1; piece <= pieces; piece++) {
        if (i >= trail->size) {
            i = 0;
        }
        to = i + 1;
        if (to >= trail->size) {
            to = 0;
        }
        work->lastScreen[0] = work->screen[0];
        work->lastScreen[1] = work->screen[1];
        work->lastDepth = work->depth;
        work->outer.last = work->outer.now;
        work->inner.last = work->inner.now;
        work->edge[0] = *trail->points[to];
        work->edge[1].vx = work->edge[0].vx;
        work->edge[1].vy = work->edge[0].vy - BAND_HEIGHT;
        work->edge[1].vz = work->edge[0].vz;
        ProjectHadesRibbonEdge(work, &work->edge[0], &work->edge[1], &work->edge[0]);
        DrawHadesBandPiece(work, piece, pieces);
        i++;
    }
    if (task->frame >= 60) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame >= 40) {
            for (i = 0; i < 2; i++) {
                trail->first++;
                if (trail->first >= trail->size) {
                    trail->first = 0;
                }
                trail->count--;
                if (trail->count < 3) {
                    task->state = -1;
                    break;
                }
            }
        }
        task->stepY += 80;
        task->frame++;
    }
}

/*
 * @routine m_hades 801B51F0 StartHadesLightBands
 * WHAT IT DOES: A task that starts the two bands of light, each at its own time.
 * HOW: Empties the band's trail and gives it room for 44 points.
 * Entry: nothing; the running task. Exit: the task ends with the start of the last band.
 */
void StartHadesLightBands(void)
{
    ShownEffectTask *task;
    ShownEffectTask *band;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        for (i = 0; i < BANDS; i++) {
            if (task->frame == band_starts[i]) {
                band = START_TASK(RunHadesLightBand);
                band->stepY = 0;
                band->valueE = i;
                trails[i].next = trails[i].first = trails[i].count = 0;
                trails[i].size = BAND_POINTS;
            }
        }
        if (task->frame >= band_starts[1]) {
            task->state = -1;
        }
        task->frame++;
    }
}
