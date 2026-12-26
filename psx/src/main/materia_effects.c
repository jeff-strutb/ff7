/* What one materia does by itself. While materia_info_only is set nothing is applied, and the facts go to a
 * record for the menus instead. */
#include "materia.h"

#define MATERIA_COUNTER 13              /* it answers every blow, so it is a reaction */
#define MATERIA_PREEMPTIVE 10
#define MATERIA_ENCOUNTER_LESS 7
#define MATERIA_LONG_RANGE 11
#define MOST_PREEMPTIVE 85

/* The changes a materia makes to the values of its bearer. */
typedef struct {
    /* 0x0 */ s16 value[6];
    /* 0xC */ s16 hpPercent;
    /* 0xE */ s16 mpPercent;
} MateriaChanges;

extern MateriaChanges materia_stat_changes[];

/*
 * @routine main 80019690 ApplyMegaAllMateria
 * WHAT IT DOES: Applies the materia of kind 4, which lets everything reach all targets.
 * HOW: Its level is added to the uses of all magic, and of the commands 5, 6, 9 to 11 and 17. Unless
 *      the first command is 26 it becomes 24, an attack on all.
 * Entry: the materia. Exit: the menus.
 */
void ApplyMegaAllMateria(s32 materia)
{
    u8 id = materia;
    s32 ap = (u32)materia >> 8;
    s32 kind = materia_records[id].kind & 0xF;
    s32 level;
    s32 i;

    if (kind == 4) {
        level = GetMateriaLevel(id, ap);
        for (i = 0; i < SPELL_LINES; i++) {
            if (member_stats->spells[i].id != NOTHING) {
                member_stats->spells[i].uses += level;
            }
        }
        for (i = 0; i < COMMAND_LINES; i++) {
            if (member_stats->commands[i].id != NOTHING) {
                switch (member_stats->commands[i].id) {
                case 5:
                case 6:
                case 9:
                case 10:
                case 11:
                case 17:
                    member_stats->commands[i].allUses += level;
                    break;
                }
            }
        }
        if (member_stats->commands[0].id != 26) {
            WriteMenuCommand(24, 0);
        }
    }
}

/*
 * @routine main 800197B8 ApplyMateria
 * WHAT IT DOES: Applies one materia to the values and commands of a member of the party.
 * HOW: Its changes to the values come first. Then the low half of its kind says which routine does the
 *      rest, and the upper half goes along.
 * Entry: the materia, 255 for an empty slot. Exit: the member's lists, or the record for the menus.
 */
void ApplyMateria(s32 materia)
{
    u8 i;
    u8 id;
    u8 way;
    u8 kind;
    s32 ap;
    MateriaInfo *info;

    if (materia_info_only) {
        info = materia_info;
        for (i = 0; i < 8; i++) {
            info->changes[i] = 0;
        }
    }
    id = materia;
    ap = (u32)materia >> 8;
    if (id == NOTHING) {
        return;
    }
    ApplyMateriaStatChanges(id);
    way = (materia_records[id].kind & 0xF0) >> 4;
    kind = materia_records[id].kind & 0xF;
    switch (kind) {
    case 0:
        ApplyIndependentMateria(way, id, ap);
        break;
    case 1:
        ApplyPartyMateria(way, id, ap);
        break;
    case 2:
        ApplyAttackMateria(way, id, ap);
        break;
    case 3:
        ApplyDoubleCommandMateria(way, id, ap);
        break;
    case 4:
        DescribeMegaAllMateria(id, ap);
        break;
    case 5:
        DescribeSupportMateria(way, id, ap);
        break;
    case 6:
        ApplyCommandMateria(id, ap);
        break;
    case 7:
        ApplyEnemySkillMateria(way, id, ap);
        break;
    case 8:
        ApplyMasterCommandMateria();
        break;
    case 9:
        ApplyMagicMateria(id, ap);
        break;
    case 10:
        ApplyMasterMagicMateria();
        break;
    case 11:
        ApplySummonMateria(id, ap);
        break;
    case 12:
        ApplyMasterSummonMateria();
        break;
    }
}

/*
 * @routine main 80019978 ApplyMateriaStatChanges
 * WHAT IT DOES: Adds the changes that a materia makes to strength, vitality, magic, spirit, dexterity,
 *      luck, HP and MP.
 * HOW: The materia names a row of a table; 255 is none. For the menus the row is copied.
 * Entry: the materia. Exit: the sums, or the record for the menus.
 */
