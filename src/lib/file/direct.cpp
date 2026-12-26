#include "game.h"

/* WHAT IT DOES: Tells whether a name found in a directory stands for something of its own.
 * HOW: The names "." and ".." do not count.
 * Entry: the name.
 * Exit: 0 for these two names, else 1. */
/* @implements 0x0068E060 ff7 IsRealDirectoryEntry */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int IsRealDirectoryEntry(int entryName)
{
    int isReal;

    isReal = 1;
    if (!strcmp((const char *)entryName, (const char *)".")) {
        isReal = 0;
    }
    if (!strcmp((const char *)entryName, (const char *)"..")) {
        isReal = 0;
    }
    return isReal;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees a list of directory entries.
 * HOW: Frees the names, then the record.
 * Entry: the list; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x0068E0AA ff7 FreeDirectoryList */
void FreeDirectoryList(void *list)
{
    if (list) {
        FreeMemory(*(int *)((char *)list + 4), "C:\\lib\\src\\file\\direct.cpp", 38);
        FreeMemory((int)list, "C:\\lib\\src\\file\\direct.cpp", 39);
    }
}

/* WHAT IT DOES: Makes an empty list for a number of directory entries.
 * HOW: Takes a cleared record and 32 bytes for each name; a list for no entries gets no room
 *      for names.
 * Entry: number of entries.
 * Exit: returns the list, or 0 when there is no memory for the record. */
/* @implements 0x0068E0DE ff7 MakeDirectoryList */
void *MakeDirectoryList(int entryTotal)
{
    NewDirectoryList *list;

    list = (NewDirectoryList *)AllocateClearedMemory(1, 8, "C:\\lib\\src\\file\\direct.cpp", 47);
    if (list) {
        *(int *)list = entryTotal;
        if (entryTotal > 0) {
            *(int *)((char *)list + 4) = (int)AllocateClearedMemory(entryTotal, 32, "C:\\lib\\src\\file\\direct.cpp", 53);
        } else {
            list->entries = 0.0f;
        }
    }
    return list;
}

/* WHAT IT DOES: Counts the entries of a directory that match a pattern.
 * HOW: Walks through the finds of the system and leaves out "." and "..". The attribute 0x10
 *      tells a directory from a file.
 * Entry: 0 for files, 1 for directories, 2 for both; the pattern.
 * Exit: returns the count, 0 for any other kind. */
/* @implements 0x0068E13A ff7 CountDirectoryEntries */
void *CountDirectoryEntries(int entryKind, int pattern)
{
    int entryTotal;
    int ownSearchEnded;
    int unusedAttributes;
    int searchHandle;
    int valid;
    int findData[5];
    int theEntryName[65];

    entryTotal = 0;
    valid = 1;
    switch (entryKind) {
    case 0:
        unusedAttributes = 0;
        break;
    case 1:
        unusedAttributes = 16;
        break;
    case 2:
        unusedAttributes = 16;
        break;
    default:
        valid = 0;
    }
    if (valid) {
        ownSearchEnded = 0;
        searchHandle = _findfirst(pattern, (int)findData);
        if (searchHandle != -1) {
            while (!ownSearchEnded) {
                switch (entryKind) {
                case 0:
                    if (!(findData[0] & 0x10) && IsRealDirectoryEntry((int)theEntryName)) {
                        (*(&entryTotal))++;
                    }
                    break;
                case 1:
                    if (findData[0] & 0x10 && IsRealDirectoryEntry((int)theEntryName)) {
                        (*(&entryTotal))++;
                    }
                    break;
                case 2:
                    if (IsRealDirectoryEntry((int)theEntryName)) {
                        (*(&entryTotal))++;
                    }
                }
                ownSearchEnded = _findnext(searchHandle, (int)findData);
            }
            _findclose(searchHandle);
        }
    }
    return (void *)entryTotal;
}

/* WHAT IT DOES: Makes a list of the files, the directories or both that match a pattern.
 * HOW: Counts the entries first and makes a list for that many. Then it searches again and
 *      copies the names in the order they are found, leaving out "." and "..". Entries beyond
 *      the first count are not taken. The names go into 32 bytes each without a check of their
 *      length.
 * Entry: 0 for files, 1 for directories, 2 for both; the pattern.
 * Exit: returns the list, or 0 when there is no memory. */
/* @implements 0x0068E2DC ff7 ListDirectory */
void *ListDirectory(int entryKind, char *pattern)
{
    void *directory;
    void *entryTotal;
    int entryIndex;
    int searchEnded;
    int ownAttributes;
    int thisSearchHandle;
    int valid;
    int findData[5];
    int theEntryName[65];

    entryTotal = CountDirectoryEntries(entryKind, (int)pattern);
    directory = MakeDirectoryList((int)entryTotal);
    if (directory) {
        valid = 1;
        switch (entryKind) {
        case 0:
            ownAttributes = 0;
            break;
        case 1:
            ownAttributes = 16;
            break;
        case 2:
            ownAttributes = 16;
            break;
        default:
            valid = 0;
        }
        if (valid) {
            entryIndex = 0;
            searchEnded = 0;
            thisSearchHandle = _findfirst((int)pattern, (int)findData);
            if (thisSearchHandle != -1) {
                while (!searchEnded) {
                    if (entryIndex < (int)entryTotal) {
                        switch (entryKind) {
                        case 0:
                            if (!(findData[0] & 0x10) && IsRealDirectoryEntry((int)theEntryName)) {
                                sprintf(*(int *)((char *)directory + 4) + entryIndex * 32, (int)"%s", (int)theEntryName);
                                entryIndex++;
                            }
                            break;
                        case 1:
                            if (findData[0] & 0x10 && IsRealDirectoryEntry((int)theEntryName)) {
                                sprintf(*(int *)((char *)directory + 4) + entryIndex * 32, (int)"%s", (int)theEntryName);
                                entryIndex++;
                            }
                            break;
                        case 2:
                            if (IsRealDirectoryEntry((int)theEntryName)) {
                                sprintf(*(int *)((char *)directory + 4) + entryIndex * 32, (int)"%s", (int)theEntryName);
                                entryIndex++;
                            }
                        }
                    } else {
                        break;
                    }
                    searchEnded = _findnext(thisSearchHandle, (int)findData);
                }
                _findclose(thisSearchHandle);
            }
        }
    }
    return directory;
}

/* WHAT IT DOES: Fills a table with the address of every name of a directory list.
 * HOW: The names lie 32 bytes apart.
 * Entry: the table, the list.
 * Exit: the table is filled; nothing is done when one of the two is missing. */
/* @implements 0x0068E54E ff7 FillDirectoryNameTable */
void FillDirectoryNameTable(int *nameTable, DirectoryList *list)
{
    int i;

    if (nameTable && list) {
        for (i = 0; i < list->entryCount; i++) {
            nameTable[i] = list->entries + i * 32;
        }
    }
}

/* WHAT IT DOES: Makes a table with the address of every name of a directory list.
 * HOW: Takes memory for one address per entry and fills it; the names lie 32 bytes apart. The
 *      memory is not checked before it is used.
 * Entry: the list.
 * Exit: returns the table, or 0 without a list. */
/* @implements 0x0068E597 ff7 MakeDirectoryNameTable */
void *MakeDirectoryNameTable(FoundFileList *list)
{
    int i;
    int nameTable;

    nameTable = 0;
    if (list) {
        nameTable = (int)AllocateClearedMemory(list->entryCount, 4, "C:\\lib\\src\\file\\direct.cpp", 254);
        for (i = 0; i < list->entryCount; i++) {
            *(int *)((char *)nameTable + i * 4) = list->entries + i * 32;
        }
    }
    return (void *)nameTable;
}

/* WHAT IT DOES: Compares two entries of a table of names for sorting.
 * HOW: Follows both addresses to the names and compares them without regard to capitals.
 * Entry: addresses of the two table entries.
 * Exit: the result of the comparison is left for the sort routine. */
/* @implements 0x0068E603 ff7 CompareNameTableEntries */
void CompareNameTableEntries(int *firstEntry, int *secondEntry)
{
    int *left;
    int *second;

    left = firstEntry;
    second = secondEntry;
    _strcmpi(*left, *second);
}

/* WHAT IT DOES: Sorts a table of addresses of names by name.
 * HOW: Uses the system's quicksort when there is more than one entry. Nothing in the program
 *      calls it.
 * Entry: number of entries, the table.
 * Exit: the addresses in the table have changed places. */
/* @implements 0x0068E62D ff7 SortNameTable */
void SortNameTable(int entryTotal, int nameTable)
{
    if (entryTotal > 1 && nameTable) {
        qsort(nameTable, entryTotal, 4, (int)CompareNameTableEntries);
    }
}

/* WHAT IT DOES: Compares two names of a directory list for sorting.
 * HOW: Compares them without regard to capitals.
 * Entry: the two names.
 * Exit: the result of the comparison is left for the sort routine. */
/* @implements 0x0068E655 ff7 CompareDirectoryNames */
void CompareDirectoryNames(int firstName, int secondName)
{
    int second;
    int first;

    first = firstName;
    second = secondName;
    _strcmpi(first, second);
}

/* WHAT IT DOES: Sorts a directory list by name.
 * HOW: Uses the system's quicksort on the names of 32 bytes when there is more than one.
 * Entry: the list.
 * Exit: the names have changed places. */
/* @implements 0x0068E67B ff7 SortDirectoryList */
void SortDirectoryList(DirectoryList *list)
{
    if (list->entryCount > 1) {
        qsort(list->entries, list->entryCount, 32, (int)CompareDirectoryNames);
    }
}

/* WHAT IT DOES: Prints the names in the current directory for the debugger.
 * HOW: Picks a pattern by the number, makes the list, sorts it and prints one line for each
 *      name. Nothing in the program calls it.
 * Entry: 1 for files *.C, 2 for files *.X, 3 for all files, 4 for all directories, 5 for
 *        directories without an extension, 6 for everything; 0 prints nothing.
 * Exit: nothing. */
/* @implements 0x0068E6A4 ff7 PrintDirectory */
void PrintDirectory(int listing)
{
    int lineText[50];
    int list;
    int theI;

    list = 0;
    switch (listing) {
    case 0:
        break;
    case 1:
        list = (int)ListDirectory(0, filePatternC);
        break;
    case 2:
        list = (int)ListDirectory(0, filePatternX);
        break;
    case 3:
        list = (int)ListDirectory(0, filePatternAll);
        break;
    case 4:
        list = (int)ListDirectory(1, directoryPatternAll);
        break;
    case 5:
        list = (int)ListDirectory(1, directoryPatternPlain);
        break;
    case 6:
        list = (int)ListDirectory(2, entryPatternAll);
    }
    if (list) {
        SortDirectoryList((DirectoryList *)list);
        sprintf((int)lineText, (int)"DIRECTORY START \n");
        OutputDebugStringA((int)lineText);
        for (theI = 0; theI < *(int *)list; theI++) {
            sprintf((int)lineText, (int)directoryLineFormat, *(int *)((char *)list + 4) + theI * 32);
            OutputDebugStringA((int)lineText);
        }
    }
    FreeDirectoryList((void *)list);
}

/* WHAT IT DOES: Changes the current directory and can hand back the old one.
 * HOW: Stores the old directory first, if there is room for it; when that fails, the directory
 *      is not changed. Errors go to the log. The room for the old directory has to be 200
 *      bytes.
 * Entry: the new directory, room for the old one or 0.
 * Exit: returns 1 when the directory was changed, else 0. The old name is empty when the new
 *        one is. */
/* @implements 0x0068E7FC ff7 ChangeDiskDirectory */
int ChangeDiskDirectory(s8 *newDirectory, u8 *oldDirectory)
{
    int mayChange;
    int changed;
    int theMessage[50];

    changed = 0;
    if (oldDirectory) {
        *oldDirectory = 0;
    }
    if (newDirectory && *newDirectory) {
        mayChange = 1;
        if (oldDirectory) {
            if (_getcwd((int)oldDirectory, 200)) {
            } else {
                sprintf((int)theMessage, (int)"ERROR: COULD NOT GET CURRENT DIRECTORY \n");
                LogText((char *)theMessage);
                mayChange = 0;
            }
        }
        if (mayChange) {
            if (!_chdir((int)newDirectory)) {
                changed = 1;
            } else {
                sprintf((int)theMessage, (int)"ERROR: COULD NOT CHANGE TO DIRECTORY %s \n", (int)newDirectory);
                LogText((char *)theMessage);
            }
        }
    }
    return changed;
}

/* WHAT IT DOES: Changes the directory for files on disk or in an archive, as the file settings
 *      say.
 * HOW: For files in an archive only the name of the directory is remembered; with no room for
 *      the old directory it is forgotten again. For files on disk the current directory is
 *      changed.
 * Entry: the file settings, the new directory, room for the old one or 0.
 * Exit: returns 1 when a directory on disk was changed, else 0. For an archive the old name is
 *        always empty. */
/* @implements 0x0068E8DD ff7 ChangeFileDirectory */
int ChangeFileDirectory(GraphicsLoadOptions *settings, s8 *newDirectory, u8 *oldDirectory)
{
    int changed;

    changed = 0;
    if (settings->startsActive) {
        if (oldDirectory) {
            *oldDirectory = 0;
            if (newDirectory) {
                SetArchiveDirectory(newDirectory);
            }
        } else {
            ClearArchiveDirectory();
        }
    } else {
        changed = ChangeDiskDirectory(newDirectory, oldDirectory);
    }
    return changed;
}
