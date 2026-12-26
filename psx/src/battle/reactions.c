/* What a materia makes a party member do by itself: opening attacks, counters, last words. */
#include "ff7.h"
#include "battle_rules.h"

typedef struct {
    s32 command;                        /* 0x0 */
    s32 argument;                       /* 0x4 */
} Choice;

extern s32 (*const reactionPickers[])(s32 unit);
extern const u8 randomReactionCommands[];
extern const u8 reactionCommands[];

/*
 * @routine battle 800A5A5C PickRandomCommand
 * WHAT IT DOES: Draws one command out of seven.
 * HOW: Reads a table at a random place.
 * Entry: nothing. Exit: the command.
 */
s32 PickRandomCommand(void)
{
    return randomReactionCommands[BattleRandomBelow(7)];
}

/*
 * @routine battle 800A5A88 PickRandomMagic
 * WHAT IT DOES: Draws a spell.
 * HOW: The spells are the first 54.
 * Entry: nothing. Exit: the spell.
 */
s32 PickRandomMagic(void)
{
    return BattleRandomBelow(54);
}

/*
 * @routine battle 800A5AA8 PickRandomSummon
 * WHAT IT DOES: Draws a summon.
 * HOW: The summons are the 16 from number 56 on.
 * Entry: nothing. Exit: the summon.
 */
s32 PickRandomSummon(void)
{
    return BattleRandomBelow(16) + 56;
}

/*
 * @routine battle 800A5AC8 GetReactionCommand
 * WHAT IT DOES: Turns what a materia reacts with into a command and its parameter.
 * HOW: The materia names nothing, a command or a spell. Numbers from 253 on are drawn at random, each by
 *      its own routine. A spell above 55 is a summon.
 * Entry: the unit, the kind, the number, a place for the result. Exit: the target flags.
 */
s32 GetReactionCommand(s32 unit, s32 kind, s32 param, Choice *choice)
{
    s32 target_flags;

    target_flags = 3;
    choice->command = reactionCommands[kind];
    choice->argument = -1;
    if (choice->command != 1) {
        choice->argument = param;
        if (choice->argument >= 253) {
            choice->argument = reactionPickers[param - 253](unit);
        }
        if (choice->command == 2) {
            target_flags = attackRecords[choice->argument].targetFlags;
            if (choice->argument >= 56) {
                choice->command = 3;
                choice->argument -= 56;
            }
        } else {
            choice->command = choice->argument;
            choice->argument = -1;
            target_flags = commandRecords[choice->command].targetFlags;
        }
    }
    return target_flags;
}

/*
 * @routine battle 800A5BC8 QueueSupportReactions
 * WHAT IT DOES: Queues what a party member's materia do at an event: its fall, the start of the battle or
 *      a blow it has taken.
 * HOW: Each event has three kinds of reaction. One that fits happens by its chance; the last act at the
 *      fall is certain and is used up. It goes at the one who struck or at the member itself, as the
 *      command's targets say. A unit that is not itself does nothing but its last act.
 * Entry: the unit, the event: 0 the fall, 1 the start, 2 a blow. Exit: nothing.
 */
void QueueSupportReactions(s32 unit, s32 event)
{
    s32 targets;
    s32 priority;
    s32 flags;
    Choice choice;
    s32 chance;
    s32 first;
    s32 j;
    s32 i;
    Reaction *reactions;

    if (event && battleScriptVars.battleActors[unit].statuses & 0x82804C44) {
    } else if (unit < PARTY && !(battleScriptVars.battleActors[unit].flags & 0x10)) {
        reactions = memberBattleRecords[unit].reactions;
        for (i = 0; i < 8; i++) {
            first = event * 3 + 1;
            for (j = 0; j < 3; j++) {
                if (reactions[i].event == first + j) {
                    chance = reactions[i].chance;
                    if (chance) {
                        if (!event) {
                            chance = 100;
                            reactions[i].chance--;
                        }
                        if (BattleRandomBelow(100) < chance) {
                            flags = GetReactionCommand(unit, j, reactions[i].param, &choice);
                            if (flags & 2) {
                                targets = battleScriptVars.battleActors[unit].lastActors;
                            } else {
                                targets = 1 << unit;
                            }
                            switch (event) {
                            case 0:
                                priority = 0;
                                targets &= 0xF;
                                break;
                            case 1:
                                priority = 1;
                                targets = 0;
                                battleWork.actorTimers[unit].flags |= 4;
                                break;
                            case 2:
                                priority = 1;
                            }
                            QueueBattleCommand(unit, priority, choice.command, choice.argument, targets);
                        }
                    }
                }
            }
        }
    }
}
