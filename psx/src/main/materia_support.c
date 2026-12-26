/* The support materia: what each does to the commands, spells and summons of the materia it is joined
 * with. */
#include "materia.h"

#define MOST_COST_STEPS 5

/*
 * @routine main 800184C0 LinkFirstOrLastAction
 * WHAT IT DOES: Applies a support materia that makes the member act by himself with the partner's
 *      commands or spells.
 * HOW: The partner's kind says what is added: 6 its own commands, 8 any command, 9 its best spell,
 *      10 any spell, 11 its summon, 12 any summon. With commands the event's number is one higher.
 * Entry: the support materia, which nothing uses, its level, the partner. Exit: the reactions.
 */
void LinkFirstOrLastAction(u8 support, u8 level, s32 partner)
{
    u8 id = partner;
    s32 ap = (u32)partner >> 8;
    u8 kind = materia_records[id].kind & 0xF;

    reaction_event_step = 0;
    switch (kind) {
    case 6:
        reaction_event_step = 1;
        AddLinkedCommand(level, id, ap);
        break;
    case 8:
        reaction_event_step = 1;
        AddLinkedMasterAction(level, 253);
        break;
    case 9:
        AddLinkedMagic(level, id, ap);
        break;
    case 10:
        AddLinkedMasterAction(level, 254);
        break;
    case 11:
        AddLinkedSummon(level, id, ap);
        break;
    case 12:
        AddLinkedMasterAction(level, 255);
        break;
    }
}

/*
 * @routine main 800185A8 AddLinkedMasterAction
 * WHAT IT DOES: Adds a reaction: when the event comes, the member does this.
 * HOW: Nothing happens when all eight are taken. The chance is the support materia's value for its level.
 * Entry: the support materia's level, the command or spell; 253 to 255 stand for any of a sort. Exit:
 *      one reaction more.
 */
void AddLinkedMasterAction(u8 level, u8 command)
{
    if (reaction_count != REACTIONS) {
        member_stats->reactions[reaction_count].event = reaction_event + reaction_event_step;
        member_stats->reactions[reaction_count].param = command;
        member_stats->reactions[reaction_count++].chance = support_level_values[level - 1];
    }
}

/*
 * @routine main 80018630 AddLinkedCommand
 * WHAT IT DOES: Adds reactions with the commands that a command materia gives.
 * HOW: Only commands that need no choice are taken: 5, 6 and 8 to 12 as the first, 7 and 17 as the
 *      second. The member must have the command already.
 * Entry: the support materia's level, the partner and its AP. Exit: the reactions.
 */
void AddLinkedCommand(u8 level, u8 id, s32 ap)
{
    s32 at;

    GetMateriaLevel(id, ap);
    switch (materia_records[id].value[0]) {
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        at = FindCollectedCommand(materia_records[id].value[0]);
        if (at != NOT_FOUND && reaction_count != REACTIONS) {
            member_stats->reactions[reaction_count].event = reaction_event + reaction_event_step;
            member_stats->reactions[reaction_count].param = materia_records[id].value[0];
            member_stats->reactions[reaction_count++].chance = support_level_values[level - 1];
        }
        break;
    }
    switch (materia_records[id].value[1]) {
    case 7:
    case 17:
        at = FindCollectedCommand(materia_records[id].value[1]);
        if (at != NOT_FOUND && reaction_count != REACTIONS) {
            member_stats->reactions[reaction_count].event = reaction_event + reaction_event_step;
            member_stats->reactions[reaction_count].param = materia_records[id].value[1];
            member_stats->reactions[reaction_count++].chance = support_level_values[level - 1];
        }
        break;
    }
}

/*
 * @routine main 80018834 AddLinkedMagic
 * WHAT IT DOES: Adds a reaction with the best spell of a magic materia.
 * HOW: Goes down from the materia's level to the first one that gives a spell.
 * Entry: the support materia's level, the partner and its AP. Exit: the reactions.
 */
