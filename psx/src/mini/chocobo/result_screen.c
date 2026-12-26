/* The screen after a chocobo race: the order the racers came in, and which card won what. The texts and the shade that the
 * other screens use too. */
/* @build new late li unroll addr */
#include "ff7.h"
#include "chocobo.h"
#include "race_screens.h"

/* Frames of the result screen. */
#define TURN_ALL_AT 10
#define PLAYER_LOST_AT 30
#define TURN_BACK_AT 110
#define SHOW_PRIZES_AT 115
#define LEAVE_FROM 160

#define RESULT_PANELS 9

/* How long a prize's name is told to be. */
#ifdef JAPAN
#define PRIZE_NAME_LETTERS 9
#else
#define PRIZE_NAME_LETTERS 16
#endif

/* Any of the buttons that leave the screen: START, the four on the right without 1, 2, 4 and 8. */
#define PAD_LEAVE 0x8F0

/* Each card is to turn to its other side. */
#define TURN_ALL_CARDS() { \
    s32 row, column; \
    \
    for (row = 0; row < CARD_ROWS; row++) { \
        for (column = 0; column < CARD_COLUMNS; column++) { \
            betting_cards[column][row].order = betting_cards[column][row].side ? 1 : 2; \
        } \
    } \
}

/* The number of a racer that came in first or second. */
#define DRAW_PLACED(left, racer) { \
    COLOUR_WORD(NEXT_PACKET.sprt) = PLAIN_SPRT; \
    setlen(&NEXT_PACKET, 4); \
    NEXT_PACKET.sprt.x0 = (left); \
    NEXT_PACKET.sprt.y0 = 10; \
    NEXT_PACKET.sprt.v0 = 208; \
    NEXT_PACKET.sprt.u0 = (racer) * 32; \
    NEXT_PACKET.sprt.clut = CLUT_AT(576, 500); \
    NEXT_PACKET.sprt.w = 20; \
    NEXT_PACKET.sprt.h = 24; \
    ADD_PACKET(TABLE_RESULT_SIGNS); \
}

/*
 * @routine chocobo 800AC554 RunResultScreen
 * WHAT IT DOES: shows the result of a race until the player leaves, and gives out the prize.
 * HOW: finds the card of the first two racers. The cards turn over after 10 frames and back after 110; after 115 they show
 *      their prizes, and if a ticket lies on the winning card the number of its prize goes into the entry record. When the
 *      player has raced and lost, all cards go to their first side after 30. From frame 160 on it can be left.
 * Entry: nothing. Exit: nothing; the prize and the player's place are in the entry record.
 */
