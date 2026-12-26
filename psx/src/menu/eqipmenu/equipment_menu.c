/* The equipment menu: the three things a member of the party wears, the list of those that could be
 * worn instead, and what changing them does to attack and defense. */
#include "../menu.h"

#define LIST_MOST 48                    /* the longest list of equipment */
#define ROWS_SEEN 8
#define FIGURES 7                       /* attack, attack %, defense, defense %, magic attack, magic defense, magic defense % */

/* Rows of the equipment, and of equipment_cursors[0]. */
#define WEAPON 0
#define ARMOR 1
#define ACCESSORY 2

#define STEP_EQUIPMENT 0                /* equipment_step: the cursor is on what is worn */
#define STEP_LIST 1                     /* on the list */

/* Texts of equipment_menu_texts. */
#define TEXT_FIGURES 10
#define TEXT_SLOT 17
#define TEXT_GROWTH 18
#define TEXT_GROWTHS 19                 /* nothing, normal, double, triple, and an empty one */

/* Words of the battle's texts, which the Japanese release takes for the slots and the growth. */
#define WORD_SLOT 40
#define WORD_GROWTH 41

#ifdef JAPAN
#define MENU_TEXT_BYTES 14              /* the room of one text of the menu */
#define ACCESSORY_LEFT 198              /* where the name of the accessory worn begins */
#define SLOT_WORD GetKernelText(TEXTS_BATTLE, WORD_SLOT, TEXT_NAME)
#define GROWTH_WORD GetKernelText(TEXTS_BATTLE, WORD_GROWTH, TEXT_NAME)
#else
#define MENU_TEXT_BYTES 12
#define ACCESSORY_LEFT 182
#define SLOT_WORD equipment_menu_texts[TEXT_SLOT]
#define GROWTH_WORD equipment_menu_texts[TEXT_GROWTH]
#endif

extern u8 equipment_menu_texts[][MENU_TEXT_BYTES];
extern RECT equipment_menu_windows[];
extern u8 equipment_list[];
extern MenuCursor equipment_cursors[];
extern s32 equipment_member;
extern s32 equipment_step;
extern s32 equipment_changed;
extern ScrollBar equipment_scroll_bar;
extern s32 equipment_list_length;

extern void DrawMenuSignsLow(s32 x, s32 y, u8 *text, s32 colour);
extern void PlayEquipMenuSound(s32 sound);

/*
 * @routine eqipmenu 801D0184 DrawEquipmentSlotsLow
 * WHAT IT DOES: Draws the materia slots of a weapon or an armor.
 * HOW: The links lie over the slots, so they are drawn first. Slots 3 and 7 are the right ends of a
 *      pair. Slots from 5 up have the look of equipment that lets materia grow.
 * Entry: the place and the eight slots. Exit: nothing.
 */
void DrawEquipmentSlotsLow(s32 x, s32 y, u8 *slots)
{
    RECT frame;
    s32 i;

    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (slots[i] != 0 && (slots[i] == 3 || slots[i] == 7)) {
            DrawMenuSpriteLow(x + i * 16 - 8, y, 112, 48, 16, 16, 1, 0);
        }
    }
    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        if (slots[i] != 0) {
            if (slots[i] > 4) {
                DrawMenuSpriteLow(x + i * 16, y, 128, 48, 16, 16, 1, 0);
            } else {
                DrawMenuSpriteLow(x + i * 16, y, 112, 32, 16, 16, 1, 0);
            }
        }
    }
    frame.x = x - 2;
    frame.y = y;
    frame.w = 128;
    frame.h = 11;
    DrawRectFrameLow(&frame);
    DrawModeAdd(0, 1, 31, NULL);
}

/*
 * @routine eqipmenu 801D0314 ListFittingEquipment
 * WHAT IT DOES: Lists the weapons, armor or accessories of the stock that the member can wear.
 * HOW: It goes through all places of the stock. The tables of equipment say with one bit for each
 *      character who can wear a thing. The rest of the list is filled with 255.
 * Entry: 0 weapons, 1 armor, 2 accessories. Exit: equipment_list the list, equipment_list_length its length.
 */
