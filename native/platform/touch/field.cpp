/* field.cpp: the towns, houses and caves by touch (touch.h): walking, whom to speak to, what is said and asked,
 * and the places whose scripts listen to buttons of their own.
 *
 * The scripts say themselves what they listen to: JumpOnKeys tells touch_script_asks each time one looks at the
 * buttons. A control is there only as long as a script does so, and is named by what it does there; most of the
 * words are those of the game's own texts at the place. */
#include <math.h>
#include <string.h>

#include "game.h"
#include "gfx.h"
#include "os.h"
#include "touch.h"

enum { SAID = 1 };                               /* touch_finger.taken: it goes on with what is said */
enum { PEOPLE_BONES = 12 };                      /* a chest and a switch have fewer */

static uint64_t ticks_now(void) { return ff7_now_ns() * 60 / 1000000000u; }

/* ---- what the scripts listen to ---------------------------------------------------------------------------- */
enum { FRESH = 15 };                             /* sixtieths of a second a look counts */
static struct { uint64_t until; int entity; } s_asked[16];

/* from JumpOnKeys (src/field/opcode.cpp) */
void touch_script_asks(int buttons)
{
    enum { ARROWS = ACT_UP | ACT_DOWN | ACT_LEFT | ACT_RIGHT };
    uint64_t until = ticks_now() + FRESH;
    int rest = buttons & ~ARROWS, i;
    if (rest & ACT_OK)
        rest = ACT_OK;                           /* any of several will do */
    for (i = 0; i < 16; i++)
        if ((rest | (buttons & ARROWS)) >> i & 1) {
            s_asked[i].until = until;
            s_asked[i].entity = currentEntity;
        }
}

static unsigned asked(void)
{
    unsigned bits = 0;
    uint64_t now = ticks_now();
    for (int i = 0; i < 16; i++)
        if (s_asked[i].until > now && s_asked[i].until <= now + FRESH)
            bits |= 1u << i;
    return bits;
}

/* the entity's name in the field's script, in small letters */
static void name_of(int entity, char name[9])
{
    const char *p = (const char *)&*fieldScript + 32 + entity * 8;
    int i;
    for (i = 0; i < 8 && p[i]; i++)
        name[i] = (char)(p[i] >= 'A' && p[i] <= 'Z' ? p[i] + 32 : p[i]);
    name[i] = 0;
}

/* 1 when the entity does something in its script of that number */
static int has_script(int entity, int number)
{
    const unsigned char *s = (const unsigned char *)&*fieldScript, *p;
    if (entity < 0 || entity >= fieldScript->scriptEntityCount)
        return 0;
    p = s + 32 + fieldScript->scriptEntityCount * 8 + *(const unsigned short *)(s + 6) * 4 + entity * 64 + number * 2;
    return s[p[0] | p[1] << 8] != 0;
}

