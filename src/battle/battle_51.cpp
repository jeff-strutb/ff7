#include "game.h"

/* WHAT IT DOES: Decides whether a physical attack hits its target.
 * HOW: First works out from which side the target is hit. A hit from behind, an element rule
 *      that always applies or a target that cannot move sets the chance to 255. A target that
 *      sleeps, is confused or is manipulated is also marked to lose that status. Otherwise the
 *      chance is the hit chance plus a quarter of the attacker's speed bonus and the attacker's
 *      defence rate, minus the target's. Any chance below 1 becomes 1. A lucky roll of the
 *      attacker sets it to 255, and a lucky roll of a party target against an enemy sets it to
 *      0. The attack hits when a random number from 1 to 100 is below the chance.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the attack is marked as missed, or the target may turn round. */
/* @implements 0x005DDB20 ff7 CheckPhysicalHit */
void CheckPhysicalHit(void)
{
    int attackerTimers;
    int weaponChance;
    int targetTimers;
    int attackerRate;
    int targetRate;
    BattleActor *user;
    int hitRoll;
    int mySpeedBonus;
    int targetState;
    int chanceRoll;
    int chance;

    attackerTimers = currentAttack->attacker * 68 + (int)&actorTimers[0].timeStep;
    targetTimers = currentAttack->target * 68 + (int)&actorTimers[0].timeStep;
    user = &battleActors[currentAttack->attacker];
    targetState = currentAttack->target * 104 + (int)&battleActors[0].statuses;
    CheckAttackFromBehind();
    chance = -1;
    if (currentAttack->facingFlags & 1) {
        chance = 255;
    }
    if (currentAttack->elementResult & 0x63) {
        chance = 255;
    }
    if (currentAttack->targetStatus & 0x2404445) {
        if (currentAttack->targetStatus & 4) {
            currentAttack->statusRemoved |= 4;
        }
        if (currentAttack->targetStatus & 0x40) {
            currentAttack->statusRemoved |= 0x40;
        }
        if (currentAttack->targetStatus & 0x400000) {
            currentAttack->statusRemoved |= 0x400000;
        }
        chance = 255;
    }
    if (currentAttack->resultFlags & 0x20) {
        chance = 255;
    }
    mySpeedBonus = ApplyStatBonus(currentAttack->attacker, user->speed, 5);
    weaponChance = currentAttack->hitChance + mySpeedBonus / 4;
    attackerRate = GetActorEvade(currentAttack->attacker);
    targetRate = GetActorEvade(currentAttack->target);
    if (chance == -1) {
        chance = weaponChance + attackerRate - targetRate;
        chance = LowerChanceByFury(chance);
    }
    if (chance <= 0) {
        chance = 1;
    }
    chanceRoll = BattleRandomBelow(100);
    if (chanceRoll < battleActors[currentAttack->attacker].luck / 4) {
        chance = 255;
    } else if (currentAttack->attacker >= 4 && (currentAttack->target < 3 && chanceRoll < battleActors[currentAttack->target].luck / 4)) {
        chance = 0;
    }
    hitRoll = AiRandomPercent();
    if (hitRoll < chance) {
        TurnHitTarget();
    } else {
        currentAttack->resultFlags |= 1;
    }
}

/* WHAT IT DOES: Decides whether a magic attack hits its target.
 * HOW: An attack with a chance of 255, an element rule that always applies, a reflecting target
 *      or a target that cannot move and gets no status is hit without a roll. Otherwise the
 *      chance may be lowered by fury. The attack misses when a roll is below the target's magic
 *      evade, or when a second roll from 1 to 100 reaches the chance plus the level difference,
 *      for which the target's level counts half.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the attack is marked as missed when it fails. */
/* @implements 0x005DDDCE ff7 CheckMagicHit */
void CheckMagicHit(void)
{
    int percent;
    int evadeRoll;
    int levelDifference;
    int chance;

    chance = currentAttack->hitChance;
    levelDifference = currentAttack->attackerLevel - battleActors[currentAttack->target].level / 2;
    evadeRoll = BattleRandomBelow(100);
    percent = BattleRandomBelow(100) + 1;
    if (chance >= 255) {
    } else if (currentAttack->elementResult & 0x63) {
    } else if (!(currentAttack->attackFlags & 0x200) && currentAttack->targetStatus & 0x40000) {
    } else if (!currentAttack->statusInflicted && currentAttack->targetStatus & 0x2004445) {
    } else {
        chance = LowerChanceByFury(chance);
        if (evadeRoll < battleActors[currentAttack->target].magicEvade || percent >= chance + levelDifference) {
            currentAttack->resultFlags |= 1;
        }
    }
}

