/* The submarine game's display and its buttons. */
#include "ff7.h"
#include "gte.h"
#include "submar.h"
#include "submar_gte.h"

/*
 * @routine submar 800A1814 SubDisplayInit
 * WHAT IT DOES: Sets the two picture buffers up, and the geometry processor.
 * HOW: The upper buffer's centre is at 160, 390 of the video memory and the lower one's at 160, 150. All matrices
 *      start without a turn, and all colours at 0.
 * Entry: nothing. Exit: the records of both buffers, and sub_up_direction, the direction up.
 */
void SubDisplayInit(void)
{
    RECT area;

    area.x = 0;
    area.y = 0;
    area.w = 320;
    area.h = 480;
    ClearImage(&area, 0, 0, 0);
    SetDefDispEnv(&sub_display_envs[0], 0, 0, 320, 240);
    SetDefDrawEnv(&sub_draw_envs[0], 0, 240, 320, 240);
    SetDefDispEnv(&sub_display_envs[1], 0, 240, 320, 240);
    SetDefDrawEnv(&sub_draw_envs[1], 0, 0, 320, 240);
    sub_draw_envs[1].ofs[0] = sub_draw_envs[0].ofs[0] = 160;
    sub_draw_envs[0].ofs[1] = 390;
    sub_draw_envs[1].ofs[1] = 150;
    sub_draw_envs[1].tpage = sub_draw_envs[0].tpage = getTPage(0, 1, 512, 0);
    sub_draw_envs[1].tw.w = sub_draw_envs[0].tw.w = 255;
    sub_draw_envs[1].tw.h = sub_draw_envs[0].tw.h = 255;
    sub_draw_envs[1].tw.x = sub_draw_envs[0].tw.x = 0;
    sub_draw_envs[1].tw.y = sub_draw_envs[0].tw.y = 0;
    sub_draw_envs[1].dtd = sub_draw_envs[0].dtd = 0;
    sub_draw_envs[1].isbg = sub_draw_envs[0].isbg = 1;
    sub_draw_envs[1].r0 = sub_draw_envs[0].r0 = 0;
    sub_draw_envs[1].g0 = sub_draw_envs[0].g0 = 0;
    sub_draw_envs[1].b0 = sub_draw_envs[0].b0 = 0;
    srand(rand());
    sub_up_direction.vx = sub_up_axis.vx;
    sub_up_direction.vy = sub_up_axis.vy;
    sub_up_direction.vz = sub_up_axis.vz;
    gte_SetRotMatrix(&sub_identity_matrix);
    gte_SetTransMatrix(&sub_identity_matrix);
    gte_SetLightMatrix(&sub_identity_matrix);
    gte_ldbkdir(0, 0, 0);
    gte_SetColorMatrix(&sub_identity_matrix);
    gte_ldfcdir(0, 0, 0);
}

/*
 * @routine submar 800A1AD8 SubPadsRead
 * WHAT IT DOES: Reads both pads and finds which buttons were pressed.
 * HOW: Five groups of the first pad's buttons repeat while they are held: ten frames after the press, then every
 *      second frame. The second pad has no repeat.
 * Entry: the state of the frame before. Exit: held, pressed and pressed with repeat, sub_buttons to sub_buttons_two_repeated.
 */
void SubPadsRead(void)
{
    u32 pads;
    u16 now;
    u32 last;
    u32 pressed;
    u32 i;

    pads = PadReadBoth();
    now = pads;
    last = sub_buttons_before;
    sub_buttons[0] = now;
    sub_buttons_two[0] = pads >> 16;
    sub_buttons[1] = now;
    pressed = pads & ~last;
    last &= pads;
    sub_buttons_pressed[0] = pressed;
    for (i = 0; i < 5; i++) {
        if (sub_repeat_buttons[i] & pressed) {
            sub_repeat_timers[i] = 10;
        }
        if (sub_repeat_buttons[i] & last) {
            if (sub_repeat_timers[i] == 0) {
                pressed |= sub_repeat_buttons[i];
                sub_repeat_timers[i] = 1;
            } else {
                sub_repeat_timers[i]--;
            }
        }
    }
    sub_buttons_repeated = pressed;
    now = sub_buttons_two[0];
    last = sub_buttons_two_before;
    sub_buttons_two_repeated = 0;
    sub_buttons_two[1] = now;
    pressed = now & ~last;
    sub_buttons_two_pressed = pressed;
}
