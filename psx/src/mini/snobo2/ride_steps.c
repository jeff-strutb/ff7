/* The snowboard game of the Gold Saucer from frame to frame: its main loop, its steps from the first white screen to the
 * menu at the end, and the pause. */
#include "ff7.h"
#include "saucer_board.h"

#define EFFECT_FILE 0x80178000
#define SOUND_FILE 0x801F8000

/* the buttons, as saucer_buttons_pressed holds them */
#define BUTTON_START 0x800
#define BUTTON_UP 0x1000
#define BUTTON_DOWN 0x4000
#define BUTTONS_CHOOSE 0x820
#define BUTTONS_CHOOSE_AT_END 0x860

/* the best time on the first course that opens all looks of the ghost */
#ifdef JAPAN
#define GHOST_LOOKS_TIME 0x530000
#else
#define GHOST_LOOKS_TIME 0x540000
#endif

/* the menus of the pause, as saucer_pause_menu holds them */
enum { PAUSE_IN_RACE, PAUSE_WITH_CLOCK, PAUSE_GHOST, PAUSE_SLOPE, PAUSE_SETTINGS };

/* Draws the five best times of the course with the place of the new one. */
extern __inline__ void DrawBestTimes(void)
{
    DrawRecordPanel(saucer_course_number - 1, saucer_time_rank, saucer_step_state.time);
}

/*
 * @routine snobo2 800A0448 RunSaucerSnowboard
 * WHAT IT DOES: The snowboard game: sets it up, runs it to its end and stops it again.
 * HOW: Loads the files and the best times, chooses the rider by the character, and then runs one frame after another:
 *      buttons, a new frame, the present step, the effects, the drawing. The effects are drawn with the stack in the
 *      fast RAM. A step ends the loop by clearing saucer_is_game_running.
 * Entry: nothing. Exit: the best times and points are back in the saved game.
 */
void RunSaucerSnowboard(void)
{
    LoadSaucerSounds();
    LoadSaucerPictures();
    LoadSaucerEffects();
    ReadSnowboardTimes();
    saucer_buffer = 0;
    SetGeomOffset(0, 0);
    SetGeomScreen(0xA0);
    ClearImage(&saucer_screen_rect, 0, 0, 0);
    DrawSync(0);
    SetDispMask(1);
    saucer_is_slope_flat = (saucer_is_game_running = 1);
    saucer_step = BeginSnowboardStep;
    switch (saved_saucer_rider) {
    case 2:
        saucer_rider_number = 1;
        break;
    case 8:
        saucer_rider_number = 2;
        break;
    default:
        saucer_rider_number = 0;
        break;
    }
    while (saucer_is_game_running != 0) {
        ReadSnowboardButtons();
        OpenSnowboardFrame();
        saucer_step();
        saucer_kept_stack = SetSp(FAST_RAM_END);
        saucer_packet = DrawSlopeThings(EFFECT_FILE, saucer_order_table, saucer_packet);
        SetSp(saucer_kept_stack);
        CloseSnowboardFrame();
        DiscStep();
        saucer_frame++;
    }
    WriteSnowboardTimes();
    ResetSnowboardSound();
}

/*
 * @routine snobo2 800A05FC BeginSnowboardStep
 * WHAT IT DOES: The first step: starts the music and puts the rider at the start, on a black screen.
 * HOW: Sets the sound back and starts the music, puts the rider on the first piece of the first part in his step 16,
 *      and fills the picture with black.
 * Entry: nothing. Exit: saucer_step is FadeInSnowboardStep.
 */
void BeginSnowboardStep(void)
{
    ResetSnowboardSound();
    PlaySnowboardSong();
    ResetRide(0, 0, 16);
    FillSnowboardScreen(0, saucer_order_table);
    saucer_step = FadeInSnowboardStep;
}

/*
 * @routine snobo2 800A0654 FadeInSnowboardStep
 * WHAT IT DOES: The second step: the black screen gets white.
 * HOW: The time goes up by 4 a frame and is all three parts of the colour.
 * Entry: nothing. Exit: saucer_step is ShowStartStep at the end.
 */
void FadeInSnowboardStep(void)
{
    s32 grey;

    grey = (u8)saucer_step_state.time;
    FillSnowboardScreen(grey << 16 | grey << 8 | grey, saucer_order_table);
    saucer_step_state.time += 4;
    if (saucer_step_state.time >= 256) {
        saucer_step_state.time = 0;
        saucer_step = ShowStartStep;
    }
}

