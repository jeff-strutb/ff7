/* battle.cpp: battles by touch (touch.h): the windows, whom an action is aimed at, the limit breaks that are played.
 *
 * The menu of a battle runs four steps to a picture of the battle, each with a look at the buttons of its own, and takes
 * a button in the same step: so a place set here and touch_press(ACT_OK) are taken together. A finger counts only in the
 * window it landed in: when another one has the input, what is down belongs to nothing. */
#include <math.h>

#include "game.h"
#include "touch.h"

enum { NO_WINDOW = -1, TARGET, COMMANDS, CHANGE, DEFEND, SKILLS, ITEMS, MAGIC, SUMMONS, WORRY = 9, MANIPULATE = 19, COIN,
       TARGET_INFO, LIMITS = 24, CAIT_SLOTS = 26, TIFA_REELS, ARENA };
enum { RUNS = 2 };                               /* a window's state */
enum { MEMBERS = 3, ACTORS = 10, JOINTS = 48 };
enum { AIM = 5, DIGIT };                         /* what a finger does: touch_finger.taken */

/* ---- where everybody is ------------------------------------------------------------------------------------- */
/* An actor is as large as his body: his joints, as they were last drawn. */
static float s_joint[ACTORS][JOINTS][2];
static int s_joints[ACTORS];

/* battle_draw.cpp has just put the actor's body into the picture */
void touch_battle_drawn(int actor)
{
    FRAME {
        SLOT float clip[4];
        SLOT float seen[4];
    } L;
    int i, n, parts;
    if (!touch_there() || actor < 0 || actor >= ACTORS)
        return;
    parts = battleActorStates[actor].partCount;
    parts = parts < 1 ? 1 : parts > 256 ? 256 : parts;
    for (i = n = 0; i < parts && n < JOINTS; i += parts / JOINTS + 1)
        if (ProjectPointToScreen(AT(Matrix4 *, REF(actorViewMatrices) + actor * 0x1aec),
                                 REF(&battleActorStates[actor].partPositions) + i * 12, (ClipPoint *)L.clip, (ScreenPoint *)L.seen)) {
            s_joint[actor][n][0] = L.seen[0];
            s_joint[actor][n++][1] = L.seen[1];
        }
    s_joints[actor] = n;
}

/* the actor of `who` whose body is nearest to the place, a finger's width away at most, or -1 */
static int actor_at(float x, float y, unsigned who)
{
    float least = touch_size() * 0.7f;
    int best = -1, a, i;
    for (a = 0; a < ACTORS; a++)
        if (who >> a & 1)
            for (i = 0; i < s_joints[a]; i++) {
                float d = hypotf(s_joint[a][i][0] - x, s_joint[a][i][1] - y);
                if (d < least) {
                    least = d;
                    best = a;
                }
            }
    return best;
}

/* ---- the windows -------------------------------------------------------------------------------------------- */
static s16 *window_of(int n) { return (s16 *)((char *)battleWindows + n * 152); }    /* x, y, width, height */
static int runs(int n) { return battleWindowStates[n] == RUNS; }

static int in_window(int n, float x, float y)
{
    s16 *w = window_of(n);
    return runs(n) && x >= w[0] && x < w[0] + w[2] && y >= w[1] && y < w[1] + w[3];
}

/* the lists that take the place of the party's names and gauges */
static int rows_are_hidden(void)
{
    return runs(SKILLS) || runs(ITEMS) || runs(MAGIC) || runs(SUMMONS) || runs(TIFA_REELS) || runs(CAIT_SLOTS) ||
           runs(ARENA) || runs(WORRY);
}

/* the member whose line that is, or -1: in the window that shows what a cure is for, or in the party's */
static int member_at(float x, float y)
{
    int info = in_window(TARGET_INFO, x, y), m = (int)floorf((y - (info ? 370 : 344)) / 32);
    if ((!info && rows_are_hidden()) || m < 0 || m >= MEMBERS || x < 0 || x >= 640 || partyMembers[m] == 255)
        return -1;
    for (int n = COMMANDS; n < ARENA && !info; n++)
        if (n != 22 && n != 23 && n != 25 && in_window(n, x, y))
            return -1;
    return m;
}

/* 1 when the finger has just come down there, 2 when it was lifted there after a short stay */
static int tapped(int (*there)(float x, float y))
{
    touch_finger *f;
    for (int i = 0; (f = touch_on_picture(i)) != 0; i++) {
        if (f->fresh && there(f->x, f->y))
            f->taken = AIM;
        if (f->taken == AIM && f->lifted && !f->moved)
            return 1;
    }
    return 0;
}
static int anywhere(float, float) { return 1; }
static int lower_part(float, float y) { return y >= 336; }

