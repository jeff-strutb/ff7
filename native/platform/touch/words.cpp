/* words.cpp: what the game's texts call a button, called by what is on the screen (touch.h).
 *
 * "Push [SWITCH] to give up" means nothing where there is no such button. When a message opens while the game is
 * played by touch, the phrases below take the place of the game's; what is left of the buttons' names becomes the
 * name of the control that does the same here (touch_name). With a keyboard or a controller the texts stay. */
#include <string.h>

#include "language.h"
#include "touch.h"

typedef unsigned char u8;

/* Blanks and line ends are all one blank here, colours do not count. In `to` a line end goes on under the line it
 * follows, and <Name> is a control's name as the game writes a button's. A star is all the rest of the text. */
static const struct rule { short first, last; const char *from, *to; } rules[] = {
    /* the way to the reactor, and the beginners' hall */
    { 1, 999, "Press the Directional buttons while pressing [CANCEL] to run.", "Push the stick further out\nto run." },
    { 1, 999, "Push [OK] in front of a ladder to grab on to it. Then use the [Directional button] to climb up and down.",
      "Touch <Climb> in front of a ladder\nto grab on to it.\nThen use the stick\nto climb up and down." },
    { 103, 103, "Control the bike with the [Directional buttons]", "Control the bike with the stick" },
    { 103, 103, "[OK] Attack on right", "<Right>\nAttack on right" },
    { 103, 103, "[SWITCH] Attack on left", "<Left>\nAttack on left" },
    { 103, 103, "[MENU] Menu [CANCEL] Form Party [START] Start Game", "Form your party,\nthen start the game." },
    { 149, 149, "You can make a [Change] by pressing the Directional button in battle.", "You can make a [Change]\nby touching <Change> in battle." },
    { 149, 149, "Pushing the Directional button the other direction during battle accesses [Defend].",
      "Touching <Defend>\nduring battle\naccesses [Defend]." },
    { 149, 149, "Push [PAGEUP] and [PAGEDOWN] together, hold them down, and you can escape.", "Touch <Flee>,\nhold it down, and you can escape." },
    { 149, 149, "push [MENU] and you can move to", "touch <Next>\nand you can move to" },
    { 149, 149, "push [ASSIST] in battle.", "touch <Help>\nin battle." },
    { 149, 149, "How to use the buttons.", "How to get around." },
    { 149, 149, "[Directional button] *", "Stick: walk, and further out run\n<Talk>, <Look>, <Climb>: speak/execute\n<Menu>: menu" },
    { 149, 149, "[PAGEUP]/[PAGEDOWN]: turn.", "Touch what you need." },
    { 149, 149, "push [ASSIST]", "touch <Exits>" },
    { 149, 149, "Push [ASSIST]", "Touch <Exits>" },
    { 378, 378, "by pushing the [left Directional button].", "by touching <Change>." },
    { 378, 378, "by pushing the Directional button to the right.", "by touching <Defend>." },
    { 378, 378, "[PAGEUP] and [PAGEDOWN] in battle.", "<Flee> in battle." },
    { 378, 378, "press [MENU]", "touch <Next>" },
    { 378, 378, "Push [ASSIST] during", "Touch <Help> during" },
    { 239, 239, "then push [OK] to signal", "then <Signal>" },
    { 268, 268, "Remove Materia from members with [SWITCH]", "Take it from members with <Remove Materia>" },
    /* the pianos */
    { 287, 298, "Do [CANCEL] Re *", "Touch the keys to play them.\n\nBelow are the single notes,\nabove them the chords.\n\n"
                                      "Several fingers may play\nat the same time." },
    /* the levers of the coal train */
    { 728, 730, "(Directional button Up)", "(up)" },
    { 728, 730, "Right lever~[MENU]", "Right lever~(up)" },
    { 728, 730, "(up)Directional button Up", "(up)" },
    { 728, 730, "(down)Directional button Down", "(down)" },
    { 728, 730, "(up)[MENU]", "(up)" },
    { 728, 730, "(down)[CANCEL]", "(down)" },
    /* the map of the world explained */
    { 335, 335, "First press [CAMERA]", "First touch <View>" },
    { 335, 335, "by pressing [PAGEUP] or [PAGEDOWN].", "by dragging the picture\nto the side." },
    { 335, 335, "Press [START] once", "Touch <Map>\nonce" },
    { 335, 335, "Push [START] twice", "Touch <Map> twice" },
    { 335, 335, "Operating the buttons", "Getting on and off" },
    { 335, 335, "Ride things by pressing [ASSIST] and get off by pressing [CANCEL].", "Ride things by touching\n<Get on> and\nget off by touching <Get off>." },
    { 335, 335, "not to press [CANCEL]", "not to touch <Get off>" },
    { 345, 345, "Use the Directional button left or right and [OK].", "Use the stick\nleft or right and <OK>." },
    /* Fort Condor */
    { 356, 356, "Move the cursor wherever the x mark does not appear, then press [OK] to set-up.",
      "Touch the ground wherever the x mark\ndoes not appear,\nthen <Hire> to set-up." },
    { 356, 356, "press [CANCEL]. This starts", "touch <Start battle>.\nThis starts" },
    { 356, 356, "by pushing [ASSIST]. So if any commands are unclear, push it.", "by touching them.\nSo if any commands are unclear,\ntouch one." },
    { 356, 356, "Soldiers can report by pushing [OK]~", "Soldiers can report.\nTouch <Give orders>~" },
    { 356, 356, "Press [CANCEL] and", "Touch <Carry on> and" },
    /* Junon */
    { 402, 402, "[MENU]~(Head)", "    Head" },
    { 402, 402, "[SWITCH]~(R Arm) [OK]~(L Arm)", "Right arm              Left arm" },
    { 402, 402, "[CANCEL]~(Legs)", "    Legs" },
    { 406, 406, "Button Placements", "How to steer" },
    { 406, 406, "[MENU]: Speed Up [SWITCH]: Fire! [CANCEL]: Speed Dn", "<Faster>: Speed Up\n<Torpedo>: Fire!\n<Slower>: Speed Dn" },
    { 406, 406, "Directional controls", "The stick" },
    { 406, 406, "push [PAGEDOWN] and use", "touch <Chart> and use" },
    { 406, 406, "[PAGEUP]: Climb [PAGEDOWN]: Sight [CAMERA]: Dive [TARGET]: View [START]: Help & Pause",
      "<Rise>: Climb\n<Chart>: Sight\n<Dive>: Dive\n<View>: View\n<Stop>: Help & Pause" },
    { 406, 406, "Shift up to maximum speed by pressing [MENU] repeatedly.", "Shift up to maximum speed by touching\n<Faster> repeatedly." },
    { 416, 416, "[OK]~Slap", "Touch <Slap>" },
    /* Corel, and the Gold Saucer */
    { 462, 462, "Push the [OK] button to jump!", "Touch <Jump> to jump!" },
    { 462, 462, "holding the Left or Right Directional buttons down while repeatedly pressing [OK]!",
      "holding\nthe stick to the left or the right\nwhile repeatedly touching <Jump>!" },
    { 487, 487, "to shoot, hit [OK].", "to shoot, touch the target." },
    { 506, 506, "Push [OK] consecutively,", "Touch <Go> consecutively," },
    { 507, 507, "[MENU] Hi attack [SWITCH] Mid attack [CANCEL] Low attack", "<Hi attack>\n<Mid attack>\n<Low attack>" },
    { 507, 507, "Use [Directional button] to move [SWITCH] to attack left [OK] to attack right",
      "Use the stick to move\n<Left> to attack left\n<Right> to attack right" },
    { 507, 507, "[Directional button Up] to speed up [Directional button Down] or [SWITCH] to slow down",
      "Stick up to speed up\nStick down or\n<Brake> to slow down" },
    { 507, 507, "[CANCEL] to Jump [Directional button Right/Left] to move", "<Jump> to Jump\nStick right/left to\nmove" },
    { 507, 507, "[PAGEDOWN] + Directional button Right/Left] to edge", "<Hard turn> +\nstick right/left\nto edge" },
    { 507, 507, "\"Directional button Left\" for Left Turn \"Directional button Right\" for Right Turn "
                "\"Directional button Up\" to Dive \"Directional button Down\" to Rise",
      "Stick left for Left Turn\nStick right for Right Turn\nStick up to Dive\nStick down to Rise" },
    { 507, 507, "[MENU] to Speed Up [CANCEL] to Slow Down [SWITCH] to Fire Torpedo",
      "<Faster> to Speed Up\n<Slower> to Slow Down\n<Torpedo> to Fire Torpedo" },
    { 508, 508, "pushing [OK] and feeding him his favorite Kupo nut.", "giving him his favorite\n<Kupo nut>." },
    { 508, 508, "[OK]~Give him a Kupo nut", "Give him a <Kupo nut>" },
    { 508, 508, "CONTINUE PUSH [START]", "<Continue>" },
    { 511, 511, "Use the Directional keys to move the cursor on the panel and select with [OK].", "Touch a pair on the panel\nto select it." },
    { 511, 511, "Press [OK] to cancel, while the cursor is still on the panel.", "Touch it again\nto cancel it." },
    { 511, 511, "With [PAGEUP] and [PAGEDOWN],", "With <Previous> and <Next>," },
    { 511, 511, "selections, press [START] to", "selections, touch\n<Start race> to" },
    { 511, 513, "First use [ASSIST] to choose either AUTO or MANUAL.", "First use <Let it run>\nto choose either AUTO or MANUAL." },
    { 511, 513, "use [SWITCH] to Speed Up and [CANCEL]to Slow Down.", "use <Faster> to Speed Up\nand <Slower> to Slow Down." },
    { 511, 513, "use [SWITCH] to Speed Up and [CANCEL] to Slow Down.", "use <Faster> to Speed Up\nand <Slower> to Slow Down." },
    { 511, 513, "Use the Directional button to", "Use the stick to" },
    { 511, 513, "Use the Directional buttons to", "Use the stick to" },
    { 511, 513, "se [OK] to get", "se <Sprint>\nto get" },
    { 511, 513, "Push [START] to", "Touch <End race>\nto" },
    { 511, 513, "push [START] to", "touch <End race>\nto" },
    { 511, 513, "just push [ASSIST] and try", "just touch <Let it run>\nand try" },
    /* Rocket Town, the Temple */
    { 561, 561, "[MENU] Open Menu [OK] Change Party [CANCEL] Continue", "Open the menu, change\nthe party, or go on." },
    { 607, 607, "[MENU]: Leave it up to the Guard", "<Change>: Leave it up to the Guard" },
    /* the snow */
    { 654, 654, "directional button [up] [left] [right]", "with the stick:\nup, left, right" },
    { 654, 654, "Directional button [up] Move forward Directional button [left] Move left Directional button [right] Move right",
      "Stick up        Move forward\nStick left      Move left\nStick right    Move right" },
    { 654, 654, "Directional button [down] Brake [SWITCH] Brake [CANCEL] Jump", "Stick down    Brake\n<Brake>    Brake\n<Jump>    Jump" },
    { 654, 654, "Directional button [left] + [PAGEDOWN]Edge Left Directional button [right] + [PAGEDOWN]Edge Right",
      "Stick left + <Hard turn>    Edge Left\nStick right + <Hard turn>    Edge Right" },
    { 658, 683, "Press the [SWITCH]", "Press <Map>" },
    { 687, 688, "[OK] Confirm route.", "<Climb>    Confirm route." },
    /* the world map: its place is none of the fields */
    { 1, 85, "(Place a landmark by pushing [OK] button)", "(Place a landmark with <Set marker>)" },
    { 1, 85, "Press the [OK] button to get on /move forward.", "<Get on> to get on,\n<Forward> to move forward." },
    { 1, 85, "Press the [CANCEL] button to get off /submerge/float.", "<Get off> to get off,\n<Dive>/<Surface> to submerge/float." },
    { 1, 85, "Press the [OK] button to get on.", "Touch <Get on> to get on." },
    { 1, 85, "Press the [CANCEL] button to get off.", "Touch <Get off> to get off." },
};
static const struct { const char *text; unsigned bit; } buttons[] = {
    { "[OK]", ACT_OK }, { "[CANCEL]", ACT_CANCEL }, { "[MENU]", ACT_MENU }, { "[SWITCH]", ACT_SWITCH }, { "[START]", ACT_START },
    { "[ASSIST]", ACT_ASSIST }, { "[PAGEUP]", ACT_PAGE_UP }, { "[PAGEDOWN]", ACT_PAGE_DOWN },
};

