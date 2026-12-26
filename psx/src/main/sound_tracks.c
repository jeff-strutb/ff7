/* Songs and sound effects are put on their tracks here, taken off them, and brought back. A song that
 * another one interrupts can be kept with all its tracks, and a song can fade out under the next. */
#include "sound_driver.h"

extern Track menu_effect_tracks[];              /* the menu's two of the effect tracks: effect_tracks from 6 on */

/*
 * @routine main 80029A50 StreamStop
 * WHAT IT DOES: Ends the streamed sound.
 * HOW: Takes the library's routines off the interrupts, lets the keys go and has the voices 16 and 17
 *      written anew, as the stream changed them behind the driver's back.
 * Entry: nothing. Exit: stream_voices is 0.
 */
void StreamStop(void)
{
    s32 voices;

    SpuSetTransferCallback(NULL);
    SpuSetIRQ(0);
    SpuSetIRQCallback(NULL);
    SpuSetKey(0, stream_voices);
    voices = stream_voices;
    if (voices & 0x10000) {
        sound_tracks[16].voice.mask = VOICE_ALL;
    }
    if (voices & 0x20000) {
        sound_tracks[17].voice.mask = VOICE_ALL;
    }
    stream_voices = 0;
    VoicesReverbWrite();
    VoicesModulationWrite();
    VoicesNoiseWrite();
}

/*
 * @routine main 80029AF0 ReverbTypeSet
 * WHAT IT DOES: Sets the kind of reverb that a song wants.
 * HOW: Ends the streamed sound first. Does nothing more if the kind is set already.
 * Entry: the kind. Exit: the sound chip's reverb.
 */
void ReverbTypeSet(s32 type)
{
    StreamStop();
    SpuGetReverbModeParam(&reverb_attributes);
    if (reverb_attributes.mode != type) {
        music_player->reverbType = type;
        SpuSetReverb(0);
        reverb_attributes.mode = type | 0x100;
        reverb_attributes.mask = 1;
        SpuSetReverbModeParam(&reverb_attributes);
        SpuSetReverb(1);
    }
}

/*
 * @routine main 80029B78 SongCopyIn
 * WHAT IT DOES: Copies a song into the driver's own memory.
 * HOW: Word by word.
 * Entry: the song, its size. Exit: song_data.
 */
void SongCopyIn(s32 *song, u32 size)
{
    s32 *to;

    size >>= 2;
    to = song_data;
    while (size != 0) {
        size--;
        *to++ = *song++;
    }
}

/*
 * @routine main 80029BAC TrackResetForEffect
 * WHAT IT DOES: Makes a track ready to play the script of a sound effect.
 * HOW: Instrument 5, octave 2, a middling volume, and nothing that slides or swings.
 * Entry: the track, the script. Exit: the track.
 */
