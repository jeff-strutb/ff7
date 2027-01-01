/* pause.c: the pause menu (include/pause.h, native/PAUSE.md): when it opens, going about in it, its layout and
 * its picture. art.c draws the pieces, game.cpp knows the game's records, bindings.c the keys and buttons.
 *
 * It runs in a loop of its own, one frame of the display after another, with the last picture of the game
 * behind it. Its own controls are fixed and never go through the bindings, so nothing bound can lock the player
 * out: the arrows, the cross or the stick move; Return or the lower button chooses; Backspace, the right button,
 * Escape and the menu button go back; the mouse and a finger choose what they are on. */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../gfx/backdrop.h"
#include "../gfx/dev.h"
#include "art.h"
#include "bindings.h"
#include "gfx.h"
#include "host.h"
#include "language.h"
#include "menu.h"
#include "os.h"
#include "pause.h"
#include "quick.h"
#ifdef FF7_FILM_COMPUTE
#include "../movie/sharp.h"
#endif
#ifdef FF7_BARE
#include "../../setup/setup.h"
#endif

/* 1: films are drawn anew, 0: they show as on the disc; -1: there is nothing to choose */
static int cinematics(void)
{
#ifdef FF7_FILM_COMPUTE
    return sharp_quality() > 0 ? 1 : sharp_quality();
#else
    return -1;
#endif
}

/* a release that has not all it could make of the player's discs: the next start asks for the rest (native/setup) */
static int s_wants_files;
static int files_to_add(void)
{
#ifdef FF7_BARE
    return !setup_has_all();
#else
    return 0;
#endif
}

static void want_files(void)
{
#ifdef FF7_BARE
    if (s_wants_files)
        setup_want_no_files();
    s_wants_files = !s_wants_files && setup_want_files();
#endif
}

enum { NOTHING = -1 };
enum { PAGE_MENU, PAGE_CONTROLS, PAGE_CARD };
enum { IT_RESUME, IT_SAVE, IT_LOAD, IT_TITLE, IT_QUIT, IT_FULL, IT_MUSIC, IT_SOUND, IT_LANGUAGE, IT_CINEMATICS, IT_BACKDROPS,
       IT_CONTROLS, IT_FILES, IT_STICK, IT_DEFAULTS, IT_BACK, IT_YES, IT_NO, IT_DONE, IT_BIND };        /* IT_BIND + a BIND_ */
enum { CARD_SAVE_OVER, CARD_LOAD, CARD_SAVED, CARD_NOT_SAVED, CARD_FOREIGN, CARD_NOT_LOADED };
enum { GO_UP = 1, GO_RIGHT = 2, GO_DOWN = 4, GO_LEFT = 8 };

static int s_open, s_round, s_asked;
static uint32_t s_asked_at;

static struct {
    int shut;                                    /* the loop ends */
    int title;                                   /* ... and the title begins */
    int page, card;
    int chosen;
    int awaiting;                                /* the binding that waits for its key or button */
    int again;                                   /* the way out that wants to be chosen a second time */
    int quick;                                   /* quick_there() */
    quick_info info;
    int key_ways, pad_ways, way;                 /* the directions held; the one that repeats */
    double wait;                                 /* ticks until it does */
    int finger, finger_on;                       /* the finger on the glass, and the line it came down on */
} m;

/* ---- the lines of the page, as they were shown last ------------------------------------------------------ */
typedef struct row { int item, column; box b; } row;
static row s_row[40];
static int s_rows;

static const row *row_of(int item)
{
    int i;
    for (i = 0; i < s_rows; i++)
        if (s_row[i].item == item)
            return &s_row[i];
    return NULL;
}

static int item_at(float px, float py)
{
    float x, y;
    int i;
    art_place(px, py, &x, &y);
    for (i = 0; i < s_rows; i++) {
        const box *b = &s_row[i].b;
        if (x >= b->x && x < b->x + b->w && y >= b->y && y < b->y + b->h)
            return s_row[i].item;
    }
    return NOTHING;
}

static int is_slider(int item) { return item == IT_MUSIC || item == IT_SOUND; }

