/* The rules that work out how much damage an attack does. A table of the formula names them. */
#include "ff7.h"
#include "attack.h"

#define DICE 6
#define SIDES 6

extern s32 BattleRandomByte(void);
extern s32 BattleRandomBelow(s32 limit);

/*
 * @routine battle 800AD73C ApplyBarrierToDamage
 * WHAT IT DOES: Halves the damage at a barrier and adds the action's bonus.
 * HOW: The one barrier is for blows, the other for magic. The hit remembers that it was there. The bonus is a
 *      percentage.
 * Entry: the damage. Exit: the damage.
 */
s32 ApplyBarrierToDamage(s32 damage)
{
    if (currentAttack->attackFlags & IS_MAGIC) {
        if (currentAttack->targetStatus & MAGIC_BARRIER) {
            currentAttack->resultFlags |= MAGIC_BARRIER_SEEN;
        }
    } else if (currentAttack->targetStatus & BARRIER) {
        currentAttack->resultFlags |= BARRIER_SEEN;
    }
    if (currentAttack->resultFlags & (BARRIER_SEEN | MAGIC_BARRIER_SEEN)) {
        damage /= 2;
    }
    if (currentAttack->powerBonusPercent) {
        damage += damage * currentAttack->powerBonusPercent / 100;
    }
    return damage;
}

/*
 * @routine battle 800AD804 SpreadDamageOverTargets
 * WHAT IT DOES: Lowers the damage of an attack on several targets.
 * HOW: A repeated action does half. Else it is two thirds, unless there is one target, the target flags have
 *      0x80, or the caller says it does not count.
 * Entry: the damage, not 0 for no loss. Exit: the damage.
 */
s32 SpreadDamageOverTargets(s32 damage, s32 whole)
{
    if (!whole && (currentAttack->targetCount < 2 || currentAttack->targetFlags & 0x80)) {
        whole = 1;
    }
    if (currentAttack->repeatHitsLeft) {
        damage >>= 1;
    } else if (!whole) {
        damage = damage * 2 / 3;
    }
    return damage;
}

/*
 * @routine battle 800AD890 LowerDamageBySadness
 * WHAT IT DOES: Lowers the damage a sad target takes.
 * HOW: By three tenths.
 * Entry: the damage. Exit: the damage.
 */
s32 LowerDamageBySadness(s32 damage)
{
    if (currentAttack->targetStatus & SAD) {
        damage -= damage * 3 / 10;
    }
    return damage;
}

/*
 * @routine battle 800AD8DC VaryDamage
 * WHAT IT DOES: Varies the damage a little.
 * HOW: Multiplies it by a random number from 3841 to 4096 over 4096. It is never less than 1.
 * Entry: the damage. Exit: the damage.
 */
s32 VaryDamage(s32 damage)
{
    damage = damage * (BattleRandomByte() + 0xF01) >> 12;
    if (!damage) {
        damage = 1;
    }
    return damage;
}

/*
 * @routine battle 800AD924 SetNoDamage
 * WHAT IT DOES: Rule: no damage.
 * HOW: Marks the hit as one without a number.
 * Entry: nothing. Exit: nothing.
 */
void SetNoDamage(void)
{
    currentAttack->resultFlags |= NO_NUMBER;
}

/*
 * @routine battle 800AD944 CalcPhysicalDamage
 * WHAT IT DOES: Rule: the damage of a blow.
 * HOW: The attack value grows with the level, then come the target's defence and the power. A critical hit
 *      doubles it and berserk adds half. The back row of the target halves it, and the attacker's own when the
 *      weapon needs to be near. Then come defending, a hit from behind, frog, sadness, several targets and the
 *      barrier. A small attacker does 1.
 * Entry: nothing. Exit: nothing; the damage is in the work record.
 */
