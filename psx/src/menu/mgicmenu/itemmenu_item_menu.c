/* The same code as menu/itemmenu/item_menu.c, with the addresses of mgicmenu (tools/clone.py). */
#include "ff7.h"
typedef struct {
    /* 0x0 */ u8 id;                    /* 255: an empty place */
    /* 0x1 */ u8 menu;                  /* what choosing it opens */
    /* 0x2 */ u8 targetFlags;
    /* 0x3 */ u8 lock;
    /* 0x4 */ u8 allUses;
    /* 0x5 */ u8 link;
} CommandLine;
typedef struct {
    /* 0x0 */ u8 id;                    /* 255: an empty place */
    /* 0x1 */ u8 mpCost;
    /* 0x2 */ u8 uses;                  /* 255: without end */
    /* 0x3 */ u8 quadraTimes;
    /* 0x4 */ u8 quadraUses;
    /* 0x5 */ u8 targetFlags;
    /* 0x6 */ u8 lock;
    /* 0x7 */ u8 link;
} SpellLine;
#define COMMAND_LINES 16
typedef struct {
    /* 0x000 */ u8 expBonus;
    /* 0x001 */ u8 unk001;
    /* 0x002 */ u8 strength;
    /* 0x003 */ u8 vitality;
    /* 0x004 */ u8 magic;
    /* 0x005 */ u8 spirit;
    /* 0x006 */ u8 dexterity;
    /* 0x007 */ u8 luck;
    /* 0x008 */ u16 attack;
    /* 0x00A */ u16 defense;
    /* 0x00C */ u16 magicAttack;
    /* 0x00E */ u16 magicDefense;
    /* 0x010 */ s16 hp;
    /* 0x012 */ s16 maxHp;
    /* 0x014 */ s16 mp;
    /* 0x016 */ s16 maxMp;
    /* 0x018 */ u16 turnGauge;
    /* 0x01A */ u16 limitGauge;
    /* 0x01C */ u8 unk01C[5];
    /* 0x021 */ u8 commandColumns;      /* columns of the command window, four commands each */
    /* 0x022 */ u8 unk022[0x2A];
    /* 0x04C */ CommandLine commands[COMMAND_LINES];
    /* 0x0AC */ u8 unk0AC[0x5C];
    /* 0x108 */ SpellLine spells[96];
    /* 0x408 */ u8 unk408[0x38];
} Member;
extern Member memberBattleRecords[];
extern Member member_records_at_mp[];

/*
 * @routine mgicmenu 801D0378 MemberHasFullHp
 * WHAT IT DOES: Tells whether a member of the party has all his hit points.
 * HOW: Compares them with the most he can have.
 * Entry: the member. Exit: 1 if so, else 0.
 */
s32 MemberHasFullHp(s32 member)
{
    return memberBattleRecords[member].maxHp == memberBattleRecords[member].hp;
}

/*
 * @routine mgicmenu 801D03B4 MemberHasFullMp
 * WHAT IT DOES: Tells whether a member of the party has all his magic points.
 * HOW: Compares them with the most he can have. The records are taken four bytes on, so that the
 *      fields for HP read the MP.
 * Entry: the member. Exit: 1 if so, else 0.
 */
s32 MemberHasFullMp(s32 member)
{
    return member_records_at_mp[member].maxHp == member_records_at_mp[member].hp;
}
