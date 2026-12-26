/* @build old late G8 */
/* The buttons of the two pads: reading them, the player's own order of them, repeats, and a script that
 * presses them in the player's place. */
#include "ff7.h"

#define NO_PAD 255
#define PLAIN_PAD 65
#define BUTTONS 16
#define PRESS_TIME 20                   /* frames from one press of the script to the next */
#define MENU_FIRST_WAIT 15
#define MENU_WAIT 3
#define BATTLE_FIRST_WAIT 7
#define BATTLE_WAIT 1
#define TEXT_END 255

/* What Sony's library writes for a pad. A button that is down is a 0. */
typedef struct {
    /* 0x00 */ u8 status;
    /* 0x01 */ u8 kind;
    /* 0x02 */ u8 high;
    /* 0x03 */ u8 low;
    /* 0x04 */ u8 unk04[30];
} PadBuffer;                                        /* 0x22 bytes */

extern s16 menu_pad_repeating;                 /* the menus: set while the first pad repeats */
extern s16 menu_pad2_repeating;                 /* and the second */
extern s16 menu_pad_wait;                 /* the menus: calls since the last change or repeat, first pad */
extern s16 menu_pad2_wait;                 /* and the second */
extern s16 battle_pad_repeating;                 /* the battle, the same four */
extern s16 battle_pad2_repeating;
extern s16 battle_pad_wait;
extern s16 battle_pad2_wait;
extern u8 pads_started;
extern u8 button_script_text_open;
extern s16 button_script_text_x;                 /* where the script's messages stand */
extern s16 button_script_text_y;
extern s32 button_script_wait;
extern u8 *button_script;
extern PadBuffer pad_buffers[2];
extern u16 menu_settings;
extern u8 own_button_order[];

/* These belong to this file, so they are not reached through $gp. */
u16 heldButtons;                         /* the menus, first pad: what is down */
u16 menu_pad_before;                         /* what was down before */
u16 menu_pad_pressed;                         /* what went down */
u16 menu_pad_repeated;                         /* the same with repeats */
u16 menu_pad2_held;                         /* the second pad, the same four */
u16 menu_pad2_before;
u16 menu_pad2_pressed;
u16 menu_pad2_repeated;
u16 battle_pad_held;                         /* the battle: the same eight again */
u16 battle_pad_before;
u16 battle_pad_pressed;
u16 battle_pad_repeated;
u16 battle_pad2_held;
u16 battle_pad2_before;
u16 battle_pad2_pressed;
u16 battle_pad2_repeated;
s32 button_script_running;                         /* set while the script presses the buttons */

void StartPAD(void);
void InitPAD(PadBuffer *first, s32 firstSize, PadBuffer *second, s32 secondSize);
s32 GetMenuTransition(void);
s32 DiscStep(void);
u8 IsMenuMessageOpen(void);
void OpenMenuMessage(u8 *text, u8 colour);
void SetMenuMessagePlace(s16 on, s16 x, s16 y);

#define BUTTONS_OWN_ORDER ((menu_settings >> 2) & 3)
#define PAD_HELD(pad) (pad_buffers[pad].status != NO_PAD ? pad_buffers[pad].kind == PLAIN_PAD ? \
                       ~(pad_buffers[pad].low | (pad_buffers[pad].high << 8)) : 0 : 0)

void PadStart(void);
void StartMenuTutorial(u8 *script);
u16 PadReadFirst(void);
u8 *ShowTutorialText(u8 *script);
void CheckTutorialText(void);
s32 StepMenuTutorial(void);
u16 ReadTutorialButtons(void);
u32 PadReadBoth(void);

/*
 * @routine main 8001C434 PadStart
 * WHAT IT DOES: Starts the reading of the pads and stops the script.
 * HOW: Sony's library is only started once.
 * Entry: nothing. Exit: the library writes to the two buffers.
 */
void PadStart(void)
{
    if (!pads_started) {
        pads_started = 1;
        StartPAD();
        InitPAD(&pad_buffers[0], 4, &pad_buffers[1], 4);
    }
    button_script_running = 0;
}

/*
 * @routine main 8001C484 StartMenuTutorial
 * WHAT IT DOES: Sets the script that presses the buttons.
 * HOW: It begins after 20 frames.
 * Entry: the script. Exit: its place and the wait.
 */
void StartMenuTutorial(u8 *script)
{
    button_script = script;
    button_script_wait = PRESS_TIME;
}

/*
 * @routine main 8001C498 PadReadFirst
 * WHAT IT DOES: Tells the buttons that are down on the first pad.
 * HOW: Only a plain pad counts. Its two bytes are turned over.
 * Entry: nothing. Exit: one bit for each button.
 */
u16 PadReadFirst(void)
{
    u16 held;

    held = PAD_HELD(0);
    return held;
}

/*
 * @routine main 8001C4E8 ShowTutorialText
 * WHAT IT DOES: Shows a text of the script as a short message.
 * HOW: The text stands in the script itself. Its end is looked for; the codes 250 to 254 have a second
 *      byte. The script waits until the message is gone.
 * Entry: the text. Exit: the script behind it.
 */
