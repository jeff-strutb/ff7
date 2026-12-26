/* The orders of the player to his units. */
#include "fort_play.h"

/* What a unit has been told to do, fort_order: the lines of the menu that need a target. */
enum {
    ORDER_FIGHTS = 0,
    ORDER_FIGHTS_TOO = 1,
    ORDER_HELPS = 2,
    ORDER_WALKS = 3,
    ORDER_STAYS = 4,
    ORDER_5 = 5,
    ORDER_6 = 6
};

/*
 * @routine condor 800AD02C ChooseFortOrder
 * WHAT IT DOES: Does what the chosen line of the menu of orders says.
 * HOW: 0 stops the unit unless a bit of its forbids it, 2 dismisses it, 3 lets the player choose a target, 5 lets him
 *      turn it. 1, 4 and all others only close the menu.
 * Entry: nothing; fort_order_line is the line. Exit: the menu is closed, or the state for the target or the turning is set.
 */
void ChooseFortOrder(void)
{
    FortUnit *unit;
    u8 order;

    if (!fort_order_count) {
        fort_order_first = 7;
    }
    order = fort_order_first;
    if (fort_order_line == 1) {
        order = fort_order_second;
    }
    if (fort_order_line == 2) {
        order = fort_order_third;
    }
    unit = &fort_units[chosen_fort_unit];
    switch (order) {
    case 0:
        if (!(unit->routePoint & 0x80)) {
            unit->task = 10;
            unit->heading = 0;
            unit->targetX = unit->targetY = 0;
            unit->stepX = unit->stepY = 0;
            CloseFortOrders();
        } else {
            PlayFortSound(3, 4);
        }
        break;
    case 1:
        CloseFortOrders();
        break;
    case 2:
        DismissFortUnit();
        CloseFortOrders();
        break;
    case 3:
        fort_cursor_mode = CURSOR_AIMS;
        fort_target.x = fort_cursor.x;
        fort_target.y = fort_cursor.y;
        fort_order = ORDER_WALKS;
        break;
    case 4:
        CloseFortOrders();
        break;
    case 5:
        fort_aim_before = fort_units[chosen_fort_unit].turnY;
        hire_wheel_choice = 0;
        hire_wheel_angle = fort_aim_before + 512 & 0xFFF;
        fort_aim_range = unit->reach;
        fort_state = FORT_AIMS_UNIT;
        break;
    default:
        CloseFortOrders();
        break;
    }
}

/*
 * @routine condor 800AD288 GiveFortOrder
 * WHAT IT DOES: Gives the chosen unit the order whose target was chosen.
 * HOW: Only the third order has a target.
 * Entry: nothing. Exit: nothing.
 */
void GiveFortOrder(void)
{
    u8 order;

    if (!fort_order_count) {
        fort_order_first = 7;
    }
    order = fort_order_first;
    if (fort_order_line == 1) {
        order = fort_order_second;
    }
    if (fort_order_line == 2) {
        order = fort_order_third;
    }
    switch (order) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        CarryOutFortOrder(chosen_fort_unit);
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        break;
    }
}

/*
 * @routine condor 800AD32C SendFortUnitToTarget
 * WHAT IT DOES: Sends a unit on its way to the target cursor.
 * HOW: Copies the cursor's place as the target, has the step from the unit to it worked out, and turns the unit the
 *      way the step goes. The step's third part is 0.
 * Entry: the unit. Exit: the unit's target, step and turn.
 */
void SendFortUnitToTarget(FortUnit *unit)
{
    unit->stepX = 0;
    unit->stepY = 0;
    unit->stepZ = 0;
    unit->targetX = fort_target.x;
    unit->targetY = fort_target.y;
    SetFortStep(unit->x, unit->y, unit->targetX, unit->targetY);
    unit->stepX = fort_step_x;
    unit->stepY = fort_step_y;
    unit->heading = GetFortStepAngle((FortStep *)&unit->stepX);
    unit->swing = 0;
}

/*
 * @routine condor 800AD578 CarryOutFortOrder
 * WHAT IT DOES: Carries out the order that was aimed.
 * HOW: Fighting and healing need one unit: with several at the target the list is opened first, and nothing happens when
 *      the player leaves it. Walking ends a fight. The order to stay takes the target away.
 * Entry: the unit's slot; fort_order is the order. Exit: the unit's new behaviour; fort_list_answer is 2 when it was given up.
 */
void CarryOutFortOrder(s32 slot)
{
    FortUnit *unit;

    unit = &fort_units[slot];
    unit->lastOrder = fort_order;
    fort_list_answer = 0;
    switch (fort_order) {
    case ORDER_FIGHTS:
    case ORDER_FIGHTS_TOO:
        FindFortUnitsAt(&fort_target);
        if (found_fort_unit_count >= 2) {
            RunFortUnitList();
        }
        if (fort_list_answer != 2) {
            unit->task = 3;
            unit->actionFlags = 3;
            unit->targetSlot = fort_target_unit;
            SendFortUnitToTarget(unit);
        }
        break;
    case ORDER_HELPS:
        FindFortUnitsAt(&fort_target);
        if (found_fort_unit_count >= 2) {
            RunFortUnitList();
        }
        if (fort_list_answer != 2) {
            unit->task = 5;
            unit->actionFlags = 5;
            unit->targetSlot = fort_target_unit;
            SendFortUnitToTarget(unit);
        }
        break;
    case ORDER_WALKS:
        unit->task = 1;
        unit->actionFlags = 1;
        unit->targetSlot = fort_target_unit;
        SendFortUnitToTarget(unit);
        unit->flags &= 0xD3;
        unit->opponent = NO_UNIT;
        unit->hitStep = 0;
        unit->hitValue = 0;
        unit->clearedWithHit = 0;
        unit->targetSlot = NO_UNIT;
        break;
    case ORDER_STAYS:
        unit->task = 0;
        unit->actionFlags = 0;
        unit->targetX = 0;
        unit->targetY = 0;
        unit->targetSlot = NO_UNIT;
        break;
    case ORDER_5:
        unit->task = 6;
        unit->actionFlags = 9;
        SendFortUnitToTarget(unit);
        unit->targetSlot = NO_UNIT;
        break;
    case ORDER_6:
        unit->task = 7;
        unit->actionFlags = 17;
        SendFortUnitToTarget(unit);
        unit->targetSlot = NO_UNIT;
        break;
    }
}

/*
 * @routine condor 800AF02C DismissFortUnit
 * WHAT IT DOES: Dismisses the chosen unit.
 * HOW: It fades like a fallen one and is no longer counted.
 * Entry: nothing. Exit: nothing.
 */
void DismissFortUnit(void)
{
    fort_units[chosen_fort_unit].fadeTime = 255;
    fort_ally_count--;
    UpdateFortUnitCounts();
}
