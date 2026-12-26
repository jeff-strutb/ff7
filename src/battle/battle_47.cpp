#include "game.h"

/* WHAT IT DOES: Sets the script variables that depend on the actor whose script runs.
 * HOW: Keeps the two values it is given; the second is read by nothing. Below 0 for the actor
 *      it stops there. The members of each side that can still be aimed at are parted into the
 *      living and the dead, and the sides change places when the actor fights for the party.
 *      Opponents turned to stone are left out. The targets of the script are at first all
 *      living opponents.
 * Entry: the actor, the priority of the actions its script queues, and a value that is not
 *        used.
 * Exit: nothing; the script variables are set. */
/* @implements 0x005D94C0 ff7 SetAiActor */
void SetAiActor(int actor, int priority, int spareValue)
{
    int opponents;
    int allies;
    int ownStatuses;
    int exchange;
    int fallenAllies;
    int curDeadOpponents;
    int theDead;
    int party;
    int theEnemies;

    aiActionPriority = priority;
    aiSpareValue = spareValue;
    if (actor < 0) {
    } else {
        ownStatuses = battleActors[actor].statuses;
        theDead = deadActors;
        party = partyActorMask & livingEnemies;
        theEnemies = enemyActorMask & livingEnemies;
        opponents = party & ~theDead;
        curDeadOpponents = party & theDead;
        allies = theEnemies & ~theDead;
        fallenAllies = theEnemies & theDead;
        if (IsActorOnPartySide(actor)) {
            exchange = opponents;
            opponents = allies;
            allies = exchange;
            exchange = curDeadOpponents;
            curDeadOpponents = fallenAllies;
            fallenAllies = exchange;
        }
        opponents &= ~petrifiedActors;
        aiSelfMask = 1 << actor;
        aiAllies = allies;
        aiDeadAllies = fallenAllies;
        aiOpponents = opponents;
        aiDeadOpponents = curDeadOpponents;
        aiTargetMask = opponents;
        aiActiveActors = activeActors & presentActors;
        aiPartyGil = partyGil;
    }
}

/* WHAT IT DOES: Queues the action a battle script has chosen.
 * HOW: Numbers of summons and enemy skills are counted from the start of their own lists, and
 *      an attack of the scene becomes its place in the list of the scene. The targets are those
 *      the script has set last.
 * Entry: the actor, the command, and the number of the attack.
 * Exit: nothing; the action is queued. */
/* @implements 0x005D960C ff7 QueueAiAction */
void QueueAiAction(s16 actor, s16 command, s16 attack)
{
    s16 theTargets;
    u32 index;
    u8 theFirstNumbers[4];
    u8 commands[4];
    u8 action[4];
    s16 actionWords[2];

    commands[0] = 3;
    commands[1] = 13;
    theFirstNumbers[0] = 56;
    theFirstNumbers[1] = 72;
    for (index = 0; index < 2; index++) {
        if (command == commands[index]) {
            attack -= theFirstNumbers[index];
        }
    }
    if (command == 32) {
        attack = FindSceneAttackIndex(attack);
    }
    theTargets = aiTargetMask;
    battleActors[actor].scriptTargets = theTargets;
    action[0] = aiActionPriority;
    action[2] = actor;
    action[3] = command;
    actionWords[0] = attack;
    actionWords[1] = theTargets;
    QueueBattleAction((QueuedAction *)action);
}

/* WHAT IT DOES: Gives the MP cost of an attack, for the battle scripts.
 * HOW: Looks up the record of the attack.
 * Entry: the attack.
 * Exit: the cost, or 0 when there is no such attack. */
/* @implements 0x005D96CB ff7 GetAttackMpCost */
int GetAttackMpCost(int attack)
{
    AttackRecord *ownRecord;
    int cost;

    cost = 0;
    if (attack < 0xffff) {
        ownRecord = GetAttackRecord(attack);
        if (ownRecord) {
            cost = ownRecord->mpCost;
        }
    }
    return cost;
}

/* WHAT IT DOES: Lets a battle script read or write a byte that is saved with the game.
 * HOW: The byte goes through one script variable.
 * Entry: 0 to read and 1 to write, and which saved byte.
 * Exit: nothing; the script variable or the saved byte is changed. */
/* @implements 0x005D9709 ff7 MoveAiSavedByte */
void MoveAiSavedByte(int direction, int savedIndex)
{
    switch (direction) {
    case 0:
        aiSavedByte = savedVars[savedIndex];
        break;
    case 1:
        savedVars[savedIndex] = aiSavedByte;
    }
}

/* WHAT IT DOES: Lets one actor take the place of another in the course of the battle.
 * HOW: Notes the new actor with the old one, so that actions aimed at the old one find it, and
 *      keeps the old one from dying. HP, MP, statuses, all timers and the changed values go
 *      over to the new one.
 * Entry: the new actor and the old one.
 * Exit: nothing; both actors are changed. */
/* @implements 0x005D9745 ff7 ReplaceActor */
void ReplaceActor(int newActor, int oldActor)
{
    int index;

    actorTimers[oldActor].replacementActor = newActor;
    actorTimers[oldActor].statusImmunity |= 1;
    battleActors[newActor].hp = battleActors[oldActor].hp;
    battleActors[newActor].mp = battleActors[oldActor].mp;
    battleActors[newActor].statuses = battleActors[oldActor].statuses;
    battleActors[newActor].previousStatuses = battleActors[oldActor].previousStatuses;
    actorTimers[newActor].hpDrift = actorTimers[oldActor].hpDrift;
    actorTimers[newActor].reflectsLeft = actorTimers[oldActor].reflectsLeft;
    actorTimers[newActor].flags = actorTimers[oldActor].flags;
    for (index = 0; index < 16; index++) {
        *(u8 *)((char *)actorTimers + newActor * 68 + index + 16) = *(u8 *)((char *)actorTimers + oldActor * 68 + index + 16);
    }
    for (index = 0; index < 8; index++) {
        *(u8 *)((char *)actorTimers + newActor * 68 + index + 32) = *(u8 *)((char *)actorTimers + oldActor * 68 + index + 32);
    }
    UpdateActorTimeSteps(newActor);
    QueueStatusRefresh(newActor);
}

