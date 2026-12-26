#include "game.h"

/* WHAT IT DOES: Frees a record of taken memory with its list.
 * HOW: Frees the list of blocks, then the record. Nothing in the program calls it.
 * Entry: the record; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x0065F590 ff7 FreeMemoryTracker */
void FreeMemoryTracker(int tracker)
{
    if (tracker) {
        FreeLinkedListAt((GraphicsState *)(tracker + 4));
        free(tracker);
    }
}

/* WHAT IT DOES: Makes a new record of taken memory.
 * HOW: Takes the memory and turns the recording on. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns the record, or 0. */
/* @implements 0x0065F5B6 ff7 MakeMemoryTracker */
void *MakeMemoryTracker(void)
{
    NewMemoryTracker *tracker;

    tracker = (NewMemoryTracker *)AllocateClearedMemory(1, 8, "C:\\lib\\src\\mem\\mem.cpp", 40);
    if (tracker) {
        tracker->trackingOn = 1;
    }
    return tracker;
}

/* WHAT IT DOES: Turns the recording of one record of taken memory on or off.
 * HOW: Stores the flag. Nothing in the program calls it.
 * Entry: 1 for on, 0 for off; the record.
 * Exit: nothing. */
/* @implements 0x0065F5E6 ff7 SetTrackerState */
void SetTrackerState(int isOn, int *tracker)
{
    if (tracker) {
        *tracker = isOn;
    }
}

/* WHAT IT DOES: Frees what was recorded about one block of memory.
 * HOW: Gives it back to the system. It serves as the free routine of the list of blocks.
 * Entry: the record of the block.
 * Exit: nothing. */
/* @implements 0x0065F5F9 ff7 FreeTrackedBlockRecord */
void FreeTrackedBlockRecord(int blockRecord)
{
    if (blockRecord) {
        free(blockRecord);
    }
}

/* WHAT IT DOES: Frees memory and reports the caller when it was damaged or never taken.
 * HOW: While memory is recorded, every block has 16 marks before and behind it, the values 77
 *      to 92. The block is looked up in the list, the marks are checked, and the first wrong
 *      one goes to the log. Then the block is freed and taken off the list. An address that is
 *      not in the list goes to the log and is not freed. Without recording it is simply freed.
 * Entry: the address, name of the calling source, its line.
 * Exit: nothing. */
/* @implements 0x0065F610 ff7 FreeMemory */
void FreeMemory(int memory, char *sourceName, int lineNumber)
{
    int i;
    u8 *wholeBlock;
    u8 *headerMarks;
    u8 *footer;
    PolygonSet *blockRecordPointer;
    ListNode *nodeHeld;
    int wasFound;
    TextureImage *listUsed;
    int thisMessage[50];

    if (memory) {
        if (memoryTracker && memoryTracker->trackingOn) {
            if (memoryTracker->blockList) {
                wasFound = 0;
                listUsed = memoryTracker->blockList;
                nodeHeld = listUsed->hasSeeThroughColour;
                while (nodeHeld) {
                    blockRecordPointer = nodeHeld->item;
                    if (blockRecordPointer->partOrUserCount == memory) {
                        wholeBlock = (u8 *)blockRecordPointer->heldObject;
                        headerMarks = wholeBlock;
                        footer = (u8 *)((int)wholeBlock + *(int *)&blockRecordPointer->shown * blockRecordPointer->clipOn + 16);
                        for (i = 0; i < 16; i++) {
                            if (headerMarks[i] != i + 77) {
                                sprintf((int)thisMessage, (int)"MEMORY ERROR: MEMORY HEADER CORRUPTED %d %d :MEMORY POINTER %p IN FILE %s LINE %d \n", i, headerMarks[i], memory, (int)sourceName, lineNumber);
                                LogText((char *)thisMessage);
                                break;
                            }
                            if (footer[i] != i + 77) {
                                sprintf((int)thisMessage, (int)"MEMORY ERROR: MEMORY FOOTER CORRUPTED %d %d :MEMORY POINTER %p IN FILE %s LINE %d \n", i, footer[i], memory, (int)sourceName, lineNumber);
                                LogText((char *)thisMessage);
                                break;
                            }
                        }
                        free((int)blockRecordPointer->heldObject);
                        RemoveListItem(nodeHeld->item, memoryTracker->blockList);
                        wasFound = 1;
                        break;
                    }
                    nodeHeld = nodeHeld->nextNode;
                }
                if (!wasFound) {
                    sprintf((int)thisMessage, (int)"MEMORY ERROR: TRIED TO FREE UNALLOCATED MEMORY POINTER %p IN FILE %s LINE %d \n", memory, (int)sourceName, lineNumber);
                    LogText((char *)thisMessage);
                }
            }
        } else {
            free(memory);
        }
    }
}

