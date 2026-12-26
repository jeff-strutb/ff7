/* Drawing a window of the battle menu: the part of the screen it has, its frames and what is in it. */
#include "menu_drawing.h"

#define COLOUR_GREY 0
#define FORMATION_SINGLE 9              /* the battle formations from here on know no change of rows */
#define PLACES_FOR_WINDOW 5             /* each window has five places in the drawing list */
#define COMMAND_CHANGE 18
#define COMMAND_DEFEND 19

/* The Japanese release writes the commands in the small signs, two lines lower. */
#ifdef JAPAN
#define DrawCommandNameLow(x, y, text, colour) DrawMenuSignsLow(x, (y) + 2, text, colour)
#else
#define DrawCommandNameLow(x, y, text, colour) DrawMenuTextLow(x, y, text, colour)
#endif

typedef struct {
    u8 unk000[0x12];                    /* 0x000 */
    u8 battleFormation;                 /* 0x012 */
} BattleView;

extern volatile s32 battleMenuFrame;
extern u8 battle_pause_text[];
extern u8 drawnWindowCount;
extern BattleView battleSetup;

extern u8 *GetKernelText(s32 kind, s32 number, s32 which);
extern void SetMenuRect(RECT *rect, s32 x, s32 y, s32 w, s32 h);
extern void DrawMenuWindowLow(RECT *window);
extern void DrawListSet(u32 *list);
extern void DrawModeAdd(s32 toScreen, s32 dither, s32 page, RECT *part);
extern s32 GetTextWidthLow(u8 *text);
extern void DrawMenuTextLow(s32 x, s32 y, u8 *text, s32 colour);
extern void DrawMenuSignsLow();            /* x, y, signs, colour */
extern void DrawBattleStatusWindowLow(void);
extern void DrawBattleCommandsLow(MenuCursor *cursors);
extern void DrawBattleItemsLow(void);
extern void DrawBattleLimitsLow(void);
extern void DrawBattleMagicLow(void);
extern void DrawBattleSummonsLow(void);
extern void DrawBattleEnemySkillsLow(void);
extern void DrawBattleCoinWindowLow(void);
extern void DrawTargetInfoWindowLow(void);
extern void DrawManipulateCommandsLow(void);
extern void DrawCaitSlotsLow(void);
extern void DrawTifaReelsLow(void);
extern void DrawArenaWindowLow(void);
extern void DrawWorryWindowLow(void);

/*
 * @routine battle 800DD690 DrawBattleWindowContentsLow
 * WHAT IT DOES: Draws what is in a window.
 * HOW: Each window has a routine of its own. The two small ones for Change and Defend hold only the command's name; Change
 *      is grey in the formations in which it cannot be used.
 * Entry: the drawing list, the window. Exit: the packets.
 */
void DrawBattleWindowContentsLow(u32 *places, s16 window)
{
    s32 formation;
    s32 colour;

    DrawListSet(places);
    switch (window) {
    case WINDOW_PARTY:
        DrawBattleStatusWindowLow();
        break;
    case WINDOW_COMMANDS:
        DrawBattleCommandsLow(battleMenuCursors[commandMember]);
        break;
    case WINDOW_ITEMS:
        DrawBattleItemsLow();
        break;
    case WINDOW_MAGIC:
        DrawBattleMagicLow();
        break;
    case WINDOW_ENEMY_SKILLS:
        DrawBattleEnemySkillsLow();
        break;
    case WINDOW_SUMMONS:
        DrawBattleSummonsLow();
        break;
    case WINDOW_CHANGE:
        formation = battleSetup.battleFormation;
        colour = COLOUR_WHITE;
        if (formation < FORMATION_SINGLE) {
            colour = formation < 3 ? COLOUR_WHITE : COLOUR_GREY;
        }
        DrawCommandNameLow(8, 7, GetKernelText(TEXT_COMMAND, COMMAND_CHANGE, TEXT_NAME), colour);
        break;
    case WINDOW_DEFEND:
        DrawCommandNameLow(9, 7, GetKernelText(TEXT_COMMAND, COMMAND_DEFEND, TEXT_NAME), COLOUR_WHITE);
        break;
    case WINDOW_LIMITS:
        DrawBattleLimitsLow();
        break;
    case WINDOW_COIN:
        DrawBattleCoinWindowLow();
        break;
    case WINDOW_TARGET_INFO:
        DrawTargetInfoWindowLow();
        break;
    case WINDOW_MANIPULATE:
        DrawManipulateCommandsLow();
        break;
    case WINDOW_CAIT_SLOTS:
        DrawCaitSlotsLow();
        break;
    case WINDOW_TIFA_REELS:
        DrawTifaReelsLow();
        break;
    case WINDOW_ARENA:
        DrawArenaWindowLow();
        break;
    case WINDOW_WORRY:
        DrawWorryWindowLow();
        break;
    }
}

