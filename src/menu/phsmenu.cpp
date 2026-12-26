#include "game.h"

/* WHAT IT DOES: Draws weapon, armour and accessory of the character whose details are shown, on
 *      the 640 by 480 screen.
 * HOW: Names in one column with short labels before them, and a row of materia slots under the
 *      weapon and the armour. No name for an empty accessory.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006F6250 ff7 DrawPhsEquipment */
void DrawPhsEquipment(int x, int y)
{
    int curCharacter;
    SavedCharacter *records;

    curCharacter = phsShownCharacter;
    records = (SavedCharacter *)&characterRecords[0].character;
    DrawMenuText(x + 93, y, (char *)GetItemName(records[curCharacter].weapon + 128), 7, 0x3dced917);
    DrawMenuText(x + 93, y + 67, (char *)GetItemName(records[curCharacter].armor + 256), 7, 0x3dced917);
    if (records[curCharacter].accessory != 255) {
        DrawMenuText(x + 93, y + 137, (char *)GetItemName(records[curCharacter].accessory + 288), 7, 0x3dced917);
    }
    DrawMenuText(x + 27, y, phsWeaponLabel, 5, 0x3dced917);
    DrawMenuText(x + 27, y + 67, phsArmourLabel, 5, 0x3dced917);
    DrawMenuText(x + 27, y + 137, phsAccessoryLabel, 5, 0x3dced917);
    DrawPhsMateriaSlots(x + 77, y + 34, (u8 *)(records[curCharacter].weapon * 44 + (int)&weaponTable[0].materiaSlots), (int *)((int)records + curCharacter * 132 + 64));
    DrawPhsMateriaSlots(x + 77, y + 103, (u8 *)(records[curCharacter].armor * 36 + (int)&armorTable[0].materiaSlots), (int *)((int)records + curCharacter * 132 + 96));
}

/* WHAT IT DOES: Draws the eight materia slots of a weapon or a piece of armour with the pieces
 *      in them, on the 640 by 480 screen.
 * HOW: Numbers above 4 and those up to 4 have different pictures of the slot; 0 is no slot. 3
 *      and 7 are the right halves of a pair and get the link to the slot before them. A piece
 *      is drawn in the colour of its kind. A frame goes around the row.
 * Entry: x, y, the slots, the pieces.
 * Exit: nothing. */
/* @implements 0x006F642A ff7 DrawPhsMateriaSlots */
void DrawPhsMateriaSlots(int x, int y, u8 *slots, int *pieces)
{
    int slot;
    s16 frameCorner[2];
    s16 frameSize[2];
    int ballColour;

    for (slot = 0; slot < 8; slot++) {
        if (slots[slot]) {
            if ((pieces[slot] & 0xff) != 255) {
                ballColour = GetMateriaColour(pieces[slot] & 0xff);
                DrawMenuSprite(x + slot * 28, y, 128, 32, 16, 16, ballColour, 1, 0, 0x3dcccccd);
            }
            if (slots[slot] > 4) {
                DrawMenuSprite(x + slot * 28, y, 128, 48, 16, 16, 1, 0, 0, 0x3dced917);
            } else {
                DrawMenuSprite(x + slot * 28, y, 112, 32, 16, 16, 1, 0, 0, 0x3dced917);
            }
        }
    }
    for (slot = 0; slot < 8; slot++) {
        if (slots[slot] && (slots[slot] == 3 || slots[slot] == 7)) {
            DrawMenuSprite(x + slot * 28 + (-12), y, 112, 48, 16, 16, 1, 0, 0, 0x3dcd013b);
        }
    }
    frameCorner[0] = x - 3;
    frameCorner[1] = y;
    frameSize[0] = 226;
    frameSize[1] = 24;
    DrawRectFrame((PsxShortVector *)frameCorner, 0.101f);
}

/* WHAT IT DOES: Draws weapon, armour and accessory of the character whose details are shown, on
 *      the 320 by 240 screen.
 * HOW: Names in one column with short labels before them, and a row of materia slots under the
 *      weapon and the armour. No name for an empty accessory.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006F65D5 ff7 DrawPhsEquipmentLow */
