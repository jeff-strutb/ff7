/* What the kernel's half of the menus works on: the saved game, the values of the party in battle, the
 * tables of equipment, cursors and gauges, and the small globals of the screens. */
#ifndef MENU_RECORDS_H
#define MENU_RECORDS_H

#include "ff7.h"

#define PARTY_SIZE 3
#define NOBODY 255                      /* an empty place in the party */
#define NOTHING 255                     /* no accessory */
#define NO_MATERIA -1                   /* the word of an empty materia slot */
#define NO_ITEM 0xFFFF                  /* the half word of an empty place in the stock of items */
#define ITEM_PLACES 320
#define MATERIA_PLACES 200
#define EQUIPMENT_SLOTS 8

/* Numbers of items: weapons, armour and accessories come after the usual ones. */
#define FIRST_WEAPON 128
#define FIRST_ARMOR 256
#define FIRST_ACCESSORY 288
#define ITEM_NUMBER 0x1FF               /* the low bits of a stock entry; the count lies above */
#define ITEM_COUNT_SHIFT 9
#define ONE_ITEM 0x200

/* The buttons as the menus read them. */
#define BUTTON_L2 0x1
#define BUTTON_R2 0x2
#define BUTTON_L1 0x4
#define BUTTON_R1 0x8
#define BUTTON_CIRCLE 0x20
#define BUTTON_CROSS 0x40
#define BUTTON_START 0x800
#define BUTTON_UP 0x1000
#define BUTTON_RIGHT 0x2000
#define BUTTON_DOWN 0x4000
#define BUTTON_LEFT 0x8000

/* Colours of texts and numbers. */
#define COLOUR_GREY 0
#define COLOUR_RED 2
#define COLOUR_PINK 3
#define COLOUR_YELLOW 6
#define COLOUR_WHITE 7

/* Sounds. */
#define SOUND_CURSOR 1
#define SOUND_WRONG 3
#define SOUND_BACK 4
#define SOUND_COUNTING_GIL 44
#define SOUND_COUNTING_EXP 45
#define SOUND_LEVEL_UP 384
#define SOUND_SAVE_MENU 451
#define SOUND_NEWS 481

/* Kinds of the kernel's texts, and which of the two texts of a thing. */
#define TEXT_LIMIT 3
#define TEXT_ITEM 4
#define TEXT_MENU 8
#define TEXT_MATERIA 13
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
    /* 0x1F */ u8 statusFlags;          /* SADNESS, FURY */
    /* 0x20 */ u8 row;                  /* bit 0: stands in front */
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

#define SADNESS 0x10
#define FURY 0x20

/* The game as it is saved. */
typedef struct {
    /* 0x0000 */ u8 unk0000[0x54];
    /* 0x0054 */ SavedCharacter characterRecords[9];
    /* 0x04F8 */ u8 partyMembers[4];
    /* 0x04FC */ u16 itemStock[ITEM_PLACES];
    /* 0x077C */ s32 materiaStock[MATERIA_PLACES];
    /* 0x0A9C */ u8 unk0A9C[0xE0];
    /* 0x0B7C */ u32 partyGil;
    /* 0x0B80 */ u32 playSeconds;
    /* 0x0B84 */ u8 unk0B84[0x3C];
    /* 0x0BC0 */ u8 visibleItemsLow;    /* the lines of the main menu, one bit each */
    /* 0x0BC1 */ u8 visibleItemsHigh;
    /* 0x0BC2 */ u8 lockedItemsLow;
    /* 0x0BC3 */ u8 lockedItemsHigh;
    /* 0x0BC4 */ u8 unk0BC4[0x2B];
    /* 0x0BEF */ u8 ownedMagicKinds;    /* 1: a summon was owned, 2: the materia with number 44 */
    /* 0x0BF0 */ u8 unk0BF0[0x223];
    /* 0x0E13 */ u8 equipmentLockFlags; /* bit 0: neither equipment nor order can be changed now */
    /* 0x0E14 */ u8 unk0E14[0x292];
    /* 0x10A6 */ u16 availableCharacters;
    /* 0x10A8 */ u8 unk10A8[0x30];
    /* 0x10D8 */ u8 battleSpeed;
    /* 0x10D9 */ u8 battleMessageSpeed;
    /* 0x10DA */ u16 optionFlags;
    /* 0x10DC */ u8 buttons[16];
    /* 0x10EC */ u8 fieldMessageSpeed;
    /* 0x10ED */ u8 unk10ED[7];
} SaveData;                             /* 0x10F4 bytes */

