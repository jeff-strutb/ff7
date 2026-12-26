/* One tick of the sound driver: tempo and time of the three players, what commands of the game let slide,
 * and the reading of a track up to its next note. */
#include "ak_player.h"

#define FADED_IN 0x7F8000

/* These counts are declared without a sign, but are read here with one. */
#define SIGNED(count) (*(s16 *)&(count))

/* Moves on, on every fourth tick, what commands of the game let slide. */
void ak_SoundDriverSlide(void)
{
    s32 value;
    s32 voices;
    s32 voice;
    Track *track;
    Track *newer;
    VoiceFade *fade;

    ak_driver_tick_count++;
    if (ak_driver_tick_count & 3) {
        return;
    }
    if (SIGNED(ak_disc_volume_time) != 0) {
        ak_disc_volume_time = SIGNED(ak_disc_volume_time) - 1;
        ak_disc_volume += ak_disc_volume_step;
        ak_DiscVolumeWrite();
    }
    if (!(ak_sound_driver_flags & MUSIC_PAUSED)) {
        if (ak_music_volume_time) {
            value = ak_music_volume + ak_music_volume_step;
            if (--ak_music_volume_time == 0 && !(value & 0x7F0000) && ak_music_volume_step < 0) {
                ak_SongStopBoth();
            } else if ((value & 0x7F0000) != (ak_music_volume & 0x7F0000)) {
                ak_SongVolumeRenew();
            }
            ak_music_volume = value;
        }
        if (SIGNED(ak_music_tempo_time) != 0) {
            ak_music_tempo_time = SIGNED(ak_music_tempo_time) - 1;
            ak_music_tempo_change += ak_music_tempo_step;
        }
        if (SIGNED(ak_music_pitch_time) != 0) {
            value = ak_music_pitch_change + ak_music_pitch_step;
            ak_music_pitch_time = SIGNED(ak_music_pitch_time) - 1;
            if ((value & 0xFF0000) != (ak_music_pitch_change & 0xFF0000)) {
                voice = VOICES;
                track = ak_sound_tracks;
                do {
                    voice--;
                    track->voice.mask |= VOICE_PITCH;
                    track++;
                } while (voice != 0);
            }
            ak_music_pitch_change = value;
        }
    }
    voices = ak_effect_player->active;
    if (voices) {
        track = ak_effect_tracks;
        voice = 1 << FIRST_EFFECT_VOICE;
        do {
            if (voices & voice) {
                if (track->balanceTime) {
                    track->balanceTime--;
                    value = track->balance + track->balanceStep;
                    if (track->balanceTime == 0 && !(value & 0xFF00) && track->balanceStep < 0) {
                        ak_effect_player->keyOff |= voice;
                        ak_effect_player->keyOn &= ~voice;
                        ak_effect_player->playing &= ~voice;
                        track->script = ak_track_end_script;
                    } else if ((value & 0xFF00) != (track->balance & 0xFF00)) {
                        track->voice.mask |= VOICE_VOLUME;
                    }
                    track->balance = value;
                }
                if (track->panTime) {
                    track->panTime--;
                    value = track->pan + track->panStep;
                    if ((value & 0xFF00) != (track->pan & 0xFF00)) {
                        track->voice.mask |= VOICE_VOLUME;
                    }
                    track->pan = value;
                }
                if (track->pitchShiftTime) {
                    track->pitchShiftTime--;
                    value = track->pitchShift + track->pitchShiftStep;
                    if ((value & 0xFF00) != (track->pitchShift & 0xFF00)) {
                        track->voice.mask |= VOICE_PITCH;
                    }
                    track->pitchShift = value;
                }
                voices ^= voice;
            }
            voice <<= 1;
            track++;
        } while (voices);
    }
    if (ak_voice_fades[0].time) {
        fade = ak_voice_fades;
        track = &ak_sound_tracks[SECOND_MUSIC];
        voice = 1;
        newer = ak_sound_tracks;
        do {
            if (fade->time == 0) {
                return;
            }
            fade->time--;
            fade->level += fade->step;
            track->voice.mask |= VOICE_VOLUME;
            newer->voice.mask |= VOICE_VOLUME;
            if (fade->time == 0 && (voice & ak_second_music_voices)) {
                ak_second_music_voices ^= voice;
                if (voice & ak_music_player[1].active) {
                    ak_OrderEnd(track, &ak_music_player[1], voice);
                    ak_music_player[1].keyOn &= ~voice;
                    ak_music_player[1].playing &= ~voice;
                    ak_music_player[1].keyOff |= voice;
                }
                if (voice & ak_music_player->active) {
                    newer->voice.mask |= VOICE_ALL & ~VOICE_VOLUME;
                    ak_music_player->keyOn |= voice & ak_music_player->playing;
                }
                fade->step = FADED_IN / ak_music_fade_ticks;
                fade->time = ak_music_fade_ticks;
            }
            voice <<= 1;
            track++;
            newer++;
            fade++;
        } while (voice & ALL_VOICES);
    }
}