/* where the slider of a line is: between its name and its number */
static box slider_of(const row *r)
{
    float x = r->b.x + 30 + art_width("Music volume") + 10, right = r->b.x + r->b.w - 16 - 38 - 10;
    box b = { x, r->b.y + (r->b.h - 18) / 2, right - x, 18 };
    return b;
}

static int touch(void) { return art_finger > 0; }
static int on_pad(void) { return touch() || input_device() == DEV_PAD; }
static int controls_there(void) { return !touch() || input_pad_there(); }

/* ---- the layout ------------------------------------------------------------------------------------------------ */
enum { EDGE = 12, BETWEEN = 8, HEAD = 42, NAME = 28, IN = 9, LINE = 30, COLUMN = 290 };
static box s_page, s_frame[8], s_prompt;
static const char *s_name[8];
static int s_frames;

static void put_row(int item, int column, float x, float y, float w, float h)
{
    row *r = &s_row[s_rows++];
    r->item = item;
    r->column = column;
    r->b.x = x;
    r->b.y = y;
    r->b.w = w;
    r->b.h = h;
}

static float frame(const char *name, float x, float y, float w, float h)
{
    box b = { x, y, w, h };
    s_name[s_frames] = name;
    s_frame[s_frames++] = b;
    return y + h;
}

static void page(float w, float h)
{
    s_page.w = w;
    s_page.h = h;
    s_page.x = floorf((art_w - w) / 2);
    s_page.y = floorf((art_h - h) / 2);
}

static void lay_menu(void)
{
    enum { LINES = 8 };
    static const struct { const char *name; int column, item[LINES]; } list[3] = {
        { "Game", 0, { IT_RESUME, IT_SAVE, IT_LOAD, NOTHING } },
        { "Leave", 0, { IT_TITLE, IT_QUIT, NOTHING } },
        { "Settings", 1, { IT_FULL, IT_LANGUAGE, IT_MUSIC, IT_SOUND, IT_CINEMATICS, IT_BACKDROPS, IT_CONTROLS, IT_FILES } }
    };
    int there[3][LINES], count[3] = { 0, 0, 0 }, title = pause_on_title(), i, k;
    int tall = art_h > art_w * 1.1f, columns = tall ? 1 : 2, lines, fixed;
    float line = art_finger > LINE ? art_finger : LINE, wide, high = 0, y = 0, x;

    for (i = 0; i < 3; i++)
        for (k = 0; k < LINES && list[i].item[k] != NOTHING; k++) {
            int item = list[i].item[k];
            if ((item == IT_CINEMATICS && cinematics() < 0) || (item == IT_BACKDROPS && backdrops() < 0)
                || (item == IT_FILES && !files_to_add())
                || (title && (item == IT_SAVE || item == IT_TITLE)) || (item == IT_LOAD && !m.quick)
                || (item == IT_QUIT && !host_can_quit()) || (item == IT_FULL && touch()) || (item == IT_CONTROLS && !controls_there()) || (item == IT_LANGUAGE && language_choices() < 2))
                continue;
            there[i][count[i]++] = item;
        }
    lines = count[0] + count[1];
    fixed = 2 * (NAME + 2 * IN) + BETWEEN;
    if (columns == 1) {
        lines += count[2];
        fixed += NAME + 2 * IN + BETWEEN;
    }
    if (line * (float)lines + (float)fixed + HEAD + EDGE > art_h)
        line = floorf((art_h - (float)fixed - HEAD - EDGE) / (float)lines);
    if (columns == 2 && line * (float)count[2] + NAME + 2 * IN + HEAD + EDGE > art_h)      /* the settings are more */
        line = floorf((art_h - NAME - 2 * IN - HEAD - EDGE) / (float)count[2]);
    high = line * (float)lines + (float)fixed;
    if (columns == 2 && line * (float)count[2] + NAME + 2 * IN > high)
        high = line * (float)count[2] + NAME + 2 * IN;
    if (columns == 1)
        page(art_w - 32 < 560 ? art_w - 32 : 560, HEAD + high + EDGE);
    else
        page(2 * COLUMN + BETWEEN + 2 * EDGE, HEAD + high + EDGE);
    wide = columns == 1 ? s_page.w - 2 * EDGE : COLUMN;
    for (i = 0; i < 3; i++) {
        int column = columns == 1 ? 0 : list[i].column;
        if (!i || (columns == 2 && list[i].column != list[i - 1].column))
            y = s_page.y + HEAD;
        if (!count[i])
            continue;
        x = s_page.x + EDGE + (float)column * (COLUMN + BETWEEN);
        frame(list[i].name, x, y + NAME, wide, line * (float)count[i] + 2 * IN);
        for (k = 0; k < count[i]; k++)
            put_row(there[i][k], column, x, y + NAME + IN + line * (float)k, wide, line);
        y += NAME + 2 * IN + line * (float)count[i] + BETWEEN;
    }
}

