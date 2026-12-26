/* How the snowboard rider moves: speed, falling to the ground, looking where he goes, and hits against the edge. */
#include "ff7.h"
#include "snobo.h"

/*
 * @routine snobo 800A86A4 SlideFallenRider
 * WHAT IT DOES: Slows down a rider who slides on the ground after a fall.
 * HOW: He loses a 32nd of his speed with every frame, and the slope drives him less when he is slow. The animation is
 *      told to go on when he is slow enough, or after 240 frames.
 * Entry: the rider. Exit: nothing is done from the fifth frame in the air on.
 */
void SlideFallenRider(Rider *rider)
{
    if (rider->airFrames > 4) {
        return;
    }
    rider->velocity.x -= rider->velocity.x >> 5;
    rider->velocity.z -= rider->velocity.z >> 5;
    if (rider->speed < 384) {
        rider->push.pad = 3;
    }
    if ((script_choice == 0 && rider->speed < 256) || rider->stepAge > 240) {
        rider->push.pad = 0;
        script_choice = 1;
    }
}

/*
 * @routine snobo 800A8740 WaitForRiderStart
 * WHAT IT DOES: The step of getting up: when the animation allows it, the button up lets the rider push off.
 * HOW: The script runs first. Its count says from when on he may push off; the button counts as long as it is held,
 *      and leads to step 2.
 * Entry: the rider, whether the step is new, the fast RAM. Exit: the rider's step may be another one.
 */
void WaitForRiderStart(Rider *rider, s32 isNew, MathWork *work)
{
    UpdateRiderAnimation();
    if (script_signal != 0 && snowboard_buttons_held & 0x1000) {
        rider->step = 2;
    }
}

/*
 * @routine snobo 800A8798 RiderIdle
 * WHAT IT DOES: A step in which nothing is done.
 * HOW: The routine is empty. It fills a place in the table of the steps.
 * Entry: as the routine before. Exit: nothing.
 */
void RiderIdle(Rider *rider, s32 isNew, MathWork *work)
{
}

/*
 * @routine snobo 800A87A0 MixRiderPoses
 * WHAT IT DOES: Mixes the present pose from two others.
 * HOW: 57 of the pose's 58 angles, and then the three values of the offset, each go from the first pose towards the
 *      second by the share. The last angle stays as it was.
 * Entry: the two poses, their two offsets, the share of the second one, 0x1000 is all. Exit: the present pose and its
 *        offset.
 */
void MixRiderPoses(s16 *from, s16 *to, s16 *offsetFrom, s16 *offsetTo, s32 amount)
{
    s16 *now;
    s32 count;

    now = rider_pose;
    count = 57;
    while (--count != -1) {
        *now++ = *from + ((*to - *from) * amount >> 12);
        from++;
        to++;
    }
    from = offsetFrom;
    to = offsetTo;
    now = (s16 *)&pose_offset;
    count = 3;
    while (--count != -1) {
        *now++ = *from + ((*to - *from) * amount >> 12);
        from++;
        to++;
    }
}

/*
 * @routine snobo 800A884C TurnRiderToCourse
 * WHAT IT DOES: Turns the rider to look where he goes, by no more than 16 a frame. A slow one is not turned.
 * HOW: Below a speed of 128 nothing is done. The angle of his movement gets half a turn added, because with an angle
 *      of 0 he looks towards smaller z, and the angle he looks in goes towards it the shorter way.
 * Entry: the rider. Exit: nothing.
 */
void TurnRiderToCourse(Rider *rider)
{
    if (rider->speed >= 128) {
        rider->angle.vy = TurnTowardAngle(ratan2(rider->velocity.x, rider->velocity.z) + 0x800, rider->angle.vy, 16);
    }
}

/*
 * @routine snobo 800A88A8 AccelerateRider
 * WHAT IT DOES: Moves the rider over the ground by a frame.
 * HOW: On the ground the slope drives him. What it adds in the way he goes gets less with his speed and is nothing at
 *      0x800; what it adds against it counts in full. In the air he loses a little speed, less from frame to frame.
 *      On ground of kind 8 he is thrown up, unless he is in one of the steps of a jump.
 * Entry: the rider, the fast RAM. Exit: his place, movement, direction and speed.
 */
