/* What stands in the windows of the battle menu: the commands, the lists of items, limits, magic, summons and
 * enemy skills with the costs beside them, the coins, the values beside the choice of a target and the commands
 * of a manipulated enemy. */
#include "command_windows.h"

#define COMMAND_CHANGES_COLOUR 20       /* the limit break */
#define COMMAND_CHANGES_NAME 7          /* it blinks with the one after it */
#define COMMAND_LINES 4
#define LIMIT_SIGNS 4
#define MOST_LETTERS 32
#define COMMAND_WIDTH 44
#define NOT_COUNTED 0xFF                /* a line can be used without end */
#define COSTS_X 264
#define SIGN_ARROW 128, 8, 8, 8         /* where the arrow for all targets is on the sheet, and its size */
#define SIGN_ALL 120, 16, 8, 10         /* the two pictures of the Japanese release before the costs */
#define SIGN_FOUR_TIMES 112, 16, 8, 10
#define SHOWN_STATUSES ~0x633803        /* those that have a name here */
#define STATUS_NAMES 27

/* Where the names stand, for the letters of each release. */
#ifdef JAPAN
#define MAGIC_X 24
#define MAGIC_ARROW_X 68
#define LIMITS_WIDTH 101
#define VALUES_X 91                     /* the values beside the choice of a target, */
#define VALUES_TITLE_X 95
#define STATUSES_X 80                   /* the statuses */
#define STATUSES_TITLE_X 80
#else
#define MAGIC_X 21
#define MAGIC_ARROW_X 73
#define LIMITS_WIDTH 130
#define VALUES_X 123
#define VALUES_TITLE_X 127
#define STATUSES_X 102
#define STATUSES_TITLE_X 98
#endif

/* The second column stands a little further right. */
#define COMMAND_X(column) ((column) * COMMAND_WIDTH + 6 + ((column) ? 8 : 0))

#define NAME_OF(member) character_records[characterRecordNumbers[party_members[member]]].name

/*
 * @routine battle 800E2C6C DrawBattleCommandsLow
 * WHAT IT DOES: Draws the commands of the member that has the turn.
 * HOW: Not while one of the larger lists is open. Four rows to a column. The limit break runs through all
 *      colours, letter by letter, and one command blinks between two names. An arrow behind the name says that
 *      the command is aimed at all. In the Japanese release the commands are in the small signs, the limit break has
 *      always four, and the arrow has a fixed place.
 * Entry: nothing. Exit: nothing.
 */
