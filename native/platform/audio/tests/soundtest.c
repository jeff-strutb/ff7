/* soundtest.c: plays songs and effects without a device and looks at what comes out.
 *
 *   soundtest song NUMBER SECONDS FILE.wav     the PlayStation's number, 1 to 99
 *   soundtest effect NUMBER SECONDS FILE.wav
 *   soundtest sweep songs|effects              all of them: peak, loudness, samples at the limit, voices
 *   soundtest times NUMBER SECONDS             when each track of a song begins its notes
 *   soundtest rest                             a film's sound, a device of 48,000 Hz, pause and volumes
 *   soundtest chip                             envelope, pitch and noise against values worked out apart
 *
 * It is linked with the audio folder's C files; the host and the rest of the platform are the few
 * functions below. FF7_DATA says where the game's data is (build/native/data). */
#include "../sound.h"
#include "../ak_player.h"
#include "../spu.h"
#include "snd.h"
#include "os.h"
#include "host.h"
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef LESS
#define LESS 1                          /* for a slow build with checks: plays only a part of each */
#endif

/* ---- what the platform gives otherwise ---- */
void ff7_log(const char *fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    vfprintf(stderr, fmt, a);
    va_end(a);
}

const char *ff7_data_dir(void);
int ff7_path(const char *game_path, int write, char *out, size_t cap)
{
    (void)write;                          /* what comes after C:\\FF7\\DATA\\psx\\ */
    snprintf(out, cap, "%spsx/%s", ff7_data_dir(), game_path + 16);
    return 1;
}

const char *ff7_data_dir(void)
{
    static char s[1000];
    const char *d = getenv("FF7_DATA");
    snprintf(s, sizeof s, "%s/", d ? d : "build/native/data");
    return s;
}

int ff7_setting(const char *name, int fallback) { (void)name; return fallback; }
struct host_mutex { int unused; };
host_mutex *host_mutex_new(void) { static host_mutex m; return &m; }
void host_mutex_lock(host_mutex *m) { (void)m; }
void host_mutex_unlock(host_mutex *m) { (void)m; }
uint64_t host_ticks_ns(void) { return 0; }
/* a device that takes one rate only; 0: there is none */
static int device_rate;
static host_audio_fn device;
int host_audio_open(int rate, host_audio_fn fn, void *user)
{
    (void)user;
    device = fn;
    return rate == device_rate;
}
void host_audio_close(void) {}

/* ---- */
typedef struct { double square; long count, limit; int peak, voices; } level;

static void look(level *v, const int16_t *lr, int frames)
{
    int i;
    for (i = 0; i < 2 * frames; i++) {
        int a = abs(lr[i]);
        v->square += (double)lr[i] * lr[i];
        v->peak = a > v->peak ? a : v->peak;
        v->limit += a >= 32766;
    }
    v->count += 2 * frames;
    for (i = 0; i < SPU_VOICES; i++)
        if (spu.voice[i].env)
            v->voices |= 1 << i;
}

static double loudness(const level *v)
{
    double r = sqrt(v->square / (v->count ? v->count : 1));
    return r > 0 ? 20 * log10(r / 32768) : -200;
}

static void put32(FILE *f, uint32_t v) { int i; for (i = 0; i < 4; i++) fputc(v >> 8 * i & 255, f); }

static int to_file(const char *name, int seconds)
{
    static int16_t lr[2 * 441];
    FILE *f = fopen(name, "wb");
    uint32_t bytes = (uint32_t)seconds * SPU_RATE * 4;
    level v = { 0 };
    int i, k;
    if (!f)
        return 1;
    fputs("RIFF", f); put32(f, bytes + 36); fputs("WAVEfmt ", f); put32(f, 16); put32(f, 1 | 2 << 16);
    put32(f, SPU_RATE); put32(f, SPU_RATE * 4); put32(f, 4 | 16 << 16); fputs("data", f); put32(f, bytes);
    for (i = 0; i < seconds * 100; i++) {
        sound_render(lr, 441);
        look(&v, lr, 441);
        for (k = 0; k < 882; k++) {
            fputc(lr[k] & 255, f);
            fputc(lr[k] >> 8 & 255, f);
        }
    }
    fclose(f);
    printf("%s: peak %d, %.1f dB, %ld samples at the limit, voices %06X\n", name, v.peak, loudness(&v), v.limit, v.voices);
    return 0;
}

