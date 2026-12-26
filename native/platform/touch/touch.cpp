/* touch.cpp: the fingers, what each of them holds, and the controls' places and pictures (touch.h). */
#include <math.h>
#include <string.h>

#include "../pause/menu.h"
#include "game.h"
#include "host.h"
#include "os.h"
#include "../os/os_int.h"
#include "pause.h"
#include "touch.h"

/* ---- the controls ------------------------------------------------------------------------------------- */
enum { LOW, ABOVE, PLACED, BACK, PAUSE };
enum { MOST = 16, WORDS = 24 };
struct control {
    char text[WORDS];
    int where;
    unsigned bits;
    float x, y;                                  /* PLACED: the middle, in the picture's space */
    box b;
    int held;                                    /* 1 a finger is on it, 2 one has just landed */
    int sign;                                    /* the picture on it: signs.h */
};
static control s_now[MOST], s_next[MOST];        /* what is on the glass; what the look that runs has offered */
static int s_nows, s_nexts;
static control s_gone[MOST];                     /* what was there a moment ago, going out: held is when it went */
static int s_gones;
static uint64_t s_gone_at[MOST], s_stick_at;     /* the ticks when they were last there */
static int s_stick, s_next_stick;                /* there is one */
static unsigned s_far, s_next_far;
static unsigned s_hold;

/* ---- the fingers ----------------------------------------------------------------------------------------- */
enum { NONE, DEAD, ON_CONTROL, ON_STICK, ON_PICTURE };
enum { FINGERS = 8 };
struct finger {
    int kind, id;
    float px, py, px0, py0;                      /* pixels */
    char text[WORDS];                            /* the control's */
    uint64_t since;
    int seen, up;                                /* a look has seen it; it was lifted */
    touch_finger f;
};
static finger s_finger[FINGERS];
static float s_sx, s_sy, s_dx, s_dy;             /* the stick's middle in art's space, and the thumb from it */
static int s_w = 640, s_h = 480;                 /* the window's pixels */

static uint64_t ticks_now(void) { return ff7_now_ns() * 60 / 1000000000u; }

static void to_picture(float px, float py, float *x, float *y)
{
    float k = (float)s_w / 640 < (float)s_h / 480 ? (float)s_w / 640 : (float)s_h / 480;
    *x = 320 + (px - (float)s_w / 2) / k;
    *y = 240 + (py - (float)s_h / 2) / k;
}

static void from_picture(float x, float y, float *ax, float *ay)
{
    float k = (float)s_w / 640 < (float)s_h / 480 ? (float)s_w / 640 : (float)s_h / 480;
    art_place((x - 320) * k + (float)s_w / 2, (y - 240) * k + (float)s_h / 2, ax, ay);
}

static float size(void) { return art_finger > 0 ? art_finger : 54; }

float touch_size(void)
{
    float x0, y0, x1, y1;
    from_picture(0, 0, &x0, &y0);
    from_picture(100, 0, &x1, &y1);
    return size() * 100 / (x1 - x0);
}

/* how far the thumb goes for the stick's whole way */
static float ring(void) { return size() * 1.15f; }

static control *find(control *c, int n, const char *text)
{
    for (; n-- > 0; c++)
        if (!strcmp(c->text, text))
            return c;
    return 0;
}

/* the control nearest to the place, whose box is at most 10 away */
static control *under(float ax, float ay)
{
    control *best = 0;
    float least = 10;
    for (int i = s_nows - 1; i >= 0; i--) {
        control *c = &s_now[i];
        float ox = fmaxf(fmaxf(c->b.x - ax, ax - c->b.x - c->b.w), 0), oy = fmaxf(fmaxf(c->b.y - ay, ay - c->b.y - c->b.h), 0);
        float d = fmaxf(ox, oy);
        if (d < least) {
            least = d;
            best = c;
        }
    }
    return best;
}

