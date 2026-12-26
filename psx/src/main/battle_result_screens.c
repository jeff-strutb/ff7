/* @build old late G8 */
/* The screens after a battle: experience and AP of the three members first, then gil and items. */
#include "menu_records.h"

/* Texts of the menus' kind. */
#define TEXT_NEXT_LEVEL 9
#define TEXT_GAINED_EXP_AND_AP 16
#define TEXT_EXP 19
#define TEXT_AP 20
#define TEXT_GAINED_GIL_AND_ITEMS 21
#define TEXT_GAINED_GIL 22
#define TEXT_GAINED 24
#define TEXT_GIL 25
#define TEXT_TAKE_ALL 26
#define TEXT_LEAVE 27
#define TEXT_TAKEN 28
#define TEXT_NO_ITEMS 29
#define TEXT_LIMIT_LEARNED 36
#define TEXT_MATERIA_BORN 37
#define TEXT_LEVEL 43
#define TEXT_LEVEL_AND_NEXT 44

/* Where the screens are. */
#define SHOW_EXP 0
#define LEAVE_EXP 1
#define SHOW_ITEMS 2
#define LEAVE_ITEMS 3
#define GET_DARK 4
#define END 5

#define ITEMS_WON 4
#define TAKE_ALL 0                      /* the rows of the cursor; the items are 1 to 4 */
#define LEAVE_REST 5
#define NEWS_TIME 80
#define BORN_TIME 150
#define MATERIA_SLOTS 16
#define LIMITS 10
#define SLIDE_END 20                    /* the windows have arrived */
#define SLIDE_OUT 100

/* Whether windows are drawn from the start, and where the words of a member's experience stand. */
#ifdef JAPAN
#define DRAW_FLAG_AT_START 0
#define NEXT_LEVEL_TOP 11
#else
#define DRAW_FLAG_AT_START 1
#define NEXT_LEVEL_TOP 9
#endif

/* These belong to this file, so they are not reached through $gp. */
u16 menu_pad_pressed;
u16 menu_pad_repeated;
u8 menu_draw_flag;

extern u8 level_up_text[];
#ifdef JAPAN
extern u8 limit_learned_text[];
extern u8 materia_born_text[];
#endif
extern u8 results_hand_take_all_y;
extern u8 results_hand_items_y;
extern u8 results_hand_leave_y;
extern u16 raised_materia[];
extern u32 results_draw_lists[][20];
extern MenuCursor results_cursor;
extern u8 new_materia[];
extern NewsShown results_news_shown[];
extern u8 window_packet_buffers[][WINDOW_PACKET_BYTES];
extern s16 blank_picture;
extern s32 battle_exp;
extern s32 battle_ap;
extern s32 battle_gil[];
extern ExpShown experience_shown[];
extern WonItem items_won[];

/*
 * @routine main 800212A8 RunSpoilsScreenLow
 * WHAT IT DOES: The screen with the gil and the items that a battle left. Counts the gil over to the
 * party's, and lets the player take the items one by one or all.
 * HOW: The last row leaves: what is not counted yet is added at once, and the screen gets dark. The cursor
 * goes over places without an item. An item that is chosen again is left. While the screen gets darker or
 * lighter nothing can be chosen.
 * Entry: nothing. Exit: nothing.
 */
