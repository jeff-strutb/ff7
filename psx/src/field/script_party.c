/* Opcodes for the party: who is in it, who can be, and who may be changed. The field has a party of its own beside
 * the one the menu and the battles use; each is brought in line with the other when it changes. */
#include "ff7.h"
#include "script_engine.h"

#define FORCE_EMPTY 254     /* in a list of members: the place is to stay empty */

extern u8 party_has_changed;

void SetFieldParty(u8 *members);
void ComparePartyLists(u8 *old, u8 *new, u8 *joined, u8 *gone);
void RemoveFromPartyList(u8 *party, u8 *gone);
void AddToPartyList(u8 *party, u8 *joined);

/*
 * @routine field 800CEB20 GivePlayerToFirstMember
 * WHAT IT DOES: Gives the player the model of the party's first member.
 * HOW: Leaves things as they are when the place is empty or the character has no entity or model.
 * Entry: the field's party. Exit: the player's model in the state of the field.
 */
void GivePlayerToFirstMember(void)
{
    u8 character;
    s16 entity;

    character = savedGame.fieldParty[0];
    if (character != EMPTY) {
        entity = characterEntity[character];
        if (entity != NOBODY) {
            if (entityModel[entity] != NOBODY) {
                STATE->playerSlot = entityModel[entity];
            }
        }
    }
}

/*
 * @routine field 800CEB94 SetEntityCharacterOpcode
 * WHAT IT DOES: Opcode A0, pc: says which character the entity is.
 * HOW: The first member of the party becomes the player's model. All others are hidden and cannot be touched or
 *      spoken to.
 * Entry: nothing. Exit: goes on.
 */
s32 SetEntityCharacterOpcode(void)
{
    s32 i;
    u8 character;

    TRACE_OPCODE("pc", 1)
    character = ARGUMENT(1);
    characterEntity[character] = currentEntity;
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.fieldParty[i] == character) {
            if (i != 0) {
                MODEL_OF(currentEntity).visible = 0;
                MODEL_OF(currentEntity).solidOff = 1;
                MODEL_OF(currentEntity).talkOff = 1;
            } else {
                STATE->playerSlot = entityModel[currentEntity];
            }
            PLACE += 2;
            return GO_ON;
        }
    }
    characterEntity[character] = currentEntity;
    MODEL_OF(currentEntity).visible = 0;
    MODEL_OF(currentEntity).solidOff = 1;
    MODEL_OF(currentEntity).talkOff = 1;
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800CEE44 AddPartyMemberOpcode
 * WHAT IT DOES: Opcode C8, prtyp: takes a character into the party.
 * HOW: He gets the first empty place, or the last one when there is none, and becomes available. One who is in the
 *      party already changes nothing.
 * Entry: nothing. Exit: goes on.
 */
s32 AddPartyMemberOpcode(void)
{
    s32 i;
    s16 bit;
    u8 character;

    TRACE_OPCODE("prtyp", 1)
    character = ARGUMENT(1);
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.fieldParty[i] == character) {
            PLACE += 2;
            GivePlayerToFirstMember();
            SyncMenuParty(0);
            return GO_ON;
        }
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.fieldParty[i] == EMPTY) {
            savedGame.fieldParty[i] = character;
            if (character != EMPTY) {
                bit = character;
                savedGame.availableCharacters |= 1 << bit;
            }
            TRACE_VALUE("p+ ef=", characterEntity[character], 2)
            PLACE += 2;
            GivePlayerToFirstMember();
            SyncMenuParty(1);
            return GO_ON;
        }
    }
    savedGame.fieldParty[2] = character;
    if (character != EMPTY) {
        bit = character;
        savedGame.availableCharacters |= 1 << bit;
    }
    TRACE_VALUE("p+ lf=", characterEntity[character], 2)
    PLACE += 2;
    GivePlayerToFirstMember();
    SyncMenuParty(1);
    return GO_ON;
}

/*
 * @routine field 800CF028 RemovePartyMemberOpcode
 * WHAT IT DOES: Opcode C9, prtym: takes a character out of the party.
 * HOW: Empties his place. He stays available.
 * Entry: nothing. Exit: goes on.
 */
s32 RemovePartyMemberOpcode(void)
{
    s32 i;
    u8 character;

    TRACE_OPCODE("prtym", 1)
    character = ARGUMENT(1);
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.fieldParty[i] == character) {
            savedGame.fieldParty[i] = EMPTY;
            SyncMenuParty(1);
            GivePlayerToFirstMember();
            PLACE += 2;
            return GO_ON;
        }
    }
    SyncMenuParty(1);
    GivePlayerToFirstMember();
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800CF140 SetPartyOpcode
 * WHAT IT DOES: Opcode CA, prtye: sets the whole party.
 * HOW: Hands the three bytes behind the opcode to SetFieldParty.
 * Entry: nothing. Exit: goes on.
 */