void ApplyMateriaStatChanges(u8 id)
{
    MateriaInfo *info;

    if (!materia_info_only) {
        if (materia_records[id].changes != NOTHING) {
            stat_changes[0] += materia_stat_changes[materia_records[id].changes].value[0];
            stat_changes[1] += materia_stat_changes[materia_records[id].changes].value[1];
            stat_changes[2] += materia_stat_changes[materia_records[id].changes].value[2];
            stat_changes[3] += materia_stat_changes[materia_records[id].changes].value[3];
            stat_changes[4] += materia_stat_changes[materia_records[id].changes].value[4];
            stat_changes[5] += materia_stat_changes[materia_records[id].changes].value[5];
            stat_percents[8] += materia_stat_changes[materia_records[id].changes].hpPercent;
            stat_percents[9] += materia_stat_changes[materia_records[id].changes].mpPercent;
        }
    } else {
        if (materia_records[id].changes != NOTHING) {
            info = materia_info;
            info->changes[0] = materia_stat_changes[materia_records[id].changes].value[0];
            info->changes[1] = materia_stat_changes[materia_records[id].changes].value[1];
            info->changes[2] = materia_stat_changes[materia_records[id].changes].value[2];
            info->changes[3] = materia_stat_changes[materia_records[id].changes].value[3];
            info->changes[4] = materia_stat_changes[materia_records[id].changes].value[4];
            info->changes[5] = materia_stat_changes[materia_records[id].changes].value[5];
            info->changes[6] = materia_stat_changes[materia_records[id].changes].hpPercent;
            info->changes[7] = materia_stat_changes[materia_records[id].changes].mpPercent;
        }
    }
}

/*
 * @routine main 80019D1C ApplyAttackMateria
 * WHAT IT DOES: Applies a materia of kind 2, which puts another command in the attack's place.
 * HOW: Only way 1 does something.
 * Entry: the way, the materia and its AP. Exit: nothing.
 */
void ApplyAttackMateria(u8 way, u8 id, s32 ap)
{
    s32 level;

    level = GetMateriaLevel(id, ap);
    switch (way) {
    case 1:
        ReplaceAttackCommand(level, id);
        break;
    }
}

/*
 * @routine main 80019D74 ApplyVariantThreeMateria
 * WHAT IT DOES: Applies the independent materia of way 3.
 * HOW: Only materia 11 is known here.
 * Entry: the level, the materia. Exit: nothing.
 */
void ApplyVariantThreeMateria(u8 level, u8 id)
{
    switch (id) {
    case MATERIA_LONG_RANGE:
        ApplyLongRangeMateria(level);
        break;
    }
}

/*
 * @routine main 80019DA0 ApplyCounterAttackMateria
 * WHAT IT DOES: Adds the reaction of materia 13: a blow is answered with command 9.
 * HOW: The chance is the materia's value for its level.
 * Entry: the level, the materia. Exit: one reaction more, or 18 as the effect for the menus.
 */
void ApplyCounterAttackMateria(u8 level, u8 id)
{
    if (!materia_info_only) {
        if (reaction_count != REACTIONS) {
            member_stats->reactions[reaction_count].event = 9;
            member_stats->reactions[reaction_count].param = 9;
            member_stats->reactions[reaction_count++].chance = materia_records[id].value[level];
        }
    } else {
        materia_effect_kind = 18;
    }
}

/*
 * @routine main 80019E4C ApplyLongRangeMateria
 * WHAT IT DOES: Applies materia 11.
 * HOW: Sets bit 2 of the member's flags.
 * Entry: the level, which nothing uses. Exit: the flag, or 18 as the effect for the menus.
 */
void ApplyLongRangeMateria(u8 level)
{
    if (!materia_info_only) {
        member_stats->flags |= 4;
    } else {
        materia_effect_kind = 18;
    }
}

/*
 * @routine main 80019E84 ReplaceAttackCommand
 * WHAT IT DOES: Puts the best command of a materia in the attack's place.
 * HOW: Goes down from the level to the first that gives a command. For the menus all five are listed
 *      and the one in use is marked, which at the last level is one place earlier.
 * Entry: the level, the materia. Exit: the first command, or the record for the menus and effect 19.
 */
