/* What the materia menu tells about one materia: name, stars, AP, abilities and what it does to the
 * figures of the one who wears it. */
#include "materia_menu.h"

#define STAT_ROWS 8
#define FIRST_PERCENT 6                 /* HP and MP change by a part of themselves */
#define EFFECT_ROWS 5
#define SKILL_ROWS 7
#define SKILL_COLUMNS 2

/* the skill at a place of the list, which goes round */
#define SKILL_SEEN(row, column, scroll) (((row) * 2 + (column) + (scroll) / 12 * 2) % ENEMY_SKILLS)

/* The kinds of materia_effect_kind. */
#define GIVES_MAGIC 1
#define GIVES_SUMMON 2
#define GIVES_COMMAND 3
#define GIVES_COMMANDS 19

/* The signs of the small letters. */
#define SIGN_PLUS 179
#define SIGN_PERCENT 211
#define SIGN_MINUS 225

#define WORD_BEFORE_USES 45             /* the word of the battle's texts in front of the uses of a summon: one letter */

/*
 * @routine eqipmenu 801D1BD4 NumberIsNegative
 * WHAT IT DOES: Tells whether a number is below 0.
 * HOW: One comparison.
 * Entry: the number. Exit: 1 if it is, else 0.
 */
s32 NumberIsNegative(s32 number)
{
    return number < 0;
}

/*
 * @routine eqipmenu 801D1BF4 DrawMateriaStatChangesLow
 * WHAT IT DOES: Draws the list of figures the materia changes when it is worn.
 * HOW: Only figures that change get a row. A loss is red with a minus, a gain green with a plus. HP and MP
 *      get a percent sign.
 * Entry: materia_shown_info what the kernel told about the materia. Exit: nothing.
 */
void DrawMateriaStatChangesLow(void)
{
    s32 i;
    s32 row;
    s32 colour;

    for (i = 0, row = 0; i < STAT_ROWS; i++) {
        if (materia_shown_info->statChanges[i] != 0) {
            if (NumberIsNegative(materia_shown_info->statChanges[i])) {
                DrawMenuSignLow(180, row * 11 + STAT_FIGURE_TOP, SIGN_MINUS, COLOUR_WHITE);
                colour = COLOUR_RED;
            } else {
                DrawMenuSignLow(180, row * 11 + STAT_FIGURE_TOP, SIGN_PLUS, COLOUR_WHITE);
                colour = COLOUR_GREEN;
            }
            DrawNumberZerosLow(188, row * 11 + STAT_FIGURE_TOP, GetAbsoluteValue(materia_shown_info->statChanges[i]), 2, colour);
#ifdef JAPAN
            DrawMenuSignsLow(120, row * 11 + 152, materia_menu_texts[i + TEXT_STATS], COLOUR_WHITE);
#else
            DrawModeAdd(0, 1, 31, NULL);
            DrawMenuTextLow(120, row * 11 + 152, materia_menu_texts[i + TEXT_STATS], COLOUR_WHITE);
#endif
            if (i >= FIRST_PERCENT) {
                DrawMenuSignLow(202, row * 11 + STAT_FIGURE_TOP, SIGN_PERCENT, COLOUR_WHITE);
            }
            row++;
        }
    }
    DrawModeAdd(0, 1, 31, NULL);
}

/*
 * @routine eqipmenu 801D1D5C DrawMateriaInfoLow
 * WHAT IT DOES: Draws the window about one materia.
 * HOW: The kernel has worked the materia out before, in materia_shown_info, and materia_effect_kind says what kind of thing
 *      it gives. Master materia show only name and element. Enemy Skill shows the skills learned in a
 *      list that slides by itself, and a star for each of the 24. In the Japanese release the element is
 *      one letter of a text of the kernel and the labels are small letters.
 * Entry: the materia, how far the list of skills has slid, and the drawing area. Exit: nothing.
 */
