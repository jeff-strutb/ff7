#include "game.h"

/* WHAT IT DOES: Takes a sound font device for the game's MIDI music.
 * HOW: Loads the sound font manager and looks for the device that belongs to the MIDI device,
 *      or for the one with the most memory. What the player had loaded is kept, then the banks
 *      are emptied. If no device can be opened the manager is let go.
 * Entry: number of the MIDI device, or -1 for the best device.
 * Exit: returns the device's sample memory in bytes, or 0. */
/* @implements 0x0073FE10 ff7 TakeSoundFontDevice */
int TakeSoundFontDevice(int midiDeviceArg)
{
    int hasMemory;
    u16 i;
    int deviceCount;
    int memorySizeLocal;
    int freeMemory;

    if (LoadSoundFontManager()) {
        soundFontDevice = 0xffff;
        if (midiDeviceArg == -1) {
            soundFontDevice = FindBestSoundFontDevice(&memorySizeLocal, &hasMemory);
        } else {
            deviceCount = CountSoundFontDevices();
            if (deviceCount) {
                for (i = 0; i < deviceCount; i++) {
                    if (midiDeviceArg == FindSoundFontMidiDevice(i)) {
                        soundFontDevice = i;
                    }
                }
            }
        }
        if (soundFontDevice != 0xffff && (soundFontDeviceOpen = !OpenSoundFontDevice(soundFontDevice)) != 0) {
            SaveSoundFontBanks(soundFontDevice);
            SaveSoundFontDeviceSetting(soundFontDevice);
            ClearSoundFontBanks(soundFontDevice);
            IsSoundFontMemoryFree(soundFontDevice, &memorySizeLocal, &freeMemory);
            return memorySizeLocal;
        }
        UnloadSoundFontManager(soundFontDevice);
    }
    return 0;
}

/* WHAT IT DOES: Gives the sound font device back as the game found it.
 * HOW: Empties the banks, restores the kept setting and the kept banks, closes the device and
 *      lets the manager go. The mark for an open device stays set.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073FF2C ff7 GiveBackSoundFontDevice */
void GiveBackSoundFontDevice(void)
{
    if (soundFontDeviceOpen) {
        ClearSoundFontBanks(soundFontDevice);
        RestoreSoundFontDeviceSetting(soundFontDevice);
        RestoreSoundFontBanks(soundFontDevice);
        CloseSoundFontDevice(soundFontDevice);
        UnloadSoundFontManager(soundFontDevice);
    }
}

/* WHAT IT DOES: Loads one of the game's sound fonts.
 * HOW: Empties all banks and loads the file into bank 1. An error is written to the debug
 *      output as text.
 * Entry: path of the file.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0073FF88 ff7 LoadGameSoundFont */
int LoadGameSoundFont(int path)
{
    int error;

    if (soundFontDeviceOpen && path) {
        ClearSoundFontBanks(soundFontDevice);
        error = LoadSoundFontBank(soundFontDevice, 1, path);
        if (!error) {
            return 1;
        }
        OutputDebugStringA(GetSoundFontErrorText(error));
    }
    return 0;
}

/* WHAT IT DOES: Loads one preset of a sound font into the chosen device.
 * HOW: Calls the loader for the device with bank 0x8000 for both places. An error is written to
 *      the debug output as text. Nothing in the program calls it.
 * Entry: path of the file, the preset for each of the two places.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0073FFEB ff7 LoadGameSoundFontPreset */
int LoadGameSoundFontPreset(int path, s16 firstPreset, s16 secondPreset)
{
    int error;

    if (soundFontDeviceOpen && path) {
        error = LoadSoundFontPreset(soundFontDevice, 0x8000, firstPreset, 0x8000, secondPreset, path);
        if (!error) {
            return 1;
        }
        OutputDebugStringA(GetSoundFontErrorText(error));
    }
    return 0;
}

/* WHAT IT DOES: Empties the first preset the game loaded.
 * HOW: Calls the routine for the device. An error is written to the debug output as text.
 *      Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0074004E ff7 ClearGameSoundFontPreset */
int ClearGameSoundFontPreset(void)
{
    int error;

    if (soundFontDeviceOpen) {
        error = ClearSoundFontPreset(soundFontDevice);
        if (!error) {
            return 1;
        }
        OutputDebugStringA(GetSoundFontErrorText(error));
    }
    return 0;
}