void ReplaceAttackCommand(u8 level, u8 id)
{
    s32 i;
    MateriaInfo *info;

    if (!materia_info_only) {
        for (i = level - 1; i > 0; i--) {
            if (materia_records[id].value[i] != NOTHING) {
                break;
            }
        }
        new_commands[0].id = materia_records[id].value[i];
    } else {
        info = materia_info;
        for (i = 0; i < 5; i++) {
            info->effects[i].id = materia_records[id].value[i];
            info->effects[i].amount = 0;
        }
        if (info->levelCount == level) {
            info->effects[level - 2].amount = 1;
        } else {
            info->effects[level - 1].amount = 1;
        }
        materia_effect_kind = 19;
    }
}

/*
 * @routine main 80019F90 ApplyDoubleCommandMateria
 * WHAT IT DOES: Applies a materia of kind 3, which lets magic, summons or items be used twice in a turn.
 * HOW: Command 21 stands for magic and 22 for summons. They are only noted, and the plain command is
 *      added when it is missing; the name is changed at the end. Command 23 replaces the items' one.
 * Entry: the way, which nothing uses, the materia and its AP. Exit: the new commands, or the record for
 *      the menus and effect 14.
 */
void ApplyDoubleCommandMateria(u8 way, u8 id, s32 ap)
{
    s32 level;
    s32 at;
    MateriaInfo *info;

    level = GetMateriaLevel(id, ap);
    if (!materia_info_only) {
        switch (materia_records[id].value[0]) {
        case 21:
            magic_command_state = 2;
            at = FindCollectedCommand(2);
            if (at == NOT_FOUND) {
                new_commands[CollectCommand(2)].allUses = level;
            } else {
                new_commands[at].id = 2;
                new_commands[at].allUses = level;
            }
            break;
        case 22:
            summon_command_state = 2;
            at = FindCollectedCommand(3);
            if (at == NOT_FOUND) {
                new_commands[CollectCommand(3)].allUses = level;
            } else {
                new_commands[at].id = 3;
                new_commands[at].allUses = level;
            }
            break;
        case 23:
            at = FindCollectedCommand(4);
            new_commands[at].id = materia_records[id].value[0];
            new_commands[at].allUses = level;
            break;
        }
    } else {
        materia_effect_kind = 14;
        info = materia_info;
        info->effects[0].id = materia_records[id].value[0];
        info->effects[0].amount = level;
    }
}

/*
 * @routine main 8001A174 DescribeSupportMateria
 * WHAT IT DOES: Tells the menus what a support materia does.
 * HOW: Way 2 has its values in tens, way 3 has its level.
 * Entry: the way, the materia and its AP. Exit: nothing.
 */
void DescribeSupportMateria(u8 way, u8 id, s32 ap)
{
    switch (way) {
    case 2:
        DescribePercentSupport(id, ap);
        break;
    case 3:
        DescribeUsesSupport(id, ap);
        break;
    }
}

/*
 * @routine main 8001A1C8 DescribeUsesSupport
 * WHAT IT DOES: Tells the menus the effect and level of a support materia of way 3.
 * HOW: The effects 81 and 99 are counted in uses, 87 is a chance.
 * Entry: the materia and its AP. Exit: the record for the menus and effect 15 or 16.
 */
void DescribeUsesSupport(u8 id, s32 ap)
{
    s32 level;
    MateriaInfo *info;

    level = GetMateriaLevel(id, ap);
    if (materia_info_only) {
        info = materia_info;
        info->effects[0].id = materia_records[id].value[0];
        info->effects[0].amount = level;
        switch (materia_records[id].value[0]) {
        case 81:
            materia_effect_kind = 15;
            break;
        case 99:
            materia_effect_kind = 15;
            break;
        case 87:
            materia_effect_kind = 16;
            break;
        }
    }
}

/*
 * @routine main 8001A280 DescribePercentSupport
 * WHAT IT DOES: Tells the menus the effect of a support materia of way 2.
 * HOW: The amount is ten for each level. The effects 84 and 85 are counted in uses, the others not.
 * Entry: the materia and its AP. Exit: the record for the menus and effect 15 or 16.
 */
