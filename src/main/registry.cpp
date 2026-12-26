#include "game.h"

/* WHAT IT DOES: Opens the registry key of the game and keeps it. No place in the program calls
 *      it.
 * HOW: Opens it for reading only, so the routines that write through this key would fail.
 * Entry: nothing.
 * Exit: returns 1 when the key is open, else 0. */
/* @implements 0x0040A420 ff7 OpenGameSettingsKey */
int OpenGameSettingsKey(void)
{
    return !RegOpenKeyExA(-0x7ffffffe, (int)gameSettingsKey, 0, 0x20019, (int)&openSettingsKey);
}

/* WHAT IT DOES: Closes the registry key of the game again. No place in the program calls it.
 * HOW: Closes the key that was kept.
 * Entry: nothing.
 * Exit: returns 1 when that worked, else 0. */
/* @implements 0x0040A446 ff7 CloseGameSettingsKey */
int CloseGameSettingsKey(void)
{
    return !RegCloseKey(openSettingsKey);
}

/* WHAT IT DOES: Reads the options of the sound from the registry; bit 0 swaps the two sides.
 * HOW: Opens the sound key, reads the value and closes the key.
 * Entry: where the options go.
 * Exit: returns 1 when they were read, else 0. */
/* @implements 0x0040A45C ff7 ReadSoundOptions */
int ReadSoundOptions(int options)
{
    int registryKey;
    int result;

    result = 0;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)soundSettingsKey, 0, 0x20019, (int)&registryKey)) {
        result = ReadSoundOptionsValue(registryKey, options);
        RegCloseKey(registryKey);
    }
    return result;
}

/* WHAT IT DOES: Reads from the registry which sound device the player chose.
 * HOW: Opens the sound key, reads the 16 bytes of the device and closes the key.
 * Entry: where the 16 bytes go.
 * Exit: returns 1 when a device was read, else 0. */
/* @implements 0x0040A4AC ff7 ReadSoundDeviceId */
int ReadSoundDeviceId(u8 *deviceId)
{
    int registryKey;
    int result;

    result = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)soundSettingsKey, 0, 0x20019, (int)&registryKey)) {
        result = ReadSoundDeviceValue(registryKey, deviceId);
        RegCloseKey(registryKey);
    } else {
        result = 0;
    }
    return result;
}

/* WHAT IT DOES: Reads from the registry which MIDI device the player chose.
 * HOW: Opens the MIDI key, reads the number and closes the key.
 * Entry: where the number goes.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x0040A505 ff7 ReadMidiDeviceNumber */
int ReadMidiDeviceNumber(int deviceNumber)
{
    int registryKey;
    int result;

    result = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)midiSettingsKey, 0, 0x20019, (int)&registryKey)) {
        result = ReadMidiDeviceValue(registryKey, deviceNumber);
        RegCloseKey(registryKey);
    } else {
        result = 0;
    }
    return result;
}

/* WHAT IT DOES: Reads the options of the MIDI music from the registry.
 * HOW: Opens the MIDI key, reads the value and closes the key.
 * Entry: where the options go.
 * Exit: returns 1 when they were read, else 0. */
/* @implements 0x0040A55E ff7 ReadMidiOptions */
int ReadMidiOptions(int options)
{
    int registryKey;
    int result;

    result = 0;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)midiSettingsKey, 0, 0x20019, (int)&registryKey)) {
        result = ReadMidiOptionsValue(registryKey, options);
        RegCloseKey(registryKey);
    }
    return result;
}

/* WHAT IT DOES: Writes the chosen sound device to the registry. No place in the program calls
 *      it.
 * HOW: Opens the sound key for reading only and then writes to it, which Windows refuses.
 * Entry: the 16 bytes of the device, or 0 to delete the value.
 * Exit: returns 1 when it was written, else 0. */
/* @implements 0x0040A5AE ff7 SaveSoundDeviceId */
int SaveSoundDeviceId(int deviceId)
{
    int registryKey;
    int result;

    result = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)soundSettingsKey, 0, 0x20019, (int)&registryKey)) {
        result = WriteSoundDeviceValue(registryKey, deviceId);
        RegCloseKey(registryKey);
    } else {
        result = 0;
    }
    return result;
}

