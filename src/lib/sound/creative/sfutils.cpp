#include "game.h"

/* WHAT IT DOES: Loads SFMAN32.DLL and gets its table of routines.
 * HOW: Looks up the word SFManager in the DLL, which holds the address of a routine, and asks
 *      this one for the table of version 1.1.
 * Entry: nothing.
 * Exit: returns 1, or 0 when the DLL or the table is not there. */
/* @implements 0x00740FA0 ff7 LoadSoundFontManager */
int LoadSoundFontManager(void)
{
    int result;

    soundFontLibrary = LoadLibraryA((int)"SFMAN32.DLL");
    if (!soundFontLibrary) {
        return 0;
    }
    soundFontEntry = (int *)GetProcAddress(soundFontLibrary, (int)"SFManager");
    if (!soundFontEntry) {
        FreeLibrary(soundFontLibrary);
        return 0;
    }
    result = ((int (*)(int, int))*soundFontEntry)(0x10001, (int)&soundFontRoutines);
    if (!soundFontRoutines) {
        FreeLibrary(soundFontLibrary);
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Finds the best sound font device and empties it for the game.
 * HOW: Loads the manager, finds the device and its MIDI device, keeps the names of its banks
 *      and one of its settings, and empties the banks. Nothing in the program calls it.
 * Entry: where to put the greatest sample memory, the MIDI device and the mark for sample
 *        memory.
 * Exit: returns the number of the device, or 0xffff. */
/* @implements 0x0074102B ff7 TakeOverSoundFontDevice */
u16 TakeOverSoundFontDevice(int *memoryResult, s16 *midiDeviceResult, int *hasMemoryResult)
{
    u16 device;

    if (LoadSoundFontManager()) {
        device = FindBestSoundFontDevice(memoryResult, hasMemoryResult);
        if (device == 0xffff) {
            return device;
        }
        *midiDeviceResult = FindSoundFontMidiDevice(device);
        OpenSoundFontDevice(device);
        SaveSoundFontBanks(device);
        SaveSoundFontDeviceSetting(device);
        ClearSoundFontBanks(device);
        CloseSoundFontDevice(device);
        return device;
    }
    return 0xffff;
}

/* WHAT IT DOES: Keeps a value the device reports; what it sets is not known.
 * HOW: Gives the manager room for a text of 255 letters and keeps only the number that comes
 *      with it.
 * Entry: the device.
 * Exit: returns the manager's answer, 0 for success. */
/* @implements 0x007410C9 ff7 SaveSoundFontDeviceSetting */
int SaveSoundFontDeviceSetting(s16 device)
{
    int textRoom;
    int nameAddress;
    int unused;
    s16 settingNumber;
    int settingText[64];
    int result;

    textRoom = 255;
    nameAddress = (int)settingText;
    result = ((int (*)(s16, int))soundFontRoutines->getDeviceSetting)(device, (int)&textRoom);
    savedSoundFontSetting = settingNumber;
    return result;
}

/* WHAT IT DOES: Gives the device the kept value again.
 * HOW: Hands the kept number to the manager.
 * Entry: the device.
 * Exit: returns the manager's answer, 0 for success. */
/* @implements 0x00741117 ff7 RestoreSoundFontDeviceSetting */
int RestoreSoundFontDeviceSetting(s16 device)
{
    int result;

    result = ((int (*)(s16, s16))soundFontRoutines->setDeviceSetting)(device, savedSoundFontSetting);
    return result;
}

/* WHAT IT DOES: Opens a sound font device.
 * HOW: Calls the manager.
 * Entry: the device.
 * Exit: returns the manager's answer, 0 for success. */
/* @implements 0x0074113D ff7 OpenSoundFontDevice */
int OpenSoundFontDevice(s16 device)
{
    return ((int (*)(s16))soundFontRoutines->openDevice)(device);
}

/* WHAT IT DOES: Closes a sound font device.
 * HOW: Calls the manager.
 * Entry: the device.
 * Exit: nothing. */
/* @implements 0x00741153 ff7 CloseSoundFontDevice */
void CloseSoundFontDevice(s16 device)
{
    ((int (*)(s16))soundFontRoutines->closeDevice)(device);
}

/* WHAT IT DOES: Lets go of SFMAN32.DLL.
 * HOW: Frees the library; the value it gets is not used.
 * Entry: unused device.
 * Exit: nothing. */
/* @implements 0x00741169 ff7 UnloadSoundFontManager */
void UnloadSoundFontManager(s16 unusedDevice)
{
    FreeLibrary(soundFontLibrary);
}

/* WHAT IT DOES: Finds the device with the most sample memory.
 * HOW: Gives each device points: 128 when the highest bit of its abilities is set, else 64 and
 *      one for each 512 KB of memory, and none without memory, with the bit 0x40000000 set or
 *      when it cannot be opened. Then the device with the most points is tried first; one that
 *      cannot be opened loses its points and the next one is tried.
 * Entry: where to put the greatest memory, where to put the mark for sample memory.
 * Exit: returns the device, or 0xffff when there is none; the mark is 1. */
/* @implements 0x0074117A ff7 FindBestSoundFontDevice */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
u16 FindBestSoundFontDevice(int *memoryResult, int *hasMemoryResult)
{
    s16 deviceCaps;
    int capsFlags[2];
    int curUnused[23];
    u32 points[8];
    u16 bestDevice;
    int curMemoryUnit;
    u16 thisDevice;
    int freeMemory;
    u32 greatest;
    int curNoMemoryPoints;
    u32 thisSampleMemory;
    u16 theTriesLeft;
    int basePoints;
    u8 thisTopPoints;
    int result;

    *(int *)&thisTopPoints = 128;
    basePoints = 64;
    curNoMemoryPoints = 32;
    curMemoryUnit = 0x80000;
    result = ((int (*)(int))soundFontRoutines->getDeviceCount)((int)&soundFontDeviceCount);
    if (!soundFontDeviceCount) {
        return 0xffff;
    }
    greatest = 0;
    bestDevice = 0xffff;
    for (thisDevice = 0; thisDevice < soundFontDeviceCount; thisDevice++) {
        points[thisDevice] = 0;
        memset(&deviceCaps, 0, 102);
        deviceCaps = 102;
        ((int (*)(u16, int))soundFontRoutines->getDeviceCaps)(thisDevice, (int)&deviceCaps);
        if (!(*(int *)((char *)capsFlags + 2) & 0x40000000)) {
            if (!(*(int *)((char *)capsFlags + 2) & ~0x7fffffff)) {
                if (OpenSoundFontDevice(thisDevice)) {
                    continue;
                }
                ((int (*)(u16, int, int))soundFontRoutines->getMemorySize)(thisDevice, (int)&thisSampleMemory, (int)&freeMemory);
                if (thisSampleMemory > greatest) {
                    greatest = thisSampleMemory;
                }
                points[thisDevice] = thisSampleMemory / curMemoryUnit & 0xff;
                points[thisDevice] += basePoints;
                if (points[thisDevice] == basePoints) {
                    points[thisDevice] = 0;
                }
                CloseSoundFontDevice(thisDevice);
            } else {
                points[thisDevice] = thisTopPoints;
            }
        } else {
            points[thisDevice] = 0;
        }
    }
    theTriesLeft = soundFontDeviceCount;
    while (theTriesLeft > 0) {
        bestDevice = 0;
        theTriesLeft--;
        for (thisDevice = 0; thisDevice < soundFontDeviceCount; thisDevice++) {
            if (points[thisDevice] > points[bestDevice]) {
                bestDevice = thisDevice;
            }
        }
        if (OpenSoundFontDevice(bestDevice)) {
            points[bestDevice] = 0;
        } else {
            theTriesLeft = 0;
        }
    }
    if (curNoMemoryPoints == points[bestDevice]) {
        *hasMemoryResult = 0;
        *memoryResult = 0;
    } else {
        *hasMemoryResult = 1;
        *memoryResult = greatest;
    }
    CloseSoundFontDevice(bestDevice);
    return bestDevice;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Keeps the file names of all banks the device has loaded.
 * HOW: Asks for the banks 1 to 127 and puts the number and file of each loaded one in a chain.
 *      Without memory the banks kept so far are freed, but the pointer to them stays.
 * Entry: the device.
 * Exit: returns 1, or 0 without memory. */
/* @implements 0x00741435 ff7 SaveSoundFontBanks */
int SaveSoundFontBanks(s16 device)
{
    SavedSoundFontBank *ownSavedBank;
    u16 bank;
    u16 bankAnswer;
    SavedSoundFontBank *theLastSaved;
    int bankPath;

    theLastSaved = 0;
    for (bank = 1; bank < 128; bank++) {
        bankAnswer = bank;
        if (((int (*)(s16, int))soundFontRoutines->queryBank)(device, (int)&bankAnswer) != -1 && bank == bankAnswer) {
            ownSavedBank = (SavedSoundFontBank *)AllocateMemory(0x418, "C:\\lib\\src\\sound\\creative\\sfutils.cpp", 313);
            if (!ownSavedBank) {
                ownSavedBank = savedSoundFontBanks;
                while (ownSavedBank) {
                    FreeMemory((int)ownSavedBank, "C:\\lib\\src\\sound\\creative\\sfutils.cpp", 321);
                    ownSavedBank = (SavedSoundFontBank *)ownSavedBank->nextBank;
                }
                return 0;
            }
            ownSavedBank->nextBank = 0;
            ownSavedBank->bankNumber = bankAnswer;
            bankPath = (int)ownSavedBank + 4;
            GetSoundFontBankPath(device, bankAnswer, bankPath);
            if (!savedSoundFontBanks) {
                savedSoundFontBanks = ownSavedBank;
            }
            if (theLastSaved) {
                theLastSaved->nextBank = (int)ownSavedBank;
            }
            theLastSaved = ownSavedBank;
        }
    }
    return 1;
}

/* WHAT IT DOES: Empties all 128 banks of a device.
 * HOW: Clears one after the other and stops at the first error.
 * Entry: the device.
 * Exit: returns 0, or the error. */
/* @implements 0x0074156F ff7 ClearSoundFontBanks */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ClearSoundFontBanks(s16 device)
{
    u16 bank;
    int result;
    s16 bankPlace;

    memset(&bankPlace, 0, 4);
    bankPlace = 0;
    result = ((int (*)(s16, int))soundFontRoutines->clearBank)(device, (int)&bankPlace);
    if (result) {
        return result;
    }
    bank = 1;
    while (bank < 128) {
        bankPlace = bank;
        bank++;
        result = ((int (*)(s16, int))soundFontRoutines->clearBank)(device, (int)&bankPlace);
        if (result) {
            return result;
        }
    }
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads the kept banks again.
 * HOW: Walks along the chain, loads each file into its bank and frees the record. It stops at
 *      the first error. The pointer to the chain is not cleared at the end.
 * Entry: the device.
 * Exit: returns 1, or 0 when nothing was kept or a file could not be loaded. */
/* @implements 0x007415F8 ff7 RestoreSoundFontBanks */
int RestoreSoundFontBanks(u16 device)
{
    SavedSoundFontBank *savedBank;
    SavedSoundFontBank *following;

    if (!savedSoundFontBanks) {
        return 0;
    }
    savedBank = savedSoundFontBanks;
    while (savedBank) {
        if (LoadSoundFontBank(device, savedBank->bankNumber, (int)savedBank + 4)) {
            return 0;
        }
        following = (SavedSoundFontBank *)savedBank->nextBank;
        FreeMemory((int)savedBank, "C:\\lib\\src\\sound\\creative\\sfutils.cpp", 405);
        savedBank = following;
    }
    return 1;
}

/* WHAT IT DOES: Loads a sound font file into a bank.
 * HOW: Fills in the file's record and calls the manager.
 * Entry: the device, the bank, path of the file.
 * Exit: returns 0, or the error. */
/* @implements 0x00741674 ff7 LoadSoundFontBank */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadSoundFontBank(int device, s16 bank, int path)
{
    int pathRoom;
    int pathAddress;
    int unused;
    s16 curFileOption;
    s16 bankPlace;

    pathRoom = 128;
    curFileOption = 0;
    pathAddress = path;
    memset(&bankPlace, 0, 4);
    bankPlace = bank;
    return ((int (*)(s16, int, int))soundFontRoutines->loadBank)(device, (int)&bankPlace, (int)&pathRoom);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads one preset of a sound font file into a bank's preset.
 * HOW: Fills in the two places and the file's record and calls the manager.
 * Entry: the device, bank and preset of the first place, bank and preset of the second place,
 *        path of the file.
 * Exit: returns 0, or the error. */
/* @implements 0x007416B6 ff7 LoadSoundFontPreset */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadSoundFontPreset(s16 device, u16 firstBank, s16 firstPreset, u16 secondBank, s16 secondPreset, int path)
{
    s16 firstPlace[2];
    s16 secondPlace[2];
    int pathRoom;
    int pathAddress;
    int unused;
    s16 fileOptionValue;
    int pathCopy[129];
    int result;

    firstPlace[0] = firstBank;
    firstPlace[1] = firstPreset;
    secondPlace[0] = secondBank;
    secondPlace[1] = secondPreset;
    pathRoom = 516;
    fileOptionValue = 0;
    pathAddress = (int)pathCopy;
    strcpy((char *)pathAddress, (const char *)path);
    result = ((int (*)(s16, int, int, int))soundFontRoutines->loadPreset)(device, (int)firstPlace, (int)secondPlace, (int)&pathRoom);
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads the first preset of a sound font file that a device takes.
 * HOW: Fills in the file's record and tries the presets 0 to 9 one after the other, with the
 *      bank 0x8000 on both sides, until one is loaded. Nothing in the program calls it.
 * Entry: the device, a value that is not used, path of the file.
 * Exit: returns 0, or the error of the last try. */
/* @implements 0x00741764 ff7 LoadFirstSoundFontPreset */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadFirstSoundFontPreset(s16 device, int unusedValue, int path)
{
    int pathRoomNow;
    int fileAddress;
    int ownUnused;
    s16 zeroOption;
    u16 firstPlace[2];
    s16 secondPlace[2];
    int result;

    pathRoomNow = 128;
    zeroOption = 0;
    fileAddress = path;
    memset(firstPlace, 0, 4);
    memset(secondPlace, 0, 4);
    firstPlace[0] = 0x8000;
    secondPlace[0] = 0x8000;
    for (firstPlace[1] = 0; firstPlace[1] < 10; firstPlace[1]++) {
        secondPlace[1] = firstPlace[1];
        result = ((int (*)(s16, int, int, int))soundFontRoutines->loadPreset)(device, (int)firstPlace, (int)secondPlace, (int)&pathRoomNow);
        if (!result) {
            return result;
        }
    }
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads a sound font file into a bank; the same work as the usual routine with
 *      its values in another order.
 * HOW: Fills in the file's record and calls the manager. Nothing in the program calls it.
 * Entry: the device, path of the file, a value that is not used, the bank.
 * Exit: returns 0, or the error. */
/* @implements 0x007417F1 ff7 LoadSoundFontBankFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadSoundFontBankFile(s16 device, int path, int unusedValue, s16 bank)
{
    int pathRoom;
    int pathAddress;
    int unused;
    s16 curFileOption;
    s16 bankPlace;
    int result;

    pathRoom = 128;
    curFileOption = 0;
    pathAddress = path;
    memset(&bankPlace, 0, 4);
    bankPlace = bank;
    result = ((int (*)(s16, int, int))soundFontRoutines->loadBank)(device, (int)&bankPlace, (int)&pathRoom);
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Asks for the file a bank was loaded from.
 * HOW: Gives the manager room for 128 letters and prints the text of its answer for the
 *      debugger.
 * Entry: the device, the bank, room for the path.
 * Exit: returns 0, or the error; for bank 0 it returns 0 and does nothing. */
/* @implements 0x00741839 ff7 GetSoundFontBankPath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int GetSoundFontBankPath(s16 device, u16 bank, int pathResult)
{
    int pathRoom;
    int pathAddress;
    int spareA;
    int spareSecond;
    int result;
    s16 bankPlace;

    if (!bank) {
        return 0;
    }
    memset(&pathRoom, 0, 14);
    memset(&bankPlace, 0, 4);
    pathAddress = pathResult;
    pathRoom = 128;
    bankPlace = bank;
    result = ((int (*)(s16, int, int))soundFontRoutines->getBankPath)(device, (int)&bankPlace, (int)&pathRoom);
    OutputDebugStringA(GetSoundFontErrorText(result));
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Tells whether all of the device's sample memory is free.
 * HOW: Compares the memory with the free part of it. It also looks at the highest bit of the
 *      device's abilities, but these are only cleared and never asked for, so the bit is never
 *      set.
 * Entry: the device, where to put the memory, where to put the free part.
 * Exit: returns 1 when both are the same, else 0. */
/* @implements 0x007418AE ff7 IsSoundFontMemoryFree */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int IsSoundFontMemoryFree(s16 device, int *memoryResult, int *freeResult)
{
    int deviceCaps;
    int capsFlags[2];
    int unused[23];

    memset(&deviceCaps, 0, 102);
    if (*(int *)((char *)capsFlags + 2) & ~0x7fffffff) {
        return 0;
    }
    ((int (*)(s16, int, int))soundFontRoutines->getMemorySize)(device, (int)memoryResult, (int)freeResult);
    if (*freeResult == *memoryResult) {
        return 1;
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* The parts of the sound font manager's and the system's device records that hold the name. */
struct SoundFontDeviceCaps {
    char frontPart[22];
    char deviceName[80];
};
struct MidiDeviceCaps {
    char frontPart[8];
    char deviceName[44];
};
extern "C" __declspec(dllimport) unsigned int __stdcall midiOutGetNumDevs(void);

/* WHAT IT DOES: Finds the system's MIDI device that belongs to a sound font device.
 * HOW: Asks the sound font manager for the device's name and compares it with the name of each
 *      MIDI device of the system.
 * Entry: number of the sound font device.
 * Exit: returns the number of the MIDI device, or 0xffff. */
/* @implements 0x00741906 ff7 FindSoundFontMidiDevice */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int FindSoundFontMidiDevice(s16 soundFontDeviceArg)
{
    MidiDeviceCaps midi_caps;
    SoundFontDeviceCaps bank_caps;
    u32 device_count;
    u32 device;

    if (((int (*)(s16, int))soundFontRoutines->getDeviceCaps)(soundFontDeviceArg, (int)&bank_caps)) {
        return 0xffff;
    }
    device_count = midiOutGetNumDevs();
    for (device = 0; device < device_count; device++) {
        if (midiOutGetDevCapsA(device, (int)&midi_caps, 52)) {
            return 0xffff;
        }
        if (!strcmp((const char *)midi_caps.deviceName, (const char *)bank_caps.deviceName)) {
            return device;
        }
    }
    return 0xffff;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Returns the number of sound font devices.
 * HOW: Asks the manager.
 * Entry: nothing.
 * Exit: returns the number. */
/* @implements 0x00741A20 ff7 CountSoundFontDevices */
int CountSoundFontDevices(void)
{
    u16 deviceTotal;

    ((int (*)(int))soundFontRoutines->getDeviceCount)((int)&deviceTotal);
    return deviceTotal;
}

/* WHAT IT DOES: Empties the first preset the game loaded.
 * HOW: Tells the manager to empty preset 0 of the bank 0x8000.
 * Entry: the device.
 * Exit: returns 0, or the error. */
/* @implements 0x00741A3F ff7 ClearSoundFontPreset */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ClearSoundFontPreset(s16 device)
{
    s16 presetPlace[2];
    int result;

    memset(presetPlace, 0, 4);
    presetPlace[0] = 0x8000;
    presetPlace[1] = 0;
    result = ((int (*)(s16, int))soundFontRoutines->clearPreset)(device, (int)presetPlace);
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
