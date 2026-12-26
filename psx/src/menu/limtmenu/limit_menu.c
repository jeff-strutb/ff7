/* The limit menu: shows the limit breaks a member has learned and sets the level that is used. */
#include "../menu.h"

#define LIMIT_LEVELS 4                  /* in two rows of two windows' halves */
#define LIMITS_EACH 3                   /* places of a level in limitsLearned */
#define TEXTS_LIMITS 3
#define FULL_GAUGE 255
#define STATUS_SADNESS 0x10
#define STATUS_FURY 0x20

/* limit_menu_step: which part has the cursor. The cursors limit_menu_cursors have the same numbers. */
#define STEP_SET 0                      /* a level, to set it */
#define STEP_TOP 1                      /* Set or Check */
#define STEP_CHECK 2                    /* a level, to look at its limits */
#define STEP_LIMITS 3                   /* the limits of that level */
#define STEP_QUESTION 4                 /* yes or no before the level is set */

/* Texts limit_menu_texts. The first four are the names of the levels. */
#define TEXT_SET_HELP 4
#define TEXT_SET 5
#define TEXT_CHECK 6
#define TEXT_QUESTION 7                 /* three lines, then yes and no */
#define TEXT_YES 10
#define TEXT_NO 11
#define TEXT_IS_SET 12
#define TEXT_CHECK_HELP 13

/* The rows of the texts, and how far the first two lines of the question stand from the window's edge. */
#ifdef JAPAN
#define TEXT_LENGTH 25
#define QUESTION_X 18
#define QUESTION_2_X 14
#else
#define TEXT_LENGTH 36
#define QUESTION_X 8
#define QUESTION_2_X 8
#endif

/* The data of an attack, copied by whole words. */
typedef struct {
    u32 words[7];
} LimitAttack;

/* The part of what a member fights with that holds the limits. */
typedef struct {
    /* 0x000 */ u8 limits[8];           /* numbers; the first three places are used here */
    /* 0x008 */ LimitAttack attacks[LIMITS_EACH];
    /* 0x05C */ u8 unk05C[0x3E4];       /* the rest of this member and the beginning of the next */
} MemberLimits;                         /* 0x440 bytes */

#define RECORD_NUMBER(member) characterRecordNumbers[savedGame.partyMembers[member]]

#define SET_RECT(r, left, top, width, height) \
    (r).x = (left), (r).y = (top), (r).w = (width), (r).h = (height)

extern u8 limit_level_text[];                 /* the words Limit level */
extern MemberLimits member_limits[];      /* 0xAC bytes into memberBattleRecords */
extern LimitAttack limit_attacks[];       /* the data of all limits */
extern u8 limit_menu_texts[][TEXT_LENGTH];
extern s32 limit_menu_step;
extern RECT limit_menu_windows[];
extern u8 limit_menu_gauge_colours[][3];              /* colours of the gauge: the full one goes through all of them */
extern MenuCursor limit_menu_cursors[];
extern s32 limit_menu_member;                  /* the member whose limits are shown */

