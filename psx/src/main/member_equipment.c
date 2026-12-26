/* @build old late G8 */
/* What a member of the party gets from weapon, armour and accessory, and the menus' sounds. */
#include "menu_records.h"

#define PLAY_IN_MIDDLE 48               /* the sound driver's commands */
#define PLAY_ON_FIRST 40
#define PLAY_ON_SECOND 41
#define MIDDLE 64

#define MOST_STAT 255
#define NO_STATUS_FROM 65
#define TETRA_ELEMENTAL 313             /* raises all six values */

extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern MemberWeapon member_weapons[];

/*
 * @routine main 8001FA28 SoundPlayInMenu
 * WHAT IT DOES: Plays a sound effect of the menus.
 * HOW: Gives the sound driver its command with the number for both sides.
 * Entry: the sound's number. Exit: nothing.
 */
void SoundPlayInMenu(u16 sound)
{
    sound_command = PLAY_IN_MIDDLE;
    sound_first_value = sound;
    sound_second_value = sound;
    RunSoundCommand();
}

/*
 * @routine main 8001FA68 SoundPlayFirstChannel
 * WHAT IT DOES: Plays a sound effect on the first of the two channels kept for the counting after a battle.
 * HOW: Command 40 with the place in the middle and the number.
 * Entry: the sound's number. Exit: nothing.
 */
void SoundPlayFirstChannel(u16 sound)
{
    sound_command = PLAY_ON_FIRST;
    sound_first_value = MIDDLE;
    sound_second_value = sound;
    RunSoundCommand();
}

/*
 * @routine main 8001FAAC SoundPlaySecondChannel
 * WHAT IT DOES: Plays a sound effect on the second of the two channels.
 * HOW: Command 41 with the place in the middle and the number.
 * Entry: the sound's number. Exit: nothing.
 */
void SoundPlaySecondChannel(u16 sound)
{
    sound_command = PLAY_ON_SECOND;
    sound_first_value = MIDDLE;
    sound_second_value = sound;
    RunSoundCommand();
}

/*
 * @routine main 8001FAF0 EquipmentNothing
 * WHAT IT DOES: Does nothing. Nothing is known to reach it.
 * HOW: Returns at once.
 * Entry: nothing. Exit: nothing.
 */
void EquipmentNothing(void)
{
}

/*
 * @routine main 8001FAF8 GetItemRestrictions
 * WHAT IT DOES: Gives the bits that say where an item may be used and whether it may be sold.
 * HOW: The number says which of the four tables holds the item.
 * Entry: the item's number. Exit: the bits.
 */
s32 GetItemRestrictions(s32 item)
{
    if (item < FIRST_WEAPON) {
        return item_restrictions[item].restrictions;
    }
    if (item < FIRST_ARMOR) {
        return weaponTable[item - FIRST_WEAPON].restrictions;
    }
    if (item < FIRST_ACCESSORY) {
        return armorRecords[item - FIRST_ARMOR].restrictions;
    }
    return accessoryRecords[item - FIRST_ACCESSORY].restrictions;
}

/*
 * @routine main 8001FBAC GetEquipmentStrength
 * WHAT IT DOES: Gives the attack of a member's weapon or the defence of the armour.
 * HOW: The number of the character's record goes through its table twice. Kinds 2 and 3 have no value; for
 * any other kind the result was never set.
 * Entry: the member, the kind of value. Exit: the value.
 */
s32 GetEquipmentStrength(s32 member, s32 kind)
{
    s32 character;
    s32 strength;

    character = characterRecordNumbers[party_members[member]];
    switch (kind) {
    case 0:
        strength = weaponTable[character_records[characterRecordNumbers[character]].weapon].attack;
        break;
    case 1:
        strength = armorRecords[character_records[characterRecordNumbers[character]].armor].defense;
        break;
    case 2:
        strength = 0;
        break;
    case 3:
        strength = 0;
        break;
    }
    return strength;
}

