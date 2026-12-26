/* What the files of the materia menu share. */
#ifndef MATERIA_MENU_H
#define MATERIA_MENU_H

#include "../menu.h"

/* Materia whose number the menu itself knows. */
#define ENEMY_SKILL 44                  /* its AP are the skills learned, one bit each */
#define MASTER_COMMAND 48
#define MASTER_MAGIC 73
#define MASTER_SUMMON 90

#define ENEMY_SKILLS 24
#define PACKET_POOL 0x3500              /* bytes for the lists of materia, for each of the two pictures */
#define FULL_AP 0xFFFFFF

/* What the menu is doing: materia_menu_step. */
#define STEP_ROWS 0                     /* check, or arrange, beside the names of weapon and armor */
#define STEP_SLOTS 1
#define STEP_LIST 3
#define STEP_COMMANDS 4
#define STEP_MAGIC 5
#define STEP_SUMMONS 6
#define STEP_ENEMY_SKILLS 7
#define STEP_ARRANGE 8
#define STEP_TRASH 9
#define STEP_TRASH_SURE 10
#define STEP_EXCHANGE 11

/* The cursors of materia_cursors have the numbers of their steps up to 10. */
#define CURSOR_SURE 10
#define CURSOR_EXCHANGE_LIST 11
#define CURSOR_EXCHANGE_SLOTS 12
#define CURSOR_EXCHANGE_ROWS 13

/* Texts of materia_menu_texts. */
#define TEXT_WEAPON 0
#define TEXT_ARMOR 1
#define TEXT_ABILITIES 2
#define TEXT_EQUIP_EFFECT 3
#define TEXT_CHECK 4
#define TEXT_ARRANGE 5
#define TEXT_AP 7
#define TEXT_TO_NEXT_LEVEL 8
#define TEXT_MASTER 9
#define TEXT_ARRANGE_ROWS 10
#define TEXT_DEXTERITY 15
#define TEXT_COVER 16
#define TEXT_MAGIC 17
#define TEXT_LUCK 18
#define TEXT_STATS 20
#define TEXT_STATS_ALONE 25             /* added to the number of a materia */
#define TEXT_HP_PLUS 28
#define TEXT_MP_PLUS 29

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

extern s32 exchange_is_open;
extern s32 materia_menu_step;
extern RECT ability_windows[];
extern s16 command_window_widths[];
extern RECT materia_menu_windows[];
extern s32 exchange_part;
extern s32 exchange_row;
extern s32 exchange_first;
extern s32 exchange_slide_step;
extern s32 exchange_slide_way;
extern s32 exchange_holds;
extern u8 element_names[][10];
extern u8 materia_trash_texts[][TRASH_TEXT_BYTES];
extern u8 materia_menu_texts[][MENU_TEXT_BYTES];
extern MateriaInfo *materia_shown_info;
extern s32 materia_record_number;
extern u8 materia_list_packets[][PACKET_POOL];
extern u8 materia_info_buffer[];
extern MenuCursor materia_cursors[];
extern s32 materia_member;
extern s32 materia_under_cursor;
extern s32 materia_menu_picture;
extern SavedCharacter *materia_menu_records;
extern CommandLine *materia_commands;
extern ScrollBar materia_scroll_bar;
extern s32 exchange_held_part;
extern s32 exchange_held_column;
extern s32 exchange_held_row;
extern s32 exchange_held_character;
extern u8 exchange_character_count;
extern u8 exchange_characters[];

extern s32 DrawMenuLetterLow(s32 x, s32 y, s32 colour, s32 letter);
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *text, s32 colour);
extern void PlayMateriaMenuSound(s32 sound);
extern s32 GetAbsoluteValue(s32 number);

extern void DrawMateriaInfoLow(s32 materia, s32 scroll, DRAWENV *env);
extern void DrawAbilityCostLow(s32 x, s32 y, s32 index, s32 member, s32 kind);
extern void SortMateriaStock(s32 order);
extern void MateriaMenuDrawNothing(void);
extern u8 *GetMateriaHelpText(s32 which, s32 number);
extern void DrawMemberCommandsLow(void);
extern void DrawMemberMagicListLow(Attack *attacks);
extern void DrawMemberSummonListLow(Attack *attacks);
extern void DrawMemberEnemySkillListLow(Attack *attacks);
extern void ClearUselessAll(void);
extern void DrawMateriaSlotsLow(s32 x, s32 y, u8 *slots, s32 *materia);
extern s32 DrawMateriaMenuCursorsLow(s32 frame);
extern s32 DrawMateriaHelpLow(void);
extern void DrawExchangeStockListLow(void);
extern s32 DrawMateriaMenuBodyLow(void);
extern void DrawMateriaMenuHeaderLow(void);
extern void OpenMateriaExchange(void);
extern void DrawMateriaExchangeLow(s32 frame);
extern s32 RunMateriaExchange(void);
extern void ModelOpen(s32 x, s32 y);

#endif
