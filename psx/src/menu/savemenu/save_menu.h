/* The save screen and the load screen: their records, their data and the kernel's routines that menu.h
 * does not have. */
#ifndef SAVE_MENU_H
#define SAVE_MENU_H

#include "../menu.h"

#define SAVE_FILES 15                   /* the files a memory card can hold */
#define SAVE_SLOTS 2                    /* the two places for a memory card */
#define FILE_NUMBER 0xF                 /* a file by one number: its place on the card */
#define FILE_IN_SLOT_2 0x10             /* and this bit if it lies on the second card */

#define FILE_BYTES 0x2000               /* one block of a memory card */
#define FILE_HEADER_BYTES 0x200
#define FILE_TITLE_BYTES 64
#define PREVIEW_NAME_BYTES 16
#define PREVIEW_PLACE_BYTES 24
#define COLOUR_BYTES 12                 /* red, green and blue of a window's four corners */
#define CHECKED_BYTES 0x10F0            /* the checksum counts the saved game without itself */

#define PICTURES 2                      /* one is drawn while the other is shown */
#define LIST_PACKET_BYTES 0x5000        /* room for those of the list of files */

/* save_step and load_step: what the save and the load screen are doing. Some steps have the cursor of
 * their number. */
#define STEP_SLOT 0                     /* choosing the card */
#define STEP_FILE 1                     /* choosing the file */
#define STEP_CHECK 2                    /* the files are read one after the other */
#define STEP_CHECKED 3                  /* a short wait with the full bar */
#define STEP_COPY 4                     /* saving, or loading */
#define STEP_FORMAT 6                   /* the question if the card is to be formatted */
#define STEP_QUESTION 7                 /* save: are you sure; load: new game or continue */
#define STEPS 8

/* save_screen_state and load_screen_state: whether the screen is open. */
#define SCREEN_OPENS 0
#define SCREEN_OPEN 1
#define SCREEN_CLOSES 2
#define SCREEN_CLOSED -1
#define FADE_DARK 255                   /* what a step of the fade gives at its end */

/* Rows of the texts save_texts. */
#define TEXT_LOAD 0
#define TEXT_SELECT_SLOT 1
#define TEXT_SELECT_FILE 2
#define TEXT_SLOT_1 3
#define TEXT_SLOT_2 4
#define TEXT_LOADING 6
#define TEXT_SAVING 7
#define TEXT_EMPTY 8
#define TEXT_FILE 9
#define TEXT_CONTINUE 10
#define TEXT_OF_15 11
#define TEXT_CHECKING 12
#define TEXT_FIRST_NUMBER 13
#define TEXT_SAVED 28
#define TEXT_FILE_RUINED 31
#define TEXT_NEW_GAME 32
#define TEXT_ARE_YOU_SURE 33
#define TEXT_YES 34
#define TEXT_NO 35

/* Rows of the longer texts card_texts. */
#define TEXT_FORMATTED 3
#define TEXT_FORMAT_FAILED 4
#define TEXT_NOT_FORMATTED 5
#define TEXT_FORMAT_QUESTION 6
#define TEXT_NO_CARD 7                  /* the same words stand in two rows */
#define TEXT_NO_CARD_AGAIN 8
#define TEXT_NO_ROOM 11
#define TEXT_READ_FAILED 16

/* The frames of save_frames and load_frames: three for one file of the list, then one more. */
#define FRAME_FILE 2
#define FILE_FRAMES 3
#define FRAME_SAVE_LABEL 3              /* save_frames */
#define FRAME_CHOICE 3                  /* load_frames */

#define SOUND_CHECKED 2
#define SOUND_DONE 208
#define SIGN_COLON 213

/* What differs between the releases in both screens. A Japanese text is shorter, and the words beside the
 * hand are drawn with the smaller signs, so they stand at another place. */
