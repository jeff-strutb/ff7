#include "game.h"

/* WHAT IT DOES: Notes the attack command of a party member, as its materia make it and as a
 *      plain attack.
 * HOW: Copies the first entry of the command menu twice. The second copy becomes the command 1
 *      with the targets of the weapon; the member picks a target for it unless flag 2 of its
 *      timers is set.
 * Entry: the member.
 * Exit: nothing. */
/* @implements 0x004372E0 ff7 SetupAttackCommand */
void SetupAttackCommand(int member)
{
    *(Block6 *)((char *)firstCommands + member * 6) = *(Block6 *)((char *)partyCommandMenus + member * 1088);
    *(Block6 *)((char *)plainAttackCommands + member * 6) = *(Block6 *)((char *)firstCommands + member * 6);
    plainAttackCommands[member].command = 1;
    plainAttackCommands[member].cursorAction = actorTimers[member].flags & 2 ? 0 : 7;
    plainAttackCommands[member].targetFlags = partyWeapons[member].targetFlags;
}

/* WHAT IT DOES: Gives the attack command of a party member, which its materia may have changed.
 * HOW: Reads the copy made by SetupAttackCommand.
 * Entry: the member.
 * Exit: the number of the command. */
/* @implements 0x0043737B ff7 GetFirstCommand */
int GetFirstCommand(int member)
{
    return firstCommands[member].command;
}

/* WHAT IT DOES: Puts an actor at the end of the line of those that wait for a command.
 * HOW: An actor that is in the line already stays where it is. Does nothing when the battle is
 *      ending.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00437390 ff7 AddReadyActor */
void AddReadyActor(int actor)
{
    u32 place;

    if (!battleEndFlags) {
        for (place = 0; place < 16; place++) {
            if (readyActors[place] == actor) {
                break;
            }
            if (readyActors[place] == 255) {
                readyActors[place] = actor;
                break;
            }
        }
    }
}

/* WHAT IT DOES: Takes an actor out of the line of those that wait for a command.
 * HOW: The ones behind it move up.
 * Entry: the actor.
 * Exit: the actor, or -1 when it was not in the line. */
/* @implements 0x004373F1 ff7 RemoveReadyActor */
int RemoveReadyActor(int actor)
{
    u32 next;
    u32 place;
    int result;

    result = -1;
    for (place = 0; place < 16; place++) {
        if (readyActors[place] == actor) {
            for (next = place; next < 15; next++) {
                readyActors[next] = readyActorsFromSecond[next];
                if (readyActors[next] == 255) {
                    break;
                }
            }
            result = actor;
            break;
        }
    }
    return result;
}

/* WHAT IT DOES: Tells who gets a command next.
 * HOW: Takes the first in the line. A member who manipulates an enemy gives the enemy.
 * Entry: nothing.
 * Exit: the actor, or -1 when nobody waits. */
/* @implements 0x00437476 ff7 GetFirstReadyActor */
s16 GetFirstReadyActor(void)
{
    s16 actor;

    actor = 0xffff;
    if (readyActors[0] != 255) {
        actor = readyActors[0];
        actor = GetCommandedActor(actor);
    }
    return actor;
}

/* WHAT IT DOES: Tells whom a command of this actor is for.
 * HOW: For a party member whose enemy is manipulated right now it is the enemy.
 * Entry: the actor.
 * Exit: the enemy it controls, or the actor itself. */
/* @implements 0x004374B3 ff7 GetCommandedActor */
int GetCommandedActor(int actor)
{
    int enemy;

    if (actor < 3) {
        enemy = partyActors[actor].manipulatedEnemy;
        if (enemy >= 4 && manipulatedActors & 1 << enemy) {
            actor = enemy;
        }
    }
    return actor;
}

/* WHAT IT DOES: Sends the first in the line for commands to its end, when the player wants to
 *      give another member a command first.
 * HOW: Takes it out and puts it in again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004374FA ff7 MoveReadyActorToEnd */
void MoveReadyActorToEnd(void)
{
    u8 actor;

    actor = readyActors[0];
    if (actor != 255) {
        RemoveReadyActor(actor);
        AddReadyActor(actor);
    }
}

/* WHAT IT DOES: Puts Limit in the place of the attack command, because the limit gauge of a
 *      member is full.
 * HOW: Marks the member as ready, lets its turn gauge fill four times as fast once, and has the
 *      command list worked out again. Does nothing for a member without a limit level.
 * Entry: the member.
 * Exit: nothing. */
