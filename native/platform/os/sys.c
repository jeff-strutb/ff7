/* sys.c: the clock, messages, and the settings the original kept in the registry. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "os.h"
#include "os_int.h"
#include "quick_io.h"
#include "ahead.h"

/* ---- the clock ------------------------------------------------------------------------- */
static uint64_t since_start(void)
{
    static uint64_t s_from;               /* small numbers, so that the game's doubles keep every one */
    uint64_t now = host_ticks_ns(), from = __atomic_load_n(&s_from, __ATOMIC_RELAXED);
    if (!from) {
        from = now > 1000000000u ? now - 1000000000u : 1;
        if (!__atomic_compare_exchange_n(&s_from, &(uint64_t){ 0 }, from, 0, __ATOMIC_RELAXED, __ATOMIC_RELAXED))
            from = __atomic_load_n(&s_from, __ATOMIC_RELAXED);
    }
    return now - from;
}

uint64_t ff7_now_ns(void)
{
    if (check_on())
        return check_now_ns();
    return since_start();
}

/* The game's own clock stands still while the pause menu is open, and goes on from where it was when
 * a quick save is loaded. */
static uint64_t s_ahead;                         /* a step is done over (ahead.cpp): the time it had, or 0 */
static uint64_t s_behind, s_held;                /* game's = now - behind; held: when it was stopped */

uint64_t ff7_game_ns(void)
{
    uint64_t held = __atomic_load_n(&s_held, __ATOMIC_ACQUIRE);
    if (s_ahead)
        return s_ahead;
    return (held ? held : ff7_now_ns()) - __atomic_load_n(&s_behind, __ATOMIC_ACQUIRE);
}

void os_clock_ahead(uint64_t ns) { s_ahead = ns; }

void ff7_clock_hold(int on)
{
    if (on && !s_held)
        __atomic_store_n(&s_held, ff7_now_ns(), __ATOMIC_RELEASE);
    else if (!on && s_held) {
        __atomic_store_n(&s_behind, s_behind + (ff7_now_ns() - s_held), __ATOMIC_RELEASE);
        __atomic_store_n(&s_held, 0, __ATOMIC_RELEASE);
    }
}

void os_clock_quick(quick_io *q)
{
    uint64_t t = ff7_game_ns();
    quick_bytes(q, &t, sizeof t);
    if (!q->saving)
        s_behind = (s_held ? s_held : ff7_now_ns()) - t;
}

/* ---- messages ----------------------------------------------------------------------------- */
void ff7_log(const char *fmt, ...)
{
    static int s_on = -1;
    char line[2048];
    va_list a;
    size_t n;
    if (s_on < 0) {
        const char *e = getenv("FF7_LOG");
        s_on = e && e[0] && e[0] != '0';
    }
    if (!s_on)
        return;
    va_start(a, fmt);
    vsnprintf(line, sizeof line, fmt, a);
    va_end(a);
    n = strlen(line);
    while (n && (line[n - 1] == '\n' || line[n - 1] == '\r' || line[n - 1] == ' '))
        line[--n] = 0;                    /* the game ends its own with a new line, some with a space too */
    if (n)
        fprintf(stderr, "ff7: %s\n", line);
}

void ff7_die(const char *fmt, ...)
{
    static int s_dying;
    char text[2048];
    va_list a;
    va_start(a, fmt);
    vsnprintf(text, sizeof text, fmt, a);
    va_end(a);
    fprintf(stderr, "ff7: %s\n", text);
    fflush(NULL);
    if (!__atomic_exchange_n(&s_dying, 1, __ATOMIC_ACQ_REL))
        host_message_box(text, HOST_APP_NAME);
    _Exit(1);
}

/* ---- settings -------------------------------------------------------------------------------
 * ff7.cfg: a line for each, name=value. Lines that say something else stay as they are. */
#define LINES 256
static char       *s_line[LINES];
static int         s_lines, s_read;
static host_mutex *s_lock;

static void cfg_path(char *out, size_t cap) { snprintf(out, cap, "%s/ff7.cfg", host_save_dir()); }

static void enter(void)
{
    host_mutex *m = __atomic_load_n(&s_lock, __ATOMIC_ACQUIRE);
    if (!m) {
        host_mutex *none = NULL;
        m = host_mutex_new();
        if (!__atomic_compare_exchange_n(&s_lock, &none, m, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
            host_mutex_free(m);
            m = none;
        }
    }
    host_mutex_lock(m);
    if (!s_read) {
        char p[1100], l[512];
        FILE *f;
        s_read = 1;
        cfg_path(p, sizeof p);
        f = fopen(p, "r");
        while (f && s_lines < LINES && fgets(l, sizeof l, f)) {
            l[strcspn(l, "\r\n")] = 0;
            s_line[s_lines] = (char *)malloc(strlen(l) + 1);
            strcpy(s_line[s_lines++], l);
        }
        if (f)
            fclose(f);
    }
}

static int find(const char *name)         /* the line that sets it, or -1 */
{
    size_t n = strlen(name);
    int i;
    for (i = s_lines - 1; i >= 0; i--) {
        const char *l = s_line[i];
        while (*l == ' ')
            l++;
        if (!strncmp(l, name, n)) {
            l += n;
            while (*l == ' ')
                l++;
            if (*l == '=')
                return i;
        }
    }
    return -1;
}

int ff7_setting(const char *name, int fallback)
{
    int i, v = fallback;
    enter();
    i = find(name);
    if (i >= 0) {
        const char *t = strchr(s_line[i], '=') + 1;
        char *end;
        long n = strtol(t, &end, 0);
        if (end != t)
            v = (int)n;
    }
    host_mutex_unlock(s_lock);
    return v;
}

void ff7_setting_put(const char *name, int value)
{
    ahead_bar();
    char l[512], p[1100], tmp[1110];
    FILE *f;
    int i;
    snprintf(l, sizeof l, "%s=%d", name, value);
    enter();
    i = find(name);
    if (i >= 0 && !strcmp(s_line[i], l)) {
        host_mutex_unlock(s_lock);
        return;
    }
    if (i < 0 && s_lines < LINES)
        i = s_lines++;
    if (i >= 0) {
        free(s_line[i]);
        s_line[i] = (char *)malloc(strlen(l) + 1);
        strcpy(s_line[i], l);
        cfg_path(p, sizeof p);
        snprintf(tmp, sizeof tmp, "%s.new", p);
        f = fopen(tmp, "w");              /* whole or not at all */
        if (f) {
            int bad = 0;
            for (i = 0; i < s_lines; i++)
                bad |= fprintf(f, "%s\n", s_line[i]) < 0;
            bad |= fclose(f) != 0;
            if (bad || !host_rename(tmp, p)) {
                ff7_log("settings: %s was not written", p);
                remove(tmp);
            }
        } else {
            ff7_log("settings: %s cannot be written", tmp);
        }
    }
    host_mutex_unlock(s_lock);
}
