/* What moves on the panel during a stage: the warning lamps, the gauges, the numbers and the small pictures. */
#include "ff7.h"
#include "submar.h"

#define WORD_OF(member) (*(s32 *)&(member))

/*
 * @routine submar 800A65D0 SubWarningsShow
 * WHAT IT DOES: Shows the warnings that hold and sets how loud the warning sound is.
 * HOW: Each warning adds to the volume. Those of the first kind have two colours.
 * Entry: the player's warnings. Exit: the order table warning_order_table and the volume sub_warning_volume.
 */
void SubWarningsShow(void)
{
    s32 warnings;
    s32 volume;

    volume = 0;
    warnings = player_sub.warnings;
    if (warnings & 0x300) {
        panel_warning_lamps[0].sprite.clut = sub_panel_picture.clut + 3;
        if (warnings & 0x200) {
            panel_warning_lamps[0].sprite.clut = sub_panel_picture.clut + 1;
        }
        addPrim(&warning_order_table[0], &panel_warning_lamps[0]);
        volume = 1;
    }
    if (warnings & 0x400) {
        addPrim(&warning_order_table[1], &panel_warning_lamps[1]);
        volume += 2;
    }
    if (warnings & 0x4000) {
        addPrim(&warning_order_table[2], &panel_warning_lamps[2]);
        volume += 3;
    }
    if (warnings & 0x8000) {
        addPrim(&warning_order_table[2], &panel_warning_lamps[3]);
        volume += 5;
    }
    if (volume != 0) {
        volume *= 8;
        if (volume > 127) {
            volume = 127;
        }
    } else {
        volume = 1;
    }
    sub_warning_volume = volume;
}

/*
 * @routine submar 800A6778 UpdateSubHud
 * WHAT IT DOES: Brings the panel up to the state of the player's submarine.
 * HOW: In this order: the depth gauge with its number, the speed gauge with its number, the strip of the compass,
 *      the pitch, the bar of the hull, the turning letter, the ring of the sonar, three small pictures that run by
 *      themselves, the four tubes and the time left. A tube that loads grows brighter.
 * Entry: the player, the clock. Exit: the panel's packets.
 */
