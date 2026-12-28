/* input.cpp: the player's keys and controllers as the game reads them (src/lib/input/input.cpp, which
 * read DirectInput), what its window procedure passed on, and its 60 Hz timer (src/main/registry.cpp).
 *
 * Which key or button does what is in pause/bindings.c. What the player holds becomes the game's sixteen
 * buttons here (os/actions.h, pad_press) and reaches the game through the third set of its own table
 * (src/main/pad.cpp), which it leaves empty: each button has a key there that no keyboard has. The first two
 * sets show the bindings, for the game's Config screen. Escape, the controllers' menu button and Android's
 * Back open the pause menu (include/pause.h) and never come to the game. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../pause/bindings.h"
#include "../pause/menu.h"
#include "actions.h"
#include "ahead.h"
#include "check.h"
#include "game.h"
#include "os.h"
#include "os_int.h"
#include "pause.h"
#include "snd.h"
#include "../touch/touch.h"

extern "C" void film_hold(int on);        /* movie/movie_seam.cpp */
#include "language.h"
#include "typing.h"
extern "C" void quick_round(void);        /* quick.cpp: a load that waits for the top of a round */

/* ---- the game's sixteen buttons ------------------------------------------------------------------- */
static int s_changed, s_sampled;
/* What one look finds. With runahead a step is given one look's buttons, however often it asks (ahead.h). */
struct look { u8 key[256]; unsigned pads; float x, y; int pad; };
static look s_look, s_held, s_foreseen;
static int s_given;                       /* the step has s_look */
static unsigned s_pads, s_pads_brief;             /* what all controllers hold; and pressed since the last look */
static float    s_walk_x, s_walk_y;               /* the stick that is furthest from its middle */
static uint64_t s_from, s_ticks;                  /* the 60 Hz timer: when it began, and its count */
static unsigned s_by[BY_SOURCES];
static unsigned s_brief;                  /* pressed since the game looked last, and perhaps over again */

void pad_press(int source, unsigned actions)
{
    if (pause_is_open())
        actions = 0;
    if (actions != s_by[source])
        s_changed = 1;
    s_brief |= actions & ~s_by[source];
    s_by[source] = actions;
}

/* the keys of the game's third set, by the binding: none of these numbers is a key's */
static const u8 told_by[BINDS] = { 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 103, 104, 105 };

static int bit_of(unsigned action)
{
    int b = 0;
    while (action >> b != 1)
        b++;
    return b;
}

static int *game_table(int set, int bit) { return (int *)((char *)inputBindings + set * 100 + bit * 4 + 4); }

/* The game's table follows the bindings. The game's data has them too, and what is
 * loaded into it, a saved game or a quick save, may say something else: so they are put there at every look.
 * plain: a name is being typed, and a letter's key is only that. */
static void show_bindings(int plain)
{
    int i;
    for (i = 0; i < BINDS; i++) {
        int b = bit_of(bind_action(i)), key = bind_of(DEV_KEYS, i);
        *game_table(0, b) = plain && key < 59 ? 0 : key;
        *game_table(1, b) = bind_of(DEV_PAD, i);
        *game_table(2, b) = told_by[i];
    }
    for (i = 235; i <= PAD_LAST; i++)
        inputNames[i] = REF(bind_pad_name(i, input_pad_kind()));
    customButtonsLoaded = bind_own();
    optionFlags = (u16)((optionFlags & 0xfff3) | bind_own() << 2);
}

void LoadPlayerButtons(void)
{
    bind_load();
    show_bindings(0);
}

/* ---- the keyboard ------------------------------------------------------------------------------- */
#define QUEUE 32                          /* as many as the original asked DirectInput to keep */

struct key_event { int key, down, time, number; };    /* DirectInput's record */

