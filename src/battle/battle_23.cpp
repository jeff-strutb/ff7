#include "game.h"

/* WHAT IT DOES: Runs the battle script an actor has for an event, such as its turn, a hit or
 *      its death.
 * HOW: Enemies have scripts in the scene; characters have scripts of the program and can be
 *      given those of another one. Before and after the script it notes size and hurt animation
 *      of all actors: a new size queues a record that shows it, and a new hurt animation is put
 *      in the results that are made already. The event is also noted for the script of the
 *      formation.
 * Entry: the actor, the event, the priority of the actions the script queues.
 * Exit: nothing. */
/* @implements 0x005C8650 ff7 RunActorAiScript */
void RunActorAiScript(int actor, int event, int priority)
{
    u8 theBefore[52];
    int i;
    u8 *script;
    int scriptOwner;

    script = 0;
    scriptOwner = -1;
    formationEvents |= 1 << event;
    if (actor >= 4) {
        script = FindAiScript((u16 *)enemyAiScripts, formationEnemies[actor - 4].enemy, event);
    } else if (actor < 3) {
        scriptOwner = shownActors[actor].character;
        if (scriptOwner != -1 && characterScriptOwners[scriptOwner] != 255) {
            scriptOwner = characterScriptOwners[scriptOwner];
        }
        script = FindAiScript((u16 *)characterAiScripts, scriptOwner, event);
    }
    if (script) {
        for (i = 0; i < 10; i++) {
            *(u8 *)((char *)theBefore + i * 5) = battleActors[i].sizeInSixteenths;
            *(u8 *)((char *)theBefore + i * 5 + 1) = battleActors[i].idleAnimation;
            *(u8 *)((char *)theBefore + i * 5 + 2) = battleActors[i].hurtAnimation;
        }
        SetAiActor(actor, priority, 0);
        RunAiBytecode(actor, script, scriptOwner);
        for (i = 0; i < 10; i++) {
            if (*(u8 *)((char *)theBefore + i * 5) != battleActors[i].sizeInSixteenths) {
                QueueAnimNote(i, 4, battleActors[i].sizeInSixteenths, 16);
            }
            if (*(u8 *)((char *)theBefore + i * 5 + 2) != battleActors[i].hurtAnimation) {
                ReplaceTargetReaction(i, *(u8 *)((char *)theBefore + i * 5 + 2), battleActors[i].hurtAnimation, 0);
            }
        }
    }
}

/* WHAT IT DOES: Finds the battle script of an owner for an event.
 * HOW: The first table gives the place of the owner's own table, which gives the place of each
 *      script, both in bytes. 0xFFFF stands for none.
 * Entry: the scripts, the owner or -1, the event.
 * Exit: the script, or 0. */
/* @implements 0x005C8837 ff7 FindAiScript */
u8 *FindAiScript(u16 *scripts, int owner, int event)
{
    u16 *ownerTable;
    u8 *script;

    script = 0;
    if (owner != -1) {
        owner = scripts[owner];
        if (owner != 0xffff) {
            *(int *)&scripts += owner / 2 * 2;
            owner = scripts[event];
            if (owner != 0xffff) {
                ownerTable = scripts;
                script = (u8 *)((int)ownerTable + owner);
            }
        }
    }
    return script;
}

/* WHAT IT DOES: Runs the scripts of the formation for all events that have happened since the
 *      last time.
 * HOW: Goes through the eight events that were noted and clears each one. The scripts run for
 *      actor 3, who is the formation itself.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005C88A1 ff7 RunFormationScripts */
void RunFormationScripts(void)
{
    u8 *script;
    int theEvent;

    script = 0;
    SetAiActor(-1, 0, 0);
    for (theEvent = 0; theEvent < 8; theEvent++) {
        if (formationEvents & 1 << theEvent) {
            formationEvents &= ~(1 << theEvent);
            script = FindAiScript((u16 *)formationAiScripts, battleFormationNumber % 4, theEvent);
            if (script) {
                RunAiBytecode(3, script, -1);
            }
        }
    }
}

/* WHAT IT DOES: Does what the death of an actor brings with it: count of kills, final attack
 *      and its script for dying.
 * HOW: Each enemy counts once for the member that beat it. Only the first call for a death runs
 *      the materia for a final attack, when an enemy was the killer, and the script. When the
 *      script or materia queue an action at priority 0, command 37 lets the actor die later and
 *      the kill flags of the attack are cleared. A flag of the actor can also keep it from
 *      vanishing.
 * Entry: the killer, the dead actor, 1 when it died by the time that passes and not by an
 *        attack.
 * Exit: nothing. */
/* @implements 0x005C8952 ff7 HandleActorDeath */
void HandleActorDeath(int killer, int victim, int diedByTime)
{
    u8 queueBefore;
    int diesLater;

    diesLater = 0;
    if (victim >= 4 && !(actorTimers[victim].flags & 0x20)) {
        actorTimers[victim].flags |= 0x20;
        if (killer < 3) {
            partyActors[killer].enemiesBeaten++;
        }
    }
    if (!(battleActors[victim].flags & 0x2000)) {
        queueBefore = actionQueueWrite[0];
        battleActors[victim].flags |= 0x2000;
        if (killer >= 4) {
            QueueSupportReactions(victim, 0);
        }
        battleActors[victim].lastAttacker = killer == victim ? 0 : 1 << killer;
        RunActorAiScript(victim, 3, 0);
        if (actionQueueWrite[0] != queueBefore || diedByTime) {
            if (!(battleActors[victim].flags & 0x1000)) {
                aiTargetMask = 1 << victim;
                QueueAiAction(victim, 37, 0);
            }
            diesLater = 1;
        }
    }
    if (battleActors[victim].flags & 0x1000) {
        diesLater = 1;
    }
    if (diesLater && !diedByTime) {
        ClearKillFlags(victim);
    }
}

/* WHAT IT DOES: Gives a character the battle scripts of another one.
 * HOW: Writes the number in a table; 255 stands for the character's own scripts.
 * Entry: the character, the owner of the scripts.
 * Exit: nothing. */
/* @implements 0x005C8AD5 ff7 SetCharacterAiScript */
void SetCharacterAiScript(int character, int scriptOwner)
{
    characterScriptOwners[character] = scriptOwner;
}