void RunSpoilsScreenLow(void)
{
    RECT part;
    RECT window;
    s16 i;

    if (results_state == SHOW_ITEMS && (menu_pad_repeated & (BUTTON_CIRCLE | BUTTON_START)) && results_shade == 0
        && results_cursor.row == LEAVE_REST) {
        SoundPlayInMenu(SOUND_CURSOR);
        if (battle_gil[0]) {
            party_gil[0] += battle_gil[0];
            battle_gil[0] = 0;
        }
        results_state = LEAVE_ITEMS;
        results_shade_speed = -results_shade_speed;
    }
    results_shade += results_shade_speed;
    if (results_shade <= 0 && results_state != LEAVE_ITEMS) {
        results_state = SHOW_ITEMS;
        results_shade = 0;
        if (results_exp_left) {
            results_exp_left = 0;
        }
        if (items_were_won) {
            s16 before;
            s16 step;

            before = results_cursor.row;
            MenuCursorMove(&results_cursor);
            step = results_cursor.row - before;
            if (results_cursor.row != TAKE_ALL && results_cursor.row != LEAVE_REST) {
                while (1) {
                    if (items_won[results_cursor.row - 1].item != -1) {
                        break;
                    }
                    results_cursor.row += step;
                    if (results_cursor.row == TAKE_ALL || results_cursor.row == LEAVE_REST) {
                        break;
                    }
                }
            }
            if (menu_pad_pressed & (menu_pad_pressed & (BUTTON_CIRCLE | BUTTON_START))) {
                if (results_cursor.row == TAKE_ALL) {
                    SoundPlayInMenu(SOUND_CURSOR);
                    for (i = 0; i < ITEMS_WON; i++) {
                        items_won[i].isTaken = 1;
                    }
                    results_cursor.row = LEAVE_REST;
                } else if (results_cursor.row != LEAVE_REST) {
                    SoundPlayInMenu(SOUND_CURSOR);
                    items_won[results_cursor.row - 1].isTaken ^= 1;
                }
            }
        }
        if (battle_gil[0]) {
            battle_gil[0]--;
            party_gil[0]++;
            if (results_picture_count & 2) {
                SoundPlayFirstChannel(SOUND_COUNTING_GIL);
            }
        }
    } else {
        SHADE_SCREEN(results_shade);
        USE_PAGE(part, 256, 256, FONT_PAGE(2));
        if (results_shade >= 256 && results_state == LEAVE_ITEMS) {
            results_shade = 255;
            results_state = GET_DARK;
        }
    }
    DrawMenuSpriteLow(336, 40, 248, 16, 8, 8, 7, 0);
    DrawNumberLow(266, 40, party_gil[0], 10, COLOUR_WHITE);
    DrawMenuSpriteLow(160, 40, 248, 16, 8, 8, 7, 0);
    DrawNumberLow(111, 40, battle_gil[0], 7, COLOUR_WHITE);
    if (items_were_won) {
        s16 x;
        s16 y;

        if (results_cursor.row == TAKE_ALL) {
            x = 0;
            y = results_hand_take_all_y;
        } else if (results_cursor.row == LEAVE_REST) {
            x = 0;
            y = results_hand_leave_y;
        } else {
            x = 20;
            y = results_hand_items_y + (results_cursor.row - 1) * 32;
        }
        DrawMenuSpriteLow(x, y, 224, 8, 24, 16, 1, 1);
        for (i = 0; i < ITEMS_WON; i++) {
            if (items_won[i].item != -1) {
                DrawNumberLow(156, i * 32 + 85, items_won[i].count, 2,
                              items_won[i].isTaken ? COLOUR_GREY : COLOUR_WHITE);
                if (items_won[i].isTaken) {
                    DrawNumberLow(332, i * 32 + 85, items_won[i].count, 2, COLOUR_WHITE);
                }
            }
        }
    }
    USE_PAGE(part, 256, 256, FONT_PAGE(2));
    SHOW_MENU_TEXT(TEXT_GAINED, 32, 38);
    SHOW_MENU_TEXT(TEXT_GIL, 200, 38);
    if (items_were_won) {
        SHOW_MENU_TEXT(TEXT_GAINED_GIL_AND_ITEMS, 16, 12);
        SHOW_MENU_TEXT(TEXT_TAKE_ALL, 24, 62);
        SHOW_MENU_TEXT(TEXT_TAKEN, 192, 62);
        SHOW_MENU_TEXT(TEXT_LEAVE, 24, 202);
        for (i = 0; i < ITEMS_WON; i++) {
            if (items_won[i].item != -1) {
                DrawMenuTextLow(48, i * 32 + 83, GetKernelText(TEXT_ITEM, items_won[i].item, TEXT_NAME),
                              items_won[i].isTaken ? COLOUR_GREY : COLOUR_WHITE);
                if (items_won[i].isTaken) {
                    DrawMenuTextLow(224, i * 32 + 83, GetKernelText(TEXT_ITEM, items_won[i].item, TEXT_NAME),
                                  COLOUR_WHITE);
                }
            }
        }
    } else {
        SHOW_MENU_TEXT(TEXT_GAINED_GIL, 16, 12);
        SHOW_MENU_TEXT(TEXT_NO_ITEMS, 24, 62);
    }
    SHOW_WINDOW(window, 0, 0, 364, 32);
    SHOW_WINDOW(window, 0, 32, 184, 24);
    SHOW_WINDOW(window, 176, 32, 188, 24);
    if (items_were_won) {
        SHOW_WINDOW(window, 0, 56, 184, 168);
        SHOW_WINDOW(window, 176, 56, 188, 168);
    } else {
        SHOW_WINDOW(window, 0, 56, 364, 168);
    }
}