/* the fourteen, for a controller the stick too, in two columns, or in three where that is what the height wants */
static void lay_controls(void)
{
    int n = BINDS + on_pad(), columns, each, i;
    float line = art_finger > LINE ? art_finger : LINE, wide, foot, high, x, y;
    foot = line + 2 * IN;
    for (columns = 2;; columns++) {
        each = (n + columns - 1) / columns;
        high = HEAD + line * (float)each + 2 * IN + BETWEEN + foot + EDGE;
        if (high <= art_h || (float)(columns + 1) * (COLUMN - 12) + 2 * EDGE + (float)columns * BETWEEN > art_w)
            break;
    }
    if (high > art_h) {
        line = floorf((art_h - HEAD - 4 * IN - BETWEEN - EDGE) / (float)(each + 1));
        foot = line + 2 * IN;
        high = HEAD + line * (float)each + 2 * IN + BETWEEN + foot + EDGE;
    }
    wide = floorf((art_w - 2 * EDGE - (float)(columns - 1) * BETWEEN) / (float)columns);
    if (wide > COLUMN)
        wide = COLUMN;
    page((float)columns * wide + (float)(columns - 1) * BETWEEN + 2 * EDGE, high);
    y = s_page.y + HEAD;
    for (i = 0; i < columns; i++) {
        int first = i * each, count = n - first < each ? n - first : each, k;
        x = s_page.x + EDGE + (float)i * (wide + BETWEEN);
        frame(NULL, x, y, wide, line * (float)each + 2 * IN);
        for (k = 0; k < count; k++)
            put_row(first + k < BINDS ? IT_BIND + first + k : IT_STICK, i, x, y + IN + line * (float)k, wide, line);
    }
    y += line * (float)each + 2 * IN + BETWEEN;
    x = s_page.x + EDGE;
    wide = floorf((s_page.w - 2 * EDGE - BETWEEN) / 2);
    s_prompt.x = x;
    s_prompt.y = y;
    s_prompt.w = s_page.w - 2 * EDGE;
    s_prompt.h = foot;
    if (m.awaiting != NOTHING)
        return;
    for (i = 0; i < 2; i++) {
        frame(NULL, x + (float)i * (wide + BETWEEN), y, wide, foot);
        put_row(i ? IT_BACK : IT_DEFAULTS, i, x + (float)i * (wide + BETWEEN), y, wide, foot);
    }
}

/* the card: who is in the party at the left, the rest at the right, and the question below */
enum { MEMBER = 104, PARTY_W = 372 };
static int card_shows(void) { return m.quick && m.card != CARD_NOT_SAVED && m.card != CARD_NOT_LOADED; }
static int card_asks(void) { return m.card == CARD_SAVE_OVER || m.card == CARD_LOAD; }