/* WHAT IT DOES: Carries out the current attack from the first check to its last hit.
 * HOW: Shows the reason when the action cannot be done or paid for. Then it runs the action as
 *      often as it asks for, each time with the next of the attacks that were noted to follow.
 *      A run works in rounds: every actor has a mask of targets in this round, at first only
 *      the attacker, and a target with Reflect puts the hit into the mask of the next round.
 *      Attacks with random targets pick one for each hit. After a round the HP and MP won or
 *      lost by the hits are paid out. Hits that repeat go on with the targets that still live.
 *      The scripts of the sword skills follow each other from run to run. At the end come the
 *      last script of Tifa's limit breaks and the closing text.
 * Entry: none; reads the current attack.
 * Exit: nothing; the actors, the queue of animations and the current attack are changed. */
/* @implements 0x005D98B0 ff7 RunCurrentAttack */
void RunCurrentAttack(void)
{
    int theStatuses;
    int nextTargets;
    int candidate;
    int pickOne;
    int theRoundMask;
    int following;
    int victim;
    int indexKept;

    hitRoundFlags = 0;
    if (currentAttack->attackerScript == -1) {
    } else if (currentAttack->failText != -1) {
        ShowActionFailure(currentAttack->failText);
    } else {
        if (currentAttack->effectKind <= 32 && CannotPayForAction()) {
        } else {
            if (currentAttack->pairedBonuses) {
                ApplyPairedMateria(currentAttack->pairedBonuses);
            }
            currentAttack->runTargets = currentAttack->targetMask;
            currentAttack->basePower = currentAttack->power;
            while (currentAttack->runsLeft--) {
                for (indexKept = 0; indexKept < 8; indexKept++) {
                    if (*(u8 *)((char *)currentAttack + indexKept + 208) != 255) {
                        following = *(u8 *)((char *)currentAttack + indexKept + 208);
                        *(u8 *)((char *)currentAttack + indexKept + 208) = 255;
                        currentAttack->attackId = following & ~0x80;
                        currentAttack->actionNameId = currentAttack->attackId;
                        currentAttack->targetFlags = 255;
                        LoadAttackData();
                        if (following & 0x80) {
                            currentAttack->attackFlags &= ~0x2000;
                        }
                        break;
                    }
                }
                reflectUsedActors = 0;
                currentAttack->targetMask = currentAttack->runTargets;
                currentAttack->randomHitCount = currentAttack->randomHitsLeft;
                ResolveAttackTargets();
                RemoveTargetsOutOfReach();
                if (currentAttack->actionFlags & 0x80000) {
                    for (indexKept = 0; indexKept < 10; indexKept++) {
                        if (currentAttack->targetMask & 1 << indexKept && battleActors[indexKept].statuses & 1) {
                            currentAttack->targetMask &= ~(1 << indexKept);
                        }
                    }
                    if (!currentAttack->targetMask) {
                        QueueAttackerScript(currentAttack->attackerScript);
                        break;
                    }
                }
                if (!currentAttack->targetMask) {
                    ShowActionFailure(currentAttack->failText);
                    break;
                }
                for (indexKept = 0; indexKept < 10; indexKept++) {
                    nextRoundTargets[indexKept] = 0;
                    reflectedTo[indexKept] = 255;
                }
                PrepareDamageFormula();
                nextRoundTargets[currentAttack->attacker] = currentAttack->targetMask;
                hitRoundFlags |= 9;
                while (hitRoundFlags & 1) {
                    if (hitRoundFlags & 6) {
                        hitRoundFlags &= ~0x2;
                        if (currentAttack->effectKind != 3) {
                            currentAttack->eventKind = 3;
                        }
                    }
                    for (indexKept = 0; indexKept < 10; indexKept++) {
                        roundTargets[indexKept] = nextRoundTargets[indexKept];
                        nextRoundTargets[indexKept] = 0;
                    }
                    for (indexKept = 0; indexKept < 10; indexKept++) {
                        theRoundMask = roundTargets[indexKept];
                        if (theRoundMask) {
                            currentAttack->roundActor = indexKept;
                            currentAttack->hitsLanded = 0;
                            currentAttack->randomHitsLeft = currentAttack->randomHitCount;
                            SaveAnimQueuePlace();
                            QueueAttackAnimation(theRoundMask);
                            while (1) {
                                pickOne = 0;
                                currentAttack->targetMask = theRoundMask;
                                if (currentAttack->randomHitsLeft) {
                                    pickOne = 1;
                                }
                                if (currentAttack->repeatHitsLeft && (currentAttack->targetFlags & 0xc) != 4) {
                                    pickOne = 1;
                                }
                                if (currentAttack->targetFlags & 0x80) {
                                    pickOne = 1;
                                }
                                if (currentAttack->effectKind == 3) {
                                    pickOne = 0;
                                }
                                if (pickOne) {
                                    currentAttack->targetMask = PickRandomBit(currentAttack->targetMask);
                                }
                                for (victim = 0; victim < 10; victim++) {
                                    if (currentAttack->targetMask & 1 << victim) {
                                        CarryOutHit(indexKept, victim);
                                    }
                                }
                                if (currentAttack->randomHitsLeft) {
                                    currentAttack->randomHitsLeft--;
                                }
                                if (!currentAttack->randomHitsLeft) {
                                    break;
                                }
                            }
                            EndTargetResults();
                            RunSpecialRule(5);
                        }
                    }
                    for (indexKept = 0; indexKept < 10; indexKept++) {
                        if (actorTimers[indexKept].pendingHp) {
                            ShowPendingChange(indexKept, 0);
                        }
                        if (actorTimers[indexKept].pendingMp) {
                            ShowPendingChange(indexKept, 1);
                        }
                    }
                    if (!(hitRoundFlags & 2)) {
                        if (currentAttack->repeatHitsLeft) {
                            currentAttack->repeatHitsLeft--;
                        }
                        if (currentAttack->repeatHitsLeft) {
                            nextTargets = currentAttack->targetMask;
                            if (currentAttack->effectKind == 3) {
                                nextTargets = targetableActors & 0x3f0;
                            }
                            if (nextTargets) {
                                for (candidate = 0; candidate < 10; candidate++) {
                                    theStatuses = battleActors[candidate].statuses;
                                    if (theStatuses & 1) {
                                        nextTargets &= ~(1 << candidate);
                                    }
                                }
                                nextRoundTargets[currentAttack->attacker] = nextTargets;
                                if (!nextTargets) {
                                    currentAttack->repeatHitsLeft = 0;
                                }
                            }
                        }
                        if (currentAttack->repeatHitsLeft) {
                            hitRoundFlags |= 4;
                        } else {
                            hitRoundFlags &= ~0x1;
                        }
                    }
                    if (currentAttack->actionFlags & 0x1000) {
                        currentAttack->cameraSingleTarget = -4;
                    } else {
                        currentAttack->cameraSingleTarget = -1;
                    }
                    currentAttack->cameraManyTargets = currentAttack->cameraSingleTarget;
                }
                if (currentAttack->attackerScript == 24) {
                    currentAttack->attackerScript = 25;
                } else if (currentAttack->attackerScript == 25) {
                    currentAttack->attackerScript = 26;
                } else if (currentAttack->attackerScript == 26) {
                    currentAttack->attackerScript = 27;
                } else if (currentAttack->attackerScript == 22) {
                    currentAttack->attackerScript = 23;
                    currentAttack->runTargets = currentAttack->targetMask;
                }
            }
            if (currentAttack->actionFlags & 0x10000) {
                QueueAttackerScript(71);
            }
            if (currentAttack->closingText != -1) {
                ShowBattleText(currentAttack->closingText);
            }
        }
    }
}

