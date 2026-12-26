/* The cursor in the list of saved games. */
#include "save_menu.h"

#define ROW_STEPS 8                     /* pictures the list needs to go on by one row */

/*
 * @routine savemenu 801D2DA8 MoveSaveListCursor
 * WHAT IT DOES: Moves the cursor of the list by the buttons.
 * HOW: Up, down, left and right go one place on, L1 and R1 a whole window. At the window's edge the list
 *      goes on by one row, in eight steps. While it does, the buttons are not looked at.
 * Entry: the cursor. Exit: the cursor.
 */
void MoveSaveListCursor(MenuCursor *cursor)
{
    if (cursor->scrollState == 0) {
        if (menu_pad_repeated & BUTTON_UP) {
            cursor->row--;
            switch (cursor->rowWrap) {
            case 0:
                if (cursor->row < 0) {
                    cursor->row = 0;
                    if (cursor->firstRow > 0) {
                        cursor->firstRow--;
                        cursor->rowStep = 1 - ROW_STEPS;
                        cursor->scrollState = 1;
                        PlayLoadMenuSound(SOUND_CURSOR);
                    }
                } else {
                    PlayLoadMenuSound(SOUND_CURSOR);
                }
                break;
            case 1:
            case 2:
                if (cursor->row < 0) {
                    cursor->row = cursor->visibleRows - 1;
                }
                PlayLoadMenuSound(SOUND_CURSOR);
                break;
            }
        } else if (menu_pad_repeated & BUTTON_DOWN) {
            cursor->row++;
            switch (cursor->rowWrap) {
            case 0:
                if (cursor->row >= cursor->visibleRows) {
                    cursor->row = cursor->visibleRows - 1;
                    if (cursor->firstRow < cursor->totalRows - cursor->visibleRows) {
                        cursor->rowStep = -1;
                        cursor->scrollState = 2;
                        PlayLoadMenuSound(SOUND_CURSOR);
                    }
                } else {
                    PlayLoadMenuSound(SOUND_CURSOR);
                }
                break;
            case 1:
            case 2:
                if (cursor->row >= cursor->visibleRows) {
                    cursor->row = 0;
                }
                PlayLoadMenuSound(SOUND_CURSOR);
                break;
            }
        } else if (menu_pad_repeated & BUTTON_LEFT) {
            switch (cursor->columnWrap) {
            case 0:
                cursor->column--;
                if (cursor->column < 0) {
                    cursor->column = 0;
                } else {
                    PlayLoadMenuSound(SOUND_CURSOR);
                }
                break;
            case 1:
                cursor->column--;
                if (cursor->column < 0) {
                    cursor->column = cursor->visibleColumns - 1;
                }
                PlayLoadMenuSound(SOUND_CURSOR);
                break;
            case 2:
                if (cursor->column != 0 || cursor->row != 0 || cursor->firstRow != 0) {
                    cursor->column--;
                    if (cursor->column < 0) {
                        cursor->column = cursor->visibleColumns - 1;
                        cursor->row--;
                        if (cursor->row < 0) {
                            cursor->row = 0;
                            if (cursor->firstRow > 0) {
                                cursor->firstRow--;
                                cursor->rowStep = 1 - ROW_STEPS;
                                cursor->scrollState = 1;
                            }
                        }
                    }
                    PlayLoadMenuSound(SOUND_CURSOR);
                }
                break;
            }
        } else if (menu_pad_repeated & BUTTON_RIGHT) {
            switch (cursor->columnWrap) {
            case 0:
                cursor->column++;
                if (cursor->column >= cursor->visibleColumns) {
                    cursor->column = cursor->visibleColumns - 1;
                } else {
                    PlayLoadMenuSound(SOUND_CURSOR);
                }
                break;
            case 1:
                cursor->column++;
                if (cursor->column >= cursor->visibleColumns) {
                    cursor->column = 0;
                }
                PlayLoadMenuSound(SOUND_CURSOR);
                break;
            case 2:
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
                                cursor->scrollState = 2;
                            }
                        }
                    }
                    PlayLoadMenuSound(SOUND_CURSOR);
                }
                break;
            }
        } else if (menu_pad_repeated & BUTTON_R1) {
            cursor->firstRow += cursor->visibleRows;
            if (cursor->firstRow > cursor->totalRows - cursor->visibleRows) {
                cursor->firstRow = cursor->totalRows - cursor->visibleRows;
            } else {
                PlayLoadMenuSound(SOUND_CURSOR);
            }
        } else if (menu_pad_repeated & BUTTON_L1) {
            cursor->firstRow -= cursor->visibleRows;
            if (cursor->firstRow < 0) {
                cursor->firstRow = 0;
            } else {
                PlayLoadMenuSound(SOUND_CURSOR);
            }
        }
    } else {
        switch (cursor->scrollState) {
        case 1:
            cursor->rowStep++;
            if (cursor->rowStep == 0) {
                cursor->scrollState = 0;
                cursor->rowStep = 0;
            }
            break;
        case 2:
            cursor->rowStep--;
            if (cursor->rowStep == -ROW_STEPS) {
                cursor->firstRow++;
                cursor->scrollState = 0;
                cursor->rowStep = 0;
            }
            break;
        }
    }
}
