/* The trails of the summon Hades: the last places something went through, and the ribbons of light drawn along them. */
#include "hades.h"
#include "gte.h"

/* A point of a drawing command, set as one word. */
#define setPoint0(p, xy) (*(u32 *)&(p)->x0 = (xy))
#define setPoint1(p, xy) (*(u32 *)&(p)->x1 = (xy))
#define setPoint2(p, xy) (*(u32 *)&(p)->x2 = (xy))
#define setPoint3(p, xy) (*(u32 *)&(p)->x3 = (xy))

extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);

/*
 * @routine m_hades 801B2B80 DrawHadesBandPiece
 * WHAT IT DOES: Draws one piece of a band of light, whose two edges have colours of their own.
 * HOW: The farther along the band, the more both colours go to their end. The piece lies between the edge drawn last and
 *      the one before, half clear, at the middle of their depths. At depth 0 it is left out.
 * Entry: the working memory, which piece it is, how many there are. Exit: the packet pointer moves on.
 */
void DrawHadesBandPiece(HadesWork *work, s32 piece, s32 pieces)
{
    POLY_G4 *packet;
    s32 amount;
    s32 depth;
    u32 outerNow, outerLast;
    u32 innerNow, innerLast;

    amount = 0x1000 / pieces * piece;
    SetFarColor(work->outer.end.part.r, work->outer.end.part.g, work->outer.end.part.b);
    DpqColor(&work->outer.start.part, amount, &work->outer.now.part);
    outerNow = work->outer.now.word;
    outerLast = work->outer.last.word;
    SetFarColor(work->inner.end.part.r, work->inner.end.part.g, work->inner.end.part.b);
    DpqColor(&work->inner.start.part, amount, &work->inner.now.part);
    innerNow = work->inner.now.word;
    innerLast = work->inner.last.word;
    packet = battle_packet_pointer;
    depth = (work->depth + work->lastDepth) >> 1 >> 2;
    if (depth > 0) {
        setPoint0(packet, work->screen[0]);
        setPoint1(packet, work->screen[1]);
        setPoint2(packet, work->lastScreen[0]);
        setPoint3(packet, work->lastScreen[1]);
        setColour0(packet, outerNow);
        setColour1(packet, innerNow);
        setColour2(packet, outerLast);
        setColour3(packet, innerLast);
        setlen(packet, 8);
        setcode(packet, 0x3A);
        addPrim(&battle_frame->depths[depth], packet);
        packet++;
    }
    battle_packet_pointer = packet;
}

/*
 * @routine m_hades 801B2D04 DrawHadesWallPiece
 * WHAT IT DOES: Draws one storey of the wall of light: a ring of quads between two rings of points.
 * HOW: The farther along the wall, the more its colour goes to its end. Each quad has a depth of its own and is left out at
 *      depth 0.
 * Entry: the working memory, which storey it is, how many there are, the sides of the ring. Exit: the packet pointer moves on.
 */
void DrawHadesWallPiece(HadesWork *work, s32 piece, s32 pieces, s32 sides)
{
    POLY_G4 *packet;
    s32 depth;
    s32 i;                      /* how far the colour goes, then a side */
    s32 next;
    u32 now;
    u32 last;

    i = 0x1000 / pieces * piece;
    SetFarColor(work->outer.end.part.r, work->outer.end.part.g, work->outer.end.part.b);
    DpqColor(&work->outer.start.part, i, &work->outer.now.part);
    packet = battle_packet_pointer;
    now = work->outer.now.word;
    last = work->outer.last.word;
    for (i = 0; i < sides; i++) {
        next = i + 1;
        if (next >= sides) {
            next = 0;
        }
        depth = (wall_points[i].depth + wall_points[next].depth) >> 1 >> 2;
        if (depth > 0) {
            setPoint0(packet, wall_screen_now[i]);
            setPoint1(packet, wall_screen_now[next]);
            setPoint2(packet, wall_screen_last[i]);
            setPoint3(packet, wall_screen_last[next]);
            setColour0(packet, now);
            setColour1(packet, now);
            setColour2(packet, last);
            setColour3(packet, last);
            setlen(packet, 8);
            setcode(packet, 0x3A);
            addPrim(&battle_frame->depths[depth], packet);
            packet++;
        }
    }
    battle_packet_pointer = packet;
}

