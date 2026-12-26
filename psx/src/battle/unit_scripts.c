/* The units' own scripts: finding the part for an event and running it. */
#include "ff7.h"
#include "battle_rules.h"

#define EVENTS 8
#define EVENT_DEATH 3
#define SCENE 3

typedef struct {
    u8 size;                            /* 0x0 */
    u8 idleAnimation;                   /* 0x1 */
    u8 hurtAnimation;                   /* 0x2 */
    u8 unk3[2];                         /* 0x3 */
} Look;

extern u16 characterAiScripts[];
extern u8 characterAiScriptSets[];
extern void RunAiBytecode(s32 unit, u8 *script, s32 owner);
extern void SetAiActor(s32 unit, s32 mode);
extern void QueueAiAction(s32 unit, s32 what, s32 value);

/*
 * @routine battle 800A5FB0 FindAiScript
 * WHAT IT DOES: Finds the script an owner has for an event.
 * HOW: A block of scripts begins with a table of its owners; each owner has a table of its events. 0xFFFF
 *      in either means there is none.
 * Entry: the block, the owner or -1, the event. Exit: the script or NULL.
 */
u8 *FindAiScript(u16 *scripts, s32 owner, s32 event)
{
    u8 *script;

    script = NULL;
    if (owner != -1) {
        owner = scripts[owner];
        if (owner != NOTHING) {
            scripts += owner / 2;
            owner = scripts[event];
            if (owner != NOTHING) {
                script = (u8 *)scripts + owner;
            }
        }
    }
    return script;
}

/*
 * @routine battle 800A6000 RunActorAiScript
 * WHAT IT DOES: Runs a unit's script for an event.
 * HOW: Notes the event for the scene's scripts. An enemy's script comes from the scene, a party member's
 *      from the block of character scripts, where another set may have been chosen for the character. A size
 *      or an animation for being hit that the script has changed is put into the show.
 * Entry: the unit, the event, how the result is queued. Exit: nothing.
 */
void RunActorAiScript(s32 unit, s32 event, s32 mode)
{
    Look before[UNITS];
    s32 i;
    u8 *script;
    s32 owner;

    script = NULL;
    owner = -1;
    battleWork.scriptEvents |= 1 << event;
    if (unit >= FIRST_ENEMY) {
        script = FindAiScript(battleWork.enemyAiScripts, battleSetup.formationEnemies[unit - FIRST_ENEMY].enemy, event);
    } else if (unit < PARTY) {
        owner = shown_actors[unit].character;
        if (owner != -1 && characterAiScriptSets[owner] != NOBODY) {
            owner = characterAiScriptSets[owner];
        }
        script = FindAiScript(characterAiScripts, owner, event);
    }
    if (script) {
        for (i = 0; i < UNITS; i++) {
            before[i].size = battleScriptVars.battleActors[i].size;
            before[i].idleAnimation = battleScriptVars.battleActors[i].idleAnimation;
            before[i].hurtAnimation = battleScriptVars.battleActors[i].hurtAnimation;
        }
        SetAiActor(unit, mode);
        RunAiBytecode(unit, script, owner);
        for (i = 0; i < UNITS; i++) {
            if (before[i].size != battleScriptVars.battleActors[i].size) {
                QueueAnimNote(i, 4, battleScriptVars.battleActors[i].size, 16);
            }
            if (before[i].hurtAnimation != battleScriptVars.battleActors[i].hurtAnimation) {
                ReplaceTargetReaction(i, before[i].hurtAnimation, battleScriptVars.battleActors[i].hurtAnimation, 0);
            }
        }
    }
}

/*
 * @routine battle 800A61D4 RunFormationScripts
 * WHAT IT DOES: Runs the scene's own scripts for the events that have happened.
 * HOW: Each event has a bit, which is cleared. The scene has four sets of scripts, of which one is chosen.
 * Entry: nothing. Exit: nothing.
 */
void RunFormationScripts(void)
{
    s32 i;
    u8 *script;

    SetAiActor(-1, 0);
    for (i = 0; i < EVENTS; i++) {
        if (battleWork.scriptEvents & 1 << i) {
            battleWork.scriptEvents &= ~(1 << i);
            script = FindAiScript(battleWork.formationAiScripts, battleScriptVars.battleFormationNumber % 4, i);
            if (script) {
                RunAiBytecode(SCENE, script, -1);
            }
        }
    }
}

/*
 * @routine battle 800A6278 HandleActorDeath
 * WHAT IT DOES: Does what follows a unit's death.
 * HOW: An enemy is counted once for the party member that beat it. The first time, the unit's materia and
 *      its script for death get their turn. When they have queued something, and nothing forbids it, the
 *      unit is given a last action and stays on its feet until then.
 * Entry: who did it, the unit, 1 when its hits need no change. Exit: nothing.
 */
void HandleActorDeath(s32 by, s32 unit, s32 quiet)
{
    s32 stays;
    u8 queued;

    stays = 0;
    if (unit >= FIRST_ENEMY && !(battleWork.actorTimers[unit].flags & 0x20)) {
        battleWork.actorTimers[unit].flags |= 0x20;
        if (by < PARTY) {
            battleWork.partyActors[by].kills++;
        }
    }
    if (!(battleScriptVars.battleActors[unit].flags & 0x2000)) {
        queued = battleWork.actionQueueWrite[0];
        battleScriptVars.battleActors[unit].flags |= 0x2000;
        if (by >= FIRST_ENEMY) {
            QueueSupportReactions(unit, 0);
        }
        if (by != unit) {
            battleScriptVars.battleActors[unit].lastActors = 1 << by;
        } else {
            battleScriptVars.battleActors[unit].lastActors = 0;
        }
        RunActorAiScript(unit, EVENT_DEATH, 0);
        if (battleWork.actionQueueWrite[0] != queued || quiet) {
            if (!(battleScriptVars.battleActors[unit].flags & 0x1000)) {
                battleScriptVars.aiTargetMask = 1 << unit;
                QueueAiAction(unit, 37, 0);
            }
            stays = 1;
        }
    }
    if (battleScriptVars.battleActors[unit].flags & 0x1000) {
        stays = 1;
    }
    if (stays && !quiet) {
        ClearKillFlags(unit);
    }
}

/*
 * @routine battle 800A64A0 SetCharacterAiScript
 * WHAT IT DOES: Chooses another set of scripts for a character.
 * HOW: Writes it into a table; 255 there means the character's own.
 * Entry: the character, the set. Exit: nothing.
 */
void SetCharacterAiScript(s32 character, s32 set)
{
    characterAiScriptSets[character] = set;
}
