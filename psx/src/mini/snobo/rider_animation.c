/* The snowboard rider's movements: rows of a small script choose the poses, and one pose goes over into the next. */
#include "ff7.h"
#include "snobo.h"

/*
 * @routine snobo 800A6480 UpdateRiderAnimation
 * WHAT IT DOES: Moves the rider's animation on by a frame.
 * HOW: When something happened that the script waits for, the script goes on at the row that was named for it. When the
 *      present pose is reached, rows are run until one of them says that it is enough for this frame. A step has 64
 *      rows of four bytes, the first byte is the kind of the row.
 * Entry: the rider's step. Exit: the pose to be drawn.
 */
void UpdateRiderAnimation(void)
{
    u8 *row;
    s32 i;

    goto look;
found:
    script_row = script_event_rows[i];
    script_events[i] = 0;
    script_waits[i] = 0;
    pose_frames_left = 0;
    goto play;
look:
    for (i = 0; i < 4; i++) {
        if (script_waits[i] != 0 && script_events[i] != 0) {
            goto found;
        }
    }
play:
    if (pose_frames_left == 0) {
        do {
            row = rider_scripts[(u8)story_rider.step][script_row];
        } while (row[0] < 14 && script_row_functions[row[0]](row) == 0);
    }
    BlendRiderPose();
}

/*
 * @routine snobo 800A65A8 RowStay
 * WHAT IT DOES: Script row 0: stays where it is.
 * HOW: The row's number does not change, so the same row is run again in the next frame.
 * Entry: the row. Exit: 1, enough for this frame.
 */
s32 RowStay(u8 *row)
{
    return 1;
}

/*
 * @routine snobo 800A65B0 RowPose
 * WHAT IT DOES: Script row: goes over into a pose.
 * HOW: The row's second byte is the pose itself, not a step from the last one. The way there begins at the pose that
 *      is shown now, and the next row is run only when the frames are over.
 * Entry: the row with the pose, the frames it takes and the kind of movement. Exit: 1.
 */
s32 RowPose(u8 *row)
{
    pose_number = row[1];
    StartRiderPose(0, row[2], row[3]);
    script_row++;
    return 1;
}

/*
 * @routine snobo 800A6600 RowLoopBegin
 * WHAT IT DOES: Script row: begins a loop. Up to three may lie in one another.
 * HOW: The count of open loops goes up by one. The row behind this one and the row's count are kept at that place of
 *      two small tables. With three loops open nothing changes, and the script stays at this row.
 * Entry: the row with the count. Exit: 0 to go on, 1 when there are too many.
 */
s32 RowLoopBegin(u8 *row)
{
    if (script_loop_depth >= 3) {
        return 1;
    }
    script_loop_depth++;
    script_loop_rows[script_loop_depth] = script_row + 1;
    script_loop_counts[script_loop_depth] = row[1];
    script_row++;
    return 0;
}

/*
 * @routine snobo 800A6690 RowLoopEnd
 * WHAT IT DOES: Script row: the end of a loop.
 * HOW: While the count of the innermost loop is above 0, it gets one less and the script goes back to the loop's
 *      first row. At 0 the loop is closed. So its rows run once more than the count says.
 * Entry: the row. Exit: 0 to go on, 1 when there is no loop.
 */
s32 RowLoopEnd(u8 *row)
{
    if (script_loop_depth <= 0) {
        return 1;
    }
    if (script_loop_counts[script_loop_depth] != 0) {
        script_loop_counts[script_loop_depth]--;
        script_row = script_loop_rows[script_loop_depth];
    } else {
        script_loop_depth--;
        script_row++;
    }
    return 0;
}

/*
 * @routine snobo 800A671C RowGoto
 * WHAT IT DOES: Script row: goes to another row.
 * HOW: The row's second byte becomes the number of the next row, which is run in the same frame. Loops that are open
 *      stay open.
 * Entry: the row with its number. Exit: 0.
 */
s32 RowGoto(u8 *row)
{
    script_row = row[1];
    return 0;
}

/*
 * @routine snobo 800A6730 RowWaitEvent
 * WHAT IT DOES: Script row: waits for one of four things to happen, while the script goes on.
 * HOW: Marks the thing as one that is waited for, forgets that it happened before, and keeps the row to go to. The
 *      marks are looked at in every frame before the rows are.
 * Entry: the row with the thing's number and the row to go to. Exit: 0.
 */
