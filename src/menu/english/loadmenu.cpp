#include "game.h"

/* @draft 0x00716240 ff7 func_00716240 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
s16 func_00716240(int arg0)
{
    int local_8a;
    int local_4i;

    memcpy((char *)&D_00DB1320, (char *)((int)D_00DC8CE8 + arg0 * 0x10f4), 0x10f4);
    for (local_4i = 0; local_4i < 12; local_4i++) {
        if (local_4i > 2 && local_4i < 6) {
            D_00910698[local_4i] = D_00DB136B[local_4i];
        } else if (local_4i > 5 && local_4i < 9) {
            D_00910698[local_4i] = D_00DB1365[local_4i];
        } else {
            D_00910698[local_4i] = D_00DB1368[local_4i];
        }
    }
    local_8a = 0;
    func_006DCDF0((S_006DCDF0_8 *)&D_00910688[0], D_00DB1368[local_8a], D_00DB1369[local_8a], D_00DB136A[local_8a]);
    local_8a = 6;
    func_006DCDF0((S_006DCDF0_8 *)&D_0091068C, D_00DB1368[local_8a], D_00DB1369[local_8a], D_00DB136A[local_8a]);
    local_8a = 3;
    func_006DCDF0((S_006DCDF0_8 *)&D_00910690, D_00DB1368[local_8a], D_00DB1369[local_8a], D_00DB136A[local_8a]);
    local_8a = 9;
    func_006DCDF0((S_006DCDF0_8 *)&D_00910694, D_00DB1368[local_8a], D_00DB1369[local_8a], D_00DB136A[local_8a]);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x007163A2 ff7 func_007163A2 */