static void restart(void)
{
    snd_close();
    if (!sound_open_offline())
        exit(1);
}

static void sweep(int songs)
{
    static int16_t lr[2 * 441];
    int n, i, bad = 0;
    for (n = 1; n < (songs ? 100 : 0x400); n++) {
        level v = { 0 };
        if (!songs && !snd_effect_exists(n))
            continue;
        restart();
        if (songs) {
            if (!snd_song(16, n, 0))
                continue;
        } else {
            snd_command(32, 64, n, 0, 0, 0);
        }
        for (i = 0; i < (songs ? 4000 : 300) / LESS; i++) {
            sound_render(lr, 441);
            look(&v, lr, 441);
        }
        printf("%s %d: peak %d, %.1f dB, %ld at the limit, voices %06X%s\n", songs ? "song" : "effect", n, v.peak,
               loudness(&v), v.limit, v.voices,
               (songs ? ak_music_player->active : ak_effect_player->active) ? ", goes on" : "");
        bad += v.peak == 0;
    }
    printf("%d silent\n", bad);
}

/* a line for each key that goes down: the sample, the voice, its pitch and volumes, where its sound is and
 * its envelope. A voice that has just begun has made one step from the start of its sound. */
static void times(int seconds)
{
    int16_t lr[2];
    long t;
    int i;
    for (t = 0; t < (long)seconds * SPU_RATE; t++) {
        sound_render(lr, 1);
        for (i = 0; i < SPU_VOICES; i++) {
            const spu_voice *v = &spu.voice[i];
            if (v->phase != SPU_OFF && v->phase != SPU_RELEASE && v->at == v->start && v->count == v->pitch)
                printf("%ld %d %u %d %d %X %04X %04X\n", t, i, v->pitch, v->volume_l, v->volume_r, v->start, v->adsr1, v->adsr2);
        }
    }
}

static int wrong;
static void check(const char *what, double got, double want, double most)
{
    int ok = fabs(got - want) <= most;
    printf("%-58s %12.3f  expected %12.3f  %s\n", what, got, want, ok ? "ok" : "WRONG");
    wrong += !ok;
}

/* samples until voice 0's envelope satisfies: level reached going up (up) or down */
static long until(int up, int level)
{
    static const int16_t none[2];
    int16_t out[2];
    long t = 0;
    while (t < 3000000 && (up ? spu.voice[0].env < level : spu.voice[0].env > level)) {
        spu_step(none, out);
        t++;
    }
    return t;
}