s32 RowWaitEvent(u8 *row)
{
    script_waits[row[1]] = 1;
    script_events[row[1]] = 0;
    script_event_rows[row[1]] = row[2];
    script_row++;
    return 0;
}

/*
 * @routine snobo 800A6788 RowHold
 * WHAT IT DOES: Script row: stays where it is, until something happens.
 * HOW: The row's number does not change. Only a thing that the script waits for leads away from here.
 * Entry: the row. Exit: 1.
 */
s32 RowHold(u8 *row)
{
    return 1;
}

/*
 * @routine snobo 800A6790 RowSetStep
 * WHAT IT DOES: Script row: gives the rider another step.
 * HOW: Writes the number over the present step. The mark of a step that is running is gone with it, so the next frame
 *      begins the new step and its script.
 * Entry: the row with the step. Exit: 1.
 */
s32 RowSetStep(u8 *row)
{
    story_rider.step = row[1];
    return 1;
}

/*
 * @routine snobo 800A67A4 RowJump
 * WHAT IT DOES: Script row: lets the rider jump.
 * HOW: The row's second byte times 256 is his speed upwards. He falls 0x1000 a frame faster from then on, and counts
 *      as being in the air.
 * Entry: the row with the height. Exit: 0.
 */
s32 RowJump(u8 *row)
{
    story_rider.velocity.y = -row[1] << 8;
    story_rider.fallStep = 0x1000;
    story_rider.airFrames = 1;
    script_row++;
    return 0;
}

/*
 * @routine snobo 800A67EC RowWaitButton
 * WHAT IT DOES: Script row: waits for a button to be held, or to be let go.
 * HOW: The second byte picks one of eight buttons from a table. When the third byte is not 0 the buttons are turned
 *      over first, so that one let go counts. Until it is so the same row is run again in every frame.
 * Entry: the row with the button and 0 for held. Exit: 0 when it is so, 1 when not.
 */
s32 RowWaitButton(u8 *row)
{
    u16 buttons;

    buttons = snowboard_buttons_held;
    if (row[2] != 0) {
        buttons = ~buttons;
    }
    if (buttons & script_buttons[row[1]]) {
        script_row++;
        return 0;
    }
    return 1;
}

/*
 * @routine snobo 800A6854 RowChoose
 * WHAT IT DOES: Script row: goes to the row that the choice script_choice names, or to the next one when it is 0.
 * HOW: The choice is made by the rider's step or by the fall before it. Values of 1 to 3 pick one of the three bytes
 *      behind the row's kind, which are the numbers of rows.
 * Entry: the row with up to three numbers. Exit: 0.
 */
s32 RowChoose(u8 *row)
{
    if (script_choice != 0) {
        script_row = row[script_choice];
    } else {
        script_row++;
    }
    return 0;
}

/*
 * @routine snobo 800A6898 RowDropEvent
 * WHAT IT DOES: Script row: waits no longer for a thing.
 * HOW: Clears only the mark that the thing is waited for. Its row to go to stays in the table, but is not looked at
 *      any more.
 * Entry: the row with the thing's number. Exit: 0.
 */
s32 RowDropEvent(u8 *row)
{
    script_waits[row[1]] = 0;
    script_row++;
    return 0;
}

/*
 * @routine snobo 800A68C8 RowSignal
 * WHAT IT DOES: Script row: sets the count script_signal, by which the rider's step knows what to do.
 * HOW: The count is the row's second byte. Pushing off takes one from it in each frame; other steps only ask whether
 *      it is 0.
 * Entry: the row with the count. Exit: 0.
 */
s32 RowSignal(u8 *row)
{
    u8 count;

    count = row[1];
    script_row++;
    script_signal = count;
    return 0;
}

/*
 * @routine snobo 800A68F0 RowSound
 * WHAT IT DOES: Script row: plays a sound.
 * HOW: The third byte picks one of eight sounds from a table. The sound driver gets it with command 39 and up, one
 *      for each channel, and the fourth byte as the side, where 64 is the middle. The channel's volume is not set.
 * Entry: the row with the channel, the sound and where it comes from. Exit: 0.
 */
s32 RowSound(u8 *row)
{
    sound_command.command = row[1] + 39;
    sound_command.values[0] = row[3];
    sound_command.values[1] = script_sound_values[row[2]];
    RunSoundCommand();
    script_row++;
    return 0;
}

