/* The start and the end of the sound driver: the way samples get into the sound memory, the first values
 * of everything, and the timer that keeps the driver running. */
#include "sound_driver.h"

#define FIRST_VOLUME 0x7F0000
#define EFFECT_TEMPO 0x66A80000
#define COMMON_ALL 0x3FCF               /* every value of the library's common record */
#define COUNTER_EVENT 0xF2000002        /* the third counter */
#define EVENT_REACHED 2
#define EVENT_CALLS 0x1000
#define TICK_LENGTH 17361
#define SILENT_BLOCK 0x76FE0            /* the last bytes before the streams' buffers */
#define INSTRUMENT_WORDS 2048
#define SECOND_INSTRUMENT_WORDS 1200
#define EFFECT_FILE_WORDS 0x3200

extern u8 silent_samples[];
extern s32 driver_timer_event;
extern volatile u16 samples_under_way;
extern s32 instrument_table[];
extern s32 instrument_table_second[];
extern u8 sound_memory_table[];
extern u8 effect_file[];

s32 OpenEvent(u32 source, s32 kind, s32 mode, s32 (*routine)(void));
s32 CloseEvent(s32 event);
s32 EnableEvent(s32 event);
s32 DisableEvent(s32 event);
void UnDeliverEvent(u32 source, s32 kind);
s32 SetRCnt(u32 counter, s32 target, s32 mode);
s32 StartRCnt(u32 counter);
s32 StopRCnt(u32 counter);

/*
 * @routine main 800293D0 SamplesArrived
 * WHAT IT DOES: Notes that the samples have arrived in the sound memory.
 * HOW: The sound library calls it when a transfer ends.
 * Entry: nothing. Exit: samples_under_way is 0.
 */
void SamplesArrived(void)
{
    SpuSetTransferCallback(NULL);
    samples_under_way = 0;
}

/*
 * @routine main 800293F4 SamplesUnderWay
 * WHAT IT DOES: Notes that samples are on their way.
 * HOW: Asks for SamplesArrived to be called at the end.
 * Entry: nothing. Exit: samples_under_way is 1.
 */
void SamplesUnderWay(void)
{
    samples_under_way = 1;
    SpuSetTransferCallback(SamplesArrived);
}

/*
 * @routine main 80029424 SamplesSend
 * WHAT IT DOES: Sends samples to the sound memory.
 * HOW: The place there has been set before; SamplesWait waits for the end.
 * Entry: the data and its size. Exit: the transfer runs.
 */
void SamplesSend(void *data, u32 size)
{
    SamplesUnderWay();
    SpuWrite(data, size);
}

/*
 * @routine main 80029464 SamplesReadBack
 * WHAT IT DOES: Reads samples back from the sound memory. Nothing is known to call it.
 * HOW: As SamplesSend, the other way.
 * Entry: where the data goes and its size. Exit: the transfer runs.
 */
void SamplesReadBack(void *data, u32 size)
{
    SamplesUnderWay();
    SpuRead(data, size);
}

/*
 * @routine main 800294A4 SamplesWait
 * WHAT IT DOES: Waits until the samples have arrived.
 * HOW: Looks at samples_under_way until it is 0.
 * Entry: nothing. Exit: nothing.
 */
void SamplesWait(void)
{
    while (samples_under_way != 0) {
    }
}

/*
 * @routine main 800294BC SoundStateReset
 * WHAT IT DOES: Gives everything in the driver its first value: full volume, stereo, no song, no effect.
 * HOW: The players first, then the library's common record, then the 24 voices and the 8 effect tracks.
 * Entry: nothing. Exit: the driver's records; the sound chip's volume.
 */
void SoundStateReset(void)
{
    u16 i;
    VoiceFade *fade;
    Track *track;

    music_player->outputMode = OUTPUT_STEREO;
    music_volume = FIRST_VOLUME;
    disc_volume = 0x7FFF0000;
    kept_music[1].songId = 0;
    kept_music[0].songId = 0;
    music_player[1].songId = 0;
    music_player->songId = 0;
    kept_music[1].active = 0;
    kept_music[0].active = 0;
    effect_player->active = 0;
    music_player[1].active = 0;
    music_player->active = 0;
    second_music_voices = 0;
    stream_voices = 0;
    effect_player->paused = 0;
    music_player->paused = 0;
    disc_volume_time = 0;
    music_volume_time = 0;
    music_pitch_time = 0;
    music_pitch_change = 0;
    music_tempo_time = 0;
    music_tempo_change = 0;
    effect_player->modulatedVoices = 0;
    music_player->modulatedVoices = 0;
    effect_player->reverbVoices = 0;
    music_player->reverbVoices = 0;
    effect_player->noiseVoices = 0;
    music_player->noiseVoices = 0;
    sound_queue[0].number = 0;
    music_player->ticksInBeat = 0;
    music_player->beat = 0;
    music_player->beatsInMeasure = 0;
    music_player->measure = 0;
    music_player->reverbDepthTime = 0;
    music_player->reverbDepth = 0;
    music_player->reverbType = 0;
    sound_chip_attributes.mask = COMMON_ALL;
    sound_chip_attributes.volumeRight = 0x3FFF;
    sound_chip_attributes.volumeLeft = 0x3FFF;
    sound_chip_attributes.volumeModeLeft = 0;
    sound_chip_attributes.volumeModeRight = 0;
    sound_chip_attributes.cdRight = 0x7FFF;
    sound_chip_attributes.cdLeft = 0x7FFF;
    sound_chip_attributes.cdReverb = 0;
    sound_chip_attributes.cdMix = 1;
    sound_chip_attributes.extRight = 0;
    sound_chip_attributes.extLeft = 0;
    sound_chip_attributes.extReverb = 0;
    sound_chip_attributes.extMix = 0;
    SpuSetCommonAttr(&sound_chip_attributes);
    reverb_amount = 0;
    driver_last_frame = 0;
    sound_queue_locked = 0;
    sound_queue_count = 0;
    muted_voices = 0;
    second_music_voices = 0;
    sound_driver_flags = 0;
    reverb_balance = PAN_MIDDLE;
    fade = voice_fades;
    track = sound_tracks;
    i = 0;
    do {
        fade->time = 0;
        fade->step = 0;
        track->tickCount = 0;
        track->flags = 0;
        track->voice.voice = i;
        track->kind = 0;
        SpuSetVoiceVolumeAttr(i, 0, 0, 0, 0);
        fade->level = FIRST_VOLUME;
        i++;
        track++;
        fade++;
    } while (i < VOICES);
    i = FIRST_EFFECT_VOICE;
    track = effect_tracks;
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
    effect_player->tempoCounter = 1;
    effect_player->keyOff = 0;
    effect_player->playing = 0;
    effect_player->keyOn = 0;
    music_player->keyOff = 0;
    music_player->playing = 0;
    music_player->keyOn = 0;
    effect_player->tempo = EFFECT_TEMPO;
}

