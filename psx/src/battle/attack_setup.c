/* Small steps that fill the work record before an attack runs. */
#include "ff7.h"
#include "attack.h"

/*
 * @routine battle 800A8C94 SetupFlash
 * WHAT IT DOES: Step: makes the attack one that kills at a blow and hits half as often.
 * HOW: Death is given with a chance of 255, the damage formula is 0xB0, the hit rate is halved.
 * Entry: nothing. Exit: nothing; changes the work record.
 */
void SetupFlash(void)
{
    currentAttack->statusChange[0] |= DEAD;
    currentAttack->statusChance = 255;
    currentAttack->damageFormula = 0xB0;
    currentAttack->hitRate >>= 1;
}

/*
 * @routine battle 800A8CC8 SetupDeathblow
 * WHAT IT DOES: Step: makes every hit of the attack a critical one and lets it hit a third as often.
 * HOW: Divides the hit rate by three and takes the mark away that keeps the attack from being critical.
 * Entry: nothing. Exit: nothing.
 */
void SetupDeathblow(void)
{
    currentAttack->hitRate /= 3;
    currentAttack->attackFlags &= ~NOT_CRITICAL;
}

/*
 * @routine battle 800A8D04 SetupMorph
 * WHAT IT DOES: Step: gives a morphing attack its low power.
 * HOW: The power becomes 2.
 * Entry: nothing. Exit: nothing.
 */
void SetupMorph(void)
{
    currentAttack->power = 2;
}

/*
 * @routine battle 800A8D18 SetupStealTargets
 * WHAT IT DOES: Step: the action may be aimed at what the attacker's weapon can reach.
 * HOW: Takes the weapon's target flags, if none are set yet.
 * Entry: nothing. Exit: nothing.
 */
void SetupStealTargets(void)
{
    SetTargetFlagsOnce(battleWork.partyWeapons[currentAttack->attacker].targetFlags);
}

/*
 * @routine battle 800A8D60 SetTargetFlagsOnce
 * WHAT IT DOES: Sets whom the action may be aimed at.
 * HOW: Only when it is not set yet, which 255 says.
 * Entry: the target flags. Exit: nothing.
 */
void SetTargetFlagsOnce(s32 targetFlags)
{
    if (currentAttack->targetFlags == 255) {
        currentAttack->targetFlags = targetFlags;
    }
}

/*
 * @routine battle 800A8D88 SetSpecialRule
 * WHAT IT DOES: Gives the attack its special rule.
 * HOW: 255 stands for none. A rule is called at once for its first moment, number 2.
 * Entry: the rule, its parameter. Exit: nothing.
 */
void SetSpecialRule(s32 rule, s32 parameter)
{
    currentAttack->specialRoutine = -1;
    if (rule != 255) {
        currentAttack->specialRoutine = rule;
        currentAttack->specialParameter = parameter;
        AttackSpecialRuleRun(2);
    }
}

/*
 * @routine battle 800A8DCC SetAttackStatuses
 * WHAT IT DOES: Sets the statuses the attack gives, takes away or changes over, and their chance.
 * HOW: The top two bits of the first byte say which of the three, 3 means none; the rest is the chance in
 *      fourths. With SPECIAL_STATUS the low two bits of the mask choose what that status stands for.
 * Entry: the byte, the mask of statuses. Exit: nothing.
 */
void SetAttackStatuses(u32 change, s32 statuses)
{
    s32 chance;
    s32 way;

    way = change >> 6;
    currentAttack->statusChange[0] = 0;
    currentAttack->statusChange[1] = 0;
    currentAttack->statusChange[2] = 0;
    if (way < 3) {
        chance = (change & 0x3F) * 4;
        if (statuses & SPECIAL_STATUS) {
            currentAttack->statusChange[0] = SPECIAL_STATUS;
            battleWork.specialStatusMode = statuses & 3;
        } else {
            currentAttack->statusChance = chance;
            currentAttack->statusChange[way] = statuses;
        }
    }
}

/*
 * @routine battle 800A8E54 SetAttackSupportEffect
 * WHAT IT DOES: Makes the action repeat on targets chosen by chance.
 * HOW: The number of hits is the level and three more, at most 8.
 * Entry: the level of the repeat. Exit: nothing.
 */
void SetAttackSupportEffect(s32 level)
{
    currentAttack->repeatLevel = level;
    currentAttack->repeatHitsLeft = currentAttack->repeatLevel + 3;
    if (currentAttack->repeatHitsLeft > 8) {
        currentAttack->repeatHitsLeft = 8;
    }
}
