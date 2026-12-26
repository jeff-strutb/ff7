/* The orders a sound script can give, second part: vibrato, tremolo and the swing from side to side. Each
 * follows a wave of the table swing_waves, with a speed and a depth, and the depth can slide. */
#include "sound_player.h"

/*
 * @routine main 80032614 OrderVibratoOn
 * WHAT IT DOES: Order B4: starts vibrato.
 * HOW: Three bytes: how long after the start of a note it comes, its speed and its wave. For an effect the
 *      first byte is the depth instead, and vibrato comes at once.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderVibratoOn(Track *track, MusicState *state, s32 voice)
{
    s32 value;
    s32 pitch;
    s32 depth;
    s32 amplitude;

    track->flags |= TRACK_VIBRATO;
    if (track->kind != KIND_MUSIC) {
        track->vibratoDelayStart = 0;
        value = *track->script++;
        if (value) {
            track->vibratoDepth = value << 8;
        }
    } else {
        track->vibratoDelayStart = *track->script++;
    }
    if ((track->vibratoRate = *track->script++) == 0) {
        track->vibratoRate = ORDER_ZERO_IS_256;
    }
    pitch = (u16)track->notePitch;
    track->vibratoWaveKind = *track->script++;
    depth = (track->vibratoDepth & 0x7F00) >> 8;
    amplitude = (track->vibratoDepth & 0x8000 ? depth * pitch : depth * (pitch * 15 >> 8)) >> 7;
    track->vibratoAmplitude = amplitude;
    track->vibratoWave = swing_waves[track->vibratoWaveKind];
    track->vibratoDelay = track->vibratoDelayStart;
    track->vibratoCounter = 1;
}

/*
 * @routine main 80032718 OrderVibratoDepth
 * WHAT IT DOES: Order B5: sets the depth of the vibrato.
 * HOW: One byte; its highest bit makes the vibrato much wider.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderVibratoDepth(Track *track, MusicState *state, s32 voice)
{
    s32 value;
    s32 pitch;
    s32 depth;
    s32 swing;

    pitch = track->notePitch;
    value = *track->script++ << 8;
    track->vibratoDepth = value;
    depth = (u32)(value & 0x7F00) >> 8;
    if (value & 0x8000) {
        swing = depth * pitch;
    } else {
        swing = depth * (pitch * 15 >> 8);
    }
    track->vibratoAmplitude = swing >> 7;
}

/*
 * @routine main 80032770 OrderVibratoDepthSlide
 * WHAT IT DOES: Order DD: lets the depth of the vibrato slide to a new one.
 * HOW: The time, then the depth. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderVibratoDepthSlide(Track *track, MusicState *state, s32 voice)
{
    s32 time;
    s32 value;

    time = *track->script++;
    if (time == 0) {
        time = ORDER_ZERO_IS_256;
    }
    value = *track->script++ << 8;
    track->vibratoDepthTime = time;
    track->vibratoDepthStep = (value - track->vibratoDepth) / time;
}

/*
 * @routine main 800327E0 OrderVibratoOff
 * WHAT IT DOES: Order B6: ends the vibrato.
 * HOW: The pitch goes back to the note.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderVibratoOff(Track *track, MusicState *state, s32 voice)
{
    track->vibratoPitch = 0;
    track->flags &= ~TRACK_VIBRATO;
    track->voice.mask |= VOICE_PITCH;
}

/*
 * @routine main 80032804 OrderTremoloOn
 * WHAT IT DOES: Order B8: starts tremolo.
 * HOW: Three bytes as in order B4, for the volume.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderTremoloOn(Track *track, MusicState *state, s32 voice)
{
    s32 value;

    track->flags |= TRACK_TREMOLO;
    if (track->kind != KIND_MUSIC) {
        track->tremoloDelayStart = 0;
        value = *track->script++;
        if (value) {
            track->tremoloDepth = value << 8;
        }
    } else {
        track->tremoloDelayStart = *track->script++;
    }
    if ((track->tremoloRate = *track->script++) == 0) {
        track->tremoloRate = ORDER_ZERO_IS_256;
    }
    track->tremoloWaveKind = *track->script++;
    track->tremoloWave = swing_waves[track->tremoloWaveKind];
    track->tremoloDelay = track->tremoloDelayStart;
    track->tremoloCounter = 1;
}

/*
 * @routine main 800328D4 OrderTremoloDepth
 * WHAT IT DOES: Order B9: sets the depth of the tremolo.
 * HOW: One byte.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderTremoloDepth(Track *track, MusicState *state, s32 voice)
{
    track->tremoloDepth = *track->script++ << 8;
}

/*
 * @routine main 800328F8 OrderTremoloDepthSlide
 * WHAT IT DOES: Order DE: lets the depth of the tremolo slide to a new one.
 * HOW: The time, then the depth. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderTremoloDepthSlide(Track *track, MusicState *state, s32 voice)
{
    s32 time;
    s32 value;

    time = *track->script++;
    if (time == 0) {
        time = ORDER_ZERO_IS_256;
    }
    value = *track->script++ << 8;
    track->tremoloDepthTime = time;
    track->tremoloDepthStep = (value - track->tremoloDepth) / time;
}

/*
 * @routine main 80032968 OrderTremoloOff
 * WHAT IT DOES: Order BA: ends the tremolo.
 * HOW: The volume goes back to the note's.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderTremoloOff(Track *track, MusicState *state, s32 voice)
{
    track->tremoloVolume = 0;
    track->flags &= ~TRACK_TREMOLO;
    track->voice.mask |= VOICE_VOLUME;
}

/*
 * @routine main 8003298C OrderPanSwingOn
 * WHAT IT DOES: Order BC: lets the sound swing from side to side.
 * HOW: Two bytes, the speed and the wave. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPanSwingOn(Track *track, MusicState *state, s32 voice)
{
    track->flags |= TRACK_PAN_SWING;
    if ((track->panSwingRate = *track->script++) == 0) {
        track->panSwingRate = ORDER_ZERO_IS_256;
    }
    track->panSwingWaveKind = *track->script++;
    track->panSwingWave = swing_waves[track->panSwingWaveKind];
    track->panSwingCounter = 1;
}

/*
 * @routine main 80032A04 OrderPanSwingDepth
 * WHAT IT DOES: Order BD: sets how far the sound swings from side to side.
 * HOW: One byte.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPanSwingDepth(Track *track, MusicState *state, s32 voice)
{
    track->panSwingDepth = *track->script++ * 128;
}

/*
 * @routine main 80032A28 OrderPanSwingDepthSlide
 * WHAT IT DOES: Order DF: lets the width of the swing slide to a new one.
 * HOW: The time, then the width. A time of 0 means 256 ticks.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPanSwingDepthSlide(Track *track, MusicState *state, s32 voice)
{
    s32 time;
    s32 value;

    time = *track->script++;
    if (time == 0) {
        time = ORDER_ZERO_IS_256;
    }
    value = *track->script++ * 128;
    track->panSwingDepthTime = time;
    track->panSwingDepthStep = (value - track->panSwingDepth) / time;
}

/*
 * @routine main 80032A98 OrderPanSwingOff
 * WHAT IT DOES: Order BE: ends the swing from side to side.
 * HOW: The pan goes back to the track's.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderPanSwingOff(Track *track, MusicState *state, s32 voice)
{
    track->panSwing = 0;
    track->flags &= ~TRACK_PAN_SWING;
    track->voice.mask |= VOICE_VOLUME;
}
