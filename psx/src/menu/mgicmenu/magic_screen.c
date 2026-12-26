/* The magic menu: the spells, summons and enemy skills of a member, and the use of healing magic. */
#include "../menu.h"

#define SOUND_USED 263
#define ALL_POINTS 10000                /* more than anybody can have */
#define SEPHIROTH 10                    /* the party member whose magic costs nothing */
#define TO_SEVERAL 4                    /* targetFlags: the magic begins on a whole side */
#define CAN_CHANGE 8                    /* and it can be turned to one or to all */
#define BUTTONS_TO_CHANGE (BUTTON_L1 | BUTTON_R1 | BUTTON_LEFT | BUTTON_RIGHT)

/* magic_menu_step: which part has the cursor. The cursors magic_menu_cursors have the same numbers. */
#define STEP_KIND 0                     /* magic, summons or enemy skills */
#define STEP_MEMBER 1                   /* who gets the spell */
#define STEP_MAGIC 2
#define STEP_SUMMONS 3
#define STEP_ENEMY_SKILLS 4

/* The spells that can be used here. */
#define SPELL_CURE 0
#define SPELL_CURE_2 1
#define SPELL_CURE_3 2
#define SPELL_LIFE 7
#define SPELL_LIFE_2 8
#define SPELL_FULL_CURE 51

/* Texts magic_menu_texts. The first three are the kinds. */
#define TEXT_ABILITIES 3
#define TEXT_FIRST_ABILITY 4            /* All, 4x-M, then one for each bit of link, then Turbo MP */
#define TEXT_NO_ABILITY 12
#define TEXT_NOT_ENOUGH_MP 13

/* The Japanese release writes the abilities with the small signs, the American one with the letters of the
 * other texts. The places inside their window differ with them. */
#ifdef JAPAN
#define DrawLabelLow DrawMenuSignsLow
#define ABILITIES_Y 12
#define ABILITY_X 154
#define ABILITY_Y 26
#define ABILITY_NUMBER_X 180            /* how often All or 4x-M can be used */
#define ABILITY_TIMES_X 202             /* the sign behind that number */
#define TURBO_NUMBER_X 180              /* the level of Turbo MP */
#else
#define DrawLabelLow DrawMenuTextLow
#define ABILITIES_Y 10
#define ABILITY_X 149
#define ABILITY_Y 24
#define ABILITY_NUMBER_X 184
#define ABILITY_TIMES_X 206
#define TURBO_NUMBER_X 189
#endif

#define SAVED_MAGIC_KINDS savedGame.countdownAndVars[0x6B]   /* 1: the party had summons, 2: enemy skills */

#define SET_RECT(r, left, top, width, height) \
    (r).x = (left), (r).y = (top), (r).w = (width), (r).h = (height)

extern s32 magic_menu_step;
extern u8 magic_menu_texts[][20];
extern RECT magic_menu_windows[];               /* abilities, help, list, kinds, MP, title */
extern MenuCursor magic_menu_cursors[];
extern s32 magic_menu_member;                  /* the member whose spells are shown */
extern s32 magic_menu_to_all;                  /* the spell goes to the whole party */
extern ScrollBar magic_menu_scroll_bar;

#ifdef JAPAN
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *signs, s32 colour);
#endif
extern void HealMemberHp(s32 member, s32 points);
extern void TakeMemberMp(s32 member, s32 points);
extern void PlayMagicMenuSound(s32 sound);
extern s32 MemberHasFullHp(s32 member);

/*
 * @routine mgicmenu 801D0164 OpenMagicMenu
 * WHAT IT DOES: Opens the magic menu.
 * HOW: Sets up the five cursors. Then it goes through the spells of the party and forgets the All of
 *      those that cannot be turned from one target to several.
 * Entry: menu_member the member. Exit: nothing.
 */
void OpenMagicMenu(void)
{
    SpellLine *spells;
    s32 i;
    s32 j;

    MenuCursorInit(&magic_menu_cursors[STEP_KIND], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0);
    MenuCursorInit(&magic_menu_cursors[STEP_MEMBER], 0, 0, 1, PARTY_SIZE, 0, 0, 1, PARTY_SIZE, 0, 0, 0, 1, 0);
    MenuCursorInit(&magic_menu_cursors[STEP_MAGIC], 0, 0, 3, 7, 0, 0, 3, 18, 0, 0, 2, 0, 0);
    MenuCursorInit(&magic_menu_cursors[STEP_SUMMONS], 0, 0, 2, 7, 0, 0, 2, 8, 0, 0, 2, 0, 0);
    MenuCursorInit(&magic_menu_cursors[STEP_ENEMY_SKILLS], 0, 0, 2, 7, 0, 0, 2, 12, 0, 0, 2, 0, 0);
    magic_menu_step = STEP_KIND;
    magic_menu_member = menu_member;
    for (i = 0; i < PARTY_SIZE; i++) {
        spells = memberBattleRecords[i].spells;
        for (j = 0; j < MAGIC_LINES; j++) {
            if (spells[j].id != NOTHING && spells[j].uses
                && (spells[j].targetFlags & (TO_SEVERAL | CAN_CHANGE)) != (TO_SEVERAL | CAN_CHANGE)) {
                spells[j].uses = 0;
            }
        }
    }
}