void CalcPhysicalDamage(void)
{
    s32 base;
    s32 stat;
    s32 damage;
    s32 far;
    s32 level;

    if (!(currentAttack->attackFlags & NOT_CRITICAL)) {
        currentAttack->damageFlags |= CRITICAL;
    }
    stat = currentAttack->attackStat;
    level = currentAttack->attackerLevel;
    base = level * stat / 32 * ((level + stat) / 32) + stat;
    damage = base * (512 - currentAttack->targetDefense) * currentAttack->power / 0x2000;
    if (currentAttack->damageFlags & CRITICAL) {
        damage *= 2;
    }
    if (currentAttack->attackerStatus & BERSERK) {
        damage += damage * 2;
        damage >>= 1;
    }
    far = 0;
    if (battleScriptVars.battleActors[currentAttack->target].flags & 0x40) {
        far = 1;
    }
    if (currentAttack->targetFlags & 0x20 || currentAttack->effectKind == 32) {
        if (battleScriptVars.battleActors[currentAttack->attacker].flags & 0x40) {
            far = 1;
        }
    } else {
        far = 0;
    }
    if (far) {
        damage /= 2;
    }
    if (battleScriptVars.battleActors[currentAttack->target].flags & 0x20) {
        damage /= 2;
    }
    if (currentAttack->facingFlags & 1) {
        damage = damage * battleScriptVars.battleActors[currentAttack->target].backDamageRate >> 3;
    }
    if (currentAttack->attackerStatus & FROG) {
        damage >>= 2;
    }
    damage = LowerDamageBySadness(damage);
    damage = SpreadDamageOverTargets(damage, 0);
    damage = ApplyBarrierToDamage(damage);
    if (currentAttack->attackerStatus & SMALL) {
        damage = 0;
    }
    damage = VaryDamage(damage);
    currentAttack->damage = damage;
}

/*
 * @routine battle 800ADBBC CalcMagicDamage
 * WHAT IT DOES: Rule: the damage of magic.
 * HOW: Six times the magic value and the level together, then the target's defence and the power, sadness,
 *      several targets, unless the magic always hits all, and the barrier.
 * Entry: nothing. Exit: nothing.
 */
void CalcMagicDamage(void)
{
    s32 base;
    s32 damage;
    s32 whole;

    whole = (currentAttack->targetFlags & 0xC) == 4;
    base = (currentAttack->attackStat + currentAttack->attackerLevel) * 6;
    damage = base * (512 - currentAttack->targetDefense) * currentAttack->power / 0x2000;
    damage = LowerDamageBySadness(damage);
    damage = SpreadDamageOverTargets(damage, whole);
    damage = ApplyBarrierToDamage(damage);
    damage = VaryDamage(damage);
    currentAttack->damage = damage;
}

/*
 * @routine battle 800ADC70 CalcShareOfPoints
 * WHAT IT DOES: Rule: a share of the HP or MP the target has.
 * HOW: The power counts in 32nds. A repeated action takes half.
 * Entry: nothing. Exit: nothing.
 */
void CalcShareOfPoints(void)
{
    s32 damage;

    if (currentAttack->attackFlags & ON_HP) {
        damage = battleScriptVars.battleActors[currentAttack->target].hp;
    } else {
        damage = battleScriptVars.battleActors[currentAttack->target].mp;
    }
    damage = damage * currentAttack->power / 32;
    if (currentAttack->repeatHitsLeft) {
        damage >>= 1;
    }
    currentAttack->damage = damage;
}

/*
 * @routine battle 800ADD2C CalcShareOfMaxPoints
 * WHAT IT DOES: Rule: a share of the most HP or MP the target can have.
 * HOW: The power counts in 32nds. A repeated action takes half.
 * Entry: nothing. Exit: nothing.
 */
void CalcShareOfMaxPoints(void)
{
    s32 damage;

    if (currentAttack->attackFlags & ON_HP) {
        damage = battleScriptVars.battleActors[currentAttack->target].maxHp;
    } else {
        damage = battleScriptVars.battleActors[currentAttack->target].maxMp;
    }
    damage = damage * currentAttack->power / 32;
    if (currentAttack->repeatHitsLeft) {
        damage >>= 1;
    }
    currentAttack->damage = damage;
}

/*
 * @routine battle 800ADDE8 CalcHealing
 * WHAT IT DOES: Rule: the points a cure gives.
 * HOW: Six times the magic value and the level together, and 22 times the power. The defence does not count.
 * Entry: nothing. Exit: nothing.
 */
void CalcHealing(void)
{
    s32 damage;

    damage = (currentAttack->attackStat + currentAttack->attackerLevel) * 6 + currentAttack->power * 22;
    damage = SpreadDamageOverTargets(damage, 0);
    damage = ApplyBarrierToDamage(damage);
    currentAttack->damage = VaryDamage(damage);
}

/*
 * @routine battle 800ADE5C CalcFixedDamage
 * WHAT IT DOES: Rule: a fixed damage.
 * HOW: Twenty times the power.
 * Entry: nothing. Exit: nothing.
 */
