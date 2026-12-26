/* The shop: its records, its data and the kernel's routines that menu.h does not have. */
#ifndef SHOP_MENU_H
#define SHOP_MENU_H

#include "../menu.h"

#define RECORDS 9                       /* the characters with a record */
#define ROWS_FOR_SALE 5                 /* rows seen of what the shop sells */
#define ROWS_OWNED 10                   /* rows seen of the items and of the materia */
#define AMOUNT_MOST 99
#define PICTURES 2                      /* one is drawn while the other is shown */

/* shop_step: what the shop is doing. Each step has the cursor of its number. */
#define STEP_CHOICE 0                   /* buy, sell or leave */
#define STEP_BUY 1                      /* the list of what is for sale */
#define STEP_SELL_ITEMS 2
#define STEP_SELL_MATERIA 3
#define STEP_BUY_AMOUNT 4               /* how many to buy */
#define STEP_SELL_AMOUNT 5              /* how many to sell */
#define STEP_SELL_CHOICE 6              /* items or materia */
#define STEPS 7

/* shop_state: whether the shop is open. */
#define SHOP_OPENS 0
#define SHOP_OPEN 1
#define SHOP_CLOSES 2
#define SHOP_CLOSED -1

/* The windows of shop_windows. */
#define WINDOW_MESSAGE 0
#define WINDOW_HELP 1
#define WINDOW_GOODS 2
#define WINDOW_PARTY 3
#define WINDOW_FIGURES 6                /* gil, owned, equipped */
#define WINDOW_CHOICE 7
#define WINDOW_ITEMS 8
#define WINDOW_AMOUNT 9
#define WINDOW_SELL_CHOICE 10
#define WINDOW_MATERIA_FIGURES 11
#define WINDOW_MATERIA_HELP 12
#define WINDOW_MATERIA_INFO 13
#define WINDOW_MATERIA_LIST 14

/* What the shopkeeper says, the second row of shop_speeches. */
#define SAYS_WELCOME 0
#define SAYS_BUY 1
#define SAYS_BUY_AMOUNT 2
#define SAYS_SELL 3
#define SAYS_SELL_AMOUNT 4

/* The labels of shop_labels. */
#define LABEL_CHOICES 0
#define LABEL_GIL 1
#define LABEL_OWNED 2
#define LABEL_EQUIPPED 3
#define LABEL_TOTAL 4
#define LABEL_AMOUNT 5
#define LABEL_SELL_CHOICES 6
#define LABEL_GIL_REMAINING 7
#define LABEL_MASTER_PRICE 8
#define LABEL_AP_PRICE 9

/* Signs and texts of the kernel. */
#define SIGN_TIMES 213
#define SIGN_ARROW 218
#define WORD_SLOT 40
#define WORD_GROWTH 41
#define SOUND_TRADE 264
#define NOT_FOR_SALE 1                  /* restriction bit: the item cannot be sold */

/* One thing a shop sells. */
#define GOODS_ITEM 0
#define GOODS_MATERIA 1
#define GOODS_NOTHING 2

typedef struct {
    /* 0x0 */ s16 kind;
    /* 0x4 */ s32 number;
} ShopGoods;

typedef struct {
    /* 0x00 */ u8 title;
    /* 0x01 */ u8 speech;               /* which shopkeeper talks */
    /* 0x02 */ s16 goodsCount;
    /* 0x04 */ ShopGoods goods[10];
} Shop;                                 /* 0x54 bytes */

typedef struct {
    /* 0x000 */ u32 items[384];
    /* 0x600 */ s32 materia[128];       /* one with a price of 1 sells for 1 */
} ShopPrices;

