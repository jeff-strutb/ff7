#include "game.h"

/* WHAT IT DOES: Prepares the status screen.
 * HOW: Starts at the first page with the member the menu shows, and chooses the window, the
 *      widths of the command window and its height for the screen size.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F9920 ff7 StartStatusScreen */
void StartStatusScreen(void)
{
    statusPage = 0;
    statusMember = menuMember;
    if (isLowResolution != 1) {
        statusWindow = (MenuRects *)statusWindowRect;
        commandWidthTable = (s16 *)statusCommandWidths;
        commandHeightRect = (CommandHeightRect *)statusCommandRect;
    } else {
        statusWindow = (MenuRects *)statusWindowRectLow;
        commandWidthTable = (s16 *)statusCommandWidthsLow;
        commandHeightRect = (CommandHeightRect *)statusCommandRectLow;
    }
}

/* WHAT IT DOES: Draws portrait, name, level, HP and MP of the member on the status screen, 640
 *      by 480 screen.
 * HOW: Calls the routines all menu screens use.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F9980 ff7 DrawStatusMember */
void DrawStatusMember(void)
{
    DrawMemberSummary(103, 18, statusMember, 0x3dcccccd);
    DrawPartyPortrait(13, 9, statusMember, 0x3dcccccd);
}

/* WHAT IT DOES: Draws portrait, name, level, HP and MP of the member on the status screen, 320
 *      by 240 screen.
 * HOW: Calls the routines all menu screens use.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F99B4 ff7 DrawStatusMemberLow */
void DrawStatusMemberLow(void)
{
    DrawMemberSummaryLow(52, 9, statusMember, 0x3dcccccd);
    DrawPartyPortraitLow(7, 5, statusMember, 0x3dcccccd);
}

/* WHAT IT DOES: Looks through the status changes of an attack or those a member cannot get, and
 *      does nothing with them. Nobody calls it.
 * HOW: Tests the bit of each of the 27 status changes, leaving out number 19. Nothing is drawn.
 * Entry: x and y, which are not used; 0 for the statuses of the attack, 1 for those that are
 *        kept off.
 * Exit: nothing. */
/* @implements 0x006F99E8 ff7 TestMemberStatuses */
void TestMemberStatuses(int x, int y, int kind)
{
    int bit;
    int status;
    int isSet;
    int notUsed;
    GameText *text;

    status = 0;
    for (notUsed = status; status < 27; status++) {
        if (status == 19) {
            continue;
        }
        bit = status;
        text = GetKernelText(8, 11, 8);
        switch (kind) {
        case 0:
            isSet = memberStats[statusMember].attackStatuses & 1 << bit;
            break;
        case 1:
            isSet = memberStats[statusMember].resistedStatuses & 1 << bit;
        }
    }
}

/* WHAT IT DOES: Draws one letter for each element, white when the member has it and grey when
 *      not. Nobody calls it.
 * HOW: Goes through nine elements; from the seventh on they stand a line lower. Works for both
 *      screen sizes.
 * Entry: x, y; 0 for the elements of the attack, 1 halved, 2 without effect, 3 absorbed.
 * Exit: nothing. */
/* @implements 0x006F9A8C ff7 DrawElementLetters */
void DrawElementLetters(int x, int y, int kind)
{
    int bit;
    int notUsedColumn;
    int element;
    int hasElement;
    int notUsedStart;
    GameText *thisElementLetters;
    int notUsedHeld;

    notUsedHeld = 0;
    notUsedColumn = 0;
    element = 0;
    for (notUsedStart = element; element < 9; element++) {
        bit = element;
        thisElementLetters = GetKernelText(8, 11, 8);
        switch (kind) {
        case 0:
            hasElement = memberStats[statusMember].attackElements & 1 << bit;
            break;
        case 1:
            hasElement = memberStats[statusMember].halvedElements & 1 << bit;
            break;
        case 2:
            hasElement = memberStats[statusMember].nullifiedElements & 1 << bit;
            break;
        case 3:
            hasElement = memberStats[statusMember].absorbedElements & 1 << bit;
        }
        if (isLowResolution != 1) {
            if (element == 6) {
                notUsedColumn = 0;
                y += 30;
            }
            DrawMenuLetter(x + element * 23 + 177, y + kind * 34, hasElement ? 7 : 0, thisElementLetters[element].nextLetter * 256 | thisElementLetters[element].letter, 0x3dcccccd);
        } else {
            if (element == 6) {
                notUsedColumn = 0;
                y += 15;
            }
            DrawMenuLetter(x + element * 12 + 89, y + kind * 17, hasElement ? 7 : 0, thisElementLetters[element].nextLetter * 256 | thisElementLetters[element].letter, 0x3dcccccd);
        }
    }
}

