/* The windows with text the makers of the field had on the screen: opening, filling and drawing them.
 * Only the American release has them. */
#ifndef JAPAN
#include "ff7.h"
#include "message_windows.h"
#include "debug_windows.h"

/* The six windows. */
#define ERROR_WINDOW 0
#define DETAIL_WINDOW 1
#define VALUE_WINDOW 2
#define WORD_WINDOW 3
#define ACTOR_WINDOW 4
#define MENU_WINDOW 5

#define EVENTS_ALL 3
#define LETTER_PAGE_X 960
#define LETTER_PAGE_Y 256

extern u8 script_run_mode;
extern u8 debug_windows_set_to_4;
extern u8 debug_windows_set_to_8;
extern u8 script_trace_choice;
extern u8 script_step_wanted;
extern u8 script_trace_line[];
extern u8 actor_title[];
extern u8 word_title[];

/*
 * @us-routine field 800D7D6C DebugWindowsInit
 * WHAT IT DOES: Makes the windows of the makers ready: none is shown, and everything they are drawn with is prepared.
 * HOW: Letters are sprites of 8 points without shading, the ground of a window is a half transparent tile, the frame
 *      is made of lines. The eight colours of the letters are palettes one above the other.
 * Entry: nothing. Exit: nothing.
 */
void DebugWindowsInit(void)
{
    s32 i;
    u16 page;
    RECT unused[4];

    for (i = 0; i < DEBUG_WINDOW_COUNT; i++) {
        debug_windows[i].state = DEBUG_FREE;
    }
    debug_windows_changed = 1;
    debug_set = 0;
    debug_window_in_front = 0;
    debug_ground_mode = 0;
    for (i = 0; i < LETTER_COUNT; i++) {
        setSprt8(&debug_letters[0][i]);
        setSprt8(&debug_letters[1][i]);
        setShadeTex(&debug_letters[0][i], 1);
        setShadeTex(&debug_letters[1][i], 1);
    }
    for (i = 0; i < 8; i++) {
        debug_letter_palettes[i] = getClut(256, 487 - i);
    }
    for (i = 0; i < FILL_COUNT; i++) {
        setTile(&debug_grounds[0][i]);
        setTile(&debug_grounds[1][i]);
        setSemiTrans(&debug_grounds[0][i], 1);
        setSemiTrans(&debug_grounds[1][i], 1);
    }
    for (i = 0; i < LINE_COUNT; i++) {
        setLineF3(&debug_lines[0][i]);
        setLineF3(&debug_lines[1][i]);
    }
    page = getTPage(0, 0, LETTER_PAGE_X, LETTER_PAGE_Y);
    for (i = 0; i < MODE_COUNT; i++) {
        SetDrawMode(&debug_modes[0][i], 0, 0, page, NULL);
        SetDrawMode(&debug_modes[1][i], 0, 0, page, NULL);
    }
}

/*
 * @us-routine field 800D7F9C DebugWindowsLayout
 * WHAT IT DOES: Lays out the windows of the monitor and switches it off.
 * HOW: Window 5 is a menu with the author and the name of the field's script, window 4 shows the entity that runs,
 *      window 3 its opcode. Window 1 is a tall one with the title for an entity.
 *      Each is hidden with its text until it is opened again.
 * Entry: nothing. Exit: nothing.
 */
