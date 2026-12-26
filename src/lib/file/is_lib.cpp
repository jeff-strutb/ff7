#include "game.h"

/* WHAT IT DOES: Notes the archive that a file is opened in.
 * HOW: Stores the number. Nothing in the program looks at it.
 * Entry: number of the archive.
 * Exit: nothing. */
/* @implements 0x00674800 ff7 SetLastArchiveNumber */
void SetLastArchiveNumber(int archive)
{
    lastArchiveNumber = archive;
}

/* WHAT IT DOES: Returns the archive that a file was last opened in.
 * HOW: Reads the stored number. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns the number. */
/* @implements 0x0067480D ff7 GetLastArchiveNumber */
int GetLastArchiveNumber(void)
{
    return lastArchiveNumber;
}

/* WHAT IT DOES: Opens a file as a buffered stream.
 * HOW: Calls fopen. Nothing in the program calls it.
 * Entry: the path, the mode as a text.
 * Exit: returns the stream, or 0. */
/* @implements 0x00674817 ff7 OpenStreamFile */
void *OpenStreamFile(int path, int openMode)
{
    void *stream;

    stream = (void *)fopen(path, openMode);
    return stream;
}

/* WHAT IT DOES: Closes a buffered stream.
 * HOW: Calls fclose. Without a stream the returned value is whatever was on the stack. Nothing
 *      in the program calls it.
 * Entry: the stream.
 * Exit: returns 0 when it was closed. */
/* @implements 0x00674835 ff7 CloseStreamFile */
s16 CloseStreamFile(int stream)
{
    s16 result;

    if (stream) {
        result = fclose(stream);
    }
    return result;
}

/* WHAT IT DOES: Moves to a place in a buffered stream.
 * HOW: Calls fseek.
 * Entry: the stream, the distance, where it counts from: 0 start, 1 present place, 2 end.
 * Exit: nothing. */
/* @implements 0x00674857 ff7 SeekStreamFile */
void SeekStreamFile(int stream, int distance, u16 origin)
{
    fseek(stream, distance, origin);
}

/* WHAT IT DOES: Returns the present place in a buffered stream.
 * HOW: Calls ftell.
 * Entry: the stream.
 * Exit: returns the place in bytes from the start. */
/* @implements 0x00674875 ff7 GetStreamFilePosition */
int GetStreamFilePosition(int stream)
{
    return ftell(stream);
}

/* WHAT IT DOES: Returns the size of the file behind a buffered stream.
 * HOW: Notes the present place, moves to the end, reads the place there and moves back. Nothing
 *      in the program calls it.
 * Entry: the stream.
 * Exit: returns the size in bytes. */
/* @implements 0x00674886 ff7 GetStreamFileSize */
int GetStreamFileSize(int stream)
{
    int oldPosition;
    int size;

    oldPosition = GetStreamFilePosition(stream);
    SeekStreamFile(stream, 0, 2);
    size = GetStreamFilePosition(stream);
    SeekStreamFile(stream, oldPosition, 0);
    return size;
}

/* WHAT IT DOES: Reads one byte from a buffered stream.
 * HOW: Calls fread and checks the count. Nothing in the program calls it.
 * Entry: the stream, where to put the byte.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x006748D3 ff7 ReadStreamByte */
int ReadStreamByte(int stream, int target)
{
    int tooShort;
    int bytesRead;

    bytesRead = fread(target, 1, 1, stream);
    tooShort = bytesRead != 1;
    return !tooShort;
}

/* WHAT IT DOES: Reads a 16-bit value from a buffered stream.
 * HOW: Calls fread and checks the count. Nothing in the program calls it.
 * Entry: the stream, where to put the value.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x00674909 ff7 ReadStreamWord */
int ReadStreamWord(int stream, int target)
{
    int tooShort;
    int bytesRead;

    bytesRead = fread(target, 1, 2, stream);
    tooShort = bytesRead != 2;
    return !tooShort;
}

