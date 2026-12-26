/* The state of the snowboard race: where the rider is, the clock and the speed on the screen, and the start. */
#include "ff7.h"
#include "snobo.h"

#define SOUND_FILE 0x801FC000

/*
 * @routine snobo 800A17A4 KeepRiderPlace
 * WHAT IT DOES: Keeps the rider's place, so that a step off the slope can be undone.
 * HOW: Beside the place it notes three numbers: the piece within the part, the piece within the whole course, and the
 *      triangle. The part itself is not noted, nor the movement.
 * Entry: nothing. Exit: kept_rider_place.
 */
void KeepRiderPlace(void)
{
    kept_rider_place.place = story_rider.place;
    kept_rider_place.pieceInPart = piece_in_part;
    kept_rider_place.pieceInCourse = piece_in_course;
    kept_rider_place.faceNumber = face_number;
}

/*
 * @routine snobo 800A180C RestoreRiderPlace
 * WHAT IT DOES: Puts the rider back to the place he was kept at.
 * HOW: Copies the place, the two numbers of the piece and the triangle back. His movement and the part of the course
 *      stay as they are.
 * Entry: kept_rider_place. Exit: nothing.
 */
void RestoreRiderPlace(void)
{
    story_rider.place = kept_rider_place.place;
    piece_in_part = kept_rider_place.pieceInPart;
    piece_in_course = kept_rider_place.pieceInCourse;
    face_number = kept_rider_place.faceNumber;
}

/*
 * @routine snobo 800A1874 SetPieceOrigin
 * WHAT IT DOES: Takes over the place at which the rider's piece of the course begins.
 * HOW: The present part has a table with the place of each of its pieces, in whole pixels. The three values are
 *      copied from there.
 * Entry: the piece in piece_in_part. Exit: piece_origin.
 */
void SetPieceOrigin(void)
{
    Place *place;

    place = &course_part->places[piece_in_part];
    piece_origin.vx = place->x;
    piece_origin.vy = place->y;
    piece_origin.vz = place->z;
}

/*
 * @routine snobo 800A18C4 FollowSlopeTilt
 * WHAT IT DOES: Lets the rider's shown tilt follow the slope slowly.
 * HOW: Sideways it takes an eighth of what is missing, forwards a quarter, and at least 1.
 * Entry: nothing. Exit: the rider's tilt.
 */
void FollowSlopeTilt(void)
{
    s32 missing;
    s32 step;

    missing = story_rider.slope.vz - story_rider.tilt.vz;
    if (missing != 0) {
        step = (missing < 0 ? -missing : missing) >> 3;
        if (step == 0) {
            step = 1;
        }
        if (missing < 0) {
            step = -step;
        }
        story_rider.tilt.vz += step;
    }
    missing = story_rider.slope.vx - story_rider.tilt.vx;
    if (missing != 0) {
        step = (missing < 0 ? -missing : missing) >> 2;
        if (step == 0) {
            step = 1;
        }
        if (missing < 0) {
            step = -step;
        }
        story_rider.tilt.vx += step;
    }
}

/*
 * @routine snobo 800A1978 DrawRaceClock
 * WHAT IT DOES: Counts the race's time on and draws the clock and the speed.
 * HOW: The clock runs only in the race and not in the pause. The speed shown is renewed in every other frame. In the
 *      pause its own sign is drawn too.
 * Entry: nothing. Exit: race_time and shown_speed.
 */
void DrawRaceClock(void)
{
    if (is_race_moving != 0) {
        if (is_race_timed != 0) {
            race_time = AdvanceRaceTime(race_time);
        }
        if ((snowboard_frame & 1) != 0) {
            shown_speed = ConvertToDecimal(story_rider.speed * 150 / 2048);
        }
    }
    DrawClockFigures(race_time, -152, -96);
    DrawRaceSpeed(shown_speed, 92, -96);
    if (is_race_paused != 0) {
        DrawRacePause();
    }
}

/*
 * @routine snobo 800A1A68 MuffleSlopeMusic
 * WHAT IT DOES: Sends the sound driver command 193 when the rider comes to pieces of another kind, or leaves them.
 * HOW: Bit 4 of the piece's flags tells the kinds apart. The command's values are 30 and 1, or 8 and 127.
 * Entry: nothing. Exit: is_other_piece_sound holds the present state.
 */
void MuffleSlopeMusic(void)
{
    u8 isOther;

    isOther = course_part->pieceFlags[piece_in_part] & 4;
    if (isOther != is_other_piece_sound) {
        is_other_piece_sound = isOther;
        if (isOther != 0) {
            sound_command.values[0] = 30;
            sound_command.values[1] = 1;
        } else {
            sound_command.values[0] = 8;
            sound_command.values[1] = 127;
        }
        sound_command.command = 193;
        RunSoundCommand();
    }
}