/* @implements 0x0043753E ff7 ReadyLimitCommand */
void ReadyLimitCommand(int member)
{
    if (partyActors[member].limitLevel != 255) {
        limitReadyMembers |= 1 << member;
        *(s16 *)&actorTimers[member].gaugeFlags |= 1;
        actorTimers[member].menuPartsToRefresh |= 1;
    }
}

/* WHAT IT DOES: Ends the fast turn gauge of a full limit gauge and has the command list worked
 *      out again.
 * HOW: The turn gauge fills at its normal speed from now on.
 * Entry: the member.
 * Exit: nothing. */
/* @implements 0x004375AA ff7 ClearLimitCommand */
void ClearLimitCommand(int member)
{
    *(u16 *)((char *)actorTimers + member * 68 + 8) &= 0xfffe;
    actorTimers[member].menuPartsToRefresh |= 1;
}

/* WHAT IT DOES: Works out one part of a member's battle menu again, when that was asked for.
 * HOW: Part 0 is the command list, 1 magic, 2 summons, 3 enemy skills. When nothing in one of
 *      the three lists can be used, a flag 0x20, 0x40 or 0x80 says so, which greys out the
 *      command.
 * Entry: the actor, the part; enemies are ignored.
 * Exit: nothing. */
/* @implements 0x004375E9 ff7 RefreshActorMenu */
void RefreshActorMenu(int actor, int part)
{
    int theStatuses;

    if (actor < 3 && actorTimers[actor].menuPartsToRefresh & 1 << part) {
        theStatuses = shownActors[actor].statuses;
        actorTimers[actor].menuPartsToRefresh &= ~(1 << part);
        switch (part) {
        case 0:
            RefreshCommandMenu(actor, theStatuses);
            break;
        case 1:
            actorTimers[actor].menuPartsToRefresh &= 0xdf;
            if (RefreshMagicList(actor, theStatuses, 0, 56)) {
                actorTimers[actor].menuPartsToRefresh |= 0x20;
            }
            break;
        case 2:
            actorTimers[actor].menuPartsToRefresh &= 0xbf;
            if (RefreshMagicList(actor, theStatuses, 56, 16)) {
                actorTimers[actor].menuPartsToRefresh |= 0x40;
            }
            break;
        case 3:
            actorTimers[actor].menuPartsToRefresh &= 0x7f;
            if (RefreshMagicList(actor, theStatuses, 72, 24)) {
                actorTimers[actor].menuPartsToRefresh |= 0x80;
            }
        }
    }
}

/* WHAT IT DOES: Works out which entries of a member's magic list can be used now and at which
 *      targets.
 * HOW: An entry needs enough MP and a member without silence; a frog can only cast attack 10. A
 *      summon needs a use that is left. Without uses of All a spell is limited to one target.
 *      With uses of the fourfold magic it goes to a random group and the choice of all is taken
 *      away.
 * Entry: the member, its statuses, the first entry, the number of entries.
 * Exit: 1 when no entry can be used, otherwise 0. */
/* @implements 0x00437784 ff7 RefreshMagicList */
int RefreshMagicList(int member, int statuses, int firstEntry, int entryCount)
{
    int isUsedUp;
    int myTargets;
    int attack;
    int state;
    int spell;
    MagicListRow *list;
    int canCast;
    int theMp;
    int theI;
    int theNoneUsable;
    int isNoFrog;

    theNoneUsable = 1;
    theMp = actorTimers[member].shownMp;
    canCast = !(statuses & 0x80);
    isNoFrog = !(statuses & 0x800);
    list = (MagicListRow *)((int)memberMagicLists + member * 0x440 + firstEntry * 8);
    for (theI = 0; theI < entryCount; theI++) {
        spell = list[theI].spell;
        state = 2;
        if (spell != 255) {
            attack = spell + firstEntry;
            myTargets = attackRecordCosts[attack].targetFlags;
            isUsedUp = 0;
            if (attack < 56) {
                if (myTargets & 8 && (!list[theI].usesLeft && !list[theI].fourfoldUsesLeft)) {
                    myTargets &= ~0xc;
                }
                if (myTargets & 8) {
                    state |= 0x10;
                }
                if (list[theI].fourfoldUsesLeft) {
                    state |= 0x10;
                    myTargets &= ~0x8;
                    myTargets |= 4;
                }
            } else if (attack < 72 && !list[theI].usesLeft) {
                isUsedUp = 1;
            }
            list[theI].targetFlags = myTargets;
            if (theMp >= list[theI].mpCost && (!isUsedUp && (canCast && (isNoFrog || attack == 10)))) {
                state &= ~0x2;
                theNoneUsable = 0;
            }
        }
        list[theI].stateFlags = state;
    }
    return theNoneUsable;
}

