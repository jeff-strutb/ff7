#include "game.h"

/* WHAT IT DOES: Tells on which side an actor fights at the moment.
 * HOW: Counts what puts it on the side of the party: being a member, being confused, being
 *      manipulated. An odd number means the party's side, so a confused member fights for the
 *      enemies.
 * Entry: the actor.
 * Exit: 1 for the party's side, 0 for the enemies'. */
/* @implements 0x005C7BC0 ff7 IsActorOnPartySide */
int IsActorOnPartySide(int actor)
{
    int theStatuses;
    int sideChanges;

    sideChanges = 0;
    theStatuses = battleActors[actor].statuses;
    if (actor < 4) {
        sideChanges++;
    }
    if (theStatuses & 0x40) {
        sideChanges++;
    }
    if (theStatuses & 0x400000) {
        sideChanges++;
    }
    return sideChanges & 1;
}

/* WHAT IT DOES: Finds out whether an enemy gives one of its items, by drop or by stealing.
 * HOW: Each of the four items has a chance from 0 to 63, and two bits for the way it is won.
 *      The first one whose roll of 0 to 63 is not above the chance is taken.
 * Entry: the items of the enemy, the way (0 for a drop), 1 when it always works, a factor for
 *        the chance in 256ths.
 * Exit: the item, or 0xFFFF. */
/* @implements 0x005C7C1E ff7 RollEnemyItem */
u16 RollEnemyItem(EnemyItemTable *enemyItems, int way, int isCertain, int rate)
{
    int ownChance;
    int place;
    s16 item;
    EnemyItemTable *items;

    item = 0xffff;
    items = enemyItems;
    for (place = 0; place < 4; place++) {
        if ((*(u8 *)((char *)items + place + 136) & ~0x3f) == way) {
            ownChance = *(u8 *)((char *)items + place + 136) & 0x3f;
            if (isCertain) {
                ownChance = 256;
            } else {
                ownChance = ownChance * rate / 256;
            }
            if ((BattleRandomByte() & 0x3f) <= ownChance) {
                item = *(s16 *)((char *)items + place * 2 + 140);
                break;
            }
        }
    }
    return item;
}

/* WHAT IT DOES: Shows a battle text with values in it when the animations reach this point.
 * HOW: Puts the message together now and queues a record of kind 2. Such messages have numbers
 *      from 256 on.
 * Entry: the actor, the text, a value handed on as the animation, the values.
 * Exit: nothing. */
/* @implements 0x005C7CC9 ff7 ShowBattleTextWithValues */
void ShowBattleTextWithValues(int actor, int textNumber, int showMode, u16 *values)
{
    int message;

    message = MakeBattleMessage(GetUnpackedBattleText(textNumber), values);
    QueueAnimNote(actor, 2, showMode, message + 256);
}

/* WHAT IT DOES: Shows a battle text when the animations reach this point.
 * HOW: Queues a record of kind 2 for actor 10, who is nobody.
 * Entry: the text.
 * Exit: nothing. */
/* @implements 0x005C7D09 ff7 ShowBattleText */
void ShowBattleText(int textNumber)
{
    QueueAnimNote(10, 2, 1, textNumber);
}

/* WHAT IT DOES: Asks for the picture of an actor to be brought in line with its statuses when
 *      the animations reach this point.
 * HOW: Queues a record of kind 5.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x005C7D20 ff7 QueueStatusRefresh */
void QueueStatusRefresh(int actor)
{
    QueueAnimNote(actor, 5, 0, 0);
}

/* WHAT IT DOES: Says whether a battle unit is down to a quarter of its maximum HP.
 * HOW: Compares the current value with the maximum shifted right by two.
 * Entry: index of the unit.
 * Exit: 1 or 0. */
/* @implements 0x005C7D37 ff7 IsActorNearDeath */
int IsActorNearDeath(int actor)
{
    return (u32)battleActors[actor].hp <= (u32)battleActors[actor].maxHp >> 2;
}