u8 *ShowTutorialText(u8 *script)
{
    s32 i;

    button_script_text_open = 1;
    SetMenuMessagePlace(1, button_script_text_x, button_script_text_y);
    OpenMenuMessage(script, 7);
    for (i = 0; i < 256; i++) {
        switch (*script) {
        case 250:
        case 251:
        case 252:
        case 253:
        case 254:
            script += 2;
            break;
        default:
            script++;
            break;
        }
        if (*script == TEXT_END) {
            script++;
            break;
        }
    }
    return script;
}

/*
 * @routine main 8001C58C CheckTutorialText
 * WHAT IT DOES: Lets the script go on when its message is gone.
 * HOW: Asks whether a message is on the screen.
 * Entry: nothing. Exit: button_script_text_open.
 */
void CheckTutorialText(void)
{
    if (!IsMenuMessageOpen()) {
        button_script_text_open = 0;
    }
}

/*
 * @routine main 8001C5BC StepMenuTutorial
 * WHAT IT DOES: Carries out one order of the script that presses the buttons.
 * HOW: 0 waits, 2 to 13 press a button, 16 shows a text, 18 says where, 17 ends the script.
 * Entry: nothing. Exit: the button; the wait until the next order.
 */
s32 StepMenuTutorial(void)
{
    s32 held = 0;
    u8 order;

    if (button_script_text_open) {
        CheckTutorialText();
    } else {
        order = *button_script++;
        switch (order) {
        case 0:
            button_script_wait = *button_script++;
            button_script_wait += *button_script << 8;
            button_script++;
            break;
        case 2:
            held = 0x1000;
            button_script_wait = PRESS_TIME;
            break;
        case 3:
            held = 0x4000;
            button_script_wait = PRESS_TIME;
            break;
        case 4:
            held = 0x8000;
            button_script_wait = PRESS_TIME;
            break;
        case 5:
            held = 0x2000;
            button_script_wait = PRESS_TIME;
            break;
        case 8:
            held = 0x80;
            button_script_wait = PRESS_TIME;
            break;
        case 9:
            held = 0x20;
            button_script_wait = PRESS_TIME;
            break;
        case 6:
            held = 0x10;
            button_script_wait = PRESS_TIME;
            break;
        case 7:
            held = 0x40;
            button_script_wait = PRESS_TIME;
            break;
        case 10:
            held = 8;
            button_script_wait = PRESS_TIME;
            break;
        case 11:
            held = 2;
            button_script_wait = PRESS_TIME;
            break;
        case 12:
            held = 4;
            button_script_wait = PRESS_TIME;
            break;
        case 13:
            held = 1;
            button_script_wait = PRESS_TIME;
            break;
        case 16:
            button_script = ShowTutorialText(button_script);
            button_script_wait = 80;
            break;
        case 18:
            button_script_text_x = *button_script++;
            button_script_text_x += *button_script << 8;
            button_script++;
            button_script_text_y = *button_script++;
            button_script_text_y += *button_script << 8;
            button_script++;
            button_script_wait = 60;
            break;
        case 17:
            SetMenuMessagePlace(0, 0, 0);
            button_script_running = 0;
            button_script_wait = 0;
            break;
        }
    }
    return held;
}

/*
 * @routine main 8001C788 ReadTutorialButtons
 * WHAT IT DOES: Tells the buttons that the script holds down.
 * HOW: Counts its wait down. The next order waits until the menu is still and the disc is not busy.
 * Entry: nothing. Exit: the button, 0 while it waits.
 */
u16 ReadTutorialButtons(void)
{
    s32 held = 0;

    if (button_script_wait) {
        button_script_wait--;
    } else if (GetMenuTransition() == 0 || GetMenuTransition() == 1) {
        if (!DiscStep()) {
            held = StepMenuTutorial();
        }
    }
    return held;
}

/*
 * @routine main 8001C808 PadReadBoth
 * WHAT IT DOES: Tells the buttons that are down on both pads.
 * HOW: While the script runs it stands for the first pad.
 * Entry: nothing. Exit: the first pad in the lower half, the second in the upper.
 */
u32 PadReadBoth(void)
{
    u16 first;
    u16 second;

    if (!button_script_running) {
        first = PAD_HELD(0);
    } else {
        first = ReadTutorialButtons();
    }
    second = PAD_HELD(1);
    return first | (second << 16);
}

/*
 * @routine main 8001C8D4 PadReadInOwnOrder
 * WHAT IT DOES: Tells the buttons that are down, in the order the player chose.
 * HOW: A table names the new button of each. The second pad and the script are left as they are.
 * Entry: nothing. Exit: the first pad in the lower half, the second in the upper.
 */
u32 PadReadInOwnOrder(void)
{
    u32 held;
    u32 second;
    u32 first;
    s32 i;

    held = PadReadBoth();
    second = held & 0xFFFF0000;
    if (BUTTONS_OWN_ORDER && !button_script_running) {
        first = 0;
        for (i = 0; i < BUTTONS; i++) {
            if (held & (1 << i)) {
                first |= 1 << own_button_order[i];
            }
        }
    } else {
        first = held & 0xFFFF;
    }
    return first | second;
}

