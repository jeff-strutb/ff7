/* sound.c: the sound's clock and its way out. It loads the PlayStation's data, runs the driver (ak_*.c)
 * and the chip (spu.c) sample by sample on the host's audio callback, mixes a film in, and brings the
 * result to the device's rate if that is not the chip's.
 *
 * One lock guards the driver, the chip and the film. The callback holds it for a few samples at a time,
 * the game for the length of a command. */
#include "sound.h"
#include "snd.h"
#include "os.h"
#include "ak_player.h"
#include "rs.h"
#include "spu.h"
#include "../os/quick_io.h"
#include "../host/host.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SONGS 99
#define SECOND_SET_SONG 82              /* the one song that has its own instruments, INSTR2 */
#define SLICE 64                        /* frames made while the lock is held */

/* The driver's tick: the console's third root counter goes up once in 8 steps of the processor and calls
 * the driver at 17,361; a sample takes 768 steps. That is 5787/32 samples. */
#define TICK_NUMERATOR 5787
#define TICK_DENOMINATOR 32

typedef struct {
    uint8_t *data;
    uint32_t size;
} file;

static host_mutex *s_lock;
static enum { CLOSED, NO_DEVICE, DEVICE, OFFLINE } s_state;
static int s_opens;
static int s_ready;                     /* the game's data is there */
static int s_clock;                     /* samples since the last tick, times 32 */
static int s_paused;
static int s_swapped;                   /* the setting of ff7config.exe for loudspeakers that stand the wrong way */
static float s_gain = 1;                /* goes down and up over a few milliseconds around a pause */
static uint64_t s_then;                 /* without a device: when the sound was last brought up to date */
static file s_song[SONGS + 1], s_samples, s_instruments, s_samples2, s_instruments2, s_reverbs;
static int s_second_set;

/* ---- the original's data ---- */
static file read_file(const char *name)
{
    char path[1024];
    file f = { 0, 0 };
    FILE *in;
    long n;
    char game[64];
    snprintf(game, sizeof game, "C:\\FF7\\DATA\\psx\\%s", name);
    in = ff7_path(game, 0, path, sizeof path) ? fopen(path, "rb") : NULL;
    if (!in)
        return f;
    if (fseek(in, 0, SEEK_END) == 0 && (n = ftell(in)) > 0 && fseek(in, 0, SEEK_SET) == 0) {
        f.data = (uint8_t *)malloc((size_t)n);
        if (f.data && fread(f.data, 1, (size_t)n, in) == (size_t)n) {
            f.size = (uint32_t)n;
        } else {
            free(f.data);
            f.data = 0;
        }
    }
    fclose(in);
    return f;
}

static void drop(file *f)
{
    free(f->data);
    f->data = 0;
    f->size = 0;
}