static u8        s_down[256];             /* by DirectInput number: held by the player */
static u8        s_mute[256];             /* held since before the pause menu shut: nothing until it is let go */
static u8        s_tapped[256];           /* went down since the last look, though it may be up again */
static u8        s_vk[256];
static key_event s_queue[QUEUE];
static int       s_first, s_count, s_number;
static uint64_t  s_typing;                /* when the game last took a key from the queue */
static int       s_device = -1;           /* what was used last, DEV_KEYS or DEV_PAD */

/* These keys do this as long as the player has not given them something else to do: the original's keys on
 * the number pad, and what lies near on keyboards without one. */
static const struct { u8 key; u16 action; } also[] = {
    { 156, ACT_OK }, { 82, ACT_CANCEL }, { 78, ACT_MENU }, { 83, ACT_SWITCH }, { 74, ACT_ASSIST }, { 76, ACT_START },
    { 71, ACT_CAMERA }, { 79, ACT_TARGET }, { 73, ACT_PAGE_UP }, { 81, ACT_PAGE_DOWN },
    { 72, ACT_UP }, { 80, ACT_DOWN }, { 75, ACT_LEFT }, { 77, ACT_RIGHT },
    { 200, ACT_UP }, { 208, ACT_DOWN }, { 203, ACT_LEFT }, { 205, ACT_RIGHT },      /* the arrows */
    { 28, ACT_OK },                                         /* Return */
    { 210, ACT_CANCEL }, { 14, ACT_CANCEL },                /* Insert, Backspace */
    { 13, ACT_MENU }, { 12, ACT_ASSIST }, { 211, ACT_SWITCH },                      /* =, -, Delete */
    { 199, ACT_CAMERA }, { 207, ACT_TARGET }, { 201, ACT_PAGE_UP }, { 209, ACT_PAGE_DOWN }, /* Home, End, the pages */
};

/* takes note of the key; 1 when it is one for the game, or for the menu while that is open */
static int note_key(const host_event *e, int *again)
{
    int key = e->scan & 0xff, quiet = s_mute[key];
    *again = e->down && s_down[key];
    if (key)
        s_down[key] = e->down != 0;
    if (!e->down)
        s_mute[key] = 0;
    if (e->down && !*again)
        s_device = DEV_KEYS;
    return !quiet;
}

static void game_key(const host_event *e, int again)
{
    int key = e->scan & 0xff;
    s_vk[e->vk & 0xff] = e->down != 0;
    if (!bind_key_name(key) || again)     /* DirectInput does not repeat a key that stays down */
        return;
    s_changed = 1;
    if (e->down)
        s_tapped[key] = 1;
    if (s_count == QUEUE) {
        keyboardEventsLost = 1;                   /* full: the oldest goes */
        s_first = (s_first + 1) % QUEUE;
        s_count--;
    }
    key_event k = { key, e->down ? 0x80 : 0, (int)(ff7_now_ns() / 1000000u), ++s_number };
    s_queue[(s_first + s_count++) % QUEUE] = k;
}

void os_keys_up(void)
{
    memset(s_down, 0, sizeof s_down);
    memset(s_mute, 0, sizeof s_mute);
    memset(s_tapped, 0, sizeof s_tapped);
    memset(s_vk, 0, sizeof s_vk);
}

int os_vk(int vk) { return s_vk[vk & 0xff]; }

/* the screen for a name is open: letters are only letters, and the controllers' menu button is Start */
static int naming(void) { return nameScreenOpen == 1; }

/* The state of all 256 keys, 0x80 where one is down, and in the places of told_by the game's buttons.
 * The game reads this first of its devices. */