#ifdef JAPAN
extern PictureReader windowPictureReader;

/* What the three kinds of pictures have in common: the colours, the place in the page and the place in the window. */
#define FILL_PICTURE(p) \
    SetShadeTex(p, 1); \
    (p)->clut = GetClut(256, *windowPictureReader.bytes++ + PICTURE_COLOURS); \
    (p)->u0 = *windowPictureReader.bytes++; \
    (p)->v0 = *windowPictureReader.bytes++; \
    (p)->x0 = *windowPictureReader.shorts++; \
    (p)->y0 = *windowPictureReader.shorts++

/*
 * @jp-routine battle 800DDC60 DrawWindowPicturesLow
 * WHAT IT DOES: Draws the pictures in a window's own list. Nothing is known to call it, and only the Japanese release has it.
 * HOW: The list gives their number, then for each its kind, its colours, its place in the page and its place in the window.
 *      The kinds are pictures of 8 and of 16 points and those whose size follows. DrawBattleTextWindow does the same itself.
 * Entry: the drawing list, the window. Exit: the packets.
 */
void DrawWindowPicturesLow(u32 *places, s16 window)
{
    s16 count;
    s16 i;

    windowPictureReader.shorts = battleWindows[window].contents;
    count = *windowPictureReader.shorts++;
    for (i = 0; i < count; i++) {
        switch (*windowPictureReader.bytes++) {
        case PICTURE_8:
            setSprt8(next_packet.sprite8);
            FILL_PICTURE(next_packet.sprite8);
            AddPrim(places, next_packet.sprite8);
            next_packet.sprite8++;
            break;
        case PICTURE_16:
            setSprt16(next_packet.sprite16);
            FILL_PICTURE(next_packet.sprite16);
            AddPrim(places, next_packet.sprite16);
            next_packet.sprite16++;
            break;
        case PICTURE_ANY:
            setSprt(next_packet.sprite);
            FILL_PICTURE(next_packet.sprite);
            next_packet.sprite->w = *windowPictureReader.shorts++;
            next_packet.sprite->h = *windowPictureReader.shorts++;
            AddPrim(places, next_packet.sprite);
            next_packet.sprite++;
            break;
        }
    }
}
#endif

/*
 * @routine battle 800DD85C SetBattleWindowViewLow
 * WHAT IT DOES: Limits the drawing to the part of a window that is seen.
 * HOW: The party's window is always drawn. While a list lies over it, only its upper 10 lines are drawn, unless the
 *      square button is held.
 * Entry: the drawing list, the window. Exit: one packet.
 */
void SetBattleWindowViewLow(u32 *places, s16 window)
{
    s32 top;
    s32 y;

    SetDefDrawEnv(&menu_drawing_environment, battleWindows[window].x,
                  battleWindows[window].y + (battle_frame_side == 0 ? MENU_TOP_LOWER : MENU_TOP),
                  battleWindows[window].width, battleWindows[window].height);
    menu_drawing_environment.isbg = 0;
    menu_drawing_environment.dfe = 1;
    menu_drawing_environment.clip.x = battleWindows[window].shownLeft + battleWindows[window].x;
    top = battleWindows[window].shownTop;
    y = battleWindows[window].y;
    menu_drawing_environment.clip.y = battle_frame_side == 0 ? y + top + MENU_TOP_LOWER : top + y + MENU_TOP;
    menu_drawing_environment.clip.w = battleWindows[window].shownWidth;
    if (window != WINDOW_PARTY || heldButtons & BUTTON_SQUARE) {
        menu_drawing_environment.clip.h = battleWindows[window].shownHeight;
    } else if (battleWindowStates[WINDOW_ITEMS] == WINDOW_RUNNING || battleWindowStates[WINDOW_MAGIC] == WINDOW_RUNNING
               || battleWindowStates[WINDOW_SUMMONS] == WINDOW_RUNNING || battleWindowStates[WINDOW_ENEMY_SKILLS] == WINDOW_RUNNING) {
        menu_drawing_environment.clip.h = 10;
    } else {
        menu_drawing_environment.clip.h = battleWindows[WINDOW_PARTY].shownHeight;
    }
    menu_drawing_environment.tpage = TEXTURE_PAGE;
    SetDrawEnv(next_packet.drawing, &menu_drawing_environment);
    AddPrim(places, next_packet.any);
    next_packet.drawing++;
}

