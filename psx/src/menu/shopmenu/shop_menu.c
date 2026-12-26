/* The shop: buying items and materia, and selling them. */
#include "shop_menu.h"

/*
 * @routine shopmenu 801D01B8 ShopIsNegative
 * WHAT IT DOES: Tells whether a number is below 0.
 * HOW: One comparison.
 * Entry: the number. Exit: 1 if it is, else 0.
 */
s32 ShopIsNegative(s32 number)
{
    return number < 0;
}

/*
 * @routine shopmenu 801D0F90 CountMateriaInStock
 * WHAT IT DOES: Counts how many of one kind of materia lie in the stock.
 * HOW: It looks at the number of every place.
 * Entry: the materia's number, 255 for an empty place. Exit: the count.
 */
s32 CountMateriaInStock(s32 number)
{
    s32 i;
    s32 count;

    if (number == NOTHING) {
        return 0;
    }
    for (i = 0, count = 0; i < MATERIA_PLACES; i++) {
        if ((savedGame.materiaStock[i] & 0xFF) == number) {
            count++;
        }
    }
    return count;
}

/*
 * @routine shopmenu 801D0FE0 ChooseShop
 * WHAT IT DOES: Chooses the shop that is opened.
 * HOW: The shop's record tells its title and who talks.
 * Entry: the shop's number. Exit: shop_number the shop, shop_title the title, shop_speech the speech.
 */
void ChooseShop(s32 shop)
{
#ifdef JAPAN
    menu_draw_flag = 0;
#else
    menu_draw_flag = 1;
#endif
    shop_number = shop;
    shop_speech = shops[shop].speech;
    shop_title = shops[shop].title;
    shop_unread = 0;
}

/*
 * @routine shopmenu 801D104C GetMateriaSellingPrice
 * WHAT IT DOES: Gives the gil a materia of the stock sells for.
 * HOW: It is worth its AP. A mastered one is worth 70 times its price. Materia with a price of 1 sells for 1.
 * Entry: the word of the materia, -1 for an empty place. Exit: the gil.
 */
s32 GetMateriaSellingPrice(s32 materia)
{
    s32 price;
    s32 worth;

    if (materia == NO_MATERIA) {
        return 0;
    }
    price = shop_prices->materia[materia & 0xFF];
    if (price == 1) {
        return 1;
    }
    worth = (u32)materia >> 8;
    if (worth == 0xFFFFFF) {
        worth = price * 70;
    }
    return worth;
}

/*
 * @routine shopmenu 801D10B0 GetMasteredMateriaPrice
 * WHAT IT DOES: Gives the gil a materia sells for once it is mastered.
 * HOW: 70 times its price, but 1 where the price is 1.
 * Entry: the word of the materia, -1 for an empty place. Exit: the gil.
 */
s32 GetMasteredMateriaPrice(s32 materia)
{
    s32 price;

    if (materia == NO_MATERIA) {
        return 0;
    }
    price = shop_prices->materia[materia & 0xFF];
    if (price == 1) {
        return 1;
    }
    return price * 70;
}

/*
 * @routine shopmenu 801D1104 DrawShopTitleLow
 * WHAT IT DOES: Draws the window with the shop's title.
 * HOW: Half the title's width is taken off, so it stands in the middle.
 * Entry: nothing. Exit: nothing.
 */
void DrawShopTitleLow(void)
{
    MarkMenuPart(128);
    DrawMenuTextLow(shop_title_window.x + 59 - GetTextWidthLow(shop_titles[shop_title]) / 2, 11, shop_titles[shop_title],
                  COLOUR_WHITE);
    DrawMenuWindowLow(&shop_title_window);
}

/*
 * @routine shopmenu 801D11A4 DrawShopComparisonLow
 * WHAT IT DOES: Draws the nine characters, and for a weapon or an armor what it would do to attack and defense.
 * HOW: The members of the party get a frame that grows bright and dark. For each character with a record it
 *      draws the portrait. If the thing under the cursor is a weapon or an armor the character can wear,
 *      the old and the new figures stand beside it, green when they grow and red when they fall.
 * Entry: the frame's number. Exit: nothing.
 */
void DrawShopComparisonLow(s32 frame)
{
    RECT area;
    s32 i;
    s32 x;
    s32 y;
    s32 column;
    s32 light;
    s32 number;
    s32 attack;
    s32 oldAttack;
    s32 defense;
    s32 oldDefense;

    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.partyMembers[i] != NOBODY) {
            number = savedGame.partyMembers[i];
            x = number % 3 * 114 + 14;
            y = number / 3 * 25 + 145;
            light = frame & 0x7F;
            if (light > 63) {
                light = 127 - light;
            }
            DrawGreyOutlineLow(x, y, 24, 24, light * 4);
        }
    }
    SetMenuTextLimit(2);
    for (i = 0; i < RECORDS; i++) {
        if (savedGame.availableCharacters >> i & 1) {
            column = i % 3;             /* worked out and not used */
            x = i % 3 * 114 + 14;
            y = i / 3 * 25 + 145;
            DrawCharacterPortraitLow(x, y, 24, 24, i > 4 ? 48 : 0, i % 5 * 48, 48, 48, i, 0);
            SET_RECT(area, 0, 0, 256, 256);
            DrawModeAdd(0, 1, 63, &area);
            attack = weaponTable[savedGame.characterRecords[i].weapon].attack;
            oldAttack = attack;
            defense = armorRecords[savedGame.characterRecords[i].armor].defense;
            oldDefense = defense;
            number = shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].number;
            switch (shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].kind) {
            case GOODS_ITEM:
                if (number < FIRST_WEAPON) {
                    continue;
                }
                if (number < FIRST_ARMOR) {
                    if (!(weaponTable[number - FIRST_WEAPON].wielders >> i & 1)) {
                        continue;
                    }
                    attack = weaponTable[number - FIRST_WEAPON].attack;
                } else if (number < FIRST_ACCESSORY) {
                    if (!(armorRecords[number - FIRST_ARMOR].wearers >> i & 1)) {
                        continue;
                    }
                    defense = armorRecords[number - FIRST_ARMOR].defense;
                } else if (number < ITEM_KINDS) {
                    continue;
                }
                break;
            case GOODS_MATERIA:
                continue;
            case GOODS_NOTHING:
                continue;
            }
            if (attack > oldAttack) {
                light = COLOUR_GREEN;
            } else if (attack < oldAttack) {
                light = COLOUR_RED;
            } else {
                light = COLOUR_WHITE;
            }
#ifdef JAPAN
            DrawMenuSignsLow(x + 29, y + 4, shop_figure_letters[0], COLOUR_BLUE);
#else
            DrawMenuTextLow(x + 29, y + 14, shop_figure_letters[1], COLOUR_BLUE);
            DrawMenuTextLow(x + 29, y + 2, shop_figure_letters[0], COLOUR_BLUE);
#endif
            DrawNumberLow(x + 48, y + 4, oldAttack, 3, COLOUR_WHITE);
            DrawMenuSignLow(x + 69, y + 4, SIGN_ARROW, COLOUR_BLUE);
            DrawNumberLow(x + 77, y + 4, attack, 3, light);
            if (defense > oldDefense) {
                light = COLOUR_GREEN;
            } else if (defense < oldDefense) {
                light = COLOUR_RED;
            } else {
                light = COLOUR_WHITE;
            }
