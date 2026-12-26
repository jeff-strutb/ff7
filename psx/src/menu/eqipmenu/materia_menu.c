/* The parts of the materia menu's picture: slots, cursors, help line, the stock and the member. */
#include "materia_menu.h"

#define LIST_ROWS 10

/*
 * @routine eqipmenu 801D3AA0 DrawMateriaSlotsLow
 * WHAT IT DOES: Draws the slots of a weapon or an armor with the materia in them.
 * HOW: Links first, then each materia as a half clear ball in its colour, with the slot under it.
 * Entry: the place, the eight slots, the eight materia. Exit: nothing.
 */
void DrawMateriaSlotsLow(s32 x, s32 y, u8 *slots, s32 *materia)
{
    RECT frame;
    s32 i;
    s32 colour;

    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (slots[i] != 0 && (slots[i] == 3 || slots[i] == 7)) {
            DrawMenuSpriteLow(x + i * 16 - 8, y, 112, 48, 16, 16, 1, 0);
        }
    }
    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (slots[i] != 0) {
            if ((materia[i] & 0xFF) != NOTHING) {
                colour = GetMateriaColour(materia[i] & 0xFF);
                DrawMenuSpriteLow(x + i * 16, y, 128, 32, 16, 16, colour, 1);
            }
            if (slots[i] > 4) {
                DrawMenuSpriteLow(x + i * 16, y, 128, 48, 16, 16, 1, 0);
            } else {
                DrawMenuSpriteLow(x + i * 16, y, 112, 32, 16, 16, 1, 0);
            }
        }
    }
    DrawModeAdd(0, 1, 63, NULL);
    frame.x = x - 2;
    frame.y = y;
    frame.w = 128;
    frame.h = 11;
    DrawRectFrameLow(&frame);
    DrawModeAdd(0, 1, 31, NULL);
}

/*
 * @routine eqipmenu 801D3CB0 OpenMateriaMenu
 * WHAT IT DOES: Opens the materia menu for the chosen member of the party.
 * HOW: The cursor starts on the slots. All members are worked out afresh.
 * Entry: menu_member the member. Exit: nothing.
 */
void OpenMateriaMenu(void)
{
    s32 i;

    materia_menu_step = STEP_SLOTS;
    materia_member = menu_member;
    MenuCursorInit(&materia_cursors[STEP_ROWS], 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0);
    MenuCursorInit(&materia_cursors[STEP_SLOTS], 0, 0, 8, 2, 0, 0, 8, 2, 0, 0, 0, 0, 0);
    MenuCursorInit(&materia_cursors[STEP_LIST], 0, 0, 1, LIST_ROWS, 0, 0, 1, MATERIA_PLACES, 0, 0, 0, 0, 0);
    for (i = 0; i < PARTY_SIZE; i++) {
        ComputeMemberStats(i);
        UpdateCharacterStats(i);
    }
    UpdatePartyWideBonuses();
    ModelOpen(115, 157);
    materia_menu_is_open = 1;
}

/*
 * @routine eqipmenu 801D3E14 DrawMateriaMenuCursorsLow
 * WHAT IT DOES: Draws the hands for the present step, the help text of what a hand points at, and the
 *               small windows of Arrange and of the question before a materia is thrown away.
 * HOW: The hand of the step before stays and blinks.
 * Entry: the number of the picture. Exit: no result, though it is declared with one.
 */
