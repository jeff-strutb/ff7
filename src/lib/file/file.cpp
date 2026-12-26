#include "game.h"

/* WHAT IT DOES: The entry of the whole program for Windows: it sets the game up, runs the main
 *      loop and cleans up.
 * HOW: Makes the main record, starts the random numbers with a set seed or the time, and opens
 *      the window. The switching of tasks by Alt and Tab is turned off while the game runs.
 *      Each round first takes a waiting message of the window. Without a message it asks the
 *      player whether to quit if that was wanted, or runs one frame: the clock is read, the
 *      game mode is switched if needed, the frame is run and shown, and the time it took is
 *      noted. At the end the mode and the program are left through their handlers.
 * Entry: the program's instance; the other three values are not used.
 * Exit: returns the exit code. */
/* @implements 0x0067D1D0 ff7 RunWindowsProgram */
int __stdcall RunWindowsProgram(int programHandle, int previousInstance, int commandLine, int showCommand)
{
    int frameStart[2];
    int roundEnd[2];
    int taskSwitchState;
    int secondsUsed;
    int zeroSecondLocal;
    int curUnusedFirst;
    int exitCode;
    int message[7];
    GraphicsState *state;
    int workMemory[11020];

    curUnusedFirst = 0;
    zeroSecondLocal = 0;
    SetUpGame(curUnusedFirst, zeroSecondLocal);
    exitCode = 0;
    state = GetGraphicsState();
    if (!state) {
        state = NewDefaultGraphicsState();
    }
    SetGraphicsState(state);
    SetSoftwareWorkMemory((int)workMemory, state);
    if (state->randomSeed) {
        srand(state->randomSeed);
    } else {
        time((int)&secondsUsed);
        srand(secondsUsed);
    }
    if (state) {
        state->programInstance = programHandle;
    }
    if (state && CreateGameWindow(programHandle, state)) {
        SystemParametersInfoA(97, 1, (int)&taskSwitchState, 0);
        while (!state->endRequested) {
            if (PeekMessageA((int)message, 0, 0, 0, 1)) {
                TranslateMessage((int)message);
                DispatchMessageA((int)message);
            } else if (state->quitRequested) {
                if (!state->windowMinimized && RestoreLostSurfaces(state)) {
                    if (state->quitHandler) {
                        ((int (*)(int))state->quitHandler)((int)state);
                    }
                    state->quitRequested = 0;
                }
                if (state->waitForMessages || state->windowMinimized) {
                    WaitMessage();
                }
            } else {
                ReadClockCounter((int)frameStart);
                state->roundsCounted += 1.0;
                SwitchGameMode(state);
                if (!state->windowMinimized && (RestoreLostSurfaces(state) && state->runMode)) {
                    ((int (*)(int))state->runMode)((int)state);
                    state->framesCounted += 1.0;
                }
                if (!state->windowMinimized) {
                    FlipScreen(state);
                }
                if (state->waitForMessages || state->windowMinimized) {
                    WaitMessage();
                }
                ReadClockCounter((int)roundEnd);
                if (state->drawStats) {
                    SubtractClockTime((int)roundEnd, (int)frameStart, (int)state->drawStats + 152);
                }
            }
        }
        if (state->leaveMode) {
            ((int (*)(int))state->leaveMode)((int)state);
        }
        if (state->endProgram) {
            ((int (*)(int))state->endProgram)((int)state);
        }
        SystemParametersInfoA(97, 0, (int)&taskSwitchState, 0);
        DestroyWindow(state->window);
        exitCode = state->quitCode;
    }
    FreeGraphicsState();
    return exitCode;
}

/* WHAT IT DOES: Tells whether the opened files are written to their log.
 * HOW: Returns the flag. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns the flag. */
/* @implements 0x0067D560 ff7 IsFileLogEnabled */
int IsFileLogEnabled(void)
{
    return fileLogEnabled;
}