/*
 * @routine main 80021BAC DrawLevelUpBoxLow
 * WHAT IT DOES: Draws the small box that says a member has reached a new level.
 * HOW: A text and a window. In the Japanese release the text is in small signs.
 * Entry: the place. Exit: nothing.
 */
void DrawLevelUpBoxLow(s32 x, s32 y)
{
    RECT part;
    RECT window;

#ifdef JAPAN
    DrawMenuSignsLow(x + 8, y + 6, level_up_text, COLOUR_YELLOW);
    USE_PAGE(part, 256, 256, FONT_PAGE(3));
#else
    USE_PAGE(part, 256, 256, FONT_PAGE(3));
    DrawMenuTextLow(x + 8, y + 6, level_up_text, COLOUR_YELLOW);
#endif
    SHOW_WINDOW(window, x, y, 80, 20);
}

/*
 * @routine main 80021C4C DrawMateriaLevelBoxLow
 * WHAT IT DOES: Draws the box that says a materia has reached a new level.
 * HOW: The materia in its colour, its name, the text, a window. In the Japanese release the text is in small
 * signs.
 * Entry: the place, the materia's number. Exit: nothing.
 */
void DrawMateriaLevelBoxLow(s32 x, s32 y, s32 materia)
{
    RECT part;
    RECT window;

    DrawMenuSpriteLow(x + 8, y + 5, 128, 32, 16, 16, GetMateriaColour(materia), 0);
#ifdef JAPAN
    DrawMenuSignsLow(x + 56, y + 18, level_up_text, COLOUR_YELLOW);
#endif
    USE_PAGE(part, 256, 256, FONT_PAGE(3));
    DrawMenuTextLow(x + 24, y + 5, GetMateriaName(materia), COLOUR_WHITE);
#ifndef JAPAN
    DrawMenuTextLow(x + 56, y + 18, level_up_text, COLOUR_YELLOW);
#endif
    SHOW_WINDOW(window, x, y, 130, 32);
}

/*
 * @routine main 80021D5C DrawMateriaBornBoxLow
 * WHAT IT DOES: Draws the box that says a mastered materia has made a new one.
 * HOW: The new materia in its colour, its name, the text, a window. In the Japanese release the text lies in
 * the program, not among the texts of the menus.
 * Entry: the place. Exit: nothing.
 */
void DrawMateriaBornBoxLow(s32 x, s32 y)
{
    RECT part;
    RECT window;

    DrawMenuSpriteLow(x + 8, y + 5, 128, 32, 16, 16, GetMateriaColour(new_materia_shown), 0);
    USE_PAGE(part, 256, 256, FONT_PAGE(3));
#ifdef JAPAN
    DrawMenuTextLow(x + 32, y + 18, materia_born_text, COLOUR_WHITE);
#else
    SHOW_MENU_TEXT(TEXT_MATERIA_BORN, x + 32, y + 18);
#endif
    DrawMenuTextLow(x + 24, y + 5, GetMateriaName(new_materia_shown), COLOUR_WHITE);
    SHOW_WINDOW(window, x, y, 130, 35);
}

/*
 * @routine main 80021E70 DrawLimitLearnedBoxLow
 * WHAT IT DOES: Draws the box that says a member has learned a limit break.
 * HOW: The text, the name of the limit break, a window. In the Japanese release the text lies in the program,
 * not among the texts of the menus.
 * Entry: the place, the member, which of the character's limit breaks. Exit: nothing.
 */
void DrawLimitLearnedBoxLow(s32 x, s32 y, s32 member, s32 limit)
{
    RECT part;
    RECT window;

#ifdef JAPAN
    DrawMenuTextLow(x + 47, y + 18, limit_learned_text, COLOUR_WHITE);
#else
    SHOW_MENU_TEXT(TEXT_LIMIT_LEARNED, x + 47, y + 18);
#endif
    DrawMenuTextLow(x + 8, y + 5,
                  GetKernelText(TEXT_LIMIT, GetCharacterLimitAttack(characterRecordNumbers[party_members[member]], limit), TEXT_NAME),
                  COLOUR_YELLOW);
    SHOW_WINDOW(window, x, y, 130, 35);
}