void TrackResetForEffect(Track *track, u8 *script)
{
    track->script = script;
    track->instrumentVolume = 120;
    TrackSetInstrument(track, 5);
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

/*
 * @routine main 80029C48 SongStart
 * WHAT IT DOES: Starts the song that lies in the driver's memory.
 * HOW: The song begins with the set of its voices. For each voice follows how far away its script is,
 *      counted from behind that number. The player's values start afresh. If the music is stopped for a
 *      while, the song waits.
 * Entry: nothing. Exit: the tracks and music_player.
 */
void SongStart(void)
{
    u16 *offsets;
    s32 voices;
    s32 voice;
    Track *track;
    u32 offset;

    offsets = (u16 *)song_data;
    voices = *(s32 *)offsets & ALL_VOICES;
    offsets += 2;
    voice = 1;
    track = sound_tracks;
    music_player->keyOff |= ALL_VOICES;
    music_player->active = voices;
    if (voices) {
        do {
            if (voices & voice) {
                offset = *offsets++;
                voices ^= voice;
                track->script = (u8 *)(offset + (u32)offsets);
                track->noteTime = START_MUSIC;
                track->instrumentVolume = 127;
                TrackSetInstrument(track, 20);
                track->volume = 0x3FFF0000;
                track->balance = 0x4000;
                track->pan = 0x4000;
                track->song = (u8 *)song_data;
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
    music_player->tempo = 0xFFFF0000;
    music_player->tempoCounter = 1;
    music_player->tempoTime = 0;
    music_player->reverbDepth = 0;
    music_player->reverbDepthTime = 0;
    music_player->reverbDepthStep = 0;
    music_player->updateFlags = 0;
    music_player->tick = 0;
    music_player->ticksInBeat = 0;
    music_player->beat = 0;
    music_player->measure = 0;
    music_player->noiseVoices = 0;
    music_player->reverbVoices = 0;
    music_player->modulatedVoices = 0;
    music_player->condition = 0;
    music_player->partPlaying = 0;
    music_player->pauseWanted = 0;
    music_player->playing = 0;
    music_player->keyOn = 0;
    music_player->alternateVoices = 0;
    music_player->overlayVoices = 0;
    if (sound_driver_flags & MUSIC_PAUSED) {
        music_player->paused = music_player->active;
        music_player->active = 0;
    }
    VoicesNoiseWrite();
    VoicesReverbWrite();
    VoicesModulationWrite();
}

/*
 * @routine main 80029E98 SongStop
 * WHAT IT DOES: Stops the music.
 * HOW: Lets the keys of all its voices go and gives their tracks a script that ends at once.
 * Entry: nothing. Exit: the tracks and music_player.
 */
void SongStop(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = music_player->active;
    if (voices) {
        track = sound_tracks;
        voice = 1;
        voices |= music_player->overlayVoices | music_player->alternateVoices;
        music_player->alternateVoices = 0;
        music_player->overlayVoices = 0;
        music_player->playing = 0;
        music_player->keyOn = 0;
        music_player->active = voices;
        music_player->keyOff |= voices;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->noteTime = END_NOW;
                track->script = track_end_script;
            }
            voice <<= 1;
            track++;
        } while (voices);
    }
}

/*
 * @routine main 80029F44 SongStopBoth
 * WHAT IT DOES: Stops the music and the second music that is fading out under it.
 * HOW: The same as SongStop, once for each.
 * Entry: nothing. Exit: the tracks and both players.
 */
void SongStopBoth(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = music_player->active;
    if (voices) {
        track = sound_tracks;
        voice = 1;
        voices |= music_player->overlayVoices | music_player->alternateVoices;
        music_player->alternateVoices = 0;
        music_player->overlayVoices = 0;
        music_player->playing = 0;
        music_player->keyOn = 0;
        music_player->active = voices;
        music_player->keyOff |= voices;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->noteTime = END_NOW;
                track->script = track_end_script;
            }
            voice <<= 1;
            track++;
        } while (voices);
    }
    voices = music_player[1].active;
    if (voices) {
        track = &sound_tracks[SECOND_MUSIC];
        voice = 1;
        voices |= music_player[1].overlayVoices | music_player[1].alternateVoices;
        music_player[1].alternateVoices = 0;
        music_player[1].overlayVoices = 0;
        music_player[1].playing = 0;
        music_player[1].keyOn = 0;
        music_player[1].active = voices;
        music_player[1].keyOff |= voices;
        do {
            if (voices & voice) {
                voices ^= voice;
                track->noteTime = END_NOW;
                track->script = track_end_script;
            }
            voice <<= 1;
            track++;
        } while (voices);
    }
}

/*
 * @routine main 8002A094 EffectStart
 * WHAT IT DOES: Starts a sound effect on two voices side by side.
 * HOW: The tracks are counted from the second music's end, so 48 is voice 16. An effect may have a script
 *      for only one of the two. If the effects are stopped for a while, only the menu's sound on.
 * Entry: the pan, the first track, the two scripts or 0. Exit: the tracks and effect_player.
 */
