#include "game.h"

/* WHAT IT DOES: Tells whether a short menu message is on the screen.
 * HOW: Gives the state of the message, which is 0 when there is none.
 * Entry: none.
 * Exit: not 0 while a message is open. */
/* @implements 0x006BAB30 ff7 IsMenuMessageOpen */
int IsMenuMessageOpen(void)
{
    return menuMessageState;
}

/* WHAT IT DOES: Opens a short menu message.
 * HOW: The message stays 20 frames when the game runs at less than 30 frames per second, else
 *      40. The window starts at one third of its width.
 * Entry: the text and its colour.
 * Exit: nothing; the message is drawn from the next frame on. */
/* @implements 0x006BAB3C ff7 OpenMenuMessage */
void OpenMenuMessage(char *text, int textColour)
{
    menuMessageState = 1;
    menuMessageColour = textColour;
    if (GetGraphicsState()->framesPerSecond < 30.0) {
        menuMessageTime = 20;
    } else {
        menuMessageTime = 40;
    }
    menuMessageText = (GameText *)text;
    menuMessageStep = 1;
}

/* WHAT IT DOES: Gives the short menu message a place of its own, as the tutorials do, or takes
 *      it away.
 * HOW: With a place the message no longer closes by itself. Without one it is closed at once
 *      and later messages stand in the middle.
 * Entry: whether there is a place; its left and upper edge.
 * Exit: nothing. */
/* @implements 0x006BAB8B ff7 SetMenuMessagePlace */
void SetMenuMessagePlace(int hasPlace, int left, int top)
{
    menuMessagePlaced = hasPlace;
    if (hasPlace) {
        menuMessageX = left;
        menuMessageY = top;
    } else {
        menuMessageState = 0;
    }
}

/* WHAT IT DOES: Draws the short menu message on the 640 by 480 screen and moves it on by one
 *      frame.
 * HOW: Three states: the window grows in two steps, stays with the text, and shrinks again. In
 *      the last 20 frames any new button closes it; without a place of its own it also closes
 *      when the time is over. The window has colours of its own, so the window colours are kept
 *      and put back.
 * Entry: nothing.
 * Exit: nothing; the state, the time and the size of the message change. */
/* @implements 0x006BABBD ff7 DrawMenuMessage */
void DrawMenuMessage(void)
{
    int theCentreY;
    int middleX;
    int windowHeight;
    int widthOfText;
    int boxWidth;
    int window[2];

    if (!menuMessageState) {
    } else {
        widthOfText = GetTextWidth((char *)menuMessageText);
        switch (menuMessageState) {
        case 1:
            boxWidth = widthOfText / 3 * menuMessageStep;
            windowHeight = menuMessageStep * 17;
            if (!menuMessagePlaced) {
                middleX = 300;
                theCentreY = 229;
                SetMenuRect((MenuRects *)window, middleX - boxWidth / 2, theCentreY - windowHeight / 2, boxWidth, windowHeight);
            } else {
                middleX = menuMessageX;
                theCentreY = menuMessageY;
                SetMenuRect((MenuRects *)window, middleX + (widthOfText + 27) / 2 - boxWidth / 2, theCentreY + 26 - windowHeight / 2, boxWidth, windowHeight);
            }
            menuMessageStep++;
            if (menuMessageStep == 3) {
                menuMessageStep = 2;
                menuMessageState = 2;
            }
            break;
        case 2:
            if (!menuMessagePlaced) {
                middleX = 300;
                theCentreY = 229;
                DrawMenuText(middleX - widthOfText / 2, theCentreY - 14, (char *)menuMessageText, menuMessageColour, 0);
                SetMenuRect((MenuRects *)window, middleX - widthOfText / 2 - 13, theCentreY - 27, widthOfText + 27, 51);
            } else {
                middleX = menuMessageX;
                theCentreY = menuMessageY;
                DrawMenuText(middleX + 13, theCentreY + 13, (char *)menuMessageText, menuMessageColour, 0);
                SetMenuRect((MenuRects *)window, middleX, theCentreY, widthOfText + 27, 51);
            }
            if (menuMessageTime) {
                menuMessageTime--;
            }
            if (menuMessageTime < 20 && 1) {
                if (!menuMessagePlaced && !menuMessageTime) {
                    menuMessageState = 3;
                } else {
                    if (TakeMessageButtons()) {
                        menuMessageState = 3;
                    }
                }
            }
            break;
        case 3:
            boxWidth = widthOfText / 3 * menuMessageStep;
            windowHeight = menuMessageStep * 17;
            if (!menuMessagePlaced) {
                middleX = 300;
                theCentreY = 229;
                SetMenuRect((MenuRects *)window, middleX - boxWidth / 2, theCentreY - windowHeight / 2, boxWidth, windowHeight);
            } else {
                middleX = menuMessageX;
                theCentreY = menuMessageY;
                SetMenuRect((MenuRects *)window, middleX + (widthOfText + 27) / 2 - boxWidth / 2, theCentreY + 26 - windowHeight / 2, boxWidth, windowHeight);
            }
            menuMessageStep--;
            if (!menuMessageStep) {
                menuMessageState = 0;
            }
        }
        SaveWindowColours();
        UseWindowColours((int *)messageWindowColours);
        DrawMessageWindow((MenuRects *)window, 0);
        RestoreWindowColours();
    }
}

/* WHAT IT DOES: Draws the short menu message on the 320 by 240 screen and moves it on by one
 *      frame.
 * HOW: Three states: the window grows in two steps, stays with the text, and shrinks again. In
 *      the last 20 frames any new button closes it; without a place of its own it also closes
 *      when the time is over. The window has colours of its own, so the window colours are kept
 *      and put back.
 * Entry: nothing.
 * Exit: nothing; the state, the time and the size of the message change. */
/* @implements 0x006BAF2D ff7 DrawMenuMessageLow */
void DrawMenuMessageLow(void)
{
    int theCentreY;
    int middleX;
    int windowHeight;
    int widthOfText;
    int boxWidth;
    int window[2];

    if (!menuMessageState) {
    } else {
        widthOfText = GetTextWidthLow((char *)menuMessageText);
        switch (menuMessageState) {
        case 1:
            boxWidth = widthOfText / 3 * menuMessageStep;
            windowHeight = menuMessageStep * 8;
            if (!menuMessagePlaced) {
                middleX = 150;
                theCentreY = 115;
                SetMenuRect((MenuRects *)window, middleX - boxWidth / 2, theCentreY - windowHeight / 2, boxWidth, windowHeight);
            } else {
                middleX = menuMessageX;
                theCentreY = menuMessageY;
                SetMenuRect((MenuRects *)window, middleX + (widthOfText + 14) / 2 - boxWidth / 2, theCentreY + 13 - windowHeight / 2, boxWidth, windowHeight);
            }
            menuMessageStep++;
            if (menuMessageStep == 3) {
                menuMessageStep = 2;
                menuMessageState = 2;
            }
            break;
        case 2:
            if (!menuMessagePlaced) {
                middleX = 150;
                theCentreY = 115;
                DrawMenuTextLow(middleX - widthOfText / 2, theCentreY - 7, (char *)menuMessageText, menuMessageColour, 0);
                SetMenuRect((MenuRects *)window, middleX - widthOfText / 2 - 7, theCentreY - 14, widthOfText + 14, 26);
            } else {
                middleX = menuMessageX;
                theCentreY = menuMessageY;
                DrawMenuTextLow(middleX + 7, theCentreY + 7, (char *)menuMessageText, menuMessageColour, 0);
                SetMenuRect((MenuRects *)window, middleX, theCentreY, widthOfText + 14, 26);
            }
            if (menuMessageTime) {
                menuMessageTime--;
            }
            if (menuMessageTime < 20 && 1) {
                if (!menuMessagePlaced && !menuMessageTime) {
                    menuMessageState = 3;
                } else {
                    if (TakeMessageButtons()) {
                        menuMessageState = 3;
                    }
                }
            }
            break;
        case 3:
            boxWidth = widthOfText / 3 * menuMessageStep;
            windowHeight = menuMessageStep * 8;
            if (!menuMessagePlaced) {
                middleX = 150;
                theCentreY = 115;
                SetMenuRect((MenuRects *)window, middleX - boxWidth / 2, theCentreY - windowHeight / 2, boxWidth, windowHeight);
            } else {
                middleX = menuMessageX;
                theCentreY = menuMessageY;
                SetMenuRect((MenuRects *)window, middleX + (widthOfText + 14) / 2 - boxWidth / 2, theCentreY + 13 - windowHeight / 2, boxWidth, windowHeight);
            }
            menuMessageStep--;
            if (!menuMessageStep) {
                menuMessageState = 0;
            }
        }
        SaveWindowColours();
        UseWindowColours((int *)messageWindowColours);
        DrawMessageWindowLow((MenuRects *)window, 0);
        RestoreWindowColours();
    }
}

/* WHAT IT DOES: Gives the bits that say what may not be done with an item, such as selling or
 *      throwing it.
 * HOW: Items are numbers 0 to 127, weapons 128 to 255, armour 256 to 287 and accessories 288
 *      on; each has a table of its own.
 * Entry: the number of the item.
 * Exit: the bits. */
/* @implements 0x006BB29D ff7 GetItemRestrictions */
int GetItemRestrictions(int itemNumber)
{
    if (itemNumber < 128) {
        return itemUseRules[itemNumber].restrictions;
    }
    if (itemNumber < 256) {
        return weaponTable[itemNumber - 128].restrictions;
    }
    if (itemNumber < 288) {
        return armorTable[itemNumber - 256].restrictions;
    }
    return accessoryUseRules[itemNumber - 288].restrictions;
}

/* WHAT IT DOES: Gives the attack of a party member's weapon or the defence of the armour.
 * HOW: The number of the record is looked up twice in the same table. That is harmless for the
 *      first nine characters, whose number is the same as that of their record. Kinds 2 and 3
 *      give 0.
 * Entry: party place; 0 for the weapon, 1 for the armour.
 * Exit: the strength. */
/* @implements 0x006BB314 ff7 GetEquipmentStrength */
int GetEquipmentStrength(int member, int kind)
{
    int record;
    int theStrength;

    record = characterRecordNumbers[partyMembers[member]];
    switch (kind) {
    case 0:
        theStrength = weaponTable[characterRecords[characterRecordNumbers[record]].weapon].attack;
        break;
    case 1:
        theStrength = armorTable[characterRecords[characterRecordNumbers[record]].armor].defense;
        break;
    case 2:
        theStrength = 0;
        break;
    case 3:
        theStrength = 0;
    }
    return theStrength;
}

/* WHAT IT DOES: Adds a bonus of the equipment to one of a member's six values.
 * HOW: Kinds: 0 strength, 1 vitality, 2 magic, 3 spirit, 4 dexterity, 5 luck. Any other kind,
 *      such as 255, does nothing.
 * Entry: party place, kind of value, bonus.
 * Exit: nothing. */
/* @implements 0x006BB3BC ff7 AddMemberStat */
void AddMemberStat(int member, int statKind, int bonus)
{
    switch (statKind) {
    case 0:
        memberStats[member].strength += bonus;
        break;
    case 1:
        memberStats[member].vitality += bonus;
        break;
    case 2:
        memberStats[member].magic += bonus;
        break;
    case 3:
        memberStats[member].spirit += bonus;
        break;
    case 4:
        memberStats[member].dexterity += bonus;
        break;
    case 5:
        memberStats[member].luck += bonus;
    }
}

/* WHAT IT DOES: Adds elements that a piece of equipment protects from.
 * HOW: Kinds: 0 absorbs them, 1 takes no damage, 2 takes half the damage. Any other kind does
 *      nothing.
 * Entry: party place, kind of protection, one bit for each element.
 * Exit: nothing. */
/* @implements 0x006BB4CC ff7 AddMemberElementGuard */
void AddMemberElementGuard(int member, int guardKind, int elements)
{
    switch (guardKind) {
    case 0:
        memberStats[member].absorbedElements |= elements;
        break;
    case 1:
        memberStats[member].nullifiedElements |= elements;
        break;
    case 2:
        memberStats[member].halvedElements |= elements;
    }
}

/* WHAT IT DOES: Adds the elements of the weapon to the member's attack.
 * HOW: Sets their bits.
 * Entry: party place, one bit for each element.
 * Exit: nothing. */
/* @implements 0x006BB55E ff7 AddMemberAttackElements */
void AddMemberAttackElements(int member, int elements)
{
    memberStats[member].attackElements |= elements;
}

/* WHAT IT DOES: Adds the status change of the weapon to the member's attack.
 * HOW: The number becomes one bit. Numbers above 64 are left out, as 255 stands for none;
 *      numbers from 32 to 64 would wrap around in the 32 bits.
 * Entry: party place, number of the status change.
 * Exit: nothing. */
/* @implements 0x006BB587 ff7 AddMemberAttackStatus */
void AddMemberAttackStatus(int member, int statusNumber)
{
    if (statusNumber > 64) {
    } else {
        memberStats[member].attackStatuses |= 1 << statusNumber;
    }
}

/* WHAT IT DOES: Adds the status change that the armour keeps off.
 * HOW: The number becomes one bit. Numbers above 64 are left out, as 255 stands for none;
 *      numbers from 32 to 64 would wrap around in the 32 bits.
 * Entry: party place, number of the status change.
 * Exit: nothing. */
/* @implements 0x006BB5BE ff7 AddMemberResistedStatus */
void AddMemberResistedStatus(int member, int statusNumber)
{
    if (statusNumber > 64) {
    } else {
        memberStats[member].resistedStatuses |= 1 << statusNumber;
    }
}

/* WHAT IT DOES: Adds the status changes that the accessory keeps off.
 * HOW: Sets their bits.
 * Entry: party place, one bit for each status change.
 * Exit: nothing. */
/* @implements 0x006BB5F5 ff7 AddMemberResistedStatuses */
void AddMemberResistedStatuses(int member, int statuses)
{
    memberStats[member].resistedStatuses |= statuses;
}

/* WHAT IT DOES: Works out a party member's battle values from the character's record and
 *      equipment.
 * HOW: Clears the values, copies the data of the weapon to them, and takes the points left and
 *      the most points from the record. Then it adds up the bonuses of weapon, armour and
 *      accessory, and to them the own values and those won with Sources. The Curse Ring gives
 *      15 more to each value and 10 to luck. No value goes above 255. The bonuses of materia
 *      are not in here.
 * Entry: party place; an empty place does nothing.
 * Exit: nothing; the battle values of the member are set. */
/* @implements 0x006BB61B ff7 ComputeMemberStats */
void ComputeMemberStats(int member)
{
    int oneRecord;
    AccessoryRecord *accessoryData;
    int bonusSlot;
    int theSpirit;
    int curMagic;
    int dexteritySum;
    int myStrength;
    ArmorRecord *armour;
    int vitalityNow;
    int luckSum;

    if (partyMembers[member] == 255) {
    } else {
        oneRecord = characterRecordNumbers[partyMembers[member]];
        memberStats[member].attackElements = 0;
        memberStats[member].halvedElements = 0;
        memberStats[member].nullifiedElements = 0;
        memberStats[member].absorbedElements = 0;
        memberStats[member].attackStatuses = 0;
        memberStats[member].resistedStatuses = 0;
        *(Block44 *)((char *)memberWeaponRecords + member * 1088) = *(Block44 *)((char *)weaponTable + characterRecords[oneRecord].weapon * 44);
        memberStats[member].hp = characterRecords[oneRecord].hp;
        memberStats[member].mp = characterRecords[oneRecord].mp;
        memberStats[member].maxHp = characterRecords[oneRecord].baseHp;
        memberStats[member].maxMp = characterRecords[oneRecord].baseMp;
        memberStats[member].strength = 0;
        memberStats[member].dexterity = 0;
        memberStats[member].vitality = 0;
        memberStats[member].spirit = 0;
        memberStats[member].magic = 0;
        memberStats[member].luck = 0;
        for (bonusSlot = 0; bonusSlot < 4; bonusSlot++) {
            AddMemberStat(member, *(u8 *)((char *)memberStats + member * 1088 + bonusSlot + 0x41b), *(u8 *)((char *)memberStats + member * 1088 + bonusSlot + 0x41f));
        }
        AddMemberAttackElements(member, memberStats[member].weaponElements);
        AddMemberAttackStatus(member, memberStats[member].weaponStatus);
        armour = GetArmorRecord(characterRecords[oneRecord].armor);
        for (bonusSlot = 0; bonusSlot < 4; bonusSlot++) {
            AddMemberStat(member, *(u8 *)((char *)armour + bonusSlot + 24), *(u8 *)((char *)armour + bonusSlot + 28));
        }
        AddMemberElementGuard(member, armour->elementEffect, armour->elements);
        AddMemberResistedStatus(member, armour->resistedStatus);
        if (characterRecords[oneRecord].accessory != 255) {
            accessoryData = GetAccessoryRecord(characterRecords[oneRecord].accessory);
            for (bonusSlot = 0; bonusSlot < 2; bonusSlot++) {
                AddMemberStat(member, *(u8 *)((char *)accessoryData + bonusSlot), *(u8 *)((char *)accessoryData + bonusSlot + 2));
            }
            AddMemberElementGuard(member, accessoryData->elementEffect, accessoryData->elements);
            AddMemberResistedStatuses(member, accessoryData->resistedStatuses);
        }
        myStrength = characterRecords[oneRecord].strength + characterRecords[oneRecord].strengthBonus + memberStats[member].strength;
        dexteritySum = characterRecords[oneRecord].dexterity + characterRecords[oneRecord].dexterityBonus + memberStats[member].dexterity;
        vitalityNow = characterRecords[oneRecord].vitality + characterRecords[oneRecord].vitalityBonus + memberStats[member].vitality;
        theSpirit = characterRecords[oneRecord].spirit + characterRecords[oneRecord].spiritBonus + memberStats[member].spirit;
        curMagic = characterRecords[oneRecord].magic + characterRecords[oneRecord].magicBonus + memberStats[member].magic;
        luckSum = characterRecords[oneRecord].luck + characterRecords[oneRecord].luckBonus + memberStats[member].luck;
        if (characterRecords[oneRecord].accessory + 288 == 313) {
            myStrength += 15;
            dexteritySum += 15;
            vitalityNow += 15;
            theSpirit += 15;
            curMagic += 15;
            luckSum += 10;
        }
        if (myStrength > 255) {
            myStrength = 255;
        }
        if (dexteritySum > 255) {
            dexteritySum = 255;
        }
        if (vitalityNow > 255) {
            vitalityNow = 255;
        }
        if (theSpirit > 255) {
            theSpirit = 255;
        }
        if (curMagic > 255) {
            curMagic = 255;
        }
        if (luckSum > 255) {
            luckSum = 255;
        }
        memberStats[member].strength = myStrength;
        memberStats[member].dexterity = dexteritySum;
        memberStats[member].vitality = vitalityNow;
        memberStats[member].spirit = theSpirit;
        memberStats[member].magic = curMagic;
        memberStats[member].luck = luckSum;
    }
}

/* WHAT IT DOES: Draws name, level, hit points and magic points of any character on the 640 by
 *      480 screen.
 * HOW: Two thin gauges for the points, then the name, the level and the points now and at most.
 *      All is in red when the hit points are 0; the points now have another colour at a quarter
 *      of the most or less. Sadness and Fury are written beside the level.
 * Entry: x, y, number of the character, depth.
 * Exit: nothing. */
