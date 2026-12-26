/* The status of the battle on the screen: messages, button prompts, the gauge of the enemy's way, speed, notices, the
 * windows of the hiring. */
#include "condor.h"
#include "condor_inline.h"
#include "picture_inline.h"
#include "fort_panels.h"

/*
 * @routine condor 800BA804 DrawFortMessage
 * WHAT IT DOES: Draws the window of a message with its text.
 * HOW: The window and the text are the same two pictures as those of the hiring, so their size and their place in the
 *      texture are set each time. They stand at the height fort_message_y, not at the one given.
 * Entry: the height at which the message comes to rest. Exit: fort_message_rest_y is that height.
 */
void DrawFortMessage(s16 y)
{
    fort_message_rest_y = y;
    PLACE_PICTURE(17, fort_view_x + 32, fort_view_y + fort_message_y - 8);
    PLACE_PICTURE(18, fort_view_x + 32, fort_view_y + fort_message_y + 6);
    fort_pictures[17].columns = fort_pictures[18].columns = 16;
    fort_pictures[17].rows = 2;
    fort_pictures[18].rows = 1;
    SetFortPictureSource(17, 0, 136);
    SetFortPictureSource(18, 0, 224);
    DrawFortPicture(18, KEEP_PLACE, 0);
    DrawFortPicture(17, KEEP_PLACE, 0);
}

/*
 * @routine condor 800BAC4C DrawFortPictureAtHeight
 * WHAT IT DOES: Draws a picture at a height of the screen.
 * HOW: Sets the picture's height on the map from the view; its place from the left stays.
 * Entry: the picture's number, the height. Exit: nothing.
 */
void DrawFortPictureAtHeight(s16 index, s16 y)
{
    fort_pictures[index].y = fort_view_y + y;
    DrawFortPicture(index, KEEP_PLACE, 0);
}

/*
 * @routine condor 800BADD8 DrawFortPictureAt
 * WHAT IT DOES: Draws a picture at a place of the screen.
 * HOW: Sets the picture's place on the map from the view.
 * Entry: the picture's number, the place. Exit: nothing.
 */
void DrawFortPictureAt(s16 index, s16 x, s16 y)
{
    fort_pictures[index].x = fort_view_x + x;
    fort_pictures[index].y = fort_view_y + y;
    DrawFortPicture(index, KEEP_PLACE, 0);
}

/*
 * @routine condor 800BAF80 DrawFortButtonPrompt
 * WHAT IT DOES: Draws the two blinking button prompts side by side.
 * HOW: Every 16 frames the two pictures change between two parts of the texture, one the other way round.
 * Entry: the height on the screen. Exit: nothing.
 */
void DrawFortButtonPrompt(s16 y)
{
    if (fort_blink_time >> 4 & 1) {
        SetFortPictureSource(21, 240, 168);
    } else {
        SetFortPictureSource(21, 240, 184);
    }
    if (fort_blink_time >> 4 & 1) {
        SetFortPictureSource(51, 224, 184);
    } else {
        SetFortPictureSource(51, 224, 168);
    }
    PLACE_PICTURE(21, fort_view_x + 136, fort_view_y + y);
    DrawFortPicture(21, KEEP_PLACE, 0);
    PLACE_PICTURE(51, fort_view_x + 152, fort_view_y + y);
    DrawFortPicture(51, KEEP_PLACE, 0);
}

/*
 * @routine condor 800BB4EC DrawFortStatus
 * WHAT IT DOES: Draws the status of the battle over the map: the gauge at the left edge, the speed, a notice, the windows
 *      of the hiring, the question and the message of the first part.
 * HOW: The gauge shows how far the enemy has come, 0 to 96, with six pieces of 16; from 88 on a warning blinks and
 *      sounds. The speed is shown by three marks that are dark or bright. A notice dims the map, shows its text and the
 *      unit's name, and ends by itself after 480 frames.
 * Entry: nothing. Exit: fort_notice and fort_paused are 0 when the notice ends.
 */
