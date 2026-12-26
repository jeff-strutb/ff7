/* How a unit takes the elements and statuses of an attack. */
#include "ff7.h"
#include "attack.h"

#define NOTHING_SPECIAL 3

void CollectActorReactions(s32 elements, s32 statuses, s32 unit, s32 *found, s32 withShields, s32 reviving);
s32 GetElementReaction(s32 unit, s32 elements, s32 statuses);

/*
 * @routine battle 800AE42C CollectActorReactions
 * WHAT IT DOES: Sorts an attack's elements and statuses by the way a unit takes them.
 * HOW: The first eight words are elements, the other eight statuses, one for each way. A party member has three
 *      masks from its equipment; an enemy has eight entries in its record. Statuses the unit is immune to count
 *      as the fifth way, but only when that is all of them. A shield absorbs elements 0 to 8 and stops 9 to 14.
 *      Poison as element and as status go together.
 * Entry: the elements, the statuses, the unit, the sixteen words, whether shields count, whether the attack
 *      revives. Exit: nothing; fills the words.
 */
void CollectActorReactions(s32 elements, s32 statuses, s32 unit, s32 *found, s32 withShields, s32 reviving)
{
    s32 group;
    s32 type;
    s32 way;
    SceneEnemy *enemy;
    Member *member;
    s32 i;

    for (i = 0; i < 8; i++) {
        found[i] = 0;
        found[i + 8] = 0;
    }
    if (unit < PARTY) {
        member = &memberBattleRecords[unit];
        found[4] = member->halvedElements;
        found[5] = member->nullifiedElements;
        found[6] = member->absorbedElements;
    } else if (unit >= FIRST_ENEMY) {
        enemy = &battleWork.sceneEnemies[battleSetup.formationEnemies[unit - FIRST_ENEMY].enemy];
        for (i = 0; (u32)i < 8; i++) {
            type = enemy->elementTypes[i];
            way = enemy->elementRates[i];
            if (type != 255) {
                group = type / 32;
                found[way + group * 8] |= 1 << type % 32;
            }
        }
    }
    found[13] |= GetStatusImmunity(unit, withShields, reviving);
    if (withShields && battleScriptVars.battleActors[unit].statuses & SHIELDED) {
        found[6] |= 0x1FF;
        found[5] |= 0x7E00;
    }
    found[6] |= battleScriptVars.battleActors[unit].absorbedElements;
    found[5] |= battleScriptVars.battleActors[unit].nullifiedElements;
    if (found[5] & 0x10 || found[13] & POISONED) {
        found[5] |= 0x10;
        found[13] |= POISONED;
    }
    for (i = 0; i < 8; i++) {
        found[i] &= elements;
        found[i + 8] &= statuses;
        if (i == 5 && found[i + 8] != statuses) {
            found[i + 8] = 0;
        }
    }
}

/*
 * @routine battle 800AE6C0 GetElementReaction
 * WHAT IT DOES: Says how a unit takes an element or a status.
 * HOW: Sorts them and gives the first way that has one.
 * Entry: the unit, the elements, the statuses. Exit: the way, 0 to 7; 3 is nothing special.
 */
s32 GetElementReaction(s32 unit, s32 elements, s32 statuses)
{
    s32 way;
    s32 found[16];

    CollectActorReactions(elements, statuses, unit, found, 0, 0);
    for (way = 0; way < 8; way++) {
        if (found[way] & elements) {
            break;
        }
        if (found[way + 8] & statuses) {
            break;
        }
    }
    if (way == 8) {
        way = NOTHING_SPECIAL;
    }
    return way;
}

/*
 * @routine battle 800AE764 MarkElementReactions
 * WHAT IT DOES: Marks the units that take an element or a status in a special way.
 * HOW: Writes the way into each unit's record, 3 for those not asked about.
 * Entry: the units, the elements, the statuses. Exit: nothing; the marked units are the scripts' targets.
 */
void MarkElementReactions(s32 units, s32 elements, s32 statuses)
{
    s32 way;
    s32 i;
    s32 marked;
    s32 unused[16];

    marked = 0;
    for (i = 0; i < UNITS; i++) {
        battleScriptVars.battleActors[i].elementReaction = NOTHING_SPECIAL;
        if (units & 1 << i) {
            way = GetElementReaction(i, elements, statuses);
            if (way != NOTHING_SPECIAL) {
                battleScriptVars.battleActors[i].elementReaction = way;
                marked |= 1 << i;
            }
        }
    }
    battleScriptVars.aiTargetMask = marked;
}

/*
 * @routine battle 800AE82C SetAttackReactions
 * WHAT IT DOES: Works out how the target takes the attack.
 * HOW: Shields do not count for command 4. An attack with power is not stopped by an immunity to its statuses.
 * Entry: nothing. Exit: nothing; a bit for each way is in the work record, none for an attack without
 *      HAS_ELEMENTS.
 */
void SetAttackReactions(void)
{
    s32 withShields;
    s32 statuses;
    s32 reviving;
    s32 i;
    u16 ways;
    s32 elements;
    s32 found[16];

    ways = 0;
    statuses = 0;
    elements = currentAttack->elements;
    for (i = 0; i < 3; i++) {
        statuses |= currentAttack->statusChange[i];
    }
    withShields = currentAttack->command != 4;
    reviving = currentAttack->statusChange[1] & DEAD ? 1 : 0;
    CollectActorReactions(elements, statuses, currentAttack->target, found, withShields, reviving);
    if (currentAttack->power && found[13]) {
        found[13] = 0;
    }
    for (i = 0; i < 16; i++) {
        if (found[i]) {
            ways |= 1 << i % 8;
        }
    }
    currentAttack->elementResult = ways;
    if (!(currentAttack->attackFlags & HAS_ELEMENTS)) {
        currentAttack->elementResult = 0;
    }
}
