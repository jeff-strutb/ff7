#include "game.h"

/* WHAT IT DOES: Clears a thread's settings and sets its routine and stack size.
 * HOW: The stack gets 65,536 bytes.
 * Entry: the routine, the settings.
 * Exit: nothing. */
/* @implements 0x00687AA0 ff7 InitThreadSettings */
void InitThreadSettings(int threadRoutine, ThreadSettings *settings)
{
    if (settings) {
        ClearMemory(16, (int)settings);
        settings->threadKind = 0;
        settings->stackSize = 0x10000;
        settings->routine = threadRoutine;
    }
}

/* WHAT IT DOES: Frees the record of a thread.
 * HOW: Only a record with memory of its own is freed; one that is part of a thread system is
 *      left alone.
 * Entry: the record; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x00687AD5 ff7 FreeThreadRecord */
void FreeThreadRecord(void *threadArg)
{
    if (threadArg && *(int *)((char *)threadArg + 24)) {
        FreeMemory((int)threadArg, "C:\\lib\\src\\thread\\thread.cpp", 35);
    }
}

/* WHAT IT DOES: Makes the record of a thread from its settings.
 * HOW: Takes the memory, copies the settings and marks the record as one with memory of its
 *      own. A lack of memory is not caught.
 * Entry: the settings.
 * Exit: returns the record, or 0 without settings. */
/* @implements 0x00687AFC ff7 MakeThreadRecord */
void *MakeThreadRecord(int settings)
{
    NewThreadRecord *record;

    record = 0;
    if (settings) {
        record = (NewThreadRecord *)AllocateClearedMemory(1, 36, "C:\\lib\\src\\thread\\thread.cpp", 59);
        if (record) {
            record = (NewThreadRecord *)InitThreadRecord(record, settings);
            record->isSeparate = 1;
        }
    }
    return record;
}

/* WHAT IT DOES: Clears the record of a thread and copies its settings to it.
 * HOW: Clears 36 bytes and copies 16.
 * Entry: the record, the settings.
 * Exit: returns the record. */
/* @implements 0x00687B4D ff7 InitThreadRecord */
void *InitThreadRecord(void *threadArg, int settings)
{
    if (threadArg) {
        ClearMemory(36, (int)threadArg);
        *(Block16 *)threadArg = *(Block16 *)settings;
    }
    return threadArg;
}

/* WHAT IT DOES: Returns a thread's state.
 * HOW: Reads it from the record: 0 new, 1 started, 2 running, 3 ended.
 * Entry: the record.
 * Exit: returns the state, 0 without a record. */
/* @implements 0x00687B85 ff7 GetThreadState */
void *GetThreadState(void *threadArg)
{
    int state;

    state = 0;
    if (threadArg) {
        state = *(int *)((char *)threadArg + 20);
    }
    return (void *)state;
}

/* WHAT IT DOES: Sets a thread's state.
 * HOW: Stores it in the record.
 * Entry: the state, the record.
 * Exit: nothing. */
/* @implements 0x00687BA6 ff7 SetThreadState */
void SetThreadState(int newState, ThreadRecord *threadArg)
{
    if (threadArg) {
        threadArg->threadState = newState;
    }
}

/* WHAT IT DOES: The first routine of every new thread; it runs the thread's own routine.
 * HOW: Sets the state to running, calls the routine without values, sets the state to ended and
 *      ends the thread.
 * Entry: the record of the thread.
 * Exit: nothing. */
/* @implements 0x00687BBA ff7 RunThread */
void RunThread(ThreadRecord *passedThread)
{
    ThreadRecord *record;

    record = passedThread;
    if (record) {
        if (record->routine) {
            SetThreadState(2, record);
            ((int (*)())record->routine)();
        }
        SetThreadState(3, record);
    }
    _endthread();
}

/* WHAT IT DOES: Starts a thread from its record.
 * HOW: Sets the state to started and lets the system begin the thread. When that fails, the log
 *      gets an error and the state stays at started.
 * Entry: the record.
 * Exit: returns 1 when the thread was started, else 0. */
/* @implements 0x00687BFE ff7 StartGameThread */
int StartGameThread(ThreadRecord *threadArg)
{
    int newHandle;
    int started;

    started = 0;
    if (threadArg) {
        SetThreadState(1, threadArg);
        switch (threadArg->threadKind) {
        case 0:
            newHandle = _beginthread((int)RunThread, threadArg->stackSize, (int)threadArg);
            if (newHandle != -1) {
                threadArg->handle = newHandle;
                started = 1;
            } else {
                LogText("THREAD ERROR: THREAD COULD NOT BE CREATED \n");
            }
        }
    }
    return started;
}

/* WHAT IT DOES: Takes a thread out of a thread system.
 * HOW: Only a thread that is new or has ended can go. Its place is cleared and its record goes
 *      back to the pool. A running or foreign thread writes an error to the log.
 * Entry: the record of the thread, the system.
 * Exit: nothing. */
