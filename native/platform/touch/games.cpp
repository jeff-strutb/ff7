/* games.cpp: the small games, by touch (touch.h).
 *
 * Each of them reads the buttons as the console had them. Here is what each button does there, told to the finger:
 * lists, cards, units and the sight are touched where they are seen, and what has no picture is a control that is
 * named by what it does. A place that is touched is written into the game's own cursor; only then is the button
 * pressed that chooses it, so that all that belongs to a choice goes the game's own way. */
#include <math.h>
#include "game.h"
#include "host.h"
#include "touch.h"
#include "../gfx/fort_map.h"

/* ---- controls beside each other ----------------------------------------------------------------------------- */
struct key { const char *text; unsigned bits; };

static int upright(void) { return art_h > 700; }

/* Rows of controls in the lower right corner, the lowest first; an entry without text is a gap. */
static void offer_rows(const key *k, int columns, int rows)
{
    float h = 0, x = art_w - 6, x0, y0, x1, y1, s, w, tall;
    int wide, high, c, r;
    host_window_pixels(&wide, &high);
    if (wide < 1 || high < 1)
        return;
    art_place(0, 0, &x0, &y0);
    art_place((float)wide, (float)high, &x1, &y1);
    s = fminf((float)wide / 640, (float)high / 480);
    for (c = 0; c < columns * rows; c++)
        if (k[c].text) {
            touch_control_size(k[c].text, &w, &tall);
            h = fmaxf(h, tall);
        }
    for (c = columns - 1; c >= 0; c--) {
        float most = 0;
        for (r = 0; r < rows; r++)
            if (k[r * columns + c].text) {
                touch_control_size(k[r * columns + c].text, &w, &tall);
                most = fmaxf(most, w);
            }
        for (r = 0; r < rows; r++) {
            const key *e = &k[r * columns + c];
            float px = (x - most / 2 - x0) / (x1 - x0) * (float)wide;
            float py = (art_h - 10 - h / 2 - (float)r * (h + 8) - y0) / (y1 - y0) * (float)high;
            if (e->text)
                offer_at(320 + (px - (float)wide / 2) / s, 240 + (py - (float)high / 2) / s, e->text, e->bits);
        }
        x -= most + 8;
    }
}

/* goes on by a tap anywhere, or by the control that says so */
static void go_on(const char *text, unsigned bits)
{
    float x, y;
    offer(text, bits);
    if (touch_tap(&x, &y))
        touch_press(bits);
}

/* a list that stands still, `rows` lines; returns the line that was chosen, or -1; *row goes with the finger */
static int lines(float x, float y, float w, float h, float dy, int rows, int *row)
{
    touch_list l = { x, y, w, h, 0, dy, 1, rows, 0, 0, 0, *row };
    int what = touch_list_run(&l);
    *row = l.row;
    return what == 2 ? l.row : -1;
}

/* ---- the motorcycle -------------------------------------------------------------------------------------------- */
/* Up and down let him ride ahead and fall back. A blow is struck to the side that is touched, too. */
void touch_highway(void)
{
    static const key blows[] = { { "Left", ACT_SWITCH }, { "Right", ACT_OK } };
    float x, y;
    if (!highwayRunning || highwayInputLocked || highwayIsOver)
        return;
    offer_stick(0);
    offer_rows(blows, 2, 1);
    if (touch_tap(&x, &y))
        touch_press(x < 320 ? ACT_SWITCH : ACT_OK);
}

/* ---- the chocobo race ----------------------------------------------------------------------------------------- */
static void bets(void)
{
    touch_finger *f;
    int i;
    if (raceFadeStep > 0)
        return;
    if (!playerInRace) {
        touch_list cards = { 14, 88, 64, 66, 68, 68, 5, 3, 0, 0, betColumn, betRow };
        int what = touch_list_run(&cards);
        if (what) {
            betColumn = cards.column;
            betRow = cards.row;
            betBlinkCount = 0;
        }
        if (what == 2)
            touch_press(ACT_OK);
    }
    offer("Start race", ACT_START);
    /* the racer in the window: another one by a stroke to the side, too */
    offer("Next", ACT_PAGE_DOWN);
    offer("Previous", ACT_PAGE_UP);
    for (i = 0; (f = touch_on_picture(i)) != 0; i++)
        if (!f->taken && f->moved && f->x0 > 380 && f->x0 < 630 && f->y0 > 215 && f->y0 < 425 && fabsf(f->x - f->x0) > 30) {
            f->taken = 1;
            touch_press(f->x < f->x0 ? ACT_PAGE_DOWN : ACT_PAGE_UP);
        }
}

