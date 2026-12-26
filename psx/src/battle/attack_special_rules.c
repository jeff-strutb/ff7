/* The special rules an attack can have: 36 of them, called at six moments of the action. */
#include "ff7.h"
#include "attack.h"

#define LIMIT_MISS 127
#define FIRST_SLOT_ATTACK 104
#define FIRST_TOY 56
#define MOST_TOY 15

/* The moments: before and after the damage is worked out, when the rule is set, after the hit test and the
 * damage, when the hit lands, at the end of a round. */
#define BEFORE_DAMAGE 0
#define AFTER_DAMAGE 1
#define WHEN_SET 2
#define AFTER_TEST 3
#define WHEN_HIT 4
#define ROUND_END 5

/* A kind of materia: what AP each level needs. NOTHING: the level does not exist. */
typedef struct {
    u16 apNeeded[4];                    /* 0x00  in hundreds */
    u8 unk08[12];                       /* 0x08 */
} MateriaRecord;

extern const u16 specialRuleMoments[];
extern const s8 mergeStatPercents[];
extern u8 slotReelRows[][3];
extern MateriaRecord materia_records[];

extern u8 BattleRandomByte(void);
extern u8 BattleRandomBelow(s32 limit);
extern void RestoreAnimQueuePlace(void);
extern void QueueBattleCommand(s32 unit, s32 priority, s32 command, s32 param, s32 targets);
extern s32 IsActorNearDeath(s32 unit);
extern s32 IsFrontOrBackAttack(void);

void RollSlotsLimit(void);
void MergePartyStats(void);
void StartVincentTransform(void);
void ScaleDamageByOwnStatuses(void);
void ScaleDamageByDanger(void);
void ScaleDamageByWeaponAp(void);
void ScaleDamageByDeadAllies(void);

/*
 * @routine battle 800A8E84 AttackSpecialRuleRun
 * WHAT IT DOES: Carries out the attack's special rule, if it has a part to play at this moment.
 * HOW: A table has a bit for each moment a rule works at. The rules are the cases of one switch: random hits,
 *      stealing gil, levels, limits, removing the target, and powers that follow HP, MP, kills or the gauge.
 * Entry: the moment, 0 to 5. Exit: -1 when the attack has no rule, else 0.
 */