/* WHAT IT DOES: Reads a 32-bit value from a buffered stream.
 * HOW: Calls fread and checks the count. Nothing in the program calls it.
 * Entry: the stream, where to put the value.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x0067493F ff7 ReadStreamLong */
int ReadStreamLong(int stream, int target)
{
    int tooShort;
    int bytesRead;

    bytesRead = fread(target, 1, 4, stream);
    tooShort = bytesRead != 4;
    return !tooShort;
}

/* WHAT IT DOES: Reads a number of bytes from a buffered stream.
 * HOW: Calls fread and checks the count. The test for a count below 0 can never be true, as the
 *      count has no sign. Nothing in the program calls it.
 * Entry: the stream, where to put the bytes, how many.
 * Exit: returns 1 when all were read, else 0. */
/* @implements 0x00674975 ff7 ReadStreamBytes */
s16 ReadStreamBytes(int stream, int target, u32 byteTotal)
{
    int tooShort;
    int bytesRead;

    if (byteTotal < 0) {
        return 0;
    }
    bytesRead = fread(target, 1, byteTotal, stream);
    tooShort = bytesRead != byteTotal;
    return !tooShort;
}

/* WHAT IT DOES: Opens an archive's file on disk.
 * HOW: Calls the system's plain open.
 * Entry: the path, the flags for opening.
 * Exit: returns the handle, or -1. */
/* @implements 0x006749BA ff7 OpenArchiveFile */
void *OpenArchiveFile(int path, int openFlags)
{
    void *handle;

    handle = (void *)_open(path, openFlags);
    return handle;
}

/* WHAT IT DOES: Closes an archive's file on disk.
 * HOW: Calls the system's plain close unless the handle is -1; then the returned value is
 *      whatever was on the stack.
 * Entry: the handle.
 * Exit: returns 0 when it was closed. */
/* @implements 0x006749D8 ff7 CloseArchiveFile */
s16 CloseArchiveFile(void *handle)
{
    s16 result;

    if ((int)handle != -1) {
        result = _close((int)handle);
    }
    return result;
}

/* WHAT IT DOES: Moves to a place in an archive's file.
 * HOW: Calls the system's plain seek.
 * Entry: the handle, the distance, where it counts from: 0 start, 1 present place, 2 end.
 * Exit: nothing. */
/* @implements 0x006749FA ff7 SeekArchiveFile */
void SeekArchiveFile(void *handle, int distance, u16 origin)
{
    _lseek((int)handle, distance, origin);
}

/* WHAT IT DOES: Returns the present place in an archive's file.
 * HOW: Calls the system's plain tell.
 * Entry: the handle.
 * Exit: returns the place in bytes from the start. */
/* @implements 0x00674A18 ff7 GetArchiveFilePosition */
int GetArchiveFilePosition(void *handle)
{
    return _tell((int)handle);
}

/* WHAT IT DOES: Returns the size of an archive's whole file.
 * HOW: Notes the present place, moves to the end, reads the place there and moves back. Nothing
 *      in the program calls it.
 * Entry: the handle.
 * Exit: returns the size in bytes. */
/* @implements 0x00674A29 ff7 GetWholeArchiveSize */
int GetWholeArchiveSize(void *handle)
{
    int oldPosition;
    int size;

    oldPosition = GetArchiveFilePosition(handle);
    SeekArchiveFile(handle, 0, 2);
    size = GetArchiveFilePosition(handle);
    SeekArchiveFile(handle, oldPosition, 0);
    return size;
}

/* WHAT IT DOES: Reads one byte from an archive's file.
 * HOW: Reads on from the present place and checks the count.
 * Entry: the handle, where to put the byte.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x00674A76 ff7 ReadArchiveByte */
int ReadArchiveByte(void *handle, int target)
{
    int tooShort;
    int bytesRead;

    bytesRead = _read((int)handle, target, 1);
    tooShort = bytesRead != 1;
    return !tooShort;
}

