/* What a tick of the sound driver sends to the sound chip: volume and pitch of the voices, the keys that
 * go down and up, and which voices have noise, reverb or a pitch that follows another voice. The effects
 * take voices away from the music, and the music that comes in takes them from the one that goes. */
#include "sound_player.h"

#define ALTERNATE_SIDES 0xAAAAAA        /* the voices whose right side is upside down in surround sound */
#define COUNTER 0xF2000002              /* the root counter that calls the driver */
#define COUNTS_BETWEEN_CALLS 0x43D1
#define LINES_IN_A_TICK 66
#define MOST_TICKS 9

/*
 * @routine main 8002F24C VoiceWorkOutEffect
 * WHAT IT DOES: Works out the volume and the pitch of a voice of the effects.
 * HOW: The three waves go on first. The volume is the script's, the instrument's, the tremolo's and the
 *      one a command gave; sounds of the menu leave that out and stay in the middle. The pan shares it
 *      between the sides; in surround sound one side is turned upside down. The pitch is the note's with
 *      vibrato and slide, changed by a command's shift. The voice before may give volume or pitch.
 * Entry: the track, the voice's bit. Exit: the track's voice.
 */
void VoiceWorkOutEffect(Track *track, s32 voice)
{
    s32 sound;
    s32 value;
    s32 change;

    sound = (track->volume >> 16) * track->instrumentVolume >> 7;
    if ((track->flags & TRACK_VIBRATO) && --track->vibratoCounter == 0) {
        track->vibratoCounter = track->vibratoRate;
        if (track->vibratoWave[0] == 0 && track->vibratoWave[1] == 0) {
            track->vibratoWave += track->vibratoWave[2];
        }
        value = *track->vibratoWave++;
        change = track->vibratoAmplitude * value >> 16;
        if (change != track->vibratoPitch) {
            track->vibratoPitch = change;
            track->voice.mask |= VOICE_PITCH;
            if (change >= 0) {
                track->vibratoPitch = change * 2;
            }
        }
    }
    if ((track->flags & TRACK_TREMOLO) && --track->tremoloCounter == 0) {
        track->tremoloCounter = track->tremoloRate;
        if (track->tremoloWave[0] == 0 && track->tremoloWave[1] == 0) {
            track->tremoloWave += track->tremoloWave[2];
        }
        change = sound * (track->tremoloDepth >> 8) << 9 >> 16;
        value = *track->tremoloWave++;
        change = change * value >> 15;
        if (change != track->tremoloVolume) {
            track->tremoloVolume = change;
            track->voice.mask |= VOICE_VOLUME;
        }
    }
    if ((track->flags & TRACK_PAN_SWING) && --track->panSwingCounter == 0) {
        track->panSwingCounter = track->panSwingRate;
        if (track->panSwingWave[0] == 0 && track->panSwingWave[1] == 0) {
            track->panSwingWave += track->panSwingWave[2];
        }
        value = *track->panSwingWave++;
        change = (track->panSwingDepth >> 8) * value >> 15;
        if (change != track->panSwing) {
            track->panSwing = change;
            track->voice.mask |= VOICE_VOLUME;
        }
    }
    if (track->flags & TRACK_VOLUME_FROM_LAST) {
        sound = (s16)(track[-1].voice.pitch << 1) * track->instrumentVolume >> 7;
        track->voice.mask |= VOICE_VOLUME;
    }
    if (track->voice.mask & VOICE_VOLUME) {
        sound += track->tremoloVolume;
        change = PAN_MIDDLE;
        if (track->kind != KIND_MENU_EFFECT) {
            sound = sound * (track->balance >> 8) >> 7;
            change = ((track->pan >> 8) + track->panSwing) & 0xFF;
        }
        switch (music_player->outputMode) {
        case OUTPUT_STEREO:
            track->voice.volumeLeft = sound * pan_left[change] >> 15;
            track->voice.volumeRight = sound * pan_right[change] >> 15;
            break;
        case OUTPUT_SURROUND:
            track->voice.volumeLeft = sound * pan_left[change] >> 15;
            track->voice.volumeRight = sound * pan_right[change] >> 15;
            if (voice & ALTERNATE_SIDES) {
                track->voice.volumeRight = ~track->voice.volumeRight;
            } else {
                track->voice.volumeLeft = ~track->voice.volumeLeft;
            }
            break;
        default:
            track->voice.volumeLeft = track->voice.volumeRight = sound * pan_left[PAN_MIDDLE] >> 15;
            break;
        }
    }
    if (track->flags & TRACK_PITCH_FROM_LAST) {
        value = track[-1].voice.pitch + track->vibratoPitch + (track->pitchSlide >> 16);
        if (track->kind != KIND_MENU_EFFECT) {
            change = (u8)(track->pitchShift >> 8);
            if (change) {
                if (change < 128) {
                    value += value * change >> 7;
                } else {
                    value = value * change >> 8;
                }
            }
        }
        track->voice.pitch = value & 0x3FFF;
        track->voice.mask |= VOICE_PITCH;
    } else if (track->voice.mask & VOICE_PITCH) {
        value = track->vibratoPitch + track->notePitch + (track->pitchSlide >> 16);
        if (track->kind != KIND_MENU_EFFECT) {
            change = (u8)(track->pitchShift >> 8);
            if (change) {
                if (change < 128) {
                    value += value * change >> 7;
                } else {
                    value = value * change >> 8;
                }
            }
        }
        track->voice.pitch = value & 0x3FFF;
    }
}

