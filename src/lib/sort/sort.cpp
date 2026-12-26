#include "game.h"

/* WHAT IT DOES: Makes a table of sorted lists for a number of rows and entries.
 * HOW: Takes the record, one bit per row, the first and last entries of the rows and the memory
 *      for all entries. When one step fails, what was taken before is not freed.
 * Entry: number of rows, number of entries.
 * Exit: returns the table, or 0. */
/* @implements 0x006A0850 ff7 MakeSortTable */
int MakeSortTable(int rowTotal, int entryTotal)
{
    int i;
    SortTable *table;

    table = (SortTable *)AllocateClearedMemory(1, 32, "C:\\lib\\src\\sort\\sort.cpp", 25);
    if (!table) {
        return 0;
    }
    i = rowTotal >> 5;
    if (rowTotal % 32) {
        i++;
    }
    table->usedRowBits = (int *)AllocateClearedMemory(i, 4, "C:\\lib\\src\\sort\\sort.cpp", 46);
    if (!table->usedRowBits) {
        return 0;
    }
    table->firstEntries = (int *)AllocateClearedMemory(rowTotal, 4, "C:\\lib\\src\\sort\\sort.cpp", 54);
    if (!table->firstEntries) {
        return 0;
    }
    table->lastEntries = (int *)AllocateClearedMemory(rowTotal, 4, "C:\\lib\\src\\sort\\sort.cpp", 62);
    if (!table->lastEntries) {
        return 0;
    }
    for (i = 0; i < rowTotal; i++) {
        table->lastEntries[i] = 0;
    }
    table->entryStore = (int)AllocateClearedMemory(entryTotal, 12, "C:\\lib\\src\\sort\\sort.cpp", 76);
    if (!table->entryStore) {
        return 0;
    }
    table->freeEntry = (SortTableEntry *)table->entryStore;
    table->rowCount = rowTotal;
    table->capacity = entryTotal;
    table->entryCount = 0;
    return (int)table;
}

/* WHAT IT DOES: Frees a sort table.
 * HOW: Frees each part that is there, then the record.
 * Entry: the table.
 * Exit: returns 0, or 1 without a table. */
/* @implements 0x006A099E ff7 FreeSortTable */
int FreeSortTable(int table)
{
    if (table) {
        if (*(int *)((char *)table + 24)) {
            FreeMemory(*(int *)((char *)table + 24), "C:\\lib\\src\\sort\\sort.cpp", 115);
        }
        if (*(int *)((char *)table + 20)) {
            FreeMemory(*(int *)((char *)table + 20), "C:\\lib\\src\\sort\\sort.cpp", 120);
        }
        if (*(int *)((char *)table + 16)) {
            FreeMemory(*(int *)((char *)table + 16), "C:\\lib\\src\\sort\\sort.cpp", 125);
        }
        if (*(int *)((char *)table + 4)) {
            FreeMemory(*(int *)((char *)table + 4), "C:\\lib\\src\\sort\\sort.cpp", 130);
        }
        FreeMemory(table, "C:\\lib\\src\\sort\\sort.cpp", 133);
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Empties all lists of a sort table.
 * HOW: Starts again at the first entry of the memory and clears the last entries of the rows
 *      and the bits of the used rows.
 * Entry: the table.
 * Exit: returns 0, or 1 without a table. */
/* @implements 0x006A0A4B ff7 ClearSortTable */
int ClearSortTable(SortTable *table)
{
    int i;
    int theLongTotal;

    if (table) {
        table->freeEntry = (SortTableEntry *)table->entryStore;
        for (i = 0; i < table->rowCount; i++) {
            table->lastEntries[i] = 0;
        }
        theLongTotal = table->rowCount >> 5;
        if (table->rowCount % 32) {
            theLongTotal++;
        }
        for (i = 0; i < theLongTotal; i++) {
            table->usedRowBits[i] = 0;
        }
        table->entryCount = 0;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Puts an entry in its place in one row's list.
 * HOW: The first entry of a row sets the row's bit. Later ones go before the first entry whose
 *      value is not smaller, or to the end. When the row has only one entry, the new one goes
 *      before it whatever its value is.
 * Entry: the table, the value to sort by, the row, the item.
 * Exit: returns 0, or 1 when the table is full. */
/* @implements 0x006A0B01 ff7 AddSortTableEntry */
int AddSortTableEntry(SortTable *table, int sortBy, int row, int item)
{
    int bit;
    int bitLong;
    int bits;
    SortTableEntry *current;
    SortTableEntry *previous;

    if (table->entryCount < table->capacity) {
        table->freeEntry->sortValue = sortBy;
        table->freeEntry->sortedItem = item;
        table->freeEntry->nextEntry = 0;
        bitLong = row >> 5;
        bit = row - bitLong * 32;
        bits = table->usedRowBits[bitLong];
        if (!(bits >> bit & 1)) {
            table->usedRowBits[bitLong] = bits | 1 << bit;
            table->firstEntries[row] = (int)table->freeEntry;
            table->lastEntries[row] = (int)table->freeEntry;
            *(int *)table->lastEntries[row] = 0;
        } else {
            previous = (SortTableEntry *)table->firstEntries[row];
            current = (SortTableEntry *)table->firstEntries[row];
            while (current && (current->sortValue < sortBy && (int)previous != table->lastEntries[row])) {
                previous = current;
                current = (SortTableEntry *)current->nextEntry;
            }
            if (current == previous) {
                table->freeEntry->nextEntry = table->firstEntries[row];
                table->firstEntries[row] = (int)table->freeEntry;
            } else if ((int)previous == table->lastEntries[row]) {
                *(int *)table->lastEntries[row] = (int)table->freeEntry;
                table->lastEntries[row] = (int)table->freeEntry;
            } else {
                previous->nextEntry = (int)table->freeEntry;
                table->freeEntry->nextEntry = (int)current;
            }
        }
        table->freeEntry++;
        table->entryCount++;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: An empty function of the sort table; nothing calls it.
 * HOW: Does nothing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006A0CC2 ff7 DoNothingWithSortTable */
void DoNothingWithSortTable(void)
{
}

/* WHAT IT DOES: Calls a routine for each entry row by row in order.
 * HOW: Skips the rows whose bit is not set and walks each other row from its first entry to its
 *      last. The second value the routine gets is never set, so it is whatever was on the
 *      stack.
 * Entry: the table, the routine.
 * Exit: nothing. */
/* @implements 0x006A0CC7 ff7 ForEachSortTableEntry */
void ForEachSortTableEntry(SortTable *table, int routine)
{
    int bit;
    int bitLong;
    int oneUnusedZero;
    int thisRowBits;
    int neverSet;
    int rowIndex;
    SortTableEntryVisited *entry;
    SortTableEntryVisited *visited;

    oneUnusedZero = 0;
    for (rowIndex = 0; rowIndex < table->rowCount; rowIndex++) {
        oneUnusedZero = 0;
        bitLong = rowIndex >> 5;
        bit = rowIndex - bitLong * 32;
        thisRowBits = table->usedRowBits[bitLong];
        if (thisRowBits >> bit & 1) {
            entry = (SortTableEntryVisited *)table->firstEntries[rowIndex];
            do {
                ((int (*)(int, int))routine)(entry->sortedItem, neverSet);
                visited = entry;
                entry = entry->nextEntry;
            } while ((int)visited != table->lastEntries[rowIndex]);
        }
    }
}
