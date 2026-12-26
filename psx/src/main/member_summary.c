/* @build old late G8 */
/* The few lines that the menus show of a character: name, level, HP and MP. */
#include "menu_records.h"

extern u8 fury_text[];
extern u8 sadness_text[];
extern u8 hp_signs[];
extern u8 mp_signs[];
extern u8 level_signs[];

/* The places kept for the level. In the Japanese release the words for sadness and fury stand to the right of it. */
#ifdef JAPAN
#define LEVEL_DIGITS 4
#else
#define LEVEL_DIGITS 2
#endif

#define SET_GAUGE(gauge, left, top, now, all, red, green, blue) \
    (gauge).x = (left); \
    (gauge).y = (top); \
    (gauge).w = 60; \
    (gauge).h = 1; \
    (gauge).value = (now); \
    (gauge).shown = (now); \
    (gauge).most = (all); \
    (gauge).unk0C = 0; \
    (gauge).r = (red); \
    (gauge).g = (green); \
    (gauge).b = (blue)

/*
 * @routine main 800206E4 DrawCharacterSummaryLow
 * WHAT IT DOES: Draws name, level, HP and MP of any character, also one who is not in the party.
 * HOW: Two gauges, then texts and numbers. All is red without HP; HP or MP of a quarter or less are yellow.
 * Sadness and fury are written under the name; in the Japanese release they stand beside the level, in small
 * signs, and are drawn last.
 * Entry: the place, the character's record. Exit: nothing.
 */
void DrawCharacterSummaryLow(s32 x, s32 y, s32 character)
{
    RECT part;
    Gauge gauge;
    s32 isDead;
    s32 hpColour;
    s32 mpColour;

    SET_GAUGE(gauge, x + 18, y + 31, character_records[character].hp, character_records[character].maxHp, 0, 128, 255);
    DrawGaugeLow(&gauge);
    SET_GAUGE(gauge, x + 18, y + 41, character_records[character].mp, character_records[character].maxMp, 0, 255, 128);
    DrawGaugeLow(&gauge);
    isDead = !character_records[character].hp;
    hpColour = character_records[character].maxHp / 4 < character_records[character].hp ? COLOUR_WHITE : COLOUR_YELLOW;
    mpColour = character_records[character].maxMp / 4 < character_records[character].mp ? COLOUR_WHITE : COLOUR_YELLOW;
#ifndef JAPAN
    if (character_records[character].statusFlags & SADNESS) {
        DrawMenuTextLow(x + 36, y + 11, sadness_text, COLOUR_PINK);
    }
    if (character_records[character].statusFlags & FURY) {
        DrawMenuTextLow(x + 36, y + 11, fury_text, COLOUR_PINK);
    }
#endif
    DrawMenuTextLow(x, y, character_records[character].name, isDead ? COLOUR_RED : COLOUR_WHITE);
    DrawMenuSignsLow(x, y + 13, level_signs, 5);
    DrawNumberLow(x + 18, y + 13, character_records[character].level, LEVEL_DIGITS, isDead ? COLOUR_RED : COLOUR_WHITE);
    DrawMenuSignsLow(x, y + 24, hp_signs, 5);
    DrawNumberLow(x + 18, y + 23, character_records[character].hp, 4, isDead ? COLOUR_RED : hpColour);
    DrawNumberLow(x + 50, y + 23, character_records[character].maxHp, 4, isDead ? COLOUR_RED : COLOUR_WHITE);
    DrawMenuSignsLow(x, y + 34, mp_signs, 5);
    DrawNumberLow(x + 18, y + 33, character_records[character].mp, 4, isDead ? COLOUR_RED : mpColour);
    DrawNumberLow(x + 50, y + 33, character_records[character].maxMp, 4, isDead ? COLOUR_RED : COLOUR_WHITE);
    DrawMenuSpriteLow(x + 46, y + 33, 216, 0, 4, 8, 1, 0);
    DrawMenuSpriteLow(x + 46, y + 23, 216, 0, 4, 8, 1, 0);
#ifdef JAPAN
    if (character_records[character].statusFlags & SADNESS) {
        DrawMenuSignsLow(x + 50, y + 13, sadness_text, COLOUR_PINK);
    }
    if (character_records[character].statusFlags & FURY) {
        DrawMenuSignsLow(x + 50, y + 13, fury_text, COLOUR_PINK);
    }
#endif
    USE_PAGE(part, 256, 256, FONT_PAGE(3));
}