void AddLinkedMagic(u8 level, u8 id, s32 ap)
{
    s32 i;

    for (i = GetMateriaLevel(id, ap); i > 0; i--) {
        if (materia_records[id].value[i - 1] != NOTHING) {
            if (reaction_count != REACTIONS) {
                member_stats->reactions[reaction_count].event = reaction_event + reaction_event_step;
                member_stats->reactions[reaction_count].param = materia_records[id].value[i - 1];
                member_stats->reactions[reaction_count++].chance = support_level_values[level - 1];
            }
            break;
        }
    }
}

/*
 * @routine main 80018934 AddLinkedSummon
 * WHAT IT DOES: Adds a reaction with the summon of a summon materia.
 * HOW: The summon is the materia's first value.
 * Entry: the support materia's level, the partner and its AP. Exit: the reactions.
 */
void AddLinkedSummon(u8 level, u8 id, s32 ap)
{
    GetMateriaLevel(id, ap);
    if (reaction_count != REACTIONS) {
        member_stats->reactions[reaction_count].event = reaction_event + reaction_event_step;
        member_stats->reactions[reaction_count].param = materia_records[id].value[0];
        member_stats->reactions[reaction_count++].chance = support_level_values[level - 1];
    }
}

/*
 * @routine main 80018A04 RaiseSummonTurbo
 * WHAT IT DOES: Raises the cost of the summons that a summon materia gives.
 * HOW: The upper three bits of a line's link count the steps, five at most.
 * Entry: the support materia's level, the partner and its AP. Exit: the spell lines.
 */
void RaiseSummonTurbo(u8 level, u8 id, s32 ap)
{
    s32 i;
    s32 spell;
    s32 steps;

    for (i = GetMateriaLevel(id, ap); i > 0; i--) {
        spell = materia_records[id].value[i - 1];
        steps = ((member_stats->spells[spell].link & 0xE0) >> 5) + level;
        if (steps > MOST_COST_STEPS) {
            steps = MOST_COST_STEPS;
        }
        member_stats->spells[spell].link = (member_stats->spells[spell].link & 0x1F) | ((steps & 7) << 5);
    }
}

/*
 * @routine main 80018AB0 RaiseAllSummonsTurbo
 * WHAT IT DOES: Raises the cost of all summons.
 * HOW: As for one summon, over the sixteen lines behind the magic.
 * Entry: the support materia's level. Exit: the spell lines.
 */
void RaiseAllSummonsTurbo(u8 level)
{
    s32 i;
    s32 steps;

    for (i = 0; i < SUMMON_LINES; i++) {
        steps = ((member_stats->spells[i + SPELL_LINES].link & 0xE0) >> 5) + level;
        if (steps > MOST_COST_STEPS) {
            steps = MOST_COST_STEPS;
        }
        member_stats->spells[i + SPELL_LINES].link = (member_stats->spells[i + SPELL_LINES].link & 0x1F) | ((steps & 7) << 5);
    }
}

/*
 * @routine main 80018B14 RaiseAllMagicTurbo
 * WHAT IT DOES: Raises the cost of all magic the member has.
 * HOW: Looks every spell up in the list of those the materia gave.
 * Entry: the support materia's level. Exit: the new spells' links.
 */
void RaiseAllMagicTurbo(u8 level)
{
    s32 i;
    s32 at;
    s32 steps;

    for (i = 0; i < SPELL_LINES; i++) {
        at = FindCollectedSpell(i);
        if (at != NOT_FOUND) {
            steps = ((new_spells[at].link & 0xE0) >> 5) + level;
            if (steps > MOST_COST_STEPS) {
                steps = MOST_COST_STEPS;
            }
            new_spells[at].link = (new_spells[at].link & 0x1F) | ((steps & 7) << 5);
        }
    }
}

/*
 * @routine main 80018BB8 RaiseMagicTurbo
 * WHAT IT DOES: Raises the cost of the spells that a magic materia gives.
 * HOW: Goes over the spells up to the materia's level.
 * Entry: the support materia's level, the partner and its AP. Exit: the new spells' links.
 */
