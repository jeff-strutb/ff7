/* What the menu programs share: the saved game, the kernel's tables of equipment and materia, the
 * records of cursors and scroll bars, and the kernel's routines that draw and move them. */
#ifndef MENU_H
#define MENU_H

#include "ff7.h"

#define PARTY_SIZE 3
#define NOBODY 255                      /* an empty place in the party */
#define NOTHING 255                     /* no accessory, or the number of an empty materia slot */
#define NO_MATERIA -1                   /* the word of an empty materia slot */
#define NO_ITEM 0xFFFF
#define ITEM_KINDS 320                  /* places in the stock of items */
#define MATERIA_PLACES 200              /* places in the stock of materia */
#define EQUIPMENT_SLOTS 8

/* Numbers of items: weapons, armor and accessories come after the usual ones. */
#define FIRST_WEAPON 128
#define FIRST_ARMOR 256
#define FIRST_ACCESSORY 288
#define ITEM_NUMBER 0x1FF               /* the low bits of a stock word; the count lies above */
#define ONE_ITEM 0x200

/* The buttons as the menus read them. */
#define BUTTON_L2 0x1
#define BUTTON_R2 0x2
#define BUTTON_L1 0x4
#define BUTTON_R1 0x8
#define BUTTON_TRIANGLE 0x10
#define BUTTON_CIRCLE 0x20
#define BUTTON_CROSS 0x40
#define BUTTON_SQUARE 0x80
#define BUTTON_UP 0x1000
#define BUTTON_RIGHT 0x2000
#define BUTTON_DOWN 0x4000
#define BUTTON_LEFT 0x8000

/* Colours of texts and numbers. */
#define COLOUR_GREY 0
#define COLOUR_RED 2
#define COLOUR_BLUE 5
#define COLOUR_GREEN 6
#define COLOUR_WHITE 7

/* Sounds. */
#define SOUND_CURSOR 1
#define SOUND_WRONG 3
#define SOUND_BACK 4
#define SOUND_EQUIP 447

/* Kinds of the kernel's texts, and which of the two texts of a thing. */
#define TEXTS_MAGIC 0
#define TEXTS_SUMMONS 1
#define TEXTS_ENEMY_SKILLS 2
#define TEXTS_ITEMS 4
#define TEXTS_COMMANDS 5
#define TEXTS_BATTLE 8
#define TEXTS_MATERIA 13
#define TEXT_HELP 0
#define TEXT_NAME 8

/* One of the nine characters. A materia is one word: its number in the low byte, its AP above. */
typedef struct {
    /* 0x00 */ u8 character;
    /* 0x01 */ u8 level;
    /* 0x02 */ u8 strength;
    /* 0x03 */ u8 vitality;
    /* 0x04 */ u8 magic;
    /* 0x05 */ u8 spirit;
    /* 0x06 */ u8 dexterity;
    /* 0x07 */ u8 luck;
    /* 0x08 */ u8 strengthBonus;        /* won with Sources, like the next five */
    /* 0x09 */ u8 vitalityBonus;
    /* 0x0A */ u8 magicBonus;
    /* 0x0B */ u8 spiritBonus;
    /* 0x0C */ u8 dexterityBonus;
    /* 0x0D */ u8 luckBonus;
    /* 0x0E */ u8 limitLevel;
    /* 0x0F */ u8 limitGauge;
    /* 0x10 */ u8 name[12];
    /* 0x1C */ u8 weapon;
    /* 0x1D */ u8 armor;
    /* 0x1E */ u8 accessory;            /* 255: none */
    /* 0x1F */ u8 statusFlags;          /* 16 sadness, 32 fury */
    /* 0x20 */ u8 row;
    /* 0x21 */ u8 levelProgress;
    /* 0x22 */ u16 limitsLearned;
    /* 0x24 */ u16 kills;
    /* 0x26 */ u8 unk26[6];
    /* 0x2C */ u16 hp;
    /* 0x2E */ u16 baseHp;
    /* 0x30 */ u16 mp;
    /* 0x32 */ u16 baseMp;
    /* 0x34 */ u8 unk34[4];
    /* 0x38 */ u16 maxHp;
    /* 0x3A */ u16 maxMp;
    /* 0x3C */ s32 exp;
    /* 0x40 */ s32 weaponMateria[EQUIPMENT_SLOTS];
    /* 0x60 */ s32 armorMateria[EQUIPMENT_SLOTS];
    /* 0x80 */ s32 expToNext;
} SavedCharacter;                       /* 0x84 bytes */

