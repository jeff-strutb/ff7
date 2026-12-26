/* What the windows of the battle menu share: their numbers, cursors and records, the choices the player has
 * made so far, and the menu library's routines. */
#ifndef COMMAND_WINDOWS_H
#define COMMAND_WINDOWS_H

#include "ff7.h"
#include "battle_records.h"

/* The windows. The party's is always open. */
#define WINDOWS 32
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
#define WINDOW_LIMITS 24
#define WINDOW_CAIT_SLOTS 26
#define WINDOW_TIFA_REELS 27
#define WINDOW_ARENA 28

/* The state of a window. */
#define WINDOW_CLOSED 0
#define WINDOW_OPENS 1
#define WINDOW_RUNS 2
#define WINDOW_CLOSES 3

/* Each member has a cursor for each kind of list. Those of the first also serve the shared windows. */
#define CURSOR_COMMANDS 0
#define CURSOR_ITEMS 1
#define CURSOR_MAGIC 2
#define CURSOR_SUMMONS 3
#define CURSOR_ENEMY_SKILLS 4
#define CURSOR_LIMITS 5
#define CURSOR_ARENA 7
#define CURSOR_WORRY 8
#define CURSOR_MANIPULATE 31

/* The lists of a member that are made again when their windows open. */
#define LIST_COMMANDS 0
#define LIST_MAGIC 1
#define LIST_SUMMONS 2
#define LIST_ENEMY_SKILLS 3

/* The three parts of a member's list of spells. */
#define FIRST_SUMMON 56
#define FIRST_ENEMY_SKILL 72

/* Bits of the lock of a line. */
#define LINE_REFUSED 2
#define LINE_FOR_ALL 0x10               /* an arrow stands behind the name */

/* What the commands' lines open; a double command asks twice. */
#define OPENS_TARGETS 0
#define OPENS_MAGIC 1
#define OPENS_SUMMONS 2
#define OPENS_ITEMS 3
#define OPENS_ENEMY_SKILLS 4
#define OPENS_THROWING 5
#define OPENS_LIMITS 6
#define OPENS_ANY_TARGETS 7             /* those behind others too */
#define OPENS_MAGIC_TWICE 8
#define OPENS_SUMMONS_TWICE 9
#define OPENS_ITEMS_TWICE 10
#define OPENS_THROWING_OR_COINS 11

/* Items and summons stand in one column. The names of the Japanese release are short enough for two, and it writes the
 * commands and some titles in the small signs, two lines lower. */
#ifdef JAPAN
#define ITEM_COLUMNS 2
#define SUMMON_COLUMNS 2
#define ITEM_ROWS battleItemRows[0]
#define STATUS_NAME_LENGTH 12
#define DrawMenuTitleLow(x, y, text, colour) DrawMenuSignsLow(x, (y) + 2, text, colour)
#else
#define ITEM_COLUMNS 1
#define SUMMON_COLUMNS 1
#define ITEM_ROWS (battleItemRows[0] * 2)
#define STATUS_NAME_LENGTH 10
#define DrawMenuTitleLow(x, y, text, colour) DrawMenuTextLow(x, y, text, colour)
#endif

/* How far the reels of a slot are. */
#define REELS_ALL_TURN 0
#define REELS_SOME_STAND 1
#define REELS_ALL_STAND 2

/* The buttons. */
#define BUTTON_R2 0x2
#define BUTTON_TRIANGLE 0x10
#define BUTTON_CIRCLE 0x20
#define BUTTON_CROSS 0x40
#define BUTTON_SQUARE 0x80
#define BUTTON_SELECT 0x100
#define BUTTON_UP 0x1000
#define BUTTON_RIGHT 0x2000
#define BUTTON_DOWN 0x4000
#define BUTTON_LEFT 0x8000

#define SOUND_CHOOSE 1
#define SOUND_OPENS 2
#define SOUND_REFUSED 3
#define SOUND_BACK 4
#define SOUND_REELS 467
#define SOUND_REELS_END 483