#ifdef JAPAN
            DrawMenuSignsLow(x + 29, y + 16, shop_figure_letters[1], COLOUR_BLUE);
#endif
            DrawNumberLow(x + 48, y + 16, oldDefense, 3, COLOUR_WHITE);
            DrawMenuSignLow(x + 69, y + 16, SIGN_ARROW, COLOUR_BLUE);
            DrawNumberLow(x + 77, y + 16, defense, 3, light);
            SET_RECT(area, 0, 0, 256, 256);
            DrawModeAdd(0, 1, 63, &area);
        }
    }
    SetMenuTextLimit(128);
}

/*
 * @routine shopmenu 801D16D4 CountOwnedShopGoods
 * WHAT IT DOES: Tells how many of the thing under the cursor of the shop's list lie in the stock.
 * HOW: Items are counted in their word of the stock, materia one by one. An unknown kind gives no number.
 * Entry: nothing. Exit: the count.
 */
s32 CountOwnedShopGoods(void)
{
    s32 number;
    s32 count;

    number = shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].number;
    switch (shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].kind) {
    case GOODS_ITEM:
        count = FindItem(number);
        if (count == NO_ITEM) {
            count = 0;
        } else {
            count >>= 9;
        }
        break;
    case GOODS_MATERIA:
        count = CountMateriaInStock(number & 0xFF);
        break;
    case GOODS_NOTHING:
        count = 0;
        break;
    }
    return count;
}

/*
 * @routine shopmenu 801D17B0 CountEquippedMateria
 * WHAT IT DOES: Counts how many of one kind of materia the characters wear.
 * HOW: It looks through the slots of the weapon and of the armor of every character with a record.
 * Entry: the materia's number, 255 for an empty place. Exit: the count.
 */
s32 CountEquippedMateria(s32 number)
{
    s32 count;
    s32 i;
    s32 j;

    if (number == NOTHING) {
        return 0;
    }
    count = 0;
    for (i = 0; i < RECORDS; i++) {
        if (savedGame.availableCharacters >> i & 1) {
            for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                if ((savedGame.characterRecords[i].weaponMateria[j] & 0xFF) == (number & 0xFF)) {
                    count++;
                }
            }
            for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                if ((savedGame.characterRecords[i].armorMateria[j] & 0xFF) == (number & 0xFF)) {
                    count++;
                }
            }
        }
    }
    return count;
}

/*
 * @routine shopmenu 801D1868 CountEquippedShopGoods
 * WHAT IT DOES: Counts how many of the thing under the cursor of the shop's list the characters wear.
 * HOW: Every character with a record has one weapon, one armor, one accessory, and 16 materia slots.
 * Entry: nothing. Exit: the count.
 */
s32 CountEquippedShopGoods(void)
{
    s32 count;
    s32 i;
    s32 j;
    s32 number;

    count = 0;
    number = shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].number;
    for (i = 0; i < RECORDS; i++) {
        if (savedGame.availableCharacters >> i & 1) {
            switch (shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].kind) {
            case GOODS_ITEM:
                if (number < FIRST_WEAPON) {
                    break;
                }
                if (number < FIRST_ARMOR) {
                    if (savedGame.characterRecords[i].weapon + FIRST_WEAPON == number) {
                        count++;
                    }
                } else if (number < FIRST_ACCESSORY) {
                    if (savedGame.characterRecords[i].armor + FIRST_ARMOR == number) {
                        count++;
                    }
                } else if (number < ITEM_KINDS) {
                    if (savedGame.characterRecords[i].accessory + FIRST_ACCESSORY == number) {
                        count++;
                    }
                }
                break;
            case GOODS_MATERIA:
                for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                    if ((savedGame.characterRecords[i].weaponMateria[j] & 0xFF) == (number & 0xFF)) {
                        count++;
                    }
                }
                for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                    if ((savedGame.characterRecords[i].armorMateria[j] & 0xFF) == (number & 0xFF)) {
                        count++;
                    }
                }
                break;
            case GOODS_NOTHING:
                break;
            }
        }
    }
    return count;
}

/*
 * @routine shopmenu 801D1A2C CountEquippedItem
 * WHAT IT DOES: Counts how many characters wear one weapon, armor or accessory.
 * HOW: The number says which of the three it is. Other items give 0. For an accessory it looks at the armor
 *      by mistake, so the count is wrong.
 * Entry: the item's number. Exit: the count.
 */
s32 CountEquippedItem(s32 item)
{
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < RECORDS; i++) {
        if (savedGame.availableCharacters >> i & 1) {
            if (item < FIRST_WEAPON) {
                continue;
            }
            if (item < FIRST_ARMOR) {
                if (savedGame.characterRecords[i].weapon + FIRST_WEAPON == item) {
                    count++;
                }
            } else if (item < FIRST_ACCESSORY) {
                if (savedGame.characterRecords[i].armor + FIRST_ARMOR == item) {
                    count++;
                }
            } else if (item < ITEM_KINDS) {
                if (savedGame.characterRecords[i].armor + FIRST_ACCESSORY == item) {
                    count++;
                }
            }
        }
    }
    return count;
}

/*
 * @routine shopmenu 801D1AE0 StartShopScreen
 * WHAT IT DOES: Gets the shop ready.
 * HOW: It sets the prices and three cursors, saves three parts of the video memory that the shop paints
 *      over, and loads the portraits of all characters.
 * Entry: nothing. Exit: shop_step the first step.
 */
void StartShopScreen(void)
{
    RECT unused;

    shop_prices = &shop_price_table;
    MenuCursorInit(&shop_cursors[STEP_CHOICE], 0, 0, 3, 1, 0, 0, 3, 1, 0, 0, 1, 0, 0);
    MenuCursorInit(&shop_cursors[STEP_SELL_ITEMS], 0, 0, 2, ROWS_OWNED, 0, 0, 2, 160, 0, 0, 2, 0, 0);
    MenuCursorInit(&shop_cursors[STEP_SELL_MATERIA], 0, 0, 1, ROWS_OWNED, 0, 0, 1, MATERIA_PLACES, 0, 0, 0, 0, 0);
    PartyPalettesStore(shop_saved_portrait_palettes);
    DrawSync(0);
    MenuPictureAreaStore(shop_saved_texture);
    DrawSync(0);
    AllPalettesStore(shop_saved_palettes);
    DrawSync(0);
    PortraitsLoadAll();
    shop_step = STEP_CHOICE;
}

/*
 * @routine shopmenu 801D1C4C GetShopBuyLimit
 * WHAT IT DOES: Tells how many more of the thing under the cursor can be bought.
 * HOW: 99 less what is worn and what lies in the stock.
 * Entry: nothing. Exit: the count.
 */
s32 GetShopBuyLimit(void)
{
    return AMOUNT_MOST - CountOwnedShopGoods() - CountEquippedShopGoods();
}