/*
 * @routine snobo2 800A06CC ShowStartStep
 * WHAT IT DOES: The third step: the camera flies to its place behind the rider, who waits at the start.
 * HOW: The white fades away in the first 128 frames. For 256 frames the camera's place is worked out from the time,
 *      then it is the fixed one. Start ends the flight at once. The race begins after it, once the rider's own step is
 *      no longer 16.
 * Entry: nothing. Exit: saucer_step is RaceStep at the end.
 */
void ShowStartStep(void)
{
    s32 time;

    if (saucer_buttons_pressed & BUTTON_START) {
        ReportRiderEvent(0);
        saucer_step_state.time = 255;
    }
    time = ++saucer_step_state.time;
    if (time < 128) {
        ShadeSnowboardScreen(256 - time * 2, saucer_order_table);
    }
    if (time < 256) {
        saucer_camera_place.angle.vx = (time * 96 >> 8) - 32;
        saucer_camera_place.angle.vy = 0x1000 - (time * 0x800 >> 8);
        saucer_camera_place.angle.vz = 0;
        saucer_camera_place.place.vx = 0;
        saucer_camera_place.place.vy = (time * 64 >> 8) + 64;
        saucer_camera_place.place.vz = (time * 224 >> 8) + 96;
    } else {
        saucer_camera_place = saucer_camera_start_place;
    }
    FollowRiderPlace(&saucer_rider.place, &saucer_rider.place);
    TakePiecePlace();
    AimSlopeCamera(MATH_WORK);
    DrawSlope(1, 2);
    SET_RIDER_SPOT(&saucer_intro_rider_spot);
    UpdateRider(&saucer_intro_rider_spot, MATH_WORK, 1, 1);
    DrawSaucerSky();
    GetRiderPlace();
    if ((u8)saucer_rider.step != 16 && saucer_step_state.time > 256) {
        saucer_step = RaceStep;
        saucer_step_state.time = 0;
    }
}

/*
 * @routine snobo2 800A0910 RaceStep
 * WHAT IT DOES: The step of the race itself.
 * HOW: While there is no pause the rider is moved. Then slope, rider, spray, ghost, sky, clock and speed are drawn. In
 *      the race against the clock there is no spray over a slope of flat triangles. A piece with flag 0x80 ends the
 *      race: the clock stops, a new best time is noted, and the finish has its own music.
 * Entry: nothing. Exit: saucer_step is StopRiderStep at the end of the race.
 */
void RaceStep(void)
{
    KeepRiderPlace();
    RunSnowboardPause();
    saucer_is_race_moving = saucer_is_race_paused == 0;
    if (saucer_is_race_moving != 0) {
        MoveRiderOnSlope();
    }
    SET_RIDER_SPOT(&saucer_race_rider_spot);
    DrawSlope(1, saucer_course_part->piecesAhead[saucer_piece_in_part] + 1);
    if (saucer_is_race_moving != 0) {
        EaseRiderTilt();
    }
    saucer_kept_stack = SetSp(FAST_RAM_END);
    UpdateRider(&saucer_race_rider_spot, MATH_WORK, saucer_is_race_moving, 1);
    SetSp(saucer_kept_stack);
    if (saucer_is_race_moving != 0) {
        if (saucer_spray_wait-- < 0 && saucer_rider.airFrames < 4) {
            AddSnowPuff(&saucer_rider);
            saucer_spray_wait = 8;
        }
        if ((saucer_is_race_against_clock & saucer_is_slope_flat) == 0) {
            DrawSaucerSnowSpray(&saucer_rider, &saucer_view, MATH_WORK, saucer_is_race_moving);
        }
    }
    if (saucer_is_race_against_clock != 0) {
        TellSaucerRideSpeed();
        RecordRide();
        DrawGhost();
    }
    if (saucer_course_part->pieceFlags[saucer_piece_in_part] & 0x80) {
        saucer_is_race_timed = 0;
        saucer_step_state.time = 0;
        saucer_step_state.isRecord = saucer_is_race_against_clock != 0 && saucer_best_times[saucer_course_number - 1].all != 0 && saucer_best_times[saucer_course_number - 1].all > saucer_race_time.all;
        MeasureFinishStride();
        saucer_record_sign_time = 16;
        saucer_was_race_finished = 1;
        saucer_step = StopRiderStep;
        sound_command.command = 216;
        sound_command.values[0] = 0;
        RunSoundCommand();
        sound_command.command = 16;
        sound_command.values[0] = saucer_finish_music_offset + SOUND_FILE;
        RunSoundCommand();
    }
    DrawSaucerSky();
    GetRiderPlace();
}