/* WHAT IT DOES: Draws the status screen and handles its input, for one frame.
 * HOW: Page 0 has the values, commands and equipment, page 1 the elements, page 2 the status
 *      changes. The confirm button goes on to the next page, the cancel button back to the main
 *      menu, and the page buttons change to the next member of the party. Input counts only
 *      while the title is not moving.
 * Entry: frame counter, for the colours of a full limit gauge.
 * Exit: nothing. */
/* @implements 0x006F9C7D ff7 UpdateStatusScreen */
void UpdateStatusScreen(int frame)
{
    int recordNumber;

    recordNumber = characterRecordNumbers[partyMembers[statusMember]];
    if (isLowResolution != 1) {
        DrawMenuTitle(menuTitleNumber);
        DrawStatusMember();
        switch (statusPage) {
        case 0:
            DrawStatusCommands(297, 137);
            DrawStatusEquipment(283, 313);
            DrawStatusValues(60, 120);
            DrawStatusGauges(frame);
            break;
        case 1:
        case 2:
            DrawStatusProperties(63, 154);
            DrawStatusGauges(frame);
        }
        DrawMenuWindow(statusWindow, 0.2f);
    } else {
        DrawMenuTitleLow(menuTitleNumber);
        DrawStatusMemberLow();
        switch (statusPage) {
        case 0:
            DrawStatusCommandsLow(149, 69);
            DrawStatusEquipmentLow(142, 157);
            DrawStatusValuesLow(30, 60);
            DrawStatusGaugesLow(frame);
            break;
        case 1:
        case 2:
            DrawStatusPropertiesLow(32, 77);
            DrawStatusGaugesLow(frame);
        }
        DrawMenuWindowLow(statusWindow, 0.2f);
    }
    if (!GetMenuTransition()) {
        switch (statusPage) {
        case 0:
            if (AreButtonsPressed(32)) {
                PlaySoundEffect(1);
                statusPage = 1;
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                }
            }
            break;
        case 1:
            if (AreButtonsPressed(32)) {
                PlaySoundEffect(1);
                statusPage = 2;
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                }
            }
            break;
        case 2:
            if (AreButtonsPressed(32)) {
                PlaySoundEffect(1);
                statusPage = 0;
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                }
            }
        }
        if (IsMenuButtonRepeated(4)) {
            PlaySoundEffect(1);
            do {
                statusMember--;
                if (statusMember < 0) {
                    statusMember = 2;
                }
            } while (partyMembers[statusMember] == 255);
        } else {
            if (IsMenuButtonRepeated(8)) {
                PlaySoundEffect(1);
                do {
                    statusMember++;
                    if (statusMember > 2) {
                        statusMember = 0;
                    }
                } while (partyMembers[statusMember] == 255);
            }
        }
    }
}

/* WHAT IT DOES: Draws the page with the elements or the one with the status changes, on the 640
 *      by 480 screen.
 * HOW: Page 1 has four lines of the nine elements: attack, halved, without effect, absorbed.
 *      Page 2 has two lines of 27 status changes, without number 19: those of the attack and
 *      those that are kept off. What the member has is white, the rest grey. A line that gets
 *      too long goes on below.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006F9FB1 ff7 DrawStatusProperties */