/* WHAT IT DOES: Takes memory and reports the caller when there is none.
 * HOW: While memory is recorded, 32 bytes more are taken and 16 marks, the values 77 to 92, are
 *      put before and behind the block; size, source and line go on the list of blocks. The
 *      list is made with the first block. The memory is not cleared.
 * Entry: size in bytes, name of the calling source, its line.
 * Exit: returns the address, or 0. */
/* @implements 0x0065F871 ff7 AllocateMemory */
MemoryBlock *AllocateMemory(int byteTotal, char *sourceName, int lineNumber)
{
    int i;
    u8 *headerMarks;
    u8 *footer;
    TextureImage *blockRecordPointer;
    int wholeBlock;
    TextureImage *added;
    int address;

    if (memoryTracker && memoryTracker->trackingOn) {
        address = malloc(byteTotal + 32);
        if (address) {
            if (!memoryTracker->blockList) {
                memoryTracker->blockList = MakeSystemLinkedList((int)FreeTrackedBlockRecord);
            }
            added = (TextureImage *)malloc(24);
            blockRecordPointer = added;
            if (blockRecordPointer) {
                wholeBlock = address;
                blockRecordPointer->versionOrWidth = 1;
                *(int *)((char *)blockRecordPointer + 4) = byteTotal;
                *(int *)((char *)blockRecordPointer + 8) = lineNumber;
                *(int *)((char *)blockRecordPointer + 12) = (int)sourceName;
                *(int *)((char *)blockRecordPointer + 16) = wholeBlock + 16;
                *(int *)((char *)blockRecordPointer + 20) = address;
                headerMarks = (u8 *)wholeBlock;
                footer = (u8 *)(wholeBlock + *(int *)blockRecordPointer * *(int *)((char *)blockRecordPointer + 4) + 16);
                for (i = 0; i < 16; i++) {
                    headerMarks[i] = i + 77;
                    footer[i] = i + 77;
                }
                address = *(int *)((char *)blockRecordPointer + 16);
                AddListItemLast((int)added, (int)memoryTracker->blockList);
            }
        } else {
            LogMemoryShortage(1, byteTotal, sourceName, lineNumber);
        }
    } else {
        address = malloc(byteTotal);
        if (!address) {
            LogMemoryShortage(1, byteTotal, sourceName, lineNumber);
        }
    }
    return (MemoryBlock *)address;
}

/* WHAT IT DOES: Writes to the log that memory could not be taken.
 * HOW: Prints source, line and size as one text.
 * Entry: number of items, size of an item, name of the calling source, its line.
 * Exit: nothing. */
/* @implements 0x0065F9E9 ff7 LogMemoryShortage */
void LogMemoryShortage(int itemTotal, int itemBytes, void *sourceName, int lineNumber)
{
    int message[50];

    sprintf((int)message, (int)"MEMORY ERROR: COULD NOT ALLOCATE MEMORY IN FILE %s LINE %d SIZE %d * %d \n", (int)sourceName, lineNumber, itemTotal, itemBytes);
    LogText((char *)message);
}