static void ride(void)
{
    const ChocoboRacer *me = &chocoboRacers[0];
    int rides = playerInRace && !me->finished;
    if (raceFadeStep > 0)
        return;
    if (raceDecided) {
        if (!rides) {
            go_on("Result", ACT_START);
            return;
        }
        offer_above("End race", ACT_START);
    }
    if (!rides)
        return;
    offer_above(me->ridesItself ? "Take the reins" : "Let it run", ACT_ASSIST);
    if (!me->ridesItself) {
        offer_stick(0);
        if (me->stamina > 0) {
            offer("Sprint", ACT_OK);
            offer("Slower", ACT_CANCEL);
            offer("Faster", ACT_SWITCH);
        }
    }
    /* both held give stamina back, a little at a time; sideways a fourth below would cover the game's sign */
    if (me->stamina < me->maxStamina)
        (upright() ? offer : offer_above)("Recover", ACT_PAGE_DOWN | ACT_TARGET);
}

void touch_chocobo(void)
{
    if (raceLeaves)
        return;
    if (raceStage == 1)
        bets();
    else if (raceStage == 3)
        ride();
    else if (raceStage == 5 && resultFrames >= 160 && raceFadeStep <= 0)
        go_on("Next", ACT_OK);
}

/* ---- the snowboard -------------------------------------------------------------------------------------------- */
/* one of the panel's own menus; returns the line that was chosen, or -1 */
static int slope_menu(int number, int *row)
{
    const PanelMenu *m = AT(PanelMenu *, (number * 20 + REF(panelMenus)));
    return lines((float)m->frameX, (float)m->textY - 6, (float)m->frameWidth, 30, 32, m->lineCount, row);
}

static void slope(void)
{
    int step = snowboard->riderStep & 0xff, stands = step == 16 || (step >= 19 && step <= 21) || step == 25;
    offer_stick(0);
    if (!stands) {
        offer("Jump", ACT_CANCEL);
        offer("Hard turn", ACT_PAGE_DOWN);
    }
    if (!stands && (snowboard->speed > 256 || step == 22 || touch_control("Brake")))
        offer("Brake", ACT_SWITCH);
    else
        offer("Push off", ACT_UP);
}

void touch_snowboard(void)
{
    int row;
    if (!snowboardRunning || !snowboard)
        return;
    if (snowboardStepRoutine == REF(ShowStartStep)) {
        slope();
        if (snowboardStepCount < 250)
            offer_above("Skip", ACT_START);
    } else if (snowboardStepRoutine == REF(RaceStep) && !snowboard->isPaused) {
        slope();
        if (!snowboardInStory)
            offer_above("Options", ACT_START);
    } else if (snowboardStepRoutine == REF(RaceStep)) {
        if (snowboardInStory) {
            go_on("Go on", ACT_START);
            return;
        }
        row = pauseCursor;
        if (slope_menu(pauseMenu, &row) >= 0)
            touch_press(ACT_OK);
        pauseCursor = (s16)row;
        if (pauseMenu >= 2) {                    /* the game has no way back from these */
            offer_back(0);
            if (touch_control("Back") == 2) {
                pauseCursor = pauseMenu == 4;
                pauseMenu = pauseMenu == 2 ? 1 : 2;
            }
        }
    } else if (snowboardStepRoutine == REF(EndMenuStep)) {
        row = endMenuChoice;
        if (slope_menu(5, &row) >= 0)
            touch_press(ACT_OK);
        endMenuChoice = row;
    }
}

/* ---- Fort Condor ------------------------------------------------------------------------------------------------ */
/* The map's points are two of the picture's, and it begins 20 below the upper edge. */
static float map_x(float x) { return (float)fortViewX + 160 + (x - 320) / FortZoom() / 2; }
static float map_y(float y) { return (float)fortViewY + 110 + (y - 240) / FortZoom() / 2; }
static float seen_x(float x) { return 320 + (x - (float)fortViewX - 160) * 2 * FortZoom(); }
static float seen_y(float y) { return 240 + (y - (float)fortViewY - 110) * 2 * FortZoom(); }
static int on_map(float x, float y)
{
    const int left = -FortMargin(0), above = -FortMargin(1);
    x = map_x(x) - (float)fortViewX;
    y = map_y(y) - (float)fortViewY;
    return x >= (float)left && x <= (float)(320 - left) && y >= (float)above && y <= (float)(220 - above);
}