static void look_at_keys(u8 *out, int taps)
{
    unsigned held = 0;
    int plain, i;
    plain = naming() || (s_typing && ff7_now_ns() - s_typing < 100000000u);
    for (i = 0; i < 256; i++)
        out[i] = bind_key_name(i) && ((s_down[i] && !s_mute[i]) || (taps && s_tapped[i])) ? 0x80 : 0;
    if (taps)
        memset(s_tapped, 0, sizeof s_tapped);
    for (i = 0; i < BINDS; i++) {
        int key = bind_of(DEV_KEYS, i);
        if (out[key] && !(plain && key < 59))
            held |= bind_action(i);
    }
    for (auto &a : also)
        if (out[a.key] && !(plain && a.key < 59 && a.key != 28) && bind_key_free(a.key))
            held |= a.action;
    if (taps)
        pad_press(BY_KEYS, held);
    else
        s_by[BY_KEYS] = held;
    held = taps ? s_brief : 0;
    for (i = 0; i < BY_SOURCES; i++)
        held |= s_by[i];
    if (taps)
        s_changed = s_brief = 0;
    show_bindings(plain);
    for (i = 0; i < BINDS; i++)
        out[told_by[i]] = held & bind_action(i) ? 0x80 : 0;
}

u8 *ReadKeyboardState(void)
{
    u8 *out = (u8 *)keyboardStates;
    ff7_pump();
    s_sampled = 1;
    if (s_given)
        memcpy(out, s_look.key, sizeof s_look.key);
    else {
        touch_look();
        look_at_keys(out, 1);
    }
    return out;
}

/* ---- for runahead (ahead.h) */
static void take_look(look *l, int taps)
{
    look_at_keys(l->key, taps);
    l->pads = s_pads | (taps ? s_pads_brief : 0);
    l->x = s_walk_x;
    l->y = s_walk_y;
    l->pad = input_pad_there();
    if (taps)
        s_pads_brief = 0;
}

int input_ahead_ok(void)
{
    return !naming() && !(s_typing && ff7_now_ns() - s_typing < 100000000u) &&
           !(host_touch(0, 0) && s_device != DEV_PAD);
}

int input_news(void)
{
    ff7_pump();
    take_look(&s_look, 1);
    take_look(&s_foreseen, 0);
    int news = !s_given || s_look.pads != s_held.pads || s_look.pad != s_held.pad || memcmp(s_look.key, s_held.key, sizeof s_held.key);
    s_held = s_foreseen;
    s_given = 1;
    return news;
}

void input_foresee(void)
{
    s_look = s_foreseen;
    s_given = 1;
}

void input_live(void) { s_given = 0; }

/* the timer's own count goes back with the game's */
extern "C" void os_input_ahead(ahead_part *part)
{
    part(&s_from, sizeof s_from);
    part(&s_ticks, sizeof s_ticks);
}

/* Only run ahead when the game read controls this step and a newer edge is
 * waiting. Leave the tap buffers intact for the next real device read. */
extern "C" int ff7_late_input(void)
{
    static int enabled = -1;
    if (enabled < 0) {
        enabled = ahead_wanted() != 0;
    }
    return enabled && s_sampled && s_changed && !pause_is_open() && !naming() && !moviePlaying;
}

extern "C" void ff7_input_presented(void)
{
    s_sampled = 0;
}

/* the next key that went down or up, or 0 */
InputEvent *ReadKeyboardEvent(void)
{
    ff7_pump();
    s_typing = ff7_now_ns();
    if (!s_count)
        return 0;
    keyboardEventsLost = 0;
    memcpy(keyboardEvent, &s_queue[s_first], sizeof s_queue[0]);
    s_first = (s_first + 1) % QUEUE;
    s_count--;
    return (InputEvent *)keyboardEvent;
}

/* how many wait */
int CountKeyboardEvents(void)
{
    ff7_pump();
    return s_count;
}

/* forgets them; returns how many there were */
int ClearKeyboardEvents(void)
{
    int n;
    ff7_pump();
    n = s_count;
    s_count = 0;
    keyboardEventsLost = 0;
    return n;
}

/* ---- the mouse --------------------------------------------------------------------------------------
 * The window does not report one, and all the game does with it the keys do too: one that lies still. */
MouseState *ReadMouseState(void)
{
    memset(mouseStateBuffer, 0, 16);
    return (MouseState *)mouseStateBuffer;
}
MouseInputEvent *ReadMouseEvent(void) { return 0; }
int CountMouseEvents(void) { return 0; }