enum { LINE = 0xE7, PAGE = 0xE8, TEN = 0xE0, FOUR = 0xE1, MORE = 0xFE, END = 0xFF, MOST = 3000 };
enum { COLOUR = 0xD5, PLAIN = 0xD9 };

static int is_colour(const u8 *p) { return p[0] == MORE && p[1] >= 0xD2 && p[1] <= PLAIN; }
static int blanks(int c) { return c == 0 ? 1 : c == FOUR ? 4 : c == TEN ? 10 : 0; }

static u8 *write(u8 *o, const char *s, int under)
{
    for (; *s; s++)
        switch (*s) {
        case '\n':
            *o++ = LINE;
            for (int i = 0; i < under; i++)
                *o++ = 0;
            break;
        case '<':
            *o++ = MORE, *o++ = COLOUR, *o++ = '[' - 0x20;
            break;
        case '>':
            *o++ = ']' - 0x20, *o++ = MORE, *o++ = PLAIN;
            break;
        case '~':
            *o++ = 0xA9;
            break;
        default:
            *o++ = (u8)(*s - 0x20);
        }
    return o;
}

/* `in` in other words: 1, and `out` (4096 bytes) has them; 0 when it says nothing of buttons */
int touch_reword(const u8 *in, u8 *out, int field)
{
    if (language_japanese)
        return touch_reword_japanese(in, out, field);
    static struct { char c; short from, to; } t[MOST + 8];
    int n = 0, i, at = 0, quoted = 0, changed = 0, end;
    u8 *o = out;
    for (i = 0; in[i] != END && n < MOST && i < MOST;) {
        int from = i, c = in[i], b;
        char as;
        if (is_colour(in + i)) {
            i += 2;
            continue;
        }
        b = blanks(c);
        i += c == MORE ? in[i + 1] == 0xDD ? 4 : 2 : 1;
        quoted |= c == 0xB2;
        as = c == LINE || b ? ' ' : c == PAGE ? '\f' : c == 0xA9 ? '~' : c < 0x5F ? (char)(c + 0x20) : c == 0xE2 ? ',' : 1;
        if (as == ' ' && n && t[n - 1].c == ' ') {
            t[n - 1].to = (short)i;
            continue;
        }
        t[n].c = as;
        t[n].from = (short)from;
        t[n++].to = (short)i;
        if (c == 0xE2) {                         /* a comma with its blank */
            t[n].c = ' ';
            t[n].from = t[n].to = (short)i;
            n++;
        }
    }
    end = i;
    if (in[end] != END)
        return 0;                                /* longer than any there is */
    for (i = 0; i < n;) {
        const char *to = 0;
        char name[40];
        int j = 0, from, till, under = -1, k, open = 0;
        for (auto &r : rules) {
            const char *f = r.from;
            if (field < r.first || field > r.last)
                continue;
            for (j = i; *f && *f != '*' && j < n && t[j].c == *f; j++, f++)
                ;
            if (*f == '*')
                j = n;
            if (!*f || *f == '*') {
                to = r.to;
                break;
            }
        }
        for (k = 0; !to && k < (int)(sizeof buttons / sizeof *buttons); k++) {
            const char *f = buttons[k].text, *w;
            for (j = i; *f && j < n && t[j].c == *f; j++, f++)
                ;
            if (!*f && (w = touch_name(buttons[k].bit, field)) != 0 && strlen(w) < 30) {
                name[0] = '<';
                strcpy(name + 1, w);
                strcat(name, ">");
                to = name;
            }
        }
        if (!to) {
            i++;
            continue;
        }
        from = t[i].from;
        till = t[j - 1].to;
        while (from >= at + 2 && is_colour(in + from - 2) && in[from - 1] != PLAIN)
            from -= 2;                           /* the button's colour goes with it */
        for (k = from; k < till; k++)
            if (is_colour(in + k)) {
                open = in[k + 1] != PLAIN;
                k++;
            } else if (in[k] == LINE && under < 0)
                for (under = 0; blanks(in[k + 1 + under]) == 1; under++)
                    ;
        if (open && is_colour(in + till) && in[till + 1] == PLAIN)
            till += 2;
        if (under > 8)
            under = 0;                           /* it only led to the right side */
        if (under < 0)
            for (under = 0, k = from; !under && k < end; k++)
                if (in[k] == LINE)
                    under = in[k + 1] == FOUR ? 4 : quoted && !in[k + 1] ? 4 : 0;
        for (k = from; k < till; k++)            /* one written with the sign for four blanks */
            if (in[k] == LINE && blanks(in[k + 1]) > 1) {
                under = blanks(in[k + 1]) == 4 ? 4 : 0;
                break;
            }
        memcpy(o, in + at, from - at);
        o = write(o + (from - at), to, under);
        at = till;
        i = j;
        changed = 1;
        if (o - out > 4096 - 700)
            return 0;
    }
    if (!changed || o - out + end - at > 4090)
        return 0;
    memcpy(o, in + at, end + 1 - at);
    return 1;
}
