#include "game.h"

/* WHAT IT DOES: Copies the party's items to the battle's item list with their use rules.
 * HOW: An entry of the stock holds the item in nine bits and how many in seven. Items, weapons,
 *      armour and accessories take their rules from their own tables. The number of rows shown
 *      is half of the last place in use, three at least.
 * Entry: none.
 * Exit: nothing; the item list and the number of rows are set. */
/* @implements 0x005D1490 ff7 LoadBattleItems */
void LoadBattleItems(void)
{
    int itemNumber;
    int targets;
    int amount;
    int limitsValue;
    BattleItem *battleItem;
    int rows;
    int ownPlace;
    int usedPlaces;

    usedPlaces = 0;
    for (ownPlace = 0; ownPlace < 320; ownPlace++) {
        battleItem = &battleItems[ownPlace];
        itemNumber = itemStock[ownPlace];
        amount = 0;
        targets = 0;
        limitsValue = 11;
        if (itemNumber != 0xffff) {
            amount = itemNumber >> 9 & 0x7f;
            itemNumber &= 0x1ff;
            if (itemNumber < 128) {
                limitsValue = itemUseRules[itemNumber].restrictions & 0xb;
                targets = itemUseRules[itemNumber].targetFlags;
            } else if (itemNumber < 256) {
                limitsValue = weaponTable[itemNumber - 128].restrictions & 0xb;
                targets = weaponTable[itemNumber - 128].targetFlags;
            } else if (itemNumber < 288) {
                limitsValue = armorTable[itemNumber - 256].restrictions & 0xb;
                targets = 3;
            } else if (itemNumber < 320) {
                limitsValue = accessoryUseRules[itemNumber - 288].restrictions & 0xb;
                targets = 3;
            }
            usedPlaces = ownPlace + 1;
        }
        battleItem->item = itemNumber;
        battleItem->count = amount;
        battleItem->targetFlags = targets;
        battleItem->restrictions = limitsValue;
    }
    rows = (usedPlaces + 1) / 2;
    if (rows < 3) {
        rows = 3;
    }
    battleItemRows = rows;
}
