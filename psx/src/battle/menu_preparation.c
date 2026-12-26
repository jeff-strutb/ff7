/* What the rules prepare for the battle's menus: the order of the units, the commands, the spells. */
#include "ff7.h"
#include "battle_rules.h"

#define MAGIC 1
#define SUMMON 2
#define ENEMY_SKILL 3
#define SPELLS_FROM 0
#define SUMMONS_FROM 56
#define SKILLS_FROM 72
#define NOT_NOW 2
#define NO_CHOICE 0x10
#define LINE 16

extern CommandLine firstCommands[];
extern CommandLine attackCommands[];
extern u8 arenaHandicaps;

/*
 * @routine battle 800A4BA4 SetupAttackCommand
 * WHAT IT DOES: Keeps a party member's first command, and makes the plain attack that can replace it.
 * HOW: The second copy has the attack's number, the weapon's targets, and no choice of targets for a unit
 *      with bit 1 of its flags.
 * Entry: the party member. Exit: nothing.
 */
void SetupAttackCommand(s32 unit)
{
    firstCommands[unit] = memberBattleRecords[unit].commands[0];
    attackCommands[unit] = firstCommands[unit];
    attackCommands[unit].id = 1;
    attackCommands[unit].menu = battleWork.actorTimers[unit].flags & 2 ? 0 : 7;
    attackCommands[unit].targetFlags = battleWork.partyWeapons[unit].targetFlags;
}

/*
 * @routine battle 800A4CA8 GetFirstCommand
 * WHAT IT DOES: Gives a party member's first command.
 * HOW: Reads the copy that was kept.
 * Entry: the party member. Exit: the command.
 */
s32 GetFirstCommand(s32 unit)
{
    return firstCommands[unit].id;
}

/*
 * @routine battle 800A4CC8 GetCommandedActor
 * WHAT IT DOES: Gives the unit a party member chooses for.
 * HOW: The enemy under its control while that control holds, else itself.
 * Entry: the unit. Exit: the unit that acts.
 */
s32 GetCommandedActor(s32 unit)
{
    s32 other;

    if (unit < PARTY) {
        other = battleWork.partyActors[unit].manipulatedEnemy;
        if (other >= FIRST_ENEMY && battleWork.controlledActors & 1 << other) {
            unit = other;
        }
    }
    return unit;
}

/*
 * @routine battle 800A4D2C AddReadyActor
 * WHAT IT DOES: Puts a unit at the end of the line for the menu.
 * HOW: Nothing happens when it stands there already or when the battle is over.
 * Entry: the unit. Exit: nothing.
 */
void AddReadyActor(s32 unit)
{
    u32 i;

    if (battleScriptVars.battleEndFlags == 0) {
        for (i = 0; i < LINE; i++) {
            if (readyActors[i] == unit) {
                break;
            }
            if (readyActors[i] == NOBODY) {
                readyActors[i] = unit;
                break;
            }
        }
    }
}

/*
 * @routine battle 800A4D88 RemoveReadyActor
 * WHAT IT DOES: Takes a unit out of the line for the menu.
 * HOW: Those behind it move up by one.
 * Entry: the unit. Exit: nothing.
 */
void RemoveReadyActor(s32 unit)
{
    u32 i;

    for (i = 0; i < LINE; i++) {
        if (readyActors[i] == unit) {
            for (; i < LINE - 1; i++) {
                readyActors[i] = readyActors[i + 1];
                if (readyActors[i] == NOBODY) {
                    break;
                }
            }
            break;
        }
    }
}

/*
 * @routine battle 800A4E00 GetFirstReadyActor
 * WHAT IT DOES: Gives the unit the menu is open for.
 * HOW: The first in the line, or the enemy it controls.
 * Entry: nothing. Exit: the unit, or -1.
 */
s16 GetFirstReadyActor(void)
{
    s16 unit;

    unit = -1;
    if (readyActors[0] != NOBODY) {
        unit = readyActors[0];
        unit = GetCommandedActor(unit);
    }
    return unit;
}

/*
 * @routine battle 800A4E40 MoveReadyActorToEnd
 * WHAT IT DOES: Lets the first unit of the line go to its end.
 * HOW: Takes it out and puts it in again.
 * Entry: nothing. Exit: nothing.
 */
void MoveReadyActorToEnd(void)
{
    s32 unit;

    unit = readyActors[0];
    if (unit != NOBODY) {
        RemoveReadyActor(unit);
        AddReadyActor(unit);
    }
}