void DrawFortStatus(void)
{
    s16 part;

    if (fort_phase != 1 && fort_state != FORT_SHOWS_HELP) {
        if (fort_enemy_advance >= 88 && !fort_outcome && fort_warning_time & 8) {
            if (!(fort_warning_time & 7)) {
                PlayFortSound(222, 1);
            }
            PLACE_PICTURE(30, fort_view_x + 12, fort_view_y + 83);
            DrawFortPicture(30, KEEP_PLACE, 0);
        }
        PLACE_PICTURE(27, fort_view_x + 12, fort_view_y + 80);
        DrawFortPicture(27, KEEP_PLACE, 0);
        PLACE_PICTURE(28, fort_view_x + 16, fort_view_y + 66);
        DrawFortPicture(28, KEEP_PLACE, 0);
        PLACE_PICTURE(29, fort_view_x + 16, fort_view_y + 181);
        DrawFortPicture(29, KEEP_PLACE, 0);
        fort_pictures[31].x = fort_view_x + 12;
        fort_pictures[32].x = fort_view_x + 12;
        fort_pictures[33].x = fort_view_x + 12;
        fort_pictures[34].x = fort_view_x + 12;
        fort_pictures[35].x = fort_view_x + 12;
        fort_pictures[36].x = fort_view_x + 12;
        part = fort_enemy_advance;
        if (part >= 16) {
            SetFortPictureSource(31, 16, 32);
            DrawFortPictureAtHeight(31, 163);
            SetFortPictureSource(36, 16, 16);
            DrawFortPictureAtHeight(36, 179 - part);
        } else {
            if (part >= 2) {
                SetFortPictureSource(31, 16, 47);
                DrawFortPictureAtHeight(31, 178);
            }
            SetFortPictureSource(36, 16, part);
            DrawFortPictureAtHeight(36, 163);
        }
        part -= 16;
        if (part >= 16) {
            DrawFortPictureAtHeight(32, 179 - part);
        }
        part -= 16;
        if (part >= 16) {
            DrawFortPictureAtHeight(33, 179 - part);
        }
        part -= 16;
        if (part >= 16) {
            DrawFortPictureAtHeight(34, 179 - part);
        }
        part -= 16;
        if (part >= 16) {
            DrawFortPictureAtHeight(35, 179 - part);
        }
        if (fort_speed >= 2) {
            SetFortPicturePalette(53, 0);
        } else {
            SetFortPicturePalette(53, 2);
        }
        if (fort_speed >= 3) {
            SetFortPicturePalette(54, 0);
        } else {
            SetFortPicturePalette(54, 2);
        }
        if (fort_speed >= 4) {
            SetFortPicturePalette(55, 0);
        } else {
            SetFortPicturePalette(55, 2);
        }
        DrawFortPictureAt(56, 280, 136);
        DrawFortPictureAt(52, 288, 176);
        DrawFortPictureAt(53, 288, 168);
        DrawFortPictureAt(54, 288, 160);
        DrawFortPictureAt(55, 288, 152);
        DrawFortPictureAt(57, 280, 184);
    }
    if (fort_notice) {
        if (!fort_paused) {
            fort_paused++;
            StartFortDimming();
        }
        if (fort_state != FORT_SHOWS_NOTICE) {
            DrawFortButtonPrompt(63);
        }
        PLACE_PICTURE(19, fort_view_x + 32, fort_view_y + fort_message_y - 24);
        PLACE_PICTURE(20, fort_view_x + 32, fort_view_y + fort_message_y - 21);
        DrawFortPicture(20, KEEP_PLACE, 0);
        DrawFortPicture(19, KEEP_PLACE, 0);
        DrawFortMessage(48);
        fort_state_time++;
        if (fort_state_time >= 480) {
            fort_notice = 0;
            fort_paused = 0;
            BrightenFort();
            SetFortUnitTitle(fort_units[chosen_fort_unit].kind, chosen_fort_unit);
        }
    }
    if (fort_state == FORT_HIRES) {
        PLACE_PICTURE(17, fort_view_x + 104, fort_view_y + 16);
        PLACE_PICTURE(18, fort_view_x + 136, fort_view_y + 21);
        fort_pictures[17].columns = 7;
        fort_pictures[17].rows = 2;
        fort_pictures[18].columns = 5;
        fort_pictures[18].rows = 2;
        SetFortPictureSource(17, 0, 200);
        SetFortPictureSource(18, 128, 192);
        DrawFortPicture(18, KEEP_PLACE, 0);
        DrawFortPicture(17, KEEP_PLACE, 0);
        PLACE_PICTURE(20, fort_view_x + 64, fort_view_y + 141);
        DrawFortPicture(20, KEEP_PLACE, 0);
        PLACE_PICTURE(39, fort_view_x - hire_health_shift + 132, fort_view_y + 159);
        DrawFortPicture(39, KEEP_PLACE, 0);
        PLACE_PICTURE(40, fort_view_x - hire_attack_shift + 136, fort_view_y + 172);
        DrawFortPicture(40, KEEP_PLACE, 0);
        PLACE_PICTURE(41, fort_view_x + 132, fort_view_y + 185);
        DrawFortPicture(41, KEEP_PLACE, 0);
        PLACE_PICTURE(48, fort_view_x + 166, fort_view_y + 170);
        DrawFortPicture(48, KEEP_PLACE, 0);
        PLACE_PICTURE(37, fort_view_x + 64, fort_view_y + 136);
        DrawFortPicture(37, KEEP_PLACE, 0);
        PLACE_PICTURE(38, fort_view_x + 64, fort_view_y + 168);
        DrawFortPicture(38, KEEP_PLACE, 0);
        part = fort_blink_time >> 3 & 3;
        if (part == 3) {
            part = 1;
        }
        SetFortPictureSource(58, 96, part * 32 + 16);
        PLACE_PICTURE(58, fort_view_x + 144, fort_view_y + 100);
        DrawFortPicture(58, KEEP_PLACE, 0);
    } else if (fort_phase == 1) {
        if (fort_state == FORT_ASKS) {
            fort_pictures[6].shift = NULL;
            DrawFortPicture(6, KEEP_PLACE, 0);
            fort_pictures[6].shift = &fort_window_place;
            PLACE_PICTURE(42, fort_view_x + 56, fort_view_y + 75);
            PLACE_PICTURE(43, fort_view_x + 64, fort_view_y + 89);
            DrawFortPicture(42, KEEP_PLACE, 0);
            DrawFortPicture(43, KEEP_PLACE, 0);
            PLACE_PICTURE(49, fort_view_x + 28, fort_view_y + 64);
            fort_pictures[49].shift = NULL;
            DrawFortPicture(49, KEEP_PLACE, 0);
            DrawFortMessage(48);
            fort_message_y = fort_message_rest_y;
        } else {
            DrawFortButtonPrompt(192);
            if (!fort_hire_request || fort_state != FORT_HIRES) {
                DrawFortMessage(176);
                fort_message_y = fort_message_rest_y;
            }
        }
    }
}