void DrawBattleCommandsLow(void)
{
    s32 x;
    s32 row;
    s32 column;
    s32 width;
    s32 letter;
    s32 line;
    u8 *text;
    s32 colour;
    Member *members;

    members = memberBattleRecords;
    if (GetBattleWindowState(WINDOW_ITEMS) != WINDOW_RUNS && GetBattleWindowState(WINDOW_MAGIC) != WINDOW_RUNS
        && GetBattleWindowState(WINDOW_ENEMY_SKILLS) != WINDOW_RUNS && GetBattleWindowState(WINDOW_SUMMONS) != WINDOW_RUNS
        && GetBattleWindowState(WINDOW_TIFA_REELS) != WINDOW_RUNS && GetBattleWindowState(WINDOW_CAIT_SLOTS) != WINDOW_RUNS) {
        for (column = 0; column < members[commandMember].commandColumns; column++) {
            for (row = 0; row < COMMAND_LINES; row++) {
#ifndef JAPAN
                x = COMMAND_X(column);
#endif
                line = column * COMMAND_LINES + row;
                if (members[commandMember].commands[line].id != NOBODY) {
                    colour = members[commandMember].commands[line].lock & LINE_REFUSED ? COLOUR_GREY : COLOUR_WHITE;
                    if (members[commandMember].commands[line].id == COMMAND_CHANGES_COLOUR) {
                        text = GetKernelText(TEXTS_COMMANDS, members[commandMember].commands[line].id, TEXT_NAME);
#ifdef JAPAN
                        for (letter = 0; letter < LIMIT_SIGNS; letter++) {
                            DrawMenuSignLow(COMMAND_X(column) + letter * 8, row * 12 + 7, text[letter],
                                            (battleMenuFrame >> 1) - letter & 7);
                        }
#else
                        for (letter = 0; letter < MOST_LETTERS; letter++) {
                            if (text[letter] == TEXT_END) {
                                break;
                            }
                            x = DrawMenuLetterLow(x, row * 12 + 5, (battleMenuFrame >> 1) - letter & 7, text[letter]);
                        }
                        DrawModeAdd(0, 1, PAGE(1, 896), NULL);
#endif
                    } else if (members[commandMember].commands[line].id == COMMAND_CHANGES_NAME) {
                        if (battleMenuFrame & 0x40) {
                            DrawMenuTitleLow(COMMAND_X(column), row * 12 + 5,
                                          GetKernelText(TEXTS_COMMANDS, members[commandMember].commands[line].id,
                                                        TEXT_NAME), colour);
                        } else {
                            DrawMenuTitleLow(COMMAND_X(column), row * 12 + 5,
                                          GetKernelText(TEXTS_COMMANDS, COMMAND_CHANGES_NAME + 1, TEXT_NAME), colour);
                        }
                    } else {
                        DrawMenuTitleLow(COMMAND_X(column), row * 12 + 5,
                                      GetKernelText(TEXTS_COMMANDS, members[commandMember].commands[line].id, TEXT_NAME),
                                      colour);
#ifndef JAPAN
                        width = GetTextWidthLow(GetKernelText(TEXTS_COMMANDS, members[commandMember].commands[line].id,
                                                            TEXT_NAME));
#endif
                    }
                    if (members[commandMember].commands[line].lock & LINE_FOR_ALL) {
#ifdef JAPAN
                        DrawMenuSpriteLow(COMMAND_X(column) + 32, row * 12 + 7, SIGN_ARROW, 2, 0);
#else
                        DrawMenuSpriteLow(COMMAND_X(column) + width - 2, row * 12 + 7, SIGN_ARROW, 2, 0);
                        DrawModeAdd(0, 1, PAGE(1, 960), NULL);
#endif
                    }
                }
            }
        }
    }
}

/*
 * @routine battle 800E3088 DrawBattleItemsLow
 * WHAT IT DOES: Draws the item list.
 * HOW: Three rows, four while the list moves on. An item that is not for use, or not for throwing when that is
 *      asked, stands in grey. First the pictures and numbers, then the names, so that each kind needs its page
 *      only once. A bar stands beside a list that is longer than the window. In the Japanese release the items stand in
 *      two columns.
 * Entry: commandMenuKind says what the items are for. Exit: nothing.
 */