/* The game as it is saved. */
typedef struct {
    /* 0x0000 */ u8 unk0000[0x54];
    /* 0x0054 */ SavedCharacter characterRecords[9];
    /* 0x04F8 */ u8 partyMembers[4];    /* 255 is an empty place */
    /* 0x04FC */ u16 itemStock[ITEM_KINDS];         /* number in the low nine bits, count above */
    /* 0x077C */ s32 materiaStock[MATERIA_PLACES];
    /* 0x0A9C */ u8 stolenMateria[0xE0];
    /* 0x0B7C */ u32 partyGil;
    /* 0x0B80 */ u32 playSeconds;
    /* 0x0B84 */ u8 countdownAndVars[0x28F];
    /* 0x0E13 */ u8 equipmentLockFlags; /* bit 0: the equipment cannot be changed now */
    /* 0x0E14 */ u8 unk0E14[0x292];
    /* 0x10A6 */ u16 availableCharacters;           /* one bit each */
    /* 0x10A8 */ u8 unk10A8[0x4C];
} SaveData;                             /* 0x10F4 bytes */

/* The three tables of equipment. */
typedef struct {
    /* 0x00 */ u8 targetFlags;
    /* 0x01 */ u8 unk01[3];
    /* 0x04 */ u8 attack;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 materiaGrowth;        /* 0 none, 1 normal, 2 double, 3 triple */
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 accuracy;
    /* 0x09 */ u8 unk09[5];
    /* 0x0E */ u16 wielders;            /* one bit for each character */
    /* 0x10 */ u8 unk10[12];
    /* 0x1C */ u8 materiaSlots[EQUIPMENT_SLOTS];
    /* 0x24 */ u8 unk24[6];
    /* 0x2A */ u16 restrictions;
} Weapon;                               /* 0x2C bytes */

typedef struct {
    /* 0x00 */ u8 unk00[2];
    /* 0x02 */ u8 defense;
    /* 0x03 */ u8 magicDefense;
    /* 0x04 */ u8 evade;
    /* 0x05 */ u8 magicEvade;
    /* 0x06 */ u8 unk06[3];
    /* 0x09 */ u8 materiaSlots[EQUIPMENT_SLOTS];
    /* 0x11 */ u8 materiaGrowth;
    /* 0x12 */ u16 wearers;
    /* 0x14 */ u8 unk14[14];
    /* 0x22 */ u16 restrictions;
} Armor;                                /* 0x24 bytes */

typedef struct {
    /* 0x00 */ u8 unk00[12];
    /* 0x0C */ u16 wearers;
    /* 0x0E */ u16 restrictions;
} Accessory;                            /* 0x10 bytes */

typedef struct {
    /* 0x00 */ u16 apSteps[4];          /* AP of the levels, in hundreds */
    /* 0x08 */ u8 unk08[4];
    /* 0x0C */ u8 element;
    /* 0x0D */ u8 materiaType;
    /* 0x0E */ u8 unk0E[6];
} Materia;                              /* 0x14 bytes */

/* Attack data. The first are magic, then summons, then enemy skills, as in Member.spells. */
typedef struct {
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ u16 mpCost;
    /* 0x06 */ u8 unk06[22];
} Attack;                               /* 0x1C bytes */

