/* The records of the battle menu as it is drawn: its windows, its cursors, the packets it keeps and the two pictures
 * it is drawn into. The menu has the lower part of the screen, 74 lines high. */
#ifndef MENU_DRAWING_H
#define MENU_DRAWING_H

#include "ff7.h"

#define SCREEN_WIDTH 320
#define MENU_HEIGHT 74
#define STAGE_HEIGHT 166                /* the part of the picture above the menu */
#define MENU_TOP 166                    /* where the menu begins in the upper picture */
#define MENU_TOP_LOWER 406              /* and in the lower one */
#define PICTURE_HEIGHT 240

#define TEXTURE_PAGE 95                 /* the page with the menu's letters and frames */
#define PAGE_ADD 31                     /* the same page without a blend that halves */
#define PAGE_FRAMES 63
#define PAGE_LETTERS 62

/* The windows of the battle menu. */
#define WINDOW_PARTY 0
#define WINDOW_COMMANDS 1
#define WINDOW_CHANGE 2
#define WINDOW_DEFEND 3
#define WINDOW_ENEMY_SKILLS 4
#define WINDOW_ITEMS 5
#define WINDOW_MAGIC 6
#define WINDOW_SUMMONS 7
#define WINDOW_WORRY 9
#define WINDOW_MANIPULATE 19
#define WINDOW_COIN 20
#define WINDOW_TARGET_INFO 21
#define WINDOW_ACTION_NAME 22
#define WINDOW_HELP 23
#define WINDOW_LIMITS 24
#define WINDOW_MESSAGE 25
#define WINDOW_CAIT_SLOTS 26
#define WINDOW_TIFA_REELS 27
#define WINDOW_ARENA 28

/* The states of a window. */
#define WINDOW_OPENING 1
#define WINDOW_RUNNING 2
#define WINDOW_CLOSING 3

/* The cursors of a member, one for each list. */
#define CURSOR_COMMANDS 0
#define CURSOR_ITEMS 1
#define CURSOR_MAGIC 2
#define CURSOR_SUMMONS 3
#define CURSOR_ENEMY_SKILLS 4
#define CURSOR_LIMITS 5
#define CURSOR_COIN 6
#define CURSOR_ARENA 7
#define CURSOR_WORRY 8
#define CURSOR_MANIPULATE 31

/* Kinds of the kernel's texts, and which of the two texts of a thing. */
#define TEXT_MAGIC 0
#define TEXT_SUMMON 1
#define TEXT_ENEMY_SKILL 2
#define TEXT_LIMIT 3
#define TEXT_ITEM 4
#define TEXT_COMMAND 5
#define TEXT_WEAPON 6
#define TEXT_ACTOR 7
#define TEXT_BATTLE 8
#define TEXT_SUMMON_ATTACK 9
#define TEXT_HELP 0
#define TEXT_NAME 8

#define COLOUR_WHITE 7

/* The kinds of pictures in a window's own list, and the row of their first palette. */
#define PICTURE_8 0
#define PICTURE_16 1
#define PICTURE_ANY 2
#define PICTURE_COLOURS 480

#define BUTTON_SQUARE 0x80
#define BUTTON_START 0x800

/* A frame inside a window. */
typedef struct {
    s16 left, top, right, bottom;
} WindowFrame;

typedef struct {
    s16 x;                              /* 0x00 */
    s16 y;                              /* 0x02 */
    s16 width;                          /* 0x04 */
    s16 height;                         /* 0x06 */
    s16 shownLeft;                      /* 0x08  the part that is seen while it opens */
    s16 shownTop;                       /* 0x0A */
    s16 shownWidth;                     /* 0x0C */
    s16 shownHeight;                    /* 0x0E */
    s16 frameCount;                     /* 0x10 */
    WindowFrame frames[16];             /* 0x12 */
    s16 unk92;                          /* 0x92 */
    s16 *contents;                      /* 0x94  the pictures in it: how many, then each */
} BattleWindow;                         /* 0x98 bytes */

/* A cursor in a list that may be longer than its window. */
typedef struct {
    s16 firstColumn;                    /* 0x00 */
    s16 firstRow;                       /* 0x02 */
    s16 totalColumns;                   /* 0x04 */
    s16 totalRows;                      /* 0x06 */
    s16 scrollState;                    /* 0x08 */
    s8 column;                          /* 0x0A */
    s8 row;                             /* 0x0B  among those that are seen */
    s8 visibleColumns;                  /* 0x0C */
    s8 visibleRows;                     /* 0x0D */
    s8 columnStep;                      /* 0x0E */
    s8 rowStep;                         /* 0x0F */
    s8 columnWrap;                      /* 0x10 */
    s8 rowWrap;                         /* 0x11 */
} MenuCursor;                           /* 0x12 bytes */

/* What one picture of the battle is drawn with. */
typedef struct {
    DRAWENV drawing;                    /* 0x0000 */
    DISPENV display;                    /* 0x005C */
    u32 depths[0x1000];                 /* 0x0070 */
    u32 layers[0x21];                   /* 0x4070  several short lists, drawn before and after what has a depth */
} BattleFrame;                          /* 0x40F4 bytes */

/* The next free place in the memory for packets. */
typedef union {
    void *any;
    TILE *tile;
    SPRT *sprite;
    SPRT_8 *sprite8;
    SPRT_16 *sprite16;
    DR_ENV *drawing;
} PacketPointer;

/* A list of pictures is read byte by byte and number by number. */
typedef union {
    u8 *bytes;
    s16 *shorts;
} PictureReader;

/* Fields of packets are written part by part. */
#define SET_XY(p, left, up) (p)->x0 = (left), (p)->y0 = (up)
#define SET_UV(p, across, down) (p)->u0 = (across), (p)->v0 = (down)
#define SET_SIZE(p, wide, high) (p)->w = (wide), (p)->h = (high)
#define SET_RGB(p, red, green, blue) (p)->r0 = (red), (p)->g0 = (green), (p)->b0 = (blue)

extern u16 heldButtons;
extern PacketPointer next_packet;
extern u32 *menu_draw_list;
extern BattleWindow battleWindows[];
extern u8 commandMember;
extern u8 limitMember;
extern s16 battleInputWindow;
extern u8 battleWindowStates[];
extern DRAWENV menu_drawing_environment;
extern volatile s32 battle_frame_side;
extern MenuCursor battleMenuCursors[][32];
extern BattleFrame battle_frames[];

/* Sony's library. */
extern void AddPrim(u32 *list, void *packet);
extern void SetSemiTrans(void *packet, s32 on);
extern void SetShadeTex(void *packet, s32 on);
extern DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern void SetDrawEnv(DR_ENV *packet, DRAWENV *env);
extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);

#endif
