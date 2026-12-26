/* Opcodes that heal and hurt the members of the party, and those for the party's money. */
#include "ff7.h"
#include "script_engine.h"

#define MOST_POINTS 10000   /* more than anybody can have */
#define NINE_CHARACTERS 9

extern s32 characterRecordNumbers[];

void UpdatePartyWideBonuses(void);
void UpdateCharacterStats(s32 member);
void ComputeMemberStats(s32 member);
void TakeMemberHp(s32 member, s32 points);
void HealMemberHp(s32 member, s32 points);
void TakeMemberMp(s32 member, s32 points);
void HealMemberMp(s32 member, s32 points);
s32 TakeGil(s32 gil);
s32 AddGil(s32 gil);
s32 GetGil(void);

/*
 * @routine field 800D33FC RefreshPartyValues
 * WHAT IT DOES: Works out the values of all members of the party from their level, equipment and materia.
 * HOW: Goes through the places that are not empty, then adds up what counts for the whole party.
 * Entry: nothing. Exit: nothing.
 */
void RefreshPartyValues(void)
{
    s16 i;

    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.partyMembers[i] == EMPTY) {
            continue;
        }
        ComputeMemberStats(i);
        UpdateCharacterStats(i);
    }
    UpdatePartyWideBonuses();
}

/*
 * @routine field 800D348C HealWholeParty
 * WHAT IT DOES: Heals the whole party: hit points, magic points, sadness and fury.
 * HOW: Gives each more points than he can have. The status is in the saved record of the character.
 * Entry: nothing. Exit: nothing.
 */
void HealWholeParty(void)
{
    s32 character;
    s32 i;
    s32 record;

    RefreshPartyValues();
    for (i = 0; i < PARTY_SIZE; i++) {
        HealMemberHp(i, MOST_POINTS);
        HealMemberMp(i, MOST_POINTS);
        character = savedGame.partyMembers[i];
        if (character == EMPTY) {
            continue;
        }
        record = characterRecordNumbers[character];
        if (record >= NINE_CHARACTERS) {
            continue;
        }
        savedGame.characterRecords[record].statusFlags = 0;
    }
}

/*
 * @routine field 800D3548 HealEverybodyOpcode
 * WHAT IT DOES: Opcode 3E, mhmmx: heals all nine characters.
 * HOW: Puts them into the party three at a time, heals it, then brings the old party back and heals that once more.
 * Entry: nothing. Exit: goes on.
 */
s32 HealEverybodyOpcode(void)
{
    s32 i;
    u8 kept[PARTY_SIZE];

    TRACE_OPCODE("mhmmx", 0)
    for (i = 0; i < PARTY_SIZE; i++) {
        kept[i] = savedGame.partyMembers[i];
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        savedGame.partyMembers[i] = i;
    }
    HealWholeParty();
    for (i = 0; i < PARTY_SIZE; i++) {
        savedGame.partyMembers[i] = i + 3;
    }
    HealWholeParty();
    for (i = 0; i < PARTY_SIZE; i++) {
        savedGame.partyMembers[i] = i + 6;
    }
    HealWholeParty();
    for (i = 0; i < PARTY_SIZE; i++) {
        savedGame.partyMembers[i] = kept[i];
    }
    HealWholeParty();
    PLACE += 1;
    return GO_ON;
}

/*
 * @routine field 800D368C HealPartyOpcode
 * WHAT IT DOES: Opcode 3C, hmpmx: fills up the hit points and magic points of the party.
 * HOW: Gives each more points than he can have. The opcodes 3D and 3F come here too.
 * Entry: nothing. Exit: goes on.
 */
s32 HealPartyOpcode(void)
{
    s32 i;

    TRACE_OPCODE("hmpmx", 0)
    RefreshPartyValues();
    for (i = 0; i < PARTY_SIZE; i++) {
        HealMemberHp(i, MOST_POINTS);
        HealMemberMp(i, MOST_POINTS);
    }
    PLACE += 1;
    return GO_ON;
}

/*
 * @routine field 800D3728 AddMpOpcode
 * WHAT IT DOES: Opcode 45, mp+: gives magic points to a member of the party.
 * HOW: The arguments are the place in the field's party and the points. Finds the same character in the menu's
 *      party.
 * Entry: nothing. Exit: goes on.
 */
