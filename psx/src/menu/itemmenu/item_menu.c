/* The item menu: the list of items and their use, the key items, and the arranging of the stock. */
#include "../menu.h"

#define KEY_ITEM_COUNT 64
#define KEY_ITEM_ROWS 32                /* two in a row */
#define NO_KEY_ITEM 255
#define TEXTS_KEY_ITEMS 14
#define REPLY_LENGTH 80
#define ALL_POINTS 10000                /* more than anybody can have */
#define SOUND_USED 263
#define SOUND_LEARNED 384
#define SIGN_COLON 213

/* item_menu_step: which part has the cursor. The cursors item_menu_cursors have the same numbers. */
#define STEP_TOP 0                      /* the row at the top */
#define STEP_LIST 1                     /* the items */
#define STEP_MEMBER 2                   /* who gets the item */
#define STEP_KEY_ITEMS 3
#define STEP_ARRANGE 4                  /* the ways to put the items in order */
#define STEP_BY_HAND 5                  /* the items, to change two places */

/* The lines of the row at the top. */
#define TOP_USE 0
#define TOP_ARRANGE 1
#define TOP_KEY_ITEMS 2

/* Items the menu knows by number. */
#define ITEM_POTION 0
#define ITEM_HI_POTION 1
#define ITEM_X_POTION 2
#define ITEM_ETHER 3
#define ITEM_TURBO_ETHER 4
#define ITEM_ELIXIR 5
#define ITEM_MEGALIXIR 6
#define ITEM_PHOENIX_DOWN 7
#define ITEM_HYPER 13
#define ITEM_TRANQUILIZER 14
#define ITEM_TENT 70
#define ITEM_FIRST_SOURCE 71
#define ITEM_FIRST_MANUAL 87
#define ITEM_SAVE_CRYSTAL 98

#define STATUS_SADNESS 0x10
#define STATUS_FURY 0x20
#define LAST_LIMIT 0x200                /* in limitsLearned: the one from the manual */
#define LIMIT_COUNT 10
#define NO_LIMIT 127
#define CAIT_SITH 6
#define VINCENT 7

/* What cannot be done with an item. */
#define NOT_IN_MENU 4

/* Lines of item_replies for each character with a manual; Cait Sith has one line of his own. */
#define REPLIES_EACH 3
#define REPLY_LEARNED 0
#define REPLY_TOO_EARLY 1               /* he has to learn the others first */
#define REPLY_NOT_HIS 2
#define REPLY_CAIT_SITH 24

/* The list of items has one column in the American release, with the party beside it. In the Japanese one it
 * has two; the party slides over the one without the cursor when somebody has to be chosen. The Japanese
 * release writes the words of the menu with the small signs. */
#ifdef JAPAN
#define DrawLabelLow DrawMenuSignsLow
#define WORD_LENGTH 8
#define ITEM_REPLY_LENGTH 40
#define ARRANGE_Y 8                     /* the first word in the window of the arranging */
#define LIST_COLUMNS 2
#define LIST_WRAP 2                     /* a step past the last column goes on in the next row */
/* the place in the stock that a cursor points to; the exchange works it out in another order */
#define PLACE_AT(step) \
    ((item_menu_cursors[step].row + item_menu_cursors[step].firstRow) * 2 + item_menu_cursors[step].column)
#define LIST_PLACE (item_menu_cursors[STEP_BY_HAND].column + item_menu_cursors[STEP_BY_HAND].row * 2 \
    + item_menu_cursors[STEP_BY_HAND].firstRow * 2)
#define LIST_HAND_X(step) (item_menu_cursors[step].column * 166 + 3)
#define HELD_PLACE (item_exchange_place * 2 + item_exchange_column)
#define HELD_HAND_X (item_exchange_column * 166 - 1)
#define PARTY_X 182                     /* where the party stands on the right */
#define PARTY_STEPS 10                  /* pictures it takes to slide in */
#define MEMBERS_X row
#else
#define DrawLabelLow DrawMenuTextLow
#define WORD_LENGTH 12
#define ITEM_REPLY_LENGTH 34
#define ARRANGE_Y 6
#define LIST_COLUMNS 1
#define LIST_WRAP 0
#define PLACE_AT(step) (item_menu_cursors[step].row + item_menu_cursors[step].firstRow)
#define LIST_PLACE PLACE_AT(STEP_BY_HAND)
#define LIST_HAND_X(step) 169
#define HELD_PLACE item_exchange_place
#define HELD_HAND_X 165
#define PARTY_STEPS 0
#define MEMBERS_X 0
#endif
#define LIST_ROWS (ITEM_KINDS / LIST_COLUMNS)

#define SAVED_KEY_ITEM_BITS (&savedGame.countdownAndVars[0x60])
#define SAVED_SAVE_FLAGS savedGame.unk0E14[0xF0]    /* 1: a Save Crystal was used, 2: it can be used here */

#define SET_RECT(r, left, top, width, height) \
    (r).x = (left), (r).y = (top), (r).w = (width), (r).h = (height)

extern u16 locked_menu_items;                  /* lines of the main menu that are locked, one bit each */
extern u8 item_replies[][ITEM_REPLY_LENGTH];
extern u8 item_menu_words[][WORD_LENGTH];
extern RECT item_menu_windows[];
extern u8 manual_owners[];                 /* whose the manuals are */
extern s32 item_exchange_holding;
extern s32 item_exchange_column;
extern s32 item_exchange_place;
extern u8 key_item_list[];
extern MenuCursor item_menu_cursors[];
extern s32 item_menu_step;
extern ScrollBar item_scroll_bar;
extern s32 item_menu_wait;
extern u8 item_menu_message[];

