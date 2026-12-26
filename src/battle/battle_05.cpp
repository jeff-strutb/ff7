#include "game.h"

/* WHAT IT DOES: Empties the list of reserved items at the start of a battle.
 * HOW: Sets holder and item of all 16 places to -1.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00432F90 ff7 ClearItemReservations */
void ClearItemReservations(void)
{
    int place;

    for (place = 0; place < 16; place++) {
        itemReservations[place].holder = 0xffff;
        itemReservations[place].item = 0xffff;
    }
}

/* WHAT IT DOES: Lifts the reservation of an item when it is used.
 * HOW: Clears the first place that has this holder and this item.
 * Entry: the actor, the item.
 * Exit: nothing. */
/* @implements 0x00432FCC ff7 RemoveReservedItem */
void RemoveReservedItem(s16 actor, s16 item)
{
    int place;

    for (place = 0; place < 16; place++) {
        if (itemReservations[place].holder == actor && itemReservations[place].item == item) {
            itemReservations[place].holder = 0xffff;
            itemReservations[place].item = 0xffff;
            break;
        }
    }
}

/* WHAT IT DOES: Reserves an item for an actor, from the moment the command is chosen until it
 *      is carried out.
 * HOW: Takes the first free one of 16 places.
 * Entry: the actor, or 10 for nobody; the item.
 * Exit: nothing. */
/* @implements 0x00433030 ff7 ReserveBattleItem */
void ReserveBattleItem(s16 actor, s16 item)
{
    int place;

    for (place = 0; place < 16; place++) {
        if (itemReservations[place].item == -1) {
            itemReservations[place].holder = actor;
            itemReservations[place].item = item;
            break;
        }
    }
}

/* WHAT IT DOES: Gives back the items an actor had reserved but did not use.
 * HOW: Puts each one in the ring of items that wait to go back to the item list, and clears its
 *      reservation.
 * Entry: the actor, or 10 for items that belong to nobody.
 * Exit: nothing. */
/* @implements 0x00433082 ff7 ReturnReservedItems */
void ReturnReservedItems(s16 actor)
{
    s16 theItem;
    int place;

    for (place = 0; place < 16; place++) {
        theItem = itemReservations[place].item;
        if (theItem != -1 && itemReservations[place].holder == actor) {
            returnedItems[returnedItemsWrite] = theItem;
            returnedItemsWrite++;
            returnedItemsWrite &= 0xf;
            itemReservations[place].holder = 0xffff;
            itemReservations[place].item = 0xffff;
        }
    }
}

/* WHAT IT DOES: Puts the items that were given back into the item list of the battle again.
 * HOW: Takes them from the ring one by one. An item that is in the list grows by one, up to 99;
 *      otherwise it takes the first free place, with the rules for its use from the table of
 *      its kind: items, weapons, armour, accessories. The open item list is told to start again
 *      and to get more rows when needed.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0043311C ff7 PutBackReturnedItems */
void PutBackReturnedItems(void)
{
    BattleItem *newEntry;
    BattleItem *entry;
    int neededRows;
    int freePlace;
    int ownPlace;
    s16 ownItem;

    while (returnedItemsWrite != returnedItemsRead) {
        ownItem = returnedItems[returnedItemsRead];
        returnedItemsRead++;
        freePlace = -1;
        if (ownItem < 384) {
            neededRows = 0;
            for (ownPlace = 0; ownPlace < 320; ownPlace++) {
                entry = &battleItems[ownPlace];
                if (entry->item == ownItem) {
                    if (entry->count < 99) {
                        entry->count++;
                    }
                    break;
                }
                if (entry->item == 0xffff && freePlace == -1) {
                    freePlace = ownPlace;
                }
            }
            if (ownPlace == 320 && freePlace != -1) {
                newEntry = &battleItems[freePlace];
                newEntry->item = ownItem;
                newEntry->count = 1;
                newEntry->targetFlags = 3;
                if (ownItem < 128) {
                    newEntry->targetFlags = itemUseRules[ownItem].targetFlags;
                    newEntry->restrictions = itemUseRules[ownItem].restrictions;
                } else if (ownItem < 256) {
                    newEntry->targetFlags = weaponTable[ownItem - 128].targetFlags;
                    newEntry->restrictions = weaponTable[ownItem - 128].restrictions;
                } else if (ownItem < 288) {
                    newEntry->restrictions = armorTable[ownItem - 256].restrictions;
                } else if (ownItem < 320) {
                    newEntry->restrictions = accessoryUseRules[ownItem - 288].restrictions;
                }
                newEntry->restrictions &= 0xb;
                neededRows = (freePlace + 1) / 2;
            }
            battleItemsChanged = 255;
            if (battleItemRows < neededRows) {
                battleItemRows = neededRows;
            }
        }
        returnedItemsRead &= 0xf;
    }
}

/* WHAT IT DOES: Picks at random an item that can be thrown and takes it out of the battle items
 *      when it is a weapon.
 * HOW: Makes a list of all items without the restrictions 1 and 8 and picks one of them. Only a
 *      weapon is given; with any other item it fails. An event takes the weapon out of the
 *      list.
 * Entry: nothing.
 * Exit: the weapon, or 0xFFFF. */
/* @implements 0x00433334 ff7 PickRandomSpareWeapon */
u16 PickRandomSpareWeapon(void)
{
    int choice;
    u16 weapon;
    int itemLocal;
    int rules;
    int placeUsed;
    int count;
    s16 theCandidates[320];
    s16 result;

    result = 0xffff;
    count = 0;
    for (placeUsed = 0; placeUsed < 320; placeUsed++) {
        itemLocal = battleItems[placeUsed].item;
        rules = battleItems[placeUsed].restrictions;
        if (itemLocal != 0xffff && !(rules & 9)) {
            theCandidates[count] = itemLocal;
            count++;
        }
    }
    if (count) {
        choice = BattleRandomBelow(count);
        weapon = theCandidates[choice];
        if (weapon >= 128 && weapon < 256) {
            QueueBattleEvent(0, 0, 16, weapon);
            result = weapon;
        }
    }
    return result;
}
