/* Songs and sound effects are put on their tracks here, taken off them, and brought back. A song that
 * another one interrupts can be kept with all its tracks, and a song can fade out under the next. */
#include "ak_driver.h"
#include <string.h>

/* Ends the streamed sound. */
void ak_StreamStop(void)
{
    s32 voices;

    psx_SpuSetTransferCallback(NULL);
    psx_SpuSetIRQ(0);
    psx_SpuSetIRQCallback(NULL);
    psx_SpuSetKey(0, ak_stream_voices);
    voices = ak_stream_voices;
    if (voices & 0x10000) {
        ak_sound_tracks[16].voice.mask = VOICE_ALL;
    }
    if (voices & 0x20000) {
        ak_sound_tracks[17].voice.mask = VOICE_ALL;
    }
    ak_stream_voices = 0;
    ak_VoicesReverbWrite();
    ak_VoicesModulationWrite();
    ak_VoicesNoiseWrite();
}

/* Sets the kind of reverb that a song wants. */
void ak_ReverbTypeSet(s32 type)
{
    ak_StreamStop();
    psx_SpuGetReverbModeParam(&ak_reverb_attributes);
    if (ak_reverb_attributes.mode != type) {
        ak_music_player->reverbType = type;
        psx_SpuSetReverb(0);
        ak_reverb_attributes.mode = type | 0x100;
        ak_reverb_attributes.mask = 1;
        psx_SpuSetReverbModeParam(&ak_reverb_attributes);
        psx_SpuSetReverb(1);
    }
}

/* Copies a song into the driver's own memory. */
void ak_SongCopyIn(const u8 *song, u32 size)
{
    memcpy(ak_song_data, song, size & ~3u);
}

/* Makes a track ready to play the script of a sound effect. */
void ak_TrackResetForEffect(Track *track, u8 *script)
{
    track->script = script;
    track->instrumentVolume = 120;
    ak_TrackSetInstrument(track, 5);
    track->octave = 2;
    track->fineTune = 0;
    track->transpose = 0;
    track->portamentoTime = 0;
    track->pitchSlide = 0;
    track->slideHalfTones = 0;
    track->fixedNoteLength = 0;
    track->lastNoteLength = 0;
    track->pitchSlideTime = 0;
    track->volume = 0x32000000;
    track->volumeTime = 0;
    track->flags = 0;
    track->loopDepth = 0;
    track->noteJoining = 0;
    track->panSwing = 0;
    track->panSwingDepth = 0;
    track->tremoloDepth = 0;
    track->vibratoDepth = 0;
    track->panSwingDepthTime = 0;
    track->tremoloDepthTime = 0;
    track->vibratoDepthTime = 0;
    track->pitchModulationTime = 0;
    track->noiseTime = 0;
}