#define COLOUR_GREY 0
#define COLOUR_RED 2
#define COLOUR_PINK 3
#define COLOUR_BLUE 5
#define COLOUR_YELLOW 6
#define COLOUR_WHITE 7

/* Kinds of the kernel's texts, and which of the two texts of a thing. */
#define TEXTS_ATTACKS 0
#define TEXTS_SUMMONS 1
#define TEXTS_ENEMY_SKILLS 2
#define TEXTS_LIMITS 3
#define TEXTS_ITEMS 4
#define TEXTS_COMMANDS 5
#define TEXTS_ENEMY_ATTACKS 9
#define TEXT_NAME 8
#define TEXT_END 0xFF

#define SIGN_TIMES 213

/* The page of 16 colours at that place of the lower half of the memory, by how it is blended. */
#define PAGE(blend, left) ((blend) << 5 | (256 & 0x100) >> 4 | (left) >> 6)

#define SET_RECT(rect, left, top, width, height) \
    (rect).x = (left); \
    (rect).y = (top); \
    (rect).w = (width); \
    (rect).h = (height)
#define SET_XY(p, left, top) (p)->x0 = (left), (p)->y0 = (top)
#define SET_SIZE(p, wide, high) (p)->w = (wide), (p)->h = (high)
#define SET_RGB(p, red, green, blue) (p)->r0 = (red), (p)->g0 = (green), (p)->b0 = (blue)

/* A window of the battle menu. */
typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ s16 offsetX;             /* where the part begins that is seen while it opens or closes */
    /* 0x0A */ s16 offsetY;
    /* 0x0C */ s16 shownW;
    /* 0x0E */ s16 shownH;
    /* 0x10 */ s16 frameCount;
    struct {
        s16 left;
        s16 top;
        s16 right;
        s16 bottom;
    } frames[16];                       /* 0x12 */
    /* 0x92 */ u8 unk92[6];
} BattleWindow;                         /* 0x98 bytes */

/* A cursor in a list that may be longer than its window. */
typedef struct {
    /* 0x00 */ s16 firstColumn;
    /* 0x02 */ s16 firstRow;            /* of the list, the first row that is seen */
    /* 0x04 */ s16 totalColumns;
    /* 0x06 */ s16 totalRows;
    /* 0x08 */ s16 scrollState;         /* 0 at rest */
    /* 0x0A */ s8 column;
    /* 0x0B */ s8 row;                  /* among those that are seen */
    /* 0x0C */ s8 visibleColumns;
    /* 0x0D */ s8 visibleRows;
    /* 0x0E */ s8 columnStep;
    /* 0x0F */ s8 rowStep;              /* how far the list is on its way to the next row */
    /* 0x10 */ s8 columnWrap;           /* 0 stops at the end, 1 goes round, 2 goes on in the next row */
    /* 0x11 */ s8 rowWrap;              /* 0 scrolls at the end, 1 goes round */
} MenuCursor;                           /* 0x12 bytes */

/* The bar beside a list that is longer than its window. */
typedef struct {
    /* 0x0 */ s16 visibleRows;
    /* 0x2 */ s16 totalRows;
    /* 0x4 */ s16 firstRow;
    /* 0x6 */ s16 x;
    /* 0x8 */ s16 y;
    /* 0xA */ s16 w;
    /* 0xC */ s16 h;
} ScrollBar;                            /* 0xE bytes */

/* A thin bar for HP or MP. Between the lower and the upper end lies what is just being lost or won. */
typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ s16 lower;
    /* 0x0A */ s16 most;
    /* 0x0C */ s16 change;              /* 0 rests, 1 rises, 2 falls */
    /* 0x0E */ s16 upper;
    /* 0x10 */ u8 r;
    /* 0x11 */ u8 g;
    /* 0x12 */ u8 b;
} Gauge;                                /* 0x14 bytes */