static unsigned s_fort_next;                     /* pressed at the next look, when the game has seen the cursor's place */
static float s_drag_x, s_drag_y;                 /* the part of a point that is over */

/* a drag takes the map with it; the pointer keeps its place on the screen, as when the game scrolls */
static void drag_map(void)
{
    touch_finger *f = touch_on_picture(0);
    int x, y, n;
    if (!f)
        return;
    if (f->fresh)
        s_drag_x = s_drag_y = 0;
    if (!f->moved)
        return;
    if (!f->taken) {                             /* what it has moved until it was a drag counts, too */
        f->taken = 1;
        s_drag_x = f->x0 - f->x + f->dx;
        s_drag_y = f->y0 - f->y + f->dy;
    }
    s_drag_x -= f->dx;
    s_drag_y -= f->dy;
    x = (int)(s_drag_x / 2);
    y = (int)(s_drag_y / 2);
    s_drag_x -= (float)(x * 2);
    s_drag_y -= (float)(y * 2);
    if (!x && !y)
        return;
    int was_x = fortViewX, was_y = fortViewY;
    for (n = x < 0 ? -x : x; n > 0; n--)
        ScrollFortView(x < 0 ? ACT_LEFT : ACT_RIGHT);
    for (n = y < 0 ? -y : y; n > 0; n--)
        ScrollFortView(y < 0 ? ACT_UP : ACT_DOWN);
    x = fortViewX - was_x;
    y = fortViewY - was_y;
    if (fortState)
        return;
    if (fortCursorMode == 3) {
        fortTargetX += x;
        fortTargetY += y;
    } else {
        fortCursorX += x;
        fortCursorY += y;
        DropFortChoice();
        fortCursorMoved = 1;
    }
}

/* the place that was tapped, or that of the unit nearest to it */
static int tapped_place(s16 *x, s16 *y)
{
    float tx, ty, least = 16 * 16;
    int i;
    if (!touch_tap(&tx, &ty) || !on_map(tx, ty))
        return 0;
    tx = map_x(tx);
    ty = map_y(ty);
    *x = (s16)tx;
    *y = (s16)fminf(ty, (float)(fortViewY + 204 + FortMargin(1)));
    for (i = 0; i < 40; i++) {
        const FortUnit *u = &fortUnits[i];
        float dx = (float)u->x - tx, dy = (float)u->y - ty;
        if (u->flags && !u->fadeTime && dx * dx + dy * dy < least) {
            least = dx * dx + dy * dy;
            *x = u->x;
            *y = u->y;
        }
    }
    return 1;
}

static void fort_speed(void)
{
    if (fortSpeed > 1)
        offer("Slower", ACT_PAGE_UP);
    if (fortSpeed < 4)
        offer("Faster", ACT_PAGE_DOWN);
}

/* the ring turns with the finger, and by itself to the unit that was touched */
static void fort_ring(void)
{
    static int s_to = -1;                        /* the place it turns to */
    touch_finger *f = touch_on_picture(0);
    float x, y;
    int i, turn = 0;
    offer("Hire", ACT_OK);
    offer_back(ACT_CANCEL);
    if (hirePlaceAngle <= 0 || hireKindCount <= 0)
        return;
    if (f && f->moved) {
        s_to = -1;
        turn = (int)(f->dx * -5);
        if (f->lifted)
            s_to = ((hireWheelAngle & 0xfff) + hirePlaceAngle / 2) / hirePlaceAngle % hireKindCount;
    } else if (touch_tap(&x, &y)) {
        float least = 70 * 70;
        int best = -1;
        for (i = 0; i < hireKindCount; i++) {
            float a = (float)(i * hirePlaceAngle - (hireWheelAngle & 0xfff)) * 6.2831853f / 4096;
            float dx = x - (320 + sinf(a) * 155), dy = y - (207 + cosf(a) * 45), d = dx * dx + dy * dy;
            if (d < least) {
                least = d;
                best = i;
            }
        }
        if (best >= 0 && best == hireFrontPlace && s_to < 0)
            touch_press(ACT_OK);
        else if (best >= 0)
            s_to = best;
    }
    if (s_to >= hireKindCount)
        s_to = 0;
    if (s_to >= 0) {
        turn = (s_to * hirePlaceAngle - hireWheelAngle) & 0xfff;
        turn = turn > 0x800 ? turn - 0x1000 : turn;
        turn = turn > 96 ? 96 : turn < -96 ? -96 : turn;
        if (!turn)
            s_to = -1;
    }
    if (turn) {
        hireWheelSpeed = 0;
        hireWheelAngle += turn;
        hireRingYaw += turn;
    }
}