void DebugWindowsLayout(void)
{
    DebugWindowOpen(MENU_WINDOW, 108, 0, 108, 82);
    TextCopyLine(script_trace_line, "Authr:");
    TextAppend(script_trace_line, fieldScript->author);
    DebugWindowPrint(MENU_WINDOW, script_trace_line);
    TextCopyLine(script_trace_line, "Event:");
    TextAppend(script_trace_line, fieldScript->name);
    DebugWindowPrint(MENU_WINDOW, script_trace_line);
    DebugWindowPrint(MENU_WINDOW, "  Go");
    DebugWindowPrint(MENU_WINDOW, "  Stop");
    DebugWindowPrint(MENU_WINDOW, "  Step");
    DebugWindowSetLine(MENU_WINDOW, 5, "  Actor OFF");
    DebugWindowSetLine(MENU_WINDOW, 6, "  Info  OFF");
    DebugWindowHide(MENU_WINDOW);
    DebugWindowOpen(ACTOR_WINDOW, 108, 82, 108, 82);
    DebugWindowPrint(ACTOR_WINDOW, actor_title);
    DebugWindowHide(ACTOR_WINDOW);
    DebugWindowOpen(WORD_WINDOW, 108, 164, 108, 92);
    DebugWindowPrint(WORD_WINDOW, word_title);
    DebugWindowHide(WORD_WINDOW);
    DebugWindowOpen(DETAIL_WINDOW, 0, 0, 108, 202);
    DebugWindowPrint(DETAIL_WINDOW, actor_title);
    DebugWindowHide(DETAIL_WINDOW);
    script_run_mode = EVENTS_ALL;
    debug_windows_set_to_4 = 4;
    debug_windows_set_to_8 = 8;
    script_trace_choice = 0;
    script_trace = 0;
    script_step_wanted = 0;
    debug_window_in_front = MENU_WINDOW;
    DebugWindowChooseLine(MENU_WINDOW, 4);
}

/*
 * @us-routine field 800D8194 DebugWindowOpenFree
 * WHAT IT DOES: Opens the first window that is not shown, or number 0 when all are. Nothing is known to call it.
 * HOW: Sets its place and size and empties it.
 * Entry: its corner, its width and height. Exit: the window.
 */
s16 DebugWindowOpenFree(s16 x, s16 y, s16 width, s16 height)
{
    s16 i;

    for (i = 0; i < DEBUG_WINDOW_COUNT; i++) {
        if (debug_windows[i].state != DEBUG_SHOWN) {
            DebugWindowPlace(i, x, y, width, height);
            DebugWindowClear(i);
            return i;
        }
    }
    DebugWindowPlace(0, x, y, width, height);
    DebugWindowClear(0);
    return 0;
}

/*
 * @us-routine field 800D828C DebugWindowOpen
 * WHAT IT DOES: Opens a window at a place.
 * HOW: One that was hidden with its text is shown with it, any other is emptied.
 * Entry: the window, its corner, its width and height. Exit: nothing.
 */
void DebugWindowOpen(s16 window, s16 x, s16 y, s16 width, s16 height)
{
    DebugWindowPlace(window, x, y, width, height);
    if (debug_windows[window].state != DEBUG_KEPT) {
        DebugWindowClear(window);
    } else {
        debug_windows[window].state = DEBUG_SHOWN;
        debug_windows_changed = 1;
    }
}

/*
 * @us-routine field 800D8334 DebugWindowPlace
 * WHAT IT DOES: Sets the place and size of a window.
 * HOW: Stores them and has the windows drawn again.
 * Entry: the window, its corner, its width and height. Exit: nothing.
 */
void DebugWindowPlace(s16 window, s16 x, s16 y, s16 width, s16 height)
{
    debug_windows[window].x = x;
    debug_windows[window].y = y;
    debug_windows[window].width = width;
    debug_windows[window].height = height;
    debug_windows_changed = 1;
}

/*
 * @us-routine field 800D83A8 DebugWindowMove
 * WHAT IT DOES: Moves a window by a distance. Nothing is known to call it.
 * HOW: Adds it to the corner and has the windows drawn again.
 * Entry: the window, the way across, the way down. Exit: nothing.
 */
void DebugWindowMove(s16 window, s16 x, s16 y)
{
    debug_windows[window].x += x;
    debug_windows[window].y += y;
    debug_windows_changed = 1;
}

/*
 * @us-routine field 800D8420 DebugWindowResize
 * WHAT IT DOES: Makes a window larger or smaller. Nothing is known to call it.
 * HOW: Adds to its size and has the windows drawn again.
 * Entry: the window, what is added to the width, to the height. Exit: nothing.
 */
