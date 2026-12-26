/* The movements of the riders in the Gold Saucer's snowboard game: rows of a small script choose the poses, and one pose
 * goes over into the next. */
#include "ff7.h"
#include "saucer_board.h"

/*
 * @routine snobo2 800A7860 RunRiderScript
 * WHAT IT DOES: Moves the rider's animation on by a frame.
 * HOW: When something happened that the script waits for, the script goes on at the row that was named for it. When the
 *      present pose is reached, rows are run until one of them says that it is enough for this frame. A step has 64
 *      rows of four bytes, the first byte is the kind of the row.
 * Entry: the rider's step. Exit: the pose to be drawn.
 */
void RunRiderScript(void)
{
    u8 *row;
    s32 i;

    goto look;
found:
    saucer_script_row = saucer_script_event_rows[i];
    saucer_script_events[i] = 0;
    saucer_script_waits[i] = 0;
    saucer_pose_frames_left = 0;
    goto play;
look:
    for (i = 0; i < 4; i++) {
        if (saucer_script_waits[i] != 0 && saucer_script_events[i] != 0) {
            goto found;
        }
    }
play:
    if (saucer_pose_frames_left == 0) {
        do {
            row = saucer_rider_model->scripts[(u8)saucer_rider.step * 64 + saucer_script_row];
        } while (row[0] < 14 && saucer_script_row_functions[row[0]](row) == 0);
    }
    BlendSaucerRiderPose();
}

/*
 * @routine snobo2 800A7984 SaucerRowStay
 * WHAT IT DOES: Script row 0: stays where it is.
 * HOW: Leaves the number of the row as it is, so the same row is run again the next time.
 * Entry: the row. Exit: 1, enough for this frame.
 */
s32 SaucerRowStay(u8 *row)
{
    return 1;
}

/*
 * @routine snobo2 800A798C ScriptRiderPose
 * WHAT IT DOES: Script row: goes over into a pose.
 * HOW: Sets the pose to be reached, begins the way to it and moves the script on to the next row.
 * Entry: the row with the pose, the frames it takes and the kind of movement. Exit: 1.
 */
s32 ScriptRiderPose(u8 *row)
{
    saucer_pose_number = row[1];
    StartSaucerRiderPose(row[2], row[3]);
    saucer_script_row++;
    return 1;
}

/*
 * @routine snobo2 800A7AFC ScriptRiderJumpTo
 * WHAT IT DOES: Script row: goes to another row.
 * HOW: Only sets the number of the row. As this is not enough for the frame, that row is run at once.
 * Entry: the row with its number. Exit: 0.
 */
s32 ScriptRiderJumpTo(u8 *row)
{
    saucer_script_row = row[1];
    return 0;
}

/*
 * @routine snobo2 800A7B68 ScriptRiderWait
 * WHAT IT DOES: Script row: stays where it is, until something happens.
 * HOW: Leaves the number of the row as it is, so only an event the script waits for leads on from here.
 * Entry: the row. Exit: 1.
 */
s32 ScriptRiderWait(u8 *row)
{
    return 1;
}

/*
 * @routine snobo2 800A7B70 ScriptRiderStep
 * WHAT IT DOES: Script row: gives the rider another step.
 * HOW: Writes the step without the bit that marks one as begun, so the next frame starts it as new. The script's row
 *      stays as it is.
 * Entry: the row with the step. Exit: 1.
 */
s32 ScriptRiderStep(u8 *row)
{
    saucer_rider.step = row[1];
    return 1;
}

/*
 * @routine snobo2 800A7B84 ScriptRiderLeap
 * WHAT IT DOES: Script row: lets the rider jump.
 * HOW: The speed upwards is the height in the row times 512, and he falls faster by a pixel a frame. The count of
 *      frames in the air begins at 1, and the script goes on to the next row.
 * Entry: the row with the height. Exit: 0.
 */
s32 ScriptRiderLeap(u8 *row)
{
    saucer_rider.velocity.y = -row[1] << 9;
    saucer_rider.fallStep = 0x1000;
    saucer_rider.airFrames = 1;
    saucer_script_row++;
    return 0;
}

