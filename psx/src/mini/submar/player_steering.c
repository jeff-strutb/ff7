/* How the player steers the submarine, and how the view changes from one kind to another. */
#include "ff7.h"
#include "gte.h"
#include "player_and_torpedoes.h"
#include "submar_gte_more.h"

#define THROTTLE_TOP 17              /* the last step the buttons set for good */
#define THROTTLE_STOPS 9
#define PITCH_LIMIT 512
#define STEER_LIMIT 16
#define FAR_VIEW 4

/* By the wheel's position, -16 to 16; each name is the middle of its table. */
extern s16 player_sub_pitch_rates[];
extern s16 player_sub_turn_rates[];
extern s16 player_sub_roll_rates[];
extern s16 player_sub_roll_angles[];

/*
 * @routine submar 800A76C8 SteerPlayerSub
 * WHAT IT DOES: Reads the buttons for the player's submarine: speed, height, direction, torpedoes and views.
 * HOW: The throttle has 17 steps that stay and one more at each end for as long as the button is held. When the way
 *      ahead is blocked the submarine turns by itself, away from the side that is blocked too, or as it turned last.
 *      The submarine, the camera and the course each keep angles of their own. The wheel moves by one a frame, goes
 *      back to the middle by itself and leans the submarine through four tables. Two buttons change the view.
 * Entry: the buttons. Exit: the player's submarine; the view is on its way while it changes.
 */