/* WHAT IT DOES: Turns the log of opened files on or off.
 * HOW: Stores the flag; the log file itself is not touched. Nothing in the program calls it.
 * Entry: 1 for on, 0 for off.
 * Exit: nothing. */
/* @implements 0x0067D56A ff7 SetFileLogEnabled */
void SetFileLogEnabled(int isEnabled)
{
    fileLogEnabled = isEnabled;
}

/* WHAT IT DOES: Starts a new log of the files that are opened.
 * HOW: Deletes the old log, turns the log on and opens it without sending it to the debugger.
 *      Nothing in the program calls it.
 * Entry: name of the log file.
 * Exit: nothing. */
/* @implements 0x0067D577 ff7 OpenFileLog */
void OpenFileLog(void *logPath)
{
    if (logPath) {
        _unlink((int)logPath);
        fileLogEnabled = 1;
        fileLog = OpenLogFile(logPath);
        if (fileLog) {
            fileLog->debugOutput = 0.0f;
        }
    }
}

/* WHAT IT DOES: Closes the log of opened files and turns it off.
 * HOW: Closes the file and clears the flag and the address. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0067D5BF ff7 CloseFileLog */
void CloseFileLog(void)
{
    CloseLogFile(fileLog);
    fileLogEnabled = 0;
    fileLog = 0;
}

/* WHAT IT DOES: Clears the settings for opening a file and sets the way it is opened.
 * HOW: Clears all 16 bytes, so that the file is looked for on disk under its own name.
 * Entry: 0 read, 1 read as text, 2 write, 3 create; the settings.
 * Exit: nothing. */
/* @implements 0x0067D5E6 ff7 InitFileSettings */
void InitFileSettings(int openMode, int *settings)
{
    ClearMemory(16, (int)settings);
    *settings = openMode;
}

/* WHAT IT DOES: Closes an open file and frees its record.
 * HOW: A file in an archive has no handle of its own, so only the record is freed.
 * Entry: the file; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x0067D601 ff7 CloseGameFile */
void CloseGameFile(void *fileArg)
{
    if (fileArg) {
        if (*(int *)((char *)fileArg + 12)) {
        } else if (*(int *)((char *)fileArg + 4) != -1) {
            _close(*(int *)((char *)fileArg + 4));
        }
        FreeMemory((int)fileArg, "C:\\lib\\src\\file\\file.cpp", 94);
    }
}

/* WHAT IT DOES: Opens a file on disk or in an archive as the settings say.
 * HOW: When the log of files is on, it writes the way of opening, the current directory and the
 *      name. A routine of the settings may change the name. In an archive the file is looked up
 *      by its name and the archive is set to its data, 24 bytes after its record; archives can
 *      only be read. On disk it is opened as binary, or as text for the second way. Errors go
 *      to the log.
 * Entry: the settings, name of the file.
 * Exit: returns the open file with a copy of the settings, or 0. When a file in an archive is
 *        to be written, the record comes back though it cannot be used. */