/*
 * @routine main 80021F58 RunExpScreenLow
 * WHAT IT DOES: The screen with experience and AP. Shows what the battle gave, counts it over to the three
 * members, and tells of new levels, grown and new materia and learned limit breaks.
 * HOW: The windows slide in. The first button starts the counting, and the next one after its end leaves.
 * Boxes with news stay for a while: a grown materia comes before a limit break, and each member shows one
 * at a time. What was told is remembered by the next slot or limit break to look at. In the Japanese release
 * the words for the level and for what is missing to the next one are in small signs.
 * Entry: nothing. Exit: nothing.
 */
void RunExpScreenLow(void)
{
    RECT part;
    RECT window;
    s32 isCounting;
    s32 titleY;
    s32 expX;
    s32 expY;
    s32 apX;
    s32 apY;
    s16 i;

    if (results_counting) {
        isCounting = StepExpGauges(menu_pad_pressed);
    }
    titleY = 32 - menu_slide * 32 / 20;
    expX = 184 - menu_slide * 184 / 20;
    expY = 32;
    apX = menu_slide * 176 / 20;
    apY = 32;
    if (results_counting) {
        if (!new_materia_time && new_materia_next < new_materia_count) {
            SoundPlaySecondChannel(SOUND_NEWS);
            new_materia_time = BORN_TIME;
            new_materia_shown = new_materia[new_materia_next];
            new_materia_next++;
        }
        if (new_materia_time) {
            DrawMateriaBornBoxLow(117, titleY + 12);
            new_materia_time--;
        }
    }
    DrawMenuSpriteLow(expX + 158, expY + 8, 248, 8, 8, 8, 7, 0);
    DrawNumberLow(expX + 95, expY + 8, battle_exp, 9, COLOUR_WHITE);
    DrawMenuSpriteLow(apX + 158, apY + 8, 248, 8, 8, 8, 7, 0);
    DrawNumberLow(apX + 95, apY + 8, battle_ap, 9, COLOUR_WHITE);
    SET_RECT(part, 0, 0, 256, 256);
    DrawModeAdd(0, 1, GetTPage(0, 1, 960, 256), &part);
    SHOW_MENU_TEXT(TEXT_GAINED_EXP_AND_AP, 16, titleY + 12);
    SHOW_MENU_TEXT(TEXT_EXP, expX + 32, expY + 6);
    SHOW_MENU_TEXT(TEXT_AP, apX + 48, apY + 6);
    SHOW_WINDOW(window, 0, titleY, 364, 32);
    SHOW_WINDOW(window, expX, expY, 184, 24);
    SHOW_WINDOW(window, apX, apY, 188, 24);
    for (i = 0; i < PARTY_SIZE; i++) {
        u8 character;
        s16 y;
        s32 materia;
        s16 colour;

        character = characterRecordNumbers[party_members[i]];
        y = (i * 56 + 56) * menu_slide / 20;
        if (party_members[i] != NOBODY && experience_shown[i].level) {
            if (results_news_shown[i].level != experience_shown[i].level) {
                SoundPlayInMenu(SOUND_LEVEL_UP);
                results_news_shown[i].levelTime = NEWS_TIME;
            }
            if (results_news_shown[i].levelTime) {
                DrawLevelUpBoxLow(36, y + 30);
                results_news_shown[i].levelTime--;
            }
            results_news_shown[i].level = experience_shown[i].level;
            if (results_counting) {
                if (!results_news_shown[i].materiaTime) {
                nextSlot:
                    if (results_news_shown[i].nextMateria != MATERIA_SLOTS) {
                        if (!(raised_materia[i] >> results_news_shown[i].nextMateria & 1)) {
                            results_news_shown[i].nextMateria++;
                            goto nextSlot;
                        }
                        SoundPlaySecondChannel(SOUND_NEWS);
                        results_news_shown[i].materiaTime = NEWS_TIME;
                        raised_materia[i] &= ~(1 << results_news_shown[i].nextMateria);
                        results_news_shown[i].nextMateria++;
                    }
                }
                if (!results_news_shown[i].limitTime && !results_news_shown[i].materiaTime) {
                nextLimitBreak:
                    if (results_news_shown[i].nextLimit != LIMITS) {
                        if (!(experience_shown[i].limitsLearned >> results_news_shown[i].nextLimit & 1)) {
                            results_news_shown[i].nextLimit++;
                            goto nextLimitBreak;
                        }
                        SoundPlaySecondChannel(SOUND_NEWS);
                        results_news_shown[i].limitTime = NEWS_TIME;
                        results_news_shown[i].nextLimit++;
                    }
                }
            }
            if (results_news_shown[i].materiaTime) {
                if (results_news_shown[i].nextMateria - 1 < EQUIPMENT_SLOTS) {
                    materia = character_records[character].weaponMateria[results_news_shown[i].nextMateria - 1] & 0xFF;
                } else {
                    materia = character_records[character].armorMateria[results_news_shown[i].nextMateria - 1 - EQUIPMENT_SLOTS] & 0xFF;
                }
                DrawMateriaLevelBoxLow(117, y + 4, materia);
                results_news_shown[i].materiaTime--;
            }
            if (results_news_shown[i].limitTime) {
                DrawLimitLearnedBoxLow(117, y + 4, i, results_news_shown[i].nextLimit - 1);
                results_news_shown[i].limitTime--;
            }
#ifdef JAPAN
            if (memberBattleRecords[i].hp) {
                if (memberBattleRecords[i].hp < memberBattleRecords[i].maxHp / 4) {
                    colour = COLOUR_YELLOW;
                } else {
                    colour = COLOUR_WHITE;
                }
            } else {
                colour = COLOUR_RED;
            }
#else
            colour = !memberBattleRecords[i].hp ? COLOUR_RED
                : memberBattleRecords[i].hp < memberBattleRecords[i].maxHp / 4 ? COLOUR_YELLOW : COLOUR_WHITE;
            DrawMenuTextLow(107, y + 34, GetKernelText(TEXT_MENU, TEXT_LEVEL, TEXT_NAME), colour);
            DrawMenuTextLow(184, y + 34, GetKernelText(TEXT_MENU, TEXT_LEVEL_AND_NEXT, TEXT_NAME), colour);
#endif
            DrawMenuTextLow(226, y + NEXT_LEVEL_TOP, GetKernelText(TEXT_MENU, TEXT_NEXT_LEVEL, TEXT_NAME), colour);
            DrawMenuTextLow(88, y + 11, character_records[character].name, colour);
            DrawShadedBarLow(281, y + 25, experience_shown[i].gaugeWidth, 6, 128, 32, 32);
            DrawMenuSpriteLow(280, y + 24, 136, 8, 64, 8, 7, 0);
            DrawMenuSpriteLow(338, y + 12, 248, 8, 8, 8, colour, 0);
            DrawMenuSpriteLow(338, y + 36, 248, 8, 8, 8, colour, 0);
            DrawNumberLow(267, y + 12, experience_shown[i].exp, 10, colour);
            DrawNumberLow(267, y + 36, experience_shown[i].expToNext, 10, colour);
            DrawNumberLow(145, y + 36, experience_shown[i].level, 2, colour);
#ifdef JAPAN
            DrawMenuSignsLow(117, y + 36, GetKernelText(TEXT_MENU, TEXT_LEVEL, TEXT_NAME), colour);
            DrawMenuSignsLow(184, y + 36, GetKernelText(TEXT_MENU, TEXT_LEVEL_AND_NEXT, TEXT_NAME), colour);
#endif
            USE_PAGE(part, 256, 256, PORTRAIT_PAGE);
            DrawPartyPortraitLow(22, y + 4, 48, 48, 0, i * 48 + 56, 48, 48, i + 13, 0);
            USE_PAGE(part, 256, 256, FONT_PAGE(3));
        }
        SHOW_WINDOW(window, 0, y, 364, 56);
    }
    if (menu_slide == SLIDE_END && results_counting && menu_pad_pressed && !isCounting) {
        results_exp_left = 1;
        results_shade_speed = -6;
        results_state = LEAVE_EXP;
        results_shade = 255;
        menu_slide_speed = -menu_slide_speed;
    }
    menu_slide += menu_slide_speed;
    if (results_state == SHOW_EXP && menu_slide < SLIDE_END) {
        menu_slide = SLIDE_END;
        if (menu_pad_pressed) {
            results_counting = 1;
            for (i = 0; i < ITEMS_WON; i++) {
                items_won[i].isTaken = 0;
            }
        }
    }
    if (menu_slide > SLIDE_OUT) {
        menu_slide = SLIDE_OUT;
    }
    if (results_counting && isCounting && (results_picture_count & 2)) {
        SoundPlayFirstChannel(SOUND_COUNTING_EXP);
    }
}

