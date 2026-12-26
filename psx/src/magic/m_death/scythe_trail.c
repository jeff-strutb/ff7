/* The trail of the scythe: a row of quads through the places where the blade has been. Against one target it follows the blade itself; against
 * all it is a wide sweep round the reaper. */
#include "death.h"

/*
 * @routine m_death 801B0494 DrawDeathSweepQuads
 * WHAT IT DOES: Draws the eight quads between two edges of the sweep.
 * HOW: The points of this edge and of the last one were projected before. Half clear, shaded from one edge to the other.
 * Entry: the working memory, the colour of this edge, the colour of the last one. Exit: the packet pointer moves on.
 */
void DrawDeathSweepQuads(TrailWork *work, s32 colour, s32 lastColour)
{
    POLY_G4 *packet;
    s32 i;
    s32 next;
    s32 depth;

    packet = death_packet_pointer;
    for (i = 0; i < EDGE_STEPS; i++) {
        next = i + 1;
        depth = work->depths[i] + work->depths[next] + work->lastDepths[i] + work->lastDepths[next];
        depth = depth >> 2 >> 2;
        *(u32 *)&packet->x0 = work->screen[next];
        *(u32 *)&packet->x1 = work->screen[i];
        *(u32 *)&packet->x2 = work->lastScreen[next];
        *(u32 *)&packet->x3 = work->lastScreen[i];
        *(u32 *)&packet->r0 = colour;
        *(u32 *)&packet->r1 = colour;
        *(u32 *)&packet->r2 = lastColour;
        *(u32 *)&packet->r3 = lastColour;
        setlen(packet, 8);
        setcode(packet, 0x3A);
        addPrim(&battle_frame->depths[depth], packet);
        packet++;
    }
    death_packet_pointer = packet;
}

/*
 * @routine m_death 801B05A4 ProjectDeathSweepEdge
 * WHAT IT DOES: Projects one edge of the sweep.
 * HOW: Halving three times gives seven points between the two ends. All nine get the height of the first end.
 * Entry: the working memory, the two ends. Exit: the nine places on the screen and their depths.
 */
void ProjectDeathSweepEdge(TrailWork *work, SVECTOR *inner, SVECTOR *outer)
{
    s32 i;

    death_edge_points[0] = *inner;
    death_edge_points[8] = *outer;
    death_edge_points[4].vx = (death_edge_points[0].vx + death_edge_points[8].vx) >> 1;
    death_edge_points[4].vz = (death_edge_points[0].vz + death_edge_points[8].vz) >> 1;
    death_edge_points[2].vx = (death_edge_points[0].vx + death_edge_points[4].vx) >> 1;
    death_edge_points[2].vz = (death_edge_points[0].vz + death_edge_points[4].vz) >> 1;
    death_edge_points[6].vx = (death_edge_points[4].vx + death_edge_points[8].vx) >> 1;
    death_edge_points[6].vz = (death_edge_points[4].vz + death_edge_points[8].vz) >> 1;
    death_edge_points[1].vx = (death_edge_points[0].vx + death_edge_points[2].vx) >> 1;
    death_edge_points[1].vz = (death_edge_points[0].vz + death_edge_points[2].vz) >> 1;
    death_edge_points[3].vx = (death_edge_points[2].vx + death_edge_points[4].vx) >> 1;
    death_edge_points[3].vz = (death_edge_points[2].vz + death_edge_points[4].vz) >> 1;
    death_edge_points[5].vx = (death_edge_points[4].vx + death_edge_points[6].vx) >> 1;
    death_edge_points[5].vz = (death_edge_points[4].vz + death_edge_points[6].vz) >> 1;
    death_edge_points[7].vx = (death_edge_points[6].vx + death_edge_points[8].vx) >> 1;
    death_edge_points[7].vz = (death_edge_points[6].vz + death_edge_points[8].vz) >> 1;
    for (i = 0; i < EDGE_POINTS; i++) {
        death_edge_points[i].vy = inner->vy;
        work->depths[i] = RotTransPers(&death_edge_points[i], &work->screen[i], &work->cue, &work->flag);
    }
}

