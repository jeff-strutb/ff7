#include "game.h"

/* WHAT IT DOES: Finds the attack that the three slot reels stand for.
 * HOW: Compares the reels with seven combinations. Combination 1 to 6 gives attack 105 to 110,
 *      and no match gives 111. The first combination chooses a toy instead: four random numbers
 *      below 10 and the attacker's level over 21 are added to 4, halved and lowered by 4, which
 *      gives 0 to 15, and attack 56 and up is used with the summon picture. The data of the
 *      attack is then loaded again, with the attacker's script kept and the cost set to 0.
 * Entry: none; reads the reels and the attack being worked out.
 * Exit: nothing; the attack is replaced. */
/* @implements 0x005DF3D0 ff7 RollSlotsLimit */
void RollSlotsLimit(void)
{
    int toyNumber;
    int index;
    int script;

    for (index = 0; index < 7; index++) {
        if (slotResults[0] == slotCombinations[index].firstReel && (secondSlotResult == slotCombinations[index].secondReel && thirdSlotResult == slotCombinations[index].thirdReel)) {
            break;
        }
    }
    if (index) {
        currentAttack->attackId = index + 104;
    } else {
        toyNumber = 4;
        for (index = 0; index < 4; index++) {
            toyNumber += BattleRandomBelow(10);
            NextRandomStream();
        }
        toyNumber += currentAttack->attackerLevel / 21;
        toyNumber /= 2;
        toyNumber -= 4;
        if (toyNumber < 0) {
            toyNumber = 0;
        }
        if (toyNumber > 15) {
            toyNumber = 15;
        }
        currentAttack->attackId = toyNumber + 56;
        currentAttack->effectKind = 3;
    }
    currentAttack->targetFlags = 255;
    currentAttack->actionNameId = currentAttack->attackId;
    script = currentAttack->attackerScript;
    LoadAttackData();
    currentAttack->attackerScript = script;
    currentAttack->mpCost = 0;
}

/* WHAT IT DOES: Gives the acting party member the combined values of the whole party.
 * HOW: Adds up eight attributes, HP and MP of the party slots in use. The attributes are
 *      averaged, raised by a percentage from a table and cut off at 255. The totals are cut off
 *      at the highest values the actor may have. An event is queued for every other member, and
 *      all members in use are marked as merged.
 * Entry: nothing.
 * Exit: nothing; the record of the acting party member is changed and it has no limit level any
 *        more. */
/* @implements 0x005DF547 ff7 MergePartyStats */
void MergePartyStats(void)
{
    int actor;
    int joined;
    int maxHpTotalUsed;
    int mpSum;
    int mpLimitHeld;
    int index;
    int theAttackSum;
    int magicAttackSum;
    int defenceSum;
    int magicDefence;
    int evadeSum;
    int thisMagicEvade;
    int speedSum;
    int theLuckSum;
    int hpSum;
    int oneMaxMpTotal;
    int thisHpLimit;

    joined = 0;
    actor = currentAttack->attacker;
    hpSum = 0;
    mpSum = 0;
    maxHpTotalUsed = 0;
    oneMaxMpTotal = 0;
    thisHpLimit = partyActors[actor].hpLimit;
    mpLimitHeld = *(u16 *)&partyActors[actor].mpLimit;
    for (index = 0; index < 8; index++) {
        *(int *)((char *)&theAttackSum + index * 4) = 0;
    }
    for (index = 0; index < 3; index++) {
        if (battleActors[index].kind != -1) {
            theAttackSum += battleActors[index].attack;
            magicAttackSum += battleActors[index].magicAttack;
            defenceSum += battleActors[index].defense;
            magicDefence += battleActors[index].magicDefense;
            evadeSum += battleActors[index].evade;
            thisMagicEvade += battleActors[index].magicEvade;
            speedSum += battleActors[index].speed;
            theLuckSum += battleActors[index].luck;
            hpSum += (u32)battleActors[index].hp;
            mpSum += battleActors[index].mp;
            maxHpTotalUsed += (u32)battleActors[index].maxHp;
            oneMaxMpTotal += battleActors[index].maxMp;
            if (actor != index) {
                QueueBattleEvent(2, index, 19, 1 << index);
            }
            mergedActors |= 1 << index;
            joined++;
        }
    }
    for (index = 0; index < 8; index++) {
        *(int *)((char *)&theAttackSum + index * 4) /= joined;
        *(int *)((char *)&theAttackSum + index * 4) += *(int *)((char *)&theAttackSum + index * 4) * mergedStatBonuses[index] / 100;
        if (*(int *)((char *)&theAttackSum + index * 4) > 255) {
            *(int *)((char *)&theAttackSum + index * 4) = 255;
        }
    }
    if (hpSum > thisHpLimit) {
        hpSum = thisHpLimit;
    }
    if (maxHpTotalUsed > thisHpLimit) {
        maxHpTotalUsed = thisHpLimit;
    }
    if (mpSum > mpLimitHeld) {
        mpSum = mpLimitHeld;
    }
    if (oneMaxMpTotal > mpLimitHeld) {
        oneMaxMpTotal = mpLimitHeld;
    }
    battleActors[actor].attack = theAttackSum;
    battleActors[actor].magicAttack = magicAttackSum;
    battleActors[actor].defense = defenceSum;
    battleActors[actor].magicDefense = magicDefence;
    battleActors[actor].evade = evadeSum;
    battleActors[actor].magicEvade = thisMagicEvade;
    battleActors[actor].speed = speedSum;
    battleActors[actor].luck = theLuckSum;
    battleActors[actor].hp = hpSum;
    battleActors[actor].mp = mpSum;
    battleActors[actor].maxHp = maxHpTotalUsed;
    battleActors[actor].maxMp = oneMaxMpTotal;
    QueueBattleEvent(2, actor, 24, 1);
    partyActors[actor].limitLevel = 255;
}