/* ---- the controllers -----------------------------------------------------------------------------------
 * Any that is connected plays; all are the one player. What one holds as it is connected counts only after
 * it has been let go, and so does what is held as the pause menu shuts.
 *
 * Their motors are there (host_pad_rumble), and the game knows none: this is where one would drive them. */
enum { STICK_LEFT = 16, STICK_RIGHT = 20 };       /* the bits after host.h's: up, right, down, left of each stick */
static struct { int there; unsigned down, mute; uint64_t came; } s_pad[HOST_PADS];
static int      s_pad_last;                       /* the one used last */

static int pad_read(int i, host_pad *p) { return check_on() ? check_pad(i, p) : host_pad_read_at(i, p); }

int input_pad_there(void)
{
    int i;
    for (i = 0; i < HOST_PADS; i++)
        if (s_pad[i].there)
            return 1;
    return 0;
}

int input_pad_kind(void) { return check_on() ? check_pad_kind() : host_pad_kind(s_pad_last); }
int input_device(void) { return s_device == DEV_PAD && input_pad_there() ? DEV_PAD : DEV_KEYS; }

/* past 35 and 65 hundredths of the way across, the original's lines */
static unsigned ways(float x, float y, int first)
{
    return ((unsigned)(y < -0.3f) | (unsigned)(x > 0.3f) << 1 | (unsigned)(y > 0.3f) << 2 | (unsigned)(x < -0.3f) << 3) << first;
}

static unsigned pads_actions(void)
{
    unsigned held = 0;
    int i, walk = bind_stick() ? STICK_RIGHT : STICK_LEFT, free = bind_stick() ? STICK_LEFT : STICK_RIGHT;
    static const u16 way[4] = { ACT_UP, ACT_RIGHT, ACT_DOWN, ACT_LEFT };
    for (i = 0; i < BINDS; i++)
        if (s_pads >> bind_host_bit(bind_of(DEV_PAD, i)) & 1)
            held |= bind_action(i);
    if (naming() && s_pads >> 7 & 1)
        held |= ACT_START;
    for (i = 0; i < 4; i++)
        if (s_pads >> (walk + i) & 1)
            held |= way[i];
    if (currentGameMode == 3 && !worldMenuOpen) {         /* the world map's camera turns: the other stick */
        if (s_pads >> (free + 3) & 1)
            held |= ACT_PAGE_UP;
        if (s_pads >> (free + 1) & 1)
            held |= ACT_PAGE_DOWN;
    }
    return held;
}

static void look_at_pads(void)
{
    unsigned all = 0, fresh = 0;
    float x = 0, y = 0;
    int i, gone = 0;
    for (i = 0; i < HOST_PADS; i++) {
        host_pad p;
        int there = pad_read(i, &p);
        unsigned now = 0, begun;
        if (there) {
            float wx = bind_stick() ? p.rx : p.x, wy = bind_stick() ? p.ry : p.y;
            now = (p.buttons & 0xffff) | ways(p.x, p.y, STICK_LEFT) | ways(p.rx, p.ry, STICK_RIGHT);
            if (!s_pad[i].there)
                s_pad[i].came = ff7_now_ns();
            /* (the system may say what it holds only a moment after it has come) */
            if (!s_pad[i].there || (!check_on() && ff7_now_ns() - s_pad[i].came < 250000000u))
                s_pad[i].mute |= now;
            if (wx * wx + wy * wy > x * x + y * y && !(s_pad[i].mute & (bind_stick() ? 0xf00000u : 0xf0000u))) {
                x = wx;
                y = wy;
            }
        }
        gone |= !there && s_pad[i].there;
        s_pad[i].there = there;
        s_pad[i].mute &= now;
        now &= ~s_pad[i].mute;
        begun = now & ~s_pad[i].down;
        s_pad[i].down = now;
        if (begun) {
            s_pad_last = i;
            s_device = DEV_PAD;
        }
        fresh |= begun;
        all |= now;
    }
    for (i = 0; i < HOST_PADS && !s_pad[s_pad_last].there; i++)       /* it is gone: the names are another's now */
        if (s_pad[i].there)
            s_pad_last = i;
    s_pads = all;
    s_pads_brief |= fresh;
    s_walk_x = x;
    s_walk_y = y;
    pad_press(BY_CONTROLLERS, pads_actions());
    if (pause_is_open())
        menu_pad(fresh, all);
    else if ((fresh >> 7 & 1 && !naming()) || (gone && !pause_on_title()))     /* the menu button, or one was pulled out */
        pause_ask();
}

