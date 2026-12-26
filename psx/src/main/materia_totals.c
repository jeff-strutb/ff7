/* The sums of all materia a member wears, and the lists of commands and spells they make. */
#include "materia.h"

#define MOST_VALUE 255
#define MOST_HP 9999
#define MOST_MP 999
#define ATTACK 1
#define MAGIC 2
#define SUMMON 3
#define ITEM 4
#define STEAL 5
#define MUG 17
#define MAGIC_TWICE 21
#define SUMMON_TWICE 22
#define ITEM_TWICE 23

typedef struct {
    /* 0x0 */ u8 menu;
    /* 0x1 */ u8 targetFlags;
    /* 0x2 */ u8 unk2[6];
} CommandRecord;

typedef struct {
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ u16 mpCost;
    /* 0x06 */ u8 unk06[6];
    /* 0x0C */ u8 targetFlags;
    /* 0x0D */ u8 unk0D[15];
} AttackRecord;                                     /* 0x1C bytes */

extern CommandRecord commandRecords[];
extern AttackRecord attackRecords[];

s32 GetEquipmentStrength(u8 member, s32 what);

/*
 * @routine main 8001AE08 StorePartyRates
 * WHAT IT DOES: Puts what a member's materia do outside battles into his values.
 * HOW: Gil and chocobos stop at 32, more and fewer battles at 255.
 * Entry: the sums. Exit: the five bonuses.
 */
void StorePartyRates(void)
{
    if (materia_party_bonuses[0] > 32) {
        materia_party_bonuses[0] = 32;
    }
    if (materia_party_bonuses[2] > 32) {
        materia_party_bonuses[2] = 32;
    }
    if (materia_party_bonuses[1] > 255) {
        materia_party_bonuses[1] = 255;
    }
    if (materia_encounter_less > 255) {
        materia_encounter_less = 255;
    }
    member_stats->gilBonus += materia_party_bonuses[0];
    member_stats->encounterMore += materia_party_bonuses[1];
    member_stats->encounterLess += materia_encounter_less;
    member_stats->chocoboBonus += materia_party_bonuses[2];
    member_stats->preemptiveBonus += materia_party_bonuses[3];
}

/*
 * @routine main 8001AEE4 ApplyPercentBonuses
 * WHAT IT DOES: Works the member's values out from the base and what the materia add.
 * HOW: Each percentage is 100 at most. A value grows by its percentage and then by the plain change.
 *      The six values stay between 0 and 255, HP under 10000 and MP under 1000.
 * Entry: the values before materia, the percentages, the changes. Exit: the member's values.
 */