/*
 * @routine main 80020B68 DrawMemberSummaryLow
 * WHAT IT DOES: Draws name, level, HP and MP of a member of the party.
 * HOW: As DrawCharacterSummaryLow, but the points come from the member's record for battle.
 * Entry: the place, the member. Exit: nothing.
 */
void DrawMemberSummaryLow(s32 x, s32 y, s32 member)
{
    s32 character;
    RECT part;
    Gauge gauge;
    s32 isDead;
    s32 hpColour;
    s32 mpColour;

    character = characterRecordNumbers[party_members[member]];
    SET_GAUGE(gauge, x + 18, y + 31, memberBattleRecords[member].hp, memberBattleRecords[member].maxHp, 0, 128, 255);
    DrawGaugeLow(&gauge);
    SET_GAUGE(gauge, x + 18, y + 41, memberBattleRecords[member].mp, memberBattleRecords[member].maxMp, 0, 255, 128);
    DrawGaugeLow(&gauge);
    isDead = !memberBattleRecords[member].hp;
    hpColour = memberBattleRecords[member].maxHp / 4 < memberBattleRecords[member].hp ? COLOUR_WHITE : COLOUR_YELLOW;
    mpColour = memberBattleRecords[member].maxMp / 4 < memberBattleRecords[member].mp ? COLOUR_WHITE : COLOUR_YELLOW;
#ifndef JAPAN
    if (character_records[character].statusFlags & SADNESS) {
        DrawMenuTextLow(x + 36, y + 11, sadness_text, COLOUR_PINK);
    }
    if (character_records[character].statusFlags & FURY) {
        DrawMenuTextLow(x + 36, y + 11, fury_text, COLOUR_PINK);
    }
#endif
    DrawMenuTextLow(x, y, character_records[character].name, isDead ? COLOUR_RED : COLOUR_WHITE);
    DrawMenuSignsLow(x, y + 13, level_signs, 5);
    DrawNumberLow(x + 18, y + 13, character_records[character].level, LEVEL_DIGITS, isDead ? COLOUR_RED : COLOUR_WHITE);
    DrawMenuSignsLow(x, y + 24, hp_signs, 5);
    DrawNumberLow(x + 18, y + 23, memberBattleRecords[member].hp, 4, isDead ? COLOUR_RED : hpColour);
    DrawNumberLow(x + 50, y + 23, memberBattleRecords[member].maxHp, 4, isDead ? COLOUR_RED : COLOUR_WHITE);
    DrawMenuSignsLow(x, y + 34, mp_signs, 5);
    DrawNumberLow(x + 18, y + 33, memberBattleRecords[member].mp, 4, isDead ? COLOUR_RED : mpColour);
    DrawNumberLow(x + 50, y + 33, memberBattleRecords[member].maxMp, 4, isDead ? COLOUR_RED : COLOUR_WHITE);
    DrawMenuSpriteLow(x + 46, y + 33, 216, 0, 4, 8, 1, 0);
    DrawMenuSpriteLow(x + 46, y + 23, 216, 0, 4, 8, 1, 0);
#ifdef JAPAN
    if (character_records[character].statusFlags & SADNESS) {
        DrawMenuSignsLow(x + 50, y + 13, sadness_text, COLOUR_PINK);
    }
    if (character_records[character].statusFlags & FURY) {
        DrawMenuSignsLow(x + 50, y + 13, fury_text, COLOUR_PINK);
    }
#endif
    USE_PAGE(part, 256, 256, FONT_PAGE(3));
}
