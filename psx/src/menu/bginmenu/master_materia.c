/* Work the field asks for: counting a character's materia, cutting the HP of the first five characters,
 * and giving the master materia for a set of mastered ones. */
#include "../menu.h"

#define CHARACTERS 9
#define HP_SHARES 5
#define FULL_SHARE 0xFFFF
#define SET_MAGIC 0                     /* the sets of materia that can be changed for one */
#define SET_SUMMONS 1
#define SET_COMMANDS 2
#define SET_BAHAMUTS 3
#define MASTER_MAGIC 73
#define MASTER_SUMMON 90
#define MASTER_COMMAND 48
#define BAHAMUT_ZERO 88
#define MASTERED 0xFFFFFF               /* the AP of a materia that is full */

/* Two places of the saved game: five shares of the HP, and whether a set is complete. */
#define SAVED_HP_SHARES (&savedGame.countdownAndVars[0x194])
#define SAVED_SET_COMPLETE savedGame.unk0E14[0x1FF]

extern u8 magic_materia_set[];
extern u8 summon_materia_set[];
extern u8 command_materia_set[];
extern u8 bahamut_materia_set[];

/*
 * @routine bginmenu 801D01C4 CountWornMateria
 * WHAT IT DOES: Counts the materia a character wears.
 * HOW: It goes through the slots of the weapon and of the armor.
 * Entry: the number of the character's record. Exit: how many slots hold a materia.
 */
s32 CountWornMateria(s32 record)
{
    s32 i;
    s32 count;

    i = 0;
    for (count = i; i < EQUIPMENT_SLOTS; i++) {
        if (savedGame.characterRecords[record].weaponMateria[i] != NO_MATERIA) {
            count++;
        }
    }
    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (savedGame.characterRecords[record].armorMateria[i] != NO_MATERIA) {
            count++;
        }
    }
    return count;
}

/*
 * @routine bginmenu 801D0258 ReadSplitWord
 * WHAT IT DOES: Reads a 16-bit number from two bytes.
 * HOW: The low byte comes first.
 * Entry: where the bytes lie. Exit: the number.
 */
s32 ReadSplitWord(u8 *bytes)
{
    return bytes[0] | bytes[1] << 8;
}

/*
 * @routine bginmenu 801D026C WriteSplitWord
 * WHAT IT DOES: Writes a 16-bit number as two bytes.
 * HOW: The low byte comes first.
 * Entry: where the bytes go, the number. Exit: nothing.
 */
void WriteSplitWord(u8 *bytes, u16 number)
{
    bytes[0] = number;
    bytes[1] = number >> 8;
}

/*
 * @routine bginmenu 801D027C ScaleHitPoints
 * WHAT IT DOES: Leaves the first five characters a share of their HP.
 * HOW: The shares lie in the saved game as two bytes each; 0xFFFF is all. Nobody falls below 1.
 * Entry: nothing. Exit: nothing.
 */
void ScaleHitPoints(void)
{
    s32 i;
    s32 hp;

    for (i = 0; i < HP_SHARES; i++) {
        hp = savedGame.characterRecords[i].hp * ReadSplitWord(&SAVED_HP_SHARES[i * 2]) / FULL_SHARE;
        if (hp <= 0) {
            hp = 1;
        }
        savedGame.characterRecords[i].hp = hp;
    }
}

/*
 * @routine bginmenu 801D0324 TakeMasteredMateria
 * WHAT IT DOES: Takes one mastered materia away from the player.
 * HOW: It looks in the slots of the characters that are there, then in the stock, for the materia with
 *      full AP, and empties the first place it finds.
 * Entry: the materia's number. Exit: nothing.
 */
void TakeMasteredMateria(s32 materia)
{
    s32 i;
    s32 j;

    materia |= ~0xFF;
    for (i = 0; i < CHARACTERS; i++) {
        if (savedGame.availableCharacters >> i & 1) {
            for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                if (savedGame.characterRecords[i].weaponMateria[j] == materia) {
                    savedGame.characterRecords[i].weaponMateria[j] = NO_MATERIA;
                    return;
                }
            }
            for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                if (savedGame.characterRecords[i].armorMateria[j] == materia) {
                    savedGame.characterRecords[i].armorMateria[j] = NO_MATERIA;
                    return;
                }
            }
        }
    }
    for (j = 0; j < MATERIA_PLACES; j++) {
        if (savedGame.materiaStock[j] == materia) {
            savedGame.materiaStock[j] = NO_MATERIA;
            return;
        }
    }
}

