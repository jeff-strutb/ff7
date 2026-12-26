/* The trails of light that Red XIII leaves with Sled Fang and Blood Fang: bands that wind round the way he runs. */
#include "fang_limits.h"

/* The width of a band and its distance from the way, at each step from the front. */
typedef struct {
    s32 width;                  /* 00: half of it, as an angle */
    s32 radius;                 /* 04 */
} FangTrailShape;

/* The working memory of a trail, at the start of the fast RAM. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 cue;                    /* 04 */
    s32 depth;                  /* 08 */
    s32 flag;                   /* 0C */
    SVECTOR fang;               /* 10: where the fangs are now */
    SVECTOR last;               /* 18: the trail's last point */
    SVECTOR middle;             /* 20: between the two */
    u8 unk28[8];                /* 28 */
    SVECTOR edge;               /* 30 */
    SVECTOR otherEdge;          /* 38 */
    u32 screen[2];              /* 40: both edges on the screen */
    u8 unk48[0x48];             /* 48 */
    u32 lastScreen[2];          /* 90: the same of the step before */
    u8 unk98[0x48];             /* 98 */
    s32 lastDepth;              /* E0 */
    u32 colour;                 /* E4 */
    u32 blended;                /* E8: between that and the far colour */
    u32 lastBlended;            /* EC */
    u8 unkF0[0x10];             /* F0 */
    SVECTOR turn;               /* 100 */
    MATRIX matrix;              /* 108 */
    VECTOR back;                /* 128: the way behind him, 0x1000 long */
} FangTrailWork;

extern FangTrailShape fang_trail_shape[TRAIL_POINTS];
extern FangTrailShape blood_fang_trail_shape[16];

/*
 * @routine m_sldfang 801B04BC DrawFangTrailStep
 * WHAT IT DOES: Draws one step of a trail: a half clear quad between two steps.
 * HOW: The colour goes to the far colour, all the way at the front and less with each step. The quad's far side keeps the colour and the points
 *      of the step before. Its place in the order comes from the depths of the two steps.
 * Entry: the work record, how many steps are left, how many there are. Exit: the packet pointer moves on.
 */
void DrawFangTrailStep(FangTrailWork *work, s32 step, s32 steps)
{
    POLY_G4 *packet;
    s32 fade;
    s32 depth;
    u32 colour;
    u32 lastColour;

    fade = 0x1000 / steps * step;
    DpqColor((CVECTOR *)&work->colour, fade, (CVECTOR *)&work->blended);
    colour = work->blended;
    lastColour = work->lastBlended;
    packet = fang_packet_pointer;
    depth = work->lastDepth + work->depth >> 3;
    *(u32 *)&packet->x0 = work->screen[0];
    *(u32 *)&packet->x1 = work->screen[1];
    *(u32 *)&packet->x2 = work->lastScreen[0];
    *(u32 *)&packet->x3 = work->lastScreen[1];
    setColour0(packet, colour);
    setColour1(packet, colour);
    setColour2(packet, lastColour);
    setColour3(packet, lastColour);
    setlen(packet, 8);
    setcode(packet, 0x3A);
    addPrim(&battle_frame->depths[depth], packet);
    packet++;
    fang_packet_pointer = packet;
}

/*
 * @routine m_sldfang 801B05DC TransformFangTrailPoints
 * WHAT IT DOES: Puts the two edges of a trail's step on the screen.
 * HOW: The view must have been set. The depth is that of the first edge.
 * Entry: the work record, the points of both edges. Exit: the work record's screen points and depth.
 */
void TransformFangTrailPoints(FangTrailWork *work, SVECTOR *edge, SVECTOR *otherEdge)
{
    work->depth = RotTransPers(edge, &work->screen[0], &work->cue, &work->flag);
    RotTransPers(otherEdge, &work->screen[1], &work->cue, &work->flag);
}

/*
 * @routine m_sldfang 801B0754 ClearFangTrails
 * WHAT IT DOES: Empties all six trails.
 * HOW: Sets their counts and every point to 0.
 * Entry: nothing. Exit: nothing.
 */
