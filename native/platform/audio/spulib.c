/* spulib.c: see spulib.h. */
#include "spulib.h"
#include "spu.h"
#include "../os/quick_io.h"
#include <string.h>

#define ALL 0xFFFFFFu
#define REVERB_TYPES 10
#define TYPES_AT 80                     /* behind the starts of the work areas and ten words that are not needed */
#define TYPE_BYTES 68                   /* a mask, then the 32 registers */
#define MEMORY_TAKEN 0x78010            /* the driver has the memory below this for its samples */
#define CLEAR_WORK_AREA 0x100

/* On the original a tick's keys go up a little after others have gone down: the driver works through its
 * tracks in between. A sample is 768 of the processor's steps. */
#define KEY_UP_LATER 6
#define TRANSFER_LATER 16

static const uint8_t *s_reverbs;
static struct {
    uint32_t keys;                      /* the voices whose key is down, as the library remembers it */
    uint32_t keys_up;
    int keys_up_in;
    uint32_t transfer_at;
    int transfer_in;
    void (*transferred)(void);
    void (*irq)(void);
    SpuReverbAttr reverb;
} s;

void psx_SpuInit(const uint8_t *reverbs)
{
    int i;
    s_reverbs = reverbs;
    memset(&s, 0, sizeof s);
    spu_reset();
    spu.control = 0xC000;
    for (i = 0; i < SPU_VOICES; i++) {
        spu.voice[i].pitch = 0x3FFF;
        spu.voice[i].start = 0x200 * 8;
    }
    spu_reverb_area(SPU_MEMORY - 16);
}

void psx_SpuLater(void)
{
    if (s.keys_up_in && --s.keys_up_in == 0) {
        spu_key_off(s.keys_up);
        s.keys_up = 0;
    }
    if (s.transfer_in && --s.transfer_in == 0 && s.transferred)
        s.transferred();
}

/* ---- the sound memory ---- */
void psx_SpuSetTransferStartAddr(uint32_t address) { s.transfer_at = address & (SPU_MEMORY - 1) & ~7u; }
void psx_SpuSetTransferCallback(void (*routine)(void)) { s.transferred = routine; }

void psx_SpuWrite(const void *data, uint32_t size)
{
    if (size > SPU_MEMORY - s.transfer_at)
        size = SPU_MEMORY - s.transfer_at;
    memcpy(spu.memory + s.transfer_at, data, size);
    s.transfer_in = TRANSFER_LATER;
}

static void irq(void)
{
    if (s.irq)
        s.irq();
}

void psx_SpuSetIRQ(int32_t on)
{
    spu.control &= (uint16_t)~SPU_IRQ_ON;
    if (on)
        spu.control |= SPU_IRQ_ON;
    spu.irq = irq;
}

void psx_SpuSetIRQAddr(uint32_t address) { spu.irq_at = address; }
void psx_SpuSetIRQCallback(void (*routine)(void)) { s.irq = routine; }

/* ---- reverb ---- */
static uint32_t u16at(const uint8_t *p) { return (uint32_t)(p[0] | p[1] << 8); }
static uint32_t u32at(const uint8_t *p) { return u16at(p) | u16at(p + 2) << 16; }

void psx_SpuSetReverb(int32_t on)
{
    spu.control &= (uint16_t)~SPU_REVERB_ON;
    if (on)
        spu.control |= SPU_REVERB_ON;
}

/* Only the type can be set here: the driver never gives a delay or feedback of its own. */
int32_t psx_SpuSetReverbModeParam(const SpuReverbAttr *attr)
{
    int32_t type = attr->mode & ~CLEAR_WORK_AREA, clear = attr->mode & CLEAR_WORK_AREA;
    const uint8_t *from;
    uint32_t start;
    int i;
    if (attr->mask && !(attr->mask & 1))
        return 0;
    if (type < 0 || type >= REVERB_TYPES || !s_reverbs)
        return -1;
    start = u32at(s_reverbs + 4 * type) * 8;
    if (start < MEMORY_TAKEN)           /* no room for it: all stays as it is */
        return -1;
    from = s_reverbs + TYPES_AT + TYPE_BYTES * type + 4;
    s.reverb.mode = type;
    s.reverb.depthLeft = s.reverb.depthRight = 0;
    s.reverb.delay = type == 7 || type == 8 ? 127 : 0;
    s.reverb.feedback = type == 7 ? 127 : 0;
    spu.reverb_l = spu.reverb_r = 0;
    for (i = 0; i < 32; i++)
        spu.reverb_register[i] = (int16_t)u16at(from + 2 * i);
    spu_reverb_area(start);
    if (clear)
        memset(spu.memory + start, 0, SPU_MEMORY - start);
    return 0;
}

void psx_SpuGetReverbModeParam(SpuReverbAttr *attr)
{
    attr->mode = s.reverb.mode;
    attr->depthLeft = s.reverb.depthLeft;
    attr->depthRight = s.reverb.depthRight;
    attr->delay = s.reverb.delay;
    attr->feedback = s.reverb.feedback;
}

void psx_SpuSetReverbDepth(const SpuReverbAttr *attr)
{
    if (!attr->mask || (attr->mask & 2))
        spu.reverb_l = s.reverb.depthLeft = attr->depthLeft;
    if (!attr->mask || (attr->mask & 4))
        spu.reverb_r = s.reverb.depthRight = attr->depthRight;
}

