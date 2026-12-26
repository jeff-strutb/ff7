#include "game.h"

/* WHAT IT DOES: Damage rule of attacks that do no damage.
 * HOW: Marks the hit so that no points are shown.
 * Entry: nothing.
 * Exit: nothing; the result flags of the attack are changed. */
/* @implements 0x005DE530 ff7 SetNoDamage */
void SetNoDamage(void)
{
    currentAttack->resultFlags |= 2;
}

/* WHAT IT DOES: Works out the damage of a physical attack.
 * HOW: Without flag 0x2000 the attack always counts as critical. The base grows with the attack
 *      value and with the level. It is multiplied by the power and by 512 minus the target's
 *      defence, then divided by 0x2000. A critical hit doubles it and berserk gives half as
 *      much again. It is halved when the target stands in the back row, or when the attacker
 *      does and the attack is a short range one or an enemy's; the row counts only for those
 *      attacks. A defending target halves it. A hit from behind uses the target's own rate in
 *      eighths, and a frog does a quarter. Then follow sadness, several targets, barriers and
 *      chance. A small attacker does no damage, which the last step turns into 1.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DE54F ff7 CalcPhysicalDamage */
void CalcPhysicalDamage(void)
{
    int base;
    int attack;
    int points;
    int rowHalves;
    int level;

    if (!(currentAttack->attackFlags & 0x2000)) {
        currentAttack->damageFlags |= 2;
    }
    attack = currentAttack->attackStat;
    level = currentAttack->attackerLevel;
    base = level * attack / 32 * ((level + attack) / 32) + attack;
    points = base * (512 - currentAttack->targetDefense) * currentAttack->power / 0x2000;
    if (currentAttack->damageFlags & 2) {
        points *= 2;
    }
    if (currentAttack->attackerStatus & 0x800000) {
        points *= 3;
        points >>= 1;
    }
    rowHalves = 0;
    if (battleActors[currentAttack->target].flags & 0x40) {
        rowHalves = 1;
    }
    if (currentAttack->targetFlags & 0x20 || currentAttack->effectKind == 32) {
        if (battleActors[currentAttack->attacker].flags & 0x40) {
            rowHalves = 1;
        }
    } else {
        rowHalves = 0;
    }
    if (rowHalves) {
        points /= 2;
    }
    if (battleActors[currentAttack->target].flags & 0x20) {
        points /= 2;
    }
    if (currentAttack->facingFlags & 1) {
        points = points * battleActors[currentAttack->target].backDamageRate >> 3;
    }
    if (currentAttack->attackerStatus & 0x800) {
        points >>= 2;
    }
    points = LowerDamageBySadness(points);
    points = SpreadDamageOverTargets(points, 0);
    points = ApplyBarrierToDamage(points);
    if (currentAttack->attackerStatus & 0x1000) {
        points = 0;
    }
    points = VaryDamage(points);
    currentAttack->damage = points;
}

/* WHAT IT DOES: Halves damage for a barrier of the target and adds the attacker's damage bonus.
 * HOW: Attack flag 4 decides whether the barrier against magic or the one against physical
 *      attacks counts. The barrier that worked is noted in the result flags. The bonus
 *      percentage is added afterwards.
 * Entry: the damage.
 * Exit: the changed damage. */
/* @implements 0x005DE79C ff7 ApplyBarrierToDamage */
int ApplyBarrierToDamage(int damage)
{
    if (currentAttack->attackFlags & 4) {
        if (currentAttack->targetStatus & 0x20000) {
            currentAttack->resultFlags |= 0x8000;
        }
    } else if (currentAttack->targetStatus & 0x10000) {
        currentAttack->resultFlags |= 0x4000;
    }
    if (currentAttack->resultFlags & 0xc000) {
        damage /= 2;
    }
    if (currentAttack->powerBonusPercent) {
        damage += damage * currentAttack->powerBonusPercent / 100;
    }
    return damage;
}

/* WHAT IT DOES: Lowers damage when an action hits several targets or is repeated.
 * HOW: A repeated hit does half. Otherwise the damage is cut to two thirds, unless the caller
 *      asks for full damage, there is only one target, or the targets are chosen at random.
 * Entry: the damage, and whether it stays full with several targets.
 * Exit: the changed damage. */
