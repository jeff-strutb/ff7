#include "game.h"

/* WHAT IT DOES: Loads the data of the coaster and the list of its blocks.
 * HOW: Reads both files. The entries of the list are addresses. The first of them is taken off
 *      every entry, so that the list holds offsets. Does nothing when they are there already. A
 *      missing file is not noticed.
 * Entry: the name of the list and the name of the data.
 * Exit: 1. */
/* @implements 0x005EE590 ff7 Object::LoadCoasterData */
int Object::LoadCoasterData(char *listName, char *dataName)
{
    u32 entry;
    u32 listSize;

    if (!((CoasterData *)this)->isLoaded) {
        listSize = 0;
        ((CoasterData *)this)->blocks = this->ReadCoasterFile(dataName, (int *)((int)this + 4));
        ((CoasterData *)this)->blockOffsets = this->ReadCoasterFile(listName, (int *)&listSize);
        ((CoasterData *)this)->oldAddress = *((CoasterData *)this)->blockOffsets;
        for (entry = 0; entry < listSize >> 2; entry++) {
            ((CoasterData *)this)->blockOffsets[entry] -= ((CoasterData *)this)->oldAddress;
        }
        ((CoasterData *)this)->isLoaded = 1;
    }
    return ((CoasterData *)this)->isLoaded;
}

/* WHAT IT DOES: Frees the data of the coaster and the list of its blocks.
 * HOW: Frees what is there and forgets it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EE63C ff7 Object::FreeCoasterData */
void Object::FreeCoasterData(void)
{
    if (((CoasterDataFreed *)this)->blockOffsets) {
        FreeMemory(((CoasterDataFreed *)this)->blockOffsets, "C:\\FF7\\coaster\\psxdata_c.cpp", 70);
    }
    if (((CoasterDataFreed *)this)->blocks) {
        FreeMemory(((CoasterDataFreed *)this)->blocks, "C:\\FF7\\coaster\\psxdata_c.cpp", 72);
    }
    ((CoasterDataFreed *)this)->blockOffsets = 0;
    ((CoasterDataFreed *)this)->blocks = 0;
    ((CoasterDataFreed *)this)->isLoaded = 0;
}

/* WHAT IT DOES: Takes the record of the coaster's data down when the program ends.
 * HOW: Frees what is still there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EE6A0 ff7 Object::DestroyCoasterData */
void Object::DestroyCoasterData(void)
{
    this->FreeCoasterData();
}

/* WHAT IT DOES: Reads a whole file of the coaster into memory.
 * HOW: Finds the name in archive 9, takes memory of its size and reads it.
 * Entry: the name, and the place for the size.
 * Exit: the data, or 0; the size. */
/* @implements 0x005EE6B3 ff7 Object::ReadCoasterFile */
int *Object::ReadCoasterFile(void *fileName, int *size)
{
    MemoryBlock *data;
    int archivePlace;

    archivePlace = 0;
    data = 0;
    archivePlace = FindArchiveFile((char *)fileName, 9);
    if (archivePlace) {
        *size = GetArchiveFileSize((void *)archivePlace, 9);
        if (*size) {
            data = AllocateMemory(*size, "C:\\FF7\\coaster\\psxdata_c.cpp", 100);
            if (data && !ReadArchiveFile((void *)archivePlace, 9, (int)data, *size)) {
                free((int)data);
                data = 0;
            }
        }
    }
    return (int *)data;
}
