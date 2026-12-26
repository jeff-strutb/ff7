/* The states of the battle in which the units wait: help, looking round, questions, walks of the cursor, the start. */
#include "condor.h"
#include "condor_inline.h"

#define SET_RECT(r, left, top, width, height) \
    (r)->x = (left), (r)->y = (top), (r)->w = (width), (r)->h = (height)

#define SET_LIGHT(p, light) (p)->r0 = (light), (p)->g0 = (light), (p)->b0 = (light)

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

/* Closes the question and shows message 12. */
extern __inline__ void CloseFortQuestion(void)
{
    PlayFortSound(4, 4);
    fort_state = FORT_RUNS;
    fort_paused = 0;
    BrightenFort();
    next_fort_message = 12;
}

/*
 * @routine condor 800A5B64 RunFortHelp
 * WHAT IT DOES: Shows the picture of help until a button closes it.
 * HOW: The help had taken the place of the map in the video memory. The button brings back the view, the part of the
 *      map and its palette from the copies in memory, and draws three frames before the screen is turned on again.
 * Entry: nothing. Exit: the battle runs again after the button.
 */
s32 RunFortHelp(void)
{
    fort_paused = 1;
    if (fort_buttons_pressed & 0x100) {
        PlayFortSound(1, 4);
        DrawSync(0);
        VSync(0);
        SetDispMask(0);
        fort_view_x = fort_kept_view_x;
        fort_view_y = fort_kept_view_y;
        SET_RECT(&fort_picture_area, 320, 0, 160, 220);
        LoadImage(&fort_picture_area, (u32 *)0x80150220);
        DrawSync(0);
        SET_RECT(&fort_picture_area, 0, 496, 256, 1);
        LoadImage(&fort_picture_area, (u32 *)0x80150014);
        DrawSync(0);
        fort_state = FORT_RUNS;
        ResetFortTiles(496, 128);
        BeginFortFrame();
        DrawFortPanels();
        ResetFortTiles(496, 128);
        BeginFortFrame();
        DrawFortPanels();
        ResetFortTiles(496, 128);
        BeginFortFrame();
        DrawFortPanels();
        VSync(0);
        SetDispMask(1);
        fort_paused = 0;
    }
}

/*
 * @routine condor 800A5E04 RunFortPause
 * WHAT IT DOES: Lets the player look round the map while the battle stands still.
 * HOW: The arrows move the view four times a frame, eight times with a second button. The start button goes on with the
 *      battle, or leaves it when it was opened for another battle number.
 * Entry: nothing. Exit: fort_way_out is 1 when the battle is left.
 */
s32 RunFortPause(void)
{
    fort_paused = 1;
    if (fort_buttons_held & 0xF000) {
        ScrollFortView(fort_buttons_held);
        ScrollFortView(fort_buttons_held);
        ScrollFortView(fort_buttons_held);
        ScrollFortView(fort_buttons_held);
        if (fort_buttons_held & 0x80) {
            ScrollFortView(fort_buttons_held);
            ScrollFortView(fort_buttons_held);
            ScrollFortView(fort_buttons_held);
            ScrollFortView(fort_buttons_held);
        }
    }
    if (fort_buttons_pressed & 0x800) {
        PlayFortSound(1, 4);
        if (fort_battle_number != fort_battle_before_look) {
            fort_way_out = 1;
        } else {
            fort_state = FORT_RUNS;
            fort_paused = 0;
            last_fort_fade = fort_fade_before_look;
            if (last_fort_fade == 1) {
                BrightenFort();
            } else {
                StartFortDimming();
            }
            UpdateFortUnitCounts();
            DropFortChoice();
            fort_cursor_moved = 1;
            fort_cursor.x = fort_cursor_view_x + fort_view_x;
            fort_cursor.y = fort_cursor_view_y + fort_view_y;
        }
    }
}

/*
 * @routine condor 800A6048 RunFortStartQuestion
 * WHAT IT DOES: Asks whether the battle shall be left.
 * HOW: Up and down move between the two answers, 16 lines apart. The first answer leaves; the second and the button for
 *      going back close the question.
 * Entry: nothing. Exit: fort_way_out is 3 when the battle is left.
 */