static void lay_card(void)
{
    float ask = art_finger + 26 > 80 ? art_finger + 26 : 80, party = card_shows() ? 3 * MEMBER + 12 : 0, y;
    int i;
    page(640, party + ask);
    y = s_page.y + party;
    if (party > 0) {
        float x = s_page.x + PARTY_W, w = 640 - PARTY_W;
        frame(NULL, s_page.x, s_page.y, PARTY_W, party);
        frame(NULL, x, s_page.y, w, 96);
        frame(NULL, x, s_page.y + 96, w, 112);
        frame(NULL, x, s_page.y + 208, w, party - 208);
    }
    frame(NULL, s_page.x, y, 640, ask);
    if (!card_asks())
        put_row(IT_DONE, 0, s_page.x + 640 - 110, y, 110, ask);
    for (i = 0; card_asks() && i < 2; i++)
        put_row(i ? IT_NO : IT_YES, i, s_page.x + 640 - 216 + (float)i * 106, y, 106, ask);
}

static void lay(void)
{
    s_rows = s_frames = 0;
    if (m.page == PAGE_CONTROLS)
        lay_controls();
    else if (m.page == PAGE_CARD)
        lay_card();
    else
        lay_menu();
}

/* ---- the picture ---------------------------------------------------------------------------------------------------- */
static const char *name_of(int item)
{
    static const char *const name[IT_BIND] = {
        "Resume", "Quick save", "Quick load", "Quit to title", "Quit game", "Full screen", "Music volume", "Sound volume",
        "Language", "Cinematics", "Backdrops", "Controls", "Add files", "Walk with", "Defaults", "Back", "Yes", "No", "OK"
    };
    return item >= IT_BIND ? bind_name(item - IT_BIND) : name[item];
}

/* what stands at the right of a line */
static const char *value_of(int item)
{
    const char *n;
    if (item >= IT_BIND) {
        int what = item - IT_BIND;
        if (what == m.awaiting)
            return "...";
        n = on_pad() ? bind_pad_name(bind_of(DEV_PAD, what), input_pad_kind()) : bind_key_name(bind_of(DEV_KEYS, what));
        return n ? n : "";
    }
    switch (item) {
    case IT_FULL:
        return host_is_fullscreen() ? "On" : "Off";
    case IT_CINEMATICS:
        return cinematics() > 0 ? "Restored" : "Original";
    case IT_BACKDROPS:
        return backdrops() > 0 ? "Restored" : "Original";
    case IT_LANGUAGE:
        return language_wanted() ? "にほんご" : language_choice() == LANGUAGE_ENGLISH ? "English" : "Restored";
    case IT_CONTROLS:
        return "...";
    case IT_FILES:
        return s_wants_files ? "Next start" : "...";
    case IT_STICK:
        return bind_stick() ? "RIGHT STICK" : "LEFT STICK";
    default:
        return item == m.again ? "Sure?" : "";
    }
}

static int can_choose(int item) { return item != IT_SAVE || quick_can_save(); }

static void draw_row(const row *r)
{
    float x = r->b.x + 30, y = floorf(r->b.y + (r->b.h - 24) / 2) + 1;
    int ink = can_choose(r->item) ? INK_WHITE : INK_GREY;
    if (r->item >= IT_YES && r->item < IT_BIND)
        x = r->b.x + 58;
    if (is_slider(r->item)) {
        int percent = game_volume(r->item == IT_SOUND);
        art_slider(slider_of(r), (float)percent / 100);
        art_number(r->b.x + r->b.w - 16 - 38, y + 3, (unsigned)percent, 3, 0, INK_WHITE);
    } else {
        const char *value = value_of(r->item);
        art_text(r->b.x + r->b.w - 16 - art_width(value), y, value, INK_YELLOW);
    }
    art_text(x, y, name_of(r->item), ink);
    if (r->item == m.chosen)
        art_hand(x - 52, y + 2);
}

