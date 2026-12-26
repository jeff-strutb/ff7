/* The hand that points at a line of the battle menu, and the flash of the menu. */
#include "menu_drawing.h"

#define HAND_COLOURS 481                /* the row of the hand's palette */
#define FRONT 35                        /* the place in the drawing list that comes last */

/* How far the hand goes to the right in the lists. The Japanese release has two columns of items and of summons. */
#ifdef JAPAN
#define ITEM_HAND_X (battleMenuCursors[commandMember][CURSOR_ITEMS].column ? 155 : 0)
#define MAGIC_HAND_X 0
#define SUMMON_HAND_X (battleMenuCursors[commandMember][CURSOR_SUMMONS].column ? 120 : 0)
#define WORRY_ANSWER_WIDTH 52
#define WORRY_HAND_X 85
#else
#define ITEM_HAND_X 20
#define MAGIC_HAND_X 3
#define SUMMON_HAND_X 30
#define WORRY_ANSWER_WIDTH (GetWorryAnswerWidthLow() + 32)
#define WORRY_HAND_X 10
#endif

extern s16 limitHandHidden;
extern u16 screenFadeBlue;
extern u16 screenFadeGreen;
extern u16 screenFadeRed;
extern u8 screenFlashOn;
extern s16 menu_hand_x;
extern s16 menu_hand_y;
extern u8 arenaStep;

extern s32 GetWorryAnswerWidthLow(void);

/* Hangs the menu's part of the screen into the list, for all that comes behind it. */
#define USE_MENU_AREA() \
    SetDefDrawEnv(&menu_drawing_environment, 0, battle_frame_side == 0 ? MENU_TOP_LOWER : MENU_TOP, SCREEN_WIDTH, MENU_HEIGHT); \
    menu_drawing_environment.dfe = 1; \
    menu_drawing_environment.isbg = 0; \
    menu_drawing_environment.tpage = TEXTURE_PAGE; \
    SetDrawEnv(next_packet.drawing, &menu_drawing_environment); \
    AddPrim(&places[FRONT], next_packet.any); \
    next_packet.drawing++

/*
 * @routine battle 800D93E4 DrawBattleMenuHandLow
 * WHAT IT DOES: Draws the hand at the line of the menu that is chosen now.
 * HOW: While the screen flashes, the menu gets the colour of the flash first. The window that has the input gives the
 *      place: its corner, and the cursor's column and row times the size of an entry. A window that is still opening has no
 *      hand, and no hand is drawn while the square button is held.
 * Entry: the drawing list. Exit: the place of the hand in menu_hand_x and menu_hand_y.
 */
