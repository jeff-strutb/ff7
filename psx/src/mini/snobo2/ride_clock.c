/* The race's clock in the snowboard game of the Gold Saucer. */
#include "ff7.h"
#include "saucer_board.h"

#define TEXT_COLOUR 0x808080

extern u8 saucer_race_time_text[];                 /* the race's time as a text, */
extern u8 saucer_empty_race_time_text[];                 /* and what stands there before the course is known */
extern u8 saucer_best_time_text[];                 /* the same for the best time */
extern u8 saucer_empty_best_time_text[];

/*
 * @routine snobo2 800AB4DC AdvanceSaucerClock
 * WHAT IT DOES: Lets the race's clock run on.
 * HOW: Time and step have a digit in four bits, and the step has no more than three. They are added digit by digit. The
 *      tens of the seconds go to 5. Behind the last time that can be shown the clock stands at nines.
 * Entry: the time, the step. Exit: the new time.
 */
RaceTime AdvanceSaucerClock(RaceTime time, u16 step)
{
    ClockDigits clock;
    u16 value;

    clock.time = time;
    value = clock.digit.tenThousandths + (step & 15);
    step >>= 4;
    if (value >= 10) {
        value -= 10;
        step++;
    }
    clock.digit.tenThousandths = value;
    value = clock.digit.thousandths + (step & 15);
    step >>= 4;
    if (value >= 10) {
        value -= 10;
        step++;
    }
    clock.digit.thousandths = value;
    clock.digit.hundredths += step;
    if (clock.digit.hundredths >= 10) {
        clock.digit.hundredths -= 10;
        clock.digit.tenths++;
        if (clock.digit.tenths >= 10) {
            clock.digit.tenths -= 10;
            clock.digit.seconds++;
            if (clock.digit.seconds >= 10) {
                clock.digit.seconds -= 10;
                clock.digit.tensOfSeconds++;
                if (clock.digit.tensOfSeconds >= 6) {
                    clock.digit.tensOfSeconds -= 6;
                    clock.digit.minutes++;
                    if (clock.digit.minutes >= 10) {
                        clock.digit.minutes -= 10;
                        clock.digit.tensOfMinutes++;
                        if (clock.digit.tensOfMinutes >= 10) {
                            clock.time.all = 0x99999999;
                        }
                    }
                }
            }
        }
    }
    return clock.time;
}

/*
 * @routine snobo2 800AB700 DrawSaucerRaceClock
 * WHAT IT DOES: Draws the race's clock, and under it the best time of the course.
 * HOW: A mark stands before each of the two. As long as the course is not known, or has no best time, a text without
 *      digits is shown.
 * Entry: the time, the place on the screen. Exit: the packets are linked in.
 */
void DrawSaucerRaceClock(RaceTime time, s16 x, s16 y)
{
    DrawPanelText("\x1C", x, y, TEXT_COLOUR);
    DrawPanelText("\x1E", x, y + 14, TEXT_COLOUR);
    x += 36;
    if (saucer_course_number != 0) {
        WriteTimeDigits(saucer_race_time_text, time, 16);
        DrawPanelText(saucer_race_time_text, x, y, TEXT_COLOUR);
    } else {
        DrawPanelText(saucer_empty_race_time_text, x, y, TEXT_COLOUR);
    }
    time = saucer_best_times[saucer_course_number - 1];
    if (saucer_course_number != 0 && time.all != 0) {
        WriteTimeDigits(saucer_best_time_text, time, 48);
        DrawPanelText(saucer_best_time_text, x, y + 14, TEXT_COLOUR);
    } else {
        DrawPanelText(saucer_empty_best_time_text, x, y + 14, TEXT_COLOUR);
    }
}
