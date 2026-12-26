#include "game.h"

/* WHAT IT DOES: Sorts the party's items in the way chosen in the item menu.
 * HOW: 1 what can be used in the field first, 2 what can be used in battle, 3 what can be
 *      thrown, 4 by kind, 5 by name, 6 the largest number first, 7 the smallest number first.
 *      0, sorting by hand, does nothing here. Each way has its own function that compares two
 *      entries.
 * Entry: the way to sort, 0 to 7.
 * Exit: nothing. */
/* @implements 0x0070A800 ff7 SortItemStock */
void SortItemStock(int order)
{
    switch (order) {
    case 0:
        break;
    case 1:
        QuickSortItems((int)&itemStock[0], 320, (int)CompareItemsByFieldUse, (int)SwapItemEntries);
        break;
    case 2:
        QuickSortItems((int)&itemStock[0], 320, (int)CompareItemsByBattleUse, (int)SwapItemEntries);
        break;
    case 3:
        QuickSortItems((int)&itemStock[0], 320, (int)CompareItemsByThrowing, (int)SwapItemEntries);
        break;
    case 4:
        QuickSortItems((int)&itemStock[0], 320, (int)CompareItemsByType, (int)SwapItemEntries);
        break;
    case 5:
        QuickSortItems((int)&itemStock[0], 320, (int)CompareItemsByName, (int)SwapItemEntries);
        break;
    case 6:
        QuickSortItems((int)&itemStock[0], 320, (int)CompareItemsByMost, (int)SwapItemEntries);
        break;
    case 7:
        QuickSortItems((int)&itemStock[0], 320, (int)CompareItemsByLeast, (int)SwapItemEntries);
    }
}

/* WHAT IT DOES: Sorts the list of items, with the order and the exchange given as functions.
 * HOW: A quicksort without recursion: the first entry of a part divides it, two arrays of 64
 *      hold the parts still to do, and the larger part is put there first. The exchange inside
 *      a part moves both ends on after it has taken their values.
 * Entry: the list, its length, function that compares two entries by index, function that
 *        exchanges two.
 * Exit: 1 when sorted, 0 when 64 parts or more are waiting. */
/* @implements 0x0070A91D ff7 QuickSortItems */
s16 QuickSortItems(int list, u32 count, int compare, int exchange)
{
    int starts[64];
    u32 right;
    u32 ownLower;
    u32 divider;
    u32 partCount;
    int partEnds[64];

    if (count < 2) {
        return 1;
    }
    partCount = 1;
    starts[0] = 0;
    partEnds[0] = count - 1;
    while (partCount--) {
        divider = starts[partCount];
        ownLower = divider + 1;
        right = partEnds[partCount];
        count = right;
        while (ownLower < right) {
            while (ownLower < right && ((s16 (*)(s16, s16, int))compare)(ownLower, divider, (int)&list) < 1) {
                ownLower++;
            }
            while (ownLower <= right && ((s16 (*)(s16, s16, int))compare)(divider, right, (int)&list) < 1) {
                right--;
            }
            if (ownLower < right) {
                ((int (*)(s16, s16, int))exchange)(ownLower++, right--, (int)&list);
            }
        }
        if (((s16 (*)(s16, s16, int))compare)(divider, right, (int)&list) > 0) {
            ((int (*)(s16, s16, int))exchange)(divider, right, (int)&list);
        }
        if (right > divider) {
            right--;
        }
        if (right > divider && (count > ownLower && right - divider < count - ownLower)) {
            SwapItemSortBounds((int *)&right, (int *)&count);
            SwapItemSortBounds((int *)&divider, (int *)&ownLower);
        }
        if (right > divider) {
            starts[partCount] = divider;
            partEnds[partCount] = right;
            partCount++;
        }
        if (count > ownLower) {
            starts[partCount] = ownLower;
            partEnds[partCount] = count;
            partCount++;
        }
        if (partCount >= 64) {
            return 0;
        }
    }
    return 1;
}

/* WHAT IT DOES: Exchanges two places of the item list, for the sort.
 * HOW: The sort calls it when the first part is the smaller one, so that the larger part is put
 *      away first.
 * Entry: addresses of the two numbers.
 * Exit: nothing. */
/* @implements 0x0070ABF9 ff7 SwapItemSortBounds */
void SwapItemSortBounds(int *first, int *second)
{
    int kept;

    kept = *first;
    *first = *second;
    *second = kept;
}

/* WHAT IT DOES: Compares two entries of the item list by the number of the item, for the sort.
 *      The numbers put items, weapons, armour and accessories one after the other.
 * HOW: The item is in the lower nine bits. An empty entry (0xFFFF) becomes 511 that way and
 *      goes to the end.
 * Entry: two indexes, address of the list pointer.
 * Exit: sign of the first number less the second, left in the return register by
 *        GetItemOrderSign. */
/* @implements 0x0070AC1B ff7 CompareItemsByType */
void CompareItemsByType(s16 first, s16 second, int *list)
{
    u16 secondItem;
    u16 itemA;

    itemA = *(u16 *)((char *)*list + first * 2) & 0x1ff;
    secondItem = *(u16 *)((char *)*list + second * 2) & 0x1ff;
    GetItemOrderSign(itemA - secondItem);
}

/* WHAT IT DOES: Gives the sign of a number, for the functions that compare two entries of the
 *      item list.
 * HOW: Those functions return nothing themselves; the sort finds this result in the return
 *      register.
 * Entry: difference.
 * Exit: -1, 0 or 1. */
/* @implements 0x0070AC73 ff7 GetItemOrderSign */
int GetItemOrderSign(int difference)
{
    if (difference) {
        return difference < 0 ? -1 : 1;
    }
    return 0;
}

/* WHAT IT DOES: Compares two entries of the item list by how many there are, the larger number
 *      first, for the sort.
 * HOW: The number is in the upper seven bits. An empty entry (0xFFFF) counts as 0.
 * Entry: two indexes, address of the list pointer.
 * Exit: sign of the second number less the first, left in the return register by
 *        GetItemOrderSign. */
/* @implements 0x0070AC91 ff7 CompareItemsByMost */
void CompareItemsByMost(s16 first, s16 second, int *list)
{
    s16 value_b;
    s16 value_a;

    if (*(u16 *)((char *)*list + first * 2) == 0xffff) {
        value_a = 0;
    } else {
        value_a = *(u16 *)((char *)*list + first * 2) >> 9;
    }
    if (*(u16 *)((char *)*list + second * 2) == 0xffff) {
        value_b = 0;
    } else {
        value_b = *(u16 *)((char *)*list + second * 2) >> 9;
    }
    GetItemOrderSign(value_b - value_a);
}

/* WHAT IT DOES: Compares two entries of the item list by how many there are, the smaller number
 *      first, for the sort.
 * HOW: The number is in the upper seven bits. An empty entry (0xFFFF) counts as 20000 and goes
 *      to the end.
 * Entry: two indexes, address of the list pointer.
 * Exit: sign of the first number less the second, left in the return register by
 *        GetItemOrderSign. */
/* @implements 0x0070AD18 ff7 CompareItemsByLeast */
void CompareItemsByLeast(s16 first, s16 second, int *list)
{
    u16 value_b;
    u16 value_a;

    if (*(u16 *)((char *)*list + first * 2) == 0xffff) {
        value_a = 0x4e20;
    } else {
        value_a = *(u16 *)((char *)*list + first * 2) >> 9;
    }
    if (*(u16 *)((char *)*list + second * 2) == 0xffff) {
        value_b = 0x4e20;
    } else {
        value_b = *(u16 *)((char *)*list + second * 2) >> 9;
    }
    GetItemOrderSign(value_a - value_b);
}

/* WHAT IT DOES: Compares two entries of the item list by their place in the table
 *      itemNameOrder, for the sort.
 * HOW: The item is in the lower nine bits. An empty entry (0xFFFF) counts as 20000 and goes to
 *      the end.
 * Entry: two indexes, address of the list pointer.
 * Exit: sign of the first place less the second, left in the return register by
 *        GetItemOrderSign. */
