/* Yuffie's theft: takes the 48 best pieces of materia away and gives them back later. */
#include "../menu.h"

#define STOLEN_COUNT 48
#define CHARACTERS 9

#define SAVED_STOLEN_MATERIA ((s32 *)savedGame.stolenMateria)

extern u8 materia_worths[];                 /* the worth of every materia; the higher, the sooner it is taken */
extern s32 stolen_materia[];                /* what is taken, while the best pieces are looked for */

/*
 * @routine itemmenu 801D296C StolenMateriaNothing
 * WHAT IT DOES: Does nothing. Nothing is known to reach it.
 * HOW: An empty body.
 * Entry: nothing. Exit: nothing.
 */
void StolenMateriaNothing(void)
{
}

/*
 * @routine itemmenu 801D2974 StolenMateriaReplace
 * WHAT IT DOES: Puts a better piece of materia in the place of one with a given worth.
 * HOW: The first one of that worth goes out.
 * Entry: the materia, the worth. Exit: nothing.
 */
void StolenMateriaReplace(s32 materia, s32 worth)
{
    s32 i;

    for (i = 0; i < STOLEN_COUNT; i++) {
        if (materia_worths[(u8)stolen_materia[i]] == worth) {
            stolen_materia[i] = materia;
            break;
        }
    }
}

/*
 * @routine itemmenu 801D29C4 StolenMateriaLowestWorth
 * WHAT IT DOES: Gives the lowest worth among the 48 pieces.
 * HOW: Looks through all of them.
 * Entry: nothing. Exit: the worth, 255 at most.
 */
s32 StolenMateriaLowestWorth(void)
{
    s32 i;
    s32 lowest;

    lowest = 255;
    for (i = 0; i < STOLEN_COUNT; i++) {
        if (materia_worths[(u8)stolen_materia[i]] < lowest) {
            lowest = materia_worths[(u8)stolen_materia[i]];
        }
    }
    return lowest;
}

/*
 * @routine itemmenu 801D2A18 StolenMateriaNote
 * WHAT IT DOES: Notes a piece of materia if it is one of the best.
 * HOW: The first 48 are noted as they come. After that a piece takes the place of the one with the
 *      lowest worth, unless its own is lower.
 * Entry: the address of the materia. Exit: nothing.
 */
void StolenMateriaNote(s32 *materia)
{
    s32 i;
    s32 lowest;

    if (*materia == NO_MATERIA) {
        return;
    }
    for (i = 0; i < STOLEN_COUNT; i++) {
        if (stolen_materia[i] == NO_MATERIA) {
            stolen_materia[i] = *materia;
            return;
        }
    }
    lowest = StolenMateriaLowestWorth();
    if (materia_worths[(u8)*materia] < lowest) {
        return;
    }
    StolenMateriaReplace(*materia, lowest);
}

/*
 * @routine itemmenu 801D2ABC PutStolenMateriaInSlot
 * WHAT IT DOES: Puts a piece of materia into the first free slot that somebody has.
 * HOW: Goes from the last character to the first and takes only those that are there. First come the
 *      weapon's slots, then the armor's.
 * Entry: the materia. Exit: 0 when it has a place, 1 when there is no free slot.
 */
s32 PutStolenMateriaInSlot(s32 materia)
{
    s32 character;
    s32 i;
    s32 j;

    for (character = CHARACTERS - 1; character != -1; character--) {
        if (savedGame.availableCharacters >> character & 1) {
            for (i = 0; i < EQUIPMENT_SLOTS; i++) {
                if (savedGame.characterRecords[character].weaponMateria[i] == NO_MATERIA
                    && weaponTable[savedGame.characterRecords[character].weapon].materiaSlots[i]) {
                    savedGame.characterRecords[character].weaponMateria[i] = materia;
                    return 0;
                }
            }
            for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                if (savedGame.characterRecords[character].armorMateria[j] == NO_MATERIA
                    && armorRecords[savedGame.characterRecords[character].armor].materiaSlots[j]) {
                    savedGame.characterRecords[character].armorMateria[j] = materia;
                    return 0;
                }
            }
        }
    }
    return 1;
}