/* ---- what holds for all voices ---- */
static int16_t doubled(int16_t v) { return (int16_t)((v & 0x7FFF) << 1); }

/* The driver gives the main volume without a sweep, and never the outer input, which has no use here. */
void psx_SpuSetCommonAttr(const SpuCommonAttr *attr)
{
    uint32_t mask = attr->mask ? attr->mask : 0xFFFFFFFFu;
    if (mask & 1)
        spu.main_l = doubled(attr->volumeLeft);
    if (mask & 2)
        spu.main_r = doubled(attr->volumeRight);
    if (mask & 0x40)
        spu.cd_l = attr->cdLeft;
    if (mask & 0x80)
        spu.cd_r = attr->cdRight;
    if (mask & 0x100)
        spu.control = (uint16_t)((spu.control & ~SPU_CD_REVERB) | (attr->cdReverb ? SPU_CD_REVERB : 0));
    if (mask & 0x200)
        spu.control = (uint16_t)((spu.control & ~SPU_CD_ON) | (attr->cdMix ? SPU_CD_ON : 0));
}

void psx_SpuSetNoiseClock(int32_t clock)
{
    clock = clock < 0 ? 0 : clock > 0x3F ? 0x3F : clock;
    spu.control = (uint16_t)((spu.control & 0xC0FF) | clock << 8);
}

static void choose(uint32_t *set, int32_t on, uint32_t voices)
{
    if (on)
        *set |= voices & ALL;
    else
        *set &= ~voices;
}

void psx_SpuSetNoiseVoice(int32_t on, uint32_t voices) { choose(&spu.noise_voices, on, voices); }
void psx_SpuSetReverbVoice(int32_t on, uint32_t voices) { choose(&spu.reverb_voices, on, voices); }
void psx_SpuSetPitchLFOVoice(int32_t on, uint32_t voices) { choose(&spu.modulated_voices, on, voices); }

/* ---- keys ---- */
void psx_SpuSetKey(int32_t on, uint32_t voices)
{
    choose(&s.keys, on, voices);
    voices &= ALL;
    if (on) {
        spu_key_on(voices);
    } else if (voices) {
        s.keys_up |= voices;
        if (!s.keys_up_in)
            s.keys_up_in = KEY_UP_LATER;
    }
}

/* 1: the key is down and it sounds, 2: up and it still sounds, 3: down and silent, 0: up and silent */
int32_t psx_SpuGetKeyStatus(uint32_t voice)
{
    int i;
    for (i = 0; i < SPU_VOICES; i++)
        if (voice >> i & 1)
            return s.keys >> i & 1 ? (spu.voice[i].env ? 1 : 3) : spu.voice[i].env ? 2 : 0;
    return -1;
}

/* ---- one voice ---- */
void psx_SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right)
{
    spu.voice[voice].volume_l = doubled(left);
    spu.voice[voice].volume_r = doubled(right);
}

/* the modes, which would let the volume sweep, are 0 in all of the driver's calls */
void psx_SpuSetVoiceVolumeAttr(int32_t voice, int16_t left, int16_t right, int16_t modeLeft, int16_t modeRight)
{
    (void)modeLeft;
    (void)modeRight;
    psx_SpuSetVoiceVolume(voice, left, right);
}

void psx_SpuSetVoicePitch(int32_t voice, uint16_t pitch) { spu.voice[voice].pitch = pitch; }

/* the chip's addresses count 8 bytes, in 16 bits */
static uint32_t block_at(uint32_t address) { return (address >> 3 & 0xFFFF) << 3; }
void psx_SpuSetVoiceStartAddr(int32_t voice, uint32_t address) { spu.voice[voice].start = block_at(address); }
void psx_SpuSetVoiceLoopStartAddr(int32_t voice, uint32_t address) { spu.voice[voice].repeat = block_at(address); }

void psx_SpuSetVoiceDR(int32_t voice, uint16_t rate)
{
    spu_voice *v = &spu.voice[voice];
    v->adsr1 = (uint16_t)((v->adsr1 & 0xFF0F) | rate << 4);
}

void psx_SpuSetVoiceSL(int32_t voice, uint16_t level)
{
    spu_voice *v = &spu.voice[voice];
    v->adsr1 = (uint16_t)((v->adsr1 & 0xFFF0) | level);
}

void psx_SpuSetVoiceARAttr(int32_t voice, uint16_t rate, int32_t mode)
{
    spu_voice *v = &spu.voice[voice];
    v->adsr1 = (uint16_t)((v->adsr1 & 0xFF) | (rate | (mode == 5 ? 0x80 : 0)) << 8);
}

void psx_SpuSetVoiceSRAttr(int32_t voice, uint16_t rate, int32_t mode)
{
    spu_voice *v = &spu.voice[voice];
    int32_t way = mode == 1 ? 0 : mode == 5 ? 0x200 : mode == 7 ? 0x300 : 0x100;
    v->adsr2 = (uint16_t)((v->adsr2 & 0x3F) | (rate | way) << 6);
}

void psx_SpuSetVoiceRRAttr(int32_t voice, uint16_t rate, int32_t mode)
{
    spu_voice *v = &spu.voice[voice];
    v->adsr2 = (uint16_t)((v->adsr2 & 0xFFC0) | rate | (mode == 7 ? 0x20 : 0));
}

void spu_lib_quick(quick_io *q)
{
    quick_bytes(q, &s, sizeof s);
    quick_ptr(q, &s.transferred);
    quick_ptr(q, &s.irq);
}
