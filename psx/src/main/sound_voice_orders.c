/* The orders a sound script can give, third part: what a voice is: noise, reverb, a pitch that follows
 * another voice, the envelope, the joining of notes and the second voice that takes turns. */
#include "sound_player.h"

/*
 * @routine main 80032ABC OrderNoiseOn
 * WHAT IT DOES: Order C4: the voice gives noise.
 * HOW: The set belongs to the player, the effects have their own.
 * Entry: the track, its player, its voice. Exit: the sound chip.
 */
void OrderNoiseOn(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->noiseVoices |= voice;
    } else {
        effect_player->noiseVoices |= voice;
    }
    music_player->updateFlags |= UPDATE_NOISE_CLOCK;
    VoicesNoiseWrite();
}

/*
 * @routine main 80032B30 OrderNoiseOff
 * WHAT IT DOES: Order C5: the voice gives its sound again and no noise.
 * HOW: Ends the wait for that too.
 * Entry: the track, its player, its voice. Exit: the sound chip.
 */
void OrderNoiseOff(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->noiseVoices &= ~voice;
    } else {
        effect_player->noiseVoices &= ~voice;
    }
    music_player->updateFlags |= UPDATE_NOISE_CLOCK;
    VoicesNoiseWrite();
    track->noiseTime = 0;
}

/*
 * @routine main 80032BB4 OrderModulationOn
 * WHAT IT DOES: Order C6: the voice's pitch follows the sound of the voice before.
 * HOW: For effects only the second voice of a pair can.
 * Entry: the track, its player, its voice. Exit: the sound chip.
 */
void OrderModulationOn(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->modulatedVoices |= voice;
    } else if (!(voice & 0x555555)) {
        effect_player->modulatedVoices |= voice;
    }
    VoicesModulationWrite();
}

/*
 * @routine main 80032C20 OrderModulationOff
 * WHAT IT DOES: Order C7: the voice's pitch is its own again.
 * HOW: Ends the wait for that too.
 * Entry: the track, its player, its voice. Exit: the sound chip.
 */
void OrderModulationOff(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->modulatedVoices &= ~voice;
    } else {
        effect_player->modulatedVoices &= ~voice;
    }
    VoicesModulationWrite();
    track->pitchModulationTime = 0;
}

/*
 * @routine main 80032C8C OrderReverbOn
 * WHAT IT DOES: Order C2: the voice has reverb.
 * HOW: The set belongs to the player, the effects have their own.
 * Entry: the track, its player, its voice. Exit: the sound chip.
 */
void OrderReverbOn(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->reverbVoices |= voice;
    } else {
        effect_player->reverbVoices |= voice;
    }
    VoicesReverbWrite();
}

/*
 * @routine main 80032CE8 OrderReverbOff
 * WHAT IT DOES: Order C3: the voice has no reverb.
 * HOW: The set belongs to the player, the effects have their own.
 * Entry: the track, its player, its voice. Exit: the sound chip.
 */
void OrderReverbOff(Track *track, MusicState *state, s32 voice)
{
    if (track->kind == KIND_MUSIC) {
        state->reverbVoices &= ~voice;
    } else {
        effect_player->reverbVoices &= ~voice;
    }
    VoicesReverbWrite();
}

/*
 * @routine main 80032D44 OrderSlurOn
 * WHAT IT DOES: Order CC: the notes are joined from now on.
 * HOW: The key goes down only for the first of them.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderSlurOn(Track *track, MusicState *state, s32 voice)
{
    track->noteJoining = JOIN_SLUR;
}

/*
 * @routine main 80032D50 OrderSlurOff
 * WHAT IT DOES: Order CD: does nothing.
 * HOW: TrackPeekNote has seen it while the note before began, and has ended the joining there.
 * Entry: the track, its player, its voice. Exit: nothing.
 */
void OrderSlurOff(Track *track, MusicState *state, s32 voice)
{
}

/*
 * @routine main 80032D58 OrderFullLengthOn
 * WHAT IT DOES: Order D0: each note sounds for its whole length from now on.
 * HOW: The key does not go up two ticks early.
 * Entry: the track, its player, its voice. Exit: the track.
 */
void OrderFullLengthOn(Track *track, MusicState *state, s32 voice)
{
    track->noteJoining = JOIN_FULL_LENGTH;
}

/*
 * @routine main 80032D64 OrderFullLengthOff
 * WHAT IT DOES: Order D1: does nothing.
 * HOW: As order CD: TrackPeekNote has ended the full length of order D0 already.
 * Entry: the track, its player, its voice. Exit: nothing.
 */
void OrderFullLengthOff(Track *track, MusicState *state, s32 voice)
{
}

/*
 * @routine main 80032D6C OrderNoiseClock
 * WHAT IT DOES: Order AC: sets the speed of the noise.
 * HOW: One byte. From 64 on its lower six bits are added to the speed; below, it is the speed.
 * Entry: the track, its player, its voice. Exit: the player or the effects.
 */
void OrderNoiseClock(Track *track, MusicState *state, s32 voice)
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
            effect_player->noiseClock = (effect_player->noiseClock + (value & 0x3F)) & 0x3F;
        } else {
            effect_player->noiseClock = value;
        }
    }
    music_player->updateFlags |= UPDATE_NOISE_CLOCK;
}

/*
 * @routine main 80032E08 OrderAttackRate
 * WHAT IT DOES: Order AD: sets how fast the sound swells.
 * HOW: One byte. A second voice that sounds with this one gets the same.
 * Entry: the track, its player, its voice. Exit: the track's voice.
 */
