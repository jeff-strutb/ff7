/* host_common.c: what every host shares: the event queue between the main thread and the game's,
 * what is known of the window, and the search for the game's data. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "host_common.h"

/* ---- the event queue --------------------------------------------------------------- */
#define QMAX 1024
static host_event  s_q[QMAX];
static int         s_head, s_count;
static host_mutex *s_m;
static host_cond  *s_c;
static uintptr_t   s_main;
static int         s_stand;               /* under s_m */
static uint64_t    s_stood;

void hostc_init(void)
{
    if (s_m)
        return;
    s_m = host_mutex_new();
    s_c = host_cond_new();
    s_main = host_thread_self();
}

int hostc_on_main(void) { return host_thread_self() == s_main; }

static int moved(const host_event *e)
{
    return (e->type == HOST_EV_TOUCH && e->phase == HOST_TOUCH_MOVE) || (e->type == HOST_EV_POINT && !e->down);
}

void hostc_push(const host_event *e)
{
    host_mutex_lock(s_m);
    /* where a finger or the mouse is now takes the place of where it was, so that the way there does
     * not fill the queue while the game loads */
    if (moved(e)) {
        int i;
        for (i = s_count - 1; i >= 0 && moved(&s_q[(s_head + i) % QMAX]); i--) {
            host_event *was = &s_q[(s_head + i) % QMAX];
            if (was->type == e->type && was->id == e->id) {
                *was = *e;
                host_mutex_unlock(s_m);
                return;
            }
        }
    }
    if (s_count == QMAX) {
        s_head = (s_head + 1) % QMAX;
        s_count--;
    }
    s_q[(s_head + s_count++) % QMAX] = *e;
    host_cond_broadcast(s_c);
    host_mutex_unlock(s_m);
}

static int pop(host_event *ev)            /* under s_m */
{
    if (!s_count)
        return 0;
    *ev = s_q[s_head];
    s_head = (s_head + 1) % QMAX;
    s_count--;
    return 1;
}

int host_poll_event(host_event *ev, uint32_t wait_ms)
{
    uint64_t end = host_ticks_ns() + (uint64_t)wait_ms * 1000000u, now;
    int main_thread = hostc_on_main(), got;
    for (;;) {
        uint32_t left = wait_ms;
        if (wait_ms && wait_ms != 0xFFFFFFFFu) {
            now = host_ticks_ns();
            left = now < end ? (uint32_t)((end - now + 999999u) / 1000000u) : 0;
        }
        if (main_thread) {
            /* what is queued already does not wait for more */
            host_mutex_lock(s_m);
            got = s_count;
            host_mutex_unlock(s_m);
            host_pump(got ? 0 : left);
        }
        host_mutex_lock(s_m);
        got = pop(ev);
        if (!got && !main_thread && left) {
            host_cond_wait(s_c, s_m, left);
            got = pop(ev);
        }
        if (!got && !main_thread && s_stand) {        /* the app is not in front: nothing goes on */
            uint64_t from = host_ticks_ns();
            while (s_stand && !(got = pop(ev)))
                host_cond_wait(s_c, s_m, 0xFFFFFFFFu);
            __atomic_add_fetch(&s_stood, host_ticks_ns() - from, __ATOMIC_ACQ_REL);
        }
        host_mutex_unlock(s_m);
        if (got)
            return 1;
        if (!left)
            return 0;
    }
}

void hostc_stand(int on)
{
    host_mutex_lock(s_m);
    s_stand = on;
    host_cond_broadcast(s_c);
    host_mutex_unlock(s_m);
}

uint64_t hostc_stood_ns(void) { return __atomic_load_n(&s_stood, __ATOMIC_ACQUIRE); }

void hostc_key(int vk, int scan, int down)
{
    host_event e;
    memset(&e, 0, sizeof e);
    e.type = HOST_EV_KEY;
    e.vk = vk;
    e.scan = scan;
    e.down = down;
    hostc_push(&e);
}

/* a character that writes something: no control code, half of a pair, or a key of Apple's private ones */
int hostc_writes(int ch)
{
    return (ch >= 0x20 && ch < 0x7F) || (ch >= 0xA0 && ch < 0xD800) || (ch >= 0xF900 && ch < 0xFFF0);
}

void hostc_char(int ch)
{
    host_event e;
    memset(&e, 0, sizeof e);
    e.type = HOST_EV_CHAR;
    e.ch = ch;
    hostc_push(&e);
}

void hostc_focus(int gained)
{
    host_event e;
    memset(&e, 0, sizeof e);
    e.type = HOST_EV_FOCUS;
    e.down = gained;
    hostc_push(&e);
}

void hostc_close(void)
{
    host_event e;
    memset(&e, 0, sizeof e);
    e.type = HOST_EV_CLOSE;
    hostc_push(&e);
}

void hostc_touch(int id, int phase, float x, float y)
{
    host_event e;
    memset(&e, 0, sizeof e);
    e.type = HOST_EV_TOUCH;
    e.id = id;
    e.phase = phase;
    e.x = x;
    e.y = y;
    hostc_push(&e);
}

void hostc_text(int ch)
{
    host_event e;
    memset(&e, 0, sizeof e);
    e.type = HOST_EV_TEXT;
    e.ch = ch;
    hostc_push(&e);
}

void hostc_back(void)
{
    host_event e;
    memset(&e, 0, sizeof e);
    e.type = HOST_EV_BACK;
    e.down = 1;
    hostc_push(&e);
}