/* WHAT IT DOES: Queues the animation of the attacker for one round of hits.
 * HOW: An enemy that is a frog uses frog animations. A party member that aims at several
 *      targets, or at one out of reach, takes the other script of a table of pairs. The camera
 *      depends on the number of targets.
 * Entry: the mask of the targets of the round.
 * Exit: nothing; the animation is queued and the number of targets is set. */
/* @implements 0x005DA057 ff7 QueueAttackAnimation */
void QueueAttackAnimation(int targets)
{
    int index;
    AnimRecord *record;

    record = NewAnimRecord();
    currentAttack->targetCount = CountBits(targets);
    record->actor = currentAttack->attacker;
    record->kind = currentAttack->eventKind;
    record->animation = currentAttack->attackerScript;
    if (currentAttack->attacker >= 4 && (currentAttack->attackerStatus & 0x800 && record->animation != 52)) {
        if (currentAttack->effectKind == 32 && currentAttack->effectNumber == 255) {
            record->animation = 20;
        } else if (currentAttack->effectKind <= 32) {
            record->animation = 29;
        }
    }
    if (currentAttack->attacker < 3 && (currentAttack->targetCount > 1 || currentAttack->actionFlags & 0x20000)) {
        for (index = 0; index < 7; index++) {
            if (record->animation == severalTargetScripts[index].script) {
                record->animation = severalTargetScripts[index].severalTargetsScript;
                break;
            }
        }
    }
    record->command = currentAttack->effectKind;
    record->action = currentAttack->effectNumber;
    record->camera = currentAttack->targetCount > 1 ? currentAttack->cameraManyTargets : currentAttack->cameraSingleTarget;
    record->argument = currentAttack->actionNameId;
    record->clearedPart = 0;
}

/* WHAT IT DOES: Takes the targets out of the attack that a blow from close by cannot reach.
 * HOW: Only for party members who cut, hit or punch, or who steal. Enemies from row 16 on are
 *      out of reach. With a materia that reaches far all targets stay and a flag changes the
 *      animation. When none is left the attack fails with text 119.
 * Entry: none; reads the current attack.
 * Exit: nothing; the targets, the flags or the text are changed. */
/* @implements 0x005DA1E8 ff7 RemoveTargetsOutOfReach */
void RemoveTargetsOutOfReach(void)
{
    int targets;
    int slot;

    if (currentAttack->actionFlags & 0x10) {
    } else if (currentAttack->attacker < 3 && (currentAttack->elements & 0x1c00 || currentAttack->effectKind == 5)) {
        targets = currentAttack->targetMask;
        for (slot = 4; slot < 10; slot++) {
            if (battleActors[slot].row >= 16) {
                targets &= ~(1 << slot);
            }
        }
        if (targets != currentAttack->targetMask) {
            if (memberStats[currentAttack->attacker].materiaFlags & 4) {
                currentAttack->actionFlags |= 0x20000;
            } else {
                currentAttack->targetMask = targets;
                if (!targets) {
                    currentAttack->failText = 119;
                }
            }
        }
    }
}

/* WHAT IT DOES: Pays out the HP or MP an actor has won or lost by its hits and shows the
 *      number.
 * HOW: Queues an animation of the actor with itself as the only target. The dead get nothing.
 * Entry: the actor, and 0 for HP or 1 for MP.
 * Exit: nothing; the actor and the queue are changed. */
/* @implements 0x005DA2F0 ff7 ShowPendingChange */
void ShowPendingChange(int actorArg, int isMp)
{
    AnimRecord *record;

    if (!(battleActors[actorArg].statuses & 1)) {
        record = NewAnimRecord();
        record->actor = actorArg;
        record->kind = 1;
        record->animation = 46;
        record->command = 0;
        record->action = 0;
        record->camera = 0xffff;
        record->argument = 0;
        record->clearedPart = 0;
        ApplyPendingChange(actorArg, isMp);
        EndTargetResults();
    }
}

/* WHAT IT DOES: Takes the noted change from an actor or gives it, and makes the record of its
 *      number.
 * HOW: A change below 0 heals. It goes through the routine that applies the damage of an
 *      attack. An actor that cannot be hurt loses nothing.
 * Entry: the actor, and 0 for HP or 1 for MP.
 * Exit: nothing; the actor, the current attack and the result list are changed. */
/* @implements 0x005DA365 ff7 ApplyPendingChange */
void ApplyPendingChange(int actor, int isMp)
{
    int resultFlags;
    int change;
    TargetResult *result;

    resultFlags = 1;
    if (isMp) {
        change = actorTimers[actor].pendingMp;
        actorTimers[actor].pendingMp = 0;
    } else {
        change = actorTimers[actor].pendingHp;
        actorTimers[actor].pendingHp = 0;
    }
    currentAttack->target = actor;
    currentAttack->damageFlags = isMp ? 4 : 0;
    if (change < 0) {
        change = -change;
        currentAttack->damageFlags |= 1;
    }
    if (CannotBeHurt(actor)) {
        change = 0;
    }
    currentAttack->damage = change;
    ApplyAttackDamage();
    if (battleActors[actor].statuses & 1) {
        resultFlags |= 4;
        currentAttack->killedTargets |= 1 << actor;
    }
    result = NewTargetResult();
    result->target = actor;
    result->attacker = actor;
    result->reaction = 46;
    result->flags = resultFlags;
    result->statuses = battleActors[actor].statuses;
    AddDamageNumber(result, currentAttack->damage, currentAttack->damageFlags, -1, -1);
}