/* @implements 0x005DE864 ff7 SpreadDamageOverTargets */
int SpreadDamageOverTargets(int damage, int keepFull)
{
    if (!keepFull && (currentAttack->targetCount < 2 || currentAttack->targetFlags & 0x80)) {
        keepFull = 1;
    }
    if (currentAttack->repeatHitsLeft) {
        damage >>= 1;
    } else if (!keepFull) {
        damage = damage * 2 / 3;
    }
    return damage;
}

/* WHAT IT DOES: Lowers the damage a sad target takes.
 * HOW: Takes three tenths off.
 * Entry: the damage.
 * Exit: the changed damage. */
/* @implements 0x005DE8C8 ff7 LowerDamageBySadness */
int LowerDamageBySadness(int damage)
{
    if (currentAttack->targetStatus & 0x10) {
        damage -= damage * 3 / 10;
    }
    return damage;
}

/* WHAT IT DOES: Changes damage a little at random.
 * HOW: Multiplies by a random number from 3841 to 4096 and divides by 4096. A result of 0
 *      becomes 1.
 * Entry: the damage.
 * Exit: the changed damage, never 0. */
/* @implements 0x005DE8F8 ff7 VaryDamage */
int VaryDamage(int damage)
{
    damage = damage * (BattleRandomByte() + 0xf01) >> 12;
    if (!damage) {
        damage = 1;
    }
    return damage;
}

/* WHAT IT DOES: Works out the damage of a magic attack.
 * HOW: Six times the sum of attack value and level is multiplied by the power and by 512 minus
 *      the target's defence, then divided by 0x2000. Then follow sadness, several targets,
 *      barriers and chance. An attack that always aims at a whole group keeps its full damage.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DE928 ff7 CalcMagicDamage */
void CalcMagicDamage(void)
{
    int baseDamage;
    int total;
    int wholeGroup;

    wholeGroup = (currentAttack->targetFlags & 0xc) == 4;
    baseDamage = (currentAttack->attackStat + currentAttack->attackerLevel) * 6;
    total = baseDamage * (512 - currentAttack->targetDefense) * currentAttack->power / 0x2000;
    total = LowerDamageBySadness(total);
    total = SpreadDamageOverTargets(total, wholeGroup);
    total = ApplyBarrierToDamage(total);
    total = VaryDamage(total);
    currentAttack->damage = total;
}

/* WHAT IT DOES: Works out damage that is a part of the points the target has left.
 * HOW: Takes HP when attack flag 1 is set and MP otherwise. The power gives the part in
 *      thirty-seconds. A repeated hit does half.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DE9DD ff7 CalcShareOfPoints */
void CalcShareOfPoints(void)
{
    int points;

    if (currentAttack->attackFlags & 1) {
        points = battleActors[currentAttack->target].hp;
    } else {
        points = battleActors[currentAttack->target].mp;
    }
    points = points * currentAttack->power / 32;
    if (currentAttack->repeatHitsLeft) {
        points >>= 1;
    }
    currentAttack->damage = points;
}

/* WHAT IT DOES: Works out damage that is a part of the most points the target can have.
 * HOW: Takes the most HP when attack flag 1 is set and the most MP otherwise. The power gives
 *      the part in thirty-seconds. A repeated hit does half.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEA67 ff7 CalcShareOfMaxPoints */
void CalcShareOfMaxPoints(void)
{
    int points;

    if (currentAttack->attackFlags & 1) {
        points = battleActors[currentAttack->target].maxHp;
    } else {
        points = battleActors[currentAttack->target].maxMp;
    }
    points = points * currentAttack->power / 32;
    if (currentAttack->repeatHitsLeft) {
        points >>= 1;
    }
    currentAttack->damage = points;
}

/* WHAT IT DOES: Works out the points of a healing spell.
 * HOW: Six times the sum of attack value and level plus 22 times the power. The target's
 *      defence does not count. Several targets, barriers and chance change it as they do
 *      damage.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the points of the attack are set. */
/* @implements 0x005DEAF1 ff7 CalcHealing */
void CalcHealing(void)
{
    int points;

    points = (currentAttack->attackStat + currentAttack->attackerLevel) * 6 + currentAttack->power * 22;
    points = SpreadDamageOverTargets(points, 0);
    points = ApplyBarrierToDamage(points);
    currentAttack->damage = VaryDamage(points);
}

