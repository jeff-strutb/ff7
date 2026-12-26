#include "game.h"

/* WHAT IT DOES: Carries out one numbered command for music and sound effects. Battles, fields,
 *      menus and the world map all go through it.
 * HOW: 16 and 20 play a piece of music, from a wave file or as MIDI, and stop the other kind.
 *      24 and 25 do the same with a cross fade. 192 to 194 set or fade the music volume, 208 to
 *      210 the speed, 240 stops the music, 154 and 155 let it go on or pause it. 32 to 39 play
 *      one to four effects on the first four channels, 40 to 43 one effect on one channel, 48
 *      an effect of the menus. 160 to 189 set or slide volume, left to right place and pitch of
 *      one channel or of all. 156 and 157 let the effects go on or pause them, 241 stops them,
 *      152 and 153 do this for effects and music together. Command 21 only writes to the log.
 *      The last three values are not used.
 * Entry: the command, its values.
 * Exit: returns 1 if the command was carried out, else 0. The commands for speed, and 194, are
 *        carried out but return 0. */
/* @implements 0x00736F40 ff7 RunSoundCommand */
int RunSoundCommand(u16 command, int value1, int value2, int value3, int value4, int value5, int value6, int value7, int value8)
{
    int isDone;
    int piece;

    isDone = 0;
    switch (command) {
    case 16:
    case 20:
        piece = value1;
        if (!piece) {
            StopWaveMusic();
            StopMidi();
        }
        if (piece <= 0 || piece > 98) {
            break;
        }
        musicKind = GetMusicKind(piece);
        switch (musicKind) {
        case 0:
            StopMidi();
            PlayWaveMusic(piece, 0);
            break;
        case 1:
            StopWaveMusic();
            PlayMidiSong(piece, 0, 0);
        }
        isDone = 1;
        break;
    case 21:
        LogText("!!!!SADNESS!!!!  ACCESS.CPP::SOUND_SIDE_SWITCH");
        break;
    case 24:
    case 25:
        piece = value1;
        if (!piece) {
            StopWaveMusic();
            StopMidi();
        }
        if (piece <= 0 || piece > 98) {
            break;
        }
        musicKind = GetMusicKind(piece);
        switch (musicKind) {
        case 0:
            CrossFadeMidi(0, value2);
            CrossFadeWaveMusic(piece, value2);
            break;
        case 1:
            CrossFadeWaveMusic(0, value2);
            CrossFadeMidi(piece, value2 & 0xff);
        }
        isDone = 1;
        break;
    case 155:
        PauseWaveMusic();
        PauseMidi();
        isDone = 1;
        break;
    case 154:
        ResumeWaveMusic();
        ResumeMidi();
        isDone = 1;
        break;
    case 192:
        SetWaveMusicVolume(value1);
        SetMidiVolume(value1);
        isDone = 1;
        break;
    case 193:
        FadeWaveMusicVolumeTo(value2, value1);
        FadeMidiVolumeTo(value2, value1);
        isDone = 1;
        break;
    case 194:
        FadeWaveMusicVolumeBetween(value1, value2, value3);
        FadeMidiVolumeBetween(value1 & 0xff, value2 & 0xff, value3 & 0xff);
        break;
    case 240:
        StopWaveMusic();
        StopMidi();
        isDone = 1;
        break;
    case 208:
        SetMidiTempo(value1);
        break;
    case 209:
        SlideMidiTempo(value1, value2 & 0xff);
        break;
    case 210:
        FadeMidiTempo(value1 & 0xff, value2, value3);
        break;
    case 241:
        StopAllSoundEffects();
        isDone = 1;
        break;
    case 40:
        PlaySoundOnChannel(value1, value2, 1);
        isDone = 1;
        break;
    case 41:
        PlaySoundOnChannel(value1, value2, 2);
        isDone = 1;
        break;
    case 42:
        PlaySoundOnChannel(value1, value2, 3);
        isDone = 1;
        break;
    case 43:
        PlaySoundOnChannel(value1, value2, 4);
        isDone = 1;
        break;
    case 32:
    case 36:
        PlaySoundOnChannels(value1, value2, 0, 0, 0);
        isDone = 1;
        break;
    case 33:
    case 37:
        PlaySoundOnChannels(value1, value2, value3, 0, 0);
        isDone = 1;
        break;
    case 34:
    case 38:
        PlaySoundOnChannels(value1, value2, value3, value4, 0);
        isDone = 1;
        break;
    case 35:
    case 39:
        PlaySoundOnChannels(value1, value2, value3, value4, value5);
        isDone = 1;
        break;
    case 160:
        SetSoundChannelVolume(value1, 1);
        isDone = 1;
        break;
    case 161:
        SetSoundChannelVolume(value1, 2);
        isDone = 1;
        break;
    case 162:
        SetSoundChannelVolume(value1, 3);
        isDone = 1;
        break;
    case 163:
        SetSoundChannelVolume(value1, 4);
        isDone = 1;
        break;
    case 184:
        SetAllChannelVolumes(value1);
        isDone = 1;
        break;
    case 164:
        SlideSoundChannelVolume(value2, 1, value1);
        isDone = 1;
        break;
    case 165:
        SlideSoundChannelVolume(value2, 2, value1);
        isDone = 1;
        break;
    case 166:
        SlideSoundChannelVolume(value2, 3, value1);
        isDone = 1;
        break;
    case 167:
        SlideSoundChannelVolume(value2, 4, value1);
        isDone = 1;
        break;
    case 185:
        SlideAllChannelVolumes(value2, value1);
        isDone = 1;
        break;
    case 168:
        SetSoundChannelPan(value1, 1);
        isDone = 1;
        break;
    case 169:
        SetSoundChannelPan(value1, 2);
        isDone = 1;
        break;
    case 170:
        SetSoundChannelPan(value1, 3);
        isDone = 1;
        break;
    case 171:
        SetSoundChannelPan(value1, 4);
        isDone = 1;
        break;
    case 186:
        SetAllChannelPans(value1);
        isDone = 1;
        break;
    case 172:
        SlideSoundChannelPan(value2, 1, value1);
        isDone = 1;
        break;
    case 173:
        SlideSoundChannelPan(value2, 2, value1);
        isDone = 1;
        break;
    case 174:
        SlideSoundChannelPan(value2, 3, value1);
        isDone = 1;
        break;
    case 175:
        SlideSoundChannelPan(value2, 4, value1);
        isDone = 1;
        break;
    case 187:
        SlideAllChannelPans(value2, value1);
        isDone = 1;
        break;
    case 176:
        SetSoundChannelPitch(value1, 1);
        isDone = 1;
        break;
    case 177:
        SetSoundChannelPitch(value1, 2);
        isDone = 1;
        break;
    case 178:
        SetSoundChannelPitch(value1, 3);
        isDone = 1;
        break;
    case 179:
        SetSoundChannelPitch(value1, 4);
        isDone = 1;
        break;
    case 188:
        SetAllChannelPitches(value1);
        isDone = 1;
        break;
    case 180:
        SlideSoundChannelPitch(value2, 1, value1);
        isDone = 1;
        break;
    case 181:
        SlideSoundChannelPitch(value2, 2, value1);
        isDone = 1;
        break;
    case 182:
        SlideSoundChannelPitch(value2, 3, value1);
        isDone = 1;
        break;
    case 183:
        SlideSoundChannelPitch(value2, 4, value1);
        isDone = 1;
        break;
    case 189:
        SlideAllChannelPitches(value2, value1);
        isDone = 1;
        break;
    case 157:
        PauseAllSoundEffects();
        isDone = 1;
        break;
    case 156:
        ResumeAllSoundEffects();
        isDone = 1;
        break;
    case 48:
        PlaySoundEffect(value1);
        isDone = 1;
        break;
    case 153:
        PauseAllSoundEffects();
        PauseWaveMusic();
        PauseMidi();
        isDone = 1;
        break;
    case 152:
        ResumeAllSoundEffects();
        ResumeWaveMusic();
        ResumeMidi();
        isDone = 1;
    }
    return isDone;
}

/* WHAT IT DOES: Tells whether a piece of music comes from a wave file or is played as MIDI.
 * HOW: Pieces 15, 65, 88 and 97 are always wave files. Pieces 1, 2, 7 and 81 are wave files if
 *      the registry allows wave music. All others are MIDI.
 * Entry: number of the piece.
 * Exit: returns 0 for a wave file, 1 for MIDI. */