/* The tables of equipment. */
typedef struct {
    /* 0x00 */ u8 targetFlags;
    /* 0x01 */ u8 unk01[3];
    /* 0x04 */ u8 attack;
    /* 0x05 */ u8 attackStatus;         /* the bit of a state, above 64 none */
    /* 0x06 */ u8 materiaGrowth;
    /* 0x07 */ u8 unk07[7];
    /* 0x0E */ u16 wielders;
    /* 0x10 */ u16 elements;
    /* 0x12 */ u8 unk12[2];
    /* 0x14 */ u8 statKinds[4];
    /* 0x18 */ u8 statAmounts[4];
    /* 0x1C */ u8 materiaSlots[EQUIPMENT_SLOTS];
    /* 0x24 */ u8 unk24[6];
    /* 0x2A */ u16 restrictions;
} Weapon;                               /* 0x2C bytes */

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 elementEffect;        /* 0 absorbs, 1 nullifies, 2 halves */
    /* 0x02 */ u8 defense;
    /* 0x03 */ u8 unk03[3];
    /* 0x06 */ u8 resistedStatus;       /* the bit of a state, above 64 none */
    /* 0x07 */ u8 unk07[2];
    /* 0x09 */ u8 materiaSlots[EQUIPMENT_SLOTS];
    /* 0x11 */ u8 materiaGrowth;
    /* 0x12 */ u16 wearers;
    /* 0x14 */ u16 elements;
    /* 0x16 */ u8 unk16[2];
    /* 0x18 */ u8 statKinds[4];
    /* 0x1C */ u8 statAmounts[4];
    /* 0x20 */ u16 restrictions;
    /* 0x22 */ u8 unk22[2];
} Armor;                                /* 0x24 bytes */

typedef struct {
    /* 0x00 */ u8 statKinds[2];
    /* 0x02 */ u8 statAmounts[2];
    /* 0x04 */ u8 elementEffect;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u16 elements;
    /* 0x08 */ s32 resistedStatuses;
    /* 0x0C */ u16 wearers;
    /* 0x0E */ u16 restrictions;
} Accessory;                            /* 0x10 bytes */

/* Where an item may be sold, and used. It is a part of the item's record. */
typedef struct {
    /* 0x00 */ u16 restrictions;
    /* 0x02 */ u8 unk02[0x1A];
} ItemUse;                              /* 0x1C bytes */

typedef struct {
    /* 0x00 */ u16 apSteps[4];
    /* 0x08 */ u8 unk08[4];
    /* 0x0C */ u8 element;
    /* 0x0D */ u8 materiaType;          /* the low half says what kind it is */
    /* 0x0E */ u8 unk0E[6];
} Materia;                              /* 0x14 bytes */

/* What a member of the party fights with, as it is worked out from the saved character. */
typedef struct {
    /* 0x000 */ u8 unk000[2];
    /* 0x002 */ u8 strength;
    /* 0x003 */ u8 vitality;
    /* 0x004 */ u8 magic;
    /* 0x005 */ u8 spirit;
    /* 0x006 */ u8 dexterity;
    /* 0x007 */ u8 luck;
    /* 0x008 */ u8 unk008[8];
    /* 0x010 */ s16 hp;
    /* 0x012 */ s16 maxHp;
    /* 0x014 */ s16 mp;
    /* 0x016 */ s16 maxMp;
    /* 0x018 */ u8 unk018[0x24];
    /* 0x03C */ u16 attackElements;
    /* 0x03E */ u16 halvedElements;
    /* 0x040 */ u16 nullifiedElements;
    /* 0x042 */ u16 absorbedElements;
    /* 0x044 */ s32 attackStatuses;
    /* 0x048 */ s32 resistedStatuses;
    /* 0x04C */ u8 unk04C[0x3BC];
    /* 0x408 */ u8 weapon[0x2C];        /* a copy of the weapon's record */
    /* 0x434 */ u8 unk434[0xC];
} Member;                               /* 0x440 bytes */

