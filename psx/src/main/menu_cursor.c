/* @build old late G8 */
/* The cursor of all menus: a place in a window that may be smaller than its list. */
#include "menu_records.h"

#define AT_REST 0
#define SCROLLS_UP 1
#define SCROLLS_DOWN 2
#define LAST_STEP -4

/* What happens at the end of a row or column. */
#define STOPS 0
#define GOES_ROUND 1
#define GOES_ON 2

/* This belongs to this file, so it is not reached through $gp. */
u16 menu_pad_repeated;

extern void SoundPlayForCursor(u16 sound);

/*
 * @routine main 80026448 MenuCursorInit
 * WHAT IT DOES: Fills the record of a menu cursor.
 * HOW: Writes the values one after the other.
 * Entry: the cursor and its values. Exit: nothing.
 */
void MenuCursorInit(MenuCursor *cursor, s32 column, s32 row, s32 visibleColumns, s32 visibleRows, s32 firstColumn,
                   s32 firstRow, s32 totalColumns, s32 totalRows, s32 columnStep, s32 rowStep, s32 columnWrap,
                   s32 rowWrap, s16 scrollState)
{
    cursor->column = column;
    cursor->row = row;
    cursor->visibleColumns = visibleColumns;
    cursor->visibleRows = visibleRows;
    cursor->firstColumn = firstColumn;
    cursor->firstRow = firstRow;
    cursor->totalColumns = totalColumns;
    cursor->totalRows = totalRows;
    cursor->columnStep = columnStep;
    cursor->rowStep = rowStep;
    cursor->columnWrap = columnWrap;
    cursor->rowWrap = rowWrap;
    cursor->scrollState = scrollState;
}

/*
 * @routine main 800264A8 MenuCursorMove
 * WHAT IT DOES: Moves a menu cursor by the buttons and scrolls its list.
 * HOW: At the end of the window the cursor stops, goes round, or goes on in the next row, as its record
 * says, and the list scrolls by one row in a few pictures. L1 and R1 turn a whole window. While the list
 * scrolls the buttons do nothing.
 * Entry: the cursor. Exit: nothing.
 */
void MenuCursorMove(MenuCursor *cursor)
{
    if (!cursor->scrollState) {
        if (menu_pad_repeated & BUTTON_UP) {
            cursor->row--;
            switch (cursor->rowWrap) {
            case STOPS:
                if (cursor->row < 0) {
                    cursor->row = 0;
                    if (cursor->firstRow > 0) {
                        cursor->firstRow--;
                        cursor->rowStep = -3;
                        cursor->scrollState = SCROLLS_UP;
                        SoundPlayForCursor(SOUND_CURSOR);
                    }
                } else {
                    SoundPlayForCursor(SOUND_CURSOR);
                }
                break;
            case GOES_ROUND:
            case GOES_ON:
                if (cursor->row < 0) {
                    cursor->row = cursor->visibleRows - 1;
                }
                SoundPlayForCursor(SOUND_CURSOR);
                break;
            }
        } else if (menu_pad_repeated & BUTTON_DOWN) {
            cursor->row++;
            switch (cursor->rowWrap) {
            case STOPS:
                if (cursor->row >= cursor->visibleRows) {
                    cursor->row = cursor->visibleRows - 1;
                    if (cursor->firstRow < cursor->totalRows - cursor->visibleRows) {
                        cursor->rowStep = -1;
                        cursor->scrollState = SCROLLS_DOWN;
                        SoundPlayForCursor(SOUND_CURSOR);
                    }
                } else {
                    SoundPlayForCursor(SOUND_CURSOR);
                }
                break;
            case GOES_ROUND:
            case GOES_ON:
                if (cursor->row >= cursor->visibleRows) {
                    cursor->row = 0;
                }
                SoundPlayForCursor(SOUND_CURSOR);
                break;
            }
        } else if (menu_pad_repeated & BUTTON_LEFT) {
            switch (cursor->columnWrap) {
            case STOPS:
                cursor->column--;
                if (cursor->column < 0) {
                    cursor->column = 0;
                } else {
                    SoundPlayForCursor(SOUND_CURSOR);
                }
                break;
            case GOES_ROUND:
                cursor->column--;
                if (cursor->column < 0) {
                    cursor->column = cursor->visibleColumns - 1;
                }
                SoundPlayForCursor(SOUND_CURSOR);
                break;
            case GOES_ON:
                if (cursor->column || cursor->row || cursor->firstRow) {
                    cursor->column--;
                    if (cursor->column < 0) {
                        cursor->column = cursor->visibleColumns - 1;
                        cursor->row--;
                        if (cursor->row < 0) {
                            cursor->row = 0;
                            if (cursor->firstRow > 0) {
                                cursor->firstRow--;
                                cursor->rowStep = -3;
                                cursor->scrollState = SCROLLS_UP;
                            }
                        }
                    }
                    SoundPlayForCursor(SOUND_CURSOR);
                }
                break;
            }
        } else if (menu_pad_repeated & BUTTON_RIGHT) {
            switch (cursor->columnWrap) {
            case STOPS:
                cursor->column++;
                if (cursor->column >= cursor->visibleColumns) {
                    cursor->column = cursor->visibleColumns - 1;
                } else {
                    SoundPlayForCursor(SOUND_CURSOR);
                }
                break;
            case GOES_ROUND:
                cursor->column++;
                if (cursor->column >= cursor->visibleColumns) {
                    cursor->column = 0;
                }
                SoundPlayForCursor(SOUND_CURSOR);
                break;
            case GOES_ON:
                if (cursor->column != cursor->visibleColumns - 1 || cursor->row != cursor->visibleRows - 1
                    || cursor->firstRow != cursor->totalRows - cursor->visibleRows) {
                    cursor->column++;
                    if (cursor->column >= cursor->visibleColumns) {
                        cursor->column = 0;
                        if (cursor->row >= cursor->visibleColumns) {
                            cursor->column = 0;
                        }
                        cursor->row++;
                        if (cursor->row >= cursor->visibleRows) {
                            cursor->row = cursor->visibleRows - 1;
                            if (cursor->firstRow < cursor->totalRows - cursor->visibleRows) {
                                cursor->rowStep = -1;
                                cursor->scrollState = SCROLLS_DOWN;
                            }
                        }
                    }
                    SoundPlayForCursor(SOUND_CURSOR);
                }
                break;
            }
        } else if (menu_pad_repeated & BUTTON_R1) {
            cursor->firstRow += cursor->visibleRows;
            if (cursor->firstRow > cursor->totalRows - cursor->visibleRows) {
                cursor->firstRow = cursor->totalRows - cursor->visibleRows;
            } else {
                SoundPlayForCursor(SOUND_CURSOR);
            }
        } else if (menu_pad_repeated & BUTTON_L1) {
            cursor->firstRow -= cursor->visibleRows;
            if (cursor->firstRow < 0) {
                cursor->firstRow = 0;
            } else {
                SoundPlayForCursor(SOUND_CURSOR);
            }
        }
    } else {
        switch (cursor->scrollState) {
        case SCROLLS_UP:
            cursor->rowStep++;
            if (!cursor->rowStep) {
                cursor->scrollState = AT_REST;
                cursor->rowStep = 0;
            }
            break;
        case SCROLLS_DOWN:
            cursor->rowStep--;
            if (cursor->rowStep == LAST_STEP) {
                cursor->firstRow++;
                cursor->scrollState = AT_REST;
                cursor->rowStep = 0;
            }
            break;
        }
    }
}