void ListFittingEquipment(s32 kind)
{
    s32 i;
    s32 count;
    s32 item;

    switch (kind) {
    case WEAPON:
        for (i = 0, count = 0; i < ITEM_KINDS; i++) {
            if (savedGame.itemStock[i] == NO_ITEM) {
                continue;
            }
            item = savedGame.itemStock[i] & ITEM_NUMBER;
            if (item >= FIRST_WEAPON && item < FIRST_ARMOR) {
                item -= FIRST_WEAPON;
                if (weaponTable[item].wielders >> savedGame.partyMembers[equipment_member] & 1) {
                    equipment_list[count++] = item;
                }
            }
        }
        break;
    case ARMOR:
        for (i = 0, count = 0; i < ITEM_KINDS; i++) {
            if (savedGame.itemStock[i] == NO_ITEM) {
                continue;
            }
            item = savedGame.itemStock[i] & ITEM_NUMBER;
            if (item >= FIRST_ARMOR && item < FIRST_ACCESSORY) {
                item -= FIRST_ARMOR;
                if (armorRecords[item].wearers >> savedGame.partyMembers[equipment_member] & 1) {
                    equipment_list[count++] = item;
                }
            }
        }
        break;
    case ACCESSORY:
        for (i = 0, count = 0; i < ITEM_KINDS; i++) {
            if (savedGame.itemStock[i] == NO_ITEM) {
                continue;
            }
            item = savedGame.itemStock[i] & ITEM_NUMBER;
            if (item >= FIRST_ACCESSORY && item < FIRST_ACCESSORY + 64) {
                item -= FIRST_ACCESSORY;
                if (accessoryRecords[item].wearers >> savedGame.partyMembers[equipment_member] & 1) {
                    equipment_list[count++] = item;
                }
            }
        }
        break;
    }
    for (equipment_list_length = count; count < LIST_MOST; count++) {
        equipment_list[count] = NOTHING;
    }
}

/*
 * @routine eqipmenu 801D0574 OpenEquipMenu
 * WHAT IT DOES: Opens the equipment menu for the chosen member of the party.
 * HOW: It sets the first step and the two cursors.
 * Entry: menu_member the member. Exit: nothing.
 */
