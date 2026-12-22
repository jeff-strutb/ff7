#include "game.h"

/* @draft 0x004192D0 ff7 func_004192D0 */
void func_004192D0(void)
{
    D_009997D4 = 0;
    D_009997D0 = 0;
}

/* @draft 0x004192E9 ff7 func_004192E9 */
u8 *func_004192E9(int arg0)
{
    u8 *local_4i;

    local_4i = (u8 *)(D_009997D0 + (int)D_00992A78);
    D_00999678[D_009997D4] = D_009997D0;
    D_009997D4++;
    D_009997D0 += arg0;
    return local_4i;
}

/* @draft 0x00419332 ff7 func_00419332 */
int func_00419332(int arg0, int arg1)
{
    u8 local_8a;
    int local_4i;

    local_8a = 255;
    local_4i = -1;
    switch (arg0) {
    case 0:
    case 1:
    case 2:
        local_8a = D_00DAAC7C[D_007AD368[arg0] + arg1].f0C;
        break;
    case 4:
        if (arg1 < 128) {
            local_8a = D_00DAE752[arg1].f06;
        }
    }
    if (local_8a != 255) {
        local_4i = local_8a;
    }
    return local_4i;
}

/* @draft 0x004193B2 ff7 func_004193B2 */
S_006EBCC3_10 *func_004193B2(int arg0)
{
    return func_004193C7(16, arg0, 0);
}

/* @draft 0x004193C7 ff7 func_004193C7 */
S_006EBCC3_10 *func_004193C7(int arg0, int arg1, int arg2)
{
    u16 *local_8a;
    u16 *local_4i;

    local_4i = (u16 *)(D_00999678[arg0 + arg2] + (int)D_00992A78);
    local_8a = local_4i;
    return (S_006EBCC3_10 *)((int)local_4i + local_8a[arg1]);
}

/* @draft 0x00419401 ff7 func_00419401 */
S_006EBCC3_10 *func_00419401(int arg0)
{
    S_006EBCC3_10 *local_4i;

    local_4i = func_004193B2(arg0);
    return func_00419428(local_4i, local_4i);
}

/* @draft 0x00419428 ff7 func_00419428 */
S_006EBCC3_10 *func_00419428(S_006EBCC3_10 *arg0, S_006EBCC3_10 *arg1)
{
    int local_18;
    int local_14g;
    int local_10e;
    u8 local_Cg;
    int local_8g;
    u32 local_4i;

    local_4i = 0;
    local_8g = 0;
    while (local_4i < 256) {
        local_Cg = *(u8 *)((char *)arg0 + local_8g);
        local_8g++;
        if (local_Cg == 249) {
            local_Cg = *(u8 *)((char *)arg0 + local_8g);
            local_8g++;
            local_18 = local_8g - ((local_Cg & 0x3f) + 3);
            local_10e = (local_Cg >> 6) * 2 + 4;
            for (local_14g = 0; local_14g < local_10e; local_14g++) {
                local_Cg = *(u8 *)((char *)arg1 + local_18);
                D_009996A0[local_4i] = local_Cg;
                local_4i++;
                local_18++;
            }
        } else if (local_Cg >= 234 && local_Cg < 242) {
            D_009996A0[local_4i] = local_Cg;
            local_4i++;
            D_009996A0[local_4i] = *(u8 *)((char *)arg0 + local_8g);
            local_4i++;
            local_8g++;
            D_009996A0[local_4i] = *(u8 *)((char *)arg0 + local_8g);
            local_4i++;
            local_8g++;
        } else {
            D_009996A0[local_4i] = local_Cg;
            local_4i++;
        }
        if (local_Cg == 255) {
            break;
        }
    }
    return (S_006EBCC3_10 *)&D_009996A0[0];
}