/* @implements 0x006BBC1A ff7 DrawCharacterSummary */
void DrawCharacterSummary(int left, int top, int character, int depth)
{
    int theMpColour;
    int isDownKept;
    int hpTextColour;
    s16 ownGaugePlace[2];
    s16 gaugeSize[2];
    s16 gaugeValues[2];
    s16 secondValues[2];
    int gaugeColour;

    ownGaugePlace[0] = left + 30;
    ownGaugePlace[1] = top + 66;
    gaugeSize[0] = 105;
    gaugeSize[1] = 2;
    gaugeValues[0] = characterRecords[character].hp;
    secondValues[1] = characterRecords[character].hp;
    gaugeValues[1] = characterRecords[character].maxHp;
    secondValues[0] = 0;
    gaugeColour = -0x7fff7f01;
    DrawGauge((Gauge *)ownGaugePlace, depth);
    ownGaugePlace[0] = left + 30;
    ownGaugePlace[1] = top + 88;
    gaugeSize[0] = 105;
    gaugeSize[1] = 2;
    gaugeValues[0] = characterRecords[character].mp;
    secondValues[1] = characterRecords[character].mp;
    gaugeValues[1] = characterRecords[character].maxMp;
    secondValues[0] = 0;
    gaugeColour = -0x7fff0080;
    DrawGauge((Gauge *)ownGaugePlace, depth);
    isDownKept = !characterRecords[character].hp;
    hpTextColour = (characterRecords[character].hp > characterRecords[character].maxHp / 4) + 6;
    theMpColour = (characterRecords[character].mp > characterRecords[character].maxMp / 4) + 6;
    if (characterRecords[character].statusFlags & 0x10) {
        DrawMenuText(left + 60, top + 24, sadnessLabel, 3, depth);
    }
    if (characterRecords[character].statusFlags & 0x20) {
        DrawMenuText(left + 60, top + 24, furyLabel, 3, depth);
    }
    DrawMenuText(left, top, (char *)(character * 132 + (int)&characterRecords[0].name), isDownKept ? 2 : 7, depth);
    DrawMenuSigns(left, top + 28, (u8 *)levelSigns, 5, depth);
    DrawNumber(left + 30, top + 28, characterRecords[character].level, 2, isDownKept ? 2 : 7, depth);
    DrawMenuSigns(left, top + 51, (u8 *)hpSigns, 5, depth);
    DrawNumber(left + 30, top + 49, characterRecords[character].hp, 4, isDownKept ? 2 : hpTextColour, depth);
    DrawNumber(left + 87, top + 49, characterRecords[character].maxHp, 4, isDownKept ? 2 : 7, depth);
    DrawMenuSigns(left, top + 73, (u8 *)mpSigns, 5, depth);
    DrawNumber(left + 30, top + 71, characterRecords[character].mp, 4, isDownKept ? 2 : theMpColour, depth);
    DrawNumber(left + 87, top + 71, characterRecords[character].maxMp, 4, isDownKept ? 2 : 7, depth);
    DrawMenuSprite(left + 79, top + 71, 216, 0, 4, 8, 1, 0, 0, depth);
    DrawMenuSprite(left + 79, top + 49, 216, 0, 4, 8, 1, 0, 0, depth);
}

/* WHAT IT DOES: Draws name, level, hit points and magic points of any character on the 320 by
 *      240 screen.
 * HOW: Two thin gauges for the points, then the name, the level and the points now and at most.
 *      All is in red when the hit points are 0; the points now have another colour at a quarter
 *      of the most or less. Sadness and Fury are written beside the level.
 * Entry: x, y, number of the character, depth.
 * Exit: nothing. */
/* @implements 0x006BC03E ff7 DrawCharacterSummaryLow */
void DrawCharacterSummaryLow(int left, int top, int character, int depth)
{
    int theMpColour;
    int isDownKept;
    int hpTextColour;
    s16 ownGaugePlace[2];
    s16 gaugeSize[2];
    s16 gaugeValues[2];
    s16 secondValues[2];
    int gaugeColour;

    ownGaugePlace[0] = left + 15;
    ownGaugePlace[1] = top + 33;
    gaugeSize[0] = 53;
    gaugeSize[1] = 1;
    gaugeValues[0] = characterRecords[character].hp;
    secondValues[1] = characterRecords[character].hp;
    gaugeValues[1] = characterRecords[character].maxHp;
    secondValues[0] = 0;
    gaugeColour = -0x7fff7f01;
    DrawGaugeLow((GaugeLow *)ownGaugePlace, depth);
    ownGaugePlace[0] = left + 15;
    ownGaugePlace[1] = top + 44;
    gaugeSize[0] = 53;
    gaugeSize[1] = 1;
    gaugeValues[0] = characterRecords[character].mp;
    secondValues[1] = characterRecords[character].mp;
    gaugeValues[1] = characterRecords[character].maxMp;
    secondValues[0] = 0;
    gaugeColour = -0x7fff0080;
    DrawGaugeLow((GaugeLow *)ownGaugePlace, depth);
    isDownKept = !characterRecords[character].hp;
    hpTextColour = (characterRecords[character].hp > characterRecords[character].maxHp / 4) + 6;
    theMpColour = (characterRecords[character].mp > characterRecords[character].maxMp / 4) + 6;
    if (characterRecords[character].statusFlags & 0x10) {
        DrawMenuTextLow(left + 30, top + 12, sadnessLabel, 3, depth);
    }
    if (characterRecords[character].statusFlags & 0x20) {
        DrawMenuTextLow(left + 30, top + 12, furyLabel, 3, depth);
    }
    DrawMenuTextLow(left, top, (char *)(character * 132 + (int)&characterRecords[0].name), isDownKept ? 2 : 7, depth);
    DrawMenuSignsLow(left, top + 14, (u8 *)levelSigns, 5, depth);
    DrawNumberLow(left + 15, top + 14, characterRecords[character].level, 2, isDownKept ? 2 : 7, depth);
    DrawMenuSignsLow(left, top + 26, (u8 *)hpSigns, 5, depth);
    DrawNumberLow(left + 15, top + 25, characterRecords[character].hp, 4, isDownKept ? 2 : hpTextColour, depth);
    DrawNumberLow(left + 44, top + 25, characterRecords[character].maxHp, 4, isDownKept ? 2 : 7, depth);
    DrawMenuSignsLow(left, top + 37, (u8 *)mpSigns, 5, depth);
    DrawNumberLow(left + 15, top + 36, characterRecords[character].mp, 4, isDownKept ? 2 : theMpColour, depth);
    DrawNumberLow(left + 44, top + 36, characterRecords[character].maxMp, 4, isDownKept ? 2 : 7, depth);
    DrawMenuSpriteLow(left + 40, top + 36, 216, 0, 4, 8, 1, 0, 0, depth);
    DrawMenuSpriteLow(left + 40, top + 25, 216, 0, 4, 8, 1, 0, 0, depth);
}

/* WHAT IT DOES: Draws name, level, hit points and magic points of a party member on the 640 by
 *      480 screen.
 * HOW: Two thin gauges for the points, then the name, the level and the points now and at most.
 *      All is in red when the hit points are 0; the points now have another colour at a quarter
 *      of the most or less. The points come from the member's battle values, so they have the
 *      bonuses of materia.
 * Entry: x, y, party place, depth.
 * Exit: nothing. */
/* @implements 0x006BC462 ff7 DrawMemberSummary */
void DrawMemberSummary(int left, int top, int member, int depth)
{
    int recordHere;
    int theMpColour;
    int isDownKept;
    int hpTextColour;
    s16 ownGaugePlace[2];
    s16 gaugeSize[2];
    s16 gaugeValues[2];
    s16 secondValues[2];
    int gaugeColour;

    recordHere = characterRecordNumbers[partyMembers[member]];
    ownGaugePlace[0] = left + 30;
    ownGaugePlace[1] = top + 66;
    gaugeSize[0] = 105;
    gaugeSize[1] = 2;
    gaugeValues[0] = memberStats[member].hp;
    secondValues[1] = memberStats[member].hp;
    gaugeValues[1] = memberStats[member].maxHp;
    secondValues[0] = 0;
    gaugeColour = -0x7fff7f01;
    DrawGauge((Gauge *)ownGaugePlace, depth);
    ownGaugePlace[0] = left + 30;
    ownGaugePlace[1] = top + 88;
    gaugeSize[0] = 105;
    gaugeSize[1] = 2;
    gaugeValues[0] = memberStats[member].mp;
    secondValues[1] = memberStats[member].mp;
    gaugeValues[1] = memberStats[member].maxMp;
    secondValues[0] = 0;
    gaugeColour = -0x7fff0080;
    DrawGauge((Gauge *)ownGaugePlace, depth);
    isDownKept = !memberStats[member].hp;
    hpTextColour = (memberStats[member].hp > memberStats[member].maxHp / 4) + 6;
    theMpColour = (memberStats[member].mp > memberStats[member].maxMp / 4) + 6;
    DrawMenuText(left, top, (char *)(recordHere * 132 + (int)&characterRecords[0].name), isDownKept ? 2 : 7, depth);
    DrawMenuSigns(left, top + 29, (u8 *)levelSigns, 5, depth);
    DrawNumber(left + 30, top + 29, characterRecords[recordHere].level, 2, isDownKept ? 2 : 7, depth);
    DrawMenuSigns(left, top + 51, (u8 *)hpSigns, 5, depth);
    DrawNumber(left + 30, top + 49, memberStats[member].hp, 4, isDownKept ? 2 : hpTextColour, depth);
    DrawNumber(left + 87, top + 49, memberStats[member].maxHp, 4, isDownKept ? 2 : 7, depth);
    DrawMenuSigns(left, top + 73, (u8 *)mpSigns, 5, depth);
    DrawNumber(left + 30, top + 71, memberStats[member].mp, 4, isDownKept ? 2 : theMpColour, depth);
    DrawNumber(left + 87, top + 71, memberStats[member].maxMp, 4, isDownKept ? 2 : 7, depth);
    DrawMenuSprite(left + 79, top + 71, 216, 0, 4, 8, 1, 0, 0, depth);
    DrawMenuSprite(left + 79, top + 49, 216, 0, 4, 8, 1, 0, 0, depth);
    if (characterRecords[recordHere].statusFlags & 0x10) {
        DrawMenuText(left + 60, top + 25, sadnessLabel, 3, depth);
    }
    if (characterRecords[recordHere].statusFlags & 0x20) {
        DrawMenuText(left + 60, top + 25, furyLabel, 3, depth);
    }
}

/* WHAT IT DOES: Draws name, level, hit points and magic points of a party member on the 320 by
 *      240 screen.
 * HOW: Two thin gauges for the points, then the name, the level and the points now and at most.
 *      All is in red when the hit points are 0; the points now have another colour at a quarter
 *      of the most or less. The points come from the member's battle values, so they have the
 *      bonuses of materia.
 * Entry: x, y, party place, depth.
 * Exit: nothing. */
/* @implements 0x006BC888 ff7 DrawMemberSummaryLow */
void DrawMemberSummaryLow(int left, int top, int member, int depth)
{
    int recordHere;
    int theMpColour;
    int isDownKept;
    int hpTextColour;
    s16 ownGaugePlace[2];
    s16 gaugeSize[2];
    s16 gaugeValues[2];
    s16 secondValues[2];
    int gaugeColour;

    recordHere = characterRecordNumbers[partyMembers[member]];
    ownGaugePlace[0] = left + 15;
    ownGaugePlace[1] = top + 33;
    gaugeSize[0] = 53;
    gaugeSize[1] = 1;
    gaugeValues[0] = memberStats[member].hp;
    secondValues[1] = memberStats[member].hp;
    gaugeValues[1] = memberStats[member].maxHp;
    secondValues[0] = 0;
    gaugeColour = -0x7fff7f01;
    DrawGaugeLow((GaugeLow *)ownGaugePlace, depth);
    ownGaugePlace[0] = left + 15;
    ownGaugePlace[1] = top + 44;
    gaugeSize[0] = 53;
    gaugeSize[1] = 1;
    gaugeValues[0] = memberStats[member].mp;
    secondValues[1] = memberStats[member].mp;
    gaugeValues[1] = memberStats[member].maxMp;
    secondValues[0] = 0;
    gaugeColour = -0x7fff0080;
    DrawGaugeLow((GaugeLow *)ownGaugePlace, depth);
    isDownKept = !memberStats[member].hp;
    hpTextColour = (memberStats[member].hp > memberStats[member].maxHp / 4) + 6;
    theMpColour = (memberStats[member].mp > memberStats[member].maxMp / 4) + 6;
    DrawMenuTextLow(left, top, (char *)(recordHere * 132 + (int)&characterRecords[0].name), isDownKept ? 2 : 7, depth);
    DrawMenuSignsLow(left, top + 15, (u8 *)levelSigns, 5, depth);
    DrawNumberLow(left + 15, top + 15, characterRecords[recordHere].level, 2, isDownKept ? 2 : 7, depth);
    DrawMenuSignsLow(left, top + 26, (u8 *)hpSigns, 5, depth);
    DrawNumberLow(left + 15, top + 25, memberStats[member].hp, 4, isDownKept ? 2 : hpTextColour, depth);
    DrawNumberLow(left + 44, top + 25, memberStats[member].maxHp, 4, isDownKept ? 2 : 7, depth);
    DrawMenuSignsLow(left, top + 37, (u8 *)mpSigns, 5, depth);
    DrawNumberLow(left + 15, top + 36, memberStats[member].mp, 4, isDownKept ? 2 : theMpColour, depth);
    DrawNumberLow(left + 44, top + 36, memberStats[member].maxMp, 4, isDownKept ? 2 : 7, depth);
    DrawMenuSpriteLow(left + 40, top + 36, 216, 0, 4, 8, 1, 0, 0, depth);
    DrawMenuSpriteLow(left + 40, top + 25, 216, 0, 4, 8, 1, 0, 0, depth);
    if (characterRecords[recordHere].statusFlags & 0x10) {
        DrawMenuTextLow(left + 30, top + 13, sadnessLabel, 3, depth);
    }
    if (characterRecords[recordHere].statusFlags & 0x20) {
        DrawMenuTextLow(left + 30, top + 13, furyLabel, 3, depth);
    }
}

/* WHAT IT DOES: Makes another screen of the main menu the current one.
 * HOW: Keeps the number of the screen before it, which is drawn on while the picture goes dark.
 * Entry: number of the screen, 0 for the main menu.
 * Exit: nothing. */
/* @implements 0x006BCCAE ff7 SetMenuScreen */
void SetMenuScreen(int screenNumber)
{
    previousMenuScreen = currentMenuScreen;
    currentMenuScreen = screenNumber;
}

/* WHAT IT DOES: Gives the name of a piece of materia.
 * HOW: Text group 13 of the kernel.
 * Entry: kind of the materia.
 * Exit: the text. */
/* @implements 0x006BCCC6 ff7 GetMateriaName */
GameText *GetMateriaName(int materiaKind)
{
    return GetKernelText(13, materiaKind, 8);
}

/* WHAT IT DOES: Gives the name of an item, weapon, armour or accessory.
 * HOW: Text group 4 of the kernel.
 * Entry: number of the item.
 * Exit: the text. */
/* @implements 0x006BCCDB ff7 GetItemName */
GameText *GetItemName(int itemNumber)
{
    return GetKernelText(4, itemNumber, 8);
}

/* WHAT IT DOES: Runs the screen with the gil and the items won in a battle for one frame, on
 *      the 640 by 480 screen.
 * HOW: The picture comes out of black. The gil runs over to the party one by one, with a sound
 *      every second pair of frames, and all at once when the screen is left. With items there
 *      are six choices: 0 takes everything, 1 to 4 pick or put back an item, 5 leaves; empty
 *      places are jumped over. At choice 5 a button starts the way back to black. Without items
 *      only the gil is shown.
 * Entry: nothing.
 * Exit: nothing; the items the player wants are marked, and the step of the results goes on. */
/* @implements 0x006BCCF0 ff7 RunSpoilsScreen */
void RunSpoilsScreen(void)
{
    s16 oldChoiceUsed;
    int itemPlaces;
    int curUnused;
    s16 handY;
    s16 i;
    s16 handX;
    s16 choiceMove;
    int unused[3];
    int window[2];

    itemPlaces = (int)&battleItems[0].item;
    if (battleResultStep == 2 && ((IsMenuButtonRepeated(0x800) || IsMenuButtonRepeated(32)) && (!spoilsFade && spoilsChoice == 5))) {
        PlaySoundEffect(1);
        if (battleGil) {
            partyGil += battleGil;
            battleGil = 0;
        }
        battleResultStep = 3;
        spoilsFadeStep = 0 - spoilsFadeStep;
    }
    spoilsFade += spoilsFadeStep;
    if (spoilsFade <= 0 && battleResultStep != 3) {
        battleResultStep = 2;
        spoilsFade = 0;
        if (expScreenLeft) {
            expScreenLeft = 0;
        }
        if (spoilsHaveItems) {
            oldChoiceUsed = spoilsChoice;
            if (IsMenuInputRepeated(0x1000, 1)) {
                PlaySoundEffect(1);
                spoilsChoice--;
                if (spoilsChoice < 0) {
                    spoilsChoice = 5;
                }
            } else {
                if (IsMenuInputRepeated(0x4000, 2)) {
                    PlaySoundEffect(1);
                    spoilsChoice++;
                    spoilsChoice %= 6;
                }
            }
            choiceMove = spoilsChoice - oldChoiceUsed;
            if (spoilsChoice && spoilsChoice != 5) {
                while (1) {
                    if (wonItems[spoilsChoice - 1].item != -1) {
                        break;
                    }
                    spoilsChoice += choiceMove;
                    if (!spoilsChoice || spoilsChoice == 5) {
                        break;
                    }
                }
            }
            if (AreButtonsPressed(0x800) || AreButtonsPressed(32)) {
                if (!spoilsChoice) {
                    PlaySoundEffect(1);
                    for (i = 0; i < 4; i++) {
                        wonItems[i].isTaken = 1;
                    }
                    spoilsChoice = 5;
                } else if (spoilsChoice && spoilsChoice != 5) {
                    PlaySoundEffect(1);
                    wonItems[spoilsChoice - 1].isTaken ^= 1;
                }
            }
        }
        if (battleGil) {
            battleGil--;
            partyGil++;
            if (battleResultFrames & 2) {
                PlaySoundOnChannel(64, 44, 1);
            }
        }
    } else {
        if (spoilsFade > 255 && battleResultStep == 3) {
            spoilsFade = 255;
            battleResultStep = 4;
        }
        DrawMenuCover(spoilsFade, 0x3e4ccccd);
    }
    DrawMenuSprite(591, 86, 248, 16, 8, 8, 7, 0, 0, 0x3ecccccd);
    DrawNumber(470, 86, partyGil, 10, 7, 0x3ecccccd);
    DrawMenuSprite(281, 86, 248, 16, 8, 8, 7, 0, 0, 0x3e99999a);
    DrawNumber(196, 86, battleGil, 7, 7, 0x3e99999a);
    if (spoilsHaveItems) {
        if (!spoilsChoice) {
            handX = 0;
            handY = spoilsTakeAllHandY;
        } else if (spoilsChoice == 5) {
            handX = 0;
            handY = spoilsExitHandY;
        } else {
            handX = 33;
            handY = spoilsItemHandY + (spoilsChoice - 1) * 67;
        }
        DrawMenuHand(handX, handY, 0x3e4dd2f2);
        for (i = 0; i < 4; i++) {
            if (wonItems[i].item != -1) {
                DrawNumber(305, i * 67 + 178, wonItems[i].count, 2, wonItems[i].isTaken ? 0 : 7, 0x3e4ccccd);
                if (wonItems[i].isTaken) {
                    DrawNumber(598, i * 67 + 178, wonItems[i].count, 2, 7, 0x3e99999a);
                }
            }
        }
    }
    DrawMenuText(53, 81, (char *)GetKernelText(8, 24, 8), 7, 0x3e4ccccd);
    DrawMenuText(378, 81, (char *)GetKernelText(8, 25, 8), 7, 0x3e4ccccd);
    if (spoilsHaveItems) {
        DrawMenuText(27, 26, (char *)GetKernelText(8, 21, 8), 7, 0x3e4ccccd);
        DrawMenuText(50, 133, (char *)GetKernelText(8, 26, 8), 7, 0x3e4ccccd);
        DrawMenuText(365, 133, (char *)GetKernelText(8, 28, 8), 7, 0x3e4ccccd);
        DrawMenuText(50, 433, (char *)GetKernelText(8, 27, 8), 7, 0x3e4ccccd);
        for (i = 0; i < 4; i++) {
            if (wonItems[i].item != -1) {
                DrawMenuText(95, i * 67 + 178, (char *)GetKernelText(4, wonItems[i].item, 8), wonItems[i].isTaken ? 0 : 7, 0x3e4ccccd);
                if (wonItems[i].isTaken) {
                    DrawMenuText(418, i * 67 + 178, (char *)GetKernelText(4, wonItems[i].item, 8), 7, 0x3e4ccccd);
                }
            }
        }
    } else {
        DrawMenuText(27, 26, (char *)GetKernelText(8, 22, 8), 7, 0x3e4ccccd);
        DrawMenuText(40, 133, (char *)GetKernelText(8, 29, 8), 7, 0x3e4ccccd);
    }
    SetMenuRect((MenuRects *)window, 0, 0, 640, 69);
    DrawMenuWindow((MenuRects *)window, 0.3f);
    SetMenuRect((MenuRects *)window, 0, 69, 352, 51);
    DrawMenuWindow((MenuRects *)window, 0.3f);
    SetMenuRect((MenuRects *)window, 282, 69, 358, 51);
    DrawMenuWindow((MenuRects *)window, 0.4f);
    if (spoilsHaveItems) {
        SetMenuRect((MenuRects *)window, 0, 120, 352, 360);
        DrawMenuWindow((MenuRects *)window, 0.201f);
        SetMenuRect((MenuRects *)window, 282, 120, 358, 360);
        DrawMenuWindow((MenuRects *)window, 0.301f);
    } else {
        SetMenuRect((MenuRects *)window, 0, 120, 640, 360);
        DrawMenuWindow((MenuRects *)window, 0.201f);
    }
}

