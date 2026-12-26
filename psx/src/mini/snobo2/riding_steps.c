/* What the rider of the Gold Saucer's snowboard game does in some of his steps: riding, turning, staggering, braking,
 * and stopping at the end. The routines are in the table saucer_rider_step_functions and are called with the rider, whether the step is
 * new, and the fast RAM. */
#include "ff7.h"
#include "saucer_board.h"

/* the buttons, as saucer_buttons_held holds them */
#define BUTTON_LEFT 0x8000
#define BUTTON_RIGHT 0x2000
#define BUTTON_UP 0x1000
#define BUTTONS_BRAKE 0x4080            /* down, or the button for it */
#define BUTTONS_SHARP 0xC               /* the two that make a turn sharper */
#define BUTTON_JUMP 0x40

/*
 * @routine snobo2 800A86C0 SaucerRiderRide
 * WHAT IT DOES: The step of riding straight on.
 * HOW: Looks at the buttons for the next step: a jump, a turn to a side, braking, pushing off. A slow rider does not
 *      turn, he only looks to the side.
 * Entry: see above. Exit: the rider's step may be another one.
 */
void SaucerRiderRide(Rider *rider, s32 isNew, MathWork *work)
{
    rider->tilt.vy = 0;
    rider->push.pad = 0;
    saucer_script_choice = rider->speed < 256;
    RunRiderScript();
    if (saucer_buttons_pressed & BUTTON_JUMP && rider->airFrames < 8) {
        rider->step = ChooseRiderJump(rider);
    } else if (saucer_buttons_held & BUTTON_LEFT) {
        if (rider->speed > 32) {
            rider->step = 17;
        } else {
            rider->angle.vy -= 32;
        }
    } else if (saucer_buttons_held & BUTTON_RIGHT) {
        if (rider->speed > 32) {
            rider->step = 18;
        } else {
            rider->angle.vy += 32;
        }
    } else if (saucer_buttons_held & BUTTONS_BRAKE && rider->speed > 256) {
        rider->step = 22;
    } else if (rider->speed < 256 && saucer_buttons_held & BUTTON_UP) {
        rider->step = 2;
    }
    TurnRiderToCourse(rider);
}

/*
 * @routine snobo2 800A8804 SaucerRiderTurnLeft
 * WHAT IT DOES: The step of turning to the left.
 * HOW: The lean grows by 1 or 2 a frame, up to 32, or to 128 for a sharp turn, and falls when the button is let go.
 *      The pose is mixed from two by the lean. Too much lean at a high speed lets him fall. When the lean is gone he
 *      rides straight on, or turns to the other side.
 * Entry: see above. Exit: the rider's step may be another one.
 */
void SaucerRiderTurnLeft(Rider *rider, s32 isNew, MathWork *work)
{
    s32 lean;
    s32 change;

    if (isNew != 0) {
        rider->turn = 0;
        rider->turnTime = 0;
        rider->push.pad = 0;
        COPY_POSE(saucer_pose_from, saucer_rider_model->ridePose);
        saucer_pose_offset_from = saucer_pose_offset;
    }
    lean = saucer_buttons_held & BUTTON_LEFT ? saucer_buttons_held & BUTTONS_SHARP ? 128 : 32 : 0;
    change = saucer_buttons_held & BUTTONS_SHARP ? 2 : 1;
    if (lean == 0) {
        change *= 2;
    }
    if (rider->turn < lean) {
        rider->turn += change;
        if (rider->turn > lean) {
            rider->turn = lean;
        }
    } else if (rider->turn > lean) {
        rider->turn -= change;
        if (rider->turn < 0) {
            rider->turn = 0;
        }
    }
    lean = rider->turn;
    if (lean > 32) {
        rider->tilt.vy = (32 - lean) * 8;
        lean = 32;
    } else {
        rider->tilt.vy = 0;
    }
    MixSaucerRiderPoses(saucer_pose_from, saucer_rider_model->leftPose, (s16 *)&saucer_pose_offset_from, saucer_rider_model->leftOffset, lean * 128);
    if (rider->turn > 32) {
        rider->turnTime += rider->turn >> 5;
    } else if (rider->turnTime != 0) {
        rider->turnTime--;
    }
    TurnRiderCourse(rider, -rider->turn, work);
    TurnRiderToCourse(rider);
    if (LosesRiderFooting(rider) != 0) {
        rider->step = 23;
    } else if (saucer_buttons_pressed & BUTTON_JUMP && rider->airFrames < 8) {
        rider->step = ChooseRiderJump(rider);
    } else if (rider->turn == 0) {
        rider->step = saucer_buttons_held & BUTTON_RIGHT ? 18 : 1;
    } else if (saucer_buttons_held & BUTTONS_BRAKE && rider->speed > 256) {
        rider->step = 22;
    } else if (rider->speed < 256 && saucer_buttons_held & BUTTON_UP) {
        rider->step = 2;
    }
}

