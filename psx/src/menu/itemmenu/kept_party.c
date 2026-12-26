/* Takes a character's equipment off, and keeps the party aside for the parts of the story that are told
 * from the past. */
#include "../menu.h"

/* What is kept. It lies where the stolen materia is kept later. */
typedef struct {
    /* 0x00 */ u8 members[4];
    /* 0x04 */ u8 weapon;
    /* 0x05 */ u8 armor;
    /* 0x08 */ s32 weaponMateria[EQUIPMENT_SLOTS];
    /* 0x28 */ s32 armorMateria[EQUIPMENT_SLOTS];
    /* 0x48 */ s32 stock[3];            /* the first places of the stock of materia */
} KeptParty;

#define KEPT_STOCK 3

extern u8 item_menu_picture[];                 /* a picture file: 64 by 32 in 16 colours */

extern void PictureFileLoad(void *file, s32 x, s32 y, s32 paletteX, s32 paletteY);

/*
 * @routine itemmenu 801D2F00 UnequipCharacter
 * WHAT IT DOES: Puts the materia and the accessory of a character back into the stock.
 * HOW: The weapon and the armor stay on.
 * Entry: the character. Exit: nothing.
 */
void UnequipCharacter(s32 character)
{
    s32 i;

    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (savedGame.characterRecords[character].weaponMateria[i] != NO_MATERIA) {
            AddMateria(savedGame.characterRecords[character].weaponMateria[i]);
            savedGame.characterRecords[character].weaponMateria[i] = NO_MATERIA;
        }
    }
    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (savedGame.characterRecords[character].armorMateria[i] != NO_MATERIA) {
            AddMateria(savedGame.characterRecords[character].armorMateria[i]);
            savedGame.characterRecords[character].armorMateria[i] = NO_MATERIA;
        }
    }
    if (savedGame.characterRecords[character].accessory != NOTHING) {
        AddItem((savedGame.characterRecords[character].accessory + FIRST_ACCESSORY) | ONE_ITEM);
        savedGame.characterRecords[character].accessory = NOTHING;
    }
}

/*
 * @routine itemmenu 801D3018 StorePartyForFlashback
 * WHAT IT DOES: Keeps the party, one character's equipment and the first three pieces of materia in the
 *               stock aside.
 * HOW: The materia is taken away and the weapon becomes the first one. The members and the armor stay.
 * Entry: the character. Exit: nothing.
 */
void StorePartyForFlashback(s32 character)
{
    KeptParty *kept;
    s32 i;

    kept = (KeptParty *)savedGame.stolenMateria;
    for (i = 0; i < PARTY_SIZE; i++) {
        kept->members[i] = savedGame.partyMembers[i];
    }
    kept->weapon = savedGame.characterRecords[character].weapon;
    kept->armor = savedGame.characterRecords[character].armor;
    for (i = 0; i < KEPT_STOCK; i++) {
        kept->stock[i] = savedGame.materiaStock[i];
        savedGame.materiaStock[i] = NO_MATERIA;
    }
    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        kept->weaponMateria[i] = savedGame.characterRecords[character].weaponMateria[i];
        savedGame.characterRecords[character].weaponMateria[i] = NO_MATERIA;
        kept->armorMateria[i] = savedGame.characterRecords[character].armorMateria[i];
        savedGame.characterRecords[character].armorMateria[i] = NO_MATERIA;
    }
    savedGame.characterRecords[character].weapon = 0;
}

/*
 * @routine itemmenu 801D3138 RestorePartyAfterFlashback
 * WHAT IT DOES: Gives back what StorePartyForFlashback kept.
 * HOW: Writes over what is there now.
 * Entry: the same character. Exit: nothing.
 */
void RestorePartyAfterFlashback(s32 character)
{
    KeptParty *kept;
    s32 i;

    kept = (KeptParty *)savedGame.stolenMateria;
    for (i = 0; i < PARTY_SIZE; i++) {
        savedGame.partyMembers[i] = kept->members[i];
    }
    savedGame.characterRecords[character].weapon = kept->weapon;
    savedGame.characterRecords[character].armor = kept->armor;
    for (i = 0; i < KEPT_STOCK; i++) {
        savedGame.materiaStock[i] = kept->stock[i];
    }
    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        savedGame.characterRecords[character].weaponMateria[i] = kept->weaponMateria[i];
        savedGame.characterRecords[character].armorMateria[i] = kept->armorMateria[i];
    }
}

/*
 * @routine itemmenu 801D3228 ItemMenuLoadPicture
 * WHAT IT DOES: Puts the small picture at item_menu_picture into video memory.
 * HOW: The picture goes to 1008, 288 and its palette to 272, 480.
 * Entry: nothing. Exit: nothing.
 */
void ItemMenuLoadPicture(void)
{
    PictureFileLoad(item_menu_picture, 1008, 288, 272, 480);
}
