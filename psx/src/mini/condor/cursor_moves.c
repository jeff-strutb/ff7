/* The moves of the cursor and of the view over the map. */
#include "fort_play.h"

/* The largest place of the view, and the middle and the edges of the screen for the cursor. */
#define VIEW_RIGHT 192
#define VIEW_BOTTOM 804
#define MIDDLE_X 160
#define MIDDLE_Y 104
#define CURSOR_RIGHT 320
#define CURSOR_BOTTOM 204

/* A place that has gone below 0. */
#define PASSED_ZERO 0x8000

/*
 * @routine condor 800AB6B0 MoveFortCursor
 * WHAT IT DOES: Moves the cursor that is in use with the arrow buttons.
 * HOW: The target cursor is used while an order is aimed or something else goes on, except in a notice.
 * Entry: the buttons. Exit: nothing.
 */
void MoveFortCursor(s32 buttons)
{
    FortCursor *cursor;

    if (!fort_notice) {
        cursor = &fort_target;
    } else {
        cursor = &fort_cursor;
    }
    if (fort_cursor_mode != CURSOR_AIMS && !fort_state) {
        cursor = &fort_cursor;
    }
    MoveFortCursorPlace(buttons, cursor);
}

/*
 * @routine condor 800AB71C MoveFortCursorPlace
 * WHAT IT DOES: Moves a cursor one pixel, and the view with it when it can.
 * HOW: A cursor in the middle of the screen moves the view and stays there. It leaves the middle only when the view has
 *      come to the edge of the map, and then stops at the edge of the screen.
 * Entry: the buttons and the cursor. Exit: the cursor's new place; the view and the camera are moved.
 */
void MoveFortCursorPlace(s32 buttons, FortCursor *cursor)
{
    FortCursor inView;
    s32 moves;

    inView.x = cursor->x - fort_view_x;
    inView.y = cursor->y - fort_view_y;
    if (buttons & 0x1000) {
        moves = 0;
        if (inView.y > MIDDLE_Y) {
            moves++;
        } else {
            fort_view_y--;
            if (fort_view_y > PASSED_ZERO) {
                fort_view_y = 0;
                moves++;
            } else {
                fort_camera_place.vy++;
            }
        }
        if (moves) {
            inView.y--;
            if (inView.y < 0) {
                inView.y = 0;
            }
        }
    }
    if (buttons & 0x4000) {
        moves = 0;
        if (inView.y < MIDDLE_Y) {
            moves++;
        } else {
            fort_view_y++;
            if (fort_view_y > VIEW_BOTTOM) {
                fort_view_y = VIEW_BOTTOM;
                moves++;
            } else {
                fort_camera_place.vy--;
            }
        }
        if (moves) {
            inView.y++;
            if (inView.y >= CURSOR_BOTTOM) {
                inView.y = CURSOR_BOTTOM;
            }
        }
    }
    if (buttons & 0x8000) {
        moves = 0;
        if (inView.x > MIDDLE_X) {
            moves++;
        } else {
            fort_view_x--;
            if (fort_view_x > PASSED_ZERO) {
                fort_view_x = 0;
                fort_camera_place.vx &= ~7;
                moves++;
            } else {
                fort_camera_place.vx++;
            }
        }
        if (moves) {
            inView.x--;
            if (inView.x < 0) {
                inView.x = 0;
            }
        }
    }
    if (buttons & 0x2000) {
        moves = 0;
        if (inView.x < MIDDLE_X) {
            moves++;
        } else {
            fort_view_x++;
            if (fort_view_x > VIEW_RIGHT) {
                fort_view_x = VIEW_RIGHT;
                fort_camera_place.vx &= ~7;
                moves++;
            } else {
                fort_camera_place.vx--;
            }
        }
        if (moves) {
            inView.x++;
            if (inView.x >= CURSOR_RIGHT) {
                inView.x = CURSOR_RIGHT;
            }
        }
    }
    cursor->x = inView.x + fort_view_x;
    cursor->y = inView.y + fort_view_y;
}

/*
 * @routine condor 800ABA58 ScrollFortView
 * WHAT IT DOES: Moves the view one pixel with the arrow buttons.
 * HOW: The view stops at the edges of the map. The camera goes the other way.
 * Entry: the buttons. Exit: nothing.
 */
void ScrollFortView(s32 buttons)
{
    if (buttons & 0x1000) {
        fort_view_y--;
        if (fort_view_y > PASSED_ZERO) {
            fort_view_y = 0;
        } else {
            fort_camera_place.vy++;
        }
    }
    if (buttons & 0x4000) {
        fort_view_y++;
        if (fort_view_y > VIEW_BOTTOM) {
            fort_view_y = VIEW_BOTTOM;
        } else {
            fort_camera_place.vy--;
        }
    }
    if (buttons & 0x8000) {
        fort_view_x--;
        if (fort_view_x > PASSED_ZERO) {
            fort_view_x = 0;
            fort_camera_place.vx &= ~7;
        } else {
            fort_camera_place.vx++;
        }
    }
    if (buttons & 0x2000) {
        fort_view_x++;
        if (fort_view_x > VIEW_RIGHT) {
            fort_view_x = VIEW_RIGHT;
            fort_camera_place.vx &= ~7;
        } else {
            fort_camera_place.vx--;
        }
    }
}
