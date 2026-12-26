/* The coaster's two displays: one is drawn while the other one is shown. */
#include "ff7.h"
#include "coaster.h"

/*
 * @routine jet 800A7C88 CoasterSetUpDisplays
 * WHAT IT DOES: Sets both displays up, and the geometry processor for them.
 * HOW: They lie one above the other in the graphics memory, 320 by 240 each. The eye is 256 before the picture and its
 *      middle at 160, 160. The colour of the distance is a very dark blue. All packets get their codes and both
 *      ordering tables are emptied.
 * Entry: nothing. Exit: coaster_display is the first display.
 */
void CoasterSetUpDisplays(void)
{
    SetDefDrawEnv(&coaster_displays[0].draw, 0, 0, 320, 240);
    SetDefDispEnv(&coaster_displays[0].disp, 0, 240, 320, 240);
    SetDefDrawEnv(&coaster_displays[1].draw, 0, 240, 320, 240);
    SetDefDispEnv(&coaster_displays[1].disp, 0, 0, 320, 240);
    coaster_displays[0].draw.isbg = 0;
    coaster_displays[1].draw.isbg = 0;
    SET_RGB(&coaster_displays[0].draw, 0, 0, 8);
    SET_RGB(&coaster_displays[1].draw, 0, 0, 8);
    SetGeomOffset(160, 160);
    SetGeomScreen(256);
    SetDispMask(1);
    SetBackColor(128, 128, 128);
    SetFarColor(0, 0, 8);
    CoasterSetUpPackets(&coaster_displays[0].packets);
    CoasterSetUpPackets(&coaster_displays[1].packets);
    CoasterResetPackets(&coaster_displays[0].packets);
    CoasterResetPackets(&coaster_displays[1].packets);
    ClearOTagR(coaster_displays[0].ot, 4096);
    ClearOTagR(coaster_displays[1].ot, 4096);
    ClearOTagR(coaster_displays[0].ot2, 180);
    ClearOTagR(coaster_displays[1].ot2, 180);
    coaster_display = &coaster_displays[0];
}

/*
 * @routine jet 800A7E1C CoasterClearDisplay
 * WHAT IT DOES: Empties the display that is drawn next. Nothing calls it.
 * HOW: Both ordering tables are cleared and the packets start from the beginning.
 * Entry: nothing. Exit: nothing.
 */
void CoasterClearDisplay(void)
{
    ClearOTagR(coaster_display->ot, 4096);
    ClearOTagR(coaster_display->ot2, 180);
    CoasterResetPackets(&coaster_display->packets);
}

/*
 * @routine jet 800A7E70 CoasterSetUpPackets
 * WHAT IT DOES: Writes the length and the code into all packets of a display.
 * HOW: One loop for each kind of packet, even where there is only one of them.
 * Entry: the display's packets. Exit: nothing.
 */
void CoasterSetUpPackets(Packets *packets)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        SetPolyF3(&packets->f3Room[i]);
    }
    for (i = 0; i < 1; i++) {
        SetPolyF4(&packets->f4Room[i]);
    }
    for (i = 0; i < 1600; i++) {
        SetPolyG3(&packets->g3Room[i]);
    }
    for (i = 0; i < 30; i++) {
        SetPolyG4(&packets->g4Room[i]);
    }
    for (i = 0; i < 1; i++) {
        SetPolyFT3(&packets->ft3Room[i]);
    }
    for (i = 0; i < 300; i++) {
        SetPolyFT4(&packets->ft4Room[i]);
    }
    for (i = 0; i < 1; i++) {
        SetPolyGT3(&packets->gt3Room[i]);
    }
    for (i = 0; i < 1; i++) {
        SetPolyGT4(&packets->gt4Room[i]);
    }
    for (i = 0; i < 1; i++) {
        SetLineF2(&packets->f2Room[i]);
    }
}

/*
 * @routine jet 800A7FAC CoasterResetPackets
 * WHAT IT DOES: Makes all packets of a display free again.
 * HOW: The pointer of each kind goes back to its first packet.
 * Entry: the display's packets. Exit: nothing.
 */
void CoasterResetPackets(Packets *packets)
{
    packets->f3 = packets->f3Room;
    packets->f4 = packets->f4Room;
    packets->g3 = packets->g3Room;
    packets->g4 = packets->g4Room;
    packets->ft3 = packets->ft3Room;
    packets->ft4 = packets->ft4Room;
    packets->gt3 = packets->gt3Room;
    packets->gt4 = packets->gt4Room;
    packets->f2 = packets->f2Room;
}