s32 DrawMateriaMenuCursorsLow(s32 frame)
{
    RECT area;
    Member *member;
    s32 id;
    s32 i;
    s32 x;

    member = &memberBattleRecords[materia_member];
    switch (materia_menu_step) {
    case STEP_ROWS:
        DrawWindowHand(138, materia_cursors[STEP_ROWS].row * 24 + 34);
        break;
    case STEP_SLOTS:
        DrawWindowHand(materia_cursors[STEP_SLOTS].column * 16 + 188, materia_cursors[STEP_SLOTS].row * 24 + 34);
        break;
    case STEP_LIST:
        if (frame & 2) {
            DrawWindowHand(materia_cursors[STEP_SLOTS].column * 16 + 188, materia_cursors[STEP_SLOTS].row * 24 + 34);
        }
        DrawWindowHand(208, materia_cursors[STEP_LIST].row * 12 + 100);
        break;
    case STEP_COMMANDS:
        if (frame & 2) {
            DrawWindowHand(138, materia_cursors[STEP_ROWS].row * 24 + 34);
        }
        x = ability_windows[0].x - 20 + materia_cursors[STEP_COMMANDS].column * 44;
        if (materia_cursors[STEP_COMMANDS].column != 0) {
            x += 8;
        }
        DrawWindowHand(x, ability_windows[0].y + 8 + materia_cursors[STEP_COMMANDS].row * 12);
        id = member->commands[materia_cursors[STEP_COMMANDS].row + materia_cursors[STEP_COMMANDS].column * 4].id;
        if (id != NOTHING) {
            DrawMenuTextLow(16, materia_menu_windows[1].y + 6, GetKernelText(TEXTS_COMMANDS, id, TEXT_HELP), COLOUR_WHITE);
        }
        break;
    case STEP_MAGIC:
        if (frame & 2) {
            DrawWindowHand(138, materia_cursors[STEP_ROWS].row * 24 + 34);
        }
        DrawWindowHand(ability_windows[1].x + materia_cursors[STEP_MAGIC].column * 78 - SPELL_LEFT,
                      ability_windows[1].y + 8 + materia_cursors[STEP_MAGIC].row * 16);
        id = member->spells[materia_cursors[STEP_MAGIC].column + materia_cursors[STEP_MAGIC].row * 3
                            + materia_cursors[STEP_MAGIC].firstRow * 3].id;
        if (id != NOTHING) {
            DrawMenuTextLow(16, materia_menu_windows[1].y + 6, GetKernelText(TEXTS_MAGIC, id, TEXT_HELP), COLOUR_WHITE);
        }
        break;
    case STEP_SUMMONS:
        if (frame & 2) {
            DrawWindowHand(138, materia_cursors[STEP_ROWS].row * 24 + 34);
        }
#ifdef JAPAN
        DrawWindowHand(ability_windows[1].x + materia_cursors[STEP_SUMMONS].column * 120,
                      ability_windows[1].y + 8 + materia_cursors[STEP_SUMMONS].row * 16);
        id = member->spells[materia_cursors[STEP_SUMMONS].column + FIRST_SUMMON
                            + materia_cursors[STEP_SUMMONS].row * 2 + materia_cursors[STEP_SUMMONS].firstRow * 2].id;
#else
        DrawWindowHand(ability_windows[1].x + 30, ability_windows[1].y + 8 + materia_cursors[STEP_SUMMONS].row * 16);
        id = member->spells[materia_cursors[STEP_SUMMONS].row + FIRST_SUMMON + materia_cursors[STEP_SUMMONS].firstRow].id;
#endif
        if (id != NOTHING) {
            DrawMenuTextLow(16, materia_menu_windows[1].y + 6, GetKernelText(TEXTS_SUMMONS, id, TEXT_HELP), COLOUR_WHITE);
        }
        break;
    case STEP_ENEMY_SKILLS:
        if (frame & 2) {
            DrawWindowHand(138, materia_cursors[STEP_ROWS].row * 24 + 34);
        }
        DrawWindowHand(ability_windows[1].x + materia_cursors[STEP_ENEMY_SKILLS].column * 120,
                      ability_windows[1].y + 8 + materia_cursors[STEP_ENEMY_SKILLS].row * 16);
        id = member->spells[materia_cursors[STEP_ENEMY_SKILLS].column + FIRST_ENEMY_SKILL
                            + materia_cursors[STEP_ENEMY_SKILLS].row * 2 + materia_cursors[STEP_ENEMY_SKILLS].firstRow * 2].id;
        if (id != NOTHING) {
            DrawMenuTextLow(16, materia_menu_windows[1].y + 6, GetKernelText(TEXTS_ENEMY_SKILLS, id, TEXT_HELP), COLOUR_WHITE);
        }
        break;
    case STEP_TRASH:
        DrawWindowHand(208, materia_cursors[STEP_TRASH].row * 12 + 100);
    case STEP_ARRANGE:
        if (materia_menu_step == STEP_TRASH) {
            if (frame & 2) {
                DrawWindowHand(materia_menu_windows[5].x - 18, materia_menu_windows[5].y + 5 + materia_cursors[STEP_ARRANGE].row * 12);
            }
        } else {
            DrawWindowHand(materia_menu_windows[5].x - 18, materia_menu_windows[5].y + 5 + materia_cursors[STEP_ARRANGE].row * 12);
        }
        for (i = 0; i < 4; i++) {
#ifdef JAPAN
            DrawMenuSignsLow(materia_menu_windows[5].x + 8, materia_menu_windows[5].y + i * 12 + 6,
                          materia_menu_texts[i + TEXT_ARRANGE_ROWS], COLOUR_WHITE);
#else
            DrawMenuTextLow(materia_menu_windows[5].x + 8, materia_menu_windows[5].y + i * 12 + 4, materia_menu_texts[i + TEXT_ARRANGE_ROWS], COLOUR_WHITE);
#endif
        }
        area.x = 0;
        area.y = 0;
        area.w = 256;
        area.h = 256;
        DrawModeAdd(0, 1, 127, &area);
        DrawMenuWindowLow(&materia_menu_windows[5]);
        break;
    case STEP_TRASH_SURE:
        if (frame & 2) {
            DrawWindowHand(208, materia_cursors[STEP_TRASH].row * 12 + 100);
        }
        DrawWindowHand(materia_menu_windows[6].x + 32, materia_menu_windows[6].y + 24 + materia_cursors[CURSOR_SURE].row * 12);
        DrawMenuTextLow(materia_menu_windows[6].x + 8, materia_menu_windows[6].y + 6, materia_trash_texts[0], COLOUR_WHITE);
        DrawMenuTextLow(materia_menu_windows[6].x + 64, materia_menu_windows[6].y + 21, materia_trash_texts[1], COLOUR_WHITE);
        DrawMenuTextLow(materia_menu_windows[6].x + 64, materia_menu_windows[6].y + 34, materia_trash_texts[2], COLOUR_WHITE);
        DrawMenuWindowLow(&materia_menu_windows[6]);
        break;
    }
}

