/* A menu that was begun and never filled: two windows, one text without sense, a cursor over three rows. */
#include "../menu.h"

extern s32 begin_menu_step;
extern RECT begin_menu_windows[];
extern u8 begin_menu_text[];
extern MenuCursor begin_menu_cursors[];

/*
 * @routine bginmenu 801D0000 OpenBeginnerScreen
 * WHAT IT DOES: Opens the empty menu.
 * HOW: It sets two cursors, of three rows and of nine with three seen, and the step to 0.
 * Entry: nothing. Exit: nothing.
 */
void OpenBeginnerScreen(void)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */

    MenuCursorInit(&begin_menu_cursors[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    MenuCursorInit(&begin_menu_cursors[1], 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, 0, 0, 0);
    begin_menu_step = 0;
}

/*
 * @routine bginmenu 801D00C4 RunBeginnerScreen
 * WHAT IT DOES: One picture of the empty menu.
 * HOW: The hand, a text whose codes make no word, two windows. Cross goes back to the main menu.
 * Entry: nothing. Exit: nothing.
 */
void RunBeginnerScreen(void)
{
    RECT unused[2];                     /* the frame has room for it, nothing uses it */
    s32 i;

    DrawMenuTitleLow(menu_picture);
    if (begin_menu_step == 0) {
        DrawWindowHand(0, begin_menu_windows[1].y + begin_menu_cursors[0].row * 64 + 32);
    }
    DrawMenuTextLow(16, 11, begin_menu_text, COLOUR_WHITE);
    for (i = 0; i < 2; i++) {
        DrawMenuWindowLow(&begin_menu_windows[i]);
    }
    MenuCursorMove(&begin_menu_cursors[begin_menu_step]);
    if (menu_pad_repeated & BUTTON_CROSS) {
        StartMenuTransition(5, 0);
        SetMenuScreen(0);
    }
}

/*
 * @routine bginmenu 801D01BC IdleBeginnerScreen
 * WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void IdleBeginnerScreen(void)
{
}