/*
 * @routine snobo2 800A8AFC SaucerRiderTurnRight
 * WHAT IT DOES: The step of turning to the right.
 * HOW: The same as the turn to the left, with the other pose and the other signs.
 * Entry: see above. Exit: the rider's step may be another one.
 */
void SaucerRiderTurnRight(Rider *rider, s32 isNew, MathWork *work)
{
    s32 lean;
    s32 change;

    if (isNew != 0) {
        rider->turn = 0;
        rider->turnTime = 0;
        rider->push.pad = 0;
        COPY_POSE(saucer_pose_from, saucer_rider_model->ridePose);
        saucer_pose_offset_from = saucer_pose_offset;
    }
    lean = saucer_buttons_held & BUTTON_RIGHT ? saucer_buttons_held & BUTTONS_SHARP ? 128 : 32 : 0;
    change = saucer_buttons_held & BUTTONS_SHARP ? 2 : 1;
    if (lean == 0) {
        change *= 2;
    }
    if (rider->turn < lean) {
        rider->turn += change;
        if (rider->turn > lean) {
            rider->turn = lean;
        }
    } else if (rider->turn > lean) {
        rider->turn -= change;
        if (rider->turn < 0) {
            rider->turn = 0;
        }
    }
    lean = rider->turn;
    if (lean > 32) {
        rider->tilt.vy = (lean - 32) * 8;
        lean = 32;
    } else {
        rider->tilt.vy = 0;
    }
    MixSaucerRiderPoses(saucer_pose_from, saucer_rider_model->rightPose, (s16 *)&saucer_pose_offset_from, saucer_rider_model->rightOffset, lean * 128);
    if (rider->turn > 32) {
        rider->turnTime += rider->turn >> 5;
    } else if (rider->turnTime != 0) {
        rider->turnTime--;
    }
    TurnRiderCourse(rider, rider->turn, work);
    TurnRiderToCourse(rider);
    if (LosesRiderFooting(rider) != 0) {
        rider->step = 24;
    } else if (saucer_buttons_pressed & BUTTON_JUMP && rider->airFrames < 8) {
        rider->step = ChooseRiderJump(rider);
    } else if (rider->turn == 0) {
        rider->step = saucer_buttons_held & BUTTON_LEFT ? 17 : 1;
    } else if (saucer_buttons_held & BUTTONS_BRAKE && rider->speed > 256) {
        rider->step = 22;
    } else if (rider->speed < 256 && saucer_buttons_held & BUTTON_UP) {
        rider->step = 2;
    }
}

/*
 * @routine snobo2 800A8FD0 LosesRiderFooting
 * WHAT IT DOES: Tells whether the rider leans too much for his speed. In the air he never does.
 * HOW: The lean he can hold is 140 less the square of his speed divided by 0x10000, so it gets smaller the faster he
 *      is.
 * Entry: the rider. Exit: 1 when he falls.
 */
s32 LosesRiderFooting(Rider *rider)
{
    if (rider->airFrames != 0) {
        return 0;
    }
    return 140 - (rider->speed * rider->speed >> 16) < rider->turn;
}

/*
 * @routine snobo2 800A907C StumbleRider
 * WHAT IT DOES: The steps after a hit against the edge: the rider staggers.
 * HOW: He keeps a third of his speed, and his way turns by itself, less with every frame. The buttons left and right turn
 *      it by a random amount more.
 * Entry: see above; step 8 staggers to one side, the others to the other. Exit: one more mistake is counted.
 */
