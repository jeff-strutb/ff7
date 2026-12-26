/* The figures on the screen in a snowboard race: the clock, the speed, and the word for a pause. */
#include "ff7.h"
#include "snobo.h"
#include "snobo_packets.h"

/* A packet with one figure or word: five words, of which the fourth is the place in the page and the palette. */
typedef u32 FigurePacket[5];

/* The race's time in digits. The clock runs in steps of a sixtieth, which is 0.0167 seconds. */
typedef union {
    RaceTime time;
    struct {
        u32 tenThousandths : 4;
        u32 thousandths : 4;
        u32 hundredths : 4;
        u32 tenths : 4;
        u32 seconds : 4;
        u32 tensOfSeconds : 4;
        u32 minutes : 4;
        u32 tensOfMinutes : 4;
    } digit;
} ClockDigits;

extern s16 clock_digit_places[6];
extern u16 clock_mark_pictures[3];
extern u32 clock_mark_widths[3];
extern u16 clock_mark_places[3];
extern u16 decimal_powers[16];
extern DR_MODE figure_page_packet;

extern u16 GetTPage(s32 kind, s32 blend, s32 x, s32 y);

void DrawRaceFigure(u32 *packet, s32 picture, s32 width, s32 xy);
u16 AddDecimals(u16 first, u16 second);

/*
 * @routine snobo 800A9DB4 InitFigurePage
 * WHAT IT DOES: Makes the packet that sets the texture page with the figures.
 * HOW: The page lies at 384, 256 in the video memory and has 16 colours. Drawing on the picture that is shown is
 *      allowed. What draws figures copies this packet behind its own ones.
 * Entry: nothing. Exit: figure_page_packet.
 */
s32 InitFigurePage(void)
{
    SetDrawMode(&figure_page_packet, 1, 0, GetTPage(0, 0, 384, 256), NULL);
}

/*
 * @routine snobo 800A9DFC AdvanceRaceTime
 * WHAT IT DOES: Lets the race's clock run on by a sixtieth of a second.
 * HOW: The time has a digit in four bits. 0.0167 seconds are added digit by digit. The tens of the seconds go to 5.
 * Entry: the time. Exit: the new time.
 */
RaceTime AdvanceRaceTime(RaceTime time)
{
    ClockDigits clock;
    u32 value;
    u32 add;

    clock.time = time;
    value = clock.digit.tenThousandths + 7;
    if (value >= 10) {
        value -= 10;
        add = 7;
    } else {
        add = 6;
    }
    clock.digit.tenThousandths = value;
    value = clock.digit.thousandths + add;
    add = 1;
    if (value >= 10) {
        value -= 10;
        add = 2;
    }
    clock.digit.thousandths = value;
    clock.digit.hundredths += add;
    if (clock.digit.hundredths >= 10) {
        clock.digit.hundredths -= 10;
        clock.digit.tenths++;
        if (clock.digit.tenths >= 10) {
            clock.digit.tenths -= 10;
            clock.digit.seconds++;
            if (clock.digit.seconds >= 10) {
                clock.digit.seconds -= 10;
                clock.digit.tensOfSeconds++;
                if (clock.digit.tensOfSeconds >= 6) {
                    clock.digit.tensOfSeconds -= 6;
                    clock.digit.minutes++;
                    if (clock.digit.minutes >= 10) {
                        clock.digit.minutes -= 10;
                        clock.digit.tensOfMinutes++;
                        if (clock.digit.tensOfMinutes >= 10) {
                            clock.digit.tensOfMinutes = 0;
                        }
                    }
                }
            }
        }
    }
    return clock.time;
}

/*
 * @routine snobo 800A9FF8 DrawClockFigures
 * WHAT IT DOES: Draws the race's clock.
 * HOW: First the three marks between the digits, then six digits from the hundredths up to the tens of the minutes, each
 *      at its own distance from the left edge. Last comes the packet that sets the page, which is drawn first.
 * Entry: the time, the place on the screen. Exit: the packets are linked in.
 */
s32 DrawClockFigures(RaceTime time, s32 x, s32 y)
{
    FigurePacket *packet;
    s32 xy;
    s32 digits;
    s32 i;

    packet = (FigurePacket *)snowboard_packet;
    xy = y << 16 | (x & 0xFFFF);
    for (i = 0; i < 3; i++) {
        DrawRaceFigure(*packet++, clock_mark_pictures[i], clock_mark_widths[i], xy + clock_mark_places[i]);
    }
    for (i = 0, digits = time.all >> 8; i < 6; i++, digits >>= 4) {
        DrawRaceFigure(*packet++, (digits & 15) * 8, 8, xy + clock_digit_places[i]);
    }
    *(DR_MODE *)packet = figure_page_packet;
    LINK_PACKET(snowboard_order_table, 1, packet);
    snowboard_packet = (u32 *)((DR_MODE *)packet + 1);
}

