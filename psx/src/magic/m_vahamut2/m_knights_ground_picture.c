/* The same code as magic/m_knights/ground_picture.c, with the addresses of m_vahamut2 (tools/clone.py). */
#include "ff7.h"
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
extern BattleFrame *battle_frame;
extern void *battle_packet_pointer;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void AddPrim(u32 *order, void *packet);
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
extern ModelDrawRequest neo_bahamut_ground_picture_request;
extern PsxRectangle neo_bahamut_ground_clear;
extern PsxShadedQuad neo_bahamut_ground_cover;
extern DR_ENV neo_bahamut_ground_picture_restore;
extern u32 neo_bahamut_ground_picture_clip[3];
extern u32 neo_bahamut_ground_picture_offset[3];
extern u16 neo_bahamut_ground_picture_corner[2];
extern void SetDrawEnv(DR_ENV *packet, DRAWENV *environment);
extern void SetDrawArea(u32 *packet, RECT *area);
extern void SetDrawOffset(u32 *packet, u16 *offset);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern void *DrawEffectMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);

/*
 * @routine m_vahamut2 801B0C44 TakeNeoBahamutGroundPictures
 * WHAT IT DOES: Draws the stage's ground as seen through a matrix into a piece of the texture memory.
 * HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a
 *      rectangle clears it, the ground is drawn with the middle of the area as its centre, a quad goes over it, and the
 *      normal drawing settings come back.
 * Entry: the matrix, the area. Exit: the packet pointer moves on.
 */
void TakeNeoBahamutGroundPictures(MATRIX *matrix, RECT *area)
{
    s32 x;
    s32 y;

    SetDrawEnv(&neo_bahamut_ground_picture_restore, (DRAWENV *)battle_frames[battle_frame_side ^ 1]);
    AddPrim(&battle_frame->behind, &neo_bahamut_ground_picture_restore);
    neo_bahamut_ground_cover.x1 = neo_bahamut_ground_cover.x3 = area->w;
    neo_bahamut_ground_cover.y2 = neo_bahamut_ground_cover.y3 = area->h;
    AddPrim(&battle_frame->behind, &neo_bahamut_ground_cover);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    neo_bahamut_ground_picture_request.model = stage_ground_model;
    battle_packet_pointer = DrawEffectMesh(&neo_bahamut_ground_picture_request, &battle_frame->behind, 0, battle_packet_pointer);
    SetGeomOffset(x, y);
    neo_bahamut_ground_clear.w = area->w;
    neo_bahamut_ground_clear.h = area->h;
    AddPrim(&battle_frame->behind, &neo_bahamut_ground_clear);
    SetDrawArea(neo_bahamut_ground_picture_clip, area);
    AddPrim(&battle_frame->behind, neo_bahamut_ground_picture_clip);
    neo_bahamut_ground_picture_corner[0] = area->x;
    neo_bahamut_ground_picture_corner[1] = area->y;
    SetDrawOffset(neo_bahamut_ground_picture_offset, neo_bahamut_ground_picture_corner);
    AddPrim(&battle_frame->behind, neo_bahamut_ground_picture_offset);
}