s32 AddMpOpcode(void)
{
    s32 member;
    s32 i;

    TRACE_OPCODE("mp+", 4)
    RefreshPartyValues();
    member = ARGUMENT(2);
    if (savedGame.fieldParty[member] != EMPTY) {
        member = savedGame.fieldParty[member];
        for (i = 0; i < PARTY_SIZE; i++) {
            if (savedGame.partyMembers[i] == member) {
                HealMemberMp(i, ReadFieldArgumentWord(2, 3));
            }
        }
    }
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D3840 TakeMpOpcode
 * WHAT IT DOES: Opcode 47, mp-: takes magic points from a member of the party.
 * HOW: As AddMpOpcode.
 * Entry: nothing. Exit: goes on.
 */
s32 TakeMpOpcode(void)
{
    s32 member;
    s32 i;

    TRACE_OPCODE("mp-", 4)
    RefreshPartyValues();
    member = ARGUMENT(2);
    if (savedGame.fieldParty[member] != EMPTY) {
        member = savedGame.fieldParty[member];
        for (i = 0; i < PARTY_SIZE; i++) {
            if (savedGame.partyMembers[i] == member) {
                TakeMemberMp(i, ReadFieldArgumentWord(2, 3));
            }
        }
    }
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D3958 AddHpOpcode
 * WHAT IT DOES: Opcode 4D, hp+: gives hit points to a member of the party.
 * HOW: As AddMpOpcode.
 * Entry: nothing. Exit: goes on.
 */
s32 AddHpOpcode(void)
{
    s32 member;
    s32 i;

    TRACE_OPCODE("hp+", 4)
    RefreshPartyValues();
    member = ARGUMENT(2);
    if (savedGame.fieldParty[member] != EMPTY) {
        member = savedGame.fieldParty[member];
        for (i = 0; i < PARTY_SIZE; i++) {
            if (savedGame.partyMembers[i] == member) {
                HealMemberHp(i, ReadFieldArgumentWord(2, 3));
            }
        }
    }
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D3A70 TakeHpOpcode
 * WHAT IT DOES: Opcode 4F, hp-: takes hit points from a member of the party.
 * HOW: As AddMpOpcode.
 * Entry: nothing. Exit: goes on.
 */
s32 TakeHpOpcode(void)
{
    s32 member;
    s32 i;

    TRACE_OPCODE("hp-", 4)
    RefreshPartyValues();
    member = ARGUMENT(2);
    if (savedGame.fieldParty[member] != EMPTY) {
        member = savedGame.fieldParty[member];
        for (i = 0; i < PARTY_SIZE; i++) {
            if (savedGame.partyMembers[i] == member) {
                TakeMemberHp(i, ReadFieldArgumentWord(2, 3));
            }
        }
    }
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D3B88 AddGilOpcode
 * WHAT IT DOES: Opcode 39, gold+: gives money to the party.
 * HOW: The amount comes in two halves, the low one first.
 * Entry: nothing. Exit: goes on.
 */
s32 AddGilOpcode(void)
{
    s32 gil;

    TRACE_OPCODE("gold+", 5)
    gil = (u16)ReadFieldArgumentWord(1, 2);
    gil |= (u16)ReadFieldArgumentWord(2, 4) << 16;
    AddGil(gil);
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800D3C18 TakeGilOpcode
 * WHAT IT DOES: Opcode 3A, gold-: takes money from the party.
 * HOW: The amount comes in two halves, the low one first.
 * Entry: nothing. Exit: goes on.
 */
s32 TakeGilOpcode(void)
{
    s32 gil;

    TRACE_OPCODE("gold-", 5)
    gil = (u16)ReadFieldArgumentWord(1, 2);
    gil |= (u16)ReadFieldArgumentWord(2, 4) << 16;
    TakeGil(gil);
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800D3CA8 GetGilOpcode
 * WHAT IT DOES: Opcode 3B, chgld: puts the party's money into two variables.
 * HOW: The low half goes into the first, the high half into the second.
 * Entry: nothing. Exit: goes on.
 */
s32 GetGilOpcode(void)
{
    s32 gil;

    TRACE_OPCODE("chgld", 3)
    gil = GetGil();
    WriteFieldVariableWord(1, 2, gil);
    WriteFieldVariableWord(2, 3, gil >> 16);
    PLACE += 4;
    return GO_ON;
}
