/* The orders a sound script can give, last part: loops, jumps, the lengths of notes, drums, beats and
 * measures, and the end of a track. */
#include "sound_player.h"

/*
 * @routine main 80033224 OrderLoopStart
 * WHAT IT DOES: Order C8: a loop begins here.
 * HOW: Loops can lie in one another, four deep.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderLoopStart(Track *track, MusicState *state, s32 voice)
{
    track->loopDepth = (track->loopDepth + 1) & 3;
    track->loopStarts[track->loopDepth] = track->script;
    track->loopCounts[track->loopDepth] = 0;
}

/*
 * @routine main 80033264 OrderLoopEnd
 * WHAT IT DOES: Order C9: goes back to the start of the loop until it has run often enough.
 * HOW: One byte, how often. A 0 means 256 times.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderLoopEnd(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 800332EC OrderLoopJump
 * WHAT IT DOES: Order F0: goes elsewhere in one round of a loop.
 * HOW: The number of the round, 0 for 256, then how far to go. In other rounds the distance is skipped.
 *      The loop goes on.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderLoopJump(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 8003337C OrderLoopLeave
 * WHAT IT DOES: Order F1: leaves a loop in one of its rounds.
 * HOW: As order F0, but the loop is over.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderLoopLeave(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 80033420 OrderLoopForever
 * WHAT IT DOES: Order CA: goes back to the start of the loop, for ever.
 * HOW: Counts the rounds for the orders F0 and F1.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderLoopForever(Track *track, MusicState *state, s32 voice)
{
    track->loopCounts[track->loopDepth]++;
    track->script = track->loopStarts[track->loopDepth];
}

/*
 * @routine main 8003345C OrderNextLength
 * WHAT IT DOES: Order A2: gives the next note its length.
 * HOW: One byte, for the length and for the time until the key goes up.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderNextLength(Track *track, MusicState *state, s32 voice)
{
    s32 length;

    length = *track->script++;
    track->fixedNoteLength = 0;
    track->noteTime = length | (length << 8);
    track->lastNoteLength = length;
}

/*
 * @routine main 80033488 OrderFixedLength
 * WHAT IT DOES: Order DC: gives all notes one length from now on.
 * HOW: One signed byte that is added to the last length, within 1 and 255. A 0 gives the notes their own
 *      lengths back.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderFixedLength(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 800334EC OrderDrumsOn
 * WHAT IT DOES: Order EC: the notes are drums from now on.
 * HOW: Two bytes, how far away the set of drums is.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderDrumsOn(Track *track, MusicState *state, s32 voice)
{
    s32 offset;

    offset = *track->script++;
    offset |= *track->script++ << 8;
    track->song = track->script + (s16)offset;
    track->flags |= TRACK_DRUMS;
}

/*
 * @routine main 80033534 OrderDrumsOff
 * WHAT IT DOES: Order ED: the notes are notes again and no drums.
 * HOW: Takes the mark off the track.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderDrumsOff(Track *track, MusicState *state, s32 voice)
{
    track->flags &= ~TRACK_DRUMS;
}

/*
 * @routine main 80033548 OrderBeat
 * WHAT IT DOES: Order FD: sets the beat.
 * HOW: Two bytes: ticks in a beat, beats in a measure. The count starts afresh.
 * Entry: the track, its player, its voice. Exit: the player.
 */
void OrderBeat(Track *track, MusicState *state, s32 voice)
{
    state->ticksInBeat = *track->script++;
    state->beatsInMeasure = *track->script++;
    state->tick = 0;
    state->beat = 0;
}

/*
 * @routine main 80033588 OrderMeasure
 * WHAT IT DOES: Order FE: sets the number of the measure.
 * HOW: Two bytes, the low one first.
 * Entry: the track, its player, its voice. Exit: the player.
 */
void OrderMeasure(Track *track, MusicState *state, s32 voice)
{
    state->measure = *track->script++;
    state->measure |= *track->script++ << 8;
}

/*
 * @routine main 800335CC OrderMusicPause
 * WHAT IT DOES: Order F3: has the driver halt the music at the end of the tick.
 * HOW: Only sets the mark.
 * Entry: the track, its player, its voice. Exit: the player.
 */
void OrderMusicPause(Track *track, MusicState *state, s32 voice)
{
    state->pauseWanted = 1;
}

/*
 * @routine main 800335D8 OrderDecayAndSustain
 * WHAT IT DOES: Order B0: sets how the sound falls and its lasting level.
 * HOW: The orders AE and AF one after the other.
 * Entry: the track, its player, its voice. Exit: the track's voice.
 */
void OrderDecayAndSustain(Track *track, MusicState *state, s32 voice)
{
    OrderDecayRate(track, state, voice);
    OrderSustainLevel(track, state, voice);
}

/*
 * @routine main 80033628 OrderNoiseOnTimed
 * WHAT IT DOES: Order CE: the voice gives noise for some ticks.
 * HOW: One byte, the ticks. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track and the sound chip.
 */
void OrderNoiseOnTimed(Track *track, MusicState *state, s32 voice)
{
    s32 time;

    time = *track->script++;
    if (time != 0) {
        time++;
    } else {
        time = ORDER_ZERO_IS_256 + 1;
    }
    track->noiseTime = time;
    OrderNoiseOn(track, state, voice);
}

