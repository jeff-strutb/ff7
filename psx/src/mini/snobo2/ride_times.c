/* The best times and points of the snowboard game of the Gold Saucer, and the clock and speed while a race runs. */
#include "ff7.h"
#include "saucer_board.h"

/* the clock's step for a frame: 0.0167 seconds, in ten thousandths rounded up, with a digit in four bits */
#define FRAME_TIME 0x167

/*
 * @routine snobo2 800A20A0 ReadSnowboardTimes
 * WHAT IT DOES: Takes the best times and points of the three courses over from the saved game.
 * HOW: Each best time becomes the first of its course's five; the four others are empty.
 * Entry: saved_saucer_snowboard_scores. Exit: saucer_best_times, saucer_best_points and saucer_ranked_times.
 */
void ReadSnowboardTimes(void)
{
    SavedScores *saved;
    RaceTime time;
    s32 i;
    s32 rank;

    saved = &saved_saucer_snowboard_scores;
    for (i = 0; i < 3; i++) {
        time.digits[0] = saved->times[i][0];
        time.digits[1] = saved->times[i][1];
        time.digits[2] = saved->times[i][2];
        time.digits[3] = saved->times[i][3];
        saucer_best_times[i] = time;
        saucer_best_points[i] = *(saved->points + i);
    }
    for (i = 0; i < 3; i++) {
        saucer_ranked_times[i][0] = saucer_best_times[i];
        for (rank = 1; rank < 5; rank++) {
            saucer_ranked_times[i][rank].all = 0;
        }
    }
}

/*
 * @routine snobo2 800A2194 WriteSnowboardTimes
 * WHAT IT DOES: Writes the best times and points of the three courses into the saved game.
 * HOW: For each course the four bytes of the time, the lowest first, and one byte for the points.
 * Entry: saucer_best_times and saucer_best_points. Exit: saved_saucer_snowboard_scores.
 */
void WriteSnowboardTimes(void)
{
    SavedScores *saved;
    RaceTime time;
    s32 i;

    saved = &saved_saucer_snowboard_scores;
    for (i = 0; i < 3; i++) {
        time = saucer_best_times[i];
        saved->times[i][0] = time.all;
        saved->times[i][1] = time.all >> 8;
        saved->times[i][2] = time.all >> 16;
        saved->times[i][3] = time.all >> 24;
        *(saved->points + i) = saucer_best_points[i];
    }
}

/*
 * @routine snobo2 800A21FC KeepBestScore
 * WHAT IT DOES: Keeps the race's time and points if they are the best ones of the course.
 * HOW: The two are looked at one by one, so they may come from different rides. A time counts when it is shorter or
 *      when there was none yet, points when they are more.
 * Entry: the course in saucer_course_number. Exit: saucer_best_times and saucer_best_points.
 */
void KeepBestScore(void)
{
    s32 course;

    course = saucer_course_number - 1;
    if (saucer_best_times[course].all == 0 || saucer_race_time.all < saucer_best_times[course].all) {
        saucer_best_times[course] = saucer_race_time;
    }
    if (saucer_best_points[course] < saucer_points[POINTS_ALL]) {
        saucer_best_points[course] = saucer_points[POINTS_ALL];
    }
}

/*
 * @routine snobo2 800A2294 EnterRaceTime
 * WHAT IT DOES: Puts the race's time among the five best ones of the course.
 * HOW: Looks for the first one that is empty or worse, and moves it and those behind it down by one. A first place is
 *      also the course's best time.
 * Entry: the course in saucer_course_number. Exit: the place, 0 to 4, or 5 when the time is not among them.
 */
s32 EnterRaceTime(void)
{
    RaceTime *times;
    u32 time;
    s32 rank;
    s32 i;

    times = saucer_ranked_times[saucer_course_number - 1];
    time = saucer_race_time.all;
    for (rank = 0; rank < 5; rank++) {
        if (times[rank].all == 0 || time < times[rank].all) {
            break;
        }
    }
    if (rank < 5) {
        for (i = 3; i >= rank; i--) {
            times[i + 1].all = times[i].all;
        }
        times[rank].all = time;
        if (rank == 0) {
            saucer_best_times[saucer_course_number - 1].all = time;
        }
    }
    return rank;
}

/*
 * @routine snobo2 800A2664 GetRiderPlace
 * WHAT IT DOES: Counts the race's time on and draws the clock and the speed.
 * HOW: The clock runs only in the race and not in the pause; the time one frame ago is kept for the finish. The speed
 *      shown is renewed in every other frame.
 * Entry: nothing. Exit: saucer_race_time, saucer_race_time_before and saucer_shown_speed.
 */
void GetRiderPlace(void)
{
    if (saucer_is_race_moving != 0) {
        if (saucer_is_race_timed != 0) {
            saucer_race_time_before = saucer_race_time;
            saucer_race_time = AdvanceSaucerClock(saucer_race_time, FRAME_TIME);
        }
        if ((saucer_frame & 1) != 0) {
            saucer_shown_speed = ConvertToDecimal(saucer_rider.speed * 150 / 2048);
        }
    }
    DrawSaucerRaceClock(saucer_race_time, -152, -96);
    DrawRiderSpeed(saucer_shown_speed, 50, -96);
}

/*
 * @routine snobo2 800A2740 TellSaucerRideSpeed
 * WHAT IT DOES: Tells the sound driver the speed of the ride, with command 208, in every 16th frame.
 * HOW: The frame counter tells which frame it is. The value given is the speed divided by 32.
 * Entry: nothing. Exit: nothing.
 */
void TellSaucerRideSpeed(void)
{
    if ((saucer_frame & 0xF) == 0) {
        sound_command.command = 208;
        sound_command.values[0] = saucer_rider.speed >> 5;
        RunSoundCommand();
    }
}