void DrawBattleItemsLow(void)
{
    s32 entry;
    ScrollBar bar;
    s16 rows;
    s16 first;
    s16 shift;
    s16 row;
    s32 colour;
    BattleItem *items;
    MenuCursor *cursor;
#ifdef JAPAN
    s32 column;
#endif

    items = battleItems;
    cursor = &battleMenuCursors[commandMember][CURSOR_ITEMS];
    if (battleItemRows[0] > 3) {
        bar.visibleRows = 3;
        bar.totalRows = ITEM_ROWS;
        bar.firstRow = cursor->firstRow;
        bar.x = 307;
        bar.y = 3;
        bar.w = 10;
        bar.h = 50;
        DrawScrollBarLow(&bar);
    }
    shift = cursor->rowStep * 4;
    first = cursor->firstRow * ITEM_COLUMNS;
    if (shift) {
        rows = 4;
    } else {
        rows = 3;
    }
#ifdef JAPAN
    for (row = 0; row < rows; row++) {
        for (column = 0; column < ITEM_COLUMNS; column++) {
            entry = column + first + row * ITEM_COLUMNS;
            if (commandMenuKind == OPENS_ITEMS || commandMenuKind == OPENS_ITEMS_TWICE) {
                colour = items[entry].restrictions & 2 ? COLOUR_GREY : COLOUR_WHITE;
            } else {
                colour = items[entry].restrictions & 8 ? COLOUR_GREY : COLOUR_WHITE;
            }
            if (items[entry].item != NOTHING) {
                DrawBattleItemIconLow(column * 154 + 22, shift + 4 + row * 16, items[entry].item, 0);
                DrawMenuSignLow(column * 154 + 128, shift + 8 + row * 16, SIGN_TIMES, colour);
                DrawNumberLow(column * 154 + 134, shift + 8 + row * 16, items[entry].count, 2, colour);
            }
        }
    }
    DrawModeAdd(0, 1, PAGE(1, 960), NULL);
    MarkMenuPart(8);
    for (row = 0; row < rows; row++) {
        for (column = 0; column < ITEM_COLUMNS; column++) {
            entry = column + first + row * ITEM_COLUMNS;
            if (commandMenuKind == OPENS_ITEMS || commandMenuKind == OPENS_ITEMS_TWICE) {
                colour = items[entry].restrictions & 2 ? COLOUR_GREY : COLOUR_WHITE;
            } else {
                colour = items[entry].restrictions & 8 ? COLOUR_GREY : COLOUR_WHITE;
            }
            if (items[entry].item != NOTHING) {
                DrawMenuTextLow(column * 154 + 40, shift + 6 + row * 16,
                              GetKernelText(TEXTS_ITEMS, items[entry].item, TEXT_NAME), colour);
            }
        }
    }
#else
    for (row = 0; row < rows; row++) {
        entry = first + row;
        if (commandMenuKind == OPENS_ITEMS || commandMenuKind == OPENS_ITEMS_TWICE) {
            colour = items[entry].restrictions & 2 ? COLOUR_GREY : COLOUR_WHITE;
        } else {
            colour = items[entry].restrictions & 8 ? COLOUR_GREY : COLOUR_WHITE;
        }
        if (items[entry].item != NOTHING) {
            DrawBattleItemIconLow(47, shift + 4 + row * 16, items[entry].item, 0);
            DrawMenuSignLow(183, shift + 8 + row * 16, SIGN_TIMES, colour);
            DrawNumberLow(189, shift + 8 + row * 16, items[entry].count, 2, colour);
        }
    }
    DrawModeAdd(0, 1, PAGE(1, 960), NULL);
    MarkMenuPart(8);
    for (row = 0; row < rows; row++) {
        entry = first + row;
        if (commandMenuKind == OPENS_ITEMS || commandMenuKind == OPENS_ITEMS_TWICE) {
            colour = items[entry].restrictions & 2 ? COLOUR_GREY : COLOUR_WHITE;
        } else {
            colour = items[entry].restrictions & 8 ? COLOUR_GREY : COLOUR_WHITE;
        }
        if (items[entry].item != NOTHING) {
            DrawMenuTextLow(65, shift + 6 + row * 16, GetKernelText(TEXTS_ITEMS, items[entry].item, TEXT_NAME),
                          colour);
        }
    }
#endif
    LimitDrawingToBattleWindow(WINDOW_ITEMS);
}

/*
 * @routine battle 800E33A0 DrawBattleLimitsLow
 * WHAT IT DOES: Draws the limit breaks of a member in their window.
 * HOW: The names, the title with the limit level, and a red shade behind them.
 * Entry: limitMember is the member, limitBreakCount how many limits there are. Exit: nothing.
 */
