#include "game.h"

/* WHAT IT DOES: Fills the record of a menu cursor.
 * HOW: Stores the fourteen values.
 * Entry: the cursor, then its fields in their order.
 * Exit: nothing. */
/* @implements 0x006EAEF0 ff7 InitMenuCursor */
void InitMenuCursor(MenuCursor *cursor, int columnArg, int rowArg, int visibleColumnsArg, int visibleRowsArg, int firstColumnArg, int firstRowArg, int totalColumnsArg, int totalRowsArg, int columnStepArg, int rowStepArg, int columnWrapArg, int rowWrapArg, int scrollStateArg, int turnsPages)
{
    cursor->column = columnArg;
    cursor->row = rowArg;
    cursor->visibleColumns = visibleColumnsArg;
    cursor->visibleRows = visibleRowsArg;
    cursor->firstColumn = firstColumnArg;
    cursor->firstRow = firstRowArg;
    cursor->totalColumns = totalColumnsArg;
    cursor->totalRows = totalRowsArg;
    cursor->columnStep = columnStepArg;
    cursor->rowStep = rowStepArg;
    cursor->columnWrap = columnWrapArg;
    cursor->rowWrap = rowWrapArg;
    cursor->scrollState = scrollStateArg;
    cursor->turnsPages = turnsPages;
}

/* WHAT IT DOES: Moves a menu cursor by the buttons and scrolls its list.
 * HOW: While the list scrolls no button is read: a step takes four frames, and the first row
 *      changes at the start for up and at the end for down. Up and down come before left and
 *      right, and those before the buttons that turn a page. What happens at an end depends on
 *      the two settings of the cursor. A page that would go past the end stops there without a
 *      sound. Each move plays a sound.
 * Entry: the cursor.
 * Exit: nothing; the cursor is changed. */
