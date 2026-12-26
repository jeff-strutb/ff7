/* The same code as magic/m_antlion/ground_copy.c, with the addresses of m_sting (tools/clone.py). */
/* @build new early */
#include "ff7.h"
typedef struct { u32 tag, colour; s16 x, y, w, h; } PsxRectangle;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
typedef struct {
    DRAWENV draw;               /* 0000 */
    DISPENV display;            /* 005C */
    u32 depths[0x1000];         /* 0070 */
    u8 unk4070[0x14];           /* 4070 */
    u32 behind;                 /* 4084 */
    u8 unk4088[0x6C];           /* 4088 */
} BattleFrame;
extern BattleFrame *battle_frame;
extern s32 *stage_ground_model;
extern void *battle_packet_pointer;
extern s32 battle_frame_side;
extern BattleFrame battle_frames[2];
extern ModelDrawRequest ruby_tentacle_ground_picture_request;
extern PsxRectangle ruby_tentacle_ground_clear;
extern POLY_FT4 ruby_tentacle_ground_cover;
extern DR_ENV ruby_tentacle_ground_picture_restore;
extern u32 ruby_tentacle_ground_picture_clip[3];
extern u32 ruby_tentacle_ground_picture_offset[3];
extern u16 ruby_tentacle_ground_picture_corner[2];
extern void AddPrim(u32 *order, void *packet);
extern void SetDrawEnv(DR_ENV *packet, DRAWENV *environment);
extern void SetDrawArea(u32 *packet, RECT *area);
extern void SetDrawOffset(u32 *packet, u16 *offset);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void *DrawEffectMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);

/*
 * @routine m_sting 801B1CA8 TakeRubyTentacleGroundPicture
 * WHAT IT DOES: Draws the stage's ground as seen through a matrix into a piece of the texture memory.
 * HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a
 *      rectangle clears it, the ground is drawn with the middle of the area as its centre, a quad with a texture goes over it, and the
 *      normal drawing settings come back.
 * Entry: the matrix, the area. Exit: the packet pointer moves on.
 */
void TakeRubyTentacleGroundPicture(MATRIX *matrix, RECT *area)
{
    s32 x;
    s32 y;

    SetDrawEnv(&ruby_tentacle_ground_picture_restore, &battle_frames[battle_frame_side ^ 1].draw);
    AddPrim(&battle_frame->behind, &ruby_tentacle_ground_picture_restore);
    ruby_tentacle_ground_cover.x1 = ruby_tentacle_ground_cover.x3 = area->w;
    ruby_tentacle_ground_cover.y2 = ruby_tentacle_ground_cover.y3 = area->h;
    AddPrim(&battle_frame->behind, &ruby_tentacle_ground_cover);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    ruby_tentacle_ground_picture_request.model = stage_ground_model;
    battle_packet_pointer = DrawEffectMesh(&ruby_tentacle_ground_picture_request, &battle_frame->behind, 0, battle_packet_pointer);
    SetGeomOffset(x, y);
    ruby_tentacle_ground_clear.w = area->w;
    ruby_tentacle_ground_clear.h = area->h;
    AddPrim(&battle_frame->behind, &ruby_tentacle_ground_clear);
    SetDrawArea(ruby_tentacle_ground_picture_clip, area);
    AddPrim(&battle_frame->behind, ruby_tentacle_ground_picture_clip);
    ruby_tentacle_ground_picture_corner[0] = area->x;
    ruby_tentacle_ground_picture_corner[1] = area->y;
    SetDrawOffset(ruby_tentacle_ground_picture_offset, ruby_tentacle_ground_picture_corner);
    AddPrim(&battle_frame->behind, ruby_tentacle_ground_picture_offset);
}