/* What a member of the party fights with, as the kernel works it out from the saved character. */
typedef struct {
    /* 0x0 */ u8 id;                    /* 255: an empty place */
    /* 0x1 */ u8 menu;                  /* what choosing it opens */
    /* 0x2 */ u8 targetFlags;
    /* 0x3 */ u8 lock;
    /* 0x4 */ u8 allUses;
    /* 0x5 */ u8 link;
} CommandLine;

typedef struct {
    /* 0x0 */ u8 id;                    /* 255: an empty place */
    /* 0x1 */ u8 mpCost;
    /* 0x2 */ u8 uses;                  /* 255: without end */
    /* 0x3 */ u8 quadraTimes;
    /* 0x4 */ u8 quadraUses;
    /* 0x5 */ u8 targetFlags;
    /* 0x6 */ u8 lock;
    /* 0x7 */ u8 link;
} SpellLine;

#define COMMAND_LINES 16
#define MAGIC_LINES 56                  /* the spells: first magic, then summons, then enemy skills */
#define SUMMON_LINES 16
#define ENEMY_SKILL_LINES 24
#define FIRST_SUMMON 56
#define FIRST_ENEMY_SKILL 72

typedef struct {
    /* 0x000 */ u8 expBonus;
    /* 0x001 */ u8 unk001;
    /* 0x002 */ u8 strength;
    /* 0x003 */ u8 vitality;
    /* 0x004 */ u8 magic;
    /* 0x005 */ u8 spirit;
    /* 0x006 */ u8 dexterity;
    /* 0x007 */ u8 luck;
    /* 0x008 */ u16 attack;
    /* 0x00A */ u16 defense;
    /* 0x00C */ u16 magicAttack;
    /* 0x00E */ u16 magicDefense;
    /* 0x010 */ s16 hp;
    /* 0x012 */ s16 maxHp;
    /* 0x014 */ s16 mp;
    /* 0x016 */ s16 maxMp;
    /* 0x018 */ u16 turnGauge;
    /* 0x01A */ u16 limitGauge;
    /* 0x01C */ u8 unk01C[5];
    /* 0x021 */ u8 commandColumns;      /* columns of the command window, four commands each */
    /* 0x022 */ u8 unk022[0x2A];
    /* 0x04C */ CommandLine commands[COMMAND_LINES];
    /* 0x0AC */ u8 unk0AC[0x5C];
    /* 0x108 */ SpellLine spells[96];
    /* 0x408 */ u8 unk408[0x38];
} Member;                               /* 0x440 bytes */

/* What the kernel tells about one materia. */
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
} MateriaInfo;                          /* 0x80 bytes */

/* A cursor in a list that may be longer than its window. */
typedef struct {
    /* 0x00 */ s16 firstColumn;
    /* 0x02 */ s16 firstRow;            /* of the list, the first row that is seen */
    /* 0x04 */ s16 totalColumns;
    /* 0x06 */ s16 totalRows;
    /* 0x08 */ s16 scrollState;         /* 0 at rest, 1 the list goes up, 2 it goes down */
    /* 0x0A */ s8 column;
    /* 0x0B */ s8 row;                  /* among those that are seen */
    /* 0x0C */ s8 visibleColumns;
    /* 0x0D */ s8 visibleRows;
    /* 0x0E */ s8 columnStep;
    /* 0x0F */ s8 rowStep;              /* how far the list is on its way to the next row */
    /* 0x10 */ s8 columnWrap;           /* 0 stops at the end, 1 goes round, 2 goes on in the next row */
    /* 0x11 */ s8 rowWrap;
} MenuCursor;                           /* 0x12 bytes */

typedef struct {
    /* 0x0 */ s16 visibleRows;
    /* 0x2 */ s16 totalRows;
    /* 0x4 */ s16 firstRow;
    /* 0x6 */ s16 x;
    /* 0x8 */ s16 y;
    /* 0xA */ s16 w;
    /* 0xC */ s16 h;
} ScrollBar;