void DebugWindowResize(s16 window, s16 width, s16 height)
{
    debug_windows[window].width += width;
    debug_windows[window].height += height;
    debug_windows_changed = 1;
}

/*
 * @us-routine field 800D8498 DebugWindowIsShown
 * WHAT IT DOES: Says whether a window is shown. Nothing is known to call it.
 * HOW: Its state is 0 then.
 * Entry: the window. Exit: 1 or 0.
 */
s32 DebugWindowIsShown(s16 window)
{
    return debug_windows[window].state == DEBUG_SHOWN;
}

/*
 * @us-routine field 800D84CC DebugWindowClear
 * WHAT IT DOES: Empties a window and shows it.
 * HOW: Every line becomes an empty text in the first colour. The ground is dark blue, no line is chosen, and the next
 *      text goes to the first line.
 * Entry: the window. Exit: nothing.
 */
void DebugWindowClear(s16 window)
{
    s32 i;

    for (i = 0; i < DEBUG_LINE_COUNT; i++) {
        debug_windows[window].text[i][0] = 0;
        debug_windows[window].colors[i] = 0;
    }
    debug_windows[window].red = 7;
    debug_windows[window].green = 15;
    debug_windows[window].blue = 31;
    debug_windows[window].chosenLine = 0;
    debug_windows[window].nextLine = 0;
    debug_windows[window].state = DEBUG_SHOWN;
    debug_windows_changed = 1;
}

/*
 * @us-routine field 800D85C0 DebugWindowsSwap
 * WHAT IT DOES: Changes to the other set of what the windows are drawn with.
 * HOW: Nothing of that set is used yet, so the four counts are cleared.
 * Entry: nothing. Exit: nothing.
 */
void DebugWindowsSwap(void)
{
    debug_letter_count = 0;
    debug_ground_count = 0;
    debug_line_count = 0;
    debug_mode_count = 0;
    debug_set ^= 1;
}

/*
 * @us-routine field 800D85FC DebugWindowsDraw
 * WHAT IT DOES: Draws the windows of the makers. Nothing is known to call it.
 * HOW: They are built again only when something has changed. Each window has a place in a small ordering table of its
 *      own, a later one over an earlier one, and the whole table goes into the caller's.
 * Entry: the place in an ordering table. Exit: nothing.
 */
void DebugWindowsDraw(u32 *ot)
{
    s32 i;

    if (debug_windows_changed) {
        DebugWindowsSwap();
        ClearOTag(debug_tables[debug_set], DEBUG_WINDOW_COUNT + 1);
        for (i = 0; i < DEBUG_WINDOW_COUNT; i++) {
            if (debug_windows[i].state == DEBUG_SHOWN) {
                DebugWindowBuild(i);
            }
        }
        debug_windows_changed = 0;
    }
    setaddr(&debug_tables[debug_set][DEBUG_WINDOW_COUNT], getaddr(ot));
    setaddr(ot, debug_tables[debug_set]);
}

/* The next line and tile of the set that is built, and the way of the window into its table. */
#define NEXT_LINE debug_lines[debug_set][debug_line_count]
#define NEXT_FILL debug_grounds[debug_set][debug_ground_count]
#define NEXT_MODE debug_modes[debug_set][debug_mode_count]
#define NEXT_LETTER debug_letters[debug_set][debug_letter_count]
#define TABLE debug_tables[debug_set][window]
#define WINDOW debug_windows[window]

/*
 * @us-routine field 800D8710 DebugWindowBuild
 * WHAT IT DOES: Builds everything one window is drawn with.
 * HOW: First the letters of all lines that fit, 10 points apart. Then the bar of the chosen line, a lit edge and a
 *      tile; without one, a dark line below the line that was written last. Then the frame, two lines dark and two
 *      light, and the ground. The window debug_window_in_front has a stronger frame and a brighter ground. The ground has a mode:
 *      1 half transparent, 2 full, others none. A new drawing mode for the letters comes last, so it is drawn first.
 * Entry: the window. Exit: nothing.
 */