/*
 * @routine snobo2 800A0C44 RunSnowboardPause
 * WHAT IT DOES: Begins the pause, runs its menus and ends it.
 * HOW: Start begins it. The first menu has the lines to go on, begin again and leave; against the clock it has one
 *      line more before them, which leads to the settings: the ghost's look and the way the slope is drawn. Some looks
 *      of the ghost can only be chosen once the best time of the first course is good enough. Sound commands 153 and
 *      152 hold the music and let it go on.
 * Entry: nothing. Exit: saucer_is_race_paused tells whether there is a pause; saucer_step may be another step.
 */
void RunSnowboardPause(void)
{
    s16 title;
    s16 last;

    if (saucer_is_race_paused == 0) {
        if (!(saucer_buttons_pressed & BUTTON_START)) {
            return;
        }
        saucer_is_race_paused = 1;
        if (saucer_is_race_against_clock != 0) {
            saucer_pause_menu = PAUSE_WITH_CLOCK;
            saucer_pause_choice = 1;
        } else {
            saucer_pause_menu = PAUSE_IN_RACE;
            saucer_pause_choice = 0;
        }
        sound_command.command = 153;
        RunSoundCommand();
        return;
    }
    if (saucer_buttons_pressed & BUTTON_UP) {
        saucer_pause_choice--;
    }
    if (saucer_buttons_pressed & BUTTON_DOWN) {
        saucer_pause_choice++;
    }
    switch (saucer_pause_menu) {
    case PAUSE_IN_RACE:
        title = 1;
        last = 2;
        break;
    case PAUSE_WITH_CLOCK:
        title = 2;
        last = 3;
        break;
    case PAUSE_GHOST:
        if (saucer_best_times[0].all >= GHOST_LOOKS_TIME) {
            title = 3;
            last = 2;
        } else {
            title = 4;
            last = 3;
        }
        break;
    case PAUSE_SLOPE:
        title = 5;
        last = 1;
        break;
    case PAUSE_SETTINGS:
        title = 6;
        last = 1;
        break;
    }
    if (saucer_pause_choice < 0) {
        saucer_pause_choice = 0;
    }
    if (saucer_pause_choice > last) {
        saucer_pause_choice = last;
    }
    DrawPanelMenu(title, saucer_pause_choice);
    switch (saucer_pause_menu) {
    case PAUSE_IN_RACE:
    case PAUSE_WITH_CLOCK:
        if (saucer_buttons_pressed & BUTTONS_CHOOSE) {
            if (saucer_pause_menu != PAUSE_IN_RACE) {
                saucer_pause_choice--;
            }
            switch (saucer_pause_choice) {
            case -1:
                saucer_pause_menu = PAUSE_SETTINGS;
                saucer_pause_choice = 0;
                break;
            case 1:
                saucer_step = RetryFadeStep;
                saucer_is_race_paused = 0;
                break;
            case 2:
                saucer_step = LeaveFadeStep;
                saucer_is_race_paused = 0;
                break;
            case 0:
                saucer_is_race_paused = 0;
                break;
            }
        }
        break;
    case PAUSE_GHOST:
        saucer_ghost_look = saucer_pause_choice;
        if (saucer_buttons_pressed & BUTTONS_CHOOSE) {
            saucer_is_race_paused = 0;
        }
        break;
    case PAUSE_SLOPE:
        saucer_is_slope_flat = saucer_pause_choice;
        if (saucer_buttons_pressed & BUTTONS_CHOOSE) {
            saucer_is_race_paused = 0;
        }
        break;
    case PAUSE_SETTINGS:
        if (saucer_buttons_pressed & BUTTONS_CHOOSE) {
            if (saucer_pause_choice != 0) {
                saucer_pause_menu = PAUSE_SLOPE;
                saucer_pause_choice = saucer_is_slope_flat;
            } else {
                saucer_pause_menu = PAUSE_GHOST;
                saucer_pause_choice = saucer_ghost_look;
            }
        }
        break;
    }
    if (saucer_is_race_paused == 0) {
        sound_command.command = 152;
        RunSoundCommand();
    }
}

