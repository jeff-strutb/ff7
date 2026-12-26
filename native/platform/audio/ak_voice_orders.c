/* The orders a sound script can give, third part: what a voice is: noise, reverb, a pitch that follows
 * another voice, the envelope, the joining of notes and the second voice that takes turns. */
#include "ak_player.h"

/* Order C4: the voice gives noise. */
void ak_OrderNoiseOn(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->noiseVoices |= voice;
    } else {
        ak_effect_player->noiseVoices |= voice;
    }
    ak_music_player->updateFlags |= UPDATE_NOISE_CLOCK;
    ak_VoicesNoiseWrite();
}

/* Order C5: the voice gives its sound again and no noise. */
void ak_OrderNoiseOff(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->noiseVoices &= ~voice;
    } else {
        ak_effect_player->noiseVoices &= ~voice;
    }
    ak_music_player->updateFlags |= UPDATE_NOISE_CLOCK;
    ak_VoicesNoiseWrite();
    track->noiseTime = 0;
}

/* Order C6: the voice's pitch follows the sound of the voice before. */
void ak_OrderModulationOn(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->modulatedVoices |= voice;
    } else if (!(voice & 0x555555)) {
        ak_effect_player->modulatedVoices |= voice;
    }
    ak_VoicesModulationWrite();
}

/* Order C7: the voice's pitch is its own again. */
void ak_OrderModulationOff(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->modulatedVoices &= ~voice;
    } else {
        ak_effect_player->modulatedVoices &= ~voice;
    }
    ak_VoicesModulationWrite();
    track->pitchModulationTime = 0;
}

/* Order C2: the voice has reverb. */
void ak_OrderReverbOn(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->reverbVoices |= voice;
    } else {
        ak_effect_player->reverbVoices |= voice;
    }
    ak_VoicesReverbWrite();
}

/* Order C3: the voice has no reverb. */
void ak_OrderReverbOff(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->reverbVoices &= ~voice;
    } else {
        ak_effect_player->reverbVoices &= ~voice;
    }
    ak_VoicesReverbWrite();
}

/* Order CC: the notes are joined from now on. */
void ak_OrderSlurOn(Track *track, MusicState *state, s32 voice)
{
    track->noteJoining = JOIN_SLUR;
}

/* Order CD: does nothing. */
void ak_OrderSlurOff(Track *track, MusicState *state, s32 voice)
{
}

/* Order D0: each note sounds for its whole length from now on. */
void ak_OrderFullLengthOn(Track *track, MusicState *state, s32 voice)
{
    track->noteJoining = JOIN_FULL_LENGTH;
}

/* Order D1: does nothing. */
void ak_OrderFullLengthOff(Track *track, MusicState *state, s32 voice)
{
}

/* Order AC: sets the speed of the noise. */
void ak_OrderNoiseClock(Track *track, MusicState *state, s32 voice)
{
    s32 value;

    value = *track->script++;
    if (track->kind == KIND_MUSIC) {
        if (value & 0xC0) {
            state->noiseClock = (state->noiseClock + (value & 0x3F)) & 0x3F;
        } else {
            state->noiseClock = value;
        }
    } else {
        if (value & 0xC0) {
            ak_effect_player->noiseClock = (ak_effect_player->noiseClock + (value & 0x3F)) & 0x3F;
        } else {
            ak_effect_player->noiseClock = value;
        }
    }
    ak_music_player->updateFlags |= UPDATE_NOISE_CLOCK;
}

/* Order AD: sets how fast the sound swells. */
void ak_OrderAttackRate(Track *track, MusicState *state, s32 voice)
{
    track->voice.attackRate = *track->script++;
    track->voice.mask |= VOICE_ATTACK;
    if (track->flags & TRACK_OVERLAY) {
        ak_sound_tracks[track->overlayVoice].voice.attackRate = track->voice.attackRate;
    }
}

