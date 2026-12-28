/* phone.c: what host/ios and host/android share: the window that comes and goes, the game that stands
 * still while the player is elsewhere, and the keys of a keyboard.
 *
 * The system takes the window away when the app leaves the screen, and must not have it back before
 * the renderer has let go of it. So the thread that draws takes it for each picture (host_window_take)
 * and gives it back; one that is gone it sees as NULL, and only that lets phone_window_go return. The
 * game then waits in host_poll_event. An app that is only covered (a call, the system's own panels)
 * keeps its window, and its last picture stays. */
#include <stdio.h>
#include <string.h>

#include "phone.h"

static host_mutex *s_m;
static host_cond *s_c;
static void *s_win;                       /* NULL: the app is not on the screen */
static void *s_got;                       /* what the thread that draws was given last */
static int s_seen = 1;                    /* and it has given that back, which was none */
static int s_front;
static int s_over;
static int s_busy;                        /* threads whose work the graphics card has (host_gpu_take) */

void phone_init(void)
{
    if (!s_m) {
        s_m = host_mutex_new();
        s_c = host_cond_new();
    }
}

/* under s_m. A game that has not yet seen its window go is let on until it has */
static void stand(void) { hostc_stand(!s_front && (s_win || s_seen)); }

void phone_window_come(void *w)
{
    host_mutex_lock(s_m);
    s_win = w;
    hostc_handle(w);
    hostc_visible(1);
    stand();
    host_cond_broadcast(s_c);
    host_mutex_unlock(s_m);
}

int phone_window_go(uint32_t ms)
{
    int seen;
    uint64_t end = host_ticks_ns() + (uint64_t)ms * 1000000u, now;
    host_mutex_lock(s_m);
    s_win = NULL;
    hostc_handle(NULL);
    s_seen = s_seen && !s_got;
    stand();
    while ((!s_seen || s_busy) && (now = host_ticks_ns()) < end)
        host_cond_wait(s_c, s_m, (uint32_t)((end - now + 999999u) / 1000000u));
    seen = s_seen && !s_busy;
    if (seen)
        hostc_visible(0);
    host_mutex_unlock(s_m);
    return seen;
}

void *host_window_take(void)
{
    void *w;
    host_mutex_lock(s_m);
    w = s_got = s_win;
    s_seen = 0;
    host_mutex_unlock(s_m);
    return w;
}

void host_window_give(void)
{
    host_mutex_lock(s_m);
    s_seen = s_got == NULL;
    if (s_seen && !s_win)
        hostc_visible(0);
    stand();
    host_cond_broadcast(s_c);
    host_mutex_unlock(s_m);
}

int host_gpu_take(void)
{
    int there;
    host_mutex_lock(s_m);
    while (!s_win && !s_over)
        host_cond_wait(s_c, s_m, 0xFFFFFFFFu);
    there = s_win != NULL;
    s_busy += there;
    host_mutex_unlock(s_m);
    return there;
}

void phone_end(void)
{
    host_mutex_lock(s_m);
    s_over = 1;
    host_cond_broadcast(s_c);
    host_mutex_unlock(s_m);
}

void host_gpu_give(void)
{
    host_mutex_lock(s_m);
    s_busy--;
    host_cond_broadcast(s_c);
    host_mutex_unlock(s_m);
}

void phone_front(int on)
{
    host_mutex_lock(s_m);
    if (on != s_front) {
        s_front = on;
        if (!on)
            phone_keys_up();
        hostc_focus(on);                  /* (queued first: the game has it before it waits) */
        stand();
    }
    host_mutex_unlock(s_m);
}

int phone_in_front(void)
{
    int on;
    host_mutex_lock(s_m);
    on = s_front;
    host_mutex_unlock(s_m);
    return on;
}

/* ---- the screen ----------------------------------------------------------------------- */
static float s_scale = 1;
static int s_inset[4];

void phone_measure(float scale, const int inset[4])
{
    int i;
    __atomic_store(&s_scale, &scale, __ATOMIC_RELAXED);
    for (i = 0; i < 4; i++)
        __atomic_store_n(&s_inset[i], inset[i], __ATOMIC_RELAXED);
}

int host_touch(float *scale, int inset[4])
{
    int i;
    if (scale)
        __atomic_load(&s_scale, scale, __ATOMIC_RELAXED);
    for (i = 0; inset && i < 4; i++)
        inset[i] = __atomic_load_n(&s_inset[i], __ATOMIC_RELAXED);
    return 1;
}

