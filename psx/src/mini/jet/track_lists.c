/* The lists of what is drawn of the coaster's track. The loaded file says for every step of the ride which triangles
 * and which track pieces come into view and which go out of it. A run of numbers in it ends with 0xFFFF. */
#include "ff7.h"
#include "coaster.h"

#define NONE 0xFFFF

/*
 * @routine jet 800A334C SetUpCoasterScenery
 * WHAT IT DOES: Empties the lists of triangles and track pieces and goes back to the start of the ride.
 * HOW: The four pointers go to the beginnings of the loaded runs, and every link is cleared.
 * Entry: nothing. Exit: coaster_is_first_frame is 1, so that the first frame takes one step more.
 */
void SetUpCoasterScenery(void)
{
    s32 i;

    coaster_position = 0xFFFE;
    coaster_old_position = 0;
    coaster_triangles_in = coaster_triangle_in_runs;
    coaster_triangles_out = coaster_triangle_out_runs;
    coaster_pieces_in = coaster_piece_in_runs;
    coaster_pieces_out = coaster_piece_out_runs;
    for (i = 0; i < 12000; i++) {
        coaster_triangle_links[i].before = NONE;
        coaster_triangle_links[i].next = NONE;
    }
    coaster_listed_triangles = 0;
    for (i = 0; i < 9000; i++) {
        coaster_piece_links[i].before = NONE;
        coaster_piece_links[i].next = NONE;
    }
    coaster_piece_count = 0;
    coaster_is_first_frame = 1;
}

/*
 * @routine jet 800A3414 MoveCoasterScenery
 * WHAT IT DOES: Moves the view on along the track and brings both lists up to date. Nothing calls it: AddCoasterScenery and
 *      RemoveCoasterScenery share its work, the one before the drawing and the other behind it.
 * HOW: The place has 18 bits below the step. For each step passed, a run of numbers is added to each list and a run is
 *      taken out.
 * Entry: how far the car moves. Exit: coaster_position and the step coaster_step are the new ones.
 */
void MoveCoasterScenery(s32 speed)
{
    s32 i;
    s32 steps;
    s32 number;
    u32 before;

    coaster_old_position = coaster_position;
    before = coaster_old_position >> 18;
    coaster_position += speed;
    steps = (coaster_position >> 18) - before;
    coaster_step += steps;
    for (i = 0; i < (u32)(steps + coaster_is_first_frame); i++) {
        while (1) {
            number = *coaster_triangles_in++;
            if (number == NONE) {
                break;
            }
            ShowSceneryTriangle(number);
        }
        while (1) {
            number = *coaster_triangles_out++;
            if (number == NONE) {
                break;
            }
            HideSceneryTriangle(number);
        }
    }
    for (i = 0; i < (u32)steps; i++) {
        while (1) {
            number = *coaster_pieces_in++;
            if (number == NONE) {
                break;
            }
            ShowTrackPiece(number);
        }
        while (1) {
            number = *coaster_pieces_out++;
            if (number == NONE) {
                break;
            }
            HideTrackPiece(number);
        }
    }
    if (coaster_is_first_frame == 1) {
        coaster_is_first_frame = 0;
    }
}

/*
 * @routine jet 800A35DC AddCoasterScenery
 * WHAT IT DOES: Moves the view on along the track and adds what comes into view.
 * HOW: The place has 18 bits below the step. For each step passed, the next run of triangles and the next run of track
 *      pieces are added.
 * Entry: how far the car moves. Exit: coaster_position, the step coaster_step, and coaster_frame_steps, the steps of this frame.
 */
void AddCoasterScenery(s32 speed)
{
    s32 i;
    s32 number;
    u32 before;

    coaster_old_position = coaster_position;
    before = coaster_old_position >> 18;
    coaster_position += speed;
    coaster_frame_steps = (coaster_position >> 18) - before;
    coaster_step += coaster_frame_steps;
    for (i = 0; i < (u32)(coaster_frame_steps + coaster_is_first_frame); i++) {
        while (1) {
            number = *coaster_triangles_in++;
            if (number == NONE) {
                break;
            }
            ShowSceneryTriangle(number);
        }
    }
    for (i = 0; i < (u32)coaster_frame_steps; i++) {
        while (1) {
            number = *coaster_pieces_in++;
            if (number == NONE) {
                break;
            }
            ShowTrackPiece(number);
        }
    }
}