/* ---- offers -------------------------------------------------------------------------------------------- */
/* who goes first: the portrait on the way to the menu */
static int leader(void)
{
    for (int i = 0; i < 3; i++)
        if (partyMembers[i] < 11)
            return SIGN_FACE + partyMembers[i];
    return SIGN_NONE;
}

static control *put(const char *text, unsigned bits, int where)
{
    control *c = find(s_next, s_nexts, text);
    if (c) {
        c->bits |= bits;
        return c;
    }
    if (s_nexts == MOST)
        return &s_next[MOST - 1];
    c = &s_next[s_nexts++];
    memset(c, 0, sizeof *c);
    strncpy(c->text, text, WORDS - 1);
    c->bits = bits;
    c->where = where;
    c->sign = !strcmp(text, "Menu") ? leader() : sign_for(text, where == PLACED);
    return c;
}

void offer_stick(unsigned far)
{
    s_next_stick = 1;
    s_next_far = far;
}
void offer(const char *text, unsigned bits) { put(text, bits, LOW); }
void offer_above(const char *text, unsigned bits) { put(text, bits, ABOVE); }
void offer_back(unsigned bits) { put("Back", bits, BACK); }
void offer_at(float x, float y, const char *text, unsigned bits)
{
    control *c = put(text, bits, PLACED);
    c->x = x;
    c->y = y;
}

void offer_sign(const char *text, int sign)
{
    control *c = find(s_next, s_nexts, text);
    if (c)
        c->sign = sign;
}

/* A picture stands over the words. A control in a place of its own, whose size others reckon with, has it too. */
static void size_of(const char *text, int sign, float *w, float *h)
{
    float f = fmaxf(size(), 44);
    *h = sign ? floorf(f * 1.3f) : f;
    *w = fmaxf(art_width(text) + (sign ? 22.0f : 32.0f), *h * 1.12f);
}
void touch_control_size(const char *text, float *w, float *h)
{
    size_of(text, !strcmp(text, "Menu") ? leader() : sign_for(text, 0), w, h);
}

int touch_control(const char *text)
{
    for (int i = 0; i < FINGERS; i++)
        if (s_finger[i].kind == ON_CONTROL && !strcmp(s_finger[i].text, text))
            return s_finger[i].seen ? 1 : 2;
    return 0;
}

/* Where they are. The column at the lower right goes on to its left when it would reach too far up, and the one
 * at the upper right when it would come down to that. */
static void place(void)
{
    float gap = 8, h = fmaxf(size(), 44), wide = 0, wide_above = 0, x, y, top, low = art_h;
    int i;
    for (i = 0; i < s_nexts; i++) {
        control *c = &s_next[i];
        size_of(c->text, c->sign, &c->b.w, &c->b.h);
        if (c->where == LOW)
            wide = fmaxf(wide, c->b.w);
        else if (c->where == ABOVE)
            wide_above = fmaxf(wide_above, c->b.w);
    }
    top = art_h > 700 ? art_h - 5 * (h * 1.3f + gap) : art_h * 0.36f;
    x = art_w - 6 - wide;
    y = art_h - 10;
    for (i = 0; i < s_nexts; i++) {
        control *c = &s_next[i];
        if (c->where != LOW)
            continue;
        if (y - c->b.h < top && y < art_h - 10) {
            x -= wide + gap;
            y = art_h - 10;
        }
        c->b.x = x;
        c->b.y = y - c->b.h;
        c->b.w = wide;
        low = fminf(low, c->b.y);
        y -= c->b.h + gap;
    }
    x = art_w - 6 - wide_above;
    y = 6;
    for (i = 0; i < s_nexts; i++) {
        control *c = &s_next[i];
        if (c->where == ABOVE) {
            if (y + c->b.h + gap > low && y > 6) {
                x -= wide_above + gap;
                y = 6;
            }
            c->b.x = x;
            c->b.y = y;
            c->b.w = wide_above;
            y += c->b.h + gap;
        } else if (c->where == BACK) {
            c->b.x = 6;
            c->b.y = art_h - 10 - c->b.h;
        } else if (c->where == PAUSE) {
            c->b.w = c->b.h = h;
            c->b.x = c->b.y = 6;
        } else if (c->where == PLACED) {
            from_picture(c->x, c->y, &c->b.x, &c->b.y);
            if (sign_is_bubble(c->sign)) {       /* its tail points at whom it is for */
                float k = fmaxf(floorf(h / 26), 2);
                sign_size(c->sign, &c->b.w, &c->b.h);
                c->b.w *= k;
                c->b.h *= k;
                c->b.x += c->b.w / 2 - 23 * k;
            }
            c->b.x -= c->b.w / 2;
            c->b.y -= c->b.h / 2;
            c->b.x = fminf(fmaxf(c->b.x, 0), art_w - c->b.w);
            c->b.y = fminf(fmaxf(c->b.y, 0), art_h - c->b.h);
        }
    }
}

