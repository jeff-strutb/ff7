/* What a tick of the sound driver sends to the sound chip: volume and pitch of the voices, the keys that
 * go down and up, and which voices have noise, reverb or a pitch that follows another voice. The effects
 * take voices away from the music, and the music that comes in takes them from the one that goes. */
#include "ak_player.h"

#define ALTERNATE_SIDES 0xAAAAAA        /* the voices whose right side is upside down in surround sound */

/* Works out the volume and the pitch of a voice of the effects. */
void ak_VoiceWorkOutEffect(Track *track, s32 voice)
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
        switch (ak_music_player->outputMode) {
        case OUTPUT_STEREO:
            track->voice.volumeLeft = sound * ak_pan_left[change] >> 15;
            track->voice.volumeRight = sound * ak_pan_right[change] >> 15;
            break;
        case OUTPUT_SURROUND:
            track->voice.volumeLeft = sound * ak_pan_left[change] >> 15;
            track->voice.volumeRight = sound * ak_pan_right[change] >> 15;
            if (voice & ALTERNATE_SIDES) {
                track->voice.volumeRight = ~track->voice.volumeRight;
            } else {
                track->voice.volumeLeft = ~track->voice.volumeLeft;
            }
            break;
        default:
            track->voice.volumeLeft = track->voice.volumeRight = sound * ak_pan_left[PAN_MIDDLE] >> 15;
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

/* Shares the volume of a track between its voice and a second voice that sounds with it. */
void ak_VoiceWriteOverlaid(Track *track, s32 free, s32 number)
{
    Track *second;
    s32 volume;
    u16 rest;

    rest = 127 - (track->balance >> 8);
    volume = track->voice.volumeLeft;
    track->voice.volumeLeft = volume * rest >> 8;
    second = &ak_sound_tracks[track->overlayVoice];
    second->voice.volumeLeft = volume * track->balance >> 16;
    volume = track->voice.volumeRight;
    track->voice.volumeRight = volume * rest >> 8;
    second->voice.volumeRight = volume * track->balance >> 16;
    second->voice.pitch = track->voice.pitch;
    second->voice.mask |= track->voice.mask;
    ak_VoiceWrite(track->voice.voice, &track->voice);
    free &= 1 << number;
    if (free) {
        ak_VoiceWrite(number, &second->voice);
    }
}

/* Brings the sound chip up to date with all tracks, then lets the new keys go down. */
void ak_VoicesUpdate(void)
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
    if (ak_music_player->updateFlags & UPDATE_REVERB) {
        depth = ak_music_player->reverbDepth >> 16;
        ak_reverb_attributes.mask = 6;
        if (ak_reverb_amount < 128) {
            depth += depth * ak_reverb_amount >> 7;
        } else {
            depth = depth * ak_reverb_amount >> 8;
        }
        if (ak_reverb_balance < 64) {
            ak_reverb_attributes.depthLeft = depth;
            ak_reverb_attributes.depthRight = depth - (depth * (ak_reverb_balance ^ 63) >> 6);
        } else {
            ak_reverb_attributes.depthRight = depth;
            ak_reverb_attributes.depthLeft = depth - (depth * (ak_reverb_balance & 63) >> 6);
        }
        psx_SpuSetReverbDepth(&ak_reverb_attributes);
        ak_music_player->updateFlags ^= UPDATE_REVERB;
    }
    if (ak_music_player->updateFlags & UPDATE_NOISE_CLOCK) {
        if (ak_effect_player->active) {
            psx_SpuSetNoiseClock(ak_effect_player->noiseClock);
        } else {
            psx_SpuSetNoiseClock(ak_music_player->noiseClock);
        }
        ak_music_player->updateFlags ^= UPDATE_NOISE_CLOCK;
    }
    voices = ak_music_player[1].active;
    if (voices) {
        voice = 1;
        number = 0;
        track = &ak_sound_tracks[SECOND_MUSIC];
        free = ~(ak_effect_player->active | ak_stream_voices) & ak_second_music_voices;
        voices &= free & ak_music_player[1].playing;
        keys = free & ak_music_player[1].keyOn;
        do {
            if (voices & voice) {
                ak_VoiceWorkOutSong(track, voice, number);
                if (track->voice.mask) {
                    if (track->flags & TRACK_OVERLAY) {
                        ak_VoiceWriteOverlaid(track, free, track->overlayVoice - SECOND_MUSIC);
                    } else if (track->flags & TRACK_ALTERNATE) {
                        if (voice & ak_music_player[1].keyOn) {
                            track->flags ^= TRACK_ALTERNATE_SOUNDS;
                            track->voice.mask |= VOICE_ALL;
                        }
                        if (track->flags & TRACK_ALTERNATE_SOUNDS) {
                            second = 1 << track->alternateVoice;
                            if (free & second) {
                                ak_VoiceWrite(track->alternateVoice, &track->voice);
                                if (keys & voice) {
                                    keys |= 1 << track->alternateVoice;
                                    keys &= ~voice;
                                }
                            }
                        } else {
                            ak_VoiceWrite(track->voice.voice, &track->voice);
                        }
                    } else {
                        ak_VoiceWrite(track->voice.voice, &track->voice);
                    }
                }
                voices ^= voice;
            }
            voice <<= 1;
            track++;
            number++;
        } while (voices);
        ak_music_player[1].keyOn = 0;
    }
    voices = ak_music_player->active;
    if (voices) {
        voice = 1;
        number = 0;
        track = ak_sound_tracks;
        free = ~(ak_second_music_voices | ak_effect_player->active | ak_stream_voices);
        voices &= free & ak_music_player->playing;
        keys |= free & ak_music_player->keyOn;
        do {
            if (voices & voice) {
                ak_VoiceWorkOutSong(track, voice, number);
                if (track->voice.mask) {
                    if (voice & ak_muted_voices) {
                        track->voice.volumeLeft = track->voice.volumeRight = 0;
                    }
                    if (track->flags & TRACK_OVERLAY) {
                        ak_VoiceWriteOverlaid(track, free, track->overlayVoice);
                    } else if (track->flags & TRACK_ALTERNATE) {
                        if (voice & ak_music_player->keyOn) {
                            track->flags ^= TRACK_ALTERNATE_SOUNDS;
                            track->voice.mask |= VOICE_ALL;
                        }
                        if ((track->flags & TRACK_ALTERNATE_SOUNDS) &&
                            (free & (second = 1 << track->alternateVoice))) {
                            ak_VoiceWrite(track->alternateVoice, &track->voice);
                            if (keys & voice) {
                                keys |= 1 << track->alternateVoice;
                                keys &= ~voice;
                            }
                        } else {
                            ak_VoiceWrite(track->voice.voice, &track->voice);
                        }
                    } else {
                        ak_VoiceWrite(track->voice.voice, &track->voice);
                    }
                }
                voices ^= voice;
            }
            voice <<= 1;
            track++;
            number++;
        } while (voices);
        ak_music_player->keyOn = 0;
    }
    voices = ak_effect_player->active;
    if (voices) {
        voice = 1 << FIRST_EFFECT_VOICE;
        track = ak_effect_tracks;
        keys |= ak_effect_player->keyOn;
        voices &= ak_effect_player->playing;
        do {
            if (voices & voice) {
                ak_VoiceWorkOutEffect(track, voice);
                voices ^= voice;
                if (track->voice.mask) {
                    ak_VoiceWrite(track->voice.voice, &track->voice);
                }
            }
            voice <<= 1;
            track++;
        } while (voices);
        ak_effect_player->keyOn = 0;
    }
    if (keys) {
        psx_SpuSetKey(1, keys);
    }
}