/* @implements 0x00687C76 ff7 RemoveSystemThread */
void RemoveSystemThread(void *threadArg, ThreadSystem *threadSystem)
{
    int message[50];
    int i;
    int curWasFound;
    void *freed;
    int place;

    if (threadArg && (threadSystem && threadSystem->threadCount > 0)) {
        curWasFound = 0;
        place = 0;
        for (i = 0; i < threadSystem->capacity; i++) {
            if (threadSystem->threads[i] == (int)threadArg) {
                place = i;
                curWasFound = 1;
                break;
            }
        }
        if (curWasFound) {
            if (!GetThreadState(threadArg) || (int)GetThreadState(threadArg) == 3) {
                threadSystem->threads[place] = 0;
                FreeThreadRecord(threadArg);
                freed = threadArg;
                ReturnPoolBlock(freed, threadSystem->recordPool);
                threadSystem->threadCount--;
            } else {
                sprintf((int)message, (int)"THREAD SYSTEM WARNING: ATTEMPTED TO FREE RUNNING THREAD %s \n", *(int *)((char *)threadArg + 12) ? *(int *)((char *)threadArg + 12) : (int)threadWithoutName);
                LogText((char *)message);
            }
        } else {
            LogText("THREAD SYSTEM ERROR: ATTEMPTED TO FREE THREAD NOT IN THREAD SYSTEM \n");
        }
    }
}

/* WHAT IT DOES: Frees a thread system when all its threads have ended.
 * HOW: Tries again and again to take every thread out, so it waits for running ones without
 *      giving time away. Then the table, the pool and the record are freed. Nothing in the
 *      program makes such a system.
 * Entry: the system; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x00687DB9 ff7 FreeThreadSystem */
void FreeThreadSystem(ThreadSystem *threadSystem)
{
    void *oneThread;
    int i;
    int allGone;

    if (threadSystem) {
        if (threadSystem->threads) {
            if (threadSystem->threadCount > 0) {
                allGone = 0;
                while (!allGone) {
                    for (i = 0; i < threadSystem->capacity; i++) {
                        oneThread = (void *)threadSystem->threads[i];
                        if (oneThread) {
                            RemoveSystemThread(oneThread, threadSystem);
                        }
                    }
                    if (!threadSystem->threadCount) {
                        allGone = 1;
                    }
                }
            }
            FreeMemory((int)threadSystem->threads, "C:\\lib\\src\\thread\\thread.cpp", 306);
        }
        FreeBlockPool(threadSystem->recordPool);
        FreeMemory((int)threadSystem, "C:\\lib\\src\\thread\\thread.cpp", 311);
    }
}

/* WHAT IT DOES: Makes a system for a number of threads.
 * HOW: Takes the table of threads and a pool with 36 bytes for each. A failure goes to the log.
 *      Nothing in the program calls it.
 * Entry: greatest number of threads.
 * Exit: returns the system, or 0. */
/* @implements 0x00687E82 ff7 MakeThreadSystem */
void *MakeThreadSystem(int threadTotal)
{
    int failed;
    int curThreadSystem;

    curThreadSystem = (int)AllocateClearedMemory(1, 16, "C:\\lib\\src\\thread\\thread.cpp", 319);
    if (curThreadSystem) {
        failed = 1;
        *(int *)((char *)curThreadSystem + 4) = threadTotal;
        *(int *)((char *)curThreadSystem + 12) = (int)AllocateClearedMemory(threadTotal, 4, "C:\\lib\\src\\thread\\thread.cpp", 328);
        if (*(int *)((char *)curThreadSystem + 12)) {
            *(int *)((char *)curThreadSystem + 8) = (int)MakeBlockPool(36, threadTotal * 36, 0);
            if (*(int *)((char *)curThreadSystem + 8)) {
                failed = 0;
            }
        }
        if (failed) {
            LogText("THREAD SYSTEM ERROR: THREAD SYSTEM COULD NOT BE CREATED \n");
            FreeThreadSystem((ThreadSystem *)curThreadSystem);
            curThreadSystem = 0;
        }
    }
    return (void *)curThreadSystem;
}

/* WHAT IT DOES: Adds a new thread to a thread system.
 * HOW: Takes a record from the pool, copies the settings to it and puts it in the first free
 *      place. The thread is not started. A full system writes an error to the log. Nothing in
 *      the program calls it.
 * Entry: the settings, the system.
 * Exit: returns the record, or 0. */
/* @implements 0x00687F38 ff7 AddSystemThread */
void *AddSystemThread(int settings, ThreadSystemExtended *threadSystem)
{
    int ownTakenBlock;
    int i;
    int thisNewRecord;
    int record;

    record = 0;
    if (settings && threadSystem) {
        if (threadSystem->threadCount < threadSystem->capacity) {
            ownTakenBlock = (int)TakePoolBlock(threadSystem->recordPool);
            thisNewRecord = ownTakenBlock;
            if (thisNewRecord) {
                record = thisNewRecord;
                record = (int)InitThreadRecord((void *)record, settings);
                if (record) {
                    for (i = 0; i < threadSystem->capacity; i++) {
                        if (!threadSystem->threads[i]) {
                            threadSystem->threads[i] = record;
                            break;
                        }
                    }
                    threadSystem->threadCount++;
                }
            }
        } else {
            LogText("THREAD SYSTEM ERROR: OUT OF THREADS \n");
        }
    }
    return (void *)record;
}