/*
 * @routine shopmenu 801D1C84 IsMateriaPlaceFree
 * WHAT IT DOES: Tells whether the stock of materia has an empty place.
 * HOW: It looks at all places, also after it found one.
 * Entry: nothing. Exit: 1 if there is one, else 0.
 */
s32 IsMateriaPlaceFree(void)
{
    s32 found;
    s32 i;

    found = 0;
    for (i = 0; i < MATERIA_PLACES; i++) {
        if (savedGame.materiaStock[i] == NO_MATERIA) {
            found = 1;
        }
    }
    return found;
}

/*
 * @routine shopmenu 801D1CC4 UpdateShopScreen
 * WHAT IT DOES: Draws the shop and does what the buttons ask, for one picture.
 * HOW: shop_step is the step; the steps that ask for a number draw the list behind them too. Items sell for
 *      half their price, materia for its AP. The buttons only count while the shop is fully open.
 * Entry: the frame's number, for things that blink. Exit: shop_state is SHOP_CLOSED when the shop is left. It is declared
 *        to give a number, but gives none.
 */
s32 UpdateShopScreen(s32 frame)
{
    RECT window;
    RECT area;
    u8 text[256];
    s32 rows;
    s32 start;
    s32 growth;
    s32 number;
    s32 worn;
    s32 i;
    s32 row;
    s32 line;
    s32 j;
    s32 y;                              /* the height of a row, later the number of rows */
    s32 count;
    s32 owned;
    s32 equipment;
    s32 colour;

    if (shop_state == SHOP_OPENS) {
        if (FadeTileStep(-10) == 0) {
            shop_state = SHOP_OPEN;
        }
    } else if (shop_state == SHOP_CLOSES && FadeTileStep(10) == 255) {
        shop_state = SHOP_CLOSED;
    }
    shop_materia_info = shop_materia_facts;
    materia_info = shop_materia_facts;
    DrawShopTitleLow();
    switch (shop_step) {
    case STEP_SELL_CHOICE:
        MarkMenuPart(128);
        DrawWindowHand(shop_windows[WINDOW_SELL_CHOICE].x + 6 + shop_cursors[STEP_SELL_CHOICE].column * SELL_CHOICE_WIDTH - 19,
                      shop_windows[WINDOW_SELL_CHOICE].y + 8);
        DrawMenuTextLow(shop_windows[WINDOW_SELL_CHOICE].x + 12, shop_windows[WINDOW_SELL_CHOICE].y + 6,
                      shop_labels[LABEL_SELL_CHOICES], COLOUR_WHITE);
        DrawMenuWindowLow(&shop_windows[WINDOW_SELL_CHOICE]);
        if (frame & 2) {
            DrawWindowHand(shop_windows[WINDOW_CHOICE].x + shop_cursors[STEP_CHOICE].column * 30 - 19,
                          shop_windows[WINDOW_CHOICE].y + 8);
        }
        DrawMenuTextLow(shop_windows[WINDOW_CHOICE].x + 8, shop_windows[WINDOW_CHOICE].y + 6, shop_labels[LABEL_CHOICES],
                      COLOUR_WHITE);
        DrawMenuWindowLow(&shop_windows[WINDOW_CHOICE]);
        DrawMenuWindowLow(&shop_windows[WINDOW_ITEMS]);
        DrawMenuTextLow(12, 11, shop_speeches[shop_speech][SAYS_SELL], COLOUR_WHITE);
        break;
    case STEP_CHOICE:
        MarkMenuPart(128);
        DrawMenuTextLow(12, 11, shop_speeches[shop_speech][SAYS_WELCOME], COLOUR_WHITE);
        DrawWindowHand(shop_windows[WINDOW_CHOICE].x + shop_cursors[STEP_CHOICE].column * 30 - 19,
                      shop_windows[WINDOW_CHOICE].y + 8);
        DrawMenuTextLow(shop_windows[WINDOW_CHOICE].x + 8, shop_windows[WINDOW_CHOICE].y + 6, shop_labels[LABEL_CHOICES],
                      COLOUR_WHITE);
        DrawMenuWindowLow(&shop_windows[WINDOW_CHOICE]);
        break;
    case STEP_SELL_MATERIA:
        owned = CountMateriaInStock(savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                      + shop_cursors[STEP_SELL_MATERIA].firstRow] & 0xFF);
        worn = CountEquippedMateria(savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                     + shop_cursors[STEP_SELL_MATERIA].firstRow] & 0xFF);
        DrawWindowHand(208, shop_cursors[STEP_SELL_MATERIA].row * 12 + 100);
        DrawMenuTextLow(12, 11, shop_speeches[shop_speech][SAYS_SELL], COLOUR_WHITE);
        if (savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row + shop_cursors[STEP_SELL_MATERIA].firstRow]
            != NO_MATERIA) {
            DrawMenuTextLow(16, shop_windows[WINDOW_MATERIA_HELP].y + 6,
                          GetKernelText(TEXTS_MATERIA,
                                        savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                                + shop_cursors[STEP_SELL_MATERIA].firstRow] & 0xFF,
                                        TEXT_HELP),
                          COLOUR_WHITE);
        }
        MarkMenuPart(10);
        materia_info_only = 1;
        ApplyMateria(savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                              + shop_cursors[STEP_SELL_MATERIA].firstRow]);
        DrawShopMateriaDetailsLow(savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                              + shop_cursors[STEP_SELL_MATERIA].firstRow],
                      frame, &shop_draw_environments[shop_picture]);
        SET_RECT(area, 0, 5, 364, 219);
        DrawAreaAdd(&shop_draw_environments[shop_picture], &area);
        rows = shop_cursors[STEP_SELL_MATERIA].scrollState != 0 ? ROWS_OWNED + 1 : ROWS_OWNED;
        for (i = 0; i < rows; i++) {
            if (savedGame.materiaStock[i + shop_cursors[STEP_SELL_MATERIA].firstRow] != NO_MATERIA) {
                DrawMenuTextLow(246, i * 12 + 98 + shop_cursors[STEP_SELL_MATERIA].rowStep * 3,
                              GetMateriaName(savedGame.materiaStock[i + shop_cursors[STEP_SELL_MATERIA].firstRow]
                                            & 0xFF),
                              COLOUR_WHITE);
            }
        }
        shop_scroll_bar.visibleRows = ROWS_OWNED;
        shop_scroll_bar.totalRows = MATERIA_PLACES;
        shop_scroll_bar.firstRow = shop_cursors[STEP_SELL_MATERIA].firstRow;
        shop_scroll_bar.x = 352;
        shop_scroll_bar.y = 97;
        shop_scroll_bar.w = 10;
        shop_scroll_bar.h = 121;
        DrawScrollBarLow(&shop_scroll_bar);
        for (i = 0; i < rows; i++) {
            colour = GetMateriaColour(savedGame.materiaStock[i + shop_cursors[STEP_SELL_MATERIA].firstRow] & 0xFF);
            if (savedGame.materiaStock[i + shop_cursors[STEP_SELL_MATERIA].firstRow] != NO_MATERIA) {
                DrawMenuSpriteLow(232, i * 12 + 98 + shop_cursors[STEP_SELL_MATERIA].rowStep * 3, 128, 32, 16, 16, colour,
                              0);
            }
        }
        SET_RECT(area, 0, 97, 364, 121);
        DrawAreaAdd(&shop_draw_environments[shop_picture], &area);
