/* Hiring a unit: the ring of the kinds that can be hired, and the unit that is bought from it. */
#include "fort_play.h"

#define MOST_WHEEL_KINDS 11
#define WHEEL_RADIUS 140
#define WHEEL_TURN 48
#define KIND_NOT_FOR_HIRE 9

#define SET_SCALE(unit, size) (unit)->scale.vx = (unit)->scale.vy = (unit)->scale.vz = (size)

/* 1 when the money is not enough for a kind. */
extern __inline__ s16 IsFortKindTooDear(s16 kind)
{
    u16 *data;
    FortKindData *values;

    data = (u16 *)FORT_DATA;
    values = (FortKindData *)(FORT_DATA + *data);
    values += kind;
    if (values->price > fort_money) {
        return 1;
    }
    return 0;
}

/* Puts a unit at its place on the ring. */
extern __inline__ void PlaceOnHireWheel(FortUnit *unit, s16 number)
{
    SetFortWayFromAngle(-(hire_kind_angle * number) & 0xFFF, WHEEL_RADIUS);
    unit->place.vx = fort_step_x;
    unit->place.vy = 0;
    unit->place.vz = -fort_step_y;
}

/* Takes the units of the ring away and shows message 12 while the units are placed. */
extern __inline__ void CloseHireWheel(void)
{
    FortUnit *unit;
    s32 i;

    unit = &fort_units[FIRST_WHEEL_SLOT];
    for (i = 0; i < hire_kind_count; i++) {
        unit->flags = 0;
        unit++;
    }
    if (fort_phase == 1) {
        SetFortMessage(12);
    }
}

/* The number of the unit that stands in front when the ring is turned by an angle. */
extern __inline__ s16 GetHireChoice(s16 turn)
{
    s16 choice;
    s16 angle;

    angle = turn & 0xFFF;
    if (!angle) {
        choice = 0;
    } else {
        choice = angle / hire_kind_angle;
    }
    if (angle == hire_kind_count) {
        choice = 0;
    }
    return choice;
}

/*
 * @routine condor 800AD73C OpenHireWheel
 * WHAT IT DOES: Opens the ring of units that can be hired.
 * HOW: Two bits of the battle's settings choose one of four lists with 8, 9 or 10 kinds, which also gives the angle
 *      between two units of the ring. The first unit is made at the cursor, which tests the place, and moved to the
 *      ring afterwards. Kinds that are too dear are tinted blue. Three small pictures stand beside the ring.
 * Entry: nothing. Exit: 1 when the place cannot be used, else 0 and fort_state is the state of hiring.
 */