void DrawStatusProperties(int x, int y)
{
    int bit;
    int group;
    int hasProperty;
    int width;
    int propertyHeld;
    int line;
    int textXValue;

    switch (statusPage) {
    case 1:
        DrawMenuText(x - 27, y - 34, statusScreenWords, 5, 0x3dcccccd);
        DrawMenuText(x, y, statusAttackLabel, 5, 0x3dcccccd);
        DrawMenuText(x, y + 73, statusHalveLabel, 5, 0x3dcccccd);
        DrawMenuText(x, y + 146, statusInvalidLabel, 5, 0x3dcccccd);
        DrawMenuText(x, y + 219, statusAbsorbLabel, 5, 0x3dcccccd);
        for (group = 0; group < 4; group++) {
            textXValue = x + 75;
            propertyHeld = 0;
            for (line = propertyHeld; propertyHeld < 9; propertyHeld++) {
                bit = 1 << propertyHeld;
                switch (group) {
                case 0:
                    hasProperty = memberStats[statusMember].attackElements & bit;
                    break;
                case 1:
                    hasProperty = memberStats[statusMember].halvedElements & bit;
                    break;
                case 2:
                    hasProperty = memberStats[statusMember].nullifiedElements & bit;
                    break;
                case 3:
                    hasProperty = memberStats[statusMember].absorbedElements & bit;
                }
                width = GetTextWidth((char *)(propertyHeld * 10 + (int)elementNames));
                if (width + textXValue > 583) {
                    line++;
                    textXValue = x + 75;
                }
                DrawMenuText(textXValue, y + group * 72 + line * 30, (char *)(propertyHeld * 10 + (int)elementNames), hasProperty ? 7 : 0, 0x3dced917);
                width = GetTextWidth((char *)(propertyHeld * 10 + (int)elementNames));
                textXValue = textXValue + width + 17;
            }
        }
        break;
    case 2:
        x -= 27;
        y -= 4;
        DrawMenuText(x - 23, y - 30, statusEffectHeading, 5, 0x3dced917);
        DrawMenuText(x - 17, y, statusAttackLabel, 5, 0x3dced917);
        DrawMenuText(x - 17, y + 154, statusDefendLabel, 5, 0x3dced917);
        for (group = 0; group < 2; group++) {
            textXValue = x + 58;
            propertyHeld = 0;
            for (line = propertyHeld; propertyHeld < 27; propertyHeld++) {
                if (propertyHeld == 19) {
                    continue;
                }
                bit = 1 << propertyHeld;
                switch (group) {
                case 0:
                    hasProperty = memberStats[statusMember].attackStatuses & bit;
                    break;
                case 1:
                    hasProperty = memberStats[statusMember].resistedStatuses & bit;
                }
                width = GetTextWidth((char *)(propertyHeld * 20 + (int)statusNames));
                if (width + textXValue > 583) {
                    line++;
                    textXValue = x + 58;
                }
                DrawMenuText(textXValue, y + group * 154 + line * 30, (char *)(propertyHeld * 20 + (int)statusNames), hasProperty ? 7 : 0, 0x3dcccccd);
                width = GetTextWidth((char *)(propertyHeld * 20 + (int)statusNames));
                textXValue = textXValue + width + 10;
            }
        }
    }
}

/* WHAT IT DOES: Draws the page with the elements or the one with the status changes, on the 320
 *      by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006FA3C7 ff7 DrawStatusPropertiesLow */
