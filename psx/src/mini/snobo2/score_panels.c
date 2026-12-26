/* The panels and titles over the picture in the snowboard game of the Gold Saucer: the menus, the points, the list of
 * the best times, the speed, and the words that flash up. */
#include "ff7.h"
/* saucer_board.h gives the fast RAM to one routine of this file without its type. */
#define DrawScorePanel func_800ABF3C_in_saucer_board_h
#include "saucer_board.h"
#undef DrawScorePanel
#include "../snobo/snobo_packets.h"

/* A panel with lines to choose from. */
typedef struct {
    s16 x;                      /* the middle of the lines, */
    s16 y;                      /* and the first one's height */
    s16 count;
    s16 width;
    s16 flashShift;             /* the chosen line flashes this many times faster, as a shift */
    s16 unk0A;
    u8 **lines;
} PanelMenu;

/* A letter's or sign's place in the picture, and its size. */
typedef struct {
    u32 picture;
    union {
        u32 all;
        u8 width;
    } size;
} PanelGlyph;

/* A picture that is shown at the end of a race. */
typedef struct {
    u32 xy;
    u32 picture;
    u32 size;
    u32 page;
} ResultPicture;

/* What drawing the panels keeps in the fast RAM. */
typedef struct {
    s32 value;                  /* how many lines are shown, then the colour of the frame's lines */
    s32 textColour;
    s32 unk08[30];
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    DVECTOR corner[4];          /* of a bent line, or a dot at the first */
} PanelWork;

typedef struct {
    u32 tag;
    u32 colour;
    s32 xy[4];
    u32 end;
} BentLine;

typedef struct {
    u32 tag;
    u32 colour;
    s32 xy;
} Dot;

#define PANEL_WORK ((PanelWork *)FAST_RAM)
#define PLAIN_COLOUR 0x787878

/* One brightness for red, green and blue. */
#define GREY(shade) ((shade) | ((shade) << 16 | (shade) << 8))

/* Turns a step from 0 to 31 into a brightness that goes up and down again. */
#define MAKE_FLASH(step) { \
    if ((step) > 16) { \
        (step) = 32 - (step); \
    } \
    (step) = (step) * 2 + 96; \
}

/* Packets are written as words here: a picture has five, the packet that sets the page has two. */
#define FILL_PICTURE(packet, colour, place, picture, size) { \
    (packet)[0] = 0x04000000; \
    (packet)[1] = (colour); \
    (packet)[2] = (place); \
    (packet)[3] = (picture); \
    (packet)[4] = (size); \
}

/* A title that flashes, and the packet that sets its page. The time is replaced by the title's colour. */
#define DRAW_TITLE(time, place, picture, size) { \
    u32 *packet; \
    s32 shade; \
    shade = (time) & 15; \
    if (shade > 8) { \
        shade = 16 - shade; \
    } \
    shade = shade * 16 + 64; \
    packet = saucer_packet; \
    (time) = GREY(shade); \
    FILL_PICTURE(packet, (time) | 0x66000000, place, picture, size); \
    LINK_PACKET(saucer_order_table, 1, packet); \
    packet += 5; \
    packet[0] = 0x01000000; \
    packet[1] = 0xE1000498; \
    LINK_PACKET(saucer_order_table, 1, packet); \
    saucer_packet = packet + 2; \
}

/* Where in the ordering table the picture for the result goes. */
#ifdef JAPAN
#define RESULT_PICTURE_DEPTH 1
#else
#define RESULT_PICTURE_DEPTH 2
#endif

extern u8 saucer_speed_text[8];
extern PanelMenu saucer_menus[];
extern ResultPicture saucer_result_pictures[];
extern u8 *saucer_score_line_names[5];
extern u8 *saucer_score_line_points[5];
extern s16 saucer_score_line_heights[5];
extern u8 saucer_record_heading[16];
extern u8 saucer_ranked_time_text[12];
extern u8 saucer_empty_ranked_time_text[12];
extern u8 *saucer_rank_names[5];
extern PanelGlyph saucer_panel_glyphs[];
extern DR_MODE saucer_panel_draw_mode;

void DrawTimeAttackTitle(s32 time);
void DrawBoostTitle(s32 time);
s32 DrawScorePanel(PanelWork *work, s32 time, u32 *orderTable);
void DrawPanelFrame(PanelWork *work, s32 size, u32 *orderTable);
u32 *DrawPanelLine(PanelWork *work, BentLine *line, u32 *orderTable);
u32 *DrawPanelDot(PanelWork *work, Dot *dot, u32 *orderTable);