/* The places with buttons of their own. A place that is not here has the game's names for them. */
static const struct place { short first, last; unsigned bit; const char *text; } places[] = {
    { 103, 103, ACT_MENU, "Menu" }, { 103, 103, ACT_CANCEL, "Form Party" }, { 103, 103, ACT_START, "Start Game" },
    { 197, 197, ACT_SWITCH, "Squat" }, { 197, 197, ACT_CANCEL, "Get up" }, { 197, 197, ACT_OK, "Ready" },
    { 223, 223, ACT_OK, "Jump" },
    { 239, 239, ACT_OK, "Signal" },
    { 268, 268, ACT_START, "Done" }, { 268, 268, ACT_MENU, "Menu" }, { 268, 268, ACT_SWITCH, "Remove Materia" },
    { 402, 402, ACT_MENU, "Head" }, { 402, 402, ACT_SWITCH, "Right arm" }, { 402, 402, ACT_OK, "Left arm" },
    { 402, 402, ACT_CANCEL, "Legs" },
    { 416, 416, ACT_OK, "Slap" },
    { 428, 430, ACT_SWITCH, "Whistle" },
    { 434, 434, ACT_SWITCH, "Breathe" },
    { 462, 462, ACT_OK, "Jump" },
    { 506, 506, ACT_OK, "Go" },
    { 507, 507, ACT_CANCEL, "Low attack" }, { 507, 507, ACT_SWITCH, "Mid attack" }, { 507, 507, ACT_MENU, "Hi attack" },
    { 508, 508, ACT_START, "Continue" },
    { 534, 534, ACT_OK, "Push" },
    { 561, 561, ACT_CANCEL, "Continue" }, { 561, 561, ACT_OK, "Change Party" }, { 561, 561, ACT_MENU, "Menu" },
    { 607, 607, ACT_OK, "Spin" }, { 607, 607, ACT_CANCEL, "Proceed" }, { 607, 607, ACT_MENU, "Change" },
    { 610, 610, ACT_OK, "Jump" },
    { 620, 623, ACT_OK, "Release" }, { 620, 623, ACT_SWITCH, "Give up" },
    { 658, 668, ACT_SWITCH, "Map" }, { 665, 665, ACT_OK, "Jump" }, { 676, 683, ACT_SWITCH, "Map" }, { 669, 669, ACT_OK, "Close" },
    { 687, 694, ACT_SWITCH, "Warm up" },
    { 712, 714, ACT_CANCEL, "" },
    { 728, 730, ACT_DOWN, "Left lever down" }, { 728, 730, ACT_UP, "Left lever up" },
    { 728, 730, ACT_CANCEL, "Right lever down" }, { 728, 730, ACT_MENU, "Right lever up" },
    { 748, 748, ACT_OK, "Climb" }, { 749, 749, ACT_OK, "Jump" }, { 772, 772, ACT_SWITCH, "Here" },
};

/* the name of a control that is a place's own, or 0 */
const char *touch_name(unsigned bit, int field)
{
    for (auto &p : places)
        if (field >= p.first && field <= p.last && p.bit == bit)
            return *p.text ? p.text : 0;
    return (field == 287 || field == 298) && bit == ACT_START ? "End" : 0;
}

static const char *word_for(unsigned bit)
{
    static const struct { unsigned bit; const char *text; } names[] = {
        { ACT_OK, "OK" }, { ACT_CANCEL, "Cancel" }, { ACT_MENU, "Menu" }, { ACT_SWITCH, "Switch" }, { ACT_START, "Start" },
        { ACT_ASSIST, "Assist" }, { ACT_PAGE_UP, "Page up" }, { ACT_PAGE_DOWN, "Page down" }, { ACT_CAMERA, "Camera" },
        { ACT_TARGET, "Target" },
    };
    if (currentFieldId == 508 && bit == ACT_OK) {
        char name[9];
        name_of(s_asked[5].entity, name);
        return strcmp(name, "esa") ? "Jump" : "Kupo nut";
    }
    for (auto &p : places)
        if (currentFieldId >= p.first && currentFieldId <= p.last && p.bit == bit)
            return p.text;
    for (auto &n : names)
        if (n.bit == bit)
            return n.text;
    return 0;
}

/* The pianos: each key a control, played by as many fingers as there are; the chords lie above the notes. */
static int piano(unsigned bits)
{
    static const struct { const char *text; unsigned bits; } keys[] = {
        { "Do", ACT_CANCEL }, { "Re", ACT_SWITCH }, { "Mi", ACT_MENU }, { "Fa", ACT_OK },
        { "So", ACT_PAGE_UP | ACT_CANCEL }, { "La", ACT_PAGE_UP | ACT_SWITCH }, { "Ti", ACT_PAGE_UP | ACT_MENU },
        { "Do ", ACT_PAGE_UP | ACT_OK },
        { "Do Mi So", ACT_DOWN }, { "Do Fa La", ACT_LEFT }, { "Re So Ti", ACT_UP }, { "Mi So Do", ACT_RIGHT },
    };
    int i = 0;
    if ((currentFieldId != 287 && currentFieldId != 298) || !fieldState->playerLocked || !(bits & ACT_SWITCH) || !(bits & ACT_UP))
        return 0;
    for (auto &k : keys) {
        if (i < 8)
            offer_at(40 + 80 * (float)i, 440, k.text, k.bits);
        else
            offer_at(80 + 160 * (float)(i - 8), 440 - touch_size() * 1.25f, k.text, k.bits);
        i++;
    }
    offer_above("End", ACT_START);
    return 1;
}