static void chip(void)
{
    static const int16_t none[2];
    int16_t out[2];
    int i, k, last, turns, sign;
    long t;
    double sum;
    spu_voice *v = &spu.voice[0];
    psx_SpuInit(0);
    /* a sound of one block that goes round: a square of 14 samples up, 14 down */
    spu.memory[0x1000] = 0;
    spu.memory[0x1001] = 7;
    for (i = 0; i < 14; i++)
        spu.memory[0x1002 + i] = i < 7 ? 0x44 : 0xCC;
    spu.main_l = spu.main_r = 0x7FFE;
    v->volume_l = v->volume_r = 0x7FFE;
    v->start = v->repeat = 0x1000;
    v->pitch = 0x1000;

    /* Attack, linear, rate 0x40: steps of 7 every 2^5 samples: 32767/7 rounded up, times 32 */
    v->adsr1 = 0x400F;
    v->adsr2 = 0x1FC0;                  /* sustain rate 0x7F: never; release rate 0: at once */
    spu_key_on(1);
    check("attack 0x40, samples to full", until(1, 0x7FFF), ceil(32767 / 7.0) * 32, 1);
    /* Attack 0x28 + 3: steps of 4 << 1 each sample */
    v->adsr1 = 0x2B0F;
    spu_key_on(1);
    check("attack 0x2B, samples to full", until(1, 0x7FFF), ceil(32767 / 8.0), 1);
    /* Exponential attack 0x30: 7 every 2 samples up to 0x6000, then a quarter as often */
    v->adsr1 = 0xB00F;
    spu_key_on(1);
    t = until(1, 0x6000);
    check("curved attack 0x30, samples to 0x6000", t, ceil(0x6000 / 7.0) * 2, 1);
    check("and from there to full", until(1, 0x7FFF), ceil((0x7FFF - 0x6000) / 7.0) * 8, 16);
    /* Decay 12 to level 3: rate 0x30, on each second sample 8 / 32768 of the level, and half a step more on
     * the average because it is rounded down */
    v->adsr1 = 0x00C3;
    spu_key_on(1);
    until(1, 0x7FFF);
    check("decay 12 from full to a quarter, samples", until(0, 4 * 0x800), 8192 * log((32767 + 2048) / (8192 + 2048.0)), 100);
    /* Release, linear 0x0A: rate 0x28: -8 << 1 every sample */
    v->adsr1 = 0x000F;
    v->adsr2 = 0x1FC0 | 0x0A;
    spu_key_on(1);
    until(1, 0x7FFF);
    spu_key_off(1);
    check("release 10, samples to silence", until(0, 0), ceil(32767 / 16.0), 2);

    /* pitch: the square's 28 samples at 0x1000 are 44,100 / 28 = 1575 Hz; at 0x0800 half of it */
    for (k = 0; k < 2; k++) {
        v->pitch = k ? 0x0800 : 0x1000;
        v->adsr1 = 0x00FF;
        spu_key_on(1);
        for (turns = last = 0, i = 0; i < SPU_RATE; i++) {
            spu_step(none, out);
            sign = out[0] > 0 ? 1 : out[0] < 0 ? -1 : last;
            turns += last < 0 && sign > 0;
            last = sign;
        }
        check(k ? "pitch 0x0800, Hz" : "pitch 0x1000, Hz", turns, k ? 787.5 : 1575, 1.5);
    }
    /* loudness of the square at full volume: 0x4000 through the interpolation (0x7F80 / 0x8000) */
    v->pitch = 0x1000;
    for (i = 0, last = 0; i < 1000; i++) {
        spu_step(none, out);
        last = out[0] > last ? out[0] : last;
    }
    check("height of the square", last, 0x4000 * (0x7F80 / 32768.0), 4);

    /* noise: at clock 0x3F a new value with every sample, at 0x20 with every (0x20000 >> 8) / 4 = 128th.
     * It goes through 65,535 values, all but -1, so their mean is -0.5 */
    psx_SpuSetNoiseClock(0x20);
    for (i = 0, turns = 0, last = spu.noise; i < 128 * 1000; i++) {
        spu_step(none, out);
        turns += spu.noise != last;
        last = spu.noise;
    }
    check("noise values in 128,000 samples at clock 0x20", turns, 1000, 4);
    psx_SpuSetNoiseClock(0x3F);
    for (i = 0, sum = 0; i < 65535; i++) {
        spu_step(none, out);
        sum += (int16_t)spu.noise;
    }
    check("mean of the noise over a long time", sum / 65535, -0.5, 0.01);
    printf("%d wrong\n", wrong);
}

/* ---- the film's sound, the device, pause and the volumes ---- */
#define TONE 1000.0
static void push_tone(int frames)
{
    static int16_t pcm[2 * SPU_RATE];
    int i;
    for (i = 0; i < frames; i++) {
        pcm[2 * i] = (int16_t)lrint(12000 * sin(2 * M_PI * TONE * i / SPU_RATE));
        pcm[2 * i + 1] = (int16_t)-pcm[2 * i];
    }
    check("frames of the film taken", snd_stream_push(pcm, frames), frames, 0);
}

/* height of the tone in one side of what a device got, and what else is there, in dB below it */
static double tone(const float *lr, int frames, int rate, double *rest)
{
    double c = 0, s = 0, all = 0, height;
    int i;
    for (i = 0; i < frames; i++) {
        double w = 2 * M_PI * TONE * i / rate;
        c += lr[2 * i] * cos(w);
        s += lr[2 * i] * sin(w);
        all += (double)lr[2 * i] * lr[2 * i];
    }
    height = 2 * sqrt(c * c + s * s) / frames;
    all = all / frames - height * height / 2;
    *rest = 10 * log10((all > 1e-15 ? all : 1e-15) / (height * height / 2));
    return height;
}