void DrawBattleLimitsLow(void)
{
    RECT area;
    s16 i;
    Limits *limits;

    if (party_members[limitMember] != NOBODY) {
        limits = &memberBattleRecords[limitMember].limits;
        MarkMenuPart(8);
        for (i = 0; i < limitBreakCount; i++) {
            DrawMenuTextLow(8, i * 15 + 10, GetKernelText(TEXTS_LIMITS, limits->ids[i], TEXT_NAME), COLOUR_WHITE);
        }
        DrawMenuSpriteLow(5, 4, 56, 0, 24, 6, 1, 0);
        DrawMenuSpriteLow(34, 4, 200, 24, 26, 6, 1, 0);
        DrawMenuSpriteLow(60, 2, limitLevelPictures[character_records[characterRecordNumbers[party_members[limitMember]]].limitLevel], 16, 8, 8, 1, 0);
        SetTile(&limitGlowBoxes[battle_frame_side]);
        SetSemiTrans(&limitGlowBoxes[battle_frame_side], 1);
        SET_XY(&limitGlowBoxes[battle_frame_side], 3, 3);
        SET_SIZE(&limitGlowBoxes[battle_frame_side], LIMITS_WIDTH, limitGlowHeights[limitBreakCount] - 6);
        SET_RGB(&limitGlowBoxes[battle_frame_side], 144, 0, 0);
        AddPrim(menu_draw_list, &limitGlowBoxes[battle_frame_side]);
        SET_RECT(area, 0, 0, 256, 256);
        DrawModeAdd(0, 1, PAGE(1, 960), &area);
    }
}

/*
 * @routine battle 800E368C DrawBattleMpCostLow
 * WHAT IT DOES: Draws what the line under the cursor costs, beside a list of spells.
 * HOW: The MP it takes and the MP the member has. Below, how often it can still be aimed at all and how often it
 *      can be cast four times; a sign stands for a number without end. Enemy skills have neither. The words before the
 *      numbers are the names of two commands. The Japanese release has small pictures there, and for how often a summon can
 *      be aimed at all the name of command 0.
 * Entry: the place, the list: 0 magic, 1 summons, 2 enemy skills. Exit: nothing.
 */
void DrawBattleMpCostLow(s32 x, s32 y, s32 list)
{
    s32 entry;
    SpellLine *lines;
#ifndef JAPAN
    RECT unused;
#endif

    DrawMenuSpriteLow(x + 3, y, 0, 16, 40, 16, 1, 0);
    switch (list) {
    case 0:
        lines = memberBattleRecords[commandMember].spells;
        entry = battleMenuCursors[commandMember][CURSOR_MAGIC].column + battleMenuCursors[commandMember][CURSOR_MAGIC].row * 3
                + battleMenuCursors[commandMember][CURSOR_MAGIC].firstRow * 3;
        if (lines[entry].id != NOBODY && lines[entry].uses) {
#ifdef JAPAN
            DrawMenuSpriteLow(x + 11, y + 42, SIGN_ALL, 7, 0);
#else
            DrawModeAdd(0, 1, PAGE(1, 960), NULL);
            DrawMenuTextLow(x - 5, y + 39, GetKernelText(TEXTS_COMMANDS, 14, TEXT_NAME), COLOUR_WHITE);
#endif
        }
        break;
    case 1:
        lines = &memberBattleRecords[commandMember].spells[FIRST_SUMMON];
        entry = battleMenuCursors[commandMember][CURSOR_SUMMONS].column
                + battleMenuCursors[commandMember][CURSOR_SUMMONS].row * SUMMON_COLUMNS
                + battleMenuCursors[commandMember][CURSOR_SUMMONS].firstRow * SUMMON_COLUMNS;
#ifdef JAPAN
        if (lines[entry].id != NOBODY && lines[entry].uses) {
            DrawMenuSignsLow(x + 3, y + 42, GetKernelText(TEXTS_COMMANDS, 0, TEXT_NAME), COLOUR_WHITE);
        }
#endif
        break;
    case 2:
        lines = &memberBattleRecords[commandMember].spells[FIRST_ENEMY_SKILL];
        entry = battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].column
                + battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].row * 2
                + battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].firstRow * 2;
        break;
    }
    if (lines[entry].id != NOBODY) {
        if (list != 2) {
            if (lines[entry].quadraUses) {
#ifndef JAPAN
                DrawModeAdd(0, 1, PAGE(1, 960), NULL);
                DrawMenuTextLow(x - 5, y + 28, GetKernelText(TEXTS_COMMANDS, 15, TEXT_NAME), COLOUR_WHITE);
#endif
                if (lines[entry].quadraUses != NOT_COUNTED) {
                    DrawNumberLow(x + 19, y + 30, lines[entry].quadraUses, 2, COLOUR_WHITE, 0);
                } else {
                    DrawMenuSpriteLow(x + 19, y + 30, 144, 96, 16, 8, 6, 0);
                }
                DrawMenuSpriteLow(x + 35, y + 30, 120, 8, 8, 8, 7, 0);
#ifdef JAPAN
                DrawMenuSpriteLow(x + 11, y + 30, SIGN_FOUR_TIMES, 7, 0);
#endif
            }
            if (lines[entry].uses) {
                if (lines[entry].uses != NOT_COUNTED) {
                    DrawNumberLow(x + 19, y + 42, lines[entry].uses, 2, COLOUR_WHITE, 0);
                } else {
                    DrawMenuSpriteLow(x + 19, y + 42, 144, 96, 16, 8, 6, 0);
                }
                DrawMenuSpriteLow(x + 35, y + 42, 120, 8, 8, 8, 7, 0);
            }
        }
        DrawNumberLow(x, y + 18, lines[entry].mpCost, 3, COLOUR_WHITE);
    }
    DrawNumberLow(x + 25, y + 18, memberBattleRecords[commandMember].mp, 3, COLOUR_WHITE);
    DrawMenuSpriteLow(x + 21, y + 18, 216, 0, 4, 8, 1, 0);
}