/* WHAT IT DOES: Makes the record of the number that is shown over a target.
 * HOW: Ties a new damage record to the target result and notes the HP and MP the target has
 *      now.
 * Entry: the target result, the number, its flags, the sound and the hit mark.
 * Exit: always 0; the record is made. */
/* @implements 0x005DA4D2 ff7 AddDamageNumber */
int AddDamageNumber(TargetResult *result, s16 amountArg, s16 flagsArg, s16 soundArg, s16 hitEffectArg)
{
    int actor;
    DamageRecord *number;

    actor = result->target;
    number = NewDamageRecord(result);
    number->amount = amountArg;
    number->flags = flagsArg;
    number->sound = soundArg;
    number->hitEffect = hitEffectArg;
    number->hpLeft = battleActors[actor].hp;
    number->mpLeft = battleActors[actor].mp;
    return 0;
}

/* WHAT IT DOES: Carries out an attack on one target and records the result.
 * HOW: Starts a result record, lets another member step in between if it covers, sets up the
 *      target and runs the tests that can make the attack miss or be cancelled. Reflect sends
 *      the hit to a random actor of the other side, but a hit that comes from the other side
 *      goes back to the one it comes from; each use wears Reflect down. The damage is limited
 *      to the maximum, and is always 7777 for an attacker with that many HP. The status changes
 *      come next: a table holds two pairs of statuses that stand against each other, haste and
 *      slow, sadness and fury, and the masks to set, clear and flip are applied to the target.
 *      Then the damage is taken, the attacker gets its share, and an enemy skill can be
 *      learned. At the end the flags of the record are filled in. An actor killed by Flash
 *      vanishes in a way of its own.
 * Entry: index of the attacker, index of the target.
 * Exit: nothing; the current attack, the target and the result record are changed. */
