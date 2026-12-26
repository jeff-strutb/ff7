/* What stands on the screen during a chocobo race: the standings, the map with its marks, and the player's stamina. */
/* @build new late li unroll addr */
#include "ff7.h"
#include "chocobo.h"
#include "race_screens.h"

#define PALETTE_WORDS 8                         /* 16 colours */

/* One line of the standings while they are sorted. */
typedef struct {
    s32 racer;
    s32 key;                                    /* its place at the end, or its rank and 10 */
} RaceRank;

/*
 * @routine chocobo 800A8AE8 DrawRaceStandings
 * WHAT IT DOES: draws the standings, the marks of the racers on the map, the signs and the bar of the player's stamina.
 * HOW: every 16th frame the racers are sorted: those that are in by their place, the others by their rank behind them. Then
 *      the pictures of all six lines are set up, in a row at the top or, without the player, lower and wider apart. The
 *      marks of racers that are not in yet are placed on the map; the one the camera follows is bright every other 8
 *      frames, and lies on top. The two signs that the race may be left are hung in once for each racer.
 * Entry: nothing. Exit: nothing; the packets are in the table of the picture that is built.
 */
void DrawRaceStandings(void)
{
    RaceRank ranks[RACERS];
    RaceRank old;
    u32 i, j;
    s32 n;
    s32 blink;
    Racer *ranked;
    Racer *racer;

    if (!(race_frames & 15)) {
        for (i = 0; i < RACERS; i++) {
            if (racers[i].hasFinished) {
                ranks[i].key = racers[i].finishPlace;
            } else {
                ranks[i].key = racers[i].rank + 10;
            }
            ranks[i].racer = i;
        }
        for (i = 0; i < RACERS; i++) {
            for (j = 0; j < RACERS - 1; j++) {
                if (ranks[j].key > ranks[j + 1].key) {
                    old = ranks[j];
                    ranks[j] = ranks[j + 1];
                    ranks[j + 1] = old;
                }
            }
        }
        for (i = 0; i < RACERS; i++) {
            ranked = &racers[ranks[i].racer];
            if (player_takes_part) {
                standings_pictures[i].x0 = i * 40 + 8;
                standings_numbers[i].x0 = standings_pictures[i].x0 + 8;
                standings_numbers[i].y0 = standings_line_heights[i];
                standings_pictures[i].y0 = standings_numbers[i].y0 + 22;
            } else {
                standings_pictures[i].x0 = i * 50 + 16;
                standings_numbers[i].x0 = standings_pictures[i].x0 + 8;
                standings_numbers[i].y0 = standings_line_heights[i] + 140;
                standings_pictures[i].y0 = standings_numbers[i].y0 + 22;
            }
            standings_numbers[i].u0 = ranked->chocobo * 24 + 48;
            standings_numbers[i].v0 = 199;
            if (ranked->hasFinished) {
                standings_pictures[i].u0 = standings_place_pictures[ranked->finishPlace] * 32;
            } else {
                standings_pictures[i].u0 = standings_animation_pictures[ranked->animation] * 32;
            }
            standings_pictures[i].v0 = 223;
            standings_numbers[i].clut = CLUT_AT(624, 245);
            standings_pictures[i].clut = CLUT_AT(624, ranked->chocobo + 250);
            standings_numbers[i].w = standings_numbers[i].h = 24;
            standings_pictures[i].w = standings_pictures[i].h = 32;
            COLOUR_WORD(standings_numbers[i]) = PLAIN_SPRT;
            COLOUR_WORD(standings_pictures[i]) = PLAIN_SPRT;
            setlen(&standings_numbers[i], 4);
            setlen(&standings_pictures[i], 4);
        }
    }
    if (player_takes_part) {
        if (racers[0].isAutomatic) {
            NEXT_PACKET.ft4 = automatic_sign;
        } else {
            NEXT_PACKET.ft4 = manual_sign;
        }
        ADD_PACKET(TABLE_SIGNS);
    }
    for (n = 0; n < RACERS; n++) {
        if (second_place_taken) {
            blink = race_frames & 8;
            NEXT_PACKET.sprt = leave_sign_left;
            if (blink) {
                NEXT_PACKET.sprt.clut = CLUT_AT(624, 243);
            } else {
                NEXT_PACKET.sprt.clut = CLUT_AT(624, 244);
            }
            if (!player_takes_part) {
                NEXT_PACKET.sprt.y0 += 140;
                NEXT_PACKET.sprt.x0 += 8;
            }
            ADD_PACKET(TABLE_STANDINGS);
            NEXT_PACKET.sprt = leave_sign_right;
            if (blink) {
                NEXT_PACKET.sprt.clut = CLUT_AT(624, 243);
            } else {
                NEXT_PACKET.sprt.clut = CLUT_AT(624, 244);
            }
            if (!player_takes_part) {
                NEXT_PACKET.sprt.y0 += 140;
                NEXT_PACKET.sprt.x0 += 18;
            }
            ADD_PACKET(TABLE_STANDINGS);
        }
        if (race_has_started) {
            NEXT_PACKET.sprt = standings_numbers[n];
            ADD_PACKET(TABLE_STANDINGS);
            NEXT_PACKET.sprt = standings_pictures[n];
            ADD_PACKET(TABLE_STANDINGS);
        }
        racer = &racers[n];
        if (racer->hasFinished) {
            continue;
        }
        SCREEN->marks[n].x0 = SCREEN->marks[n].x2 = racer->place.vx / 650 + 282;
        SCREEN->marks[n].x1 = SCREEN->marks[n].x3 = SCREEN->marks[n].x0 + 3;
        SCREEN->marks[n].y0 = SCREEN->marks[n].y1 = racer->place.vz / 610 + 40;
        SCREEN->marks[n].y2 = SCREEN->marks[n].y3 = SCREEN->marks[n].y0 + 3;
        if (n == followed_racer && race_frames & 8) {
            setRGB0(&SCREEN->marks[n], map_mark_colours[n].part[0], map_mark_colours[n].part[1], map_mark_colours[n].part[2]);
        } else {
            setRGB0(&SCREEN->marks[n], map_mark_colours[n].part[0] / 2, map_mark_colours[n].part[1] / 2, map_mark_colours[n].part[2] / 2);
        }
        if (n == followed_racer) {
            addPrim(&SCREEN->table[TABLE_MARK], &SCREEN->marks[n]);
        } else {
            addPrim(&SCREEN->table[TABLE_SIGNS], &SCREEN->marks[n]);
        }
    }
    addPrim(&SCREEN->table[TABLE_STANDINGS], &SCREEN->panel);
    racer = &racers[0];
    if (player_takes_part) {
        if (racer->sprint && race_frames & 4) {
            SCREEN->sign.clut = CLUT_AT(624, 242);
        } else {
            SCREEN->sign.clut = CLUT_AT(576, 129);
        }
        addPrim(&SCREEN->table[TABLE_SIGNS], &SCREEN->sign);
        n = 208 - racer->stamina * 68 / racer->fullStamina;
        if (n > 209) {
            n = 209;
        }
        SCREEN->bar.y0 = SCREEN->bar.y1 = n;
        SCREEN->bar.r0 = 255;
        SCREEN->bar.g0 = 20;
        SCREEN->bar.b0 = 20;
        addPrim(&SCREEN->table[TABLE_STANDINGS], &SCREEN->bar);
    }
}

