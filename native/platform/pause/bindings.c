/* bindings.c: the player's keys and buttons (bindings.h). */
#include <stdio.h>
#include <string.h>

#include "../os/actions.h"
#include "bindings.h"
#include "host.h"
#include "os.h"

/* The original's keys are on the number pad, which many keyboards do not have. These lie under the left hand,
 * with the arrows under the right; the number pad and what else stood in for it work beside them (input.cpp).
 * The buttons are the original's, each by what lies there on today's controllers; Start is on the right stick,
 * for the button that was it opens the pause menu. */
static const struct {
    const char *name, *kept;
    unsigned action;
    unsigned char key, button;
} what_is[BINDS] = {
    { "OK", "OK", ACT_OK, 44, 237 },                           /* Z; below */
    { "Cancel", "Cancel", ACT_CANCEL, 45, 236 },               /* X; right */
    { "Menu", "Menu", ACT_MENU, 31, 238 },                     /* S; above */
    { "Switch", "Switch", ACT_SWITCH, 30, 235 },               /* A; left */
    { "Page up", "PageUp", ACT_PAGE_UP, 16, 239 },             /* Q; the shoulders */
    { "Page down", "PageDown", ACT_PAGE_DOWN, 17, 240 },       /* W */
    { "Camera", "Camera", ACT_CAMERA, 2, 241 },                /* 1; the triggers */
    { "Target", "Target", ACT_TARGET, 3, 242 },                /* 2 */
    { "Assist", "Assist", ACT_ASSIST, 42, 243 },               /* Shift; view */
    { "Start", "Start", ACT_START, 57, 244 },                  /* Space; the right stick, pressed */
    { "Up", "Up", ACT_UP, 200, 227 },
    { "Down", "Down", ACT_DOWN, 208, 228 },
    { "Left", "Left", ACT_LEFT, 203, 229 },
    { "Right", "Right", ACT_RIGHT, 205, 230 }
};
static const char *const kind_of[DEVS] = { "Key", "Pad" };

static unsigned char s_own[DEVS][BINDS];
static int s_use_own, s_stick;

static int standard(int dev, int what) { return dev == DEV_KEYS ? what_is[what].key : what_is[what].button; }
unsigned bind_action(int what) { return what_is[what].action; }
const char *bind_name(int what) { return what_is[what].name; }
int bind_of(int dev, int what) { return s_use_own ? s_own[dev][what] : standard(dev, what); }
int bind_own(void) { return s_use_own; }
int bind_stick(void) { return s_stick; }

/* ---- what can be bound ----------------------------------------------------------------------------- */
/* each key's name, in the game's words; a key that is not here cannot be bound: Escape, F11, F12, Caps Lock,
 * the other locks and the system's keys */
static const struct { unsigned char key; const char *name; } keys[] = {
    { 2, "1" }, { 3, "2" }, { 4, "3" }, { 5, "4" }, { 6, "5" }, { 7, "6" }, { 8, "7" }, { 9, "8" }, { 10, "9" },
    { 11, "0" }, { 12, "MINUS" }, { 13, "EQUALS" }, { 14, "BACKSPACE" }, { 15, "TAB" }, { 16, "Q" }, { 17, "W" },
    { 18, "E" }, { 19, "R" }, { 20, "T" }, { 21, "Y" }, { 22, "U" }, { 23, "I" }, { 24, "O" }, { 25, "P" },
    { 26, "LEFT BRACKET" }, { 27, "RIGHT BRACKET" }, { 28, "RETURN" }, { 29, "LEFT CONTROL" }, { 30, "A" },
    { 31, "S" }, { 32, "D" }, { 33, "F" }, { 34, "G" }, { 35, "H" }, { 36, "J" }, { 37, "K" }, { 38, "L" },
    { 39, "SEMICOLON" }, { 40, "APOSTROPHE" }, { 41, "GRAVE" }, { 42, "LEFT SHIFT" }, { 43, "BACKSLASH" },
    { 44, "Z" }, { 45, "X" }, { 46, "C" }, { 47, "V" }, { 48, "B" }, { 49, "N" }, { 50, "M" }, { 51, "COMMA" },
    { 52, "PERIOD" }, { 53, "SLASH" }, { 54, "RIGHT SHIFT" }, { 55, "NUMPAD *" }, { 56, "LEFT ALT" }, { 57, "SPACE" },
    { 59, "F1" }, { 60, "F2" }, { 61, "F3" }, { 62, "F4" }, { 63, "F5" }, { 64, "F6" }, { 65, "F7" }, { 66, "F8" },
    { 67, "F9" }, { 68, "F10" }, { 71, "NUMPAD 7" }, { 72, "NUMPAD 8" }, { 73, "NUMPAD 9" }, { 74, "NUMPAD -" },
    { 75, "NUMPAD 4" }, { 76, "NUMPAD 5" }, { 77, "NUMPAD 6" }, { 78, "NUMPAD +" }, { 79, "NUMPAD 1" },
    { 80, "NUMPAD 2" }, { 81, "NUMPAD 3" }, { 82, "NUMPAD 0" }, { 83, "NUMPAD ." }, { 156, "ENTER" },
    { 157, "RIGHT CONTROL" }, { 181, "NUMPAD /" }, { 184, "RIGHT ALT" }, { 199, "HOME" }, { 200, "UP" },
    { 201, "PAGE UP" }, { 203, "LEFT" }, { 205, "RIGHT" }, { 207, "END" }, { 208, "DOWN" }, { 209, "PAGE DOWN" },
    { 210, "INSERT" }, { 211, "DELETE" }
};