/* @implements 0x0067D642 ff7 OpenGameFileWithSettings */
void *OpenGameFileWithSettings(GraphicsLoadOptions *settings, void *path)
{
    int permission;
    int openFlags;
    int openFailed;
    void *archivePathPointer;
    int fileValue;
    int changedPathBuffer[50];
    int thisMessage[50];

    if (fileLogEnabled) {
        switch (settings->flags) {
        case 0:
            sprintf((int)thisMessage, (int)"READ \n");
            break;
        case 1:
            sprintf((int)thisMessage, (int)"READ TEXT \n");
            break;
        case 2:
            sprintf((int)thisMessage, (int)"WRITE \n");
            break;
        case 3:
            sprintf((int)thisMessage, (int)"CREATE \n");
            break;
        default:
            sprintf((int)thisMessage, (int)fileLogUnknownMode);
        }
        WriteLogFile((int)thisMessage, fileLog);
        if (ChangeDiskDirectory((s8 *)currentDirectoryPath, (u8 *)changedPathBuffer)) {
            sprintf((int)thisMessage, (int)fileLogDirectoryFormat, (int)changedPathBuffer);
            WriteLogFile((int)thisMessage, fileLog);
        }
        sprintf((int)thisMessage, (int)fileLogNameFormat, (int)path);
        WriteLogFile((int)thisMessage, fileLog);
    }
    if (settings->usesTexture) {
        ((int (*)(int, int))settings->usesTexture)((int)path, (int)changedPathBuffer);
    }
    fileValue = 0;
    if (settings->startsActive) {
        fileValue = (int)AllocateClearedMemory(1, 24, "C:\\lib\\src\\file\\file.cpp", 147);
        if (fileValue) {
            *(int *)fileValue = (int)path;
            *(Block16 *)((char *)fileValue + 8) = *(Block16 *)settings;
            switch (settings->flags) {
            case 0:
                if (settings->usesTexture) {
                    archivePathPointer = changedPathBuffer;
                } else {
                    archivePathPointer = path;
                }
                openFailed = 1;
                SetLastArchiveNumber(settings->convertsSource);
                *(int *)((char *)fileValue + 4) = FindArchiveFile((char *)archivePathPointer, settings->convertsSource);
                if (*(int *)((char *)fileValue + 4)) {
                    if (SeekArchiveTo(*(int *)((char *)fileValue + 4) + 24, settings->convertsSource)) {
                        openFailed = 0;
                    } else {
                        sprintf((int)thisMessage, (int)"SEEK ERROR: %s \n", (int)path);
                        LogText((char *)thisMessage);
                    }
                } else {
                    if (settings->usesTexture) {
                        sprintf((int)thisMessage, (int)"OFFSET ERROR: %s %s \n", (int)path, (int)archivePathPointer);
                    } else {
                        sprintf((int)thisMessage, (int)"OFFSET ERROR: %s \n", (int)path);
                    }
                    LogText((char *)thisMessage);
                }
                if (openFailed) {
                    sprintf((int)thisMessage, (int)"ERROR: COULD NOT OPEN FILE %s\n", (int)path);
                    LogText((char *)thisMessage);
                    CloseGameFile((void *)fileValue);
                    fileValue = 0;
                }
                break;
            case 2:
            case 3:
                sprintf((int)thisMessage, (int)"ERROR: CANT CREATE/WRITE TO FILE %s; FILE SYSTEM IS READ ONLY \n", (int)path);
                LogText((char *)thisMessage);
            }
        }
    } else {
        switch (settings->flags) {
        case 0:
            openFlags = 0x8000;
            permission = 256;
            break;
        case 1:
            openFlags = 0x4000;
            permission = 256;
            break;
        case 2:
            openFlags = 0x8102;
            permission = 384;
            break;
        case 3:
            openFlags = 0x8302;
            permission = 384;
        }
        fileValue = (int)AllocateClearedMemory(1, 24, "C:\\lib\\src\\file\\file.cpp", 256);
        if (fileValue) {
            *(int *)fileValue = (int)path;
            if (settings->usesTexture) {
                *(int *)((char *)fileValue + 4) = _open((int)changedPathBuffer, openFlags, permission);
            } else {
                *(int *)((char *)fileValue + 4) = _open((int)path, openFlags, permission);
            }
            *(Block16 *)((char *)fileValue + 8) = *(Block16 *)settings;
            if (*(int *)((char *)fileValue + 4) == -1) {
                sprintf((int)thisMessage, (int)"ERROR: COULD NOT OPEN FILE %s\n", (int)path);
                LogText((char *)thisMessage);
                CloseGameFile((void *)fileValue);
                fileValue = 0;
            }
        }
    }
    return (void *)fileValue;
}

/* WHAT IT DOES: Opens a file on disk.
 * HOW: Makes plain settings with the way of opening and opens the file with them.
 * Entry: 0 read, 1 read as text, 2 write, 3 create; name of the file.
 * Exit: returns the open file, or 0. */
/* @implements 0x0067DB47 ff7 OpenGameFile */
void *OpenGameFile(int openMode, void *path)
{
    int settings[4];

    InitFileSettings(openMode, settings);
    return OpenGameFileWithSettings((GraphicsLoadOptions *)settings, path);
}

