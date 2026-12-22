#include "game.h"

/* @draft 0x005C7BC0 ff7 func_005C7BC0 */
int func_005C7BC0(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    local_8a = D_0099C78C[arg0].f00;
    if (arg0 < 4) {
        local_4i++;
    }
    if (local_8a & 0x40) {
        local_4i++;
    }
    if (local_8a & 0x400000) {
        local_4i++;
    }
    return local_4i & 1;
}

/* @draft 0x005C7C1E ff7 func_005C7C1E */
u16 func_005C7C1E(S_005C7C1E_m4 *arg0, int arg1, int arg2, int arg3)
{
    int local_10i;
    int local_Cd;
    s16 local_8e;
    S_005C7C1E_m4 *local_4i;

    local_8e = 0xffff;
    local_4i = arg0;
    for (local_Cd = 0; local_Cd < 4; local_Cd++) {
        if ((*(u8 *)((char *)local_4i + local_Cd + 136) & ~0x3f) == arg1) {
            local_10i = *(u8 *)((char *)local_4i + local_Cd + 136) & 0x3f;
            if (arg2) {
                local_10i = 256;
            } else {
                local_10i = local_10i * arg3 / 256;
            }
            if ((func_005C8B11() & 0x3f) <= local_10i) {
                local_8e = *(s16 *)((char *)local_4i + local_Cd * 2 + 140);
                break;
            }
        }
    }
    return local_8e;
}

/* @draft 0x005C7CC9 ff7 func_005C7CC9 */
void func_005C7CC9(int arg0, int arg1, int arg2, u16 *arg3)
{
    int local_4i;

    local_4i = func_0041D17A(func_00419401(arg1), arg3);
    func_00436D85(arg0, 2, arg2, local_4i + 256);
}

/* @draft 0x005C7D09 ff7 func_005C7D09 */
void func_005C7D09(int arg0)
{
    func_00436D85(10, 2, 1, arg0);
}

/* @draft 0x005C7D20 ff7 func_005C7D20 */
void func_005C7D20(int arg0)
{
    func_00436D85(arg0, 5, 0, 0);
}

/* WHAT IT DOES: Says whether a battle unit is down to a quarter of its maximum HP.
 * HOW: Compares the current value with the maximum shifted right by two.
 * Entry: index of the unit. Exit: 1 or 0. */
/* @implements 0x005C7D37 ff7 func_005C7D37 */
int func_005C7D37(int arg0)
{
    return D_0099C78C[arg0].f2C <= D_0099C78C[arg0].f30 >> 2;
}

/* @draft 0x005C7D5A ff7 func_005C7D5A */
void func_005C7D5A(int arg0, int arg1, int arg2, int arg3, int arg4, s16 arg5, int arg6)
{
    S_005C7D5A_m8 *local_8a;
    S_005C7D5A_m4 *local_4i;

    local_4i = func_00436BD6();
    local_8a = func_00436C25();
    local_4i->f00 = arg0;
    local_4i->f01 = 1;
    local_4i->f05 = arg1;
    local_4i->f03 = arg2;
    local_4i->f02 = arg3;
    local_4i->f06 = arg4;
    local_4i->f04 = 0;
    local_4i->f08 = 0xffff;
    local_8a->f00 = arg0;
    local_8a->f01 = arg0;
    local_8a->f02 = 51;
    local_8a->f04 = arg5;
    local_8a->f08 = arg6;
    func_00436D6F();
}

/* @draft 0x005C7DEA ff7 func_005C7DEA */
int func_005C7DEA(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 32; local_4i++) {
        if (D_0099AAF4[local_4i] == arg0) {
            break;
        }
    }
    return local_4i;
}

/* @draft 0x005C7E23 ff7 func_005C7E23 */
int func_005C7E23(int arg0, int arg1, int arg2)
{
    int local_4i;

    local_4i = arg1 + arg1 * *(s8 *)((char *)D_0099A1C0 + arg0 * 68 + arg2 + 32) / 100;
    return local_4i;
}

/* @draft 0x005C7E55 ff7 func_005C7E55 */
void func_005C7E55(int arg0, int arg1, int arg2)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        if (arg2 & 1 << local_4i) {
            local_8a = *(s8 *)((char *)D_0099A1C0 + arg0 * 68 + local_4i + 32) + arg1;
            if (local_8a > 100) {
                local_8a = 100;
            }
            if (local_8a < -100) {
                local_8a = -100;
            }
            *(u8 *)((char *)D_0099A1C0 + arg0 * 68 + local_4i + 32) = local_8a;
        }
    }
}

/* @draft 0x005C7ED0 ff7 func_005C7ED0 */
int func_005C7ED0(void)
{
    int local_4i;

    local_4i = 0;
    switch (D_0099C3D0) {
    case 0:
    case 1:
    case 2:
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x005C7F04 ff7 func_005C7F04 */
void func_005C7F04(int arg0, int arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < 64; local_4i++) {
        if (D_0099AF3C[local_4i].f02 == arg0 && (D_0099AF3C[local_4i].f00 != 255 && D_0099AF3C[local_4i].f00 >= arg1)) {
            D_0099AF3C[local_4i].f02 = 255;
        }
    }
}