void DrawPhsEquipmentLow(int x, int y)
{
    int curCharacter;
    SavedCharacter *records;

    curCharacter = phsShownCharacter;
    records = (SavedCharacter *)&characterRecords[0].character;
    DrawMenuTextLow(x + 47, y, (char *)GetItemName(records[curCharacter].weapon + 128), 7, 0x3dced917);
    DrawMenuTextLow(x + 47, y + 34, (char *)GetItemName(records[curCharacter].armor + 256), 7, 0x3dced917);
    if (records[curCharacter].accessory != 255) {
        DrawMenuTextLow(x + 47, y + 69, (char *)GetItemName(records[curCharacter].accessory + 288), 7, 0x3dced917);
    }
    DrawMenuTextLow(x + 14, y, phsWeaponLabel, 5, 0x3dced917);
    DrawMenuTextLow(x + 14, y + 34, phsArmourLabel, 5, 0x3dced917);
    DrawMenuTextLow(x + 14, y + 69, phsAccessoryLabel, 5, 0x3dced917);
    DrawPhsMateriaSlotsLow(x + 39, y + 17, (u8 *)(records[curCharacter].weapon * 44 + (int)&weaponTable[0].materiaSlots), (int *)((int)records + curCharacter * 132 + 64));
    DrawPhsMateriaSlotsLow(x + 39, y + 52, (u8 *)(records[curCharacter].armor * 36 + (int)&armorTable[0].materiaSlots), (int *)((int)records + curCharacter * 132 + 96));
}

/* WHAT IT DOES: Draws the eight materia slots of a weapon or a piece of armour with the pieces
 *      in them, on the 320 by 240 screen.
 * HOW: Numbers above 4 and those up to 4 have different pictures of the slot; 0 is no slot. 3
 *      and 7 are the right halves of a pair and get the link to the slot before them. A piece
 *      is drawn in the colour of its kind. A frame goes around the row.
 * Entry: x, y, the slots, the pieces.
 * Exit: nothing. */
/* @implements 0x006F67A9 ff7 DrawPhsMateriaSlotsLow */
void DrawPhsMateriaSlotsLow(int x, int y, u8 *slots, int *pieces)
{
    int slot;
    s16 frameCorner[2];
    s16 frameSize[2];
    int ballColour;

    for (slot = 0; slot < 8; slot++) {
        if (slots[slot]) {
            if ((pieces[slot] & 0xff) != 255) {
                ballColour = GetMateriaColour(pieces[slot] & 0xff);
                DrawMenuSpriteLow(x + slot * 14, y, 128, 32, 16, 16, ballColour, 1, 0, 0x3dcccccd);
            }
            if (slots[slot] > 4) {
                DrawMenuSpriteLow(x + slot * 14, y, 128, 48, 16, 16, 1, 0, 0, 0x3dced917);
            } else {
                DrawMenuSpriteLow(x + slot * 14, y, 112, 32, 16, 16, 1, 0, 0, 0x3dced917);
            }
        }
    }
    for (slot = 0; slot < 8; slot++) {
        if (slots[slot] && (slots[slot] == 3 || slots[slot] == 7)) {
            DrawMenuSpriteLow(x + slot * 14 + (-7), y, 112, 48, 16, 16, 1, 0, 0, 0x3dcd013b);
        }
    }
    frameCorner[0] = x - 2;
    frameCorner[1] = y;
    frameSize[0] = 113;
    frameSize[1] = 12;
    DrawRectFrameLow((PsxShortVector *)frameCorner, 0.101f);
}

/* WHAT IT DOES: Picks the first of two characters who are to change places.
 * HOW: Notes the area, the place and the character. A character that may not be moved is
 *      refused with a sound.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F6954 ff7 PickPhsFirst */