const char *bind_key_name(int key)
{
    size_t i;
    for (i = 0; i < sizeof keys / sizeof keys[0]; i++)
        if (keys[i].key == key)
            return keys[i].name;
    return NULL;
}

/* the game's number for a button, host.h's bit, and what is printed there */
static const struct { unsigned char code, bit; const char *name[3]; } buttons[] = {
    { 237, 0, { "A", "CROSS", "B" } }, { 236, 1, { "B", "CIRCLE", "A" } },
    { 235, 2, { "X", "SQUARE", "Y" } }, { 238, 3, { "Y", "TRIANGLE", "X" } },
    { 239, 4, { "LB", "L1", "L" } }, { 240, 5, { "RB", "R1", "R" } },
    { 241, 10, { "LT", "L2", "ZL" } }, { 242, 11, { "RT", "R2", "ZR" } },
    { 243, 6, { "VIEW", "CREATE", "MINUS" } }, { 244, 9, { "RS", "R3", "RS" } },
    { 245, 8, { "LS", "L3", "LS" } },
    { 227, 12, { "UP", "UP", "UP" } }, { 228, 14, { "DOWN", "DOWN", "DOWN" } },
    { 229, 15, { "LEFT", "LEFT", "LEFT" } }, { 230, 13, { "RIGHT", "RIGHT", "RIGHT" } }
};
enum { BUTTONS = sizeof buttons / sizeof buttons[0] };

int bind_host_bit(int code)
{
    int i;
    for (i = 0; i < BUTTONS; i++)
        if (buttons[i].code == code)
            return buttons[i].bit;
    return -1;
}

int bind_code_of_bit(int bit)
{
    int i;
    for (i = 0; i < BUTTONS; i++)
        if (buttons[i].bit == bit)
            return buttons[i].code;
    return 0;
}

static int column(int kind) { return kind == HOST_PAD_PLAYSTATION ? 1 : kind == HOST_PAD_NINTENDO ? 2 : 0; }

const char *bind_pad_name(int code, int kind)
{
    int i;
    for (i = 0; i < BUTTONS; i++)
        if (buttons[i].code == code)
            return buttons[i].name[column(kind)];
    return NULL;
}

const char *bind_menu_button(int kind)
{
    static const char *const name[] = { "Menu", "Options", "Plus" };
    return name[column(kind)];
}

static int allowed(int dev, int code)
{
    return dev == DEV_KEYS ? bind_key_name(code) != NULL : bind_host_bit(code) >= 0;
}

int bind_key_free(int key)
{
    int i;
    for (i = 0; i < BINDS; i++)
        if (bind_of(DEV_KEYS, i) == key)
            return 0;
    return 1;
}

/* ---- what is kept ------------------------------------------------------------------------------------- */
static void keep(void)
{
    char name[40];
    int dev, i;
    for (dev = 0; dev < DEVS; dev++)
        for (i = 0; i < BINDS; i++) {
            snprintf(name, sizeof name, "%s%s", kind_of[dev], what_is[i].kept);
            ff7_setting_put(name, s_own[dev][i]);
        }
}

/* Read as one: a table where a key is missing, does two things or cannot be bound is no table. */
void bind_load(void)
{
    char name[40];
    int dev, i, k;
    for (dev = 0; dev < DEVS; dev++) {
        int good = 1;
        for (i = 0; i < BINDS; i++) {
            int v;
            snprintf(name, sizeof name, "%s%s", kind_of[dev], what_is[i].kept);
            v = ff7_setting(name, standard(dev, i));
            good = good && v > 0 && v < 256 && allowed(dev, v);
            for (k = 0; k < i; k++)
                good = good && s_own[dev][k] != v;
            s_own[dev][i] = (unsigned char)v;
        }
        if (!good) {
            ff7_log("settings: the %s bindings make no sense; the defaults hold", dev == DEV_KEYS ? "keys'" : "controller's");
            for (i = 0; i < BINDS; i++)
                s_own[dev][i] = (unsigned char)standard(dev, i);
        }
    }
    s_use_own = ff7_setting("Buttons", 0) == 1;
    s_stick = ff7_setting("WalkStick", 0) == 1;
}

static void bind_use_own(int own)
{
    s_use_own = own != 0;
    ff7_setting_put("Buttons", s_use_own);
}

int bind_take(int dev, int what, int code)
{
    int i, d, was = bind_of(dev, what);
    if (!allowed(dev, code))
        return 0;
    if (was == code)
        return 1;
    if (!s_use_own)                              /* what is in force is where the change begins */
        for (d = 0; d < DEVS; d++)
            for (i = 0; i < BINDS; i++)
                s_own[d][i] = (unsigned char)standard(d, i);
    for (i = 0; i < BINDS; i++)
        if (s_own[dev][i] == code)
            s_own[dev][i] = (unsigned char)was;
    s_own[dev][what] = (unsigned char)code;
    keep();
    bind_use_own(1);
    return 1;
}

void bind_defaults(void)
{
    bind_use_own(0);
    bind_set_stick(0);
}

void bind_set_stick(int right)
{
    s_stick = right != 0;
    ff7_setting_put("WalkStick", s_stick);
}