/* Order AE: sets how fast the sound falls to its lasting level. */
void ak_OrderDecayRate(Track *track, MusicState *state, s32 voice)
{
    track->voice.decayRate = *track->script++;
    track->voice.mask |= 0x1000;
    if (track->flags & TRACK_OVERLAY) {
        ak_sound_tracks[track->overlayVoice].voice.decayRate = track->voice.decayRate;
    }
}

/* Order AF: sets the lasting level of the sound. */
void ak_OrderSustainLevel(Track *track, MusicState *state, s32 voice)
{
    track->voice.sustainLevel = *track->script++;
    track->voice.mask |= 0x8000;
    if (track->flags & TRACK_OVERLAY) {
        ak_sound_tracks[track->overlayVoice].voice.sustainLevel = track->voice.sustainLevel;
    }
}

/* Order B1: sets how the lasting level changes. */
void ak_OrderSustainRate(Track *track, MusicState *state, s32 voice)
{
    track->voice.sustainRate = *track->script++;
    track->voice.mask |= VOICE_SUSTAIN;
    if (track->flags & TRACK_OVERLAY) {
        ak_sound_tracks[track->overlayVoice].voice.sustainRate = track->voice.sustainRate;
    }
}

/* Order B2: sets how fast the sound fades when the key is up. */
void ak_OrderReleaseRate(Track *track, MusicState *state, s32 voice)
{
    track->voice.releaseRate = *track->script++;
    track->voice.mask |= VOICE_RELEASE;
    if (track->flags & TRACK_OVERLAY) {
        ak_sound_tracks[track->overlayVoice].voice.releaseRate = track->voice.releaseRate;
    }
}

/* Order B7: sets the way the sound swells. */
void ak_OrderAttackMode(Track *track, MusicState *state, s32 voice)
{
    track->voice.attackMode = *track->script++;
    track->voice.mask |= 0x100;
    if (track->flags & TRACK_OVERLAY) {
        ak_sound_tracks[track->overlayVoice].voice.attackMode = track->voice.attackMode;
    }
}

/* Order BB: sets the way the lasting level changes. */
void ak_OrderSustainMode(Track *track, MusicState *state, s32 voice)
{
    track->voice.sustainMode = *track->script++;
    track->voice.mask |= 0x200;
    if (track->flags & TRACK_OVERLAY) {
        ak_sound_tracks[track->overlayVoice].voice.sustainMode = track->voice.sustainMode;
    }
}

/* Order BF: sets the way the sound fades. */
void ak_OrderReleaseMode(Track *track, MusicState *state, s32 voice)
{
    track->voice.releaseMode = *track->script++;
    track->voice.mask |= 0x400;
    if (track->flags & TRACK_OVERLAY) {
        ak_sound_tracks[track->overlayVoice].voice.releaseMode = track->voice.releaseMode;
    }
}

/* Order F8: gives the track a second voice that takes turns with the first. */
void ak_OrderAlternateOn(Track *track, MusicState *state, s32 voice)
{
    u16 number;
    s32 second;
    s32 used;

    track->voice.releaseRate = *track->script++;
    if (!(track->flags & TRACK_ALTERNATE)) {
        number = 0;
        second = 1;
        used = state->active | state->overlayVoices | state->alternateVoices;
        while (1) {
            if (!(used & second)) {
                break;
            }
            second <<= 1;
            number++;
            if (!(second & ALL_VOICES)) {
                break;
            }
        }
        if (second & ALL_VOICES) {
            state->alternateVoices |= second;
            track->alternateVoice = number;
            track->flags |= TRACK_ALTERNATE;
        }
    }
}

/* Order F9: ends the taking of turns. */
void ak_OrderAlternateOff(Track *track, MusicState *state, s32 voice)
{
    state->alternateVoices &= ~(1 << track->alternateVoice);
    track->flags &= ~TRACK_ALTERNATE;
    track->voice.releaseRate = ak_instrument_table[track->instrument].releaseRate;
    track->voice.mask |= VOICE_RELEASE;
}
