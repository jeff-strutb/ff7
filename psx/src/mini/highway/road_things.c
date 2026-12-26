/* The things that stand beside the road of the motorcycle chase: the ten rows that give out what stands where. */
#include "ff7.h"
#include "highway.h"
#include "chase_more.h"

/*
 * @routine highway 800AB12C SetUpThingRows
 * WHAT IT DOES: sets up the ten rows of things for the start of the chase.
 * HOW: the story and the arcade have files of their own. The first one holds the patterns: their number, the number of
 *      steps of each, and where each begins. The other ten are the rows' lists.
 * Entry: chase_in_arcade = the kind of chase. Exit: thing_patterns, thing_row_lists, thing_pattern_steps; every row takes its first thing next.
 */
void SetUpThingRows(void)
{
    s32 i;
    s32 starts;

    if (chase_in_arcade == 0) {
        thing_patterns = thing_files[0];
        thing_row_lists[0] = (Thing *)thing_files[1];
        thing_row_lists[1] = (Thing *)thing_files[2];
        thing_row_lists[2] = (Thing *)thing_files[3];
        thing_row_lists[3] = (Thing *)thing_files[4];
        thing_row_lists[4] = (Thing *)thing_files[5];
        thing_row_lists[5] = (Thing *)thing_files[6];
        thing_row_lists[6] = (Thing *)thing_files[7];
        thing_row_lists[7] = (Thing *)thing_files[8];
        thing_row_lists[8] = (Thing *)thing_files[9];
        thing_row_lists[9] = (Thing *)thing_files[10];
    } else {
        thing_patterns = thing_files[14];
        thing_row_lists[0] = (Thing *)thing_files[15];
        thing_row_lists[1] = (Thing *)thing_files[16];
        thing_row_lists[2] = (Thing *)thing_files[17];
        thing_row_lists[3] = (Thing *)thing_files[18];
        thing_row_lists[4] = (Thing *)thing_files[19];
        thing_row_lists[5] = (Thing *)thing_files[20];
        thing_row_lists[6] = (Thing *)thing_files[21];
        thing_row_lists[7] = (Thing *)thing_files[22];
        thing_row_lists[8] = (Thing *)thing_files[23];
        thing_row_lists[9] = (Thing *)thing_files[24];
    }
    thing_pattern_count = thing_patterns[0];
    starts = thing_pattern_count + 1;
    for (i = 0; i < thing_pattern_count; i++) {
        if (chase_in_arcade == 0) {
            thing_pattern_steps[i] = (ThingStep *)(thing_patterns[starts] + thing_files[0] + (thing_patterns[starts + 1] << 8));
        }
        if (chase_in_arcade == 1) {
            thing_pattern_steps[i] = (ThingStep *)(thing_patterns[starts] + thing_files[14] + (thing_patterns[starts + 1] << 8));
        }
        starts += 2;
    }
    for (i = 0; i < 10; i++) {
        thing_row_next_lines[i] = 0;
        thing_row_line_due[i] = 1;
    }
}

/*
 * @routine highway 800AB348 StepThingRow
 * WHAT IT DOES: gives out what a row of things puts beside the next piece of road.
 * HOW: a line of the row's list names a pattern and how often it is repeated. The pattern gives a kind for each piece
 *      of road. When it has been repeated often enough the row takes its next line.
 * Entry: row = the row, 0 to 9. Exit: the kind of thing, its side, how far down it stands, its flags and its turn.
 */
void StepThingRow(u8 row, u8 *kind, s16 *side, s16 *drop, s16 *flags, s16 *turn)
{
    u8 stepKind;
    u8 unused1;
    u8 unused2;
    Thing *thing;
    u8 steps;

    if (thing_row_line_due[row]) {
        thing = &thing_row_lists[row][thing_row_next_lines[row]];
        last_thing_line = thing;
        thing_row_next_lines[row]++;
        thing_row_patterns[row] = thing->pattern;
        thing_row_repeats[row] = thing->times;
        thing_row_sides[row] = thing->side;
        thing_row_drops[row] = thing->drop;
        thing_row_flags[row] = thing->flags;
        thing_row_turns[row] = thing->turn;
        steps = thing_patterns[thing->pattern + 1];
        thing_row_steps[row] = 0;
        thing_row_line_due[row] = 0;
        thing_row_lengths[row] = steps;
    }
    ReadThingStep(thing_row_patterns[row], thing_row_steps[row], &stepKind, &unused1, &unused2);
    thing_row_steps[row]++;
    if (thing_row_steps[row] == thing_row_lengths[row]) {
        thing_row_steps[row] = 0;
        if (--thing_row_repeats[row] == 0) {
            thing_row_line_due[row] = 1;
        }
    }
    *kind = stepKind;
    *side = thing_row_sides[row];
    *drop = thing_row_drops[row];
    *flags = thing_row_flags[row];
    *turn = thing_row_turns[row];
}

/*
 * @routine highway 800AB634 ReadThingStep
 * WHAT IT DOES: reads a step of a pattern of things.
 * HOW: a step has three bytes; the last is not read, though the caller gives a place for it.
 * Entry: pattern and step. Exit: the kind of thing and the second byte.
 */
void ReadThingStep(u8 pattern, u8 step, u8 *kind, u8 *second, u8 *unused)
{
    ThingStep *place;

    place = &thing_pattern_steps[pattern][step];
    *kind = place->kind;
    *second = place->extra;
}
