/* The snowboard race's main loop and its steps: fading in, the camera's first flight, the race, the way behind the
 * finish and the way out. */
#include "ff7.h"
#include "snobo.h"

/*
 * @routine snobo 800A0390 RunSnowboardGame
 * WHAT IT DOES: The snowboard game: sets it up, runs it to its end and stops it again.
 * HOW: Quiets the sound, loads the files, puts the rider on the first piece of the course and then runs one frame
 *      after another: buttons, a new frame, the present step, the effects, the drawing. The effects are drawn with
 *      the stack in the fast RAM. A step ends the loop by clearing is_game_running.
 * Entry: nothing. Exit: the course's end is left in saved_snowboard_course_end.
 */
void RunSnowboardGame(void)
{
    sound_command.command = 186;
    sound_command.values[0] = 0x40;
    RunSoundCommand();
    sound_command.command = 184;
    sound_command.values[0] = 127;
    RunSoundCommand();
    sound_command.command = 188;
    sound_command.values[0] = 0;
    RunSoundCommand();
    LoadSnowboardSounds();
    LoadSnowboardPictures();
    LoadSnowboardEffects();
    SetGeomOffset(0, 0);
    SetGeomScreen(0xA0);
    StartRace(0, 0, 0x10);
    ResetRiderEffects();
    InitFigurePage();
    snowboard_buffer = 0;
    is_game_running = 1;
    ClearImage(&snowboard_screen_rect, 0, 0, 0);
    DrawSync(0);
    SetDispMask(1);
    path_angle = 0;
    piece_angle = 0;
    step_timers.time = 0;
    snowboard_step = StepWhiteFadeIn;
    while (is_game_running != 0) {
        ReadSnowboardButtons();
        OpenSnowboardFrame();
        snowboard_step();
        kept_stack = SetSp(FAST_RAM_END);
        snowboard_packet = DrawSlopeThings(0x80180000, snowboard_order_table, snowboard_packet);
        SetSp(kept_stack);
        CloseSnowboardFrame();
        DiscStep();
        snowboard_frame++;
    }
    SetDispMask(1);
    ResetSnowboardSound();
    ReportCourseTaken();
}

/*
 * @routine snobo 800A057C StepWhiteFadeIn
 * WHAT IT DOES: The first step: the empty screen gets white.
 * HOW: The timer goes up by 4 a frame and is all three parts of the colour. At 252 the next step follows.
 * Entry: nothing. Exit: snowboard_step is StepRaceIntro at the end.
 */
void StepWhiteFadeIn(void)
{
    s32 grey;

    step_timers.time += 4;
    grey = (u8)step_timers.time;
    FillSnowboardScreen(grey << 16 | grey << 8 | grey, snowboard_order_table);
    if (step_timers.time >= 252) {
        step_timers.time = 0;
        snowboard_step = StepRaceIntro;
    }
}

/*
 * @routine snobo 800A05FC StepRaceIntro
 * WHAT IT DOES: The second step: the camera flies to its place behind the rider, who waits at the start.
 * HOW: The white fades away in the first 128 frames. For 256 frames the camera's place is worked out from the
 *      timer, then it is the fixed one. The race begins after that, once the rider's own step is no longer 16.
 * Entry: nothing. Exit: snowboard_step is StepRace and is_race_timed is set at the end.
 */
void StepRaceIntro(void)
{
    s32 time;

    time = ++step_timers.time;
    if (time < 128) {
        ShadeSnowboardScreen(256 - time * 2, snowboard_order_table);
    }
    if (time < 256) {
        camera_place.angle.vx = (time * 96 >> 8) - 32;
        camera_place.angle.vy = 0x1000 - (time * 0x800 >> 8);
        camera_place.angle.vz = 0;
        camera_place.place.vx = 0;
        camera_place.place.vy = (time * 64 >> 8) + 64;
        camera_place.place.vz = (time * 224 >> 8) + 96;
    } else {
        camera_place = camera_start_place;
    }
    FollowRiderPlace(&story_rider.place, &story_rider.place);
    SetPieceOrigin();
    SetCameraBehindRider(MATH_WORK);
    DrawSlope(0, 1, 2);
    SET_RIDER_SPOT(&intro_rider_spot);
    UpdateRider(&intro_rider_spot, MATH_WORK, 1, 1);
    DrawSnowboardSky();
    DrawRaceClock();
    if ((u8)story_rider.step != 16 && step_timers.time > 256) {
        is_race_timed = 1;
        snowboard_step = StepRace;
    }
}