/* A message opens (OpenFieldWindow, OpenWorldWindow): its text, or the same with the controls' names. */
u8 touch_texts[4][4096];                         /* a quick save has them: quick.cpp */
int touch_text(int window, int text, int field)
{
    return touch_there() && touch_reword(AT(u8 *, text), touch_texts[window & 3], field) ? REF(touch_texts[window & 3]) : text;
}

/* ---- what is said ------------------------------------------------------------------------------------------- */
static struct { uint64_t until; int window, first, last; s16 *choice; } s_question;

/* from RunFieldQuestion and RunWorldChoiceWindow, while an answer is waited for */
void touch_question(int window, int first, int last, s16 *choice)
{
    s_question.until = ticks_now() + 8;
    s_question.window = window;
    s_question.first = first;
    s_question.last = last;
    s_question.choice = choice;
}

/* A question's answers are tapped; what is only said goes on by a tap anywhere, and is written faster under a
 * finger that stays. 1 when the picture's fingers belong to it. */
int touch_said(void)
{
    uint64_t now = ticks_now();
    touch_finger *f;
    int i, waits = 0;
    if (s_question.until > now && s_question.until <= now + 8) {
        const MessageWindow *w = &fieldWindows[s_question.window];
        touch_list l;
        memset(&l, 0, sizeof l);
        l.x = (float)w->x * 2 + 8;
        l.y = (float)(w->y + s_question.first * 16 + 5) * 2 + 16;
        l.w = (float)w->width * 2 - 16;
        l.h = l.dy = 32;
        l.columns = 1;
        l.rows = s_question.last - s_question.first + 1;
        l.row = *s_question.choice - s_question.first;
        i = touch_list_run(&l);
        if (i)
            *s_question.choice = (s16)(s_question.first + l.row);
        if (i == 2)
            touch_press(ACT_OK);
        return 1;
    }
    for (i = 0; i < 4; i++)
        if (fieldWindows[i].state && (fieldWindows[i].state != 6 || !(fieldWindows[i].lockFlags & 1)))
            waits = 1;
    if (!waits)
        return 0;
    for (i = 0; (f = touch_on_picture(i)) != 0; i++) {
        if (f->fresh)
            f->taken = SAID;
        if (f->taken == SAID && !(f->lifted && !f->fresh))
            touch_hold(ACT_OK);
    }
    return 1;
}

/* ---- who is there --------------------------------------------------------------------------------------------- */
extern int fieldViewRest[8];                  /* patch/src/field/ad_bk.cpp: the pixels between two points */
/* where the model's head is on the picture, or its feet */
static void place_of(int model, int height, float *x, float *y)
{
    FRAME {
        SLOT s16 place[4];
        SLOT s16 seen[4];
    } L;
    const FieldModelState *m = &fieldModelStates[model];
    L.place[0] = (s16)((m->x >> 12) + m->offsetX);
    L.place[1] = (s16)((m->y >> 12) + m->offsetY);
    L.place[2] = (s16)((m->z >> 12) + m->offsetZ + (fieldScale * height >> 9));
    PsxPushMatrix();
    ProjectFieldPoint((EffectScratchVector *)L.place, (EffectScratchVector *)L.seen);
    PsxPopMatrix();
    *x = (float)(L.seen[0] * fieldPixelScale + fieldHalfWidth + screenShiftX * fieldPixelScale + fieldViewRest[6]);
    *y = (float)(L.seen[1] * fieldPixelScale + fieldHalfHeight + screenShiftY * fieldPixelScale + fieldViewRest[7]);
    /* the window may show a part of the picture, larger */
    *x = gfx_view.x0 + (*x - gfx_seen.x0) * (gfx_view.x1 - gfx_view.x0) / (gfx_seen.x1 - gfx_seen.x0);
    *y = gfx_view.y0 + (*y - gfx_seen.y0) * (gfx_view.y1 - gfx_view.y0) / (gfx_seen.y1 - gfx_seen.y0);
}