/*
 * @routine eqipmenu 801D4418 DrawMateriaHelpLow
 * WHAT IT DOES: Writes the help text of the materia under the cursor.
 * HOW: The cursor stands in the slots of weapon or armor, or in the stock.
 * Entry: nothing. Exit: materia_under_cursor the number of that materia, 255 for an empty place, -1 if the
 *        cursor is somewhere else. No result, though it is declared with one.
 */
s32 DrawMateriaHelpLow(void)
{
    materia_under_cursor = -1;
    switch (materia_menu_step) {
    case STEP_SLOTS:
        MarkMenuPart(128);
        switch (materia_cursors[STEP_SLOTS].row) {
        case 0:
            if (materia_menu_records[materia_record_number].weaponMateria[materia_cursors[STEP_SLOTS].column] != NO_MATERIA) {
                DrawMenuTextLow(16, materia_menu_windows[1].y + 6,
                              GetMateriaHelpText(1, materia_menu_records[materia_record_number].weaponMateria[materia_cursors[STEP_SLOTS].column] & 0xFF),
                              COLOUR_WHITE);
            }
            materia_under_cursor = materia_menu_records[materia_record_number].weaponMateria[materia_cursors[STEP_SLOTS].column] & 0xFF;
            break;
        case 1:
            if (materia_menu_records[materia_record_number].armorMateria[materia_cursors[STEP_SLOTS].column] != NO_MATERIA) {
                DrawMenuTextLow(16, materia_menu_windows[1].y + 6,
                              GetMateriaHelpText(1, materia_menu_records[materia_record_number].armorMateria[materia_cursors[STEP_SLOTS].column] & 0xFF),
                              COLOUR_WHITE);
            }
            materia_under_cursor = materia_menu_records[materia_record_number].armorMateria[materia_cursors[STEP_SLOTS].column] & 0xFF;
            break;
        }
        break;
    case STEP_LIST:
        MarkMenuPart(128);
        if (savedGame.materiaStock[materia_cursors[STEP_LIST].row + materia_cursors[STEP_LIST].firstRow] != NO_MATERIA) {
            DrawMenuTextLow(16, materia_menu_windows[1].y + 6,
                          GetMateriaHelpText(1, savedGame.materiaStock[materia_cursors[STEP_LIST].row + materia_cursors[STEP_LIST].firstRow] & 0xFF),
                          COLOUR_WHITE);
        }
        materia_under_cursor = savedGame.materiaStock[materia_cursors[STEP_LIST].row + materia_cursors[STEP_LIST].firstRow] & 0xFF;
        break;
    case STEP_COMMANDS:
        break;
    }
}

/*
 * @routine eqipmenu 801D4678 DrawStockMateriaInfoLow
 * WHAT IT DOES: Draws the window about the materia of the stock that a cursor points at.
 * HOW: The kernel works the materia out first, told not to apply it.
 * Entry: the cursor. Exit: nothing.
 */
