/* What the snowboard rider does in each of his steps: riding, turning, braking, jumping, falling. The routines are in
 * the table rider_step_functions and are called with the rider, whether the step is new, and the fast RAM. */
#include "ff7.h"
#include "snobo.h"

/* the buttons, as snowboard_buttons_held holds them */
#define BUTTON_LEFT 0x8000
#define BUTTON_RIGHT 0x2000
#define BUTTON_UP 0x1000
#define BUTTONS_BRAKE 0x4080            /* down, or the button for it */
#define BUTTONS_SHARP 0xC               /* the two that make a turn sharper */
#define BUTTON_JUMP 0x40

/*
 * @routine snobo 800A7284 RiderAnimate
 * WHAT IT DOES: A step in which only the animation runs.
 * HOW: When the step is new, three values of the rider are cleared. No button is looked at, so the next step comes
 *      from the script.
 * Entry: see above. Exit: nothing.
 */
void RiderAnimate(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        story_rider.animationUnread.vx = story_rider.animationUnread.vy = story_rider.animationUnread.vz = 0;
    }
    UpdateRiderAnimation();
}

/*
 * @routine snobo 800A72C0 RiderRide
 * WHAT IT DOES: The step of riding straight on.
 * HOW: Looks at the buttons for the next step: a jump, a turn to a side, braking, pushing off. A slow rider does not
 *      turn, he only looks to the side.
 * Entry: see above. Exit: the rider's step may be another one.
 */
void RiderRide(Rider *rider, s32 isNew, MathWork *work)
{
    rider->push.pad = 0;
    rider->tilt.vy = 0;
    script_choice = rider->speed < 256;
    UpdateRiderAnimation();
    if (snowboard_buttons_pressed & BUTTON_JUMP && rider->airFrames < 8) {
        rider->step = ChooseRiderJump(rider);
    } else if (snowboard_buttons_held & BUTTON_LEFT) {
        if (rider->speed > 32) {
            rider->step = 17;
        } else {
            rider->angle.vy -= 32;
        }
    } else if (snowboard_buttons_held & BUTTON_RIGHT) {
        if (rider->speed > 32) {
            rider->step = 18;
        } else {
            rider->angle.vy += 32;
        }
    } else if (snowboard_buttons_held & BUTTONS_BRAKE && rider->speed > 256) {
        rider->step = 22;
    } else if (rider->speed < 256 && snowboard_buttons_held & BUTTON_UP) {
        rider->step = 2;
    }
    TurnRiderToCourse(rider);
}

/*
 * @routine snobo 800A7404 RiderTurnLeft
 * WHAT IT DOES: The step of turning to the left.
 * HOW: The lean grows by 1 or 2 a frame, up to 32, or to 128 for a sharp turn, and falls when the button is let go.
 *      The pose is mixed from two by the lean. Too much lean at a high speed lets him fall. When the lean is gone he
 *      rides straight on, or turns to the other side.
 * Entry: see above. Exit: the rider's step may be another one.
 */
void RiderTurnLeft(Rider *rider, s32 isNew, MathWork *work)
{
    s32 lean;
    s32 change;

    if (isNew != 0) {
        rider->push.pad = 0;
        rider->turn = 0;
        rider->turnTime = 0;
        COPY_POSE(pose_from, rider_poses[65]);
        pose_offset_from = pose_offset;
    }
    lean = snowboard_buttons_held & BUTTON_LEFT ? snowboard_buttons_held & BUTTONS_SHARP ? 128 : 32 : 0;
    change = snowboard_buttons_held & BUTTONS_SHARP ? 2 : 1;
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
    MixRiderPoses(pose_from, rider_poses[21], (s16 *)&pose_offset_from, rider_pose_offsets[21], lean * 128);
    if (rider->turn > 32) {
        rider->turnTime += rider->turn >> 5;
    } else if (rider->turnTime != 0) {
        rider->turnTime--;
    }
    TurnRiderCourse(rider, -rider->turn, work);
    TurnRiderToCourse(rider);
    if (LosesRiderFooting(rider) != 0) {
        rider->step = 23;
    } else if (snowboard_buttons_pressed & BUTTON_JUMP && rider->airFrames < 8) {
        rider->step = ChooseRiderJump(rider);
    } else if (rider->turn == 0) {
        rider->step = snowboard_buttons_held & BUTTON_RIGHT ? 18 : 1;
    } else if (snowboard_buttons_held & BUTTONS_BRAKE && rider->speed > 256) {
        rider->step = 22;
    } else if (rider->speed < 256 && snowboard_buttons_held & BUTTON_UP) {
        rider->step = 2;
    }
}

