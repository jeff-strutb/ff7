#include "game.h"

/* WHAT IT DOES: Tries to steal an item from the target and shows what came of it.
 * HOW: Text 49 says there is nothing to steal, which is also so when something was stolen
 *      before; 48 says the try failed and 47 names the item. The chance grows with the
 *      difference of the levels. The accessory with effect 4 makes it at least 100.
 * Entry: none; reads the current attack.
 * Exit: nothing; the item is given by an event and the target is marked as robbed. */
/* @implements 0x005CA7D0 ff7 TryStealItem */
void TryStealItem(void)
{
    int ownChance;
    EnemyItemTable *enemyItems;
    int robbed;
    u16 item;
    int theText;

    robbed = currentAttack->target;
    theText = 49;
    item = 0;
    if (currentAttack->targetEnemyIndex != -1) {
        enemyItems = (EnemyItemTable *)(currentAttack->targetEnemyIndex * 184 + (int)sceneEnemies);
        if (RollEnemyItem(enemyItems, 128, 1, 0) != 0xffff && !(actorTimers[robbed].flags & 1)) {
            ownChance = currentAttack->attackerLevel + 40 - currentAttack->targetLevel;
            if (actorTimers[currentAttack->attacker].accessoryEffect == 4 && ownChance < 100) {
                ownChance = 100;
            }
            ownChance = ownChance * 512 / 100;
            item = RollEnemyItem(enemyItems, 128, 0, ownChance);
            if (item == 0xffff) {
                theText = 48;
            } else {
                QueueBattleEvent(0, currentAttack->attacker, 3, item);
                actorTimers[robbed].flags |= 1;
                theText = 47;
            }
        }
    }
    ShowBattleTextWithValues(currentAttack->attacker, theText, 1, &item);
}

/* WHAT IT DOES: Turns the bonuses of the linked materia into flags of the action.
 * HOW: Bit 1 takes MP, bit 2 takes HP, bit 8 steals as well, bit 16 adds a physical attack
 *      after the action. The three high bits give ten percent more power for each step.
 * Entry: the bonuses.
 * Exit: nothing; the action flags and the power bonus are set. */
/* @implements 0x005CA940 ff7 ApplyPairedMateria */
void ApplyPairedMateria(int bonuses)
{
    if (bonuses & 1) {
        currentAttack->actionFlags |= 0x80;
    }
    if (bonuses & 2) {
        currentAttack->actionFlags |= 0x40;
    }
    if (bonuses & 8) {
        currentAttack->actionFlags |= 4;
    }
    if (bonuses & 0x10) {
        currentAttack->actionFlags |= 0x800;
    }
    if (bonuses & 0xe0) {
        currentAttack->powerBonusPercent = (bonuses >> 5) * 10;
    }
}

/* WHAT IT DOES: Finds the place of the current attack in the actor's magic, summon or enemy
 *      skill list.
 * HOW: The three lists stand behind each other: 56 spells, 16 summons and 24 enemy skills.
 *      Other commands have no list.
 * Entry: the party member.
 * Exit: nothing; the menu place of the current attack is set when it is found. */
/* @implements 0x005CA9F6 ff7 FindAttackMagicSlot */
void FindAttackMagicSlot(int member)
{
    int entry;
    int listStart;
    u8 *theMagicList;
    int listLength;

    listStart = 0;
    listLength = 0;
    theMagicList = (u8 *)(member * 0x440 + (int)memberMagicLists);
    switch (currentAttack->command) {
    case 2:
    case 21:
        listLength = 56;
        break;
    case 3:
    case 22:
        listStart = 56;
        listLength = 16;
        break;
    case 13:
        listStart = 72;
        listLength = 24;
    }
    if (listLength) {
        for (entry = 0; entry < listLength; entry++) {
            if (*(u8 *)((char *)theMagicList + (entry + listStart) * 8) == currentAttack->requestedAction) {
                currentAttack->magicMenuSlot = entry + listStart;
                break;
            }
        }
    }
}

/* WHAT IT DOES: Queues one more animation of the attacker.
 * HOW: The effect and the name shown are those of the current attack.
 * Entry: the number of the animation.
 * Exit: nothing; the animation is queued. */
/* @implements 0x005CAAEC ff7 QueueAttackerScript */
void QueueAttackerScript(int animation)
{
    QueueSingleAnimation(currentAttack->attacker, animation, currentAttack->effectKind, currentAttack->effectNumber, currentAttack->actionNameId, 0, 0);
}

/* WHAT IT DOES: Gives the animation the target plays when it is hurt.
 * HOW: For the party the attack chooses one of five; any other actor has its own.
 * Entry: none; reads the current attack.
 * Exit: the number of the animation. */
/* @implements 0x005CAB2A ff7 GetTargetHurtAnimation */
int GetTargetHurtAnimation(void)
{
    return (u8)(currentAttack->target < 3 ? partyHurtAnimations[currentAttack->hurtAnimationIndex] : battleActors[currentAttack->target].hurtAnimation);
}

/* WHAT IT DOES: Notes an attack that is to follow within the same action.
 * HOW: Puts the number in the first free one of the eight places of the current attack; 255
 *      marks a free place. When all are taken it is lost.
 * Entry: the number of the attack; the highest bit makes it critical.
 * Exit: nothing; the list may be changed. */
/* @implements 0x005CAB77 ff7 AddFollowingAttack */
void AddFollowingAttack(int attackNumber)
{
    int place;

    for (place = 0; place < 8; place++) {
        if (*(u8 *)((char *)currentAttack + place + 208) == 255) {
            *(u8 *)((char *)currentAttack + place + 208) = attackNumber;
            break;
        }
    }
}

/* WHAT IT DOES: Turns a target killed by Morph into an item.
 * HOW: Works once for an enemy whose record names an item. The enemy vanishes in way 7 unless
 *      it has a way of its own from 17 on, the item is given by an event and a text names it.
 * Entry: none; reads the current attack.
 * Exit: nothing; the enemy is marked as turned into an item. */
/* @implements 0x005CABC5 ff7 MorphTargetIntoItem */
void MorphTargetIntoItem(void)
{
    EnemyMorphRecord *enemyRecord;
    u16 item;

    if (currentAttack->target >= 4 && !(actorTimers[currentAttack->target].flags & 0x10)) {
        enemyRecord = (EnemyMorphRecord *)(formationEnemies[currentAttack->target - 4].enemy * 184 + (int)sceneEnemies);
        item = enemyRecord->morphItem;
        if (item != 0xffff) {
            if (shownActors[currentAttack->target].deathEffect < 17) {
                shownActors[currentAttack->target].deathEffect = 7;
            }
            QueueBattleEvent(0, currentAttack->attacker, 3, item);
            ShowBattleTextWithValues(currentAttack->attacker, 86, 1, &item);
            actorTimers[currentAttack->target].flags |= 0x10;
        }
    }
}