void DrawMateriaInfoLow(s32 materia, s32 scroll, DRAWENV *env)
{
    RECT area;
    s32 learned;
    s32 ap;
    s32 i;
    s32 row;
    s32 number;                         /* the element, later a column of the list */
    s32 id;
    s32 colour;
#ifdef JAPAN
    u8 *letters;                        /* one of two bytes for each element */
#endif

    id = materia & 0xFF;
    if (materia != NO_MATERIA) {
#ifdef JAPAN
        letters = GetKernelText(TEXTS_BATTLE, 11, TEXT_NAME);
        number = materia_records[id].element;
        if (number < 9) {
            DrawMenuLetterLow(38, 118, COLOUR_GREEN, letters[number * 2 + 1] << 8 | letters[number * 2]);
        }
        DrawMenuTextLow(30, 100, GetMateriaName(id), COLOUR_WHITE);
        colour = GetMateriaColour(id);
        DrawMenuSpriteLow(16, 100, 128, 32, 16, 16, colour, 0);
#else
        GetKernelText(TEXTS_BATTLE, 11, TEXT_NAME);
        number = materia_records[id].element;
        if (number < 9) {
            DrawMenuTextLow(24, 114, element_names[number], COLOUR_GREEN);
        }
        DrawMenuTextLow(24, 100, GetMateriaName(id), COLOUR_WHITE);
        colour = GetMateriaColour(id);
        DrawMenuSpriteLow(8, 99, 128, 32, 16, 16, colour, 0);
#endif
        if (id != MASTER_COMMAND && id != MASTER_MAGIC && id != MASTER_SUMMON && id != ENEMY_SKILL) {
            for (i = 0; i < materia_shown_info->levelCount; i++) {
                if (i < materia_shown_info->level) {
                    DrawMenuSpriteLow(i * 15 + 124, 99, 144, 32, 16, 16, colour, 0);
                } else {
                    DrawMenuSpriteLow(i * 15 + 124, 99, 144, 48, 16, 16, colour, 0);
                }
            }
            DrawNumberLow(150, 126, materia_shown_info->apToNext, 7, COLOUR_WHITE);
#ifdef JAPAN
            DrawMenuSignsLow(60, 126, materia_menu_texts[TEXT_TO_NEXT_LEVEL], COLOUR_BLUE);
            ap = (u32)materia >> 8;
            if (ap != FULL_AP) {
                DrawNumberLow(143, 114, ap, 8, COLOUR_WHITE);
            } else {
                DrawMenuSignsLow(150, 114, materia_menu_texts[TEXT_MASTER], COLOUR_WHITE);
            }
            DrawMenuSignsLow(124, 114, materia_menu_texts[TEXT_AP], COLOUR_BLUE);
            DrawMenuSignsLow(8, 140, materia_menu_texts[TEXT_ABILITIES], COLOUR_BLUE);
            DrawMenuSignsLow(112, 140, materia_menu_texts[TEXT_EQUIP_EFFECT], COLOUR_BLUE);
            DrawModeAdd(0, 1, 31, NULL);
#else
            ap = (u32)materia >> 8;
            if (ap != FULL_AP) {
                DrawNumberLow(143, 114, ap, 8, COLOUR_WHITE);
                DrawModeAdd(0, 1, 31, NULL);
            } else {
                DrawModeAdd(0, 1, 31, NULL);
                DrawMenuTextLow(150, 114, materia_menu_texts[TEXT_MASTER], COLOUR_WHITE);
            }
            DrawMenuTextLow(60, 126, materia_menu_texts[TEXT_TO_NEXT_LEVEL], COLOUR_BLUE);
            DrawMenuTextLow(112, 140, materia_menu_texts[TEXT_EQUIP_EFFECT], COLOUR_BLUE);
            DrawMenuTextLow(124, 114, materia_menu_texts[TEXT_AP], COLOUR_BLUE);
            DrawMenuTextLow(8, 140, materia_menu_texts[TEXT_ABILITIES], COLOUR_BLUE);
            DrawMenuTextLow(112, 140, materia_menu_texts[TEXT_EQUIP_EFFECT], COLOUR_BLUE);
#endif
            switch (materia_effect_kind) {
            case GIVES_MAGIC:
                for (i = 0, row = 0; i < EFFECT_ROWS; i++) {
                    if (materia_shown_info->effects[i].id != NOTHING) {
                        colour = materia_shown_info->effects[i].amount ? COLOUR_WHITE : COLOUR_GREY;
                        DrawMenuTextLow(24, row * 12 + 152, GetKernelText(TEXTS_MAGIC, materia_shown_info->effects[i].id, TEXT_NAME), colour);
                        row++;
                    }
                }
                break;
            case GIVES_SUMMON:
                DrawMenuTextLow(20, 152, GetKernelText(TEXTS_SUMMONS, materia_shown_info->effects[0].id, TEXT_NAME), COLOUR_WHITE);
                break;
            case GIVES_COMMAND:
            case GIVES_COMMANDS:
                for (i = 0, row = 0; i < EFFECT_ROWS; i++) {
                    if (materia_shown_info->effects[i].id != NOTHING) {
                        colour = materia_shown_info->effects[i].amount ? COLOUR_WHITE : COLOUR_GREY;
                        DrawMenuTextLow(24, row * 12 + 152, GetKernelText(TEXTS_COMMANDS, materia_shown_info->effects[i].id, TEXT_NAME), colour);
                        row++;
                    }
                }
                break;
            default:
                switch (id) {
#ifdef JAPAN
                case 0:
                    DrawMenuSignsLow(18, 152, materia_menu_texts[TEXT_MP_PLUS], COLOUR_WHITE);
                    DrawNumberLow(60, 152, materia_shown_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
                case 1:
                    DrawMenuSignsLow(18, 152, materia_menu_texts[TEXT_HP_PLUS], COLOUR_WHITE);
                    DrawNumberLow(60, 152, materia_shown_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
                case 2:
                    DrawMenuSignsLow(18, 152, materia_menu_texts[TEXT_DEXTERITY], COLOUR_WHITE);
                    DrawNumberLow(52, 152, materia_shown_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
                case 3:
                    DrawMenuSignsLow(18, 152, materia_menu_texts[TEXT_MAGIC], COLOUR_WHITE);
                    DrawNumberLow(52, 152, materia_shown_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
                case 4:
                    DrawMenuSignsLow(18, 152, materia_menu_texts[TEXT_LUCK], COLOUR_WHITE);
                    DrawNumberLow(36, 152, materia_shown_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
                case 16:
                    DrawMenuSignsLow(18, 152, materia_menu_texts[TEXT_COVER], COLOUR_WHITE);
                    DrawNumberLow(44, 152, materia_shown_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
#else
                case 0:
                    DrawMenuTextLow(18, 152, materia_menu_texts[TEXT_MP_PLUS], COLOUR_WHITE);
                    DrawNumberZerosLow(84, 154, materia_shown_info->effects[0].amount, 2, COLOUR_GREEN);
                    DrawMenuSignLow(76, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(98, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
                case 1:
                    DrawMenuTextLow(18, 152, materia_menu_texts[TEXT_HP_PLUS], COLOUR_WHITE);
                    DrawNumberZerosLow(84, 154, materia_shown_info->effects[0].amount, 2, COLOUR_GREEN);
                    DrawMenuSignLow(76, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(98, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
                case 2:
                    DrawMenuTextLow(18, 152, materia_menu_texts[TEXT_DEXTERITY], COLOUR_WHITE);
                    DrawNumberZerosLow(86, 154, materia_shown_info->effects[0].amount, 2, COLOUR_GREEN);
                    DrawMenuSignLow(78, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(100, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
                case 3:
                    DrawMenuTextLow(18, 152, materia_menu_texts[TEXT_MAGIC], COLOUR_WHITE);
                    DrawNumberZerosLow(68, 154, materia_shown_info->effects[0].amount, 2, COLOUR_GREEN);
                    DrawMenuSignLow(60, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(82, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
                case 4:
                    DrawMenuTextLow(18, 152, materia_menu_texts[TEXT_LUCK], COLOUR_WHITE);
                    DrawNumberZerosLow(60, 154, materia_shown_info->effects[0].amount, 2, COLOUR_GREEN);
                    DrawMenuSignLow(52, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(74, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
                case 16:
                    DrawMenuTextLow(18, 152, materia_menu_texts[TEXT_COVER], COLOUR_WHITE);
                    DrawNumberZerosLow(68, 154, materia_shown_info->effects[0].amount, 3, COLOUR_GREEN);
                    DrawMenuSignLow(61, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(89, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
#endif
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
#ifdef JAPAN
                    DrawMenuSignsLow(18, 152, materia_menu_texts[id + TEXT_STATS_ALONE], COLOUR_WHITE);
                    break;
                default:
                    DrawMenuSignsLow(18, 152, GetMateriaName(id), COLOUR_WHITE);
                    break;
#else
                    DrawMenuTextLow(18, 152, materia_menu_texts[id + TEXT_STATS_ALONE], COLOUR_WHITE);
                    break;
                default:
                    DrawMenuTextLow(18, 152, GetMateriaName(id), COLOUR_WHITE);
                    break;
#endif
                }
                DrawModeAdd(0, 1, 31, NULL);
                break;
            }
            DrawMateriaStatChangesLow();
        } else {
            switch (id) {
            case ENEMY_SKILL:
                DrawModeAdd(0, 1, 31, NULL);
                area.x = 0;
                area.y = 5;
                area.w = 364;
                area.h = 219;
                DrawAreaAdd(env, &area);
                learned = materia >> 8;
                for (i = 0; i < SKILL_ROWS; i++) {
                    for (number = 0; number < SKILL_COLUMNS; number++) {
                        if (learned >> SKILL_SEEN(i, number, scroll) & 1) {
                            DrawMenuTextLow(number ? 122 : 29, i * 12 + 144 - scroll % 12,
                                          GetKernelText(TEXTS_ENEMY_SKILLS, SKILL_SEEN(i, number, scroll), TEXT_NAME), COLOUR_WHITE);
                        }
                    }
                }
                area.x = 24;
                area.y = 143;
                area.w = 180;
                area.h = 73;
                DrawAreaAdd(env, &area);
                area.x = 24;
                area.y = 142;
                area.w = 180;
                area.h = 75;
                DrawRectFrameLow(&area);
                for (i = 0; i < ENEMY_SKILLS; i++) {
                    if (learned >> i & 1) {
                        DrawMenuSpriteLow(i % 12 * 15 + 24, i / 12 * 13 + 115, 144, 32, 16, 16, colour, 0);
                    } else {
                        DrawMenuSpriteLow(i % 12 * 15 + 24, i / 12 * 13 + 115, 144, 48, 16, 16, colour, 0);
                    }
                }
                DrawModeAdd(0, 1, 31, NULL);
                break;
            case MASTER_MAGIC:
            case MASTER_SUMMON:
                break;
            }
        }
    }
}

/*
 * @routine eqipmenu 801D26A4 DrawAbilityCostLow
 * WHAT IT DOES: Draws the box beside a list of spells: MP cost, MP left, and how often All and Quadra
 *               Magic can be used with the spell under the cursor.
 * HOW: 255 uses are drawn as the sign for without end. Enemy skills know neither. In the Japanese release
 *      signs of the menus' picture stand for the two materia, for summons a letter from the kernel's texts.
 * Entry: the place, the line in the list, the member, and 0 magic, 1 summons, 2 enemy skills.
 * Exit: nothing.
 */
void DrawAbilityCostLow(s32 x, s32 y, s32 index, s32 member, s32 kind)
{
    SpellLine *lines;

    x += 12;
    DrawMenuSpriteLow(x + 3, y, 0, 16, 40, 16, 1, 0);
    switch (kind) {
    case 0:
        lines = memberBattleRecords[member].spells;
        if (lines[index].id != NOTHING && lines[index].uses != 0) {
#ifdef JAPAN
            DrawMenuSpriteLow(x + 11, y + 42, 120, 16, 8, 10, COLOUR_WHITE, 0);
#else
            DrawModeAdd(0, 1, 63, NULL);
            DrawMenuTextLow(x - 5, y + 39, GetKernelText(TEXTS_COMMANDS, 14, TEXT_NAME), COLOUR_WHITE);
#endif
        }
        break;
    case 1:
        lines = &memberBattleRecords[member].spells[FIRST_SUMMON];
#ifdef JAPAN
        if (lines[index].id != NOTHING && lines[index].uses != 0) {
            DrawMenuSignsLow(x + 3, y + 42, GetKernelText(TEXTS_BATTLE, WORD_BEFORE_USES, TEXT_NAME), COLOUR_WHITE);
        }
#endif
        break;
    case 2:
        lines = &memberBattleRecords[member].spells[FIRST_ENEMY_SKILL];
        break;
    }
    if (lines[index].id != NOTHING) {
        if (kind != 2) {
            if (lines[index].quadraUses != 0) {
#ifndef JAPAN
                DrawModeAdd(0, 1, 63, NULL);
                DrawMenuTextLow(x - 5, y + 28, GetKernelText(TEXTS_COMMANDS, 15, TEXT_NAME), COLOUR_WHITE);
#endif
                if (lines[index].quadraUses != 255) {
                    DrawNumberLow(x + 19, y + 30, lines[index].quadraUses, 2, COLOUR_WHITE, 0);
                } else {
                    DrawMenuSpriteLow(x + 19, y + 30, 144, 96, 16, 8, 6, 0);
                }
                DrawMenuSpriteLow(x + 35, y + 30, 120, 8, 8, 8, 7, 0);
#ifdef JAPAN
                DrawMenuSpriteLow(x + 11, y + 30, 112, 16, 8, 10, COLOUR_WHITE, 0);
#endif
            }
            if (lines[index].uses != 0) {
                if (lines[index].uses != 255) {
                    DrawNumberLow(x + 19, y + 42, lines[index].uses, 2, COLOUR_WHITE, 0);
                } else {
                    DrawMenuSpriteLow(x + 19, y + 42, 144, 96, 16, 8, 6, 0);
                }
                DrawMenuSpriteLow(x + 35, y + 42, 120, 8, 8, 8, 7, 0);
            }
        }
        DrawNumberLow(x, y + 18, lines[index].mpCost, 3, COLOUR_WHITE);
    }
    DrawNumberLow(x + 25, y + 18, memberBattleRecords[member].mp, 3, COLOUR_WHITE);
    DrawMenuSpriteLow(x + 21, y + 18, 216, 0, 4, 8, 1, 0);
}