/* Starts the song that lies in the driver's memory. */
void ak_SongStart(void)
{
    u16 *offsets;
    s32 voices;
    s32 voice;
    Track *track;
    u32 offset;

    offsets = (u16 *)ak_song_data;
    voices = *(s32 *)offsets & ALL_VOICES;
    offsets += 2;
    voice = 1;
    track = ak_sound_tracks;
    ak_music_player->keyOff |= ALL_VOICES;
    ak_music_player->active = voices;
    if (voices) {
        do {
            if (voices & voice) {
                offset = *offsets++;
                voices ^= voice;
                track->script = (u8 *)offsets + offset;
                track->noteTime = START_MUSIC;
                track->instrumentVolume = 127;
                ak_TrackSetInstrument(track, 20);
                track->volume = 0x3FFF0000;
                track->balance = 0x4000;
                track->pan = 0x4000;
                track->song = (u8 *)ak_song_data;
                track->fineTune = 0;
                track->transpose = 0;
                track->pitchSlide = 0;
                track->slideHalfTones = 0;
                track->pitchSlideTime = 0;
                track->portamentoTime = 0;
                track->fixedNoteLength = 0;
                track->lastNoteLength = 0;
                track->balanceTime = 0;
                track->volumeTime = 0;
                track->panTime = 0;
                track->portamentoTime = 0;
                track->flags = 0;
                track->loopDepth = 0;
                track->noteJoining = 0;
                track->panSwing = 0;
                track->panSwingDepth = 0;
                track->tremoloDepth = 0;
                track->vibratoDepth = 0;
                track->panSwingDepthTime = 0;
                track->tremoloDepthTime = 0;
                track->vibratoDepthTime = 0;
                track->pitchModulationTime = 0;
                track->noiseTime = 0;
            }
            track++;
            voice <<= 1;
        } while (voices);
    }
    ak_music_player->tempo = 0xFFFF0000;
    ak_music_player->tempoCounter = 1;
    ak_music_player->tempoTime = 0;
    ak_music_player->reverbDepth = 0;
    ak_music_player->reverbDepthTime = 0;
    ak_music_player->reverbDepthStep = 0;
    ak_music_player->updateFlags = 0;
    ak_music_player->tick = 0;
    ak_music_player->ticksInBeat = 0;
    ak_music_player->beat = 0;
    ak_music_player->measure = 0;
    ak_music_player->noiseVoices = 0;
    ak_music_player->reverbVoices = 0;
    ak_music_player->modulatedVoices = 0;
    ak_music_player->condition = 0;
    ak_music_player->partPlaying = 0;
    ak_music_player->pauseWanted = 0;
    ak_music_player->playing = 0;
    ak_music_player->keyOn = 0;
    ak_music_player->alternateVoices = 0;
    ak_music_player->overlayVoices = 0;
    if (ak_sound_driver_flags & MUSIC_PAUSED) {
        ak_music_player->paused = ak_music_player->active;
        ak_music_player->active = 0;
    }
    ak_VoicesNoiseWrite();
    ak_VoicesReverbWrite();
    ak_VoicesModulationWrite();
}

/* Stops the music. */
void ak_SongStop(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = ak_music_player->active;
    if (voices) {
        track = ak_sound_tracks;
        voice = 1;
        voices |= ak_music_player->overlayVoices | ak_music_player->alternateVoices;
        ak_music_player->alternateVoices = 0;
        ak_music_player->overlayVoices = 0;
        ak_music_player->playing = 0;
        ak_music_player->keyOn = 0;
        ak_music_player->active = voices;
        ak_music_player->keyOff |= voices;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->noteTime = END_NOW;
                track->script = ak_track_end_script;
            }
            voice <<= 1;
            track++;
        } while (voices);
    }
}

/* Stops the music and the second music that is fading out under it. */
void ak_SongStopBoth(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = ak_music_player->active;
    if (voices) {
        track = ak_sound_tracks;
        voice = 1;
        voices |= ak_music_player->overlayVoices | ak_music_player->alternateVoices;
        ak_music_player->alternateVoices = 0;
        ak_music_player->overlayVoices = 0;
        ak_music_player->playing = 0;
        ak_music_player->keyOn = 0;
        ak_music_player->active = voices;
        ak_music_player->keyOff |= voices;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->noteTime = END_NOW;
                track->script = ak_track_end_script;
            }
            voice <<= 1;
            track++;
        } while (voices);
    }
    voices = ak_music_player[1].active;
    if (voices) {
        track = &ak_sound_tracks[SECOND_MUSIC];
        voice = 1;
        voices |= ak_music_player[1].overlayVoices | ak_music_player[1].alternateVoices;
        ak_music_player[1].alternateVoices = 0;
        ak_music_player[1].overlayVoices = 0;
        ak_music_player[1].playing = 0;
        ak_music_player[1].keyOn = 0;
        ak_music_player[1].active = voices;
        ak_music_player[1].keyOff |= voices;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->noteTime = END_NOW;
                track->script = ak_track_end_script;
            }
            voice <<= 1;
            track++;
        } while (voices);
    }
}

