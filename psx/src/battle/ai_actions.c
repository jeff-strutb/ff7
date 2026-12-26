/* What the battle scripts can do and ask beyond their own variables. */
#include "ff7.h"
#include "battle_rules.h"
#include "actor_values.h"

#define COMMAND_SUMMON 3
#define COMMAND_ENEMY_SKILL 13
#define COMMAND_ENEMY_ATTACK 32
#define FIRST_SUMMON 56
#define FIRST_ENEMY_SKILL 72
#define COMMON_ATTACKS 0x100
#define SCENE_ATTACKS 32

extern s32 aiActionPriority;
extern s32 aiSpareValue;
extern u8 aiSavedByte;
extern u16 aiSelfMask;
extern u16 aiAllies;
extern u16 aiDeadAllies;
extern u16 aiOpponents;
extern u16 aiDeadOpponents;
extern u16 enemyActorMask;
extern u16 aiActiveActors;
extern s32 aiPartyGil;
extern u8 savedVars[];
extern s32 IsActorOnPartySide(s32 actor);
extern void UpdateActorTimeSteps(s32 actor);
extern void QueueStatusRefresh(s32 actor);
extern Attack *GetAttackRecord(s32 attack);

/*
 * @routine battle 800B2A2C SetAiActor
 * WHAT IT DOES: Sets the script variables that depend on the actor whose script runs.
 * HOW: The members of each side are parted into the living and the dead, and the sides change places when the actor
 *      fights for the party. Opponents turned to stone are left out. At first the script aims at all living
 *      opponents.
 * Entry: the actor, or a number below 0 for the scene; the priority of the actions the script queues; a value that
 *        nothing reads. Exit: nothing.
 */
void SetAiActor(s32 actor, s32 priority, s32 spare)
{
    s32 dead;
    s32 party;
    s32 enemies;
    s32 opponents;
    s32 dead_opponents;
    s32 allies;
    s32 dead_allies;
    s32 kept;

    aiActionPriority = priority;
    aiSpareValue = spare;
    if (actor >= 0) {
        dead = battleSetup.deadActors;
        party = battleScriptVars.partyActorMask & battleSetup.livingEnemies;
        enemies = enemyActorMask & battleSetup.livingEnemies;
        opponents = party & ~dead;
        dead_opponents = party & dead;
        allies = enemies & ~dead;
        dead_allies = enemies & dead;
        if (IsActorOnPartySide(actor)) {
            kept = opponents;
            opponents = allies;
            allies = kept;
            kept = dead_opponents;
            dead_opponents = dead_allies;
            dead_allies = kept;
        }
        opponents &= ~battleWork.petrifiedActors;
        aiSelfMask = 1 << actor;
        aiAllies = allies;
        aiDeadAllies = dead_allies;
        aiOpponents = opponents;
        aiDeadOpponents = dead_opponents;
        battleScriptVars.aiTargetMask = opponents;
        aiActiveActors = battleSetup.activeActors & battleScriptVars.presentActors;
        aiPartyGil = savedGame.partyGil;
    }
}

/*
 * @routine battle 800B2B5C QueueAiAction
 * WHAT IT DOES: Queues the action a battle script has chosen.
 * HOW: Numbers of summons and enemy skills are counted from the start of their own lists, and an attack of the scene
 *      becomes its place in the list of the scene. The targets are those the script has set last.
 * Entry: the actor, the command, its argument. Exit: nothing.
 */
void QueueAiAction(s16 actor, s16 command, s16 argument)
{
    QueuedAction action;
    u8 commands[2] = { COMMAND_SUMMON, COMMAND_ENEMY_SKILL };
    u8 firsts[2] = { FIRST_SUMMON, FIRST_ENEMY_SKILL };
    u32 i;
    u16 targets;

    for (i = 0; i < 2; i++) {
        if (command == commands[i]) {
            argument -= firsts[i];
        }
    }
    if (command == COMMAND_ENEMY_ATTACK) {
        argument = FindSceneAttackIndex(argument);
    }
    targets = battleScriptVars.aiTargetMask;
    actorValues[actor].scriptTargets = targets;
    action.priority = aiActionPriority;
    action.actor = actor;
    action.command = command;
    action.argument = argument;
    action.targets = targets;
    QueueBattleAction(&action);
}

/*
 * @routine battle 800B2C60 GetAttackMpCost
 * WHAT IT DOES: Gives the MP cost of an attack, for the battle scripts.
 * HOW: Looks up the record of the attack.
 * Entry: the attack. Exit: the cost, 0 when there is no such attack.
 */
s32 GetAttackMpCost(s32 attack)
{
    Attack *record;
    s32 cost;

    cost = 0;
    if (attack < NOTHING) {
        record = GetAttackRecord(attack);
        if (record) {
            cost = record->mpCost;
        }
    }
    return cost;
}

/*
 * @routine battle 800B2CAC MoveAiSavedByte
 * WHAT IT DOES: Lets a battle script read or write a byte that is saved with the game.
 * HOW: The byte goes through one script variable.
 * Entry: 0 to read or 1 to write, the number of the byte. Exit: nothing.
 */
void MoveAiSavedByte(s32 way, s32 place)
{
    switch (way) {
    case 0:
        aiSavedByte = savedVars[place];
        break;
    case 1:
        savedVars[place] = aiSavedByte;
    }
}

/*
 * @routine battle 800B2CFC ReplaceActor
 * WHAT IT DOES: Lets one actor take the place of another in the course of the battle.
 * HOW: Notes the new actor with the old one and keeps death away from the old one. HP, MP, statuses, all timers and
 *      the won bonuses go over to the new one.
 * Entry: the new actor, the old one. Exit: nothing.
 */
void ReplaceActor(s32 new, s32 old)
{
    s32 i;

    battleWork.actorTimers[old].standIn = new;
    battleWork.actorTimers[old].statusImmunity |= 1;
    actorValues[new].hp = actorValues[old].hp;
    actorValues[new].mp = actorValues[old].mp;
    actorValues[new].statuses = actorValues[old].statuses;
    actorValues[new].previousStatuses = actorValues[old].previousStatuses;
    battleWork.actorTimers[new].hpDrift = battleWork.actorTimers[old].hpDrift;
    battleWork.actorTimers[new].reflectsLeft = battleWork.actorTimers[old].reflectsLeft;
    battleWork.actorTimers[new].flags = battleWork.actorTimers[old].flags;
    for (i = 0; i < 16; i++) {
        battleWork.actorTimers[new].statusTimers[i] = battleWork.actorTimers[old].statusTimers[i];
    }
    for (i = 0; i < 8; i++) {
        battleWork.actorTimers[new].elementDefence[i] = battleWork.actorTimers[old].elementDefence[i];
    }
    UpdateActorTimeSteps(new);
    QueueStatusRefresh(new);
}

/*
 * @routine battle 800B2EBC GetAttackRecord
 * WHAT IT DOES: Gives the record of an attack from the common table or from the scene.
 * HOW: The first 256 are common; the others are looked for among the 32 of the scene.
 * Entry: the attack. Exit: its record, or NULL.
 */
Attack *GetAttackRecord(s32 attack)
{
    Attack *record;
    s32 i;

    record = NULL;
    if (attack < COMMON_ATTACKS) {
        record = &attackRecords[attack];
    } else {
        for (i = 0; i < SCENE_ATTACKS; i++) {
            if (battleWork.sceneAttackIds[i] == attack) {
                record = &battleWork.sceneAttacks[i];
                break;
            }
        }
    }
    return record;
}