/* the unit looks to where the finger is, as far as it can turn */
static void fort_aim(void)
{
    touch_finger *f = touch_on_picture(0);
    const FortUnit *u = &fortUnits[chosenFortUnit < 0 ? 0 : chosenFortUnit];
    offer("Done", ACT_OK);
    offer_back(ACT_CANCEL);
    if (f && on_map(f->x, f->y)) {
        float a = atan2f(seen_x(u->x) - f->x, f->y - seen_y(u->y)) * 4096 / 6.2831853f;
        hireWheelAngle = (s16)(512 + (a < -512 ? -512 : a > 512 ? 512 : a));
    }
}

/* the units that stand at one place, side by side in rows of seven */
static void fort_list(void)
{
    int columns = fortListCount < 7 ? fortListCount : 7, choice;
    if (fortPaused != 2 || columns < 1)
        return;
    offer_back(ACT_CANCEL);
    touch_list l = { seen_x(fortListX), seen_y(fortListY), 64, 64, 64, 64, columns, (fortListCount - 1) / 7 + 1, 0, 0,
                     fortListChoice % 7, fortListChoice / 7 };
    int what = touch_list_run(&l);
    choice = l.row * 7 + l.column;
    if (!what || choice >= fortListCount)
        return;
    if (choice != fortListChoice) {
        fortListChoice = (s16)choice;
        chosenFortUnit = AT(FortListEntry *, (choice * 44 + REF(fortUnitList)))->slot;
        SetFortUnitTitle(fortUnits[chosenFortUnit].kind, chosenFortUnit);
        UpdateFortUnitHealth();
        PlayFortSound(1, 4);
    }
    if (what == 2)
        touch_press(ACT_OK);
}

static void fort_question(void)
{
    int row = fortHandOffsetY / 16, is = lines(80, 164, 440, 28, 32, 2, &row);
    fortHandOffsetY = (s16)(row * 16);
    offer_back(ACT_CANCEL);
    if (is >= 0)
        touch_press(ACT_OK);
}

/* something has happened to a unit, and the battle waits */
static void fort_notice(void)
{
    float x, y;
    offer("Carry on", ACT_CANCEL);
    offer("Give orders", ACT_OK);
    if (fortNotice == 1)
        offer("Watch", ACT_SWITCH);
    if (touch_tap(&x, &y) && x > 60 && x < 580 && y > 60 && y < 170)
        touch_press(ACT_OK);
}

static void fort_orders(void)
{
    float x, y;
    int row = fortOrderCursor, is = -1;
    offer_back(ACT_CANCEL);
    if (fortOrderCount) {
        is = lines(seen_x((float)fortPanelX + 56), seen_y((float)fortPanelY + 16), 132, 32, 32, fortOrderCount, &row);
        if (row != fortOrderCursor) {
            fortOrderCursor = (s16)row;
            fortHandOffsetY = (s16)(fortMenuHandY + row * 16);
            PlayFortSound(1, 4);
        }
    }
    if (is >= 0)
        touch_press(ACT_OK);
    else if (touch_tap(&x, &y))                  /* beside the menu: it shuts */
        touch_press(ACT_CANCEL);
}

static void fort_map(void)
{
    s16 x, y;
    drag_map();
    if (fortCursorMode == 3) {
        offer_back(ACT_CANCEL);
        if (tapped_place(&x, &y)) {
            fortTargetX = x;
            fortTargetY = y;
            s_fort_next = ACT_OK;
        }
        return;
    }
    if (fortPhase == 1)
        offer("Start battle", ACT_CANCEL);
    else {                                       /* its help is a table of the buttons and is not offered */
        fort_speed();
        offer_above("Halt", ACT_START);
    }
    if (tapped_place(&x, &y)) {
        fortCursorX = x;
        fortCursorY = y;
        DropFortChoice();
        fortCursorMoved = 1;
        s_fort_next = ACT_OK;
    }
}

