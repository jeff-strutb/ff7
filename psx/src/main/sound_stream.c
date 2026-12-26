/* Long sounds that do not fit into the sound memory. Two buffers there play in turn, and an interrupt at
 * the start of the one has the other filled. A mono sound takes voice 16, a stereo sound 16 and 17. */
#include "sound_driver.h"

#define STREAM_VOICE 16
#define MONO_VOICES 0x10000
#define STEREO_VOICES 0x30000
#define BUFFER_WORDS (STREAM_BUFFER_SIZE / 4)

/*
 * @routine main 8002CFC0 StreamStart
 * WHAT IT DOES: Starts a streamed sound.
 * HOW: The sound begins with its size, its bits (1 stereo, 2 it starts over; the pitch in the upper half)
 *      and the place to start over from; the samples follow at 0x10. The voices are set up, both buffers
 *      are filled, and the keys go down when the samples have arrived.
 * Entry: the sound, the pan, the volume. Exit: stream_voices has the voices.
 */
void StreamStart(SoundCommand *command)
{
    u32 flags;
    s32 loop;

    effect_player->keyOff |= stream_voices;
    SpuSetTransferCallback(NULL);
    SpuSetIRQ(0);
    SpuSetIRQCallback(NULL);
    stream_data = (u32 *)command->args[0];
    stream_pan = command->args[1];
    stream_volume = command->args[2] << 7;
    stream_left = *stream_data;
    if (stream_left != 0) {
        stream_data++;
        flags = *stream_data;
        stream_data++;
        stream_flags = flags;
        loop = *stream_data;
        stream_data += 2;
        if (flags & STREAM_LOOPS) {
            stream_loop_data = (u32 *)((s32)stream_data + loop);
        } else {
            stream_loop_data = NULL;
        }
        if (flags & STREAM_LOOPS) {
            stream_loop_size = stream_left - loop;
        } else {
            stream_loop_size = 0;
        }
        if (flags & STREAM_STEREO) {
            StreamVoicesStereo();
            SpuSetTransferCallback(StreamBeginStereo);
            stream_voices = STEREO_VOICES;
        } else {
            StreamVoiceMono();
            SpuSetTransferCallback(StreamBeginMono);
            stream_voices = MONO_VOICES;
        }
        SpuSetTransferMode(0);
        SpuSetTransferStartAddr(STREAM_BUFFER);
        SpuWrite(stream_data, STREAM_BUFFER_SIZE * 2);
        if (stream_left > STREAM_BUFFER_SIZE * 2) {
            stream_left -= STREAM_BUFFER_SIZE * 2;
            stream_data += BUFFER_WORDS * 2;
        } else {
            stream_left = 0;
        }
    }
    effect_player->modulatedVoices &= ~stream_voices;
    effect_player->noiseVoices &= ~stream_voices;
    VoicesModulationWrite();
    VoicesNoiseWrite();
    EffectsMakeRoom(0, 1);
}

/*
 * @routine main 8002D1E4 StreamVoiceMono
 * WHAT IT DOES: Sets up the voice of a mono stream.
 * HOW: It plays round and round over the first buffer; the pan shares the volume between the sides.
 * Entry: stream_pan, stream_volume and stream_flags. Exit: voice 16.
 */
void StreamVoiceMono(void)
{
    s32 pan;
    s32 volume;

    pan = stream_pan;
    volume = stream_volume;
    loose_voice->mask = VOICE_ALL;
    loose_voice->attackRate = 0;
    loose_voice->startAddress = STREAM_BUFFER;
    loose_voice->loopAddress = STREAM_BUFFER;
    loose_voice->decayRate = 15;
    loose_voice->sustainLevel = 15;
    loose_voice->sustainRate = 127;
    loose_voice->releaseRate = 6;
    loose_voice->attackMode = 1;
    loose_voice->sustainMode = 3;
    loose_voice->releaseMode = 3;
    loose_voice->volumeLeft = (pan ^ 0x7F) * volume >> 7;
    loose_voice->pitch = stream_flags >> 16;
    loose_voice->volumeRight = volume * pan >> 7;
    VoiceWrite(STREAM_VOICE, loose_voice);
}

/*
 * @routine main 8002D2D4 StreamVoicesStereo
 * WHAT IT DOES: Sets up the two voices of a stereo stream.
 * HOW: Voice 16 is the left side and 17 the right; the right side's samples are the second half of each
 *      buffer. The pan is not used.
 * Entry: stream_volume and stream_flags. Exit: voices 16 and 17.
 */