/* @implements 0x005DA54A ff7 CarryOutHit */
void CarryOutHit(int attackerArg, int targetArg)
{
    int oldStatuses;
    int side;
    int pairIndex;
    int newStatuses;
    int changeable;
    int opponentBit;
    int reflectTo;
    int theIsReflected;
    int mpLimitUsed;
    TargetResult *result;
    int thisLimit;
    int ownHpLimit;

    result = NewTargetResult();
    result->target = targetArg;
    result->attacker = attackerArg;
    result->flags = 0;
    battleActors[targetArg].coveredNameNumber = 255;
    LetMemberCover(result);
    PrepareTarget(result->target);
    if (result->target != targetArg) {
        ClearLastAnimRecordCamera();
        currentAttack->resultFlags |= 0x20;
    }
    targetArg = currentAttack->target;
    SetAttackReactions();
    ApplyElementToStatuses();
    if (currentAttack->elements & 0x200) {
        currentAttack->damageFlags |= 1;
    }
    if (!(currentAttack->attackFlags & 1)) {
        currentAttack->damageFlags |= 4;
    }
    if (battleActors[targetArg].flags & 0x4000) {
        currentAttack->resultFlags |= 1;
    }
    if (!(currentAttack->resultFlags & 1)) {
        RunDamageFormula();
    }
    RunSpecialRule(3);
    if (!currentAttack->power) {
        currentAttack->resultFlags |= 2;
    }
    if (IsProofAgainstAttack(targetArg)) {
        currentAttack->elementResult = 32;
    }
    ApplyElementToDamage();
    theIsReflected = !(currentAttack->attackFlags & 0x200) && (!(reflectUsedActors & 1 << targetArg) && currentAttack->targetStatus & 0x40000);
    if (!(currentAttack->attackFlags & 0x100) && (!theIsReflected && (!(currentAttack->targetStatus & 1) && !(currentAttack->elementResult & 0xc1)))) {
        currentAttack->resultFlags |= 1;
    }
    if (!(currentAttack->resultFlags & 1)) {
        currentAttack->hitsLanded++;
        result->flags |= 1;
        RunSpecialRule(4);
        if (currentAttack->attacker != targetArg) {
            currentAttack->hitTargets |= 1 << targetArg;
        }
        if (currentAttack->resultFlags & 4 && currentAttack->randomHitsLeft <= 8) {
            TryStealItem();
        }
        if (theIsReflected) {
            if (AreActorsOnOtherSides(attackerArg, targetArg)) {
                reflectTo = attackerArg;
            } else {
                if (reflectedTo[targetArg] == -1) {
                    opponentBit = PickRandomOpponent(targetArg);
                    reflectedTo[targetArg] = GetHighestBit(opponentBit);
                }
                reflectTo = reflectedTo[targetArg];
            }
            hitRoundFlags |= 2;
            nextRoundTargets[targetArg] |= 1 << reflectTo;
            ClearHitResult();
            if (currentAttack->targetTimers->statusImmunity & 0x40000) {
                reflectUsedActors |= 1 << targetArg;
            } else if (currentAttack->targetTimers->reflectsLeft) {
                currentAttack->targetTimers->reflectsLeft--;
            } else {
                currentAttack->statusRemoved |= 0x40000;
            }
            currentAttack->resultFlags |= 2;
            result->flags |= 2;
            if (targetArg < 3) {
                currentAttack->targetReaction = 10;
            }
        }
        if (currentAttack->resultFlags & 0x4000) {
            result->flags |= 0x10;
        }
        if (currentAttack->resultFlags & 0x8000) {
            result->flags |= 0x20;
        }
    } else {
        ClearHitResult();
    }
    if (targetArg < 3) {
        ownHpLimit = partyActors[targetArg].hpLimit;
        mpLimitUsed = *(u16 *)&partyActors[targetArg].mpLimit;
    } else {
        ownHpLimit = 0x270f;
        mpLimitUsed = 999;
    }
    if (currentAttack->damageFlags & 4) {
        thisLimit = mpLimitUsed;
    } else {
        thisLimit = ownHpLimit;
    }
    if (currentAttack->damage > thisLimit) {
        currentAttack->damage = thisLimit;
    }
    if (CannotBeHurt(targetArg)) {
        currentAttack->damage = 0;
    }
    if (currentAttack->damage && actorTimers[currentAttack->attacker].shownHp == 0x1e61) {
        currentAttack->damage = 0x1e61;
    }
    if (!(currentAttack->resultFlags & 3)) {
        if (!(currentAttack->damageFlags & 1) && currentAttack->attacker != targetArg) {
            currentAttack->harmedTargets |= 1 << targetArg;
        }
        if (currentAttack->shownDamage == -1) {
            currentAttack->shownDamage = currentAttack->damage;
        }
        currentAttack->shownImpact = currentAttack->impactEffect;
        if (currentAttack->damageFlags & 2) {
            currentAttack->shownSound = currentAttack->criticalSound;
        } else {
            currentAttack->shownSound = currentAttack->hitSound;
        }
        if (currentAttack->damageFlags & 1 || !currentAttack->shownDamage) {
            currentAttack->targetReaction = 51;
        } else {
            ChooseHurtReaction(0);
        }
    } else if (currentAttack->resultFlags & 1) {
        currentAttack->shownSound = currentAttack->missSound;
    } else {
        currentAttack->shownSound = currentAttack->hitSound;
        if (currentAttack->elementResult & 1) {
            ChooseHurtReaction(0);
        }
    }
    if (!(currentAttack->resultFlags & 1)) {
        changeable = ~currentAttack->targetImmunity;
        newStatuses = currentAttack->targetStatus;
        oldStatuses = newStatuses;
        for (pairIndex = 0; pairIndex < 2; pairIndex++) {
            for (side = 0; side < 2; side++) {
                if (currentAttack->statusAdded & ((int (*)[2])opposedStatuses)[pairIndex][side]) {
                    if (pairIndex == 1 && newStatuses & ((int (*)[2])opposedStatuses)[pairIndex][side ^ 1]) {
                        currentAttack->statusAdded &= ~((int (*)[2])opposedStatuses)[pairIndex][side];
                    }
                    currentAttack->statusRemoved |= ((int (*)[2])opposedStatuses)[pairIndex][side ^ 1];
                }
            }
        }
        if (currentAttack->shownDamage == -2) {
            changeable |= 1;
        }
        newStatuses |= currentAttack->statusAdded & changeable;
        newStatuses &= ~(currentAttack->statusRemoved & changeable);
        newStatuses ^= currentAttack->statusFlipped & changeable;
        currentAttack->targetStatus = newStatuses;
        battleActors[targetArg].statuses = newStatuses;
        if (oldStatuses != newStatuses) {
            if (newStatuses & currentAttack->statusesAtStake && currentAttack->attacker != targetArg) {
                currentAttack->harmedTargets |= 1 << targetArg;
            }
            if ((oldStatuses ^ newStatuses) & 1) {
                ChooseHurtReaction(oldStatuses & 1);
            } else {
                result->flags |= 8;
            }
        } else {
            currentAttack->resultFlags |= 0x800000;
        }
    } else {
        currentAttack->resultFlags |= 0x800000;
    }
    ApplyAttackDamage();
    if ((currentAttack->resultFlags & 0x40001) == 0x40001) {
        currentAttack->resultFlags &= ~0x2;
    }
    if (!(currentAttack->resultFlags & 2)) {
        AddDamageNumber(result, currentAttack->shownDamage, currentAttack->damageFlags, currentAttack->shownSound, currentAttack->shownImpact);
    } else if (currentAttack->resultFlags & 0x800000) {
        ShowStatusFailure(result);
    }
    if (!(currentAttack->attackFlags & 0x10)) {
        AbsorbAttackDamage();
    }
    if (currentAttack->actionFlags & 0x80) {
        AddPendingHpMpLoss(currentAttack->roundActor, currentAttack->target, currentAttack->damage / 100, 1);
    }
    if (currentAttack->actionFlags & 0x40) {
        AddPendingHpMpLoss(currentAttack->roundActor, currentAttack->target, currentAttack->damage / 10, 2);
    }
    if (targetArg < 3 && (currentAttack->attacker >= 4 && (currentAttack->targetPartyData->knownEnemySkills && currentAttack->effectKind == 13))) {
        LearnEnemySkill();
    }
    result->statuses = battleActors[targetArg].statuses;
    result->reaction = currentAttack->targetReaction;
    if (currentAttack->resultFlags & 0x20) {
        result->reaction = 9;
    }
    if (battleActors[targetArg].statuses & 1) {
        result->flags |= 4;
        *(u16 *)((char *)result + 4) &= 0xfff7;
        currentAttack->killedTargets |= 1 << targetArg;
        if (currentAttack->effectKind == 26) {
            if (shownActors[targetArg].deathEffect < 17) {
                shownActors[targetArg].deathEffect = 8;
            }
            AddDamageNumber(result, -2, 0, currentAttack->shownSound, currentAttack->impactEffect);
        }
    }
}

/* WHAT IT DOES: Tells whether two actors stand on different sides.
 * HOW: Counts how many of the two are below 4; one means that they are apart.
 * Entry: the two actors.
 * Exit: 1 when they stand on different sides, else 0. */
/* @implements 0x005DB0D6 ff7 AreActorsOnOtherSides */
int AreActorsOnOtherSides(int firstActor, int secondActor)
{
    int partySideCount;

    partySideCount = 0;
    if (firstActor < 4) {
        partySideCount++;
    }
    if (secondActor < 4) {
        partySideCount++;
    }
    return partySideCount & 1;
}

/* WHAT IT DOES: Picks at random an actor of the other side that can be aimed at.
 * HOW: Keeps the bits of the other side in the mask of possible targets and picks one.
 * Entry: the actor.
 * Exit: the mask with the bit of the opponent, or 0. */
/* @implements 0x005DB109 ff7 PickRandomOpponent */
int PickRandomOpponent(int actor)
{
    int opponents;

    opponents = actor < 4 ? 0x3f0 : 15;
    opponents = PickRandomMaskBit(targetableActors & opponents);
    return opponents;
}

