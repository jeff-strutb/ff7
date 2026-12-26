/* spu.h: the PlayStation's sound chip.
 *
 * 512 KB of sound memory, 24 voices that play ADPCM out of it, a noise generator, reverb, and the
 * CD's sound mixed in. All arithmetic is the chip's own, in whole numbers, one sample at a time at
 * 44,100 Hz. The fields below named "register" hold what the game's sound library writes. */
#ifndef FF7_SPU_H
#define FF7_SPU_H
#include <stdint.h>

#define SPU_RATE 44100
#define SPU_VOICES 24
#define SPU_MEMORY 0x80000

/* bits of the control register */
#define SPU_CD_ON 0x0001
#define SPU_CD_REVERB 0x0004
#define SPU_IRQ_ON 0x0040
#define SPU_REVERB_ON 0x0080

typedef struct {
    /* registers */
    int16_t volume_l, volume_r;         /* full range: the register's 15 bits, doubled */
    uint16_t pitch;                     /* 0x1000: 44,100 Hz */
    uint32_t start, repeat;             /* bytes */
    uint16_t adsr1, adsr2;
    int16_t env;                        /* how loud the envelope is now */
    /* inside */
    int phase;                          /* SPU_OFF ... */
    uint32_t env_count;
    uint32_t at;                        /* the block it plays */
    uint32_t count;                     /* sample in the block, and 12 bits below it */
    int decoded, flags;
    int16_t old, older;                 /* the ADPCM filter's memory */
    int16_t pcm[3 + 28];                /* the last three samples before the block, and the block */
    int32_t out;                        /* what it gave last, before its volume */
} spu_voice;

enum { SPU_OFF, SPU_ATTACK, SPU_DECAY, SPU_SUSTAIN, SPU_RELEASE };

typedef struct {
    uint8_t memory[SPU_MEMORY];
    spu_voice voice[SPU_VOICES];
    int16_t main_l, main_r, cd_l, cd_r;
    int16_t reverb_l, reverb_r;         /* the reverb's depth */
    uint16_t control;
    uint32_t noise_voices, reverb_voices, modulated_voices;
    uint32_t irq_at;
    void (*irq)(void);                  /* called when a voice reads the block at irq_at */
    uint16_t noise;
    uint32_t noise_fast, noise_slow;    /* its two counters */
    /* reverb */
    uint32_t work_start, work_now;      /* halfwords */
    int16_t reverb_register[32];        /* dAPF1 to vRIN, as they lie at 1F801DC0 */
    int16_t down[2][64], up[2][32];
    uint32_t reverb_time;
} spu_chip;

extern spu_chip spu;

void spu_reset(void);
void spu_key_on(uint32_t voices);
void spu_key_off(uint32_t voices);
/* the next sample of everything; cd: the CD's, or a film's, sample */
void spu_step(const int16_t cd[2], int16_t out[2]);

/* spu_reverb.c: takes what goes into the reverb, gives what comes out of it */
void spu_reverb(const int32_t in[2], int32_t out[2]);
/* the work area begins here and goes on to the end of the memory */
void spu_reverb_area(uint32_t byte);

static inline int32_t spu_clamp(int32_t v)
{
    return v < -32768 ? -32768 : v > 32767 ? 32767 : v;
}
#endif
