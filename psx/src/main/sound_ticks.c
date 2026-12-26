/* One tick of the sound driver: tempo and time of the three players, what commands of the game let slide,
 * and the reading of a track up to its next note. */
#include "sound_player.h"

#define FADED_IN 0x7F8000

/* These counts are declared without a sign, but are read here with one. */
#define SIGNED(count) (*(s16 *)&(count))

/*
 * @routine main 80030380 SoundDriverSlide
 * WHAT IT DOES: Moves on, on every fourth tick, what commands of the game let slide.
 * HOW: First the volume of the disc's sound, then the music's own volume, tempo and pitch if the music is
 *      not stopped. An effect that has faded out is ended. While a song comes in, each voice of the old
 *      one gets quieter; when one is silent the new song takes it and gets louder on it.
 * Entry: the times and steps the commands have left. Exit: the values, and marks on the voices that
 *      change.
 */
void SoundDriverSlide(void)
{
    s32 value;
    s32 voices;
    s32 voice;
    Track *track;
    Track *newer;
    VoiceFade *fade;

    driver_tick_count++;
    if (driver_tick_count & 3) {
        return;
    }
    if (SIGNED(disc_volume_time) != 0) {
        disc_volume_time = SIGNED(disc_volume_time) - 1;
        disc_volume += disc_volume_step;
        DiscVolumeWrite();
    }
    if (!(sound_driver_flags & MUSIC_PAUSED)) {
        if (music_volume_time) {
            value = music_volume + music_volume_step;
            if (--music_volume_time == 0 && !(value & 0x7F0000) && music_volume_step < 0) {
                SongStopBoth();
            } else if ((value & 0x7F0000) != (music_volume & 0x7F0000)) {
                SongVolumeRenew();
            }
            music_volume = value;
        }
        if (SIGNED(music_tempo_time) != 0) {
            music_tempo_time = SIGNED(music_tempo_time) - 1;
            music_tempo_change += music_tempo_step;
        }
        if (SIGNED(music_pitch_time) != 0) {
            value = music_pitch_change + music_pitch_step;
            music_pitch_time = SIGNED(music_pitch_time) - 1;
            if ((value & 0xFF0000) != (music_pitch_change & 0xFF0000)) {
                voice = VOICES;
                track = sound_tracks;
                do {
                    voice--;
                    track->voice.mask |= VOICE_PITCH;
                    track++;
                } while (voice != 0);
            }
            music_pitch_change = value;
        }
    }
    voices = effect_player->active;
    if (voices) {
        track = effect_tracks;
        voice = 1 << FIRST_EFFECT_VOICE;
        do {
            if (voices & voice) {
                if (track->balanceTime) {
                    track->balanceTime--;
                    value = track->balance + track->balanceStep;
                    if (track->balanceTime == 0 && !(value & 0xFF00) && track->balanceStep < 0) {
                        effect_player->keyOff |= voice;
                        effect_player->keyOn &= ~voice;
                        effect_player->playing &= ~voice;
                        track->script = track_end_script;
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
    if (voice_fades[0].time) {
        fade = voice_fades;
        track = &sound_tracks[SECOND_MUSIC];
        voice = 1;
        newer = sound_tracks;
        do {
            if (fade->time == 0) {
                return;
            }
            fade->time--;
            fade->level += fade->step;
            track->voice.mask |= VOICE_VOLUME;
            newer->voice.mask |= VOICE_VOLUME;
            if (fade->time == 0 && (voice & second_music_voices)) {
                second_music_voices ^= voice;
                if (voice & music_player[1].active) {
                    OrderEnd(track, &music_player[1], voice);
                    music_player[1].keyOn &= ~voice;
                    music_player[1].playing &= ~voice;
                    music_player[1].keyOff |= voice;
                }
                if (voice & music_player->active) {
                    newer->voice.mask |= VOICE_ALL & ~VOICE_VOLUME;
                    music_player->keyOn |= voice & music_player->playing;
                }
                fade->step = FADED_IN / music_fade_ticks;
                fade->time = music_fade_ticks;
            }
            voice <<= 1;
            track++;
            newer++;
            fade++;
        } while (voice & ALL_VOICES);
    }
}

/*
 * @routine main 800308D4 SoundDriverTick
 * WHAT IT DOES: Runs the sound driver for one tick.
 * HOW: Sends out what the last tick worked out. Then each player adds its tempo, with the change the game
 *      asked for, to a counter; when that runs over 16 bits the player goes on by one step. In a step
 *      each track counts the two times of its note down: at the end of the one the key goes up, at the
 *      end of the other the script is read on. The music also counts beats and measures. At the end come
 *      a waiting command and what slides.
 * Entry: the players and their tracks. Exit: the same, one tick later.
 */
void SoundDriverTick(void)
{
    u32 tempo;
    u32 change;
    u16 time;
    s32 voices;
    s32 voice;
    Track *track;

    VoicesUpdate();
    voices = music_player->active;
    if (voices) {
        change = (u8)(music_tempo_change >> 16);
        tempo = (u16)(music_player->tempo >> 16);
        if (change) {
            if (change < 128) {
                tempo += tempo * change >> 7;
            } else {
                tempo = tempo * change >> 8;
            }
        }
        music_player->tempoCounter = tempo + music_player->tempoCounter;
        if ((music_player->tempoCounter & 0xFFFF0000) || (sound_driver_flags & RUN_FAST)) {
            voice = 1;
            track = sound_tracks;
            music_player->tempoCounter &= 0xFFFF;
            second_music_runs = 0;
            do {
                if (voices & voice) {
                    time = track->noteTime + BOTH_TIMES_DOWN;
                    track->noteTime = time;
                    if ((time & 0xFF) == 0) {
                        TrackReadNote(track, music_player, voice);
                    } else if ((time & 0xFF00) == 0) {
                        track->noteTime = time | 0x100;
                        music_player->keyOff |= voice;
                        music_player->playing &= ~voice;
                    }
                    TrackSlideSong(track, music_player, voice);
                    voices ^= voice;
                }
                track++;
                voice <<= 1;
            } while (voices);
            if (music_player->tempoTime) {
                music_player->tempoTime--;
                music_player->tempo += music_player->tempoStep;
            }
            if (music_player->reverbDepthTime) {
                music_player->reverbDepthTime--;
                music_player->reverbDepth += music_player->reverbDepthStep;
                music_player->updateFlags |= UPDATE_REVERB;
            }
            if (music_player->ticksInBeat) {
                if (++music_player->tick == music_player->ticksInBeat) {
                    music_player->tick = 0;
                    if (++music_player->beat == music_player->beatsInMeasure) {
                        music_player->beat = 0;
                        music_player->measure++;
                    }
                }
            }
        }
    }
    voices = music_player[1].active;
    if (voices) {
        change = (u8)(music_tempo_change >> 16);
        tempo = (u16)(music_player[1].tempo >> 16);
        if (change) {
            if (change < 128) {
                tempo += tempo * change >> 7;
            } else {
                tempo = tempo * change >> 8;
            }
        }
        music_player[1].tempoCounter = tempo + music_player[1].tempoCounter;
        if ((music_player[1].tempoCounter & 0xFFFF0000) || (sound_driver_flags & RUN_FAST)) {
            music_player[1].tempoCounter &= 0xFFFF;
            second_music_runs = 1;
            voice = 1;
            track = &sound_tracks[SECOND_MUSIC];
            do {
                if (voices & voice) {
                    time = track->noteTime + BOTH_TIMES_DOWN;
                    track->noteTime = time;
                    if ((time & 0xFF) == 0) {
                        TrackReadNote(track, &music_player[1], voice);
                    } else if ((time & 0xFF00) == 0) {
                        track->noteTime = time | 0x100;
                        music_player[1].keyOff |= voice;
                        music_player[1].playing &= ~voice;
                    }
                    TrackSlideSong(track, &music_player[1], voice);
                    voices ^= voice;
                }
                track++;
                voice <<= 1;
            } while (voices);
            if (music_player[1].tempoTime) {
                music_player[1].tempoTime--;
                music_player[1].tempo += music_player[1].tempoStep;
            }
        }
    }
    voices = effect_player->active;
    if (voices) {
        effect_player->tempoCounter = (u16)(effect_player->tempo >> 16) + effect_player->tempoCounter;
        if ((effect_player->tempoCounter & 0xFFFF0000) || (sound_driver_flags & RUN_FAST)) {
            effect_player->tempoCounter &= 0xFFFF;
            voice = 1 << FIRST_EFFECT_VOICE;
            track = effect_tracks;
            do {
                if (voices & voice) {
                    if (!(sound_driver_flags & EFFECTS_PAUSED) || track->kind == KIND_MENU_EFFECT) {
                        track->tickCount++;
                        time = track->noteTime + BOTH_TIMES_DOWN;
                        track->noteTime = time;
                        if ((time & 0xFF) == 0) {
                            TrackReadNote(track, music_player, voice);
                        } else if ((time & 0xFF00) == 0) {
                            track->noteTime = time | 0x100;
                            effect_player->keyOff |= voice;
                            effect_player->playing &= ~voice;
                        }
                        TrackSlideEffect(track, voice);
                    }
                    voices ^= voice;
                }
                track++;
                voice <<= 1;
            } while (voices);
        }
    }
    if (music_player->pauseWanted) {
        ((void (*)(SoundCommand *))CommandSongPause)(sound_command);
        music_player->pauseWanted = 0;
    }
    CommandQueueRun();
    SoundDriverSlide();
    VoicesKeyUp();
}

/*
 * @routine main 80030E7C TrackReadNote
 * WHAT IT DOES: Reads the script of a track up to the next note, tie or rest and starts it.
 * HOW: Bytes from 0xA0 are orders and have a routine each; 0xA0 itself ends the track. A smaller byte is
 *      a note with its length: 11 lengths for each of 12 notes, then the same for ties and rests. The key
 *      goes up two ticks before the end of a note, but not if a tie follows or the notes are joined. With
 *      drums each note is a drum with its own instrument, volume and pan. A note that is reached by
 *      sliding gets the step of the slide at the end.
 * Entry: the track, its player, its voice's bit. Exit: the track, and the voice in the player's sets.
 */
void TrackReadNote(Track *track, MusicState *state, s32 voice)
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
        track_order_table[note](track, state, voice);
        if (note == ORDER_END) {
            break;
        }
    }
    if (note == ORDER_END) {
        return;
    }
    pitch = TrackPeekNote(track);
    if (SIGNED(track->fixedNoteLength) != 0) {
        track->noteTime = (SIGNED(track->fixedNoteLength) << 8) + SIGNED(track->fixedNoteLength);
    }
    if (track->noteTime & 0xFF) {
        if (pitch >= FIRST_REST || (pitch < FIRST_TIE && !(track->noteJoining & (JOIN_SLUR | JOIN_FULL_LENGTH)))) {
            track->noteTime -= KEY_UP_EARLY;
        }
    } else {
        length = note_lengths[note % NOTE_LENGTHS];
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
                effect_player->keyOn |= voice;
            }
            drum = DRUMS(track);
            drum += note % 12;
            if (drum->instrument != track->instrument) {
                track->instrument = drum->instrument;
                track->voice.startAddress = instrument_table[drum->instrument].start;
                track->voice.loopAddress = instrument_table[drum->instrument].loop;
                track->voice.attackRate = instrument_table[drum->instrument].attackRate;
                track->voice.decayRate = instrument_table[drum->instrument].decayRate;
                track->voice.sustainLevel = instrument_table[drum->instrument].sustainLevel;
                track->voice.sustainRate = instrument_table[drum->instrument].sustainRate;
                track->voice.attackMode = instrument_table[drum->instrument].attackMode;
                track->voice.sustainMode = instrument_table[drum->instrument].sustainMode;
                if (!(track->flags & TRACK_ALTERNATE)) {
                    track->voice.releaseRate = instrument_table[drum->instrument].releaseRate;
                    track->voice.releaseMode = instrument_table[drum->instrument].releaseMode;
                    track->voice.mask |= VOICE_INSTRUMENT;
                } else {
                    track->voice.mask |= VOICE_INSTRUMENT_NO_RELEASE;
                }
            }
            octave = drum->note / 12;
            pitch = instrument_table[drum->instrument].pitches[drum->note % 12];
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
                    effect_player->keyOn |= voice;
                }
                track->pitchSlideTime = 0;
            }
            pitch = instrument_table[track->instrument].pitches[note];
            if (octave >= 7) {
                pitch <<= octave - 6;
            } else if (octave < 6) {
                pitch >>= 6 - octave;
            }
        }
        if (track->kind == KIND_MUSIC) {
            state->playing |= voice;
        } else {
            effect_player->playing |= voice;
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
            track->vibratoWave = swing_waves[track->vibratoWaveKind];
            track->vibratoDelay = track->vibratoDelayStart;
            track->vibratoCounter = 1;
        }
        if (track->flags & TRACK_TREMOLO) {
            track->tremoloWave = swing_waves[track->tremoloWaveKind];
            track->tremoloDelay = track->tremoloDelayStart;
            track->tremoloCounter = 1;
        }
        if (track->flags & TRACK_PAN_SWING) {
            track->panSwingWave = swing_waves[track->panSwingWaveKind];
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
            pitch = instrument_table[track->instrument].pitches[note % 12];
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
            pitch = instrument_table[track->instrument].pitches[note % 12] << 16;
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

/*
 * @routine main 80031820 TrackSetInstrument
 * WHAT IT DOES: Gives a track an instrument.
 * HOW: Copies its sound and its envelope to the voice and marks them as changed. The pitch is not touched.
 * Entry: the track, the instrument. Exit: the track's voice.
 */
void TrackSetInstrument(Track *track, s32 instrument)
{
    Instrument *from;

    track->instrument = instrument;
    from = &instrument_table[(u16)instrument];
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

/*
 * @routine main 800318BC TrackPeekNote
 * WHAT IT DOES: Finds the next note of a track without playing up to it.
 * HOW: Most orders are skipped by their size. Loops and jumps are followed with a depth of its own, so the
 *      track's loops stay as they are. If a rest comes next, or an order that ends the joining of notes,
 *      the joining is taken off now.
 * Entry: the track. Exit: the note's byte, or 0xA0 if there is none.
 */
u8 TrackPeekNote(Track *track)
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
        if (order_sizes_to_note[order]) {
            script += order_sizes_to_note[order];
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
            if (music_player->condition >= low) {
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

/*
 * @routine main 80031A70 TrackIsEndless
 * WHAT IT DOES: Tells whether a track goes round for ever.
 * HOW: Skips notes and orders by their size up to the first order that has none in the table: that ends
 *      the script or sends it back.
 * Entry: the track. Exit: 202, the order for a loop without end, or 0xA0.
 */
u8 TrackIsEndless(Track *track)
{
    u8 *script;
    u8 order;
    s32 size;

    script = track->script;
    while (1) {
        order = *script;
        size = order_sizes_to_end[order];
        script += size;
        if (size == 0) {
            return order == ORDER_LOOP_FOR_EVER ? ORDER_LOOP_FOR_EVER : ORDER_END;
        }
    }
}
