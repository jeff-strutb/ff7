#include "game.h"

/* WHAT IT DOES: Builds the list of where the steps of each way of hitting start.
 * HOW: The steps of all sixteen ways stand in one table with an 8 behind each. Goes through it
 *      once and notes every first place.
 * Entry: none.
 * Exit: nothing; the list is filled. */
/* @implements 0x005D1640 ff7 BuildDamageStepIndex */
void BuildDamageStepIndex(void)
{
    int entry;
    int nextStart;
    u32 position;

    entry = 0;
    position = 0;
    for (nextStart = 0; position < 30; position++) {
        if (entry < 16) {
            if (position == nextStart) {
                hitStepStarts[entry] = position;
                entry++;
            }
            if (hitSteps[position] == 8) {
                nextStart = position + 1;
            }
        }
    }
}

/* WHAT IT DOES: Finds out whether the current attack hits its target and how much damage it
 *      does.
 * HOW: Runs the steps of the way of hitting up to the end mark. Then, if the attack has power,
 *      runs the damage routine with the special rule of the attack before and after it.
 * Entry: none; reads the current attack.
 * Exit: nothing; the damage and the result flags are set. */
/* @implements 0x005D16AF ff7 RunDamageFormula */
void RunDamageFormula(void)
{
    int step;
    int positionHere;
    int damageRoutine;

    positionHere = hitStepStarts[currentAttack->hitFormula];
    damageRoutine = damageRoutines[currentAttack->damageRoutine];
    while ((step = hitSteps[positionHere++]) != 8) {
        ((int (*)())hitStepRoutines[step])();
    }
    if (currentAttack->power && damageRoutine) {
        RunSpecialRule(0);
        ((int (*)())damageRoutine)();
        RunSpecialRule(1);
    }
}

/* WHAT IT DOES: Splits the damage formula of the current attack and takes the attack value that
 *      goes with it.
 * HOW: The high half is the way of hitting, the low half the way of working out the damage. A
 *      flag of the way of hitting makes the attack physical, another chooses the second set of
 *      sixteen damage routines, and a third turns the low half into a special rule with the
 *      normal damage. Magic uses the magic attack, all else the attack value.
 * Entry: none; reads the current attack.
 * Exit: nothing; the current attack is changed. */
/* @implements 0x005D1737 ff7 PrepareDamageFormula */
void PrepareDamageFormula(void)
{
    int formula;
    int methodFlags;

    formula = currentAttack->damageFormula;
    currentAttack->hitFormula = (formula & 0xf0) >> 4;
    currentAttack->damageRoutine = formula & 0xf;
    methodFlags = hitFormulaFlags[currentAttack->hitFormula];
    if (methodFlags & 1) {
        currentAttack->attackFlags &= ~0x4;
    }
    if (methodFlags & 2) {
        currentAttack->damageRoutine |= 0x10;
    }
    if (methodFlags & 4) {
        currentAttack->specialRoutine = formulaSpecialRules[currentAttack->damageRoutine];
        currentAttack->damageRoutine = 1;
    }
    if (currentAttack->attackFlags & 4) {
        currentAttack->attackStat = ApplyStatBonus(currentAttack->attacker, battleActors[currentAttack->attacker].magicAttack, 1);
    } else {
        currentAttack->attackStat = ApplyStatBonus(currentAttack->attacker, battleActors[currentAttack->attacker].attack, 0);
    }
}
