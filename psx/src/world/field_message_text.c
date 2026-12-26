/* The same code as field/message_text.c, with the addresses of world (tools/clone.py). */
#include "ff7.h"
#ifndef SHARED
#define SHARED
#endif
typedef struct {
    u8 *text;               /* 0x00 */
    s16 x, y;               /* 0x04 */
    s16 width, height;      /* 0x08 */
    s16 shownWidth;         /* 0x0C  while the window opens or closes */
    s16 shownHeight;        /* 0x0E */
    s16 textScroll;         /* 0x10  0 or less: how far the text has moved up */
    s16 shownLength;        /* 0x12  letters shown so far */
    s16 textLength;         /* 0x14  bytes of the page so far */
    s16 lineCount;          /* 0x16  ends of lines in the page so far */
    u8 unk18;
    u8 style;               /* 0x19 */
    u8 cursorShown;         /* 0x1A */
    u8 extraKind;           /* 0x1B  1 adds a clock, 2 a number */
    u8 numberOption;        /* 0x1C */
    u8 numberDigits;        /* 0x1D */
    u8 unk1E[2];
    s32 number;             /* 0x20 */
    s16 cursorX, cursorY;   /* 0x24 */
    s16 extraX, extraY;     /* 0x28 */
    s16 state;              /* 0x2C  see below */
    u16 lockFlags;          /* 0x2E  1: the player cannot close it, 2: the text comes at once */
} FieldWindow;
enum {
    WINDOW_CLOSED,
    WINDOW_OPENS,           /* grows to its size */
    WINDOW_WRITES,
    WINDOW_RESTS,           /* waits for the number of frames the text gives */
    WINDOW_FULL,            /* waits for the button, then moves up by a line */
    WINDOW_CLOSES_5,        /* as WINDOW_CLOSES; nothing is known to set it */
    WINDOW_ENDED,           /* the whole text is shown */
    WINDOW_CLOSES,          /* shrinks */
    WINDOW_MOVES_UP,        /* by one line */
    WINDOW_NEW_PAGE,        /* begins an empty page */
    WINDOW_ASKS_UP = 11,    /* waits for the button, then moves the whole page out */
    WINDOW_MOVES_OUT,
    WINDOW_ASKS_ON,         /* waits for the button in the middle of a page */
    WINDOW_ASKS_PAGE        /* waits for the button at the end of a page */
};
#define NOBODY 255          /* no entity, an empty place in the party */
#define END 0xFF
extern FieldWindow fieldWindows[];
extern u8 windowOwner[];
extern u8 currentEntity;
extern u8 openWindowCount;
extern u8 *message_texts;
extern u8 script_trace;
extern s16 message_hold_frames[];
extern s16 message_credit[];
extern s16 window_lines_up[];
extern s16 message_name_at[];
extern s16 message_number[];
extern s16 message_number_at[];
extern u8 *message_from[];
extern u8 message_page[][256];
#define TRACE_VALUE(title, value, digits) if (script_trace & 3) { ShowDebugValue(title, value, digits); }
void ShowDebugValue(u8 *title, s32 value, s32 digits);
void ReportWorldWindowError(u8 *message);
s32 OpenWorldWindow(s16 window, s16 text);
void GrowWorldWindow(s16 window);
void ScrollWorldWindowLine(s16 window);
typedef struct {
    u8 on;                  /* 0x00 */
    u8 running;             /* 0x01 */
    u8 random;              /* 0x02  place in the table of random bytes */
    s8 shift;               /* 0x03  how far off the screen is now */
    s16 size;               /* 0x04 */
    s16 from;               /* 0x06 */
    s16 to;                 /* 0x08 */
    s16 steps;              /* 0x0A */
    s16 step;               /* 0x0C */
} FieldShake;
typedef struct {
    u8 buffer;              /* 0x00  which of the two pictures is drawn */
    SHARED u8 request;      /* 0x01  what the field asks the program for */
    s16 requestValue;       /* 0x02 */
    s16 entryX;             /* 0x04  0x7FFF: the middle of the triangle */
    s16 entryY;             /* 0x06 */
    u8 unk08[2];
    s16 scrollToX;          /* 0x0A */
    s16 scrollToY;          /* 0x0C */
    u8 unk0E[2];
    s16 scale;              /* 0x10 */
    u8 focusSteps;          /* 0x12 */
    u8 focusStep;           /* 0x13 */
    u8 focusMode;           /* 0x14  0: none, 1: even, 2: smooth, 3: done */
    u8 unk15;
    s16 focusHeight;        /* 0x16 */
    s16 focusFrom;          /* 0x18 */
    s16 focusTo;            /* 0x1A */
    u8 unk1C;
    u8 scrollMode;          /* 0x1D */
    u8 scrollModel;         /* 0x1E  the model the view goes to */
    u8 scrollState;         /* 0x1F  0: begins, 1: goes on, 2: done */
    u16 scrollSteps;        /* 0x20 */
    u16 entryTriangle;      /* 0x22 */
    u16 entryDirection;     /* 0x24 */
    SHARED s16 requestState;        /* 0x26 */
    s16 modelCount;         /* 0x28 */
    SHARED s16 playerSlot;  /* 0x2A */
    s16 idleAnim;           /* 0x2C */
    s16 walkAnim;           /* 0x2E */
    s16 runAnim;            /* 0x30 */
    u8 playerLocked;        /* 0x32 */
    u8 animsStopped;        /* 0x33 */
    u8 menuOff;             /* 0x34 */
    u8 clearedPart;
    u8 gatewaysOff;         /* 0x36 */
    u8 scriptFlag;          /* 0x37 */
    u8 mapHidden;           /* 0x38 */
    u8 movieCameraOff;      /* 0x39 */
    u8 backgroundMovie;     /* 0x3A */
    u8 encountersOff;       /* 0x3B */
    u8 encounterTable;      /* 0x3C */
    u8 unk3D[0x48 - 0x3D];
    SHARED s32 fieldMusic;  /* 0x48 */
    SHARED u16 fadeMode;    /* 0x4C */
    s16 fadeAmount;         /* 0x4E */
    s16 fadeSpeed;          /* 0x50 */
    s16 fadeRed, fadeGreen, fadeBlue;           /* 0x52 */
    u8 unk58[0x64 - 0x58];
    s16 previousField;      /* 0x64 */
    u8 unk66[2];
    u32 keysHeld;           /* 0x68 */
    u32 keysHeldBefore;     /* 0x6C */
    u32 keysPressed;        /* 0x70 */
    u32 keysReleased;       /* 0x74 */
    u32 mappedKeysHeld;     /* 0x78  after the player's own settings */
    u32 mappedKeysHeldBefore;       /* 0x7C */
    u32 mappedKeysPressed;  /* 0x80 */
    u32 mappedKeysReleased; /* 0x84 */
    u16 movieFrame;
    FieldShake shakeX;      /* 0x8A */
    FieldShake shakeY;      /* 0x98 */
    s16 layer3ScrollSpeedX, layer3ScrollSpeedY; /* 0xA6 */
    s16 layer4ScrollSpeedX, layer4ScrollSpeedY; /* 0xAA */
    u16 layer4Depth;        /* 0xAE */
    u16 layer3Depth;        /* 0xB0 */
    u8 triangleLocks[0x40]; /* 0xB2 */
    SHARED u8 tileGroupStates[0x40];            /* 0xF2  a bit for each state of a group of tiles */
} FieldState;
#define BUTTON 0x20         /* the button that goes on, among the mapped keys */
extern FieldState *fieldState;
extern s16 window_page_way[];
void ScrollWorldWindowPage(s16 window);
void ClearWorldWindowPage(s16 window);