/*
 * @routine main 8001C980 PadUpdateBattle
 * WHAT IT DOES: Tells the battle's menus which buttons went down, and repeats those that stay down.
 * HOW: Works on a copy of the buttons read last. The first repeat comes after eight calls, the next ones
 *      every second call.
 * Entry: nothing. Exit: battle_pad_held for both pads.
 */
void PadUpdateBattle(void)
{
    u16 changed;
    u16 changedToo;

    battle_pad2_held = menu_pad2_held;
    battle_pad_held = heldButtons;
    changed = battle_pad_held ^ battle_pad_before;
    battle_pad_pressed = changed & battle_pad_held;
    if (battle_pad_held != battle_pad_before) {
        battle_pad_repeating = 0;
        battle_pad_wait = 0;
    } else if (battle_pad_repeating) {
        if (battle_pad_wait == BATTLE_WAIT) {
            battle_pad_repeated = battle_pad_held;
            battle_pad_wait = 0;
        } else {
            battle_pad_wait++;
            battle_pad_repeated = 0;
        }
    } else {
        if (battle_pad_wait == BATTLE_FIRST_WAIT) {
            battle_pad_repeating = 1;
            battle_pad_wait = 0;
        } else {
            battle_pad_wait++;
        }
        battle_pad_repeated = 0;
    }
    changedToo = battle_pad2_held ^ battle_pad2_before;
    battle_pad2_pressed = changedToo & battle_pad2_held;
    if (battle_pad2_held != battle_pad2_before) {
        battle_pad2_repeating = 0;
        battle_pad2_wait = 0;
    } else if (battle_pad2_repeating) {
        if (battle_pad2_wait == BATTLE_WAIT) {
            battle_pad2_repeated = battle_pad2_held;
            battle_pad2_wait = 0;
        } else {
            battle_pad2_wait++;
            battle_pad2_repeated = 0;
        }
    } else {
        if (battle_pad2_wait == BATTLE_FIRST_WAIT) {
            battle_pad2_repeating = 1;
            battle_pad2_wait = 0;
        } else {
            battle_pad2_wait++;
        }
        battle_pad2_repeated = 0;
    }
    battle_pad_repeated = battle_pad_repeated | battle_pad_pressed;
    battle_pad2_repeated = battle_pad2_repeated | battle_pad2_pressed;
    battle_pad_before = battle_pad_held;
    battle_pad2_before = battle_pad2_held;
}

/*
 * @routine main 8001CB48 PadUpdateMenus
 * WHAT IT DOES: Reads the pads for the menus: what is down, what went down, and repeats.
 * HOW: The first pad has the order the player chose, unless the script presses the buttons. The first
 *      repeat comes after sixteen calls, the next ones every fourth call.
 * Entry: nothing. Exit: heldButtons for both pads.
 */
void PadUpdateMenus(void)
{
    u32 held;
    s32 i;
    u16 changed;
    u16 changedToo;

    held = PadReadBoth();
    menu_pad2_held = held >> 16;
    if (BUTTONS_OWN_ORDER && !button_script_running) {
        heldButtons = 0;
        for (i = 0; i < BUTTONS; i++) {
            if (held & (1 << i)) {
                heldButtons = heldButtons | (1 << own_button_order[i]);
            }
        }
    } else {
        heldButtons = held;
    }
    menu_pad_repeated = 0;
    changed = heldButtons ^ menu_pad_before;
    menu_pad_pressed = changed & heldButtons;
    if (heldButtons != menu_pad_before) {
        menu_pad_wait = 0;
        menu_pad_repeating = 0;
    } else if (menu_pad_repeating) {
        if (menu_pad_wait == MENU_WAIT) {
            menu_pad_repeated = heldButtons;
            menu_pad_wait = 0;
        } else {
            menu_pad_wait++;
        }
    } else {
        if (menu_pad_wait == MENU_FIRST_WAIT) {
            menu_pad_repeating = 1;
            menu_pad_wait = 0;
        } else {
            menu_pad_wait++;
        }
    }
    changedToo = menu_pad2_held ^ menu_pad2_before;
    menu_pad2_pressed = changedToo & menu_pad2_held;
    if (menu_pad2_held != menu_pad2_before) {
        menu_pad2_repeating = 0;
        menu_pad2_wait = 0;
    } else if (menu_pad2_repeating) {
        if (menu_pad2_wait == MENU_WAIT) {
            menu_pad2_repeated = menu_pad2_held;
            menu_pad2_wait = 0;
        } else {
            menu_pad2_wait++;
            menu_pad2_repeated = 0;
        }
    } else {
        if (menu_pad2_wait == MENU_FIRST_WAIT) {
            menu_pad2_repeating = 1;
            menu_pad2_wait = 0;
        } else {
            menu_pad2_wait++;
        }
        menu_pad2_repeated = 0;
    }
    menu_pad_repeated = menu_pad_repeated | menu_pad_pressed;
    menu_pad2_repeated = menu_pad2_repeated | menu_pad2_pressed;
    menu_pad_before = heldButtons;
    menu_pad2_before = menu_pad2_held;
}