/* offers a control that counts once, however long the finger stays; 1 when it is touched */
static int struck(void (*where)(const char *, unsigned), const char *text)
{
    where(text, 0);
    return touch_control(text) == 2;
}
static void once(void (*where)(const char *, unsigned), const char *text, unsigned bits)
{
    if (struck(where, text))
        touch_press(bits);
}

static void back(void)
{
    offer_back(0);
    if (touch_control("Back") == 2)
        touch_press(ACT_CANCEL);
}

/* the entries of a window under its cursor: 1 when one was chosen */
static int list(MenuCursor *c, float x, float y, float w, float h, float dx, float dy)
{
    touch_list l = { x, y, w, h, dx, dy, c->visibleColumns, c->visibleRows, c->firstRow, c->rowWrap ? 0 : c->totalRows,
                     c->column, c->row };
    int done;
    if (c->scrollState || l.columns < 1 || l.rows < 1)
        return 0;
    done = touch_list_run(&l);
    if (done) {
        c->column = l.column;
        c->row = l.row;
        c->firstRow = l.first;
    }
    return done == 2;
}

template <class T> static T *of_member(T *first) { return AT(T *, REF(first) + commandMember * 0x440); }
static MenuCursor *cursor_of(int *column, int member) { return AT(MenuCursor *, REF(column) + member * 0x700); }

/* ---- the commands ------------------------------------------------------------------------------------------- */
static int s_then;                               /* Change or Defend: its window is on its way, and is answered by itself */

static int can_change(void) { return battleFormation < 3 || battleFormation > 8; }

/* brings up the window of Change (to the left) or Defend (to the right) */
static void beside(int window, MenuCursor *c, const MemberCommand *command)
{
    int column = window == CHANGE ? 0 : c->visibleColumns - 1, row = c->row;
    if (command[column * 4 + row].command == 255)
        for (row = 0; row < 3 && command[column * 4 + row].command == 255; row++)
            ;
    c->column = column;
    c->row = row;
    s_then = window;
    touch_press(window == CHANGE ? ACT_LEFT : ACT_RIGHT);
}

/* somebody else who waits for a command: the other one's line of the party's window, or "Next" */
static void somebody_else(void)
{
    touch_finger *f;
    int i, place;
    if (readyActors[0] == 255 || readyActors[1] == 255)
        return;
    once(offer, "Next", ACT_MENU);
    for (place = 1; place < 16 && readyActors[place] != 255; place++)
        if (readyActors[place] < 3 && partyMembers[readyActors[place]] < 11) {
            offer_sign("Next", SIGN_FACE + partyMembers[readyActors[place]]);
            break;
        }
    for (i = 0; (f = touch_on_picture(i)) != 0; i++) {
        int m = member_at(f->x, f->y);
        if (f->fresh && m >= 0)
            f->taken = AIM;
        if (f->taken != AIM || !f->lifted || f->moved || m < 0)
            continue;
        for (place = 1; place < 16 && readyActors[place] != 255 && readyActors[place] != m; place++)
            ;
        if (place == 16 || readyActors[place] != m)
            continue;
        while (--place)
            MoveReadyActorToEnd();
        touch_press(ACT_MENU);                   /* it takes the last step, and closes the windows */
        return;
    }
}

static void commands(void)
{
    MenuCursor *c = &battleMenuCursors[commandMember];
    const MemberCommand *command = (const MemberCommand *)of_member(partyCommandMenus);
    s16 *w = window_of(COMMANDS);
    int column = c->column, row = c->row, chosen;
    touch_finger *f;
    s_then = 0;
    if (struck(offer, "Defend"))
        beside(DEFEND, c, command);
    if (can_change() && struck(offer, "Change"))
        beside(CHANGE, c, command);
    if (s_then)
        return;
    chosen = list(c, w[0] - 8.0f, w[1] + 6.0f, 96, 24, 96, 24);
    if (command[c->column * 4 + c->row].command == 255) {
        c->column = column;
        c->row = row;
    } else if (chosen)
        touch_press(ACT_OK);
    /* Coin and Throw take turns in one place: not under a finger */
    f = touch_on_picture(0);
    if (f && f->taken && command[c->column * 4 + c->row].menuKind == 11 && battleMenuFrame & 0x3f)
        battleMenuFrame--;
    somebody_else();
}

/* ---- the lists ---------------------------------------------------------------------------------------------- */
static void choose(int there)                    /* an empty place is nothing to choose */
{
    if (there)
        touch_press(ACT_OK);
}

