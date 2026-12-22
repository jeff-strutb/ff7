#include "game.h"

/* @draft 0x00436BA0 ff7 func_00436BA0 */
void func_00436BA0(void)
{
    D_009A0154 = D_009A014C;
    D_009A0158 = D_009A0150;
}

/* @draft 0x00436BBB ff7 func_00436BBB */
void func_00436BBB(void)
{
    D_009A014C = D_009A0154;
    D_009A0150 = D_009A0158;
}

/* @draft 0x00436BD6 ff7 func_00436BD6 */
S_005C7D5A_m4 *func_00436BD6(void)
{
    S_005C7D5A_m4 *local_4i;

    local_4i = (S_005C7D5A_m4 *)(D_009A014C * 12 + (int)&D_0099C420[0].f00);
    local_4i->f03 = 0;
    local_4i->f02 = 0;
    local_4i->f0A = D_009A0150;
    if (D_009A014C < 64) {
        D_009A014C++;
    }
    return local_4i;
}

/* @draft 0x00436C25 ff7 func_00436C25 */
S_005C7D5A_m8 *func_00436C25(void)
{
    S_005C7D5A_m8 *local_4i;

    local_4i = (S_005C7D5A_m8 *)(D_009A0150 * 12 + (int)&D_0099E248[0].f00);
    local_4i->f03 = 255;
    if (D_009A0150 < 128) {
        D_009A0150++;
    }
    return local_4i;
}

/* @draft 0x00436C62 ff7 func_00436C62 */
void func_00436C62(void)
{
    int local_30g;
    int local_2Cc;
    int local_28m[10];

    for (local_2Cc = 0; local_2Cc < 10; local_2Cc++) {
        local_28m[local_2Cc] = -1;
    }
    for (local_2Cc = 0; local_2Cc < D_009A0150; local_2Cc++) {
        local_30g = D_0099E248[local_2Cc].f00;
        if (local_30g != -1 && D_0099E248[local_2Cc].f04 & 4) {
            if (local_28m[local_30g] != -1) {
                D_0099E248[local_28m[local_30g]].f04 &= 0xfffb;
            }
            local_28m[local_30g] = local_2Cc;
        }
    }
}

/* @draft 0x00436D17 ff7 func_00436D17 */
S_005DA4D2_m4 *func_00436D17(S_005C7D5A_m8 *arg0)
{
    S_005DA4D2_m4 *local_4i;

    local_4i = (S_005DA4D2_m4 *)(D_009A0148 * 14 + (int)&D_0099D0B8[0].f00);
    arg0->f03 = D_009A0148;
    local_4i->f00 = arg0->f00;
    local_4i->f06 = 0xffff;
    local_4i->f08 = 0xffff;
    D_009A0148 = D_009A0148 + 1 & 0x7f;
    return local_4i;
}

/* @draft 0x00436D6F ff7 func_00436D6F */
void func_00436D6F(void)
{
    S_005C7D5A_m8 *local_4i;

    local_4i = func_00436C25();
    local_4i->f00 = 255;
}

/* @draft 0x00436D85 ff7 func_00436D85 */
void func_00436D85(int arg0, u8 arg1, int arg2, int arg3)
{
    S_005C7D5A_m4 *local_4i;

    local_4i = func_00436BD6();
    local_4i->f00 = arg0;
    local_4i->f01 = arg1;
    local_4i->f05 = arg2;
    local_4i->f06 = arg3;
    local_4i->f08 = 0xffff;
    local_4i->f0A = 0xffff;
}

/* @draft 0x00436DCC ff7 func_00436DCC */
void func_00436DCC(int arg0, u8 arg1)
{
    S_00436DCC_m4 *local_4i;

    if (D_009A014C) {
        local_4i = (S_00436DCC_m4 *)((D_009A014C - 1) * 12 + (int)&D_0099C420[0].f00);
        local_4i->f03 = arg0;
        local_4i->f02 = arg1;
    }
}

/* @draft 0x00436E02 ff7 func_00436E02 */
void func_00436E02(void)
{
    if (D_009A014C) {
        D_0099C420[D_009A014C - 1].f08 = 0xffff;
    }
}

/* @draft 0x00436E24 ff7 func_00436E24 */
void func_00436E24(void)
{
    D_009A014C = 0;
    D_009A0150 = 0;
    D_0099C420[0].f00 = 255;
}