void RaiseMagicTurbo(u8 level, u8 id, s32 ap)
{
    s32 i;
    s32 at;
    s32 steps;

    for (i = GetMateriaLevel(id, ap); i > 0; i--) {
        at = FindCollectedSpell(materia_records[id].value[i - 1]);
        if (at != NOT_FOUND) {
            steps = ((new_spells[at].link & 0xE0) >> 5) + level;
            if (steps > MOST_COST_STEPS) {
                steps = MOST_COST_STEPS;
            }
            new_spells[at].link = (new_spells[at].link & 0x1F) | ((steps & 7) << 5);
        }
    }
}

/*
 * @routine main 80018C94 RaiseTurboLevel
 * WHAT IT DOES: Applies the support materia with effect 88, which makes spells dearer.
 * HOW: The partner's kind says which spells: 9 its own, 10 all magic, 11 its summon, 12 all summons.
 * Entry: the support materia's level, the partner. Exit: nothing.
 */
void RaiseTurboLevel(u8 level, s32 partner)
{
    u8 id = partner;
    s32 ap = (u32)partner >> 8;
    u8 kind = materia_records[id].kind & 0xF;

    switch (kind) {
    case 9:
        RaiseMagicTurbo(level, id, ap);
        break;
    case 10:
        RaiseAllMagicTurbo(level);
        break;
    case 11:
        RaiseSummonTurbo(level, id, ap);
        break;
    case 12:
        RaiseAllSummonsTurbo(level);
        break;
    }
}

/*
 * @routine main 80018D4C AddBonusFlagToLinked
 * WHAT IT DOES: Marks what the partner gives with the bit of a support materia.
 * HOW: The partner's kind says what is marked: 6 its commands, 8 all commands, 9 its spells, 10 all
 *      magic, 11 its summon, 12 all summons.
 * Entry: the partner; the bit in support_link_bit. Exit: nothing.
 */
void AddBonusFlagToLinked(s32 partner)
{
    u8 id = partner;
    s32 ap = (u32)partner >> 8;
    u8 kind = materia_records[id].kind & 0xF;

    switch (kind) {
    case 6:
        AddCommandBonusFlag(id, ap);
        break;
    case 8:
        AddAllCommandsBonusFlag();
        break;
    case 9:
        AddMagicBonusFlag(id, ap);
        break;
    case 10:
        AddAllMagicBonusFlag();
        break;
    case 11:
        AddSummonBonusFlag(id, ap);
        break;
    case 12:
        AddAllSummonsBonusFlag();
        break;
    }
}

/*
 * @routine main 80018E18 AddSummonBonusFlag
 * WHAT IT DOES: Marks the summons of a summon materia with a support materia's bit.
 * HOW: Goes over the values up to the materia's level.
 * Entry: the materia and its AP; the bit in support_link_bit. Exit: the spell lines.
 */
void AddSummonBonusFlag(u8 id, s32 ap)
{
    s32 i;
    s32 spell;

    for (i = GetMateriaLevel(id, ap); i > 0; i--) {
        spell = materia_records[id].value[i - 1];
        member_stats->spells[spell].link |= support_link_bit;
    }
}

/*
 * @routine main 80018E90 AddAllSummonsBonusFlag
 * WHAT IT DOES: Marks all summons with a support materia's bit.
 * HOW: The sixteen lines behind the magic.
 * Entry: the bit in support_link_bit. Exit: the spell lines.
 */
void AddAllSummonsBonusFlag(void)
{
    s32 i;

    for (i = 0; i < SUMMON_LINES; i++) {
        member_stats->spells[i + SPELL_LINES].link |= support_link_bit;
    }
}

/*
 * @routine main 80018ECC AddCommandBonusFlag
 * WHAT IT DOES: Marks the commands of a command materia with a support materia's bit.
 * HOW: The first command always, the second only when it is 7 or 17.
 * Entry: the materia, its AP, which nothing uses; the bit in support_link_bit. Exit: the new commands.
 */