void CalcFixedDamage(void)
{
    s32 damage;

    damage = currentAttack->power * 20;
    currentAttack->damage = damage;
}

/*
 * @routine battle 800ADE84 CalcPowerAgainstDefence
 * WHAT IT DOES: Rule: the power against the target's defence alone.
 * HOW: The power times 512 less the defence, over 32, varied a little.
 * Entry: nothing. Exit: nothing.
 */
void CalcPowerAgainstDefence(void)
{
    s32 damage;

    damage = currentAttack->power * (512 - currentAttack->targetDefense) / 32;
    currentAttack->damage = VaryDamage(damage);
}

/*
 * @routine battle 800ADED8 SetFullRecovery
 * WHAT IT DOES: Rule: full recovery.
 * HOW: Sets it as the element's result; a target that turns the attack round dies.
 * Entry: nothing. Exit: nothing.
 */
void SetFullRecovery(void)
{
    if (currentAttack->elementResult & 0x40) {
        currentAttack->elementResult = 1;
    } else {
        currentAttack->elementResult = 0x80;
    }
}

/*
 * @routine battle 800ADF04 CalcThrownWeaponDamage
 * WHAT IT DOES: Rule: the damage of a thrown weapon.
 * HOW: As a blow, with twice the thrown weapon's power as the attack value.
 * Entry: nothing. Exit: nothing.
 */
void CalcThrownWeaponDamage(void)
{
    currentAttack->attackStat = currentAttack->thrownWeaponPower * 2;
    CalcPhysicalDamage();
}

/*
 * @routine battle 800ADF38 CalcDamageSharedByTargets
 * WHAT IT DOES: Rule: the power is shared out among the targets.
 * HOW: Divides it by their number and rounds up.
 * Entry: nothing. Exit: nothing.
 */
void CalcDamageSharedByTargets(void)
{
    s32 damage;
    s32 power;
    s32 targets;

    targets = CountBits(currentAttack->targetMask);
    damage = 0;
    if (targets) {
        power = currentAttack->power - 1;
        damage = (power + targets) / targets;
    }
    currentAttack->damage = damage;
}

/*
 * @routine battle 800ADFC0 CalcAttackerHpDamage
 * WHAT IT DOES: Rule: as much damage as the attacker has HP.
 * HOW: Takes the HP its gauge shows.
 * Entry: nothing. Exit: nothing.
 */
void CalcAttackerHpDamage(void)
{
    currentAttack->damage = battleWork.actorTimers[currentAttack->attacker].shownHp;
}

/*
 * @routine battle 800ADFF4 CalcAttackerLostHpDamage
 * WHAT IT DOES: Rule: as much damage as the attacker has lost HP.
 * HOW: The most HP less those its gauge shows.
 * Entry: nothing. Exit: nothing.
 */
void CalcAttackerLostHpDamage(void)
{
    currentAttack->damage = battleScriptVars.battleActors[currentAttack->attacker].maxHp - battleWork.actorTimers[currentAttack->attacker].shownHp;
}

/*
 * @routine battle 800AE050 EmptyDamageRuleA
 * WHAT IT DOES: Rule: nothing, the first of six empty ones.
 * HOW: Returns at once.
 * Entry: nothing. Exit: nothing.
 */
void EmptyDamageRuleA(void)
{
}

/*
 * @routine battle 800AE058 EmptyDamageRuleB
 * WHAT IT DOES: Rule: nothing, the second of six empty ones.
 * HOW: Returns at once.
 * Entry: nothing. Exit: nothing.
 */
void EmptyDamageRuleB(void)
{
}

/*
 * @routine battle 800AE060 EmptyDamageRuleC
 * WHAT IT DOES: Rule: nothing, the third of six empty ones.
 * HOW: Returns at once.
 * Entry: nothing. Exit: nothing.
 */
void EmptyDamageRuleC(void)
{
}

/*
 * @routine battle 800AE068 EmptyDamageRuleD
 * WHAT IT DOES: Rule: nothing, the fourth of six empty ones.
 * HOW: Returns at once.
 * Entry: nothing. Exit: nothing.
 */
void EmptyDamageRuleD(void)
{
}

/*
 * @routine battle 800AE070 EmptyDamageRuleE
 * WHAT IT DOES: Rule: nothing, the fifth of six empty ones.
 * HOW: Returns at once.
 * Entry: nothing. Exit: nothing.
 */
void EmptyDamageRuleE(void)
{
}

