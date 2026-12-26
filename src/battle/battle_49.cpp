#include "game.h"

/* WHAT IT DOES: Runs the special rule of the current attack for one phase of the attack.
 * HOW: A table says in which phases each rule has something to do: 0 before the damage is
 *      worked out, 1 after it, 2 when the attack data is loaded, 3 before the statuses are
 *      applied, 4 when the hit has landed and 5 after a round of hits. There are 36 rules, such
 *      as several random hits, Vincent's changes, running away, stealing gil or an item, dice,
 *      slots, Tifa's reels, reviving the party, filling the limit gauges of the others, changes
 *      of battle values and of the row, attacks that follow, taking actors out of the battle,
 *      and weapons whose power goes by HP, MP, AP, kills or the limit gauge.
 * Entry: the phase.
 * Exit: always 0; the current attack and the actors may be changed. */
/* @implements 0x005DC7F0 ff7 RunSpecialRule */
int RunSpecialRule(int phase)
{
    int targetBit;
    int myGoneBit;
    int others;
    int side;
    int oneHitTargets;
    int move;
    int reelKept;
    int characterIdLocal;
    int firstLimit;
    int learned;
    int curExitBit;
    int memberBit;
    int theMemberCount;
    int levelActor;
    int theLevelCount;
    int levelSumHere;
    u16 theGil;
    int sideways;
    int actorNow;
    PartyBattleState *partyStatePointer;
    int curPlace;
    int indexKept;
    int result;

    result = 0;
    if (currentAttack->specialRoutine == -1) {
        return result;
    }
    if (specialRulePhases[currentAttack->specialRoutine] & 1 << phase) {
        actorNow = currentAttack->attacker;
        partyStatePointer = &partyActors[actorNow];
        switch (currentAttack->specialRoutine) {
        case 0:
            currentAttack->randomHitsLeft = currentAttack->specialParameter;
            break;
        case 1:
            switch (phase) {
            case 2:
                currentAttack->actionFlags |= 0x40000;
                break;
            case 3:
                if (currentAttack->elementResult & 0x80) {
                    currentAttack->resultFlags |= 1;
                }
                break;
            case 4:
                if (currentAttack->target >= 4) {
                    unreactingActors |= 1 << currentAttack->target;
                }
                break;
            case 5:
                if (!currentAttack->hitsLanded) {
                    currentAttack->runsLeft++;
                    currentAttack->actionNameId = 97;
                    RestoreAnimQueuePlace();
                    AddFollowingAttack(currentAttack->actionNameId);
                }
            }
            break;
        case 2:
            if (BattleRandomByte() < currentAttack->specialParameter) {
                currentAttack->attackId = 96;
                currentAttack->actionNameId = currentAttack->attackId;
                LoadAttackData();
            }
            break;
        case 3:
            StartVincentTransform();
            break;
        case 4:
            sideways = battleActors[currentAttack->target].flags & 0x80 ? 1 : 0;
            sideways ^= currentAttack->specialParameter;
            currentAttack->facingFlags &= ~0x1;
            currentAttack->damageFlags &= ~0x2;
            if (!sideways) {
                currentAttack->facingFlags |= 1;
            }
            break;
        case 5:
            switch (phase) {
            case 2:
                if (!(formationFlags & 4)) {
                    currentAttack->failText = 54;
                }
                break;
            case 5:
                battleEndFlags |= 8;
            }
            break;
        case 6:
            if (currentAttack->target < 3) {
                theGil = currentAttack->attackerLevel * 20;
                if (theGil > partyGil) {
                    theGil = partyGil;
                }
                if (theGil && theGil + battleActors[actorNow].stolenGil < 0xffff) {
                    battleActors[actorNow].stolenGil += theGil;
                    partyGil -= theGil;
                    ShowBattleTextWithValues(actorNow, 85, 1, &theGil);
                }
            }
            if (!currentAttack->power) {
                currentAttack->resultFlags |= 2;
                currentAttack->targetReaction = battleActors[currentAttack->target].hurtAnimation;
            }
            break;
        case 7:
            if (battleActors[actorNow].stolenItem == 0xffff && currentAttack->target < 3) {
                QueueBattleEvent(0, actorNow, 11, 0);
            }
            if (!currentAttack->power) {
                currentAttack->resultFlags |= 2;
                currentAttack->targetReaction = battleActors[currentAttack->target].hurtAnimation;
            }
            break;
        case 8:
            currentAttack->power = BattleRandomBelow(7);
            currentAttack->effectNumber += currentAttack->power;
            currentAttack->power += 4;
            currentAttack->power *= 8;
            break;
        case 9:
            if (currentAttack->attackerLevel == currentAttack->targetLevel) {
                currentAttack->damage *= 8;
            }
            break;
        case 10:
            ScaleDamageByOwnStatuses();
            break;
        case 11:
            ScaleDamageByDanger();
            break;
        case 12:
            ScaleDamageByDeadAllies();
            break;
        case 13:
            if (1) {
                levelSumHere = 0;
                theLevelCount = 0;
                for (levelActor = 4; levelActor < 10; levelActor++) {
                    if (currentAttack->targetMask & 1 << levelActor) {
                        levelSumHere += battleActors[levelActor].level;
                        theLevelCount++;
                    }
                }
                if (theLevelCount) {
                    levelSumHere /= theLevelCount;
                }
                currentAttack->power = levelSumHere;
            }
            break;
        case 14:
            for (indexKept = 0; indexKept < 3; indexKept++) {
                if (battleActors[indexKept].statuses & 1) {
                    battleActors[indexKept].statuses &= ~0x1;
                    battleActors[indexKept].hp = battleActors[indexKept].maxHp;
                }
            }
            break;
        case 15:
            RollSlotsLimit();
            break;
        case 16:
            switch (phase) {
            case 2:
                if (1) {
                    theMemberCount = 0;
                    for (indexKept = 0; indexKept < 3; indexKept++) {
                        if (battleActors[indexKept].kind != -1) {
                            theMemberCount++;
                        }
                    }
                    if (theMemberCount < 2) {
                        currentAttack->failText = 80;
                    }
                }
                break;
            case 5:
                MergePartyStats();
            }
            break;
        case 17:
            if (currentAttack->target < 3) {
                memberBit = 1 << currentAttack->target;
                QueueBattleEvent(2, currentAttack->target, 19, memberBit);
            }
            currentAttack->targetReaction = GetTargetHurtAnimation();
            break;
        case 18:
            if (1) {
                curExitBit = 1 << currentAttack->target;
                if (currentAttack->target < 3) {
                    QueueBattleEvent(2, currentAttack->target, 19, curExitBit);
                }
                removedActors |= curExitBit;
                currentAttack->targetReaction = GetTargetHurtAnimation();
            }
            break;
        case 19:
            if (1) {
                currentAttack->targetMask = 0;
                currentAttack->runsLeft = 0;
                characterIdLocal = shownActors[actorNow].character;
                learned = *(u16 *)((char *)partyActors[actorNow].character + 34);
                firstLimit = GetCharacterLimitAttack(characterIdLocal, 0);
                for (indexKept = 0; indexKept < 7; indexKept++) {
                    reelKept = tifaReelResults[indexKept];
                    move = 127;
                    for (curPlace = 0; curPlace < 12; curPlace++) {
                        if (learned & 1 << curPlace) {
                            move = GetCharacterLimitAttack(characterIdLocal, curPlace);
                            learned &= ~(1 << curPlace);
                            break;
                        }
                    }
                    if (reelKept && move - firstLimit < 7) {
                        move -= firstLimit;
                        move += 98;
                        if (reelKept > 1) {
                            move |= 0x80;
                        }
                        AddFollowingAttack(move);
                        currentAttack->runsLeft++;
                    }
                }
                currentAttack->actionFlags |= 0x10000;
            }
            break;
        case 20:
            for (indexKept = 0; indexKept < 3; indexKept++) {
                if (actorNow != indexKept) {
                    partyActors[indexKept].limitGauge = 255;
                }
            }
            break;
        case 21:
            ChangeStatBonus(currentAttack->target, currentAttack->specialParameter - 100, 15);
            break;
        case 22:
            ChangeStatBonus(actorNow, currentAttack->specialParameter - 100, 16);
            break;
        case 23:
            ChangeStatBonus(actorNow, currentAttack->specialParameter - 100, 1);
            break;
        case 24:
            switch (phase) {
            case 4:
                if (currentAttack->target >= 4) {
                    unreactingActors |= 1 << currentAttack->target;
                }
                break;
            case 5:
                currentAttack->runsLeft++;
                currentAttack->actionNameId = currentAttack->specialParameter;
                currentAttack->runTargets = currentAttack->targetMask;
                AddFollowingAttack(currentAttack->actionNameId);
                currentAttack->actionFlags |= 0x81000;
            }
            break;
        case 25:
            if (IsFrontOrBackAttack() && currentAttack->target < 3) {
                currentAttack->targetReaction = battleActors[currentAttack->target].flags & 0x40 ? 50 : 49;
                battleActors[currentAttack->target].flags ^= 0x40;
            }
            break;
        case 26:
            if (1) {
                oneHitTargets = currentAttack->targetMask;
                side = oneHitTargets & 0xf ? 15 : 0x3f0;
                others = targetableActors & ~deadActors;
                others &= side;
                others &= ~oneHitTargets;
                currentAttack->runTargets = others;
                currentAttack->runsLeft++;
                currentAttack->actionNameId = currentAttack->specialParameter;
                AddFollowingAttack(currentAttack->actionNameId);
                currentAttack->actionFlags |= 0x281000;
            }
            break;
        case 27:
            if (currentAttack->target >= 4) {
                myGoneBit = 1 << currentAttack->target;
                removedActors |= myGoneBit;
            }
            break;
        case 28:
            ChangeStatBonus(currentAttack->target, currentAttack->specialParameter - 100, 12);
            break;
        case 29:
            switch (phase) {
            case 2:
                currentAttack->actionFlags |= 0x1000000;
                break;
            case 4:
                currentAttack->targetReaction = 51;
            }
            break;
        case 30:
            currentAttack->power = currentAttack->basePower * 3 * actorTimers[actorNow].shownHp / (u32)battleActors[actorNow].maxHp + 1;
            break;
        case 31:
            currentAttack->power = currentAttack->basePower * 3 * actorTimers[actorNow].shownMp / battleActors[actorNow].maxMp + 1;
            break;
        case 32:
            ScaleDamageByWeaponAp();
            break;
        case 33:
            currentAttack->power = partyStatePointer->character->kills / 128 * currentAttack->basePower / 16 + 10;
            break;
        case 34:
            currentAttack->power = (partyStatePointer->shownLimitGauge * (partyStatePointer->limitLevel + 1) >> 4) * currentAttack->basePower / 16 + 1;
            break;
        case 35:
            switch (phase) {
            case 3:
                if (currentAttack->elementResult & 0x80) {
                    currentAttack->resultFlags |= 1;
                }
                break;
            case 4:
                if (currentAttack->target >= 4) {
                    targetBit = 1 << currentAttack->target;
                    unreactingActors |= targetBit;
                    actorTimers[currentAttack->target].flags |= 1;
                    battleActors[currentAttack->target].gil = 0;
                }
            }
        }
    }
    return result;
}
