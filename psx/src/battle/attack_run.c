/* An attack from its first run to its last: the targets one by one, reflection, cover, and what each hit leaves. */
#include "ff7.h"
#include "attack.h"

#define ALL_SEVENS 7777
#define MOST_HP 9999
#define MOST_MP 999
#define SURE 252
#define FAR_ROW 16

/* The state of the rounds. */
#define ROUND_WAITS 1
#define ROUND_REFLECTED 2
#define ROUND_REPEATS 4

/* The effect kinds that need a rule of their own. */
#define KIND_MAGIC 2
#define KIND_SUMMON 3
#define KIND_ENEMY_SKILL 13
#define KIND_LIMIT 20
#define KIND_ENEMY_ATTACK 32

typedef struct {
    u8 from;
    u8 to;
} ScriptPair;

extern ScriptPair manyTargetAnimations[];
extern const s32 opposedStatusPairs[2][2];
extern s32 attackRoundFlags;
extern u16 roundTargets[];
extern u16 nextRoundTargets[];
extern s8 reflectionTargets[];
extern u16 reflectPassedActors;

extern u8 BattleRandomBelow(s32 limit);
extern void TryStealItem(void);
extern void ApplyPairedMateria(s32 bits);
extern void SaveAnimQueuePlace(void);
extern DamageRecord *NewDamageRecord(TargetResult *hit);
extern void ClearLastAnimRecordCamera(void);
extern u16 PickRandomMaskBit(u16 units);

s32 ActorsOnOtherSides(s32 unit, s32 target);
s32 PickRandomOpponent(s32 unit);
void QueueAttackAnimation(s32 targets);
void LetMemberCover(TargetResult *hit);
void ApplyElementToStatuses(void);
void ApplyElementToDamage(void);
void RemoveTargetsOutOfReach(void);
void LearnEnemySkill(void);
void ApplyPendingChange(s32 unit, s32 onMp);
void ShowPendingChange(s32 unit, s32 onMp);
void AddDamageNumber(TargetResult *hit, s16 amount, u16 flags, s16 sound, s16 hitEffect);
void CarryOutHit(s32 from, s32 target);
void ChooseHurtReaction(s32 revived);
void PrepareTarget(s32 target);
void ClearHitResult(void);
void ShowActionFailure(s32 text);
s32 CannotPayForAction(void);
s32 RollStatusChange(void);
void ShowStatusFailure(TargetResult *hit);

/*
 * @routine battle 800AA6E8 ActorsOnOtherSides
 * WHAT IT DOES: Says whether two units stand on different sides.
 * HOW: Counts how many of the two are below 4; one means different sides.
 * Entry: the two units. Exit: 1 or 0.
 */
s32 ActorsOnOtherSides(s32 unit, s32 target)
{
    s32 members;

    members = 0;
    if (unit < FIRST_ENEMY) {
        members++;
    }
    if (target < FIRST_ENEMY) {
        members++;
    }
    return members & 1;
}

/*
 * @routine battle 800AA700 PickRandomOpponent
 * WHAT IT DOES: Chooses a unit of the other side by chance.
 * HOW: Only one that can be aimed at.
 * Entry: the unit. Exit: the other one as a bit, 0 when there is none.
 */
s32 PickRandomOpponent(s32 unit)
{
    s32 side;

    side = unit < FIRST_ENEMY ? ENEMY_BITS : PARTY_BITS;
    side = PickRandomMaskBit(battleSetup.targetableActors & side);
    return side;
}

/*
 * @routine battle 800AA738 QueueAttackAnimation
 * WHAT IT DOES: Puts the attacker's own part of the round into the show.
 * HOW: Fills a new step from the work record. An enemy that is a frog plays 29, or 20 for its plain attack.
 *      A party member that hits several targets plays the partner of its animation from a table.
 * Entry: the targets. Exit: nothing; sets the number of targets.
 */
void QueueAttackAnimation(s32 targets)
{
    s32 i;
    AnimRecord *step;

    step = NewAnimRecord();
    currentAttack->targetCount = CountBits(targets);
    step->actor = currentAttack->attacker;
    step->kind = currentAttack->eventKind;
    step->animation = currentAttack->attackerScript;
    if (currentAttack->attacker >= FIRST_ENEMY && currentAttack->attackerStatus & FROG && step->animation != 52) {
        if (currentAttack->effectKind == KIND_ENEMY_ATTACK && currentAttack->effect == 255) {
            step->animation = 20;
        } else if (currentAttack->effectKind <= KIND_ENEMY_ATTACK) {
            step->animation = 29;
        }
    }
    if (currentAttack->attacker < PARTY && (currentAttack->targetCount > 1 || currentAttack->actionFlags & 0x20000)) {
        for (i = 0; i < 7; i++) {
            if (step->animation == manyTargetAnimations[i].from) {
                step->animation = manyTargetAnimations[i].to;
                break;
            }
        }
    }
    step->command = currentAttack->effectKind;
    step->action = currentAttack->effect;
    step->camera = currentAttack->targetCount > 1 ? currentAttack->cameraManyTargets : currentAttack->cameraSingleTarget;
    step->argument = currentAttack->actionNameId;
    step->clearedPart = 0;
}

/*
 * @routine battle 800AA950 LetMemberCover
 * WHAT IT DOES: Lets a party member step in front of another that is about to be hit.
 * HOW: Only for a blow on one member by somebody else. Every member of the same group that is able to and wins
 *      its cover chance is a candidate; one of them is drawn.
 * Entry: the hit. Exit: nothing; the hit's target can be another one, and its attacker the covered one.
 */
