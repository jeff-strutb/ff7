/* What the files message_*.c share: the text windows of the field, the texts of the field file and what each window
 * remembers while a text is written. */
#ifndef MESSAGE_WINDOWS_H
#define MESSAGE_WINDOWS_H

#include "field_loop.h"

/* One text window. 0x30 bytes. */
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

/* What a window is doing. */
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

/* The script section of the field file, up to the names of the entities. */
typedef struct {
    u8 unk00[4];
    u16 textsAt;            /* 0x04  0: the field has no texts */
    u8 unk06[10];
    u8 author[8];           /* 0x10 */
    u8 name[8];             /* 0x18 */
} FieldScript;

#define BUTTON 0x20         /* the button that goes on, among the mapped keys */
#define KEY_UP 0x1000
#define KEY_DOWN 0x4000
#define NOBODY 255          /* no entity, an empty place in the party */

/* Codes in a text. */
#define END 0xFF
#define NEW_LINE 0xE7
#define FIRST_NAME 0xEA     /* nine characters by number, then the three of the party */
#define FIRST_MEMBER 0xF3
#ifdef JAPAN
#define NAME_LENGTH 6
#define SPACE 63
#define UNKNOWN_LETTER 0xD2
#else
#define NAME_LENGTH 9
#define SPACE 0
#define UNKNOWN_LETTER 169
#endif

extern FieldWindow fieldWindows[];
extern u8 windowOwner[];
extern u8 currentEntity;
extern u8 openWindowCount;
extern u8 *field_texts;
extern FieldState *fieldState;
extern FieldScript *fieldScript;
extern u8 script_trace;
extern u8 mapName[];
extern u8 number_letters[];

/* What a window remembers, a place for each of the four windows. */
extern s16 window_hold_frames[];
extern s16 window_letter_credit[];
extern s16 window_rest_frames[];
extern s16 window_lines_up[];
extern s16 window_page_way[];
extern s16 window_name_at[];
extern s16 window_number[];
extern s16 window_number_at[];
extern u8 *window_text_from[];
extern u8 window_pages[][256];
extern u8 window_number_text[][16];
extern u8 messageVarBank[][8];
extern u16 messageVarPlace[][8];

/* The makers' trace, on the screen or in a file. It is off in the game. */
#ifdef JAPAN                    /* that release was built without the trace */
#define TRACE_VALUE(title, value, digits)
#else
#define TRACE_VALUE(title, value, digits) if (script_trace & 3) { ScriptTraceValue(title, value, digits); }
#endif

void ScriptTraceValue(u8 *title, s32 value, s32 digits);
u8 *GetCharacterName(s32 character);

void ScriptErrorShow(u8 *message);
void ResetFieldWindow(s16 window);
void PlayQuestionSound(void);
s32 OpenFieldWindow(s16 window, s16 text);
void GrowFieldWindow(s16 window);
void WriteFieldWindowText(s16 window);
void ScrollFieldWindowLine(s16 window);
void ScrollFieldWindowPage(s16 window);
void StartFieldWindowPage(s16 window);
s32 ShrinkFieldWindow(s16 window);
u16 ReadMessageVariable(s16 window);
void NumberToFieldText(u16 value, u8 *to);
void NumberToPaddedFieldText(u16 value, u8 *to);
void NumberToHexFieldText(u16 value, u8 *to);

#endif
