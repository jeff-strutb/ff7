/* The same code as menu/eqipmenu/materia_info.c, with the addresses of shopmenu (tools/clone.py). */
#include "ff7.h"
#define COLOUR_RED 2
#define COLOUR_GREEN 6
#define COLOUR_WHITE 7
typedef struct {
    /* 0x0 */ u8 id;
    /* 0x1 */ u8 amount;
} MateriaEffect;
typedef struct {
    /* 0x00 */ u8 level;
    /* 0x01 */ u8 levelCount;
    /* 0x04 */ s32 apToNext;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 statChanges[8];      /* strength, vitality, magic, magic defense, dexterity, luck, HP, MP */
    /* 0x1A */ MateriaEffect effects[51];
} MateriaInfo;
extern void DrawModeAdd(s32 drawInDisplay, s32 dither, s32 texturePage, RECT *textureWindow);
extern void DrawMenuTextLow(s32 x, s32 y, u8 *text, s32 colour);
extern void DrawMenuSignLow(s32 x, s32 y, s32 sign, s32 colour);
extern void DrawNumberZerosLow(s32 x, s32 y, s32 number, s32 digits, s32 colour);
#define TEXT_STATS 20
#ifdef JAPAN
#define MENU_TEXT_BYTES 16              /* the room of one text of the menu */
#define TRASH_TEXT_BYTES 16
#define STAT_FIGURE_TOP 152             /* the figures a materia changes: their first row */
#define SPELL_LEFT 0                    /* how far the names of magic and their hand stand further left */
#define ARROW_RIGHT 0                   /* how far the arrow behind them stands further right */
#define SUMMON_COLUMNS 2                /* names of summons in a row */
#define SUMMON_WRAP 2                   /* the cursor goes on in the next row */
#else
#define MENU_TEXT_BYTES 20
#define TRASH_TEXT_BYTES 36
#define STAT_FIGURE_TOP 154
#define SPELL_LEFT 3
#define ARROW_RIGHT 5
#define SUMMON_COLUMNS 1
#define SUMMON_WRAP 0
#endif
extern u8 shop_materia_texts[][MENU_TEXT_BYTES];
extern MateriaInfo *shop_materia_info;
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *text, s32 colour);
extern s32 GetAbsoluteValue(s32 number);
#define STAT_ROWS 8
#define FIRST_PERCENT 6                 /* HP and MP change by a part of themselves */
#define SIGN_PLUS 179
#define SIGN_PERCENT 211
#define SIGN_MINUS 225
s32 ShopIsNegative(s32 number);
#define NOTHING 255                     /* no accessory, or the number of an empty materia slot */
#define NO_MATERIA -1                   /* the word of an empty materia slot */
#define COLOUR_GREY 0
#define COLOUR_BLUE 5
#define TEXTS_MAGIC 0
#define TEXTS_SUMMONS 1
#define TEXTS_ENEMY_SKILLS 2
#define TEXTS_COMMANDS 5
#define TEXTS_BATTLE 8
#define TEXT_NAME 8
typedef struct {
    /* 0x00 */ u16 apSteps[4];          /* AP of the levels, in hundreds */
    /* 0x08 */ u8 unk08[4];
    /* 0x0C */ u8 element;
    /* 0x0D */ u8 materiaType;
    /* 0x0E */ u8 unk0E[6];
} Materia;
extern u8 materia_effect_kind;
extern Materia materia_records[];
extern u8 *GetKernelText(s32 kind, s32 number, s32 which);
extern u8 *GetMateriaName(s32 materia);
extern s32 GetMateriaColour(s32 materia);
extern void DrawAreaAdd(DRAWENV *env, RECT *clip);
extern void DrawRectFrameLow(RECT *frame);
extern void DrawMenuSpriteLow(s16 x, s16 y, s32 u, s32 v, s32 w, s32 h, s16 colour, s32 semiTrans);
extern void DrawNumberLow();
#define ENEMY_SKILL 44                  /* its AP are the skills learned, one bit each */
#define MASTER_COMMAND 48
#define MASTER_MAGIC 73
#define MASTER_SUMMON 90
#define ENEMY_SKILLS 24
#define FULL_AP 0xFFFFFF
#define TEXT_ABILITIES 2
#define TEXT_EQUIP_EFFECT 3
#define TEXT_AP 7
#define TEXT_TO_NEXT_LEVEL 8
#define TEXT_MASTER 9
#define TEXT_DEXTERITY 15
#define TEXT_COVER 16
#define TEXT_MAGIC 17
#define TEXT_LUCK 18
#define TEXT_STATS_ALONE 25             /* added to the number of a materia */
#define TEXT_HP_PLUS 28
#define TEXT_MP_PLUS 29
extern u8 element_names[][10];
extern s32 DrawMenuLetterLow(s32 x, s32 y, s32 colour, s32 letter);
extern void DrawShopMateriaDetailsLow(s32 materia, s32 scroll, DRAWENV *env);
#define EFFECT_ROWS 5
#define SKILL_ROWS 7
#define SKILL_COLUMNS 2
#define SKILL_SEEN(row, column, scroll) (((row) * 2 + (column) + (scroll) / 12 * 2) % ENEMY_SKILLS)
#define GIVES_MAGIC 1
#define GIVES_SUMMON 2
#define GIVES_COMMAND 3
#define GIVES_COMMANDS 19
void DrawShopMateriaBonusesLow(void);

