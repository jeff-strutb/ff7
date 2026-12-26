/* Making a unit: its place on the ground, its values from the data file, its first way and its animation. */
#include "fort_play.h"

#define FIELD_SLOTS 40
#define FIRST_ENEMY_SLOT 20
#define END_OF_LIST 255
#define FRAMES_PER_SECOND 60

/* Words of a script of poses that are no poses. */
#define POSES_END 0xFFFF
#define POSES_AGAIN 0xFFFE

/*
 * @routine condor 800AC1A8 TakeNextFortRoutePoint
 * WHAT IT DOES: Gives a unit its next way.
 * HOW: An own unit gets none and turns up the map. An enemy takes the next point of its route from the data file: the
 *      high byte of its counter is the route and the low one the point. A point is two bytes in steps of 16, upwards.
 *      At the end of the route the enemy stops.
 * Entry: the unit. Exit: the unit's target, step and turn.
 */
void TakeNextFortRoutePoint(FortUnit *unit)
{
    u16 *data;
    u16 point;

    unit->restX = 0;
    unit->restY = 0;
    unit->stepX = 0;
    unit->stepY = 0;
    unit->stepZ = 0;
    if (unit->kind < FIRST_ENEMY_KIND) {
        unit->stepY = 256;
        unit->targetX = 0;
        unit->targetY = 0;
        unit->routePoint = 0;
        unit->heading = GetFortStepAngle((FortStep *)&unit->stepX);
    } else {
        data = (u16 *)(FORT_DATA + 4);
        data = (u16 *)(FORT_DATA + *data);
        data += unit->routePoint >> 8;
        data = (u16 *)(FORT_DATA + *data);
        data += unit->routePoint & 0xFF;
        point = *data;
        if ((point & 0xFF) != END_OF_LIST) {
            unit->routePoint++;
            unit->targetX = (point & 0xFF) * 16;
            unit->targetY = MAP_TOP - (point >> 8) * 16;
            SetFortStep(unit->x, unit->y, unit->targetX, unit->targetY);
            unit->stepX = fort_step_x;
            unit->stepY = fort_step_y;
            unit->heading = GetFortStepAngle((FortStep *)&unit->stepX);
        } else {
            unit->actionFlags &= 0xFE;
            unit->heading = 2048;
        }
    }
    unit->swing = 0;
    unit->turnY = 0;
}

/* Takes the next word of a unit's script: the pose in the low byte and its time in the high one. Bit 7 keeps the model
 * as it is. */
extern __inline__ u16 TakeFortPose(FortUnit *unit)
{
    u16 *data;
    s16 pose;
    u16 word;

    word = unit->poseScript + unit->poseOffset;
    data = (u16 *)(FORT_DATA + word);
    word = *data;
    if (word == POSES_END) {
        unit->poseTime = 255;
        SetFortUnitModel(unit);
        return 0;
    }
    if (word == POSES_AGAIN) {
        unit->poseOffset = 0;
        word = unit->poseScript;
        data = (u16 *)(FORT_DATA + word);
        word = *data;
    }
    pose = word & 0xFF;
    if (word & 0x80) {
        pose &= 0x7F;
        pose = 0;
    }
    unit->pose = pose;
    unit->poseTime = word >> 8;
    if (!(word & 0x80)) {
        SetFortUnitModel(unit);
    }
    unit->poseOffset += 2;
    return word;
}

/*
 * @routine condor 800AC498 StartFortAnimation
 * WHAT IT DOES: Starts the animation that belongs to the action of a unit.
 * HOW: Clears the counters of the animation and the blow. The data file has eight scripts for each kind, one for each
 *      action. The first pose is taken at once.
 * Entry: the unit. Exit: the script's first word, 0 when there is no script.
 */
u16 StartFortAnimation(FortUnit *unit)
{
    u16 *data;
    u16 place;

    unit->pose = 0;
    unit->poseOffset = 0;
    unit->poseTime = 0;
    unit->hitStep = 0;
    unit->hitValue = 0;
    unit->clearedWithHit = 0;
    data = (u16 *)(FORT_DATA + 6);
    data = (u16 *)(*data + unit->kind * 16 + unit->action * 2 + FORT_DATA);
    place = *data;
    unit->poseScript = place;
    if ((place & 0xFF) == 255) {
        return 0;
    }
    place = TakeFortPose(unit);
    return place;
}

/*
 * @routine condor 800AC5C0 IsFortPlaceBlocked
 * WHAT IT DOES: Tells whether a unit cannot be put at a place.
 * HOW: Makes a unit of the kind's size for the test only and looks for units in its way and for ground below it.
 * Entry: the kind and the place. Exit: 1 when the place is taken or has no ground, else 0.
 */