#ifdef JAPAN
        DrawMenuSignsLow(shop_windows[WINDOW_FIGURES].x - 38, shop_windows[WINDOW_FIGURES].y - 4, shop_labels[LABEL_GIL_REMAINING], COLOUR_BLUE);
        DrawNumberLow(shop_windows[WINDOW_FIGURES].x + 35, shop_windows[WINDOW_FIGURES].y - 4,
                      GetMateriaSellingPrice(savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                            + shop_cursors[STEP_SELL_MATERIA].firstRow])
                          + savedGame.partyGil,
                      10, COLOUR_WHITE);
        DrawMenuSignsLow(18, shop_windows[WINDOW_FIGURES].y - 1, shop_labels[LABEL_MASTER_PRICE], COLOUR_BLUE);
        DrawNumberLow(124, shop_windows[WINDOW_FIGURES].y - 1,
                      GetMasteredMateriaPrice(savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                            + shop_cursors[STEP_SELL_MATERIA].firstRow]),
                      10, COLOUR_WHITE);
        DrawMenuSignsLow(18, shop_windows[WINDOW_FIGURES].y - 13, shop_labels[LABEL_AP_PRICE], COLOUR_BLUE);
        DrawNumberLow(124, shop_windows[WINDOW_FIGURES].y - 13,
                      GetMateriaSellingPrice(savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                            + shop_cursors[STEP_SELL_MATERIA].firstRow]),
                      10, COLOUR_WHITE);
        DrawMenuSignsLow(shop_windows[WINDOW_FIGURES].x + 18, shop_windows[WINDOW_FIGURES].y + 11, shop_labels[LABEL_GIL], COLOUR_BLUE);
        DrawNumberLow(shop_windows[WINDOW_FIGURES].x + 35, shop_windows[WINDOW_FIGURES].y + 11, savedGame.partyGil, 10,
                      COLOUR_WHITE);
        DrawMenuSignsLow(18, shop_windows[WINDOW_FIGURES].y + 11, shop_labels[LABEL_OWNED], COLOUR_BLUE);
        DrawNumberLow(35, shop_windows[WINDOW_FIGURES].y + 11, owned, 8, COLOUR_WHITE);
        DrawMenuSignsLow(113, shop_windows[WINDOW_FIGURES].y + 11, shop_labels[LABEL_EQUIPPED], COLOUR_BLUE);
        DrawNumberLow(138, shop_windows[WINDOW_FIGURES].y + 11, worn, 8, COLOUR_WHITE);
        SET_RECT(area, 0, 0, 255, 255);
        DrawModeAdd(0, 1, 63, &area);
#else
        DrawNumberLow(shop_windows[WINDOW_FIGURES].x + 35, shop_windows[WINDOW_FIGURES].y - 4,
                      GetMateriaSellingPrice(savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                            + shop_cursors[STEP_SELL_MATERIA].firstRow])
                          + savedGame.partyGil,
                      10, COLOUR_WHITE);
        DrawNumberLow(124, shop_windows[WINDOW_FIGURES].y - 1,
                      GetMasteredMateriaPrice(savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                            + shop_cursors[STEP_SELL_MATERIA].firstRow]),
                      10, COLOUR_WHITE);
        DrawNumberLow(124, shop_windows[WINDOW_FIGURES].y - 13,
                      GetMateriaSellingPrice(savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                            + shop_cursors[STEP_SELL_MATERIA].firstRow]),
                      10, COLOUR_WHITE);
        DrawNumberLow(shop_windows[WINDOW_FIGURES].x + 35, shop_windows[WINDOW_FIGURES].y + 11, savedGame.partyGil, 10,
                      COLOUR_WHITE);
        DrawNumberLow(35, shop_windows[WINDOW_FIGURES].y + 11, owned, 8, COLOUR_WHITE);
        DrawNumberLow(138, shop_windows[WINDOW_FIGURES].y + 11, worn, 8, COLOUR_WHITE);
        SET_RECT(area, 0, 0, 255, 255);
        DrawModeAdd(0, 1, 63, &area);
        DrawMenuTextLow(shop_windows[WINDOW_FIGURES].x + 18, shop_windows[WINDOW_FIGURES].y + 9, shop_labels[LABEL_GIL],
                      COLOUR_BLUE);
        DrawMenuTextLow(18, shop_windows[WINDOW_FIGURES].y + 9, shop_labels[LABEL_OWNED], COLOUR_BLUE);
        DrawMenuTextLow(113, shop_windows[WINDOW_FIGURES].y + 9, shop_labels[LABEL_EQUIPPED], COLOUR_BLUE);
        DrawMenuTextLow(shop_windows[WINDOW_FIGURES].x - 38, shop_windows[WINDOW_FIGURES].y - 6,
                      shop_labels[LABEL_GIL_REMAINING], COLOUR_BLUE);
        DrawMenuTextLow(18, shop_windows[WINDOW_FIGURES].y - 3, shop_labels[LABEL_MASTER_PRICE], COLOUR_BLUE);
        DrawMenuTextLow(18, shop_windows[WINDOW_FIGURES].y - 15, shop_labels[LABEL_AP_PRICE], COLOUR_BLUE);
#endif
        DrawMenuWindowLow(&shop_windows[WINDOW_MATERIA_FIGURES]);
        DrawMenuWindowLow(&shop_windows[WINDOW_MATERIA_HELP]);
        DrawMenuWindowLow(&shop_windows[WINDOW_MATERIA_INFO]);
        DrawMenuWindowLow(&shop_windows[WINDOW_MATERIA_LIST]);
        break;
    case STEP_BUY_AMOUNT:
        number = shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].number;
        shop_windows[WINDOW_AMOUNT].y = shop_windows[WINDOW_GOODS].y + 6 + shop_cursors[STEP_BUY].row * 16;
        SET_RECT(area, 0, 0, 256, 256);
        SetMenuRect(&window, shop_windows[WINDOW_AMOUNT].x - 230 + shop_windows[WINDOW_AMOUNT].w,
                      shop_windows[WINDOW_AMOUNT].y + shop_windows[WINDOW_AMOUNT].h - 3, 230, 48);
        DrawNumberLow(shop_windows[WINDOW_AMOUNT].x + 40, shop_windows[WINDOW_AMOUNT].y + 10, shop_amount, 10,
                      COLOUR_WHITE);
        DrawNumberLow(shop_windows[WINDOW_AMOUNT].x + 40, shop_windows[WINDOW_AMOUNT].y + 23,
                      shop_prices->items[number & ITEM_NUMBER] * shop_amount, 10, COLOUR_WHITE);
#ifdef JAPAN
        DrawMenuSignsLow(shop_windows[WINDOW_AMOUNT].x + 6, shop_windows[WINDOW_AMOUNT].y + 10, shop_labels[LABEL_AMOUNT], COLOUR_BLUE);
        DrawMenuSignsLow(shop_windows[WINDOW_AMOUNT].x + 6, shop_windows[WINDOW_AMOUNT].y + 23, shop_labels[LABEL_TOTAL], COLOUR_BLUE);
        DrawModeAdd(0, 1, 63, &area);