/* Starts a sound effect on two voices side by side. */
void ak_EffectStart(u16 pan, u16 trackNumber, u8 *first, u8 *second)
{
    s32 voices;
    Track *track;

    voices = 0;
    pan = (pan & 0x7F) << 8;
    track = &ak_sound_tracks[trackNumber];
    track[0].noteTime = START_EFFECT;
    track[1].noteTime = START_EFFECT;
    track[0].script = ak_track_end_script;
    track[1].script = ak_track_end_script;
    track[0].kind = KIND_EFFECT;
    track[1].kind = KIND_EFFECT;
    track[0].tickCount = -1;
    track[1].tickCount = -1;
    if (first) {
        voices = 1;
        ak_TrackResetForEffect(track, first);
        track->pan = pan;
        track->panTime = 0;
    }
    track++;
    if (second) {
        voices |= 2;
        ak_TrackResetForEffect(track, second);
        track->pan = pan;
        track->panTime = 0;
    }
    voices <<= trackNumber - (EFFECTS - FIRST_EFFECT_VOICE);
    ak_effect_player->active |= voices;
    voices = (3 << (trackNumber - (EFFECTS - FIRST_EFFECT_VOICE))) & ak_effect_player->active;
    ak_effect_player->keyOff |= voices;
    voices = ~voices;
    ak_effect_player->keyOn &= voices;
    ak_effect_player->playing &= voices;
    ak_effect_player->noiseVoices &= voices;
    ak_effect_player->reverbVoices &= voices;
    ak_effect_player->modulatedVoices &= voices;
    if (ak_sound_driver_flags & EFFECTS_PAUSED) {
        voices = ak_effect_player->active;
        if (ak_effect_tracks[6].kind == KIND_MENU_EFFECT) {
            ak_effect_player->active = voices & MENU_EFFECT_VOICES;
            voices &= NOT_MENU_EFFECT_VOICES;
        } else {
            ak_effect_player->active = 0;
        }
        ak_effect_player->paused |= voices;
    }
    ak_VoicesNoiseWrite();
    ak_VoicesReverbWrite();
    ak_VoicesModulationWrite();
}

/* Starts a sound of the menu on the last two voices. */
void ak_EffectStartMenu(u8 *first, u8 *second)
{
    s32 voices;
    Track *track;

    voices = 0;
    track = ak_menu_effect_tracks;
    ak_effect_tracks[6].noteTime = START_EFFECT;
    ak_effect_tracks[7].noteTime = START_EFFECT;
    track->script = ak_track_end_script;
    ak_effect_tracks[7].script = ak_track_end_script;
    ak_effect_tracks[6].kind = KIND_MENU_EFFECT;
    ak_effect_tracks[7].kind = KIND_MENU_EFFECT;
    ak_effect_tracks[6].tickCount = -1;
    ak_effect_tracks[7].tickCount = -1;
    if (first) {
        voices = 1;
        ak_TrackResetForEffect(track, first);
        ak_effect_tracks[6].pan = 0x4000;
        ak_effect_tracks[6].panTime = 0;
    }
    if (second) {
        voices |= 2;
        track++;
        ak_TrackResetForEffect(track, second);
        ak_effect_tracks[7].pan = 0x4000;
        ak_effect_tracks[7].panTime = 0;
    }
    voices <<= 22;
    ak_effect_player->active |= voices;
    voices = MENU_EFFECT_VOICES;
    ak_effect_player->keyOff |= voices;
    voices = ~voices;
    ak_effect_player->keyOn &= voices;
    ak_effect_player->playing &= voices;
    ak_effect_player->noiseVoices &= voices;
    ak_effect_player->reverbVoices &= voices;
    ak_effect_player->modulatedVoices &= voices;
    ak_VoicesNoiseWrite();
    ak_VoicesReverbWrite();
    ak_VoicesModulationWrite();
    ak_effect_player->paused &= voices;
}