void PickPhsFirst(void)
{
    phsPickedArea = phsArea;
    switch (phsArea) {
    case 0:
        if (lockedCharacters & 1 << partyMembers[phsMemberRow]) {
            PlaySoundEffect(3);
            return;
        }
        phsPickedCharacter = partyMembers[phsMemberRow];
        phsPickedPlace = (u8 *)(phsMemberRow + (int)&partyMembers[0]);
        phsPickedRow = phsMemberRow;
        break;
    case 1:
        if (lockedCharacters & 1 << *(u8 *)((char *)phsReserve + phsReserveColumn + phsReserveRow * 3)) {
            PlaySoundEffect(3);
            return;
        }
        phsPickedCharacter = *(u8 *)((char *)phsReserve + phsReserveColumn + phsReserveRow * 3);
        phsPickedPlace = (u8 *)((int)&phsReserve[0].firstCharacter + phsReserveColumn + phsReserveRow * 3);
        phsPickedColumn = phsReserveColumn;
        phsPickedRow = phsReserveRow;
    }
    phsPickMade = 1;
    phsMemberBefore = phsMemberRow;
}

/* WHAT IT DOES: Picks the second character and lets the two change places.
 * HOW: A character that may not be moved is refused with a sound. The same character twice
 *      opens the details. Then the two places are exchanged and the values of the party are
 *      worked out again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F6A83 ff7 PickPhsSecond */
void PickPhsSecond(void)
{
    int member;
    u8 characterKept;

    switch (phsArea) {
    case 0:
        if (lockedCharacters & 1 << partyMembers[phsMemberRow]) {
            PlaySoundEffect(3);
            return;
        }
        phsSecondCharacter = partyMembers[phsMemberRow];
        phsSecondPlace = (u8 *)(phsMemberRow + (int)&partyMembers[0]);
        break;
    case 1:
        if (lockedCharacters & 1 << *(u8 *)((char *)phsReserve + phsReserveColumn + phsReserveRow * 3)) {
            PlaySoundEffect(3);
            return;
        }
        phsSecondCharacter = *(u8 *)((char *)phsReserve + phsReserveColumn + phsReserveRow * 3);
        phsSecondPlace = (u8 *)((int)&phsReserve[0].firstCharacter + phsReserveColumn + phsReserveRow * 3);
    }
    phsPickMade = 0;
    if (*phsPickedPlace == *phsSecondPlace && *phsSecondPlace != 255) {
        phsAreaBefore = phsArea;
        phsArea = 2;
        phsShownCharacter = *phsSecondPlace;
    }
    characterKept = *phsPickedPlace;
    *phsPickedPlace = *phsSecondPlace;
    *phsSecondPlace = characterKept;
    for (member = 0; member < 3; member++) {
        if (partyMembers[member] != 255) {
            ComputeMemberStats(member);
            UpdateCharacterStats(member);
        }
    }
}

/* WHAT IT DOES: Handles the button that confirms on the party screen.
 * HOW: Goes to the first or the second pick.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F6C35 ff7 PickPhsCharacter */
void PickPhsCharacter(void)
{
    switch (phsPickMade) {
    case 0:
        PickPhsFirst();
        break;
    case 1:
        PickPhsSecond();
    }
}

/* WHAT IT DOES: Sets the start values of the screen that changes the party.
 * HOW: Puts each of the nine characters in the first party place for a moment to work out their
 *      values. Loads the portraits of all characters and collects those who were met and are
 *      not in the party.
 * Entry: 1 when the field opened the screen, 0 for the main menu.
 * Exit: nothing. */
/* @implements 0x006F6C5F ff7 OpenPhsScreen */
void OpenPhsScreen(int fromField)
{
    u8 memberKept;
    int i;
    int reserveCount;

    memberKept = partyMembers[0];
    for (i = 0; i < 9; i++) {
        partyMembers[0] = i;
        ComputeMemberStats(0);
        UpdateCharacterStats(0);
    }
    partyMembers[0] = memberKept;
    ComputeMemberStats(0);
    UpdateCharacterStats(0);
    phsFromField = fromField;
    phsPickMade = 0;
    if (isLowResolution != 1) {
        phsWindows = (MenuRects *)phsWindowSet;
    } else {
        phsWindows = (MenuRects *)phsWindowSetLow;
    }
    if (phsFromField) {
        LoadCharacterPortraits(0);
    } else {
        LoadCharacterPortraits(2);
    }
    phsArea = 0;
    for (i = 0; i < 9; i++) {
        *(u8 *)((char *)phsReserve + i) = 255;
    }
    i = 0;
    for (reserveCount = i; i < 9; i++) {
        if (partyMembers[0] != i && (secondPartyMember != i && (thirdPartyMember != i && availableCharacters & 1 << i))) {
            *(u8 *)((char *)phsReserve + reserveCount) = i;
            reserveCount++;
        }
    }
    phsReserveRow = 0;
    phsReserveColumn = phsReserveRow;
    phsMemberBefore = phsReserveColumn;
    phsMemberRow = phsMemberBefore;
}

