/* check.c: a run that plays itself (include/check.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ahead.h"
#include "check.h"
#include "dev.h"
#include "host.h"
#include "ja_field.h"
#include "language.h"
#include "os.h"
#include "png.h"
#include "rdr.h"

typedef struct line { uint32_t at; int what, scan, vk; char name[200]; } line;
enum { KEY_DOWN, KEY_UP, SHOT, DRAWS, ASK, WAIT, QUIT, QUICK_SAVE, QUICK_LOAD, PAD_IN, PAD_OUT, PAD_DOWN, PAD_UP, TOUCH_DOWN, TOUCH_MOVE, TOUCH_UP, POINT, CLICK,
       WINDOWS, LANGUAGE, TYPE };
static line *s_line;
static int s_lines, s_next;
int check_quick;
static uint64_t s_now;

static const struct { const char *name; int scan, vk; } key_of[] = {
    { "enter", 28, 13 }, { "esc", 1, 27 }, { "space", 57, 32 }, { "up", 200, 38 }, { "down", 208, 40 },
    { "left", 203, 37 }, { "right", 205, 39 }, { "insert", 210, 45 }, { "delete", 211, 46 },
    { "home", 199, 36 }, { "end", 207, 35 }, { "pageup", 201, 33 }, { "pagedown", 209, 34 },
    { "ok", 156, 13 }, { "cancel", 82, 96 }, { "menu", 78, 107 }, { "switch", 83, 110 }, { "assist", 74, 109 },
    { "start", 76, 101 }, { "p", 25, 'P' }, { "z", 44, 'Z' }, { "x", 45, 'X' }, { "g", 34, 'G' },
    { "ctrl", 29, 17 }, { "tab", 15, 9 }, { "q", 16, 'Q' }, { "backspace", 14, 8 }, { "capslock", 58, 20 }, { "f11", 87, 122 }, { "pause", 1, 27 }, { "f1", 59, 112 }, { "f5", 63, 116 }, { "f9", 67, 120 },
};

/* the buttons of the controller that a script connects, in the order of host.h's bits; then the left stick's ways */
static const char *const button_of[] = { "a", "b", "x", "y", "lb", "rb", "view", "menu", "l3", "r3", "lt", "rt",
                                         "up", "right", "down", "left", "walkup", "walkright", "walkdown", "walkleft" };
static unsigned s_pad;
static int s_pad_there, s_pad_kind;
int check_pad_kind(void) { return s_pad_kind; }
int check_pad(int i, host_pad *p)
{
    memset(p, 0, sizeof *p);
    p->pov = -1;
    if (i || !s_pad_there)
        return 0;
    p->buttons = s_pad & 0xffff;
    p->x = (float)(int)(s_pad >> 17 & 1) - (float)(int)(s_pad >> 19 & 1);
    p->y = (float)(int)(s_pad >> 18 & 1) - (float)(int)(s_pad >> 16 & 1);
    return 1;
}

static void add(uint32_t at, int what, int scan, int vk, const char *name)
{
    int i;
    s_line = (line *)realloc(s_line, (size_t)(s_lines + 1) * sizeof *s_line);
    for (i = s_lines++; i > 0 && s_line[i - 1].at > at; i--)
        s_line[i] = s_line[i - 1];
    memset(&s_line[i], 0, sizeof *s_line);
    s_line[i].at = at;
    s_line[i].what = what;
    s_line[i].scan = scan;
    s_line[i].vk = vk;
    snprintf(s_line[i].name, sizeof s_line[i].name, "%s", name);
}