void RunFortStartQuestion(void)
{
    if (fort_buttons_pressed & 0x20) {
        if (!fort_answer_y) {
            PlayFortSound(1, 4);
            fort_way_out = 3;
        } else {
            CloseFortQuestion();
        }
    }
    if (fort_buttons_pressed & 0x40) {
        CloseFortQuestion();
    }
    if (fort_buttons_pressed & 0x1000) {
        PlayFortSound(1, 4);
        fort_answer_y -= 16;
        if (fort_answer_y < 0) {
            fort_answer_y = 16;
        }
    }
    if (fort_buttons_pressed & 0x4000) {
        PlayFortSound(1, 4);
        fort_answer_y += 16;
        if (fort_answer_y > 16) {
            fort_answer_y = 0;
        }
    }
    fort_pictures[6].y = fort_view_y + (fort_answer_y + 76);
}

/*
 * @routine condor 800A6298 GlideFortCursorToNotice
 * WHAT IT DOES: Lets the cursor walk to the unit of a notice or back from it.
 * HOW: Takes more steps each frame. At the end it depends on the notice: 0 goes on with the unit under the cursor, 1
 *      starts the fight with its first blow, any other ends the notice.
 * Entry: nothing. Exit: always 0.
 */
s32 GlideFortCursorToNotice(void)
{
    s32 i;

    SpeedUpFortCursor();
    for (i = 0; i < fort_cursor_steps; i++) {
        StepFortCursorGlide();
        if (!fort_state) {
            chosen_fort_unit = fort_notice_unit;
            ListFortOrders();
            UpdateFortUnitHealth();
            if (!fort_notice) {
                chosen_fort_unit = -1;
                fort_cursor_moved = 1;
                chosen_fort_unit = FindFortUnitsAt(&fort_cursor);
                OpenFortOrders();
            } else if (fort_notice == 1) {
                fort_state = FORT_FIRST_BLOW;
                fort_units[fort_fight_unit].hitStep = 1;
                fort_cursor_mode = 1;
            } else {
                fort_state = FORT_RUNS;
                fort_notice = 0;
                fort_paused = 0;
                fort_cursor_mode = 2;
            }
            return 0;
        }
    }
    return 0;
}

/*
 * @routine condor 800A6430 GlideFortCursorHome
 * WHAT IT DOES: Lets the cursor walk to a place the player has chosen from the menu.
 * HOW: While fort_target_mark_time runs, only a picture moves up and down. Then the cursor takes more steps each frame, or stops at
 *      once for order 4. At its end the unit under it is the chosen one.
 * Entry: nothing. Exit: always 0.
 */
s32 GlideFortCursorHome(void)
{
    s32 i;

    if (fort_target_mark_time) {
        fort_pictures[10].x = -8;
        fort_pictures[10].y = -32 - fort_target_mark_time / 4 % 3;
    } else {
        SpeedUpFortCursor();
        for (i = 0; i < fort_cursor_steps; i++) {
            if (fort_order == 4) {
                fort_state = FORT_RUNS;
            } else {
                StepFortCursorGlide();
            }
            if (!fort_state) {
                BrightenFort();
                fort_paused = 0;
                chosen_fort_unit = -1;
                fort_cursor_moved = 1;
                chosen_fort_unit = FindFortUnitsAt(&fort_cursor);
                UpdateFortUnitHealth();
                return 0;
            }
        }
    }
    return 0;
}

/*
 * @routine condor 800A65BC RunFortOpening
 * WHAT IT DOES: Opens the battle: the map gets bright, the message leaves, and the view goes down to the fort's foot.
 * HOW: The brightness goes up by 2 a frame to 128 and waits until the tiles have the same palette in both draw buffers. The
 *      message moves up until it is off the screen, but not in the first part. Then the cursor is moved down three times
 *      a frame until the view reaches line 328.
 * Entry: nothing. Exit: the battle runs at the end.
 */
s32 RunFortOpening(void)
{
    s32 i;

    fort_paused = 1;
    if (!fort_state_time) {
        if (fort_brightness < 128) {
            for (i = 0; i < MAP_TILES; i++) {
                SET_LIGHT(&fort_buffers[fort_draw_buffer].tiles[i], fort_brightness);
            }
            fort_brightness += 2;
        } else {
            fort_brightness = 128;
            if (fort_buffers[0].tiles[0].clut == fort_buffers[1].tiles[0].clut) {
                BrightenFort();
                fort_state_time++;
            }
        }
    } else if (fort_state_time == 1) {
        if (fort_phase == 1) {
            fort_state_time++;
        } else {
            fort_message_y -= 2;
            if (fort_message_y == -24) {
                fort_state_time++;
            }
        }
    } else {
        MoveFortCursorPlace(0x4000, &fort_cursor);
        MoveFortCursorPlace(0x4000, &fort_cursor);
        MoveFortCursorPlace(0x4000, &fort_cursor);
        if (fort_view_y >= 328) {
            fort_state = FORT_RUNS;
            fort_paused = 0;
        }
    }
}