void DescribePercentSupport(u8 id, s32 ap)
{
    s32 level;
    MateriaInfo *info;

    level = GetMateriaLevel(id, ap);
    if (materia_info_only) {
        info = materia_info;
        info->effects[0].id = materia_records[id].value[0];
        info->effects[0].amount = level * 10;
        switch (materia_records[id].value[0]) {
        case 100:
            materia_effect_kind = 16;
            break;
        case 88:
            materia_effect_kind = 16;
            break;
        case 89:
            materia_effect_kind = 16;
            break;
        case 90:
            materia_effect_kind = 16;
            break;
        case 86:
            materia_effect_kind = 16;
            break;
        case 92:
            materia_effect_kind = 16;
            break;
        case 93:
            materia_effect_kind = 16;
            break;
        case 94:
            materia_effect_kind = 16;
            break;
        case 95:
            materia_effect_kind = 16;
            break;
        case 84:
            materia_effect_kind = 15;
            break;
        case 85:
            materia_effect_kind = 15;
            break;
        }
    }
}

/*
 * @routine main 8001A384 DescribeMegaAllMateria
 * WHAT IT DOES: Tells the menus what a materia of kind 4 does.
 * HOW: Applying it is left to a routine that runs when the lists are complete.
 * Entry: the materia and its AP. Exit: effect 11 for the menus.
 */
void DescribeMegaAllMateria(u8 id, s32 ap)
{
    GetMateriaLevel(id, ap);
    if (materia_info_only) {
        materia_effect_kind = 11;
    }
}

/*
 * @routine main 8001A3B8 ApplyEnemySkillMateria
 * WHAT IT DOES: Gives the member the enemy skills that the materia has learned.
 * HOW: Instead of AP this materia has a bit for each of the 24 skills. Their attacks begin at 72.
 * Entry: the way and the materia, which nothing uses, the skills. Exit: the spell lines from 72 on and
 *      command 13, or effect 8 for the menus.
 */
void ApplyEnemySkillMateria(u8 way, u8 id, s32 ap)
{
    s32 i;
    s32 learned;

    if (!materia_info_only) {
        learned = ap & 0xFFFFFF;
        for (i = 0; i < 24; i++) {
            if (learned & 1) {
                WriteMagicEntry(i, i + FIRST_ENEMY_SKILL, i + FIRST_ENEMY_SKILL);
            }
            learned >>= 1;
        }
        CollectCommand(13);
    } else {
        materia_effect_kind = 8;
    }
}

/*
 * @routine main 8001A440 ApplyMasterCommandMateria
 * WHAT IT DOES: Gives the member all commands that command materia have.
 * HOW: The commands 5 to 7 and 9 to 12.
 * Entry: nothing. Exit: the new commands, or effect 5 for the menus.
 */
void ApplyMasterCommandMateria(void)
{
    if (!materia_info_only) {
        CollectCommand(5);
        CollectCommand(6);
        CollectCommand(7);
        CollectCommand(9);
        CollectCommand(10);
        CollectCommand(11);
        CollectCommand(12);
    } else {
        materia_effect_kind = 5;
    }
}

/*
 * @routine main 8001A4A8 ApplyMasterMagicMateria
 * WHAT IT DOES: Gives the member all magic.
 * HOW: Adds the 56 spells and the command for them.
 * Entry: nothing. Exit: the new spells and commands, or effect 6 for the menus.
 */
void ApplyMasterMagicMateria(void)
{
    s32 i;

    if (!materia_info_only) {
        for (i = 0; i < SPELL_LINES; i++) {
            CollectSpell(i);
        }
        CollectCommand(2);
        if (!magic_command_state) {
            magic_command_state = 1;
        }
    } else {
        materia_effect_kind = 6;
    }
}

/*
 * @routine main 8001A518 ApplyMasterSummonMateria
 * WHAT IT DOES: Gives the member all summons, as often as wanted.
 * HOW: 255 uses mean no end. The spell lines are filled at once, then the command is added.
 * Entry: nothing. Exit: the summons and commands, or effect 7 for the menus.
 */
void ApplyMasterSummonMateria(void)
{
    s32 i;

    if (!materia_info_only) {
        for (i = 0; i < SUMMON_LINES; i++) {
            summon_uses[i] = 255;
        }
        for (i = SPELL_LINES; i < SPELL_LINES + SUMMON_LINES; i++) {
            WriteMagicEntry(i - SPELL_LINES, i, i);
        }
        CollectCommand(3);
        if (!summon_command_state) {
            summon_command_state = 1;
        }
    } else {
        materia_effect_kind = 7;
    }
}