#ifdef JAPAN
#define TEXT_LETTERS 34                 /* a row of save_texts */
#define CARD_TEXT_LETTERS 30            /* a row of card_texts */
#define DrawChoiceText DrawMenuSignsLow
#define SLOT_TEXT_X 8                   /* the slot's name in its window */
#define SLOT_TEXT_Y 6
#define FILE_LABEL_X 210                /* the word File and the number behind it */
#define FILE_NUMBER_X 252
#else
#define TEXT_LETTERS 36
#define CARD_TEXT_LETTERS 48
#define DrawChoiceText DrawMenuTextLow
#define SLOT_TEXT_X 12
#define SLOT_TEXT_Y 5
#define FILE_LABEL_X 206
#define FILE_NUMBER_X (GetTextWidthLow(save_texts[TEXT_FILE]) + 208)
#endif

/* What used_save_files tells of a file. The Japanese release has two bits for each: the file can come from
 * the first Japanese release, which it reads but does not write, or be one of its own. */
#ifdef JAPAN
#define FIRST_RELEASE_FILE 1
#define OWN_FILE 2
#define HAS_FILE(number) (used_save_files & (FIRST_RELEASE_FILE | OWN_FILE) << (number) * 2)
#define HAS_OWN_FILE(number) (used_save_files >> (number) * 2 & OWN_FILE)
#define OWN_FILE_BIT(number) (OWN_FILE << (number) * 2)
#else
#define HAS_FILE(number) (used_save_files >> (number) & 1)
#define HAS_OWN_FILE(number) HAS_FILE(number)
#define OWN_FILE_BIT(number) (1 << (number))
#endif

/* Modes of open(). The size of a new file stands above them, in blocks. */
#define OPEN_READ 1
#define OPEN_WRITE 2
#define OPEN_CREATE 0x200
#define NO_FILE -1

/* What a card tells after an order. */
#define CARD_DONE 0
#define CARD_FAILED 1
#define CARD_MISSING 2
#define CARD_NEW 3                      /* another card than before */

/* The beginning of a saved game: what the list of files shows of it. */
typedef struct {
    /* 0x00 */ s32 checksum;
    /* 0x04 */ u8 level;
    /* 0x05 */ u8 partyMembers[PARTY_SIZE];
    /* 0x08 */ u8 name[PREVIEW_NAME_BYTES];
    /* 0x18 */ u16 hp;
    /* 0x1A */ u16 maxHp;
    /* 0x1C */ u16 mp;
    /* 0x1E */ u16 maxMp;
    /* 0x20 */ u32 gil;
    /* 0x24 */ u32 seconds;
    /* 0x28 */ u8 place[32];
    /* 0x48 */ u8 windowColours[COLOUR_BYTES];
} SavePreview;                          /* 0x54 bytes */

/* The saved game begins with its preview. menu.h does not divide that part, so it is named here. */
#define PREVIEW (*(SavePreview *)&savedGame)
#define PREVIEW_CHECKSUM (*(s32 *)&savedGame.unk0000[0x00])
#define PREVIEW_LEVEL (savedGame.unk0000[0x04])
#define PREVIEW_PARTY (&savedGame.unk0000[0x05])
#define PREVIEW_NAME (&savedGame.unk0000[0x08])
#define PREVIEW_GIL (*(u32 *)&savedGame.unk0000[0x20])
#define PREVIEW_SECONDS (*(u32 *)&savedGame.unk0000[0x24])
#define PREVIEW_PLACE (&savedGame.unk0000[0x28])
#define PREVIEW_COLOURS (&savedGame.unk0000[0x48])
#define PLACE_NAME (&savedGame.unk0E14[0xF8])      /* the name of the place, as the menu shows it */

/* The head of a file, as the console's own screen for memory cards reads it. */
typedef struct {
    /* 0x00 */ u8 magic[2];             /* "SC" */
    /* 0x02 */ u8 iconKind;             /* 0x11: one picture */
    /* 0x03 */ u8 blocks;
    /* 0x04 */ u8 title[FILE_TITLE_BYTES];          /* Shift-JIS */
    /* 0x44 */ u8 reserved[28];
    /* 0x60 */ u8 palette[32];
    /* 0x80 */ u8 pixels[128];
    /* 0x100 */ u8 unk100[0x100];
} SaveHeader;                           /* 0x200 bytes */