/* Runs the sound driver for one tick. */
void ak_SoundDriverTick(void)
{
    u32 tempo;
    u32 change;
    u16 time;
    s32 voices;
    s32 voice;
    Track *track;

    ak_VoicesUpdate();
    voices = ak_music_player->active;
    if (voices) {
        change = (u8)(ak_music_tempo_change >> 16);
        tempo = (u16)(ak_music_player->tempo >> 16);
        if (change) {
            if (change < 128) {
                tempo += tempo * change >> 7;
            } else {
                tempo = tempo * change >> 8;
            }
        }
        ak_music_player->tempoCounter = tempo + ak_music_player->tempoCounter;
        if ((ak_music_player->tempoCounter & 0xFFFF0000) || (ak_sound_driver_flags & RUN_FAST)) {
            voice = 1;
            track = ak_sound_tracks;
            ak_music_player->tempoCounter &= 0xFFFF;
            ak_second_music_runs = 0;
            do {
                if (voices & voice) {
                    time = track->noteTime + BOTH_TIMES_DOWN;
                    track->noteTime = time;
                    if ((time & 0xFF) == 0) {
                        ak_TrackReadNote(track, ak_music_player, voice);
                    } else if ((time & 0xFF00) == 0) {
                        track->noteTime = time | 0x100;
                        ak_music_player->keyOff |= voice;
                        ak_music_player->playing &= ~voice;
                    }
                    ak_TrackSlideSong(track, ak_music_player, voice);
                    voices ^= voice;
                }
                track++;
                voice <<= 1;
            } while (voices);
            if (ak_music_player->tempoTime) {
                ak_music_player->tempoTime--;
                ak_music_player->tempo += ak_music_player->tempoStep;
            }
            if (ak_music_player->reverbDepthTime) {
                ak_music_player->reverbDepthTime--;
                ak_music_player->reverbDepth += ak_music_player->reverbDepthStep;
                ak_music_player->updateFlags |= UPDATE_REVERB;
            }
            if (ak_music_player->ticksInBeat) {
                if (++ak_music_player->tick == ak_music_player->ticksInBeat) {
                    ak_music_player->tick = 0;
                    if (++ak_music_player->beat == ak_music_player->beatsInMeasure) {
                        ak_music_player->beat = 0;
                        ak_music_player->measure++;
                    }
                }
            }
        }
    }
    voices = ak_music_player[1].active;
    if (voices) {
        change = (u8)(ak_music_tempo_change >> 16);
        tempo = (u16)(ak_music_player[1].tempo >> 16);
        if (change) {
            if (change < 128) {
                tempo += tempo * change >> 7;
            } else {
                tempo = tempo * change >> 8;
            }
        }
        ak_music_player[1].tempoCounter = tempo + ak_music_player[1].tempoCounter;
        if ((ak_music_player[1].tempoCounter & 0xFFFF0000) || (ak_sound_driver_flags & RUN_FAST)) {
            ak_music_player[1].tempoCounter &= 0xFFFF;
            ak_second_music_runs = 1;
            voice = 1;
            track = &ak_sound_tracks[SECOND_MUSIC];
            do {
                if (voices & voice) {
                    time = track->noteTime + BOTH_TIMES_DOWN;
                    track->noteTime = time;
                    if ((time & 0xFF) == 0) {
                        ak_TrackReadNote(track, &ak_music_player[1], voice);
                    } else if ((time & 0xFF00) == 0) {
                        track->noteTime = time | 0x100;
                        ak_music_player[1].keyOff |= voice;
                        ak_music_player[1].playing &= ~voice;
                    }
                    ak_TrackSlideSong(track, &ak_music_player[1], voice);
                    voices ^= voice;
                }
                track++;
                voice <<= 1;
            } while (voices);
            if (ak_music_player[1].tempoTime) {
                ak_music_player[1].tempoTime--;
                ak_music_player[1].tempo += ak_music_player[1].tempoStep;
            }
        }
    }
    voices = ak_effect_player->active;
    if (voices) {
        ak_effect_player->tempoCounter = (u16)(ak_effect_player->tempo >> 16) + ak_effect_player->tempoCounter;
        if ((ak_effect_player->tempoCounter & 0xFFFF0000) || (ak_sound_driver_flags & RUN_FAST)) {
            ak_effect_player->tempoCounter &= 0xFFFF;
            voice = 1 << FIRST_EFFECT_VOICE;
            track = ak_effect_tracks;
            do {
                if (voices & voice) {
                    if (!(ak_sound_driver_flags & EFFECTS_PAUSED) || track->kind == KIND_MENU_EFFECT) {
                        track->tickCount++;
                        time = track->noteTime + BOTH_TIMES_DOWN;
                        track->noteTime = time;
                        if ((time & 0xFF) == 0) {
                            ak_TrackReadNote(track, ak_music_player, voice);
                        } else if ((time & 0xFF00) == 0) {
                            track->noteTime = time | 0x100;
                            ak_effect_player->keyOff |= voice;
                            ak_effect_player->playing &= ~voice;
                        }
                        ak_TrackSlideEffect(track, voice);
                    }
                    voices ^= voice;
                }
                track++;
                voice <<= 1;
            } while (voices);
        }
    }
    if (ak_music_player->pauseWanted) {
        ak_CommandSongPause(ak_sound_command);
        ak_music_player->pauseWanted = 0;
    }
    ak_CommandQueueRun();
    ak_SoundDriverSlide();
    ak_VoicesKeyUp();
}