/* @implements 0x0070ADA8 ff7 CompareItemsByName */
void CompareItemsByName(s16 first, s16 second, int *list)
{
    u16 value_b;
    u16 value_a;

    if (*(u16 *)((char *)*list + first * 2) == 0xffff) {
        value_a = 0x4e20;
    } else {
        value_a = itemNameOrder[*(u16 *)((char *)*list + first * 2) & 0x1ff];
    }
    if (*(u16 *)((char *)*list + second * 2) == 0xffff) {
        value_b = 0x4e20;
    } else {
        value_b = itemNameOrder[*(u16 *)((char *)*list + second * 2) & 0x1ff];
    }
    GetItemOrderSign(value_a - value_b);
}

/* WHAT IT DOES: Compares two entries of the item list by whether the item can be used in the
 *      menu, for the sort.
 * HOW: This is bit 4 of the flags GetItemRestrictions gives for an item. An item with the bit
 *      clear is 2, one with it set is 1, an empty entry (0xFFFF) 0; the larger goes first.
 * Entry: two indexes, address of the list pointer.
 * Exit: sign of the second value less the first, left in the return register by
 *        GetItemOrderSign. */
/* @implements 0x0070AE4D ff7 CompareItemsByFieldUse */
void CompareItemsByFieldUse(s16 first, s16 second, int *list)
{
    s16 value_b;
    s16 value_a;

    if (*(u16 *)((char *)*list + first * 2) == 0xffff) {
        value_a = 0;
    } else {
        value_a = GetItemRestrictions(*(u16 *)((char *)*list + first * 2) & 0x1ff) & 4 ? 1 : 2;
    }
    if (*(u16 *)((char *)*list + second * 2) == 0xffff) {
        value_b = 0;
    } else {
        value_b = GetItemRestrictions(*(u16 *)((char *)*list + second * 2) & 0x1ff) & 4 ? 1 : 2;
    }
    GetItemOrderSign(value_b - value_a);
}

/* WHAT IT DOES: Compares two entries of the item list by whether the item can be used in
 *      battle, for the sort.
 * HOW: This is bit 2 of the flags GetItemRestrictions gives for an item. An item with the bit
 *      clear is 2, one with it set is 1, an empty entry (0xFFFF) 0; the larger goes first.
 * Entry: two indexes, address of the list pointer.
 * Exit: sign of the second value less the first, left in the return register by
 *        GetItemOrderSign. */
/* @implements 0x0070AEFF ff7 CompareItemsByBattleUse */
void CompareItemsByBattleUse(s16 first, s16 second, int *list)
{
    s16 value_b;
    s16 value_a;

    if (*(u16 *)((char *)*list + first * 2) == 0xffff) {
        value_a = 0;
    } else {
        value_a = GetItemRestrictions(*(u16 *)((char *)*list + first * 2) & 0x1ff) & 2 ? 1 : 2;
    }
    if (*(u16 *)((char *)*list + second * 2) == 0xffff) {
        value_b = 0;
    } else {
        value_b = GetItemRestrictions(*(u16 *)((char *)*list + second * 2) & 0x1ff) & 2 ? 1 : 2;
    }
    GetItemOrderSign(value_b - value_a);
}

/* WHAT IT DOES: Compares two entries of the item list by whether the item can be thrown, for
 *      the sort.
 * HOW: This is bit 8 of the flags GetItemRestrictions gives for an item. An item with the bit
 *      clear is 2, one with it set is 1, an empty entry (0xFFFF) 0; the larger goes first.
 * Entry: two indexes, address of the list pointer.
 * Exit: sign of the second value less the first, left in the return register by
 *        GetItemOrderSign. */
/* @implements 0x0070AFB1 ff7 CompareItemsByThrowing */
void CompareItemsByThrowing(s16 first, s16 second, int *list)
{
    s16 value_b;
    s16 value_a;

    if (*(u16 *)((char *)*list + first * 2) == 0xffff) {
        value_a = 0;
    } else {
        value_a = GetItemRestrictions(*(u16 *)((char *)*list + first * 2) & 0x1ff) & 8 ? 1 : 2;
    }
    if (*(u16 *)((char *)*list + second * 2) == 0xffff) {
        value_b = 0;
    } else {
        value_b = GetItemRestrictions(*(u16 *)((char *)*list + second * 2) & 0x1ff) & 8 ? 1 : 2;
    }
    GetItemOrderSign(value_b - value_a);
}

/* WHAT IT DOES: Exchanges two entries of the item list, for the sort.
 * HOW: Works out the two addresses and lets SwapItemWords do it.
 * Entry: two indexes, address of the list pointer.
 * Exit: nothing. */
/* @implements 0x0070B063 ff7 SwapItemEntries */
void SwapItemEntries(s16 first, s16 second, int *list)
{
    SwapItemWords((s16 *)(*list + first * 2), (s16 *)(*list + second * 2));
}

/* WHAT IT DOES: Exchanges two entries of the item list, given by their addresses.
 * HOW: An entry is one word: the item in the lower nine bits, the number of pieces in the upper
 *      seven.
 * Entry: addresses of the two entries.
 * Exit: nothing. */
/* @implements 0x0070B08A ff7 SwapItemWords */
void SwapItemWords(s16 *first, s16 *second)
{
    s16 kept;

    kept = *first;
    *first = *second;
    *second = kept;
}

/* WHAT IT DOES: Sets the start values of the item menu.
 * HOW: Starts in the list of items, sets up the cursors for the top row, the list and the
 *      members, collects the key items the party has, and chooses the window places for the
 *      screen size.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070B0B2 ff7 OpenItemMenu */
