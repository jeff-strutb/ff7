/* What the player's buttons do in the battle: choosing a unit, the menu of orders, the help, the speed. */
#include "fort_play.h"

#define FIRST_ENEMY_SLOT 20
#define MOST_ALLIES 20
#define SLOWEST 1
#define FASTEST 4

/* The help and the copies of what it takes the place of in the video memory. */
#define HELP_PIXELS ((u32 *)0x80168220)
#define HELP_PALETTE ((u32 *)0x80168014)
#define KEPT_MAP_PIXELS ((u32 *)0x80150220)
#define KEPT_MAP_PALETTE ((u32 *)0x80150014)

#define SET_RECT(r, left, top, width, height) \
    (r)->x = (left), (r)->y = (top), (r)->w = (width), (r)->h = (height)

/* The sound driver's next command as one record. */
typedef struct {
    s16 command;
    s32 values[2];
} SoundCommand;

#define SOUND_COMMAND ((SoundCommand *)&sound_command)

/* The same as PlayFortSound, for places that send several sounds in a row. */
extern __inline__ void SendFortSound(s16 id, s16 channel)
{
    SOUND_COMMAND->command = channel + 39;
    SOUND_COMMAND->values[0] = 64;
    SOUND_COMMAND->values[1] = id;
    RunSoundCommand();
}

/* DarkenFort: starts the fade to a dark map. */
extern __inline__ void DarkenFort(void)
{
    fort_fade = 3;
    fort_fade_first_buffer = fort_fade_second_buffer = 1;
}

/* Gives the tiles of this frame's map their palette and brightness. */
extern __inline__ void ResetFortTiles(s32 clutY, s32 light)
{
    FortBuffer *packets;
    SPRT_16 *tile;
    u16 clut;
    s32 row;
    s32 column;

    packets = fort_current_buffer;
    clut = GetClut(0, clutY);
    tile = packets->tiles;
    for (row = 0; row < 14; row++) {
        for (column = 0; column < 21; column++) {
            tile->clut = clut;
            tile->r0 = tile->g0 = tile->b0 = light;
            tile++;
        }
    }
}

/* The cursor starts with one step a frame. */
extern __inline__ void SlowFortCursor(void)
{
    fort_cursor_steps = 1;
    fort_cursor_steps_limit = 16;
}

/* Moves the cursor with the arrows: one step a frame, two from the third frame on and four from the fourth. */
extern __inline__ s16 MoveFortCursorFaster(void)
{
    fort_cursor_hold_time++;
    if (fort_cursor_hold_time > 16) {
        fort_cursor_hold_time = 16;
    }
    MoveFortCursor(fort_buttons_held);
    if (fort_cursor_hold_time <= 2) {
        return 0;
    }
    MoveFortCursor(fort_buttons_held);
    if (fort_cursor_hold_time <= 3) {
        return 0;
    }
    MoveFortCursor(fort_buttons_held);
    MoveFortCursor(fort_buttons_held);
    return 0;
}

/* The arrow buttons that lead from the last place to a new one, for one coordinate. */
#define FIND_WAY(buttons, place, last, back, forth) { \
    if ((place) < (last)) { \
        (buttons) |= (back); \
    } \
    if ((place) > (last)) { \
        (buttons) |= (forth); \
    } \
}


/* Allows an order when there is ground under the target cursor. */
extern __inline__ s16 CheckFortTarget(void)
{
    FortPlace place;
    s16 result;

    place.x = fort_target.x;
    place.y = MAP_TOP - fort_target.y;
    place.z = -SKY_HEIGHT;
    result = IsFortGroundMissing(0, &place);
    if (result == 1) {
        return 1;
    }
    fort_target_allowed = 1;
    return 0;
}

/*
 * @routine condor 800A93A0 OpenFortOrders
 * WHAT IT DOES: Opens the menu of orders for the chosen unit.
 * HOW: Writes its health, puts the hand on the first line, dims the map and lists the orders. The original has this both
 *      as a routine and copied into the last routine of this file.
 * Entry: nothing. Exit: 1 while the units are placed, else 0; fort_cursor_mode is 2 when the menu is open.
 */