s16 OpenHireWheel(void)
{
    FortPlace place;
    u8 eight[MOST_WHEEL_KINDS] = {1, 2, 3, 4, 12, 13, 5, 7};
    u8 nineWithEight[MOST_WHEEL_KINDS] = {1, 2, 3, 4, 12, 13, 5, 7, 8};
    u8 nineWithSix[MOST_WHEEL_KINDS] = {1, 2, 3, 4, 12, 13, 5, 6, 7};
    u8 ten[MOST_WHEEL_KINDS] = {1, 2, 3, 4, 12, 13, 5, 6, 7, 8};
    u8 *list;
    FortUnit *unit;
    s16 i;
    s16 choice;
    s16 number;
    u16 slot;

    switch (fort_hire_choice & 3) {
    case 0:
        list = eight;
        hire_kind_count = 8;
        hire_kind_angle = 512;
        break;
    case 1:
        list = nineWithEight;
        hire_kind_count = 9;
        hire_kind_angle = 455;
        break;
    case 2:
        list = nineWithSix;
        hire_kind_count = 9;
        hire_kind_angle = 455;
        break;
    default:
        list = ten;
        hire_kind_count = 10;
        hire_kind_angle = 409;
        break;
    }
    for (i = 0; i < MOST_WHEEL_KINDS; i++) {
        hire_kinds[i] = *list++;
    }
    fort_paused = 1;
    StartFortDimming();
    hire_wheel_choice = 0;
    hire_wheel_angle = 0;
    hire_wheel_speed = 0;
    hire_unit_turn = hire_marker_turn = 0;
    hire_group = 0;
    hire_unread_turn.vx = 0;
    hire_unread_turn.vy = 0;
    hire_unread_turn.vz = 0;
    hire_unread_place.vx = 0;
    hire_unread_place.vy = 0;
    hire_unread_place.vz = fort_camera_distance * 2;
    hire_ring_turn.vx = 184;
    hire_ring_turn.vy = 0;
    hire_ring_turn.vz = 0;
    hire_ring_scale.vx = fort_camera_distance;
    hire_ring_scale.vy = fort_camera_distance;
    hire_ring_scale.vz = fort_camera_distance;
    number = 0;
    slot = FIRST_WHEEL_SLOT;
    unit = &fort_units[slot];
    new_fort_unit->kind = hire_kinds[hire_first_kind];
    new_fort_unit->route = 0;
    new_fort_unit->time = 0;
    place.x = fort_cursor.x;
    place.y = MAP_TOP - fort_cursor.y;
    place.z = -SKY_HEIGHT;
    i = CreateFortUnit(unit, new_fort_unit, slot | 0x80, &place);
    if (i == 1) {
        PlayFortSound(3, 4);
        unit->flags = 0;
        return 1;
    }
    PlayFortSound(1, 4);
    unit->stepX = unit->stepY = 0;
    unit->tilt.vx = unit->tilt.vz = 0;
    unit->pose = 0;
    fort_unit_too_dear = IsFortKindTooDear(new_fort_unit->kind);
    SetFortUnitModel(unit);
    fort_unit_too_dear = 0;
    hire_ring_place.x = unit->place.vx;
    hire_ring_place.y = unit->place.vy;
    hire_ring_place.z = unit->place.vz - 280;
    PlaceOnHireWheel(unit, number);
    number++;
    unit++;
    slot++;
    fort_state = FORT_HIRES;
    SetFortUnitTitle(new_fort_unit->kind, hired_fort_slot + 1);
    SetHireNumbers(new_fort_unit->kind);
    for (i = 1; i < hire_kind_count; i++) {
        choice = i + hire_first_kind;
        if (choice >= hire_kind_count) {
            choice -= hire_kind_count;
        }
        new_fort_unit->kind = hire_kinds[choice];
        CreateFortUnit(unit, new_fort_unit, slot, &place);
        unit->stepX = unit->stepY = 0;
        unit->tilt.vx = unit->tilt.vz = 0;
        unit->pose = 0;
        fort_unit_too_dear = IsFortKindTooDear(new_fort_unit->kind);
        SetFortUnitModel(unit);
        fort_unit_too_dear = 0;
        PlaceOnHireWheel(unit, number);
        number++;
        unit++;
        slot++;
    }
    slot = 66;
    unit = &fort_units[slot];
    new_fort_unit->kind = 17;
    CreateFortUnit(unit, new_fort_unit, slot, &place);
    unit->place.vx = 12;
    unit->place.vy = 24;
    unit->place.vz = -64;
    SET_SCALE(unit, fort_camera_distance / fort_model_divisor / 2);
    unit->stepX = unit->stepY = 0;
    unit->tilt.vx = unit->tilt.vz = 0;
    unit->pose = 0;
    slot = 65;
    unit = &fort_units[slot];
    new_fort_unit->kind = 18;
    CreateFortUnit(unit, new_fort_unit, slot, &place);
    unit->place.vx = 34;
    unit->place.vy = 24;
    unit->place.vz = -64;
    SET_SCALE(unit, fort_camera_distance / fort_model_divisor / 2);
    unit->stepX = unit->stepY = 0;
    unit->tilt.vx = unit->tilt.vz = 0;
    unit->pose = 0;
    slot = 64;
    unit = &fort_units[slot];
    new_fort_unit->kind = 19;
    CreateFortUnit(unit, new_fort_unit, slot, &place);
    unit->place.vx = 56;
    unit->place.vy = 24;
    unit->place.vz = -64;
    SET_SCALE(unit, fort_camera_distance / fort_model_divisor / 2);
    unit->stepX = unit->stepY = 0;
    unit->tilt.vx = unit->tilt.vz = 0;
    unit->pose = 0;
    fort_state = FORT_HIRES;
    return 0;
}

/*
 * @routine condor 800AE0D0 HireFortUnit
 * WHAT IT DOES: Puts a hired unit on the field and takes its price.
 * HOW: Takes the first free slot of the player's twenty. A unit that shoots is turned by the player next; for any other
 *      the battle goes on. Without a free slot the role is read from a record that was never set.
 * Entry: the kind. Exit: 1 when the place cannot be used, else 0; chosen_fort_unit is the new unit.
 */
s16 HireFortUnit(s16 kind)
{
    FortPlace place;
    FortUnit *unit;
    u16 slot;
    s16 result;

    slot = FindFreeFortUnit(0, 20);
    if (slot != NO_FREE_SLOT) {
        fort_state = FORT_AIMS_NEW_UNIT;
        hired_fort_slot = slot;
        unit = &fort_units[slot];
        new_fort_unit->kind = kind;
        new_fort_unit->route = 0;
        new_fort_unit->time = 0;
        place.x = fort_cursor.x;
        place.y = MAP_TOP - fort_cursor.y;
        place.z = SKY_HEIGHT;
        result = CreateFortUnit(unit, new_fort_unit, slot, &place);
        if (result == 1) {
            PlayFortSound(3, 4);
            unit->flags = 0;
            fort_state = FORT_RUNS;
            return 1;
        }
        PlayFortSound(1, 4);
        fort_money -= fort_price;
        unit->stepX = unit->stepY = 0;
        fort_ally_count++;
        NumberFortUnit(unit);
        chosen_fort_unit = slot;
        UpdateFortUnitHealth();
    }
    if (unit->role == 3 || unit->role == 4) {
        fort_state = FORT_AIMS_NEW_UNIT;
        fort_aim_range = unit->reach;
        hire_wheel_angle = 512;
        hire_wheel_choice = 0;
    } else {
        BrightenFort();
        fort_paused = 0;
        CloseHireWheel();
        fort_state = FORT_RUNS;
    }
    return 0;
}

