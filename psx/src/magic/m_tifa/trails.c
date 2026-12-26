/* The trails that Tifa's hands and feet leave: bands of light from three lines of points, a middle one that is bright and two dark sides. */
#include "tifa.h"

/* One byte of a colour that is kept as a word. */
#define RED(colour) (((CVECTOR *)&(colour))->r)
#define GREEN(colour) (((CVECTOR *)&(colour))->g)
#define BLUE(colour) (((CVECTOR *)&(colour))->b)

/*
 * @routine m_tifa 801B0D40 DrawBeatRushTrailStep
 * WHAT IT DOES: Draws one step of a trail: two quads side by side that meet in the middle line.
 * HOW: The colours of the sides and of the middle go towards their far colours the nearer the step is to the end. The colours
 *      of the step before are in the work record, as are its three points on the screen. Both quads are half clear. Their place in the order
 *      comes from the depths of the two steps.
 * Entry: the work record, the step, 1 or more, how many there are. Exit: the packet pointer moves on.
 */
void DrawBeatRushTrailStep(TrailWork *work, s32 step, s32 steps)
{
    POLY_G4 *packet;
    s32 fade;
    s32 depth;
    u32 edge;
    u32 lastEdge;
    u32 middle;
    u32 lastMiddle;

    fade = 0x1000 / steps * step;
    SetFarColor(RED(work->edgeFarColour), GREEN(work->edgeFarColour), BLUE(work->edgeFarColour));
    DpqColor(&work->edgeColour, fade, &work->edgeBlended);
    edge = work->edgeBlended;
    lastEdge = work->lastEdgeBlended;
    SetFarColor(RED(work->middleFarColour), GREEN(work->middleFarColour), BLUE(work->middleFarColour));
    DpqColor(&work->middleColour, fade, &work->middleBlended);
    middle = work->middleBlended;
    lastMiddle = work->lastMiddleBlended;
    packet = tifa_next_packet;
    depth = work->depth + work->lastDepth >> 3;
    *(u32 *)&packet->x0 = work->screen[0];
    *(u32 *)&packet->x1 = work->screen[2];
    *(u32 *)&packet->x2 = work->lastScreen[0];
    *(u32 *)&packet->x3 = work->lastScreen[2];
    setColour0(packet, edge);
    setColour1(packet, middle);
    setColour2(packet, lastEdge);
    setColour3(packet, lastMiddle);
    setlen(packet, 8);
    setcode(packet, 0x3A);
    addPrim(&battle_frame->depths[depth], packet);
    packet++;
    *(u32 *)&packet->x0 = work->screen[2];
    *(u32 *)&packet->x1 = work->screen[1];
    *(u32 *)&packet->x2 = work->lastScreen[2];
    *(u32 *)&packet->x3 = work->lastScreen[1];
    setColour0(packet, middle);
    setColour1(packet, edge);
    setColour2(packet, lastMiddle);
    setColour3(packet, lastEdge);
    setlen(packet, 8);
    setcode(packet, 0x3A);
    addPrim(&battle_frame->depths[depth], packet);
    packet++;
    tifa_next_packet = packet;
}

/*
 * @routine m_tifa 801B0F3C TrailFlatStepDraw
 * WHAT IT DOES: Draws one step of a trail that has only its two sides: one quad of one colour across. Nothing known calls it.
 * HOW: As the step with a middle line, with one colour for each end.
 * Entry: the work record, the step, 1 or more, how many there are. Exit: the packet pointer moves on.
 */
void TrailFlatStepDraw(TrailWork *work, s32 step, s32 steps)
{
    POLY_G4 *packet;
    s32 fade;
    s32 depth;
    u32 edge;
    u32 lastEdge;

    fade = 0x1000 / steps * step;
    SetFarColor(RED(work->edgeFarColour), GREEN(work->edgeFarColour), BLUE(work->edgeFarColour));
    DpqColor(&work->edgeColour, fade, &work->edgeBlended);
    edge = work->edgeBlended;
    lastEdge = work->lastEdgeBlended;
    packet = tifa_next_packet;
    depth = work->depth + work->lastDepth >> 3;
    *(u32 *)&packet->x0 = work->screen[0];
    *(u32 *)&packet->x1 = work->screen[1];
    *(u32 *)&packet->x2 = work->lastScreen[0];
    *(u32 *)&packet->x3 = work->lastScreen[1];
    setColour0(packet, edge);
    setColour1(packet, edge);
    setColour2(packet, lastEdge);
    setColour3(packet, lastEdge);
    setlen(packet, 8);
    setcode(packet, 0x3A);
    addPrim(&battle_frame->depths[depth], packet);
    packet++;
    tifa_next_packet = packet;
}

/*
 * @routine m_tifa 801B1180 TransformBeatRushPoints
 * WHAT IT DOES: Puts the three points of a trail's step on the screen.
 * HOW: The view must have been set. The depth is that of the last point.
 * Entry: the work record, the points of the two sides and of the middle. Exit: the work record's screen points and depth.
 */