/* WHAT IT DOES: Writes the display device as a text to the registry. No place in the program
 *      calls it.
 * HOW: Uses the key that OpenGameSettingsKey keeps. Other parts of the program keep the device
 *      under the same name as 16 bytes.
 * Entry: the text, or 0 to delete the value.
 * Exit: returns 1 when that worked, else 0. */
/* @implements 0x0040A607 ff7 SaveDisplayDeviceText */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int SaveDisplayDeviceText(int deviceText)
{
    if (deviceText) {
        return !RegSetValueExA(openSettingsKey, (int)displayDeviceValueName, 0, 1, deviceText, strlen((const char *)deviceText) + 1);
    }
    return !RegDeleteValueA(openSettingsKey, (int)displayDeviceValueName);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Writes the number of the chosen MIDI device to the registry. No place in the
 *      program calls it.
 * HOW: Opens the MIDI key for reading only and then writes to it, which Windows refuses.
 * Entry: address of the number.
 * Exit: returns 1 when it was written, else 0. */
/* @implements 0x0040A659 ff7 SaveMidiDeviceNumber */
int SaveMidiDeviceNumber(int deviceNumber)
{
    int registryKey;
    int result;

    result = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)midiSettingsKey, 0, 0x20019, (int)&registryKey)) {
        result = WriteMidiDeviceValue(registryKey, deviceNumber);
        RegCloseKey(registryKey);
    } else {
        result = 0;
    }
    return result;
}

/* WHAT IT DOES: Reads the display device as a text from the registry. No place in the program
 *      calls it.
 * HOW: Uses the key that OpenGameSettingsKey keeps. Up to 256 letters are read into a buffer
 *      and copied. When it fails, the text of the caller stays as it was.
 * Entry: where the text goes.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x0040A6B2 ff7 ReadDisplayDeviceText */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ReadDisplayDeviceText(int deviceText)
{
    int status;
    int curText[64];
    int valueType;
    int valueSize;

    valueSize = 256;
    status = RegQueryValueExA(openSettingsKey, (int)displayDeviceValueName, 0, (int)&valueType, (int)curText, (int)&valueSize);
    if (!status) {
        strcpy((char *)deviceText, (const char *)curText);
        return 1;
    }
    deviceText = 0;
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads from the registry the name of the kind of MIDI data, by which the music
 *      archive is chosen.
 * HOW: Opens the MIDI key, reads the text and closes the key.
 * Entry: where the name goes.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x0040A731 ff7 ReadMidiDataType */
int ReadMidiDataType(int typeName)
{
    int registryKey;
    int result;

    result = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)midiSettingsKey, 0, 0x20019, (int)&registryKey)) {
        result = ReadMidiDataTypeValue(registryKey, typeName);
        RegCloseKey(registryKey);
    } else {
        result = 0;
    }
    return result;
}

/* WHAT IT DOES: Writes the name of the kind of MIDI data to the registry. No place in the
 *      program calls it.
 * HOW: Opens the MIDI key for reading only and then writes to it, which Windows refuses.
 * Entry: the name, or 0 to delete the value.
 * Exit: returns 1 when that worked, else 0. */
/* @implements 0x0040A78A ff7 SaveMidiDataType */
int SaveMidiDataType(int typeName)
{
    int registryKey;
    int result;

    result = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)midiSettingsKey, 0, 0x20019, (int)&registryKey)) {
        result = WriteMidiDataTypeValue(registryKey, typeName);
        RegCloseKey(registryKey);
    } else {
        result = 0;
    }
    return result;
}

/* WHAT IT DOES: Reads the 16 bytes of the sound device from an open registry key.
 * HOW: When the value is there but empty, the 16 bytes are filled with 255 and it counts as not
 *      read.
 * Entry: the open key, where the bytes go.
 * Exit: returns 1 when a device was read, else 0. */
/* @implements 0x0040A7E3 ff7 ReadSoundDeviceValue */
int ReadSoundDeviceValue(int registryKey, u8 *deviceId)
{
    u32 byteIndexKept;
    int succeeded;
    int valueType;
    int valueSize;

    succeeded = 1;
    valueSize = 16;
    if (!RegQueryValueExA(registryKey, (int)soundDeviceValueName, 0, (int)&valueType, (int)deviceId, (int)&valueSize)) {
        if (deviceId && !valueSize) {
            for (byteIndexKept = 0; byteIndexKept < 16; byteIndexKept++) {
                deviceId[byteIndexKept] = 255;
            }
            succeeded = 0;
        }
    } else {
        succeeded = 0;
    }
    return succeeded;
}

