/* ahead.cpp: runahead (include/ahead.h).
 *
 * At the top of a round nothing of the game is on the stack, so all it knows is in its data and its heap (quick.cpp).
 * They are copied there before each step. The step then runs with the buttons that were held: a guess that is right in
 * nearly every round, and nothing more is done. When the next look finds other buttons, the copy is put back, the step
 * is done over with them, unseen, and the next step follows and is shown.
 *
 * A step that did what cannot be taken back is never done over: the buttons then count from the next step on, as
 * they always did. So no file is read twice and no texture made for nothing. (While it is done over it may: that is
 * the last time it is done.) A step that had news from the player is
 * not done over either, or a short press would be lost.
 *
 * The copy is brought up to date while the game would wait for the display anyway. The pages that changed are kept as
 * they were, and those few are all that is written to go back. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "ahead.h"
#include "check.h"
#include "host.h"
#include "../gfx/dev.h"
#include "os.h"
#include "pause.h"
#include "quick_io.h"

extern u8 touch_texts[4][4096];
extern "C" void kept_bounds(char **from, char **to);      /* quick.cpp */

enum { PAGE_BYTES = 4096, HEARD = 64 };

int ahead_hidden;
uint32_t ahead_ticks, ahead_step;
extern int worldWindowPart;                      /* src/wm/wm_06.cpp */

/* The copy, laid out as the parts come; and the pages of it that were written last, as they were before. */
struct old_page { uint8_t *live; size_t at, n; };
static uint8_t *s_copy, *s_page;
static old_page *s_old;
static size_t s_cap, s_at, s_olds, s_old_cap;
static int s_whole;                              /* the copy is of the round before: s_old leads back to there */
static int s_failed;                             /* no memory for it */
/* where the last step began, for when it is done over */
static struct start { uint32_t ticks, step; uint64_t clock, check; } s_start;
static uint64_t s_check_on;                      /* a check's clock runs through the step again, and then goes on from here */
static int s_barred, s_must_show, s_shown;       /* in this round; how often a picture was shown in it */
static int s_guessed;                            /* the last step ran on a guess, from a copy that is there */
static int s_heard[2][HEARD][6], s_heards[2];    /* what this step and the one done over told the sound */
static struct { unsigned rounds, over, barred; uint64_t save_ns, back_ns; size_t bytes, pages; } s_count;

int ahead_wanted(void)
{
    static int s = -1;
    if (s < 0) {
        const char *v = getenv("FF7_RUNAHEAD");
        s = v ? atoi(v) : !check_on();           /* a check asks for it: its pictures have their ticks */
    }
    return s;
}

/* ---- the copies ------------------------------------------------------------------------------------ */
static void *more(void *p, size_t n)
{
    void *d = realloc(p, n);
    s_failed |= !d;
    return d ? d : p;
}

static void save_part(void *p, size_t n)
{
    uint8_t *from = (uint8_t *)p;
    size_t i, k;
    if (s_at + n > s_cap) {
        size_t cap = s_at + n + (s_at + n) / 4 + (4u << 20);
        s_copy = (uint8_t *)more(s_copy, cap);
        if (s_failed)
            return;
        memset(s_copy + s_cap, 0, cap - s_cap);
        s_cap = cap;
    }
    for (i = 0; i < n; i += k) {
        uint8_t *to = s_copy + s_at + i;
        k = n - i < PAGE_BYTES ? n - i : (size_t)PAGE_BYTES;
        if (!memcmp(to, from + i, k))
            continue;
        if (s_olds == s_old_cap) {
            size_t cap = s_old_cap * 2 + 1024;
            s_page = (uint8_t *)more(s_page, cap * PAGE_BYTES);
            s_old = (old_page *)more(s_old, cap * sizeof *s_old);
            if (s_failed)
                return;
            s_old_cap = cap;
        }
        if (s_whole) {
            const old_page o = { from + i, s_at + i, k };
            memcpy(s_page + s_olds * PAGE_BYTES, to, k);
            s_old[s_olds++] = o;
        }
        memcpy(to, from + i, k);
    }
    s_at += n;
}

static void all(ahead_part *part)
{
    char *from, *to;
    s_at = 0;
    kept_bounds(&from, &to);
    part(from, (size_t)(to - from));
    os_files_ahead(part);
    os_input_ahead(part);
    gfx_frame_ahead(part);
    gfx_driver_ahead(part);
    field_picture_ahead(part);
    part(&worldWindowPart, sizeof worldWindowPart);
    snd_seam_ahead(part);
    part(touch_texts, sizeof touch_texts);
    os_data_ahead(part);
    os_mem_ahead(part);                          /* the last: it grows */
}

static void save(void)
{
    uint64_t from = host_ticks_ns();
    s_olds = 0;
    all(save_part);
    s_whole = 1;
    s_count.save_ns += host_ticks_ns() - from;
    s_count.bytes = s_at;
    s_count.pages += s_olds;
}