static double effect_loudness(int music)
{
    static int16_t lr[2 * SPU_RATE];
    level v = { 0 };
    if (music)
        snd_song(16, 8, 0);
    else
        snd_command(32, 64, 568, 0, 0, 0);
    sound_render(lr, SPU_RATE);
    look(&v, lr, SPU_RATE);
    return loudness(&v);
}

static void rest(void)
{
    static const int rates[] = { 44100, 48000 };
    static float lr[2 * 48000];
    double noise, height, full, half;
    int i, k;
    for (k = 0; k < 2; k++) {
        device_rate = rates[k];
        check("a device is found", snd_open(), 1, 0);
        snd_stream_open(SPU_RATE, 2);
        device(lr, rates[k] / 2, 0);            /* the volume of the film goes up in this time */
        push_tone(SPU_RATE);
        device(lr, rates[k] / 10, 0);
        device(lr, rates[k] / 2, 0);
        height = tone(lr, rates[k] / 2, rates[k], &noise);
        check("height of the film's tone", height, 12000 / 32768.0, 0.001);
        check("what else is there, dB", noise, -100, 30);
        check("frames of the film heard", (double)snd_stream_tell(), SPU_RATE * 0.6, 64);
        snd_pause_all(1);
        device(lr, rates[k] / 10, 0);
        device(lr, rates[k] / 10, 0);
        check("height while paused", tone(lr, rates[k] / 10, rates[k], &noise), 0, 0);
        i = (int)snd_stream_tell();
        device(lr, rates[k] / 10, 0);
        check("the film stands still", (double)snd_stream_tell(), i, 0);
        snd_pause_all(0);
        snd_stream_close();
        snd_close();
    }
    device_rate = 0;
    for (k = 0; k < 2; k++) {
        sound_open_offline();
        full = effect_loudness(k);
        snd_close();
        sound_open_offline();
        (k ? snd_music_percent : snd_effects_percent)(50);
        half = effect_loudness(k);
        snd_close();
        sound_open_offline();
        (k ? snd_music_percent : snd_effects_percent)(0);
        check(k ? "music at 0, dB" : "effects at 0, dB", effect_loudness(k), -200, 0);
        (k ? snd_music_percent : snd_effects_percent)(100);
        snd_close();
        printf("%s at 100, 50: %.1f, %.1f dB\n", k ? "music" : "effects", full, half);
        check("the difference", full - half, 6, 1);
    }
    /* halting and going on */
    sound_open_offline();
    check("no song plays", snd_music_plays(), 0, 0);
    effect_loudness(1);
    check("a song plays", snd_music_plays(), 1, 0);
    snd_command(240, 0, 0, 0, 0, 0);
    { static int16_t out[2 * SPU_RATE]; sound_render(out, SPU_RATE); }
    check("it was stopped", snd_music_plays(), 0, 0);
    snd_close();
    printf("%d wrong\n", wrong);
}

int main(int n, char **a)
{
    if (n > 1 && !strcmp(a[1], "rest")) {
        rest();
        return wrong != 0;
    }
    if (n > 1 && !strcmp(a[1], "chip")) {
        chip();
        return wrong != 0;
    }
    if (!sound_open_offline())
        return 1;
    if (n > 4 && !strcmp(a[1], "song"))
        return !snd_song(16, atoi(a[2]), 0) || to_file(a[4], atoi(a[3]));
    if (n > 4 && !strcmp(a[1], "effect")) {
        snd_command(32, 64, atoi(a[2]), 0, 0, 0);
        return to_file(a[4], atoi(a[3]));
    }
    if (n > 3 && !strcmp(a[1], "times")) {
        snd_song(16, atoi(a[2]), 0);
        times(atoi(a[3]));
        return 0;
    }
    if (n > 2 && !strcmp(a[1], "sweep")) {
        sweep(!strcmp(a[2], "songs"));
        return 0;
    }
    fprintf(stderr, "soundtest song|effect NUMBER SECONDS FILE.wav, sweep songs|effects, times NUMBER SECONDS, chip, rest\n");
    return 2;
}
