/* The ways the item menu puts the stock in order. */
#include "../menu.h"

/* What Arrange offers, the number SortItemStock takes. */
#define SORT_BY_HAND 0
#define SORT_FIELD 1
#define SORT_BATTLE 2
#define SORT_THROW 3
#define SORT_TYPE 4
#define SORT_NAME 5
#define SORT_MOST 6
#define SORT_LEAST 7

/* What cannot be done with an item. */
#define NOT_IN_BATTLE 2
#define NOT_IN_MENU 4
#define NOT_TO_THROW 8

#define LAST_PLACE 20000                /* an empty place counts as this and goes to the end */

extern u16 item_name_order[];                /* the place of every item in the order of names */

extern s32 GetItemRestrictions(s32 item);
extern s32 QuickSortItems(void *items, u32 count, s32 (*compare)(), void (*swap)());

/*
 * @routine itemmenu 801D0618 ItemWordsExchange
 * WHAT IT DOES: Changes two words of the stock with each other.
 * HOW: By a third place.
 * Entry: the addresses of both. Exit: nothing.
 */
void ItemWordsExchange(u16 *left, u16 *right)
{
    u16 kept;

    kept = *left;
    *left = *right;
    *right = kept;
}

/*
 * @routine itemmenu 801D062C GetItemOrderSign
 * WHAT IT DOES: Gives the sign of a difference.
 * HOW: By two tests.
 * Entry: the difference. Exit: -1, 0 or 1.
 */
s32 GetItemOrderSign(s32 difference)
{
    if (difference) {
        return difference < 0 ? -1 : 1;
    }
    return 0;
}

/*
 * @routine itemmenu 801D0650 CompareItemsByType
 * WHAT IT DOES: Compares two places of the stock by the number of the item.
 * HOW: Usual items come first, then weapons, armor and accessories. An empty place has the highest number.
 * Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
 */
s32 CompareItemsByType(s16 left, s16 right, u16 **list)
{
    return GetItemOrderSign(((*list)[left] & ITEM_NUMBER) - ((*list)[right] & ITEM_NUMBER));
}

/*
 * @routine itemmenu 801D069C CompareItemsByMost
 * WHAT IT DOES: Compares two places of the stock by the count, the largest first.
 * HOW: An empty place counts as none.
 * Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
 */
s32 CompareItemsByMost(s16 left, s16 right, u16 **list)
{
    s16 leftCount;
    s16 rightCount;

    if ((*list)[left] == NO_ITEM) {
        leftCount = 0;
    } else {
        leftCount = (*list)[left] >> 9;
    }
    if ((*list)[right] == NO_ITEM) {
        rightCount = 0;
    } else {
        rightCount = (*list)[right] >> 9;
    }
    return GetItemOrderSign(rightCount - leftCount);
}

/*
 * @routine itemmenu 801D0704 CompareItemsByLeast
 * WHAT IT DOES: Compares two places of the stock by the count, the smallest first.
 * HOW: An empty place counts as 20000.
 * Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
 */
s32 CompareItemsByLeast(s16 left, s16 right, u16 **list)
{
    s16 leftCount;
    s16 rightCount;

    if ((*list)[left] == NO_ITEM) {
        leftCount = LAST_PLACE;
    } else {
        leftCount = (*list)[left] >> 9;
    }
    if ((*list)[right] == NO_ITEM) {
        rightCount = LAST_PLACE;
    } else {
        rightCount = (*list)[right] >> 9;
    }
    return GetItemOrderSign(leftCount - rightCount);
}

/*
 * @routine itemmenu 801D076C CompareItemsByName
 * WHAT IT DOES: Compares two places of the stock by the name of the item.
 * HOW: item_name_order holds the place of each name. An empty place counts as 20000.
 * Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
 */
s32 CompareItemsByName(s16 left, s16 right, u16 **list)
{
    s16 leftPlace;
    s16 rightPlace;

    if ((*list)[left] == NO_ITEM) {
        leftPlace = LAST_PLACE;
    } else {
        leftPlace = item_name_order[(*list)[left] & ITEM_NUMBER];
    }
    if ((*list)[right] == NO_ITEM) {
        rightPlace = LAST_PLACE;
    } else {
        rightPlace = item_name_order[(*list)[right] & ITEM_NUMBER];
    }
    return GetItemOrderSign(leftPlace - rightPlace);
}

/*
 * @routine itemmenu 801D081C CompareItemsForField
 * WHAT IT DOES: Compares two places of the stock: what can be used in the menu comes first.
 * HOW: Such an item counts as 2, another one as 1, an empty place as 0.
 * Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
 */