/* The map of the Gold Saucer: the hand goes up and down a list of places. A place that is touched, or its name,
 * sends the hand there step by step, and is chosen when it has come. */
static int gold_saucer(unsigned bits)
{
    enum { PLACES = 8, HAND = 1 };
    static const struct { short x, y, name_x, name_y; } places[PLACES] = {
        { 336, 418, 334, 418 }, { 204, 354, 90, 328 }, { 466, 336, 588, 312 }, { 436, 276, 563, 258 },
        { 218, 232, 91, 214 }, { 408, 134, 532, 118 }, { 258, 106, 114, 94 }, { 371, 70, 492, 55 }
    };
    static int s_to = -1;
    static uint64_t s_from, s_next;
    uint64_t now = ticks_now();
    float x, y, least = 90;
    int i, at = 0;
    if (currentFieldId != 498 || touch_said()) {
        s_to = -1;
        return 0;
    }
    if (!(bits & ACT_OK) && s_to < 0)            /* while the hand is on its way the script does not ask */
        return 0;
    if (bits & ACT_CANCEL || s_to >= 0)
        offer_back(ACT_CANCEL);
    if (touch_tap(&x, &y)) {
        for (i = 0, s_to = -1; i < PLACES; i++) {
            float d = fminf(hypotf(x - places[i].x, y - places[i].y), hypotf(x - places[i].name_x, y - places[i].name_y));
            if (d < least) {
                least = d;
                s_to = i;
                s_from = s_next = now;
            }
        }
    }
    if (s_to < 0 || now < s_next || !(bits & ACT_OK))
        return 1;
    place_of(HAND, 0, &x, &y);
    for (i = 1; i < PLACES; i++)
        if (hypotf(x + 28 - places[i].x, y - places[i].y) < hypotf(x + 28 - places[at].x, y - places[at].y))
            at = i;
    s_next = now + 10;                           /* the script waits for the button to be let go */
    if (now - s_from > 300)
        s_to = -1;
    else if (at == s_to) {
        touch_hold(ACT_OK);                      /* until the place is spoken of */
        s_next = now;
    } else
        touch_press(at < s_to ? ACT_UP : ACT_DOWN);
    return 1;
}

/* whom CheckTalkToModel would take, or -1 */
static int near_enough(void)
{
    FRAME {
        SLOT int from[3];
        SLOT int to[3];
        SLOT int away;
    } L;
    const FieldModelState *p = &fieldModelStates[playerModelSlot], *m;
    int i, best = -1, least = 64;
    L.from[0] = p->x >> 12;
    L.from[1] = p->y >> 12;
    L.from[2] = p->z >> 12;
    for (i = 0; i < scriptedModelCount; i++) {
        int turn;
        m = &fieldModelStates[i];
        if (i == playerModelSlot || m->talkOff)
            continue;
        L.to[0] = m->x >> 12;
        L.to[1] = m->y >> 12;
        L.to[2] = m->z >> 12;
        if ((L.from[0] == L.to[0] && L.from[1] == L.to[1]) || L.from[2] - L.to[2] <= -256 || L.from[2] - L.to[2] >= 256)
            continue;
        turn = (p->direction - (GetFieldDirection((FieldPoint *)L.from, (FieldPoint *)L.to, &L.away) & 0xff)) & 0xff;
        if (turn > 128)
            turn = 256 - turn;
        if (L.away < (u16)m->talkRadius + p->solidRadius && turn < least) {
            least = turn;
            best = i;
        }
    }
    return best >= 0 && has_script(fieldModelStates[best].entity, 1) ? best : -1;
}