/* WHAT IT DOES: Reads from an open file and tells whether all bytes came.
 * HOW: Reads on from the present place, on disk or in the archive. If the count is short on
 *      disk, the log gets an error.
 * Entry: number of bytes, where to put them, the file.
 * Exit: returns 1 when all were read, else 0. */
/* @implements 0x0067DB71 ff7 ReadGameFile */
int ReadGameFile(int byteTotal, int buffer, GameFile *file)
{
    int message[50];
    int theAllRead;
    int bytesRead;

    theAllRead = 0;
    if (file) {
        if (file->inArchive) {
            theAllRead = ReadArchiveNext(file->archiveNumber, buffer, byteTotal);
        } else {
            bytesRead = _read(file->handle, buffer, byteTotal);
            if (bytesRead == byteTotal) {
                theAllRead = 1;
            } else {
                sprintf((int)message, (int)"ERROR: COULD NOT READ FROM FILE %s\n", file->path);
                LogText((char *)message);
            }
        }
    }
    return theAllRead;
}

/* WHAT IT DOES: Reads from an open file and returns the count of bytes.
 * HOW: Reads on from the present place. In an archive the wanted count is returned even if the
 *      read failed. The log gets an error when the system reports one.
 * Entry: number of bytes, where to put them, the file.
 * Exit: returns the bytes that were read, or -1. */
/* @implements 0x0067DC07 ff7 ReadGameFilePart */
int ReadGameFilePart(int byteTotal, int buffer, GameFile *file)
{
    int message[50];
    int bytesRead;

    bytesRead = -1;
    if (file) {
        if (file->inArchive) {
            ReadArchiveNext(file->archiveNumber, buffer, byteTotal);
            bytesRead = byteTotal;
        } else {
            bytesRead = _read(file->handle, buffer, byteTotal);
            if (bytesRead == -1) {
                sprintf((int)message, (int)"ERROR: COULD NOT READ FROM FILE %s\n", file->path);
                LogText((char *)message);
            }
        }
    }
    return bytesRead;
}

/* WHAT IT DOES: Writes to an open file.
 * HOW: Only files on disk can be written. If the count is short, the log gets an error.
 * Entry: number of bytes, where they lie, the file.
 * Exit: returns 1 when all were written, else 0. */
/* @implements 0x0067DC95 ff7 WriteGameFile */
int WriteGameFile(int byteTotal, int source, WrittenGameFile *file)
{
    int message[50];
    int result;
    int theBytesWritten;

    result = 0;
    if (file && byteTotal > 0) {
        if (file->inArchive) {
        } else {
            theBytesWritten = _write(file->handle, source, byteTotal);
            if (theBytesWritten == byteTotal) {
                result = 1;
            } else {
                sprintf((int)message, (int)"ERROR: COULD NOT WRITE TO FILE %s\n", file->path);
                LogText((char *)message);
            }
        }
    }
    return result;
}

/* WHAT IT DOES: Reads a number of items from an open file into new memory with some room left
 *      behind them.
 * HOW: Takes memory for the items and the spare bytes and reads the items to its start. The
 *      memory is freed again when the read fails.
 * Entry: spare bytes, size of an item, number of items, the file.
 * Exit: returns the memory, or 0. */
/* @implements 0x0067DD17 ff7 ReadGameFileWithSpareRoom */
MemoryBlock *ReadGameFileWithSpareRoom(int spareBytes, int itemSize, int itemTotal, GameFile *fileArg)
{
    MemoryBlock *block;

    block = 0;
    if (itemTotal > 0) {
        block = AllocateMemory(itemSize * itemTotal + spareBytes, "C:\\lib\\src\\file\\file.cpp", 406);
        if (block) {
            if (ReadGameFile(itemSize * itemTotal, (int)block, fileArg)) {
            } else {
                FreeMemory((int)block, "C:\\lib\\src\\file\\file.cpp", 415);
                block = 0;
            }
        }
    }
    return block;
}