void DrawStockMateriaInfoLow(s32 cursor)
{
    materia_info_only = 1;
    ApplyMateria(savedGame.materiaStock[materia_cursors[cursor].row + materia_cursors[cursor].firstRow]);
    DrawMateriaInfoLow(savedGame.materiaStock[materia_cursors[cursor].row + materia_cursors[cursor].firstRow], materia_menu_picture,
                  &menu_draw_envs[menu_picture]);
}

/*
 * @routine eqipmenu 801D4760 DrawMateriaStockListLow
 * WHAT IT DOES: Draws ten rows of the stock of materia with a scroll bar.
 * HOW: Names first, then the balls in their colours. The primitives go to a pool of the menu's own. While
 *      the list slides there is an eleventh row, cut off by the drawing area.
 * Entry: the cursor of the list. Exit: nothing.
 */
void DrawMateriaStockListLow(s32 cursor)
{
    RECT area;
    s32 rows;
    s32 i;
    s32 colour;

    PacketPlaceKeep();
    PacketPlaceSet(materia_list_packets[menu_picture]);
    MarkMenuPart(10);
    area.x = 0;
    area.y = 5;
    area.w = 364;
    area.h = 219;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    rows = LIST_ROWS;
    if (materia_cursors[cursor].scrollState != 0) {
        rows = LIST_ROWS + 1;
    }
    for (i = 0; i < rows; i++) {
        if (savedGame.materiaStock[i + materia_cursors[cursor].firstRow] != NO_MATERIA) {
            DrawMenuTextLow(246, i * 12 + 98 + materia_cursors[cursor].rowStep * 3,
                          GetMateriaName(savedGame.materiaStock[i + materia_cursors[cursor].firstRow] & 0xFF), COLOUR_WHITE);
        }
    }
    materia_scroll_bar.visibleRows = LIST_ROWS;
    materia_scroll_bar.totalRows = MATERIA_PLACES;
    materia_scroll_bar.firstRow = materia_cursors[cursor].firstRow;
    materia_scroll_bar.x = 352;
    materia_scroll_bar.y = 97;
    materia_scroll_bar.w = 10;
    materia_scroll_bar.h = 121;
    DrawScrollBarLow(&materia_scroll_bar);
    for (i = 0; i < rows; i++) {
        colour = GetMateriaColour(savedGame.materiaStock[i + materia_cursors[cursor].firstRow] & 0xFF);
        if (savedGame.materiaStock[i + materia_cursors[cursor].firstRow] != NO_MATERIA) {
            DrawMenuSpriteLow(232, i * 12 + 98 + materia_cursors[cursor].rowStep * 3, 128, 32, 16, 16, colour, 0);
        }
    }
    DrawModeAdd(0, 1, 63, NULL);
    area.x = 0;
    area.y = 97;
    area.w = 364;
    area.h = 121;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    PacketPlaceRestore();
}

/*
 * @routine eqipmenu 801D4AA8 DrawExchangeStockListLow
 * WHAT IT DOES: Draws the stock of materia beside the characters of Exchange.
 * HOW: As the list of the materia menu, higher on the screen and with wider rows.
 * Entry: nothing. Exit: nothing.
 */
void DrawExchangeStockListLow(void)
{
    RECT area;
    s32 rows;
    s32 x;
    s32 y;
    s32 i;
    s32 colour;

    PacketPlaceKeep();
    PacketPlaceSet(materia_list_packets[menu_picture]);
    MarkMenuPart(10);
    area.x = 0;
    area.y = 5;
    area.w = 364;
    area.h = 219;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    x = 246;
    y = 59;
    rows = LIST_ROWS;
    if (materia_cursors[CURSOR_EXCHANGE_LIST].scrollState != 0) {
        rows = LIST_ROWS + 1;
    }
    for (i = 0; i < rows; i++) {
        if (savedGame.materiaStock[i + materia_cursors[CURSOR_EXCHANGE_LIST].firstRow] != NO_MATERIA) {
            DrawMenuTextLow(x, y + i * 16 + materia_cursors[CURSOR_EXCHANGE_LIST].rowStep * 4,
                          GetMateriaName(savedGame.materiaStock[i + materia_cursors[CURSOR_EXCHANGE_LIST].firstRow] & 0xFF),
                          COLOUR_WHITE);
        }
    }
    materia_scroll_bar.visibleRows = LIST_ROWS;
    materia_scroll_bar.totalRows = MATERIA_PLACES;
    materia_scroll_bar.firstRow = materia_cursors[CURSOR_EXCHANGE_LIST].firstRow;
    materia_scroll_bar.x = 352;
    materia_scroll_bar.y = 56;
    materia_scroll_bar.w = 10;
    materia_scroll_bar.h = 162;
    DrawScrollBarLow(&materia_scroll_bar);
    for (i = 0; i < rows; i++) {
        colour = GetMateriaColour(savedGame.materiaStock[i + materia_cursors[CURSOR_EXCHANGE_LIST].firstRow] & 0xFF);
        if (savedGame.materiaStock[i + materia_cursors[CURSOR_EXCHANGE_LIST].firstRow] != NO_MATERIA) {
            DrawMenuSpriteLow(x - 16, y - 1 + i * 16 + materia_cursors[CURSOR_EXCHANGE_LIST].rowStep * 4, 128, 32, 16, 16, colour, 0);
        }
    }
    DrawModeAdd(0, 1, 63, NULL);
    area.x = 0;
    area.y = 56;
    area.w = 364;
    area.h = 162;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    PacketPlaceRestore();
}