/* WHAT IT DOES: Takes memory for a number of items and clears it.
 * HOW: Works like the routine for plain memory, with 16 marks before and behind the block while
 *      memory is recorded, and clears it first.
 * Entry: number of items, size of an item, name of the calling source, its line.
 * Exit: returns the address, or 0. */
/* @implements 0x0065FA29 ff7 AllocateClearedMemory */
void *AllocateClearedMemory(int itemTotal, int itemBytes, char *sourceName, int lineNumber)
{
    int i;
    u8 *header;
    u8 *footerMarks;
    int theRecord;
    int wholeBlock;
    int added;
    int size;
    int address;

    if (memoryTracker && memoryTracker->trackingOn) {
        size = itemTotal * itemBytes + 32;
        address = malloc(size);
        if (address) {
            ClearMemory(size, address);
            if (!memoryTracker->blockList) {
                memoryTracker->blockList = MakeSystemLinkedList((int)FreeTrackedBlockRecord);
            }
            added = malloc(24);
            theRecord = added;
            if (theRecord) {
                wholeBlock = address;
                *(int *)theRecord = itemTotal;
                *(int *)((char *)theRecord + 4) = itemBytes;
                *(int *)((char *)theRecord + 8) = lineNumber;
                *(int *)((char *)theRecord + 12) = (int)sourceName;
                *(int *)((char *)theRecord + 16) = wholeBlock + 16;
                *(int *)((char *)theRecord + 20) = address;
                header = (u8 *)wholeBlock;
                footerMarks = (u8 *)(wholeBlock + *(int *)theRecord * *(int *)((char *)theRecord + 4) + 16);
                for (i = 0; i < 16; i++) {
                    header[i] = i + 77;
                    footerMarks[i] = i + 77;
                }
                address = *(int *)((char *)theRecord + 16);
                AddListItemLast(added, (int)memoryTracker->blockList);
            }
        } else {
            LogMemoryShortage(itemTotal, itemBytes, sourceName, lineNumber);
        }
    } else {
        address = calloc(itemTotal, itemBytes);
        if (!address) {
            LogMemoryShortage(itemTotal, itemBytes, sourceName, lineNumber);
        }
    }
    return (void *)address;
}

/* WHAT IT DOES: Fills memory with zeros.
 * HOW: Calls the compiler's own memset.
 * Entry: number of bytes, the address.
 * Exit: nothing. */