/*
 * @routine battle 800A4E80 ReadyLimitCommand
 * WHAT IT DOES: Makes a party member's limit ready.
 * HOW: Marks it for the menu, lets its gauge run fast and has its command list made again. A member that
 *      has no limit is left alone.
 * Entry: the party member. Exit: nothing.
 */
void ReadyLimitCommand(s32 unit)
{
    if (battleWork.partyActors[unit].limitLevel != NOBODY) {
        battleSetup.readyMembers |= 1 << unit;
        battleWork.actorTimers[unit].gaugeFlags |= 1;
        battleWork.actorTimers[unit].menuPartsToRefresh |= 1;
    }
}

/*
 * @routine battle 800A4F14 ClearLimitCommand
 * WHAT IT DOES: Lets a unit's gauge run at its own speed again after its limit.
 * HOW: Clears the mark and has the command list made again.
 * Entry: the unit. Exit: nothing.
 */
void ClearLimitCommand(s32 unit)
{
    battleWork.actorTimers[unit].gaugeFlags &= 0xFFFE;
    battleWork.actorTimers[unit].menuPartsToRefresh |= 1;
}

/*
 * @routine battle 800A4F60 RefreshActorMenu
 * WHAT IT DOES: Makes one of a party member's lists again when something in it has changed.
 * HOW: List 0 is the commands; 1 to 3 are magic, summons and enemy skills, three parts of one list. A part
 *      in which nothing can be used gets a mark, so that its command is locked.
 * Entry: the unit, the list. Exit: nothing.
 */
void RefreshActorMenu(s32 unit, s32 list)
{
    s32 status;

    if (unit < PARTY && battleWork.actorTimers[unit].menuPartsToRefresh & 1 << list) {
        status = shown_actors[unit].statuses;
        battleWork.actorTimers[unit].menuPartsToRefresh &= ~(1 << list);
        switch (list) {
        case 0:
            RefreshCommandMenu(unit, status);
            break;
        case MAGIC:
            battleWork.actorTimers[unit].menuPartsToRefresh &= 0xDF;
            if (RefreshMagicList(unit, status, SPELLS_FROM, 56)) {
                battleWork.actorTimers[unit].menuPartsToRefresh |= 0x20;
            }
            break;
        case SUMMON:
            battleWork.actorTimers[unit].menuPartsToRefresh &= 0xBF;
            if (RefreshMagicList(unit, status, SUMMONS_FROM, 16)) {
                battleWork.actorTimers[unit].menuPartsToRefresh |= 0x40;
            }
            break;
        case ENEMY_SKILL:
            battleWork.actorTimers[unit].menuPartsToRefresh &= 0x7F;
            if (RefreshMagicList(unit, status, SKILLS_FROM, 24)) {
                battleWork.actorTimers[unit].menuPartsToRefresh |= 0x80;
            }
        }
    }
}

/*
 * @routine battle 800A50E0 RefreshMagicList
 * WHAT IT DOES: Locks the spells of one part of the list that cannot be used now.
 * HOW: A spell needs its MP, and no silence. A frog can use spell 10 alone. A summon needs a use left. The
 *      targets of a spell joined to a materia for all depend on the uses that are left.
 * Entry: the party member, its status, the first line, the number of lines. Exit: 1 when all are locked.
 */
s32 RefreshMagicList(s32 unit, s32 status, s32 first, s32 count)
{
    s32 used_up;
    s32 flags;
    s32 spell;
    s32 lock;
    s32 id;
    SpellLine *lines;
    s32 can_speak;
    s32 mp;
    s32 i;
    s32 none;
    s32 no_frog;

    none = 1;
    can_speak = !(status & 0x80);
    no_frog = !(status & 0x800);
    mp = battleWork.actorTimers[unit].shownMp;
    lines = &memberBattleRecords[unit].spells[first];
    for (i = 0; i < count; i++) {
        id = lines[i].id;
        lock = NOT_NOW;
        if (id != NOBODY) {
            spell = id + first;
            flags = attackRecords[spell].targetFlags;
            used_up = 0;
            if (spell < SUMMONS_FROM) {
                if (flags & 8 && !lines[i].uses && !lines[i].quadraUses) {
                    flags &= ~0xC;
                }
                if (flags & 8) {
                    lock |= NO_CHOICE;
                }
                if (lines[i].quadraUses) {
                    lock |= NO_CHOICE;
                    flags &= ~8;
                    flags |= 4;
                }
            } else if (spell < SKILLS_FROM && !lines[i].uses) {
                used_up = 1;
            }
            lines[i].targetFlags = flags;
            if (mp >= lines[i].mpCost && !used_up && can_speak && (no_frog || spell == 10)) {
                lock &= ~NOT_NOW;
                none = 0;
            }
        }
        lines[i].lock = lock;
    }
    return none;
}