void UpdateSubHud(void)
{
    s32 value;
    s32 depth;
    s32 percent;
    s32 heading;
    s32 pitch;
    s32 needle;
    s32 back;
    s32 hull;
    s16 end;
    u16 letter;
    s32 ring;
    s32 i;
    s32 load;
    s32 colour;
    u8 row;
    s32 time;
    s32 u;

    depth = player_sub.pos.vy >> 12;
    value = depth * 11 / 100 - 115;
    panel_depth_needle.needle.y0 = value;
    value += 3;
    panel_depth_needle.digits[0].y0 = value;
    panel_depth_needle.digits[1].y0 = value;
    panel_depth_needle.digits[2].y0 = value;
    panel_depth_needle.digits[3].y0 = value;
    value = depth % 10;
    depth /= 10;
    value = value * 4 + 200;
    panel_depth_needle.digits[3].u0 = value;
    value = depth % 10;
    depth /= 10;
    value = value * 4 + 200;
    panel_depth_needle.digits[2].u0 = value;
    value = depth % 10;
    depth /= 10;
    value = value * 4 + 200;
    panel_depth_needle.digits[1].u0 = value;
    value = depth % 10;
    value = value * 4 + 200;
    panel_depth_needle.digits[0].u0 = value;

    value = player_sub.speed * 64 / (sub_stage.player.speed * 2);
    percent = player_sub.speed * 200 / (sub_stage.player.speed * 2);
    value = -51 - value;
    panel_speed_needle.needle.y0 = value;
    value += 3;
    panel_speed_needle.digits[0].y0 = value;
    panel_speed_needle.digits[1].y0 = value;
    panel_speed_needle.digits[2].y0 = value;
    panel_speed_needle.digits[3].y0 = value;
    if (percent > 0) {
        panel_speed_needle.digits[0].u0 = 240;
    } else if (percent < 0) {
        panel_speed_needle.digits[0].u0 = 244;
        percent = -percent;
    } else {
        panel_speed_needle.digits[0].u0 = 248;
    }
    value = percent % 10;
    percent /= 10;
    value = value * 4 + 200;
    panel_speed_needle.digits[3].u0 = value;
    value = percent % 10;
    percent /= 10;
    value = value * 4 + 200;
    panel_speed_needle.digits[2].u0 = value;
    value = percent % 10;
    value = value * 4 + 200;
    panel_speed_needle.digits[1].u0 = value;

    heading = player_sub.rot.vy - 0x400;
    heading = (heading + 0x1000) & 0xFFF;
    heading /= 16;
    heading = (heading + 203) & 0xFF;
    value = 256 - heading;
    if (value >= 125) {
        panel_compass[0].u0 = heading;
        panel_compass[0].w = 125;
        setaddr(&panel_compass[0], &panel_compass[2]);
    } else {
        panel_compass[0].u0 = heading;
        panel_compass[0].w = value;
        panel_compass[1].x0 = value - 62;
        panel_compass[1].w = 125 - value;
        panel_compass[1].u0 = 0;
        setaddr(&panel_compass[0], &panel_compass[1]);
    }

    pitch = player_sub.rot.vx;
    needle = 0x66808080;
    if (pitch == 0) {
        needle = 0x66C0C0A0;
    }
    back = 0x66808080;
    if (pitch == 0) {
        back = 0x64606060;
    }
    pitch /= 16;
    WORD_OF(panel_pitch_gauge[0].r0) = back;
    WORD_OF(panel_pitch_gauge[3].r0) = needle;
    panel_pitch_gauge[3].y0 = -48 - pitch;

    hull = player_sub.hull;
    if (hull < 0) {
        hull = 0;
    }
    value = hull * 127 / 0x4000;
    if (value == 0 && hull > 0) {
        value = 1;
    }
    end = value - 63;
    panel_hull_bar.bar.x1 = end;
    panel_hull_bar.bar.x3 = end;
    value = hull * 255 / 0x4000;
    value = (value << 8) | (255 - value);
    WORD_OF(panel_hull_bar.bar.r1) = value;
    WORD_OF(panel_hull_bar.bar.r3) = value;

    value = panel_strip_step[0] + 1;
    letter = panel_strip_picture[0];
    if (value > 39) {
        value = 0;
        letter++;
        if (letter > 5) {
            letter = 0;
        }
    }
    panel_strip_picture[0] = letter;
    panel_strip_step[0] = value;
    {
        s16 left, right;
        u8 start, startU, endU;
        u8 top, bottom;

        left = value + 82;
        right = value + 90;
        panel_right_window.picture.x0 = left;
        panel_right_window.picture.x2 = left;
        panel_right_window.picture.x1 = right;
        panel_right_window.picture.x3 = right;
        letter = panel_strip_places[letter];
        start = letter;
        startU = start + value;
        endU = start + (value + 8);
        top = letter >> 8;
        bottom = top + 26;
        panel_right_window.picture.u0 = startU;
        panel_right_window.picture.u2 = startU;
        panel_right_window.picture.u1 = endU;
        panel_right_window.picture.u3 = endU;
        panel_right_window.picture.v0 = top;
        panel_right_window.picture.v1 = top;
        panel_right_window.picture.v2 = bottom;
        panel_right_window.picture.v3 = bottom;
    }

    ring = panel_sonar_step[0] + 1;
    if (ring > 123) {
        ring = 86;
    }
    panel_sonar_step[0] = ring;
    value = ring;
    if (value >= 41) {
        value -= 41;
        if (value >= 41) {
            value -= 41;
            if (value >= 41) {
                value -= 41;
            }
        }
    }
    {
        s16 left, right;
        u8 startU, endU;

        left = value - 126;
        right = value - 122;
        startU = ring + 112;
        endU = ring + 116;
        panel_left_window.picture.x0 = left;
        panel_left_window.picture.x2 = left;
        panel_left_window.picture.x1 = right;
        panel_left_window.picture.x3 = right;
        panel_left_window.picture.u0 = startU;
        panel_left_window.picture.u2 = startU;
        panel_left_window.picture.u1 = endU;
        panel_left_window.picture.u3 = endU;
    }

    value = panel_run_one[0] + 1;
    if (value > 31) {
        value = 0;
    }
    panel_run_one[0] = value;
    value /= 8;
    value = value * 16 + 80;
    panel_picture_one[1].u0 = value;
    value = panel_run_two[0] + 1;
    if (value > 31) {
        value = 0;
    }
    panel_run_two[0] = value;
    value /= 8;
    value *= 24;
    panel_picture_two[1].v0 = value;
    value = panel_run_three[0] + 1;
    if (value > 15) {
        value = 0;
    }
    panel_run_three[0] = value;
    value /= 4;
    value = value * 24 + 129;
    panel_picture_three[1].v0 = value;

    for (i = 0; i < 4; i++) {
        load = player_sub.tubes[i];
        value = load & 0xFFFF;
        row = 32;
        colour = 0x66000000;
        if (load & 0x10000) {
            value = value * 255 / tube_load_time[0];
            row = 24;
            value = (255 - value) & 0xFF;
            colour = value | (value << 8) | (value << 16) | 0x66000000;
        } else if (load & 0x20000) {
            colour = 0x66FFFFFF;
            row = 16;
        }
        WORD_OF(panel_tubes[i + 4].r0) = colour;
        panel_tubes[i + 4].v0 = row;
    }

    time = sub_clock.left;
    if (time < 0) {
        time = 0;
    }
    time /= 60;
    value = time / 600;
    u = value * 8 + 120;
    panel_time_left[2].u0 = u;
    time -= value * 600;
    value = time / 60;
    u = value * 8 + 120;
    panel_time_left[3].u0 = u;
    time -= value * 60;
    value = time / 10;
    u = value * 8 + 120;
    panel_time_left[4].u0 = u;
    time -= value * 10;
    u = time * 8 + 120;
    panel_time_left[5].u0 = u;
}
