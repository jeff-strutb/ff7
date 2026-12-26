/* The start and the end of the sound driver: the samples of the instruments, the scripts of the effects,
 * and the first values of everything. The original has the samples sent to the sound memory while it
 * waits, and a timer of the machine call the driver; here they are copied, and sound.c keeps the time. */
#include "ak_player.h"
#include <string.h>

#define FIRST_VOLUME 0x7F0000
#define EFFECT_TEMPO 0x66A80000
#define COMMON_ALL 0x3FCF               /* every value of the library's common record */
#define SILENT_BLOCK 0x76FE0            /* the last bytes before the streams' buffers */
#define INSTRUMENT_BYTES 64
#define SECOND_INSTRUMENTS 53           /* the second set's instruments take the place of these and after */

/* Gives everything in the driver its first value: full volume, stereo, no song, no effect. */
void ak_SoundStateReset(void)
{
    u16 i;
    VoiceFade *fade;
    Track *track;

    ak_music_player->outputMode = OUTPUT_STEREO;
    ak_music_volume = FIRST_VOLUME;
    ak_disc_volume = 0x7FFF0000;
    ak_kept_music[1].songId = 0;
    ak_kept_music[0].songId = 0;
    ak_music_player[1].songId = 0;
    ak_music_player->songId = 0;
    ak_kept_music[1].active = 0;
    ak_kept_music[0].active = 0;
    ak_effect_player->active = 0;
    ak_music_player[1].active = 0;
    ak_music_player->active = 0;
    ak_second_music_voices = 0;
    ak_stream_voices = 0;
    ak_effect_player->paused = 0;
    ak_music_player->paused = 0;
    ak_disc_volume_time = 0;
    ak_music_volume_time = 0;
    ak_music_pitch_time = 0;
    ak_music_pitch_change = 0;
    ak_music_tempo_time = 0;
    ak_music_tempo_change = 0;
    ak_effect_player->modulatedVoices = 0;
    ak_music_player->modulatedVoices = 0;
    ak_effect_player->reverbVoices = 0;
    ak_music_player->reverbVoices = 0;
    ak_effect_player->noiseVoices = 0;
    ak_music_player->noiseVoices = 0;
    ak_sound_queue[0].number = 0;
    ak_music_player->ticksInBeat = 0;
    ak_music_player->beat = 0;
    ak_music_player->beatsInMeasure = 0;
    ak_music_player->measure = 0;
    ak_music_player->reverbDepthTime = 0;
    ak_music_player->reverbDepth = 0;
    ak_music_player->reverbType = 0;
    ak_sound_chip_attributes.mask = COMMON_ALL;
    ak_sound_chip_attributes.volumeRight = 0x3FFF;
    ak_sound_chip_attributes.volumeLeft = 0x3FFF;
    ak_sound_chip_attributes.volumeModeLeft = 0;
    ak_sound_chip_attributes.volumeModeRight = 0;
    ak_sound_chip_attributes.cdRight = 0x7FFF;
    ak_sound_chip_attributes.cdLeft = 0x7FFF;
    ak_sound_chip_attributes.cdReverb = 0;
    ak_sound_chip_attributes.cdMix = 1;
    ak_sound_chip_attributes.extRight = 0;
    ak_sound_chip_attributes.extLeft = 0;
    ak_sound_chip_attributes.extReverb = 0;
    ak_sound_chip_attributes.extMix = 0;
    psx_SpuSetCommonAttr(&ak_sound_chip_attributes);
    ak_reverb_amount = 0;
    ak_sound_queue_locked = 0;
    ak_sound_queue_count = 0;
    ak_muted_voices = 0;
    ak_second_music_voices = 0;
    ak_sound_driver_flags = 0;
    ak_reverb_balance = PAN_MIDDLE;
    fade = ak_voice_fades;
    track = ak_sound_tracks;
    i = 0;
    do {
        fade->time = 0;
        fade->step = 0;
        track->tickCount = 0;
        track->flags = 0;
        track->voice.voice = i;
        track->kind = 0;
        psx_SpuSetVoiceVolumeAttr(i, 0, 0, 0, 0);
        fade->level = FIRST_VOLUME;
        i++;
        track++;
        fade++;
    } while (i < VOICES);
    i = FIRST_EFFECT_VOICE;
    track = ak_effect_tracks;
    do {
        track->pitchShiftTime = 0;
        track->pitchShift = 0;
        track->balanceTime = 0;
        track->tickCount = 0;
        track->flags = 0;
        track->alternateVoice = i;
        track->voice.voice = i;
        track->kind = KIND_EFFECT;
        track->balance = 0x7F00;
        i++;
        track++;
    } while (i < VOICES);
    ak_effect_player->tempoCounter = 1;
    ak_effect_player->keyOff = 0;
    ak_effect_player->playing = 0;
    ak_effect_player->keyOn = 0;
    ak_music_player->keyOff = 0;
    ak_music_player->playing = 0;
    ak_music_player->keyOn = 0;
    ak_effect_player->tempo = EFFECT_TEMPO;
}

static u32 word(const u8 *from)
{
    return from[0] | from[1] << 8 | from[2] << 16 | (u32)from[3] << 24;
}

/* Takes over count instruments of a file, whose records are as this one's but for their byte order. */
static void read_instruments(Instrument *to, const u8 *from, s32 count)
{
    s32 i;

    for (; count > 0; count--, to++, from += INSTRUMENT_BYTES) {
        to->start = word(from);
        to->loop = word(from + 4);
        memcpy(&to->attackRate, from + 8, 8);
        for (i = 0; i < 12; i++) {
            to->pitches[i] = word(from + 16 + i * 4);
        }
    }
}

/* A file of samples begins with its place in the sound memory and its size. */
static void read_samples(const u8 *samples)
{
    psx_SpuSetTransferCallback(NULL);
    psx_SpuSetTransferStartAddr(word(samples));
    psx_SpuWrite(samples + 16, word(samples + 4));
}

/* Loads the samples of the instruments and the table that describes them. */
void ak_InstrumentsLoad(const u8 *samples, const u8 *instruments)
{
    read_samples(samples);
    read_instruments(ak_instrument_table, instruments, INSTRUMENTS);
}

/* Loads another set of samples for the instruments from the 53rd on. */
void ak_InstrumentsLoadMore(const u8 *samples, const u8 *instruments)
{
    read_samples(samples);
    read_instruments(&ak_instrument_table[SECOND_INSTRUMENTS], instruments, INSTRUMENTS - SECOND_INSTRUMENTS);
}

/* Starts the sound driver. */
void ak_SoundDriverStart(const u8 *samples, const u8 *instruments)
{
    ak_InstrumentsLoad(samples, instruments);
    psx_SpuSetTransferStartAddr(SILENT_BLOCK);
    psx_SpuWrite(ak_silent_samples, 32);
    ak_SoundStateReset();
}

/* Takes over the file with the scripts of all sound effects. */
void ak_EffectScriptsLoad(const u8 *effects)
{
    s32 i;

    for (i = 0; i < 0x800; i++) {
        ak_effect_offsets[i] = effects[i * 2] | effects[i * 2 + 1] << 8;
    }
    memcpy(ak_effect_scripts, effects + 0x1000, EFFECT_FILE_BYTES - 0x1000);
}

/* Stops the sound driver. */
void ak_SoundDriverStop(void)
{
    psx_SpuSetTransferCallback(NULL);
    psx_SpuSetIRQ(0);
    psx_SpuSetIRQCallback(NULL);
    psx_SpuSetKey(0, ALL_VOICES);
}