/*
 * @routine snobo 800A0820 StepRace
 * WHAT IT DOES: The step of the race itself.
 * HOW: Start stops and starts the race again, with a sound command for each. While it runs, the rider is moved
 *      and his place on the slope is looked up; the ground's height under him is worked out from the three corners
 *      of his face. Corners in a piece's first row take their height from the row's own ends of the piece before.
 *      In the air for more than 8 frames he is laid straight. Then slope, rider, spray, sky, clock and speed are
 *      drawn. Behind the finish the camera stops and RunOffStep takes over.
 * Entry: nothing. Exit: snowboard_step is RunOffStep at the end of the race.
 */
void StepRace(void)
{
    SVECTOR corner[3];
    VECTOR spare;
    CoursePiece *piece;
    SVECTOR *edge;
    s32 number;
    s32 i;

    KeepRiderPlace();
    if ((snowboard_buttons_pressed & 0x800) != 0 && (snowboard_buttons_held & 4) == 0) {
        is_race_paused ^= 1;
        if (is_race_paused == 0) {
            sound_command.command = 152;
        } else {
            sound_command.command = 153;
        }
        RunSoundCommand();
    }
    is_race_moving = is_race_paused == 0;
    if (is_race_moving != 0) {
        GetFaceUpright(piece_in_part, face_number, &story_rider.push, MATH_WORK);
        AccelerateRider(&story_rider, MATH_WORK);
        FollowRiderPlace(&story_rider.place, &kept_rider_place.place);
        piece_in_course = piece_in_part + part_first_pieces[course_part_number];
        piece = &course_pieces[course_part->pieces[piece_in_part]];
        SetPieceOrigin();
        FollowSlopePath(camera_mode);
        edge = piece_in_part > 0 ? &course_pieces[course_part->pieces[piece_in_part - 1]].corner[42] : piece->corner;
        for (i = 0; i < 3; i++) {
            number = piece->face[face_number][i];
            corner[i] = piece->corner[number];
            if (number < 7) {
                corner[i].vy = edge[number].vy - edge->vy;
            }
        }
        story_rider.groundHeight = HeightOnFace(&rider_in_piece, &corner[0], &corner[1], &corner[2]) + course_part->places[piece_in_part].y << 12;
        LandRider(&story_rider);
        if (story_rider.airFrames > 8) {
            story_rider.slope.vx = story_rider.slope.vz = 0;
        } else {
            GetSlopeAngles(&story_rider.push, &story_rider.slope);
        }
    }
    SET_RIDER_SPOT(&race_rider_spot);
    DrawSlope(0, 1, course_part->piecesAhead[piece_in_part] + 1);
    if (is_race_moving != 0) {
        FollowSlopeTilt();
    }
    kept_stack = SetSp(FAST_RAM_END);
    UpdateRider(&race_rider_spot, MATH_WORK, is_race_moving, 1);
    SetSp(kept_stack);
    if (is_race_moving != 0) {
        if (spray_wait-- < 0 && story_rider.airFrames < 4) {
            AddSnowPuff(&story_rider);
            spray_wait = 8;
        }
        DrawSnowSpray(&story_rider, &snowboard_view, MATH_WORK, is_race_moving);
    }
    DrawSnowboardSky();
    DrawRaceClock();
    CheckRacePoints();
    MuffleSlopeMusic();
    if ((course_part->pieceFlags[piece_in_part] & 0x80) != 0) {
        SetLastPieceView(MATH_WORK);
        snowboard_step = RunOffStep;
    }
}

/*
 * @routine snobo 800A0CDC RunOffStep
 * WHAT IT DOES: The step behind the finish: the rider goes on by himself to the course's last piece.
 * HOW: The buttons count for nothing. From face 60 of the last piece on, a rider who stands upright or brakes
 *      (steps 1, 17 and 18) starts step 3. Once he is past the end the next step follows.
 * Entry: nothing. Exit: snowboard_step is LeapOffStep at the end.
 */
void RunOffStep(void)
{
    snowboard_buttons_pressed = 0;
    snowboard_buttons_held = 0;
    MoveOnLastSlope(1, 1);
    if (piece_in_course == part_last_pieces[course_part_number]) {
        if (face_number >= 60) {
            switch ((u8)story_rider.step) {
            case 1:
            case 17:
            case 18:
                story_rider.step = 3;
            }
        }
        if (is_past_course != 0) {
            step_timers.time = step_timers.shade = 0;
            snowboard_step = LeapOffStep;
        }
    }
}