/* The place for the next packet, whatever its kind. */
typedef union {
    SPRT *sprt;
    POLY_FT4 *ft4;
    DR_MODE *mode;
} PacketPointer;

/* The windows. */
extern BattleWindow battleWindows[];
extern u8 battleWindowStates[];                 /* their states; below, some of them by their own name */
extern u8 commandWindowState;                   /* commands */
extern u8 enemySkillWindowState;                   /* enemy skills */
extern u8 itemWindowState;                   /* items */
extern u8 magicWindowState;                   /* magic */
extern u8 summonWindowState;                   /* summons */
extern u8 manipulateWindowState;                   /* a manipulated enemy */
extern u8 coinWindowState;                   /* coins */
extern u8 targetInfoWindowState;                   /* HP, MP or status beside the choice of a target */
extern u8 caitSlotWindowState;                   /* Cait Sith's slots */
extern u8 tifaReelWindowState;                   /* Tifa's reels */
extern u8 arenaWindowState;                   /* the Battle Square */
extern void (*battleWindowRunners[])(void);      /* what each window does on every step */
extern u8 drawnWindowCount;                   /* how many are drawn */
extern s16 battleInputWindow;                  /* the window that has the input; 0: a target is chosen; -1: none */
extern s16 targetReturnWindow;                  /* the window that gets it back after the choice of a target */
extern s32 battleButtonUsed;                  /* a button was used in this step */
extern u8 commandSoundPlayed;                   /* the sound of the open window has been played */
extern MenuCursor battleMenuCursors[][32];
extern s32 cursorRemembered;                  /* the option that cursors keep their place */
extern u8 commandWindowWidths[];                 /* the width of the command window, by its columns less one */
extern u8 limitWindowHeights[];                 /* the height of the limit window, by its lines less one */

/* What the player has chosen. */
extern u8 commandMember;                   /* the member that has the turn */
extern u8 limitMember;                   /* the member whose limit window is open */
extern s16 chosenTargetFlags;                  /* the targeting flags */
extern u8 doubleChoiceStep;                   /* 1 the first, 2 the second choice of a double command */
extern u8 ignoresCover;                   /* targets behind others cannot be chosen */
extern u8 targetMode;                   /* how the target is chosen: one, all, a side */
extern u8 chosenTarget;                   /* the target */
extern u8 pointedActor;                   /* the unit under the pointer */
extern u8 chosenCommand;                   /* the command */
extern u8 commandMenuKind;                   /* what its line opened */
extern s16 chosenAction;                  /* the spell, item or amount */
extern u16 chosenEntry;                  /* its line */
extern u16 selectableTargets;                  /* the units that can be chosen */
extern u8 chosenTargetGroup;                   /* the group that is aimed at */
extern s16 firstChoiceAction;                  /* the same six of the first choice */
extern u16 firstChoiceEntry;
extern u8 firstChoiceMode;
extern u16 firstChoiceMask;
extern u8 firstChoiceTarget;
extern u8 firstChoiceGroup;
extern s16 targetNotAllowed;                  /* the unit under the pointer cannot be chosen */
extern s16 pointerNeedsErase;                  /* the pointer has to go */
extern s16 targetInfoKind;                  /* what the window beside the choice shows; -1: nothing */
extern u32 gilToThrow;                  /* the gil to throw */
extern s16 limitBreakCount;                  /* the lines of the limit window */

/* The party and the bag. */
extern u8 party_members[];                 /* the characters in the party */
extern SavedCharacter character_records[];     /* these are parts of the saved game too */
extern s32 characterRecordNumbers[];                /* the number of a character's record */
extern u8 battleItemRows[];                 /* [0]: the items by twos; the next byte goes by its own name */
extern u8 battleItemsChanged;                   /* the items have changed */
extern u8 manipulatedEnemy;                   /* the manipulated enemy */
extern CommandLine enemyCommandLists[][16];    /* what the enemies can be made to do */
extern u8 limitReadyBefore;                   /* the members whose limit break was ready before */
extern s16 readyMembersShown;

