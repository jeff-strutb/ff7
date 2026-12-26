/* What the rider of the Gold Saucer's snowboard game does when he spins after too sharp a turn. The two steps are in
 * the table saucer_rider_step_functions and are called with the rider, whether the step is new, and the fast RAM. */
#include "ff7.h"
#include "saucer_board.h"

/*
 * @routine snobo2 800A8E7C TurnRiderCourse
 * WHAT IT DOES: Turns the rider's movement by his lean and slows him down for it.
 * HOW: The faster he is, the less he turns. In the air the turn gets weaker from the ninth frame on and ends with the
 *      24th.
 * Entry: the rider, the lean, the fast RAM. Exit: his movement is changed.
 */
inline void TurnRiderCourse(Rider *rider, s32 turn, MathWork *work)
{
    s32 drag;

    if (rider->airFrames > 24) {
        return;
    }
    drag = rider->speed * rider->speed >> 15;
    turn = turn * (0x180 - drag) / 0x180;
    if (rider->airFrames > 8) {
        turn = turn * (24 - rider->airFrames) >> 4;
    }
    SET_TURN(&work->turn, turn >> 2);
    ApplyMatrixLV(&work->turn, (VECTOR *)&rider->velocity, &work->vector[0]);
    drag = 0x4000 - (drag * abs(turn) >> 4) >> 2;
    rider->velocity.x = drag * work->vector[0].vx >> 12;
    rider->velocity.z = drag * work->vector[0].vz >> 12;
}

/*
 * @routine snobo2 800A95D0 SaucerRiderSpinLeft
 * WHAT IT DOES: The step of spinning to the left, after too sharp a turn.
 * HOW: In its first frame it sets a spin of -128 a frame for 64 frames, sets his lean straight and lets the slope
 *      drive him in full. In each frame his way is bent by his lean, the other way round, and he is spun on.
 * Entry: see above. Exit: one more mistake is counted.
 */
void SaucerRiderSpinLeft(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        rider->spin = -128;
        rider->spinNow = 0;
        rider->spinTime = 64;
        rider->tilt.vy = 0;
        rider->push.pad = 0;
        saucer_mistake_count++;
    }
    TurnRiderCourse(rider, -rider->turn, work);
    TurnSpinningRider(rider, work);
}

/*
 * @routine snobo2 800A9768 SaucerRiderSpinRight
 * WHAT IT DOES: The step of spinning to the right, after too sharp a turn.
 * HOW: His way bends to the left here too: the original has the same sign in both steps.
 * Entry: see above. Exit: one more mistake is counted.
 */
void SaucerRiderSpinRight(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        rider->spin = 128;
        rider->spinNow = 0;
        rider->spinTime = 64;
        rider->tilt.vy = 0;
        rider->push.pad = 0;
        saucer_mistake_count++;
    }
    TurnRiderCourse(rider, -rider->turn, work);
    TurnSpinningRider(rider, work);
}
