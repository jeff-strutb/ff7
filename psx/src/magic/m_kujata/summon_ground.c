/* The ground the summon Kjata stands on, drawn into the texture memory for its wave to use. */
#include "ff7.h"

typedef struct { u32 tag, colour; s16 x, y, w, h; } PsxRectangle;

/* A textured triangle with its colour and points as words. */
typedef struct {
    u32 tag, colour;
    u32 point0;
    s16 uv0;
    u16 palette;
    u32 point1;
    s16 uv1;
    u16 texturePage;
    u32 point2;
    s16 uv2;
    u16 pad2;
} PsxTexturedTriangle;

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
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084 */
    u8 unk4088[0x6C];           /* 4088 */
} BattleFrame;

#define RIM_POINTS 16
#define RIM_STEP (0x1000 / RIM_POINTS)
#define RIM_RADIUS 900

extern BattleFrame *battle_frame;
extern s32 *stage_ground_model;
extern void *battle_packet_pointer;
extern s32 battle_frame_side;
extern BattleFrame battle_frames[2];
extern MATRIX summon_space;
extern SVECTOR summon_turn;
extern ModelDrawRequest picture_ground_request;
extern ModelDrawRequest picture_model_request;
extern PsxRectangle picture_clear_rectangle;
extern MATRIX picture_summon_place;
extern DR_ENV picture_end_commands;
extern u32 picture_area_command[3];
extern u32 picture_corner_command[3];
extern u16 picture_corner[2];

extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern void AddPrim(u32 *order, void *packet);
extern void SetDrawEnv(DR_ENV *packet, DRAWENV *environment);
extern void SetDrawArea(u32 *packet, RECT *area);
extern void SetDrawOffset(u32 *packet, u16 *offset);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 RotTransPers3(SVECTOR *a, SVECTOR *b, SVECTOR *c, u32 *sa, u32 *sb, u32 *sc, s32 *cue, s32 *flag);
extern void ChangeTexturePage(u32 *order, s32 texturePage);
extern void *DrawEffectMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);

/*
 * @routine m_kujata 801B3878 DrawKjataGroundPicture
 * WHAT IT DOES: Draws the stage's ground as seen through a matrix, and what lies under the summon, into a piece of the
 *               texture memory.
 * HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a
 *      rectangle clears it, the stage's ground is drawn, over it a model and a disc of sixteen triangles at the summon's
 *      place, and the normal drawing settings come back.
 * Entry: the matrix, the area. Exit: the packet pointer moves on.
 */
void DrawKjataGroundPicture(MATRIX *matrix, RECT *area)
{
    MATRIX local;
    SVECTOR center;
    SVECTOR rim;
    SVECTOR next;
    s32 x;
    s32 y;
    s32 cue;
    s32 flag;
    s32 i;
    s32 angle;
    PsxTexturedTriangle *triangle;

    SetDrawEnv(&picture_end_commands, &battle_frames[battle_frame_side ^ 1].draw);
    AddPrim(&battle_frame->behind, &picture_end_commands);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    if (!summon_turn.vy) {
        picture_summon_place.t[2] = summon_space.t[2] - 5000;
    } else {
        picture_summon_place.t[2] = summon_space.t[2] + 5000;
    }
    CompMatrix(matrix, &picture_summon_place, &local);
    SetRotMatrix(&local);
    SetTransMatrix(&local);
    triangle = battle_packet_pointer;
    center.vx = center.vz = 0;
    center.vy = 0;
    rim.vy = next.vy = 0;
    for (i = 0; i < RIM_POINTS; i++) {
        angle = i * RIM_STEP;
        rim.vx = rsin(angle) * RIM_RADIUS >> 12;
        rim.vz = rcos(angle) * RIM_RADIUS >> 12;
        next.vx = rsin(angle + RIM_STEP) * RIM_RADIUS >> 12;
        next.vz = rcos(angle + RIM_STEP) * RIM_RADIUS >> 12;
        RotTransPers3(&center, &rim, &next, &triangle->point0, &triangle->point1, &triangle->point2, &cue, &flag);
        triangle->tag = 0x07000000;
        triangle->colour = 0x26000000;
        triangle->uv0 = triangle->uv1 = triangle->uv2 = 0xF37F;
        triangle->texturePage = 0x130;
        AddPrim(&battle_frame->behind, triangle);
        triangle++;
    }
    battle_packet_pointer = triangle;
    ChangeTexturePage(&battle_frame->behind, 0x20);
    battle_packet_pointer = DrawEffectMesh(&picture_model_request, &battle_frame->behind, 0, battle_packet_pointer);
    ChangeTexturePage(&battle_frame->behind, 0x40);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    picture_ground_request.model = stage_ground_model;
    battle_packet_pointer = DrawEffectMesh(&picture_ground_request, &battle_frame->behind, 0, battle_packet_pointer);
    SetGeomOffset(x, y);
    picture_clear_rectangle.w = area->w;
    picture_clear_rectangle.h = area->h;
    AddPrim(&battle_frame->behind, &picture_clear_rectangle);
    SetDrawArea(picture_area_command, area);
    AddPrim(&battle_frame->behind, picture_area_command);
    picture_corner[0] = area->x;
    picture_corner[1] = area->y;
    SetDrawOffset(picture_corner_command, picture_corner);
    AddPrim(&battle_frame->behind, picture_corner_command);
}