/*
 * @routine battle 800E3B64 DrawBattleMagicLow
 * WHAT IT DOES: Draws the magic list of the member that has the turn.
 * HOW: Three columns, three rows, four while the list moves on. A spell that cannot be cast stands in grey; an
 *      arrow says that it can be aimed at all. The cost beside it.
 * Entry: nothing. Exit: nothing.
 */
void DrawBattleMagicLow(void)
{
    s16 shift;
    s16 first;
    s16 rows;
    SpellLine *spells;
    ScrollBar bar;
    s32 column;
    s16 row;
    MenuCursor *cursor;

    spells = memberBattleRecords[commandMember].spells;
    cursor = &battleMenuCursors[commandMember][CURSOR_MAGIC];
    bar.visibleRows = 3;
    bar.totalRows = 18;
    bar.firstRow = cursor->firstRow;
    bar.x = 238;
    bar.y = 3;
    bar.w = 10;
    bar.h = 50;
    DrawScrollBarLow(&bar);
    shift = cursor->rowStep * 4;
    first = cursor->firstRow * 3;
    MarkMenuPart(4);
    if (shift) {
        rows = 4;
    } else {
        rows = 3;
    }
    for (row = 0; row < rows; row++) {
        for (column = 0; column < 3; column++) {
            if (spells[column + first + row * 3].id != NOBODY) {
                DrawMenuTextLow(column * 78 + MAGIC_X, shift + 6 + row * 16,
                              GetKernelText(TEXTS_ATTACKS, spells[column + first + row * 3].id, TEXT_NAME),
                              spells[column + first + row * 3].lock & LINE_REFUSED ? COLOUR_GREY : COLOUR_WHITE);
            }
        }
    }
    for (row = 0; row < rows; row++) {
        for (column = 0; column < 3; column++) {
            if (spells[column + first + row * 3].id != NOBODY
                && spells[column + first + row * 3].lock & LINE_FOR_ALL) {
                DrawMenuSpriteLow(column * 78 + MAGIC_ARROW_X, shift + 8 + row * 16, SIGN_ARROW, 2, 0);
            }
        }
    }
    DrawBattleMpCostLow(COSTS_X, 0, 0);
    LimitDrawingToBattleWindow(WINDOW_MAGIC);
}

/*
 * @routine battle 800E3E10 DrawBattleSummonsLow
 * WHAT IT DOES: Draws the summon list of the member that has the turn.
 * HOW: As the magic, in one column, in the Japanese release in two.
 * Entry: nothing. Exit: nothing.
 */