/*
 * @routine snobo 800A1B08 FollowSlopePath
 * WHAT IT DOES: Works out the course's direction at the rider and sets the camera.
 * HOW: Makes the turns of the way and of the piece, then the camera's own height and angle, and then the view: from
 *      behind for mode 0, else one of the others.
 * Entry: the camera's mode. Exit: path_angle, piece_angle and their matrices, and the view.
 */
void FollowSlopePath(s32 mode)
{
    CoursePiece *piece;

    piece = &course_pieces[course_part->pieces[piece_in_part]];
    path_angle = GetPathAngle(&rider_in_piece, piece) & 0xFFF;
    SET_TURN(&path_matrix, path_angle);
    piece_angle = course_part->angles[piece_in_part];
    SET_TURN(&piece_matrix, piece_angle);
    FindCameraTarget(&rider_in_piece, piece, MATH_WORK);
    if (mode != 0) {
        MoveCameraFromPlace(MATH_WORK, mode);
    } else {
        MoveRaceCamera(MATH_WORK);
    }
}

/*
 * @routine snobo 800A1CC0 StartRace
 * WHAT IT DOES: Starts a race: clears its counters and puts the rider on a piece of the course.
 * HOW: He stands in the middle of the piece's first row, whose ends lie in the spare values of the corners, and looks
 *      along the piece. His face of the piece is looked up. Then the effects are set up and the music starts.
 * Entry: the part of the course, the piece in it, the rider's first step. Exit: all of the race's state.
 */
void StartRace(s32 part, s32 piece, s32 step)
{
    SVECTOR spot;
    MATRIX turn;
    CoursePiece *coursePiece;
    s32 angle;

    race_time.all = 0;
    is_race_timed = 0;
    shown_speed = 0;
    is_race_paused = 0;
    spray_wait = 0;
    mistake_count = 0;
    balloon_count = 0;
    are_points_counted = 0;
    are_points_counted_copy = 0;
    is_other_piece_sound = 0;
    is_past_course = 0;
    course_part_number = part;
    course_part = &course_parts[part];
    piece_in_part = piece;
    coursePiece = &course_pieces[course_part->pieces[piece]];
    camera_place = camera_start_place;
    rider_camera.angle.vx = 0;
    rider_camera.angle.vy = 0x800;
    rider_camera.angle.vz = 0;
    angle = course_part->angles[piece];
    SET_TURN(&turn, angle);
    spot.vx = coursePiece->corner[0].pad + coursePiece->corner[2].pad >> 1;
    spot.vy = coursePiece->corner[3].vy + coursePiece->corner[45].vy >> 1;
    spot.vz = coursePiece->corner[3].pad + coursePiece->corner[5].pad >> 1;
    ApplyMatrixSV(&turn, &spot, &spot);
    piece_origin.vx = course_part->places[piece].x;
    piece_origin.vy = course_part->places[piece].y;
    piece_origin.vz = course_part->places[piece].z;
    story_rider.place.vx = spot.vx + piece_origin.vx << 12;
    story_rider.place.vy = spot.vy + piece_origin.vy << 12;
    story_rider.place.vz = spot.vz + piece_origin.vz << 12;
    story_rider.velocity.x = 0;
    story_rider.velocity.y = 0;
    story_rider.velocity.z = 0;
    story_rider.angle.vx = 0;
    story_rider.angle.vy = course_part->angles[piece];
    story_rider.angle.vz = 0;
    story_rider.slope.vx = story_rider.tilt.vx = 0;
    story_rider.slope.vy = story_rider.tilt.vy = 0;
    story_rider.slope.vz = story_rider.tilt.vz = 0;
    story_rider.step = step;
    spot.vx = story_rider.place.vx >> 12;
    spot.vy = story_rider.place.vy >> 12;
    spot.vz = story_rider.place.vz >> 12;
    face_number = FindSlopeFace(&spot, coursePiece);
    ClearSnowPuffs();
    ClearStoryPieces();
    ClearStoryActors();
    sound_command.command = 16;
    sound_command.values[0] = first_sound_offset + SOUND_FILE;
    RunSoundCommand();
    sound_command.command = 192;
    sound_command.values[0] = 127;
    RunSoundCommand();
    sound_command.command = 216;
    sound_command.values[0] = 0;
    RunSoundCommand();
    sound_command.command = 35;
    sound_command.values[0] = 0x40;
    sound_command.values[1] = 0;
    sound_command.values[2] = 0;
    sound_command.values[3] = 0;
    sound_command.values[4] = 0;
    RunSoundCommand();
    sound_command.command = 184;
    sound_command.values[0] = 127;
    RunSoundCommand();
    sound_command.command = 188;
    sound_command.values[0] = 0;
    RunSoundCommand();
    sound_command.command = 16;
    sound_command.values[0] = second_sound_offset + SOUND_FILE;
    RunSoundCommand();
    sound_command.command = 194;
    sound_command.values[0] = 300;
    sound_command.values[1] = 0;
    sound_command.values[2] = 127;
    RunSoundCommand();
}
