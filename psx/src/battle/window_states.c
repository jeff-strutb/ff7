/* Opening and closing the windows of the battle menu, and the part of a window its contents may be drawn in. */
#include "menu_drawing.h"

#define ITS_OWN_PLACE -1                /* given as a place: the window opens where it was */

extern void (*battle_window_openers[])();
extern s32 target_hand_drawn;
extern s32 target_hand_x;
extern s32 target_hand_y;

/*
 * @routine battle 800D9BF4 LimitDrawingToBattleWindow
 * WHAT IT DOES: Limits the drawing to the inside of a window's list, so that a list that moves is cut at the frame.
 * HOW: The part of the window that is seen, 3 lines less above and below.
 * Entry: the window. Exit: one packet in the kernel's drawing list.
 */
void LimitDrawingToBattleWindow(s16 window)
{
    s32 top;
    s32 y;

    SetDefDrawEnv(&menu_drawing_environment, battleWindows[window].x,
                  battleWindows[window].y + (battle_frame_side == 0 ? MENU_TOP_LOWER : MENU_TOP),
                  battleWindows[window].width, battleWindows[window].height);
    menu_drawing_environment.isbg = 0;
    menu_drawing_environment.dfe = 1;
    menu_drawing_environment.clip.x = battleWindows[window].shownLeft + battleWindows[window].x;
    top = battleWindows[window].shownTop;
    y = battleWindows[window].y;
    menu_drawing_environment.clip.y = battle_frame_side == 0 ? y + top + MENU_TOP_LOWER + 3 : top + y + MENU_TOP + 3;
    menu_drawing_environment.clip.w = battleWindows[window].shownWidth;
    menu_drawing_environment.clip.h = battleWindows[window].shownHeight - 6;
    menu_drawing_environment.tpage = TEXTURE_PAGE;
    SetDrawEnv(next_packet.drawing, &menu_drawing_environment);
    AddPrim(menu_draw_list, next_packet.any);
    next_packet.drawing++;
}

/*
 * @routine battle 800D9DEC GetBattleWindowState
 * WHAT IT DOES: Gives the state of a window.
 * HOW: Reads it from the table.
 * Entry: the window. Exit: 0 closed, 1 opening, 2 running, 3 closing.
 */
s32 GetBattleWindowState(s16 window)
{
    return battleWindowStates[window];
}

/*
 * @routine battle 800D9E0C OpenBattleWindow
 * WHAT IT DOES: Starts to open a window.
 * HOW: A place is taken over unless one of its numbers is -1. The window starts as one point in its middle and gets
 *      its full size on later steps. Its own routine prepares what is in it.
 * Entry: the place, the window. Exit: the window's record and state.
 */
void OpenBattleWindow(x, y, window)
    s16 x;
    s16 y;
    s16 window;
{
    battleWindowStates[window] = WINDOW_OPENING;
    if (x != ITS_OWN_PLACE && y != ITS_OWN_PLACE) {
        battleWindows[window].x = x;
        battleWindows[window].y = y;
    }
    battleWindows[window].shownLeft = battleWindows[window].width / 2;
    battleWindows[window].shownTop = battleWindows[window].height / 2;
    battleWindows[window].shownWidth = 1;
    battleWindows[window].shownHeight = 1;
    battle_window_openers[window]();
}

/*
 * @routine battle 800D9F5C CloseBattleWindow
 * WHAT IT DOES: Starts to close a window.
 * HOW: Only its state is set; it closes on later steps.
 * Entry: the window. Exit: battleWindowStates.
 */
void CloseBattleWindow(window)
    s16 window;
{
    battleWindowStates[window] = WINDOW_CLOSING;
}

/*
 * @routine battle 800D9F80 HideBattlePointer
 * WHAT IT DOES: Forgets where the hand at the target was drawn.
 * HOW: A place off the screen means that nothing has to be put back.
 * Entry: nothing. Exit: target_hand_drawn, target_hand_x and target_hand_y.
 */
void HideBattlePointer(void)
{
    target_hand_drawn = 0;
    target_hand_x = -0x100;
    target_hand_y = -0x100;
}
