/* What the damage of a hit does: HP and MP change, the limit gauge fills, and the attacker absorbs. */
#include "ff7.h"
#include "attack.h"

extern u32 AddOrSubtractClamped(u32 value, u32 amount, u32 most, s32 add);
extern void MorphTargetIntoItem(void);

/*
 * @routine battle 800AD0FC ApplyAttackDamage
 * WHAT IT DOES: Takes the damage from the target or gives it, and fills the limit gauge of a member that is hurt.
 * HOW: A target whose HP reach 0 dies, and a morphing attack turns it into an item. The gauge grows with the
 *      damage as a share of the most HP: twice as fast in fury, half as fast in sadness. It fills only when an
 *      enemy did it, and not in another form. A divisor of 0 gives error 34.
 * Entry: nothing. Exit: nothing.
 */
void ApplyAttackDamage(void)
{
    s32 share;
    s32 rate;
    s32 gauge;
    s32 before;
    BattleActor *unit;
    s32 heals;

    unit = &battleScriptVars.battleActors[currentAttack->target];
    heals = currentAttack->damageFlags & HEALS;
    if (currentAttack->damage) {
        if (currentAttack->damageFlags & ON_MP) {
            before = unit->mp;
            unit->mp = AddOrSubtractClamped(before, currentAttack->damage, unit->maxMp, heals);
        } else {
            before = unit->hp;
            unit->hp = AddOrSubtractClamped(before, currentAttack->damage, unit->maxHp, heals);
            if (!unit->hp && before) {
                unit->statuses |= DEAD;
                if (currentAttack->actionFlags & 0x2000) {
                    MorphTargetIntoItem();
                }
            }
            if (currentAttack->target < PARTY && currentAttack->attacker >= FIRST_ENEMY && !heals && currentAttack->targetPartyData->limitLevel < 4
                && !(battleWork.actorTimers[currentAttack->target].flags & 8)) {
                gauge = currentAttack->targetPartyData->limitGauge;
                rate = 256;
                if (!currentAttack->targetPartyData->limitDivisor) {
                    BattleErrorSet(34);
                } else {
                    share = (u32)(currentAttack->damage * 300) / unit->maxHp;
                    if (currentAttack->targetStatus & FURIOUS) {
                        rate *= 2;
                    } else if (currentAttack->targetStatus & SAD) {
                        rate >>= 1;
                    }
                    gauge += share * rate / currentAttack->targetPartyData->limitDivisor;
                    if (gauge > 255) {
                        gauge = 255;
                    }
                    currentAttack->targetPartyData->limitGauge = gauge;
                }
            }
        }
    }
}

/*
 * @routine battle 800AD324 AddPendingHpMpLoss
 * WHAT IT DOES: Notes HP or MP a unit is to gain after the round.
 * HOW: Never more than the target had. When the attack heals, the unit loses them instead.
 * Entry: the unit, whom the points come from, how many, 1 for MP and 2 for HP or both. Exit: nothing.
 */
void AddPendingHpMpLoss(s32 unit, s32 from, s32 amount, s32 which)
{
    s32 hp;
    s32 mp;
    s32 heals;

    heals = currentAttack->damageFlags & HEALS ? 1 : 0;
    if (which & 1) {
        if (from == currentAttack->target) {
            mp = currentAttack->targetMp;
            if (mp < amount) {
                amount = mp;
            }
        }
        if (heals) {
            amount = -amount;
        }
        battleWork.actorTimers[unit].pendingMp -= amount;
    }
    if (which & 2) {
        if (from == currentAttack->target) {
            hp = currentAttack->targetHp;
            if (hp < amount) {
                amount = hp;
            }
        }
        if (heals) {
            amount = -amount;
        }
        battleWork.actorTimers[unit].pendingHp -= amount;
    }
}

/*
 * @routine battle 800AD420 AbsorbAttackDamage
 * WHAT IT DOES: Gives the attacker of the round what it absorbs.
 * HOW: HP or MP, as the attack works on; with DRAINS_ONE_KIND clear it is both.
 * Entry: nothing. Exit: nothing.
 */
void AbsorbAttackDamage(void)
{
    s32 more;
    s32 which;

    which = currentAttack->damageFlags & ON_MP ? 1 : 2;
    more = currentAttack->attackFlags & DRAINS_ONE_KIND ? 0 : 3;
    AddPendingHpMpLoss(currentAttack->roundActor, currentAttack->target, currentAttack->damage, which | more);
}