/*
 * @routine snobo 800AA15C DrawRaceFigure
 * WHAT IT DOES: Draws one figure, 11 pixels high.
 * HOW: The packet is written in whole words: a rectangle of any size in the picture's own colours, with the figures'
 *      palette always the same. It goes into the ordering table one place behind the front.
 * Entry: the packet, the place in the texture page, the width, the place on the screen. Exit: the packet is linked in.
 */
inline void DrawRaceFigure(u32 *packet, s32 picture, s32 width, s32 xy)
{
    packet[0] = 0x04000000;
    packet[1] = 0x65000000;
    packet[2] = xy;
    packet[3] = picture | 0x78400000;
    packet[4] = (width & 0xFFFF) | 11 << 16;
    LINK_PACKET(snowboard_order_table, 1, packet);
}

/*
 * @routine snobo 800AA1D0 DrawRaceSpeed
 * WHAT IT DOES: Draws the speed, with the signs before and behind it.
 * HOW: The speed has a digit in four bits. A digit in front is left out while it is 0, but the last one is always drawn.
 * Entry: the speed, the place on the screen. Exit: the packets are linked in.
 */
s32 DrawRaceSpeed(u16 speed, s32 x, s32 y)
{
    FigurePacket *packet;
    s32 xy;
    u16 digit;
    s16 shift;
    u16 isShown;

    xy = y << 16 | (x & 0xFFFF);
    packet = (FigurePacket *)snowboard_packet;
    isShown = 0;
    for (shift = 8; shift > 0; shift -= 4) {
        digit = speed >> shift & 15;
        if (isShown != 0 || digit != 0) {
            DrawRaceFigure(*packet++, digit * 8, 8, xy);
            isShown = 1;
        }
        xy += 8;
    }
    DrawRaceFigure(*packet++, (speed & 15) * 8, 8, xy);
    DrawRaceFigure(*packet++, 0xC00, 30, xy + 10);
    DrawRaceFigure(*packet++, 0xC20, 36, xy - 56);
    *(DR_MODE *)packet = figure_page_packet;
    LINK_PACKET(snowboard_order_table, 1, packet);
    snowboard_packet = (u32 *)((DR_MODE *)packet + 1);
}

/*
 * @routine snobo 800AA44C DrawRacePause
 * WHAT IT DOES: Darkens the picture and shows the word for a pause in the middle.
 * HOW: The word gets brighter and darker again in 32 frames.
 * Entry: nothing. Exit: the packets are linked in.
 */
s32 DrawRacePause(void)
{
    u32 *packet;
    u8 shade;

    packet = snowboard_packet;
    shade = snowboard_frame & 31;
    if (shade > 16) {
        shade = 32 - shade;
    }
    shade = (shade << 1) + 64;
    packet[0] = 0x04000000;
    SET_GREY(packet[1], 0x64, shade);
    packet[2] = PACK_XY(-27, -6);
    packet[3] = 0x78400C44;
    packet[4] = 13 << 16 | 54;
    AddPrim(snowboard_order_table, packet);
    packet += 5;
    packet[0] = 0x03000000;
    packet[1] = 0x62000000;
    packet[2] = PACK_XY(-160, -120);
    packet[3] = 240 << 16 | 320;
    AddPrim(snowboard_order_table, packet);
    packet += 4;
    *(DR_MODE *)packet = figure_page_packet;
    AddPrim(snowboard_order_table, packet);
    packet += 3;
    snowboard_packet = packet;
}

/*
 * @routine snobo 800AA574 ConvertToDecimal
 * WHAT IT DOES: Turns a number into one with a decimal digit in four bits, for the screen.
 * HOW: Adds the entries of decimal_powers, the powers of two in that form, for the bits that are set.
 * Entry: the number. Exit: its digits.
 */
u16 ConvertToDecimal(u16 value)
{
    u16 *power;
    u16 sum;

    sum = 0;
    power = decimal_powers;
    while (value != 0) {
        if (value & 1) {
            sum = AddDecimals(sum, *power);
        }
        power++;
        value >>= 1;
    }
    return sum;
}

/*
 * @routine snobo 800AA5E4 AddDecimals
 * WHAT IT DOES: Adds two numbers that have a decimal digit in four bits.
 * HOW: Goes through the four digits from the lowest up. A sum of ten or more loses ten and gives one to the next
 *      digit; what is left over after the fourth is lost.
 * Entry: the numbers. Exit: the sum.
 */
u16 AddDecimals(u16 first, u16 second)
{
    u16 sum;
    u16 rest;
    u16 digit;
    s16 shift;

    sum = 0;
    rest = 0;
    for (shift = 0; shift <= 12; shift += 4) {
        rest += (first >> shift & 15) + (second >> shift & 15);
        digit = rest;
        if (digit >= 10) {
            digit = rest - 10;
            rest = 1;
        } else {
            rest = 0;
        }
        sum |= digit << shift;
    }
    return sum;
}