/* @draft 0x004195AC ff7 func_004195AC */
S_006EBCC3_10 *func_004195AC(u32 arg0, int arg1, int arg2)
{
    s16 local_120o[2];
    S_006EBCC3_10 *local_11Cp;
    int local_118j;
    S_006EBCC3_10 *local_114i;
    S_006EBCC3_10 *local_110f;
    S_006EBCC3_10 *local_10Cg;
    u32 local_108b;
    S_006EBCC3_10 *local_104p;
    int local_100a[64];

    local_104p = (S_006EBCC3_10 *)D_007B6AE8;
    if (arg0 == 4) {
        for (local_108b = 0; local_108b < 5; local_108b++) {
            if (arg1 < D_007AD37A[local_108b]) {
                arg0 = D_007AD388[local_108b];
                arg1 -= D_007AD378[local_108b];
                break;
            }
        }
    }
    if (arg0 == 3 && arg1 == 127) {
        arg1 = 255;
    }
    if (arg1 != 255) {
        if (arg0 < 4 && arg1 + D_007AD390[arg0] < 224) {
            arg1 += D_007AD390[arg0];
        }
        if (D_007AD398[arg0] != 255) {
            local_104p = func_004193C7(D_007AD398[arg0] + arg2, arg1, 0);
            if (!arg2) {
                local_104p = func_00419428(local_104p, local_104p);
            }
        } else {
            switch (arg0) {
            case 6:
                if (arg1 < 16) {
                    local_104p = func_004193C7(17, arg1, 0);
                } else {
                    local_104p = func_004193C7(9, arg1, 0);
                }
                break;
            case 7:
                if (arg1 < 6) {
                    local_110f = (S_006EBCC3_10 *)D_009997A0;
                    local_114i = (S_006EBCC3_10 *)(D_00999E44[arg1].f00 * 184 + (int)D_0099A54C);
                    local_118j = arg1 + 4;
                    local_110f = func_004199B8(local_110f, local_114i, 32);
                    if (D_0099A1C0[local_118j].f0F != 255) {
                        local_110f->f00 = D_0099C720 + D_0099A1C0[local_118j].f0F;
                        (*(int *)&local_110f)++;
                    }
                    if (D_0099C78C[local_118j].f04 & 0x40) {
                        local_114i = func_00419401(113);
                        local_110f = func_004199B8(local_110f, local_114i, -1);
                    }
                    if (D_0099A1C0[local_118j].f29 & 0x40) {
                        local_120o[0] = D_0099A1C0[local_118j].f3C;
                        local_120o[1] = D_0099C78C[local_118j].f30;
                        local_114i = func_00419401(127);
                        local_110f = func_004199B8(local_110f, local_114i, -1);
                        local_11Cp = func_00419401(114);
                        func_0041D000(local_110f, local_11Cp, (u16 *)(int)local_120o);
                        func_004199FF((S_006EBCC3_10 *)(int)local_100a, local_110f);
                        local_110f = func_004199B8(local_110f, (S_006EBCC3_10 *)(int)local_100a, -1);
                    }
                    local_110f->f00 = 255;
                    local_104p = (S_006EBCC3_10 *)D_009997A0;
                }
                break;
            case 8:
                if (arg1 >= 256) {
                    local_10Cg = FUN_0041d255(arg1 - 256);
                } else {
                    local_10Cg = func_004193B2(arg1);
                }
                local_104p = func_004199FF((S_006EBCC3_10 *)(int)local_100a, local_10Cg);
                local_104p = func_00419428(local_104p, local_10Cg);
                break;
            case 9:
                local_104p = (S_006EBCC3_10 *)(arg1 * 32 + (int)D_0099AB34);
            }
        }
    }
    return local_104p;
}

/* @draft 0x004199B8 ff7 func_004199B8 */
S_006EBCC3_10 *func_004199B8(S_006EBCC3_10 *arg0, S_006EBCC3_10 *arg1, int arg2)
{
    while (arg1->f00 != 255) {
        arg0->f00 = arg1->f00;
        (*(int *)&arg0)++;
        (*(int *)&arg1)++;
        if (!arg2--) {
            break;
        }
    }
    return arg0;
}

