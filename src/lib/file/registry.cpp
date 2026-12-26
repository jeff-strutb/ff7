#include "game.h"

/* WHAT IT DOES: Frees a registry with its list.
 * HOW: The list hands each object to the routine that frees it.
 * Entry: the registry; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x006A21B0 ff7 FreeObjectRegistry */
void FreeObjectRegistry(int *registryArg)
{
    if (registryArg) {
        FreeLinkedList((TextureImage *)*registryArg);
        FreeMemory((int)registryArg, "C:\\lib\\src\\file\\registry.cpp", 14);
    }
}

/* WHAT IT DOES: Makes an empty registry of objects.
 * HOW: A registry is only the address of a linked list. If the list cannot be made, the
 *      registry is freed again.
 * Entry: the routine that frees an object.
 * Exit: returns the registry, or 0. */
/* @implements 0x006A21DC ff7 MakeObjectRegistry */
int *MakeObjectRegistry(void *freeRoutine)
{
    int noList;
    int *record;

    noList = 1;
    record = (int *)AllocateClearedMemory(1, 4, "C:\\lib\\src\\file\\registry.cpp", 24);
    if (record) {
        *record = (int)MakeLinkedList((int)freeRoutine);
        if (*record) {
            noList = 0;
        }
    }
    if (noList) {
        FreeObjectRegistry(record);
        record = 0;
    }
    return record;
}

/* WHAT IT DOES: Finds an object in a registry with a compare routine.
 * HOW: Searches its list from the start; the place in the list is not kept.
 * Entry: the value to compare with, the compare routine, the registry.
 * Exit: returns the first object that fits, or 0. */
/* @implements 0x006A2245 ff7 FindInRegistry */
PolygonSet *FindInRegistry(void *searchKey, int compareRoutine, int *registry)
{
    PolygonSet *found;
    PolygonSet *curResult;
    int foundPlace;

    curResult = 0;
    if (registry) {
        found = FindListItem(&foundPlace, compareRoutine, (int)searchKey, (TextureImage *)*registry);
        curResult = found;
    }
    return curResult;
}

/* WHAT IT DOES: Finds an object in a registry with a routine that takes two values.
 * HOW: Calls the routine for each object from the start of the list until it answers yes.
 * Entry: the two values, the routine, the registry.
 * Exit: returns the first object that fits, or 0. */
/* @implements 0x006A2282 ff7 FindInRegistryByKeys */
PolygonSet *FindInRegistryByKeys(int firstKey, int secondKey, int testRoutine, int *registry)
{
    ListNode *node;
    PolygonSet *result;

    result = 0;
    if (registry) {
        node = (ListNode *)*(int *)((char *)*registry + 12);
        while (node) {
            if (((int (*)(int, int, int))testRoutine)(firstKey, secondKey, (int)node->item)) {
                result = node->item;
                break;
            }
            node = node->nextNode;
        }
    }
    return result;
}

/* WHAT IT DOES: Adds an object to a registry.
 * HOW: Puts it at the end of the list.
 * Entry: the object, the registry.
 * Exit: nothing. */
/* @implements 0x006A22DB ff7 AddToRegistry */
void AddToRegistry(void *newObject, int *registry)
{
    if (registry) {
        AddListItemLast((int)newObject, *registry);
    }
}

/* WHAT IT DOES: Takes an object out of a registry.
 * HOW: The list frees the object with its routine.
 * Entry: the object, the registry.
 * Exit: nothing. */
/* @implements 0x006A22F8 ff7 RemoveFromRegistry */
void RemoveFromRegistry(PolygonSet *oldObject, int *registry)
{
    if (registry) {
        RemoveListItem(oldObject, (TextureImage *)*registry);
    }
}

/* WHAT IT DOES: Calls a routine for each object of a registry.
 * HOW: Goes through the list from the start until the routine returns 0.
 * Entry: the routine, a value it gets as well, the registry.
 * Exit: nothing. */
/* @implements 0x006A2315 ff7 ForEachInRegistry */
void ForEachInRegistry(int routine, int passedValue, int *registry)
{
    if (registry) {
        ForEachListItem(routine, passedValue, (TextureImage *)*registry);
    }
}