/*
 * @routine main 8001FCDC AddMemberStat
 * WHAT IT DOES: Adds to one of a member's six values what a piece of equipment gives.
 * HOW: 0 strength, 1 vitality, 2 magic, 3 spirit, 4 dexterity, 5 luck. Any other kind is no value.
 * Entry: the member, the kind, the amount. Exit: nothing.
 */
void AddMemberStat(s32 member, s32 kind, s32 amount)
{
    switch (kind) {
    case 0:
        memberBattleRecords[member].strength += amount;
        break;
    case 1:
        memberBattleRecords[member].vitality += amount;
        break;
    case 2:
        memberBattleRecords[member].magic += amount;
        break;
    case 3:
        memberBattleRecords[member].spirit += amount;
        break;
    case 4:
        memberBattleRecords[member].dexterity += amount;
        break;
    case 5:
        memberBattleRecords[member].luck += amount;
        break;
    }
}

/*
 * @routine main 8001FE6C AddMemberElementGuard
 * WHAT IT DOES: Notes the elements that a member absorbs, nullifies or halves through equipment.
 * HOW: Sets the bits in one of three fields.
 * Entry: the member, the effect (0 absorbs, 1 nullifies, 2 halves), the elements. Exit: nothing.
 */
void AddMemberElementGuard(s32 member, s32 effect, s32 elements)
{
    switch (effect) {
    case 0:
        memberBattleRecords[member].absorbedElements |= elements;
        break;
    case 1:
        memberBattleRecords[member].nullifiedElements |= elements;
        break;
    case 2:
        memberBattleRecords[member].halvedElements |= elements;
        break;
    }
}

/*
 * @routine main 8001FF50 AddMemberAttackElements
 * WHAT IT DOES: Notes the elements of a member's attack.
 * HOW: Sets their bits.
 * Entry: the member, the elements. Exit: nothing.
 */
void AddMemberAttackElements(s32 member, s32 elements)
{
    memberBattleRecords[member].attackElements |= elements;
}

/*
 * @routine main 8001FF8C AddMemberAttackStatus
 * WHAT IT DOES: Notes the state that a member's weapon can cause.
 * HOW: Sets the state's bit. A number above 64 means that there is none.
 * Entry: the member, the state's number. Exit: nothing.
 */
void AddMemberAttackStatus(s32 member, s32 status)
{
    if (status < NO_STATUS_FROM) {
        memberBattleRecords[member].attackStatuses |= 1 << status;
    }
}

/*
 * @routine main 8001FFD4 AddMemberResistedStatus
 * WHAT IT DOES: Notes a state that a member's armour keeps away.
 * HOW: Sets the state's bit. A number above 64 means that there is none.
 * Entry: the member, the state's number. Exit: nothing.
 */
void AddMemberResistedStatus(s32 member, s32 status)
{
    if (status < NO_STATUS_FROM) {
        memberBattleRecords[member].resistedStatuses |= 1 << status;
    }
}

/*
 * @routine main 8002001C AddMemberResistedStatuses
 * WHAT IT DOES: Notes the states that a member's accessory keeps away.
 * HOW: Sets all their bits at once.
 * Entry: the member, the states. Exit: nothing.
 */
void AddMemberResistedStatuses(s32 member, s32 statuses)
{
    memberBattleRecords[member].resistedStatuses |= statuses;
}

/*
 * @routine main 80020058 ComputeMemberStats
 * WHAT IT DOES: Works out a member's values from the saved character and the equipment.
 * HOW: Copies the weapon's record and the points, adds up what weapon, armour and accessory give, then the
 * character's own values and those won with Sources. The Tetra Elemental gives 15 to each, and 10 to luck.
 * No value goes above 255. An empty place is left alone.
 * Entry: the member. Exit: the member's record is filled.
 */