/* WHAT IT DOES: Writes the 16 bytes of the sound device to an open registry key.
 * HOW: Writes them as binary data, or deletes the value.
 * Entry: the open key; the bytes, or 0 to delete the value.
 * Exit: returns 1 when that worked, else 0. */
/* @implements 0x0040A85E ff7 WriteSoundDeviceValue */
int WriteSoundDeviceValue(int registryKey, int deviceId)
{
    if (deviceId) {
        return !RegSetValueExA(registryKey, (int)soundDeviceValueName, 0, 3, deviceId, 16);
    }
    return !RegDeleteValueA(registryKey, (int)soundDeviceValueName);
}

/* WHAT IT DOES: Reads the options of the sound from an open registry key.
 * HOW: Reads one number of 4 bytes.
 * Entry: the open key, where the options go.
 * Exit: returns 1 when they were read, else 0. */
/* @implements 0x0040A89D ff7 ReadSoundOptionsValue */
int ReadSoundOptionsValue(int registryKey, int options)
{
    int valueType;
    int valueSize;

    valueSize = 4;
    return !RegQueryValueExA(registryKey, (int)soundOptionsValueName, 0, (int)&valueType, options, (int)&valueSize);
}

/* WHAT IT DOES: Writes the options of the sound to an open registry key. No place in the
 *      program calls it.
 * HOW: Writes one number of 4 bytes.
 * Entry: the open key, address of the options.
 * Exit: returns 1 when that worked, else 0. */
/* @implements 0x0040A8D0 ff7 WriteSoundOptionsValue */
int WriteSoundOptionsValue(int registryKey, int options)
{
    return !RegSetValueExA(registryKey, (int)soundOptionsValueName, 0, 4, options, 4);
}

/* WHAT IT DOES: Reads the options of the MIDI music from an open registry key.
 * HOW: Reads one number of 4 bytes.
 * Entry: the open key, where the options go.
 * Exit: returns 1 when they were read, else 0. */
/* @implements 0x0040A8F3 ff7 ReadMidiOptionsValue */
int ReadMidiOptionsValue(int registryKey, int options)
{
    int valueType;
    int valueSize;

    valueSize = 4;
    return !RegQueryValueExA(registryKey, (int)midiOptionsValueName, 0, (int)&valueType, options, (int)&valueSize);
}

/* WHAT IT DOES: Writes the options of the MIDI music to an open registry key. No place in the
 *      program calls it.
 * HOW: Writes one number of 4 bytes.
 * Entry: the open key, address of the options.
 * Exit: returns 1 when that worked, else 0. */
/* @implements 0x0040A926 ff7 WriteMidiOptionsValue */
int WriteMidiOptionsValue(int registryKey, int options)
{
    return !RegSetValueExA(registryKey, (int)midiOptionsValueName, 0, 4, options, 4);
}

/* WHAT IT DOES: Reads the number of the MIDI device from an open registry key.
 * HOW: Reads one number of 4 bytes.
 * Entry: the open key, where the number goes.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x0040A949 ff7 ReadMidiDeviceValue */
int ReadMidiDeviceValue(int registryKey, int deviceNumber)
{
    int valueType;
    int valueSize;

    valueSize = 4;
    return !RegQueryValueExA(registryKey, (int)midiDeviceValueName, 0, (int)&valueType, deviceNumber, (int)&valueSize);
}

/* WHAT IT DOES: Writes the number of the MIDI device to an open registry key.
 * HOW: Writes one number of 4 bytes.
 * Entry: the open key, address of the number.
 * Exit: returns 1 when that worked, else 0. */
