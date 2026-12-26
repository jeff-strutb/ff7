/* The rider of the Gold Saucer's snowboard game in a frame: his step, his model's matrix and his shadow. */
#include "ff7.h"
#include "gte.h"
#include "saucer_board.h"
#include "../snobo/snobo_gte.h"

/*
 * @routine snobo2 800A8100 UpdateRider
 * WHAT IT DOES: Runs the rider's present step and draws him.
 * HOW: Bit 0x8000 of the step is set after its first frame. While it is clear the animation's values are cleared
 *      and the step's routine is told that it is new. The model's matrix is the slope's tilt, then the way he looks,
 *      then the turn that all models of the game need.
 * Entry: his place within the piece, the fast RAM, whether he moves, whether he has a shadow. Exit: nothing.
 */
void UpdateRider(SVECTOR *spot, MathWork *work, s32 moves, s32 hasShadow)
{
    s32 isNew;
    s32 i;

    saucer_rider_model = &saucer_rider_models[saucer_rider_number];
    if (moves != 0) {
        if (saucer_rider.step & 0x8000) {
            isNew = 0;
        } else {
            saucer_script_row = 0;
            saucer_script_loop_depth = 0;
            saucer_script_choice = 0;
            saucer_script_signal = 0;
            saucer_pose_frames_left = 0;
            saucer_rider.flags = 0;
            for (i = 0; i < 4; i++) {
                saucer_script_waits[i] = 0;
                saucer_script_events[i] = 0;
            }
            saucer_rider.step |= 0x8000;
            isNew = 1;
            saucer_rider.stepAge = 0;
        }
        saucer_rider_step_functions[(u8)saucer_rider.step](&saucer_rider, isNew, work);
        saucer_rider.stepAge++;
        UpdateBoardSound(&saucer_rider);
    }
    RotMatrixYXZ(&saucer_rider.tilt, &work->turn);
    SET_TURN(&work->other, saucer_rider.angle.vy);
    MulMatrix0(&work->turn, &work->other, &work->turn);
    MulMatrix0(&work->turn, (MATRIX *)saucer_rider_model_turn, &saucer_rider.screen);
    saucer_rider.screen.t[0] = spot->vx;
    saucer_rider.screen.t[1] = spot->vy;
    saucer_rider.screen.t[2] = spot->vz;
    DrawSaucerRiderBody(&saucer_rider.screen, &saucer_view);
    if (hasShadow != 0) {
        AddRiderShadow(work);
    }
}

/*
 * @routine snobo2 800A832C AddRiderShadow
 * WHAT IT DOES: Puts the rider's shadow on the ground below him.
 * HOW: The shadow appears when he is higher above the ground than his step's height in saucer_shadow_heights, and goes when he
 *      is down again. It is one more thing on the slope, model 173. The turns of the slope are worked out and then
 *      written over by the turn about the upright axis.
 * Entry: the fast RAM. Exit: saucer_slope_things has one more thing.
 */
void AddRiderShadow(MathWork *work)
{
    SlopeThing *thing;
    s16 height;
    s16 limit;

    height = saucer_rider.groundHeight - saucer_rider.place.vy >> 12;
    if (saucer_is_shadow_shown != 0) {
        if (height <= 0) {
            saucer_is_shadow_shown = 0;
        }
    } else {
        limit = saucer_shadow_heights[(u8)saucer_rider.step];
        if (limit != 0 && limit < height) {
            saucer_is_shadow_shown = 1;
        }
    }
    if (saucer_is_shadow_shown != 0) {
        RotMatrixYXZ(&saucer_rider.slope, &work->turn);
        SET_TURN(&work->turn, saucer_rider.angle.vy);
        work->turn.t[0] = saucer_rider.screen.t[0];
        work->turn.t[1] = (saucer_rider.groundHeight >> 12) - saucer_piece_origin.vy;
        work->turn.t[2] = saucer_rider.screen.t[2];
        gte_SetRot(&saucer_view);
        TURN_MATRIX(&work->turn, &work->turn);
        gte_SetTrans(&saucer_view);
        gte_LoadLongV0(work->turn.t);
        gte_rt();
        gte_StoreLong(work->turn.t);
        thing = &saucer_slope_things[saucer_slope_thing_count++];
        thing->screen = work->turn;
        thing->kind = 0;
        thing->model = 173;
        thing->drawMode = 3;
        thing->drawValue = 2;
    }
}
