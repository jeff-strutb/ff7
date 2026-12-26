/* Long sounds that do not fit into the sound memory. Two buffers there play in turn, and an interrupt at
 * the start of the one has the other filled. A mono sound takes voice 16, a stereo sound 16 and 17. */
#include "ak_driver.h"

#define STREAM_VOICE 16
#define MONO_VOICES 0x10000
#define STEREO_VOICES 0x30000

/* A word of the stream's header: its size, its pitch and flags, and where it goes round. */
static u32 stream_word(s32 number)
{
    const u8 *from;

    from = ak_stream_data + number * 4;
    return from[0] | from[1] << 8 | from[2] << 16 | (u32)from[3] << 24;
}

/* Starts a streamed sound. */
void ak_StreamStart(SoundCommand *command)
{
    u32 flags;
    s32 loop;

    ak_effect_player->keyOff |= ak_stream_voices;
    psx_SpuSetTransferCallback(NULL);
    psx_SpuSetIRQ(0);
    psx_SpuSetIRQCallback(NULL);
    ak_stream_data = command->data[0];
    ak_stream_pan = command->args[1];
    ak_stream_volume = command->args[2] << 7;
    ak_stream_left = stream_word(0);
    if (ak_stream_left != 0) {
        flags = stream_word(1);
        ak_stream_flags = flags;
        loop = stream_word(2);
        ak_stream_data += 16;
        if (flags & STREAM_LOOPS) {
            ak_stream_loop_data = ak_stream_data + loop;
        } else {
            ak_stream_loop_data = NULL;
        }
        if (flags & STREAM_LOOPS) {
            ak_stream_loop_size = ak_stream_left - loop;
        } else {
            ak_stream_loop_size = 0;
        }
        if (flags & STREAM_STEREO) {
            ak_StreamVoicesStereo();
            psx_SpuSetTransferCallback(ak_StreamBeginStereo);
            ak_stream_voices = STEREO_VOICES;
        } else {
            ak_StreamVoiceMono();
            psx_SpuSetTransferCallback(ak_StreamBeginMono);
            ak_stream_voices = MONO_VOICES;
        }
        psx_SpuSetTransferStartAddr(STREAM_BUFFER);
        psx_SpuWrite(ak_stream_data, STREAM_BUFFER_SIZE * 2);
        if (ak_stream_left > STREAM_BUFFER_SIZE * 2) {
            ak_stream_left -= STREAM_BUFFER_SIZE * 2;
            ak_stream_data += STREAM_BUFFER_SIZE * 2;
        } else {
            ak_stream_left = 0;
        }
    }
    ak_effect_player->modulatedVoices &= ~ak_stream_voices;
    ak_effect_player->noiseVoices &= ~ak_stream_voices;
    ak_VoicesModulationWrite();
    ak_VoicesNoiseWrite();
    ak_EffectsMakeRoom(0, 1);
}

/* Sets up the voice of a mono stream. */
void ak_StreamVoiceMono(void)
{
    s32 pan;
    s32 volume;

    pan = ak_stream_pan;
    volume = ak_stream_volume;
    ak_loose_voice->mask = VOICE_ALL;
    ak_loose_voice->attackRate = 0;
    ak_loose_voice->startAddress = STREAM_BUFFER;
    ak_loose_voice->loopAddress = STREAM_BUFFER;
    ak_loose_voice->decayRate = 15;
    ak_loose_voice->sustainLevel = 15;
    ak_loose_voice->sustainRate = 127;
    ak_loose_voice->releaseRate = 6;
    ak_loose_voice->attackMode = 1;
    ak_loose_voice->sustainMode = 3;
    ak_loose_voice->releaseMode = 3;
    ak_loose_voice->volumeLeft = (pan ^ 0x7F) * volume >> 7;
    ak_loose_voice->pitch = ak_stream_flags >> 16;
    ak_loose_voice->volumeRight = volume * pan >> 7;
    ak_VoiceWrite(STREAM_VOICE, ak_loose_voice);
}

