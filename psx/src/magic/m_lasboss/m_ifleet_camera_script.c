/* The same code as magic/m_ifleet/camera_script.c, with the addresses of m_lasboss (tools/clone.py). */
#include "ff7.h"
extern s32 rsin(s32 angle);
extern s32 EaseLasboss1CameraMove(s32 part, s32 softness);

/*
 * @routine m_lasboss 801B009C EaseLasboss1CameraMove
 * WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
 * HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
 * Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
 */
s32 EaseLasboss1CameraMove(s32 part, s32 amount)
{
    s32 even;
    s32 n;
    s32 i;

    even = part;
    if (amount > 0) {
        n = amount >> 8;
        for (i = 0; i < n; i++) {
            part = rsin(part / 4);
        }
    } else {
        amount = -amount;
        n = amount >> 8;
        part = 0x1000 - part;
        for (i = 0; i < n; i++) {
            part = rsin(part / 4);
        }
        part = 0x1000 - part;
    }
    n = (amount & 0xFF) + 1;
    part = part * n + even * (256 - n) >> 8;
    return part;
}
