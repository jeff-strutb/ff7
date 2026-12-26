/* @build old late G8 */
/* The short message that opens in the middle of a menu and goes away by itself. */
#include "ff7.h"

#define OPENING 1
#define OPEN 2
#define CLOSING 3
#define STEPS 3
#define SHOW_TIME 40
#define KEY_TIME 20                     /* from here on a button closes it */

extern u8 menu_message_colours[];
extern u8 menu_message_state;
extern u8 menu_message_text_colour;
extern s32 menu_message_time;
extern u8 menu_message_has_place;
extern u8 menu_message_step;
extern s16 menu_message_x;
extern s16 menu_message_y;
extern u8 *menu_message_text;

s32 PadReadFirst(void);
void SetMenuRect(RECT *rect, s32 x, s32 y, s32 w, s32 h);
void SaveWindowColours(void);
void RestoreWindowColours(void);
void UseWindowColours(u8 *colours);
void DrawMenuWindowLow(RECT *window);
s32 GetTextWidthLow(u8 *text);
void DrawMenuTextLow(s32 x, s32 y, u8 *text, u8 colour);
s32 DiscStep(void);

/*
 * @routine main 8001F6AC MenuNothing
 * WHAT IT DOES: Nothing. The equipment menu calls it.
 * HOW: It is empty.
 * Entry: nothing. Exit: nothing.
 */
void MenuNothing(void)
{
}

/*
 * @routine main 8001F6B4 IsMenuMessageOpen
 * WHAT IT DOES: Tells whether a short message is on the screen.
 * HOW: Its state is 0 when there is none.
 * Entry: nothing. Exit: the state.
 */
u8 IsMenuMessageOpen(void)
{
    return menu_message_state;
}

/*
 * @routine main 8001F6C0 OpenMenuMessage
 * WHAT IT DOES: Opens a short message.
 * HOW: Sets the time, the text and the first step.
 * Entry: the text, its colour. Exit: the message's state.
 */
void OpenMenuMessage(u8 *text, u8 colour)
{
    menu_message_state = OPENING;
    menu_message_text_colour = colour;
    menu_message_time = SHOW_TIME;
    menu_message_text = text;
    menu_message_step = 1;
}

/*
 * @routine main 8001F6E4 SetMenuMessagePlace
 * WHAT IT DOES: Gives the short messages a place of their own, or takes it away.
 * HOW: Without a place they are in the middle, and one that is open is closed at once.
 * Entry: whether there is a place, the place. Exit: the three globals.
 */
void SetMenuMessagePlace(s16 on, s16 x, s16 y)
{
    menu_message_has_place = on;
    if (on) {
        menu_message_x = x;
        menu_message_y = y;
    } else {
        menu_message_state = 0;
    }
}

/*
 * @routine main 8001F710 DrawMenuMessageLow
 * WHAT IT DOES: Opens, shows and closes the short message, one frame at a time.
 * HOW: The window grows in steps of a third, stays for its time, and shrinks again. A message in the
 *      middle goes by itself or with a button, one with a place only with a button. Its window has
 *      colours of its own, so the player's are kept aside meanwhile.
 * Entry: nothing. Exit: the picture; the message's state.
 */
void DrawMenuMessageLow(void)
{
    RECT window;
    s32 textWidth;
    s32 width;
    s32 height;
    s32 x;
    s32 y;

    if (menu_message_state) {
        textWidth = GetTextWidthLow(menu_message_text);
        switch (menu_message_state) {
        case OPENING:
            width = textWidth / 3 * menu_message_step;
            height = menu_message_step * 8;
            if (!menu_message_has_place) {
                x = 180;
                y = 104;
                SetMenuRect(&window, x - width / 2, y - height / 2, width, height);
            } else {
                s32 rise;

                x = menu_message_x;
                y = menu_message_y;
                rise = height / 2 - 12;
                SetMenuRect(&window, x + (textWidth + 16) / 2 - width / 2, y - rise, width, height);
            }
            menu_message_step++;
            if (menu_message_step == STEPS) {
                menu_message_step = STEPS - 1;
                menu_message_state = OPEN;
            }
            break;
        case OPEN:
            if (!menu_message_has_place) {
                x = 180;
                y = 104;
                DrawMenuTextLow(x - textWidth / 2, y - 6, menu_message_text, menu_message_text_colour);
                SetMenuRect(&window, x - textWidth / 2 - 8, y - 12, textWidth + 16, 24);
            } else {
                x = menu_message_x;
                y = menu_message_y;
                DrawMenuTextLow(x + 8, y + 6, menu_message_text, menu_message_text_colour);
                SetMenuRect(&window, x, y, textWidth + 16, 24);
            }
            if (menu_message_time) {
                menu_message_time--;
            }
            if (menu_message_time < KEY_TIME && !DiscStep()) {
                if (!menu_message_has_place && !menu_message_time) {
                    menu_message_state = CLOSING;
                } else if (PadReadFirst()) {
                    menu_message_state = CLOSING;
                }
            }
            break;
        case CLOSING:
            width = textWidth / 3 * menu_message_step;
            height = menu_message_step * 8;
            if (!menu_message_has_place) {
                x = 180;
                y = 104;
                SetMenuRect(&window, x - width / 2, y - height / 2, width, height);
            } else {
                s32 rise;

                x = menu_message_x;
                y = menu_message_y;
                rise = height / 2 - 12;
                SetMenuRect(&window, x + (textWidth + 16) / 2 - width / 2, y - rise, width, height);
            }
            menu_message_step--;
            if (!menu_message_step) {
                menu_message_state = 0;
            }
            break;
        }
        SaveWindowColours();
        UseWindowColours(menu_message_colours);
        DrawMenuWindowLow(&window);
        RestoreWindowColours();
    }
}