/*
 * @routine snobo 800A6968 StartRiderPose
 * WHAT IT DOES: Begins the way from the present pose to another one.
 * HOW: A pose is 58 angles and an offset of three values. The present ones are kept, the new ones are copied from the
 *      tables.
 * Entry: a change of the pose's number, 0 for none; the frames; the kind of movement. Exit: nothing.
 */
void StartRiderPose(s32 change, s32 frames, s32 easing)
{
    if (change != 0) {
        pose_number += change;
        if (pose_number < 0) {
            pose_number = 116;
        }
        if (pose_number > 116) {
            pose_number = 0;
        }
    }
    CopyRiderPose((s32 *)pose_from, (s32 *)rider_pose);
    COPY_POSE(pose_to, rider_poses[pose_number]);
    pose_offset_from = pose_offset;
    pose_offset_to.vx = rider_pose_offsets[pose_number][0];
    pose_offset_to.vy = rider_pose_offsets[pose_number][1];
    pose_offset_to.vz = rider_pose_offsets[pose_number][2];
    pose_frames = frames;
    pose_frames_left = frames;
    pose_easing = pose_easings[easing];
}

/*
 * @routine snobo 800A6AF8 CopyRiderPose
 * WHAT IT DOES: Copies a pose.
 * HOW: The pose's 58 angles are copied two at a time, as 29 whole words.
 * Entry: where to, where from. Exit: nothing.
 */
inline void CopyRiderPose(s32 *to, s32 *from)
{
    s32 count;

    count = 29;
    while (--count != -1) {
        *to++ = *from++;
    }
}

/*
 * @routine snobo 800A6B20 BlendRiderPose
 * WHAT IT DOES: Goes a frame further on the way from one pose to the other.
 * HOW: The share of the way that is done goes through a function that makes the movement soft. Of the 58 angles only
 *      57 are worked out.
 * Entry: the two poses, the frames. Exit: the present pose and its offset.
 */
void BlendRiderPose(void)
{
    s16 *from;
    s16 *to;
    s16 *now;
    s32 amount;
    s32 count;

    if (pose_frames_left != 0) {
        pose_frames_left--;
        amount = pose_easing((pose_frames - pose_frames_left << 12) / pose_frames);
        if (amount < 0) {
            amount = 0;
        } else if (amount > 0x1000) {
            amount = 0x1000;
        }
        from = pose_from;
        to = pose_to;
        now = rider_pose;
        count = 57;
        while (--count != -1) {
            *now++ = *from + ((*to - *from) * amount >> 12);
            from++;
            to++;
        }
        from = (s16 *)&pose_offset_from;
        to = (s16 *)&pose_offset_to;
        now = (s16 *)&pose_offset;
        count = 3;
        while (--count != -1) {
            *now++ = *from + ((*to - *from) * amount >> 12);
            from++;
            to++;
        }
    }
}

/*
 * @routine snobo 800A6C78 EaseEvenly
 * WHAT IT DOES: An even movement from pose to pose.
 * HOW: Hands the number back as it came.
 * Entry: the share of the time, 0x1000 is all. Exit: the share of the way.
 */
s32 EaseEvenly(s32 amount)
{
    return amount;
}

/*
 * @routine snobo 800A6C80 EaseInOut
 * WHAT IT DOES: A movement that begins and ends slowly.
 * HOW: The sine from a quarter turn before 0 to a quarter turn behind it, raised and halved, so that it goes from 0
 *      to 0x1000.
 * Entry: the share of the time. Exit: the share of the way.
 */
s32 EaseInOut(s32 amount)
{
    amount >>= 2;
    return rsin(amount * 2 - 0x400) + 0x1000 >> 1;
}

/*
 * @routine snobo 800A6CB0 EaseIn
 * WHAT IT DOES: A movement that begins slowly.
 * HOW: 0x1000 less the cosine over the first quarter of a turn.
 * Entry: the share of the time. Exit: the share of the way.
 */
s32 EaseIn(s32 amount)
{
    amount >>= 2;
    return 0x1000 - rsin(amount + 0x400);
}

/*
 * @routine snobo 800A6CDC EaseOut
 * WHAT IT DOES: A movement that ends slowly.
 * HOW: The sine over the first quarter of a turn; it is taken half a turn further on, with the sign changed.
 * Entry: the share of the time. Exit: the share of the way.
 */
s32 EaseOut(s32 amount)
{
    amount >>= 2;
    return -rsin(amount + 0x800);
}