/* @implements 0x0040A97C ff7 WriteMidiDeviceValue */
int WriteMidiDeviceValue(int registryKey, int deviceNumber)
{
    if (!RegSetValueExA(registryKey, (int)midiDeviceValueName, 0, 4, deviceNumber, 4)) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Reads the name of the kind of MIDI data from an open registry key.
 * HOW: Up to 256 letters are read into a buffer and copied. When it fails, the text of the
 *      caller stays as it was.
 * Entry: the open key, where the name goes.
 * Exit: returns 1 when it was read, else 0. */
/* @implements 0x0040A9A7 ff7 ReadMidiDataTypeValue */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ReadMidiDataTypeValue(int registryKey, int typeName)
{
    int status;
    int curText[64];
    int valueType;
    int valueSize;

    valueSize = 256;
    status = RegQueryValueExA(registryKey, (int)midiDataValueName, 0, (int)&valueType, (int)curText, (int)&valueSize);
    if (!status) {
        strcpy((char *)typeName, (const char *)curText);
        return 1;
    }
    typeName = 0;
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Writes the name of the kind of MIDI data to an open registry key.
 * HOW: Writes it as a text with its end, or deletes the value.
 * Entry: the open key; the name, or 0 to delete the value.
 * Exit: returns 1 when that worked, else 0. */
/* @implements 0x0040AA24 ff7 WriteMidiDataTypeValue */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int WriteMidiDataTypeValue(int registryKey, int typeName)
{
    if (typeName) {
        return !RegSetValueExA(registryKey, (int)midiDataValueName, 0, 1, typeName, strlen((const char *)typeName) + 1);
    }
    return !RegDeleteValueA(registryKey, (int)midiDataValueName);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the timer that counts the time played and the countdown.
 * HOW: Asks Windows to call OnGameTimer again and again. The time between two calls is 17 ms.
 *      With the software renderer it is 40 ms at the full picture size, and 25 ms on a computer
 *      whose clock runs below 266 million a second.
 * Entry: nothing.
 * Exit: returns 1 when the timer runs, else 0. */
/* @implements 0x0040AA70 ff7 StartGameTimer */
int StartGameTimer(void)
{
    GraphicsState *graphics;
    int period;

    graphics = GetGraphicsState();
    if (graphics->driverKind == 1) {
        if (ReadScreenSizeMode() == 2) {
            period = 40;
        } else if (graphics->clockFrequency < 266000000.0) {
            period = 25;
        } else {
            period = 17;
        }
    } else {
        period = 17;
    }
    gameTimerTicks = 0;
    gameTimer = 0;
    InitializeCriticalSection((int)gameTimerLock);
    gameTimer = timeSetEvent(period, 17, (int)OnGameTimer, 0, 1);
    return gameTimer != 0;
}

/* WHAT IT DOES: Stops the timer that counts the time played.
 * HOW: Does so only while it runs, and gives the lock back.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0040AB12 ff7 StopGameTimer */
void StopGameTimer(void)
{
    if (gameTimer) {
        timeKillEvent(gameTimer);
        gameTimer = 0;
        DeleteCriticalSection((int)gameTimerLock);
    }
}

/* WHAT IT DOES: Counts the time played and the countdown on by one tick.
 * HOW: Windows calls it on a thread of its own, so a lock guards the numbers. Each call counts
 *      as one sixtieth of a second, 0x444 parts of 65536, whatever the time between two calls
 *      is; with the slower timers the clocks of the game run slow. While a battle is paused
 *      only the ticks are counted. The countdown stops at 0, unless its switch lets it count
 *      up. Nothing is counted once the player asked to quit. The last part of the test for the
 *      pause is a constant 0.
 * Entry: the five values of a Windows timer routine; none is used.
 * Exit: nothing. */
/* @implements 0x0040AB41 ff7 OnGameTimer */
void __stdcall OnGameTimer(int timerId, int message, int userValue, int firstReserved, int secondReserved)
{
    if (GetGraphicsState()->quitRequested) {
    } else {
        EnterCriticalSection((int)gameTimerLock);
        gameTimerTicks++;
        if ((!battlePaused && !isBattlePaused) || 0) {
            gameTimeFraction += 0x444;
            if (gameTimeFraction >> 16) {
                playSeconds++;
                gameTimeFraction &= 0xffff;
            }
            countdownFraction += 0x444;
            if (countdownFraction >> 16) {
                if (!(savedTimerFlags & 2)) {
                    if (countdownTime) {
                        countdownTime--;
                    }
                } else {
                    countdownTime++;
                }
                countdownFraction &= 0xffff;
            }
        }
        LeaveCriticalSection((int)gameTimerLock);
    }
}

/* WHAT IT DOES: Tells how often the timer of the game has been called since it was started.
 * HOW: Reads the counter. The counter also goes on during a pause.
 * Entry: nothing.
 * Exit: returns the number of ticks. */
/* @implements 0x0040AC44 ff7 GetGameTimerTicks */
int GetGameTimerTicks(void)
{
    return gameTimerTicks;
}