void DrawBattleSummonsLow(void)
{
    s16 first;
    s16 rows;
    SpellLine *summons;
    ScrollBar bar;
#ifdef JAPAN
    s32 column;
#endif
    s16 row;
    MenuCursor *cursor;
    s16 shift;

    summons = &memberBattleRecords[commandMember].spells[FIRST_SUMMON];
    cursor = &battleMenuCursors[commandMember][CURSOR_SUMMONS];
    bar.visibleRows = 3;
    bar.totalRows = 16 / SUMMON_COLUMNS;
    bar.firstRow = cursor->firstRow;
    bar.x = 238;
    bar.y = 3;
    bar.w = 10;
    bar.h = 50;
    DrawScrollBarLow(&bar);
    shift = cursor->rowStep * 4;
    first = cursor->firstRow * SUMMON_COLUMNS;
    MarkMenuPart(9);
    if (shift) {
        rows = 4;
    } else {
        rows = 3;
    }
    for (row = 0; row < rows; row++) {
#ifdef JAPAN
        for (column = 0; column < SUMMON_COLUMNS; column++) {
            if (summons[column + first + row * SUMMON_COLUMNS].id != NOBODY) {
                DrawMenuTextLow(column * 120 + 24, shift + 6 + row * 16,
                              GetKernelText(TEXTS_SUMMONS, summons[column + first + row * SUMMON_COLUMNS].id, TEXT_NAME),
                              summons[column + first + row * SUMMON_COLUMNS].lock & LINE_REFUSED ? COLOUR_GREY : COLOUR_WHITE);
            }
        }
#else
        if (summons[first + row].id != NOBODY) {
            DrawMenuTextLow(56, shift + 6 + row * 16, GetKernelText(TEXTS_SUMMONS, summons[first + row].id, TEXT_NAME),
                          summons[first + row].lock & LINE_REFUSED ? COLOUR_GREY : COLOUR_WHITE);
        }
#endif
    }
    DrawModeAdd(0, 1, PAGE(1, 896), NULL);
    DrawBattleMpCostLow(COSTS_X, 0, 1);
    LimitDrawingToBattleWindow(WINDOW_SUMMONS);
}

/*
 * @routine battle 800E3FB4 DrawBattleEnemySkillsLow
 * WHAT IT DOES: Draws the enemy skill list of the member that has the turn.
 * HOW: As the magic, in two columns.
 * Entry: nothing. Exit: nothing.
 */
void DrawBattleEnemySkillsLow(void)
{
    s16 first;
    s16 rows;
    SpellLine *skills;
    ScrollBar bar;
    s32 column;
    s16 row;
    MenuCursor *cursor;
    s16 shift;

    skills = &memberBattleRecords[commandMember].spells[FIRST_ENEMY_SKILL];
    cursor = &battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS];
    bar.visibleRows = 3;
    bar.totalRows = 12;
    bar.firstRow = cursor->firstRow;
    bar.x = 238;
    bar.y = 3;
    bar.w = 10;
    bar.h = 50;
    DrawScrollBarLow(&bar);
    shift = cursor->rowStep * 4;
    first = cursor->firstRow * 2;
    if (shift) {
        rows = 4;
    } else {
        rows = 3;
    }
    for (row = 0; row < rows; row++) {
        for (column = 0; column < 2; column++) {
            if (skills[column + first + row * 2].id != NOBODY) {
                DrawMenuTextLow(column * 120 + 24, shift + 6 + row * 16,
                              GetKernelText(TEXTS_ENEMY_SKILLS, skills[column + first + row * 2].id, TEXT_NAME),
                              skills[column + first + row * 2].lock & LINE_REFUSED ? COLOUR_GREY : COLOUR_WHITE);
            }
        }
    }
    DrawModeAdd(0, 1, PAGE(1, 896), NULL);
    DrawBattleMpCostLow(COSTS_X, 0, 2);
    LimitDrawingToBattleWindow(WINDOW_ENEMY_SKILLS);
}

/*
 * @routine battle 800E4180 DrawBattleCoinWindowLow
 * WHAT IT DOES: Draws the window in which gil to throw is counted.
 * HOW: What is thrown, what is left and what the party has. Behind them a sheet with a pattern that slides with
 *      the pictures.
 * Entry: gilToThrow is the amount. Exit: nothing.
 */