void TransformBeatRushPoints(TrailWork *work, SVECTOR *side, SVECTOR *otherSide, SVECTOR *middle)
{
    gte_ldv3(side, otherSide, middle);
    gte_rtpt();
    gte_stsxy3(&work->screen[0], &work->screen[1], &work->screen[2]);
    gte_stszotz(&work->depth);
}

/*
 * @routine m_tifa 801B1DB0 SomersaultTrailPointAdd
 * WHAT IT DOES: Adds a point to one line of a trail, with points in between when the foot has gone far round its middle.
 * HOW: Measures the last point and the new one from the middle: their distances and the angle between them. For every full step
 *      of the given angle a point is set by turning the last way round the axis, its distance going evenly from the old one to
 *      the new one. Used by the somersault.
 * Entry: the line, its points, the new point, the middle, the angle of one step. Exit: nothing.
 */
void SomersaultTrailPointAdd(TrailRing *ring, SVECTOR *points, SVECTOR *point, SVECTOR *middle, s32 angle)
{
    s32 spare[6];               /* not used */
    VECTOR lastWay;
    VECTOR way;
    VECTOR axis;
    VECTOR turned;
    MATRIX turn;
    SVECTOR *last;
    s32 distance;
    s32 distanceStep;
    s32 newDistance;
    s32 pieces;
    s32 i;

    if (ring->count) {
        last = ring->points[ring->last];
        lastWay.vx = last->vx - middle->vx;
        lastWay.vy = last->vy - middle->vy;
        lastWay.vz = last->vz - middle->vz;
        distance = VectorNormal(&lastWay, &lastWay);
        distance = SquareRoot0(distance);
        way.vx = point->vx - middle->vx;
        way.vy = point->vy - middle->vy;
        way.vz = point->vz - middle->vz;
        newDistance = VectorNormal(&way, &way);
        newDistance = SquareRoot0(newDistance);
        pieces = AngleBetweenVectors(&lastWay, &way, &axis) / angle;
        if (pieces > 1) {
            i = 1;
            if (pieces > 3) {
                pieces--;
            }
            distanceStep = (newDistance - distance) / pieces;
            for (; i < pieces; i++) {
                BuildAxisAngleMatrix(i * angle, &turn, &axis);
                ApplyMatrixLV(&turn, &lastWay, &turned);
                distance += distanceStep;
                points[ring->head].vx = (distance * turned.vx >> 12) + middle->vx;
                points[ring->head].vy = (distance * turned.vy >> 12) + middle->vy;
                points[ring->head].vz = (distance * turned.vz >> 12) + middle->vz;
                AddTifaTrailRecordPoint(ring, &points[ring->head]);
            }
        }
    }
    points[ring->head] = *point;
    AddTifaTrailRecordPoint(ring, &points[ring->head]);
}

/*
 * @routine m_tifa 801B2094 WaterkickTrailPointAdd
 * WHAT IT DOES: Adds a point to one line of a trail, with points in between when the foot has gone far round its middle.
 * HOW: Measures the last point and the new one from the middle: their distances and the angle between them. For every full step
 *      of the given angle a point is set by turning the last way round the axis, its distance going evenly from the old one to
 *      the new one. Used by the water kick.
 * Entry: the line, its points, the new point, the middle, the angle of one step. Exit: nothing.
 */
void WaterkickTrailPointAdd(TrailRing *ring, SVECTOR *points, SVECTOR *point, SVECTOR *middle, s32 angle)
{
    s32 spare[6];               /* not used */
    VECTOR lastWay;
    VECTOR way;
    VECTOR axis;
    VECTOR turned;
    MATRIX turn;
    SVECTOR *last;
    s32 distance;
    s32 distanceStep;
    s32 newDistance;
    s32 pieces;
    s32 i;

    if (ring->count) {
        last = ring->points[ring->last];
        lastWay.vx = last->vx - middle->vx;
        lastWay.vy = last->vy - middle->vy;
        lastWay.vz = last->vz - middle->vz;
        distance = VectorNormal(&lastWay, &lastWay);
        distance = SquareRoot0(distance);
        way.vx = point->vx - middle->vx;
        way.vy = point->vy - middle->vy;
        way.vz = point->vz - middle->vz;
        newDistance = VectorNormal(&way, &way);
        newDistance = SquareRoot0(newDistance);
        pieces = AngleBetweenVectors(&lastWay, &way, &axis) / angle;
        if (pieces > 1) {
            i = 1;
            if (pieces > 3) {
                pieces--;
            }
            distanceStep = (newDistance - distance) / pieces;
            for (; i < pieces; i++) {
                BuildAxisAngleMatrix(i * angle, &turn, &axis);
                ApplyMatrixLV(&turn, &lastWay, &turned);
                distance += distanceStep;
                points[ring->head].vx = (distance * turned.vx >> 12) + middle->vx;
                points[ring->head].vy = (distance * turned.vy >> 12) + middle->vy;
                points[ring->head].vz = (distance * turned.vz >> 12) + middle->vz;
                AddTifaTrailRecordPoint(ring, &points[ring->head]);
            }
        }
    }
    points[ring->head] = *point;
    AddTifaTrailRecordPoint(ring, &points[ring->head]);
}
