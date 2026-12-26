#include "game.h"

/* WHAT IT DOES: Sets the start values of the limit menu.
 * HOW: Starts in the row at the top, takes over the member the other screens show, sets up the
 *      cursors for that row and for the four levels, and chooses the window places for the
 *      screen size.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F8260 ff7 OpenLimitMenu */
void OpenLimitMenu(void)
{
    InitMenuCursor((MenuCursor *)&limitSetColumn, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0, 0);
    InitMenuCursor((MenuCursor *)&limitCursorRows[0].nextColumn, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0, 0);
    limitMenuState = 1;
    limitMember = menuMember;
    if (isLowResolution != 1) {
        limitRects = (MenuRects *)limitWindowRects;
    } else {
        limitRects = (MenuRects *)limitWindowRectsLow;
    }
}

/* WHAT IT DOES: Draws the limit menu and handles its input, for one frame.
 * HOW: Marks which of the four levels the character has a limit of, draws them, and then runs
 *      the step in limitMenuState: 0 choose a level to set, 1 the row at the top, 2 choose a
 *      level to look at, 3 its limits, 4 the question before the change. A yes copies the three
 *      limits of the level to the character's battle data and empties the limit gauge. The
 *      drawing stands there twice, for the 640 by 480 and the 320 by 240 screen.
 * Entry: frame counter; its bit 1 makes the cursors that wait blink.
 * Exit: nothing. */