__inline__ s16 OpenFortOrders(void)
{
    if (fort_phase == 1) {
        return 1;
    }
    if (chosen_fort_unit != -1) {
        UpdateFortUnitHealth();
        fort_cursor_mode = CURSOR_IN_ORDERS;
        fort_order_line = 0;
        fort_order_hand_x = fort_order_hand_x_copy = -8;
        fort_answer_y = fort_order_top_y = 1;
        StartFortDimming();
        ListFortOrders();
    }
    return 0;
}

/*
 * @routine condor 800A94B0 CheckFortPlaceToHire
 * WHAT IT DOES: Finds out whether a unit can be hired at the cursor.
 * HOW: It cannot while something else goes on, on a chosen unit, with twenty units on the field, or behind the line,
 *      which lies at 672 as long as the units are placed. At last the place itself must be free and have ground.
 * Entry: nothing. Exit: 0 and fort_target_allowed is 1 when it can, else 1.
 */
s16 CheckFortPlaceToHire(void)
{
    FortPlace place;
    s16 result;

    if (fort_state) {
        return 1;
    }
    if (fort_notice) {
        return 1;
    }
    if (chosen_fort_unit != -1) {
        return 1;
    }
    if (fort_ally_count >= MOST_ALLIES) {
        return 1;
    }
    if (fort_phase == 1) {
        if (fort_cursor.y >= 672) {
            return 1;
        }
    } else if (fort_cursor.y >= fort_place_limit) {
        return 1;
    }
    place.x = fort_cursor.x;
    place.y = MAP_TOP - fort_cursor.y;
    place.z = -SKY_HEIGHT;
    result = IsFortPlaceBlocked(0, &place);
    if (result == 1) {
        return 1;
    }
    fort_target_allowed = 1;
    return 0;
}

/*
 * @routine condor 800A95C0 DropFortChoice
 * WHAT IT DOES: Drops the choice of a unit.
 * HOW: Also sets two numbers back that nothing in the program is known to read. The original has this both as a routine
 *      and copied into the last routine of this file.
 * Entry: nothing. Exit: chosen_fort_unit is -1.
 */
__inline__ void DropFortChoice(void)
{
    chosen_fort_unit = -1;
    fort_no_choice_first = 256;
    fort_no_choice_second = 0;
}

/*
 * @routine condor 800A95E8 OpenFortHelp
 * WHAT IT DOES: Shows the picture of help in the place of the map.
 * HOW: Ends the sounds, keeps the view, and copies the part of the map in the video memory and its palette to memory. The
 *      palette goes black and three frames are drawn. With the screen off the help and its palette are loaded, and
 *      three more frames are drawn with it before the screen is turned on.
 * Entry: nothing. Exit: fort_state is the state of help.
 */
void OpenFortHelp(void)
{
    s16 black[256];
    s16 i;

    for (i = 0; i < 256; i++) {
        black[i] = 0;
    }
    SendFortSound(1, 4);
    SendFortSound(0, 1);
    SendFortSound(0, 2);
    SendFortSound(0, 3);
    fort_kept_view_x = fort_view_x;
    fort_kept_view_y = fort_view_y;
    SET_RECT(&fort_picture_area, 320, 0, 160, 220);
    StoreImage(&fort_picture_area, KEPT_MAP_PIXELS);
    DrawSync(0);
    SET_RECT(&fort_picture_area, 0, 496, 256, 1);
    StoreImage(&fort_picture_area, KEPT_MAP_PALETTE);
    DrawSync(0);
    SET_RECT(&fort_picture_area, 0, 496, 256, 1);
    LoadImage(&fort_picture_area, black);
    DrawSync(0);
    ResetFortTiles(504, 128);
    BeginFortFrame();
    DrawFortPanels();
    ResetFortTiles(504, 128);
    BeginFortFrame();
    DrawFortPanels();
    ResetFortTiles(504, 128);
    BeginFortFrame();
    DrawFortPanels();
    fort_state = FORT_SHOWS_HELP;
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    fort_view_x = 0;
    fort_view_y = 6;
    SET_RECT(&fort_picture_area, 320, 0, 160, 220);
    LoadImage(&fort_picture_area, HELP_PIXELS);
    DrawSync(0);
    SET_RECT(&fort_picture_area, 0, 496, 256, 1);
    LoadImage(&fort_picture_area, HELP_PALETTE);
    DrawSync(0);
    ResetFortTiles(496, 160);
    BeginFortFrame();
    DrawFortPanels();
    ResetFortTiles(496, 160);
    BeginFortFrame();
    DrawFortPanels();
    ResetFortTiles(496, 160);
    BeginFortFrame();
    DrawFortPanels();
    VSync(0);
    SetDispMask(1);
}