static void draw_member(float x, float y, const quick_member *q)
{
    int down = q->hp <= 0;
    if (q->id < 0)
        return;
    art_portrait(x, y, q->id);
    x += 100;
    art_letters(x, y - 2, q->name, sizeof q->name, m.info.japanese, down ? INK_RED : INK_WHITE);
    art_sign(x, y + 28, SIGN_LV);
    art_number(x + 30, y + 27, (unsigned)q->level, 2, 0, down ? INK_RED : INK_WHITE);
    art_sign(x, y + 52, SIGN_HP);
    art_number(x + 30, y + 50, (unsigned)q->hp, 4, 0, down ? INK_RED : q->hp > q->hp_most / 4 ? INK_WHITE : INK_YELLOW);
    art_slash(x + 79, y + 50);
    art_number(x + 87, y + 50, (unsigned)q->hp_most, 4, 0, down ? INK_RED : INK_WHITE);
    art_sign(x, y + 75, SIGN_MP);
    art_number(x + 30, y + 73, (unsigned)q->mp, 4, 0, down ? INK_RED : q->mp > q->mp_most / 4 ? INK_WHITE : INK_YELLOW);
    art_slash(x + 79, y + 73);
    art_number(x + 87, y + 73, (unsigned)q->mp_most, 4, 0, down ? INK_RED : INK_WHITE);
}

static void draw_card(void)
{
    static const char *const words[][2] = {
        { "Save over this quick save?", "It will be erased." },
        { "Load this quick save?", "Anything not saved will be lost." },
        { "Quick save done.", NULL },
        { "The quick save could not be written.", NULL },
        { "Another version of the game made this.", "It cannot be loaded here." },
        { "The quick save could not be read.", NULL }
    };
    const box *ask = &s_frame[s_frames - 1];
    int lines = words[m.card][1] ? 2 : 1, i;
    float y = floorf(ask->y + (ask->h - (float)lines * 26) / 2) + 1;
    if (card_shows()) {
        const quick_info *q = &m.info;
        float x = s_page.x + PARTY_W, right = s_page.x + 640 - 18, top = s_page.y;
        unsigned hours = q->seconds / 3600, gil = q->gil;
        for (i = 0; i < 3; i++)
            draw_member(s_page.x + 28, top + 11 + (float)(i * MEMBER), &q->party[i]);
        art_text(x + 18, top + 16, "Place", INK_CYAN);
        art_letters(x + 18, top + 50, q->place, sizeof q->place, q->japanese, INK_WHITE);
        art_text(x + 18, top + 96 + 20, "Time", INK_WHITE);
        art_number(right - 62, top + 96 + 23, hours > 99 ? 99 : hours, 2, 1, INK_WHITE);
        art_colon(right - 40, top + 96 + 25);
        art_number(right - 26, top + 96 + 23, q->seconds / 60 % 60, 2, 1, INK_WHITE);
        art_text(x + 18, top + 96 + 62, "Gil", INK_WHITE);
        art_number(right - 122, top + 96 + 65, gil, 10, 0, INK_WHITE);
        art_text(x + 18, top + 208 + 45, "Quick save", INK_WHITE);
        art_number(right - 74, top + 208 + 48, (unsigned)q->number, 6, 0, INK_WHITE);
    }
    for (i = 0; i < lines; i++)
        art_text(s_page.x + 24, y + (float)i * 26, words[m.card][i], INK_WHITE);
}

static void draw_prompt(void)
{
    char text[160];
    /* the menu button goes back, too: it is named where the controller is what the player holds */
    const char *back = on_pad() && input_pad_there() ? bind_menu_button(input_pad_kind()) : "Escape";
    float y = floorf(s_prompt.y + (s_prompt.h - 26) / 2) + 2;
    art_window(s_prompt);
    const char *press = touch() ? "a button" : input_pad_there() ? "a key or button" : "a key";
    if (language_wanted())
        snprintf(text, sizeof text, "「%s」の%sをおしてください。", language_say(bind_name(m.awaiting)), language_say(press));
    else
        snprintf(text, sizeof text, "Press %s for \"%s\".", press, bind_name(m.awaiting));
    art_text(s_prompt.x + 18, y, text, INK_WHITE);
    snprintf(text, sizeof text, language_wanted() ? "%s:もどる" : "%s: back", back);
    art_text(s_prompt.x + s_prompt.w - 18 - art_width(text), y, text, INK_CYAN);
}

