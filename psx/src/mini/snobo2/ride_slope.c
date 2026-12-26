/* Drawing the slope of the Gold Saucer's snowboard game: the pieces before the rider, their triangles, and the things
 * that stand on them. */
#include "ff7.h"
#include "gte.h"
#include "saucer_board.h"
#include "../snobo/snobo_gte_single.h"

/* Lets `deepest` be no less than the depth of a corner. */
#define TAKE_DEEPER(deepest, value) { \
    if ((deepest) < (value)) { \
        (deepest) = (value); \
    } \
}

/*
 * @routine snobo2 800A32C8 DrawSlope
 * WHAT IT DOES: Draws the slope: some pieces, beginning behind the rider, and the things that stand on them.
 * HOW: Goes back into the part before when the first piece lies there. After a piece of kind 3 the way parts: it
 *      follows the next part to the end of the count, then comes back for the other one, with the count kept at the
 *      parting. A piece takes its first row from the last row of the piece before it, or from the halved last row
 *      of a parting.
 *      Flat triangles are used in the race against the clock, when the pause was told so.
 * Entry: how many pieces behind the rider it begins, how many follow the first.
 * Exit: the packets are linked in, saucer_drawn_pieces lists the pieces, saucer_slope_things the things.
 */
void DrawSlope(s32 behind, s32 left)
{
    SlopeWork *work;
    s16 piece;
    s16 part;
    s16 before;

    work = (SlopeWork *)FAST_RAM;
    work->otherPart = 0;
    work->isFlat = saucer_is_race_against_clock & saucer_is_slope_flat;
    work->view = saucer_view;
    work->left = left;
    work->riderPart = saucer_course_part_number;
    work->riderPiece = saucer_piece_in_part;
    work->orderTable = saucer_order_table;
    work->packet = saucer_packet;
    work->origin.x = saucer_piece_origin.vx;
    work->origin.y = saucer_piece_origin.vy;
    work->origin.z = saucer_piece_origin.vz;
    work->drawnCount = 0;
    piece = saucer_piece_in_part - behind;
    part = saucer_course_part_number;
    if (piece < 0) {
        before = saucer_course_part->before;
        if (before == 255) {
            piece = 0;
        } else {
            piece = piece + saucer_course_parts[before].pieceCount;
            if (piece < 0) {
                piece = 0;
            }
            part = before;
        }
    }
    work->piece = piece;
    work->part = part;
    work->coursePart = &saucer_course_parts[part];
    work->place = &work->coursePart->places[work->piece];
    SetSlopePiece(work);
    ProjectFirstPiece(work);
drawWay:
    DrawSlopePiece(work);
    NoteDrawnPiece(work);
    work->clearedEachPart = 0;
    while (work->left-- > 0) {
        if (work->coursePiece->kind == 3) {
            work->part = work->coursePart->next;
            work->otherPart = work->coursePart->otherNext;
            work->coursePart = &saucer_course_parts[work->part];
            work->piece = 0;
            work->place = work->coursePart->places;
            work->left--;
            work->leftAtParting = work->left;
            work->hasParted = 1;
        } else {
            work->piece++;
            if (work->piece >= work->coursePart->pieceCount) {
                break;
            }
            work->place++;
            work->hasParted = 0;
        }
        SetSlopePiece(work);
        if (work->hasParted != 0) {
            ProjectNextPiece(work, &work->sideXy[0], &work->sideDepth[0], &work->sideColour[0]);
        } else {
            ProjectNextPiece(work, &work->xy[42], &work->depth[42], &work->colour[42]);
        }
        DrawSlopePiece(work);
        NoteDrawnPiece(work);
    }
    if (work->otherPart != 0) {
        work->part = work->otherPart;
        work->otherPart = 0;
        work->coursePart = &saucer_course_parts[work->part];
        work->piece = 0;
        work->place = work->coursePart->places;
        work->left = work->leftAtParting;
        SetSlopePiece(work);
        if (ProjectNextPiece(work, work->sideXy + 6, work->sideDepth + 6, work->sideColour + 6) == 0) {
            goto drawWay;
        }
    }
    saucer_packet = work->packet;
    PlaceSlopeThings(work);
    UpdatePieceActors(work);
    MoveSlopeActors(work);
}