void OpenEquipMenu(void)
{
    equipment_step = STEP_EQUIPMENT;
    equipment_changed = 0;
    equipment_member = menu_member;
    MenuCursorInit(&equipment_cursors[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    MenuCursorInit(&equipment_cursors[1], 0, 0, 1, ROWS_SEEN, 0, 0, 1, 16, 0, 0, 0, 0, 0);
}

/*
 * @routine eqipmenu 801D064C EquipmentMenuClose
 * WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void EquipmentMenuClose(void)
{
}

/*
 * @routine eqipmenu 801D0654 DrawEquipmentStatsLow
 * WHAT IT DOES: Draws the seven figures the equipment gives, and beside them what they would be with
 *               the thing under the cursor.
 * HOW: A figure that grows is green, one that falls red, one that stays white. Equipment gives no
 *      magic attack, so that row is always 0. An accessory changes no figure here.
 * Entry: the place of the first row. Exit: nothing.
 */
void DrawEquipmentStatsLow(s32 x, s32 y)
{
    s32 oldAttack;
    s32 oldAccuracy;
    s32 oldDefense;
    s32 oldEvade;
    s32 oldMagicAttack;
    s32 oldMagicDefense;
    s32 oldMagicEvade;
    s32 attack;
    s32 accuracy;
    s32 defense;
    s32 evade;
    s32 magicAttack;
    s32 magicDefense;
    s32 magicEvade;
    s32 character;
    s32 item;
    s32 colour;
    s32 i;

    character = savedGame.partyMembers[equipment_member];
    for (i = 0; i < FIGURES; i++) {
#ifdef JAPAN
        DrawMenuSignsLow(x, y + i * 12, equipment_menu_texts[i + TEXT_FIGURES], COLOUR_BLUE);
#else
        DrawMenuTextLow(x, y + i * 12 - 3, equipment_menu_texts[i + TEXT_FIGURES], COLOUR_BLUE);
    }
    for (i = 0; i < FIGURES; i++) {
#endif
        DrawMenuSignLow(x + 116, y + i * 12, 218, COLOUR_BLUE);
    }
    attack = weaponTable[savedGame.characterRecords[characterRecordNumbers[character]].weapon].attack;
    accuracy = weaponTable[savedGame.characterRecords[characterRecordNumbers[character]].weapon].accuracy;
    defense = armorRecords[savedGame.characterRecords[characterRecordNumbers[character]].armor].defense;
    evade = armorRecords[savedGame.characterRecords[characterRecordNumbers[character]].armor].evade;
    magicDefense = armorRecords[savedGame.characterRecords[characterRecordNumbers[character]].armor].magicDefense;
    magicEvade = armorRecords[savedGame.characterRecords[characterRecordNumbers[character]].armor].magicEvade;
    magicAttack = 0;
    oldAttack = attack;
    oldAccuracy = accuracy;
    oldDefense = defense;
    oldEvade = evade;
    oldMagicDefense = magicDefense;
    oldMagicEvade = magicEvade;
    oldMagicAttack = magicAttack;
    DrawNumberLow(x + 88, y, attack, 3, COLOUR_WHITE);
    DrawNumberLow(x + 88, y + 12, accuracy, 3, COLOUR_WHITE);
    DrawNumberLow(x + 88, y + 24, defense, 3, COLOUR_WHITE);
    DrawNumberLow(x + 88, y + 36, evade, 3, COLOUR_WHITE);
    DrawNumberLow(x + 88, y + 48, magicAttack, 3, COLOUR_WHITE);
    DrawNumberLow(x + 88, y + 60, magicDefense, 3, COLOUR_WHITE);
    DrawNumberLow(x + 88, y + 72, magicEvade, 3, COLOUR_WHITE);
    if (equipment_step != STEP_EQUIPMENT) {
        if (equipment_cursors[0].row != ACCESSORY) {
            switch (equipment_cursors[0].row) {
            case WEAPON:
                item = equipment_list[equipment_cursors[1].row + equipment_cursors[1].firstRow];
                attack = weaponTable[item].attack;
                accuracy = weaponTable[item].accuracy;
                break;
            case ARMOR:
                item = equipment_list[equipment_cursors[1].row + equipment_cursors[1].firstRow];
                defense = armorRecords[item].defense;
                evade = armorRecords[item].evade;
                magicDefense = armorRecords[item].magicDefense;
                magicEvade = armorRecords[item].magicEvade;
                break;
            }
        }
        if (attack > oldAttack) {
            colour = COLOUR_GREEN;
        } else if (attack < oldAttack) {
            colour = COLOUR_RED;
        } else {
            colour = COLOUR_WHITE;
        }
        DrawNumberLow(x + 130, y, attack, 3, colour);
        if (accuracy > oldAccuracy) {
            colour = COLOUR_GREEN;
        } else if (accuracy < oldAccuracy) {
            colour = COLOUR_RED;
        } else {
            colour = COLOUR_WHITE;
        }
        DrawNumberLow(x + 130, y + 12, accuracy, 3, colour);
        if (defense > oldDefense) {
            colour = COLOUR_GREEN;
        } else if (defense < oldDefense) {
            colour = COLOUR_RED;
        } else {
            colour = COLOUR_WHITE;
        }
        DrawNumberLow(x + 130, y + 24, defense, 3, colour);
        if (evade > oldEvade) {
            colour = COLOUR_GREEN;
        } else if (evade < oldEvade) {
            colour = COLOUR_RED;
        } else {
            colour = COLOUR_WHITE;
        }
        DrawNumberLow(x + 130, y + 36, evade, 3, colour);
        if (magicAttack > oldMagicAttack) {
            colour = COLOUR_GREEN;
        } else if (magicAttack < oldMagicAttack) {
            colour = COLOUR_RED;
        } else {
            colour = COLOUR_WHITE;
        }
        DrawNumberLow(x + 130, y + 48, magicAttack, 3, colour);
        if (magicDefense > oldMagicDefense) {
            colour = COLOUR_GREEN;
        } else if (magicDefense < oldMagicDefense) {
            colour = COLOUR_RED;
        } else {
            colour = COLOUR_WHITE;
        }
        DrawNumberLow(x + 130, y + 60, magicDefense, 3, colour);
        if (magicEvade > oldMagicEvade) {
            colour = COLOUR_GREEN;
        } else if (magicEvade < oldMagicEvade) {
            colour = COLOUR_RED;
        } else {
            colour = COLOUR_WHITE;
        }
        DrawNumberLow(x + 130, y + 72, magicEvade, 3, colour);
    }
}

/*
 * @routine eqipmenu 801D0BD0 RunEquipMenu
 * WHAT IT DOES: One picture of the equipment menu: draws all of it and does what the buttons ask.
 * HOW: What is drawn first lies on top, so the windows come last. L1 and R1 go to another member,
 *      square to the materia menu, triangle takes the accessory off. Cross goes back, and to the
 *      materia menu if a weapon or an armor was changed. Materia for which the new thing has no slot
 *      go to the stock.
 * Entry: the number of the picture; while the list is open the first cursor blinks with it. Exit: no result,
 *        though it is declared with one.
 */
s32 RunEquipMenu(s32 frame)
{
    RECT unusedArea;
    RECT area;
    SavedCharacter *characters;
    u8 *slots;
    s32 record;
    s32 growth;
    s32 item;
    s32 old;
    s32 rows;
    s32 i;
    s32 j;

    DrawMenuTitleLow(menu_picture);
    record = characterRecordNumbers[savedGame.partyMembers[equipment_member]];
    characters = savedGame.characterRecords;
    if (equipment_step == STEP_LIST) {
        if (equipment_list_length > ROWS_SEEN) {
            equipment_scroll_bar.visibleRows = ROWS_SEEN;
            equipment_scroll_bar.totalRows = equipment_list_length;
            equipment_scroll_bar.firstRow = equipment_cursors[1].firstRow;
            equipment_scroll_bar.x = 352;
            equipment_scroll_bar.y = 85;
            equipment_scroll_bar.w = 10;
            equipment_scroll_bar.h = 133;
            DrawScrollBarLow(&equipment_scroll_bar);
        }
        MarkMenuPart(9);
        rows = equipment_list_length > ROWS_SEEN ? ROWS_SEEN : equipment_list_length;
        if (equipment_cursors[1].scrollState != 0) {
            rows++;
        }
        for (i = 0; i < rows; i++) {
            switch (equipment_cursors[0].row) {
            case WEAPON:
                item = equipment_list[i + equipment_cursors[1].firstRow] + FIRST_WEAPON;
                break;
            case ARMOR:
                item = equipment_list[i + equipment_cursors[1].firstRow] + FIRST_ARMOR;
                break;
            case ACCESSORY:
                item = equipment_list[i + equipment_cursors[1].firstRow] + FIRST_ACCESSORY;
                break;
            }
            DrawMenuTextLow(246, i * 16 + 90 + equipment_cursors[1].rowStep * 4, GetItemName(item), COLOUR_WHITE);
        }
    }
    area.x = 178;
    area.y = 85;
    area.w = 186;
    area.h = 133;
    DrawAreaAdd(&menu_draw_envs[menu_picture], &area);
    switch (equipment_step) {
    case STEP_EQUIPMENT:
        DrawWindowHand(124, equipment_cursors[0].row * 16 + 13);
        if (equipment_cursors[0].row != ACCESSORY) {
            DrawMenuTextLow(16, equipment_menu_windows[2].y + 10, SLOT_WORD, COLOUR_BLUE);
            DrawMenuTextLow(16, equipment_menu_windows[2].y + 30, GROWTH_WORD, COLOUR_BLUE);
            switch (equipment_cursors[0].row) {
            case WEAPON:
                item = savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[equipment_member]]].weapon;
                DrawEquipmentSlotsLow(92, equipment_menu_windows[2].y + 10, weaponTable[item].materiaSlots);
                growth = weaponTable[item].materiaGrowth;
                break;
            case ARMOR:
                item = savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[equipment_member]]].armor;
                DrawEquipmentSlotsLow(92, equipment_menu_windows[2].y + 10, armorRecords[item].materiaSlots);
                growth = armorRecords[item].materiaGrowth;
                break;
            }
            switch (growth) {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            default:
                growth = 4;
                break;
            }
            DrawMenuTextLow(146 - GetTextWidthLow(equipment_menu_texts[growth + TEXT_GROWTHS]) / 2, equipment_menu_windows[2].y + 30,
                          equipment_menu_texts[growth + TEXT_GROWTHS], COLOUR_WHITE);
        }
        break;
    case STEP_LIST:
        if (frame & 2) {
            DrawWindowHand(124, equipment_cursors[0].row * 16 + 13);
        }
        DrawWindowHand(221, equipment_cursors[1].row * 16 + 92);
        if (equipment_cursors[0].row != ACCESSORY) {
            DrawMenuTextLow(16, equipment_menu_windows[2].y + 10, SLOT_WORD, COLOUR_BLUE);
            DrawMenuTextLow(16, equipment_menu_windows[2].y + 30, GROWTH_WORD, COLOUR_BLUE);
            switch (equipment_cursors[0].row) {
            case WEAPON:
                item = equipment_list[equipment_cursors[1].row + equipment_cursors[1].firstRow];
                DrawEquipmentSlotsLow(92, equipment_menu_windows[2].y + 10, weaponTable[item].materiaSlots);
                growth = weaponTable[item].materiaGrowth;
                break;
            case ARMOR:
                item = equipment_list[equipment_cursors[1].row + equipment_cursors[1].firstRow];
                DrawEquipmentSlotsLow(92, equipment_menu_windows[2].y + 10, armorRecords[item].materiaSlots);
                growth = armorRecords[item].materiaGrowth;
                break;
            }
            switch (growth) {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            default:
                growth = 4;
                break;
            }
            DrawMenuTextLow(146 - GetTextWidthLow(equipment_menu_texts[growth + TEXT_GROWTHS]) / 2, equipment_menu_windows[2].y + 30,
                          equipment_menu_texts[growth + TEXT_GROWTHS], COLOUR_WHITE);
        }
        break;
    }
    MarkMenuPart(8);
    for (i = 0; i < 3; i++) {
#ifdef JAPAN
        DrawMenuSignsLow(150, i * 16 + 14, equipment_menu_texts[i], COLOUR_BLUE);
#else
        DrawMenuTextLow(150, i * 16 + 11, equipment_menu_texts[i], COLOUR_BLUE);
#endif
    }
    DrawEquipmentStatsLow(32, equipment_menu_windows[3].y + 12);
    area.x = 0;
    area.y = 0;
    area.w = 256;
    area.h = 256;
    DrawModeAdd(0, 1, 127, &area);
    DrawMemberSummaryLow(66, 13, equipment_member);
    DrawPartyPortraitLow(10, 9, 48, 48, 0, equipment_member * 48 + 56, 48, 48, equipment_member + 13, 0);
    area.x = 0;
    area.y = 0;
    area.w = 256;
    area.h = 256;
    DrawModeAdd(0, 1, 127, &area);
    MarkMenuPart(10);
    DrawMenuTextLow(182, 11, GetItemName(characters[record].weapon + FIRST_WEAPON), COLOUR_WHITE);
    DrawMenuTextLow(182, 27, GetItemName(characters[record].armor + FIRST_ARMOR), COLOUR_WHITE);
    if (characters[record].accessory != NOTHING) {
        DrawMenuTextLow(ACCESSORY_LEFT, 43, GetItemName(characters[record].accessory + FIRST_ACCESSORY), COLOUR_WHITE);
    }
    if (equipment_step == STEP_LIST) {
        switch (equipment_cursors[0].row) {
        case WEAPON:
            DrawMenuTextLow(24, equipment_menu_windows[1].y + 6,
                          GetKernelText(TEXTS_ITEMS, equipment_list[equipment_cursors[1].firstRow + equipment_cursors[1].row] + FIRST_WEAPON, TEXT_HELP),
                          COLOUR_WHITE);
            break;
        case ARMOR:
            DrawMenuTextLow(24, equipment_menu_windows[1].y + 6,
                          GetKernelText(TEXTS_ITEMS, equipment_list[equipment_cursors[1].firstRow + equipment_cursors[1].row] + FIRST_ARMOR, TEXT_HELP),
                          COLOUR_WHITE);
            break;
        case ACCESSORY:
            DrawMenuTextLow(24, equipment_menu_windows[1].y + 6,
                          GetKernelText(TEXTS_ITEMS, equipment_list[equipment_cursors[1].firstRow + equipment_cursors[1].row] + FIRST_ACCESSORY, TEXT_HELP),
                          COLOUR_WHITE);
            break;
        }
    } else {
        switch (equipment_cursors[0].row) {
        case WEAPON:
            DrawMenuTextLow(24, equipment_menu_windows[1].y + 6,
                          GetKernelText(TEXTS_ITEMS,
                                        savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[equipment_member]]].weapon + FIRST_WEAPON, TEXT_HELP),
                          COLOUR_WHITE);
            break;
        case ARMOR:
            DrawMenuTextLow(24, equipment_menu_windows[1].y + 6,
                          GetKernelText(TEXTS_ITEMS,
                                        savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[equipment_member]]].armor + FIRST_ARMOR, TEXT_HELP),
                          COLOUR_WHITE);
            break;
        case ACCESSORY:
            if (savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[equipment_member]]].accessory != NOTHING) {
                DrawMenuTextLow(24, equipment_menu_windows[1].y + 6,
                              GetKernelText(TEXTS_ITEMS,
                                            savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[equipment_member]]].accessory + FIRST_ACCESSORY, TEXT_HELP),
                              COLOUR_WHITE);
            }
            break;
        }
    }
    for (j = 0; j < 5; j++) {
        DrawMenuWindowLow(&equipment_menu_windows[j]);
    }
    if (!GetMenuTransition()) {
        MenuCursorMove(&equipment_cursors[equipment_step]);
        switch (equipment_step) {
        case STEP_EQUIPMENT:
            if (menu_pad_repeated & BUTTON_L1) {
                do {
                    equipment_member--;
                    if (equipment_member < 0) {
                        equipment_member = PARTY_SIZE - 1;
                    }
                } while (savedGame.partyMembers[equipment_member] == NOBODY);
            } else if (menu_pad_repeated & BUTTON_R1) {
                do {
                    equipment_member++;
                    if (equipment_member >= PARTY_SIZE) {
                        equipment_member = 0;
                    }
                } while (savedGame.partyMembers[equipment_member] == NOBODY);
            }
            if (menu_pad_repeated & BUTTON_CROSS) {
                if (equipment_changed != 0 && (materia_menu_allowed != 0 || materia_menu_visible != 0)) {
                    PlayEquipMenuSound(SOUND_CURSOR);
                    StartMenuTransition(4, 3);
                    SetMenuScreen(3);
                    menu_member = equipment_member;
                } else {
                    PlayEquipMenuSound(SOUND_BACK);
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                }
            } else if (menu_pad_pressed & BUTTON_CIRCLE) {
                ListFittingEquipment(equipment_cursors[0].row);
                if (equipment_list_length == 0 || savedGame.equipmentLockFlags & 1) {
                    PlayEquipMenuSound(SOUND_WRONG);
                } else {
                    PlayEquipMenuSound(SOUND_CURSOR);
                    equipment_step = STEP_LIST;
                    rows = equipment_list_length > ROWS_SEEN ? ROWS_SEEN : equipment_list_length;
                    MenuCursorInit(&equipment_cursors[1], 0, 0, 1, rows, 0, 0, 1, equipment_list_length, 0, 0, 0, 0, 0);
                }
            } else if (menu_pad_repeated & BUTTON_SQUARE && (materia_menu_allowed != 0 || materia_menu_visible != 0)) {
                PlayEquipMenuSound(SOUND_CURSOR);
                StartMenuTransition(4, 3);
                SetMenuScreen(3);
                menu_member = equipment_member;
            } else if (menu_pad_repeated & BUTTON_TRIANGLE && !(savedGame.equipmentLockFlags & 1) && equipment_cursors[0].row == ACCESSORY) {
                PlayEquipMenuSound(SOUND_BACK);
                if (characters[record].accessory != NOTHING) {
                    AddItem(characters[record].accessory + FIRST_ACCESSORY | ONE_ITEM);
                }
                characters[record].accessory = NOTHING;
                ComputeMemberStats(equipment_member);
                UpdateCharacterStats(equipment_member);
                UpdatePartyWideBonuses();
            }
            break;
        case STEP_LIST:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayEquipMenuSound(SOUND_EQUIP);
                equipment_step = STEP_EQUIPMENT;
                item = equipment_list[equipment_cursors[1].row + equipment_cursors[1].firstRow];
                switch (equipment_cursors[0].row) {
                case WEAPON:
                    slots = weaponTable[item].materiaSlots;
                    old = characters[record].weapon;
                    characters[record].weapon = item;
                    old += FIRST_WEAPON;
                    item += FIRST_WEAPON;
                    equipment_changed = 1;
                    for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                        if (slots[j] == 0 && characters[record].weaponMateria[j] != NO_MATERIA) {
                            ClearNewMateria();
                            AddNewMateria(characters[record].weaponMateria[j]);
                            ClearNewMateria();
                            characters[record].weaponMateria[j] = NO_MATERIA;
                        }
                    }
                    AddItem(old | ONE_ITEM);
                    break;
                case ARMOR:
                    old = characters[record].armor;
                    characters[record].armor = item;
                    old += FIRST_ARMOR;
                    item += FIRST_ARMOR;
                    equipment_changed = 1;
                    slots = GetArmorSlots(equipment_member);
                    for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                        if (slots[j] == 0 && characters[record].armorMateria[j] != NO_MATERIA) {
                            ClearNewMateria();
                            AddNewMateria(characters[record].armorMateria[j]);
                            ClearNewMateria();
                            characters[record].armorMateria[j] = NO_MATERIA;
                        }
                    }
                    AddItem(old | ONE_ITEM);
                    break;
                case ACCESSORY:
                    old = characters[record].accessory;
                    characters[record].accessory = item;
                    if (old != NOTHING) {
                        old += FIRST_ACCESSORY;
                        AddItem(old | ONE_ITEM);
                    }
                    item += FIRST_ACCESSORY;
                    break;
                }
                TakeItem(item | ONE_ITEM);
                ComputeMemberStats(equipment_member);
                UpdateCharacterStats(equipment_member);
                UpdatePartyWideBonuses();
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                equipment_step = STEP_EQUIPMENT;
            }
            break;
        }
    }
}

/*
 * @routine eqipmenu 801D1B8C EquipmentMenuLoad
 * WHAT IT DOES: Nothing. It stands where a menu loads what it needs.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void EquipmentMenuLoad(void)
{
}