#else
        DrawModeAdd(0, 1, 63, &area);
        DrawMenuTextLow(shop_windows[WINDOW_AMOUNT].x + 6, shop_windows[WINDOW_AMOUNT].y + 8, shop_labels[LABEL_AMOUNT],
                      COLOUR_BLUE);
        DrawMenuTextLow(shop_windows[WINDOW_AMOUNT].x + 6, shop_windows[WINDOW_AMOUNT].y + 21, shop_labels[LABEL_TOTAL],
                      COLOUR_BLUE);
#endif
        DrawMenuWindowLow(&shop_windows[WINDOW_AMOUNT]);
        if (number >= FIRST_WEAPON && number < FIRST_ARMOR) {
            equipment = 1;
        } else if (number >= FIRST_ARMOR && number < FIRST_ACCESSORY) {
            equipment = 2;
        } else {
            equipment = 0;
        }
        if (equipment != 0) {
            DrawMenuTextLow(window.x + 16, window.y + 9, GetKernelText(TEXTS_BATTLE, WORD_SLOT, TEXT_NAME),
                          COLOUR_BLUE);
            DrawMenuTextLow(window.x + 16, window.y + 29, GetKernelText(TEXTS_BATTLE, WORD_GROWTH, TEXT_NAME),
                          COLOUR_BLUE);
            switch (equipment) {
            case 1:
                DrawShopMateriaSlotsLow(window.x + 92, window.y + 9, weaponTable[number - FIRST_WEAPON].materiaSlots);
                growth = weaponTable[number - FIRST_WEAPON].materiaGrowth;
                break;
            case 2:
                DrawShopMateriaSlotsLow(window.x + 92, window.y + 9, armorRecords[number - FIRST_ARMOR].materiaSlots);
                growth = armorRecords[number - FIRST_ARMOR].materiaGrowth;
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
            DrawMenuTextLow(window.x + 146 - GetTextWidthLow(shop_growth_texts[growth]) / 2, window.y + 29, shop_growth_texts[growth],
                          COLOUR_WHITE);
            DrawModeAdd(0, 1, 63, &area);
            DrawMenuWindowLow(&window);
        }
    case STEP_BUY:
        MarkMenuPart(128);
        owned = CountOwnedShopGoods();
        worn = CountEquippedShopGoods();
        switch (shop_step) {
        case STEP_BUY:
            DrawMenuTextLow(12, 11, shop_speeches[shop_speech][SAYS_BUY], COLOUR_WHITE);
            break;
        case STEP_BUY_AMOUNT:
            DrawMenuTextLow(12, 11, shop_speeches[shop_speech][SAYS_BUY_AMOUNT], COLOUR_WHITE);
            break;
        }
#ifdef JAPAN
        DrawMenuSignsLow(shop_windows[WINDOW_FIGURES].x + 18, shop_windows[WINDOW_FIGURES].y + 10, shop_labels[LABEL_GIL], COLOUR_BLUE);
        DrawNumberLow(shop_windows[WINDOW_FIGURES].x + 35, shop_windows[WINDOW_FIGURES].y + 22, savedGame.partyGil, 10,
                      COLOUR_WHITE);
        DrawMenuSignsLow(shop_windows[WINDOW_FIGURES].x + 18, shop_windows[WINDOW_FIGURES].y + 44, shop_labels[LABEL_OWNED], COLOUR_BLUE);
        DrawNumberLow(shop_windows[WINDOW_FIGURES].x + 35, shop_windows[WINDOW_FIGURES].y + 56, owned, 10, COLOUR_WHITE);
        DrawMenuSignsLow(shop_windows[WINDOW_FIGURES].x + 18, shop_windows[WINDOW_FIGURES].y + 68, shop_labels[LABEL_EQUIPPED], COLOUR_BLUE);
        DrawNumberLow(shop_windows[WINDOW_FIGURES].x + 35, shop_windows[WINDOW_FIGURES].y + 80, worn, 10, COLOUR_WHITE);
        SET_RECT(area, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 63, &area);
#else
        DrawNumberLow(shop_windows[WINDOW_FIGURES].x + 35, shop_windows[WINDOW_FIGURES].y + 22, savedGame.partyGil, 10,
                      COLOUR_WHITE);
        DrawNumberLow(shop_windows[WINDOW_FIGURES].x + 35, shop_windows[WINDOW_FIGURES].y + 56, owned, 10, COLOUR_WHITE);
        DrawNumberLow(shop_windows[WINDOW_FIGURES].x + 35, shop_windows[WINDOW_FIGURES].y + 80, worn, 10, COLOUR_WHITE);
        SET_RECT(area, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 63, &area);
        DrawMenuTextLow(shop_windows[WINDOW_FIGURES].x + 18, shop_windows[WINDOW_FIGURES].y + 10, shop_labels[LABEL_GIL],
                      COLOUR_BLUE);
        DrawMenuTextLow(shop_windows[WINDOW_FIGURES].x + 18, shop_windows[WINDOW_FIGURES].y + 44, shop_labels[LABEL_OWNED],
                      COLOUR_BLUE);
        DrawMenuTextLow(shop_windows[WINDOW_FIGURES].x + 18, shop_windows[WINDOW_FIGURES].y + 68,
                      shop_labels[LABEL_EQUIPPED], COLOUR_BLUE);
#endif
        number = shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].number;
        switch (shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].kind) {
        case GOODS_ITEM:
            DrawMenuTextLow(16, shop_windows[WINDOW_HELP].y + 6, GetKernelText(TEXTS_ITEMS, number, TEXT_HELP),
                          COLOUR_WHITE);
            break;
        case GOODS_MATERIA:
            DrawMenuTextLow(16, shop_windows[WINDOW_HELP].y + 6,
                          GetKernelText(TEXTS_MATERIA, number & 0xFF, TEXT_HELP), COLOUR_WHITE);
            break;
        case GOODS_NOTHING:
            break;
        }
        SET_RECT(area, 0, 5, 364, 219);
        DrawAreaAdd(&shop_draw_environments[shop_picture], &area);
        rows = shop_cursors[STEP_BUY].scrollState != 0 ? ROWS_FOR_SALE + 1 : ROWS_FOR_SALE;
        for (row = 0; row < rows; row++) {
            if (row + shop_cursors[STEP_BUY].firstRow >= shops[shop_number].goodsCount) {
                break;
            }
            y = shop_cursors[STEP_BUY].rowStep * 4 + shop_windows[WINDOW_GOODS].y + 8 + row * 16;
            number = shops[shop_number].goods[row + shop_cursors[STEP_BUY].firstRow].number;
            switch (shops[shop_number].goods[row + shop_cursors[STEP_BUY].firstRow].kind) {
            case GOODS_ITEM:
                DrawMenuTextLow(44, y, GetKernelText(TEXTS_ITEMS, number, TEXT_NAME), COLOUR_WHITE);
                DrawShopItemIconLow(26, y - 3, number, 0);
                DrawNumberLow(156, y, shop_prices->items[number & ITEM_NUMBER], 10, COLOUR_WHITE);
                break;
            case GOODS_MATERIA:
                DrawMenuTextLow(40, y, GetKernelText(TEXTS_MATERIA, number & 0xFF, TEXT_NAME), COLOUR_WHITE);
                colour = GetMateriaColour(number & 0xFF);
                DrawMenuSpriteLow(26, y, 128, 32, 16, 16, colour, 0);
                DrawNumberLow(156, y, shop_prices->materia[number & 0xFF], 10, COLOUR_WHITE);
                break;
            case GOODS_NOTHING:
                break;
            }
            SET_RECT(area, 0, 0, 256, 256);
            DrawModeAdd(0, 1, 63, &area);
        }
        if (shops[shop_number].goodsCount > ROWS_FOR_SALE) {
            shop_scroll_bar.visibleRows = ROWS_FOR_SALE;
            shop_scroll_bar.totalRows = shops[shop_number].goodsCount;
            shop_scroll_bar.firstRow = shop_cursors[STEP_BUY].firstRow;
            shop_scroll_bar.x = shop_windows[WINDOW_GOODS].x + shop_windows[WINDOW_GOODS].w - 13;
            shop_scroll_bar.y = shop_windows[WINDOW_GOODS].y + 3;
            shop_scroll_bar.w = 10;
            shop_scroll_bar.h = shop_windows[WINDOW_GOODS].h - 6;
            DrawScrollBarLow(&shop_scroll_bar);
        }
        SET_RECT(area, shop_windows[WINDOW_GOODS].x, shop_windows[WINDOW_GOODS].y + 4, shop_windows[WINDOW_GOODS].w,
                 shop_windows[WINDOW_GOODS].h - 7);
        DrawAreaAdd(&shop_draw_environments[shop_picture], &area);
        if (shop_step != STEP_BUY_AMOUNT) {
            DrawWindowHand(0, shop_windows[WINDOW_GOODS].y + 11 + shop_cursors[STEP_BUY].row * 16);
        } else if (frame & 2) {
            DrawWindowHand(0, shop_windows[WINDOW_GOODS].y + 11 + shop_cursors[STEP_BUY].row * 16);
        }
        DrawShopComparisonLow(frame);
        DrawMenuWindowLow(&shop_windows[WINDOW_HELP]);
        DrawMenuWindowLow(&shop_windows[WINDOW_PARTY]);
        DrawMenuWindowLow(&shop_windows[WINDOW_FIGURES]);
        DrawMenuWindowLow(&shop_windows[WINDOW_GOODS]);
        break;
    case STEP_SELL_AMOUNT:
        if (shop_cursors[STEP_SELL_ITEMS].column == 0) {
            start = shop_amount_slide * 36 + 182;
        } else {
            start = -(shop_amount_slide * 36);
        }
        owned = savedGame.itemStock[shop_cursors[STEP_SELL_ITEMS].column + shop_cursors[STEP_SELL_ITEMS].row * 2
                                     + shop_cursors[STEP_SELL_ITEMS].firstRow * 2]
                >> 9;
        worn = CountEquippedItem(savedGame.itemStock[shop_cursors[STEP_SELL_ITEMS].column + shop_cursors[STEP_SELL_ITEMS].row * 2
                                     + shop_cursors[STEP_SELL_ITEMS].firstRow * 2]
                             & ITEM_NUMBER);
        number = savedGame.itemStock[shop_cursors[STEP_SELL_ITEMS].column + shop_cursors[STEP_SELL_ITEMS].row * 2
                                     + shop_cursors[STEP_SELL_ITEMS].firstRow * 2]
                 & ITEM_NUMBER;
        DrawMenuTextLow(12, 11, shop_speeches[shop_speech][SAYS_SELL_AMOUNT], COLOUR_WHITE);
