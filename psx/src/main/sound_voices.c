/* What moves in a track from tick to tick, and the way of a voice to the sound chip. Slides are worked out
 * at every tick; vibrato, tremolo and pan swing follow a wave. A change is only marked in the voice's
 * mask, so the chip is written to only when something has changed. */
#include "sound_driver.h"

#define ALTERNATE_SIDES 0xAAAAAA        /* the voices whose right side is upside down in surround sound */

/*
 * @routine main 8002E23C VoiceWrite
 * WHAT IT DOES: Writes a voice to the sound chip.
 * HOW: Only what its mask says has changed. It stops as soon as nothing is left.
 * Entry: the number of the voice, its state. Exit: the mask is 0.
 */
void VoiceWrite(s32 number, VoiceState *voice)
{
    if (voice->mask & VOICE_PITCH) {
        SpuSetVoicePitch(number, voice->pitch);
        voice->mask &= ~VOICE_PITCH;
        if (voice->mask == 0) {
            return;
        }
    }
    if (voice->mask & VOICE_VOLUME) {
        SpuSetVoiceVolume(number, voice->volumeLeft, voice->volumeRight);
        voice->mask &= ~VOICE_VOLUME;
        if (voice->mask == 0) {
            return;
        }
    }
    if (voice->mask & VOICE_START) {
        SpuSetVoiceStartAddr(number, voice->startAddress);
        voice->mask &= ~VOICE_START;
        if (voice->mask == 0) {
            return;
        }
    }
    if (voice->mask & VOICE_LOOP) {
        SpuSetVoiceLoopStartAddr(number, voice->loopAddress);
        voice->mask &= ~VOICE_LOOP;
        if (voice->mask == 0) {
            return;
        }
    }
    if (voice->mask & VOICE_SUSTAIN) {
        SpuSetVoiceSRAttr(number, voice->sustainRate, voice->sustainMode);
        voice->mask &= ~VOICE_SUSTAIN;
        if (voice->mask == 0) {
            return;
        }
    }
    if (voice->mask & VOICE_ATTACK) {
        SpuSetVoiceARAttr(number, voice->attackRate, voice->attackMode);
        voice->mask &= ~VOICE_ATTACK;
        if (voice->mask == 0) {
            return;
        }
    }
    if (voice->mask & VOICE_RELEASE) {
        SpuSetVoiceRRAttr(number, voice->releaseRate, voice->releaseMode);
        voice->mask &= ~VOICE_RELEASE;
        if (voice->mask == 0) {
            return;
        }
    }
    if (voice->mask & VOICE_DECAY) {
        SpuSetVoiceDR(number, voice->decayRate);
        SpuSetVoiceSL(number, voice->sustainLevel);
        voice->mask &= ~VOICE_DECAY;
    }
}

/*
 * @routine main 8002E428 DiscVolumeWrite
 * WHAT IT DOES: Sets how loud the disc's own sound is.
 * HOW: Both sides alike, without reverb.
 * Entry: disc_volume. Exit: the sound chip.
 */
void DiscVolumeWrite(void)
{
    sound_chip_attributes.mask = 0x1C0;
    sound_chip_attributes.cdReverb = 0;
    sound_chip_attributes.cdLeft = sound_chip_attributes.cdRight = disc_volume >> 16;
    SpuSetCommonAttr(&sound_chip_attributes);
}

/*
 * @routine main 8002E478 TrackSlideSong
 * WHAT IT DOES: Moves everything that slides in a track of the music on by one tick.
 * HOW: Volume, balance and pan mark the voice only when the part in use changes. Noise and pitch
 *      modulation end when their time runs out. When the depth of a wave slides, its present value is
 *      worked out anew. The pitch slide comes last.
 * Entry: the track, its player, the voice's bit. Exit: the track and the voice's mask.
 */