/*
 * @routine snobo2 800A0FC0 StopRiderStep
 * WHAT IT DOES: The step behind the finish: the rider comes to a stop by himself.
 * HOW: The buttons count for nothing. A rider who rides, turns or brakes gets step 28, in which he stops; one who
 *      stands or spins gets step 0. Once he is in step 0 the points are counted.
 * Entry: nothing. Exit: saucer_step is CircleRiderStep at the end.
 */
void StopRiderStep(void)
{
    switch ((u8)saucer_rider.step) {
    case 1:
    case 2:
    case 17:
    case 18:
    case 22:
        saucer_rider.step = 28;
        break;
    case 19:
    case 20:
    case 21:
    case 25:
        saucer_rider.step = 0;
        break;
    }
    if (saucer_step_state.isRecord != 0) {
        DrawNewRecordTitle(saucer_record_sign_time++);
    }
    saucer_buttons_pressed = 0;
    saucer_buttons_held = 0;
    RideOnStep();
    saucer_step_state.time++;
    if ((u8)saucer_rider.step == 0) {
        saucer_camera.angle.pad = 0;
        CountRidePoints();
        saucer_step = CircleRiderStep;
    }
}

/*
 * @routine snobo2 800A10B4 CircleRiderStep
 * WHAT IT DOES: The step in which the camera goes round the rider for 241 frames.
 * HOW: At its end the time is put among the five best ones, or, in a race for points, the best time and the best
 *      points of the course are kept.
 * Entry: nothing. Exit: saucer_step is ShowRecordStep against the clock, else ShowScoreStep.
 */
void CircleRiderStep(void)
{
    if (saucer_step_state.isRecord != 0) {
        DrawNewRecordTitle(saucer_record_sign_time++);
    }
    saucer_buttons_pressed = 0;
    saucer_buttons_held = 0;
    CircleOnStep();
    if (saucer_step_state.time++ > 240) {
        saucer_step_state.time = 0;
        if (saucer_is_race_against_clock != 0) {
            saucer_time_rank = EnterRaceTime();
        } else {
            KeepBestScore();
        }
        saucer_step = saucer_is_race_against_clock != 0 ? ShowRecordStep : ShowScoreStep;
    }
}

/*
 * @routine snobo2 800A1194 ShowScoreStep
 * WHAT IT DOES: The step that shows the points of a race.
 * HOW: After 81 frames the rider gets a step that goes with the points: joy, or none.
 * Entry: nothing. Exit: saucer_step is EndMenuStep at the end.
 */
void ShowScoreStep(void)
{
    s32 step;

    DrawScorePanel(MATH_WORK, saucer_step_state.time, saucer_order_table + 1);
    saucer_buttons_pressed = 0;
    saucer_buttons_held = 0;
    CircleOnStep();
    if (saucer_step_state.time++ > 79) {
        saucer_rider.step = (((&(((&saucer_points[0]) + 0))[0])[POINTS_ALL]) < 100 ? saucer_points[POINTS_ALL] < 70 ? saucer_points[POINTS_ALL] < 50 ?
        saucer_points[POINTS_ALL] >= 30 ? 29 : 31 : 0 : 30 : 27);
        saucer_end_menu.choice = 0;
        saucer_result_picture = ChooseResultPicture();
        saucer_step = EndMenuStep;
    }
}

/*
 * @routine snobo2 800A1280 ShowRecordStep
 * WHAT IT DOES: The step that shows the course's best times after a race against the clock.
 * HOW: A record has its own sound. After 36 frames the rider gets a step that goes with the time.
 * Entry: nothing. Exit: saucer_step is EndMenuStep at the end.
 */
void ShowRecordStep(void)
{
    s32 step;

    DrawBestTimes();
    if (saucer_step_state.isRecord != 0 && saucer_step_state.time == 0) {
        PlaySnowboardSound(4, 441, 127);
    }
    saucer_buttons_pressed = 0;
    saucer_buttons_held = 0;
    CircleOnStep();
    if (++saucer_step_state.time > 36) {
        step = saucer_step_state.isRecord == 0 ? saucer_points[POINTS_TIME] < 30 ? saucer_points[POINTS_TIME] >= 15 ? 29 : 31 : 0 : 30;
        saucer_rider.step = step;
        sound_command.command = 167;
        sound_command.values[0] = 300;
        sound_command.values[1] = 0;
        RunSoundCommand();
        saucer_end_menu.choice = 0;
        saucer_result_picture = ChooseResultPicture();
        saucer_step = EndMenuStep;
    }
}