void StreamVoicesStereo(void)
{
    loose_voice->mask = VOICE_ALL;
    loose_voice->volumeRight = 0;
    loose_voice->attackRate = 0;
    loose_voice->startAddress = STREAM_BUFFER;
    loose_voice->loopAddress = STREAM_BUFFER_2;
    loose_voice->decayRate = 15;
    loose_voice->sustainLevel = 15;
    loose_voice->sustainRate = 127;
    loose_voice->releaseRate = 6;
    loose_voice->attackMode = 1;
    loose_voice->sustainMode = 3;
    loose_voice->releaseMode = 3;
    loose_voice->volumeLeft = stream_volume >> 1;
    loose_voice->pitch = stream_flags >> 16;
    VoiceWrite(STREAM_VOICE, loose_voice);
    loose_voice->mask = VOICE_ALL;
    loose_voice->volumeLeft = 0;
    loose_voice->startAddress = STREAM_BUFFER + STREAM_RIGHT;
    loose_voice->loopAddress = STREAM_BUFFER_2 + STREAM_RIGHT;
    loose_voice->volumeRight = stream_volume >> 1;
    VoiceWrite(STREAM_VOICE + 1, loose_voice);
}

/*
 * @routine main 8002D410 StreamBeginMono
 * WHAT IT DOES: Lets a mono stream begin, once the first samples have arrived.
 * HOW: If there is more to come it asks for an interrupt at the second buffer. Then the keys go down.
 * Entry: called by the sound library. Exit: the stream plays.
 */
void StreamBeginMono(void)
{
    SpuSetTransferCallback(NULL);
    if (stream_left != 0) {
        SpuSetIRQ(0);
        SpuSetIRQAddr(STREAM_BUFFER_2);
        SpuSetIRQCallback(StreamFillFirstMono);
        SpuSetIRQ(1);
    }
    SpuSetKey(1, stream_voices);
    effect_player->keyOff &= ~stream_voices;
}

/*
 * @routine main 8002D4A0 StreamBeginStereo
 * WHAT IT DOES: Lets a stereo stream begin, once the first samples have arrived.
 * HOW: If there is more to come it asks for an interrupt at the second buffer. Then the keys go down.
 * Entry: called by the sound library. Exit: the stream plays.
 */
void StreamBeginStereo(void)
{
    SpuSetTransferCallback(NULL);
    if (stream_left != 0) {
        SpuSetIRQ(0);
        SpuSetIRQAddr(STREAM_BUFFER_2);
        SpuSetIRQCallback(StreamFillFirstStereo);
        SpuSetIRQ(1);
    }
    SpuSetKey(1, stream_voices);
    effect_player->keyOff &= ~stream_voices;
}

/*
 * @routine main 8002D530 StreamFillFirstMono
 * WHAT IT DOES: Fills the first buffer of a mono stream while the other one plays.
 * HOW: The next interrupt comes when this buffer begins to play. At the end of the sound it starts over,
 *      or the stream ends with that interrupt.
 * Entry: called by the interrupt. Exit: stream_data and stream_left say what is left.
 */
void StreamFillFirstMono(void)
{
    if (stream_left != 0) {
        SpuSetTransferStartAddr(STREAM_BUFFER);
        SpuWrite(stream_data, STREAM_BUFFER_SIZE);
        SpuSetIRQ(0);
        if (stream_left > STREAM_BUFFER_SIZE) {
            SpuSetIRQAddr(STREAM_BUFFER);
            SpuSetIRQCallback(StreamFillSecondMono);
            SpuSetIRQ(1);
            stream_left -= STREAM_BUFFER_SIZE;
            stream_data += BUFFER_WORDS;
        } else if (stream_loop_data != NULL) {
            SpuSetIRQAddr(STREAM_BUFFER);
            SpuSetIRQCallback(StreamFillSecondMono);
            SpuSetIRQ(1);
            stream_data = stream_loop_data;
            stream_left = stream_loop_size;
        } else {
            stream_left = 0;
            SpuSetIRQAddr(STREAM_BUFFER);
            SpuSetIRQCallback(StreamStop);
            SpuSetIRQ(1);
        }
    }
}

/*
 * @routine main 8002D668 StreamFillSecondMono
 * WHAT IT DOES: Fills the second buffer of a mono stream while the other one plays.
 * HOW: The next interrupt comes when this buffer begins to play. At the end of the sound it starts over,
 *      or the stream ends with that interrupt.
 * Entry: called by the interrupt. Exit: stream_data and stream_left say what is left.
 */