/* Stops all sound effects but the menu's. */
void ak_EffectsStop(void)
{
    Track *track;
    u16 i;
    s32 voices;

    track = ak_effect_tracks;
    i = EFFECTS;
    do {
        i++;
        if (track->kind != KIND_MENU_EFFECT) {
            track->noteTime = END_NOW;
            track->script = ak_track_end_script;
        }
        track++;
    } while (i < EFFECTS + 8);
    if (ak_effect_tracks[6].kind == KIND_MENU_EFFECT) {
        ak_effect_player->keyOn &= MENU_EFFECT_VOICES;
        ak_effect_player->playing &= MENU_EFFECT_VOICES;
        voices = ak_effect_player->keyOff & NOT_MENU_EFFECT_VOICES;
        ak_effect_player->keyOff = voices & ak_effect_player->active;
    } else {
        ak_effect_player->keyOn = 0;
        ak_effect_player->playing = 0;
        ak_effect_player->keyOff = ak_effect_player->active;
    }
}

/* Ends the effects on some of the voices to make room for a new one. */
void ak_EffectsMakeRoom(u16 channel, s32 pairs)
{
    Track *track;
    u16 count;

    track = &ak_effect_tracks[channel + 1];
    count = pairs * 2;
    switch ((u16)pairs) {
    case 1:
        ak_effect_player->keyOn &= ~(3 << (channel + FIRST_EFFECT_VOICE));
        ak_effect_player->playing &= ~(3 << (channel + FIRST_EFFECT_VOICE));
        ak_effect_player->keyOff |= 3 << (channel + FIRST_EFFECT_VOICE);
        break;
    case 2:
        ak_effect_player->keyOn &= ~0x3C0000;
        ak_effect_player->playing &= ~0x3C0000;
        ak_effect_player->keyOff |= 0x3C0000;
        break;
    case 3:
        ak_effect_player->keyOn &= ~0x3F0000;
        ak_effect_player->playing &= ~0x3F0000;
        ak_effect_player->keyOff |= 0x3F0000;
        break;
    case 4:
        ak_effect_player->keyOn &= ~0xFF0000;
        ak_effect_player->playing &= ~0xFF0000;
        ak_effect_player->keyOff |= 0xFF0000;
        break;
    }
    while (count != 0) {
        track->noteTime = END_NOW;
        track->script = ak_track_end_script;
        count--;
        track--;
    }
}

/* Finds the two scripts of a sound effect. */
void ak_EffectFindScripts(u8 **first, u8 **second, u16 effect)
{
    effect = (effect & 0x3FF) * 2;
    *first = ak_effect_offsets[effect] != NO_SCRIPT ? ak_effect_scripts + ak_effect_offsets[effect] : NULL;
    effect++;
    *second = ak_effect_offsets[effect] != NO_SCRIPT ? ak_effect_scripts + ak_effect_offsets[effect] : NULL;
}

/* Has the volume of all music voices worked out again. */
void ak_SongVolumeRenew(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = ak_music_player->active;
    track = ak_sound_tracks;
    if (voices) {
        voice = 1;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->voice.mask |= VOICE_VOLUME;
            }
            track++;
            voice <<= 1;
        } while (voices);
    }
}

/* Has the volume of all effect voices worked out again. */
void ak_EffectsVolumeRenew(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = ak_effect_player->active;
    track = ak_effect_tracks;
    if (voices) {
        voice = 1 << FIRST_EFFECT_VOICE;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->voice.mask |= VOICE_VOLUME;
            }
            track++;
            voice <<= 1;
        } while (voices);
    }
}

