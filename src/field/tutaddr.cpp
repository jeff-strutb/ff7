#include "game.h"

/* WHAT IT DOES: Loads the tutorial scripts that belong to a field.
 * HOW: Only three fields have any: 149, 154 and 378, each with a file of its own in the field
 *      archive. The memory is ten bytes longer than the file and a 0 is put behind it. Other
 *      fields have none.
 * Entry: number of the field.
 * Exit: nothing; fieldTutorialFile holds the file, or 0. */
/* @implements 0x0063A820 ff7 LoadFieldTutorial */
void LoadFieldTutorial(int fieldId)
{
    int notUsed;
    void *archiveEntry;
    int size;

    fieldTutorialFile = 0;
    if (fieldId == 149) {
        archiveEntry = (void *)FindArchiveFile("mds7_w.tut", 1);
        if (archiveEntry) {
            size = GetArchiveFileSize(archiveEntry, 1);
            fieldTutorialFile = AllocateMemory(size + 10, "C:\\FF7\\field\\src\\tutaddr.cpp", 59);
            if (!fieldTutorialFile) {
                return;
            }
            ReadArchiveFile(archiveEntry, 1, (int)fieldTutorialFile, size);
            *(u8 *)((char *)fieldTutorialFile + size) = 0;
        }
    } else if (fieldId == 154) {
        archiveEntry = (void *)FindArchiveFile("mds7pb.tut", 1);
        if (archiveEntry) {
            size = GetArchiveFileSize(archiveEntry, 1);
            fieldTutorialFile = AllocateMemory(size + 10, "C:\\FF7\\field\\src\\tutaddr.cpp", 98);
            if (!fieldTutorialFile) {
                return;
            }
            ReadArchiveFile(archiveEntry, 1, (int)fieldTutorialFile, size);
            *(u8 *)((char *)fieldTutorialFile + size) = 0;
        }
    } else if (fieldId == 378) {
        archiveEntry = (void *)FindArchiveFile("junpb.tut", 1);
        if (archiveEntry) {
            size = GetArchiveFileSize(archiveEntry, 1);
            fieldTutorialFile = AllocateMemory(size + 10, "C:\\FF7\\field\\src\\tutaddr.cpp", 136);
            if (!fieldTutorialFile) {
                return;
            }
            ReadArchiveFile(archiveEntry, 1, (int)fieldTutorialFile, size);
            *(u8 *)((char *)fieldTutorialFile + size) = 0;
        }
    }
}

/* WHAT IT DOES: Gives back the tutorial scripts of the field.
 * HOW: Does so only when some were loaded, and forgets them.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063A9B8 ff7 FreeFieldTutorial */
void FreeFieldTutorial(void)
{
    if (fieldTutorialFile) {
        FreeMemory((int)fieldTutorialFile, "C:\\FF7\\field\\src\\tutaddr.cpp", 156);
        fieldTutorialFile = 0;
    }
}

/* WHAT IT DOES: Finds one tutorial script in the loaded file.
 * HOW: The file starts with a list of 16-bit offsets from its own start.
 * Entry: the file, number of the script from 0.
 * Exit: address of the script. */
/* @implements 0x0063A9E8 ff7 GetTutorialText */
GameText *GetTutorialText(s16 *tutorialFile, int script)
{
    s16 offset;
    s16 *offsets;

    offsets = tutorialFile;
    offset = offsets[script];
    return (GameText *)((int)tutorialFile + offset);
}