/* The game's Config screen listens here for a button, and shows its number; the game's own buttons come by
 * ReadKeyboardState. The game's ten buttons are the numbers 235 to 244 of its table. */
JoystickState *ReadJoystickState(void)
{
    unsigned now;
    int i, *r;
    ff7_pump();
    joystickPresent = input_pad_there();
    if (!joystickPresent)
        return 0;
    now = s_given ? s_look.pads : s_pads | s_pads_brief;
    if (!s_given)
        s_pads_brief = 0;
    r = AT(int *, REF(&joystickX));      /* x, y, up, down, left, right, then the buttons */
    r[0] = (int)(((s_given ? s_look.x : s_walk_x) + 1.0f) * 32767.5f);
    r[1] = (int)(((s_given ? s_look.y : s_walk_y) + 1.0f) * 32767.5f);
    for (i = 0; i < 4; i++)
        r[2 + i] = now >> bind_host_bit(PAD_FIRST + i) & 1;
    for (i = 0; i < 16; i++)
        r[6 + i] = 235 + i <= PAD_LAST && now >> bind_host_bit(235 + i) & 1 ? 1 << i : 0;
    return (JoystickState *)r;
}

int StartDirectInput(GraphicsState *)
{
    if (!host_touch(0, 0) && ff7_setting("FullScreen", 0) == 1)
        host_fullscreen(1);
    look_at_pads();
    joystickPresent = input_pad_there();
    return 1;
}

void StopDirectInput(void) { os_keys_up(); }

/* What is held now is for nobody: it counts again after it has been let go. */
static void let_go_first(void)
{
    int i;
    memcpy(s_mute, s_down, sizeof s_mute);
    memset(s_tapped, 0, sizeof s_tapped);
    memset(s_vk, 0, sizeof s_vk);
    s_count = 0;
    for (i = 0; i < HOST_PADS; i++) {
        s_pad[i].mute |= s_pad[i].down;
        s_pad[i].down = 0;
    }
    s_pads = s_pads_brief = 0;
    touch_let_go();
    memset(s_by, 0, sizeof s_by);
    s_brief = 0;
}

/* ---- the 60 Hz timer --------------------------------------------------------------------------------------
 * It ran on a thread of its own. Here the game's thread counts the ticks that are due whenever it reads
 * its clock or the player's input, so a tick never falls in the middle of the game's own work. */
static uintptr_t s_thread;
static int       s_hidden;

static void tick(void)
{
    gameTimerTicks++;
    if (battlePaused || isBattlePaused)
        return;
    gameTimeFraction += 0x444;                  /* a second in 65536ths, over 60 */
    if (gameTimeFraction >> 16) {
        playSeconds++;                     /* the time played */
        gameTimeFraction &= 0xffff;
    }
    countdownFraction += 0x444;
    if (countdownFraction >> 16) {
        if (savedTimerFlags & 2)               /* the scripts' clock runs up or down */
            countdownTime++;
        else if (countdownTime)
            countdownTime--;
        countdownFraction &= 0xffff;
    }
}