void LetMemberCover(TargetResult *hit)
{
    s32 chance;
    s32 i;
    s32 covering;
    s32 changes;
    s32 target;
    s32 place;
    s32 group;

    target = hit->target;
    group = 0;
    for (place = 0; place < 3; place++) {
        group = battleSetup.targetGroups[place];
        if (group & 1 << target) {
            break;
        }
    }
    if (target < PARTY && currentAttack->power && target != currentAttack->attacker && currentAttack->targetCount == 1) {
        changes = currentAttack->statusChange[0] | currentAttack->statusChange[1] | currentAttack->statusChange[2];
        if (!(currentAttack->attackFlags & IS_MAGIC) && !(changes & FROG) && (currentAttack->effectKind != KIND_ENEMY_ATTACK || currentAttack->effect == 255)) {
            covering = 0;
            for (i = 0; i < PARTY; i++) {
                if (!(battleWork.actorTimers[i].flags & 8) && group & 1 << i) {
                    chance = memberBattleRecords[i].coverChance;
                    if (chance && currentAttack->attacker != i && target != i
                        && !(battleScriptVars.battleActors[i].statuses & (SPECIAL_STATUS | BLINDED | PARALYSED | BERSERK | STONE | SMALL | FROG | STOPPED | CONFUSED | ASLEEP | DEAD))
                        && chance > BattleRandomBelow(100)) {
                        covering |= 1 << i;
                    }
                }
            }
            covering = PickRandomBit(covering & battleScriptVars.partyActorMask);
            if (covering) {
                hit->target = GetHighestBit(covering);
                hit->attacker = target;
                battleScriptVars.battleActors[hit->target].coveredName = battleScriptVars.battleActors[target].nameNumber;
            }
        }
    }
}

/*
 * @routine battle 800AABBC RunCurrentAttack
 * WHAT IT DOES: Carries the action out: every run, every round, every target.
 * HOW: A run takes the next attack of the list, finds the targets and prepares the formula. Its rounds hit
 *      them; targets that reflect make another round, in which they are the attackers, and a repeating
 *      action goes on until its hits are used up. Points that were absorbed are paid after each round.
 * Entry: nothing. Exit: nothing; the show holds what happened.
 */
