/* The two bands of light that wind around the way of the Spirit Lance. */
#include "spirit_lance.h"

/*
 * @routine m_wpsi 801B078C DrawSpiritLanceTrailSection
 * WHAT IT DOES: Draws one piece of the band behind the Spirit Lance as a shaded face with four corners.
 * HOW: The colour goes from the dark one at the end of the trail to the bright far colour at the lance. The two corners shared with the piece before
 *      keep the colour of that piece. The face is half clear. A piece without depth is left out.
 * Entry: the ribbon with its points on the screen, the pieces still to come, the number of all pieces. Exit: the packet pointer moves on.
 */
void DrawSpiritLanceTrailSection(RibbonWork *ribbon, s32 sectionsLeft, s32 sectionCount)
{
    POLY_G4 *packet;
    s32 brightness;
    s32 depth;
    u32 colour;
    u32 lastColour;

    brightness = 0x1000 / sectionCount * sectionsLeft;
    DpqColor(&ribbon->darkColour, brightness, &ribbon->edgeColour);
    colour = ribbon->edgeColour;
    lastColour = ribbon->lastEdgeColour;
    packet = cid_packet_pointer;
    depth = ribbon->lastEdgeDepth + ribbon->depth >> 3;
    if (depth > 0) {
        *(u32 *)&packet->x0 = ribbon->edgeScreenA;
        *(u32 *)&packet->x1 = ribbon->edgeScreenB;
        *(u32 *)&packet->x2 = ribbon->lastEdgeScreenA;
        *(u32 *)&packet->x3 = ribbon->lastEdgeScreenB;
        setColour0(packet, colour);
        setColour1(packet, colour);
        setColour2(packet, lastColour);
        setColour3(packet, lastColour);
        setlen(packet, 8);
        setcode(packet, 0x3A);
        addPrim(&battle_frame->depths[depth], packet);
        packet++;
    }
    cid_packet_pointer = packet;
}

/*
 * @routine m_wpsi 801B0A2C ClearSpiritLanceTrails
 * WHAT IT DOES: Empties the two trails of light behind the Spirit Lance.
 * HOW: Sets the three counters and the 24 pointers of both rings to 0.
 * Entry: nothing. Exit: the rings are empty.
 */
void ClearSpiritLanceTrails(void)
{
    s32 trail;
    s32 slot;

    for (trail = 0; trail < TRAILS; trail++) {
        spirit_lance_trail_rings[trail].nextSlot = spirit_lance_trail_rings[trail].oldestSlot = spirit_lance_trail_rings[trail].pointCount = 0;
        for (slot = 0; slot < TRAIL_POINTS; slot++) {
            spirit_lance_trail_rings[trail].points[slot] = NULL;
        }
    }
}

/*
 * @routine m_wpsi 801B0B00 DrawSpiritLanceTrail
 * WHAT IT DOES: Draws one of the two bands of light that wind around the way of the Spirit Lance.
 * HOW: Each frame puts four points between the last place of the lance and its present one into the ring of the trail. Then it goes from the newest
 *      point back to the oldest and joins their neighbours with pieces of a band. Each piece sits at a distance from the way and is turned about
 *      it. Distance, turn and width change from piece to piece, so the band winds and widens. It is moved back along the flight by a fixed length.
 *      From frame 13 on the trail loses two points a frame. The task ends when fewer than two are left, or on frame 30.
 * Entry: nothing; the running task has the number of the trail in target. Exit: the packet pointer moves on.
 */