void DrawBattleCoinWindowLow(void)
{
    RECT area;

    DrawMenuTextLow(10, 6, coinWindowTitle, COLOUR_WHITE);
#ifndef JAPAN
    DrawMenuTextLow(32, 19, coinThrownText, COLOUR_BLUE);
    DrawMenuTextLow(32, 31, coinLeftText, COLOUR_BLUE);
    DrawMenuTextLow(32, 43, coinOwnedText, COLOUR_BLUE);
#endif
    DrawNumberLow(82, 21, gilToThrow, 10, COLOUR_WHITE);
    DrawNumberLow(82, 33, savedGame.partyGil - gilToThrow, 10, COLOUR_WHITE);
    DrawNumberLow(82, 45, savedGame.partyGil, 10, COLOUR_WHITE);
#ifdef JAPAN
    DrawMenuSignsLow(32, 21, coinThrownText, COLOUR_BLUE);
    DrawMenuSignsLow(32, 33, coinLeftText, COLOUR_BLUE);
    DrawMenuSignsLow(32, 45, coinOwnedText, COLOUR_BLUE);
#endif
    SET_RECT(area, 0, 0, 256, 256);
    DrawModeAdd(0, 1, PAGE(1, 960), &area);
    SetSprt(next_packet.sprt);
    SetShadeTex(next_packet.sprt, 1);
    SET_XY(next_packet.sprt, 3, 3);
    next_packet.sprt->u0 = (battleMenuFrame * 2 & 0x3F) + 3;
    next_packet.sprt->v0 = 3 - (battleMenuFrame & 0x1F);
    SET_SIZE(next_packet.sprt, 158, 52);
    next_packet.sprt->clut = GetClut(272, 480);
    AddPrim(menu_draw_list, next_packet.sprt++);
    SET_RECT(area, 192, 32, 64, 32);
    DrawModeAdd(0, 1, PAGE(0, 960), &area);
}

/*
 * @routine battle 800E4394 DrawTargetInfoWindowLow
 * WHAT IT DOES: Draws the window that shows HP, MP or statuses of the party while a target is chosen.
 * HOW: The names, those of the fallen in red. HP and MP in yellow when no more than a quarter is left, with a
 *      thin gauge below; of the statuses always one, the next after 16 pictures.
 * Entry: targetInfoKind is 0 for HP, 1 for MP, 2 for statuses. Exit: shownStatusNumbers, the status that is shown.
 */