/* A place in the member's record that is reached by an address of its own. */
typedef struct {
    /* 0x000 */ Weapon weapon;
    /* 0x02C */ u8 unk02C[0x414];
} MemberWeapon;                         /* 0x440 bytes */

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
    /* 0x11 */ s8 rowWrap;              /* 0 scrolls at the end, 1 and 2 go round */
} MenuCursor;                           /* 0x12 bytes */

/* A bar of the menus: how much there is, and how much is shown. */
typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ s16 value;
    /* 0x0A */ s16 most;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 shown;
    /* 0x10 */ u8 r;
    /* 0x11 */ u8 g;
    /* 0x12 */ u8 b;
} Gauge;                                /* 0x14 bytes */

/* What the screen after a battle shows of a member. */
typedef struct {
    /* 0x0 */ s32 expToNext;
    /* 0x4 */ s32 exp;
    /* 0x8 */ u8 gaugeWidth;
    /* 0x9 */ u8 level;                 /* 0: the member gets nothing */
    /* 0xA */ u16 limitsLearned;        /* one bit each */
} ExpShown;                             /* 0xC bytes */

/* What the same screen has told of a member so far. The times run down to 0. */
typedef struct {
    /* 0x0 */ u8 level;
    /* 0x1 */ u8 nextMateria;           /* the slot that is looked at next */
    /* 0x2 */ u8 materiaTime;
    /* 0x3 */ u8 levelTime;
    /* 0x4 */ u8 nextLimit;
    /* 0x5 */ u8 limitTime;
} NewsShown;                            /* 0x6 bytes */

typedef struct {
    /* 0x0 */ s16 item;                 /* -1: none */
    /* 0x2 */ s16 count;
    /* 0x4 */ u16 isTaken;
} WonItem;                              /* 0x6 bytes */

/* The kernel's data. */
extern s32 characterRecordNumbers[];                /* the number of a character's record */
extern u8 main_menu_titles[][12];             /* the lines of the main menu, each also the title of its screen */
extern s32 last_menu_screen;                  /* the last screen */
extern s32 menu_screen;                  /* the screen that is open */
extern s16 results_state;                  /* where the screens after a battle are */
extern u8 results_counting;                   /* EXP and AP are being counted */
extern s32 menu_program_place;                  /* where the menu programs are loaded */
extern s32 menu_title_height;                  /* the height of the title's window */
extern s32 menu_transition;                  /* the change from screen to screen */
extern s32 items_were_won;                  /* the battle left items */
extern u32 *menu_picture_draw_list;                 /* the drawing list of the frame */
extern s16 menu_slide;                  /* how far the windows are on their way */
extern s16 results_shade;                  /* how dark the screen is */
extern s16 results_first_picture_done;                  /* the first picture is done */
extern u8 results_exp_left;
extern u8 new_materia_count;                   /* pieces of materia born after the battle */
extern u8 new_materia_shown;                   /* the one that is shown */
extern u8 new_materia_next;                   /* how many were shown */
extern u8 new_materia_time;                   /* how long the box stays */
extern s32 title_return_step;
extern s32 last_menu_title;                  /* the title before */
extern s32 menu_transition_step;
extern u16 visible_menu_items;                  /* the lines of the main menu that are there */
extern u16 locked_menu_items;                  /* and those that cannot be chosen */
extern s32 menu_picture;                  /* which of the two pictures is drawn */
extern s32 main_menu_cursor;                  /* which cursor of the main menu moves */
extern s32 menu_member;                  /* the member a menu is opened for */
extern s32 order_member_picked;                  /* one member is picked for the change of places */
extern s32 party_limits_stale;                  /* the limit breaks in memory are not those of the party */
extern s32 menu_title;                  /* the title */
extern u8 results_done;
extern s32 main_menu_state;                  /* where the main menu is */
extern u8 results_picture_count;                   /* counts the pictures */
extern s16 menu_slide_speed;                  /* the windows' speed */
extern s16 results_shade_speed;                  /* how fast the screen gets darker */
extern s32 order_picked_member;                  /* the member that is picked */
extern u8 materia_menu_visible;                   /* the materia menu can be opened */
extern TILE shade_tiles[];
extern DRAWENV menu_draw_envs[];
extern DISPENV menu_display_envs[];
extern u8 party_palettes[][0x200];          /* the palettes of the party's portraits */
extern Accessory accessoryRecords[];
extern Armor armorRecords[];
extern ItemUse item_restrictions[];
extern Materia materia_records[];
extern Weapon weaponTable[];
extern MenuCursor main_menu_cursors[];         /* the main menu's: its lines, the members, their places */
extern SaveData savedGame;
extern SavedCharacter character_records[];     /* these are parts of the saved game too */
extern u8 party_members[];
extern s32 party_gil[];
extern u32 play_seconds;
extern u8 visible_menu_items_low[];
extern u8 visible_menu_items_high;
extern Member memberBattleRecords[];