void touch_condor(void)
{
    unsigned then = s_fort_next;
    s_fort_next = 0;
    if (condorHasEnded || fortRequest >= 4)
        return;
    switch (fortState) {
    case 0:
        if (then && !fortNotice && fortCursorMode != 2)
            touch_press(then);
        else if (fortNotice)
            fort_notice();
        else if (fortCursorMode == 2)
            fort_orders();
        else if (!fortOutcome)
            fort_map();
        break;
    case 7:
        fort_ring();
        break;
    case 8:
    case 16:
        fort_aim();
        break;
    case 9:
        drag_map();
        offer("Go on", ACT_START);
        break;
    case 10:
        fort_question();
        break;
    case 11:
        if (fortMessageY == 64)
            go_on("Next", ACT_OK);
        break;
    case 14: {
        float x, y;
        offer_back(ACT_ASSIST);
        if (touch_tap(&x, &y))
            touch_press(ACT_ASSIST);
        break;
    }
    case 15:
        fort_list();
    }
}

/* ---- the submarine --------------------------------------------------------------------------------------------- */
static void leave_question(void)
{
    float x, y, yes = (float)(subQuitLetter6X + subHudCentreX), no = (float)(subQuitLetter8X + subHudCentreX);
    float top = (float)(subQuitLetter6Y + subHudCentreY), reach = touch_size() / 2;
    offer_back(ACT_ASSIST);
    if (!touch_tap(&x, &y) || fabsf(y - top - 8) > reach + 8 || x < fminf(yes, no) - reach || x > fmaxf(yes, no) + 16 + reach)
        return;
    if (fabsf(x - yes - 8) < fabsf(x - no - 8))
        subPauseFlags |= 8;
    else
        subPauseFlags &= ~8;
    SetSubQuitAnswer(subPauseFlags & 8);
    touch_press(ACT_OK);
}

void touch_submarine(void)
{
    static const key ways[] = { { 0, 0 }, { "Torpedo", ACT_SWITCH }, { 0, 0 }, { "Slower", ACT_CANCEL },
                                { "Dive", ACT_CAMERA }, { "Faster", ACT_MENU }, { "Rise", ACT_PAGE_UP }, { 0, 0 } };
    if (!subStageRuns || subPauseFlags & 2)
        return;
    if (subPauseFlags & 1) {                     /* it stands still */
        subShownMessages &= ~1;                  /* a table of the keys */
        if ((subPauseFlags & 5) == 5) {
            leave_question();
            return;
        }
        offer("Go on", ACT_START);
        if (subStage)
            offer("Leave", ACT_ASSIST);
        return;
    }
    if (subOutcome)
        return;
    offer_stick(0);
    offer_rows(ways, 2, 4);
    offer_above("View", ACT_TARGET);
    if (upright())                               /* sideways the column is full */
        offer_above("Chart", ACT_PAGE_DOWN);     /* the whole sea from above */
    else
        offer_at(652, 31, "Chart", ACT_PAGE_DOWN);
    if (subStage)
        offer_above("Stop", ACT_START);
}

/* ---- the roller coaster ----------------------------------------------------------------------------------------- */
/* The sight is where the finger is, at once. The buttons bring it there by ten points a step, but nothing in the
 * rules asks for the way: a shot hits what is under the sight as it is fired, and what it costs is the beam's power,
 * which goes down while the finger stays and comes back while it is away. */
void touch_coaster(void)
{
    touch_finger *f, *aims = 0;
    int i;
    if (coasterIsOver)
        return;
    if (coasterIsPaused) {
        go_on("Go on", ACT_START);
        return;
    }
    if (normalPlay != 1)
        return;
    for (i = 0; (f = touch_on_picture(i)) != 0; i++)
        if (!aims || f->ticks < aims->ticks)     /* the one that came last */
            aims = f;
    if (!aims)
        return;
    sightX = (s16)fminf(fmaxf((aims->x - (float)coasterViewLeft) / (float)coasterScaleX, 0), 320);
    sightY = (s16)fminf(fmaxf((aims->y - (float)coasterViewTop) / (float)coasterScaleY, 0), 240);
    touch_hold(ACT_OK);
}
