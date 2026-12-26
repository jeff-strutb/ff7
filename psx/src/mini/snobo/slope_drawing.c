/* Drawing the snowboard game's slope: the pieces before the rider, their triangles, and the things on them. */
#include "ff7.h"
#include "gte.h"
#include "snobo.h"
#include "snobo_gte_single.h"

/* Lets `deepest` be no less than the depth of a corner. */
#define TAKE_DEEPER(deepest, value) { \
    if ((deepest) < (value)) { \
        (deepest) = (value); \
    } \
}

/*
 * @routine snobo 800A212C DrawSlope
 * WHAT IT DOES: Draws the slope: some pieces, beginning behind the rider, and the things that stand on them.
 * HOW: Goes back into the part before when the first piece lies there. After a piece of kind 3 the way parts: it
 *      follows the next part to the end of the count, then comes back for the other one, with the count kept at the
 *      parting. A piece takes its first row from the last row of the piece before it, or from the halved last row
 *      of a parting.
 * Entry: whether flat triangles are used, how many pieces behind the rider it begins, how many follow the first.
 * Exit: the packets are linked in, drawn_pieces lists the pieces, slope_things the things.
 */
void DrawSlope(s32 isFlat, s32 behind, s32 left)
{
    SlopeWork *work;
    s16 piece;
    s16 part;
    s16 before;

    work = (SlopeWork *)FAST_RAM;
    work->otherPart = 0;
    work->isFlat = isFlat;
    work->view = snowboard_view;
    work->left = left;
    work->riderPart = course_part_number;
    work->riderPiece = piece_in_part;
    work->orderTable = snowboard_order_table;
    work->packet = snowboard_packet;
    work->origin.x = piece_origin.vx;
    work->origin.y = piece_origin.vy;
    work->origin.z = piece_origin.vz;
    work->drawnCount = 0;
    piece = piece_in_part - behind;
    part = course_part_number;
    if (piece < 0) {
        before = course_part->before;
        if (before == 255) {
            piece = 0;
        } else {
            piece = piece + course_parts[before].pieceCount;
            if (piece < 0) {
                piece = 0;
            }
            part = before;
        }
    }
    work->piece = piece;
    work->part = part;
    work->coursePart = &course_parts[part];
    work->place = &work->coursePart->places[work->piece];
    SetSlopePiece(work);
    ProjectFirstPiece(work);
drawWay:
    DrawPieceTriangles(work);
    NoteDrawnPiece(work);
    work->clearedEachPart = 0;
    while (work->left-- > 0) {
        if (work->coursePiece->kind == 3) {
            work->part = work->coursePart->next;
            work->otherPart = work->coursePart->otherNext;
            work->coursePart = &course_parts[work->part];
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
        DrawPieceTriangles(work);
        NoteDrawnPiece(work);
    }
    if (work->otherPart != 0) {
        work->part = work->otherPart;
        work->otherPart = 0;
        work->coursePart = &course_parts[work->part];
        work->piece = 0;
        work->place = work->coursePart->places;
        work->left = work->leftAtParting;
        SetSlopePiece(work);
        if (ProjectNextPiece(work, work->sideXy + 6, work->sideDepth + 6, work->sideColour + 6) == 0) {
            goto drawWay;
        }
    }
    snowboard_packet = work->packet;
    ListSlopeThings(work);
    UpdateDrawnPieces(work);
    MoveStoryActors(work);
}

/*
 * @routine snobo 800A24C4 NoteDrawnPiece
 * WHAT IT DOES: Puts the present piece on the list of the pieces drawn in this frame, with its matrix.
 * HOW: The entry gets the numbers of part and piece, the address of the piece's corners and the matrix it was drawn
 *      with. The place in the list is the count of pieces drawn so far; no limit is looked at.
 * Entry: the slope's values. Exit: drawn_pieces is one longer.
 */
void NoteDrawnPiece(SlopeWork *work)
{
    DrawnPiece *drawn;

    drawn = &drawn_pieces[work->drawnCount];
    drawn->part = work->part;
    drawn->piece = work->piece;
    drawn->coursePiece = work->coursePiece;
    drawn->screen = work->screen;
    work->drawnCount++;
}

/*
 * @routine snobo 800A255C SetSlopePiece
 * WHAT IT DOES: Gets a piece of the course ready to be drawn: its matrix, and where its corners lie.
 * HOW: The piece's own turn about the upright axis and its place, measured from the rider's piece, are put into the
 *      view's matrix. The result stays set in the geometry processor.
 * Entry: the slope's values with part, piece and place. Exit: screen and coursePiece.
 */
void SetSlopePiece(SlopeWork *work)
{
    s32 angle;

    angle = work->coursePart->angles[work->piece];
    SET_TURN(&work->turn, angle);
    work->turn.t[0] = work->place->x - work->origin.x;
    work->turn.t[1] = work->place->y - work->origin.y;
    work->turn.t[2] = work->place->z - work->origin.z;
    gte_SetRot(&work->view);
    TURN_MATRIX(&work->turn, &work->screen);
    gte_SetTrans(&work->view);
    gte_LoadLongV0(work->turn.t);
    gte_rt();
    gte_StoreLong(work->screen.t);
    gte_SetRot(&work->screen);
    gte_SetTrans(&work->screen);
    work->coursePiece = &course_pieces[work->coursePart->pieces[work->piece]];
}

/*
 * @routine snobo 800A27FC ProjectNextPiece
 * WHAT IT DOES: Works out the corners of a piece on the screen, when a piece before it was drawn already.
 * HOW: The first row is taken over from that piece, which closes the seam. The other 42 corners go through the
 *      geometry processor, three at a time. Their colours are copied.
 * Entry: the slope's values; places, depths and colours of the row to take over. Exit: 0, always.
 */
s32 ProjectNextPiece(SlopeWork *work, s32 *xy, u32 *depth, u32 *colour)
{
    s32 *toXy;
    u32 *toDepth;
    u32 *toColour;
    SVECTOR *corner;
    u32 *own;
    s32 count;

    toXy = work->xy;
    toDepth = work->depth;
    toColour = work->colour;
    count = 7;
    while (--count != -1) {
        *toXy++ = *xy++;
        *toDepth++ = *depth++;
        *toColour++ = *colour++;
    }
    corner = &work->coursePiece->corner[7];
    count = 42;
    while (count > 0) {
        gte_LoadV3(corner, corner + 1, corner + 2);
        gte_rtpt();
        gte_StoreXY3(toXy, toXy + 1, toXy + 2);
        gte_StoreZ3(toDepth);
        count -= 3;
        corner += 3;
        toXy += 3;
        toDepth += 3;
    }
    count = 42;
    own = &work->coursePiece->colour[7];
    while (--count != -1) {
        *toColour++ = *own++;
    }
    if (work->coursePiece->kind == 3) {
        WidenForkRow(work);
    }
    return 0;
}

/*
 * @routine snobo 800A2934 DrawPieceTriangles
 * WHAT IT DOES: Draws the triangles of a piece.
 * HOW: There are three ways. A piece whose last row is nearer than 0x1000 is drawn in its 72 shaded triangles, one
 *      further away in 36 shaded squares. With the flat way each square is two triangles in one of the part's two
 *      colours, by turns. What shows its back or lies outside the depths 1 to 0xFFF is left out. The deepest
 *      corner gives the place in the ordering table.
 * Entry: the slope's values with corners, depths and colours. Exit: the packets are linked in.
 */
void DrawPieceTriangles(SlopeWork *work)
{
    if (!(work->isFlat & 1)) {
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
        work->flatColour[0] = flat_slope_colours[work->part][0];
        work->flatColour[1] = flat_slope_colours[work->part][1];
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
 * @routine snobo 800A2FD4 ProjectFirstPiece
 * WHAT IT DOES: Works out the corners of the first piece that is drawn.
 * HOW: All 49 go through the geometry processor, three at a time. The colours of the first row are those of the last
 *      row of the piece before, which may be the last one of the part before; the very first piece has its own.
 * Entry: the slope's values. Exit: corners, depths and colours are in the fast RAM.
 */
void ProjectFirstPiece(SlopeWork *work)
{
    s32 *toXy;
    u32 *toDepth;
    SVECTOR *corner;
    u32 *toColour;
    u32 *colour;
    CoursePart *other;
    s32 before;
    s32 part;
    s32 left;
    s32 count;

    toXy = work->xy;
    toDepth = work->depth;
    corner = work->coursePiece->corner;
    left = 49;
    while (left > 0) {
        gte_LoadV3(corner, corner + 1, corner + 2);
        gte_rtpt();
        gte_StoreXY3(toXy, toXy + 1, toXy + 2);
        gte_StoreZ3(toDepth);
        left -= 3;
        corner += 3;
        toXy += 3;
        toDepth += 3;
    }
    before = work->piece - 1;
    if (before < 0) {
        part = work->coursePart->before;
        if (part == 255) {
            colour = work->coursePiece->colour;
        } else {
            other = &course_parts[part];
            colour = &course_pieces[other->pieces[other->pieceCount - 1]].colour[42];
        }
    } else {
        colour = &course_pieces[work->coursePart->pieces[before]].colour[42];
    }
    toColour = work->colour;
    count = 7;
    while (--count != -1) {
        *toColour++ = *colour++;
    }
    count = 42;
    colour = &work->coursePiece->colour[7];
    while (--count != -1) {
        *toColour++ = *colour++;
    }
    if (work->coursePiece->kind == 3) {
        WidenForkRow(work);
    }
}

/*
 * @routine snobo 800A318C WidenForkRow
 * WHAT IT DOES: Makes the first rows of the two ways behind a parting.
 * HOW: Puts a corner halfway between each two of the piece's last row, for its place on the screen, its depth and its
 *      colour. That gives 13 corners, seven for each way with the middle one shared.
 * Entry: the slope's values. Exit: sideXy, sideDepth and sideColour.
 */
void WidenForkRow(SlopeWork *work)
{
    s32 to;
    s32 from;

    to = 0;
    for (from = 42; from < 48; from++) {
        s32 first;
        s32 second;
        ScreenWord middle;
        u32 firstDepth;
        u32 secondDepth;
        u32 firstColour;
        u32 secondColour;
        ColourWord mixed;

        first = work->xy[from];
        second = work->xy[from + 1];
        work->sideXy[to] = first;
        middle.at.vx = (s16)first + (s16)second >> 1;
        middle.at.vy = (first >> 16) + (second >> 16) >> 1;
        work->sideXy[to + 1] = middle.all;
        firstDepth = work->depth[from];
        secondDepth = work->depth[from + 1];
        work->sideDepth[to] = firstDepth;
        work->sideDepth[to + 1] = firstDepth + secondDepth >> 1;
        firstColour = work->colour[from];
        secondColour = work->colour[from + 1];
        mixed.rgb.r = (u8)firstColour + (u8)secondColour >> 1;
        mixed.rgb.g = (u8)(firstColour >> 8) + (u8)(secondColour >> 8) >> 1;
        mixed.rgb.b = (u8)(firstColour >> 16) + (u8)(secondColour >> 16) >> 1;
        mixed.rgb.cd = firstColour >> 24;
        work->sideColour[to] = firstColour;
        work->sideColour[to + 1] = mixed.all;
        to += 2;
    }
    work->sideXy[to] = work->xy[from];
    work->sideDepth[to] = work->depth[from];
    work->sideColour[to] = work->colour[from];
}

/*
 * @routine snobo 800A32E8 ListSlopeThings
 * WHAT IT DOES: Lists the things that stand on the pieces drawn in this frame.
 * HOW: A piece has up to four of them, a number each in one word: the first gets the piece's matrix, the others stand
 *      where it stands. A piece without any gets model 230 at six of its corners.
 * Entry: the slope's values. Exit: slope_things and its count slope_thing_count.
 */
void ListSlopeThings(SlopeWork *work)
{
    DrawnPiece *drawn;
    SVECTOR *corner;
    u32 numbers;
    s32 count;
    s32 i;

    drawn = drawn_pieces;
    count = work->drawnCount;
    while (--count != -1) {
        work->screen = drawn->screen;
        numbers = course_parts[drawn->part].things[drawn->piece];
        if (numbers != 0) {
            SlopeThing *thing = &slope_things[slope_thing_count++];

            thing->screen = work->screen;
            thing->kind = 0;
            thing->model = numbers & 0xFF;
            thing->drawMode = 0;
            thing->drawValue = 0;
            for (numbers >>= 8; numbers != 0; numbers >>= 8) {
                SlopeThing *thing = &slope_things[slope_thing_count++];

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

                corner = &drawn->coursePiece->corner[edge_thing_corners[i]];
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
                thing = &slope_things[slope_thing_count++];
                thing->screen = work->screen;
                thing->kind = 0;
                thing->model = 230;
                thing->drawMode = 2;
                thing->drawValue = 0;
            }
        }
        drawn++;
    }
}

/*
 * @routine snobo 800A3624 UpdateDrawnPieces
 * WHAT IT DOES: Moves the living things on the pieces drawn in this frame.
 * HOW: Hands the number of each piece within the whole course to their routine.
 * Entry: the slope's values. Exit: nothing.
 */
void UpdateDrawnPieces(SlopeWork *work)
{
    DrawnPiece *drawn;
    s16 count;

    drawn = drawn_pieces;
    count = work->drawnCount;
    while (--count != -1) {
        PlaceStoryPieceThings(part_first_pieces[drawn->part] + drawn->piece);
        drawn++;
    }
}