/*
 * @routine eqipmenu 801D4D94 DrawMateriaMenuBodyLow
 * WHAT IT DOES: Draws what the lower half of the menu shows in the present step: a materia with its
 *               data, the stock, or what the member can do.
 * HOW: Check opens the windows of commands and spells by the kind of the command under the cursor.
 * Entry: nothing. Exit: no result, though it is declared with one.
 */
s32 DrawMateriaMenuBodyLow(void)
{
    RECT unusedArea;

    switch (materia_menu_step) {
    case STEP_SLOTS:
        MateriaMenuDrawNothing();
        MarkMenuPart(10);
        materia_info_only = 1;
        switch (materia_cursors[STEP_SLOTS].row) {
        case 0:
            ApplyMateria(materia_menu_records[materia_record_number].weaponMateria[materia_cursors[STEP_SLOTS].column]);
            DrawMateriaInfoLow(materia_menu_records[materia_record_number].weaponMateria[materia_cursors[STEP_SLOTS].column], materia_menu_picture,
                          &menu_draw_envs[menu_picture]);
            break;
        case 1:
            ApplyMateria(materia_menu_records[materia_record_number].armorMateria[materia_cursors[STEP_SLOTS].column]);
            DrawMateriaInfoLow(materia_menu_records[materia_record_number].armorMateria[materia_cursors[STEP_SLOTS].column], materia_menu_picture,
                          &menu_draw_envs[menu_picture]);
            break;
        }
        DrawModeAdd(0, 1, 63, NULL);
        break;
    case STEP_LIST:
        DrawStockMateriaInfoLow(STEP_LIST);
        DrawMateriaStockListLow(STEP_LIST);
        break;
    case STEP_ROWS:
        if (materia_cursors[STEP_ROWS].row == 0) {
            DrawMemberCommandsLow();
        }
    case STEP_ARRANGE:
    case STEP_TRASH:
    case STEP_TRASH_SURE:
        if (materia_cursors[STEP_ROWS].row != 0) {
            if (materia_menu_step != STEP_ROWS && materia_menu_step != STEP_ARRANGE) {
                DrawStockMateriaInfoLow(STEP_TRASH);
            }
            DrawMateriaStockListLow(STEP_TRASH);
        }
        break;
    case STEP_COMMANDS:
        DrawMemberCommandsLow();
        break;
    default:
        DrawMemberCommandsLow();
        switch (materia_commands[materia_cursors[STEP_COMMANDS].column * 4 + materia_cursors[STEP_COMMANDS].row].menu) {
        case 1:
        case 8:
            DrawMemberMagicListLow(attackRecords);
            break;
        case 2:
        case 9:
            DrawMemberSummonListLow(&attackRecords[FIRST_SUMMON]);
            break;
        case 4:
            DrawMemberEnemySkillListLow(&attackRecords[FIRST_ENEMY_SKILL]);
            break;
        }
        break;
    }
}

/*
 * @routine eqipmenu 801D509C DrawMateriaMenuHeaderLow
 * WHAT IT DOES: Draws the member's name, level and points, and the portrait.
 * HOW: The portraits of the party lie under each other, each with colours of its own.
 * Entry: materia_member the member. Exit: nothing.
 */
void DrawMateriaMenuHeaderLow(void)
{
    RECT area;

    DrawMemberSummaryLow(62, 19, materia_member);
    DrawPartyPortraitLow(10, 14, 48, 48, 0, materia_member * 48 + 56, 48, 48, materia_member + 13, 0);
    area.x = 0;
    area.y = 0;
    area.w = 256;
    area.h = 256;
    DrawModeAdd(0, 1, 127, &area);
}
