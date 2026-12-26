/* The camera of the Gold Saucer's snowboard game: following the rider, and going round him at the end. */
#include "ff7.h"
#include "gte.h"
#include "saucer_board.h"
#include "../snobo/snobo_gte.h"

/*
 * @routine snobo2 800A5F00 MoveSaucerRaceCamera
 * WHAT IT DOES: Moves the camera behind the rider during the race.
 * HOW: A table by the rider's step says whether the camera turns after his movement (1), after the course (2) or
 *      stays (0). It turns no more than 0x200 away from the course, and the faster he is the faster it turns. It
 *      tilts with the slope by 4 a frame. Last the rider's place on the screen is worked out, and the picture is
 *      moved when he would be above or below it.
 * Entry: the fast RAM. Exit: the view's matrix saucer_view.
 */
void MoveSaucerRaceCamera(MathWork *work)
{
    CameraState *camera;
    s32 heading;
    s32 amount;
    s32 value;
    s32 y;

    if (saucer_piece_in_part < 0) {
        return;
    }
    camera = &saucer_camera;
    switch (saucer_step_camera_kinds[(u8)saucer_rider.step]) {
    case 1:
        if (saucer_rider.speed > 128) {
            heading = ratan2(-saucer_rider.velocity.x, -saucer_rider.velocity.z) & 0xFFF;
            goto turn;
        }
    case 2:
        heading = saucer_path_angle;
    turn:
        amount = heading - saucer_path_angle & 0xFFF;
        if (amount > 0x400 && amount < 0xC00) {
            heading = heading + 0x800 & 0xFFF;
        }
        amount = heading - saucer_path_angle & 0xFFF;
        if (amount > 0x200 && amount < 0x800) {
            heading = saucer_path_angle + 0x200;
        } else if (amount > 0x800 && amount < 0xE00) {
            heading = saucer_path_angle - 0x200;
        }
        amount = saucer_rider.speed >> 4;             /* worked out twice, the first time for nothing */
        if (amount < 4) {
            amount = 4;
        }
        heading = 0x800 - heading & 0xFFF;
        amount = saucer_rider.speed >> 4;
        if (amount < 4) {
            amount = 4;
        }
        camera->angle.vy = TurnTowardAngle(heading, camera->angle.vy, amount);
        break;
    }
    if (saucer_course_part->pieceFlags[saucer_piece_in_part] & 8) {
        heading = 32;
    } else if (saucer_rider.airFrames > 8) {
        heading = 128;
    } else {
        heading = saucer_course_pieces[saucer_course_part->pieces[saucer_piece_in_part]].slope * 3;
    }
    heading += 64;
    value = camera->angle.vx;
    heading -= value;
    if (heading != 0) {
        if (heading > 0) {
            value += 4;
        } else {
            value -= 4;
        }
        camera->angle.vx = value;
    }
    camera->angle.vz = 0;
    RotMatrix(&saucer_camera.angle, &saucer_view);
    ApplyMatrixSV(&saucer_view, &saucer_camera.target, &work->corner[0]);
    saucer_view.t[0] = -work->corner[0].vx;
    saucer_view.t[1] = 128 - work->corner[0].vy;
    saucer_view.t[2] = 320 - work->corner[0].vz;
    SET_RIDER_SPOT(&work->corner[0]);
    SetGeomOffset(0, 0);
    SetGeomScreen(160);
    SetRotMatrix(&saucer_view);
    SetTransMatrix(&saucer_view);
    gte_LoadV0(&work->corner[0]);
    gte_rtps();
    gte_StoreXY(&work->point);
    y = work->point.vy;
    if (y < 0) {
        y = -y;
    } else if (y > 64) {
        y = (64 - y) * 2;
    } else {
        y = 0;
    }
    saucer_view.t[1] += y;
}

/*
 * @routine snobo2 800A627C MoveSaucerCameraFromPlace
 * WHAT IT DOES: Moves the camera as the routine before does, but from the place kept in saucer_camera_place.
 * HOW: The turns and the place of saucer_camera_place are added to what the course and the slope ask for. In mode 1 the camera
 *      looks along the course, and while bit 0 of saucer_buttons_held is set the tilt is taken over at once.
 * Entry: the fast RAM, the mode. Exit: the view's matrix saucer_view.
 */