static void draw(int w, int h)
{
    uint32_t colours[4];
    int i;
    art_measure(w, h);
    lay();
    if (!row_of(m.chosen) && s_rows && m.awaiting == NOTHING)
        m.chosen = s_row[0].item;
    game_look(colours);
    art_begin(colours);
    if (m.page != PAGE_CARD) {
        art_window(s_page);
        art_text(s_page.x + EDGE + 8, s_page.y + 13, m.page == PAGE_CONTROLS ? "Controls" : "Paused", INK_WHITE);
    }
    for (i = 0; i < s_frames; i++) {
        art_window(s_frame[i]);
        if (s_name[i])
            art_text(s_frame[i].x + 8, s_frame[i].y - NAME + 4, s_name[i], INK_CYAN);
    }
    if (m.page == PAGE_CARD)
        draw_card();
    for (i = 0; i < s_rows; i++)
        if (s_row[i].item != m.chosen)
            draw_row(&s_row[i]);
    if (row_of(m.chosen))
        draw_row(row_of(m.chosen));              /* its hand lies over the others */
    if (m.page == PAGE_CONTROLS && m.awaiting != NOTHING)
        draw_prompt();
    art_end();
}

/* ---- what is chosen --------------------------------------------------------------------------------------------------- */
static void look_at_quick(void)
{
    m.quick = quick_there();
    if (m.quick && !quick_get(&m.info))
        m.quick = 0;
}

static void show_card(int card)
{
    m.page = PAGE_CARD;
    m.card = card;
    m.chosen = card == CARD_SAVE_OVER || card == CARD_LOAD ? IT_YES : IT_DONE;
}

static void leave_card(void)
{
    m.chosen = m.card == CARD_SAVE_OVER || m.card == CARD_SAVED || m.card == CARD_NOT_SAVED ? IT_SAVE : IT_LOAD;
    m.page = PAGE_MENU;
}

static void save(void)
{
    int done = quick_save();
    look_at_quick();
    show_card(done ? CARD_SAVED : CARD_NOT_SAVED);
}

static void choose(int item)
{
    if (item == NOTHING || !can_choose(item))
        return;
    m.chosen = item;
    if (item >= IT_BIND) {
        m.awaiting = item - IT_BIND;
        return;
    }
    if (item != m.again && (item == IT_TITLE || item == IT_QUIT)) {      /* what is not saved would be lost: once more */
        m.again = item;
        return;
    }
    m.again = NOTHING;
    switch (item) {
    case IT_RESUME:
        m.shut = 1;
        break;
    case IT_SAVE:
        if (m.quick)
            show_card(CARD_SAVE_OVER);
        else
            save();
        break;
    case IT_LOAD:
        show_card(m.quick > 0 ? CARD_LOAD : CARD_FOREIGN);
        break;
    case IT_TITLE:
        m.shut = m.title = 1;
        break;
    case IT_QUIT:
        gfx_quit();
        break;
    case IT_FULL:
        host_fullscreen(!host_is_fullscreen());
        break;
#ifdef FF7_FILM_COMPUTE
    case IT_CINEMATICS:
        film_restore(cinematics() <= 0);
        break;
    case IT_BACKDROPS:
        backdrop_choose(backdrops() <= 0);
        break;
#endif
    case IT_LANGUAGE:
        language_next();
        break;
    case IT_CONTROLS:
        m.page = PAGE_CONTROLS;
        m.chosen = IT_BACK;
        break;
    case IT_FILES:
        want_files();
        break;
    case IT_STICK:
        bind_set_stick(!bind_stick());
        break;
    case IT_DEFAULTS:
        bind_defaults();
        break;
    case IT_BACK:
        m.page = PAGE_MENU;
        m.chosen = IT_CONTROLS;
        break;
    case IT_YES:
        if (m.card == CARD_SAVE_OVER)
            save();
        else if (quick_load())
            m.shut = 1;                          /* the game goes on from there: there is nothing left to draw over */
        else
            show_card(CARD_NOT_LOADED);
        break;
    case IT_NO:
    case IT_DONE:
        leave_card();
        break;
    }
}

/* one step back, by any of the keys and buttons for it: from a card or a page to the menu, and out of that */
static void back(void)
{
    if (m.awaiting != NOTHING)
        m.awaiting = NOTHING;
    else if (m.page == PAGE_CARD)
        leave_card();
    else if (m.page == PAGE_CONTROLS)
        choose(IT_BACK);
    else
        m.shut = 1;
}