/* WHAT IT DOES: Decides whether an attack that hits is a critical one.
 * HOW: The status that makes every hit lucky gives a chance of 255. Otherwise the chance is a
 *      quarter of the attacker's level plus luck minus the target's level, and for a party
 *      member the critical bonus of the weapon is added.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the critical mark of the attack may be set. */
/* @implements 0x005DDEFE ff7 CheckCriticalHit */
void CheckCriticalHit(void)
{
    int attackerTimers;
    int criticalRoll;
    int targetTimers;
    int chance;

    attackerTimers = currentAttack->attacker * 68 + (int)&actorTimers[0].timeStep;
    targetTimers = currentAttack->target * 68 + (int)&actorTimers[0].timeStep;
    if (currentAttack->resultFlags & 1) {
    } else {
        if (currentAttack->attackerStatus & 0x40000000) {
            chance = 255;
        } else {
            chance = (currentAttack->attackerLevel + battleActors[currentAttack->attacker].luck - battleActors[currentAttack->target].level) / 4;
            if (currentAttack->attacker < 3) {
                chance += partyWeapons[currentAttack->attacker].criticalBonus;
            }
        }
        criticalRoll = AiRandomPercent();
        if (criticalRoll <= chance) {
            currentAttack->damageFlags |= 2;
        }
    }
}

/* WHAT IT DOES: Decides the hit of an attack that only works on targets of certain levels.
 * HOW: The hit rate of the attack is used as the number the target's level must be divisible
 *      by. With a rate of 0 the attack always hits.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the attack is marked as missed when there is a remainder. */
/* @implements 0x005DDFFA ff7 CheckLevelDivisibleHit */
void CheckLevelDivisibleHit(void)
{
    if (currentAttack->hitRate && currentAttack->targetLevel % currentAttack->hitRate) {
        currentAttack->resultFlags |= 1;
    }
}

/* WHAT IT DOES: Decides whether a party member takes control of an enemy.
 * HOW: It can only work on an enemy that no party member controls yet, whose turn gauge runs
 *      and whose elements do not stop it, and only when the attacker controls no other. The
 *      chance is the attacker's level plus 50 minus the target's level. It falls to four fifths
 *      with several targets and to half for repeated hits. A target whose elements let every
 *      hit land gives 255, and accessory effect 5 lifts the chance to at least 100. On success
 *      the enemy is noted for the attacker and a message with its name is queued.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the enemy is controlled, or the attack is marked as missed. */
/* @implements 0x005DE040 ff7 TryManipulateEnemy */
void TryManipulateEnemy(void)
{
    int oneChance;
    int enemy;
    int member;
    s16 messageValues[2];
    int theSucceeded;

    theSucceeded = 0;
    enemy = currentAttack->target;
    for (member = 0; member < 3; member++) {
        if (partyActors[member].manipulatedEnemy == enemy) {
            break;
        }
    }
    if (member == 3 && (enemy >= 4 && (currentAttack->attacker < 3 && (!partyActors[currentAttack->attacker].manipulatedEnemy && (!(currentAttack->targetStatus & 0x400000) && (actorTimers[enemy].gaugeStep && !(currentAttack->elementResult & 0x20))))))) {
        oneChance = currentAttack->attackerLevel + 50 - currentAttack->targetLevel;
        if (oneChance < 0) {
            oneChance = 0;
        }
        if (currentAttack->targetCount > 1) {
            oneChance = oneChance * 4 / 5;
        }
        if (currentAttack->repeatHitsLeft) {
            oneChance >>= 1;
        }
        if (currentAttack->elementResult & 2) {
            oneChance = 255;
        }
        if (actorTimers[currentAttack->attacker].accessoryEffect == 5 && oneChance < 100) {
            oneChance = 100;
        }
        if (BattleRandomBelow(100) < oneChance) {
            theSucceeded = 1;
        }
    }
    if (theSucceeded) {
        messageValues[0] = enemy;
        messageValues[1] = 0xffff;
        if (actorTimers[enemy].sameKindNumber != 255) {
            messageValues[1] = actorTimers[enemy].sameKindNumber;
        }
        partyActors[currentAttack->attacker].manipulatedEnemy = enemy;
        ShowBattleTextWithValues(currentAttack->attacker, 90, 1, (u16 *)messageValues);
        currentAttack->closingText = -1;
    } else {
        currentAttack->resultFlags |= 1;
    }
}