void DrawTargetInfoWindowLow(void)
{
    s16 alive;
    Gauge gauge;
    s16 i;
    Member *members;

    members = memberBattleRecords;
    MarkMenuPart(6);
    for (i = 0; i < PARTY; i++) {
        if (party_members[i] == NOBODY) {
            continue;
        }
        alive = !(battleSetup.shownActors[i].shownStatuses & DEAD);
        DrawMenuTextLow(8, i * 16 + 8, NAME_OF(i), alive ? COLOUR_WHITE : COLOUR_RED);
    }
    for (i = 0; i < PARTY; i++) {
        if (party_members[i] == NOBODY) {
            continue;
        }
        alive = battleSetup.activeActors & 1 << i;
        switch (targetInfoKind) {
        case 0:
            if (alive) {
                DrawNumberLow(VALUES_X, i * 16 + 10, displayedHp[i] >> 8, 4,
                              displayedHp[i] >> 8 > members[i].maxHp / 4 ? COLOUR_WHITE : COLOUR_YELLOW);
            } else {
                DrawNumberLow(VALUES_X, i * 16 + 10, displayedHp[i] >> 8, 4, COLOUR_RED);
            }
            DrawMenuSpriteLow(VALUES_X + 28, i * 16 + 10, 216, 0, 4, 8, 1, 0);
            DrawNumberLow(VALUES_X + 32, i * 16 + 10, members[i].maxHp, 4, alive ? COLOUR_WHITE : COLOUR_RED);
            gauge.x = VALUES_X;
            gauge.y = i * 16 + 18;
            gauge.w = 60;
            gauge.h = 1;
            gauge.lower = hpGaugeLower[i] >> 8;
            gauge.upper = hpGaugeUpper[i] >> 8;
            gauge.most = members[i].maxHp;
            gauge.change = hpGaugeChange[i];
            gauge.r = 0;
            gauge.g = 128;
            gauge.b = 255;
            DrawGaugeLow(&gauge);
            break;
        case 1:
            if (alive) {
                DrawNumberLow(VALUES_X, i * 16 + 10, displayedMp[i] >> 8, 4,
                              displayedMp[i] >> 8 > members[i].maxMp / 4 ? COLOUR_WHITE : COLOUR_YELLOW);
            } else {
                DrawNumberLow(VALUES_X, i * 16 + 10, displayedMp[i] >> 8, 4, COLOUR_RED);
            }
            DrawMenuSpriteLow(VALUES_X + 28, i * 16 + 10, 216, 0, 4, 8, 1, 0);
            DrawNumberLow(VALUES_X + 32, i * 16 + 10, members[i].maxMp, 4, alive ? COLOUR_WHITE : COLOUR_RED);
            gauge.x = VALUES_X;
            gauge.y = i * 16 + 18;
            gauge.w = 60;
            gauge.h = 1;
            gauge.lower = mpGaugeLower[i] >> 8;
            gauge.upper = mpGaugeUpper[i] >> 8;
            gauge.most = members[i].maxMp;
            gauge.change = mpGaugeChange[i];
            gauge.r = 0;
            gauge.g = 255;
            gauge.b = 128;
            DrawGaugeLow(&gauge);
            break;
        case 2:
            memberStatusShown[i] &= SHOWN_STATUSES;
            if ((!(battleMenuFrame & 0xF) || !(memberStatusShown[i] & 1 << shownStatusNumbers[i])) && memberStatusShown[i]) {
                do {
                    shownStatusNumbers[i]++;
                    shownStatusNumbers[i] %= STATUS_NAMES;
                } while (!(memberStatusShown[i] & 1 << shownStatusNumbers[i]));
            }
            if (memberStatusShown[i]) {
                DrawMenuTextLow(STATUSES_X, i * 16 + 8, battleStatusNames[shownStatusNumbers[i]], COLOUR_PINK);
            }
            break;
        }
    }
    DrawMenuSpriteLow(6, 3, 128, 16, 26, 5, 1, 0);
    switch (targetInfoKind) {
    case 0:
        DrawMenuSpriteLow(VALUES_TITLE_X, 3, 80, 0, 16, 5, 1, 0);
        break;
    case 1:
        DrawMenuSpriteLow(VALUES_TITLE_X, 3, 96, 0, 16, 5, 1, 0);
        break;
    case 2:
        DrawMenuSpriteLow(STATUSES_TITLE_X, 3, 128, 24, 32, 5, 1, 0);
        break;
    }
}

/*
 * @routine battle 800E4A64 DrawManipulateCommandsLow
 * WHAT IT DOES: Draws the commands of a manipulated enemy.
 * HOW: Three rows, four while the list moves on.
 * Entry: manipulatedEnemy is the enemy. Exit: nothing.
 */
void DrawManipulateCommandsLow(void)
{
    s16 rows;
    s16 row;
    CommandLine *commands;
    ScrollBar unused;
    MenuCursor *cursor;
    s16 shift;

    commands = enemyCommandLists[manipulatedEnemy];
    cursor = &battleMenuCursors[0][CURSOR_MANIPULATE];
    shift = cursor->rowStep * 4;
    MarkMenuPart(9);
    if (shift) {
        rows = 4;
    } else {
        rows = 3;
    }
    for (row = 0; row < rows; row++) {
        DrawMenuTextLow(8, shift + 6 + row * 16,
                      GetKernelText(TEXTS_ENEMY_ATTACKS, commands[cursor->firstRow + row].id, TEXT_NAME), COLOUR_WHITE);
    }
    DrawModeAdd(0, 1, PAGE(1, 896), NULL);
    LimitDrawingToBattleWindow(WINDOW_MANIPULATE);
}