/* ---- what the host tells ------------------------------------------------------------------------------------ */
int touch_there(void) { return art_glass() && input_device() != 1; }

static void land(finger *f, int id, float px, float py)
{
    float ax, ay;
    control *c;
    memset(f, 0, sizeof *f);
    f->id = id;
    f->px = f->px0 = px;
    f->py = f->py0 = py;
    f->since = ticks_now();
    art_place(px, py, &ax, &ay);
    c = under(ax, ay);
    if (c) {
        f->kind = ON_CONTROL;
        memcpy(f->text, c->text, WORDS);
        return;
    }
    f->kind = ON_PICTURE;
    if (s_stick && ax < art_w * 0.45f) {
        int i;
        for (i = 0; i < FINGERS && s_finger[i].kind != ON_STICK; i++)
            ;
        if (i == FINGERS) {
            float r = ring();
            f->kind = ON_STICK;
            s_sx = fmaxf(ax, r * 0.6f);
            s_sy = fminf(ay, art_h - r * 0.6f);
            s_dx = s_dy = 0;
        }
    }
}

void touch_event(int id, int phase, float x, float y)
{
    int i, spare = -1;
    for (i = 0; i < FINGERS; i++) {
        finger *f = &s_finger[i];
        if (f->kind == NONE) {
            spare = i;
            continue;
        }
        if (f->id != id || f->up)
            continue;
        f->px = x;
        f->py = y;
        if (phase == HOST_TOUCH_UP) {
            f->up = 1;
            if (f->kind == DEAD)
                f->kind = NONE;
        }
        return;
    }
    if (phase == HOST_TOUCH_DOWN && spare >= 0)
        land(&s_finger[spare], id, x, y);
}

void touch_let_go(void)
{
    for (int i = 0; i < FINGERS; i++)
        s_finger[i].kind = s_finger[i].kind == NONE || s_finger[i].up ? NONE : DEAD;
    s_dx = s_dy = 0;
    s_hold = 0;
    pad_press(BY_TOUCH, 0);
}

/* ---- the picture's fingers -------------------------------------------------------------------------------------- */
touch_finger *touch_on_picture(int i)
{
    for (int k = 0; k < FINGERS; k++)
        if (s_finger[k].kind == ON_PICTURE && i-- == 0)
            return &s_finger[k].f;
    return 0;
}

int touch_tap(float *x, float *y)
{
    touch_finger *f;
    for (int i = 0; (f = touch_on_picture(i)) != 0; i++)
        if (f->lifted && !f->moved && !f->taken && f->ticks < 30) {
            f->taken = 1;
            *x = f->x0;
            *y = f->y0;
            return 1;
        }
    return 0;
}

void touch_hold(unsigned bits) { s_hold |= bits; }
void touch_press(unsigned bits)
{
    pad_press(BY_TOUCH, 0);
    pad_press(BY_TOUCH, bits);
}

