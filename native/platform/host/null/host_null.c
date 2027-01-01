/* host_null.c: a host with no window and no input, for checks.
 *
 * FF7_WINDOW gives the size a renderer draws at offscreen (640x480 without it), FF7_SAVE the saves
 * (build/native/null-save without it). FF7_KEYS="3000 28 13, 5000 200 38" presses keys: after how many milliseconds,
 * and their scan and virtual codes. FF7_END=20000 ends the run. Both are for runs in real time; a check has a script. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "host_common.h"
#include "os.h"

static char s_save[1024];

void host_init(int argc, char **argv)
{
    static const char *const beside[] = { "." };
    const char *e = getenv("FF7_SAVE");
    (void)argc;
    (void)argv;
    hostc_init();
    hostc_find_data(beside, 1);
    if (e && e[0]) {
        snprintf(s_save, sizeof s_save, "%s", e);
    } else {
        host_mkdir("build");
        host_mkdir("build/native");
        snprintf(s_save, sizeof s_save, "build/native/null-save");
        hostc_make_saves(s_save, sizeof s_save, "");
    }
    host_mkdir(s_save);
}

void host_shutdown(void) {}

const char *host_resource_dir(void)
{
    const char *e = getenv("FF7_RESDIR");
    return e ? e : ".";
}

const char *host_save_dir(void) { return s_save; }

int host_window_open(const char *title)
{
    int w = 640, h = 480;
    hostc_env_size(&w, &h);
    hostc_size(w, h);
    hostc_visible(1);
    if (getenv("FF7_REFRESH"))
        hostc_refresh(atof(getenv("FF7_REFRESH")));   /* a display of so many hertz, for checks */
    fprintf(stderr, "host: no window (%s, %d x %d)\n", title ? title : HOST_APP_NAME, w, h);
    return 1;
}

void  host_window_close(void) {}
void  host_window_pixels(int *w, int *h) { hostc_get_size(w, h); }
void  host_fullscreen(int on) { hostc_full(on != 0); }
void  host_cursor(int on) { hostc_cursor(on); }

/* a renderer that can draw into a window asks for these; there is none, so it draws offscreen */
#if defined(_WIN32)
void *host_win32_instance(void) { return NULL; }
#elif defined(__linux__)
int host_linux_vk_extensions(const char *const **names, uint32_t *n) { *names = NULL; *n = 0; return 0; }
int host_linux_vk_surface(void *window, void *instance, void *surface)
{
    (void)window;
    (void)instance;
    (void)surface;
    return 0;
}
#endif

void host_pump(uint32_t wait_ms)
{
    static const char *s_keys;
    static uint64_t s_from;
    static int s_at, s_scan, s_vk, s_held, s_end;
    int n = 0, now;
    if (!s_from) {
        s_from = host_ticks_ns();
        s_keys = getenv("FF7_KEYS");
        s_end = getenv("FF7_END") ? atoi(getenv("FF7_END")) : 0;
    }
    now = (int)((host_ticks_ns() - s_from) / 1000000);
    if (s_held && now >= s_at + 80) {
        hostc_key(s_vk, s_scan, 0);
        s_held = 0;
    }
    if (!s_held && s_keys && sscanf(s_keys, " %d %d %d %n", &s_at, &s_scan, &s_vk, &n) == 3 && now >= s_at) {
        hostc_key(s_vk, s_scan, 1);
        s_held = 1;
        s_keys += n + (s_keys[n] == ',');
    }
    if (s_end && now >= s_end)
        _Exit(0);
    if (wait_ms)
        host_sleep_ms(wait_ms < 50 ? wait_ms : 50);
}

void host_message_box(const char *text, const char *caption)
{
    fprintf(stderr, "%s: %s\n", caption ? caption : HOST_APP_NAME, text ? text : "");
}

/* In a check (check.h) there is a sound device: it asks for sound as the check's clock goes on, and
 * FF7_CHECK_WAV names a file that keeps it. */
static struct { host_audio_fn fn; void *user; int rate; double due; FILE *wav; uint32_t frames; } s_sound;

static void wav_head(void)
{
    uint32_t h[11] = { 0x46464952, 36, 0x45564157, 0x20746d66, 16, 0x20001, 0, 0, 0x100004, 0x61746164, 0 };
    h[1] += h[10] = s_sound.frames * 4;
    h[6] = (uint32_t)s_sound.rate;
    h[7] = h[6] * 4;
    fseek(s_sound.wav, 0, SEEK_SET);
    fwrite(h, 1, sizeof h, s_sound.wav);
    fseek(s_sound.wav, 0, SEEK_END);
}

static void sound_passing(double ticks)
{
    float lr[2 * 512];
    int16_t out[2 * 512];
    int n, i;
    for (s_sound.due += ticks * s_sound.rate / FF7_HZ; s_sound.fn && s_sound.due >= 1; s_sound.due -= n) {
        n = s_sound.due < 512 ? (int)s_sound.due : 512;
        s_sound.fn(lr, n, s_sound.user);
        for (i = 0; i < 2 * n; i++)
            out[i] = (int16_t)(lr[i] <= -1 ? -32768 : lr[i] >= 1 ? 32767 : lr[i] * 32767);
        if (s_sound.wav)
            fwrite(out, 4, (size_t)n, s_sound.wav);
        s_sound.frames += (uint32_t)n;
    }
}

int host_audio_open(int rate, host_audio_fn fn, void *user)
{
    const char *name = getenv("FF7_CHECK_WAV");
    if (!check_on())
        return 0;
    s_sound.fn = fn;
    s_sound.user = user;
    s_sound.rate = rate;
    if (name && name[0] && (s_sound.wav = fopen(name, "wb")) != NULL)
        wav_head();
    check_passing = sound_passing;
    return 1;
}

void host_audio_close(void)
{
    check_passing = NULL;
    if (s_sound.wav) {
        wav_head();
        fclose(s_sound.wav);
    }
    memset(&s_sound, 0, sizeof s_sound);
}

int host_pad_read(host_pad *p)
{
    memset(p, 0, sizeof *p);
    p->pov = -1;
    return 0;
}
int host_pad_read_at(int i, host_pad *p) { (void)i; return host_pad_read(p); }
int host_pad_there(int i) { (void)i; return 0; }
int host_pad_name(int i, char *buf, int n) { (void)i; (void)buf; (void)n; return 0; }
int host_pad_kind(int i) { (void)i; return HOST_PAD_XBOX; }
int host_pad_rumble(int i, int on) { (void)i; (void)on; return 0; }
