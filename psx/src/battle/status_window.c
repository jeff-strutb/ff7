/* The window of the battle menu that is always there: the party's names, barriers, HP, MP and gauges. */
#include "command_windows.h"

#define LUCKY_SEVENS_HP 7777               /* the HP that make the name's letters change their colours */
#define FULL_GAUGE 0xFFFF
#define SHOWN_STATUSES ~0x633803        /* those that have a name here */
#define STATUS_NAMES 27
#ifdef JAPAN
#define NAME_LENGTH 6
#else
#define NAME_LENGTH 13
#endif

#define NAME_OF(member) character_records[characterRecordNumbers[party_members[member]]].name

/* The width of the command window hides the numbers under it. */
#define COMMANDS_HIDE_NOTHING() (GetBattleWindowState(WINDOW_COMMANDS) != WINDOW_RUNS || heldButtons & BUTTON_SQUARE)

/*
 * @routine battle 800E2098 DrawBattleStatusWindowLow
 * WHAT IT DOES: Draws the window with name, barriers, HP, MP, limit and time gauge of the party.
 * HOW: The titles always, the members only while none of the lists is open that lie over them, or while square
 *      is held. The name blinks for the member that has the turn, and its letters run through the colours at 7777 HP.
 *      What is left of the two barriers, HP and the most HP are left out when the command window lies over them.
 *      In the Japanese release a member's statuses are named in the place of the most HP, one after the other.
 * Entry: nothing. Exit: nothing.
 */