/*
 * @routine snobo 800A76E4 RiderTurnRight
 * WHAT IT DOES: The step of turning to the right.
 * HOW: The same as the turn to the left, with the other pose and the other signs.
 * Entry: see above. Exit: the rider's step may be another one.
 */
void RiderTurnRight(Rider *rider, s32 isNew, MathWork *work)
{
    s32 lean;
    s32 change;

    if (isNew != 0) {
        rider->push.pad = 0;
        rider->turn = 0;
        rider->turnTime = 0;
        COPY_POSE(pose_from, rider_poses[65]);
        pose_offset_from = pose_offset;
    }
    lean = snowboard_buttons_held & BUTTON_RIGHT ? snowboard_buttons_held & BUTTONS_SHARP ? 128 : 32 : 0;
    change = snowboard_buttons_held & BUTTONS_SHARP ? 2 : 1;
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
    MixRiderPoses(pose_from, rider_poses[20], (s16 *)&pose_offset_from, rider_pose_offsets[20], lean * 128);
    if (rider->turn > 32) {
        rider->turnTime += rider->turn >> 5;
    } else if (rider->turnTime != 0) {
        rider->turnTime--;
    }
    TurnRiderCourse(rider, rider->turn, work);
    TurnRiderToCourse(rider);
    if (LosesRiderFooting(rider) != 0) {
        rider->step = 24;
    } else if (snowboard_buttons_pressed & BUTTON_JUMP && rider->airFrames < 8) {
        rider->step = ChooseRiderJump(rider);
    } else if (rider->turn == 0) {
        rider->step = snowboard_buttons_held & BUTTON_LEFT ? 17 : 1;
    } else if (snowboard_buttons_held & BUTTONS_BRAKE && rider->speed > 256) {
        rider->step = 22;
    } else if (rider->speed < 256 && snowboard_buttons_held & BUTTON_UP) {
        rider->step = 2;
    }
}

/*
 * @routine snobo 800A79BC ChooseRiderJump
 * WHAT IT DOES: Chooses the jump the rider makes.
 * HOW: A fast rider on ground of kind 8, or on a piece with flag 1, makes the big jump 6. Otherwise the buttons left
 *      and right choose between 5, 4 and 3.
 * Entry: the rider. Exit: the step.
 */
s32 ChooseRiderJump(Rider *rider)
{
    if (rider->speed > 0x400) {
        if (ground_kind & 8) {
            return 6;
        }
        if (course_part->pieceFlags[piece_in_part] & 1) {
            return 6;
        }
    }
    if (snowboard_buttons_held & BUTTON_LEFT) {
        return 5;
    }
    if (snowboard_buttons_held & BUTTON_RIGHT) {
        return 4;
    }
    return 3;
}

/*
 * @routine snobo 800A7A4C TurnRiderCourse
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
 * @routine snobo 800A7BA0 LosesRiderFooting
 * WHAT IT DOES: Tells whether the rider leans too much for his speed.
 * HOW: The lean allowed is 140 less a 65536th of the square of his speed. That is 76 at a speed of 0x800, so only a
 *      sharp turn can be too much there.
 * Entry: the rider. Exit: 1 when he does.
 */
s32 LosesRiderFooting(Rider *rider)
{
    return 140 - (rider->speed * rider->speed >> 16) < rider->turn;
}

/*
 * @routine snobo 800A7BC8 RunRiderJump
 * WHAT IT DOES: A step in which the animation runs and the rider looks where he goes.
 * HOW: The lean that is shown is taken away in every frame, then the script runs, and then he is turned towards his
 *      movement. The next step comes from the script. The three smaller jumps have this routine.
 * Entry: see above. Exit: nothing.
 */
void RunRiderJump(Rider *rider, s32 isNew, MathWork *work)
{
    rider->tilt.vy = 0;
    UpdateRiderAnimation();
    TurnRiderToCourse(rider);
}

/*
 * @routine snobo 800A7BFC RunRiderBigJump
 * WHAT IT DOES: The step of the big jump: the animation runs and the rider looks where he goes.
 * HOW: The code is that of the routine before it, word for word. The table of the steps names this one for the big
 *      jump.
 * Entry: see above. Exit: nothing.
 */
void RunRiderBigJump(Rider *rider, s32 isNew, MathWork *work)
{
    rider->tilt.vy = 0;
    UpdateRiderAnimation();
    TurnRiderToCourse(rider);
}