/*
 * @routine m_death 801B07A8 DrawDeathTrailQuadReversed
 * WHAT IT DOES: Draws one quad of the trail with its corners the other way round. Nothing is known to call it.
 * HOW: As DrawDeathTrailQuad, but the colours are given.
 * Entry: the working memory, the colour of this edge, the colour of the last one. Exit: the packet pointer moves on.
 */
void DrawDeathTrailQuadReversed(TrailWork *work, s32 colour, s32 lastColour)
{
    POLY_G4 *packet;
    s32 depth;

    packet = death_packet_pointer;
    depth = (work->lastDepth + work->depth) >> 1 >> 2;
    *(u32 *)&packet->x0 = work->screen[1];
    *(u32 *)&packet->x1 = work->screen[0];
    *(u32 *)&packet->x2 = work->lastScreen[1];
    *(u32 *)&packet->x3 = work->lastScreen[0];
    *(u32 *)&packet->r0 = colour;
    *(u32 *)&packet->r1 = colour;
    *(u32 *)&packet->r2 = lastColour;
    *(u32 *)&packet->r3 = lastColour;
    setlen(packet, 8);
    setcode(packet, 0x3A);
    addPrim(&battle_frame->depths[depth], packet);
    packet++;
    death_packet_pointer = packet;
}

/*
 * @routine m_death 801B0858 DrawDeathTrailQuad
 * WHAT IT DOES: Draws one quad of the blade's trail.
 * HOW: The newer the edge, the farther its colour has gone from the base colour to the far colour. Half clear, shaded between the edges.
 * Entry: the working memory with both edges, the number of this edge from the oldest on, how many there are. Exit: the packet pointer moves on.
 */
void DrawDeathTrailQuad(TrailWork *work, s32 n, s32 count)
{
    s32 part;
    s32 colour;
    s32 lastColour;
    POLY_G4 *packet;
    s32 depth;

    part = 0x1000 / count * n;
    DpqColor(COLOUR(work->baseColour), part, COLOUR(work->colour));
    colour = work->colour;
    lastColour = work->lastColour;
    packet = death_packet_pointer;
    depth = (work->lastDepth + work->depth) >> 1 >> 2;
    *(u32 *)&packet->x0 = work->screen[0];
    *(u32 *)&packet->x1 = work->screen[1];
    *(u32 *)&packet->x2 = work->lastScreen[0];
    *(u32 *)&packet->x3 = work->lastScreen[1];
    *(u32 *)&packet->r0 = colour;
    *(u32 *)&packet->r1 = colour;
    *(u32 *)&packet->r2 = lastColour;
    *(u32 *)&packet->r3 = lastColour;
    setlen(packet, 8);
    setcode(packet, 0x3A);
    addPrim(&battle_frame->depths[depth], packet);
    packet++;
    death_packet_pointer = packet;
}

/*
 * @routine m_death 801B0978 ProjectDeathTrailEdge
 * WHAT IT DOES: Projects the two ends of the blade.
 * HOW: Only the first one's depth is kept.
 * Entry: the working memory, the two ends. Exit: the two places on the screen and the depth.
 */
void ProjectDeathTrailEdge(TrailWork *work, SVECTOR *inner, SVECTOR *outer)
{
    work->depth = RotTransPers(inner, &work->screen[0], &work->cue, &work->flag);
    RotTransPers(outer, &work->screen[1], &work->cue, &work->flag);
}

/*
 * @routine m_death 801B09EC DrawDeathLine
 * WHAT IT DOES: Draws a line between two points in the battle. Nothing is known to call it.
 * HOW: Half clear and of one colour. The depth of the first point gives its place in the order.
 * Entry: the working memory, the two points, the colour. Exit: the packet pointer moves on.
 */
void DrawDeathLine(TrailWork *work, SVECTOR *from, SVECTOR *to, s32 colour)
{
    LINE_G2 *packet;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    packet = death_packet_pointer;
    work->depth = RotTransPers(from, (u32 *)&packet->x0, &work->cue, &work->flag);
    RotTransPers(to, (u32 *)&packet->x1, &work->cue, &work->flag);
    *(u32 *)&packet->r0 = colour;
    *(u32 *)&packet->r1 = colour;
    setlen(packet, 4);
    setcode(packet, 0x52);
    addPrim(&battle_frame->depths[work->depth >> 2], packet);
    packet++;
    death_packet_pointer = packet;
}