/* Writes a number of points with two digits, or 100, into a text. */
extern __inline__ void WritePoints(u8 *text, s32 points)
{
    s32 digit;

    if (points >= 100) {
        *(s32 *)text = 0x2F303031;
    } else {
        text[0] = 64;
        digit = points / 10;
        if (digit != 0) {
            text[1] = digit + 48;
        } else {
            text[1] = 64;
        }
        digit = points % 10;
        text[2] = digit + 48;
    }
}

/*
 * @routine snobo2 800AB868 WriteTimeDigits
 * WHAT IT DOES: Writes a time into a text as digits: minutes, seconds and thousandths, with a sign after every group.
 * HOW: The time has a digit in four bits. The signs between the groups are in the text already.
 * Entry: the text, the time, the letter that shows 0. Exit: seven letters of the text are set.
 */
inline s32 WriteTimeDigits(u8 *text, RaceTime time, s32 font)
{
    text[0] = font + (time.all >> 28);
    text[1] = font + (time.all >> 24 & 15);
    text[3] = font + (time.all >> 20 & 15);
    text[4] = font + (time.all >> 16 & 15);
    text[6] = font + (time.all >> 12 & 15);
    text[7] = font + (time.all >> 8 & 15);
    text[8] = font + (time.all >> 4 & 15);
}

/*
 * @routine snobo2 800AB8D8 DrawRiderSpeed
 * WHAT IT DOES: Draws the rider's speed.
 * HOW: Writes three digits into the text. A 0 in front becomes a sign that shows nothing; the last digit stays.
 * Entry: the speed with a digit in four bits, the place on the screen. Exit: the packets are linked in.
 */
s32 DrawRiderSpeed(u16 speed, s16 x, s16 y)
{
    s16 i;
    s32 shift;

    for (i = 1, shift = 8; i < 4; i++, shift -= 4) {
        saucer_speed_text[i] = (speed >> shift & 15) + 16;
    }
    for (i = 1; i < 3; i++) {
        if (saucer_speed_text[i] != 16) {
            break;
        }
        saucer_speed_text[i] = 64;
    }
    DrawPanelText(saucer_speed_text, x, y, 0x808080);
}

/*
 * @routine snobo2 800AB9AC DrawPanelMenu
 * WHAT IT DOES: Draws a menu in a panel. The chosen line flashes and has a mark before it.
 * HOW: The menu's entry gives the lines, the middle and the width. The lines are 12 pixels apart and grey; the chosen
 *      one goes from brightness 96 to 128 and back, at a pace the menu sets. The mark stands 9 pixels before it. The
 *      panel goes behind them, 32 pixels wider than the menu.
 * Entry: the menu's number, the chosen line. Exit: the packets are linked in.
 */
s32 DrawPanelMenu(s32 menuNumber, s32 choice)
{
    PanelMenu *menu;
    s32 i;
    s32 left;
    s32 y;
    s32 step;
    s32 flash;

    menu = &saucer_menus[menuNumber];
    y = menu->y;
    step = saucer_frame << menu->flashShift;
    step &= 31;
    left = menu->x - (menu->width >> 1);
    MAKE_FLASH(step);
    flash = GREY(step);
    for (i = 0; i < menu->count; i++, y += 12) {
        DrawPanelText(menu->lines[i], left, y, i == choice ? flash : 0x505050);
    }
    DrawPanelText(">", left - 9, choice * 12 + menu->y, flash);
    PANEL_WORK->x = -(menu->width + 32) / 2;
    PANEL_WORK->y = menu->y - 6;
    PANEL_WORK->width = menu->width + 32;
    PANEL_WORK->height = menu->count * 12 + 8;
    DrawPanelFrame(PANEL_WORK, 256, saucer_order_table + 1);
}

/*
 * @routine snobo2 800ABB50 DrawTimeAttackTitle
 * WHAT IT DOES: Draws the flashing title of the ride against the clock.
 * HOW: The brightness goes from 64 up to 192 and back once in 16 frames, by the count of frames. After the picture
 *      comes the packet that sets its page; linked in later, it is drawn first.
 * Entry: the frames since it came. Exit: the packets are linked in.
 */
void DrawTimeAttackTitle(s32 time)
{
    DRAW_TITLE(time, PACK_XY(-94, -56), 0x79C00000, 49 << 16 | 188);
}