/*
 * @routine m_hades 801B2ED4 DrawHadesRibbonPiece
 * WHAT IT DOES: Draws one piece of a ribbon with three edges, two quads side by side. Only a task that nothing starts
 *      uses it.
 * HOW: The first colour is that of both outer edges, the second that of the middle. The rest is as for the band.
 * Entry: the working memory, which piece it is, how many there are. Exit: the packet pointer moves on.
 */
void DrawHadesRibbonPiece(HadesWork *work, s32 piece, s32 pieces)
{
    POLY_G4 *packet;
    s32 amount;
    s32 depth;
    u32 outerNow, outerLast;
    u32 innerNow, innerLast;

    amount = 0x1000 / pieces * piece;
    SetFarColor(work->outer.end.part.r, work->outer.end.part.g, work->outer.end.part.b);
    DpqColor(&work->outer.start.part, amount, &work->outer.now.part);
    outerNow = work->outer.now.word;
    outerLast = work->outer.last.word;
    SetFarColor(work->inner.end.part.r, work->inner.end.part.g, work->inner.end.part.b);
    DpqColor(&work->inner.start.part, amount, &work->inner.now.part);
    innerNow = work->inner.now.word;
    innerLast = work->inner.last.word;
    packet = battle_packet_pointer;
    depth = (work->depth + work->lastDepth) >> 1 >> 2;
    if (depth > 0) {
        setPoint0(packet, work->screen[0]);
        setPoint1(packet, work->screen[2]);
        setPoint2(packet, work->lastScreen[0]);
        setPoint3(packet, work->lastScreen[2]);
        setColour0(packet, outerNow);
        setColour1(packet, innerNow);
        setColour2(packet, outerLast);
        setColour3(packet, innerLast);
        setlen(packet, 8);
        setcode(packet, 0x3A);
        addPrim(&battle_frame->depths[depth], packet);
        packet++;
        setPoint0(packet, work->screen[2]);
        setPoint1(packet, work->screen[1]);
        setPoint2(packet, work->lastScreen[2]);
        setPoint3(packet, work->lastScreen[1]);
        setColour0(packet, innerNow);
        setColour1(packet, outerNow);
        setColour2(packet, innerLast);
        setColour3(packet, outerLast);
        setlen(packet, 8);
        setcode(packet, 0x3A);
        addPrim(&battle_frame->depths[depth], packet);
        packet++;
    }
    battle_packet_pointer = packet;
}

/*
 * @routine m_hades 801B30D0 DrawHadesShaftPiece
 * WHAT IT DOES: Draws one piece of a shaft of light, a ribbon of one colour.
 * HOW: The farther along the shaft, the more the colour goes to its end. The rest is as for the band.
 * Entry: the working memory, which piece it is, how many there are. Exit: the packet pointer moves on.
 */
void DrawHadesShaftPiece(HadesWork *work, s32 piece, s32 pieces)
{
    POLY_G4 *packet;
    s32 amount;
    s32 depth;
    u32 now;
    u32 last;

    amount = 0x1000 / pieces * piece;
    SetFarColor(work->outer.end.part.r, work->outer.end.part.g, work->outer.end.part.b);
    DpqColor(&work->outer.start.part, amount, &work->outer.now.part);
    packet = battle_packet_pointer;
    now = work->outer.now.word;
    last = work->outer.last.word;
    depth = (work->depth + work->lastDepth) >> 1 >> 2;
    if (depth > 0) {
        setPoint0(packet, work->screen[0]);
        setPoint1(packet, work->screen[1]);
        setPoint2(packet, work->lastScreen[0]);
        setPoint3(packet, work->lastScreen[1]);
        setColour0(packet, now);
        setColour1(packet, now);
        setColour2(packet, last);
        setColour3(packet, last);
        setlen(packet, 8);
        setcode(packet, 0x3A);
        addPrim(&battle_frame->depths[depth], packet);
        packet++;
    }
    battle_packet_pointer = packet;
}

/*
 * @routine m_hades 801B3218 DrawHadesTrailLine
 * WHAT IT DOES: Draws a half clear line of one colour between two points. Nothing is known to call it.
 * HOW: The geometry processor must hold the matrix already. The line takes the depth of its first point.
 * Entry: the two points, the colour. Exit: the packet pointer moves on.
 */