static int read_script(const char *path)
{
    char text[512], what[32], name[200], more[32];
    uint32_t at = 0;
    FILE *f = fopen(path, "r");
    if (!f)
        ff7_die("FF7_CHECK: there is no %s", path);
    while (fgets(text, sizeof text, f)) {
        const char *p = text + (text[0] == '+');
        unsigned t, i, n;
        name[0] = more[0] = 0;
        if (sscanf(p, "%u %31s %199s %31s", &t, what, name, more) < 2)
            continue;
        at = p == text ? t : at + t;
        if (!strcmp(what, "ask"))
            add(at, ASK, 0, 0, strstr(p, "ask") + 3);
        else if (!strcmp(what, "wait"))
            add(at, WAIT, 0, 0, name);
        else if (!strcmp(what, "shot"))
            add(at, SHOT, 0, 0, name);
        else if (!strcmp(what, "draws"))
            add(at, DRAWS, 0, 0, name);
        else if (!strcmp(what, "windows"))
            add(at, WINDOWS, 0, 0, name);
        else if (!strcmp(what, "language"))
            add(at, LANGUAGE, atoi(name), 0, "");
        else if (!strcmp(what, "type"))
            add(at, TYPE, 0, 0, strstr(p, "type") + 5);
        else if (!strcmp(what, "quit"))
            add(at, QUIT, 0, 0, "");
        else if (!strcmp(what, "quicksave") || !strcmp(what, "quickload"))
            add(at, what[5] == 's' ? QUICK_SAVE : QUICK_LOAD, 0, 0, "");
        else if (!strcmp(what, "padin") || !strcmp(what, "padout"))
            add(at, what[3] == 'i' ? PAD_IN : PAD_OUT, atoi(name), 0, "");
        else if (!strcmp(what, "pad")) {
            for (i = 0; i < sizeof button_of / sizeof button_of[0] && strcmp(button_of[i], name); i++)
                ;
            if (i == sizeof button_of / sizeof button_of[0])
                ff7_die("FF7_CHECK: no button is called %s", name);
            add(at, PAD_DOWN, (int)i, 0, name);
            add(at + (more[0] ? (unsigned)atoi(more) : 6), PAD_UP, (int)i, 0, name);
        } else if (!strcmp(what, "touch")) {
            int x = 0, y = 0, id = 1, long_ = 6;
            sscanf(strstr(p, "touch") + 5, "%d %d %d %d", &x, &y, &long_, &id);
            snprintf(name, sizeof name, "%d", id);
            add(at, TOUCH_DOWN, x, y, name);
            add(at + (unsigned)long_, TOUCH_UP, x, y, name);
        } else if (!strcmp(what, "drag")) {
            int x0 = 0, y0 = 0, x1 = 0, y1 = 0, n0 = 20, hold = 0, id = 1, k;
            sscanf(strstr(p, "drag") + 4, "%d %d %d %d %d %d %d", &x0, &y0, &x1, &y1, &n0, &hold, &id);
            n0 = n0 < 1 ? 1 : n0;
            snprintf(name, sizeof name, "%d", id);
            add(at, TOUCH_DOWN, x0, y0, name);
            for (k = 1; k <= n0; k++)
                add(at + (unsigned)k, TOUCH_MOVE, x0 + (x1 - x0) * k / n0, y0 + (y1 - y0) * k / n0, name);
            add(at + (unsigned)(n0 + hold + 1), TOUCH_UP, x1, y1, name);
        } else if (!strcmp(what, "point") || !strcmp(what, "click"))
            add(at, what[0] == 'p' ? POINT : CLICK, atoi(name), atoi(more), "");
        else if (!strcmp(what, "key") || !strcmp(what, "hold")) {
            n = more[0] ? (unsigned)atoi(more) : 6;
            for (i = 0; i < sizeof key_of / sizeof key_of[0] && strcmp(key_of[i].name, name); i++)
                ;
            if (i == sizeof key_of / sizeof key_of[0])
                ff7_die("FF7_CHECK: no key is called %s", name);
            add(at, KEY_DOWN, key_of[i].scan, key_of[i].vk, name);
            add(at + n, KEY_UP, key_of[i].scan, key_of[i].vk, name);
        } else
            ff7_die("FF7_CHECK: %s", text);
    }
    fclose(f);
    return 1;
}

int check_on(void)
{
    static int s_on = -1;
    if (s_on < 0) {
        const char *e = getenv("FF7_CHECK");
        s_on = e && e[0] ? read_script(e) : 0;
    }
    return s_on;
}

/* each look takes two microseconds, so that a loop that waits for the clock ends */
uint64_t check_now_ns(void) { return __atomic_add_fetch(&s_now, 2000, __ATOMIC_RELAXED); }
uint64_t check_clock(void) { return __atomic_load_n(&s_now, __ATOMIC_RELAXED); }
void check_clock_set(uint64_t ns) { __atomic_store_n(&s_now, ns, __ATOMIC_RELAXED); }
void (*check_passing)(double);
void check_pass(double ticks)
{
    __atomic_add_fetch(&s_now, (uint64_t)(ticks * 1e9 / FF7_HZ), __ATOMIC_RELAXED);
    if (check_passing)
        check_passing(ticks);
}

static void shot(const char *name)
{
    int w, h;
    uint8_t *px;
    rdr_target(&w, &h);
    px = (uint8_t *)malloc((size_t)w * (size_t)h * 4);
    if (px && rdr_read(px, w, h) && png_write(name, px, w, h, w * 4, PNG_RGBA))
        fprintf(stderr, "check: %u %s\n", gfx_ticks(), name);
    else
        fprintf(stderr, "check: %u no picture for %s\n", gfx_ticks(), name);
    free(px);
}