/*
 * @routine main 8001A5B4 ApplyIndependentMateria
 * WHAT IT DOES: Applies an independent materia.
 * HOW: The way says which routine: 0 a flag, 2 a percentage by level, 4 the best percentage reached,
 *      3 a special one.
 * Entry: the way, the materia and its AP. Exit: nothing.
 */
void ApplyIndependentMateria(u8 way, u8 id, s32 ap)
{
    s32 level;

    level = GetMateriaLevel(id, ap);
    switch (way) {
    case 0:
        ApplyFlagMateria(id, ap);
        break;
    case 2:
        ApplyPercentMateria(id, ap);
        break;
    case 4:
        ApplyCoverMateria(id, ap);
        break;
    case 3:
        ApplyVariantThreeMateria(level, id);
        break;
    }
}

/*
 * @routine main 8001A684 ApplyFlagMateria
 * WHAT IT DOES: Applies the independent materia that only set a flag.
 * HOW: Effect 98 changes HP and MP over, bit 3. Effect 12 is bit 0, which the party keeps for the time
 *      under water.
 * Entry: the materia and its AP. Exit: the member's flags, or effect 17 for the menus.
 */
void ApplyFlagMateria(u8 id, s32 ap)
{
    GetMateriaLevel(id, ap);
    if (!materia_info_only) {
        if (materia_records[id].value[0] == 98) {
            member_stats->flags |= 8;
        }
        if (materia_records[id].value[0] == 12) {
            member_stats->flags |= 1;
        }
    } else {
        if (materia_records[id].value[0] == 98) {
            materia_effect_kind = 17;
        }
        if (materia_records[id].value[0] == 12) {
            materia_effect_kind = 17;
        }
    }
}

/*
 * @routine main 8001A780 ApplyPercentMateria
 * WHAT IT DOES: Applies the independent materia that raise one of the member's values.
 * HOW: The first value says which percentage, the one for the level how much. Materia 13 is a reaction.
 * Entry: the materia and its AP. Exit: the percentages, or the record for the menus and effect 4.
 */
void ApplyPercentMateria(u8 id, s32 ap)
{
    s32 level;
    MateriaInfo *info;

    level = GetMateriaLevel(id, ap);
    if (id == MATERIA_COUNTER) {
        ApplyCounterAttackMateria(level, id);
    } else if (!materia_info_only) {
        stat_percents[materia_records[id].value[0]] += materia_records[id].value[level];
    } else {
        info = materia_info;
        info->effects[0].id = materia_records[id].value[0];
        info->effects[0].amount = materia_records[id].value[level];
        materia_effect_kind = 4;
    }
}

/*
 * @routine main 8001A874 ApplyCoverMateria
 * WHAT IT DOES: Applies the independent materia that raise a value only at some of their levels.
 * HOW: Goes down from the level to the first one with a value. Without any the amount is not set.
 * Entry: the materia and its AP. Exit: the percentages, or the record for the menus and effect 13.
 */
void ApplyCoverMateria(u8 id, s32 ap)
{
    s32 i;
    s32 amount;
    MateriaInfo *info;

    for (i = GetMateriaLevel(id, ap); i > 0; i--) {
        if (materia_records[id].value[i] != NOTHING) {
            amount = materia_records[id].value[i];
            break;
        }
    }
    if (!materia_info_only) {
        stat_percents[materia_records[id].value[0]] += amount;
    } else {
        info = materia_info;
        info->effects[0].id = materia_records[id].value[0];
        info->effects[0].amount = amount;
        materia_effect_kind = 13;
    }
}

/*
 * @routine main 8001A980 ApplyPartyMateria
 * WHAT IT DOES: Applies a materia of kind 1, which works for the whole party outside battles.
 * HOW: Way 4 has the routine that knows the materia for fewer battles.
 * Entry: the way, the materia and its AP. Exit: nothing.
 */
void ApplyPartyMateria(u8 way, u8 id, s32 ap)
{
    switch (way) {
    case 4:
        ApplyEncounterMateria(id, ap);
        break;
    case 2:
        ApplyPartyRateMateria(id, ap);
        break;
    }
}