/* the line whose script the button would start, or -1: UpdateFieldLines */
static int faced(void)
{
    const FieldModelState *p = &fieldModelStates[playerModelSlot];
    if (linesStopWhenLocked && playerLocked == 1)
        return -1;
    for (int i = 0; i < 32; i++)
        if (fieldLines[i].active == 1 && fieldLines[i].isFaced == 1 && (u8)(fieldLines[i].directionToLine - p->moveDirection + 32) < 64 &&
            has_script(fieldLines[i].entity, 1))
            return i;
    return -1;
}

/* what is to be done at a line, from the name its maker gave it */
static const char *word_of_line(int entity)
{
    char n[9];
    name_of(entity, n);
    if (!strncmp(n, "lad", 3) || !strncmp(n, "ld", 2) || strstr(n, "lad") || !strncmp(n, "linel", 5))
        return "Climb";
    if (!strncmp(n, "jump", 4) || !strncmp(n, "jp", 2) || !strncmp(n, "bpd", 3))
        return "Jump";
    if (!strncmp(n, "tirasi", 6) || !strncmp(n, "kanban", 6))
        return "Read";
    if (!strncmp(n, "door", 4))
        return "Open";
    return "Look";
}

/* ---- the look ------------------------------------------------------------------------------------------------------ */
void touch_field(void)
{
    enum { ARROWS = ACT_UP | ACT_DOWN | ACT_LEFT | ACT_RIGHT };
    unsigned bits = asked(), b, stick = 0;
    int locked = fieldState->playerLocked, said, who, climbs, i;
    float x, y, tx, ty;

    if (piano(bits) || gold_saucer(bits))
        return;
    said = touch_said();
    climbs = playerModelSlot >= 0 && playerModelSlot < 16 && (fieldModelStates[playerModelSlot].moveMode == 4 ||
                                                              fieldModelStates[playerModelSlot].moveMode == 5);
    /* what the scripts listen to and the player's walk has no use for */
    for (i = 0; i < 16; i++) {
        const char *text;
        b = bits & 1u << i;
        if (!b)
            continue;
        text = word_for(b);
        if (b & ARROWS) {
            if (text)
                offer(text, b);
            else
                stick = 1;
            continue;
        }
        if (!locked && (b & (ACT_CANCEL | ACT_MENU | ACT_PAGE_UP | ACT_PAGE_DOWN | ACT_ASSIST)))
            continue;                            /* running, the menu, walking aslant, the hand: they are there already */
        if (!locked && b == ACT_OK && !(currentFieldId >= 620 && currentFieldId <= 623))
            continue;                            /* below */
        if (!text)
            continue;                            /* two of the sixteen bits belong to no button */
        if (said && locked && b == ACT_OK && !strcmp(text, "OK"))
            continue;                            /* the tap that goes on */
        if (*text)
            offer(text, b);
    }
    if (locked && !climbs) {
        if (stick)
            offer_stick(bits & ACT_CANCEL);
        return;
    }
    if (moviePlaying && !backgroundMovie)
        return;
    offer_stick(ACT_CANCEL);
    if (said || climbs)
        return;
    if (!fieldMenuLocked && !moviePlaying)
        offer_above("Menu", ACT_MENU);
    offer_above("Exits", ACT_ASSIST);

    who = near_enough();
    if (who >= 0) {
        place_of(who, 128, &x, &y);
        offer_at(x, y - touch_size() * 0.6f,
                 fieldModels[who].scene->skeleton && fieldModels[who].scene->skeleton->boneCount < PEOPLE_BONES ? "Look" : "Talk", ACT_OK);
    } else if ((who = faced()) >= 0 || (bits & ACT_OK)) {
        place_of(playerModelSlot, 128, &x, &y);
        const char *word = touch_name(ACT_OK, currentFieldId);
        offer_at(x, y - touch_size() * 0.6f, word ? word : word_of_line(who >= 0 ? fieldLines[who].entity : s_asked[5].entity), ACT_OK);
    } else
        return;
    if (touch_tap(&tx, &ty) && hypotf(tx - x, ty - (y + 30)) < touch_size())
        touch_press(ACT_OK);                     /* the person themself */
}