void func_007163A2(S_007163A2_8 *arg0)
{
    if (!arg0->f30) {
        if (func_006EB5B1(0x1000)) {
            arg0->f04--;
            switch (arg0->f2C) {
            case 0:
                if (arg0->f04 < 0) {
                    arg0->f04 = 0;
                    if (arg0->f14 > 0) {
                        arg0->f14--;
                        arg0->f24 = -7;
                        arg0->f30 = 1;
                        func_0073B9CA(1);
                    }
                } else {
                    func_0073B9CA(1);
                }
                break;
            case 1:
            case 2:
                if (arg0->f04 < 0) {
                    arg0->f04 = arg0->f0C - 1;
                }
                func_0073B9CA(1);
            }
        } else {
            if (func_006EB5B1(0x4000)) {
                arg0->f04++;
                switch (arg0->f2C) {
                case 0:
                    if (arg0->f04 >= arg0->f0C) {
                        arg0->f04 = arg0->f0C - 1;
                        if (arg0->f14 < arg0->f1C - arg0->f0C) {
                            arg0->f24 = -1;
                            arg0->f30 = 2;
                            func_0073B9CA(1);
                        }
                    } else {
                        func_0073B9CA(1);
                    }
                    break;
                case 1:
                case 2:
                    if (arg0->f04 >= arg0->f0C) {
                        arg0->f04 = 0;
                    }
                    func_0073B9CA(1);
                }
            } else {
                if (func_006EB5B1(0x8000)) {
                    switch (arg0->f28) {
                    case 0:
                        arg0->f00--;
                        if (arg0->f00 < 0) {
                            arg0->f00 = 0;
                        } else {
                            func_0073B9CA(1);
                        }
                        break;
                    case 1:
                        arg0->f00--;
                        if (arg0->f00 < 0) {
                            arg0->f00 = arg0->f08 - 1;
                        }
                        func_0073B9CA(1);
                        break;
                    case 2:
                        if (!arg0->f00 && (!arg0->f04 && !arg0->f14)) {
                        } else {
                            arg0->f00--;
                            if (arg0->f00 < 0) {
                                arg0->f00 = arg0->f08 - 1;
                                arg0->f04--;
                                if (arg0->f04 < 0) {
                                    arg0->f04 = 0;
                                    if (arg0->f14 > 0) {
                                        arg0->f14--;
                                        arg0->f24 = -7;
                                        arg0->f30 = 1;
                                    }
                                }
                            }
                            func_0073B9CA(1);
                        }
                    }
                } else {
                    if (func_006EB5B1(0x2000)) {
                        switch (arg0->f28) {
                        case 0:
                            arg0->f00++;
                            if (arg0->f00 >= arg0->f08) {
                                arg0->f00 = arg0->f08 - 1;
                            } else {
                                func_0073B9CA(1);
                            }
                            break;
                        case 1:
                            arg0->f00++;
                            if (arg0->f00 >= arg0->f08) {
                                arg0->f00 = 0;
                            }
                            func_0073B9CA(1);
                            break;
                        case 2:
                            if (arg0->f00 == arg0->f08 - 1 && (arg0->f04 == arg0->f0C - 1 && arg0->f14 == arg0->f1C - arg0->f0C)) {
                            } else {
                                arg0->f00++;
                                if (arg0->f00 >= arg0->f08) {
                                    arg0->f00 = 0;
                                    if (arg0->f04 >= arg0->f08) {
                                        arg0->f00 = 0;
                                    }
                                    arg0->f04++;
                                    if (arg0->f04 >= arg0->f0C) {
                                        arg0->f04 = arg0->f0C - 1;
                                        if (arg0->f14 < arg0->f1C - arg0->f0C) {
                                            arg0->f24 = -1;
                                            arg0->f30 = 2;
                                        }
                                    }
                                }
                                func_0073B9CA(1);
                            }
                        }
                    } else {
                        if (func_006EB5B1(8)) {
                            arg0->f14 += arg0->f0C;
                            if (arg0->f14 > arg0->f1C - arg0->f0C) {
                                arg0->f14 = arg0->f1C - arg0->f0C;
                            } else {
                                func_0073B9CA(1);
                            }
                        } else {
                            if (func_006EB5B1(4)) {
                                arg0->f14 -= arg0->f0C;
                                if (arg0->f14 < 0) {
                                    arg0->f14 = 0;
                                } else {
                                    func_0073B9CA(1);
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        switch (arg0->f30) {
        case 1:
            arg0->f24++;
            if (!arg0->f24) {
                arg0->f30 = 0;
                arg0->f24 = 0;
            }
            break;
        case 2:
            arg0->f24--;
            if (arg0->f24 == -8) {
                arg0->f14++;
                arg0->f30 = 0;
                arg0->f24 = 0;
            }
        }
    }
}

/* @draft 0x00716906 ff7 func_00716906 */
int func_00716906(int arg0, int arg1)
{
    *(Block84 *)((char *)D_00DC85B8 + arg1 * 84) = *(Block84 *)((char *)D_00DC8CE8 + arg1 * 4340);
    return 0;
}

/* @draft 0x00716935 ff7 func_00716935 */
void func_00716935(int arg0, int arg1, int arg2)
{
    int local_2C;
    int local_28i;
    int local_24f;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14a[2];
    S_00716935_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = (S_00716935_mC *)(arg2 * 84 + (int)D_00DC85B8);
    local_4i = 344;
    local_8h = arg1 + 86;
    func_006EBCC3(local_4i + 8, local_8h + 13, (char *)((int)local_Ci + 40), 7, 0x3ecccccd);
    for (arg0 = 0; arg0 < 3; arg0++) {
        if (*(u8 *)((char *)local_Ci + arg0 + 5) != 255) {
            func_006DD026(arg0 * 87 + 37, arg1 + 13, 80, 96, *(u8 *)((char *)local_Ci + arg0 + 5), 0x3ecccccd);
        }
    }
    local_4i = 476;
    local_8h = arg1 + 9;
    func_006EF8F4(func_006EB662(D_009178B0) + 360, arg1 + 60, local_Ci->f04, 2, 7, 0x3ecccccd);
    func_006EBDCC(local_4i + 118, local_8h + 17, 213, 7, 0x3ecccccd);
    func_006EFDFF(local_4i + 96, local_8h + 15, func_006C03AF(local_Ci->f24), 2, 7, 0x3ecccccd);
    func_006EFDFF(local_4i + 130, local_8h + 15, func_006C03FF(local_Ci->f24), 2, 7, 0x3ecccccd);
    func_006EF8F4(local_4i + 33, local_8h + 45, local_Ci->f20, 10, 7, 0x3ecccccd);
    func_006EBCC3(352, arg1 + 56, D_009178B0, 5, 0x3ecccccd);
    func_006EBCC3(344, arg1 + 17, (char *)((int)local_Ci + 8), 7, 0x3ecccccd);
    func_006EBCC3(local_4i + 10, local_8h + 11, D_0090C098, 7, 0x3ecccccd);
    func_006EBCC3(local_4i + 10, local_8h + 41, (char *)&D_0090C0AC[0], 7, 0x3ecccccd);
    local_2C = 0;
    func_006DCDF0((S_006DCDF0_8 *)(int)&local_24f, *(u8 *)((char *)local_Ci + local_2C + 72), *(u8 *)((char *)local_Ci + local_2C + 73), *(u8 *)((char *)local_Ci + local_2C + 74));
    local_2C = 6;
    func_006DCDF0((S_006DCDF0_8 *)(int)&local_20d, *(u8 *)((char *)local_Ci + local_2C + 72), *(u8 *)((char *)local_Ci + local_2C + 73), *(u8 *)((char *)local_Ci + local_2C + 74));
    local_2C = 3;
    func_006DCDF0((S_006DCDF0_8 *)(int)&local_1Ch, *(u8 *)((char *)local_Ci + local_2C + 72), *(u8 *)((char *)local_Ci + local_2C + 73), *(u8 *)((char *)local_Ci + local_2C + 74));
    local_2C = 9;
    func_006DCDF0((S_006DCDF0_8 *)(int)&local_18c, *(u8 *)((char *)local_Ci + local_2C + 72), *(u8 *)((char *)local_Ci + local_2C + 73), *(u8 *)((char *)local_Ci + local_2C + 74));
    func_006DDE5F((int *)(int)&local_24f);
    for (local_28i = 0; local_28i < 2; local_28i++) {
        func_006DDDB8((S_006DDDB8_8 *)(int)local_14a, (S_006DDDB8_C *)(D_00DC8378 + local_28i * 8));
        func_006DDD91((S_006DDD91_8 *)(int)local_14a, 0, arg1);
        func_006DDEE0((P_00DC5CF8 *)(int)local_14a, 0.5f);
    }
    func_006DDDB8((S_006DDDB8_8 *)(int)local_14a, (S_006DDDB8_C *)(D_00DC8378 + 16));
    func_006DDD91((S_006DDD91_8 *)(int)local_14a, 0, arg1);
    func_006DDEE0((P_00DC5CF8 *)(int)local_14a, 0.51f);
}

/* @draft 0x00716CAE ff7 func_00716CAE */
void func_00716CAE(int arg0, int arg1, int arg2)
{
    int local_2C;
    int local_28i;
    int local_24f;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14a[2];
    S_00716CAE_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = (S_00716CAE_mC *)(arg2 * 84 + (int)D_00DC85B8);
    local_4i = 172;
    local_8h = arg1 + 43;
    func_006F0CEA(local_4i + 4, local_8h + 7, (char *)((int)local_Ci + 40), 7, 0x3ecccccd);
    for (arg0 = 0; arg0 < 3; arg0++) {
        if (*(u8 *)((char *)local_Ci + arg0 + 5) != 255) {
            func_006E32AC(arg0 * 44 + 19, arg1 + 7, 40, 48, *(u8 *)((char *)local_Ci + arg0 + 5), 0x3ecccccd);
        }
    }
    local_4i = 238;
    local_8h = arg1 + 5;
    func_006F3116(func_006F0718(D_009178B0) + 180, arg1 + 30, local_Ci->f04, 2, 7, 0x3ecccccd);
    func_006F0DF3(local_4i + 59, local_8h + 9, 213, 7, 0x3ecccccd);
    func_006F3646(local_4i + 48, local_8h + 8, func_006C03AF(local_Ci->f24), 2, 7, 0x3ecccccd);
    func_006F3646(local_4i + 65, local_8h + 8, func_006C03FF(local_Ci->f24), 2, 7, 0x3ecccccd);
    func_006F3116(local_4i + 17, local_8h + 23, local_Ci->f20, 10, 7, 0x3ecccccd);
    func_006F0CEA(176, arg1 + 28, D_009178B0, 5, 0x3ecccccd);
    func_006F0CEA(172, arg1 + 9, (char *)((int)local_Ci + 8), 7, 0x3ecccccd);
    func_006F0CEA(local_4i + 13, local_8h + 6, D_0090C098, 7, 0x3ecccccd);
    func_006F0CEA(local_4i + 13, local_8h + 21, (char *)&D_0090C0AC[0], 7, 0x3ecccccd);
    local_2C = 0;
    func_006DCDF0((S_006DCDF0_8 *)(int)&local_24f, *(u8 *)((char *)local_Ci + local_2C + 72), *(u8 *)((char *)local_Ci + local_2C + 73), *(u8 *)((char *)local_Ci + local_2C + 74));
    local_2C = 6;
    func_006DCDF0((S_006DCDF0_8 *)(int)&local_20d, *(u8 *)((char *)local_Ci + local_2C + 72), *(u8 *)((char *)local_Ci + local_2C + 73), *(u8 *)((char *)local_Ci + local_2C + 74));
    local_2C = 3;
    func_006DCDF0((S_006DCDF0_8 *)(int)&local_1Ch, *(u8 *)((char *)local_Ci + local_2C + 72), *(u8 *)((char *)local_Ci + local_2C + 73), *(u8 *)((char *)local_Ci + local_2C + 74));
    local_2C = 9;
    func_006DCDF0((S_006DCDF0_8 *)(int)&local_18c, *(u8 *)((char *)local_Ci + local_2C + 72), *(u8 *)((char *)local_Ci + local_2C + 73), *(u8 *)((char *)local_Ci + local_2C + 74));
    func_006DDE5F((int *)(int)&local_24f);
    for (local_28i = 0; local_28i < 2; local_28i++) {
        func_006DDDB8((S_006DDDB8_8 *)(int)local_14a, (S_006DDDB8_C *)(D_00DC8378 + local_28i * 8));
        func_006DDD91((S_006DDD91_8 *)(int)local_14a, 0, arg1);
        func_006E3FDD((P_00DC5CF8 *)(int)local_14a, 0.5f);
    }
    func_006DDDB8((S_006DDDB8_8 *)(int)local_14a, (S_006DDDB8_C *)(D_00DC8378 + 16));
    func_006DDD91((S_006DDD91_8 *)(int)local_14a, 0, arg1);
    func_006E3FDD((P_00DC5CF8 *)(int)local_14a, 0.51f);
}

/* @draft 0x00717024 ff7 func_00717024 */
void func_00717024(int arg0)
{
    D_00DC8D20 = 0;
    D_00DC8CEC = 7;
    func_006DDE5F((int *)D_009178B8);
    func_006EAEF0((S_006EAEF0_8 *)D_00DC8508, 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
    if (D_00DB28F4 != 1) {
        D_00DC8378 = (int)D_00917850;
    } else {
        D_00DC8378 = (int)D_00917868;
    }
    func_006B7D53(0);
    func_006B7EA7();
    D_00DC8CE4 = func_0071712E(0);
}

/* @draft 0x007170B0 ff7 func_007170B0 */
int func_007170B0(void)
{
    D_00DC8CE8 = 0;
    D_00DC8CE8 = func_0065FA29(0xfe4c, 1, D_009178C8, 555);
    if (D_00DC8CE8) {
        return 0;
    }
    return 1;
}

/* @draft 0x007170EF ff7 func_007170EF */
void func_007170EF(void)
{
    if (D_00DC8CE8) {
        func_0065F610((int)D_00DC8CE8, "C:\\FF7\\src\\menu\\English\\loadmenu.cpp", 566);
        D_00DC8CE8 = 0;
    }
}

/* @draft 0x0071711F ff7 func_0071711F */
int func_0071711F(int arg0)
{
    return D_00DC8CF8[arg0];
}

/* @draft 0x0071712E ff7 func_0071712E */
int func_0071712E(int arg0)
{
    int local_10Cp[64];
    int local_Cd;
    int local_8e;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    for (local_8e = 0; local_8e < 10; local_8e++) {
        D_00DC8BD0[local_8e].f00 = 0;
    }
    local_Cd = 0;
    sprintf((int)D_00DC8AD0, (int)"%ssave", (int)D_00991D48);
    if (!func_0068E7FC((s8 *)D_00DC8AD0, (u8 *)(int)local_10Cp)) {
        _mkdir((int)D_00DC8AD0);
    }
    func_0068E7FC((s8 *)(int)local_10Cp, 0);
    for (local_8e = 0; local_8e < 10; local_8e++) {
        sprintf((int)D_00DC8AD0, (int)"%ssave/save%02d.ff7", (int)D_00991D48, local_8e);
        local_4i = func_0067DB47(0, (S_00428FFC_mC *)D_00DC8AD0);
        if (local_4i) {
            func_0067D601(local_4i);
            D_00DC8BD0[local_8e].f00 = 1;
            local_Cd = 1 << local_8e;
            D_00DC8CF8[local_8e] = 0;
        } else if (arg0) {
            D_00DC8BD0[local_8e].f00 = 2;
            local_Cd = 1 << local_8e;
            D_00DC8CF8[local_8e] = 1;
        }
    }
    return local_Cd;
}

/* WHAT IT DOES: Reads one save file.
 * HOW: Builds the name save/saveNN.ff7, checks the mark 0x06277371 at the start, gets memory for the
 *      data, and reads one byte, four bytes and 0xFE4C bytes. With mode 1 a missing file is not an error:
 *      the place is marked as new.
 * Entry: mode (0 or 1), number of the file. Exit: 1 when done, 0 when there is no file, 4 when there is
 *      no memory, 8 when the mark is wrong; the data at D_00DC8CE8. */
/* @implements 0x0071727C ff7 func_0071727C */
int func_0071727C(int arg0, int arg1)
{
    int local_10i;
    int local_Cd;
    S_00428FFC_mC *local_8e;
    int local_4i;

    local_8e = 0;
    local_Cd = 0;
    sprintf((int)D_00DC8AD0, (int)"%ssave/save%02d.ff7", (int)D_00991D48, arg1);
    switch (arg0) {
    case 0:
        local_8e = func_0067DB47(0, (S_00428FFC_mC *)D_00DC8AD0);
        if (local_8e) {
            func_0067DB71(4, (int)&local_4i, (S_0067DB71_10 *)local_8e);
            if (local_4i == 0x6277371) {
                if (!func_007170B0()) {
                    func_0067DB71(1, (int)&D_00DC837C, (S_0067DB71_10 *)local_8e);
                    func_0067DB71(4, (int)&local_10i, (S_0067DB71_10 *)local_8e);
                    func_0067DB71(0xfe4c, (int)D_00DC8CE8, (S_0067DB71_10 *)local_8e);
                    D_00DC8BD0[arg1].f00 = 1;
                    local_Cd = 1;
                    D_00DB271C = local_10i & 0xffff;
                    D_00DC8CF8[arg1] = 0;
                } else {
                    local_Cd = 4;
                }
            } else {
                local_Cd = 8;
            }
            func_0067D601(local_8e);
        }
        break;
    case 1:
        local_8e = func_0067DB47(0, (S_00428FFC_mC *)D_00DC8AD0);
        if (local_8e) {
            func_0067DB71(4, (int)&local_4i, (S_0067DB71_10 *)local_8e);
            if (local_4i == 0x6277371) {
                if (!func_007170B0()) {
                    func_0067DB71(1, (int)&D_00DC837C, (S_0067DB71_10 *)local_8e);
                    func_0067DB71(4, (int)&local_10i, (S_0067DB71_10 *)local_8e);
                    func_0067DB71(0xfe4c, (int)D_00DC8CE8, (S_0067DB71_10 *)local_8e);
                    D_00DC8BD0[arg1].f00 = 1;
                    local_Cd = 1;
                    D_00DB271C = local_10i & 0xffff;
                    D_00DC8CF8[arg1] = 0;
                } else {
                    local_Cd = 4;
                }
            } else {
                local_Cd = 8;
            }
            func_0067D601(local_8e);
        } else {
            if (!func_007170B0()) {
                D_00DC8BD0[arg1].f00 = 2;
                local_Cd = 1;
                D_00DB271C = 0;
                D_00DC837C = 0;
                D_00DC8CF8[arg1] = 1;
            } else {
                local_Cd = 4;
            }
        }
    }
    return local_Cd;
}

/* @draft 0x007174BB ff7 func_007174BB */
int func_007174BB(int arg0)
{
    int local_30k;
    int local_2Ck;
    int local_28f;
    int local_24g;
    int local_20e;
    int local_1Ce;
    int local_18p;
    int local_14a;
    int local_10o;
    int local_Ck[2];
    int local_4i;

    func_006EB650(128);
    if (!D_00DC8AC8) {
        if (!func_00718D70(-15)) {
            D_00DC8AC8 = 1;
        }
    } else {
        if (D_00DC8AC8 == 2 && func_00718D70(15) == 255) {
            D_00DC8AC8 = -1;
        }
    }
    if (D_00DB28F4 != 1) {
        switch (D_00DC8CEC) {
        case 0:
            func_006E1578(D_00917888 + D_00DC8380 * 92 + (-25), D_0091788A + D_00DC8384 * 26 + 13, 0x3e4ccccd);
            func_006EBCC3(10, 13, "3ELECT", 7, 0);
            local_30k = 0;
            local_1Ce = local_30k;
            for (local_10o = 0; local_10o < 10; local_10o++) {
                func_006EBCC3(D_00917888 + local_1Ce + 20, D_0091788A + local_30k + 11, (char *)(local_10o * 12 + (int)"3AVE"), D_00DC8BD0[local_10o].f00 ? 7 : 0, 0x3e570a3d);
                local_1Ce = local_1Ce + func_006EB662((char *)(local_10o * 12 + (int)"3AVE")) + 20;
                if (local_10o == 4) {
                    local_1Ce = 0;
                    local_30k = 26;
                }
            }
            func_006DDEE0((P_00DC5CF8 *)&D_00917888, 0.211f);
            break;
        case 1:
            if (!D_00DC8BD0[D_00DC8384 * 5 + D_00DC8380].f00) {
                D_00DC8CEC = 0;
                break;
            }
            func_006F02EA(0, 51, 640, 411);
            func_006E1578(8, D_00DC83BC * 137 + 120, 0);
            local_28f = (D_00DC83E8 != 0) + 3;
            for (local_14a = 0; local_14a < local_28f; local_14a++) {
                if (D_00DB271C & 1 << local_14a + D_00DC83CC) {
                    func_006DDDF3();
                    func_00716935(0, local_14a * 137 + D_00DC83DC * 17 + 51, local_14a + D_00DC83CC);
                    func_006DDE29();
                } else {
                    func_006EBCC3(83, local_14a * 137 + D_00DC83DC * 17 + 113, D_00916F40, 6, 0x3ecccccd);
                    func_006DDDB8((S_006DDDB8_8 *)(int)local_Ck, (S_006DDDB8_C *)(D_00DC8378 + 16));
                    func_006DDD91((S_006DDD91_8 *)(int)local_Ck, 0, local_14a * 137 + D_00DC83DC * 17 + 51);
                    func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.4f);
                }
            }
            func_006C39D5();
            func_006F0502();
            func_006EB650(128);
            func_006EBCC3(10, 13, "3ELECT", 7, 0);
            func_006EBCC3(343, 13, D_00916F64, 6, 0);
            func_006EBCC3(func_006EB662(D_00916F64) + 346, 13, (char *)((D_00DC83BC + D_00DC83CC + 13) * 36 + (int)D_00916E20), 7, 0);
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 333, 0, 144, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.0f);
            break;
        case 2:
        case 3:
            if (D_00DC8CEC == 2) {
                local_20e = -0x7fbfdf60;
            } else {
                local_20e = -0x7f1f8000;
            }
            func_006EBCC3(10, 13, "#HECKING", 7, 0x3dcccccd);
            if (!D_00DC8BF0) {
                func_006ED506(203, 255, (D_00DC8BF8 + 1) * 13, 17, local_20e, 0x3dcccccd);
            }
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 187, 240, 233, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.101f);
            break;
        case 4:
            if (D_00DC8AC8 != 2) {
                local_18p = func_006EB662(D_00916EF8);
                func_006EBCC3(320 - (local_18p + 27) / 2 + 13, 253, D_00916EF8, 7, 0x3dcccccd);
                func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 320 - (local_18p + 27) / 2, 240, local_18p + 16, 51);
                func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.101f);
            }
            break;
        case 7:
            func_006E1578(D_00917880 - 51, D_00917882 + D_00DC850C * 26 + (-14), 0x3dcccccd);
            func_006EBCC3(D_00917880, D_00917882 - 14, D_009172A0, 7, 0x3dcccccd);
            func_006EBCC3(D_00917880, D_00917882 + 12, D_00916F88, D_00DC8CE4 ? 7 : 0, 0x3dcccccd);
            func_00718697();
        }
        if (D_00DC8CEC != 7) {
            func_006EBCC3(503, 13, D_00916E20, 7, 0x3dcccccd);
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 476, 0, 164, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.101f);
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 0, 0, 640, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.201f);
        }
    } else {
        switch (D_00DC8CEC) {
        case 0:
            func_006E6F3D(D_00917898 + D_00DC8380 * 43 + (-13), D_0091789A + D_00DC8384 * 13 + 7, 0x3e4ccccd);
            func_006F0CEA(10, 7, "3ELECT", 7, 0);
            local_30k = 0;
            local_1Ce = local_30k;
            for (local_10o = 0; local_10o < 10; local_10o++) {
                func_006F0CEA(D_00917898 + local_1Ce + 10, D_0091789A + local_30k + 6, (char *)(local_10o * 12 + (int)"3AVE"), D_00DC8BD0[local_10o].f00 ? 7 : 0, 0x3e570a3d);
                local_1Ce = local_1Ce + func_006F0718((char *)(local_10o * 12 + (int)"3AVE")) + 9;
                if (local_10o == 4) {
                    local_1Ce = 0;
                    local_30k = 13;
                }
            }
            func_006E3FDD((P_00DC5CF8 *)&D_00917898, 0.211f);
            break;
        case 1:
            if (!D_00DC8BD0[D_00DC8384 * 5 + D_00DC8380].f00) {
                D_00DC8CEC = 0;
                break;
            }
            func_006F3B5E(0, 26, 320, 206);
            func_006E6F3D(4, D_00DC83BC * 69 + 60, 0);
            local_28f = (D_00DC83E8 != 0) + 3;
            for (local_14a = 0; local_14a < local_28f; local_14a++) {
                if (D_00DB271C & 1 << local_14a + D_00DC83CC) {
                    func_006DDDF3();
                    func_00716CAE(0, local_14a * 69 + D_00DC83DC * 8 + 26, local_14a + D_00DC83CC);
                    func_006DDE29();
                } else {
                    func_006F0CEA(42, local_14a * 69 + D_00DC83DC * 8 + 57, D_00916F40, 6, 0x3ecccccd);
                    func_006DDDB8((S_006DDDB8_8 *)(int)local_Ck, (S_006DDDB8_C *)(D_00DC8378 + 16));
                    func_006DDD91((S_006DDD91_8 *)(int)local_Ck, 0, local_14a * 69 + D_00DC83DC * 8 + 26);
                    func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.4f);
                }
            }
            func_006C39D5();
            func_006F3CA6();
            func_006EB650(128);
            func_006F0CEA(5, 7, "3ELECT", 7, 0);
            func_006F0CEA(184, 7, D_00916F64, 6, 0);
            func_006F0CEA(func_006F0718(D_00916F64) + 186, 7, (char *)((D_00DC83BC + D_00DC83CC + 13) * 36 + (int)D_00916E20), 7, 0);
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 179, 0, 67, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.0f);
            break;
        case 2:
        case 3:
            if (D_00DC8CEC == 2) {
                local_20e = -0x7fbfdf60;
            } else {
                local_20e = -0x7f1f8000;
            }
            func_006F0CEA(5, 7, "#HECKING", 7, 0x3dcccccd);
            if (!D_00DC8BF0) {
                func_006F261D(102, 128, (D_00DC8BF8 + 1) * 7, 9, local_20e, 0x3dcccccd);
            }
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 94, 120, 117, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.101f);
            break;
        case 4:
            if (D_00DC8AC8 != 2) {
                local_18p = func_006F0718(D_00916EF8);
                func_006F0CEA(160 - (local_18p + 14) / 2 + 7, 127, D_00916EF8, 7, 0x3dcccccd);
                func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 160 - (local_18p + 14) / 2, 120, local_18p + 8, 26);
                func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.101f);
            }
            break;
        case 7:
            func_006E6F3D(D_00917890 - 26, D_00917892 + D_00DC850C * 13 + (-7), 0x3dcccccd);
            func_006F0CEA(D_00917890, D_00917892 - 7, D_009172A0, 7, 0x3dcccccd);
            func_006F0CEA(D_00917890, D_00917892 + 6, D_00916F88, D_00DC8CE4 ? 7 : 0, 0x3dcccccd);
            func_0071885B();
        }
        if (D_00DC8CEC != 7) {
            func_006F0CEA(260, 7, D_00916E20, 7, 0x3dcccccd);
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 246, 0, 74, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.101f);
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 0, 0, 320, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.201f);
        }
    }
    if (!func_006BAB30() && D_00DC8AC8 == 1) {
        switch (D_00DC8CEC) {
        case 0:
            if (func_0041AAE4(32)) {
                if (D_00DC8BD0[D_00DC8384 * 5 + D_00DC8380].f00) {
                    D_00DC8368 = 10;
                    D_00DC8BF8 = 0;
                    D_00DC85B0 = D_00DC8BF8;
                    local_4i = func_0071727C(0, D_00DC8384 * 5 + D_00DC8380);
                    if (local_4i == 1) {
                        D_00DC8CEC = 2;
                        D_00DC8BF0 = 1;
                        func_006EAEF0((S_006EAEF0_8 *)D_00DC83B8, 0, 0, 1, 3, 0, 0, 1, 15, 0, 0, 0, 0, 0, 1);
                        D_00DC83BC = D_00DC837C & 0xf;
                        D_00DC83CC = (D_00DC837C & 0xf0) >> 4;
                        local_2Ck = 1;
                    } else {
                        func_0073B9CA(3);
                        switch (local_4i) {
                        case 4:
                            func_006BAB3C("#AN", 7);
                            break;
                        case 8:
                            func_006BAB3C(")NVALID", 7);
                        }
                    }
                } else {
                    func_0073B9CA(3);
                    func_006BAB3C(".O", 7);
                }
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    D_00DC8CEC = 7;
                } else {
                    func_006EAF72((S_006EAF72_8 *)&D_00DC8380);
                }
            }
            break;
        case 1:
            local_24g = D_00DC83DC;
            func_007163A2((S_007163A2_8 *)D_00DC83B8);
            if (!D_00DC83DC && !local_24g) {
                if (func_0041AAE4(32)) {
                    if (!(D_00DB271C & 1 << D_00DC83BC + D_00DC83CC)) {
                        func_0073B9CA(3);
                        break;
                    }
                    func_0073B9CA(1);
                    D_00DC8CEC = 4;
                    D_00DC8368 = 10;
                } else {
                    if (func_0041AAE4(64)) {
                        func_0073B9CA(4);
                        func_007170EF();
                        D_00DC8CEC = 0;
                    }
                }
            }
            break;
        case 2:
            if (D_00DC8368) {
                if (D_00DC8368) {
                    D_00DC8368--;
                }
            } else if (D_00DC8BF0) {
                D_00DC8368 = 0;
                D_00DC8BF0 = D_00DC8368;
            } else {
                if (D_00DB271C & 1 << D_00DC8BF8) {
                    local_24g = func_00716906(D_00DC8384, D_00DC8BF8);
                } else {
                    local_24g = 0;
                }
                D_00DC8BF8++;
                if (local_24g) {
                    D_00DC8CEC = 0;
                    func_006BAB3C(D_00917658, 2);
                    func_0073B9CA(3);
                }
                if (D_00DC8BF8 == 15) {
                    D_00DC8BF8 = 14;
                    D_00DC8CEC = 3;
                    D_00DC8368 = 10;
                    func_0073B9CA(2);
                }
            }
            break;
        case 3:
            if (!D_00DC8368) {
                D_00DC8CEC = 1;
            }
            D_00DC8368--;
            break;
        case 4:
            if (D_00DC8368) {
                D_00DC8368--;
            } else {
                D_00DB2458 = 1;
                local_24g = func_00716240(D_00DC83BC + D_00DC83CC);
                if (!local_24g) {
                    if (D_00DB1320 != func_00718C8A(0x10f0, &D_00DB1324)) {
                        D_00DC8CEC = 1;
                        func_0073B9CA(3);
                        func_006BAB3C("$ATA", local_24g);
                    } else {
                        func_0073B9CA(208);
                        D_00DC8AC8 = 2;
                        func_006C3DC9(0);
                        func_0071853A(D_00DB23FA & 3);
                    }
                } else {
                    D_00DC8CEC = 1;
                    func_0073B9CA(3);
                    func_006BAB3C(D_00916FAC, local_24g);
                }
                D_00DB2458 = 0;
            }
            break;
        case 7:
            if (func_0041AAE4(32)) {
                switch (D_00DC850C) {
                case 0:
                    func_0073B9CA(208);
                    D_00DC8D20 = 1;
                    D_00DC8AC8 = 2;
                    func_006C3DC9(0);
                    break;
                case 1:
                    if (D_00DC8CE4) {
                        func_0073B9CA(1);
                        func_006EAEF0((S_006EAEF0_8 *)&D_00DC8380, 0, 0, 5, 2, 0, 0, 5, 2, 0, 0, 0, 1, 0, 0);
                        D_00DC8CEC = 0;
                    } else {
                        func_0073B9CA(3);
                    }
                }
            } else {
                func_006EAF72((S_006EAF72_8 *)D_00DC8508);
            }
        }
    }
    return D_00DC8D20;
}