void RunCurrentAttack(void)
{
    s32 statuses;
    s32 left;
    s32 other;
    s32 one;
    s32 targets;
    s32 next;
    s32 j;
    s32 i;

    attackRoundFlags = 0;
    if (currentAttack->attackerScript == -1) {
        return;
    }
    if (currentAttack->failText != -1) {
        ShowActionFailure(currentAttack->failText);
        return;
    }
    if (currentAttack->effectKind <= KIND_ENEMY_ATTACK && CannotPayForAction()) {
        return;
    }
    if (currentAttack->pairedBonuses) {
        ApplyPairedMateria(currentAttack->pairedBonuses);
    }
    currentAttack->runTargets = currentAttack->targetMask;
    currentAttack->basePower = currentAttack->power;
    while (--currentAttack->runsLeft != -1) {
        for (i = 0; i < 8; i++) {
            if (currentAttack->attacksToCome[i] != NOBODY) {
                next = currentAttack->attacksToCome[i];
                currentAttack->attacksToCome[i] = NOBODY;
                currentAttack->attackId = next & ~0x80;
                currentAttack->actionNameId = currentAttack->attackId;
                currentAttack->targetFlags = 255;
                LoadAttackData();
                if (next & 0x80) {
                    currentAttack->attackFlags &= ~NOT_CRITICAL;
                }
                break;
            }
        }
        reflectPassedActors = 0;
        currentAttack->targetMask = currentAttack->runTargets;
        currentAttack->randomHits = currentAttack->randomHitsLeft;
        AttackTargetsResolve();
        RemoveTargetsOutOfReach();
        if (currentAttack->actionFlags & 0x80000) {
            for (i = 0; i < UNITS; i++) {
                if (currentAttack->targetMask & 1 << i && battleScriptVars.battleActors[i].statuses & DEAD) {
                    currentAttack->targetMask &= ~(1 << i);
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
        for (i = 0; i < UNITS; i++) {
            nextRoundTargets[i] = 0;
            reflectionTargets[i] = -1;
        }
        PrepareDamageFormula();
        nextRoundTargets[currentAttack->attacker] = currentAttack->targetMask;
        attackRoundFlags |= 9;
        while (attackRoundFlags & ROUND_WAITS) {
            if (attackRoundFlags & (ROUND_REFLECTED | ROUND_REPEATS)) {
                attackRoundFlags &= ~ROUND_REFLECTED;
                if (currentAttack->effectKind != KIND_SUMMON) {
                    currentAttack->eventKind = 3;
                }
            }
            for (i = 0; i < UNITS; i++) {
                roundTargets[i] = nextRoundTargets[i];
                nextRoundTargets[i] = 0;
            }
            for (i = 0; i < UNITS; i++) {
                targets = roundTargets[i];
                if (targets) {
                    currentAttack->roundActor = i;
                    currentAttack->hitsLanded = 0;
                    currentAttack->randomHitsLeft = currentAttack->randomHits;
                    SaveAnimQueuePlace();
                    QueueAttackAnimation(targets);
                    do {
                        one = 0;
                        currentAttack->targetMask = targets;
                        if (currentAttack->randomHitsLeft) {
                            one = 1;
                        }
                        if (currentAttack->repeatHitsLeft && (currentAttack->targetFlags & 0xC) != 4) {
                            one = 1;
                        }
                        if (currentAttack->targetFlags & 0x80) {
                            one = 1;
                        }
                        if (currentAttack->effectKind == KIND_SUMMON) {
                            one = 0;
                        }
                        if (one) {
                            currentAttack->targetMask = PickRandomBit(currentAttack->targetMask);
                        }
                        for (j = 0; j < UNITS; j++) {
                            if (currentAttack->targetMask & 1 << j) {
                                CarryOutHit(i, j);
                            }
                        }
                        if (currentAttack->randomHitsLeft) {
                            currentAttack->randomHitsLeft--;
                        }
                    } while (currentAttack->randomHitsLeft);
                    EndTargetResults();
                    AttackSpecialRuleRun(5);
                }
            }
            for (i = 0; i < UNITS; i++) {
                if (battleWork.actorTimers[i].pendingHp) {
                    ShowPendingChange(i, 0);
                }
                if (battleWork.actorTimers[i].pendingMp) {
                    ShowPendingChange(i, 1);
                }
            }
            if (!(attackRoundFlags & ROUND_REFLECTED)) {
                if (currentAttack->repeatHitsLeft) {
                    currentAttack->repeatHitsLeft--;
                }
                if (currentAttack->repeatHitsLeft) {
                    left = currentAttack->targetMask;
                    if (currentAttack->effectKind == KIND_SUMMON) {
                        left = battleSetup.targetableActors & ENEMY_BITS;
                    }
                    if (left) {
                        for (other = 0; other < UNITS; other++) {
                            statuses = battleScriptVars.battleActors[other].statuses;
                            if (statuses & DEAD) {
                                left &= ~(1 << other);
                            }
                        }
                        nextRoundTargets[currentAttack->attacker] = left;
                        if (!left) {
                            currentAttack->repeatHitsLeft = 0;
                        }
                    }
                }
                if (currentAttack->repeatHitsLeft) {
                    attackRoundFlags |= ROUND_REPEATS;
                } else {
                    attackRoundFlags &= ~ROUND_WAITS;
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

/*
 * @routine battle 800AB308 ApplyElementToStatuses
 * WHAT IT DOES: Lets the target's elements change the statuses and the chance of the attack.
 * HOW: Turned round (0x40), statuses given and taken change places, and death becomes full recovery or the
 *      reverse. Death by element under formulas 3 and 4 fails when a number below 32 is not under the power.
 *      Without power, the double and half marks work on the chance to hit.
 * Entry: nothing. Exit: nothing.
 */
void ApplyElementToStatuses(void)
{
    s32 taken;

    if (currentAttack->elementResult & 0x40) {
        taken = currentAttack->newStatus[1];
        currentAttack->newStatus[1] = currentAttack->newStatus[0];
        currentAttack->newStatus[0] = taken;
        if (currentAttack->newStatus[0] & DEAD) {
            currentAttack->newStatus[0] &= ~DEAD;
            currentAttack->elementResult = 1;
        }
        if (currentAttack->newStatus[1] & DEAD) {
            currentAttack->newStatus[1] &= ~DEAD;
            currentAttack->elementResult = 0x80;
        }
    }
    if (currentAttack->elementResult & 1) {
        switch (currentAttack->damageRule) {
        case 3:
        case 4:
            if (BattleRandomBelow(32) >= currentAttack->power) {
                currentAttack->elementResult &= ~1;
                currentAttack->elementResult |= 0x20;
            }
            break;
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

/*
 * @routine battle 800AB480 ApplyElementToDamage
 * WHAT IT DOES: Lets the target's elements change the damage.
 * HOW: Turned round, harm heals. Else it is doubled or halved. Death by element sets the death status and
 *      shows a word, full recovery fills HP and MP, and an element that does nothing makes the attack miss
 *      when it brings a status or is poison.
 * Entry: nothing. Exit: nothing.
 */
void ApplyElementToDamage(void)
{
    if (currentAttack->elementResult & 0x40) {
        currentAttack->damageFlags ^= HEALS;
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
        if (currentAttack->targetStatus & DEAD) {
            currentAttack->resultFlags |= MISSED | NO_NUMBER;
            ClearHitResult();
        } else {
            currentAttack->newStatus[0] |= DEAD;
            currentAttack->newStatus[1] &= ~DEAD;
            currentAttack->resultFlags &= ~NO_NUMBER;
            currentAttack->damageFlags &= ~HEALS;
            currentAttack->shownDamage = -2;
        }
    } else if (currentAttack->elementResult & 0x80) {
        battleScriptVars.battleActors[currentAttack->target].hp = battleScriptVars.battleActors[currentAttack->target].maxHp;
        battleScriptVars.battleActors[currentAttack->target].mp = battleScriptVars.battleActors[currentAttack->target].maxMp;
        currentAttack->damageFlags = HEALS;
        currentAttack->resultFlags &= ~NO_NUMBER;
        currentAttack->newStatus[0] &= ~DEAD;
        currentAttack->shownDamage = -3;
    } else if (currentAttack->elementResult & 0x20) {
        if (currentAttack->statusesTried || currentAttack->elements & 8) {
            currentAttack->resultFlags |= MISSED;
        }
        ClearHitResult();
    }
}

/*
 * @routine battle 800AB674 RemoveTargetsOutOfReach
 * WHAT IT DOES: Takes enemies that stand far off out of reach of a party member's blows.
 * HOW: Only for attacks with one of the elements 0x1C00 and for effect kind 5. Rows from 16 on are far. The
 *      right equipment reaches them all the same and only marks the action.
 * Entry: nothing. Exit: nothing; sets a text when no target is left.
 */
void RemoveTargetsOutOfReach(void)
{
    s32 left;
    s32 i;

    if (!(currentAttack->actionFlags & 0x10)) {
        if (currentAttack->attacker < PARTY && (currentAttack->elements & 0x1C00 || currentAttack->effectKind == 5)) {
            left = currentAttack->targetMask;
            for (i = FIRST_ENEMY; i < UNITS; i++) {
                if (battleScriptVars.battleActors[i].row >= FAR_ROW) {
                    left &= ~(1 << i);
                }
            }
            if (left != currentAttack->targetMask) {
                if (memberBattleRecords[currentAttack->attacker].flags & 4) {
                    currentAttack->actionFlags |= 0x20000;
                } else {
                    currentAttack->targetMask = left;
                    if (!left) {
                        currentAttack->failText = 119;
                    }
                }
            }
        }
    }
}

/*
 * @routine battle 800AB788 LearnEnemySkill
 * WHAT IT DOES: Lets a party member learn the enemy skill it was hit with.
 * HOW: The skills begin at attack 72. Not in the arena, and only one it does not know yet; a text and a job
 *      for the rules follow.
 * Entry: nothing. Exit: nothing.
 */
void LearnEnemySkill(void)
{
    u16 attack;
    s32 skill;

    skill = 1 << (currentAttack->attackId - 72);
    if (!(battleSetup.battleModeFlags & 0x40) && !(currentAttack->targetPartyData->knownEnemySkills & skill)) {
        currentAttack->targetPartyData->knownEnemySkills |= skill;
        attack = currentAttack->attackId;
        ShowBattleTextWithValues(currentAttack->target, 115, 1, &attack);
        QueueBattleEvent(TO_RULES, currentAttack->target, 18, attack);
        currentAttack->targetReaction = 10;
    }
}

/*
 * @routine battle 800AB830 ApplyPendingChange
 * WHAT IT DOES: Makes the HP or MP a unit still has to lose or gain take effect.
 * HOW: Takes the amount out of the unit's record, below 0 it heals, and treats it as a hit on that unit.
 * Entry: the unit, 0 for HP or 1 for MP. Exit: nothing; adds a hit to the show.
 */
void ApplyPendingChange(s32 unit, s32 onMp)
{
    s32 flags;
    s32 amount;
    TargetResult *hit;

    flags = 1;
    if (onMp) {
        amount = battleWork.actorTimers[unit].pendingMp;
        battleWork.actorTimers[unit].pendingMp = 0;
    } else {
        amount = battleWork.actorTimers[unit].pendingHp;
        battleWork.actorTimers[unit].pendingHp = 0;
    }
    currentAttack->target = unit;
    if (onMp) {
        currentAttack->damageFlags = ON_MP;
    } else {
        currentAttack->damageFlags = 0;
    }
    if (amount < 0) {
        amount = -amount;
        currentAttack->damageFlags |= HEALS;
    }
    if (CannotBeHurt(unit)) {
        amount = 0;
    }
    currentAttack->damage = amount;
    ApplyAttackDamage();
    if (battleScriptVars.battleActors[unit].statuses & DEAD) {
        flags |= 4;
        currentAttack->killedTargets |= 1 << unit;
    }
    hit = NewTargetResult();
    hit->target = unit;
    hit->attacker = unit;
    hit->reaction = 46;
    hit->flags = flags;
    hit->statuses = battleScriptVars.battleActors[unit].statuses;
    AddDamageNumber(hit, currentAttack->damage, currentAttack->damageFlags, -1, -1);
}

/*
 * @routine battle 800AB9C4 ShowPendingChange
 * WHAT IT DOES: Gives a unit's HP or MP that are still to come a step of their own in the show.
 * HOW: Adds the step, lets the change take effect and ends the step's hits. Not for a dead unit.
 * Entry: the unit, 0 for HP or 1 for MP. Exit: nothing.
 */
void ShowPendingChange(s32 unit, s32 onMp)
{
    AnimRecord *step;

    if (!(battleScriptVars.battleActors[unit].statuses & DEAD)) {
        step = NewAnimRecord();
        step->actor = unit;
        step->kind = 1;
        step->animation = 46;
        step->command = 0;
        step->action = 0;
        step->camera = -1;
        step->argument = 0;
        step->clearedPart = 0;
        ApplyPendingChange(unit, onMp);
        EndTargetResults();
    }
}

/*
 * @routine battle 800ABA68 AddDamageNumber
 * WHAT IT DOES: Gives a hit its numbers.
 * HOW: Fills a new record and adds the HP and MP the target has now.
 * Entry: the hit, the amount, the damage flags, the sound, the mark shown. Exit: nothing.
 */
void AddDamageNumber(TargetResult *hit, s16 amount, u16 flags, s16 sound, s16 hitEffect)
{
    s32 unit;
    DamageRecord *numbers;

    unit = hit->target;
    numbers = NewDamageRecord(hit);
    numbers->amount = amount;
    numbers->flags = flags;
    numbers->sound = sound;
    numbers->hitEffect = hitEffect;
    numbers->hpLeft = battleScriptVars.battleActors[unit].hp;
    numbers->mpLeft = battleScriptVars.battleActors[unit].mp;
}

/*
 * @routine battle 800ABB0C CarryOutHit
 * WHAT IT DOES: Carries the attack out on one target.
 * HOW: Lets others cover, sets the target up, works out elements and damage, and tests for a miss and for
 *      reflection, which sends the attack to a unit of the other side in the next round. Then the damage is
 *      cut off at the highest value, the statuses are given, taken and changed over, and the hit's record is
 *      filled. A table holds two pairs of statuses that end each other. An attacker that shows 7777 HP does
 *      7777 damage.
 * Entry: the attacker of this round, the target. Exit: nothing.
 */
void CarryOutHit(s32 from, s32 target)
{
    s32 before;
    s32 which;
    s32 pair;
    s32 status;
    s32 allowed;
    s32 others;
    s32 back;
    s32 reflected;
    s32 mpLimit;
    TargetResult *hit;
    s32 limit;
    s32 hpLimit;

    hit = NewTargetResult();
    hit->target = target;
    hit->attacker = from;
    hit->flags = 0;
    battleScriptVars.battleActors[target].coveredName = NOBODY;
    LetMemberCover(hit);
    PrepareTarget(hit->target);
    if (hit->target != target) {
        ClearLastAnimRecordCamera();
        currentAttack->resultFlags |= COVERED;
    }
    target = currentAttack->target;
    SetAttackReactions();
    ApplyElementToStatuses();
    if (currentAttack->elements & 0x200) {
        currentAttack->damageFlags |= HEALS;
    }
    if (!(currentAttack->attackFlags & ON_HP)) {
        currentAttack->damageFlags |= ON_MP;
    }
    if (battleScriptVars.battleActors[target].flags & 0x4000) {
        currentAttack->resultFlags |= MISSED;
    }
    if (!(currentAttack->resultFlags & MISSED)) {
        RunDamageFormula();
    }
    AttackSpecialRuleRun(3);
    if (!currentAttack->power) {
        currentAttack->resultFlags |= NO_NUMBER;
    }
    if (IsProofAgainstAttack(target)) {
        currentAttack->elementResult = 0x20;
    }
    ApplyElementToDamage();
    reflected = !(currentAttack->attackFlags & PASSES_REFLECT) && !(reflectPassedActors & 1 << target) && currentAttack->targetStatus & REFLECT;
    if (!(currentAttack->attackFlags & HITS_THE_DEAD) && !reflected && !(currentAttack->targetStatus & DEAD) && !(currentAttack->elementResult & 0xC1)) {
        currentAttack->resultFlags |= MISSED;
    }
    if (!(currentAttack->resultFlags & MISSED)) {
        currentAttack->hitsLanded++;
        hit->flags |= 1;
        AttackSpecialRuleRun(4);
        if (currentAttack->attacker != target) {
            currentAttack->hitTargets |= 1 << target;
        }
        if (currentAttack->resultFlags & 4 && currentAttack->randomHitsLeft <= 8) {
            TryStealItem();
        }
        if (reflected) {
            if (ActorsOnOtherSides(from, target)) {
                back = from;
            } else {
                if (reflectionTargets[target] == -1) {
                    others = PickRandomOpponent(target);
                    reflectionTargets[target] = GetHighestBit(others);
                }
                back = reflectionTargets[target];
            }
            attackRoundFlags |= ROUND_REFLECTED;
            nextRoundTargets[target] |= 1 << back;
            ClearHitResult();
            if (currentAttack->targetTimers->statusImmunity & REFLECT) {
                reflectPassedActors |= 1 << target;
            } else if (currentAttack->targetTimers->reflectsLeft) {
                currentAttack->targetTimers->reflectsLeft--;
            } else {
                currentAttack->newStatus[1] |= REFLECT;
            }
            currentAttack->resultFlags |= NO_NUMBER;
            hit->flags |= 2;
            if (target < PARTY) {
                currentAttack->targetReaction = 10;
            }
        }
        if (currentAttack->resultFlags & BARRIER_SEEN) {
            hit->flags |= 0x10;
        }
        if (currentAttack->resultFlags & MAGIC_BARRIER_SEEN) {
            hit->flags |= 0x20;
        }
    } else {
        ClearHitResult();
    }
    if (target < PARTY) {
        hpLimit = battleWork.partyActors[target].hpLimit;
        mpLimit = battleWork.partyActors[target].mpLimit;
    } else {
        hpLimit = MOST_HP;
        mpLimit = MOST_MP;
    }
    if (currentAttack->damageFlags & ON_MP) {
        limit = mpLimit;
    } else {
        limit = hpLimit;
    }
    if (currentAttack->damage > limit) {
        currentAttack->damage = limit;
    }
    if (CannotBeHurt(target)) {
        currentAttack->damage = 0;
    }
    if (currentAttack->damage && battleWork.actorTimers[currentAttack->attacker].shownHp == ALL_SEVENS) {
        currentAttack->damage = ALL_SEVENS;
    }
    if (!(currentAttack->resultFlags & (MISSED | NO_NUMBER))) {
        if (!(currentAttack->damageFlags & HEALS) && currentAttack->attacker != target) {
            currentAttack->harmedTargets |= 1 << target;
        }
        if (currentAttack->shownDamage == -1) {
            currentAttack->shownDamage = currentAttack->damage;
        }
        currentAttack->resultImpact = currentAttack->impactEffect;
        if (currentAttack->damageFlags & CRITICAL) {
            currentAttack->resultSound = currentAttack->criticalSound;
        } else {
            currentAttack->resultSound = currentAttack->hitSound;
        }
        if (currentAttack->damageFlags & HEALS || !currentAttack->shownDamage) {
            currentAttack->targetReaction = 51;
        } else {
            ChooseHurtReaction(0);
        }
    } else if (currentAttack->resultFlags & MISSED) {
        currentAttack->resultSound = currentAttack->missSound;
    } else {
        currentAttack->resultSound = currentAttack->hitSound;
        if (currentAttack->elementResult & 1) {
            ChooseHurtReaction(0);
        }
    }
    if (!(currentAttack->resultFlags & MISSED)) {
        allowed = ~currentAttack->targetImmunity;
        status = currentAttack->targetStatus;
        before = status;
        for (pair = 0; pair < 2; pair++) {
            for (which = 0; which < 2; which++) {
                if (currentAttack->newStatus[0] & opposedStatusPairs[pair][which]) {
                    if (pair == 1 && status & opposedStatusPairs[pair][which ^ 1]) {
                        currentAttack->newStatus[0] &= ~opposedStatusPairs[pair][which];
                    }
                    currentAttack->newStatus[1] |= opposedStatusPairs[pair][which ^ 1];
                }
            }
        }
        if (currentAttack->shownDamage == -2) {
            allowed |= DEAD;
        }
        status |= currentAttack->newStatus[0] & allowed;
        status &= ~(currentAttack->newStatus[1] & allowed);
        status ^= currentAttack->newStatus[2] & allowed;
        currentAttack->targetStatus = status;
        battleScriptVars.battleActors[target].statuses = status;
        if (before != status) {
            if (status & currentAttack->statusesTried && currentAttack->attacker != target) {
                currentAttack->harmedTargets |= 1 << target;
            }
            if ((before ^ status) & DEAD) {
                ChooseHurtReaction(before & DEAD);
            } else {
                hit->flags |= 8;
            }
        } else {
            currentAttack->resultFlags |= STATUS_KEPT;
        }
    } else {
        currentAttack->resultFlags |= STATUS_KEPT;
    }
    ApplyAttackDamage();
    if ((currentAttack->resultFlags & 0x40001) == 0x40001) {
        currentAttack->resultFlags &= ~NO_NUMBER;
    }
    if (!(currentAttack->resultFlags & NO_NUMBER)) {
        AddDamageNumber(hit, currentAttack->shownDamage, currentAttack->damageFlags, currentAttack->resultSound, currentAttack->resultImpact);
    } else if (currentAttack->resultFlags & STATUS_KEPT) {
        ShowStatusFailure(hit);
    }
    if (!(currentAttack->attackFlags & NO_DRAIN)) {
        AbsorbAttackDamage();
    }
    if (currentAttack->actionFlags & 0x80) {
        AddPendingHpMpLoss(currentAttack->roundActor, currentAttack->target, currentAttack->damage / 100, 1);
    }
    if (currentAttack->actionFlags & 0x40) {
        AddPendingHpMpLoss(currentAttack->roundActor, currentAttack->target, currentAttack->damage / 10, 2);
    }
    if (target < PARTY && currentAttack->attacker >= FIRST_ENEMY && currentAttack->targetPartyData->knownEnemySkills && currentAttack->effectKind == KIND_ENEMY_SKILL) {
        LearnEnemySkill();
    }
    hit->statuses = battleScriptVars.battleActors[target].statuses;
    hit->reaction = currentAttack->targetReaction;
    if (currentAttack->resultFlags & COVERED) {
        hit->reaction = 9;
    }
    if (battleScriptVars.battleActors[target].statuses & DEAD) {
        hit->flags |= 4;
        hit->flags &= 0xFFF7;
        currentAttack->killedTargets |= 1 << target;
        if (currentAttack->effectKind == 26) {
            if (battleSetup.shownActors[target].deathEffect < 17) {
                battleSetup.shownActors[target].deathEffect = 8;
            }
            AddDamageNumber(hit, -2, 0, currentAttack->resultSound, currentAttack->impactEffect);
        }
    }
}

/*
 * @routine battle 800AC6B4 ChooseHurtReaction
 * WHAT IT DOES: Chooses the animation the target plays for the hit.
 * HOW: An enemy that comes back to life plays 57. A stopped target plays 48, a frog 5, the others their own.
 * Entry: not 0: the target was dead before. Exit: nothing.
 */
void ChooseHurtReaction(s32 revived)
{
    if (revived) {
        if (currentAttack->target >= FIRST_ENEMY) {
            currentAttack->targetReaction = 57;
        }
    } else if (currentAttack->targetStatus & STOPPED) {
        currentAttack->targetReaction = 48;
    } else if (currentAttack->targetStatus & FROG) {
        currentAttack->targetReaction = 5;
    } else {
        currentAttack->targetReaction = GetTargetHurtAnimation();
    }
}

/*
 * @routine battle 800AC73C PrepareTarget
 * WHAT IT DOES: Sets the work record up for one target.
 * HOW: Copies what the hit needs from the target's records and clears the results. When the statuses win
 *      their chance they are copied for this target; a stone target cannot be given any. The defence, for
 *      blows or for magic, is at most 512.
 * Entry: the target. Exit: nothing.
 */
void PrepareTarget(s32 target)
{
    s32 i;

    currentAttack->target = target;
    currentAttack->targetEnemyIndex = -1;
    currentAttack->clearedResult = 0;
    currentAttack->damageFlags = 0;
    currentAttack->targetDefense = 0;
    currentAttack->damage = 0;
    currentAttack->facingFlags = 0;
    currentAttack->resultFlags = currentAttack->actionFlags;
    currentAttack->hitChance = currentAttack->hitRate;
    currentAttack->targetReaction = battleScriptVars.battleActors[target].defaultReaction;
    currentAttack->targetStatus = battleScriptVars.battleActors[target].statuses;
    currentAttack->targetLevel = battleScriptVars.battleActors[target].level;
    currentAttack->targetHp = battleScriptVars.battleActors[target].hp;
    currentAttack->targetMp = battleScriptVars.battleActors[target].mp;
    currentAttack->targetTimers = &battleWork.actorTimers[target];
    if (target < PARTY) {
        currentAttack->targetPartyData = &battleWork.partyActors[target];
    } else {
        currentAttack->targetPartyData = (PartyWork *)-1;
    }
    currentAttack->resultSound = -1;
    currentAttack->resultImpact = -1;
    currentAttack->shownDamage = -1;
    ClearHitResult();
    if (!currentAttack->power) {
        currentAttack->targetReaction = 51;
    }
    if (RollStatusChange()) {
        currentAttack->statusesTried = 0;
        for (i = 0; i < 3; i++) {
            currentAttack->newStatus[i] = currentAttack->statusChange[i];
            if (!i && currentAttack->targetStatus & STONE) {
                currentAttack->newStatus[i] = 0;
            }
            currentAttack->statusesTried |= currentAttack->newStatus[i];
        }
    } else if (!currentAttack->power) {
        currentAttack->resultFlags |= MISSED;
    }
    currentAttack->targetImmunity = GetStatusImmunity(currentAttack->target, 1, currentAttack->newStatus[1] & DEAD ? 1 : 0);
    if (currentAttack->attackFlags & USES_DEFENSE) {
        if (!(currentAttack->attackFlags & IS_MAGIC)) {
            currentAttack->targetDefense = ApplyStatBonus(target, battleScriptVars.battleActors[target].defense, 2);
        } else {
            currentAttack->targetDefense = ApplyStatBonus(target, battleScriptVars.battleActors[target].magicDefense, 3);
        }
    }
    if (currentAttack->targetDefense > 512) {
        currentAttack->targetDefense = 512;
    }
    if (target >= FIRST_ENEMY) {
        currentAttack->targetEnemyIndex = battleSetup.formationEnemies[target - FIRST_ENEMY].enemy;
    }
}

/*
 * @routine battle 800ACA24 ClearHitResult
 * WHAT IT DOES: Clears what the attack does to the target.
 * HOW: No statuses, no element result, no damage.
 * Entry: nothing. Exit: nothing.
 */
void ClearHitResult(void)
{
    currentAttack->newStatus[0] = 0;
    currentAttack->newStatus[1] = 0;
    currentAttack->newStatus[2] = 0;
    currentAttack->statusesTried = 0;
    currentAttack->elementResult = 0;
    currentAttack->damage = 0;
}

/*
 * @routine battle 800ACA4C ShowActionFailure
 * WHAT IT DOES: Shows that the action fails.
 * HOW: A party member plays an animation for the kind of action and the text comes with it. For an enemy only
 *      the text is shown, with its name and its number among those of that name.
 * Entry: the text, -1 for none. Exit: nothing.
 */
void ShowActionFailure(s32 text)
{
    u16 args[2];
    s32 script;

    script = 3;
    switch (currentAttack->effectKind) {
    case KIND_MAGIC:
        script = 56;
        break;
    case KIND_SUMMON:
        script = 54;
        break;
    case KIND_ENEMY_SKILL:
        script = 55;
        break;
    case KIND_LIMIT:
        script = 53;
        break;
    }
    if (currentAttack->attacker < PARTY) {
        QueueAttackerScript(script);
        if (text != -1) {
            ShowBattleText(text);
            QueueAttackerScript(59);
        }
        if (script == 3) {
            QueueAttackerScript(4);
        }
    } else if (text != -1) {
        args[0] = currentAttack->attacker;
        args[1] = NOTHING;
        if (battleWork.actorTimers[currentAttack->attacker].sameKindNumber != NOBODY) {
            args[1] = battleWork.actorTimers[currentAttack->attacker].sameKindNumber;
        }
        ShowBattleTextWithValues(currentAttack->attacker, text, 1, args);
    }
}

/*
 * @routine battle 800ACB98 CannotPayForAction
 * WHAT IT DOES: Tests whether a status or too little MP stops the action, and pays the MP.
 * HOW: Silence stops magic, summons and enemy skills, and an enemy's attack that costs MP. A frog can only do
 *      a few things, among them magic 10. Animation 52 and units with the mark 0x400 are not tested.
 * Entry: nothing. Exit: 1 when the action fails. The cost is 0 afterwards.
 */
s32 CannotPayForAction(void)
{
    s32 text;
    s32 stopped;
    s32 fails;

    fails = 0;
    if (!(battleScriptVars.battleActors[currentAttack->attacker].flags & 0x400) && currentAttack->attackerScript != 52) {
        stopped = 0;
        if (currentAttack->attackerStatus & SILENCED) {
            switch (currentAttack->effectKind) {
            case 2:
            case 3:
            case 13:
            case 21:
            case 22:
                stopped = 1;
                break;
            case 32:
                if (currentAttack->mpCost) {
                    stopped = 1;
                }
                break;
            }
        }
        if (currentAttack->attackerStatus & FROG) {
            switch (currentAttack->effectKind) {
            case 1:
            case 4:
                break;
            case 2:
            case 21:
                if (currentAttack->attackId != 10) {
                    stopped = 1;
                }
                break;
            case 32:
                if (currentAttack->mpCost) {
                    stopped = 1;
                }
                break;
            default:
                stopped = 1;
                break;
            }
        }
        if (stopped) {
            ShowActionFailure(-1);
            fails = 1;
        } else if (battleScriptVars.battleActors[currentAttack->attacker].mp >= currentAttack->mpCost) {
            battleScriptVars.battleActors[currentAttack->attacker].mp -= currentAttack->mpCost;
        } else {
            text = currentAttack->attacker < PARTY ? 91 : 92;
            ShowActionFailure(text);
            fails = 1;
        }
    }
    currentAttack->mpCost = 0;
    return fails;
}

/*
 * @routine battle 800ACD88 IsProofAgainstAttack
 * WHAT IT DOES: Says whether a unit is safe from this kind of attack.
 * HOW: One flag of the unit is for magic, another for blows.
 * Entry: the unit. Exit: 1 or 0.
 */
s32 IsProofAgainstAttack(s32 unit)
{
    s32 safe;

    safe = 0;
    if (currentAttack->attackFlags & IS_MAGIC) {
        if (battleScriptVars.battleActors[unit].flags & 0x200) {
            safe = 1;
        }
    } else if (battleScriptVars.battleActors[unit].flags & 0x100) {
        safe = 1;
    }
    return safe;
}

/*
 * @routine battle 800ACE14 CannotBeHurt
 * WHAT IT DOES: Says whether a unit cannot be damaged.
 * HOW: It is safe from this kind of attack, peerless, or made of stone.
 * Entry: the unit. Exit: 1 or 0.
 */
s32 CannotBeHurt(s32 unit)
{
    s32 safe;

    safe = 0;
    if (IsProofAgainstAttack(unit) || battleScriptVars.battleActors[unit].statuses & (PEERLESS | STONE)) {
        safe = 1;
    }
    return safe;
}

/*
 * @routine battle 800ACE88 RollStatusChange
 * WHAT IT DOES: Draws whether the attack's statuses work on the target.
 * HOW: A chance of 252 and more always works: so does ending a frog's or a small target's state alone, and
 *      haste, shield or berserk on a party member. Else a bonus is added, several targets take a third off,
 *      and a repeated action halves it. Death does not work on a unit that was removed. The differences of
 *      level and magic are worked out and not used.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 RollStatusChange(void)
{
    s32 magic;
    s32 levels;
    s32 changes;
    s32 works;
    s32 chance;

    chance = currentAttack->statusChance;
    levels = currentAttack->attackerLevel - currentAttack->targetLevel;
    magic = battleScriptVars.battleActors[currentAttack->attacker].magicAttack - battleScriptVars.battleActors[currentAttack->target].magicDefense;
    changes = currentAttack->statusChange[0] | currentAttack->statusChange[1] | currentAttack->statusChange[2];
    works = 1;
    if (currentAttack->attackerLevel < currentAttack->targetLevel) {
        levels *= 2;
        magic /= 16;
    } else {
        levels /= 2;
        magic /= 8;
    }
    if ((currentAttack->targetStatus & FROG) == changes) {
        chance = SURE;
    }
    if ((currentAttack->targetStatus & SMALL) == changes) {
        chance = SURE;
    }
    if (currentAttack->target < PARTY && changes & (BERSERK | SHIELDED | HASTED)) {
        chance = SURE;
    }
    if (chance < SURE) {
        chance += chance * currentAttack->powerBonusPercent / 100;
        if ((currentAttack->targetFlags & 0xC) != 4 && currentAttack->targetCount > 1) {
            chance = chance * 2 / 3;
        }
        if (currentAttack->repeatHitsLeft) {
            chance >>= 1;
        }
        if (BattleRandomBelow(100) + 1 >= chance) {
            works = 0;
        }
    }
    if (changes & DEAD && battleWork.removedActors & 1 << currentAttack->target) {
        works = 0;
    }
    return works;
}

/*
 * @routine battle 800AD088 ShowStatusFailure
 * WHAT IT DOES: Shows a miss when the attack's statuses changed nothing.
 * HOW: Only when the target is not immune to all of them and the hit has no numbers yet.
 * Entry: the hit. Exit: nothing.
 */
void ShowStatusFailure(TargetResult *hit)
{
    s32 allowed;
    s32 changes;

    changes = currentAttack->statusChange[0] | currentAttack->statusChange[1] | currentAttack->statusChange[2];
    allowed = ~currentAttack->targetImmunity;
    if (changes & allowed && hit->damageRecord == -1) {
        AddDamageNumber(hit, -1, 0, -1, -1);
    }
}
