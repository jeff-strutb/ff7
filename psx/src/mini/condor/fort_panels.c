/* All that is drawn in a frame of the battle, in its order: panels, map, units and explosions. */
#include "condor.h"
#include "picture_inline.h"
#include "fort_panels.h"

#define MAP_LEFT ((u16)-96)          /* -96 as an unsigned number of 16 bits, as the original has it */
#define FREE_EXPLOSION 255
#define EXPLOSIONS 8

/* Puts the three markers far off the screen. */
extern __inline__ void HideFortMarkers(void)
{
    fort_units[69].x = fort_units[69].place.vx = 1024;
    fort_units[69].tilt.vx = 0;
    fort_units[69].tilt.vy = 0;
    fort_units[69].tilt.vz = 0;
    fort_units[68].x = fort_units[68].place.vx = 1024;
    fort_units[68].tilt.vx = 0;
    fort_units[68].tilt.vy = 0;
    fort_units[68].tilt.vz = 0;
    fort_units[67].x = fort_units[67].place.vx = 1024;
    fort_units[67].tilt.vx = 0;
    fort_units[67].tilt.vy = 0;
    fort_units[67].tilt.vz = 0;
}

/* Remembers on which side the chosen unit fights: it gives the windows their palette. */
extern __inline__ void SetFortSide(void)
{
    if (chosen_fort_unit >= 20) {
        chosen_fort_side = 1;
    } else {
        chosen_fort_side = 0;
    }
}

/* Keeps the place of the view for this frame. */
extern __inline__ void HoldFortView(void)
{
    fort_drawn_view_x = fort_view_x;
    fort_drawn_view_y = fort_view_y;
}

/* Puts a packet into the list that moves the origin for what lies behind it. The two draw buffers stand one below the
 * other; fort_buffer_origin_y is the height of the one that is filled.
 * Takes the place of the packet, the origin, the place in the list. */
extern __inline__ void AddFortOrigin(s32 slot, s16 x, s16 y, u32 *ot)
{
    FortBuffer *packets;

    packets = fort_current_buffer;
    packets->offsets[slot].ofs[0] = x;
    packets->offsets[slot].ofs[1] = y + fort_buffer_origin_y;
    SetDrawOffset(&packets->offsets[slot].packet, packets->offsets[slot].ofs);
    AddPrim(ot, &packets->offsets[slot].packet);
}

/* Draws the explosions. Those of attack kind 7 look different. */
extern __inline__ void DrawFortExplosions(void)
{
    FortExplosion *explosion;
    POLY_FT4 *poly;
    s16 i;

    explosion = fort_explosions;
    poly = fort_current_buffer->explosions;
    for (i = 0; i < EXPLOSIONS; i++) {
        if (explosion->frame != FREE_EXPLOSION) {
            if (explosion->kind == 7) {
                UpdateFortExplosion(poly, explosion);
            } else {
                DrawFortExplosion(poly, explosion);
            }
        }
        explosion++;
        poly++;
    }
}

/*
 * @routine condor 800B9668 DrawFortPanels
 * WHAT IT DOES: Draws one frame of the battle.
 * HOW: First the panels that belong to the state and to what the cursor does: the message, the cursor, the window of
 *      the chosen unit with its markers, the menu of orders. Then the status, the damage numbers, the map as fort_ground_view
 *      says (the map, the outlines of the ground, or both), the units, the ring of units and the explosions. Packets
 *      that move the origin stand between the parts that go with the map and those that stay on the screen. The place
 *      worked out for the windows beside the cursor is not used: they always stand at the right edge.
 * Entry: nothing. Exit: fort_window_place is the place of the windows, chosen_fort_unit is -1 when the chosen unit has fallen.
 */