/*
 * @routine snobo2 800ABC54 DrawNewRecordTitle
 * WHAT IT DOES: Draws the flashing title for a new record.
 * HOW: The brightness goes from 64 up to 192 and back once in 16 frames, by the count of frames. After the picture
 *      comes the packet that sets its page; linked in later, it is drawn first.
 * Entry: the frames since it came. Exit: the packets are linked in.
 */
s32 DrawNewRecordTitle(s32 time)
{
    DRAW_TITLE(time, PACK_XY(-110, -53), 0x79C03200, 74 << 16 | 230);
}

/*
 * @routine snobo2 800ABD5C DrawBoostTitle
 * WHAT IT DOES: Draws the flashing title of the balloon that lets the rider gain speed faster.
 * HOW: The brightness goes from 64 up to 192 and back once in 16 frames, by the count of frames. After the picture
 *      comes the packet that sets its page; linked in later, it is drawn first.
 * Entry: the frames since it came. Exit: the packets are linked in.
 */
void DrawBoostTitle(s32 time)
{
    DRAW_TITLE(time, PACK_XY(-90, -58), 0x7A408000, 36 << 16 | 180);
}

/*
 * @routine snobo2 800ABE64 DrawResultPicture
 * WHAT IT DOES: Draws the picture that tells how good the ride was, or a word at the end of the race.
 * HOW: A table has the place, the picture, the size and the page of each. After the picture comes the packet that
 *      sets the page; linked in later, it is drawn first.
 * Entry: the picture's number. Exit: the packets are linked in.
 */
s32 DrawResultPicture(s32 pictureNumber)
{
    ResultPicture *picture;
    u32 *packet;

    packet = saucer_packet;
    picture = &saucer_result_pictures[pictureNumber];
    FILL_PICTURE(packet, 0x65000000, picture->xy, picture->picture, picture->size);
    LINK_PACKET(saucer_order_table, RESULT_PICTURE_DEPTH, packet);
    packet += 5;
    packet[0] = 0x01000000;
    packet[1] = picture->page;
    LINK_PACKET(saucer_order_table, RESULT_PICTURE_DEPTH, packet);
    saucer_packet = packet + 2;
}

/*
 * @routine snobo2 800ABF3C DrawScorePanel
 * WHAT IT DOES: Draws the panel with the points for technique, time and balloons, their sum and the course's best sum.
 * HOW: The frame grows in 16 frames. Then a line more shows every 16 frames. The line of the sum flashes.
 * Entry: the fast RAM, the frames since the panel began to open, the ordering table. Exit: the packets are linked in.
 */
s32 DrawScorePanel(PanelWork *work, s32 time, u32 *orderTable)
{
    s32 i;
    s32 size;

    if (time >= 16) {
        work->value = (time - 16 >> 4) + 1;
        if (work->value > 5) {
            work->value = 5;
        }
        for (i = 0; i < work->value; i++) {
            u8 *text = saucer_score_line_points[i];
            s32 points;

            if (i >= 4) {
                points = saucer_best_points[saucer_course_number - 1];
            } else {
                points = saucer_points[i];
            }
            WritePoints(text, points);
        }
        for (i = 0; i < work->value; i++) {
            if (i == 3) {
                s32 step = saucer_frame;

                step &= 31;
                MAKE_FLASH(step);
                step = GREY(step);
                work->textColour = step;
            } else {
                work->textColour = PLAIN_COLOUR;
            }
            DrawPanelText(saucer_score_line_names[i], -69, saucer_score_line_heights[i], work->textColour);
            DrawPanelText(saucer_score_line_points[i], -7, saucer_score_line_heights[i], work->textColour);
            DrawPanelText("PTS.", 44, saucer_score_line_heights[i], work->textColour);
        }
    }
    size = time * 16;
    work->x = -77;
    work->y = -54;
    work->width = 153;
    work->height = 76;
    if (size > 256) {
        size = 256;
    }
    if (size != 0) {
        DrawPanelFrame(work, size, orderTable);
    }
}

/*
 * @routine snobo2 800AC1C8 DrawRecordPanel
 * WHAT IT DOES: Draws the panel with the five best times of a course. The new one flashes.
 * HOW: The frame grows in 16 frames. Then a line more shows every four frames. A place without a time gets dashes.
 * Entry: the course from 0 on, the new time's place in the list or 5, the frames since the panel began to open.
 * Exit: the packets are linked in.
 */
