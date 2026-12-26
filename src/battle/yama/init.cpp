#include "game.h"

/* WHAT IT DOES: Clears two flags before a battle is started.
 * HOW: Sets the flags of the battle fought by several parties and the flags of how the last
 *      battle ended to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00401000 ff7 ResetBattleStartFlags */
void ResetBattleStartFlags(void)
{
    multiPartyBattleFlags = 0;
    battleExitFlags = 0;
}

/* WHAT IT DOES: Loads the files that every battle and menu needs: window.bin, kernel.bin and
 *      kernel2.bin.
 * HOW: Sets the pointers to the current attack and to the letter widths, then loads each file
 *      of the kernel folder. The first two are unpacked by a routine that the loader calls, the
 *      third by a routine of its own.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x00401018 ff7 LoadKernelFiles */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadKernelFiles(void)
{
    int textsToo;
    int path[64];

    ResetBattleStartFlags();
    currentAttack = (AttackState *)attackStateBlock;
    letterWidths = (u8 *)letterWidthTable;
    ResetKernelTextStore();
    strcpy((char *)path, (const char *)dataPath);
    strcat((char *)path, (const char *)"kernel/window.bin");
    LoadFilePart(path, 0, 0, (int *)&kernelFileData, (int)UnpackWindowFile);
    FreeMemory((int)kernelFileData, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 222);
    kernelFileData = 0;
    strcpy((char *)path, (const char *)dataPath);
    strcat((char *)path, (const char *)"kernel/kernel.bin");
    LoadFilePart(path, 0, 0, (int *)&kernelFileData, (int)UnpackKernelFile);
    FreeMemory((int)kernelFileData, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 234);
    kernelFileData = 0;
    strcpy((char *)path, (const char *)dataPath);
    strcat((char *)path, (const char *)"kernel/kernel2.bin");
    textsToo = 1;
    if (textsToo) {
        LoadKernelTexts(path);
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads kernel2.bin, the names and descriptions of commands, magic, items and the
 *      like.
 * HOW: Unpacks the file, empties the store of texts and copies the 18 sections one after the
 *      other. Each section has its size in front.
 * Entry: the path of the file.
 * Exit: nothing; the store holds the 18 sections. */
/* @implements 0x00401228 ff7 LoadKernelTexts */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadKernelTexts(void *path)
{
    u8 *target;
    int sectionSize;
    int *reader;
    int section;
    int *fileData;

    fileData = 0;
    reader = 0;
    LoadLzssFile(path, 0x6c00, (int *)&fileData, 0);
    reader = fileData;
    ResetKernelTextStore();
    for (section = 0; section < 18; section++) {
        target = 0;
        sectionSize = *reader;
        reader++;
        target = ReserveKernelText(sectionSize);
        memcpy(target, (const void *)reader, sectionSize);
        *(int *)&reader += sectionSize;
    }
    FreeMemory((int)fileData, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 87);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Unpacks the sections of kernel.bin to their places. The loader calls it when
 *      the file is read.
 * HOW: Sections before 9 go to the places in a list, unless the place is 0. Sections of type 9
 *      are texts and go to the store of texts.
 * Entry: none; reads the loaded file.
 * Exit: nothing. */
/* @implements 0x004012DA ff7 UnpackKernelFile */
void UnpackKernelFile(void)
{
    int unpackedSize;
    int entrySize;
    u16 type;

    SetBinArchive((BinArchiveHeader *)kernelFileData);
    while (type = GetBinEntryType(), type != 0xffff) {
        entrySize = GetBinEntrySize();
        if (type == 9) {
            unpackedSize = UnpackNextBinEntry(ReserveKernelText(entrySize));
        } else if (kernelSectionPlaces[type]) {
            unpackedSize = UnpackNextBinEntry((u8 *)kernelSectionPlaces[type]);
        }
    }
}

/* WHAT IT DOES: Unpacks window.bin. The loader calls it when the file is read.
 * HOW: Entry 0 is unpacked to a buffer of 64 KB that is freed again unused. Entry 1 is the
 *      table of the letter widths and is kept.
 * Entry: none; reads the loaded file.
 * Exit: nothing. */
/* @implements 0x00401372 ff7 UnpackWindowFile */
void UnpackWindowFile(void)
{
    u16 entryType;
    int unpackedSize;

    battleFileData = AllocateMemory(0x10000, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 137);
    SetBinArchive((BinArchiveHeader *)kernelFileData);
    while (entryType = GetBinEntryType(), entryType != 0xffff) {
        switch (entryType) {
        case 0:
            unpackedSize = UnpackNextBinEntry((u8 *)battleFileData);
            break;
        case 1:
            unpackedSize = UnpackNextBinEntry((u8 *)letterWidthTable);
        }
    }
    FreeMemory((int)battleFileData, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 173);
    battleFileData = 0;
}

/* WHAT IT DOES: Sets the characters of the saved game to what a new game starts with.
 * HOW: Clears the battle flags, reads kernel.bin again and unpacks only its section 3 over the
 *      character records. No other routine of the program calls it by name.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00401422 ff7 LoadStartingCharacters */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadStartingCharacters(void)
{
    int path[64];

    ResetBattleStartFlags();
    strcpy((char *)path, (const char *)dataPath);
    strcat((char *)path, (const char *)"kernel/kernel.bin");
    LoadFilePart(path, 0, 0, (int *)&kernelFileData, 0);
    UnpackBinEntryOfType((BinArchiveEntry *)kernelFileData, &characterRecords[0].character, 3);
    FreeMemory((int)kernelFileData, "C:\\FF7\\Src\\Battle\\yama\\init.cpp", 319);
    kernelFileData = 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