void DrawFortPanels(void)
{
    HideFortMarkers();
    if (!fort_draw_buffer) {
        fort_buffer_origin_y = 248;
    } else {
        fort_buffer_origin_y = 8;
    }
    fort_window_place.x = fort_cursor.x;
    fort_window_place.y = fort_cursor.y;
    if (fort_window_place.x - fort_view_x < 40) {
        fort_window_place.x = fort_view_x + 40;
    }
    if (fort_window_place.x - fort_view_x > 200) {
        fort_window_place.x = fort_view_x + 200;
    }
    if (fort_window_place.y - fort_view_y >= 160) {
        fort_window_place.y -= 112;
    }
    fort_window_place.x = fort_view_x + 198;
    fort_window_place.y = fort_view_y - 14;
    if (fort_warning_time >= 16) {
        fort_warning_time = -1;
    }
    fort_warning_time++;
    if (fort_target_mark_time) {
        fort_target_mark_time--;
        DrawFortPicture(10, KEEP_PLACE, 0);
    }
    switch (fort_state) {
    case FORT_ENDS_IN_DEFEAT:
        if (fort_message_y == 64) {
            DrawFortButtonPrompt(79);
        }
        DrawFortMessage(fort_message_y);
        break;
    case FORT_ENDS_IN_VICTORY:
        DrawFortMessage(fort_message_y);
        break;
    case FORT_OPENS:
        if (fort_phase != 1) {
            DrawFortMessage(fort_message_y);
        }
        break;
    }
    if (fort_state == FORT_LOOKS_ROUND) {
        if (fort_blink_time & 0x20) {
            PLACE_PICTURE(44, fort_view_x + 136, fort_view_y + 104);
            DrawFortPicture(44, KEEP_PLACE, 0);
        }
        DrawFortStatus();
        DrawDamageNumbers();
    } else {
        SetFortPictureSource(1, 32, 48);
        switch (fort_cursor_mode) {
        case 0:
            break;
        case 1:
            if (!fort_outcome && fort_state != FORT_ASKS && fort_state != FORT_SHOWS_HELP) {
                if (chosen_fort_unit != -1) {
                    if (!fort_units[chosen_fort_unit].flags || fort_units[chosen_fort_unit].fadeTime) {
                        chosen_fort_unit = -1;
                    } else if (!fort_notice) {
                        SetFortSide();
                        DrawFortUnitWindow(-40, 16);
                        PlaceFortMarkers();
                    }
                } else if (fort_state == FORT_FIRST_BLOW || fort_state == FORT_SECOND_BLOW) {
                    PlaceFortMarkers();
                } else {
                    if (!fort_target_allowed) {
                        fort_pictures[5].shift = &fort_cursor;
                        DrawFortPicture(5, -4, -32);
                    }
                    DrawFortPicture(1, -4, -32);
                }
            }
            break;
        case 2:
            if (!fort_outcome) {
                SetFortSide();
                PlaceFortMarkers();
                DrawFortOrderMenu();
            }
            break;
        case 3:
            if (fort_state != FORT_SHOWS_LIST) {
                if (!fort_target_allowed) {
                    fort_pictures[5].shift = &fort_target;
                    DrawFortPicture(5, -4, -32);
                }
                SetFortPictureSource(9, 144, fort_order * 16);
                DrawFortPicture(9, 14, -32);
                DrawFortPicture(46, -4, -32);
            } else if (chosen_fort_unit != -1) {
                SetFortSide();
                DrawFortUnitWindow(-40, 16);
                PlaceFortMarkers();
            }
            break;
        }
        DrawFortStatus();
        DrawDamageNumbers();
    }
    DrawFortLimitLine();
    HoldFortView();
    switch (fort_ground_view) {
    case 0:
    case 1:
        DrawFortMap(fort_current_buffer->ot);
        break;
    case 3:
        DrawFortMap(fort_current_buffer->ot);
    case 2:
        DrawFortGroundMarks(&fort_current_buffer->ot[4094], fort_draw_buffer);
        break;
    }
    AddFortOrigin(4, -(fort_drawn_view_x + MAP_LEFT), 392 - fort_drawn_view_y, &fort_current_buffer->ot[2]);
    DrawFortUnits(fort_current_buffer->ot, fort_draw_buffer);
    fort_draw_depth = 0;
    DrawHireWheel(fort_current_buffer->ot, fort_draw_buffer);
    AddFortOrigin(0, 0, 0, &fort_current_buffer->ot[4095]);
    AddFortOrigin(1, -(fort_drawn_view_x + MAP_LEFT), 392 - fort_drawn_view_y, &fort_current_buffer->ot[4094]);
    AddFortOrigin(2, -(fort_drawn_view_x + MAP_LEFT), 392 - fort_drawn_view_y, &fort_current_buffer->ot[2]);
    AddFortOrigin(3, 0, 0, fort_current_buffer->ot);
    AddFortOrigin(5, 0, -8, &fort_current_buffer->ot[fort_draw_depth + 32]);
    DrawFortExplosions();
}