#ifdef JAPAN
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *signs, s32 colour);
#endif
extern s32 GetCharacterLimitAttack(s32 character, s32 limit);
extern s32 GetItemRestrictions(s32 item);
extern void CloseMainMenu(void);
extern s32 FindItem(s32 item);
extern void HealMemberHp(s32 member, s32 points);
extern void HealMemberMp(s32 member, s32 points);
extern void PlayItemMenuSound(s32 sound);
extern void DrawItemIconLow(s32 x, s32 y, s32 item, s32 seeThrough);
extern void SortItemStock(s32 order);
extern s32 MemberHasFullMp(s32 member);

/*
 * @routine itemmenu 801D031C ListKeyItems
 * WHAT IT DOES: Makes the list of the key items the party has.
 * HOW: The saved game has one bit for each. The rest of the list is filled with 255.
 * Entry: nothing. Exit: key_item_list.
 */
void ListKeyItems(void)
{
    u8 *to;
    s32 i;
    s32 count;

    for (i = 0, count = 0, to = key_item_list; i < KEY_ITEM_COUNT; i++) {
        if (SAVED_KEY_ITEM_BITS[i / 8] >> (i & 7) & 1) {
            *to++ = i;
            count++;
        }
    }
    for (; count < KEY_ITEM_COUNT; count++) {
        key_item_list[count] = NO_KEY_ITEM;
    }
}

/*
 * @routine itemmenu 801D0BA0 OpenItemMenu
 * WHAT IT DOES: Opens the item menu.
 * HOW: Sets up three cursors, makes the list of key items and starts in the list of items.
 * Entry: nothing. Exit: nothing.
 */
void OpenItemMenu(void)
{
    item_menu_step = STEP_LIST;
    MenuCursorInit(&item_menu_cursors[STEP_TOP], 0, 0, 3, 1, 0, 0, 3, 1, 0, 0, 1, 0, 0);
    MenuCursorInit(&item_menu_cursors[STEP_LIST], 0, 0, LIST_COLUMNS, 10, 0, 0, LIST_COLUMNS, LIST_ROWS, 0, 0, LIST_WRAP, 0, 0);
    MenuCursorInit(&item_menu_cursors[STEP_MEMBER], 0, 0, 1, PARTY_SIZE, 0, 0, 1, PARTY_SIZE, 0, 0, 0, 1, 0);
    ListKeyItems();
}

/*
 * @routine itemmenu 801D0CAC MemberHasFullHp
 * WHAT IT DOES: Tells whether a member of the party has all his hit points.
 * HOW: Compares them with the most he can have.
 * Entry: the member. Exit: 1 if so, else 0.
 */
s32 MemberHasFullHp(s32 member)
{
    return memberBattleRecords[member].maxHp == memberBattleRecords[member].hp;
}

/*
 * @routine itemmenu 801D0D24 KnowsAllLowerLimits
 * WHAT IT DOES: Tells whether a character knows all his limit breaks but the last one.
 * HOW: Makes the bits of all he can learn, without the one of the manual, and compares.
 * Entry: the character. Exit: 1 if so, else 0.
 */
s32 KnowsAllLowerLimits(s32 character)
{
    s32 i;
    s32 all;

    for (i = 0, all = 0; i < LIMIT_COUNT; i++) {
        if (GetCharacterLimitAttack(character, i) != NO_LIMIT) {
            all |= 1 << i;
        }
    }
    all &= ~LAST_LIMIT;
    return savedGame.characterRecords[character].limitsLearned == all;
}

/*
 * @routine itemmenu 801D0DCC GetMenuItemRestrictions
 * WHAT IT DOES: Gives what cannot be done with an item here.
 * HOW: The kernel's answer, and two items depend on the place: the Save Crystal needs a bit in the saved
 *      game, and a tent cannot be used where saving is locked.
 * Entry: the item. Exit: the bits; 4: it cannot be used in the menu.
 */
s32 GetMenuItemRestrictions(s32 item)
{
    s32 restrictions;

    restrictions = GetItemRestrictions(item);
    switch (item) {
    case ITEM_SAVE_CRYSTAL:
        if (!(SAVED_SAVE_FLAGS & 2)) {
            restrictions |= NOT_IN_MENU;
        }
        break;
    case ITEM_TENT:
        if (locked_menu_items & 0x200) {
            restrictions |= NOT_IN_MENU;
        }
        break;
    }
    return restrictions;
}

/*
 * @routine itemmenu 801D0E4C SetItemMessage
 * WHAT IT DOES: Copies a text into the place for messages.
 * HOW: Always 80 bytes, longer than the text.
 * Entry: the text. Exit: item_menu_message.
 */
void SetItemMessage(u8 *text)
{
    s32 i;

    for (i = 0; i < REPLY_LENGTH; i++) {
        item_menu_message[i] = *text;
        text++;
    }
}