/* ---- from line to line ---------------------------------------------------------------------------------------------------- */
static void turn(int item, int percent)
{
    game_set_volume(item == IT_SOUND, percent < 0 ? 0 : percent > 100 ? 100 : percent);
}

static int beside(const row *from, int way)
{
    const row *best = NULL;
    float least = 1e9f;
    int i, pass;
    if (way == GO_UP || way == GO_DOWN) {
        /* the next one in the column; at its end the other column of the lists, or the column again */
        float sign = way == GO_DOWN ? 1 : -1;
        for (pass = 0; pass < 2 && !best; pass++)
            for (i = 0; i < s_rows; i++) {
                const row *r = &s_row[i];
                float away = (r->b.y - from->b.y) * sign;
                int same = r->b.x < from->b.x + from->b.w - 1 && from->b.x < r->b.x + r->b.w - 1;
                if (r == from || (!pass && (!same || away <= 0)))
                    continue;
                if (pass && (m.page == PAGE_MENU && s_row[s_rows - 1].column != s_row[0].column ? r->column == from->column : !same))
                    continue;
                if (away < least) {
                    least = away;
                    best = r;
                }
            }
    } else {
        float sign = way == GO_RIGHT ? 1 : -1;
        for (pass = 0; pass < 2 && !best; pass++)
            for (i = 0; i < s_rows; i++) {
                const row *r = &s_row[i];
                float over = (r->b.x - from->b.x) * sign, off = fabsf(r->b.y + r->b.h / 2 - from->b.y - from->b.h / 2);
                if (r == from || (pass ? over >= 0 : over <= 0))
                    continue;
                if (off * 4 + over < least) {    /* the nearest line; at the end the far column */
                    least = off * 4 + over;
                    best = r;
                }
            }
    }
    return best ? best->item : from->item;
}

static void go(int way)
{
    const row *r = row_of(m.chosen);
    if (m.awaiting != NOTHING || !r)
        return;
    if (is_slider(m.chosen) && (way == GO_LEFT || way == GO_RIGHT)) {
        int now = game_volume(m.chosen == IT_SOUND);
        turn(m.chosen, way == GO_LEFT ? (now - 1) / 5 * 5 : (now / 5 + 1) * 5);
        return;
    }
    m.chosen = beside(r, way);
    m.again = NOTHING;
}

/* a new direction at once; the same one again after 24 ticks, and then after every 6 */
static void ways_held(int *kept, int now)
{
    int fresh = now & ~*kept;
    *kept = now;
    if (fresh) {
        m.way = fresh & -fresh;
        m.wait = 24;
        go(m.way);
    }
}

static void ways_go_on(double ticks)
{
    if (!m.way || !((m.key_ways | m.pad_ways) & m.way)) {
        m.way = 0;
        return;
    }
    m.wait -= ticks;
    if (m.wait <= 0) {
        m.wait += 6;
        go(m.way);
    }
}

/* ---- what the player does (os/input.cpp) -------------------------------------------------------------------------------------- */
void menu_key(int vk, int key, int down)
{
    static const struct { int vk, way; } way[4] = { { 38, GO_UP }, { 39, GO_RIGHT }, { 40, GO_DOWN }, { 37, GO_LEFT } };
    int i;
    if (down && m.awaiting != NOTHING && vk != 27) {
        if (!touch() && bind_take(DEV_KEYS, m.awaiting, key))
            m.awaiting = NOTHING;
        return;
    }
    for (i = 0; i < 4; i++)
        if (vk == way[i].vk)
            ways_held(&m.key_ways, down ? m.key_ways | way[i].way : m.key_ways & ~way[i].way);
    if (!down)
        return;
    if (vk == 13)
        choose(m.chosen);
    else if (vk == 8 || vk == 27)
        back();
}