#ifdef JAPAN
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *signs, s32 colour);
#endif
extern s32 GetCharacterLimitAttack(s32 character, s32 limit);
extern void DrawShadedBarLow(s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
extern void PlayLimitMenuSound(s32 sound);

/*
 * @routine limtmenu 801D006C OpenLimitMenu
 * WHAT IT DOES: Opens the limit menu.
 * HOW: Sets up the cursors of the levels and of the row at the top. The other cursors are set when they
 *      are needed.
 * Entry: menu_member the member. Exit: nothing.
 */
void OpenLimitMenu(void)
{
    MenuCursorInit(&limit_menu_cursors[STEP_SET], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0);
    MenuCursorInit(&limit_menu_cursors[STEP_TOP], 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0);
    limit_menu_step = STEP_TOP;
    limit_menu_member = menu_member;
}

/*
 * @routine limtmenu 801D013C DrawLimitMenuHeaderLow
 * WHAT IT DOES: Draws the upper part of the menu: the member, his gauge and level, and the two choices.
 * HOW: A full gauge changes its colour with the picture. Sadness and fury have colours of their own.
 *      The Japanese release writes the words with the small signs.
 * Entry: the number of the picture. Exit: nothing.
 */
void DrawLimitMenuHeaderLow(s32 frame)
{
    RECT window;
    s32 red;
    s32 green;
    s32 blue;
    u8 who;

    DrawMemberSummaryLow(62, 14, limit_menu_member);
    DrawPartyPortraitLow(10, 9, 48, 48, 0, limit_menu_member * 48 + 56, 48, 48, limit_menu_member + 13, 0);
#ifndef JAPAN
    DrawMenuTextLow(186, 14, limit_level_text, COLOUR_WHITE);
#endif
    who = RECORD_NUMBER(limit_menu_member);
    if (savedGame.characterRecords[who].limitGauge == FULL_GAUGE) {
        red = limit_menu_gauge_colours[frame >> 1 & 7][0];
        green = limit_menu_gauge_colours[frame >> 1 & 7][1];
        blue = limit_menu_gauge_colours[frame >> 1 & 7][2];
    } else if (savedGame.characterRecords[who].statusFlags & STATUS_SADNESS) {
        red = limit_menu_gauge_colours[0][0];
        green = limit_menu_gauge_colours[0][1];
        blue = limit_menu_gauge_colours[0][2];
    } else if (savedGame.characterRecords[who].statusFlags & STATUS_FURY) {
        red = limit_menu_gauge_colours[2][0];
        green = limit_menu_gauge_colours[2][1];
        blue = limit_menu_gauge_colours[2][2];
    } else {
        red = 128;
        green = 32;
        blue = 80;
    }
#ifdef JAPAN
    DrawMenuSignsLow(202, 43, limit_menu_texts[TEXT_SET], COLOUR_WHITE);
    DrawMenuSignsLow(250, 43, limit_menu_texts[TEXT_CHECK], COLOUR_WHITE);
    DrawMenuSignsLow(186, 16, limit_level_text, COLOUR_WHITE);
#endif
    DrawShadedBarLow(203, 26, savedGame.characterRecords[who].limitGauge * 61 / 256, 6, red, green, blue);
    DrawMenuSpriteLow(202, 25, 136, 8, 64, 8, COLOUR_WHITE, 0);
    DrawNumberLow(250, 16, savedGame.characterRecords[RECORD_NUMBER(limit_menu_member)].limitLevel, 1, COLOUR_WHITE);
    SET_RECT(window, 0, 0, 256, 256);
    DrawModeAdd(0, 1, 63, &window);
#ifndef JAPAN
    DrawMenuTextLow(202, 43, limit_menu_texts[TEXT_SET], COLOUR_WHITE);
    DrawMenuTextLow(250, 43, limit_menu_texts[TEXT_CHECK], COLOUR_WHITE);
#endif
}

/*
 * @routine limtmenu 801D042C RunLimitMenu
 * WHAT IT DOES: One picture of the limit menu: draws all of it and does what the buttons ask.
 * HOW: A level is white when the member knows one of its limits, and only such a level can be chosen.
 *      limit_menu_step says which part has the cursor; the cursors before it blink. L1 and R1 go to the
 *      other members. Setting a level empties the gauge and copies the level's limits to the data the
 *      member fights with.
 * Entry: the number of the picture. Exit: nothing, though a value is declared.
 */
s32 RunLimitMenu(s32 frame)
{
    LimitAttack *data;
    RECT window;
    u8 known[LIMIT_LEVELS];
    s32 i;
    s32 j;
    s32 k;
    s32 colour;
    s32 count;

    data = limit_attacks;
    for (i = 0; i < LIMIT_LEVELS; i++) {
        known[i] = 0;
        for (j = 0; j < LIMITS_EACH; j++) {
            if (savedGame.characterRecords[RECORD_NUMBER(limit_menu_member)].limitsLearned >> (i * 3 + j) & 1) {
                known[i] = 1;
            }
        }
    }
    DrawMenuTitleLow(menu_picture);
    if (!GetMenuTransition()) {
        switch (limit_menu_step) {
        case STEP_SET:
            if (frame & 2) {
                DrawWindowHand(limit_menu_cursors[STEP_TOP].column * 48 + 176, 44);
            }
            DrawWindowHand(limit_menu_cursors[STEP_SET].column * 166,
                          limit_menu_windows[1].y + 6 + limit_menu_cursors[STEP_SET].row * 64 + 32);
            DrawMenuTextLow(24, limit_menu_windows[1].y + 6, limit_menu_texts[TEXT_SET_HELP], COLOUR_WHITE);
            break;
        case STEP_TOP:
            DrawWindowHand(limit_menu_cursors[STEP_TOP].column * 48 + 176, 44);
            break;
        case STEP_CHECK:
            if (frame & 2) {
                DrawWindowHand(limit_menu_cursors[STEP_TOP].column * 48 + 176, 44);
            }
            DrawWindowHand(limit_menu_cursors[STEP_CHECK].column * 166,
                          limit_menu_windows[1].y + 6 + limit_menu_cursors[STEP_CHECK].row * 64 + 32);
            DrawMenuTextLow(24, limit_menu_windows[1].y + 6, limit_menu_texts[TEXT_CHECK_HELP], COLOUR_WHITE);
            break;
        case STEP_LIMITS:
            if (frame & 2) {
                DrawWindowHand(limit_menu_cursors[STEP_TOP].column * 48 + 176, 44);
            }
            DrawWindowHand(limit_menu_cursors[STEP_CHECK].column * 166 + 16,
                          limit_menu_windows[1].y + 4 + limit_menu_cursors[STEP_CHECK].row * 64 + 45
                          + limit_menu_cursors[STEP_LIMITS].row * 16);
            DrawMenuTextLow(24, limit_menu_windows[1].y + 6,
                          GetKernelText(TEXTS_LIMITS,
                                        GetCharacterLimitAttack(RECORD_NUMBER(limit_menu_member),
                                                      limit_menu_cursors[STEP_CHECK].column * 3 + limit_menu_cursors[STEP_CHECK].row * 6
                                                      + limit_menu_cursors[STEP_LIMITS].row),
                                        TEXT_HELP),
                          COLOUR_WHITE);
            break;
        case STEP_QUESTION:
            DrawWindowHand(limit_menu_windows[3].x + 50, limit_menu_cursors[STEP_QUESTION].row * 12 + limit_menu_windows[3].y + 56);
            DrawMenuTextLow(limit_menu_windows[3].x + QUESTION_X, limit_menu_windows[3].y + 6, limit_menu_texts[TEXT_QUESTION], COLOUR_WHITE);
            DrawMenuTextLow(limit_menu_windows[3].x + QUESTION_2_X, limit_menu_windows[3].y + 22, limit_menu_texts[TEXT_QUESTION + 1], COLOUR_WHITE);
            DrawMenuTextLow(limit_menu_windows[3].x + 8, limit_menu_windows[3].y + 38, limit_menu_texts[TEXT_QUESTION + 2], COLOUR_WHITE);
            DrawMenuTextLow(limit_menu_windows[3].x + 76, limit_menu_windows[3].y + 54, limit_menu_texts[TEXT_YES], COLOUR_WHITE);
            DrawMenuTextLow(limit_menu_windows[3].x + 76, limit_menu_windows[3].y + 66, limit_menu_texts[TEXT_NO], COLOUR_WHITE);
            SET_RECT(window, 0, 0, 256, 256);
            DrawModeAdd(0, 1, 63, &window);
            DrawMenuWindowLow(&limit_menu_windows[3]);
            break;
        }
    }
    DrawLimitMenuHeaderLow(frame);
    MarkMenuPart(8);
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 2; i++) {
            colour = known[j * 2 + i] ? COLOUR_WHITE : COLOUR_GREY;
            DrawMenuTextLow(i * 166 + 32, limit_menu_windows[2].y + 6 + j * 64 + 8, limit_menu_texts[j * 2 + i], colour);
            for (k = 0; k < LIMITS_EACH; k++) {
                if (savedGame.characterRecords[RECORD_NUMBER(limit_menu_member)].limitsLearned >> (i * 3 + j * 6 + k) & 1) {
                    DrawMenuTextLow(i * 166 + 45, limit_menu_windows[2].y + 6 + j * 64 + 8 + k * 16 + 12,
                                  GetKernelText(TEXTS_LIMITS,
                                                GetCharacterLimitAttack(RECORD_NUMBER(limit_menu_member), i * 3 + j * 6 + k),
                                                TEXT_NAME),
                                  colour);
                }
            }
        }
    }
    for (k = 0; k < 3; k++) {
        DrawMenuWindowLow(&limit_menu_windows[k]);
    }
    if (!GetMenuTransition() && !IsMenuMessageOpen()) {
        MenuCursorMove(&limit_menu_cursors[limit_menu_step]);
        switch (limit_menu_step) {
        case STEP_SET:
            if (menu_pad_repeated & BUTTON_CROSS) {
                limit_menu_step = STEP_TOP;
            } else if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (known[limit_menu_cursors[STEP_SET].column + limit_menu_cursors[STEP_SET].row * 2]) {
                    MenuCursorInit(&limit_menu_cursors[STEP_QUESTION], 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0);
                    limit_menu_step = STEP_QUESTION;
                } else {
                    PlayLimitMenuSound(SOUND_WRONG);
                }
            }
            break;
        case STEP_TOP:
            if (menu_pad_repeated & BUTTON_CROSS) {
                PlayLimitMenuSound(SOUND_BACK);
                StartMenuTransition(5, 0);
                SetMenuScreen(0);
            } else if (menu_pad_repeated & BUTTON_CIRCLE) {
                if (limit_menu_cursors[STEP_TOP].column == 0) {
                    MenuCursorInit(&limit_menu_cursors[STEP_SET], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0);
                    limit_menu_step = STEP_SET;
                } else {
                    MenuCursorInit(&limit_menu_cursors[STEP_CHECK], 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0);
                    limit_menu_step = STEP_CHECK;
                }
            } else if (menu_pad_repeated & BUTTON_L1) {
                PlayLimitMenuSound(SOUND_CURSOR);
                do {
                    limit_menu_member--;
                    if (limit_menu_member < 0) {
                        limit_menu_member = PARTY_SIZE - 1;
                    }
                } while (savedGame.partyMembers[limit_menu_member] == NOBODY);
            } else if (menu_pad_repeated & BUTTON_R1) {
                PlayLimitMenuSound(SOUND_CURSOR);
                do {
                    limit_menu_member++;
                    if (limit_menu_member >= PARTY_SIZE) {
                        limit_menu_member = 0;
                    }
                } while (savedGame.partyMembers[limit_menu_member] == NOBODY);
            }
            break;
        case STEP_CHECK:
            if (menu_pad_repeated & BUTTON_CIRCLE) {
                if (known[limit_menu_cursors[STEP_CHECK].row * 2 + limit_menu_cursors[STEP_CHECK].column]) {
                    limit_menu_step = STEP_LIMITS;
                    for (j = 0, count = 0; j < LIMITS_EACH; j++) {
                        if (savedGame.characterRecords[RECORD_NUMBER(limit_menu_member)].limitsLearned
                            >> ((limit_menu_cursors[STEP_CHECK].row * 2 + limit_menu_cursors[STEP_CHECK].column) * 3 + j) & 1) {
                            count++;
                        }
                    }
                    MenuCursorInit(&limit_menu_cursors[STEP_LIMITS], 0, 0, 1, count, 0, 0, 1, count, 0, 0, 0, 1, 0);
                } else {
                    PlayLimitMenuSound(SOUND_WRONG);
                }
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                limit_menu_step = STEP_TOP;
                PlayLimitMenuSound(SOUND_BACK);
            }
            break;
        case STEP_LIMITS:
            if (menu_pad_repeated & BUTTON_CROSS) {
                limit_menu_step = STEP_CHECK;
                PlayLimitMenuSound(SOUND_BACK);
            }
            break;
        case STEP_QUESTION:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (limit_menu_cursors[limit_menu_step].row == 0) {
                    PlayLimitMenuSound(SOUND_CURSOR);
                    savedGame.characterRecords[RECORD_NUMBER(limit_menu_member)].limitGauge = 0;
                    for (k = 0; k < LIMITS_EACH; k++) {
                        member_limits[limit_menu_member].limits[k] =
                            GetCharacterLimitAttack(RECORD_NUMBER(limit_menu_member),
                                          limit_menu_cursors[STEP_SET].column * 3 + limit_menu_cursors[STEP_SET].row * 6 + k);
                        member_limits[limit_menu_member].attacks[k] =
                            data[GetCharacterLimitAttack(RECORD_NUMBER(limit_menu_member),
                                                     limit_menu_cursors[STEP_SET].column * 3 + limit_menu_cursors[STEP_SET].row * 6 + k)];
                    }
                    savedGame.characterRecords[RECORD_NUMBER(limit_menu_member)].limitLevel =
                        limit_menu_cursors[STEP_SET].column + limit_menu_cursors[STEP_SET].row * 2 + 1;
                    OpenMenuMessage(limit_menu_texts[TEXT_IS_SET], COLOUR_WHITE);
                    limit_menu_step = STEP_TOP;
                } else {
                    PlayLimitMenuSound(SOUND_CURSOR);
                    limit_menu_step = STEP_SET;
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                PlayLimitMenuSound(SOUND_BACK);
                limit_menu_step = STEP_SET;
            }
            break;
        }
    }
}

/*
 * @routine limtmenu 801D11A0 LimitMenuClose
 * WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void LimitMenuClose(void)
{
}

/*
 * @routine limtmenu 801D11A8 LoadPartyLimits
 * WHAT IT DOES: Gives all members the limits of the level that is set for them.
 * HOW: Copies the numbers and the data of the three places, for everybody in the party.
 * Entry: nothing. Exit: nothing.
 */
void LoadPartyLimits(void)
{
    LimitAttack *data;
    s32 i;
    s32 j;
    s32 character;
    s32 level;

    data = limit_attacks;
    for (i = 0; i < PARTY_SIZE; i++) {
        if (savedGame.partyMembers[i] != NOBODY) {
            character = RECORD_NUMBER(i);
            level = savedGame.characterRecords[character].limitLevel - 1;
            for (j = 0; j < LIMITS_EACH; j++) {
                member_limits[i].limits[j] = GetCharacterLimitAttack(character, level * 3 + j);
                member_limits[i].attacks[j] = data[GetCharacterLimitAttack(character, level * 3 + j)];
            }
        }
    }
}