/*
 * @routine main 80022B5C RunBattleResults
 * WHAT IT DOES: Draws one picture of the screens after a battle and goes on to the next step.
 * HOW: Runs at each blank, but does nothing while the chip still draws. Shows the picture that is ready and
 * draws the list made last time. The very first time there is no list; then the palettes of the portraits
 * are loaded. The last picture hands the items over and goes back.
 * Entry: nothing. Exit: results_done is 255 at the end.
 */
void RunBattleResults(void)
{
    RECT part;

    if (DrawSync(1) == 0) {
        PutDispEnv(&menu_display_envs[menu_picture]);
        PutDrawEnv(&menu_draw_envs[menu_picture]);
        if (results_first_picture_done == 0) {
            results_first_picture_done = 1;
            ResetGraph(1);
            PartyPalettesLoad(party_palettes[0]);
        } else {
            DrawOTag(menu_picture_draw_list);
        }
        menu_picture ^= 1;
        if (results_state == END) {
            results_done = 255;
            TakeResultItems();
            blank_picture = 0;
        }
        PadUpdateMenus();
        menu_picture_draw_list = results_draw_lists[menu_picture];
        ClearOTag(menu_picture_draw_list, 20);
        PacketPlaceSet(window_packet_buffers[menu_picture]);
        DrawListSet(menu_picture_draw_list);
        switch (results_state) {
        case SHOW_EXP:
            RunExpScreenLow();
            break;
        case LEAVE_EXP:
            RunExpScreenLow();
        case SHOW_ITEMS:
        case LEAVE_ITEMS:
            RunSpoilsScreenLow();
            break;
        case GET_DARK:
            SHADE_SCREEN(results_shade);
            USE_PAGE(part, 256, 256, FONT_PAGE(2));
            results_state = END;
            break;
        }
        results_picture_count++;
    }
}

