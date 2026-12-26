/* The orders a sound script can give, first part: tempo, reverb depth, volume, pan, octave, instruments and
 * tuning. The table ak_track_order_table has the routine of every order. A slide has its time in front of the value
 * it goes to; the ticks of the driver do the rest. */
#include "ak_player.h"

/* Order E8: sets the tempo. */
void ak_OrderTempo(Track *track, MusicState *state, s32 voice)
{
    state->tempo = *track->script++ << 16;
    state->tempo |= *track->script++ << 24;
    state->tempoTime = 0;
}

/* Order E9: lets the tempo slide to a new one. */
void ak_OrderTempoSlide(Track *track, MusicState *state, s32 voice)
{
    s32 value;

    if ((state->tempoTime = *track->script++) == 0) {
        state->tempoTime = ORDER_ZERO_IS_256;
    }
    value = *track->script++ << 16;
    value |= *track->script++ << 24;
    state->tempo &= 0xFFFF0000;
    state->tempoStep = (value - state->tempo) / state->tempoTime;
}

/* Order EA: sets the depth of the reverb. */
void ak_OrderReverbDepth(Track *track, MusicState *state, s32 voice)
{
    s32 depth;

    depth = *track->script++ << 16;
    depth |= *track->script++ << 24;
    state->reverbDepthTime = 0;
    state->updateFlags |= UPDATE_REVERB;
    state->reverbDepth = depth;
}

/* Order EB: lets the depth of the reverb slide to a new one. */
void ak_OrderReverbDepthSlide(Track *track, MusicState *state, s32 voice)
{
    s32 value;

    if ((state->reverbDepthTime = *track->script++) == 0) {
        state->reverbDepthTime = ORDER_ZERO_IS_256;
    }
    value = *track->script++ << 16;
    value |= *track->script++ << 24;
    state->reverbDepth &= 0xFFFF0000;
    state->reverbDepthStep = (value - state->reverbDepth) / state->reverbDepthTime;
}

/* Order A3: sets how loud the track is beside its volume. */
void ak_OrderInstrumentVolume(Track *track, MusicState *state, s32 voice)
{
    track->instrumentVolume = *track->script++;
    track->voice.mask |= VOICE_VOLUME;
}

/* Order A8: sets the volume. */
void ak_OrderVolume(Track *track, MusicState *state, s32 voice)
{
    track->volume = (s8)*track->script++ << 23;
    track->volumeTime = 0;
    track->voice.mask |= VOICE_VOLUME;
}

/* Order A9: lets the volume slide to a new one. */
void ak_OrderVolumeSlide(Track *track, MusicState *state, s32 voice)
{
    s32 value;

    if ((track->volumeTime = *track->script++) == 0) {
        track->volumeTime = ORDER_ZERO_IS_256;
    }
    value = (s8)*track->script++ << 23;
    track->volume &= 0xFFFF0000;
    track->volumeStep = (value - track->volume) / track->volumeTime;
}

/* Order F4: gives the track a second voice that sounds with the first. */
void ak_OrderOverlayOn(Track *track, MusicState *state, s32 voice)
{
    s32 used;
    s32 second;
    s32 first;
    s32 other;
    u32 place;
    u16 number;

    if (!(track->flags & TRACK_OVERLAY)) {
        second = 1;
        used = state->active | state->overlayVoices | state->alternateVoices;
        number = 0;
        if (ak_second_music_runs) {
            number = SECOND_MUSIC;
        }
        while (1) {
            if (!(used & second)) {
                break;
            }
            second <<= 1;
            if (!(second & ALL_VOICES)) {
                return;
            }
            number++;
        }
    } else {
        place = track->overlayVoice;
        number = track->overlayVoice;
        if (place >= SECOND_MUSIC) {
            place -= SECOND_MUSIC;
        }
        second = 1 << place;
    }
    if (second & ALL_VOICES) {
        state->overlayVoices |= second;
        track->overlayVoice = number;
        track->flags |= TRACK_OVERLAY;
        first = *track->script++;
        other = *track->script++;
        ak_TrackSetInstrument(track, first);
        ak_TrackSetInstrument(&ak_sound_tracks[number], other);
    }
}

