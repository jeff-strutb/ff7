/* @build old late G8 */
/* The stock of items and of materia: putting in, taking out and looking for something. */
#include "menu_records.h"

#define MOST_OF_ONE 99
#define SUMMON_COLOUR 10                /* the number GetMateriaColour gives for summons */
#define ENEMY_SKILL 44
#define SOUND_415 415

/* What is noted when a piece of materia is put in the stock. */
#define OWNED_SUMMON 1
#define OWNED_ENEMY_SKILL 2

extern u8 materia_worth[];                 /* what a materia is worth when the stock is full */
extern u8 new_materia[];                 /* the pieces born after a battle */

void NoteBornMateria(s32 materia);

/*
 * @routine main 80025288 TakeItem
 * WHAT IT DOES: Takes a number of one item from the stock.
 * HOW: Number and count are packed in one half word. When no more are there than are taken the place is
 * emptied.
 * Entry: the item with its count. Exit: what was taken, or 0xFFFF when there is none.
 */
s32 TakeItem(u16 item)
{
    s32 number;
    s32 count;
    s32 i;
    u16 taken;

    number = item & ITEM_NUMBER;
    count = item >> ITEM_COUNT_SHIFT;
    taken = NO_ITEM;
    for (i = 0; i < ITEM_PLACES; i++) {
        if (savedGame.itemStock[i] != NO_ITEM && number == (savedGame.itemStock[i] & ITEM_NUMBER)) {
            if (count < savedGame.itemStock[i] >> ITEM_COUNT_SHIFT) {
                taken = item | count * ONE_ITEM;
                savedGame.itemStock[i] = ((savedGame.itemStock[i] >> ITEM_COUNT_SHIFT) - count) * ONE_ITEM | number;
            } else {
                taken = savedGame.itemStock[i];
                savedGame.itemStock[i] = NO_ITEM;
            }
            return taken;
        }
    }
    return taken;
}

/*
 * @routine main 80025310 FindItem
 * WHAT IT DOES: Looks for an item in the stock.
 * HOW: Goes through all places. The count of the item asked for does not matter.
 * Entry: the item. Exit: its place's half word, number and count, or 0xFFFF when there is none.
 */
u16 FindItem(u16 item)
{
    s32 number;
    s32 i;
    u16 found;

    number = item & ITEM_NUMBER;
    found = NO_ITEM;
    for (i = 0; i < ITEM_PLACES; i++) {
        if (savedGame.itemStock[i] != NO_ITEM && number == (savedGame.itemStock[i] & ITEM_NUMBER)) {
            found = savedGame.itemStock[i];
            return found;
        }
    }
    return found;
}

/*
 * @routine main 80025360 PlayMenuTryoutSound
 * WHAT IT DOES: Plays the sound with number 415. Nothing is known to reach it.
 * HOW: Hands the number on.
 * Entry: nothing. Exit: nothing.
 */
void PlayMenuTryoutSound(void)
{
    SoundPlayInMenu(SOUND_415);
}

/*
 * @routine main 80025380 AddItem
 * WHAT IT DOES: Puts a number of one item in the stock.
 * HOW: Adds to the place that holds it already, 99 at most, or takes the first empty place. With no place
 * left the item is lost.
 * Entry: the item with its count. Exit: nothing.
 */
void AddItem(u16 item)
{
    s32 number;
    s32 count;
    s32 i;

    number = item & ITEM_NUMBER;
    count = item >> ITEM_COUNT_SHIFT;
    for (i = 0; i < ITEM_PLACES; i++) {
        if (savedGame.itemStock[i] != NO_ITEM && number == (savedGame.itemStock[i] & ITEM_NUMBER)) {
            count += savedGame.itemStock[i] >> ITEM_COUNT_SHIFT;
            if (count > MOST_OF_ONE) {
                count = MOST_OF_ONE;
            }
            savedGame.itemStock[i] = count * ONE_ITEM | number;
            return;
        }
    }
    for (i = 0; i < ITEM_PLACES; i++) {
        if (savedGame.itemStock[i] == NO_ITEM) {
            savedGame.itemStock[i] = item;
            return;
        }
    }
}