static void items(void)
{
    MenuCursor *c = AT(MenuCursor *, REF(battleItemCursors) + commandMember * 0x700);
    if (list(c, 40, 356, 560, 32, 0, 32))
        choose(battleItems[c->row + c->firstRow].item != 0xffff);
}

static void spells(MenuCursor *c, const ChosenMagicEntry *entry, float x, float w)
{
    if (list(c, x, 356, w, 32, w, 32))
        choose(entry[c->column + (c->row + c->firstRow) * c->visibleColumns].spell != 255);
}

/* ---- whom it is aimed at ------------------------------------------------------------------------------------ */
/* whose turn it may be to be touched, as the action and its way of aiming allow */
static unsigned may_be_touched(void)
{
    unsigned who = selectableTargets & ((1u << ACTORS) - 1);
    if (!(chosenTargetFlags & 1))
        return targetMode & 4 ? who : who & 1u << chosenTarget;
    if (chosenTargetFlags & 0x10)
        who &= targetMode == 1 || targetMode == 5 ? 0xf : targetMode == 2 || targetMode == 6 ? ~0xfu : who;
    return who;
}

static void aim_at(int actor)
{
    if (!(targetMode & 4))
        chosenTarget = cyclingTarget = pointedActor = actor;
    else if (targetMode != 4) {                  /* a side, or the part of it that stands together */
        targetMode = actor < 4 ? 5 : 6;
        for (int g = 0; g < 3; g++)
            if (targetGroups[g] >> actor & 1)
                chosenTargetGroup = g;
    }
}

static void target(void)
{
    unsigned who = may_be_touched();
    int free = chosenTargetFlags & 1, i;
    touch_finger *f;
    back();
    if (chosenTargetFlags & 8 && free && !(chosenTargetFlags & 0x40))
        once(offer, targetMode & 4 ? "One" : "All", ACT_PAGE_DOWN);
    once(offer_above, "Targets", ACT_TARGET);    /* signs beside the enemies */
    for (i = 0; (f = touch_on_picture(i)) != 0; i++) {
        int a = member_at(f->x, f->y);
        if (a >= 0)
            a = who >> a & 1 ? a : -1;
        else if (f->y < 336)
            a = actor_at(f->x, f->y, who);
        if (f->fresh)
            f->taken = AIM;
        if (f->taken != AIM)
            continue;
        if (!free && a < 0 && f->y < 336)
            a = pointedActor;                    /* nothing to choose: wherever it is touched */
        else if (a >= 0 && free)
            aim_at(a);
        if (!f->lifted)
            continue;
        if (a >= 0)
            touch_press(ACT_OK);
        else if (!f->moved && in_window(targetReturnWindow, f->x, f->y) && !in_window(TARGET_INFO, f->x, f->y))
            touch_press(ACT_CANCEL);             /* the window it was chosen in */
    }
}

/* ---- the gil that is thrown --------------------------------------------------------------------------------- */
static void coin(void)
{
    static const int worth[6] = { 1, 10, 100, 1000, 10000, 100000 };
    static float s_rest;
    static int s_place;
    int most = partyGil < 600000 ? (int)partyGil : 600000, gil = (int)gilToThrow, i;
    touch_finger *f;
    back();
    once(offer, "OK", ACT_OK);
    offer("-1,000", ACT_LEFT);
    offer("+1,000", ACT_RIGHT);
    offer_above("+10,000", ACT_UP);
    offer_above("-10,000", ACT_DOWN);
    /* a digit follows the finger up and down */
    for (i = 0; (f = touch_on_picture(i)) != 0; i++) {
        int place = 9 - (int)floorf((f->x - 264) / 14), steps;
        if (f->fresh && f->y >= 370 && f->y < 416 && place >= 0 && place < 6) {
            f->taken = DIGIT;
            s_place = place;
            s_rest = 0;
        }
        if (f->taken != DIGIT)
            continue;
        s_rest -= f->dy / 12;
        steps = (int)s_rest;
        s_rest -= (float)steps;
        gil += steps * worth[s_place];
        gilToThrow = gil < 0 ? 0 : gil > most ? most : gil;
    }
}

/* ---- what is played ----------------------------------------------------------------------------------------- */
/* reels: a finger that lands on them stops the next one, at that moment; when all stand it goes on */
static void reels(int touched)
{
    touch_finger *f;
    if (!touched)
        back();
    for (int i = 0; (f = touch_on_picture(i)) != 0; i++)
        if (f->fresh && lower_part(f->x, f->y))
            touch_press(ACT_OK);
}

