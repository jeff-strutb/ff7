/* A picture of the stage's ground, drawn into the texture memory for the crater to use. */
#include "knights.h"

typedef struct { u32 tag, colour; s16 x, y, w, h; } PsxRectangle;

typedef struct {
    u32 tag;
    u32 colour0; s16 x0, y0;
    u32 colour1; s16 x1, y1;
    u32 colour2; s16 x2, y2;
    u32 colour3; s16 x3, y3;
} PsxShadedQuad;

extern s32 *stage_ground_model;
extern s32 battle_frame_side;
extern u8 battle_frames[2][0x40F4];
extern ModelDrawRequest knights_ground_request;
extern PsxRectangle knights_ground_clear;
extern PsxShadedQuad knights_ground_cover;
extern DR_ENV knights_ground_restore;
extern u32 knights_ground_clip[3];
extern u32 knights_ground_offset[3];
extern u16 knights_ground_corner[2];

extern void SetDrawEnv(DR_ENV *packet, DRAWENV *environment);
extern void SetDrawArea(u32 *packet, RECT *area);
extern void SetDrawOffset(u32 *packet, u16 *offset);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern void *DrawEffectMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);

/*
 * @routine m_knights 801B1C30 TakeKnightsGroundPicture
 * WHAT IT DOES: Draws the stage's ground as seen through a matrix into a piece of the texture memory.
 * HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a
 *      rectangle clears it, the ground is drawn with the middle of the area as its centre, a quad goes over it, and the
 *      normal drawing settings come back.
 * Entry: the matrix, the area. Exit: the packet pointer moves on.
 */
void TakeKnightsGroundPicture(MATRIX *matrix, RECT *area)
{
    s32 x;
    s32 y;

    SetDrawEnv(&knights_ground_restore, (DRAWENV *)battle_frames[battle_frame_side ^ 1]);
    AddPrim(&battle_frame->behind, &knights_ground_restore);
    knights_ground_cover.x1 = knights_ground_cover.x3 = area->w;
    knights_ground_cover.y2 = knights_ground_cover.y3 = area->h;
    AddPrim(&battle_frame->behind, &knights_ground_cover);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    knights_ground_request.model = stage_ground_model;
    battle_packet_pointer = DrawEffectMesh(&knights_ground_request, &battle_frame->behind, 0, battle_packet_pointer);
    SetGeomOffset(x, y);
    knights_ground_clear.w = area->w;
    knights_ground_clear.h = area->h;
    AddPrim(&battle_frame->behind, &knights_ground_clear);
    SetDrawArea(knights_ground_clip, area);
    AddPrim(&battle_frame->behind, knights_ground_clip);
    knights_ground_corner[0] = area->x;
    knights_ground_corner[1] = area->y;
    SetDrawOffset(knights_ground_offset, knights_ground_corner);
    AddPrim(&battle_frame->behind, knights_ground_offset);
}