void EffectStart(u16 pan, u16 trackNumber, u8 *first, u8 *second)
{
    s32 voices;
    Track *track;

    voices = 0;
    pan = (pan & 0x7F) << 8;
    track = &sound_tracks[trackNumber];
    track[0].noteTime = START_EFFECT;
    track[1].noteTime = START_EFFECT;
    track[0].script = track_end_script;
    track[1].script = track_end_script;
    track[0].kind = KIND_EFFECT;
    track[1].kind = KIND_EFFECT;
    track[0].tickCount = -1;
    track[1].tickCount = -1;
    if (first) {
        voices = 1;
        TrackResetForEffect(track, first);
        track->pan = pan;
        track->panTime = 0;
    }
    track++;
    if (second) {
        voices |= 2;
        TrackResetForEffect(track, second);
        track->pan = pan;
        track->panTime = 0;
    }
    voices <<= trackNumber - (EFFECTS - FIRST_EFFECT_VOICE);
    effect_player->active |= voices;
    voices = (3 << (trackNumber - (EFFECTS - FIRST_EFFECT_VOICE))) & effect_player->active;
    effect_player->keyOff |= voices;
    voices = ~voices;
    effect_player->keyOn &= voices;
    effect_player->playing &= voices;
    effect_player->noiseVoices &= voices;
    effect_player->reverbVoices &= voices;
    effect_player->modulatedVoices &= voices;
    if (sound_driver_flags & EFFECTS_PAUSED) {
        voices = effect_player->active;
        if (effect_tracks[6].kind == KIND_MENU_EFFECT) {
            effect_player->active = voices & MENU_EFFECT_VOICES;
            voices &= NOT_MENU_EFFECT_VOICES;
        } else {
            effect_player->active = 0;
        }
        effect_player->paused |= voices;
    }
    VoicesNoiseWrite();
    VoicesReverbWrite();
    VoicesModulationWrite();
}

/*
 * @routine main 8002A28C EffectStartMenu
 * WHAT IT DOES: Starts a sound of the menu on the last two voices.
 * HOW: Its tracks are marked, so that a stop of the other effects leaves them alone.
 * Entry: the two scripts or 0. Exit: the tracks and effect_player.
 */
void EffectStartMenu(u8 *first, u8 *second)
{
    s32 voices;
    Track *track;

    voices = 0;
    track = menu_effect_tracks;
    effect_tracks[6].noteTime = START_EFFECT;
    effect_tracks[7].noteTime = START_EFFECT;
    track->script = track_end_script;
    effect_tracks[7].script = track_end_script;
    effect_tracks[6].kind = KIND_MENU_EFFECT;
    effect_tracks[7].kind = KIND_MENU_EFFECT;
    effect_tracks[6].tickCount = -1;
    effect_tracks[7].tickCount = -1;
    if (first) {
        voices = 1;
        TrackResetForEffect(track, first);
        effect_tracks[6].pan = 0x4000;
        effect_tracks[6].panTime = 0;
    }
    if (second) {
        voices |= 2;
        track++;
        TrackResetForEffect(track, second);
        effect_tracks[7].pan = 0x4000;
        effect_tracks[7].panTime = 0;
    }
    voices <<= 22;
    effect_player->active |= voices;
    voices = MENU_EFFECT_VOICES;
    effect_player->keyOff |= voices;
    voices = ~voices;
    effect_player->keyOn &= voices;
    effect_player->playing &= voices;
    effect_player->noiseVoices &= voices;
    effect_player->reverbVoices &= voices;
    effect_player->modulatedVoices &= voices;
    VoicesNoiseWrite();
    VoicesReverbWrite();
    VoicesModulationWrite();
    effect_player->paused &= voices;
}

/*
 * @routine main 8002A43C EffectsStop
 * WHAT IT DOES: Stops all sound effects but the menu's.
 * HOW: Their tracks get a script that ends at once, and their keys go up.
 * Entry: nothing. Exit: the tracks and effect_player.
 */