/*
 * @routine mgicmenu 801D03F0 MagicMenuDrawMember
 * WHAT IT DOES: Draws the member whose spells are shown.
 * HOW: His values and his portrait at the top left.
 * Entry: magic_menu_member the member. Exit: nothing.
 */
void MagicMenuDrawMember(void)
{
    RECT window;

    DrawMemberSummaryLow(62, 28, magic_menu_member);
    DrawPartyPortraitLow(10, 23, 48, 48, 0, magic_menu_member * 48 + 56, 48, 48, magic_menu_member + 13, 0);
    SET_RECT(window, 0, 0, 256, 256);
    DrawModeAdd(0, 1, 127, &window);
}

/*
 * @routine mgicmenu 801D0490 RunMagicMenu
 * WHAT IT DOES: One picture of the magic menu: draws all of it and does what the buttons ask.
 * HOW: magic_menu_step says which part has the cursor. The lists are drawn inside a smaller part of the
 *      picture, so that they can move by less than a line. Only healing and life magic can be used
 *      here; those spells are white, the others grey. With All a spell goes to everybody for less
 *      points each. L1 and R1 go to the other members. Both releases do the same; only the places and
 *      the letters of the abilities differ.
 * Entry: the number of the picture. Exit: nothing, though a value is declared.
 */
