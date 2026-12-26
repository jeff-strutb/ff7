#include "game.h"

/* WHAT IT DOES: Lists the sound devices.
 * HOW: Clears the count and lets the system call back for each device. Nothing in the program
 *      calls it.
 * Entry: address for the start of the list.
 * Exit: returns the count of devices. */
/* @implements 0x007402B0 ff7 ListSoundDevices */
int ListSoundDevices(int *listResult)
{
    *listResult = (int)&soundDevices[0].deviceId;
    soundDeviceCount = 0;
    CheckDirectSoundResult(DirectSoundEnumerateA((int)AddSoundDevice, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 17);
    return soundDeviceCount;
}

/* WHAT IT DOES: Frees the list of sound devices.
 * HOW: Frees the id and the two texts of each device. The count stays as it is. Nothing in the
 *      program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007402E9 ff7 FreeSoundDeviceList */
void FreeSoundDeviceList(void)
{
    int i;

    if (!soundDeviceCount) {
    } else {
        for (i = 0; i < soundDeviceCount; i++) {
            if (soundDevices[i].deviceId) {
                FreeMemory(soundDevices[i].deviceId, "C:\\lib\\src\\sound\\dx_snd.cpp", 30);
                soundDevices[i].deviceId = 0;
            }
            if (soundDevices[i].description) {
                FreeMemory(soundDevices[i].description, "C:\\lib\\src\\sound\\dx_snd.cpp", 35);
                soundDevices[i].description = 0;
            }
            if (soundDevices[i].moduleName) {
                FreeMemory(soundDevices[i].moduleName, "C:\\lib\\src\\sound\\dx_snd.cpp", 40);
                soundDevices[i].moduleName = 0;
            }
        }
    }
}

/* WHAT IT DOES: Takes one sound device into the list.
 * HOW: Copies the 16-byte id, if there is one, and the two texts into memory of their own.
 * Entry: the id or 0, the description, the module's name, one value that is not used.
 * Exit: returns 1, so that the listing goes on. */
/* @implements 0x007403D6 ff7 AddSoundDevice */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int __stdcall AddSoundDevice(int deviceId, int description, int moduleName, int user)
{
    soundDevices[soundDeviceCount].deviceId = 0;
    if (deviceId) {
        soundDevices[soundDeviceCount].deviceId = (int)AllocateMemory(16, "C:\\lib\\src\\sound\\dx_snd.cpp", 51);
        memcpy((void *)soundDevices[soundDeviceCount].deviceId, (const void *)deviceId, 16);
    }
    soundDevices[soundDeviceCount].description = (int)AllocateMemory(strlen((const char *)description) + 1, "C:\\lib\\src\\sound\\dx_snd.cpp", 54);
    if (soundDevices[soundDeviceCount].description) {
        strcpy((char *)soundDevices[soundDeviceCount].description, (const char *)description);
    }
    soundDevices[soundDeviceCount].moduleName = (int)AllocateMemory(strlen((const char *)moduleName) + 1, "C:\\lib\\src\\sound\\dx_snd.cpp", 56);
    if (soundDevices[soundDeviceCount].moduleName) {
        strcpy((char *)soundDevices[soundDeviceCount].moduleName, (const char *)moduleName);
    }
    soundDeviceCount++;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts DirectSound.
 * HOW: Makes the object for a device and asks for exclusive use. If that is refused the object
 *      is given back.
 * Entry: the window, the device.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0074052B ff7 OpenDirectSound */
int OpenDirectSound(int window, int deviceId)
{
    int isOpen;

    isOpen = 0;
    if (CheckDirectSoundResult(DirectSoundCreate(deviceId, (int)&directSound, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 68)) {
        if (CheckDirectSoundResult(((Com6_2 *)directSound)->m6(window, 3), "C:\\lib\\src\\sound\\dx_snd.cpp", 73)) {
            isOpen = 1;
        } else {
            ((Com2_0 *)directSound)->m2();
            directSound = 0;
        }
    } else {
        directSound = 0;
    }
    return isOpen;
}

/* WHAT IT DOES: Ends DirectSound.
 * HOW: Gives the object back, if there is one.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007405BE ff7 CloseDirectSound */
void CloseDirectSound(void)
{
    if (directSound) {
        ((Com2_0 *)directSound)->m2();
        directSound = 0;
    }
}

/* WHAT IT DOES: Asks what the sound device can do.
 * HOW: Writes the size of the record and lets DirectSound fill it. Without DirectSound the
 *      record is returned as it is. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns the address of the record, or 0 on an error. */
/* @implements 0x007405E7 ff7 GetDirectSoundAbilities */
int GetDirectSoundAbilities(void)
{
    directSoundAbilities = 96;
    if (directSound && !CheckDirectSoundResult(((Com4_1 *)directSound)->m4((int)&directSoundAbilities), "C:\\lib\\src\\sound\\dx_snd.cpp", 108)) {
        return 0;
    }
    return (int)&directSoundAbilities;
}

/* WHAT IT DOES: Makes the sound buffer into which all others are mixed.
 * HOW: Asks for the primary buffer, sets its format if one is given and plays it in a loop, so
 *      that the mixer never stops.
 * Entry: the format, or 0.
 * Exit: returns the buffer, or 0. */
/* @implements 0x00740632 ff7 MakePrimarySoundBuffer */
int *MakePrimarySoundBuffer(int format)
{
    int curDescriptionSize;
    int bufferFlags;
    int byteCount;
    int reserved;
    int formatAddress;
    int *primaryBuffer;

    primaryBuffer = 0;
    if (directSound) {
        curDescriptionSize = 20;
        bufferFlags = 1;
        byteCount = 0;
        formatAddress = 0;
        reserved = 0;
        if (CheckDirectSoundResult(((Com3_3 *)directSound)->m3((int)&curDescriptionSize, (int)&primaryBuffer, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 131)) {
            if (format) {
                CheckDirectSoundResult(((Com14_1 *)primaryBuffer)->m14(format), "C:\\lib\\src\\sound\\dx_snd.cpp", 135);
            }
            CheckDirectSoundResult(((Com12_3 *)primaryBuffer)->m12(0, 0, 1), "C:\\lib\\src\\sound\\dx_snd.cpp", 139);
        } else {
            primaryBuffer = 0;
        }
    }
    return primaryBuffer;
}

/* WHAT IT DOES: Makes a sound buffer for one sound.
 * HOW: Asks for a buffer whose frequency, volume and left to right place can be set. Its sound
 *      is written once and mixed by the processor, and it tells its play place exactly.
 * Entry: size in bytes, the format.
 * Exit: returns the buffer, or 0. */
/* @implements 0x00740700 ff7 MakeSoundBuffer */
int *MakeSoundBuffer(int bufferSize, int format)
{
    int curDescriptionSize;
    int bufferFlags;
    int byteCount;
    int reserved;
    int formatAddress;
    int *result;

    result = 0;
    if (directSound) {
        curDescriptionSize = 20;
        bufferFlags = 0x100ea;
        byteCount = bufferSize;
        formatAddress = format;
        reserved = 0;
        if (!CheckDirectSoundResult(((Com3_3 *)directSound)->m3((int)&curDescriptionSize, (int)&result, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 165)) {
            result = 0;
        }
    }
    return result;
}

/* WHAT IT DOES: Makes a second buffer that plays the same sound.
 * HOW: One call to DirectSound; both buffers share the data.
 * Entry: the buffer.
 * Exit: returns the new buffer, or 0. */
/* @implements 0x00740777 ff7 DuplicateSoundBuffer */
int *DuplicateSoundBuffer(int *buffer)
{
    int *duplicate;

    if (buffer && (directSound && CheckDirectSoundResult(((Com5_2 *)directSound)->m5((int)buffer, (int)&duplicate), "C:\\lib\\src\\sound\\dx_snd.cpp", 182))) {
        return duplicate;
    }
    return 0;
}

/* WHAT IT DOES: Gives a sound buffer back.
 * HOW: Does nothing for buffer 0. The answer of the call is the number of users left, so it is
 *      reported as an error when others still use the buffer.
 * Entry: buffer.
 * Exit: nothing. */
/* @implements 0x007407C6 ff7 ReleaseSoundBuffer */
void ReleaseSoundBuffer(int *buffer)
{
    if (buffer) {
        CheckDirectSoundResult(((Com2_0 *)buffer)->m2(), "C:\\lib\\src\\sound\\dx_snd.cpp", 196);
    }
}

/* WHAT IT DOES: Opens a part of a sound buffer for writing.
 * HOW: A part that goes over the buffer's end comes back as two pieces. If the buffer was lost
 *      it is restored and locked again; that second try counts as good even if it fails.
 * Entry: the buffer, the number of bytes, where to put address and size of the first and of the
 *        second piece, the start in the buffer.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x007407F0 ff7 LockSoundBuffer */
int LockSoundBuffer(int *buffer, int byteCount, int addressResult1, int sizeResult1, int addressResult2, int sizeResult2, int start)
{
    int answer;

    if (buffer) {
        answer = ((Com11_7 *)buffer)->m11(start, byteCount, addressResult1, sizeResult1, addressResult2, sizeResult2, 0);
        switch (answer) {
        case -0x7787ff6a:
            if (CheckDirectSoundResult(((Com20_0 *)buffer)->m20(), "C:\\lib\\src\\sound\\dx_snd.cpp", 211)) {
                CheckDirectSoundResult(((Com11_7 *)buffer)->m11(start, byteCount, addressResult1, sizeResult1, addressResult2, sizeResult2, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 214);
                return 1;
            }
        case 0:
            return 1;
        }
    }
    return 0;
}

/* WHAT IT DOES: Closes a part of a sound buffer after writing.
 * HOW: Hands back the addresses and sizes of the two pieces.
 * Entry: the buffer, address and size of the first and of the second piece.
 * Exit: nothing. */
/* @implements 0x007408B0 ff7 UnlockSoundBuffer */
void UnlockSoundBuffer(int *buffer, int address1, int size1, int address2, int size2)
{
    if (buffer) {
        CheckDirectSoundResult(((Com19_4 *)buffer)->m19(address1, size1, address2, size2), "C:\\lib\\src\\sound\\dx_snd.cpp", 232);
    }
}

/* WHAT IT DOES: Moves a sound buffer to a place from which it plays on.
 * HOW: One call to DirectSound.
 * Entry: the buffer, the place in bytes.
 * Exit: nothing. */
/* @implements 0x007408EA ff7 SetSoundBufferPosition */
void SetSoundBufferPosition(int *buffer, int position)
{
    if (buffer) {
        CheckDirectSoundResult(((Com13_1 *)buffer)->m13(position), "C:\\lib\\src\\sound\\dx_snd.cpp", 243);
    }
}

/* WHAT IT DOES: Tells which place of a sound buffer is heard now.
 * HOW: One call to DirectSound. A place other than 0 is also taken as the sign that the sound
 *      has begun and not ended.
 * Entry: the buffer.
 * Exit: returns the place in bytes, or 0. */
/* @implements 0x00740918 ff7 GetSoundBufferPosition */
int GetSoundBufferPosition(int *buffer)
{
    int playPosition;

    playPosition = 0;
    if (buffer) {
        CheckDirectSoundResult(((Com4_2 *)buffer)->m4((int)&playPosition, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 253);
    }
    return playPosition;
}

/* WHAT IT DOES: Plays a sound buffer from where it stands.
 * HOW: If the buffer was lost its memory is restored, but the sound in it is gone, and the
 *      caller has to load it again.
 * Entry: the buffer, 1 to play in a loop.
 * Exit: returns 1 if it plays, -1 if the buffer was lost, 0 on any other error. */
/* @implements 0x00740955 ff7 PlaySoundBuffer */
int PlaySoundBuffer(int *buffer, int isLooping)
{
    int answer;

    if (buffer) {
        answer = ((Com12_3 *)buffer)->m12(0, 0, isLooping);
        switch (answer) {
        case -0x7787ff6a:
            CheckDirectSoundResult(((Com20_0 *)buffer)->m20(), "C:\\lib\\src\\sound\\dx_snd.cpp", 270);
            return -1;
        case 0:
            return 1;
        }
    }
    return 0;
}

/* WHAT IT DOES: Stops a sound buffer where it stands.
 * HOW: One call to DirectSound.
 * Entry: the buffer.
 * Exit: nothing. */
/* @implements 0x007409C0 ff7 StopSoundBuffer */
void StopSoundBuffer(int *buffer)
{
    if (buffer) {
        CheckDirectSoundResult(((Com18_0 *)buffer)->m18(), "C:\\lib\\src\\sound\\dx_snd.cpp", 285);
    }
}

/* WHAT IT DOES: Sets the left to right place of a sound buffer.
 * HOW: A value outside -10000 (left) to 10000 (right) is refused.
 * Entry: the buffer, the place in hundredths of a decibel.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x007409EA ff7 SetSoundBufferPan */
int SetSoundBufferPan(int *buffer, int pan)
{
    if (pan < -0x2710 || pan > 0x2710) {
        return 0;
    }
    if (buffer) {
        return CheckDirectSoundResult(((Com16_1 *)buffer)->m16(pan), "C:\\lib\\src\\sound\\dx_snd.cpp", 296);
    }
    return 0;
}

/* WHAT IT DOES: Sets the volume of a sound buffer.
 * HOW: A value outside -10000 (silent) to 0 (full) is refused.
 * Entry: the buffer, the volume in hundredths of a decibel.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x00740A32 ff7 SetSoundBufferVolume */
int SetSoundBufferVolume(int *buffer, int volume)
{
    if (volume < -0x2710 || volume > 0) {
        return 0;
    }
    if (buffer) {
        return CheckDirectSoundResult(((Com15_1 *)buffer)->m15(volume), "C:\\lib\\src\\sound\\dx_snd.cpp", 309);
    }
    return 0;
}

/* WHAT IT DOES: Sets the speed at which a sound buffer is played, and so its pitch.
 * HOW: A value outside 100 to 100,000 samples a second is refused.
 * Entry: the buffer, the samples per second.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x00740A77 ff7 SetSoundBufferFrequency */
int SetSoundBufferFrequency(int *buffer, u32 frequency)
{
    if (frequency < 100 || frequency > 0x186a0) {
        return 0;
    }
    if (buffer) {
        return CheckDirectSoundResult(((Com17_1 *)buffer)->m17(frequency), "C:\\lib\\src\\sound\\dx_snd.cpp", 322);
    }
    return 0;
}
