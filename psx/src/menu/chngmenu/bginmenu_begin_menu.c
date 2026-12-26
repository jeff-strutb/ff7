/* The same code as menu/bginmenu/begin_menu.c, with the addresses of chngmenu (tools/clone.py). */
#include "ff7.h"
typedef struct {
    /* 0x00 */ s16 firstColumn;
    /* 0x02 */ s16 firstRow;            /* of the list, the first row that is seen */
    /* 0x04 */ s16 totalColumns;
    /* 0x06 */ s16 totalRows;
    /* 0x08 */ s16 scrollState;         /* 0 at rest, 1 the list goes up, 2 it goes down */
    /* 0x0A */ s8 column;
    /* 0x0B */ s8 row;                  /* among those that are seen */
    /* 0x0C */ s8 visibleColumns;
    /* 0x0D */ s8 visibleRows;
    /* 0x0E */ s8 columnStep;
    /* 0x0F */ s8 rowStep;              /* how far the list is on its way to the next row */
    /* 0x10 */ s8 columnWrap;           /* 0 stops at the end, 1 goes round, 2 goes on in the next row */
    /* 0x11 */ s8 rowWrap;
} MenuCursor;
extern void MenuCursorInit(MenuCursor *cursor, s32 column, s32 row, s32 visibleColumns, s32 visibleRows,
                          s32 firstColumn, s32 firstRow, s32 totalColumns, s32 totalRows, s32 columnStep,
                          s32 rowStep, s32 columnWrap, s32 rowWrap, s32 scrollState);
extern s32 begin_menu_step;
extern MenuCursor begin_menu_cursors[];
#define BUTTON_CROSS 0x40
#define COLOUR_WHITE 7
extern u16 menu_pad_repeated;
extern s32 menu_picture;
extern void DrawMenuWindowLow(RECT *window);
extern void DrawWindowHand(s32 x, s32 y);
extern void SetMenuScreen(s32 screen);
extern void StartMenuTransition(s32 way, s32 screen);
extern void DrawMenuTitleLow(s32 picture);
extern void MenuCursorMove(MenuCursor *cursor);
extern void DrawMenuTextLow(s32 x, s32 y, u8 *text, s32 colour);
extern RECT begin_menu_windows[];
extern u8 begin_menu_text[];

/*
 * @routine chngmenu 801D0000 OpenChangeScreen
 * WHAT IT DOES: Opens the empty menu.
 * HOW: It sets two cursors, of three rows and of nine with three seen, and the step to 0.
 * Entry: nothing. Exit: nothing.
 */
void OpenChangeScreen(void)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */

    MenuCursorInit(&begin_menu_cursors[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    MenuCursorInit(&begin_menu_cursors[1], 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, 0, 0, 0);
    begin_menu_step = 0;
}

/*
 * @routine chngmenu 801D00C4 RunChangeScreen
 * WHAT IT DOES: One picture of the empty menu.
 * HOW: The hand, a text whose codes make no word, two windows. Cross goes back to the main menu.
 * Entry: nothing. Exit: nothing.
 */
void RunChangeScreen(void)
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