/*
 * @routine m_death 801B0B1C GetDeathBonePoint
 * WHAT IT DOES: Gives the place in the battle of a point on a part of an actor.
 * HOW: The part's matrix already has the camera in it. The camera's place is taken off and its turn is undone.
 * Entry: the part's matrix, the point on the part, where the place goes. Exit: the place.
 */
void GetDeathBonePoint(MATRIX *matrix, SVECTOR *point, SVECTOR *place)
{
    SVECTOR way;
    MATRIX back;
    MATRIX turned;

    way.vx = matrix->t[0] - battle_camera_matrix.t[0];
    way.vy = matrix->t[1] - battle_camera_matrix.t[1];
    way.vz = matrix->t[2] - battle_camera_matrix.t[2];
    TransposeMatrix(&battle_camera_matrix, &back);
    ApplyMatrixSV(&back, &way, &way);
    MulMatrix0(&back, matrix, &turned);
    ApplyMatrixSV(&turned, point, place);
    place->vx += way.vx;
    place->vy += way.vy;
    place->vz += way.vz;
}

/*
 * @routine m_death 801B0C20 DrawDeathScytheTrail
 * WHAT IT DOES: Draws the trail of the blade.
 * HOW: While the trail grows, the two ends of the blade are written into a ring of eight; a full ring loses its oldest entry. After that the oldest
 *      entry goes in each frame. A quad is drawn between every two neighbours, from the oldest on.
 * Entry: 1 while the trail grows. Exit: the packet pointer moves on.
 */