void ClearFangTrails(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < TRAILS; i++) {
        fang_trails[i].next = fang_trails[i].first = fang_trails[i].count = 0;
        for (j = 0; j < TRAIL_POINTS; j++) {
            fang_trails[i].points[j] = 0;
        }
    }
}

/*
 * @routine m_sldfang 801B07B4 AddFangTrailPoint
 * WHAT IT DOES: Adds a point to a trail.
 * HOW: The points go round in a list. When it is full the oldest one drops out.
 * Entry: the trail, the point. Exit: nothing.
 */
void AddFangTrailPoint(FangTrail *trail, SVECTOR *point)
{
    s32 next;
    s32 first;
    s32 count;

    next = trail->next;
    first = trail->first;
    count = trail->count;
    trail->points[next] = point;
    next++;
    count++;
    if (count >= TRAIL_POINTS) {
        count = TRAIL_POINTS;
    }
    if (next >= TRAIL_POINTS) {
        next = 0;
    }
    if (next == first) {
        first++;
        count--;
        if (count < 0) {
            count = 0;
        }
        if (first >= TRAIL_POINTS) {
            first = 0;
        }
    }
    trail->next = next;
    trail->first = first;
    trail->count = count;
}

/*
 * @routine m_sldfang 801B0828 DrawFangTrailTask
 * WHAT IT DOES: Draws one of the three long trails of Red XIII's run and adds the place of his fangs to it.
 * HOW: Each frame adds a point half way to the fangs and the fangs' own; from frame 10 on, when he is faster, two more in between. The trail is drawn
 *      from its newest point back. Each step stands on a circle round the point, wound a little further than the one before, and a table gives the
 *      width of the band and the size of the circle. The whole turns with the frames. From frame 16 on it loses two points a frame, and it ends
 *      after frame 24. While the battle is paused it is drawn but gets no points.
 * Entry: nothing; the running task has the trail's number and its shape. Exit: the packet pointer moves on.
 */
