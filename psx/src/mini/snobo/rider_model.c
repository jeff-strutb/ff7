/* The snowboard rider in a frame: his step, his model's matrix and his shadow. */
#include "ff7.h"
#include "gte.h"
#include "snobo.h"
#include "snobo_gte_single.h"

/*
 * @routine snobo 800A6D04 ResetRiderEffects
 * WHAT IT DOES: Puts the rider's animation and two values that go with it to what they are at the start of a race.
 * HOW: No frame of a pose is left, so the first step's script runs at once. The two values are the sound the board
 *      makes, which is none, and its volume, which is 127.
 * Entry: nothing. Exit: nothing.
 */
void ResetRiderEffects(void)
{
    pose_frames_left = 0;
    board_sound = 0;
    board_sound_volume = 127;
}

/*
 * @routine snobo 800A6D28 UpdateRider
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

    if (moves != 0) {
        if (story_rider.step & 0x8000) {
            isNew = 0;
        } else {
            script_row = 0;
            script_loop_depth = 0;
            script_choice = 0;
            script_signal = 0;
            pose_frames_left = 0;
            story_rider.flags = 0;
            for (i = 0; i < 4; i++) {
                script_waits[i] = 0;
                script_events[i] = 0;
            }
            story_rider.step |= 0x8000;
            isNew = 1;
            story_rider.stepAge = 0;
        }
        rider_step_functions[(u8)story_rider.step](&story_rider, isNew, work);
        story_rider.stepAge++;
        UpdateBoardSound(&story_rider);
    }
    RotMatrixYXZ(&story_rider.tilt, &work->turn);
    SET_TURN(&work->other, story_rider.angle.vy);
    MulMatrix0(&work->turn, &work->other, &work->turn);
    MulMatrix0(&work->turn, (MATRIX *)rider_model_turn, &story_rider.screen);
    story_rider.screen.t[0] = spot->vx;
    story_rider.screen.t[1] = spot->vy;
    story_rider.screen.t[2] = spot->vz;
    AddRiderBody(&story_rider.screen, &snowboard_view);
    if (hasShadow != 0) {
        AddRiderShadow(work);
    }
}

/*
 * @routine snobo 800A6F2C AddRiderShadow
 * WHAT IT DOES: Puts the rider's shadow on the ground below him.
 * HOW: The shadow appears when he is higher above the ground than his step's height in shadow_heights, and goes when he
 *      is down again. It is one more thing on the slope, model 272. The turns of the slope are worked out and then
 *      written over by the turn about the upright axis.
 * Entry: the fast RAM. Exit: slope_things has one more thing.
 */
void AddRiderShadow(MathWork *work)
{
    SlopeThing *thing;
    s16 height;
    s16 limit;

    height = story_rider.groundHeight - story_rider.place.vy >> 12;
    if (is_shadow_shown != 0) {
        if (height <= 0) {
            is_shadow_shown = 0;
        }
    } else {
        limit = shadow_heights[(u8)story_rider.step];
        if (limit != 0 && limit < height) {
            is_shadow_shown = 1;
        }
    }
    if (is_shadow_shown != 0) {
        RotMatrixYXZ(&story_rider.slope, &work->turn);
        SET_TURN(&work->turn, story_rider.angle.vy);
        work->turn.t[0] = story_rider.screen.t[0];
        work->turn.t[1] = (story_rider.groundHeight >> 12) - piece_origin.vy;
        work->turn.t[2] = story_rider.screen.t[2];
        gte_SetRot(&snowboard_view);
        TURN_MATRIX(&work->turn, &work->turn);
        gte_SetTrans(&snowboard_view);
        gte_LoadLongV0(work->turn.t);
        gte_rt();
        gte_StoreLong(work->turn.t);
        thing = &slope_things[slope_thing_count++];
        thing->screen = work->turn;
        thing->kind = 0;
        thing->model = 272;
        thing->drawMode = 3;
        thing->drawValue = 2;
    }
}