/* @draft 0x0071853A ff7 func_0071853A */
void func_0071853A(int arg0)
{
}

/* @draft 0x0071853F ff7 func_0071853F */
void func_0071853F(void)
{
    func_006C2762();
    func_006C495B();
    func_007170EF();
}

/* @draft 0x00718553 ff7 func_00718553 */
int func_00718553(void)
{
    u8 local_Cb;
    int local_8;
    int local_4i;

    if (!D_00DC8CE0) {
        D_00DC8AC8 = 0;
        D_00DC85B4 = D_00DC8AC8;
        func_00717024(0);
        D_00DC8BF4 = 0;
        D_00DB27F8 = 16;
        func_0041B048(200, 50);
        D_00DB28CC = 1;
        D_00DC8CE0 = D_00DB28CC;
    }
    if (D_00DC8AC8 != -1) {
        if (D_00DB28F4 != 1) {
            func_006BABBD();
        } else {
            func_006BAF2D();
        }
        local_8 = func_007174BB(D_00DC85B4);
        if (D_00DC8AC8 == -1) {
            D_00DB28CC = 0;
            D_00DC8CE0 = D_00DB28CC;
        }
        D_00DC8BF4 ^= 1;
        D_00DC85B4++;
    }
    if (D_00DC8CE0 != 1) {
        func_0071853F();
        for (local_4i = 0; local_4i < 3; local_4i++) {
            local_Cb = D_00DB1818[local_4i];
            if (local_Cb == 255) {
                continue;
            }
            func_006BB61B(local_4i);
            func_005CB23C(local_4i);
        }
        func_005CB097();
        D_00DB28DC = 1;
    }
    return local_8;
}