/*
 * @routine main 800297A4 InstrumentsLoad
 * WHAT IT DOES: Loads the samples of the instruments and the table that describes them.
 * HOW: The samples' file begins with their place in the sound memory and their size; they follow at
 *      0x10. The table is 128 instruments of 64 bytes.
 * Entry: the samples' file, the table. Exit: the sound memory and instrument_table.
 */
void InstrumentsLoad(s32 *samples, s32 *instruments)
{
    s32 count;
    s32 *to;

    SpuSetTransferStartAddr(*samples++);
    count = *samples;
    samples += 3;
    SamplesSend(samples, count);
    to = instrument_table;
    count = INSTRUMENT_WORDS;
    while (count != 0) {
        count--;
        *to++ = *instruments++;
    }
    SamplesWait();
}

/*
 * @routine main 80029818 InstrumentsLoadMore
 * WHAT IT DOES: Loads another set of samples for the instruments from the 53rd on.
 * HOW: As InstrumentsLoad, with a table of 75 instruments.
 * Entry: the samples' file, the table. Exit: the sound memory and instrument_table_second.
 */
void InstrumentsLoadMore(s32 *samples, s32 *instruments)
{
    s32 count;
    s32 *to;

    SpuSetTransferStartAddr(*samples++);
    count = *samples;
    samples += 3;
    SamplesSend(samples, count);
    to = instrument_table_second;
    count = SECOND_INSTRUMENT_WORDS;
    while (count != 0) {
        count--;
        *to++ = *instruments++;
    }
    SamplesWait();
}

/*
 * @routine main 8002988C SoundDriverStart
 * WHAT IT DOES: Starts the sound driver.
 * HOW: Keeps the streams' buffers free in the sound memory, loads the instruments, sets the first values
 *      and lets the third counter call SoundDriverTimer again and again. Each step is tried until it works.
 * Entry: the samples' file, the table of instruments. Exit: the driver runs.
 */
void SoundDriverStart(s32 *samples, s32 *instruments)
{
    effect_offsets = (u16 *)effect_file;
    effect_scripts = effect_file + 0x1000;
    SpuInitMalloc(4, sound_memory_table);
    SpuMalloc(STREAM_BUFFER, 0x2000);
    SpuSetTransferMode(0);
    InstrumentsLoad(samples, instruments);
    SpuSetTransferStartAddr(SILENT_BLOCK);
    SamplesSend(silent_samples, 32);
    SamplesWait();
    SoundStateReset();
    do {
        driver_timer_event = OpenEvent(COUNTER_EVENT, EVENT_REACHED, EVENT_CALLS, SoundDriverTimer);
    } while (driver_timer_event == -1);
    while (EnableEvent(driver_timer_event) == 0) {
    }
    while (SetRCnt(COUNTER_EVENT, TICK_LENGTH, 0x1000) == 0) {
    }
    while (StartRCnt(COUNTER_EVENT) == 0) {
    }
}

/*
 * @routine main 80029998 EffectScriptsLoad
 * WHAT IT DOES: Takes over the file with the scripts of all sound effects.
 * HOW: A plain copy of 0xC800 bytes.
 * Entry: the file. Exit: the table at effect_offsets and the scripts behind it.
 */
void EffectScriptsLoad(s32 *effects)
{
    s32 *to;
    u16 count;

    to = (s32 *)effect_offsets;
    count = EFFECT_FILE_WORDS;
    do {
        count += 0xFFFF;
        *to++ = *effects++;
    } while (count != 0);
}

/*
 * @routine main 800299C8 SoundDriverStop
 * WHAT IT DOES: Stops the sound driver.
 * HOW: Undoes the steps of SoundDriverStart and lets all keys go.
 * Entry: nothing. Exit: the sound chip is silent.
 */
void SoundDriverStop(void)
{
    while (StopRCnt(COUNTER_EVENT) == 0) {
    }
    UnDeliverEvent(COUNTER_EVENT, EVENT_REACHED);
    while (DisableEvent(driver_timer_event) == 0) {
    }
    while (CloseEvent(driver_timer_event) == 0) {
    }
    SpuSetTransferCallback(NULL);
    SpuSetIRQ(0);
    SpuSetIRQCallback(NULL);
    SpuSetKey(0, ALL_VOICES);
}