/* Sets up the two voices of a stereo stream. */
void ak_StreamVoicesStereo(void)
{
    ak_loose_voice->mask = VOICE_ALL;
    ak_loose_voice->volumeRight = 0;
    ak_loose_voice->attackRate = 0;
    ak_loose_voice->startAddress = STREAM_BUFFER;
    ak_loose_voice->loopAddress = STREAM_BUFFER_2;
    ak_loose_voice->decayRate = 15;
    ak_loose_voice->sustainLevel = 15;
    ak_loose_voice->sustainRate = 127;
    ak_loose_voice->releaseRate = 6;
    ak_loose_voice->attackMode = 1;
    ak_loose_voice->sustainMode = 3;
    ak_loose_voice->releaseMode = 3;
    ak_loose_voice->volumeLeft = ak_stream_volume >> 1;
    ak_loose_voice->pitch = ak_stream_flags >> 16;
    ak_VoiceWrite(STREAM_VOICE, ak_loose_voice);
    ak_loose_voice->mask = VOICE_ALL;
    ak_loose_voice->volumeLeft = 0;
    ak_loose_voice->startAddress = STREAM_BUFFER + STREAM_RIGHT;
    ak_loose_voice->loopAddress = STREAM_BUFFER_2 + STREAM_RIGHT;
    ak_loose_voice->volumeRight = ak_stream_volume >> 1;
    ak_VoiceWrite(STREAM_VOICE + 1, ak_loose_voice);
}

/* Lets a mono stream begin, once the first samples have arrived. */
void ak_StreamBeginMono(void)
{
    psx_SpuSetTransferCallback(NULL);
    if (ak_stream_left != 0) {
        psx_SpuSetIRQ(0);
        psx_SpuSetIRQAddr(STREAM_BUFFER_2);
        psx_SpuSetIRQCallback(ak_StreamFillFirstMono);
        psx_SpuSetIRQ(1);
    }
    psx_SpuSetKey(1, ak_stream_voices);
    ak_effect_player->keyOff &= ~ak_stream_voices;
}

/* Lets a stereo stream begin, once the first samples have arrived. */
void ak_StreamBeginStereo(void)
{
    psx_SpuSetTransferCallback(NULL);
    if (ak_stream_left != 0) {
        psx_SpuSetIRQ(0);
        psx_SpuSetIRQAddr(STREAM_BUFFER_2);
        psx_SpuSetIRQCallback(ak_StreamFillFirstStereo);
        psx_SpuSetIRQ(1);
    }
    psx_SpuSetKey(1, ak_stream_voices);
    ak_effect_player->keyOff &= ~ak_stream_voices;
}

/* Fills the first buffer of a mono stream while the other one plays. */
void ak_StreamFillFirstMono(void)
{
    if (ak_stream_left != 0) {
        psx_SpuSetTransferStartAddr(STREAM_BUFFER);
        psx_SpuWrite(ak_stream_data, STREAM_BUFFER_SIZE);
        psx_SpuSetIRQ(0);
        if (ak_stream_left > STREAM_BUFFER_SIZE) {
            psx_SpuSetIRQAddr(STREAM_BUFFER);
            psx_SpuSetIRQCallback(ak_StreamFillSecondMono);
            psx_SpuSetIRQ(1);
            ak_stream_left -= STREAM_BUFFER_SIZE;
            ak_stream_data += STREAM_BUFFER_SIZE;
        } else if (ak_stream_loop_data != NULL) {
            psx_SpuSetIRQAddr(STREAM_BUFFER);
            psx_SpuSetIRQCallback(ak_StreamFillSecondMono);
            psx_SpuSetIRQ(1);
            ak_stream_data = ak_stream_loop_data;
            ak_stream_left = ak_stream_loop_size;
        } else {
            ak_stream_left = 0;
            psx_SpuSetIRQAddr(STREAM_BUFFER);
            psx_SpuSetIRQCallback(ak_StreamStop);
            psx_SpuSetIRQ(1);
        }
    }
}

