/* The order of the spells in the battle's magic menu. */
#include "materia.h"

#define GROUPS 4
#define GROUP_SIZE 24
#define MENU_LINES 72

extern const u8 spell_group_orders[][GROUPS];
extern u8 spell_places[];
extern PartyMemberStats memberBattleRecords[];
extern u16 menu_settings;

/*
 * @routine main 8001C0EC ArrangeMagicMenu
 * WHAT IT DOES: Puts a member's spells in the order chosen in the settings.
 * HOW: The spells fall into four groups, and the setting says which group comes first. A table gives
 *      each spell's group and place. Then the lines are written again, three to a row, and rows with
 *      nothing in them are left out. Two spells never act four times: 25, and 71 counted with the
 *      summons.
 * Entry: the member. Exit: his spell lines.
 */
void ArrangeMagicMenu(s32 member)
{
    u8 order[GROUPS][GROUP_SIZE];
    u8 known[SPELL_LINES];
    u8 oldLine[SPELL_LINES];
    SpellLine old[SPELL_LINES];
    SpellLine *lines;
    u8 *row;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 setting;
    s32 number;
    u8 place;
    u8 spell;

    lines = memberBattleRecords[member].spells;
    setting = (menu_settings >> 10) & 7;
    for (i = 0; i < SPELL_LINES; i++) {
        old[i] = lines[i];
        if (lines[i].id != NOTHING) {
            oldLine[lines[i].id] = i;
        }
        lines[i].id = NOTHING;
    }
    for (i = 0; i < GROUPS; i++) {
        for (j = 0; j < GROUP_SIZE; j++) {
            order[i][j] = NOTHING;
        }
    }
    for (i = 0; i < 54; i++) {
        place = spell_places[i];
        order[spell_group_orders[setting][place >> 5]][place & 0x1F] = i;
    }
    for (i = 0; i < SPELL_LINES; i++) {
        known[i] = NOTHING;
    }
    for (i = 0; i < SPELL_LINES; i++) {
        spell = old[i].id;
        if (spell != NOTHING) {
            known[spell] = spell;
        }
    }
    for (i = 0; i < GROUPS; i++) {
        for (j = 0; j < GROUP_SIZE; j++) {
            if (order[i][j] != NOTHING) {
                order[i][j] = known[order[i][j]];
            }
        }
    }
    n = 0;
    for (i = 0; i < GROUPS; i++) {
        for (j = 0; j < GROUP_SIZE; j += 3) {
            row = &order[i][j];
            if ((row[0] & row[1] & row[2]) != NOTHING) {
                for (k = 0; k < 3; k++) {
                    if (row[k] != NOTHING) {
                        lines[n] = old[oldLine[row[k]]];
                    }
                    n++;
                }
            }
        }
    }
    for (i = 0; i < MENU_LINES; i++) {
        number = lines[i].id;
        if (number != NOTHING) {
            if (i >= SPELL_LINES) {
                number += SPELL_LINES;
            }
            switch (number) {
            case 25:
            case 71:
                lines[i].quadraUses = 0;
                break;
            }
        }
    }
}

/*
 * @routine main 8001C3C4 MagicNothing
 * WHAT IT DOES: Nothing. A few of the magic programs call it.
 * HOW: It is empty.
 * Entry: nothing. Exit: nothing.
 */
void MagicNothing(void)
{
}

/*
 * @behaves main 8001C3CC MemoryCopyFast
 * WHAT IT DOES: Copies memory.
 * HOW: Sixteen bytes at a time in words, then the rest byte by byte. The original is in assembly: it
 *      uses the registers t0 to t3 and loads in a branch's slot.
 * Entry: where to, where from, the size. Exit: the copy.
 */
void MemoryCopyFast(s32 *to, s32 *from, u32 size)
{
    s32 first;
    s32 second;
    s32 third;
    s32 fourth;
    s8 *toByte;
    s8 *fromByte;

    while (size >= 16) {
        first = from[0];
        second = from[1];
        third = from[2];
        fourth = from[3];
        from += 4;
        to[0] = first;
        to[1] = second;
        to[2] = third;
        to[3] = fourth;
        size -= 16;
        to += 4;
    }
    toByte = (s8 *)to;
    fromByte = (s8 *)from;
    while (size != 0) {
        *toByte++ = *fromByte++;
        size--;
    }
}