/* WHAT IT DOES: Reads a 16-bit value from an archive's file.
 * HOW: Reads on from the present place and checks the count.
 * Entry: the handle, where to put the value.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x00674AAA ff7 ReadArchiveWord */
int ReadArchiveWord(void *handle, int target)
{
    int tooShort;
    int bytesRead;

    bytesRead = _read((int)handle, target, 2);
    tooShort = bytesRead != 2;
    return !tooShort;
}

/* WHAT IT DOES: Reads a 32-bit value from an archive's file.
 * HOW: Reads on from the present place and checks the count.
 * Entry: the handle, where to put the value.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x00674ADE ff7 ReadArchiveLong */
int ReadArchiveLong(void *handle, int target)
{
    int tooShort;
    int bytesRead;

    bytesRead = _read((int)handle, target, 4);
    tooShort = bytesRead != 4;
    return !tooShort;
}

/* WHAT IT DOES: Reads a number of bytes from an archive's file.
 * HOW: Reads on from the present place and checks the count. The test for a count below 0 can
 *      never be true, as the count has no sign.
 * Entry: the handle, where to put the bytes, how many.
 * Exit: returns 1 when all were read, else 0. */
/* @implements 0x00674B12 ff7 ReadArchiveBytes */
u16 ReadArchiveBytes(void *handle, int target, u32 byteTotal)
{
    int tooShort;
    int bytesRead;

    if (byteTotal < 0) {
        return 0;
    }
    bytesRead = _read((int)handle, target, byteTotal);
    tooShort = bytesRead != byteTotal;
    return !tooShort;
}

/* WHAT IT DOES: Writes a number of bytes to a buffered stream.
 * HOW: Calls fwrite and checks the count. Nothing in the program calls it.
 * Entry: the stream, the bytes, how many.
 * Exit: returns 1 when all were written, else 0. */
/* @implements 0x00674B55 ff7 WriteStreamBytes */
int WriteStreamBytes(int stream, int source, int byteTotal)
{
    int tooShort;
    int written;

    written = fwrite(source, 1, byteTotal, stream);
    tooShort = written != byteTotal;
    return !tooShort;
}

/* WHAT IT DOES: Writes one byte to a buffered stream.
 * HOW: Calls fwrite with the address of the value and checks the count. Nothing in the program
 *      calls it.
 * Entry: the stream, the value.
 * Exit: returns 1 when it was written, else 0. */
/* @implements 0x00674B8F ff7 WriteStreamByte */
int WriteStreamByte(int stream, int value)
{
    int tooShort;
    int written;

    written = fwrite((int)&value, 1, 1, stream);
    tooShort = written != 1;
    return !tooShort;
}

/* WHAT IT DOES: Writes a 16-bit value to a buffered stream.
 * HOW: Calls fwrite with the address of the value and checks the count. Nothing in the program
 *      calls it.
 * Entry: the stream, the value.
 * Exit: returns 1 when it was written, else 0. */
/* @implements 0x00674BC5 ff7 WriteStreamWord */
int WriteStreamWord(int stream, int value)
{
    int tooShort;
    int written;

    written = fwrite((int)&value, 1, 2, stream);
    tooShort = written != 2;
    return !tooShort;
}

/* WHAT IT DOES: Writes a 32-bit value to a buffered stream.
 * HOW: Calls fwrite with the address of the value and checks the count. Nothing in the program
 *      calls it.
 * Entry: the stream, the value.
 * Exit: returns 1 when it was written, else 0. */
/* @implements 0x00674BFB ff7 WriteStreamLong */
int WriteStreamLong(int stream, int value)
{
    int tooShort;
    int written;

    written = fwrite((int)&value, 1, 4, stream);
    tooShort = written != 4;
    return !tooShort;
}