/*
 * @routine main 8001A9CC ApplyPartyRateMateria
 * WHAT IT DOES: Applies the materia for more gil, more battles, chocobos and first strikes.
 * HOW: The first value says which of the four, the best one reached how much. First strikes stop at 85,
 *      and that materia at level 5 sets preemptive_at_top_level.
 * Entry: the materia and its AP. Exit: the party's bonuses, or the record for the menus and effect 10.
 */
void ApplyPartyRateMateria(u8 id, s32 ap)
{
    s32 level;
    s32 i;
    s32 amount;
    MateriaInfo *info;

    level = GetMateriaLevel(id, ap);
    for (i = level; i > 0; i--) {
        if (materia_records[id].value[i] != NOTHING) {
            amount = materia_records[id].value[i];
            break;
        }
    }
    if (!materia_info_only) {
        materia_party_bonuses[materia_records[id].value[0]] += amount;
        if (id == MATERIA_PREEMPTIVE) {
            if (materia_party_bonuses[3] > MOST_PREEMPTIVE) {
                materia_party_bonuses[3] = MOST_PREEMPTIVE;
            }
            if (level == 5) {
                preemptive_at_top_level = 1;
            }
        }
    } else {
        info = materia_info;
        info->effects[0].id = materia_records[id].value[0];
        info->effects[0].amount = level;
        materia_effect_kind = 10;
    }
}

/*
 * @routine main 8001AB1C ApplyEncounterMateria
 * WHAT IT DOES: As the routine before, but materia 7 counts for fewer battles.
 * HOW: Its amount has a sum of its own. The menus are told the other amount, which materia 7 leaves
 *      unset.
 * Entry: the materia and its AP. Exit: the party's bonuses, or the record for the menus and effect 9.
 */
void ApplyEncounterMateria(u8 id, s32 ap)
{
    s32 level;
    s32 i;
    s32 less;
    s32 amount;
    MateriaInfo *info;

    level = GetMateriaLevel(id, ap);
    if (id == MATERIA_ENCOUNTER_LESS) {
        for (i = level; i > 0; i--) {
            if (materia_records[id].value[i] != NOTHING) {
                less = materia_records[id].value[i];
                break;
            }
        }
    } else {
        for (i = level; i > 0; i--) {
            if (materia_records[id].value[i] != NOTHING) {
                amount = materia_records[id].value[i];
                break;
            }
        }
    }
    if (!materia_info_only) {
        if (id == MATERIA_ENCOUNTER_LESS) {
            materia_encounter_less += less;
        } else {
            materia_party_bonuses[materia_records[id].value[0]] += amount;
        }
    } else {
        info = materia_info;
        info->effects[0].id = materia_records[id].value[0];
        info->effects[0].amount = amount;
        materia_effect_kind = 9;
    }
}

/*
 * @routine main 8001AC9C GetMateriaLevel
 * WHAT IT DOES: Tells the level a materia has with its AP.
 * HOW: Looks from the highest threshold down; they are in hundreds, and 0xFFFF is none. The number of
 *      levels is counted too. For the menus the AP that are missing are worked out, 0 at the top.
 * Entry: the materia, its AP. Exit: the level; materia_level_count, and the record for the menus.
 */
s32 GetMateriaLevel(u8 id, s32 ap)
{
    s32 level;
    s32 i;
    MateriaInfo *info;

    level = 1;
    for (i = 3; i >= 0; i--) {
        if (materia_records[id].ap[i] == 0xFFFF) {
            continue;
        }
        if (ap >= materia_records[id].ap[i] * 100) {
            level = i + 2;
            break;
        }
    }
    materia_level_count = 1;
    for (i = 0; i < 4; i++) {
        if (materia_records[id].ap[i] != 0xFFFF) {
            materia_level_count++;
        }
    }
    if (materia_info_only) {
        if (materia_records[id].ap[level - 1] == 0xFFFF || level == materia_level_count) {
            materia_ap_missing = 0;
        } else {
            materia_ap_missing = materia_records[id].ap[level - 1] * 100 - ap;
        }
        info = materia_info;
        info->level = level;
        info->levelCount = materia_level_count;
        info->apToNext = materia_ap_missing;
    }
    return level;
}
