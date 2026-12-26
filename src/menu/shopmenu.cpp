#include "game.h"

/* WHAT IT DOES: Counts the pieces of one kind of materia in the stock.
 * HOW: Looks through all 200 places.
 * Entry: the kind of materia; 255 stands for none.
 * Exit: how many there are. */
/* @implements 0x0070FEE0 ff7 CountMateriaInStock */
int CountMateriaInStock(int materia)
{
    int place;
    int count;

    if (materia == 255) {
        return 0;
    }
    place = 0;
    for (count = place; place < 200; place++) {
        if ((materiaStock[place] & 0xff) == materia) {
            count++;
        }
    }
    return count;
}

/* WHAT IT DOES: Makes a shop the current one.
 * HOW: Takes the number of its name and of its set of texts from the table of shops.
 * Entry: the number of the shop.
 * Exit: nothing. */
/* @implements 0x0070FF3A ff7 ChooseShop */
void ChooseShop(int shop)
{
    menuDrawFlag = 1;
    shopNumber = shop;
    shopTextSet = shops[shop].textSet;
    shopNameNumber = shops[shop].nameNumber;
    shopUnusedValue = 0;
}

/* WHAT IT DOES: Draws the window with the kind of the shop, on the 640 by 480 screen.
 * HOW: The name stands in the middle of the window, 20 letters a name.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070FF7E ff7 DrawShopTitle */
void DrawShopTitle(void)
{
    MarkMenuPart(128);
    DrawMenuText(shopTitleRect + 118 - GetTextWidth((char *)(shopNameNumber * 20 + (int)(")TEM"))) / 2, 13, (char *)(shopNameNumber * 20 + (int)(")TEM")), 7, 0);
    DrawMenuWindow((MenuRects *)&shopTitleRect, 0.0f);
}

/* WHAT IT DOES: Draws the window with the kind of the shop, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070FFE7 ff7 DrawShopTitleLow */
void DrawShopTitleLow(void)
{
    MarkMenuPart(128);
    DrawMenuTextLow(shopTitleRectLow + 59 - GetTextWidthLow((char *)(shopNameNumber * 20 + (int)(")TEM"))) / 2, 7, (char *)(shopNameNumber * 20 + (int)(")TEM")), 7, 0);
    DrawMenuWindowLow((MenuRects *)&shopTitleRectLow, 0.0f);
}

/* WHAT IT DOES: Draws the portraits of the characters and what the chosen weapon or armour
 *      would change, on the 640 by 480 screen.
 * HOW: A light box pulses around the members of the party. Every character the player can use
 *      gets a portrait, three to a row. Who can use the weapon or the armour under the cursor
 *      also gets the attack and the defence now and with it: yellow when it rises, red when it
 *      falls, white when it stays. Items, accessories and materia show the portraits only.
 * Entry: frame counter, for the pulse.
 * Exit: nothing. */
/* @implements 0x00710050 ff7 DrawShopComparison */
void DrawShopComparison(int frame)
{
    int characterOrGoodsWord;
    int newDefence;
    int isLowerRow;
    int portraitY;
    int portraitX;
    int character;
    int oldAttack;
    int newAttack;
    int ownOldDefence;
    u32 myGlowOrColour;

    for (character = 0; character < 3; character++) {
        if (partyMembers[character] == 255) {
            continue;
        }
        characterOrGoodsWord = partyMembers[character];
        portraitX = characterOrGoodsWord % 3 * 189 + 23;
        portraitY = characterOrGoodsWord / 3 * 54 + 311;
        myGlowOrColour = frame & 0x7f;
        if (myGlowOrColour > 63) {
            myGlowOrColour = 63 - (myGlowOrColour - 64);
        }
        DrawGreyBox(portraitX, portraitY, 40, 51, myGlowOrColour * 4);
    }
    for (character = 0; character < 9; character++) {
        if (!(availableCharacters & 1 << character)) {
            continue;
        }
        myGlowOrColour = character % 3;
        isLowerRow = character > 2;
        portraitX = character % 3 * 189 + 23;
        portraitY = character / 3 * 54 + 311;
        DrawCharacterPortrait(portraitX, portraitY, 40, 51, character, 0x3e4ccccd);
        oldAttack = weaponTable[characterRecords[character].weapon].attack;
        newAttack = oldAttack;
        ownOldDefence = armorTable[characterRecords[character].armor].defense;
        newDefence = ownOldDefence;
        characterOrGoodsWord = *(int *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 8);
        switch (*(s16 *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 4)) {
        case 0:
            if (characterOrGoodsWord < 128) {
                continue;
            }
            if (characterOrGoodsWord < 256) {
                if (weaponTable[characterOrGoodsWord - 128].wielders & 1 << character) {
                    newAttack = weaponTable[characterOrGoodsWord - 128].attack;
                } else {
                    continue;
                }
            } else if (characterOrGoodsWord < 288) {
                if (armorTable[characterOrGoodsWord - 256].wearers & 1 << character) {
                    newDefence = armorTable[characterOrGoodsWord - 256].defense;
                } else {
                    continue;
                }
            } else if (characterOrGoodsWord < 320) {
                continue;
            }
            break;
        case 1:
            continue;
        case 2:
            continue;
        }
        if (newAttack > oldAttack) {
            myGlowOrColour = 6;
        } else if (newAttack < oldAttack) {
            myGlowOrColour = 2;
        } else {
            myGlowOrColour = 7;
        }
        DrawMenuText(portraitX + 48, portraitY + 30, shopDefenceLabel, 5, 0x3e4ccccd);
        DrawMenuText(portraitX + 48, portraitY + 4, shopAttackLabel, 5, 0x3e4ccccd);
        DrawNumber(portraitX + 80, portraitY + 9, oldAttack, 3, 7, 0x3e4ccccd);
        DrawMenuSign(portraitX + 115, portraitY + 9, 218, 5, 0x3e4ccccd);
        DrawNumber(portraitX + 128, portraitY + 9, newAttack, 3, myGlowOrColour, 0x3e4ccccd);
        if (newDefence > ownOldDefence) {
            myGlowOrColour = 6;
        } else if (newDefence < ownOldDefence) {
            myGlowOrColour = 2;
        } else {
            myGlowOrColour = 7;
        }
        DrawNumber(portraitX + 80, portraitY + 34, ownOldDefence, 3, 7, 0x3e4ccccd);
        DrawMenuSign(portraitX + 115, portraitY + 34, 218, 5, 0x3e4ccccd);
        DrawNumber(portraitX + 128, portraitY + 34, newDefence, 3, myGlowOrColour, 0x3e4ccccd);
    }
}

/* WHAT IT DOES: Draws the portraits of the characters and what the chosen weapon or armour
 *      would change, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: frame counter, for the pulse.
 * Exit: nothing. */
/* @implements 0x00710481 ff7 DrawShopComparisonLow */
void DrawShopComparisonLow(int frame)
{
    int characterOrGoodsWord;
    int newDefence;
    int isLowerRow;
    int portraitY;
    int portraitX;
    int character;
    int oldAttack;
    int newAttack;
    int ownOldDefence;
    u32 myGlowOrColour;

    for (character = 0; character < 3; character++) {
        if (partyMembers[character] == 255) {
            continue;
        }
        characterOrGoodsWord = partyMembers[character];
        portraitX = characterOrGoodsWord % 3 * 96 + 12;
        portraitY = characterOrGoodsWord / 3 * 27 + 156;
        myGlowOrColour = frame & 0x7f;
        if (myGlowOrColour > 63) {
            myGlowOrColour = 63 - (myGlowOrColour - 64);
        }
        DrawGreyBoxLow(portraitX, portraitY, 20, 26, myGlowOrColour * 4);
    }
    for (character = 0; character < 9; character++) {
        if (!(availableCharacters & 1 << character)) {
            continue;
        }
        myGlowOrColour = character % 3;
        isLowerRow = character > 2;
        portraitX = character % 3 * 96 + 12;
        portraitY = character / 3 * 27 + 156;
        DrawCharacterPortraitLow(portraitX, portraitY, 20, 26, character, 0x3e4ccccd);
        oldAttack = weaponTable[characterRecords[character].weapon].attack;
        newAttack = oldAttack;
        ownOldDefence = armorTable[characterRecords[character].armor].defense;
        newDefence = ownOldDefence;
        characterOrGoodsWord = *(int *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 8);
        switch (*(s16 *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 4)) {
        case 0:
            if (characterOrGoodsWord < 128) {
                continue;
            }
            if (characterOrGoodsWord < 256) {
                if (weaponTable[characterOrGoodsWord - 128].wielders & 1 << character) {
                    newAttack = weaponTable[characterOrGoodsWord - 128].attack;
                } else {
                    continue;
                }
            } else if (characterOrGoodsWord < 288) {
                if (armorTable[characterOrGoodsWord - 256].wearers & 1 << character) {
                    newDefence = armorTable[characterOrGoodsWord - 256].defense;
                } else {
                    continue;
                }
            } else if (characterOrGoodsWord < 320) {
                continue;
            }
            break;
        case 1:
            continue;
        case 2:
            continue;
        }
        if (newAttack > oldAttack) {
            myGlowOrColour = 6;
        } else if (newAttack < oldAttack) {
            myGlowOrColour = 2;
        } else {
            myGlowOrColour = 7;
        }
        DrawMenuTextLow(portraitX + 24, portraitY + 15, shopDefenceLabel, 5, 0x3e4ccccd);
        DrawMenuTextLow(portraitX + 24, portraitY + 2, shopAttackLabel, 5, 0x3e4ccccd);
        DrawNumberLow(portraitX + 40, portraitY + 5, oldAttack, 3, 7, 0x3e4ccccd);
        DrawMenuSignLow(portraitX + 58, portraitY + 5, 218, 5, 0x3e4ccccd);
        DrawNumberLow(portraitX + 64, portraitY + 5, newAttack, 3, myGlowOrColour, 0x3e4ccccd);
        if (newDefence > ownOldDefence) {
            myGlowOrColour = 6;
        } else if (newDefence < ownOldDefence) {
            myGlowOrColour = 2;
        } else {
            myGlowOrColour = 7;
        }
        DrawNumberLow(portraitX + 40, portraitY + 17, ownOldDefence, 3, 7, 0x3e4ccccd);
        DrawMenuSignLow(portraitX + 58, portraitY + 17, 218, 5, 0x3e4ccccd);
        DrawNumberLow(portraitX + 64, portraitY + 17, newDefence, 3, myGlowOrColour, 0x3e4ccccd);
    }
}

/* WHAT IT DOES: Prepares the shop screen.
 * HOW: Takes the price table, sets the cursors of the top row, of the items and of the materia
 *      to sell, chooses the window places for the screen size, loads the portraits of all
 *      characters and starts at the top row.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007108A6 ff7 StartShopScreen */