void StreamFillSecondMono(void)
{
    if (stream_left != 0) {
        SpuSetTransferStartAddr(STREAM_BUFFER_2);
        SpuWrite(stream_data, STREAM_BUFFER_SIZE);
        SpuSetIRQ(0);
        if (stream_left > STREAM_BUFFER_SIZE) {
            SpuSetIRQAddr(STREAM_BUFFER_2);
            SpuSetIRQCallback(StreamFillFirstMono);
            SpuSetIRQ(1);
            stream_left -= STREAM_BUFFER_SIZE;
            stream_data += BUFFER_WORDS;
        } else if (stream_loop_data != NULL) {
            SpuSetIRQAddr(STREAM_BUFFER_2);
            SpuSetIRQCallback(StreamFillFirstMono);
            SpuSetIRQ(1);
            stream_data = stream_loop_data;
            stream_left = stream_loop_size;
        } else {
            stream_left = 0;
            SpuSetIRQAddr(STREAM_BUFFER_2);
            SpuSetIRQCallback(StreamStop);
            SpuSetIRQ(1);
        }
    }
}

/*
 * @routine main 8002D7A0 StreamFillFirstStereo
 * WHAT IT DOES: Fills the first buffer of a stereo stream while the other one plays.
 * HOW: As for a mono stream. It also sends both voices to this buffer when they reach the end of theirs.
 * Entry: called by the interrupt. Exit: stream_data and stream_left say what is left.
 */
void StreamFillFirstStereo(void)
{
    if (stream_left != 0) {
        SpuSetTransferStartAddr(STREAM_BUFFER);
        SpuWrite(stream_data, STREAM_BUFFER_SIZE);
        SpuSetIRQ(0);
        SpuSetVoiceLoopStartAddr(STREAM_VOICE, STREAM_BUFFER);
        SpuSetVoiceLoopStartAddr(STREAM_VOICE + 1, STREAM_BUFFER + STREAM_RIGHT);
        if (stream_left > STREAM_BUFFER_SIZE) {
            SpuSetIRQAddr(STREAM_BUFFER);
            SpuSetIRQCallback(StreamFillSecondStereo);
            stream_left -= STREAM_BUFFER_SIZE;
            stream_data += BUFFER_WORDS;
        } else if (stream_loop_data != NULL) {
            SpuSetIRQAddr(STREAM_BUFFER);
            SpuSetIRQCallback(StreamFillSecondStereo);
            stream_data = stream_loop_data;
            stream_left = stream_loop_size;
        } else {
            stream_left = 0;
            SpuSetIRQAddr(STREAM_BUFFER);
            SpuSetIRQCallback(StreamStop);
        }
        SpuSetIRQ(1);
    }
}

/*
 * @routine main 8002D8E8 StreamFillSecondStereo
 * WHAT IT DOES: Fills the second buffer of a stereo stream while the other one plays.
 * HOW: As for a mono stream. It also sends both voices to this buffer when they reach the end of theirs.
 * Entry: called by the interrupt. Exit: stream_data and stream_left say what is left.
 */
void StreamFillSecondStereo(void)
{
    if (stream_left != 0) {
        SpuSetTransferStartAddr(STREAM_BUFFER_2);
        SpuWrite(stream_data, STREAM_BUFFER_SIZE);
        SpuSetIRQ(0);
        SpuSetVoiceLoopStartAddr(STREAM_VOICE, STREAM_BUFFER_2);
        SpuSetVoiceLoopStartAddr(STREAM_VOICE + 1, STREAM_BUFFER_2 + STREAM_RIGHT);
        if (stream_left > STREAM_BUFFER_SIZE) {
            SpuSetIRQAddr(STREAM_BUFFER_2);
            SpuSetIRQCallback(StreamFillFirstStereo);
            stream_left -= STREAM_BUFFER_SIZE;
            stream_data += BUFFER_WORDS;
        } else if (stream_loop_data != NULL) {
            SpuSetIRQAddr(STREAM_BUFFER_2);
            SpuSetIRQCallback(StreamFillFirstStereo);
            stream_data = stream_loop_data;
            stream_left = stream_loop_size;
        } else {
            stream_left = 0;
            SpuSetIRQAddr(STREAM_BUFFER_2);
            SpuSetIRQCallback(StreamStop);
        }
        SpuSetIRQ(1);
    }
}
