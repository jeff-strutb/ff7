#include "game.h"

/* WHAT IT DOES: Takes the points of an attack from its target, or gives them, and fills the
 *      limit gauge of a party member that was hit.
 * HOW: Changes MP or HP within their limits. A target that falls to 0 HP gets the death status,
 *      and may turn into an item when the action was Morph. When an enemy hurts a party member
 *      that has a limit level and has not changed its form, the gauge grows by 300 times the
 *      damage over the most HP, times 256, divided by the value of the limit level. Fury
 *      doubles the growth and sadness halves it. The gauge stops at 255.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; HP, MP, death and the limit gauge of the target are changed. */
/* @implements 0x005DF060 ff7 ApplyAttackDamage */
void ApplyAttackDamage(void)
{
    int hurtShare;
    int gaugeRate;
    int filled;
    int oldPoints;
    BattleActor *victim;
    int theHeals;

    victim = &battleActors[currentAttack->target];
    theHeals = currentAttack->damageFlags & 1;
    if (currentAttack->damage) {
        if (currentAttack->damageFlags & 4) {
            oldPoints = victim->mp;
            victim->mp = AddOrSubtractClamped(oldPoints, currentAttack->damage, victim->maxMp, theHeals);
        } else {
            oldPoints = victim->hp;
            victim->hp = AddOrSubtractClamped(oldPoints, currentAttack->damage, victim->maxHp, theHeals);
            if (!victim->hp && oldPoints) {
                victim->statuses |= 1;
                if (currentAttack->actionFlags & 0x2000) {
                    MorphTargetIntoItem();
                }
            }
            if (currentAttack->target < 3 && (currentAttack->attacker >= 4 && (!theHeals && (currentAttack->targetPartyData->limitLevel < 4 && !(actorTimers[currentAttack->target].flags & 8))))) {
                filled = currentAttack->targetPartyData->limitGauge;
                gaugeRate = 256;
                hurtShare = (u32)(currentAttack->damage * 300) / victim->maxHp;
                if (currentAttack->targetStatus & 0x20) {
                    gaugeRate *= 2;
                } else if (currentAttack->targetStatus & 0x10) {
                    gaugeRate >>= 1;
                }
                filled += (u32)(hurtShare * gaugeRate) / currentAttack->targetPartyData->limitDivisor;
                if (filled > 255) {
                    filled = 255;
                }
                currentAttack->targetPartyData->limitGauge = filled;
            }
        }
    }
}

/* WHAT IT DOES: Notes HP or MP that an actor is to lose or gain when the action is over.
 * HOW: When the points come from the target of the attack, no more is taken than the target
 *      had. When the attack heals, the sign is turned round.
 * Entry: the actor, the actor the points come from, the points, and which of the two to change:
 *        1 for MP, 2 for HP.
 * Exit: nothing; the pending changes of the actor are set. */
/* @implements 0x005DF27B ff7 AddPendingHpMpLoss */
void AddPendingHpMpLoss(int actor, int source, int points, int which)
{
    int hpLeft;
    int mpThere;
    int heals;

    heals = currentAttack->damageFlags & 1 ? 1 : 0;
    if (which & 1) {
        if (source == currentAttack->target) {
            mpThere = currentAttack->targetMp;
            if (mpThere < points) {
                points = mpThere;
            }
        }
        if (heals) {
            points = -points;
        }
        actorTimers[actor].pendingMp -= points;
    }
    if (which & 2) {
        if (source == currentAttack->target) {
            hpLeft = currentAttack->targetHp;
            if (hpLeft < points) {
                points = hpLeft;
            }
        }
        if (heals) {
            points = -points;
        }
        actorTimers[actor].pendingHp -= points;
    }
}

/* WHAT IT DOES: Gives the attacker the points an absorbing attack takes.
 * HOW: Asks for the MP when the attack works on MP and for the HP otherwise. Without attack
 *      flag 0x20 both are asked for.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the pending HP and MP of the actor of this round are changed. */
/* @implements 0x005DF35D ff7 AbsorbAttackDamage */
void AbsorbAttackDamage(void)
{
    int bothPoints;
    int pointKind;

    pointKind = currentAttack->damageFlags & 4 ? 1 : 2;
    bothPoints = currentAttack->attackFlags & 0x20 ? 0 : 3;
    AddPendingHpMpLoss(currentAttack->roundActor, currentAttack->target, currentAttack->damage, pointKind | bothPoints);
}