void SteerPlayerSub(void)
{
    u16 buttons;
    s32 throttle;
    s32 height;
    s32 view;

    buttons = sub_buttons_repeated;
    throttle = player_sub.throttle;
    if (buttons & PAD_FASTER) {
        throttle++;
    }
    if (buttons & PAD_SLOWER) {
        throttle--;
    }
    if (throttle > THROTTLE_TOP) {
        throttle = THROTTLE_TOP;
    }
    if (throttle < 1) {
        throttle = 1;
    }
    player_sub.throttle = throttle;
    player_sub.speed = player_sub_speeds[throttle];
    if (buttons & PAD_FIRE) {
        FirePlayerTorpedo();
    }
    buttons = sub_buttons[0];
    throttle = player_sub.throttle;
    if ((buttons & PAD_FASTER) && throttle == THROTTLE_TOP) {
        throttle++;
    }
    if ((buttons & PAD_SLOWER) && throttle == 1) {
        throttle--;
    }
    player_sub.throttle = throttle;
    player_sub.speed = player_sub_speeds[throttle];
    if (buttons & PAD_RIGHT) {
        player_sub.lastTurn = TURNED_RIGHT;
    } else if (buttons & PAD_LEFT) {
        player_sub.lastTurn = TURNED_LEFT;
    } else if (player_sub.warnings & WARN_AHEAD) {
        if (player_sub.wasBlocked == 0) {
            player_sub.wasBlocked = 1;
            if ((player_sub.warnings & (WARN_LEFT | WARN_RIGHT)) == WARN_LEFT) {
                buttons |= PAD_RIGHT;
                player_sub.lastTurn = TURNED_RIGHT;
            } else if ((player_sub.warnings & (WARN_LEFT | WARN_RIGHT)) == WARN_RIGHT) {
                buttons |= PAD_LEFT;
                player_sub.lastTurn = TURNED_LEFT;
            } else if (player_sub.lastTurn == TURNED_RIGHT) {
                buttons |= PAD_RIGHT;
            } else if (player_sub.lastTurn == TURNED_LEFT) {
                buttons |= PAD_LEFT;
            }
        } else if (player_sub.lastTurn == TURNED_RIGHT) {
            buttons |= PAD_RIGHT;
        } else if (player_sub.lastTurn == TURNED_LEFT) {
            buttons |= PAD_LEFT;
        }
    } else {
        player_sub.wasBlocked = 0;
    }
    height = player_sub.pos.vy;
    if (buttons & PAD_RISE) {
        height -= 0x1000;
    }
    if (buttons & PAD_DIVE) {
        height += 0x1000;
    }
    if (height < sub_stage.floor) {
        height = sub_stage.floor;
    }
    if (height > 0x400000) {
        height = 0x400000;
    }
    if (height < sea_cells[player_sub.cell].ground << 12) {
        player_sub.pos.vy = height;
    }
    {
        s16 pitch, heading;

        pitch = player_sub.rot.vx;
        heading = player_sub.rot.vy;
        if (buttons & PAD_UP) {
            pitch -= 16;
        }
        if (buttons & PAD_DOWN) {
            pitch += 16;
        }
        if (buttons & PAD_RIGHT) {
            heading += 32;
        }
        if (buttons & PAD_LEFT) {
            heading -= 32;
        }
        if (pitch > PITCH_LIMIT) {
            pitch = PITCH_LIMIT;
        }
        if (pitch < -PITCH_LIMIT) {
            pitch = -PITCH_LIMIT;
        }
        if (heading > 0x800) {
            heading -= 0x1000;
        }
        if (heading < -0x800) {
            heading += 0x1000;
        }
        player_sub.rot.vx = pitch;
        player_sub.rot.vy = heading;
    }
    {
        s16 pitch, heading;

        pitch = player_sub.cameraRot.vx;
        heading = player_sub.cameraRot.vy;
        if (buttons & PAD_UP) {
            pitch -= 16;
        }
        if (buttons & PAD_DOWN) {
            pitch += 16;
        }
        if (buttons & PAD_RIGHT) {
            heading += 32;
        }
        if (buttons & PAD_LEFT) {
            heading -= 32;
        }
        if (pitch > PITCH_LIMIT) {
            pitch = PITCH_LIMIT;
        }
        if (pitch < -PITCH_LIMIT) {
            pitch = -PITCH_LIMIT;
        }
        if (heading > 0x800) {
            heading -= 0x1000;
        }
        if (heading < -0x800) {
            heading += 0x1000;
        }
        player_sub.cameraRot.vx = pitch;
        player_sub.cameraRot.vy = heading;
    }
    {
        s16 heading;

        heading = player_sub.courseRot.vy;
        if (buttons & PAD_RIGHT) {
            heading += 32;
        }
        if (buttons & PAD_LEFT) {
            heading -= 32;
        }
        if (heading > 0x800) {
            heading -= 0x1000;
        }
        if (heading < -0x800) {
            heading += 0x1000;
        }
        player_sub.courseRot.vy = heading;
    }
    {
        s16 pitch, turn, roll;

        pitch = player_sub.steer.vx;
        turn = player_sub.steer.vy;
        roll = player_sub.steer.vz;
        if (player_sub.leansInTurns == 0 || player_sub.throttle == THROTTLE_STOPS) {
            buttons &= ~PAD_DIRECTIONS;
        }
        if (buttons & PAD_UP) {
            pitch++;
        } else if (buttons & PAD_DOWN) {
            pitch--;
        } else {
            if (pitch > 0) {
                pitch--;
            }
            if (pitch < 0) {
                pitch++;
            }
        }
        if (buttons & PAD_RIGHT) {
            turn--;
            roll++;
        } else if (buttons & PAD_LEFT) {
            turn++;
            roll--;
        } else {
            if (turn > 0) {
                turn--;
            }
            if (turn < 0) {
                turn++;
            }
            if (roll > 0) {
                roll--;
            }
            if (roll < 0) {
                roll++;
            }
        }
        if (pitch < -STEER_LIMIT) {
            pitch = -STEER_LIMIT;
        }
        if (turn < -STEER_LIMIT) {
            turn = -STEER_LIMIT;
        }
        if (roll < -STEER_LIMIT) {
            roll = -STEER_LIMIT;
        }
        if (pitch > STEER_LIMIT) {
            pitch = STEER_LIMIT;
        }
        if (turn > STEER_LIMIT) {
            turn = STEER_LIMIT;
        }
        if (roll > STEER_LIMIT) {
            roll = STEER_LIMIT;
        }
        player_sub.steer.vx = pitch;
        player_sub.steer.vy = turn;
        player_sub.steer.vz = roll;
        player_sub.turnRate.vx = player_sub_pitch_rates[pitch];
        player_sub.turnRate.vy = player_sub_turn_rates[turn];
        player_sub.turnRate.vz = player_sub_roll_rates[roll];
        player_sub.rot.vz = player_sub_roll_angles[roll];
    }
    buttons = sub_buttons_pressed[0];
    view = player_sub.view;
    if (buttons & PAD_VIEW) {
        view++;
        if (view > 3) {
            view = 0;
        }
        StartSubViewChange(view);
        sub_view_change.isChanging = 1;
        player_sub.view = view;
    } else if (buttons & PAD_FAR_VIEW) {
        player_sub.showsFarView ^= 1;
        if (player_sub.showsFarView == 1) {
            view = FAR_VIEW;
        }
        StartSubViewChange(view);
        sub_view_change.isChanging = 1;
    }
    if (sub_view_change.isChanging != 0) {
        MoveSubView();
    }
}

