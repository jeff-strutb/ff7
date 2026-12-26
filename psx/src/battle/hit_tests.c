/* The tests whether an attack hits. A table of the formula names them. */
#include "ff7.h"
#include "attack.h"

#define ALWAYS 255

extern s32 BattleRandomBelow(s32 limit);
extern s32 GetActorEvade(s32 unit);
extern void CheckAttackFromBehind(void);
extern void TurnHitTarget(void);
extern s32 LowerChanceByFury(s32 chance);
extern s32 AiRandomPercent(void);

/*
 * @routine battle 800B0378 CheckPhysicalHit
 * WHAT IT DOES: Test: whether a blow hits.
 * HOW: The chance is the attack's own with a quarter of the attacker's speed and its evasion, less the
 *      target's. A hit from behind, on a target that cannot move, with an element that works in a special
 *      way, or on one that covers always lands, and it ends sleep, confusion and control. Luck of the attacker
 *      makes it certain; luck of a party member that an enemy aims at makes it miss.
 * Entry: nothing. Exit: nothing; a miss is marked in the work record.
 */
void CheckPhysicalHit(void)
{
    s32 base;
    s32 own;
    s32 evade;
    BattleActor *attacker;
    s32 speed;
    s32 luck;
    s32 chance;

    attacker = &battleScriptVars.battleActors[currentAttack->attacker];
    CheckAttackFromBehind();
    chance = -1;
    if (currentAttack->facingFlags & 1) {
        chance = ALWAYS;
    }
    if (currentAttack->elementResult & 0x63) {
        chance = ALWAYS;
    }
    if (currentAttack->targetStatus & (PARALYSED | MANIPULATED | STONE | STOPPED | CONFUSED | ASLEEP | DEAD)) {
        if (currentAttack->targetStatus & ASLEEP) {
            currentAttack->newStatus[1] |= ASLEEP;
        }
        if (currentAttack->targetStatus & CONFUSED) {
            currentAttack->newStatus[1] |= CONFUSED;
        }
        if (currentAttack->targetStatus & MANIPULATED) {
            currentAttack->newStatus[1] |= MANIPULATED;
        }
        chance = ALWAYS;
    }
    if (currentAttack->resultFlags & COVERED) {
        chance = ALWAYS;
    }
    speed = ApplyStatBonus(currentAttack->attacker, attacker->speed, 5);
    base = currentAttack->hitChance + speed / 4;
    own = GetActorEvade(currentAttack->attacker);
    evade = GetActorEvade(currentAttack->target);
    if (chance == -1) {
        chance = base + own - evade;
        chance = LowerChanceByFury(chance);
    }
    if (chance <= 0) {
        chance = 1;
    }
    luck = BattleRandomBelow(100);
    if (luck < battleScriptVars.battleActors[currentAttack->attacker].luck / 4) {
        chance = ALWAYS;
    } else if (currentAttack->attacker >= FIRST_ENEMY && currentAttack->target < PARTY && luck < battleScriptVars.battleActors[currentAttack->target].luck / 4) {
        chance = 0;
    }
    if (AiRandomPercent() < chance) {
        TurnHitTarget();
    } else {
        currentAttack->resultFlags |= MISSED;
    }
}

/*
 * @routine battle 800B062C CheckMagicHit
 * WHAT IT DOES: Test: whether magic hits.
 * HOW: Certain with a chance of 255, with an element that works in a special way, on a target that reflects,
 *      and, when it gives no status, on one that cannot move. Else the target's magic evasion can stop it,
 *      or the chance with the attacker's level less half the target's.
 * Entry: nothing. Exit: nothing; a miss is marked in the work record.
 */
void CheckMagicHit(void)
{
    s32 roll;
    s32 dodge;
    s32 levels;
    s32 chance;

    chance = currentAttack->hitChance;
    levels = currentAttack->attackerLevel - battleScriptVars.battleActors[currentAttack->target].level / 2;
    dodge = BattleRandomBelow(100);
    roll = BattleRandomBelow(100) + 1;
    if (chance >= ALWAYS) {
    } else if (currentAttack->elementResult & 0x63) {
    } else if (!(currentAttack->attackFlags & PASSES_REFLECT) && currentAttack->targetStatus & REFLECT) {
    } else if (!currentAttack->statusChange[0] && currentAttack->targetStatus & (PARALYSED | STONE | STOPPED | CONFUSED | ASLEEP | DEAD)) {
    } else {
        chance = LowerChanceByFury(chance);
        if (dodge < battleScriptVars.battleActors[currentAttack->target].magicEvade || roll >= chance + levels) {
            currentAttack->resultFlags |= MISSED;
        }
    }
}

/*
 * @routine battle 800B079C CheckCriticalHit
 * WHAT IT DOES: Test: whether the hit is a critical one.
 * HOW: The chance is a quarter of the attacker's level and luck less the target's level, and for a party member
 *      the weapon's bonus. One status makes every hit critical.
 * Entry: nothing. Exit: nothing; marks the damage.
 */
void CheckCriticalHit(void)
{
    s32 attacker;
    s32 target;
    s32 chance;

    attacker = currentAttack->attacker;
    target = currentAttack->target;
    if (!(currentAttack->resultFlags & MISSED)) {
        if (currentAttack->attackerStatus & ALL_CRITICAL) {
            chance = ALWAYS;
        } else {
            chance = (currentAttack->attackerLevel + battleScriptVars.battleActors[attacker].luck - battleScriptVars.battleActors[target].level) / 4;
            if (attacker < PARTY) {
                chance += battleWork.partyWeapons[attacker].criticalBonus;
            }
        }
        if (AiRandomPercent() <= chance) {
            currentAttack->damageFlags |= CRITICAL;
        }
    }
}