void ApplyPercentBonuses(void)
{
    s32 i;

    for (i = 0; i < 11; i++) {
        if (stat_percents[i] > 100) {
            stat_percents[i] = 100;
        }
    }
    if (stat_percents[10] > 32) {
        stat_percents[10] = 32;
    }
    for (i = 0; i < 6; i++) {
        if (!(stat_changes[i] & 0x8000)) {
            stat_changes[i] &= 0xFF;
        }
    }
    stats_before_materia[0] = stats_before_materia[0] + stats_before_materia[0] * stat_percents[0] / 100 + stat_changes[0];
    stats_before_materia[1] = stats_before_materia[1] + stats_before_materia[1] * stat_percents[1] / 100 + stat_changes[1];
    stats_before_materia[2] = stats_before_materia[2] + stats_before_materia[2] * stat_percents[2] / 100 + stat_changes[2];
    stats_before_materia[3] = stats_before_materia[3] + stats_before_materia[3] * stat_percents[3] / 100 + stat_changes[3];
    stats_before_materia[4] = stats_before_materia[4] + stats_before_materia[4] * stat_percents[4] / 100 + stat_changes[4];
    stats_before_materia[5] = stats_before_materia[5] + stats_before_materia[5] * stat_percents[5] / 100 + stat_changes[5];
    stats_before_materia[10] = stats_before_materia[10] + stats_before_materia[10] * stat_percents[8] / 100;
    stats_before_materia[6] = stats_before_materia[6] + stats_before_materia[6] * stat_percents[6] / 100;
    stats_before_materia[7] = stats_before_materia[7] + stats_before_materia[7] * stat_percents[7] / 100;
    stats_before_materia[11] = stats_before_materia[11] + stats_before_materia[11] * stat_percents[9] / 100;
    if (stats_before_materia[0] > MOST_VALUE) {
        stats_before_materia[0] = MOST_VALUE;
    }
    if (stats_before_materia[1] > MOST_VALUE) {
        stats_before_materia[1] = MOST_VALUE;
    }
    if (stats_before_materia[2] > MOST_VALUE) {
        stats_before_materia[2] = MOST_VALUE;
    }
    if (stats_before_materia[3] > MOST_VALUE) {
        stats_before_materia[3] = MOST_VALUE;
    }
    if (stats_before_materia[4] > MOST_VALUE) {
        stats_before_materia[4] = MOST_VALUE;
    }
    if (stats_before_materia[5] > MOST_VALUE) {
        stats_before_materia[5] = MOST_VALUE;
    }
    if (stats_before_materia[10] > MOST_HP) {
        stats_before_materia[10] = MOST_HP;
    }
    if (stats_before_materia[11] > MOST_MP) {
        stats_before_materia[11] = MOST_MP;
    }
    if (stats_before_materia[0] < 0) {
        stats_before_materia[0] = 0;
    }
    if (stats_before_materia[1] < 0) {
        stats_before_materia[1] = 0;
    }
    if (stats_before_materia[2] < 0) {
        stats_before_materia[2] = 0;
    }
    if (stats_before_materia[3] < 0) {
        stats_before_materia[3] = 0;
    }
    if (stats_before_materia[4] < 0) {
        stats_before_materia[4] = 0;
    }
    if (stats_before_materia[5] < 0) {
        stats_before_materia[5] = 0;
    }
    if (stats_before_materia[10] < 0) {
        stats_before_materia[10] = 0;
    }
    if (stats_before_materia[11] < 0) {
        stats_before_materia[11] = 0;
    }
    member_stats->magicAttack = stats_before_materia[8];
    member_stats->magicDefence = stats_before_materia[9];
    member_stats->strength = stats_before_materia[0];
    member_stats->vitality = stats_before_materia[1];
    member_stats->magic = stats_before_materia[2];
    member_stats->spirit = stats_before_materia[3];
    member_stats->dexterity = stats_before_materia[4];
    member_stats->luck = stats_before_materia[5];
    member_stats->maxHp = stats_before_materia[10];
    member_stats->maxMp = stats_before_materia[11];
    member_stats->expBonus = stat_percents[10];
    member_stats->coverChance = stat_percents[11];
}

/*
 * @routine main 8001B4A0 ApplySummonMateria
 * WHAT IT DOES: Gives the member the summon of a summon materia.
 * HOW: Two of one kind add up their uses, but not when they have no end. The spell line is filled at
 *      once, then the command is added.
 * Entry: the materia and its AP. Exit: the summon and the command, or the record for the menus and
 *      effect 2.
 */
void ApplySummonMateria(u8 id, s32 ap)
{
    s32 level;
    s32 summon;
    MateriaInfo *info;

    level = GetMateriaLevel(id, ap);
    summon = materia_records[id].value[0];
    if (!materia_info_only) {
        if (summon_uses[summon - SPELL_LINES] != 255) {
            summon_uses[summon - SPELL_LINES] += level;
        }
        WriteMagicEntry(summon - SPELL_LINES, summon, summon);
        CollectCommand(SUMMON);
        if (!summon_command_state) {
            summon_command_state = 1;
        }
    } else {
        info = materia_info;
        info->effects[0].id = summon - SPELL_LINES;
        info->effects[0].amount = level;
        materia_effect_kind = 2;
    }
}

/*
 * @routine main 8001B570 WriteSummonUses
 * WHAT IT DOES: Puts the uses of the summons into the member's spell lines.
 * HOW: Three tables of sixteen, one for each count.
 * Entry: nothing. Exit: the lines 56 to 71.
 */
