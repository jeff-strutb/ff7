#include "game.h"

/* WHAT IT DOES: Loads a whole file of the chase.
 * HOW: Goes to the folder of the chase first. With the archive open it finds the file there,
 *      takes memory for it and reads it; otherwise it reads the single file from the disk. A
 *      failed read frees the memory again.
 * Entry: the place for the size; the name of the file.
 * Exit: returns the data, or 0; the size is stored. */
/* @implements 0x00651E80 ff7 Object::LoadHighwayFile */
MemoryBlock *Object::LoadHighwayFile(int *sizeResult, void *fileName)
{
    MemoryBlock *block;
    void *name;
    void *archiveName;
    void *entry;
    int thisSize;
    MemoryBlock *data;

    ChangeDiskDirectory(highwayDirectory, 0);
    if (highwayUsesArchive) {
        archiveName = fileName;
        entry = (void *)FindArchiveFile((char *)archiveName, 8);
        if (!entry) {
            return 0;
        }
        thisSize = GetArchiveFileSize(entry, 8);
        data = AllocSnowboardMemory(thisSize);
        if (!data) {
            return 0;
        }
        if (!ReadArchiveFile(entry, 8, (int)data, thisSize)) {
            block = data;
            FreeSnowboardMemory((int)block);
            return 0;
        }
        *sizeResult = thisSize;
    } else {
        name = fileName;
        data = LoadWholeFile(sizeResult, (char *)name);
    }
    return data;
}

/* WHAT IT DOES: Loads the data file of the chase and the list of the places in it.
 * HOW: Reads the data and then the list. The first word of the list is the address the data
 *      once stood at; it is taken from every word, so that they count from the start of the
 *      data. Does nothing when they are loaded already.
 * Entry: the name of the list, the name of the data.
 * Exit: returns 1, or 0 when a file is missing. */
/* @implements 0x00651F53 ff7 Object::LoadHighwayData */
int Object::LoadHighwayData(void *listName, void *dataName)
{
    u32 i;
    u32 listSize;

    if (!((HighwayDataFile *)this)->isLoaded) {
        listSize = 0;
        ((HighwayDataFile *)this)->data = (int)this->LoadHighwayFile((int *)((int)this + 4), dataName);
        if (!((HighwayDataFile *)this)->data) {
            return 0;
        }
        ((HighwayDataFile *)this)->blockStarts = (int *)this->LoadHighwayFile((int *)&listSize, listName);
        if (!((HighwayDataFile *)this)->blockStarts) {
            FreeMemory(((HighwayDataFile *)this)->data, "C:\\FF7\\highway\\psxdata.cpp", 83);
            ((HighwayDataFile *)this)->data = 0;
            return 0;
        }
        ((HighwayDataFile *)this)->oldAddress = *((HighwayDataFile *)this)->blockStarts;
        for (i = 0; i < listSize >> 2; i++) {
            ((HighwayDataFile *)this)->blockStarts[i] -= ((HighwayDataFile *)this)->oldAddress;
        }
        ((HighwayDataFile *)this)->isLoaded = 1;
    }
    return ((HighwayDataFile *)this)->isLoaded;
}

/* WHAT IT DOES: Frees the data file of the chase.
 * HOW: Frees the list and the data, in the way they were taken: from the memory of the chase
 *      with the archive, otherwise with a check. Then marks them as not loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00652039 ff7 Object::FreeHighwayData */
void Object::FreeHighwayData(void)
{
    int block;
    int list;

    if (highwayUsesArchive) {
        list = ((HighwayDataFree *)this)->blockStarts;
        FreeSnowboardMemory(list);
        block = ((HighwayDataFree *)this)->data;
        FreeSnowboardMemory(block);
    } else {
        if (((HighwayDataFree *)this)->blockStarts) {
            FreeMemory(((HighwayDataFree *)this)->blockStarts, "C:\\FF7\\highway\\psxdata.cpp", 116);
        }
        if (((HighwayDataFree *)this)->data) {
            FreeMemory(((HighwayDataFree *)this)->data, "C:\\FF7\\highway\\psxdata.cpp", 118);
        }
    }
    ((HighwayDataFree *)this)->blockStarts = 0;
    ((HighwayDataFree *)this)->data = 0;
    ((HighwayDataFree *)this)->isLoaded = 0;
}

/* WHAT IT DOES: Frees what is left of the data file when the program ends.
 * HOW: Frees the list and the data if they are still there, and forgets them.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006520D5 ff7 Object::DestroyHighwayData */
void Object::DestroyHighwayData(void)
{
    if (((HighwayDataEnd *)this)->blockStarts) {
        FreeMemory(((HighwayDataEnd *)this)->blockStarts, "C:\\FF7\\highway\\psxdata.cpp", 132);
    }
    if (((HighwayDataEnd *)this)->data) {
        FreeMemory(((HighwayDataEnd *)this)->data, "C:\\FF7\\highway\\psxdata.cpp", 134);
    }
    ((HighwayDataEnd *)this)->blockStarts = 0;
    ((HighwayDataEnd *)this)->data = 0;
}