/* @implements 0x006F82EA ff7 RunLimitMenu */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void RunLimitMenu(int frame)
{
    int attackData;
    int knownCount;
    int row;
    int columnHeld;
    int myLimit;
    u8 levelKnown[4];
    int colourHere;

    for (columnHeld = 0; columnHeld < 4; columnHeld++) {
        levelKnown[columnHeld] = 0;
        for (row = 0; row < 3; row++) {
            if (characterRecords[characterRecordNumbers[partyMembers[limitMember]]].limitsLearned & 1 << columnHeld * 3 + row) {
                levelKnown[columnHeld] = 1;
            }
        }
    }
    attackData = (int)limitAttackRecords;
    if (isLowResolution != 1) {
        DrawMenuTitle(menuTitleNumber);
        if (!GetMenuTransition()) {
            switch ((u32)limitMenuState) {
            case 0:
                if (frame & 2) {
                    DrawMenuHand(limitCursorRows[0].nextColumn * 80 + 293, 84, 0x3dcccccd);
                }
                DrawMenuHand(limitSetColumn * 292, limitRects->window1Y + limitCursorRows[0].row * 137 + 81, 0x3dcccccd);
                DrawMenuText(42, limitRects->window1Y + 13, "3ET", 7, 0x3dcccccd);
                break;
            case 1:
                DrawMenuHand(limitCursorRows[0].nextColumn * 80 + 293, 84, 0x3dcccccd);
                break;
            case 2:
                if (frame & 2) {
                    DrawMenuHand(limitCursorRows[0].nextColumn * 80 + 293, 84, 0x3dcccccd);
                }
                DrawMenuHand(limitLookColumn * 292, limitRects->window1Y + limitLookRow * 137 + 82, 0x3dcccccd);
                DrawMenuText(42, limitRects->window1Y + 13, "3ELECT", 7, 0x3dcccccd);
                break;
            case 3:
                if (frame & 2) {
                    DrawMenuHand(limitCursorRows[0].nextColumn * 80 + 293, 84, 0);
                }
                DrawMenuHand(limitLookColumn * 292 + 28, limitRects->window1Y + 9 + limitLookRow * 137 + limitListRow * 34 + 96, 0);
                DrawMenuText(42, limitRects->window1Y + 13, (char *)GetKernelText(3, GetCharacterLimitAttack(characterRecordNumbers[partyMembers[limitMember]], limitLookColumn * 3 + limitLookRow * 6 + limitListRow), 0), 7, 0x3dced917);
                break;
            case 4:
                DrawMenuHand(limitRects->window3X + 88, limitRects->window3Y + limitAnswerRow * 26 + 120, 0);
                DrawMenuText(limitRects->window3X + 14, limitRects->window3Y + 13, "4O", 7, 0);
                DrawMenuText(limitRects->window3X + 14, limitRects->window3Y + 47, "IT", 7, 0);
                DrawMenuText(limitRects->window3X + 14, limitRects->window3Y + 81, "#HANGE", 7, 0);
                DrawMenuText(limitRects->window3X + 134, limitRects->window3Y + 116, limitYesText, 7, 0);
                DrawMenuText(limitRects->window3X + 134, limitRects->window3Y + 141, limitNoText, 7, 0);
                DrawMenuWindow((MenuRects *)((int)limitRects + 24), 0.0f);
            }
        }
        DrawLimitMenuHeader(frame);
        for (row = 0; row < 2; row++) {
            for (columnHeld = 0; columnHeld < 2; columnHeld++) {
                if (levelKnown[row * 2 + columnHeld]) {
                    colourHere = 7;
                } else {
                    colourHere = 0;
                }
                DrawMenuText(columnHeld * 292 + 56, limitRects->window2Y + row * 137 + 30, (char *)((row * 2 + columnHeld) * 36 + (int)limitLevelTexts), colourHere, 0x3e99999a);
                for (myLimit = 0; myLimit < 3; myLimit++) {
                    if (characterRecords[characterRecordNumbers[partyMembers[limitMember]]].limitsLearned & 1 << columnHeld * 3 + row * 6 + myLimit) {
                        DrawMenuText(columnHeld * 293 + 75, limitRects->window2Y + 13 + row * 137 + myLimit * 34 + 43, (char *)GetKernelText(3, GetCharacterLimitAttack(characterRecordNumbers[partyMembers[limitMember]], columnHeld * 3 + row * 6 + myLimit), 8), colourHere, 0x3dced917);
                    }
                }
            }
        }
        DrawMenuWindow(limitRects, 0.101f);
        DrawMenuWindow((MenuRects *)((int)limitRects + 8), 0.201f);
        DrawMenuWindow((MenuRects *)((int)limitRects + 16), 0.301f);
    } else {
        DrawMenuTitleLow(menuTitleNumber);
        if (!GetMenuTransition()) {
            switch ((u32)limitMenuState) {
            case 0:
                if (frame & 2) {
                    DrawMenuHandLow(limitCursorRows[0].nextColumn * 40 + 147, 42, 0x3dcccccd);
                }
                DrawMenuHandLow(limitSetColumn * 146, limitRects->window1Y + limitCursorRows[0].row * 69 + 41, 0x3dcccccd);
                DrawMenuTextLow(21, limitRects->window1Y + 7, "3ET", 7, 0x3dcccccd);
                break;
            case 1:
                DrawMenuHandLow(limitCursorRows[0].nextColumn * 40 + 147, 42, 0x3dcccccd);
                break;
            case 2:
                if (frame & 2) {
                    DrawMenuHandLow(limitCursorRows[0].nextColumn * 40 + 147, 42, 0x3dcccccd);
                }
                DrawMenuHandLow(limitLookColumn * 146, limitRects->window1Y + limitLookRow * 69 + 42, 0x3dcccccd);
                DrawMenuTextLow(21, limitRects->window1Y + 7, "3ELECT", 7, 0x3dcccccd);
                break;
            case 3:
                if (frame & 2) {
                    DrawMenuHandLow(limitCursorRows[0].nextColumn * 40 + 147, 42, 0);
                }
                DrawMenuHandLow(limitLookColumn * 146 + 14, limitRects->window1Y + 5 + limitLookRow * 69 + limitListRow * 17 + 48, 0);
                DrawMenuTextLow(21, limitRects->window1Y + 7, (char *)GetKernelText(3, GetCharacterLimitAttack(characterRecordNumbers[partyMembers[limitMember]], limitLookColumn * 3 + limitLookRow * 6 + limitListRow), 0), 7, 0x3dced917);
                break;
            case 4:
                DrawMenuHandLow(limitRects->window3X + 44, limitRects->window3Y + limitAnswerRow * 13 + 61, 0);
                DrawMenuTextLow(limitRects->window3X + 7, limitRects->window3Y + 7, "4O", 7, 0);
                DrawMenuTextLow(limitRects->window3X + 7, limitRects->window3Y + 24, "IT", 7, 0);
                DrawMenuTextLow(limitRects->window3X + 7, limitRects->window3Y + 41, "#HANGE", 7, 0);
                DrawMenuTextLow(limitRects->window3X + 67, limitRects->window3Y + 58, limitYesText, 7, 0);
                DrawMenuTextLow(limitRects->window3X + 67, limitRects->window3Y + 71, limitNoText, 7, 0);
                DrawMenuWindowLow((MenuRects *)((int)limitRects + 24), 0.0f);
            }
        }
        DrawLimitMenuHeaderLow(frame);
        for (row = 0; row < 2; row++) {
            for (columnHeld = 0; columnHeld < 2; columnHeld++) {
                if (levelKnown[row * 2 + columnHeld]) {
                    colourHere = 7;
                } else {
                    colourHere = 0;
                }
                DrawMenuTextLow(columnHeld * 146 + 28, limitRects->window2Y + row * 69 + 15, (char *)((row * 2 + columnHeld) * 36 + (int)limitLevelTexts), colourHere, 0x3e99999a);
                for (myLimit = 0; myLimit < 3; myLimit++) {
                    if (characterRecords[characterRecordNumbers[partyMembers[limitMember]]].limitsLearned & 1 << columnHeld * 3 + row * 6 + myLimit) {
                        DrawMenuTextLow(columnHeld * 146 + 38, limitRects->window2Y + 7 + row * 69 + myLimit * 17 + 22, (char *)GetKernelText(3, GetCharacterLimitAttack(characterRecordNumbers[partyMembers[limitMember]], columnHeld * 3 + row * 6 + myLimit), 8), colourHere, 0x3dced917);
                    }
                }
            }
        }
        DrawMenuWindowLow(limitRects, 0.101f);
        DrawMenuWindowLow((MenuRects *)((int)limitRects + 8), 0.201f);
        DrawMenuWindowLow((MenuRects *)((int)limitRects + 16), 0.301f);
    }
    if (!GetMenuTransition() && !IsMenuMessageOpen()) {
        MoveMenuCursor((MenuCursor *)(limitMenuState * 56 + (int)&limitSetColumn));
        switch ((u32)limitMenuState) {
        case 0:
            if (AreButtonsPressed(64)) {
                limitMenuState = 1;
            } else {
                if (AreButtonsPressed(32)) {
                    if (levelKnown[limitCursorRows[0].row * 2 + limitSetColumn]) {
                        InitMenuCursor((MenuCursor *)limitAnswerCursor, 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
                        limitMenuState = 4;
                    } else {
                        PlaySoundEffect(3);
                    }
                }
            }
            break;
        case 1:
            if (AreButtonsPressed(64)) {
                PlaySoundEffect(4);
                StartMenuTransition(5, 0);
                SetMenuScreen(0);
            } else {
                if (AreButtonsPressed(32)) {
                    if (!limitCursorRows[0].nextColumn) {
                        InitMenuCursor((MenuCursor *)&limitSetColumn, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0, 0);
                        limitMenuState = 0;
                    } else {
                        InitMenuCursor((MenuCursor *)&limitLookColumn, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0, 0);
                        limitMenuState = 2;
                    }
                } else {
                    if (IsMenuButtonRepeated(4)) {
                        PlaySoundEffect(1);
                        do {
                            limitMember--;
                            if (limitMember < 0) {
                                limitMember = 2;
                            }
                        } while (partyMembers[limitMember] == 255);
                    } else {
                        if (IsMenuButtonRepeated(8)) {
                            PlaySoundEffect(1);
                            do {
                                limitMember++;
                                if (limitMember > 2) {
                                    limitMember = 0;
                                }
                            } while (partyMembers[limitMember] == 255);
                        }
                    }
                }
            }
            break;
        case 2:
            if (AreButtonsPressed(32)) {
                if (levelKnown[limitLookRow * 2 + limitLookColumn]) {
                    limitMenuState = 3;
                    row = 0;
                    for (knownCount = row; row < 3; row++) {
                        if (characterRecords[characterRecordNumbers[partyMembers[limitMember]]].limitsLearned & 1 << (limitLookRow * 2 + limitLookColumn) * 3 + row) {
                            knownCount++;
                        }
                    }
                    InitMenuCursor((MenuCursor *)limitListCursor, 0, 0, 1, knownCount, 0, 0, 1, knownCount, 0, 0, 0, 1, 0, 0);
                } else {
                    PlaySoundEffect(3);
                }
            } else {
                if (AreButtonsPressed(64)) {
                    limitMenuState = 1;
                    PlaySoundEffect(4);
                }
            }
            break;
        case 3:
            if (AreButtonsPressed(64)) {
                limitMenuState = 2;
                PlaySoundEffect(4);
            }
            break;
        case 4:
            if (AreButtonsPressed(32)) {
                if (!limitCursorRows[limitMenuState].row) {
                    PlaySoundEffect(1);
                    characterRecords[characterRecordNumbers[partyMembers[limitMember]]].limitGauge = 0;
                    for (myLimit = 0; myLimit < 3; myLimit++) {
                        *(u8 *)((char *)memberStats + limitMember * 1088 + myLimit + 171) = GetCharacterLimitAttack(characterRecordNumbers[partyMembers[limitMember]], limitSetColumn * 3 + limitCursorRows[0].row * 6 + myLimit);
                        memcpy((void *)((int)memberLimitRecords + limitMember * 0x440 + myLimit * 28), (const void *)(attackData + GetCharacterLimitAttack(characterRecordNumbers[partyMembers[limitMember]], limitSetColumn * 3 + limitCursorRows[0].row * 6 + myLimit) * 28), 28);
                    }
                    characterRecords[characterRecordNumbers[partyMembers[limitMember]]].limitLevel = limitCursorRows[0].row * 2 + limitSetColumn + 1;
                    OpenMenuMessage(",IMIT", 7);
                    limitMenuState = 1;
                } else {
                    PlaySoundEffect(1);
                    limitMenuState = 0;
                }
            } else {
                if (IsMenuButtonPressed(64)) {
                    PlaySoundEffect(4);
                    limitMenuState = 0;
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws the upper part of the limit menu, on the 640 by 480 screen: the member,
 *      the limit gauge and level and the two choices.
 * HOW: The gauge is up to 116 pixels wide. A full one runs through eight colours; else it has
 *      one colour for sadness, one for fury and a plain one.
 * Entry: frame counter, for the colours of a full gauge.
 * Exit: nothing. */
/* @implements 0x006F9336 ff7 DrawLimitMenuHeader */
void DrawLimitMenuHeader(int frame)
{
    int gaugeColour;
    u8 recordNumber;

    DrawMemberSummary(109, 20, limitMember, 0x3dcccccd);
    DrawPartyPortrait(18, 9, limitMember, 0x3dcccccd);
    DrawMenuText(327, 19, ",IMIT", 7, 0x3dcccccd);
    recordNumber = characterRecordNumbers[partyMembers[limitMember]];
    if (characterRecords[recordNumber].limitGauge == 255) {
        gaugeColour = limitGaugeColours[frame >> 1 & 7];
    } else if (characterRecords[recordNumber].statusFlags & 0x10) {
        gaugeColour = limitGaugeColours[0];
    } else if (characterRecords[recordNumber].statusFlags & 0x20) {
        gaugeColour = limitGaugeFuryColour;
    } else {
        gaugeColour = -0x7f7fdfb0;
    }
    DrawShadedBar(341, 44, characterRecords[recordNumber].limitGauge * 116 / 256, 11, gaugeColour, 0x3dcccccd);
    DrawMenuSprite(337, 43, 136, 8, 64, 8, 7, 0, 0, 0x3dcccccd);
    DrawNumber(420, 23, characterRecords[characterRecordNumbers[partyMembers[limitMember]]].limitLevel, 1, 7, 0x3dcccccd);
    DrawMenuText(337, 81, limitSetText, 7, 0x3dcccccd);
    DrawMenuText(417, 81, limitCheckText, 7, 0x3dcccccd);
}

/* WHAT IT DOES: Draws the upper part of the limit menu, on the 320 by 240 screen: the member,
 *      the limit gauge and level and the two choices.
 * HOW: The gauge is up to 58 pixels wide. A full one runs through eight colours; else it has
 *      one colour for sadness, one for fury and a plain one.
 * Entry: frame counter, for the colours of a full gauge.
 * Exit: nothing. */
/* @implements 0x006F9504 ff7 DrawLimitMenuHeaderLow */
void DrawLimitMenuHeaderLow(int frame)
{
    int gaugeColour;
    u8 recordNumber;

    DrawMemberSummaryLow(55, 10, limitMember, 0x3dcccccd);
    DrawPartyPortraitLow(9, 5, limitMember, 0x3dcccccd);
    DrawMenuTextLow(164, 10, ",IMIT", 7, 0x3dcccccd);
    recordNumber = characterRecordNumbers[partyMembers[limitMember]];
    if (characterRecords[recordNumber].limitGauge == 255) {
        gaugeColour = limitGaugeColours[frame >> 1 & 7];
    } else if (characterRecords[recordNumber].statusFlags & 0x10) {
        gaugeColour = limitGaugeColours[0];
    } else if (characterRecords[recordNumber].statusFlags & 0x20) {
        gaugeColour = limitGaugeFuryColour;
    } else {
        gaugeColour = -0x7f7fdfb0;
    }
    DrawShadedBarLow(171, 22, characterRecords[recordNumber].limitGauge * 58 / 256, 6, gaugeColour, 0x3dcccccd);
    DrawMenuSpriteLow(169, 22, 136, 8, 64, 8, 7, 0, 0, 0x3dcccccd);
    DrawNumberLow(210, 12, characterRecords[characterRecordNumbers[partyMembers[limitMember]]].limitLevel, 1, 7, 0x3dcccccd);
    DrawMenuTextLow(169, 41, limitSetText, 7, 0x3dcccccd);
    DrawMenuTextLow(209, 41, limitCheckText, 7, 0x3dcccccd);
}

/* WHAT IT DOES: Does nothing.
 * HOW: The function is empty and nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F96D2 ff7 DoNothingAfterLimitHeader */
void DoNothingAfterLimitHeader(void)
{
}

/* WHAT IT DOES: Puts the limit breaks of each party member's chosen level into the member's
 *      battle data.
 * HOW: Writes the numbers of the three attacks and copies the 28 bytes of data of each from
 *      limitAttackRecords.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F96D7 ff7 LoadPartyLimits */
void LoadPartyLimits(void)
{
    int recordNumber;
    int limitRecords;
    int partyPlace;
    int thisLimit;
    int level;

    limitRecords = (int)limitAttackRecords;
    for (partyPlace = 0; partyPlace < 3; partyPlace++) {
        if (partyMembers[partyPlace] == 255) {
            continue;
        }
        recordNumber = characterRecordNumbers[partyMembers[partyPlace]];
        level = characterRecords[recordNumber].limitLevel - 1;
        for (thisLimit = 0; thisLimit < 3; thisLimit++) {
            *(u8 *)((char *)memberStats + partyPlace * 1088 + thisLimit + 171) = GetCharacterLimitAttack(recordNumber, level * 3 + thisLimit);
            *(Block28 *)((char *)memberLimitRecords + partyPlace * 1088 + thisLimit * 28) = *(Block28 *)((char *)limitRecords + GetCharacterLimitAttack(recordNumber, level * 3 + thisLimit) * 28);
        }
    }
}
