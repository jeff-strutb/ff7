/* A picture of the stage's ground, drawn into the texture memory. The ground that Landscaper lifts is covered with it. */
#include "landscaper.h"

extern ModelDrawRequest landscaper_stage_request;
extern SVECTOR landscaper_stage_turn;
extern VECTOR landscaper_stage_scale;
extern POLY_FT4 landscaper_stage_overlay;
extern TILE landscaper_stage_clear;
extern DR_ENV landscaper_draw_environment;
extern u32 landscaper_area_packet[3];
extern u32 landscaper_offset_packet[3];
extern u16 landscaper_offset[2];
extern s32 battle_frame_side;
extern PictureFrame battle_frames[2];
extern s32 *stage_ground_model;

extern void SetDrawEnv(DR_ENV *packet, DRAWENV *environment);
extern void SetDrawArea(u32 *packet, RECT *area);
extern void SetDrawOffset(u32 *packet, u16 *offset);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern void SetTile(TILE *packet);
extern void SetPolyFT4(POLY_FT4 *packet);

#define SET_GREY(p, shade) (p)->r0 = (shade), (p)->g0 = (shade), (p)->b0 = (shade)
#define SET_AREA(p, x, y, w, h) \
    (p)->x0 = (x), (p)->y0 = (y), (p)->x1 = (x) + (w), (p)->y1 = (y), \
    (p)->x2 = (x), (p)->y2 = (y) + (h), (p)->x3 = (x) + (w), (p)->y3 = (y) + (h)
#define SET_TEXTURE_AREA(p, u, v, w, h) \
    (p)->u0 = (u), (p)->v0 = (v), (p)->u1 = (u) + (w), (p)->v1 = (v), \
    (p)->u2 = (u), (p)->v2 = (v) + (h), (p)->u3 = (u) + (w), (p)->v3 = (v) + (h)

/*
 * @routine m_gaisei 801B1608 CopyStageForLandscaper
 * WHAT IT DOES: Draws the stage's ground, seen from straight above the targets, into a piece of the texture memory.
 * HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a rectangle clears it, the
 *      ground is drawn with the middle of the area as its centre, a half clear quad goes over it, and the normal drawing settings come back.
 * Entry: a place whose y is how far away the eye is, the area. Exit: the battle's packet pointer moves on.
 */
void CopyStageForLandscaper(SVECTOR *place, RECT *area)
{
    MATRIX view;
    s32 x;
    s32 y;

    RotMatrix(&landscaper_stage_turn, &view);
    ScaleMatrix(&view, &landscaper_stage_scale);
    view.t[0] = landscaper_stage_center.vx;
    view.t[1] = landscaper_stage_center.vz;
    view.t[2] = place->vy;
    SetDrawEnv(&landscaper_draw_environment, &battle_frames[battle_frame_side ^ 1].draw);
    AddPrim(&battle_frame->behind, &landscaper_draw_environment);
    AddPrim(&battle_frame->behind, &landscaper_stage_overlay);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    landscaper_stage_request.model = stage_ground_model;
    battle_packet_pointer = DrawLandscaperGround(&landscaper_stage_request, &battle_frame->behind, 0, battle_packet_pointer);
    SetGeomOffset(x, y);
    SetTile(&landscaper_stage_clear);
    AddPrim(&battle_frame->behind, &landscaper_stage_clear);
    SetDrawArea(landscaper_area_packet, area);
    AddPrim(&battle_frame->behind, landscaper_area_packet);
    landscaper_offset[0] = area->x;
    landscaper_offset[1] = area->y;
    SetDrawOffset(landscaper_offset_packet, landscaper_offset);
    AddPrim(&battle_frame->behind, landscaper_offset_packet);
}

/*
 * @routine m_gaisei 801B181C ShowLandscaperStageCopy
 * WHAT IT DOES: Shows the picture of the ground in the corner of the screen. Nothing in the program calls it.
 * HOW: One textured quad of 96 by 128 points behind everything else.
 * Entry: nothing. Exit: the battle's packet pointer moves on.
 */
void ShowLandscaperStageCopy(void)
{
    POLY_FT4 *picture;

    picture = battle_packet_pointer;
    SetPolyFT4(picture);
    SET_GREY(picture, 128);
    SET_AREA(picture, 0, 0, 96, 128);
    SET_TEXTURE_AREA(picture, 0, 0, 192, 255);
    picture->tpage = 269;
    AddPrim(&battle_frame->behind, picture);
    battle_packet_pointer = picture + 1;
}