/* ---- lists --------------------------------------------------------------------------------------------------------- */
int touch_list_run(touch_list *l)
{
    enum { HERE = 1, SCROLLS = 2, LONG = 36 };
    static float s_rest, s_speed;                /* the part of a row that is over; what is left of a stroke */
    static int s_flies;
    int moved = 0, i;
    touch_finger *f;
    float pitch = l->dy > 0 ? l->dy : l->h;
    int most = l->total - l->rows;
    float wide = l->dx * (float)(l->columns - 1) + l->w, high = l->dy * (float)(l->rows - 1) + l->h;
    float rows = 0;
    for (i = 0; (f = touch_on_picture(i)) != 0; i++) {
        float x = f->x - l->x, y = f->y - l->y;
        int c = l->dx > 0 ? (int)floorf((x + (l->dx - l->w) / 2) / l->dx) : 0, r = (int)floorf((y + (pitch - l->h) / 2) / pitch);
        int on = x >= -8 && y >= -4 && x < wide + 8 && y < high + 4;
        c = c < 0 ? 0 : c >= l->columns ? l->columns - 1 : c;
        r = r < 0 ? 0 : r >= l->rows ? l->rows - 1 : r;
        if (f->fresh && on) {
            f->taken = HERE;
            s_speed = s_rest = 0;
            s_flies = 0;
        }
        if (!f->taken)
            continue;
        if (f->moved && f->taken == HERE && most > 0 && fabsf(f->y - f->y0) > fabsf(f->x - f->x0))
            f->taken = SCROLLS;
        if (f->taken == SCROLLS) {
            rows -= f->dy / pitch;
            if (f->lifted)
                s_flies = 1;
            else
                s_speed = s_speed * 0.6f - f->dy / pitch * 0.4f;
            continue;
        }
        if (!on)
            continue;
        if (c != l->column || r != l->row) {
            l->column = c;
            l->row = r;
            moved = 1;
        }
        if (f->lifted && (f->ticks < LONG || f->moved))
            return 2;
    }
    if (s_flies) {
        rows += s_speed;
        s_speed *= 0.92f;
        if (fabsf(s_speed) < 0.02f)
            s_flies = 0;
    }
    if (rows != 0 && most > 0) {
        int whole, to;
        s_rest += rows;
        whole = (int)s_rest;
        s_rest -= (float)whole;
        to = l->first + whole;
        to = to < 0 ? 0 : to > most ? most : to;
        if (to != l->first) {
            l->first = to;
            moved = 1;
        } else if (whole)
            s_flies = 0;
    }
    return moved;
}

/* ---- the look ------------------------------------------------------------------------------------------------------- */
static void part_of_game(void)
{
    GraphicsState *g = GetGraphicsState();
    int run = g && testState ? g->runMode : 0;
    static const struct { int (*is)(int run); void (*look)(void); } part[] = {
#define PART(routine, look) { [](int r) -> int { return r == REF(routine); }, look }
        PART(RunFieldFrame, touch_field), PART(UpdateWorldMap, touch_world), PART(RunBattleFrame, touch_battle),
        PART(RunMenuModule, touch_menus), PART(RunCredits, touch_title), PART(RunGameOver, touch_title), PART(RunHighway, touch_highway),
        PART(RunChocoboRace, touch_chocobo), PART(RunSnowboard, touch_snowboard), PART(RunCondor, touch_condor),
        PART(UpdateSubmarine, touch_submarine), PART(RunCoaster, touch_coaster),
#undef PART
    };
    for (auto &p : part)
        if (run && p.is(run)) {
            p.look();
            return;
        }
}

static unsigned stick_bits(void)
{
    float r = ring(), d = sqrtf(s_dx * s_dx + s_dy * s_dy);
    static const unsigned way[8] = { ACT_RIGHT, ACT_RIGHT | ACT_DOWN, ACT_DOWN, ACT_DOWN | ACT_LEFT,
                                     ACT_LEFT, ACT_LEFT | ACT_UP, ACT_UP, ACT_UP | ACT_RIGHT };
    if (d < r * 0.22f)
        return 0;
    return way[(int)floorf(atan2f(s_dy, s_dx) / 0.78539816f + 8.5f) & 7] | (d > r * 0.72f ? s_far : 0);
}