/*
 * @routine main 8002F738 VoiceWriteOverlaid
 * WHAT IT DOES: Shares the volume of a track between its voice and a second voice that sounds with it.
 * HOW: The balance says how much the second voice gets. It takes the pitch and all marks of the first.
 * Entry: the track, the voices that are free, the number of the second voice. Exit: both voices are
 *      written to the sound chip, the second one only if it is free.
 */
void VoiceWriteOverlaid(Track *track, s32 free, s32 number)
{
    Track *second;
    s32 volume;
    u16 rest;

    rest = 127 - (track->balance >> 8);
    volume = track->voice.volumeLeft;
    track->voice.volumeLeft = volume * rest >> 8;
    second = &sound_tracks[track->overlayVoice];
    second->voice.volumeLeft = volume * track->balance >> 16;
    volume = track->voice.volumeRight;
    track->voice.volumeRight = volume * rest >> 8;
    second->voice.volumeRight = volume * track->balance >> 16;
    second->voice.pitch = track->voice.pitch;
    second->voice.mask |= track->voice.mask;
    VoiceWrite(track->voice.voice, &track->voice);
    free &= 1 << number;
    if (free) {
        VoiceWrite(number, &second->voice);
    }
}

/*
 * @routine main 8002F848 VoicesUpdate
 * WHAT IT DOES: Brings the sound chip up to date with all tracks, then lets the new keys go down.
 * HOW: First the depth of the reverb, with the change the game asked for, and the speed of the noise.
 *      Then the second music, the music and the effects. A voice the effects use is left alone. A track
 *      with two voices that take turns changes over when its key goes down.
 * Entry: the tracks and the players. Exit: the sound chip; no key waits any more.
 */