/* Fills the second buffer of a mono stream while the other one plays. */
void ak_StreamFillSecondMono(void)
{
    if (ak_stream_left != 0) {
        psx_SpuSetTransferStartAddr(STREAM_BUFFER_2);
        psx_SpuWrite(ak_stream_data, STREAM_BUFFER_SIZE);
        psx_SpuSetIRQ(0);
        if (ak_stream_left > STREAM_BUFFER_SIZE) {
            psx_SpuSetIRQAddr(STREAM_BUFFER_2);
            psx_SpuSetIRQCallback(ak_StreamFillFirstMono);
            psx_SpuSetIRQ(1);
            ak_stream_left -= STREAM_BUFFER_SIZE;
            ak_stream_data += STREAM_BUFFER_SIZE;
        } else if (ak_stream_loop_data != NULL) {
            psx_SpuSetIRQAddr(STREAM_BUFFER_2);
            psx_SpuSetIRQCallback(ak_StreamFillFirstMono);
            psx_SpuSetIRQ(1);
            ak_stream_data = ak_stream_loop_data;
            ak_stream_left = ak_stream_loop_size;
        } else {
            ak_stream_left = 0;
            psx_SpuSetIRQAddr(STREAM_BUFFER_2);
            psx_SpuSetIRQCallback(ak_StreamStop);
            psx_SpuSetIRQ(1);
        }
    }
}

/* Fills the first buffer of a stereo stream while the other one plays. */
void ak_StreamFillFirstStereo(void)
{
    if (ak_stream_left != 0) {
        psx_SpuSetTransferStartAddr(STREAM_BUFFER);
        psx_SpuWrite(ak_stream_data, STREAM_BUFFER_SIZE);
        psx_SpuSetIRQ(0);
        psx_SpuSetVoiceLoopStartAddr(STREAM_VOICE, STREAM_BUFFER);
        psx_SpuSetVoiceLoopStartAddr(STREAM_VOICE + 1, STREAM_BUFFER + STREAM_RIGHT);
        if (ak_stream_left > STREAM_BUFFER_SIZE) {
            psx_SpuSetIRQAddr(STREAM_BUFFER);
            psx_SpuSetIRQCallback(ak_StreamFillSecondStereo);
            ak_stream_left -= STREAM_BUFFER_SIZE;
            ak_stream_data += STREAM_BUFFER_SIZE;
        } else if (ak_stream_loop_data != NULL) {
            psx_SpuSetIRQAddr(STREAM_BUFFER);
            psx_SpuSetIRQCallback(ak_StreamFillSecondStereo);
            ak_stream_data = ak_stream_loop_data;
            ak_stream_left = ak_stream_loop_size;
        } else {
            ak_stream_left = 0;
            psx_SpuSetIRQAddr(STREAM_BUFFER);
            psx_SpuSetIRQCallback(ak_StreamStop);
        }
        psx_SpuSetIRQ(1);
    }
}

/* Fills the second buffer of a stereo stream while the other one plays. */
void ak_StreamFillSecondStereo(void)
{
    if (ak_stream_left != 0) {
        psx_SpuSetTransferStartAddr(STREAM_BUFFER_2);
        psx_SpuWrite(ak_stream_data, STREAM_BUFFER_SIZE);
        psx_SpuSetIRQ(0);
        psx_SpuSetVoiceLoopStartAddr(STREAM_VOICE, STREAM_BUFFER_2);
        psx_SpuSetVoiceLoopStartAddr(STREAM_VOICE + 1, STREAM_BUFFER_2 + STREAM_RIGHT);
        if (ak_stream_left > STREAM_BUFFER_SIZE) {
            psx_SpuSetIRQAddr(STREAM_BUFFER_2);
            psx_SpuSetIRQCallback(ak_StreamFillFirstStereo);
            ak_stream_left -= STREAM_BUFFER_SIZE;
            ak_stream_data += STREAM_BUFFER_SIZE;
        } else if (ak_stream_loop_data != NULL) {
            psx_SpuSetIRQAddr(STREAM_BUFFER_2);
            psx_SpuSetIRQCallback(ak_StreamFillFirstStereo);
            ak_stream_data = ak_stream_loop_data;
            ak_stream_left = ak_stream_loop_size;
        } else {
            ak_stream_left = 0;
            psx_SpuSetIRQAddr(STREAM_BUFFER_2);
            psx_SpuSetIRQCallback(ak_StreamStop);
        }
        psx_SpuSetIRQ(1);
    }
}