/* WHAT IT DOES: Works out the command list of a member again.
 * HOW: The first entry becomes Limit with a full limit gauge, else the attack as the materia
 *      make it, or the plain attack when its uses are gone or the member is a frog. Lists
 *      without a usable entry are greyed out, and so are items when the arena forbids them. A
 *      frog can only use magic and items. Commands without uses of All are limited to one
 *      target.
 * Entry: the member, its statuses.
 * Exit: nothing. */
/* @implements 0x0043792E ff7 RefreshCommandMenu */
void RefreshCommandMenu(int member, int statuses)
{
    int state;
    int command;
    int indexValue;
    int isFrog;
    CommandListRow *menu;

    menu = (CommandListRow *)(member * 0x440 + (int)partyCommandMenus);
    isFrog = statuses & 0x800 ? 1 : 0;
    menu->stateFlags = 0;
    if ((limitReadyMembers & 1 << member && !isFrog) || specialBattleFlags & 8) {
        menu->command = 20;
        menu->cursorAction = limitCursorAction;
        menu->targetFlags = limitTargetFlags;
        menu->pairedBonuses = 0;
    } else if (menu->allUsesLeft && !isFrog) {
        menu->command = firstCommands[member].command;
        menu->cursorAction = firstCommands[member].cursorAction;
        menu->targetFlags = firstCommands[member].targetFlags;
        menu->pairedBonuses = firstCommands[member].pairedBonuses;
    } else {
        menu->command = plainAttackCommands[member].command;
        menu->cursorAction = plainAttackCommands[member].cursorAction;
        menu->targetFlags = plainAttackCommands[member].targetFlags;
        menu->pairedBonuses = plainAttackCommands[member].pairedBonuses;
    }
    for (indexValue = 1; indexValue < 16; indexValue++) {
        command = menu[indexValue].command;
        if (command != 255) {
            state = menu[indexValue].stateFlags;
            state &= ~0x12;
            switch (command) {
            case 2:
            case 21:
                RefreshActorMenu(member, 1);
                if (actorTimers[member].menuPartsToRefresh & 0x20) {
                    state |= 2;
                }
                break;
            case 3:
            case 22:
                RefreshActorMenu(member, 2);
                if (actorTimers[member].menuPartsToRefresh & 0x40) {
                    state |= 2;
                }
                break;
            case 13:
                RefreshActorMenu(member, 3);
                if (actorTimers[member].menuPartsToRefresh & 0x80) {
                    state |= 2;
                }
                break;
            case 4:
            case 23:
                if (arenaHandicaps & 0x20) {
                    state |= 2;
                }
                break;
            case 5:
            case 17:
                if (!menu[indexValue].allUsesLeft) {
                    menu[indexValue].cursorAction = 7;
                }
            }
            if (isFrog) {
                switch (command) {
                case 2:
                case 4:
                case 21:
                case 23:
                    break;
                default:
                    state |= 2;
                }
            }
            if (menu[indexValue].targetFlags & 8 && !menu[indexValue].allUsesLeft) {
                menu[indexValue].targetFlags &= 0xf3;
            }
            if ((menu[indexValue].targetFlags & 0xc) == 12) {
                state |= 0x10;
            }
            menu[indexValue].stateFlags = state;
        }
    }
}

/* WHAT IT DOES: Puts a learned enemy skill in the magic list of a member.
 * HOW: The skill is marked as not usable until the list is worked out again. The attack number
 *      less 72 is the number of the skill.
 * Entry: the member, the number of the attack.
 * Exit: nothing. */
/* @implements 0x00437CBE ff7 AddEnemySkillToMenu */
void AddEnemySkillToMenu(int member, int attack)
{
    EnemySkillRow *entry;

    entry = (EnemySkillRow *)((int)memberMagicLists + member * 0x440 + attack * 8);
    entry->stateFlags = 2;
    entry->targetFlags = attackRecordCosts[attack].targetFlags;
    entry->mpCost = attackRecordCosts[attack].mpCost;
    entry->spell = attack - 72;
}