s32 AttackSpecialRuleRun(s32 moment)
{
    s32 bit35;
    s32 bit27;
    s32 left;
    s32 side;
    s32 chosen;
    s32 attack;
    s32 stops;
    s32 character;
    s32 first;
    s32 learned;
    s32 bit18;
    s32 bit17;
    s32 members;
    s32 enemy;
    s32 count;
    s32 levels;
    u16 gil;
    s32 turned;
    s32 unit;
    PartyWork *member;
    s32 j;
    s32 i;

    if (currentAttack->specialRoutine == -1) {
        return -1;
    }
    if (specialRuleMoments[currentAttack->specialRoutine] & 1 << moment) {
        unit = currentAttack->attacker;
        member = &battleWork.partyActors[unit];
        switch (currentAttack->specialRoutine) {
        case 0:
            currentAttack->randomHitsLeft = currentAttack->specialParameter;
            break;
        case 1:
            switch (moment) {
            case WHEN_SET:
                currentAttack->actionFlags |= 0x40000;
                break;
            case AFTER_TEST:
                if (currentAttack->elementResult & 0x80) {
                    currentAttack->resultFlags |= MISSED;
                }
                break;
            case WHEN_HIT:
                if (currentAttack->target >= FIRST_ENEMY) {
                    battleWork.unreactingActors |= 1 << currentAttack->target;
                }
                break;
            case ROUND_END:
                if (!currentAttack->hitsLanded) {
                    currentAttack->runsLeft++;
                    currentAttack->actionNameId = 97;
                    RestoreAnimQueuePlace();
                    AddFollowingAttack(currentAttack->actionNameId);
                }
                break;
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
            turned = battleScriptVars.battleActors[currentAttack->target].flags & 0x80 ? 1 : 0;
            turned ^= currentAttack->specialParameter;
            currentAttack->facingFlags &= ~1;
            currentAttack->damageFlags &= ~CRITICAL;
            if (!turned) {
                currentAttack->facingFlags |= 1;
            }
            break;
        case 5:
            switch (moment) {
            case WHEN_SET:
                if (!(battleSetup.formationFlags & 4)) {
                    currentAttack->failText = 54;
                }
                break;
            case ROUND_END:
                battleScriptVars.battleEndFlags |= 8;
                break;
            }
            break;
        case 6:
            if (currentAttack->target < PARTY) {
                gil = currentAttack->attackerLevel * 20;
                if (gil > savedGame.partyGil) {
                    gil = savedGame.partyGil;
                }
                if (gil && gil + battleScriptVars.battleActors[unit].stolenGil < 0xFFFF) {
                    battleScriptVars.battleActors[unit].stolenGil += gil;
                    savedGame.partyGil -= gil;
                    ShowBattleTextWithValues(unit, 85, 1, &gil);
                }
            }
            if (!currentAttack->power) {
                currentAttack->resultFlags |= NO_NUMBER;
                currentAttack->targetReaction = battleScriptVars.battleActors[currentAttack->target].hurtAnimation;
            }
            break;
        case 7:
            if (battleScriptVars.battleActors[unit].stolenItem == NOTHING && currentAttack->target < PARTY) {
                QueueBattleEvent(TO_MENU, unit, 11, 0);
            }
            if (!currentAttack->power) {
                currentAttack->resultFlags |= NO_NUMBER;
                currentAttack->targetReaction = battleScriptVars.battleActors[currentAttack->target].hurtAnimation;
            }
            break;
        case 8:
            currentAttack->power = BattleRandomBelow(7);
            currentAttack->effect += currentAttack->power;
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
            levels = 0;
            count = 0;
            for (enemy = FIRST_ENEMY; enemy < UNITS; enemy++) {
                if (currentAttack->targetMask & 1 << enemy) {
                    levels += battleScriptVars.battleActors[enemy].level;
                    count++;
                }
            }
            if (count) {
                levels /= count;
            }
            currentAttack->power = levels;
            break;
        case 14:
            for (i = 0; i < PARTY; i++) {
                if (battleScriptVars.battleActors[i].statuses & DEAD) {
                    battleScriptVars.battleActors[i].statuses &= ~DEAD;
                    battleScriptVars.battleActors[i].hp = battleScriptVars.battleActors[i].maxHp;
                }
            }
            break;
        case 15:
            RollSlotsLimit();
            break;
        case 16:
            switch (moment) {
            case WHEN_SET:
                members = 0;
                for (i = 0; i < PARTY; i++) {
                    if (battleScriptVars.battleActors[i].kind != -1) {
                        members++;
                    }
                }
                if (members < 2) {
                    currentAttack->failText = 80;
                }
                break;
            case ROUND_END:
                MergePartyStats();
                break;
            }
            break;
        case 17:
            if (currentAttack->target < PARTY) {
                bit17 = 1 << currentAttack->target;
                QueueBattleEvent(TO_RULES, currentAttack->target, 19, bit17);
            }
            currentAttack->targetReaction = GetTargetHurtAnimation();
            break;
        case 18:
            bit18 = 1 << currentAttack->target;
            if (currentAttack->target < PARTY) {
                QueueBattleEvent(TO_RULES, currentAttack->target, 19, bit18);
            }
            battleWork.removedActors |= bit18;
            currentAttack->targetReaction = GetTargetHurtAnimation();
            break;
        case 19:
            currentAttack->targetMask = 0;
            currentAttack->runsLeft = 0;
            character = battleSetup.shownActors[unit].character;
            learned = battleWork.partyActors[unit].character->limitsLearned;
            first = GetCharacterLimitAttack(character, 0);
            for (i = 0; i < 7; i++) {
                stops = battleSetup.tifaReelResults[i];
                attack = LIMIT_MISS;
                for (j = 0; j < 12; j++) {
                    if (learned & 1 << j) {
                        attack = GetCharacterLimitAttack(character, j);
                        learned &= ~(1 << j);
                        break;
                    }
                }
                if (stops && attack - first < 7) {
                    attack -= first;
                    attack += 98;
                    if (stops > 1) {
                        attack |= 0x80;
                    }
                    AddFollowingAttack(attack);
                    currentAttack->runsLeft++;
                }
            }
            currentAttack->actionFlags |= 0x10000;
            break;
        case 20:
            for (i = 0; i < PARTY; i++) {
                if (unit != i) {
                    battleWork.partyActors[i].limitGauge = 255;
                }
            }
            break;
        case 21:
            ChangeStatBonus(currentAttack->target, currentAttack->specialParameter - 100, 15);
            break;
        case 22:
            ChangeStatBonus(unit, currentAttack->specialParameter - 100, 16);
            break;
        case 23:
            ChangeStatBonus(unit, currentAttack->specialParameter - 100, 1);
            break;
        case 24:
            switch (moment) {
            case WHEN_HIT:
                if (currentAttack->target >= FIRST_ENEMY) {
                    battleWork.unreactingActors |= 1 << currentAttack->target;
                }
                break;
            case ROUND_END:
                currentAttack->runsLeft++;
                currentAttack->actionNameId = currentAttack->specialParameter;
                currentAttack->runTargets = currentAttack->targetMask;
                AddFollowingAttack(currentAttack->actionNameId);
                currentAttack->actionFlags |= 0x81000;
                break;
            }
            break;
        case 25:
            if (IsFrontOrBackAttack() && currentAttack->target < PARTY) {
                currentAttack->targetReaction = battleScriptVars.battleActors[currentAttack->target].flags & 0x40 ? 50 : 49;
                battleScriptVars.battleActors[currentAttack->target].flags ^= 0x40;
            }
            break;
        case 26:
            chosen = currentAttack->targetMask;
            side = chosen & PARTY_BITS ? PARTY_BITS : ENEMY_BITS;
            left = battleSetup.targetableActors & ~battleSetup.deadActors;
            left &= side;
            left &= ~chosen;
            currentAttack->runTargets = left;
            currentAttack->runsLeft++;
            currentAttack->actionNameId = currentAttack->specialParameter;
            AddFollowingAttack(currentAttack->actionNameId);
            currentAttack->actionFlags |= 0x281000;
            break;
        case 27:
            if (currentAttack->target >= FIRST_ENEMY) {
                bit27 = 1 << currentAttack->target;
                battleWork.removedActors |= bit27;
            }
            break;
        case 28:
            ChangeStatBonus(currentAttack->target, currentAttack->specialParameter - 100, 12);
            break;
        case 29:
            switch (moment) {
            case WHEN_SET:
                currentAttack->actionFlags |= 0x1000000;
                break;
            case WHEN_HIT:
                currentAttack->targetReaction = 51;
                break;
            }
            break;
        case 30:
            currentAttack->power = currentAttack->basePower * 3 * battleWork.actorTimers[unit].shownHp / battleScriptVars.battleActors[unit].maxHp + 1;
            break;
        case 31:
            currentAttack->power = currentAttack->basePower * 3 * battleWork.actorTimers[unit].shownMp / battleScriptVars.battleActors[unit].maxMp + 1;
            break;
        case 32:
            ScaleDamageByWeaponAp();
            break;
        case 33:
            currentAttack->power = member->character->kills / 128 * currentAttack->basePower / 16 + 10;
            break;
        case 34:
            currentAttack->power = (member->shownLimitGauge * (member->limitLevel + 1) >> 4) * currentAttack->basePower / 16 + 1;
            break;
        case 35:
            switch (moment) {
            case AFTER_TEST:
                if (currentAttack->elementResult & 0x80) {
                    currentAttack->resultFlags |= MISSED;
                }
                break;
            case WHEN_HIT:
                if (currentAttack->target >= FIRST_ENEMY) {
                    bit35 = 1 << currentAttack->target;
                    battleWork.unreactingActors |= bit35;
                    battleWork.actorTimers[currentAttack->target].flags |= 1;
                    battleScriptVars.battleActors[currentAttack->target].gil = 0;
                }
                break;
            }
            break;
        }
    }
    return 0;
}

/*
 * @routine battle 800A9C24 RollSlotsLimit
 * WHAT IT DOES: Finds the attack the three slot reels stand for.
 * HOW: Rows 1 to 6 of the table give attacks 105 to 110, and reels that fit no row give 111. Row 0 throws a
 *      toy: four random numbers and the level decide which of sixteen. The attack is loaded, but the animation
 *      stays.
 * Entry: nothing. Exit: nothing; the attack is in the work record and costs no MP.
 */
void RollSlotsLimit(void)
{
    s32 toy;
    s32 i;
    s32 script;

    for (i = 0; i < 7; i++) {
        if (battleSetup.slotResults[0] == slotReelRows[i][0] && battleSetup.slotResults[1] == slotReelRows[i][1] && battleSetup.slotResults[2] == slotReelRows[i][2]) {
            break;
        }
    }
    if (i) {
        currentAttack->attackId = i + FIRST_SLOT_ATTACK;
    } else {
        toy = 4;
        for (i = 0; i < 4; i++) {
            toy += BattleRandomBelow(10);
            NextRandomStream();
        }
        toy += currentAttack->attackerLevel / 21;
        toy /= 2;
        toy -= 4;
        if (toy < 0) {
            toy = 0;
        }
        if (toy > MOST_TOY) {
            toy = MOST_TOY;
        }
        currentAttack->attackId = toy + FIRST_TOY;
        currentAttack->effectKind = 3;
    }
    currentAttack->targetFlags = 255;
    currentAttack->actionNameId = currentAttack->attackId;
    script = currentAttack->attackerScript;
    LoadAttackData();
    currentAttack->attackerScript = script;
    currentAttack->mpCost = 0;
}

/*
 * @routine battle 800A9DA0 MergePartyStats
 * WHAT IT DOES: Joins the party into one giant with the values of all.
 * HOW: Adds up eight values, HP and MP of the members. The eight are averaged, changed by a percentage from a
 *      table and cut off at 255; HP and MP are cut off at the attacker's own limits. The others are taken out.
 * Entry: nothing. Exit: nothing; the attacker's record is changed.
 */
void MergePartyStats(void)
{
    s32 unit;
    s32 members;
    s32 hp;
    s32 mp;
    s32 mpLimit;
    s32 i;
    s32 sums[8];
    s32 maxHp;
    s32 maxMp;
    s32 hpLimit;

    members = 0;
    unit = currentAttack->attacker;
    hp = 0;
    mp = 0;
    maxHp = 0;
    maxMp = 0;
    hpLimit = battleWork.partyActors[unit].hpLimit;
    mpLimit = battleWork.partyActors[unit].mpLimit;
    for (i = 0; i < 8; i++) {
        sums[i] = 0;
    }
    for (i = 0; i < PARTY; i++) {
        if (battleScriptVars.battleActors[i].kind != -1) {
            sums[0] += battleScriptVars.battleActors[i].attack;
            sums[1] += battleScriptVars.battleActors[i].magicAttack;
            sums[2] += battleScriptVars.battleActors[i].defense;
            sums[3] += battleScriptVars.battleActors[i].magicDefense;
            sums[4] += battleScriptVars.battleActors[i].evade;
            sums[5] += battleScriptVars.battleActors[i].magicEvade;
            sums[6] += battleScriptVars.battleActors[i].speed;
            sums[7] += battleScriptVars.battleActors[i].luck;
            hp += battleScriptVars.battleActors[i].hp;
            mp += battleScriptVars.battleActors[i].mp;
            maxHp += battleScriptVars.battleActors[i].maxHp;
            maxMp += battleScriptVars.battleActors[i].maxMp;
            if (unit != i) {
                QueueBattleEvent(TO_RULES, i, 19, 1 << i);
            }
            battleWork.mergedActors |= 1 << i;
            members++;
        }
    }
    for (i = 0; i < 8; i++) {
        sums[i] /= members;
        sums[i] += sums[i] * mergeStatPercents[i] / 100;
        if (sums[i] > 255) {
            sums[i] = 255;
        }
    }
    if (hp > hpLimit) {
        hp = hpLimit;
    }
    if (maxHp > hpLimit) {
        maxHp = hpLimit;
    }
    if (mp > mpLimit) {
        mp = mpLimit;
    }
    if (maxMp > mpLimit) {
        maxMp = mpLimit;
    }
    battleScriptVars.battleActors[unit].attack = sums[0];
    battleScriptVars.battleActors[unit].magicAttack = sums[1];
    battleScriptVars.battleActors[unit].defense = sums[2];
    battleScriptVars.battleActors[unit].magicDefense = sums[3];
    battleScriptVars.battleActors[unit].evade = sums[4];
    battleScriptVars.battleActors[unit].magicEvade = sums[5];
    battleScriptVars.battleActors[unit].speed = sums[6];
    battleScriptVars.battleActors[unit].luck = sums[7];
    battleScriptVars.battleActors[unit].hp = hp;
    battleScriptVars.battleActors[unit].mp = mp;
    battleScriptVars.battleActors[unit].maxHp = maxHp;
    battleScriptVars.battleActors[unit].maxMp = maxMp;
    QueueBattleEvent(TO_RULES, unit, 24, 1);
    battleWork.partyActors[unit].limitLevel = 255;
}

/*
 * @routine battle 800AA1C8 StartVincentTransform
 * WHAT IT DOES: Turns Vincent into the monster of his limit break.
 * HOW: Berserk, confusion and frog end, an action without a command is queued for him at once, and each of the
 *      four forms has its own changes of his values. He gets all his HP back.
 * Entry: the form in the rule's parameter. Exit: nothing.
 */
void StartVincentTransform(void)
{
    s32 unit;

    unit = currentAttack->attacker;
    battleScriptVars.battleActors[unit].flags |= 0x10;
    battleScriptVars.battleActors[unit].statuses &= ~(BERSERK | FROG | CONFUSED);
    battleWork.actorTimers[unit].flags |= 8;
    QueueBattleCommand(unit, 0, -1, 0, 0);
    battleScriptVars.transformKind = currentAttack->specialParameter;
    switch (currentAttack->specialParameter) {
    case 0:
        ChangeStatBonus(unit, 20, 0x10);
        ChangeStatBonus(unit, 50, 0x20);
        battleScriptVars.battleActors[unit].maxHp = battleScriptVars.battleActors[unit].maxHp * 13 / 10;
        break;
    case 1:
        ChangeStatBonus(unit, 50, 4);
        ChangeStatBonus(unit, -70, 8);
        ChangeStatBonus(unit, -20, 0x20);
        battleScriptVars.battleActors[unit].maxHp *= 2;
        break;
    case 2:
        ChangeStatBonus(unit, 50, 4);
        ChangeStatBonus(unit, 50, 0x10);
        break;
    case 3:
        ChangeStatBonus(unit, 100, 4);
        ChangeStatBonus(unit, 100, 8);
        break;
    }
    if (battleScriptVars.battleActors[unit].maxHp > battleWork.partyActors[unit].hpLimit) {
        battleScriptVars.battleActors[unit].maxHp = battleWork.partyActors[unit].hpLimit;
    }
    battleScriptVars.battleActors[unit].hp = battleScriptVars.battleActors[unit].maxHp;
    UpdateActorTimeSteps(unit);
    QueueBattleEvent(TO_RULES, unit, 24, 1);
}

/*
 * @routine battle 800AA468 ScaleDamageByOwnStatuses
 * WHAT IT DOES: Rule: the damage grows with the statuses the attacker suffers from.
 * HOW: Near death, poison, sadness, silence, slowness and darkness count once each; turning to stone and a
 *      death sentence count twice. The damage is multiplied by the sum and one more.
 * Entry: nothing. Exit: nothing.
 */
void ScaleDamageByOwnStatuses(void)
{
    s32 statuses;
    s32 times;

    statuses = currentAttack->attackerStatus;
    if (IsActorNearDeath(currentAttack->attacker)) {
        statuses |= NEAR_DEATH;
    }
    times = CountBits(statuses & (BLINDED | SLOWED | SILENCED | SAD | POISONED | NEAR_DEATH));
    times += CountBits(statuses & (DEATH_SENTENCE | TURNING_TO_STONE)) * 2;
    currentAttack->damage *= times + 1;
}

/*
 * @routine battle 800AA4FC ScaleDamageByDanger
 * WHAT IT DOES: Rule: the damage grows when the attacker is in danger.
 * HOW: Twice as much near death, four times under a death sentence, eight times with both.
 * Entry: nothing. Exit: nothing.
 */
void ScaleDamageByDanger(void)
{
    s32 times;

    times = 1;
    if (IsActorNearDeath(currentAttack->attacker)) {
        times *= 2;
    }
    if (currentAttack->attackerStatus & DEATH_SENTENCE) {
        times *= 4;
    }
    currentAttack->damage *= times;
}

/*
 * @routine battle 800AA574 ScaleDamageByWeaponAp
 * WHAT IT DOES: Rule: the power follows the AP of the materia in the attacker's weapon.
 * HOW: Adds the AP of the eight places; one materia counts at most what its last level needs. Each 10000 AP
 *      give a sixteenth of the base power.
 * Entry: nothing. Exit: nothing.
 */
void ScaleDamageByWeaponAp(void)
{
    s32 kind;
    s32 ap;
    s32 most;
    SavedCharacter *character;
    s32 level;
    u32 materia;
    s32 i;
    s32 total;

    total = 0;
    character = battleWork.partyActors[currentAttack->attacker].character;
    for (i = 0; i < 8; i++) {
        materia = character->weaponMateria[i];
        if (materia != -1) {
            kind = materia & 0xFF;
            ap = materia >> 8;
            most = 0;
            for (level = 0; level < 4; level++) {
                if (materia_records[kind].apNeeded[level] != NOTHING) {
                    most = materia_records[kind].apNeeded[level] * 100;
                }
            }
            if (ap > most) {
                ap = most;
            }
            total += ap;
        }
    }
    currentAttack->power = total / 10000 * currentAttack->basePower / 16 + 1;
}

/*
 * @routine battle 800AA688 ScaleDamageByDeadAllies
 * WHAT IT DOES: Rule: the damage grows with the number of dead party members.
 * HOW: Multiplies it by that number and one more.
 * Entry: nothing. Exit: nothing.
 */
void ScaleDamageByDeadAllies(void)
{
    s32 times;
    s32 i;

    times = 1;
    for (i = 0; i < PARTY; i++) {
        if (battleScriptVars.battleActors[i].statuses & DEAD) {
            times++;
        }
    }
    currentAttack->damage *= times;
}