void DrawHadesTrailLine(SVECTOR *from, SVECTOR *to, u32 colour)
{
    s32 cue;
    s32 flag;
    LINE_G2 *packet;
    s32 depth;

    packet = battle_packet_pointer;
    depth = RotTransPers(from, (u32 *)&packet->x0, &cue, &flag);
    RotTransPers(to, (u32 *)&packet->x1, &cue, &flag);
    setColour0(packet, colour);
    setColour1(packet, colour);
    setlen(packet, 4);
    setcode(packet, 0x52);
    addPrim(&battle_frame->depths[depth >> 2], packet);
    packet++;
    battle_packet_pointer = packet;
}

/*
 * @routine m_hades 801B32FC ProjectHadesRibbonEdge
 * WHAT IT DOES: Brings three points across a ribbon to the screen.
 * HOW: The depth kept is a quarter of the third point's.
 * Entry: the working memory, the three points. Exit: the places on the screen and the depth, in the working memory.
 */
void ProjectHadesRibbonEdge(HadesWork *work, SVECTOR *a, SVECTOR *b, SVECTOR *c)
{
    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stsxy3(&work->screen[0], &work->screen[1], &work->screen[2]);
    gte_stszotz(&work->depth);
}

/*
 * @routine m_hades 801B3354 ProjectHadesWallRing
 * WHAT IT DOES: Brings the points of a ring to the screen.
 * HOW: One after the other. A point's depth is kept beside it once the next one is through.
 * Entry: the working memory, how many points. Exit: the places on the screen and the depths, in the ring's tables.
 */
void ProjectHadesWallRing(HadesWork *work, s32 sides)
{
    s32 i;

    gte_ldv0(&wall_points[0]);
    gte_rtps();
    gte_stsxy(&wall_screen_now[0]);
    gte_stszotz(&work->depth);
    for (i = 1; i < sides; i++) {
        gte_ldv0(&wall_points[i]);
        gte_rtps();
        wall_points[i - 1].depth = work->depth;
        gte_stsxy(&wall_screen_now[i]);
        gte_stszotz(&work->depth);
    }
    wall_points[i - 1].depth = work->depth;
}

/*
 * @routine m_hades 801B3434 PlaceHadesWallRing
 * WHAT IT DOES: Places the points of a flat ring round a middle.
 * HOW: Turns an arm as long as the radius from one side to the next.
 * Entry: the working memory, the middle, how many points, the radius. Exit: the points, in the ring's table.
 */
void PlaceHadesWallRing(HadesWork *work, SVECTOR *middle, s32 sides, s16 radius)
{
    s32 i;
    s32 step;

    step = 0x1000 / sides;
    work->edge[0].vx = work->edge[0].vy = 0;
    work->edge[0].vz = radius;
    work->turn.vx = work->turn.vy = work->turn.vz = 0;
    for (i = 0; i < sides; i++) {
        work->turn.vy += step;
        RotMatrix(&work->turn, &work->matrix);
        ApplyMatrixSV(&work->matrix, &work->edge[0], &work->edge[1]);
        wall_points[i].x = middle->vx + work->edge[1].vx;
        wall_points[i].y = middle->vy + work->edge[1].vy;
        wall_points[i].z = middle->vz + work->edge[1].vz;
    }
}

/*
 * @routine m_hades 801B3578 ClearHadesTrails
 * WHAT IT DOES: Empties all trails. Nothing is known to call it.
 * HOW: Their sizes are cleared too, so each trail would need its size again.
 * Entry: nothing. Exit: nothing.
 */
void ClearHadesTrails(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < TRAILS; i++) {
        trails[i].next = trails[i].first = trails[i].count = trails[i].size = 0;
        trails[i].last = -1;
        for (j = 0; j < TRAIL_POINTS; j++) {
            trails[i].points[j] = NULL;
        }
    }
}

/*
 * @routine m_hades 801B35F0 AddHadesTrailPoint
 * WHAT IT DOES: Adds a point to a trail.
 * HOW: The trail goes round in its table. When it is full, the oldest point falls out.
 * Entry: the trail, the point, which must stay where it is. Exit: nothing.
 */
void AddHadesTrailPoint(HadesTrail *trail, SVECTOR *point)
{
    s32 next;
    s32 first;
    s32 count;
    s32 size;

    trail->last = trail->next;
    next = trail->last;
    first = trail->first;
    count = trail->count;
    size = trail->size;
    trail->points[next] = point;
    next++;
    count++;
    if (next >= size) {
        next = 0;
    }
    if (count >= size) {
        count = size;
    }
    if (next == first) {
        first++;
        count--;
        if (first >= size) {
            first = 0;
        }
    }
    trail->next = next;
    trail->first = first;
    trail->count = count;
    trail->size = size;
}