/* WHAT IT DOES: Turns Vincent into the monster of his limit break.
 * HOW: Takes confusion, frog and berserk from his statuses, marks him as changed and drops his
 *      command. The number of the monster decides which bonuses he gets and, for the first two,
 *      how much his most HP grows. He is then healed completely.
 * Entry: none; the attacker and the special value of the attack.
 * Exit: nothing; the actor is changed and an event for the new picture is queued. */
/* @implements 0x005DF8CA ff7 StartVincentTransform */
void StartVincentTransform(void)
{
    int actor;

    actor = currentAttack->attacker;
    battleActors[actor].flags |= 0x10;
    battleActors[actor].statuses &= ~0x800840;
    actorTimers[actor].flags |= 8;
    QueueBattleCommand(actor, 0, -1, 0, 0);
    vincentForm = currentAttack->specialParameter;
    switch (currentAttack->specialParameter) {
    case 0:
        ChangeStatBonus(actor, 20, 16);
        ChangeStatBonus(actor, 50, 32);
        battleActors[actor].maxHp = (u32)battleActors[actor].maxHp * 13 / 10;
        break;
    case 1:
        ChangeStatBonus(actor, 50, 4);
        ChangeStatBonus(actor, -70, 8);
        ChangeStatBonus(actor, -20, 32);
        battleActors[actor].maxHp *= 2;
        break;
    case 2:
        ChangeStatBonus(actor, 50, 4);
        ChangeStatBonus(actor, 50, 16);
        break;
    case 3:
        ChangeStatBonus(actor, 100, 4);
        ChangeStatBonus(actor, 100, 8);
    }
    if ((u32)battleActors[actor].maxHp > partyActors[actor].hpLimit) {
        battleActors[actor].maxHp = partyActors[actor].hpLimit;
    }
    battleActors[actor].hp = battleActors[actor].maxHp;
    UpdateActorTimeSteps(actor);
    QueueBattleEvent(2, actor, 24, 1);
}

/* WHAT IT DOES: Multiplies damage by the number of bad statuses the attacker has.
 * HOW: Near death, poison, sadness, silence, slow and darkness count once. Slow numb and death
 *      sentence count twice. The damage is multiplied by the sum plus one.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is changed. */
/* @implements 0x005DFACC ff7 ScaleDamageByOwnStatuses */
void ScaleDamageByOwnStatuses(void)
{
    int ownStatuses;
    int bits;
    int factor;

    ownStatuses = currentAttack->attackerStatus;
    if (IsActorNearDeath(currentAttack->attacker)) {
        ownStatuses |= 2;
    }
    bits = CountBits(ownStatuses & 0x400029a);
    factor = bits;
    bits = CountBits(ownStatuses & 0x202000);
    factor += bits * 2;
    currentAttack->damage *= factor + 1;
}

/* WHAT IT DOES: Raises damage when the attacker is in danger.
 * HOW: Near death doubles it and a death sentence makes it four times as high; both together
 *      give eight.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is changed. */
/* @implements 0x005DFB5E ff7 ScaleDamageByDanger */
void ScaleDamageByDanger(void)
{
    int factor;

    factor = 1;
    if (IsActorNearDeath(currentAttack->attacker)) {
        factor *= 2;
    }
    if (currentAttack->attackerStatus & 0x200000) {
        factor *= 4;
    }
    currentAttack->damage *= factor;
}

/* WHAT IT DOES: Sets the power of an attack by the AP on the materia in the attacker's weapon.
 * HOW: Goes through the eight places of the weapon. The AP of a materia counts at most as much
 *      as its last level needs. The sum in ten thousands times the weapon's power, divided by
 *      16, plus 1 is the new power.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the power of the attack is set. */
/* @implements 0x005DFBC2 ff7 ScaleDamageByWeaponAp */
void ScaleDamageByWeaponAp(void)
{
    int thisMateriaId;
    int ap;
    int mostApNow;
    SavedCharacter *thisPerson;
    int j;
    u32 materia;
    int i;
    int apTotal;

    apTotal = 0;
    thisPerson = partyActors[currentAttack->attacker].character;
    for (i = 0; i < 8; i++) {
        materia = *(int *)((char *)thisPerson + i * 4 + 64);
        if (materia != -1) {
            thisMateriaId = materia & 0xff;
            ap = materia >> 8;
            mostApNow = 0;
            for (j = 0; j < 4; j++) {
                if (*(u16 *)((char *)materiaRecords + thisMateriaId * 20 + j * 2 + 2) != 0xffff) {
                    mostApNow = *(u16 *)((char *)materiaRecords + thisMateriaId * 20 + j * 2 + 2) * 100;
                }
            }
            if (ap > mostApNow) {
                ap = mostApNow;
            }
            apTotal += ap;
        }
    }
    currentAttack->power = apTotal / 0x2710 * currentAttack->basePower / 16 + 1;
}

/* WHAT IT DOES: Raises damage with the number of dead party members.
 * HOW: Multiplies by one plus the number of dead members.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the damage of the attack is changed. */
/* @implements 0x005DFCCB ff7 ScaleDamageByDeadAllies */
void ScaleDamageByDeadAllies(void)
{
    int times;
    int member;

    times = 1;
    for (member = 0; member < 3; member++) {
        if (battleActors[member].statuses & 1) {
            times++;
        }
    }
    currentAttack->damage *= times;
}
