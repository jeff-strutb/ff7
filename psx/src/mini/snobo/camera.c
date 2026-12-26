/* The snowboard game's camera: where it looks, and how it follows the rider. */
#include "ff7.h"
#include "gte.h"
#include "snobo.h"
#include "snobo_gte_single.h"

/*
 * @routine snobo 800A4A8C FindCameraTarget
 * WHAT IT DOES: Finds the place the camera looks at.
 * HOW: The place on the course's middle line beside the rider. Its height lies between the heights of the piece's
 *      first and last row, by the way the rider has gone inside the piece. It is no more than 64 below the rider. In
 *      the end only the height is used: the other two values are the rider's own.
 * Entry: the rider's place within the piece, the piece, the fast RAM. Exit: rider_camera.target.
 */
void FindCameraTarget(SVECTOR *spot, CoursePiece *piece, MathWork *work)
{
    SVECTOR *corner;
    s32 floor;
    s32 first;
    s32 second;
    s32 height;
    s32 limit;
    s32 bend;
    s32 angle;

    floor = course_part->places[piece_in_part].y;
    corner = course_pieces[course_part->pieces[piece_in_part]].corner;
    first = floor;
    second = floor + corner[6].vy;
    height = (first + second >> 1) - piece_origin.vy;
    first = floor + corner[42].vy;
    second = floor + corner[48].vy;
    limit = (first + second >> 1) - piece_origin.vy;
    bend = piece->bendCentre;
    if (bend != 0) {
        work->corner[0].vy = 0;
        work->corner[0].vz = 0;
        angle = angle_in_piece;
        SET_TURN(&work->turn, angle);
        if (bend > 0) {
            work->corner[0].vx = bend + piece->corner[3].vx;
            ApplyMatrixSV(&work->turn, &work->corner[0], &work->corner[0]);
            work->corner[0].vx -= bend;
        } else {
            bend = piece->corner[3].vx - bend;
            work->corner[0].vx = -bend;
            ApplyMatrixSV(&work->turn, &work->corner[0], &work->corner[0]);
            work->corner[0].vx += bend + piece->corner[3].vx;
        }
        height = (limit - height) * abs(angle_in_piece) / piece->bendAngle + height;
    } else {
        work->corner[0].vx = piece->corner[3].vx;
        work->corner[0].vz = spot->vz;
        height = (limit - height) * spot->vz / piece->corner[5].pad + height;
    }
    limit = (story_rider.place.vy >> 12) - piece_origin.vy + 64;
    rider_camera.target.vy = height < limit ? height : limit;
    rider_camera.target.vx = (story_rider.place.vx >> 12) - piece_origin.vx;
    rider_camera.target.vz = (story_rider.place.vz >> 12) - piece_origin.vz;
}

/*
 * @routine snobo 800A4D38 MoveRaceCamera
 * WHAT IT DOES: Moves the camera behind the rider during the race.
 * HOW: A table by the rider's step says whether the camera turns after his movement (1), after the course (2) or
 *      stays (0). It turns no more than 0x200 away from the course, and the faster he is the faster it turns. It
 *      tilts with the slope by 4 a frame. Last the rider's place on the screen is worked out, and the picture is
 *      moved when he would be above or below it.
 * Entry: the fast RAM. Exit: the view's matrix snowboard_view.
 */