/* what is offered no more goes out slowly, unless something else has come where it was */
enum { GOES = 12 };
static void let_go(void)
{
    uint64_t now = ticks_now();
    int i, k, n = 0;
    for (i = 0; i < s_nows && s_gones < MOST; i++)
        if (!find(s_next, s_nexts, s_now[i].text) && !find(s_gone, s_gones, s_now[i].text)) {
            s_gone[s_gones] = s_now[i];
            s_gone_at[s_gones++] = now;
        }
    for (i = 0; i < s_gones; i++) {
        const box a = s_gone[i].b;
        int stays = now - s_gone_at[i] < GOES;
        for (k = 0; k < s_nexts && stays; k++) {
            const box b = s_next[k].b;
            stays = a.x >= b.x + b.w || b.x >= a.x + a.w || a.y >= b.y + b.h || b.y >= a.y + a.h;
        }
        if (stays) {
            s_gone[n] = s_gone[i];
            s_gone_at[n++] = s_gone_at[i];
        }
    }
    s_gones = n;
    if (s_next_stick)
        s_stick_at = now;
}

void touch_look(void)
{
    unsigned held = 0;
    uint64_t now = ticks_now();
    int i, there = touch_there();
    if (pause_is_open())
        return;
    if (!there) {
        s_nows = s_stick = 0;
        return;
    }
    host_window_pixels(&s_w, &s_h);
    if (s_w < 1 || s_h < 1)
        s_w = 640, s_h = 480;
    art_measure(s_w, s_h);

    /* the fingers as they are now */
    for (i = 0; i < FINGERS; i++) {
        finger *f = &s_finger[i];
        touch_finger *t = &f->f;
        float x, y;
        if (f->kind < ON_CONTROL)
            continue;
        t->id = f->id;
        t->ticks = (int)(now - f->since);
        if (hypotf(f->px - f->px0, f->py - f->py0) * art_w > (float)s_w * size() * 0.25f)
            t->moved = 1;
        if (f->kind == ON_STICK && f->up && !t->moved && t->ticks < 15) {
            f->kind = ON_PICTURE;                /* it was a tap */
            f->seen = 0;
        }
        to_picture(f->px, f->py, &x, &y);
        t->fresh = !f->seen;
        t->lifted = f->up;
        if (t->fresh) {
            to_picture(f->px0, f->py0, &t->x0, &t->y0);
            t->x = t->x0;
            t->y = t->y0;
        }
        t->dx = x - t->x;
        t->dy = y - t->y;
        t->x = x;
        t->y = y;
        if (f->kind == ON_STICK) {
            float ax, ay, d, r = ring();
            art_place(f->px, f->py, &ax, &ay);
            s_dx = ax - s_sx;
            s_dy = ay - s_sy;
            d = sqrtf(s_dx * s_dx + s_dy * s_dy);
            if (d > r) {                         /* the ring follows a thumb that goes further */
                s_sx += s_dx * (1 - r / d);
                s_sy += s_dy * (1 - r / d);
                s_dx *= r / d;
                s_dy *= r / d;
            }
        }
    }

    s_nexts = 0;
    s_next_stick = 0;
    s_next_far = 0;
    s_hold = 0;
    put("\001", 0, PAUSE);
    part_of_game();
    place();
    let_go();
    memcpy(s_now, s_next, sizeof s_now);
    s_nows = s_nexts;
    s_stick = s_next_stick;
    s_far = s_next_far;

    held = s_hold;
    for (i = 0; i < FINGERS; i++) {
        finger *f = &s_finger[i];
        if (f->kind == ON_CONTROL) {
            control *c = find(s_now, s_nows, f->text);
            if (!c)
                f->kind = DEAD;                  /* it is gone: the finger does not take what comes in its place */
            else {
                c->held = f->up ? 0 : f->seen ? 1 : 2;
                if (!f->up || !f->seen)
                    held |= c->bits;
                if (c->where == PAUSE && !f->seen)
                    pause_ask();
            }
        } else if (f->kind == ON_STICK) {
            if (!s_stick)
                f->kind = DEAD;
            else if (!f->up)
                held |= stick_bits();
        }
        f->seen = 1;
        if (f->up)
            f->kind = NONE;
    }
    pad_press(BY_TOUCH, held);
}