/*
 * @routine snobo2 800A7D48 StartSaucerRiderPose
 * WHAT IT DOES: Begins the way from the present pose to the pose saucer_pose_number.
 * HOW: A pose is a number of angles, which depends on the rider, and an offset of three values. The present ones are
 *      kept, the new ones are copied from the rider's tables.
 * Entry: the frames, the kind of movement. Exit: nothing.
 */
void StartSaucerRiderPose(s32 frames, s32 easing)
{
    s16 *offset;

    CopySaucerRiderPose((s32 *)saucer_pose_from, (s32 *)saucer_pose);
    COPY_POSE(saucer_pose_to, &saucer_rider_model->poses[saucer_pose_number * saucer_rider_model->poseWords]);
    saucer_pose_offset_from = saucer_pose_offset;
    offset = saucer_rider_model->poseOffsets[saucer_pose_number];
    saucer_pose_offset_to.vx = offset[0];
    saucer_pose_offset_to.vy = offset[1];
    saucer_pose_offset_to.vz = offset[2];
    saucer_pose_frames = frames;
    saucer_pose_frames_left = frames;
    saucer_pose_easing = saucer_pose_easings[easing];
}

/*
 * @routine snobo2 800A7E88 CopySaucerRiderPose
 * WHAT IT DOES: Copies a pose.
 * HOW: By whole words, as many as a pose of the present rider has.
 * Entry: where to, where from. Exit: nothing.
 */
void CopySaucerRiderPose(s32 *to, s32 *from)
{
    s32 count;

    count = saucer_rider_model->poseWords;
    while (--count != -1) {
        *to++ = *from++;
    }
}

/*
 * @routine snobo2 800A7ECC BlendSaucerRiderPose
 * WHAT IT DOES: Goes a frame further on the way from one pose to the other.
 * HOW: The share of the way that is done goes through a function that makes the movement soft.
 * Entry: the two poses, the frames. Exit: the present pose and its offset.
 */
void BlendSaucerRiderPose(void)
{
    s16 *from;
    s16 *to;
    s16 *now;
    s32 amount;
    s32 count;

    if (saucer_pose_frames_left != 0) {
        saucer_pose_frames_left--;
        amount = saucer_pose_easing((saucer_pose_frames - saucer_pose_frames_left << 12) / saucer_pose_frames);
        if (amount < 0) {
            amount = 0;
        } else if (amount > 0x1000) {
            amount = 0x1000;
        }
        from = saucer_pose_from;
        to = saucer_pose_to;
        now = saucer_pose;
        count = saucer_rider_model->poseAngles;
        while (--count != -1) {
            *now++ = *from + ((*to - *from) * amount >> 12);
            from++;
            to++;
        }
        from = (s16 *)&saucer_pose_offset_from;
        to = (s16 *)&saucer_pose_offset_to;
        now = (s16 *)&saucer_pose_offset;
        count = 3;
        while (--count != -1) {
            *now++ = *from + ((*to - *from) * amount >> 12);
            from++;
            to++;
        }
    }
}

/*
 * @routine snobo2 800A8038 SaucerEaseEvenly
 * WHAT IT DOES: An even movement from pose to pose.
 * HOW: Gives the share back as it came. It is one of the four functions a script row can choose from by number.
 * Entry: the share of the time, 0x1000 is all. Exit: the share of the way.
 */
s32 SaucerEaseEvenly(s32 amount)
{
    return amount;
}

/*
 * @routine snobo2 800A80E8 ReportRiderEvent
 * WHAT IT DOES: Tells the script that one of the things it may wait for has happened; 0 is the landing.
 * HOW: Sets the byte of that thing. The animation looks at the four bytes at its next frame and goes on at the row
 *      that was named, if the script waits for it.
 * Entry: the thing's number. Exit: saucer_script_events.
 */
void ReportRiderEvent(s32 event)
{
    saucer_script_events[event] = 1;
}
