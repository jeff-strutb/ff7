/* The snow that flies up at the board in the snowboard game of the Gold Saucer. */
#include "ff7.h"
#include "gte.h"
/* saucer_board.h gives this file's routine a number to return, and the fast RAM without its type. */
#define DrawSaucerSnowSpray func_800ACCBC_in_saucer_board_h
#include "saucer_board.h"
#undef DrawSaucerSnowSpray
#include "../snobo/snobo_gte.h"
#include "../snobo/snobo_packets.h"

extern s16 saucer_spray_picture;

/*
 * @routine snobo2 800ACCBC DrawSaucerSnowSpray
 * WHAT IT DOES: Draws the snow that flies up at the rider's feet while he is on the ground.
 * HOW: A square with one of four pictures, which change every second frame. It is brighter at a higher speed. There is
 *      none on pieces of the course with bit 0x10.
 * Entry: the rider, the camera's matrix, the fast RAM, whether the race goes on. Exit: the packet is linked in.
 */
void DrawSaucerSnowSpray(Rider *rider, MATRIX *view, MathWork *work, s32 moves)
{
    PictureSquare *packet;
    u32 shade;
    s32 x;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    s32 row;                    /* on the screen, then in the picture */

    if (!(saucer_course_part->pieceFlags[saucer_piece_in_part] & 0x10)) {
        if (moves != 0) {
            saucer_spray_picture++;
        }
        if (rider->airFrames < 3) {
            packet = (PictureSquare *)saucer_packet;
            packet->tag = 0x09000000;
            shade = rider->speed >> 3;
            if (shade > 240) {
                shade = 240;
            }
            SET_GREY(packet->colour, 0x2E, shade);
            work->corner[0].vx = (rider->place.vx >> 12) - saucer_piece_origin.vx;
            work->corner[0].vy = (rider->place.vy >> 12) - saucer_piece_origin.vy;
            work->corner[0].vz = (rider->place.vz >> 12) - saucer_piece_origin.vz;
            ApplyMatrix(view, &work->corner[0], (VECTOR *)work->turn.t);
            work->turn.t[0] += view->t[0];
            work->turn.t[1] += view->t[1];
            work->turn.t[2] += view->t[2];
            SetTransMatrix(&work->turn);
            work->corner[0].vx = work->corner[0].vy = work->corner[0].vz = 0;
            gte_LoadV0(&work->corner[0]);
            gte_rtps();
            gte_StoreXY(&work->point);
            gte_StoreDepth(&work->depth);
            x = work->point.vx;
            row = work->point.vy;
            left = x - 32;
            right = x + 32;
            top = row - 40;
            bottom = row + 24;
            row = (saucer_spray_picture >> 1 & 3) * 32 + 128;
            packet->xy0 = PACK_XY(left, top);
            packet->xy1 = PACK_XY(right, top);
            packet->xy2 = PACK_XY(left, bottom);
            packet->xy3 = PACK_XY(right, bottom);
            packet->picture0 = (u16)(row << 8) | 0x78C00000;
            packet->picture1 = (u16)(row << 8) | (GET_PAGE(0, 1, 320, 256) << 16 | 31);
            packet->picture2 = (u16)((row + 31) << 8);
            packet->picture3 = (u16)((row + 31) << 8 | 31);
            LINK_PACKET(saucer_order_table, 1, packet);
            saucer_packet = (u32 *)(packet + 1);
        }
    }
}