s32 DrawRecordPanel(s32 course, s32 rank, s32 time)
{
    s32 number;                 /* a line, then the size of the frame */
    s32 lines;
    s32 step;
    s32 flash;
    s32 colour;
    RaceTime best;
    u8 *text;

    lines = time - 16 >> 2;
    if (lines > 5) {
        lines = 5;
    }
    if (lines > 0) {
        step = saucer_frame;
        step &= 31;
        MAKE_FLASH(step);
        flash = GREY(step);
        saucer_record_heading[7] = course + 'A';
        DrawPanelText(saucer_record_heading, -50, -58, PLAIN_COLOUR);
        for (number = 0; number < lines; number++) {
            colour = PLAIN_COLOUR;
            if (number == rank) {
                colour = flash;
            }
            DrawPanelText(saucer_rank_names[number], -48, number * 14 - 42, colour);
            best = saucer_ranked_times[course][number];
            if (best.all != 0) {
                WriteTimeDigits(saucer_ranked_time_text, best, '0');
                text = saucer_ranked_time_text;
            } else {
                text = saucer_empty_ranked_time_text;
            }
            DrawPanelText(text, -16, number * 14 - 42, colour);
        }
    }
    number = time * 16;
    PANEL_WORK->x = -62;
    PANEL_WORK->y = -64;
    PANEL_WORK->width = 124;
    PANEL_WORK->height = 92;
    if (number > 256) {
        number = 256;
    }
    if (number != 0) {
        DrawPanelFrame(PANEL_WORK, number, saucer_order_table + 1);
    }
}

/*
 * @routine snobo2 800AC42C DrawPanelText
 * WHAT IT DOES: Draws a line of text.
 * HOW: Each letter overlaps the one before it by a pixel. A blank is four pixels wide. Last comes the packet that sets
 *      the page, which is drawn first.
 * Entry: the text, the place on the screen, the colour. Exit: the packets are linked in.
 */
s32 DrawPanelText(u8 *text, s32 x, s32 y, s32 colour)
{
    u32 *packet;
    PanelGlyph *glyph;
    u8 letter;
    s32 number;                 /* the letter's, in the table */
    u32 tag;

    packet = saucer_packet;
    tag = 0;
    while ((letter = *text++) != 0) {
        if (letter == ' ') {
            x += 4;
        } else {
            number = letter - 16;
            glyph = &saucer_panel_glyphs[number];
            tag = 0x04000000;
            packet[0] = tag;
            packet[1] = colour | 0x64000000;
            packet[2] = PACK_XY(x, y);
            packet[3] = glyph->picture;
            packet[4] = glyph->size.all;
            LINK_PACKET(saucer_order_table, 1, packet);
            packet += 5;
            x = x + glyph->size.width - 1;
        }
    }
    *(DR_MODE *)packet = saucer_panel_draw_mode;
    LINK_PACKET(saucer_order_table, 1, packet);
    packet += 3;
    saucer_packet = packet;
}

/*
 * @routine snobo2 800AC580 DrawPanelFrame
 * WHAT IT DOES: Draws the frame of a panel, which darkens what lies under it.
 * HOW: Four bent lines and four dots are the light edge with its round corners, two bent lines and a dot the dark one
 *      that gives it depth. The panel grows from its middle.
 * Entry: the fast RAM with place and size, how far the panel has grown, up to 256, the ordering table.
 * Exit: the packets are linked in. The values at 0 and 0x88 to 0x97 of the fast RAM are changed.
 */