#ifdef JAPAN
#define SPEECH_BYTES 20                 /* the room of one text */
#define GROWTH_BYTES 14
#define FIGURE_LETTER_BYTES 8
#define LABEL_BYTES 16
#define SELL_CHOICE_WIDTH 48            /* from "items" to "materia" */
#define ITEM_NAME_LEFT 48               /* the list of the items owned: name, picture, sign and count */
#define ITEM_ICON_LEFT 30
#define ITEM_TIMES_LEFT 141
#define ITEM_COUNT_LEFT 142
#else
#define SPEECH_BYTES 46
#define GROWTH_BYTES 22
#define FIGURE_LETTER_BYTES 2
#define LABEL_BYTES 20
#define SELL_CHOICE_WIDTH 40
#define ITEM_NAME_LEFT 44
#define ITEM_ICON_LEFT 26
#define ITEM_TIMES_LEFT 145
#define ITEM_COUNT_LEFT 146
#endif

extern u8 shop_titles[][20];
extern u8 shop_speeches[][10][SPEECH_BYTES];
extern Shop shops[];
extern u8 shop_growth_texts[][GROWTH_BYTES];             /* nothing, normal, double, triple, and an empty one */
extern u8 shop_figure_letters[][FIGURE_LETTER_BYTES];
extern u8 shop_labels[][LABEL_BYTES];
extern ShopPrices shop_price_table;
extern s32 shop_step;
extern RECT shop_windows[];
extern RECT shop_title_window;
extern MateriaInfo *shop_materia_info;
extern ShopPrices *shop_prices;
extern s32 shop_number;
extern s32 shop_title;
extern s32 shop_speech;
extern s32 shop_unread;
extern s32 shop_state;
extern s32 shop_picture;
extern u32 *shop_draw_list;
extern u32 shop_draw_lists[];
extern MateriaInfo shop_materia_facts[];
extern DRAWENV shop_draw_environments[];
extern DISPENV shop_display_environments[];
extern MenuCursor shop_cursors[];
extern ScrollBar shop_scroll_bar;
extern u8 shop_saved_palettes[];
extern u8 shop_saved_texture[];
extern u8 shop_saved_portrait_palettes[];
extern s32 shop_amount;
extern s32 shop_amount_slide;

/* The kernel. */
extern u8 menu_draw_flag;                   /* a text sets its texture page once, not with each letter */
extern u8 window_packet_buffers[][WINDOW_PACKET_BYTES];
extern void PadUpdateMenus(void);
extern void DrawCharacterPortraitLow(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, s32 character, s32 seeThrough);
extern s32 GetItemRestrictions(s32 item);
extern void MenuPicturesSetUp(DRAWENV *draw, DISPENV *show);
extern u16 FindItem(s32 item);
extern s32 TakeGil(u32 gil);
extern void AddGil(u32 gil);
extern void MenuPictureAreaStore(u8 *to);
extern void MenuPictureAreaLoad(u8 *from);
extern void AllPalettesStore(u8 *to);
extern void AllPalettesLoad(u8 *from);
extern void PartyPalettesLoad(u8 *from);
extern void PartyPalettesStore(u8 *to);
extern void PortraitsLoadAll(void);
extern void DrawListSet(u32 *list);
extern void SetMenuTextLimit(s32 letters);
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *text, s32 colour);
extern void DrawGreyOutlineLow(s32 x, s32 y, s32 w, s32 h, s32 light);

/* Sony's library. */
extern s32 VSync(s32 mode);
extern s32 DrawSync(s32 mode);
extern void ClearOTag(u32 *list, s32 length);
extern void DrawOTag(u32 *list);
extern void PutDrawEnv(DRAWENV *env);
extern void PutDispEnv(DISPENV *env);

/* The shop's routines that other menus hold too. */
extern void PlayShopMenuSound(s32 sound);
extern void DrawShopItemIconLow(s32 x, s32 y, s32 item, s32 grey);
extern void DrawShopMateriaDetailsLow(s32 materia, s32 frame, DRAWENV *env);
extern s32 FadeTileStep(s32 change);
extern void DrawShopMateriaSlotsLow(s32 x, s32 y, u8 *slots);

/* The routines of shop_menu.c. */
extern s32 CountOwnedShopGoods(void);
extern s32 CountEquippedShopGoods(void);

#define SET_RECT(rect, left, top, width, height) \
    (rect).x = (left); \
    (rect).y = (top); \
    (rect).w = (width); \
    (rect).h = (height)

#endif