/*
 * @routine main 80022DE4 InitBattleResults
 * WHAT IT DOES: Sets the start values of the screens after a battle.
 * HOW: Nothing was told of any member yet, the windows are outside, and the two pictures are set up. With
 * items the cursor starts at the row that takes all, without at the row that leaves.
 * Entry: nothing. Exit: nothing.
 */
void InitBattleResults(void)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */
    s32 i;

    results_first_picture_done = 0;
    menu_draw_flag = DRAW_FLAG_AT_START;
    StepExpGauges(0);
    new_materia_next = 0;
    new_materia_time = 0;
    for (i = 0; i < PARTY_SIZE; i++) {
        results_news_shown[i].level = experience_shown[i].level;
        results_news_shown[i].nextMateria = 0;
        results_news_shown[i].materiaTime = 0;
        results_news_shown[i].levelTime = 0;
        results_news_shown[i].nextLimit = 0;
        results_news_shown[i].limitTime = 0;
    }
    menu_slide = SLIDE_OUT;
    menu_picture = 0;
    results_state = SHOW_EXP;
    results_counting = 0;
    results_done = 0;
    menu_slide_speed = -3;
    MenuPicturesSetUp(menu_draw_envs, menu_display_envs);
    items_were_won = 0;
    menu_picture_draw_list = results_draw_lists[menu_picture];
    for (i = 0; i < ITEMS_WON; i++) {
        if (items_won[i].item != -1) {
            items_were_won = 1;
        }
    }
    SET_CURSOR(results_cursor, 0, items_were_won ? TAKE_ALL : LEAVE_REST, 1, 6, 0, 0, 1, 6, 0, 0, 0, 1, 0);
    SetDispMask(1);
    VSync(40);
}

/*
 * @routine main 80022FE0 TakeResultItems
 * WHAT IT DOES: Ends the screens after a battle.
 * HOW: Puts the taken items into the stock and shows the picture that is ready.
 * Entry: nothing. Exit: nothing.
 */
void TakeResultItems(void)
{
    TakeBattleItems();
    PutDispEnv(&menu_display_envs[menu_picture]);
    PutDrawEnv(&menu_draw_envs[menu_picture]);
}