void TrackSlideSong(Track *track, MusicState *state, s32 voice)
{
    s32 change;
    s16 *wave;
    u32 depth;

    if (track->volumeTime) {
        track->volumeTime--;
        change = track->volume + track->volumeStep;
        if ((change & 0xFFE00000) != (track->volume & 0xFFE00000)) {
            track->voice.mask |= VOICE_VOLUME;
        }
        track->volume = change;
    }
    if (track->balanceTime) {
        track->balanceTime--;
        change = track->balance + track->balanceStep;
        if ((track->flags & TRACK_OVERLAY) && (change & 0xFF00) != (track->balance & 0xFF00)) {
            track->voice.mask |= VOICE_VOLUME;
        }
        track->balance = change;
    }
    if (track->panTime) {
        track->panTime--;
        change = track->pan + track->panStep;
        if ((change & 0xFF00) != (track->pan & 0xFF00)) {
            track->voice.mask |= VOICE_VOLUME;
        }
        track->pan = change;
    }
    if (track->vibratoDelay) {
        track->vibratoDelay--;
    }
    if (track->tremoloDelay) {
        track->tremoloDelay--;
    }
    if (track->noiseTime) {
        if (--track->noiseTime == 0) {
            state->noiseVoices ^= voice;
            music_player->updateFlags |= UPDATE_NOISE_CLOCK;
            VoicesNoiseWrite();
        }
    }
    if (track->pitchModulationTime) {
        if (--track->pitchModulationTime == 0) {
            state->modulatedVoices ^= voice;
            VoicesModulationWrite();
        }
    }
    if (track->vibratoDepthTime) {
        track->vibratoDepthTime--;
        track->vibratoDepth += track->vibratoDepthStep;
        depth = (track->vibratoDepth & 0x7F00) >> 8;
        track->vibratoAmplitude = (track->vibratoDepth & 0x8000 ? depth * track->notePitch
                                                                : depth * (track->notePitch * 15 >> 8)) >> 7;
        if (track->vibratoDelay == 0 && track->vibratoCounter != 1) {
            wave = track->vibratoWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += wave[2];
            }
            change = track->vibratoAmplitude * *wave >> 16;
            if (change != track->vibratoPitch) {
                track->vibratoPitch = change;
                track->voice.mask |= VOICE_PITCH;
                if (change >= 0) {
                    track->vibratoPitch = change * 2;
                }
            }
        }
    }
    if (track->tremoloDepthTime) {
        track->tremoloDepthTime--;
        track->tremoloDepth += track->tremoloDepthStep;
        if (track->tremoloDelay == 0 && track->tremoloCounter != 1) {
            wave = track->tremoloWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += wave[2];
            }
            change = (s32)(((track->volume >> 16) * track->instrumentVolume >> 7) *
                           (track->tremoloDepth >> 8) << 9) >> 16;
            change = change * *wave >> 15;
            if (change != track->tremoloVolume) {
                track->tremoloVolume = change;
                track->voice.mask |= VOICE_VOLUME;
            }
        }
    }
    if (track->panSwingDepthTime) {
        track->panSwingDepthTime--;
        track->panSwingDepth += track->panSwingDepthStep;
        if (track->panSwingCounter != 1) {
            wave = track->panSwingWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += wave[2];
            }
            change = (track->panSwingDepth >> 8) * *wave >> 15;
            if (change != track->panSwing) {
                track->panSwing = change;
                track->voice.mask |= VOICE_VOLUME;
            }
        }
    }
    if (track->pitchSlideTime) {
        track->pitchSlideTime--;
        change = track->pitchSlide + track->pitchSlideStep;
        if ((change & 0xFFFF0000) != (track->pitchSlide & 0xFFFF0000)) {
            track->voice.mask |= VOICE_PITCH;
        }
        track->pitchSlide = change;
    }
}

/*
 * @routine main 8002E954 TrackSlideEffect
 * WHAT IT DOES: Moves everything that slides in a track of an effect on by one tick.
 * HOW: As TrackSlideSong, without balance, pan and the delays of the waves.
 * Entry: the track, the voice's bit. Exit: the track and the voice's mask.
 */