/* The shown values. */
extern s16 timePulse;                  /* the pulse of a full time gauge */
extern s16 timePulseStep;
extern s16 shownHpReady;                  /* the shown values are set */
extern s32 displayedHp[];                /* HP, times 256 */
extern s32 displayedMp[];                /* MP */
extern s32 hpGaugeLower[];                /* the lower and the upper end of the gauges, and their change */
extern s32 hpGaugeUpper[];
extern u8 hpGaugeChange[];
extern s32 mpGaugeLower[];
extern s32 mpGaugeUpper[];
extern u8 mpGaugeChange[];
extern u32 memberStatusShown[];                /* the statuses of the members */
extern s32 shownStatusNumbers[];                /* the one that is just shown */
extern u8 battleStatusNames[][STATUS_NAME_LENGTH];             /* their names */
extern u8 limitBarColours[][3];              /* the colours of the limit gauge */
extern u8 limitLevelPictures[];                 /* where the pictures of the limit levels are */
extern u8 limitGlowHeights[];                 /* the height of the shade behind the limits */

/* The arena, the reels and the clock. */
extern u8 arenaStep;
extern u8 arenaFightsWon;                   /* arena fights won */
extern u8 arenaReelRow;                   /* the row of the arena's reels */
extern u8 clearedMenuValueB;
extern s32 arenaReels[];
extern u8 arenaReelsStopped[];
extern u8 arenaReelCleared;
extern u8 reelsStopped[];                 /* the reels that are stopped */
extern u8 stoppedReelCount;                   /* how many */
extern u8 reelStepsPerPicture[];                 /* steps for a picture, by the speed */
extern u8 tifaReelPictures[][16];             /* Tifa's reels */
extern u8 caitReelPictures[][16];             /* Cait Sith's */
extern s16 reelPositions[];                /* how far each has turned */
extern u8 reelButtonDelay;                   /* the button is not looked at for so long */
extern u8 reelSpeedShift;                   /* the speed */
extern u8 caitTripleAllowed;                   /* three of a kind can come */
extern u8 caitMiddlePictures[];                 /* the pictures in the middle row */
extern u8 caitReelSlips[];                 /* how often the second and the third reel can slip */
extern u8 tifaReelCount;                   /* Tifa's reels */
extern u8 tifaReelLimits[];                 /* the limit of each */
extern u8 slotResults[];
extern u8 tifaReelResults[];
extern s32 battleTimerDivisors[];

/* The menu as a whole. */
extern s16 battleMenuStarting;
extern volatile s32 battleMenuFrame;         /* counts the pictures */
extern u8 cinematicEffectActive;                   /* an effect fills the screen */
extern u16 battleTimeStopped;                  /* the time stands still */
extern volatile s32 battle_frame_side;                 /* which of the two pictures is drawn */
extern u16 heldButtons;                  /* the buttons that are held, */
extern u16 menu_pad_pressed;                  /* that were just pressed, */
extern u16 menu_pad_repeated;                  /* and the same again while they are held */
extern u8 battle_paused;
extern u8 isBattlePaused;                   /* the battle is paused */
extern u8 menu_draw_flag;
extern PacketPointer next_packet;
extern u32 *menu_draw_list;
extern void *battle_packet_pointer;                /* the place for the battle's next packet */
extern TILE limitGlowBoxes[];               /* the shade behind the limits, one for each picture */
extern u8 coinWindowTitle[];                 /* the texts of the coin window */
extern u8 coinThrownText[];
extern u8 coinLeftText[];
extern u8 coinOwnedText[];

