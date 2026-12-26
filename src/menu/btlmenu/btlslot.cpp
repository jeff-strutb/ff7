#include "game.h"

/* WHAT IT DOES: Gives Cloud's hit points as a part of 65535.
 * HOW: Looks for character 0 in the three places of the party.
 * Entry: nothing.
 * Exit: the part, or 0 when Cloud is not in the party. */
/* @implements 0x006D2AD0 ff7 GetCloudHpRatio */
int GetCloudHpRatio(void)
{
    int ratio;
    int member;

    for (member = 0; member < 3; member++) {
        if (!partyMembers[member]) {
            ratio = memberStats[member].hp * 0xffff / memberStats[member].maxHp;
            return ratio;
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws the thin gauges under the HP and MP numbers of one party member, on the
 *      640 by 480 screen.
 * HOW: Each gauge gets the lower and the upper of the shown and the real value, so the part in
 *      between can be drawn in another colour while the number runs.
 * Entry: the place in the party.
 * Exit: nothing. */
/* @implements 0x006D2B36 ff7 DrawMemberGauges */
void DrawMemberGauges(s16 member)
{
    s16 gaugePlace[2];
    s16 size[2];
    s16 value[2];
    s16 change[2];
    int oneGaugeColour;
    BattleMemberRecord *battleRecords;

    battleRecords = (BattleMemberRecord *)memberBattleRecords;
    gaugePlace[0] = 288;
    gaugePlace[1] = member * 32 + 364;
    size[0] = 120;
    size[1] = 2;
    value[0] = hpGaugeLower[member] >> 8;
    change[1] = hpGaugeUpper[member] >> 8;
    value[1] = battleRecords[member].maxHp;
    change[0] = hpGaugeChange[member];
    oneGaugeColour = -0x7fff7f01;
    DrawGauge((Gauge *)gaugePlace, 0x3f19999a);
    gaugePlace[0] = 414;
    gaugePlace[1] = member * 32 + 364;
    size[0] = 60;
    size[1] = 2;
    value[0] = mpGaugeLower[member] >> 8;
    change[1] = mpGaugeUpper[member] >> 8;
    value[1] = battleRecords[member].maxMp;
    change[0] = mpGaugeChange[member];
    oneGaugeColour = -0x7fff0080;
    DrawGauge((Gauge *)gaugePlace, 0x3f19999a);
}

/* WHAT IT DOES: Draws the thin gauges under the HP and MP numbers of one party member, on the
 *      320 by 240 screen.
 * HOW: The same as for the larger screen with half the sizes.
 * Entry: the place in the party.
 * Exit: nothing. */
/* @implements 0x006D2C50 ff7 DrawMemberGaugesLow */
void DrawMemberGaugesLow(s16 member)
{
    s16 gaugePlace[2];
    s16 size[2];
    s16 value[2];
    s16 change[2];
    int oneGaugeColour;
    BattleMemberRecord *battleRecords;

    battleRecords = (BattleMemberRecord *)memberBattleRecords;
    gaugePlace[0] = 144;
    gaugePlace[1] = member * 16 + 182;
    size[0] = 60;
    size[1] = 1;
    value[0] = hpGaugeLower[member] >> 8;
    change[1] = hpGaugeUpper[member] >> 8;
    value[1] = battleRecords[member].maxHp;
    change[0] = hpGaugeChange[member];
    oneGaugeColour = -0x7fff7f01;
    DrawGaugeLow((GaugeLow *)gaugePlace, 0x3f19999a);
    gaugePlace[0] = 207;
    gaugePlace[1] = member * 16 + 182;
    size[0] = 30;
    size[1] = 1;
    value[0] = mpGaugeLower[member] >> 8;
    change[1] = mpGaugeUpper[member] >> 8;
    value[1] = battleRecords[member].maxMp;
    change[0] = mpGaugeChange[member];
    oneGaugeColour = -0x7fff0080;
    DrawGaugeLow((GaugeLow *)gaugePlace, 0x3f19999a);
}

/* WHAT IT DOES: Moves the shown HP and MP of the party towards the real ones, and the pulse of
 *      a full time gauge.
 * HOW: Values are kept times 256. The first call takes them as they are. After that a shown
 *      value moves by a 240th of the most the member can have. Keeps for each gauge its lower
 *      and upper end and whether it rises, falls or rests. The pulse goes up and down between 0
 *      and 176 in steps of 4. The test for an empty place looks at the first three records of
 *      the saved game, not at the party.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D2D6A ff7 StepShownHpAndMp */
void StepShownHpAndMp(void)
{
    s16 thisMember;
    int realValue;
    BattleMemberRecord *battleRecords;

    battleRecords = (BattleMemberRecord *)memberBattleRecords;
    if (!shownHpReady) {
        for (thisMember = 0; thisMember < 3; thisMember++) {
            displayedHp[thisMember] = battleRecords[thisMember].hp * 256;
            displayedMp[thisMember] = battleRecords[thisMember].mp * 256;
        }
        shownHpReady = 1;
    }
    timePulse += timePulseStep;
    if (timePulse > 176) {
        timePulseStep = 0 - timePulseStep;
    }
    if (timePulse < 0) {
        timePulse = 0;
        timePulseStep = 0 - timePulseStep;
    }
    for (thisMember = 0; thisMember < 3; thisMember++) {
        if (characterRecords[thisMember].character == 255) {
            continue;
        }
        realValue = battleRecords[thisMember].hp * 256;
        if (displayedHp[thisMember] > realValue) {
            displayedHp[thisMember] -= battleRecords[thisMember].maxHp * 256 / 240;
            if (displayedHp[thisMember] < realValue) {
                displayedHp[thisMember] = battleRecords[thisMember].hp * 256;
            }
            hpGaugeLower[thisMember] = realValue;
            hpGaugeUpper[thisMember] = displayedHp[thisMember];
            hpGaugeChange[thisMember] = 2;
        } else if (displayedHp[thisMember] < realValue) {
            displayedHp[thisMember] += battleRecords[thisMember].maxHp * 256 / 240;
            if (displayedHp[thisMember] > realValue) {
                displayedHp[thisMember] = battleRecords[thisMember].hp * 256;
            }
            hpGaugeLower[thisMember] = displayedHp[thisMember];
            hpGaugeUpper[thisMember] = realValue;
            hpGaugeChange[thisMember] = 1;
        } else {
            hpGaugeLower[thisMember] = realValue;
            hpGaugeUpper[thisMember] = realValue;
            hpGaugeChange[thisMember] = 0;
        }
        realValue = battleRecords[thisMember].mp * 256;
        if (displayedMp[thisMember] > realValue) {
            displayedMp[thisMember] -= battleRecords[thisMember].maxMp * 256 / 240;
            if (displayedMp[thisMember] < realValue) {
                displayedMp[thisMember] = battleRecords[thisMember].mp * 256;
            }
            mpGaugeLower[thisMember] = realValue;
            mpGaugeUpper[thisMember] = displayedMp[thisMember];
            mpGaugeChange[thisMember] = 2;
        } else if (displayedMp[thisMember] < realValue) {
            displayedMp[thisMember] += battleRecords[thisMember].maxMp * 256 / 240;
            if (displayedMp[thisMember] > realValue) {
                displayedMp[thisMember] = battleRecords[thisMember].mp * 256;
            }
            mpGaugeLower[thisMember] = displayedMp[thisMember];
            mpGaugeUpper[thisMember] = realValue;
            mpGaugeChange[thisMember] = 1;
        } else {
            mpGaugeUpper[thisMember] = realValue;
            mpGaugeLower[thisMember] = realValue;
            mpGaugeChange[thisMember] = 0;
        }
    }
}

/* WHAT IT DOES: Draws the name of a status change, on the 640 by 480 screen. Nobody calls it.
 * HOW: Takes the name from a table of ten letters each.
 * Entry: y, the number of the status.
 * Exit: nothing. */
/* @implements 0x006D31B8 ff7 DrawShownStatusName */
void DrawShownStatusName(int y, int status)
{
    DrawMenuSigns(176, y, (u8 *)(status * 10 + (int)battleStatusNames), 3, 0);
}

/* WHAT IT DOES: Draws the name of a status change, on the 320 by 240 screen. Nobody calls it.
 * HOW: Takes the name from a table of ten letters each.
 * Entry: y, the number of the status.
 * Exit: nothing. */
/* @implements 0x006D31DE ff7 DrawShownStatusNameLow */
void DrawShownStatusNameLow(int y, int status)
{
    DrawMenuSignsLow(88, y, (u8 *)(status * 10 + (int)battleStatusNames), 3, 0);
}

/* WHAT IT DOES: Draws the window with name, barriers, HP, MP, limit and time gauge of the
 *      party, on the 640 by 480 screen.
 * HOW: Draws the headings, then a row for each member unless a list or the reels cover them.
 *      The word over the time gauges depends on whether time stands still. The status that is
 *      shown goes on to the next one every sixteen steps. A name runs through all colours at
 *      exactly 7777 HP, blinks for the member who gives a command, and is red after death. A
 *      full time gauge pulses for the member who gives a command. The limit gauge runs through
 *      eight colours when it is full, and is blue in Sadness and red in Fury. HP and MP turn
 *      yellow at a quarter of the most. The command window may cover the barriers and, when it
 *      has two or three columns, the HP numbers, so these are left out then.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D3201 ff7 DrawBattleStatusWindow */
void DrawBattleStatusWindow(void)
{
    int textX;
    int ownBarColour;
    int spareUsed[2];
    s16 isAlive;
    int unusedWord;
    s16 curLetterIndex;
    int notUsed[2];
    s16 member;
    int unused[4];
    BattleMemberRecord *battleRecords;

    battleRecords = (BattleMemberRecord *)memberBattleRecords;
    if (battleTimeStopped) {
        DrawMenuSprite(558, 338, 96, 8, 24, 5, 1, 0, 0, 0x3f19999a);
    } else {
        DrawMenuSprite(558, 338, 112, 0, 24, 5, 1, 0, 0, 0x3f19999a);
    }
    DrawMenuSprite(28, 338, 128, 16, 26, 5, 1, 0, 0, 0x3f19999a);
    DrawMenuSprite(288, 338, 80, 0, 16, 5, 1, 0, 0, 0x3f19999a);
    DrawMenuSprite(420, 338, 96, 0, 16, 5, 1, 0, 0, 0x3f19999a);
    DrawMenuSprite(480, 338, 56, 0, 24, 5, 1, 0, 0, 0x3f19999a);
    DrawMenuSprite(186, 338, 56, 8, 38, 5, 1, 0, 0, 0x3f19999a);
    if ((GetBattleWindowState(5) != 2 && (GetBattleWindowState(6) != 2 && (GetBattleWindowState(4) != 2 && (GetBattleWindowState(7) != 2 && (GetBattleWindowState(27) != 2 && GetBattleWindowState(26) != 2))))) || AreButtonsHeld(128)) {
        for (member = 0; member < 3; member++) {
            if (partyMembers[member] == 255) {
                continue;
            }
            memberStatusShown[member] &= ~0x633803;
            if ((!(battleMenuFrame & 0xf) && memberStatusShown[member]) || (!(memberStatusShown[member] & 1 << shownStatusNumbers[member]) && memberStatusShown[member])) {
                do {
                    shownStatusNumbers[member]++;
                    shownStatusNumbers[member] %= 27;
                } while (!(memberStatusShown[member] & 1 << shownStatusNumbers[member]));
            }
            isAlive = !(shownActors[member].shownStatuses & 1);
            DrawMemberGauges(member);
            if (memberStats[member].hp == 0x1e61) {
                textX = 14;
                for (curLetterIndex = 0; curLetterIndex < 13; curLetterIndex++) {
                    if (*(u8 *)((char *)characterRecords + characterRecordNumbers[partyMembers[member]] * 132 + curLetterIndex + 16) == 255) {
                        break;
                    }
                    textX = DrawMenuLetter(textX, member * 32 + 348, (battleMenuFrame >> 3) - curLetterIndex & 7, *(u8 *)((char *)characterRecords + characterRecordNumbers[partyMembers[member]] * 132 + curLetterIndex + 16), 0x3f19db23);
                }
            } else {
                if (GetBattleWindowState(1) == 2 && (commandMember == member && GetBattleWindowState(24) != 2)) {
                    DrawMenuText(28, member * 32 + 348, (char *)(characterRecordNumbers[partyMembers[member]] * 132 + (int)&characterRecords[0].name), battleMenuFrame >> 3 & 1 ? 0 : 7, 0x3f19db23);
                } else {
                    DrawMenuText(28, member * 32 + 348, (char *)(characterRecordNumbers[partyMembers[member]] * 132 + (int)&characterRecords[0].name), isAlive ? 7 : 2, 0x3f19db23);
                }
            }
            if (battleRecords[member].timeGauge == 0xffff) {
                if (GetBattleWindowState(1) == 2 && commandMember == member) {
                    DrawShadedBar(560, member * 32 + 352, battleRecords[member].timeGauge / 0x400, 12, timePulse << 16 | timePulse / 2 * 256, 0x3f19999a);
                } else {
                    DrawShadedBar(560, member * 32 + 352, battleRecords[member].timeGauge / 0x400, 12, -0x7f7f7fe0, 0x3f19999a);
                }
            } else {
                ownBarColour = -0x7fef7fc0;
                DrawShadedBar(560, member * 32 + 352, battleRecords[member].timeGauge / 0x400, 12, ownBarColour, 0x3f19999a);
            }
            DrawMenuSprite(554, member * 32 + 350, 16, 0, 40, 10, 1, 0, 0, 0x3f19999a);
            if (limitReadyMembers & 1 << member) {
                ownBarColour = limitBarColours[battleMenuFrame >> 1 & 7];
            } else if (memberStatusShown[member] & 0x10) {
                ownBarColour = limitBarColours[0];
            } else if (memberStatusShown[member] & 0x20) {
                ownBarColour = furyBarColour;
            } else {
                ownBarColour = -0x7f7fdfb0;
            }
            DrawShadedBar(482, member * 32 + 352, battleRecords[member].limitGauge / 0x400, 12, ownBarColour, 0x3f19999a);
            DrawMenuSprite(476, member * 32 + 350, 16, 0, 40, 10, 1, 0, 0, 0x3f19999a);
            if (GetBattleWindowState(1) != 2 || AreButtonsHeld(128)) {
                DrawShadedBar(196, member * 32 + 350, battleRecords[member].barrier >> 2, 8, -0x7f800000, 0x3f19999a);
                DrawShadedBar(196, member * 32 + 360, battleRecords[member].magicBarrier >> 2, 8, -0x7f7fc000, 0x3f19999a);
                DrawMenuSprite(190, member * 32 + 348, 160, 16, 38, 12, 1, 0, 0, 0x3f19999a);
            }
            if (battleRecords[commandMember].commandColumns < 2 || (GetBattleWindowState(1) != 2 || AreButtonsHeld(128))) {
                if (isAlive) {
                    DrawNumber(288, member * 32 + 348, displayedHp[member] >> 8, 4, (displayedHp[member] >> 8 > battleRecords[member].maxHp / 4) + 6, 0x3f19999a);
                } else {
                    DrawNumber(288, member * 32 + 348, displayedHp[member] >> 8, 4, 2, 0x3f19999a);
                }
                DrawMenuSprite(344, member * 32 + 348, 216, 0, 4, 8, 1, 0, 0, 0x3f19999a);
            }
            if (battleRecords[commandMember].commandColumns < 3 || (GetBattleWindowState(1) != 2 || AreButtonsHeld(128))) {
                DrawNumber(352, member * 32 + 348, battleRecords[member].maxHp, 4, isAlive ? 7 : 2, 0x3f19999a);
            }
            if (isAlive) {
                DrawNumber(416, member * 32 + 348, displayedMp[member] >> 8, 4, (displayedMp[member] >> 8 > battleRecords[member].maxMp / 4) + 6, 0x3f19999a);
            } else {
                DrawNumber(416, member * 32 + 348, displayedMp[member] >> 8, 4, 2, 0x3f19999a);
            }
        }
    }
}

/* WHAT IT DOES: Draws the window with name, barriers, HP, MP, limit and time gauge of the
 *      party, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D3BD4 ff7 DrawBattleStatusWindowLow */
void DrawBattleStatusWindowLow(void)
{
    int textX;
    int ownBarColour;
    int spareUsed[2];
    s16 isAlive;
    int unusedWord;
    s16 curLetterIndex;
    int notUsed[2];
    s16 member;
    int unused[4];
    BattleMemberRecord *battleRecords;

    battleRecords = (BattleMemberRecord *)memberBattleRecords;
    if (battleTimeStopped) {
        DrawMenuSpriteLow(279, 169, 96, 8, 24, 5, 1, 0, 0, 0x3f19999a);
    } else {
        DrawMenuSpriteLow(279, 169, 112, 0, 24, 5, 1, 0, 0, 0x3f19999a);
    }
    DrawMenuSpriteLow(14, 169, 128, 16, 26, 5, 1, 0, 0, 0x3f19999a);
    DrawMenuSpriteLow(144, 169, 80, 0, 16, 5, 1, 0, 0, 0x3f19999a);
    DrawMenuSpriteLow(210, 169, 96, 0, 16, 5, 1, 0, 0, 0x3f19999a);
    DrawMenuSpriteLow(240, 169, 56, 0, 24, 5, 1, 0, 0, 0x3f19999a);
    DrawMenuSpriteLow(93, 169, 56, 8, 38, 5, 1, 0, 0, 0x3f19999a);
    if ((GetBattleWindowState(5) != 2 && (GetBattleWindowState(6) != 2 && (GetBattleWindowState(4) != 2 && (GetBattleWindowState(7) != 2 && (GetBattleWindowState(27) != 2 && GetBattleWindowState(26) != 2))))) || AreButtonsHeld(128)) {
        for (member = 0; member < 3; member++) {
            if (partyMembers[member] == 255) {
                continue;
            }
            memberStatusShown[member] &= ~0x633803;
            if ((!(battleMenuFrame & 0xf) && memberStatusShown[member]) || (!(memberStatusShown[member] & 1 << shownStatusNumbers[member]) && memberStatusShown[member])) {
                do {
                    shownStatusNumbers[member]++;
                    shownStatusNumbers[member] %= 27;
                } while (!(memberStatusShown[member] & 1 << shownStatusNumbers[member]));
            }
            isAlive = !(shownActors[member].shownStatuses & 1);
            DrawMemberGaugesLow(member);
            if (memberStats[member].hp == 0x1e61) {
                textX = 14;
                for (curLetterIndex = 0; curLetterIndex < 13; curLetterIndex++) {
                    if (*(u8 *)((char *)characterRecords + characterRecordNumbers[partyMembers[member]] * 132 + curLetterIndex + 16) == 255) {
                        break;
                    }
                    textX = DrawMenuLetterLow(textX, member * 16 + 174, (battleMenuFrame >> 3) - curLetterIndex & 7, *(u8 *)((char *)characterRecords + characterRecordNumbers[partyMembers[member]] * 132 + curLetterIndex + 16), 0x3f19db23);
                }
            } else {
                if (GetBattleWindowState(1) == 2 && (commandMember == member && GetBattleWindowState(24) != 2)) {
                    DrawMenuTextLow(14, member * 16 + 174, (char *)(characterRecordNumbers[partyMembers[member]] * 132 + (int)&characterRecords[0].name), battleMenuFrame >> 3 & 1 ? 0 : 7, 0x3f19db23);
                } else {
                    DrawMenuTextLow(14, member * 16 + 174, (char *)(characterRecordNumbers[partyMembers[member]] * 132 + (int)&characterRecords[0].name), isAlive ? 7 : 2, 0x3f19db23);
                }
            }
            if (battleRecords[member].timeGauge == 0xffff) {
                if (GetBattleWindowState(1) == 2 && commandMember == member) {
                    DrawShadedBarLow(280, member * 16 + 176, battleRecords[member].timeGauge / 0x800, 6, timePulse << 16 | timePulse / 2 * 256, 0x3f19999a);
                } else {
                    DrawShadedBarLow(280, member * 16 + 176, battleRecords[member].timeGauge / 0x800, 6, -0x7f7f7fe0, 0x3f19999a);
                }
            } else {
                ownBarColour = -0x7fef7fc0;
                DrawShadedBarLow(280, member * 16 + 176, battleRecords[member].timeGauge / 0x800, 6, ownBarColour, 0x3f19999a);
            }
            DrawMenuSpriteLow(277, member * 16 + 175, 16, 0, 40, 10, 1, 0, 0, 0x3f19999a);
            if (limitReadyMembers & 1 << member) {
                ownBarColour = limitBarColours[battleMenuFrame >> 1 & 7];
            } else if (memberStatusShown[member] & 0x10) {
                ownBarColour = limitBarColours[0];
            } else if (memberStatusShown[member] & 0x20) {
                ownBarColour = furyBarColour;
            } else {
                ownBarColour = -0x7f7fdfb0;
            }
            DrawShadedBarLow(241, member * 16 + 176, battleRecords[member].limitGauge / 0x800, 6, ownBarColour, 0x3f19999a);
            DrawMenuSpriteLow(238, member * 16 + 175, 16, 0, 40, 10, 1, 0, 0, 0x3f19999a);
            if (GetBattleWindowState(1) != 2 || AreButtonsHeld(128)) {
                DrawShadedBarLow(98, member * 16 + 175, battleRecords[member].barrier >> 3, 4, -0x7f800000, 0x3f19999a);
                DrawShadedBarLow(98, member * 16 + 180, battleRecords[member].magicBarrier >> 3, 4, -0x7f7fc000, 0x3f19999a);
                DrawMenuSpriteLow(95, member * 16 + 174, 160, 16, 38, 12, 1, 0, 0, 0x3f19999a);
            }
            if (battleRecords[commandMember].commandColumns < 2 || (GetBattleWindowState(1) != 2 || AreButtonsHeld(128))) {
                if (isAlive) {
                    DrawNumberLow(144, member * 16 + 174, displayedHp[member] >> 8, 4, (displayedHp[member] >> 8 > battleRecords[member].maxHp / 4) + 6, 0x3f19999a);
                } else {
                    DrawNumberLow(144, member * 16 + 174, displayedHp[member] >> 8, 4, 2, 0x3f19999a);
                }
                DrawMenuSpriteLow(172, member * 16 + 174, 216, 0, 4, 8, 1, 0, 0, 0x3f19999a);
            }
            if (battleRecords[commandMember].commandColumns < 3 || (GetBattleWindowState(1) != 2 || AreButtonsHeld(128))) {
                DrawNumberLow(176, member * 16 + 174, battleRecords[member].maxHp, 4, isAlive ? 7 : 2, 0x3f19999a);
            }
            if (isAlive) {
                DrawNumberLow(208, member * 16 + 174, displayedMp[member] >> 8, 4, (displayedMp[member] >> 8 > battleRecords[member].maxMp / 4) + 6, 0x3f19999a);
            } else {
                DrawNumberLow(208, member * 16 + 174, displayedMp[member] >> 8, 4, 2, 0x3f19999a);
            }
        }
    }
}

/* WHAT IT DOES: Draws the commands of the member who has the turn, on the 640 by 480 screen.
 * HOW: Four commands to a column, and nothing while a list or the reels cover them. Commands
 *      that are refused are grey. Limit runs through all colours. Command 7 stands for Coin and
 *      Throw in one place and shows the two words in turn. A command joined with other materia
 *      gets a small mark behind it. After Limit or Coin the mark would be placed with the width
 *      of an earlier word.
 * Entry: the cursor of the window, which is not used.
 * Exit: nothing. */
/* @implements 0x006D459B ff7 DrawBattleCommands */
void DrawBattleCommands(int cursor)
{
    int textX;
    int thisRow;
    int curColumn;
    int textWidthHere;
    int j;
    int entry;
    GameText *text;
    u8 textColour;
    BattleMemberRecord *battleRecords;

    battleRecords = (BattleMemberRecord *)memberBattleRecords;
    if (GetBattleWindowState(5) != 2 && (GetBattleWindowState(6) != 2 && (GetBattleWindowState(4) != 2 && (GetBattleWindowState(7) != 2 && (GetBattleWindowState(27) != 2 && GetBattleWindowState(26) != 2))))) {
        for (curColumn = 0; curColumn < battleRecords[commandMember].commandColumns; curColumn++) {
            for (thisRow = 0; thisRow < 4; thisRow++) {
                textX = curColumn * 88 + (curColumn ? 16 : 0) + 156;
                entry = curColumn * 4 + thisRow;
                if (*(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76) != 255) {
                    *(int *)&textColour = *(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 79) & 2 ? 0 : 7;
                    if (*(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76) == 20) {
                        text = GetKernelText(5, *(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76), 8);
                        for (j = 0; j < 32; j++) {
                            if (*(u8 *)((char *)text + j) == 255) {
                                break;
                            }
                            textX = DrawMenuLetter(textX, thisRow * 24 + 350, (battleMenuFrame >> 1) - j & 7, *(u8 *)((char *)text + j), 0x3f004189);
                        }
                    } else if (*(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76) == 7) {
                        if (battleMenuFrame & 0x40) {
                            DrawMenuText(curColumn * 88 + (curColumn ? 16 : 0) + 156, thisRow * 24 + 350, (char *)GetKernelText(5, *(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76), 8), textColour, 0x3f004189);
                        } else {
                            DrawMenuText(curColumn * 88 + (curColumn ? 16 : 0) + 156, thisRow * 24 + 350, (char *)GetKernelText(5, 8, 8), textColour, 0x3f004189);
                        }
                    } else {
                        DrawMenuText(curColumn * 88 + (curColumn ? 16 : 0) + 156, thisRow * 24 + 350, (char *)GetKernelText(5, *(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76), 8), textColour, 0x3f004189);
                        textWidthHere = GetTextWidth((char *)GetKernelText(5, *(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76), 8));
                    }
                    if (*(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 79) & 0x10) {
                        DrawMenuSprite(curColumn * 88 + (curColumn ? 16 : 0) + textWidthHere + 152, thisRow * 24 + 354, 128, 8, 8, 8, 2, 0, 0, 0x3f004189);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the commands of the member who has the turn, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: the cursor of the window, which is not used.
 * Exit: nothing. */
/* @implements 0x006D49B4 ff7 DrawBattleCommandsLow */
void DrawBattleCommandsLow(int cursor)
{
    int textX;
    int thisRow;
    int curColumn;
    int textWidthHere;
    int j;
    int entry;
    GameText *text;
    u8 textColour;
    BattleMemberRecord *battleRecords;

    battleRecords = (BattleMemberRecord *)memberBattleRecords;
    if (GetBattleWindowState(5) != 2 && (GetBattleWindowState(6) != 2 && (GetBattleWindowState(4) != 2 && (GetBattleWindowState(7) != 2 && (GetBattleWindowState(27) != 2 && GetBattleWindowState(26) != 2))))) {
        for (curColumn = 0; curColumn < battleRecords[commandMember].commandColumns; curColumn++) {
            for (thisRow = 0; thisRow < 4; thisRow++) {
                textX = curColumn * 44 + (curColumn ? 8 : 0) + 78;
                entry = curColumn * 4 + thisRow;
                if (*(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76) != 255) {
                    *(int *)&textColour = *(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 79) & 2 ? 0 : 7;
                    if (*(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76) == 20) {
                        text = GetKernelText(5, *(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76), 8);
                        for (j = 0; j < 32; j++) {
                            if (*(u8 *)((char *)text + j) == 255) {
                                break;
                            }
                            textX = DrawMenuLetterLow(textX, thisRow * 12 + 175, (battleMenuFrame >> 1) - j & 7, *(u8 *)((char *)text + j), 0x3f004189);
                        }
                    } else if (*(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76) == 7) {
                        if (battleMenuFrame & 0x40) {
                            DrawMenuTextLow(curColumn * 44 + (curColumn ? 8 : 0) + 78, thisRow * 12 + 175, (char *)GetKernelText(5, *(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76), 8), textColour, 0x3f004189);
                        } else {
                            DrawMenuTextLow(curColumn * 44 + (curColumn ? 8 : 0) + 78, thisRow * 12 + 175, (char *)GetKernelText(5, 8, 8), textColour, 0x3f004189);
                        }
                    } else {
                        DrawMenuTextLow(curColumn * 44 + (curColumn ? 8 : 0) + 78, thisRow * 12 + 175, (char *)GetKernelText(5, *(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76), 8), textColour, 0x3f004189);
                        textWidthHere = GetTextWidthLow((char *)GetKernelText(5, *(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 76), 8));
                    }
                    if (*(u8 *)((char *)battleRecords + commandMember * 1088 + entry * 6 + 79) & 0x10) {
                        DrawMenuSpriteLow(curColumn * 44 + (curColumn ? 8 : 0) + textWidthHere + 76, thisRow * 12 + 177, 128, 8, 8, 8, 2, 0, 0, 0x3f004189);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the item list of the battle, on the 640 by 480 screen.
 * HOW: Draws a scroll bar when there are more than three double rows. Shows three rows, four
 *      while the list scrolls. An item that is refused for the command, to use or to throw, is
 *      grey. First icons and counts, then the names.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D4DBE ff7 DrawBattleItems */
void DrawBattleItems(void)
{
    s16 firstEntry;
    s16 myRowCount;
    int theEntry;
    s16 scrollBar[2];
    s16 barStart[2];
    s16 scrollPlace[2];
    s16 scrollHeight;
    BattleItem *items;
    int unusedNow;
    s16 row;
    ShownItemCursor *myCursor;
    s16 scrollY;
    int theTextColour;

    items = (BattleItem *)&battleItems[0].item;
    myCursor = (ShownItemCursor *)(commandMember * 0x700 + (int)battleItemCursors);
    if (battleItemRows > 3) {
        scrollBar[0] = 3;
        scrollBar[1] = battleItemRows * 2;
        barStart[0] = myCursor->firstRow;
        barStart[1] = 614;
        scrollPlace[0] = 354;
        scrollPlace[1] = 20;
        scrollHeight = 100;
        DrawScrollBar((ScrollBar *)scrollBar, 0x3ecd4fdf);
    }
    scrollY = myCursor->rowStep * 8;
    firstEntry = myCursor->firstRow;
    if (scrollY) {
        myRowCount = 4;
    } else {
        myRowCount = 3;
    }
    BeginBattleWindowList(5);
    for (row = 0; row < myRowCount; row++) {
        theEntry = firstEntry + row;
        if (commandMenuKind == 3 || commandMenuKind == 10) {
            theTextColour = items[theEntry].restrictions & 2 ? 0 : 7;
        } else {
            theTextColour = items[theEntry].restrictions & 8 ? 0 : 7;
        }
        if (items[theEntry].item != 0xffff) {
            DrawBattleItemIcon(94, scrollY + row * 32 + 356, items[theEntry].item, 0, 0x3ecd4fdf);
            DrawMenuSign(366, scrollY + row * 32 + 364, 213, theTextColour, 0x3ecd4fdf);
            DrawNumber(378, scrollY + row * 32 + 364, items[theEntry].count, 2, theTextColour, 0x3ecd4fdf);
        }
    }
    for (row = 0; row < myRowCount; row++) {
        theEntry = firstEntry + row;
        if (commandMenuKind == 3 || commandMenuKind == 10) {
            theTextColour = items[theEntry].restrictions & 2 ? 0 : 7;
        } else {
            theTextColour = items[theEntry].restrictions & 8 ? 0 : 7;
        }
        if (items[theEntry].item != 0xffff) {
            DrawMenuText(130, scrollY + row * 32 + 360, (char *)GetKernelText(4, items[theEntry].item, 8), theTextColour, 0x3ecd4fdf);
        }
    }
    EndBattleWindowList(5);
}

/* WHAT IT DOES: Draws the small picture for the kind of an item, on the 640 by 480 screen.
 * HOW: Below 128 it is an item to use. Weapons, 128 to 255, get one of nine pictures by the
 *      character they are made for; then come armour, up to 287, and accessories. The pictures
 *      stand two to a row in the window pictures.
 * Entry: x, y, the item, a value that is not used, the depth.
 * Exit: nothing. */
/* @implements 0x006D50B0 ff7 DrawBattleItemIcon */
void DrawBattleItemIcon(int x, int y, int item, int notUsed, int depth)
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

/* WHAT IT DOES: Draws the item list of the battle, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D51C7 ff7 DrawBattleItemsLow */
void DrawBattleItemsLow(void)
{
    s16 firstEntry;
    s16 myRowCount;
    int theEntry;
    s16 scrollBar[2];
    s16 barStart[2];
    s16 scrollPlace[2];
    s16 scrollHeight;
    BattleItem *items;
    int unusedNow;
    s16 row;
    ShownItemCursorLow *myCursor;
    s16 scrollY;
    int theTextColour;

    items = (BattleItem *)&battleItems[0].item;
    myCursor = (ShownItemCursorLow *)(commandMember * 0x700 + (int)battleItemCursors);
    if (battleItemRows > 3) {
        scrollBar[0] = 3;
        scrollBar[1] = battleItemRows * 2;
        barStart[0] = myCursor->firstRow;
        barStart[1] = 307;
        scrollPlace[0] = 177;
        scrollPlace[1] = 10;
        scrollHeight = 50;
        DrawScrollBarLow((ScrollBar *)scrollBar, 0x3ecd4fdf);
    }
    scrollY = myCursor->rowStep * 4;
    firstEntry = myCursor->firstRow;
    if (scrollY) {
        myRowCount = 4;
    } else {
        myRowCount = 3;
    }
    BeginBattleWindowList(5);
    for (row = 0; row < myRowCount; row++) {
        theEntry = firstEntry + row;
        if (commandMenuKind == 3 || commandMenuKind == 10) {
            theTextColour = items[theEntry].restrictions & 2 ? 0 : 7;
        } else {
            theTextColour = items[theEntry].restrictions & 8 ? 0 : 7;
        }
        if (items[theEntry].item != 0xffff) {
            DrawBattleItemIconLow(47, scrollY + row * 16 + 178, items[theEntry].item, 0, 0x3ecd4fdf);
            DrawMenuSignLow(183, scrollY + row * 16 + 182, 213, theTextColour, 0x3ecd4fdf);
            DrawNumberLow(189, scrollY + row * 16 + 182, items[theEntry].count, 2, theTextColour, 0x3ecd4fdf);
        }
    }
    for (row = 0; row < myRowCount; row++) {
        theEntry = firstEntry + row;
        if (commandMenuKind == 3 || commandMenuKind == 10) {
            theTextColour = items[theEntry].restrictions & 2 ? 0 : 7;
        } else {
            theTextColour = items[theEntry].restrictions & 8 ? 0 : 7;
        }
        if (items[theEntry].item != 0xffff) {
            DrawMenuTextLow(65, scrollY + row * 16 + 180, (char *)GetKernelText(4, items[theEntry].item, 8), theTextColour, 0x3ecd4fdf);
        }
    }
    EndBattleWindowList(5);
}

/* WHAT IT DOES: Draws the small picture for the kind of an item, on the 320 by 240 screen.
 * HOW: Below 128 it is an item to use. Weapons, 128 to 255, get one of nine pictures by the
 *      character they are made for; then come armour, up to 287, and accessories. The pictures
 *      stand two to a row in the window pictures.
 * Entry: x, y, the item, a value that is not used, the depth.
 * Exit: nothing. */
/* @implements 0x006D54B6 ff7 DrawBattleItemIconLow */
void DrawBattleItemIconLow(int x, int y, int item, int notUsed, int depth)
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

/* WHAT IT DOES: Draws the limit breaks of a member in their window, on the 640 by 480 screen.
 * HOW: Draws the names, the heading with the limit level, and over all of it a red glow as high
 *      as the window. Nothing is drawn when the place in the party is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D55CD ff7 DrawBattleLimits */
void DrawBattleLimits(void)
{
    ScreenVertex *glowLowerRight;
    ScreenVertex *topRightGlow;
    ScreenVertex *glowLowerLeftHere;
    ScreenVertex *glowCorner;
    u8 *limitList;
    s16 row;
    int unusedNow[4];

    if (partyMembers[battleLimitMember] == 255) {
    } else {
        limitList = (u8 *)(battleLimitMember * 0x440 + (int)&memberStats[0].limitBreaks);
        for (row = 0; row < limitBreakCount; row++) {
            DrawMenuText(176, row * 30 + 368, (char *)GetKernelText(3, limitList[row], 8), 7, 0x3e9a1cac);
        }
        DrawMenuSprite(170, 356, 56, 0, 24, 6, 1, 0, 0, 0x3e9a1cac);
        DrawMenuSprite(228, 356, 200, 24, 26, 6, 1, 0, 0, 0x3e9a1cac);
        DrawMenuSprite(280, 352, limitLevelPictures[characterRecords[characterRecordNumbers[partyMembers[battleLimitMember]]].limitLevel], 16, 8, 8, 1, 0, 0, 0x3e9a1cac);
        if (IsMenuDrawing() && ReserveSpritePrimitives(1, glowBoxes)) {
            glowCorner = glowBoxes->currentVertices;
            *(int *)&glowCorner->x = 0x43260000;
            *(int *)&glowCorner->y = 0x43b10000;
            glowCorner->z = 0x3ecd4fdf;
            glowCorner->rhw = 0x3f800000;
            glowCorner->colour = -0x6f700000;
            glowCorner->specular = -0x1000000;
            glowLowerLeftHere = glowBoxes->currentVertices + 1;
            *(int *)&glowLowerLeftHere->x = 0x43260000;
            glowLowerLeftHere->y = (float)limitGlowHeightsHigh[limitBreakCount] + 354.0f - 9.0f;
            glowLowerLeftHere->z = 0x3ecd4fdf;
            glowLowerLeftHere->rhw = 0x3f800000;
            glowLowerLeftHere->colour = -0x6f700000;
            glowLowerLeftHere->specular = -0x1000000;
            topRightGlow = glowBoxes->currentVertices + 2;
            *(int *)&topRightGlow->x = 0x43d50000;
            *(int *)&topRightGlow->y = 0x43b10000;
            topRightGlow->z = 0x3ecd4fdf;
            topRightGlow->rhw = 0x3f800000;
            topRightGlow->colour = -0x6f700000;
            topRightGlow->specular = -0x1000000;
            glowLowerRight = glowBoxes->currentVertices + 3;
            *(int *)&glowLowerRight->x = 0x43d50000;
            glowLowerRight->y = (float)limitGlowHeightsHigh[limitBreakCount] + 354.0f - 9.0f;
            glowLowerRight->z = 0x3ecd4fdf;
            glowLowerRight->rhw = 0x3f800000;
            glowLowerRight->colour = -0x6f700000;
            glowLowerRight->specular = -0x1000000;
        }
    }
}

/* WHAT IT DOES: Draws the limit breaks of a member in their window, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D588A ff7 DrawBattleLimitsLow */
void DrawBattleLimitsLow(void)
{
    ScreenVertex *glowLowerRight;
    ScreenVertex *topRightGlow;
    ScreenVertex *glowLowerLeftHere;
    ScreenVertex *glowCorner;
    u8 *limitList;
    s16 row;
    int unusedNow[4];

    if (partyMembers[battleLimitMember] == 255) {
    } else {
        limitList = (u8 *)(battleLimitMember * 0x440 + (int)&memberStats[0].limitBreaks);
        for (row = 0; row < limitBreakCount; row++) {
            DrawMenuTextLow(88, row * 15 + 184, (char *)GetKernelText(3, limitList[row], 8), 7, 0x3e9a1cac);
        }
        DrawMenuSpriteLow(85, 178, 56, 0, 24, 6, 1, 0, 0, 0x3e9a1cac);
        DrawMenuSpriteLow(114, 178, 200, 24, 26, 6, 1, 0, 0, 0x3e9a1cac);
        DrawMenuSpriteLow(140, 176, limitLevelPictures[characterRecords[characterRecordNumbers[partyMembers[battleLimitMember]]].limitLevel], 16, 8, 8, 1, 0, 0, 0x3e9a1cac);
        if (IsMenuDrawing() && ReserveSpritePrimitives(1, glowBoxes)) {
            glowCorner = glowBoxes->currentVertices;
            glowCorner->x = (float)menuOriginX + 83.0f;
            glowCorner->y = (float)menuOriginY + 177.0f;
            glowCorner->z = 0x3ecd4fdf;
            glowCorner->rhw = 0x3f800000;
            glowCorner->colour = -0x6f700000;
            glowCorner->specular = -0x1000000;
            glowLowerLeftHere = glowBoxes->currentVertices + 1;
            glowLowerLeftHere->x = (float)menuOriginX + 83.0f;
            glowLowerLeftHere->y = (float)limitGlowHeightsLow[limitBreakCount] + 177.0f - 6.0f + (float)menuOriginY;
            glowLowerLeftHere->z = 0x3ecd4fdf;
            glowLowerLeftHere->rhw = 0x3f800000;
            glowLowerLeftHere->colour = -0x6f700000;
            glowLowerLeftHere->specular = -0x1000000;
            topRightGlow = glowBoxes->currentVertices + 2;
            topRightGlow->x = (float)menuOriginX + 213.0f;
            topRightGlow->y = (float)menuOriginY + 177.0f;
            topRightGlow->z = 0x3ecd4fdf;
            topRightGlow->rhw = 0x3f800000;
            topRightGlow->colour = -0x6f700000;
            topRightGlow->specular = -0x1000000;
            glowLowerRight = glowBoxes->currentVertices + 3;
            glowLowerRight->x = (float)menuOriginX + 213.0f;
            glowLowerRight->y = (float)limitGlowHeightsLow[limitBreakCount] + 177.0f - 6.0f + (float)menuOriginY;
            glowLowerRight->z = 0x3ecd4fdf;
            glowLowerRight->rhw = 0x3f800000;
            glowLowerRight->colour = -0x6f700000;
            glowLowerRight->specular = -0x1000000;
        }
    }
}

/* WHAT IT DOES: Draws the magic list of a member, on the 640 by 480 screen.
 * HOW: Draws the scroll bar, then three spells to a row, three rows and a fourth while the list
 *      scrolls. Spells that are refused are grey. Spells joined with other materia get a small
 *      mark. The cost of the spell under the cursor is drawn beside the list.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D5B7A ff7 DrawBattleMagic */
void DrawBattleMagic(void)
{
    s16 firstEntry;
    s16 myRowCount;
    int theChosenEntry;
    ShownMagicEntry *magicList;
    s16 bar[2];
    s16 thisScrollStart[2];
    s16 scrollPlace[2];
    s16 theBarHeight;
    int j;
    s16 i;
    int unused;
    ShownMagicCursor *cursor;
    s16 scrollY;
    int battleRecords;

    battleRecords = (int)memberBattleRecords;
    magicList = (ShownMagicEntry *)(commandMember * 0x440 + (int)memberMagicLists);
    cursor = (ShownMagicCursor *)(commandMember * 0x700 + (int)&battleMenuCursors[0].magicColumn);
    bar[0] = 3;
    bar[1] = 18;
    thisScrollStart[0] = cursor->firstRow;
    thisScrollStart[1] = 476;
    scrollPlace[0] = 354;
    scrollPlace[1] = 20;
    theBarHeight = 100;
    DrawScrollBar((ScrollBar *)bar, 0x3ecd4fdf);
    scrollY = cursor->rowStep * 8;
    firstEntry = cursor->firstRow * 3;
    theChosenEntry = cursor->column + cursor->row * 3 + cursor->firstRow * 3;
    if (scrollY) {
        myRowCount = 4;
    } else {
        myRowCount = 3;
    }
    BeginBattleWindowList(6);
    for (i = 0; i < myRowCount; i++) {
        for (j = 0; j < 3; j++) {
            if (magicList[j + firstEntry + i * 3].spell != 255) {
                DrawMenuText(j * 156 + 42, scrollY + i * 32 + 360, (char *)GetKernelText(0, magicList[j + firstEntry + i * 3].spell, 8), magicList[j + firstEntry + i * 3].stateFlags & 2 ? 0 : 7, 0x3ecd4fdf);
            }
        }
    }
    for (i = 0; i < myRowCount; i++) {
        for (j = 0; j < 3; j++) {
            if (magicList[j + firstEntry + i * 3].spell != 255 && magicList[j + firstEntry + i * 3].stateFlags & 0x10) {
                DrawMenuSprite(j * 156 + 146, scrollY + i * 32 + 364, 128, 8, 8, 8, 2, 0, 0, 0x3ecd4fdf);
            }
        }
    }
    DrawBattleMpCost(528, 348, 0);
    EndBattleWindowList(6);
}

/* WHAT IT DOES: Draws what the entry under the cursor costs, beside the magic, summon or enemy
 *      skill list, on the 640 by 480 screen.
 * HOW: Draws the MP cost against the member's MP. For magic and summons also the fourfold uses
 *      that are left, and the uses on all targets, or of a summon, that are left; 255 is drawn
 *      as the sign for no limit. Only magic gets the word All.
 * Entry: x, y, the list: 0 magic, 1 summons, 2 enemy skills.
 * Exit: nothing. */
/* @implements 0x006D5E25 ff7 DrawBattleMpCost */
void DrawBattleMpCost(int x, int y, int listKind)
{
    int theEntry;
    CostedMagicEntry *magicList;
    int unused[2];

    DrawMenuSprite(x + 6, y, 0, 16, 40, 16, 1, 0, 0, 0x3ecd4fdf);
    switch (listKind) {
    case 0:
        magicList = (CostedMagicEntry *)(commandMember * 0x440 + (int)memberMagicLists);
        theEntry = battleMenuCursors[commandMember].magicColumn + battleMenuCursors[commandMember].magicRow * 3 + battleMenuCursors[commandMember].magicFirstRow * 3;
        if (magicList[theEntry].spell != 255 && magicList[theEntry].usesLeft) {
            DrawMenuText(x - 10, y + 78, (char *)GetKernelText(5, 14, 8), 7, 0x3ecd4fdf);
        }
        break;
    case 1:
        magicList = (CostedMagicEntry *)(commandMember * 0x440 + (int)memberSummonLists);
        theEntry = battleMenuCursors[commandMember].summonColumn + battleMenuCursors[commandMember].summonRow + battleMenuCursors[commandMember].summonFirstRow;
        break;
    case 2:
        magicList = (CostedMagicEntry *)(commandMember * 0x440 + (int)memberEnemySkillLists);
        theEntry = battleMenuCursors[commandMember].enemySkillColumn + battleMenuCursors[commandMember].enemySkillRow * 2 + battleMenuCursors[commandMember].enemySkillFirstRow * 2;
    }
    if (magicList[theEntry].spell != 255) {
        if (listKind != 2) {
            if (magicList[theEntry].repeatUsesLeft) {
                DrawMenuText(x - 10, y + 56, (char *)GetKernelText(5, 15, 8), 7, 0x3ecd4fdf);
                if (magicList[theEntry].repeatUsesLeft != 255) {
                    DrawNumber(x + 38, y + 60, magicList[theEntry].repeatUsesLeft, 2, 7, 0x3ecd4fdf);
                } else {
                    DrawMenuSprite(x + 38, y + 60, 144, 96, 16, 8, 6, 0, 0, 0x3ecd4fdf);
                }
                DrawMenuSprite(x + 70, y + 60, 120, 8, 8, 8, 7, 0, 0, 0x3ecd4fdf);
            }
            if (magicList[theEntry].usesLeft) {
                if (magicList[theEntry].usesLeft != 255) {
                    DrawNumber(x + 38, y + 84, magicList[theEntry].usesLeft, 2, 7, 0x3ecd4fdf);
                } else {
                    DrawMenuSprite(x + 38, y + 84, 144, 96, 16, 8, 6, 0, 0, 0x3ecd4fdf);
                }
                DrawMenuSprite(x + 70, y + 84, 120, 8, 8, 8, 7, 0, 0, 0x3ecd4fdf);
            }
        }
        DrawNumber(x, y + 36, magicList[theEntry].mpCost, 3, 7, 0x3ecd4fdf);
    }
    DrawNumber(x + 50, y + 36, memberStats[commandMember].mp, 3, 7, 0x3ecd4fdf);
    DrawMenuSprite(x + 42, y + 36, 216, 0, 4, 8, 1, 0, 0, 0x3ecd4fdf);
}

/* WHAT IT DOES: Draws the magic list of a member, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D6206 ff7 DrawBattleMagicLow */
void DrawBattleMagicLow(void)
{
    s16 firstEntry;
    s16 myRowCount;
    int theChosenEntry;
    ShownMagicEntryLow *magicList;
    s16 bar[2];
    s16 thisScrollStart[2];
    s16 scrollPlace[2];
    s16 theBarHeight;
    int j;
    s16 i;
    int unused;
    ShownMagicCursorLow *cursor;
    s16 scrollY;
    int battleRecords;

    battleRecords = (int)memberBattleRecords;
    magicList = (ShownMagicEntryLow *)(commandMember * 0x440 + (int)memberMagicLists);
    cursor = (ShownMagicCursorLow *)(commandMember * 0x700 + (int)&battleMenuCursors[0].magicColumn);
    bar[0] = 3;
    bar[1] = 18;
    thisScrollStart[0] = cursor->firstRow;
    thisScrollStart[1] = 238;
    scrollPlace[0] = 177;
    scrollPlace[1] = 10;
    theBarHeight = 50;
    DrawScrollBarLow((ScrollBar *)bar, 0x3ecd4fdf);
    scrollY = cursor->rowStep * 4;
    firstEntry = cursor->firstRow * 3;
    theChosenEntry = cursor->column + cursor->row * 3 + cursor->firstRow * 3;
    if (scrollY) {
        myRowCount = 4;
    } else {
        myRowCount = 3;
    }
    BeginBattleWindowList(6);
    for (i = 0; i < myRowCount; i++) {
        for (j = 0; j < 3; j++) {
            if (magicList[j + firstEntry + i * 3].spell != 255) {
                DrawMenuTextLow(j * 78 + 21, scrollY + i * 16 + 180, (char *)GetKernelText(0, magicList[j + firstEntry + i * 3].spell, 8), magicList[j + firstEntry + i * 3].stateFlags & 2 ? 0 : 7, 0x3ecd4fdf);
            }
        }
    }
    for (i = 0; i < myRowCount; i++) {
        for (j = 0; j < 3; j++) {
            if (magicList[j + firstEntry + i * 3].spell != 255 && magicList[j + firstEntry + i * 3].stateFlags & 0x10) {
                DrawMenuSpriteLow(j * 78 + 73, scrollY + i * 16 + 182, 128, 8, 8, 8, 2, 0, 0, 0x3ecd4fdf);
            }
        }
    }
    DrawBattleMpCostLow(264, 174, 0);
    EndBattleWindowList(6);
}

/* WHAT IT DOES: Draws what the entry under the cursor costs, beside the magic, summon or enemy
 *      skill list, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances. The number of fourfold uses
 *      is drawn with the routine for the larger screen, a slip.
 * Entry: x, y, the list: 0 magic, 1 summons, 2 enemy skills.
 * Exit: nothing. */
/* @implements 0x006D64A8 ff7 DrawBattleMpCostLow */
void DrawBattleMpCostLow(int x, int y, int listKind)
{
    int theEntry;
    CostedMagicEntryLow *magicList;
    int unused[2];

    DrawMenuSpriteLow(x + 3, y, 0, 16, 40, 16, 1, 0, 0, 0x3ecd4fdf);
    switch (listKind) {
    case 0:
        magicList = (CostedMagicEntryLow *)(commandMember * 0x440 + (int)memberMagicLists);
        theEntry = battleMenuCursors[commandMember].magicColumn + battleMenuCursors[commandMember].magicRow * 3 + battleMenuCursors[commandMember].magicFirstRow * 3;
        if (magicList[theEntry].spell != 255 && magicList[theEntry].usesLeft) {
            DrawMenuTextLow(x - 5, y + 39, (char *)GetKernelText(5, 14, 8), 7, 0x3ecd4fdf);
        }
        break;
    case 1:
        magicList = (CostedMagicEntryLow *)(commandMember * 0x440 + (int)memberSummonLists);
        theEntry = battleMenuCursors[commandMember].summonColumn + battleMenuCursors[commandMember].summonRow + battleMenuCursors[commandMember].summonFirstRow;
        break;
    case 2:
        magicList = (CostedMagicEntryLow *)(commandMember * 0x440 + (int)memberEnemySkillLists);
        theEntry = battleMenuCursors[commandMember].enemySkillColumn + battleMenuCursors[commandMember].enemySkillRow * 2 + battleMenuCursors[commandMember].enemySkillFirstRow * 2;
    }
    if (magicList[theEntry].spell != 255) {
        if (listKind != 2) {
            if (magicList[theEntry].repeatUsesLeft) {
                DrawMenuTextLow(x - 5, y + 28, (char *)GetKernelText(5, 15, 8), 7, 0x3ecd4fdf);
                if (magicList[theEntry].repeatUsesLeft != 255) {
                    DrawNumber(x + 19, y + 30, magicList[theEntry].repeatUsesLeft, 2, 7, 0x3ecd4fdf);
                } else {
                    DrawMenuSpriteLow(x + 19, y + 30, 144, 96, 16, 8, 6, 0, 0, 0x3ecd4fdf);
                }
                DrawMenuSpriteLow(x + 35, y + 30, 120, 8, 8, 8, 7, 0, 0, 0x3ecd4fdf);
            }
            if (magicList[theEntry].usesLeft) {
                if (magicList[theEntry].usesLeft != 255) {
                    DrawNumberLow(x + 19, y + 42, magicList[theEntry].usesLeft, 2, 7, 0x3ecd4fdf);
                } else {
                    DrawMenuSpriteLow(x + 19, y + 42, 144, 96, 16, 8, 6, 0, 0, 0x3ecd4fdf);
                }
                DrawMenuSpriteLow(x + 35, y + 42, 120, 8, 8, 8, 7, 0, 0, 0x3ecd4fdf);
            }
        }
        DrawNumberLow(x, y + 18, magicList[theEntry].mpCost, 3, 7, 0x3ecd4fdf);
    }
    DrawNumberLow(x + 25, y + 18, memberStats[commandMember].mp, 3, 7, 0x3ecd4fdf);
    DrawMenuSpriteLow(x + 21, y + 18, 216, 0, 4, 8, 1, 0, 0, 0x3ecd4fdf);
}

/* WHAT IT DOES: Draws the summon list of a member, on the 640 by 480 screen.
 * HOW: Draws the scroll bar, then three summons and a fourth while the list scrolls. Those that
 *      are refused are grey. The cost of the one under the cursor is drawn beside the list.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D6889 ff7 DrawBattleSummons */
void DrawBattleSummons(void)
{
    s16 firstEntry;
    s16 myRowCount;
    ShownSummonEntry *oneSummonList;
    s16 scrollBar[2];
    s16 barStart[2];
    s16 scrollPlace[2];
    s16 scrollHeightValue;
    int notUsed;
    s16 i;
    int unused;
    ShownSummonCursor *cursor;
    s16 scrollY;
    int battleRecords;

    battleRecords = (int)memberBattleRecords;
    oneSummonList = (ShownSummonEntry *)(commandMember * 0x440 + (int)memberSummonLists);
    cursor = (ShownSummonCursor *)(commandMember * 0x700 + (int)&battleMenuCursors[0].summonColumn);
    scrollBar[0] = 3;
    scrollBar[1] = 16;
    barStart[0] = cursor->firstRow;
    barStart[1] = 476;
    scrollPlace[0] = 354;
    scrollPlace[1] = 20;
    scrollHeightValue = 100;
    DrawScrollBar((ScrollBar *)scrollBar, 0x3ecd4fdf);
    scrollY = cursor->rowStep * 8;
    firstEntry = cursor->firstRow;
    if (scrollY) {
        myRowCount = 4;
    } else {
        myRowCount = 3;
    }
    BeginBattleWindowList(7);
    for (i = 0; i < myRowCount; i++) {
        if (oneSummonList[firstEntry + i].spell != 255) {
            DrawMenuText(112, scrollY + i * 32 + 360, (char *)GetKernelText(1, oneSummonList[firstEntry + i].spell, 8), oneSummonList[firstEntry + i].stateFlags & 2 ? 0 : 7, 0x3ecd4fdf);
        }
    }
    DrawBattleMpCost(528, 348, 1);
    EndBattleWindowList(7);
}

/* WHAT IT DOES: Draws the summon list of a member, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D6A02 ff7 DrawBattleSummonsLow */
void DrawBattleSummonsLow(void)
{
    s16 firstEntry;
    s16 myRowCount;
    ShownSummonEntryLow *oneSummonList;
    s16 scrollBar[2];
    s16 barStart[2];
    s16 scrollPlace[2];
    s16 scrollHeightValue;
    int notUsed;
    s16 i;
    int unused;
    ShownSummonCursorLow *cursor;
    s16 scrollY;
    int battleRecords;

    battleRecords = (int)memberBattleRecords;
    oneSummonList = (ShownSummonEntryLow *)(commandMember * 0x440 + (int)memberSummonLists);
    cursor = (ShownSummonCursorLow *)(commandMember * 0x700 + (int)&battleMenuCursors[0].summonColumn);
    scrollBar[0] = 3;
    scrollBar[1] = 16;
    barStart[0] = cursor->firstRow;
    barStart[1] = 238;
    scrollPlace[0] = 177;
    scrollPlace[1] = 10;
    scrollHeightValue = 50;
    DrawScrollBarLow((ScrollBar *)scrollBar, 0x3ecd4fdf);
    scrollY = cursor->rowStep * 4;
    firstEntry = cursor->firstRow;
    if (scrollY) {
        myRowCount = 4;
    } else {
        myRowCount = 3;
    }
    BeginBattleWindowList(7);
    for (i = 0; i < myRowCount; i++) {
        if (oneSummonList[firstEntry + i].spell != 255) {
            DrawMenuTextLow(56, scrollY + i * 16 + 180, (char *)GetKernelText(1, oneSummonList[firstEntry + i].spell, 8), oneSummonList[firstEntry + i].stateFlags & 2 ? 0 : 7, 0x3ecd4fdf);
        }
    }
    DrawBattleMpCostLow(264, 174, 1);
    EndBattleWindowList(7);
}

/* WHAT IT DOES: Draws the enemy skill list of a member, on the 640 by 480 screen.
 * HOW: Draws the scroll bar, then two skills to a row, three rows and a fourth while the list
 *      scrolls. Those that are refused are grey. The cost of the one under the cursor is drawn
 *      beside the list.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D6B7B ff7 DrawBattleEnemySkills */
void DrawBattleEnemySkills(void)
{
    s16 firstEntry;
    s16 myRowCount;
    ShownSkillEntry *curSkills;
    s16 scrollBar[2];
    s16 barStart[2];
    s16 scrollPlace[2];
    s16 theBarHeight;
    int j;
    s16 i;
    int unused;
    ShownSkillCursor *cursor;
    s16 scrollY;
    int battleRecords;

    battleRecords = (int)memberBattleRecords;
    curSkills = (ShownSkillEntry *)(commandMember * 0x440 + (int)memberEnemySkillLists);
    cursor = (ShownSkillCursor *)(commandMember * 0x700 + (int)&battleMenuCursors[0].enemySkillColumn);
    scrollBar[0] = 3;
    scrollBar[1] = 12;
    barStart[0] = cursor->firstRow;
    barStart[1] = 476;
    scrollPlace[0] = 354;
    scrollPlace[1] = 20;
    theBarHeight = 100;
    DrawScrollBar((ScrollBar *)scrollBar, 0x3ecd4fdf);
    scrollY = cursor->rowStep * 8;
    firstEntry = cursor->firstRow * 2;
    if (scrollY) {
        myRowCount = 4;
    } else {
        myRowCount = 3;
    }
    BeginBattleWindowList(4);
    for (i = 0; i < myRowCount; i++) {
        for (j = 0; j < 2; j++) {
            if (curSkills[j + firstEntry + i * 2].spell != 255) {
                DrawMenuText(j * 240 + 48, scrollY + i * 32 + 360, (char *)GetKernelText(2, curSkills[j + firstEntry + i * 2].spell, 8), curSkills[j + firstEntry + i * 2].stateFlags & 2 ? 0 : 7, 0x3ecd4fdf);
            }
        }
    }
    DrawBattleMpCost(528, 348, 2);
    EndBattleWindowList(4);
}

/* WHAT IT DOES: Draws the enemy skill list of a member, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D6D33 ff7 DrawBattleEnemySkillsLow */
void DrawBattleEnemySkillsLow(void)
{
    s16 firstEntry;
    s16 myRowCount;
    ShownSkillEntryLow *curSkills;
    s16 scrollBar[2];
    s16 barStart[2];
    s16 scrollPlace[2];
    s16 theBarHeight;
    int j;
    s16 i;
    int unused;
    ShownSkillCursorLow *cursor;
    s16 scrollY;
    int battleRecords;

    battleRecords = (int)memberBattleRecords;
    curSkills = (ShownSkillEntryLow *)(commandMember * 0x440 + (int)memberEnemySkillLists);
    cursor = (ShownSkillCursorLow *)(commandMember * 0x700 + (int)&battleMenuCursors[0].enemySkillColumn);
    scrollBar[0] = 3;
    scrollBar[1] = 12;
    barStart[0] = cursor->firstRow;
    barStart[1] = 238;
    scrollPlace[0] = 177;
    scrollPlace[1] = 10;
    theBarHeight = 50;
    DrawScrollBarLow((ScrollBar *)scrollBar, 0x3ecd4fdf);
    scrollY = cursor->rowStep * 4;
    firstEntry = cursor->firstRow * 2;
    if (scrollY) {
        myRowCount = 4;
    } else {
        myRowCount = 3;
    }
    BeginBattleWindowList(4);
    for (i = 0; i < myRowCount; i++) {
        for (j = 0; j < 2; j++) {
            if (curSkills[j + firstEntry + i * 2].spell != 255) {
                DrawMenuTextLow(j * 120 + 24, scrollY + i * 16 + 180, (char *)GetKernelText(2, curSkills[j + firstEntry + i * 2].spell, 8), curSkills[j + firstEntry + i * 2].stateFlags & 2 ? 0 : 7, 0x3ecd4fdf);
            }
        }
    }
    DrawBattleMpCostLow(264, 174, 2);
    EndBattleWindowList(4);
}

/* WHAT IT DOES: Draws the window of the coin command, on the 640 by 480 screen.
 * HOW: Draws the amount to throw, what is left after it and what the party has. Behind it the
 *      picture of a coin is laid out two and a half times across; it moves by two dots across
 *      and one up each step.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D6EE8 ff7 DrawBattleCoinWindow */
void DrawBattleCoinWindow(void)
{
    ScreenVertex *coinLowerRight;
    ScreenVertex *myCoinUpperRight;
    ScreenVertex *coinLowerLeftPtr;
    ScreenVertex *oneCoinUpperLeft;
    float sizeV;
    float sizeU;
    float texV;
    float texU;
    int pictureY;
    int pictureX;
    int unusedNow[4];

    DrawMenuText(120, 360, "(OW", 7, 0x3ecd4fdf);
    DrawMenuText(144, 386, coinGilLabel, 5, 0x3ecd4fdf);
    DrawMenuText(144, 404, coinAfterLabel, 5, 0x3ecd4fdf);
    DrawMenuText(144, 434, "'IL", 5, 0x3ecd4fdf);
    DrawNumber(264, 390, gilToThrow, 10, 7, 0x3ecd4fdf);
    DrawNumber(264, 414, partyGil - gilToThrow, 10, 7, 0x3ecd4fdf);
    DrawNumber(264, 438, partyGil, 10, 7, 0x3ecd4fdf);
    pictureX = 106;
    pictureY = 354;
    if (IsMenuDrawing() && ReserveSpritePrimitives(1, coinTexture)) {
        texU = (float)((battleMenuFrame * 2 & 0x3f) + 3) * 0.015625f;
        texV = (float)(3 - (battleMenuFrame & 0x1f)) * 0.03125f;
        sizeU = 2.46875f;
        sizeV = 1.625f;
        oneCoinUpperLeft = coinTexture->currentVertices;
        oneCoinUpperLeft->x = (float)pictureX;
        oneCoinUpperLeft->y = (float)pictureY;
        oneCoinUpperLeft->z = 0x3ecdd2f2;
        oneCoinUpperLeft->rhw = 0x3f800000;
        oneCoinUpperLeft->colour = -0x7f000001;
        oneCoinUpperLeft->specular = -0x1000000;
        oneCoinUpperLeft->u = *(int *)&texU;
        oneCoinUpperLeft->v = *(int *)&texV;
        coinLowerLeftPtr = coinTexture->currentVertices + 1;
        coinLowerLeftPtr->x = (float)pictureX;
        coinLowerLeftPtr->y = (float)pictureY + 104.0f;
        coinLowerLeftPtr->z = 0x3ecdd2f2;
        coinLowerLeftPtr->rhw = 0x3f800000;
        coinLowerLeftPtr->colour = -0x7f000001;
        coinLowerLeftPtr->specular = -0x1000000;
        coinLowerLeftPtr->u = *(int *)&texU;
        *(float *)&coinLowerLeftPtr->v = texV + sizeV;
        myCoinUpperRight = coinTexture->currentVertices + 2;
        myCoinUpperRight->x = (float)pictureX + 316.0f;
        myCoinUpperRight->y = (float)pictureY;
        myCoinUpperRight->z = 0x3ecdd2f2;
        myCoinUpperRight->rhw = 0x3f800000;
        myCoinUpperRight->colour = -0x7f000001;
        myCoinUpperRight->specular = -0x1000000;
        *(float *)&myCoinUpperRight->u = texU + sizeU;
        myCoinUpperRight->v = *(int *)&texV;
        coinLowerRight = coinTexture->currentVertices + 3;
        coinLowerRight->x = (float)pictureX + 316.0f;
        coinLowerRight->y = (float)pictureY + 104.0f;
        coinLowerRight->z = 0x3ecdd2f2;
        coinLowerRight->rhw = 0x3f800000;
        coinLowerRight->colour = -0x7f000001;
        coinLowerRight->specular = -0x1000000;
        *(float *)&coinLowerRight->u = texU + sizeU;
        *(float *)&coinLowerRight->v = texV + sizeV;
    }
}

/* WHAT IT DOES: Draws the window of the coin command, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D71D7 ff7 DrawBattleCoinWindowLow */
void DrawBattleCoinWindowLow(void)
{
    ScreenVertex *coinLowerRight;
    ScreenVertex *myCoinUpperRight;
    ScreenVertex *coinLowerLeftPtr;
    ScreenVertex *oneCoinUpperLeft;
    float sizeV;
    float sizeU;
    float texV;
    float texU;
    int pictureY;
    int pictureX;
    int unusedNow[4];

    DrawMenuTextLow(60, 180, "(OW", 7, 0x3ecd4fdf);
    DrawMenuTextLow(72, 193, coinGilLabel, 5, 0x3ecd4fdf);
    DrawMenuTextLow(72, 202, coinAfterLabel, 5, 0x3ecd4fdf);
    DrawMenuTextLow(72, 217, "'IL", 5, 0x3ecd4fdf);
    DrawNumberLow(132, 195, gilToThrow, 10, 7, 0x3ecd4fdf);
    DrawNumberLow(132, 207, partyGil - gilToThrow, 10, 7, 0x3ecd4fdf);
    DrawNumberLow(132, 219, partyGil, 10, 7, 0x3ecd4fdf);
    pictureX = menuOriginX + 53;
    pictureY = menuOriginY + 177;
    if (IsMenuDrawing() && ReserveSpritePrimitives(1, coinTexture)) {
        texU = (float)((battleMenuFrame * 2 & 0x3f) + 3) * 0.015625f;
        texV = (float)(3 - (battleMenuFrame & 0x1f)) * 0.03125;
        sizeU = 2.46875f;
        sizeV = 1.625f;
        oneCoinUpperLeft = coinTexture->currentVertices;
        oneCoinUpperLeft->x = (float)pictureX;
        oneCoinUpperLeft->y = (float)pictureY;
        oneCoinUpperLeft->z = 0x3ecdd2f2;
        oneCoinUpperLeft->rhw = 0x3f800000;
        oneCoinUpperLeft->colour = -0x7f000001;
        oneCoinUpperLeft->specular = -0x1000000;
        oneCoinUpperLeft->u = *(int *)&texU;
        oneCoinUpperLeft->v = *(int *)&texV;
        coinLowerLeftPtr = coinTexture->currentVertices + 1;
        coinLowerLeftPtr->x = (float)pictureX;
        coinLowerLeftPtr->y = (float)pictureY + 52.0f;
        coinLowerLeftPtr->z = 0x3ecdd2f2;
        coinLowerLeftPtr->rhw = 0x3f800000;
        coinLowerLeftPtr->colour = -0x7f000001;
        coinLowerLeftPtr->specular = -0x1000000;
        coinLowerLeftPtr->u = *(int *)&texU;
        *(float *)&coinLowerLeftPtr->v = texV + sizeV;
        myCoinUpperRight = coinTexture->currentVertices + 2;
        myCoinUpperRight->x = (float)pictureX + 158.0f;
        myCoinUpperRight->y = (float)pictureY;
        myCoinUpperRight->z = 0x3ecdd2f2;
        myCoinUpperRight->rhw = 0x3f800000;
        myCoinUpperRight->colour = -0x7f000001;
        myCoinUpperRight->specular = -0x1000000;
        *(float *)&myCoinUpperRight->u = texU + sizeU;
        myCoinUpperRight->v = *(int *)&texV;
        coinLowerRight = coinTexture->currentVertices + 3;
        coinLowerRight->x = (float)pictureX + 158.0f;
        coinLowerRight->y = (float)pictureY + 52.0f;
        coinLowerRight->z = 0x3ecdd2f2;
        coinLowerRight->rhw = 0x3f800000;
        coinLowerRight->colour = -0x7f000001;
        coinLowerRight->specular = -0x1000000;
        *(float *)&coinLowerRight->u = texU + sizeU;
        *(float *)&coinLowerRight->v = texV + sizeV;
    }
}

/* WHAT IT DOES: Draws the window that shows HP, MP or status of the party while a target is
 *      chosen, on the 640 by 480 screen.
 * HOW: What is shown depends on the chosen action: 0 HP, 1 MP, 2 status changes. Numbers are
 *      yellow at a quarter of the most, red for a member who is out. The status that is shown
 *      goes on to the next one every sixteen steps.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D74C8 ff7 DrawTargetInfoWindow */
void DrawTargetInfoWindow(void)
{
    s16 isAlive;
    s16 theGauge[2];
    s16 size[2];
    s16 value[2];
    s16 change[2];
    int oneGaugeColour;
    s16 myMember;
    BattleMemberRecord *battleRecords;

    battleRecords = (BattleMemberRecord *)memberBattleRecords;
    for (myMember = 0; myMember < 3; myMember++) {
        if (partyMembers[myMember] == 255) {
            continue;
        }
        isAlive = !(shownActors[myMember].shownStatuses & 1);
        DrawMenuText(176, myMember * 32 + 372, (char *)(characterRecordNumbers[partyMembers[myMember]] * 132 + (int)&characterRecords[0].name), isAlive ? 7 : 2, 0x3e9a1cac);
    }
    for (myMember = 0; myMember < 3; myMember++) {
        if (partyMembers[myMember] == 255) {
            continue;
        }
        isAlive = activeActors & 1 << myMember;
        switch (targetInfoKind) {
        case 0:
            if (isAlive) {
                DrawNumber(406, myMember * 32 + 376, displayedHp[myMember] >> 8, 4, (displayedHp[myMember] >> 8 > battleRecords[myMember].maxHp / 4) + 6, 0x3e9a1cac);
            } else {
                DrawNumber(406, myMember * 32 + 376, displayedHp[myMember] >> 8, 4, 2, 0x3e9a1cac);
            }
            DrawMenuSprite(462, myMember * 32 + 376, 216, 0, 4, 8, 1, 0, 0, 0x3e9a1cac);
            DrawNumber(470, myMember * 32 + 376, battleRecords[myMember].maxHp, 4, isAlive ? 7 : 2, 0x3e9a1cac);
            theGauge[0] = 406;
            theGauge[1] = myMember * 32 + 392;
            size[0] = 120;
            size[1] = 2;
            value[0] = hpGaugeLower[myMember] >> 8;
            change[1] = hpGaugeUpper[myMember] >> 8;
            value[1] = battleRecords[myMember].maxHp;
            change[0] = hpGaugeChange[myMember];
            oneGaugeColour = -0x7fff7f01;
            DrawGauge((Gauge *)theGauge, 0x3e9a1cac);
            break;
        case 1:
            if (isAlive) {
                DrawNumber(406, myMember * 32 + 376, displayedMp[myMember] >> 8, 4, (displayedMp[myMember] >> 8 > battleRecords[myMember].maxMp / 4) + 6, 0x3e9a1cac);
            } else {
                DrawNumber(406, myMember * 32 + 376, displayedMp[myMember] >> 8, 4, 2, 0x3e9a1cac);
            }
            DrawMenuSprite(462, myMember * 32 + 376, 216, 0, 4, 8, 1, 0, 0, 0x3e9a1cac);
            DrawNumber(470, myMember * 32 + 376, battleRecords[myMember].maxMp, 4, isAlive ? 7 : 2, 0x3e9a1cac);
            theGauge[0] = 406;
            theGauge[1] = myMember * 32 + 392;
            size[0] = 120;
            size[1] = 2;
            value[0] = mpGaugeLower[myMember] >> 8;
            change[1] = mpGaugeUpper[myMember] >> 8;
            value[1] = battleRecords[myMember].maxMp;
            change[0] = mpGaugeChange[myMember];
            oneGaugeColour = -0x7fff0080;
            DrawGauge((Gauge *)theGauge, 0x3e9a1cac);
            break;
        case 2:
            memberStatusShown[myMember] &= ~0x633803;
            if ((!(battleMenuFrame & 0xf) && memberStatusShown[myMember]) || (!(memberStatusShown[myMember] & 1 << shownStatusNumbers[myMember]) && memberStatusShown[myMember])) {
                do {
                    shownStatusNumbers[myMember]++;
                    shownStatusNumbers[myMember] %= 27;
                } while (!(memberStatusShown[myMember] & 1 << shownStatusNumbers[myMember]));
            }
            if (memberStatusShown[myMember]) {
                DrawMenuText(364, myMember * 32 + 372, (char *)(shownStatusNumbers[myMember] * 10 + (int)battleStatusNames), 3, 0x3e9a1cac);
            }
        }
    }
    DrawMenuSprite(172, 362, 128, 16, 26, 5, 1, 0, 0, 0x3e9a1cac);
    switch (targetInfoKind) {
    case 0:
        DrawMenuSprite(414, 362, 80, 0, 16, 5, 1, 0, 0, 0x3e9a1cac);
        break;
    case 1:
        DrawMenuSprite(414, 362, 96, 0, 16, 5, 1, 0, 0, 0x3e9a1cac);
        break;
    case 2:
        DrawMenuSprite(356, 362, 128, 24, 32, 5, 1, 0, 0, 0x3e9a1cac);
    }
}

/* WHAT IT DOES: Draws the window that shows HP, MP or status of the party while a target is
 *      chosen, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D7AFB ff7 DrawTargetInfoWindowLow */
void DrawTargetInfoWindowLow(void)
{
    s16 isAlive;
    s16 theGauge[2];
    s16 size[2];
    s16 value[2];
    s16 change[2];
    int oneGaugeColour;
    s16 myMember;
    BattleMemberRecord *battleRecords;

    battleRecords = (BattleMemberRecord *)memberBattleRecords;
    for (myMember = 0; myMember < 3; myMember++) {
        if (partyMembers[myMember] == 255) {
            continue;
        }
        isAlive = !(shownActors[myMember].shownStatuses & 1);
        DrawMenuTextLow(88, myMember * 16 + 186, (char *)(characterRecordNumbers[partyMembers[myMember]] * 132 + (int)&characterRecords[0].name), isAlive ? 7 : 2, 0x3e9a1cac);
    }
    for (myMember = 0; myMember < 3; myMember++) {
        if (partyMembers[myMember] == 255) {
            continue;
        }
        isAlive = activeActors & 1 << myMember;
        switch (targetInfoKind) {
        case 0:
            if (isAlive) {
                DrawNumberLow(203, myMember * 16 + 188, displayedHp[myMember] >> 8, 4, (displayedHp[myMember] >> 8 > battleRecords[myMember].maxHp / 4) + 6, 0x3e9a1cac);
            } else {
                DrawNumberLow(203, myMember * 16 + 188, displayedHp[myMember] >> 8, 4, 2, 0x3e9a1cac);
            }
            DrawMenuSpriteLow(231, myMember * 16 + 188, 216, 0, 4, 8, 1, 0, 0, 0x3e9a1cac);
            DrawNumberLow(235, myMember * 16 + 188, battleRecords[myMember].maxHp, 4, isAlive ? 7 : 2, 0x3e9a1cac);
            theGauge[0] = 203;
            theGauge[1] = myMember * 16 + 196;
            size[0] = 60;
            size[1] = 1;
            value[0] = hpGaugeLower[myMember] >> 8;
            change[1] = hpGaugeUpper[myMember] >> 8;
            value[1] = battleRecords[myMember].maxHp;
            change[0] = hpGaugeChange[myMember];
            oneGaugeColour = -0x7fff7f01;
            DrawGaugeLow((GaugeLow *)theGauge, 0x3e9a1cac);
            break;
        case 1:
            if (isAlive) {
                DrawNumberLow(203, myMember * 16 + 188, displayedMp[myMember] >> 8, 4, (displayedMp[myMember] >> 8 > battleRecords[myMember].maxMp / 4) + 6, 0x3e9a1cac);
            } else {
                DrawNumberLow(203, myMember * 16 + 188, displayedMp[myMember] >> 8, 4, 2, 0x3e9a1cac);
            }
            DrawMenuSpriteLow(231, myMember * 16 + 188, 216, 0, 4, 8, 1, 0, 0, 0x3e9a1cac);
            DrawNumberLow(235, myMember * 16 + 188, battleRecords[myMember].maxMp, 4, isAlive ? 7 : 2, 0x3e9a1cac);
            theGauge[0] = 203;
            theGauge[1] = myMember * 16 + 196;
            size[0] = 60;
            size[1] = 1;
            value[0] = mpGaugeLower[myMember] >> 8;
            change[1] = mpGaugeUpper[myMember] >> 8;
            value[1] = battleRecords[myMember].maxMp;
            change[0] = mpGaugeChange[myMember];
            oneGaugeColour = -0x7fff0080;
            DrawGaugeLow((GaugeLow *)theGauge, 0x3e9a1cac);
            break;
        case 2:
            memberStatusShown[myMember] &= ~0x633803;
            if ((!(battleMenuFrame & 0xf) && memberStatusShown[myMember]) || (!(memberStatusShown[myMember] & 1 << shownStatusNumbers[myMember]) && memberStatusShown[myMember])) {
                do {
                    shownStatusNumbers[myMember]++;
                    shownStatusNumbers[myMember] %= 27;
                } while (!(memberStatusShown[myMember] & 1 << shownStatusNumbers[myMember]));
            }
            if (memberStatusShown[myMember]) {
                DrawMenuTextLow(182, myMember * 16 + 186, (char *)(shownStatusNumbers[myMember] * 10 + (int)battleStatusNames), 3, 0x3e9a1cac);
            }
        }
    }
    DrawMenuSpriteLow(86, 181, 128, 16, 26, 5, 1, 0, 0, 0x3e9a1cac);
    switch (targetInfoKind) {
    case 0:
        DrawMenuSpriteLow(207, 181, 80, 0, 16, 5, 1, 0, 0, 0x3e9a1cac);
        break;
    case 1:
        DrawMenuSpriteLow(207, 181, 96, 0, 16, 5, 1, 0, 0, 0x3e9a1cac);
        break;
    case 2:
        DrawMenuSpriteLow(178, 181, 128, 24, 32, 5, 1, 0, 0, 0x3e9a1cac);
    }
}

/* WHAT IT DOES: Draws the commands of a manipulated enemy, on the 640 by 480 screen.
 * HOW: Shows three rows, four if the list scrolled. All names are white, refused ones too.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D8124 ff7 DrawManipulateCommands */
void DrawManipulateCommands(void)
{
    int curUnused;
    s16 rowCount;
    int spareUsed[4];
    s16 i;
    int notUsed;
    u8 *enemyCommands;
    ShownManipulateCursor *cursor;
    s16 scrollY;
    int unusedNow;

    enemyCommands = (u8 *)(manipulatedEnemy * 96 + (int)enemyCommandLists);
    cursor = (ShownManipulateCursor *)&battleMenuCursors[0].manipulateColumn;
    scrollY = cursor->rowStep * 8;
    MarkMenuPart(9);
    if (scrollY) {
        rowCount = 4;
    } else {
        rowCount = 3;
    }
    BeginBattleWindowList(19);
    for (i = 0; i < rowCount; i++) {
        DrawMenuText(116, scrollY + i * 32 + 352, (char *)GetKernelText(9, *(u8 *)((char *)enemyCommands + (cursor->firstRow + i) * 6), 8), 7, 0x3f004189);
    }
    EndBattleWindowList(19);
}

/* WHAT IT DOES: Draws the commands of a manipulated enemy, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D81F3 ff7 DrawManipulateCommandsLow */
void DrawManipulateCommandsLow(void)
{
    int curUnused;
    s16 rowCount;
    int spareUsed[4];
    s16 i;
    int notUsed;
    u8 *enemyCommands;
    ShownManipulateCursorLow *cursor;
    s16 scrollY;
    int unusedNow;

    enemyCommands = (u8 *)(manipulatedEnemy * 96 + (int)enemyCommandLists);
    cursor = (ShownManipulateCursorLow *)&battleMenuCursors[0].manipulateColumn;
    scrollY = cursor->rowStep * 4;
    MarkMenuPart(9);
    if (scrollY) {
        rowCount = 4;
    } else {
        rowCount = 3;
    }
    BeginBattleWindowList(19);
    for (i = 0; i < rowCount; i++) {
        DrawMenuTextLow(58, scrollY + i * 16 + 176, (char *)GetKernelText(9, *(u8 *)((char *)enemyCommands + (cursor->firstRow + i) * 6), 8), 7, 0x3f004189);
    }
    EndBattleWindowList(19);
}

/* WHAT IT DOES: Sets Cait Sith's three reels turning.
 * HOW: Clears the marks of stopped reels, ignores the button for ten steps and sets the speed
 *      to eight steps for a picture.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D82C2 ff7 StartCaitSlots */
void StartCaitSlots(void)
{
    int reel;

    for (reel = 0; reel < 3; reel++) {
        reelsStopped[reel] = 0;
    }
    stoppedReelCount = 0;
    reelButtonDelay = 10;
    reelSpeedShift = 2;
}

/* WHAT IT DOES: Tells how far Cait Sith's slots are.
 * HOW: Looks at the first reel and at the count of stopped ones.
 * Entry: nothing.
 * Exit: 0 when all reels turn, 2 when all three are stopped, 1 in between. */
/* @implements 0x006D8303 ff7 GetCaitSlotState */
int GetCaitSlotState(void)
{
    if (!reelsStopped[0]) {
        return 0;
    }
    if (stoppedReelCount == 3) {
        return 2;
    }
    return 1;
}

/* WHAT IT DOES: Turns, stops and draws Cait Sith's three reels, on the 640 by 480 screen.
 * HOW: Each reel has sixteen places for six pictures. A stopped reel runs on to the next whole
 *      picture. The outcome is rigged when the first reel is stopped, by its picture and the
 *      play time: a triple is let through one time in 64 for picture 0, one in two for 1 and 5,
 *      one in four for 3, always for 2 and 4. When it is, the second and third reel slip up to
 *      four pictures to match the one before; when it is not, a third reel that would match
 *      moves on. Button 32 stops the next reel; the last one stops the sound. The picture in
 *      the middle row of each reel is kept.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D8330 ff7 DrawCaitSlots */
void DrawCaitSlots(void)
{
    int pictureXUsed;
    int myReelPlace;
    int thisSheetY;
    int sheetX;
    int j;
    int i;
    int v;
    int rowShift;
    int u;
    int pictureY;

    BeginBattleWindowList(26);
    DrawReelShading(216, 354, 192, 100);
    for (i = 0; i < 3; i++) {
        if (!reelsStopped[i]) {
            reelPositions[i]++;
        } else if (reelPositions[i] & reelStepsPerPicture[reelSpeedShift] - 1) {
            reelPositions[i]++;
        } else {
            switch (i) {
            case 1:
                if (caitTripleAllowed && (caitMiddlePictures[0] != caitMiddlePicture2 && secondReelSlips)) {
                    reelPositions[i]++;
                    secondReelSlips--;
                }
                break;
            case 2:
                if (caitTripleAllowed) {
                    if (caitMiddlePicture2 != caitMiddlePicture3 && thirdReelSlips) {
                        reelPositions[i]++;
                        thirdReelSlips--;
                    }
                } else if (caitMiddlePictures[0] == caitMiddlePicture2 && caitMiddlePicture2 == caitMiddlePicture3) {
                    reelPositions[i]++;
                }
            }
        }
    }
    switch (battleLimitMember) {
    case 0:
        sheetX = 320;
        thisSheetY = 0;
        break;
    case 1:
        sheetX = 320;
        thisSheetY = 256;
        break;
    case 2:
        sheetX = 384;
        thisSheetY = 256;
    }
    for (i = 0; i < 3; i++) {
        rowShift = 96 / reelStepsPerPicture[reelSpeedShift] * (reelPositions[i] & reelStepsPerPicture[reelSpeedShift] - 1);
        myReelPlace = reelPositions[i] >> reelSpeedShift + 1 & 0xf;
        for (j = 0; j < 3; j++) {
            pictureXUsed = i * 64 + 216;
            pictureY = rowShift + j * 96 + 260;
            u = *(u16 *)((char *)caitPicturePlacesHigh + i * 32 + *(u8 *)((char *)caitReelPictures + i * 16 + (j - myReelPlace & 0xf)) * 4);
            v = *(u16 *)((char *)caitPicturePlacesHigh + i * 32 + *(u8 *)((char *)caitReelPictures + i * 16 + (j - myReelPlace & 0xf)) * 4 + 2);
            DrawCaitSlotPicture(pictureXUsed, pictureY, u, v, *(u8 *)((char *)caitReelPictures + i * 16 + (j - myReelPlace & 0xf)) ? 2 : 1);
        }
    }
    if (reelButtonDelay) {
        reelButtonDelay--;
    }
    if (AreButtonsPressed(32) && (!reelButtonDelay && !isBattlePaused)) {
        switch (stoppedReelCount) {
        case 1:
            if (caitTripleAllowed) {
                secondReelSlips = 4;
            }
            break;
        case 2:
            if (caitTripleAllowed) {
                thirdReelSlips = 4;
            }
        }
        if (!stoppedReelCount) {
            caitTripleAllowed = 0;
            switch (caitMiddlePictures[0]) {
            case 0:
                if (!(playSeconds & 0x3f)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 1:
            case 5:
                if (!(playSeconds & 1)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 3:
                if (!(playSeconds & 3)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 2:
            case 4:
                caitTripleAllowed = 1;
            }
        }
        reelsStopped[stoppedReelCount] = 1;
        if (stoppedReelCount < 4) {
            if (stoppedReelCount == 2) {
                PlaySoundOnChannel(64, 483, 4);
            }
            stoppedReelCount++;
        }
    }
    for (i = 0; i < 3; i++) {
        myReelPlace = (reelPositions[i] >> reelSpeedShift + 1 & 0xf) + (reelPositions[i] & reelStepsPerPicture[reelSpeedShift] - 1 ? 1 : 0);
        caitMiddlePictures[i] = *(u8 *)((char *)caitReelPictures + i * 16 + (1 - myReelPlace & 0xf));
    }
    EndBattleWindowList(26);
}

/* WHAT IT DOES: Turns, stops and draws Cait Sith's three reels, on the 320 by 240 screen.
 * HOW: The same as for the larger screen, with the one picture of the smaller set, half the
 *      distances and the places of its own table.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D8874 ff7 DrawCaitSlotsLow */
void DrawCaitSlotsLow(void)
{
    ScreenVertex *bottomRightPicture;
    ScreenVertex *pictureUpperRight;
    ScreenVertex *onePictureLowerLeft;
    ScreenVertex *topLeftPicture;
    int pictureXUsed;
    int myReelPlace;
    int thisSheetY;
    int sheetX;
    int j;
    int i;
    int curPictureV;
    int rowShift;
    int thePictureU;
    int pictureY;

    BeginBattleWindowList(26);
    DrawReelShadingLow(108, 177, 96, 50);
    for (i = 0; i < 3; i++) {
        if (!reelsStopped[i]) {
            reelPositions[i]++;
        } else if (reelPositions[i] & reelStepsPerPicture[reelSpeedShift] - 1) {
            reelPositions[i]++;
        } else {
            switch (i) {
            case 1:
                if (caitTripleAllowed && (caitMiddlePictures[0] != caitMiddlePicture2 && secondReelSlips)) {
                    reelPositions[i]++;
                    secondReelSlips--;
                }
                break;
            case 2:
                if (caitTripleAllowed) {
                    if (caitMiddlePicture2 != caitMiddlePicture3 && thirdReelSlips) {
                        reelPositions[i]++;
                        thirdReelSlips--;
                    }
                } else if (caitMiddlePictures[0] == caitMiddlePicture2 && caitMiddlePicture2 == caitMiddlePicture3) {
                    reelPositions[i]++;
                }
            }
        }
    }
    switch (battleLimitMember) {
    case 0:
        sheetX = 320;
        thisSheetY = 0;
        break;
    case 1:
        sheetX = 320;
        thisSheetY = 256;
        break;
    case 2:
        sheetX = 384;
        thisSheetY = 256;
    }
    if (IsMenuDrawing() && ReserveSpritePrimitives(9, caitSlotTextureLow)) {
        for (i = 0; i < 3; i++) {
            rowShift = 48 / reelStepsPerPicture[reelSpeedShift] * (reelPositions[i] & reelStepsPerPicture[reelSpeedShift] - 1);
            myReelPlace = reelPositions[i] >> reelSpeedShift + 1 & 0xf;
            for (j = 0; j < 3; j++) {
                pictureXUsed = i * 32 + 108;
                pictureY = rowShift + j * 48 + 130;
                thePictureU = *(u16 *)((char *)caitPicturePlacesLow + i * 32 + *(u8 *)((char *)caitReelPictures + i * 16 + (j - myReelPlace & 0xf)) * 4);
                curPictureV = *(u16 *)((char *)caitPicturePlacesLow + i * 32 + *(u8 *)((char *)caitReelPictures + i * 16 + (j - myReelPlace & 0xf)) * 4 + 2);
                caitPictureU = (float)thePictureU * 0.0078125f;
                caitPictureV = (float)curPictureV * 0.00390625f;
                caitPictureWidth = 0.25f;
                caitPictureHeight = 0.1875f;
                pictureXUsed += menuOriginX;
                pictureY += menuOriginY;
                topLeftPicture = caitSlotTextureLow->currentVertices;
                topLeftPicture->x = (float)pictureXUsed;
                topLeftPicture->y = (float)pictureY;
                topLeftPicture->z = 0x3ecd4fdf;
                topLeftPicture->rhw = 0x3f800000;
                topLeftPicture->colour = -0x7f000001;
                topLeftPicture->specular = -0x1000000;
                topLeftPicture->u = *(int *)&caitPictureU;
                topLeftPicture->v = *(int *)&caitPictureV;
                onePictureLowerLeft = caitSlotTextureLow->currentVertices + 1;
                onePictureLowerLeft->x = (float)pictureXUsed;
                onePictureLowerLeft->y = (float)pictureY + 48.0f;
                onePictureLowerLeft->z = 0x3ecd4fdf;
                onePictureLowerLeft->rhw = 0x3f800000;
                onePictureLowerLeft->colour = -0x7f000001;
                onePictureLowerLeft->specular = -0x1000000;
                onePictureLowerLeft->u = *(int *)&caitPictureU;
                *(float *)&onePictureLowerLeft->v = caitPictureV + caitPictureHeight;
                pictureUpperRight = caitSlotTextureLow->currentVertices + 2;
                pictureUpperRight->x = (float)pictureXUsed + 32.0f;
                pictureUpperRight->y = (float)pictureY;
                pictureUpperRight->z = 0x3ecd4fdf;
                pictureUpperRight->rhw = 0x3f800000;
                pictureUpperRight->colour = -0x7f000001;
                pictureUpperRight->specular = -0x1000000;
                *(float *)&pictureUpperRight->u = caitPictureU + caitPictureWidth;
                pictureUpperRight->v = *(int *)&caitPictureV;
                bottomRightPicture = caitSlotTextureLow->currentVertices + 3;
                bottomRightPicture->x = (float)pictureXUsed + 32.0f;
                bottomRightPicture->y = (float)pictureY + 48.0f;
                bottomRightPicture->z = 0x3ecd4fdf;
                bottomRightPicture->rhw = 0x3f800000;
                bottomRightPicture->colour = -0x7f000001;
                bottomRightPicture->specular = -0x1000000;
                *(float *)&bottomRightPicture->u = caitPictureU + caitPictureWidth;
                *(float *)&bottomRightPicture->v = caitPictureV + caitPictureHeight;
                *caitSlotTextureLow->currentPalette = *(u8 *)((char *)caitReelPictures + i * 16 + (j - myReelPlace & 0xf)) ? 2 : 1;
                caitSlotTextureLow->lastPalette = *(u8 *)((char *)caitReelPictures + i * 16 + (j - myReelPlace & 0xf)) ? 2 : 1;
                *(int *)((char *)caitSlotTextureLow + 112) += caitSlotTextureLow->vertexBytes;
                caitSlotTextureLow->currentPalette++;
            }
        }
    }
    if (reelButtonDelay) {
        reelButtonDelay--;
    }
    if (AreButtonsPressed(32) && (!reelButtonDelay && !isBattlePaused)) {
        switch (stoppedReelCount) {
        case 1:
            if (caitTripleAllowed) {
                secondReelSlips = 4;
            }
            break;
        case 2:
            if (caitTripleAllowed) {
                thirdReelSlips = 4;
            }
        }
        if (!stoppedReelCount) {
            caitTripleAllowed = 0;
            switch (caitMiddlePictures[0]) {
            case 0:
                if (!(playSeconds & 0x3f)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 1:
            case 5:
                if (!(playSeconds & 1)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 3:
                if (!(playSeconds & 3)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 2:
            case 4:
                caitTripleAllowed = 1;
            }
        }
        reelsStopped[stoppedReelCount] = 1;
        if (stoppedReelCount < 4) {
            if (stoppedReelCount == 2) {
                PlaySoundOnChannel(64, 483, 4);
            }
            stoppedReelCount++;
        }
    }
    for (i = 0; i < 3; i++) {
        myReelPlace = (reelPositions[i] >> reelSpeedShift + 1 & 0xf) + (reelPositions[i] & reelStepsPerPicture[reelSpeedShift] - 1 ? 1 : 0);
        caitMiddlePictures[i] = *(u8 *)((char *)caitReelPictures + i * 16 + (1 - myReelPlace & 0xf));
    }
    EndBattleWindowList(26);
}

/* WHAT IT DOES: Stops the next of Cait Sith's reels when button 32 is pressed. Nobody calls it;
 *      the drawing routines hold a copy.
 * HOW: Decides at the first reel whether a triple is let through, by its picture and the play
 *      time. Gives the second and the third reel four pictures to slip when it is. The last
 *      reel stops the sound.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D901B ff7 StopCaitSlotReel */
void StopCaitSlotReel(void)
{
    if (AreButtonsPressed(32) && (!reelButtonDelay && !isBattlePaused)) {
        switch (stoppedReelCount) {
        case 1:
            if (caitTripleAllowed) {
                secondReelSlips = 4;
            }
            break;
        case 2:
            if (caitTripleAllowed) {
                thirdReelSlips = 4;
            }
        }
        if (!stoppedReelCount) {
            caitTripleAllowed = 0;
            switch (caitMiddlePictures[0]) {
            case 0:
                if (!(playSeconds & 0x3f)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 1:
            case 5:
                if (!(playSeconds & 1)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 3:
                if (!(playSeconds & 3)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 2:
            case 4:
                caitTripleAllowed = 1;
            }
        }
        reelsStopped[stoppedReelCount] = 1;
        if (stoppedReelCount < 4) {
            if (stoppedReelCount == 2) {
                PlaySoundOnChannel(64, 483, 4);
            }
            stoppedReelCount++;
        }
    }
}

/* WHAT IT DOES: Keeps the pictures on which Cait Sith's reels have stopped, for the limit
 *      break.
 * HOW: Reads the picture in the middle row of each reel.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D9169 ff7 StoreCaitSlotResults */
void StoreCaitSlotResults(void)
{
    int reelPlace;
    int reel;

    for (reel = 0; reel < 3; reel++) {
        reelPlace = reelPositions[reel] >> reelSpeedShift + 1 & 0xf;
        slotResults[reel] = *(u8 *)((char *)caitReelPictures + reel * 16 + (1 - reelPlace & 0xf));
    }
}

/* WHAT IT DOES: Sets Tifa's reels turning, one for each limit break she has learned.
 * HOW: The limit level sets how many of the bits of the learned limits count: 3, 6, 9 or 10.
 *      Each bit that is set gives a reel. Clears the marks of stopped reels and ignores the
 *      button for ten steps.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D91CD ff7 StartTifaReels */
void StartTifaReels(void)
{
    int limitCount;
    int limit;

    for (limit = 0; limit < 7; limit++) {
        reelsStopped[limit] = 0;
    }
    stoppedReelCount = 0;
    reelButtonDelay = 10;
    reelSpeedShift = 2;
    switch (tifaLimitLevel) {
    case 1:
        limitCount = 3;
        break;
    case 2:
        limitCount = 6;
        break;
    case 3:
        limitCount = 9;
        break;
    case 4:
        limitCount = 10;
    }
    limit = 0;
    for (tifaReelCount = limit; limit < limitCount; limit++) {
        if (tifaLearnedLimits & 1 << limit) {
            tifaReelLimits[tifaReelCount] = limit;
            tifaReelCount++;
        }
    }
}

/* WHAT IT DOES: Tells how far Tifa's reels are.
 * HOW: Looks at the first reel and at the count of stopped ones.
 * Entry: nothing.
 * Exit: 0 when all reels turn, 2 when all are stopped, 1 in between. */
/* @implements 0x006D92C1 ff7 GetTifaReelState */
int GetTifaReelState(void)
{
    if (!reelsStopped[0]) {
        return 0;
    }
    if (stoppedReelCount == tifaReelCount) {
        return 2;
    }
    return 1;
}

/* WHAT IT DOES: Turns, stops and draws Tifa's reels, on the 640 by 480 screen.
 * HOW: The reels stand centred, each with sixteen places for three pictures of its own row in
 *      the table. A turning reel moves by 4 dots a step and shows a picture every four steps,
 *      so it seems to run at double speed; a stopped one runs on to the next whole picture.
 *      Button 32 stops the next reel; the last one stops the sound.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D92F5 ff7 DrawTifaReels */
void DrawTifaReels(void)
{
    int firstX;
    int unused;
    int row;
    int pictureUHeld;
    int reel;
    int unusedKept[2];

    firstX = 320 - tifaReelCount * 64 / 2;
    BeginBattleWindowList(27);
    DrawReelShading(firstX, 354, tifaReelCount * 64, 100);
    for (reel = 0; reel < tifaReelCount; reel++) {
        for (row = 0; row < 5; row++) {
            switch (*(u8 *)((char *)tifaReelPictures + tifaReelLimits[reel] * 16 + (row - reelPositions[reel] / 4 & 0xf))) {
            case 2:
                pictureUHeld = 160;
                break;
            case 1:
                pictureUHeld = 192;
                break;
            case 0:
                pictureUHeld = 224;
            }
            if (reelsStopped[reel]) {
                DrawMenuSprite(firstX + reel * 64, row * 32 + (reelPositions[reel] & 3) * 8 + 324, pictureUHeld, 64, 32, 16, 11, 0, 0, 0x3ecd4fdf);
            } else {
                DrawMenuSprite(firstX + reel * 64, row * 32 + (reelPositions[reel] & 7) * 4 + 324, pictureUHeld, 64, 32, 16, 11, 0, 0, 0x3ecd4fdf);
            }
        }
    }
    EndBattleWindowList(27);
    for (reel = 0; reel < tifaReelCount; reel++) {
        if (!reelsStopped[reel]) {
            reelPositions[reel]++;
        } else if (reelsStopped[reel] && reelPositions[reel] & 3) {
            reelPositions[reel]++;
        }
    }
    if (reelButtonDelay) {
        reelButtonDelay--;
    }
    if (AreButtonsPressed(32) && (!reelButtonDelay && !isBattlePaused)) {
        reelsStopped[stoppedReelCount] = 1;
        if (stoppedReelCount < tifaReelCount) {
            stoppedReelCount++;
            if (stoppedReelCount == tifaReelCount) {
                PlaySoundOnChannel(64, 483, 4);
            }
        }
    }
}

/* WHAT IT DOES: Turns, stops and draws Tifa's reels, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D95AD ff7 DrawTifaReelsLow */
void DrawTifaReelsLow(void)
{
    int firstX;
    int unused;
    int row;
    int pictureUHeld;
    int reel;
    int unusedKept[2];

    firstX = 160 - tifaReelCount * 32 / 2;
    BeginBattleWindowList(27);
    DrawReelShadingLow(firstX, 177, tifaReelCount * 32, 50);
    for (reel = 0; reel < tifaReelCount; reel++) {
        for (row = 0; row < 5; row++) {
            switch (*(u8 *)((char *)tifaReelPictures + tifaReelLimits[reel] * 16 + (row - reelPositions[reel] / 4 & 0xf))) {
            case 2:
                pictureUHeld = 160;
                break;
            case 1:
                pictureUHeld = 192;
                break;
            case 0:
                pictureUHeld = 224;
            }
            if (reelsStopped[reel]) {
                DrawMenuSpriteLow(firstX + reel * 32, row * 16 + (reelPositions[reel] & 3) * 4 + 162, pictureUHeld, 64, 32, 16, 11, 0, 0, 0x3ecd4fdf);
            } else {
                DrawMenuSpriteLow(firstX + reel * 32, row * 16 + (reelPositions[reel] & 7) * 2 + 162, pictureUHeld, 64, 32, 16, 11, 0, 0, 0x3ecd4fdf);
            }
        }
    }
    EndBattleWindowList(27);
    for (reel = 0; reel < tifaReelCount; reel++) {
        if (!reelsStopped[reel]) {
            reelPositions[reel]++;
        } else if (reelsStopped[reel] && reelPositions[reel] & 3) {
            reelPositions[reel]++;
        }
    }
    if (reelButtonDelay) {
        reelButtonDelay--;
    }
    if (AreButtonsPressed(32) && (!reelButtonDelay && !isBattlePaused)) {
        reelsStopped[stoppedReelCount] = 1;
        if (stoppedReelCount < tifaReelCount) {
            stoppedReelCount++;
            if (stoppedReelCount == tifaReelCount) {
                PlaySoundOnChannel(64, 483, 4);
            }
        }
    }
}

/* WHAT IT DOES: Stops the next of Tifa's reels when button 32 is pressed. Nobody calls it; the
 *      drawing routines hold a copy.
 * HOW: The last reel stops the sound.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D9865 ff7 StopTifaReel */
void StopTifaReel(void)
{
    if (AreButtonsPressed(32) && (!reelButtonDelay && !isBattlePaused)) {
        reelsStopped[stoppedReelCount] = 1;
        if (stoppedReelCount < tifaReelCount) {
            stoppedReelCount++;
            if (stoppedReelCount == tifaReelCount) {
                PlaySoundOnChannel(64, 483, 4);
            }
        }
    }
}

/* WHAT IT DOES: Keeps the pictures on which Tifa's reels have stopped, for the limit break.
 * HOW: Reads the picture in the middle row of each reel.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D98E4 ff7 StoreTifaReelResults */
void StoreTifaReelResults(void)
{
    int reel;

    for (reel = 0; reel < tifaReelCount; reel++) {
        tifaReelResults[reel] = *(u8 *)((char *)tifaReelPictures + tifaReelLimits[reel] * 16 + (2 - reelPositions[reel] / 4 & 0xf));
    }
}

/* WHAT IT DOES: Lets the newest reel of the Battle Square turn.
 * HOW: Clears a value that is not read and ignores the button for ten steps.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D994B ff7 StartArenaReel */
void StartArenaReel(void)
{
    int unused[2];

    arenaReelCleared = 0;
    reelButtonDelay = 10;
}

/* WHAT IT DOES: Takes the three handicaps for the next reel of the Battle Square.
 * HOW: The loaded data has a row of 21 entries for each start value; the entries of a reel
 *      stand seven apart in it. Without data all seven reels are cleared.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D9963 ff7 LoadArenaReel */
void LoadArenaReel(void)
{
    int i;
    int *reelData;

    reelData = (int *)arenaReelData;
    if (reelData) {
        for (i = 0; i < 3; i++) {
            arenaReels[arenaFightsWon * 3 + i] = reelData[(arenaReelRow * 7 * 3 + i * 7 + arenaFightsWon)];
        }
    } else {
        for (i = 0; i < 21; i++) {
            arenaReels[i] = 0;
        }
    }
}

/* WHAT IT DOES: Tells whether the newest reel of the Battle Square is stopped.
 * HOW: Reads its mark.
 * Entry: nothing.
 * Exit: 1 when it is stopped. */
/* @implements 0x006D99F9 ff7 IsArenaReelStopped */
int IsArenaReelStopped(void)
{
    return arenaReelsStopped[arenaFightsWon];
}

/* WHAT IT DOES: Draws the window of the Battle Square between two fights, on the 640 by 480
 *      screen, and turns its reels.
 * HOW: By the step: 0 the question whether to go on with the battle points so far, 1 the reels,
 *      one for each fight so far, 2 the word to start, 3 what the reel has brought, 5 the
 *      praise. A reel shows three handicaps in turn, taken from a picture of five to a row,
 *      with a palette for each. A stopped reel runs on to the next whole picture. Button 32
 *      stops the newest reel and its sound.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D9A0F ff7 DrawArenaWindow */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawArenaWindow(void)
{
    int firstX;
    int notUsed[2];
    int handicap;
    int oneNotUsed;
    int count;
    int spare;
    int ownJ;
    int pictureVNow;
    int u;
    int theBattlePoints;
    int textWidthNow;
    int myReel;
    int unused[4];
    int pictureX;
    int theY;

    switch (arenaStep) {
    case 0:
        savedArenaFights = arenaFightsWon + 1;
        DrawMenuText(32, 364, arenaQuestionText, 7, 0x3ecd4fdf);
        DrawMenuText(92, 404, "/F", 7, 0x3ecd4fdf);
        theBattlePoints = battlePointsByte0 + battlePointsByte1 * 256 + (battlePointsByte2 << 16) + (battlePointsByte3 << 24);
        DrawMenuText(352, 372, "#URRENT", 5, 0x3ecd4fdf);
        DrawNumber(480, 404, theBattlePoints, 10, 7, 0x3ecd4fdf);
        break;
    case 1:
        count = arenaFightsWon + 1;
        firstX = 320 - count * 64 / 2;
        BeginBattleWindowList(28);
        DrawReelShading(firstX, 354, count * 64, 100);
        for (myReel = 0; myReel < count; myReel++) {
            for (ownJ = 0; ownJ < 4; ownJ++) {
                handicap = arenaReels[myReel * 3 + abs((ownJ - 1 - arenaReelPositions[myReel] / 8) % 3)] >> 24;
                u = handicap % 5;
                pictureVNow = handicap / 5;
                u *= 64;
                pictureVNow *= 64;
                theY = ownJ * 64 + (arenaReelPositions[myReel] & 7) * 8 + 244;
                pictureX = firstX + myReel * 64;
                DrawArenaReelPicture(pictureX, theY, u, pictureVNow, handicapPalettes[handicap]);
            }
        }
        EndBattleWindowList(28);
        for (myReel = 0; myReel < count; myReel++) {
            if (!arenaReelsStopped[myReel]) {
                arenaReelPositions[myReel]++;
            } else if (arenaReelsStopped[myReel] && arenaReelPositions[myReel] & 7) {
                arenaReelPositions[myReel]++;
            }
        }
        if (reelButtonDelay) {
            reelButtonDelay--;
        }
        if (AreButtonsPressed(32) && (!reelButtonDelay && !isBattlePaused)) {
            arenaReelsStopped[arenaFightsWon] = 1;
            PlaySoundOnChannel(64, 483, 4);
        }
        break;
    case 2:
        textWidthNow = GetTextWidth(arenaSlotText);
        DrawMenuText(320 - textWidthNow / 2, 392, arenaSlotText, battleMenuFrame & 7, 0x3ecd4fdf);
        break;
    case 3:
        DrawMenuText(274, 404, arenaResultTexts, 7, 0x3ecd4fdf);
        DrawMenuText(170, 372, (char *)(((arenaReels[arenaFightsWon * 3 + abs((1 - arenaReelPositions[arenaFightsWon] / 8) % 3)] >> 24) + 1) * 32 + (int)arenaResultTexts), battleMenuFrame & 7, 0x3ecd4fdf);
        break;
    case 5:
        DrawMenuText(320 - GetTextWidth(arenaPraiseText) / 2, 372, arenaPraiseText, battleMenuFrame & 7, 0x3ecd4fdf);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws the window of the Battle Square between two fights, on the 320 by 240
 *      screen, and turns its reels.
 * HOW: The same as for the larger screen, with the one picture of the smaller set and half the
 *      distances.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D9E5C ff7 DrawArenaWindowLow */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawArenaWindowLow(void)
{
    ScreenVertex *bottomRightPicture;
    ScreenVertex *pictureUpperRight;
    ScreenVertex *onePictureLowerLeft;
    ScreenVertex *topLeftPicture;
    int curFirstX;
    float sizeV;
    float sizeU;
    int handicap;
    float curPictureV;
    int reelCount;
    float thePictureU;
    int rowNow;
    int sheetYUsed;
    int sheetXVar;
    int thisBattlePoints;
    int textWidth;
    int myReel;
    int unused[4];
    int pictureX;
    int theY;

    switch (arenaStep) {
    case 0:
        savedArenaFights = arenaFightsWon + 1;
        DrawMenuTextLow(16, 182, arenaQuestionText, 7, 0x3ecd4fdf);
        DrawMenuTextLow(46, 202, "/F", 7, 0x3ecd4fdf);
        thisBattlePoints = battlePointsByte0 + battlePointsByte1 * 256 + (battlePointsByte2 << 16) + (battlePointsByte3 << 24);
        DrawMenuTextLow(176, 186, "#URRENT", 5, 0x3ecd4fdf);
        DrawNumberLow(240, 202, thisBattlePoints, 10, 7, 0x3ecd4fdf);
        break;
    case 1:
        reelCount = arenaFightsWon + 1;
        curFirstX = 160 - reelCount * 32 / 2;
        BeginBattleWindowList(28);
        DrawReelShadingLow(curFirstX, 177, reelCount * 32, 50);
        if (IsMenuDrawing() && ReserveSpritePrimitives(reelCount * 4, arenaReelTextureLow)) {
            for (myReel = 0; myReel < reelCount; myReel++) {
                for (rowNow = 0; rowNow < 4; rowNow++) {
                    handicap = arenaReels[myReel * 3 + abs((rowNow - 1 - arenaReelPositions[myReel] / 8) % 3)] >> 24;
                    sheetXVar = handicap % 5;
                    sheetYUsed = handicap / 5;
                    sheetXVar *= 32;
                    sheetYUsed *= 32;
                    theY = rowNow * 32 + (arenaReelPositions[myReel] & 7) * 4 + 122;
                    pictureX = curFirstX + myReel * 32;
                    thePictureU = (float)sheetXVar * 0.00390625f;
                    curPictureV = (float)sheetYUsed * 0.00390625f;
                    sizeV = 0.125f;
                    sizeU = sizeV;
                    pictureX += menuOriginX;
                    theY += menuOriginY;
                    topLeftPicture = arenaReelTextureLow->currentVertices;
                    topLeftPicture->x = (float)pictureX;
                    topLeftPicture->y = (float)theY;
                    topLeftPicture->z = 0x3ecd4fdf;
                    topLeftPicture->rhw = 0x3f800000;
                    topLeftPicture->colour = -0x7f000001;
                    topLeftPicture->specular = -0x1000000;
                    topLeftPicture->u = *(int *)&thePictureU;
                    topLeftPicture->v = *(int *)&curPictureV;
                    onePictureLowerLeft = arenaReelTextureLow->currentVertices + 1;
                    onePictureLowerLeft->x = (float)pictureX;
                    onePictureLowerLeft->y = (float)theY + 32.0f;
                    onePictureLowerLeft->z = 0x3ecd4fdf;
                    onePictureLowerLeft->rhw = 0x3f800000;
                    onePictureLowerLeft->colour = -0x7f000001;
                    onePictureLowerLeft->specular = -0x1000000;
                    onePictureLowerLeft->u = *(int *)&thePictureU;
                    *(float *)&onePictureLowerLeft->v = curPictureV + sizeV;
                    pictureUpperRight = arenaReelTextureLow->currentVertices + 2;
                    pictureUpperRight->x = (float)pictureX + 32.0f;
                    pictureUpperRight->y = (float)theY;
                    pictureUpperRight->z = 0x3ecd4fdf;
                    pictureUpperRight->rhw = 0x3f800000;
                    pictureUpperRight->colour = -0x7f000001;
                    pictureUpperRight->specular = -0x1000000;
                    *(float *)&pictureUpperRight->u = thePictureU + sizeU;
                    pictureUpperRight->v = *(int *)&curPictureV;
                    bottomRightPicture = arenaReelTextureLow->currentVertices + 3;
                    bottomRightPicture->x = (float)pictureX + 32.0f;
                    bottomRightPicture->y = (float)theY + 32.0f;
                    bottomRightPicture->z = 0x3ecd4fdf;
                    bottomRightPicture->rhw = 0x3f800000;
                    bottomRightPicture->colour = -0x7f000001;
                    bottomRightPicture->specular = -0x1000000;
                    *(float *)&bottomRightPicture->u = thePictureU + sizeU;
                    *(float *)&bottomRightPicture->v = curPictureV + sizeV;
                    *arenaReelTextureLow->currentPalette = handicapPalettes[handicap];
                    arenaReelTextureLow->lastPalette = (int)((void *)handicapPalettes[handicap]);
                    *(int *)((char *)arenaReelTextureLow + 112) += arenaReelTextureLow->vertexBytes;
                    arenaReelTextureLow->currentPalette++;
                }
            }
        }
        EndBattleWindowList(28);
        for (myReel = 0; myReel < reelCount; myReel++) {
            if (!arenaReelsStopped[myReel]) {
                arenaReelPositions[myReel]++;
            } else if (arenaReelsStopped[myReel] && arenaReelPositions[myReel] & 7) {
                arenaReelPositions[myReel]++;
            }
        }
        if (reelButtonDelay) {
            reelButtonDelay--;
        }
        if (AreButtonsPressed(32) && (!reelButtonDelay && !isBattlePaused)) {
            arenaReelsStopped[arenaFightsWon] = 1;
            PlaySoundOnChannel(64, 483, 4);
        }
        break;
    case 2:
        textWidth = GetTextWidthLow(arenaSlotText);
        DrawMenuTextLow(160 - textWidth / 2, 196, arenaSlotText, battleMenuFrame & 7, 0x3ecd4fdf);
        break;
    case 3:
        DrawMenuTextLow(137, 202, arenaResultTexts, 7, 0x3ecd4fdf);
        DrawMenuTextLow(85, 186, (char *)(((arenaReels[arenaFightsWon * 3 + abs((1 - arenaReelPositions[arenaFightsWon] / 8) % 3)] >> 24) + 1) * 32 + (int)arenaResultTexts), battleMenuFrame & 7, 0x3ecd4fdf);
        break;
    case 5:
        DrawMenuTextLow(160 - GetTextWidthLow(arenaPraiseText) / 2, 186, arenaPraiseText, battleMenuFrame & 7, 0x3ecd4fdf);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Stops the newest reel of the Battle Square when button 32 is pressed. Nobody
 *      calls it; the drawing routines hold a copy.
 * HOW: Sets its mark and stops the sound.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006DA4C4 ff7 StopArenaReel */
void StopArenaReel(void)
{
    if (AreButtonsPressed(32) && (!reelButtonDelay && !isBattlePaused)) {
        arenaReelsStopped[arenaFightsWon] = 1;
        PlaySoundOnChannel(64, 483, 4);
    }
}

/* WHAT IT DOES: Gives the battle points for a stopped reel of the Battle Square and does what
 *      its handicap says.
 * HOW: The upper byte of the entry in the middle row is the handicap, the rest the points.
 *      Handicaps 0 to 5 break materia, 6 takes the accessory, 10 halves dexterity, 15 takes 30
 *      HP for each hour played, 16 and 17 take 5 or 10 levels, 18 to 20 halve the most HP, the
 *      most MP or both, 21 takes all MP, 23 heals, 12 to 14 bring Mini, Poison and Toad. A
 *      level or HP that comes out wrong is set to 1. Then the fighter's values are worked out
 *      anew, and what earlier reels brought is done again: 7 refuses items, 8 halves defence, 9
 *      attack, 11 the accuracy of the weapon.
 * Entry: nothing.
 * Exit: nothing; the record of the fighter, his battle values and the points in the saved game
 *        are changed. */
/* @implements 0x006DA50E ff7 ApplyArenaHandicap */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ApplyArenaHandicap(void)
{
    int oneFighter;
    int lastReel;
    int battlePoints;
    int i;
    int handicap;
    int curPlace;

    lastReel = arenaFightsWon - 1;
    battlePoints = battlePointsByte0 + battlePointsByte1 * 256 + (battlePointsByte2 << 16) + (battlePointsByte3 << 24);
    battlePoints += arenaReels[lastReel * 3 + abs((1 - arenaReelPositions[lastReel] / 8) % 3)] & 0xffffff;
    battlePointsByte0 = battlePoints & 0xff;
    battlePointsByte1 = battlePoints >> 8 & 0xff;
    battlePointsByte2 = battlePoints >> 16 & 0xff;
    battlePointsByte3 = battlePoints >> 24 & 0xff;
    handicap = arenaReels[lastReel * 3 + abs((1 - arenaReelPositions[lastReel] / 8) % 3)] >> 24;
    oneFighter = GetArenaFighter();
    curPlace = GetArenaFighterPlace();
    arenaHandicaps = 0;
    switch ((u32)handicap) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        BreakArenaMateria(oneFighter, handicap);
        battleMenuCursors[curPlace].column = 0;
        battleMenuCursors[curPlace].row = 0;
        break;
    case 6:
        characterRecords[oneFighter].accessory = 255;
        break;
    case 10:
        characterRecords[oneFighter].dexterity = characterRecords[oneFighter].dexterity / 2;
        break;
    case 15:
        characterRecords[oneFighter].hp -= GetHours(playSeconds) * 30;
        break;
    case 16:
        characterRecords[oneFighter].level -= 5;
        break;
    case 17:
        characterRecords[oneFighter].level -= 10;
        break;
    case 18:
        characterRecords[oneFighter].baseHp = characterRecords[oneFighter].baseHp / 2;
        break;
    case 19:
        characterRecords[oneFighter].baseMp = characterRecords[oneFighter].baseMp / 2;
        break;
    case 20:
        characterRecords[oneFighter].baseHp = characterRecords[oneFighter].baseHp / 2;
        characterRecords[oneFighter].baseMp = characterRecords[oneFighter].baseMp / 2;
        break;
    case 21:
        characterRecords[oneFighter].mp = 0;
        break;
    case 23:
        arenaHandicaps |= 0x10;
        break;
    case 12:
        arenaHandicaps |= 2;
        break;
    case 13:
        arenaHandicaps |= 4;
        break;
    case 14:
        arenaHandicaps |= 8;
    }
    if (characterRecords[oneFighter].level > 100 || !characterRecords[oneFighter].level) {
        characterRecords[oneFighter].level = 1;
    }
    if (characterRecords[oneFighter].hp > 0x270f || !characterRecords[oneFighter].hp) {
        characterRecords[oneFighter].hp = 1;
    }
    ComputeMemberStats(curPlace);
    UpdateCharacterStats(curPlace);
    for (i = 0; i < arenaFightsWon; i++) {
        handicap = arenaReels[i * 3 + abs((1 - arenaReelPositions[i] / 8) % 3)] >> 24;
        switch ((u32)handicap) {
        case 7:
            arenaHandicaps |= 0x20;
            break;
        case 8:
            memberStats[curPlace].defense = memberStats[curPlace].defense / 2;
            break;
        case 9:
            memberStats[curPlace].attack = memberStats[curPlace].attack / 2;
            break;
        case 11:
            memberStats[curPlace].weaponAccuracy = memberStats[curPlace].weaponAccuracy / 2;
        }
    }
    displayedHp[curPlace] = memberStats[curPlace].hp * 256;
    displayedMp[curPlace] = memberStats[curPlace].mp * 256;
    battleMenuCursors[curPlace].column = 0;
    battleMenuCursors[curPlace].row = 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the character who fights alone in the Battle Square.
 * HOW: Takes the last place of the party that is not empty. The result is not set when all are
 *      empty.
 * Entry: nothing.
 * Exit: the number of the character. */
/* @implements 0x006DAAD1 ff7 GetArenaFighter */
int GetArenaFighter(void)
{
    int fighter;
    int theI;

    for (theI = 0; theI < 3; theI++) {
        if (partyMembers[theI] != 255) {
            fighter = partyMembers[theI];
        }
    }
    return fighter;
}

/* WHAT IT DOES: Gives the party place of the one who fights alone in the Battle Square.
 * HOW: Takes the last place of the party that is not empty. The result is not set when all are
 *      empty.
 * Entry: nothing.
 * Exit: the place, 0 to 2. */
/* @implements 0x006DAB19 ff7 GetArenaFighterPlace */
int GetArenaFighterPlace(void)
{
    int found;
    int i;

    for (i = 0; i < 3; i++) {
        if (partyMembers[i] != 255) {
            found = i;
        }
    }
    return found;
}

/* WHAT IT DOES: Breaks the materia of one kind that a character wears, as a handicap of the
 *      Battle Square.
 * HOW: Goes through the eight places of the weapon and of the armour and empties those whose
 *      materia has the kind.
 * Entry: the character, the handicap 0 to 5.
 * Exit: nothing. */
/* @implements 0x006DAB59 ff7 BreakArenaMateria */
void BreakArenaMateria(int fighter, int handicap)
{
    int i;
    int textColour;

    for (i = 0; i < 8; i++) {
        if (*(int *)((char *)characterRecords + fighter * 132 + i * 4 + 64) != -1) {
            textColour = GetMateriaColour(*(int *)((char *)characterRecords + fighter * 132 + i * 4 + 64));
            if (DoesHandicapBreakMateria(handicap, textColour)) {
                *(int *)((char *)characterRecords + fighter * 132 + i * 4 + 64) = -1;
            }
        }
        if (*(int *)((char *)characterRecords + fighter * 132 + i * 4 + 96) != -1) {
            textColour = GetMateriaColour(*(int *)((char *)characterRecords + fighter * 132 + i * 4 + 96));
            if (DoesHandicapBreakMateria(handicap, textColour)) {
                *(int *)((char *)characterRecords + fighter * 132 + i * 4 + 96) = -1;
            }
        }
    }
}

/* WHAT IT DOES: Tells whether a handicap of the Battle Square breaks a kind of materia.
 * HOW: Compares the text colour of the materia, which stands for its kind: 0 magic, 1 summon, 2
 *      support, 3 independent, 4 command. Handicap 5 breaks all.
 * Entry: the handicap, the text colour of the materia.
 * Exit: 1 when it breaks. */
/* @implements 0x006DAC44 ff7 DoesHandicapBreakMateria */
int DoesHandicapBreakMateria(int handicap, int textColour)
{
    int breaks;

    breaks = 0;
    switch (handicap) {
    case 0:
        if (textColour == 4) {
            breaks = 1;
        }
        break;
    case 1:
        if (textColour == 10) {
            breaks = 1;
        }
        break;
    case 2:
        if (textColour == 5) {
            breaks = 1;
        }
        break;
    case 3:
        if (textColour == 9) {
            breaks = 1;
        }
        break;
    case 4:
        if (textColour == 8) {
            breaks = 1;
        }
        break;
    case 5:
        breaks = 1;
    }
    return breaks;
}

/* WHAT IT DOES: Gives the width of the first answer in the worry window, on the 640 by 480
 *      screen.
 * HOW: Measures the text.
 * Entry: nothing.
 * Exit: the width. */
/* @implements 0x006DACD8 ff7 GetWorryAnswerWidth */
int GetWorryAnswerWidth(void)
{
    return GetTextWidth(worryAnswerText);
}

/* WHAT IT DOES: Gives the width of the first answer in the worry window, on the 320 by 240
 *      screen.
 * HOW: Measures the text.
 * Entry: nothing.
 * Exit: the width. */
/* @implements 0x006DACEA ff7 GetWorryAnswerWidthLow */
int GetWorryAnswerWidthLow(void)
{
    return GetTextWidthLow(worryAnswerText);
}

/* WHAT IT DOES: Draws the window that asks whether the player is worried about the other
 *      members, on the 640 by 480 screen.
 * HOW: Draws the question and the two answers side by side, the second behind the width of the
 *      first.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006DACFC ff7 DrawWorryWindow */
void DrawWorryWindow(void)
{
    DrawMenuText(32, 364, "7ORRIED", 7, 0x3ecd4fdf);
    DrawMenuText(88, 404, worryAnswerText, 7, 0x3ecd4fdf);
    DrawMenuText(GetWorryAnswerWidth() + 152, 404, ".OT", 7, 0x3ecd4fdf);
}

/* WHAT IT DOES: Draws the window that asks whether the player is worried about the other
 *      members, on the 320 by 240 screen.
 * HOW: Draws the question and the two answers side by side, the second behind the width of the
 *      first.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006DAD5B ff7 DrawWorryWindowLow */
void DrawWorryWindowLow(void)
{
    DrawMenuTextLow(16, 182, "7ORRIED", 7, 0x3ecd4fdf);
    DrawMenuTextLow(44, 202, worryAnswerText, 7, 0x3ecd4fdf);
    DrawMenuTextLow(GetWorryAnswerWidthLow() + 76, 202, ".OT", 7, 0x3ecd4fdf);
}

/* WHAT IT DOES: Draws one picture of Cait Sith's reels, on the 640 by 480 screen.
 * HOW: A picture is 64 by 96. The pictures lie in two textures: one that starts at line 192 has
 *      its upper 64 lines in the first and the rest in the second, and is drawn in two pieces.
 * Entry: x, y, the place in the picture sheet, the palette.
 * Exit: nothing. */
/* @implements 0x006DADB8 ff7 DrawCaitSlotPicture */
void DrawCaitSlotPicture(int xArg, int yArg, int pictureU, int pictureV, int palette)
{
    ScreenVertex *lowerPartLowerRight;
    ScreenVertex *lowerPartUpperRight;
    ScreenVertex *bottomLeftLowerPartNow;
    ScreenVertex *theLowerPartUpperLeft;
    ScreenVertex *bottomRightUpperPartAt;
    ScreenVertex *upperPartCorner;
    ScreenVertex *upperPartLowerLeft;
    ScreenVertex *upperPartUpperLeft;
    ScreenVertex *wholeLowerRight;
    ScreenVertex *wholeUpperRight;
    ScreenVertex *wholeLowerLeft;
    ScreenVertex *topLeftWhole;
    float thisSizeV;
    float widthU;
    float textureV;
    float theTextureU;

    if (!IsMenuDrawing()) {
    } else if (pictureV < 192) {
        if (ReserveSpritePrimitives(1, caitSlotTextureA)) {
            theTextureU = (float)pictureU * 0.00390625f;
            textureV = (float)pictureV * 0.00390625f;
            widthU = 0.25f;
            thisSizeV = 0.375f;
            topLeftWhole = caitSlotTextureA->currentVertices;
            topLeftWhole->x = (float)xArg;
            topLeftWhole->y = (float)yArg;
            topLeftWhole->z = 0x3ecd4fdf;
            topLeftWhole->rhw = 0x3f800000;
            topLeftWhole->colour = -0x7f000001;
            topLeftWhole->specular = -0x1000000;
            topLeftWhole->u = *(int *)&theTextureU;
            topLeftWhole->v = *(int *)&textureV;
            wholeLowerLeft = caitSlotTextureA->currentVertices + 1;
            wholeLowerLeft->x = (float)xArg;
            wholeLowerLeft->y = (float)yArg + 96.0f;
            wholeLowerLeft->z = 0x3ecd4fdf;
            wholeLowerLeft->rhw = 0x3f800000;
            wholeLowerLeft->colour = -0x7f000001;
            wholeLowerLeft->specular = -0x1000000;
            wholeLowerLeft->u = *(int *)&theTextureU;
            *(float *)&wholeLowerLeft->v = textureV + thisSizeV;
            wholeUpperRight = caitSlotTextureA->currentVertices + 2;
            wholeUpperRight->x = (float)xArg + 64.0f;
            wholeUpperRight->y = (float)yArg;
            wholeUpperRight->z = 0x3ecd4fdf;
            wholeUpperRight->rhw = 0x3f800000;
            wholeUpperRight->colour = -0x7f000001;
            wholeUpperRight->specular = -0x1000000;
            *(float *)&wholeUpperRight->u = theTextureU + widthU;
            wholeUpperRight->v = *(int *)&textureV;
            wholeLowerRight = caitSlotTextureA->currentVertices + 3;
            wholeLowerRight->x = (float)xArg + 64.0f;
            wholeLowerRight->y = (float)yArg + 96.0f;
            wholeLowerRight->z = 0x3ecd4fdf;
            wholeLowerRight->rhw = 0x3f800000;
            wholeLowerRight->colour = -0x7f000001;
            wholeLowerRight->specular = -0x1000000;
            *(float *)&wholeLowerRight->u = theTextureU + widthU;
            *(float *)&wholeLowerRight->v = textureV + thisSizeV;
            *caitSlotTextureA->currentPalette = palette;
            caitSlotTextureA->lastPalette = palette;
        }
    } else {
        if (ReserveSpritePrimitives(1, caitSlotTextureA)) {
            theTextureU = (float)pictureU * 0.00390625f;
            textureV = (float)pictureV * 0.00390625f;
            widthU = 0.25f;
            thisSizeV = 0.25f;
            upperPartUpperLeft = caitSlotTextureA->currentVertices;
            upperPartUpperLeft->x = (float)xArg;
            upperPartUpperLeft->y = (float)yArg;
            upperPartUpperLeft->z = 0x3ecd4fdf;
            upperPartUpperLeft->rhw = 0x3f800000;
            upperPartUpperLeft->colour = -0x7f000001;
            upperPartUpperLeft->specular = -0x1000000;
            upperPartUpperLeft->u = *(int *)&theTextureU;
            upperPartUpperLeft->v = *(int *)&textureV;
            upperPartLowerLeft = caitSlotTextureA->currentVertices + 1;
            upperPartLowerLeft->x = (float)xArg;
            upperPartLowerLeft->y = (float)yArg + 64.0f;
            upperPartLowerLeft->z = 0x3ecd4fdf;
            upperPartLowerLeft->rhw = 0x3f800000;
            upperPartLowerLeft->colour = -0x7f000001;
            upperPartLowerLeft->specular = -0x1000000;
            upperPartLowerLeft->u = *(int *)&theTextureU;
            *(float *)&upperPartLowerLeft->v = textureV + thisSizeV;
            upperPartCorner = caitSlotTextureA->currentVertices + 2;
            upperPartCorner->x = (float)xArg + 64.0f;
            upperPartCorner->y = (float)yArg;
            upperPartCorner->z = 0x3ecd4fdf;
            upperPartCorner->rhw = 0x3f800000;
            upperPartCorner->colour = -0x7f000001;
            upperPartCorner->specular = -0x1000000;
            *(float *)&upperPartCorner->u = theTextureU + widthU;
            upperPartCorner->v = *(int *)&textureV;
            bottomRightUpperPartAt = caitSlotTextureA->currentVertices + 3;
            bottomRightUpperPartAt->x = (float)xArg + 64.0f;
            bottomRightUpperPartAt->y = (float)yArg + 64.0f;
            bottomRightUpperPartAt->z = 0x3ecd4fdf;
            bottomRightUpperPartAt->rhw = 0x3f800000;
            bottomRightUpperPartAt->colour = -0x7f000001;
            bottomRightUpperPartAt->specular = -0x1000000;
            *(float *)&bottomRightUpperPartAt->u = theTextureU + widthU;
            *(float *)&bottomRightUpperPartAt->v = textureV + thisSizeV;
            *caitSlotTextureA->currentPalette = palette;
            caitSlotTextureA->lastPalette = palette;
        }
        if (ReserveSpritePrimitives(1, caitSlotTextureB)) {
            textureV = 0.0f;
            thisSizeV = 1.0f;
            theLowerPartUpperLeft = caitSlotTextureB->currentVertices;
            theLowerPartUpperLeft->x = (float)xArg;
            theLowerPartUpperLeft->y = (float)yArg + 64.0f;
            theLowerPartUpperLeft->z = 0x3ecd4fdf;
            theLowerPartUpperLeft->rhw = 0x3f800000;
            theLowerPartUpperLeft->colour = -0x7f000001;
            theLowerPartUpperLeft->specular = -0x1000000;
            theLowerPartUpperLeft->u = *(int *)&theTextureU;
            theLowerPartUpperLeft->v = *(int *)&textureV;
            bottomLeftLowerPartNow = caitSlotTextureB->currentVertices + 1;
            bottomLeftLowerPartNow->x = (float)xArg;
            bottomLeftLowerPartNow->y = (float)yArg + 64.0f + 32.0f;
            bottomLeftLowerPartNow->z = 0x3ecd4fdf;
            bottomLeftLowerPartNow->rhw = 0x3f800000;
            bottomLeftLowerPartNow->colour = -0x7f000001;
            bottomLeftLowerPartNow->specular = -0x1000000;
            bottomLeftLowerPartNow->u = *(int *)&theTextureU;
            *(float *)&bottomLeftLowerPartNow->v = textureV + thisSizeV;
            lowerPartUpperRight = caitSlotTextureB->currentVertices + 2;
            lowerPartUpperRight->x = (float)xArg + 64.0f;
            lowerPartUpperRight->y = (float)yArg + 64.0f;
            lowerPartUpperRight->z = 0x3ecd4fdf;
            lowerPartUpperRight->rhw = 0x3f800000;
            lowerPartUpperRight->colour = -0x7f000001;
            lowerPartUpperRight->specular = -0x1000000;
            *(float *)&lowerPartUpperRight->u = theTextureU + widthU;
            lowerPartUpperRight->v = *(int *)&textureV;
            lowerPartLowerRight = caitSlotTextureB->currentVertices + 3;
            lowerPartLowerRight->x = (float)xArg + 64.0f;
            lowerPartLowerRight->y = (float)yArg + 64.0f + 32.0f;
            lowerPartLowerRight->z = 0x3ecd4fdf;
            lowerPartLowerRight->rhw = 0x3f800000;
            lowerPartLowerRight->colour = -0x7f000001;
            lowerPartLowerRight->specular = -0x1000000;
            *(float *)&lowerPartLowerRight->u = theTextureU + widthU;
            *(float *)&lowerPartLowerRight->v = textureV + thisSizeV;
            *caitSlotTextureB->currentPalette = palette;
            caitSlotTextureB->lastPalette = palette;
        }
    }
}

/* WHAT IT DOES: Draws one handicap picture of the Battle Square's reels, on the 640 by 480
 *      screen.
 * HOW: A picture is 64 by 64. The sheet is cut in three textures: the first 256 by 256 dots, a
 *      strip on the right and a strip below.
 * Entry: x, y, the place in the picture sheet, the palette.
 * Exit: nothing. */
/* @implements 0x006DB381 ff7 DrawArenaReelPicture */
void DrawArenaReelPicture(int xArg, int yArg, int pictureU, int pictureV, int palette)
{
    ScreenVertex *lowerLowerRight;
    ScreenVertex *lowerUpperRight;
    ScreenVertex *bottomLeftLower;
    ScreenVertex *lowerCorner;
    ScreenVertex *theRightLowerRight;
    ScreenVertex *thisRightUpperRight;
    ScreenVertex *rightLowerLeft;
    ScreenVertex *thisUpperLeftRight;
    ScreenVertex *myBottomRightMain;
    ScreenVertex *mainUpperRightKept;
    ScreenVertex *mainLowerLeftNow;
    ScreenVertex *mainCorner;
    float theSizeV;
    float widthU;
    float textureV;
    float theTextureU;

    if (!IsMenuDrawing()) {
    } else if (pictureU < 256 && pictureV < 256) {
        if (ReserveSpritePrimitives(1, arenaReelTextureA)) {
            theTextureU = (float)pictureU * 0.00390625f;
            textureV = (float)pictureV * 0.00390625f;
            theSizeV = 0.25f;
            widthU = theSizeV;
            mainCorner = arenaReelTextureA->currentVertices;
            mainCorner->x = (float)xArg;
            mainCorner->y = (float)yArg;
            mainCorner->z = 0x3ecd4fdf;
            mainCorner->rhw = 0x3f800000;
            mainCorner->colour = -0x7f000001;
            mainCorner->specular = -0x1000000;
            mainCorner->u = *(int *)&theTextureU;
            mainCorner->v = *(int *)&textureV;
            mainLowerLeftNow = arenaReelTextureA->currentVertices + 1;
            mainLowerLeftNow->x = (float)xArg;
            mainLowerLeftNow->y = (float)yArg + 64.0f;
            mainLowerLeftNow->z = 0x3ecd4fdf;
            mainLowerLeftNow->rhw = 0x3f800000;
            mainLowerLeftNow->colour = -0x7f000001;
            mainLowerLeftNow->specular = -0x1000000;
            mainLowerLeftNow->u = *(int *)&theTextureU;
            *(float *)&mainLowerLeftNow->v = textureV + theSizeV;
            mainUpperRightKept = arenaReelTextureA->currentVertices + 2;
            mainUpperRightKept->x = (float)xArg + 64.0f;
            mainUpperRightKept->y = (float)yArg;
            mainUpperRightKept->z = 0x3ecd4fdf;
            mainUpperRightKept->rhw = 0x3f800000;
            mainUpperRightKept->colour = -0x7f000001;
            mainUpperRightKept->specular = -0x1000000;
            *(float *)&mainUpperRightKept->u = theTextureU + widthU;
            mainUpperRightKept->v = *(int *)&textureV;
            myBottomRightMain = arenaReelTextureA->currentVertices + 3;
            myBottomRightMain->x = (float)xArg + 64.0f;
            myBottomRightMain->y = (float)yArg + 64.0f;
            myBottomRightMain->z = 0x3ecd4fdf;
            myBottomRightMain->rhw = 0x3f800000;
            myBottomRightMain->colour = -0x7f000001;
            myBottomRightMain->specular = -0x1000000;
            *(float *)&myBottomRightMain->u = theTextureU + widthU;
            *(float *)&myBottomRightMain->v = textureV + theSizeV;
            *arenaReelTextureA->currentPalette = palette;
            arenaReelTextureA->lastPalette = palette;
        }
    } else if (pictureU > 255 && pictureV < 256) {
        if (ReserveSpritePrimitives(1, arenaReelTextureB)) {
            pictureU -= 256;
            textureV = (float)pictureV * 0.00390625f;
            widthU = 1.0f;
            theSizeV = 0.25f;
            theTextureU = (float)pictureU * 0.015625f;
            thisUpperLeftRight = arenaReelTextureB->currentVertices;
            thisUpperLeftRight->x = (float)xArg;
            thisUpperLeftRight->y = (float)yArg;
            thisUpperLeftRight->z = 0x3ecd4fdf;
            thisUpperLeftRight->rhw = 0x3f800000;
            thisUpperLeftRight->colour = -0x7f000001;
            thisUpperLeftRight->specular = -0x1000000;
            thisUpperLeftRight->u = *(int *)&theTextureU;
            thisUpperLeftRight->v = *(int *)&textureV;
            rightLowerLeft = arenaReelTextureB->currentVertices + 1;
            rightLowerLeft->x = (float)xArg;
            rightLowerLeft->y = (float)yArg + 64.0f;
            rightLowerLeft->z = 0x3ecd4fdf;
            rightLowerLeft->rhw = 0x3f800000;
            rightLowerLeft->colour = -0x7f000001;
            rightLowerLeft->specular = -0x1000000;
            rightLowerLeft->u = *(int *)&theTextureU;
            *(float *)&rightLowerLeft->v = textureV + theSizeV;
            thisRightUpperRight = arenaReelTextureB->currentVertices + 2;
            thisRightUpperRight->x = (float)xArg + 64.0f;
            thisRightUpperRight->y = (float)yArg;
            thisRightUpperRight->z = 0x3ecd4fdf;
            thisRightUpperRight->rhw = 0x3f800000;
            thisRightUpperRight->colour = -0x7f000001;
            thisRightUpperRight->specular = -0x1000000;
            *(float *)&thisRightUpperRight->u = theTextureU + widthU;
            thisRightUpperRight->v = *(int *)&textureV;
            theRightLowerRight = arenaReelTextureB->currentVertices + 3;
            theRightLowerRight->x = (float)xArg + 64.0f;
            theRightLowerRight->y = (float)yArg + 64.0f;
            theRightLowerRight->z = 0x3ecd4fdf;
            theRightLowerRight->rhw = 0x3f800000;
            theRightLowerRight->colour = -0x7f000001;
            theRightLowerRight->specular = -0x1000000;
            *(float *)&theRightLowerRight->u = theTextureU + widthU;
            *(float *)&theRightLowerRight->v = textureV + theSizeV;
            *arenaReelTextureB->currentPalette = palette;
            arenaReelTextureB->lastPalette = palette;
        }
    } else {
        if (ReserveSpritePrimitives(1, arenaReelTextureC)) {
            pictureV -= 256;
            theTextureU = (float)pictureU * 0.00390625f;
            widthU = 0.25f;
            theSizeV = 1.0f;
            textureV = (float)pictureV * 0.015625f;
            lowerCorner = arenaReelTextureC->currentVertices;
            lowerCorner->x = (float)xArg;
            lowerCorner->y = (float)yArg;
            lowerCorner->z = 0x3ecd4fdf;
            lowerCorner->rhw = 0x3f800000;
            lowerCorner->colour = -0x7f000001;
            lowerCorner->specular = -0x1000000;
            lowerCorner->u = *(int *)&theTextureU;
            lowerCorner->v = *(int *)&textureV;
            bottomLeftLower = arenaReelTextureC->currentVertices + 1;
            bottomLeftLower->x = (float)xArg;
            bottomLeftLower->y = (float)yArg + 64.0f;
            bottomLeftLower->z = 0x3ecd4fdf;
            bottomLeftLower->rhw = 0x3f800000;
            bottomLeftLower->colour = -0x7f000001;
            bottomLeftLower->specular = -0x1000000;
            bottomLeftLower->u = *(int *)&theTextureU;
            *(float *)&bottomLeftLower->v = textureV + theSizeV;
            lowerUpperRight = arenaReelTextureC->currentVertices + 2;
            lowerUpperRight->x = (float)xArg + 64.0f;
            lowerUpperRight->y = (float)yArg;
            lowerUpperRight->z = 0x3ecd4fdf;
            lowerUpperRight->rhw = 0x3f800000;
            lowerUpperRight->colour = -0x7f000001;
            lowerUpperRight->specular = -0x1000000;
            *(float *)&lowerUpperRight->u = theTextureU + widthU;
            lowerUpperRight->v = *(int *)&textureV;
            lowerLowerRight = arenaReelTextureC->currentVertices + 3;
            lowerLowerRight->x = (float)xArg + 64.0f;
            lowerLowerRight->y = (float)yArg + 64.0f;
            lowerLowerRight->z = 0x3ecd4fdf;
            lowerLowerRight->rhw = 0x3f800000;
            lowerLowerRight->colour = -0x7f000001;
            lowerLowerRight->specular = -0x1000000;
            *(float *)&lowerLowerRight->u = theTextureU + widthU;
            *(float *)&lowerLowerRight->v = textureV + theSizeV;
            *arenaReelTextureC->currentPalette = palette;
            arenaReelTextureC->lastPalette = palette;
        }
    }
}

/* WHAT IT DOES: Clears the shown HP and MP, the reels of all kinds and the handicaps of the
 *      Battle Square.
 * HOW: Sets everything to 0; the pulse of the time gauge gets its step of 4.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006DB98E ff7 ClearBattleReels */
void ClearBattleReels(void)
{
    int i;

    chosenMagicUses = 0;
    chosenMagicRepeat = 0;
    for (i = 0; i < 10; i++) {
        hpGaugeLower[i] = 0;
        mpGaugeLower[i] = 0;
        hpGaugeUpper[i] = 0;
        mpGaugeUpper[i] = 0;
        displayedHp[i] = 0;
        displayedMp[i] = 0;
        clearedMemberValuesA[i] = 0;
        clearedMemberValuesB[i] = 0;
        hpGaugeChange[i] = 0;
        mpGaugeChange[i] = 0;
        reelPositions[i] = 0;
        reelsStopped[i] = 0;
        tifaReelLimits[i] = 0;
        arenaReelPositions[i] = 0;
        arenaReelsStopped[i] = 0;
    }
    timePulse = 0;
    timePulseStep = 4;
    shownHpReady = 0;
    reelButtonDelay = 0;
    stoppedReelCount = 0;
    reelSpeedShift = 0;
    caitTripleAllowed = 0;
    caitMiddlePicture4 = 0;
    caitMiddlePicture3 = caitMiddlePicture4;
    caitMiddlePicture2 = caitMiddlePicture3;
    caitMiddlePictures[0] = caitMiddlePicture2;
    thirdReelSlips = 0;
    secondReelSlips = thirdReelSlips;
    tifaReelCount = 0;
    arenaHandicaps = 0;
    shownStatusNumber3 = 0;
    shownStatusNumber2 = shownStatusNumber3;
    shownStatusNumbers[0] = shownStatusNumber2;
    arenaReelCleared = 0;
    arenaReelData = 0;
}