s32 RunMagicMenu(s32 frame)
{
    RECT area;
    RECT window;
    s32 x;                              /* and the points a spell gives */
    s32 y;
    SpellLine *spells;
    s32 number;
    s32 width;
    s32 rows;
    s32 shown;
    s32 colour;
    s32 needed;
    s32 i;
    s32 j;
    s32 k;

    if (magic_menu_step) {
        DrawMenuTextLow(magic_menu_windows[5].x + 16, magic_menu_windows[5].y + 6, magic_menu_texts[magic_menu_cursors[STEP_KIND].row], COLOUR_WHITE);
        DrawMenuWindowLow(&magic_menu_windows[5]);
    }
    DrawMenuTitleLow(menu_picture);
    switch (magic_menu_step) {
    case STEP_KIND:
        DrawWindowHand(magic_menu_windows[3].x - 10, magic_menu_windows[3].y + magic_menu_cursors[STEP_KIND].row * 16 + 9);
        DrawMenuTextLow(magic_menu_windows[3].x + 16, magic_menu_windows[3].y + 6, magic_menu_texts[0], COLOUR_WHITE);
        if (SAVED_MAGIC_KINDS & 1) {
            DrawMenuTextLow(magic_menu_windows[3].x + 16, magic_menu_windows[3].y + 22, magic_menu_texts[1], COLOUR_WHITE);
        }
        if (SAVED_MAGIC_KINDS & 2) {
            DrawMenuTextLow(magic_menu_windows[3].x + 16, magic_menu_windows[3].y + 38, magic_menu_texts[2], COLOUR_WHITE);
        }
        DrawMenuWindowLow(&magic_menu_windows[3]);
        break;
    case STEP_MEMBER:
    case STEP_MAGIC:
        spells = memberBattleRecords[magic_menu_member].spells;
        number = magic_menu_cursors[STEP_MAGIC].column + magic_menu_cursors[STEP_MAGIC].row * 3 + magic_menu_cursors[STEP_MAGIC].firstRow * 3;
        if (magic_menu_step == STEP_MEMBER) {
            x = 100;
            y = 50;
            if (magic_menu_to_all) {
                DrawWindowHand(x, y + (frame % 3 * 56 + 28));
            } else {
                DrawWindowHand(x, y + (magic_menu_cursors[STEP_MEMBER].row * 56 + 28));
            }
            for (i = 0; i < PARTY_SIZE; i++) {
                if (savedGame.partyMembers[i] != NOBODY) {
                    DrawMemberSummaryLow(x + 80, y + 10 + i * 56, i);
                    DrawPartyPortraitLow(x + 22, y + 5 + i * 56, 48, 48, 0, i * 48 + 56, 48, 48, i + 13, 0);
                    SET_RECT(window, 0, 0, 256, 256);
                    DrawModeAdd(0, 1, 127, &window);
                }
            }
            width = GetTextWidthLow(GetKernelText(TEXTS_MAGIC, spells[number].id, TEXT_NAME));
            DrawMenuTextLow(x + 136 - width / 2, y - 14, GetKernelText(TEXTS_MAGIC, spells[number].id, TEXT_NAME),
                          COLOUR_WHITE);
            SetMenuRect(&area, x + 91, y - 20, 91, 24);
            DrawMenuWindowLow(&area);
            SetMenuRect(&area, x, y, 170, 171);
            DrawMenuWindowLow(&area);
            if (frame & 2) {
                DrawWindowHand(magic_menu_windows[2].x + 20 + magic_menu_cursors[STEP_MAGIC].column * 104,
                              magic_menu_windows[2].y + magic_menu_cursors[STEP_MAGIC].row * 16 + 11);
            }
        } else {
            DrawWindowHand(magic_menu_windows[2].x + 20 + magic_menu_cursors[STEP_MAGIC].column * 104,
                          magic_menu_windows[2].y + magic_menu_cursors[STEP_MAGIC].row * 16 + 11);
        }
        if (spells[number].id != NOTHING) {
            DrawMenuTextLow(16, magic_menu_windows[1].y + 6, GetKernelText(TEXTS_MAGIC, spells[number].id, TEXT_HELP), COLOUR_WHITE);
        }
        DrawLabelLow(magic_menu_windows[0].x + 142, magic_menu_windows[0].y + ABILITIES_Y, magic_menu_texts[TEXT_ABILITIES], COLOUR_BLUE);
        shown = 0;
        if (spells[number].id != NOTHING) {
            for (i = 0; i < 8; i++) {
                switch (i) {
                case 0:
                    colour = spells[number].uses ? COLOUR_WHITE : COLOUR_GREY;
                    break;
                case 1:
                    colour = spells[number].quadraUses ? COLOUR_WHITE : COLOUR_GREY;
                    break;
                default:
                    if (i == 7) {
                        colour = spells[number].link >> 5 & 7 ? COLOUR_WHITE : COLOUR_GREY;
                    } else {
                        colour = spells[number].link >> (i - 2) & 1 ? COLOUR_WHITE : COLOUR_GREY;
                    }
                    break;
                }
                if (colour) {
                    DrawLabelLow(magic_menu_windows[0].x + ABILITY_X + shown / 4 * 72, magic_menu_windows[0].y + ABILITY_Y + (shown & 3) * 12,
                                  magic_menu_texts[i + TEXT_FIRST_ABILITY], COLOUR_WHITE);
                    if (i == 0) {
                        DrawNumberLow(magic_menu_windows[0].x + ABILITY_NUMBER_X + shown / 4 * 72, magic_menu_windows[0].y + 26 + (shown & 3) * 12,
                                      spells[number].uses, 3, COLOUR_WHITE);
                        DrawMenuSpriteLow(magic_menu_windows[0].x + ABILITY_TIMES_X + shown / 4 * 72, magic_menu_windows[0].y + 26 + (shown & 3) * 12,
                                      120, 8, 8, 8, COLOUR_WHITE, 0);
                    } else if (i == 1) {
                        DrawNumberLow(magic_menu_windows[0].x + ABILITY_NUMBER_X + shown / 4 * 72, magic_menu_windows[0].y + 26 + (shown & 3) * 12,
                                      spells[number].quadraUses, 3, COLOUR_WHITE);
                        DrawMenuSpriteLow(magic_menu_windows[0].x + ABILITY_TIMES_X + shown / 4 * 72, magic_menu_windows[0].y + 26 + (shown & 3) * 12,
                                      120, 8, 8, 8, COLOUR_WHITE, 0);
                    } else if (i == 7) {
                        DrawNumberLow(magic_menu_windows[0].x + TURBO_NUMBER_X + shown / 4 * 72, magic_menu_windows[0].y + 26 + (shown & 3) * 12,
                                      spells[number].link >> 5 & 7, 3, COLOUR_WHITE);
                    }
                    shown++;
                }
#ifndef JAPAN
                SET_RECT(window, 0, 0, 255, 255);
                DrawModeAdd(0, 1, 127, &window);
#endif
            }
            if (!shown) {
                DrawLabelLow(magic_menu_windows[0].x + 154, magic_menu_windows[0].y + 26, magic_menu_texts[TEXT_NO_ABILITY], COLOUR_WHITE);
            }
        }
        DrawMenuSpriteLow(magic_menu_windows[4].x + 16, magic_menu_windows[4].y + 6, 0, 16, 40, 16, 1, 0);
        if (spells[number].id != NOTHING) {
            DrawNumberZerosLow(magic_menu_windows[4].x + 24, magic_menu_windows[4].y + 36, spells[number].mpCost, 3, COLOUR_WHITE);
        }
        SET_RECT(window, 0, 0, 255, 255);
        DrawModeAdd(0, 1, 127, &window);
        magic_menu_scroll_bar.visibleRows = 7;
        magic_menu_scroll_bar.totalRows = 18;
        magic_menu_scroll_bar.firstRow = magic_menu_cursors[STEP_MAGIC].firstRow;
        magic_menu_scroll_bar.x = 352;
        magic_menu_scroll_bar.y = magic_menu_windows[2].y + 4;
        magic_menu_scroll_bar.w = 10;
        magic_menu_scroll_bar.h = magic_menu_windows[2].h - 7;
        DrawScrollBarLow(&magic_menu_scroll_bar);
        SET_RECT(window, 0, 5, 364, 219);
        DrawAreaAdd(&menu_draw_envs[menu_picture], &window);
        rows = 7;
        if (magic_menu_cursors[STEP_MAGIC].scrollState) {
            rows = 8;
        }
        for (j = 0; j < rows; j++) {
            for (k = 0; k < 3; k++) {
                switch (spells[k + magic_menu_cursors[STEP_MAGIC].firstRow * 3 + j * 3].id) {
                case SPELL_CURE:
                case SPELL_CURE_2:
                case SPELL_CURE_3:
                case SPELL_LIFE:
                case SPELL_LIFE_2:
                case SPELL_FULL_CURE:
                    colour = COLOUR_WHITE;
                    break;
                default:
                    colour = COLOUR_GREY;
                    break;
                }
                if (spells[k + magic_menu_cursors[STEP_MAGIC].firstRow * 3 + j * 3].id != NOTHING) {
                    DrawMenuTextLow(k * 104 + 48,
                                  magic_menu_windows[2].y + 8 + j * 16 + magic_menu_cursors[STEP_MAGIC].rowStep * 4,
                                  GetKernelText(TEXTS_MAGIC, spells[k + j * 3 + magic_menu_cursors[STEP_MAGIC].firstRow * 3].id, TEXT_NAME),
                                  colour);
                }
            }
        }
        SET_RECT(window, 0, magic_menu_windows[2].y + 4, 364, magic_menu_windows[2].h - 7);
        DrawAreaAdd(&menu_draw_envs[menu_picture], &window);
        DrawMenuWindowLow(&magic_menu_windows[4]);
        break;
    case STEP_SUMMONS:
        DrawWindowHand(magic_menu_windows[2].x + magic_menu_cursors[STEP_SUMMONS].column * 176,
                      magic_menu_windows[2].y + magic_menu_cursors[STEP_SUMMONS].row * 16 + 11);
        spells = &memberBattleRecords[magic_menu_member].spells[FIRST_SUMMON];
        number = magic_menu_cursors[STEP_SUMMONS].column + magic_menu_cursors[STEP_SUMMONS].row * 2 + magic_menu_cursors[STEP_SUMMONS].firstRow * 2;
        if (spells[number].id != NOTHING) {
            DrawMenuTextLow(16, magic_menu_windows[1].y + 6, GetKernelText(TEXTS_SUMMONS, number, TEXT_HELP), COLOUR_WHITE);
        }
        DrawLabelLow(magic_menu_windows[0].x + 142, magic_menu_windows[0].y + ABILITIES_Y, magic_menu_texts[TEXT_ABILITIES], COLOUR_BLUE);
        shown = 0;
        if (spells[number].id != NOTHING) {
            for (i = 0; i < 8; i++) {
                switch (i) {
                case 0:
                    colour = COLOUR_GREY;
                    break;
                case 1:
                    colour = spells[number].quadraUses ? COLOUR_WHITE : COLOUR_GREY;
                    break;
                default:
                    if (i == 7) {
                        colour = spells[number].link >> 5 & 7 ? COLOUR_WHITE : COLOUR_GREY;
                    } else {
                        colour = spells[number].link >> (i - 2) & 1 ? COLOUR_WHITE : COLOUR_GREY;
                    }
                    break;
                }
                if (colour && i) {
                    DrawLabelLow(magic_menu_windows[0].x + ABILITY_X + shown / 4 * 72, magic_menu_windows[0].y + ABILITY_Y + (shown & 3) * 12,
                                  magic_menu_texts[i + TEXT_FIRST_ABILITY], COLOUR_WHITE);
                    if (i == 0) {
                        DrawNumberLow(magic_menu_windows[0].x + ABILITY_NUMBER_X + shown / 4 * 72, magic_menu_windows[0].y + 26 + (shown & 3) * 12,
                                      spells[number].uses, 3, COLOUR_WHITE);
                        DrawMenuSpriteLow(magic_menu_windows[0].x + ABILITY_TIMES_X + shown / 4 * 72, magic_menu_windows[0].y + 26 + (shown & 3) * 12,
                                      120, 8, 8, 8, COLOUR_WHITE, 0);
                    } else if (i == 1) {
                        DrawNumberLow(magic_menu_windows[0].x + ABILITY_NUMBER_X + shown / 4 * 72, magic_menu_windows[0].y + 26 + (shown & 3) * 12,
                                      spells[number].quadraUses, 3, COLOUR_WHITE);
                        DrawMenuSpriteLow(magic_menu_windows[0].x + ABILITY_TIMES_X + shown / 4 * 72, magic_menu_windows[0].y + 26 + (shown & 3) * 12,
                                      120, 8, 8, 8, COLOUR_WHITE, 0);
                    } else if (i == 7) {
                        DrawNumberLow(magic_menu_windows[0].x + TURBO_NUMBER_X + shown / 4 * 72, magic_menu_windows[0].y + 26 + (shown & 3) * 12,
                                      spells[number].link >> 5 & 7, 3, COLOUR_WHITE);
                    }
                    shown++;
                }
#ifndef JAPAN
                SET_RECT(window, 0, 0, 255, 255);
                DrawModeAdd(0, 1, 127, &window);
#endif
            }
            if (!shown) {
                DrawLabelLow(magic_menu_windows[0].x + 154, magic_menu_windows[0].y + 26, magic_menu_texts[TEXT_NO_ABILITY], COLOUR_WHITE);
            }
        }
        DrawMenuSpriteLow(magic_menu_windows[4].x + 16, magic_menu_windows[4].y + 6, 0, 16, 40, 16, 1, 0);
        if (spells[number].id != NOTHING) {
            DrawNumberZerosLow(magic_menu_windows[4].x + 24, magic_menu_windows[4].y + 36, spells[number].mpCost, 3, COLOUR_WHITE);
        }
        SET_RECT(window, 0, 0, 255, 255);
        DrawModeAdd(0, 1, 127, &window);
        magic_menu_scroll_bar.visibleRows = 7;
        magic_menu_scroll_bar.totalRows = 8;
        magic_menu_scroll_bar.firstRow = magic_menu_cursors[STEP_SUMMONS].firstRow;
        magic_menu_scroll_bar.x = 352;
        magic_menu_scroll_bar.y = magic_menu_windows[2].y + 4;
        magic_menu_scroll_bar.w = 10;
        magic_menu_scroll_bar.h = magic_menu_windows[2].h - 7;
        DrawScrollBarLow(&magic_menu_scroll_bar);
        SET_RECT(window, 0, 5, 364, 219);
        DrawAreaAdd(&menu_draw_envs[menu_picture], &window);
        rows = 7;
        if (magic_menu_cursors[STEP_SUMMONS].scrollState) {
            rows = 8;
        }
        for (j = 0; j < rows; j++) {
            for (k = 0; k < 2; k++) {
                if (spells[j * 2 + k + magic_menu_cursors[STEP_SUMMONS].firstRow * 2].id != NOTHING) {
                    DrawMenuTextLow(k * 176 + 28,
                                  magic_menu_windows[2].y + 8 + j * 16 + magic_menu_cursors[STEP_SUMMONS].rowStep * 4,
                                  GetKernelText(TEXTS_SUMMONS, spells[j * 2 + k + magic_menu_cursors[STEP_SUMMONS].firstRow * 2].id, TEXT_NAME),
                                  COLOUR_WHITE);
                }
            }
        }
        SET_RECT(window, 0, magic_menu_windows[2].y + 4, 364, magic_menu_windows[2].h - 7);
        DrawAreaAdd(&menu_draw_envs[menu_picture], &window);
        DrawMenuWindowLow(&magic_menu_windows[4]);
        break;
    case STEP_ENEMY_SKILLS:
        DrawWindowHand(magic_menu_windows[2].x + magic_menu_cursors[STEP_ENEMY_SKILLS].column * 176,
                      magic_menu_windows[2].y + magic_menu_cursors[STEP_ENEMY_SKILLS].row * 16 + 11);
        spells = &memberBattleRecords[magic_menu_member].spells[FIRST_ENEMY_SKILL];
        number = magic_menu_cursors[STEP_ENEMY_SKILLS].column + magic_menu_cursors[STEP_ENEMY_SKILLS].row * 2 + magic_menu_cursors[STEP_ENEMY_SKILLS].firstRow * 2;
        if (spells[number].id != NOTHING) {
            DrawMenuTextLow(16, magic_menu_windows[1].y + 6, GetKernelText(TEXTS_ENEMY_SKILLS, number, TEXT_HELP), COLOUR_WHITE);
        }
        DrawLabelLow(magic_menu_windows[0].x + 142, magic_menu_windows[0].y + 12, magic_menu_texts[TEXT_ABILITIES], COLOUR_BLUE);
        if (spells[number].id != NOTHING) {
            DrawLabelLow(magic_menu_windows[0].x + 154, magic_menu_windows[0].y + 26, magic_menu_texts[TEXT_NO_ABILITY], COLOUR_WHITE);
        }
        DrawMenuSpriteLow(magic_menu_windows[4].x + 16, magic_menu_windows[4].y + 6, 0, 16, 40, 16, 1, 0);
        if (spells[number].id != NOTHING) {
            DrawNumberZerosLow(magic_menu_windows[4].x + 24, magic_menu_windows[4].y + 36, spells[number].mpCost, 3, COLOUR_WHITE);
        }
        SET_RECT(window, 0, 0, 255, 255);
        DrawModeAdd(0, 1, 127, &window);
        magic_menu_scroll_bar.visibleRows = 7;
        magic_menu_scroll_bar.totalRows = 12;
        magic_menu_scroll_bar.firstRow = magic_menu_cursors[STEP_ENEMY_SKILLS].firstRow;
        magic_menu_scroll_bar.x = 352;
        magic_menu_scroll_bar.y = magic_menu_windows[2].y + 4;
        magic_menu_scroll_bar.w = 10;
        magic_menu_scroll_bar.h = magic_menu_windows[2].h - 7;
        DrawScrollBarLow(&magic_menu_scroll_bar);
        SET_RECT(window, 0, 5, 364, 219);
        DrawAreaAdd(&menu_draw_envs[menu_picture], &window);
        rows = 7;
        if (magic_menu_cursors[STEP_ENEMY_SKILLS].scrollState) {
            rows = 8;
        }
        for (j = 0; j < rows; j++) {
            for (k = 0; k < 2; k++) {
                if (spells[j * 2 + k + magic_menu_cursors[STEP_ENEMY_SKILLS].firstRow * 2].id != NOTHING) {
                    DrawMenuTextLow(k * 176 + 28,
                                  magic_menu_windows[2].y + 8 + j * 16 + magic_menu_cursors[STEP_ENEMY_SKILLS].rowStep * 4,
                                  GetKernelText(TEXTS_ENEMY_SKILLS, spells[j * 2 + k + magic_menu_cursors[STEP_ENEMY_SKILLS].firstRow * 2].id, TEXT_NAME),
                                  COLOUR_WHITE);
                }
            }
        }
        SET_RECT(window, 0, magic_menu_windows[2].y + 4, 364, magic_menu_windows[2].h - 7);
        DrawAreaAdd(&menu_draw_envs[menu_picture], &window);
        DrawMenuWindowLow(&magic_menu_windows[4]);
        break;
    }
    MagicMenuDrawMember();
    for (i = 0; i < 3; i++) {
        DrawMenuWindowLow(&magic_menu_windows[i]);
    }
    MenuCursorMove(&magic_menu_cursors[magic_menu_step]);
    if (!GetMenuTransition()) {
        switch (magic_menu_step) {
        case STEP_KIND:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                switch (magic_menu_cursors[STEP_KIND].row) {
                case 1:
                    if (SAVED_MAGIC_KINDS & 1) {
                        magic_menu_step = magic_menu_cursors[STEP_KIND].row + 2;
                        PlayMagicMenuSound(SOUND_CURSOR);
                    } else {
                        PlayMagicMenuSound(SOUND_WRONG);
                    }
                    break;
                case 2:
                    if (SAVED_MAGIC_KINDS & 2) {
                        magic_menu_step = magic_menu_cursors[STEP_KIND].row + 2;
                        PlayMagicMenuSound(SOUND_CURSOR);
                    } else {
                        PlayMagicMenuSound(SOUND_WRONG);
                    }
                    break;
                default:
                    magic_menu_step = magic_menu_cursors[STEP_KIND].row + 2;
                    PlayMagicMenuSound(SOUND_CURSOR);
                    break;
                }
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                PlayMagicMenuSound(SOUND_BACK);
                StartMenuTransition(5, 0);
                SetMenuScreen(0);
            } else if (menu_pad_repeated & BUTTON_L1) {
                PlayMagicMenuSound(SOUND_CURSOR);
                do {
                    magic_menu_member--;
                    if (magic_menu_member < 0) {
                        magic_menu_member = PARTY_SIZE - 1;
                    }
                } while (savedGame.partyMembers[magic_menu_member] == NOBODY);
            } else if (menu_pad_repeated & BUTTON_R1) {
                PlayMagicMenuSound(SOUND_CURSOR);
                do {
                    magic_menu_member++;
                    if (magic_menu_member >= PARTY_SIZE) {
                        magic_menu_member = 0;
                    }
                } while (savedGame.partyMembers[magic_menu_member] == NOBODY);
            }
            break;
        case STEP_MEMBER:
            number = magic_menu_cursors[STEP_MAGIC].column + magic_menu_cursors[STEP_MAGIC].row * 3
                + magic_menu_cursors[STEP_MAGIC].firstRow * 3;
            spells = memberBattleRecords[magic_menu_member].spells;
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (memberBattleRecords[magic_menu_member].mp >= spells[number].mpCost) {
                    if (!magic_menu_to_all) {
                        if (savedGame.partyMembers[magic_menu_cursors[STEP_MEMBER].row] == NOBODY) {
                            PlayMagicMenuSound(SOUND_WRONG);
                        } else {
                            switch (spells[number].id) {
                            case SPELL_CURE:
                                if (!MemberHasFullHp(magic_menu_cursors[STEP_MEMBER].row) && memberBattleRecords[magic_menu_cursors[STEP_MEMBER].row].hp) {
                                    if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                        TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                    }
                                    x = (memberBattleRecords[magic_menu_member].magicAttack
                                            + savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[magic_menu_member]]].level) * 6;
                                    x += 110;
                                    HealMemberHp(magic_menu_cursors[STEP_MEMBER].row, x);
                                    PlayMagicMenuSound(SOUND_USED);
                                } else {
                                    PlayMagicMenuSound(SOUND_WRONG);
                                }
                                break;
                            case SPELL_CURE_2:
                                if (!MemberHasFullHp(magic_menu_cursors[STEP_MEMBER].row) && memberBattleRecords[magic_menu_cursors[STEP_MEMBER].row].hp) {
                                    if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                        TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                    }
                                    x = (memberBattleRecords[magic_menu_member].magicAttack
                                            + savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[magic_menu_member]]].level) * 6;
                                    x += 660;
                                    HealMemberHp(magic_menu_cursors[STEP_MEMBER].row, x);
                                    PlayMagicMenuSound(SOUND_USED);
                                } else {
                                    PlayMagicMenuSound(SOUND_WRONG);
                                }
                                break;
                            case SPELL_CURE_3:
                                if (!MemberHasFullHp(magic_menu_cursors[STEP_MEMBER].row) && memberBattleRecords[magic_menu_cursors[STEP_MEMBER].row].hp) {
                                    if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                        TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                    }
                                    x = (memberBattleRecords[magic_menu_member].magicAttack
                                            + savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[magic_menu_member]]].level) * 6;
                                    x += 1760;
                                    HealMemberHp(magic_menu_cursors[STEP_MEMBER].row, x);
                                    PlayMagicMenuSound(SOUND_USED);
                                } else {
                                    PlayMagicMenuSound(SOUND_WRONG);
                                }
                                break;
                            case SPELL_FULL_CURE:
                                if (!MemberHasFullHp(magic_menu_cursors[STEP_MEMBER].row) && memberBattleRecords[magic_menu_cursors[STEP_MEMBER].row].hp) {
                                    if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                        TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                    }
                                    HealMemberHp(magic_menu_cursors[STEP_MEMBER].row, ALL_POINTS);
                                    PlayMagicMenuSound(SOUND_USED);
                                }
                                break;
                            case SPELL_LIFE:
                                if (!memberBattleRecords[magic_menu_cursors[STEP_MEMBER].row].hp) {
                                    if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                        TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                    }
                                    HealMemberHp(magic_menu_cursors[STEP_MEMBER].row, memberBattleRecords[magic_menu_cursors[STEP_MEMBER].row].maxHp / 4);
                                    PlayMagicMenuSound(SOUND_USED);
                                } else {
                                    PlayMagicMenuSound(SOUND_WRONG);
                                }
                                break;
                            case SPELL_LIFE_2:
                                if (!memberBattleRecords[magic_menu_cursors[STEP_MEMBER].row].hp) {
                                    if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                        TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                    }
                                    HealMemberHp(magic_menu_cursors[STEP_MEMBER].row, ALL_POINTS);
                                    PlayMagicMenuSound(SOUND_USED);
                                } else {
                                    PlayMagicMenuSound(SOUND_WRONG);
                                }
                                break;
                            }
                        }
                    } else {
                        switch (spells[number].id) {
                        case SPELL_CURE:
                            for (i = 0, needed = 0; i < PARTY_SIZE; i++) {
                                if (savedGame.partyMembers[i] != NOBODY && !MemberHasFullHp(i)) {
                                    needed = 1;
                                }
                            }
                            if (needed) {
                                if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                    TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                }
                                x = (memberBattleRecords[magic_menu_member].magicAttack
                                        + savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[magic_menu_member]]].level) * 6;
                                for (i = 0; i < PARTY_SIZE; i++) {
                                    if (savedGame.partyMembers[i] != NOBODY && memberBattleRecords[i].hp) {
                                        HealMemberHp(i, (x * 2 + 220) / 3);
                                    }
                                }
                                PlayMagicMenuSound(SOUND_USED);
                            } else {
                                PlayMagicMenuSound(SOUND_WRONG);
                            }
                            break;
                        case SPELL_CURE_2:
                            for (i = 0, needed = 0; i < PARTY_SIZE; i++) {
                                if (savedGame.partyMembers[i] != NOBODY && !MemberHasFullHp(i)) {
                                    needed = 1;
                                }
                            }
                            if (needed) {
                                if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                    TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                }
                                x = (memberBattleRecords[magic_menu_member].magicAttack
                                        + savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[magic_menu_member]]].level) * 6;
                                for (i = 0; i < PARTY_SIZE; i++) {
                                    if (savedGame.partyMembers[i] != NOBODY && memberBattleRecords[i].hp) {
                                        HealMemberHp(i, (x * 2 + 1320) / 3);
                                    }
                                }
                                PlayMagicMenuSound(SOUND_USED);
                            } else {
                                PlayMagicMenuSound(SOUND_WRONG);
                            }
                            break;
                        case SPELL_CURE_3:
                            for (i = 0, needed = 0; i < PARTY_SIZE; i++) {
                                if (savedGame.partyMembers[i] != NOBODY && !MemberHasFullHp(i)) {
                                    needed = 1;
                                }
                            }
                            if (needed) {
                                if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                    TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                }
                                x = (memberBattleRecords[magic_menu_member].magicAttack
                                        + savedGame.characterRecords[characterRecordNumbers[savedGame.partyMembers[magic_menu_member]]].level) * 6;
                                for (i = 0; i < PARTY_SIZE; i++) {
                                    if (savedGame.partyMembers[i] != NOBODY && memberBattleRecords[i].hp) {
                                        HealMemberHp(i, (x * 2 + 3520) / 3);
                                    }
                                }
                                PlayMagicMenuSound(SOUND_USED);
                            } else {
                                PlayMagicMenuSound(SOUND_WRONG);
                            }
                            break;
                        case SPELL_LIFE:
                            for (i = 0, needed = 0; i < PARTY_SIZE; i++) {
                                if (savedGame.partyMembers[i] != NOBODY && !memberBattleRecords[i].hp) {
                                    needed = 1;
                                }
                            }
                            if (needed) {
                                if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                    TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                }
                                for (i = 0; i < PARTY_SIZE; i++) {
                                    if (savedGame.partyMembers[i] != NOBODY && !memberBattleRecords[i].hp) {
                                        HealMemberHp(i, memberBattleRecords[magic_menu_cursors[STEP_MEMBER].row].maxHp / 8);
                                    }
                                }
                                PlayMagicMenuSound(SOUND_USED);
                            } else {
                                PlayMagicMenuSound(SOUND_WRONG);
                            }
                            break;
                        case SPELL_LIFE_2:
                            for (i = 0, needed = 0; i < PARTY_SIZE; i++) {
                                if (savedGame.partyMembers[i] != NOBODY && !memberBattleRecords[i].hp) {
                                    needed = 1;
                                }
                            }
                            if (needed) {
                                if (savedGame.partyMembers[magic_menu_member] != SEPHIROTH) {
                                    TakeMemberMp(magic_menu_member, spells[number].mpCost);
                                }
                                for (i = 0; i < PARTY_SIZE; i++) {
                                    if (savedGame.partyMembers[i] != NOBODY && !memberBattleRecords[i].hp) {
                                        HealMemberHp(i, 5000);
                                    }
                                }
                                PlayMagicMenuSound(SOUND_USED);
                            } else {
                                PlayMagicMenuSound(SOUND_WRONG);
                            }
                            break;
                        }
                    }
                } else {
                    OpenMenuMessage(magic_menu_texts[TEXT_NOT_ENOUGH_MP], COLOUR_WHITE);
                    PlayMagicMenuSound(SOUND_WRONG);
                }
            } else if (menu_pad_pressed & BUTTON_CROSS) {
                PlayMagicMenuSound(SOUND_BACK);
                magic_menu_step = STEP_MAGIC;
            } else if (spells[number].uses && menu_pad_pressed & BUTTONS_TO_CHANGE) {
                PlayMagicMenuSound(SOUND_CURSOR);
                magic_menu_to_all ^= 1;
            }
            break;
        case STEP_MAGIC:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                number = magic_menu_cursors[STEP_MAGIC].column + magic_menu_cursors[STEP_MAGIC].row * 3
                    + magic_menu_cursors[STEP_MAGIC].firstRow * 3;
                spells = memberBattleRecords[magic_menu_member].spells;
                if (spells[number].id != NOTHING && memberBattleRecords[magic_menu_member].hp) {
                    switch (spells[number].id) {
                    case SPELL_CURE:
                    case SPELL_CURE_2:
                    case SPELL_CURE_3:
                    case SPELL_LIFE:
                    case SPELL_LIFE_2:
                    case SPELL_FULL_CURE:
                        magic_menu_to_all = 0;
                        PlayMagicMenuSound(SOUND_CURSOR);
                        magic_menu_step = STEP_MEMBER;
                        break;
                    default:
                        PlayMagicMenuSound(SOUND_WRONG);
                        break;
                    }
                } else {
                    PlayMagicMenuSound(SOUND_WRONG);
                }
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                magic_menu_step = STEP_KIND;
                PlayMagicMenuSound(SOUND_BACK);
            }
            break;
        case STEP_SUMMONS:
            if (menu_pad_repeated & BUTTON_CROSS) {
                magic_menu_step = STEP_KIND;
                PlayMagicMenuSound(SOUND_BACK);
            }
            break;
        case STEP_ENEMY_SKILLS:
            if (menu_pad_repeated & BUTTON_CROSS) {
                magic_menu_step = STEP_KIND;
                PlayMagicMenuSound(SOUND_BACK);
            }
            break;
        }
    }
}

/*
 * @routine mgicmenu 801D2928 MagicMenuClose
 * WHAT IT DOES: Nothing. The menu has a routine for its end, and there is nothing to do.
 * HOW: It returns.
 * Entry: nothing. Exit: nothing.
 */
void MagicMenuClose(void)
{
}