/* @draft 0x00718697 ff7 func_00718697 */
void func_00718697(void)
{
    S_00718697_m24 *local_24k;
    S_00718697_m20 *local_20i;
    S_00718697_m1C *local_1Cj;
    S_00718697_m18 *local_18e;
    float local_14b;
    float local_10;
    int local_Ci;
    float local_8h;
    float local_4i;

    if (!func_006C3DB2()) {
    } else {
        if (func_0066DC3B(1, D_00DB262C)) {
            local_Ci = 0;
            local_8h = 0.0f;
            local_4i = local_8h;
            local_10 = 0.5859375f;
            local_14b = 0.5859375f;
            local_18e = (S_00718697_m18 *)D_00DB262C->f70;
            local_18e->f00 = 0x43390000;
            local_18e->f04 = 0x43340000;
            local_18e->f08 = local_Ci;
            local_18e->f0C = 0x3f800000;
            local_18e->f10 = -0x3f3f3f40;
            local_18e->f14 = -0x1000000;
            local_18e->f18 = *(int *)&local_4i;
            local_18e->f1C = *(int *)&local_8h;
            local_1Cj = (S_00718697_m1C *)((int)D_00DB262C->f70 + 32);
            local_1Cj->f00 = 0x43390000;
            local_1Cj->f04 = 0x43fa8000;
            local_1Cj->f08 = local_Ci;
            local_1Cj->f0C = 0x3f800000;
            local_1Cj->f10 = -0x3f3f3f40;
            local_1Cj->f14 = -0x1000000;
            local_1Cj->f18 = *(int *)&local_4i;
            local_1Cj->f1C = local_8h + local_14b;
            local_20i = (S_00718697_m20 *)((int)D_00DB262C->f70 + 64);
            local_20i->f00 = 0x43f28000;
            local_20i->f04 = 0x43340000;
            local_20i->f08 = local_Ci;
            local_20i->f0C = 0x3f800000;
            local_20i->f10 = -0x3f3f3f40;
            local_20i->f14 = -0x1000000;
            local_20i->f18 = local_4i + local_10;
            local_20i->f1C = *(int *)&local_8h;
            local_24k = (S_00718697_m24 *)((int)D_00DB262C->f70 + 96);
            local_24k->f00 = 0x43f28000;
            local_24k->f04 = 0x43fa8000;
            local_24k->f08 = local_Ci;
            local_24k->f0C = 0x3f800000;
            local_24k->f10 = -0x3f3f3f40;
            local_24k->f14 = -0x1000000;
            local_24k->f18 = local_4i + local_10;
            local_24k->f1C = local_8h + local_14b;
        }
    }
}