/*
 * @routine itemmenu 801D0E80 RunItemMenu
 * WHAT IT DOES: One picture of the item menu: draws all of it and does what the buttons ask.
 * HOW: item_menu_step says which part has the cursor; the cursors before it blink. Lists are drawn inside a
 *      smaller part of the picture, so that they can move by less than a line. Each item that can be used
 *      here has its own case. When the last one is gone, the cursor goes back to the list. In the Japanese
 *      release the list has two columns, and the party is seen only while somebody is chosen: its window
 *      slides in from the side the item is not on. The item 103 does nothing special there.
 * Entry: the number of the picture. Exit: nothing, though the code was compiled as if there were a result.
 */
s32 RunItemMenu(s32 frame)
{
    RECT area;
    RECT window;
    s32 i;
    s32 j;
    s32 k;
    s32 y;
    s32 number;                         /* a place in a list, and the item that is there */
    s32 count;
    s32 rows;
    s32 row;                            /* also where the window of the party stands */
    s32 which;
    s32 colour;
    s32 who;
    s32 needed;
    u16 kept;

    DrawMenuTitleLow(menu_picture);
    if (item_menu_step == STEP_MEMBER) {
#ifdef JAPAN
        row = item_menu_cursors[STEP_LIST].column == 0 ? item_menu_wait * 36 + PARTY_X : -(item_menu_wait * 36);
#endif
        if (item_menu_wait == 0) {
            switch (savedGame.itemStock[PLACE_AT(STEP_LIST)] & ITEM_NUMBER) {
            case ITEM_MEGALIXIR:
            case ITEM_TENT:
                DrawWindowHand(MEMBERS_X, frame % 3 * 56 + 75);
                break;
            default:
                DrawWindowHand(MEMBERS_X, item_menu_cursors[STEP_MEMBER].row * 56 + 75);
                break;
            }
        }
#ifdef JAPAN
        for (j = 0; j < PARTY_SIZE; j++) {
            if (savedGame.partyMembers[j] != NOBODY) {
                DrawMemberSummaryLow(row + 80, j * 56 + 59, j);
                DrawPartyPortraitLow(row + 22, j * 56 + 54, 48, 48, 0, j * 48 + 56, 48, 48, j + 13, 0);
                SET_RECT(window, 0, 0, 256, 256);
                DrawModeAdd(0, 1, 127, &window);
            }
        }
        SetMenuRect(&area, row, 50, 170, 171);
        DrawMenuWindowLow(&area);
#endif
        if (frame & 2) {
            DrawWindowHand(LIST_HAND_X(STEP_LIST), item_menu_cursors[STEP_LIST].row * 16 + 60);
        }
        if (item_menu_wait) {
            item_menu_wait--;
        }
    }
    MarkMenuPart(128);
    switch (item_menu_step) {
    case STEP_TOP:
        DrawWindowHand(item_menu_cursors[STEP_TOP].column * 56 + 8, 12);
        break;
    case STEP_LIST:
        if (frame & 2) {
            DrawWindowHand(item_menu_cursors[STEP_TOP].column * 56 + 8, 12);
        }
        DrawWindowHand(LIST_HAND_X(STEP_LIST), item_menu_cursors[STEP_LIST].row * 16 + 60);
        number = PLACE_AT(STEP_LIST);
        if (savedGame.itemStock[number] != NO_ITEM) {
            DrawMenuTextLow(16, 35, GetKernelText(TEXTS_ITEMS, savedGame.itemStock[number] & ITEM_NUMBER, TEXT_HELP),
                          COLOUR_WHITE);
        }
        break;
    case STEP_MEMBER:
        if (frame & 2) {
            DrawWindowHand(item_menu_cursors[STEP_TOP].column * 56 + 8, 12);
        }
        number = PLACE_AT(STEP_LIST);
        if (savedGame.itemStock[number] != NO_ITEM) {
            DrawMenuTextLow(16, 35, GetKernelText(TEXTS_ITEMS, savedGame.itemStock[number] & ITEM_NUMBER, TEXT_HELP),
                          COLOUR_WHITE);
        }
        break;
    case STEP_KEY_ITEMS:
        if (frame & 2) {
            DrawWindowHand(item_menu_cursors[STEP_TOP].column * 56 + 8, 12);
        }
        DrawWindowHand(item_menu_cursors[STEP_KEY_ITEMS].column * 166 + 3, item_menu_cursors[STEP_KEY_ITEMS].row * 16 + 60);
        number = (item_menu_cursors[STEP_KEY_ITEMS].row + item_menu_cursors[STEP_KEY_ITEMS].firstRow) * 2
            + item_menu_cursors[STEP_KEY_ITEMS].column;
        if (key_item_list[number] != NO_KEY_ITEM) {
            DrawMenuTextLow(16, 35, GetKernelText(TEXTS_KEY_ITEMS, key_item_list[number], TEXT_HELP), COLOUR_WHITE);
        }
        break;
    case STEP_ARRANGE:
        if (frame & 2) {
            DrawWindowHand(item_menu_cursors[STEP_TOP].column * 56 + 8, 12);
        }
        DrawWindowHand(item_menu_windows[3].x - 18, item_menu_windows[3].y + 8 + item_menu_cursors[STEP_ARRANGE].row * 12);
        for (j = 0; j < 8; j++) {
            DrawLabelLow(item_menu_windows[3].x + 8, item_menu_windows[3].y + ARRANGE_Y + j * 12, item_menu_words[j + 3], COLOUR_WHITE);
        }
        SET_RECT(window, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 127, &window);
        DrawMenuWindowLow(&item_menu_windows[3]);
        break;
    case STEP_BY_HAND:
        if (frame & 2) {
            DrawWindowHand(item_menu_cursors[STEP_TOP].column * 56 + 8, 12);
        }
        number = PLACE_AT(STEP_BY_HAND);
        if (savedGame.itemStock[number] != NO_ITEM) {
            DrawMenuTextLow(16, 35, GetKernelText(TEXTS_ITEMS, savedGame.itemStock[number] & ITEM_NUMBER, TEXT_HELP),
                          COLOUR_WHITE);
        }
        break;
    }
    MarkMenuPart(8);
#ifndef JAPAN
    SET_RECT(window, 0, 0, 256, 256);
    DrawModeAdd(0, 1, 127, &window);
    if (item_menu_cursors[STEP_TOP].column != TOP_KEY_ITEMS) {
        for (j = 0; j < PARTY_SIZE; j++) {
            if (savedGame.partyMembers[j] != NOBODY) {
                DrawMemberSummaryLow(80, j * 56 + 59, j);
                DrawPartyPortraitLow(22, j * 56 + 54, 48, 48, 0, j * 48 + 56, 48, 48, j + 13, 0);
                SET_RECT(window, 0, 0, 256, 256);
                DrawModeAdd(0, 1, 127, &window);
            }
        }
        SetMenuRect(&area, 0, 50, 170, 171);
        DrawMenuWindowLow(&area);
    }
#endif
    for (i = 0; i < 3; i++) {
        DrawLabelLow(i * 56 + 34, 13, item_menu_words[i], COLOUR_WHITE);
    }
#ifdef JAPAN
    SET_RECT(window, 0, 0, 256, 256);
    DrawModeAdd(0, 1, 127, &window);
#endif
    SET_RECT(window, 0, 0, 364, 224);
    DrawAreaAdd(&menu_draw_envs[menu_picture], &window);
    if (item_menu_cursors[STEP_TOP].column != TOP_KEY_ITEMS) {
        if (item_menu_step == STEP_BY_HAND) {
            if (item_exchange_holding && frame & 2) {
                y = (item_exchange_place - item_menu_cursors[STEP_BY_HAND].firstRow) * 16 + item_menu_cursors[STEP_BY_HAND].rowStep * 4;
                if (y > -12 && y < 260) {
                    DrawWindowHand(HELD_HAND_X, y + 56);
                }
            }
            DrawWindowHand(LIST_HAND_X(STEP_BY_HAND), item_menu_cursors[STEP_BY_HAND].row * 16 + 60);
            which = STEP_BY_HAND;
        } else {
            which = STEP_LIST;
        }
        item_scroll_bar.visibleRows = 10;
        item_scroll_bar.totalRows = LIST_ROWS;
        item_scroll_bar.firstRow = item_menu_cursors[which].firstRow;
        item_scroll_bar.x = 352;
        item_scroll_bar.y = 53;
        item_scroll_bar.w = 10;
        item_scroll_bar.h = 165;
        DrawScrollBarLow(&item_scroll_bar);
        rows = 10;
        if (item_menu_cursors[which].scrollState) {
            rows = 11;
        }
        MarkMenuPart(9);
#ifdef JAPAN
        for (i = 0; i < rows; i++) {
            row = (item_menu_cursors[which].firstRow + i) * LIST_COLUMNS;
            for (k = 0; k < LIST_COLUMNS; k++) {
                if (savedGame.itemStock[row + k] != NO_ITEM) {
                    number = savedGame.itemStock[row + k] & ITEM_NUMBER;
                    colour = GetMenuItemRestrictions(number) & NOT_IN_MENU ? COLOUR_GREY : COLOUR_WHITE;
                    DrawMenuTextLow(k * 166 + 48, i * 16 + 58 + item_menu_cursors[which].rowStep * 4,
                                  GetKernelText(TEXTS_ITEMS, number, TEXT_NAME), colour);
                }
            }
        }
        for (i = 0; i < rows; i++) {
            row = (item_menu_cursors[which].firstRow + i) * LIST_COLUMNS;
            for (k = 0; k < LIST_COLUMNS; k++) {
                if (savedGame.itemStock[row + k] != NO_ITEM) {
                    number = savedGame.itemStock[row + k] & ITEM_NUMBER;
                    count = savedGame.itemStock[row + k] >> 9;
                    colour = GetMenuItemRestrictions(number) & NOT_IN_MENU ? COLOUR_GREY : COLOUR_WHITE;
                    DrawItemIconLow(k * 166 + 30, i * 16 + 56 + item_menu_cursors[which].rowStep * 4, number, 0);
                    DrawMenuSignLow(k * 166 + 141, i * 16 + 60 + item_menu_cursors[which].rowStep * 4, SIGN_COLON, colour);
                    DrawNumberLow(k * 166 + 142, i * 16 + 59 + item_menu_cursors[which].rowStep * 4, count, 3, colour);
                }
            }
        }
#else
        for (i = 0; i < rows; i++) {
            row = item_menu_cursors[which].firstRow + i;
            if (savedGame.itemStock[row] != NO_ITEM) {
                number = savedGame.itemStock[row] & ITEM_NUMBER;
                colour = GetMenuItemRestrictions(number) & NOT_IN_MENU ? COLOUR_GREY : COLOUR_WHITE;
                DrawMenuTextLow(214, i * 16 + 58 + item_menu_cursors[which].rowStep * 4,
                              GetKernelText(TEXTS_ITEMS, number, TEXT_NAME), colour);
            }
        }
        for (i = 0; i < rows; i++) {
            row = item_menu_cursors[which].firstRow + i;
            if (savedGame.itemStock[row] != NO_ITEM) {
                number = savedGame.itemStock[row] & ITEM_NUMBER;
                count = savedGame.itemStock[row] >> 9;
                colour = GetMenuItemRestrictions(number) & NOT_IN_MENU ? COLOUR_GREY : COLOUR_WHITE;
                DrawItemIconLow(196, i * 16 + 56 + item_menu_cursors[which].rowStep * 4, number, 0);
                DrawMenuSignLow(319, i * 16 + 60 + item_menu_cursors[which].rowStep * 4, SIGN_COLON, colour);
                DrawNumberLow(320, i * 16 + 59 + item_menu_cursors[which].rowStep * 4, count, 3, colour);
            }
        }
#endif
    } else {
        item_scroll_bar.visibleRows = 10;
        item_scroll_bar.totalRows = KEY_ITEM_ROWS;
        item_scroll_bar.firstRow = item_menu_cursors[STEP_KEY_ITEMS].firstRow;
        item_scroll_bar.x = 352;
        item_scroll_bar.y = 53;
        item_scroll_bar.w = 10;
        item_scroll_bar.h = 165;
        DrawScrollBarLow(&item_scroll_bar);
        MarkMenuPart(9);
        for (i = 0; i < 12; i++) {
            row = (item_menu_cursors[STEP_KEY_ITEMS].firstRow + i) * 2;
            for (k = 0; k < 2; k++) {
                number = row + k;
                if (key_item_list[number] != NO_KEY_ITEM) {
                    DrawMenuTextLow(k * 166 + 32, i * 16 + 58 + item_menu_cursors[STEP_KEY_ITEMS].rowStep * 4,
                                  GetKernelText(TEXTS_KEY_ITEMS, key_item_list[number], TEXT_NAME), COLOUR_WHITE);
                }
            }
        }
    }
    SET_RECT(window, 0, 53, 364, 165);
    DrawAreaAdd(&menu_draw_envs[menu_picture], &window);
    for (j = 0; j < 3; j++) {
        DrawMenuWindowLow(&item_menu_windows[j]);
    }
    if (!GetMenuTransition()) {
        MenuCursorMove(&item_menu_cursors[item_menu_step]);
        switch (item_menu_step) {
        case STEP_TOP:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayItemMenuSound(SOUND_CURSOR);
                switch (item_menu_cursors[STEP_TOP].column) {
                case TOP_USE:
                    item_menu_step = STEP_LIST;
                    break;
                case TOP_ARRANGE:
                    MenuCursorInit(&item_menu_cursors[STEP_ARRANGE], 0, 0, 1, 8, 0, 0, 1, 8, 0, 0, 0, 1, 0);
                    item_menu_step = STEP_ARRANGE;
                    break;
                case TOP_KEY_ITEMS:
                    MenuCursorInit(&item_menu_cursors[STEP_KEY_ITEMS], 0, 0, 2, 10, 0, 0, 2, KEY_ITEM_ROWS, 0, 0, 2, 0, 0);
                    item_menu_step = STEP_KEY_ITEMS;
                    break;
                }
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                PlayItemMenuSound(SOUND_BACK);
                StartMenuTransition(5, 0);
                SetMenuScreen(0);
            }
            break;
        case STEP_LIST:
            if (item_menu_cursors[STEP_LIST].scrollState == 0) {
                if (menu_pad_pressed & BUTTON_CIRCLE) {
                    number = PLACE_AT(STEP_LIST);
                    if (savedGame.itemStock[number] != NO_ITEM) {
                        number = savedGame.itemStock[number] & ITEM_NUMBER;
                        if (!(GetMenuItemRestrictions(number) & NOT_IN_MENU)) {
                            switch (number) {
#ifndef JAPAN
                            case 103:
                                /* sets Cait Sith and Vincent back to the start of level 1 */
                                PlayItemMenuSound(SOUND_USED);
                                savedGame.characterRecords[CAIT_SITH].level = 1;
                                savedGame.characterRecords[CAIT_SITH].character = CAIT_SITH;
                                savedGame.characterRecords[CAIT_SITH].limitLevel = 1;
                                savedGame.characterRecords[CAIT_SITH].limitGauge = 255;
                                savedGame.characterRecords[CAIT_SITH].exp = 0xFFFFFF;
                                savedGame.characterRecords[VINCENT].level = 1;
                                savedGame.characterRecords[VINCENT].character = VINCENT;
                                savedGame.characterRecords[VINCENT].limitLevel = 1;
                                savedGame.characterRecords[VINCENT].limitGauge = 255;
                                savedGame.characterRecords[VINCENT].exp = 0xFFFFFF;
                                break;
#endif
                            case ITEM_SAVE_CRYSTAL:
                                PlayItemMenuSound(SOUND_USED);
                                SAVED_SAVE_FLAGS |= 1;
                                StartMenuTransition(5, 0);
                                SetMenuScreen(0);
                                CloseMainMenu();
                                break;
                            default:
                                PlayItemMenuSound(SOUND_CURSOR);
                                item_menu_wait = PARTY_STEPS;
                                item_menu_step = STEP_MEMBER;
                                break;
                            }
                        } else {
                            PlayItemMenuSound(SOUND_WRONG);
                        }
                    } else {
                        PlayItemMenuSound(SOUND_WRONG);
                    }
                } else if (menu_pad_pressed & BUTTON_CROSS) {
                    PlayItemMenuSound(SOUND_BACK);
                    item_menu_step = STEP_TOP;
                }
            }
            break;
        case STEP_MEMBER:
            if (item_menu_wait == 0) {
                if (menu_pad_pressed & BUTTON_CIRCLE) {
                    number = savedGame.itemStock[PLACE_AT(STEP_LIST)] & ITEM_NUMBER;
                    who = savedGame.partyMembers[item_menu_cursors[STEP_MEMBER].row];
                    if (who == NOBODY && number != ITEM_MEGALIXIR && number != ITEM_TENT) {
                        PlayItemMenuSound(SOUND_WRONG);
                    } else {
                        switch (number) {
                        case ITEM_HYPER:
                            if (savedGame.characterRecords[who].statusFlags & STATUS_FURY) {
                                PlayItemMenuSound(SOUND_WRONG);
                                break;
                            }
                            if (savedGame.characterRecords[who].statusFlags & STATUS_SADNESS) {
                                savedGame.characterRecords[who].statusFlags &= ~STATUS_SADNESS;
                            } else {
                                savedGame.characterRecords[who].statusFlags |= STATUS_FURY;
                            }
                            PlayItemMenuSound(SOUND_USED);
                            TakeItem(number | ONE_ITEM);
                            if ((u16)FindItem(number) == NO_ITEM) {
                                item_menu_step = STEP_LIST;
                            }
                            break;
                        case ITEM_TRANQUILIZER:
                            if (savedGame.characterRecords[who].statusFlags & STATUS_FURY) {
                                savedGame.characterRecords[who].statusFlags &= ~STATUS_FURY;
                            } else {
                                if (savedGame.characterRecords[who].statusFlags & STATUS_SADNESS) {
                                    PlayItemMenuSound(SOUND_WRONG);
                                    break;
                                }
                                savedGame.characterRecords[who].statusFlags |= STATUS_SADNESS;
                            }
                            PlayItemMenuSound(SOUND_USED);
                            TakeItem(number | ONE_ITEM);
                            if ((u16)FindItem(number) == NO_ITEM) {
                                item_menu_step = STEP_LIST;
                            }
                            break;
                        case ITEM_FIRST_MANUAL:
                        case ITEM_FIRST_MANUAL + 1:
                        case ITEM_FIRST_MANUAL + 2:
                        case ITEM_FIRST_MANUAL + 3:
                        case ITEM_FIRST_MANUAL + 4:
                        case ITEM_FIRST_MANUAL + 5:
                        case ITEM_FIRST_MANUAL + 6:
                        case ITEM_FIRST_MANUAL + 7:
                            if (who == manual_owners[number - ITEM_FIRST_MANUAL]) {
                                if (KnowsAllLowerLimits(manual_owners[number - ITEM_FIRST_MANUAL])) {
                                    PlayItemMenuSound(SOUND_LEARNED);
                                    savedGame.characterRecords[manual_owners[number - ITEM_FIRST_MANUAL]].limitsLearned |= LAST_LIMIT;
                                    TakeItem(number | ONE_ITEM);
                                    if ((u16)FindItem(number) == NO_ITEM) {
                                        item_menu_step = STEP_LIST;
                                    }
                                    SetItemMessage(item_replies[(number - ITEM_FIRST_MANUAL) * REPLIES_EACH + REPLY_LEARNED]);
                                    OpenMenuMessage(item_menu_message, COLOUR_WHITE);
                                } else {
                                    SetItemMessage(item_replies[(number - ITEM_FIRST_MANUAL) * REPLIES_EACH + REPLY_TOO_EARLY]);
                                    OpenMenuMessage(item_menu_message, COLOUR_WHITE);
                                    PlayItemMenuSound(SOUND_WRONG);
                                }
                            } else if (who == CAIT_SITH) {
                                SetItemMessage(item_replies[REPLY_CAIT_SITH]);
                                OpenMenuMessage(item_menu_message, COLOUR_WHITE);
                                PlayItemMenuSound(SOUND_WRONG);
                            } else {
                                SetItemMessage(item_replies[(who < CAIT_SITH ? who : who - 1) * REPLIES_EACH + REPLY_NOT_HIS]);
                                OpenMenuMessage(item_menu_message, COLOUR_WHITE);
                                PlayItemMenuSound(SOUND_WRONG);
                            }
                            break;
                        case ITEM_FIRST_SOURCE:
                        case ITEM_FIRST_SOURCE + 1:
                        case ITEM_FIRST_SOURCE + 2:
                        case ITEM_FIRST_SOURCE + 3:
                        case ITEM_FIRST_SOURCE + 4:
                        case ITEM_FIRST_SOURCE + 5:
                            switch (number - ITEM_FIRST_SOURCE) {
                            case 0:
                                if (savedGame.characterRecords[who].strengthBonus < 255) {
                                    savedGame.characterRecords[who].strengthBonus++;
                                } else {
                                    PlayItemMenuSound(SOUND_WRONG);
                                    goto sourceDone;
                                }
                                break;
                            case 1:
                                if (savedGame.characterRecords[who].vitalityBonus < 255) {
                                    savedGame.characterRecords[who].vitalityBonus++;
                                } else {
                                    PlayItemMenuSound(SOUND_WRONG);
                                    goto sourceDone;
                                }
                                break;
                            case 2:
                                if (savedGame.characterRecords[who].magicBonus < 255) {
                                    savedGame.characterRecords[who].magicBonus++;
                                } else {
                                    PlayItemMenuSound(SOUND_WRONG);
                                    goto sourceDone;
                                }
                                break;
                            case 3:
                                if (savedGame.characterRecords[who].spiritBonus < 255) {
                                    savedGame.characterRecords[who].spiritBonus++;
                                } else {
                                    PlayItemMenuSound(SOUND_WRONG);
                                    goto sourceDone;
                                }
                                break;
                            case 4:
                                if (savedGame.characterRecords[who].dexterityBonus < 255) {
                                    savedGame.characterRecords[who].dexterityBonus++;
                                } else {
                                    PlayItemMenuSound(SOUND_WRONG);
                                    goto sourceDone;
                                }
                                break;
                            case 5:
                                if (savedGame.characterRecords[who].luckBonus < 255) {
                                    savedGame.characterRecords[who].luckBonus++;
                                } else {
                                    PlayItemMenuSound(SOUND_WRONG);
                                    goto sourceDone;
                                }
                                break;
                            }
                            PlayItemMenuSound(SOUND_USED);
                            ComputeMemberStats(item_menu_cursors[STEP_MEMBER].row);
                            UpdateCharacterStats(item_menu_cursors[STEP_MEMBER].row);
                            TakeItem(number | ONE_ITEM);
                            if ((u16)FindItem(number) == NO_ITEM) {
                                item_menu_step = STEP_LIST;
                            }
                        sourceDone:
                            break;
                        case ITEM_POTION:
                            if (MemberHasFullHp(item_menu_cursors[STEP_MEMBER].row) || !memberBattleRecords[item_menu_cursors[STEP_MEMBER].row].hp) {
                                PlayItemMenuSound(SOUND_WRONG);
                                break;
                            }
                            PlayItemMenuSound(SOUND_USED);
                            HealMemberHp(item_menu_cursors[STEP_MEMBER].row, 100);
                            TakeItem(number | ONE_ITEM);
                            if ((u16)FindItem(number) == NO_ITEM) {
                                item_menu_step = STEP_LIST;
                            }
                            break;
                        case ITEM_HI_POTION:
                            if (MemberHasFullHp(item_menu_cursors[STEP_MEMBER].row) || !memberBattleRecords[item_menu_cursors[STEP_MEMBER].row].hp) {
                                PlayItemMenuSound(SOUND_WRONG);
                                break;
                            }
                            PlayItemMenuSound(SOUND_USED);
                            HealMemberHp(item_menu_cursors[STEP_MEMBER].row, 500);
                            TakeItem(number | ONE_ITEM);
                            if ((u16)FindItem(number) == NO_ITEM) {
                                item_menu_step = STEP_LIST;
                            }
                            break;
                        case ITEM_ETHER:
                            if (MemberHasFullMp(item_menu_cursors[STEP_MEMBER].row) || !memberBattleRecords[item_menu_cursors[STEP_MEMBER].row].hp) {
                                PlayItemMenuSound(SOUND_WRONG);
                                break;
                            }
                            PlayItemMenuSound(SOUND_USED);
                            HealMemberMp(item_menu_cursors[STEP_MEMBER].row, 100);
                            TakeItem(number | ONE_ITEM);
                            if ((u16)FindItem(number) == NO_ITEM) {
                                item_menu_step = STEP_LIST;
                            }
                            break;
                        case ITEM_TURBO_ETHER:
                            if (MemberHasFullMp(item_menu_cursors[STEP_MEMBER].row) || !memberBattleRecords[item_menu_cursors[STEP_MEMBER].row].hp) {
                                PlayItemMenuSound(SOUND_WRONG);
                                break;
                            }
                            PlayItemMenuSound(SOUND_USED);
                            HealMemberMp(item_menu_cursors[STEP_MEMBER].row, ALL_POINTS);
                            TakeItem(number | ONE_ITEM);
                            if ((u16)FindItem(number) == NO_ITEM) {
                                item_menu_step = STEP_LIST;
                            }
                            break;
                        case ITEM_PHOENIX_DOWN:
                            if (memberBattleRecords[item_menu_cursors[STEP_MEMBER].row].hp) {
                                PlayItemMenuSound(SOUND_WRONG);
                                break;
                            }
                            PlayItemMenuSound(SOUND_USED);
                            HealMemberHp(item_menu_cursors[STEP_MEMBER].row, memberBattleRecords[item_menu_cursors[STEP_MEMBER].row].maxHp / 4);
                            TakeItem(number | ONE_ITEM);
                            if ((u16)FindItem(number) == NO_ITEM) {
                                item_menu_step = STEP_LIST;
                            }
                            break;
                        case ITEM_TENT:
                            for (j = 0, needed = 0; j < PARTY_SIZE; j++) {
                                if (savedGame.partyMembers[j] != NOBODY && (!MemberHasFullHp(j) || !MemberHasFullMp(j))) {
                                    needed = 1;
                                }
                            }
                            if (needed) {
                                for (j = 0; j < PARTY_SIZE; j++) {
                                    if (!memberBattleRecords[j].hp || savedGame.partyMembers[j] == NOBODY) {
                                        continue;
                                    }
                                    HealMemberHp(j, ALL_POINTS);
                                    HealMemberMp(j, ALL_POINTS);
                                }
                                PlayItemMenuSound(SOUND_USED);
                                TakeItem(number | ONE_ITEM);
                                if ((u16)FindItem(number) == NO_ITEM) {
                                    item_menu_step = STEP_LIST;
                                }
                            } else {
                                PlayItemMenuSound(SOUND_WRONG);
                            }
                            break;
                        case ITEM_X_POTION:
                            if (MemberHasFullHp(item_menu_cursors[STEP_MEMBER].row) || !memberBattleRecords[item_menu_cursors[STEP_MEMBER].row].hp) {
                                PlayItemMenuSound(SOUND_WRONG);
                                break;
                            }
                            PlayItemMenuSound(SOUND_USED);
                            HealMemberHp(item_menu_cursors[STEP_MEMBER].row, ALL_POINTS);
                            TakeItem(number | ONE_ITEM);
                            if ((u16)FindItem(number) == NO_ITEM) {
                                item_menu_step = STEP_LIST;
                            }
                            break;
                        case ITEM_ELIXIR:
                            if ((MemberHasFullHp(item_menu_cursors[STEP_MEMBER].row) && MemberHasFullMp(item_menu_cursors[STEP_MEMBER].row))
                                || !memberBattleRecords[item_menu_cursors[STEP_MEMBER].row].hp) {
                                PlayItemMenuSound(SOUND_WRONG);
                                break;
                            }
                            PlayItemMenuSound(SOUND_USED);
                            HealMemberHp(item_menu_cursors[STEP_MEMBER].row, ALL_POINTS);
                            HealMemberMp(item_menu_cursors[STEP_MEMBER].row, ALL_POINTS);
                            TakeItem(number | ONE_ITEM);
                            if ((u16)FindItem(number) == NO_ITEM) {
                                item_menu_step = STEP_LIST;
                            }
                            break;
                        case ITEM_MEGALIXIR:
                            for (j = 0, needed = 0; j < PARTY_SIZE; j++) {
                                if (savedGame.partyMembers[j] != NOBODY && (!MemberHasFullHp(j) || !MemberHasFullMp(j))) {
                                    needed = 1;
                                }
                            }
                            if (needed) {
                                for (j = 0; j < PARTY_SIZE; j++) {
                                    if (!memberBattleRecords[j].hp || savedGame.partyMembers[j] == NOBODY) {
                                        continue;
                                    }
                                    HealMemberHp(j, ALL_POINTS);
                                    HealMemberMp(j, ALL_POINTS);
                                }
                                PlayItemMenuSound(SOUND_USED);
                                TakeItem(number | ONE_ITEM);
                                if ((u16)FindItem(number) == NO_ITEM) {
                                    item_menu_step = STEP_LIST;
                                }
                            } else {
                                PlayItemMenuSound(SOUND_WRONG);
                            }
                            break;
                        }
                    }
                } else if (menu_pad_pressed & BUTTON_CROSS) {
                    PlayItemMenuSound(SOUND_BACK);
                    item_menu_step = STEP_LIST;
                }
            }
            break;
        case STEP_KEY_ITEMS:
            if (menu_pad_pressed & BUTTON_CROSS) {
                PlayItemMenuSound(SOUND_BACK);
                item_menu_step = STEP_TOP;
            }
            break;
        case STEP_ARRANGE:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayItemMenuSound(SOUND_CURSOR);
                if (item_menu_cursors[STEP_ARRANGE].row == 0) {
                    MenuCursorInit(&item_menu_cursors[STEP_BY_HAND], 0, 0, LIST_COLUMNS, 10, 0, 0, LIST_COLUMNS, LIST_ROWS, 0, 0, LIST_WRAP, 0, 0);
                    item_exchange_holding = 0;
                    item_exchange_column = 0;
                    item_exchange_place = 0;
                    item_menu_step = STEP_BY_HAND;
                } else {
                    SortItemStock(item_menu_cursors[STEP_ARRANGE].row);
                    item_menu_step = STEP_TOP;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                PlayItemMenuSound(SOUND_BACK);
                item_menu_step = STEP_TOP;
            }
            break;
        case STEP_BY_HAND:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                switch (item_exchange_holding) {
                case 0:
                    PlayItemMenuSound(SOUND_CURSOR);
                    item_exchange_column = item_menu_cursors[STEP_BY_HAND].column;
                    item_exchange_place = item_menu_cursors[STEP_BY_HAND].row + item_menu_cursors[STEP_BY_HAND].firstRow;
                    item_exchange_holding++;
                    break;
                case 1:
                    PlayItemMenuSound(SOUND_CURSOR);
                    kept = savedGame.itemStock[HELD_PLACE];
                    savedGame.itemStock[HELD_PLACE] = savedGame.itemStock[LIST_PLACE];
                    savedGame.itemStock[LIST_PLACE] = kept;
                    item_exchange_holding = 0;
                    break;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                PlayItemMenuSound(SOUND_BACK);
                item_menu_step = STEP_TOP;
            }
            break;
        }
    }
}