s32 SetPartyOpcode(void)
{
    s32 i;
    u8 members[PARTY_SIZE];

    TRACE_OPCODE("prtye", 3)
    for (i = 0; i < PARTY_SIZE; i++) {
        members[i] = ARGUMENT((i + 1));
    }
    SetFieldParty(members);
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CF200 SetPartyFromVariablesOpcode
 * WHAT IT DOES: Opcode 0A, sptye: sets the whole party from variables.
 * HOW: Hands the three arguments to SetFieldParty.
 * Entry: nothing. Exit: goes on.
 */
s32 SetPartyFromVariablesOpcode(void)
{
    s32 i;
    u8 members[PARTY_SIZE];

    TRACE_OPCODE("sptye", 5)
    for (i = 0; i < PARTY_SIZE; i++) {
        members[i] = ReadFieldArgumentByte(i + 1, i + 3);
    }
    SetFieldParty(members);
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800CF2BC GetPartyOpcode
 * WHAT IT DOES: Opcode 0B, gptye: puts the members of the party into three variables.
 * HOW: 255 stands for an empty place.
 * Entry: nothing. Exit: goes on.
 */
s32 GetPartyOpcode(void)
{
    s32 i;

    TRACE_OPCODE("gptye", 5)
    for (i = 0; i < PARTY_SIZE; i++) {
        WriteFieldVariableByte(i + 1, i + 3, savedGame.fieldParty[i]);
    }
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800CF368 SetFieldParty
 * WHAT IT DOES: Sets the whole party of the field from a list.
 * HOW: A 255 in the list is filled with a present member who is not in the list himself; 254 stands for a place that
 *      is to be empty. All who are in the party then become available.
 * Entry: the list of three; it is changed. Exit: nothing.
 */
void SetFieldParty(u8 *members)
{
    s32 j;
    s32 i;
    s16 bit;

    for (i = 0; i < PARTY_SIZE; i++) {
        if (members[i] == EMPTY) {
            continue;
        }
        for (j = 0; j < PARTY_SIZE; j++) {
            if (members[i] == savedGame.fieldParty[j]) {
                savedGame.fieldParty[j] = EMPTY;
            }
        }
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.fieldParty[i] == EMPTY) {
            continue;
        }
        for (j = 0; j < PARTY_SIZE; j++) {
            if (members[j] == EMPTY) {
                members[j] = savedGame.fieldParty[i];
                j = PARTY_SIZE;
            }
        }
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        if (members[i] == FORCE_EMPTY) {
            members[i] = EMPTY;
        }
        savedGame.fieldParty[i] = members[i];
        if (members[i] != EMPTY) {
            bit = members[i];
            savedGame.availableCharacters |= 1 << bit;
        }
    }
    SyncMenuParty(1);
    GivePlayerToFirstMember();
}

/*
 * @routine field 800CF4CC ComparePartyLists
 * WHAT IT DOES: Finds who is new in a party and who has left it.
 * HOW: Compares two lists of three. The results are filled up with 255.
 * Entry: the old party, the new one, where to put the new members and where to put those who are gone. Exit: nothing.
 */
void ComparePartyLists(u8 *old, u8 *new, u8 *joined, u8 *gone)
{
    s32 j;
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++) {
        joined[i] = EMPTY;
        gone[i] = EMPTY;
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        for (j = 0; j < PARTY_SIZE; j++) {
            if (new[i] == old[j]) {
                goto was_there;
            }
        }
        *joined++ = new[i];
    was_there:;
    }
    for (i = 0; i < PARTY_SIZE; i++) {
        for (j = 0; j < PARTY_SIZE; j++) {
            if (old[i] == new[j]) {
                goto still_there;
            }
        }
        *gone++ = old[i];
    still_there:;
    }
}

/*
 * @routine field 800CF5A0 SyncMenuParty
 * WHAT IT DOES: Makes the party of the menu the same as the party of the field.
 * HOW: Only members who differ are changed, so the others keep their places. The parameter is not used.
 * Entry: 1 when the field's party has changed. Exit: party_has_changed, 1 so that the values of the party are worked out again.
 */
void SyncMenuParty(s32 changed)
{
    u8 joined[PARTY_SIZE];
    u8 gone[PARTY_SIZE];

    ComparePartyLists(savedGame.partyMembers, savedGame.fieldParty, joined, gone);
    RemoveFromPartyList(savedGame.partyMembers, gone);
    AddToPartyList(savedGame.partyMembers, joined);
    party_has_changed = 1;
}

/*
 * @routine field 800CF60C SyncFieldParty
 * WHAT IT DOES: Makes the party of the field the same as the party of the menu.
 * HOW: The other way round than SyncMenuParty.
 * Entry: nothing. Exit: nothing.
 */
void SyncFieldParty(void)
{
    u8 joined[PARTY_SIZE];
    u8 gone[PARTY_SIZE];

    ComparePartyLists(savedGame.fieldParty, savedGame.partyMembers, joined, gone);
    RemoveFromPartyList(savedGame.fieldParty, gone);
    AddToPartyList(savedGame.fieldParty, joined);
}

/*
 * @routine field 800CF66C RemoveFromPartyList
 * WHAT IT DOES: Takes characters out of a party.
 * HOW: Their places become empty.
 * Entry: the party, the list of three who are gone. Exit: nothing.
 */
void RemoveFromPartyList(u8 *party, u8 *gone)
{
    s32 j;
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++) {
        for (j = 0; j < PARTY_SIZE; j++) {
            if (gone[i] == party[j]) {
                party[j] = EMPTY;
            }
        }
    }
}

