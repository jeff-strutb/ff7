/* The copy of the stage's ground in the texture memory: the ground that breaks and the slab have it for their texture. */
#include "titan.h"

/*
 * @routine m_titan 801B2D88 CopyTitanGroundTextures
 * WHAT IT DOES: Draws the stage's ground, seen straight from above, into a piece of the texture memory.
 * HOW: The scene's place is taken from the view's; when Titan is turned round, the other of the two matrices is used and the view is not negated.
 *      The commands go in front of an order list, so they run in the opposite order: the corner and the area are set, a rectangle clears it, the
 *      ground is drawn with the middle of the area as its centre, a half clear quad adds the picture to itself, and the normal drawing settings
 *      come back.
 * Entry: where to look from, the area. Exit: the packet pointer moves on.
 */
void CopyTitanGroundTextures(SVECTOR *view, RECT *area)
{
    s32 x;
    s32 y;
    MATRIX *matrix;

    if (!titan_scene_turn.vy) {
        titan_view_matrix_a.t[0] = -view->vx - titan_scene_matrix.t[0];
        titan_view_matrix_a.t[1] = -view->vz - titan_scene_matrix.t[2];
        titan_view_matrix_a.t[2] = view->vy;
        matrix = &titan_view_matrix_a;
    } else {
        titan_view_matrix_b.t[0] = view->vx - titan_scene_matrix.t[0];
        titan_view_matrix_b.t[1] = view->vz - titan_scene_matrix.t[2];
        titan_view_matrix_b.t[2] = view->vy;
        matrix = &titan_view_matrix_b;
    }
    SetDrawEnv(&titan_copy_drawing, &battle_frames[battle_frame_side ^ 1].drawing);
    AddPrim(&battle_frame->behind, &titan_copy_drawing);
    AddPrim(&battle_frame->behind, &titan_brightening_quad);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    titan_stage_request.model = stage_ground_model;
    battle_packet_pointer = DrawTitanMesh(&titan_stage_request, &battle_frame->behind, 0, battle_packet_pointer);
    SetGeomOffset(x, y);
    titan_clearing_tile.w = area->w;
    titan_clearing_tile.h = area->h;
    AddPrim(&battle_frame->behind, &titan_clearing_tile);
    SetDrawArea(&titan_area_packet, area);
    AddPrim(&battle_frame->behind, &titan_area_packet);
    titan_copy_offset[0] = area->x;
    titan_copy_offset[1] = area->y;
    SetDrawOffset(&titan_offset_packet, titan_copy_offset);
    AddPrim(&battle_frame->behind, &titan_offset_packet);
}

/*
 * @routine m_titan 801B3014 ShowTitanGroundCopy
 * WHAT IT DOES: Shows the copy of the ground in the upper left corner of the screen, 96 wide and 128 high. Nothing is known to reach it.
 * HOW: Draws one quad behind all else, with the copy for its texture.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void ShowTitanGroundCopy(void)
{
    ShownEffectTask *task;
    POLY_FT4 *packet;

    packet = battle_packet_pointer;
    task = RUNNING_TASK;
    SetPolyFT4(packet);
    packet->r0 = 128;
    packet->g0 = 128;
    packet->b0 = 128;
    packet->x0 = 0;
    packet->y0 = 0;
    packet->x1 = 96;
    packet->y1 = 0;
    packet->x2 = 0;
    packet->y2 = 128;
    packet->x3 = 96;
    packet->y3 = 128;
    packet->u0 = 0;
    packet->v0 = 0;
    packet->u1 = 192;
    packet->v1 = 0;
    packet->u2 = 0;
    packet->v2 = 255;
    packet->u3 = 192;
    packet->v3 = 255;
    packet->tpage = 268;
    AddPrim(&battle_frame->behind, packet);
    battle_packet_pointer = packet + 1;
    task->frame++;
}
