#include "game.h"

/* WHAT IT DOES: Sets the start values of the equipment screen of the main menu.
 * HOW: Starts at the row of the weapon, takes over the member the other screens show, sets up
 *      the cursors of the three rows and of the list, and chooses the window places for the
 *      screen size.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006FBE40 ff7 OpenEquipMenu */
void OpenEquipMenu(void)
{
    equipMenuState = 0;
    equipmentChanged = equipMenuState;
    equipMember = menuMember;
    InitMenuCursor((MenuCursor *)equipCursors, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    InitMenuCursor((MenuCursor *)equipListCursor, 0, 0, 1, 8, 0, 0, 1, 16, 0, 0, 0, 0, 0, 1);
    if (isLowResolution != 1) {
        equipRects = (EquipMenuRects *)equipWindowRects;
    } else {
        equipRects = (EquipMenuRects *)equipWindowRectsLow;
    }
}

/* WHAT IT DOES: Draws the equipment screen of a party member and handles its input, for one
 *      frame.
 * HOW: equipMenuState is the step: 0 the rows weapon, armour and accessory, 1 the list of what
 *      can be put on. The drawing stands there twice, for the 640 by 480 and the 320 by 240
 *      screen: what the member wears, the materia slots and growth of the weapon or armour
 *      under the cursor, its description, the values before and after, and up to eight entries
 *      of the list. Growth numbers above 3 are shown with an empty text. In step 0 buttons 4
 *      and 8 go to the member before or after, 32 opens the list unless equipment is locked or
 *      nothing fits, 16 takes the accessory off, 128 goes to the materia screen. 64 closes the
 *      screen, but goes to the materia screen when a weapon or armour was changed. In step 1
 *      button 32 exchanges the equipment: the old piece goes back to the stock, the new one is
 *      taken from it, materia in slots that the new piece does not have goes to the materia
 *      stock, and the member's values are worked out anew. The 320 by 240 part measures one
 *      text with the width of the large letters, so it stands a little to the left while the
 *      list is open.
 * Entry: frame counter; its bit 1 makes the hand that waits blink.
 * Exit: nothing; the member's equipment, the stock and the values are changed. */
/* @implements 0x006FBED6 ff7 RunEquipMenu */
void RunEquipMenu(int frame)
{
    int removed;
    int recordNumber;
    int growth;
    int item;
    int curRow;
    int thisShownRows;
    int slot;
    u8 *newSlotsPointer;
    SavedCharacter *curCharacters;

    if (isLowResolution != 1) {
        DrawMenuTitle(menuTitleNumber);
        recordNumber = characterRecordNumbers[partyMembers[equipMember]];
        curCharacters = (SavedCharacter *)&characterRecords[0].character;
        if (equipMenuState == 1) {
            BeginMenuClip(316, 171, 324, 303);
            if (equipChoiceCount > 8) {
                equipBarVisibleRows = 8;
                equipBarTotalRows = equipChoiceCount;
                equipBarFirstRow = equipListFirstRow;
                equipBarX = 618;
                equipBarY = 171;
                equipBarWidth = 17;
                equipBarHeight = 303;
                DrawScrollBar((ScrollBar *)&equipBarVisibleRows, 0x3e4ccccd);
            }
            thisShownRows = equipChoiceCount > 8 ? 8 : equipChoiceCount;
            if (equipListScrollState) {
                thisShownRows++;
            }
            for (curRow = 0; curRow < thisShownRows; curRow++) {
                switch (equipKindRow) {
                case 0:
                    item = *(u8 *)((char *)equipChoices + curRow + equipListFirstRow) + 128;
                    break;
                case 1:
                    item = *(u8 *)((char *)equipChoices + curRow + equipListFirstRow) + 256;
                    break;
                case 2:
                    item = *(u8 *)((char *)equipChoices + curRow + equipListFirstRow) + 288;
                }
                DrawMenuText(427, curRow * 36 + equipListRowStep * 9 + 193, (char *)GetItemName(item), 7, 0x3e4ccccd);
            }
            EndMenuClip();
        }
        switch (equipMenuState) {
        case 0:
            DrawMenuHand(207, equipKindRow * 36 + 17, 0x3dced917);
            if (equipKindRow != 2) {
                DrawMenuText(27, equipRects->window2Y + 21, equipSlotText, 5, 0x3dced917);
                DrawMenuText(27, equipRects->window2Y + 64, equipGrowthText, 5, 0x3dced917);
                switch (equipKindRow) {
                case 0:
                    item = characterRecords[characterRecordNumbers[partyMembers[equipMember]]].weapon;
                    DrawEquipmentSlots(153, equipRects->window2Y + 21, (u8 *)(item * 44 + (int)&weaponTable[0].materiaSlots));
                    growth = weaponTable[item].materiaGrowth;
                    break;
                case 1:
                    item = characterRecords[characterRecordNumbers[partyMembers[equipMember]]].armor;
                    DrawEquipmentSlots(153, equipRects->window2Y + 21, (u8 *)(item * 36 + (int)&armorTable[0].materiaSlots));
                    growth = armorTable[item].materiaGrowth;
                }
                switch (growth) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    growth = 4;
                }
                DrawMenuText(243 - GetTextWidth((char *)((growth + 19) * 12 + (int)equipTexts)) / 2, equipRects->window2Y + 64, (char *)((growth + 19) * 12 + (int)equipTexts), 7, 0x3e4ccccd);
            }
            break;
        case 1:
            if (frame & 2) {
                DrawMenuHand(207, equipKindRow * 36 + 17, 0x3dced917);
            }
            DrawMenuHand(385, equipListRow * 36 + 197, 0x3dced917);
            if (equipKindRow != 2) {
                DrawMenuText(27, equipRects->window2Y + 21, equipSlotText, 5, 0x3dced917);
                DrawMenuText(27, equipRects->window2Y + 64, equipGrowthText, 5, 0x3dced917);
                switch (equipKindRow) {
                case 0:
                    item = *(u8 *)((char *)equipChoices + equipListRow + equipListFirstRow);
                    DrawEquipmentSlots(153, equipRects->window2Y + 21, (u8 *)(item * 44 + (int)&weaponTable[0].materiaSlots));
                    growth = weaponTable[item].materiaGrowth;
                    break;
                case 1:
                    item = *(u8 *)((char *)equipChoices + equipListRow + equipListFirstRow);
                    DrawEquipmentSlots(153, equipRects->window2Y + 21, (u8 *)(item * 36 + (int)&armorTable[0].materiaSlots));
                    growth = armorTable[item].materiaGrowth;
                }
                switch (growth) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    growth = 4;
                }
                DrawMenuText(243 - GetTextWidth((char *)((growth + 19) * 12 + (int)equipTexts)) / 2, equipRects->window2Y + 64, (char *)((growth + 19) * 12 + (int)equipTexts), 7, 0x3e4ccccd);
            }
        }
        for (curRow = 0; curRow < 3; curRow++) {
            DrawMenuText(250, curRow * 34 + 13, (char *)(curRow * 12 + (int)equipTexts), 5, 0x3e4ccccd);
        }
        DrawEquipmentStats(53, equipRects->window3Y + 26);
        DrawMemberSummary(110, 17, equipMember, 0x3e4ccccd);
        DrawPartyPortrait(17, 9, equipMember, 0x3e4ccccd);
        DrawMenuText(303, 13, (char *)GetItemName(curCharacters[recordNumber].weapon + 128), 7, 0x3e4ccccd);
        DrawMenuText(303, 47, (char *)GetItemName(curCharacters[recordNumber].armor + 256), 7, 0x3e4ccccd);
        if (curCharacters[recordNumber].accessory != 255) {
            DrawMenuText(303, 81, (char *)GetItemName(curCharacters[recordNumber].accessory + 288), 7, 0x3e4ccccd);
        }
        if (equipMenuState == 1) {
            switch (equipKindRow) {
            case 0:
                DrawMenuText(24, equipRects->window1Y + 13, (char *)GetKernelText(4, *(u8 *)((char *)equipChoices + equipListFirstRow + equipListRow) + 128, 0), 7, 0x3e4ccccd);
                break;
            case 1:
                DrawMenuText(24, equipRects->window1Y + 13, (char *)GetKernelText(4, *(u8 *)((char *)equipChoices + equipListFirstRow + equipListRow) + 256, 0), 7, 0x3e4ccccd);
                break;
            case 2:
                DrawMenuText(24, equipRects->window1Y + 13, (char *)GetKernelText(4, *(u8 *)((char *)equipChoices + equipListFirstRow + equipListRow) + 288, 0), 7, 0x3e4ccccd);
            }
        } else {
            switch (equipKindRow) {
            case 0:
                DrawMenuText(24, equipRects->window1Y + 13, (char *)GetKernelText(4, characterRecords[characterRecordNumbers[partyMembers[equipMember]]].weapon + 128, 0), 7, 0x3e4ccccd);
                break;
            case 1:
                DrawMenuText(24, equipRects->window1Y + 13, (char *)GetKernelText(4, characterRecords[characterRecordNumbers[partyMembers[equipMember]]].armor + 256, 0), 7, 0x3e4ccccd);
                break;
            case 2:
                if (characterRecords[characterRecordNumbers[partyMembers[equipMember]]].accessory != 255) {
                    DrawMenuText(24, equipRects->window1Y + 13, (char *)GetKernelText(4, characterRecords[characterRecordNumbers[partyMembers[equipMember]]].accessory + 288, 0), 7, 0x3e4ccccd);
                }
            }
        }
        for (slot = 0; slot < 2; slot++) {
            DrawMenuWindow((MenuRects *)((int)equipRects + slot * 8), 0.3f);
        }
        DrawMenuWindow((MenuRects *)((int)equipRects + 16), 0.4f);
        DrawMenuWindow((MenuRects *)((int)equipRects + 24), 0.5f);
        DrawMenuWindow((MenuRects *)((int)equipRects + 32), 0.6f);
    } else {
        DrawMenuTitleLow(menuTitleNumber);
        recordNumber = characterRecordNumbers[partyMembers[equipMember]];
        curCharacters = (SavedCharacter *)&characterRecords[0].character;
        if (equipMenuState == 1) {
            BeginMenuClipLow(158, 86, 162, 152);
            if (equipChoiceCount > 8) {
                equipBarVisibleRows = 8;
                equipBarTotalRows = equipChoiceCount;
                equipBarFirstRow = equipListFirstRow;
                equipBarX = 309;
                equipBarY = 86;
                equipBarWidth = 9;
                equipBarHeight = 152;
                DrawScrollBarLow((ScrollBar *)&equipBarVisibleRows, 0x3e4ccccd);
            }
            MarkMenuPart(9);
            thisShownRows = equipChoiceCount > 8 ? 8 : equipChoiceCount;
            if (equipListScrollState) {
                thisShownRows++;
            }
            for (curRow = 0; curRow < thisShownRows; curRow++) {
                switch (equipKindRow) {
                case 0:
                    item = *(u8 *)((char *)equipChoices + curRow + equipListFirstRow) + 128;
                    break;
                case 1:
                    item = *(u8 *)((char *)equipChoices + curRow + equipListFirstRow) + 256;
                    break;
                case 2:
                    item = *(u8 *)((char *)equipChoices + curRow + equipListFirstRow) + 288;
                }
                DrawMenuTextLow(214, curRow * 18 + equipListRowStep * 5 + 97, (char *)GetItemName(item), 7, 0x3e4ccccd);
            }
            EndMenuClipLow();
        }
        switch (equipMenuState) {
        case 0:
            DrawMenuHandLow(104, equipKindRow * 18 + 9, 0x3dced917);
            if (equipKindRow != 2) {
                DrawMenuTextLow(14, equipRects->window2Y + 11, equipSlotText, 5, 0x3dced917);
                DrawMenuTextLow(14, equipRects->window2Y + 32, equipGrowthText, 5, 0x3dced917);
                switch (equipKindRow) {
                case 0:
                    item = characterRecords[characterRecordNumbers[partyMembers[equipMember]]].weapon;
                    DrawEquipmentSlotsLow(77, equipRects->window2Y + 11, (u8 *)(item * 44 + (int)&weaponTable[0].materiaSlots));
                    growth = weaponTable[item].materiaGrowth;
                    break;
                case 1:
                    item = characterRecords[characterRecordNumbers[partyMembers[equipMember]]].armor;
                    DrawEquipmentSlotsLow(77, equipRects->window2Y + 11, (u8 *)(item * 36 + (int)&armorTable[0].materiaSlots));
                    growth = armorTable[item].materiaGrowth;
                }
                switch (growth) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    growth = 4;
                }
                DrawMenuTextLow(122 - GetTextWidthLow((char *)((growth + 19) * 12 + (int)equipTexts)) / 2, equipRects->window2Y + 32, (char *)((growth + 19) * 12 + (int)equipTexts), 7, 0x3e4ccccd);
            }
            break;
        case 1:
            if (frame & 2) {
                DrawMenuHandLow(104, equipKindRow * 18 + 9, 0x3dced917);
            }
            DrawMenuHandLow(193, equipListRow * 18 + 99, 0x3dced917);
            if (equipKindRow != 2) {
                DrawMenuTextLow(14, equipRects->window2Y + 11, equipSlotText, 5, 0x3dced917);
                DrawMenuTextLow(14, equipRects->window2Y + 32, equipGrowthText, 5, 0x3dced917);
                switch (equipKindRow) {
                case 0:
                    item = *(u8 *)((char *)equipChoices + equipListRow + equipListFirstRow);
                    DrawEquipmentSlotsLow(77, equipRects->window2Y + 11, (u8 *)(item * 44 + (int)&weaponTable[0].materiaSlots));
                    growth = weaponTable[item].materiaGrowth;
                    break;
                case 1:
                    item = *(u8 *)((char *)equipChoices + equipListRow + equipListFirstRow);
                    DrawEquipmentSlotsLow(77, equipRects->window2Y + 11, (u8 *)(item * 36 + (int)&armorTable[0].materiaSlots));
                    growth = armorTable[item].materiaGrowth;
                }
                switch (growth) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    growth = 4;
                }
                DrawMenuTextLow(122 - GetTextWidth((char *)((growth + 19) * 12 + (int)equipTexts)) / 2, equipRects->window2Y + 32, (char *)((growth + 19) * 12 + (int)equipTexts), 7, 0x3e4ccccd);
            }
        }
        MarkMenuPart(8);
        for (curRow = 0; curRow < 3; curRow++) {
            DrawMenuTextLow(125, curRow * 17 + 7, (char *)(curRow * 12 + (int)equipTexts), 5, 0x3e4ccccd);
        }
        DrawEquipmentStatsLow(27, equipRects->window3Y + 13);
        DrawMemberSummaryLow(55, 9, equipMember, 0x3e4ccccd);
        DrawPartyPortraitLow(9, 5, equipMember, 0x3e4ccccd);
        MarkMenuPart(10);
        DrawMenuTextLow(152, 7, (char *)GetItemName(curCharacters[recordNumber].weapon + 128), 7, 0x3e4ccccd);
        DrawMenuTextLow(152, 24, (char *)GetItemName(curCharacters[recordNumber].armor + 256), 7, 0x3e4ccccd);
        if (curCharacters[recordNumber].accessory != 255) {
            DrawMenuTextLow(152, 41, (char *)GetItemName(curCharacters[recordNumber].accessory + 288), 7, 0x3e4ccccd);
        }
        if (equipMenuState == 1) {
            switch (equipKindRow) {
            case 0:
                DrawMenuTextLow(12, equipRects->window1Y + 7, (char *)GetKernelText(4, *(u8 *)((char *)equipChoices + equipListFirstRow + equipListRow) + 128, 0), 7, 0x3e4ccccd);
                break;
            case 1:
                DrawMenuTextLow(12, equipRects->window1Y + 7, (char *)GetKernelText(4, *(u8 *)((char *)equipChoices + equipListFirstRow + equipListRow) + 256, 0), 7, 0x3e4ccccd);
                break;
            case 2:
                DrawMenuTextLow(12, equipRects->window1Y + 7, (char *)GetKernelText(4, *(u8 *)((char *)equipChoices + equipListFirstRow + equipListRow) + 288, 0), 7, 0x3e4ccccd);
            }
        } else {
            switch (equipKindRow) {
            case 0:
                DrawMenuTextLow(12, equipRects->window1Y + 7, (char *)GetKernelText(4, characterRecords[characterRecordNumbers[partyMembers[equipMember]]].weapon + 128, 0), 7, 0x3e4ccccd);
                break;
            case 1:
                DrawMenuTextLow(12, equipRects->window1Y + 7, (char *)GetKernelText(4, characterRecords[characterRecordNumbers[partyMembers[equipMember]]].armor + 256, 0), 7, 0x3e4ccccd);
                break;
            case 2:
                if (characterRecords[characterRecordNumbers[partyMembers[equipMember]]].accessory != 255) {
                    DrawMenuTextLow(12, equipRects->window1Y + 7, (char *)GetKernelText(4, characterRecords[characterRecordNumbers[partyMembers[equipMember]]].accessory + 288, 0), 7, 0x3e4ccccd);
                }
            }
        }
        for (slot = 0; slot < 2; slot++) {
            DrawMenuWindowLow((MenuRects *)((int)equipRects + slot * 8), 0.3f);
        }
        DrawMenuWindowLow((MenuRects *)((int)equipRects + 16), 0.4f);
        DrawMenuWindowLow((MenuRects *)((int)equipRects + 24), 0.5f);
        DrawMenuWindowLow((MenuRects *)((int)equipRects + 32), 0.6f);
    }
    if (!GetMenuTransition()) {
        MoveMenuCursor((MenuCursor *)(equipMenuState * 56 + (int)equipCursors));
        switch (equipMenuState) {
        case 0:
            if (IsMenuButtonRepeated(4)) {
                do {
                    equipMember--;
                    if (equipMember < 0) {
                        equipMember = 2;
                    }
                } while (partyMembers[equipMember] == 255);
            } else {
                if (IsMenuButtonRepeated(8)) {
                    do {
                        equipMember++;
                        if (equipMember > 2) {
                            equipMember = 0;
                        }
                    } while (partyMembers[equipMember] == 255);
                }
            }
            if (IsMenuButtonRepeated(64)) {
                if (equipmentChanged && (materiaScreenAlwaysOpen || materiaMenuVisible)) {
                    PlaySoundEffect(1);
                    StartMenuTransition(4, 3);
                    SetMenuScreen(3);
                    menuMember = equipMember;
                } else {
                    PlaySoundEffect(4);
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                }
            } else {
                if (IsMenuButtonRepeated(32)) {
                    ListFittingEquipment(equipKindRow);
                    if (!equipChoiceCount || equipmentLockFlags & 1) {
                        PlaySoundEffect(3);
                    } else {
                        PlaySoundEffect(1);
                        equipMenuState = 1;
                        thisShownRows = equipChoiceCount > 8 ? 8 : equipChoiceCount;
                        InitMenuCursor((MenuCursor *)equipListCursor, 0, 0, 1, thisShownRows, 0, 0, 1, equipChoiceCount, 0, 0, 0, 0, 0, 1);
                    }
                } else {
                    if (IsMenuButtonRepeated(128) && (materiaScreenAlwaysOpen || materiaMenuVisible)) {
                        PlaySoundEffect(1);
                        StartMenuTransition(4, 3);
                        SetMenuScreen(3);
                        menuMember = equipMember;
                    } else {
                        if (IsMenuButtonRepeated(16) && (!(equipmentLockFlags & 1) && equipKindRow == 2)) {
                            PlaySoundEffect(4);
                            if (curCharacters[recordNumber].accessory != 255) {
                                AddItem(curCharacters[recordNumber].accessory + 288 | 0x200);
                            }
                            curCharacters[recordNumber].accessory = 255;
                            ComputeMemberStats(equipMember);
                            UpdateCharacterStats(equipMember);
                            UpdatePartyWideBonuses();
                        }
                    }
                }
            }
            break;
        case 1:
            if (IsMenuButtonRepeated(32)) {
                PlaySoundEffect(447);
                equipMenuState = 0;
                item = *(u8 *)((char *)equipChoices + equipListRow + equipListFirstRow);
                switch (equipKindRow) {
                case 0:
                    newSlotsPointer = (u8 *)(item * 44 + (int)&weaponTable[0].materiaSlots);
                    removed = curCharacters[recordNumber].weapon;
                    curCharacters[recordNumber].weapon = item;
                    removed += 128;
                    item += 128;
                    equipmentChanged = 1;
                    for (slot = 0; slot < 8; slot++) {
                        if (!newSlotsPointer[slot] && *(int *)((char *)curCharacters + recordNumber * 132 + slot * 4 + 64) != -1) {
                            ClearNewMateria();
                            AddNewMateria(*(int *)((char *)curCharacters + recordNumber * 132 + slot * 4 + 64));
                            ClearNewMateria();
                            *(int *)((char *)curCharacters + recordNumber * 132 + slot * 4 + 64) = -1;
                        }
                    }
                    AddItem(removed | 0x200);
                    break;
                case 1:
                    removed = curCharacters[recordNumber].armor;
                    curCharacters[recordNumber].armor = item;
                    removed += 256;
                    item += 256;
                    equipmentChanged = 1;
                    newSlotsPointer = GetArmorSlots(equipMember);
                    for (slot = 0; slot < 8; slot++) {
                        if (!newSlotsPointer[slot] && *(int *)((char *)curCharacters + recordNumber * 132 + slot * 4 + 96) != -1) {
                            ClearNewMateria();
                            AddNewMateria(*(int *)((char *)curCharacters + recordNumber * 132 + slot * 4 + 96));
                            ClearNewMateria();
                            *(int *)((char *)curCharacters + recordNumber * 132 + slot * 4 + 96) = -1;
                        }
                    }
                    AddItem(removed | 0x200);
                    break;
                case 2:
                    removed = curCharacters[recordNumber].accessory;
                    curCharacters[recordNumber].accessory = item;
                    if (removed != 255) {
                        removed += 288;
                        AddItem(removed | 0x200);
                    }
                    item += 288;
                }
                TakeItem(item | 0x200);
                ComputeMemberStats(equipMember);
                UpdateCharacterStats(equipMember);
                UpdatePartyWideBonuses();
            } else {
                if (IsMenuButtonRepeated(64)) {
                    equipMenuState = 0;
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the materia slots of a weapon or armour in a row, on the 640 by 480
 *      screen.
 * HOW: There are eight places. 0 is no slot; a number above 4 is a slot in which materia grows,
 *      1 to 4 one in which it does not. 3 and 7 are the right half of a pair, so the link to
 *      the slot before is drawn there. A frame goes around the row.
 * Entry: x, y, the eight slot kinds.
 * Exit: nothing. */
/* @implements 0x006FD7CF ff7 DrawEquipmentSlots */
void DrawEquipmentSlots(int x, int y, u8 *slots)
{
    int slot;
    s16 frameCorner[2];
    s16 frameSize[2];

    for (slot = 0; slot < 8; slot++) {
        if (slots[slot]) {
            if (slots[slot] > 4) {
                DrawMenuSprite(x + slot * 28, y, 128, 48, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            } else {
                DrawMenuSprite(x + slot * 28, y, 112, 32, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            }
        }
    }
    for (slot = 0; slot < 8; slot++) {
        if (slots[slot] && (slots[slot] == 3 || slots[slot] == 7)) {
            DrawMenuSprite(x + slot * 28 + (-12), y, 112, 48, 16, 16, 1, 0, 0, 0x3e4ccccd);
        }
    }
    frameCorner[0] = x - 3;
    frameCorner[1] = y;
    frameSize[0] = 226;
    frameSize[1] = 24;
    DrawRectFrame((PsxShortVector *)frameCorner, 0.201f);
}

/* WHAT IT DOES: Draws the materia slots of a weapon or armour in a row, on the 320 by 240
 *      screen.
 * HOW: There are eight places. 0 is no slot; a number above 4 is a slot in which materia grows,
 *      1 to 4 one in which it does not. 3 and 7 are the right half of a pair, so the link to
 *      the slot before is drawn there. A frame goes around the row.
 * Entry: x, y, the eight slot kinds.
 * Exit: nothing. */
/* @implements 0x006FD910 ff7 DrawEquipmentSlotsLow */
void DrawEquipmentSlotsLow(int x, int y, u8 *slots)
{
    int slot;
    s16 frameCorner[2];
    s16 frameSize[2];

    for (slot = 0; slot < 8; slot++) {
        if (slots[slot]) {
            if (slots[slot] > 4) {
                DrawMenuSpriteLow(x + slot * 14, y, 128, 48, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            } else {
                DrawMenuSpriteLow(x + slot * 14, y, 112, 32, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            }
        }
    }
    for (slot = 0; slot < 8; slot++) {
        if (slots[slot] && (slots[slot] == 3 || slots[slot] == 7)) {
            DrawMenuSpriteLow(x + slot * 14 + (-7), y, 112, 48, 16, 16, 1, 0, 0, 0x3e4ccccd);
        }
    }
    frameCorner[0] = x - 2;
    frameCorner[1] = y;
    frameSize[0] = 113;
    frameSize[1] = 12;
    DrawRectFrameLow((PsxShortVector *)frameCorner, 0.201f);
}

/* WHAT IT DOES: Draws the seven values that weapon and armour give, now and with the piece
 *      under the cursor, on the 640 by 480 screen.
 * HOW: The rows are attack, attack percent, defence, defence percent, magic attack, magic
 *      defence and magic defence percent. Magic attack is always 0. The second column is drawn
 *      only while the list is open: yellow when the value rises, red when it falls, white when
 *      it stays.
 * Entry: x and y of the first row.
 * Exit: nothing. */
/* @implements 0x006FDA51 ff7 DrawEquipmentStats */
void DrawEquipmentStats(int x, int y)
{
    int who;
    int magicAttackNow;
    int ownAccuracyThen;
    int chosenWord;
    int oldMagicEvade;
    int oldMagicDefense;
    int oneDefenseThen;
    int magicAttackThen;
    int magicEvadeThen;
    int row;
    int evadeThenUsed;
    int newMagicDefense;
    int oldAttack;
    int curEvadeNow;
    int newAttack;
    int defenseNow;
    int accuracyNowValue;
    int colourHere;

    who = partyMembers[equipMember];
    for (row = 0; row < 7; row++) {
        DrawMenuText(x, y + row * 26 + (-6), (char *)((row + 10) * 12 + (int)equipTexts), 5, 0x3e4ccccd);
    }
    for (row = 0; row < 7; row++) {
        DrawMenuSign(x + 194, y + row * 26, 218, 5, 0x3e4ccccd);
    }
    oldAttack = weaponTable[characterRecords[characterRecordNumbers[who]].weapon].attack;
    newAttack = oldAttack;
    accuracyNowValue = weaponTable[characterRecords[characterRecordNumbers[who]].weapon].accuracy;
    ownAccuracyThen = accuracyNowValue;
    defenseNow = armorTable[characterRecords[characterRecordNumbers[who]].armor].defense;
    oneDefenseThen = defenseNow;
    curEvadeNow = armorTable[characterRecords[characterRecordNumbers[who]].armor].evade;
    evadeThenUsed = curEvadeNow;
    oldMagicDefense = armorTable[characterRecords[characterRecordNumbers[who]].armor].magicDefense;
    newMagicDefense = oldMagicDefense;
    oldMagicEvade = armorTable[characterRecords[characterRecordNumbers[who]].armor].magicEvade;
    magicEvadeThen = oldMagicEvade;
    magicAttackThen = 0;
    magicAttackNow = magicAttackThen;
    DrawNumber(x + 147, y, oldAttack, 3, 7, 0x3e4ccccd);
    DrawNumber(x + 147, y + 26, accuracyNowValue, 3, 7, 0x3e4ccccd);
    DrawNumber(x + 147, y + 52, defenseNow, 3, 7, 0x3e4ccccd);
    DrawNumber(x + 147, y + 78, curEvadeNow, 3, 7, 0x3e4ccccd);
    DrawNumber(x + 147, y + 104, magicAttackNow, 3, 7, 0x3e4ccccd);
    DrawNumber(x + 147, y + 130, oldMagicDefense, 3, 7, 0x3e4ccccd);
    DrawNumber(x + 147, y + 156, oldMagicEvade, 3, 7, 0x3e4ccccd);
    if (equipMenuState) {
        if (equipKindRow != 2) {
            switch (equipKindRow) {
            case 0:
                chosenWord = *(u8 *)((char *)equipChoices + equipListRow + equipListFirstRow);
                newAttack = weaponTable[chosenWord].attack;
                ownAccuracyThen = weaponTable[chosenWord].accuracy;
                break;
            case 1:
                chosenWord = *(u8 *)((char *)equipChoices + equipListRow + equipListFirstRow);
                oneDefenseThen = armorTable[chosenWord].defense;
                evadeThenUsed = armorTable[chosenWord].evade;
                newMagicDefense = armorTable[chosenWord].magicDefense;
                magicEvadeThen = armorTable[chosenWord].magicEvade;
            }
        }
        if (newAttack > oldAttack) {
            colourHere = 6;
        } else if (newAttack < oldAttack) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumber(x + 217, y, newAttack, 3, colourHere, 0x3e4ccccd);
        if (ownAccuracyThen > accuracyNowValue) {
            colourHere = 6;
        } else if (ownAccuracyThen < accuracyNowValue) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumber(x + 217, y + 26, ownAccuracyThen, 3, colourHere, 0x3e4ccccd);
        if (oneDefenseThen > defenseNow) {
            colourHere = 6;
        } else if (oneDefenseThen < defenseNow) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumber(x + 217, y + 52, oneDefenseThen, 3, colourHere, 0x3e4ccccd);
        if (evadeThenUsed > curEvadeNow) {
            colourHere = 6;
        } else if (evadeThenUsed < curEvadeNow) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumber(x + 217, y + 78, evadeThenUsed, 3, colourHere, 0x3e4ccccd);
        if (magicAttackThen > magicAttackNow) {
            colourHere = 6;
        } else if (magicAttackThen < magicAttackNow) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumber(x + 217, y + 104, magicAttackThen, 3, colourHere, 0x3e4ccccd);
        if (newMagicDefense > oldMagicDefense) {
            colourHere = 6;
        } else if (newMagicDefense < oldMagicDefense) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumber(x + 217, y + 130, newMagicDefense, 3, colourHere, 0x3e4ccccd);
        if (magicEvadeThen > oldMagicEvade) {
            colourHere = 6;
        } else if (magicEvadeThen < oldMagicEvade) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumber(x + 217, y + 156, magicEvadeThen, 3, colourHere, 0x3e4ccccd);
    }
}

/* WHAT IT DOES: Draws the seven values that weapon and armour give, now and with the piece
 *      under the cursor, on the 320 by 240 screen.
 * HOW: The rows are attack, attack percent, defence, defence percent, magic attack, magic
 *      defence and magic defence percent. Magic attack is always 0. The second column is drawn
 *      only while the list is open: yellow when the value rises, red when it falls, white when
 *      it stays.
 * Entry: x and y of the first row.
 * Exit: nothing. */
/* @implements 0x006FE018 ff7 DrawEquipmentStatsLow */
void DrawEquipmentStatsLow(int x, int y)
{
    int who;
    int magicAttackNow;
    int ownAccuracyThen;
    int chosenWord;
    int oldMagicEvade;
    int oldMagicDefense;
    int oneDefenseThen;
    int magicAttackThen;
    int magicEvadeThen;
    int row;
    int evadeThenUsed;
    int newMagicDefense;
    int oldAttack;
    int curEvadeNow;
    int newAttack;
    int defenseNow;
    int accuracyNowValue;
    int colourHere;

    who = partyMembers[equipMember];
    for (row = 0; row < 7; row++) {
        DrawMenuTextLow(x, y + row * 13 + (-3), (char *)((row + 10) * 12 + (int)equipTexts), 5, 0x3e4ccccd);
    }
    for (row = 0; row < 7; row++) {
        DrawMenuSignLow(x + 98, y + row * 13, 218, 5, 0x3e4ccccd);
    }
    oldAttack = weaponTable[characterRecords[characterRecordNumbers[who]].weapon].attack;
    newAttack = oldAttack;
    accuracyNowValue = weaponTable[characterRecords[characterRecordNumbers[who]].weapon].accuracy;
    ownAccuracyThen = accuracyNowValue;
    defenseNow = armorTable[characterRecords[characterRecordNumbers[who]].armor].defense;
    oneDefenseThen = defenseNow;
    curEvadeNow = armorTable[characterRecords[characterRecordNumbers[who]].armor].evade;
    evadeThenUsed = curEvadeNow;
    oldMagicDefense = armorTable[characterRecords[characterRecordNumbers[who]].armor].magicDefense;
    newMagicDefense = oldMagicDefense;
    oldMagicEvade = armorTable[characterRecords[characterRecordNumbers[who]].armor].magicEvade;
    magicEvadeThen = oldMagicEvade;
    magicAttackThen = 0;
    magicAttackNow = magicAttackThen;
    DrawNumberLow(x + 74, y, oldAttack, 3, 7, 0x3e4ccccd);
    DrawNumberLow(x + 74, y + 13, accuracyNowValue, 3, 7, 0x3e4ccccd);
    DrawNumberLow(x + 74, y + 26, defenseNow, 3, 7, 0x3e4ccccd);
    DrawNumberLow(x + 74, y + 39, curEvadeNow, 3, 7, 0x3e4ccccd);
    DrawNumberLow(x + 74, y + 52, magicAttackNow, 3, 7, 0x3e4ccccd);
    DrawNumberLow(x + 74, y + 65, oldMagicDefense, 3, 7, 0x3e4ccccd);
    DrawNumberLow(x + 74, y + 78, oldMagicEvade, 3, 7, 0x3e4ccccd);
    if (equipMenuState) {
        if (equipKindRow != 2) {
            switch (equipKindRow) {
            case 0:
                chosenWord = *(u8 *)((char *)equipChoices + equipListRow + equipListFirstRow);
                newAttack = weaponTable[chosenWord].attack;
                ownAccuracyThen = weaponTable[chosenWord].accuracy;
                break;
            case 1:
                chosenWord = *(u8 *)((char *)equipChoices + equipListRow + equipListFirstRow);
                oneDefenseThen = armorTable[chosenWord].defense;
                evadeThenUsed = armorTable[chosenWord].evade;
                newMagicDefense = armorTable[chosenWord].magicDefense;
                magicEvadeThen = armorTable[chosenWord].magicEvade;
            }
        }
        if (newAttack > oldAttack) {
            colourHere = 6;
        } else if (newAttack < oldAttack) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumberLow(x + 109, y, newAttack, 3, colourHere, 0x3e4ccccd);
        if (ownAccuracyThen > accuracyNowValue) {
            colourHere = 6;
        } else if (ownAccuracyThen < accuracyNowValue) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumberLow(x + 109, y + 13, ownAccuracyThen, 3, colourHere, 0x3e4ccccd);
        if (oneDefenseThen > defenseNow) {
            colourHere = 6;
        } else if (oneDefenseThen < defenseNow) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumberLow(x + 109, y + 26, oneDefenseThen, 3, colourHere, 0x3e4ccccd);
        if (evadeThenUsed > curEvadeNow) {
            colourHere = 6;
        } else if (evadeThenUsed < curEvadeNow) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumberLow(x + 109, y + 39, evadeThenUsed, 3, colourHere, 0x3e4ccccd);
        if (magicAttackThen > magicAttackNow) {
            colourHere = 6;
        } else if (magicAttackThen < magicAttackNow) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumberLow(x + 109, y + 52, magicAttackThen, 3, colourHere, 0x3e4ccccd);
        if (newMagicDefense > oldMagicDefense) {
            colourHere = 6;
        } else if (newMagicDefense < oldMagicDefense) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumberLow(x + 109, y + 65, newMagicDefense, 3, colourHere, 0x3e4ccccd);
        if (magicEvadeThen > oldMagicEvade) {
            colourHere = 6;
        } else if (magicEvadeThen < oldMagicEvade) {
            colourHere = 2;
        } else {
            colourHere = 7;
        }
        DrawNumberLow(x + 109, y + 78, magicEvadeThen, 3, colourHere, 0x3e4ccccd);
    }
}

/* WHAT IT DOES: Collects the weapons, armour or accessories of the stock that the shown member
 *      can put on.
 * HOW: Goes through the 320 places of the stock. Items 128 to 255 are weapons, 256 to 287
 *      armour, 288 to 351 accessories; each has one bit for every character who can use it. The
 *      rest of the 48 places is filled with 255.
 * Entry: 0 weapons, 1 armour, 2 accessories.
 * Exit: nothing; equipChoices and equipChoiceCount are set. */
/* @implements 0x006FE5AD ff7 ListFittingEquipment */
void ListFittingEquipment(int kind)
{
    int itemNumber;
    int place;
    int count;

    switch (kind) {
    case 0:
        place = 0;
        for (count = place; place < 320; place++) {
            if (itemStock[place] == 0xffff) {
                continue;
            }
            itemNumber = itemStock[place] & 0x1ff;
            if (itemNumber >= 128 && itemNumber < 256) {
                itemNumber -= 128;
                if (weaponTable[itemNumber].wielders & 1 << partyMembers[equipMember]) {
                    equipChoices[count] = itemNumber;
                    count++;
                }
            }
        }
        break;
    case 1:
        place = 0;
        for (count = place; place < 320; place++) {
            if (itemStock[place] == 0xffff) {
                continue;
            }
            itemNumber = itemStock[place] & 0x1ff;
            if (itemNumber >= 256 && itemNumber < 288) {
                itemNumber -= 256;
                if (armorTable[itemNumber].wearers & 1 << partyMembers[equipMember]) {
                    equipChoices[count] = itemNumber;
                    count++;
                }
            }
        }
        break;
    case 2:
        place = 0;
        for (count = place; place < 320; place++) {
            if (itemStock[place] == 0xffff) {
                continue;
            }
            itemNumber = itemStock[place] & 0x1ff;
            if (itemNumber >= 288 && itemNumber < 352) {
                itemNumber -= 288;
                if (accessoryUseRules[itemNumber].wearers & 1 << partyMembers[equipMember]) {
                    equipChoices[count] = itemNumber;
                    count++;
                }
            }
        }
    }
    for (equipChoiceCount = count; count < 48; count++) {
        equipChoices[count] = 255;
    }
}