void DebugWindowBuild(s16 window)
{
    s16 line;
    s16 y;

    if (debug_line_count < LINE_COUNT) {
        line = 0;
        for (y = WINDOW.y + 2; y < WINDOW.y + WINDOW.height - 8; y += 10) {
            DebugWindowLetters(window, line, WINDOW.text[line], WINDOW.x + 2, y);
            line++;
        }
        if (WINDOW.chosenLine != 0) {
            setXY3(&NEXT_LINE,
                   WINDOW.x + 2, WINDOW.y + (WINDOW.chosenLine - 1) * 10 + 10,
                   WINDOW.x - 2 + WINDOW.width, WINDOW.y + (WINDOW.chosenLine - 1) * 10 + 10,
                   WINDOW.x - 2 + WINDOW.width, WINDOW.y + (WINDOW.chosenLine - 1) * 10);
            setRGB0(&NEXT_LINE, WINDOW.red | 0x3F, WINDOW.green >> 1, WINDOW.blue);
            addPrim(&TABLE, &NEXT_LINE);
            debug_line_count++;
            setXY3(&NEXT_LINE,
                   WINDOW.x + 2, WINDOW.y + (WINDOW.chosenLine - 1) * 10 + 10,
                   WINDOW.x + 2, WINDOW.y + (WINDOW.chosenLine - 1) * 10,
                   WINDOW.x - 2 + WINDOW.width, WINDOW.y + (WINDOW.chosenLine - 1) * 10);
            setRGB0(&NEXT_LINE, (WINDOW.red << 2) | 0x7F, WINDOW.green | 0x3F, (WINDOW.blue << 1) | 0x3F);
            addPrim(&TABLE, &NEXT_LINE);
            debug_line_count++;
            setXY0(&NEXT_FILL, WINDOW.x + 2, WINDOW.y + (WINDOW.chosenLine - 1) * 10);
            setWH(&NEXT_FILL, WINDOW.width - 4, 10);
            setRGB0(&NEXT_FILL, (WINDOW.red << 1) | 0x7F, WINDOW.green >> 1, WINDOW.blue | 0x3F);
            addPrim(&TABLE, &NEXT_FILL);
            debug_ground_count++;
        } else {
            if (WINDOW.nextLine != 0) {
                line = WINDOW.nextLine - 1;
            } else {
                line = (WINDOW.height + 2) / 10 - 1;
            }
            setXY3(&NEXT_LINE,
                   WINDOW.x + 2, WINDOW.y + line * 10 + 10,
                   WINDOW.x - 2 + WINDOW.width, WINDOW.y + line * 10 + 10,
                   WINDOW.x - 2 + WINDOW.width, WINDOW.y + line * 10);
            setRGB0(&NEXT_LINE, (WINDOW.red >> 1) | 0x3F, (WINDOW.green << 2) | 0x7F, WINDOW.blue | 0x3F);
            addPrim(&TABLE, &NEXT_LINE);
            debug_line_count++;
        }
        setXY3(&NEXT_LINE,
               WINDOW.x, WINDOW.y + WINDOW.height,
               WINDOW.x + WINDOW.width, WINDOW.y + WINDOW.height,
               WINDOW.x + WINDOW.width, WINDOW.y);
        if (window == debug_window_in_front) {
            setRGB0(&NEXT_LINE, WINDOW.red >> 1, WINDOW.green >> 1, WINDOW.blue >> 1);
        } else {
            setRGB0(&NEXT_LINE, WINDOW.red, WINDOW.green, WINDOW.blue);
        }
        addPrim(&TABLE, &NEXT_LINE);
        debug_line_count++;
        setXY3(&NEXT_LINE,
               WINDOW.x, WINDOW.y + WINDOW.height,
               WINDOW.x, WINDOW.y,
               WINDOW.x + WINDOW.width, WINDOW.y);
        if (window == debug_window_in_front) {
            setRGB0(&NEXT_LINE, (WINDOW.red << 2) | 0x7F, (WINDOW.green << 2) | 0x7F, (WINDOW.blue << 2) | 0x7F);
        } else {
            setRGB0(&NEXT_LINE, (WINDOW.red << 1) | 0x3F, (WINDOW.green << 1) | 0x3F, (WINDOW.blue << 1) | 0x3F);
        }
        addPrim(&TABLE, &NEXT_LINE);
        debug_line_count++;
        setXY0(&NEXT_FILL, WINDOW.x, WINDOW.y);
        setWH(&NEXT_FILL, WINDOW.width, WINDOW.height);
        if (window == debug_window_in_front) {
            setRGB0(&NEXT_FILL, WINDOW.red << 1, WINDOW.green << 1, WINDOW.blue << 1);
        } else {
            setRGB0(&NEXT_FILL, WINDOW.red, WINDOW.green, WINDOW.blue);
        }
        switch (debug_ground_mode) {
        case 1:
            setSemiTrans(&NEXT_FILL, 1);
            addPrim(&TABLE, &NEXT_FILL);
            debug_ground_count++;
            break;
        case 2:
            setSemiTrans(&NEXT_FILL, 0);
            addPrim(&TABLE, &NEXT_FILL);
            debug_ground_count++;
            break;
        case 3:
            break;
        }
        addPrim(&TABLE, &NEXT_MODE);
        debug_mode_count++;
    }
}

