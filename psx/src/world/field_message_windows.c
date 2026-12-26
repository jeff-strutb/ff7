/* The same code as field/message_windows.c, with the addresses of world (tools/clone.py). */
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
extern FieldWindow fieldWindows[];
enum { DEBUG_SHOWN, DEBUG_FREE, DEBUG_KEPT };
extern u8 script_trace;
#define TRACE_VALUE(title, value, digits) if (script_trace & 3) { ShowDebugValue(title, value, digits); }
void ShowDebugValue(u8 *title, s32 value, s32 digits);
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
extern s16 message_wait[];
extern s16 window_lines_up[];
extern s16 window_page_way[];
s32 OpenWorldWindow(s16 window, s16 text);
void GrowWorldWindow(s16 window);
void WriteWorldWindowText(s16 window);
void ScrollWorldWindowLine(s16 window);
void ScrollWorldWindowPage(s16 window);
void ClearWorldWindowPage(s16 window);
s32 ShrinkWorldWindow(s16 window);
#define KEY_UP 0x1000
#define KEY_DOWN 0x4000
void PlayWorldChoiceSound(void);

/*
 * @routine world 800B89C4 AskWorldWindowToClose
 * WHAT IT DOES: Tells a window to close.
 * HOW: One that writes, waits for the button or moves a line up begins to shrink. While it opens the answer is 0, so it
 *      can be asked again. In the other states nothing happens and the answer is 1.
 * Entry: the window. Exit: 0 while it opens, else 1.
 */
s32 AskWorldWindowToClose(s16 window)
{
    switch (fieldWindows[window].state) {
    case WINDOW_OPENS:
        return 0;
    case WINDOW_WRITES:
    case WINDOW_FULL:
    case WINDOW_ENDED:
    case WINDOW_MOVES_UP:
    case WINDOW_ASKS_UP:
    case WINDOW_ASKS_ON:
        fieldWindows[window].state = WINDOW_CLOSES;
        return 1;
    default:
        return 1;
    }
}

/*
 * @routine world 800B8A5C SetWorldWindowStyle
 * WHAT IT DOES: Sets how a window is drawn and whether the player may close it.
 * HOW: Stores both.
 * Entry: the window, the style, the locks. Exit: nothing.
 */
void SetWorldWindowStyle(s16 window, s16 style, s16 locks)
{
    fieldWindows[window].style = style;
    fieldWindows[window].lockFlags = locks;
}

/*
 * @routine world 800B8B00 SetWorldWindowFrame
 * WHAT IT DOES: Sets the place and size of a window and keeps it on the screen.
 * HOW: It stays between 8 and 312 across and between 8 and 224 down. What lies outside is moved in and traced.
 * Entry: the window, its corner, its width and height. Exit: nothing.
 */
void SetWorldWindowFrame(s16 window, s16 x, s16 y, s16 width, s16 height)
{
    if (x < 8) {
        TRACE_VALUE("win limit x=", x, 2)
        x = 8;
    }
    if (x + width > 312) {
        TRACE_VALUE("win limit x=", x + width, 3)
        x = 312 - width;
    }
    if (y < 8) {
        TRACE_VALUE("win limit y=", y, 2)
        y = 8;
    }
    if (y + height > 224) {
        TRACE_VALUE("win limit y=", y + height, 3)
        y = 224 - height;
    }
    fieldWindows[window].x = x;
    fieldWindows[window].y = y;
    fieldWindows[window].width = width;
    fieldWindows[window].height = height;
}

/*
 * @routine world 800B8CBC MoveWorldWindow
 * WHAT IT DOES: Moves a window by a distance.
 * HOW: Adds it to the corner; the edge of the screen is not looked at.
 * Entry: the window, the way across, the way down. Exit: nothing.
 */
void MoveWorldWindow(s16 window, s16 x, s16 y)
{
    fieldWindows[window].x += x;
    fieldWindows[window].y += y;
}

/*
 * @routine world 800B8D20 SetWorldWindowHeight
 * WHAT IT DOES: Sets the height of a window.
 * HOW: Stores it.
 * Entry: the window, the height. Exit: nothing.
 */
void SetWorldWindowHeight(s16 window, s16 height)
{
    fieldWindows[window].height = height;
}

/*
 * @routine world 800B8D4C RunWorldWindow
 * WHAT IT DOES: Shows a message in a window, one step a frame, until it is closed.
 * HOW: The window's state says what is due: open, write, wait for the button, move the text, close. A window whose lock 1
 *      is set stays when the text has ended.
 * Entry: the window, the text's number. Exit: 1 when the message is over, else 0.
 */