void TrackSlideEffect(Track *track, s32 voice)
{
    s32 change;
    s16 *wave;
    u32 depth;

    if (track->volumeTime) {
        track->volumeTime--;
        change = track->volume + track->volumeStep;
        if ((change & 0xFFE00000) != (track->volume & 0xFFE00000)) {
            track->voice.mask |= VOICE_VOLUME;
        }
        track->volume = change;
    }
    if (track->noiseTime) {
        if (--track->noiseTime == 0) {
            effect_player->noiseVoices ^= voice;
            music_player->updateFlags |= UPDATE_NOISE_CLOCK;
            VoicesNoiseWrite();
        }
    }
    if (track->pitchModulationTime) {
        if (--track->pitchModulationTime == 0) {
            effect_player->modulatedVoices ^= voice;
            VoicesModulationWrite();
        }
    }
    if (track->vibratoDepthTime) {
        track->vibratoDepthTime--;
        track->vibratoDepth += track->vibratoDepthStep;
        depth = (track->vibratoDepth & 0x7F00) >> 8;
        track->vibratoAmplitude = (track->vibratoDepth & 0x8000 ? depth * track->notePitch
                                                                : depth * (track->notePitch * 15 >> 8)) >> 7;
        if (track->vibratoCounter != 1) {
            wave = track->vibratoWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += wave[2];
            }
            change = track->vibratoAmplitude * *wave >> 16;
            if (change != track->vibratoPitch) {
                track->vibratoPitch = change;
                track->voice.mask |= VOICE_PITCH;
                if (change >= 0) {
                    track->vibratoPitch = change * 2;
                }
            }
        }
    }
    if (track->tremoloDepthTime) {
        track->tremoloDepthTime--;
        track->tremoloDepth += track->tremoloDepthStep;
        if (track->tremoloCounter != 1) {
            wave = track->tremoloWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += wave[2];
            }
            change = (s32)(((track->volume >> 16) * track->instrumentVolume >> 7) *
                           (track->tremoloDepth >> 8) << 9) >> 16;
            change = change * *wave >> 15;
            if (change != track->tremoloVolume) {
                track->tremoloVolume = change;
                track->voice.mask |= VOICE_VOLUME;
            }
        }
    }
    if (track->panSwingDepthTime) {
        track->panSwingDepthTime--;
        track->panSwingDepth += track->panSwingDepthStep;
        if (track->panSwingCounter != 1) {
            wave = track->panSwingWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += wave[2];
            }
            change = (track->panSwingDepth >> 8) * *wave >> 15;
            if (change != track->panSwing) {
                track->panSwing = change;
                track->voice.mask |= VOICE_VOLUME;
            }
        }
    }
    if (track->pitchSlideTime) {
        track->pitchSlideTime--;
        change = track->pitchSlide + track->pitchSlideStep;
        if ((change & 0xFFFF0000) != (track->pitchSlide & 0xFFFF0000)) {
            track->voice.mask |= VOICE_PITCH;
        }
        track->pitchSlide = change;
    }
}

/*
 * @routine main 8002ED34 VoiceWorkOutSong
 * WHAT IT DOES: Works out the volume and the pitch of a voice of the music.
 * HOW: The three waves go on first. The volume is the script's, the instrument's, the tremolo's, the
 *      music's and, while a song fades out, the voice's own. The pan shares it between the sides; in
 *      surround sound one side is turned upside down. The pitch is the note's with vibrato and slide,
 *      changed by the game's own shift. The voice before may give the volume or the pitch instead.
 * Entry: the track, the voice's bit and its number. Exit: the track's voice.
 */
