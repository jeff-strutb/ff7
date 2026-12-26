#include "game.h"

/* WHAT IT DOES: Picks at random one of seven commands that a support materia can start.
 * HOW: Reads it from a table.
 * Entry: nothing.
 * Exit: the number of the command. */
/* @implements 0x005C8C00 ff7 PickRandomCommand */
int PickRandomCommand(void)
{
    int theCommand;
    int place;

    place = BattleRandomBelow(7);
    theCommand = randomCommands[place];
    return theCommand;
}

/* WHAT IT DOES: Picks at random one of the 54 first spells.
 * HOW: Draws a number from 0 to 53.
 * Entry: nothing.
 * Exit: the number of the spell. */
/* @implements 0x005C8C2D ff7 PickRandomMagic */
int PickRandomMagic(void)
{
    int spell;

    spell = BattleRandomBelow(54);
    return spell;
}

/* WHAT IT DOES: Picks at random one of the sixteen summons.
 * HOW: Draws a number from 56 to 71.
 * Entry: nothing.
 * Exit: the number of its attack. */
/* @implements 0x005C8C4A ff7 PickRandomSummon */
int PickRandomSummon(void)
{
    int summon;

    summon = BattleRandomBelow(16) + 56;
    return summon;
}

/* WHAT IT DOES: Lets the support materia of a party member act by themselves: final attack,
 *      sneak attack or counter.
 * HOW: Goes through the eight reactions of the member. A final attack always works but has a
 *      number of uses; the others work with a chance in percent. Actions against enemies go to
 *      the last attacker, others to the member itself; a sneak attack chooses its target later
 *      and brings a message. Final attacks get priority 0, the rest priority 1. States such as
 *      sleep or stop prevent all but the final attack.
 * Entry: the actor, the occasion: 0 death, 1 start of the battle, 2 a hit. Enemies are ignored.
 * Exit: nothing. */
/* @implements 0x005C8C6A ff7 QueueSupportReactions */
void QueueSupportReactions(int actor, int occasion)
{
    int theTargets;
    int priorityHere;
    int targetFlags;
    int theCommand;
    int thisArgument;
    int ownChance;
    int firstKind;
    int j;
    int place;
    SupportReaction *reactions;

    if (occasion && battleActors[actor].statuses & ~0x7d7fb3bb) {
    } else if (actor < 3 && !(battleActors[actor].flags & 0x10)) {
        reactions = (SupportReaction *)(actor * 0x440 + (int)memberReactions);
        for (place = 0; place < 8; place++) {
            firstKind = occasion * 3 + 1;
            for (j = 0; j < 3; j++) {
                if (reactions[place].kind == firstKind + j) {
                    ownChance = reactions[place].chanceOrUses;
                    if (ownChance) {
                        if (!occasion) {
                            ownChance = 100;
                            reactions[place].chanceOrUses--;
                        }
                        if (BattleRandomBelow(100) < ownChance) {
                            targetFlags = GetReactionCommand(actor, j, reactions[place].linkedAction, (ReactionCommand *)&theCommand);
                            if (targetFlags & 2) {
                                theTargets = battleActors[actor].lastAttacker;
                            } else {
                                theTargets = 1 << actor;
                            }
                            switch (occasion) {
                            case 0:
                                priorityHere = 0;
                                theTargets &= 0xf;
                                break;
                            case 1:
                                priorityHere = 1;
                                theTargets = 0;
                                actorTimers[actor].flags |= 4;
                                break;
                            case 2:
                                priorityHere = 1;
                            }
                            QueueBattleCommand(actor, priorityHere, theCommand, thisArgument, theTargets);
                        }
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Turns the materia linked with a support reaction into a command and its
 *      argument.
 * HOW: Kind 0 is a spell, 1 a command, 2 the plain attack. The numbers 253 to 255 choose at
 *      random among commands, spells or summons. Attacks from 56 on become the command for
 *      summons.
 * Entry: the actor, which is not used; the kind, the spell or command, the record to fill.
 * Exit: the target flags; the record holds command and argument. */
/* @implements 0x005C8E5B ff7 GetReactionCommand */
int GetReactionCommand(int actor, int kind, int linked, ReactionCommand *choice)
{
    int theTargetFlags;

    theTargetFlags = 3;
    choice->command = reactionCommands[kind];
    choice->argument = -1;
    if (choice->command != 1) {
        choice->argument = linked;
        if (choice->argument >= 253) {
            choice->argument = ((int (*)())randomChoiceRoutines[linked])();
        }
        if (choice->command == 2) {
            theTargetFlags = attackRecordCosts[choice->argument].targetFlags;
            if (choice->argument >= 56) {
                choice->command = 3;
                choice->argument -= 56;
            }
        } else {
            choice->command = choice->argument;
            choice->argument = -1;
            theTargetFlags = commandRecords[choice->command].targetFlags;
        }
    }
    return theTargetFlags;
}