/* The kernel's data. */
extern s32 characterRecordNumbers[];                /* the number of a character's record */
extern u16 menu_pad_pressed;                  /* buttons pressed now */
extern u16 menu_pad_repeated;                  /* the same, and again while they are held */
extern u16 menu_pad2_held;                  /* buttons held */
extern s32 materia_menu_is_open;
extern s32 menu_picture;                  /* which of the two pictures is drawn */
extern s32 menu_member;                  /* the member of the party a menu is opened for */
extern MateriaInfo *materia_info;         /* where the kernel tells about a materia */
extern s16 materia_menu_allowed;
extern u8 materia_effect_kind;                   /* what kind of thing the materia gives */
extern u8 materia_info_only;                   /* the kernel only tells, it does not apply the materia */
extern u8 materia_menu_visible;                   /* the materia menu can be opened */
extern DRAWENV menu_draw_envs[];
extern Attack attackRecords[];
extern Accessory accessoryRecords[];
extern Armor armorRecords[];
extern Materia materia_records[];
extern Weapon weaponTable[];
extern SaveData savedGame;
extern Member memberBattleRecords[];

/* The kernel's routines. */
extern u8 *GetKernelText(s32 kind, s32 number, s32 which);
extern void UpdatePartyWideBonuses(void);
extern void UpdateCharacterStats(u8 member);
extern void ApplyMateria(s32 materia);
extern void DrawPartyPortraitLow(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, s32 clut, s32 semiTrans);
extern void SetMenuRect(RECT *rect, s32 x, s32 y, s32 w, s32 h);
extern void DrawMenuWindowLow(RECT *window);
extern void DrawWindowHand(s32 x, s32 y);
extern u8 IsMenuMessageOpen(void);
extern void OpenMenuMessage(u8 *text, s32 colour);
extern void ComputeMemberStats(s32 member);
extern void DrawMemberSummaryLow(s32 x, s32 y, s32 member);
extern void SetMenuScreen(s32 screen);
extern u8 *GetMateriaName(s32 materia);
extern u8 *GetItemName(s32 item);
extern s32 GetMenuTransition(void);
extern void StartMenuTransition(s32 way, s32 screen);
extern void DrawMenuTitleLow(s32 picture);
extern void TakeItem(s32 item);
extern void AddItem(s32 item);
extern s32 AddMateria(s32 materia);
extern void ClearNewMateria(void);
extern void AddNewMateria(s32 materia);
extern u8 *GetArmorSlots(s32 member);
extern u8 *GetWeaponSlots(s32 member);
extern s32 GetMateriaColour(s32 materia);
extern void MenuCursorInit(MenuCursor *cursor, s32 column, s32 row, s32 visibleColumns, s32 visibleRows,
                          s32 firstColumn, s32 firstRow, s32 totalColumns, s32 totalRows, s32 columnStep,
                          s32 rowStep, s32 columnWrap, s32 rowWrap, s32 scrollState);
extern void MenuCursorMove(MenuCursor *cursor);
extern void PacketPlaceSet(void *pool);
extern void PacketPlaceKeep(void);
extern void PacketPlaceRestore(void);
extern void DrawModeAdd(s32 drawInDisplay, s32 dither, s32 texturePage, RECT *textureWindow);
extern void DrawAreaAdd(DRAWENV *env, RECT *clip);
extern void MarkMenuPart(s32 part);
extern s32 GetTextWidthLow(u8 *text);
extern void DrawMenuTextLow(s32 x, s32 y, u8 *text, s32 colour);
extern void DrawMenuSignLow(s32 x, s32 y, s32 sign, s32 colour);
extern void DrawRectFrameLow(RECT *frame);
extern void DrawScrollBarLow(ScrollBar *bar);
extern void DrawMenuSpriteLow(s16 x, s16 y, s32 u, s32 v, s32 w, s32 h, s16 colour, s32 semiTrans);
extern void DrawNumberLow();            /* x, y, number, digits, colour; some calls give one more */
extern void DrawNumberZerosLow(s32 x, s32 y, s32 number, s32 digits, s32 colour);

#endif
