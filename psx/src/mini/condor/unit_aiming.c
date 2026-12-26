/* Turning a unit that shoots, when it was just placed or by an order. */
#include "fort_play.h"

#define AIM_STEP 32
#define AIM_WIDTH 1024
#define AIM_MIDDLE 512

/* Left and right turn a unit within a quarter of the circle. */
extern __inline__ void TurnFortUnit(FortUnit *unit)
{
    s16 turn;

    if (fort_buttons_held & 0x8000) {
        hire_wheel_angle -= AIM_STEP;
        if (hire_wheel_angle < 0) {
            hire_wheel_angle = 0;
        }
    }
    if (fort_buttons_held & 0x2000) {
        hire_wheel_angle += AIM_STEP;
        if (hire_wheel_angle > AIM_WIDTH) {
            hire_wheel_angle = AIM_WIDTH;
        }
    }
    turn = hire_wheel_angle - AIM_MIDDLE;
    unit->heading = turn;
    unit->turnY = turn;
    fort_aim_angle = turn;
}

/*
 * @routine condor 800AEB90 AimNewFortUnit
 * WHAT IT DOES: Lets the player turn a unit that was just placed, or take it back.
 * HOW: Left and right turn it. One button keeps it; the other gives the money back, frees its slot and takes its number
 *      back.
 * Entry: nothing. Exit: fort_state is 0 when it is done.
 */
void AimNewFortUnit(void)
{
    FortUnit *unit;
    s16 number;

    unit = &fort_units[chosen_fort_unit];
    TurnFortUnit(unit);
    if (fort_buttons_pressed & 0x20) {
        PlayFortSound(1, 4);
        BrightenFort();
        fort_state = FORT_RUNS;
        fort_paused = 0;
    }
    if (fort_buttons_pressed & 0x40) {
        PlayFortSound(4, 4);
        BrightenFort();
        fort_state = FORT_RUNS;
        fort_paused = 0;
        fort_money += fort_price;
        fort_units[chosen_fort_unit].flags = 0;
        fort_ally_count--;
        number = next_fort_unit_numbers[unit->kind];
        number--;
        if (!number) {
            number = 99;
        }
        next_fort_unit_numbers[unit->kind] = number;
        UpdateFortUnitCounts();
    }
}

/*
 * @routine condor 800AEDE0 AimFortUnit
 * WHAT IT DOES: Lets the player turn a unit that shoots, after the order for it.
 * HOW: Left and right turn it. One button keeps the turn, the other brings the old one back. Both close the menu.
 * Entry: nothing. Exit: fort_state is 0 when it is done.
 */
void AimFortUnit(void)
{
    FortUnit *unit;

    unit = &fort_units[chosen_fort_unit];
    TurnFortUnit(unit);
    if (fort_buttons_pressed & 0x20) {
        PlayFortSound(1, 4);
        BrightenFort();
        fort_state = FORT_RUNS;
        fort_paused = 0;
        unit->reach = fort_aim_range;
        CloseFortOrders();
    }
    if (fort_buttons_pressed & 0x40) {
        PlayFortSound(4, 4);
        BrightenFort();
        fort_state = FORT_RUNS;
        fort_paused = 0;
        unit->heading = fort_aim_before;
        unit->turnY = fort_aim_before;
        CloseFortOrders();
    }
}