/* WHAT IT DOES: Queues an animation that an actor plays on itself.
 * HOW: Makes one animation record and one target result with the actor as its own target and
 *      reaction 51.
 * Entry: the actor, the animation, the command and attack whose effect goes with it, an
 *        argument, the flags of the result, the statuses shown after it.
 * Exit: nothing. */
/* @implements 0x005C7D5A ff7 QueueSingleAnimation */
void QueueSingleAnimation(int actorArg, int animationArg, int commandArg, int actionArg, int argumentArg, s16 resultFlags, int statusesArg)
{
    TargetResult *curResult;
    AnimRecord *record;

    record = NewAnimRecord();
    curResult = NewTargetResult();
    record->actor = actorArg;
    record->kind = 1;
    record->animation = animationArg;
    record->command = commandArg;
    record->action = actionArg;
    record->argument = argumentArg;
    record->clearedPart = 0;
    record->camera = 0xffff;
    curResult->target = actorArg;
    curResult->attacker = actorArg;
    curResult->reaction = 51;
    curResult->flags = resultFlags;
    curResult->statuses = statusesArg;
    EndTargetResults();
}

/* WHAT IT DOES: Finds an attack among those of the loaded battle scene.
 * HOW: Compares its number with the 32 numbers of the scene.
 * Entry: the number of the attack.
 * Exit: its place, or 32 when the scene does not have it. */
/* @implements 0x005C7DEA ff7 FindSceneAttackIndex */
int FindSceneAttackIndex(int attackId)
{
    int place;

    for (place = 0; place < 32; place++) {
        if (sceneAttackIds[place] == attackId) {
            break;
        }
    }
    return place;
}

/* WHAT IT DOES: Raises or lowers a stat by the percentage an actor has gained or lost in this
 *      battle.
 * HOW: Adds the percentage of the value to it.
 * Entry: the actor, the value, which stat.
 * Exit: the changed value. */
/* @implements 0x005C7E23 ff7 ApplyStatBonus */
int ApplyStatBonus(int actor, int value, int stat)
{
    int changed;

    changed = value + value * *(s8 *)((char *)actorTimers + actor * 68 + stat + 32) / 100;
    return changed;
}

/* WHAT IT DOES: Changes the percentages by which stats of an actor are raised in this battle.
 * HOW: They stay between -100 and 100.
 * Entry: the actor, the change, one bit for each stat.
 * Exit: nothing. */
/* @implements 0x005C7E55 ff7 ChangeStatBonus */
void ChangeStatBonus(int actor, int change, int statMask)
{
    int bonus;
    int stat;

    for (stat = 0; stat < 8; stat++) {
        if (statMask & 1 << stat) {
            bonus = *(s8 *)((char *)actorTimers + actor * 68 + stat + 32) + change;
            if (bonus > 100) {
                bonus = 100;
            }
            if (bonus < -100) {
                bonus = -100;
            }
            *(u8 *)((char *)actorTimers + actor * 68 + stat + 32) = bonus;
        }
    }
}

/* WHAT IT DOES: Tells whether the enemies are all in front of the party or all behind it.
 * HOW: True for the attack types 0, 1 and 2: normal, first strike and attack from behind.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x005C7ED0 ff7 IsFrontOrBackAttack */
int IsFrontOrBackAttack(void)
{
    int result;

    result = 0;
    switch (battleAttackType) {
    case 0:
    case 1:
    case 2:
        result = 1;
    }
    return result;
}

/* WHAT IT DOES: Strikes the queued actions of an actor from a priority on.
 * HOW: The entries stay in the queue but no longer have an actor, so they are skipped.
 * Entry: the actor, the priority.
 * Exit: nothing. */
/* @implements 0x005C7F04 ff7 CancelActorActions */
void CancelActorActions(int actor, int firstPriority)
{
    int place;

    for (place = 0; place < 64; place++) {
        if (actionQueue[place].actor == actor && (actionQueue[place].priority != 255 && actionQueue[place].priority >= firstPriority)) {
            actionQueue[place].actor = 255;
        }
    }
}
