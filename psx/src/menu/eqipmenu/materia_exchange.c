/* Exchange: all characters with their materia, and the stock, to change materia over between them. */
#include "materia_menu.h"

#define CHARACTERS_SEEN 4
#define CHARACTERS_MOST 9

/* The parts the cursor can be in: exchange_part, and exchange_held_part for what is held. */
#define PART_SLOTS 0
#define PART_LIST 1
#define PART_ROWS 2                     /* the character's name, all of the weapon or all of the armor */

#define SLIDE_DOWN 1
#define SLIDE_UP 2

/*
 * @routine eqipmenu 801D513C MateriaExchangeSets
 * WHAT IT DOES: Changes the materia of two weapons or two armors over.
 * HOW: Only where both have a slot. The others stay.
 * Entry: the slots of both, the materia of both. Exit: nothing.
 */
void MateriaExchangeSets(u8 *slots, u8 *otherSlots, s32 *materia, s32 *otherMateria)
{
    s32 i;
    s32 kept;

    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (slots[i] != 0 && otherSlots[i] != 0) {
            kept = materia[i];
            materia[i] = otherMateria[i];
            otherMateria[i] = kept;
        }
    }
}

/*
 * @routine eqipmenu 801D5194 OpenMateriaExchange
 * WHAT IT DOES: Opens Exchange: lists the characters there are and sets its three cursors.
 * HOW: One bit of the saved game stands for each character. The rest of the list is 255.
 * Entry: nothing. Exit: exchange_characters the characters, exchange_character_count how many.
 */
void OpenMateriaExchange(void)
{
    s32 i;
    s32 count;

    for (i = 0; i < CHARACTERS_MOST; i++) {
        exchange_characters[i] = NOBODY;
    }
    for (i = 0, count = 0; i < CHARACTERS_MOST; i++) {
        if (savedGame.availableCharacters >> i & 1) {
            exchange_characters[count++] = i;
        }
    }
    exchange_character_count = count;
    MenuCursorInit(&materia_cursors[CURSOR_EXCHANGE_LIST], 0, 0, 1, 10, 0, 0, 1, MATERIA_PLACES, 0, 0, 0, 0, 0);
    MenuCursorInit(&materia_cursors[CURSOR_EXCHANGE_SLOTS], 0, 0, 8, 2, 0, 0, 8, 2, 0, 0, 0, 0, 0);
    MenuCursorInit(&materia_cursors[CURSOR_EXCHANGE_ROWS], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 0, 0);
}

/*
 * @routine eqipmenu 801D5300 DrawExchangeMateriaTitleLow
 * WHAT IT DOES: Draws one materia in the upper window of Exchange: ball, name and stars.
 * HOW: The kernel works the materia out for its level. Master materia and Enemy Skill have no stars here.
 * Entry: the place and the materia. Exit: its colour.
 */
s32 DrawExchangeMateriaTitleLow(s32 x, s32 y, s32 materia)
{
    RECT area;
    s32 i;
    s32 id;
    s32 colour;

    id = materia & 0xFF;
    DrawMenuTextLow(x + 16, y, GetMateriaName(id), COLOUR_WHITE);
    colour = GetMateriaColour(id);
    DrawMenuSpriteLow(x, y - 1, 128, 32, 16, 16, colour, 0);
    DrawModeAdd(0, 1, 63, NULL);
    ApplyMateria(materia);
    if (id != MASTER_COMMAND && id != MASTER_MAGIC && id != MASTER_SUMMON && id != ENEMY_SKILL) {
        for (i = 0; i < materia_shown_info->levelCount; i++) {
            if (i < materia_shown_info->level) {
                DrawMenuSpriteLow(i * 15 + 170, 11, 144, 32, 16, 16, colour, 0);
            } else {
                DrawMenuSpriteLow(i * 15 + 170, 11, 144, 48, 16, 16, colour, 0);
            }
        }
    }
    area.x = 0;
    area.y = 0;
    area.w = 255;
    area.h = 255;
    DrawModeAdd(0, 1, 127, &area);
    return colour;
}

/*
 * @routine eqipmenu 801D54B0 DrawMateriaExchangeLow
 * WHAT IT DOES: Draws the picture of Exchange.
 * HOW: Four characters at a time, five while the list slides. What is held keeps a blinking hand, if its
 *      character is not above the first one seen.
 * Entry: the number of the picture. Exit: nothing.
 */