void menu_pad(unsigned fresh, unsigned held)
{
    int i;
    if (fresh >> 7 & 1) {
        back();
        return;
    }
    if (m.awaiting != NOTHING) {
        for (i = 0; i < 16; i++)
            if (fresh >> i & 1 && bind_take(DEV_PAD, m.awaiting, bind_code_of_bit(i))) {
                m.awaiting = NOTHING;
                m.pad_ways = (int)((held >> 12 | held >> 16) & 15);      /* a cross that was bound does not move, too */
                break;
            }
        return;
    }
    ways_held(&m.pad_ways, (int)((held >> 12 | held >> 16) & 15));
    if (fresh & 1)
        choose(m.chosen);
    else if (fresh >> 1 & 1)
        back();
}

void menu_back(void) { back(); }

/* a press or a finger on a line; the slider goes where it is */
static void slide_to(int item, float px, float py)
{
    const row *r = row_of(item);
    box b;
    float x, y;
    if (!r)
        return;
    b = slider_of(r);
    art_place(px, py, &x, &y);
    if (x >= b.x - 12)
        turn(item, (int)floorf((x - b.x - 6) / (b.w - 13) * 20 + 0.5f) * 5);
}

static int stops_waiting(void)
{
    if (m.awaiting == NOTHING)
        return 0;
    m.awaiting = NOTHING;
    return 1;
}

void menu_point(float x, float y, int pressed)
{
    int item = item_at(x, y);
    if (pressed && stops_waiting())
        return;
    if (item == NOTHING || m.awaiting != NOTHING)
        return;
    if (item != m.chosen)
        m.again = NOTHING;
    m.chosen = item;
    if (pressed && is_slider(item))
        slide_to(item, x, y);
    else if (pressed)
        choose(item);
}

/* a tap is down and up on the same line */
void menu_touch(int id, int phase, float x, float y)
{
    int item = item_at(x, y);
    if (phase == HOST_TOUCH_DOWN) {
        m.finger = id;
        m.finger_on = stops_waiting() ? NOTHING : item;
        if (m.finger_on == NOTHING)
            return;
        if (item != m.chosen)
            m.again = NOTHING;
        m.chosen = item;
    }
    if (id != m.finger || m.finger_on == NOTHING)
        return;
    if (is_slider(m.finger_on))
        slide_to(m.finger_on, x, y);
    else if (phase == HOST_TOUCH_UP && item == m.finger_on)
        choose(item);
    if (phase == HOST_TOUCH_UP)
        m.finger_on = NOTHING;
}

/* ---- opening and shutting ----------------------------------------------------------------------------------------------------------- */
int pause_is_open(void) { return s_open; }
int pause_in_round(void) { return s_open ? s_round : 1; }        /* without the menu a quick save is only asked for there */

void pause_ask(void)
{
    if (s_open || s_asked || game_leaving())
        return;
    s_asked = 1;
    s_asked_at = gfx_ticks();
}

static void run(int in_round)
{
    int w, h;
    s_asked = 0;
    if (!art_open())
        return;
    memset(&m, 0, sizeof m);
    m.awaiting = m.again = m.finger_on = NOTHING;
    m.chosen = IT_RESUME;
    look_at_quick();
    host_window_pixels(&w, &h);
    art_measure(w, h);
    s_round = in_round;
    s_open = 1;
    input_pause(1);
    host_cursor(!touch());
    while (ff7_pump() && !m.shut) {
        if (m.page == PAGE_CONTROLS && !controls_there()) {      /* the last controller was pulled out */
            m.awaiting = NOTHING;
            choose(IT_BACK);
        }
        ways_go_on(gfx_still(draw));
        if (gfx_quitting())
            break;
    }
    host_cursor(0);
    input_pause(0);
    s_open = 0;
    if (m.title)
        game_to_title();
}

void pause_round(void)
{
    if (s_asked)
        run(1);
}

/* A loop of the game's own that does not come round to the main one: the fort's list, a long wait. */
void pause_shown(void)
{
    enum { ROUND_IS_LATE = 20 };
    if (s_asked && !s_open && gfx_ticks() - s_asked_at >= ROUND_IS_LATE)
        run(0);
}