void EffectsStop(void)
{
    Track *track;
    u16 i;
    s32 voices;

    track = effect_tracks;
    i = EFFECTS;
    do {
        i++;
        if (track->kind != KIND_MENU_EFFECT) {
            track->noteTime = END_NOW;
            track->script = track_end_script;
        }
        track++;
    } while (i < EFFECTS + 8);
    if (effect_tracks[6].kind == KIND_MENU_EFFECT) {
        effect_player->keyOn &= MENU_EFFECT_VOICES;
        effect_player->playing &= MENU_EFFECT_VOICES;
        voices = effect_player->keyOff & NOT_MENU_EFFECT_VOICES;
        effect_player->keyOff = voices & effect_player->active;
    } else {
        effect_player->keyOn = 0;
        effect_player->playing = 0;
        effect_player->keyOff = effect_player->active;
    }
}

/*
 * @routine main 8002A510 EffectsMakeRoom
 * WHAT IT DOES: Ends the effects on some of the voices to make room for a new one.
 * HOW: One pair may lie anywhere. Two, three and four pairs are always the same voices. The tracks get a
 *      script that ends at once, from the last down.
 * Entry: the first of the last pair's voices, counted from 16; how many pairs. Exit: effect_player and the
 *      tracks.
 */
void EffectsMakeRoom(u16 channel, s32 pairs)
{
    Track *track;
    u16 count;

    track = &effect_tracks[channel + 1];
    count = pairs * 2;
    switch ((u16)pairs) {
    case 1:
        effect_player->keyOn &= ~(3 << (channel + FIRST_EFFECT_VOICE));
        effect_player->playing &= ~(3 << (channel + FIRST_EFFECT_VOICE));
        effect_player->keyOff |= 3 << (channel + FIRST_EFFECT_VOICE);
        break;
    case 2:
        effect_player->keyOn &= ~0x3C0000;
        effect_player->playing &= ~0x3C0000;
        effect_player->keyOff |= 0x3C0000;
        break;
    case 3:
        effect_player->keyOn &= ~0x3F0000;
        effect_player->playing &= ~0x3F0000;
        effect_player->keyOff |= 0x3F0000;
        break;
    case 4:
        effect_player->keyOn &= ~0xFF0000;
        effect_player->playing &= ~0xFF0000;
        effect_player->keyOff |= 0xFF0000;
        break;
    }
    while (count != 0) {
        track->noteTime = END_NOW;
        track->script = track_end_script;
        count--;
        track--;
    }
}

/*
 * @routine main 8002A6C4 EffectFindScripts
 * WHAT IT DOES: Finds the two scripts of a sound effect.
 * HOW: The table has two offsets for each effect; 0xFFFF means that there is no script.
 * Entry: where the scripts go, the effect. Exit: two pointers, 0 for none.
 */
void EffectFindScripts(u8 **first, u8 **second, u16 effect)
{
    effect = (effect & 0x3FF) * 2;
    *first = effect_offsets[effect] != NO_SCRIPT ? effect_scripts + effect_offsets[effect] : NULL;
    effect++;
    *second = effect_offsets[effect] != NO_SCRIPT ? effect_scripts + effect_offsets[effect] : NULL;
}

/*
 * @routine main 8002A748 SongVolumeRenew
 * WHAT IT DOES: Has the volume of all music voices worked out again.
 * HOW: Marks it as changed.
 * Entry: nothing. Exit: the masks of the tracks' voices.
 */