/* @draft 0x0071885B ff7 func_0071885B */
void func_0071885B(void)
{
    S_0071885B_m2C *local_2C;
    S_0071885B_m28 *local_28h;
    S_0071885B_m24 *local_24f;
    S_0071885B_m20 *local_20g;
    float local_1Ch;
    float local_18b;
    int local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    float local_4i;

    if (!func_006C3DB2()) {
    } else {
        if (func_0066DC3B(1, D_00DB262C)) {
            local_14p = 0;
            local_Cj = (float)D_00DB2644 + 93.0f;
            local_10a = (float)D_00DB2648 + 90.0f;
            local_8h = 0.0f;
            local_4i = local_8h;
            local_18b = 0.5859375f;
            local_1Ch = 0.5859375f;
            local_20g = (S_0071885B_m20 *)D_00DB262C->f70;
            local_20g->f00 = *(int *)&local_Cj;
            local_20g->f04 = *(int *)&local_10a;
            local_20g->f08 = local_14p;
            local_20g->f0C = 0x3f800000;
            local_20g->f10 = -0x3f3f3f40;
            local_20g->f14 = -0x1000000;
            local_20g->f18 = *(int *)&local_4i;
            local_20g->f1C = *(int *)&local_8h;
            local_24f = (S_0071885B_m24 *)((int)D_00DB262C->f70 + 32);
            local_24f->f00 = *(int *)&local_Cj;
            local_24f->f04 = local_10a + 161.0f;
            local_24f->f08 = local_14p;
            local_24f->f0C = 0x3f800000;
            local_24f->f10 = -0x3f3f3f40;
            local_24f->f14 = -0x1000000;
            local_24f->f18 = *(int *)&local_4i;
            local_24f->f1C = local_8h + local_1Ch;
            local_28h = (S_0071885B_m28 *)((int)D_00DB262C->f70 + 64);
            local_28h->f00 = local_Cj + 150.0f;
            local_28h->f04 = *(int *)&local_10a;
            local_28h->f08 = local_14p;
            local_28h->f0C = 0x3f800000;
            local_28h->f10 = -0x3f3f3f40;
            local_28h->f14 = -0x1000000;
            local_28h->f18 = local_4i + local_18b;
            local_28h->f1C = *(int *)&local_8h;
            local_2C = (S_0071885B_m2C *)((int)D_00DB262C->f70 + 96);
            local_2C->f00 = local_Cj + 150.0f;
            local_2C->f04 = local_10a + 161.0f;
            local_2C->f08 = local_14p;
            local_2C->f0C = 0x3f800000;
            local_2C->f10 = -0x3f3f3f40;
            local_2C->f14 = -0x1000000;
            local_2C->f18 = local_4i + local_18b;
            local_2C->f1C = local_8h + local_1Ch;
        }
    }
}

/* @draft 0x00718A4F ff7 func_00718A4F */
void func_00718A4F(void)
{
    if (D_00DB28F4 != 1) {
        D_00DC8378 = (int)D_00917850;
    } else {
        D_00DC8378 = (int)D_00917868;
    }
}