/* Adds the second voices of some tracks to a set of voices. */
void ak_VoicesAddSecond(Track *track, s32 *voicesOut, s32 voices, s32 free)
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

/* Lets go all keys that are to go up. */
void ak_VoicesKeyUp(void)
{
    s32 keys;
    s32 voices;
    s32 held;
    s32 free;

    keys = 0;
    if (ak_music_player[1].active) {
        held = ak_music_player[1].keyOff;
        held &= ak_second_music_voices;
        free = ~(ak_effect_player->active | ak_stream_voices);
        voices = held & free;
        if (voices) {
            ak_VoicesAddSecond(&ak_sound_tracks[SECOND_MUSIC], &keys, voices, free);
        }
        ak_music_player[1].keyOff = 0;
    }
    if (ak_music_player->active) {
        free = ~(ak_second_music_voices | ak_effect_player->active | ak_stream_voices);
        voices = free & ak_music_player->keyOff;
        if (voices) {
            ak_VoicesAddSecond(ak_sound_tracks, &keys, voices, free);
        }
        ak_music_player->keyOff = 0;
    }
    keys |= ak_effect_player->keyOff;
    ak_effect_player->keyOff = 0;
    if (keys) {
        psx_SpuSetKey(0, keys);
    }
}

/* Tells the sound chip which voices give noise. */
void ak_VoicesNoiseWrite(void)
{
    s32 noise;
    s32 voices;
    s32 held;
    s32 takenFromSecond;
    s32 takenFromMusic;

    noise = 0;
    held = ak_music_player[1].noiseVoices & ak_second_music_voices;
    takenFromSecond = ak_effect_player->active | ak_stream_voices;
    voices = held & ~takenFromSecond;
    if (voices) {
        ak_VoicesAddSecond(&ak_sound_tracks[SECOND_MUSIC], &noise, voices, ~takenFromSecond);
    }
    takenFromMusic = ak_second_music_voices | ak_effect_player->active | ak_stream_voices;
    voices = ~takenFromMusic & ak_music_player->noiseVoices;
    if (voices) {
        ak_VoicesAddSecond(ak_sound_tracks, &noise, voices, ~takenFromMusic);
    }
    noise |= ak_effect_player->noiseVoices;
    psx_SpuSetNoiseVoice(1, noise);
    noise ^= ALL_VOICES;
    psx_SpuSetNoiseVoice(0, noise);
}