void WriteSummonUses(void)
{
    s32 i;

    for (i = 0; i < SUMMON_LINES; i++) {
        member_stats->spells[i + SPELL_LINES].uses = summon_uses[i];
        member_stats->spells[i + SPELL_LINES].quadraTimes = summon_quadra_times[i];
        member_stats->spells[i + SPELL_LINES].quadraUses = summon_quadra_uses[i];
    }
}

/*
 * @routine main 8001B5E4 ApplyMagicMateria
 * WHAT IT DOES: Gives the member the spells of a magic materia.
 * HOW: All spells up to the materia's level, the last first, then the command. The menus get all five
 *      with a mark at those reached.
 * Entry: the materia and its AP. Exit: the new spells and the command, or the record for the menus and
 *      effect 1.
 */
void ApplyMagicMateria(u8 id, s32 ap)
{
    s32 level;
    s32 i;
    MateriaInfo *info;

    level = GetMateriaLevel(id, ap);
    if (!materia_info_only) {
        for (i = level - 1; i >= 0; i--) {
            if (materia_records[id].value[i] != NOTHING) {
                CollectSpell(materia_records[id].value[i]);
            }
        }
        CollectCommand(MAGIC);
        if (!magic_command_state) {
            magic_command_state = 1;
        }
    } else {
        info = materia_info;
        for (i = 0; i < 5; i++) {
            info->effects[i].id = materia_records[id].value[i];
            info->effects[i].amount = 0;
        }
        for (i = 0; i < level; i++) {
            info->effects[i].amount = 1;
        }
        materia_effect_kind = 1;
    }
}

/*
 * @routine main 8001B704 ApplyCommandMateria
 * WHAT IT DOES: Gives the member the command of a command materia.
 * HOW: Goes down from the level to the first that gives one. The menus get all five and a mark at the
 *      one in use, which at the last level is one place earlier.
 * Entry: the materia and its AP. Exit: the new command, or the record for the menus and effect 3.
 */
void ApplyCommandMateria(u8 id, s32 ap)
{
    s32 level;
    s32 i;
    MateriaInfo *info;

    level = GetMateriaLevel(id, ap);
    if (!materia_info_only) {
        for (i = level - 1; i >= 0; i--) {
            if (materia_records[id].value[i] != NOTHING) {
                break;
            }
        }
        CollectCommand(materia_records[id].value[i]);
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
        materia_effect_kind = 3;
    }
}

/*
 * @routine main 8001B834 CollectCommand
 * WHAT IT DOES: Adds a command to those the materia give, unless it is there.
 * HOW: new_command_count counts them.
 * Entry: the command. Exit: its line.
 */
s32 CollectCommand(u8 command)
{
    s32 i;

    for (i = 0; i < COMMAND_LINES; i++) {
        if (new_commands[i].id == command) {
            return i;
        }
    }
    new_commands[new_command_count++].id = command;
    return new_command_count - 1;
}

/*
 * @routine main 8001B8A8 DropCommandReplacedByMug
 * WHAT IT DOES: Takes command 5 away when the member has command 17, which does it too.
 * HOW: Looks for the one, then empties the lines of the other.
 * Entry: nothing. Exit: the new commands.
 */
void DropCommandReplacedByMug(void)
{
    s32 i;
    s32 found;

    found = 0;
    for (i = 0; i < COMMAND_LINES; i++) {
        if (new_commands[i].id == MUG) {
            found = 1;
            break;
        }
    }
    for (i = 0; i < COMMAND_LINES; i++) {
        if (found == 1 && new_commands[i].id == STEAL) {
            new_commands[i].id = NOTHING;
        }
    }
}

/*
 * @routine main 8001B944 WriteCommandMenu
 * WHAT IT DOES: Puts the new commands into the member's command menu.
 * HOW: Magic and summons become the commands that act twice when a materia said so. The menu has a
 *      column for every four.
 * Entry: nothing. Exit: the member's commands; menu_command_count is their number, the reactions start anew.
 */