/* WHAT IT DOES: Opens an LGP archive under a number from 0 to 17 and reads its tables.
 * HOW: Reads the list of files, then the lookup table of 30 by 30 pairs, which says for the
 *      first two letters of a file name where its entries begin and how many there are, then
 *      the groups of files with the same name. The file stays open. When a step fails, nothing
 *      is closed or freed.
 * Entry: path of the archive, its number.
 * Exit: returns 1, or 0 when the number is too high, the file is not there or memory is short. */
/* @implements 0x00674C31 ff7 OpenArchive */
int OpenArchive(char *path, int archive)
{
    int column;
    int row;
    void *theHandle;

    if (archive >= 18) {
        return 0;
    }
    theHandle = OpenArchiveFile((int)path, 0x8000);
    if ((int)theHandle == -1) {
        return 0;
    }
    archiveHandles[archive] = (int)theHandle;
    if (!ReadArchiveContents(theHandle, archive)) {
        return 0;
    }
    archiveLookupTables[archive] = (int)AllocateMemory(0xe10, "C:\\lib\\src\\file\\is_lib.cpp", 402);
    if (!archiveLookupTables[archive]) {
        return 0;
    }
    for (row = 0; row < 30; row++) {
        for (column = 0; column < 30; column++) {
            ReadArchiveWord(theHandle, archiveLookupTables[archive] + row * 30 * 4 + column * 4);
            ReadArchiveWord(theHandle, archiveLookupTables[archive] + row * 30 * 4 + column * 4 + 2);
        }
    }
    ReadArchiveNameGroups(theHandle, archive);
    openArchiveCount++;
    return 1;
}

/* WHAT IT DOES: Reads the list of files at the start of an archive.
 * HOW: Skips the first 12 bytes, reads the number of files and takes 24 bytes for each. An
 *      entry has 27 bytes in the file: a name of 20, the place of the data, a check byte and
 *      the number of its group of same names. The place is stored over the last 4 bytes of the
 *      name.
 * Entry: handle of the archive, its number.
 * Exit: returns 1, or 0 when there is no memory. */
/* @implements 0x00674D6E ff7 ReadArchiveContents */
int ReadArchiveContents(void *handle, int archive)
{
    u32 i;
    int headerWord;
    u32 fileTotal;
    int makerName[4];

    ReadArchiveWord(handle, (int)&headerWord);
    ReadArchiveBytes(handle, (int)makerName, 10);
    ReadArchiveLong(handle, (int)&fileTotal);
    archiveContents[archive].entryCount = fileTotal;
    archiveContents[archive].entries = (int)AllocateMemory(fileTotal * 24, "C:\\lib\\src\\file\\is_lib.cpp", 460);
    if (!archiveContents[archive].entries) {
        return 0;
    }
    for (i = 0; i < fileTotal; i++) {
        ReadArchiveBytes(handle, archiveContents[archive].entries + i * 24, 20);
        ReadArchiveLong(handle, archiveContents[archive].entries + i * 24 + 16);
        ReadArchiveByte(handle, archiveContents[archive].entries + i * 24 + 20);
        ReadArchiveWord(handle, archiveContents[archive].entries + i * 24 + 22);
    }
    return 1;
}

/* WHAT IT DOES: Reads the groups of files that have the same name but lie in different
 *      directories.
 * HOW: Each group has a number of records of 130 bytes: the directory with 128 letters and the
 *      place of the file in the list. The number of groups is not checked against the room for
 *      1000.
 * Entry: handle of the archive, its number.
 * Exit: nothing. */