/* Tells the sound chip which voices have reverb. */
void ak_VoicesReverbWrite(void)
{
    s32 reverb;
    s32 voices;
    s32 held;
    s32 takenFromSecond;
    s32 takenFromMusic;

    reverb = 0;
    held = ak_music_player[1].reverbVoices & ak_second_music_voices;
    takenFromSecond = ak_effect_player->active | ak_stream_voices;
    voices = held & ~takenFromSecond;
    if (voices) {
        ak_VoicesAddSecond(&ak_sound_tracks[SECOND_MUSIC], &reverb, voices, ~takenFromSecond);
    }
    if (ak_sound_driver_flags & REVERB_ON_ALL) {
        reverb = ALL_VOICES;
    } else {
        takenFromMusic = ak_second_music_voices | ak_effect_player->active | ak_stream_voices;
        voices = ~takenFromMusic & ak_music_player->reverbVoices;
        if (voices) {
            ak_VoicesAddSecond(ak_sound_tracks, &reverb, voices, ~takenFromMusic);
        }
    }
    reverb |= ak_effect_player->reverbVoices;
    psx_SpuSetReverbVoice(1, reverb);
    reverb ^= ALL_VOICES;
    psx_SpuSetReverbVoice(0, reverb);
}

/* Tells the sound chip which voices have a pitch that follows the voice before. */
void ak_VoicesModulationWrite(void)
{
    s32 modulated;
    s32 voices;
    s32 held;
    s32 takenFromSecond;
    s32 takenFromMusic;

    modulated = 0;
    held = ak_music_player[1].modulatedVoices & ak_second_music_voices;
    takenFromSecond = ak_effect_player->active | ak_stream_voices;
    voices = held & ~takenFromSecond;
    if (voices) {
        ak_VoicesAddSecond(&ak_sound_tracks[SECOND_MUSIC], &modulated, voices, ~takenFromSecond);
    }
    takenFromMusic = ak_second_music_voices | ak_effect_player->active | ak_stream_voices;
    voices = ~takenFromMusic & ak_music_player->modulatedVoices;
    if (voices) {
        ak_VoicesAddSecond(ak_sound_tracks, &modulated, voices, ~takenFromMusic);
    }
    modulated |= ak_effect_player->modulatedVoices;
    psx_SpuSetPitchLFOVoice(1, modulated);
    modulated ^= ALL_VOICES;
    psx_SpuSetPitchLFOVoice(0, modulated);
}

/* Is called by a root counter and runs the sound driver. The original counts the picture's lines to find out
 * how many ticks have gone by since the last call, which is always one here. */
void ak_SoundDriverTimer(void)
{
    ak_SoundDriverTick();
    if (ak_sound_driver_flags & RUN_FAST) {
        ak_SoundDriverTick();
    }
}
