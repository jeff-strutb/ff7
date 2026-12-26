/* The orders a sound script can give, last part: loops, jumps, the lengths of notes, drums, beats and
 * measures, and the end of a track. */
#include "ak_player.h"

/* Order C8: a loop begins here. */
void ak_OrderLoopStart(Track *track, MusicState *state, s32 voice)
{
    track->loopDepth = (track->loopDepth + 1) & 3;
    track->loopStarts[track->loopDepth] = track->script;
    track->loopCounts[track->loopDepth] = 0;
}

/* Order C9: goes back to the start of the loop until it has run often enough. */
void ak_OrderLoopEnd(Track *track, MusicState *state, s32 voice)
{
    s32 count;

    count = *track->script++;
    if (count == 0) {
        count = ORDER_ZERO_IS_256;
    }
    if (++track->loopCounts[track->loopDepth] != count) {
        track->script = track->loopStarts[track->loopDepth];
    } else {
        track->loopDepth--;
        track->loopDepth &= 3;
    }
}

/* Order F0: goes elsewhere in one round of a loop. */
void ak_OrderLoopJump(Track *track, MusicState *state, s32 voice)
{
    s32 count;
    s32 offset;

    count = *track->script++;
    if (count == 0) {
        count = ORDER_ZERO_IS_256;
    }
    if (track->loopCounts[track->loopDepth] + 1 != count) {
        track->script += 2;
    } else {
        offset = *track->script++;
        offset |= *track->script++ << 8;
        track->script += (s16)offset;
    }
}

/* Order F1: leaves a loop in one of its rounds. */
void ak_OrderLoopLeave(Track *track, MusicState *state, s32 voice)
{
    s32 count;
    s32 offset;

    count = *track->script++;
    if (count == 0) {
        count = ORDER_ZERO_IS_256;
    }
    if (track->loopCounts[track->loopDepth] + 1 != count) {
        track->script += 2;
    } else {
        offset = *track->script++;
        offset |= *track->script++ << 8;
        track->script += (s16)offset;
        track->loopDepth--;
        track->loopDepth &= 3;
    }
}

/* Order CA: goes back to the start of the loop, for ever. */
void ak_OrderLoopForever(Track *track, MusicState *state, s32 voice)
{
    track->loopCounts[track->loopDepth]++;
    track->script = track->loopStarts[track->loopDepth];
}

/* Order A2: gives the next note its length. */
void ak_OrderNextLength(Track *track, MusicState *state, s32 voice)
{
    s32 length;

    length = *track->script++;
    track->fixedNoteLength = 0;
    track->noteTime = length | (length << 8);
    track->lastNoteLength = length;
}

/* Order DC: gives all notes one length from now on. */
void ak_OrderFixedLength(Track *track, MusicState *state, s32 voice)
{
    s16 length;

    length = (s8)*track->script++;
    if (length != 0) {
        length += track->lastNoteLength;
        if (length <= 0) {
            length = 1;
        } else if (length >= 256) {
            length = 255;
        }
    }
    track->fixedNoteLength = length;
}

/* Order EC: the notes are drums from now on. */
void ak_OrderDrumsOn(Track *track, MusicState *state, s32 voice)
{
    s32 offset;

    offset = *track->script++;
    offset |= *track->script++ << 8;
    track->song = track->script + (s16)offset;
    track->flags |= TRACK_DRUMS;
}

/* Order ED: the notes are notes again and no drums. */
void ak_OrderDrumsOff(Track *track, MusicState *state, s32 voice)
{
    track->flags &= ~TRACK_DRUMS;
}

/* Order FD: sets the beat. */
void ak_OrderBeat(Track *track, MusicState *state, s32 voice)
{
    state->ticksInBeat = *track->script++;
    state->beatsInMeasure = *track->script++;
    state->tick = 0;
    state->beat = 0;
}

/* Order FE: sets the number of the measure. */
void ak_OrderMeasure(Track *track, MusicState *state, s32 voice)
{
    state->measure = *track->script++;
    state->measure |= *track->script++ << 8;
}

/* Order F3: has the driver halt the music at the end of the tick. */
void ak_OrderMusicPause(Track *track, MusicState *state, s32 voice)
{
    state->pauseWanted = 1;
}

/* Order B0: sets how the sound falls and its lasting level. */
void ak_OrderDecayAndSustain(Track *track, MusicState *state, s32 voice)
{
    ak_OrderDecayRate(track, state, voice);
    ak_OrderSustainLevel(track, state, voice);
}

/* Order CE: the voice gives noise for some ticks. */
void ak_OrderNoiseOnTimed(Track *track, MusicState *state, s32 voice)
{
    s32 time;

    time = *track->script++;
    if (time != 0) {
        time++;
    } else {
        time = ORDER_ZERO_IS_256 + 1;
    }
    track->noiseTime = time;
    ak_OrderNoiseOn(track, state, voice);
}