static int s_cursor;
void hostc_cursor(int on) { __atomic_store_n(&s_cursor, on != 0, __ATOMIC_RELEASE); }
int  hostc_cursor_on(void) { return __atomic_load_n(&s_cursor, __ATOMIC_ACQUIRE); }

void hostc_point(float x, float y, int pressed)
{
    host_event e;
    if (!hostc_cursor_on())
        return;
    memset(&e, 0, sizeof e);
    e.type = HOST_EV_POINT;
    e.down = pressed;
    e.x = x;
    e.y = y;
    hostc_push(&e);
}

int hostc_pov(unsigned b)
{
    static const int ang[3][3] = { { 22500, 27000, 31500 }, { 18000, -1, 0 }, { 13500, 9000, 4500 } };
    int u = b >> 12 & 1, r = b >> 13 & 1, d = b >> 14 & 1, l = b >> 15 & 1;
    return ang[r - l + 1][u - d + 1];
}

/* ---- the window as it is now --------------------------------------------------------- */
static uint64_t s_size;                   /* w << 32 | h, so that the two change together */
static void *s_handle;
static int s_visible, s_full;
static int s_mhz = 60000;                 /* thousandths of a hertz */

void  hostc_handle(void *h) { __atomic_store_n(&s_handle, h, __ATOMIC_RELEASE); }
void *host_window_handle(void) { return __atomic_load_n(&s_handle, __ATOMIC_ACQUIRE); }

void hostc_size(int w, int h)
{
    if (w > 0 && h > 0)
        __atomic_store_n(&s_size, (uint64_t)(uint32_t)w << 32 | (uint32_t)h, __ATOMIC_RELEASE);
}

void hostc_get_size(int *w, int *h)
{
    uint64_t s = __atomic_load_n(&s_size, __ATOMIC_ACQUIRE);
    *w = (int)(s >> 32);
    *h = (int)(uint32_t)s;
}

void hostc_visible(int on) { __atomic_store_n(&s_visible, on, __ATOMIC_RELEASE); }
int  host_window_visible(void) { return __atomic_load_n(&s_visible, __ATOMIC_ACQUIRE); }
void hostc_full(int on) { __atomic_store_n(&s_full, on, __ATOMIC_RELEASE); }
int  host_is_fullscreen(void) { return __atomic_load_n(&s_full, __ATOMIC_ACQUIRE); }

void hostc_refresh(double hz)
{
    __atomic_store_n(&s_mhz, hz > 1 ? (int)(hz * 1000 + 0.5) : 60000, __ATOMIC_RELEASE);
}

double host_refresh_hz(void) { return __atomic_load_n(&s_mhz, __ATOMIC_ACQUIRE) / 1000.0; }

/* four fifths of the room high, 16:9 when there is the width for it */
void hostc_first_size(int room_w, int room_h, int *w, int *h)
{
    *h = room_h * 4 / 5;
    *w = *h * 16 / 9;
    if (*w > room_w * 9 / 10)
        *w = room_w * 9 / 10;
    if (*w < 1)
        *w = 1;
    if (*h < 1)
        *h = 1;
}

int hostc_env_size(int *w, int *h)
{
    const char *e = getenv("FF7_WINDOW");
    return e && sscanf(e, "%dx%d", w, h) == 2 && *w > 0 && *h > 0;
}

int hostc_env_on(const char *name)
{
    const char *e = getenv(name);
    return e && e[0] == '1';
}

/* ---- the game's data ------------------------------------------------------------------- */
static char s_data[1024];

const char *host_game_dir(void) { return s_data; }

static int is_dir(const char *p)
{
    struct stat st;
    return stat(p, &st) == 0 && (st.st_mode & S_IFMT) == S_IFDIR;
}

/* dir/name as a folder, its name in the letters the disc or an install may have it in */
static int sub_dir(char *out, size_t cap, const char *dir, const char *name, const char *upper, const char *title)
{
    const char *n[3];
    int i;
    n[0] = name;
    n[1] = upper;
    n[2] = title;
    for (i = 0; i < 3; i++) {
        int k = snprintf(out, cap, "%s/%s", dir, n[i]);
        if (k > 0 && (size_t)k < cap && is_dir(out))
            return 1;
    }
    return 0;
}

static int is_data(const char *dir)
{
    char p[1100];
    return sub_dir(p, sizeof p, dir, "field", "FIELD", "Field");
}

void hostc_find_data(const char *const *beside, int n)
{
    const char *e = getenv("FF7_DATA");
    char p[1024];
    size_t k;
    int i;
    s_data[0] = 0;
    if (e && e[0]) {
        /* what the player named is the one, right or wrong: the check at the start names it.
           The install's own folder, with data in it, will do too. */
        if (!is_data(e) && sub_dir(p, sizeof p, e, "data", "DATA", "Data"))
            e = p;
        snprintf(s_data, sizeof s_data, "%s", e);
        for (k = strlen(s_data); k > 1 && s_data[k - 2] != ':' && (s_data[k - 1] == '/' || s_data[k - 1] == '\\'); k--)
            s_data[k - 1] = 0;
        return;
    }
    for (i = 0; i < n; i++)
        if (beside[i] && sub_dir(p, sizeof p, beside[i], "data", "DATA", "Data") && is_data(p)) {
            snprintf(s_data, sizeof s_data, "%s", p);
            return;
        }
    if (is_data("build/native/data"))
        snprintf(s_data, sizeof s_data, "build/native/data");
}