void DrawBattleStatusWindowLow(void)
{
    s32 x;
    s32 r;
    s32 g;
    s32 b;
    s16 alive;
    s16 letter;
    s16 i;
    RECT area;
    Member *members;

    members = memberBattleRecords;
    if (battleTimeStopped) {
        DrawMenuSpriteLow(279, 3, 96, 8, 24, 5, 1, 0);
    } else {
        DrawMenuSpriteLow(279, 3, 112, 0, 24, 5, 1, 0);
    }
    DrawMenuSpriteLow(14, 3, 128, 16, 26, 5, 1, 0);
    DrawMenuSpriteLow(144, 3, 80, 0, 16, 5, 1, 0);
    DrawMenuSpriteLow(210, 3, 96, 0, 16, 5, 1, 0);
    DrawMenuSpriteLow(240, 3, 56, 0, 24, 5, 1, 0);
    DrawMenuSpriteLow(93, 3, 56, 8, 38, 5, 1, 0);
    if ((GetBattleWindowState(WINDOW_ITEMS) != WINDOW_RUNS && GetBattleWindowState(WINDOW_MAGIC) != WINDOW_RUNS
         && GetBattleWindowState(WINDOW_ENEMY_SKILLS) != WINDOW_RUNS && GetBattleWindowState(WINDOW_SUMMONS) != WINDOW_RUNS
         && GetBattleWindowState(WINDOW_TIFA_REELS) != WINDOW_RUNS && GetBattleWindowState(WINDOW_CAIT_SLOTS) != WINDOW_RUNS)
        || heldButtons & BUTTON_SQUARE) {
        DrawModeAdd(0, 1, PAGE(2, 960), NULL);
        for (i = 0; i < PARTY; i++) {
            if (party_members[i] == NOBODY) {
                continue;
            }
            memberStatusShown[i] &= SHOWN_STATUSES;
            if ((!(battleMenuFrame & 0xF) || !(memberStatusShown[i] & 1 << shownStatusNumbers[i])) && memberStatusShown[i]) {
                do {
                    shownStatusNumbers[i]++;
                    shownStatusNumbers[i] %= STATUS_NAMES;
                } while (!(memberStatusShown[i] & 1 << shownStatusNumbers[i]));
            }
            alive = !(battleSetup.shownActors[i].shownStatuses & DEAD);
            DrawMemberGaugesLow(i);
            DrawModeAdd(0, 1, PAGE(2, 960), NULL);
            MarkMenuPart(8);
            if (memberBattleRecords[i].hp == LUCKY_SEVENS_HP) {
                x = 14;
                for (letter = 0; letter < NAME_LENGTH; letter++) {
                    if (NAME_OF(i)[letter] == TEXT_END) {
                        break;
                    }
                    x = DrawMenuLetterLow(x, i * 16 + 8, (battleMenuFrame >> 3) - letter & 7, NAME_OF(i)[letter]);
                }
                SET_RECT(area, 0, 0, 255, 255);
                SetDrawMode(next_packet.mode, 0, 1, PAGE(1, 896), &area);
                AddPrim(menu_draw_list, next_packet.mode++);
            } else if (GetBattleWindowState(WINDOW_COMMANDS) == WINDOW_RUNS && commandMember == i
                       && GetBattleWindowState(WINDOW_LIMITS) != WINDOW_RUNS) {
                DrawMenuTextLow(14, i * 16 + 8, NAME_OF(i), battleMenuFrame >> 3 & 1 ? COLOUR_GREY : COLOUR_WHITE);
            } else {
                DrawMenuTextLow(14, i * 16 + 8, NAME_OF(i), alive ? COLOUR_WHITE : COLOUR_RED);
            }
            if (members[i].turnGauge == FULL_GAUGE) {
                if (GetBattleWindowState(WINDOW_COMMANDS) == WINDOW_RUNS && commandMember == i) {
                    DrawShadedBarLow(280, i * 16 + 10, members[i].turnGauge / 0x800, 6, timePulse, timePulse / 2, 0);
                } else {
                    DrawShadedBarLow(280, i * 16 + 10, members[i].turnGauge / 0x800, 6, 128, 128, 32);
                }
            } else {
                DrawShadedBarLow(280, i * 16 + 10, members[i].turnGauge / 0x800, 6, 16, 128, 64);
            }
            DrawMenuSpriteLow(277, i * 16 + 9, 16, 0, 40, 10, 1, 0);
            if (battleSetup.readyMembers & 1 << i) {
                r = limitBarColours[battleMenuFrame >> 1 & 7][0];
                g = limitBarColours[battleMenuFrame >> 1 & 7][1];
                b = limitBarColours[battleMenuFrame >> 1 & 7][2];
            } else if (memberStatusShown[i] & SAD) {
                r = limitBarColours[0][0];
                g = limitBarColours[0][1];
                b = limitBarColours[0][2];
            } else if (memberStatusShown[i] & FURIOUS) {
                r = limitBarColours[2][0];
                g = limitBarColours[2][1];
                b = limitBarColours[2][2];
            } else {
                r = 128;
                g = 32;
                b = 80;
            }
            DrawShadedBarLow(241, i * 16 + 10, members[i].limitGauge / 0x800, 6, r, g, b);
            DrawMenuSpriteLow(238, i * 16 + 9, 16, 0, 40, 10, 1, 0);
            if (COMMANDS_HIDE_NOTHING()) {
                DrawShadedBarLow(98, i * 16 + 9, members[i].deathTime >> 3, 4, 128, 0, 0);
                DrawShadedBarLow(98, i * 16 + 14, members[i].stoneTime >> 3, 4, 128, 64, 0);
                DrawMenuSpriteLow(95, i * 16 + 8, 160, 16, 38, 12, 1, 0);
            }
            if (members[commandMember].commandColumns < 2 || COMMANDS_HIDE_NOTHING()) {
                if (alive) {
                    DrawNumberLow(144, i * 16 + 8, displayedHp[i] >> 8, 4,
                                  displayedHp[i] >> 8 > members[i].maxHp / 4 ? COLOUR_WHITE : COLOUR_YELLOW);
                } else {
                    DrawNumberLow(144, i * 16 + 8, displayedHp[i] >> 8, 4, COLOUR_RED);
                }
                DrawMenuSpriteLow(172, i * 16 + 8, 216, 0, 4, 8, 1, 0);
            }
            if (members[commandMember].commandColumns < 3 || COMMANDS_HIDE_NOTHING()) {
#ifdef JAPAN
                if (!memberStatusShown[i]) {
                    DrawNumberLow(176, i * 16 + 8, members[i].maxHp, 4, alive ? COLOUR_WHITE : COLOUR_RED);
                } else {
                    DrawStatusName(i * 16 + 8, shownStatusNumbers[i]);
                }
#else
                DrawNumberLow(176, i * 16 + 8, members[i].maxHp, 4, alive ? COLOUR_WHITE : COLOUR_RED);
#endif
            }
            if (alive) {
                DrawNumberLow(208, i * 16 + 8, displayedMp[i] >> 8, 4,
                              displayedMp[i] >> 8 > members[i].maxMp / 4 ? COLOUR_WHITE : COLOUR_YELLOW);
            } else {
                DrawNumberLow(208, i * 16 + 8, displayedMp[i] >> 8, 4, COLOUR_RED);
            }
            DrawModeAdd(0, 1, PAGE(1, 960), NULL);
        }
    }
}