/* Sony's library. */
extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);
extern void AddPrim(void *list, void *packet);
extern void SetSemiTrans(void *packet, s32 on);
extern void SetShadeTex(void *packet, s32 on);
extern void SetPolyFT4(POLY_FT4 *packet);
extern void SetSprt(SPRT *packet);
extern void SetTile(TILE *packet);
extern void SetDrawMode(DR_MODE *packet, s32 toScreen, s32 dither, s32 page, RECT *part);

/* The kernel's routines. Some take small numbers that the calls here do not cut. */
extern s16 GetActionTargetInfoKind(s32 kind, s32 number);
extern u8 *GetKernelText(s32 kind, s32 number, s32 which);
extern void MenuCursorInit(MenuCursor *cursor, s32 column, s32 row, s32 visibleColumns, s32 visibleRows,
                          s32 firstColumn, s32 firstRow, s32 totalColumns, s32 totalRows, s32 columnStep,
                          s32 rowStep, s32 columnWrap, s32 rowWrap, s32 scrollState);
extern void MenuCursorMove(MenuCursor *cursor);
extern void DrawModeAdd(s32 toScreen, s32 dither, s32 page, RECT *part);
extern void MarkMenuPart(s32 part);
extern s32 GetTextWidthLow(u8 *text);
extern s32 DrawMenuLetterLow();             /* x, y, colour, letter; gives the next x */
extern void DrawMenuTextLow(s32 x, s32 y, u8 *text, s32 colour);
extern void DrawMenuSignLow();            /* x, y, sign, colour */
extern void DrawMenuSignsLow();            /* x, y, signs, colour */
extern void DrawGaugeLow(Gauge *gauge);
extern void DrawScrollBarLow(ScrollBar *bar);
extern void DrawShadedBarLow();            /* x, y, length, height, red, green, blue */
extern void DrawReelShadingLow();            /* x, y, width, height */
extern void DrawMenuSpriteLow(s16 x, s16 y, s16 u, s16 v, s16 w, s16 h, s16 colour, s16 seeThrough);
extern void DrawNumberLow();            /* x, y, number, digits, colour; some calls give one more */

/* The rest of the battle. */
extern void QueuePlayerCommand(s16 unit, s16 command, s16 param, u16 targets);
extern void AnswerBattlePrompt(s32 yes);
extern s16 GetFirstReadyActor(void);
extern void MoveReadyActorToEnd(void);
extern void RefreshActorMenu(s32 unit, s32 list);
extern void SoundPlayBothSides(s32 sound);
extern void PlayBattleSoundVoice4(s32 sound);
extern void DrawBattleMenuHandLow(u32 *places);
extern void LimitDrawingToBattleWindow(s32 window);
extern s16 GetBattleWindowState(s32 window);
extern void OpenBattleWindow(s16 x, s16 y, s16 window);
extern void CloseBattleWindow(s16 window);
extern void AnnounceLimitReady(s32 character);
extern void DrawBattleWindowLow(u32 *places, s16 window);
extern void DrawBattlePauseLow(void);
extern void RefreshSelectableTargets(void);
extern void StartTargetChoice(void);
extern void UpdateTargetChoice(void);

/* The routines of these files. */
extern s32 GiveBattleCommand(void);         /* gives nothing */
extern void GiveDoubleBattleCommand(void);
extern void GrowBattleWindow(s16 window);
extern void ShrinkBattleWindow(s16 window);
extern void ClearBattleWindows(void);
extern void DrawBattleItemIconLow(s32 x, s32 y, s32 item, s32 unused);
extern void DrawMemberGaugesLow(s16 member);
extern void StepShownHpAndMp(void);
extern void DrawStatusName(s32 y, s32 status);
extern void DrawBattleMpCostLow(s32 x, s32 y, s32 list);
extern s32 GetCaitSlotState(void);
extern void StoreCaitSlotResults(void);
extern s32 GetTifaReelState(void);
extern void StoreTifaReelResults(void);
extern void StartArenaReel(void);
extern void LoadArenaReel(void);
extern s32 IsArenaReelStopped(void);

#endif