void AddCommandBonusFlag(u8 id, s32 ap)
{
    s32 at;

    at = FindCollectedCommand(materia_records[id].value[0]);
    if (at != NOT_FOUND) {
        new_commands[at].link |= support_link_bit;
    }
    switch (materia_records[id].value[1]) {
    case 7:
    case 17:
        at = FindCollectedCommand(materia_records[id].value[1]);
        if (at != NOT_FOUND) {
            new_commands[at].link |= support_link_bit;
        }
        break;
    }
}

/*
 * @routine main 80018FC0 AddAllCommandsBonusFlag
 * WHAT IT DOES: Marks all commands with a support materia's bit.
 * HOW: Looks each of the sixteen up by its number, so an empty line marks the first empty one.
 * Entry: the bit in support_link_bit. Exit: the new commands.
 */
void AddAllCommandsBonusFlag(void)
{
    s32 i;
    s32 at;

    for (i = 0; i < COMMAND_LINES; i++) {
        at = FindCollectedCommand(new_commands[i].id);
        if (at != NOT_FOUND) {
            new_commands[at].link |= support_link_bit;
        }
    }
}

/*
 * @routine main 80019064 AddAllMagicBonusFlag
 * WHAT IT DOES: Marks all magic the member has with a support materia's bit.
 * HOW: Looks every spell up in the list of those the materia gave.
 * Entry: the bit in support_link_bit. Exit: the new spells.
 */
void AddAllMagicBonusFlag(void)
{
    s32 i;
    s32 at;

    for (i = 0; i < SPELL_LINES; i++) {
        at = FindCollectedSpell(i);
        if (at != NOT_FOUND) {
            new_spells[at].link |= support_link_bit;
        }
    }
}

/*
 * @routine main 800190E8 AddMagicBonusFlag
 * WHAT IT DOES: Marks the spells of a magic materia with a support materia's bit.
 * HOW: Goes over the spells up to the materia's level.
 * Entry: the materia and its AP; the bit in support_link_bit. Exit: the new spells.
 */
void AddMagicBonusFlag(u8 id, s32 ap)
{
    s32 i;
    s32 at;

    for (i = GetMateriaLevel(id, ap); i > 0; i--) {
        at = FindCollectedSpell(materia_records[id].value[i - 1]);
        if (at != NOT_FOUND) {
            new_spells[at].link |= support_link_bit;
        }
    }
}

/*
 * @routine main 800191A0 AddQuadraUses
 * WHAT IT DOES: Applies the support materia with effect 99, which lets a spell work four times.
 * HOW: The partner's kind says which spells: 9 its own, 10 all magic, 11 its summon, 12 all summons.
 * Entry: the support materia, which nothing uses, its level, the partner. Exit: nothing.
 */
void AddQuadraUses(u8 support, u8 level, s32 partner)
{
    u8 id = partner;
    s32 ap = (u32)partner >> 8;
    u8 kind = materia_records[id].kind & 0xF;

    switch (kind) {
    case 9:
        AddMagicQuadra(level, id, ap);
        break;
    case 10:
        AddAllMagicQuadra(level);
        break;
    case 11:
        AddSummonQuadra(level, id, ap);
        break;
    case 12:
        AddAllSummonsQuadra(level);
        break;
    }
}

/*
 * @routine main 80019254 AddMagicQuadra
 * WHAT IT DOES: Lets the spells of a magic materia work four times.
 * HOW: Counts the support materia and adds its level to the times it can be used.
 * Entry: the support materia's level, the partner and its AP. Exit: the new spells.
 */
void AddMagicQuadra(u8 level, u8 id, s32 ap)
{
    s32 i;
    s32 at;

    for (i = GetMateriaLevel(id, ap); i > 0; i--) {
        at = FindCollectedSpell(materia_records[id].value[i - 1]);
        if (at != NOT_FOUND) {
            new_spells[at].quadraTimes++;
            new_spells[at].quadraUses += level;
        }
    }
}

/*
 * @routine main 80019338 AddAllMagicQuadra
 * WHAT IT DOES: Lets all magic work four times.
 * HOW: As for one materia, over the whole list.
 * Entry: the support materia's level. Exit: the new spells.
 */
