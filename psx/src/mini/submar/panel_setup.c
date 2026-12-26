/* Building the packets of the panel. */
#include "ff7.h"
#include "submar.h"

/* The drawing mode of the panel's pictures; mix says how their see-through parts are mixed with what lies behind. */
#define PICTURE_MODE(packet, picture, mix) \
    SetDrawMode(packet, 0, 0, getTPage((picture).mode, mix, (picture).area.x, (picture).area.y), 0)

/*
 * @routine submar 800A4D90 SubPanelInit
 * WHAT IT DOES: Ties the packets of the panel together and gives each its palette.
 * HOW: The places and the sizes stand in the packets already. A part of the panel is a chain of packets; it is put into
 *      the panel's order table later, as a whole. The palettes lie below one another, so a number is added to the
 *      first one's. The word for the stage's count of enemies is written here as well.
 * Entry: the two pictures are loaded. Exit: the packets from panel_warning_lamps on.
 */
void SubPanelInit(void)
{
    u16 clut;
    s32 i;
    s32 digit;

    clut = sub_panel_picture.clut;
    ClearOTag(panel_order_table, 20);
    ClearOTag(warning_order_table, 8);
    for (i = 0; i < 4; i++) {
        PICTURE_MODE(&panel_warning_lamps[i].mode, sub_panel_picture, 1);
        panel_warning_lamps[i].sprite.clut = clut + 3;
        MargePrim(&panel_warning_lamps[i].mode, &panel_warning_lamps[i].sprite);
    }
    panel_warning_lamps[0].sprite.clut = clut + 1;
    panel_warning_lamps[1].sprite.clut = clut + 1;

    PICTURE_MODE(&panel_depth_scale.mode, sub_panel_picture, 1);
    panel_depth_scale.frame.clut = clut;
    MargePrim(&panel_depth_scale.mode, &panel_depth_scale.frame);
    PICTURE_MODE(&panel_depth_scale.numberMode, sub_panel_picture, 0);
    setaddr(&panel_depth_scale.numberMode, &panel_depth_scale.numbers[0]);
    for (i = 0; i < 6; i++) {
        panel_depth_scale.numbers[i].clut = clut;
        panel_depth_scale.numbers[i + 1].clut = clut;
        setaddr(&panel_depth_scale.numbers[i], &panel_depth_scale.numbers[i + 1]);
    }
    setaddr(&panel_depth_scale.mode, &panel_depth_scale.numberMode);

    PICTURE_MODE(&panel_speed_scale.mode, sub_panel_picture, 1);
    panel_speed_scale.frame.clut = clut;
    MargePrim(&panel_speed_scale.mode, &panel_speed_scale.frame);
    PICTURE_MODE(&panel_speed_scale.numberMode, sub_panel_picture, 0);
    setaddr(&panel_speed_scale.numberMode, &panel_speed_scale.numbers[0]);
    for (i = 0; i < 6; i++) {
        panel_speed_scale.numbers[i].clut = clut;
        panel_speed_scale.numbers[i + 1].clut = clut;
        setaddr(&panel_speed_scale.numbers[i], &panel_speed_scale.numbers[i + 1]);
    }
    setaddr(&panel_speed_scale.mode, &panel_speed_scale.numberMode);

    panel_pitch_gauge[0].clut = clut;
    panel_pitch_gauge[1].clut = clut;
    panel_pitch_gauge[2].clut = clut;
    panel_pitch_gauge[3].clut = clut;
    setaddr(&panel_pitch_gauge[0], &panel_pitch_gauge[1]);
    setaddr(&panel_pitch_gauge[1], &panel_pitch_gauge[2]);
    setaddr(&panel_pitch_gauge[2], &panel_pitch_gauge[3]);
    termPrim(&panel_pitch_gauge[3]);

    panel_depth_needle.needle.clut = clut;
    setaddr(&panel_depth_needle.needle, &panel_depth_needle.digits[0]);
    for (i = 0; i < 3; i++) {
        panel_depth_needle.digits[i].clut = clut;
        setaddr(&panel_depth_needle.digits[i], &panel_depth_needle.digits[i + 1]);
    }
    panel_depth_needle.digits[3].clut = clut;
    termPrim(&panel_depth_needle.digits[3]);

    panel_speed_needle.needle.clut = clut;
    setaddr(&panel_speed_needle.needle, &panel_speed_needle.digits[0]);
    for (i = 0; i < 3; i++) {
        panel_speed_needle.digits[i].clut = clut;
        setaddr(&panel_speed_needle.digits[i], &panel_speed_needle.digits[i + 1]);
    }
    panel_speed_needle.digits[3].clut = clut;
    termPrim(&panel_speed_needle.digits[3]);

    panel_compass[0].clut = clut;
    panel_compass[1].clut = clut;
    panel_compass[2].clut = clut;
    setaddr(&panel_compass[0], &panel_compass[2]);
    setaddr(&panel_compass[1], &panel_compass[2]);
    termPrim(&panel_compass[2]);

    PICTURE_MODE(&panel_hull_bar.barMode, sub_panel_picture, 1);
    PICTURE_MODE(&panel_hull_bar.frameMode, sub_panel_picture, 0);
    panel_hull_bar.frame.clut = clut;
    MargePrim(&panel_hull_bar.barMode, &panel_hull_bar.bar);
    MargePrim(&panel_hull_bar.frameMode, &panel_hull_bar.frame);
    setaddr(&panel_hull_bar.barMode, &panel_hull_bar.frameMode);
    termPrim(&panel_hull_bar.frameMode);

    panel_right_window.picture.tpage = getTPage(sub_panel_picture.mode, 0, sub_panel_picture.area.x, sub_panel_picture.area.y);
    panel_right_window.frame.clut = clut + 2;
    panel_right_window.label.clut = clut;
    panel_right_window.picture.clut = clut + 1;
    MargePrim(&panel_right_window.frame, &panel_right_window.label);
    setaddr(&panel_right_window.frame, &panel_right_window.picture);
    termPrim(&panel_right_window.picture);

    panel_left_window.picture.tpage = getTPage(sub_panel_picture.mode, 0, sub_panel_picture.area.x, sub_panel_picture.area.y);
    panel_left_window.frame.clut = clut + 2;
    panel_left_window.label.clut = clut;
    panel_left_window.picture.clut = clut + 1;
    panel_left_window.cover.clut = clut;
    MargePrim(&panel_left_window.frame, &panel_left_window.label);
    setaddr(&panel_left_window.frame, &panel_left_window.picture);
    setaddr(&panel_left_window.picture, &panel_left_window.cover);
    termPrim(&panel_left_window.cover);

    panel_picture_one[0].clut = clut;
    panel_picture_one[1].clut = clut;
    MargePrim(&panel_picture_one[0], &panel_picture_one[1]);
    termPrim(&panel_picture_one[0]);
    panel_picture_two[0].clut = clut;
    panel_picture_two[1].clut = clut;
    MargePrim(&panel_picture_two[0], &panel_picture_two[1]);
    termPrim(&panel_picture_two[0]);
    panel_picture_three[0].clut = clut;
    panel_picture_three[1].clut = clut;
    MargePrim(&panel_picture_three[0], &panel_picture_three[1]);
    termPrim(&panel_picture_three[0]);

    for (i = 0; i < 4; i++) {
        panel_tubes[i].clut = clut;
    }
    for (i = 4; i < 8; i++) {
        panel_tubes[i].clut = clut + 3;
    }
    for (i = 0; i < 7; i++) {
        setaddr(&panel_tubes[i], &panel_tubes[i + 1]);
    }
    termPrim(&panel_tubes[7]);
    panel_pause_picture.clut = clut + 4;
    panel_pause_picture.u0 = 0;
    panel_pause_picture.v0 = 96;
    termPrim(&panel_pause_picture);

    for (i = 0; i < 5; i++) {
        panel_time_left[i].clut = clut + 7;
        setaddr(&panel_time_left[i], &panel_time_left[i + 1]);
    }
    panel_time_left[5].clut = clut + 7;
    termPrim(&panel_time_left[5]);

    PICTURE_MODE(&panel_message_mode, sub_message_picture, 1);
    addPrim(&panel_order_table[14], &panel_message_mode);
    PICTURE_MODE(&sub_fade_tile.mode, sub_message_picture, 1);
    MargePrim(&sub_fade_tile.mode, &sub_fade_tile.tile);
    termPrim(&sub_fade_tile.mode);

    for (i = 0; i < 14; i++) {
        message_mission_complete[i].clut = clut + 5;
        setaddr(&message_mission_complete[i], &message_mission_complete[i + 1]);
    }
    message_mission_complete[14].clut = clut + 5;
    termPrim(&message_mission_complete[14]);
    for (i = 0; i < 16; i++) {
        message_mission_incomplete[i].clut = clut + 5;
        setaddr(&message_mission_incomplete[i], &message_mission_incomplete[i + 1]);
    }
    message_mission_incomplete[16].clut = clut + 5;
    termPrim(&message_mission_incomplete[16]);
    for (i = 0; i < 8; i++) {
        message_time_limit[i].clut = clut + 5;
        setaddr(&message_time_limit[i], &message_time_limit[i + 1]);
    }
    message_time_limit[8].clut = clut + 5;
    termPrim(&message_time_limit[8]);
    for (i = 0; i < 4; i++) {
        message_pause[i].clut = clut + 5;
        setaddr(&message_pause[i], &message_pause[i + 1]);
    }
    message_pause[4].clut = clut + 5;
    termPrim(&message_pause[4]);
    for (i = 0; i < 7; i++) {
        message_quit[i].clut = clut + 5;
        setaddr(&message_quit[i], &message_quit[i + 1]);
    }
    message_quit[7].clut = clut + 5;
    termPrim(&message_quit[7]);
    for (i = 0; i < 9; i++) {
        message_score[i].clut = clut + 5;
        setaddr(&message_score[i], &message_score[i + 1]);
    }
    message_score[9].clut = clut + 5;
    termPrim(&message_score[9]);
    for (i = 0; i < 10; i++) {
        message_targets[i].clut = clut + 5;
        setaddr(&message_targets[i], &message_targets[i + 1]);
    }
    message_targets[10].clut = clut + 5;
    termPrim(&message_targets[10]);

    digit = enemy_sub_total[0] / 10;
    message_targets[9].u0 = digit * 16;
    digit = enemy_sub_total[0] - digit * 10;
    message_targets[10].u0 = digit * 16;
}