void DrawFangTrailTask(void)
{
    FangTask *task;
    FangTrail *trail;
    SVECTOR *points;
    FangTrailWork *work;
    s32 radius;
    s32 ahead;
    s32 angle;
    s32 turnY;
    s32 winding;
    s32 steps;
    s32 last;
    s32 before;
    s32 i;
    SVECTOR *point;

    task = FANG_TASK(current_effect_task);
    work = (FangTrailWork *)0x1F800000;
    trail = &fang_trails[task->number];
    points = fang_trail_points[task->number];
    if (!battle_paused) {
        GetActorBonePosition(fang_attacker, battleModels[fang_attacker].attachPart10, &work->fang);
        work->fang.vy = TRAIL_HEIGHT;
        last = trail->next - 1;
        if (last < 0) {
            last = TRAIL_POINTS - 1;
        }
        work->last = points[last];
        if (task->frame < 10) {
            points[trail->next].vx = work->fang.vx + work->last.vx >> 1;
            points[trail->next].vy = TRAIL_HEIGHT;
            points[trail->next].vz = work->fang.vz + work->last.vz >> 1;
            AddFangTrailPoint(trail, &points[trail->next]);
        } else {
            work->middle.vx = work->fang.vx + work->last.vx >> 1;
            work->middle.vy = TRAIL_HEIGHT;
            work->middle.vz = work->fang.vz + work->last.vz >> 1;
            points[trail->next].vx = work->middle.vx + work->last.vx >> 1;
            points[trail->next].vy = TRAIL_HEIGHT;
            points[trail->next].vz = work->middle.vz + work->last.vz >> 1;
            AddFangTrailPoint(trail, &points[trail->next]);
            points[trail->next] = work->middle;
            AddFangTrailPoint(trail, &points[trail->next]);
            points[trail->next].vx = work->middle.vx + work->fang.vx >> 1;
            points[trail->next].vy = TRAIL_HEIGHT;
            points[trail->next].vz = work->middle.vz + work->fang.vz >> 1;
            AddFangTrailPoint(trail, &points[trail->next]);
        }
        points[trail->next] = work->fang;
        AddFangTrailPoint(trail, &points[trail->next]);
    }
    angle = task->step.vx + task->frame * fang_trail_look.spin;
    turnY = battleModels[fang_attacker].turnY;
    work->turn.vx = 0;
    work->turn.vy = turnY;
    work->turn.vz = 0;
    winding = fang_trail_look.winding;
    RotMatrixYXZ(&work->turn, &work->matrix);
    ApplyMatrixLV(&work->matrix, &fang_back_axis, &work->back);
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    SetFarColor(fang_trail_look.farColour.r, fang_trail_look.farColour.g, fang_trail_look.farColour.b);
    work->colour = work->blended = *(u32 *)&fang_trail_look.endColour;
    radius = task->step.vz;
    ahead = TRAIL_AHEAD(task);
    steps = trail->count - 1;
    last = trail->next - 1;
    if (last < 0) {
        last = TRAIL_POINTS - 1;
    }
    work->edge = *trail->points[last];
    work->edge.vx += ahead * work->back.vx >> 12;
    work->edge.vy += ahead * work->back.vy >> 12;
    work->edge.vz += ahead * work->back.vz >> 12;
    TransformFangTrailPoints(work, &work->edge, &work->edge);
    for (i = 1; i <= steps; last--, i++) {
        if (last < 0) {
            last = TRAIL_POINTS - 1;
        }
        before = last - 1;
        if (before < 0) {
            before = TRAIL_POINTS - 1;
        }
        angle += winding;
        work->edge.vx = 0;
        work->edge.vy = -(fang_trail_shape[i].radius + radius);
        work->edge.vz = ahead;
        work->turn.vz = angle - fang_trail_shape[i].width;
        RotMatrixYXZ(&work->turn, &work->matrix);
        ApplyMatrixSV(&work->matrix, &work->edge, &work->otherEdge);
        work->turn.vz = angle + fang_trail_shape[i].width;
        RotMatrixYXZ(&work->turn, &work->matrix);
        ApplyMatrixSV(&work->matrix, &work->edge, &work->edge);
        point = trail->points[before];
        work->edge.vx += point->vx;
        work->edge.vy += point->vy;
        work->edge.vz += point->vz;
        work->otherEdge.vx += point->vx;
        work->otherEdge.vy += point->vy;
        work->otherEdge.vz += point->vz;
        work->lastScreen[0] = work->screen[0];
        work->lastScreen[1] = work->screen[1];
        work->lastDepth = work->depth;
        work->lastBlended = work->blended;
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        TransformFangTrailPoints(work, &work->edge, &work->otherEdge);
        DrawFangTrailStep(work, steps - i, steps);
    }
    if (task->frame >= 24) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame > 15) {
            trail->count -= 2;
        }
        task->frame++;
    }
}

/*
 * @routine m_sldfang 801B0F9C DrawBloodFangTrailTask
 * WHAT IT DOES: Draws one of the three trails that only Blood Fang has, which wind round the others, and adds the place of the fangs to it.
 * HOW: As the long trails, with colours, a turning speed and a shape table of their own. It is 15 steps long at most, gets the points in between from
 *      frame 2 on, loses points from frame 7 on and ends after frame 16.
 * Entry: nothing; the running task has the trail's number and its shape. Exit: the packet pointer moves on.
 */