/* WHAT IT DOES: Does nothing.
 * HOW: Stands at three places of the table of hit rules, so attacks with those rules always
 *      hit.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005DE25C ff7 SkipHitCheck */
void SkipHitCheck(void)
{
}

/* WHAT IT DOES: Gives the evade value of an actor for a physical attack.
 * HOW: Actors below 4 get a quarter of their speed added to their evade. The value is then
 *      changed by the bonus of kind 4.
 * Entry: the actor.
 * Exit: the evade value. */
/* @implements 0x005DE261 ff7 GetActorEvade */
int GetActorEvade(int actor)
{
    int value;

    if (actor < 4) {
        value = battleActors[actor].speed / 4 + battleActors[actor].evade;
    } else {
        value = battleActors[actor].evade;
    }
    value = ApplyStatBonus(actor, value, 4);
    return value;
}

/* WHAT IT DOES: Works out whether an attack comes from behind, and who has to turn round for
 *      it.
 * HOW: Finds the target groups of attacker and target and which way both face. An attacker in
 *      the middle group turns towards its target first. When both are in different groups and
 *      face the same way, the target is hit from behind and will turn round afterwards.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the attacker may be turned, and the facing flags of the attack are set. */
/* @implements 0x005DE2C6 ff7 CheckAttackFromBehind */
void CheckAttackFromBehind(void)
{
    int mustTurn;
    int members;
    int facesOther;
    int groupIndex;
    int targetBit;
    int facing;
    int otherGroup;
    int attackerGroup;
    int attackerBit;
    int theOldFacing;

    attackerGroup = 0;
    otherGroup = 0;
    facesOther = 0;
    attackerBit = 1 << currentAttack->attacker;
    targetBit = 1 << currentAttack->target;
    facing = 0;
    if (battleActors[currentAttack->attacker].flags & 0x80) {
        facing |= attackerBit;
    }
    if (battleActors[currentAttack->target].flags & 0x80) {
        facing |= targetBit;
    }
    theOldFacing = facing;
    for (groupIndex = 0; groupIndex < 3; groupIndex++) {
        members = targetGroups[groupIndex];
        if (members & attackerBit) {
            attackerGroup = groupIndex;
        }
        if (members & targetBit) {
            otherGroup = groupIndex;
        }
    }
    if (attackerGroup == 1) {
        mustTurn = 0;
        switch (otherGroup) {
        case 0:
            mustTurn = 1;
        case 2:
            if (facing & attackerBit) {
                mustTurn ^= 1;
            }
            if (mustTurn) {
                facing ^= attackerBit;
            }
        }
    }
    if (attackerBit & facing) {
        facesOther ^= 1;
    }
    if (targetBit & facing) {
        facesOther ^= 1;
    }
    if (attackerGroup != otherGroup && !facesOther) {
        currentAttack->facingFlags |= 1;
        facing ^= targetBit;
    }
    facing ^= theOldFacing;
    if (facing & attackerBit) {
        battleActors[currentAttack->attacker].flags ^= 0x80;
    }
    if (facing & targetBit) {
        currentAttack->facingFlags |= 2;
    }
}

/* WHAT IT DOES: Turns the target of a physical hit round when it has to face its attacker.
 * HOW: Flips the facing bit of the target when the attack has the turn mark.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the target's flags are changed. */
/* @implements 0x005DE4AB ff7 TurnHitTarget */
void TurnHitTarget(void)
{
    if (currentAttack->facingFlags & 2) {
        battleActors[currentAttack->target].flags ^= 0x80;
    }
}

/* WHAT IT DOES: Lowers a hit chance when the attacker is in fury.
 * HOW: Takes three tenths off a chance below 255.
 * Entry: the chance.
 * Exit: the chance, lowered or not. */
/* @implements 0x005DE4F2 ff7 LowerChanceByFury */
int LowerChanceByFury(int chance)
{
    if (chance < 255 && currentAttack->attackerStatus & 0x20) {
        chance -= chance * 3 / 10;
    }
    return chance;
}
