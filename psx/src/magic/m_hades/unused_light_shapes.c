/* Earlier tasks of the summon Hades, each with one shape on its own. The program holds them, but nothing starts them. */
#include "hades.h"

#define GROUND_FRAMES 90
#define SHAPE_FRAMES 40
#define ROPE_WIDTH 100
#define STRIP_HALF_HEIGHT 180
#define SHAFT_HALF_WIDTH 300

extern s16 model_faces_read;

/*
 * @routine m_hades 801B3664 RunHadesGroundAlone
 * WHAT IT DOES: A task that lets the ground alone grow from its middle. Nothing is known to start it.
 * HOW: The limit grows by 64 in each frame. A matrix that nobody uses is made larger on the way.
 * Entry: nothing; the running task. Exit: the task ends after 90 frames.
 */
void RunHadesGroundAlone(void)
{
    SVECTOR turn;
    MATRIX unused;
    VECTOR scale;
    ShownEffectTask *task;
    HadesWork *work;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &ground_matrix);
    scale.vx = scale.vy = scale.vz = 0x1000;
    ScaleMatrix(&unused, &scale);
    work = FAST_WORK;
    work->model = ground_mesh;
    work->shift = 12;
    work->order = battle_frame->depths;
    work->packet = battle_packet_pointer;
    battle_packet_pointer = DrawHadesGround(work, (task->frame + 1) * 64);
    if (task->frame >= GROUND_FRAMES) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_hades 801B3768 RunHadesPillarAlone
 * WHAT IT DOES: A task that shows one pillar alone and lets it sink away. Nothing is known to start it.
 * HOW: For 16 frames the pillar moves by a step and its lower limit goes up by the same.
 * Entry: nothing; the running task holds place, limit (valueD) and step (stepD). Exit: the task ends after 40 frames.
 */
void RunHadesPillarAlone(void)
{
    SVECTOR turn;
    MATRIX view;
    VECTOR scale;
    ShownEffectTask *task;
    HadesWork *work;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &view);
    view.t[0] = task->place.vx;
    view.t[1] = task->place.vy;
    view.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = 0x1000;
    ScaleMatrix(&view, &scale);
    CompMatrix(&battle_camera_matrix, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    work = FAST_WORK;
    work->model = pillar_mesh;
    work->shift = 12;
    work->order = battle_frame->depths;
    work->packet = battle_packet_pointer;
    battle_packet_pointer = DrawHadesPillar(work, task->valueD);
    if (task->frame >= SHAPE_FRAMES) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < 16) {
            task->place.vy += task->stepD;
            task->valueD -= task->stepD;
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B38DC RunHadesWallOnTrail
 * WHAT IT DOES: A task that draws a round wall of light along a trail going up or down. Nothing is known to start it.
 * HOW: Each frame adds the task's place to its trail. The ring is placed round the oldest point; for each newer one it only
 *      changes its height.
 * Entry: nothing; the running task holds place, radius (valueC), speed (valueD) and trail (valueE). Exit: the task ends
 *        after 40 frames.
 */
void RunHadesWallOnTrail(void)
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
    if (!battle_paused) {
        points[trail->next] = task->place;
        AddHadesTrailPoint(trail, &points[trail->next]);
    }
    if (!task->frame) {
        task->frame++;
        return;
    }
    work->outer.end.word = 0x400202;
    work->outer.start.word = work->outer.now.word = 0x787878;
    from = trail->first;
    pieces = trail->count - 1;
    work->corners[2] = *trail->points[from];
    PlaceHadesWallRing(work, &work->corners[2], WALL_SIDES, task->valueC);
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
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
    if (task->frame >= SHAPE_FRAMES) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vy += task->valueD;
        task->frame++;
    }
}

/*
 * @routine m_hades 801B3BD4 RunHadesRibbonOnTrail
 * WHAT IT DOES: A task that draws a strip of light with three edges, going round a place. Nothing is known to start it.
 * HOW: Two trails are kept, at two distances from the place; the strip stands upright in the first and its middle edge
 *      follows the second. The second trail gets the wrong place: it is handed the point the first one has just been given.
 * Entry: nothing; the running task holds place, angle (stepY) with its speed (valueB), distance (valueC) and the first
 *        trail (valueE). Exit: the task ends after 40 frames.
 */