/*
 * @routine jet 800A372C RemoveCoasterScenery
 * WHAT IT DOES: Takes out of the lists what went out of view in this frame.
 * HOW: As AddCoasterScenery, with the runs of what goes, for the same number of steps.
 * Entry: a value not used. Exit: coaster_is_first_frame is 0 from the first frame on.
 */
void RemoveCoasterScenery(s32 speed)
{
    s32 i;
    s32 number;

    for (i = 0; i < (u32)(coaster_frame_steps + coaster_is_first_frame); i++) {
        while (1) {
            number = *coaster_triangles_out++;
            if (number == NONE) {
                break;
            }
            HideSceneryTriangle(number);
        }
    }
    for (i = 0; i < (u32)coaster_frame_steps; i++) {
        while (1) {
            number = *coaster_pieces_out++;
            if (number == NONE) {
                break;
            }
            HideTrackPiece(number);
        }
    }
    if (coaster_is_first_frame == 1) {
        coaster_is_first_frame = 0;
    }
}

/*
 * @routine jet 800A385C ShowSceneryTriangle
 * WHAT IT DOES: Adds a triangle to the end of the list of those drawn.
 * HOW: The links lie in a table with an entry for each triangle. Its old link is read, but not used.
 * Entry: the triangle's number. Exit: nothing.
 */
void ShowSceneryTriangle(u16 triangle)
{
    u16 before;
    u16 next;

    before = coaster_triangle_links[triangle].before;
    next = coaster_triangle_links[triangle].next;
    if (coaster_listed_triangles == 0) {
        coaster_first_triangle = triangle;
        coaster_last_triangle = triangle;
        coaster_listed_triangles = 1;
    } else {
        coaster_triangle_links[triangle].before = coaster_last_triangle;
        coaster_triangle_links[coaster_last_triangle].next = triangle;
        coaster_last_triangle = triangle;
        coaster_listed_triangles++;
    }
}

/*
 * @routine jet 800A38D4 HideSceneryTriangle
 * WHAT IT DOES: Takes a triangle out of the list of those drawn.
 * HOW: Its two neighbours are linked with each other, or the list's end is moved. Then its own link is cleared.
 * Entry: the triangle's number. Exit: nothing.
 */
void HideSceneryTriangle(u16 triangle)
{
    u16 before;
    u16 next;

    before = coaster_triangle_links[triangle].before;
    next = coaster_triangle_links[triangle].next;
    if (before != NONE) {
        coaster_triangle_links[before].next = next;
    } else {
        coaster_first_triangle = next;
    }
    if (next != NONE) {
        coaster_triangle_links[next].before = before;
    } else {
        coaster_last_triangle = before;
    }
    coaster_triangle_links[triangle].before = NONE;
    coaster_triangle_links[triangle].next = NONE;
    coaster_listed_triangles--;
}

/*
 * @routine jet 800A3980 ShowTrackPiece
 * WHAT IT DOES: Adds a track piece to the end of the list of those drawn.
 * HOW: As ShowSceneryTriangle, with the links of the track pieces.
 * Entry: the piece's number. Exit: nothing.
 */
void ShowTrackPiece(u16 piece)
{
    if (coaster_piece_count == 0) {
        coaster_piece_links[piece].before = NONE;
        coaster_piece_links[piece].next = NONE;
        coaster_first_piece = piece;
        coaster_last_piece = piece;
        coaster_piece_count = 1;
    } else {
        coaster_piece_links[piece].before = coaster_last_piece;
        coaster_piece_links[piece].next = NONE;
        coaster_piece_links[coaster_last_piece].next = piece;
        coaster_last_piece = piece;
        coaster_piece_count++;
    }
}

/*
 * @routine jet 800A3A20 HideTrackPiece
 * WHAT IT DOES: Takes a track piece out of the list of those drawn.
 * HOW: As HideSceneryTriangle, but its own link is left as it was.
 * Entry: the piece's number. Exit: nothing.
 */
void HideTrackPiece(u16 piece)
{
    u16 before;
    u16 next;

    before = coaster_piece_links[piece].before;
    next = coaster_piece_links[piece].next;
    if (before != NONE) {
        coaster_piece_links[before].next = next;
    } else {
        coaster_first_piece = next;
    }
    if (next != NONE) {
        coaster_piece_links[next].before = before;
    } else {
        coaster_last_piece = before;
    }
    coaster_piece_count--;
}