/* @draft 0x00436E44 ff7 func_00436E44 */
void func_00436E44(void)
{
    if (D_009A014C) {
        D_009A014C--;
    }
}

/* @draft 0x00436E5F ff7 func_00436E5F */
void func_00436E5F(int arg0)
{
    int local_4i;

    if (D_0099C3B2 > 0) {
        if (arg0) {
            if (D_0099C3C2 == 6) {
                local_4i = 1;
                if (D_0099B1A2 != D_0099B1A9) {
                    local_4i = 3;
                }
                func_004350A9(0, 0, 7, local_4i);
            }
        } else {
            if (func_00431FE7(-1)) {
                func_004350A9(0, 0, 7, 0);
            }
        }
    }
}

/* @draft 0x00436EDA ff7 func_00436EDA */
void func_00436EDA(void)
{
    int local_Cb;
    S_005C7D5A_m4 *local_8;
    int local_4i;

    switch (D_009A015C) {
    case 0:
        func_00436E5F(D_009A014C);
        if (D_009A014C) {
            local_8 = func_00436BD6();
            local_8->f00 = 255;
        }
        for (local_4i = 0; local_4i < 64; local_4i++) {
            local_Cb = D_0099C420[local_4i].f00;
            if (local_Cb != -1) {
                if (local_Cb >= 4 && local_Cb < 10) {
                    D_00999EA4[local_Cb].f01 = D_0099C78C[local_Cb].f10;
                }
            } else {
                break;
            }
        }
        D_009A015C = 1;
    case 1:
        func_0042CB69();
        if (D_0099A1B0) {
            D_0099A1B0 = 0;
            func_00436E24();
            for (local_4i = 4; local_4i < 10; local_4i++) {
                D_00999EA4[local_4i].f01 = D_0099C78C[local_4i].f10;
            }
            D_009A015C = 0;
            D_0099E218 = 1;
        }
        break;
    default:
        D_009A015C = 0;
        D_0099E218 = 1;
    }
}

/* @draft 0x00437002 ff7 func_00437002 */
void func_00437002(void)
{
    switch (D_009A0160) {
    case 0:
        if (D_009A014C) {
            D_009A0160 = 1;
            D_0099A1AC = 1;
        } else {
            D_009A0160 = 0;
            D_0099D0A8 = 1;
            D_0099A1AC = 0;
            break;
        }
    case 1:
        func_00436EDA();
        if (D_0099E218) {
            D_0099E218 = 0;
            D_0099D0A8 = 1;
            D_009A0160 = 0;
        }
        break;
    default:
        D_0099D0A8 = 1;
        D_009A0160 = 0;
    }
}

/* @draft 0x004370A1 ff7 func_004370A1 */
void func_004370A1(int arg0)
{
    int local_8a;
    S_004370A1_m4 *local_4i;

    for (local_8a = 0; local_8a < 128; local_8a++) {
        local_4i = (S_004370A1_m4 *)(local_8a * 12 + (int)&D_0099E248[0].f00);
        if (local_4i->f00 == arg0) {
            *(u16 *)((char *)local_4i + 4) &= 0xfffb;
        }
    }
}

/* @draft 0x004370F5 ff7 func_004370F5 */
void func_004370F5(int arg0, int arg1, int arg2, int arg3)
{
    int local_8a;
    S_004370F5_m4 *local_4i;

    for (local_8a = 0; local_8a < 128; local_8a++) {
        local_4i = (S_004370F5_m4 *)(local_8a * 12 + (int)&D_0099E248[0].f00);
        if (local_4i->f00 == arg0 && local_4i->f02 == arg1) {
            if (arg3 == 1) {
                if (local_4i->f04 & 4) {
                    local_4i->f02 = arg2;
                }
            } else {
                local_4i->f02 = arg2;
            }
        }
    }
}

/* @draft 0x0043716C ff7 func_0043716C */
void func_0043716C(s16 arg0, s16 arg1)
{
    int local_4i;

    if (arg1 >= 0) {
        local_4i = D_0099D0B8[arg1].f00;
        if (local_4i >= 0 && local_4i < 3) {
            if (D_0099D0B8[arg1].f06 <= D_0099C78C[local_4i].f30) {
                D_0099A1C0[local_4i].f3C = D_0099D0B8[arg1].f06;
            }
            if (D_0099D0B8[arg1].f08 <= D_0099C78C[local_4i].f2A) {
                D_0099A1C0[local_4i].f3E = D_0099D0B8[arg1].f08;
            }
        }
    }
}