/* WHAT IT DOES: Works out damage that depends on the power alone.
 * HOW: Twenty times the power.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEB55 ff7 CalcFixedDamage */
void CalcFixedDamage(void)
{
    int points;

    points = currentAttack->power * 20;
    currentAttack->damage = points;
}

/* WHAT IT DOES: Works out damage from the power and the target's defence, without the
 *      attacker's values.
 * HOW: Multiplies the power by 512 minus the defence, divides by 32 and lets chance change it a
 *      little.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEB7A ff7 CalcPowerAgainstDefence */
void CalcPowerAgainstDefence(void)
{
    int points;

    points = currentAttack->power * (512 - currentAttack->targetDefense) / 32;
    currentAttack->damage = VaryDamage(points);
}

/* WHAT IT DOES: Makes an action restore a target completely.
 * HOW: Sets the element result to full recovery. A target that absorbs the element gets death
 *      instead.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the element result of the attack is set. */
/* @implements 0x005DEBC2 ff7 SetFullRecovery */
void SetFullRecovery(void)
{
    if (currentAttack->elementResult & 0x40) {
        currentAttack->elementResult = 1;
    } else {
        currentAttack->elementResult = 128;
    }
}

/* WHAT IT DOES: Works out the damage of a thrown weapon.
 * HOW: Uses twice the power of the weapon as the attack value and goes on as for a physical
 *      attack.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the attack value and the damage of the attack are set. */
/* @implements 0x005DEBFA ff7 CalcThrownWeaponDamage */
void CalcThrownWeaponDamage(void)
{
    currentAttack->attackStat = currentAttack->thrownWeaponPower * 2;
    CalcPhysicalDamage();
}

/* WHAT IT DOES: Splits the power of an attack evenly over its targets.
 * HOW: Counts the targets and divides, rounding up. Without a target the damage is 0.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEC1A ff7 CalcDamageSharedByTargets */
void CalcDamageSharedByTargets(void)
{
    int points;
    int targets;

    targets = CountBits(currentAttack->targetMask);
    points = 0;
    if (targets) {
        points = (currentAttack->power + targets + (-1)) / targets;
    }
    currentAttack->damage = points;
}

/* WHAT IT DOES: Does as much damage as the attacker has HP.
 * HOW: Takes the HP that the attacker's gauge shows.
 * Entry: nothing.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEC6B ff7 CalcAttackerHpDamage */
void CalcAttackerHpDamage(void)
{
    currentAttack->damage = actorTimers[currentAttack->attacker].shownHp;
}

/* WHAT IT DOES: Does as much damage as the attacker has lost HP.
 * HOW: Takes the HP that the gauge shows from the most HP.
 * Entry: nothing.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEC8E ff7 CalcAttackerLostHpDamage */
void CalcAttackerLostHpDamage(void)
{
    currentAttack->damage = (u32)battleActors[currentAttack->attacker].maxHp - actorTimers[currentAttack->attacker].shownHp;
}

/* WHAT IT DOES: Does nothing.
 * HOW: First of six places in the table of special damage rules that have no rule.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005DECC5 ff7 EmptyDamageRuleA */
void EmptyDamageRuleA(void)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: Second of six places in the table of special damage rules that have no rule.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005DECCA ff7 EmptyDamageRuleB */
void EmptyDamageRuleB(void)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: Third of six places in the table of special damage rules that have no rule.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005DECCF ff7 EmptyDamageRuleC */
void EmptyDamageRuleC(void)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: Fourth of six places in the table of special damage rules that have no rule.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005DECD4 ff7 EmptyDamageRuleD */
void EmptyDamageRuleD(void)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: Fifth of six places in the table of special damage rules that have no rule.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005DECD9 ff7 EmptyDamageRuleE */
void EmptyDamageRuleE(void)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: Sixth of six places in the table of special damage rules that have no rule.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005DECDE ff7 EmptyDamageRuleF */
void EmptyDamageRuleF(void)
{
}

/* WHAT IT DOES: Rolls the dice of the limit break and works out its damage from them.
 * HOW: Throws one die for every ten levels, at least two and at most six. The results are kept
 *      for the picture, two dice in a byte. The damage is the sum of the dice times 100 times
 *      the highest number of equal dice.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the dice and the damage of the attack are set. */