s32 RunWorldWindow(u8 window, u8 text)
{
    switch (fieldWindows[window].state) {
    case WINDOW_CLOSED:
        if (OpenWorldWindow(window, text)) {
            return 1;
        }
        break;
    case WINDOW_OPENS:
        GrowWorldWindow(window);
        break;
    case WINDOW_WRITES:
        WriteWorldWindowText(window);
        break;
    case WINDOW_MOVES_UP:
        ScrollWorldWindowLine(window);
        break;
    case WINDOW_MOVES_OUT:
        ScrollWorldWindowPage(window);
        break;
    case WINDOW_ASKS_ON:
        if (fieldState->mappedKeysPressed & BUTTON) {
            fieldWindows[window].state = WINDOW_WRITES;
        }
        break;
    case WINDOW_RESTS:
        if (message_wait[window] == 0) {
            fieldWindows[window].state = WINDOW_WRITES;
        } else {
            message_wait[window]--;
        }
        break;
    case WINDOW_FULL:
        if (fieldState->mappedKeysPressed & BUTTON) {
            if (fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 - 1 + window_lines_up[window]) {
                fieldWindows[window].state = WINDOW_MOVES_UP;
                fieldWindows[window].textScroll -= 2;
                window_lines_up[window]++;
            }
        }
        break;
    case WINDOW_ENDED:
        if (!(fieldWindows[window].lockFlags & 1)) {
            if (fieldState->mappedKeysPressed & BUTTON) {
                fieldWindows[window].state = WINDOW_CLOSES;
                ShrinkWorldWindow(window);
            }
        }
        break;
    case WINDOW_ASKS_PAGE:
        if (fieldState->mappedKeysPressed & BUTTON) {
            ClearWorldWindowPage(window);
        }
        break;
    case WINDOW_ASKS_UP:
        if (fieldState->mappedKeysPressed & BUTTON) {
            fieldWindows[window].state = WINDOW_MOVES_OUT;
            window_page_way[window] = fieldWindows[window].lineCount * 16 + 17;
            fieldWindows[window].textScroll -= 2;
        }
        break;
    case WINDOW_NEW_PAGE:
        ClearWorldWindowPage(window);
        break;
    case WINDOW_CLOSES_5:
    case WINDOW_CLOSES:
        if (ShrinkWorldWindow(window)) {
            return 1;
        }
    }
    return 0;
}

/*
 * @routine world 800B90C0 RunWorldChoiceWindow
 * WHAT IT DOES: Shows a message with answers and gives the chosen one.
 * HOW: As RunWorldWindow. When the text has ended, the keys up and down move the hand between the first and the last
 *      line of the answers, with a sound, and the button takes one.
 * Entry: the window, the text's number, the first and last line of the answers, where the chosen line is kept.
 * Exit: 1 when the question is over, else 0.
 */
s32 RunWorldChoiceWindow(u8 window, u8 text, u8 first, u8 last, s16 *choice)
{
    switch (fieldWindows[window].state) {
    case WINDOW_CLOSED:
        if (OpenWorldWindow(window, text)) {
            return 1;
        }
        break;
    case WINDOW_OPENS:
        GrowWorldWindow(window);
        break;
    case WINDOW_WRITES:
        WriteWorldWindowText(window);
        break;
    case WINDOW_MOVES_UP:
        ScrollWorldWindowLine(window);
        break;
    case WINDOW_MOVES_OUT:
        ScrollWorldWindowPage(window);
        break;
    case WINDOW_ASKS_ON:
        if (fieldState->mappedKeysPressed & BUTTON) {
            fieldWindows[window].state = WINDOW_WRITES;
        }
        break;
    case WINDOW_RESTS:
        if (message_wait[window] == 0) {
            fieldWindows[window].state = WINDOW_WRITES;
        } else {
            message_wait[window]--;
        }
        break;
    case WINDOW_FULL:
        if (fieldState->mappedKeysPressed & BUTTON) {
            if (fieldWindows[window].lineCount == (fieldWindows[window].height - 9) / 16 - 1 + window_lines_up[window]) {
                fieldWindows[window].state = WINDOW_MOVES_UP;
                fieldWindows[window].textScroll -= 2;
                window_lines_up[window]++;
            }
        }
        break;
    case WINDOW_ENDED:
        if (!(fieldWindows[window].lockFlags & 1)) {
            fieldWindows[window].cursorShown = 1;
            if (fieldState->keysPressed & KEY_UP) {
                if (*choice > first) {
                    PlayWorldChoiceSound();
                }
                (*choice)--;
            }
            if (fieldState->keysPressed & KEY_DOWN) {
                if (*choice < last) {
                    PlayWorldChoiceSound();
                }
                (*choice)++;
            }
            if (*choice < first) {
                *choice = first;
            }
            if (*choice > last) {
                *choice = last;
            }
            fieldWindows[window].cursorX = 5;
            fieldWindows[window].cursorY = *choice * 16 + 6;
            if (fieldState->mappedKeysPressed & BUTTON) {
                PlayWorldChoiceSound();
                fieldWindows[window].state = WINDOW_CLOSES;
                ShrinkWorldWindow(window);
            }
        }
        break;
    case WINDOW_ASKS_PAGE:
        if (fieldState->mappedKeysPressed & BUTTON) {
            ClearWorldWindowPage(window);
        }
        break;
    case WINDOW_ASKS_UP:
        if (fieldState->mappedKeysPressed & BUTTON) {
            fieldWindows[window].state = WINDOW_MOVES_OUT;
            window_page_way[window] = fieldWindows[window].lineCount * 16 + 17;
            fieldWindows[window].textScroll -= 2;
        }
        break;
    case WINDOW_NEW_PAGE:
        ClearWorldWindowPage(window);
        break;
    case WINDOW_CLOSES_5:
    case WINDOW_CLOSES:
        if (ShrinkWorldWindow(window)) {
            fieldWindows[window].cursorShown = 0;
            return 1;
        }
        fieldWindows[window].cursorShown ^= 1;
    }
    return 0;
}