/* @draft 0x004199FF ff7 func_004199FF */
S_006EBCC3_10 *func_004199FF(S_006EBCC3_10 *arg0, S_006EBCC3_10 *arg1)
{
    S_006EBCC3_10 *local_5Cm;
    int local_58h;
    int local_54f[16];
    u16 local_14e;
    u8 local_10c;
    int local_Ch;
    S_006EBCC3_10 *local_8g;
    S_006EBCC3_10 *local_4i;

    local_Ch = 0;
    local_10c = 0;
    local_8g = arg0;
    while (local_10c != 255) {
        local_10c = *(u8 *)((char *)arg1 + local_Ch);
        local_Ch++;
        if (local_10c >= 234 && local_10c < 242) {
            local_14e = *(u8 *)((char *)arg1 + local_Ch) * 256;
            local_Ch++;
            local_14e |= *(u8 *)((char *)arg1 + local_Ch);
            local_Ch++;
            switch ((u32)(local_10c - 234)) {
            case 0:
                local_8g = func_00419D4C(local_14e, local_8g);
                break;
            case 1:
                local_4i = func_004195AC(4, local_14e, 8);
                local_8g = func_004199B8(local_8g, local_4i, -1);
                break;
            case 2:
                if (1) {
                    local_58h = 0;
                    while ((u32)local_58h < 16) {
                        local_54f[local_58h] = local_14e % 10;
                        local_58h++;
                        local_14e = local_14e / 10;
                        if (!local_14e) {
                            break;
                        }
                    }
                    for (; local_58h > 0; local_58h--) {
                        local_8g->f00 = *(int *)((char *)&local_58h + local_58h * 4) + D_0099E234;
                        (*(int *)&local_8g)++;
                    }
                }
                break;
            case 3:
                if (local_14e < 3) {
                    local_8g = func_00419D4C(D_00999EA4[local_14e].f00, local_8g);
                } else if (local_14e >= 4) {
                    local_5Cm = (S_006EBCC3_10 *)(D_00999E44[local_14e - 4].f00 * 184 + (int)D_0099A54C);
                    local_8g = func_004199B8(local_8g, local_5Cm, 32);
                }
                break;
            case 4:
                local_8g = func_00419D26(9, local_14e, local_8g);
                break;
            case 5:
                if (local_14e < 26) {
                    local_8g->f00 = D_0099C720 + local_14e;
                    (*(int *)&local_8g)++;
                }
                break;
            case 6:
                local_8g = func_00419D26(16, local_14e, local_8g);
                break;
            case 7:
                local_8g = func_00419D26(local_14e >> 8, local_14e & 0xff, local_8g);
            }
        } else {
            local_8g->f00 = local_10c;
            (*(int *)&local_8g)++;
            if (local_10c == 249) {
                local_8g->f00 = *(u8 *)((char *)arg1 + local_Ch);
                (*(int *)&local_8g)++;
                local_Ch++;
            }
        }
    }
    return arg0;
}

/* @draft 0x00419D26 ff7 func_00419D26 */
S_006EBCC3_10 *func_00419D26(int arg0, int arg1, S_006EBCC3_10 *arg2)
{
    return func_004199B8(arg2, func_004193C7(arg0, arg1, 0), -1);
}

/* @draft 0x00419D4C ff7 func_00419D4C */
S_006EBCC3_10 *func_00419D4C(int arg0, S_006EBCC3_10 *arg1)
{
    S_006EBCC3_10 *local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 9; local_4i++) {
        if (D_00DB1374[local_4i].f00 == arg0) {
            local_8a = (S_006EBCC3_10 *)(local_4i * 132 + (int)&D_00DB1374[0].f10);
            arg1 = func_004199B8(arg1, local_8a, 12);
            break;
        }
    }
    return arg1;
}
