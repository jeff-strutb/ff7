/* @build old late G8 */
/* Short ways to the values of the party's members and of the equipment, to HP and MP, and to the gil. */
#include "menu_records.h"

#define CLOUD 0
#define MOST_GIL 0xFFFFFFFF

/*
 * @routine main 80025658 GetCloudLevel
 * WHAT IT DOES: Gives the level of Cloud.
 * HOW: Reads the first of the nine characters.
 * Entry: nothing. Exit: the level.
 */
s32 GetCloudLevel(void)
{
    return character_records[CLOUD].level;
}

/*
 * @routine main 80025668 GetArmorSlots
 * WHAT IT DOES: Gives the materia slots of a member's armour.
 * HOW: The character's record holds the number of the armour. For an empty place nothing is returned on
 * purpose; 255 is what is left in the register.
 * Entry: the member. Exit: the eight slots.
 */
u8 *GetArmorSlots(s32 member)
{
    if (party_members[member] != NOBODY) {
        return armorRecords[character_records[characterRecordNumbers[party_members[member]]].armor].materiaSlots;
    }
}

/*
 * @routine main 800256DC GetWeaponSlots
 * WHAT IT DOES: Gives the materia slots of a member's weapon.
 * HOW: As GetArmorSlots, with the weapon.
 * Entry: the member. Exit: the eight slots.
 */
u8 *GetWeaponSlots(s32 member)
{
    if (party_members[member] != NOBODY) {
        return weaponTable[character_records[characterRecordNumbers[party_members[member]]].weapon].materiaSlots;
    }
}

/*
 * @routine main 80025758 GetArmorRecord
 * WHAT IT DOES: Gives the record of a piece of armour.
 * HOW: Looks in the table.
 * Entry: the number among the armour. Exit: the record.
 */
Armor *GetArmorRecord(s32 number)
{
    return &armorRecords[number];
}

/*
 * @routine main 80025774 GetAccessoryRecord
 * WHAT IT DOES: Gives the record of an accessory.
 * HOW: Looks in the table.
 * Entry: the number among the accessories. Exit: the record.
 */
Accessory *GetAccessoryRecord(s32 number)
{
    return &accessoryRecords[number];
}

/*
 * @routine main 80025788 GetMemberBattleRecord
 * WHAT IT DOES: Gives the values a member fights with.
 * HOW: Finds the member's record. For an empty place nothing is returned on purpose; 255 is what is left
 * in the register.
 * Entry: the member. Exit: the record.
 */
Member *GetMemberBattleRecord(s32 member)
{
    if (party_members[member] != NOBODY) {
        return &memberBattleRecords[member];
    }
}

/*
 * @routine main 800257C4 MemberNothing
 * WHAT IT DOES: Does nothing. Nothing is known to reach it.
 * HOW: Returns at once.
 * Entry: nothing. Exit: nothing.
 */
void MemberNothing(void)
{
}

/*
 * @routine main 800257CC GetCharacterName
 * WHAT IT DOES: Gives the name of a character.
 * HOW: Finds the character's record.
 * Entry: the character's number. Exit: the name.
 */
u8 *GetCharacterName(s32 character)
{
    return character_records[characterRecordNumbers[character]].name;
}

/*
 * @routine main 80025800 TakeMemberHp
 * WHAT IT DOES: Takes hit points from a member, down to 0.
 * HOW: Changes the member's record and copies the result into the saved character.
 * Entry: the member, the points. Exit: nothing.
 */
void TakeMemberHp(s32 member, s32 points)
{
    s32 character;
    s32 left;

    if (party_members[member] != NOBODY) {
        character = characterRecordNumbers[party_members[member]];
        left = memberBattleRecords[member].hp - points;
        if (left < 0) {
            memberBattleRecords[member].hp = 0;
        } else {
            memberBattleRecords[member].hp = left;
        }
        character_records[character].hp = memberBattleRecords[member].hp;
    }
}

/*
 * @routine main 800258BC HealMemberHp
 * WHAT IT DOES: Gives hit points to a member, up to the most he can have.
 * HOW: Changes the member's record and copies the result into the saved character.
 * Entry: the member, the points. Exit: nothing.
 */
void HealMemberHp(s32 member, s16 points)
{
    s32 character;

    if (party_members[member] != NOBODY) {
        character = characterRecordNumbers[party_members[member]];
        memberBattleRecords[member].hp += points;
        if (memberBattleRecords[member].hp > memberBattleRecords[member].maxHp) {
            memberBattleRecords[member].hp = memberBattleRecords[member].maxHp;
        }
        character_records[character].hp = memberBattleRecords[member].hp;
    }
}

/*
 * @routine main 80025988 TakeMemberMp
 * WHAT IT DOES: Takes magic points from a member, down to 0.
 * HOW: As TakeMemberHp.
 * Entry: the member, the points. Exit: nothing.
 */
void TakeMemberMp(s32 member, s32 points)
{
    s32 character;
    s32 left;

    if (party_members[member] != NOBODY) {
        character = characterRecordNumbers[party_members[member]];
        left = memberBattleRecords[member].mp - points;
        if (left < 0) {
            memberBattleRecords[member].mp = 0;
        } else {
            memberBattleRecords[member].mp = left;
        }
        character_records[character].mp = memberBattleRecords[member].mp;
    }
}

/*
 * @routine main 80025A44 HealMemberMp
 * WHAT IT DOES: Gives magic points to a member, up to the most he can have.
 * HOW: As HealMemberHp.
 * Entry: the member, the points. Exit: nothing.
 */
void HealMemberMp(s32 member, s16 points)
{
    s32 character;

    if (party_members[member] != NOBODY) {
        character = characterRecordNumbers[party_members[member]];
        memberBattleRecords[member].mp += points;
        if (memberBattleRecords[member].mp > memberBattleRecords[member].maxMp) {
            memberBattleRecords[member].mp = memberBattleRecords[member].maxMp;
        }
        character_records[character].mp = memberBattleRecords[member].mp;
    }
}

/*
 * @routine main 80025B10 TakeGil
 * WHAT IT DOES: Takes gil from the party, as much as there is.
 * HOW: Compares without a sign.
 * Entry: the amount. Exit: what was taken.
 */
s32 TakeGil(u32 amount)
{
    u32 before;

    before = party_gil[0];
    if (before < amount) {
        party_gil[0] = 0;
        return before;
    }
    party_gil[0] = before - amount;
    return amount;
}

/*
 * @routine main 80025B48 AddGil
 * WHAT IT DOES: Gives gil to the party.
 * HOW: When the sum does not fit the word it stays at the highest value.
 * Entry: the amount. Exit: nothing.
 */
void AddGil(u32 amount)
{
    u32 before;
    u32 sum;

    before = party_gil[0];
    sum = before + amount;
    if (sum < before) {
        party_gil[0] = MOST_GIL;
    } else {
        party_gil[0] = sum;
    }
}

/*
 * @routine main 80025B7C GetGil
 * WHAT IT DOES: Gives the party's gil.
 * HOW: Reads the saved game.
 * Entry: nothing. Exit: the gil.
 */
s32 GetGil(void)
{
    return party_gil[0];
}