void DrawMateriaExchangeLow(s32 frame)
{
    RECT window;
    RECT area;
    SavedCharacter *character;
    s32 more;
    s32 rows;
    s32 i;
    s32 place;
    s32 y;

    more = exchange_character_count - CHARACTERS_SEEN;
    character = &savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]];
    if (exchange_holds != 0) {
        switch (exchange_held_part) {
        case PART_SLOTS:
            if (frame & 2 && exchange_held_character - exchange_first >= 0) {
                DrawWindowHand(exchange_held_column * 16 + 41, exchange_held_row * 12 + 68 + (exchange_held_character - exchange_first) * 42 + exchange_slide_step * 5);
            }
            break;
        case PART_ROWS:
            if (frame & 2 && exchange_held_character - exchange_first >= 0) {
                DrawWindowHand(7, exchange_held_row * 12 + 56 + (exchange_held_character - exchange_first) * 42 + exchange_slide_step * 5);
            }
            break;
        }
    }
    materia_info_only = 1;
    switch (exchange_part) {
    case PART_SLOTS:
        DrawWindowHand(materia_cursors[CURSOR_EXCHANGE_SLOTS].column * 16 + 43,
                      materia_cursors[CURSOR_EXCHANGE_SLOTS].row * 12 + 70 + exchange_row * 42);
        MarkMenuPart(128);
        switch (materia_cursors[CURSOR_EXCHANGE_SLOTS].row) {
        case 0:
            if (character->weaponMateria[materia_cursors[CURSOR_EXCHANGE_SLOTS].column] != NO_MATERIA) {
                DrawMenuTextLow(16, 35, GetMateriaHelpText(1, character->weaponMateria[materia_cursors[CURSOR_EXCHANGE_SLOTS].column] & 0xFF),
                              COLOUR_WHITE);
                DrawExchangeMateriaTitleLow(16, 11, character->weaponMateria[materia_cursors[CURSOR_EXCHANGE_SLOTS].column]);
            }
            break;
        case 1:
            if (character->armorMateria[materia_cursors[CURSOR_EXCHANGE_SLOTS].column] != NO_MATERIA) {
                DrawMenuTextLow(16, 35, GetMateriaHelpText(1, character->armorMateria[materia_cursors[CURSOR_EXCHANGE_SLOTS].column] & 0xFF),
                              COLOUR_WHITE);
                DrawExchangeMateriaTitleLow(16, 11, character->armorMateria[materia_cursors[CURSOR_EXCHANGE_SLOTS].column]);
            }
            break;
        }
        break;
    case PART_LIST:
        DrawWindowHand(materia_menu_windows[9].x - 11, materia_menu_windows[9].y + 8 + materia_cursors[CURSOR_EXCHANGE_LIST].row * 16);
        if (savedGame.materiaStock[materia_cursors[CURSOR_EXCHANGE_LIST].row + materia_cursors[CURSOR_EXCHANGE_LIST].firstRow] != NO_MATERIA) {
            DrawMenuTextLow(16, 35,
                          GetMateriaHelpText(1, savedGame.materiaStock[materia_cursors[CURSOR_EXCHANGE_LIST].row
                                                                  + materia_cursors[CURSOR_EXCHANGE_LIST].firstRow] & 0xFF),
                          COLOUR_WHITE);
            DrawExchangeMateriaTitleLow(16, 11, savedGame.materiaStock[materia_cursors[CURSOR_EXCHANGE_LIST].row
                                                         + materia_cursors[CURSOR_EXCHANGE_LIST].firstRow]);
        }
        break;
    case PART_ROWS:
        DrawWindowHand(9, materia_cursors[CURSOR_EXCHANGE_ROWS].row * 12 + 58 + exchange_row * 42);
        break;
    }
    DrawExchangeStockListLow();
    DrawMenuWindowLow(&materia_menu_windows[7]);
    DrawMenuWindowLow(&materia_menu_windows[8]);
    DrawMenuWindowLow(&materia_menu_windows[9]);
    rows = CHARACTERS_SEEN + 1;
    if (exchange_slide_way == 0) {
        rows = CHARACTERS_SEEN;
    }
    area.x = 0;
    area.y = 5;
    area.w = 364;
    area.h = 219;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    for (i = 0; i < rows; i++) {
        place = exchange_first + i;
        y = i * 42 + 53 + exchange_slide_step * 5;
        if (exchange_characters[place] != NOBODY) {
            DrawMateriaSlotsLow(67, y + 15, weaponTable[materia_menu_records[exchange_characters[place]].weapon].materiaSlots,
                          materia_menu_records[exchange_characters[place]].weaponMateria);
            DrawMateriaSlotsLow(67, y + 27, armorRecords[materia_menu_records[exchange_characters[place]].armor].materiaSlots,
                          materia_menu_records[exchange_characters[place]].armorMateria);
#ifdef JAPAN
            DrawMenuSignsLow(33, y + 18, materia_menu_texts[TEXT_WEAPON], COLOUR_BLUE);
            DrawMenuSignsLow(33, y + 30, materia_menu_texts[TEXT_ARMOR], COLOUR_BLUE);
#endif
            area.x = 0;
            area.y = 0;
            area.w = 255;
            area.h = 255;
            DrawModeAdd(0, 1, 127, &area);
            DrawMenuTextLow(33, y + 4, savedGame.characterRecords[exchange_characters[place]].name, COLOUR_WHITE);
#ifndef JAPAN
            DrawMenuTextLow(33, y + 16, materia_menu_texts[TEXT_WEAPON], COLOUR_BLUE);
            DrawMenuTextLow(33, y + 28, materia_menu_texts[TEXT_ARMOR], COLOUR_BLUE);
#endif
        }
        SetMenuRect(&window, 0, y, 205, 42);
        DrawMenuWindowLow(&window);
    }
    area.x = 0;
    area.y = 53;
    area.w = 364;
    area.h = 168;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    if (more > 0) {
        materia_scroll_bar.visibleRows = CHARACTERS_SEEN;
        materia_scroll_bar.totalRows = exchange_character_count;
        materia_scroll_bar.firstRow = exchange_first;
        materia_scroll_bar.x = materia_menu_windows[10].x + 6;
        materia_scroll_bar.y = 56;
        materia_scroll_bar.w = 10;
        materia_scroll_bar.h = 162;
        DrawScrollBarLow(&materia_scroll_bar);
    }
    DrawMenuWindowLow(&materia_menu_windows[10]);
}