/* WHAT IT DOES: Runs the screen with the gil and the items won in a battle for one frame, on
 *      the 320 by 240 screen.
 * HOW: The picture comes out of black. The gil runs over to the party one by one, with a sound
 *      every second pair of frames, and all at once when the screen is left. With items there
 *      are six choices: 0 takes everything, 1 to 4 pick or put back an item, 5 leaves; empty
 *      places are jumped over. At choice 5 a button starts the way back to black. Without items
 *      only the gil is shown.
 * Entry: nothing.
 * Exit: nothing; the items the player wants are marked, and the step of the results goes on. */
/* @implements 0x006BD50C ff7 RunSpoilsScreenLow */
void RunSpoilsScreenLow(void)
{
    s16 oldChoiceUsed;
    int itemPlaces;
    int curUnused;
    s16 handY;
    s16 i;
    s16 handX;
    s16 choiceMove;
    int unused[3];
    int window[2];

    itemPlaces = (int)&battleItems[0].item;
    if (battleResultStep == 2 && ((IsMenuButtonRepeated(0x800) || IsMenuButtonRepeated(32)) && (!spoilsFade && spoilsChoice == 5))) {
        PlaySoundEffect(1);
        if (battleGil) {
            partyGil += battleGil;
            battleGil = 0;
        }
        battleResultStep = 3;
        spoilsFadeStep = 0 - spoilsFadeStep;
    }
    spoilsFade += spoilsFadeStep;
    if (spoilsFade <= 0 && battleResultStep != 3) {
        battleResultStep = 2;
        spoilsFade = 0;
        if (expScreenLeft) {
            expScreenLeft = 0;
        }
        if (spoilsHaveItems) {
            oldChoiceUsed = spoilsChoice;
            if (IsMenuInputRepeated(0x1000, 1)) {
                PlaySoundEffect(1);
                spoilsChoice--;
                if (spoilsChoice < 0) {
                    spoilsChoice = 5;
                }
            } else {
                if (IsMenuInputRepeated(0x4000, 2)) {
                    PlaySoundEffect(1);
                    spoilsChoice++;
                    spoilsChoice %= 6;
                }
            }
            choiceMove = spoilsChoice - oldChoiceUsed;
            if (spoilsChoice && spoilsChoice != 5) {
                while (1) {
                    if (wonItems[spoilsChoice - 1].item != -1) {
                        break;
                    }
                    spoilsChoice += choiceMove;
                    if (!spoilsChoice || spoilsChoice == 5) {
                        break;
                    }
                }
            }
            if (AreButtonsPressed(0x800) || AreButtonsPressed(32)) {
                if (!spoilsChoice) {
                    PlaySoundEffect(1);
                    for (i = 0; i < 4; i++) {
                        wonItems[i].isTaken = 1;
                    }
                    spoilsChoice = 5;
                } else if (spoilsChoice && spoilsChoice != 5) {
                    PlaySoundEffect(1);
                    wonItems[spoilsChoice - 1].isTaken ^= 1;
                }
            }
        }
        if (battleGil) {
            battleGil--;
            partyGil++;
            if (battleResultFrames & 2) {
                PlaySoundOnChannel(64, 44, 1);
            }
        }
    } else {
        if (spoilsFade > 255 && battleResultStep == 3) {
            spoilsFade = 255;
            battleResultStep = 4;
        }
        DrawMenuCover(spoilsFade, 0x3e4ccccd);
    }
    DrawMenuSpriteLow(296, 43, 248, 16, 8, 8, 7, 0, 0, 0x3ecccccd);
    DrawNumberLow(235, 43, partyGil, 10, 7, 0x3ecccccd);
    DrawMenuSpriteLow(141, 43, 248, 16, 8, 8, 7, 0, 0, 0x3e99999a);
    DrawNumberLow(98, 43, battleGil, 7, 7, 0x3e99999a);
    if (spoilsHaveItems) {
        if (!spoilsChoice) {
            handX = 0;
            handY = spoilsTakeAllHandYLow;
        } else if (spoilsChoice == 5) {
            handX = 0;
            handY = spoilsExitHandYLow;
        } else {
            handX = 17;
            handY = spoilsItemHandYLow + (spoilsChoice - 1) * 34;
        }
        DrawMenuHandLow(handX, handY, 0x3e4dd2f2);
        for (i = 0; i < 4; i++) {
            if (wonItems[i].item != -1) {
                DrawNumberLow(153, i * 34 + 89, wonItems[i].count, 2, wonItems[i].isTaken ? 0 : 7, 0x3e4ccccd);
                if (wonItems[i].isTaken) {
                    DrawNumberLow(300, i * 34 + 89, wonItems[i].count, 2, 7, 0x3e99999a);
                }
            }
        }
    }
    DrawMenuTextLow(27, 42, (char *)GetKernelText(8, 24, 8), 7, 0x3e4ccccd);
    DrawMenuTextLow(189, 42, (char *)GetKernelText(8, 25, 8), 7, 0x3e4ccccd);
    if (spoilsHaveItems) {
        DrawMenuTextLow(14, 13, (char *)GetKernelText(8, 21, 8), 7, 0x3e4ccccd);
        DrawMenuTextLow(25, 67, (char *)GetKernelText(8, 26, 8), 7, 0x3e4ccccd);
        DrawMenuTextLow(183, 67, (char *)GetKernelText(8, 28, 8), 7, 0x3e4ccccd);
        DrawMenuTextLow(25, 217, (char *)GetKernelText(8, 27, 8), 7, 0x3e4ccccd);
        for (i = 0; i < 4; i++) {
            if (wonItems[i].item != -1) {
                DrawMenuTextLow(48, i * 34 + 89, (char *)GetKernelText(4, wonItems[i].item, 8), wonItems[i].isTaken ? 0 : 7, 0x3e4ccccd);
                if (wonItems[i].isTaken) {
                    DrawMenuTextLow(209, i * 34 + 89, (char *)GetKernelText(4, wonItems[i].item, 8), 7, 0x3e4ccccd);
                }
            }
        }
    } else {
        DrawMenuTextLow(14, 13, (char *)GetKernelText(8, 22, 8), 7, 0x3e4ccccd);
        DrawMenuTextLow(20, 67, (char *)GetKernelText(8, 29, 8), 7, 0x3e4ccccd);
    }
    SetMenuRect((MenuRects *)window, 0, 0, 320, 35);
    DrawMenuWindowLow((MenuRects *)window, 0.3f);
    SetMenuRect((MenuRects *)window, 0, 35, 176, 26);
    DrawMenuWindowLow((MenuRects *)window, 0.3f);
    SetMenuRect((MenuRects *)window, 141, 35, 179, 26);
    DrawMenuWindowLow((MenuRects *)window, 0.4f);
    if (spoilsHaveItems) {
        SetMenuRect((MenuRects *)window, 0, 60, 176, 180);
        DrawMenuWindowLow((MenuRects *)window, 0.201f);
        SetMenuRect((MenuRects *)window, 141, 60, 179, 180);
        DrawMenuWindowLow((MenuRects *)window, 0.301f);
    } else {
        SetMenuRect((MenuRects *)window, 0, 60, 320, 180);
        DrawMenuWindowLow((MenuRects *)window, 0.201f);
    }
}

/* WHAT IT DOES: Runs the screen with the experience and AP won in a battle for one frame, on
 *      the 640 by 480 screen.
 * HOW: Before the first button only the values stand there. Then the experience runs into the
 *      gauges, and another button hands out all the rest at once. New pieces of materia are
 *      announced one after the other for 150 frames, a new level, a piece of materia with a new
 *      level and a new limit break for 80 frames each; a materia message comes before the one
 *      for a limit. A button after everything is handed out starts the change to the spoils.
 *      Both cases of the test for the slot of the weapon or the armour do the same, as the
 *      slots follow each other in the record.
 * Entry: nothing.
 * Exit: nothing; the gauges, messages and the step of the results go on. */