void MoveRaceCamera(MathWork *work)
{
    CameraState *camera;
    s32 heading;
    s32 amount;
    s32 y;

    if (piece_in_part < 0) {
        return;
    }
    camera = &rider_camera;
    switch (step_camera_kinds[(u8)story_rider.step]) {
    case 1:
        if (story_rider.speed > 128) {
            heading = ratan2(-story_rider.velocity.x, -story_rider.velocity.z) & 0xFFF;
            goto turn;
        }
    case 2:
        heading = path_angle;
    turn:
        amount = heading - path_angle & 0xFFF;
        if (amount > 0x400 && amount < 0xC00) {
            heading = heading + 0x800 & 0xFFF;
        }
        amount = heading - path_angle & 0xFFF;
        if (amount > 0x200 && amount < 0x800) {
            heading = path_angle + 0x200;
        } else if (amount > 0x800 && amount < 0xE00) {
            heading = path_angle - 0x200;
        }
        amount = story_rider.speed >> 4;             /* worked out twice, the first time for nothing */
        if (amount < 4) {
            amount = 4;
        }
        heading = 0x800 - heading & 0xFFF;
        amount = story_rider.speed >> 4;
        if (amount < 4) {
            amount = 4;
        }
        camera->angle.vy = TurnTowardAngle(heading, camera->angle.vy, amount);
        break;
    }
    if (course_part->pieceFlags[piece_in_part] & 8) {
        heading = 64;
    } else if (story_rider.airFrames > 8) {
        heading = 128;
    } else {
        heading = course_pieces[course_part->pieces[piece_in_part]].slope * 3;
    }
    heading += 64;
    heading -= camera->angle.vx;
    if (heading != 0) {
        camera->angle.vx += heading > 0 ? 4 : -4;
    }
    camera->angle.vz = 0;
    RotMatrix(&rider_camera.angle, &snowboard_view);
    ApplyMatrixSV(&snowboard_view, &rider_camera.target, &work->corner[0]);
    snowboard_view.t[0] = -work->corner[0].vx;
    snowboard_view.t[1] = 128 - work->corner[0].vy;
    snowboard_view.t[2] = 320 - work->corner[0].vz;
    SET_RIDER_SPOT(&work->corner[0]);
    SetGeomOffset(0, 0);
    SetGeomScreen(160);
    SetRotMatrix(&snowboard_view);
    SetTransMatrix(&snowboard_view);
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
    snowboard_view.t[1] += y;
}

/*
 * @routine snobo 800A50B4 MoveCameraFromPlace
 * WHAT IT DOES: Moves the camera as the routine before does, but from a place that a table gives.
 * HOW: The turns and the place of camera_place are added to what the course and the slope ask for. In mode 1 the camera
 *      looks along the course, and while bit 0 of snowboard_buttons_held is set the tilt is taken over at once.
 * Entry: the fast RAM, the mode. Exit: the view's matrix snowboard_view.
 */
void MoveCameraFromPlace(MathWork *work, s32 mode)
{
    CameraState *camera;
    CameraPlace *from;
    s16 heading;
    s16 amount;
    s16 tilt;
    s32 y;

    if (piece_in_part < 0) {
        return;
    }
    camera = &rider_camera;
    from = &camera_place;
    if (mode == 1) {
        heading = -path_angle + from->angle.vy & 0xFFF;
        camera->angle.vy = TurnTowardAngle(heading, camera->angle.vy, 64);
    } else {
        switch (step_camera_kinds[(u8)story_rider.step]) {
        case 1:
            if (story_rider.speed > 128) {
                heading = ratan2(-story_rider.velocity.x, -story_rider.velocity.z) & 0xFFF;
                goto turn;
            }
        case 2:
            heading = path_angle;
        turn:
            amount = heading - path_angle & 0xFFF;
            if (amount > 0x400 && amount < 0xC00) {
                heading = heading + 0x800 & 0xFFF;
            }
            amount = heading - path_angle & 0xFFF;
            if (amount > 0x200 && amount < 0x800) {
                heading = path_angle + 0x200;
            } else if (amount > 0x800 && amount < 0xE00) {
                heading = path_angle - 0x200;
            }
            amount = story_rider.speed >> 4;
            if (amount < 4) {
                amount = 4;
            }
            heading = 0x800 - heading & 0xFFF;
            camera->angle.vy = TurnTowardAngle(heading, camera->angle.vy, amount);
            break;
        }
    }
    if (course_part->pieceFlags[piece_in_part] & 8) {
        tilt = 64;
    } else if (story_rider.airFrames > 8) {
        tilt = 128;
    } else {
        tilt = course_pieces[course_part->pieces[piece_in_part]].slope * 3;
    }
    tilt += from->angle.vx;
    if (mode == 1 && (snowboard_buttons_held & 1)) {
        camera->angle.vx = tilt;
    } else {
        tilt -= camera->angle.vx;
        if (tilt != 0) {
            camera->angle.vx += tilt > 0 ? 4 : -4;
        }
    }
    camera->angle.vz = from->angle.vz;
    RotMatrix(&rider_camera.angle, &work->turn);
    ApplyMatrixSV(&work->turn, &rider_camera.target, &work->corner[0]);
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
    snowboard_view = work->turn;
}

