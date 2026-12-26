/* A picture of the stage's ground, drawn into the texture memory for the summon's own ground to use. */
#include "ff7.h"

typedef struct { u32 tag, colour; s16 x, y, w, h; } PsxRectangle;

typedef struct {
    u32 tag;
    u32 colour0; s16 x0, y0;
    u32 colour1; s16 x1, y1;
    u32 colour2; s16 x2, y2;
    u32 colour3; s16 x3, y3;
} PsxShadedQuad;

typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;

/* What one picture of the battle is drawn with. There are two, one is shown while the other is made. */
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
extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern s16 stage_fade_level;
extern s32 battle_frame_side;
extern BattleFrame battle_frames[2];
extern MATRIX summon_space;
extern SVECTOR summon_turn;
extern ModelDrawRequest ground_picture_request;
extern PsxRectangle ground_picture_clear;
extern PsxShadedQuad ground_picture_cover;
extern MATRIX ground_picture_view;
extern MATRIX ground_picture_place;
extern RECT ground_picture_area;
extern DR_ENV ground_picture_restore;
extern u32 ground_picture_clip[3];
extern u32 ground_picture_offset[3];
extern u16 ground_picture_corner[2];

extern void AddPrim(u32 *order, void *packet);
extern void SetDrawEnv(DR_ENV *packet, DRAWENV *environment);
extern void SetDrawArea(u32 *packet, RECT *area);
extern void SetDrawOffset(u32 *packet, u16 *offset);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern void SetFarColor(s32 r, s32 g, s32 b);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);

/*
 * @routine m_alex 801B1BE4 TakeAlexanderGroundPictures
 * WHAT IT DOES: Draws the stage's ground as seen through a matrix into a piece of the texture memory.
 * HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a
 *      rectangle clears it, the ground is drawn with the middle of the area as its centre and in the stage's fading
 *      colour, a quad goes over it, and the normal drawing settings come back.
 * Entry: the matrix, the area. Exit: the packet pointer moves on.
 */
void TakeAlexanderGroundPictures(MATRIX *matrix, RECT *area)
{
    s32 x;
    s32 y;

    SetDrawEnv(&ground_picture_restore, &battle_frames[battle_frame_side ^ 1].draw);
    AddPrim(&battle_frame->behind, &ground_picture_restore);
    ground_picture_cover.x1 = ground_picture_cover.x3 = area->w;
    ground_picture_cover.y2 = ground_picture_cover.y3 = area->h;
    AddPrim(&battle_frame->behind, &ground_picture_cover);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    ground_picture_request.model = stage_ground_model;
    SetFarColor(stage_colour_red, stage_colour_green, stage_colour_blue);
    ground_picture_request.fade = stage_fade_level;
    battle_packet_pointer = DrawEffectMesh(&ground_picture_request, &battle_frame->behind, 0, battle_packet_pointer);
    SetGeomOffset(x, y);
    ground_picture_clear.w = area->w;
    ground_picture_clear.h = area->h;
    AddPrim(&battle_frame->behind, &ground_picture_clear);
    SetDrawArea(ground_picture_clip, area);
    AddPrim(&battle_frame->behind, ground_picture_clip);
    ground_picture_corner[0] = area->x;
    ground_picture_corner[1] = area->y;
    SetDrawOffset(ground_picture_offset, ground_picture_corner);
    AddPrim(&battle_frame->behind, ground_picture_offset);
}

/*
 * @routine m_alex 801B2F38 PhotographAlexanderGround
 * WHAT IT DOES: Makes the picture of the ground at the place where the summon stands.
 * HOW: Looks straight down on it. When the summon is turned round, the picture's place along z is
 *      not negated.
 * Entry: nothing. Exit: nothing.
 */
void PhotographAlexanderGround(void)
{
    MATRIX matrix;

    ground_picture_place.m[0][0] = ground_picture_place.m[2][2] = summon_space.m[0][0];
    if (summon_turn.vy) {
        ground_picture_place.t[2] = summon_space.t[2];
    } else {
        ground_picture_place.t[2] = -summon_space.t[2];
    }
    CompMatrix(&ground_picture_view, &ground_picture_place, &matrix);
    TakeAlexanderGroundPictures(&matrix, &ground_picture_area);
}