static uint32_t u32at(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

static int is_samples(const file *f) { return f->size > 16 && f->size - 16 >= u32at(f->data + 4); }

static int is_song(const file *f, int number)
{
    return f->size > 20 && !memcmp(f->data, "AKAO", 4) && (f->data[4] | f->data[5] << 8) == number
        && f->size >= 16u + (uint32_t)(f->data[6] | f->data[7] << 8);
}

static int load(void)
{
    file tables = read_file("DRIVER.TAB"), effects = read_file("EFFECT.ALL");
    char name[32];
    int i, ok;
    s_samples = read_file("INSTR.ALL");
    s_instruments = read_file("INSTR.DAT");
    s_samples2 = read_file("INSTR2.ALL");
    s_instruments2 = read_file("INSTR2.DAT");
    s_reverbs = read_file("REVERB.TAB");
    ok = is_samples(&s_samples) && s_instruments.size == 128 * 64 && is_samples(&s_samples2)
        && s_instruments2.size >= 75 * 64 && s_reverbs.size == 760 && effects.size == EFFECT_FILE_BYTES
        && ak_TablesLoad(tables.data, tables.size);
    if (ok) {
        ak_EffectScriptsLoad(effects.data);
        for (i = 1; i <= SONGS; i++) {
            snprintf(name, sizeof name, "AKAO%03d.SND", i);
            s_song[i] = read_file(name);
            if (!is_song(&s_song[i], i))
                drop(&s_song[i]);
        }
    } else {
        ff7_log("sound: %spsx lacks the PlayStation's sound; native/tools/psxsound.py puts it there\n",
                ff7_data_dir());
    }
    drop(&tables);
    drop(&effects);
    return ok;
}

/* ---- a film's sound ---- */
#define FILM_CAP (1 << 17)              /* frames: about three seconds */
#define FILM_BACK (RS_TAPS / 2 - 1)     /* frames the filter still looks back on */
static struct {
    int open, paused, rate, channels;
    int16_t *ring;                      /* stereo */
    uint64_t put, at;                   /* frames; at has 32 bits below them */
    uint64_t step;
    int16_t last[2];                    /* what was heard last, and its way to silence when a film is cut off */
    int fade;
} s_film;

static int film_value(uint64_t frame, int side) { return s_film.ring[(frame & (FILM_CAP - 1)) * 2 + (uint64_t)side]; }

static void film_sample(int16_t out[2])
{
    int side, i;
    out[0] = out[1] = 0;
    if (s_film.open && !s_film.paused && s_film.at >> 32 < s_film.put) {
        uint64_t frame = s_film.at >> 32;
        for (side = 0; side < 2; side++) {
            if (s_film.step == RS_ONE) {
                out[side] = (int16_t)film_value(frame, side);
            } else {
                float x[RS_TAPS], y;
                for (i = 0; i < RS_TAPS; i++) {
                    int64_t f = (int64_t)frame - FILM_BACK + i;
                    x[i] = f < 0 || (uint64_t)f >= s_film.put ? 0 : (float)film_value((uint64_t)f, side);
                }
                rs_run(x, (uint32_t)s_film.at, s_film.step, 1, &y);
                out[side] = (int16_t)spu_clamp((int32_t)(y < 0 ? y - 0.5f : y + 0.5f));
            }
            s_film.last[side] = out[side];
        }
        s_film.at += s_film.step;
        s_film.fade = 128;
    } else if (s_film.fade) {           /* cut off or paused: down in three milliseconds, not with a click */
        s_film.fade--;
        for (side = 0; side < 2; side++)
            out[side] = (int16_t)(s_film.last[side] * s_film.fade / 128);
    }
}

/* ---- the clock ---- */
static void make(int16_t *lr, int frames)
{
    for (; frames > 0; frames--, lr += 2) {
        int16_t cd[2];
        film_sample(cd);
        if (!s_ready) {
            lr[0] = cd[0];
            lr[1] = cd[1];
            continue;
        }
        s_clock += TICK_DENOMINATOR;
        if (s_clock >= TICK_NUMERATOR) {
            s_clock -= TICK_NUMERATOR;
            ak_SoundDriverTimer();
        }
        psx_SpuLater();
        spu_step(cd, lr);
    }
}

/* the next frames as the host wants them */
static void make_out(float *lr, int frames)
{
    int16_t pcm[2 * SLICE];
    int i, n;
    for (; frames > 0; frames -= n, lr += 2 * n) {
        float want;
        n = frames < SLICE ? frames : SLICE;
        host_mutex_lock(s_lock);
        want = s_paused ? 0.0f : 1.0f;
        if (want > 0 || s_gain > 0)
            make(pcm, n);
        else
            memset(pcm, 0, sizeof pcm);
        host_mutex_unlock(s_lock);
        for (i = 0; i < n; i++) {
            if (s_gain != want) {
                s_gain += want > s_gain ? 1 / 512.0f : -1 / 512.0f;
                s_gain = s_gain < 0 ? 0 : s_gain > 1 ? 1 : s_gain;
            }
            lr[2 * i + s_swapped] = pcm[2 * i] * (s_gain / 32768);
            lr[2 * i + 1 - s_swapped] = pcm[2 * i + 1] * (s_gain / 32768);
        }
    }
}

static void pull(float *lr, int frames, void *user)
{
    (void)user;
    make_out(lr, frames);
}

/* ---- a device that does not run at 44,100: one more filter, at the very end ---- */
static struct {
    uint64_t step;
    uint32_t frac;
    int have;
    float x[2][RS_TAPS + SLICE * 4];
} s_other;

static void pull_other(float *lr, int frames, void *user)
{
    float in[2 * (RS_TAPS + SLICE * 4)], y[2][SLICE];
    int n, i, side;
    (void)user;
    for (; frames > 0; frames -= n, lr += 2 * n) {
        uint64_t end;
        int need;
        n = frames < SLICE ? frames : SLICE;
        need = (int)((s_other.frac + s_other.step * (uint64_t)(n - 1)) >> 32) + RS_TAPS;
        if (need > s_other.have) {
            make_out(in, need - s_other.have);
            for (i = 0; s_other.have < need; i++, s_other.have++)
                for (side = 0; side < 2; side++)
                    s_other.x[side][s_other.have] = in[2 * i + side];
        }
        end = s_other.frac + s_other.step * (uint64_t)n;
        for (side = 0; side < 2; side++) {
            rs_run(s_other.x[side], s_other.frac, s_other.step, n, y[side]);
            memmove(s_other.x[side], s_other.x[side] + (end >> 32),
                    (size_t)(s_other.have - (int)(end >> 32)) * sizeof(float));
        }
        s_other.have -= (int)(end >> 32);
        s_other.frac = (uint32_t)end;
        for (i = 0; i < n; i++) {
            lr[2 * i] = y[0][i];
            lr[2 * i + 1] = y[1][i];
        }
    }
}

static int open_device(void)
{
    static const int rates[] = { 48000, 96000, 32000, 22050 };
    int i;
    if (host_audio_open(SPU_RATE, pull, 0))
        return 1;
    for (i = 0; i < (int)(sizeof rates / sizeof *rates); i++) {
        memset(&s_other, 0, sizeof s_other);
        s_other.step = rs_step((double)SPU_RATE / rates[i]);
        if (host_audio_open(rates[i], pull_other, 0))
            return 1;
    }
    return 0;
}

/* ---- the game's side ---- */

/* Takes the lock. Without a device nobody asks for the sound, so it is brought up to now first. */
static void enter(void)
{
    float lost[2 * SLICE];
    host_mutex_lock(s_lock);
    if (s_state == NO_DEVICE) {
        uint64_t now = host_ticks_ns();
        int64_t left;
        if (now - s_then > 1000000000u)
            s_then = now - 1000000000u;
        left = (int64_t)((now - s_then) * SPU_RATE / 1000000000u);
        s_then += (uint64_t)left * 1000000000u / SPU_RATE;
        for (; left > 0; left -= SLICE)
            make_out(lost, left < SLICE ? (int)left : SLICE);
    }
}

static void leave(void) { host_mutex_unlock(s_lock); }

static int start(void)
{
    if (!s_lock)
        s_lock = host_mutex_new();
    rs_init();
    s_ready = load();
    psx_SpuInit(s_reverbs.data);
    if (s_ready)
        ak_SoundDriverStart(s_samples.data, s_instruments.data);
    s_second_set = 0;
    s_clock = 0;
    s_paused = 0;
    s_gain = 1;
    s_swapped = ff7_setting("reverse_stereo", 0) != 0;
    s_then = host_ticks_ns();
    return s_ready;
}

int snd_open(void)
{
    if (s_opens++)
        return s_state == DEVICE;
    start();
    s_state = DEVICE;
    if (!open_device()) {
        ff7_log("sound: no audio device\n");
        s_state = NO_DEVICE;
        s_then = host_ticks_ns();
    }
    return s_state == DEVICE;
}

int sound_open_offline(void)
{
    s_opens++;
    s_state = OFFLINE;
    return start();
}

void snd_close(void)
{
    int i;
    if (!s_opens || --s_opens)
        return;
    if (s_state == DEVICE)
        host_audio_close();
    snd_stream_close();
    if (s_ready)
        ak_SoundDriverStop();
    s_state = CLOSED;
    s_ready = 0;
    for (i = 1; i <= SONGS; i++)
        drop(&s_song[i]);
    drop(&s_samples);
    drop(&s_instruments);
    drop(&s_samples2);
    drop(&s_instruments2);
    drop(&s_reverbs);
}

void sound_render(int16_t *lr, int frames)
{
    host_mutex_lock(s_lock);
    make(lr, frames);
    host_mutex_unlock(s_lock);
}

void snd_pause_all(int paused)
{
    if (!s_opens)
        return;
    enter();
    s_paused = paused != 0;
    leave();
}

static void command(int number, int v0, int v1, int v2, int v3, int v4)
{
    SoundCommand *c = ak_sound_command;
    c->number = (u16)number;
    c->args[0] = v0;
    c->args[1] = v1;
    c->args[2] = v2;
    c->args[3] = v3;
    c->args[4] = v4;
    c->data[0] = c->data[1] = 0;
}

void snd_command(int number, int v0, int v1, int v2, int v3, int v4)
{
    if (number == 16 || number == 20 || number == 21 || number == 24 || number == 25 || number == 52
        || number == 248 || number == 249) {
        ff7_log("sound: command %d needs data of its own and is left out\n", number);
        return;
    }
    if (!s_opens || !s_ready)
        return;
    enter();
    command(number, v0, v1, v2, v3, v4);
    ak_command();
    leave();
}

int snd_song(int number, int song, int ticks)
{
    if (!s_opens || !s_ready)
        return 0;
    if (song < 1 || song > SONGS || !s_song[song].data) {
        ff7_log("sound: there is no song %d on the discs\n", song);
        return 0;
    }
    enter();
    if (ak_music_player->songId != song && s_second_set != (song == SECOND_SET_SONG)) {
        s_second_set = !s_second_set;
        if (s_second_set)
            ak_InstrumentsLoadMore(s_samples2.data, s_instruments2.data);
        else
            ak_InstrumentsLoad(s_samples.data, s_instruments.data);
    }
    command(number, 0, ticks, 0, 0, 0);
    ak_sound_command->data[0] = s_song[song].data;
    ak_command();
    leave();
    return 1;
}

int snd_music_plays(void)
{
    int plays;
    if (!s_opens || !s_ready)
        return 0;
    enter();
    plays = ak_music_player->active != 0;
    leave();
    return plays;
}

int snd_effect_exists(int number)
{
    return number > 0 && number < 0x400 && s_ready
        && (ak_effect_offsets[number * 2] != NO_SCRIPT || ak_effect_offsets[number * 2 + 1] != NO_SCRIPT);
}

static int percent(int v) { return v < 0 ? 0 : v > 100 ? 100 : v; }

/* the voices' volumes are sent to the chip again at the next tick, with the new setting */
void snd_music_percent(int v)
{
    int i;
    if (percent(v) == ak_music_percent)
        return;
    ak_music_percent = percent(v);
    if (!s_opens || !s_ready)
        return;
    enter();
    for (i = 0; i < EFFECTS; i++)
        ak_sound_tracks[i].voice.mask |= VOICE_VOLUME;
    leave();
}

void snd_effects_percent(int v)
{
    if (percent(v) == ak_effects_percent)
        return;
    ak_effects_percent = percent(v);
    if (!s_opens || !s_ready)
        return;
    enter();
    ak_EffectsVolumeRenew();
    leave();
}

/* ---- a film ---- */
int snd_stream_open(int rate, int channels)
{
    int16_t *ring;
    if (!s_opens || rate < 8000 || rate > 4 * SPU_RATE || channels < 1 || channels > 2)
        return 0;
    snd_stream_close();
    ring = (int16_t *)calloc(FILM_CAP, 2 * sizeof *ring);
    if (!ring)
        return 0;
    snd_command(201, 30, 0x7FFF, 0, 0, 0);
    enter();
    s_film.ring = ring;
    s_film.rate = rate;
    s_film.channels = channels;
    s_film.step = rs_step((double)rate / SPU_RATE);
    s_film.put = s_film.at = 0;
    s_film.paused = 0;
    s_film.open = 1;
    leave();
    return 1;
}

int snd_stream_push(const int16_t *pcm, int frames)
{
    int i, room = 0;
    if (!s_opens)
        return 0;
    enter();
    if (s_film.open) {
        room = FILM_CAP - RS_TAPS - (int)(s_film.put - (s_film.at >> 32));
        if (room > frames)
            room = frames;
        for (i = 0; i < room; i++) {
            int16_t *to = s_film.ring + 2 * (s_film.put++ & (FILM_CAP - 1));
            to[0] = pcm[i * s_film.channels];
            to[1] = pcm[(i + 1) * s_film.channels - 1];
        }
    }
    leave();
    return room > 0 ? room : 0;
}

uint64_t snd_stream_tell(void)
{
    uint64_t n = 0;
    if (!s_opens)
        return 0;
    enter();
    if (s_film.open)
        n = s_film.at >> 32 < s_film.put ? s_film.at >> 32 : s_film.put;
    leave();
    return n;
}

void snd_stream_from(uint64_t frame)
{
    if (!s_opens)
        return;
    enter();
    s_film.put = frame;
    s_film.at = frame << 32;
    leave();
}

void snd_stream_pause(int paused)
{
    if (!s_opens)
        return;
    enter();
    s_film.paused = paused != 0;
    leave();
}

void snd_stream_close(void)
{
    if (!s_lock)
        return;
    host_mutex_lock(s_lock);
    s_film.open = 0;
    free(s_film.ring);
    s_film.ring = 0;
    host_mutex_unlock(s_lock);
}

/* ---- the quick save ----
 * The driver and the chip as they are, so that every note goes on. The player's volumes stay as they are now;
 * when they are others than at the save, the voices take them at the next tick. Only then: the driver leaves a
 * voice's volume alone until its track changes it, so sending it early makes the sound a little different. A
 * command that waits points at a song's file. */
static void quick_command(quick_io *q, SoundCommand *c)
{
    int k, i, n;
    quick_bytes(q, c, sizeof *c);
    for (k = 0; k < 2; k++) {
        for (n = 0, i = 1; q->saving && i <= SONGS; i++)
            if (s_song[i].data && c->data[k] == s_song[i].data)
                n = i;
        n = quick_int(q, n);
        if (!q->saving)
            c->data[k] = n >= 1 && n <= SONGS ? s_song[n].data : 0;
    }
}

void snd_quick(quick_io *q)
{
    int i, music, effects, ready = quick_int(q, s_opens && s_ready);
    if (!ready)
        return;
    if (!s_opens || !s_ready) {                  /* the sound was there then and is not now; it is the last part */
        q->at = q->n;
        return;
    }
    enter();
    s_clock = quick_int(q, s_clock);
    s_second_set = quick_int(q, s_second_set);
    music = quick_int(q, ak_music_percent);
    effects = quick_int(q, ak_effects_percent);
    ak_quick(q);
    for (i = 0; i < QUEUE; i++)
        quick_command(q, &ak_sound_queue[i]);
    quick_command(q, ak_sound_command);
    quick_bytes(q, &spu, sizeof spu);
    quick_ptr(q, &spu.irq);
    spu_lib_quick(q);
    if (!q->saving) {
        for (i = 0; i < EFFECTS && music != ak_music_percent; i++)
            ak_sound_tracks[i].voice.mask |= VOICE_VOLUME;
        if (effects != ak_effects_percent)
            ak_EffectsVolumeRenew();
        s_gain = 0;
    }
    leave();
}
