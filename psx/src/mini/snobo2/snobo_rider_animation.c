/* The same code as mini/snobo/rider_animation.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
extern u8 script_loop_rows[4];
extern u8 script_loop_counts[4];
extern s16 saucer_script_loop_depth;
extern s16 saucer_script_row;
s32 ScriptRiderLoop(u8 *row);
s32 ScriptRiderLoopEnd(u8 *row);
extern u8 saucer_script_waits[4];
extern u8 saucer_script_events[4];
extern u8 saucer_script_event_rows[4];
s32 ScriptRiderAwaitEvent(u8 *row);
extern u16 script_buttons[8];
extern s32 saucer_buttons_held;
s32 ScriptRiderAwaitButton(u8 *row);
extern u8 saucer_script_choice;
s32 ScriptRiderChoose(u8 *row);
s32 ScriptRiderForgetEvent(u8 *row);
extern u8 saucer_script_signal;
s32 ScriptRiderSetSignal(u8 *row);
typedef struct {
    s16 command;
    s32 values[8];
} SoundCommand;
extern SoundCommand sound_command;
extern u16 script_sound_values[8];
extern s32 RunSoundCommand(void);
s32 RowSound(u8 *row);
extern s32 rsin(s32 angle);
s32 EaseInOut(s32 amount);
s32 EaseIn(s32 amount);
s32 EaseOut(s32 amount);

/*
 * @routine snobo2 800A79E0 ScriptRiderLoop
 * WHAT IT DOES: Script row: begins a loop. Up to three may lie in one another.
 * HOW: The count of open loops goes up by one. The row behind this one and the row's count are kept at that place of
 *      two small tables. With three loops open nothing changes, and the script stays at this row.
 * Entry: the row with the count. Exit: 0 to go on, 1 when there are too many.
 */
s32 ScriptRiderLoop(u8 *row)
{
    if (saucer_script_loop_depth >= 3) {
        return 1;
    }
    saucer_script_loop_depth++;
    script_loop_rows[saucer_script_loop_depth] = saucer_script_row + 1;
    script_loop_counts[saucer_script_loop_depth] = row[1];
    saucer_script_row++;
    return 0;
}

/*
 * @routine snobo2 800A7A70 ScriptRiderLoopEnd
 * WHAT IT DOES: Script row: the end of a loop.
 * HOW: While the count of the innermost loop is above 0, it gets one less and the script goes back to the loop's
 *      first row. At 0 the loop is closed. So its rows run once more than the count says.
 * Entry: the row. Exit: 0 to go on, 1 when there is no loop.
 */
s32 ScriptRiderLoopEnd(u8 *row)
{
    if (saucer_script_loop_depth <= 0) {
        return 1;
    }
    if (script_loop_counts[saucer_script_loop_depth] != 0) {
        script_loop_counts[saucer_script_loop_depth]--;
        saucer_script_row = script_loop_rows[saucer_script_loop_depth];
    } else {
        saucer_script_loop_depth--;
        saucer_script_row++;
    }
    return 0;
}

/*
 * @routine snobo2 800A7B10 ScriptRiderAwaitEvent
 * WHAT IT DOES: Script row: waits for one of four things to happen, while the script goes on.
 * HOW: Marks the thing as one that is waited for, forgets that it happened before, and keeps the row to go to. The
 *      marks are looked at in every frame before the rows are.
 * Entry: the row with the thing's number and the row to go to. Exit: 0.
 */
s32 ScriptRiderAwaitEvent(u8 *row)
{
    saucer_script_waits[row[1]] = 1;
    saucer_script_events[row[1]] = 0;
    saucer_script_event_rows[row[1]] = row[2];
    saucer_script_row++;
    return 0;
}

/*
 * @routine snobo2 800A7BCC ScriptRiderAwaitButton
 * WHAT IT DOES: Script row: waits for a button to be held, or to be let go.
 * HOW: The second byte picks one of eight buttons from a table. When the third byte is not 0 the buttons are turned
 *      over first, so that one let go counts. Until it is so the same row is run again in every frame.
 * Entry: the row with the button and 0 for held. Exit: 0 when it is so, 1 when not.
 */
s32 ScriptRiderAwaitButton(u8 *row)
{
    u16 buttons;

    buttons = saucer_buttons_held;
    if (row[2] != 0) {
        buttons = ~buttons;
    }
    if (buttons & script_buttons[row[1]]) {
        saucer_script_row++;
        return 0;
    }
    return 1;
}

/*
 * @routine snobo2 800A7C34 ScriptRiderChoose
 * WHAT IT DOES: Script row: goes to the row that the choice saucer_script_choice names, or to the next one when it is 0.
 * HOW: The choice is made by the rider's step or by the fall before it. Values of 1 to 3 pick one of the three bytes
 *      behind the row's kind, which are the numbers of rows.
 * Entry: the row with up to three numbers. Exit: 0.
 */
s32 ScriptRiderChoose(u8 *row)
{
    if (saucer_script_choice != 0) {
        saucer_script_row = row[saucer_script_choice];
    } else {
        saucer_script_row++;
    }
    return 0;
}

/*
 * @routine snobo2 800A7C78 ScriptRiderForgetEvent
 * WHAT IT DOES: Script row: waits no longer for a thing.
 * HOW: Clears only the mark that the thing is waited for. Its row to go to stays in the table, but is not looked at
 *      any more.
 * Entry: the row with the thing's number. Exit: 0.
 */
s32 ScriptRiderForgetEvent(u8 *row)
{
    saucer_script_waits[row[1]] = 0;
    saucer_script_row++;
    return 0;
}

/*
 * @routine snobo2 800A7CA8 ScriptRiderSetSignal
 * WHAT IT DOES: Script row: sets the count saucer_script_signal, by which the rider's step knows what to do.
 * HOW: The count is the row's second byte. Pushing off takes one from it in each frame; other steps only ask whether
 *      it is 0.
 * Entry: the row with the count. Exit: 0.
 */
s32 ScriptRiderSetSignal(u8 *row)
{
    u8 count;

    count = row[1];
    saucer_script_row++;
    saucer_script_signal = count;
    return 0;
}

/*
 * @routine snobo2 800A7CD0 RowSound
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
    saucer_script_row++;
    return 0;
}

/*
 * @routine snobo2 800A8040 EaseInOut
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
 * @routine snobo2 800A8070 EaseIn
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
 * @routine snobo2 800A809C EaseOut
 * WHAT IT DOES: A movement that ends slowly.
 * HOW: The sine over the first quarter of a turn; it is taken half a turn further on, with the sign changed.
 * Entry: the share of the time. Exit: the share of the way.
 */
s32 EaseOut(s32 amount)
{
    amount >>= 2;
    return -rsin(amount + 0x800);
}