/* Order F5: takes the second voice away. */
void ak_OrderOverlayOff(Track *track, MusicState *state, s32 voice)
{
    u16 number;

    number = track->overlayVoice;
    if (ak_second_music_runs) {
        number -= SECOND_MUSIC;
    }
    if (track->flags & TRACK_OVERLAY) {
        track->flags &= ~TRACK_OVERLAY;
        state->overlayVoices &= ~(1 << (number & 31));
    }
}

/* Order F6: sets how the volume is shared with the second voice. */
void ak_OrderBalance(Track *track, MusicState *state, s32 voice)
{
    track->balance = *track->script++ << 8;
    track->balanceTime = 0;
    if (track->flags & TRACK_OVERLAY) {
        track->voice.mask |= VOICE_VOLUME;
    }
}

/* Order F7: lets the share of the second voice slide to a new one. */
void ak_OrderBalanceSlide(Track *track, MusicState *state, s32 voice)
{
    s32 value;
    s16 from;

    if ((track->balanceTime = *track->script++) == 0) {
        track->balanceTime = ORDER_ZERO_IS_256;
    }
    from = track->balance & 0xFF00;
    value = *track->script++ << 8;
    track->balance = from;
    track->balanceStep = (value - from) / track->balanceTime;
}

/* Order AA: sets the pan. */
void ak_OrderPan(Track *track, MusicState *state, s32 voice)
{
    track->pan = *track->script++ << 8;
    track->panTime = 0;
    track->voice.mask |= VOICE_VOLUME;
}

/* Order AB: lets the pan slide to a new one. */
void ak_OrderPanSlide(Track *track, MusicState *state, s32 voice)
{
    s32 value;
    u16 from;

    if ((track->panTime = *track->script++) == 0) {
        track->panTime = ORDER_ZERO_IS_256;
    }
    from = track->pan & 0xFF00;
    value = *track->script++ << 8;
    track->pan = from;
    track->panStep = (value - from) / track->panTime;
}

/* Order A5: sets the octave. */
void ak_OrderOctave(Track *track, MusicState *state, s32 voice)
{
    track->octave = *track->script++;
}

/* Order A6: one octave up. */
void ak_OrderOctaveUp(Track *track, MusicState *state, s32 voice)
{
    track->octave = (track->octave + 1) & 0xF;
}

/* Order A7: one octave down. */
void ak_OrderOctaveDown(Track *track, MusicState *state, s32 voice)
{
    track->octave--;
    track->octave &= 0xF;
}

/* Order A1: gives the track an instrument. */
void ak_OrderInstrument(Track *track, MusicState *state, s32 voice)
{
    u16 number;
    s32 instrument;
    Instrument *from;

    number = track->overlayVoice;
    instrument = *track->script++;
    if (ak_second_music_runs) {
        number -= SECOND_MUSIC;
    }
    if (track->flags & TRACK_OVERLAY) {
        state->overlayVoices &= ~(1 << (number & 31));
        track->flags &= ~TRACK_OVERLAY;
    }
    if (track->kind != KIND_MUSIC || !(voice & state->playing & ak_effect_player->active)) {
        track->voice.mask |= VOICE_PITCH;
        track->notePitch = ak_divide(track->notePitch * ak_instrument_table[instrument].pitches[0],
                                     ak_instrument_table[track->instrument].pitches[0]);
    }
    if (track->flags & TRACK_ALTERNATE) {
        from = &ak_instrument_table[instrument];
        track->instrument = instrument;
        track->voice.startAddress = from->start;
        track->voice.loopAddress = from->loop;
        track->voice.attackRate = from->attackRate;
        track->voice.decayRate = from->decayRate;
        track->voice.sustainLevel = from->sustainLevel;
        track->voice.sustainRate = from->sustainRate;
        track->voice.attackMode = from->attackMode;
        track->voice.sustainMode = from->sustainMode;
        track->voice.mask |= VOICE_INSTRUMENT_NO_RELEASE;
    } else {
        ak_TrackSetInstrument(track, instrument);
    }
}