/*
 * @routine condor 800A9B20 ControlFortBattle
 * WHAT IT DOES: Reads the buttons and does what they say in the battle.
 * HOW: Arrows repeat after 10 frames and then every 4. A state other than the battle itself takes the buttons for itself.
 *      A notice is answered with a walk to its unit or closed. Else the buttons work by what the cursor is used for:
 *      choosing a unit or a place, going through the menu of orders, or aiming an order. Then come the buttons for
 *      looking round, for help and for the speed, which has two pairs. At last the camera is set for the drawing.
 * Entry: the view matrix; the second one is not used. Exit: how the battle was ended, or 0.
 */
s32 ControlFortBattle(MATRIX *view, MATRIX *unused)
{
    FortUnit *unit;
    s32 way;
    s16 place;
    s32 ending;

    ending = 0;
    fort_buttons_held = PadReadBoth();
    fort_buttons_pressed = fort_buttons_held ^ last_fort_buttons;
    fort_buttons_pressed &= fort_buttons_held;
    last_fort_buttons = fort_buttons_held;
    if (fort_way_out) {
        ending = fort_way_out;
    }
    fort_buttons_repeated = 0;
    if (fort_buttons_held & 0xF00F) {
        if (fort_buttons_pressed & 0xF00F) {
            fort_button_wait = 10;
            fort_buttons_repeated = fort_buttons_pressed;
        }
        fort_button_wait--;
        if (fort_button_wait < 0) {
            fort_button_wait = 3;
            fort_buttons_repeated = fort_buttons_held & 0xF00F;
        }
    } else {
        fort_button_wait = 10;
    }
    if (fort_state) {
        RunFortState();
    } else if (fort_notice) {
        if (fort_buttons_pressed & 0xA0) {
            if (fort_buttons_pressed & 0x20) {
                fort_skips_orders = 0;
            } else {
                fort_skips_orders = 1;
            }
            unit = &fort_units[fort_notice_unit];
            SetFortStep(fort_cursor.x, fort_cursor.y, unit->x, unit->y);
            fort_walk_step_x = fort_step_x;
            fort_walk_step_y = fort_step_y;
            fort_state = FORT_WALKS_TO_NOTICE;
            SlowFortCursor();
        }
        if (fort_buttons_pressed & 0x50) {
            fort_paused = 0;
            fort_notice = 0;
            BrightenFort();
            SetFortUnitTitle(fort_units[chosen_fort_unit].kind, chosen_fort_unit);
        }
    } else {
        if (fort_buttons_pressed & 0x20) {
            switch (fort_cursor_mode) {
            case CURSOR_AIMS:
                if (fort_target_allowed) {
                    fort_target_allowed = 0;
                    PlayFortSound(1, 4);
                    fort_list_answer = 0;
                    GiveFortOrder();
                    if (fort_list_answer != 2) {
                        DropFortChoice();
                        fort_paused = 1;
                        fort_target_mark_time = 30;
                        fort_pictures[10].x = -8;
                        fort_pictures[10].y = -24 - fort_target_mark_time / 4 % 3;
                        fort_state = FORT_WALKS_TO_UNIT;
                        fort_cursor_mode = CURSOR_CHOOSES;
                        SetFortStep(fort_target.x, fort_target.y, fort_cursor.x, fort_cursor.y);
                        fort_walk_step_x = fort_step_x;
                        fort_walk_step_y = fort_step_y;
                        SlowFortCursor();
                    }
                } else {
                    PlayFortSound(3, 4);
                }
                break;
            case CURSOR_IN_ORDERS:
                SendFortSound(1, 4);
                SendFortSound(0, 1);
                SendFortSound(0, 2);
                SendFortSound(0, 3);
                ChooseFortOrder();
                break;
            case CURSOR_CHOOSES:
                if (chosen_fort_unit != -1) {
                    PlayFortSound(1, 4);
                    FindFortUnitsAt(&fort_cursor);
                    if (found_fort_unit_count) {
                        if (found_fort_unit_count == 1) {
                            if (fort_units[chosen_fort_unit].kind < FIRST_ENEMY_KIND) {
                                OpenFortOrders();
                            }
                        } else {
                            RunFortUnitList();
                        }
                    }
                } else {
                    fort_limit_glow = 192;
                    if (fort_target_allowed) {
                        fort_hire_request++;
                    } else {
                        PlayFortSound(3, 4);
                    }
                }
                break;
            }
        }
        if (fort_buttons_pressed & 0x40) {
            if (fort_phase == 1) {
                PlayFortSound(1, 4);
                fort_state = FORT_ASKS;
                fort_paused = 1;
                chosen_fort_unit = -1;
                StartFortDimming();
                fort_answer_y = 16;
                fort_pictures[6].x = fort_view_x + 48;
                fort_pictures[6].y = fort_view_y + (fort_answer_y + 76);
                SET_RECT(&fort_picture_area, 960, 224, 64, 16);
                LoadImage(&fort_picture_area, FORT_QUESTION_PIXELS);
                SetFortUnitTitle(-1, 0);
            } else {
                switch (fort_cursor_mode) {
                case CURSOR_IN_ORDERS:
                    PlayFortSound(4, 4);
                    fort_cursor_mode = CURSOR_CHOOSES;
                    BrightenFort();
                    break;
                case CURSOR_AIMS:
                    PlayFortSound(4, 4);
                    fort_state = FORT_WALKS_TO_NOTICE;
                    SetFortStep(fort_target.x, fort_target.y, fort_cursor.x, fort_cursor.y);
                    fort_walk_step_x = fort_step_x;
                    fort_walk_step_y = fort_step_y;
                    SlowFortCursor();
                    break;
                }
            }
        }
        if (fort_cursor_mode <= CURSOR_CHOOSES) {
            fort_target_allowed = 0;
            if (fort_buttons_held & 0xF000) {
                MoveFortCursorFaster();
                if (fort_buttons_held & 0x80) {
                    MoveFortCursorFaster();
                }
                CheckFortPlaceToHire();
                DropFortChoice();
                fort_cursor_moved = 1;
            } else {
                fort_cursor_hold_time = 0;
                if (fort_cursor_moved == 1) {
                    fort_cursor_moved = 0;
                    chosen_fort_unit = FindFortUnitsAt(&fort_cursor);
                    UpdateFortUnitHealth();
                    last_fort_cursor.x = fort_cursor.x;
                    last_fort_cursor.y = fort_cursor.y;
                    if (chosen_fort_unit != -1 && !fort_units[chosen_fort_unit].flags) {
                        chosen_fort_unit = -1;
                    }
                    if (chosen_fort_unit != -1) {
                        if (chosen_fort_unit >= FIRST_ENEMY_SLOT) {
                            chosen_fort_side = 1;
                        } else {
                            chosen_fort_side = 0;
                        }
                        way = 0;
                        place = fort_units[chosen_fort_unit].x;
                        FIND_WAY(way, place, last_fort_cursor.x, 0x8000, 0x2000);
                        place = fort_units[chosen_fort_unit].y;
                        FIND_WAY(way, place, last_fort_cursor.y, 0x1000, 0x4000);
                        last_fort_cursor.x = fort_cursor.x;
                        last_fort_cursor.y = fort_cursor.y;
                        if (way) {
                            MoveFortCursor(way);
                        }
                        fort_cursor.x = fort_units[chosen_fort_unit].x;
                        fort_cursor.y = fort_units[chosen_fort_unit].y;
                    }
                }
                CheckFortPlaceToHire();
                if (chosen_fort_unit != -1) {
                    last_fort_cursor.x = fort_cursor.x;
                    last_fort_cursor.y = fort_cursor.y;
                    way = 0;
                    place = fort_units[chosen_fort_unit].x;
                    FIND_WAY(way, place, last_fort_cursor.x, 0x8000, 0x2000);
                    place = fort_units[chosen_fort_unit].y;
                    FIND_WAY(way, place, last_fort_cursor.y, 0x1000, 0x4000);
                    last_fort_cursor.x = fort_cursor.x;
                    last_fort_cursor.y = fort_cursor.y;
                    if (way) {
                        MoveFortCursor(way);
                    }
                    fort_cursor.x = fort_units[chosen_fort_unit].x;
                    fort_cursor.y = fort_units[chosen_fort_unit].y;
                }
            }
        } else if (fort_cursor_mode == CURSOR_IN_ORDERS) {
            if (fort_buttons_repeated & 0x1000) {
                PlayFortSound(1, 4);
                if (!fort_order_line) {
                    fort_order_line = fort_order_count;
                    fort_answer_y = fort_order_top_y + fort_order_count * 16;
                }
                fort_order_line--;
                fort_answer_y -= 16;
            }
            if (fort_buttons_repeated & 0x4000) {
                PlayFortSound(1, 4);
                if (fort_order_line == fort_order_count - 1) {
                    fort_order_line = -1;
                    fort_answer_y = fort_order_top_y - 16;
                }
                fort_order_line++;
                fort_answer_y += 16;
            }
        } else {
            fort_target_allowed = 0;
            if (fort_buttons_held & 0xF000) {
                MoveFortCursorFaster();
                if (fort_buttons_held & 0x80) {
                    MoveFortCursorFaster();
                }
                fort_order = 3;
            } else {
                fort_cursor_hold_time = 0;
                fort_target_unit = FindFortUnitsAt(&fort_target);
                if (fort_target_unit != -1) {
                    fort_target.x = fort_units[fort_target_unit].x;
                    fort_target.y = fort_units[fort_target_unit].y;
                    if (chosen_fort_unit == fort_target_unit) {
                        fort_order = 4;
                    } else if (fort_units[fort_target_unit].kind < FIRST_ENEMY_KIND) {
                        if (fort_units[chosen_fort_unit].kind == 12) {
                            fort_order = 2;
                        } else {
                            fort_order = 3;
                        }
                    } else {
                        fort_order = 0;
                    }
                } else {
                    fort_order = 3;
                }
            }
            if (!fort_state) {
                CheckFortTarget();
            }
        }
        if (fort_buttons_pressed & 0x800 && !fort_state && fort_phase != 1) {
            SendFortSound(1, 4);
            fort_state = FORT_LOOKS_ROUND;
            fort_fade_before_look = last_fort_fade;
            DarkenFort();
            fort_battle_before_look = fort_battle_number;
            UpdateFortUnitCounts();
            SendFortSound(0, 1);
            SendFortSound(0, 2);
            SendFortSound(0, 3);
            fort_cursor_view_x = fort_cursor.x - fort_view_x;
            fort_cursor_view_y = fort_cursor.y - fort_view_y;
            fort_cursor.x = fort_view_x + 160;
            fort_cursor.y = fort_view_y + 104;
        }
        if (fort_buttons_pressed & 0x100 && fort_cursor_mode <= CURSOR_CHOOSES && !fort_state && fort_phase != 1) {
            OpenFortHelp();
        }
        if (fort_buttons_pressed & 1) {
            PlayFortSound(1, 4);
            if (fort_speed > SLOWEST) {
                fort_speed--;
            }
        }
        if (fort_buttons_pressed & 2) {
            PlayFortSound(1, 4);
            if (fort_speed < FASTEST) {
                fort_speed++;
            }
        }
        if (fort_buttons_pressed & 4) {
            PlayFortSound(1, 4);
            if (fort_speed > SLOWEST) {
                fort_speed--;
            }
        }
        if (fort_buttons_pressed & 8) {
            PlayFortSound(1, 4);
            if (fort_speed < FASTEST) {
                fort_speed++;
            }
        }
    }
    SetRotMatrix(view);
    SetTransMatrix(view);
    return ending;
}

/*
 * @routine condor 800AB5BC ListFortOrders
 * WHAT IT DOES: Lists the orders the chosen unit can get, by its role.
 * HOW: One or two of them: 2 sends it away, 3 sends it to a place, 5 turns it, 0 holds it where it is.
 * Entry: nothing. Exit: fort_order_count is the number of orders, fort_order_first the first and fort_order_second the second.
 */
void ListFortOrders(void)
{
    switch (fort_units[chosen_fort_unit].role) {
    case 0:
        fort_order_count = 1;
        fort_order_first = 2;
        break;
    case 1:
        fort_order_count = 1;
        fort_order_first = 3;
        break;
    case 2:
        fort_order_count = 1;
        fort_order_first = 3;
        break;
    case 3:
    case 4:
        fort_order_count = 2;
        fort_order_first = 5;
        fort_order_second = 2;
        break;
    case 5:
        fort_order_count = 1;
        fort_order_first = 3;
        break;
    case 6:
        fort_order_count = 2;
        fort_order_first = 3;
        fort_order_second = 0;
        break;
    case 7:
        fort_order_count = 0;
        break;
    default:
        fort_order_count = 0;
        break;
    }
}
