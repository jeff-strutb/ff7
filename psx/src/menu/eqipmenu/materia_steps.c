/* The materia menu itself: one picture of it, and the way from step to step by the buttons. */
#include "materia_menu.h"

#define SEPHIROTH 10

extern u8 materia_locked_text[];

extern void MateriaMenuClose(void);
extern void MateriaMenuEveryRound(void);

/*
 * @routine eqipmenu 801D6C2C RunMateriaMenu
 * WHAT IT DOES: One picture of the materia menu: draws all of it and does what the buttons ask.
 * HOW: materia_menu_step is the step. Each has its cursor in materia_cursors and its drawing in the routines above. In
 *      the commands the cursor goes over those that open nothing. Sephiroth's materia cannot be touched,
 *      a message says so. The loop that should fill the record of the materia with 255 writes the byte
 *      behind it 128 times, a fault of the original.
 * Entry: the number of the picture. Exit: no result, though it is declared with one.
 */
s32 RunMateriaMenu(s32 frame)
{
    RECT area;
#ifndef JAPAN                           /* only the American frame has room for it */
    RECT unusedArea;
#endif
    u8 *slots;
    s32 locked;
    s32 oldColumn;
    s32 oldRow;
    s32 columnStep;
    s32 rowStep;
    s32 kept;
    s32 i;

    materia_menu_picture = frame;
    if ((frame & 0xFF) == 0) {
        MateriaMenuEveryRound();
    }
    locked = savedGame.equipmentLockFlags & 1;
    materia_shown_info = (MateriaInfo *)materia_info_buffer;
    materia_info = (MateriaInfo *)materia_info_buffer;
    for (i = 0; i < (s32)sizeof(MateriaInfo); i++) {
        materia_info_buffer[sizeof(MateriaInfo)] = 255;
    }
    materia_commands = memberBattleRecords[materia_member].commands;
    materia_record_number = characterRecordNumbers[savedGame.partyMembers[materia_member]];
    materia_menu_records = savedGame.characterRecords;
    DrawMenuTitleLow(menu_picture);
    if (exchange_is_open == 0) {
        DrawMateriaMenuCursorsLow(materia_menu_picture);
        DrawMateriaHelpLow();
        DrawMateriaMenuBodyLow();
        area.x = 0;
        area.y = 0;
        area.w = 255;
        area.h = 255;
        DrawModeAdd(0, 1, 127, &area);
        DrawMateriaMenuHeaderLow();
        MarkMenuPart(10);
        DrawMenuTextLow(186, 20, GetItemName(materia_menu_records[materia_record_number].weapon + FIRST_WEAPON), COLOUR_WHITE);
        DrawMenuTextLow(186, 44, GetItemName(materia_menu_records[materia_record_number].armor + FIRST_ARMOR), COLOUR_WHITE);
#ifdef JAPAN
        DrawMenuSignsLow(154, 23, materia_menu_texts[TEXT_WEAPON], COLOUR_BLUE);
        DrawMenuSignsLow(154, 47, materia_menu_texts[TEXT_ARMOR], COLOUR_BLUE);
        DrawMenuSignsLow(162, 35, materia_menu_texts[TEXT_CHECK], COLOUR_WHITE);
        DrawMenuSignsLow(162, 59, materia_menu_texts[TEXT_ARRANGE], locked ? COLOUR_GREY : COLOUR_WHITE);
#else
        DrawMenuTextLow(154, 20, materia_menu_texts[TEXT_WEAPON], COLOUR_BLUE);
        DrawMenuTextLow(154, 44, materia_menu_texts[TEXT_ARMOR], COLOUR_BLUE);
        DrawMenuTextLow(162, 33, materia_menu_texts[TEXT_CHECK], COLOUR_WHITE);
        DrawMenuTextLow(162, 57, materia_menu_texts[TEXT_ARRANGE], locked ? COLOUR_GREY : COLOUR_WHITE);
#endif
        DrawMateriaSlotsLow(214, 32, weaponTable[materia_menu_records[materia_record_number].weapon].materiaSlots, materia_menu_records[materia_record_number].weaponMateria);
        DrawMateriaSlotsLow(214, 56, armorRecords[materia_menu_records[materia_record_number].armor].materiaSlots, materia_menu_records[materia_record_number].armorMateria);
        area.x = 0;
        area.y = 0;
        area.w = 255;
        area.h = 255;
        DrawModeAdd(0, 1, 127, &area);
        for (i = 0; i < 2; i++) {
            DrawMenuWindowLow(&materia_menu_windows[i]);
        }
        switch (materia_menu_step) {
        case STEP_SLOTS:
        case STEP_LIST:
        case STEP_ARRANGE:
        case STEP_TRASH:
        stock_windows:
            DrawMenuWindowLow(&materia_menu_windows[2]);
            DrawMenuWindowLow(&materia_menu_windows[3]);
            break;
        default:
            if (materia_cursors[STEP_ROWS].row != 0) {
                goto stock_windows;
            }
            DrawMenuWindowLow(&materia_menu_windows[4]);
            break;
        }
    } else {
        DrawMateriaExchangeLow(frame);
    }
    if (!GetMenuTransition() && !IsMenuMessageOpen()) {
        switch (materia_menu_step) {
        case STEP_ROWS:
        case STEP_SLOTS:
        case STEP_ARRANGE:
            if (menu_pad_repeated & BUTTON_L1) {
                do {
                    materia_member--;
                    if (materia_member < 0) {
                        materia_member = PARTY_SIZE - 1;
                    }
                } while (savedGame.partyMembers[materia_member] == NOBODY);
            } else if (menu_pad_repeated & BUTTON_R1) {
                do {
                    materia_member++;
                    if (materia_member >= PARTY_SIZE) {
                        materia_member = 0;
                    }
                } while (savedGame.partyMembers[materia_member] == NOBODY);
            }
            break;
        }
        switch (materia_menu_step) {
        case STEP_SLOTS:
            oldColumn = materia_cursors[STEP_SLOTS].column;
            MenuCursorMove(&materia_cursors[STEP_SLOTS]);
            break;
        case STEP_COMMANDS:
            oldColumn = materia_cursors[STEP_COMMANDS].column;
            oldRow = materia_cursors[STEP_COMMANDS].row;
            MenuCursorMove(&materia_cursors[STEP_COMMANDS]);
            columnStep = materia_cursors[STEP_COMMANDS].column - oldColumn;
            rowStep = materia_cursors[STEP_COMMANDS].row - oldRow;
            for (;;) {
                if (rowStep == 0 && columnStep == 0
                    && materia_commands[materia_cursors[STEP_COMMANDS].row + materia_cursors[STEP_COMMANDS].column * 4].lock != 0) {
                    materia_cursors[STEP_COMMANDS].row = 0;
                    materia_cursors[STEP_COMMANDS].column = 0;
                }
                if (materia_commands[materia_cursors[STEP_COMMANDS].row + materia_cursors[STEP_COMMANDS].column * 4].lock == 0) {
                    break;
                }
                materia_cursors[STEP_COMMANDS].row += rowStep;
                materia_cursors[STEP_COMMANDS].column += columnStep;
                materia_cursors[STEP_COMMANDS].row &= 3;
                materia_cursors[STEP_COMMANDS].column %= memberBattleRecords[materia_member].commandColumns;
            }
            break;
        case STEP_EXCHANGE:
            break;
        default:
            MenuCursorMove(&materia_cursors[materia_menu_step]);
            break;
        }
        switch (materia_menu_step) {
        case STEP_ROWS:
            if (menu_pad_pressed & BUTTON_CROSS || menu_pad_pressed & BUTTON_RIGHT) {
                materia_cursors[STEP_SLOTS].row = materia_cursors[STEP_ROWS].row;
                materia_menu_step = STEP_SLOTS;
            } else if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (materia_cursors[STEP_ROWS].row == 0) {
                    PlayMateriaMenuSound(SOUND_CURSOR);
                    materia_menu_step = STEP_COMMANDS;
                    MenuCursorInit(&materia_cursors[STEP_COMMANDS], 0, 0, memberBattleRecords[materia_member].commandColumns, 4, 0, 0,
                                  memberBattleRecords[materia_member].commandColumns, 4, 0, 0, 1, 1, 0);
                } else if (!locked) {
                    PlayMateriaMenuSound(SOUND_CURSOR);
                    materia_menu_step = STEP_ARRANGE;
                    MenuCursorInit(&materia_cursors[STEP_ARRANGE], 0, 0, 1, 4, 0, 0, 1, 4, 0, 0, 0, 1, 0);
                    MenuCursorInit(&materia_cursors[STEP_TRASH], 0, 0, 1, 10, 0, 0, 1, MATERIA_PLACES, 0, 0, 0, 0, 0);
                } else {
                    PlayMateriaMenuSound(SOUND_WRONG);
                }
            }
            break;
        case STEP_SLOTS:
            if (menu_pad_pressed & BUTTON_LEFT && oldColumn == materia_cursors[STEP_SLOTS].column && oldColumn == 0) {
                materia_cursors[STEP_ROWS].row = materia_cursors[STEP_SLOTS].row;
                materia_menu_step = STEP_ROWS;
            } else if (menu_pad_pressed & BUTTON_CIRCLE) {
                switch (materia_cursors[STEP_SLOTS].row) {
                case 0:
                    slots = GetWeaponSlots(materia_member);
                    break;
                case 1:
                    slots = GetArmorSlots(materia_member);
                    break;
                }
                if (slots[materia_cursors[STEP_SLOTS].column] != 0 && !locked) {
                    PlayMateriaMenuSound(SOUND_CURSOR);
                    materia_menu_step = STEP_LIST;
                } else {
                    if (locked && savedGame.partyMembers[materia_member] == SEPHIROTH) {
                        OpenMenuMessage(materia_locked_text, COLOUR_WHITE);
                    }
                    PlayMateriaMenuSound(SOUND_WRONG);
                }
            } else if (menu_pad_pressed & BUTTON_TRIANGLE) {
                switch (materia_cursors[STEP_SLOTS].row) {
                case 0:
                    slots = GetWeaponSlots(materia_member);
                    if (slots[materia_cursors[STEP_SLOTS].column] != 0 && !locked) {
                        if (materia_menu_records[materia_record_number].weaponMateria[materia_cursors[STEP_SLOTS].column] != NO_MATERIA) {
                            if (AddMateria(materia_menu_records[materia_record_number].weaponMateria[materia_cursors[STEP_SLOTS].column]) == NO_MATERIA) {
                                PlayMateriaMenuSound(SOUND_EQUIP);
                                materia_menu_records[materia_record_number].weaponMateria[materia_cursors[STEP_SLOTS].column] = NO_MATERIA;
                                ComputeMemberStats(materia_member);
                                UpdateCharacterStats(materia_member);
                                UpdatePartyWideBonuses();
                            } else {
                                PlayMateriaMenuSound(SOUND_WRONG);
                            }
                        } else {
                            PlayMateriaMenuSound(SOUND_WRONG);
                        }
                    } else {
                        if (locked && savedGame.partyMembers[materia_member] == SEPHIROTH) {
                            OpenMenuMessage(materia_locked_text, COLOUR_WHITE);
                        }
                        PlayMateriaMenuSound(SOUND_WRONG);
                    }
                    break;
                case 1:
                    slots = GetArmorSlots(materia_member);
                    if (slots[materia_cursors[STEP_SLOTS].column] != 0 && !locked) {
                        if (materia_menu_records[materia_record_number].armorMateria[materia_cursors[STEP_SLOTS].column] != NO_MATERIA) {
                            if (AddMateria(materia_menu_records[materia_record_number].armorMateria[materia_cursors[STEP_SLOTS].column]) == NO_MATERIA) {
                                PlayMateriaMenuSound(SOUND_EQUIP);
                                materia_menu_records[materia_record_number].armorMateria[materia_cursors[STEP_SLOTS].column] = NO_MATERIA;
                                ComputeMemberStats(materia_member);
                                UpdateCharacterStats(materia_member);
                                UpdatePartyWideBonuses();
                            } else {
                                PlayMateriaMenuSound(SOUND_WRONG);
                            }
                        } else {
                            PlayMateriaMenuSound(SOUND_WRONG);
                        }
                    } else {
                        if (locked && savedGame.partyMembers[materia_member] == SEPHIROTH) {
                            OpenMenuMessage(materia_locked_text, COLOUR_WHITE);
                        }
                        PlayMateriaMenuSound(SOUND_WRONG);
                    }
                    break;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                PlayMateriaMenuSound(SOUND_BACK);
                StartMenuTransition(5, 0);
                SetMenuScreen(0);
                MateriaMenuClose();
            } else if (menu_pad_pressed & BUTTON_SQUARE) {
                PlayMateriaMenuSound(SOUND_CURSOR);
                StartMenuTransition(4, 4);
                SetMenuScreen(4);
                menu_member = materia_member;
                MateriaMenuClose();
            }
            break;
        case STEP_LIST:
            if (materia_cursors[STEP_LIST].scrollState == 0) {
                if (menu_pad_pressed & BUTTON_CIRCLE) {
                    PlayMateriaMenuSound(SOUND_EQUIP);
                    switch (materia_cursors[STEP_SLOTS].row) {
                    case 0:
                        kept = materia_menu_records[materia_record_number].weaponMateria[materia_cursors[STEP_SLOTS].column];
                        materia_menu_records[materia_record_number].weaponMateria[materia_cursors[STEP_SLOTS].column] =
                            savedGame.materiaStock[materia_cursors[STEP_LIST].firstRow + materia_cursors[STEP_LIST].row];
                        savedGame.materiaStock[materia_cursors[STEP_LIST].firstRow + materia_cursors[STEP_LIST].row] = kept;
                        materia_menu_step = STEP_SLOTS;
                        break;
                    case 1:
                        kept = materia_menu_records[materia_record_number].armorMateria[materia_cursors[STEP_SLOTS].column];
                        materia_menu_records[materia_record_number].armorMateria[materia_cursors[STEP_SLOTS].column] =
                            savedGame.materiaStock[materia_cursors[STEP_LIST].firstRow + materia_cursors[STEP_LIST].row];
                        savedGame.materiaStock[materia_cursors[STEP_LIST].firstRow + materia_cursors[STEP_LIST].row] = kept;
                        materia_menu_step = STEP_SLOTS;
                        break;
                    }
                    ComputeMemberStats(materia_member);
                    UpdateCharacterStats(materia_member);
                    UpdatePartyWideBonuses();
                } else if (menu_pad_pressed & BUTTON_CROSS) {
                    PlayMateriaMenuSound(SOUND_BACK);
                    materia_menu_step = STEP_SLOTS;
                }
            }
            break;
        case STEP_COMMANDS:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayMateriaMenuSound(SOUND_CURSOR);
                switch (materia_commands[materia_cursors[STEP_COMMANDS].column * 4 + materia_cursors[STEP_COMMANDS].row].menu) {
                case 1:
                case 8:
                    ClearUselessAll();
                    materia_menu_step = STEP_MAGIC;
                    MenuCursorInit(&materia_cursors[STEP_MAGIC], 0, 0, 3, 3, 0, 0, 3, 18, 0, 0, 2, 0, 0);
                    break;
                case 2:
                case 9:
                    materia_menu_step = STEP_SUMMONS;
                    MenuCursorInit(&materia_cursors[STEP_SUMMONS], 0, 0, SUMMON_COLUMNS, 3, 0, 0,
                                  SUMMON_COLUMNS, SUMMON_LINES / SUMMON_COLUMNS, 0, 0, SUMMON_WRAP, 0, 0);
                    break;
                case 4:
                    materia_menu_step = STEP_ENEMY_SKILLS;
                    MenuCursorInit(&materia_cursors[STEP_ENEMY_SKILLS], 0, 0, 2, 3, 0, 0, 2, 12, 0, 0, 2, 0, 0);
                    break;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                PlayMateriaMenuSound(SOUND_BACK);
                materia_menu_step = STEP_ROWS;
            }
            break;
        case STEP_MAGIC:
            if (materia_cursors[STEP_MAGIC].scrollState == 0 && menu_pad_pressed & BUTTON_CROSS) {
                PlayMateriaMenuSound(SOUND_BACK);
                materia_menu_step = STEP_COMMANDS;
            }
            break;
        case STEP_SUMMONS:
            if (materia_cursors[STEP_SUMMONS].scrollState == 0 && menu_pad_pressed & BUTTON_CROSS) {
                PlayMateriaMenuSound(SOUND_BACK);
                materia_menu_step = STEP_COMMANDS;
            }
            break;
        case STEP_ENEMY_SKILLS:
            if (materia_cursors[STEP_ENEMY_SKILLS].scrollState == 0 && menu_pad_pressed & BUTTON_CROSS) {
                PlayMateriaMenuSound(SOUND_BACK);
                materia_menu_step = STEP_COMMANDS;
            }
            break;
        case STEP_ARRANGE:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                switch (materia_cursors[STEP_ARRANGE].row) {
                case 0:
                    PlayMateriaMenuSound(SOUND_CURSOR);
                    SortMateriaStock(0);
                    break;
                case 1:
                    OpenMateriaExchange();
                    PlayMateriaMenuSound(SOUND_CURSOR);
                    materia_menu_step = STEP_EXCHANGE;
                    exchange_is_open = 1;
                    break;
                case 2:
                    PlayMateriaMenuSound(SOUND_EQUIP);
                    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
                        kept = savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[materia_member]]].weaponMateria[i];
                        if (kept != NO_MATERIA && kept != AddMateria(kept)) {
                            savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[materia_member]]].weaponMateria[i] = NO_MATERIA;
                        }
                        kept = savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[materia_member]]].armorMateria[i];
                        if (kept != NO_MATERIA && kept != AddMateria(kept)) {
                            savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[materia_member]]].armorMateria[i] = NO_MATERIA;
                        }
                    }
                    ComputeMemberStats(materia_member);
                    UpdateCharacterStats(materia_member);
                    UpdatePartyWideBonuses();
                    break;
                case 3:
                    PlayMateriaMenuSound(SOUND_CURSOR);
                    materia_menu_step = STEP_TRASH;
                    break;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                PlayMateriaMenuSound(SOUND_BACK);
                materia_menu_step = STEP_ROWS;
            }
            break;
        case STEP_TRASH:
            if (materia_cursors[STEP_TRASH].scrollState == 0) {
                if (menu_pad_pressed & BUTTON_CIRCLE) {
                    if (savedGame.materiaStock[materia_cursors[STEP_TRASH].row + materia_cursors[STEP_TRASH].firstRow] != NO_MATERIA) {
                        PlayMateriaMenuSound(SOUND_CURSOR);
                        MenuCursorInit(&materia_cursors[CURSOR_SURE], 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0);
                        materia_menu_step = STEP_TRASH_SURE;
                    } else {
                        PlayMateriaMenuSound(SOUND_WRONG);
                    }
                } else if (menu_pad_pressed & BUTTON_CROSS) {
                    PlayMateriaMenuSound(SOUND_BACK);
                    materia_menu_step = STEP_ARRANGE;
                }
            }
            break;
        case STEP_TRASH_SURE:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (materia_cursors[CURSOR_SURE].row == 0) {
                    PlayMateriaMenuSound(SOUND_CURSOR);
                    savedGame.materiaStock[materia_cursors[STEP_TRASH].row + materia_cursors[STEP_TRASH].firstRow] = NO_MATERIA;
                    materia_menu_step = STEP_TRASH;
                } else {
                    PlayMateriaMenuSound(SOUND_CURSOR);
                }
                materia_menu_step = STEP_TRASH;
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                PlayMateriaMenuSound(SOUND_BACK);
                materia_menu_step = STEP_TRASH;
            }
            break;
        case STEP_EXCHANGE:
            RunMateriaExchange();
            break;
        }
    }
}

/*
 * @routine eqipmenu 801D7FDC MateriaMenuClose
 * WHAT IT DOES: Leaves the materia menu.
 * HOW: It clears the switch that opening the menu has set.
 * Entry: nothing. Exit: materia_menu_is_open 0.
 */
void MateriaMenuClose(void)
{
    materia_menu_is_open = 0;
}

/*
 * @routine eqipmenu 801D7FEC MateriaMenuEveryRound
 * WHAT IT DOES: Nothing. The menu calls it at each 256th picture.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void MateriaMenuEveryRound(void)
{
}