/* The picture of a file, from its palette on. */
typedef struct {
    /* 0x00 */ u8 palette[32];
    /* 0x20 */ u8 unk20[12];
    /* 0x2C */ u8 pixels[128];
    /* 0xAC */ u8 unkAC[0x34A];
} SaveIcon;                             /* 0x3F6 bytes */

/* What is known of the card in one slot. */
typedef struct {
    /* 0x0 */ u8 present;
    /* 0x1 */ u8 failed;
    /* 0x2 */ u8 notFormatted;
} CardState;

/* One file of a memory card, as Sony's firstfile() tells it. */
typedef struct {
    /* 0x00 */ u8 name[20];
    /* 0x14 */ s32 attributes;
    /* 0x18 */ s32 size;
    /* 0x1C */ void *next;
    /* 0x20 */ s32 head;
    /* 0x24 */ u8 unk24[4];
} CardFile;                             /* 0x28 bytes */

/* Where the next drawing packet is made, whatever its kind. */
typedef union {
    u32 *words;
    POLY_FT4 *polyFt4;
} PacketPointer;

/* What both screens use. */
extern u8 save_list_packets[][LIST_PACKET_BYTES];          /* holds the picture of the load screen first */
extern u8 shift_jis_letters[];                 /* letters in Shift-JIS, two bytes each, from the blank on */
extern SaveIcon save_icons[];
extern u8 *save_file_names[];
#ifdef JAPAN
extern u8 *first_release_file_names[];
#endif
extern s32 save_text_length;
extern u8 *save_file_titles[];
extern u8 save_texts[][TEXT_LETTERS];
extern u8 card_texts[][CARD_TEXT_LETTERS];
extern SavePreview save_previews[];
extern s32 save_file_number;
extern u8 save_text_backup[];
extern SaveHeader save_header;
extern u8 save_buffer[];
extern CardState card_states[];
extern s32 save_bytes_left;
extern u8 save_portrait_backup[];

/* The save screen. */
extern RECT save_slot_window;
extern RECT save_question_window;
extern u8 save_screen_label[];
extern RECT save_frames[];
extern s32 save_unused_flag;
extern s32 save_wait;
extern s32 save_files_unknown;
extern s32 save_file_read;
extern s32 save_screen_state;
extern s32 save_picture;
extern s32 save_separate;
extern DRAWENV save_draw_envs[];
extern DISPENV save_disp_envs[];
extern MenuCursor save_cursors[];
extern s32 save_step;
extern u32 *save_draw_list;
extern u32 save_draw_lists[];
extern s32 save_card_wait;

/* The load screen. */
extern s32 load_step;
extern RECT load_frames[];
#ifdef JAPAN
extern u8 save_preview_labels[][32];
#else
extern u8 save_level_label[];
#endif
extern u8 load_window_colours[];
extern s32 new_game_chosen;
extern s32 load_screen_state;
extern s32 load_picture;
extern u32 *load_draw_list;
extern u32 load_draw_lists[][4];
extern MenuCursor load_cursors[];
extern DRAWENV load_draw_envs[];
extern DISPENV load_disp_envs[];
extern s32 load_unused_flag;
extern s32 load_wait;
extern s32 load_files_unknown;
extern s32 load_file_read;
extern u8 load_palette_backup[];

