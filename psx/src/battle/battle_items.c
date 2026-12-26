/* Items in a battle: those a waiting action has set aside, and the bag they go back to. */
#include "ff7.h"
#include "battle_rules.h"

#define KEPT 16

typedef struct {
    s16 actor;                          /* 0x0 */
    s16 item;                           /* 0x2 */
} KeptItem;

extern s32 returnedItemRead;
extern s32 returnedItemWrite;
extern s16 returnedItems[];
extern KeptItem reservedItems[];
extern Accessory accessoryRecords[];
extern Armor armorRecords[];
extern u8 battleItemRows;
extern u8 battleItemsChanged;

/*
 * @routine battle 800A55BC ClearReservedItems
 * WHAT IT DOES: Empties the table of items that are set aside.
 * HOW: Sets all 16 entries to -1.
 * Entry: nothing. Exit: nothing.
 */
void ClearReservedItems(void)
{
    s32 i;

    for (i = 0; i < KEPT; i++) {
        reservedItems[i].actor = -1;
        reservedItems[i].item = -1;
    }
}

/*
 * @routine battle 800A55F4 RemoveReservedItem
 * WHAT IT DOES: Forgets an item that was set aside, because the action has used it.
 * HOW: Frees the first entry with that unit and that item.
 * Entry: the unit, the item. Exit: nothing.
 */
void RemoveReservedItem(s16 unit, s16 item)
{
    s32 i;

    for (i = 0; i < KEPT; i++) {
        if (reservedItems[i].actor == unit && reservedItems[i].item == item) {
            reservedItems[i].actor = -1;
            reservedItems[i].item = -1;
            break;
        }
    }
}

/*
 * @routine battle 800A5660 ReserveBattleItem
 * WHAT IT DOES: Sets an item aside for a unit.
 * HOW: Takes the first free entry.
 * Entry: the unit, the item. Exit: nothing.
 */
void ReserveBattleItem(s16 unit, s16 item)
{
    s32 i;

    for (i = 0; i < KEPT; i++) {
        if (reservedItems[i].item == -1) {
            reservedItems[i].actor = unit;
            reservedItems[i].item = item;
            break;
        }
    }
}

/*
 * @routine battle 800A56B0 ReturnReservedItems
 * WHAT IT DOES: Gives back all items set aside for a unit.
 * HOW: They go to a ring of 16 that is emptied into the bag with the next frame.
 * Entry: the unit; 10 stands for items the party has won. Exit: nothing.
 */
void ReturnReservedItems(s16 unit)
{
    s16 item;
    s32 i;

    for (i = 0; i < KEPT; i++) {
        item = reservedItems[i].item;
        if (item != -1 && reservedItems[i].actor == unit) {
            returnedItems[returnedItemWrite++] = item;
            returnedItemWrite &= 0xF;
            reservedItems[i].actor = -1;
            reservedItems[i].item = -1;
        }
    }
}

/*
 * @routine battle 800A5750 PutBackReturnedItems
 * WHAT IT DOES: Puts the items of the ring into the bag.
 * HOW: A kind that is there already grows, up to 99. A new kind takes the first free line and gets its
 *      targets and its locks from the table it belongs to: items, weapons, armor or accessories. The menu
 *      is told to draw the bag again and how many rows of two it has.
 * Entry: nothing. Exit: nothing.
 */
void PutBackReturnedItems(void)
{
    BattleItem *line;
    BattleItem *new;
    s32 rows;
    s32 free;
    s32 i;
    s16 item;

    while (returnedItemWrite != returnedItemRead) {
        free = -1;
        if ((item = returnedItems[returnedItemRead++]) < 384) {
            rows = 0;
            for (i = 0; i < BAG; i++) {
                line = &battleItems[i];
                if (line->item == item) {
                    if (line->count < 99) {
                        line->count++;
                    }
                    break;
                }
                if (line->item == NOTHING && free == -1) {
                    free = i;
                }
            }
            if (i == BAG && free != -1) {
                new = &battleItems[free];
                new->item = item;
                new->count = 1;
                new->targetFlags = 3;
                if (item < 128) {
                    new->targetFlags = itemRecords[item].targetFlags;
                    new->restrictions = itemRecords[item].restrictMask;
                } else if (item < 256) {
                    new->targetFlags = weaponTable[item - 128].targetFlags;
                    new->restrictions = weaponTable[item - 128].restrictMask;
                } else if (item < 288) {
                    new->restrictions = armorRecords[item - 256].restrictMask;
                } else if (item < 320) {
                    new->restrictions = accessoryRecords[item - 288].restrictMask;
                }
                new->restrictions &= 0xB;
                rows = (free + 1) / 2;
            }
            battleItemsChanged = 255;
            if (battleItemRows < rows) {
                battleItemRows = rows;
            }
        }
        returnedItemRead &= 0xF;
    }
}

/*
 * @routine battle 800A5990 PickRandomSpareWeapon
 * WHAT IT DOES: Chooses a weapon to throw at random.
 * HOW: Draws one of the bag's lines that may be thrown. When it is no weapon nothing is thrown.
 * Entry: nothing. Exit: the weapon's item number, or 0xFFFF; the menu takes it from the bag.
 */
u16 PickRandomSpareWeapon(void)
{
    s32 id;
    s32 lock;
    s32 count;
    s32 i;
    u16 chosen;
    u16 item;
    u16 list[BAG];

    chosen = NOTHING;
    count = 0;
    for (i = 0; i < BAG; i++) {
        id = battleItems[i].item;
        lock = battleItems[i].restrictions;
        if (id != NOTHING && !(lock & 9)) {
            list[count] = id;
            count++;
        }
    }
    if (count) {
        item = list[BattleRandomBelow(count)];
        if (item >= 128 && item < 256) {
            QueueBattleEvent(TO_MENU, 0, 16, item);
            chosen = item;
        }
    }
    return chosen;
}