/* WHAT IT DOES: Lets a party member step in front of another that is about to be hit.
 * HOW: Only for a blow that is not magic, does damage and has a single target, and not for one
 *      that brings the frog status. Every other member of the same group that is free to act
 *      has the chance of its Cover materia; one of those that try is picked.
 * Entry: the target result.
 * Exit: nothing; the target of the result may be changed, and the one who covers notes whom. */
/* @implements 0x005DB146 ff7 LetMemberCover */
void LetMemberCover(TargetResult *result)
{
    int coverChance;
    int member;
    int curCoverers;
    int curStatusChanges;
    int aimedAt;
    int group;
    int groupMask;

    aimedAt = result->target;
    groupMask = 0;
    for (group = 0; group < 3; group++) {
        groupMask = targetGroups[group];
        if (groupMask & 1 << aimedAt) {
            break;
        }
    }
    if (aimedAt < 3 && (currentAttack->power && (aimedAt != currentAttack->attacker && currentAttack->targetCount == 1))) {
        curStatusChanges = currentAttack->statusInflicted | currentAttack->statusCured | currentAttack->statusToggled;
        if (!(currentAttack->attackFlags & 4) && (!(curStatusChanges & 0x800) && (currentAttack->effectKind != 32 || currentAttack->effectNumber == 255))) {
            curCoverers = 0;
            for (member = 0; member < 3; member++) {
                if (!(actorTimers[member].flags & 8) && groupMask & 1 << member) {
                    coverChance = memberStats[member].coverChance;
                    if (coverChance && (currentAttack->attacker != member && (aimedAt != member && (!(battleActors[member].statuses & ~0x797fa3ba) && coverChance > BattleRandomBelow(100))))) {
                        curCoverers |= 1 << member;
                    }
                }
            }
            curCoverers = PickRandomBit(curCoverers & partyActorMask);
            if (curCoverers) {
                result->target = GetHighestBit(curCoverers);
                result->attacker = aimedAt;
                battleActors[result->target].coveredNameNumber = battleActors[aimedAt].nameNumber;
            }
        }
    }
}

/* WHAT IT DOES: Lets the target's reaction to the elements change the statuses and the chance
 *      to hit.
 * HOW: When the target absorbs, what the attack would add is taken away and the other way
 *      round; adding death becomes a full cure and curing death becomes death. Death by an
 *      element fails against a random number when the damage goes by a part of the HP. Without
 *      power, double makes the chance twice as high and half cuts it in two.
 * Entry: none; reads the current attack.
 * Exit: nothing; the current attack is changed. */
/* @implements 0x005DB354 ff7 ApplyElementToStatuses */
void ApplyElementToStatuses(void)
{
    int exchange;

    if (currentAttack->elementResult & 0x40) {
        exchange = currentAttack->statusRemoved;
        currentAttack->statusRemoved = currentAttack->statusAdded;
        currentAttack->statusAdded = exchange;
        if (currentAttack->statusAdded & 1) {
            currentAttack->statusAdded &= ~0x1;
            currentAttack->elementResult = 1;
        }
        if (currentAttack->statusRemoved & 1) {
            currentAttack->statusRemoved &= ~0x1;
            currentAttack->elementResult = 128;
        }
    }
    if (currentAttack->elementResult & 1) {
        switch (currentAttack->damageRoutine) {
        case 3:
        case 4:
            if (BattleRandomBelow(32) >= currentAttack->power) {
                currentAttack->elementResult &= ~0x1;
                currentAttack->elementResult |= 0x20;
            }
        }
    }
    if (!currentAttack->power) {
        if (currentAttack->elementResult & 4) {
            currentAttack->hitChance *= 2;
        }
        if (currentAttack->elementResult & 0x10) {
            currentAttack->hitChance >>= 1;
        }
    }
}

/* WHAT IT DOES: Lets the target's reaction to the elements change the damage.
 * HOW: Absorbing turns damage into healing. Double and half do what they say, half being
 *      rounded up. Death adds the death status and shows the word for it, but does nothing to
 *      the dead. A full cure fills HP and MP. A target that lets nothing through takes no
 *      damage, and it counts as a miss when statuses were at stake or the element is earth.
 * Entry: none; reads the current attack.
 * Exit: nothing; the current attack and perhaps the target are changed. */
/* @implements 0x005DB503 ff7 ApplyElementToDamage */
void ApplyElementToDamage(void)
{
    if (currentAttack->elementResult & 0x40) {
        currentAttack->damageFlags ^= 1;
    } else {
        if (currentAttack->elementResult & 4) {
            currentAttack->damage *= 2;
        }
        if (currentAttack->elementResult & 0x10) {
            currentAttack->damage++;
            currentAttack->damage >>= 1;
        }
    }
    if (currentAttack->elementResult & 1) {
        if (currentAttack->targetStatus & 1) {
            currentAttack->resultFlags |= 3;
            ClearHitResult();
        } else {
            currentAttack->statusAdded |= 1;
            currentAttack->statusRemoved &= ~0x1;
            currentAttack->resultFlags &= ~0x2;
            currentAttack->damageFlags &= ~0x1;
            currentAttack->shownDamage = -2;
        }
    } else if (currentAttack->elementResult & 0x80) {
        battleActors[currentAttack->target].hp = battleActors[currentAttack->target].maxHp;
        battleActors[currentAttack->target].mp = battleActors[currentAttack->target].maxMp;
        currentAttack->damageFlags = 1;
        currentAttack->resultFlags &= ~0x2;
        currentAttack->statusAdded &= ~0x1;
        currentAttack->shownDamage = -3;
    } else if (currentAttack->elementResult & 0x20) {
        if (currentAttack->statusesAtStake || currentAttack->elements & 8) {
            currentAttack->resultFlags |= 1;
        }
        ClearHitResult();
    }
}

/* WHAT IT DOES: Lets a party member learn the enemy skill it was hit by.
 * HOW: Works when the skill is not known yet, and never in the arena. A text names the skill
 *      and an event tells the picture.
 * Entry: none; reads the current attack.
 * Exit: nothing; the mask of known skills is changed. */