void VoiceWorkOutSong(Track *track, s32 voice, u16 number)
{
    s32 sound;
    s32 value;
    s32 change;
    s32 pitch;

    sound = (track->volume >> 16) * track->instrumentVolume >> 7;
    if ((track->flags & TRACK_VIBRATO) && track->vibratoDelay == 0) {
        if (--track->vibratoCounter == 0) {
            track->vibratoCounter = track->vibratoRate;
            if (track->vibratoWave[0] == 0 && track->vibratoWave[1] == 0) {
                track->vibratoWave += track->vibratoWave[2];
            }
            value = *track->vibratoWave++;
            change = track->vibratoAmplitude * value >> 16;
            if (change != track->vibratoPitch) {
                track->vibratoPitch = change;
                track->voice.mask |= VOICE_PITCH;
                if (change >= 0) {
                    track->vibratoPitch = change * 2;
                }
            }
        }
    }
    if ((track->flags & TRACK_TREMOLO) && track->tremoloDelay == 0) {
        if (--track->tremoloCounter == 0) {
            track->tremoloCounter = track->tremoloRate;
            if (track->tremoloWave[0] == 0 && track->tremoloWave[1] == 0) {
                track->tremoloWave += track->tremoloWave[2];
            }
            change = sound * (track->tremoloDepth >> 8) << 9 >> 16;
            change = change * *track->tremoloWave++ >> 15;
            if (change != track->tremoloVolume) {
                track->tremoloVolume = change;
                track->voice.mask |= VOICE_VOLUME;
            }
        }
    }
    if (track->flags & TRACK_PAN_SWING) {
        if (--track->panSwingCounter == 0) {
            track->panSwingCounter = track->panSwingRate;
            if (track->panSwingWave[0] == 0 && track->panSwingWave[1] == 0) {
                track->panSwingWave += track->panSwingWave[2];
            }
            change = (track->panSwingDepth >> 8) * *track->panSwingWave++ >> 15;
            if (change != track->panSwing) {
                track->panSwing = change;
                track->voice.mask |= VOICE_VOLUME;
            }
        }
    }
    if (track->flags & TRACK_VOLUME_FROM_LAST) {
        sound = (s16)(track[-1].voice.pitch << 1) * track->instrumentVolume >> 7;
        track->voice.mask |= VOICE_VOLUME;
    }
    if (track->voice.mask & VOICE_VOLUME) {
        sound += track->tremoloVolume;
        sound = sound * (s32)((u32)music_volume >> 16 & 0x7F) >> 7;
        if (voice_fades[0].time) {
            sound = sound * (voice_fades[number].level >> 16) >> 7;
        }
        change = ((track->pan >> 8) + track->panSwing) & 0xFF;
        switch (music_player->outputMode) {
        case OUTPUT_STEREO:
            track->voice.volumeLeft = sound * pan_left[change] >> 15;
            track->voice.volumeRight = sound * pan_right[change] >> 15;
            break;
        case OUTPUT_SURROUND:
            track->voice.volumeLeft = sound * pan_left[change] >> 15;
            track->voice.volumeRight = sound * pan_right[change] >> 15;
            if (voice & ALTERNATE_SIDES) {
                track->voice.volumeRight = ~track->voice.volumeRight;
            } else {
                track->voice.volumeLeft = ~track->voice.volumeLeft;
            }
            break;
        default:
            track->voice.volumeLeft = track->voice.volumeRight = sound * pan_left[PAN_MIDDLE] >> 15;
            break;
        }
    }
    if (track->flags & TRACK_PITCH_FROM_LAST) {
        change = (u8)(music_pitch_change >> 16);
        pitch = track[-1].voice.pitch + track->vibratoPitch + (track->pitchSlide >> 16);
        if (change) {
            if (change < 128) {
                pitch += pitch * change >> 7;
            } else {
                pitch = pitch * change >> 8;
            }
        }
        track->voice.pitch = pitch & 0x3FFF;
        track->voice.mask |= VOICE_PITCH;
    } else if (track->voice.mask & VOICE_PITCH) {
        change = (u8)(music_pitch_change >> 16);
        pitch = track->vibratoPitch + track->notePitch + (track->pitchSlide >> 16);
        if (change) {
            if (change < 128) {
                pitch += pitch * change >> 7;
            } else {
                pitch = pitch * change >> 8;
            }
        }
        track->voice.pitch = pitch & 0x3FFF;
    }
}