/* @implements 0x006EAF72 ff7 MoveMenuCursor */
void MoveMenuCursor(MenuCursor *cursor)
{
    if (!cursor->scrollState) {
        if (IsMenuInputRepeated(0x1000, 1)) {
            cursor->row--;
            switch (cursor->rowWrap) {
            case 0:
                if (cursor->row < 0) {
                    cursor->row = 0;
                    if (cursor->firstRow > 0) {
                        cursor->firstRow--;
                        cursor->rowStep = -3;
                        cursor->scrollState = 1;
                        PlaySoundEffect(1);
                    }
                } else {
                    PlaySoundEffect(1);
                }
                break;
            case 1:
                if (cursor->row < 0) {
                    cursor->row = cursor->visibleRows - 1;
                }
                PlaySoundEffect(1);
            }
        } else {
            if (IsMenuInputRepeated(0x4000, 2)) {
                cursor->row++;
                switch (cursor->rowWrap) {
                case 0:
                    if (cursor->row >= cursor->visibleRows) {
                        cursor->row = cursor->visibleRows - 1;
                        if (cursor->firstRow < cursor->totalRows - cursor->visibleRows) {
                            cursor->rowStep = -1;
                            cursor->scrollState = 2;
                            PlaySoundEffect(1);
                        }
                    } else {
                        PlaySoundEffect(1);
                    }
                    break;
                case 1:
                    if (cursor->row >= cursor->visibleRows) {
                        cursor->row = 0;
                    }
                    PlaySoundEffect(1);
                }
            } else {
                if (IsMenuInputRepeated(0x8000, 8)) {
                    switch (cursor->columnWrap) {
                    case 0:
                        cursor->column--;
                        if (cursor->column < 0) {
                            cursor->column = 0;
                        } else {
                            PlaySoundEffect(1);
                        }
                        break;
                    case 1:
                        cursor->column--;
                        if (cursor->column < 0) {
                            cursor->column = cursor->visibleColumns - 1;
                        }
                        PlaySoundEffect(1);
                        break;
                    case 2:
                        if (!cursor->column && (!cursor->row && !cursor->firstRow)) {
                        } else {
                            cursor->column--;
                            if (cursor->column < 0) {
                                cursor->column = cursor->visibleColumns - 1;
                                cursor->row--;
                                if (cursor->row < 0) {
                                    cursor->row = 0;
                                    if (cursor->firstRow > 0) {
                                        cursor->firstRow--;
                                        cursor->rowStep = -3;
                                        cursor->scrollState = 1;
                                    }
                                }
                            }
                            PlaySoundEffect(1);
                        }
                    }
                } else {
                    if (IsMenuInputRepeated(0x2000, 4)) {
                        switch (cursor->columnWrap) {
                        case 0:
                            cursor->column++;
                            if (cursor->column >= cursor->visibleColumns) {
                                cursor->column = cursor->visibleColumns - 1;
                            } else {
                                PlaySoundEffect(1);
                            }
                            break;
                        case 1:
                            cursor->column++;
                            if (cursor->column >= cursor->visibleColumns) {
                                cursor->column = 0;
                            }
                            PlaySoundEffect(1);
                            break;
                        case 2:
                            if (cursor->column == cursor->visibleColumns - 1 && (cursor->row == cursor->visibleRows - 1 && cursor->firstRow == cursor->totalRows - cursor->visibleRows)) {
                            } else {
                                cursor->column++;
                                if (cursor->column >= cursor->visibleColumns) {
                                    cursor->column = 0;
                                    if (cursor->row >= cursor->visibleRows) {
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
                                PlaySoundEffect(1);
                            }
                        }
                    } else if (cursor->turnsPages) {
                        if (IsMenuButtonRepeated(8)) {
                            cursor->firstRow += cursor->visibleRows;
                            if (cursor->firstRow > cursor->totalRows - cursor->visibleRows) {
                                cursor->firstRow = cursor->totalRows - cursor->visibleRows;
                            } else {
                                PlaySoundEffect(1);
                            }
                        } else {
                            if (IsMenuButtonRepeated(4)) {
                                cursor->firstRow -= cursor->visibleRows;
                                if (cursor->firstRow < 0) {
                                    cursor->firstRow = 0;
                                } else {
                                    PlaySoundEffect(1);
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        switch (cursor->scrollState) {
        case 1:
            cursor->rowStep++;
            if (!cursor->rowStep) {
                cursor->scrollState = 0;
                cursor->rowStep = 0;
            }
            break;
        case 2:
            cursor->rowStep--;
            if (cursor->rowStep == -4) {
                cursor->firstRow++;
                cursor->scrollState = 0;
                cursor->rowStep = 0;
            }
        }
    }
}

/* WHAT IT DOES: Tells whether a button or a direction of the mouse is held.
 * HOW: Asks the buttons and the bits of the mouse.
 * Entry: buttons, bits of the mouse.
 * Exit: not 0 when one of them is. */
/* @implements 0x006EB4D7 ff7 IsMenuInputHeld */
int IsMenuInputHeld(int buttons, int mouseMask)
{
    int isHeld;
    int oneMouseBits;

    oneMouseBits = GetMouseActions();
    isHeld = AreButtonsHeld(buttons) || oneMouseBits & mouseMask;
    return isHeld;
}

/* WHAT IT DOES: Tells whether a button was just pressed or a direction of the mouse is held.
 * HOW: Asks the buttons and the bits of the mouse.
 * Entry: buttons, bits of the mouse.
 * Exit: not 0 when one of them is. */
/* @implements 0x006EB51C ff7 IsMenuInputPressed */
int IsMenuInputPressed(int buttons, int mouseMask)
{
    int isPressed;
    int thisMouseBits;

    thisMouseBits = GetMouseActions();
    isPressed = AreButtonsPressed(buttons) || thisMouseBits & mouseMask;
    return isPressed;
}

/* WHAT IT DOES: Tells whether a button was just pressed.
 * HOW: Only passes the call on.
 * Entry: buttons.
 * Exit: not 0 when one of them was. */
/* @implements 0x006EB561 ff7 IsMenuButtonPressed */
int IsMenuButtonPressed(int buttons)
{
    return AreButtonsPressed(buttons);
}

/* WHAT IT DOES: Tells whether a button or a direction of the mouse counts now, with repeats
 *      while held.
 * HOW: Asks the buttons and the repeating bits of the mouse.
 * Entry: buttons, bits of the mouse.
 * Exit: not 0 when one of them counts. */
/* @implements 0x006EB572 ff7 IsMenuInputRepeated */
int IsMenuInputRepeated(int buttons, int mouseMask)
{
    int mouseBits;

    mouseBits = GetRepeatingMouseMoves();
    return AreButtonsRepeating(buttons) || mouseBits & mouseMask;
}

/* WHAT IT DOES: Tells whether a button counts now, with repeats while it is held.
 * HOW: Only passes the call on.
 * Entry: buttons.
 * Exit: not 0 when one of them counts. */
/* @implements 0x006EB5B1 ff7 IsMenuButtonRepeated */
int IsMenuButtonRepeated(int buttons)
{
    return AreButtonsRepeating(buttons);
}

/* WHAT IT DOES: Tells whether a button or a direction of the mouse counts now, with or without
 *      repeats.
 * HOW: The last value chooses between new presses and repeats.
 * Entry: buttons, bits of the mouse, not 0 for repeats.
 * Exit: not 0 when one of them counts. */
/* @implements 0x006EB5C2 ff7 IsMenuInputActive */
int IsMenuInputActive(int buttons, int mouseMask, int repeats)
{
    int isActive;
    int thisMouseBits;

    if (!repeats) {
        thisMouseBits = GetMouseActions();
        isActive = AreButtonsPressed(buttons) || thisMouseBits & mouseMask;
    } else {
        thisMouseBits = GetRepeatingMouseMoves();
        isActive = AreButtonsRepeating(buttons) || thisMouseBits & mouseMask;
    }
    return isActive;
}