void OrderAttackRate(Track *track, MusicState *state, s32 voice)
{
    track->voice.attackRate = *track->script++;
    track->voice.mask |= VOICE_ATTACK;
    if (track->flags & TRACK_OVERLAY) {
        sound_tracks[track->overlayVoice].voice.attackRate = track->voice.attackRate;
    }
}

/*
 * @routine main 80032E6C OrderDecayRate
 * WHAT IT DOES: Order AE: sets how fast the sound falls to its lasting level.
 * HOW: One byte. A second voice that sounds with this one gets the same.
 * Entry: the track, its player, its voice. Exit: the track's voice.
 */
void OrderDecayRate(Track *track, MusicState *state, s32 voice)
{
    track->voice.decayRate = *track->script++;
    track->voice.mask |= 0x1000;
    if (track->flags & TRACK_OVERLAY) {
        sound_tracks[track->overlayVoice].voice.decayRate = track->voice.decayRate;
    }
}

/*
 * @routine main 80032ED0 OrderSustainLevel
 * WHAT IT DOES: Order AF: sets the lasting level of the sound.
 * HOW: One byte. A second voice that sounds with this one gets the same.
 * Entry: the track, its player, its voice. Exit: the track's voice.
 */
void OrderSustainLevel(Track *track, MusicState *state, s32 voice)
{
    track->voice.sustainLevel = *track->script++;
    track->voice.mask |= 0x8000;
    if (track->flags & TRACK_OVERLAY) {
        sound_tracks[track->overlayVoice].voice.sustainLevel = track->voice.sustainLevel;
    }
}

/*
 * @routine main 80032F34 OrderSustainRate
 * WHAT IT DOES: Order B1: sets how the lasting level changes.
 * HOW: One byte. A second voice that sounds with this one gets the same.
 * Entry: the track, its player, its voice. Exit: the track's voice.
 */
void OrderSustainRate(Track *track, MusicState *state, s32 voice)
{
    track->voice.sustainRate = *track->script++;
    track->voice.mask |= VOICE_SUSTAIN;
    if (track->flags & TRACK_OVERLAY) {
        sound_tracks[track->overlayVoice].voice.sustainRate = track->voice.sustainRate;
    }
}

/*
 * @routine main 80032F98 OrderReleaseRate
 * WHAT IT DOES: Order B2: sets how fast the sound fades when the key is up.
 * HOW: One byte. A second voice that sounds with this one gets the same.
 * Entry: the track, its player, its voice. Exit: the track's voice.
 */
void OrderReleaseRate(Track *track, MusicState *state, s32 voice)
{
    track->voice.releaseRate = *track->script++;
    track->voice.mask |= VOICE_RELEASE;
    if (track->flags & TRACK_OVERLAY) {
        sound_tracks[track->overlayVoice].voice.releaseRate = track->voice.releaseRate;
    }
}

/*
 * @routine main 80032FFC OrderAttackMode
 * WHAT IT DOES: Order B7: sets the way the sound swells.
 * HOW: One byte. A second voice that sounds with this one gets the same.
 * Entry: the track, its player, its voice. Exit: the track's voice.
 */
void OrderAttackMode(Track *track, MusicState *state, s32 voice)
{
    track->voice.attackMode = *track->script++;
    track->voice.mask |= 0x100;
    if (track->flags & TRACK_OVERLAY) {
        sound_tracks[track->overlayVoice].voice.attackMode = track->voice.attackMode;
    }
}

/*
 * @routine main 80033060 OrderSustainMode
 * WHAT IT DOES: Order BB: sets the way the lasting level changes.
 * HOW: One byte. A second voice that sounds with this one gets the same.
 * Entry: the track, its player, its voice. Exit: the track's voice.
 */
void OrderSustainMode(Track *track, MusicState *state, s32 voice)
{
    track->voice.sustainMode = *track->script++;
    track->voice.mask |= 0x200;
    if (track->flags & TRACK_OVERLAY) {
        sound_tracks[track->overlayVoice].voice.sustainMode = track->voice.sustainMode;
    }
}

/*
 * @routine main 800330C4 OrderReleaseMode
 * WHAT IT DOES: Order BF: sets the way the sound fades.
 * HOW: One byte. A second voice that sounds with this one gets the same.
 * Entry: the track, its player, its voice. Exit: the track's voice.
 */
void OrderReleaseMode(Track *track, MusicState *state, s32 voice)
{
    track->voice.releaseMode = *track->script++;
    track->voice.mask |= 0x400;
    if (track->flags & TRACK_OVERLAY) {
        sound_tracks[track->overlayVoice].voice.releaseMode = track->voice.releaseMode;
    }
}

/*
 * @routine main 80033128 OrderAlternateOn
 * WHAT IT DOES: Order F8: gives the track a second voice that takes turns with the first.
 * HOW: One byte, how fast a note fades when the other voice begins the next. The second voice is the first
 *      one the player does not use; if none is left the track goes on with one.
 * Entry: the track, its player, its voice. Exit: the track and the player.
 */
void OrderAlternateOn(Track *track, MusicState *state, s32 voice)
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

/*
 * @routine main 800331CC OrderAlternateOff
 * WHAT IT DOES: Order F9: ends the taking of turns.
 * HOW: The second voice is free again and the release is the instrument's.
 * Entry: the track, its player, its voice. Exit: the track and the player.
 */
void OrderAlternateOff(Track *track, MusicState *state, s32 voice)
{
    state->alternateVoices &= ~(1 << track->alternateVoice);
    track->flags &= ~TRACK_ALTERNATE;
    track->voice.releaseRate = instrument_table[track->instrument].releaseRate;
    track->voice.mask |= VOICE_RELEASE;
}