/*
 * @routine field 800CF6C0 AddToPartyList
 * WHAT IT DOES: Puts characters into the empty places of a party.
 * HOW: Each gets the first empty place. The 255s at the list's end change nothing.
 * Entry: the party, the list of three who are new. Exit: nothing.
 */
void AddToPartyList(u8 *party, u8 *joined)
{
    s32 j;
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++) {
        for (j = 0; j < PARTY_SIZE; j++) {
            if (party[j] == EMPTY) {
                party[j] = joined[i];
                break;
            }
        }
    }
}

/*
 * @routine field 800CF718 IfInPartyOpcode
 * WHAT IT DOES: Opcode CB, prtyq: skips a part of the script unless a character is in the party.
 * HOW: The second argument is how far to go, counted from itself.
 * Entry: nothing. Exit: goes on.
 */
s32 IfInPartyOpcode(void)
{
    s32 i;
    u8 character;

    TRACE_OPCODE("prtyq", 2)
    character = ARGUMENT(1);
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.fieldParty[i] == character) {
            TRACE_VALUE("prty=TRUE", 0, 0)
            PLACE += 3;
            return GO_ON;
        }
    }
    TRACE_VALUE("prty=FALSE", 0, 0)
    PLACE += ARGUMENT(2) + 2;
    return GO_ON;
}

/*
 * @routine field 800CF874 IfAvailableOpcode
 * WHAT IT DOES: Opcode CC, membq: skips a part of the script unless a character is available.
 * HOW: The second argument is how far to go, counted from itself.
 * Entry: nothing. Exit: goes on.
 */
s32 IfAvailableOpcode(void)
{
    s16 character;

    TRACE_OPCODE("membq", 2)
    character = ARGUMENT(1);
    if (savedGame.availableCharacters & 1 << character) {
        TRACE_VALUE("memb=TRUE", 0, 0)
        PLACE += 3;
        return GO_ON;
    }
    TRACE_VALUE("memb=FALSE", 0, 0)
    PLACE += ARGUMENT(2) + 2;
    return GO_ON;
}

/*
 * @routine field 800CF9B8 SetAvailableOpcode
 * WHAT IT DOES: Opcode CD, mmb+-: makes a character available, or takes that back.
 * HOW: The first argument says which; 0 also empties his place in the field's party.
 * Entry: nothing. Exit: goes on.
 */
s32 SetAvailableOpcode(void)
{
    s16 available;
    s16 i;
    s16 character;

    TRACE_OPCODE("mmb+-", 3)
    available = ARGUMENT(1);
    character = ARGUMENT(2);
    if (available) {
        savedGame.availableCharacters |= 1 << character;
    } else {
        savedGame.availableCharacters &= ~(1 << character);
        for (i = 0; i < PARTY_SIZE; i++) {
            if (savedGame.fieldParty[i] == character) {
                savedGame.fieldParty[i] = EMPTY;
            }
        }
    }
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800CFAF0 LockCharacterOpcode
 * WHAT IT DOES: Opcode CE, mmblk: locks a character, so the player cannot move him in or out of the party.
 * HOW: Sets his bit.
 * Entry: nothing. Exit: goes on.
 */
s32 LockCharacterOpcode(void)
{
    s16 character;

    TRACE_OPCODE("mmblk", 3)
    character = ARGUMENT(1);
    savedGame.lockedCharacters |= 1 << character;
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800CFB84 UnlockCharacterOpcode
 * WHAT IT DOES: Opcode CF, mmbuk: unlocks a character.
 * HOW: Clears his bit.
 * Entry: nothing. Exit: goes on.
 */
s32 UnlockCharacterOpcode(void)
{
    s16 character;

    TRACE_OPCODE("mmbuk", 3)
    character = ARGUMENT(1);
    savedGame.lockedCharacters &= ~(1 << character);
    PLACE += 2;
    return GO_ON;
}