void DrawStatusPropertiesLow(int x, int y)
{
    int bit;
    int group;
    int hasProperty;
    int width;
    int propertyHeld;
    int line;
    int textXValue;

    switch (statusPage) {
    case 1:
        DrawMenuTextLow(x - 14, y - 17, statusScreenWords, 5, 0x3dcccccd);
        DrawMenuTextLow(x, y, statusAttackLabel, 5, 0x3dcccccd);
        DrawMenuTextLow(x, y + 37, statusHalveLabel, 5, 0x3dcccccd);
        DrawMenuTextLow(x, y + 74, statusInvalidLabel, 5, 0x3dcccccd);
        DrawMenuTextLow(x, y + 111, statusAbsorbLabel, 5, 0x3dcccccd);
        for (group = 0; group < 4; group++) {
            textXValue = x + 38;
            propertyHeld = 0;
            for (line = propertyHeld; propertyHeld < 9; propertyHeld++) {
                bit = 1 << propertyHeld;
                switch (group) {
                case 0:
                    hasProperty = memberStats[statusMember].attackElements & bit;
                    break;
                case 1:
                    hasProperty = memberStats[statusMember].halvedElements & bit;
                    break;
                case 2:
                    hasProperty = memberStats[statusMember].nullifiedElements & bit;
                    break;
                case 3:
                    hasProperty = memberStats[statusMember].absorbedElements & bit;
                }
                width = GetTextWidthLow((char *)(propertyHeld * 10 + (int)elementNames));
                if (width + textXValue > 292) {
                    line++;
                    textXValue = x + 38;
                }
                DrawMenuTextLow(textXValue, y + group * 36 + line * 15, (char *)(propertyHeld * 10 + (int)elementNames), hasProperty ? 7 : 0, 0x3dced917);
                width = GetTextWidthLow((char *)(propertyHeld * 10 + (int)elementNames));
                textXValue = textXValue + width + 9;
            }
        }
        break;
    case 2:
        x -= 14;
        y -= 2;
        DrawMenuTextLow(x - 12, y - 15, statusEffectHeading, 5, 0x3dced917);
        DrawMenuTextLow(x - 9, y, statusAttackLabel, 5, 0x3dced917);
        DrawMenuTextLow(x - 9, y + 77, statusDefendLabel, 5, 0x3dced917);
        for (group = 0; group < 2; group++) {
            textXValue = x + 29;
            propertyHeld = 0;
            for (line = propertyHeld; propertyHeld < 27; propertyHeld++) {
                if (propertyHeld == 19) {
                    continue;
                }
                bit = 1 << propertyHeld;
                switch (group) {
                case 0:
                    hasProperty = memberStats[statusMember].attackStatuses & bit;
                    break;
                case 1:
                    hasProperty = memberStats[statusMember].resistedStatuses & bit;
                }
                width = GetTextWidthLow((char *)(propertyHeld * 20 + (int)statusNames));
                if (width + textXValue > 292) {
                    line++;
                    textXValue = x + 29;
                }
                DrawMenuTextLow(textXValue, y + group * 77 + line * 15, (char *)(propertyHeld * 20 + (int)statusNames), hasProperty ? 7 : 0, 0x3dcccccd);
                width = GetTextWidthLow((char *)(propertyHeld * 20 + (int)statusNames));
                textXValue = textXValue + width + 5;
            }
        }
    }
}

/* WHAT IT DOES: Draws weapon, armour and accessory of the member with their materia, on the 640
 *      by 480 screen.
 * HOW: Draws the names behind their headings, then the slots of weapon and armour. No accessory
 *      is 255.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006FA7D2 ff7 DrawStatusEquipment */
void DrawStatusEquipment(int x, int y)
{
    int theRecordNumber;
    SavedCharacter *characters;

    theRecordNumber = characterRecordNumbers[partyMembers[statusMember]];
    characters = (SavedCharacter *)&characterRecords[0].character;
    DrawMenuText(x + 93, y, (char *)GetItemName(characters[theRecordNumber].weapon + 128), 7, 0x3dcccccd);
    DrawMenuText(x + 93, y + 64, (char *)GetItemName(characters[theRecordNumber].armor + 256), 7, 0x3dcccccd);
    if (characters[theRecordNumber].accessory != 255) {
        DrawMenuText(x + 93, y + 128, (char *)GetItemName(characters[theRecordNumber].accessory + 288), 7, 0x3dcccccd);
    }
    DrawMenuText(x + 26, y, statusWeaponLabel, 5, 0x3dcccccd);
    DrawMenuText(x + 26, y + 64, statusArmourLabel, 5, 0x3dcccccd);
    DrawMenuText(x + 26, y + 128, statusAccessoryLabel, 5, 0x3dcccccd);
    DrawStatusMateriaSlots(x + 77, y + 32, (u8 *)(characters[theRecordNumber].weapon * 44 + (int)&weaponTable[0].materiaSlots), (int *)((int)characters + theRecordNumber * 132 + 64));
    DrawStatusMateriaSlots(x + 77, y + 96, (u8 *)(characters[theRecordNumber].armor * 36 + (int)&armorTable[0].materiaSlots), (int *)((int)characters + theRecordNumber * 132 + 96));
}

/* WHAT IT DOES: Draws the materia slots of a weapon or an armour with the materia in them, on
 *      the 640 by 480 screen.
 * HOW: Draws the stone in its colour, a ring for each slot that exists, another one from kind 5
 *      on, then the link in front of the slots of kind 3 and 7, and the dark frame.
 * Entry: x, y, the kinds of the eight slots, the eight pieces of materia.
 * Exit: nothing. */