static void arena(void)
{
    MenuCursor *c = AT(MenuCursor *, REF(&battleMenuCursors[0].arenaColumn));
    s16 *w = window_of(ARENA);
    if (arenaStep == 0) {
        if (list(c, w[0] + 76.0f, w[1] + 44.0f, 136, 40, 144, 40))
            touch_press(ACT_OK);
    } else if (arenaStep == 1) {
        touch_finger *f;
        for (int i = 0; (f = touch_on_picture(i)) != 0; i++)
            if (f->fresh && lower_part(f->x, f->y))
                touch_press(ACT_OK);
    } else if (arenaStep != 4 && tapped(anywhere))
        touch_press(ACT_OK);
}

static void worry(void)
{
    s16 *w = window_of(WORRY);
    float one = (float)GetWorryAnswerWidth() + 64;
    if (list(AT(MenuCursor *, REF(&battleMenuCursors[0].worryColumn)), w[0] + 60.0f, w[1] + 44.0f, one, 40, one, 40))
        touch_press(ACT_OK);
}

/* ---- the battle --------------------------------------------------------------------------------------------- */
static int can_flee(void)
{
    int i, held = 0;
    for (i = 0; i < MEMBERS; i++)
        if (partyActorMask >> i & 1 && !actorTimers[i].gaugeStep)
            held |= 1 << i;
    return !(battleModeFlags & 8) && held != partyActorMask && emptiedSide < 2;
}

void touch_battle(void)
{
    static int s_was;
    int window = battleInputWindow, i, now;
    MenuCursor *all = battleMenuCursors;
    touch_finger *f;
    if (!battleWindows)
        return;
    now = (window == TARGET ? targetReturnWindow : commandMember) * 4 + doubleChoiceStep;
    now = window * 4096 + (window == ARENA ? arenaStep : now);
    if (now != s_was)
        for (i = 0; (f = touch_on_picture(i)) != 0; i++)
            f->taken = 0;
    s_was = now;
    if (isBattlePaused) {
        if (tapped(anywhere))
            touch_press(ACT_START);
        return;
    }
    if (window == ARENA || window == WORRY) {    /* between two fights, and between two parties */
        if (runs(window))
            window == ARENA ? arena() : worry();
        return;
    }
    if (battleStep < 5 || battleStep > 13 || battleEndFlags)
        return;
    if ((window == NO_WINDOW || window == COMMANDS || window == MANIPULATE) && can_flee())
        offer_above("Flee", ACT_PAGE_UP | ACT_PAGE_DOWN);
    if (window == NO_WINDOW)
        return;
    if (window != CAIT_SLOTS && window != TIFA_REELS)
        once(offer_above, "Help", ACT_ASSIST);
    if ((runs(COMMANDS) || runs(MANIPULATE)) && window != CAIT_SLOTS && window != TIFA_REELS && window != COIN)
        offer_above("Status", ACT_SWITCH);       /* while it is held the party's window is seen whole */
    if (window == TARGET) {
        target();
        return;
    }
    if (!runs(window) || !runs(window == MANIPULATE ? MANIPULATE : COMMANDS))
        return;
    switch (window) {
    case COMMANDS:
        commands();
        break;
    case CHANGE:
    case DEFEND:
        back();
        if (s_then == window || tapped([](float x, float y) -> int { return in_window(battleInputWindow, x, y); }))
            touch_press(ACT_OK);
        s_then = 0;
        break;
    case ITEMS:
        back();
        items();
        break;
    case MAGIC:
        back();
        spells(cursor_of(&all[0].magicColumn, commandMember), (ChosenMagicEntry *)of_member(memberMagicLists), 30, 156);
        break;
    case SUMMONS:
        back();
        spells(cursor_of(&all[0].summonColumn, commandMember), (ChosenMagicEntry *)of_member(memberSummonLists), 60, 416);
        break;
    case SKILLS:
        back();
        spells(cursor_of(&all[0].enemySkillColumn, commandMember), (ChosenMagicEntry *)of_member(memberEnemySkillLists), 6, 240);
        break;
    case LIMITS:
        back();
        if (list(AT(MenuCursor *, REF(battleLimitCursors) + battleLimitMember * 0x700), 160, 364, 272, 30, 0, 30))
            touch_press(ACT_OK);
        break;
    case MANIPULATE:
        if (list(AT(MenuCursor *, REF(&all[0].manipulateColumn)), 100, 346, 440, 32, 0, 32))
            touch_press(ACT_OK);
        somebody_else();
        break;
    case COIN:
        coin();
        break;
    case TIFA_REELS:
        reels(GetTifaReelState());
        break;
    case CAIT_SLOTS:
        reels(GetCaitSlotState());
        break;
    }
}