#ifdef JAPAN
        DrawNumberLow(start + 83, 60, shop_amount, 10, COLOUR_WHITE);
        DrawNumberLow(start + 83, 72, (shop_prices->items[number & ITEM_NUMBER] >> 1) * shop_amount, 10, COLOUR_WHITE);
        DrawMenuSignsLow(start + 18, 60, shop_labels[LABEL_AMOUNT], COLOUR_BLUE);
        DrawMenuSignsLow(start + 18, 72, shop_labels[LABEL_TOTAL], COLOUR_BLUE);
        DrawMenuSignsLow(start + 18, 84, shop_labels[LABEL_GIL_REMAINING], COLOUR_BLUE);
        DrawNumberLow(start + 83, 96,
                      savedGame.partyGil + (shop_prices->items[number & ITEM_NUMBER] >> 1) * shop_amount, 10,
                      COLOUR_WHITE);
        DrawMenuSignsLow(start + 66, 135, shop_labels[LABEL_GIL], COLOUR_BLUE);
        DrawNumberLow(start + 83, 147, savedGame.partyGil, 10, COLOUR_WHITE);
        DrawMenuSignsLow(start + 66, 169, shop_labels[LABEL_OWNED], COLOUR_BLUE);
        DrawNumberLow(start + 83, 181, owned, 10, COLOUR_WHITE);
        DrawMenuSignsLow(start + 66, 193, shop_labels[LABEL_EQUIPPED], COLOUR_BLUE);
        DrawNumberLow(start + 83, 205, worn, 10, COLOUR_WHITE);
#else
        DrawMenuTextLow(start + 18, 58, shop_labels[LABEL_AMOUNT], COLOUR_BLUE);
        DrawMenuTextLow(start + 18, 70, shop_labels[LABEL_TOTAL], COLOUR_BLUE);
        DrawMenuTextLow(start + 18, 82, shop_labels[LABEL_GIL_REMAINING], COLOUR_BLUE);
        DrawMenuTextLow(start + 66, 133, shop_labels[LABEL_GIL], COLOUR_BLUE);
        DrawMenuTextLow(start + 66, 167, shop_labels[LABEL_OWNED], COLOUR_BLUE);
        DrawMenuTextLow(start + 66, 191, shop_labels[LABEL_EQUIPPED], COLOUR_BLUE);
        DrawNumberLow(start + 83, 60, shop_amount, 10, COLOUR_WHITE);
        DrawNumberLow(start + 83, 72, (shop_prices->items[number & ITEM_NUMBER] >> 1) * shop_amount, 10, COLOUR_WHITE);
        DrawNumberLow(start + 83, 96,
                      savedGame.partyGil + (shop_prices->items[number & ITEM_NUMBER] >> 1) * shop_amount, 10,
                      COLOUR_WHITE);
        DrawNumberLow(start + 83, 147, savedGame.partyGil, 10, COLOUR_WHITE);
        DrawNumberLow(start + 83, 181, owned, 10, COLOUR_WHITE);
        DrawNumberLow(start + 83, 205, worn, 10, COLOUR_WHITE);