void DrawBattleMenuHandLow(u32 *places)
{
    if (screenFlashOn) {
        setTile(next_packet.tile);
        SetSemiTrans(next_packet.tile, 1);
        SET_XY(next_packet.tile, 0, 0);
        SET_SIZE(next_packet.tile, SCREEN_WIDTH, MENU_HEIGHT);
        SET_RGB(next_packet.tile, screenFadeRed, screenFadeGreen, screenFadeBlue);
        AddPrim(&places[FRONT], next_packet.tile++);
        USE_MENU_AREA();
    }
    switch (battleInputWindow) {
    case WINDOW_COMMANDS:
        if (battleWindowStates[WINDOW_COMMANDS] != WINDOW_RUNNING) {
            return;
        }
        menu_hand_x = battleWindows[WINDOW_COMMANDS].x + battleMenuCursors[commandMember][CURSOR_COMMANDS].column * 44 - 18 + (battleMenuCursors[commandMember][CURSOR_COMMANDS].column ? 8 : 0);
        menu_hand_y = battleWindows[WINDOW_COMMANDS].y + battleMenuCursors[commandMember][CURSOR_COMMANDS].row * 12 + 7;
        break;
    case WINDOW_LIMITS:
        if (battleWindowStates[WINDOW_LIMITS] != WINDOW_RUNNING || limitHandHidden) {
            return;
        }
        menu_hand_x = battleWindows[WINDOW_LIMITS].x - 18;
        menu_hand_y = battleWindows[WINDOW_LIMITS].y + battleMenuCursors[limitMember][CURSOR_LIMITS].row * 15 + 11;
        break;
    case WINDOW_CHANGE:
    case WINDOW_DEFEND:
        menu_hand_x = battleWindows[battleInputWindow].x - 18;
        menu_hand_y = battleWindows[battleInputWindow].y + 8;
        break;
    case WINDOW_ITEMS:
        if (battleWindowStates[WINDOW_ITEMS] != WINDOW_RUNNING) {
            return;
        }
        menu_hand_x = ITEM_HAND_X;
        menu_hand_y = battleMenuCursors[commandMember][CURSOR_ITEMS].row * 16 + 16;
        break;
    case WINDOW_MAGIC:
        if (battleWindowStates[WINDOW_MAGIC] != WINDOW_RUNNING) {
            return;
        }
        menu_hand_x = battleMenuCursors[commandMember][CURSOR_MAGIC].column * 78 - MAGIC_HAND_X;
        menu_hand_y = battleMenuCursors[commandMember][CURSOR_MAGIC].row * 16 + 16;
        break;
    case WINDOW_SUMMONS:
        if (battleWindowStates[WINDOW_SUMMONS] != WINDOW_RUNNING) {
            return;
        }
        menu_hand_x = SUMMON_HAND_X;
        menu_hand_y = battleMenuCursors[commandMember][CURSOR_SUMMONS].row * 16 + 16;
        break;
    case WINDOW_ENEMY_SKILLS:
        if (battleWindowStates[WINDOW_ENEMY_SKILLS] != WINDOW_RUNNING) {
            return;
        }
        menu_hand_x = battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].column ? 120 : 0;
        menu_hand_y = battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].row * 16 + 16;
        break;
    case WINDOW_COIN: {
        s32 down;

        if (battleWindowStates[WINDOW_COIN] != WINDOW_RUNNING) {
            return;
        }
        menu_hand_x = battleWindows[WINDOW_COIN].x - 18;
        down = battleMenuCursors[commandMember][CURSOR_COIN].row * 12 + 7;
        menu_hand_y = battleWindows[WINDOW_COIN].y + down;
        break;
    }
    case WINDOW_MANIPULATE: {
        s32 down;

        if (battleWindowStates[WINDOW_MANIPULATE] != WINDOW_RUNNING) {
            return;
        }
        menu_hand_x = battleWindows[WINDOW_MANIPULATE].x - 18;
        down = battleMenuCursors[0][CURSOR_MANIPULATE].row * 16 + 8;
        menu_hand_y = battleWindows[WINDOW_MANIPULATE].y + down;
        break;
    }
    case WINDOW_ARENA: {
        s32 across;

        if (battleWindowStates[WINDOW_ARENA] != WINDOW_RUNNING || arenaStep) {
            return;
        }
        across = battleMenuCursors[0][CURSOR_ARENA].column * 72 + 20;
        menu_hand_x = battleWindows[WINDOW_ARENA].x + across;
        menu_hand_y = battleWindows[WINDOW_ARENA].y + 31;
        break;
    }
    case WINDOW_WORRY: {
        s32 across;

        if (battleWindowStates[WINDOW_WORRY] != WINDOW_RUNNING) {
            return;
        }
        across = battleMenuCursors[0][CURSOR_WORRY].column * WORRY_ANSWER_WIDTH + WORRY_HAND_X;
#ifdef JAPAN
        menu_hand_x = battleWindows[WINDOW_WORRY].x + across;
        menu_hand_y = battleWindows[WINDOW_WORRY].y + 31;
#else
        menu_hand_y = battleWindows[WINDOW_WORRY].y + 31;
        menu_hand_x = battleWindows[WINDOW_WORRY].x + across;
#endif
        break;
    }
    case WINDOW_PARTY:
    default:
        return;
    }
    if (heldButtons & BUTTON_SQUARE) {
        return;
    }
    setSprt(next_packet.sprite);
    SetSemiTrans(next_packet.sprite, 1);
    SetShadeTex(next_packet.sprite, 1);
    SET_XY(next_packet.sprite, menu_hand_x, menu_hand_y);
    SET_UV(next_packet.sprite, 224, 8);
    next_packet.sprite->clut = GetClut(256, HAND_COLOURS);
    SET_SIZE(next_packet.sprite, 24, 16);
    AddPrim(&places[FRONT], next_packet.any);
    next_packet.sprite++;
    USE_MENU_AREA();
}