void VoicesUpdate(void)
{
    s32 keys;
    s32 voices;
    s32 voice;
    s32 free;
    s32 second;
    s32 depth;
    u16 number;
    Track *track;

    keys = 0;
    if (music_player->updateFlags & UPDATE_REVERB) {
        depth = music_player->reverbDepth >> 16;
        reverb_attributes.mask = 6;
        if (reverb_amount < 128) {
            depth += depth * reverb_amount >> 7;
        } else {
            depth = depth * reverb_amount >> 8;
        }
        if (reverb_balance < 64) {
            reverb_attributes.depthLeft = depth;
            reverb_attributes.depthRight = depth - (depth * (reverb_balance ^ 63) >> 6);
        } else {
            reverb_attributes.depthRight = depth;
            reverb_attributes.depthLeft = depth - (depth * (reverb_balance & 63) >> 6);
        }
        SpuSetReverbDepth(&reverb_attributes);
        music_player->updateFlags ^= UPDATE_REVERB;
    }
    if (music_player->updateFlags & UPDATE_NOISE_CLOCK) {
        if (effect_player->active) {
            SpuSetNoiseClock(effect_player->noiseClock);
        } else {
            SpuSetNoiseClock(music_player->noiseClock);
        }
        music_player->updateFlags ^= UPDATE_NOISE_CLOCK;
    }
    voices = music_player[1].active;
    if (voices) {
        voice = 1;
        number = 0;
        track = &sound_tracks[SECOND_MUSIC];
        free = ~(effect_player->active | stream_voices) & second_music_voices;
        voices &= free & music_player[1].playing;
        keys = free & music_player[1].keyOn;
        do {
            if (voices & voice) {
                VoiceWorkOutSong(track, voice, number);
                if (track->voice.mask) {
                    if (track->flags & TRACK_OVERLAY) {
                        VoiceWriteOverlaid(track, free, track->overlayVoice - SECOND_MUSIC);
                    } else if (track->flags & TRACK_ALTERNATE) {
                        if (voice & music_player[1].keyOn) {
                            track->flags ^= TRACK_ALTERNATE_SOUNDS;
                            track->voice.mask |= VOICE_ALL;
                        }
                        if (track->flags & TRACK_ALTERNATE_SOUNDS) {
                            second = 1 << track->alternateVoice;
                            if (free & second) {
                                VoiceWrite(track->alternateVoice, &track->voice);
                                if (keys & voice) {
                                    keys |= 1 << track->alternateVoice;
                                    keys &= ~voice;
                                }
                            }
                        } else {
                            VoiceWrite(track->voice.voice, &track->voice);
                        }
                    } else {
                        VoiceWrite(track->voice.voice, &track->voice);
                    }
                }
                voices ^= voice;
            }
            voice <<= 1;
            track++;
            number++;
        } while (voices);
        music_player[1].keyOn = 0;
    }
    voices = music_player->active;
    if (voices) {
        voice = 1;
        number = 0;
        track = sound_tracks;
        free = ~(second_music_voices | effect_player->active | stream_voices);
        voices &= free & music_player->playing;
        keys |= free & music_player->keyOn;
        do {
            if (voices & voice) {
                VoiceWorkOutSong(track, voice, number);
                if (track->voice.mask) {
                    if (voice & muted_voices) {
                        track->voice.volumeLeft = track->voice.volumeRight = 0;
                    }
                    if (track->flags & TRACK_OVERLAY) {
                        VoiceWriteOverlaid(track, free, track->overlayVoice);
                    } else if (track->flags & TRACK_ALTERNATE) {
                        if (voice & music_player->keyOn) {
                            track->flags ^= TRACK_ALTERNATE_SOUNDS;
                            track->voice.mask |= VOICE_ALL;
                        }
                        if ((track->flags & TRACK_ALTERNATE_SOUNDS) &&
                            (free & (second = 1 << track->alternateVoice))) {
                            VoiceWrite(track->alternateVoice, &track->voice);
                            if (keys & voice) {
                                keys |= 1 << track->alternateVoice;
                                keys &= ~voice;
                            }
                        } else {
                            VoiceWrite(track->voice.voice, &track->voice);
                        }
                    } else {
                        VoiceWrite(track->voice.voice, &track->voice);
                    }
                }
                voices ^= voice;
            }
            voice <<= 1;
            track++;
            number++;
        } while (voices);
        music_player->keyOn = 0;
    }
    voices = effect_player->active;
    if (voices) {
        voice = 1 << FIRST_EFFECT_VOICE;
        track = effect_tracks;
        keys |= effect_player->keyOn;
        voices &= effect_player->playing;
        do {
            if (voices & voice) {
                VoiceWorkOutEffect(track, voice);
                voices ^= voice;
                if (track->voice.mask) {
                    VoiceWrite(track->voice.voice, &track->voice);
                }
            }
            voice <<= 1;
            track++;
        } while (voices);
        effect_player->keyOn = 0;
    }
    if (keys) {
        SpuSetKey(1, keys);
    }
}