/* @implements 0x006FA9BB ff7 DrawStatusMateriaSlots */
void DrawStatusMateriaSlots(int x, int y, u8 *slots, int *pieces)
{
    int i;
    s16 place[2];
    s16 frameSize[2];
    int curMateriaColour;

    for (i = 0; i < 8; i++) {
        if (slots[i]) {
            if ((pieces[i] & 0xff) != 255) {
                curMateriaColour = GetMateriaColour(pieces[i] & 0xff);
                DrawMenuSprite(x + i * 28, y, 128, 32, 16, 16, curMateriaColour, 1, 0, 0x3dcccccd);
            }
            if (slots[i] > 4) {
                DrawMenuSprite(x + i * 28, y, 128, 48, 16, 16, 1, 0, 0, 0x3dced917);
            } else {
                DrawMenuSprite(x + i * 28, y, 112, 32, 16, 16, 1, 0, 0, 0x3dced917);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (slots[i] && (slots[i] == 3 || slots[i] == 7)) {
            DrawMenuSprite(x + i * 28 + (-12), y, 112, 48, 16, 16, 1, 0, 0, 0x3dcd013b);
        }
    }
    place[0] = x - 3;
    place[1] = y;
    frameSize[0] = 226;
    frameSize[1] = 24;
    DrawRectFrame((PsxShortVector *)place, 0.101f);
}

/* WHAT IT DOES: Draws weapon, armour and accessory of the member with their materia, on the 320
 *      by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006FAB66 ff7 DrawStatusEquipmentLow */
void DrawStatusEquipmentLow(int x, int y)
{
    int theRecordNumber;
    SavedCharacter *characters;

    theRecordNumber = characterRecordNumbers[partyMembers[statusMember]];
    characters = (SavedCharacter *)&characterRecords[0].character;
    DrawMenuTextLow(x + 47, y, (char *)GetItemName(characters[theRecordNumber].weapon + 128), 7, 0x3dcccccd);
    DrawMenuTextLow(x + 47, y + 32, (char *)GetItemName(characters[theRecordNumber].armor + 256), 7, 0x3dcccccd);
    if (characters[theRecordNumber].accessory != 255) {
        DrawMenuTextLow(x + 47, y + 64, (char *)GetItemName(characters[theRecordNumber].accessory + 288), 7, 0x3dcccccd);
    }
    DrawMenuTextLow(x + 13, y, statusWeaponLabel, 5, 0x3dcccccd);
    DrawMenuTextLow(x + 13, y + 32, statusArmourLabel, 5, 0x3dcccccd);
    DrawMenuTextLow(x + 13, y + 64, statusAccessoryLabel, 5, 0x3dcccccd);
    DrawStatusMateriaSlotsLow(x + 39, y + 16, (u8 *)(characters[theRecordNumber].weapon * 44 + (int)&weaponTable[0].materiaSlots), (int *)((int)characters + theRecordNumber * 132 + 64));
    DrawStatusMateriaSlotsLow(x + 39, y + 48, (u8 *)(characters[theRecordNumber].armor * 36 + (int)&armorTable[0].materiaSlots), (int *)((int)characters + theRecordNumber * 132 + 96));
}

/* WHAT IT DOES: Draws the materia slots of a weapon or an armour with the materia in them, on
 *      the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: x, y, the kinds of the eight slots, the eight pieces of materia.
 * Exit: nothing. */
/* @implements 0x006FAD49 ff7 DrawStatusMateriaSlotsLow */
void DrawStatusMateriaSlotsLow(int x, int y, u8 *slots, int *pieces)
{
    int i;
    s16 place[2];
    s16 frameSize[2];
    int curMateriaColour;

    for (i = 0; i < 8; i++) {
        if (slots[i]) {
            if ((pieces[i] & 0xff) != 255) {
                curMateriaColour = GetMateriaColour(pieces[i] & 0xff);
                DrawMenuSpriteLow(x + i * 14, y, 128, 32, 16, 16, curMateriaColour, 1, 0, 0x3dcccccd);
            }
            if (slots[i] > 4) {
                DrawMenuSpriteLow(x + i * 14, y, 128, 48, 16, 16, 1, 0, 0, 0x3dced917);
            } else {
                DrawMenuSpriteLow(x + i * 14, y, 112, 32, 16, 16, 1, 0, 0, 0x3dced917);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (slots[i] && (slots[i] == 3 || slots[i] == 7)) {
            DrawMenuSpriteLow(x + i * 14 + (-7), y, 112, 48, 16, 16, 1, 0, 0, 0x3dcd013b);
        }
    }
    place[0] = x - 2;
    place[1] = y;
    frameSize[0] = 114;
    frameSize[1] = 12;
    DrawRectFrameLow((PsxShortVector *)place, 0.101f);
}

/* WHAT IT DOES: Draws the values of the member, on the 640 by 480 screen.
 * HOW: Six values of the character, then seven worked out from the equipment. The chance to
 *      evade adds a quarter of the dexterity to that of the armour; the chances to hit and to
 *      evade magic come straight from weapon and armour.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006FAEF4 ff7 DrawStatusValues */
void DrawStatusValues(int x, int y)
{
    int who;
    int magicPower;
    int magicEvasion;
    int theMagicDefence;
    int i;
    int theAttack;
    int evadeNow;
    int defence;
    int theAccuracy;

    who = partyMembers[statusMember];
    for (i = 0; i < 6; i++) {
        DrawMenuText(x, y + i * 24, (char *)((i + 10) * 15 + (int)statusScreenWords), 5, 0x3dcccccd);
    }
    DrawNumber(x + 141, y, memberStats[statusMember].strength, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 24, memberStats[statusMember].dexterity, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 48, memberStats[statusMember].vitality, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 72, memberStats[statusMember].magic, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 96, memberStats[statusMember].spirit, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 120, memberStats[statusMember].luck, 3, 7, 0x3dcccccd);
    y += 176;
    for (i = 0; i < 7; i++) {
        DrawMenuText(x, y + i * 24, (char *)((i + 16) * 15 + (int)statusScreenWords), 5, 0x3dcccccd);
    }
    theAttack = memberStats[statusMember].attack;
    theAccuracy = weaponTable[characterRecords[characterRecordNumbers[who]].weapon].accuracy;
    defence = memberStats[statusMember].defense;
    evadeNow = memberStats[statusMember].dexterity / 4 + armorTable[characterRecords[characterRecordNumbers[who]].armor].evade;
    magicPower = memberStats[statusMember].magicAttack;
    theMagicDefence = memberStats[statusMember].magicDefense;
    magicEvasion = armorTable[characterRecords[characterRecordNumbers[who]].armor].magicEvade;
    DrawNumber(x + 141, y, theAttack, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 24, theAccuracy, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 48, defence, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 72, evadeNow, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 96, magicPower, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 120, theMagicDefence, 3, 7, 0x3dcccccd);
    DrawNumber(x + 141, y + 144, magicEvasion, 3, 7, 0x3dcccccd);
}

/* WHAT IT DOES: Draws the values of the member, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006FB2E2 ff7 DrawStatusValuesLow */
void DrawStatusValuesLow(int x, int y)
{
    int who;
    int magicPower;
    int magicEvasion;
    int theMagicDefence;
    int i;
    int theAttack;
    int evadeNow;
    int defence;
    int theAccuracy;

    who = partyMembers[statusMember];
    for (i = 0; i < 6; i++) {
        DrawMenuTextLow(x, y + i * 12, (char *)((i + 10) * 15 + (int)statusScreenWords), 5, 0x3dcccccd);
    }
    DrawNumberLow(x + 71, y, memberStats[statusMember].strength, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 12, memberStats[statusMember].dexterity, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 24, memberStats[statusMember].vitality, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 36, memberStats[statusMember].magic, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 48, memberStats[statusMember].spirit, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 60, memberStats[statusMember].luck, 3, 7, 0x3dcccccd);
    y += 88;
    for (i = 0; i < 7; i++) {
        DrawMenuTextLow(x, y + i * 12, (char *)((i + 16) * 15 + (int)statusScreenWords), 5, 0x3dcccccd);
    }
    theAttack = memberStats[statusMember].attack;
    theAccuracy = weaponTable[characterRecords[characterRecordNumbers[who]].weapon].accuracy;
    defence = memberStats[statusMember].defense;
    evadeNow = memberStats[statusMember].dexterity / 4 + armorTable[characterRecords[characterRecordNumbers[who]].armor].evade;
    magicPower = memberStats[statusMember].magicAttack;
    theMagicDefence = memberStats[statusMember].magicDefense;
    magicEvasion = armorTable[characterRecords[characterRecordNumbers[who]].armor].magicEvade;
    DrawNumberLow(x + 71, y, theAttack, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 12, theAccuracy, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 24, defence, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 36, evadeNow, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 48, magicPower, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 60, theMagicDefence, 3, 7, 0x3dcccccd);
    DrawNumberLow(x + 71, y + 72, magicEvasion, 3, 7, 0x3dcccccd);
}

/* WHAT IT DOES: Draws experience, the level gauge and the limit gauge of the member, on the 640
 *      by 480 screen.
 * HOW: A full limit gauge runs through eight colours; in Sadness it has the first of them and
 *      in Fury its own colour.
 * Entry: frame counter.
 * Exit: nothing. */
/* @implements 0x006FB6AC ff7 DrawStatusGauges */
void DrawStatusGauges(int frame)
{
    int recordNumber;
    int colour;
    int limitRecord;

    recordNumber = characterRecordNumbers[partyMembers[statusMember]];
    limitRecord = recordNumber;
    if (characterRecords[limitRecord].limitGauge == 255) {
        colour = limitGaugeColours[frame >> 1 & 7];
    } else if (characterRecords[limitRecord].statusFlags & 0x10) {
        colour = limitGaugeColours[0];
    } else if (characterRecords[limitRecord].statusFlags & 0x20) {
        colour = limitGaugeFuryColour;
    } else {
        colour = -0x7f7fdfb0;
    }
    DrawShadedBar(407, 90, characterRecords[limitRecord].limitGauge * 116 / 256, 12, colour, 0x3dcccccd);
    DrawMenuSprite(403, 90, 136, 8, 64, 8, 7, 0, 0, 0x3dcd013b);
    DrawMenuText(247, 13, (char *)GetKernelText(8, 9, 8), 7, 0x3dcccccd);
    DrawShadedBar(329, 42, characterRecords[recordNumber].levelProgress * 2, 12, -0x7f7fdfe0, 0x3dcccccd);
    DrawMenuSprite(328, 42, 136, 8, 64, 8, 7, 0, 0, 0x3dcd013b);
    DrawMenuSprite(458, 18, 248, 8, 8, 8, 7, 0, 0, 0x3dcccccd);
    DrawMenuSprite(522, 68, 248, 8, 8, 8, 7, 0, 0, 0x3dcccccd);
    DrawNumber(337, 16, characterRecords[recordNumber].exp, 10, 7, 0x3dcccccd);
    DrawNumber(400, 66, characterRecords[recordNumber].expToNext, 10, 7, 0x3dcccccd);
    DrawMenuText(247, 62, (char *)GetKernelText(8, 44, 8), 7, 0x3dcccccd);
    DrawMenuText(249, 90, ",IMIT", 7, 0x3dcccccd);
    DrawNumber(GetTextWidth(",IMIT") + 249, 94, characterRecords[recordNumber].limitLevel, 1, 7, 0x3dcccccd);
}

/* WHAT IT DOES: Draws experience, the level gauge and the limit gauge of the member, on the 320
 *      by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: frame counter.
 * Exit: nothing. */
/* @implements 0x006FB93A ff7 DrawStatusGaugesLow */
void DrawStatusGaugesLow(int frame)
{
    int recordNumber;
    int colour;
    int limitRecord;

    recordNumber = characterRecordNumbers[partyMembers[statusMember]];
    limitRecord = recordNumber;
    if (characterRecords[limitRecord].limitGauge == 255) {
        colour = limitGaugeColours[frame >> 1 & 7];
    } else if (characterRecords[limitRecord].statusFlags & 0x10) {
        colour = limitGaugeColours[0];
    } else if (characterRecords[limitRecord].statusFlags & 0x20) {
        colour = limitGaugeFuryColour;
    } else {
        colour = -0x7f7fdfb0;
    }
    DrawShadedBarLow(204, 45, characterRecords[limitRecord].limitGauge * 58 / 256, 6, colour, 0x3dcccccd);
    DrawMenuSpriteLow(202, 45, 136, 8, 64, 8, 7, 0, 0, 0x3dcd013b);
    DrawMenuTextLow(124, 7, (char *)GetKernelText(8, 9, 8), 7, 0x3dcccccd);
    DrawShadedBarLow(164, 21, characterRecords[recordNumber].levelProgress, 6, -0x7f7fdfe0, 0x3dcccccd);
    DrawMenuSpriteLow(164, 21, 136, 8, 64, 8, 7, 0, 0, 0x3dcd013b);
    DrawMenuSpriteLow(229, 9, 248, 8, 8, 8, 7, 0, 0, 0x3dcccccd);
    DrawMenuSpriteLow(261, 34, 248, 8, 8, 8, 7, 0, 0, 0x3dcccccd);
    DrawNumberLow(169, 8, characterRecords[recordNumber].exp, 10, 7, 0x3dcccccd);
    DrawNumberLow(200, 33, characterRecords[recordNumber].expToNext, 10, 7, 0x3dcccccd);
    DrawMenuTextLow(124, 31, (char *)GetKernelText(8, 44, 8), 7, 0x3dcccccd);
    DrawMenuTextLow(125, 45, ",IMIT", 7, 0x3dcccccd);
    DrawNumberLow(GetTextWidthLow(",IMIT") + 125, 47, characterRecords[recordNumber].limitLevel, 1, 7, 0x3dcccccd);
}

/* WHAT IT DOES: Draws the command window of the member as it will be in battle, on the 640 by
 *      480 screen.
 * HOW: Four commands to a column; 255 is an empty place. The columns after the first stand a
 *      little further to the right. The window's width goes by the number of columns.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006FBBBB ff7 DrawStatusCommands */
void DrawStatusCommands(int x, int y)
{
    int columnCount;
    int gap;
    int j;
    int i;
    int windowRect[2];
    StatusCommandRecord *record;

    record = (StatusCommandRecord *)(statusMember * 0x440 + (int)memberBattleRecords);
    columnCount = record->commandColumns;
    for (i = 0; i < columnCount; i++) {
        for (j = 0; j < 4; j++) {
            if (*(u8 *)((char *)record + (j + i * 4) * 6 + 76) != 255) {
                gap = columnCount > 1 && i > 0 ? 8 : 0;
                DrawMenuText(x + (gap + i * 73) + 10, y + j * 26 + 11, (char *)GetKernelText(5, *(u8 *)((char *)record + (j + i * 4) * 6 + 76), 8), 7, 0x3dcccccd);
            }
        }
    }
    SetMenuRect((MenuRects *)windowRect, x, y, commandWidthTable[columnCount - 1], commandHeightRect->height);
    DrawMenuWindow((MenuRects *)windowRect, 0.1f);
}

/* WHAT IT DOES: Draws the command window of the member as it will be in battle, on the 320 by
 *      240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006FBCF6 ff7 DrawStatusCommandsLow */
void DrawStatusCommandsLow(int x, int y)
{
    int columnCount;
    int gap;
    int j;
    int i;
    int windowRect[2];
    StatusCommandRecordLow *record;

    record = (StatusCommandRecordLow *)(statusMember * 0x440 + (int)memberBattleRecords);
    columnCount = record->commandColumns;
    for (i = 0; i < columnCount; i++) {
        for (j = 0; j < 4; j++) {
            if (*(u8 *)((char *)record + (j + i * 4) * 6 + 76) != 255) {
                gap = columnCount > 1 && i > 0 ? 8 : 0;
                DrawMenuTextLow(x + (gap + i * 37) + 5, y + j * 13 + 6, (char *)GetKernelText(5, *(u8 *)((char *)record + (j + i * 4) * 6 + 76), 8), 7, 0x3dcccccd);
            }
        }
    }
    SetMenuRect((MenuRects *)windowRect, x, y, commandWidthTable[columnCount - 1], commandHeightRect->height);
    DrawMenuWindowLow((MenuRects *)windowRect, 0.1f);
}

/* WHAT IT DOES: Does nothing when the status screen is left.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006FBE31 ff7 CloseStatusScreen */
void CloseStatusScreen(void)
{
}