void MoveSaucerCameraFromPlace(MathWork *work, s32 mode)
{
    CameraState *camera;
    CameraPlace *from;
    s16 heading;
    s16 amount;
    s16 tilt;
    s32 y;

    if (saucer_piece_in_part < 0) {
        return;
    }
    camera = &saucer_camera;
    from = &saucer_camera_place;
    if (mode == 1) {
        heading = -saucer_path_angle + from->angle.vy & 0xFFF;
        camera->angle.vy = TurnTowardAngle(heading, camera->angle.vy, 64);
    } else {
        switch (saucer_step_camera_kinds[(u8)saucer_rider.step]) {
        case 1:
            if (saucer_rider.speed > 128) {
                heading = ratan2(-saucer_rider.velocity.x, -saucer_rider.velocity.z) & 0xFFF;
                goto turn;
            }
        case 2:
            heading = saucer_path_angle;
        turn:
            amount = heading - saucer_path_angle & 0xFFF;
            if (amount > 0x400 && amount < 0xC00) {
                heading = heading + 0x800 & 0xFFF;
            }
            amount = heading - saucer_path_angle & 0xFFF;
            if (amount > 0x200 && amount < 0x800) {
                heading = saucer_path_angle + 0x200;
            } else if (amount > 0x800 && amount < 0xE00) {
                heading = saucer_path_angle - 0x200;
            }
            amount = saucer_rider.speed >> 4;
            if (amount < 4) {
                amount = 4;
            }
            heading = 0x800 - heading & 0xFFF;
            camera->angle.vy = TurnTowardAngle(heading, camera->angle.vy, amount);
            break;
        }
    }
    if (saucer_course_part->pieceFlags[saucer_piece_in_part] & 8) {
        tilt = 32;
    } else if (saucer_rider.airFrames > 8) {
        tilt = 128;
    } else {
        tilt = saucer_course_pieces[saucer_course_part->pieces[saucer_piece_in_part]].slope * 3;
    }
    tilt += from->angle.vx;
    if (mode == 1 && (saucer_buttons_held & 1)) {
        camera->angle.vx = tilt;
    } else {
        tilt -= camera->angle.vx;
        if (tilt != 0) {
            camera->angle.vx += tilt > 0 ? 4 : -4;
        }
    }
    camera->angle.vz = from->angle.vz;
    RotMatrix(&saucer_camera.angle, &work->turn);
    ApplyMatrixSV(&work->turn, &saucer_camera.target, &work->corner[0]);
    work->turn.t[0] = from->place.vx - work->corner[0].vx;
    work->turn.t[1] = from->place.vy - work->corner[0].vy;
    work->turn.t[2] = from->place.vz - work->corner[0].vz;
    SET_RIDER_SPOT(&work->corner[0]);
    SetGeomOffset(0, 0);
    SetGeomScreen(160);
    SetRotMatrix(&work->turn);
    SetTransMatrix(&work->turn);
    gte_LoadV0(&work->corner[0]);
    gte_rtps();
    gte_StoreXY(&work->point);
    y = work->point.vy;
    if ((s16)y < 0) {
        y = -y;
    } else if ((s16)y > 64) {
        y = (64 - y) * 2;
    } else {
        y = 0;
    }
    work->turn.t[1] += (s16)y;
    saucer_view = work->turn;
}

/*
 * @routine snobo2 800A6854 CircleSlopeCamera
 * WHAT IT DOES: Moves the camera round the rider after the finish.
 * HOW: The turn gets faster in the first 64 frames. The camera comes down to 48 and nearer up to 256, by 1 a frame.
 * Entry: the fast RAM. Exit: saucer_camera_place and the view's matrix saucer_view.
 */
void CircleSlopeCamera(MathWork *work)
{
    s16 speed;

    speed = saucer_camera_place.angle.pad;
    if (speed < 64) {
        speed++;
        saucer_camera_place.angle.pad = speed;
    }
    saucer_camera_place.angle.vy -= speed >> 4;
    if (saucer_camera_place.place.vy > 48) {
        saucer_camera_place.place.vy--;
    }
    if (saucer_camera_place.place.vz > 256) {
        saucer_camera_place.place.vz--;
    }
    AimSlopeCamera(work);
}