/* @implements 0x00737863 ff7 GetMusicKind */
int GetMusicKind(int pieceNumber)
{
    switch (pieceNumber) {
    case 1:
    case 2:
    case 7:
    case 81:
        if (waveMusicAllowed) {
            return 0;
        }
        break;
    case 15:
    case 65:
    case 88:
    case 97:
        return 0;
    case 50:
    case 91:
    case 94:
        break;
    default:
        return 1;
    }
    return 1;
}

/* WHAT IT DOES: Chooses the MIDI device and data archive and makes MIDI ready.
 * HOW: Reads the device and the options from the registry. For a device of maker 2 a sound font
 *      device is taken, and the largest of three sound fonts that fits its memory is loaded:
 *      from 4 MB, from 2 MB or from 512 KB. The kind of data in the registry chooses the
 *      archive; one Yamaha driver that is set to General MIDI gets its own archive. Any other
 *      General MIDI device is reset. The archive is opened as number 11. Then the stream is
 *      opened once to keep the device's volume and to see whether it can be set, and closed
 *      again. A volume of 0 counts as full.
 * Entry: the data directory, one value that is not used.
 * Exit: returns 1 if MIDI can be used, else 0. */
/* @implements 0x00737940 ff7 StartMidi */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartMidi(void *directory, int window)
{
    int theArchiveText[32];
    int fontLine[32];
    u32 thisFontMemory;
    int soundFontPath[32];
    u16 deviceCaps[4];
    int deviceName[11];
    int typeName[16];
    int logLine[64];

    midiLogOn = 1;
    LogText("INITIALIZING MIDI...\n");
    SetMidiDataDirectory(directory);
    musicPieceOneAsked = 0;
    if (midiReady) {
        if (midiLogOn) {
            LogText(midiAgainText);
        }
        return 1;
    }
    if (!ReadMidiDeviceNumber((int)&midiDevice)) {
        if (midiLogOn) {
            LogText("no registry entry... selecting MIDI_MAPPER\n");
        }
        midiDevice = -1;
    }
    if (ReadMidiOptions((int)&midiOptions)) {
        midiUsesVolumeCurve = midiOptions & 1;
    }
    CheckMultimediaResult(midiOutGetDevCapsA(midiDevice, (int)deviceCaps, 52), "C:\\lib\\src\\sound\\midi1.cpp", 180);
    if (midiLogOn) {
        sprintf((int)logLine, (int)"selecting device %d:%s, mid=%d, pid=%d,\n", midiDevice, (int)deviceName, deviceCaps[0], deviceCaps[1]);
        LogText((char *)logLine);
    }
    midiMakerIs125 = deviceCaps[0] == 125;
    if (deviceCaps[0] == 2) {
        strcpy((char *)soundFontPath, (const char *)directory);
        thisFontMemory = TakeSoundFontDevice(midiDevice);
        if (thisFontMemory) {
            midiUsesSoundFonts = 1;
            midiSoundFontMemory = thisFontMemory;
            midiSpecialFontLoaded = 0;
            if (thisFontMemory >= 0x400000) {
                strcat((char *)soundFontPath, (const char *)"\\sf2\\ff7.sf2");
                strcpy(midiSoundFontPath, (const char *)soundFontPath);
            } else if (thisFontMemory >= 0x200000) {
                strcat((char *)soundFontPath, (const char *)"\\sf2\\ff7m.sf2");
                strcpy(midiSoundFontPath, (const char *)soundFontPath);
            } else if (thisFontMemory >= 0x80000) {
                strcat((char *)soundFontPath, (const char *)"\\sf2\\ff7s.sf2");
                strcpy(midiSoundFontPath, (const char *)soundFontPath);
            } else {
                goto takeArchivePath;
            }
            if (LoadGameSoundFont((int)soundFontPath) && midiLogOn) {
                sprintf((int)fontLine, (int)"total sound memory: %d MB (%d bytes)\n", thisFontMemory >> 20, thisFontMemory);
                LogText((char *)fontLine);
                sprintf((int)fontLine, (int)"loading soundfont %s\n", (int)soundFontPath);
                LogText((char *)fontLine);
            }
        }
    }
takeArchivePath:
    if (&midiDataDirectory) {
        strcpy(midiArchivePath, (const char *)&midiDataDirectory);
    }
    midiDataType = 0;
    if (ReadMidiDataType((int)typeName)) {
        if (!strcmp((const char *)typeName, (const char *)"GENERAL_MIDI")) {
            midiDataType = 0;
        } else if (!strcmp((const char *)typeName, (const char *)"SOUNDFONT_MIDI")) {
            midiDataType = 1;
        } else if (!strcmp((const char *)typeName, (const char *)"YAMAHA_XG")) {
            midiDataType = 2;
        } else if (!strcmp((const char *)typeName, (const char *)"YAMAHA_GM")) {
            midiDataType = 3;
        }
    }
    switch (midiDataType) {
    case 1:
        strcat(midiArchivePath, (const char *)"\\awe.lgp");
        break;
    case 0:
        if (!strcmp((const char *)deviceName, (const char *)"YAMAHA SXG70 Driver")) {
            midiDataType = 3;
            strcat(midiArchivePath, (const char *)"\\ygm.lgp");
        } else {
            strcat(midiArchivePath, (const char *)"\\midi.lgp");
            SendGeneralMidiReset();
        }
        break;
    case 3:
        strcat(midiArchivePath, (const char *)"\\ygm.lgp");
        break;
    case 2:
        strcat(midiArchivePath, (const char *)"\\xg.lgp");
    }
    switch (midiDataType) {
    case 0:
        LogText("midi data type: GENERAL MIDI\n");
        break;
    case 1:
        LogText("midi data type: AWE SOUNDFONT MIDI\n");
        break;
    case 2:
        LogText("midi data type: YAMAHA XG MIDI\n");
        break;
    case 3:
        LogText("midi data type: YAMAHA GM\n");
    }
    if (midiLogOn) {
        sprintf((int)theArchiveText, (int)"using midi data file: %s\n", (int)midiArchivePath);
        LogText((char *)theArchiveText);
    }
    if (!OpenArchive(midiArchivePath, 11)) {
        sprintf((int)logLine, (int)"Failed to load: %s\n", (int)midiArchivePath);
        LogText((char *)logLine);
        return 0;
    }
    InitializeCriticalSection((int)midiLock);
    midiTargetVolume = 127;
    midiVolume = midiTargetVolume;
    midiMasterVolume = 100;
    midiTempo = 64;
    midiCrossFadeOn = 0;
    midiStopsAfterFade = 0;
    midiFadeOn = 0;
    midiBroken = 0;
    midiFreeBufferCount = 6;
    midiStreamClosing = 0;
    if (OpenMidiStream()) {
        midiOutGetVolume(midiStream, (int)&midiDeviceVolume);
        if (!midiDeviceVolume) {
            midiDeviceVolume = -1;
        }
        midiVolumeSupported = CheckMultimediaResult(midiOutSetVolume(midiStream, midiDeviceVolume), "C:\\lib\\src\\sound\\midi1.cpp", 356);
        sprintf((int)logLine, (int)"midiOutGetVolume returned: %x\n", midiDeviceVolume);
        LogText((char *)logLine);
        if (!midiVolumeSupported) {
            LogText("Volume control unsupported\n");
        }
        midiDeviceVolume &= 0xffff;
        midiReady = 1;
        CloseMidiStream();
        midiStream = 0;
        midiState = 0;
        if (midiLogOn) {
            LogText("MIDI INITIALIZED\n");
        }
    } else if (midiLogOn) {
        LogText("MIDI INIT FAILED - SADNESS :(\n");
    }
    return midiReady;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Stops the music and closes MIDI.
 * HOW: Opens the stream once more to give the device its old volume on both sides, frees the
 *      file, gives the sound font device back and closes the archive.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073811F ff7 ShutDownMidi */
void ShutDownMidi(void)
{
    if (!midiReady) {
        return;
    }
    StopMidi();
    LogText("resetting MIDI driver volume");
    OpenMidiStream();
    midiDeviceVolume |= midiDeviceVolume << 16;
    SetMidiDeviceVolume(midiDeviceVolume);
    CloseMidiStream();
    LogText(midiVolumeResetOkText);
    if (midiFileData) {
        FreeMemory((int)midiFileData, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
        midiFileData = 0;
    }
    if (midiUsesSoundFonts) {
        GiveBackSoundFontDevice();
    }
    DeleteCriticalSection((int)midiLock);
    CloseArchive(11);
    midiReady = 0;
}

/* WHAT IT DOES: Sets the directory of the MIDI archives and sound fonts.
 * HOW: Copies the path, or makes it empty for 0.
 * Entry: the path, or 0.
 * Exit: nothing. */
/* @implements 0x007381D8 ff7 SetMidiDataDirectory */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetMidiDataDirectory(void *directory)
{
    if (directory) {
        strcpy((char *)&midiDataDirectory, (const char *)directory);
    } else {
        midiDataDirectory = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Plays a piece of music as MIDI.
 * HOW: Leaves at once if MIDI is off, or if the piece is already playing. Piece 1 is played as
 *      2. With sound fonts and at least 2 MB for them, the one for piece 81 is loaded, and the
 *      usual one again for any other piece. The running music is stopped, the file is read and
 *      started.
 * Entry: number of the piece, two values that are not used.
 * Exit: the piece plays, or a message says why not. */
/* @implements 0x00738215 ff7 PlayMidiSong */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void PlayMidiSong(int pieceNumber, int value1, int value2)
{
    int usualFontText[32];
    int fontLine[32];
    int soundFontPath[32];
    int logText[32];

    if (!midiReady || midiBroken) {
        return;
    }
    sprintf((int)logText, (int)"MIDI play: %d\n", pieceNumber);
    LogText((char *)logText);
    if (pieceNumber == 1) {
        pieceNumber = 2;
    }
    if (midiPiece == pieceNumber && midiState == 1) {
        LogText("song is already playing...\n");
    } else {
        if (midiUsesSoundFonts && midiSoundFontMemory >= 0x200000) {
            if (pieceNumber == 81) {
                strcpy((char *)soundFontPath, (const char *)&midiDataDirectory);
                strcat((char *)soundFontPath, (const char *)"\\sf2\\lb2.sf2");
                if (midiLogOn) {
                    sprintf((int)fontLine, (int)"loading soundfont %s\n", (int)soundFontPath);
                    LogText((char *)fontLine);
                }
                if (LoadGameSoundFont((int)soundFontPath)) {
                    midiSpecialFontLoaded = 1;
                } else if (midiLogOn) {
                    LogText("error loading lb2.sf2");
                }
            } else if (midiSpecialFontLoaded) {
                if (midiLogOn) {
                    sprintf((int)usualFontText, (int)"loading soundfont %s\n", (int)midiSoundFontPath);
                    LogText((char *)usualFontText);
                }
                if (LoadGameSoundFont((int)midiSoundFontPath)) {
                    midiSpecialFontLoaded = 0;
                }
            }
        }
        StopMidiStream();
        CloseMidiStream();
        if (midiFileData) {
            FreeMemory((int)midiFileData, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
            midiFileData = 0;
        }
        if (LoadMidiFile(pieceNumber)) {
            if (StartMidiPlayback()) {
                midiPiece = pieceNumber;
                LogText("MIDI is playing SUCCESSFULLY!!!\n");
                return;
            } else {
                LogText("MIDI ERROR - playback aborted\n");
                FreeMemory((int)midiFileData, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
                midiFileData = 0;
            }
        } else {
            LogText("ERROR reading MIDI data\n");
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the MIDI file of a piece from the archive.
 * HOW: Takes the name from the table of music names. Piece 81 has a version of its own for the
 *      special sound font. The old file is freed first. A file above 85,000 bytes is cut off
 *      there with a message.
 * Entry: number of the piece.
 * Exit: returns 1 if the file is in memory, else 0. */
/* @implements 0x00738476 ff7 LoadMidiFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadMidiFile(int pieceNumber)
{
    int isLoaded;
    int specialNameStart;
    int specialNameEnd;
    void *thisArchiveFile;
    int pieceName;
    int fileNameRoom[64];
    int logText[32];

    isLoaded = 0;
    specialNameStart = aweSongName;
    specialNameEnd = aweSongNameEnd;
    pieceName = GetMusicFileName(pieceNumber);
    if (!strcmp((const char *)pieceName, (const char *)"LB2") && (midiUsesSoundFonts && midiSpecialFontLoaded == 1)) {
        pieceName = (int)&specialNameStart;
    }
    strcpy((char *)fileNameRoom, (const char *)pieceName);
    strcat((char *)fileNameRoom, (const char *)".mid");
    if (midiLogOn) {
        sprintf((int)logText, (int)"reading midi file: %s\n", (int)fileNameRoom);
        LogText((char *)logText);
    }
    if (midiFileData) {
        FreeMemory((int)midiFileData, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
        midiFileData = 0;
    }
    thisArchiveFile = (void *)FindArchiveFile((char *)fileNameRoom, 11);
    if (thisArchiveFile) {
        midiFileSize = GetArchiveFileSize(thisArchiveFile, 11);
        if (midiFileSize > 0x14c00) {
            LogText("MIDI LGP ERROR: file size exceeds maxmimum MIDI file size\n");
            midiFileSize = 0x14c00;
        }
        midiFileData = AllocateMemory(midiFileSize, "C:\\lib\\src\\sound\\midi1.cpp", 581);
        if (midiFileData) {
            if (ReadArchiveFile(thisArchiveFile, 11, (int)midiFileData, midiFileSize)) {
                isLoaded = 1;
                midiFilePlace = midiFileData;
            } else {
                FreeMemory((int)midiFileData, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
                midiFileData = 0;
            }
        }
    }
    return isLoaded;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Takes a number of bytes from the MIDI file.
 * HOW: Moves the read place on. The end of the file is not tested.
 * Entry: the number of bytes.
 * Exit: returns the address of the first one. */
/* @implements 0x00738677 ff7 TakeMidiFileBytes */
MemoryBlock *TakeMidiFileBytes(int byteCount)
{
    MemoryBlock *start;

    start = midiFilePlace;
    *(int *)&midiFilePlace += byteCount;
    return start;
}

/* WHAT IT DOES: Takes the MIDI file apart and starts to play it.
 * HOW: Reads the head of the file and turns its numbers round, for the file has the high byte
 *      first. For each track it keeps start, size and the time of the first event; a chunk that
 *      is no track ends the list. Then the stream is opened, its volume and time division are
 *      set, two buffers reset the volume and the pitch wheel of all channels, and up to four
 *      more are filled with events and sent. If a piece waited for a cross fade the volume now
 *      comes up. Some of the ways out on an error leave the stream open.
 * Entry: nothing.
 * Exit: returns 1 if the piece plays, else 0. */
/* @implements 0x00738699 ff7 StartMidiPlayback */
int StartMidiPlayback(void)
{
    int ownStreamVolume;
    int logTextHere[32];
    int recordSizeNow;
    int timeDivision;
    int bufferNumber;
    MidiChunkHeader *chunk;
    int i;
    PsxShortVector *headValues;

    midiLastEventTime = 0;
    midiNextEventTime = 0;
    midiFilePlace = midiFileData;
    midiBufferInHand = 0;
    midiFillingOver = 0;
    midiLoopStartSeen = 0;
    midiLoopSpare = 0;
    midiLoopStartTime = 0;
    midiLoopEndTime = 0;
    chunk = (MidiChunkHeader *)TakeMidiFileBytes(8);
    if (chunk->chunkId != 0x6468544d) {
        return 0;
    }
    headValues = (PsxShortVector *)TakeMidiFileBytes(6);
    midiFileFormat = *(u16 *)&headValues->x >> 8 | *(u16 *)&headValues->x * 256 & 0xff00;
    midiTrackCount = *(u16 *)&headValues->y >> 8 | *(u16 *)&headValues->y * 256 & 0xff00;
    midiTimeDivision = *(u16 *)&headValues->z >> 8 | *(u16 *)&headValues->z * 256 & 0xff00;
    for (i = 0; i < midiTrackCount; i++) {
        chunk = (MidiChunkHeader *)TakeMidiFileBytes(8);
        if (chunk->chunkId != 0x6b72544d) {
            midiTrackCount = i;
            break;
        }
        midiTracks[i].trackSize = chunk->chunkSize >> 24 | chunk->chunkSize >> 8 & 0xff00 | chunk->chunkSize * 256 & 0xff0000 | chunk->chunkSize << 24 & ~0xffffff;
        midiTracks[i].trackStart = (int)TakeMidiFileBytes(midiTracks[i].trackSize);
        midiTracks[i].readPlace = (PathBuffer *)midiTracks[i].trackStart;
        midiTracks[i].lastStatus = 0;
        midiTracks[i].trackNumber = i;
        midiTracks[i].hasEnded = 0;
        midiTracks[i].nextEventTime = ReadMidiVariableNumber(&midiTracks[i]);
    }
    PickNextMidiTrack();
    if (OpenMidiStream()) {
        sprintf((int)logTextHere, (int)"current volume: %d\n", midiVolume);
        LogText((char *)logTextHere);
        if (midiVolumeSupported && (ownStreamVolume = (u32)(midiVolume * midiMasterVolume) / 100, ownStreamVolume = midiUsesVolumeCurve ? midiVolumeCurve[ownStreamVolume] : (u32)(ownStreamVolume * 0xffff) / 127, ownStreamVolume |= ownStreamVolume << 16, !SetMidiDeviceVolume(ownStreamVolume))) {
            CloseMidiStream();
            return 0;
        }
        recordSizeNow = 8;
        timeDivision = midiTimeDivision;
        if (!CheckMultimediaResult(midiStreamProperty(midiStream, (int)&recordSizeNow, -0x7fffffff), "C:\\lib\\src\\sound\\midi1.cpp", 682)) {
            CloseMidiStream();
            return 0;
        }
        bufferNumber = 0;
        midiBufferNumbers[bufferNumber].bufferNumber = bufferNumber;
        if (SendMidiVolumeReset(&midiStream, (MidiBuffer *)(bufferNumber * 0x448 + (int)midiBuffers))) {
            bufferNumber++;
            midiFreeBufferCount--;
        } else {
            midiFreeBufferCount = 6;
            return 0;
        }
        midiBufferNumbers[bufferNumber].bufferNumber = bufferNumber;
        if (SendMidiPitchReset(&midiStream, (MidiBuffer *)(bufferNumber * 0x448 + (int)midiBuffers))) {
            bufferNumber++;
            midiFreeBufferCount--;
        } else {
            ReleaseMidiBuffers(bufferNumber);
            return 0;
        }
        for (i = bufferNumber; i < 6; i++) {
            midiBufferNumbers[i].bufferNumber = i;
            if (FillMidiBuffer((MidiBuffer *)(i * 0x448 + (int)midiBuffers))) {
                if (SendMidiBuffer((MidiBuffer *)(i * 0x448 + (int)midiBuffers))) {
                    midiFreeBufferCount--;
                } else {
                    StopMidi();
                    return 0;
                }
            } else {
                break;
            }
        }
        if (midiCrossFadeOn) {
            midiCrossFadeOn = 0;
            FadeMidiVolumeTo(127, midiCrossFadeTime);
        }
        midiState = 1;
        if (!CheckMultimediaResult(midiStreamRestart(midiStream), "C:\\lib\\src\\sound\\midi1.cpp", 743)) {
            ReleaseMidiBuffers(bufferNumber);
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Sends a buffer of events to the MIDI stream.
 * HOW: Fills in the system's header, which stands at the start of the buffer, and sends it. If
 *      sending fails it tries once more from the start. A second failure is not reported.
 * Entry: the buffer.
 * Exit: returns 0 only if the header is refused at the first try, else 1. */
/* @implements 0x00738B90 ff7 SendMidiBuffer */
int SendMidiBuffer(MidiBuffer *buffer)
{
    MidiBuffer *retryHeader;
    MidiBuffer *curHeader;

    curHeader = buffer;
    curHeader->dataAddress = (int)buffer + 64;
    curHeader->dataSize = 0x400;
    curHeader->usedSize = buffer->filledSize;
    curHeader->headerFlags = 0;
    curHeader->ownBuffer = (int)buffer;
    if (!midiOutPrepareHeader(midiStream, (int)curHeader, 64)) {
        if (midiStreamOut(midiStream, (int)curHeader, 64)) {
            midiOutUnprepareHeader(midiStream, (int)curHeader, 64);
            retryHeader = buffer;
            retryHeader->dataAddress = (int)buffer + 64;
            retryHeader->dataSize = 0x400;
            retryHeader->usedSize = buffer->filledSize;
            retryHeader->headerFlags = 0;
            retryHeader->ownBuffer = (int)buffer;
            if (!midiOutPrepareHeader(midiStream, (int)retryHeader, 64) && midiStreamOut(midiStream, (int)retryHeader, 64)) {
                midiOutUnprepareHeader(midiStream, (int)retryHeader, 64);
            }
        }
    } else {
        midiOutUnprepareHeader(midiStream, (int)curHeader, 64);
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Finds the track whose event comes next.
 * HOW: Looks through all tracks that have not ended for the lowest event time.
 * Entry: nothing.
 * Exit: returns 1 if there is one, 0 if all have ended. The track and its time are kept. */
/* @implements 0x00738CB9 ff7 PickNextMidiTrack */
int PickNextMidiTrack(void)
{
    int isFound;
    u32 lowestTime;
    int ownI;
    int nextTrack;

    nextTrack = 0;
    lowestTime = -1;
    isFound = 0;
    for (ownI = 0; ownI < midiTrackCount; ownI++) {
        if (midiTracks[ownI].hasEnded) {
            continue;
        }
        if (midiTracks[ownI].nextEventTime < lowestTime) {
            nextTrack = ownI;
            midiNextEventTime = midiTracks[nextTrack].nextEventTime;
            midiNextTrack = nextTrack;
            isFound = 1;
            lowestTime = midiTracks[ownI].nextEventTime;
        }
    }
    return isFound;
}

/* WHAT IT DOES: Reads a number of variable length from a track.
 * HOW: Each byte holds seven bits, the high ones first; the highest bit says that another byte
 *      follows.
 * Entry: the track.
 * Exit: returns the number; the read place is moved on. */
/* @implements 0x00738D56 ff7 ReadMidiVariableNumber */
int ReadMidiVariableNumber(MidiTrack *track)
{
    u8 nextByte;
    int number;

    number = 0;
    do {
        nextByte = track->readPlace->firstByte;
        (*(int *)((char *)track + 8))++;
        number = number * 128 | nextByte & 0x7f;
    } while (nextByte & 0x80);
    return number;
}

/* WHAT IT DOES: Changes from the running music to another piece.
 * HOW: Piece 0 fades out or stops. Pieces 1 and 2 are the same music, and the one that is
 *      running stays. The same piece again only gets its volume back. Otherwise the old piece
 *      is faded down first and the new one waits, or, if nothing is running, the new one starts
 *      at a low volume and comes up. On a device whose volume cannot be set the music changes
 *      at once.
 * Entry: number of the piece, time of the change in 60ths of a second.
 * Exit: the change is under way. */
/* @implements 0x00738DAE ff7 CrossFadeMidi */
void CrossFadeMidi(int pieceNumber, int fadeTime)
{
    int logText[32];

    if (!midiReady || midiBroken) {
        return;
    }
    sprintf((int)logText, (int)"MIDI cross fade: %d, time: %d\n", pieceNumber, fadeTime);
    LogText((char *)logText);
    midiCrossFadeOn = 0;
    midiStopsAfterFade = 0;
    if (!pieceNumber) {
        if (!midiVolumeSupported) {
            StopMidi();
            return;
        } else {
            midiStopsAfterFade = 1;
            FadeMidiVolumeTo(0, fadeTime);
        }
    } else {
        switch (pieceNumber) {
        case 1:
            pieceNumber = midiPiece == 2 ? 2 : 1;
            break;
        case 2:
            pieceNumber = midiPiece != 1 ? 2 : 1;
        }
        if (!midiVolumeSupported) {
            PlayMidiSong(pieceNumber, 0, 0);
        } else if (midiPiece == pieceNumber && midiState == 1) {
            midiCrossFadeTime = fadeTime;
            FadeMidiVolumeTo(127, midiCrossFadeTime);
        } else {
            if (IsMidiPlaying()) {
                midiCrossFadeOn = 1;
                midiCrossFadeTime = fadeTime / 2;
                midiWaitingPiece = pieceNumber;
                FadeMidiVolumeTo(15, midiCrossFadeTime);
            } else {
                midiCrossFadeTime = fadeTime;
                midiVolume = 15;
                FadeMidiVolumeTo(127, midiCrossFadeTime);
                PlayMidiSong(pieceNumber, 0, 0);
            }
        }
    }
}

/* WHAT IT DOES: Pauses the MIDI music.
 * HOW: Pauses the stream and sets the state to paused.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00738F3B ff7 PauseMidi */
void PauseMidi(void)
{
    if (!midiReady || midiBroken) {
        return;
    }
    LogText("MIDI pause\n");
    if (midiStream) {
        CheckMultimediaResult(midiStreamPause(midiStream), "C:\\lib\\src\\sound\\midi1.cpp", 924);
        midiState = 2;
    }
}

/* WHAT IT DOES: Lets paused MIDI music go on.
 * HOW: Starts the stream again and sets the state to playing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00738F93 ff7 ResumeMidi */
void ResumeMidi(void)
{
    if (!midiReady || midiBroken) {
        return;
    }
    LogText("MIDI resume\n");
    if (midiStream) {
        CheckMultimediaResult(midiStreamRestart(midiStream), "C:\\lib\\src\\sound\\midi1.cpp", 938);
        midiState = 1;
    }
}

/* WHAT IT DOES: Stops the MIDI music.
 * HOW: Drops a piece that waits for a cross fade, stops and closes the stream, frees the file
 *      and sets the volume back to full for the next piece.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00738FEB ff7 StopMidi */
void StopMidi(void)
{
    if (!midiReady || midiBroken) {
        return;
    }
    LogText("MIDI stop");
    midiCrossFadeOn = 0;
    StopMidiStream();
    CloseMidiStream();
    if (midiFileData) {
        FreeMemory((int)midiFileData, "C:\\lib\\src\\sound\\midi1.cpp", 0x49b);
        midiFileData = 0;
    }
    LogText(midiStopOkText);
    midiTargetVolume = 127;
    midiVolume = midiTargetVolume;
}

/* WHAT IT DOES: Tells whether MIDI music is running.
 * HOW: The states 1 and 3 count as playing; a paused piece does not.
 * Entry: nothing.
 * Exit: returns 1 or 0. */
/* @implements 0x00739073 ff7 IsMidiPlaying */
int IsMidiPlaying(void)
{
    switch (midiState) {
    case 1:
    case 3:
        return 1;
        break;
    default:
        return 0;
    }
}

/* WHAT IT DOES: Sets the player's music volume for MIDI.
 * HOW: Holds it to 100 and sets the present volume again, so that it is heard at once.
 * Entry: the volume, 0 to 100.
 * Exit: nothing. */
/* @implements 0x0073909A ff7 SetMidiMasterVolume */
void SetMidiMasterVolume(u32 masterVolume)
{
    int logText[32];

    if (!midiReady) {
    } else {
        if (masterVolume > 100) {
            masterVolume = 100;
        }
        sprintf((int)logText, (int)"MIDI set master volume: %d\n", masterVolume);
        LogText((char *)logText);
        midiMasterVolume = masterVolume;
        SetMidiVolume(midiVolume);
    }
}

/* WHAT IT DOES: Sets the volume of the MIDI music at once.
 * HOW: Holds it to 127 and scales it by the player's volume. The result becomes the device's
 *      volume by the table or by a straight line, the same for left and right.
 * Entry: the volume, 0 to 127.
 * Exit: nothing. */
/* @implements 0x007390F7 ff7 SetMidiVolume */
void SetMidiVolume(u32 volumeArg)
{
    int logText[32];
    int deviceVolume;

    if (!midiReady || (!midiVolumeSupported || midiBroken)) {
    } else {
        sprintf((int)logText, (int)"MIDI set volume: %d\n", volumeArg);
        LogText((char *)logText);
        if (volumeArg > 127) {
            volumeArg = 127;
        }
        midiTargetVolume = volumeArg;
        midiVolume = midiTargetVolume;
        deviceVolume = (u32)(midiVolume * midiMasterVolume) / 100;
        sprintf((int)logText, (int)midiVolumeText, midiMasterVolume, volumeArg, deviceVolume);
        LogText((char *)logText);
        deviceVolume = midiUsesVolumeCurve ? midiVolumeCurve[deviceVolume] : (u32)(deviceVolume * 0xffff) / 127;
        deviceVolume |= deviceVolume << 16;
        SetMidiDeviceVolume(deviceVolume);
    }
}

/* WHAT IT DOES: Changes the music's volume over a time.
 * HOW: With no time the volume is set at once, or the music stopped if it is 0. Otherwise the
 *      change for each second is worked out from the time, which is in 60ths of a second. A
 *      time below 10 is too short to fade and sets the volume directly.
 * Entry: the new volume, 0 to 127, and the time.
 * Exit: the fade is under way. */
/* @implements 0x0073920C ff7 FadeMidiVolumeTo */
void FadeMidiVolumeTo(u32 volumeArg, int fadeTime)
{
    int logText[32];

    if (!midiReady || midiBroken) {
        return;
    }
    if (!fadeTime) {
        if (!volumeArg) {
            StopMidi();
            return;
        } else {
            SetMidiVolume(volumeArg);
        }
    } else {
        if (volumeArg > 127) {
            volumeArg = 127;
        }
        sprintf((int)logText, (int)"MIDI set volume trans: %d->%d; step=%d\n", midiVolume, volumeArg, fadeTime);
        LogText((char *)logText);
        midiTargetVolume = volumeArg;
        if (fadeTime >= 10) {
            midiFadeStep = (int)((float)(midiTargetVolume - midiVolume) / ((float)fadeTime / 60.0));
        } else {
            SetMidiVolume(volumeArg);
            if (!volumeArg) {
                StopMidi();
            }
        }
        midiFadeUpdateTime = timeGetTime();
        midiFadeOn = 1;
        UpdateMidiFade();
    }
}

/* WHAT IT DOES: Fades the music from one volume to another.
 * HOW: Sets the first volume at once and starts the fade to the second.
 * Entry: the time in 60ths of a second, the first and the last volume, 0 to 127.
 * Exit: nothing. */
/* @implements 0x007392FD ff7 FadeMidiVolumeBetween */
void FadeMidiVolumeBetween(int fadeTime, u32 firstVolume, u32 lastVolume)
{
    int logText[32];

    if (!midiReady || midiBroken) {
    } else {
        sprintf((int)logText, (int)"MIDI fade volume: %d->%d, step=%d\n", firstVolume, lastVolume, fadeTime);
        LogText((char *)logText);
        if (firstVolume > 127) {
            firstVolume = 127;
        }
        if (lastVolume > 127) {
            lastVolume = 127;
        }
        SetMidiVolume(firstVolume);
        FadeMidiVolumeTo(lastVolume, fadeTime);
    }
}

/* WHAT IT DOES: Changes the speed of the MIDI music.
 * HOW: Works out a factor for the length of a quarter note: 0 leaves it as the piece says, -128
 *      doubles it (half the speed), 127 halves it (twice the speed).
 * Entry: the change of speed, -128 to 127.
 * Exit: nothing. */
/* @implements 0x0073937D ff7 SetMidiTempo */
void SetMidiTempo(s8 speedChange)
{
    double thisLengthFactor;
    int quarterLength;
    double change;

    if (!midiReady || midiBroken) {
        return;
    }
    change = (float)speedChange;
    thisLengthFactor = change < 0.0 ? change / -128.0 + 1.0 : 1.0 - 0.5 * change / 127.0;
    quarterLength = (int)((float)midiTempo * thisLengthFactor);
    LogText("MIDI set tempo");
    if (SetMidiStreamTempo(quarterLength)) {
        LogText(midiTempoOkText);
    } else {
        LogText(" - FAILED\n");
    }
}

/* WHAT IT DOES: Is meant to change the speed of the music over a time.
 * HOW: Writes to the log that this is not done yet and sets the speed at once from the first
 *      value. For the sound commands that slide something this value is the time, so the speed
 *      is wrong.
 * Entry: the first and the second value of the command.
 * Exit: nothing. */
/* @implements 0x0073943A ff7 SlideMidiTempo */
void SlideMidiTempo(u8 firstValue, int secondValue)
{
    if (!midiReady || midiBroken) {
    } else {
        LogText("MIDI set tempo trans - NOT IMPLEMENTED\n");
        SetMidiTempo(firstValue);
    }
}

/* WHAT IT DOES: Is meant to change the speed of the music from one value to another.
 * HOW: Writes to the log that this is not done yet and sets the last speed at once.
 * Entry: the time, the first and the last speed.
 * Exit: nothing. */
/* @implements 0x0073946C ff7 FadeMidiTempo */
void FadeMidiTempo(int fadeTime, u8 firstSpeed, u8 lastSpeed)
{
    if (!midiReady || midiBroken) {
    } else {
        LogText("MIDI fade tempo - NOT IMPLEMENTED\n");
        SetMidiTempo(lastSpeed);
    }
}

/* WHAT IT DOES: Is meant to set the pitch of the MIDI music.
 * HOW: Only writes to the log that this is not done yet. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073949E ff7 SetMidiPitch */
void SetMidiPitch(void)
{
    LogText("MIDI set pitch - NOT IMPLEMENTED\n");
}

/* WHAT IT DOES: Is meant to move the pitch of the MIDI music over a time.
 * HOW: Only writes to the log that this is not done yet. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007394B0 ff7 SlideMidiPitch */
void SlideMidiPitch(void)
{
    LogText("MIDI set pitch trans - NOT IMPLEMENTED\n");
}

/* WHAT IT DOES: Is meant to change the pitch of the MIDI music from one value to another.
 * HOW: Only writes to the log that this is not done yet. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007394C2 ff7 FadeMidiPitch */
void FadeMidiPitch(void)
{
    LogText("MIDI fade pitch - NOT IMPLEMENTED\n");
}

/* WHAT IT DOES: Is meant to set the left to right place of the MIDI music.
 * HOW: Only writes to the log that this is not done yet. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007394D4 ff7 SetMidiPan */
void SetMidiPan(void)
{
    LogText("MIDI set pan - NOT IMPLEMENTED\n");
}

/* WHAT IT DOES: Is meant to move the left to right place of the MIDI music over a time.
 * HOW: Only writes to the log that this is not done yet. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007394E6 ff7 SlideMidiPan */
void SlideMidiPan(void)
{
    LogText("MIDI set pan trans - NOT IMPLEMENTED\n");
}

/* WHAT IT DOES: Is meant to change the left to right place of the MIDI music from one value to
 *      another.
 * HOW: Only writes to the log that this is not done yet. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007394F8 ff7 FadeMidiPan */
void FadeMidiPan(void)
{
    LogText("MIDI fade pan - NOT IMPLEMENTED\n");
}

/* WHAT IT DOES: Fills a buffer with the next events of the piece.
 * HOW: Takes event after event from the track that is next until 824 of the 1,024 bytes are
 *      used. When all tracks have ended no more buffers are filled.
 * Entry: the buffer.
 * Exit: returns 1 if at least one event was written, else 0. */
/* @implements 0x0073950A ff7 FillMidiBuffer */
int FillMidiBuffer(MidiBuffer *buffer)
{
    int hasEvents;

    hasEvents = 0;
    buffer->filledSize = 0;
    if (midiFillingOver) {
        return hasEvents;
    }
    while (buffer->filledSize < 824) {
        if (ReadMidiTrackEvent(buffer)) {
            hasEvents = 1;
        }
        if (!PickNextMidiTrack()) {
            midiFillingOver = 1;
            break;
        }
    }
    return hasEvents;
}

/* WHAT IT DOES: Reads the next event of a MIDI track into the output buffer.
 * HOW: Reads the event byte, or uses the last one again if the next byte is data. A long
 *      message is copied up to its end mark and filled up to 4 bytes. Of the events about the
 *      file itself, end of track, tempo and the marker texts are used: loopStart keeps the
 *      place of all tracks, loopEnd goes back to it. Any other event is packed into one word,
 *      but channel pressure is read and dropped. Last, the time to the next event is read. The
 *      original has two switches with arms that do nothing: one for event 2, and one for
 *      channel events whose values cannot be told from the code, so two of them stand in.
 * Entry: the output buffer.
 * Exit: returns 1 if an event was written, else 0. */
/* @implements 0x00739574 ff7 ReadMidiTrackEvent */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ReadMidiTrackEvent(MidiBuffer *buffer)
{
    int iHere;
    u8 thisMarkerText[64];
    int *lengthPlace;
    u32 j;
    int curMessageLength;
    int myEventSize;
    int eventTime;
    int streamNumber;
    int eventWordVar;
    int notUsed;
    u8 *oneWriteByte;
    int isWritten;
    u8 eventBytes[8];
    u8 eventByte;
    MidiTrack *midiTrack;
    int *wordsHeld;

    isWritten = 0;
    midiTrack = &midiTracks[midiNextTrack];
    if (midiTrack->hasEnded) {
        return 0;
    }
    eventByte = midiTrack->readPlace->firstByte;
    (*(int *)((char *)midiTrack + 8))++;
    if (eventByte < 128) {
        if (!midiTrack->lastStatus) {
            return 0;
        }
        eventByte = midiTrack->lastStatus;
        (*(int *)((char *)midiTrack + 8))--;
    }
    midiTrack->lastStatus = eventByte;
    wordsHeld = (int *)((int)buffer + buffer->filledSize + 64);
    if (eventByte == 240) {
        *(int *)((char *)eventBytes + 4) = ReadMidiVariableNumber(midiTrack);
        *wordsHeld = (int)midiTrack->nextEventTime - midiLastEventTime;
        wordsHeld++;
        *wordsHeld = 0;
        wordsHeld++;
        lengthPlace = wordsHeld;
        *wordsHeld = *(int *)((char *)eventBytes + 4) & 0xffffff | ~0x7fffffff;
        wordsHeld++;
        oneWriteByte = (u8 *)wordsHeld;
        *oneWriteByte = eventByte;
        oneWriteByte++;
        for (j = 0; j < *(int *)((char *)eventBytes + 4); j++) {
            if ((*oneWriteByte++ = *(*(u8 **)&midiTrack->readPlace)++) == 247) {
                break;
            }
        }
        curMessageLength = *(int *)((char *)eventBytes + 4) + 1;
        while (curMessageLength % 4) {
            *oneWriteByte = 0;
            oneWriteByte++;
            curMessageLength++;
        }
        *lengthPlace = curMessageLength & 0xffffff | ~0x7fffffff;
        buffer->filledSize = buffer->filledSize + curMessageLength + 12;
        midiLastEventTime = midiTrack->nextEventTime;
        midiTrack->nextEventTime += ReadMidiVariableNumber(midiTrack);
        return 1;
    }
    if (eventByte == 255) {
        eventBytes[0] = eventByte;
        eventBytes[1] = midiTrack->readPlace->firstByte;
        (*(int *)((char *)midiTrack + 8))++;
        *(int *)((char *)eventBytes + 4) = ReadMidiVariableNumber(midiTrack);
        eventByte = eventBytes[1];
        switch (eventByte) {
        case 47:
            midiTrack->hasEnded = 1;
            *(int *)((char *)midiTrack + 8) += *(int *)((char *)eventBytes + 4);
            return 0;
        case 81:
            midiTempo = midiTrack->readPlace->firstByte << 16 | midiTrack->readPlace->secondByte * 256 | midiTrack->readPlace->thirdByte;
            eventWordVar = midiTempo;
            eventWordVar |= 0x1000000;
            myEventSize = 12;
            isWritten = 1;
            break;
        case 6:
            strncpy((int)thisMarkerText, (int)midiTrack->readPlace, *(int *)((char *)eventBytes + 4));
            thisMarkerText[*(int *)((char *)eventBytes + 4)] = 0;
            if (!strncmp((int)thisMarkerText, (int)"loopEnd", 7)) {
                midiLoopEndTime = midiTrack->nextEventTime;
                JumpToMidiLoopStart(buffer);
                return 0;
            }
            if (!strcmp((const char *)thisMarkerText, (const char *)"loopStart")) {
                midiLoopStartSeen = 1;
                midiLoopStartTime = midiTrack->nextEventTime;
                *(int *)((char *)midiTrack + 8) += *(int *)((char *)eventBytes + 4);
                midiTrack->nextEventTime += ReadMidiVariableNumber(midiTrack);
                for (iHere = 0; iHere < midiTrackCount; iHere++) {
                    memcpy((void *)(iHere * 28 + (int)midiLoopTracks), (const void *)(iHere * 28 + (int)&midiTracks[0].trackSize), 28);
                }
                return 0;
            }
            break;
        case 2:
            break;
        }
        *(int *)((char *)midiTrack + 8) += *(int *)((char *)eventBytes + 4);
    } else {
        eventBytes[0] = eventByte;
        midiTrack->lastStatus = eventByte;
        eventByte &= 0xf0;
        eventBytes[1] = midiTrack->readPlace->firstByte;
        (*(int *)((char *)midiTrack + 8))++;
        eventBytes[2] = 0;
        if (eventByte == 192) {
            eventWordVar = eventBytes[0] | eventBytes[1] * 256 | eventBytes[2] << 16;
            myEventSize = 12;
            isWritten = 1;
        } else if (eventByte == 208) {
        } else {
            eventBytes[2] = midiTrack->readPlace->firstByte;
            (*(int *)((char *)midiTrack + 8))++;
            /* All arms of this switch do nothing. These two values stand in for the real ones. */
            switch (eventByte) {
            case 0x80:
            case 0x90:
                break;
            }
            eventWordVar = eventBytes[0] | eventBytes[1] * 256 | eventBytes[2] << 16;
            myEventSize = 12;
            isWritten = 1;
        }
    }
    if (isWritten) {
        eventTime = (int)midiTrack->nextEventTime - midiLastEventTime;
        streamNumber = 0;
        memcpy((void *)((int)buffer + buffer->filledSize + 64), (const void *)&eventTime, myEventSize);
        buffer->filledSize += myEventSize;
        midiLastEventTime = midiTrack->nextEventTime;
    }
    midiTrack->nextEventTime += ReadMidiVariableNumber(midiTrack);
    return isWritten;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Sends the music back to the start of its loop.
 * HOW: Gives all tracks the state they had at the loop's start and sets the time of the last
 *      event to it. Then it writes "all notes off" for all 16 channels, the first at the time
 *      of the loop's end. An event of any track that comes at the same time but was not read
 *      yet is lost.
 * Entry: the output buffer.
 * Exit: nothing. */
/* @implements 0x00739B5B ff7 JumpToMidiLoopStart */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void JumpToMidiLoopStart(MidiBuffer *buffer)
{
    int curEventSize;
    int eventTime;
    int streamNumber;
    int eventWordVar;
    int notUsed;
    int myClearedValue;
    int i;
    int track;

    myClearedValue = 0;
    track = midiNextTrack * 28 + (int)&midiTracks[0].trackSize;
    eventTime = midiLoopEndTime - midiLastEventTime;
    streamNumber = 0;
    midiLastEventTime = midiLoopStartTime;
    for (i = 0; i < midiTrackCount; i++) {
        *(Block28 *)((char *)midiTracks + i * 28) = *(Block28 *)((char *)midiLoopTracks + i * 28);
    }
    curEventSize = 12;
    eventWordVar = 176;
    eventWordVar |= 0x7b00;
    eventWordVar = eventWordVar;
    memcpy((void *)((int)buffer + buffer->filledSize + 64), (const void *)&eventTime, curEventSize);
    buffer->filledSize += curEventSize;
    eventTime = 0;
    for (i = 1; i < 16; i++) {
        eventWordVar = i + 176;
        eventWordVar |= 0x7b00;
        eventWordVar = eventWordVar;
        memcpy((void *)((int)buffer + buffer->filledSize + 64), (const void *)&eventTime, curEventSize);
        buffer->filledSize += curEventSize;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Answers the system when a MIDI stream opens, closes or is done with a buffer.
 * HOW: On closing, the stream's state is cleared. A finished buffer is given back, filled with
 *      the next events and sent again. When the stream is to stop, the buffers are only counted
 *      until all six are back. If sending fails, MIDI is switched off, and the lock is kept.
 * Entry: the stream, the message, three values that are not used.
 * Exit: the next of the six buffers is the current one. */
/* @implements 0x00739CAE ff7 HandleMidiStreamMessage */
void __stdcall HandleMidiStreamMessage(int stream, int message, int user, int value1, int value2)
{
    MidiBuffer *buffer;

    switch (message) {
    case 967:
        break;
    case 968:
        midiState = 0;
        midiStream = 0;
        midiStreamClosing = 0;
        break;
    case 969:
        buffer = (MidiBuffer *)(midiBufferInHand * 0x448 + (int)midiBuffers);
        midiOutUnprepareHeader(midiStream, (int)buffer, 64);
        midiFreeBufferCount++;
        if (midiFillingOver) {
            midiBufferInHand++;
            midiBufferInHand %= 6;
            if (midiFreeBufferCount == 6) {
                midiBuffersOut = 0;
                midiState = 0;
            }
        } else {
            EnterCriticalSection((int)midiLock);
            if (FillMidiBuffer(buffer)) {
                if (SendMidiBuffer(buffer)) {
                    midiFreeBufferCount--;
                } else {
                    midiBroken = 1;
                    midiFillingOver = 1;
                    LogText("KABOOM!: MIDI is HOSED - unable to recover.\n");
                    break;
                }
            }
            midiBufferInHand++;
            midiBufferInHand %= 6;
            LeaveCriticalSection((int)midiLock);
        }
    }
}

/* WHAT IT DOES: Moves a running fade of the MIDI music on.
 * HOW: Works out the change from the time since the last call, at least 1 step, so that a slow
 *      fade is faster than asked for when this is called often. At the target the fade ends:
 *      the music stops if that was asked for or if the volume is 0, or the piece that waits for
 *      the cross fade is started.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00739E17 ff7 UpdateMidiFade */
void UpdateMidiFade(void)
{
    int now;
    int streamVolume;
    int change;

    now = timeGetTime();
    if (!midiReady || midiBroken) {
        return;
    }
    if (midiFadeOn) {
        change = (now - midiFadeUpdateTime) * midiFadeStep / 1000;
        if (!change) {
            change = midiFadeStep > 0 ? 1 : -1;
        }
        midiVolume += change;
        if ((change < 0 && midiVolume < midiTargetVolume) || (change > 0 && midiVolume > midiTargetVolume)) {
            midiVolume = midiTargetVolume;
        }
        streamVolume = (u32)(midiVolume * midiMasterVolume) / 100;
        streamVolume = midiUsesVolumeCurve ? midiVolumeCurve[streamVolume] : (u32)(streamVolume * 0xffff) / 127;
        streamVolume |= streamVolume << 16;
        SetMidiDeviceVolume(streamVolume);
        if (midiVolume == midiTargetVolume) {
            midiFadeOn = 0;
            if (midiStopsAfterFade) {
                StopMidiStream();
                CloseMidiStream();
                midiStopsAfterFade = 0;
                midiTargetVolume = 127;
                midiVolume = midiTargetVolume;
                return;
            }
            if (midiCrossFadeOn) {
                StopMidiStream();
                CloseMidiStream();
                if (midiWaitingPiece) {
                    PlayMidiSong(midiWaitingPiece, 0, 0);
                    midiWaitingPiece = 0;
                }
            }
            if (!midiTargetVolume) {
                StopMidi();
            }
        }
    }
    midiFadeUpdateTime = now;
}

/* WHAT IT DOES: Sets the volume of the MIDI device.
 * HOW: Does nothing if the device does not allow it or no stream is open. The lock keeps the
 *      callback out.
 * Entry: the volume, 0 to 65,535 for the left side in the low half and for the right side in
 *        the high half.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x00739FC8 ff7 SetMidiDeviceVolume */
int SetMidiDeviceVolume(int deviceVolume)
{
    int isSet;

    isSet = 0;
    if (!midiVolumeSupported) {
        return 0;
    }
    EnterCriticalSection((int)midiLock);
    if (midiStream) {
        isSet = CheckMultimediaResult(midiOutSetVolume(midiStream, deviceVolume), "C:\\lib\\src\\sound\\midi1.cpp", 0x640);
    }
    LeaveCriticalSection((int)midiLock);
    return isSet;
}

/* WHAT IT DOES: Sets the length of a quarter note for the stream.
 * HOW: Hands the system a record of 8 bytes, its size and the value. The lock keeps the
 *      callback out.
 * Entry: the length in microseconds.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0073A02D ff7 SetMidiStreamTempo */
int SetMidiStreamTempo(int quarterLength)
{
    int isSet;
    int thePropertySize;
    int propertyValue;

    isSet = 0;
    thePropertySize = 8;
    propertyValue = quarterLength;
    EnterCriticalSection((int)midiLock);
    if (midiStream) {
        isSet = CheckMultimediaResult(midiStreamProperty(midiStream, (int)&thePropertySize, -0x7ffffffe), "C:\\lib\\src\\sound\\midi1.cpp", 0x650);
    }
    LeaveCriticalSection((int)midiLock);
    return isSet;
}

/* WHAT IT DOES: Opens the MIDI stream on the chosen device.
 * HOW: Gives the system the routine it calls when a buffer is done.
 * Entry: nothing.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0073A099 ff7 OpenMidiStream */
int OpenMidiStream(void)
{
    int isOpen;

    isOpen = 0;
    EnterCriticalSection((int)midiLock);
    if (CheckMultimediaResult(midiStreamOpen((int)&midiStream, (int)&midiDevice, 1, (int)HandleMidiStreamMessage, 0, 0x30000), "C:\\lib\\src\\sound\\midi1.cpp", 0x65c)) {
        isOpen = 1;
    }
    LeaveCriticalSection((int)midiLock);
    return isOpen;
}

/* WHAT IT DOES: Stops the MIDI stream and waits for its buffers.
 * HOW: Waits for a stop or a closing that is under way. If buffers are still out, no more are
 *      filled, the stream is stopped, and it waits until all six are back.
 * Entry: nothing.
 * Exit: returns 1 if the stream was stopped, else 0. */
/* @implements 0x0073A0FD ff7 StopMidiStream */
int StopMidiStream(void)
{
    int isStopped;
    int curState;

    isStopped = 0;
    WaitForMidiBuffers();
    WaitForMidiClosed();
    curState = midiState;
    if (!curState) {
        return 0;
    }
    EnterCriticalSection((int)midiLock);
    if (midiStream && midiFreeBufferCount < 6) {
        midiFillingOver = 1;
        midiBuffersOut = 1;
        isStopped = CheckMultimediaResult(midiStreamStop(midiStream), "C:\\lib\\src\\sound\\midi1.cpp", 0x677);
        if (!isStopped) {
            midiBuffersOut = 0;
        }
    }
    LeaveCriticalSection((int)midiLock);
    WaitForMidiBuffers();
    return isStopped;
}

/* WHAT IT DOES: Closes the MIDI stream and waits until it is closed.
 * HOW: Waits for a stop or a closing that is under way first. Without an open stream the value
 *      that is returned is never set.
 * Entry: nothing.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0073A1A1 ff7 CloseMidiStream */
int CloseMidiStream(void)
{
    int isClosed;

    WaitForMidiBuffers();
    WaitForMidiClosed();
    EnterCriticalSection((int)midiLock);
    if (midiStream) {
        midiFillingOver = 1;
        midiStreamClosing = 1;
        isClosed = CheckMultimediaResult(midiStreamClose(midiStream), "C:\\lib\\src\\sound\\midi1.cpp", 0x68c);
        if (!isClosed) {
            midiStreamClosing = 0;
        }
    }
    LeaveCriticalSection((int)midiLock);
    WaitForMidiClosed();
    return isClosed;
}

/* WHAT IT DOES: Waits until the MIDI stream is closed.
 * HOW: Looks at the mark for a closing stream again and again.
 * Entry: nothing.
 * Exit: returns when the mark is 0. */
/* @implements 0x0073A220 ff7 WaitForMidiClosed */
void WaitForMidiClosed(void)
{
    int state;

    while ((state = midiStreamClosing) != 0) {
    }
}

/* WHAT IT DOES: Waits until all MIDI buffers are back.
 * HOW: Looks at the mark for buffers that are out again and again.
 * Entry: nothing.
 * Exit: returns when the mark is 0. */
/* @implements 0x0073A238 ff7 WaitForMidiBuffers */
void WaitForMidiBuffers(void)
{
    int state;

    while ((state = midiBuffersOut) != 0) {
    }
}

/* WHAT IT DOES: Tells whether the MIDI device lets the volume be set.
 * HOW: Returns what was found at the start of MIDI.
 * Entry: nothing.
 * Exit: returns 1 or 0. */
/* @implements 0x0073A250 ff7 IsMidiVolumeSupported */
int IsMidiVolumeSupported(void)
{
    return midiVolumeSupported;
}

/* WHAT IT DOES: Resets the MIDI device to the General MIDI sounds.
 * HOW: Opens the device directly, sends the six bytes of the reset message and closes it again.
 *      The answer of each step is only reported. It does not wait for the message to be done,
 *      so giving the header back may fail.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073A25A ff7 SendGeneralMidiReset */
void SendGeneralMidiReset(void)
{
    int oneDevice;
    int headerData;
    int messageSize;
    int theUsedSize;
    int ownValue;
    int headerFlags;
    int nextHeader;
    int reserved;
    int unused[9];

    if (CheckMultimediaResult(midiOutOpen((int)&oneDevice, midiDevice, 0, 0, 0), "C:\\lib\\src\\sound\\midi1.cpp", 0x6ad)) {
        headerData = (int)generalMidiResetMessage;
        messageSize = 6;
        theUsedSize = 0;
        ownValue = 0;
        headerFlags = 0;
        nextHeader = 0;
        reserved = 0;
        CheckMultimediaResult(midiOutPrepareHeader(oneDevice, (int)&headerData, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6b7);
        CheckMultimediaResult(midiOutLongMsg(oneDevice, (int)&headerData, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6b8);
        CheckMultimediaResult(midiOutUnprepareHeader(oneDevice, (int)&headerData, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6b9);
        CheckMultimediaResult(midiOutClose(oneDevice), "C:\\lib\\src\\sound\\midi1.cpp", 0x6ba);
        oneDevice = 0;
    }
}

/* WHAT IT DOES: Sets the expression of all 16 MIDI channels to full.
 * HOW: Writes one event of 12 bytes for each channel: controller 11 with the value 127. The
 *      events are sent as one buffer.
 * Entry: address of the stream, the buffer whose header is used.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0073A353 ff7 SendMidiVolumeReset */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int SendMidiVolumeReset(int *streamAddress, MidiBuffer *buffer)
{
    int curEventSize;
    int eventTime;
    int streamNumber;
    int eventWordVar;
    int notUsed;
    int i;

    curEventSize = 12;
    streamNumber = 0;
    eventTime = 0;
    for (i = 0; i < 16; i++) {
        eventWordVar = i + 176;
        eventWordVar |= 0xb00;
        eventWordVar |= 0x7f0000;
        eventWordVar = eventWordVar;
        memcpy((void *)(i * curEventSize + (int)midiVolumeResetEvents), (const void *)&eventTime, curEventSize);
    }
    return SendMidiEvents(streamAddress, buffer, (int)midiVolumeResetEvents, 192);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the pitch wheel of all 16 MIDI channels in the middle.
 * HOW: Writes one event of 12 bytes for each channel. The events are sent as one buffer.
 * Entry: address of the stream, the buffer whose header is used.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0073A3F1 ff7 SendMidiPitchReset */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int SendMidiPitchReset(int *streamAddress, MidiBuffer *buffer)
{
    int curEventSize;
    int eventTime;
    int streamNumber;
    int eventWordVar;
    int notUsed;
    int i;

    curEventSize = 12;
    streamNumber = 0;
    eventTime = 0;
    for (i = 0; i < 16; i++) {
        eventWordVar = i + 224;
        eventWordVar |= 0x400000;
        eventWordVar = eventWordVar;
        memcpy((void *)(i * curEventSize + (int)midiPitchResetEvents), (const void *)&eventTime, curEventSize);
    }
    return SendMidiEvents(streamAddress, buffer, (int)midiPitchResetEvents, 192);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Sends events that lie outside the buffers to the MIDI stream.
 * HOW: Points the buffer's header at the events, hands it to the system and sends it. If
 *      sending fails the header is given back.
 * Entry: address of the stream, the buffer whose header is used, the events, their size in
 *        bytes.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0073A487 ff7 SendMidiEvents */
int SendMidiEvents(int *streamAddress, MidiBuffer *buffer, int events, int eventsSize)
{
    buffer->dataAddress = events;
    buffer->dataSize = eventsSize;
    buffer->usedSize = eventsSize;
    buffer->headerFlags = 0;
    buffer->ownBuffer = 0;
    if (!CheckMultimediaResult(midiOutPrepareHeader(*streamAddress, (int)buffer, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6f0)) {
        return 0;
    }
    if (!CheckMultimediaResult(midiStreamOut(*streamAddress, (int)buffer, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6f6)) {
        OutputDebugStringA((int)"unpreparing header...\n");
        CheckMultimediaResult(midiOutUnprepareHeader(*streamAddress, (int)buffer, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x6f9);
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Is meant to give back the first buffers after an error.
 * HOW: Calls the system once for each buffer, but always with the buffer that comes after them,
 *      and with the address of the stream's handle instead of the handle, so nothing is given
 *      back. All six are counted as free.
 * Entry: the number of buffers.
 * Exit: nothing. */
/* @implements 0x0073A549 ff7 ReleaseMidiBuffers */
void ReleaseMidiBuffers(int bufferCount)
{
    int i;

    for (i = 0; i < bufferCount; i++) {
        CheckMultimediaResult(midiOutUnprepareHeader((int)&midiStream, bufferCount * 0x448 + (int)midiBuffers, 64), "C:\\lib\\src\\sound\\midi1.cpp", 0x705);
    }
    midiFreeBufferCount = 6;
}

/* WHAT IT DOES: Gives the path of the MIDI archive in use.
 * HOW: Returns it only while MIDI is ready.
 * Entry: nothing.
 * Exit: returns the path, or 0. */
/* @implements 0x0073A5A7 ff7 GetMidiArchivePath */
int GetMidiArchivePath(void)
{
    if (!midiReady) {
        return 0;
    }
    return (int)midiArchivePath;
}