/* WHAT IT DOES: Tells whether the party has the right number of members, so that the screen may
 *      be left.
 * HOW: The field asks for a number; from the main menu it is always three.
 * Entry: none.
 * Exit: 1 when it is right, else 0. */
/* @implements 0x006F6DE2 ff7 IsPhsPartyComplete */
int IsPhsPartyComplete(void)
{
    int member;
    int count;

    member = 0;
    for (count = member; member < 3; member++) {
        if (partyMembers[member] != 255) {
            count++;
        }
    }
    if (phsFromField) {
        if (count != phsPartySize) {
            return 0;
        }
    } else if (count != 3) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Runs the screen that changes the party for one frame: input and picture.
 * HOW: Three areas: the party, the nine places for the others, and the details of a character.
 *      The party wraps around, the others stop at the edge. Confirming picks, cancelling undoes
 *      a pick, closes the details or leaves; the start button leaves too when the field opened
 *      the screen. Leaving is refused while the number of members is wrong. For the field the
 *      screen fades itself, else the change of the main menu is used. Everything is drawn for
 *      the 640 by 480 or the 320 by 240 screen; the portraits are left out while the screen
 *      goes back to the main menu.
 * Entry: frame counter, for the blinking.
 * Exit: nothing. */
/* @implements 0x006F6E50 ff7 StepPhsScreen */
void StepPhsScreen(int frame)
{
    int curCharacter;
    int columnBefore;
    int isUndone;
    int theRow;
    int column;
    int window;

    isUndone = 0;
    if (phsFromField) {
        if (!phsScreenState) {
            if (!StepScreenFade(-15)) {
                phsScreenState = 1;
            }
        } else {
            if (phsScreenState == 2 && StepScreenFade(15) == 255) {
                phsScreenState = -1;
                separateScreenOpen = 0;
            }
        }
    }
    if ((phsFromField && phsScreenState == 1) || (!GetMenuTransition() && !phsFromField)) {
        columnBefore = phsArea ? phsReserveColumn : 0;
        if (IsMenuInputRepeated(0x1000, 1)) {
            switch (phsArea) {
            case 0:
                PlaySoundEffect(1);
                phsMemberRow--;
                if (phsMemberRow < 0) {
                    phsMemberRow = 2;
                }
                break;
            case 1:
                if (phsReserveRow > 0) {
                    PlaySoundEffect(1);
                    phsReserveRow--;
                } else {
                    phsReserveRow = 0;
                }
            }
        } else {
            if (IsMenuInputRepeated(0x4000, 2)) {
                switch (phsArea) {
                case 0:
                    PlaySoundEffect(1);
                    phsMemberRow++;
                    phsMemberRow %= 3;
                    break;
                case 1:
                    if (phsReserveRow < 2) {
                        PlaySoundEffect(1);
                        phsReserveRow++;
                    } else {
                        phsReserveRow = 2;
                    }
                }
            } else {
                if (IsMenuInputActive(0x8000, 8, phsReserveColumn)) {
                    switch (phsArea) {
                    case 1:
                        if (!columnBefore) {
                            phsArea = 0;
                        } else if (phsReserveColumn > 0) {
                            PlaySoundEffect(1);
                            phsReserveColumn--;
                        } else {
                            phsReserveColumn = 0;
                        }
                    }
                } else {
                    if (IsMenuInputRepeated(0x2000, 4)) {
                        switch (phsArea) {
                        case 0:
                            phsArea = 1;
                            break;
                        case 1:
                            if (phsReserveColumn < 2) {
                                PlaySoundEffect(1);
                                phsReserveColumn++;
                            } else {
                                phsReserveColumn = 2;
                            }
                        }
                    }
                }
            }
        }
        if (AreButtonsPressed(32)) {
            switch (phsArea) {
            case 0:
            case 1:
                PlaySoundEffect(1);
                PickPhsCharacter();
                break;
            case 2:
                PlaySoundEffect(4);
                phsArea = phsAreaBefore;
                isUndone = 1;
                phsMemberBefore = phsMemberRow;
            }
        } else {
            if (AreButtonsPressed(64)) {
                switch (phsArea) {
                case 0:
                    if (phsPickMade) {
                        PlaySoundEffect(4);
                        phsPickMade = 0;
                        isUndone = 1;
                    }
                    break;
                case 1:
                    if (phsPickMade) {
                        phsPickMade = 0;
                        isUndone = 1;
                    }
                    break;
                case 2:
                    PlaySoundEffect(4);
                    phsArea = phsAreaBefore;
                    isUndone = 1;
                }
            }
        }
        if (phsFromField) {
            if ((AreButtonsPressed(0x800) || (AreButtonsPressed(64) && !phsPickMade)) && !isUndone) {
                if (!IsPhsPartyComplete()) {
                    PlaySoundEffect(3);
                } else {
                    PlaySoundEffect(1);
                    phsScreenState = 2;
                    SetMenuFrameSkip(0);
                }
            }
        } else {
            if (AreButtonsPressed(64) && (!phsPickMade && !isUndone)) {
                if (!IsPhsPartyComplete()) {
                    PlaySoundEffect(3);
                } else {
                    ReloadPartyPortraits();
                    partyLimitsStale = 1;
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                    PlaySoundEffect(4);
                }
            }
        }
    }
    if (isLowResolution != 1) {
        if (phsFromField) {
            DrawMenuText(508, 14, phsTexts, 7, 0);
            DrawMenuWindow((MenuRects *)phsTitleWindow, 0.1f);
            if (frame & 0x80) {
                DrawMenuText(26, 13, (char *)((phsPartySize + 1) * 38 + (int)phsTexts), 7, 0x3dcccccd);
            } else if (phsSplitNumber) {
                if (phsSplitNumber < 6) {
                    DrawMenuText(26, 13, "3PLIT", 7, 0x3dcccccd);
                } else {
                    DrawMenuText(26, 13, "3PLIT", 7, 0x3dcccccd);
                }
            } else {
                DrawMenuText(26, 13, "3ELECT", 7, 0x3dcccccd);
            }
        } else {
            DrawMenuTitle(menuTitleNumber);
            DrawMenuText(27, 13, "0LEASE", 7, 0x3dcccccd);
        }
        if (phsPickMade) {
            switch (phsPickedArea) {
            case 0:
                if (frame & 2) {
                    DrawMenuHand(-5, phsWindows->window1Y + phsPickedRow * 137 + 62, 0x3dcccccd);
                }
                break;
            case 1:
                if (frame & 2) {
                    DrawMenuHand(phsWindows->window3X + phsPickedColumn * 77 + 14, phsWindows->window3Y + phsPickedRow * 99 + 54, 0x3dcccccd);
                }
            }
        }
        switch (phsArea) {
        case 0:
            DrawMenuHand(0, phsWindows->window1Y + phsMemberRow * 137 + 69, 0x3dcf0d84);
            break;
        case 1:
            DrawMenuHand(phsWindows->window3X + phsReserveColumn * 77 + 19, phsWindows->window3Y + phsReserveRow * 99 + 60, 0x3dcd0679);
            curCharacter = *(u8 *)((char *)phsReserve + phsReserveColumn + phsReserveRow * 3);
            if (curCharacter != 255) {
                DrawCharacterSummary(phsWindows->window2X + 131, phsWindows->window2Y + 17, curCharacter, 0x3dced917);
                if (GetMenuTransition() != 5) {
                    DrawCharacterPortrait(phsWindows->window2X + 38, phsWindows->window2Y + 9, 80, 96, curCharacter, 0x3dced917);
                }
            }
            break;
        case 2:
            if (phsAreaBefore == 1) {
                curCharacter = *(u8 *)((char *)phsReserve + phsReserveColumn + phsReserveRow * 3);
                DrawCharacterSummary(phsWindows->window2X + 131, phsWindows->window2Y + 17, curCharacter, 0x3dcccccd);
                if (GetMenuTransition() != 5) {
                    DrawCharacterPortrait(phsWindows->window2X + 38, phsWindows->window2Y + 9, 80, 96, curCharacter, 0x3dced917);
                }
            } else if (frame & 2) {
                DrawMenuHand(0, phsWindows->window1Y + phsMemberBefore * 137 + 69, 0x3dcccccd);
            }
            DrawPhsEquipment(320, 309);
            DrawPhsExperience(frame);
        }
        if (phsArea != 2) {
            for (theRow = 0; theRow < 3; theRow++) {
                for (column = 0; column < 3; column++) {
                    curCharacter = *(u8 *)((char *)phsReserve + column + theRow * 3);
                    if (curCharacter != 255 && GetMenuTransition() != 5) {
                        DrawCharacterPortrait(phsWindows->window3X + column * 77 + 45, phsWindows->window3Y + theRow * 99 + 13, 67, 80, curCharacter, 0x3dced917);
                    }
                }
            }
        }
        for (window = 0; window < 3; window++) {
            if (partyMembers[window] != 255) {
                curCharacter = characterRecordNumbers[partyMembers[window]];
                DrawMemberSummary(134, phsWindows->window1Y + window * 137 + 26, window, 0x3dcccccd);
                if (GetMenuTransition() != 5) {
                    DrawCharacterPortrait(32, phsWindows->window1Y + window * 137 + 17, 80, 96, curCharacter, 0x3de147ae);
                }
            }
        }
        for (window = 0; window < 3; window++) {
            DrawMenuWindow((MenuRects *)((int)phsWindows + window * 8), 0.3f);
        }
        DrawMenuWindow((MenuRects *)((int)phsWindows + 24), 0.4f);
    } else {
        if (phsFromField) {
            DrawMenuTextLow(262, 7, phsTexts, 7, 0);
            DrawMenuWindowLow((MenuRects *)phsTitleWindowLow, 0.1f);
            if (frame & 0x80) {
                DrawMenuTextLow(13, 7, (char *)((phsPartySize + 1) * 38 + (int)phsTexts), 7, 0x3dcccccd);
            } else if (phsSplitNumber) {
                if (phsSplitNumber < 6) {
                    DrawMenuTextLow(13, 7, "3PLIT", 7, 0x3dcccccd);
                } else {
                    DrawMenuTextLow(13, 7, "3PLIT", 7, 0x3dcccccd);
                }
            } else {
                DrawMenuTextLow(13, 7, "3ELECT", 7, 0x3dcccccd);
            }
        } else {
            DrawMenuTitleLow(menuTitleNumber);
            DrawMenuTextLow(13, 7, "0LEASE", 7, 0x3dcccccd);
        }
        if (phsPickMade) {
            switch (phsPickedArea) {
            case 0:
                if (frame & 2) {
                    DrawMenuHandLow(-3, phsWindows->window1Y + phsPickedRow * 69 + 31, 0x3dcccccd);
                }
                break;
            case 1:
                if (frame & 2) {
                    DrawMenuHandLow(phsWindows->window3X + phsPickedColumn * 39 + 7, phsWindows->window3Y + phsPickedRow * 50 + 28, 0x3dcccccd);
                }
            }
        }
        switch (phsArea) {
        case 0:
            DrawMenuHandLow(0, phsWindows->window1Y + phsMemberRow * 69 + 35, 0x3dcf0d84);
            break;
        case 1:
            DrawMenuHandLow(phsWindows->window3X + phsReserveColumn * 39 + 10, phsWindows->window3Y + phsReserveRow * 50 + 31, 0x3dcd0679);
            curCharacter = *(u8 *)((char *)phsReserve + phsReserveColumn + phsReserveRow * 3);
            if (curCharacter != 255) {
                DrawCharacterSummaryLow(phsWindows->window2X + 66, phsWindows->window2Y + 9, curCharacter, 0x3dced917);
                if (GetMenuTransition() != 5) {
                    DrawCharacterPortraitLow(phsWindows->window2X + 19, phsWindows->window2Y + 5, 40, 48, curCharacter, 0x3dced917);
                }
            }
            break;
        case 2:
            if (phsAreaBefore == 1) {
                curCharacter = *(u8 *)((char *)phsReserve + phsReserveColumn + phsReserveRow * 3);
                DrawCharacterSummaryLow(phsWindows->window2X + 66, phsWindows->window2Y + 9, curCharacter, 0x3dcccccd);
                if (GetMenuTransition() != 5) {
                    DrawCharacterPortraitLow(phsWindows->window2X + 19, phsWindows->window2Y + 5, 40, 48, curCharacter, 0x3dced917);
                }
            } else if (frame & 2) {
                DrawMenuHandLow(0, phsWindows->window1Y + phsMemberBefore * 69 + 35, 0x3dcccccd);
            }
            DrawPhsEquipmentLow(160, 155);
            DrawPhsExperienceLow(frame);
        }
        if (phsArea != 2) {
            for (theRow = 0; theRow < 3; theRow++) {
                for (column = 0; column < 3; column++) {
                    curCharacter = *(u8 *)((char *)phsReserve + column + theRow * 3);
                    if (curCharacter != 255 && GetMenuTransition() != 5) {
                        DrawCharacterPortraitLow(phsWindows->window3X + column * 39 + 23, phsWindows->window3Y + theRow * 50 + 7, 34, 40, curCharacter, 0x3dced917);
                    }
                }
            }
        }
        for (window = 0; window < 3; window++) {
            if (partyMembers[window] != 255) {
                curCharacter = characterRecordNumbers[partyMembers[window]];
                DrawMemberSummaryLow(67, phsWindows->window1Y + window * 69 + 13, window, 0x3dcccccd);
                if (GetMenuTransition() != 5) {
                    DrawCharacterPortraitLow(16, phsWindows->window1Y + window * 69 + 9, 40, 48, curCharacter, 0x3de147ae);
                }
            }
        }
        for (window = 0; window < 3; window++) {
            DrawMenuWindowLow((MenuRects *)((int)phsWindows + window * 8), 0.3f);
        }
        DrawMenuWindowLow((MenuRects *)((int)phsWindows + 24), 0.4f);
    }
}

/* WHAT IT DOES: Draws experience, level gauge and what is missing to the next level for the
 *      character whose details are shown, on the 640 by 480 screen.
 * HOW: The two labels end at the same x.
 * Entry: a value that is not used.
 * Exit: nothing. */
/* @implements 0x006F7D0C ff7 DrawPhsExperience */
void DrawPhsExperience(int unusedFrame)
{
    int curCharacter;
    int left;
    int unusedCharacter;
    int top;

    top = 174;
    left = 51;
    curCharacter = phsShownCharacter;
    unusedCharacter = curCharacter;
    DrawShadedBar(425, top + 44, characterRecords[curCharacter].levelProgress * 2, 13, -0x7f7fdfe0, 0x3dcd013b);
    DrawMenuSprite(421, top + 45, 136, 8, 64, 8, 7, 0, 0, 0x3dced917);
    DrawMenuSprite(584, top + 17, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    DrawMenuSprite(584, top + 71, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    DrawNumber(left + 413, top + 17, characterRecords[curCharacter].exp, 10, 7, 0x3dced917);
    DrawNumber(left + 413, top + 71, characterRecords[curCharacter].expToNext, 10, 7, 0x3dced917);
    DrawMenuText(left + 367 - GetTextWidth((char *)GetKernelText(8, 9, 8)), top + 12, (char *)GetKernelText(8, 9, 8), 7, 0x3dced917);
    DrawMenuText(left + 367 - GetTextWidth((char *)GetKernelText(8, 44, 8)), top + 66, (char *)GetKernelText(8, 44, 8), 7, 0x3dced917);
}

/* WHAT IT DOES: Draws experience, level gauge and what is missing to the next level for the
 *      character whose details are shown, on the 320 by 240 screen.
 * HOW: The two labels end at the same x.
 * Entry: a value that is not used.
 * Exit: nothing. */
/* @implements 0x006F7ED9 ff7 DrawPhsExperienceLow */
void DrawPhsExperienceLow(int unusedFrame)
{
    int curCharacter;
    int left;
    int unusedCharacter;
    int top;

    top = 87;
    left = 26;
    curCharacter = phsShownCharacter;
    unusedCharacter = curCharacter;
    DrawShadedBarLow(213, top + 23, characterRecords[curCharacter].levelProgress, 6, -0x7f7fdfe0, 0x3dcd013b);
    DrawMenuSpriteLow(211, top + 23, 136, 8, 64, 8, 7, 0, 0, 0x3dced917);
    DrawMenuSpriteLow(292, top + 9, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    DrawMenuSpriteLow(292, top + 36, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    DrawNumberLow(left + 207, top + 9, characterRecords[curCharacter].exp, 10, 7, 0x3dced917);
    DrawNumberLow(left + 207, top + 36, characterRecords[curCharacter].expToNext, 10, 7, 0x3dced917);
    DrawMenuTextLow(left + 184 - GetTextWidthLow((char *)GetKernelText(8, 9, 8)), top + 6, (char *)GetKernelText(8, 9, 8), 7, 0x3dced917);
    DrawMenuTextLow(left + 184 - GetTextWidthLow((char *)GetKernelText(8, 44, 8)), top + 33, (char *)GetKernelText(8, 44, 8), 7, 0x3dced917);
}

/* WHAT IT DOES: Runs the screen that changes the party for one frame, when the field opened it.
 * HOW: The first call works out how many members are needed: 0 stands for three, 1 to 3 for
 *      themselves, 4 to 7 for three and 8 for two; the numbers from 4 on belong to a party that
 *      splits up. When the screen has faded out, the values and limit breaks of the party are
 *      worked out and the menu is finished.
 * Entry: the kind of party to make.
 * Exit: nothing. */
/* @implements 0x006F80A4 ff7 RunPhsMenu */
void RunPhsMenu(int partyKind)
{
    u8 theCharacter;
    int member;

    if (!phsScreenOpen) {
        menuTitleNumber = 9;
        phsPartySize = partyKind;
        phsSplitNumber = 0;
        if (!partyKind) {
            phsPartySize = 3;
        } else if (partyKind < 4) {
            phsPartySize = partyKind;
        } else {
            phsSplitNumber = partyKind;
            switch (partyKind - 4) {
            case 0:
            case 1:
            case 2:
            case 3:
                phsPartySize = 3;
                break;
            case 4:
                phsPartySize = 2;
            }
        }
        phsScreenState = 0;
        phsFrames = phsScreenState;
        OpenPhsScreen(1);
        phsBlink = 0;
        SetInputRepeat(200, 50);
        separateScreenOpen = 1;
        phsScreenOpen = separateScreenOpen;
    }
    StepPhsScreen(phsFrames);
    if (phsScreenState == -1) {
        separateScreenOpen = 0;
        phsScreenOpen = separateScreenOpen;
    }
    phsBlink ^= 1;
    phsFrames++;
    if (phsScreenOpen != 1 && phsScreenState == -1) {
        for (member = 0; member < 3; member++) {
            theCharacter = partyMembers[member];
            if (theCharacter == 255) {
                continue;
            }
            ComputeMemberStats(member);
            UpdateCharacterStats(member);
        }
        ComputePartyStats();
        UpdatePartyLimits();
        menuIsFinished = 1;
    }
}

/* WHAT IT DOES: Marks the screen that changes the party as not started.
 * HOW: Clears the flag, so that the next frame sets the start values.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F8245 ff7 ResetPhsMenu */
void ResetPhsMenu(void)
{
    phsScreenOpen = 0;
}