/* @implements 0x005DB782 ff7 LearnEnemySkill */
void LearnEnemySkill(void)
{
    u16 skill;
    int thisSkillBit;

    thisSkillBit = 1 << currentAttack->attackId - 72;
    if (!(battleModeFlags & 0x40) && !(currentAttack->targetPartyData->knownEnemySkills & thisSkillBit)) {
        currentAttack->targetPartyData->knownEnemySkills |= thisSkillBit;
        skill = currentAttack->attackId;
        ShowBattleTextWithValues(currentAttack->target, 115, 1, &skill);
        QueueBattleEvent(2, currentAttack->target, 18, skill);
        currentAttack->targetReaction = 10;
    }
}

/* WHAT IT DOES: Chooses the animation of the target after a hit.
 * HOW: Stop has animation 48 and the frog 5; all others play the one for a hit of this attack.
 *      A target that was brought back to life has 57, but only when it is not in the party.
 * Entry: 1 when the target was dead before, else 0.
 * Exit: nothing; the reaction is set. */
/* @implements 0x005DB846 ff7 ChooseHurtReaction */
void ChooseHurtReaction(int wasDead)
{
    if (wasDead) {
        if (currentAttack->target >= 4) {
            currentAttack->targetReaction = 57;
        }
    } else if (currentAttack->targetStatus & 0x400) {
        currentAttack->targetReaction = 48;
    } else if (currentAttack->targetStatus & 0x800) {
        currentAttack->targetReaction = 5;
    } else {
        currentAttack->targetReaction = GetTargetHurtAnimation();
    }
}

/* WHAT IT DOES: Fills the current attack with the values of the target.
 * HOW: Clears the results, copies statuses, level, HP and MP, and draws the statuses that will
 *      be given, cured or turned over. A target turned to stone gets no new ones. An attack
 *      that has neither power nor statuses that work is a miss. The defence is that against
 *      magic or against blows and is held at 512; attacks that ignore defence leave it at 0.
 * Entry: the target.
 * Exit: nothing; the current attack is changed. */
/* @implements 0x005DB8D0 ff7 PrepareTarget */
void PrepareTarget(int targetArg)
{
    int change;

    currentAttack->target = targetArg;
    currentAttack->targetEnemyIndex = -1;
    currentAttack->clearedValue = 0;
    currentAttack->damageFlags = 0;
    currentAttack->targetDefense = 0;
    currentAttack->damage = 0;
    currentAttack->facingFlags = 0;
    currentAttack->resultFlags = currentAttack->actionFlags;
    currentAttack->hitChance = currentAttack->hitRate;
    currentAttack->targetReaction = battleActors[targetArg].evadeAnimation;
    currentAttack->targetStatus = battleActors[targetArg].statuses;
    currentAttack->targetLevel = battleActors[targetArg].level;
    currentAttack->targetHp = battleActors[targetArg].hp;
    currentAttack->targetMp = battleActors[targetArg].mp;
    currentAttack->targetTimers = &actorTimers[targetArg];
    currentAttack->targetPartyData = targetArg < 3 ? (TargetPartyState *)(targetArg * 52 + (int)&partyActors[0].character) : (TargetPartyState *)-1;
    currentAttack->shownSound = -1;
    currentAttack->shownImpact = -1;
    currentAttack->shownDamage = -1;
    ClearHitResult();
    if (!currentAttack->power) {
        currentAttack->targetReaction = 51;
    }
    if (RollStatusChange()) {
        currentAttack->statusesAtStake = 0;
        for (change = 0; change < 3; change++) {
            *(int *)((char *)currentAttack + change * 4 + 568) = *(int *)((char *)currentAttack + change * 4 + 128);
            if (!change && currentAttack->targetStatus & 0x4000) {
                *(int *)((char *)currentAttack + change * 4 + 568) = 0;
            }
            currentAttack->statusesAtStake |= *(int *)((char *)currentAttack + change * 4 + 568);
        }
    } else if (!currentAttack->power) {
        currentAttack->resultFlags |= 1;
    }
    currentAttack->targetImmunity = GetStatusImmunity(currentAttack->target, 1, currentAttack->statusRemoved & 1 ? 1 : 0);
    if (currentAttack->attackFlags & 0x400) {
        if (!(currentAttack->attackFlags & 4)) {
            currentAttack->targetDefense = ApplyStatBonus(targetArg, battleActors[targetArg].defense, 2);
        } else {
            currentAttack->targetDefense = ApplyStatBonus(targetArg, battleActors[targetArg].magicDefense, 3);
        }
    }
    if (currentAttack->targetDefense > 512) {
        currentAttack->targetDefense = 512;
    }
    if (targetArg >= 4) {
        currentAttack->targetEnemyIndex = formationEnemies[targetArg - 4].enemy;
    }
}

/* WHAT IT DOES: Clears the damage and all status changes of the hit that is being worked out.
 * HOW: Sets six values to 0.
 * Entry: none.
 * Exit: nothing; the current attack is changed. */
/* @implements 0x005DBC4D ff7 ClearHitResult */
void ClearHitResult(void)
{
    currentAttack->statusAdded = 0;
    currentAttack->statusRemoved = 0;
    currentAttack->statusFlipped = 0;
    currentAttack->statusesAtStake = 0;
    currentAttack->elementResult = 0;
    currentAttack->damage = 0;
}

/* WHAT IT DOES: Shows that an action fails, and why.
 * HOW: A party member plays the first part of the command's own animation and then steps back;
 *      the text is shown in between. For an enemy only the text with its name is shown.
 * Entry: the number of the text, or -1 for none.
 * Exit: nothing; animations and the text are queued. */
/* @implements 0x005DBCB0 ff7 ShowActionFailure */
void ShowActionFailure(int failText)
{
    s16 textValues[2];
    int animation;

    animation = 3;
    switch (currentAttack->effectKind) {
    case 2:
        animation = 56;
        break;
    case 3:
        animation = 54;
        break;
    case 13:
        animation = 55;
        break;
    case 20:
        animation = 53;
    }
    if (currentAttack->attacker < 3) {
        QueueAttackerScript(animation);
        if (failText != -1) {
            ShowBattleText(failText);
            QueueAttackerScript(59);
        }
        if (animation == 3) {
            QueueAttackerScript(4);
        }
    } else if (failText != -1) {
        textValues[0] = currentAttack->attacker;
        textValues[1] = 0xffff;
        if (actorTimers[currentAttack->attacker].sameKindNumber != 255) {
            textValues[1] = actorTimers[currentAttack->attacker].sameKindNumber;
        }
        ShowBattleTextWithValues(currentAttack->attacker, failText, 1, (u16 *)textValues);
    }
}