/*
 * @routine itemmenu 801D2C00 RemoveStolenMateria
 * WHAT IT DOES: Takes one piece of materia away from the party.
 * HOW: Looks for the same word in the equipment of all characters that are there, then in the stock, and
 *      empties the first place that holds it.
 * Entry: the materia. Exit: nothing.
 */
void RemoveStolenMateria(s32 materia)
{
    s32 i;
    s32 character;

    for (character = 0; character < CHARACTERS; character++) {
        if (savedGame.availableCharacters >> character & 1) {
            for (i = 0; i < EQUIPMENT_SLOTS; i++) {
                if (savedGame.characterRecords[character].weaponMateria[i] == materia) {
                    savedGame.characterRecords[character].weaponMateria[i] = NO_MATERIA;
                    return;
                }
            }
            for (i = 0; i < EQUIPMENT_SLOTS; i++) {
                if (savedGame.characterRecords[character].armorMateria[i] == materia) {
                    savedGame.characterRecords[character].armorMateria[i] = NO_MATERIA;
                    return;
                }
            }
        }
    }
    for (i = 0; i < MATERIA_PLACES; i++) {
        if (savedGame.materiaStock[i] == materia) {
            savedGame.materiaStock[i] = NO_MATERIA;
            break;
        }
    }
}

/*
 * @routine itemmenu 801D2CDC TakeStolenMateria
 * WHAT IT DOES: Takes the noted pieces away and keeps them in the saved game.
 * HOW: Empty places are kept as they are.
 * Entry: stolen_materia the pieces. Exit: nothing.
 */
void TakeStolenMateria(void)
{
    s32 i;

    for (i = 0; i < STOLEN_COUNT; i++) {
        if (stolen_materia[i] != NO_MATERIA) {
            RemoveStolenMateria(stolen_materia[i]);
        }
    }
    for (i = 0; i < STOLEN_COUNT; i++) {
        SAVED_STOLEN_MATERIA[i] = stolen_materia[i];
    }
}

/*
 * @routine itemmenu 801D2D74 StealBestMateria
 * WHAT IT DOES: Steals the 48 best pieces of materia from the party.
 * HOW: Looks at the equipment of all characters that are there and at the stock, notes the best and takes
 *      them away at the end.
 * Entry: nothing. Exit: nothing.
 */
void StealBestMateria(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 character;

    for (i = 0; i < STOLEN_COUNT; i++) {
        stolen_materia[i] = NO_MATERIA;
    }
    for (character = 0; character < CHARACTERS; character++) {
        if (savedGame.availableCharacters >> character & 1) {
            for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                StolenMateriaNote(&savedGame.characterRecords[character].weaponMateria[j]);
            }
            for (k = 0; k < EQUIPMENT_SLOTS; k++) {
                StolenMateriaNote(&savedGame.characterRecords[character].armorMateria[k]);
            }
        }
    }
    for (m = 0; m < MATERIA_PLACES; m++) {
        StolenMateriaNote(&savedGame.materiaStock[m]);
    }
    TakeStolenMateria();
}

/*
 * @routine itemmenu 801D2E84 ReturnStolenMateria
 * WHAT IT DOES: Gives the stolen materia back.
 * HOW: Each piece goes into a free slot of somebody's equipment. Without one it goes into the stock.
 * Entry: nothing. Exit: nothing.
 */
void ReturnStolenMateria(void)
{
    s32 i;

    for (i = 0; i < STOLEN_COUNT; i++) {
        if (SAVED_STOLEN_MATERIA[i] != NO_MATERIA) {
            if (PutStolenMateriaInSlot(SAVED_STOLEN_MATERIA[i])) {
                AddMateria(SAVED_STOLEN_MATERIA[i]);
            }
        }
    }
}