/* Reads the script of a track up to the next note, tie or rest and starts it. */
void ak_TrackReadNote(Track *track, MusicState *state, s32 voice)
{
    u8 note;
    u16 length;
    u16 octave;
    u16 number;
    u32 pitch;                  /* first the byte of the next note */
    u32 change;
    u32 depth;
    Drum *drum;

    while (1) {
        note = *track->script++;
        if (note < FIRST_ORDER) {
            break;
        }
        ak_track_order_table[note](track, state, voice);
        if (note == ORDER_END) {
            break;
        }
    }
    if (note == ORDER_END) {
        return;
    }
    pitch = ak_TrackPeekNote(track);
    if (SIGNED(track->fixedNoteLength) != 0) {
        track->noteTime = (SIGNED(track->fixedNoteLength) << 8) + SIGNED(track->fixedNoteLength);
    }
    if (track->noteTime & 0xFF) {
        if (pitch >= FIRST_REST || (pitch < FIRST_TIE && !(track->noteJoining & (JOIN_SLUR | JOIN_FULL_LENGTH)))) {
            track->noteTime -= KEY_UP_EARLY;
        }
    } else {
        length = ak_note_lengths[note % NOTE_LENGTHS];
        if ((pitch < FIRST_TIE || pitch >= FIRST_REST) && !(track->noteJoining & (JOIN_SLUR | JOIN_FULL_LENGTH))) {
            length -= KEY_UP_EARLY;
        }
        track->noteTime = length;
    }
    track->lastNoteLength = track->noteTime & 0xFF;
    if (note >= FIRST_REST) {
        track->portamentoTime = 0;
        track->vibratoPitch = 0;
        track->tremoloVolume = 0;
        track->noteJoining &= ~JOIN_SLURRED;
        return;
    }
    if (note < FIRST_TIE) {
        note /= NOTE_LENGTHS;
        if (track->flags & TRACK_DRUMS) {
            if (track->kind == KIND_MUSIC) {
                state->keyOn |= voice;
            } else {
                ak_effect_player->keyOn |= voice;
            }
            drum = DRUMS(track);
            drum += note % 12;
            if (drum->instrument != track->instrument) {
                track->instrument = drum->instrument;
                track->voice.startAddress = ak_instrument_table[drum->instrument].start;
                track->voice.loopAddress = ak_instrument_table[drum->instrument].loop;
                track->voice.attackRate = ak_instrument_table[drum->instrument].attackRate;
                track->voice.decayRate = ak_instrument_table[drum->instrument].decayRate;
                track->voice.sustainLevel = ak_instrument_table[drum->instrument].sustainLevel;
                track->voice.sustainRate = ak_instrument_table[drum->instrument].sustainRate;
                track->voice.attackMode = ak_instrument_table[drum->instrument].attackMode;
                track->voice.sustainMode = ak_instrument_table[drum->instrument].sustainMode;
                if (!(track->flags & TRACK_ALTERNATE)) {
                    track->voice.releaseRate = ak_instrument_table[drum->instrument].releaseRate;
                    track->voice.releaseMode = ak_instrument_table[drum->instrument].releaseMode;
                    track->voice.mask |= VOICE_INSTRUMENT;
                } else {
                    track->voice.mask |= VOICE_INSTRUMENT_NO_RELEASE;
                }
            }
            octave = drum->note / 12;
            pitch = ak_instrument_table[drum->instrument].pitches[drum->note % 12];
            if (octave >= 7) {
                pitch <<= octave - 6;
            } else if (octave < 6) {
                pitch >>= 6 - octave;
            }
            track->volume = (drum->volumeLow + (drum->volumeHigh << 8)) << 16;
            track->pan = drum->pan << 8;
        } else {
            note += track->octave * 12;
            if (track->portamentoTime && track->lastNoteNumber) {
                track->nextSlideTime = track->portamentoTime;
                track->slideHalfTones = note + track->transpose - track->lastNoteNumber - track->lastTranspose;
                track->noteNumber = track->lastNoteNumber - (track->transpose - track->lastTranspose);
                note = track->lastNoteNumber + track->lastTranspose;
            } else {
                track->noteNumber = note;
                note += track->transpose;
            }
            octave = note / 12;
            note %= 12;
            if (!(track->noteJoining & JOIN_SLURRED)) {
                if (track->kind == KIND_MUSIC) {
                    state->keyOn |= voice;
                    if (track->flags & TRACK_OVERLAY) {
                        number = track->overlayVoice;
                        if ((u32)track->overlayVoice >= SECOND_MUSIC) {
                            number -= SECOND_MUSIC;
                        }
                        state->keyOn |= 1 << number;
                    }
                } else {
                    ak_effect_player->keyOn |= voice;
                }
                track->pitchSlideTime = 0;
            }
            pitch = ak_instrument_table[track->instrument].pitches[note];
            if (octave >= 7) {
                pitch <<= octave - 6;
            } else if (octave < 6) {
                pitch >>= 6 - octave;
            }
        }
        if (track->kind == KIND_MUSIC) {
            state->playing |= voice;
        } else {
            ak_effect_player->playing |= voice;
        }
        track->voice.mask |= VOICE_VOLUME | VOICE_PITCH;
        if (track->fineTune) {
            if (track->fineTune > 0) {
                change = pitch * track->fineTune >> 7;
            } else {
                change = pitch * track->fineTune >> 8;
            }
            pitch += change;
            pitch &= 0xFFFF;
        }
        track->notePitch = pitch;
        if (track->flags & TRACK_VIBRATO) {
            depth = (track->vibratoDepth & 0x7F00) >> 8;
            track->vibratoAmplitude = (track->vibratoDepth & 0x8000 ? depth * pitch : depth * (pitch * 15 >> 8)) >> 7;
            track->vibratoWave = ak_swing_waves[track->vibratoWaveKind];
            track->vibratoDelay = track->vibratoDelayStart;
            track->vibratoCounter = 1;
        }
        if (track->flags & TRACK_TREMOLO) {
            track->tremoloWave = ak_swing_waves[track->tremoloWaveKind];
            track->tremoloDelay = track->tremoloDelayStart;
            track->tremoloCounter = 1;
        }
        if (track->flags & TRACK_PAN_SWING) {
            track->panSwingWave = ak_swing_waves[track->panSwingWaveKind];
            track->panSwingCounter = 1;
        }
        track->vibratoPitch = 0;
        track->tremoloVolume = 0;
        track->pitchSlide = 0;
    }
    track->noteJoining = (track->noteJoining & ~JOIN_SLURRED) | ((track->noteJoining & JOIN_SLUR) << 1);
    if (track->slideHalfTones) {
        track->noteNumber += track->slideHalfTones;
        note = track->noteNumber + track->transpose;
        if (track->kind == KIND_MUSIC) {
            pitch = ak_instrument_table[track->instrument].pitches[note % 12];
            if (track->fineTune) {
                if (track->fineTune > 0) {
                    change = pitch * track->fineTune >> 7;
                } else {
                    change = pitch * track->fineTune >> 8;
                }
                pitch += change;
                pitch &= 0xFFFF;
            }
            pitch <<= 16;
        } else {
            pitch = ak_instrument_table[track->instrument].pitches[note % 12] << 16;
        }
        note /= 12;
        if (note >= 7) {
            pitch <<= note - 6;
        } else if (note < 6) {
            pitch >>= 6 - note;
        }
        track->pitchSlideTime = track->nextSlideTime;
        track->pitchSlideStep = (s32)(pitch - ((track->notePitch << 16) + track->pitchSlide)) / track->pitchSlideTime;
        track->slideHalfTones = 0;
    }
    track->lastNoteNumber = track->noteNumber;
    track->lastTranspose = track->transpose;
}

