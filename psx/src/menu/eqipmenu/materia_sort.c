/* Puts the stock of materia in order. */
#include "materia_menu.h"

#define PARTS_MOST 64
#define EMPTY_KIND 128                  /* an empty place comes after all materia */

#ifdef JAPAN
typedef s16 SwapPlace;
#else
typedef u16 SwapPlace;
#endif

s32 QuickSortMateria(void *items, u32 count, s32 (*compare)(), void (*swap)());
void MateriaExchange(s32 *left, s32 *right);
s32 MateriaCompareKeys(u8 leftKind, u8 rightKind, u32 leftKey, u32 rightKey);
s16 CompareMateria(u16 left, u16 right, s32 **list);
void MateriaExchangePlaces(SwapPlace left, SwapPlace right, s32 **list);

/*
 * @routine eqipmenu 801D2A80 WordsExchange
 * WHAT IT DOES: Changes two words over, for the ends of the parts that are being sorted.
 * HOW: Through a local.
 * Entry: the two words. Exit: nothing.
 */
void WordsExchange(u32 *left, u32 *right)
{
    u32 kept;

    kept = *left;
    *left = *right;
    *right = kept;
}

/*
 * @routine eqipmenu 801D2A94 QuickSortMateria
 * WHAT IT DOES: Sorts any list whose entries can be compared and changed over.
 * HOW: Quicksort without recursion. The first entry of a part divides it. The parts still to do lie in
 *      two tables of 64 places, the smaller one is done first. The two routines get the address of
 *      the parameter that holds the list.
 * Entry: the list, its length, the routine that compares two entries and the one that changes them over.
 * Exit: 1, or 0 if the tables were too small.
 */
s32 QuickSortMateria(void *items, u32 count, s32 (*compare)(), void (*swap)())
{
    u32 firsts[PARTS_MOST];
    u32 lasts[PARTS_MOST];
    u32 last;
    u32 first;
    u32 i;
    u32 parts;

    if (count < 2) {
        return 1;
    }
    parts = 1;
    firsts[0] = 0;
    lasts[0] = count - 1;
    while (parts--) {
        first = firsts[parts];
        i = first + 1;
        last = lasts[parts];
        count = last;
        while (i < last) {
            while (i < last && compare(i, first, &items) <= 0) {
                i++;
            }
            while (i <= last && compare(first, last, &items) <= 0) {
                last--;
            }
            if (i < last) {
                swap(i++, last--, &items);
            }
        }
        if (compare(first, last, &items) > 0) {
            swap(first, last, &items);
        }
        if (last > first) {
            last--;
        }
        if (last > first && count > i && last - first < count - i) {
            WordsExchange(&last, &count);
            WordsExchange(&first, &i);
        }
        if (last > first) {
            firsts[parts] = first;
            lasts[parts] = last;
            parts++;
        }
        if (count > i) {
            firsts[parts] = i;
            lasts[parts] = count;
            parts++;
        }
        if (parts >= PARTS_MOST) {
            return 0;
        }
    }
    return 1;
}

/*
 * @routine eqipmenu 801D2CE4 MateriaExchange
 * WHAT IT DOES: Changes two materia over.
 * HOW: Through a local.
 * Entry: the two words. Exit: nothing.
 */
void MateriaExchange(s32 *left, s32 *right)
{
    s32 kept;

    kept = *left;
    *left = *right;
    *right = kept;
}

/*
 * @routine eqipmenu 801D2CF8 MateriaCompareKeys
 * WHAT IT DOES: Tells which of two materia comes first.
 * HOW: The kind decides, the lower one first. Within a kind the higher key comes first.
 * Entry: the kinds and the keys. Exit: 0 alike, 1 the right one first, -1 the left one first.
 */
s32 MateriaCompareKeys(u8 leftKind, u8 rightKind, u32 leftKey, u32 rightKey)
{
    if (leftKind == rightKind) {
        if (leftKey == rightKey) {
            return 0;
        }
        if (leftKey > rightKey) {
            return -1;
        }
        return 1;
    }
    if (leftKind > rightKind) {
        return 1;
    }
    return -1;
}

/*
 * @routine eqipmenu 801D2D40 CompareMateria
 * WHAT IT DOES: Compares two places of the stock of materia.
 * HOW: The kind is the colour of the materia. The key has the number of the materia on top and the AP
 *      below. Empty places go to the end.
 * Entry: the two places, the address of the list. Exit: above 0 if they stand in the wrong order.
 */
s16 CompareMateria(u16 left, u16 right, s32 **list)
{
    s32 leftKind;
    s32 rightKind;
    u32 leftKey;
    u32 rightKey;

    if ((*list)[left] == NO_MATERIA) {
        leftKind = EMPTY_KIND;
        leftKey = 0;
    } else {
        leftKind = GetMateriaColour((*list)[left]);
        leftKey = ((u32)(*list)[left] >> 8) + ((*list)[left] << 24);
    }
    if ((*list)[right] == NO_MATERIA) {
        rightKind = EMPTY_KIND;
        rightKey = 0;
    } else {
        rightKind = GetMateriaColour((*list)[right]);
        rightKey = ((u32)(*list)[right] >> 8) + ((*list)[right] << 24);
    }
    return MateriaCompareKeys(leftKind, rightKind, leftKey, rightKey);
}

/*
 * @routine eqipmenu 801D2E40 MateriaExchangePlaces
 * WHAT IT DOES: Changes two places of the stock of materia over.
 * HOW: It hands their addresses on.
 * Entry: the two places, the address of the list. Exit: nothing.
 */
void MateriaExchangePlaces(SwapPlace left, SwapPlace right, s32 **list)
{
    MateriaExchange(&(*list)[left], &(*list)[right]);
}

/*
 * @routine eqipmenu 801D2E78 SortMateriaStock
 * WHAT IT DOES: Sorts the stock of materia, for Arrange.
 * HOW: There is only one order, by kind, number and AP.
 * Entry: 0 for that order. Exit: nothing.
 */
void SortMateriaStock(s32 order)
{
    switch (order) {
    case 0:
        QuickSortMateria(savedGame.materiaStock, MATERIA_PLACES, (s32 (*)())CompareMateria, MateriaExchangePlaces);
        break;
    }
}
