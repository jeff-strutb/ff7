/* spulib.h: the calls of the PlayStation's sound library that the game's driver makes, onto the chip
 * of spu.h. Each does to the chip's registers what the library did, down to the bits it leaves out. */
#ifndef FF7_SPULIB_H
#define FF7_SPULIB_H
#include <stdint.h>

typedef struct {
    uint32_t mask;
    int32_t mode;
    int16_t depthLeft;
    int16_t depthRight;
    int32_t delay;
    int32_t feedback;
} SpuReverbAttr;

typedef struct {
    uint32_t mask;
    int16_t volumeLeft;
    int16_t volumeRight;
    int16_t volumeModeLeft;
    int16_t volumeModeRight;
    int16_t volumeNowLeft;
    int16_t volumeNowRight;
    int16_t cdLeft;
    int16_t cdRight;
    int32_t cdReverb;
    int32_t cdMix;
    int16_t extLeft;
    int16_t extRight;
    int32_t extReverb;
    int32_t extMix;
} SpuCommonAttr;

/* the library's first values; reverbs: its table of reverb types, as REVERB.TAB has it, or 0 */
void psx_SpuInit(const uint8_t *reverbs);
/* Runs once a sample: what the library's hardware does a while after a call. */
void psx_SpuLater(void);

void psx_SpuWrite(const void *data, uint32_t size);
void psx_SpuSetTransferStartAddr(uint32_t address);
void psx_SpuSetTransferCallback(void (*routine)(void));
void psx_SpuSetIRQ(int32_t on);
void psx_SpuSetIRQAddr(uint32_t address);
void psx_SpuSetIRQCallback(void (*routine)(void));
void psx_SpuSetReverb(int32_t on);
int32_t psx_SpuSetReverbModeParam(const SpuReverbAttr *attr);
void psx_SpuGetReverbModeParam(SpuReverbAttr *attr);
void psx_SpuSetReverbDepth(const SpuReverbAttr *attr);
void psx_SpuSetReverbVoice(int32_t on, uint32_t voices);
void psx_SpuSetCommonAttr(const SpuCommonAttr *attr);
void psx_SpuSetKey(int32_t on, uint32_t voices);
int32_t psx_SpuGetKeyStatus(uint32_t voice);
void psx_SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
void psx_SpuSetVoiceVolumeAttr(int32_t voice, int16_t left, int16_t right, int16_t modeLeft, int16_t modeRight);
void psx_SpuSetVoicePitch(int32_t voice, uint16_t pitch);
void psx_SpuSetVoiceStartAddr(int32_t voice, uint32_t address);
void psx_SpuSetVoiceLoopStartAddr(int32_t voice, uint32_t address);
void psx_SpuSetVoiceDR(int32_t voice, uint16_t rate);
void psx_SpuSetVoiceSL(int32_t voice, uint16_t level);
void psx_SpuSetVoiceARAttr(int32_t voice, uint16_t rate, int32_t mode);
void psx_SpuSetVoiceSRAttr(int32_t voice, uint16_t rate, int32_t mode);
void psx_SpuSetVoiceRRAttr(int32_t voice, uint16_t rate, int32_t mode);
void psx_SpuSetNoiseClock(int32_t clock);
void psx_SpuSetNoiseVoice(int32_t on, uint32_t voices);
void psx_SpuSetPitchLFOVoice(int32_t on, uint32_t voices);
#endif