/* @implements 0x00674E9A ff7 ReadArchiveNameGroups */
void ReadArchiveNameGroups(void *handle, int archive)
{
    int directory;
    int group;

    archiveNameGroupCounts[archive] = 0;
    ReadArchiveWord(handle, (int)&archiveNameGroupCounts[0] + archive * 4);
    for (group = 0; group < archiveNameGroupCounts[archive]; group++) {
        ReadArchiveWord(handle, (int)&archiveNameGroups[0].directoryCount + archive * 0x1f40 + group * 8);
        *(int *)((char *)archiveNameGroups + archive * 8000 + group * 8 + 4) = (int)AllocateMemory(*(s8 *)((char *)archiveNameGroups + archive * 8000 + group * 8) * 130, "C:\\lib\\src\\file\\is_lib.cpp", 499);
        for (directory = 0; directory < *(s8 *)((char *)archiveNameGroups + archive * 8000 + group * 8); directory++) {
            ReadArchiveBytes(handle, *(int *)((char *)archiveNameGroups + archive * 8000 + group * 8 + 4) + directory * 130, 128);
            ReadArchiveWord(handle, *(int *)((char *)archiveNameGroups + archive * 8000 + group * 8 + 4) + directory * 130 + 128);
        }
    }
}

/* WHAT IT DOES: Sets the directory that is put before the paths looked up in archives.
 * HOW: Copies it and adds a slash when it does not end with one.
 * Entry: the directory.
 * Exit: returns 1. */
