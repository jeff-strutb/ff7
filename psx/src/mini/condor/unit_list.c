/* The list of units that are laid out side by side, so that one of several at the same place can be chosen. */
#include "condor.h"
#include "condor_inline.h"

/* Moves a unit eight steps to its place. The steps are 256ths of a pixel; the rests are kept in a byte each. */
extern __inline__ void MoveFortListEntry(FortListEntry *entry)
{
    u16 i;
    u16 step;

    for (i = 0; i < 8; i++) {
        if (entry->x == entry->targetX) {
            entry->stepX = 0;
        } else {
            step = entry->restX;
            step += entry->stepX;
            entry->restX = step;
            step = step >> 8;
            if (step) {
                if (step >= 128) {
                    step |= 0xFF00;
                }
                entry->x += step;
            }
        }
        if (entry->y == entry->targetY) {
            entry->stepY = 0;
        } else {
            step = entry->restY;
            step += entry->stepY;
            entry->restY = step;
            step = step >> 8;
            if (step) {
                if (step >= 128) {
                    step |= 0xFF00;
                }
                entry->y += step;
            }
        }
    }
}

/*
 * @routine condor 800A5258 UpdateFortUnitList
 * WHAT IT DOES: Runs the list of units.
 * HOW: Three parts. The units walk to their places in the list. Then the buttons for left and right go through it, and
 *      one of the two others chooses the unit or gives up. At last the units walk home, get their places back exactly,
 *      and the game goes on with the unit that was chosen.
 * Entry: nothing; fort_paused is the part. Exit: chosen_fort_unit is the chosen unit, fort_list_answer is 1 when one was taken.
 */
s32 UpdateFortUnitList(void)
{
    s16 moving;
    s16 i;
    FortListEntry *entry;
    FortUnit *unit;

    switch (fort_paused) {
    case 1:
        entry = fort_list;
        moving = fort_list_count;
        for (i = 0; i < fort_list_count; i++) {
            if (!(entry->stepX | entry->stepY)) {
                moving--;
            } else {
                MoveFortListEntry(entry);
                unit = entry->unit;
                unit->place.vx = entry->x;
                unit->place.vy = entry->y;
            }
            entry++;
        }
        if (!moving) {
            fort_paused = 2;
        }
        break;
    case 2:
        if (fort_buttons_repeated & 0x2000) {
            PlayFortSound(1, 4);
            fort_list_choice++;
            if (fort_list_choice >= fort_list_count) {
                fort_list_choice = 0;
            }
            chosen_fort_unit = fort_list[fort_list_choice].unit - fort_units;
            SetFortUnitTitle(fort_units[chosen_fort_unit].kind, chosen_fort_unit);
            UpdateFortUnitHealth();
        }
        if (fort_buttons_repeated & 0x8000) {
            PlayFortSound(1, 4);
            fort_list_choice--;
            if (fort_list_choice < 0) {
                fort_list_choice = fort_list_count - 1;
            }
            chosen_fort_unit = fort_list[fort_list_choice].unit - fort_units;
            SetFortUnitTitle(fort_units[chosen_fort_unit].kind, chosen_fort_unit);
            UpdateFortUnitHealth();
        }
        if (fort_buttons_pressed & 0x60) {
            if (fort_buttons_pressed & 0x20) {
                fort_list_answer = 1;
                PlayFortSound(1, 4);
            } else {
                fort_list_answer = 2;
                PlayFortSound(4, 4);
            }
            entry = fort_list;
            for (i = 0; i < fort_list_count; i++) {
                unit = entry->unit;
                SetFortStep(unit->place.vx, unit->place.vy, entry->homeX, entry->homeY);
                entry->stepX = fort_step_x;
                entry->stepY = fort_step_y;
                entry->restX = entry->restY = 0;
                entry->targetX = entry->homeX;
                entry->targetY = entry->homeY;
                entry->targetZ = entry->homeZ;
                unit->place.vz = entry->homeZ;
                entry++;
            }
            fort_paused = 3;
        } else {
            entry = fort_list;
            for (i = 0; i < fort_list_count; i++) {
                unit = entry->unit;
                entry++;
            }
        }
        break;
    case 3:
        entry = fort_list;
        moving = fort_list_count;
        for (i = 0; i < fort_list_count; i++) {
            if (!(entry->stepX | entry->stepY)) {
                moving--;
            } else {
                MoveFortListEntry(entry);
                unit = entry->unit;
                unit->place.vx = entry->x;
                unit->place.vy = entry->y;
            }
            entry++;
        }
        if (!moving) {
            entry = fort_list;
            for (i = 0; i < fort_list_count; i++) {
                unit = entry->unit;
                unit->place.vx = entry->homeX;
                unit->place.vy = entry->homeY;
                unit->place.vz = entry->homeZ;
                unit->tilt.vy = entry->homeTurn;
                unit->heading = entry->homeHeading;
                entry++;
            }
            if (fort_list_answer == 1) {
                chosen_fort_unit = fort_list[fort_list_choice].slot;
            } else {
                chosen_fort_unit = fort_unit_before_list;
            }
            SetFortUnitTitle(fort_units[chosen_fort_unit].kind, chosen_fort_unit);
            UpdateFortUnitHealth();
            fort_state = FORT_RUNS;
            fort_paused = 0;
            if (fort_cursor_mode == 1) {
                if (fort_list_answer == 1) {
                    if (fort_units[chosen_fort_unit].kind < FIRST_ENEMY_KIND) {
                        OpenFortOrders();
                    } else {
                        BrightenFort();
                    }
                } else {
                    BrightenFort();
                }
            }
            if (fort_cursor_mode == 3) {
                if (fort_list_answer == 1) {
                    fort_target_unit = chosen_fort_unit;
                }
                chosen_fort_unit = fort_unit_before_list;
            }
            fort_list_closed++;
        }
        break;
    }
}