/*
 * @routine shopmenu 801D01D8 DrawShopMateriaBonusesLow
 * WHAT IT DOES: Draws the list of figures the materia changes when it is worn.
 * HOW: Only figures that change get a row. A loss is red with a minus, a gain green with a plus. HP and MP
 *      get a percent sign.
 * Entry: shop_materia_info what the kernel told about the materia. Exit: nothing.
 */
void DrawShopMateriaBonusesLow(void)
{
    s32 i;
    s32 row;
    s32 colour;

    for (i = 0, row = 0; i < STAT_ROWS; i++) {
        if (shop_materia_info->statChanges[i] != 0) {
            if (ShopIsNegative(shop_materia_info->statChanges[i])) {
                DrawMenuSignLow(180, row * 11 + STAT_FIGURE_TOP, SIGN_MINUS, COLOUR_WHITE);
                colour = COLOUR_RED;
            } else {
                DrawMenuSignLow(180, row * 11 + STAT_FIGURE_TOP, SIGN_PLUS, COLOUR_WHITE);
                colour = COLOUR_GREEN;
            }
            DrawNumberZerosLow(188, row * 11 + STAT_FIGURE_TOP, GetAbsoluteValue(shop_materia_info->statChanges[i]), 2, colour);
#ifdef JAPAN
            DrawMenuSignsLow(120, row * 11 + 152, shop_materia_texts[i + TEXT_STATS], COLOUR_WHITE);
#else
            DrawModeAdd(0, 1, 31, NULL);
            DrawMenuTextLow(120, row * 11 + 152, shop_materia_texts[i + TEXT_STATS], COLOUR_WHITE);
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
 * @routine shopmenu 801D0340 DrawShopMateriaDetailsLow
 * WHAT IT DOES: Draws the window about one materia.
 * HOW: The kernel has worked the materia out before, in shop_materia_info, and materia_effect_kind says what kind of thing
 *      it gives. Master materia show only name and element. Enemy Skill shows the skills learned in a
 *      list that slides by itself, and a star for each of the 24. In the Japanese release the element is
 *      one letter of a text of the kernel and the labels are small letters.
 * Entry: the materia, how far the list of skills has slid, and the drawing area. Exit: nothing.
 */
void DrawShopMateriaDetailsLow(s32 materia, s32 scroll, DRAWENV *env)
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
            for (i = 0; i < shop_materia_info->levelCount; i++) {
                if (i < shop_materia_info->level) {
                    DrawMenuSpriteLow(i * 15 + 124, 99, 144, 32, 16, 16, colour, 0);
                } else {
                    DrawMenuSpriteLow(i * 15 + 124, 99, 144, 48, 16, 16, colour, 0);
                }
            }
            DrawNumberLow(150, 126, shop_materia_info->apToNext, 7, COLOUR_WHITE);
#ifdef JAPAN
            DrawMenuSignsLow(60, 126, shop_materia_texts[TEXT_TO_NEXT_LEVEL], COLOUR_BLUE);
            ap = (u32)materia >> 8;
            if (ap != FULL_AP) {
                DrawNumberLow(143, 114, ap, 8, COLOUR_WHITE);
            } else {
                DrawMenuSignsLow(150, 114, shop_materia_texts[TEXT_MASTER], COLOUR_WHITE);
            }
            DrawMenuSignsLow(124, 114, shop_materia_texts[TEXT_AP], COLOUR_BLUE);
            DrawMenuSignsLow(8, 140, shop_materia_texts[TEXT_ABILITIES], COLOUR_BLUE);
            DrawMenuSignsLow(112, 140, shop_materia_texts[TEXT_EQUIP_EFFECT], COLOUR_BLUE);
            DrawModeAdd(0, 1, 31, NULL);
#else
            ap = (u32)materia >> 8;
            if (ap != FULL_AP) {
                DrawNumberLow(143, 114, ap, 8, COLOUR_WHITE);
                DrawModeAdd(0, 1, 31, NULL);
            } else {
                DrawModeAdd(0, 1, 31, NULL);
                DrawMenuTextLow(150, 114, shop_materia_texts[TEXT_MASTER], COLOUR_WHITE);
            }
            DrawMenuTextLow(60, 126, shop_materia_texts[TEXT_TO_NEXT_LEVEL], COLOUR_BLUE);
            DrawMenuTextLow(112, 140, shop_materia_texts[TEXT_EQUIP_EFFECT], COLOUR_BLUE);
            DrawMenuTextLow(124, 114, shop_materia_texts[TEXT_AP], COLOUR_BLUE);
            DrawMenuTextLow(8, 140, shop_materia_texts[TEXT_ABILITIES], COLOUR_BLUE);
            DrawMenuTextLow(112, 140, shop_materia_texts[TEXT_EQUIP_EFFECT], COLOUR_BLUE);
#endif
            switch (materia_effect_kind) {
            case GIVES_MAGIC:
                for (i = 0, row = 0; i < EFFECT_ROWS; i++) {
                    if (shop_materia_info->effects[i].id != NOTHING) {
                        colour = shop_materia_info->effects[i].amount ? COLOUR_WHITE : COLOUR_GREY;
                        DrawMenuTextLow(24, row * 12 + 152, GetKernelText(TEXTS_MAGIC, shop_materia_info->effects[i].id, TEXT_NAME), colour);
                        row++;
                    }
                }
                break;
            case GIVES_SUMMON:
                DrawMenuTextLow(20, 152, GetKernelText(TEXTS_SUMMONS, shop_materia_info->effects[0].id, TEXT_NAME), COLOUR_WHITE);
                break;
            case GIVES_COMMAND:
            case GIVES_COMMANDS:
                for (i = 0, row = 0; i < EFFECT_ROWS; i++) {
                    if (shop_materia_info->effects[i].id != NOTHING) {
                        colour = shop_materia_info->effects[i].amount ? COLOUR_WHITE : COLOUR_GREY;
                        DrawMenuTextLow(24, row * 12 + 152, GetKernelText(TEXTS_COMMANDS, shop_materia_info->effects[i].id, TEXT_NAME), colour);
                        row++;
                    }
                }
                break;
            default:
                switch (id) {
#ifdef JAPAN
                case 0:
                    DrawMenuSignsLow(18, 152, shop_materia_texts[TEXT_MP_PLUS], COLOUR_WHITE);
                    DrawNumberLow(60, 152, shop_materia_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
                case 1:
                    DrawMenuSignsLow(18, 152, shop_materia_texts[TEXT_HP_PLUS], COLOUR_WHITE);
                    DrawNumberLow(60, 152, shop_materia_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
                case 2:
                    DrawMenuSignsLow(18, 152, shop_materia_texts[TEXT_DEXTERITY], COLOUR_WHITE);
                    DrawNumberLow(52, 152, shop_materia_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
                case 3:
                    DrawMenuSignsLow(18, 152, shop_materia_texts[TEXT_MAGIC], COLOUR_WHITE);
                    DrawNumberLow(52, 152, shop_materia_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
                case 4:
                    DrawMenuSignsLow(18, 152, shop_materia_texts[TEXT_LUCK], COLOUR_WHITE);
                    DrawNumberLow(36, 152, shop_materia_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
                case 16:
                    DrawMenuSignsLow(18, 152, shop_materia_texts[TEXT_COVER], COLOUR_WHITE);
                    DrawNumberLow(44, 152, shop_materia_info->effects[0].amount, 3, COLOUR_GREEN);
                    break;
#else
                case 0:
                    DrawMenuTextLow(18, 152, shop_materia_texts[TEXT_MP_PLUS], COLOUR_WHITE);
                    DrawNumberZerosLow(84, 154, shop_materia_info->effects[0].amount, 2, COLOUR_GREEN);
                    DrawMenuSignLow(76, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(98, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
                case 1:
                    DrawMenuTextLow(18, 152, shop_materia_texts[TEXT_HP_PLUS], COLOUR_WHITE);
                    DrawNumberZerosLow(84, 154, shop_materia_info->effects[0].amount, 2, COLOUR_GREEN);
                    DrawMenuSignLow(76, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(98, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
                case 2:
                    DrawMenuTextLow(18, 152, shop_materia_texts[TEXT_DEXTERITY], COLOUR_WHITE);
                    DrawNumberZerosLow(86, 154, shop_materia_info->effects[0].amount, 2, COLOUR_GREEN);
                    DrawMenuSignLow(78, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(100, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
                case 3:
                    DrawMenuTextLow(18, 152, shop_materia_texts[TEXT_MAGIC], COLOUR_WHITE);
                    DrawNumberZerosLow(68, 154, shop_materia_info->effects[0].amount, 2, COLOUR_GREEN);
                    DrawMenuSignLow(60, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(82, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
                case 4:
                    DrawMenuTextLow(18, 152, shop_materia_texts[TEXT_LUCK], COLOUR_WHITE);
                    DrawNumberZerosLow(60, 154, shop_materia_info->effects[0].amount, 2, COLOUR_GREEN);
                    DrawMenuSignLow(52, 154, SIGN_PLUS, COLOUR_WHITE);
                    DrawMenuSignLow(74, 154, SIGN_PERCENT, COLOUR_WHITE);
                    break;
                case 16:
                    DrawMenuTextLow(18, 152, shop_materia_texts[TEXT_COVER], COLOUR_WHITE);
                    DrawNumberZerosLow(68, 154, shop_materia_info->effects[0].amount, 3, COLOUR_GREEN);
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
                    DrawMenuSignsLow(18, 152, shop_materia_texts[id + TEXT_STATS_ALONE], COLOUR_WHITE);
                    break;
                default:
                    DrawMenuSignsLow(18, 152, GetMateriaName(id), COLOUR_WHITE);
                    break;
#else
                    DrawMenuTextLow(18, 152, shop_materia_texts[id + TEXT_STATS_ALONE], COLOUR_WHITE);
                    break;
                default:
                    DrawMenuTextLow(18, 152, GetMateriaName(id), COLOUR_WHITE);
                    break;
#endif
                }
                DrawModeAdd(0, 1, 31, NULL);
                break;
            }
            DrawShopMateriaBonusesLow();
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
