/* The formula of an attack: a list of tests, then a rule for the damage. */
#include "ff7.h"
#include "attack.h"

#define TESTS 30
#define LISTS 16
#define LAST_TEST 8

extern u8 hitTestLists[];
extern u8 hitRuleFlags[];
extern void (*damageRuleRoutines[])(void);
extern const u8 formulaSpecialRules[];
extern void (*const hitTestRoutines[])(void);
extern s32 hitTestListStarts[];

/*
 * @routine battle 800AD480 BuildDamageStepIndex
 * WHAT IT DOES: Finds where each way of hitting begins in the table of tests.
 * HOW: The lists lie one behind the other, each ended by 8. The place after each end is a start.
 * Entry: nothing. Exit: nothing; fills hitTestListStarts, at most 16 places.
 */
void BuildDamageStepIndex(void)
{
    s32 list;
    s32 start;
    u32 i;

    list = 0;
    i = 0;
    for (start = 0; i < TESTS; i++) {
        if (list < LISTS) {
            if (i == start) {
                hitTestListStarts[list] = i;
                list++;
            }
            if (hitTestLists[i] == LAST_TEST) {
                start = i + 1;
            }
        }
    }
}

/*
 * @routine battle 800AD4EC RunDamageFormula
 * WHAT IT DOES: Tests whether the attack hits and works out its damage.
 * HOW: Runs the tests of the attack's list in turn. With power and a damage rule, the special rule gets its
 *      word before and after the damage rule.
 * Entry: nothing. Exit: nothing.
 */
void RunDamageFormula(void)
{
    s32 test;
    s32 at;
    void (*rule)(void);

    at = hitTestListStarts[currentAttack->hitRule];
    rule = damageRuleRoutines[currentAttack->damageRule];
    while ((test = hitTestLists[at++]) != LAST_TEST) {
        hitTestRoutines[test]();
    }
    if (currentAttack->power && rule) {
        AttackSpecialRuleRun(0);
        rule();
        AttackSpecialRuleRun(1);
    }
}

/*
 * @routine battle 800AD5E8 PrepareDamageFormula
 * WHAT IT DOES: Prepares the attack's formula.
 * HOW: Splits the byte into the way of hitting and the damage rule. A table's bits for the way of hitting can
 *      make it no magic, take the second set of damage rules, or make the low half a special rule. The
 *      attacker's value for blows or for magic is taken with its bonus.
 * Entry: nothing. Exit: nothing.
 */
void PrepareDamageFormula(void)
{
    s32 formula;
    s32 bits;

    formula = currentAttack->damageFormula;
    currentAttack->hitRule = (formula & 0xF0) >> 4;
    currentAttack->damageRule = formula & 0xF;
    bits = hitRuleFlags[currentAttack->hitRule];
    if (bits & 1) {
        currentAttack->attackFlags &= ~IS_MAGIC;
    }
    if (bits & 2) {
        currentAttack->damageRule |= 0x10;
    }
    if (bits & 4) {
        currentAttack->specialRoutine = formulaSpecialRules[currentAttack->damageRule];
        currentAttack->damageRule = 1;
    }
    if (currentAttack->attackFlags & IS_MAGIC) {
        currentAttack->attackStat = ApplyStatBonus(currentAttack->attacker, battleScriptVars.battleActors[currentAttack->attacker].magicAttack, 1);
    } else {
        currentAttack->attackStat = ApplyStatBonus(currentAttack->attacker, battleScriptVars.battleActors[currentAttack->attacker].attack, 0);
    }
}