/*
 * @routine main 8002FDA0 VoicesAddSecond
 * WHAT IT DOES: Adds the second voices of some tracks to a set of voices.
 * HOW: A second voice sounds with the first or takes turns with it. It is added only if it is free. The
 *      second music counts its second voices from 24.
 * Entry: the tracks, the set to add to, the voices of the tracks, those that are free. Exit: the set.
 */
void VoicesAddSecond(Track *track, s32 *voicesOut, s32 voices, s32 free)
{
    s32 voice;
    s32 second;
    u16 number;

    voice = 1;
    *voicesOut |= voices;
    if (voices) {
        do {
            if (voices & voice) {
                if (track->flags & TRACK_OVERLAY) {
                    number = track->overlayVoice;
                    if ((u32)track->overlayVoice >= SECOND_MUSIC) {
                        number = (u32)track->overlayVoice - SECOND_MUSIC;
                    }
                    second = 1 << number;
                    if (free & second) {
                        *voicesOut |= second;
                    }
                } else if (track->flags & TRACK_ALTERNATE) {
                    second = 1 << track->alternateVoice;
                    if (free & second) {
                        *voicesOut |= second;
                    }
                }
                voices ^= voice;
            }
            voice <<= 1;
            track++;
        } while (voices);
    }
}

/*
 * @routine main 8002FE48 VoicesKeyUp
 * WHAT IT DOES: Lets go all keys that are to go up.
 * HOW: Gathers them from the second music, the music and the effects, with their second voices. Voices
 *      that another player has taken over are left out.
 * Entry: the three players. Exit: no key waits any more.
 */
void VoicesKeyUp(void)
{
    s32 keys;
    s32 voices;
    s32 held;
    s32 free;

    keys = 0;
    if (music_player[1].active) {
        held = music_player[1].keyOff;
        held &= second_music_voices;
        free = ~(effect_player->active | stream_voices);
        voices = held & free;
        if (voices) {
            VoicesAddSecond(&sound_tracks[SECOND_MUSIC], &keys, voices, free);
        }
        music_player[1].keyOff = 0;
    }
    if (music_player->active) {
        free = ~(second_music_voices | effect_player->active | stream_voices);
        voices = free & music_player->keyOff;
        if (voices) {
            VoicesAddSecond(sound_tracks, &keys, voices, free);
        }
        music_player->keyOff = 0;
    }
    keys |= effect_player->keyOff;
    effect_player->keyOff = 0;
    if (keys) {
        SpuSetKey(0, keys);
    }
}

/*
 * @routine main 8002FF4C VoicesNoiseWrite
 * WHAT IT DOES: Tells the sound chip which voices give noise.
 * HOW: Gathers them as VoicesKeyUp does the keys, turns them on and all others off.
 * Entry: the three players. Exit: the sound chip.
 */
void VoicesNoiseWrite(void)
{
    s32 noise;
    s32 voices;
    s32 held;
    s32 takenFromSecond;
    s32 takenFromMusic;

    noise = 0;
    held = music_player[1].noiseVoices & second_music_voices;
    takenFromSecond = effect_player->active | stream_voices;
    voices = held & ~takenFromSecond;
    if (voices) {
        VoicesAddSecond(&sound_tracks[SECOND_MUSIC], &noise, voices, ~takenFromSecond);
    }
    takenFromMusic = second_music_voices | effect_player->active | stream_voices;
    voices = ~takenFromMusic & music_player->noiseVoices;
    if (voices) {
        VoicesAddSecond(sound_tracks, &noise, voices, ~takenFromMusic);
    }
    noise |= effect_player->noiseVoices;
    SpuSetNoiseVoice(1, noise);
    noise ^= ALL_VOICES;
    SpuSetNoiseVoice(0, noise);
}