/*
 * @routine chocobo 800A9828 LoadRaceStandingsPalettes
 * WHAT IT DOES: loads the palettes of the six racers for the standings and sets the colours of their marks.
 * HOW: the first palette and mark take the colour of the player's own chocobo, the second ones those of the rival.
 * Entry: nothing. Exit: nothing.
 */
void LoadRaceStandingsPalettes(void)
{
    RECT area = { 624, 250, 16, RACERS };
    s32 palettes[RACERS * PALETTE_WORDS];
    s32 *own;
    u32 i;

    for (i = 0; i < RACERS * PALETTE_WORDS; i++) {
        palettes[i] = racer_palettes[i];
    }
    if (player_takes_part) {
        switch (race_entry.colour) {
        case 1:
            own = player_palette_colour_1;
            break;
        case 2:
            own = player_palette_colour_2;
            break;
        case 3:
            own = player_palette_colour_3;
            break;
        case 0:
        case 4:
            own = player_palette_plain;
            break;
        }
        for (i = 0; i < PALETTE_WORDS; i++) {
            palettes[i] = own[i];
        }
    }
    if (race_entry.hasRival) {
        for (i = PALETTE_WORDS; i < 2 * PALETTE_WORDS; i++) {
            palettes[i] = player_palette_colour_3[i - PALETTE_WORDS];
        }
    }
    LoadImage(&area, palettes);
    if (player_takes_part) {
        map_mark_colours[0] = player_map_mark_colours[race_entry.colour];
    }
    if (race_entry.hasRival) {
        map_mark_colours[1].part[0] = map_mark_colours[1].part[1] = map_mark_colours[1].part[2] = 128;
    }
}