/* WHAT IT DOES: Reads a number of items from an open file into new memory.
 * HOW: Does so without spare room behind them.
 * Entry: size of an item, number of items, the file.
 * Exit: returns the memory, or 0. */
/* @implements 0x0067DD90 ff7 ReadGameFileToNewMemory */
MemoryBlock *ReadGameFileToNewMemory(int itemSize, int itemTotal, GameFile *file)
{
    return ReadGameFileWithSpareRoom(0, itemSize, itemTotal, file);
}

/* WHAT IT DOES: Returns the size of an open file.
 * HOW: Asks the archive or the system.
 * Entry: the file.
 * Exit: returns the size in bytes, 0 without a file. */
/* @implements 0x0067DDAB ff7 GetGameFileSize */
int GetGameFileSize(void *file)
{
    int archiveOffset;
    int size;

    size = 0;
    if (file) {
        if (*(int *)((char *)file + 12)) {
            archiveOffset = *(int *)((char *)file + 4);
            size = GetArchiveFileSize((void *)archiveOffset, *(int *)((char *)file + 16));
        } else {
            size = _filelength(*(int *)((char *)file + 4));
        }
    }
    return size;
}

/* WHAT IT DOES: Returns the place in an open file.
 * HOW: Asks the system; for a file in an archive the answer is always 0. Errors go to the log.
 * Entry: the file.
 * Exit: returns the place in bytes from the start, or -1. */
/* @implements 0x0067DE01 ff7 GetGameFilePosition */
int GetGameFilePosition(GameFile *file)
{
    int message[50];
    int position;

    position = 0;
    if (file) {
        if (file->inArchive) {
        } else {
            position = _tell(file->handle);
            if (position == -1) {
                sprintf((int)message, (int)"ERROR: COULD NOT GET FILE POINTER%s\n", file->path);
                LogText((char *)message);
            }
        }
    }
    return position;
}

/* WHAT IT DOES: Moves to a place in an open file.
 * HOW: Counts from the start of the file. Nothing happens for a file in an archive. Errors go
 *      to the log.
 * Entry: the file, the place in bytes.
 * Exit: nothing. */
/* @implements 0x0067DE6A ff7 SeekGameFile */
void SeekGameFile(GameFile *file, int position)
{
    int message[50];
    int newPosition;

    if (file) {
        if (file->inArchive) {
        } else {
            newPosition = _lseek(file->handle, position, 0);
            if (newPosition == -1) {
                sprintf((int)message, (int)"ERROR: COULD NOT SEEK FILE %s\n", file->path);
                LogText((char *)message);
            }
        }
    }
}

/* WHAT IT DOES: Reads a whole file into new memory with some room left behind it.
 * HOW: Opens the file as the settings say, asks for its size, reads it in one go and closes it.
 *      An empty file gives no memory.
 * Entry: the file settings, spare bytes, where to put the size, name of the file.
 * Exit: returns the memory, or 0. The size is set only when the file could be opened. */
/* @implements 0x0067DECF ff7 LoadFileWithSpareRoom */
MemoryBlock *LoadFileWithSpareRoom(GraphicsLoadOptions *settings, int spareBytes, int *sizeResult, void *path)
{
    void *file;
    MemoryBlock *block;
    int size;

    block = 0;
    file = OpenGameFileWithSettings(settings, path);
    if (file) {
        size = GetGameFileSize(file);
        if (size) {
            block = ReadGameFileWithSpareRoom(spareBytes, size, 1, (GameFile *)file);
        }
        *sizeResult = size;
        CloseGameFile(file);
    }
    return block;
}

/* WHAT IT DOES: Reads a whole file from disk into new memory with some room left behind it.
 * HOW: Uses plain settings for reading.
 * Entry: spare bytes, where to put the size, name of the file.
 * Exit: returns the memory, or 0. */