void RunResultScreen(void)
{
    FrameBuffer *frame;
    s32 first;
    s32 second;
    s32 winner;
    s32 frames = 0;
    s32 i, j;

    chosen_card_is_shown = -1;
    SOUND.command = 193;
    SOUND.values[0] = 30;
    SOUND.values[1] = 30;
    RunSoundCommand();
    ClearImage(&both_pictures_area, 0, 0, 0);
    StopRaceSounds();
    screen_darkness_step = -16;
    screen_darkness = 255;
    SOUND.command = 16;
    SOUND.values[0] = 0;
    RunSoundCommand();
    for (i = 0; i < RACERS; i++) {
        if (racers[i].finishPlace == 1) {
            winner = first = i;
        }
        if (racers[i].finishPlace == 2) {
            second = i;
        }
    }
    if (first > second) {
        i = first;
        first = second;
        second = i;
    }
    for (i = 0; i < CARDS + 1; i++) {
        if (first == betting_pairs[i].first && second == betting_pairs[i].second) {
            break;
        }
    }
    if (i == CARDS + 1) {
        i = 0;
    }
    chosen_card_column = betting_pairs[i].column;
    chosen_card_row = betting_pairs[i].row;
    while (1) {
        BEGIN_PICTURE(frame);
        TurnBettingCards(0);
        for (i = 0; i < RACERS; i++) {
            for (j = 0; j < RACERS; j++) {
                if (racers[j].finishPlace == i + 1) {
                    DrawRaceText(racers[j].name, 7, 220, result_line_heights[i]);
                    COLOUR_WORD(NEXT_PACKET.ft4) = PLAIN_POLY_FT4;
                    NEXT_PACKET.ft4.x0 = NEXT_PACKET.ft4.x2 = 298;
                    NEXT_PACKET.ft4.x1 = NEXT_PACKET.ft4.x3 = 314;
                    NEXT_PACKET.ft4.y0 = NEXT_PACKET.ft4.y1 = result_line_heights[i];
                    NEXT_PACKET.ft4.y2 = NEXT_PACKET.ft4.y3 = result_line_heights[i] + 16;
                    NEXT_PACKET.ft4.u0 = NEXT_PACKET.ft4.u2 = racers[j].chocobo * 16 + 48;
                    NEXT_PACKET.ft4.u1 = NEXT_PACKET.ft4.u3 = racers[j].chocobo * 16 + 64;
                    NEXT_PACKET.ft4.v0 = NEXT_PACKET.ft4.v1 = 88;
                    NEXT_PACKET.ft4.v2 = NEXT_PACKET.ft4.v3 = 104;
                    NEXT_PACKET.ft4.clut = CLUT_AT(576, 488);
                    NEXT_PACKET.ft4.tpage = GetTPage(0, 0, 640, 256);
                    setlen(&NEXT_PACKET, 9);
                    ADD_PACKET(TABLE_PANELS);
                }
            }
        }
        if (frames == TURN_ALL_AT) {
            SOUND.command = 40;
            SOUND.values[0] = 64;
            SOUND.values[1] = 132;
            RunSoundCommand();
            TURN_ALL_CARDS();
        }
        if (frames == PLAYER_LOST_AT && player_takes_part && winner != racers[0].chocobo) {
            s32 row, column;

            for (row = 0; row < CARD_ROWS; row++) {
                for (column = 0; column < CARD_COLUMNS; column++) {
                    betting_cards[column][row].order = 1;
                }
            }
        }
        if (frames == TURN_BACK_AT) {
            TURN_ALL_CARDS();
        }
        if (frames == SHOW_PRIZES_AT) {
            s32 row, column;

            for (row = 0; row < CARD_ROWS; row++) {
                for (column = 0; column < CARD_COLUMNS; column++) {
                    betting_cards[column][row].showsPrize = 255;
                }
            }
            if (betting_cards[chosen_card_column][chosen_card_row].side) {
                race_entry.prize = betting_cards[chosen_card_column][chosen_card_row].prize;
            }
            race_entry.finishPlace = racers[0].finishPlace - 1;
        }
        frames++;
        race_frames++;
        chosen_card_blink += 2;
        race_buttons = PadReadBoth();
        if (race_buttons != race_buttons_before && race_buttons & PAD_LEAVE && frames >= LEAVE_FROM) {
            screen_darkness_step = 16;
        }
        if (screen_darkness > 255 && screen_darkness_step > 0) {
            screen_darkness_step = 0;
            SOUND.command = 193;
            SOUND.values[0] = 30;
            SOUND.values[1] = 30;
            RunSoundCommand();
            break;
        }
        VSync(1);
        DrawSync(0);
        VSync(1);
        VSync(2);
        DRAW_BACKGROUND();
        for (i = 0; i < RESULT_PANELS; i++) {
            NEXT_PACKET.ft4 = result_panels[race_class * RESULT_PANELS + i];
            ADD_PACKET(TABLE_PANELS);
        }
        texture_page_packet.tpage = GetTPage(0, 0, 640, 256);
        texture_page_packet.code = 0x24;
        NEXT_PACKET.ft3 = texture_page_packet;
        ADD_PACKET(TABLE_RESULT_SIGNS + 1);
        for (i = 0; i < 11; i++) {
            NEXT_PACKET.sprt = result_signs[i];
            ADD_PACKET(TABLE_RESULT_SIGNS);
        }
        DRAW_PLACED(213, first);
        DRAW_PLACED(243, second);
        DrawPrizeList();
        DrawOTag(&SCREEN->table[0xFFF]);
        DrawOTag(SCREEN->textTable);
        FadeRaceScreen();
    }
}