/*
 * @routine main 8003366C OrderNoiseSwitchTimed
 * WHAT IT DOES: Order CF: turns the noise of the voice over after some ticks: on if it is off, off if it is on.
 * HOW: One byte, the ticks. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderNoiseSwitchTimed(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 80033698 OrderModulationOnTimed
 * WHAT IT DOES: Order D2: the pitch follows the voice before for some ticks.
 * HOW: One byte, the ticks. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track and the sound chip.
 */
void OrderModulationOnTimed(Track *track, MusicState *state, s32 voice)
{
    s32 time;

    time = *track->script++;
    if (time != 0) {
        time++;
    } else {
        time = ORDER_ZERO_IS_256 + 1;
    }
    track->pitchModulationTime = time;
    OrderModulationOn(track, state, voice);
}

/*
 * @routine main 800336DC OrderModulationSwitchTimed
 * WHAT IT DOES: Order D3: after some ticks the pitch begins to follow the voice before, or ends it.
 * HOW: One byte, the ticks. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderModulationSwitchTimed(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 80033708 OrderEffectsOff
 * WHAT IT DOES: Order CB: takes everything off a voice.
 * HOW: Vibrato, tremolo, swing, drums, noise, reverb, the pitch of the voice before and the joining of
 *      notes.
 * Entry: the track, its player, its voice. Exit: the track and the sound chip.
 */
void OrderEffectsOff(Track *track, MusicState *state, s32 voice)
{
    track->flags &= ~(TRACK_VIBRATO | TRACK_TREMOLO | TRACK_PAN_SWING | TRACK_PITCH_FROM_LAST |
                      TRACK_VOLUME_FROM_LAST);
    OrderNoiseOff(track, state, voice);
    OrderModulationOff(track, state, voice);
    OrderReverbOff(track, state, voice);
    track->noteJoining &= ~(JOIN_SLUR | JOIN_FULL_LENGTH);
}

/*
 * @routine main 80033788 OrderPitchFromLastOn
 * WHAT IT DOES: Order D4: the voice before moves this one's pitch.
 * HOW: The driver does it, not the sound chip.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPitchFromLastOn(Track *track, MusicState *state, s32 voice)
{
    track->flags |= TRACK_PITCH_FROM_LAST;
}

/*
 * @routine main 8003379C OrderPitchFromLastOff
 * WHAT IT DOES: Order D5: the voice before moves this one's pitch no more.
 * HOW: The driver does it, not the sound chip.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPitchFromLastOff(Track *track, MusicState *state, s32 voice)
{
    track->flags &= ~TRACK_PITCH_FROM_LAST;
}

/*
 * @routine main 800337B0 OrderVolumeFromLastOn
 * WHAT IT DOES: Order D6: the voice before moves this one's volume.
 * HOW: The driver does it, not the sound chip.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderVolumeFromLastOn(Track *track, MusicState *state, s32 voice)
{
    track->flags |= TRACK_VOLUME_FROM_LAST;
}

/*
 * @routine main 800337C4 OrderVolumeFromLastOff
 * WHAT IT DOES: Order D7: the voice before moves this one's volume no more.
 * HOW: The driver does it, not the sound chip.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderVolumeFromLastOff(Track *track, MusicState *state, s32 voice)
{
    track->flags &= ~TRACK_VOLUME_FROM_LAST;
}

/*
 * @routine main 800337D8 OrderJump
 * WHAT IT DOES: Order EE: goes to another place in the script.
 * HOW: Two bytes, how far.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderJump(Track *track, MusicState *state, s32 voice)
{
    s32 offset;

    offset = *track->script++;
    offset |= *track->script++ << 8;
    track->script += (s16)offset;
}

/*
 * @routine main 80033818 OrderJumpOnCondition
 * WHAT IT DOES: Order EF: goes to another place in the script if the game has asked for it.
 * HOW: A command sets a number, and it must be as high as the byte in front of the distance. The byte is
 *      kept as the part that plays.
 * Entry: the track, its player, its voice. Exit: the track and the player.
 */
void OrderJumpOnCondition(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 80033894 OrderEnd
 * WHAT IT DOES: Order A0: ends a track.
 * HOW: Takes its voice, and its second voices, out of the player. When the last track of the music ends, no
 *      song plays. When an effect ends, its voice goes back to the music with everything written anew.
 * Entry: the track, its player, its voice. Exit: the player and the sound chip.
 */
void OrderEnd(Track *track, MusicState *state, s32 voice)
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
            if (second_music_runs) {
                number -= SECOND_MUSIC;
            }
            state->overlayVoices &= ~(1 << number);
        }
        if (track->flags & TRACK_ALTERNATE) {
            state->alternateVoices &= ~(1 << track->alternateVoice);
        }
    } else {
        rest = voice ^ 0xFF0000;
        effect_player->active &= rest;
        effect_player->noiseVoices &= rest;
        effect_player->reverbVoices &= rest;
        effect_player->modulatedVoices &= rest;
        music_player->keyOn &= ~voice;
        music_player->playing &= ~voice;
        music_player->keyOff &= ~voice;
        second = &sound_tracks[track->alternateVoice];
        second->voice.mask |= VOICE_INSTRUMENT;
    }
    track->flags = 0;
    music_player->updateFlags |= UPDATE_NOISE_CLOCK;
    VoicesNoiseWrite();
    VoicesReverbWrite();
    VoicesModulationWrite();
}