/* Finds out which voices of the music still sound, before the song is kept or replaced. */
void ak_SongFindSounding(void)
{
    s32 voices;
    s32 voice;
    s32 other;
    Track *track;

    voices = (ak_music_player->active | ak_music_player->overlayVoices) & ~(ak_effect_player->active | ak_stream_voices);
    if (voices) {
        voice = 1;
        track = ak_sound_tracks;
        ak_music_player->keyOn = ak_music_player->playing;
        do {
            if (voices & voice) {
                if (psx_SpuGetKeyStatus(voice) == 1) {
                    if (track->flags & TRACK_ALTERNATE) {
                        track->flags |= TRACK_ALTERNATE_SOUNDS;
                    }
                    ak_music_player->keyOn |= voice;
                } else if ((track->flags & (TRACK_ALTERNATE | TRACK_ALTERNATE_SOUNDS)) ==
                               (TRACK_ALTERNATE | TRACK_ALTERNATE_SOUNDS) &&
                           (~(ak_effect_player->active | ak_stream_voices) & (other = 1 << track->alternateVoice)) &&
                           psx_SpuGetKeyStatus(other) == 1) {
                    ak_music_player->keyOn |= voice;
                } else {
                    ak_music_player->keyOn &= ~voice;
                    ak_music_player->playing &= ~voice;
                }
                voices ^= voice;
            }
            track++;
            voice <<= 1;
        } while (voices);
    }
}

/* Finds out which sound effects are worth keeping when they are put aside. */
void ak_EffectsFindSounding(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = ak_effect_player->active;
    if (voices) {
        voice = 1 << FIRST_EFFECT_VOICE;
        track = ak_effect_tracks;
        ak_effect_player->keyOn = ak_effect_player->playing;
        do {
            if (voices & voice) {
                if (ak_TrackIsEndless(track) == 202) {
                    if (psx_SpuGetKeyStatus(voice) == 1) {
                        ak_effect_player->keyOn |= voice;
                    } else {
                        ak_effect_player->keyOn &= ~voice;
                        ak_effect_player->playing &= ~voice;
                    }
                    track->voice.mask = VOICE_ALL;
                } else if (track->kind != KIND_MENU_EFFECT) {
                    ak_effect_player->active &= ~voice;
                    ak_effect_player->keyOn &= ~voice;
                    ak_effect_player->playing &= ~voice;
                }
                voices ^= voice;
            }
            track++;
            voice <<= 1;
        } while (voices);
    }
}

/* Goes on with a song that was kept. */
void ak_SongBringBack(u16 place)
{
    s32 *from;
    s32 *to;
    u16 count;
    s32 voices;
    s32 voice;
    Track *track;

    ak_music_player->active = ak_kept_music[place].active;
    ak_music_player->keyOn = ak_kept_music[place].keyOn;
    ak_music_player->playing = ak_kept_music[place].playing;
    ak_music_player->tempo = ak_kept_music[place].tempo;
    ak_music_player->tempoStep = ak_kept_music[place].tempoStep;
    ak_music_player->tempoTime = ak_kept_music[place].tempoTime;
    ak_music_player->tempoCounter = ak_kept_music[place].tempoCounter;
    ak_music_player->overlayVoices = ak_kept_music[place].overlayVoices;
    ak_music_player->alternateVoices = ak_kept_music[place].alternateVoices;
    ak_music_player->songId = ak_kept_music[place].songId;
    ak_music_player->partPlaying = ak_kept_music[place].partPlaying;
    ak_music_player->condition = ak_kept_music[place].condition;
    ak_music_player->reverbDepth = ak_kept_music[place].reverbDepth;
    ak_music_player->reverbDepthStep = ak_kept_music[place].reverbDepthStep;
    ak_music_player->reverbDepthTime = ak_kept_music[place].reverbDepthTime;
    ak_music_player->noiseClock = ak_kept_music[place].noiseClock;
    ak_music_player->noiseVoices = ak_kept_music[place].noiseVoices;
    ak_music_player->reverbVoices = ak_kept_music[place].reverbVoices;
    ak_music_player->modulatedVoices = ak_kept_music[place].modulatedVoices;
    ak_music_player->pauseWanted = ak_kept_music[place].pauseWanted;
    ak_music_player->updateFlags = ak_kept_music[place].updateFlags;
    ak_music_player->beatsInMeasure = ak_kept_music[place].beatsInMeasure;
    ak_music_player->beat = ak_kept_music[place].beat;
    ak_music_player->ticksInBeat = ak_kept_music[place].ticksInBeat;
    ak_music_player->tick = ak_kept_music[place].tick - 2;
    ak_music_player->measure = ak_kept_music[place].measure;
    ak_music_player->updateFlags |= UPDATE_REVERB;
    from = (s32 *)(place == 0 ? ak_kept_tracks[0] : ak_kept_tracks[1]);
    count = MUSIC_WORDS;
    to = (s32 *)ak_sound_tracks;
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    voices = ak_music_player->active;
    if (voices) {
        count = VOICES;
        track = ak_sound_tracks;
        voice = 1;
        do {
            if (!(voices & voice)) {
                track->noteTime = END_NOW;
                track->script = ak_track_end_script;
            }
            count--;
            track++;
            voice <<= 1;
        } while (count != 0);
    }
    voices |= ak_music_player->overlayVoices;
    ak_music_player->keyOff = ~ak_music_player->keyOn & ALL_VOICES;
    track = ak_sound_tracks;
    if (voices) {
        voice = 1;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->noteTime += 0x202;
                track->voice.mask |= VOICE_ALL;
            }
            track++;
            voice <<= 1;
        } while (voices);
    }
    ak_VoicesNoiseWrite();
    ak_VoicesReverbWrite();
    ak_VoicesModulationWrite();
    if (ak_music_volume_time == 0 && ak_voice_fades[0].time == 0) {
        ak_music_volume_step = (ak_music_volume - 0xA0000) / 60;
        ak_music_volume_time = 60;
        ak_music_volume = 0xA0000;
    }
    ak_kept_music[place].songId = 0;
    if (ak_sound_driver_flags & MUSIC_PAUSED) {
        ak_music_player->paused = ak_music_player->active;
        ak_music_player->active = 0;
    }
}