void StartShopScreen(void)
{
    shopPriceTable = (u32 *)shopPrices;
    InitMenuCursor((MenuCursor *)&shopTopCursor, 0, 0, 3, 1, 0, 0, 3, 1, 0, 0, 1, 0, 0, 0);
    InitMenuCursor((MenuCursor *)&sellItemCursor, 0, 0, 2, 10, 0, 0, 2, 160, 0, 0, 2, 0, 0, 1);
    InitMenuCursor((MenuCursor *)sellMateriaCursor, 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 0);
    if (isLowResolution != 1) {
        shopWindows = (MenuRects *)shopWindowRects;
    } else {
        shopWindows = (MenuRects *)shopWindowRectsLow;
    }
    LoadCharacterPortraits(0);
    shopStep = 0;
}

/* WHAT IT DOES: Tells how many of the goods under the cursor can still be bought.
 * HOW: 99 less what the party has in stock and wears.
 * Entry: nothing.
 * Exit: the number. */
/* @implements 0x00710969 ff7 GetShopBuyLimit */
int GetShopBuyLimit(void)
{
    return 99 - CountOwnedShopGoods() - CountEquippedShopGoods();
}

/* WHAT IT DOES: Counts how many of the goods under the cursor are in the stock.
 * HOW: An item's number stands in the upper bits of its place in the stock; materia is counted
 *      piece by piece.
 * Entry: nothing.
 * Exit: the number. */
/* @implements 0x00710985 ff7 CountOwnedShopGoods */
int CountOwnedShopGoods(void)
{
    s16 goods;
    int owned;

    *(int *)&goods = *(int *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 8);
    switch (*(s16 *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 4)) {
    case 0:
        owned = FindItem(goods);
        if (owned == 0xffff) {
            owned = 0;
        } else {
            owned >>= 9;
        }
        break;
    case 1:
        owned = CountMateriaInStock(*(int *)&goods & 0xff);
        break;
    case 2:
        owned = 0;
    }
    return owned;
}

/* WHAT IT DOES: Counts how many of the goods under the cursor the characters wear.
 * HOW: Looks at every character the player can use: at the weapon, the armour or the accessory,
 *      or at the materia in all slots of weapon and armour.
 * Entry: nothing.
 * Exit: the number. */
/* @implements 0x00710A33 ff7 CountEquippedShopGoods */
int CountEquippedShopGoods(void)
{
    int goods;
    int equipped;
    u32 slot;
    u32 character;
    int notUsedHeld;

    equipped = 0;
    goods = *(int *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 8);
    for (character = 0; character < 9; character++) {
        if (!(availableCharacters & 1 << character)) {
            continue;
        }
        switch (*(s16 *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 4)) {
        case 0:
            if (goods < 128) {
            } else if (goods < 256) {
                if (characterRecords[character].weapon + 128 == goods) {
                    equipped++;
                }
            } else if (goods < 288) {
                if (characterRecords[character].armor + 256 == goods) {
                    equipped++;
                }
            } else if (goods < 320 && characterRecords[character].accessory + 288 == goods) {
                equipped++;
            }
            break;
        case 1:
            for (slot = 0; slot < 8; slot++) {
                if ((*(int *)((char *)characterRecords + character * 132 + slot * 4 + 64) & 0xff) == (goods & 0xff)) {
                    equipped++;
                }
            }
            for (slot = 0; slot < 8; slot++) {
                if ((*(int *)((char *)characterRecords + character * 132 + slot * 4 + 96) & 0xff) == (goods & 0xff)) {
                    equipped++;
                }
            }
            break;
        case 2:
            notUsedHeld = 0;
        }
    }
    return equipped;
}

/* WHAT IT DOES: Tells whether another piece of materia fits in the stock.
 * HOW: Looks through all 200 places for an empty one.
 * Entry: nothing.
 * Exit: 1 when one is free, or 0. */
/* @implements 0x00710C1E ff7 IsMateriaPlaceFree */
int IsMateriaPlaceFree(void)
{
    int place;
    int isFree;

    isFree = 0;
    for (place = 0; place < 200; place++) {
        if (materiaStock[place] == -1) {
            isFree = 1;
        }
    }
    return isFree;
}

/* WHAT IT DOES: Draws the shop and handles its input, for one frame.
 * HOW: shopStep is the step: 0 the row at the top, 1 what the shop sells, 2 and 3 the items and
 *      the materia to sell, 4 and 5 how many to buy or sell, 6 items or materia. The drawing
 *      stands there twice, for the 640 by 480 and the 320 by 240 screen. An item sells for half
 *      its price, a piece of materia for its ability points. Items are bought in a number,
 *      materia one by one. Right and left change the number by one, up and down by ten. Input
 *      counts only while the screen is not fading.
 * Entry: frame counter, for the blinking.
 * Exit: 0. */