/*
 * @routine snobo2 800A3AE4 DrawSlopePiece
 * WHAT IT DOES: Draws the triangles of a piece.
 * HOW: There are three ways. A piece whose last row is nearer than 0x1000 is drawn in its 72 shaded triangles, one
 *      further away in 36 shaded squares. With the flat way each square is two triangles in one of the part's two
 *      colours, by turns. What shows its back or lies outside the depths 1 to 0xFFF is left out. The deepest
 *      corner gives the place in the ordering table.
 * Entry: the slope's values with corners, depths and colours. Exit: the packets are linked in.
 */
void DrawSlopePiece(SlopeWork *work)
{
    if (!work->isFlat) {
        if (work->depth[45] < 0x1000) {
            ShadedTriangle *packet;
            u32 *face;
            s32 count;

            face = (u32 *)work->coursePiece->face;
            packet = (ShadedTriangle *)work->packet;
            count = 72;
            while (--count != -1) {
                u32 first;
                u32 second;
                u32 third;

                first = *face++;
                second = first >> 8;
                third = first >> 16;
                first &= 0xFF;
                second &= 0xFF;
                third &= 0xFF;
                gte_LoadXY3(work->xy[first], work->xy[second], work->xy[third]);
                gte_nclip();
                gte_StoreClip(&work->clip);
                if (work->clip >= 0) {
                    s32 deepest;

                    deepest = work->depth[first];
                    TAKE_DEEPER(deepest, work->depth[second]);
                    TAKE_DEEPER(deepest, work->depth[third]);
                    deepest >>= 2;
                    if (deepest >= 1 && deepest < 0x1000) {
                        packet->tag = 0x06000000;
                        packet->colour0 = work->colour[first];
                        packet->xy0 = work->xy[first];
                        packet->colour1 = work->colour[second];
                        packet->xy1 = work->xy[second];
                        packet->colour2 = work->colour[third];
                        packet->xy2 = work->xy[third];
                        LINK_PACKET(work->orderTable, deepest, packet);
                        packet++;
                    }
                }
            }
            work->packet = (u32 *)packet;
        } else {
            ShadedSquare *packet;
            s32 column;
            s32 i;

            packet = (ShadedSquare *)work->packet;
            i = 0;
            column = 0;
            while (i < 41) {
                s32 second;
                s32 third;
                s32 fourth;

                second = i + 1;
                third = i + 7;
                fourth = i + 8;
                gte_LoadXY3(work->xy[i], work->xy[second], work->xy[third]);
                gte_nclip();
                gte_StoreClip(&work->clip);
                if (work->clip >= 0) {
                    s32 deepest;

                    deepest = work->depth[i];
                    TAKE_DEEPER(deepest, work->depth[second]);
                    TAKE_DEEPER(deepest, work->depth[third]);
                    TAKE_DEEPER(deepest, work->depth[fourth]);
                    deepest >>= 2;
                    if (deepest >= 1 && deepest < 0x1000) {
                        packet->tag = 0x08000000;
                        packet->colour0 = work->colour[i] | 0x08000000;
                        packet->xy0 = work->xy[i];
                        packet->colour1 = work->colour[second];
                        packet->xy1 = work->xy[second];
                        packet->colour2 = work->colour[third];
                        packet->xy2 = work->xy[third];
                        packet->colour3 = work->colour[fourth];
                        packet->xy3 = work->xy[fourth];
                        LINK_PACKET(work->orderTable, deepest, packet);
                        packet++;
                    }
                }
                i++;
                column++;
                if (column >= 6) {
                    column = 0;
                    i++;
                }
            }
            work->packet = (u32 *)packet;
        }
    } else {
        FlatTriangle *packet;
        s32 i;

        work->column = 0;
        work->flatColour[0] = saucer_flat_slope_colours[work->part][0];
        work->flatColour[1] = saucer_flat_slope_colours[work->part][1];
        packet = (FlatTriangle *)work->packet;
        for (i = 0; i < 42; i++) {
            s32 second;
            s32 third;
            s32 fourth;
            s32 deepest;

            work->column++;
            if (work->column >= 7) {
                work->column = 0;
                continue;
            }
            second = i + 1;
            third = i + 7;
            fourth = i + 8;
            deepest = work->depth[i];
            TAKE_DEEPER(deepest, work->depth[second]);
            TAKE_DEEPER(deepest, work->depth[third]);
            TAKE_DEEPER(deepest, work->depth[fourth]);
            deepest >>= 2;
            if (deepest >= 1 && deepest < 0x1000) {
                gte_LoadXY3(work->xy[i], work->xy[second], work->xy[third]);
                gte_nclip();
                gte_StoreClip(&work->clip);
                if (work->clip > 0) {
                    packet->tag = 0x04000000;
                    packet->colour = work->flatColour[i & 1];
                    packet->xy0 = work->xy[i];
                    packet->xy1 = work->xy[second];
                    packet->xy2 = work->xy[third];
                    LINK_PACKET(work->orderTable, deepest, packet);
                    packet++;
                }
                gte_LoadXY3(work->xy[second], work->xy[fourth], work->xy[third]);
                gte_nclip();
                gte_StoreClip(&work->clip);
                if (work->clip > 0) {
                    packet->tag = 0x04000000;
                    packet->colour = work->flatColour[i & 1];
                    packet->xy0 = work->xy[second];
                    packet->xy1 = work->xy[fourth];
                    packet->xy2 = work->xy[third];
                    LINK_PACKET(work->orderTable, deepest, packet);
                    packet++;
                }
            }
        }
        work->packet = (u32 *)packet;
    }
}