void check_texture(uint32_t id, const uint8_t *rgba, int w, int h)
{
    const char *dir = getenv("FF7_CHECK_TEX");
    char name[400];
    if (!check_on() || !dir)
        return;
    snprintf(name, sizeof name, "%s/%u.png", dir, id);
    png_write(name, rgba, w, h, w * 4, PNG_RGBA);
}

/* the field asks for what a script would: ask REQUEST VALUE [X Y TRIANGLE [EXTRA]] */
static int s_ask[6], s_asking, s_waiting, s_waited;
static uint32_t s_late;
static double s_still;                     /* ticks the pause menu has been open: the script goes on meanwhile */
void check_still(double ticks) { s_still += ticks; }

void check_frame(void)
{
    static uint32_t s_last;                /* a step that came late was not shown, and did not come here */
    uint32_t passed = gfx_ticks() - s_last;
    int idle;
    if (!check_on())
        return;
    s_last += passed;
    idle = check_idle();
    if (s_asking && check_ask(s_ask)) {
        ahead_bar();                       /* the game's memory was written to between two steps */
        s_asking = 0;
    }
    if (s_waiting) {                       /* what comes after a wait is that much later */
        if (++s_waited < s_waiting && (s_asking || !idle)) {
            s_late += passed;
            return;
        }
        if (s_waited >= s_waiting)
            fprintf(stderr, "check: %u still busy after %d\n", gfx_ticks(), s_waited);
        s_waiting = s_waited = 0;
    }
    while (s_next < s_lines && !s_waiting && s_line[s_next].at + s_late <= gfx_ticks() + (uint32_t)s_still) {
        const line l = s_line[s_next++];
        host_event e;
        memset(&e, 0, sizeof e);
        switch (l.what) {
        case SHOT:
            shot(l.name);
            break;
        case DRAWS:
            gfx_list(l.name);
            break;
        case ASK:
            memset(s_ask, 0, sizeof s_ask);
            sscanf(l.name, "%d %d %d %d %d %d", &s_ask[0], &s_ask[1], &s_ask[2], &s_ask[3], &s_ask[4], &s_ask[5]);
            s_asking = 1;
            break;
        case WINDOWS:
            ja_note_windows(l.name);
            break;
        case LANGUAGE:
            language_choose(l.scan);
            break;
        case TYPE:                       /* as a keyboard gives it, in UTF-8 */
            for (const unsigned char *t = (const unsigned char *)l.name; *t >= 32;) {
                int n = *t < 0x80 ? 1 : *t < 0xE0 ? 2 : 3;
                e.type = HOST_EV_CHAR;
                e.ch = n == 1 ? *t : n == 2 ? (t[0] & 31) << 6 | (t[1] & 63) : (t[0] & 15) << 12 | (t[1] & 63) << 6 | (t[2] & 63);
                ff7_event(&e);
                t += n;
            }
            break;
        case QUICK_SAVE:
        case QUICK_LOAD:
            check_quick = l.what == QUICK_SAVE ? 1 : 2;
            break;
        case PAD_IN:
        case PAD_OUT:
            s_pad_there = l.what == PAD_IN;
            s_pad_kind = l.scan;
            break;
        case PAD_DOWN:
            s_pad |= 1u << l.scan;
            break;
        case PAD_UP:
            s_pad &= ~(1u << l.scan);
            break;
        case TOUCH_DOWN:
        case TOUCH_MOVE:
        case TOUCH_UP:
        case POINT:
        case CLICK:
            e.type = l.what == POINT || l.what == CLICK ? HOST_EV_POINT : HOST_EV_TOUCH;
            e.phase = l.what == TOUCH_UP ? HOST_TOUCH_UP : l.what == TOUCH_MOVE ? HOST_TOUCH_MOVE : HOST_TOUCH_DOWN;
            e.down = l.what == CLICK;
            e.id = atoi(l.name);
            e.x = (float)l.scan;
            e.y = (float)l.vk;
            ff7_event(&e);
            break;
        case WAIT:
            s_waiting = atoi(l.name);
            break;
        case QUIT:
            fprintf(stderr, "check: %u the end\n", gfx_ticks());
            gfx_quit();
            break;
        default:
            e.type = HOST_EV_KEY;
            e.scan = l.scan;
            e.vk = l.vk;
            e.down = l.what == KEY_DOWN;
            ff7_event(&e);
            if (e.down && (l.scan == 28 || l.scan == 14)) {      /* these write, too */
                e.type = HOST_EV_CHAR;
                e.ch = l.scan == 28 ? 13 : 8;
                ff7_event(&e);
            }
        }
    }
}