void RunHadesRibbonOnTrail(void)
{
    ShownEffectTask *task;
    HadesTrail *trail;
    HadesTrail *second;
    SVECTOR *points;
    HadesWork *work;
    s32 from;
    s32 to;
    s32 piece;
    s32 pieces;

    work = FAST_WORK;
    task = RUNNING_TASK;
    trail = &trails[task->valueE];
    second = &trails[task->valueE + 1];
    points = trail_points[task->valueE];
    work->turn.vx = 0;
    work->turn.vy = task->stepY;
    work->turn.vz = 0;
    RotMatrix(&work->turn, &work->matrix);
    if (!battle_paused) {
        work->corners[0].vx = 0;
        work->corners[0].vy = 0;
        work->corners[0].vz = -task->valueC;
        ApplyMatrixSV(&work->matrix, &work->corners[0], &work->corners[0]);
        points[trail->next].vx = task->place.vx + work->corners[0].vx;
        points[trail->next].vy = task->place.vy + work->corners[0].vy;
        points[trail->next].vz = task->place.vz + work->corners[0].vz;
        AddHadesTrailPoint(trail, &points[trail->next]);
        work->corners[0].vx = 0;
        work->corners[0].vy = 0;
        work->corners[0].vz = -task->valueC - ROPE_WIDTH;
        ApplyMatrixSV(&work->matrix, &work->corners[0], &work->corners[0]);
        points[trail->next].vx = task->place.vx + work->corners[0].vx;
        points[trail->next].vy = task->place.vy + work->corners[0].vy;
        points[trail->next].vz = task->place.vz + work->corners[0].vz;
        AddHadesTrailPoint(second, &points[second->next]);
    }
    if (!task->frame) {
        task->frame++;
        return;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    work->outer.end.word = 0x301818;
    work->outer.start.word = work->outer.now.word = 0x100202;
    work->inner.end.word = 0x787878;
    work->inner.start.word = work->inner.now.word = 0x480202;
    from = trail->first;
    pieces = trail->count - 1;
    work->corners[2] = *trail->points[from];
    work->edge[0].vx = work->corners[2].vx;
    work->edge[0].vy = work->corners[2].vy - STRIP_HALF_HEIGHT;
    work->edge[0].vz = work->corners[2].vz;
    work->edge[1].vx = work->corners[2].vx;
    work->edge[1].vy = work->corners[2].vy + STRIP_HALF_HEIGHT;
    work->edge[1].vz = work->corners[2].vz;
    work->edge[2] = *second->points[from];
    ProjectHadesRibbonEdge(work, &work->edge[0], &work->edge[1], &work->edge[2]);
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
        work->lastScreen[2] = work->screen[2];
        work->lastDepth = work->depth;
        work->outer.last = work->outer.now;
        work->inner.last = work->inner.now;
        work->corners[2] = *trail->points[to];
        work->edge[0].vx = work->corners[2].vx;
        work->edge[0].vy = work->corners[2].vy - STRIP_HALF_HEIGHT;
        work->edge[0].vz = work->corners[2].vz;
        work->edge[1].vx = work->corners[2].vx;
        work->edge[1].vy = work->corners[2].vy + STRIP_HALF_HEIGHT;
        work->edge[1].vz = work->corners[2].vz;
        work->edge[2] = *second->points[to];
        ProjectHadesRibbonEdge(work, &work->edge[0], &work->edge[1], &work->edge[2]);
        DrawHadesRibbonPiece(work, piece, pieces);
        from++;
    }
    if (task->frame >= SHAPE_FRAMES) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->stepY += task->valueB;
        task->frame++;
    }
}

/*
 * @routine m_hades 801B40FC RunHadesShaftOnTrail
 * WHAT IT DOES: A task that draws a shaft of light along a trail going up or down. Nothing is known to start it.
 * HOW: The shaft is 600 wide and turned by the task's angle. It stands at a distance from the task's place.
 * Entry: nothing; the running task holds place, angle (stepY), distance (valueC), speed (valueD) and trail (valueE).
 *        Exit: the task ends after 40 frames.
 */
void RunHadesShaftOnTrail(void)
{
    ShownEffectTask *task;
    HadesTrail *trail;
    SVECTOR *points;
    HadesWork *work;
    s32 from;
    s32 to;
    s32 piece;
    s32 pieces;

    work = FAST_WORK;
    task = RUNNING_TASK;
    trail = &trails[task->valueE];
    points = trail_points[task->valueE];
    work->turn.vx = 0;
    work->turn.vy = task->stepY;
    work->turn.vz = 0;
    RotMatrix(&work->turn, &work->matrix);
    if (!battle_paused) {
        work->corners[0].vx = 0;
        work->corners[0].vy = 0;
        work->corners[0].vz = -task->valueC;
        ApplyMatrixSV(&work->matrix, &work->corners[0], &work->corners[0]);
        points[trail->next].vx = task->place.vx + work->corners[0].vx;
        points[trail->next].vy = task->place.vy + work->corners[0].vy;
        points[trail->next].vz = task->place.vz + work->corners[0].vz;
        AddHadesTrailPoint(trail, &points[trail->next]);
    }
    if (!task->frame) {
        task->frame++;
        return;
    }
    work->corners[0].vx = -SHAFT_HALF_WIDTH;
    work->corners[0].vy = 0;
    work->corners[0].vz = 0;
    work->corners[1].vx = SHAFT_HALF_WIDTH;
    work->corners[1].vy = 0;
    work->corners[1].vz = 0;
    ApplyMatrixSV(&work->matrix, &work->corners[0], &work->corners[0]);
    ApplyMatrixSV(&work->matrix, &work->corners[1], &work->corners[1]);
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    work->outer.end.word = 0x400202;
    work->outer.start.word = work->outer.now.word = 0x787878;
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
    if (task->frame >= SHAPE_FRAMES) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vy += task->valueD;
        task->frame++;
    }
}

/*
 * @routine m_hades 801B45B4 HoldHadesBattleValue
 * WHAT IT DOES: A task that sets one value of the battle to 320 in every frame. Nothing is known to start it.
 * HOW: What the value does there is not known. The task never ends by itself.
 * Entry: nothing; the running task. Exit: nothing.
 */
void HoldHadesBattleValue(void)
{
    model_faces_read = 320;
    if (!battle_paused) {
        RUNNING_TASK->frame++;
    }
}