/*
 * @routine battle 800AE078 EmptyDamageRuleF
 * WHAT IT DOES: Rule: nothing, the last of six empty ones.
 * HOW: Returns at once.
 * Entry: nothing. Exit: nothing.
 */
void EmptyDamageRuleF(void)
{
}

/*
 * @routine battle 800AE080 CalcDiceDamage
 * WHAT IT DOES: Rule: the damage of a throw of dice.
 * HOW: One die for each ten levels, from two to six. The sum of the eyes counts a hundredfold, once more for
 *      every die that shows the same number. The dice are noted for the picture, two in a byte, 15 for none.
 * Entry: nothing. Exit: nothing.
 */
void CalcDiceDamage(void)
{
    s32 j;
    s32 same;
    s32 next;
    s32 eyes;
    s32 thrown[8];
    s32 i;
    s32 total;
    s32 best;
    s32 dice;

    dice = currentAttack->attackerLevel / 10;
    if (dice < 2) {
        dice = 2;
    }
    if (dice > DICE) {
        dice = DICE;
    }
    for (i = 0; i < 4; i++) {
        battleSetup.slotResults[i] = 255;
    }
    total = 0;
    for (i = 0; i < dice; i++) {
        eyes = BattleRandomBelow(SIDES);
        thrown[i] = eyes;
        next = total + 1;
        total = next + eyes;
        if (i & 1) {
            battleSetup.slotResults[i / 2] = eyes * 16 | battleSetup.slotResults[i / 2] & 0xF;
        } else {
            battleSetup.slotResults[i / 2] = eyes | 0xF0;
        }
        NextRandomStream();
    }
    best = 0;
    for (i = 0; i < SIDES; i++) {
        same = 0;
        for (j = 0; j < dice; j++) {
            if (thrown[j] == i) {
                same++;
            }
        }
        if (best < same) {
            best = same;
        }
    }
    total *= best * 100;
    currentAttack->damage = total;
}

/*
 * @routine battle 800AE234 CalcEscapeCountDamage
 * WHAT IT DOES: Rule: as much damage as the party has run away from battles.
 * HOW: Puts the count together from its two bytes in the save data.
 * Entry: nothing. Exit: nothing.
 */
void CalcEscapeCountDamage(void)
{
    s32 damage;

    damage = savedGame.escapeCount + savedGame.escapeCountHigh * 256;
    currentAttack->damage = damage;
}

/*
 * @routine battle 800AE25C CalcAllButOneHp
 * WHAT IT DOES: Rule: leaves the target 1 HP.
 * HOW: The damage is one less than its HP.
 * Entry: nothing. Exit: nothing.
 */
void CalcAllButOneHp(void)
{
    currentAttack->damage = battleScriptVars.battleActors[currentAttack->target].hp - 1;
}

/*
 * @routine battle 800AE2A0 CalcPlayTimeDamage
 * WHAT IT DOES: Rule: the time played as a number.
 * HOW: The hours times 100 and the minutes.
 * Entry: nothing. Exit: nothing.
 */
void CalcPlayTimeDamage(void)
{
    s32 minutes;

    minutes = savedGame.playSeconds / 60;
    currentAttack->damage = minutes / 60 * 100 + minutes % 60;
}

/*
 * @routine battle 800AE318 CalcKillCountDamage
 * WHAT IT DOES: Rule: ten points for every enemy the target has killed.
 * HOW: Only a party member has such a count.
 * Entry: nothing. Exit: nothing.
 */
void CalcKillCountDamage(void)
{
    SavedCharacter *character;
    s32 kills;

    kills = 0;
    if (currentAttack->target < PARTY) {
        character = battleWork.partyActors[currentAttack->target].character;
        kills = character->kills;
    }
    currentAttack->damage = kills * 10;
}

/*
 * @routine battle 800AE378 CalcMateriaCountDamage
 * WHAT IT DOES: Rule: 1111 points for every materia the target wears.
 * HOW: Counts the eight places of the weapon and of the armour.
 * Entry: nothing. Exit: nothing.
 */
void CalcMateriaCountDamage(void)
{
    SavedCharacter *character;
    s32 i;
    s32 count;

    count = 0;
    if (currentAttack->target < PARTY) {
        character = battleWork.partyActors[currentAttack->target].character;
        for (i = 0; i < 8; i++) {
            if (character->weaponMateria[i] != -1) {
                count++;
            }
            if (character->armorMateria[i] != -1) {
                count++;
            }
        }
    }
    currentAttack->damage = count * 1111;
}
