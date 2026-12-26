/* How the rider of the Gold Saucer's snowboard game moves: his mixed poses, his speed, and falling to the ground. */
#include "ff7.h"
#include "saucer_board.h"

/*
 * @routine snobo2 800A9D20 MixSaucerRiderPoses
 * WHAT IT DOES: Mixes the present pose from two others.
 * HOW: Adds that share of the difference to the first pose, angle by angle; how many angles there are depends on the
 *      rider. Then the same for the three values of the offset.
 * Entry: the two poses, their two offsets, the share of the second one, 0x1000 is all. Exit: the present pose and its
 *        offset.
 */
void MixSaucerRiderPoses(s16 *from, s16 *to, s16 *offsetFrom, s16 *offsetTo, s32 amount)
{
    s16 *now;
    s32 count;

    now = saucer_pose;
    count = saucer_rider_model->poseAngles;
    while (--count != -1) {
        *now++ = *from + ((*to - *from) * amount >> 12);
        from++;
        to++;
    }
    from = offsetFrom;
    to = offsetTo;
    now = (s16 *)&saucer_pose_offset;
    count = 3;
    while (--count != -1) {
        *now++ = *from + ((*to - *from) * amount >> 12);
        from++;
        to++;
    }
}

/*
 * @routine snobo2 800A9E40 AccelerateRider
 * WHAT IT DOES: Moves the rider over the ground by a frame.
 * HOW: On the ground the slope drives him. What it adds in the way he goes gets less with his speed and is nothing at
 *      0x800; what it adds against it counts in full. While saucer_has_boost is set
 *      it counts twice. In the air he loses a little speed, less from frame to frame.
 *      On ground of kind 8 he is thrown up, unless he is in one of the steps of a jump.
 * Entry: the rider, the fast RAM. Exit: his place, movement, direction and speed.
 */
void AccelerateRider(Rider *rider, MathWork *work)
{
    s32 amount;
    s32 addX;
    s32 addZ;
    s32 x;
    s32 z;
    s32 total;

    if (!(rider->flags & 1)) {
        if (rider->airFrames <= 0) {
            amount = rider->push.vx >> rider->push.pad;
            addX = amount;
            if ((amount ^ rider->velocity.x) >= 0) {
                addX = amount - amount * rider->speed / 0x800;
            }
            amount = rider->push.vz >> rider->push.pad;
            addZ = amount;
            if ((amount ^ rider->velocity.z) >= 0) {
                addZ = amount - amount * rider->speed / 0x800;
            }
            if (saucer_has_boost != 0) {
                addX *= 2;
                addZ *= 2;
            }
            rider->velocity.x += addX;
            rider->velocity.z += addZ;
            if (((u8)rider->step < 3 || (u8)rider->step > 6) && saucer_ground_kind & 8) {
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
 * @routine snobo2 800AA048 LandRider
 * WHAT IT DOES: Lets the rider fall by a frame and puts him on the ground when he reaches it.
 * HOW: On the ground his falling speed is kept as the next frame's gain, less one step, so he follows a slope that
 *      goes down. In the air it is one step a frame, and the frames are counted.
 *      On a piece with flag 0x20 a rider on the ground stays on it.
 * Entry: the rider. Exit: saucer_script_events tells the animation that he has landed.
 */
void LandRider(Rider *rider)
{
    rider->velocity.y += rider->fallStep;
    rider->place.vy += rider->velocity.y;
    if (saucer_course_part->pieceFlags[saucer_piece_in_part] & 0x20 && rider->airFrames == 0) {
        rider->place.vy = rider->groundHeight;
    }
    if (rider->landingSwitch[0] >= 0 && rider->place.vy > rider->groundHeight) {
        rider->place.vy = rider->groundHeight;
        rider->fallStep = rider->velocity.y;
        rider->velocity.y = 0;
        rider->airFrames = 0;
        saucer_script_events[0] = 1;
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