void SongVolumeRenew(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = music_player->active;
    track = sound_tracks;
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

/*
 * @routine main 8002A798 EffectsVolumeRenew
 * WHAT IT DOES: Has the volume of all effect voices worked out again.
 * HOW: Marks it as changed.
 * Entry: nothing. Exit: the masks of the tracks' voices.
 */
void EffectsVolumeRenew(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = effect_player->active;
    track = effect_tracks;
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

/*
 * @routine main 8002A7E8 SongFindSounding
 * WHAT IT DOES: Finds out which voices of the music still sound, before the song is kept or replaced.
 * HOW: Asks the sound chip. A voice that takes turns with another counts as sounding if the other does.
 * Entry: nothing. Exit: music_player with the keys that must go down again when the song comes back.
 */
void SongFindSounding(void)
{
    s32 voices;
    s32 voice;
    s32 other;
    Track *track;

    voices = (music_player->active | music_player->overlayVoices) & ~(effect_player->active | stream_voices);
    if (voices) {
        voice = 1;
        track = sound_tracks;
        music_player->keyOn = music_player->playing;
        do {
            if (voices & voice) {
                if (SpuGetKeyStatus(voice) == 1) {
                    if (track->flags & TRACK_ALTERNATE) {
                        track->flags |= TRACK_ALTERNATE_SOUNDS;
                    }
                    music_player->keyOn |= voice;
                } else if ((track->flags & (TRACK_ALTERNATE | TRACK_ALTERNATE_SOUNDS)) ==
                               (TRACK_ALTERNATE | TRACK_ALTERNATE_SOUNDS) &&
                           (~(effect_player->active | stream_voices) & (other = 1 << track->alternateVoice)) &&
                           SpuGetKeyStatus(other) == 1) {
                    music_player->keyOn |= voice;
                } else {
                    music_player->keyOn &= ~voice;
                    music_player->playing &= ~voice;
                }
                voices ^= voice;
            }
            track++;
            voice <<= 1;
        } while (voices);
    }
}

/*
 * @routine main 8002A958 EffectsFindSounding
 * WHAT IT DOES: Finds out which sound effects are worth keeping when they are put aside.
 * HOW: Only effects whose script goes round for ever are kept, and the menu's. For the others the voice
 *      is given up.
 * Entry: nothing. Exit: effect_player.
 */
void EffectsFindSounding(void)
{
    s32 voices;
    s32 voice;
    Track *track;

    voices = effect_player->active;
    if (voices) {
        voice = 1 << FIRST_EFFECT_VOICE;
        track = effect_tracks;
        effect_player->keyOn = effect_player->playing;
        do {
            if (voices & voice) {
                if (TrackIsEndless(track) == 202) {
                    if (SpuGetKeyStatus(voice) == 1) {
                        effect_player->keyOn |= voice;
                    } else {
                        effect_player->keyOn &= ~voice;
                        effect_player->playing &= ~voice;
                    }
                    track->voice.mask = VOICE_ALL;
                } else if (track->kind != KIND_MENU_EFFECT) {
                    effect_player->active &= ~voice;
                    effect_player->keyOn &= ~voice;
                    effect_player->playing &= ~voice;
                }
                voices ^= voice;
            }
            track++;
            voice <<= 1;
        } while (voices);
    }
}

/*
 * @routine main 8002AABC SongBringBack
 * WHAT IT DOES: Goes on with a song that was kept.
 * HOW: Takes back the player and its tracks, ends the tracks without a voice, and has all voices written
 *      anew. If no volume is on its way already, the music comes in from a volume of 10 within a second.
 * Entry: the place, 0 or 1. Exit: the tracks and music_player; the place is free.
 */
void SongBringBack(u16 place)
{
    s32 *from;
    s32 *to;
    u16 count;
    s32 voices;
    s32 voice;
    Track *track;

    music_player->active = kept_music[place].active;
    music_player->keyOn = kept_music[place].keyOn;
    music_player->playing = kept_music[place].playing;
    music_player->tempo = kept_music[place].tempo;
    music_player->tempoStep = kept_music[place].tempoStep;
    music_player->tempoTime = kept_music[place].tempoTime;
    music_player->tempoCounter = kept_music[place].tempoCounter;
    music_player->overlayVoices = kept_music[place].overlayVoices;
    music_player->alternateVoices = kept_music[place].alternateVoices;
    music_player->songId = kept_music[place].songId;
    music_player->partPlaying = kept_music[place].partPlaying;
    music_player->condition = kept_music[place].condition;
    music_player->reverbDepth = kept_music[place].reverbDepth;
    music_player->reverbDepthStep = kept_music[place].reverbDepthStep;
    music_player->reverbDepthTime = kept_music[place].reverbDepthTime;
    music_player->noiseClock = kept_music[place].noiseClock;
    music_player->noiseVoices = kept_music[place].noiseVoices;
    music_player->reverbVoices = kept_music[place].reverbVoices;
    music_player->modulatedVoices = kept_music[place].modulatedVoices;
    music_player->pauseWanted = kept_music[place].pauseWanted;
    music_player->updateFlags = kept_music[place].updateFlags;
    music_player->beatsInMeasure = kept_music[place].beatsInMeasure;
    music_player->beat = kept_music[place].beat;
    music_player->ticksInBeat = kept_music[place].ticksInBeat;
    music_player->tick = kept_music[place].tick - 2;
    music_player->measure = kept_music[place].measure;
    music_player->updateFlags |= UPDATE_REVERB;
    from = (s32 *)(place == 0 ? kept_tracks[0] : kept_tracks[1]);
    count = MUSIC_WORDS;
    to = (s32 *)sound_tracks;
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    voices = music_player->active;
    if (voices) {
        count = VOICES;
        track = sound_tracks;
        voice = 1;
        do {
            if (!(voices & voice)) {
                track->noteTime = END_NOW;
                track->script = track_end_script;
            }
            count--;
            track++;
            voice <<= 1;
        } while (count != 0);
    }
    voices |= music_player->overlayVoices;
    music_player->keyOff = ~music_player->keyOn & ALL_VOICES;
    track = sound_tracks;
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
    VoicesNoiseWrite();
    VoicesReverbWrite();
    VoicesModulationWrite();
    if (music_volume_time == 0 && voice_fades[0].time == 0) {
        music_volume_step = (music_volume - 0xA0000) / 60;
        music_volume_time = 60;
        music_volume = 0xA0000;
    }
    kept_music[place].songId = 0;
    if (sound_driver_flags & MUSIC_PAUSED) {
        music_player->paused = music_player->active;
        music_player->active = 0;
    }
}

/*
 * @routine main 8002AFB8 SongMoveToFadeOut
 * WHAT IT DOES: Moves the music to the second place, where it will fade out under the next song.
 * HOW: Copies the tracks, the player and the song itself, and turns all pointers into the song to the
 *      copy. All voices begin to fade at once: the lower a voice, the longer it takes.
 * Entry: music_fade_ticks, the ticks one voice takes longer than the next. Exit: the second music and voice_fades.
 */
void SongMoveToFadeOut(void)
{
    s32 *from;
    s32 *to;
    Track *track;
    u16 count;
    u16 left;
    s32 step;

    count = MUSIC_WORDS;
    from = (s32 *)sound_tracks;
    to = (s32 *)&sound_tracks[SECOND_MUSIC];
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    count = STATE_WORDS;
    from = (s32 *)&music_player[0];
    to = (s32 *)&music_player[1];
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    from = song_data;
    to = song_data + SONG_WORDS;
    count = SONG_WORDS;
    do {
        count--;
        *to++ = *from++;
    } while (count != 0);
    track = &sound_tracks[SECOND_MUSIC];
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
        voice_fades[count].level = 0x7F8000;
        step = 0x7F8000 / (music_fade_ticks * left);
        voice_fades[count].time = left * music_fade_ticks;
        voice_fades[count].step = -step;
        count++;
        left--;
    } while (count < VOICES);
    second_music_voices = ALL_VOICES;
    sound_driver_flags &= ~EFFECTS_PUT_ASIDE;
}

/*
 * @routine main 8002B1A8 SongStateCopy
 * WHAT IT DOES: Copies a player of music with its 24 tracks.
 * HOW: Word by word.
 * Entry: the tracks, where they go, the player, where it goes. Exit: the copies.
 */
void SongStateCopy(s32 *tracks, s32 *toTracks, s32 *state, s32 *toState)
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
