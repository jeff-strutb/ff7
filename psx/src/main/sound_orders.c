/* The orders a sound script can give, first part: tempo, reverb depth, volume, pan, octave, instruments and
 * tuning. The table track_order_table has the routine of every order. A slide has its time in front of the value
 * it goes to; the ticks of the driver do the rest. */
#include "sound_player.h"

/*
 * @routine main 80031AB0 OrderTempo
 * WHAT IT DOES: Order E8: sets the tempo.
 * HOW: Two bytes, for the upper half of the tempo. A change that is going on stops.
 * Entry: the track, its player, its voice. Exit: the player.
 */
void OrderTempo(Track *track, MusicState *state, s32 voice)
{
    state->tempo = *track->script++ << 16;
    state->tempo |= *track->script++ << 24;
    state->tempoTime = 0;
}

/*
 * @routine main 80031AFC OrderTempoSlide
 * WHAT IT DOES: Order E9: lets the tempo slide to a new one.
 * HOW: The time, then the tempo as in order E8. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the player.
 */
void OrderTempoSlide(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 80031BA0 OrderReverbDepth
 * WHAT IT DOES: Order EA: sets the depth of the reverb.
 * HOW: Two bytes, for the upper half of the depth. A change that is going on stops.
 * Entry: the track, its player, its voice. Exit: the player.
 */
void OrderReverbDepth(Track *track, MusicState *state, s32 voice)
{
    s32 depth;

    depth = *track->script++ << 16;
    depth |= *track->script++ << 24;
    state->reverbDepthTime = 0;
    state->updateFlags |= UPDATE_REVERB;
    state->reverbDepth = depth;
}

/*
 * @routine main 80031BE4 OrderReverbDepthSlide
 * WHAT IT DOES: Order EB: lets the depth of the reverb slide to a new one.
 * HOW: The time, then the depth as in order EA. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the player.
 */
void OrderReverbDepthSlide(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 80031C88 OrderInstrumentVolume
 * WHAT IT DOES: Order A3: sets how loud the track is beside its volume.
 * HOW: One byte.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderInstrumentVolume(Track *track, MusicState *state, s32 voice)
{
    track->instrumentVolume = *track->script++;
    track->voice.mask |= VOICE_VOLUME;
}

/*
 * @routine main 80031CB0 OrderVolume
 * WHAT IT DOES: Order A8: sets the volume.
 * HOW: One byte. A change that is going on stops.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderVolume(Track *track, MusicState *state, s32 voice)
{
    track->volume = (s8)*track->script++ << 23;
    track->volumeTime = 0;
    track->voice.mask |= VOICE_VOLUME;
}

/*
 * @routine main 80031CE0 OrderVolumeSlide
 * WHAT IT DOES: Order A9: lets the volume slide to a new one.
 * HOW: The time, then the volume. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderVolumeSlide(Track *track, MusicState *state, s32 voice)
{
    s32 value;

    if ((track->volumeTime = *track->script++) == 0) {
        track->volumeTime = ORDER_ZERO_IS_256;
    }
    value = (s8)*track->script++ << 23;
    track->volume &= 0xFFFF0000;
    track->volumeStep = (value - track->volume) / track->volumeTime;
}

/*
 * @routine main 80031D6C OrderOverlayOn
 * WHAT IT DOES: Order F4: gives the track a second voice that sounds with the first.
 * HOW: Looks for the first voice the player does not use, if the track has none yet. Both voices get an
 *      instrument from the script. If no voice is left, nothing happens and the script stays where it is.
 *      The voices of the second music are counted from 24.
 * Entry: the track, its player, its voice. Exit: the track and the player.
 */
void OrderOverlayOn(Track *track, MusicState *state, s32 voice)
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
        if (second_music_runs) {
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
        TrackSetInstrument(track, first);
        TrackSetInstrument(&sound_tracks[number], other);
    }
}

/*
 * @routine main 80031E98 OrderOverlayOff
 * WHAT IT DOES: Order F5: takes the second voice away.
 * HOW: The voice is free for other tracks again.
 * Entry: the track, its player, its voice. Exit: the track and the player.
 */
void OrderOverlayOff(Track *track, MusicState *state, s32 voice)
{
    u16 number;

    number = track->overlayVoice;
    if (second_music_runs) {
        number -= SECOND_MUSIC;
    }
    if (track->flags & TRACK_OVERLAY) {
        track->flags &= ~TRACK_OVERLAY;
        state->overlayVoices &= ~(1 << number);
    }
}

/*
 * @routine main 80031EEC OrderBalance
 * WHAT IT DOES: Order F6: sets how the volume is shared with the second voice.
 * HOW: One byte: 0 all for the first voice. A change that is going on stops.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderBalance(Track *track, MusicState *state, s32 voice)
{
    track->balance = *track->script++ << 8;
    track->balanceTime = 0;
    if (track->flags & TRACK_OVERLAY) {
        track->voice.mask |= VOICE_VOLUME;
    }
}

/*
 * @routine main 80031F30 OrderBalanceSlide
 * WHAT IT DOES: Order F7: lets the share of the second voice slide to a new one.
 * HOW: The time, then the share. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderBalanceSlide(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 80031FC0 OrderPan
 * WHAT IT DOES: Order AA: sets the pan.
 * HOW: One byte. A change that is going on stops.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPan(Track *track, MusicState *state, s32 voice)
{
    track->pan = *track->script++ << 8;
    track->panTime = 0;
    track->voice.mask |= VOICE_VOLUME;
}

/*
 * @routine main 80031FF0 OrderPanSlide
 * WHAT IT DOES: Order AB: lets the pan slide to a new one.
 * HOW: The time, then the pan. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPanSlide(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 80032078 OrderOctave
 * WHAT IT DOES: Order A5: sets the octave.
 * HOW: One byte.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderOctave(Track *track, MusicState *state, s32 voice)
{
    track->octave = *track->script++;
}

/*
 * @routine main 80032094 OrderOctaveUp
 * WHAT IT DOES: Order A6: one octave up.
 * HOW: Goes round after 15.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderOctaveUp(Track *track, MusicState *state, s32 voice)
{
    track->octave = (track->octave + 1) & 0xF;
}

/*
 * @routine main 800320AC OrderOctaveDown
 * WHAT IT DOES: Order A7: one octave down.
 * HOW: Goes round below 0.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderOctaveDown(Track *track, MusicState *state, s32 voice)
{
    track->octave--;
    track->octave &= 0xF;
}

/*
 * @routine main 800320C4 OrderInstrument
 * WHAT IT DOES: Order A1: gives the track an instrument.
 * HOW: Takes a second voice away first. The pitch goes over from the old instrument to the new one, but not
 *      if an effect has the voice at the moment. A track with two voices that take turns keeps its release.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderInstrument(Track *track, MusicState *state, s32 voice)
{
    u16 number;
    s32 instrument;
    Instrument *from;

    number = track->overlayVoice;
    instrument = *track->script++;
    if (second_music_runs) {
        number -= SECOND_MUSIC;
    }
    if (track->flags & TRACK_OVERLAY) {
        state->overlayVoices &= ~(1 << number);
        track->flags &= ~TRACK_OVERLAY;
    }
    if (track->kind != KIND_MUSIC || !(voice & state->playing & effect_player->active)) {
        track->voice.mask |= VOICE_PITCH;
        track->notePitch = track->notePitch * instrument_table[instrument].pitches[0] /
                           instrument_table[track->instrument].pitches[0];
    }
    if (track->flags & TRACK_ALTERNATE) {
        from = &instrument_table[instrument];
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
        TrackSetInstrument(track, instrument);
    }
}

/*
 * @routine main 80032274 OrderInstrumentStreamed
 * WHAT IT DOES: Order F2: gives the track an instrument whose sound lies at the end of the sound memory.
 * HOW: As order A1, but the sound starts at 76FE0 and not where the instrument says.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderInstrumentStreamed(Track *track, MusicState *state, s32 voice)
{
    s32 instrument;
    Instrument *from;

    instrument = *track->script++;
    from = &instrument_table[instrument];
    if (track->kind != KIND_MUSIC || !(voice & state->playing & effect_player->active)) {
        track->voice.mask |= VOICE_PITCH;
        track->notePitch = track->notePitch * from->pitches[0] / instrument_table[track->instrument].pitches[0];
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

/*
 * @routine main 800323CC OrderEnvelopeReset
 * WHAT IT DOES: Order B3: gives the voice back the envelope of its instrument.
 * HOW: A second voice gets the same.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderEnvelopeReset(Track *track, MusicState *state, s32 voice)
{
    Instrument *from;
    Track *second;

    from = &instrument_table[track->instrument];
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
        second = &sound_tracks[track->overlayVoice];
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

/*
 * @routine main 800324D8 OrderTranspose
 * WHAT IT DOES: Order C0: sets by how many half tones the notes are moved.
 * HOW: One signed byte.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderTranspose(Track *track, MusicState *state, s32 voice)
{
    track->transpose = (s8)*track->script++;
}

/*
 * @routine main 80032500 OrderTransposeAdd
 * WHAT IT DOES: Order C1: adds to the half tones the notes are moved by.
 * HOW: One signed byte.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderTransposeAdd(Track *track, MusicState *state, s32 voice)
{
    track->transpose += (s8)*track->script++;
}

/*
 * @routine main 8003252C OrderPitchSlide
 * WHAT IT DOES: Order A4: lets the pitch slide by some half tones from the next note on.
 * HOW: The time, then a signed byte. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPitchSlide(Track *track, MusicState *state, s32 voice)
{
    if ((track->nextSlideTime = *track->script++) == 0) {
        track->nextSlideTime = ORDER_ZERO_IS_256;
    }
    track->slideHalfTones = (s8)*track->script++;
}

/*
 * @routine main 8003257C OrderPortamentoOn
 * WHAT IT DOES: Order DA: from now on each note slides to the next.
 * HOW: One byte, the time of a slide. A time of 0 means 256 ticks. The notes are joined too.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPortamentoOn(Track *track, MusicState *state, s32 voice)
{
    if ((track->portamentoTime = *track->script++) == 0) {
        track->portamentoTime = ORDER_ZERO_IS_256;
    }
    track->lastTranspose = 0;
    track->lastNoteNumber = 0;
    track->noteJoining = JOIN_SLUR;
}

/*
 * @routine main 800325B8 OrderPortamentoOff
 * WHAT IT DOES: Order DB: ends the sliding from note to note.
 * HOW: The joining of the notes stays.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPortamentoOff(Track *track, MusicState *state, s32 voice)
{
    track->portamentoTime = 0;
}

/*
 * @routine main 800325C0 OrderFineTune
 * WHAT IT DOES: Order D8: sets the fine tuning.
 * HOW: One signed byte.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderFineTune(Track *track, MusicState *state, s32 voice)
{
    track->fineTune = (s8)*track->script++;
}

/*
 * @routine main 800325E8 OrderFineTuneAdd
 * WHAT IT DOES: Order D9: adds to the fine tuning.
 * HOW: One signed byte.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderFineTuneAdd(Track *track, MusicState *state, s32 voice)
{
    track->fineTune += (s8)*track->script++;
}