/* The kernel. */
extern u8 window_colours[];
extern u8 time_and_gil_labels[][12];
extern volatile u8 isBattlePaused;           /* set while the saved game is copied */
extern s32 card_events_open;
extern PacketPointer next_packet;
#ifdef JAPAN
extern u32 used_save_files;
#else
extern u16 used_save_files;
#endif
extern u32 *menu_draw_list;
extern u8 party_palettes[];
extern u8 window_packet_buffers[][WINDOW_PACKET_BYTES];
extern s32 card_events[];
extern u16 menu_settings;
extern void PadUpdateMenus(void);
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *signs, s32 colour);
extern void DrawCharacterPortraitLow(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, s32 character, s32 seeThrough);
extern void MoveMenuRect(RECT *rect, s32 x, s32 y);
extern void CopyMenuRect(RECT *to, RECT *from);
extern void SaveWindowColours(void);
extern void RestoreWindowColours(void);
extern void UseWindowColours(u8 *colours);
extern void DrawMenuMessageLow(void);
extern void MenuPicturesSetUp(DRAWENV *draw, DISPENV *show);
extern s32 GetHours(s32 seconds);
extern s32 GetMinutes(s32 seconds);
extern void MenuPictureAreaStore(u8 *to);
extern void MenuPictureAreaLoad(u8 *from);
extern void AllPalettesStore(u8 *to);
extern void AllPalettesLoad(u8 *from);
extern void PartyPalettesLoad(u8 *from);
extern void PartyPalettesStore(u8 *to);
extern void PictureFileLoad(u8 *picture, s32 x, s32 y, s32 paletteX, s32 paletteY);
extern void PortraitsLoadAll(void);
extern void PortraitsPutParty(void);
extern void DrawListSet(u32 *list);
extern void DrawShadedBarLow(s32 x, s32 y, s32 w, s32 h, s32 red, s32 green, s32 blue);

/* Sony's library. */
extern s32 VSync(s32 mode);
extern s32 DrawSync(s32 mode);
extern void ClearOTag(u32 *list, s32 length);
extern void DrawOTag(u32 *list);
extern void PutDrawEnv(DRAWENV *env);
extern void PutDispEnv(DISPENV *env);
extern void SetPolyFT4(POLY_FT4 *packet);
extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern void AddPrim(u32 *list, void *packet);
extern s32 OpenEvent(u32 thing, s32 event, s32 mode, void *handler);
extern s32 EnableEvent(s32 event);
extern s32 TestEvent(s32 event);
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void InitCARD(s32 sharedWithPads);
extern void StartCARD(void);
extern void ChangeClearPAD(s32 clear);
extern void _bu_init(void);
extern void _card_auto(s32 on);
extern s32 _card_info(s32 channel);
extern s32 _card_load(s32 channel);
extern s32 _card_clear(s32 channel);
extern s32 open(u8 *path, s32 mode);
extern s32 read(s32 file, void *to, s32 bytes);
extern s32 write(s32 file, void *from, s32 bytes);
extern s32 close(s32 file);
extern s32 erase(u8 *path);
extern s32 format(u8 *device);
extern CardFile *firstfile(u8 *pattern, CardFile *file);
extern CardFile *nextfile(CardFile *file);
extern int sprintf();
extern void *memcpy(void *to, const void *from, unsigned int bytes);

/* The routines of this program that other menus hold too. */
extern void PlaySaveMenuSound(u16 sound);
extern s32 FadeTileStep(s32 step);
extern void PlayLoadMenuSound(u16 sound);
extern s32 FadeLoadTileStep(s32 step);
extern void SoundSetSpeakers(s32 setting);

/* save_menu.c */
extern void OpenSaveScreen(u8 separate);
extern void CloseSaveScreen(void);

/* save_files.c */
extern u16 ComputeSaveChecksum(u16 bytes, u8 *from);
extern void PrepareMemoryCards(void);
extern void CloseMemoryCards(void);
#ifdef JAPAN
extern u32 FindSaveFiles(s32 slot);
#else
extern u16 FindSaveFiles(s32 slot);
#endif
extern SavePreview *GetSavePreview(s32 number);
extern s32 ReadSavePreview(s32 file);
extern s16 ReadSaveFile(s32 file);
extern s16 SaveGameToFile(s32 file);

/* save_list_cursor.c */
extern void MoveSaveListCursor(MenuCursor *cursor);

/* memory_card.c */
extern void CheckMemoryCards(s32 frame);
extern s32 CheckMemoryCard(s32 slot);
extern s32 TryReadSavePreview(s32 slot, s32 number);

/* load_menu.c */
extern void DrawSavePreviewLow(s32 unused, s32 y, s32 number);

#define SET_RECT(rect, left, top, width, height) \
    (rect).x = (left); \
    (rect).y = (top); \
    (rect).w = (width); \
    (rect).h = (height)

#endif