/* to where the last step began, and the copy with it */
static void back(void)
{
    uint64_t from = host_ticks_ns();
    size_t i;
    for (i = 0; i < s_olds; i++) {
        const old_page *o = &s_old[i];
        memcpy(o->live, s_page + i * PAGE_BYTES, o->n);
        memcpy(s_copy + o->at, s_page + i * PAGE_BYTES, o->n);
    }
    s_olds = 0;
    gfx_palettes_ahead(1);
    s_count.back_ns += host_ticks_ns() - from;
}

/* ---- what the parts call --------------------------------------------------------------------------- */
void ahead_bar(void) { s_barred = 1; }
void ahead_must_show(void) { s_barred = s_must_show = 1; }

int ahead_shows(void)
{
    if (ahead_hidden && !s_must_show && !s_shown)
        return 0;
    ahead_hidden = 0;
    if (++s_shown > 1) {                         /* a loop of the game's own: no round comes while it runs */
        s_barred = 1;
        input_live();
    }
    return 1;
}

int ahead_heard(const int command[6])
{
    int i;
    if (ahead_hidden)
        for (i = 0; i < s_heards[1]; i++)
            if (!memcmp(s_heard[1][i], command, sizeof s_heard[1][i])) {
                s_heard[1][i][0] = -1;           /* once for each time it was given */
                return 1;
            }
    if (s_heards[0] < HEARD)
        memcpy(s_heard[0][s_heards[0]++], command, sizeof s_heard[0][0]);
    else
        s_barred = 1;
    return 0;
}

void ahead_drop(void)
{
    s_guessed = 0;
    s_whole = 0;
    ahead_hidden = 0;
    os_clock_ahead(0);
}

/* ---- the round -------------------------------------------------------------------------------------- */
static int may_run(void)
{
    return ahead_wanted() && !s_failed && !pause_is_open() && !moviePlaying && !IsMovieOpen() && !os_threads() && os_mem_plain() &&
           !GetGraphicsState()->quitRequested && !GetGraphicsState()->windowMinimized && input_ahead_ok();
}

static void begin(int guessed)
{
    s_guessed = guessed;
    s_barred = s_must_show = s_shown = 0;
    s_heards[0] = 0;
    gfx_palettes_ahead(0);
    s_start.clock = ff7_game_ns();
    s_start.check = check_clock();
    s_start.ticks = gfx_ticks();
    s_start.step = gfx_step_no;
}

static void tell(void)
{
    static int s_tells = -1;
    if (s_tells < 0)
        s_tells = getenv("FF7_AHEAD_STATS") != 0;
    if (++s_count.rounds % 300 || !s_tells)
        return;
    fprintf(stderr, "ahead: mode %d, 300 rounds, %u done over, %u could not be; %.1f MB, %zu pages changed, a copy %.2f ms, back %.2f ms\n",
            currentGameMode, s_count.over, s_count.barred, (double)s_count.bytes / 1048576, s_count.pages / 300, (double)s_count.save_ns / 300e6,
            s_count.over ? (double)s_count.back_ns / 1e6 / s_count.over : 0.0);
    s_count.over = s_count.barred = 0;
    s_count.save_ns = s_count.back_ns = s_count.pages = 0;
}

void ahead_round(void)
{
    int can, news;
    if (ahead_hidden) {                          /* it is done over: now the next, with the buttons as they are held */
        ahead_hidden = 0;
        os_clock_ahead(0);
        if (check_on())
            check_clock_set(s_check_on);
        if (may_run()) {
            input_foresee();
            if (ahead_wanted() == 2)             /* the check does this one over, too */
                save();
            begin(ahead_wanted() == 2);
            return;
        }
    }
    os_clock_ahead(0);
    if (!may_run()) {
        gfx_ready();
        s_guessed = 0;
        input_live();
        begin(0);
        return;
    }
    tell();
    can = s_guessed && !s_barred && s_shown == 1;
    s_count.barred += s_barred != 0;
    save();
    s_barred = 0;
    gfx_ready();                                 /* the display takes another picture: the last moment to look */
    news = input_news();
    if (s_barred)                                /* the window told the game something that the copies have not */
        begin(0);
    else if (!news && !(ahead_wanted() == 2 && can))
        begin(1);
    else if (can) {
        s_count.over++;
        const start first = s_start;
        back();
        if (check_on()) {
            s_check_on = check_clock();
            check_clock_set(first.check);
        } else
            os_clock_ahead(first.clock);
        ff7_tick();                              /* the 60 Hz timer had come this far when the step began */
        memcpy(s_heard[1], s_heard[0], sizeof s_heard[0]);
        s_heards[1] = s_heards[0];
        begin(0);
        s_start = first;
        ahead_ticks = first.ticks;
        ahead_step = first.step;
        if (check_on())
            check_clock_set(first.check);
        ahead_hidden = 1;
    } else
        begin(0);
}
