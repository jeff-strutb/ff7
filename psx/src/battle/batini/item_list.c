/* The battle's own list of the party's items. */
#include "ff7.h"
#include "../battle_records.h"

/* The numbers at which the kinds of items begin. */
#define WEAPONS 128
#define ARMORS 256
#define ACCESSORIES 288
#define ITEM_KINDS 320

#define USE_RULES 0xB                   /* may be sold, used in battle, thrown */
#define ONE_ENEMY 3

extern u8 battleItemRows;
extern u16 item_stock[];

/*
 * @routine batini 801B1CB0 LoadBattleItems
 * WHAT IT DOES: Copies the bag to the battle's item list, with what each item can be aimed at and used for.
 * HOW: The rules come from the table of the item's kind. Armour and accessories are only thrown at one
 *      enemy. The rows of the window go down to the last filled place, two items in each, three at least.
 * Entry: nothing. Exit: nothing.
 */
void LoadBattleItems(void)
{
    BattleItem *line;
    u16 *stock;
    s32 filled;
    s32 rows;
    s32 item;
    s32 count;
    s32 targets;
    s32 rules;
    s32 i;

    filled = 0;
    for (i = 0; i < BAG; i++) {
        stock = &item_stock[i];
        item = *stock;
        count = 0;
        targets = 0;
        line = &battleItems[i];
        rules = USE_RULES;
        if (item != NOTHING) {
            count = item >> 9 & 0x7F;
            item &= 0x1FF;
            if (item < WEAPONS) {
                rules = itemRecords[item].restrictMask & USE_RULES;
                targets = itemRecords[item].targetFlags;
            } else if (item < ARMORS) {
                rules = weaponTable[item - WEAPONS].restrictMask & USE_RULES;
                targets = weaponTable[item - WEAPONS].targetFlags;
            } else if (item < ACCESSORIES) {
                rules = armorRecords[item - ARMORS].restrictMask & USE_RULES;
                targets = ONE_ENEMY;
            } else if (item < ITEM_KINDS) {
                rules = accessoryRecords[item - ACCESSORIES].restrictMask & USE_RULES;
                targets = ONE_ENEMY;
            }
            filled = i + 1;
        }
        line->item = item;
        line->count = count;
        line->targetFlags = targets;
        line->restrictions = rules;
    }
    rows = (filled + 1) / 2;
    if (rows < 3) {
        rows = 3;
    }
    battleItemRows = rows;
}
