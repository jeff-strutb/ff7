/* Small questions and orders that all the battle's rules share: sides, won items, texts, bonuses, struck actions. */
#include "ff7.h"

/* battle_rules.h gives the flags of the queued animation as a short number; the routine itself takes a whole one. */
#define QueueSingleAnimation queueForRules
#include "battle_rules.h"
#undef QueueSingleAnimation

#define EVERYONE 10
#define KIND_ACT 1
#define KIND_TEXT 2
#define KIND_STATUSES 5
#define REACTION_NONE 51
#define KEPT_TEXTS 0x100
#define SCENE_ATTACKS 32
#define STATS 8
#define CONFUSED 0x40
#define CONTROLLED 0x400000

extern u8 BattleRandomByte(void);
extern u8 *GetUnpackedBattleText(s32 text);

/*
 * @routine battle 800B0EB4 IsActorOnPartySide
 * WHAT IT DOES: Tells whether an actor fights for the party, counting confusion and manipulation.
 * HOW: Being a member, being confused and being controlled each change the side once.
 * Entry: the actor. Exit: 1 or 0.
 */
s32 IsActorOnPartySide(s32 actor)
{
    s32 changes;
    s32 statuses;

    changes = 0;
    statuses = battleScriptVars.battleActors[actor].statuses;
    if (actor < FIRST_ENEMY) {
        changes++;
    }
    if (statuses & CONFUSED) {
        changes++;
    }
    if (statuses & CONTROLLED) {
        changes++;
    }
    return changes & 1;
}

/*
 * @routine battle 800B0F04 RollEnemyItem
 * WHAT IT DOES: Picks at random the item an enemy drops or has stolen from it.
 * HOW: An enemy has four items. The high bits of the rate say whether one is dropped or stolen, the low six are
 *      the chance out of 64, which is scaled by the caller's rate.
 * Entry: the enemy's record, the kind (0 to steal), 1 to succeed always, the rate out of 256. Exit: the item or 0xFFFF.
 */
u16 RollEnemyItem(SceneEnemy *enemy, s32 kind, s32 always, s32 rate)
{
    SceneEnemy *scene;
    s32 i;
    s32 chance;
    u16 item;

    item = NOTHING;
    scene = enemy;
    for (i = 0; i < 4; i++) {
        if ((scene->dropRates[i] & ~0x3F) == kind) {
            chance = scene->dropRates[i] & 0x3F;
            if (always) {
                chance = 256;
            } else {
                chance = chance * rate / 256;
            }
            if ((BattleRandomByte() & 0x3F) <= chance) {
                item = scene->drops[i];
                break;
            }
        }
    }
    return item;
}

/*
 * @routine battle 800B0FFC ShowBattleTextWithValues
 * WHAT IT DOES: Queues a battle message with values to fill in.
 * HOW: The filled text is kept with the battle messages; its number there, plus 256, goes into an animation record.
 * Entry: the actor, the text, the colour, the values. Exit: nothing.
 */
void ShowBattleTextWithValues(s32 actor, s32 text, s32 color, void *args)
{
    s32 number;

    number = MakeBattleMessage(GetUnpackedBattleText(text), args);
    QueueAnimNote(actor, KIND_TEXT, color, number + KEPT_TEXTS);
}

/*
 * @routine battle 800B1060 ShowBattleText
 * WHAT IT DOES: Queues a battle message without values.
 * HOW: Puts its number into an animation record that belongs to no actor.
 * Entry: the text. Exit: nothing.
 */
void ShowBattleText(s32 text)
{
    QueueAnimNote(EVERYONE, KIND_TEXT, 1, text);
}

/*
 * @routine battle 800B108C QueueStatusRefresh
 * WHAT IT DOES: Queues an animation record that brings the look of an actor's statuses up to date.
 * HOW: Such a record has a kind of its own.
 * Entry: the actor. Exit: nothing.
 */
void QueueStatusRefresh(s32 actor)
{
    QueueAnimNote(actor, KIND_STATUSES, 0, 0);
}

/*
 * @routine battle 800B10B4 IsActorNearDeath
 * WHAT IT DOES: Tells whether an actor has at most a quarter of its HP.
 * HOW: Compares with the maximum shifted right by two.
 * Entry: the actor. Exit: 1 or 0.
 */