/*
 * @routine snobo 800A5508 SetLastPieceView
 * WHAT IT DOES: Puts the point everything is measured from on the first piece of the part's edge.
 * HOW: Takes a corner beside the rider's triangle, moves it 128 back, turns it by the piece's angle and adds the
 *      piece's place.
 * Entry: the fast RAM. Exit: piece_origin.
 */
void SetLastPieceView(MathWork *work)
{
    CoursePiece *piece;
    SVECTOR *corner;
    Place *place;
    s16 pieceInCourse;
    s32 angle;
    s32 number;

    pieceInCourse = part_last_pieces[course_part_number];
    angle = piece_angle;
    SET_TURN(&work->turn, angle);
    number = finish_edge_corners[(face_number >> 1) % 6];
    piece = &course_pieces[course_piece_kinds[pieceInCourse]];
    corner = &piece->corner[number];
    work->corner[0].vx = corner->vx;
    work->corner[0].vy = corner->vy;
    work->corner[0].vz = corner->vz - 128;
    ApplyMatrix(&work->turn, &work->corner[0], &work->vector[0]);
    place = &course_places[pieceInCourse];
    piece_origin.vx = work->vector[0].vx + place->x;
    piece_origin.vy = work->vector[0].vy + place->y;
    piece_origin.vz = work->vector[0].vz + place->z;
}

/*
 * @routine snobo 800A56C4 SetCameraBehindRider
 * WHAT IT DOES: Sets the camera behind the rider at once.
 * HOW: The turns are those of camera_place with the piece's angle taken off, the place is its place.
 * Entry: the fast RAM. Exit: the view's matrix snowboard_view.
 */
void SetCameraBehindRider(MathWork *work)
{
    SET_RIDER_SPOT(&rider_camera.target);
    rider_camera.angle.vx = camera_place.angle.vx;
    rider_camera.angle.vy = -piece_angle + camera_place.angle.vy & 0xFFF;
    rider_camera.angle.vz = camera_place.angle.vz;
    RotMatrix(&rider_camera.angle, &work->turn);
    ApplyMatrixSV(&work->turn, &rider_camera.target, &work->corner[0]);
    work->turn.t[0] = camera_place.place.vx - work->corner[0].vx;
    work->turn.t[1] = camera_place.place.vy - work->corner[0].vy;
    work->turn.t[2] = camera_place.place.vz - work->corner[0].vz;
    snowboard_view = work->turn;
}

/*
 * @routine snobo 800A5848 AimStillCamera
 * WHAT IT DOES: Lets a camera that stands still look at the rider.
 * HOW: The two angles come from the way to him. The camera stands 96 above the point all is measured from.
 * Entry: the fast RAM. Exit: the view's matrix snowboard_view.
 */
void AimStillCamera(MathWork *work)
{
    s32 x;
    s32 z;
    s32 distance;

    x = (story_rider.place.vx >> 12) - piece_origin.vx;
    z = (story_rider.place.vz >> 12) - piece_origin.vz;
    distance = SquareRoot0(x * x + z * z);
    work->corner[0].vx = ratan2((story_rider.place.vy >> 12) - piece_origin.vy, distance);
    work->corner[0].vy = -ratan2(x, z);
    work->corner[0].vz = 0;
    RotMatrix(&work->corner[0], &work->turn);
    work->turn.t[0] = 0;
    work->turn.t[1] = 96;
    work->turn.t[2] = 0;
    snowboard_view = work->turn;
}