/*
 * @routine battle 800DDAD8 DrawBattleWindowFramesLow
 * WHAT IT DOES: Draws the frames of a window.
 * HOW: The window's record lists them by their edges; the frame routine wants width and height.
 * Entry: the drawing list, the window. Exit: the packets.
 */
void DrawBattleWindowFramesLow(u32 *places, s16 window)
{
    RECT area;
    RECT part;
    s16 i;
    s16 left;
    s16 top;
    s16 width;
    s16 height;

    DrawListSet(places);
    part.x = 0;
    part.y = 0;
    part.w = 255;
    part.h = 255;
    DrawModeAdd(0, 1, GetTPage(0, 1, 960, 256), &part);
    for (i = 0; i < battleWindows[window].frameCount; i++) {
        left = battleWindows[window].frames[i].left;
        top = battleWindows[window].frames[i].top;
        width = battleWindows[window].frames[i].right - left;
        height = battleWindows[window].frames[i].bottom - top;
        SetMenuRect(&area, left, top, width, height);
        DrawMenuWindowLow(&area);
    }
}

/*
 * @routine battle 800DDC34 DrawBattleWindowLow
 * WHAT IT DOES: Draws a window.
 * HOW: Its places in the drawing list are its own, so that later windows lie over earlier ones: the area in the first,
 *      the frames in the third, what is in it in the fifth.
 * Entry: the drawing list, the window. Exit: the packets; the window is counted in drawnWindowCount.
 */
void DrawBattleWindowLow(u32 *places, s16 window)
{
    SetBattleWindowViewLow(&places[drawnWindowCount * PLACES_FOR_WINDOW], window);
    DrawBattleWindowFramesLow(&places[drawnWindowCount * PLACES_FOR_WINDOW + 2], window);
    DrawBattleWindowContentsLow(&places[drawnWindowCount * PLACES_FOR_WINDOW + 4], window);
    drawnWindowCount++;
}

/*
 * @routine battle 800DDCE8 DrawBattlePauseLow
 * WHAT IT DOES: Writes the word for the pause into the middle of the stage.
 * HOW: The word blinks between white and grey in a small window. The drawing area is the stage for it and the menu again
 *      behind it. What is hung in last is drawn first.
 * Entry: the drawing list. Exit: the packets.
 */
void DrawBattlePauseLow(u32 *places)
{
    RECT area;
    s32 width;

    DrawListSet(places);
    SetDefDrawEnv(&menu_drawing_environment, 0, battle_frame_side == 0 ? MENU_TOP_LOWER : MENU_TOP, SCREEN_WIDTH, MENU_HEIGHT);
    menu_drawing_environment.isbg = 0;
    menu_drawing_environment.dfe = 1;
    SetDrawEnv(next_packet.drawing, &menu_drawing_environment);
    AddPrim(places, next_packet.any);
    next_packet.drawing++;
    width = GetTextWidthLow(battle_pause_text);
    DrawMenuTextLow(162 - width / 2, 89, battle_pause_text, battleMenuFrame & 0x20 ? COLOUR_WHITE : COLOUR_GREY);
    SetMenuRect(&area, 156 - width / 2, 83, width + 10, 24);
    DrawMenuWindowLow(&area);
    SetDefDrawEnv(&menu_drawing_environment, 0, battle_frame_side == 0 ? PICTURE_HEIGHT : 0, SCREEN_WIDTH, STAGE_HEIGHT);
    menu_drawing_environment.isbg = 0;
    menu_drawing_environment.dfe = 1;
    SetDrawEnv(next_packet.drawing, &menu_drawing_environment);
    AddPrim(places, next_packet.any);
    next_packet.drawing++;
}
