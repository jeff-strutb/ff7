#include "game.h"

/* WHAT IT DOES: Takes memory for one place of a linked list.
 * HOW: A list that belongs to the memory routines themselves takes it from the system, so that
 *      they do not call each other for ever; all others take it from the game's memory routine.
 * Entry: the list.
 * Exit: returns the cleared place, or 0. */
/* @implements 0x006996C0 ff7 MakeListNode */
ListNodeAdded *MakeListNode(int *listArg)
{
    return *listArg ? (ListNodeAdded *)calloc(1, 8) : (ListNodeAdded *)AllocateClearedMemory(1, 8, "C:\\lib\\src\\list\\list.cpp", 19);
}

/* WHAT IT DOES: Frees one place of a linked list.
 * HOW: Gives the memory back to where it came from, as the list says. The item is not freed.
 * Entry: the place, the list.
 * Exit: nothing. */
/* @implements 0x006996FA ff7 FreeListNode */
void FreeListNode(ListNode *node, TextureImage *listArg)
{
    if (node) {
        if (listArg->versionOrWidth) {
            free((int)node);
        } else {
            FreeMemory((int)node, "C:\\lib\\src\\list\\list.cpp", 35);
        }
    }
}

/* WHAT IT DOES: Frees a place of a linked list and all that follow it.
 * HOW: Calls itself for the next place first, so the last one is freed first. Each item is
 *      given to the list's free routine if there is one.
 * Entry: the first place to free, the list.
 * Exit: nothing. */
/* @implements 0x0069972E ff7 FreeListNodes */
void FreeListNodes(ListNode *node, TextureImage *list)
{
    if (node) {
        FreeListNodes(node->nextNode, list);
        if (list->bitsPerIndex) {
            ((int (*)(int))list->bitsPerIndex)((int)node->item);
        }
        FreeListNode(node, list);
    }
}

/* WHAT IT DOES: Makes an empty list for the memory routines themselves.
 * HOW: Takes the memory straight from the system and marks the list so that its places come
 *      from there too.
 * Entry: the routine that frees an item.
 * Exit: returns the list, or 0. */
/* @implements 0x00699774 ff7 MakeSystemLinkedList */
TextureImage *MakeSystemLinkedList(int freeRoutine)
{
    TextureImage *list;

    list = (TextureImage *)calloc(1, 32);
    if (list) {
        list->versionOrWidth = 1;
        list->unknownOrHeight = 1;
        list->bitsPerIndex = freeRoutine;
    }
    return list;
}

/* WHAT IT DOES: Makes an empty list with the routine that frees its items.
 * HOW: Takes the memory from the game's memory routine.
 * Entry: the free routine, or 0 when items are not to be freed.
 * Exit: returns the list, or 0. */
/* @implements 0x006997B0 ff7 MakeLinkedList */
void *MakeLinkedList(int freeRoutine)
{
    NewLinkedList *theList;

    theList = (NewLinkedList *)AllocateClearedMemory(1, 32, "C:\\lib\\src\\list\\list.cpp", 76);
    if (theList) {
        theList->madeMark = 1;
        *(int *)((char *)theList + 20) = freeRoutine;
    }
    return theList;
}

/* WHAT IT DOES: Frees a list and all its items.
 * HOW: Frees the places from the last to the first, then the record of the list.
 * Entry: the list; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x006997EA ff7 FreeLinkedList */
void FreeLinkedList(TextureImage *listArg)
{
    if (listArg) {
        FreeListNodes(listArg->hasSeeThroughColour, listArg);
        if (listArg->versionOrWidth) {
            free((int)listArg);
        } else {
            FreeMemory((int)listArg, "C:\\lib\\src\\list\\list.cpp", 98);
        }
    }
}

/* WHAT IT DOES: Frees the list a pointer names and clears the pointer.
 * HOW: Frees the list, then stores 0.
 * Entry: address of the pointer.
 * Exit: nothing. */
/* @implements 0x00699831 ff7 FreeLinkedListAt */
void FreeLinkedListAt(GraphicsState *listPointer)
{
    FreeLinkedList((TextureImage *)listPointer->endRequested);
    listPointer->endRequested = 0;
}

/* WHAT IT DOES: Returns the number of items in a list.
 * HOW: Reads the count the list keeps.
 * Entry: the list; 0 is allowed.
 * Exit: returns the number. */
/* @implements 0x0069984D ff7 CountListItems */
int CountListItems(int list)
{
    int itemTotal;

    itemTotal = 0;
    if (list) {
        itemTotal = *(int *)((char *)list + 8);
    }
    return itemTotal;
}

/* WHAT IT DOES: Adds an item at the start of a list.
 * HOW: In an empty list the new place becomes the last one too.
 * Entry: the item, the list.
 * Exit: nothing. */