/* @implements 0x0067DF3E ff7 LoadDiskFileWithSpareRoom */
MemoryBlock *LoadDiskFileWithSpareRoom(int spareBytes, int *sizeResult, void *path)
{
    int settings[4];

    InitFileSettings(0, settings);
    return LoadFileWithSpareRoom((GraphicsLoadOptions *)settings, spareBytes, sizeResult, path);
}

/* WHAT IT DOES: Reads a whole file into new memory as the file settings say.
 * HOW: Does so without spare room behind it.
 * Entry: the file settings, where to put the size, name of the file.
 * Exit: returns the memory, or 0. */
/* @implements 0x0067DF6E ff7 LoadWholeFileWithSettings */
void *LoadWholeFileWithSettings(GraphicsLoadOptions *settings, int *sizeResult, void *path)
{
    return LoadFileWithSpareRoom(settings, 0, sizeResult, path);
}

/* WHAT IT DOES: Reads a whole file from disk into new memory.
 * HOW: Does so without spare room behind it.
 * Entry: where to put the size, name of the file.
 * Exit: returns the memory, or 0. */
/* @implements 0x0067DF89 ff7 LoadWholeFile */
MemoryBlock *LoadWholeFile(int *sizeResult, char *path)
{
    return LoadDiskFileWithSpareRoom(0, sizeResult, path);
}

/* WHAT IT DOES: Writes a block of memory to a new file.
 * HOW: Creates the file, writes the block in one go and closes it.
 * Entry: number of bytes, name of the file, the memory.
 * Exit: returns 1 when all was written, else 0. */
/* @implements 0x0067DFA0 ff7 SaveWholeFile */
int SaveWholeFile(int byteTotal, void *path, int source)
{
    WrittenGameFile *file;
    int saved;

    saved = 0;
    file = (WrittenGameFile *)OpenGameFile(3, path);
    if (file) {
        if (WriteGameFile(byteTotal, source, file)) {
            saved = 1;
        }
        CloseGameFile(file);
    }
    return saved;
}

/* WHAT IT DOES: Frees the record of a loaded file with its name and directory.
 * HOW: Frees the directory, the name and the record. The empty if (0) is a test the compiler
 *      left out: it would have logged the name of the file.
 * Entry: the record; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x0067DFF6 ff7 FreeFileEntry */
void FreeFileEntry(void *entry)
{
    int message[50];

    if (entry) {
        if (0) {
            sprintf((int)message, (int)"FREEING FILE %s %s\n", *(int *)((char *)entry + 8), *(int *)((char *)entry + 4));
            LogText((char *)message);
        }
        FreeMemory(*(int *)((char *)entry + 8), "C:\\lib\\src\\file\\file.cpp", 590);
        FreeMemory(*(int *)((char *)entry + 4), "C:\\lib\\src\\file\\file.cpp", 591);
        FreeMemory((int)entry, "C:\\lib\\src\\file\\file.cpp", 592);
    }
}

/* WHAT IT DOES: Frees a file record when its registry drops it.
 * HOW: The registry calls it for each record it takes out.
 * Entry: the record.
 * Exit: nothing. */
/* @implements 0x0067E088 ff7 ReleaseFileEntry */
void ReleaseFileEntry(void *entry)
{
    FreeFileEntry(entry);
}

/* WHAT IT DOES: Makes the record of a loaded file from its name and directory.
 * HOW: Copies both texts into new memory. Without a directory the current one is taken, and
 *      none if that cannot be found out.
 * Entry: kind of the record, name of the file, its directory or 0.
 * Exit: returns the record, or 0 when there is no memory. */
/* @implements 0x0067E099 ff7 MakeFileEntry */
void *MakeFileEntry(int entryKind, s8 *fileName, s8 *directory)
{
    int currentDirectory[50];
    NewFileEntry *thisEntry;

    thisEntry = (NewFileEntry *)AllocateClearedMemory(1, 32, "C:\\lib\\src\\file\\file.cpp", 606);
    if (thisEntry) {
        *(int *)thisEntry = entryKind;
        *(int *)((char *)thisEntry + 4) = (int)DuplicateString(fileName);
        if (directory) {
            *(int *)((char *)thisEntry + 8) = (int)DuplicateString(directory);
        } else {
            if (_getcwd((int)currentDirectory, 200)) {
                *(int *)((char *)thisEntry + 8) = (int)DuplicateString((s8 *)currentDirectory);
            } else {
                thisEntry->directory = 0.0f;
            }
        }
    }
    return thisEntry;
}