/* @implements 0x005DECE3 ff7 CalcDiceDamage */
void CalcDiceDamage(void)
{
    int j;
    int equalDice;
    int face;
    int dice[8];
    int indexValue;
    int sum;
    int highestCount;
    int diceCount;

    diceCount = currentAttack->attackerLevel / 10;
    if (diceCount < 2) {
        diceCount = 2;
    }
    if (diceCount > 6) {
        diceCount = 6;
    }
    for (indexValue = 0; indexValue < 4; indexValue++) {
        slotResults[indexValue] = 255;
    }
    sum = 0;
    for (indexValue = 0; indexValue < diceCount; indexValue++) {
        face = BattleRandomBelow(6);
        dice[indexValue] = face;
        sum = sum + face + 1;
        if (indexValue & 1) {
            slotResults[indexValue / 2] = face * 16 | slotResults[indexValue / 2] & 0xf;
        } else {
            slotResults[indexValue / 2] = face | 0xf0;
        }
        NextRandomStream();
    }
    highestCount = 0;
    for (indexValue = 0; indexValue < 6; indexValue++) {
        equalDice = 0;
        for (j = 0; j < diceCount; j++) {
            if (dice[j] == indexValue) {
                equalDice++;
            }
        }
        if (highestCount < equalDice) {
            highestCount = equalDice;
        }
    }
    sum *= highestCount * 100;
    currentAttack->damage = sum;
}

/* WHAT IT DOES: Does as much damage as the party has run away from battles.
 * HOW: Puts the count together from its two bytes in the saved game.
 * Entry: nothing.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEE5F ff7 CalcEscapeCountDamage */
void CalcEscapeCountDamage(void)
{
    int escapes;

    escapes = battlesEscapedLow + battlesEscapedHigh * 256;
    currentAttack->damage = escapes;
}

/* WHAT IT DOES: Leaves the target with one HP.
 * HOW: The damage is the target's HP less one.
 * Entry: nothing.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEE8D ff7 CalcAllButOneHp */
void CalcAllButOneHp(void)
{
    currentAttack->damage = (u32)battleActors[currentAttack->target].hp - 1;
}

/* WHAT IT DOES: Turns the play time into the number hours times 100 plus minutes and keeps it
 *      as the damage.
 * HOW: Divides the seconds by 60 and splits the minutes. Nothing in the source calls it by
 *      name; it is reached through the table of special damage rules.
 * Entry: nothing.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEEB4 ff7 CalcPlayTimeDamage */
void CalcPlayTimeDamage(void)
{
    int minutes;

    minutes = playSeconds / 60;
    currentAttack->damage = minutes / 60 * 100 + minutes % 60;
}

/* WHAT IT DOES: Does ten points of damage for each enemy the target has beaten.
 * HOW: Reads the count of the saved character. A target outside the party takes 0.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEEF8 ff7 CalcKillCountDamage */
void CalcKillCountDamage(void)
{
    SavedCharacter *saved;
    int killCount;

    killCount = 0;
    if (currentAttack->target < 3) {
        saved = partyActors[currentAttack->target].character;
        killCount = saved->kills;
    }
    currentAttack->damage = killCount * 10;
}

/* WHAT IT DOES: Does 1111 points of damage for each materia the target wears.
 * HOW: Counts the filled places among the eight of the weapon and the eight of the armour. A
 *      target outside the party takes 0.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is set. */
/* @implements 0x005DEF4D ff7 CalcMateriaCountDamage */
void CalcMateriaCountDamage(void)
{
    SavedCharacter *curCharacter;
    int materia;
    int i;
    int materiaCount;

    materiaCount = 0;
    if (currentAttack->target < 3) {
        curCharacter = partyActors[currentAttack->target].character;
        for (i = 0; i < 8; i++) {
            materia = *(int *)((char *)curCharacter + i * 4 + 64);
            if (materia != -1) {
                materiaCount++;
            }
            materia = *(int *)((char *)curCharacter + i * 4 + 96);
            if (materia != -1) {
                materiaCount++;
            }
        }
    }
    currentAttack->damage = materiaCount * 0x457;
}