void ff7_tick(void)
{
    uint64_t due;
    if (!gameTimer || host_thread_self() != s_thread)
        return;
    due = (ff7_game_ns() - s_from) / 1000u * FF7_HZ / 1000000u;
    if (due <= s_ticks)
        return;
    if (s_hidden || GetGraphicsState()->quitRequested)      /* asking whether to quit, or nothing to be seen */
        s_ticks = due;
    if (due - s_ticks > FF7_HZ)           /* the machine slept: that was no time played */
        s_ticks = due - FF7_HZ;
    while (s_ticks < due) {
        s_ticks++;
        tick();
    }
}

int StartGameTimer(void)
{
    gameTimerTicks = 0;
    s_from = ff7_game_ns();
    s_ticks = 0;
    s_thread = host_thread_self();
    gameTimer = 1;
    return 1;
}

void StopGameTimer(void) { gameTimer = 0; }

/* A quick save has been put back, and with it all of the game's data (quick.cpp): the player's own are not
 * in it, and the timer goes on from now. */
extern "C" void quick_loaded(void)
{
    let_go_first();
    s_sampled = s_changed = 0;
    s_from = ff7_game_ns();
    s_ticks = 0;
    if (gameTimer)
        s_thread = host_thread_self();
    show_bindings(0);
    LoadVolumeSettings();
    configMusicVolume = GetWaveMusicMasterVolume();
    configEffectsVolume = GetEffectsMasterVolume();
}

int GetGameTimerTicks(void)
{
    ff7_tick();
    return gameTimerTicks;
}

/* ---- events ------------------------------------------------------------------------------------------------ */
#define WM_CLOSE_   16
#define WM_KEYDOWN_ 256
#define WM_KEYUP_   257
#define WM_CHAR_    258

static uint64_t s_closed;                 /* when the player closed the window */

static void close_game(GraphicsState *app)
{
    if (!app)
        return;
    ahead_bar();
    app->endRequested = 1;
    if (app->quitRequested) {                      /* in the question whether to quit: that is the answer */
        quitChoosesNo = 0;
        quitIsAnswered = 1;
    }
}

/* what the game's window procedure did with a key; testState is there once the game has started */
static void to_game(GraphicsState *app, int msg, int code)
{
    if (app && app->keyboardHandler && testState)
        AT(void (*)(int, int, int, int), app->keyboardHandler)(msg, code, 0, REF(app));
}

/* the sound and the film stand still while nothing is to be seen, and while the pause menu is open */
static int s_paused;

static void quiet(void)
{
    static int s_quiet;
    int now = s_hidden || s_paused;
    if (now == s_quiet)
        return;
    s_quiet = now;
    snd_pause_all(now);
    film_hold(now);
}

/* round the pause menu */
void input_pause(int on)
{
    ahead_drop();
    let_go_first();
    s_paused = on;
    ff7_clock_hold(on);
    quiet();
}

/* the whole screen or a window: whatever the player has it at last is kept */
static void watch_full_screen(void)
{
    static int s_was = -1;
    int now = host_is_fullscreen();
    if (s_was >= 0 && now != s_was)
        ff7_setting_put("FullScreen", now);
    s_was = now;
}

static int s_pad_key;                     /* the last key that went down is on the number pad */

