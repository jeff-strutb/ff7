#include "game.h"

/* WHAT IT DOES: Sets the start values of the sixth menu screen, Order, which is never opened:
 *      the order is changed in the main menu itself.
 * HOW: Fills two cursors with three visible rows each; the second list has nine.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F97D0 ff7 OpenOrderScreen */
void OpenOrderScreen(void)
{
    int unused[8];

    InitMenuCursor((MenuCursor *)orderScreenCursor, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    InitMenuCursor((MenuCursor *)orderListCursor, 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, 0, 0, 0, 0);
    orderCursorNumber = 0;
}

/* WHAT IT DOES: Runs the unused order screen for one frame.
 * HOW: Draws the title, two windows and a hand that moves over three rows. The button that
 *      chooses does nothing; the one that cancels goes back to the main menu. It is drawn only
 *      for the 640 by 480 screen.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F9836 ff7 RunOrderScreen */
void RunOrderScreen(void)
{
    int notUsed[4];
    int i;
    int unused[7];

    DrawMenuTitle(menuTitleNumber);
    switch (orderCursorNumber) {
    case 0:
        DrawMenuHand(0, orderListTop + orderScreenCursorRow * 64 + 32, 0);
    }
    DrawMenuText(16, 11, orderTitleText, 7, 0);
    for (i = 0; i < 2; i++) {
        DrawMenuWindow((MenuRects *)((int)orderWindows + i * 8), 0.0f);
    }
    MoveMenuCursor((MenuCursor *)(orderCursorNumber * 56 + (int)orderScreenCursor));
    switch (orderCursorNumber) {
    case 0:
        AreButtonsPressed(32);
    }
    if (IsMenuButtonRepeated(64)) {
        StartMenuTransition(5, 0);
        SetMenuScreen(0);
    }
}

/* WHAT IT DOES: Does nothing. It stands behind the two routines of the order screen; purpose
 *      not known.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F9919 ff7 IdleOrderScreen */
void IdleOrderScreen(void)
{
}
