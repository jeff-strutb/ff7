/* The discs and rings of light that turn their face to the camera, and their points. */
#include "tifa.h"

extern SVECTOR light_ring_outer_points[RING_POINTS];
extern SVECTOR light_ring_inner_points[RING_POINTS];

/*
 * @routine m_tifa 801B18C4 DrawTifaDisc
 * WHAT IT DOES: Draws a disc of light: one colour in the middle, another at the edge.
 * HOW: The view must have been set. Triangles go round from the middle; the last one ends at the first point again. All are half clear and
 *      lie at the depth of the middle.
 * Entry: the work record, how many corners, the colours of the middle and of the edge. Exit: the packet pointer moves on.
 */
void DrawTifaDisc(DiscWork *work, s32 corners, u32 colour, u32 edgeColour)
{
    POLY_G3 *packet;
    s32 i;

    work->origin.vx = work->origin.vy = work->origin.vz = 0;
    gte_ldv0(&work->origin);
    gte_rtps();
    gte_stsxy(&work->middle);
    gte_stszotz(&work->depth);
    packet = tifa_next_packet;
    gte_ldv0(light_disc_points);
    gte_rtps();
    gte_stsxy(&work->outer);
    for (i = 1; i <= corners; i++) {
        work->lastOuter = work->outer;
        gte_ldv0(i == corners ? light_disc_points : &light_disc_points[i]);
        gte_rtps();
        gte_stsxy(&work->outer);
        *(u32 *)&packet->x0 = work->middle;
        *(u32 *)&packet->x1 = work->outer;
        *(u32 *)&packet->x2 = work->lastOuter;
        setColour0(packet, colour);
        setColour2(packet, edgeColour);
        setColour1(packet, edgeColour);
        setlen(packet, 6);
        setcode(packet, 0x32);
        addPrim(&battle_frame->depths[work->depth >> 2], packet);
        packet++;
    }
    tifa_next_packet = packet;
}

/*
 * @routine m_tifa 801B1A38 DrawTifaRing
 * WHAT IT DOES: Draws a ring of light: one colour at the outer edge, another at the inner one.
 * HOW: The view must have been set. Quads go round between the points of the two circles; the last one ends at the first points
 *      again. All are half clear and lie at the depth of the first inner point.
 * Entry: the work record, how many corners, the colours of the outer and of the inner edge. Exit: the packet pointer moves on.
 */
void DrawTifaRing(DiscWork *work, s32 corners, u32 colour, u32 innerColour)
{
    POLY_G4 *packet;
    s32 i;

    packet = tifa_next_packet;
    gte_ldv0(light_ring_outer_points);
    gte_rtps();
    gte_stsxy(&work->outer);
    gte_ldv0(light_ring_inner_points);
    gte_rtps();
    gte_stsxy(&work->inner);
    gte_stszotz(&work->depth);
    for (i = 1; i <= corners; i++) {
        work->lastOuter = work->outer;
        work->lastInner = work->inner;
        gte_ldv0(i == corners ? light_ring_outer_points : &light_ring_outer_points[i]);
        gte_rtps();
        gte_stsxy(&work->outer);
        gte_ldv0(i == corners ? light_ring_inner_points : &light_ring_inner_points[i]);
        gte_rtps();
        gte_stsxy(&work->inner);
        *(u32 *)&packet->x0 = work->lastOuter;
        *(u32 *)&packet->x1 = work->outer;
        *(u32 *)&packet->x2 = work->lastInner;
        *(u32 *)&packet->x3 = work->inner;
        setColour0(packet, setColour1(packet, colour));
        setColour2(packet, setColour3(packet, innerColour));
        setlen(packet, 8);
        setcode(packet, 0x3A);
        addPrim(&battle_frame->depths[work->depth >> 2], packet);
        packet++;
    }
    tifa_next_packet = packet;
}

/*
 * @routine m_tifa 801B1BEC MakeTifaCirclePoints
 * WHAT IT DOES: Makes the points of the disc.
 * HOW: They lie on a circle at even angles, flat in front of the camera.
 * Entry: how many, the radius. Exit: the points.
 */
void MakeTifaCirclePoints(s32 corners, s32 radius)
{
    s32 step;
    s32 i;

    step = 0x1000 / corners;
    for (i = 0; i < corners; i++) {
        light_disc_points[i].vx = radius * rcos(i * step) >> 12;
        light_disc_points[i].vy = radius * rsin(i * step) >> 12;
        light_disc_points[i].vz = 0;
    }
}

/*
 * @routine m_tifa 801B1CD8 MakeTifaRingPoints
 * WHAT IT DOES: Makes the points of one edge of the ring.
 * HOW: As for the disc.
 * Entry: how many, the radius, the place for the points. Exit: the points.
 */
void MakeTifaRingPoints(s32 corners, s32 radius, SVECTOR *points)
{
    s32 step;
    s32 i;

    step = 0x1000 / corners;
    for (i = 0; i < corners; i++) {
        points[i].vx = radius * rcos(i * step) >> 12;
        points[i].vy = radius * rsin(i * step) >> 12;
        points[i].vz = 0;
    }
}