/* The pause menu's keys never come here. */
void ff7_event(const host_event *e)
{
    GraphicsState *app = GetGraphicsState();
    int again, mine;
    switch (e->type) {
    case HOST_EV_KEY:
        if (e->down) {
            s_pad_key = (e->scan >= 71 && e->scan <= 83) || e->scan == 55 || e->scan == 156 || e->scan == 181;
            if (e->scan == 28 && !pause_is_open() && typing_return_ends())
                s_mute[28] = 1;                        /* the end of the name, and nothing more until it is let go */
            if (e->scan == 15 && !pause_is_open())
                typing_character(9);
        }
        mine = note_key(e, &again);
        if (pause_is_open()) {
            if (e->down ? !again : 1)
                menu_key(e->vk, e->scan & 0xff, e->down);
        } else if (e->vk == 27) {
            if (e->down && !again)
                pause_ask();
        } else if (mine) {
            game_key(e, again);
            to_game(app, e->down ? WM_KEYDOWN_ : WM_KEYUP_, e->vk);
            if (!e->down && e->vk == 'Q' && os_vk(17) && app && testState)
                if (!app->mayQuitHandler || AT(int (*)(int), app->mayQuitHandler)(REF(app))) {
                    ahead_bar();
                    app->quitRequested = 1;            /* Ctrl+Q asks whether to quit */
                }
        }
        break;
    case HOST_EV_CHAR:
        if (os_vk(17) || e->ch == 27 || pause_is_open())       /* with Ctrl Windows gives a control code, which the game ignores */
            break;
        if (e->ch != 13 ? !s_pad_key : s_mute[28])             /* (the number pad works the game while a name is typed, too) */
            typing_character(e->ch);
        if (e->ch < 127)
            to_game(app, WM_CHAR_, e->ch);
        break;
    case HOST_EV_TEXT:
        if (!pause_is_open())
            touch_typed((int)e->ch);
        break;
    case HOST_EV_BACK:
        if (pause_is_open())
            menu_back();
        else
            pause_ask();
        break;
    case HOST_EV_TOUCH:
        if (e->phase == HOST_TOUCH_DOWN)
            s_device = DEV_KEYS;                       /* the glass is worked, not the controller */
        if (pause_is_open())
            menu_touch(e->id, e->phase, e->x, e->y);
        else
            touch_event(e->id, e->phase, e->x, e->y);
        break;
    case HOST_EV_POINT:
        if (pause_is_open())
            menu_point(e->x, e->y, e->down);
        break;
    case HOST_EV_FOCUS:
        if (!e->down)
            os_keys_up();
        if (host_touch(0, 0)) {           /* a phone's app was left: all stands still, and the menu waits for the player */
            if (!e->down && !pause_on_title())
                pause_ask();
        } else if (app && app->activateHandler && testState && !pause_is_open()) {
            ahead_bar();
            AT(void (*)(int), app->activateHandler)(e->down);      /* a film stops while another program is in front */
        }
        break;
    case HOST_EV_CLOSE:
        if (!s_closed)
            s_closed = ff7_now_ns();
        close_game(app);
        break;
    }
}

int ff7_pump(void)
{
    static int s_in;
    GraphicsState *app = GetGraphicsState();
    host_event e;
    if (s_in || (s_thread && host_thread_self() != s_thread))
        return !s_closed;
    s_in = 1;
    while (host_poll_event(&e, 0))
        ff7_event(&e);
    look_at_pads();
    watch_full_screen();
    s_hidden = !host_window_visible();
    quiet();
    if (app)
        app->windowMinimized = s_hidden;
    if (s_closed) {
        close_game(app);
        if (ff7_now_ns() - s_closed > 5000000000u) {
            /* some loop of the game's own does not look; its files are written whole, so end here */
            ff7_log("closing: the game did not end by itself");
            fflush(0);
            _Exit(0);
        }
    }
    ff7_tick();
    s_in = 0;
    return !s_closed;
}

/* ---- what is left of Windows in the game's own files (include/crt.h) ----------------------------------------- */
int ff7_GetAsyncKeyState(int vk) { return os_vk(vk) ? -0x8000 : 0; }
int ff7_GetKeyState(int vk) { return os_vk(vk) ? -0x8000 : 0; }

/* the top of the game's round: nothing of it is half done here */
int ff7_PeekMessageA(crt_ptr, int, int, int, int)
{
    if (!ahead_hidden) {
        quick_round();
        ff7_pump();
        pause_round();
        language_round();
    }
    ahead_round();
    return 0;
}

int ff7_WaitMessage(void)
{
    if (check_on())
        check_pass(1);
    else
        host_sleep_ms(1000 / FF7_HZ);
    ff7_pump();
    return 1;
}

int ff7_SendMessageA(int, int msg, int, int)
{
    if (msg == WM_CLOSE_)                 /* the game ends itself: its loop sees f00 */
        GetGraphicsState()->endRequested = 1;
    return 0;
}