/*
 * @routine main 80030038 VoicesReverbWrite
 * WHAT IT DOES: Tells the sound chip which voices have reverb.
 * HOW: As VoicesNoiseWrite. A command can give all voices reverb.
 * Entry: the three players. Exit: the sound chip.
 */
void VoicesReverbWrite(void)
{
    s32 reverb;
    s32 voices;
    s32 held;
    s32 takenFromSecond;
    s32 takenFromMusic;

    reverb = 0;
    held = music_player[1].reverbVoices & second_music_voices;
    takenFromSecond = effect_player->active | stream_voices;
    voices = held & ~takenFromSecond;
    if (voices) {
        VoicesAddSecond(&sound_tracks[SECOND_MUSIC], &reverb, voices, ~takenFromSecond);
    }
    if (sound_driver_flags & REVERB_ON_ALL) {
        reverb = ALL_VOICES;
    } else {
        takenFromMusic = second_music_voices | effect_player->active | stream_voices;
        voices = ~takenFromMusic & music_player->reverbVoices;
        if (voices) {
            VoicesAddSecond(sound_tracks, &reverb, voices, ~takenFromMusic);
        }
    }
    reverb |= effect_player->reverbVoices;
    SpuSetReverbVoice(1, reverb);
    reverb ^= ALL_VOICES;
    SpuSetReverbVoice(0, reverb);
}

/*
 * @routine main 80030148 VoicesModulationWrite
 * WHAT IT DOES: Tells the sound chip which voices have a pitch that follows the voice before.
 * HOW: As VoicesNoiseWrite.
 * Entry: the three players. Exit: the sound chip.
 */
void VoicesModulationWrite(void)
{
    s32 modulated;
    s32 voices;
    s32 held;
    s32 takenFromSecond;
    s32 takenFromMusic;

    modulated = 0;
    held = music_player[1].modulatedVoices & second_music_voices;
    takenFromSecond = effect_player->active | stream_voices;
    voices = held & ~takenFromSecond;
    if (voices) {
        VoicesAddSecond(&sound_tracks[SECOND_MUSIC], &modulated, voices, ~takenFromSecond);
    }
    takenFromMusic = second_music_voices | effect_player->active | stream_voices;
    voices = ~takenFromMusic & music_player->modulatedVoices;
    if (voices) {
        VoicesAddSecond(sound_tracks, &modulated, voices, ~takenFromMusic);
    }
    modulated |= effect_player->modulatedVoices;
    SpuSetPitchLFOVoice(1, modulated);
    modulated ^= ALL_VOICES;
    SpuSetPitchLFOVoice(0, modulated);
}

/*
 * @routine main 80030234 SoundDriverTimer
 * WHAT IT DOES: Is called by a root counter and runs the sound driver.
 * HOW: Looks at the lines the picture has drawn since the last call and runs one tick for each 66 of
 *      them, but one tick if that gives none or too many. Twice as many if the music runs fast. Then
 *      keeps how long that took, the last four times and their sum.
 * Entry: nothing. Exit: the number of ticks before it is doubled, and driver_time_sum.
 */
s32 SoundDriverTimer(void)
{
    s32 time;
    u32 line;
    u16 ticks;

    time = GetRCnt(COUNTER);
    line = VSync(1);
    if (line < driver_last_frame) {
        driver_last_frame = 0;
    }
    ticks = (line - driver_last_frame) / LINES_IN_A_TICK;
    if (ticks == 0 || ticks >= MOST_TICKS) {
        ticks = 1;
    }
    driver_last_frame = line;
    line = ticks;
    if (sound_driver_flags & RUN_FAST) {
        ticks <<= 1;
    }
    while (ticks != 0) {
        ticks--;
        SoundDriverTick();
    }
    time = GetRCnt(COUNTER) - time;
    if (time <= 0) {
        time += COUNTS_BETWEEN_CALLS;
    }
    driver_time_first = driver_time_second;
    driver_time_second = driver_time_third;
    driver_time_third = driver_time_last;
    driver_time_last = time;
    driver_time_sum = driver_time_first + driver_time_second + driver_time_third + driver_time_last;
    return line;
}