/* Moves the music to the second place, where it will fade out under the next song. */
void ak_SongMoveToFadeOut(void)
{
    s32 *from;
    s32 *to;
    Track *track;
    u16 count;
    u16 left;
    s32 step;

    count = MUSIC_WORDS;
    from = (s32 *)ak_sound_tracks;
    to = (s32 *)&ak_sound_tracks[SECOND_MUSIC];
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    count = STATE_WORDS;
    from = (s32 *)&ak_music_player[0];
    to = (s32 *)&ak_music_player[1];
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    from = ak_song_data;
    to = ak_song_data + SONG_WORDS;
    count = SONG_WORDS;
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    track = &ak_sound_tracks[SECOND_MUSIC];
    count = VOICES;
    do {
        count--;
        track->script += SONG_WORDS * 4;
        track->song += SONG_WORDS * 4;
        track->loopStarts[0] += SONG_WORDS * 4;
        track->loopStarts[1] += SONG_WORDS * 4;
        track->loopStarts[2] += SONG_WORDS * 4;
        track->loopStarts[3] += SONG_WORDS * 4;
        track->overlayVoice += VOICES;
        track++;
    } while (count != 0);
    count = 0;
    left = VOICES;
    do {
        ak_voice_fades[count].level = 0x7F8000;
        step = 0x7F8000 / (ak_music_fade_ticks * left);
        ak_voice_fades[count].time = left * ak_music_fade_ticks;
        ak_voice_fades[count].step = -step;
        count++;
        left--;
    } while (count < VOICES);
    ak_second_music_voices = ALL_VOICES;
    ak_sound_driver_flags &= ~EFFECTS_PUT_ASIDE;
}

/* Copies a player of music with its 24 tracks. */
void ak_SongStateCopy(s32 *tracks, s32 *toTracks, s32 *state, s32 *toState)
{
    u16 count;

    count = MUSIC_WORDS;
    do {
        count--;
        *toTracks++ = *tracks++;
    } while (count != 0);
    count = STATE_WORDS;
    do {
        count--;
        *toState++ = *state++;
    } while (count != 0);
}