#endif
        SET_RECT(area, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 63, &area);
        SetMenuRect(&window, start, 50, 170, 171);
        DrawMenuWindowLow(&window);
        if (shop_amount_slide != 0) {
            shop_amount_slide--;
        }
    case STEP_SELL_ITEMS:
        if (shop_step == STEP_SELL_AMOUNT) {
            if (frame & 2) {
                DrawWindowHand(shop_cursors[STEP_SELL_ITEMS].column * 166 + 3,
                              shop_cursors[STEP_SELL_ITEMS].row * 16 + 60);
            }
        } else {
            DrawMenuTextLow(12, 11, shop_speeches[shop_speech][SAYS_SELL], COLOUR_WHITE);
            DrawWindowHand(shop_cursors[STEP_SELL_ITEMS].column * 166 + 3, shop_cursors[STEP_SELL_ITEMS].row * 16 + 60);
        }
        number = (shop_cursors[STEP_SELL_ITEMS].row + shop_cursors[STEP_SELL_ITEMS].firstRow) * 2
                 + shop_cursors[STEP_SELL_ITEMS].column;
        if (savedGame.itemStock[number] != NO_ITEM) {
            DrawMenuTextLow(16, 35, GetKernelText(TEXTS_ITEMS, savedGame.itemStock[number] & ITEM_NUMBER, TEXT_HELP),
                          COLOUR_WHITE);
        }
        SET_RECT(area, 0, 5, 364, 219);
        DrawAreaAdd(&shop_draw_environments[shop_picture], &area);
        shop_scroll_bar.visibleRows = ROWS_OWNED;
        shop_scroll_bar.totalRows = 160;
        shop_scroll_bar.firstRow = shop_cursors[STEP_SELL_ITEMS].firstRow;
        shop_scroll_bar.x = 352;
        shop_scroll_bar.y = 53;
        shop_scroll_bar.w = 10;
        shop_scroll_bar.h = 165;
        DrawScrollBarLow(&shop_scroll_bar);
        MarkMenuPart(9);
        rows = shop_cursors[STEP_SELL_ITEMS].scrollState == 0 ? ROWS_OWNED : ROWS_OWNED + 1;
        for (line = 0; line < rows; line++) {
            start = (shop_cursors[STEP_SELL_ITEMS].firstRow + line) * 2;
            for (j = 0; j < 2; j++) {
                if (savedGame.itemStock[start + j] != NO_ITEM) {
                    number = savedGame.itemStock[start + j] & ITEM_NUMBER;
                    colour = GetItemRestrictions(number) & NOT_FOR_SALE ? COLOUR_GREY : COLOUR_WHITE;
                    DrawMenuTextLow(j * 166 + ITEM_NAME_LEFT, line * 16 + 58 + shop_cursors[STEP_SELL_ITEMS].rowStep * 4,
                                  GetKernelText(TEXTS_ITEMS, number, TEXT_NAME), colour);
                }
            }
        }
        for (line = 0; line < rows; line++) {
            start = (shop_cursors[STEP_SELL_ITEMS].firstRow + line) * 2;
            for (j = 0; j < 2; j++) {
                if (savedGame.itemStock[start + j] != NO_ITEM) {
                    number = savedGame.itemStock[start + j] & ITEM_NUMBER;
                    count = savedGame.itemStock[start + j] >> 9;
                    colour = GetItemRestrictions(number) & NOT_FOR_SALE ? COLOUR_GREY : COLOUR_WHITE;
                    DrawShopItemIconLow(j * 166 + ITEM_ICON_LEFT, line * 16 + 56 + shop_cursors[STEP_SELL_ITEMS].rowStep * 4, number, 0);
                    DrawMenuSignLow(j * 166 + ITEM_TIMES_LEFT, line * 16 + 60 + shop_cursors[STEP_SELL_ITEMS].rowStep * 4, SIGN_TIMES,
                                  colour);
                    DrawNumberLow(j * 166 + ITEM_COUNT_LEFT, line * 16 + 59 + shop_cursors[STEP_SELL_ITEMS].rowStep * 4, count, 3,
                                  colour);
                }
            }
        }
        SET_RECT(area, 0, 53, 364, 165);
        DrawAreaAdd(&shop_draw_environments[shop_picture], &area);
        DrawMenuWindowLow(&shop_windows[WINDOW_HELP]);
        DrawMenuWindowLow(&shop_windows[WINDOW_ITEMS]);
        break;
    }
    SET_RECT(area, 0, 0, 256, 256);
    DrawModeAdd(0, 1, 63, &area);
    DrawMenuWindowLow(&shop_windows[WINDOW_MESSAGE]);
    if (shop_state == SHOP_OPEN) {
        MenuCursorMove(&shop_cursors[shop_step]);
        switch (shop_step) {
        case STEP_CHOICE:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                switch (shop_cursors[STEP_CHOICE].column) {
                case 0:
                    PlayShopMenuSound(SOUND_CURSOR);
                    y = shops[shop_number].goodsCount > ROWS_FOR_SALE ? ROWS_FOR_SALE
                                                                          : shops[shop_number].goodsCount;
                    MenuCursorInit(&shop_cursors[STEP_BUY], 0, 0, 1, y, 0, 0, 1, shops[shop_number].goodsCount,
                                  0, 0, 0, 0, 0);
                    shop_step = STEP_BUY;
                    break;
                case 1:
                    MenuCursorInit(&shop_cursors[STEP_SELL_CHOICE], 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0);
                    shop_step = STEP_SELL_CHOICE;
                    break;
                case 2:
                    PlayShopMenuSound(SOUND_CURSOR);
                    shop_state = SHOP_CLOSED;
                    break;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                shop_state = SHOP_CLOSES;
                PlayShopMenuSound(SOUND_BACK);
            }
            break;
        case STEP_BUY:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                number = shops[shop_number]
                             .goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow]
                             .number;
                switch (shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].kind) {
                case GOODS_ITEM:
                    if (shop_prices->items[number] <= savedGame.partyGil && GetShopBuyLimit() > 0) {
                        PlayShopMenuSound(SOUND_CURSOR);
                        shop_step = STEP_BUY_AMOUNT;
                        shop_amount = 1;
                    } else {
                        PlayShopMenuSound(SOUND_WRONG);
                    }
                    break;
                case GOODS_MATERIA:
                    number &= 0xFF;
                    if (shop_prices->materia[number] <= savedGame.partyGil) {
                        if (IsMateriaPlaceFree()) {
                            AddMateria(number);
                            savedGame.partyGil -= shop_prices->materia[number];
                            PlayShopMenuSound(SOUND_TRADE);
                        } else {
                            PlayShopMenuSound(SOUND_WRONG);
                        }
                    } else {
                        PlayShopMenuSound(SOUND_WRONG);
                    }
                    break;
                case GOODS_NOTHING:
                    break;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                shop_step = STEP_CHOICE;
                PlayShopMenuSound(SOUND_BACK);
            }
            break;
        case STEP_SELL_ITEMS:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                number = savedGame.itemStock[shop_cursors[STEP_SELL_ITEMS].row * 2 + shop_cursors[STEP_SELL_ITEMS].column
                                     + shop_cursors[STEP_SELL_ITEMS].firstRow * 2];
                if (number != NO_ITEM && !(GetItemRestrictions(number & ITEM_NUMBER) & NOT_FOR_SALE)) {
                    PlayShopMenuSound(SOUND_CURSOR);
                    shop_amount_slide = 10;
                    shop_amount = 1;
                    shop_step = STEP_SELL_AMOUNT;
                } else {
                    PlayShopMenuSound(SOUND_WRONG);
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                shop_step = STEP_SELL_CHOICE;
                PlayShopMenuSound(SOUND_BACK);
            }
            break;
        case STEP_SELL_MATERIA:
            if (shop_cursors[STEP_SELL_MATERIA].scrollState == 0) {
                if (menu_pad_pressed & BUTTON_CIRCLE) {
                    if (savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                + shop_cursors[STEP_SELL_MATERIA].firstRow]
                        != NO_MATERIA) {
                        PlayShopMenuSound(SOUND_TRADE);
                        savedGame.partyGil += GetMateriaSellingPrice(
                            savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                    + shop_cursors[STEP_SELL_MATERIA].firstRow]);
                        savedGame.materiaStock[shop_cursors[STEP_SELL_MATERIA].row
                                                + shop_cursors[STEP_SELL_MATERIA].firstRow] = NO_MATERIA;
                    } else {
                        PlayShopMenuSound(SOUND_WRONG);
                    }
                } else if (menu_pad_pressed & BUTTON_CROSS) {
                    shop_step = STEP_SELL_CHOICE;
                    PlayShopMenuSound(SOUND_BACK);
                }
            }
            break;
        case STEP_BUY_AMOUNT:
            number = shops[shop_number].goods[shop_cursors[STEP_BUY].row + shop_cursors[STEP_BUY].firstRow].number;
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                TakeGil(shop_prices->items[number] * shop_amount);
                PlayShopMenuSound(SOUND_TRADE);
                AddItem(number | shop_amount << 9);
                shop_step = STEP_BUY;
            } else if (menu_pad_repeated & BUTTON_RIGHT && shop_amount < GetShopBuyLimit()) {
                if (shop_prices->items[number] * (shop_amount + 1) <= savedGame.partyGil) {
                    shop_amount++;
                }
            } else if (menu_pad_repeated & BUTTON_UP && shop_amount + 10 < GetShopBuyLimit()) {
                if (shop_prices->items[number] * (shop_amount + 10) <= savedGame.partyGil) {
                    shop_amount += 10;
                }
            } else if (menu_pad_repeated & BUTTON_LEFT) {
                shop_amount--;
                if (shop_amount < 1) {
                    shop_amount = 1;
                }
            } else if (menu_pad_repeated & BUTTON_DOWN) {
                shop_amount -= 10;
                if (shop_amount < 1) {
                    shop_amount = 1;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                shop_step = STEP_BUY;
                PlayShopMenuSound(SOUND_BACK);
            }
            break;
        case STEP_SELL_AMOUNT:
            if (shop_amount_slide == 0) {
                count = savedGame.itemStock[shop_cursors[STEP_SELL_ITEMS].row * 2 + shop_cursors[STEP_SELL_ITEMS].column
                                     + shop_cursors[STEP_SELL_ITEMS].firstRow * 2]
                        >> 9;
                number = savedGame.itemStock[shop_cursors[STEP_SELL_ITEMS].row * 2 + shop_cursors[STEP_SELL_ITEMS].column
                                     + shop_cursors[STEP_SELL_ITEMS].firstRow * 2]
                         & ITEM_NUMBER;
                if (menu_pad_pressed & BUTTON_CIRCLE) {
                    TakeItem(number | shop_amount << 9);
                    AddGil((shop_prices->items[number] >> 1) * shop_amount);
                    PlayShopMenuSound(SOUND_TRADE);
                    shop_step = STEP_SELL_ITEMS;
                } else if (menu_pad_pressed & BUTTON_CROSS) {
                    shop_step = STEP_SELL_ITEMS;
                    PlayShopMenuSound(SOUND_BACK);
                } else if (menu_pad_repeated & BUTTON_RIGHT && shop_amount < count) {
                    shop_amount++;
                } else if (menu_pad_repeated & BUTTON_UP && shop_amount + 10 < count) {
                    shop_amount += 10;
                } else if (menu_pad_repeated & BUTTON_LEFT) {
                    shop_amount--;
                    if (shop_amount < 1) {
                        shop_amount = 1;
                    }
                } else if (menu_pad_repeated & BUTTON_DOWN) {
                    shop_amount -= 10;
                    if (shop_amount < 1) {
                        shop_amount = 1;
                    }
                }
            }
            break;
        case STEP_SELL_CHOICE:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayShopMenuSound(SOUND_CURSOR);
                if (shop_cursors[STEP_SELL_CHOICE].column != 0) {
                    MenuCursorInit(&shop_cursors[STEP_SELL_MATERIA], 0, 0, 1, ROWS_OWNED, 0, 0, 1, MATERIA_PLACES, 0, 0,
                                  0, 0, 0);
                    shop_step = STEP_SELL_MATERIA;
                } else {
                    shop_step = STEP_SELL_ITEMS;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                shop_step = STEP_CHOICE;
                PlayShopMenuSound(SOUND_BACK);
            }
            break;
        }
    }
}