/* @implements 0x00674FE3 ff7 SetArchiveDirectory */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int SetArchiveDirectory(s8 *directory)
{
    int nameLength;

    strcpy((char *)&archiveDirectory[0], (const char *)directory);
    nameLength = strlen((const char *)&archiveDirectory[0]);
    if (archiveDirectoryBefore[nameLength] != 92 && archiveDirectoryBefore[nameLength] != 47) {
        archiveDirectory[nameLength] = 47;
        archiveDirectoryNext[nameLength] = 0;
    }
    archiveDirectoryIsSet = 1;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Stops putting a directory before the paths looked up in archives.
 * HOW: Clears the flag; the text stays.
 * Entry: nothing.
 * Exit: returns 1. */
/* @implements 0x00675069 ff7 ClearArchiveDirectory */
int ClearArchiveDirectory(void)
{
    archiveDirectoryIsSet = 0;
    return 1;
}

/* WHAT IT DOES: Turns a letter of a file name into the letter that picks a row or column of the
 *      lookup table.
 * HOW: Letters become small. The digits 0 to 9 count as a to j, the underscore as k and the
 *      hyphen as l. Everything else stays as it is.
 * Entry: the letter.
 * Exit: returns the letter for the table. */
/* @implements 0x0067507D ff7 GetArchiveLookupLetter */
s8 GetArchiveLookupLetter(int letter)
{
    s8 lowered;

    lowered = tolower(*(s8 *)&letter);
    if (lowered >= 97 && lowered <= 122) {
        return lowered;
    }
    if (lowered >= 48 && lowered <= 57) {
        return lowered + 49;
    }
    if (lowered == 95) {
        return 107;
    }
    if (lowered == 45) {
        return 108;
    }
    if (lowered == 46) {
        return lowered;
    }
    return lowered;
}

/* WHAT IT DOES: Finds a file in one of the opened archives and gives the place of its data.
 * HOW: Splits the path. The first two letters of the file name pick a row of the lookup table,
 *      which says where in the list of contents to look and how many entries to compare. An
 *      entry with no directory number is taken at once. Otherwise the directory of the path, or
 *      the current one if the path has none, is compared with the list of directories that
 *      share this file name.
 * Entry: path of the file, number of the archive (0 to 17).
 * Exit: returns the offset from the list of contents, or 0 if the file is not there. */
/* @implements 0x006750F2 ff7 FindArchiveFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int FindArchiveFile(char *path, int archive)
{
    int curOldDirectory[32];
    int drive;
    int groupNow;
    s8 directory[256];
    int baseName[64];
    int extension[64];
    int theFirstEntry;
    int length;
    int column;
    u8 otherDirectoryHeld[256];
    int row[1];
    u8 oneWantedDirectory[256];
    int foundEntryNow;
    u8 fileName[16];
    int thisEntryTotal;

    if (archive >= 18) {
        return 0;
    }
    _splitpath((int)path, (int)&drive, (int)directory, (int)baseName, (int)extension);
    if (archiveDirectoryIsSet) {
        strcpy((char *)curOldDirectory, (const char *)directory);
        strcpy((char *)directory, (const char *)&archiveDirectory[0]);
        strcat((char *)directory, (const char *)curOldDirectory);
    }
    strcpy((char *)fileName, (const char *)baseName);
    strcat((char *)fileName, (const char *)extension);
    fileName[strlen((const char *)fileName)] = 0;
    row[0] = ((s8 (*)(u8))GetArchiveLookupLetter)(fileName[0]) - 97;
    if (*(s8 *)((char *)fileName + 1) == 46) {
        column = 0;
    } else {
        column = ((s8 (*)(u8))GetArchiveLookupLetter)(fileName[1]) - 96;
    }
    theFirstEntry = *(u16 *)((char *)archiveLookupTables[archive] + (row[0] * 30) * 4 + column * 4);
    if (theFirstEntry <= 0) {
        return 0;
    }
    theFirstEntry--;
    thisEntryTotal = *(u16 *)((char *)archiveLookupTables[archive] + (row[0] * 30) * 4 + column * 4 + 2);
    for (row[0] = theFirstEntry; row[0] < theFirstEntry + thisEntryTotal; row[0]++) {
        if (!_strcmpi((int)fileName, archiveContents[archive].entries + row[0] * 24)) {
            if (!*(u16 *)((char *)archiveContents[archive].entries + row[0] * 24 + 22)) {
                return *(int *)((char *)archiveContents[archive].entries + row[0] * 24 + 16);
            }
            groupNow = *(u16 *)((char *)archiveContents[archive].entries + row[0] * 24 + 22) - 1;
            if (!directory[0]) {
                GetCurrentDirectoryA(256, (int)otherDirectoryHeld);
                otherDirectoryHeld[strlen((const char *)otherDirectoryHeld)] = 47;
                _splitpath((int)otherDirectoryHeld, (int)&drive, (int)directory, (int)baseName, (int)extension);
            }
            if (directory[0] == 92 || directory[0] == 47) {
                strncpy((int)oneWantedDirectory, (int)((char *)directory + 1), strlen((const char *)directory) - 1);
                *(u8 *)((char *)row + strlen((const char *)directory) + 3) = 0;
            } else {
                strcpy((char *)oneWantedDirectory, (const char *)directory);
            }
            length = strlen((const char *)oneWantedDirectory);
            if (*(s8 *)((char *)row + length + 3) == 92 || *(s8 *)((char *)row + length + 3) == 47) {
                *(u8 *)((char *)row + length + 3) = 0;
                length--;
            } else {
                oneWantedDirectory[length] = 0;
            }
            for (column = 0; column < *(s8 *)((char *)archiveNameGroups + archive * 8000 + groupNow * 8); column++) {
                strncpy((int)otherDirectoryHeld, *(int *)((char *)archiveNameGroups + archive * 8000 + groupNow * 8 + 4) + column * 130, strlen((const char *)(*(int *)((char *)archiveNameGroups + archive * 8000 + groupNow * 8 + 4) + column * 130)));
                otherDirectoryHeld[strlen((const char *)(*(int *)((char *)archiveNameGroups + archive * 8000 + groupNow * 8 + 4) + column * 130))] = 0;
                if (!_strcmpi((int)oneWantedDirectory, (int)otherDirectoryHeld)) {
                    foundEntryNow = *(u16 *)((char *)*(int *)((char *)archiveNameGroups + archive * 8000 + groupNow * 8 + 4) + column * 130 + 128);
                    return *(int *)((char *)archiveContents[archive].entries + foundEntryNow * 24 + 16);
                }
            }
        }
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Closes one archive and frees its tables.
 * HOW: Closes the file and frees the list of files, the lookup table and the groups of same
 *      names. An archive that was never opened has the handle 0 and not -1, so handle 0 is
 *      closed for it.
 * Entry: number of the archive.
 * Exit: returns 1, or 0 when the number is too high. */
/* @implements 0x0067563D ff7 CloseArchive */
int CloseArchive(int archive)
{
    if (archive >= 18) {
        return 0;
    }
    if (archiveHandles[archive] != -1) {
        CloseArchiveFile((void *)archiveHandles[archive]);
        archiveHandles[archive] = 0;
    }
    if (archiveContents[archive].entries) {
        FreeMemory(archiveContents[archive].entries, "C:\\lib\\src\\file\\is_lib.cpp", 727);
        archiveContents[archive].entries = 0;
    }
    if (archiveLookupTables[archive]) {
        FreeMemory(archiveLookupTables[archive], "C:\\lib\\src\\file\\is_lib.cpp", 732);
        archiveLookupTables[archive] = 0;
    }
    FreeArchiveNameGroups(archive);
    return 1;
}

/* WHAT IT DOES: Frees the groups of same names of one archive.
 * HOW: Frees the directories of each group; the number of groups stays.
 * Entry: number of the archive.
 * Exit: nothing. */
/* @implements 0x006756FE ff7 FreeArchiveNameGroups */
void FreeArchiveNameGroups(int archive)
{
    int group;

    if (archive >= 18) {
    } else {
        for (group = 0; group < archiveNameGroupCounts[archive]; group++) {
            if (*(int *)((char *)archiveNameGroups + archive * 8000 + group * 8 + 4)) {
                FreeMemory(*(int *)((char *)archiveNameGroups + archive * 8000 + group * 8 + 4), "C:\\lib\\src\\file\\is_lib.cpp", 563);
                *(int *)((char *)archiveNameGroups + archive * 8000 + group * 8 + 4) = 0;
            }
        }
    }
}

/* WHAT IT DOES: Closes every open archive.
 * HOW: Does for all 18 numbers what is done to close one. An unused number has the handle 0 and
 *      not -1, so handle 0 is closed for it.
 * Entry: nothing.
 * Exit: returns 1. */
/* @implements 0x00675784 ff7 CloseAllArchives */
int CloseAllArchives(void)
{
    u16 archive;

    for (archive = 0; archive < 18; archive++) {
        if (archiveHandles[archive] != -1) {
            CloseArchiveFile((void *)archiveHandles[archive]);
            archiveHandles[archive] = 0;
        }
        if (archiveContents[archive].entries) {
            FreeMemory(archiveContents[archive].entries, "C:\\lib\\src\\file\\is_lib.cpp", 762);
            archiveContents[archive].entries = 0;
        }
        if (archiveLookupTables[archive]) {
            FreeMemory(archiveLookupTables[archive], "C:\\lib\\src\\file\\is_lib.cpp", 767);
            archiveLookupTables[archive] = 0;
        }
    }
    FreeAllArchiveNameGroups();
    return 1;
}

/* WHAT IT DOES: Frees the groups of same names of all archives.
 * HOW: Goes through the groups of all 18 archives.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00675892 ff7 FreeAllArchiveNameGroups */
void FreeAllArchiveNameGroups(void)
{
    int group;
    int archive;

    for (archive = 0; archive < 18; archive++) {
        for (group = 0; group < archiveNameGroupCounts[archive]; group++) {
            if (*(int *)((char *)archiveNameGroups + archive * 8000 + group * 8 + 4)) {
                FreeMemory(*(int *)((char *)archiveNameGroups + archive * 8000 + group * 8 + 4), "C:\\lib\\src\\file\\is_lib.cpp", 548);
                *(int *)((char *)archiveNameGroups + archive * 8000 + group * 8 + 4) = 0;
            }
        }
    }
}

/* WHAT IT DOES: Returns the file handle of an open archive.
 * HOW: Reads it from the table. Nothing in the program calls it.
 * Entry: number of the archive.
 * Exit: returns the handle, or 0 when the number is too high. */
/* @implements 0x0067592F ff7 GetArchiveHandle */
int GetArchiveHandle(int archive)
{
    if (archive >= 18) {
        return 0;
    }
    return archiveHandles[archive];
}

/* WHAT IT DOES: Moves to a place in an open archive.
 * HOW: Goes to the start and forward from there. If the place is not the right one after that,
 *      it tries once more in one step; whether this works is not checked.
 * Entry: the place in bytes from the start, number of the archive.
 * Exit: returns 1, or 0 when the number is too high or the archive is not open. */
/* @implements 0x00675948 ff7 SeekArchiveTo */
int SeekArchiveTo(int position, int archive)
{
    int unused;

    if (archive >= 18) {
        return 0;
    }
    if (!archiveHandles[archive]) {
        return 0;
    }
    SeekArchiveFile((void *)archiveHandles[archive], 0, 0);
    SeekArchiveFile((void *)archiveHandles[archive], position, 1);
    if (GetArchiveFilePosition((void *)archiveHandles[archive]) != position) {
        SeekArchiveFile((void *)archiveHandles[archive], position, 0);
        GetArchiveFilePosition((void *)archiveHandles[archive]);
    }
    return 1;
}

/* WHAT IT DOES: Moves forward in an open archive.
 * HOW: Seeks from the present place. Nothing in the program calls it.
 * Entry: number of bytes, number of the archive.
 * Exit: returns 1. */
/* @implements 0x006759E7 ff7 SkipArchiveBytes */
int SkipArchiveBytes(int distance, int archive)
{
    SeekArchiveFile((void *)archiveHandles[archive], distance, 1);
    return 1;
}

/* WHAT IT DOES: Returns the size of a file in an archive.
 * HOW: A file in an archive begins with its name of 20 letters; the size is behind it.
 * Entry: place of the file as the search gives it, number of the archive.
 * Exit: returns the size in bytes, or 0 when the archive is not open. */
/* @implements 0x00675A0A ff7 GetArchiveFileSize */
int GetArchiveFileSize(void *fileOffset, int archive)
{
    int size;

    size = 0;
    if (SeekArchiveTo((int)fileOffset, archive)) {
        SeekArchiveFile((void *)archiveHandles[archive], 20, 1);
        ReadArchiveLong((void *)archiveHandles[archive], (int)&size);
    }
    return size;
}

/* WHAT IT DOES: Reads the data of a file in an archive.
 * HOW: Goes to the file, skips its name and size, 24 bytes, and reads the data. When the
 *      archive is not open, nothing is read but the answer is still 1.
 * Entry: place of the file as the search gives it, number of the archive, where to put the
 *        data, how many bytes.
 * Exit: returns 1, or 0 when there is no room given or the count is short. */
/* @implements 0x00675A5E ff7 ReadArchiveFile */
int ReadArchiveFile(void *fileOffset, int archive, int target, int byteTotal)
{
    if (!target) {
        return 0;
    }
    if (SeekArchiveTo((int)fileOffset, archive) && (SeekArchiveFile((void *)archiveHandles[archive], 24, 1), !ReadArchiveBytes((void *)archiveHandles[archive], target, byteTotal))) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Reads on in an open archive from its present place.
 * HOW: Reads the bytes without looking where the file ends.
 * Entry: number of the archive, where to put the data, how many bytes.
 * Exit: returns 1, or 0 when there is no room given or the count is short. */
/* @implements 0x00675AC5 ff7 ReadArchiveNext */
int ReadArchiveNext(int archive, int target, int byteTotal)
{
    if (!target) {
        return 0;
    }
    if (!ReadArchiveBytes((void *)archiveHandles[archive], target, byteTotal)) {
        return 0;
    }
    return 1;
}