void DrawBloodFangTrailTask(void)
{
    FangTask *task;
    FangTrail *trail;
    SVECTOR *points;
    FangTrailWork *work;
    s32 radius;
    s32 ahead;
    s32 angle;
    s32 turnY;
    s32 winding;
    s32 steps;
    s32 last;
    s32 before;
    s32 i;
    SVECTOR *point;

    task = FANG_TASK(current_effect_task);
    work = (FangTrailWork *)0x1F800000;
    trail = &fang_trails[task->number];
    points = fang_trail_points[task->number];
    if (!battle_paused) {
        GetActorBonePosition(fang_attacker, battleModels[fang_attacker].attachPart10, &work->fang);
        work->fang.vy = TRAIL_HEIGHT;
        last = trail->next - 1;
        if (last < 0) {
            last = TRAIL_POINTS - 1;
        }
        work->last = points[last];
        if (task->frame < 2) {
            points[trail->next].vx = work->fang.vx + work->last.vx >> 1;
            points[trail->next].vy = TRAIL_HEIGHT;
            points[trail->next].vz = work->fang.vz + work->last.vz >> 1;
            AddFangTrailPoint(trail, &points[trail->next]);
        } else {
            work->middle.vx = work->fang.vx + work->last.vx >> 1;
            work->middle.vy = TRAIL_HEIGHT;
            work->middle.vz = work->fang.vz + work->last.vz >> 1;
            points[trail->next].vx = work->middle.vx + work->last.vx >> 1;
            points[trail->next].vy = TRAIL_HEIGHT;
            points[trail->next].vz = work->middle.vz + work->last.vz >> 1;
            AddFangTrailPoint(trail, &points[trail->next]);
            points[trail->next] = work->middle;
            AddFangTrailPoint(trail, &points[trail->next]);
            points[trail->next].vx = work->middle.vx + work->fang.vx >> 1;
            points[trail->next].vy = TRAIL_HEIGHT;
            points[trail->next].vz = work->middle.vz + work->fang.vz >> 1;
            AddFangTrailPoint(trail, &points[trail->next]);
        }
        points[trail->next] = work->fang;
        AddFangTrailPoint(trail, &points[trail->next]);
    }
    angle = task->step.vx + task->frame * blood_fang_trail_look.spin;
    turnY = battleModels[fang_attacker].turnY;
    work->turn.vx = 0;
    work->turn.vy = turnY;
    work->turn.vz = 0;
    winding = blood_fang_trail_look.winding;
    RotMatrixYXZ(&work->turn, &work->matrix);
    ApplyMatrixLV(&work->matrix, &fang_back_axis, &work->back);
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    SetFarColor(blood_fang_trail_look.farColour.r, blood_fang_trail_look.farColour.g, blood_fang_trail_look.farColour.b);
    work->colour = work->blended = *(u32 *)&blood_fang_trail_look.endColour;
    radius = task->step.vz;
    ahead = TRAIL_AHEAD(task);
    steps = trail->count - 1;
    if (steps > 15) {
        steps = 15;
    }
    last = trail->next - 1;
    if (last < 0) {
        last = TRAIL_POINTS - 1;
    }
    work->edge = *trail->points[last];
    work->edge.vx += ahead * work->back.vx >> 12;
    work->edge.vy += ahead * work->back.vy >> 12;
    work->edge.vz += ahead * work->back.vz >> 12;
    TransformFangTrailPoints(work, &work->edge, &work->edge);
    for (i = 1; i <= steps; last--, i++) {
        if (last < 0) {
            last = TRAIL_POINTS - 1;
        }
        before = last - 1;
        if (before < 0) {
            before = TRAIL_POINTS - 1;
        }
        angle += winding;
        work->edge.vx = 0;
        work->edge.vy = -(blood_fang_trail_shape[i].radius + radius);
        work->edge.vz = ahead;
        work->turn.vz = angle - blood_fang_trail_shape[i].width;
        RotMatrixYXZ(&work->turn, &work->matrix);
        ApplyMatrixSV(&work->matrix, &work->edge, &work->otherEdge);
        work->turn.vz = angle + blood_fang_trail_shape[i].width;
        RotMatrixYXZ(&work->turn, &work->matrix);
        ApplyMatrixSV(&work->matrix, &work->edge, &work->edge);
        point = trail->points[before];
        work->edge.vx += point->vx;
        work->edge.vy += point->vy;
        work->edge.vz += point->vz;
        work->otherEdge.vx += point->vx;
        work->otherEdge.vy += point->vy;
        work->otherEdge.vz += point->vz;
        work->lastScreen[0] = work->screen[0];
        work->lastScreen[1] = work->screen[1];
        work->lastDepth = work->depth;
        work->lastBlended = work->blended;
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        TransformFangTrailPoints(work, &work->edge, &work->otherEdge);
        DrawFangTrailStep(work, steps - i, steps);
    }
    if (task->frame >= 16) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame > 6) {
            trail->count -= 2;
        }
        task->frame++;
    }
}
