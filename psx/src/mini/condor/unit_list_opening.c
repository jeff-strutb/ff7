/* The opening of the list in which one of several units at the same place is chosen. */
#include "fort_play.h"

#define UNITS_IN_ROW 7
#define ENTRY_SIZE 32

/*
 * @routine condor 800A8D08 RunFortUnitList
 * WHAT IT DOES: Lays the units at one place out side by side and lets the player choose one.
 * HOW: Up to seven units stand in one row, more in rows of seven. The list is moved so that it stays in the view. Each
 *      unit keeps its place and turn and gets a step to its place in the list. Then the frames of the battle are run
 *      from here until the list is closed.
 * Entry: nothing; found_fort_units holds the units. Exit: fort_list_answer is 1 when a unit was chosen and 2 when not.
 */
void RunFortUnitList(void)
{
    FortListEntry *entry;
    FoundFortUnit *found;
    FortUnit *unit;
    s16 half;
    s16 x;
    s16 y;
    s16 left;
    s16 start;
    s16 top;
    s16 i;

    entry = fort_list;
    found = found_fort_units;
    fort_list_count = found_fort_unit_count;
    fort_list_choice = fort_list_answer = fort_list_closed = 0;
    if (fort_list_count > UNITS_IN_ROW) {
        half = 96;
        fort_list_width = 256;
        fort_list_height = (fort_list_count / UNITS_IN_ROW + 1) * ENTRY_SIZE + 16;
    } else {
        half = fort_list_count / 2 * ENTRY_SIZE;
        fort_list_width = fort_list_count * ENTRY_SIZE + 32;
        if (!(fort_list_count & 1)) {
            half -= 16;
            fort_list_width -= 16;
        }
        fort_list_height = 48;
    }
    if (fort_cursor_mode != CURSOR_AIMS) {
        x = fort_cursor.x;
        y = fort_cursor.y;
    } else {
        x = fort_target.x;
        y = fort_target.y;
    }
    if (x - fort_view_x - half <= 64) {
        x = half + fort_view_x + 64;
    } else if (x + fort_list_width - fort_view_x - half >= 272) {
        x = half + (fort_view_x + 320 - fort_list_width) - 8;
    }
    left = x - 256 - half;
    start = left;
    top = y - 496;
    fort_list_x = x - half - 16;
    fort_list_y = y - 16;
    for (i = 0; i < fort_list_count; i++) {
        unit = found->unit;
        if (unit - fort_units == chosen_fort_unit) {
            fort_list_choice = i;
        }
        entry->x = entry->homeX = unit->place.vx;
        entry->y = entry->homeY = unit->place.vy;
        entry->z = entry->homeZ = unit->place.vz;
        entry->unit = found->unit;
        entry->slot = unit - fort_units;
        entry->homeTurn = unit->tilt.vy;
        entry->homeHeading = unit->heading;
        SetFortStep(unit->x, unit->y, left + 256, top + 512);
        entry->stepX = fort_step_x;
        entry->stepY = fort_step_y;
        entry->restX = entry->restY = 0;
        entry->targetX = left;
        entry->targetY = top;
        unit->place.vz = fort_camera_distance - 80;
        unit->tilt.vy = 0;
        left += ENTRY_SIZE;
        if (i == UNITS_IN_ROW - 1 || i == UNITS_IN_ROW * 2 - 1) {
            left = start;
            top += ENTRY_SIZE;
        }
        entry++;
        found++;
    }
    fort_state = FORT_SHOWS_LIST;
    fort_paused = 1;
    StartFortDimming();
    fort_unit_before_list = chosen_fort_unit;
    entry = &fort_list[fort_list_choice];
    chosen_fort_unit = entry->unit - fort_units;
    SetFortUnitTitle(fort_units[chosen_fort_unit].kind, chosen_fort_unit);
    UpdateFortUnitHealth();
    while (!fort_list_closed) {
        ControlFortBattle(&fort_camera, &fort_view);
        BeginFortFrame();
        UpdateFortUnitList();
        AnimateFortUnits();
        DrawFortPanels();
    }
}