void AccelerateRider(Rider *rider, MathWork *work)
{
    s32 amount;
    s32 x;
    s32 z;
    s32 total;

    if (!(rider->flags & 1)) {
        if (rider->airFrames <= 0) {
            amount = rider->push.vx >> rider->push.pad;
            rider->velocity.x += (amount ^ rider->velocity.x) < 0 ? amount : amount - amount * rider->speed / 0x800;
            amount = rider->push.vz >> rider->push.pad;
            rider->velocity.z += (amount ^ rider->velocity.z) < 0 ? amount : amount - amount * rider->speed / 0x800;
            if (((u8)rider->step < 3 || (u8)rider->step > 6) && ground_kind & 8) {
                rider->velocity.y = rider->speed;
                rider->fallStep = 0;
            }
        } else {
            amount = 16 - (rider->airFrames >> 2);
            if (amount < 6) {
                amount = 6;
            }
            rider->velocity.x -= rider->velocity.x >> amount;
            rider->velocity.z -= rider->velocity.z >> amount;
        }
        work->vector[0].vx = rider->velocity.x;
        work->vector[0].vy = 0;
        work->vector[0].vz = rider->velocity.z;
        VectorNormal(&work->vector[0], &rider->direction);
        rider->place.vx += rider->velocity.x;
        rider->place.vz += rider->velocity.z;
    }
    x = rider->velocity.x >> 8;
    z = rider->velocity.z >> 8;
    x *= x;
    z *= z;
    total = x + z;
    if (total != 0) {
        rider->speed = SquareRoot0(total);
    } else {
        rider->speed = 0;
    }
}

/*
 * @routine snobo 800A8A80 LandRider
 * WHAT IT DOES: Lets the rider fall by a frame and puts him on the ground when he reaches it.
 * HOW: On the ground his falling speed is kept as the next frame's gain, less one step, so he follows a slope that
 *      goes down. In the air it is one step a frame, and the frames are counted.
 * Entry: the rider. Exit: script_events tells the animation that he has landed.
 */
void LandRider(Rider *rider)
{
    rider->velocity.y += rider->fallStep;
    rider->place.vy += rider->velocity.y;
    if (rider->landingSwitch[0] >= 0 && rider->place.vy > rider->groundHeight) {
        rider->place.vy = rider->groundHeight;
        rider->fallStep = rider->velocity.y;
        rider->velocity.y = 0;
        rider->airFrames = 0;
        script_events[0] = 1;
        if (rider->fallStep > 0x1000) {
            rider->fallStep -= 0x1000;
        } else {
            rider->fallStep = 0x1000;
        }
    } else {
        rider->airFrames++;
        rider->fallStep = 0x1000;
    }
}

/*
 * @routine snobo 800A8B20 TurnTowardAngle
 * WHAT IT DOES: Turns an angle toward another one, the shorter way round.
 * HOW: The way up from the present angle to the other is worked out as 0 to 0xFFF. Below half a turn it is taken as
 *      it is, else as a way down, and either is cut to the most that is allowed. The new angle is between 0 and
 *      0xFFF.
 * Entry: the angle to reach, the present one, the most it may change. Exit: the new angle.
 */
s32 TurnTowardAngle(s32 to, s32 from, s32 most)
{
    s32 change;

    change = (to & 0xFFF) - (from & 0xFFF);
    if (change < 0) {
        change += 0x1000;
    }
    if (change < 0x800) {
        if (change > most) {
            change = most;
        }
    } else {
        change -= 0x1000;
        most = -most;
        if (change < most) {
            change = most;
        }
    }
    return from + change & 0xFFF;
}

/*
 * @routine snobo 800A8B68 BounceRider
 * WHAT IT DOES: Decides what a hit against the edge does to the rider.
 * HOW: A table holds nine answers for each of his steps, by three grades of speed and three of the angle: 255 is
 *      nothing, 254 is a scrape that costs a quarter of the speed, all others are the step he goes on with. For step 8
 *      the side of the course chooses between 8 and 9.
 * Entry: the rider, the angle between his way and the edge. Exit: his step or his speed is changed.
 */
void BounceRider(Rider *rider, s32 angle)
{
    u16 answer;
    s32 index;

    index = (u8)rider->step * 9;
    if (rider->speed > 0x200) {
        index++;
    }
    if (rider->speed > 0x500) {
        index++;
    }
    if (angle > 0x200) {
        index += 3;
    }
    if (angle > 0x400) {
        index += 3;
    }
    answer = bounce_answers[index];
    switch (answer) {
    case 255:
        break;
    case 254:
        PlaySnowboardSound(3, 309, 0);
        rider->velocity.x -= rider->velocity.x >> 2;
        rider->velocity.z -= rider->velocity.z >> 2;
        break;
    case 8:
        if (face_number % 12 > 6) {
            answer++;
        }
    default:
        PlaySnowboardSound(3, 239, 0);
        rider->step = answer;
        break;
    }
}
