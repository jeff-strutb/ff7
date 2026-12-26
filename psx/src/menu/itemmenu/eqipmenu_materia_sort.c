/* The same code as menu/eqipmenu/materia_sort.c, with the addresses of itemmenu (tools/clone.py). */
#include "ff7.h"
#define PARTS_MOST 64
s32 QuickSortItems(void *items, u32 count, s32 (*compare)(), void (*swap)());
void WordsExchange(u32 *left, u32 *right);

/*
 * @routine itemmenu 801D03C8 QuickSortItems
 * WHAT IT DOES: Sorts any list whose entries can be compared and changed over.
 * HOW: Quicksort without recursion. The first entry of a part divides it. The parts still to do lie in
 *      two tables of 64 places, the smaller one is done first. The two routines get the address of
 *      the parameter that holds the list.
 * Entry: the list, its length, the routine that compares two entries and the one that changes them over.
 * Exit: 1, or 0 if the tables were too small.
 */
s32 QuickSortItems(void *items, u32 count, s32 (*compare)(), void (*swap)())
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