/* Sony's library. */
extern s32 VSync(s32 mode);
extern s32 DrawSync(s32 mode);
extern s32 ResetGraph(s32 mode);
extern s32 GetGraphType(void);
extern void SetDispMask(s32 on);
extern void LoadImage(RECT *area, u8 *pixels);
extern void StoreImage(RECT *area, u8 *pixels);
extern void MoveImage(RECT *area, s32 x, s32 y);
extern void ClearOTag(u32 *list, s32 length);
extern void DrawOTag(u32 *list);
extern void PutDrawEnv(DRAWENV *env);
extern void PutDispEnv(DISPENV *env);
extern DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern void SetTile(TILE *tile);
extern void SetSemiTrans(void *packet, s32 on);
extern void AddPrim(u32 *list, void *packet);

/* The kernel's other routines. */
extern u8 *GetKernelText(s32 kind, s32 number, s32 which);
extern s32 StepExpGauges(s32 buttons);
extern void TakeBattleItems(void);
extern s32 GetCharacterLimitAttack(s32 character, s32 limit);
extern void UpdatePartyWideBonuses(void);
extern void UpdateCharacterStats(u8 member);
extern void PadStart(void);
extern void StartMenuTutorial(u8 *text);
extern s32 PadReadBoth(void);
extern void PadUpdateMenus(void);
extern void DrawPartyPortraitLow(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, s32 member, s32 seeThrough);
extern void SetMenuRect(RECT *rect, s32 x, s32 y, s32 w, s32 h);
extern void DrawMenuWindowLow(RECT *window);
extern void DrawWindowHand(s32 x, s32 y);
extern void SetMenuMessagePlace(s32 on, s32 x, s32 y);
extern void DrawMenuMessageLow(void);
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *signs, s32 colour);
extern void DrawGaugeLow(Gauge *gauge);
extern void DrawShadedBarLow(s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
extern void DrawMenuSpriteLow(s16 x, s16 y, s32 u, s32 v, s32 w, s32 h, s16 colour, s32 seeThrough);
extern void DrawNumberLow(s32 x, s32 y, s32 number, s32 digits, s32 colour);
extern void DrawNumberZerosLow(s32 x, s32 y, s32 number, s32 digits, s32 colour);
extern void RunSoundCommand(void);
extern void DiscRead(s32 sector, s32 size, void *to, void (*done)(void));
extern void DiscReadWait(s32 sector, s32 size, void *to, void (*done)(void));
extern s32 DiscStep(void);

/* The routines of these files. */
extern void SoundPlayInMenu(u16 sound);
extern void SoundPlayFirstChannel(u16 sound);
extern void SoundPlaySecondChannel(u16 sound);
extern void ComputeMemberStats(s32 member);
extern void DrawMemberSummaryLow(s32 x, s32 y, s32 member);
extern void MenuPicturesSetUp(DRAWENV *draw, DISPENV *show);
extern void MenuProgramLoad(s32 program);
extern void SetMenuScreen(s32 screen);
extern u8 *GetMateriaName(s32 materia);
extern void TakeResultItems(void);
extern void CloseMainMenu(void);
extern void MainMenuShowLastPicture(void);
extern s32 GetMenuTransition(void);
extern void StartMenuTransition(s32 way, s32 screen);
extern Armor *GetArmorRecord(s32 number);
extern Accessory *GetAccessoryRecord(s32 number);
extern void AllPalettesStore(u8 *to);
extern void AllPalettesLoad(u8 *from);
extern void PartyPalettesLoad(u8 *from);
extern void PartyPalettesStore(u8 *to);
extern s32 GetMateriaColour(s32 materia);
extern void UpdatePartyLimits(void);
extern void MenuCursorInit(MenuCursor *cursor, s32 column, s32 row, s32 visibleColumns, s32 visibleRows,
                          s32 firstColumn, s32 firstRow, s32 totalColumns, s32 totalRows, s32 columnStep,
                          s32 rowStep, s32 columnWrap, s32 rowWrap, s16 scrollState);
extern void MenuCursorMove(MenuCursor *cursor);
extern void PacketPlaceSet(void *packets);
extern void DrawListSet(u32 *list);
extern void DrawModeAdd(s32 toScreen, s32 dither, s32 page, RECT *part);
extern void DrawAreaAdd(DRAWENV *env, RECT *clip);
extern s32 GetTextWidthLow(u8 *text);
extern void DrawMenuTextLow(s32 x, s32 y, u8 *text, s32 colour);
extern void DrawMenuSignLow(s32 x, s32 y, s32 sign, s32 colour);

/* Records of the drawing library are filled whole. */
#define SET_XY(p, left, top) (p)->x0 = (left), (p)->y0 = (top)
#define SET_SIZE(p, wide, high) (p)->w = (wide), (p)->h = (high)
#define SET_RGB(p, red, green, blue) (p)->r0 = (red), (p)->g0 = (green), (p)->b0 = (blue)
#define SET_RECT(rect, left, top, width, height) \
    (rect).x = (left); \
    (rect).y = (top); \
    (rect).w = (width); \
    (rect).h = (height)

/* The page with the menus' letters and frames, 16 colours, by how it is blended. */
#define FONT_PAGE(blend) ((blend) << 5 | (256 & 0x100) >> 4 | (960 & 0x3FF) >> 6)
#define PORTRAIT_PAGE FONT_PAGE(1)

/* Says which page the packets hung in before take their pictures from, and which part of it repeats. */
#define USE_PAGE(part, width, height, page) \
    SET_RECT(part, 0, 0, width, height); \
    DrawModeAdd(0, 1, page, &(part))

/* The part of a picture that the menus draw in. */
#define CLIP_TO(area, picture, left, top, width, height) \
    SET_RECT(area, left, top, width, height); \
    DrawAreaAdd(&menu_draw_envs[picture], &(area))

/* Makes the whole screen darker by a tile that takes its colour away. */
#define SHADE_SCREEN(level) \
    SetTile(&shade_tiles[menu_picture]); \
    SetSemiTrans(&shade_tiles[menu_picture], 1); \
    SET_XY(&shade_tiles[menu_picture], 0, 0); \
    SET_SIZE(&shade_tiles[menu_picture], 384, 224); \
    SET_RGB(&shade_tiles[menu_picture], level, level, level); \
    AddPrim(menu_picture_draw_list, &shade_tiles[menu_picture])

/* Fills a cursor in place, as MenuCursorInit does. */
#define SET_CURSOR(cursor, atColumn, atRow, seenColumns, seenRows, startColumn, startRow, allColumns, allRows, \
                   stepColumn, stepRow, wrapColumn, wrapRow, scroll) \
    (cursor).column = (atColumn); \
    (cursor).row = (atRow); \
    (cursor).firstColumn = (startColumn); \
    (cursor).firstRow = (startRow); \
    (cursor).visibleColumns = (seenColumns); \
    (cursor).visibleRows = (seenRows); \
    (cursor).totalColumns = (allColumns); \
    (cursor).totalRows = (allRows); \
    (cursor).columnWrap = (wrapColumn); \
    (cursor).rowWrap = (wrapRow); \
    (cursor).columnStep = (stepColumn); \
    (cursor).rowStep = (stepRow); \
    (cursor).scrollState = (scroll)

#define SHOW_MENU_TEXT(text, x, y) DrawMenuTextLow(x, y, GetKernelText(TEXT_MENU, text, TEXT_NAME), COLOUR_WHITE)

#define SHOW_WINDOW(window, x, y, width, height) \
    SetMenuRect(&(window), x, y, width, height); \
    DrawMenuWindowLow(&(window))

#endif