/*
 * @routine snobo 800A7C30 StumbleRider
 * WHAT IT DOES: The steps after a hit against the edge: the rider staggers.
 * HOW: He loses half of his speed, and his way turns by itself, less with every frame. The buttons left and right turn
 *      it by a random amount more.
 * Entry: see above; step 8 staggers to one side, the others to the other. Exit: one more mistake is counted.
 */
void StumbleRider(Rider *rider, s32 isNew, MathWork *work)
{
    s16 turn;

    if (isNew != 0) {
        rider->spin = (u8)rider->step == 8 ? -24 : 24;
        rider->tilt.vy = 0;
        rider->velocity.x >>= 1;
        rider->velocity.z >>= 1;
        rider->push.pad = 0;
        mistake_count++;
    }
    turn = snowboard_buttons_held & BUTTON_LEFT ? -((rand() & 0xF) + 4) : snowboard_buttons_held & BUTTON_RIGHT ? (rand() & 0xF) + 4 : 0;
    turn += rider->spin;
    SET_TURN(&work->turn, turn);
    ApplyMatrixLV(&work->turn, (VECTOR *)&rider->velocity, (VECTOR *)&rider->velocity);
    if (rider->spin != 0) {
        rider->spin += rider->spin > 0 ? -2 : 2;
    }
    UpdateRiderAnimation();
    TurnRiderToCourse(rider);
}

/*
 * @routine snobo 800A7D90 PushRiderOff
 * WHAT IT DOES: The step of pushing off with a foot, which gives a slow rider speed.
 * HOW: The animation says through script_signal in which frames he is pushed, 12288 a frame in the way he looks. He turns
 *      quickly while he is slow. The animation is told to end when he is fast enough or the button is let go.
 * Entry: see above. Exit: nothing.
 */
void PushRiderOff(Rider *rider, s32 isNew, MathWork *work)
{
    u16 most;
    s16 turn;

    if (isNew != 0) {
        rider->push.pad = 1;
    }
    if (script_signal != 0) {
        work->vector[0].vx = 0;
        work->vector[0].vy = 0;
        work->vector[0].vz = -12288;
        SET_TURN(&work->turn, rider->angle.vy);
        ApplyMatrixLV(&work->turn, &work->vector[0], &work->vector[0]);
        rider->velocity.x += work->vector[0].vx;
        rider->velocity.z += work->vector[0].vz;
        script_signal--;
    }
    most = 32 - (rider->speed >> 4);
    turn = snowboard_buttons_held & BUTTON_LEFT ? -most : snowboard_buttons_held & BUTTON_RIGHT ? most : 0;
    if (turn != 0) {
        rider->angle.vy += turn;
        SET_TURN(&work->turn, turn);
        ApplyMatrixLV(&work->turn, (VECTOR *)&rider->velocity, (VECTOR *)&rider->velocity);
    }
    script_choice = rider->speed >= 256 || !(snowboard_buttons_held & BUTTON_UP);
    UpdateRiderAnimation();
    if ((u8)rider->step != 2) {
        rider->push.pad = 0;
    }
}

/*
 * @routine snobo 800A7F7C GetRiderUp
 * WHAT IT DOES: The step in which the rider sits after a fall: he stands still and is then turned back to the course.
 * HOW: When the step is new he loses his movement and is held, and the way he sits is handed to the script as its
 *      choice. From the moment the script sets its count, he turns towards the way the course goes, by 16 a frame at
 *      most.
 * Entry: see above; fall_pose_choice has the way he sits. Exit: nothing.
 */
void GetRiderUp(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        script_choice = fall_pose_choice;
        rider->velocity.x = 0;
        rider->velocity.z = 0;
        rider->flags |= 1;
    }
    UpdateRiderAnimation();
    if (script_signal != 0) {
        rider->angle.vy = TurnTowardAngle(path_angle, rider->angle.vy, 16);
    }
}

/*
 * @routine snobo 800A7FFC HoldRiderStill
 * WHAT IT DOES: A step in which the rider stands still, until the button up is held.
 * HOW: When the step is new he loses his movement and is held. In every frame the script is told by its choice, 1 or
 *      0, whether the button is held, and the script then leads to the next step.
 * Entry: see above. Exit: nothing.
 */
void HoldRiderStill(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        rider->velocity.x = rider->velocity.z = 0;
        rider->flags |= 1;
    }
    script_choice = snowboard_buttons_held & BUTTON_UP ? 1 : 0;
    UpdateRiderAnimation();
}

/*
 * @routine snobo 800A8050 RiderBrake
 * WHAT IT DOES: The step of braking.
 * HOW: The rider goes into the pose of braking by 2 a frame up to 32 while a button for it is held, and out of it when
 *      not. On the ground he loses a 32nd of his speed with every frame. When he stands upright again he rides on.
 * Entry: see above. Exit: the rider's step may be another one.
 */