/* ---- the picture -------------------------------------------------------------------------------------------------------- */
static void draw_stick(void)
{
    float r = ring(), x = r + 14, y = art_h - r - 14, dx = 0, dy = 0, k = r * 0.44f;
    int i, on = 0;
    for (i = 0; i < FINGERS; i++)
        if (s_finger[i].kind == ON_STICK)
            on = 1;
    if (on) {
        x = s_sx;
        y = s_sy;
        dx = s_dx;
        dy = s_dy;
    }
    art_disc(x, y, r, 0, on);
    x += dx * 0.75f;
    y += dy * 0.75f;
    sign_draw(s_far && sqrtf(dx * dx + dy * dy) > r * 0.72f ? SIGN_ORB_FAR : SIGN_ORB, x - k, y - k, 2 * k, 2 * k, 0);
}

/* A window with what the control stands for in it, and its words on the lower edge. */
static void draw_control(const control *c, float seen)
{
    int held = seen == 1 && touch_control(c->text) != 0, lift = 28;
    box b = c->b;
    float w, h, k;
    art_opacity(held || sign_is_bubble(c->sign) ? seen : seen * 0.85f);
    if (sign_is_bubble(c->sign)) {               /* it goes up and down, as the game's hand does */
        sign_draw(c->sign, b.x, b.y - (ticks_now() >> 4 & 1 ? 2.0f : 0.0f), b.w, b.h, held);
        return;
    }
    art_window_held(b, held);
    if (c->where == PAUSE) {
        art_pause(b, held);
        return;
    }
    if (!c->sign)
        lift = (int)(b.h + 24) / 2;
    else if (sign_fills(c->sign)) {
        sign_draw(c->sign, b.x + 7, b.y + 7, b.w - 14, b.h - 14, held);
        art_shade(b.x + 7, b.y + b.h - 29, b.w - 14, 22);
    } else {
        float room = b.h - 38;
        sign_size(c->sign, &w, &h);
        k = w > 0 && h > 0 ? fminf((b.w - 20) / w, room / h) : 0;
        if (k > 1)
            k = k < 2 ? 1 : floorf(k);
        w *= k;
        h *= k;
        sign_draw(c->sign, b.x + (b.w - w) / 2, b.y + 9 + (room - h) / 2, w, h, held);
    }
    art_text(b.x + (b.w - art_width(c->text)) / 2, b.y + b.h - (float)lift, c->text, held ? INK_YELLOW : INK_WHITE);
}

void touch_draw(int w, int h)
{
    uint32_t window[4];
    uint64_t now = ticks_now();
    int stick = s_stick_at && now - s_stick_at < GOES;
    if (!touch_there() || !art_open() || (!s_nows && !s_gones && !stick))
        return;
    art_measure(w, h);
    game_look(window);
    art_begin(window);
    if (stick) {
        art_opacity(s_stick ? 1 : 1 - (float)(now - s_stick_at) / GOES);
        draw_stick();
    }
    for (int i = 0; i < s_gones; i++)
        if (now - s_gone_at[i] < GOES)
            draw_control(&s_gone[i], 1 - (float)(now - s_gone_at[i] + 1) / (GOES + 1));
    for (int i = 0; i < s_nows; i++)
        draw_control(&s_now[i], 1);
    art_opacity(1);
    art_end();
}