s16 IsFortPlaceBlocked(s16 kind, FortPlace *place)
{
    FortUnit probe;
    u16 *data;
    FortKindData *values;
    FortUnit *unit;
    s16 ground;

    data = (u16 *)FORT_DATA;
    values = (FortKindData *)(FORT_DATA + *data);
    values += kind;
    unit = &probe;
    unit->x = place->x;
    unit->y = MAP_TOP - place->y;
    unit->z = fort_camera_distance;
    unit->place.vx = place->x - 256;
    unit->place.vy = MAP_TOP - place->y - 512;
    unit->place.vz = fort_camera_distance;
    unit->width = values->width;
    unit->height = values->height;
    CountFortUnitsTouching(unit, 0, FIELD_SLOTS - 1);
    if (found_fort_unit_count) {
        return 1;
    }
    ground = FindFortGround(unit);
    if (ground == -1) {
        return 1;
    }
    return 0;
}

/*
 * @routine condor 800AC68C IsFortGroundMissing
 * WHAT IT DOES: Tells whether a place has no ground.
 * HOW: The same test as above without the units.
 * Entry: the kind and the place. Exit: 1 without ground, else 0.
 */
s16 IsFortGroundMissing(s16 kind, FortPlace *place)
{
    FortUnit probe;
    u16 *data;
    FortKindData *values;
    FortUnit *unit;
    s16 ground;

    data = (u16 *)FORT_DATA;
    values = (FortKindData *)(FORT_DATA + *data);
    values += kind;
    unit = &probe;
    unit->x = place->x;
    unit->y = MAP_TOP - place->y;
    unit->z = fort_camera_distance;
    unit->place.vx = place->x - 256;
    unit->place.vy = MAP_TOP - place->y - 512;
    unit->place.vz = fort_camera_distance;
    unit->width = values->width;
    unit->height = values->height;
    ground = FindFortGround(unit);
    if (ground == -1) {
        return 1;
    }
    return 0;
}

/* Tilts a unit with the ground it stands on. */
extern __inline__ void TiltFortUnit(FortUnit *unit)
{
    FortGroundPiece *piece;

    piece = &fort_ground[unit->ground];
    unit->tilt.vx = piece->pitch;
    unit->tilt.vz = piece->roll;
    unit->place.vz = fort_camera_distance;
}

/* The size of the model depends on the distance of the camera. */
extern __inline__ void ScaleFortUnit(FortUnit *unit)
{
    s32 scale;

    scale = fort_camera_distance / fort_model_divisor;
    unit->scale.vx = scale;
    unit->scale.vy = scale;
    unit->scale.vz = scale;
    unit->place.vz = fort_camera_distance;
}

/*
 * @routine condor 800AC72C CreateFortUnit
 * WHAT IT DOES: Makes a unit, shot or marker.
 * HOW: A slot of the field, or any slot with bit 7 set, needs a free place with ground, whose tilt the unit gets. Then
 *      the values of the kind are copied from the data file, the first animation starts, the slot's number spreads
 *      the units' first moves over several frames, and the unit takes its first way.
 * Entry: the unit's record, what to make, the slot, the place. Exit: 0, or 1 when the place cannot be used.
 */
s16 CreateFortUnit(FortUnit *unit, NewFortUnit *entry, s32 slot, FortPlace *place)
{
    u16 *data;
    FortKindData *values;
    s16 number;
    s16 ground;

    data = (u16 *)FORT_DATA;
    values = (FortKindData *)(FORT_DATA + *data);
    values += entry->kind;
    number = slot & 0x7F;
    unit->x = place->x;
    unit->y = MAP_TOP - place->y;
    unit->z = fort_camera_distance;
    unit->place.vx = place->x - 256;
    unit->place.vy = MAP_TOP - place->y - 512;
    unit->place.vz = fort_camera_distance;
    unit->width = values->width;
    unit->height = values->height;
    unit->tilt.vx = 0;
    unit->tilt.vy = 0;
    unit->tilt.vz = 0;
    if (number < FIELD_SLOTS || slot & 0x80) {
        CountFortUnitsTouching(unit, 0, FIELD_SLOTS - 1);
        if (found_fort_unit_count) {
            return 1;
        }
        ground = FindFortGround(unit);
        unit->ground = ground;
        if (ground == -1) {
            return 1;
        }
        TiltFortUnit(unit);
    }
    ScaleFortUnit(unit);
    unit->flags = 1;
    unit->task = 0;
    unit->lastOrder = 0;
    unit->actionFlags = 0;
    unit->fadeTime = 0;
    unit->slot = number;
    unit->kind = entry->kind;
    unit->arrivalTime = entry->time;
    unit->fallSpeed = values->price;
    unit->health = values->health;
    unit->fullHealth = values->health;
    unit->attack = values->attack;
    unit->role = values->role;
    unit->reach = values->reach * 16;
    unit->sight = values->sight;
    unit->unreadValue = values->unreadValue;
    unit->waitTime = values->moveDelay + number + 1;
    unit->attackWay = entry->attackWay;
    unit->searchDelay = 0;
    unit->number = next_fort_unit_numbers[unit->kind];
    unit->stunTime = 0;
    unit->moveDelay = values->moveDelay;
    unit->routePoint = entry->route * 256;
    unit->swing = rand() & 0x3FF;
    unit->action = 0;
    StartFortAnimation(unit);
    unit->poseTime += number & 7;
    unit->restTime = values->restTime;
    unit->aimTime = values->aimTime;
    unit->pauseLeft = values->aimTime;
    unit->targetSlot = NO_UNIT;
    unit->opponent = NO_UNIT;
    unit->attackKind = unit->kind;
    TakeNextFortRoutePoint(unit);
    if (unit->targetX == unit->x && unit->targetY == unit->y) {
        TakeNextFortRoutePoint(unit);
    }
    if (unit - fort_units >= FIRST_ENEMY_SLOT) {
        unit->fallSpeed = 0;
    }
    return 0;
}