/*
 * @routine world 800B962C OpenWorldWindow
 * WHAT IT DOES: Opens a window for a text.
 * HOW: A window another entity holds is left alone. The window begins with a quarter of its size, not under 8, and an
 *      empty page. The table in front of the texts says where the text begins.
 * Entry: the window, the text's number. Exit: 1 when the map has no texts, else 0.
 */
s32 OpenWorldWindow(s16 window, s16 text)
{
    if (!message_texts) {
        ReportWorldWindowError("No mes data!");
        return 1;
    }
    if (windowOwner[window] != NOBODY) {
        TRACE_VALUE("mes busy=", window, 1)
        return 0;
    }
    windowOwner[window] = currentEntity;
    fieldWindows[window].shownWidth = fieldWindows[window].width / 4;
    fieldWindows[window].shownHeight = fieldWindows[window].height / 4;
    if (fieldWindows[window].shownHeight < 8) {
        fieldWindows[window].shownHeight = 8;
    }
    if (fieldWindows[window].shownWidth < 8) {
        fieldWindows[window].shownWidth = 8;
    }
    fieldWindows[window].text = message_page[window];
    fieldWindows[window].textScroll = 0;
    fieldWindows[window].shownLength = 0;
    fieldWindows[window].textLength = 0;
    fieldWindows[window].lineCount = 0;
    fieldWindows[window].cursorShown = 0;
    message_page[window][0] = END;
    message_from[window] = message_texts;
    message_from[window] += message_texts[text * 2 + 2];
    message_from[window] += message_texts[text * 2 + 3] << 8;
    openWindowCount++;
    message_hold_frames[window] = 1;
    message_credit[window] = 0;
    window_lines_up[window] = 0;
    message_name_at[window] = 0;
    message_number[window] = 0;
    message_number_at[window] = -1;
    fieldWindows[window].state = WINDOW_OPENS;
    return 0;
}

