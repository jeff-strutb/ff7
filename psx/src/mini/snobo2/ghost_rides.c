/* The ghosts of the snowboard game of the Gold Saucer: the best ride of each course is written down and rides along. */
#include "ff7.h"
#include "saucer_board.h"

#define FRAME_BYTES 15
#define MOST_FRAMES 7088
#define RIDE_WORDS 0x6800

/* the value of a place that three bytes hold */
#define GET_PLACE(bytes) ((bytes)[0] << 24 | (bytes)[1] << 16 | (bytes)[2] << 8)

/*
 * @routine snobo2 800A294C KeepRideAsGhost
 * WHAT IT DOES: Keeps the present ride as the ghost of its course.
 * HOW: Copies all 0x6800 words of the present ride's frames, however long it was, with the number of frames and the
 *      time. The course's entry is marked as holding a ride.
 * Entry: the course in saucer_course_number. Exit: the course's entry of saucer_ghost_rides.
 */
void KeepRideAsGhost(void)
{
    GhostRide *ghost;
    s32 *to;
    s32 *from;
    s32 count;

    ghost = &saucer_ghost_rides[saucer_course_number];
    to = (s32 *)ghost->frames;
    ghost->isKept = 1;
    ghost->frameCount = saucer_ghost_rides[0].frame;
    ghost->time = saucer_race_time;
    from = (s32 *)saucer_ghost_rides[0].frames;
    count = RIDE_WORDS;
    while (--count != -1) {
        *to++ = *from++;
    }
}

/*
 * @routine snobo2 800A29BC RecordRide
 * WHAT IT DOES: Writes a frame of the present ride down.
 * HOW: 15 bytes a frame, up to 7088 frames: three values of the place without their last 8 bits, then the two tilts with
 *      the way he looks between them.
 * Entry: nothing. Exit: the first entry of saucer_ghost_rides has one more frame, once the rider is on one of the courses.
 */
void RecordRide(void)
{
    u8 *to;
    s32 value;

    if (saucer_course_number == 0 || saucer_is_race_moving == 0) {
        return;
    }
    value = saucer_ghost_rides[0].frame;
    if (value < MOST_FRAMES) {
        to = &saucer_ghost_rides[0].frames[value * FRAME_BYTES];
        saucer_ghost_rides[0].frame = value + 1;
        value = saucer_rider.place.vx;
        to[0] = value >> 24;
        to[1] = value >> 16;
        to[2] = value >> 8;
        value = saucer_rider.place.vy;
        to[3] = value >> 24;
        to[4] = value >> 16;
        to[5] = value >> 8;
        value = saucer_rider.place.vz;
        to[6] = value >> 24;
        to[7] = value >> 16;
        to[8] = value >> 8;
        value = saucer_rider.tilt.vx;
        to[9] = value >> 8;
        to[10] = value;
        value = saucer_rider.angle.vy;
        to[11] = value >> 8;
        to[12] = value;
        value = saucer_rider.tilt.vz;
        to[13] = value >> 8;
        to[14] = value;
    }
}

/*
 * @routine snobo2 800A2AE8 DrawGhost
 * WHAT IT DOES: Lets the ghost of the course ride along.
 * HOW: Takes the next of its frames, unless the race stands still or it has none left, and makes its matrix as for the
 *      rider. Two things are put on the slope, one on the other. With the third look the second of them changes from
 *      frame to frame.
 * Entry: the course in saucer_course_number, the look in saucer_ghost_look. Exit: saucer_slope_things has two more things.
 */
void DrawGhost(void)
{
    MathWork *work;
    GhostRide *ghost;
    u8 *from;
    s32 value;
    s16 look;
    SVECTOR unusedTurns;

    if (saucer_course_number == 0) {
        return;
    }
    ghost = &saucer_ghost_rides[saucer_course_number];
    if (ghost->isKept == 0) {
        return;
    }
    work = MATH_WORK;
    value = ghost->frame;
    if (saucer_is_race_moving != 0 && value + 1 < ghost->frameCount) {
        value++;
        ghost->frame = value;
    }
    if (value < 0) {
        return;
    }
    if (saucer_ghost_look == 0) {
        return;
    }
    from = &ghost->frames[value * FRAME_BYTES];
    work->corner[0].vx = from[9] << 8 | from[10];
    work->corner[0].vy = 0;
    work->corner[0].vz = from[14] | from[13] << 8;
    RotMatrixYXZ(&work->corner[0], &work->turn);
    SET_TURN(&work->other, from[11] << 8 | from[12]);
    MulMatrix0(&work->turn, &work->other, &work->turn);
    value = GET_PLACE(&from[0]);
    work->turn.t[0] = (value >> 12) - saucer_piece_origin.vx;
    value = GET_PLACE(&from[3]);
    work->turn.t[1] = (value >> 12) - saucer_piece_origin.vy;
    value = GET_PLACE(&from[6]);
    work->turn.t[2] = (value >> 12) - saucer_piece_origin.vz;
    CompMatrix(&saucer_view, &work->turn, &work->turn);
    look = saucer_ghost_look;
    if (look < 3) {
        SlopeThing *thing = &saucer_slope_things[saucer_slope_thing_count++];
        SlopeThing *second;

        thing->screen = work->turn;
        thing->kind = 0;
        thing->model = saucer_ghost_models[look - 1][0];
        thing->drawMode = 3;
        thing->drawValue = 0;
        second = &saucer_slope_things[saucer_slope_thing_count++];
        second->kind = 2;
        second->model = saucer_ghost_models[look - 1][1];
        second->drawMode = 3;
        second->drawValue = 0;
    } else {
        SlopeThing *thing = &saucer_slope_things[saucer_slope_thing_count++];
        SlopeThing *second;

        thing->screen = work->turn;
        thing->kind = 0;
        thing->model = 280;
        thing->drawMode = 3;
        thing->drawValue = 0;
        second = &saucer_slope_things[saucer_slope_thing_count++];
        second->kind = 2;
        second->model = saucer_third_ghost_models[saucer_frame >> 1 & 3];
        second->drawMode = 3;
        second->drawValue = 0;
    }
}