s32 CompareItemsForField(s16 left, s16 right, u16 **list)
{
    s16 leftValue;
    s16 rightValue;

    if ((*list)[left] == NO_ITEM) {
        leftValue = 0;
    } else {
        leftValue = GetItemRestrictions((*list)[left] & ITEM_NUMBER) & NOT_IN_MENU ? 1 : 2;
    }
    if ((*list)[right] == NO_ITEM) {
        rightValue = 0;
    } else {
        rightValue = GetItemRestrictions((*list)[right] & ITEM_NUMBER) & NOT_IN_MENU ? 1 : 2;
    }
    return GetItemOrderSign(rightValue - leftValue);
}

/*
 * @routine itemmenu 801D08E4 CompareItemsForBattle
 * WHAT IT DOES: Compares two places of the stock: what can be used in battle comes first.
 * HOW: Such an item counts as 2, another one as 1, an empty place as 0.
 * Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
 */
s32 CompareItemsForBattle(s16 left, s16 right, u16 **list)
{
    s16 leftValue;
    s16 rightValue;

    if ((*list)[left] == NO_ITEM) {
        leftValue = 0;
    } else {
        leftValue = GetItemRestrictions((*list)[left] & ITEM_NUMBER) & NOT_IN_BATTLE ? 1 : 2;
    }
    if ((*list)[right] == NO_ITEM) {
        rightValue = 0;
    } else {
        rightValue = GetItemRestrictions((*list)[right] & ITEM_NUMBER) & NOT_IN_BATTLE ? 1 : 2;
    }
    return GetItemOrderSign(rightValue - leftValue);
}

/*
 * @routine itemmenu 801D09AC CompareItemsForThrow
 * WHAT IT DOES: Compares two places of the stock: what can be thrown comes first.
 * HOW: Such an item counts as 2, another one as 1, an empty place as 0.
 * Entry: the two places, the address of the list's address. Exit: below 0, 0 or above 0.
 */
s32 CompareItemsForThrow(s16 left, s16 right, u16 **list)
{
    s16 leftValue;
    s16 rightValue;

    if ((*list)[left] == NO_ITEM) {
        leftValue = 0;
    } else {
        leftValue = GetItemRestrictions((*list)[left] & ITEM_NUMBER) & NOT_TO_THROW ? 1 : 2;
    }
    if ((*list)[right] == NO_ITEM) {
        rightValue = 0;
    } else {
        rightValue = GetItemRestrictions((*list)[right] & ITEM_NUMBER) & NOT_TO_THROW ? 1 : 2;
    }
    return GetItemOrderSign(rightValue - leftValue);
}

/*
 * @routine itemmenu 801D0A74 ItemPlacesExchange
 * WHAT IT DOES: Changes two places of the stock with each other, for the sort.
 * HOW: Works out both addresses.
 * Entry: the two places, the address of the list's address. Exit: nothing.
 */
void ItemPlacesExchange(s16 left, s16 right, u16 **list)
{
    ItemWordsExchange(&(*list)[left], &(*list)[right]);
}

/*
 * @routine itemmenu 801D0AAC SortItemStock
 * WHAT IT DOES: Puts the stock of items into one of seven orders.
 * HOW: Each order has its own routine that compares two places.
 * Entry: the order, 1 to 7; 0 does nothing. Exit: nothing.
 */
void SortItemStock(s32 order)
{
    switch (order) {
    case SORT_BY_HAND:
        break;
    case SORT_FIELD:
        QuickSortItems(savedGame.itemStock, ITEM_KINDS, CompareItemsForField, ItemPlacesExchange);
        break;
    case SORT_BATTLE:
        QuickSortItems(savedGame.itemStock, ITEM_KINDS, CompareItemsForBattle, ItemPlacesExchange);
        break;
    case SORT_THROW:
        QuickSortItems(savedGame.itemStock, ITEM_KINDS, CompareItemsForThrow, ItemPlacesExchange);
        break;
    case SORT_TYPE:
        QuickSortItems(savedGame.itemStock, ITEM_KINDS, CompareItemsByType, ItemPlacesExchange);
        break;
    case SORT_NAME:
        QuickSortItems(savedGame.itemStock, ITEM_KINDS, CompareItemsByName, ItemPlacesExchange);
        break;
    case SORT_MOST:
        QuickSortItems(savedGame.itemStock, ITEM_KINDS, CompareItemsByMost, ItemPlacesExchange);
        break;
    case SORT_LEAST:
        QuickSortItems(savedGame.itemStock, ITEM_KINDS, CompareItemsByLeast, ItemPlacesExchange);
        break;
    }
}
