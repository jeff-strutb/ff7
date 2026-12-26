/* What the blows measure: the picture of the ground for Final Heaven's rocks, and how high an actor is. */
#include "tifa.h"

#define COMMANDS_SIZE 0x40F4            /* what one picture of the battle is drawn with, in bytes */

typedef struct {
    DRAWENV draw;               /* 0000 */
    u8 unk5C[COMMANDS_SIZE - 0x5C];          /* 005C */
} FrameSettings;

typedef struct { u32 tag, colour; s16 x0, y0, x1, y1, x2, y2, x3, y3; } PsxFlatCover;

extern s32 battle_frame_side;
extern FrameSettings battle_frames[2];
extern s32 *stage_ground_model;
extern POLY_FT4 tifa_ground_picture_cover;
extern PsxFlatCover tifa_ground_picture_clear;
extern DR_ENV ground_picture_environment;
extern u32 ground_picture_area_command[3];
extern u32 ground_picture_offset_command[3];
extern u16 tifa_ground_picture_offset[2];

extern void SetDrawEnv(DR_ENV *packet, DRAWENV *environment);
extern void SetDrawArea(u32 *packet, RECT *area);
extern void SetDrawOffset(u32 *packet, u16 *offset);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);

/*
 * @routine m_tifa 801B135C CopyFinalHeavenGround
 * WHAT IT DOES: Draws a piece of the stage's ground, seen from straight above, into the texture memory.
 * HOW: The commands go in front of an order list, so they run in the opposite order: the area and its corner are set, a rectangle
 *      clears it, the ground is drawn in the stage's fading colour with the middle of the area as its centre, a quad goes over it, and the
 *      normal drawing settings come back. The view is turned round with Tifa, so that the picture lies the same way for both sides.
 * Entry: the place on the ground in vx and vy and the size of the piece in vz and pad, the area in the texture memory. Exit:
 *        the packet pointer moves on.
 */
void CopyFinalHeavenGround(SVECTOR *piece, RECT *area)
{
    SVECTOR turn;
    MATRIX view;
    VECTOR scale;
    s32 x;
    s32 y;
    s32 unitsAcross;
    s32 unitsDown;
    ModelDrawWork *work;

    unitsAcross = piece->vz / area->w;
    unitsDown = piece->pad / area->h;
    if (FIGHTERS[tifa_actor].root.turn.vy + 0x800 & 0xFFF) {
        turn.vx = 0x400;
        turn.vy = 0x800;
        turn.vz = 0;
        view.t[0] = piece->vx / unitsAcross;
        view.t[1] = -(piece->vy / unitsDown);
    } else {
        turn.vx = 0x400;
        turn.vy = 0;
        turn.vz = 0;
        view.t[0] = -(piece->vx / unitsAcross);
        view.t[1] = piece->vy / unitsDown;
    }
    view.t[2] = 512;
    RotMatrix(&turn, &view);
    scale.vx = 0x1000 / unitsAcross;
    scale.vz = 0x1000 / unitsDown;
    scale.vy = 1;
    ScaleMatrix(&view, &scale);
    SetDrawEnv(&ground_picture_environment, &battle_frames[battle_frame_side ^ 1].draw);
    AddPrim(&battle_frame->behind, &ground_picture_environment);
    AddPrim(&battle_frame->behind, &tifa_ground_picture_cover);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    work = (ModelDrawWork *)FAST_RAM;
    work->model = stage_ground_model;
    work->shift = 0;
    work->options = DRAW_BOTH_SIDES;
    work->packet = tifa_next_packet;
    work->order = &battle_frame->behind;
    SetFarColor(stage_colour_red.red, stage_colour_red.green, stage_colour_red.blue);
    tifa_next_packet = TifaMeshDraw(work, 256);
    SetGeomOffset(x, y);
    AddPrim(&battle_frame->behind, &tifa_ground_picture_clear);
    SetDrawArea(ground_picture_area_command, area);
    AddPrim(&battle_frame->behind, ground_picture_area_command);
    tifa_ground_picture_offset[0] = area->x;
    tifa_ground_picture_offset[1] = area->y;
    SetDrawOffset(ground_picture_offset_command, tifa_ground_picture_offset);
    AddPrim(&battle_frame->behind, ground_picture_offset_command);
}

/*
 * @routine m_tifa 801B17C0 MeasureActorHeight
 * WHAT IT DOES: Measures from where to where an actor reaches in height.
 * HOW: Looks at the places of all its body parts. Up is below zero, so the top is the least height.
 * Entry: the actor. Exit: the top and the bottom.
 */
void MeasureActorHeight(s16 actor, s16 *top, s16 *bottom)
{
    SVECTOR place;
    s32 highest;
    s32 lowest;
    s32 i;

    highest = 0x7FFF;
    lowest = -0x8000;
    for (i = 0; i < FIGHTERS[actor].partCount; i++) {
        GetActorBonePosition(actor, i, &place);
        if (place.vy < highest) {
            highest = place.vy;
        }
        if (place.vy > lowest) {
            lowest = place.vy;
        }
    }
    *top = highest;
    *bottom = lowest;
}
