#include "game.h"

/* WHAT IT DOES: Starts DirectSound and loads the tables and the fixed effects.
 * HOW: Keeps the two directories, reads the names of the music, the device and the options from
 *      the registry and opens the device. The mixer is set to 44,100 samples a second, 16 bits,
 *      stereo. Then the table of effects is read, 17 fixed effects are loaded and the five
 *      channels are set to full volume in the middle. The first update of the changes runs
 *      before the locks are made.
 * Entry: directory of the effects, directory of the music, the window.
 * Exit: returns 1 if sound can be used, else 0. */
/* @implements 0x0073A5C0 ff7 StartSoundSystem */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartSoundSystem(void *effectDirectory, void *songDirectory, int window)
{
    u32 i;
    int deviceIdUsed[4];
    int deviceIdAddress;
    int myChannelNumber;
    s16 tagAndChannels[2];
    int sampleRate;
    int myByteRate;
    s16 blockAndBits[2];
    s16 extraSize;

    LogText("initializing sound...\n");
    musicPieceOneAsked = 0;
    if (soundReady) {
        LogText(soundAgainText);
        return 1;
    }
    memset(&soundReady, 0, 0x6448);
    memset(&playedSetEffects[0], 0, 16);
    if (effectDirectory) {
        strcpy((char *)&soundDirectory, (const char *)effectDirectory);
    } else {
        soundDirectory = 0;
    }
    if (songDirectory) {
        strcpy((char *)&musicDirectory, (const char *)songDirectory);
    } else {
        musicDirectory = 0;
    }
    LoadMusicNames();
    deviceIdAddress = 0;
    if (ReadSoundDeviceId((u8 *)deviceIdUsed)) {
        deviceIdAddress = (int)deviceIdUsed;
    }
    if (ReadSoundOptions((int)&soundOptions)) {
        soundPanSign = soundOptions & 1 ? -1 : 1;
    }
    if (!OpenDirectSound(window, deviceIdAddress)) {
        return 0;
    }
    LogText("creating dsound primary buffer\n");
    tagAndChannels[0] = 1;
    tagAndChannels[1] = 2;
    sampleRate = 0xac44;
    myByteRate = 0x2b110;
    blockAndBits[0] = 4;
    blockAndBits[1] = 16;
    extraSize = 0;
    primarySoundBuffer = MakePrimarySoundBuffer((int)tagAndChannels);
    if (!primarySoundBuffer) {
        CloseDirectSound();
        return 0;
    }
    LogText("reading audio file\n");
    if (LoadSoundEffectTable()) {
        soundReady = 1;
        LogText("loading static sounds\n");
        for (i = 0; i < 17; i++) {
            LoadSoundEffect(fixedSoundEffects[i], 0);
        }
    } else {
        if (primarySoundBuffer) {
            ReleaseSoundBuffer(primarySoundBuffer);
            primarySoundBuffer = 0;
        }
        CloseDirectSound();
        return 0;
    }
    soundChangesOn = 0;
    waveMusicTargetVolume = 127;
    waveMusicVolume = waveMusicTargetVolume;
    waveMusicFadeOn = 0;
    UpdateSound();
    for (myChannelNumber = 1; myChannelNumber <= 5; myChannelNumber++) {
        ResetSoundChannel(myChannelNumber, 64, secondEffectFormat->samplesPerSecond);
    }
    InitializeCriticalSection((int)effectStreamLock);
    InitializeCriticalSection((int)waveMusicLock);
    InitializeCriticalSection((int)soundLoopLock);
    effectsMasterVolume = 100;
    waveMusicMasterVolume = 100;
    waveMusicStopsAfterFade = 0;
    LogText("sound initialized\n");
    ReadWaveMusicSetting();
    return soundReady;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Stops all sound and frees it.
 * HOW: Stops both timers and frees the fixed effects and the channels' buffers. An effect that
 *      a caller has left in memory is named in the debug output and freed. Then the formats,
 *      the names of the music, both streams, the data file, DirectSound and the locks are given
 *      back.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073A897 ff7 ShutDownSoundSystem */
void ShutDownSoundSystem(void)
{
    int index;
    int reportText[32];
    SoundChannel *soundChannel;

    if (soundReady) {
        StopEffectStreamTimer();
        StopWaveMusicTimer();
        for (index = 0; (u32)index < 17; index++) {
            UnloadSoundEffect(fixedSoundEffects[index], 15);
        }
        for (index = 0; index < 5; index++) {
            soundChannel = &soundChannels[index];
            if (soundChannel->soundBuffer) {
                ReleaseSoundBuffer(soundChannel->soundBuffer);
                soundChannel->soundBuffer = 0;
            }
            if (soundChannel->loopBuffer) {
                ReleaseSoundBuffer(soundChannel->loopBuffer);
                soundChannel->loopBuffer = 0;
            }
        }
        for (index = 0; index < 750; index++) {
            if (soundEffects[index].format) {
                FreeMemory((int)soundEffects[index].format, "C:\\lib\\src\\sound\\sound.cpp", 310);
            }
            if (soundEffectBuffers[index]) {
                sprintf((int)reportText, (int)"SOUND NOT UNLOADED: %d\n", index + 1);
                OutputDebugStringA((int)reportText);
                ReleaseSoundBuffer((int *)soundEffectBuffers[index]);
                soundEffectBuffers[index] = 0;
            }
        }
        for (index = 0; index < 98; index++) {
            if (waveMusicNameList[index]) {
                FreeMemory(waveMusicNameList[index], "C:\\lib\\src\\sound\\sound.cpp", 323);
            }
        }
        if (waveMusicFormat) {
            FreeMemory(waveMusicFormat, "C:\\lib\\src\\sound\\sound.cpp", 327);
        }
        CloseSoundStream((SoundStream *)&effectStream);
        CloseSoundStream((SoundStream *)&waveMusicStream);
        if (primarySoundBuffer) {
            ReleaseSoundBuffer(primarySoundBuffer);
            primarySoundBuffer = 0;
        }
        CloseGameFile(soundDataFile);
        CloseDirectSound();
        DeleteCriticalSection((int)effectStreamLock);
        DeleteCriticalSection((int)waveMusicLock);
        DeleteCriticalSection((int)soundLoopLock);
        soundReady = 0;
    }
}

/* WHAT IT DOES: Reads the file names of the pieces of music.
 * HOW: Reads music.idx letter by letter, one name in each line, up to 98 names. Each gets
 *      memory of its own. A line of more than 20 letters would run over the room for it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073AB2D ff7 LoadMusicNames */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadMusicNames(void)
{
    int thePath[32];
    GameFile *file;
    int thisLetterCount;
    int nameIndex[1];
    int nameText[5];

    nameIndex[0] = 0;
    thisLetterCount = 0;
    if (&musicDirectory) {
        strcpy((char *)thePath, (const char *)&musicDirectory);
        strcat((char *)thePath, (const char *)"\\music.idx");
    } else {
        strcpy((char *)thePath, (const char *)"music.idx");
    }
    file = (GameFile *)OpenGameFile(1, thePath);
    if (file) {
        for (nameIndex[0] = 0; nameIndex[0] < 98; nameIndex[0]++) {
            thisLetterCount = 0;
            do {
                if (!ReadGameFilePart(1, (int)nameText + thisLetterCount++, file)) {
                    break;
                }
            } while (*(s8 *)((char *)nameIndex + thisLetterCount + 3) != 10);
            *(u8 *)((char *)nameIndex + thisLetterCount + 3) = 0;
            waveMusicNameList[nameIndex[0]] = (int)AllocateMemory(strlen((const char *)nameText) + 1, "C:\\lib\\src\\sound\\sound.cpp", 385);
            if (waveMusicNameList[nameIndex[0]]) {
                strcpy((char *)waveMusicNameList[nameIndex[0]], (const char *)nameText);
            }
        }
    }
    CloseGameFile(file);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Moves all running changes of volume, place and pitch on.
 * HOW: Moves the fade of the MIDI music on first. For the music from a wave file and for each
 *      channel it adds up the time since the last call and changes the value when the time is
 *      enough for a whole step. The first call after a change was asked for only starts the
 *      clock. At the end of a fade of the music the waiting piece starts, or the music stops
 *      and its volume goes back to full. A channel that has faded to 0 is stopped. Channel 1
 *      also moves the long effect. A slide of the volume also cancels the change over to the
 *      loop if that has not happened yet.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073ACD3 ff7 UpdateSound */
void UpdateSound(void)
{
    int channelVolumeHere;
    int musicVolumeNow;
    int iHere;
    SoundChannel *curChannel;
    int frequency;
    int step;
    int now;
    int decibels;
    int panValue;

    UpdateMidiFade();
    if (!soundReady) {
    } else {
        now = GetTickCount();
        if (soundChangesOn) {
            soundChangesOn = 0;
            if (waveMusicVolume != waveMusicTargetVolume) {
                if (waveMusicFadeOn) {
                    waveMusicFadeTime += now - soundUpdateTime;
                    step = waveMusicFadeTime * waveMusicFadeStep / 1000;
                    if (step) {
                        waveMusicFadeTime = 0;
                    }
                    waveMusicVolume += step;
                    if ((step < 0 && waveMusicVolume < waveMusicTargetVolume) || (step > 0 && waveMusicVolume > waveMusicTargetVolume)) {
                        waveMusicVolume = waveMusicTargetVolume;
                    }
                    if (waveMusicVolume == waveMusicTargetVolume) {
                        waveMusicFadeOn = 0;
                        if (waveMusicCrossFadeOn) {
                            PlayWaveMusic(waveMusicWaitingPiece, 0);
                        }
                        if (waveMusicStopsAfterFade) {
                            StopWaveMusic();
                            SetWaveMusicVolume(127);
                        }
                    }
                    musicVolumeNow = waveMusicMasterVolume * waveMusicVolume / 100;
                    musicVolumeNow = musicVolumeNow;
                    decibels = soundVolumeTable[musicVolumeNow];
                    EnterCriticalSection((int)waveMusicLock);
                    if (waveMusicStream) {
                        SetSoundBufferVolume(waveMusicStream, decibels);
                    }
                    LeaveCriticalSection((int)waveMusicLock);
                } else {
                    waveMusicFadeOn = 1;
                }
            }
            for (iHere = 0; iHere < 5; iHere++) {
                curChannel = &soundChannels[iHere];
                if (curChannel->volume != curChannel->targetVolume) {
                    if (curChannel->isVolumeMoving) {
                        curChannel->volumeTime += now - soundUpdateTime;
                        step = curChannel->volumeTime * curChannel->volumeStep / 1000;
                        if (step) {
                            curChannel->volumeTime = 0;
                        }
                        curChannel->volume += step;
                        if ((step < 0 && curChannel->volume < curChannel->targetVolume) || (step > 0 && curChannel->volume > curChannel->targetVolume)) {
                            curChannel->volume = curChannel->targetVolume;
                        }
                        if (curChannel->volume == curChannel->targetVolume) {
                            curChannel->isVolumeMoving = 0;
                            if (!curChannel->volume) {
                                if (curChannel->soundBuffer) {
                                    StopSoundBuffer(curChannel->soundBuffer);
                                    SetSoundBufferVolume(curChannel->soundBuffer, decibels);
                                }
                                if (curChannel->loopBuffer) {
                                    EnterCriticalSection((int)soundLoopLock);
                                    curChannel->isLoopWaiting = 0;
                                    StopSoundBuffer(curChannel->loopBuffer);
                                    LeaveCriticalSection((int)soundLoopLock);
                                }
                            }
                        }
                        channelVolumeHere = effectsMasterVolume * curChannel->volume / 100;
                        decibels = soundVolumeTable[channelVolumeHere];
                        if (curChannel->soundBuffer) {
                            SetSoundBufferVolume(curChannel->soundBuffer, decibels);
                        }
                        if (curChannel->loopBuffer) {
                            EnterCriticalSection((int)soundLoopLock);
                            curChannel->isLoopWaiting = 0;
                            SetSoundBufferVolume(curChannel->loopBuffer, decibels);
                            LeaveCriticalSection((int)soundLoopLock);
                        }
                        if (!iHere) {
                            EnterCriticalSection((int)effectStreamLock);
                            if (effectStream) {
                                SetSoundBufferVolume(effectStream, decibels);
                            }
                            LeaveCriticalSection((int)effectStreamLock);
                        }
                    } else {
                        curChannel->isVolumeMoving = 1;
                    }
                }
                if (curChannel->pan != curChannel->targetPan) {
                    if (curChannel->isPanMoving) {
                        curChannel->panTime += now - soundUpdateTime;
                        step = curChannel->panTime * curChannel->panStep / 1000;
                        if (step) {
                            curChannel->panTime = 0;
                        }
                        curChannel->pan += step;
                        if ((step < 0 && curChannel->pan < curChannel->targetPan) || (step > 0 && curChannel->pan > curChannel->targetPan)) {
                            curChannel->pan = curChannel->targetPan;
                        }
                        if (curChannel->pan == curChannel->targetPan) {
                            curChannel->isPanMoving = 0;
                        }
                        panValue = soundPanTable[curChannel->pan] * soundPanSign;
                        if (curChannel->soundBuffer) {
                            SetSoundBufferPan(curChannel->soundBuffer, panValue);
                        }
                        if (!iHere) {
                            EnterCriticalSection((int)effectStreamLock);
                            if (effectStream) {
                                SetSoundBufferPan(effectStream, panValue);
                            }
                            LeaveCriticalSection((int)effectStreamLock);
                        }
                    } else {
                        curChannel->isPanMoving = 1;
                    }
                }
                if (curChannel->pitch != curChannel->targetPitch) {
                    if (curChannel->isPitchMoving) {
                        curChannel->pitchTime += now - soundUpdateTime;
                        step = curChannel->pitchTime * curChannel->pitchStep / 1000;
                        if (step) {
                            curChannel->pitchTime = 0;
                        }
                        curChannel->pitch += step;
                        if ((step < 0 && curChannel->pitch < curChannel->targetPitch) || (step > 0 && curChannel->pitch > curChannel->targetPitch)) {
                            curChannel->pitch = curChannel->targetPitch;
                        }
                        if (curChannel->pitch == curChannel->targetPitch) {
                            curChannel->isPitchMoving = 0;
                        }
                        frequency = GetPitchFrequency(curChannel->pitch, curChannel->baseFrequency);
                        if (curChannel->soundBuffer) {
                            SetSoundBufferFrequency(curChannel->soundBuffer, frequency);
                        }
                        if (!iHere) {
                            EnterCriticalSection((int)effectStreamLock);
                            if (effectStream) {
                                SetSoundBufferFrequency(effectStream, frequency);
                            }
                            LeaveCriticalSection((int)effectStreamLock);
                        }
                    } else {
                        curChannel->isPitchMoving = 1;
                    }
                }
                if (curChannel->volume != curChannel->targetVolume || (curChannel->pan != curChannel->targetPan || (curChannel->pitch != curChannel->targetPitch || waveMusicVolume != waveMusicTargetVolume))) {
                    soundChangesOn = 1;
                }
            }
        }
        soundUpdateTime = now;
    }
}

/* WHAT IT DOES: Plays an effect on one of five channels, or stops the channel for effect 0.
 * HOW: Waits until all sound sets are loaded. An effect of more than 128 KB that does not loop
 *      is played as a long effect. A looping effect that the channel plays already is left
 *      running; any other effect of the channel starts again from its beginning. Otherwise the
 *      channel gets a copy of the effect's buffer if it is in memory, or loads it. If the loop
 *      does not begin at the start of the effect, its part has a buffer of its own: the whole
 *      effect plays once, and a timer changes over to the loop when it reaches it. That time
 *      does not take the pitch into account. The volume a channel was set to is already scaled
 *      by the player's volume and is scaled once more here.
 * Entry: left to right place, number of the effect from 1 or 0, number of the channel from 1.
 * Exit: nothing. */
/* @implements 0x0073B320 ff7 PlaySoundOnChannel */
void PlaySoundOnChannel(u8 pan, int effectNumber, int channelNumber)
{
    u32 curLoopDelay;
    int channelVolume;
    SoundEffect *effect;
    int loadStartTime;
    int isStreaming;
    int theBufferStatus;
    int thisEffectIndex;
    SoundChannel *mySoundChannel;

    if (!soundReady) {
    } else {
        WaitForSoundSet(15);
        mySoundChannel = &soundChannels[channelNumber - 1];
        if ((u32)soundEffects[effectNumber - 1].dataSize > 0x20000 && !soundEffects[effectNumber - 1].isLooping) {
            PlaySoundOnChannels(pan, effectNumber, 0, 0, 0);
        }
        if (!effectNumber) {
            if (mySoundChannel->soundBuffer) {
                StopSoundBuffer(mySoundChannel->soundBuffer);
                SetSoundBufferPosition(mySoundChannel->soundBuffer, 0);
            }
            if (mySoundChannel->loopBuffer) {
                EnterCriticalSection((int)soundLoopLock);
                mySoundChannel->isLoopWaiting = 0;
                StopSoundBuffer(mySoundChannel->loopBuffer);
                SetSoundBufferPosition(mySoundChannel->loopBuffer, 0);
                LeaveCriticalSection((int)soundLoopLock);
            }
            EnterCriticalSection((int)effectStreamLock);
            if (effectStream) {
                StopEffectStreamTimer();
                CloseSoundStream((SoundStream *)&effectStream);
            }
            LeaveCriticalSection((int)effectStreamLock);
            mySoundChannel->targetVolume = 127;
            mySoundChannel->volume = 127;
        } else {
            thisEffectIndex = effectNumber - 1;
            if (thisEffectIndex < 0 || thisEffectIndex > 750) {
            } else if (!soundEffects[thisEffectIndex].dataSize) {
            } else {
                if (mySoundChannel->effectNumber == effectNumber && mySoundChannel->soundBuffer) {
                    if (soundEffects[thisEffectIndex].isLooping) {
                        ((Com9_1 *)mySoundChannel->soundBuffer)->m9((int)&theBufferStatus);
                        if (theBufferStatus & 1) {
                            return;
                        }
                        if (mySoundChannel->loopBuffer) {
                            ((Com9_1 *)mySoundChannel->loopBuffer)->m9((int)&theBufferStatus);
                            if (theBufferStatus & 1) {
                                return;
                            }
                            SetSoundBufferPosition(mySoundChannel->loopBuffer, 0);
                        }
                    }
                    StopSoundBuffer(mySoundChannel->soundBuffer);
                    SetSoundBufferPosition(mySoundChannel->soundBuffer, 0);
                } else {
                    if (mySoundChannel->soundBuffer) {
                        ReleaseSoundBuffer(mySoundChannel->soundBuffer);
                        mySoundChannel->soundBuffer = 0;
                    }
                    if (mySoundChannel->loopBuffer) {
                        ReleaseSoundBuffer(mySoundChannel->loopBuffer);
                        mySoundChannel->loopBuffer = 0;
                    }
                    if (soundEffectBuffers[thisEffectIndex]) {
                        mySoundChannel->soundBuffer = DuplicateSoundBuffer((int *)soundEffectBuffers[thisEffectIndex]);
                    } else {
                        EnterCriticalSection((int)effectStreamLock);
                        isStreaming = effectStream != 0;
                        LeaveCriticalSection((int)effectStreamLock);
                        if (isStreaming) {
                            return;
                        }
                        loadStartTime = timeGetTime();
                        LoadSoundEffect(effectNumber, (int *)((int)mySoundChannel + 68));
                        if (soundEffects[thisEffectIndex].loopStart) {
                            MakeSoundLoopBuffer(&soundEffects[thisEffectIndex], mySoundChannel);
                        }
                    }
                    mySoundChannel->effectNumber = effectNumber;
                }
                if (mySoundChannel->soundBuffer) {
                    mySoundChannel->baseFrequency = *(int *)((char *)soundEffects[thisEffectIndex].format + 4);
                    SetSoundChannelPan(pan, channelNumber);
                    channelVolume = effectsMasterVolume * soundChannels[channelNumber - 1].volume / 100;
                    SetSoundBufferVolume(mySoundChannel->soundBuffer, soundVolumeTable[channelVolume]);
                    SetSoundBufferFrequency(mySoundChannel->soundBuffer, GetPitchFrequency(soundChannels[channelNumber - 1].pitch, mySoundChannel->baseFrequency));
                    effect = &soundEffects[thisEffectIndex];
                    if (effect->loopStart && mySoundChannel->loopBuffer) {
                        PlaySoundBuffer(mySoundChannel->soundBuffer, 0);
                        curLoopDelay = effect->loopStart * 8;
                        curLoopDelay /= (u32)(effect->format->samplesPerSecond * 16) / 1000;
                        SetSoundBufferVolume(mySoundChannel->loopBuffer, soundVolumeTable[channelVolume]);
                        SetSoundBufferFrequency(mySoundChannel->loopBuffer, GetPitchFrequency(soundChannels[channelNumber - 1].pitch, mySoundChannel->baseFrequency));
                        mySoundChannel->isLoopWaiting = 1;
                        if (!timeSetEvent(curLoopDelay, 5, (int)StartSoundLoop, (int)mySoundChannel, 0)) {
                            LogText("ERROR: could not create loop callback\n");
                        }
                    } else {
                        PlaySoundBuffer(mySoundChannel->soundBuffer, soundEffects[thisEffectIndex].isLooping);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Plays up to four effects on the first four channels.
 * HOW: Ends a running long effect first. With only one effect that is above 128 KB and does not
 *      loop, a stream is opened that is filled while it plays, with the volume, place and pitch
 *      of channel 1, whose own buffers are freed. In all other cases each effect goes to its
 *      channel.
 * Entry: left to right place, four numbers of effects. Without the second only the first is
 *        played; 0 leaves out the third or the fourth.
 * Exit: nothing. */
/* @implements 0x0073B7C6 ff7 PlaySoundOnChannels */
void PlaySoundOnChannels(u8 pan, int effect1, int effect2, int effect3, int effect4)
{
    int scaledVolume;
    SoundStream *stream;

    if (!soundReady) {
    } else {
        StopEffectStreamTimer();
        CloseEffectStream();
        if (effect2) {
            WaitForSoundSet(15);
            PlaySoundOnChannel(pan, effect1, 1);
            PlaySoundOnChannel(pan, effect2, 2);
            if (effect3) {
                PlaySoundOnChannel(pan, effect3, 3);
            }
            if (effect4) {
                PlaySoundOnChannel(pan, effect4, 4);
            }
        } else if ((u32)soundEffects[effect1 - 1].dataSize <= 0x20000) {
            PlaySoundOnChannel(pan, effect1, 1);
        } else if (soundEffects[effect1 - 1].isLooping) {
            PlaySoundOnChannel(pan, effect1, 1);
        } else if (!soundEffects[effect1 - 1].dataSize) {
        } else {
            stream = (SoundStream *)&effectStream;
            if (OpenEffectStream(effect1, stream)) {
                streamedEffect = effect1;
                ReleaseSoundBuffer(soundChannels[0].soundBuffer);
                soundChannels[0].soundBuffer = 0;
                ReleaseSoundBuffer(soundChannels[0].loopBuffer);
                soundChannels[0].loopBuffer = 0;
                soundChannels[0].baseFrequency = *(int *)((char *)soundEffects[effect1 - 1].format + 4);
                SetSoundBufferFrequency(stream->soundBuffer, GetPitchFrequency(soundChannels[0].pitch, soundChannels[0].baseFrequency));
                SetSoundBufferPan(effectStream, soundPanTable[pan] * soundPanSign);
                scaledVolume = effectsMasterVolume * soundChannels[0].volume / 100;
                SetSoundBufferVolume(stream->soundBuffer, soundVolumeTable[scaledVolume]);
                PlaySoundBuffer(stream->soundBuffer, 1);
                effectStreamPlaying = 1;
                StartEffectStreamTimer();
            }
        }
    }
}

/* WHAT IT DOES: Plays an effect in the middle on the fifth channel.
 * HOW: Loads the effect if it is not in memory, and it stays there. Menus, battles and the
 *      world map use it for short sounds.
 * Entry: number of the effect from 1.
 * Exit: nothing. */
/* @implements 0x0073B9CA ff7 PlaySoundEffect */
void PlaySoundEffect(int effectNumber)
{
    int effectIndex;
    int effectAddress;

    if (!soundReady) {
    } else {
        effectIndex = effectNumber - 1;
        if (effectIndex < 0 || effectIndex > 750) {
        } else {
            effectAddress = effectIndex * 28 + (int)&soundEffects[0].dataSize;
            if (!soundEffectBuffers[effectIndex]) {
                LoadSoundEffect(effectNumber, 0);
            }
            PlaySoundOnChannel(64, effectNumber, 5);
        }
    }
}

/* WHAT IT DOES: Pauses every sound effect.
 * HOW: Stops the long effect, the buffers of the five channels and the effects of the sound set
 *      played last, each where it stands.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073BA33 ff7 PauseAllSoundEffects */
void PauseAllSoundEffects(void)
{
    int effectIndex;
    int i;

    if (!soundReady) {
    } else {
        LogText("pause_sound\n");
        EnterCriticalSection((int)effectStreamLock);
        if (effectStream) {
            effectStreamPaused = 1;
            StopSoundBuffer(effectStream);
        }
        LeaveCriticalSection((int)effectStreamLock);
        for (i = 0; i < 5; i++) {
            if (soundChannels[i].soundBuffer) {
                StopSoundBuffer(soundChannels[i].soundBuffer);
            }
            if (soundChannels[i].loopBuffer) {
                StopSoundBuffer(soundChannels[i].loopBuffer);
            }
        }
        for (i = 0; i < 4; i++) {
            if (playedSetEffects[i]) {
                effectIndex = playedSetEffects[i] - 1;
                if (soundEffectBuffers[effectIndex] && soundEffectBuffers[effectIndex]) {
                    StopSoundBuffer((int *)soundEffectBuffers[effectIndex]);
                }
            }
        }
    }
}

/* WHAT IT DOES: Lets every paused sound effect go on.
 * HOW: Starts the long effect and all buffers of the channels and of the last sound set that do
 *      not stand at their beginning. For a looping effect with a loop buffer only the loop is
 *      started, so one that was paused before its loop stays silent.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073BB55 ff7 ResumeAllSoundEffects */
void ResumeAllSoundEffects(void)
{
    int effectIndex;
    int i;
    SoundStream *stream;

    if (!soundReady) {
    } else {
        LogText("resume_sound ()\n");
        EnterCriticalSection((int)effectStreamLock);
        stream = (SoundStream *)&effectStream;
        if (stream->soundBuffer) {
            stream->isPaused = 0;
            PlaySoundBuffer(stream->soundBuffer, 1);
        }
        LeaveCriticalSection((int)effectStreamLock);
        for (i = 0; i < 5; i++) {
            if (soundChannels[i].soundBuffer) {
                effectIndex = soundChannels[i].effectNumber - 1;
                if (soundEffects[effectIndex].isLooping) {
                    if (soundChannels[i].loopBuffer) {
                        if (GetSoundBufferPosition(soundChannels[i].loopBuffer)) {
                            PlaySoundBuffer(soundChannels[i].loopBuffer, 1);
                        }
                    } else {
                        if (GetSoundBufferPosition(soundChannels[i].soundBuffer)) {
                            PlaySoundBuffer(soundChannels[i].soundBuffer, 1);
                        }
                    }
                } else {
                    if (GetSoundBufferPosition(soundChannels[i].soundBuffer)) {
                        PlaySoundBuffer(soundChannels[i].soundBuffer, 0);
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (playedSetEffects[i]) {
                effectIndex = playedSetEffects[i] - 1;
                if (soundEffectBuffers[effectIndex] && GetSoundBufferPosition((int *)soundEffectBuffers[effectIndex])) {
                    PlaySoundBuffer((int *)soundEffectBuffers[effectIndex], 0);
                }
            }
        }
    }
}

/* WHAT IT DOES: Stops every sound effect.
 * HOW: Stops the timer of the long effect, the five channels and the effects of the last sound
 *      set, and puts them back to their beginning. The channels get full volume again. Then the
 *      long effect is closed.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073BD24 ff7 StopAllSoundEffects */
void StopAllSoundEffects(void)
{
    int effectIndex;
    int i;

    if (!soundReady) {
        return;
    }
    LogText("stop_sound\n");
    StopEffectStreamTimer();
    for (i = 0; i < 5; i++) {
        if (soundChannels[i].soundBuffer) {
            StopSoundBuffer(soundChannels[i].soundBuffer);
            SetSoundBufferPosition(soundChannels[i].soundBuffer, 0);
        }
        if (soundChannels[i].loopBuffer) {
            EnterCriticalSection((int)soundLoopLock);
            soundChannels[i].isLoopWaiting = 0;
            StopSoundBuffer(soundChannels[i].loopBuffer);
            SetSoundBufferPosition(soundChannels[i].loopBuffer, 0);
            LeaveCriticalSection((int)soundLoopLock);
        }
        soundChannels[i].targetVolume = 127;
        soundChannels[i].volume = 127;
    }
    for (i = 0; i < 4; i++) {
        if (playedSetEffects[i]) {
            effectIndex = playedSetEffects[i] - 1;
            if (soundEffectBuffers[effectIndex] && soundEffectBuffers[effectIndex]) {
                StopSoundBuffer((int *)soundEffectBuffers[effectIndex]);
                SetSoundBufferPosition((int *)soundEffectBuffers[effectIndex], 0);
            }
        }
    }
    CloseEffectStream();
    streamedEffect = 0;
}

/* WHAT IT DOES: Loads an effect into a sound buffer.
 * HOW: Does nothing if it is in memory. The number 751 is let through although there are only
 *      750 effects.
 * Entry: number of the effect from 1, where to put the buffer, or 0 for the list of effects in
 *        memory.
 * Exit: returns 1 if the effect is in memory, else 0. */
/* @implements 0x0073BEB3 ff7 LoadSoundEffect */
int LoadSoundEffect(int effectNumber, int *bufferResult)
{
    int *target;
    int effectIndex;

    effectIndex = effectNumber - 1;
    if (effectIndex < 0 || effectIndex > 750) {
        return 0;
    }
    if (!soundReady) {
        return 0;
    }
    if (soundEffectBuffers[effectIndex]) {
        return 1;
    }
    if (!soundEffects[effectIndex].dataSize) {
        return 0;
    }
    target = bufferResult ? bufferResult : (int *)((int)&soundEffectBuffers[0] + effectIndex * 4);
    SeekGameFile(soundDataFile, soundEffects[effectIndex].filePlace);
    *target = (int)MakeSoundEffectBuffer(&soundEffects[effectIndex], soundDataFile);
    return *target != 0;
}

/* WHAT IT DOES: Frees an effect's sound buffer.
 * HOW: Waits until the sound set is loaded first, so that the buffer is not freed while a
 *      thread fills it.
 * Entry: number of the effect from 1, number of the set to wait for.
 * Exit: nothing. */
/* @implements 0x0073BF7B ff7 UnloadSoundEffect */
void UnloadSoundEffect(int effectNumber, int setNumber)
{
    int effectIndex;

    effectIndex = effectNumber - 1;
    if (effectIndex < 0 || effectIndex > 750) {
        return;
    }
    if (!soundReady) {
        return;
    }
    WaitForSoundSet(setNumber);
    if (soundEffectBuffers[effectIndex]) {
        ReleaseSoundBuffer((int *)soundEffectBuffers[effectIndex]);
        soundEffectBuffers[effectIndex] = 0;
    }
}

/* WHAT IT DOES: Reads an effect from the file and unpacks it into a new sound buffer.
 * HOW: Only the packed format is handled. For a looping effect the sound is unpacked into
 *      memory first and only the part up to the loop's end goes into the buffer. Any other
 *      effect is unpacked straight into the buffer.
 * Entry: the effect, the file, which stands at its data.
 * Exit: returns the sound buffer, or 0. */
/* @implements 0x0073BFE2 ff7 MakeSoundEffectBuffer */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int *MakeSoundEffectBuffer(SoundEffect *effect, GameFile *dataFile)
{
    int converterUsed;
    int copySize;
    int lockSizeLocal;
    int converterHeader[21];
    int plainFormat[5];
    int unpackedSize;
    MemoryBlock *lockedData;
    MemoryBlock *source;
    int *bufferNow;
    MemoryBlock *plainData;

    source = 0;
    plainData = 0;
    if (!effect->dataSize) {
        return 0;
    }
    switch (*(u16 *)effect->format) {
    case 1:
        break;
    case 2:
        source = AllocateMemory(effect->dataSize, "C:\\lib\\src\\sound\\sound.cpp", 0x4a4);
        if (source) {
            ReadGameFilePart(effect->dataSize, (int)source, dataFile);
            MakePlainSoundFormat(effect->dataSize, (int)effect->format, (PlainSoundFormat *)plainFormat);
            if (!OpenSoundConverter((int)&converterUsed, (int)effect->format, (int)plainFormat, 0)) {
            } else {
                unpackedSize = GetPlainSoundSize(converterUsed, effect->dataSize);
                if (!unpackedSize) {
                } else {
                    if (effect->isLooping) {
                        plainData = AllocateMemory(unpackedSize, "C:\\lib\\src\\sound\\sound.cpp", 0x4b9);
                        if (plainData) {
                            PrepareSoundConversion(converterUsed, (SoundStream *)converterHeader, source, effect->dataSize, plainData, unpackedSize);
                            ConvertSoundPart(converterUsed, (int)converterHeader, 0);
                            ReleaseSoundConversion(converterUsed, (int)converterHeader);
                            CloseSoundConverter(converterUsed);
                        }
                        copySize = effect->loopEnd;
                        bufferNow = MakeSoundBuffer(copySize, (int)plainFormat);
                        if (bufferNow && LockSoundBuffer(bufferNow, copySize, (int)&lockedData, (int)&lockSizeLocal, 0, 0, 0)) {
                            memcpy(lockedData, (const void *)plainData, copySize);
                            UnlockSoundBuffer(bufferNow, (int)lockedData, copySize, 0, 0);
                        }
                    } else {
                        bufferNow = MakeSoundBuffer(unpackedSize, (int)plainFormat);
                        if (bufferNow && LockSoundBuffer(bufferNow, unpackedSize, (int)&lockedData, (int)&lockSizeLocal, 0, 0, 0)) {
                            PrepareSoundConversion(converterUsed, (SoundStream *)converterHeader, source, effect->dataSize, lockedData, unpackedSize);
                            ConvertSoundPart(converterUsed, (int)converterHeader, 0);
                            ReleaseSoundConversion(converterUsed, (int)converterHeader);
                            CloseSoundConverter(converterUsed);
                            UnlockSoundBuffer(bufferNow, (int)lockedData, unpackedSize, 0, 0);
                        }
                    }
                    if (source) {
                        FreeMemory((int)source, "C:\\lib\\src\\sound\\sound.cpp", 0x4e0);
                    }
                    if (plainData) {
                        FreeMemory((int)plainData, "C:\\lib\\src\\sound\\sound.cpp", 0x4e1);
                    }
                    return bufferNow;
                }
            }
        }
    }
    if (source) {
        FreeMemory((int)source, "C:\\lib\\src\\sound\\sound.cpp", 0x4e9);
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the table of all sound effects and opens the file with their data.
 * HOW: For each of the 750 effects audio.fmt holds 24 bytes about its place and loop, 18 bytes
 *      of format and, for the packed kind, some more. Each format gets memory of its own.
 *      audio.dat stays open.
 * Entry: nothing.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0073C2F9 ff7 LoadSoundEffectTable */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadSoundEffectTable(void)
{
    GameFile *formatFile;
    u16 formatStart;
    int samplesPerSecondWord;
    int byteRate;
    int curBlockAndBits;
    s16 storedExtraSizeWord;
    u16 thisExtraSize;
    int dataPath[32];
    int i;
    PackedSoundFormat *format;
    int formatPath[32];

    if (&soundDirectory) {
        strcpy((char *)formatPath, (const char *)&soundDirectory);
        strcat((char *)formatPath, (const char *)"\\audio.fmt");
        strcpy((char *)dataPath, (const char *)&soundDirectory);
        strcat((char *)dataPath, (const char *)"\\audio.dat");
    } else {
        strcpy((char *)formatPath, (const char *)"audio.fmt");
        strcpy((char *)dataPath, (const char *)"audio.dat");
    }
    formatFile = (GameFile *)OpenGameFile(0, formatPath);
    if (!formatFile) {
        return 0;
    }
    soundDataFile = (GameFile *)OpenGameFile(0, dataPath);
    if (!soundDataFile) {
        return 0;
    }
    for (i = 0; i < 750; i++) {
        thisExtraSize = 0;
        ReadGameFilePart(24, i * 28 + (int)&soundEffects[0].dataSize, formatFile);
        ReadGameFilePart(18, (int)&formatStart, formatFile);
        if (formatStart == 2) {
            thisExtraSize = storedExtraSizeWord;
        }
        format = (PackedSoundFormat *)AllocateMemory(thisExtraSize + 18, "C:\\lib\\src\\sound\\sound.cpp", 0x515);
        if (!format) {
            return 0;
        }
        *(Block16 *)format = *(Block16 *)&formatStart;
        format->extraSize = thisExtraSize;
        if (thisExtraSize) {
            ReadGameFilePart(thisExtraSize, (int)format + 18, formatFile);
        }
        soundEffects[i].format = format;
    }
    CloseGameFile(formatFile);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts the timer that feeds a long effect.
 * HOW: Calls the routine every 80 milliseconds. Does nothing if the timer runs.
 * Entry: nothing.
 * Exit: returns 1 if the timer runs, else 0. */
/* @implements 0x0073C5C4 ff7 StartEffectStreamTimer */
int StartEffectStreamTimer(void)
{
    if (effectStreamTimerOn) {
        return 1;
    }
    effectStreamTimerBusy = 0;
    effectStreamTimer = timeSetEvent(80, 5, (int)RunEffectStreamTimer, 0, 1);
    effectStreamTimerOn = effectStreamTimer != 0;
    return effectStreamTimerOn;
}

/* WHAT IT DOES: Stops the timer that feeds a long effect.
 * HOW: Ends the timer, if there is one, and clears its marks.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073C611 ff7 StopEffectStreamTimer */
void StopEffectStreamTimer(void)
{
    if (effectStreamTimer) {
        timeKillEvent(effectStreamTimer);
        effectStreamTimer = 0;
    }
    effectStreamTimerOn = 0;
}

/* WHAT IT DOES: Feeds the long effect; the system calls it every 80 milliseconds.
 * HOW: Leaves at once if the last call has not ended. The timer is stopped when the effect is
 *      over or no longer open.
 * Entry: five values of the system that are not used.
 * Exit: nothing. */
/* @implements 0x0073C63F ff7 RunEffectStreamTimer */
void __stdcall RunEffectStreamTimer(int timer, int message, int user, int value1, int value2)
{
    if (InterlockedExchange((int)&effectStreamTimerBusy, 1)) {
    } else {
        EnterCriticalSection((int)effectStreamLock);
        if (effectStream) {
            if (FeedSoundStream((SoundStream *)&effectStream)) {
                StopEffectStreamTimer();
            }
        } else {
            StopEffectStreamTimer();
        }
        LeaveCriticalSection((int)effectStreamLock);
        InterlockedExchange((int)&effectStreamTimerBusy, 0);
    }
}

/* WHAT IT DOES: Starts the timer that feeds the music from a wave file.
 * HOW: Asks the system for timers that are exact to 80 milliseconds and calls the routine that
 *      often. Does nothing if the timer runs.
 * Entry: nothing.
 * Exit: returns 1 if the timer runs, else 0. */
/* @implements 0x0073C6A2 ff7 StartWaveMusicTimer */
int StartWaveMusicTimer(void)
{
    if (waveMusicTimerOn) {
        return 1;
    }
    if (timeBeginPeriod(80) == 97) {
        return 0;
    }
    waveMusicTimerBusy = 0;
    waveMusicTimer = timeSetEvent(80, 5, (int)RunWaveMusicTimer, 0, 1);
    waveMusicTimerOn = waveMusicTimer != 0;
    return waveMusicTimerOn;
}

/* WHAT IT DOES: Stops the timer that feeds the music from a wave file.
 * HOW: Ends the timer and gives the timer setting back. The timer's number is not cleared, so a
 *      second call ends it again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073C700 ff7 StopWaveMusicTimer */
void StopWaveMusicTimer(void)
{
    if (waveMusicTimer) {
        timeKillEvent(waveMusicTimer);
        timeEndPeriod(80);
    }
    waveMusicTimerOn = 0;
}

/* WHAT IT DOES: Feeds the music from a wave file; the system calls it every 80 milliseconds.
 * HOW: Leaves at once if the last call has not ended. The timer is stopped when the piece is
 *      over or no longer open.
 * Entry: five values of the system that are not used.
 * Exit: nothing. */
/* @implements 0x0073C72C ff7 RunWaveMusicTimer */
void __stdcall RunWaveMusicTimer(int timer, int message, int user, int value1, int value2)
{
    if (InterlockedExchange((int)&waveMusicTimerBusy, 1)) {
    } else {
        EnterCriticalSection((int)waveMusicLock);
        if (waveMusicStream) {
            if (FeedSoundStream((SoundStream *)&waveMusicStream)) {
                StopWaveMusicTimer();
            }
        } else {
            StopWaveMusicTimer();
        }
        LeaveCriticalSection((int)waveMusicLock);
        InterlockedExchange((int)&waveMusicTimerBusy, 0);
    }
}

/* WHAT IT DOES: Sets up a stream of packed sound and fills its first buffers.
 * HOW: Makes the converter and buffers for whole blocks of the packed format; a part is about
 *      22,050 bytes. A sound that loops, unless it is music, is unpacked at once and its loop
 *      is repeated up to the end of the buffer. Any other sound gets a small buffer of four
 *      parts: three parts are read and converted now, and one more is made ready. Only the
 *      packed format is handled. The test of the new sound buffer looks at the record and not
 *      at the buffer, so it never fails.
 * Entry: the stream, the open file.
 * Exit: returns 1 if the stream can be played, else 0. */
/* @implements 0x0073C78F ff7 PrepareSoundStream */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int PrepareSoundStream(SoundStream *stream, GameFile *file)
{
    int partBytes;
    int index;
    int copySize;
    int theSpaceLeft;
    int ownLoopSize;
    int unpackedSize;
    int bufferFormat[5];
    int blockCount;
    int oneIsReady;
    int readCount;
    int thisReadSize;
    int thisFirstPartCount;

    oneIsReady = 0;
    thisFirstPartCount = 3;
    switch (stream->effect->format->formatTag) {
    case 1:
        break;
    case 2:
        MakePlainSoundFormat(stream->effect->dataSize, (int)stream->effect->format, (PlainSoundFormat *)bufferFormat);
        if (!OpenSoundConverter((int)stream + 68, (int)stream->effect->format, (int)bufferFormat, 0)) {
        } else {
            blockCount = 0x5622 / stream->effect->format->blockSize;
            if (0x5622 % stream->effect->format->blockSize) {
                blockCount++;
            }
            stream->partSize = blockCount * stream->effect->format->blockSize;
            stream->bufferSize = stream->partSize * 4;
            if (stream->streamKind != 1 && (stream->effect->isLooping && stream->effect->loopStart)) {
                ownLoopSize = stream->effect->loopEnd - stream->effect->loopStart;
                if (ownLoopSize < stream->partSize) {
                    stream->partSize = ownLoopSize * (stream->partSize / ownLoopSize);
                } else {
                    stream->partSize = ownLoopSize;
                }
                stream->bufferSize = stream->partSize * 2;
                while (stream->bufferSize < stream->effect->loopEnd) {
                    stream->bufferSize += stream->partSize;
                }
                stream->packedSize = stream->effect->dataSize;
                stream->effect->loopFilePlace = GetGameFilePosition(file);
                stream->packedData = (int)AllocateMemory(stream->packedSize, "C:\\lib\\src\\sound\\sound.cpp", 0x5d6);
                if (!stream->packedData) {
                    break;
                } else {
                    stream->plainData = (int)AllocateMemory(stream->bufferSize, "C:\\lib\\src\\sound\\sound.cpp", 0x5d9);
                    if (!stream->plainData) {
                        break;
                    } else {
                        stream->soundBuffer = MakeSoundBuffer(stream->bufferSize, (int)bufferFormat);
                        if (!stream) {
                            break;
                        } else {
                            oneIsReady = 1;
                            PrepareSoundConversion(stream->converter, (SoundStream *)((int)stream + 72), (MemoryBlock *)stream->packedData, stream->packedSize, (MemoryBlock *)stream->plainData, stream->bufferSize);
                            readCount = ReadGameFilePart(stream->packedSize, stream->packedData, file);
                            ConvertSoundPart(stream->converter, (int)stream + 72, 0);
                            ReleaseSoundConversion(stream->converter, (int)stream + 72);
                            CloseSoundConverter(stream->converter);
                            WriteSoundBuffer((MemoryBlock *)stream->plainData, stream->effect->loopEnd, stream->soundBuffer, 0, stream->effect->loopEnd);
                            stream->writePlace = stream->effect->loopEnd;
                            theSpaceLeft = stream->bufferSize - stream->writePlace;
                            stream->bytesLeft = stream->effect->loopEnd;
                            while (theSpaceLeft) {
                                copySize = ownLoopSize;
                                if (theSpaceLeft < copySize) {
                                    copySize = theSpaceLeft;
                                    stream->bytesLeft = ownLoopSize - theSpaceLeft;
                                }
                                WriteSoundBuffer((MemoryBlock *)(stream->plainData + stream->effect->loopStart), copySize, stream->soundBuffer, stream->writePlace, copySize);
                                theSpaceLeft -= copySize;
                                stream->writePlace += copySize;
                            }
                        }
                    }
                }
            } else {
                unpackedSize = GetPlainSoundSize(stream->converter, stream->effect->dataSize);
                if (!unpackedSize) {
                } else {
                    stream->packedSize = GetPackedSoundSize(stream->converter, stream->partSize);
                    if (!stream->packedSize) {
                    } else {
                        if (stream->packedSize > stream->effect->dataSize) {
                            stream->packedSize = stream->effect->dataSize;
                            stream->isLastPart = 1;
                        }
                        stream->packedData = (int)AllocateMemory(stream->packedSize, "C:\\lib\\src\\sound\\sound.cpp", 0x61e);
                        if (!stream->packedData) {
                        } else {
                            stream->plainData = (int)AllocateMemory(stream->partSize, "C:\\lib\\src\\sound\\sound.cpp", 0x622);
                            if (!stream->plainData) {
                            } else {
                                stream->soundBuffer = MakeSoundBuffer(stream->bufferSize, (int)bufferFormat);
                                if (stream) {
                                    PrepareSoundConversion(stream->converter, (SoundStream *)((int)stream + 72), (MemoryBlock *)stream->packedData, stream->packedSize, (MemoryBlock *)stream->plainData, stream->partSize);
                                    if (stream->effect->isLooping) {
                                        stream->effect->loopFilePlace = 0;
                                    }
                                    for (index = 0; index < thisFirstPartCount; index++) {
                                        thisReadSize = stream->packedSize;
                                        if (stream->bytesLeft < stream->packedSize) {
                                            thisReadSize = stream->bytesLeft;
                                            memset((void *)(stream->packedData + thisReadSize), 0, stream->packedSize - thisReadSize);
                                            stream->isLastPart = 1;
                                        }
                                        stream->partFilePlace = GetGameFilePosition(file);
                                        readCount = ReadGameFilePart(thisReadSize, stream->packedData, file);
                                        stream->bytesLeft -= readCount;
                                        ConvertSoundPart(stream->converter, (int)stream + 72, 0);
                                        partBytes = stream->convertedSize;
                                        WriteSoundBuffer((MemoryBlock *)stream->plainData, partBytes, stream->soundBuffer, stream->writePlace, partBytes);
                                        stream->convertedTotal += partBytes;
                                        stream->writePlace += partBytes;
                                        stream->bytesToPlay += partBytes;
                                        if (stream->effect->isLooping && (stream->convertedTotal >= stream->effect->loopStart && !stream->effect->loopFilePlace)) {
                                            stream->effect->loopFilePlace = stream->partFilePlace;
                                            stream->loopSkip = stream->effect->loopStart - (stream->convertedTotal - partBytes);
                                            stream->loopPartTotal = stream->convertedTotal - partBytes;
                                        }
                                        if (stream->isLastPart) {
                                            stream->hasDataEnded = 1;
                                            stream->bytesToPlay = stream->writePlace;
                                            ReleaseSoundConversion(stream->converter, (int)stream + 72);
                                            CloseSoundConverter(stream->converter);
                                            break;
                                        }
                                    }
                                    thisReadSize = stream->packedSize;
                                    if (stream->bytesLeft < stream->packedSize) {
                                        thisReadSize = stream->bytesLeft;
                                        memset((void *)(stream->packedData + thisReadSize), 0, stream->packedSize - thisReadSize);
                                        stream->isLastPart = 1;
                                    }
                                    stream->partFilePlace = GetGameFilePosition(file);
                                    readCount = ReadGameFilePart(thisReadSize, stream->packedData, file);
                                    stream->bytesLeft -= readCount;
                                    ConvertSoundPart(stream->converter, (int)stream + 72, 0);
                                    oneIsReady = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return oneIsReady;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Closes a stream of sound.
 * HOW: Marks it as not playing and frees its sound buffer and its two pieces of memory. The
 *      converter is left to the caller.
 * Entry: the stream.
 * Exit: nothing. */
/* @implements 0x0073CEFD ff7 CloseSoundStream */
void CloseSoundStream(SoundStream *stream)
{
    stream->isPlaying = 0;
    if (stream->soundBuffer) {
        ReleaseSoundBuffer(stream->soundBuffer);
        stream->soundBuffer = 0;
    }
    if (stream->packedData) {
        FreeMemory(stream->packedData, "C:\\lib\\src\\sound\\sound.cpp", 0x692);
        stream->packedData = 0;
    }
    if (stream->plainData) {
        FreeMemory(stream->plainData, "C:\\lib\\src\\sound\\sound.cpp", 0x698);
        stream->plainData = 0;
    }
}

/* WHAT IT DOES: Opens a long sound effect as a stream.
 * HOW: Clears the stream's counters, takes place, size and loop from the table of effects, goes
 *      to its data in the file and fills the first buffers.
 * Entry: number of the effect, 1 to 749, the stream.
 * Exit: returns 1 if the stream can be played, else 0. */
/* @implements 0x0073CF83 ff7 OpenEffectStream */
int OpenEffectStream(int effectNumber, SoundStream *stream)
{
    int isReady;

    isReady = 0;
    if (effectNumber > 0 && effectNumber < 750) {
        stream->soundBuffer = 0;
        stream->effect = &soundEffects[effectNumber - 1];
        stream->hasDataEnded = 0;
        stream->bytesLeft = stream->effect->dataSize;
        stream->writePlace = 0;
        stream->lastPlayPlace = 0;
        stream->isLastPart = 0;
        stream->bytesToPlay = 0;
        stream->streamKind = 0;
        stream->mustClose = 0;
        stream->isLooping = stream->effect->isLooping;
        stream->mustSkipToLoop = 0;
        stream->convertedTotal = 0;
        stream->isPaused = 0;
        SeekGameFile(soundDataFile, stream->effect->filePlace);
        isReady = PrepareSoundStream(stream, soundDataFile);
    }
    return isReady;
}

/* WHAT IT DOES: Opens the wave file of a piece of music as a stream.
 * HOW: Frees the format and closes the file of the last piece, opens the file whose path was
 *      put together before, reads its head and fills the first buffers.
 * Entry: nothing.
 * Exit: returns 1 if the stream can be played, else 0. */
/* @implements 0x0073D084 ff7 OpenWaveMusicStream */
int OpenWaveMusicStream(void)
{
    SoundStream *stream;
    int result;

    result = 0;
    stream = (SoundStream *)&waveMusicStream;
    if (waveMusicFormat) {
        FreeMemory(waveMusicFormat, "C:\\lib\\src\\sound\\sound.cpp", 0x6c2);
    }
    waveMusicFormat = 0;
    if (waveMusicFile) {
        CloseGameFile((void *)waveMusicFile);
        waveMusicFile = 0;
    }
    waveMusicFile = (int)OpenGameFile(0, waveMusicPath);
    if (!waveMusicFile) {
        return 0;
    }
    stream->effect = (SoundEffect *)waveMusicSound;
    if (!ReadWaveMusicHeader(stream->effect)) {
        CloseGameFile((void *)waveMusicFile);
        return 0;
    }
    stream->soundBuffer = 0;
    stream->hasDataEnded = 0;
    stream->bytesLeft = stream->effect->dataSize;
    stream->writePlace = 0;
    stream->lastPlayPlace = 0;
    stream->isLastPart = 0;
    stream->convertedTotal = 0;
    stream->bytesToPlay = 0;
    stream->streamKind = 1;
    stream->mustClose = 0;
    stream->isLooping = stream->effect->isLooping;
    stream->mustSkipToLoop = 0;
    stream->convertedTotal = 0;
    result = PrepareSoundStream(stream, (GameFile *)waveMusicFile);
    return result;
}

/* WHAT IT DOES: Moves a stream of packed sound on by one part.
 * HOW: Writes the part that is ready into the sound buffer. At the end of the data a looping
 *      sound goes back to its loop's start in the file and leaves out what lies before it; any
 *      other sound is closed. Then the next part is read and converted.
 * Entry: the stream, the open file.
 * Exit: returns the count of bytes written. The place in the sound buffer is moved on and goes
 *        round. For the plain format the count is never set. */
/* @implements 0x0073D1F1 ff7 AdvanceSoundStream */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int AdvanceSoundStream(SoundStream *stream, GameFile *file)
{
    MemoryBlock *partData;
    int readCountWord;
    int bytesToRead;
    int newBytes;
    int writtenBytes;

    switch (*(u16 *)stream->effect->format) {
    case 1:
        break;
    case 2:
        partData = (MemoryBlock *)stream->plainData;
        newBytes = stream->convertedSize;
        writtenBytes = newBytes;
        stream->convertedTotal += newBytes;
        if (!stream->effect->loopFilePlace && stream->convertedTotal >= stream->effect->loopStart) {
            stream->effect->loopFilePlace = stream->partFilePlace;
            stream->loopSkip = stream->effect->loopStart - (stream->convertedTotal - newBytes);
            stream->loopPartTotal = stream->convertedTotal - newBytes;
        }
        if (stream->isLooping) {
            if (stream->isLastPart) {
                writtenBytes = stream->effect->loopEnd - (stream->convertedTotal - newBytes);
            }
            if (stream->mustSkipToLoop) {
                writtenBytes = newBytes - stream->loopSkip;
                *(int *)&partData += stream->loopSkip;
                stream->mustSkipToLoop = 0;
            }
        }
        WriteSoundBuffer(partData, newBytes, stream->soundBuffer, stream->writePlace, writtenBytes);
        stream->bytesToPlay += writtenBytes;
        if (stream->isLastPart) {
            ReleaseSoundConversion(stream->converter, (int)stream + 72);
            if (stream->isLooping) {
                SeekGameFile(file, stream->effect->loopFilePlace);
                stream->bytesLeft = stream->effect->dataSize - (stream->effect->loopFilePlace - stream->effect->filePlace);
                stream->isLastPart = 0;
                stream->convertedTotal = stream->loopPartTotal;
                stream->mustSkipToLoop = 1;
                PrepareSoundConversion(stream->converter, (SoundStream *)((int)stream + 72), (MemoryBlock *)stream->packedData, stream->packedSize, (MemoryBlock *)stream->plainData, stream->partSize);
            } else {
                CloseSoundConverter(stream->converter);
                stream->hasDataEnded = 1;
                break;
            }
        }
        bytesToRead = stream->packedSize;
        if (stream->bytesLeft < stream->packedSize) {
            bytesToRead = stream->bytesLeft;
            memset((void *)(stream->packedData + bytesToRead), 0, stream->packedSize - bytesToRead);
        }
        stream->partFilePlace = GetGameFilePosition(file);
        readCountWord = ReadGameFilePart(bytesToRead, stream->packedData, file);
        stream->bytesLeft -= readCountWord;
        if (!stream->bytesLeft) {
            stream->isLastPart = 1;
        }
        ConvertSoundPart(stream->converter, (int)stream + 72, 0);
    }
    stream->writePlace += writtenBytes;
    if (stream->writePlace >= stream->bufferSize) {
        stream->writePlace -= stream->bufferSize;
    }
    return writtenBytes;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Copies sound into a sound buffer and fills the rest of the part with silence.
 * HOW: Locks the part, which comes back as two pieces if it goes over the buffer's end, and
 *      copies the data into both. If the data ends inside the first of two pieces the sizes go
 *      wrong; that case is not caught.
 * Entry: the data, its size, the sound buffer, the start in it, the number of bytes to write.
 * Exit: nothing. */
/* @implements 0x0073D517 ff7 WriteSoundBuffer */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void WriteSoundBuffer(MemoryBlock *source, int sourceSize, int *buffer, int start, int writeSize)
{
    int address2;
    int address1Now;
    int size2;
    int size1;

    if (!sourceSize && !writeSize) {
    } else {
        if (!CheckDirectSoundResult(((Com11_7 *)buffer)->m11(start, writeSize, (int)&address1Now, (int)&size1, (int)&address2, (int)&size2, 0), "C:\\lib\\src\\sound\\sound.cpp", 0x773)) {
        } else {
            if (sourceSize < writeSize) {
                if (size1 >= writeSize) {
                    memcpy((void *)address1Now, (const void *)source, sourceSize);
                    memset((void *)(address1Now + sourceSize), 0, writeSize - sourceSize);
                    if (address2) {
                        memset((void *)address2, 0, size2);
                    }
                } else {
                    memcpy((void *)address1Now, (const void *)source, size1);
                    if (address2) {
                        memcpy((void *)address2, (const void *)((int)source + size1), sourceSize - size1);
                        memset((void *)(address2 + (sourceSize - size1)), 0, writeSize - sourceSize);
                    }
                }
            } else {
                memcpy((void *)address1Now, (const void *)source, size1);
                if (address2) {
                    memcpy((void *)address2, (const void *)((int)source + size1), size2);
                }
            }
            CheckDirectSoundResult(((Com19_4 *)buffer)->m19(address1Now, size1, address2, size2), "C:\\lib\\src\\sound\\sound.cpp", 0x791);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the head of a piece's wave file.
 * HOW: Looks for the marks of a wave file and its format. For the packed kind the extra bytes
 *      of the format are read too, and the chunk that follows is read past. Then it keeps place
 *      and size of the data and goes through the chunks behind it for the one with the loop.
 *      The loop's samples become bytes: for the packed kind of the unpacked sound, two bytes
 *      for each channel. At the end the file stands at its data.
 * Entry: the record that is filled.
 * Exit: returns 1 if the file can be played, else 0. */
/* @implements 0x0073D6A0 ff7 ReadWaveMusicHeader */
int ReadWaveMusicHeader(SoundEffect *soundArg)
{
    int sampleBytesHeld;
    int fileSize;
    u16 extraBytes;
    int fileMark;
    int chunkId;
    int chunkSize;
    u16 thisFormatTag;
    int theSampleRate;
    int myByteRate;
    int blockAndBits;
    WaveLoopChunk *chunkData;

    extraBytes = 0;
    chunkData = 0;
    if (waveMusicFile) {
        ReadGameFilePart(4, (int)&fileMark, (GameFile *)waveMusicFile);
        if (fileMark != 0x46464952) {
            return 0;
        }
        ReadGameFilePart(4, (int)&fileSize, (GameFile *)waveMusicFile);
        fileSize += 4;
        ReadGameFilePart(4, (int)&fileMark, (GameFile *)waveMusicFile);
        if (fileMark != 0x45564157) {
            return 0;
        }
        ReadGameFilePart(4, (int)&chunkId, (GameFile *)waveMusicFile);
        if (chunkId != 0x20746d66) {
            return 0;
        }
        ReadGameFilePart(4, (int)&chunkSize, (GameFile *)waveMusicFile);
        ReadGameFilePart(16, (int)&thisFormatTag, (GameFile *)waveMusicFile);
        switch (thisFormatTag) {
        case 1:
            soundArg->format = (PackedSoundFormat *)AllocateMemory(18, "C:\\lib\\src\\sound\\sound.cpp", 0x7b4);
            if (soundArg->format) {
                break;
            }
            return 0;
        case 2:
            ReadGameFilePart(2, (int)&extraBytes, (GameFile *)waveMusicFile);
            soundArg->format = (PackedSoundFormat *)AllocateMemory(extraBytes + 18, "C:\\lib\\src\\sound\\sound.cpp", 0x7bb);
            if (!soundArg->format) {
                return 0;
            }
            soundArg->format->extraSize = extraBytes;
            ReadGameFilePart(extraBytes, (int)soundArg->format + 18, (GameFile *)waveMusicFile);
            ReadGameFilePart(4, (int)&chunkId, (GameFile *)waveMusicFile);
            ReadGameFilePart(4, (int)&chunkSize, (GameFile *)waveMusicFile);
            chunkData = (WaveLoopChunk *)AllocateMemory(chunkSize, "C:\\lib\\src\\sound\\sound.cpp", 0x7c2);
            if (chunkData) {
                ReadGameFilePart(chunkSize, (int)chunkData, (GameFile *)waveMusicFile);
            }
            FreeMemory((int)chunkData, "C:\\lib\\src\\sound\\sound.cpp", 0x7c6);
        }
        *(Block16 *)soundArg->format = *(Block16 *)&thisFormatTag;
        ReadGameFilePart(4, (int)&chunkId, (GameFile *)waveMusicFile);
        if (chunkId != 0x61746164) {
            return 0;
        }
        ReadGameFilePart(4, (int)&chunkSize, (GameFile *)waveMusicFile);
        soundArg->dataSize = chunkSize;
        soundArg->filePlace = GetGameFilePosition((GameFile *)waveMusicFile);
        SeekGameFile((GameFile *)waveMusicFile, soundArg->filePlace + chunkSize);
        soundArg->isLooping = 0;
        while (ReadGameFilePart(4, (int)&chunkId, (GameFile *)waveMusicFile)) {
            ReadGameFilePart(4, (int)&chunkSize, (GameFile *)waveMusicFile);
            chunkData = (WaveLoopChunk *)AllocateMemory(chunkSize, "C:\\lib\\src\\sound\\sound.cpp", 0x7d8);
            ReadGameFilePart(chunkSize, (int)chunkData, (GameFile *)waveMusicFile);
            if (chunkId == 0x6c706d73) {
                soundArg->isLooping = 1;
                soundArg->loopFilePlace = chunkData->loopStart;
                soundArg->loopEnd = chunkData->loopEnd;
                switch (soundArg->format->formatTag) {
                case 1:
                    soundArg->loopFilePlace = soundArg->format->blockSize * soundArg->loopFilePlace;
                    break;
                case 2:
                    sampleBytesHeld = soundArg->format->channelCount * 2;
                    soundArg->loopStart = soundArg->loopFilePlace * sampleBytesHeld;
                    soundArg->loopEnd *= sampleBytesHeld;
                    soundArg->loopFilePlace = 0;
                }
            }
            FreeMemory((int)chunkData, "C:\\lib\\src\\sound\\sound.cpp", 0x7f1);
        }
        SeekGameFile((GameFile *)waveMusicFile, soundArg->filePlace);
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Plays a piece of music from a wave file.
 * HOW: Leaves at once if sound is off, the number is not 1 to 98, or the piece is already
 *      playing. Pieces 1 and 2 are the same music, so one does not take the other's place. The
 *      running music is stopped, the file's path is put together and opened, the volume is set
 *      and the stream started. In a cross fade the volume then comes up to full.
 * Entry: number of the piece, one value that is not used.
 * Exit: the piece plays, or its stream is closed again. */
/* @implements 0x0073DA7D ff7 PlayWaveMusic */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void PlayWaveMusic(int pieceNumber, int option)
{
    int scaledVolume;

    if (!soundReady || (pieceNumber > 98 || pieceNumber <= 0)) {
        return;
    }
    switch (pieceNumber) {
    case 1:
        musicPieceOneAsked = 1;
        if (waveMusicPlaying && waveMusicPiece == 2) {
            return;
        }
        break;
    case 2:
        if (waveMusicPlaying && waveMusicPiece == 1) {
            return;
        }
    }
    if (waveMusicPlaying && waveMusicPiece == pieceNumber) {
        LogText("song is already playing...\n");
    } else {
        StopWaveMusicTimer();
        CloseWaveMusicStream();
        waveMusicPiece = pieceNumber;
        if (!waveMusicNames[pieceNumber]) {
            return;
        }
        if (&musicDirectory) {
            strcpy(waveMusicPath, (const char *)&musicDirectory);
            strcat(waveMusicPath, (const char *)"\\");
            strcat(waveMusicPath, (const char *)waveMusicNames[pieceNumber]);
        } else {
            strcpy(waveMusicPath, (const char *)waveMusicNames[pieceNumber]);
        }
        strcat(waveMusicPath, (const char *)".wav");
        if (OpenWaveMusicStream()) {
            waveMusicStopsAfterFade = 0;
            scaledVolume = waveMusicMasterVolume * waveMusicVolume / 100;
            scaledVolume = scaledVolume;
            SetSoundBufferVolume(waveMusicStream, soundVolumeTable[scaledVolume]);
            waveMusicPlaying = 1;
            if (waveMusicCrossFadeOn) {
                waveMusicCrossFadeOn = 0;
                FadeWaveMusicVolumeTo(127, waveMusicCrossFadeTime);
            }
            PlaySoundBuffer(waveMusicStream, 1);
            StartWaveMusicTimer();
        } else {
            CloseSoundStream((SoundStream *)&waveMusicStream);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Stops the music from a wave file.
 * HOW: Stops the timer, closes the stream and the file and drops a fade's plans for a new piece
 *      or a stop.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073DCAD ff7 StopWaveMusic */
void StopWaveMusic(void)
{
    if (!soundReady) {
        return;
    }
    StopWaveMusicTimer();
    CloseWaveMusicStream();
    waveMusicCrossFadeOn = 0;
    waveMusicStopsAfterFade = 0;
    if (waveMusicFile) {
        CloseGameFile((void *)waveMusicFile);
        waveMusicFile = 0;
    }
}

/* WHAT IT DOES: Tells whether music from a wave file is running.
 * HOW: Returns the mark inside the stream. A paused piece still counts.
 * Entry: nothing.
 * Exit: returns 1 or 0. */
/* @implements 0x0073DCFC ff7 IsWaveMusicPlaying */
int IsWaveMusicPlaying(void)
{
    if (!soundReady) {
        return 0;
    }
    return waveMusicPlaying;
}

/* WHAT IT DOES: Pauses the music from a wave file.
 * HOW: Sets the mark that keeps the timer from feeding it and stops the buffer where it stands.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073DD13 ff7 PauseWaveMusic */
void PauseWaveMusic(void)
{
    if (!soundReady) {
    } else {
        EnterCriticalSection((int)waveMusicLock);
        if (waveMusicStream) {
            waveMusicPaused = 1;
            StopSoundBuffer(waveMusicStream);
        }
        LeaveCriticalSection((int)waveMusicLock);
    }
}

/* WHAT IT DOES: Lets paused music from a wave file go on.
 * HOW: Plays the buffer on and clears the mark.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073DD5A ff7 ResumeWaveMusic */
void ResumeWaveMusic(void)
{
    if (!soundReady) {
    } else {
        EnterCriticalSection((int)waveMusicLock);
        if (waveMusicStream) {
            PlaySoundBuffer(waveMusicStream, 1);
            waveMusicPaused = 0;
        }
        LeaveCriticalSection((int)waveMusicLock);
    }
}

/* WHAT IT DOES: Sets the volume of all sound channels.
 * HOW: Goes through the five channels.
 * Entry: the volume, 0 to 127.
 * Exit: nothing. */
/* @implements 0x0073DDA3 ff7 SetAllChannelVolumes */
void SetAllChannelVolumes(u8 volume)
{
    int channelNumber;

    for (channelNumber = 1; channelNumber <= 5; channelNumber++) {
        SetSoundChannelVolume(volume, channelNumber);
    }
}

/* WHAT IT DOES: Moves the volume of all sound channels over a time.
 * HOW: Goes through the five channels.
 * Entry: the volume, 0 to 127, the time in 60ths of a second.
 * Exit: nothing. */
/* @implements 0x0073DDD5 ff7 SlideAllChannelVolumes */
void SlideAllChannelVolumes(u8 volume, u8 slideTime)
{
    int channelNumber;

    for (channelNumber = 1; channelNumber <= 5; channelNumber++) {
        SlideSoundChannelVolume(volume, channelNumber, slideTime);
    }
}

/* WHAT IT DOES: Sets the volume of one sound channel.
 * HOW: Holds it to 127, scales it by the player's volume and keeps the scaled value in the
 *      channel. A running slide ends. Channel 1 also sets the long effect.
 * Entry: the volume, number of the channel from 1.
 * Exit: nothing. */
/* @implements 0x0073DE0B ff7 SetSoundChannelVolume */
void SetSoundChannelVolume(u8 volume, int channelNumber)
{
    int channelIndex;
    int logText[32];

    if (!soundReady) {
    } else {
        if (volume > 127) {
            volume = 127;
        }
        if (channelNumber < 1 || channelNumber > 5) {
        } else {
            channelIndex = channelNumber - 1;
            volume = effectsMasterVolume * volume / 100;
            soundChannels[channelIndex].isVolumeMoving = 0;
            soundChannels[channelIndex].volume = volume;
            soundChannels[channelIndex].targetVolume = volume;
            if (!channelIndex) {
                EnterCriticalSection((int)effectStreamLock);
                if (effectStream) {
                    SetSoundBufferVolume(effectStream, soundVolumeTable[volume]);
                }
                LeaveCriticalSection((int)effectStreamLock);
            }
            if (soundChannels[channelIndex].soundBuffer) {
                SetSoundBufferVolume(soundChannels[channelIndex].soundBuffer, soundVolumeTable[volume]);
            }
            if (soundChannels[channelIndex].loopBuffer) {
                SetSoundBufferVolume(soundChannels[channelIndex].loopBuffer, soundVolumeTable[volume]);
            }
            sprintf((int)logText, (int)"SET VOLUME %d: %d\n", channelNumber, volume);
            LogText((char *)logText);
        }
    }
}

/* WHAT IT DOES: Moves the volume of one sound channel over a time.
 * HOW: Works out the change for one second; the update does the rest. With no time the volume
 *      is set at once.
 * Entry: the volume, number of the channel from 1, the time in 60ths of a second.
 * Exit: nothing. */
/* @implements 0x0073DF9A ff7 SlideSoundChannelVolume */
void SlideSoundChannelVolume(u8 volume, int channelNumber, u8 slideTime)
{
    int channelIndex;
    int logText[32];
    int difference;

    if (!soundReady) {
    } else if (!slideTime) {
        SetSoundChannelVolume(volume, channelNumber);
    } else {
        if (volume > 127) {
            volume = 127;
        }
        if (channelNumber < 1 || channelNumber > 5) {
        } else {
            channelIndex = channelNumber - 1;
            if (soundChannels[channelIndex].volume != volume) {
                soundChannels[channelIndex].targetVolume = volume;
                soundChannels[channelIndex].volumeTime = 0;
                difference = volume - soundChannels[channelIndex].volume;
                soundChannels[channelIndex].volumeStep = (int)((float)difference / ((float)slideTime / 60.0));
                soundChannels[channelIndex].isVolumeMoving = 0;
                soundChangesOn = 1;
            }
            sprintf((int)logText, (int)"SET VOLUME TRANS %d: %d, step=%d\n", channelNumber, volume, slideTime);
            LogText((char *)logText);
        }
    }
}

/* WHAT IT DOES: Sets the left to right place of all sound channels.
 * HOW: Goes through the five channels.
 * Entry: the place: 0 left, 64 middle, 127 right.
 * Exit: nothing. */
/* @implements 0x0073E0F1 ff7 SetAllChannelPans */
void SetAllChannelPans(u8 pan)
{
    int channelNumber;

    for (channelNumber = 1; channelNumber <= 5; channelNumber++) {
        SetSoundChannelPan(pan, channelNumber);
    }
}

/* WHAT IT DOES: Moves the left to right place of all sound channels over a time.
 * HOW: Goes through the five channels.
 * Entry: the place, the time in 60ths of a second.
 * Exit: nothing. */
/* @implements 0x0073E123 ff7 SlideAllChannelPans */
void SlideAllChannelPans(u8 pan, u8 slideTime)
{
    int channelNumber;

    for (channelNumber = 1; channelNumber <= 5; channelNumber++) {
        SlideSoundChannelPan(pan, channelNumber, slideTime);
    }
}

/* WHAT IT DOES: Sets the left to right place of one sound channel.
 * HOW: Looks the place up in the table; the options may change left and right over. A running
 *      slide ends. Channel 1 also sets the long effect. The loop buffer is not moved.
 * Entry: the place: 0 left, 64 middle, 127 right; number of the channel from 1.
 * Exit: nothing. */
/* @implements 0x0073E159 ff7 SetSoundChannelPan */
void SetSoundChannelPan(u8 pan, int channelNumber)
{
    int channelIndex;

    if (!soundReady) {
    } else if (pan < 0 || pan > 127) {
    } else if (channelNumber < 1 || channelNumber > 5) {
    } else {
        channelIndex = channelNumber - 1;
        if (!channelIndex) {
            EnterCriticalSection((int)effectStreamLock);
            SetSoundBufferPan(effectStream, soundPanTable[pan] * soundPanSign);
            LeaveCriticalSection((int)effectStreamLock);
        }
        soundChannels[channelIndex].pan = pan;
        soundChannels[channelIndex].targetPan = pan;
        soundChannels[channelIndex].isPanMoving = 0;
        if (soundChannels[channelIndex].soundBuffer) {
            SetSoundBufferPan(soundChannels[channelIndex].soundBuffer, soundPanTable[pan] * soundPanSign);
        }
    }
}

/* WHAT IT DOES: Moves the left to right place of one sound channel over a time.
 * HOW: Works out the change for one second; the update does the rest. With no time the place is
 *      set at once.
 * Entry: the place, number of the channel from 1, the time in 60ths of a second.
 * Exit: nothing. */
/* @implements 0x0073E25E ff7 SlideSoundChannelPan */
void SlideSoundChannelPan(u8 pan, int channelNumber, u8 slideTime)
{
    int channelIndex;
    int difference;

    if (!soundReady) {
    } else if (!slideTime) {
        SetSoundChannelPan(pan, channelNumber);
    } else if (pan < 0 || pan > 127) {
    } else if (channelNumber < 1 || channelNumber > 5) {
    } else {
        channelIndex = channelNumber - 1;
        if (soundChannels[channelIndex].pan != pan) {
            soundChannels[channelIndex].targetPan = pan;
            soundChannels[channelIndex].panTime = 0;
            difference = pan - soundChannels[channelIndex].pan;
            soundChannels[channelIndex].panStep = (int)((float)difference / ((float)slideTime / 60.0));
            soundChannels[channelIndex].isPanMoving = 0;
            soundChangesOn = 1;
        }
    }
}

/* WHAT IT DOES: Sets the pitch of all sound channels.
 * HOW: Goes through the five channels.
 * Entry: the pitch, -128 to 127, 0 as recorded.
 * Exit: nothing. */
/* @implements 0x0073E36D ff7 SetAllChannelPitches */
void SetAllChannelPitches(u8 pitch)
{
    int channelNumber;

    for (channelNumber = 1; channelNumber <= 5; channelNumber++) {
        SetSoundChannelPitch(pitch, channelNumber);
    }
}

/* WHAT IT DOES: Moves the pitch of all sound channels over a time.
 * HOW: Goes through the five channels.
 * Entry: the pitch, -128 to 127, the time in 60ths of a second.
 * Exit: nothing. */
/* @implements 0x0073E39F ff7 SlideAllChannelPitches */
void SlideAllChannelPitches(u8 pitch, u8 slideTime)
{
    int channelNumber;

    for (channelNumber = 1; channelNumber <= 5; channelNumber++) {
        SlideSoundChannelPitch(pitch, channelNumber, slideTime);
    }
}

/* WHAT IT DOES: Sets the pitch of one sound channel.
 * HOW: Works out the frequency from the sample rate of the channel's effect. A running slide
 *      ends. Channel 1 also sets the long effect. The loop buffer is not changed.
 * Entry: the pitch, -128 to 127, 0 as recorded; number of the channel from 1.
 * Exit: nothing. */
/* @implements 0x0073E3D5 ff7 SetSoundChannelPitch */
void SetSoundChannelPitch(s8 pitch, int channelNumber)
{
    int channelIndex;
    int pitchValue;

    if (!soundReady) {
    } else {
        pitchValue = pitch;
        if (pitchValue < -128 || pitchValue > 127) {
        } else if (channelNumber < 1 || channelNumber > 5) {
        } else {
            channelIndex = channelNumber - 1;
            soundChannels[channelIndex].pitch = pitchValue;
            soundChannels[channelIndex].targetPitch = pitchValue;
            soundChannels[channelIndex].isPitchMoving = 0;
            pitchValue = GetPitchFrequency(pitchValue, soundChannels[channelIndex].baseFrequency);
            if (!channelIndex) {
                EnterCriticalSection((int)effectStreamLock);
                if (effectStream) {
                    SetSoundBufferFrequency(effectStream, pitchValue);
                }
                LeaveCriticalSection((int)effectStreamLock);
            }
            if (soundChannels[channelIndex].soundBuffer) {
                SetSoundBufferFrequency(soundChannels[channelIndex].soundBuffer, pitchValue);
            }
        }
    }
}

/* WHAT IT DOES: Moves the pitch of one sound channel over a time.
 * HOW: Works out the change for one second; the update does the rest. With no time the pitch is
 *      set at once.
 * Entry: the pitch, -128 to 127, number of the channel from 1, the time in 60ths of a second.
 * Exit: nothing. */
/* @implements 0x0073E4C9 ff7 SlideSoundChannelPitch */
void SlideSoundChannelPitch(s8 pitch, int channelNumber, u8 slideTime)
{
    int index;
    int pitchChange;
    int newPitch;

    if (!soundReady) {
    } else if (!slideTime) {
        SetSoundChannelPitch(pitch, channelNumber);
    } else {
        newPitch = pitch;
        if (newPitch < -128 || newPitch > 127) {
        } else if (channelNumber < 1 || channelNumber > 5) {
        } else {
            index = channelNumber - 1;
            if (soundChannels[index].pitch != newPitch) {
                soundChannels[index].targetPitch = newPitch;
                soundChannels[index].pitchTime = 0;
                pitchChange = newPitch - soundChannels[index].pitch;
                soundChannels[index].pitchStep = (int)((float)pitchChange / ((float)slideTime / 60.0));
                soundChannels[index].isPitchMoving = 0;
                soundChangesOn = 1;
            }
        }
    }
}

/* WHAT IT DOES: Works out the frequency at which a sound is played for a pitch.
 * HOW: Below 0 it goes down in a straight line to half the sample rate at -128, above 0 up to
 *      twice the sample rate at 127.
 * Entry: the pitch, the sample rate of the sound.
 * Exit: returns the samples per second. */
/* @implements 0x0073E5BA ff7 GetPitchFrequency */
int GetPitchFrequency(int pitch, int sampleRate)
{
    return pitch < 0 ? sampleRate + (int)((float)pitch / 128.0 * ((float)sampleRate / 2.0)) : sampleRate + (int)((float)pitch / 127.0 * (float)sampleRate);
}

/* WHAT IT DOES: Gives a sound channel its first settings.
 * HOW: Full volume and the pitch as recorded; no slide is left to do.
 * Entry: number of the channel from 1, left to right place, sample rate.
 * Exit: nothing. */
/* @implements 0x0073E607 ff7 ResetSoundChannel */
void ResetSoundChannel(int channelNumber, u8 pan, int sampleRate)
{
    SoundChannel *channel;

    channel = &soundChannels[channelNumber - 1];
    channel->targetVolume = 127;
    channel->volume = 127;
    channel->targetPan = pan;
    channel->pan = channel->targetPan;
    channel->targetPitch = 0;
    channel->pitch = 0;
    channel->baseFrequency = sampleRate;
}

/* WHAT IT DOES: Sets the directory of the effects' files.
 * HOW: Copies the path, or makes it empty for 0. Nothing in the program calls it.
 * Entry: the path, or 0.
 * Exit: nothing. */
/* @implements 0x0073E66B ff7 SetSoundDirectory */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetSoundDirectory(int directory)
{
    if (directory) {
        strcpy((char *)&soundDirectory, (const char *)directory);
    } else {
        soundDirectory = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Sets the directory of the music's files.
 * HOW: Copies the path, or makes it empty for 0. Nothing in the program calls it.
 * Entry: the path, or 0.
 * Exit: nothing. */
/* @implements 0x0073E6A8 ff7 SetMusicDirectory */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetMusicDirectory(int directory)
{
    if (directory) {
        strcpy((char *)&musicDirectory, (const char *)directory);
    } else {
        musicDirectory = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Changes from the running music to another piece from a wave file.
 * HOW: Piece 0 fades out and then stops. Pieces 1 and 2 are the same music, and the one that is
 *      running stays. The same piece again only gets its volume back. Otherwise the running
 *      piece fades down to 15 in half the time and the new one waits; if nothing is running the
 *      new one starts silent and comes up.
 * Entry: number of the piece, time of the change in 60ths of a second.
 * Exit: nothing. */
/* @implements 0x0073E6E5 ff7 CrossFadeWaveMusic */
void CrossFadeWaveMusic(int pieceNumber, int fadeTime)
{
    int logText[32];

    if (!soundReady) {
    } else {
        sprintf((int)logText, (int)"cross play music: %d\n", pieceNumber);
        LogText((char *)logText);
        if (pieceNumber > 98) {
        } else {
            waveMusicCrossFadeOn = 0;
            waveMusicStopsAfterFade = 0;
            *(int *)&waveMusicCrossFadeTime = fadeTime;
            if (!pieceNumber) {
                waveMusicStopsAfterFade = 1;
                FadeWaveMusicVolumeTo(0, waveMusicCrossFadeTime);
            } else {
                switch (pieceNumber) {
                case 1:
                    pieceNumber = waveMusicPiece == 2 ? 2 : 1;
                    break;
                case 2:
                    pieceNumber = waveMusicPiece != 1 ? 2 : 1;
                }
                if (waveMusicPlaying && waveMusicPiece == pieceNumber) {
                    FadeWaveMusicVolumeTo(127, waveMusicCrossFadeTime);
                } else {
                    waveMusicCrossFadeOn = 1;
                    if (waveMusicPlaying) {
                        waveMusicWaitingPiece = pieceNumber;
                        *(int *)&waveMusicCrossFadeTime /= 2;
                        FadeWaveMusicVolumeTo(15, waveMusicCrossFadeTime);
                    } else {
                        SetWaveMusicVolume(0);
                        PlayWaveMusic(pieceNumber, 0);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Sets the volume of the music from a wave file at once.
 * HOW: Ends a running fade and scales the volume by the player's volume.
 * Entry: the volume, 0 to 127.
 * Exit: nothing. */
/* @implements 0x0073E829 ff7 SetWaveMusicVolume */
void SetWaveMusicVolume(u8 volumeArg)
{
    int logText[32];

    if (!soundReady) {
    } else if (volumeArg < 0 || volumeArg > 127) {
    } else {
        sprintf((int)logText, (int)"set music volume: %d\n", volumeArg);
        LogText((char *)logText);
        waveMusicVolume = volumeArg;
        waveMusicTargetVolume = volumeArg;
        waveMusicFadeOn = 0;
        volumeArg = waveMusicMasterVolume * volumeArg / 100;
        volumeArg = volumeArg;
        EnterCriticalSection((int)waveMusicLock);
        if (waveMusicStream) {
            SetSoundBufferVolume(waveMusicStream, soundVolumeTable[volumeArg]);
        }
        LeaveCriticalSection((int)waveMusicLock);
    }
}

/* WHAT IT DOES: Changes the volume of the music from a wave file over a time.
 * HOW: Works out the change for one second and starts the fade with an update. With no time the
 *      volume is set at once.
 * Entry: the volume, 0 to 127, the time in 60ths of a second.
 * Exit: nothing. */
/* @implements 0x0073E910 ff7 FadeWaveMusicVolumeTo */
void FadeWaveMusicVolumeTo(u8 volumeArg, u8 fadeTime)
{
    int logText[32];

    if (!soundReady) {
    } else if (!fadeTime) {
        SetWaveMusicVolume(volumeArg);
    } else if (volumeArg < 0 || volumeArg > 127) {
    } else {
        sprintf((int)logText, (int)"set music volume trans: %d->%d, step=%d\n", waveMusicVolume, volumeArg, fadeTime);
        LogText((char *)logText);
        if (waveMusicVolume != volumeArg) {
            waveMusicTargetVolume = volumeArg;
            waveMusicFadeTime = 0;
            waveMusicFadeStep = (int)((float)(volumeArg - waveMusicVolume) / ((float)fadeTime / 60.0));
            waveMusicFadeOn = 0;
            soundChangesOn = 1;
            UpdateSound();
        }
    }
}

/* WHAT IT DOES: Fades the music from a wave file from one volume to another.
 * HOW: Sets the first volume at once and starts the fade to the second. With no time only the
 *      last volume is set.
 * Entry: the time in 60ths of a second, the first and the last volume, 0 to 127.
 * Exit: nothing. */
/* @implements 0x0073EA21 ff7 FadeWaveMusicVolumeBetween */
void FadeWaveMusicVolumeBetween(u8 fadeTime, u8 firstVolume, u8 lastVolume)
{
    int logText[32];

    if (!soundReady) {
    } else if (!fadeTime) {
        SetWaveMusicVolume(lastVolume);
    } else if (firstVolume < 0 || firstVolume > 127) {
    } else if (lastVolume < 0 || lastVolume > 127) {
    } else {
        sprintf((int)logText, (int)"fade music volume: %d->%d, step=%d\n", firstVolume, lastVolume, fadeTime);
        LogText((char *)logText);
        SetWaveMusicVolume(firstVolume);
        FadeWaveMusicVolumeTo(lastVolume, fadeTime);
    }
}

/* WHAT IT DOES: Does nothing; it stands behind the volume routines of the music, and what it
 *      was meant for is not known.
 * HOW: Empty. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073EAE8 ff7 DoNothingForWaveMusicA */
void DoNothingForWaveMusicA(void)
{
}

/* WHAT IT DOES: Does nothing; it stands behind the volume routines of the music, and what it
 *      was meant for is not known.
 * HOW: Empty. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073EAED ff7 DoNothingForWaveMusicB */
void DoNothingForWaveMusicB(void)
{
}

/* WHAT IT DOES: Does nothing; it stands behind the volume routines of the music, and what it
 *      was meant for is not known.
 * HOW: Empty. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073EAF2 ff7 DoNothingForWaveMusicC */
void DoNothingForWaveMusicC(void)
{
}

/* WHAT IT DOES: Does nothing; it stands behind the volume routines of the music, and what it
 *      was meant for is not known.
 * HOW: Empty. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073EAF7 ff7 DoNothingForWaveMusicD */
void DoNothingForWaveMusicD(void)
{
}

/* WHAT IT DOES: Does nothing; it stands behind the volume routines of the music, and what it
 *      was meant for is not known.
 * HOW: Empty. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073EAFC ff7 DoNothingForWaveMusicE */
void DoNothingForWaveMusicE(void)
{
}

/* WHAT IT DOES: Does nothing; it stands behind the volume routines of the music, and what it
 *      was meant for is not known.
 * HOW: Empty. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073EB01 ff7 DoNothingForWaveMusicF */
void DoNothingForWaveMusicF(void)
{
}

/* WHAT IT DOES: Does nothing; it stands behind the volume routines of the music, and what it
 *      was meant for is not known.
 * HOW: Empty. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073EB06 ff7 DoNothingForWaveMusicG */
void DoNothingForWaveMusicG(void)
{
}

/* WHAT IT DOES: Does nothing; it stands behind the volume routines of the music, and what it
 *      was meant for is not known.
 * HOW: Empty. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073EB0B ff7 DoNothingForWaveMusicH */
void DoNothingForWaveMusicH(void)
{
}

/* WHAT IT DOES: Keeps a playing stream of sound filled.
 * HOW: Asks how far the buffer was played since the last call. A sound that was unpacked at
 *      once waits until its beginning was heard; then the beginning is written over with more
 *      of the loop, so that the whole buffer can go round for ever. Any other stream gets new
 *      parts until three are ready. When the data has ended silence is written, and the stream
 *      is closed when everything was heard.
 * Entry: the stream.
 * Exit: returns 1 if the stream was closed, else 0. */
/* @implements 0x0073EB10 ff7 FeedSoundStream */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int FeedSoundStream(SoundStream *stream)
{
    int address2;
    int address1Now;
    int size2;
    int size1;
    MemoryBlock *source;
    int curLoopSize;
    int bytesToWrite;
    int bytesReady;
    int onePlayedBytes;
    SoundEffect *effectHere;
    int writeCursor;
    int theWrittenBytes;
    int playPositionUsed;

    if (stream->isPaused) {
        return 0;
    }
    effectHere = stream->effect;
    if (stream->isLooping && (effectHere->loopStart && stream->hasDataEnded)) {
        return 0;
    }
    if (stream->mustClose) {
        if (stream->isPlaying && *(u16 *)stream->effect->format == 2) {
            ReleaseSoundConversion(stream->converter, (int)stream + 72);
            CloseSoundConverter(stream->converter);
        }
        CloseSoundStream(stream);
        return 1;
    }
    if (stream->isPlaying) {
        ((Com4_2 *)stream->soundBuffer)->m4((int)&playPositionUsed, (int)&writeCursor);
        onePlayedBytes = stream->lastPlayPlace < playPositionUsed ? playPositionUsed - stream->lastPlayPlace : stream->bufferSize - stream->lastPlayPlace + playPositionUsed;
        if (stream->streamKind != 1 && (stream->isLooping && effectHere->loopStart)) {
            if (onePlayedBytes >= effectHere->loopStart) {
                stream->hasDataEnded = 1;
                curLoopSize = effectHere->loopEnd - effectHere->loopStart;
                bytesToWrite = effectHere->loopStart;
                source = (MemoryBlock *)(stream->plainData + effectHere->loopEnd - stream->bytesLeft);
                stream->writePlace = 0;
                if (bytesToWrite < stream->bytesLeft) {
                    WriteSoundBuffer(source, bytesToWrite, stream->soundBuffer, stream->writePlace, bytesToWrite);
                    bytesToWrite = 0;
                } else {
                    WriteSoundBuffer(source, stream->bytesLeft, stream->soundBuffer, stream->writePlace, stream->bytesLeft);
                    bytesToWrite -= stream->bytesLeft;
                    stream->writePlace += stream->bytesLeft;
                    source = (MemoryBlock *)(stream->plainData + effectHere->loopStart);
                }
                while (bytesToWrite) {
                    if (bytesToWrite < curLoopSize) {
                        WriteSoundBuffer(source, bytesToWrite, stream->soundBuffer, stream->writePlace, bytesToWrite);
                        bytesToWrite = 0;
                    } else {
                        WriteSoundBuffer(source, curLoopSize, stream->soundBuffer, stream->writePlace, curLoopSize);
                        bytesToWrite -= curLoopSize;
                        stream->writePlace += curLoopSize;
                    }
                }
            }
            return 0;
        }
        bytesReady = stream->writePlace < playPositionUsed ? stream->bufferSize - playPositionUsed + stream->writePlace : stream->writePlace - playPositionUsed;
        stream->lastPlayPlace = playPositionUsed;
        stream->bytesToPlay -= onePlayedBytes;
        while (bytesReady <= stream->partSize * 3) {
            if (stream->hasDataEnded && !stream->isLooping) {
                if (stream->bytesToPlay <= 0) {
                    CloseSoundStream(stream);
                    return 1;
                }
                if (LockSoundBuffer(stream->soundBuffer, stream->partSize, (int)&address1Now, (int)&size1, (int)&address2, (int)&size2, stream->writePlace)) {
                    memset((void *)address1Now, 0, size1);
                    if (address2) {
                        memset((void *)address2, 0, size2);
                    }
                    UnlockSoundBuffer(stream->soundBuffer, address1Now, size1, address2, size2);
                    stream->writePlace += stream->partSize;
                    if (stream->writePlace >= stream->bufferSize) {
                        stream->writePlace -= stream->bufferSize;
                    }
                }
                return 0;
            }
            switch (stream->streamKind) {
            case 0:
                theWrittenBytes = AdvanceSoundStream(stream, soundDataFile);
                break;
            case 1:
                theWrittenBytes = AdvanceSoundStream(stream, (GameFile *)waveMusicFile);
            }
            bytesReady += theWrittenBytes;
        }
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Plays a sound effect with its own place, volume and pitch.
 * HOW: Loads the effect if it is not in memory. The volume is scaled by the effects volume in
 *      percent. If the sound buffer was lost it is loaded again and started once more.
 * Entry: number of the effect from 1, left to right place, volume, pitch.
 * Exit: the effect plays. Nothing is done if sound is off or there is no such effect. */
/* @implements 0x0073EF29 ff7 PlaySoundEffectAt */
void PlaySoundEffectAt(int effectNumber, u8 pan, u8 volume, u8 pitch)
{
    int effectIndex;
    SoundEffect *effect;

    if (!soundReady) {
        return;
    }
    effectIndex = effectNumber - 1;
    if (effectIndex < 0 || effectIndex > 750) {
        return;
    }
    effect = &soundEffects[effectIndex];
    if (!effect->dataSize) {
        return;
    }
    if (!soundEffectBuffers[effectIndex]) {
        LoadSoundEffect(effectNumber, 0);
    }
    if (soundEffectBuffers[effectIndex]) {
        SetSoundBufferPosition((int *)soundEffectBuffers[effectIndex], 0);
        SetSoundBufferPan((int *)soundEffectBuffers[effectIndex], soundPanTable[pan] * soundPanSign);
        volume = effectsMasterVolume * volume / 100;
        SetSoundBufferVolume((int *)soundEffectBuffers[effectIndex], soundVolumeTable[volume]);
        SetSoundBufferFrequency((int *)soundEffectBuffers[effectIndex], GetPitchFrequency(pitch, *(int *)((char *)soundEffects[effectIndex].format + 4)));
        if (PlaySoundBuffer((int *)soundEffectBuffers[effectIndex], effect->isLooping) == -1) {
            ReleaseSoundBuffer((int *)soundEffectBuffers[effectIndex]);
            soundEffectBuffers[effectIndex] = 0;
            LoadSoundEffect(effectNumber, 0);
            SetSoundBufferPan((int *)soundEffectBuffers[effectIndex], soundPanTable[pan] * soundPanSign);
            SetSoundBufferVolume((int *)soundEffectBuffers[effectIndex], soundVolumeTable[volume]);
            SetSoundBufferFrequency((int *)soundEffectBuffers[effectIndex], GetPitchFrequency(pitch, *(int *)((char *)soundEffects[effectIndex].format + 4)));
            PlaySoundBuffer((int *)soundEffectBuffers[effectIndex], effect->isLooping);
        }
    }
}

/* WHAT IT DOES: Plays an effect from its start without changing its settings.
 * HOW: Loads the effect if it is not in memory. If the sound buffer was lost it is loaded again
 *      and started once more.
 * Entry: number of the effect from 1.
 * Exit: nothing. */
/* @implements 0x0073F14F ff7 RestartSoundEffect */
void RestartSoundEffect(int effectNumber)
{
    int effectIndex;
    SoundEffect *effect;

    if (!soundReady) {
    } else {
        effectIndex = effectNumber - 1;
        if (effectIndex < 0 || effectIndex > 750) {
        } else {
            effect = &soundEffects[effectIndex];
            if (!effect->dataSize) {
            } else {
                if (!soundEffectBuffers[effectIndex]) {
                    LoadSoundEffect(effectNumber, 0);
                }
                if (soundEffectBuffers[effectIndex]) {
                    SetSoundBufferPosition((int *)soundEffectBuffers[effectIndex], 0);
                    if (PlaySoundBuffer((int *)soundEffectBuffers[effectIndex], effect->isLooping) == -1) {
                        ReleaseSoundBuffer((int *)soundEffectBuffers[effectIndex]);
                        soundEffectBuffers[effectIndex] = 0;
                        LoadSoundEffect(effectNumber, 0);
                        PlaySoundBuffer((int *)soundEffectBuffers[effectIndex], effect->isLooping);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Stops one sound effect.
 * HOW: Stops its buffer and puts it back to its beginning.
 * Entry: number of the effect from 1.
 * Exit: nothing. */
/* @implements 0x0073F24D ff7 StopSoundEffect */
void StopSoundEffect(int effectNumber)
{
    int effectIndex;

    if (!soundReady) {
    } else {
        effectIndex = effectNumber - 1;
        if (effectIndex < 0 || effectIndex > 750) {
        } else if (soundEffectBuffers[effectIndex]) {
            StopSoundBuffer((int *)soundEffectBuffers[effectIndex]);
            SetSoundBufferPosition((int *)soundEffectBuffers[effectIndex], 0);
        }
    }
}

/* WHAT IT DOES: Pauses one sound effect.
 * HOW: Stops its buffer where it stands.
 * Entry: number of the effect from 1.
 * Exit: nothing. */
/* @implements 0x0073F2AF ff7 PauseSoundEffect */
void PauseSoundEffect(int effectNumber)
{
    int effectIndex;

    if (!soundReady) {
    } else {
        effectIndex = effectNumber - 1;
        if (effectIndex < 0 || effectIndex > 750) {
        } else if (soundEffectBuffers[effectIndex]) {
            StopSoundBuffer((int *)soundEffectBuffers[effectIndex]);
        }
    }
}

/* WHAT IT DOES: Lets a paused sound effect go on.
 * HOW: A looping effect is always started. Any other one is only started if it does not stand
 *      at its beginning.
 * Entry: number of the effect from 1.
 * Exit: nothing. */
/* @implements 0x0073F2FC ff7 ResumeSoundEffect */
void ResumeSoundEffect(int effectNumber)
{
    int effectIndex;

    if (!soundReady) {
    } else {
        effectIndex = effectNumber - 1;
        if (effectIndex < 0 || effectIndex > 750) {
        } else if (soundEffectBuffers[effectIndex]) {
            if (soundEffects[effectIndex].isLooping) {
                PlaySoundBuffer((int *)soundEffectBuffers[effectIndex], 1);
            } else {
                if (GetSoundBufferPosition((int *)soundEffectBuffers[effectIndex])) {
                    PlaySoundBuffer((int *)soundEffectBuffers[effectIndex], 0);
                }
            }
        }
    }
}

/* WHAT IT DOES: Sets the volume of a sound effect.
 * HOW: The volume is held to 127 and scaled by the effects volume in percent.
 * Entry: number of the effect from 1, volume.
 * Exit: the volume is set if the effect is in memory. */
/* @implements 0x0073F38B ff7 SetSoundEffectVolume */
void SetSoundEffectVolume(int effectNumber, u8 volume)
{
    int effectIndex;

    if (!soundReady) {
        return;
    }
    effectIndex = effectNumber - 1;
    if (effectIndex < 0 || effectIndex > 750) {
        return;
    }
    if (volume > 127) {
        volume = 127;
    }
    if (soundEffectBuffers[effectIndex]) {
        volume = effectsMasterVolume * volume / 100;
        SetSoundBufferVolume((int *)soundEffectBuffers[effectIndex], soundVolumeTable[volume]);
    }
}

/* WHAT IT DOES: Sets the left to right place of a sound effect.
 * HOW: The place is held to 127 and looked up in the table. Nothing in the program calls it.
 * Entry: number of the effect from 1, the place: 0 left, 64 middle, 127 right.
 * Exit: the place is set if the effect is in memory. */
/* @implements 0x0073F417 ff7 SetSoundEffectPan */
void SetSoundEffectPan(int effectNumber, u8 pan)
{
    int effectIndex;

    if (!soundReady) {
    } else {
        effectIndex = effectNumber - 1;
        if (effectIndex < 0 || effectIndex > 750) {
        } else {
            if (pan > 127) {
                pan = 127;
            }
            if (soundEffectBuffers[effectIndex]) {
                SetSoundBufferPan((int *)soundEffectBuffers[effectIndex], soundPanTable[pan] * soundPanSign);
            }
        }
    }
}

/* WHAT IT DOES: Sets the pitch of a sound effect.
 * HOW: The value is never below 0 here, so the pitch can only go up. Nothing in the program
 *      calls it.
 * Entry: number of the effect from 1, the pitch.
 * Exit: the pitch is set if the effect is in memory. */
/* @implements 0x0073F48D ff7 SetSoundEffectPitch */
void SetSoundEffectPitch(int effectNumber, u8 pitch)
{
    int effectIndex;

    if (!soundReady) {
    } else {
        effectIndex = effectNumber - 1;
        if (effectIndex < 0 || effectIndex > 750) {
        } else if (soundEffectBuffers[effectIndex]) {
            SetSoundBufferFrequency((int *)soundEffectBuffers[effectIndex], GetPitchFrequency(pitch, *(int *)((char *)soundEffects[effectIndex].format + 4)));
        }
    }
}

/* WHAT IT DOES: Sets the player's volume for sound effects.
 * HOW: Keeps it; it counts from the next time a volume is set.
 * Entry: the volume in percent.
 * Exit: nothing. */
/* @implements 0x0073F4FD ff7 SetEffectsMasterVolume */
void SetEffectsMasterVolume(int masterVolume)
{
    effectsMasterVolume = masterVolume;
}

/* WHAT IT DOES: Sets the player's volume for music from wave files.
 * HOW: Keeps it and sets the present volume again, so that it is heard at once.
 * Entry: the volume in percent.
 * Exit: nothing. */
/* @implements 0x0073F50A ff7 SetWaveMusicMasterVolume */
void SetWaveMusicMasterVolume(int masterVolume)
{
    waveMusicMasterVolume = masterVolume;
    SetWaveMusicVolume(waveMusicVolume);
}

/* WHAT IT DOES: Returns the player's volume for sound effects.
 * HOW: Reads the kept value.
 * Entry: nothing.
 * Exit: returns the volume in percent. */
/* @implements 0x0073F526 ff7 GetEffectsMasterVolume */
int GetEffectsMasterVolume(void)
{
    return effectsMasterVolume;
}

/* WHAT IT DOES: Returns the player's volume for music from wave files.
 * HOW: Reads the kept value.
 * Entry: nothing.
 * Exit: returns the volume in percent. */
/* @implements 0x0073F530 ff7 GetWaveMusicMasterVolume */
int GetWaveMusicMasterVolume(void)
{
    return waveMusicMasterVolume;
}

/* WHAT IT DOES: Always returns 0; what it was meant for is not known.
 * HOW: Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns 0. */
/* @implements 0x0073F53A ff7 ReturnNoSoundValueA */
int ReturnNoSoundValueA(void)
{
    return 0;
}

/* WHAT IT DOES: Always returns 0; what it was meant for is not known.
 * HOW: Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns 0. */
/* @implements 0x0073F541 ff7 ReturnNoSoundValueB */
int ReturnNoSoundValueB(void)
{
    return 0;
}

/* WHAT IT DOES: Does nothing; what it was meant for is not known.
 * HOW: Empty. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073F548 ff7 DoNothingForSoundEffects */
void DoNothingForSoundEffects(void)
{
}

/* WHAT IT DOES: Starts loading up to 16 sets of four effects for a battle effect.
 * HOW: Clears the sets and copies the ones in the list up to its end. A thread then loads them
 *      while the battle goes on.
 * Entry: a list of addresses of sets, ended by 0.
 * Exit: nothing. */
/* @implements 0x0073F54D ff7 LoadSoundSets */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadSoundSets(char *setList)
{
    int i;

    memset(&soundSets[0].firstEffect, 0, 256);
    for (i = 0; i < 16; i++) {
        if (!*(int *)(setList + i * 4)) {
            break;
        }
        *(Block16 *)((char *)soundSets + i * 16) = *(Block16 *)*(int *)(setList + i * 4);
    }
    StartSoundSetLoading(&soundSets[0].firstEffect);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Plays the four effects of a loaded set at a left to right place.
 * HOW: Waits until the set is loaded, remembers its effects for pausing and stopping, and plays
 *      each at full volume and the pitch as recorded.
 * Entry: left to right place, number of the set from 0.
 * Exit: nothing. */
/* @implements 0x0073F5C4 ff7 PlaySoundSet */
void PlaySoundSet(u8 pan, int setNumber)
{
    int i;

    WaitForSoundSet(setNumber);
    for (i = 0; i < 4; i++) {
        playedSetEffects[i] = *(int *)((char *)soundSets + setNumber * 16 + i * 4);
        PlaySoundEffectAt(playedSetEffects[i], pan, 127, 0);
    }
}

/* WHAT IT DOES: Tells whether a sound effect is playing.
 * HOW: Asks its buffer in the list of effects in memory; the channels' own buffers are not
 *      looked at. Nothing in the program calls it.
 * Entry: number of the effect from 1.
 * Exit: returns 1 or 0. */
/* @implements 0x0073F627 ff7 IsSoundEffectPlaying */
int IsSoundEffectPlaying(int effectNumber)
{
    int bufferStatus;
    int effectIndex;

    effectIndex = effectNumber - 1;
    if (effectIndex < 0 || effectIndex > 750) {
        return 0;
    }
    if (soundEffectBuffers[effectIndex]) {
        ((Com9_1 *)soundEffectBuffers[effectIndex])->m9((int)&bufferStatus);
        return bufferStatus & 1;
    }
    return 0;
}

/* WHAT IT DOES: Closes the stream of the long effect.
 * HOW: Holds the lock so that the timer does not use the stream at the same time.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073F682 ff7 CloseEffectStream */
void CloseEffectStream(void)
{
    EnterCriticalSection((int)effectStreamLock);
    CloseSoundStream((SoundStream *)&effectStream);
    LeaveCriticalSection((int)effectStreamLock);
}

/* WHAT IT DOES: Closes the stream of the music from a wave file.
 * HOW: Holds the lock so that the timer does not use the stream at the same time.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073F6AA ff7 CloseWaveMusicStream */
void CloseWaveMusicStream(void)
{
    EnterCriticalSection((int)waveMusicLock);
    CloseSoundStream((SoundStream *)&waveMusicStream);
    LeaveCriticalSection((int)waveMusicLock);
}

/* WHAT IT DOES: Reads from the registry whether four pieces of music may come from wave files.
 * HOW: The value is a text that says enabled or disabled; without it wave files are off. The
 *      system is told that there is room for 256 letters, but there is only room for 20.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073F6D2 ff7 ReadWaveMusicSetting */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ReadWaveMusicSetting(void)
{
    int valueText[5];
    int valueType;
    int valueName;
    int valueNameMiddle;
    s16 nameEnd[2];
    int valueSizeKept;
    int curRegistryKey;

    waveMusicAllowed = 0;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)soundRegistryPath, 0, 0x20019, (int)&curRegistryKey)) {
        valueSizeKept = 256;
        valueName = waveMusicValueName;
        valueNameMiddle = waveMusicValueName2;
        nameEnd[0] = waveMusicValueName3;
        *(u8 *)((char *)nameEnd + 2) = waveMusicValueNameEnd;
        if (!RegQueryValueExA(curRegistryKey, (int)&valueName, 0, (int)&valueType, (int)valueText, (int)&valueSizeKept)) {
            if (!strcmp((const char *)valueText, (const char *)"DISABLED")) {
                waveMusicAllowed = 0;
            }
            if (!strcmp((const char *)valueText, (const char *)"ENABLED")) {
                waveMusicAllowed = 1;
            }
        }
        RegCloseKey(curRegistryKey);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Tells whether any sound effect is playing.
 * HOW: Looks for an open long effect and for a channel whose buffer does not stand at its
 *      beginning. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns 1 or 0. */
/* @implements 0x0073F79D ff7 IsAnyChannelPlaying */
int IsAnyChannelPlaying(void)
{
    int unusedResult;
    int i;

    unusedResult = 0;
    if (!soundReady) {
        return 0;
    }
    if (effectStream) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if (soundChannels[i].soundBuffer && GetSoundBufferPosition(soundChannels[i].soundBuffer)) {
            return 1;
        }
    }
    return 0;
}

/* WHAT IT DOES: Makes a channel's buffer for the loop of an effect.
 * HOW: Makes a buffer as long as the loop and copies the loop out of the channel's buffer. Of
 *      that buffer only as many bytes as the packed data has are locked, though the loop may
 *      lie behind them.
 * Entry: the effect, the channel.
 * Exit: nothing. */
/* @implements 0x0073F816 ff7 MakeSoundLoopBuffer */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeSoundLoopBuffer(SoundEffect *effect, SoundChannel *channel)
{
    int plainFormat[5];
    int thisLoopSize;
    int wholeData;
    int curLockedLoopSize;
    int wholeSize;
    SoundEffect *theSoundEffect;
    int loopAddress;

    theSoundEffect = effect;
    if (LockSoundBuffer(channel->soundBuffer, theSoundEffect->dataSize, (int)&wholeData, (int)&wholeSize, 0, 0, 0)) {
        thisLoopSize = theSoundEffect->loopEnd - theSoundEffect->loopStart;
        MakePlainSoundFormat(theSoundEffect->dataSize, (int)effect->format, (PlainSoundFormat *)plainFormat);
        channel->loopBuffer = MakeSoundBuffer(thisLoopSize, (int)plainFormat);
        if (channel->loopBuffer && LockSoundBuffer(channel->loopBuffer, thisLoopSize, (int)&loopAddress, (int)&curLockedLoopSize, 0, 0, 0)) {
            memcpy((void *)loopAddress, (const void *)(wholeData + theSoundEffect->loopStart), thisLoopSize);
            UnlockSoundBuffer(channel->loopBuffer, loopAddress, curLockedLoopSize, 0, 0);
        }
        UnlockSoundBuffer(channel->soundBuffer, wholeData, wholeSize, 0, 0);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Changes a channel over from the whole effect to its loop.
 * HOW: The system calls it once when the loop's start is reached. If the channel was not
 *      stopped or changed in the meantime, the loop buffer starts and the other one stops.
 * Entry: two values of the system that are not used, the channel, two more that are not used.
 * Exit: nothing. */
/* @implements 0x0073F914 ff7 StartSoundLoop */
void __stdcall StartSoundLoop(int timer, int message, LoopSoundChannel *channel, int value1, int value2)
{
    LoopSoundChannel *loopChannel;

    loopChannel = channel;
    EnterCriticalSection((int)soundLoopLock);
    if (loopChannel->isLoopWaiting && loopChannel->loopBuffer) {
        PlaySoundBuffer(loopChannel->loopBuffer, 1);
        StopSoundBuffer(loopChannel->soundBuffer);
    }
    LeaveCriticalSection((int)soundLoopLock);
}

/* WHAT IT DOES: Remembers the looping effects of the channels.
 * HOW: A channel whose volume is going to 0 is stopped instead. For the others it looks whether
 *      a buffer has begun to play. The test for a looping effect takes the number of the
 *      channel and not that of its effect, so it looks at the first five effects of the table.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073F96C ff7 SaveLoopingSounds */
void SaveLoopingSounds(void)
{
    int i;

    if (!soundReady) {
    } else {
        for (i = 0; i < 5; i++) {
            soundChannels[i].savedEffect = 0;
            if (!soundChannels[i].targetVolume) {
                PlaySoundOnChannel(64, 0, i + 1);
                continue;
            }
            if (soundChannels[i].soundBuffer && soundEffects[i].isLooping) {
                if (GetSoundBufferPosition(soundChannels[i].soundBuffer)) {
                    soundChannels[i].savedEffect = soundChannels[i].effectNumber;
                } else {
                    if (soundChannels[i].loopBuffer && GetSoundBufferPosition(soundChannels[i].loopBuffer)) {
                        soundChannels[i].savedEffect = soundChannels[i].effectNumber;
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Plays the remembered effects again.
 * HOW: Gives each of the five channels its remembered effect in the middle. A channel without
 *      one is stopped.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073FA6F ff7 RestoreLoopingSounds */
void RestoreLoopingSounds(void)
{
    int i;

    if (!soundReady) {
    } else {
        for (i = 0; i < 5; i++) {
            PlaySoundOnChannel(64, soundChannels[i].savedEffect, i + 1);
        }
    }
}

/* WHAT IT DOES: Clears the remembered effects.
 * HOW: Goes through the five channels.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073FABA ff7 ForgetLoopingSounds */
void ForgetLoopingSounds(void)
{
    int i;

    if (!soundReady) {
    } else {
        for (i = 0; i < 5; i++) {
            soundChannels[i].savedEffect = 0;
        }
    }
}
