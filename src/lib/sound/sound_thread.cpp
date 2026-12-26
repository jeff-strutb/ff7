#include "game.h"

/* WHAT IT DOES: Loads the effects of one set; it runs as a thread of its own.
 * HOW: Goes through the four places of the set in hand and loads every effect that is not 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073FB00 ff7 LoadSoundSetEffects */
void LoadSoundSetEffects(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (*(int *)((char *)soundSetList + soundSetInHand * 16 + i * 4)) {
            LoadSoundEffect(*(int *)((char *)soundSetList + soundSetInHand * 16 + i * 4), 0);
        }
    }
}

/* WHAT IT DOES: Frees the thread that loaded the set in hand.
 * HOW: Frees its record and clears the set's place in the list, which marks the set as loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073FB5E ff7 FreeSoundSetThread */
void FreeSoundSetThread(void)
{
    FreeThreadRecord((void *)soundSetThreads[soundSetInHand]);
    soundSetThreads[soundSetInHand] = 0;
}

/* WHAT IT DOES: Starts loading a list of sound sets in the background.
 * HOW: Writes the first effect of each of the 16 sets into the list of threads as a mark that
 *      the set waits, and leaves if any place is still in use. Then a thread is started for the
 *      first set. If that fails all marks are cleared. Each empty if (0) is a test the compiler
 *      left out: no code of it is left, only a gap in the order the registers are used.
 * Entry: 16 sets of four effect numbers.
 * Exit: nothing. */
/* @implements 0x0073FB89 ff7 StartSoundSetLoading */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StartSoundSetLoading(int *setList)
{
    int i;
    int settings[4];

    for (i = 0; i < 16; i++) {
        if (soundSetThreads[i]) {
            if (0) {
                OutputDebugStringA((int)"ERROR: SOUND THREAD ALREADY IN USE \n");
            }
            return;
        }
        soundSetThreads[i] = *(int *)((char *)setList + i * 16);
    }
    soundSetList = setList;
    InitThreadSettings((int)LoadSoundSetEffects, (ThreadSettings *)settings);
    soundSetInHand = 0;
    soundSetThreads[0] = (int)MakeThreadRecord((int)settings);
    if (soundSetThreads[0]) {
        StartGameThread((ThreadRecord *)soundSetThreads[0]);
        if (0) {
            OutputDebugStringA((int)"SOUND THREAD START \n");
        }
        soundSetLoadingOn = 1;
    } else {
        if (0) {
            OutputDebugStringA((int)"ERROR: COULD NOT START SOUND THREAD \n");
        }
        memset(&soundSetThreads[0], 0, 64);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Goes on to the next sound set when the present one is loaded.
 * HOW: Looks whether the thread has ended. If so it is freed and a thread for the next set is
 *      started. Loading ends after 16 sets or at a set without a first effect. Only the code
 *      that waits for a set calls this, so sets nobody waits for stay in the list. Each empty
 *      if (0) is a test the compiler left out: no code of it is left, only a gap in the order
 *      the registers are used.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073FC71 ff7 ContinueSoundSetLoading */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ContinueSoundSetLoading(void)
{
    int settingsRoom[4];
    void *threadState;

    if (soundSetThreads[soundSetInHand]) {
        threadState = GetThreadState((void *)soundSetThreads[soundSetInHand]);
        if ((int)threadState == 3) {
            if (0) {
                OutputDebugStringA((int)"SOUND THREAD END \n");
            }
            FreeSoundSetThread();
            soundSetInHand++;
            if (soundSetInHand == 16) {
                soundSetLoadingOn = 0;
                soundSetInHand = soundSetLoadingOn;
            } else if (*(int *)((char *)soundSetList + soundSetInHand * 16)) {
                InitThreadSettings((int)LoadSoundSetEffects, (ThreadSettings *)settingsRoom);
                soundSetThreads[soundSetInHand] = (int)MakeThreadRecord((int)settingsRoom);
                if (soundSetThreads[soundSetInHand]) {
                    StartGameThread((ThreadRecord *)soundSetThreads[soundSetInHand]);
                    if (0) {
                        OutputDebugStringA((int)"\tSOUND THREAD START \n");
                    }
                    soundSetLoadingOn = 1;
                } else {
                    if (0) {
                        OutputDebugStringA((int)"\tERROR: COULD NOT START SOUND THREAD \n");
                    }
                    memset(&soundSetThreads[0], 0, 64);
                    soundSetLoadingOn = 0;
                    soundSetInHand = soundSetLoadingOn;
                }
            } else {
                soundSetLoadingOn = 0;
                soundSetInHand = soundSetLoadingOn;
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Waits until a set of effects is loaded.
 * HOW: Leaves at once if the set was passed already or nothing is being loaded. Otherwise it
 *      goes on with the loading again and again until the set's place in the list is empty.
 * Entry: number of the set from 0; 15 waits for all.
 * Exit: nothing. */
/* @implements 0x0073FDCD ff7 WaitForSoundSet */
void WaitForSoundSet(int setNumber)
{
    void *waitingThread;

    if (setNumber < soundSetInHand) {
    } else if (!soundSetLoadingOn) {
    } else {
        while ((waitingThread = (void *)soundSetThreads[setNumber]) != 0) {
            ContinueSoundSetLoading();
        }
    }
}