/* @implements 0x00710C63 ff7 UpdateShopScreen */
int UpdateShopScreen(int frame)
{
    int firstEntry;
    int curMateriaGrowth;
    int goods;
    int equipped;
    int rows;
    int row;
    int goodsY;
    int ownItemRow;
    int item_column_kept;
    int itemCount;
    int owned;
    int materiaRowHere;
    int curRestrictions;
    int kindKept;
    s16 window[4];
    int theTextColour;
    GameText *ownItemName;

    if (!shopFadeState) {
        if (!StepScreenFade(-10)) {
            shopFadeState = 1;
        }
    } else {
        if (shopFadeState == 2 && StepScreenFade(10) == 255) {
            shopFadeState = -1;
            separateScreenOpen = 0;
            shopScreenOpen = separateScreenOpen;
        }
    }
    shopMateriaInfo = (MateriaInfo *)shopMateriaFacts;
    materiaInfo = (MateriaInfo *)shopMateriaFacts;
    if (isLowResolution != 1) {
        DrawShopTitle();
        switch ((u32)shopStep) {
        case 6:
            DrawMenuHand(shopWindows->window10X + sellKindCursor * 67 + (-22), shopWindows->window10Y + 17, 0);
            DrawMenuText(shopWindows->window10X + 20, shopWindows->window10Y + 13, ")TEM", 7, 0x3dcccccd);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 80), 0.1f);
            if (frame & 2) {
                DrawMenuHand(shopWindows->window7X + shopTopCursor * 50 + (-32), shopWindows->window7Y + 17, 0);
            }
            DrawMenuText(shopWindows->window7X + 17, shopWindows->window7Y + 13, "\"UY", 7, 0x3dcccccd);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 56), 0.1f);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 64), 0.2f);
            DrawMenuText(20, 13, (char *)(shopTextSet * 460 + (int)("7HAT")), 7, 0x3e4ccccd);
            break;
        case 0:
            DrawMenuText(20, 13, (char *)(shopTextSet * 460 + (int)shopTexts), 7, 0x3e4ccccd);
            DrawMenuHand(shopWindows->window7X + shopTopCursor * 50 + (-32), shopWindows->window7Y + 17, 0);
            DrawMenuText(shopWindows->window7X + 17, shopWindows->window7Y + 13, "\"UY", 7, 0x3dcccccd);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 56), 0.1f);
            break;
        case 3:
            owned = CountMateriaInStock(materiaStock[sellMateriaRow + sellMateriaFirstRow] & 0xff);
            equipped = CountEquippedMateria(materiaStock[sellMateriaRow + sellMateriaFirstRow] & 0xff);
            DrawMenuHand(363, sellMateriaRow * 26 + 214, 0);
            DrawMenuText(20, 13, (char *)(shopTextSet * 460 + (int)("7HAT")), 7, 0);
            if (materiaStock[sellMateriaRow + sellMateriaFirstRow] != -1) {
                DrawMenuText(27, shopWindows->window12Y + 13, (char *)GetKernelText(13, materiaStock[sellMateriaRow + sellMateriaFirstRow] & 0xff, 0), 7, 0x3dcccccd);
            }
            materiaInfoOnly = 1;
            ApplyMateria(materiaStock[sellMateriaRow + sellMateriaFirstRow]);
            DrawShopMateriaDetails(materiaStock[sellMateriaRow + sellMateriaFirstRow], frame);
            BeginMenuClip(0, 197, 640, 277);
            rows = (sellMateriaScroll != 0) + 10;
            for (materiaRowHere = 0; materiaRowHere < rows; materiaRowHere++) {
                if (materiaStock[materiaRowHere + sellMateriaFirstRow] != -1) {
                    DrawMenuText(447, materiaRowHere * 26 + sellMateriaRowStep * 6 + 210, (char *)GetMateriaName(materiaStock[materiaRowHere + sellMateriaFirstRow] & 0xff), 7, 0x3dcccccd);
                }
            }
            shopScrollBar = 10;
            shopScrollRows = 200;
            shopScrollFirstRow = sellMateriaFirstRow;
            shopScrollX = 618;
            shopScrollY = 197;
            shopScrollWidth = 17;
            shopScrollHeight = 277;
            DrawScrollBar((ScrollBar *)&shopScrollBar, 0x3e99999a);
            for (materiaRowHere = 0; materiaRowHere < rows; materiaRowHere++) {
                theTextColour = GetMateriaColour(materiaStock[materiaRowHere + sellMateriaFirstRow] & 0xff);
                if (materiaStock[materiaRowHere + sellMateriaFirstRow] != -1) {
                    DrawMenuSprite(403, materiaRowHere * 26 + sellMateriaRowStep * 6 + 210, 128, 32, 16, 16, theTextColour, 0, 0, 0x3dcccccd);
                }
            }
            EndMenuClip();
            DrawNumber(shopWindows->window6X + 58, shopWindows->window6Y - 9, GetMateriaSellingPrice(materiaStock[sellMateriaRow + sellMateriaFirstRow]) + partyGil, 10, 7, 0);
            DrawNumber(207, shopWindows->window6Y - 2, GetMasteredMateriaPrice(materiaStock[sellMateriaRow + sellMateriaFirstRow]), 10, 7, 0);
            DrawNumber(207, shopWindows->window6Y - 28, GetMateriaSellingPrice(materiaStock[sellMateriaRow + sellMateriaFirstRow]), 10, 7, 0);
            DrawNumber(shopWindows->window6X + 58, shopWindows->window6Y + 24, partyGil, 10, 7, 0);
            DrawNumber(58, shopWindows->window6Y + 24, owned, 10, 7, 0);
            DrawNumber(230, shopWindows->window6Y + 24, equipped, 8, 7, 0);
            DrawMenuText(shopWindows->window6X + 30, shopWindows->window6Y + 19, shopGilLabel, 5, 0);
            DrawMenuText(30, shopWindows->window6Y + 19, shopOwnedLabel, 5, 0);
            DrawMenuText(188, shopWindows->window6Y + 19, shopEquippedLabel, 5, 0);
            DrawMenuText(shopWindows->window6X - 63, shopWindows->window6Y - 13, "'IL", 5, 0);
            DrawMenuText(30, shopWindows->window6Y - 6, "0RICE", 5, 0);
            DrawMenuText(30, shopWindows->window6Y - 32, "0RICE", 5, 0);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 88), 0.0f);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 96), 0.1f);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 104), 0.2f);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 112), 0.3f);
            break;
        case 4:
            goods = *(int *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 8);
            shopWindows->window9Y = shopWindows->window2Y + shopGoodsRow * 34 + 13;
            SetMenuRect((MenuRects *)window, shopWindows->window9X + shopWindows->window9Width + (-400), shopWindows->window9Y + shopWindows->window9Height + (-6), 400, 103);
            DrawNumber(shopWindows->window9X + 67, shopWindows->window9Y + 21, shopAmount, 10, 7, 0);
            DrawNumber(shopWindows->window9X + 67, shopWindows->window9Y + 49, shopPriceTable[(goods & 0x1ff)] * shopAmount, 10, 7, 0);
            DrawMenuText(shopWindows->window9X + 10, shopWindows->window9Y + 17, "(OW", 5, 0);
            DrawMenuText(shopWindows->window9X + 10, shopWindows->window9Y + 45, shopTotalLabel, 5, 0);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 72), 0.0f);
            if (goods >= 128 && goods < 256) {
                kindKept = 1;
            } else if (goods >= 256 && goods < 288) {
                kindKept = 2;
            } else {
                kindKept = 0;
            }
            if (kindKept) {
                DrawMenuText(window[0] + 27, window[1] + 19, (char *)GetKernelText(8, 40, 8), 5, 0);
                DrawMenuText(window[0] + 27, window[1] + 51, (char *)GetKernelText(8, 41, 8), 5, 0);
                switch (kindKept) {
                case 1:
                    DrawShopMateriaSlots(window[0] + 153, window[1] + 19, (u8 *)((goods - 128) * 44 + (int)&weaponTable[0].materiaSlots));
                    curMateriaGrowth = weaponTable[goods - 128].materiaGrowth;
                    break;
                case 2:
                    DrawShopMateriaSlots(window[0] + 153, window[1] + 19, (u8 *)((goods - 256) * 36 + (int)&armorTable[0].materiaSlots));
                    curMateriaGrowth = armorTable[goods - 256].materiaGrowth;
                }
                switch (curMateriaGrowth) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    curMateriaGrowth = 4;
                }
                DrawMenuText(window[0] + 243 - GetTextWidth((char *)((curMateriaGrowth + 19) * 22 + (int)equipmentWords)) / 2, window[1] + 51, (char *)((curMateriaGrowth + 19) * 22 + (int)equipmentWords), 7, 0);
                DrawMenuWindow((MenuRects *)window, 0.01f);
            }
        case 1:
            owned = CountOwnedShopGoods();
            equipped = CountEquippedShopGoods();
            switch (shopStep) {
            case 1:
                DrawMenuText(20, 13, (char *)(shopTextSet * 460 + (int)("7HAT")), 7, 0);
                break;
            case 4:
                DrawMenuText(20, 13, (char *)(shopTextSet * 460 + (int)("(OW")), 7, 0);
            }
            DrawNumber(shopWindows->window6X + 25, shopWindows->window6Y + 47, partyGil, 10, 7, 0x3dcccccd);
            DrawNumber(shopWindows->window6X + 25, shopWindows->window6Y + 120, owned, 10, 7, 0x3dcccccd);
            DrawNumber(shopWindows->window6X + 25, shopWindows->window6Y + 171, equipped, 10, 7, 0x3dcccccd);
            DrawMenuText(shopWindows->window6X + 30, shopWindows->window6Y + 21, shopGilLabel, 5, 0x3dcccccd);
            DrawMenuText(shopWindows->window6X + 30, shopWindows->window6Y + 94, shopOwnedLabel, 5, 0x3dcccccd);
            DrawMenuText(shopWindows->window6X + 30, shopWindows->window6Y + 146, shopEquippedLabel, 5, 0x3dcccccd);
            goods = *(int *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 8);
            switch (*(s16 *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 4)) {
            case 0:
                DrawMenuText(27, shopWindows->window1Y + 13, (char *)GetKernelText(4, goods, 0), 7, 0);
                break;
            case 1:
                DrawMenuText(27, shopWindows->window1Y + 13, (char *)GetKernelText(13, goods & 0xff, 0), 7, 0);
            }
            BeginMenuClip(shopWindows->window2X, shopWindows->window2Y + 9, shopWindows->window2Width, shopWindows->window2Height - 15);
            rows = (shopGoodsScroll != 0) + 5;
            for (row = 0; row < rows; row++) {
                if (row + shopGoodsFirstRow >= shops[shopNumber].goodsCount) {
                    break;
                }
                goodsY = shopGoodsRowStep * 9 + shopWindows->window2Y + row * 36 + 17;
                goods = *(int *)((char *)shops + shopNumber * 84 + (row + shopGoodsFirstRow) * 8 + 8);
                switch (*(s16 *)((char *)shops + shopNumber * 84 + (row + shopGoodsFirstRow) * 8 + 4)) {
                case 0:
                    DrawMenuText(73, goodsY, (char *)GetKernelText(4, goods, 8), 7, 0x3dcccccd);
                    DrawShopItemIcon(43, goodsY - 6, goods, 0, 0x3dcccccd);
                    DrawNumber(260, goodsY, shopPriceTable[(goods & 0x1ff)], 10, 7, 0x3dcccccd);
                    break;
                case 1:
                    DrawMenuText(67, goodsY, (char *)GetKernelText(13, goods & 0xff, 8), 7, 0);
                    theTextColour = GetMateriaColour(goods & 0xff);
                    DrawMenuSprite(43, goodsY, 128, 32, 16, 16, theTextColour, 0, 0, 0x3dcccccd);
                    DrawNumber(260, goodsY, shopPriceTable[(goods & 0xff) + 384], 10, 7, 0x3dcccccd);
                }
            }
            if (shops[shopNumber].goodsCount > 5) {
                goodsY = shops[shopNumber].goodsCount > 5 ? 5 : shops[shopNumber].goodsCount;
                shopScrollBar = 5;
                shopScrollRows = shops[shopNumber].goodsCount;
                shopScrollFirstRow = shopGoodsFirstRow;
                shopScrollX = shopWindows->window2X + shopWindows->window2Width + (-28);
                shopScrollY = shopWindows->window2Y + 7;
                shopScrollWidth = 17;
                shopScrollHeight = shopWindows->window2Height - 13;
                DrawScrollBar((ScrollBar *)&shopScrollBar, 0x3dcccccd);
            }
            EndMenuClip();
            if (shopStep != 4) {
                DrawMenuHand(0, shopWindows->window2Y + shopGoodsRow * 36 + 24, 0x3dcccccd);
            } else if (frame & 2) {
                DrawMenuHand(0, shopWindows->window2Y + shopGoodsRow * 36 + 24, 0x3dcccccd);
            }
            DrawShopComparison(frame);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 8), 0.0f);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 24), 0.2f);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 48), 0.1f);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 16), 0.2f);
            break;
        case 5:
            if (!sellItemCursor) {
                firstEntry = shopSellSlide * 64 + 320;
            } else {
                firstEntry = shopSellSlide * -64;
            }
            owned = itemStock[sellItemRow * 2 + sellItemCursor + sellItemFirstRow * 2] >> 9;
            equipped = CountEquippedItem(itemStock[sellItemRow * 2 + sellItemCursor + sellItemFirstRow * 2] & 0x1ff);
            goods = itemStock[sellItemRow * 2 + sellItemCursor + sellItemFirstRow * 2] & 0x1ff;
            DrawMenuText(20, 13, (char *)(shopTextSet * 460 + (int)("(OW")), 7, 0x3c23d70a);
            DrawMenuText(firstEntry + 30, 124, "(OW", 5, 0x3c23d70a);
            DrawMenuText(firstEntry + 30, 150, shopTotalLabel, 5, 0x3c23d70a);
            DrawMenuText(firstEntry + 30, 176, "'IL", 5, 0x3c23d70a);
            DrawMenuText(firstEntry + 110, 285, shopGilLabel, 5, 0x3c23d70a);
            DrawMenuText(firstEntry + 110, 358, shopOwnedLabel, 5, 0x3c23d70a);
            DrawMenuText(firstEntry + 110, 409, shopEquippedLabel, 5, 0x3c23d70a);
            DrawNumber(firstEntry + 138, 129, shopAmount, 10, 7, 0x3c23d70a);
            DrawNumber(firstEntry + 138, 154, (shopPriceTable[(goods & 0x1ff)] >> 1) * shopAmount, 10, 7, 0x3c23d70a);
            DrawNumber(firstEntry + 138, 206, partyGil + (shopPriceTable[(goods & 0x1ff)] >> 1) * shopAmount, 10, 7, 0x3c23d70a);
            DrawNumber(firstEntry + 138, 315, partyGil, 10, 7, 0x3c23d70a);
            DrawNumber(firstEntry + 138, 388, owned, 10, 7, 0x3c23d70a);
            DrawNumber(firstEntry + 138, 439, equipped, 10, 7, 0x3c23d70a);
            SetMenuRect((MenuRects *)window, firstEntry, 96, 300, 384);
            DrawMenuWindow((MenuRects *)window, 0.01f);
            if (shopSellSlide) {
                shopSellSlide--;
            }
        case 2:
            if (shopStep == 5) {
                if (frame & 2) {
                    DrawMenuHand(sellItemCursor * 277 + 5, sellItemRow * 36 + 125, 0);
                }
            } else {
                DrawMenuText(20, 13, (char *)(shopTextSet * 460 + (int)("7HAT")), 7, 0);
                DrawMenuHand(sellItemCursor * 277 + 5, sellItemRow * 36 + 125, 0);
            }
            goods = sellItemFirstRow * 2 + sellItemCursor + sellItemRow * 2;
            if (itemStock[goods] != 0xffff) {
                DrawMenuText(27, 64, (char *)GetKernelText(4, itemStock[goods] & 0x1ff, 0), 7, 0x3dcccccd);
            }
            shopScrollBar = 10;
            shopScrollRows = 160;
            shopScrollFirstRow = sellItemFirstRow;
            shopScrollX = 618;
            shopScrollY = 103;
            shopScrollWidth = 17;
            shopScrollHeight = 371;
            DrawScrollBar((ScrollBar *)&shopScrollBar, 0x3dcccccd);
            BeginMenuClip(0, 103, 640, 371);
            rows = (sellItemScroll != 0) + 10;
            for (ownItemRow = 0; ownItemRow < rows; ownItemRow++) {
                firstEntry = sellItemFirstRow * 2 + ownItemRow * 2;
                for (item_column_kept = 0; item_column_kept < 2; item_column_kept++) {
                    if (itemStock[firstEntry + item_column_kept] != 0xffff) {
                        goods = itemStock[firstEntry + item_column_kept] & 0x1ff;
                        curRestrictions = GetItemRestrictions(goods);
                        theTextColour = curRestrictions & 1 ? 0 : 7;
                        ownItemName = GetKernelText(4, goods, 8);
                        DrawMenuText(item_column_kept * 293 + 73, ownItemRow * 36 + sellItemRowStep * 9 + 124, (char *)ownItemName, theTextColour, 0x3dcccccd);
                    }
                }
            }
            for (ownItemRow = 0; ownItemRow < rows; ownItemRow++) {
                firstEntry = sellItemFirstRow * 2 + ownItemRow * 2;
                for (item_column_kept = 0; item_column_kept < 2; item_column_kept++) {
                    if (itemStock[firstEntry + item_column_kept] != 0xffff) {
                        goods = itemStock[firstEntry + item_column_kept] & 0x1ff;
                        itemCount = itemStock[firstEntry + item_column_kept] >> 9;
                        curRestrictions = GetItemRestrictions(goods);
                        theTextColour = curRestrictions & 1 ? 0 : 7;
                        DrawShopItemIcon(item_column_kept * 293 + 43, ownItemRow * 36 + sellItemRowStep * 9 + 116, goods, 0, 0x3dced917);
                        DrawMenuSign(item_column_kept * 293 + 242, ownItemRow * 36 + sellItemRowStep * 9 + 129, 213, theTextColour, 0x3dced917);
                        DrawNumber(item_column_kept * 294 + 244, ownItemRow * 36 + sellItemRowStep * 9 + 127, itemCount, 3, theTextColour, 0x3e4ccccd);
                    }
                }
            }
            EndMenuClip();
            DrawMenuWindow((MenuRects *)((int)shopWindows + 8), 0.1f);
            DrawMenuWindow((MenuRects *)((int)shopWindows + 64), 0.2f);
        }
        DrawMenuWindow(shopWindows, 0.2f);
    } else {
        DrawShopTitleLow();
        switch ((u32)shopStep) {
        case 6:
            DrawMenuHandLow(shopWindows->window10X + sellKindCursor * 33 + (-11), shopWindows->window10Y + 9, 0);
            DrawMenuTextLow(shopWindows->window10X + 10, shopWindows->window10Y + 7, ")TEM", 7, 0x3dcccccd);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 80), 0.1f);
            if (frame & 2) {
                DrawMenuHandLow(shopWindows->window7X + shopTopCursor * 25 + (-16), shopWindows->window7Y + 9, 0);
            }
            DrawMenuTextLow(shopWindows->window7X + 9, shopWindows->window7Y + 7, "\"UY", 7, 0x3dcccccd);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 56), 0.1f);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 64), 0.2f);
            DrawMenuTextLow(10, 7, (char *)(shopTextSet * 460 + (int)("7HAT")), 7, 0x3e4ccccd);
            break;
        case 0:
            DrawMenuTextLow(10, 7, (char *)(shopTextSet * 460 + (int)shopTexts), 7, 0x3e4ccccd);
            DrawMenuHandLow(shopWindows->window7X + shopTopCursor * 25 + (-16), shopWindows->window7Y + 9, 0);
            DrawMenuTextLow(shopWindows->window7X + 9, shopWindows->window7Y + 7, "\"UY", 7, 0x3dcccccd);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 56), 0.1f);
            break;
        case 3:
            owned = CountMateriaInStock(materiaStock[sellMateriaRow + sellMateriaFirstRow] & 0xff);
            equipped = CountEquippedMateria(materiaStock[sellMateriaRow + sellMateriaFirstRow] & 0xff);
            DrawMenuHandLow(182, sellMateriaRow * 13 + 107, 0);
            DrawMenuTextLow(10, 7, (char *)(shopTextSet * 460 + (int)("7HAT")), 7, 0);
            if (materiaStock[sellMateriaRow + sellMateriaFirstRow] != -1) {
                DrawMenuTextLow(14, shopWindows->window12Y + 7, (char *)GetKernelText(13, materiaStock[sellMateriaRow + sellMateriaFirstRow] & 0xff, 0), 7, 0x3dcccccd);
            }
            materiaInfoOnly = 1;
            ApplyMateria(materiaStock[sellMateriaRow + sellMateriaFirstRow]);
            DrawShopMateriaDetailsLow(materiaStock[sellMateriaRow + sellMateriaFirstRow], frame);
            BeginMenuClipLow(0, 99, 320, 139);
            rows = (sellMateriaScroll != 0) + 10;
            for (materiaRowHere = 0; materiaRowHere < rows; materiaRowHere++) {
                if (materiaStock[materiaRowHere + sellMateriaFirstRow] != -1) {
                    DrawMenuTextLow(224, materiaRowHere * 13 + sellMateriaRowStep * 3 + 105, (char *)GetMateriaName(materiaStock[materiaRowHere + sellMateriaFirstRow] & 0xff), 7, 0x3dcccccd);
                }
            }
            shopScrollBar = 10;
            shopScrollRows = 200;
            shopScrollFirstRow = sellMateriaFirstRow;
            shopScrollX = 309;
            shopScrollY = 99;
            shopScrollWidth = 9;
            shopScrollHeight = 139;
            DrawScrollBarLow((ScrollBar *)&shopScrollBar, 0x3e99999a);
            for (materiaRowHere = 0; materiaRowHere < rows; materiaRowHere++) {
                theTextColour = GetMateriaColour(materiaStock[materiaRowHere + sellMateriaFirstRow] & 0xff);
                if (materiaStock[materiaRowHere + sellMateriaFirstRow] != -1) {
                    DrawMenuSpriteLow(202, materiaRowHere * 13 + sellMateriaRowStep * 3 + 105, 128, 32, 16, 16, theTextColour, 0, 0, 0x3dcccccd);
                }
            }
            EndMenuClipLow();
            DrawNumberLow(shopWindows->window6X + 29, shopWindows->window6Y - 5, GetMateriaSellingPrice(materiaStock[sellMateriaRow + sellMateriaFirstRow]) + partyGil, 10, 7, 0);
            DrawNumberLow(104, shopWindows->window6Y - 1, GetMasteredMateriaPrice(materiaStock[sellMateriaRow + sellMateriaFirstRow]), 10, 7, 0);
            DrawNumberLow(104, shopWindows->window6Y - 14, GetMateriaSellingPrice(materiaStock[sellMateriaRow + sellMateriaFirstRow]), 10, 7, 0);
            DrawNumberLow(shopWindows->window6X + 29, shopWindows->window6Y + 12, partyGil, 10, 7, 0);
            DrawNumberLow(29, shopWindows->window6Y + 12, owned, 10, 7, 0);
            DrawNumberLow(115, shopWindows->window6Y + 12, equipped, 8, 7, 0);
            DrawMenuTextLow(shopWindows->window6X + 15, shopWindows->window6Y + 10, shopGilLabel, 5, 0);
            DrawMenuTextLow(15, shopWindows->window6Y + 10, shopOwnedLabel, 5, 0);
            DrawMenuTextLow(94, shopWindows->window6Y + 10, shopEquippedLabel, 5, 0);
            DrawMenuTextLow(shopWindows->window6X - 32, shopWindows->window6Y - 7, "'IL", 5, 0);
            DrawMenuTextLow(15, shopWindows->window6Y - 3, "0RICE", 5, 0);
            DrawMenuTextLow(15, shopWindows->window6Y - 16, "0RICE", 5, 0);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 88), 0.0f);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 96), 0.1f);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 104), 0.2f);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 112), 0.3f);
            break;
        case 4:
            goods = *(int *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 8);
            shopWindows->window9Y = shopWindows->window2Y + shopGoodsRow * 17 + 7;
            SetMenuRect((MenuRects *)window, shopWindows->window9X + shopWindows->window9Width + (-200), shopWindows->window9Y + shopWindows->window9Height + (-3), 200, 52);
            DrawNumberLow(shopWindows->window9X + 34, shopWindows->window9Y + 11, shopAmount, 10, 7, 0);
            DrawNumberLow(shopWindows->window9X + 34, shopWindows->window9Y + 25, shopPriceTable[(goods & 0x1ff)] * shopAmount, 10, 7, 0);
            DrawMenuTextLow(shopWindows->window9X + 5, shopWindows->window9Y + 9, "(OW", 5, 0);
            DrawMenuTextLow(shopWindows->window9X + 5, shopWindows->window9Y + 23, shopTotalLabel, 5, 0);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 72), 0.0f);
            if (goods >= 128 && goods < 256) {
                kindKept = 1;
            } else if (goods >= 256 && goods < 288) {
                kindKept = 2;
            } else {
                kindKept = 0;
            }
            if (kindKept) {
                DrawMenuTextLow(window[0] + 14, window[1] + 10, (char *)GetKernelText(8, 40, 8), 5, 0);
                DrawMenuTextLow(window[0] + 14, window[1] + 26, (char *)GetKernelText(8, 41, 8), 5, 0);
                switch (kindKept) {
                case 1:
                    DrawShopMateriaSlotsLow(window[0] + 77, window[1] + 10, (u8 *)((goods - 128) * 44 + (int)&weaponTable[0].materiaSlots));
                    curMateriaGrowth = weaponTable[goods - 128].materiaGrowth;
                    break;
                case 2:
                    DrawShopMateriaSlotsLow(window[0] + 77, window[1] + 10, (u8 *)((goods - 256) * 36 + (int)&armorTable[0].materiaSlots));
                    curMateriaGrowth = armorTable[goods - 256].materiaGrowth;
                }
                switch (curMateriaGrowth) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    curMateriaGrowth = 4;
                }
                DrawMenuTextLow(window[0] + 122 - GetTextWidthLow((char *)((curMateriaGrowth + 19) * 22 + (int)equipmentWords)) / 2, window[1] + 26, (char *)((curMateriaGrowth + 19) * 22 + (int)equipmentWords), 7, 0);
                DrawMenuWindowLow((MenuRects *)window, 0.01f);
            }
        case 1:
            owned = CountOwnedShopGoods();
            equipped = CountEquippedShopGoods();
            switch (shopStep) {
            case 1:
                DrawMenuTextLow(10, 7, (char *)(shopTextSet * 460 + (int)("7HAT")), 7, 0);
                break;
            case 4:
                DrawMenuTextLow(10, 7, (char *)(shopTextSet * 460 + (int)("(OW")), 7, 0);
            }
            DrawNumberLow(shopWindows->window6X + 13, shopWindows->window6Y + 24, partyGil, 10, 7, 0x3dcccccd);
            DrawNumberLow(shopWindows->window6X + 13, shopWindows->window6Y + 60, owned, 10, 7, 0x3dcccccd);
            DrawNumberLow(shopWindows->window6X + 13, shopWindows->window6Y + 86, equipped, 10, 7, 0x3dcccccd);
            DrawMenuTextLow(shopWindows->window6X + 15, shopWindows->window6Y + 11, shopGilLabel, 5, 0x3dcccccd);
            DrawMenuTextLow(shopWindows->window6X + 15, shopWindows->window6Y + 47, shopOwnedLabel, 5, 0x3dcccccd);
            DrawMenuTextLow(shopWindows->window6X + 15, shopWindows->window6Y + 73, shopEquippedLabel, 5, 0x3dcccccd);
            goods = *(int *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 8);
            switch (*(s16 *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 4)) {
            case 0:
                DrawMenuTextLow(14, shopWindows->window1Y + 7, (char *)GetKernelText(4, goods, 0), 7, 0);
                break;
            case 1:
                DrawMenuTextLow(14, shopWindows->window1Y + 7, (char *)GetKernelText(13, goods & 0xff, 0), 7, 0);
            }
            BeginMenuClipLow(shopWindows->window2X, shopWindows->window2Y + 5, shopWindows->window2Width, shopWindows->window2Height - 8);
            rows = (shopGoodsScroll != 0) + 5;
            for (row = 0; row < rows; row++) {
                if (row + shopGoodsFirstRow >= shops[shopNumber].goodsCount) {
                    break;
                }
                goodsY = shopGoodsRowStep * 5 + shopWindows->window2Y + row * 18 + 9;
                goods = *(int *)((char *)shops + shopNumber * 84 + (row + shopGoodsFirstRow) * 8 + 8);
                switch (*(s16 *)((char *)shops + shopNumber * 84 + (row + shopGoodsFirstRow) * 8 + 4)) {
                case 0:
                    DrawMenuTextLow(37, goodsY, (char *)GetKernelText(4, goods, 8), 7, 0x3dcccccd);
                    DrawShopItemIconLow(22, goodsY - 3, goods, 0, 0x3dcccccd);
                    DrawNumberLow(130, goodsY, shopPriceTable[(goods & 0x1ff)], 10, 7, 0x3dcccccd);
                    break;
                case 1:
                    DrawMenuTextLow(34, goodsY, (char *)GetKernelText(13, goods & 0xff, 8), 7, 0);
                    theTextColour = GetMateriaColour(goods & 0xff);
                    DrawMenuSpriteLow(22, goodsY, 128, 32, 16, 16, theTextColour, 0, 0, 0x3dcccccd);
                    DrawNumberLow(130, goodsY, shopPriceTable[(goods & 0xff) + 384], 10, 7, 0x3dcccccd);
                }
            }
            if (shops[shopNumber].goodsCount > 5) {
                goodsY = shops[shopNumber].goodsCount > 5 ? 5 : shops[shopNumber].goodsCount;
                shopScrollBar = 5;
                shopScrollRows = shops[shopNumber].goodsCount;
                shopScrollFirstRow = shopGoodsFirstRow;
                shopScrollX = shopWindows->window2X + shopWindows->window2Width + (-14);
                shopScrollY = shopWindows->window2Y + 4;
                shopScrollWidth = 9;
                shopScrollHeight = shopWindows->window2Height - 7;
                DrawScrollBarLow((ScrollBar *)&shopScrollBar, 0x3dcccccd);
            }
            EndMenuClipLow();
            if (shopStep != 4) {
                DrawMenuHandLow(0, shopWindows->window2Y + shopGoodsRow * 18 + 12, 0x3dcccccd);
            } else if (frame & 2) {
                DrawMenuHandLow(0, shopWindows->window2Y + shopGoodsRow * 18 + 12, 0x3dcccccd);
            }
            DrawShopComparisonLow(frame);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 8), 0.0f);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 24), 0.2f);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 48), 0.1f);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 16), 0.2f);
            break;
        case 5:
            if (!sellItemCursor) {
                firstEntry = shopSellSlide * 32 + 160;
            } else {
                firstEntry = shopSellSlide * -32;
            }
            owned = itemStock[sellItemRow * 2 + sellItemCursor + sellItemFirstRow * 2] >> 9;
            equipped = CountEquippedItem(itemStock[sellItemRow * 2 + sellItemCursor + sellItemFirstRow * 2] & 0x1ff);
            goods = itemStock[sellItemRow * 2 + sellItemCursor + sellItemFirstRow * 2] & 0x1ff;
            DrawMenuTextLow(10, 7, (char *)(shopTextSet * 460 + (int)("(OW")), 7, 0x3c23d70a);
            DrawMenuTextLow(firstEntry + 15, 62, "(OW", 5, 0x3c23d70a);
            DrawMenuTextLow(firstEntry + 15, 75, shopTotalLabel, 5, 0x3c23d70a);
            DrawMenuTextLow(firstEntry + 15, 88, "'IL", 5, 0x3c23d70a);
            DrawMenuTextLow(firstEntry + 55, 143, shopGilLabel, 5, 0x3c23d70a);
            DrawMenuTextLow(firstEntry + 55, 179, shopOwnedLabel, 5, 0x3c23d70a);
            DrawMenuTextLow(firstEntry + 55, 203, shopEquippedLabel, 5, 0x3c23d70a);
            DrawNumberLow(firstEntry + 69, 65, shopAmount, 10, 7, 0x3c23d70a);
            DrawNumberLow(firstEntry + 69, 77, (shopPriceTable[(goods & 0x1ff)] >> 1) * shopAmount, 10, 7, 0x3c23d70a);
            DrawNumberLow(firstEntry + 69, 103, partyGil + (shopPriceTable[(goods & 0x1ff)] >> 1) * shopAmount, 10, 7, 0x3c23d70a);
            DrawNumberLow(firstEntry + 69, 158, partyGil, 10, 7, 0x3c23d70a);
            DrawNumberLow(firstEntry + 69, 194, owned, 10, 7, 0x3c23d70a);
            DrawNumberLow(firstEntry + 69, 220, equipped, 10, 7, 0x3c23d70a);
            SetMenuRect((MenuRects *)window, firstEntry, 48, 150, 192);
            DrawMenuWindowLow((MenuRects *)window, 0.01f);
            if (shopSellSlide) {
                shopSellSlide--;
            }
        case 2:
            if (shopStep == 5) {
                if (frame & 2) {
                    DrawMenuHandLow(sellItemCursor * 139 + 3, sellItemRow * 18 + 63, 0);
                }
            } else {
                DrawMenuTextLow(10, 7, (char *)(shopTextSet * 460 + (int)("7HAT")), 7, 0);
                DrawMenuHandLow(sellItemCursor * 139 + 3, sellItemRow * 18 + 63, 0);
            }
            goods = sellItemFirstRow * 2 + sellItemCursor + sellItemRow * 2;
            if (itemStock[goods] != 0xffff) {
                DrawMenuTextLow(14, 32, (char *)GetKernelText(4, itemStock[goods] & 0x1ff, 0), 7, 0x3dcccccd);
            }
            shopScrollBar = 10;
            shopScrollRows = 160;
            shopScrollFirstRow = sellItemFirstRow;
            shopScrollX = 309;
            shopScrollY = 52;
            shopScrollWidth = 9;
            shopScrollHeight = 185;
            DrawScrollBarLow((ScrollBar *)&shopScrollBar, 0x3dcccccd);
            BeginMenuClipLow(0, 52, 320, 185);
            rows = (sellItemScroll != 0) + 10;
            for (ownItemRow = 0; ownItemRow < rows; ownItemRow++) {
                firstEntry = sellItemFirstRow * 2 + ownItemRow * 2;
                for (item_column_kept = 0; item_column_kept < 2; item_column_kept++) {
                    if (itemStock[firstEntry + item_column_kept] != 0xffff) {
                        goods = itemStock[firstEntry + item_column_kept] & 0x1ff;
                        curRestrictions = GetItemRestrictions(goods);
                        theTextColour = curRestrictions & 1 ? 0 : 7;
                        ownItemName = GetKernelText(4, goods, 8);
                        DrawMenuTextLow(item_column_kept * 146 + 37, ownItemRow * 18 + sellItemRowStep * 5 + 62, (char *)ownItemName, theTextColour, 0x3dcccccd);
                    }
                }
            }
            for (ownItemRow = 0; ownItemRow < rows; ownItemRow++) {
                firstEntry = sellItemFirstRow * 2 + ownItemRow * 2;
                for (item_column_kept = 0; item_column_kept < 2; item_column_kept++) {
                    if (itemStock[firstEntry + item_column_kept] != 0xffff) {
                        goods = itemStock[firstEntry + item_column_kept] & 0x1ff;
                        itemCount = itemStock[firstEntry + item_column_kept] >> 9;
                        curRestrictions = GetItemRestrictions(goods);
                        theTextColour = curRestrictions & 1 ? 0 : 7;
                        DrawShopItemIconLow(item_column_kept * 146 + 21, ownItemRow * 18 + sellItemRowStep * 5 + 59, goods, 0, 0x3dced917);
                        DrawMenuSignLow(item_column_kept * 146 + 122, ownItemRow * 18 + sellItemRowStep * 5 + 65, 213, theTextColour, 0x3dced917);
                        DrawNumberLow(item_column_kept * 147 + 126, ownItemRow * 18 + sellItemRowStep * 5 + 64, itemCount, 3, theTextColour, 0x3e4ccccd);
                    }
                }
            }
            EndMenuClipLow();
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 8), 0.1f);
            DrawMenuWindowLow((MenuRects *)((int)shopWindows + 64), 0.2f);
        }
        DrawMenuWindowLow(shopWindows, 0.2f);
    }
    if (shopFadeState == 1) {
        MoveMenuCursor((MenuCursor *)(shopStep * 56 + (int)&shopTopCursor));
        switch ((u32)shopStep) {
        case 0:
            if (AreButtonsPressed(32)) {
                switch (shopTopCursor) {
                case 0:
                    PlaySoundEffect(1);
                    goodsY = shops[shopNumber].goodsCount > 5 ? 5 : shops[shopNumber].goodsCount;
                    InitMenuCursor((MenuCursor *)shopGoodsCursor, 0, 0, 1, goodsY, 0, 0, 1, shops[shopNumber].goodsCount, 0, 0, 0, 0, 0, 1);
                    shopStep = 1;
                    menuClearsScreen = 0;
                    break;
                case 1:
                    InitMenuCursor((MenuCursor *)&sellKindCursor, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0, 1);
                    shopStep = 6;
                    menuClearsScreen = 0;
                    break;
                case 2:
                    PlaySoundEffect(1);
                    shopFadeState = 2;
                    SetMenuFrameSkip(0);
                }
            } else {
                if (AreButtonsPressed(64)) {
                    shopFadeState = 2;
                    PlaySoundEffect(4);
                    SetMenuFrameSkip(0);
                }
            }
            break;
        case 1:
            if (AreButtonsPressed(32)) {
                goods = *(int *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 8);
                switch (*(s16 *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 4)) {
                case 0:
                    if (shopPriceTable[goods] <= partyGil && GetShopBuyLimit() > 0) {
                        PlaySoundEffect(1);
                        shopStep = 4;
                        shopAmount = 1;
                    } else {
                        PlaySoundEffect(3);
                    }
                    break;
                case 1:
                    goods = goods & 0xff;
                    if (shopPriceTable[goods + 384] <= partyGil) {
                        if (IsMateriaPlaceFree()) {
                            AddMateria(goods);
                            partyGil -= shopPriceTable[goods + 384];
                            PlaySoundEffect(264);
                        } else {
                            PlaySoundEffect(3);
                        }
                    } else {
                        PlaySoundEffect(3);
                    }
                }
            } else {
                if (AreButtonsPressed(64)) {
                    shopStep = 0;
                    menuClearsScreen = 1;
                    PlaySoundEffect(4);
                }
            }
            break;
        case 2:
            if (AreButtonsPressed(32)) {
                goods = itemStock[sellItemRow * 2 + sellItemCursor + sellItemFirstRow * 2];
                if (goods != 0xffff && !(GetItemRestrictions(goods & 0x1ff) & 1)) {
                    PlaySoundEffect(1);
                    shopSellSlide = 10;
                    shopAmount = 1;
                    shopStep = 5;
                } else {
                    PlaySoundEffect(3);
                }
            } else {
                if (AreButtonsPressed(64)) {
                    shopStep = 6;
                    PlaySoundEffect(4);
                }
            }
            break;
        case 3:
            if (!sellMateriaScroll) {
                if (AreButtonsPressed(32)) {
                    if (materiaStock[sellMateriaRow + sellMateriaFirstRow] != -1) {
                        PlaySoundEffect(264);
                        partyGil += GetMateriaSellingPrice(materiaStock[sellMateriaRow + sellMateriaFirstRow]);
                        materiaStock[sellMateriaRow + sellMateriaFirstRow] = -1;
                    } else {
                        PlaySoundEffect(3);
                    }
                } else {
                    if (AreButtonsPressed(64)) {
                        shopStep = 6;
                        SetMenuClearsScreen(0);
                        PlaySoundEffect(4);
                    }
                }
            }
            break;
        case 4:
            goods = *(int *)((char *)shops + shopNumber * 84 + (shopGoodsRow + shopGoodsFirstRow) * 8 + 8);
            if (AreButtonsPressed(32)) {
                TakeGil(shopPriceTable[goods] * shopAmount);
                PlaySoundEffect(264);
                AddItem(goods | shopAmount * 512);
                shopStep = 1;
            } else {
                if (IsMenuInputRepeated(0x2000, 4) && shopAmount < GetShopBuyLimit()) {
                    if (shopPriceTable[goods] * (shopAmount + 1) <= partyGil) {
                        shopAmount++;
                    }
                } else {
                    if (IsMenuInputRepeated(0x1000, 1) && shopAmount + 10 < GetShopBuyLimit()) {
                        if (shopPriceTable[goods] * (shopAmount + 10) <= partyGil) {
                            shopAmount += 10;
                        }
                    } else {
                        if (IsMenuInputRepeated(0x8000, 8)) {
                            shopAmount--;
                            if (shopAmount < 1) {
                                shopAmount = 1;
                            }
                        } else {
                            if (IsMenuInputRepeated(0x4000, 2)) {
                                shopAmount -= 10;
                                if (shopAmount < 1) {
                                    shopAmount = 1;
                                }
                            } else {
                                if (AreButtonsPressed(64)) {
                                    shopStep = 1;
                                    PlaySoundEffect(4);
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 5:
            if (!shopSellSlide) {
                itemCount = itemStock[sellItemRow * 2 + sellItemCursor + sellItemFirstRow * 2] >> 9;
                goods = itemStock[sellItemRow * 2 + sellItemCursor + sellItemFirstRow * 2] & 0x1ff;
                if (AreButtonsPressed(32)) {
                    TakeItem(goods | shopAmount * 512);
                    AddGil((shopPriceTable[goods] >> 1) * shopAmount);
                    PlaySoundEffect(264);
                    shopStep = 2;
                } else {
                    if (AreButtonsPressed(64)) {
                        shopStep = 2;
                        PlaySoundEffect(4);
                    } else {
                        if (IsMenuInputRepeated(0x2000, 4) && shopAmount < itemCount) {
                            shopAmount++;
                        } else {
                            if (IsMenuInputRepeated(0x1000, 1) && shopAmount + 10 < itemCount) {
                                shopAmount += 10;
                            } else {
                                if (IsMenuInputRepeated(0x8000, 8)) {
                                    shopAmount--;
                                    if (shopAmount < 1) {
                                        shopAmount = 1;
                                    }
                                } else {
                                    if (IsMenuInputRepeated(0x4000, 2)) {
                                        shopAmount -= 10;
                                        if (shopAmount < 1) {
                                            shopAmount = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 6:
            if (AreButtonsPressed(32)) {
                PlaySoundEffect(1);
                if (sellKindCursor) {
                    InitMenuCursor((MenuCursor *)sellMateriaCursor, 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 1);
                    shopStep = 3;
                } else {
                    shopStep = 2;
                }
            } else {
                if (AreButtonsPressed(64)) {
                    shopStep = 0;
                    PlaySoundEffect(4);
                    menuClearsScreen = 1;
                }
            }
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws the small picture for the kind of an item, on the 640 by 480 screen.
 * HOW: Below 128 it is an item to use. Weapons, 128 to 255, get one of nine pictures by the
 *      character they are made for; then come armour, up to 287, and accessories. The pictures
 *      stand two to a row in the window pictures.
 * Entry: x, y, the item, a value that is not used, the depth.
 * Exit: nothing. */
/* @implements 0x007143A7 ff7 DrawShopItemIcon */
void DrawShopItemIcon(int x, int y, int item, int notUsed, int depth)
{
    int kind;
    int iconV;
    int iconU;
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
    iconU = (kind & 1) * 16 + 96;
    iconV = kind / 2 * 16 + 112;
    DrawMenuSprite(x, y, iconU, iconV, 16, 16, 1, 0, 0, depth);
}

/* WHAT IT DOES: Draws the small picture for the kind of an item, on the 320 by 240 screen.
 * HOW: Below 128 it is an item to use. Weapons, 128 to 255, get one of nine pictures by the
 *      character they are made for; then come armour, up to 287, and accessories. The pictures
 *      stand two to a row in the window pictures.
 * Entry: x, y, the item, a value that is not used, the depth.
 * Exit: nothing. */
/* @implements 0x007144BE ff7 DrawShopItemIconLow */
void DrawShopItemIconLow(int x, int y, int item, int notUsed, int depth)
{
    int kind;
    int iconV;
    int iconU;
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
    iconU = (kind & 1) * 16 + 96;
    iconV = kind / 2 * 16 + 112;
    DrawMenuSpriteLow(x, y, iconU, iconV, 16, 16, 1, 0, 0, depth);
}

/* WHAT IT DOES: Draws what a piece of materia is and does, on the 640 by 480 screen.
 * HOW: Draws element and name, one star for each level (filled when it is reached), the ability
 *      points and those missing to the next level, then what it gives: spells, a summon,
 *      commands, or a value in percent, and the changes to the wearer's values. Entries that
 *      are not learned are grey. Enemy Skill (44) has its own form: 24 stars for the skills and
 *      the learned names, which roll by with the frame counter. The three master materia (48,
 *      73, 90) show only name and element.
 * Entry: the piece of materia, kind in the low byte and ability points above, or -1 for none;
 *        frame counter.
 * Exit: nothing. */
/* @implements 0x007145D5 ff7 DrawShopMateriaDetails */
void DrawShopMateriaDetails(int piece, int frame)
{
    int skills;
    int points;
    int elementOrColumnNow;
    int ownIndex;
    int lineHere;
    int materia;
    s16 oneFramePlace[2];
    s16 frameSizeHere[2];
    int colour;
    GameText *text;

    materia = piece & 0xff;
    if (piece != -1) {
        text = GetKernelText(8, 11, 8);
        elementOrColumnNow = materiaRecords[materia].element;
        if (elementOrColumnNow < 9) {
            DrawMenuText(40, 244, (char *)(elementOrColumnNow * 10 + (int)elementNames), 6, 0x3dcccccd);
        }
        DrawMenuText(40, 214, (char *)GetMateriaName(materia), 7, 0x3dced917);
        colour = GetMateriaColour(piece & 0xff);
        DrawMenuSprite(13, 212, 128, 32, 16, 16, colour, 0, 0, 0x3dcccccd);
        if (materia != 48 && (materia != 73 && (materia != 90 && materia != 44))) {
            for (ownIndex = 0; ownIndex < shopMateriaInfo->levelCount; ownIndex++) {
                if (ownIndex < shopMateriaInfo->level) {
                    DrawMenuSprite(ownIndex * 25 + 207, 212, 144, 32, 16, 16, colour, 0, 0, 0x3dcccccd);
                } else {
                    DrawMenuSprite(ownIndex * 25 + 207, 212, 144, 48, 16, 16, colour, 0, 0, 0x3dcccccd);
                }
            }
            DrawNumber(250, 270, shopMateriaInfo->apToNext, 7, 7, 0x3dcccccd);
            points = (u32)piece >> 8 & 0xffffff;
            if (points != 0xffffff) {
                DrawNumber(238, 244, points, 8, 7, 0x3dcccccd);
            } else {
                DrawMenuText(250, 244, materiaMasterLabel, 7, 0x3dcccccd);
            }
            DrawMenuText(108, 270, "4O", 5, 0x3dcccccd);
            DrawMenuText(187, 300, "%QUIP", 5, 0x3dcccccd);
            DrawMenuText(207, 244, abilityPointsLabel, 5, 0x3dcccccd);
            DrawMenuText(8, 300, "!BILITY", 5, 0x3dcccccd);
            DrawMenuText(187, 300, "%QUIP", 5, 0x3dcccccd);
            switch (materiaEffectKind) {
            case 1:
                ownIndex = 0;
                for (lineHere = ownIndex; ownIndex < 5; ownIndex++) {
                    if (*(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 26) != 255) {
                        colour = *(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 27) ? 7 : 0;
                        DrawMenuText(40, lineHere * 26 + 326, (char *)GetKernelText(0, *(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 26), 8), colour, 0x3dced917);
                        lineHere++;
                    }
                }
                break;
            case 2:
                DrawMenuText(33, 326, (char *)GetKernelText(1, shopMateriaInfo->effectId, 8), 7, 0x3dced917);
                break;
            case 3:
            case 19:
                ownIndex = 0;
                for (lineHere = ownIndex; ownIndex < 5; ownIndex++) {
                    if (*(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 26) != 255) {
                        colour = *(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 27) ? 7 : 0;
                        DrawMenuText(40, lineHere * 26 + 326, (char *)GetKernelText(5, *(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 26), 8), colour, 0x3dced917);
                        lineHere++;
                    }
                }
                break;
            default:
                switch (materia) {
                case 0:
                    DrawMenuText(30, 326, materiaMaxMpLabel, 7, 0);
                    DrawNumberZeros(140, 330, shopMateriaInfo->effectAmount, 2, 6, 0x3dced917);
                    DrawMenuSign(127, 330, 179, 7, 0x3dced917);
                    DrawMenuSign(163, 330, 211, 7, 0x3dced917);
                    break;
                case 1:
                    DrawMenuText(30, 326, materiaMaxHpLabel, 7, 0x3dcccccd);
                    DrawNumberZeros(140, 330, shopMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSign(127, 330, 179, 7, 0x3dced917);
                    DrawMenuSign(163, 330, 211, 7, 0x3dced917);
                    break;
                case 2:
                    DrawMenuText(30, 326, materiaDexterityLabel, 7, 0x3dcccccd);
                    DrawNumberZeros(143, 330, shopMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSign(130, 330, 179, 7, 0x3dced917);
                    DrawMenuSign(166, 330, 211, 7, 0x3dced917);
                    break;
                case 3:
                    DrawMenuText(30, 326, materiaMagicLabel, 7, 0);
                    DrawNumberZeros(113, 328, shopMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSign(100, 330, 179, 7, 0x3dced917);
                    DrawMenuSign(137, 330, 211, 7, 0x3dced917);
                    break;
                case 4:
                    DrawMenuText(18, 326, materiaLuckLabel, 7, 0x3dcccccd);
                    DrawNumberZeros(100, 330, shopMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSign(87, 328, 179, 7, 0x3dced917);
                    DrawMenuSign(123, 328, 211, 7, 0x3dced917);
                    break;
                case 16:
                    DrawMenuText(30, 326, materiaCoverLabel, 7, 0x3dcccccd);
                    DrawNumberZeros(113, 330, shopMateriaInfo->effectAmount, 3, 6, 0x3dcccccd);
                    DrawMenuSign(102, 330, 179, 7, 0x3dced917);
                    DrawMenuSign(148, 330, 211, 7, 0x3dced917);
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    DrawMenuText(30, 326, (char *)((materia + 25) * 20 + (int)materiaMenuWords), 7, 0x3dcccccd);
                    break;
                default:
                    DrawMenuText(30, 326, (char *)GetMateriaName(materia), 7, 0x3dcccccd);
                }
            }
            DrawShopMateriaBonuses();
        } else {
            switch (materia) {
            case 44:
                skills = (u32)piece >> 8;
                BeginMenuClip(40, 306, 300, 156);
                for (ownIndex = 0; ownIndex < 7; ownIndex++) {
                    for (elementOrColumnNow = 0; elementOrColumnNow < 2; elementOrColumnNow++) {
                        if (skills & 1 << (elementOrColumnNow + ownIndex * 2 + frame / 26 * 2) % 24) {
                            DrawMenuText(elementOrColumnNow ? 203 : 48, ownIndex * 26 + 309 - frame % 26, (char *)GetKernelText(2, (elementOrColumnNow + ownIndex * 2 + frame / 26 * 2) % 24, 8), 7, 0x3dcccccd);
                        }
                    }
                }
                EndMenuClip();
                oneFramePlace[0] = 40;
                oneFramePlace[1] = 304;
                frameSizeHere[0] = 300;
                frameSizeHere[1] = 161;
                DrawRectFrame((PsxShortVector *)oneFramePlace, 0.11f);
                for (ownIndex = 0; ownIndex < 24; ownIndex++) {
                    if (skills & 1 << ownIndex) {
                        DrawMenuSprite(ownIndex % 12 * 25 + 40, ownIndex / 12 * 29 + 246, 144, 32, 16, 16, colour, 0, 0, 0x3dcccccd);
                    } else {
                        DrawMenuSprite(ownIndex % 12 * 25 + 40, ownIndex / 12 * 29 + 246, 144, 48, 16, 16, colour, 0, 0, 0x3dcccccd);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws how a materia changes the values of its wearer, on the 640 by 480 screen.
 * HOW: One line for each of the eight values that changes: a fall in red, a rise in yellow. The
 *      last two, the most HP and MP, are in percent.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00714FC1 ff7 DrawShopMateriaBonuses */
void DrawShopMateriaBonuses(void)
{
    int bonus;
    int line;
    int numberColourNow;

    bonus = 0;
    for (line = bonus; bonus < 8; bonus++) {
        if (*(s16 *)((char *)shopMateriaInfo + bonus * 2 + 10)) {
            if (IsMateriaBonusNegative(*(s16 *)((char *)shopMateriaInfo + bonus * 2 + 10))) {
                DrawMenuSign(300, line * 24 + 330, 225, 7, 0x3dcccccd);
                numberColourNow = 2;
            } else {
                DrawMenuSign(300, line * 24 + 330, 179, 7, 0x3dcccccd);
                numberColourNow = 6;
            }
            DrawNumberZeros(313, line * 24 + 330, GetMateriaBonusSize(*(s16 *)((char *)shopMateriaInfo + bonus * 2 + 10)), 2, numberColourNow, 0x3dcccccd);
            DrawMenuText(200, line * 24 + 326, (char *)((bonus + 20) * 20 + (int)materiaMenuWords), 7, 0x3dcccccd);
            if (bonus > 5) {
                DrawMenuSign(337, line * 24 + 328, 211, 7, 0x3dcccccd);
            }
            line++;
        }
    }
}

/* WHAT IT DOES: Tells whether a number is below 0.
 * HOW: Compares it.
 * Entry: the number.
 * Exit: 1 or 0. */
/* @implements 0x0071511D ff7 IsMateriaBonusNegative */
int IsMateriaBonusNegative(int value)
{
    return value < 0;
}

/* WHAT IT DOES: Gives a number without its sign.
 * HOW: Turns it round when it is below 0.
 * Entry: the number.
 * Exit: its size. */
/* @implements 0x0071512B ff7 GetMateriaBonusSize */
int GetMateriaBonusSize(int value)
{
    return value < 0 ? 0 - value : value;
}

/* WHAT IT DOES: Draws what a piece of materia is and does, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: the piece of materia, kind in the low byte and ability points above, or -1 for none;
 *        frame counter.
 * Exit: nothing. */
/* @implements 0x0071514C ff7 DrawShopMateriaDetailsLow */
void DrawShopMateriaDetailsLow(int piece, int frame)
{
    int skills;
    int points;
    int elementOrColumnNow;
    int ownIndex;
    int lineHere;
    int materia;
    s16 oneFramePlace[2];
    s16 frameSizeHere[2];
    int colour;
    GameText *text;

    materia = piece & 0xff;
    if (piece != -1) {
        text = GetKernelText(8, 11, 8);
        elementOrColumnNow = materiaRecords[materia].element;
        if (elementOrColumnNow < 9) {
            DrawMenuTextLow(20, 122, (char *)(elementOrColumnNow * 10 + (int)elementNames), 6, 0x3dcccccd);
        }
        DrawMenuTextLow(20, 107, (char *)GetMateriaName(materia), 7, 0x3dced917);
        colour = GetMateriaColour(piece & 0xff);
        DrawMenuSpriteLow(7, 106, 128, 32, 16, 16, colour, 0, 0, 0x3dcccccd);
        if (materia != 48 && (materia != 73 && (materia != 90 && materia != 44))) {
            for (ownIndex = 0; ownIndex < shopMateriaInfo->levelCount; ownIndex++) {
                if (ownIndex < shopMateriaInfo->level) {
                    DrawMenuSpriteLow(ownIndex * 13 + 104, 106, 144, 32, 16, 16, colour, 0, 0, 0x3dcccccd);
                } else {
                    DrawMenuSpriteLow(ownIndex * 13 + 104, 106, 144, 48, 16, 16, colour, 0, 0, 0x3dcccccd);
                }
            }
            DrawNumberLow(125, 135, shopMateriaInfo->apToNext, 7, 7, 0x3dcccccd);
            points = (u32)piece >> 8 & 0xffffff;
            if (points != 0xffffff) {
                DrawNumberLow(119, 122, points, 8, 7, 0x3dcccccd);
            } else {
                DrawMenuTextLow(125, 122, materiaMasterLabel, 7, 0x3dcccccd);
            }
            DrawMenuTextLow(54, 135, "4O", 5, 0x3dcccccd);
            DrawMenuTextLow(94, 150, "%QUIP", 5, 0x3dcccccd);
            DrawMenuTextLow(104, 122, abilityPointsLabel, 5, 0x3dcccccd);
            DrawMenuTextLow(4, 150, "!BILITY", 5, 0x3dcccccd);
            DrawMenuTextLow(94, 150, "%QUIP", 5, 0x3dcccccd);
            switch (materiaEffectKind) {
            case 1:
                ownIndex = 0;
                for (lineHere = ownIndex; ownIndex < 5; ownIndex++) {
                    if (*(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 26) != 255) {
                        colour = *(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 27) ? 7 : 0;
                        DrawMenuTextLow(20, lineHere * 13 + 163, (char *)GetKernelText(0, *(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 26), 8), colour, 0x3dced917);
                        lineHere++;
                    }
                }
                break;
            case 2:
                DrawMenuTextLow(17, 163, (char *)GetKernelText(1, shopMateriaInfo->effectId, 8), 7, 0x3dced917);
                break;
            case 3:
            case 19:
                ownIndex = 0;
                for (lineHere = ownIndex; ownIndex < 5; ownIndex++) {
                    if (*(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 26) != 255) {
                        colour = *(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 27) ? 7 : 0;
                        DrawMenuTextLow(20, lineHere * 13 + 163, (char *)GetKernelText(5, *(u8 *)((char *)shopMateriaInfo + ownIndex * 2 + 26), 8), colour, 0x3dced917);
                        lineHere++;
                    }
                }
                break;
            default:
                switch (materia) {
                case 0:
                    DrawMenuTextLow(15, 163, materiaMaxMpLabel, 7, 0);
                    DrawNumberZerosLow(70, 165, shopMateriaInfo->effectAmount, 2, 6, 0x3dced917);
                    DrawMenuSignLow(64, 165, 179, 7, 0x3dced917);
                    DrawMenuSignLow(82, 165, 211, 7, 0x3dced917);
                    break;
                case 1:
                    DrawMenuTextLow(15, 163, materiaMaxHpLabel, 7, 0x3dcccccd);
                    DrawNumberZerosLow(70, 165, shopMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSignLow(64, 165, 179, 7, 0x3dced917);
                    DrawMenuSignLow(82, 165, 211, 7, 0x3dced917);
                    break;
                case 2:
                    DrawMenuTextLow(15, 163, materiaDexterityLabel, 7, 0x3dcccccd);
                    DrawNumberZerosLow(72, 165, shopMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSignLow(65, 165, 179, 7, 0x3dced917);
                    DrawMenuSignLow(83, 165, 211, 7, 0x3dced917);
                    break;
                case 3:
                    DrawMenuTextLow(15, 163, materiaMagicLabel, 7, 0);
                    DrawNumberZerosLow(57, 164, shopMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSignLow(50, 165, 179, 7, 0x3dced917);
                    DrawMenuSignLow(69, 165, 211, 7, 0x3dced917);
                    break;
                case 4:
                    DrawMenuTextLow(9, 163, materiaLuckLabel, 7, 0x3dcccccd);
                    DrawNumberZerosLow(50, 165, shopMateriaInfo->effectAmount, 2, 6, 0x3dcccccd);
                    DrawMenuSignLow(44, 164, 179, 7, 0x3dced917);
                    DrawMenuSignLow(62, 164, 211, 7, 0x3dced917);
                    break;
                case 16:
                    DrawMenuTextLow(15, 163, materiaCoverLabel, 7, 0x3dcccccd);
                    DrawNumberZerosLow(57, 165, shopMateriaInfo->effectAmount, 3, 6, 0x3dcccccd);
                    DrawMenuSignLow(51, 165, 179, 7, 0x3dced917);
                    DrawMenuSignLow(74, 165, 211, 7, 0x3dced917);
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    DrawMenuTextLow(15, 163, (char *)((materia + 25) * 20 + (int)materiaMenuWords), 7, 0x3dcccccd);
                    break;
                default:
                    DrawMenuTextLow(15, 163, (char *)GetMateriaName(materia), 7, 0x3dcccccd);
                }
            }
            DrawShopMateriaBonusesLow();
        } else {
            switch (materia) {
            case 44:
                skills = (u32)piece >> 8;
                BeginMenuClipLow(20, 153, 150, 78);
                for (ownIndex = 0; ownIndex < 7; ownIndex++) {
                    for (elementOrColumnNow = 0; elementOrColumnNow < 2; elementOrColumnNow++) {
                        if (skills & 1 << (elementOrColumnNow + ownIndex * 2 + frame / 13 * 2) % 24) {
                            DrawMenuTextLow(elementOrColumnNow ? 102 : 24, ownIndex * 13 + 155 - frame % 13, (char *)GetKernelText(2, (elementOrColumnNow + ownIndex * 2 + frame / 13 * 2) % 24, 8), 7, 0x3dcccccd);
                        }
                    }
                }
                EndMenuClipLow();
                oneFramePlace[0] = 20;
                oneFramePlace[1] = 152;
                frameSizeHere[0] = 150;
                frameSizeHere[1] = 81;
                DrawRectFrameLow((PsxShortVector *)oneFramePlace, 0.11f);
                for (ownIndex = 0; ownIndex < 24; ownIndex++) {
                    if (skills & 1 << ownIndex) {
                        DrawMenuSpriteLow(ownIndex % 12 * 13 + 20, ownIndex / 12 * 15 + 123, 144, 32, 16, 16, colour, 0, 0, 0x3dcccccd);
                    } else {
                        DrawMenuSpriteLow(ownIndex % 12 * 13 + 20, ownIndex / 12 * 15 + 123, 144, 48, 16, 16, colour, 0, 0, 0x3dcccccd);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws how a materia changes the values of its wearer, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00715AE4 ff7 DrawShopMateriaBonusesLow */
void DrawShopMateriaBonusesLow(void)
{
    int bonus;
    int line;
    int numberColourNow;

    bonus = 0;
    for (line = bonus; bonus < 8; bonus++) {
        if (*(s16 *)((char *)shopMateriaInfo + bonus * 2 + 10)) {
            if (IsMateriaBonusNegative(*(s16 *)((char *)shopMateriaInfo + bonus * 2 + 10))) {
                DrawMenuSignLow(150, line * 12 + 165, 225, 7, 0x3dcccccd);
                numberColourNow = 2;
            } else {
                DrawMenuSignLow(150, line * 12 + 165, 179, 7, 0x3dcccccd);
                numberColourNow = 6;
            }
            DrawNumberZerosLow(157, line * 12 + 165, GetMateriaBonusSize(*(s16 *)((char *)shopMateriaInfo + bonus * 2 + 10)), 2, numberColourNow, 0x3dcccccd);
            DrawMenuTextLow(100, line * 12 + 163, (char *)((bonus + 20) * 20 + (int)materiaMenuWords), 7, 0x3dcccccd);
            if (bonus > 5) {
                DrawMenuSignLow(169, line * 12 + 164, 211, 7, 0x3dcccccd);
            }
            line++;
        }
    }
}

/* WHAT IT DOES: Draws the materia slots of a weapon or an armour that is to be bought, on the
 *      640 by 480 screen.
 * HOW: Draws a ring for each of the eight slots that exists, another one from kind 5 on, then
 *      the link in front of the slots of kind 3 and 7, and the dark frame.
 * Entry: x, y, the kinds of the eight slots, 0 for no slot.
 * Exit: nothing. */
/* @implements 0x00715C3D ff7 DrawShopMateriaSlots */
void DrawShopMateriaSlots(int x, int y, u8 *slots)
{
    int i;
    s16 place[2];
    s16 frameSize[2];

    for (i = 0; i < 8; i++) {
        if (slots[i]) {
            if (slots[i] > 4) {
                DrawMenuSprite(x + i * 27, y, 128, 48, 16, 16, 1, 0, 0, 0x3c23d70a);
            } else {
                DrawMenuSprite(x + i * 27, y, 112, 32, 16, 16, 1, 0, 0, 0x3c23d70a);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (slots[i] && (slots[i] == 3 || slots[i] == 7)) {
            DrawMenuSprite(x + i * 27 + (-13), y, 112, 48, 16, 16, 1, 0, 0, 0);
        }
    }
    place[0] = x - 3;
    place[1] = y;
    frameSize[0] = 213;
    frameSize[1] = 24;
    DrawRectFrame((PsxShortVector *)place, 0.01f);
}

/* WHAT IT DOES: Draws the materia slots of a weapon or an armour that is to be bought, on the
 *      320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: x, y, the kinds of the eight slots, 0 for no slot.
 * Exit: nothing. */
/* @implements 0x00715D7B ff7 DrawShopMateriaSlotsLow */
void DrawShopMateriaSlotsLow(int x, int y, u8 *slots)
{
    int i;
    s16 place[2];
    s16 frameSize[2];

    for (i = 0; i < 8; i++) {
        if (slots[i]) {
            if (slots[i] > 4) {
                DrawMenuSpriteLow(x + i * 14, y, 128, 48, 16, 16, 1, 0, 0, 0x3c23d70a);
            } else {
                DrawMenuSpriteLow(x + i * 14, y, 112, 32, 16, 16, 1, 0, 0, 0x3c23d70a);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (slots[i] && (slots[i] == 3 || slots[i] == 7)) {
            DrawMenuSpriteLow(x + i * 14 + (-7), y, 112, 48, 16, 16, 1, 0, 0, 0);
        }
    }
    place[0] = x - 2;
    place[1] = y;
    frameSize[0] = 107;
    frameSize[1] = 12;
    DrawRectFrameLow((PsxShortVector *)place, 0.01f);
}

/* WHAT IT DOES: Gives what the shop pays for a piece of materia.
 * HOW: The price is its ability points. A mastered piece (all bits of the points set) brings 70
 *      times its buying price, and a kind that costs 1 gil brings 1.
 * Entry: the piece of materia, or -1 for none.
 * Exit: the price in gil, 0 for none. */
/* @implements 0x00715EB9 ff7 GetMateriaSellingPrice */
int GetMateriaSellingPrice(int piece)
{
    int price;

    if (piece == -1) {
        return 0;
    }
    if (shopPriceTable[(piece & 0xff) + 384] == 1) {
        return 1;
    }
    price = (u32)piece >> 8;
    if (price == 0xffffff) {
        price = shopPriceTable[(piece & 0xff) + 384] * 70;
    }
    return price;
}

/* WHAT IT DOES: Gives what the shop would pay for a piece of materia once it is mastered.
 * HOW: 70 times its buying price; a kind that costs 1 gil brings 1.
 * Entry: the piece of materia, or -1 for none.
 * Exit: the price in gil, 0 for none. */
/* @implements 0x00715F1A ff7 GetMasteredMateriaPrice */
int GetMasteredMateriaPrice(int piece)
{
    int price;

    if (piece == -1) {
        return 0;
    }
    if (shopPriceTable[(piece & 0xff) + 384] == 1) {
        return 1;
    }
    price = shopPriceTable[(piece & 0xff) + 384] * 70;
    return price;
}

/* WHAT IT DOES: Counts how many pieces of one kind of materia the characters wear.
 * HOW: Looks at all slots of weapon and armour of every character the player can use. The test
 *      for 255 reads four bytes of a one byte argument.
 * Entry: the kind of materia; 255 stands for none.
 * Exit: the number. */
/* @implements 0x00715F69 ff7 CountEquippedMateria */
int CountEquippedMateria(u8 materia)
{
    int count;
    int slot;
    int character;

    count = 0;
    if (*(int *)&materia == 255) {
        return 0;
    }
    for (character = 0; character < 9; character++) {
        if (!(availableCharacters & 1 << character)) {
            continue;
        }
        for (slot = 0; slot < 8; slot++) {
            if ((*(int *)((char *)characterRecords + character * 132 + slot * 4 + 64) & 0xff) == materia) {
                count++;
            }
        }
        for (slot = 0; slot < 8; slot++) {
            if ((*(int *)((char *)characterRecords + character * 132 + slot * 4 + 96) & 0xff) == materia) {
                count++;
            }
        }
    }
    return count;
}

/* WHAT IT DOES: Counts how many characters wear one weapon, armour or accessory.
 * HOW: Looks at every character the player can use. Items below 128 are not worn.
 * Entry: the item.
 * Exit: the number. */
/* @implements 0x0071605D ff7 CountEquippedItem */
int CountEquippedItem(int item)
{
    int count;
    int character;

    count = 0;
    for (character = 0; character < 9; character++) {
        if (!(availableCharacters & 1 << character)) {
            continue;
        }
        if (item < 128) {
        } else if (item < 256) {
            if (characterRecords[character].weapon + 128 == item) {
                count++;
            }
        } else if (item < 288) {
            if (characterRecords[character].armor + 256 == item) {
                count++;
            }
        } else if (item < 320 && characterRecords[character].accessory + 288 == item) {
            count++;
        }
    }
    return count;
}

/* WHAT IT DOES: Clears up after the shop screen.
 * HOW: Frees the portraits.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071614B ff7 CloseShopScreen */
void CloseShopScreen(void)
{
    FreeCharacterPortraits();
}

/* WHAT IT DOES: Runs the shop screen for one frame.
 * HOW: The first call chooses the shop and prepares the screen. Then every call draws and
 *      handles one frame until the picture has faded out; then the portraits are freed and the
 *      menu is marked as finished.
 * Entry: the number of the shop.
 * Exit: nothing. */
/* @implements 0x00716155 ff7 RunShopMenu */
void RunShopMenu(int shop)
{
    if (!shopScreenOpen) {
        ChooseShop(shop);
        shopFadeState = 0;
        shopFrame = shopFadeState;
        StartShopScreen();
        shopFrameToggle = 0;
        menuTitleNumber = 15;
        SetInputRepeat(200, 50);
        separateScreenOpen = 1;
        shopScreenOpen = separateScreenOpen;
    }
    if (shopFadeState != -1 && shopScreenOpen == 1) {
        UpdateShopScreen(shopFrame);
        if (shopFadeState == -1) {
            separateScreenOpen = 0;
            shopScreenOpen = separateScreenOpen;
        }
        shopFrameToggle ^= 1;
        shopFrame++;
    }
    if (shopScreenOpen != 1 && shopFadeState == -1) {
        CloseShopScreen();
        menuIsFinished = 1;
    }
}