void OpenItemMenu(void)
{
    itemMenuState = 1;
    InitMenuCursor((MenuCursor *)&itemChoiceColumn, 0, 0, 3, 1, 0, 0, 3, 1, 0, 0, 1, 0, 0, 0);
    InitMenuCursor((MenuCursor *)&itemCursorRows[0].nextColumn, 0, 0, 1, 10, 0, 0, 1, 320, 0, 0, 0, 0, 0, 1);
    InitMenuCursor((MenuCursor *)itemTargetCursor, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    ListKeyItems();
    if (isLowResolution != 1) {
        itemRects = (MenuRects *)itemWindowRects;
    } else {
        itemRects = (MenuRects *)itemWindowRectsLow;
    }
}

/* WHAT IT DOES: Collects the key items the party has.
 * HOW: Each of the 64 key items has one bit in keyItemBits. The numbers of those that are set
 *      go to keyItemList, one after the other; the rest of the 64 places is filled with 255.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070B163 ff7 ListKeyItems */
void ListKeyItems(void)
{
    int bit;
    int count;

    bit = 0;
    for (count = bit; bit < 64; bit++) {
        if (keyItemBits[bit / 8] & 1 << (bit & 7)) {
            keyItemList[count] = bit;
            count++;
        }
    }
    for (; count < 64; count++) {
        keyItemList[count] = 255;
    }
}

/* WHAT IT DOES: Tells whether a character has learned every limit break that comes before the
 *      last one, so that the item for the last one works.
 * HOW: Goes through the ten bits a limit break can have, takes those the character has a limit
 *      for, leaves out bit 0x200, which is the last limit, and compares them with what is
 *      learned.
 * Entry: character.
 * Exit: 1 when all are learned, else 0. */
/* @implements 0x0070B1E6 ff7 KnowsAllLowerLimits */
int KnowsAllLowerLimits(int character)
{
    int place;
    int needed;

    place = 0;
    for (needed = place; place < 10; place++) {
        if (GetCharacterLimitAttack(character, place) != 127) {
            needed |= 1 << place;
        }
    }
    needed &= ~0x200;
    if (characterRecords[character].limitsLearned == needed) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Gives what may not be done with an item, with the rules of the place the party
 *      is in.
 * HOW: Starts from the flags of the item itself. Item 98, which makes a save point, is refused
 *      unless bit 2 of saveCrystalFlags is set; item 70, the tent, is refused while bit 0x200
 *      of lockedMenuItems is set.
 * Entry: item.
 * Exit: the flags; bit 4 means that the menu cannot use it. */
/* @implements 0x0070B260 ff7 GetMenuItemRestrictions */
int GetMenuItemRestrictions(int item)
{
    int restrictions;

    restrictions = GetItemRestrictions(item);
    switch (item) {
    case 98:
        if (!(saveCrystalFlags & 2)) {
            restrictions |= 4;
        }
        break;
    case 70:
        if (lockedMenuItems & 0x200) {
            restrictions |= 4;
        }
    }
    return restrictions;
}

/* WHAT IT DOES: Draws the item menu and handles its input, for one frame.
 * HOW: itemMenuState is the step: 0 the row at the top, 1 the list, 2 who gets the item, 3 the
 *      key items, 4 the ways to sort, 5 the list to be sorted by hand. The drawing stands there
 *      twice, for the 640 by 480 and the 320 by 240 screen. The input part moves the cursor of
 *      the step and uses the item: each item has its own case. Items 0 to 6 and 70 give back HP
 *      and MP, 6 and 70 to all living members (a member without HP is enough to use them up); 7
 *      brings a member back with a quarter of the HP. 13 and 14 exchange fury and sadness. 71
 *      to 76 raise one value by 1, up to 255. 87 to 94 teach the last limit break of the
 *      character they belong to, when all others are learned. 98 makes the save point and
 *      closes the menu. Item 103 is not used up; it writes start values over the records of
 *      Cait Sith and Vincent: level 1, a full limit gauge and the highest experience. The way
 *      the windows have to slide in is worked out from itemPanelSlide, but the result is not
 *      used.
 * Entry: frame counter; its bit 1 makes the cursors that wait blink.
 * Exit: nothing. */
/* @implements 0x0070B2C5 ff7 RunItemMenu */
void RunItemMenu(int frame)
{
    int stockPlace;
    int theCharacter;
    int entry;
    int shownRows;
    int i;
    int thisMarkY;
    int oneColumn;
    int quantity;
    int canHelpUsed;
    int member;
    int restrictions;
    s16 movedUsed;
    int cursorNumber;
    int ownWindowRect[2];
    GameText *itemName;
    u8 colour;

    if (isLowResolution != 1) {
        DrawMenuTitle(menuTitleNumber);
        if (itemMenuState == 2) {
            if (!itemCursorRows[0].nextColumn) {
                stockPlace = itemPanelSlide * 64 + 320;
            } else {
                stockPlace = itemPanelSlide * -64;
            }
            if (!itemPanelSlide) {
                switch (itemStock[itemCursorRows[0].nextRow + itemListFirstRow] & 0x1ff) {
                case 6:
                case 70:
                    DrawMenuHand(0, frame % 3 * 120 + 161, 0);
                    break;
                default:
                    DrawMenuHand(0, itemTargetMember * 120 + 161, 0);
                }
            }
            if (frame & 2) {
                DrawMenuHand(298, itemCursorRows[0].nextRow * 37 + 109, 0x3dcccccd);
            }
            if (itemPanelSlide) {
                itemPanelSlide--;
            }
        }
        MarkMenuPart(128);
        switch ((u32)itemMenuState) {
        case 0:
            DrawMenuHand(itemChoiceColumn * 93 + 13, 26, 0x3dcccccd);
            break;
        case 1:
            if (frame & 2) {
                DrawMenuHand(itemChoiceColumn * 93 + 13, 26, 0x3dcccccd);
            }
            DrawMenuHand(298, itemCursorRows[0].nextRow * 37 + 109, 0x3dcccccd);
            entry = itemCursorRows[0].nextRow + itemListFirstRow;
            if (itemStock[entry] != 0xffff) {
                DrawMenuText(27, 64, (char *)GetKernelText(4, itemStock[entry] & 0x1ff, 0), 7, 0x3dced917);
            }
            break;
        case 2:
            if (frame & 2) {
                DrawMenuHand(itemChoiceColumn * 93 + 13, 26, 0);
            }
            entry = itemCursorRows[0].nextRow + itemListFirstRow;
            if (itemStock[entry] != 0xffff) {
                DrawMenuText(27, 64, (char *)GetKernelText(4, itemStock[entry] & 0x1ff, 0), 7, 0x3dced917);
            }
            break;
        case 3:
            if (frame & 2) {
                DrawMenuHand(itemChoiceColumn * 93 + 13, 26, 0x3a83126f);
            }
            DrawMenuHand(keyItemColumn * 293 + 5, keyItemRow * 36 + 129, 0x3a83126f);
            entry = keyItemFirstRow * 2 + keyItemColumn + keyItemRow * 2;
            if (keyItemList[entry] != 255) {
                DrawMenuText(27, 64, (char *)GetKernelText(14, keyItemList[entry], 0), 7, 0x3dced917);
            }
            break;
        case 4:
            if (frame & 2) {
                DrawMenuHand(itemChoiceColumn * 93 + 13, 26, 0x3a83126f);
            }
            DrawMenuHand(itemRects->window3X - 30, itemRects->window3Y + itemSortRow * 26 + 17, 0x3a83126f);
            for (member = 0; member < 8; member++) {
                DrawMenuText(itemRects->window3X + 13, itemRects->window3Y + member * 26 + 13, (char *)((member + 3) * 12 + (int)itemMenuTexts), 7, 0x3c23d70a);
            }
            DrawMenuWindow((MenuRects *)((int)itemRects + 24), 0.01f);
            break;
        case 5:
            if (frame & 2) {
                DrawMenuHand(itemChoiceColumn * 93 + 13, 26, 0);
            }
            entry = itemSwapRow + itemSwapFirstRow;
            if (itemStock[entry] != 0xffff) {
                DrawMenuText(27, 64, (char *)GetKernelText(4, itemStock[entry] & 0x1ff, 0), 7, 0x3dced917);
            }
        }
        if (itemChoiceColumn != 2) {
            for (member = 0; member < 3; member++) {
                if (partyMembers[member] != 255) {
                    DrawMemberSummary(133, member * 120 + 126, member, 0x3dcccccd);
                    DrawPartyPortrait(37, member * 120 + 116, member, 0x3dcccccd);
                }
            }
            SetMenuRect((MenuRects *)ownWindowRect, 0, 96, 300, 384);
            DrawMenuWindow((MenuRects *)ownWindowRect, 0.1f);
        }
        for (i = 0; i < 3; i++) {
            DrawMenuText(i * 93 + 57, 17, (char *)(i * 12 + (int)itemMenuTexts), 7, 0x3dced917);
        }
        BeginMenuClip(0, 102, 640, 372);
        if (itemChoiceColumn != 2) {
            if (itemMenuState == 5) {
                if (itemPicked && frame & 2) {
                    thisMarkY = pickedItemPlace * 37 - itemSwapFirstRow * 37 + itemSwapRowStep * 9 + (-9);
                    if (thisMarkY > -37 && thisMarkY < 0x559) {
                        DrawMenuHand(291, thisMarkY + 113, 0);
                    }
                }
                DrawMenuHand(298, itemSwapRow * 37 + 113, 0x3c23d70a);
                cursorNumber = 5;
            } else {
                cursorNumber = 1;
            }
            itemBarVisibleRows = 10;
            itemBarTotalRows = 320;
            itemBarFirstRow = itemCursorRows[cursorNumber].firstRow;
            itemBarX = 618;
            itemBarY = 102;
            itemBarWidth = 17;
            itemBarHeight = 372;
            DrawScrollBar((ScrollBar *)&itemBarVisibleRows, 0x3dcccccd);
            shownRows = (itemCursorRows[cursorNumber].scrollState != 0) + 10;
            MarkMenuPart(9);
            for (i = 0; i < shownRows; i++) {
                stockPlace = itemCursorRows[cursorNumber].firstRow + i;
                if (itemStock[stockPlace] != 0xffff) {
                    entry = itemStock[stockPlace] & 0x1ff;
                    restrictions = GetMenuItemRestrictions(entry);
                    *(int *)&colour = restrictions & 4 ? 0 : 7;
                    itemName = GetKernelText(4, entry, 8);
                    DrawMenuText(373, i * 37 + itemCursorRows[cursorNumber].rowStep * 9 + 109, (char *)itemName, colour, 0x3dced917);
                }
            }
            for (i = 0; i < shownRows; i++) {
                stockPlace = itemCursorRows[cursorNumber].firstRow + i;
                if (itemStock[stockPlace] != 0xffff) {
                    entry = itemStock[stockPlace] & 0x1ff;
                    quantity = itemStock[stockPlace] >> 9;
                    restrictions = GetMenuItemRestrictions(entry);
                    *(int *)&colour = restrictions & 4 ? 0 : 7;
                    DrawItemIcon(343, i * 37 + itemCursorRows[cursorNumber].rowStep * 9 + 105, entry, 0, 0x3dced917);
                    DrawMenuSign(548, i * 37 + itemCursorRows[cursorNumber].rowStep * 9 + 114, 213, colour, 0x3dced917);
                    DrawNumber(550, i * 37 + itemCursorRows[cursorNumber].rowStep * 9 + 112, quantity, 3, colour, 0x3dced917);
                }
            }
        } else {
            itemBarVisibleRows = 10;
            itemBarTotalRows = 32;
            itemBarFirstRow = keyItemFirstRow;
            itemBarX = 618;
            itemBarY = 102;
            itemBarWidth = 17;
            itemBarHeight = 372;
            DrawScrollBar((ScrollBar *)&itemBarVisibleRows, 0x3dcccccd);
            for (i = 0; i < 12; i++) {
                stockPlace = keyItemFirstRow * 2 + i * 2;
                for (oneColumn = 0; oneColumn < 2; oneColumn++) {
                    entry = stockPlace + oneColumn;
                    if (keyItemList[entry] != 255) {
                        itemName = GetKernelText(14, keyItemList[entry], 8);
                        DrawMenuText(oneColumn * 293 + 53, i * 36 + keyItemRowStep * 9 + 124, (char *)itemName, 7, 0x3dced917);
                    }
                }
            }
        }
        EndMenuClip();
        DrawMenuWindow(itemRects, 0.111f);
        DrawMenuWindow((MenuRects *)((int)itemRects + 8), 0.2f);
        DrawMenuWindow((MenuRects *)((int)itemRects + 16), 0.3f);
    } else {
        DrawMenuTitleLow(menuTitleNumber);
        if (itemMenuState == 2) {
            if (!itemCursorRows[0].nextColumn) {
                stockPlace = itemPanelSlide * 32 + 160;
            } else {
                stockPlace = itemPanelSlide * -32;
            }
            if (!itemPanelSlide) {
                switch (itemStock[itemCursorRows[0].nextRow + itemListFirstRow] & 0x1ff) {
                case 6:
                case 70:
                    DrawMenuHandLow(0, frame % 3 * 60 + 81, 0);
                    break;
                default:
                    DrawMenuHandLow(0, itemTargetMember * 60 + 81, 0);
                }
            }
            if (frame & 2) {
                DrawMenuHandLow(149, itemCursorRows[0].nextRow * 19 + 55, 0x3dcccccd);
            }
            if (itemPanelSlide) {
                itemPanelSlide--;
            }
        }
        MarkMenuPart(128);
        switch ((u32)itemMenuState) {
        case 0:
            DrawMenuHandLow(itemChoiceColumn * 47 + 7, 13, 0x3dcccccd);
            break;
        case 1:
            if (frame & 2) {
                DrawMenuHandLow(itemChoiceColumn * 47 + 7, 13, 0x3dcccccd);
            }
            DrawMenuHandLow(149, itemCursorRows[0].nextRow * 19 + 55, 0x3dcccccd);
            entry = itemCursorRows[0].nextRow + itemListFirstRow;
            if (itemStock[entry] != 0xffff) {
                DrawMenuTextLow(14, 32, (char *)GetKernelText(4, itemStock[entry] & 0x1ff, 0), 7, 0x3dced917);
            }
            break;
        case 2:
            if (frame & 2) {
                DrawMenuHandLow(itemChoiceColumn * 47 + 7, 13, 0);
            }
            entry = itemCursorRows[0].nextRow + itemListFirstRow;
            if (itemStock[entry] != 0xffff) {
                DrawMenuTextLow(14, 32, (char *)GetKernelText(4, itemStock[entry] & 0x1ff, 0), 7, 0x3dced917);
            }
            break;
        case 3:
            if (frame & 2) {
                DrawMenuHandLow(itemChoiceColumn * 47 + 7, 13, 0);
            }
            DrawMenuHandLow(keyItemColumn * 146 + 3, keyItemRow * 18 + 65, 0);
            entry = keyItemFirstRow * 2 + keyItemColumn + keyItemRow * 2;
            if (keyItemList[entry] != 255) {
                DrawMenuTextLow(14, 32, (char *)GetKernelText(14, keyItemList[entry], 0), 7, 0x3dced917);
            }
            break;
        case 4:
            if (frame & 2) {
                DrawMenuHandLow(itemChoiceColumn * 47 + 7, 13, 0);
            }
            DrawMenuHandLow(itemRects->window3X - 15, itemRects->window3Y + itemSortRow * 13 + 9, 0);
            for (member = 0; member < 8; member++) {
                DrawMenuTextLow(itemRects->window3X + 7, itemRects->window3Y + member * 13 + 7, (char *)((member + 3) * 12 + (int)itemMenuTexts), 7, 0x3c23d70a);
            }
            DrawMenuWindowLow((MenuRects *)((int)itemRects + 24), 0.01f);
            break;
        case 5:
            if (frame & 2) {
                DrawMenuHandLow(itemChoiceColumn * 47 + 7, 13, 0);
            }
            entry = itemSwapRow + itemSwapFirstRow;
            if (itemStock[entry] != 0xffff) {
                DrawMenuTextLow(14, 32, (char *)GetKernelText(4, itemStock[entry] & 0x1ff, 0), 7, 0x3dced917);
            }
        }
        MarkMenuPart(8);
        if (itemChoiceColumn != 2) {
            for (member = 0; member < 3; member++) {
                if (partyMembers[member] != 255) {
                    DrawMemberSummaryLow(67, member * 60 + 63, member, 0x3dcccccd);
                    DrawPartyPortraitLow(19, member * 60 + 58, member, 0x3dcccccd);
                }
            }
            SetMenuRect((MenuRects *)ownWindowRect, 0, 48, 150, 192);
            DrawMenuWindowLow((MenuRects *)ownWindowRect, 0.1f);
        }
        for (i = 0; i < 3; i++) {
            DrawMenuTextLow(i * 47 + 29, 9, (char *)(i * 12 + (int)itemMenuTexts), 7, 0x3dced917);
        }
        BeginMenuClipLow(0, 51, 320, 186);
        if (itemChoiceColumn != 2) {
            if (itemMenuState == 5) {
                if (itemPicked && frame & 2) {
                    thisMarkY = pickedItemPlace * 19 - itemSwapFirstRow * 19 + itemSwapRowStep * 5 + (-5);
                    if (thisMarkY > -19 && thisMarkY < 361) {
                        DrawMenuHandLow(145, thisMarkY + 57, 0);
                    }
                }
                DrawMenuHandLow(149, itemSwapRow * 19 + 57, 0x3c23d70a);
                cursorNumber = 5;
            } else {
                cursorNumber = 1;
            }
            itemBarVisibleRows = 10;
            itemBarTotalRows = 320;
            itemBarFirstRow = itemCursorRows[cursorNumber].firstRow;
            itemBarX = 309;
            itemBarY = 51;
            itemBarWidth = 9;
            itemBarHeight = 186;
            DrawScrollBarLow((ScrollBar *)&itemBarVisibleRows, 0x3dcccccd);
            shownRows = (itemCursorRows[cursorNumber].scrollState != 0) + 10;
            MarkMenuPart(9);
            for (i = 0; i < shownRows; i++) {
                stockPlace = itemCursorRows[cursorNumber].firstRow + i;
                if (itemStock[stockPlace] != 0xffff) {
                    entry = itemStock[stockPlace] & 0x1ff;
                    restrictions = GetMenuItemRestrictions(entry);
                    *(int *)&colour = restrictions & 4 ? 0 : 7;
                    itemName = GetKernelText(4, entry, 8);
                    DrawMenuTextLow(186, i * 19 + itemCursorRows[cursorNumber].rowStep * 5 + 55, (char *)itemName, colour, 0x3dced917);
                }
            }
            for (i = 0; i < shownRows; i++) {
                stockPlace = itemCursorRows[cursorNumber].firstRow + i;
                if (itemStock[stockPlace] != 0xffff) {
                    entry = itemStock[stockPlace] & 0x1ff;
                    quantity = itemStock[stockPlace] >> 9;
                    restrictions = GetMenuItemRestrictions(entry);
                    *(int *)&colour = restrictions & 4 ? 0 : 7;
                    DrawItemIconLow(171, i * 19 + itemCursorRows[cursorNumber].rowStep * 5 + 53, entry, 0, 0x3dced917);
                    DrawMenuSignLow(274, i * 19 + itemCursorRows[cursorNumber].rowStep * 5 + 57, 213, colour, 0x3dced917);
                    DrawNumberLow(275, i * 19 + itemCursorRows[cursorNumber].rowStep * 5 + 56, quantity, 3, colour, 0x3dced917);
                }
            }
        } else {
            itemBarVisibleRows = 10;
            itemBarTotalRows = 32;
            itemBarFirstRow = keyItemFirstRow;
            itemBarX = 309;
            itemBarY = 51;
            itemBarWidth = 9;
            itemBarHeight = 186;
            DrawScrollBarLow((ScrollBar *)&itemBarVisibleRows, 0x3dcccccd);
            MarkMenuPart(9);
            for (i = 0; i < 12; i++) {
                stockPlace = keyItemFirstRow * 2 + i * 2;
                for (oneColumn = 0; oneColumn < 2; oneColumn++) {
                    entry = stockPlace + oneColumn;
                    if (keyItemList[entry] != 255) {
                        itemName = GetKernelText(14, keyItemList[entry], 8);
                        DrawMenuTextLow(oneColumn * 146 + 27, i * 18 + keyItemRowStep * 5 + 62, (char *)itemName, 7, 0x3dced917);
                    }
                }
            }
        }
        EndMenuClipLow();
        DrawMenuWindowLow(itemRects, 0.111f);
        DrawMenuWindowLow((MenuRects *)((int)itemRects + 8), 0.2f);
        DrawMenuWindowLow((MenuRects *)((int)itemRects + 16), 0.3f);
    }
    if (!GetMenuTransition()) {
        MoveMenuCursor((MenuCursor *)(itemMenuState * 56 + (int)&itemChoiceColumn));
        switch ((u32)itemMenuState) {
        case 0:
            if (AreButtonsPressed(32)) {
                PlaySoundEffect(1);
                switch (itemChoiceColumn) {
                case 0:
                    itemMenuState = 1;
                    break;
                case 1:
                    InitMenuCursor((MenuCursor *)itemSortCursor, 0, 0, 1, 8, 0, 0, 1, 8, 0, 0, 0, 1, 0, 0);
                    itemMenuState = 4;
                    break;
                case 2:
                    InitMenuCursor((MenuCursor *)&keyItemColumn, 0, 0, 2, 10, 0, 0, 2, 32, 0, 0, 2, 0, 0, 1);
                    itemMenuState = 3;
                }
            } else {
                if (IsMenuButtonRepeated(64)) {
                    PlaySoundEffect(4);
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                }
            }
            break;
        case 1:
            if (!itemListScrollState) {
                if (AreButtonsPressed(32)) {
                    entry = itemCursorRows[0].nextRow + itemListFirstRow;
                    if (itemStock[entry] != 0xffff) {
                        entry = itemStock[entry] & 0x1ff;
                        restrictions = GetMenuItemRestrictions(entry);
                        if (!(restrictions & 4)) {
                            switch (entry) {
                            case 103:
                                PlaySoundEffect(263);
                                caitSithLevel = 1;
                                caitSithCharacter = 6;
                                caitSithLimitLevel = 1;
                                caitSithLimitGauge = 255;
                                caitSithExperience = 0xffffff;
                                vincentLevel = 1;
                                vincentCharacter = 7;
                                vincentLimitLevel = 1;
                                vincentLimitGauge = 255;
                                vincentExperience = 0xffffff;
                                break;
                            case 98:
                                PlaySoundEffect(263);
                                saveCrystalFlags |= 1;
                                StartMenuTransition(5, 0);
                                SetMenuScreen(0);
                                CloseMainMenu();
                                break;
                            default:
                                PlaySoundEffect(1);
                                itemPanelSlide = 0;
                                itemMenuState = 2;
                            }
                        } else {
                            PlaySoundEffect(3);
                        }
                    } else {
                        PlaySoundEffect(3);
                    }
                } else {
                    if (AreButtonsPressed(64)) {
                        PlaySoundEffect(4);
                        itemMenuState = 0;
                    }
                }
            }
            break;
        case 2:
            if (!itemPanelSlide) {
                if (AreButtonsPressed(32)) {
                    entry = itemStock[itemCursorRows[0].nextRow + itemListFirstRow] & 0x1ff;
                    theCharacter = partyMembers[itemTargetMember];
                    if (theCharacter == 255 && (entry != 6 && entry != 70)) {
                        PlaySoundEffect(3);
                    } else {
                        switch ((u32)entry) {
                        case 13:
                            if (characterRecords[theCharacter].statusFlags & 0x20) {
                                PlaySoundEffect(3);
                                break;
                            }
                            if (characterRecords[theCharacter].statusFlags & 0x10) {
                                characterRecords[theCharacter].statusFlags &= 0xef;
                            } else {
                                characterRecords[theCharacter].statusFlags |= 0x20;
                            }
                            PlaySoundEffect(263);
                            TakeItem(entry | 0x200);
                            if (FindItem(entry) == 0xffff) {
                                itemMenuState = 1;
                            }
                            break;
                        case 14:
                            if (characterRecords[theCharacter].statusFlags & 0x20) {
                                characterRecords[theCharacter].statusFlags &= 0xdf;
                            } else {
                                if (characterRecords[theCharacter].statusFlags & 0x10) {
                                    PlaySoundEffect(3);
                                    break;
                                }
                                characterRecords[theCharacter].statusFlags |= 0x10;
                            }
                            PlaySoundEffect(263);
                            TakeItem(entry | 0x200);
                            if (FindItem(entry) == 0xffff) {
                                itemMenuState = 1;
                            }
                            break;
                        case 87:
                        case 88:
                        case 89:
                        case 90:
                        case 91:
                        case 92:
                        case 93:
                        case 94:
                            if (theCharacter == limitManualOwners[entry]) {
                                if (KnowsAllLowerLimits(limitManualOwners[entry])) {
                                    PlaySoundEffect(384);
                                    characterRecords[limitManualOwners[entry]].limitsLearned |= 0x200;
                                    TakeItem(entry | 0x200);
                                    if (FindItem(entry) == 0xffff) {
                                        itemMenuState = 1;
                                    }
                                    SetItemMessage((u8 *)((entry - 87) * 3 * 34 + (int)limitManualTexts));
                                    OpenMenuMessage((char *)&itemMessage[0], 7);
                                } else {
                                    SetItemMessage((u8 *)(((entry - 87) * 3 + 1) * 34 + (int)limitManualTexts));
                                    OpenMenuMessage((char *)&itemMessage[0], 7);
                                    PlaySoundEffect(3);
                                }
                            } else if (theCharacter == 6) {
                                SetItemMessage((u8 *)caitSithManualText);
                                OpenMenuMessage((char *)&itemMessage[0], 7);
                                PlaySoundEffect(3);
                            } else {
                                SetItemMessage((u8 *)(((theCharacter < 6 ? theCharacter : theCharacter - 1) * 3 + 2) * 34 + (int)limitManualTexts));
                                OpenMenuMessage((char *)&itemMessage[0], 7);
                                PlaySoundEffect(3);
                            }
                            break;
                        case 71:
                        case 72:
                        case 73:
                        case 74:
                        case 75:
                        case 76:
                            switch ((u32)(entry - 71)) {
                            case 0:
                                if (characterRecords[theCharacter].strengthBonus < 255) {
                                    characterRecords[theCharacter].strengthBonus++;
                                } else {
                                    PlaySoundEffect(3);
                                    goto itemDone;
                                }
                                break;
                            case 1:
                                if (characterRecords[theCharacter].vitalityBonus < 255) {
                                    characterRecords[theCharacter].vitalityBonus++;
                                } else {
                                    PlaySoundEffect(3);
                                    goto itemDone;
                                }
                                break;
                            case 2:
                                if (characterRecords[theCharacter].magicBonus < 255) {
                                    characterRecords[theCharacter].magicBonus++;
                                } else {
                                    PlaySoundEffect(3);
                                    goto itemDone;
                                }
                                break;
                            case 3:
                                if (characterRecords[theCharacter].spiritBonus < 255) {
                                    characterRecords[theCharacter].spiritBonus++;
                                } else {
                                    PlaySoundEffect(3);
                                    goto itemDone;
                                }
                                break;
                            case 4:
                                if (characterRecords[theCharacter].dexterityBonus < 255) {
                                    characterRecords[theCharacter].dexterityBonus++;
                                } else {
                                    PlaySoundEffect(3);
                                    goto itemDone;
                                }
                                break;
                            case 5:
                                if (characterRecords[theCharacter].luckBonus < 255) {
                                    characterRecords[theCharacter].luckBonus++;
                                } else {
                                    PlaySoundEffect(3);
                                    goto itemDone;
                                }
                            }
                            PlaySoundEffect(263);
                            ComputeMemberStats(itemTargetMember);
                            UpdateCharacterStats(itemTargetMember);
                            TakeItem(entry | 0x200);
                            if (FindItem(entry) == 0xffff) {
                                itemMenuState = 1;
                            }
itemDone:
                            break;
                        case 0:
                            if (IsMemberHpFull(itemTargetMember) || !memberStats[itemTargetMember].hp) {
                                PlaySoundEffect(3);
                                break;
                            }
                            PlaySoundEffect(263);
                            HealMemberHp(itemTargetMember, 100);
                            TakeItem(entry | 0x200);
                            if (FindItem(entry) == 0xffff) {
                                itemMenuState = 1;
                            }
                            break;
                        case 1:
                            if (IsMemberHpFull(itemTargetMember) || !memberStats[itemTargetMember].hp) {
                                PlaySoundEffect(3);
                                break;
                            }
                            PlaySoundEffect(263);
                            HealMemberHp(itemTargetMember, 500);
                            TakeItem(entry | 0x200);
                            if (FindItem(entry) == 0xffff) {
                                itemMenuState = 1;
                            }
                            break;
                        case 3:
                            if (IsMemberMpFull(itemTargetMember) || !memberStats[itemTargetMember].hp) {
                                PlaySoundEffect(3);
                                break;
                            }
                            PlaySoundEffect(263);
                            HealMemberMp(itemTargetMember, 100);
                            TakeItem(entry | 0x200);
                            if (FindItem(entry) == 0xffff) {
                                itemMenuState = 1;
                            }
                            break;
                        case 4:
                            if (IsMemberMpFull(itemTargetMember) || !memberStats[itemTargetMember].hp) {
                                PlaySoundEffect(3);
                                break;
                            }
                            PlaySoundEffect(263);
                            HealMemberMp(itemTargetMember, 0x2710);
                            TakeItem(entry | 0x200);
                            if (FindItem(entry) == 0xffff) {
                                itemMenuState = 1;
                            }
                            break;
                        case 7:
                            if (memberStats[itemTargetMember].hp) {
                                PlaySoundEffect(3);
                                break;
                            }
                            PlaySoundEffect(263);
                            HealMemberHp(itemTargetMember, memberStats[itemTargetMember].maxHp / 4);
                            TakeItem(entry | 0x200);
                            if (FindItem(entry) == 0xffff) {
                                itemMenuState = 1;
                            }
                            break;
                        case 70:
                            member = 0;
                            for (canHelpUsed = member; member < 3; member++) {
                                if (partyMembers[member] != 255 && (!IsMemberHpFull(member) || !IsMemberMpFull(member))) {
                                    canHelpUsed = 1;
                                }
                            }
                            if (canHelpUsed) {
                                for (member = 0; member < 3; member++) {
                                    if (!memberStats[member].hp || partyMembers[member] == 255) {
                                        continue;
                                    }
                                    HealMemberHp(member, 0x2710);
                                    HealMemberMp(member, 0x2710);
                                }
                                PlaySoundEffect(263);
                                TakeItem(entry | 0x200);
                                if (FindItem(entry) == 0xffff) {
                                    itemMenuState = 1;
                                }
                            } else {
                                PlaySoundEffect(3);
                            }
                            break;
                        case 2:
                            if (IsMemberHpFull(itemTargetMember) || !memberStats[itemTargetMember].hp) {
                                PlaySoundEffect(3);
                                break;
                            }
                            PlaySoundEffect(263);
                            HealMemberHp(itemTargetMember, 0x2710);
                            TakeItem(entry | 0x200);
                            if (FindItem(entry) == 0xffff) {
                                itemMenuState = 1;
                            }
                            break;
                        case 5:
                            if ((IsMemberHpFull(itemTargetMember) && IsMemberMpFull(itemTargetMember)) || !memberStats[itemTargetMember].hp) {
                                PlaySoundEffect(3);
                                break;
                            }
                            PlaySoundEffect(263);
                            HealMemberHp(itemTargetMember, 0x2710);
                            HealMemberMp(itemTargetMember, 0x2710);
                            TakeItem(entry | 0x200);
                            if (FindItem(entry) == 0xffff) {
                                itemMenuState = 1;
                            }
                            break;
                        case 6:
                            member = 0;
                            for (canHelpUsed = member; member < 3; member++) {
                                if (partyMembers[member] != 255 && (!IsMemberHpFull(member) || !IsMemberMpFull(member))) {
                                    canHelpUsed = 1;
                                }
                            }
                            if (canHelpUsed) {
                                for (member = 0; member < 3; member++) {
                                    if (!memberStats[member].hp || partyMembers[member] == 255) {
                                        continue;
                                    }
                                    HealMemberHp(member, 0x2710);
                                    HealMemberMp(member, 0x2710);
                                }
                                PlaySoundEffect(263);
                                TakeItem(entry | 0x200);
                                if (FindItem(entry) == 0xffff) {
                                    itemMenuState = 1;
                                }
                            } else {
                                PlaySoundEffect(3);
                            }
                        }
                    }
                } else {
                    if (IsMenuButtonRepeated(64)) {
                        PlaySoundEffect(4);
                        itemMenuState = 1;
                    }
                }
            }
            break;
        case 3:
            if (AreButtonsPressed(64)) {
                PlaySoundEffect(4);
                itemMenuState = 0;
            }
            break;
        case 4:
            if (AreButtonsPressed(32)) {
                PlaySoundEffect(1);
                if (!itemSortRow) {
                    InitMenuCursor((MenuCursor *)&itemSwapColumn, 0, 0, 1, 10, 0, 0, 1, 320, 0, 0, 0, 0, 0, 1);
                    itemPicked = 0;
                    pickedItemColumn = 0;
                    pickedItemPlace = 0;
                    itemMenuState = 5;
                } else {
                    SortItemStock(itemSortRow);
                    itemMenuState = 0;
                }
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    itemMenuState = 0;
                }
            }
            break;
        case 5:
            if (AreButtonsPressed(32)) {
                switch (itemPicked) {
                case 0:
                    PlaySoundEffect(1);
                    pickedItemColumn = itemSwapColumn;
                    pickedItemPlace = itemSwapRow + itemSwapFirstRow;
                    itemPicked++;
                    break;
                case 1:
                    PlaySoundEffect(1);
                    movedUsed = itemStock[pickedItemPlace];
                    itemStock[pickedItemPlace] = itemStock[itemSwapRow + itemSwapFirstRow];
                    itemStock[itemSwapRow + itemSwapFirstRow] = movedUsed;
                    itemPicked = 0;
                }
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    itemMenuState = 0;
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the small picture that shows the kind of an item, on the 640 by 480
 *      screen.
 * HOW: Picture 0 is an item, 1 to 9 the weapon of a character, by the range the weapon number
 *      is in, 10 armour, 11 an accessory.
 * Entry: x, y, item, a value that is not used, depth.
 * Exit: nothing. */
/* @implements 0x0070D851 ff7 DrawItemIcon */
void DrawItemIcon(int x, int y, int item, int unused, int depth)
{
    int kind;
    int textureY;
    int textureX;
    int weapon;

    if (item < 128) {
        kind = 0;
    } else if (item < 256) {
        weapon = item - 128;
        if (weapon < 16) {
            kind = 1;
        } else if (weapon < 32) {
            kind = 3;
        } else if (weapon < 48) {
            kind = 2;
        } else if (weapon < 62) {
            kind = 5;
        } else if (weapon < 73) {
            kind = 4;
        } else if (weapon < 87) {
            kind = 9;
        } else if (weapon < 101) {
            kind = 6;
        } else if (weapon < 114) {
            kind = 7;
        } else {
            kind = 8;
        }
    } else if (item < 288) {
        kind = 10;
    } else {
        kind = 11;
    }
    textureX = (kind & 1) * 16 + 96;
    textureY = kind / 2 * 16 + 112;
    DrawMenuSprite(x, y, textureX, textureY, 16, 16, 1, 0, 0, depth);
}

/* WHAT IT DOES: Draws the small picture that shows the kind of an item, on the 320 by 240
 *      screen.
 * HOW: Picture 0 is an item, 1 to 9 the weapon of a character, by the range the weapon number
 *      is in, 10 armour, 11 an accessory.
 * Entry: x, y, item, a value that is not used, depth.
 * Exit: nothing. */
/* @implements 0x0070D968 ff7 DrawItemIconLow */
void DrawItemIconLow(int x, int y, int item, int unused, int depth)
{
    int kind;
    int textureY;
    int textureX;
    int weapon;

    if (item < 128) {
        kind = 0;
    } else if (item < 256) {
        weapon = item - 128;
        if (weapon < 16) {
            kind = 1;
        } else if (weapon < 32) {
            kind = 3;
        } else if (weapon < 48) {
            kind = 2;
        } else if (weapon < 62) {
            kind = 5;
        } else if (weapon < 73) {
            kind = 4;
        } else if (weapon < 87) {
            kind = 9;
        } else if (weapon < 101) {
            kind = 6;
        } else if (weapon < 114) {
            kind = 7;
        } else {
            kind = 8;
        }
    } else if (item < 288) {
        kind = 10;
    } else {
        kind = 11;
    }
    textureX = (kind & 1) * 16 + 96;
    textureY = kind / 2 * 16 + 112;
    DrawMenuSpriteLow(x, y, textureX, textureY, 16, 16, 1, 0, 0, depth);
}

/* WHAT IT DOES: Tells whether a party member has the most HP, so that healing would be wasted.
 * HOW: Compares the HP in the battle values with the highest HP.
 * Entry: party place.
 * Exit: 1 when full, else 0. */
/* @implements 0x0070DA7F ff7 IsMemberHpFull */
int IsMemberHpFull(int member)
{
    if (memberStats[member].maxHp == memberStats[member].hp) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Tells whether a party member has the most MP, so that an item would be wasted.
 * HOW: Compares the MP in the battle values with the highest MP.
 * Entry: party place.
 * Exit: 1 when full, else 0. */
/* @implements 0x0070DAB1 ff7 IsMemberMpFull */
int IsMemberMpFull(int member)
{
    if (memberStats[member].maxMp == memberStats[member].mp) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Keeps the text the item menu shows about the item just used.
 * HOW: Copies 80 letters to itemMessage.
 * Entry: the text.
 * Exit: nothing. */
/* @implements 0x0070DAE3 ff7 SetItemMessage */
void SetItemMessage(u8 *text)
{
    int i;

    for (i = 0; i < 80; i++) {
        itemMessage[i] = *text;
        text++;
    }
}

/* WHAT IT DOES: Does nothing.
 * HOW: The function is empty and nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070DB1C ff7 DoNothingAfterItemMessage */
void DoNothingAfterItemMessage(void)
{
}

/* WHAT IT DOES: Takes the 48 most valuable materia from the party, for the part of the story in
 *      which it is stolen.
 * HOW: Looks at the weapon and armour slots of every character who is available and then at all
 *      200 places of the materia stock, and keeps the best in materiaToSteal. Then takes them
 *      from their owners.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070DB21 ff7 StealBestMateria */
void StealBestMateria(void)
{
    int thisSlotB;
    int who;
    int weaponSlot;
    int place;
    int theStockPlace;

    for (place = 0; place < 48; place++) {
        materiaToSteal[place] = -1;
    }
    for (who = 0; who < 9; who++) {
        if (!(availableCharacters & 1 << who)) {
            continue;
        }
        for (weaponSlot = 0; weaponSlot < 8; weaponSlot++) {
            ConsiderMateriaForTheft((int *)((int)&characterRecords[0].weaponMateria + who * 132 + weaponSlot * 4));
        }
        for (thisSlotB = 0; thisSlotB < 8; thisSlotB++) {
            ConsiderMateriaForTheft((int *)((int)&characterRecords[0].armorMateria + who * 132 + thisSlotB * 4));
        }
    }
    for (theStockPlace = 0; theStockPlace < 200; theStockPlace++) {
        ConsiderMateriaForTheft((int *)((int)&materiaStock[0] + theStockPlace * 4));
    }
    TakeStolenMateria();
}

/* WHAT IT DOES: Puts one materia on the list of those to be stolen, if it is worth enough.
 * HOW: Takes the first free place of the 48. When there is none, the materia goes into the
 *      place of one with the lowest worth, unless its own worth is less.
 * Entry: address of the materia; an empty one (-1) is passed over.
 * Exit: nothing. */
/* @implements 0x0070DC2F ff7 ConsiderMateriaForTheft */
void ConsiderMateriaForTheft(int *materia)
{
    int place;
    int lowestWorth;

    if (*materia == -1) {
    } else {
        for (place = 0; place < 48; place++) {
            if (materiaToSteal[place] == -1) {
                materiaToSteal[place] = *materia;
                return;
            }
        }
        lowestWorth = GetLowestStolenWorth();
        if (materiaWorths[*materia & 0xff] < lowestWorth) {
        } else {
            ReplaceWorstStolenMateria(*materia, lowestWorth);
        }
    }
}

/* WHAT IT DOES: Puts a materia on the list of those to be stolen in place of another.
 * HOW: Takes the place of the first one that has the given worth.
 * Entry: the materia, the worth to look for.
 * Exit: nothing. */
/* @implements 0x0070DCAF ff7 ReplaceWorstStolenMateria */
void ReplaceWorstStolenMateria(int materia, int worth)
{
    int place;

    for (place = 0; place < 48; place++) {
        if (materiaWorths[materiaToSteal[place] & 0xff] == worth) {
            materiaToSteal[place] = materia;
            break;
        }
    }
}

/* WHAT IT DOES: Gives the lowest worth on the list of materia to be stolen.
 * HOW: Starts from 255 and goes through the 48 places. It is only asked for when all of them
 *      are filled.
 * Entry: nothing.
 * Exit: the worth from materiaWorths. */
/* @implements 0x0070DCFD ff7 GetLowestStolenWorth */
int GetLowestStolenWorth(void)
{
    int lowest;
    int place;

    lowest = 255;
    for (place = 0; place < 48; place++) {
        if (materiaWorths[materiaToSteal[place] & 0xff] < lowest) {
            lowest = materiaWorths[materiaToSteal[place] & 0xff];
        }
    }
    return lowest;
}

/* WHAT IT DOES: Takes the chosen materia from the party and keeps them in the saved game.
 * HOW: Goes through the 48 places of materiaToSteal, takes each from its owner and copies it to
 *      stolenMateria.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070DD63 ff7 TakeStolenMateria */
void TakeStolenMateria(void)
{
    int place;

    for (place = 0; place < 48; place++) {
        if (materiaToSteal[place] == -1) {
            continue;
        }
        RemoveStolenMateria(materiaToSteal[place]);
    }
    for (place = 0; place < 48; place++) {
        stolenMateria[place] = materiaToSteal[place];
    }
}

/* WHAT IT DOES: Takes one materia out of the stock or out of the slot of a character.
 * HOW: Looks for a materia with the same number and AP, first in the weapon and armour of every
 *      character who is available, then in the stock, and empties the first place found.
 * Entry: the materia.
 * Exit: nothing. */
/* @implements 0x0070DDD5 ff7 RemoveStolenMateria */
void RemoveStolenMateria(int materia)
{
    int thisSlotB;
    int who;
    int weaponSlot;
    int stockEntry;

    for (who = 0; who < 9; who++) {
        if (!(availableCharacters & 1 << who)) {
            continue;
        }
        for (weaponSlot = 0; weaponSlot < 8; weaponSlot++) {
            if (*(int *)((char *)characterRecords + who * 132 + weaponSlot * 4 + 64) == materia) {
                *(int *)((char *)characterRecords + who * 132 + weaponSlot * 4 + 64) = -1;
                return;
            }
        }
        for (thisSlotB = 0; thisSlotB < 8; thisSlotB++) {
            if (*(int *)((char *)characterRecords + who * 132 + thisSlotB * 4 + 96) == materia) {
                *(int *)((char *)characterRecords + who * 132 + thisSlotB * 4 + 96) = -1;
                return;
            }
        }
    }
    for (stockEntry = 0; stockEntry < 200; stockEntry++) {
        if (materiaStock[stockEntry] == materia) {
            materiaStock[stockEntry] = -1;
            break;
        }
    }
}

/* WHAT IT DOES: Gives the stolen materia back to the party.
 * HOW: Each of the 48 goes into a free slot of a character, or to the stock when no slot is
 *      free. They do not go back to the slots they came from.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070DEF2 ff7 ReturnStolenMateria */
void ReturnStolenMateria(void)
{
    int place;

    for (place = 0; place < 48; place++) {
        if (stolenMateria[place] == -1) {
            continue;
        }
        if (PutStolenMateriaInSlot(stolenMateria[place])) {
            AddMateria(stolenMateria[place]);
        }
    }
}

/* WHAT IT DOES: Puts a materia that comes back from the thief into a free slot of a character.
 * HOW: Goes through the available characters from the last to the first, for each the weapon
 *      and then the armour.
 * Entry: the materia.
 * Exit: 0 when it found a slot, 1 when there is none. */
/* @implements 0x0070DF4D ff7 PutStolenMateriaInSlot */
int PutStolenMateriaInSlot(int materia)
{
    int slotB;
    int character;
    int weaponPlace;

    for (character = 8; character != -1; character--) {
        if (!(availableCharacters & 1 << character)) {
            continue;
        }
        for (weaponPlace = 0; weaponPlace < 8; weaponPlace++) {
            if (*(int *)((char *)characterRecords + character * 132 + weaponPlace * 4 + 64) == -1 && *(u8 *)((char *)weaponTable + characterRecords[character].weapon * 44 + weaponPlace + 28)) {
                *(int *)((char *)characterRecords + character * 132 + weaponPlace * 4 + 64) = materia;
                return 0;
            }
        }
        for (slotB = 0; slotB < 8; slotB++) {
            if (*(int *)((char *)characterRecords + character * 132 + slotB * 4 + 96) == -1 && *(u8 *)((char *)armorTable + characterRecords[character].armor * 36 + slotB + 7)) {
                *(int *)((char *)characterRecords + character * 132 + slotB * 4 + 96) = materia;
                return 0;
            }
        }
    }
    return 1;
}

/* WHAT IT DOES: Takes all materia and the accessory from a character and puts them in the
 *      stock.
 * HOW: Empties the eight weapon slots, the eight armour slots and then the accessory.
 * Entry: character.
 * Exit: nothing. */
/* @implements 0x0070E076 ff7 UnequipCharacter */
void UnequipCharacter(int character)
{
    int armorSlot;
    int weaponPlace;

    for (weaponPlace = 0; weaponPlace < 8; weaponPlace++) {
        if (*(int *)((char *)characterRecords + character * 132 + weaponPlace * 4 + 64) == -1) {
            continue;
        }
        AddMateria(*(int *)((char *)characterRecords + character * 132 + weaponPlace * 4 + 64));
        *(int *)((char *)characterRecords + character * 132 + weaponPlace * 4 + 64) = -1;
    }
    for (armorSlot = 0; armorSlot < 8; armorSlot++) {
        if (*(int *)((char *)characterRecords + character * 132 + armorSlot * 4 + 96) == -1) {
            continue;
        }
        AddMateria(*(int *)((char *)characterRecords + character * 132 + armorSlot * 4 + 96));
        *(int *)((char *)characterRecords + character * 132 + armorSlot * 4 + 96) = -1;
    }
    if (characterRecords[character].accessory != 255) {
        AddItem(characterRecords[character].accessory + 288 | 0x200);
        characterRecords[character].accessory = 255;
    }
}

/* WHAT IT DOES: Puts away what a character wears and the first materia of the stock, for a
 *      flashback in the story.
 * HOW: Keeps the three party members, the weapon, the armour, the materia in both and the first
 *      three materia of the stock. Then the materia places are empty and the weapon is number
 *      0; armour and party stay. The store is stolenMateria, so a flashback and the theft of
 *      the materia cannot be under way together.
 * Entry: character.
 * Exit: nothing. */
/* @implements 0x0070E196 ff7 StorePartyForFlashback */
void StorePartyForFlashback(int character)
{
    FlashbackStore *saved;
    int i;

    saved = (FlashbackStore *)&stolenMateria[0];
    for (i = 0; i < 3; i++) {
        *(u8 *)((char *)saved + i) = partyMembers[i];
    }
    saved->weapon = characterRecords[character].weapon;
    saved->armor = characterRecords[character].armor;
    for (i = 0; i < 3; i++) {
        *(int *)((char *)saved + i * 4 + 72) = materiaStock[i];
        materiaStock[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        *(int *)((char *)saved + i * 4 + 8) = *(int *)((char *)characterRecords + character * 132 + i * 4 + 64);
        *(int *)((char *)characterRecords + character * 132 + i * 4 + 64) = -1;
        *(int *)((char *)saved + i * 4 + 40) = *(int *)((char *)characterRecords + character * 132 + i * 4 + 96);
        *(int *)((char *)characterRecords + character * 132 + i * 4 + 96) = -1;
    }
    characterRecords[character].weapon = 0;
}

/* WHAT IT DOES: Gives a character back what was put away for a flashback.
 * HOW: Puts back the three party members, the weapon and armour, the first three materia of the
 *      stock and the materia of both.
 * Entry: character.
 * Exit: nothing. */
/* @implements 0x0070E2CC ff7 RestorePartyAfterFlashback */
void RestorePartyAfterFlashback(int character)
{
    FlashbackStore *saved;
    int i;

    saved = (FlashbackStore *)&stolenMateria[0];
    for (i = 0; i < 3; i++) {
        partyMembers[i] = *(u8 *)((char *)saved + i);
    }
    characterRecords[character].weapon = saved->weapon;
    characterRecords[character].armor = saved->armor;
    for (i = 0; i < 3; i++) {
        materiaStock[i] = *(int *)((char *)saved + i * 4 + 72);
    }
    for (i = 0; i < 8; i++) {
        *(int *)((char *)characterRecords + character * 132 + i * 4 + 64) = *(int *)((char *)saved + i * 4 + 8);
        *(int *)((char *)characterRecords + character * 132 + i * 4 + 96) = *(int *)((char *)saved + i * 4 + 40);
    }
}
