/* The damage that shots and explosions do to units. */
#include "fort_play.h"

#define ACTION_HIT 3
#define HIT_REST 40                  /* frames in which a unit is not hit again */
#define WAS_HIT 0x10

/* The first damage number that is free, or 255. */
extern __inline__ s16 FindFreeDamageNumber(void)
{
    s32 i;

    for (i = 0; i < DAMAGE_NUMBERS; i++) {
        if (!damage_numbers[i].frame) {
            return i;
        }
    }
    return 255;
}

/* The damage of a blow: the attack in hundredths of the rate the data file gives for the two kinds. */
extern __inline__ u8 GetFortDamage(FortUnit *attacker, FortUnit *target)
{
    u8 *rates;
    s32 rate;

    rates = FORT_DATA + fort_damage_table_place;
    rate = rates[attacker->attackKind * 20 + target->attackKind];
    if (rate) {
        return attacker->attack * rate / 100;
    }
    return 0;
}

/* The first two words of the sound driver's next command as one record. */
typedef struct {
    s16 command;
    s32 side;
} SoundCommand;

#define SOUND_REQUEST (*(SoundCommand *)&sound_command)

/* Ends the sound of a channel and starts another from the side where x lies. */
extern __inline__ void RestartFortSoundBeside(s16 id, s16 channel, s16 x)
{
    SOUND_REQUEST.command = channel + 39;
    SOUND_REQUEST.side = 64;
    sound_second_value = 0;
    RunSoundCommand();
    sound_command = channel + 39;
    sound_first_value = (x & 0x1FF) >> 2;
    sound_second_value = id;
    RunSoundCommand();
}

/*
 * @routine condor 800AF08C HurtFortUnit
 * WHAT IT DOES: Takes the damage of a hit from a unit.
 * HOW: The unit flinches and a number of damage rises from it. Without health it starts to fade and is no longer
 *      counted, else the sound of a hit comes from its side.
 * Entry: the unit, its damage in hitValue. Exit: nothing.
 */
void HurtFortUnit(FortUnit *unit)
{
    s16 damage;
    s16 health;
    s16 number;

    damage = unit->hitValue;
    if (unit->action != 2 || unit->action != ACTION_HIT) {
        unit->action = ACTION_HIT;
        number = StartFortAnimation(unit);
    }
    number = FindFreeDamageNumber();
    if (number != 255) {
        damage_numbers[number].frame = 1;
        damage_numbers[number].amount = damage;
        damage_numbers[number].x = unit->x;
        damage_numbers[number].y = unit->y;
        SetDamageNumber(number, damage);
    }
    health = unit->health;
    health -= damage;
    if (health < 0) {
        health = 0;
    }
    unit->health = health;
    if (chosen_fort_unit != -1) {
        UpdateFortUnitHealth();
    }
    if (!health) {
        if (!unit->fadeTime) {
            unit->fadeTime = 255;
            if (unit->kind < FIRST_ENEMY_KIND) {
                fort_ally_count--;
            } else {
                fort_enemy_count--;
            }
            UpdateFortUnitCounts();
        }
    } else {
        RestartFortSoundBeside(225, 3, unit->x);
    }
}

/*
 * @routine condor 800AF278 HitFortEnemies
 * WHAT IT DOES: Hits the enemies a shot or an explosion touches.
 * HOW: In poses 4 and 5 it hits the first one and stops. In any other it goes through all and leaves out those that were
 *      hit within the last 40 frames.
 * Entry: the shot. Exit: 1 when it has hit in pose 4 or 5, else 0.
 */
s16 HitFortEnemies(FortUnit *shot)
{
    FortUnit *unit;
    s16 i;

    i = FindFortUnitsNear(shot, 20, 40);
    if (found_fort_unit_count) {
        for (i = 0; i < found_fort_unit_count; i++) {
            unit = found_fort_units[i].unit;
            switch (shot->pose) {
            case 4:
            case 5:
                unit->flags |= WAS_HIT;
                if (!unit->stunTime) {
                    unit->stunTime = HIT_REST;
                }
                unit->waitTime = 0;
                unit->hitValue = GetFortDamage(shot, unit);
                HurtFortUnit(unit);
                return 1;
            }
            if (!(unit->flags & WAS_HIT) && !unit->stunTime) {
                unit->flags |= WAS_HIT;
                unit->stunTime = HIT_REST;
                unit->waitTime = 0;
                unit->hitValue = GetFortDamage(shot, unit);
                HurtFortUnit(unit);
            }
        }
    }
    return 0;
}

/*
 * @routine condor 800AF470 HitFortAlly
 * WHAT IT DOES: Hits the first of the player's units that a shot touches and that was not hit just now.
 * HOW: Has the units in slots 0 to 19 that overlap the shot listed, and takes the first one without the flag of a
 *      hit. That one gets the flag, a rest of 40 frames unless it has one already, no more waiting time, and the
 *      damage of the shot.
 * Entry: the shot. Exit: 1 when it has hit one, else 0.
 */
s16 HitFortAlly(FortUnit *shot)
{
    FortUnit *unit;
    s16 i;

    i = FindFortUnitsNear(shot, 0, 20);
    if (found_fort_unit_count) {
        for (i = 0; i < found_fort_unit_count; i++) {
            unit = found_fort_units[i].unit;
            if (!(unit->flags & WAS_HIT)) {
                unit->flags |= WAS_HIT;
                if (!unit->stunTime) {
                    unit->stunTime = HIT_REST;
                }
                unit->waitTime = 0;
                unit->hitValue = GetFortDamage(shot, unit);
                HurtFortUnit(unit);
                return 1;
            }
        }
    }
    return 0;
}