/*
 * @routine main 8002542C AddMateria
 * WHAT IT DOES: Puts a piece of materia in the first free place of the stock.
 * HOW: Notes when it is a summon or the materia with number 44.
 * Entry: the materia with its AP. Exit: -1, or the materia when there is no free place.
 */
s32 AddMateria(s32 materia)
{
    s32 i;

    for (i = 0; i < MATERIA_PLACES; i++) {
        if (savedGame.materiaStock[i] == NO_MATERIA) {
            savedGame.materiaStock[i] = materia;
            if (GetMateriaColour(materia & 0xFF) == SUMMON_COLOUR) {
                savedGame.ownedMagicKinds |= OWNED_SUMMON;
            }
            if ((materia & 0xFF) == ENEMY_SKILL) {
                savedGame.ownedMagicKinds |= OWNED_ENEMY_SKILL;
            }
            return NO_MATERIA;
        }
    }
    return materia;
}

/*
 * @routine main 800254D8 ClearNewMateria
 * WHAT IT DOES: Empties the list of pieces of materia born after a battle.
 * HOW: Sets their number to 0.
 * Entry: nothing. Exit: nothing.
 */
void ClearNewMateria(void)
{
    new_materia_count = 0;
}

/*
 * @routine main 800254E4 NoteBornMateria
 * WHAT IT DOES: Notes a piece of materia that was born, so that the screens after the battle can tell it.
 * HOW: Writes it behind the others.
 * Entry: the materia's number. Exit: nothing.
 */
void NoteBornMateria(s32 materia)
{
    new_materia[new_materia_count] = materia;
    new_materia_count++;
}

/*
 * @routine main 80025514 AddNewMateria
 * WHAT IT DOES: Puts a new piece of materia in the stock and in the list of new ones.
 * HOW: As AddMateria. With no free place it takes the place of the piece that is worth least, and is not
 * told of.
 * Entry: the materia with its AP. Exit: nothing.
 */
void AddNewMateria(s32 materia)
{
    s32 i;
    s32 replaced;
    u8 least;

    for (i = 0; i < MATERIA_PLACES; i++) {
        if (savedGame.materiaStock[i] == NO_MATERIA) {
            savedGame.materiaStock[i] = materia;
            if (GetMateriaColour(materia & 0xFF) == SUMMON_COLOUR) {
                savedGame.ownedMagicKinds |= OWNED_SUMMON;
            }
            if ((materia & 0xFF) == ENEMY_SKILL) {
                savedGame.ownedMagicKinds |= OWNED_ENEMY_SKILL;
            }
            NoteBornMateria(materia & 0xFF);
            return;
        }
    }
    replaced = NO_MATERIA;
    least = 255;
    for (i = 0; i < MATERIA_PLACES; i++) {
        if (materia_worth[savedGame.materiaStock[i] & 0xFF] < least) {
            least = materia_worth[savedGame.materiaStock[i] & 0xFF];
            replaced = savedGame.materiaStock[i];
        }
    }
    for (i = 0; i < MATERIA_PLACES; i++) {
        if (savedGame.materiaStock[i] == replaced) {
            savedGame.materiaStock[i] = materia;
            return;
        }
    }
}

/*
 * @routine main 80025648 TakeMateria
 * WHAT IT DOES: Does nothing. The field's order that takes a piece of materia calls it.
 * HOW: Returns at once.
 * Entry: nothing it reads. Exit: nothing.
 */
void TakeMateria(void)
{
}

/*
 * @routine main 80025650 CountMateria
 * WHAT IT DOES: Does nothing. The field's order that counts the pieces of one materia calls it.
 * HOW: Returns at once.
 * Entry: nothing it reads. Exit: nothing.
 */
void CountMateria(void)
{
}