void DrawPanelFrame(PanelWork *work, s32 size, u32 *orderTable)
{
    u32 *packet;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    s16 width;
    s16 height;
    s32 grown;                  /* the width, then the height */

    width = work->width;
    packet = saucer_packet;
    height = work->height;
    work->value = 0xE0E0E0;
    grown = width * size >> 8;
    left = work->x + (width >> 1) - (grown >> 1);
    right = left + grown - 1;
    grown = height * size >> 8;
    top = work->y + (height >> 1) - (grown >> 1);
    bottom = top + grown - 1;
    work->corner[0].vx = left;
    work->corner[1].vx = work->corner[2].vx = right;
    work->corner[3].vx = left - 1;
    work->corner[0].vy = work->corner[1].vy = top - 2;
    work->corner[2].vy = work->corner[3].vy = top - 1;
    packet = DrawPanelLine(work, (BentLine *)packet, orderTable);
    work->corner[0].vx = work->corner[1].vx = right + 1;
    work->corner[2].vx = work->corner[3].vx = right + 2;
    work->corner[0].vy = top - 1;
    work->corner[1].vy = work->corner[2].vy = bottom;
    work->corner[3].vy = top;
    packet = DrawPanelLine(work, (BentLine *)packet, orderTable);
    work->corner[0].vx = right + 1;
    work->corner[1].vx = work->corner[2].vx = left;
    work->corner[3].vx = right;
    work->corner[0].vy = work->corner[1].vy = bottom + 1;
    work->corner[2].vy = work->corner[3].vy = bottom + 2;
    packet = DrawPanelLine(work, (BentLine *)packet, orderTable);
    work->corner[0].vx = work->corner[1].vx = left - 1;
    work->corner[2].vx = work->corner[3].vx = left - 2;
    work->corner[0].vy = bottom + 1;
    work->corner[1].vy = work->corner[2].vy = top;
    work->corner[3].vy = bottom;
    packet = DrawPanelLine(work, (BentLine *)packet, orderTable);
    work->corner[0].vx = left;
    work->corner[0].vy = top;
    packet = DrawPanelDot(work, (Dot *)packet, orderTable);
    work->corner[0].vx = right;
    packet = DrawPanelDot(work, (Dot *)packet, orderTable);
    work->corner[0].vy = bottom;
    packet = DrawPanelDot(work, (Dot *)packet, orderTable);
    work->corner[0].vx = left;
    packet = DrawPanelDot(work, (Dot *)packet, orderTable);
    work->value = 0x202020;
    work->corner[0].vx = work->corner[1].vx = left;
    work->corner[2].vx = left + 1;
    work->corner[3].vx = right - 1;
    work->corner[0].vy = bottom - 1;
    work->corner[1].vy = top + 1;
    work->corner[2].vy = work->corner[3].vy = top;
    packet = DrawPanelLine(work, (BentLine *)packet, orderTable);
    work->corner[0].vx = left + 2;
    work->corner[1].vx = right;
    work->corner[2].vx = work->corner[3].vx = right + 3;
    work->corner[0].vy = work->corner[1].vy = bottom + 3;
    work->corner[2].vy = bottom;
    work->corner[3].vy = top + 2;
    packet = DrawPanelLine(work, (BentLine *)packet, orderTable);
    work->corner[0].vx = left + 1;
    work->corner[0].vy = top + 1;
    packet = DrawPanelDot(work, (Dot *)packet, orderTable);
    packet[0] = 0x03000000;
    packet[1] = 0x62402020;
    packet[2] = PACK_XY(left + 1, top + 1);
    packet[3] = PACK_XY(right - left, bottom - top);
    addPrim(orderTable, packet);
    packet += 4;
    saucer_packet = packet;
}

/*
 * @routine snobo2 800AC914 DrawPanelLine
 * WHAT IT DOES: Draws a line through the four corners in the fast RAM.
 * HOW: One packet of the kind that joins any number of corners, in one colour, closed by the word that ends such a
 *      line.
 * Entry: the fast RAM with corners and colour, the packet, the ordering table. Exit: the next packet.
 */
u32 *DrawPanelLine(PanelWork *work, BentLine *line, u32 *orderTable)
{
    line->tag = 0x06000000;
    line->colour = work->value | 0x4C000000;
    line->xy[0] = PACK_XY(work->corner[0].vx, work->corner[0].vy);
    line->xy[1] = PACK_XY(work->corner[1].vx, work->corner[1].vy);
    line->xy[2] = PACK_XY(work->corner[2].vx, work->corner[2].vy);
    line->xy[3] = PACK_XY(work->corner[3].vx, work->corner[3].vy);
    line->end = 0x55555555;
    addPrim(orderTable, line);
    return (u32 *)(line + 1);
}

/*
 * @routine snobo2 800AC9C8 DrawPanelDot
 * WHAT IT DOES: Draws a dot at the first corner in the fast RAM.
 * HOW: One packet for a single pixel in the colour that is there.
 * Entry: the fast RAM with corner and colour, the packet, the ordering table. Exit: the next packet.
 */
u32 *DrawPanelDot(PanelWork *work, Dot *dot, u32 *orderTable)
{
    dot->tag = 0x02000000;
    dot->colour = work->value | 0x68000000;
    dot->xy = PACK_XY(work->corner[0].vx, work->corner[0].vy);
    addPrim(orderTable, dot);
    return (u32 *)(dot + 1);
}
