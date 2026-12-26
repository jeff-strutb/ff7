/* The blow of one unit against another. */
#include "condor.h"
#include "fort_notice.h"
#include "condor_inline.h"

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

/*
 * @routine condor 800A6808 PlayFortHitSound
 * WHAT IT DOES: Plays the sound of a unit's blow.
 * HOW: Ends the sound of channel 3 and starts the one of the unit's kind, from the side where the unit stands.
 * Entry: the unit. Exit: nothing.
 */
void PlayFortHitSound(FortUnit *unit)
{
    switch (unit->kind) {
    case 19:
        RestartFortSoundAt(227, 3, unit->x);
        break;
    case 4:
        RestartFortSoundAt(228, 3, unit->x);
        break;
    case 12:
    case 13:
    case 18:
        RestartFortSoundAt(225, 3, unit->x);
        break;
    case 17:
        RestartFortSoundAt(232, 3, unit->x);
        break;
    default:
        RestartFortSoundAt(226, 3, unit->x);
        break;
    }
}

/*
 * @routine condor 800A698C RunFortHit
 * WHAT IT DOES: Does one step of the blow of a unit against another.
 * HOW: Step 1 starts the attacker's animation, its sound and the picture of the blow. Step 2 waits for the animation.
 *      Step 3 shows the number of damage and lets the target flinch, step 4 waits for that. Step 5 takes the damage from
 *      the health. An enemy that falls is told in a notice; a unit that falls starts to fade and is no longer counted.
 * Entry: the slots of the attacker and the target. Exit: 0 while it goes on, 1 when it is done, 2 when the target falls.
 */
s16 RunFortHit(s32 attackerSlot, s32 targetSlot)
{
    FortUnit *attacker;
    FortUnit *target;
    FortUnit *effect;
    FortUnit *shown;
    s16 step;
    s16 started;
    s16 slot;
    s16 number;
    s16 damage;

    attacker = &fort_units[attackerSlot];
    target = &fort_units[targetSlot];
    step = attacker->hitStep;
    switch (step) {
    case 1:
        attacker->action = 2;
        attacker->actionFlags |= 2;
        started = StartFortAnimation(attacker);
        attacker->hitStep = 2;
        PlayFortHitSound(attacker);
        attacker->effect = 255;
        slot = CreateFortEffect(attacker, attacker->kind);
        if (slot != -1) {
            attacker->effect = slot;
            effect = &fort_units[slot];
            effect->action = 7;
            effect->moveDelay = 1;
            effect->waitTime = 1;
            effect->attackKind = attackerSlot;
            started = StartFortAnimation(effect);
            if (!started) {
                effect->flags = 0;
            }
        }
        break;
    case 2:
        if (attacker->poseTime == 255) {
            attacker->action = 0;
            started = StartFortAnimation(attacker);
            attacker->hitStep = 3;
            if (!target->flags || target->fadeTime) {
                attacker->hitStep = 5;
            }
            if (fort_state == FORT_FIRST_BLOW && attacker->effect != 255) {
                fort_units[attacker->effect].flags = 0;
            }
        } else if (fort_state == FORT_FIRST_BLOW && attacker->effect != 255) {
            shown = &fort_units[attacker->effect];
            if (shown->flags) {
                AnimateFortUnit(shown);
            }
        }
        break;
    case 3:
        number = FindFreeDamageNumber();
        if (number != 255) {
            damage_numbers[number].frame = 1;
            damage = GetFortDamage(attacker, target);
            damage_numbers[number].amount = damage;
            damage_numbers[number].x = target->x;
            damage_numbers[number].y = target->y;
            SetDamageNumber(number, damage_numbers[number].amount);
        }
        target->actionFlags |= 2;
        if (target->action == 2 || target->action == 3) {
            attacker->hitStep = 5;
        } else {
            target->action = 3;
            started = StartFortAnimation(target);
            attacker->hitStep = 4;
        }
        break;
    case 4:
        if (target->poseTime == 255 || target->action != 3) {
            if (target->action != 2 && target->action != 3) {
                target->action = 0;
                started = StartFortAnimation(target);
            }
            attacker->hitStep = 5;
        }
        break;
    case 5:
        attacker->hitStep = 0;
        attacker->hitValue = 120;
        attacker->action = 0;
        started = StartFortAnimation(attacker);
        step = target->health;
        damage = GetFortDamage(attacker, target);
        step -= damage;
        if (step < 0) {
            step = 0;
        }
        target->health = step;
        if (chosen_fort_unit != -1) {
            UpdateFortUnitHealth();
        }
        if (!target->flags || target->fadeTime) {
            return 2;
        }
        if (!step) {
            if (target->kind >= FIRST_ENEMY_KIND) {
                if (chosen_fort_unit == -1) {
                    chosen_fort_unit = attacker - fort_units;
                    UpdateFortUnitHealth();
                    chosen_fort_unit = -1;
                }
                ShowFortNotice(10, attacker - fort_units);
            }
            if (target == &fort_units[attacker->opponent]) {
                attacker->opponent = 255;
                attacker->targetX = attacker->targetY = 0;
                attacker->stepX = attacker->stepY = 0;
                attacker->actionFlags &= 0xFC;
            }
            if (!target->fadeTime) {
                target->fadeTime = 255;
                if (target->kind < FIRST_ENEMY_KIND) {
                    fort_ally_count--;
                } else {
                    fort_enemy_count--;
                }
                UpdateFortUnitCounts();
            }
            return 2;
        }
        if (target->action != 2 && target->action != 3) {
            target->action = 0;
            started = StartFortAnimation(target);
        }
        return 1;
    }
    return 0;
}

/*
 * @routine condor 800A709C EndFortFight
 * WHAT IT DOES: Ends a fight that was shown to the player.
 * HOW: The unit whose fight it was is the chosen one again and can get a new order, if it stands and can fight.
 *      Otherwise the map only gets bright again.
 * Entry: the slots of the attacker and the target. Exit: the battle runs again.
 */
void EndFortFight(s32 attackerSlot, s32 targetSlot)
{
    fort_state = FORT_RUNS;
    fort_paused = 0;
    fort_units[attackerSlot].hitStep = 0;
    fort_units[targetSlot].hitStep = 0;
    if (!fort_skips_orders) {
        chosen_fort_unit = fort_fight_unit;
        if (fort_units[chosen_fort_unit].flags && !fort_units[chosen_fort_unit].fadeTime) {
            fort_cursor_moved = 0;
            if (CanFortUnitFight(&fort_units[fort_fight_unit])) {
                OpenFortOrders();
            } else {
                BrightenFort();
            }
        } else {
            BrightenFort();
        }
    } else {
        fort_cursor_mode = 1;
        chosen_fort_unit = -1;
        BrightenFort();
    }
    fort_skips_orders = 0;
}