/*
 * @routine shopmenu 801D40A8 RestoreShopVideoMemory
 * WHAT IT DOES: Puts the video memory back as it was before the shop.
 * HOW: The three parts that StartShopScreen saved are loaded again.
 * Entry: nothing. Exit: nothing.
 */
void RestoreShopVideoMemory(void)
{
    PartyPalettesLoad(shop_saved_portrait_palettes);
    MenuPictureAreaLoad(shop_saved_texture);
    AllPalettesLoad(shop_saved_palettes);
    VSync(0);
    PutDispEnv(&shop_display_environments[0]);
    PutDrawEnv(&shop_draw_environments[1]);
}

/*
 * @routine shopmenu 801D4118 RunShopMenu
 * WHAT IT DOES: Runs a shop until the player leaves it.
 * HOW: It draws one picture while the other is shown and changes them over.
 * Entry: the shop's number. Exit: nothing.
 */
void RunShopMenu(s32 shop)
{
    s32 frame;

    MenuPicturesSetUp(shop_draw_environments, shop_display_environments);
    ChooseShop(shop);
    shop_state = SHOP_OPENS;
    frame = 0;
    StartShopScreen();
    shop_picture = 0;
    while (1) {
        PadUpdateMenus();
        PacketPlaceSet(window_packet_buffers[shop_picture]);
        shop_draw_list = &shop_draw_lists[shop_picture];
        ClearOTag(shop_draw_list, 1);
        DrawListSet(shop_draw_list);
        UpdateShopScreen(frame);
        if (shop_state == SHOP_CLOSED) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&shop_display_environments[shop_picture]);
        PutDrawEnv(&shop_draw_environments[shop_picture]);
        DrawOTag(shop_draw_list);
        frame++;
        shop_picture ^= 1;
    }
    RestoreShopVideoMemory();
    VSync(0);
    PutDispEnv(&shop_display_environments[1]);
    PutDrawEnv(&shop_draw_environments[0]);
}