/*
 * @routine world 800B98F0 GrowWorldWindow
 * WHAT IT DOES: Opens a window by one step.
 * HOW: Each step adds a quarter of the full size, until it is reached. Then the writing begins.
 * Entry: the window. Exit: nothing.
 */
void GrowWorldWindow(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        TRACE_VALUE("mes busy=", window, 1)
        return;
    }
    fieldWindows[window].shownWidth += fieldWindows[window].width / 4;
    if (fieldWindows[window].shownWidth < 8) {
        fieldWindows[window].shownWidth = 8;
    }
    if (fieldWindows[window].width < fieldWindows[window].shownWidth) {
        fieldWindows[window].shownWidth = fieldWindows[window].width;
    }
    fieldWindows[window].shownHeight += fieldWindows[window].height / 4;
    if (fieldWindows[window].shownHeight < 8) {
        fieldWindows[window].shownHeight = 8;
    }
    if (fieldWindows[window].height < fieldWindows[window].shownHeight) {
        fieldWindows[window].shownHeight = fieldWindows[window].height;
    }
    if (fieldWindows[window].shownWidth == fieldWindows[window].width
        && fieldWindows[window].shownHeight == fieldWindows[window].height) {
        fieldWindows[window].state = WINDOW_WRITES;
    }
}

/*
 * @routine world 800BA938 ScrollWorldWindowLine
 * WHAT IT DOES: Moves the text of a full window up by one line.
 * HOW: Two points each frame until a multiple of 16 is reached. Then the writing goes on.
 * Entry: the window. Exit: nothing.
 */
void ScrollWorldWindowLine(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        TRACE_VALUE("mes busy=", window, 1)
        return;
    }
    if (fieldWindows[window].textScroll & 0xF) {
        fieldWindows[window].textScroll -= 2;
    } else {
        fieldWindows[window].state = WINDOW_WRITES;
    }
}

/*
 * @routine world 800BAA00 ScrollWorldWindowPage
 * WHAT IT DOES: Moves a whole page up and out of its window.
 * HOW: The speed is a quarter of how long the button has been held. When the page is out a new one begins.
 * Entry: the window. Exit: nothing.
 */
void ScrollWorldWindowPage(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        TRACE_VALUE("mes busy=", window, 1)
        return;
    }
    if (fieldWindows[window].textScroll + window_page_way[window] > 0) {
        fieldWindows[window].textScroll -= message_hold_frames[window] >> 2;
        if (fieldState->mappedKeysHeld & BUTTON) {
            message_hold_frames[window]++;
            if (message_hold_frames[window] > 128) {
                message_hold_frames[window] = 128;
            }
        } else {
            message_hold_frames[window]--;
            if (message_hold_frames[window] <= 1) {
                message_hold_frames[window] = 1;
            }
        }
    } else {
        fieldWindows[window].state = WINDOW_NEW_PAGE;
    }
}

/*
 * @routine world 800BAB60 ClearWorldWindowPage
 * WHAT IT DOES: Begins an empty page in a window.
 * HOW: Clears the lengths and the place of the text, and goes on writing.
 * Entry: the window. Exit: nothing.
 */
void ClearWorldWindowPage(s16 window)
{
    if (windowOwner[window] != currentEntity) {
        TRACE_VALUE("mes busy=", window, 1)
        return;
    }
    fieldWindows[window].state = WINDOW_WRITES;
    fieldWindows[window].textLength = 0;
    fieldWindows[window].shownLength = 0;
    fieldWindows[window].textScroll = 0;
    fieldWindows[window].lineCount = 0;
    message_page[window][0] = END;
    window_lines_up[window] = 0;
    message_hold_frames[window] = 1;
}