s32 IsActorNearDeath(s32 actor)
{
    return battleScriptVars.battleActors[actor].maxHp >> 2 >= battleScriptVars.battleActors[actor].hp;
}

/*
 * @routine battle 800B10F0 QueueSingleAnimation
 * WHAT IT DOES: Queues an animation of one actor with itself as the only target.
 * HOW: Fills one animation record without a camera and one target result.
 * Entry: the actor, the animation, the command, the action, the argument, the flags of the result and the statuses
 *        it shows. Exit: nothing.
 */
void QueueSingleAnimation(s32 actor, s32 animation, s32 command, s32 action, s32 argument, s32 flags, s32 statuses)
{
    AnimRecord *record;
    TargetResult *result;

    record = NewAnimRecord();
    result = NewTargetResult();
    record->actor = actor;
    record->kind = KIND_ACT;
    record->animation = animation;
    record->command = command;
    record->action = action;
    record->argument = argument;
    record->clearedPart = 0;
    record->camera = -1;
    result->target = actor;
    result->attacker = actor;
    result->reaction = REACTION_NONE;
    result->flags = flags;
    result->statuses = statuses;
    EndTargetResults();
}

/*
 * @routine battle 800B11B4 FindSceneAttackIndex
 * WHAT IT DOES: Finds the place of an attack in the attack list of the scene.
 * HOW: Looks through the 32 numbers; an attack that is not there is reported as error 32.
 * Entry: the attack. Exit: its place, 32 when it is missing.
 */
s32 FindSceneAttackIndex(s32 attack)
{
    s32 i;

    for (i = 0; i < SCENE_ATTACKS; i++) {
        if (battleWork.sceneAttackIds[i] == attack) {
            break;
        }
    }
    if (i == SCENE_ATTACKS) {
        BattleErrorSet(32);
    }
    return i;
}

/*
 * @routine battle 800B1218 ApplyStatBonus
 * WHAT IT DOES: Changes a value by the bonus an actor has won or lost in battle.
 * HOW: The bonus is a percentage that is added.
 * Entry: the actor, the value, which of its eight bonuses. Exit: the changed value.
 */
s32 ApplyStatBonus(s32 actor, s32 value, s32 stat)
{
    return value + value * battleWork.actorTimers[actor].elementDefence[stat] / 100;
}

/*
 * @routine battle 800B1268 ChangeStatBonus
 * WHAT IT DOES: Changes the bonuses of an actor within their limits.
 * HOW: Each bit of the mask stands for a bonus. None goes beyond 100 percent up or down.
 * Entry: the actor, the change, the mask. Exit: nothing.
 */
void ChangeStatBonus(s32 actor, s32 change, s32 stats)
{
    s32 i;
    s32 bonus;

    for (i = 0; i < STATS; i++) {
        if (stats & 1 << i) {
            bonus = battleWork.actorTimers[actor].elementDefence[i] + change;
            if (bonus > 100) {
                bonus = 100;
            }
            if (bonus < -100) {
                bonus = -100;
            }
            battleWork.actorTimers[actor].elementDefence[i] = bonus;
        }
    }
}

/*
 * @routine battle 800B12DC IsFrontOrBackAttack
 * WHAT IT DOES: Tells whether the battle is a normal, preemptive or back attack, in which the sides face each other.
 * HOW: These are the types 0 to 2.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsFrontOrBackAttack(void)
{
    s32 facing;

    facing = 0;
    switch (battleWork.battleAttackType) {
    case 0:
    case 1:
    case 2:
        facing = 1;
    }
    return facing;
}

/*
 * @routine battle 800B1304 CancelActorActions
 * WHAT IT DOES: Strikes the queued actions of an actor from a given priority on.
 * HOW: Leaves the entries in the queue and takes the actor out of them.
 * Entry: the actor, the priority. Exit: nothing.
 */
void CancelActorActions(s32 actor, s32 priority)
{
    s32 i;

    for (i = 0; i < ACTIONS; i++) {
        if (battleWork.queuedActions[i].actor == actor && battleWork.queuedActions[i].priority != NOBODY &&
            battleWork.queuedActions[i].priority >= priority) {
            battleWork.queuedActions[i].actor = -1;
        }
    }
}