void StumbleRider(Rider *rider, s32 isNew, MathWork *work)
{
    s16 turn;

    if (isNew != 0) {
        rider->spin = (u8)rider->step == 8 ? -24 : 24;
        rider->tilt.vy = 0;
        rider->velocity.x /= 3;
        rider->velocity.z /= 3;
        rider->push.pad = 0;
        saucer_mistake_count++;
    }
    turn = saucer_buttons_held & BUTTON_LEFT ? -((rand() & 0xF) + 4) : saucer_buttons_held & BUTTON_RIGHT ? (rand() & 0xF) + 4 : 0;
    turn += rider->spin;
    SET_TURN(&work->turn, turn);
    ApplyMatrixLV(&work->turn, (VECTOR *)&rider->velocity, (VECTOR *)&rider->velocity);
    if (rider->spin != 0) {
        rider->spin += rider->spin > 0 ? -2 : 2;
    }
    RunRiderScript();
    TurnRiderToCourse(rider);
}

/*
 * @routine snobo2 800A94C0 BrakeRider
 * WHAT IT DOES: The step of braking.
 * HOW: The rider goes into the pose of braking by 2 a frame up to 32 while a button for it is held, and out of it when
 *      not. On the ground he loses a 32nd of his speed with every frame. When he stands upright again he rides on.
 * Entry: see above. Exit: the rider's step may be another one.
 */
void BrakeRider(Rider *rider, s32 isNew, MathWork *work)
{
    s32 lean;
    s32 goal;

    if (isNew != 0) {
        rider->spin = 0;
        rider->turn = 0;
        rider->push.pad = 4;
    }
    lean = rider->turn;
    goal = saucer_buttons_held & BUTTONS_BRAKE && rider->spin == 0 ? 32 : 0;
    if (goal > lean) {
        lean += 2;
    } else if (goal < lean) {
        lean -= 2;
        if (lean < 0) {
            lean = 0;
        }
    }
    rider->turn = lean;
    MixSaucerRiderPoses(saucer_rider_model->standPose, saucer_rider_model->brakePose, saucer_rider_model->standOffset, saucer_rider_model->brakeOffset, -rsin(lean * 32 + 0x800));
    if (rider->airFrames == 0) {
        rider->velocity.x -= rider->velocity.x >> 5;
        rider->velocity.z -= rider->velocity.z >> 5;
        TurnRiderToCourse(rider);
    }
    if (rider->turn == 0) {
        rider->step = 1;
        rider->push.pad = 0;
    }
}

/*
 * @routine snobo2 800A9C0C HoldRiderInPlace
 * WHAT IT DOES: A step in which only the animation runs, while the rider is held in his place.
 * HOW: Moves the animation on by a frame and sets the flag that keeps the rider from being moved.
 * Entry: see above. Exit: nothing.
 */
void HoldRiderInPlace(Rider *rider, s32 isNew, MathWork *work)
{
    RunRiderScript();
    rider->flags |= 1;
}

/*
 * @routine snobo2 800A9C44 StopRiderAtGoal
 * WHAT IT DOES: The step behind the finish: the rider swings round and comes to a stop.
 * HOW: He loses a 16th of his speed with every frame, and turns to the left faster and faster, up to 64 a frame. When he
 *      looks back up the way he came from, he stands, and the script is told so.
 * Entry: see above. Exit: nothing.
 */
void StopRiderAtGoal(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        rider->spinNow = 0;
    }
    if (saucer_script_choice == 0) {
        rider->velocity.x -= rider->velocity.x >> 4;
        rider->velocity.z -= rider->velocity.z >> 4;
        if (rider->spinNow < 64) {
            rider->spinNow += 8;
        }
        rider->angle.vy -= rider->spinNow;
        if ((abs(rider->angle.vy - saucer_piece_angle) + 0x800 & 0xFFF) < 64) {
            saucer_script_choice = 1;
            rider->velocity.x = rider->velocity.z = 0;
            rider->flags |= 1;
        }
    }
    RunRiderScript();
}
