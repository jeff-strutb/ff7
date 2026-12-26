/* The light at the tip of the staff of the summon Ramuh, just before the judgment bolts. */
#include "ramuh.h"

#define GLOW_SLICES 16
#define GLOW_RADIUS 1600

/*
 * @routine m_lamu 801B24A8 DrawRamuhStaffGlow
 * WHAT IT DOES: Draws a round glow in the plane of the matrix that is set.
 * HOW: Sixteen shaded triangles around the middle, which has the colour given; the edge is black. They lie behind all else.
 * Entry: the colour and the kind of the packets in one word. Exit: the triangles in the picture.
 */
void DrawRamuhStaffGlow(u32 colour)
{
    SVECTOR *point;
    u32 *middle;
    u32 *edge;
    POLY_G3 *slice;
    s32 angle;
    s32 i;
    s32 cue;
    s32 flag;

    point = (SVECTOR *)0x1F800000;
    middle = (u32 *)(point + 1);
    edge = middle + 1;
    angle = 0;
    point->vx = 0;
    point->vy = 0;
    point->vz = 0;
    RotTransPers(point, middle, &cue, &flag);
    point->vy = GLOW_RADIUS;
    RotTransPers(point, edge, &cue, &flag);
    slice = battle_packet_pointer;
    for (i = 0; i < GLOW_SLICES; i++) {
        angle += 0x1000 / GLOW_SLICES;
        slice->tag = 0x06000000;
        setColour0(slice, colour);
        *(u32 *)&slice->r1 = *(u32 *)&slice->r2 = 0;
        *(u32 *)&slice->x0 = *middle;
        *(u32 *)&slice->x1 = *edge;
        point->vx = rsin(angle) * GLOW_RADIUS >> 12;
        point->vy = rcos(angle) * GLOW_RADIUS >> 12;
        RotTransPers(point, edge, &cue, &flag);
        *(u32 *)&slice->x2 = *edge;
        AddPrim(&battle_frame->behind, slice);
        slice++;
    }
    battle_packet_pointer = slice;
}

/*
 * @routine m_lamu 801B2640 DrawRamuhStaffBurst
 * WHAT IT DOES: A task that draws the lightning that bursts from the tip of the staff.
 * HOW: Grows for five frames, behind all else, and takes the pictures of its animation in turn.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawRamuhStaffBurst(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 size;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 5) {
        size = frame * 0x800 / 5;
    } else {
        task->state = -1;
        return;
    }
    PlaceScaledBillboard(&task->place, size, 0);
    ramuh_staff_burst_request.frame = task->frame % ramuh_shock_animation.frames;
    battle_packet_pointer = DrawRamuhBurstFrame(&ramuh_staff_burst_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_lamu 801B275C RunRamuhStaffGlow
 * WHAT IT DOES: A task that draws the glow around the tip of the staff.
 * HOW: Grows for ten frames, then stays as large and fades out in five. The colour has no blue.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void RunRamuhStaffGlow(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 size;
    s32 colour;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 10) {
        size = frame * 0x800 / 5;
        colour = 0x3200FFFF;
    } else {
        frame -= 10;
        if (frame < 5) {
            colour = frame * -255 / 5 + 255;
            colour = colour << 8 | 0x32000000 | colour;
            size = 0x2000;
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&task->place, size, 0);
    DrawRamuhStaffGlow(colour);
    if (!battle_paused) {
        task->frame++;
    }
}