/*
 * @routine eqipmenu 801D5BD0 RunMateriaExchange
 * WHAT IT DOES: Does what the buttons ask in Exchange.
 * HOW: Circle takes hold of a slot, or of a whole weapon, armor or both, and a second circle changes it over
 *      with what is under the cursor. Triangle puts one materia into the stock. The cursor goes from part
 *      to part at their borders, and the list of characters slides at its ends. Triangle on an armor looks
 *      at the slot of the first cursor of the menu, not at that of Exchange, a fault of the original.
 * Entry: nothing. Exit: no result, though it is declared with one.
 */
s32 RunMateriaExchange(void)
{
    u8 *slots;
    u8 *otherSlots;
    s32 *materia;
    s32 *otherMateria;
    s32 last;
    s32 more;
    s32 oldColumn;
    s32 oldRow;
    s32 kept;
    s32 moved;
    s32 i;

    last = exchange_character_count > CHARACTERS_SEEN ? CHARACTERS_SEEN - 1 : exchange_character_count - 1;
    more = exchange_character_count - CHARACTERS_SEEN;
    if (exchange_slide_way == 0) {
        if (menu_pad_pressed & BUTTON_CROSS) {
            if (exchange_holds == 0) {
                PlayMateriaMenuSound(SOUND_BACK);
                exchange_is_open = 0;
                materia_menu_step = STEP_ARRANGE;
                for (i = 0; i < PARTY_SIZE; i++) {
                    ComputeMemberStats(i);
                    UpdateCharacterStats(i);
                }
                UpdatePartyWideBonuses();
            } else {
                exchange_holds = 0;
                if (exchange_part == PART_LIST) {
                    exchange_part = PART_SLOTS;
                }
            }
        } else if (menu_pad_pressed & BUTTON_TRIANGLE && exchange_part == PART_SLOTS) {
            switch (materia_cursors[CURSOR_EXCHANGE_SLOTS].row) {
            case 0:
                otherSlots = weaponTable[savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].weapon].materiaSlots;
                materia =
                    &savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].weaponMateria[materia_cursors[CURSOR_EXCHANGE_SLOTS].column];
                if (otherSlots[materia_cursors[CURSOR_EXCHANGE_SLOTS].column] != 0) {
                    if (*materia != NO_MATERIA) {
                        kept = AddMateria(*materia);
                        if (kept == NO_MATERIA) {
                            PlayMateriaMenuSound(SOUND_EQUIP);
                            *materia = NO_MATERIA;
                        } else {
                            PlayMateriaMenuSound(SOUND_WRONG);
                        }
                    } else {
                        PlayMateriaMenuSound(SOUND_WRONG);
                    }
                } else {
                    PlayMateriaMenuSound(SOUND_WRONG);
                }
                break;
            case 1:
                otherSlots = armorRecords[savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].armor].materiaSlots;
                materia =
                    &savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].armorMateria[materia_cursors[CURSOR_EXCHANGE_SLOTS].column];
                if (otherSlots[materia_cursors[STEP_SLOTS].column] != 0) {
                    if (*materia != NO_MATERIA) {
                        kept = AddMateria(*materia);
                        if (kept == NO_MATERIA) {
                            PlayMateriaMenuSound(SOUND_EQUIP);
                            *materia = NO_MATERIA;
                        } else {
                            PlayMateriaMenuSound(SOUND_WRONG);
                        }
                    } else {
                        PlayMateriaMenuSound(SOUND_WRONG);
                    }
                } else {
                    PlayMateriaMenuSound(SOUND_WRONG);
                }
                break;
            }
        } else if (menu_pad_pressed & BUTTON_CIRCLE) {
            if (exchange_holds == 0) {
                exchange_held_part = exchange_part;
                switch (exchange_part) {
                case PART_SLOTS:
                    if (materia_cursors[CURSOR_EXCHANGE_SLOTS].row == 0) {
                        otherSlots = weaponTable[savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].weapon].materiaSlots;
                    } else {
                        otherSlots = armorRecords[savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].armor].materiaSlots;
                    }
                    if (otherSlots[materia_cursors[CURSOR_EXCHANGE_SLOTS].column] != 0) {
                        exchange_held_column = materia_cursors[CURSOR_EXCHANGE_SLOTS].column;
                        exchange_held_row = materia_cursors[CURSOR_EXCHANGE_SLOTS].row;
                        exchange_held_character = exchange_first + exchange_row;
                        exchange_holds = 1;
                        PlayMateriaMenuSound(SOUND_CURSOR);
                    } else {
                        PlayMateriaMenuSound(SOUND_WRONG);
                    }
                    break;
                case PART_ROWS:
                    exchange_held_column = 0;
                    exchange_held_row = materia_cursors[CURSOR_EXCHANGE_ROWS].row;
                    exchange_held_character = exchange_first + exchange_row;
                    exchange_holds = 1;
                    break;
                }
            } else {
                switch (exchange_held_part) {
                case PART_SLOTS:
                    if (exchange_part == PART_SLOTS) {
                        if (materia_cursors[CURSOR_EXCHANGE_SLOTS].row == 0) {
                            otherSlots = weaponTable[savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].weapon].materiaSlots;
                        } else {
                            otherSlots = armorRecords[savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].armor].materiaSlots;
                        }
                        if (otherSlots[materia_cursors[CURSOR_EXCHANGE_SLOTS].column] == 0) {
                            PlayMateriaMenuSound(SOUND_WRONG);
                            break;
                        }
                    }
                    if (exchange_held_row == 0) {
                        materia = &savedGame.characterRecords[exchange_characters[exchange_held_character]].weaponMateria[exchange_held_column];
                    } else {
                        materia = &savedGame.characterRecords[exchange_characters[exchange_held_character]].armorMateria[exchange_held_column];
                    }
                    switch (exchange_part) {
                    case PART_SLOTS:
                        if (materia_cursors[CURSOR_EXCHANGE_SLOTS].row == 0) {
                            otherMateria =
                                &savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].weaponMateria[materia_cursors[CURSOR_EXCHANGE_SLOTS].column];
                        } else {
                            otherMateria =
                                &savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].armorMateria[materia_cursors[CURSOR_EXCHANGE_SLOTS].column];
                        }
                        break;
                    case PART_LIST:
                        otherMateria =
                            &savedGame.materiaStock[materia_cursors[CURSOR_EXCHANGE_LIST].row + materia_cursors[CURSOR_EXCHANGE_LIST].firstRow];
                        break;
                    }
                    moved = *materia;
                    *materia = *otherMateria;
                    *otherMateria = moved;
                    exchange_holds = 0;
                    if (exchange_part == PART_LIST) {
                        exchange_part = PART_SLOTS;
                    }
                    break;
                case PART_ROWS:
                    switch (exchange_held_row) {
                    case 0:
                        if (materia_cursors[CURSOR_EXCHANGE_ROWS].row != 0) {
                            PlayMateriaMenuSound(SOUND_WRONG);
                            break;
                        }
                        slots = weaponTable[savedGame.characterRecords[exchange_characters[exchange_held_character]].weapon].materiaSlots;
                        materia = savedGame.characterRecords[exchange_characters[exchange_held_character]].weaponMateria;
                        otherSlots = weaponTable[savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].weapon].materiaSlots;
                        otherMateria = savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].weaponMateria;
                        MateriaExchangeSets(slots, otherSlots, materia, otherMateria);
                        slots = armorRecords[savedGame.characterRecords[exchange_characters[exchange_held_character]].armor].materiaSlots;
                        materia = savedGame.characterRecords[exchange_characters[exchange_held_character]].armorMateria;
                        otherSlots = armorRecords[savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].armor].materiaSlots;
                        otherMateria = savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].armorMateria;
                        MateriaExchangeSets(slots, otherSlots, materia, otherMateria);
                        exchange_holds = 0;
                        break;
                    case 1:
                    case 2:
                        if (materia_cursors[CURSOR_EXCHANGE_ROWS].row == 0) {
                            PlayMateriaMenuSound(SOUND_WRONG);
                        } else {
                            if (exchange_held_row == 1) {
                                slots = weaponTable[savedGame.characterRecords[exchange_characters[exchange_held_character]].weapon].materiaSlots;
                                materia = savedGame.characterRecords[exchange_characters[exchange_held_character]].weaponMateria;
                            } else {
                                slots = armorRecords[savedGame.characterRecords[exchange_characters[exchange_held_character]].armor].materiaSlots;
                                materia = savedGame.characterRecords[exchange_characters[exchange_held_character]].armorMateria;
                            }
                            if (materia_cursors[CURSOR_EXCHANGE_ROWS].row == 1) {
                                otherSlots =
                                    weaponTable[savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].weapon].materiaSlots;
                                otherMateria = savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].weaponMateria;
                            } else {
                                otherSlots =
                                    armorRecords[savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].armor].materiaSlots;
                                otherMateria = savedGame.characterRecords[exchange_characters[exchange_first + exchange_row]].armorMateria;
                            }
                            MateriaExchangeSets(slots, otherSlots, materia, otherMateria);
                            exchange_holds = 0;
                        }
                        break;
                    }
                    break;
                }
            }
        } else {
            switch (exchange_part) {
            case PART_SLOTS:
                oldColumn = materia_cursors[CURSOR_EXCHANGE_SLOTS].column;
                oldRow = materia_cursors[CURSOR_EXCHANGE_SLOTS].row;
                MenuCursorMove(&materia_cursors[CURSOR_EXCHANGE_SLOTS]);
                if (menu_pad_repeated & BUTTON_RIGHT && oldColumn == materia_cursors[CURSOR_EXCHANGE_SLOTS].column) {
                    if (exchange_holds != 0) {
                        PlayMateriaMenuSound(SOUND_CURSOR);
                        exchange_part = PART_LIST;
                    }
                } else if (menu_pad_repeated & BUTTON_DOWN && oldRow == materia_cursors[CURSOR_EXCHANGE_SLOTS].row) {
                    if (exchange_row < last) {
                        PlayMateriaMenuSound(SOUND_CURSOR);
                        exchange_row++;
                        materia_cursors[CURSOR_EXCHANGE_SLOTS].row = 0;
                    } else if (exchange_row == CHARACTERS_SEEN - 1 && exchange_first < more) {
                        PlayMateriaMenuSound(SOUND_CURSOR);
                        exchange_slide_way = SLIDE_DOWN;
                        exchange_slide_step = -1;
                        materia_cursors[CURSOR_EXCHANGE_SLOTS].row = 0;
                    }
                } else if (menu_pad_repeated & BUTTON_UP && oldRow == materia_cursors[CURSOR_EXCHANGE_SLOTS].row) {
                    if (exchange_row != 0) {
                        PlayMateriaMenuSound(SOUND_CURSOR);
                        exchange_row--;
                        materia_cursors[CURSOR_EXCHANGE_SLOTS].row = 1;
                    } else if (exchange_first > 0) {
                        PlayMateriaMenuSound(SOUND_CURSOR);
                        exchange_slide_way = SLIDE_UP;
                        exchange_slide_step = -7;
                        exchange_first--;
                        materia_cursors[CURSOR_EXCHANGE_SLOTS].row = 1;
                    }
                } else if (menu_pad_repeated & BUTTON_LEFT && oldColumn == materia_cursors[CURSOR_EXCHANGE_SLOTS].column && exchange_holds == 0) {
                    PlayMateriaMenuSound(SOUND_CURSOR);
                    materia_cursors[CURSOR_EXCHANGE_ROWS].row = materia_cursors[CURSOR_EXCHANGE_SLOTS].row + 1;
                    exchange_part = PART_ROWS;
                }
                break;
            case PART_LIST:
                MenuCursorMove(&materia_cursors[CURSOR_EXCHANGE_LIST]);
                if (menu_pad_pressed & BUTTON_LEFT && materia_cursors[CURSOR_EXCHANGE_LIST].scrollState == 0) {
                    PlayMateriaMenuSound(SOUND_CURSOR);
                    exchange_part = PART_SLOTS;
                }
                break;
            case PART_ROWS:
                oldColumn = materia_cursors[CURSOR_EXCHANGE_ROWS].column;      /* not used */
                oldRow = materia_cursors[CURSOR_EXCHANGE_ROWS].row;
                MenuCursorMove(&materia_cursors[CURSOR_EXCHANGE_ROWS]);
                if (menu_pad_pressed & BUTTON_RIGHT && materia_cursors[CURSOR_EXCHANGE_ROWS].row != 0 && exchange_holds == 0) {
                    PlayMateriaMenuSound(SOUND_CURSOR);
                    exchange_part = PART_SLOTS;
                    materia_cursors[CURSOR_EXCHANGE_SLOTS].row = materia_cursors[CURSOR_EXCHANGE_ROWS].row - 1;
                } else if (menu_pad_repeated & BUTTON_DOWN && oldRow == materia_cursors[CURSOR_EXCHANGE_ROWS].row) {
                    if (exchange_row < last) {
                        PlayMateriaMenuSound(SOUND_CURSOR);
                        exchange_row++;
                        materia_cursors[CURSOR_EXCHANGE_ROWS].row = 0;
                    } else if (exchange_row == CHARACTERS_SEEN - 1 && exchange_first < more) {
                        PlayMateriaMenuSound(SOUND_CURSOR);
                        exchange_slide_way = SLIDE_DOWN;
                        exchange_slide_step = -1;
                        materia_cursors[CURSOR_EXCHANGE_ROWS].row = 0;
                    }
                } else if (menu_pad_repeated & BUTTON_UP && oldRow == materia_cursors[CURSOR_EXCHANGE_ROWS].row) {
                    if (exchange_row != 0) {
                        PlayMateriaMenuSound(SOUND_CURSOR);
                        exchange_row--;
                        materia_cursors[CURSOR_EXCHANGE_ROWS].row = 2;
                    } else if (exchange_first > 0) {
                        PlayMateriaMenuSound(SOUND_CURSOR);
                        exchange_slide_way = SLIDE_UP;
                        exchange_slide_step = -7;
                        exchange_first--;
                        materia_cursors[CURSOR_EXCHANGE_ROWS].row = 2;
                    }
                }
                break;
            }
        }
    } else {
        switch (exchange_slide_way) {
        case SLIDE_UP:
            exchange_slide_step++;
            if (exchange_slide_step == 0) {
                exchange_slide_way = exchange_slide_step = 0;
            }
            break;
        case SLIDE_DOWN:
            exchange_slide_step--;
            if (exchange_slide_step == -8) {
                exchange_first++;
                exchange_slide_way = exchange_slide_step = 0;
            }
            break;
        }
    }
}
