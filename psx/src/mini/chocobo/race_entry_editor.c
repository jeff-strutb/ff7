/* A tool of the makers: the bytes of the race's entry on the screen, to be changed with the pad. */
/* @build new late li unroll addr */
#include "ff7.h"
#include "chocobo.h"
#include "race_screens.h"

#define ENTRY ((u8 *)&race_entry)
#define ENTRY_BYTES 64
#define BYTES_IN_COLUMN 16

/* the colours of the menus' text */
#define COLOUR_CHOSEN 2
#define COLOUR_WHITE 7

/*
 * @routine chocobo 800A9A94 EditRaceEntry
 * WHAT IT DOES: shows the 64 bytes from the race's entry on as numbers and lets the pad change them. Nothing is known to
 *      reach it.
 * HOW: four columns of sixteen. Left and right choose a byte, two buttons count it up and down, SELECT ends it.
 * Entry: nothing. Exit: nothing.
 */
void EditRaceEntry(void)
{
    RECT area;
    s32 chosen = 0;
    s32 i;

    while (1) {
        race_frame = race_frame_buffers;
        ClearOTagR(race_frame_buffers[0].table, 1);
        VSync(3);
        area.x = 0;
        area.y = 0;
        area.w = 320;
        area.h = 480;
        ClearImage(&area, 0, 0, 0);
        DrawListSet(race_frame->table);
        PacketPlaceSet(window_packet_buffers);
        for (i = 0; i < ENTRY_BYTES; i++) {
            if (chosen == i) {
                DrawNumberLow(chosen / BYTES_IN_COLUMN * 32, (chosen & 15) * 12 + 16, ENTRY[chosen], 4, COLOUR_CHOSEN);
            } else {
                DrawNumberLow(i / BYTES_IN_COLUMN * 32, (i & 15) * 12 + 16, ENTRY[i], 4, COLOUR_WHITE);
            }
        }
        race_buttons = PadReadBoth();
        if (race_buttons != race_buttons_before) {
            if (race_buttons & PAD_LEFT) {
                chosen--;
                if (chosen < 0) {
                    chosen = ENTRY_BYTES - 1;
                }
            }
            if (race_buttons & PAD_RIGHT) {
                chosen++;
                if (chosen >= ENTRY_BYTES) {
                    chosen = 0;
                }
            }
            if (race_buttons & PAD_SPURT) {
                ENTRY[chosen]++;
            }
            if (race_buttons & PAD_SLOWER) {
                ENTRY[chosen]--;
            }
            if (race_buttons & PAD_SELECT) {
                break;
            }
        }
        area.x = 0;
        area.y = 0;
        area.w = 256;
        area.h = 256;
        race_buttons_before = race_buttons;
        DrawModeAdd(0, 1, GetTPage(0, 1, 960, 256), &area);
        DrawOTag(race_frame->table);
    }
}