/* WHAT IT DOES: Tells whether two records stand for the same loaded file.
 * HOW: Kind, name and directory have to be the same, without regard to capitals; both records
 *      need a name and a directory.
 * Entry: the two records.
 * Exit: returns 1 when they are the same, else 0. */
/* @implements 0x0067E135 ff7 AreFileEntriesSame */
int AreFileEntriesSame(FileEntry *first, FileEntry *second)
{
    int same;

    same = 0;
    if (first && (second && (first->entryKind == second->entryKind && (first->fileName && (second->fileName && (first->directory && (second->directory && (!_strcmpi(first->fileName, second->fileName) && !_strcmpi(first->directory, second->directory))))))))) {
        same = 1;
    }
    return same;
}

/* WHAT IT DOES: Compares two file records for the registry's search.
 * HOW: Calls the comparison; its answer is left for the caller.
 * Entry: the two records.
 * Exit: nothing. */
/* @implements 0x0067E1BE ff7 MatchFileEntries */
void MatchFileEntries(FileEntry *first, FileEntry *second)
{
    AreFileEntriesSame(first, second);
}

/* WHAT IT DOES: Tells whether a file record holds an object in the given slot.
 * HOW: The slots lie 8 bytes apart from byte 20 of the record on.
 * Entry: number of the slot, the object, the record.
 * Exit: returns 1 when it is there, else 0. */
/* @implements 0x0067E1D3 ff7 FileEntryHoldsObject */
int FileEntryHoldsObject(int slot, int wantedObject, void *entry)
{
    int isHeld;

    isHeld = 0;
    if (entry && *(int *)((char *)entry + slot * 8 + 20) == wantedObject) {
        isHeld = 1;
    }
    return isHeld;
}

/* WHAT IT DOES: Copies a file name without its extension.
 * HOW: Copies the name, then goes back from its end and cuts it at the last full stop. A full
 *      stop in a directory counts as well when the file has no extension. The name is used as
 *      the format of the copy, so a percent sign in it would do harm.
 * Entry: the name, room for the copy.
 * Exit: nothing. */
/* @implements 0x0067E201 ff7 RemoveFileExtension */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void RemoveFileExtension(void *source, s8 *target)
{
    int index;
    int nameLength;

    sprintf((int)target, (int)source);
    nameLength = strlen((const char *)source);
    if (nameLength > 0) {
        for (index = nameLength - 1; index >= 0; index--) {
            if (target[index] == 46) {
                target[index] = 0;
                break;
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives a file name an extension of a letter and two digits.
 * HOW: Cuts the old extension off and prints the new one behind the name.
 * Entry: the letter, the number, the file name, room for the result.
 * Exit: nothing. */
/* @implements 0x0067E26A ff7 MakeNumberedFileName */
void MakeNumberedFileName(s8 letter, int number, void *fileName, int target)
{
    int plainName[50];

    RemoveFileExtension(fileName, (s8 *)plainName);
    sprintf(target, (int)"%s.%c%02d", (int)plainName, letter, number);
}

/* WHAT IT DOES: Gives a file name another extension.
 * HOW: Cuts the old extension off and joins the new one with a full stop.
 * Entry: the extension, the file name, room for the result.
 * Exit: nothing. */
/* @implements 0x0067E2AB ff7 ReplaceFileExtension */
void ReplaceFileExtension(int extension, void *fileName, int target)
{
    int plainName[50];

    RemoveFileExtension(fileName, (s8 *)plainName);
    sprintf(target, (int)fileExtensionFormat, (int)plainName, extension);
}