void WriteCommandMenu(void)
{
    s32 i;
    s32 slot;

    menu_command_count = 0;
    reaction_count = 0;
    DropCommandReplacedByMug();
    for (i = 0; i < COMMAND_LINES; i++) {
        if (new_commands[i].id != NOTHING) {
            if (new_commands[i].id == MAGIC && magic_command_state == 2) {
                new_commands[i].id = MAGIC_TWICE;
            }
            if (new_commands[i].id == SUMMON && summon_command_state == 2) {
                new_commands[i].id = SUMMON_TWICE;
            }
            slot = GetCommandMenuPlace(new_commands[i].id);
            WriteMenuCommand(new_commands[i].id, slot);
            menu_command_count++;
        }
    }
    member_stats->commandColumns = (menu_command_count - 1) / 4 + 1;
}

/*
 * @routine main 8001BA54 GetCommandMenuPlace
 * WHAT IT DOES: Finds the place of a command in the menu.
 * HOW: The attack and what replaces it come first, then magic, summons and items. The others take the
 *      places of magic and summons when those are missing, then the first free one from the fifth on.
 *      With none free there is no return, and 0 is what is left in the register.
 * Entry: the command. Exit: the place.
 */
s32 GetCommandMenuPlace(s32 command)
{
    s32 i;

    if (command == 24) {
        return 0;
    }
    if (command == 25) {
        return 0;
    }
    if (command == 26) {
        return 0;
    }
    if (command == 27) {
        return 0;
    }
    if (command == ATTACK) {
        return 0;
    }
    if (command == ITEM || command == ITEM_TWICE) {
        return 3;
    }
    if (command == MAGIC || command == MAGIC_TWICE) {
        return 1;
    }
    if (command == SUMMON || command == SUMMON_TWICE) {
        return 2;
    }
    if (!magic_command_state) {
        magic_command_state = 1;
        return 1;
    }
    if (!summon_command_state) {
        summon_command_state = 1;
        return 2;
    }
    for (i = 4; i < COMMAND_LINES; i++) {
        if (member_stats->commands[i].id == NOTHING) {
            return i;
        }
    }
}

/*
 * @routine main 8001BB30 WriteMenuCommand
 * WHAT IT DOES: Writes a command into a place of the member's menu.
 * HOW: What it opens and its targets come from the command's own record, the uses from the new
 *      commands.
 * Entry: the command, the place. Exit: the line.
 */
void WriteMenuCommand(u8 command, u8 slot)
{
    s32 i;

    member_stats->commands[slot].id = command;
    member_stats->commands[slot].lock = 0;
    member_stats->commands[slot].menu = commandRecords[command].menu;
    member_stats->commands[slot].targetFlags = commandRecords[command].targetFlags;
    for (i = 0; i < COMMAND_LINES; i++) {
        if (command == new_commands[i].id) {
            member_stats->commands[slot].allUses = new_commands[i].allUses;
            member_stats->commands[slot].link = new_commands[i].link;
            break;
        }
    }
}

/*
 * @routine main 8001BC18 WriteSpellList
 * WHAT IT DOES: Puts the new spells into the member's magic menu.
 * HOW: Line by line, empty ones too.
 * Entry: nothing. Exit: the lines 0 to 55.
 */
void WriteSpellList(void)
{
    s32 i;

    for (i = 0; i < SPELL_LINES; i++) {
        WriteMagicEntry(new_spells[i].id, i, new_spells[i].id);
        member_stats->spells[i].uses = new_spells[i].uses;
        member_stats->spells[i].quadraTimes = new_spells[i].quadraTimes;
        member_stats->spells[i].quadraUses = new_spells[i].quadraUses;
        member_stats->spells[i].link = new_spells[i].link;
    }
}

/*
 * @routine main 8001BCE8 CollectSpell
 * WHAT IT DOES: Adds a spell to those the materia give, unless it is there.
 * HOW: new_spell_count counts them.
 * Entry: the spell. Exit: the new spells.
 */