void AddAllMagicQuadra(u8 level)
{
    s32 i;

    for (i = 0; i < SPELL_LINES; i++) {
        new_spells[i].quadraTimes += 1;
        new_spells[i].quadraUses += level;
    }
}

/*
 * @routine main 8001937C AddSummonQuadra
 * WHAT IT DOES: Lets the summon of a summon materia work four times.
 * HOW: The summons have tables of their own.
 * Entry: the support materia's level, the partner, its AP, which nothing uses. Exit: the two tables.
 */
void AddSummonQuadra(u8 level, u8 id, s32 ap)
{
    s32 summon;

    summon = materia_records[id].value[0] - SPELL_LINES;
    summon_quadra_times[summon]++;
    summon_quadra_uses[summon] += level;
}

/*
 * @routine main 800193F4 AddAllSummonsQuadra
 * WHAT IT DOES: Lets all summons work four times.
 * HOW: As for one, over the sixteen summons.
 * Entry: the support materia's level. Exit: the two tables.
 */
void AddAllSummonsQuadra(u8 level)
{
    s32 i;

    for (i = 0; i < SUMMON_LINES; i++) {
        summon_quadra_times[i]++;
        summon_quadra_uses[i] += level;
    }
}

/*
 * @routine main 80019440 AddAllTargetUses
 * WHAT IT DOES: Applies the support materia with effect 81, which lets magic reach all targets.
 * HOW: The partner's kind says which spells: 9 its own, 10 all magic. Summons are left alone.
 * Entry: the support materia, which nothing uses, its level, the partner. Exit: nothing.
 */
void AddAllTargetUses(u8 support, u8 level, s32 partner)
{
    u8 id = partner;
    s32 ap = (u32)partner >> 8;
    u8 kind = materia_records[id].kind & 0xF;

    switch (kind) {
    case 9:
        AddMagicTargetUses(level, id, ap);
        break;
    case 10:
        AddAllMagicTargetUses(level);
        break;
    }
}

/*
 * @routine main 800194BC AddAllMagicTargetUses
 * WHAT IT DOES: Lets all magic the member has reach all targets a few times more.
 * HOW: Adds the level to the uses of every spell found.
 * Entry: the support materia's level. Exit: the new spells.
 */
void AddAllMagicTargetUses(u8 level)
{
    s32 i;
    s32 at;

    for (i = 0; i < SPELL_LINES; i++) {
        at = FindCollectedSpell(i);
        if (at != NOT_FOUND) {
            new_spells[at].uses += level;
        }
    }
}

/*
 * @routine main 80019544 AddMagicTargetUses
 * WHAT IT DOES: Lets the spells of a magic materia reach all targets a few times more.
 * HOW: Adds the level to the uses of each spell up to the materia's level.
 * Entry: the support materia's level, the partner and its AP. Exit: the new spells.
 */
void AddMagicTargetUses(u8 level, u8 id, s32 ap)
{
    s32 i;
    s32 at;

    for (i = GetMateriaLevel(id, ap); i > 0; i--) {
        at = FindCollectedSpell(materia_records[id].value[i - 1]);
        if (at != NOT_FOUND) {
            new_spells[at].uses += level;
        }
    }
}

/*
 * @routine main 80019608 FindCollectedCommand
 * WHAT IT DOES: Finds a command among those the materia gave.
 * HOW: Looks through the sixteen lines.
 * Entry: the command. Exit: its line, or -1.
 */
s32 FindCollectedCommand(u8 command)
{
    s32 i;

    for (i = 0; i < COMMAND_LINES; i++) {
        if (new_commands[i].id == command) {
            return i;
        }
    }
    return NOT_FOUND;
}

/*
 * @routine main 8001964C FindCollectedSpell
 * WHAT IT DOES: Finds a spell among those the materia gave.
 * HOW: Looks through the 56 lines.
 * Entry: the spell. Exit: its line, or -1.
 */
s32 FindCollectedSpell(u8 spell)
{
    s32 i;

    for (i = 0; i < SPELL_LINES; i++) {
        if (new_spells[i].id == spell) {
            return i;
        }
    }
    return NOT_FOUND;
}
