/* The windows with text the makers of the field had on the screen: for the trace of the scripts, for the monitor and
 * for errors. They are drawn over the picture with small letters. */
#ifndef DEBUG_WINDOWS_H
#define DEBUG_WINDOWS_H

#define DEBUG_WINDOW_COUNT 6
#define DEBUG_LINE_COUNT 24

/* One window. 0x17A bytes. */
typedef struct {
    s16 x, y, width, height;                /* 0x000 */
    u8 red, green, blue;                    /* 0x008 */
    u8 unk0B;
    s16 nextLine;                           /* 0x00C  where the next text goes */
    s16 chosenLine;                         /* 0x00E  the line with a bar, counted from 1; 0: none */
    u8 text[DEBUG_LINE_COUNT][14];          /* 0x010 */
    u8 colors[DEBUG_LINE_COUNT];            /* 0x160 */
    u8 state;                               /* 0x178 */
    u8 unk179;
} DebugWindow;

/* state */
enum { DEBUG_SHOWN, DEBUG_FREE, DEBUG_KEPT };   /* kept: hidden, and shown with its old text when it is opened again */

/* Three points joined by lines. */
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; u32 pad; } LINE_F3;

#define setLineF3(p) setlen(p, 5), setcode(p, 0x48), (p)->pad = 0x55555555
#define setRGB0(p, r, g, b) (p)->r0 = (r), (p)->g0 = (g), (p)->b0 = (b)
#define setXY0(p, x, y) (p)->x0 = (x), (p)->y0 = (y)
#define setXY3(p, xa, ya, xb, yb, xc, yc) \
    (p)->x0 = (xa), (p)->y0 = (ya), (p)->x1 = (xb), (p)->y1 = (yb), (p)->x2 = (xc), (p)->y2 = (yc)
#define setWH(p, width, height) (p)->w = (width), (p)->h = (height)
#define setUV0(p, u, v) (p)->u0 = (u), (p)->v0 = (v)
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3F))
#define getTPage(depth, blend, x, y) \
    ((GetGraphType() == 1 || GetGraphType() == 2) \
         ? ((((depth) & 3) << 9) | (((blend) & 3) << 7) | (((y) & 0x300) >> 3) | (((x) & 0x3FF) >> 6)) \
         : ((((depth) & 3) << 7) | (((blend) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2)))

extern DebugWindow debug_windows[];

/* What is drawn, for each of the two pictures. */
#define LETTER_COUNT 344
#define LINE_COUNT 24
#define FILL_COUNT 12
#define MODE_COUNT 6
extern SPRT_8 debug_letters[][LETTER_COUNT];
extern LINE_F3 debug_lines[][LINE_COUNT];
extern TILE debug_grounds[][FILL_COUNT];
extern DR_MODE debug_modes[][MODE_COUNT];
extern u32 debug_tables[][DEBUG_WINDOW_COUNT + 1];

extern s16 debug_set;
extern s16 debug_letter_count;
extern s16 debug_line_count;
extern s16 debug_ground_count;
extern s16 debug_mode_count;
extern u16 debug_letter_palettes[];
extern s16 debug_ground_mode;
extern u8 debug_windows_changed;
extern u8 debug_window_in_front;

s32 GetGraphType(void);
void ClearOTag(u32 *ot, s32 count);
void SetDrawMode(DR_MODE *mode, s32 shown, s32 dither, s32 page, RECT *window);

void DebugWindowOpen(s16 window, s16 x, s16 y, s16 width, s16 height);
void DebugWindowPlace(s16 window, s16 x, s16 y, s16 width, s16 height);
void DebugWindowClear(s16 window);
void DebugWindowsSwap(void);
void DebugWindowBuild(s16 window);
void DebugWindowLetters(s16 window, s16 line, u8 *text, s32 x, s32 y);
s32 DebugWindowPrint(s16 window, u8 *text);
s32 DebugWindowSetLine(s16 window, s16 line, u8 *text);
void DebugWindowChooseLine(s16 window, s16 line);
void DebugWindowColor(s16 window, u8 red, u8 green, u8 blue);
void DebugWindowHide(s16 window);
void TextCopyLine(u8 *to, u8 *from);
void TextAppend(u8 *to, u8 *from);

#endif
