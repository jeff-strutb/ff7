#include "game.h"

/* WHAT IT DOES: Copies a text to the preview of a saved game.
 * HOW: Stops behind 255, which it copies too, or at the limit that was set.
 * Entry: place for the text, the text.
 * Exit: nothing. */
/* @implements 0x00718A80 ff7 CopySavedText */
void CopySavedText(u8 *target, u8 *source)
{
    int letter;

    for (letter = 0; letter < savedTextLimit; letter++) {
        *target = *source;
        if (*source == 255) {
            break;
        }
        target++;
        source++;
    }
}

/* WHAT IT DOES: Writes the preview of a saved game: party, level, money, time, place and window
 *      colours.
 * HOW: Name, level and points come from the first place of the party that is not empty. The
 *      number of the character is used as that of the record without looking it up. The colours
 *      of the four corners are written out one after the other.
 * Entry: nothing.
 * Exit: nothing; the preview at the start of the saved game is set. */
/* @implements 0x00718AD3 ff7 FillSavePreview */
void FillSavePreview(void)
{
    int theCharacter;
    int member;

    for (member = 0; member < 3; member++) {
        previewParty[member] = partyMembers[member];
    }
    SetSavedTextLimit(16);
    for (member = 0; member < 3; member++) {
        theCharacter = partyMembers[member];
        if (theCharacter != 255) {
            CopySavedText((u8 *)previewName, (u8 *)(theCharacter * 132 + (int)&characterRecords[0].name));
            previewLevel = characterRecords[theCharacter].level;
            previewHp = memberStats[member].hp;
            previewMaxHp = memberStats[member].maxHp;
            previewMp = memberStats[member].mp;
            previewMaxMp = memberStats[member].maxMp;
            break;
        }
    }
    for (member = 0; member < 12; member++) {
        if (member > 2 && member < 6) {
            previewColourLowerLeft[member] = chosenWindowRed[member];
        } else if (member > 5 && member < 9) {
            previewColourUpperRight[member] = chosenWindowRed[member];
        } else {
            previewWindowColours[member] = chosenWindowRed[member];
        }
    }
    previewGil = partyGil;
    previewSeconds = playSeconds;
    SetSavedTextLimit(24);
    CopySavedText((u8 *)previewPlaceName, &mapName[0]);
}

/* WHAT IT DOES: Sets how many letters are copied to the preview at most.
 * HOW: Stores the number: 16 for the name, 24 for the place.
 * Entry: number of letters.
 * Exit: nothing. */
/* @implements 0x00718C7D ff7 SetSavedTextLimit */
void SetSavedTextLimit(int letterCount)
{
    savedTextLimit = letterCount;
}

/* WHAT IT DOES: Works out the 16 bit checksum of a saved game.
 * HOW: A checksum by division with the number 0x1021, starting with 0xFFFF; all bits are turned
 *      over at the end.
 * Entry: number of bytes, the bytes.
 * Exit: the checksum. */
/* @implements 0x00718C8A ff7 ComputeSaveChecksum */
u16 ComputeSaveChecksum(u16 size, u8 *bytes)
{
    u16 bit;
    u16 at;
    u16 checksum;

    checksum = 0xffff;
    for (at = 0; at < size; at++) {
        checksum ^= bytes[at] * 256;
        for (bit = 0; bit < 8; bit++) {
            if (checksum & 0x8000) {
                checksum = checksum * 2 ^ 0x1021;
            } else {
                checksum <<= 1;
            }
        }
    }
    return ~checksum & 0xffff;
}

/* WHAT IT DOES: Does nothing and gives 0. It stands behind the checksum; purpose not known.
 * HOW: It is empty. Nothing calls it.
 * Entry: none.
 * Exit: always 0. */
/* @implements 0x00718D4D ff7 IdleSaveCheck */
s16 IdleSaveCheck(void)
{
    return 0;
}

/* WHAT IT DOES: Gives the place of one record of 84 bytes in a table of previews.
 * HOW: Nothing calls it.
 * Entry: number of the record.
 * Exit: its address. */
/* @implements 0x00718D55 ff7 GetSavePreviewRecord */
int GetSavePreviewRecord(int recordNumber)
{
    return recordNumber * 84 + (int)savePreviewTable;
}

/* WHAT IT DOES: Does nothing and gives 0. It stands behind the preview of the saved games;
 *      purpose not known.
 * HOW: It is empty. Nothing calls it.
 * Entry: none.
 * Exit: always 0. */
/* @implements 0x00718D65 ff7 IdleSavePreview */
s16 IdleSavePreview(void)
{
    return 0;
}