/*
 * @routine snobo2 800A4494 PlaceSlopeThings
 * WHAT IT DOES: Lists the things that stand on the pieces drawn in this frame.
 * HOW: A piece has up to four of them, a number each in one word: the first gets the piece's matrix, the others stand
 *      where it stands. A piece without any gets model 175 at six of its corners.
 * Entry: the slope's values. Exit: saucer_slope_things and its count saucer_slope_thing_count.
 */
void PlaceSlopeThings(SlopeWork *work)
{
    DrawnPiece *drawn;
    SVECTOR *corner;
    u32 numbers;
    s32 count;
    s32 i;

    drawn = saucer_drawn_pieces;
    count = work->drawnCount;
    while (--count != -1) {
        work->screen = drawn->screen;
        numbers = saucer_course_parts[drawn->part].things[drawn->piece];
        if (numbers != 0) {
            SlopeThing *thing = &saucer_slope_things[saucer_slope_thing_count++];

            thing->screen = work->screen;
            thing->kind = 0;
            thing->model = numbers & 0xFF;
            thing->drawMode = 0;
            thing->drawValue = 0;
            for (numbers >>= 8; numbers != 0; numbers >>= 8) {
                SlopeThing *thing = &saucer_slope_things[saucer_slope_thing_count++];

                thing->kind = 2;
                thing->model = numbers & 0xFF;
                thing->drawMode = 0;
                thing->drawValue = 0;
            }
        } else {
            work->turn.t[0] = work->screen.t[0];
            work->turn.t[1] = work->screen.t[1];
            work->turn.t[2] = work->screen.t[2];
            for (i = 0; i < 6; i++) {
                SlopeThing *thing;

                corner = &drawn->coursePiece->corner[saucer_edge_thing_corners[i]];
                work->point.vx = corner->vx;
                work->point.vy = corner->vy;
                work->point.vz = corner->vz;
                gte_SetRot(&work->screen);
                gte_LoadV0(&work->point);
                gte_rtv0();
                gte_StoreSum(work->screen.t);
                work->screen.t[0] += work->turn.t[0];
                work->screen.t[1] += work->turn.t[1];
                work->screen.t[2] += work->turn.t[2];
                thing = &saucer_slope_things[saucer_slope_thing_count++];
                thing->screen = work->screen;
                thing->kind = 0;
                thing->model = 175;
                thing->drawMode = 2;
                thing->drawValue = 0;
            }
        }
        drawn++;
    }
}