/*
 * @us-routine field 800D9C04 DebugWindowLetters
 * WHAT IT DOES: Builds the letters of one line of a window.
 * HOW: Stops at the right edge or when all sprites are used. The picture has 16 letters of 8 points in a row; the
 *      signs lie at places of their own. Small letters are drawn as capitals.
 * Entry: the window, the line, its text, the place of the first letter. Exit: nothing.
 */
void DebugWindowLetters(s16 window, s16 line, u8 *text, s32 x, s32 y)
{
    u8 letter;

    while (*text != 0) {
        if (x > WINDOW.x + WINDOW.width - 8) {
            break;
        }
        if (debug_letter_count >= LETTER_COUNT) {
            break;
        }
        switch (*text) {
        case ' ':
            letter = 63;
            break;
        case ':':
            letter = 213;
            break;
        case '.':
            letter = 178;
            break;
        case '+':
            letter = 179;
            break;
        case '/':
            letter = 212;
            break;
        case '-':
            letter = 208;
            break;
        case '*':
            letter = 207;
            break;
        case '!':
            letter = 174;
            break;
        case '?':
            letter = 175;
            break;
        case '=':
            letter = 218;
            break;
        case '#':
            letter = 214;
            break;
        case '>':
            letter = 217;
            break;
        default:
            if (*text < 0x3A) {
                letter = *text + 3;
            } else if (*text >= 'a') {
                letter = *text + 0x53;
            } else {
                letter = *text + 0x73;
            }
        }
        setUV0(&NEXT_LETTER, (letter & 15) * 8 + 128, (letter >> 4) * 8 + 128);
        setXY0(&NEXT_LETTER, x, y);
        NEXT_LETTER.clut = debug_letter_palettes[WINDOW.colors[line]];
        addPrim(&TABLE, &NEXT_LETTER);
        debug_letter_count++;
        text++;
        x += 8;
    }
}

/*
 * @us-routine field 800D9F00 DebugWindowPrint
 * WHAT IT DOES: Writes a text in the next line of a window.
 * HOW: After the last line that fits it begins at the first one again.
 * Entry: the window, the text. Exit: 1.
 */