void DrawDeathScytheTrail(s32 growing)
{
    SVECTOR inner;
    SVECTOR outer;
    TrailWork *work;
    s32 newest;
    s32 oldest;
    s32 count;
    s32 total;
    s32 n;

    work = TRAIL_WORK;
    GetDeathBonePoint(SCYTHE_MATRIX, &death_blade_inner_point, &inner);
    GetDeathBonePoint(SCYTHE_MATRIX, &death_blade_outer_point, &outer);
    if (growing) {
        newest = death_trail_newest;
        oldest = death_trail_oldest;
        count = death_trail_count;
        death_trail[newest].inner = inner;
        death_trail[newest].outer = outer;
        death_trail[newest].outer.pad = 1;
        newest++;
        count++;
        if (count >= TRAIL_LENGTH) {
            count = TRAIL_LENGTH;
        }
        if (newest >= TRAIL_LENGTH) {
            newest = 0;
        }
        if (newest == oldest) {
            death_trail[oldest].outer.pad = 0;
            oldest++;
            count--;
            if (count < 0) {
                count = 0;
            }
            if (oldest >= TRAIL_LENGTH) {
                oldest = 0;
            }
        }
        death_trail_newest = newest;
        death_trail_oldest = oldest;
        death_trail_count = count;
    } else if (death_trail_oldest != death_trail_newest) {
        oldest = death_trail_oldest;
        death_trail[oldest].outer.pad = 0;
        oldest++;
        if (oldest >= TRAIL_LENGTH) {
            oldest = 0;
        }
        death_trail_oldest = oldest;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    SetFarColor(104, 40, 40);
    work->baseColour = work->colour = 0x10;
    count = death_trail_oldest;
    total = death_trail_count;
    ProjectDeathTrailEdge(work, &death_trail[count].inner, &death_trail[count].outer);
    newest = count;
    for (n = 1;; newest++, n++) {
        if (newest >= TRAIL_LENGTH) {
            newest = 0;
        }
        oldest = newest + 1;
        if (oldest >= TRAIL_LENGTH) {
            oldest = 0;
        }
        if (!death_trail[oldest].outer.pad) {
            break;
        }
        work->lastScreen[0] = work->screen[0];
        work->lastScreen[1] = work->screen[1];
        work->lastDepth = work->depth;
        work->lastColour = work->colour;
        ProjectDeathTrailEdge(work, &death_trail[oldest].inner, &death_trail[oldest].outer);
        DrawDeathTrailQuad(work, n, total);
    }
}

/*
 * @routine m_death 801B0EFC DrawDeathSweep
 * WHAT IT DOES: Draws the wide sweep of the scythe round the reaper.
 * HOW: The scythe gives only the way from the reaper; the sweep reaches from 300 to 4400 along it, 700 above the reaper's place. It keeps its
 *      ring of eight as DrawDeathScytheTrail does. Between two neighbours the edge is turned in steps of 128, so that the sweep stays round, and its
 *      distance changes evenly. Every edge drifts outwards, the outer end twice as fast. The colours are mixed first from entry to entry and
 *      then from step to step.
 * Entry: 1 while the sweep grows. Exit: the packet pointer moves on.
 */
void DrawDeathSweep(s32 growing)
{
    SVECTOR inner;
    SVECTOR outer;
    s32 mixed;                  /* the angle between two edges, and later the colour of an edge */
    TrailWork *work;
    s32 newest;
    s32 oldest;
    s32 count;
    s32 n;
    s32 total;
    s32 steps;
    s32 edge;
    s32 part;
    s32 i;

    work = TRAIL_WORK;
    GetDeathBonePoint(SCYTHE_MATRIX, &death_blade_inner_point, &inner);
    work->way.vx = inner.vx - death_reaper_place.vx;
    work->way.vy = 0;
    work->way.vz = inner.vz - death_reaper_place.vz;
    VectorNormal(&work->way, &work->way);
    inner.vx = death_reaper_place.vx + (work->way.vx * 300 >> 12);
    inner.vz = death_reaper_place.vz + (work->way.vz * 300 >> 12);
    outer.vx = death_reaper_place.vx + (work->way.vx * 4400 >> 12);
    outer.vz = death_reaper_place.vz + (work->way.vz * 4400 >> 12);
    inner.vy = outer.vy = death_reaper_place.vy - 700;
    if (growing) {
        if (!battle_paused) {
            newest = death_trail_newest;
            oldest = death_trail_oldest;
            count = death_trail_count;
            death_trail[newest].inner = inner;
            death_trail[newest].outer = outer;
            death_trail[newest].outer.pad = 1;
            death_trail[newest].way = work->way;
            newest++;
            count++;
            if (count >= TRAIL_LENGTH) {
                count = TRAIL_LENGTH;
            }
            if (newest >= TRAIL_LENGTH) {
                newest = 0;
            }
            if (newest == oldest) {
                death_trail[oldest].outer.pad = 0;
                oldest++;
                count--;
                if (count < 0) {
                    count = 0;
                }
                if (oldest >= TRAIL_LENGTH) {
                    oldest = 0;
                }
            }
            death_trail_newest = newest;
            death_trail_oldest = oldest;
            death_trail_count = count;
        }
    } else if (death_trail_oldest != death_trail_newest) {
        oldest = death_trail_oldest;
        death_trail[oldest].outer.pad = 0;
        oldest++;
        if (oldest >= TRAIL_LENGTH) {
            oldest = 0;
        }
        death_trail_oldest = oldest;
    }
    work->baseColour = work->colour = 0x10;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    ProjectDeathSweepEdge(work, &death_trail[death_trail_oldest].inner, &death_trail[death_trail_oldest].outer);
    newest = death_trail_oldest;
    total = death_trail_count;
    for (n = 1;; newest++, n++) {
        if (newest >= TRAIL_LENGTH) {
            newest = 0;
        }
        oldest = newest + 1;
        if (oldest >= TRAIL_LENGTH) {
            oldest = 0;
        }
        if (!death_trail[oldest].outer.pad) {
            break;
        }
        death_sweep_edges[0].inner = death_trail[newest].inner;
        work->fromInner = death_sweep_edges[0].inner;
        death_sweep_edges[0].outer = death_trail[newest].outer;
        work->fromOuter = death_sweep_edges[0].outer;
        work->way.vx = work->fromInner.vx - death_reaper_place.vx;
        work->way.vy = 0;
        work->way.vz = work->fromInner.vz - death_reaper_place.vz;
        work->innerDistance = VectorNormal(&work->way, &work->way);
        work->innerDistance = SquareRoot0(work->innerDistance);
        work->way.vx = work->fromOuter.vx - death_reaper_place.vx;
        work->way.vy = 0;
        work->way.vz = work->fromOuter.vz - death_reaper_place.vz;
        work->outerDistance = VectorNormal(&work->way, &work->way);
        work->outerDistance = SquareRoot0(work->outerDistance);
        work->way.vx = death_trail[oldest].inner.vx - death_reaper_place.vx;
        work->way.vy = 0;
        work->way.vz = death_trail[oldest].inner.vz - death_reaper_place.vz;
        work->innerStep = VectorNormal(&work->way, &work->way);
        work->innerStep = SquareRoot0(work->innerStep);
        work->way.vx = death_trail[oldest].outer.vx - death_reaper_place.vx;
        work->way.vy = 0;
        work->way.vz = death_trail[oldest].outer.vz - death_reaper_place.vz;
        work->outerStep = VectorNormal(&work->way, &work->way);
        work->outerStep = SquareRoot0(work->outerStep);
        work->way = death_trail[newest].way;
        work->nextWay = death_trail[oldest].way;
        mixed = AngleBetweenVectors(&work->way, &work->nextWay, &work->axis);
        steps = mixed >> 7;
        edge = 1;
        if (steps > 1) {
            work->innerDistance = (work->innerDistance - work->innerStep) / steps;
            work->outerDistance = (work->outerDistance - work->outerStep) / steps;
            work->innerStep = work->innerDistance;
            work->outerStep = work->outerDistance;
            work->fromInner.vx -= death_reaper_place.vx;
            work->fromInner.vz -= death_reaper_place.vz;
            work->fromOuter.vx -= death_reaper_place.vx;
            work->fromOuter.vz -= death_reaper_place.vz;
            work->inner.vy = work->outer.vy = work->fromInner.vy;
            for (i = 1; i < steps; i++) {
                work->inner.vx = work->fromInner.vx - (work->innerDistance * work->way.vx >> 12);
                work->inner.vz = work->fromInner.vz - (work->innerDistance * work->way.vz >> 12);
                work->outer.vx = work->fromOuter.vx - (work->outerDistance * work->way.vx >> 12);
                work->outer.vz = work->fromOuter.vz - (work->outerDistance * work->way.vz >> 12);
                work->innerDistance += work->innerStep;
                work->outerDistance += work->outerStep;
                BuildAxisAngleMatrix(i * 128, &work->turn, &work->axis);
                ApplyMatrixSV(&work->turn, &work->inner, &work->inner);
                ApplyMatrixSV(&work->turn, &work->outer, &work->outer);
                death_sweep_edges[edge].inner.vx = work->inner.vx + death_reaper_place.vx;
                death_sweep_edges[edge].inner.vz = work->inner.vz + death_reaper_place.vz;
                death_sweep_edges[edge].outer.vx = work->outer.vx + death_reaper_place.vx;
                death_sweep_edges[edge].outer.vz = work->outer.vz + death_reaper_place.vz;
                death_sweep_edges[edge].inner.vy = death_sweep_edges[edge].outer.vy = work->inner.vy;
                edge++;
            }
            steps--;
        } else {
            steps = 0;
        }
        death_sweep_edges[edge].inner = death_trail[oldest].inner;
        death_sweep_edges[edge].outer = death_trail[oldest].outer;
        steps += 2;
        death_trail[newest].inner.vx += work->way.vx * 800 >> 12;
        death_trail[newest].inner.vz += work->way.vz * 800 >> 12;
        death_trail[newest].outer.vx += work->way.vx * 1600 >> 12;
        death_trail[newest].outer.vz += work->way.vz * 1600 >> 12;
        work->lastColour = work->colour;
        part = 0x1000 / total * n;
        SetFarColor(120, 26, 26);
        DpqColor(COLOUR(work->baseColour), part, COLOUR(work->colour));
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        edge = 0x1000 / steps;
        mixed = work->lastColour;
        for (i = 1; i < steps; i++) {
            for (part = 0; part < EDGE_POINTS; part++) {
                work->lastScreen[part] = work->screen[part];
                work->lastDepths[part] = work->depths[part];
            }
            ProjectDeathSweepEdge(work, &death_sweep_edges[i].inner, &death_sweep_edges[i].outer);
            count = mixed;
            part = edge * i;
            SetFarColor(COLOUR(work->colour)->r, COLOUR(work->colour)->g, COLOUR(work->colour)->b);
            DpqColor(COLOUR(work->lastColour), part, COLOUR(mixed));
            DrawDeathSweepQuads(work, mixed, count);
        }
    }
}
