/* Work the steps of several commands share: stealing, flags from a materia, the menu line, morphing. */
#include "ff7.h"
#include "battle_rules.h"

#define UNSTEALABLE 1

extern const u8 memberHurtAnimations[];
extern u16 RollEnemyItem(SceneEnemy *enemy, s32 way, s32 always, s32 chance);

/*
 * @routine battle 800A2974 TryStealItem
 * WHAT IT DOES: Steals from the target.
 * HOW: The first try only asks whether the enemy has anything. The chance is 40 more than the difference of
 *      the levels; character 4 never has less than 100. It is scaled to 512. The same enemy gives once.
 * Entry: the target in the work record. Exit: nothing; the bag and a message are queued.
 */
void TryStealItem(void)
{
    s32 chance;
    SceneEnemy *enemy;
    s32 target;
    u16 item;
    s32 text;

    target = currentAttack->target;
    text = 49;
    item = 0;
    if (currentAttack->targetEnemyIndex != -1) {
        enemy = &battleWork.sceneEnemies[currentAttack->targetEnemyIndex];
        if (RollEnemyItem(enemy, 0x80, 1, 0) != NOTHING && !(battleWork.actorTimers[target].flags & UNSTEALABLE)) {
            chance = currentAttack->attackerLevel + 40 - currentAttack->targetLevel;
            if (battleWork.actorTimers[currentAttack->attacker].accessoryEffect == 4 && chance < 100) {
                chance = 100;
            }
            chance = chance * 512 / 100;
            item = RollEnemyItem(enemy, 0x80, 0, chance);
            if (item == NOTHING) {
                text = 48;
            } else {
                QueueBattleEvent(TO_MENU, currentAttack->attacker, 3, item);
                battleWork.actorTimers[target].flags |= UNSTEALABLE;
                text = 47;
            }
        }
    }
    ShowBattleTextWithValues(currentAttack->attacker, text, 1, &item);
}

/*
 * @routine battle 800A2B28 ApplyPairedMateria
 * WHAT IT DOES: Sets the work record's flags from an attack's extra byte.
 * HOW: Four bits have a flag each; the upper three are what is added to the power, in tens of percent.
 * Entry: the byte. Exit: nothing.
 */
void ApplyPairedMateria(s32 bits)
{
    if (bits & 1) {
        currentAttack->actionFlags |= 0x80;
    }
    if (bits & 2) {
        currentAttack->actionFlags |= 0x40;
    }
    if (bits & 8) {
        currentAttack->actionFlags |= 4;
    }
    if (bits & 0x10) {
        currentAttack->actionFlags |= 0x800;
    }
    if (bits & 0xE0) {
        currentAttack->powerBonusPercent = (bits >> 5) * 10;
    }
}

/*
 * @routine battle 800A2BF4 FindAttackMagicSlot
 * WHAT IT DOES: Finds the line of the actor's spell lists that the action uses.
 * HOW: Magic, summons and enemy skills are three parts of one list of 96; the command says which part.
 * Entry: the party member. Exit: nothing; the line's number goes to the work record.
 */
void FindAttackMagicSlot(s32 unit)
{
    s32 i;
    s32 first;
    SpellLine *lines;
    s32 count;

    first = 0;
    count = 0;
    lines = memberBattleRecords[unit].spells;
    switch (currentAttack->command) {
    case 2:
    case 21:
        count = 56;
        break;
    case 3:
    case 22:
        first = 56;
        count = 16;
        break;
    case 13:
        first = 72;
        count = 24;
        break;
    }
    if (count) {
        for (i = 0; i < count; i++) {
            if (lines[i + first].id == currentAttack->requestedAction) {
                currentAttack->magicMenuSlot = i + first;
                break;
            }
        }
    }
}

/*
 * @routine battle 800A2CC4 QueueAttackerScript
 * WHAT IT DOES: Adds a step to the show of the action at work.
 * HOW: Takes the actor, the kind, the effect and the value from the work record.
 * Entry: what the step shows. Exit: nothing.
 */
void QueueAttackerScript(s32 what)
{
    QueueSingleAnimation(currentAttack->attacker, what, currentAttack->effectKind, currentAttack->effect, currentAttack->actionNameId, 0, 0);
}

/*
 * @routine battle 800A2D0C GetTargetHurtAnimation
 * WHAT IT DOES: Gives the animation the target plays when it is hit.
 * HOW: A party member's comes from a table by the attack; an enemy has one of its own.
 * Entry: nothing. Exit: the animation.
 */
s32 GetTargetHurtAnimation(void)
{
    return currentAttack->target < PARTY ? memberHurtAnimations[currentAttack->hurtAnimation] : battleScriptVars.battleActors[currentAttack->target].hurtAnimation;
}

/*
 * @routine battle 800A2D68 AddFollowingAttack
 * WHAT IT DOES: Notes something in the first free place of the work record's list of eight.
 * HOW: 255 marks a free place. When all are taken it is lost.
 * Entry: the byte to note. Exit: nothing.
 */
void AddFollowingAttack(s32 what)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (currentAttack->reactions[i] == NOBODY) {
            currentAttack->reactions[i] = what;
            break;
        }
    }
}

/*
 * @routine battle 800A2DB0 MorphTargetIntoItem
 * WHAT IT DOES: Gives the item an enemy turns into when it is morphed.
 * HOW: Only an enemy that has such an item and has not given it yet.
 * Entry: the target in the work record. Exit: nothing; the bag and a message are queued.
 */
void MorphTargetIntoItem(void)
{
    u16 item;

    if (currentAttack->target >= FIRST_ENEMY && !(battleWork.actorTimers[currentAttack->target].flags & 0x10)) {
        item = battleWork.sceneEnemies[battleSetup.formationEnemies[currentAttack->target - FIRST_ENEMY].enemy].morphItem;
        if (item != NOTHING) {
            if (shown_actors[currentAttack->target].deathEffect < 17) {
                shown_actors[currentAttack->target].deathEffect = 7;
            }
            QueueBattleEvent(TO_MENU, currentAttack->attacker, 3, item);
            ShowBattleTextWithValues(currentAttack->attacker, 86, 1, &item);
            battleWork.actorTimers[currentAttack->target].flags |= 0x10;
        }
    }
}