/* @implements 0x0065FBC2 ff7 ClearMemory */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ClearMemory(int byteTotal, int memory)
{
    memset((void *)memory, 0, byteTotal);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Prints every block of one record of taken memory and the total.
 * HOW: Prints a line for each block of the list and adds up the sizes. Nothing is printed while
 *      the recording is off.
 * Entry: the record.
 * Exit: nothing. */
/* @implements 0x0065FBDF ff7 PrintTrackedBlocks */
void PrintTrackedBlocks(MemoryTracker *tracker)
{
    int message[50];
    int total;

    total = 0;
    if (tracker && (tracker->trackingOn && tracker->blockList)) {
        LogText("HEAP START \n");
        ForEachListItem((int)PrintTrackedBlock, (int)&total, tracker->blockList);
        sprintf((int)message, (int)"  HEAP USAGE %d \n", total);
        LogText((char *)message);
        LogText("HEAP END \n");
    }
}

/* WHAT IT DOES: Prints one block of taken memory and adds its size to the total.
 * HOW: Writes source, line, address and size to the log. It is called for each item of the
 *      list.
 * Entry: the record of the block, address of the total.
 * Exit: returns 1, so that the walk goes on. */
/* @implements 0x0065FC63 ff7 PrintTrackedBlock */
int PrintTrackedBlock(TrackedMemoryBlock *item, int *total)
{
    TrackedMemoryBlock *blockRecord;
    int message[50];

    if (item) {
        blockRecord = item;
        sprintf((int)message, (int)"  MEMORY BLOCK: FILE %s LINE %d PTR 0x%p SIZE %d * %d \n", blockRecord->sourceFile, blockRecord->sourceLine, blockRecord->blockAddress, blockRecord->itemCount, blockRecord->itemSize);
        *total += blockRecord->itemCount * blockRecord->itemSize;
        LogText((char *)message);
    }
    return 1;
}

/* WHAT IT DOES: Prints how much memory one record of taken memory holds.
 * HOW: Adds up the sizes of all blocks and prints the sum. Nothing is printed while the
 *      recording is off.
 * Entry: the record.
 * Exit: nothing. */
/* @implements 0x0065FCF6 ff7 PrintTrackedUsage */
void PrintTrackedUsage(MemoryTracker *tracker)
{
    int message[50];
    int total;

    total = 0;
    if (tracker && (tracker->trackingOn && tracker->blockList)) {
        ForEachListItem((int)AddTrackedBlockSize, (int)&total, tracker->blockList);
        sprintf((int)message, (int)"  HEAP USAGE %d \n", total);
        LogText((char *)message);
    }
}

/* WHAT IT DOES: Adds the size of one block of taken memory to the total.
 * HOW: Multiplies the number of items by their size. It is called for each item of the list.
 * Entry: the record of the block, address of the total.
 * Exit: returns 1, so that the walk goes on. */
/* @implements 0x0065FD60 ff7 AddTrackedBlockSize */
int AddTrackedBlockSize(TrackedMemorySize *item, int *total)
{
    TrackedMemorySize *blockRecord;

    if (item) {
        blockRecord = item;
        *total += blockRecord->itemCount * blockRecord->itemSize;
    }
    return 1;
}

/* WHAT IT DOES: Turns the record of taken memory on or off.
 * HOW: Stores the flag in the program's record.
 * Entry: 1 for on, 0 for off.
 * Exit: nothing. */
/* @implements 0x0065FD91 ff7 SetMemoryTracking */
void SetMemoryTracking(int isOn)
{
    if (memoryTracker) {
        memoryTracker->trackingOn = isOn;
    }
}

/* WHAT IT DOES: Prints every block of taken memory and the total.
 * HOW: Does so for the program's record.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065FDA9 ff7 PrintMemoryBlocks */
void PrintMemoryBlocks(void)
{
    PrintTrackedBlocks(memoryTracker);
}

/* WHAT IT DOES: Prints how much memory is taken.
 * HOW: Does so for the program's record.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065FDBC ff7 PrintMemoryUsage */
void PrintMemoryUsage(void)
{
    PrintTrackedUsage(memoryTracker);
}

/* WHAT IT DOES: Copies a block into new memory.
 * HOW: Takes memory of the same size and copies all bytes.
 * Entry: size in bytes, the block.
 * Exit: returns the copy, or 0. */
/* @implements 0x0065FDCF ff7 DuplicateMemory */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void *DuplicateMemory(int byteTotal, int original)
{
    MemoryBlock *duplicate;

    duplicate = AllocateMemory(byteTotal, "C:\\lib\\src\\mem\\mem.cpp", 394);
    if (duplicate) {
        memcpy(duplicate, (const void *)original, byteTotal);
    }
    return duplicate;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Copies a string into new memory.
 * HOW: Copies the letters and the 0 at the end.
 * Entry: the string.
 * Exit: returns the copy, or 0. */
/* @implements 0x0065FE14 ff7 DuplicateString */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void *DuplicateString(s8 *original)
{
    return DuplicateMemory(strlen((const char *)original) + 1, (int)original);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Does nothing; a memory routine without content.
 * HOW: Returns 0. Nothing in the program calls it, and what it was for is not known.
 * Entry: nothing.
 * Exit: returns 0. */
/* @implements 0x0065FE34 ff7 ReturnMemoryZero */
int ReturnMemoryZero(void)
{
    return 0;
}