/* @implements 0x006BDD14 ff7 RunExpScreen */
void RunExpScreen(void)
{
    int apLeft;
    int theMateriaKind;
    s16 rowY;
    int unusedWord;
    u8 myCharacterRecord;
    s16 member;
    int notUsed[2];
    int myWindow[2];
    int expWindowYNow;
    int is_paying_kept;
    int titleY;
    int expLeft;
    u8 colour;
    int titleX;
    int apTop;

    if (expPayStarted) {
        is_paying_kept = StepExpGauges(AreButtonsPressed(-1));
    }
    titleX = 0;
    titleY = 69 - menuSlide * 69 / 20;
    expLeft = 294 - menuSlide * 294 / 20;
    expWindowYNow = 69;
    apLeft = menuSlide * 282 / 20;
    apTop = 69;
    if (expPayStarted) {
        if (!bornMateriaTime && bornMateriaShown < bornMateriaCount) {
            PlaySoundOnChannel(64, 481, 2);
            bornMateriaTime = 150;
            bornMateriaKind = bornMateriaKinds[bornMateriaShown];
            bornMateriaShown++;
        }
        if (bornMateriaTime) {
            DrawMateriaBornBox(216, titleY + 26);
            bornMateriaTime--;
        }
    }
    DrawMenuSprite(expLeft + 281, expWindowYNow + 19, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    DrawNumber(expLeft + 173, expWindowYNow + 17, battleExp, 9, 7, 0x3dced917);
    DrawMenuSprite(apLeft + 281, apTop + 19, 248, 8, 8, 8, 7, 0, 0, 0x3de76c8b);
    DrawNumber(apLeft + 173, apTop + 17, battleAp, 9, 7, 0x3de76c8b);
    DrawMenuText(titleX + 27, titleY + 26, (char *)GetKernelText(8, 16, 8), 7, 0x3dcccccd);
    DrawMenuText(expLeft + 57, expWindowYNow + 13, (char *)GetKernelText(8, 19, 8), 7, 0x3dced917);
    DrawMenuText(apLeft + 120, apTop + 13, (char *)GetKernelText(8, 20, 8), 7, 0x3de76c8b);
    SetMenuRect((MenuRects *)myWindow, titleX, titleY, 640, 69);
    DrawMenuWindow((MenuRects *)myWindow, 0.101f);
    SetMenuRect((MenuRects *)myWindow, expLeft, expWindowYNow, 352, 51);
    DrawMenuWindow((MenuRects *)myWindow, 0.101f);
    SetMenuRect((MenuRects *)myWindow, apLeft, apTop, 358, 51);
    DrawMenuWindow((MenuRects *)myWindow, 0.113f);
    for (member = 0; member < 3; member++) {
        myCharacterRecord = characterRecordNumbers[partyMembers[member]];
        rowY = (member * 120 + 120) * menuSlide / 20;
        if (partyMembers[member] != 255 && battleResults[member].level) {
            if (memberResultSteps[member].shownLevel != battleResults[member].level) {
                PlaySoundEffect(384);
                memberResultSteps[member].levelMessageTime = 80;
            }
            if (memberResultSteps[member].levelMessageTime) {
                DrawLevelUpBox(58, rowY + 64);
                memberResultSteps[member].levelMessageTime--;
            }
            memberResultSteps[member].shownLevel = battleResults[member].level;
            if (expPayStarted) {
                if (!memberResultSteps[member].materiaMessageTime) {
                    while (memberResultSteps[member].materiaSlotsChecked != 16) {
                        if (!(raisedMateria[member] & 1 << memberResultSteps[member].materiaSlotsChecked)) {
                            memberResultSteps[member].materiaSlotsChecked++;
                            continue;
                        }
                        PlaySoundOnChannel(64, 481, 2);
                        memberResultSteps[member].materiaMessageTime = 80;
                        raisedMateria[member] &= ~(1 << memberResultSteps[member].materiaSlotsChecked);
                        memberResultSteps[member].materiaSlotsChecked++;
                        break;
                    }
                }
                if (!memberResultSteps[member].limitMessageTime && !memberResultSteps[member].materiaMessageTime) {
                    while (memberResultSteps[member].limitsChecked != 10) {
                        if (!(battleResults[member].limitsLearned & 1 << memberResultSteps[member].limitsChecked)) {
                            memberResultSteps[member].limitsChecked++;
                            continue;
                        }
                        PlaySoundOnChannel(64, 481, 2);
                        memberResultSteps[member].limitMessageTime = 80;
                        memberResultSteps[member].limitsChecked++;
                        break;
                    }
                }
            }
            if (memberResultSteps[member].materiaMessageTime) {
                if (memberResultSteps[member].materiaSlotsChecked - 1 < 8) {
                    theMateriaKind = *(int *)((char *)characterRecords + myCharacterRecord * 132 + memberResultSteps[member].materiaSlotsChecked * 4 + 60) & 0xff;
                } else {
                    theMateriaKind = *(int *)((char *)characterRecords + myCharacterRecord * 132 + memberResultSteps[member].materiaSlotsChecked * 4 + 60) & 0xff;
                }
                DrawMateriaLevelBox(251, rowY + 9, theMateriaKind);
                memberResultSteps[member].materiaMessageTime--;
            }
            if (memberResultSteps[member].limitMessageTime) {
                DrawLimitLearnedBox(251, rowY + 9, member, memberResultSteps[member].limitsChecked - 1);
                memberResultSteps[member].limitMessageTime--;
            }
            *(s16 *)&colour = !memberStats[member].hp ? 2 : (memberStats[member].hp >= memberStats[member].maxHp / 4) + 6;
            DrawMenuText(377, rowY + 19, (char *)GetKernelText(8, 9, 8), colour, 0x3dcd013b);
            DrawMenuText(178, rowY + 73, (char *)GetKernelText(8, 43, 8), colour, 0x3dcd013b);
            DrawMenuText(307, rowY + 73, (char *)GetKernelText(8, 44, 8), colour, 0x3dcd013b);
            DrawMenuText(141, rowY + 24, (char *)(myCharacterRecord * 132 + (int)&characterRecords[0].name), colour, 0);
            DrawShadedBar(448, rowY + 52, battleResults[member].gaugeWidth * 2, 11, -0x6f7fdfe0, 0x3dcd013b);
            DrawMenuSprite(448, rowY + 51, 136, 8, 64, 8, 7, 0, 0, 0x3dcf0d84);
            DrawMenuSprite(570, rowY + 28, 248, 8, 8, 8, *(s16 *)&colour, 0, 0, 0x3dcd013b);
            DrawMenuSprite(570, rowY + 79, 248, 8, 8, 8, *(s16 *)&colour, 0, 0, 0x3dcd013b);
            DrawNumber(450, rowY + 26, battleResults[member].exp, 10, colour, 0x3dcd013b);
            DrawNumber(450, rowY + 77, battleResults[member].expToNext, 10, colour, 0x3dcd013b);
            DrawNumber(240, rowY + 77, battleResults[member].level, 2, colour, 0x3dcd013b);
            DrawPartyPortrait(35, rowY + 9, member, 0x3dcccccd);
        }
        SetMenuRect((MenuRects *)myWindow, 0, rowY, 640, 120);
        DrawMenuWindow((MenuRects *)myWindow, 0.101f);
    }
    if (menuSlide == 20 && (expPayStarted && (AreButtonsPressed(-1) && !is_paying_kept))) {
        expScreenLeft = 1;
        menuSlideStep = 0 - menuSlideStep;
        spoilsFadeStep = 0xfffa;
        battleResultStep = 1;
        spoilsFade = 255;
    }
    menuSlide += menuSlideStep;
    if (!battleResultStep && (menuSlide < 20 && (menuSlide = 20, AreButtonsPressed(-1)))) {
        expPayStarted = 1;
        for (member = 0; member < 4; member++) {
            wonItems[member].isTaken = 0;
        }
    }
    if (menuSlide > 100) {
        menuSlide = 100;
    }
    if (expPayStarted && (is_paying_kept && battleResultFrames & 2)) {
        PlaySoundOnChannel(64, 45, 1);
    }
}

/* WHAT IT DOES: Draws the small window that says a party member rose a level, on the 640 by 480
 *      screen.
 * HOW: One text in colour 6 and its window.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006BE7B1 ff7 DrawLevelUpBox */
void DrawLevelUpBox(int left, int top)
{
    int window[2];

    DrawMenuText(left + 13, top + 13, levelUpText, 6, 0);
    SetMenuRect((MenuRects *)window, left, top, 128, 43);
    DrawMenuWindow((MenuRects *)window, 0.0f);
}

/* WHAT IT DOES: Draws the small window that says a piece of materia rose a level, on the 640 by
 *      480 screen.
 * HOW: The ball in the colour of its kind, the name and the words for a new level.
 * Entry: x, y, kind of the materia.
 * Exit: nothing. */
/* @implements 0x006BE803 ff7 DrawMateriaLevelBox */
void DrawMateriaLevelBox(int left, int top, int materiaKind)
{
    int unused[4];
    int window[2];
    int ballColour;

    ballColour = GetMateriaColour(materiaKind);
    DrawMenuSprite(left + 13, top + 11, 128, 32, 16, 16, ballColour, 0, 0, 0);
    DrawMenuText(left + 40, top + 11, (char *)GetMateriaName(materiaKind), 7, 0);
    DrawMenuText(left + 93, top + 39, levelUpText, 6, 0);
    SetMenuRect((MenuRects *)window, left, top, 208, 69);
    DrawMenuWindow((MenuRects *)window, 0.0f);
}

/* WHAT IT DOES: Draws the small window that says a new piece of materia was born, on the 640 by
 *      480 screen.
 * HOW: The ball in the colour of its kind, the name and text 37 of the kernel.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006BE8B6 ff7 DrawMateriaBornBox */
void DrawMateriaBornBox(int left, int top)
{
    int window[2];
    int ballColour;

    ballColour = GetMateriaColour(bornMateriaKind);
    DrawMenuSprite(left + 13, top + 11, 128, 32, 16, 16, ballColour, 0, 0, 0);
    DrawMenuText(left + 53, top + 39, (char *)GetKernelText(8, 37, 8), 7, 0);
    DrawMenuText(left + 40, top + 11, (char *)GetMateriaName(bornMateriaKind), 7, 0);
    SetMenuRect((MenuRects *)window, left, top, 217, 75);
    DrawMenuWindow((MenuRects *)window, 0.0f);
}

/* WHAT IT DOES: Draws the small window that names a new limit break, on the 640 by 480 screen.
 * HOW: The name of the attack and text 36 of the kernel.
 * Entry: x, y, party place, which of the limit breaks.
 * Exit: nothing. */
/* @implements 0x006BE97B ff7 DrawLimitLearnedBox */
void DrawLimitLearnedBox(int left, int top, int member, int limitNumber)
{
    int window[2];

    DrawMenuText(left + 78, top + 39, (char *)GetKernelText(8, 36, 8), 7, 0);
    DrawMenuText(left + 13, top + 11, (char *)GetKernelText(3, GetCharacterLimitAttack(characterRecordNumbers[partyMembers[member]], limitNumber), 8), 6, 0);
    SetMenuRect((MenuRects *)window, left, top, 217, 75);
    DrawMenuWindow((MenuRects *)window, 0.0f);
}

/* WHAT IT DOES: Runs the screen with the experience and AP won in a battle for one frame, on
 *      the 320 by 240 screen.
 * HOW: Before the first button only the values stand there. Then the experience runs into the
 *      gauges, and another button hands out all the rest at once. New pieces of materia are
 *      announced one after the other for 150 frames, a new level, a piece of materia with a new
 *      level and a new limit break for 80 frames each; a materia message comes before the one
 *      for a limit. A button after everything is handed out starts the change to the spoils.
 *      Both cases of the test for the slot of the weapon or the armour do the same, as the
 *      slots follow each other in the record.
 * Entry: nothing.
 * Exit: nothing; the gauges, messages and the step of the results go on. */
/* @implements 0x006BEA1E ff7 RunExpScreenLow */
void RunExpScreenLow(void)
{
    int apLeft;
    int theMateriaKind;
    s16 rowY;
    int unusedWord;
    u8 myCharacterRecord;
    s16 member;
    int notUsed[2];
    int myWindow[2];
    int expWindowYNow;
    int is_paying_kept;
    int titleY;
    int expLeft;
    u8 colour;
    int titleX;
    int apTop;

    if (expPayStarted) {
        is_paying_kept = StepExpGauges(AreButtonsPressed(-1));
    }
    titleX = 0;
    titleY = 35 - menuSlide * 35 / 20;
    expLeft = 147 - menuSlide * 147 / 20;
    expWindowYNow = 35;
    apLeft = menuSlide * 141 / 20;
    apTop = 35;
    if (expPayStarted) {
        if (!bornMateriaTime && bornMateriaShown < bornMateriaCount) {
            PlaySoundOnChannel(64, 481, 2);
            bornMateriaTime = 150;
            bornMateriaKind = bornMateriaKinds[bornMateriaShown];
            bornMateriaShown++;
        }
        if (bornMateriaTime) {
            DrawMateriaBornBoxLow(108, titleY + 13);
            bornMateriaTime--;
        }
    }
    DrawMenuSpriteLow(expLeft + 141, expWindowYNow + 10, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    DrawNumberLow(expLeft + 87, expWindowYNow + 9, battleExp, 9, 7, 0x3dced917);
    DrawMenuSpriteLow(apLeft + 141, apTop + 10, 248, 8, 8, 8, 7, 0, 0, 0x3de76c8b);
    DrawNumberLow(apLeft + 87, apTop + 9, battleAp, 9, 7, 0x3de76c8b);
    DrawMenuTextLow(titleX + 14, titleY + 13, (char *)GetKernelText(8, 16, 8), 7, 0x3dcccccd);
    DrawMenuTextLow(expLeft + 29, expWindowYNow + 7, (char *)GetKernelText(8, 19, 8), 7, 0x3dced917);
    DrawMenuTextLow(apLeft + 60, apTop + 7, (char *)GetKernelText(8, 20, 8), 7, 0x3de76c8b);
    SetMenuRect((MenuRects *)myWindow, titleX, titleY, 320, 35);
    DrawMenuWindowLow((MenuRects *)myWindow, 0.101f);
    SetMenuRect((MenuRects *)myWindow, expLeft, expWindowYNow, 176, 26);
    DrawMenuWindowLow((MenuRects *)myWindow, 0.101f);
    SetMenuRect((MenuRects *)myWindow, apLeft, apTop, 179, 26);
    DrawMenuWindowLow((MenuRects *)myWindow, 0.113f);
    for (member = 0; member < 3; member++) {
        myCharacterRecord = characterRecordNumbers[partyMembers[member]];
        rowY = (member * 60 + 60) * menuSlide / 20;
        if (partyMembers[member] != 255 && battleResults[member].level) {
            if (memberResultSteps[member].shownLevel != battleResults[member].level) {
                PlaySoundEffect(384);
                memberResultSteps[member].levelMessageTime = 80;
            }
            if (memberResultSteps[member].levelMessageTime) {
                DrawLevelUpBoxLow(29, rowY + 32);
                memberResultSteps[member].levelMessageTime--;
            }
            memberResultSteps[member].shownLevel = battleResults[member].level;
            if (expPayStarted) {
                if (!memberResultSteps[member].materiaMessageTime) {
                    while (memberResultSteps[member].materiaSlotsChecked != 16) {
                        if (!(raisedMateria[member] & 1 << memberResultSteps[member].materiaSlotsChecked)) {
                            memberResultSteps[member].materiaSlotsChecked++;
                            continue;
                        }
                        PlaySoundOnChannel(64, 481, 2);
                        memberResultSteps[member].materiaMessageTime = 80;
                        raisedMateria[member] &= ~(1 << memberResultSteps[member].materiaSlotsChecked);
                        memberResultSteps[member].materiaSlotsChecked++;
                        break;
                    }
                }
                if (!memberResultSteps[member].limitMessageTime && !memberResultSteps[member].materiaMessageTime) {
                    while (memberResultSteps[member].limitsChecked != 10) {
                        if (!(battleResults[member].limitsLearned & 1 << memberResultSteps[member].limitsChecked)) {
                            memberResultSteps[member].limitsChecked++;
                            continue;
                        }
                        PlaySoundOnChannel(64, 481, 2);
                        memberResultSteps[member].limitMessageTime = 80;
                        memberResultSteps[member].limitsChecked++;
                        break;
                    }
                }
            }
            if (memberResultSteps[member].materiaMessageTime) {
                if (memberResultSteps[member].materiaSlotsChecked - 1 < 8) {
                    theMateriaKind = *(int *)((char *)characterRecords + myCharacterRecord * 132 + memberResultSteps[member].materiaSlotsChecked * 4 + 60) & 0xff;
                } else {
                    theMateriaKind = *(int *)((char *)characterRecords + myCharacterRecord * 132 + memberResultSteps[member].materiaSlotsChecked * 4 + 60) & 0xff;
                }
                DrawMateriaLevelBoxLow(125, rowY + 4, theMateriaKind);
                memberResultSteps[member].materiaMessageTime--;
            }
            if (memberResultSteps[member].limitMessageTime) {
                DrawLimitLearnedBoxLow(125, rowY + 4, member, memberResultSteps[member].limitsChecked - 1);
                memberResultSteps[member].limitMessageTime--;
            }
            *(s16 *)&colour = !memberStats[member].hp ? 2 : (memberStats[member].hp >= memberStats[member].maxHp / 4) + 6;
            DrawMenuTextLow(189, rowY + 10, (char *)GetKernelText(8, 9, 8), colour, 0x3dcd013b);
            DrawMenuTextLow(89, rowY + 37, (char *)GetKernelText(8, 43, 8), colour, 0x3dcd013b);
            DrawMenuTextLow(154, rowY + 37, (char *)GetKernelText(8, 44, 8), colour, 0x3dcd013b);
            DrawMenuTextLow(72, rowY + 12, (char *)(myCharacterRecord * 132 + (int)&characterRecords[0].name), colour, 0);
            DrawShadedBarLow(224, rowY + 26, battleResults[member].gaugeWidth, 6, -0x6f7fdfe0, 0x3dcd013b);
            DrawMenuSpriteLow(224, rowY + 26, 136, 8, 64, 8, 7, 0, 0, 0x3dcf0d84);
            DrawMenuSpriteLow(285, rowY + 14, 248, 8, 8, 8, *(s16 *)&colour, 0, 0, 0x3dcd013b);
            DrawMenuSpriteLow(285, rowY + 40, 248, 8, 8, 8, *(s16 *)&colour, 0, 0, 0x3dcd013b);
            DrawNumberLow(225, rowY + 13, battleResults[member].exp, 10, colour, 0x3dcd013b);
            DrawNumberLow(225, rowY + 39, battleResults[member].expToNext, 10, colour, 0x3dcd013b);
            DrawNumberLow(120, rowY + 39, battleResults[member].level, 2, colour, 0x3dcd013b);
            DrawPartyPortraitLow(18, rowY + 5, member, 0x3dcccccd);
        }
        SetMenuRect((MenuRects *)myWindow, 0, rowY, 320, 60);
        DrawMenuWindowLow((MenuRects *)myWindow, 0.101f);
    }
    if (menuSlide == 20 && (expPayStarted && (AreButtonsPressed(-1) && !is_paying_kept))) {
        expScreenLeft = 1;
        menuSlideStep = 0 - menuSlideStep;
        spoilsFadeStep = 0xfffa;
        battleResultStep = 1;
        spoilsFade = 255;
    }
    menuSlide += menuSlideStep;
    if (!battleResultStep && (menuSlide < 20 && (menuSlide = 20, AreButtonsPressed(-1)))) {
        expPayStarted = 1;
        for (member = 0; member < 4; member++) {
            wonItems[member].isTaken = 0;
        }
    }
    if (menuSlide > 100) {
        menuSlide = 100;
    }
    if (expPayStarted && (is_paying_kept && battleResultFrames & 2)) {
        PlaySoundOnChannel(64, 45, 1);
    }
}

/* WHAT IT DOES: Draws the small window that says a party member rose a level, on the 320 by 240
 *      screen.
 * HOW: One text in colour 6 and its window.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006BF4A2 ff7 DrawLevelUpBoxLow */
void DrawLevelUpBoxLow(int left, int top)
{
    int window[2];

    DrawMenuTextLow(left + 7, top + 7, levelUpText, 6, 0);
    SetMenuRect((MenuRects *)window, left, top, 64, 22);
    DrawMenuWindowLow((MenuRects *)window, 0.0f);
}

/* WHAT IT DOES: Draws the small window that says a piece of materia rose a level, on the 320 by
 *      240 screen.
 * HOW: The ball in the colour of its kind, the name and the words for a new level.
 * Entry: x, y, kind of the materia.
 * Exit: nothing. */
/* @implements 0x006BF4F1 ff7 DrawMateriaLevelBoxLow */
void DrawMateriaLevelBoxLow(int left, int top, int materiaKind)
{
    int unused[4];
    int window[2];
    int ballColour;

    ballColour = GetMateriaColour(materiaKind);
    DrawMenuSpriteLow(left + 7, top + 6, 128, 32, 16, 16, ballColour, 0, 0, 0);
    DrawMenuTextLow(left + 20, top + 6, (char *)GetMateriaName(materiaKind), 7, 0);
    DrawMenuTextLow(left + 47, top + 20, levelUpText, 6, 0);
    SetMenuRect((MenuRects *)window, left, top, 104, 35);
    DrawMenuWindowLow((MenuRects *)window, 0.0f);
}

/* WHAT IT DOES: Draws the small window that says a new piece of materia was born, on the 320 by
 *      240 screen.
 * HOW: The ball in the colour of its kind, the name and text 37 of the kernel.
 * Entry: x, y.
 * Exit: nothing. */
/* @implements 0x006BF5A1 ff7 DrawMateriaBornBoxLow */
void DrawMateriaBornBoxLow(int left, int top)
{
    int window[2];
    int ballColour;

    ballColour = GetMateriaColour(bornMateriaKind);
    DrawMenuSpriteLow(left + 7, top + 6, 128, 32, 16, 16, ballColour, 0, 0, 0);
    DrawMenuTextLow(left + 27, top + 20, (char *)GetKernelText(8, 37, 8), 7, 0);
    DrawMenuTextLow(left + 20, top + 6, (char *)GetMateriaName(bornMateriaKind), 7, 0);
    SetMenuRect((MenuRects *)window, left, top, 109, 38);
    DrawMenuWindowLow((MenuRects *)window, 0.0f);
}

/* WHAT IT DOES: Draws the small window that names a new limit break, on the 320 by 240 screen.
 * HOW: The name of the attack and text 36 of the kernel.
 * Entry: x, y, party place, which of the limit breaks.
 * Exit: nothing. */
/* @implements 0x006BF663 ff7 DrawLimitLearnedBoxLow */
void DrawLimitLearnedBoxLow(int left, int top, int member, int limitNumber)
{
    int window[2];

    DrawMenuTextLow(left + 39, top + 20, (char *)GetKernelText(8, 36, 8), 7, 0);
    DrawMenuTextLow(left + 7, top + 6, (char *)GetKernelText(3, GetCharacterLimitAttack(characterRecordNumbers[partyMembers[member]], limitNumber), 8), 6, 0);
    SetMenuRect((MenuRects *)window, left, top, 109, 38);
    DrawMenuWindowLow((MenuRects *)window, 0.0f);
}

/* WHAT IT DOES: Runs the screens after a battle for one frame: first the experience, then the
 *      spoils.
 * HOW: A step number chooses what is drawn, for the 640 by 480 or the 320 by 240 screen. In
 *      step 1 both screens run, so that the experience slides out over the dark. In step 5 the
 *      items won go to the party and the menu is finished.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006BF703 ff7 RunBattleResults */
void RunBattleResults(void)
{
    if (!battleResultsShown) {
        battleResultsShown = 1;
    }
    menuTitleNumber ^= 1;
    if (battleResultStep == 5) {
        resultsEndFlag = 255;
        TakeResultItems();
        screenChangeStep = 0;
        battleResultsDone = 1;
    }
    if (isLowResolution != 1) {
        switch (battleResultStep) {
        case 0:
            RunExpScreen();
            break;
        case 1:
            RunExpScreen();
            RunSpoilsScreen();
            break;
        case 2:
            menuClearsScreen = 0;
        case 3:
            RunSpoilsScreen();
            break;
        case 4:
            DrawMenuCover(spoilsFade, 0x3dcccccd);
            battleResultStep = 5;
        }
    } else {
        switch (battleResultStep) {
        case 0:
            RunExpScreenLow();
            break;
        case 1:
            RunExpScreenLow();
            RunSpoilsScreenLow();
            break;
        case 2:
            menuClearsScreen = 0;
        case 3:
            RunSpoilsScreenLow();
            break;
        case 4:
            DrawMenuCover(spoilsFade, 0x3dcccccd);
            battleResultStep = 5;
        }
    }
    battleResultFrames++;
    if (battleResultsShown && (battleResultStep == 5 && !screenChangeStep)) {
        menuIsFinished = 1;
    }
}

/* WHAT IT DOES: Sets the start values of the screens after a battle.
 * HOW: Reads the gauges once without handing anything out, notes the levels to see new ones,
 *      and looks whether there are items. The cursor starts at the choice that takes
 *      everything, or at the one that leaves when there is nothing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006BF87C ff7 InitBattleResults */
void InitBattleResults(void)
{
    int notUsed[8];
    int place;
    int unused[4];

    battleResultsShown = 0;
    menuDrawFlag = 1;
    StepExpGauges(0);
    bornMateriaShown = 0;
    bornMateriaTime = 0;
    for (place = 0; place < 3; place++) {
        memberResultSteps[place].shownLevel = battleResults[place].level;
        memberResultSteps[place].materiaSlotsChecked = 0;
        memberResultSteps[place].materiaMessageTime = 0;
        memberResultSteps[place].levelMessageTime = 0;
        memberResultSteps[place].limitsChecked = 0;
        memberResultSteps[place].limitMessageTime = 0;
    }
    menuTitleNumber = 0;
    battleResultStep = menuTitleNumber;
    expPayStarted = battleResultStep;
    resultsEndFlag = expPayStarted;
    menuSlide = 100;
    menuSlideStep = 0xfffd;
    spoilsHaveItems = 0;
    for (place = 0; place < 4; place++) {
        if (wonItems[place].item != -1) {
            spoilsHaveItems = 1;
        }
    }
    spoilsChoice = spoilsHaveItems ? 0 : 5;
    menuClearsScreen = 1;
}

/* WHAT IT DOES: Puts the items won into the party's items when the results are over.
 * HOW: Only calls the routine that does it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006BF9BE ff7 TakeResultItems */
void TakeResultItems(void)
{
    TakeBattleItems();
}

/* WHAT IT DOES: Gives the state of the change between two menu screens.
 * HOW: 0 a screen is open, 1 the main menu is open, 2 from the main menu to a screen, 3 the new
 *      screen gets bright, 4 from a screen to another, 5 a screen goes dark, 6 back to the main
 *      menu.
 * Entry: none.
 * Exit: the state. */
/* @implements 0x006BF9C8 ff7 GetMenuTransition */
int GetMenuTransition(void)
{
    return menuTransition;
}

/* WHAT IT DOES: Starts the change to another menu screen, whose title slides to its place.
 * HOW: Screens count from 1 and titles from 0. For the way back to the main menu the cursor
 *      goes to the line of the old title.
 * Entry: kind of the change (2, 4 or 5), number of the new screen.
 * Exit: nothing. */
/* @implements 0x006BF9D2 ff7 StartMenuTransition */
void StartMenuTransition(int changeKind, int screenNumber)
{
    screenNumber--;
    menuTransition = changeKind;
    previousMenuTitle = currentMenuTitle;
    currentMenuTitle = screenNumber;
    switch (changeKind) {
    case 0:
        break;
    case 2:
        menuTitleFade = 16;
        break;
    case 4:
        menuTitleFade = 16;
        break;
    case 5:
        mainMenuCursorRows[0].row = previousMenuTitle;
        menuTitleReturn = 0;
        menuTitleFade = 16;
    }
}

/* WHAT IT DOES: Draws the title or the list of the main menu and the change between them on the
 *      640 by 480 screen.
 * HOW: With the main menu open it draws the names of all choices, those that are locked in
 *      grey; else the title of the open screen. On the way to a screen the title goes up from
 *      its line in 16 steps and the window shrinks, and on the way back the other way round. A
 *      black cover over the picture makes it dark and bright. At the darkest moment the start
 *      routine of the new screen is called.
 * Entry: a number that is not used.
 * Exit: nothing; the change of screen goes on by a step. */
/* @implements 0x006BFA66 ff7 DrawMenuTitle */
void DrawMenuTitle(int unusedNumber)
{
    int titleY;
    u8 choice;
    int myWindow[2];
    u8 notUsed;
    int windowY;
    u8 coverStrength;

    windowY = 0;
    notUsed = 0;
    switch (menuTransition) {
    case 0:
        menuTitleHeight = 51;
        DrawMenuText(508, 13, (char *)(currentMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        break;
    case 2:
        if (menuTitleFade) {
            menuTitleFade--;
        } else {
            ((int (*)(int))menuScreenOpeners[currentMenuScreen])(0);
            menuTransition = 3;
        }
        titleY = currentMenuTitle * 26 * menuTitleFade / 16;
        DrawMenuText(508, titleY + 13, (char *)(currentMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        menuTitleHeight = menuTitleFade * 286 / 16 + 51;
        break;
    case 4:
        if (menuTitleFade) {
            menuTitleFade--;
        } else {
            menuTransition = 3;
            ((int (*)(int))menuScreenOpeners[currentMenuScreen])(0);
        }
        DrawMenuText(508, 13, (char *)(previousMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        menuTitleHeight = 51;
        break;
    case 3:
        if (menuTitleFade < 15) {
            menuTitleFade++;
        } else {
            menuTransition = 0;
            if (currentMenuScreen == 10) {
                menuClearsScreen = 1;
            } else {
                menuClearsScreen = 0;
            }
        }
        menuTitleHeight = 51;
        DrawMenuText(508, 13, (char *)(currentMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        break;
    case 1:
        menuTitleHeight = 312;
        if (mainMenuState != 1) {
            windowY = menuSlide * 100 / 10 - 100;
        }
        for (choice = 0; choice < 11; choice++) {
            if (shownMenuChoices & 1 << choice) {
                DrawMenuText(508, windowY + choice * 26 + 13, (char *)(choice * 20 + (int)menuTitleTexts), lockedMenuItems & 1 << choice ? 0 : 7, 0x3a83126f);
            }
        }
        break;
    case 5:
        if (menuTitleFade) {
            menuTitleFade--;
            if (!menuTitleFade && mainMenuState == 2) {
                mainMenuState = -1;
                menuTransition = 1;
            }
        } else {
            menuTransition = 6;
        }
        DrawMenuText(508, 13, (char *)(previousMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        menuTitleHeight = 51;
        break;
    case 6:
        if (menuTitleFade < 15) {
            menuTitleFade++;
        } else {
            menuTransition = 1;
            menuClearsScreen = 1;
        }
        titleY = previousMenuTitle * 26 * menuTitleReturn / 16;
        DrawMenuText(508, titleY + 13, (char *)(previousMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        menuTitleHeight = menuTitleReturn * 261 / 16 + 51;
        menuTitleReturn++;
    }
    SetMenuRect((MenuRects *)myWindow, 476, windowY, 164, menuTitleHeight);
    DrawMenuWindow((MenuRects *)myWindow, 0.001f);
    if ((menuTransition && menuTransition != 1) || mainMenuState == -1) {
        coverStrength = 255 - menuTitleFade * 16;
        DrawMenuCover(coverStrength, 0x3dcccccd);
    }
}

/* WHAT IT DOES: Draws the title or the list of the main menu and the change between them on the
 *      320 by 240 screen.
 * HOW: With the main menu open it draws the names of all choices, those that are locked in
 *      grey; else the title of the open screen. On the way to a screen the title goes up from
 *      its line in 16 steps and the window shrinks, and on the way back the other way round. A
 *      black cover over the picture makes it dark and bright. At the darkest moment the start
 *      routine of the new screen is called.
 * Entry: a number that is not used.
 * Exit: nothing; the change of screen goes on by a step. */
/* @implements 0x006BFEC7 ff7 DrawMenuTitleLow */
void DrawMenuTitleLow(int unusedNumber)
{
    int titleY;
    u8 choice;
    int myWindow[2];
    u8 notUsed;
    int windowY;
    u8 coverStrength;

    windowY = 0;
    notUsed = 0;
    switch (menuTransition) {
    case 0:
        menuTitleHeight = 26;
        DrawMenuTextLow(262, 7, (char *)(currentMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        break;
    case 2:
        if (menuTitleFade) {
            menuTitleFade--;
        } else {
            ((int (*)(int))menuScreenOpeners[currentMenuScreen])(0);
            menuTransition = 3;
        }
        titleY = currentMenuTitle * 13 * menuTitleFade / 16;
        DrawMenuTextLow(262, titleY + 7, (char *)(currentMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        menuTitleHeight = menuTitleFade * 143 / 16 + 26;
        break;
    case 4:
        if (menuTitleFade) {
            menuTitleFade--;
        } else {
            menuTransition = 3;
            ((int (*)(int))menuScreenOpeners[currentMenuScreen])(0);
        }
        DrawMenuTextLow(262, 7, (char *)(previousMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        menuTitleHeight = 26;
        break;
    case 3:
        if (menuTitleFade < 15) {
            menuTitleFade++;
        } else {
            menuTransition = 0;
            if (currentMenuScreen == 10) {
                menuClearsScreen = 1;
            } else {
                menuClearsScreen = 0;
            }
        }
        menuTitleHeight = 26;
        DrawMenuTextLow(262, 7, (char *)(currentMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        break;
    case 1:
        menuTitleHeight = 156;
        if (mainMenuState != 1) {
            windowY = menuSlide * 100 / 10 - 100;
        }
        for (choice = 0; choice < 11; choice++) {
            if (shownMenuChoices & 1 << choice) {
                DrawMenuTextLow(262, windowY + choice * 13 + 7, (char *)(choice * 20 + (int)menuTitleTexts), lockedMenuItems & 1 << choice ? 0 : 7, 0x3a83126f);
            }
        }
        break;
    case 5:
        if (menuTitleFade) {
            menuTitleFade--;
            if (!menuTitleFade && mainMenuState == 2) {
                mainMenuState = -1;
                menuTransition = 1;
            }
        } else {
            menuTransition = 6;
        }
        DrawMenuTextLow(262, 7, (char *)(previousMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        menuTitleHeight = 26;
        break;
    case 6:
        if (menuTitleFade < 15) {
            menuTitleFade++;
        } else {
            menuTransition = 1;
            menuClearsScreen = 1;
        }
        titleY = previousMenuTitle * 13 * menuTitleReturn / 16;
        DrawMenuTextLow(262, titleY + 7, (char *)(previousMenuTitle * 20 + (int)menuTitleTexts), 7, 0x3a83126f);
        menuTitleHeight = menuTitleReturn * 130 / 16 + 26;
        menuTitleReturn++;
    }
    SetMenuRect((MenuRects *)myWindow, 246, windowY, 74, menuTitleHeight);
    DrawMenuWindowLow((MenuRects *)myWindow, 0.001f);
    if ((menuTransition && menuTransition != 1) || mainMenuState == -1) {
        coverStrength = 255 - menuTitleFade * 16;
        DrawMenuCover(coverStrength, 0x3dcccccd);
    }
}

/* WHAT IT DOES: Sets the start values of the main menu, when it opens and each time a screen
 *      goes back to it.
 * HOW: Three cursors: eleven choices, three members, and three members for the order.
 * Entry: a number that is not used.
 * Exit: nothing. */
/* @implements 0x006C0325 ff7 OpenMainMenu */
void OpenMainMenu(int unusedNumber)
{
    InitMenuCursor((MenuCursor *)mainMenuCursors, 0, 0, 1, 11, 0, 0, 1, 11, 0, 0, 0, 1, 0, 0);
    InitMenuCursor((MenuCursor *)memberChoiceCursor, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    InitMenuCursor((MenuCursor *)orderChoiceCursor, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    menuClearsScreen = 1;
}

/* WHAT IT DOES: Gives the hours of a time in seconds.
 * HOW: Works out the two digits one after the other. The time is held at 99:59:59.
 * Entry: time in seconds.
 * Exit: the hours, 0 to 99. */
/* @implements 0x006C03AF ff7 GetHours */
int GetHours(int seconds)
{
    int hours;

    if (seconds > 0x57e3f) {
        seconds = 0x57e3f;
    }
    hours = seconds / secondsInTenHours;
    hours *= 10;
    seconds %= secondsInTenHours;
    hours += seconds / secondsInHour;
    return hours;
}

/* WHAT IT DOES: Gives the minutes of a time in seconds.
 * HOW: Works out the two digits one after the other. The time is held at 99:59:59.
 * Entry: time in seconds.
 * Exit: the minutes, 0 to 59. */
/* @implements 0x006C03FF ff7 GetMinutes */
int GetMinutes(int seconds)
{
    int minutes;

    if (seconds > 0x57e3f) {
        seconds = 0x57e3f;
    }
    seconds %= secondsInTenHours;
    seconds %= secondsInHour;
    minutes = seconds / secondsInTenMinutes;
    minutes *= 10;
    seconds %= secondsInTenMinutes;
    minutes += seconds / secondsInMinute;
    return minutes;
}

/* WHAT IT DOES: Gives the seconds that are left beside the hours and minutes of a time.
 * HOW: Works out the two digits one after the other. The time is held at 99:59:59.
 * Entry: time in seconds.
 * Exit: the seconds, 0 to 59. */
/* @implements 0x006C0469 ff7 GetClockSeconds */
int GetClockSeconds(int seconds)
{
    int secondsLeft;

    if (seconds > 0x57e3f) {
        seconds = 0x57e3f;
    }
    seconds %= secondsInTenHours;
    seconds %= secondsInHour;
    seconds %= secondsInTenMinutes;
    seconds %= secondsInMinute;
    secondsLeft = seconds / secondsInTenSeconds;
    secondsLeft *= 10;
    seconds %= secondsInTenSeconds;
    secondsLeft += seconds / secondsInSecond;
    return secondsLeft;
}

/* WHAT IT DOES: Starts to close the main menu.
 * HOW: Sets its state so that the windows slide out, and lets no frame be left out any more.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C04ED ff7 CloseMainMenu */
void CloseMainMenu(void)
{
    mainMenuState = 2;
    SetMenuFrameSkip(0);
}

/* WHAT IT DOES: Runs the main menu for one frame: the choices, the party, the time, the gil and
 *      the place.
 * HOW: Works out which choices are shown and locked. Magic, Materia, Equip, Status and Limit
 *      first ask for a member; Order picks two members and swaps their places, battle values
 *      and portraits, or changes the row when it is the same member twice; Quit sets the flag
 *      that asks for the end of the game. PHS has a sound of its own. The windows slide in and
 *      out by 3 a frame. The limit gauge runs through eight colours when it is full.
 * Entry: frames since the menu was opened, for blinking.
 * Exit: nothing. */
/* @implements 0x006C0506 ff7 RunMainMenuScreen */
void RunMainMenuScreen(int frame)
{
    int gaugeColour;
    int notUsed;
    u8 record;
    int statsKeptKept[272];
    int ownMember;
    int rowShift;
    int portraitKept;
    u8 characterKept;
    int window[6];
    int oneWindowTop;
    int myMemberTop;
    int myWindowLeft;

    if (!mainMenuCursorsReady && mainMenuState != 2) {
        orderPickMade = 0;
        mainMenuCursorNumber = 0;
        mainMenuCursorsReady = 1;
    }
    if (partyLimitsStale) {
        UpdatePartyLimits();
    }
    shownMenuChoices = visibleMenuItemsLow;
    shownMenuChoices |= visibleMenuItemsHigh * 256;
    shownMenuChoices |= 0x400;
    lockedMenuItems = *(u8 *)&savedMenuLocks;
    lockedMenuItems |= savedStartFlags * 256;
    lockedMenuItems &= 0xfbff;
    if (equipmentLockFlags & 1) {
        lockedMenuItems |= 0x40;
        lockedMenuItems |= 1;
    }
    if (GetMenuTransition() == 1 && mainMenuState == 1) {
        MoveMenuCursor((MenuCursor *)(mainMenuCursorNumber * 56 + (int)mainMenuCursors));
        if (AreButtonsPressed(32)) {
            switch (mainMenuCursorNumber) {
            case 0:
                if (shownMenuChoices & 1 << mainMenuCursorRows[0].row && !(lockedMenuItems & 1 << mainMenuCursorRows[0].row)) {
                    switch (mainMenuCursorRows[0].row) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 6:
                        PlaySoundEffect(1);
                        mainMenuCursorNumber = 1;
                        break;
                    case 5:
                        mainMenuCursorNumber = 2;
                        break;
                    case 0:
                    case 7:
                    case 8:
                    case 9:
                        PlaySoundEffect(mainMenuCursorRows[0].row - 8 ? 1 : 451);
                        StartMenuTransition(2, menuChoiceScreens[mainMenuCursorRows[0].row]);
                        SetMenuScreen(menuChoiceScreens[mainMenuCursorRows[0].row]);
                        mainMenuCursorNumber = 0;
                        break;
                    case 10:
                        GetGraphicsState()->quitRequested = 1;
                    }
                }
                break;
            case 1:
                if (partyMembers[memberChoiceRow] == 255) {
                    PlaySoundEffect(3);
                } else {
                    StartMenuTransition(2, menuChoiceScreens[mainMenuCursorRows[0].row]);
                    SetMenuScreen(menuChoiceScreens[mainMenuCursorRows[0].row]);
                    PlaySoundEffect(1);
                    menuMember = memberChoiceRow;
                    mainMenuCursorNumber = 0;
                }
                break;
            case 2:
                if (!orderPickMade) {
                    orderPickedPlace = orderChoiceRow;
                    orderPickMade = 1;
                    PlaySoundEffect(1);
                } else {
                    orderPickMade = 0;
                    if (orderPickedPlace == orderChoiceRow) {
                        if (partyMembers[orderPickedPlace] != 255) {
                            characterRecords[characterRecordNumbers[partyMembers[orderPickedPlace]]].row ^= 1;
                            PlaySoundEffect(1);
                        }
                    } else {
                        PlaySoundEffect(1);
                        characterKept = partyMembers[orderChoiceRow];
                        partyMembers[orderChoiceRow] = partyMembers[orderPickedPlace];
                        partyMembers[orderPickedPlace] = characterKept;
                        *(Block1088 *)statsKeptKept = *(Block1088 *)((char *)memberBattleRecords + orderPickedPlace * 1088);
                        *(Block1088 *)((char *)memberBattleRecords + orderPickedPlace * 1088) = *(Block1088 *)((char *)memberBattleRecords + orderChoiceRow * 1088);
                        *(Block1088 *)((char *)memberBattleRecords + orderChoiceRow * 1088) = *(Block1088 *)statsKeptKept;
                        portraitKept = partyPortraits[orderChoiceRow];
                        partyPortraits[orderChoiceRow] = partyPortraits[orderPickedPlace];
                        partyPortraits[orderPickedPlace] = portraitKept;
                    }
                }
            }
        }
        if (AreButtonsPressed(64)) {
            PlaySoundEffect(4);
            switch (mainMenuCursorNumber) {
            case 0:
                mainMenuState = 2;
                menuSlideStep = 3;
                mainMenuCursorsReady = 0;
                SetMenuFrameSkip(0);
                break;
            case 1:
                mainMenuCursorNumber = 0;
                break;
            case 2:
                if (!orderPickMade) {
                    mainMenuCursorNumber = 0;
                }
                orderPickMade = 0;
            }
        }
    }
    if (isLowResolution != 1) {
        if (GetMenuTransition() == 1 && mainMenuState == 1) {
            switch (mainMenuCursorNumber) {
            case 0:
                DrawMenuHand(454, mainMenuCursorRows[0].row * 26 + 18, 0x38d1b717);
                break;
            case 2:
                if (frame & 2 && orderPickMade) {
                    DrawMenuHand(-5, orderPickedPlace * 120 + 78, 0x38d1b717);
                }
            case 1:
                if (frame & 2) {
                    DrawMenuHand(454, mainMenuCursorRows[0].row * 26 + 18, 0x38d1b717);
                }
                DrawMenuHand(0, mainMenuCursorRows[mainMenuCursorNumber].row * 120 + 90, 0x38e8c8ac);
            }
        }
        DrawMenuTitle(mainMenuCursorRows[0].row);
        myWindowLeft = 325;
        oneWindowTop = 168 - menuSlide * 168 / 10 + 420;
        DrawMenuText(myWindowLeft + 16, oneWindowTop + 18, (char *)&mapName[0], 7, 0x3dcccccd);
        SetMenuRect((MenuRects *)window, myWindowLeft, oneWindowTop, 315, 58);
        DrawMenuWindow((MenuRects *)window, 0.1f);
        myWindowLeft = 783 - menuSlide * 307 / 10;
        oneWindowTop = 348;
        DrawNumber(myWindowLeft + 66, oneWindowTop + 16, GetHours(playSeconds), 2, 7, 0x3e4ccccd);
        DrawMenuSign(myWindowLeft + 87, oneWindowTop + 18, 213, gameTimeFraction < 0x8000 ? 7 : 0, 0x3e4ccccd);
        DrawNumberZeros(myWindowLeft + 97, oneWindowTop + 16, GetMinutes(playSeconds), 2, 7, 0x3e4ccccd);
        DrawMenuSign(myWindowLeft + 118, oneWindowTop + 18, 213, 7, 0x3e4ccccd);
        DrawNumberZeros(myWindowLeft + 128, oneWindowTop + 16, GetClockSeconds(playSeconds), 2, 7, 0x3e4ccccd);
        DrawMenuText(myWindowLeft + 2, oneWindowTop + 12, timeLabel, 7, 0x3e4ccccd);
        DrawNumber(myWindowLeft + 32, oneWindowTop + 46, partyGil, 10, 7, 0x3e4ccccd);
        DrawMenuText(myWindowLeft + 6, oneWindowTop + 42, (char *)&gilLabel[0], 7, 0x3e4ccccd);
        SetMenuRect((MenuRects *)window, myWindowLeft - 4, oneWindowTop, 168, 72);
        DrawMenuWindow((MenuRects *)window, 0.2f);
        myWindowLeft = menuSlide * 307 / 10 - 307;
        oneWindowTop = 24;
        for (ownMember = 0; ownMember < 3; ownMember++) {
            if (partyMembers[ownMember] == 255) {
                continue;
            }
            record = characterRecordNumbers[partyMembers[ownMember]];
            myMemberTop = ownMember * 120 + 36;
            rowShift = !(characterRecords[record].row & 1) * 48;
            DrawMemberSummary(myWindowLeft + 172, myMemberTop + 13, ownMember, 0x3e99999a);
            DrawPartyPortrait(myWindowLeft + rowShift + 35, myMemberTop + 11, ownMember, 0x3e99999a);
            DrawShadedBar(myWindowLeft + 343, myMemberTop + 54, characterRecords[record].levelProgress * 2, 12, -0x6f7fdfe0, 0x3e99999a);
            if (characterRecords[record].limitGauge == 255) {
                gaugeColour = limitGaugeColours[frame >> 1 & 7];
            } else if (characterRecords[record].statusFlags & 0x10) {
                gaugeColour = limitGaugeColours[0];
            } else if (characterRecords[record].statusFlags & 0x20) {
                gaugeColour = limitGaugeFuryColour;
            } else {
                gaugeColour = -0x6f7fdfb0;
            }
            DrawShadedBar(myWindowLeft + 345, myMemberTop + 95, characterRecords[record].limitGauge * 116 / 256, 12, gaugeColour, 0x3e99999a);
            DrawMenuSprite(myWindowLeft + 341, myMemberTop + 54, 136, 8, 64, 8, 7, 0, 0, 0x3e9a1cac);
            DrawMenuSprite(myWindowLeft + 341, myMemberTop + 95, 136, 8, 64, 8, 7, 0, 0, 0x3e9a1cac);
            DrawMenuText(myWindowLeft + 327, myMemberTop + 33, "NEXT", 7, 0x3e99999a);
            DrawMenuText(myWindowLeft + 327, myMemberTop + 74, ",IMIT", 7, 0x3e99999a);
            DrawNumber(myWindowLeft + 434, myMemberTop + 78, characterRecords[characterRecordNumbers[partyMembers[ownMember]]].limitLevel, 1, 7, 0x3e99999a);
        }
        SetMenuRect((MenuRects *)window, myWindowLeft, oneWindowTop, 520, 422);
        DrawMenuWindow((MenuRects *)window, 0.4f);
    } else {
        if (GetMenuTransition() == 1 && mainMenuState == 1) {
            switch (mainMenuCursorNumber) {
            case 0:
                DrawMenuHandLow(237, mainMenuCursorRows[0].row * 13 + 9, 0x38d1b717);
                break;
            case 2:
                if (frame & 2 && orderPickMade) {
                    DrawMenuHandLow(-2, orderPickedPlace * 60 + 39, 0x38d1b717);
                }
            case 1:
                if (frame & 2) {
                    DrawMenuHandLow(237, mainMenuCursorRows[0].row * 13 + 9, 0x38d1b717);
                }
                DrawMenuHandLow(0, mainMenuCursorRows[mainMenuCursorNumber].row * 60 + 45, 0x38e8c8ac);
            }
        }
        DrawMenuTitleLow(mainMenuCursorRows[0].row);
        myWindowLeft = 162;
        oneWindowTop = 84 - menuSlide * 84 / 10 + 210;
        DrawMenuTextLow(myWindowLeft + 8, oneWindowTop + 9, (char *)&mapName[0], 7, 0x3dcccccd);
        SetMenuRect((MenuRects *)window, myWindowLeft, oneWindowTop, 158, 29);
        DrawMenuWindowLow((MenuRects *)window, 0.1f);
        myWindowLeft = 400 - menuSlide * 154 / 10;
        oneWindowTop = 174;
        DrawNumberLow(myWindowLeft + 27, oneWindowTop + 8, GetHours(playSeconds), 2, 7, 0x3e4ccccd);
        DrawMenuSignLow(myWindowLeft + 38, oneWindowTop + 9, 213, gameTimeFraction < 0x8000 ? 7 : 0, 0x3e4ccccd);
        DrawNumberZerosLow(myWindowLeft + 43, oneWindowTop + 8, GetMinutes(playSeconds), 2, 7, 0x3e4ccccd);
        DrawMenuSignLow(myWindowLeft + 53, oneWindowTop + 9, 213, 7, 0x3e4ccccd);
        DrawNumberZerosLow(myWindowLeft + 58, oneWindowTop + 8, GetClockSeconds(playSeconds), 2, 7, 0x3e4ccccd);
        DrawMenuTextLow(myWindowLeft + 1, oneWindowTop + 6, timeLabel, 7, 0x3e4ccccd);
        DrawNumberLow(myWindowLeft + 10, oneWindowTop + 23, partyGil, 10, 7, 0x3e4ccccd);
        DrawMenuTextLow(myWindowLeft + 3, oneWindowTop + 21, (char *)&gilLabel[0], 7, 0x3e4ccccd);
        SetMenuRect((MenuRects *)window, myWindowLeft - 2, oneWindowTop, 76, 36);
        DrawMenuWindowLow((MenuRects *)window, 0.2f);
        myWindowLeft = menuSlide * 154 / 10 - 154;
        oneWindowTop = 12;
        for (ownMember = 0; ownMember < 3; ownMember++) {
            if (partyMembers[ownMember] == 255) {
                continue;
            }
            record = characterRecordNumbers[partyMembers[ownMember]];
            myMemberTop = ownMember * 60 + 18;
            rowShift = !(characterRecords[record].row & 1) * 24;
            DrawMemberSummaryLow(myWindowLeft + 86, myMemberTop + 7, ownMember, 0x3e99999a);
            DrawPartyPortraitLow(myWindowLeft + rowShift + 18, myMemberTop + 6, ownMember, 0x3e99999a);
            DrawShadedBarLow(myWindowLeft + 172, myMemberTop + 27, characterRecords[record].levelProgress, 6, -0x6f7fdfe0, 0x3e99999a);
            if (characterRecords[record].limitGauge == 255) {
                gaugeColour = limitGaugeColours[frame >> 1 & 7];
            } else if (characterRecords[record].statusFlags & 0x10) {
                gaugeColour = limitGaugeColours[0];
            } else if (characterRecords[record].statusFlags & 0x20) {
                gaugeColour = limitGaugeFuryColour;
            } else {
                gaugeColour = -0x6f7fdfb0;
            }
            DrawShadedBarLow(myWindowLeft + 173, myMemberTop + 48, characterRecords[record].limitGauge * 58 / 256, 6, gaugeColour, 0x3e99999a);
            DrawMenuSpriteLow(myWindowLeft + 171, myMemberTop + 27, 136, 8, 64, 8, 7, 0, 0, 0x3e9a1cac);
            DrawMenuSpriteLow(myWindowLeft + 171, myMemberTop + 48, 136, 8, 64, 8, 7, 0, 0, 0x3e9a1cac);
            DrawMenuTextLow(myWindowLeft + 164, myMemberTop + 17, "NEXT", 7, 0x3e99999a);
            DrawMenuTextLow(myWindowLeft + 164, myMemberTop + 37, ",IMIT", 7, 0x3e99999a);
            DrawNumberLow(myWindowLeft + 217, myMemberTop + 39, characterRecords[characterRecordNumbers[partyMembers[ownMember]]].limitLevel, 1, 7, 0x3e99999a);
        }
        SetMenuRect((MenuRects *)window, myWindowLeft, oneWindowTop, 260, 211);
        DrawMenuWindowLow((MenuRects *)window, 0.4f);
    }
    switch (mainMenuState) {
    case 0:
        menuSlide += menuSlideStep;
        if (menuSlide < 10) {
            menuSlide = 10;
            mainMenuState = 1;
        }
        break;
    case 2:
        menuSlide += menuSlideStep;
        if (menuSlide > 70) {
            mainMenuState = -1;
        }
    }
}

/* WHAT IT DOES: Runs the menu with the choices and the screens that belong to them for one
 *      frame, opened by the player or by a tutorial.
 * HOW: The first call sets the start values, starts the tutorial when there is one and works
 *      out the values of the party. Each frame reads the buttons, draws the word Tutorial when
 *      it blinks, the short message, and then the current screen; while a screen goes dark it
 *      is still the one before. When the windows are gone the menu is finished.
 * Entry: the script of a tutorial, or 0.
 * Exit: always 0. */
/* @implements 0x006C172A ff7 RunMainMenu */
int RunMainMenu(GameText *tutorialScript)
{
    int labelWidthHere;
    int transition;
    int box[2];
    u16 member;
    int labelTop;
    int labelX;

    if (!mainMenuStarted) {
        SetInputRepeat(200, 50);
        menuTransition = 1;
        mainMenuState = 0;
        previousMenuTitle = mainMenuState;
        currentMenuTitle = previousMenuTitle;
        previousMenuScreen = 0;
        currentMenuScreen = 0;
        menuDrawFlag = 0;
        menuTitleHeight = isLowResolution ? 156 : 312;
        mainMenuStarted = 1;
        if (!tutorialScript) {
            SetMenuMessagePlace(0, 0, 0);
            menuTutorialRuns = 0;
        } else {
            StartMenuTutorial(tutorialScript);
            menuTutorialRuns = 1;
        }
        member = visibleMenuItemsLow;
        member |= visibleMenuItemsHigh * 256;
        if (member & 4) {
            materiaMenuVisible = 1;
        } else {
            materiaMenuVisible = 0;
        }
        for (member = 0; member < 3; member++) {
            if (partyMembers[member] == 255) {
                continue;
            }
            ComputeMemberStats(member);
            UpdateCharacterStats(member);
            UpdatePartyWideBonuses();
        }
        menuSlide = 70;
        menuSlideStep = 0xfffd;
        mainMenuState = 0;
        mainMenuFrames = mainMenuState;
        OpenMainMenu(0);
        menuTitleNumber = 0;
    }
    ReadMenuButtons();
    if (menuTutorialRuns && (mainMenuState != -1 && mainMenuFrames & 0x10)) {
        if (isLowResolution != 1) {
            labelX = 53;
            labelTop = 418;
            DrawMenuText(labelX + 13, labelTop + 13, menuTutorialLabel, 4, 0);
            labelWidthHere = GetTextWidth(menuTutorialLabel);
            SetMenuRect((MenuRects *)box, labelX, labelTop, labelWidthHere + 27, 51);
            DrawMenuWindow((MenuRects *)box, 0.0f);
        } else {
            labelX = 27;
            labelTop = 209;
            DrawMenuTextLow(labelX + 7, labelTop + 7, menuTutorialLabel, 4, 0);
            labelWidthHere = GetTextWidthLow(menuTutorialLabel);
            SetMenuRect((MenuRects *)box, labelX, labelTop, labelWidthHere + 14, 26);
            DrawMenuWindowLow((MenuRects *)box, 0.0f);
        }
    }
    if (isLowResolution != 1) {
        DrawMenuMessage();
    } else {
        DrawMenuMessageLow();
    }
    transition = GetMenuTransition();
    if (transition == 2 || (transition == 4 || transition == 5)) {
        ((int (*)(int))menuScreenRoutines[previousMenuScreen])(mainMenuFrames);
    } else {
        ((int (*)(int))menuScreenRoutines[currentMenuScreen])(mainMenuFrames);
    }
    menuTitleNumber ^= 1;
    mainMenuFrames++;
    if (mainMenuState == -1) {
        menuTutorialRuns = 0;
        mainMenuStarted = 0;
        if (!tutorialScript && !worldMenuOpen) {
            fieldRequest = 0;
        }
        menuIsFinished = 1;
    }
    return 0;
}

/* WHAT IT DOES: Gives the level of the first character's record.
 * HOW: The number it is given is not used.
 * Entry: a number that is not used.
 * Exit: the level. */
/* @implements 0x006C1A96 ff7 GetCloudLevel */
int GetCloudLevel(int unusedNumber)
{
    return characterRecords[0].level;
}

/* WHAT IT DOES: Gives the materia slots of a party member's armour.
 * HOW: Looks up the armour in the character's record.
 * Entry: party place.
 * Exit: the eight slots, or 0 for an empty place. */
/* @implements 0x006C1AA2 ff7 GetArmorSlots */
u8 *GetArmorSlots(int member)
{
    if (partyMembers[member] == 255) {
        return 0;
    }
    return (u8 *)(characterRecords[characterRecordNumbers[partyMembers[member]]].armor * 36 + (int)&armorTable[0].materiaSlots);
}

/* WHAT IT DOES: Gives the materia slots of a party member's weapon.
 * HOW: Looks up the weapon in the character's record.
 * Entry: party place.
 * Exit: the eight slots, or 0 for an empty place. */
/* @implements 0x006C1AE8 ff7 GetWeaponSlots */
u8 *GetWeaponSlots(int member)
{
    if (partyMembers[member] == 255) {
        return 0;
    }
    return (u8 *)(characterRecords[characterRecordNumbers[partyMembers[member]]].weapon * 44 + (int)&weaponTable[0].materiaSlots);
}

/* WHAT IT DOES: Gives the data of a piece of armour.
 * HOW: Records of 36 bytes.
 * Entry: number of the armour.
 * Exit: the record. */
/* @implements 0x006C1B2E ff7 GetArmorRecord */
ArmorRecord *GetArmorRecord(int armourNumber)
{
    return (ArmorRecord *)(armourNumber * 36 + (int)armorRecords);
}

/* WHAT IT DOES: Gives the data of an accessory.
 * HOW: Records of 16 bytes.
 * Entry: number of the accessory.
 * Exit: the record. */
/* @implements 0x006C1B3E ff7 GetAccessoryRecord */
AccessoryRecord *GetAccessoryRecord(int accessoryNumber)
{
    return (AccessoryRecord *)(accessoryNumber * 16 + (int)accessoryRecords);
}

/* WHAT IT DOES: Gives the battle values of a party member.
 * HOW: Records of 0x440 bytes.
 * Entry: party place.
 * Exit: the record, or 0 for an empty place. */
/* @implements 0x006C1B4E ff7 GetMemberBattleRecord */
PartyMemberStats *GetMemberBattleRecord(int member)
{
    if (partyMembers[member] == 255) {
        return 0;
    }
    return (PartyMemberStats *)(member * 0x440 + (int)memberBattleRecords);
}

/* WHAT IT DOES: Gives the name of a character.
 * HOW: The letters are in the character's record in the saved game.
 * Entry: number of the character.
 * Exit: the name. */
/* @implements 0x006C1B78 ff7 GetCharacterName */
u8 *GetCharacterName(int character)
{
    return (u8 *)(characterRecordNumbers[character] * 132 + (int)&characterRecords[0].name);
}

/* WHAT IT DOES: Takes hit points from a party member, down to 0.
 * HOW: Changes the battle values and then the character's record.
 * Entry: party place, hit points.
 * Exit: nothing. */
/* @implements 0x006C1B92 ff7 TakeMemberHp */
void TakeMemberHp(int member, int points)
{
    int record;
    int hpLeft;

    if (partyMembers[member] == 255) {
    } else {
        record = characterRecordNumbers[partyMembers[member]];
        hpLeft = memberStats[member].hp - points;
        if (hpLeft < 0) {
            memberStats[member].hp = 0;
        } else {
            memberStats[member].hp = hpLeft;
        }
        characterRecords[record].hp = memberStats[member].hp;
    }
}

/* WHAT IT DOES: Gives hit points to a party member, up to the most he can have.
 * HOW: Changes the battle values and then the character's record.
 * Entry: party place, hit points.
 * Exit: nothing. */
/* @implements 0x006C1C2A ff7 HealMemberHp */
void HealMemberHp(int member, s16 points)
{
    int record;

    if (partyMembers[member] == 255) {
    } else {
        record = characterRecordNumbers[partyMembers[member]];
        memberStats[member].hp += points;
        if (memberStats[member].hp > memberStats[member].maxHp) {
            memberStats[member].hp = memberStats[member].maxHp;
        }
        characterRecords[record].hp = memberStats[member].hp;
    }
}

/* WHAT IT DOES: Takes magic points from a party member, down to 0.
 * HOW: Changes the battle values and then the character's record.
 * Entry: party place, magic points.
 * Exit: nothing. */
/* @implements 0x006C1CE7 ff7 TakeMemberMp */
void TakeMemberMp(int member, int points)
{
    int record;
    int pointsLeft;

    if (partyMembers[member] == 255) {
    } else {
        record = characterRecordNumbers[partyMembers[member]];
        pointsLeft = memberStats[member].mp - points;
        if (pointsLeft < 0) {
            memberStats[member].mp = 0;
        } else {
            memberStats[member].mp = pointsLeft;
        }
        characterRecords[record].mp = memberStats[member].mp;
    }
}

/* WHAT IT DOES: Gives magic points to a party member, up to the most he can have.
 * HOW: Changes the battle values and then the character's record.
 * Entry: party place, magic points.
 * Exit: nothing. */
/* @implements 0x006C1D7F ff7 HealMemberMp */
void HealMemberMp(int member, s16 points)
{
    int record;

    if (partyMembers[member] == 255) {
    } else {
        record = characterRecordNumbers[partyMembers[member]];
        memberStats[member].mp += points;
        if (memberStats[member].mp > memberStats[member].maxMp) {
            memberStats[member].mp = memberStats[member].maxMp;
        }
        characterRecords[record].mp = memberStats[member].mp;
    }
}

/* WHAT IT DOES: Takes money from the party.
 * HOW: When the party has less, all of it is taken.
 * Entry: the amount.
 * Exit: how much was taken. */
/* @implements 0x006C1E3C ff7 TakeGil */
int TakeGil(u32 amount)
{
    int taken;

    if (amount > partyGil) {
        taken = partyGil;
        partyGil = 0;
        return taken;
    }
    partyGil -= amount;
    return amount;
}

/* WHAT IT DOES: Gives money to the party, held at the largest number.
 * HOW: When the sum runs over 32 bits, the money becomes 4,294,967,295.
 * Entry: the amount.
 * Exit: nothing. */
/* @implements 0x006C1E79 ff7 AddGil */
void AddGil(int amount)
{
    if (partyGil + amount < partyGil) {
        partyGil = -1;
    } else {
        partyGil += amount;
    }
}

/* WHAT IT DOES: Gives the party's money.
 * HOW: Reads it from the saved game.
 * Entry: none.
 * Exit: the money. */
/* @implements 0x006C1EA9 ff7 GetGil */
int GetGil(void)
{
    return partyGil;
}

/* WHAT IT DOES: Gives the text colour that belongs to the kind of a piece of materia.
 * HOW: The lower four bits of the type choose one of five colours: magic, summon, command,
 *      support, independent.
 * Entry: the piece of materia; only its lowest byte counts.
 * Exit: the colour; 10 is a summon. */
/* @implements 0x006C1EB3 ff7 GetMateriaColour */
int GetMateriaColour(int materia)
{
    return materiaTextColours[materiaColourKinds[materiaRecords[materia & 0xff].materiaType & 0xf]];
}

/* WHAT IT DOES: Loads the party's limit breaks and clears the mark that they are out of date.
 * HOW: Calls the routine that copies them into the battle values.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C1EDE ff7 UpdatePartyLimits */
void UpdatePartyLimits(void)
{
    LoadPartyLimits();
    partyLimitsStale = 0;
}

/* WHAT IT DOES: Does what the field asked for: the screen that names a character.
 * HOW: Only passes the call on.
 * Entry: number of the character.
 * Exit: nothing. */
/* @implements 0x006C1EF2 ff7 RunNameRequest */
void RunNameRequest(int character)
{
    RunNameMenu(character);
}

/* WHAT IT DOES: Does what the field asked for: the screen that changes the party.
 * HOW: Only passes the call on.
 * Entry: the kind of party to make.
 * Exit: nothing. */
/* @implements 0x006C1F03 ff7 RunPhsRequest */
void RunPhsRequest(int partyKind)
{
    RunPhsMenu(partyKind);
}

/* WHAT IT DOES: Does what the field asked for: the shop.
 * HOW: Only passes the call on.
 * Entry: number of the shop.
 * Exit: nothing. */
/* @implements 0x006C1F14 ff7 RunShopRequest */
void RunShopRequest(int shopNumberArg)
{
    RunShopMenu(shopNumberArg);
}

/* WHAT IT DOES: Runs the load screen of the start menu.
 * HOW: Only passes the call on.
 * Entry: none.
 * Exit: what the load screen gave back. */
/* @implements 0x006C1F25 ff7 RunLoadRequest */
int RunLoadRequest(void)
{
    int loadResult;

    loadResult = RunLoadMenu();
    return loadResult;
}

/* WHAT IT DOES: Does what the field asked for: the save screen.
 * HOW: Only passes the call on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C1F38 ff7 RunSaveRequest */
void RunSaveRequest(void)
{
    RunSaveMenu();
}

/* WHAT IT DOES: Does the menu order that lets Yuffie take the materia.
 * HOW: Only passes the call on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C1F42 ff7 RunStealMateria */
void RunStealMateria(void)
{
    StealBestMateria();
}

/* WHAT IT DOES: Does the menu order that gives the stolen materia back.
 * HOW: Only passes the call on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C1F4C ff7 RunReturnMateria */
void RunReturnMateria(void)
{
    ReturnStolenMateria();
}

/* WHAT IT DOES: Does the menu order that takes the materia and accessory off a character.
 * HOW: Only passes the call on.
 * Entry: number of the character.
 * Exit: nothing. */
/* @implements 0x006C1F56 ff7 RunUnequipCharacter */
void RunUnequipCharacter(int character)
{
    UnequipCharacter(character);
}

/* WHAT IT DOES: Does what the field asked for: puts back the party that was kept aside for a
 *      flashback.
 * HOW: Only passes the call on.
 * Entry: the value of the request.
 * Exit: nothing. */
/* @implements 0x006C1F67 ff7 RunRestorePartyRequest */
void RunRestorePartyRequest(int requestValue)
{
    RestorePartyAfterFlashback(requestValue);
}

/* WHAT IT DOES: Does what the field asked for: keeps the party aside for a flashback.
 * HOW: Only passes the call on.
 * Entry: the value of the request.
 * Exit: nothing. */
/* @implements 0x006C1F78 ff7 RunStorePartyRequest */
void RunStorePartyRequest(int requestValue)
{
    StorePartyForFlashback(requestValue);
}

/* WHAT IT DOES: Does nothing. It stands among the routines for the requests of the field;
 *      purpose not known.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C1F89 ff7 IdleMenuRequest */
void IdleMenuRequest(void)
{
}

/* WHAT IT DOES: Writes the levels of the characters met so far where the field scripts read
 *      them.
 * HOW: Eight characters; Aerith is left out.
 * Entry: nothing.
 * Exit: nothing; levels of characters who were not met stay as they are. */
/* @implements 0x006C1F8E ff7 StoreCharacterLevels */
void StoreCharacterLevels(void)
{
    int place;

    for (place = 0; place < 8; place++) {
        if (availableCharacters & 1 << levelledCharacters[place]) {
            fieldCharacterLevels[place] = characterRecords[levelledCharacters[place]].level;
        }
    }
}

/* WHAT IT DOES: Does the menu order that lowers the hit points of the first five characters.
 * HOW: Only passes the call on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C1FF3 ff7 RunScaleHitPoints */
void RunScaleHitPoints(void)
{
    ScaleHitPoints();
}

/* WHAT IT DOES: Does the menu order that checks for a full set of mastered materia.
 * HOW: Only passes the call on.
 * Entry: number of the set.
 * Exit: nothing. */
/* @implements 0x006C1FFD ff7 RunCheckMasteredMateria */
void RunCheckMasteredMateria(int setNumber)
{
    CheckMateriaSet(setNumber);
}

/* WHAT IT DOES: Does the menu order that trades a set of mastered materia for a new piece.
 * HOW: Only passes the call on.
 * Entry: number of the set.
 * Exit: nothing. */
/* @implements 0x006C200E ff7 RunTradeMasteredMateria */
void RunTradeMasteredMateria(int setNumber)
{
    TradeMateriaSet(setNumber);
}

/* WHAT IT DOES: Takes a number of one item from the stock.
 * HOW: The lower nine bits are the item, the upper seven how many. When the stock has no more
 *      than that, the whole place becomes empty.
 * Entry: item and number in one value.
 * Exit: what was taken, or 0xFFFF when the party has none. */
/* @implements 0x006C201F ff7 TakeItem */
s16 TakeItem(u16 packedItem)
{
    int itemNumber;
    int howMany;
    s16 takenItem;
    int place;

    itemNumber = packedItem & 0x1ff;
    howMany = packedItem >> 9;
    takenItem = 0xffff;
    for (place = 0; place < 320; place++) {
        if (itemStock[place] != 0xffff && itemNumber == (itemStock[place] & 0x1ff)) {
            if (howMany < itemStock[place] >> 9) {
                takenItem = packedItem | howMany * 512;
                itemStock[place] = ((itemStock[place] >> 9) - howMany) * 512 | itemNumber;
            } else {
                takenItem = itemStock[place];
                itemStock[place] = 0xffff;
            }
            return takenItem;
        }
    }
    return takenItem;
}

/* WHAT IT DOES: Gives the stock entry of an item.
 * HOW: Looks through the 320 places.
 * Entry: the item; the number packed with it does not count.
 * Exit: item and number in one value, or 0xFFFF when there is none. */
/* @implements 0x006C2117 ff7 FindItem */
u16 FindItem(u16 packedItem)
{
    int itemNumber;
    int unusedHeld;
    int howMany;
    s16 foundItem;
    int place;

    itemNumber = packedItem & 0x1ff;
    howMany = packedItem >> 9;
    foundItem = 0xffff;
    for (place = 0; place < 320; place++) {
        if (itemStock[place] != 0xffff && itemNumber == (itemStock[place] & 0x1ff)) {
            foundItem = itemStock[place];
            return foundItem;
        }
    }
    return foundItem;
}

/* WHAT IT DOES: Plays sound effect 415. Nothing calls it; purpose not known.
 * HOW: Plays it in the middle.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C21A8 ff7 PlayMenuTryoutSound */
void PlayMenuTryoutSound(void)
{
    PlaySoundEffect(415);
}

/* WHAT IT DOES: Puts a number of one item in the stock, 99 at most.
 * HOW: Adds to the place that has the item already, else takes the first empty place. With no
 *      empty place the item is lost.
 * Entry: item and number in one value.
 * Exit: nothing. */
/* @implements 0x006C21BA ff7 AddItem */
void AddItem(u16 packedItem)
{
    int itemNumber;
    int spare;
    int count;
    int curPlace;

    itemNumber = packedItem & 0x1ff;
    count = packedItem >> 9;
    for (curPlace = 0; curPlace < 320; curPlace++) {
        if (itemStock[curPlace] != 0xffff && itemNumber == (itemStock[curPlace] & 0x1ff)) {
            count += itemStock[curPlace] >> 9;
            if (count > 99) {
                count = 99;
            }
            itemStock[curPlace] = count * 512 | itemNumber;
            return;
        }
    }
    for (curPlace = 0; curPlace < 320; curPlace++) {
        if (itemStock[curPlace] == 0xffff) {
            itemStock[curPlace] = packedItem;
            break;
        }
    }
}

/* WHAT IT DOES: Puts a piece of materia in the first free place.
 * HOW: Notes the first summon and the enemy skill materia in two flags.
 * Entry: kind and ability points in one value.
 * Exit: -1, or the piece itself when there is no free place. */
/* @implements 0x006C22AA ff7 AddMateria */
int AddMateria(int materia)
{
    int place;

    for (place = 0; place < 200; place++) {
        if (materiaStock[place] == -1) {
            materiaStock[place] = materia;
            if (GetMateriaColour(materia & 0xff) == 10) {
                ownedMagicKinds |= 1;
            }
            if ((materia & 0xff) == 44) {
                ownedMagicKinds |= 2;
            }
            return -1;
        }
    }
    return materia;
}

/* WHAT IT DOES: Empties the list of pieces of materia born after a battle.
 * HOW: Sets their number to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C2333 ff7 ClearNewMateria */
void ClearNewMateria(void)
{
    bornMateriaCount = 0;
}

/* WHAT IT DOES: Puts a new piece of materia, as one born after a battle, in the stock and in
 *      the list that is announced.
 * HOW: With no free place it looks for the least valuable piece by a table of the kinds and
 *      puts the new one there, in the place of the first piece that is the same. In that case
 *      nothing is announced.
 * Entry: kind and ability points in one value.
 * Exit: nothing. */
/* @implements 0x006C233F ff7 AddNewMateria */
void AddNewMateria(int materia)
{
    u8 lowestValue;
    int theWorstMateria;
    int place;

    for (place = 0; place < 200; place++) {
        if (materiaStock[place] == -1) {
            materiaStock[place] = materia;
            if (GetMateriaColour(materia & 0xff) == 10) {
                ownedMagicKinds |= 1;
            }
            if ((materia & 0xff) == 44) {
                ownedMagicKinds |= 2;
            }
            NoteBornMateria(materia & 0xff);
            return;
        }
    }
    theWorstMateria = -1;
    lowestValue = 255;
    for (place = 0; place < 200; place++) {
        if (materiaKindValues[materiaStock[place] & 0xff] < lowestValue) {
            lowestValue = materiaKindValues[materiaStock[place] & 0xff];
            theWorstMateria = materiaStock[place];
        }
    }
    for (place = 0; place < 200; place++) {
        if (materiaStock[place] == theWorstMateria) {
            materiaStock[place] = materia;
            break;
        }
    }
}

/* WHAT IT DOES: Adds a kind of materia to the list of pieces born after the battle.
 * HOW: Puts it at the end; the length is not checked.
 * Entry: kind of the materia.
 * Exit: nothing. */
/* @implements 0x006C2489 ff7 NoteBornMateria */
void NoteBornMateria(int materiaKind)
{
    bornMateriaKinds[bornMateriaCount] = materiaKind;
    bornMateriaCount++;
}

/* WHAT IT DOES: Does nothing; the field opcode that takes a piece of materia calls it.
 * HOW: It is empty.
 * Entry: two values that are not used.
 * Exit: always 0. */
/* @implements 0x006C24AD ff7 TakeMateria */
int TakeMateria(int unusedMateria, int unusedPoints)
{
    return 0;
}

/* WHAT IT DOES: Always gives 0; the field opcode that counts a kind of materia calls it.
 * HOW: It is empty.
 * Entry: two values that are not used.
 * Exit: always 0. */
/* @implements 0x006C24B4 ff7 CountMateria */
int CountMateria(int unusedMateria, int unusedPoints)
{
    return 0;
}

/* WHAT IT DOES: Goes back from the nine portraits to those of the party after the party was
 *      changed.
 * HOW: Frees the nine portraits, then works out the values of each member and loads the
 *      portrait.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C24BB ff7 ReloadPartyPortraits */
void ReloadPartyPortraits(void)
{
    u8 theCharacter;
    int portraitNumber;
    int place;
    int unused[2183];

    for (portraitNumber = 0; portraitNumber < 9; portraitNumber++) {
        if (characterPortraits[portraitNumber]) {
            FreeSpriteAt((int *)((int)&characterPortraits[0] + portraitNumber * 4));
        }
    }
    for (place = 0; place < 3; place++) {
        theCharacter = partyMembers[place];
        if (theCharacter == 255) {
            continue;
        }
        ComputeMemberStats(place);
        UpdateCharacterStats(place);
        UpdatePartyWideBonuses();
        LoadPartyPortrait(theCharacter, place);
    }
}

/* WHAT IT DOES: Works out the battle values of the whole party.
 * HOW: For each place that is not empty: record and equipment, then materia, then the bonuses
 *      for the whole party.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C25A8 ff7 ComputePartyStats */
void ComputePartyStats(void)
{
    u8 theCharacter;
    int member;
    int unused[3];

    for (member = 0; member < 3; member++) {
        theCharacter = partyMembers[member];
        if (theCharacter == 255) {
            continue;
        }
        ComputeMemberStats(member);
        UpdateCharacterStats(member);
        UpdatePartyWideBonuses();
    }
}

/* WHAT IT DOES: Sets the party's values and the settings of a new game.
 * HOW: Battle speed and both message speeds are 128, the middle. Of the options, bits 0x40 and
 *      1 are set.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C2606 ff7 ResetMenuSettings */
void ResetMenuSettings(void)
{
    int notUsed;
    int i;
    int unused;

    partyLimitsStale = 0;
    UpdatePartyLimits();
    ComputePartyStats();
    battleSpeed = 128;
    battleMessageSpeed = 128;
    fieldMessageSpeed = 128;
    optionFlags = 65;
    for (i = 0; i < 16; i++) {
        buttonOrder[i] = i;
    }
}

/* WHAT IT DOES: Gives three hit points to each party member with the Cat's Bell, as each few
 *      steps do.
 * HOW: Unless the member has all points, the lowest bit is cleared after it, so the number
 *      stays even. That clearing takes the character for the number of the record, which is
 *      wrong for characters who share a record.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C2668 ff7 HealCatsBellWearers */
void HealCatsBellWearers(void)
{
    int member;

    for (member = 0; member < 3; member++) {
        if (partyMembers[member] != 255 && characterRecords[characterRecordNumbers[partyMembers[member]]].accessory + 288 == 315) {
            HealMemberHp(member, 3);
            if (memberStats[member].hp != memberStats[member].maxHp) {
                memberStats[member].hp &= 0xfffe;
                characterRecords[partyMembers[member]].hp &= 0xfffe;
            }
        }
    }
}

/* WHAT IT DOES: Frees the nine portraits after the load screen.
 * HOW: The second loop goes over the party but does nothing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C2762 ff7 FreeSavePortraits */
void FreeSavePortraits(void)
{
    int character;
    int portrait;
    int unusedKept[2];

    for (portrait = 0; portrait < 9; portrait++) {
        if (characterPortraits[portrait]) {
            FreeSpriteAt((int *)((int)&characterPortraits[0] + portrait * 4));
        }
    }
    for (portrait = 0; portrait < 3; portrait++) {
        character = partyMembers[portrait];
        if (character == 255) {
            continue;
        }
    }
}

/* WHAT IT DOES: Does nothing; one of the five routines of the menu module.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C27D9 ff7 MenuModuleEventA */
void MenuModuleEventA(void)
{
}

/* WHAT IT DOES: Does nothing; one of the five routines of the menu module.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C27DE ff7 MenuModuleEventB */
void MenuModuleEventB(void)
{
}

/* WHAT IT DOES: Runs and draws one frame of the menu and goes back to the module before it at
 *      the end.
 * HOW: Waits until the frame is due, reads the devices (a tutorial does that itself), clears
 *      the picture, runs the open screen and draws the lists. When the frame before was late,
 *      the first run is done without drawing and a second one follows at once. When the menu is
 *      finished it chooses the next mode: the one after a battle, the new game or the loaded
 *      game after the load screen, the field, or the world map.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006C27E3 ff7 RunMenuModule */
void RunMenuModule(GraphicsState *graphics)
{
    int curFirstPass;
    int redPart;
    int green;
    int bluePart;
    int alphaPart;
    int unused[50];

    if (menuFrameWaits) {
        WaitForMenuFrame((int)graphics);
    }
    if (menuSkipsDrawing) {
        menuFrameWaits = 0;
    } else {
        menuFrameWaits = 1;
    }
    ReadClockCounter((int)menuFrameStart);
    curFirstPass = 1;
    if (!menuTutorialRuns) {
        ReadInputDevices(0);
    }
    AdvanceInstancePool((InstanceRound *)graphics->instancePool);
    ResetSpriteKit((SoftwareRenderer *)graphics->spriteKit);
    bluePart = 0;
    green = 0;
    redPart = 0;
    alphaPart = 0x3f800000;
    SetBackgroundColour((int)&redPart, graphics);
    ClearScreenParts(menuClearsScreen, 1, 0, graphics);
    if (BeginScene(0, graphics)) {
        if (menuSkipsDrawing) {
            SetMenuDrawing(0);
        } else {
            SetMenuDrawing(1);
        }
        RunMenuScreens();
        DrawMenuLists();
        if (1 && menuSkipsDrawing) {
            menuFrameWaits = 1;
            menuSkipsDrawing = 0;
            SetMenuDrawing(1);
            graphics->framesCounted += 1.0;
            AdvanceInstancePool((InstanceRound *)graphics->instancePool);
            ResetSpriteKit((SoftwareRenderer *)graphics->spriteKit);
            ReadClockCounter((int)menuFrameStart);
            if (!menuTutorialRuns) {
                ReadInputDevices(0);
            }
            RunMenuScreens();
            DrawMenuLists();
        }
        EndScene(graphics);
    }
    ClearDrawStats(graphics->drawStats);
    if (menuIsFinished) {
        if (battleResultsDone) {
            currentGameMode = modeAfterBattle;
            battleResultsDone = 0;
            FreeMenuPortraits();
        } else {
            switch (currentGameMode) {
            case 20:
                previousModule = 20;
                if (loadMenuResult) {
                    currentGameMode = 22;
                    loadMenuResult = 0;
                } else {
                    currentGameMode = 21;
                }
                break;
            case 5:
                SyncFieldParty();
                fieldRequestState = 2;
                previousModule = 5;
                battleResultsDone = 0;
                currentGameMode = 1;
                switch (fieldRequest) {
                case 6:
                case 7:
                    FreeCharacterPortraits();
                }
                FreeMenuPortraits();
                break;
            case 3:
                FreeMenuPortraits();
            }
        }
        menuIsFinished = 0;
        ReadGameModeHandlers((GameModeRoutines *)nextModeRoutines, graphics);
        if (worldMenuOpen) {
            nextModeEnter = (int)EnterWorldMap;
            nextModeMouse = (int)StartWorldMapIdle;
            nextModeKeys = (int)StopWorldMapIdle;
            nextModeFrame = (int)UpdateWorldMap;
            nextModeLeave = (int)LeaveWorldMap;
            RequestGameMode((int)nextModeRoutines, graphics);
        } else {
            nextModeEnter = (int)EnterMainMode;
            nextModeMouse = (int)OnMainMouseMove;
            nextModeKeys = (int)OnMainKey;
            nextModeFrame = (int)RunMainMode;
            nextModeLeave = (int)LeaveMainMode;
            RequestGameMode((int)nextModeRoutines, graphics);
        }
    }
    ReadClockCounter((int)menuClockNow);
    SubtractClockTime((int)menuClockNow, (int)menuFrameStart, (int)menuFrameTime);
    menuFrameTicks = ClockTimeToDouble((ClockReading *)menuFrameTime);
    UpdateSound();
}

/* WHAT IT DOES: Draws all lists of the menu in their order.
 * HOW: First the lists without transparency: grounds, windows, letters and portraits, of the
 *      party or of all characters. Then the half transparent and glowing ones, and last the
 *      black cover. Does nothing in a frame that is left out.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C2B93 ff7 DrawMenuLists */
void DrawMenuLists(void)
{
    GraphicsState *graphics;

    if (!IsMenuDrawing()) {
    } else {
        graphics = GetGraphicsState();
        StartDrawPass(0, graphics);
        SetRenderFeature(2, 0, graphics);
        DrawSprite(plainBoxes, graphics);
        DrawSpriteBlocks(opaqueShapes, graphics);
        if (isLowResolution != 1) {
            DrawSpriteBlocks((DrawingList *)windowTextureA, graphics);
            DrawSpriteBlocks((DrawingList *)windowTextureC, graphics);
            DrawSpriteBlocks(windowFrameTexture, graphics);
            DrawSpriteBlocks(windowTextureB, graphics);
            DrawSpriteBlocks(windowTextureD, graphics);
            DrawSpriteBlocks((DrawingList *)fontTextureA, graphics);
            DrawSpriteBlocks((DrawingList *)fontTextureB, graphics);
        } else {
            DrawSpriteBlocks(windowTextureLow, graphics);
            DrawSpriteBlocks(windowFrameTexture, graphics);
            DrawSpriteBlocks(fontTextureLow, graphics);
        }
        if (currentMenuScreen == 9 || separateScreenOpen) {
            DrawSpriteBlocks((DrawingList *)characterPortraits[0], graphics);
            DrawSpriteBlocks(barretPortrait, graphics);
            DrawSpriteBlocks(tifaPortrait, graphics);
            DrawSpriteBlocks(aerithPortrait, graphics);
            DrawSpriteBlocks(redPortrait, graphics);
            DrawSpriteBlocks(yuffiePortrait, graphics);
            DrawSpriteBlocks(caitSithPortrait, graphics);
            DrawSpriteBlocks(vincentPortrait, graphics);
            DrawSpriteBlocks(cidPortrait, graphics);
        } else {
            DrawSpriteBlocks((DrawingList *)partyPortraits[0], graphics);
            DrawSpriteBlocks(partyPortraitSecond, graphics);
            DrawSpriteBlocks(partyPortraitThird, graphics);
        }
        if (currentGameMode == 20) {
            SetRenderFeature(2, 1, graphics);
            DrawSpriteBlocks(titlePicture, graphics);
            ForgetSpriteBlocks(titlePicture);
        }
        StartDrawPass(1, graphics);
        SetRenderFeature(2, 0, graphics);
        DrawSpriteBlocks(blendedBoxes, graphics);
        DrawSpriteBlocks(blendedShapes, graphics);
        DrawSpriteBlocks(glowShapes, graphics);
        if (isLowResolution != 1) {
            DrawSpriteBlocks(windowTextureAHalf, graphics);
            DrawSpriteBlocks((DrawingList *)windowTextureAGlow, graphics);
            DrawSpriteBlocks((DrawingList *)windowTextureCGlow, graphics);
            DrawSpriteBlocks((DrawingList *)windowTextureBGlow, graphics);
            DrawSpriteBlocks((DrawingList *)windowTextureDGlow, graphics);
        } else {
            DrawSpriteBlocks(windowTextureLowHalf, graphics);
            DrawSpriteBlocks((DrawingList *)windowTextureLowGlow, graphics);
        }
        SetRenderFeature(9, 1, graphics);
        DrawSpriteBlocks(fadeBoxes, graphics);
        SetViewport(menuOriginX, menuOriginY, menuWidth, menuHeight, graphics);
    }
}

/* WHAT IT DOES: Turns plain text into letters of the menu, for the values on the test display.
 * HOW: Each letter is 32 less than in ASCII; 255 ends the text.
 * Entry: place for the letters, the plain text.
 * Exit: nothing. */
/* @implements 0x006C2F20 ff7 EncodeDebugText */
void EncodeDebugText(u8 *letters, s8 *plainText)
{
    int letter;

    letter = 0;
    while (plainText[letter]) {
        letters[letter] = *(u8 *)((char *)plainText + letter) - 32;
        letter++;
    }
    letters[letter] = 255;
}

/* WHAT IT DOES: Shows inner values of the menu as a test display: cursor, frames, state, slide,
 *      fade and frames per second. Nothing calls it.
 * HOW: Also adds a second to the time played every 60 rounds of the main loop.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C2F65 ff7 DrawMenuDebugValues */
void DrawMenuDebugValues(void)
{
    int thisDigits[5];
    int letters[5];
    GraphicsState *graphics;
    int unused[2];

    graphics = GetGraphicsState();
    playSeconds += !((int)graphics->roundsCounted % 60);
    if (isLowResolution != 1) {
        DrawNumber(320, 0, mainMenuCursorRows[0].row, 2, 7, 0);
        DrawNumber(360, 0, battleResultFrames, 10, 7, 0);
        DrawNumber(600, 0, menuMaySkip, 2, 6, 0);
    } else {
        DrawNumberLow(160, 0, mainMenuCursorRows[0].row, 2, 7, 0);
        DrawNumberLow(180, 0, battleResultFrames, 10, 7, 0);
        DrawNumberLow(300, 0, menuMaySkip, 2, 6, 0);
    }
    if (isLowResolution != 1) {
        _itoa(mainMenuState, (int)thisDigits, 10);
        EncodeDebugText((u8 *)letters, (s8 *)thisDigits);
        DrawMenuText(0, 240, (char *)letters, 0, 0);
        _itoa(menuSlideStep, (int)thisDigits, 10);
        EncodeDebugText((u8 *)letters, (s8 *)thisDigits);
        DrawMenuText(0, 270, (char *)letters, 0, 0);
        _itoa(menuTitleFade, (int)thisDigits, 10);
        EncodeDebugText((u8 *)letters, (s8 *)thisDigits);
        DrawMenuText(0, 130, (char *)letters, 0, 0);
        _itoa(menuTransition, (int)thisDigits, 10);
        EncodeDebugText((u8 *)letters, (s8 *)thisDigits);
        DrawMenuText(0, 190, (char *)letters, 0, 0);
        _itoa(menuSlide, (int)thisDigits, 10);
        EncodeDebugText((u8 *)letters, (s8 *)thisDigits);
        DrawMenuText(0, 310, (char *)letters, 0, 0);
        DrawNumber(0, 0, (int)(graphics->framesPerSecond + 0.5), 2, 7, 0);
    } else {
        _itoa(mainMenuState, (int)thisDigits, 10);
        EncodeDebugText((u8 *)letters, (s8 *)thisDigits);
        DrawMenuTextLow(0, 120, (char *)letters, 0, 0);
        _itoa(menuSlideStep, (int)thisDigits, 10);
        EncodeDebugText((u8 *)letters, (s8 *)thisDigits);
        DrawMenuTextLow(0, 135, (char *)letters, 0, 0);
        _itoa(menuTitleFade, (int)thisDigits, 10);
        EncodeDebugText((u8 *)letters, (s8 *)thisDigits);
        DrawMenuTextLow(0, 65, (char *)letters, 0, 0);
        _itoa(menuTransition, (int)thisDigits, 10);
        EncodeDebugText((u8 *)letters, (s8 *)thisDigits);
        DrawMenuTextLow(0, 95, (char *)letters, 0, 0);
        _itoa(menuSlide, (int)thisDigits, 10);
        EncodeDebugText((u8 *)letters, (s8 *)thisDigits);
        DrawMenuTextLow(0, 155, (char *)letters, 0, 0);
        DrawNumberLow(0, 0, (int)(graphics->framesPerSecond + 0.5), 2, 7, 0);
    }
}

/* WHAT IT DOES: Loads the portraits of the party when the menu opens.
 * HOW: Leaves out empty places.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C32FA ff7 LoadMenuPortraits */
void LoadMenuPortraits(void)
{
    u8 theCharacter;
    int member;

    for (member = 0; member < 3; member++) {
        theCharacter = partyMembers[member];
        if (theCharacter == 255) {
            continue;
        }
        LoadPartyPortrait(theCharacter, member);
    }
}

/* WHAT IT DOES: Frees the portraits of the party when the menu ends.
 * HOW: Only those that are loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C3351 ff7 FreeMenuPortraits */
void FreeMenuPortraits(void)
{
    int member;

    for (member = 0; member < 3; member++) {
        if (partyPortraits[member]) {
            FreeSpriteAt((int *)((int)&partyPortraits[0] + member * 4));
        }
    }
}

/* WHAT IT DOES: Starts all drawing lists of the menu anew.
 * HOW: Goes over the pictures of the screen size in use, the lists for plain shapes and the
 *      portraits.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C3393 ff7 ForgetMenuLists */
void ForgetMenuLists(void)
{
    int portrait;

    if (ReadScreenSizeMode() == 2) {
        ForgetSpriteBlocks((DrawingList *)fontTextureA);
        ForgetSpriteBlocks((DrawingList *)fontTextureB);
        ForgetSpriteBlocks((DrawingList *)windowTextureA);
        ForgetSpriteBlocks(windowTextureB);
        ForgetSpriteBlocks((DrawingList *)windowTextureC);
        ForgetSpriteBlocks(windowTextureD);
        ForgetSpriteBlocks(windowTextureAHalf);
        ForgetSpriteBlocks((DrawingList *)windowTextureAGlow);
        ForgetSpriteBlocks((DrawingList *)windowTextureBGlow);
        ForgetSpriteBlocks((DrawingList *)windowTextureCGlow);
        ForgetSpriteBlocks((DrawingList *)windowTextureDGlow);
    } else {
        ForgetSpriteBlocks(fontTextureLow);
        ForgetSpriteBlocks(windowTextureLow);
        ForgetSpriteBlocks(windowTextureLowHalf);
        ForgetSpriteBlocks((DrawingList *)windowTextureLowGlow);
    }
    ForgetSpriteBlocks(windowFrameTexture);
    ForgetSpriteBlocks(opaqueShapes);
    ForgetSpriteBlocks(blendedShapes);
    ForgetSpriteBlocks(glowShapes);
    ResetSprite((DrawingList *)plainBoxes);
    ForgetSpriteBlocks(blendedBoxes);
    ForgetSpriteBlocks(glowBoxes);
    ForgetSpriteBlocks(fadeBoxes);
    for (portrait = 0; portrait < 3; portrait++) {
        if (partyPortraits[portrait]) {
            ForgetSpriteBlocks((DrawingList *)partyPortraits[portrait]);
        }
    }
    for (portrait = 0; portrait < 9; portrait++) {
        if (characterPortraits[portrait]) {
            ForgetSpriteBlocks((DrawingList *)characterPortraits[portrait]);
        }
    }
}

/* WHAT IT DOES: Loads the pictures and sets the start values when the menu begins.
 * HOW: Loads the portraits only for the results of a battle, the main menu and the world map;
 *      the other screens load their own. Works out how long a frame may take and the place of
 *      the picture: 320 by 240, the same in the middle of 640 by 480, or the full 640 by 480.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006C3570 ff7 EnterMenuModule */
void EnterMenuModule(GraphicsClockPart *graphics)
{
    int screenMode;

    LogText("START OF MENU SYSTEM!!!\n");
    SetSoundChannelVolume(127, 5);
    usesMenuFont = 1;
    LoadMenuTextures(1);
    if (screenChangeStep == 4) {
        LoadMenuPortraits();
    } else {
        switch (currentGameMode) {
        case 5:
            switch (fieldRequest) {
            case 9:
                LoadMenuPortraits();
            }
            break;
        case 3:
            LoadMenuPortraits();
        }
    }
    menuFrameClocks = graphics->clockFrequency / menuFramesPerSecond;
    screenMode = ReadScreenSizeMode();
    if (!screenMode) {
        menuOriginX = 0;
        menuOriginY = 0;
        menuWidth = 320;
        menuHeight = 240;
        isLowResolution = 1;
    } else if (screenMode == 1) {
        menuOriginX = 160;
        menuOriginY = 120;
        menuWidth = 320;
        menuHeight = 240;
        isLowResolution = 1;
    } else {
        menuOriginX = 0;
        menuOriginY = 0;
        menuWidth = 640;
        menuHeight = 480;
        isLowResolution = 0;
    }
    switch (currentGameMode) {
    case 20:
        menuClearsScreen = 1;
        break;
    case 5:
        switch ((u32)fieldRequest) {
        case 7:
            ResetPhsMenu();
        case 6:
            menuClearsScreen = 0;
            break;
        case 8:
        case 14:
            menuClearsScreen = 1;
        }
    }
    SetMenuFrameSkip(1);
    SetMenuDrawing(1);
    menuSkipsDrawing = 0;
    menuFrameWaits = 0;
    mainMenuStarted = 0;
    separateScreenOpen = mainMenuStarted;
}

/* WHAT IT DOES: Frees what the menu loaded when it ends.
 * HOW: The memory of the save file is freed after the load screen and the save screen. Then the
 *      pictures are changed back to the set for the game.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C3773 ff7 LeaveMenuModule */
void LeaveMenuModule(void)
{
    if (!worldMenuOpen) {
        if (previousModule == 20 || currentGameMode == 20) {
            if (titlePicture) {
                FreeSpriteAt((int *)&titlePicture);
            }
            if (currentGameMode == 20) {
                FreeSaveFileData();
            }
        } else if (currentGameMode == 5 && (fieldRequest == 14 || currentMenuScreen == 10)) {
            FreeSaveFileData();
        }
    }
    ForgetMenuLists();
    LoadMenuTextures(0);
    usesMenuFont = 0;
    LogText("END OF MENU SYSTEM!!!\n");
}

/* WHAT IT DOES: Lays a black cover over the whole picture of the menu, to make it dark and
 *      bright.
 * HOW: One rectangle with four corners in the list of the cover. Nothing is drawn in a frame
 *      that is left out.
 * Entry: strength, 0 clear to 255 black; depth.
 * Exit: nothing. */
/* @implements 0x006C380E ff7 DrawMenuCover */
void DrawMenuCover(u8 strength, int depth)
{
    ScreenVertex *coverLowerRight;
    ScreenVertex *myCoverUpperRight;
    ScreenVertex *coverLowerLeft;
    ScreenVertex *coverUpperLeft;
    int oneCoverColour[1];

    if (menuSkipsDrawing) {
    } else {
        *(u8 *)oneCoverColour = 0;
        *(u8 *)((char *)oneCoverColour + 1) = oneCoverColour[0];
        *(u8 *)((char *)oneCoverColour + 2) = *(u8 *)((char *)oneCoverColour + 1);
        *(u8 *)((char *)oneCoverColour + 3) = strength;
        if (ReserveSpritePrimitives(1, fadeBoxes)) {
            coverUpperLeft = fadeBoxes->currentVertices;
            coverUpperLeft->x = (float)menuOriginX + 0.0f;
            coverUpperLeft->y = (float)menuOriginY + 0.0f;
            coverUpperLeft->z = depth;
            coverUpperLeft->rhw = 0x3f800000;
            coverUpperLeft->colour = oneCoverColour[0];
            coverUpperLeft->specular = -0x1000000;
            coverLowerLeft = fadeBoxes->currentVertices + 1;
            coverLowerLeft->x = (float)menuOriginX + 0.0f;
            coverLowerLeft->y = (float)menuOriginY + 0.0f + (float)menuHeight;
            coverLowerLeft->z = depth;
            coverLowerLeft->rhw = 0x3f800000;
            coverLowerLeft->colour = oneCoverColour[0];
            coverLowerLeft->specular = -0x1000000;
            myCoverUpperRight = fadeBoxes->currentVertices + 2;
            myCoverUpperRight->x = (float)menuOriginX + 0.0f + (float)menuWidth;
            myCoverUpperRight->y = (float)menuOriginY + 0.0f;
            myCoverUpperRight->z = depth;
            myCoverUpperRight->rhw = 0x3f800000;
            myCoverUpperRight->colour = oneCoverColour[0];
            myCoverUpperRight->specular = -0x1000000;
            coverLowerRight = fadeBoxes->currentVertices + 3;
            coverLowerRight->x = (float)menuOriginX + 0.0f + (float)menuWidth;
            coverLowerRight->y = (float)menuOriginY + 0.0f + (float)menuHeight;
            coverLowerRight->z = depth;
            coverLowerRight->rhw = 0x3f800000;
            coverLowerRight->colour = oneCoverColour[0];
            coverLowerRight->specular = -0x1000000;
        }
    }
}

/* WHAT IT DOES: Sets whether the menu clears the screen before each frame.
 * HOW: Stores the flag.
 * Entry: not 0 to clear.
 * Exit: nothing. */
/* @implements 0x006C39C8 ff7 SetMenuClearsScreen */
void SetMenuClearsScreen(int clears)
{
    menuClearsScreen = clears;
}

/* WHAT IT DOES: Draws the collected portraits of all characters at once and empties their
 *      lists.
 * HOW: For the save list, whose portraits belong to a limited part of the screen.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C39D5 ff7 FlushCharacterPortraits */
void FlushCharacterPortraits(void)
{
    int i;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    StartDrawPass(0, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks((DrawingList *)characterPortraits[0], graphics);
    DrawSpriteBlocks(barretPortrait, graphics);
    DrawSpriteBlocks(tifaPortrait, graphics);
    DrawSpriteBlocks(aerithPortrait, graphics);
    DrawSpriteBlocks(redPortrait, graphics);
    DrawSpriteBlocks(yuffiePortrait, graphics);
    DrawSpriteBlocks(caitSithPortrait, graphics);
    DrawSpriteBlocks(vincentPortrait, graphics);
    DrawSpriteBlocks(cidPortrait, graphics);
    for (i = 0; i < 9; i++) {
        ForgetSpriteBlocks((DrawingList *)characterPortraits[i]);
    }
}

/* WHAT IT DOES: Waits until the next frame of the menu is due, and notes when it is late.
 * HOW: After a frame that was drawn in time it waits for the rest. When the frame was late and
 *      the menu may leave out drawing, the next run is without drawing; after such a run the
 *      wait is shorter by the time that was lost. The first measure has 274088.3 ticks taken
 *      off; why is not known.
 * Entry: a value that is not used.
 * Exit: nothing. */
/* @implements 0x006C3ADA ff7 WaitForMenuFrame */
void WaitForMenuFrame(int unusedValue)
{
    int clockElapsed[2];
    double ticksElapsed[1];

    *(int *)ticksElapsed = 0;
    *(int *)((char *)ticksElapsed + 4) = 0;
    ReadClockCounter((int)menuClockNow);
    SubtractClockTime((int)menuClockNow, (int)menuFrameStart, (int)clockElapsed);
    ticksElapsed[0] = ClockTimeToDouble((ClockReading *)clockElapsed) - 274088.3;
    if (!menuSkipsDrawing) {
        if (ticksElapsed[0] <= menuFrameClocks) {
            while (ticksElapsed[0] < menuFrameClocks) {
                ReadClockCounter((int)menuClockNow);
                SubtractClockTime((int)menuClockNow, (int)menuFrameStart, (int)clockElapsed);
                ticksElapsed[0] = ClockTimeToDouble((ClockReading *)clockElapsed);
            }
            menuSkipsDrawing = 0;
            *(int *)&menuFrameOverrun = 0;
            menuFrameOverrunHigh = 0;
        } else {
            menuFrameOverrun = ticksElapsed[0] - menuFrameClocks;
            if (GetMenuFrameSkip()) {
                menuSkipsDrawing = 1;
            } else {
                menuSkipsDrawing = 0;
            }
        }
    } else {
        while (menuFrameClocks - menuFrameOverrun > ticksElapsed[0]) {
            ReadClockCounter((int)menuClockNow);
            SubtractClockTime((int)menuClockNow, (int)menuFrameStart, (int)clockElapsed);
            ticksElapsed[0] = ClockTimeToDouble((ClockReading *)clockElapsed);
        }
        menuSkipsDrawing = 0;
        *(int *)&menuFrameOverrun = 0;
        menuFrameOverrunHigh = 0;
    }
}

/* WHAT IT DOES: Runs the screen that is asked for, for one frame.
 * HOW: The results of a battle come from the change of screen. Else the game mode and the
 *      request of the field choose: load screen, name, party, shop, main menu with or without a
 *      tutorial, save screen, or keeping the party aside and putting it back, which is done in
 *      one frame.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C3C43 ff7 RunMenuScreens */
void RunMenuScreens(void)
{
    switch (screenChangeStep) {
    case 0:
        break;
    case 4:
        RunBattleResults();
    }
    switch (currentGameMode) {
    case 20:
        loadMenuResult = 0;
        loadMenuResult = RunLoadRequest();
        break;
    case 5:
        switch (fieldRequest) {
        case 6:
            RunNameRequest(fieldRequestValue);
            break;
        case 7:
            RunPhsRequest(fieldRequestValue);
            break;
        case 8:
            RunShopRequest(fieldRequestValue);
            break;
        case 9:
            if (fieldRequestValue == 1) {
                RunMainMenu(fieldTutorialScript);
            } else {
                RunMainMenu(0);
            }
            break;
        case 14:
            RunSaveRequest();
            break;
        case 18:
            RunStorePartyRequest(fieldRequestValue);
            menuIsFinished = 1;
            break;
        case 19:
            RunRestorePartyRequest(fieldRequestValue);
            menuIsFinished = 1;
        }
        break;
    case 3:
        RunMainMenu(0);
    }
}

/* WHAT IT DOES: Tells whether the menu may add to the drawing lists in this step.
 * HOW: Reads the flag.
 * Entry: none.
 * Exit: not 0 when it may. */
/* @implements 0x006C3DB2 ff7 IsMenuDrawing */
int IsMenuDrawing(void)
{
    return menuDrawingOn;
}

/* WHAT IT DOES: Sets whether the menu may add to the drawing lists.
 * HOW: Stores the flag.
 * Entry: not 0 when it may.
 * Exit: nothing. */
/* @implements 0x006C3DBC ff7 SetMenuDrawing */
void SetMenuDrawing(int isOn)
{
    menuDrawingOn = isOn;
}

/* WHAT IT DOES: Sets whether the menu may leave out drawing when it is late.
 * HOW: Stores the flag; screens clear it before they fade out.
 * Entry: not 0 when it may.
 * Exit: nothing. */
/* @implements 0x006C3DC9 ff7 SetMenuFrameSkip */
void SetMenuFrameSkip(int isOn)
{
    menuMaySkip = isOn;
}

/* WHAT IT DOES: Tells whether the menu may leave out drawing when it is late.
 * HOW: Reads the flag.
 * Entry: none.
 * Exit: not 0 when it may. */
/* @implements 0x006C3DD6 ff7 GetMenuFrameSkip */
int GetMenuFrameSkip(void)
{
    return menuMaySkip;
}