/*
 * @routine snobo2 800A13C8 EndMenuStep
 * WHAT IT DOES: The step with the menu at the end: once more, or leave.
 * HOW: The picture for the result and the points or times stay on the screen. The buttons are put away while the rider
 *      is drawn, so that they do not reach him.
 * Entry: nothing. Exit: saucer_step is RetryFadeStep or LeaveFadeStep when a line was chosen.
 */
void EndMenuStep(void)
{
    if (saucer_end_menu.choice != 0) {
        if (saucer_buttons_pressed & BUTTON_UP) {
            saucer_end_menu.choice = 0;
        }
    } else if (saucer_buttons_pressed & BUTTON_DOWN) {
        saucer_end_menu.choice = 1;
    }
    DrawPanelMenu(0, saucer_end_menu.choice);
    DrawResultPicture(saucer_result_picture);
    if (saucer_is_race_against_clock != 0) {
        DrawBestTimes();
    } else {
        DrawScorePanel(MATH_WORK, saucer_step_state.time, saucer_order_table + 1);
    }
    saucer_kept_buttons.held = saucer_buttons_held;
    saucer_kept_buttons.pressed = saucer_buttons_pressed;
    saucer_buttons_pressed = 0;
    saucer_buttons_held = 0;
    CircleOnStep();
    saucer_buttons_pressed = saucer_kept_buttons.pressed;
    saucer_buttons_held = saucer_kept_buttons.held;
    if (saucer_buttons_pressed & BUTTONS_CHOOSE_AT_END) {
        saucer_step_state.time = 0;
        saucer_step = saucer_end_menu.choice != 0 ? LeaveFadeStep : RetryFadeStep;
    }
}

/*
 * @routine snobo2 800A1544 RetryFadeStep
 * WHAT IT DOES: The step that fades to white to begin the race again.
 * HOW: The shade grows by 8 a frame, and the sounds fade with it. At the end a ride against the clock that is better
 *      than the kept one is kept as the course's ghost, if it was not too long to be written down.
 * Entry: nothing. Exit: saucer_step is RestartRideStep at the end.
 */
void RetryFadeStep(void)
{
    s32 shade;

    if (saucer_step_state.time == 0) {
        FadeSnowboardSounds();
    }
    shade = saucer_step_state.time += 8;
    if (shade < 256) {
        ShadeSnowboardScreen(shade, saucer_order_table);
        saucer_buttons_pressed = 0;
        saucer_buttons_held = 0;
        saucer_is_race_moving = 0;
        RideOnStep();
    } else {
        if (saucer_was_race_finished != 0 && saucer_is_race_against_clock != 0 && saucer_ghost_rides[0].frame < 7088 && saucer_race_time.all < saucer_ghost_rides[saucer_course_number].time.all) {
            KeepRideAsGhost();
        }
        FillSnowboardScreen(0xFFFFFF, saucer_order_table);
        saucer_step = RestartRideStep;
    }
}

/*
 * @routine snobo2 800A1670 LeaveFadeStep
 * WHAT IT DOES: The step that fades to black to leave the game.
 * HOW: The shade grows by 8 a frame, and the sounds fade with it.
 * Entry: nothing. Exit: saucer_is_game_running is 0 at the end.
 */
void LeaveFadeStep(void)
{
    s32 shade;

    if (saucer_step_state.time == 0) {
        FadeSnowboardSounds();
    }
    shade = saucer_step_state.time += 8;
    if (shade < 256) {
        DarkenSaucerScreen(shade, saucer_order_table);
        saucer_buttons_pressed = 0;
        saucer_buttons_held = 0;
        saucer_is_race_moving = 0;
        RideOnStep();
    } else {
        FillSnowboardScreen(0, saucer_order_table);
        saucer_is_game_running = 0;
    }
}

/*
 * @routine snobo2 800A1718 RideOnStep
 * WHAT IT DOES: One frame of the steps behind the finish and of the fades: the ride goes on without pause and spray.
 * HOW: Keeps the rider's place, moves him if he moves, and draws the slope from one piece behind him to as far ahead
 *      as his piece says. Then come his tilt, the rider himself, with the stack in the fast RAM, the sky and the
 *      clock. Against the clock the ride is written down and the ghost drawn too.
 * Entry: whether the rider moves in saucer_is_race_moving. Exit: nothing.
 */
