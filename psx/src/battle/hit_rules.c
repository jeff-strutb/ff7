/* Which attacks hit: the tests that commands can choose from, and the side a target is hit from. */
#include "ff7.h"
#include "battle_rules.h"
#include "battle_picture.h"
#include "actor_values.h"

#define TEXT_CONTROLLED 90
#define CLOSING_TEXT_NONE -1
#define SURE 255
#define TURNED 0x80
#define MANIPULATED 0x400000
#define ELEMENT_DEATH 0x02
#define ELEMENT_VOID 0x20
#define CONTROL_ACCESSORY 5
#define FURY 0x20

extern s32 ApplyStatBonus(s32 actor, s32 value, s32 stat);

/*
 * @routine battle 800B089C CheckLevelDivisibleHit
 * WHAT IT DOES: Lets an attack of the Lv kind miss when the target's level cannot be divided by its number.
 * HOW: The hit rate of such an attack holds the number; 0 always hits.
 * Entry: nothing. Exit: nothing; the attack is marked as a miss.
 */
void CheckLevelDivisibleHit(void)
{
    if (currentAttack->hitRate && currentAttack->targetLevel % currentAttack->hitRate) {
        currentAttack->resultFlags |= 1;
    }
}

/*
 * @routine battle 800B0910 TryManipulateEnemy
 * WHAT IT DOES: Tries to bring an enemy under the control of the attacker.
 * HOW: Fails for an enemy that somebody controls already, that is not an enemy, whose gauge does not run or that
 *      nothing can hurt. The chance is the difference of the levels plus 50, four fifths of it for several targets
 *      and half of it for repeated hits; one accessory makes it 100. The text is shown at once.
 * Entry: nothing. Exit: nothing; the attack misses, or the attacker controls the target.
 */
void TryManipulateEnemy(void)
{
    u16 args[2];
    s32 target;
    s32 done;
    s32 i;
    s32 chance;

    done = 0;
    target = currentAttack->target;
    for (i = 0; i < PARTY; i++) {
        if (battleWork.partyActors[i].manipulatedEnemy == target) {
            break;
        }
    }
    if (i == PARTY && target >= FIRST_ENEMY && currentAttack->attacker < PARTY &&
        !battleWork.partyActors[currentAttack->attacker].manipulatedEnemy && !(currentAttack->targetStatus & MANIPULATED) &&
        battleWork.actorTimers[target].gaugeStep && !(currentAttack->elementResult & ELEMENT_VOID)) {
        chance = currentAttack->attackerLevel + 50 - currentAttack->targetLevel;
        if (chance < 0) {
            chance = 0;
        }
        if (currentAttack->targetCount > 1) {
            chance = chance * 4 / 5;
        }
        if (currentAttack->repeatHitsLeft) {
            chance >>= 1;
        }
        if (currentAttack->elementResult & ELEMENT_DEATH) {
            chance = SURE;
        }
        if (battleWork.actorTimers[currentAttack->attacker].accessoryEffect == CONTROL_ACCESSORY && chance < 100) {
            chance = 100;
        }
        if (BattleRandomBelow(100) < chance) {
            done = 1;
        }
    }
    if (done) {
        args[0] = target;
        args[1] = NOTHING;
        if (battleWork.actorTimers[target].sameKindNumber != NOBODY) {
            args[1] = battleWork.actorTimers[target].sameKindNumber;
        }
        battleWork.partyActors[currentAttack->attacker].manipulatedEnemy = target;
        ShowBattleTextWithValues(currentAttack->attacker, TEXT_CONTROLLED, 1, args);
        currentAttack->closingText = CLOSING_TEXT_NONE;
    } else {
        currentAttack->resultFlags |= 1;
    }
}

/*
 * @routine battle 800B0B8C SkipHitCheck
 * WHAT IT DOES: The test of attacks that always hit.
 * HOW: Does nothing.
 * Entry: nothing. Exit: nothing.
 */
void SkipHitCheck(void)
{
}

/*
 * @routine battle 800B0B94 GetActorEvade
 * WHAT IT DOES: Gives how well an actor evades a blow.
 * HOW: A quarter of a party member's speed is added to its evade. The bonus the actor has won in battle comes on top.
 * Entry: the actor. Exit: the evade in percent.
 */
s32 GetActorEvade(s32 actor)
{
    s32 evade;

    if (actor < FIRST_ENEMY) {
        evade = actorValues[actor].speed / 4 + actorValues[actor].evade;
    } else {
        evade = actorValues[actor].evade;
    }
    return ApplyStatBonus(actor, evade, 4);
}

/*
 * @routine battle 800B0C14 CheckAttackFromBehind
 * WHAT IT DOES: Finds out whether a target is hit from behind.
 * HOW: Finds the group in which each of the two stands. An attacker in the middle first turns to the group of its
 *      target. When both then look the same way and stand in different groups, the hit comes from behind and the
 *      target will have to turn.
 * Entry: nothing. Exit: nothing; the attacker may be turned, and the facing flags of the attack are set.
 */
void CheckAttackFromBehind(void)
{
    s32 i;
    s32 attacker_group;
    s32 target_group;
    s32 one_way;
    s32 attacker;
    s32 target;
    s32 turned;
    s32 before;
    s32 group;
    s32 turn;

    attacker_group = 0;
    target_group = 0;
    one_way = 0;
    attacker = 1 << currentAttack->attacker;
    target = 1 << currentAttack->target;
    turned = 0;
    if (battleScriptVars.battleActors[currentAttack->attacker].flags & TURNED) {
        turned |= attacker;
    }
    if (battleScriptVars.battleActors[currentAttack->target].flags & TURNED) {
        turned |= target;
    }
    before = turned;
    for (i = 0; i < 3; i++) {
        group = battleSetup.targetGroups[i];
        if (group & attacker) {
            attacker_group = i;
        }
        if (group & target) {
            target_group = i;
        }
    }
    if (attacker_group == 1) {
        turn = 0;
        switch (target_group) {
        case 0:
            turn = 1;
        case 2:
            if (turned & attacker) {
                turn ^= 1;
            }
            if (turn) {
                turned ^= attacker;
            }
        }
    }
    if (attacker & turned) {
        one_way ^= 1;
    }
    if (target & turned) {
        one_way ^= 1;
    }
    if (attacker_group != target_group && !one_way) {
        currentAttack->facingFlags |= 1;
        turned ^= target;
    }
    turned ^= before;
    if (turned & attacker) {
        battleScriptVars.battleActors[currentAttack->attacker].flags ^= TURNED;
    }
    if (turned & target) {
        currentAttack->facingFlags |= 2;
    }
}

/*
 * @routine battle 800B0DF8 TurnHitTarget
 * WHAT IT DOES: Turns a target round that was hit from behind.
 * HOW: Only when the test of the sides has asked for it.
 * Entry: nothing. Exit: nothing.
 */
void TurnHitTarget(void)
{
    if (currentAttack->facingFlags & 2) {
        battleScriptVars.battleActors[currentAttack->target].flags ^= TURNED;
    }
}

/*
 * @routine battle 800B0E5C LowerChanceByFury
 * WHAT IT DOES: Lowers the chance to hit of an attacker in fury.
 * HOW: Takes three tenths off. A chance of 255 or more, which always hits, stays.
 * Entry: the chance. Exit: the chance.
 */
s32 LowerChanceByFury(s32 chance)
{
    if (chance < SURE && currentAttack->attackerStatus & FURY) {
        chance -= chance * 3 / 10;
    }
    return chance;
}