/* the system gives the app its part of the screen, and there is no mouse's arrow to show */
int  host_window_open(const char *title) { (void)title; return 1; }
void host_window_close(void) {}
void host_fullscreen(int on) { (void)on; }
void host_cursor(int on) { (void)on; }

/* the system's own thread does the pumping: this one has nothing to do but wait for the game's end */
void host_pump(uint32_t wait_ms) { host_sleep_ms(wait_ms == 0xFFFFFFFFu ? 1000 : wait_ms); }

/* ---- a keyboard ------------------------------------------------------------------------- */
static uint8_t s_held[256];               /* by DirectInput number: its virtual key */

static int dik_of(int vk)
{
    static const uint8_t letter[26] = { 0x1E, 0x30, 0x2E, 0x20, 0x12, 0x21, 0x22, 0x23, 0x17, 0x24, 0x25, 0x26, 0x32,
                                        0x31, 0x18, 0x19, 0x10, 0x13, 0x1F, 0x14, 0x16, 0x2F, 0x11, 0x2D, 0x15, 0x2C };
    static const uint8_t number_pad[16] = { 0x52, 0x4F, 0x50, 0x51, 0x4B, 0x4C, 0x4D, 0x47, 0x48, 0x49,
                                            0x37, 0x4E, 0, 0x4A, 0x53, 0xB5 };
    static const uint8_t other[][2] = {
        { 0x1B, 0x01 }, { 0x0D, 0x1C }, { 0x20, 0x39 }, { 0x09, 0x0F }, { 0x08, 0x0E },
        { 0x25, 0xCB }, { 0x26, 0xC8 }, { 0x27, 0xCD }, { 0x28, 0xD0 },
        { 0x10, 0x2A }, { 0x11, 0x1D }, { 0x12, 0x38 },
        { 0xC0, 0x29 }, { 0xBD, 0x0C }, { 0xBB, 0x0D }, { 0xDB, 0x1A }, { 0xDD, 0x1B }, { 0xDC, 0x2B },
        { 0xBA, 0x27 }, { 0xDE, 0x28 }, { 0xBC, 0x33 }, { 0xBE, 0x34 }, { 0xBF, 0x35 },
        { 0x24, 0xC7 }, { 0x21, 0xC9 }, { 0x23, 0xCF }, { 0x22, 0xD1 }, { 0x2D, 0xD2 }, { 0x2E, 0xD3 },
        { 0x7A, 0x57 }, { 0x7B, 0x58 },
    };
    size_t i;
    if (vk >= 'A' && vk <= 'Z')
        return letter[vk - 'A'];
    if (vk >= '1' && vk <= '9')
        return 0x02 + vk - '1';
    if (vk == '0')
        return 0x0B;
    if (vk >= 0x60 && vk <= 0x6F)
        return number_pad[vk - 0x60];
    if (vk >= 0x70 && vk <= 0x79)
        return 0x3B + vk - 0x70;
    for (i = 0; i < sizeof other / sizeof other[0]; i++)
        if (other[i][0] == vk)
            return other[i][1];
    return 0;
}

void phone_key(int vk, int dik, int down)
{
    if (!dik)
        dik = dik_of(vk);
    host_mutex_lock(s_m);
    if (dik > 0 && dik < 256 && (s_held[dik] != 0) != (down != 0)) {      /* (not the key's own repeat) */
        s_held[dik] = down ? (uint8_t)vk : 0;
        hostc_key(vk, dik, down != 0);
    }
    host_mutex_unlock(s_m);
}

void phone_keys_up(void)
{
    int i;
    host_mutex_lock(s_m);
    for (i = 0; i < 256; i++)
        if (s_held[i]) {
            hostc_key(s_held[i], i, 0);
            s_held[i] = 0;
        }
    host_mutex_unlock(s_m);
}

void phone_sound(float *to, int frames)
{
    static int silent = -1, n;
    static float most;
    int i;
    if (silent < 0)
        silent = hostc_env_on("FF7_SILENT");
    if (!silent)
        return;
    for (i = 0; i < frames * 2; i++) {
        float v = to[i] < 0 ? -to[i] : to[i];
        if (v > most)
            most = v;
        to[i] = 0;
    }
    if ((n += frames) >= 220500) {
        fprintf(stderr, "host: sound: %d frames, the loudest %.3f\n", n, most);
        n = 0;
        most = 0;
    }
}