/*
 * @routine battle 800A5250 RefreshCommandMenu
 * WHAT IT DOES: Makes a party member's list of commands again.
 * HOW: The first line is the limit when it is ready, else the member's own first command, or the plain
 *      attack for one that is a frog or whose line has no uses. The others are locked when their list is
 *      empty, and a frog keeps only magic, items and their doubled forms. A line with a full choice of
 *      targets loses it when its uses are spent.
 * Entry: the party member, its status. Exit: nothing.
 */
void RefreshCommandMenu(s32 unit, s32 status)
{
    s32 i;
    s32 id;
    s32 lock;
    s32 frog;
    CommandLine *lines;

    lines = memberBattleRecords[unit].commands;
    frog = status & 0x800 ? 1 : 0;
    lines[0].lock = 0;
    if ((battleSetup.readyMembers & 1 << unit && !frog) || battleScriptVars.specialBattleFlags & 8) {
        lines[0].id = 20;
        lines[0].menu = commandRecords[20].menu;
        lines[0].targetFlags = commandRecords[20].targetFlags;
        lines[0].link = 0;
    } else if (lines[0].allUses && !frog) {
        lines[0].id = firstCommands[unit].id;
        lines[0].menu = firstCommands[unit].menu;
        lines[0].targetFlags = firstCommands[unit].targetFlags;
        lines[0].link = firstCommands[unit].link;
    } else {
        lines[0].id = attackCommands[unit].id;
        lines[0].menu = attackCommands[unit].menu;
        lines[0].targetFlags = attackCommands[unit].targetFlags;
        lines[0].link = attackCommands[unit].link;
    }
    for (i = 1; i < 16; i++) {
        id = lines[i].id;
        if (id != NOBODY) {
            lock = lines[i].lock;
            lock &= ~(NOT_NOW | NO_CHOICE);
            switch (id) {
            case 2:
            case 21:
                RefreshActorMenu(unit, MAGIC);
                if (battleWork.actorTimers[unit].menuPartsToRefresh & 0x20) {
                    lock |= NOT_NOW;
                }
                break;
            case 3:
            case 22:
                RefreshActorMenu(unit, SUMMON);
                if (battleWork.actorTimers[unit].menuPartsToRefresh & 0x40) {
                    lock |= NOT_NOW;
                }
                break;
            case 13:
                RefreshActorMenu(unit, ENEMY_SKILL);
                if (battleWork.actorTimers[unit].menuPartsToRefresh & 0x80) {
                    lock |= NOT_NOW;
                }
                break;
            case 4:
            case 23:
                if (arenaHandicaps & 0x20) {
                    lock |= NOT_NOW;
                }
                break;
            case 5:
            case 17:
                if (!lines[i].allUses) {
                    lines[i].menu = 7;
                }
            }
            if (frog) {
                switch (id) {
                case 2:
                case 4:
                case 21:
                case 23:
                    break;
                default:
                    lock |= NOT_NOW;
                }
            }
            if (lines[i].targetFlags & 8 && !lines[i].allUses) {
                lines[i].targetFlags &= 0xF3;
            }
            if ((lines[i].targetFlags & 0xC) == 0xC) {
                lock |= NO_CHOICE;
            }
            lines[i].lock = lock;
        }
    }
}

/*
 * @routine battle 800A555C AddEnemySkillToMenu
 * WHAT IT DOES: Writes an enemy skill into a party member's list.
 * HOW: The line takes the number, the cost and the targets of the spell; it is locked until the list is
 *      made again.
 * Entry: the party member, the spell. Exit: nothing.
 */
void AddEnemySkillToMenu(s32 unit, s32 spell)
{
    SpellLine *line;

    line = &memberBattleRecords[unit].spells[spell];
    line->lock = NOT_NOW;
    line->targetFlags = attackRecords[spell].targetFlags;
    line->mpCost = attackRecords[spell].mpCost;
    line->id = spell - SKILLS_FROM;
}