/*
 * @routine snobo 800A0DC0 LeapOffStep
 * WHAT IT DOES: The step in which the rider flies away past the end of the course.
 * HOW: He is lifted each frame. In the steps 3 to 6, those of a jump, the jump's button counts as held. After 60
 *      frames the screen gets white, by 2 a frame.
 * Entry: nothing. Exit: snowboard_step is WhiteToBlackStep at the end.
 */
void LeapOffStep(void)
{
    story_rider.velocity.y -= 0xC00;
    if ((u8)story_rider.step >= 3 && (u8)story_rider.step <= 6) {
        snowboard_buttons_pressed = 0;
        snowboard_buttons_held |= 0x40;
    } else {
        snowboard_buttons_pressed = 0;
        snowboard_buttons_held = 0;
    }
    MoveOnLastSlope(1, 1);
    step_timers.time++;
    if (step_timers.time > 60) {
        step_timers.shade += 2;
        ShadeSnowboardScreen(step_timers.shade, snowboard_order_table);
        if (step_timers.shade >= 252) {
            snowboard_step = WhiteToBlackStep;
        }
    }
}

/*
 * @routine snobo 800A0EB0 WhiteToBlackStep
 * WHAT IT DOES: The last step: the white screen gets black.
 * HOW: The shade goes down by 4 a frame and is all three parts of the colour. At 0 the game's loop ends.
 * Entry: nothing. Exit: is_game_running is 0 at the end.
 */
void WhiteToBlackStep(void)
{
    s32 shade;
    s32 grey;

    shade = step_timers.shade - 4;
    step_timers.shade = shade;
    grey = (u8)shade;
    FillSnowboardScreen(grey << 16 | grey << 8 | grey, snowboard_order_table);
    if (step_timers.shade <= 0) {
        is_game_running = 0;
    }
}

/*
 * @routine snobo 800A0F1C MoveOnLastSlope
 * WHAT IT DOES: One frame of the steps behind the finish: the rider goes on while the camera stands still.
 * HOW: As in StepRace, without pause, spray, sky and points. Past the end of the course his place is no longer
 *      looked up and the ground lies as deep as can be.
 * Entry: whether he moves, whether the slope is drawn. Exit: nothing.
 */
void MoveOnLastSlope(s32 moves, s32 draws)
{
    SVECTOR corner[3];
    CoursePiece *piece;
    SVECTOR *edge;
    s32 number;
    s32 i;

    KeepRiderPlace();
    is_race_moving = 1;
    if (moves != 0) {
        GetFaceUpright(piece_in_part, face_number, &story_rider.push, MATH_WORK);
        AccelerateRider(&story_rider, MATH_WORK);
    }
    if (is_past_course == 0) {
        FollowRiderPlace(&story_rider.place, &kept_rider_place.place);
        piece_in_course = piece_in_part + part_first_pieces[course_part_number];
    }
    piece = &course_pieces[course_part->pieces[piece_in_part]];
    AimStillCamera(MATH_WORK);
    edge = piece_in_part > 0 ? &course_pieces[course_part->pieces[piece_in_part - 1]].corner[42] : piece->corner;
    for (i = 0; i < 3; i++) {
        number = piece->face[face_number][i];
        corner[i] = piece->corner[number];
        if (number < 7) {
            corner[i].vy = edge[number].vy - edge->vy;
        }
    }
    story_rider.groundHeight = is_past_course == 0 ? HeightOnFace(&rider_in_piece, &corner[0], &corner[1], &corner[2]) + course_part->places[piece_in_part].y << 12 : 0x7FFFFFFF;
    if (moves != 0) {
        LandRider(&story_rider);
    }
    if (story_rider.airFrames > 8) {
        story_rider.slope.vx = story_rider.slope.vz = 0;
    } else {
        GetSlopeAngles(&story_rider.push, &story_rider.slope);
    }
    SET_RIDER_SPOT(&finish_rider_spot);
    if (draws != 0) {
        DrawSlope(0, 7 - (part_last_pieces[course_part_number] - piece_in_course), 8);
    }
    FollowSlopeTilt();
    kept_stack = SetSp(FAST_RAM_END);
    UpdateRider(&finish_rider_spot, MATH_WORK, is_race_moving, 0);
    SetSp(kept_stack);
    DrawRaceClock();
    MuffleSlopeMusic();
}

/*
 * @routine snobo 800A12DC ReportCourseTaken
 * WHAT IT DOES: Tells the rest of the game which way the rider took down the mountain.
 * HOW: A table gives a number for each part of the course.
 * Entry: the part he is on in course_part_number. Exit: the number in saved_snowboard_course_end.
 */
void ReportCourseTaken(void)
{
    saved_snowboard_course_end = course_numbers[course_part_number];
}