void RideOnStep(void)
{
    KeepRiderPlace();
    if (saucer_is_race_moving != 0) {
        MoveRiderOnSlope();
    }
    SET_RIDER_SPOT(&saucer_finish_rider_spot);
    DrawSlope(1, saucer_course_part->piecesAhead[saucer_piece_in_part] + 1);
    if (saucer_is_race_moving != 0) {
        EaseRiderTilt();
    }
    saucer_kept_stack = SetSp(FAST_RAM_END);
    UpdateRider(&saucer_finish_rider_spot, MATH_WORK, saucer_is_race_moving, 1);
    SetSp(saucer_kept_stack);
    DrawSaucerSky();
    GetRiderPlace();
    if (saucer_is_race_against_clock != 0) {
        RecordRide();
        DrawGhost();
    }
}

/*
 * @routine snobo2 800A1874 CircleOnStep
 * WHAT IT DOES: One frame of the steps in which the camera goes round the rider.
 * HOW: As the frame of the other steps behind the finish, with three differences: the camera is moved on its round
 *      before the slope is drawn, the place is not kept for a hit, and the ride is not written down. Against the
 *      clock the ghost is drawn.
 * Entry: whether the rider moves in saucer_is_race_moving. Exit: nothing.
 */
void CircleOnStep(void)
{
    if (saucer_is_race_moving != 0) {
        MoveRiderOnSlope();
    }
    SET_RIDER_SPOT(&saucer_circle_rider_spot);
    CircleSlopeCamera(MATH_WORK);
    DrawSlope(1, saucer_course_part->piecesAhead[saucer_piece_in_part] + 1);
    if (saucer_is_race_moving != 0) {
        EaseRiderTilt();
    }
    saucer_kept_stack = SetSp(FAST_RAM_END);
    UpdateRider(&saucer_circle_rider_spot, MATH_WORK, saucer_is_race_moving, 1);
    SetSp(saucer_kept_stack);
    DrawSaucerSky();
    GetRiderPlace();
    if (saucer_is_race_against_clock != 0) {
        DrawGhost();
    }
}

/*
 * @routine snobo2 800A19C4 MoveRiderOnSlope
 * WHAT IT DOES: Moves the rider by a frame and puts him on the slope.
 * HOW: He is moved and his triangle is looked up; the ground's height under him is worked out from its three corners.
 *      Corners in a piece's first row take their height from the last row of the piece before. In the air for more
 *      than 8 frames he is laid straight.
 * Entry: nothing. Exit: the rider's place, his piece and triangle, the camera.
 */
void MoveRiderOnSlope(void)
{
    CoursePiece *piece;
    s32 number;
    s32 i;

    GetFaceUpright(saucer_piece_in_part, saucer_face_number, &saucer_rider.push, MATH_WORK);
    AccelerateRider(&saucer_rider, MATH_WORK);
    FollowRiderPlace(&saucer_rider.place, &saucer_kept_rider_place.place);
    saucer_piece_in_course = saucer_piece_in_part + saucer_part_first_pieces[saucer_course_part_number];
    piece = &saucer_course_pieces[saucer_course_part->pieces[saucer_piece_in_part]];
    TakePiecePlace();
    FollowSlopePath(0);
    saucer_first_row_corners = saucer_piece_in_part > 0 ? &saucer_course_pieces[saucer_course_part->pieces[saucer_piece_in_part - 1]].corner[42] : piece->corner;
    for (i = 0; i < 3; i++) {
        number = piece->face[saucer_face_number][i];
        saucer_rider_corners[i] = piece->corner[number];
        if (number < 7) {
            saucer_rider_corners[i].vy = saucer_first_row_corners[number].vy - saucer_first_row_corners->vy;
        }
    }
    saucer_rider.groundHeight = HeightOnFace(&saucer_rider_in_piece, &saucer_rider_corners[0], &saucer_rider_corners[1], &saucer_rider_corners[2]) + saucer_course_part->places[saucer_piece_in_part].y << 12;
    LandRider(&saucer_rider);
    if (saucer_rider.airFrames > 8) {
        saucer_rider.slope.vx = saucer_rider.slope.vz = 0;
    } else {
        GetSlopeAngles(&saucer_rider.push, &saucer_rider.slope);
    }
}