/* @implements 0x0069986E ff7 AddListItemFirst */
void AddListItemFirst(int newItem, void *list)
{
    ListNodeAdded *node;

    if (list) {
        node = MakeListNode((int *)list);
        if (node) {
            if (!*(int *)((char *)list + 12)) {
                *(int *)((char *)list + 16) = (int)node;
            }
            node->nextNode = *(int *)((char *)list + 12);
            node->item = newItem;
            *(int *)((char *)list + 12) = (int)node;
            (*(int *)((char *)list + 8))++;
        }
    }
}

/* WHAT IT DOES: Adds an item at the end of a list.
 * HOW: Hangs the new place on the last one, or makes it the first of an empty list.
 * Entry: the item, the list.
 * Exit: nothing. */
/* @implements 0x006998CF ff7 AddListItemLast */
void AddListItemLast(int newItem, int list)
{
    ListNodeAdded *newNode;
    ListNodeAdded *last;

    if (list) {
        newNode = MakeListNode((int *)list);
        if (newNode) {
            last = (ListNodeAdded *)*(int *)((char *)list + 16);
            if (last) {
                last->nextNode = (int)newNode;
            } else {
                *(int *)((char *)list + 12) = (int)newNode;
            }
            *(int *)((char *)list + 16) = (int)newNode;
            newNode->nextNode = 0;
            newNode->item = newItem;
            (*(int *)((char *)list + 8))++;
        }
    }
}

/* WHAT IT DOES: Takes an item out of a list and frees it.
 * HOW: Looks for the first place with the item and closes the gap. The item is given to the
 *      list's free routine if there is one.
 * Entry: the item, the list.
 * Exit: nothing. */
/* @implements 0x00699940 ff7 RemoveListItem */
void RemoveListItem(PolygonSet *oldItem, TextureImage *list)
{
    ListNode *current;
    ListNode *previous;

    if (list) {
        previous = 0;
        current = list->hasSeeThroughColour;
        while (current) {
            if (current->item == oldItem) {
                if (list->isPaletted == (int)current) {
                    list->isPaletted = (int)previous;
                }
                if (previous) {
                    previous->nextNode = current->nextNode;
                } else {
                    list->hasSeeThroughColour = current->nextNode;
                }
                if (list->bitsPerIndex) {
                    ((int (*)(int))list->bitsPerIndex)((int)current->item);
                }
                FreeListNode(current, list);
                (*(int *)&list->hasClearColour)--;
                break;
            }
            previous = current;
            current = current->nextNode;
        }
    }
}

/* WHAT IT DOES: Calls a routine for each item by calls within calls until it returns 0.
 * HOW: Stores the routine in the list and starts with the first place.
 * Entry: the routine, a value it gets as well, the list.
 * Exit: nothing. */
/* @implements 0x006999F7 ff7 ForEachListItemNested */
void ForEachListItemNested(void *routine, int passedValue, void *list)
{
    if (list && routine) {
        *(int *)((char *)list + 24) = (int)routine;
        VisitListNodes((ListNodeNested *)*(int *)((char *)list + 12), passedValue, list);
    }
}

/* WHAT IT DOES: Calls the list's stored routine for a place and all that follow it.
 * HOW: Calls itself for the next place as long as the routine does not return 0.
 * Entry: the place, the value for the routine, the list.
 * Exit: nothing. */
/* @implements 0x00699A28 ff7 VisitListNodes */
void VisitListNodes(ListNodeNested *node, int passedValue, void *list)
{
    if (node && ((int (*)(int, int))*(int *)((char *)list + 24))(node->item, passedValue)) {
        VisitListNodes(node->nextNode, passedValue, list);
    }
}

/* WHAT IT DOES: Calls a routine for each item until it returns 0.
 * HOW: Walks from the first place to the last in a loop.
 * Entry: the routine, a value it gets as well, the list.
 * Exit: nothing. */
/* @implements 0x00699A61 ff7 ForEachListItem */
void ForEachListItem(int routine, int passedValue, TextureImage *list)
{
    ListNode *node;

    if (list && routine) {
        list->paletteIsIndexed = routine;
        node = list->hasSeeThroughColour;
        while (node) {
            if (((int (*)(int, int))routine)((int)node->item, passedValue)) {
                node = node->nextNode;
            } else {
                break;
            }
        }
    }
}

/* WHAT IT DOES: Frees the memory of a list's item.
 * HOW: Serves as the free routine of lists whose items are plain memory.
 * Entry: the item.
 * Exit: nothing. */
/* @implements 0x00699AB0 ff7 FreeListItemMemory */
void FreeListItemMemory(int item)
{
    FreeMemory(item, "C:\\lib\\src\\list\\list.cpp", 266);
}

/* WHAT IT DOES: Copies the items of a list into a new array.
 * HOW: Takes memory for all items at once and copies them in the order of the list, either what
 *      the items point to or the items themselves.
 * Entry: 1 when the items are addresses of the data, 0 when they are the data; size of an item;
 *        the list.
 * Exit: returns the array, or 0 for an empty list or without memory. */