s32 DebugWindowPrint(s16 window, u8 *text)
{
    TextCopyLine(WINDOW.text[WINDOW.nextLine], text);
    WINDOW.nextLine++;
    if (WINDOW.nextLine > (WINDOW.height - 8) / 10) {
        WINDOW.nextLine = 0;
    }
    debug_windows_changed = 1;
    return 1;
}

/*
 * @us-routine field 800D9FFC DebugWindowPrintColored
 * WHAT IT DOES: Writes a coloured text in the next line of a window. Nothing is known to call it.
 * HOW: As DebugWindowPrint.
 * Entry: the window, the text, the colour from 0 to 7. Exit: 1.
 */
s32 DebugWindowPrintColored(s16 window, u8 *text, u8 color)
{
    TextCopyLine(WINDOW.text[WINDOW.nextLine], text);
    WINDOW.colors[WINDOW.nextLine] = color;
    WINDOW.nextLine++;
    if (WINDOW.nextLine > (WINDOW.height - 8) / 10) {
        WINDOW.nextLine = 0;
    }
    debug_windows_changed = 1;
    return 1;
}

/*
 * @us-routine field 800DA124 DebugWindowSetLine
 * WHAT IT DOES: Writes a text in a chosen line of a window.
 * HOW: Copies it and has the windows drawn again.
 * Entry: the window, the line, the text. Exit: 1.
 */
s32 DebugWindowSetLine(s16 window, s16 line, u8 *text)
{
    TextCopyLine(WINDOW.text[line], text);
    debug_windows_changed = 1;
    return 1;
}

/*
 * @us-routine field 800DA194 DebugWindowLineColor
 * WHAT IT DOES: Sets the colour of a line of a window.
 * HOW: Stores it.
 * Entry: the window, the line, the colour from 0 to 7. Exit: 1.
 */
s32 DebugWindowLineColor(s16 window, s16 line, u8 color)
{
    WINDOW.colors[line] = color;
    return 1;
}

/*
 * @us-routine field 800DA1D4 DebugWindowChooseLine
 * WHAT IT DOES: Chooses the line of a window that has the bar.
 * HOW: Stores it and has the windows drawn again.
 * Entry: the window, the line, counted from 1; 0 for none. Exit: nothing.
 */
void DebugWindowChooseLine(s16 window, s16 line)
{
    WINDOW.chosenLine = line;
    debug_windows_changed = 1;
}

/*
 * @us-routine field 800DA214 DebugWindowColor
 * WHAT IT DOES: Sets the colour of a window that is shown.
 * HOW: Stores it and has the windows drawn again.
 * Entry: the window, its red, green and blue. Exit: nothing.
 */
void DebugWindowColor(s16 window, u8 red, u8 green, u8 blue)
{
    if (WINDOW.state == DEBUG_SHOWN) {
        WINDOW.red = red;
        WINDOW.green = green;
        WINDOW.blue = blue;
        debug_windows_changed = 1;
    }
}

/*
 * @us-routine field 800DA28C DebugWindowClose
 * WHAT IT DOES: Closes a window. Nothing is known to call it.
 * HOW: Its state becomes 1.
 * Entry: the window. Exit: nothing.
 */
void DebugWindowClose(s16 window)
{
    WINDOW.state = DEBUG_FREE;
    debug_windows_changed = 1;
}

/*
 * @us-routine field 800DA2CC DebugWindowHide
 * WHAT IT DOES: Hides a window and keeps its text for the next time it is opened.
 * HOW: Its state becomes 2.
 * Entry: the window. Exit: nothing.
 */
void DebugWindowHide(s16 window)
{
    WINDOW.state = DEBUG_KEPT;
    debug_windows_changed = 1;
}

/*
 * @us-routine field 800DA310 DebugWindowsGroundMode
 * WHAT IT DOES: Changes how the ground of the windows is drawn. Nothing is known to call it.
 * HOW: Goes through the four modes.
 * Entry: nothing. Exit: nothing.
 */
void DebugWindowsGroundMode(void)
{
    debug_ground_mode = (debug_ground_mode + 1) & 3;
}

#endif
