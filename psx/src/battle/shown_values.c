/* The party's HP and MP as the battle menu shows them, their gauges, and the small pictures of the items. */
#include "command_windows.h"

#define FIRST_WEAPON 128
#define FIRST_ARMOR 256
#define FIRST_ACCESSORY 288
#define WHOLE 0xFFFF
#define MOST_PULSE 176
#define STEPS_TO_FULL 240               /* a shown value needs so many steps from 0 to the most */

/* How a gauge moves. */
#define RESTS 0
#define RISES 1
#define FALLS 2

/*
 * @routine battle 800E1938 DrawBattleItemIconLow
 * WHAT IT DOES: Draws the small picture for the kind of an item.
 * HOW: Below 128 it is an item to use. Weapons get one of nine pictures by the character they are made for; then
 *      come armour and accessories. The pictures stand two to a row in the window pictures.
 * Entry: the place on the screen, the item, a value that is not used. Exit: nothing.
 */
void DrawBattleItemIconLow(s32 x, s32 y, s32 item, s32 unused)
{
    u32 icon;
    s32 u;
    s32 v;

    if (item < FIRST_WEAPON) {
        icon = 0;
    } else if (item < FIRST_ARMOR) {
        item -= FIRST_WEAPON;
        if (item < 16) {
            icon = 1;
        } else if (item < 32) {
            icon = 3;
        } else if (item < 48) {
            icon = 2;
        } else if (item < 62) {
            icon = 5;
        } else if (item < 73) {
            icon = 4;
        } else if (item < 87) {
            icon = 9;
        } else if (item < 101) {
            icon = 6;
        } else if (item < 114) {
            icon = 7;
        } else {
            icon = 8;
        }
    } else if (item < FIRST_ACCESSORY) {
        icon = 10;
    } else {
        icon = 11;
    }
    u = (icon & 1) * 16 + 96;
    v = icon / 2 * 16 + 112;
    DrawMenuSpriteLow(x, y, u, v, 16, 16, 1, 0);
}

/*
 * @routine battle 800E1A2C GetCloudHpRatio
 * WHAT IT DOES: Gives Cloud's hit points as a part of 65535.
 * HOW: Looks for character 0 in the three places of the party. When he is not there nothing is returned on
 *      purpose; the last comparison leaves a 0.
 * Entry: nothing. Exit: the part.
 */
s32 GetCloudHpRatio(void)
{
    s32 member;

    for (member = 0; member < PARTY; member++) {
        if (!party_members[member]) {
            return memberBattleRecords[member].hp * WHOLE / memberBattleRecords[member].maxHp;
        }
    }
}

/*
 * @routine battle 800E1AC0 DrawMemberGaugesLow
 * WHAT IT DOES: Draws the thin gauges under the HP and MP numbers of one party member.
 * HOW: Fills one record of a gauge twice: green to blue for HP, blue to green for MP.
 * Entry: the place in the party. Exit: nothing.
 */
void DrawMemberGaugesLow(s16 member)
{
    Gauge gauge;
    Member *values;

    gauge.x = 144;
    gauge.y = member * 16 + 16;
    gauge.w = 60;
    gauge.h = 1;
    gauge.lower = hpGaugeLower[member] >> 8;
    gauge.upper = hpGaugeUpper[member] >> 8;
    values = &memberBattleRecords[member];
    gauge.most = values->maxHp;
    gauge.change = hpGaugeChange[member];
    gauge.r = 0;
    gauge.g = 128;
    gauge.b = 255;
    DrawGaugeLow(&gauge);
    gauge.x = 207;
    gauge.y = member * 16 + 16;
    gauge.w = 30;
    gauge.h = 1;
    gauge.lower = mpGaugeLower[member] >> 8;
    gauge.upper = mpGaugeUpper[member] >> 8;
    gauge.most = values->maxMp;
    gauge.change = mpGaugeChange[member];
    gauge.r = 0;
    gauge.g = 255;
    gauge.b = 128;
    DrawGaugeLow(&gauge);
}

/*
 * @routine battle 800E1C40 StepShownHpAndMp
 * WHAT IT DOES: Moves the shown HP and MP of the party towards the real ones, and the pulse of a full time gauge.
 * HOW: Values are kept times 256. The first call takes them as they are. After that a shown value moves by a 240th
 *      of the most the member can have. Keeps for each gauge its lower and upper end and whether it rises, falls
 *      or rests. The pulse goes up and down between 0 and 176. The test for an empty place looks at the first
 *      three records of the saved game, not at the party.
 * Entry: nothing. Exit: nothing.
 */
void StepShownHpAndMp(void)
{
    s16 i;
    s32 target;
    Member *members;

    members = memberBattleRecords;
    if (!shownHpReady) {
        for (i = 0; i < PARTY; i++) {
            displayedHp[i] = members[i].hp * 256;
            displayedMp[i] = members[i].mp * 256;
        }
        shownHpReady = 1;
    }
    timePulse += timePulseStep;
    if (timePulse > MOST_PULSE) {
        timePulseStep = -timePulseStep;
    }
    if (timePulse < 0) {
        timePulse = 0;
        timePulseStep = -timePulseStep;
    }
    for (i = 0; i < PARTY; i++) {
        if (character_records[i].character == NOBODY) {
            continue;
        }
        target = members[i].hp * 256;
        if (displayedHp[i] > target) {
            displayedHp[i] -= members[i].maxHp * 256 / STEPS_TO_FULL;
            if (displayedHp[i] < target) {
                displayedHp[i] = members[i].hp * 256;
            }
            hpGaugeLower[i] = target;
            hpGaugeUpper[i] = displayedHp[i];
            hpGaugeChange[i] = FALLS;
        } else if (displayedHp[i] < target) {
            displayedHp[i] += members[i].maxHp * 256 / STEPS_TO_FULL;
            if (displayedHp[i] > target) {
                displayedHp[i] = members[i].hp * 256;
            }
            hpGaugeLower[i] = displayedHp[i];
            hpGaugeUpper[i] = target;
            hpGaugeChange[i] = RISES;
        } else {
            hpGaugeLower[i] = target;
            hpGaugeUpper[i] = target;
            hpGaugeChange[i] = RESTS;
        }
        target = members[i].mp * 256;
        if (displayedMp[i] > target) {
            displayedMp[i] -= members[i].maxMp * 256 / STEPS_TO_FULL;
            if (displayedMp[i] < target) {
                displayedMp[i] = members[i].mp * 256;
            }
            mpGaugeLower[i] = target;
            mpGaugeUpper[i] = displayedMp[i];
            mpGaugeChange[i] = FALLS;
        } else if (displayedMp[i] < target) {
            displayedMp[i] += members[i].maxMp * 256 / STEPS_TO_FULL;
            if (displayedMp[i] > target) {
                displayedMp[i] = members[i].mp * 256;
            }
            mpGaugeLower[i] = displayedMp[i];
            mpGaugeUpper[i] = target;
            mpGaugeChange[i] = RISES;
        } else {
            mpGaugeUpper[i] = target;
            mpGaugeLower[i] = target;
            mpGaugeChange[i] = RESTS;
        }
    }
}

/*
 * @routine battle 800E2054 DrawStatusName
 * WHAT IT DOES: Draws the name of a status in the place of the most HP. Nothing is known to call it but the window of
 *      the party in the Japanese release.
 * HOW: The names are rows of ten signs, in the Japanese release of twelve.
 * Entry: the height on the screen, the status. Exit: nothing.
 */
void DrawStatusName(s32 y, s32 status)
{
    DrawMenuSignsLow(176, y, battleStatusNames[status], 3);
}