/* WHAT IT DOES: Takes the MP for an action, and tells whether silence, the frog status or a
 *      lack of MP stops it.
 * HOW: Silence stops magic, summons, enemy skills and attacks of the scene that cost MP. A frog
 *      can only attack, use items, cast spell 10, which makes and cures frogs, and use attacks
 *      of the scene that cost nothing. A flag of the actor and the end of a death sentence get
 *      round all this. The cost is 0 afterwards, so that it is paid once.
 * Entry: none; reads the current attack.
 * Exit: 1 when the action fails, else 0. */
/* @implements 0x005DBDDF ff7 CannotPayForAction */
int CannotPayForAction(void)
{
    int failText;
    int isBlocked;
    int fails;

    fails = 0;
    if (!(battleActors[currentAttack->attacker].flags & 0x400) && currentAttack->attackerScript != 52) {
        isBlocked = 0;
        if (currentAttack->attackerStatus & 0x80) {
            switch (currentAttack->effectKind) {
            case 2:
            case 3:
            case 13:
            case 21:
            case 22:
                isBlocked = 1;
                break;
            case 32:
                if (currentAttack->mpCost) {
                    isBlocked = 1;
                }
            }
        }
        if (currentAttack->attackerStatus & 0x800) {
            switch (currentAttack->effectKind) {
            case 1:
            case 4:
                break;
            case 2:
            case 21:
                if (currentAttack->attackId != 10) {
                    isBlocked = 1;
                }
                break;
            case 32:
                if (currentAttack->mpCost) {
                    isBlocked = 1;
                }
                break;
            default:
                isBlocked = 1;
            }
        }
        if (isBlocked) {
            ShowActionFailure(-1);
            fails = 1;
        } else if (battleActors[currentAttack->attacker].mp >= currentAttack->mpCost) {
            battleActors[currentAttack->attacker].mp -= currentAttack->mpCost;
        } else {
            failText = (currentAttack->attacker >= 3) + 91;
            ShowActionFailure(failText);
            fails = 1;
        }
    }
    currentAttack->mpCost = 0;
    return fails;
}

/* WHAT IT DOES: Tells whether a target takes no damage from attacks of this kind.
 * HOW: One flag of the target stands for magic and another for blows.
 * Entry: the target.
 * Exit: 1 when it is proof, else 0. */
/* @implements 0x005DBFFE ff7 IsProofAgainstAttack */
int IsProofAgainstAttack(int target)
{
    int isProof;

    isProof = 0;
    if (currentAttack->attackFlags & 4) {
        if (battleActors[target].flags & 0x200) {
            isProof = 1;
        }
    } else if (battleActors[target].flags & 0x100) {
        isProof = 1;
    }
    return isProof;
}

/* WHAT IT DOES: Tells whether an actor takes no damage at all from the current attack.
 * HOW: True when it is proof against this kind of attack, turned to stone or Peerless.
 * Entry: the actor.
 * Exit: 1 when it cannot be hurt, else 0. */
/* @implements 0x005DC05A ff7 CannotBeHurt */
int CannotBeHurt(int actor)
{
    int isSafe;

    isSafe = 0;
    if (IsProofAgainstAttack(actor) || battleActors[actor].statuses & 0x1004000) {
        isSafe = 1;
    }
    return isSafe;
}

/* WHAT IT DOES: Finds out whether the statuses of the current attack work on the target.
 * HOW: Always works from a chance of 252 on. An attack without status changes mostly counts as
 *      working too. It also always works when it turns a frog or a small target back, or gives
 *      the party haste, berserk or a shield (mask 0x900100). Otherwise the chance is raised by
 *      the materia, lowered by a third for several targets and halved for hits that repeat.
 *      Differences of level and magic are worked out but not used. Death fails for a target
 *      that was taken out of the battle.
 * Entry: none; reads the current attack.
 * Exit: 1 when they work, else 0. */
/* @implements 0x005DC099 ff7 RollStatusChange */
int RollStatusChange(void)
{
    int magicDifference;
    int levelDifference;
    int attackStatuses;
    int worksNow;
    int chance;

    chance = currentAttack->statusChance;
    levelDifference = currentAttack->attackerLevel - currentAttack->targetLevel;
    magicDifference = battleActors[currentAttack->attacker].magicAttack - battleActors[currentAttack->target].magicDefense;
    attackStatuses = currentAttack->statusInflicted | currentAttack->statusCured | currentAttack->statusToggled;
    worksNow = 1;
    if (currentAttack->attackerLevel < currentAttack->targetLevel) {
        levelDifference *= 2;
        magicDifference /= 16;
    } else {
        levelDifference /= 2;
        magicDifference /= 8;
    }
    if ((currentAttack->targetStatus & 0x800) == attackStatuses) {
        chance = 252;
    }
    if ((currentAttack->targetStatus & 0x1000) == attackStatuses) {
        chance = 252;
    }
    if (currentAttack->target < 3 && attackStatuses & 0x900100) {
        chance = 252;
    }
    if (chance < 252) {
        chance += chance * currentAttack->powerBonusPercent / 100;
        if ((currentAttack->targetFlags & 0xc) != 4 && currentAttack->targetCount > 1) {
            chance = chance * 2 / 3;
        }
        if (currentAttack->repeatHitsLeft) {
            chance >>= 1;
        }
        if (BattleRandomBelow(100) + 1 >= chance) {
            worksNow = 0;
        }
    }
    if (attackStatuses & 1 && removedActors & 1 << currentAttack->target) {
        worksNow = 0;
    }
    return worksNow;
}

/* WHAT IT DOES: Shows a miss when an attack that only brings statuses has done nothing.
 * HOW: Does so only when the target could have got one of them and has no number yet.
 * Entry: the target result.
 * Exit: nothing; a damage record may be made. */
/* @implements 0x005DC293 ff7 ShowStatusFailure */
void ShowStatusFailure(TargetResult *result)
{
    int changeable;
    int attackStatuses;

    attackStatuses = currentAttack->statusInflicted | currentAttack->statusCured | currentAttack->statusToggled;
    changeable = ~currentAttack->targetImmunity;
    if (attackStatuses & changeable && result->damageRecord == -1) {
        AddDamageNumber(result, -1, 0, -1, -1);
    }
}