void ComputeMemberStats(s32 member)
{
    s32 character;
    s32 i;
    Armor *armor;
    Accessory *accessory;
    s32 strength;
    s32 dexterity;
    s32 vitality;
    s32 spirit;
    s32 magic;
    s32 luck;

    if (party_members[member] != NOBODY) {
        character = characterRecordNumbers[party_members[member]];
        memberBattleRecords[member].attackElements = 0;
        memberBattleRecords[member].halvedElements = 0;
        memberBattleRecords[member].nullifiedElements = 0;
        memberBattleRecords[member].absorbedElements = 0;
        memberBattleRecords[member].attackStatuses = 0;
        memberBattleRecords[member].resistedStatuses = 0;
        member_weapons[member].weapon = weaponTable[character_records[character].weapon];
        memberBattleRecords[member].hp = character_records[character].hp;
        memberBattleRecords[member].mp = character_records[character].mp;
        memberBattleRecords[member].maxHp = character_records[character].baseHp;
        memberBattleRecords[member].maxMp = character_records[character].baseMp;
        memberBattleRecords[member].strength = 0;
        memberBattleRecords[member].dexterity = 0;
        memberBattleRecords[member].vitality = 0;
        memberBattleRecords[member].spirit = 0;
        memberBattleRecords[member].magic = 0;
        memberBattleRecords[member].luck = 0;
        for (i = 0; i < 4; i++) {
            AddMemberStat(member, member_weapons[member].weapon.statKinds[i], member_weapons[member].weapon.statAmounts[i]);
        }
        AddMemberAttackElements(member, member_weapons[member].weapon.elements);
        AddMemberAttackStatus(member, member_weapons[member].weapon.attackStatus);
        armor = GetArmorRecord(character_records[character].armor);
        for (i = 0; i < 4; i++) {
            AddMemberStat(member, armor->statKinds[i], armor->statAmounts[i]);
        }
        AddMemberElementGuard(member, armor->elementEffect, armor->elements);
        AddMemberResistedStatus(member, armor->resistedStatus);
        if (character_records[character].accessory != NOTHING) {
            accessory = GetAccessoryRecord(character_records[character].accessory);
            for (i = 0; i < 2; i++) {
                AddMemberStat(member, accessory->statKinds[i], accessory->statAmounts[i]);
            }
            AddMemberElementGuard(member, accessory->elementEffect, accessory->elements);
            AddMemberResistedStatuses(member, accessory->resistedStatuses);
        }
        strength = character_records[character].strength + character_records[character].strengthBonus + memberBattleRecords[member].strength;
        dexterity = character_records[character].dexterity + character_records[character].dexterityBonus + memberBattleRecords[member].dexterity;
        vitality = character_records[character].vitality + character_records[character].vitalityBonus + memberBattleRecords[member].vitality;
        spirit = character_records[character].spirit + character_records[character].spiritBonus + memberBattleRecords[member].spirit;
        magic = character_records[character].magic + character_records[character].magicBonus + memberBattleRecords[member].magic;
        luck = character_records[character].luck + character_records[character].luckBonus + memberBattleRecords[member].luck;
        if (character_records[character].accessory + FIRST_ACCESSORY == TETRA_ELEMENTAL) {
            strength += 15;
            dexterity += 15;
            vitality += 15;
            spirit += 15;
            magic += 15;
            luck += 10;
        }
        if (strength > MOST_STAT) {
            strength = MOST_STAT;
        }
        if (dexterity > MOST_STAT) {
            dexterity = MOST_STAT;
        }
        if (vitality > MOST_STAT) {
            vitality = MOST_STAT;
        }
        if (spirit > MOST_STAT) {
            spirit = MOST_STAT;
        }
        if (magic > MOST_STAT) {
            magic = MOST_STAT;
        }
        if (luck > MOST_STAT) {
            luck = MOST_STAT;
        }
        memberBattleRecords[member].strength = strength;
        memberBattleRecords[member].dexterity = dexterity;
        memberBattleRecords[member].vitality = vitality;
        memberBattleRecords[member].spirit = spirit;
        memberBattleRecords[member].magic = magic;
        memberBattleRecords[member].luck = luck;
    }
}
