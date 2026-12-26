/* What a ride of the Gold Saucer's snowboard game was worth: the points, the exact time at the finish, the picture for
 * the result; and the step that begins the next race. */
#include "ff7.h"
#include "saucer_board.h"
#include "place_in_piece.h"

/* The pictures for the points of a ride. */
#ifdef JAPAN
#define PICTURE_FEW_POINTS 8
#define PICTURE_100_POINTS 9
#define PICTURE_70_POINTS 10
#define PICTURE_30_POINTS 11
#define PICTURE_ALL_ON_LAST_COURSE 12
#else
#define PICTURE_100_POINTS 8
#define PICTURE_70_POINTS 9
#define PICTURE_30_POINTS 10
#define PICTURE_FEW_POINTS 11
#endif

/* What working out the finish keeps in the fast RAM. */
typedef struct {
    GroundWork ground;
    s32 before;                 /* how far it was to the finish before the last step, then its share of a frame */
    s32 after;                  /* and how far it is behind the step */
    s32 way;                    /* the length of the step */
} FinishWork;

/*
 * @routine snobo2 800A7258 CountRidePoints
 * WHAT IT DOES: Works out the points of a race.
 * HOW: 30 for a race without a mistake, one less for every three. 30 for a time as short as the course asks for, one
 *      less for every two seconds more. One for each point from the balloons, up to 40. The time holds a digit in every
 *      four bits; its ten minutes are counted as 3600 seconds each.
 * Entry: the race's counts. Exit: the four values of saucer_points.
 */
void CountRidePoints(void)
{
    ClockDigits clock;
    s32 points;
    s32 balloons;

    points = 30 - (s16)(saucer_mistake_count / 3);
    if (points < 0) {
        points = 0;
    }
    saucer_points[POINTS_MISTAKES] = points;
    clock.time = saucer_race_time;
    points = clock.digit.seconds + clock.digit.tensOfSeconds * 10 + clock.digit.minutes * 60 + clock.digit.tensOfMinutes * 3600
        - saucer_course_target_seconds[saucer_course_number - 1] >> 1;
    points = 30 - points;
    if (points > 30) {
        points = 30;
    } else if (points < 0) {
        points = 0;
    }
    saucer_points[POINTS_TIME] = points;
    balloons = saucer_balloon_points_taken;
    if (balloons > 40) {
        balloons = 40;
    }
    saucer_points[POINTS_BALLOONS] = balloons;
    saucer_points[POINTS_ALL] = saucer_points[POINTS_MISTAKES] + points + balloons;
}

/*
 * @routine snobo2 800A738C MeasureFinishStride
 * WHAT IT DOES: Works out the race's time to less than a frame.
 * HOW: The rider's place before his last step and the one behind it are both turned into the piece of the finish. How
 *      much of the step lay before the finish is the share of a frame that is added to the time one frame ago. The last
 *      digit is not exact and is set to 0.
 * Entry: the rider's two places, the time one frame ago in saucer_race_time_before. Exit: the time in saucer_race_time.
 */
void MeasureFinishStride(void)
{
    FinishWork *work;

    work = (FinishWork *)FAST_RAM;
    work->ground.part = saucer_course_part_number;
    work->ground.piece = saucer_piece_in_part;
    work->ground.coursePart = saucer_course_part;
    work->ground.from.vx = saucer_kept_rider_place.place.vx >> 12;
    work->ground.from.vz = saucer_kept_rider_place.place.vz >> 12;
    SetPlaceInPiece(&work->ground, work->ground.piece);
    work->before = work->ground.place.vz;
    work->ground.from.vx = saucer_rider.place.vx >> 12;
    work->ground.from.vz = saucer_rider.place.vz >> 12;
    SetPlaceInPiece(&work->ground, work->ground.piece);
    work->after = work->ground.place.vz;
    work->way = abs(work->before - work->after);
    if (work->way != 0) {
        work->before = ConvertToDecimal(work->before * 167 / work->way);
        saucer_race_time = AdvanceSaucerClock(saucer_race_time_before, work->before);
    }
    ((ClockDigits *)&saucer_race_time)->digit.tenThousandths = 0;
}

/*
 * @routine snobo2 800A7758 ChooseResultPicture
 * WHAT IT DOES: Chooses the picture that tells how good the ride was.
 * HOW: By the points: 100, 70 and 30 are the borders. Against the clock the course has a list of times instead. In the
 *      Japanese release 100 points on the third course have a picture of their own.
 * Entry: the points in saucer_points, or the time and the course. Exit: the picture's number, 8 to 11 with points (to 12
 *        in the Japanese release), or the place in the list of times.
 */
s32 ChooseResultPicture(void)
{
    u32 result;
    s32 rank;

    if (saucer_is_race_against_clock == 0) {
        result = saucer_points[POINTS_ALL];
        if (result >= 100) {
#ifdef JAPAN
            if (saucer_course_number == 3) {
                return PICTURE_ALL_ON_LAST_COURSE;
            }
#endif
            return PICTURE_100_POINTS;
        }
        if (result >= 70) {
            return PICTURE_70_POINTS;
        }
        if (result >= 30) {
            return PICTURE_30_POINTS;
        }
        return PICTURE_FEW_POINTS;
    }
    result = saucer_race_time.all;
    rank = 0;
    while (result >= saucer_time_rank_limits[saucer_course_number - 1][rank]) {
        rank++;
    }
    return rank;
}

/*
 * @routine snobo2 800A7804 RestartRideStep
 * WHAT IT DOES: The step that begins the race again, behind the white screen.
 * HOW: Sets the sound back and starts the music, puts the rider on the first piece of the first part in his step 16,
 *      and fills the picture with white. The next step is the one in which the white fades and the camera flies in.
 * Entry: nothing. Exit: saucer_step is ShowStartStep.
 */
void RestartRideStep(void)
{
    ResetSnowboardSound();
    PlaySnowboardSong();
    ResetRide(0, 0, 16);
    FillSnowboardScreen(0xFFFFFF, saucer_order_table);
    saucer_step = ShowStartStep;
}