/* Makes a unit from an entry of a list in the data file. */
extern __inline__ s16 CreateListedFortUnit(FortUnit *unit, NewFortUnit *entry, s32 slot)
{
    FortPlace place;

    new_fort_unit->kind = entry->kind;
    new_fort_unit->x = entry->x;
    new_fort_unit->y = entry->y;
    new_fort_unit->route = entry->route;
    new_fort_unit->time = entry->time;
    new_fort_unit->attackWay = entry->attackWay;
    place.x = new_fort_unit->x * 16;
    place.y = new_fort_unit->y * 16;
    return CreateFortUnit(unit, new_fort_unit, slot, &place);
}

/* Makes a unit again whose place was kept. */
extern __inline__ s16 CreateKeptFortUnit(FortUnit *unit, KeptFortUnit *kept, s32 slot)
{
    s16 result;
    FortPlace place;

    new_fort_unit->kind = kept->kind;
    new_fort_unit->x = 0;
    new_fort_unit->y = 0;
    new_fort_unit->route = 0;
    new_fort_unit->time = 0;
    new_fort_unit->attackWay = 0;
    place.x = kept->x;
    place.y = kept->y;
    result = CreateFortUnit(unit, new_fort_unit, slot, &place);
    if (unit->flags) {
        unit->heading = kept->turn;
        unit->turnY = unit->heading;
    }
    return result;
}

/*
 * @routine condor 800ACAA4 PlaceFirstFortUnits
 * WHAT IT DOES: Puts the player's units on the field at the start.
 * HOW: In the first try they come from a list in the data file, in another try from the places that were kept.
 * Entry: nothing. Exit: fort_ally_count is the number of units, and the counts are written.
 */
void PlaceFirstFortUnits(void)
{
    u16 *data;
    NewFortUnit *entry;
    KeptFortUnit *kept;
    FortUnit *unit;
    FortPlace place;                 /* not used */

    if (!fort_phase) {
        data = (u16 *)(FORT_DATA + 8);
        entry = (NewFortUnit *)(FORT_DATA + *data);
        unit = fort_units;
        while (entry->kind != END_OF_LIST) {
            if (!CreateListedFortUnit(unit, entry, fort_ally_count)) {
                NumberFortUnit(unit);
                fort_ally_count++;
                unit++;
            }
            entry++;
        }
    }
    if (fort_phase == 2) {
        unit = fort_units;
        kept = kept_fort_units;
        while (kept->x != -1) {
            if (!CreateKeptFortUnit(unit, kept, fort_ally_count)) {
                NumberFortUnit(unit);
                fort_ally_count++;
                unit++;
            }
            kept++;
        }
    }
    UpdateFortUnitCounts();
}

/*
 * @routine condor 800ACDB0 SendFortEnemies
 * WHAT IT DOES: Lets the next enemy in when its time has come.
 * HOW: Each battle has a list of enemies in the data file. The time goes by with the speed of the battle. No enemy comes
 *      while twenty are on the field or while the player still places the units.
 * Entry: nothing; called once a frame. Exit: fort_enemies_sent counts the enemies that have come, fort_enemy_count those on the field.
 */
void SendFortEnemies(void)
{
    u16 *data;
    NewFortUnit *entry;
    FortUnit *unit;
    s32 seconds;
    u16 slot;

    if (fort_phase != 1) {
        data = (u16 *)(FORT_DATA + fort_battle_number * 2 + 10);
        entry = (NewFortUnit *)(FORT_DATA + *data);
        entry += fort_enemies_sent;
        if (entry->kind != END_OF_LIST && fort_enemy_count < FIELD_SLOTS - FIRST_ENEMY_SLOT) {
            fort_wave_time += fort_speed;
            seconds = fort_wave_time;
            if (seconds) {
                seconds /= FRAMES_PER_SECOND;
            }
            fort_wave_seconds = seconds;
            next_enemy_time = entry->time;
            if (entry->time <= seconds) {
                slot = FindFreeFortUnit(FIRST_ENEMY_SLOT, FIELD_SLOTS);
                if (slot != NO_FREE_SLOT) {
                    unit = &fort_units[slot];
                    if (!CreateListedFortUnit(unit, entry, slot)) {
                        fort_enemy_count++;
                        UpdateFortUnitCounts();
                        NumberFortUnit(unit);
                        fort_enemies_sent++;
                    }
                }
            }
        }
    }
}
