#include "game.h"

/* WHAT IT DOES: Sorts the magic list of a party member into the order chosen in the settings.
 * HOW: Copies the 56 entries, notes the place of each spell and empties the list. The fixed
 *      order of the spells is spread over four groups of 24 places: the upper three bits of a
 *      place give the kind of spell, and the setting decides which group each kind goes to.
 *      Every row of three with at least one known spell is then written back, with empty places
 *      left where a spell is missing. The last pass runs over 72 entries, magic and summons
 *      together, and clears one byte of the entries of spell 25 and of summon 15.
 * Entry: index of the party slot.
 * Exit: nothing; the list of that slot is changed. */
/* @implements 0x005DD670 ff7 ArrangeMagicMenu */
void ArrangeMagicMenu(int member)
{
    int entryNumber;
    int cell;
    u8 *menuRow;
    u8 wantedSpell;
    u8 ownedSpell;
    u8 oneOrderPlace;
    int orderSetting;
    int savedList;
    int savedListRest[111];
    u8 entryOfSpell[56];
    ArrangedMagicEntry *entries;
    int curPlace;
    int indexKept;
    u8 knownSpells[56];
    u8 oneGroupedSpells[96];
    int thisWritePlace;

    entries = (ArrangedMagicEntry *)(member * 0x440 + (int)memberMagicLists);
    orderSetting = optionFlags >> 10 & 7;
    for (indexKept = 0; indexKept < 56; indexKept++) {
        *(Block8 *)((char *)&savedList + indexKept * 8) = ((Block8 *)entries)[indexKept];
        if (entries[indexKept].spell != 255) {
            entryOfSpell[entries[indexKept].spell] = indexKept;
        }
        entries[indexKept].spell = 255;
    }
    for (indexKept = 0; indexKept < 4; indexKept++) {
        for (curPlace = 0; curPlace < 24; curPlace++) {
            *(u8 *)((char *)oneGroupedSpells + indexKept * 24 + curPlace) = 255;
        }
    }
    for (indexKept = 0; indexKept < 54; indexKept++) {
        oneOrderPlace = spellMenuPlaces[indexKept];
        *(u8 *)((char *)oneGroupedSpells + *(u8 *)((char *)spellGroupOrders + (oneOrderPlace >> 5) + orderSetting * 4) * 24 + (oneOrderPlace & 0x1f)) = indexKept;
    }
    for (indexKept = 0; indexKept < 56; indexKept++) {
        knownSpells[indexKept] = 255;
    }
    for (indexKept = 0; indexKept < 56; indexKept++) {
        ownedSpell = *(u8 *)((char *)&savedList + indexKept * 8);
        if (ownedSpell != 255) {
            knownSpells[ownedSpell] = ownedSpell;
        }
    }
    for (indexKept = 0; indexKept < 4; indexKept++) {
        for (curPlace = 0; curPlace < 24; curPlace++) {
            wantedSpell = *(u8 *)((char *)oneGroupedSpells + indexKept * 24 + curPlace);
            if (wantedSpell != 255) {
                *(u8 *)((char *)oneGroupedSpells + indexKept * 24 + curPlace) = knownSpells[wantedSpell];
            }
        }
    }
    thisWritePlace = 0;
    for (indexKept = 0; indexKept < 4; indexKept++) {
        for (curPlace = 0; curPlace < 24; curPlace += 3) {
            menuRow = (u8 *)((int)oneGroupedSpells + indexKept * 24 + curPlace);
            if ((*menuRow & menuRow[1] & menuRow[2]) != 255) {
                for (cell = 0; cell < 3; cell++) {
                    if (menuRow[cell] != 255) {
                        ((Block8 *)entries)[thisWritePlace] = ((Block8 *)&savedList)[entryOfSpell[menuRow[cell]]];
                    }
                    thisWritePlace++;
                }
            }
        }
    }
    for (indexKept = 0; indexKept < 72; indexKept++) {
        entryNumber = entries[indexKept].spell;
        if (entryNumber != 255) {
            if (indexKept >= 56) {
                entryNumber += 56;
            }
            switch (entryNumber) {
            case 25:
            case 71:
                *(u8 *)((char *)entries + indexKept * 8 + 4) = 0;
            }
        }
    }
}
