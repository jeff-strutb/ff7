/* The line that shows how high the player's submarine is above the ground, and the submarine's start. */
#include "ff7.h"
#include "gte.h"
#include "player_and_torpedoes.h"
#include "submar_gte_more.h"

#define SPEED_STEPS 19

extern LINE_F3 player_depth_line_packets[][32];

/*
 * @routine submar 800A9130 DrawPlayerDepthLine
 * WHAT IT DOES: Draws a line from the ground up to the player's submarine.
 * HOW: In pieces that end at every 64 of height, each of a green that follows from its height. All pieces but the last
 *      are two dots wide at their end.
 * Entry: the camera's matrix is set. Exit: the packets in the order table.
 */
void DrawPlayerDepthLine(void)
{
    LINE_F3 *line;
    u32 *order;
    s32 buffer;
    s32 x;
    s32 y;
    s32 top;
    s32 step;
    s32 point;
    s32 colour;
    s32 flags;

    buffer = sub_draw_buffer[0];
    line = player_depth_line_packets[buffer];
    order = sub_order_tables[buffer];
    {
        s32 z;

        z = (u32)player_sub.pos.vz >> 12;
        gte_ldVZ0(z);
        gte_ldVZ1(z);
        gte_ldVZ2(z);
    }
    y = sea_cells[player_sub.cell].height;
    top = player_sub.pos.vy >> 12;
    step = y % 64;
    if (y - step < top) {
        step = y - top;
    }
    x = player_sub.pos.vx >> 12;
    while (y > top) {
        gte_ldVXY0((y << 16) | (x & 0xFFFF));
        y -= step;
        step = y - top;
        if (step > 64) {
            step = 64;
        }
        if (y <= top) {
            y = top;
        }
        gte_ldVXY1((y << 16) | (x & 0xFFFF));
        gte_ldVXY2((y << 16) | (x & 0xFFFF));
        gte_rtpt();
        if (y != top) {
            colour = ((y / 4 & 0xFF) << 8) | 0x4A000000;
            WORD_OF(line->r0) = colour;
            colour = LINE_END;
            line->pad = colour;
            gte_getflg(flags);
            gte_nop();
            if (flags >= 0) {
                s32 depth, otherDepth;
                u32 *entry;

                gte_stsxy0_at(line, 8);
                gte_getsxy1(point);
                gte_nop();
                WORD_OF(line->x1) = point;
                point = ((u32)point >> 16 << 16) | (((s16)point + 2) & 0xFFFF);
                WORD_OF(line->x2) = point;
                gte_getsz12(otherDepth, depth);
                gte_nop();
                if (otherDepth < depth) {
                    depth = otherDepth;
                }
                depth >>= 2;
                if (depth >= ORDER_ENTRIES) {
                    break;
                }
                entry = &order[depth];
                line->tag = LINK_TO(*entry) | 0x5000000;
                *entry = LINK_TO(line);
                line++;
            }
        } else {
            colour = ((y / 4 & 0xFF) << 8) | 0x42000000;
            WORD_OF(line->r0) = colour;
            gte_getflg(flags);
            gte_nop();
            if (flags >= 0) {
                s32 depth, otherDepth;
                u32 *entry;

                gte_stsxy0_at(line, 8);
                gte_stsxy1_at(line, 12);
                gte_getsz12(otherDepth, depth);
                gte_nop();
                if (otherDepth < depth) {
                    depth = otherDepth;
                }
                depth >>= 2;
                if (depth >= ORDER_ENTRIES) {
                    break;
                }
                entry = &order[depth];
                line->tag = LINK_TO(*entry) | 0x3000000;
                *entry = LINK_TO(line);
                line = (LINE_F3 *)((LINE_F2 *)line + 1);
            }
        }
    }
}

/*
 * @routine submar 800A93B4 PlacePlayerSub
 * WHAT IT DOES: Puts the player's submarine to its first place in a stage.
 * HOW: The place is given in cells. The view starts with a turn once around the submarine into the first view. The
 *      table of speeds is multiplied by the speed of the stage; it is not set back, so it is read with the program.
 * Entry: the stage's values for the player. Exit: the player's submarine, the view, the speeds.
 */
void PlacePlayerSub(PlayerSubStart *start)
{
    SubView *view;
    s32 from;
    s32 to;
    s32 column, row;
    s32 scale;
    s32 i;

    player_sub.pos.vx = CELL_OF(start->cell.vx);
    player_sub.pos.vy = CELL_OF(start->cell.vy);
    player_sub.pos.vz = CELL_OF(start->cell.vz);
    player_sub.hull = start->hull;
    player_sub.rot.vx = start->rot.vx;
    player_sub.cameraRot.vx = player_sub.rot.vx;
    player_sub.rot.vy = start->rot.vy;
    player_sub.cameraRot.vy = player_sub.rot.vy;
    player_sub.rot.vz = start->rot.vz;
    player_sub.cameraRot.vz = player_sub.rot.vz;
    player_sub.courseRot.vy = start->rot.vy;
    player_sub.view = start->view;
    player_sub.showsFarView = 0;
    view = &sub_views[start->view];
    player_sub.viewRot.vx = view->rot.vx;
    player_sub.viewRot.vy = view->rot.vy;
    player_sub.viewRot.vz = view->rot.vz;
    player_sub.cameraOffset = view->cameraOffset;
    player_sub.leansInTurns = view->leansInTurns;
    sub_view_length = view->viewLength;
    torpedo_start_side = view->torpedoSide;
    torpedo_start_up = view->torpedoUp;
    sonar_range = view->sonarRange;
    sonar_ring_width = view->sonarRingWidth;
    sonar_ring_step = view->sonarRingStep;
    column = player_sub.pos.vx >> 12;
    row = player_sub.pos.vz >> 12;
    column = (column + 0x800) / 64;
    row = (0x800 - row) / 64;
    player_sub.cell = row * SEA_ROW + column;
    player_sub.speed = player_sub_speeds[player_sub.throttle];
    player_sub.model = &sub_models[start->model];
    from = player_sub.viewRot.vx - 512;
    sub_view_change.start.vx = from;
    to = player_sub.viewRot.vx;
    sub_view_change.end.vx = to;
    sub_view_change.change.vx = 512;
    from = player_sub.viewRot.vy;
    sub_view_change.start.vy = from;
    to = player_sub.viewRot.vy;
    sub_view_change.end.vy = to;
    sub_view_change.change.vy = 0x1000;
    from = player_sub.viewRot.vz;
    sub_view_change.start.vz = from;
    to = player_sub.viewRot.vz;
    sub_view_change.end.vz = to;
    sub_view_change.change.vz = 0;
    from = 0x800;
    sub_view_change.startOffset = from;
    to = player_sub.cameraOffset;
    sub_view_change.endOffset = to;
    sub_view_change.changeOffset = to - from;
    from = 0x800;
    sub_view_change.startLength = from;
    to = sub_view_length;
    sub_view_change.endLength = to;
    sub_view_change.changeLength = to - from;
    sub_view_change.progress = 0;
    sub_view_change.step = 32;
    sub_view_change.isChanging = 1;
    scale = start->speed;
    for (i = 0; i < SPEED_STEPS; i++) {
        player_sub_speeds[i] = scale * player_sub_speeds[i] / 16;
    }
    player_sub.warnings = 0;
    player_sub.lastTurn = TURNED_RIGHT;
}