/* Gives a track an instrument. */
void ak_TrackSetInstrument(Track *track, s32 instrument)
{
    Instrument *from;

    track->instrument = instrument;
    from = &ak_instrument_table[(u16)instrument];
    track->voice.startAddress = from->start;
    track->voice.loopAddress = from->loop;
    track->voice.attackMode = from->attackMode;
    track->voice.sustainMode = from->sustainMode;
    track->voice.releaseMode = from->releaseMode;
    track->voice.attackRate = from->attackRate;
    track->voice.decayRate = from->decayRate;
    track->voice.sustainLevel = from->sustainLevel;
    track->voice.sustainRate = from->sustainRate;
    track->voice.releaseRate = from->releaseRate;
    track->voice.mask |= VOICE_INSTRUMENT;
}

/* Finds the next note of a track without playing up to it. */
u8 ak_TrackPeekNote(Track *track)
{
    u8 *script;
    u16 depth;
    u8 order;
    u32 low;
    s16 offset;

    script = track->script;
    depth = track->loopDepth;
    while (1) {
        order = *script;
        if (order < FIRST_UNUSED) {
            if (order >= FIRST_REST) {
                track->portamentoTime = 0;
                track->noteJoining &= ~(JOIN_SLUR | JOIN_FULL_LENGTH);
            }
            return *script;
        }
        if (order < FIRST_ORDER) {
            return ORDER_END;
        }
        if (ak_order_sizes_to_note[order]) {
            script += ak_order_sizes_to_note[order];
            continue;
        }
        switch (order) {
        case 201:
            script++;
            if (*script == track->loopCounts[depth] + 1) {
                script++;
                depth--;
                depth &= 3;
            } else {
                script = track->loopStarts[depth];
            }
            break;
        case ORDER_LOOP_FOR_EVER:
            script = track->loopStarts[depth];
            break;
        case 240:
        case 241:
            script++;
            if (*script == track->loopCounts[depth] + 1) {
                script++;
                low = *script++;
                offset = low + (*script++ << 8);
                depth--;
                depth &= 3;
                script += offset;
            } else {
                script += 3;
            }
            break;
        case 203:
        case 205:
        case 209:
        case 219:
            script++;
            track->portamentoTime = 0;
            track->noteJoining &= ~(JOIN_SLUR | JOIN_FULL_LENGTH);
            break;
        case 238:
            script++;
            low = *script++;
            offset = low + (*script++ << 8);
            script += offset;
            break;
        case 239:
            script++;
            low = *script++;
            if (ak_music_player->condition >= low) {
                low = *script++;
                offset = low + (*script++ << 8);
                script += offset;
            } else {
                script += 2;
            }
            break;
        default:
            track->portamentoTime = 0;
            track->noteJoining &= ~(JOIN_SLUR | JOIN_FULL_LENGTH);
            return ORDER_END;
        }
    }
}

/* Tells whether a track goes round for ever. */
u8 ak_TrackIsEndless(Track *track)
{
    u8 *script;
    u8 order;
    s32 size;

    script = track->script;
    while (1) {
        order = *script;
        size = ak_order_sizes_to_end[order];
        script += size;
        if (size == 0) {
            return order == ORDER_LOOP_FOR_EVER ? ORDER_LOOP_FOR_EVER : ORDER_END;
        }
    }
}