/*
 * @routine condor 800AE384 RunHireWheel
 * WHAT IT DOES: Turns the ring of units that can be hired and hires the chosen one.
 * HOW: Left and right turn the ring. When they are let go it runs on until the next unit stands in front, and stops
 *      there exactly. The unit in front stands still while the others spin, and its name and values are shown. One
 *      button hires it when the money is enough, another closes the ring.
 * Entry: nothing. Exit: fort_state is 0 when the ring is closed, or 8 when a new unit is to be turned.
 */
void RunHireWheel(void)
{
    FortUnit *unit;
    s16 first;
    s16 choice;
    s16 before;
    s16 i;

    first = FIRST_WHEEL_SLOT;
    unit = &fort_units[first];
    hire_unit_turn += 32;
    hire_marker_turn += 16;
    for (i = 0; i < hire_kind_count; i++) {
        unit->tilt.vy = hire_unit_turn;
        unit++;
    }
    fort_units[66].tilt.vy = -hire_marker_turn;
    fort_units[65].tilt.vy = -hire_marker_turn;
    fort_units[64].tilt.vy = -hire_marker_turn;
    if (fort_buttons_held & 0x8000) {
        hire_wheel_speed = -WHEEL_TURN;
    }
    if (fort_buttons_held & 0x2000) {
        hire_wheel_speed = WHEEL_TURN;
    }
    if (hire_wheel_speed) {
        if (!(fort_buttons_held & 0xA000)) {
            if (hire_wheel_speed > 0) {
                i = hire_wheel_angle & 0xFFF;
                before = GetHireChoice(i);
                if (before == GetHireChoice(i + hire_wheel_speed)) {
                    hire_wheel_angle += hire_wheel_speed;
                    hire_ring_turn.vy += hire_wheel_speed;
                } else {
                    hire_wheel_speed = (before + 1) * hire_kind_angle - i;
                    hire_wheel_angle += hire_wheel_speed;
                    hire_ring_turn.vy += hire_wheel_speed;
                    hire_wheel_speed = 0;
                }
            } else {
                i = hire_wheel_angle & 0xFFF;
                before = GetHireChoice(i);
                if (before == GetHireChoice(i + hire_wheel_speed)) {
                    hire_wheel_angle += hire_wheel_speed;
                    hire_ring_turn.vy += hire_wheel_speed;
                } else {
                    if (before) {
                        i = -(i % hire_kind_angle);
                        hire_wheel_speed = i;
                        hire_wheel_angle += hire_wheel_speed;
                        hire_ring_turn.vy += hire_wheel_speed;
                    } else {
                        i = -i;
                        hire_wheel_angle = 0;
                        hire_ring_turn.vy = 0;
                    }
                    hire_wheel_speed = 0;
                }
            }
        } else {
            hire_wheel_angle += hire_wheel_speed;
            hire_ring_turn.vy += hire_wheel_speed;
        }
    }
    choice = (hire_wheel_angle & 0xFFF) / hire_kind_angle;
    if (choice == hire_kind_count) {
        choice = 0;
    }
    if (choice != hire_wheel_choice) {
        hire_wheel_choice = choice;
        PlayFortSound(1, 1);
        choice += hire_first_kind;
        if (choice >= hire_kind_count) {
            choice -= hire_kind_count;
        }
        SetFortUnitTitle(hire_kinds[choice], hired_fort_slot + 1);
        SetHireNumbers(hire_kinds[choice]);
    }
    if (!(fort_buttons_held & 0xA000)) {
        fort_units[first + choice].tilt.vy = 0;
        switch (hire_kinds[choice]) {
        case 2:
        case 3:
        case 4:
            hire_group = hire_kinds[choice] - 1;
            break;
        default:
            hire_group = 0;
            break;
        }
    } else {
        hire_group = 0;
    }
    if (fort_buttons_pressed & 0x20) {
        if (hire_kinds[choice] != KIND_NOT_FOR_HIRE) {
            if (fort_money >= fort_price) {
                CloseHireWheel();
                HireFortUnit(hire_kinds[choice]);
                UpdateFortUnitCounts();
            } else {
                PlayFortSound(3, 4);
            }
        } else {
            PlayFortSound(3, 4);
        }
    }
    if (fort_buttons_pressed & 0x40) {
        PlayFortSound(4, 4);
        CloseHireWheel();
        BrightenFort();
        fort_paused = 0;
        fort_state = FORT_RUNS;
    }
}