void DrawSpiritLanceTrail(void)
{
    MovingEffectTask *task;
    RibbonWork *ribbon;
    SpiritLanceTrailRing *ring;
    SpiritLanceTrailLook *look;
    SVECTOR *points;
    SVECTOR *point;
    s32 backShift;
    s32 sections;
    s32 section;
    s32 slot;
    s32 olderSlot;
    s32 roll;

    task = &effect_tasks[current_effect_task];
    ribbon = RIBBON;
    ring = &spirit_lance_trail_rings[task->target];
    look = &spirit_lance_trail_looks[task->target];
    points = spirit_lance_trail_points[task->target];
    if (!battle_paused) {
        ribbon->corner0 = spirit_lance_place;
        ribbon->corner1 = cid_throw_last_place;
        ribbon->corner2.vx = ribbon->corner0.vx + ribbon->corner1.vx >> 1;
        ribbon->corner2.vy = ribbon->corner0.vy + ribbon->corner1.vy >> 1;
        ribbon->corner2.vz = ribbon->corner0.vz + ribbon->corner1.vz >> 1;
        points[ring->nextSlot].vx = ribbon->corner2.vx + ribbon->corner1.vx >> 1;
        points[ring->nextSlot].vy = ribbon->corner2.vy + ribbon->corner1.vy >> 1;
        points[ring->nextSlot].vz = ribbon->corner2.vz + ribbon->corner1.vz >> 1;
        AddSpiritLanceTrailPoint(ring, &points[ring->nextSlot]);
        points[ring->nextSlot] = ribbon->corner2;
        AddSpiritLanceTrailPoint(ring, &points[ring->nextSlot]);
        points[ring->nextSlot].vx = ribbon->corner2.vx + ribbon->corner0.vx >> 1;
        points[ring->nextSlot].vy = ribbon->corner2.vy + ribbon->corner0.vy >> 1;
        points[ring->nextSlot].vz = ribbon->corner2.vz + ribbon->corner0.vz >> 1;
        AddSpiritLanceTrailPoint(ring, &points[ring->nextSlot]);
        points[ring->nextSlot] = ribbon->corner0;
        AddSpiritLanceTrailPoint(ring, &points[ring->nextSlot]);
    }
    slot = AngleBetweenVectors(&cid_throw_model_axis, &cid_throw_direction, &ribbon->axis);
    BuildAxisAngleMatrix(slot, &ribbon->aim, &ribbon->axis);
    ApplyMatrixLV(&ribbon->aim, &cid_throw_model_axis, &ribbon->along);
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    SetFarColor(look->brightRed, look->brightGreen, look->brightBlue);
    ribbon->darkColour = ribbon->edgeColour = *(u32 *)&look->darkColour;
    roll = look->startRoll + task->frame * look->rollStep;
    ribbon->offset = look->startOffset;
    ribbon->width = look->startWidth;
    backShift = look->backShift;
    sections = ring->pointCount - 1;
    slot = ring->nextSlot - 1;
    if (slot < 0) {
        slot = TRAIL_POINTS - 1;
    }
    ribbon->start = *ring->points[slot];
    ribbon->start.vx += -backShift * ribbon->along.vx >> 12;
    ribbon->start.vy += -backShift * ribbon->along.vy >> 12;
    ribbon->start.vz += -backShift * ribbon->along.vz >> 12;
    ProjectSpiritLanceTrailEdge(ribbon, &ribbon->start, &ribbon->start);
    for (section = 1; section <= sections; slot--, section++) {
        if (slot < 0) {
            slot = TRAIL_POINTS - 1;
        }
        olderSlot = slot - 1;
        if (olderSlot < 0) {
            olderSlot = TRAIL_POINTS - 1;
        }
        roll += look->sectionRoll;
        ribbon->start.vx = 0;
        ribbon->start.vy = ribbon->offset;
        ribbon->start.vz = backShift;
        ribbon->turn.vz = roll - ribbon->width;
        RotMatrixYXZ(&ribbon->turn, &ribbon->roll);
        ApplyMatrixSV(&ribbon->roll, &ribbon->start, &ribbon->end);
        ApplyMatrixSV(&ribbon->aim, &ribbon->end, &ribbon->end);
        ribbon->turn.vz = roll + ribbon->width;
        RotMatrixYXZ(&ribbon->turn, &ribbon->roll);
        ApplyMatrixSV(&ribbon->roll, &ribbon->start, &ribbon->start);
        ApplyMatrixSV(&ribbon->aim, &ribbon->start, &ribbon->start);
        ribbon->offset += look->sectionOffset;
        ribbon->width += look->sectionWidth;
        point = ring->points[olderSlot];
        ribbon->start.vx += point->vx;
        ribbon->start.vy += point->vy;
        ribbon->start.vz += point->vz;
        ribbon->end.vx += point->vx;
        ribbon->end.vy += point->vy;
        ribbon->end.vz += point->vz;
        ribbon->lastEdgeScreenA = ribbon->edgeScreenA;
        ribbon->lastEdgeScreenB = ribbon->edgeScreenB;
        ribbon->lastEdgeDepth = ribbon->depth;
        ribbon->lastEdgeColour = ribbon->edgeColour;
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        ProjectSpiritLanceTrailEdge(ribbon, &ribbon->start, &ribbon->end);
        DrawSpiritLanceTrailSection(ribbon, sections - section, sections);
    }
    if (task->frame >= END_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame > 12) {
            ring->pointCount -= 2;
        }
        if (ring->pointCount < 2) {
            task->state = -1;
        }
        task->frame++;
    }
}