void RiderBrake(Rider *rider, s32 isNew, MathWork *work)
{
    s32 lean;
    s32 goal;

    if (isNew != 0) {
        rider->spin = 0;
        rider->turn = 0;
        rider->push.pad = 4;
    }
    lean = rider->turn;
    goal = snowboard_buttons_held & BUTTONS_BRAKE && rider->spin == 0 ? 32 : 0;
    if (goal > lean) {
        lean += 2;
    } else if (goal < lean) {
        lean -= 2;
        if (lean < 0) {
            lean = 0;
        }
    }
    rider->turn = lean;
    MixRiderPoses(rider_poses[19], rider_poses[105], rider_pose_offsets[19], rider_pose_offsets[105], -rsin(lean * 32 + 0x800));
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
 * @routine snobo 800A815C RiderSpinLeft
 * WHAT IT DOES: The step of spinning to the left, after too sharp a turn.
 * HOW: When the step is new the spin's speed is set to -128 a frame, still to be reached from 0, and its time to 64
 *      frames. In every frame his way bends to the left by the lean he had, and then he is spun.
 * Entry: see above. Exit: one more mistake is counted.
 */
void RiderSpinLeft(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        rider->spin = -128;
        rider->spinNow = 0;
        rider->spinTime = 64;
        rider->tilt.vy = 0;
        rider->push.pad = 0;
        mistake_count++;
    }
    TurnRiderCourse(rider, -rider->turn, work);
    TurnSpinningRider(rider, work);
}

/*
 * @routine snobo 800A82F4 RiderSpinRight
 * WHAT IT DOES: The step of spinning to the right, after too sharp a turn.
 * HOW: His way bends to the left here too: the original has the same sign in both steps.
 * Entry: see above. Exit: one more mistake is counted.
 */
void RiderSpinRight(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        rider->spin = 128;
        rider->spinNow = 0;
        rider->spinTime = 64;
        rider->tilt.vy = 0;
        rider->push.pad = 0;
        mistake_count++;
    }
    TurnRiderCourse(rider, -rider->turn, work);
    TurnSpinningRider(rider, work);
}

/*
 * @routine snobo 800A848C TurnSpinningRider
 * WHAT IT DOES: Spins the rider.
 * HOW: The spin comes up to its speed in eight frames, goes on until its time is over or he is slow, and stops in two
 *      frames. Then the animation is told so.
 * Entry: the rider, the fast RAM. Exit: nothing.
 */
void TurnSpinningRider(Rider *rider, MathWork *work)
{
    if (rider->speed < 512) {
        rider->spinTime = 0;
    }
    if (rider->spinTime != 0) {
        if (rider->spin != rider->spinNow) {
            rider->spinNow += rider->spin >> 3;
        }
        rider->spinTime--;
    } else if (rider->spinNow != 0) {
        rider->spinNow -= rider->spin >> 1;
    } else {
        script_events[1] = 1;
    }
    rider->angle.vy += rider->spinNow;
    UpdateRiderAnimation();
}

/*
 * @routine snobo 800A8554 CrashRider
 * WHAT IT DOES: The steps of a bad fall.
 * HOW: The rider loses half of his speed; in step 12 he is thrown back. After a fast fall one of three ways to sit is
 *      taken by the frame's number.
 * Entry: see above. Exit: two more mistakes are counted.
 */
void CrashRider(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        if ((u8)rider->step == 12) {
            rider->velocity.x = -rider->velocity.x;
            rider->velocity.z = -rider->velocity.z;
        }
        rider->velocity.x >>= 1;
        rider->velocity.z >>= 1;
        rider->tilt.vy = 0;
        rider->push.pad = 0;
        mistake_count += 2;
        fall_pose_choice = rider->speed > 0x500 ? snowboard_frame % 3 + 1 : 0;
    }
    if (script_signal != 0) {
        SlideFallenRider(rider);
    }
    UpdateRiderAnimation();
    TurnRiderToCourse(rider);
}

/*
 * @routine snobo 800A864C KnockRiderDown
 * WHAT IT DOES: A step of sliding after a fall.
 * HOW: When the step is new the lean that is shown is taken away. Every frame slows him down on the ground, runs the
 *      script and turns him towards his movement.
 * Entry: see above. Exit: one more mistake is counted.
 */
void KnockRiderDown(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        rider->tilt.vy = 0;
        mistake_count++;
    }
    SlideFallenRider(rider);
    UpdateRiderAnimation();
    TurnRiderToCourse(rider);
}