/* Order CF: turns the noise of the voice over after some ticks: on if it is off, off if it is on. */
void ak_OrderNoiseSwitchTimed(Track *track, MusicState *state, s32 voice)
{
    s32 time;

    time = *track->script++;
    if (time != 0) {
        time++;
    } else {
        time = ORDER_ZERO_IS_256 + 1;
    }
    track->noiseTime = time;
}

/* Order D2: the pitch follows the voice before for some ticks. */
void ak_OrderModulationOnTimed(Track *track, MusicState *state, s32 voice)
{
    s32 time;

    time = *track->script++;
    if (time != 0) {
        time++;
    } else {
        time = ORDER_ZERO_IS_256 + 1;
    }
    track->pitchModulationTime = time;
    ak_OrderModulationOn(track, state, voice);
}

/* Order D3: after some ticks the pitch begins to follow the voice before, or ends it. */
void ak_OrderModulationSwitchTimed(Track *track, MusicState *state, s32 voice)
{
    s32 time;

    time = *track->script++;
    if (time != 0) {
        time++;
    } else {
        time = ORDER_ZERO_IS_256 + 1;
    }
    track->pitchModulationTime = time;
}

/* Order CB: takes everything off a voice. */
void ak_OrderEffectsOff(Track *track, MusicState *state, s32 voice)
{
    track->flags &= ~(TRACK_VIBRATO | TRACK_TREMOLO | TRACK_PAN_SWING | TRACK_PITCH_FROM_LAST |
                      TRACK_VOLUME_FROM_LAST);
    ak_OrderNoiseOff(track, state, voice);
    ak_OrderModulationOff(track, state, voice);
    ak_OrderReverbOff(track, state, voice);
    track->noteJoining &= ~(JOIN_SLUR | JOIN_FULL_LENGTH);
}

/* Order D4: the voice before moves this one's pitch. */
void ak_OrderPitchFromLastOn(Track *track, MusicState *state, s32 voice)
{
    track->flags |= TRACK_PITCH_FROM_LAST;
}

/* Order D5: the voice before moves this one's pitch no more. */
void ak_OrderPitchFromLastOff(Track *track, MusicState *state, s32 voice)
{
    track->flags &= ~TRACK_PITCH_FROM_LAST;
}

/* Order D6: the voice before moves this one's volume. */
void ak_OrderVolumeFromLastOn(Track *track, MusicState *state, s32 voice)
{
    track->flags |= TRACK_VOLUME_FROM_LAST;
}

/* Order D7: the voice before moves this one's volume no more. */
void ak_OrderVolumeFromLastOff(Track *track, MusicState *state, s32 voice)
{
    track->flags &= ~TRACK_VOLUME_FROM_LAST;
}

/* Order EE: goes to another place in the script. */
void ak_OrderJump(Track *track, MusicState *state, s32 voice)
{
    s32 offset;

    offset = *track->script++;
    offset |= *track->script++ << 8;
    track->script += (s16)offset;
}

/* Order EF: goes to another place in the script if the game has asked for it. */
void ak_OrderJumpOnCondition(Track *track, MusicState *state, s32 voice)
{
    s32 least;
    s32 offset;

    least = *track->script++;
    if (state->condition != 0 && state->condition >= least) {
        offset = *track->script++;
        offset |= *track->script++ << 8;
        track->script += (s16)offset;
        state->partPlaying = least;
    } else {
        track->script += 2;
    }
}

/* Order A0: ends a track. */
void ak_OrderEnd(Track *track, MusicState *state, s32 voice)
{
    s32 rest;
    u16 number;
    Track *second;

    if (track->kind == KIND_MUSIC) {
        rest = voice ^ ALL_VOICES;
        state->active &= rest;
        if (state->active == 0) {
            state->songId = 0;
        }
        state->noiseVoices &= rest;
        state->reverbVoices &= rest;
        state->modulatedVoices &= rest;
        if (track->flags & TRACK_OVERLAY) {
            number = track->overlayVoice;
            if (ak_second_music_runs) {
                number -= SECOND_MUSIC;
            }
            state->overlayVoices &= ~(1 << (number & 31));
        }
        if (track->flags & TRACK_ALTERNATE) {
            state->alternateVoices &= ~(1 << track->alternateVoice);
        }
    } else {
        rest = voice ^ 0xFF0000;
        ak_effect_player->active &= rest;
        ak_effect_player->noiseVoices &= rest;
        ak_effect_player->reverbVoices &= rest;
        ak_effect_player->modulatedVoices &= rest;
        ak_music_player->keyOn &= ~voice;
        ak_music_player->playing &= ~voice;
        ak_music_player->keyOff &= ~voice;
        second = &ak_sound_tracks[track->alternateVoice];
        second->voice.mask |= VOICE_INSTRUMENT;
    }
    track->flags = 0;
    ak_music_player->updateFlags |= UPDATE_NOISE_CLOCK;
    ak_VoicesNoiseWrite();
    ak_VoicesReverbWrite();
    ak_VoicesModulationWrite();
}

/* The orders E0 to E7, FA to FC and FF, which have no meaning: ends the track. */
void ak_OrderUnused(Track *track, MusicState *state, s32 voice)
{
    ak_OrderEnd(track, state, voice);
}
