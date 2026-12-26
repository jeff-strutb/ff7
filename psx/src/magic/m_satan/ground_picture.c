/* The picture of the stage's ground that is laid over the mesh of Satan Slam. */
#include "satan_slam.h"

#define PICTURE_STRETCH_X 23            /* one point of the picture is this long on the ground, in each direction */
#define PICTURE_STRETCH_Z 28

extern POLY_FT4 satan_ground_cover;
extern POLY_F4 satan_ground_clear;
extern DR_ENV satan_draw_settings;
extern u32 satan_draw_area[3];
extern u32 satan_draw_offset[3];
extern u16 satan_draw_corner[2];

extern void SetDrawEnv(DR_ENV *packet, DRAWENV *environment);
extern void SetDrawArea(u32 *packet, RECT *area);
extern void SetDrawOffset(u32 *packet, u16 *offset);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);

/*
 * @routine m_satan 801B5388 CopyStageForSatanSlam
 * WHAT IT DOES: Draws the stage's ground, seen from above, into a piece of the texture memory.
 * HOW: The view looks straight down on the place of the effect, the right way round for the attacker's side. The commands go in front
 *      of an order list, so they run in the opposite order: the area and its corner are set, a rectangle clears it, the ground is drawn
 *      in the stage's colour with the middle of the area as its centre, a quad with a texture goes over it, and the normal drawing
 *      settings come back.
 * Entry: the area. Exit: the packet pointer moves on.
 */
void CopyStageForSatanSlam(RECT *area)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    s32 x;
    s32 y;
    s32 stretchX;
    s32 stretchZ;
    GroundWork *work;

    stretchX = PICTURE_STRETCH_X;
    stretchZ = PICTURE_STRETCH_Z;
    if (satan_turned_round) {
        turn.vx = 0x400;
        turn.vy = 0x800;
        turn.vz = 0;
        matrix.t[0] = satan_ground_space.t[0] / stretchX;
        matrix.t[1] = -(satan_ground_space.t[2] / stretchZ) - 5;
    } else {
        turn.vx = 0x400;
        turn.vy = 0;
        turn.vz = 0;
        matrix.t[0] = -(satan_ground_space.t[0] / stretchX);
        matrix.t[1] = satan_ground_space.t[2] / stretchZ - 5;
    }
    matrix.t[2] = 512;
    RotMatrix(&turn, &matrix);
    scale.vx = 0x1000 / stretchX;
    scale.vz = 0x1000 / stretchZ;
    scale.vy = 1;
    ScaleMatrix(&matrix, &scale);
    SetDrawEnv(&satan_draw_settings, &battle_frames[battle_frame_side ^ 1].draw);
    AddPrim(&battle_frame->behind, &satan_draw_settings);
    AddPrim(&battle_frame->behind, &satan_ground_cover);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    work = GROUND_WORK;
    work->model = stage_ground_model;
    work->order = &battle_frame->behind;
    work->shift = 0;
    work->packet = satan_packet_pointer;
    work->options = DRAW_BOTH_SIDES_TOO;
    SetFarColor(stage_colour_red, stage_colour_green, stage_colour_blue);
    satan_packet_pointer = DrawSatanSlamGround(work, 512);
    SetGeomOffset(x, y);
    AddPrim(&battle_frame->behind, &satan_ground_clear);
    SetDrawArea(satan_draw_area, area);
    AddPrim(&battle_frame->behind, satan_draw_area);
    satan_draw_corner[0] = area->x;
    satan_draw_corner[1] = area->y;
    SetDrawOffset(satan_draw_offset, satan_draw_corner);
    AddPrim(&battle_frame->behind, satan_draw_offset);
}
