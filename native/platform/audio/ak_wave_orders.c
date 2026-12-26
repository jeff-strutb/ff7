/* The orders a sound script can give, second part: vibrato, tremolo and the swing from side to side. Each
 * follows a wave of the table ak_swing_waves, with a speed and a depth, and the depth can slide. */
#include "ak_player.h"

/* Order B4: starts vibrato. */
void ak_OrderVibratoOn(Track *track, MusicState *state, s32 voice)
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
    track->vibratoWave = ak_swing_waves[track->vibratoWaveKind];
    track->vibratoDelay = track->vibratoDelayStart;
    track->vibratoCounter = 1;
}

/* Order B5: sets the depth of the vibrato. */
void ak_OrderVibratoDepth(Track *track, MusicState *state, s32 voice)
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

/* Order DD: lets the depth of the vibrato slide to a new one. */
void ak_OrderVibratoDepthSlide(Track *track, MusicState *state, s32 voice)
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

/* Order B6: ends the vibrato. */
void ak_OrderVibratoOff(Track *track, MusicState *state, s32 voice)
{
    track->vibratoPitch = 0;
    track->flags &= ~TRACK_VIBRATO;
    track->voice.mask |= VOICE_PITCH;
}

/* Order B8: starts tremolo. */
void ak_OrderTremoloOn(Track *track, MusicState *state, s32 voice)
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
    track->tremoloWave = ak_swing_waves[track->tremoloWaveKind];
    track->tremoloDelay = track->tremoloDelayStart;
    track->tremoloCounter = 1;
}

/* Order B9: sets the depth of the tremolo. */
void ak_OrderTremoloDepth(Track *track, MusicState *state, s32 voice)
{
    track->tremoloDepth = *track->script++ << 8;
}

/* Order DE: lets the depth of the tremolo slide to a new one. */
void ak_OrderTremoloDepthSlide(Track *track, MusicState *state, s32 voice)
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

/* Order BA: ends the tremolo. */
void ak_OrderTremoloOff(Track *track, MusicState *state, s32 voice)
{
    track->tremoloVolume = 0;
    track->flags &= ~TRACK_TREMOLO;
    track->voice.mask |= VOICE_VOLUME;
}

/* Order BC: lets the sound swing from side to side. */
void ak_OrderPanSwingOn(Track *track, MusicState *state, s32 voice)
{
    track->flags |= TRACK_PAN_SWING;
    if ((track->panSwingRate = *track->script++) == 0) {
        track->panSwingRate = ORDER_ZERO_IS_256;
    }
    track->panSwingWaveKind = *track->script++;
    track->panSwingWave = ak_swing_waves[track->panSwingWaveKind];
    track->panSwingCounter = 1;
}

/* Order BD: sets how far the sound swings from side to side. */
void ak_OrderPanSwingDepth(Track *track, MusicState *state, s32 voice)
{
    track->panSwingDepth = *track->script++ * 128;
}

/* Order DF: lets the width of the swing slide to a new one. */
void ak_OrderPanSwingDepthSlide(Track *track, MusicState *state, s32 voice)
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

/* Order BE: ends the swing from side to side. */
void ak_OrderPanSwingOff(Track *track, MusicState *state, s32 voice)
{
    track->panSwing = 0;
    track->flags &= ~TRACK_PAN_SWING;
    track->voice.mask |= VOICE_VOLUME;
}
