/* The start of a race in the snowboard game of the Gold Saucer. */
#include "ff7.h"
#include "saucer_board.h"

/*
 * @routine snobo2 800A2EF0 ResetRide
 * WHAT IT DOES: Starts a race: clears its counters and puts the rider on a piece of the course.
 * HOW: He stands in the middle of the piece's first row, whose ends lie in the spare values of the corners, and looks
 *      along the piece. His triangle is looked up. Then the effects and the ghosts are set up. The ways to the second
 *      and to the third course are closed as long as the course before has fewer than 70 points.
 * Entry: the part of the course, the piece in it, the rider's first step. Exit: all of the race's state.
 */
void ResetRide(s32 part, s32 piece, s32 step)
{
    SVECTOR spot;
    MATRIX turn;
    CoursePiece *coursePiece;
    s32 angle;

    saucer_race_time.all = 0;
    saucer_race_time_before.all = 0;
    saucer_is_race_against_clock = 0;
    saucer_is_race_timed = 0;
    saucer_shown_speed = 0;
    saucer_is_race_paused = 0;
    saucer_spray_wait = 0;
    saucer_mistake_count = 0;
    saucer_balloon_points_taken = 0;
    saucer_has_boost = 0;
    saucer_course_number = 0;
    saucer_course_part_number = part;
    saucer_course_part = &saucer_course_parts[part];
    saucer_piece_in_part = piece;
    coursePiece = &saucer_course_pieces[saucer_course_part->pieces[piece]];
    saucer_camera_place = saucer_camera_start_place;
    saucer_camera.angle.vx = 0;
    saucer_camera.angle.vy = 0x800;
    saucer_camera.angle.vz = 0;
    angle = saucer_course_part->angles[piece];
    SET_TURN(&turn, angle);
    spot.vx = coursePiece->corner[0].pad + coursePiece->corner[2].pad >> 1;
    spot.vy = coursePiece->corner[3].vy + coursePiece->corner[45].vy >> 1;
    spot.vz = coursePiece->corner[3].pad + coursePiece->corner[5].pad >> 1;
    ApplyMatrixSV(&turn, &spot, &spot);
    saucer_piece_origin.vx = saucer_course_part->places[piece].x;
    saucer_piece_origin.vy = saucer_course_part->places[piece].y;
    saucer_piece_origin.vz = saucer_course_part->places[piece].z;
    saucer_rider.place.vx = spot.vx + saucer_piece_origin.vx << 12;
    saucer_rider.place.vy = spot.vy + saucer_piece_origin.vy << 12;
    saucer_rider.place.vz = spot.vz + saucer_piece_origin.vz << 12;
    saucer_rider.velocity.x = 0;
    saucer_rider.velocity.y = 0;
    saucer_rider.velocity.z = 0;
    saucer_rider.angle.vx = 0;
    saucer_rider.angle.vy = saucer_course_part->angles[piece];
    saucer_rider.angle.vz = 0;
    saucer_rider.slope.vx = saucer_rider.tilt.vx = 0;
    saucer_rider.slope.vy = saucer_rider.tilt.vy = 0;
    saucer_rider.slope.vz = saucer_rider.tilt.vz = 0;
    saucer_rider.step = step;
    saucer_rider.speed = 0;
    spot.vx = saucer_rider.place.vx >> 12;
    spot.vy = saucer_rider.place.vy >> 12;
    spot.vz = saucer_rider.place.vz >> 12;
    saucer_face_number = FindSlopeFace(&spot, coursePiece);
    ClearSnowPuffs();
    ClearSlopePieces();
    ClearSlopeActors();
    ResetRiderModelAndSound();
    InitFigurePage();
    saucer_ghost_rides[1].frame = -1;
    saucer_ghost_rides[2].frame = -1;
    saucer_ghost_rides[3].frame = -1;
    saucer_ghost_rides[0].frame = 0;
    saucer_ghost_rides[0].frameCount = 0;
    saucer_path_angle = 0;
    saucer_piece_angle = 0;
    saucer_was_race_finished = 0;
    saucer_step_state.time = 0;
    saucer_course_parts[2].isClosed = saucer_best_points[0] < 70;
    saucer_course_parts[4].isClosed = saucer_best_points[1] < 70;
}