/* Order F2: gives the track an instrument whose sound lies at the end of the sound memory. */
void ak_OrderInstrumentStreamed(Track *track, MusicState *state, s32 voice)
{
    s32 instrument;
    Instrument *from;

    instrument = *track->script++;
    from = &ak_instrument_table[instrument];
    if (track->kind != KIND_MUSIC || !(voice & state->playing & ak_effect_player->active)) {
        track->voice.mask |= VOICE_PITCH;
        track->notePitch = ak_divide(track->notePitch * from->pitches[0],
                                     ak_instrument_table[track->instrument].pitches[0]);
    }
    track->instrument = instrument;
    track->voice.startAddress = 0x76FE0;
    track->voice.loopAddress = from->loop;
    track->voice.attackRate = from->attackRate;
    track->voice.decayRate = from->decayRate;
    track->voice.sustainLevel = from->sustainLevel;
    track->voice.sustainRate = from->sustainRate;
    track->voice.attackMode = from->attackMode;
    track->voice.sustainMode = from->sustainMode;
    if (track->flags & TRACK_ALTERNATE) {
        track->voice.mask |= VOICE_INSTRUMENT_NO_RELEASE;
    } else {
        track->voice.releaseRate = from->releaseRate;
        track->voice.releaseMode = from->releaseMode;
        track->voice.mask |= VOICE_INSTRUMENT;
    }
}

/* Order B3: gives the voice back the envelope of its instrument. */
void ak_OrderEnvelopeReset(Track *track, MusicState *state, s32 voice)
{
    Instrument *from;
    Track *second;

    from = &ak_instrument_table[track->instrument];
    track->voice.attackRate = from->attackRate;
    track->voice.decayRate = from->decayRate;
    track->voice.sustainLevel = from->sustainLevel;
    track->voice.sustainRate = from->sustainRate;
    track->voice.releaseRate = from->releaseRate;
    track->voice.attackMode = from->attackMode;
    track->voice.sustainMode = from->sustainMode;
    track->voice.releaseMode = from->releaseMode;
    track->voice.mask |= VOICE_ENVELOPE;
    if (track->flags & TRACK_OVERLAY) {
        second = &ak_sound_tracks[track->overlayVoice];
        second->voice.attackRate = track->voice.attackRate;
        second->voice.decayRate = track->voice.decayRate;
        second->voice.sustainLevel = track->voice.sustainLevel;
        second->voice.sustainRate = track->voice.sustainRate;
        second->voice.releaseRate = track->voice.releaseRate;
        second->voice.attackMode = track->voice.attackMode;
        second->voice.sustainMode = track->voice.sustainMode;
        second->voice.releaseMode = track->voice.releaseMode;
    }
}

/* Order C0: sets by how many half tones the notes are moved. */
void ak_OrderTranspose(Track *track, MusicState *state, s32 voice)
{
    track->transpose = (s8)*track->script++;
}

/* Order C1: adds to the half tones the notes are moved by. */
void ak_OrderTransposeAdd(Track *track, MusicState *state, s32 voice)
{
    track->transpose += (s8)*track->script++;
}

/* Order A4: lets the pitch slide by some half tones from the next note on. */
void ak_OrderPitchSlide(Track *track, MusicState *state, s32 voice)
{
    if ((track->nextSlideTime = *track->script++) == 0) {
        track->nextSlideTime = ORDER_ZERO_IS_256;
    }
    track->slideHalfTones = (s8)*track->script++;
}

/* Order DA: from now on each note slides to the next. */
void ak_OrderPortamentoOn(Track *track, MusicState *state, s32 voice)
{
    if ((track->portamentoTime = *track->script++) == 0) {
        track->portamentoTime = ORDER_ZERO_IS_256;
    }
    track->lastTranspose = 0;
    track->lastNoteNumber = 0;
    track->noteJoining = JOIN_SLUR;
}

/* Order DB: ends the sliding from note to note. */
void ak_OrderPortamentoOff(Track *track, MusicState *state, s32 voice)
{
    track->portamentoTime = 0;
}

/* Order D8: sets the fine tuning. */
void ak_OrderFineTune(Track *track, MusicState *state, s32 voice)
{
    track->fineTune = (s8)*track->script++;
}

/* Order D9: adds to the fine tuning. */
void ak_OrderFineTuneAdd(Track *track, MusicState *state, s32 voice)
{
    track->fineTune += (s8)*track->script++;
}