/* @implements 0x00699ACB ff7 MakeArrayFromList */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
MemoryBlock *MakeArrayFromList(int itemsAreAddresses, int itemSize, void *listArg)
{
    ListNodeCopied *nodePtr;
    MemoryBlock *target;
    MemoryBlock *itemArray;

    itemArray = 0;
    if (listArg && (CountListItems((int)listArg) > 0 && (itemArray = AllocateMemory(itemSize * CountListItems((int)listArg), "C:\\lib\\src\\list\\list.cpp", 279)) != 0)) {
        target = itemArray;
        nodePtr = (ListNodeCopied *)*(int *)((char *)listArg + 12);
        while (nodePtr) {
            if (itemsAreAddresses) {
                memcpy(target, (const void *)nodePtr->item, itemSize);
            } else {
                memcpy(target, (const void *)((int)nodePtr + 4), itemSize);
            }
            nodePtr = nodePtr->nextNode;
            *(int *)&target += itemSize;
        }
    }
    return itemArray;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Finds an item with a compare routine and gives the item and its place in the
 *      list.
 * HOW: Calls the routine with the wanted value and each item from the start until it answers
 *      yes.
 * Entry: where to put the place, the compare routine, the wanted value, the list.
 * Exit: returns the item and stores its number from 0; without a find it returns 0 and stores
 *        -1. */
/* @implements 0x00699B93 ff7 FindListItem */
PolygonSet *FindListItem(int *placeResult, int compareRoutine, int searchKey, TextureImage *list)
{
    ListNode *ownNode;
    int index;
    PolygonSet *foundItem;

    index = 0;
    foundItem = 0;
    *placeResult = -1;
    if (list && compareRoutine) {
        ownNode = list->hasSeeThroughColour;
        while (ownNode) {
            if (((int (*)(int, int))compareRoutine)(searchKey, (int)ownNode->item)) {
                *placeResult = index;
                foundItem = ownNode->item;
                break;
            }
            ownNode = ownNode->nextNode;
            index++;
        }
    }
    return foundItem;
}

/* WHAT IT DOES: Finds an item with a compare routine and gives its place in the list.
 * HOW: Uses the search that also gives the item and drops the item.
 * Entry: where to put the place, the compare routine, the wanted value, the list.
 * Exit: returns 1 and stores the number of the item from 0; without a find it returns 0 and
 *        stores -1. */
/* @implements 0x00699C0D ff7 FindListItemIndex */
int FindListItemIndex(int *placeResult, int compareRoutine, PolygonSet *searchKey, TextureImage *list)
{
    PolygonSet *foundItem;
    int unusedValue;
    int wasFound;

    unusedValue = 0;
    wasFound = 0;
    *placeResult = -1;
    if (list && compareRoutine) {
        foundItem = FindListItem(placeResult, compareRoutine, (int)searchKey, list);
        searchKey = foundItem;
        if (*placeResult >= 0) {
            wasFound = 1;
        }
    }
    return wasFound;
}

/* WHAT IT DOES: Puts an item in its place in a sorted list.
 * HOW: Goes on until the compare routine says that the new item does not come after the one in
 *      the list, and puts it before that one. The count of the list is not raised in this case.
 *      If no such item is found, the new one goes to the end.
 * Entry: the compare routine, the item, the list.
 * Exit: nothing. */
/* @implements 0x00699C6D ff7 InsertListItemSorted */
void InsertListItemSorted(int compareRoutine, int newItem, void *list)
{
    int inserted;
    ListNodeAdded *newNode;
    ListNodeAdded *nodePointer;
    ListNodeAdded *previous;

    if (list && compareRoutine) {
        previous = 0;
        nodePointer = (ListNodeAdded *)*(int *)((char *)list + 12);
        if (nodePointer) {
            inserted = 0;
            while (nodePointer) {
                if (((int (*)(int, int))compareRoutine)(newItem, nodePointer->item) <= 0) {
                    newNode = MakeListNode((int *)list);
                    if (newNode) {
                        newNode->nextNode = (int)nodePointer;
                        newNode->item = newItem;
                        if (previous) {
                            previous->nextNode = (int)newNode;
                        } else {
                            *(int *)((char *)list + 12) = (int)newNode;
                        }
                    }
                    inserted = 1;
                    break;
                }
                previous = nodePointer;
                nodePointer = (ListNodeAdded *)nodePointer->nextNode;
            }
            if (!inserted) {
                AddListItemLast(newItem, (int)list);
            }
        } else {
            AddListItemLast(newItem, (int)list);
        }
    }
}

/* WHAT IT DOES: Tells whether two items are the same value.
 * HOW: Compares them as they are; it serves as the compare routine of a search.
 * Entry: the two items.
 * Exit: returns 1 when they are the same, else 0. */
/* @implements 0x00699D47 ff7 AreListItemsSame */
int AreListItemsSame(int first, int second)
{
    return first == second;
}