void CollectSpell(u8 spell)
{
    s32 i;

    for (i = 0; i < SPELL_LINES; i++) {
        if (new_spells[i].id == spell) {
            return;
        }
    }
    new_spells[new_spell_count++].id = spell;
}

/*
 * @routine main 8001BD50 WriteMagicEntry
 * WHAT IT DOES: Writes a spell into a line of the member's list.
 * HOW: The cost and the targets come from the attack's record.
 * Entry: the spell's number in the menu, the line, the attack. Exit: the line.
 */
void WriteMagicEntry(u8 spell, u8 slot, u8 attack)
{
    member_stats->spells[slot].id = spell;
    member_stats->spells[slot].mpCost = attackRecords[attack].mpCost;
    member_stats->spells[slot].targetFlags = attackRecords[attack].targetFlags;
}

/*
 * @routine main 8001BDB0 ResetStatWork
 * WHAT IT DOES: Empties all lists and sums before a member's materia are applied.
 * HOW: The member's own values are taken as the start, and four more come from his equipment. Attack
 *      and items are always among the commands.
 * Entry: the member, his values. Exit: the lists, the sums and the member's menus.
 */
void ResetStatWork(u8 member, PartyMemberStats *stats)
{
    s32 i;

    new_command_count = 0;
    new_spell_count = 0;
    magic_command_state = summon_command_state = 0;
    for (i = 0; i < SPELL_LINES; i++) {
        new_spells[i].id = NOTHING;
        new_spells[i].uses = new_spells[i].quadraTimes = new_spells[i].quadraUses = 0;
        new_spells[i].link = 0;
    }
    for (i = 0; i < 96; i++) {
        stats->spells[i].id = NOTHING;
        stats->spells[i].uses = stats->spells[i].quadraTimes = stats->spells[i].quadraUses = 0;
        stats->spells[i].link = 0;
    }
    for (i = 0; i < SUMMON_LINES; i++) {
        summon_quadra_uses[i] = 0;
        summon_quadra_times[i] = 0;
        summon_uses[i] = 0;
    }
    for (i = 0; i < 12; i++) {
        stat_percents[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        stat_changes[i] = 0;
    }
    for (i = 0; i < COMMAND_LINES; i++) {
        new_commands[i].id = NOTHING;
        new_commands[i].allUses = 0;
        new_commands[i].link = 0;
    }
    for (i = 0; i < COMMAND_LINES; i++) {
        stats->commands[i].id = NOTHING;
        stats->commands[i].lock = 1;
        stats->commands[i].link = 0;
    }
    for (i = 0; i < REACTIONS; i++) {
        member_stats->reactions[i].event = member_stats->reactions[i].param = member_stats->reactions[i].chance = 0;
    }
    stats_before_materia[0] = member_stats->strength;
    stats_before_materia[1] = member_stats->vitality;
    stats_before_materia[2] = member_stats->magic;
    stats_before_materia[3] = member_stats->spirit;
    stats_before_materia[4] = member_stats->dexterity;
    stats_before_materia[5] = member_stats->luck;
    stats_before_materia[10] = member_stats->maxHp;
    stats_before_materia[11] = member_stats->maxMp;
    bonuses_before_materia[0] = member_stats->expBonus;
    bonuses_before_materia[1] = member_stats->coverChance;
    member_stats->flags = 0;
    stats_before_materia[6] = GetEquipmentStrength(member, 0);
    stats_before_materia[7] = GetEquipmentStrength(member, 1);
    stats_before_materia[8] = GetEquipmentStrength(member, 2);
    stats_before_materia[9] = GetEquipmentStrength(member, 3);
    CollectCommand(ATTACK);
    CollectCommand(ITEM);
    for (i = 0; i < 4; i++) {
        materia_party_bonuses[i] = 0;
    }
    materia_encounter_less = 0;
    member_stats->gilBonus = 0;
    member_stats->encounterMore = 0;
    member_stats->encounterLess = 0;
    member_stats->chocoboBonus = 0;
    member_stats->preemptiveBonus = 0;
    preemptive_at_top_level = 0;
}