/*
 * @routine bginmenu 801D0408 MateriaHasMastered
 * WHAT IT DOES: Tells whether the player has a mastered materia of one number.
 * HOW: It looks in the slots of the characters that are there, then in the stock.
 * Entry: the materia's number. Exit: 1 if there is one, else 0.
 */
s32 MateriaHasMastered(s32 materia)
{
    s32 i;
    s32 j;
    s32 ap;
    s32 number;

    for (i = 0; i < CHARACTERS; i++) {
        if (savedGame.availableCharacters >> i & 1) {
            for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                ap = (u32)savedGame.characterRecords[i].weaponMateria[j] >> 8;
                number = savedGame.characterRecords[i].weaponMateria[j] & 0xFF;
                if (ap == MASTERED && number == materia) {
                    return 1;
                }
            }
            for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                ap = (u32)savedGame.characterRecords[i].armorMateria[j] >> 8;
                number = savedGame.characterRecords[i].armorMateria[j] & 0xFF;
                if (ap == MASTERED && number == materia) {
                    return 1;
                }
            }
        }
    }
    for (j = 0; j < MATERIA_PLACES; j++) {
        ap = (u32)savedGame.materiaStock[j] >> 8;
        number = savedGame.materiaStock[j] & 0xFF;
        if (ap == MASTERED && number == materia) {
            return 1;
        }
    }
    return 0;
}

/*
 * @routine bginmenu 801D0500 MateriaHasAny
 * WHAT IT DOES: Tells whether the player has a materia of one number, whatever its AP.
 * HOW: It looks in the slots of the characters that are there, then in the stock.
 * Entry: the materia's number. Exit: 1 if there is one, else 0.
 */
s32 MateriaHasAny(s32 materia)
{
    s32 i;
    s32 j;

    for (i = 0; i < CHARACTERS; i++) {
        if (savedGame.availableCharacters >> i & 1) {
            for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                if ((savedGame.characterRecords[i].weaponMateria[j] & 0xFF) == materia) {
                    return 1;
                }
            }
            for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                if ((savedGame.characterRecords[i].armorMateria[j] & 0xFF) == materia) {
                    return 1;
                }
            }
        }
    }
    for (j = 0; j < MATERIA_PLACES; j++) {
        if ((savedGame.materiaStock[j] & 0xFF) == materia) {
            return 1;
        }
    }
    return 0;
}

/*
 * @routine bginmenu 801D05C4 CheckMateriaSet
 * WHAT IT DOES: Notes in the saved game whether the player has a whole set of materia.
 * HOW: The magic, the summons and the commands must be mastered. For Bahamut ZERO it is enough to
 *      have the two other Bahamuts.
 * Entry: the set. Exit: the flag in the saved game, 1 if nothing is missing.
 */
void CheckMateriaSet(s32 set)
{
    s32 i;

    SAVED_SET_COMPLETE = 0;
    switch (set) {
    case SET_MAGIC:
        for (i = 0; i < 21; i++) {
            if (!MateriaHasMastered(magic_materia_set[i])) {
                return;
            }
        }
        break;
    case SET_SUMMONS:
        for (i = 0; i < 16; i++) {
            if (!MateriaHasMastered(summon_materia_set[i])) {
                return;
            }
        }
        break;
    case SET_COMMANDS:
        for (i = 0; i < 7; i++) {
            if (!MateriaHasMastered(command_materia_set[i])) {
                return;
            }
        }
        break;
    case SET_BAHAMUTS:
        for (i = 0; i < 2; i++) {
            if (!MateriaHasAny(bahamut_materia_set[i])) {
                return;
            }
        }
        break;
    }
    SAVED_SET_COMPLETE = 1;
}

/*
 * @routine bginmenu 801D0704 TradeMateriaSet
 * WHAT IT DOES: Gives the materia that stands for a whole set, and takes the set away.
 * HOW: One of each materia of the set goes. For Bahamut ZERO nothing is taken.
 * Entry: the set. Exit: nothing.
 */
void TradeMateriaSet(s32 set)
{
    s32 i;

    switch (set) {
    case SET_MAGIC:
        for (i = 0; i < 21; i++) {
            TakeMasteredMateria(magic_materia_set[i]);
        }
        AddMateria(MASTER_MAGIC);
        break;
    case SET_SUMMONS:
        for (i = 0; i < 16; i++) {
            TakeMasteredMateria(summon_materia_set[i]);
        }
        AddMateria(MASTER_SUMMON);
        break;
    case SET_COMMANDS:
        for (i = 0; i < 7; i++) {
            TakeMasteredMateria(command_materia_set[i]);
        }
        AddMateria(MASTER_COMMAND);
        break;
    case SET_BAHAMUTS:
        AddMateria(BAHAMUT_ZERO);
        break;
    }
}