/* The way from one angle to another, the shorter way round. */
#define SHORTER_TURN(change, from, to) \
    change = (((to) + 0x1000) & 0xFFF) - (((from) + 0x1000) & 0xFFF); \
    if (change > 0x800) { \
        change -= 0x1000; \
    } \
    if (change < -0x800) { \
        change += 0x1000; \
    }

/*
 * @routine submar 800A7D60 StartSubViewChange
 * WHAT IT DOES: Starts the change to another view.
 * HOW: For the angles, the camera's distance and the length of the view the start, the end and the way between are
 *      kept. The tilt of the camera goes into the start when one of the two views follows it and the other does not.
 *      What else belongs to the view is taken over at once: where torpedoes start and what the sonar does.
 * Entry: the view, 0 to 4. Exit: sub_view_change.
 */
void StartSubViewChange(s32 view)
{
    s32 from;
    s32 to;
    s32 change;

    from = player_sub.viewRot.vx;
    if (player_sub.keepsPitch == 0 && sub_views[view].keepsPitch != 0) {
        from += player_sub.cameraRot.vx;
    } else if (player_sub.keepsPitch != 0 && sub_views[view].keepsPitch == 0) {
        from -= player_sub.cameraRot.vx;
    }
    sub_view_change.start.vx = from;
    to = sub_views[view].rot.vx;
    sub_view_change.end.vx = to;
    SHORTER_TURN(change, from, to);
    sub_view_change.change.vx = change;
    from = player_sub.viewRot.vy;
    sub_view_change.start.vy = from;
    to = sub_views[view].rot.vy;
    sub_view_change.end.vy = to;
    SHORTER_TURN(change, from, to);
    sub_view_change.change.vy = change;
    from = player_sub.viewRot.vz;
    sub_view_change.start.vz = from;
    to = sub_views[view].rot.vz;
    sub_view_change.end.vz = to;
    SHORTER_TURN(change, from, to);
    sub_view_change.change.vz = change;
    from = player_sub.cameraOffset;
    sub_view_change.startOffset = from;
    to = sub_views[view].cameraOffset;
    sub_view_change.endOffset = to;
    sub_view_change.changeOffset = to - from;
    from = sub_view_length;
    sub_view_change.startLength = from;
    to = sub_views[view].viewLength;
    sub_view_change.endLength = to;
    sub_view_change.changeLength = to - from;
    sub_view_change.progress = 0;
    sub_view_change.step = 256;
    player_sub.leansInTurns = sub_views[view].leansInTurns;
    player_sub.keepsPitch = sub_views[view].keepsPitch;
    torpedo_start_side = sub_views[view].torpedoSide;
    torpedo_start_up = sub_views[view].torpedoUp;
    sonar_range = sub_views[view].sonarRange;
    sonar_ring_width = sub_views[view].sonarRingWidth;
    sonar_ring_step = sub_views[view].sonarRingStep;
}

/*
 * @routine submar 800A7FC4 MoveSubView
 * WHAT IT DOES: Moves the view on while it changes from one kind to another.
 * HOW: The progress runs up to 4096. The geometry processor multiplies it with the way of each value.
 * Entry: sub_view_change. Exit: the view's angles, the camera's distance and the length of the view.
 */
void MoveSubView(void)
{
    s32 progress;
    s32 x, y, z;

    progress = sub_view_change.progress;
    if (progress < 4096) {
        gte_lddp(progress);
        gte_ldsv(&sub_view_change.change);
        gte_gpf12();
        gte_getir3(x, y, z);
        gte_ldir1v(sub_view_change.changeOffset);
        gte_ldir2v(sub_view_change.changeLength);
        gte_gpf12();
        player_sub.viewRot.vx = sub_view_change.start.vx + x;
        player_sub.viewRot.vy = sub_view_change.start.vy + y;
        player_sub.viewRot.vz = sub_view_change.start.vz + z;
        gte_getir1(x);
        gte_getir2(y);
        player_sub.cameraOffset = sub_view_change.startOffset + x;
        sub_view_length = sub_view_change.startLength + y;
        sub_view_change.progress = progress + sub_view_change.step;
    } else {
        player_sub.viewRot.vx = sub_view_change.end.vx;
        player_sub.viewRot.vy = sub_view_change.end.vy;
        player_sub.viewRot.vz = sub_view_change.end.vz;
        player_sub.cameraOffset = sub_view_change.endOffset;
        sub_view_length = sub_view_change.endLength;
        sub_view_change.progress = 0;
        sub_view_change.isChanging = 0;
    }
}