/*
 * @routine chocobo 800AD52C DrawPrizeList
 * WHAT IT DOES: draws the names of the three prizes of a race and the mark of each.
 * HOW: the marks are the pictures the cards show at the end.
 * Entry: nothing. Exit: nothing.
 */
void DrawPrizeList(void)
{
    s32 i;

    DrawRaceText(race_prize_names[race_prizes[0]], PRIZE_NAME_LETTERS, 37, 172);
    DrawRaceText(race_prize_names[race_prizes[1]], PRIZE_NAME_LETTERS, 37, 192);
    DrawRaceText(race_prize_names[race_prizes[2]], PRIZE_NAME_LETTERS, 37, 212);
    for (i = 0; i < PRIZES; i++) {
        NEXT_PACKET.ft4.x0 = NEXT_PACKET.ft4.x2 = 15;
        NEXT_PACKET.ft4.y0 = NEXT_PACKET.ft4.y1 = i * 21 + 169;
        NEXT_PACKET.ft4.x1 = NEXT_PACKET.ft4.x3 = 31;
        NEXT_PACKET.ft4.y2 = NEXT_PACKET.ft4.y3 = i * 21 + 185;
        NEXT_PACKET.ft4.tpage = GetTPage(0, 0, 640, 256);
        NEXT_PACKET.ft4.clut = CLUT_AT(576, 489);
        NEXT_PACKET.ft4.u0 = NEXT_PACKET.ft4.u2 = 216;
        NEXT_PACKET.ft4.u1 = NEXT_PACKET.ft4.u3 = 232;
        NEXT_PACKET.ft4.v0 = NEXT_PACKET.ft4.v1 = i * 34 + 152;
        NEXT_PACKET.ft4.v2 = NEXT_PACKET.ft4.v3 = i * 34 + 168;
        COLOUR_WORD(NEXT_PACKET.ft4) = PLAIN_POLY_FT4;
        setlen(&NEXT_PACKET, 9);
        ADD_PACKET(TABLE_SIGNS);
    }
}

/*
 * @routine chocobo 800AD7B8 DrawRaceText
 * WHAT IT DOES: writes a text on the betting or the result screen.
 * HOW: hands it to the kernel, in white.
 * Entry: the text, how long it can be (not used) and its place. Exit: nothing.
 */
void DrawRaceText(u8 *text, s32 length, s32 x, s32 y)
{
    DrawMenuTextLow(x, y, text, 7);
}

/*
 * @routine chocobo 800AD7E8 FadeRaceScreen
 * WHAT IT DOES: lays the shade over the screen and makes it darker or lighter for the next frame.
 * HOW: a polygon over the whole picture takes its colour away. The shade stays between 0 and 256; at 0 it stops.
 * Entry: nothing. Exit: nothing; a shade over 255 tells the screens that all is black.
 */
void FadeRaceScreen(void)
{
    DRAWENV env;
    DR_ENV packet;

    if (screen_darkness) {
        env = SCREEN->drawEnv;
        env.tpage = GetTPage(0, 2, 0, 0);
        env.isbg = 0;
        SetDrawEnv(&packet, &env);
        DrawPrim(&packet);
        screen_shade_packet.r0 = screen_shade_packet.g0 = screen_shade_packet.b0 = screen_darkness;
        DrawPrim(&screen_shade_packet);
    }
    screen_darkness += screen_darkness_step;
    if (screen_darkness < 0) {
        screen_darkness = 0;
        screen_darkness_step = 0;
    } else if (screen_darkness > 256) {
        screen_darkness = 256;
    }
}
