#include "game.h"

/* @draft 0x0041FA01 ff7 func_0041FA01 */
void func_0041FA01(int arg0, int arg1, s16 arg2)
{
    D_00BD2828[arg2].f19E = 0;
    D_00BD2828[arg2].f19C = 0;
    D_00BD2828[arg2].f19A = 0;
    D_00BD2828[arg2].f3F = 0;
}

/* @draft 0x0041FA8C ff7 func_0041FA8C */
void func_0041FA8C(int arg0, S_0041FA8C_C *arg1)
{
    int local_8a;
    S_0041FA8C_m4 *local_4i;

    if (D_0099F598 < 2) {
        local_4i = arg1->f34;
        for (local_8a = 0; local_8a < arg1->f10; local_8a++) {
            if (local_4i->f14 && (D_0099F590[D_0099F598] = local_4i->f14, D_0099F5A0[D_0099F598] = (int)local_4i, (++D_0099F598) >= 2)) {
                return;
            }
            *(int *)&local_4i += 100;
        }
    }
}

/* @draft 0x00424ABB ff7 func_00424ABB */
void func_00424ABB(s16 arg0)
{
    int local_DCb;
    int local_D8n;
    S_00428FFC_mC *local_D4l;
    int local_D0h;
    S_00428FFC_mC *local_CCj;
    int local_C8d[50];

    local_CCj = (S_00428FFC_mC *)D_00BD2828[arg0].fBA8;
    if (local_CCj) {
        D_00BD2828[arg0].f10 = *(s16 *)((char *)*(int *)((char *)local_CCj + 4) + 16);
        D_00BD2828[arg0].fBA4 = -1;
        local_D0h = D_00BD2828[arg0].f0E;
        if (local_D0h >= 0) {
            if (FUN_00424A8A(arg0, local_D0h)) {
                if (*(int *)((char *)local_CCj + 20)) {
                    D_00BD2828[arg0].f1AC4 = 1;
                    local_D8n = local_D0h - 44;
                    local_D4l = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_CCj + 20) + local_D8n * 4);
                    if (local_D4l) {
                        D_00BD2828[arg0].fBA4 = local_D8n;
                        D_00BD2828[arg0].fBA0 = D_00BD2828[arg0].fB9C;
                        D_00BD2828[arg0].fB9C++;
                        if (D_00BD2828[arg0].fB9C >= *(int *)((char *)local_D4l + 4)) {
                            D_00BD2828[arg0].fB9C = *(int *)((char *)local_D4l + 4) - 1;
                            D_00BD2828[arg0].f3B = 1;
                        } else {
                            D_00BD2828[arg0].f3B = 0;
                        }
                    } else {
                        D_00BD2828[arg0].f3B = 1;
                    }
                } else {
                    D_00BD2828[arg0].f3B = 1;
                }
            } else {
                D_00BD2828[arg0].f1AC4 = 0;
                if (local_D0h < *(int *)((char *)local_CCj + 8)) {
                    D_00BD2828[arg0].fBA4 = local_D0h;
                    local_D4l = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_CCj + 12) + local_D0h * 4);
                    if (local_D4l) {
                        D_00BD2828[arg0].fBA0 = D_00BD2828[arg0].fB9C;
                        if (!D_0099F5A8) {
                            local_DCb = 1;
                            if (D_0099F5AC && (D_0099F5B4 && arg0 == D_0099F5B0)) {
                                if (D_00BE40E0) {
                                    D_00BD2828[arg0].fB9C = *(int *)((char *)local_D4l + 4) - 1;
                                    D_00BD2828[arg0].fBA0 = D_00BD2828[arg0].fB9C;
                                    local_DCb = 0;
                                } else {
                                    D_0099F5B4 = 0;
                                    D_0099F5AC = 0;
                                }
                            }
                            if (local_DCb) {
                                D_00BD2828[arg0].fB9C++;
                            }
                        }
                        if (D_00BD2828[arg0].fB9C >= *(int *)((char *)local_D4l + 4)) {
                            D_00BD2828[arg0].fB9C = *(int *)((char *)local_D4l + 4) - 1;
                            D_00BD2828[arg0].f3B = 1;
                        } else {
                            D_00BD2828[arg0].f3B = 0;
                        }
                    } else {
                        D_00BD2828[arg0].f3B = 1;
                        sprintf((int)local_C8d, (int)"ANM ERROR: ANIMATION == 0: TOTAL ANIMATIONS %d CURRENT ANIMATION %d \n", *(int *)((char *)local_CCj + 8), local_D0h);
                        func_006648F0((char *)(int)local_C8d);
                    }
                } else {
                    D_00BD2828[arg0].f3B = 1;
                    sprintf((int)local_C8d, (int)"ANM ERROR: TOTAL ANIMATIONS %d CURRENT ANIMATION %d \n", *(int *)((char *)local_CCj + 8), local_D0h);
                    func_006648F0((char *)(int)local_C8d);
                }
            }
        }
    }
}

/* @draft 0x00424F61 ff7 func_00424F61 */
void func_00424F61(s8 arg0, s8 arg1, s16 arg2, s16 arg3)
{
    *D_00BF7698 = 0x1000 - (D_00BD2828[arg1].f18 + 0x800);
    *D_00BF769C = (arg2 * D_00BD2828[arg0].f06 >> 12) + (D_00BD2828[arg1].f12 * D_00BD2828[arg1].f06 >> 12);
    D_00BD2828[arg0].f166 = D_00BD2828[arg1].f166 - (func_00661FF8(*D_00BF7698) * *D_00BF769C >> 12);
    D_00BD2828[arg0].f16A = D_00BD2828[arg1].f16A + (func_00661FBD(*D_00BF7698) * *D_00BF769C >> 12);
    D_00BD2828[arg0].f168 = arg3;
    D_00BD2828[arg0].f160 = *D_00BF7698;
}

/* @draft 0x0042510A ff7 func_0042510A */
void func_0042510A(s16 arg0, int arg1, s16 arg2, int arg3, s16 arg4, S_0042510A_1C *arg5)
{
    s8 local_1Ck;
    int local_18f;
    int local_14d;
    s16 local_10c;
    s16 local_Ch;
    s16 local_8g;
    s16 local_4i;

    if (!D_00BE44CC) {
        local_4i = 0x1000 - (D_00BE3A70[D_00BEC848].f2C + 0x800);
        local_8g = (arg2 * D_00BD2828[arg0].f06 >> 12) + (D_00BD2828[D_00BEC848].f12 * D_00BD2828[D_00BEC848].f06 >> 12);
    } else {
        local_18f = 0;
        local_1Ck = local_18f;
        local_10c = local_1Ck;
        local_Ch = local_10c;
        for (local_14d = 0; local_14d < 10; local_14d++) {
            if (D_00BEE7A8 & 1 << local_14d) {
                local_18f += D_00BD2828[local_14d].f18;
                local_Ch += D_00BD2828[local_14d].f12;
                local_10c += D_00BD2828[local_14d].f06;
                local_1Ck++;
            }
        }
        local_18f /= local_1Ck;
        local_Ch = local_Ch / local_1Ck;
        local_10c = local_10c / local_1Ck;
        local_4i = 0x1000 - (local_18f + 0x800);
        local_8g = (arg2 * D_00BD2828[arg0].f06 >> 12) + (local_Ch * local_10c >> 12);
    }
    local_Ch = arg5->f00 - (func_00661FF8(local_4i) * local_8g >> 12);
    local_10c = arg5->f04 + (func_00661FBD(local_4i) * local_8g >> 12);
    local_1Ck = func_005BEC61(arg3);
    D_00BE4520[local_1Ck].f08 = arg0;
    D_00BE4520[local_1Ck].f0A = D_00BEC848;
    if (D_00BEC848 == arg0) {
        D_00BE4520[local_1Ck].f0C = 0;
        D_00BE4520[local_1Ck].f0E = 0;
    } else {
        D_00BE4520[local_1Ck].f0C = (local_Ch - D_00BD2828[arg0].f166) / arg4;
        D_00BE4520[local_1Ck].f0E = (local_10c - D_00BD2828[arg0].f16A) / arg4;
    }
    D_00BE4520[local_1Ck].f04 = arg4;
    D_00BE4520[local_1Ck].f10 = *D_00BF7698;
    D_00BE4520[local_1Ck].f14 = *D_00BF769C;
    D_00BE4520[local_1Ck].f19 = *D_00BF76A0;
    D_00BE4520[local_1Ck].f1A = *D_00BF76A4;
    D_00BE4520[local_1Ck].f18 = D_00BD2764;
}

/* @draft 0x004255EE ff7 func_004255EE */
void func_004255EE(s16 arg0, s8 arg1, s8 arg2)
{
    int local_4i;

    FUN_00425598(arg0);
    switch (arg1) {
    case 0:
        local_4i = func_005BEBC0((int)func_005BBC94);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg2;
        break;
    case 8:
        local_4i = func_005BEBC0((int)func_005BCA1A);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg2;
        break;
    case 1:
    case 10:
        local_4i = func_005BEC61((int)func_005BBEA1);
        D_00BE4520[local_4i].f08 = arg0;
        D_00BE4520[local_4i].f06 = arg2;
        D_00BE4520[local_4i].f0A = 248;
        break;
    case 2:
        local_4i = func_005BEBC0((int)func_005BC18F);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg2;
        break;
    case 3:
        local_4i = func_005BEBC0((int)func_005BB9F2);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg2;
        break;
    case 17:
    case 18:
        local_4i = func_005BEBC0((int)func_005BC3FC);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg2;
        break;
    case 7:
        local_4i = func_005BEBC0((int)func_005BC782);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg2;
    }
}

/* @draft 0x00425800 ff7 func_00425800 */
void func_00425800(s16 arg0, s8 arg1)
{
    int local_4i;

    FUN_00425598(arg0);
    switch (D_00999EA4[arg0].f04) {
    case 0:
        local_4i = func_005BEBC0((int)func_005BBC94);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg1;
        break;
    case 8:
        local_4i = func_005BEBC0((int)func_005BCA1A);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg1;
        break;
    case 1:
    case 10:
        local_4i = func_005BEC61((int)func_005BBEA1);
        D_00BE4520[local_4i].f08 = arg0;
        D_00BE4520[local_4i].f06 = arg1;
        D_00BE4520[local_4i].f0A = 248;
        break;
    case 2:
        local_4i = func_005BEBC0((int)func_005BC18F);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg1;
        break;
    case 3:
        local_4i = func_005BEBC0((int)func_005BB9F2);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg1;
        break;
    case 17:
    case 18:
        local_4i = func_005BEBC0((int)func_005BC3FC);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg1;
        break;
    case 7:
        local_4i = func_005BEBC0((int)func_005BC782);
        D_00BECDC8[local_4i].f08 = arg0;
        D_00BECDC8[local_4i].f06 = arg1;
    }
}

/* @draft 0x00425A1D ff7 func_00425A1D */
void func_00425A1D(void)
{
    u8 local_1Ck;
    u8 local_18f;
    u8 *local_14d;
    u16 local_10c;
    u8 local_Ch;
    u8 local_8g;
    u16 local_4i;

    if (D_00BE3A70[D_00BEDA50[D_00BE44A4].f06].f34 != D_00BEDA50[D_00BE44A4].f02) {
        D_00BEDA50[D_00BE44A4].f00 = 0xffff;
    } else if (D_00BEDA50[D_00BE44A4].f04) {
        D_00BEDA50[D_00BE44A4].f04--;
    } else {
        local_1Ck = 1;
        while (local_1Ck) {
            local_14d = (u8 *)D_00BEDA50[D_00BE44A4].f10;
            local_18f = local_14d[D_00BEDA50[D_00BE44A4].f18];
            D_00BEDA50[D_00BE44A4].f18++;
            switch (local_18f) {
            case 253:
                local_Ch = local_14d[D_00BEDA50[D_00BE44A4].f18];
                D_00BEDA50[D_00BE44A4].f18++;
                local_8g = local_14d[D_00BEDA50[D_00BE44A4].f18];
                D_00BEDA50[D_00BE44A4].f18++;
                D_00BEDA50[D_00BE44A4].f04 = local_14d[D_00BEDA50[D_00BE44A4].f18];
                D_00BEDA50[D_00BE44A4].f18++;
                local_10c = local_Ch;
                local_4i = local_8g;
                D_00BE3A70[D_00BEDA50[D_00BE44A4].f06].f2E = local_10c | local_4i * 256;
                D_00BE3A70[D_00BEDA50[D_00BE44A4].f06].f37 = 1;
                local_1Ck = 0;
                break;
            case 254:
                D_00BEDA50[D_00BE44A4].f18 = 0;
                break;
            case 255:
                D_00BEDA50[D_00BE44A4].f00 = 0xffff;
                local_1Ck = 0;
                break;
            default:
                local_1Ck = 0;
            }
        }
    }
}

/* @draft 0x00425C99 ff7 func_00425C99 */
void func_00425C99(void)
{
    int local_4i;

    if (!D_00BECDC8[D_00BE3A68].f04) {
        if (D_00BECDC8[D_00BE3A68].f06 != -1) {
            FUN_00425EAF();
            local_4i = func_005BED02((int)func_005BB380);
            D_00BEDA50[local_4i].f14 = D_00BECDC8[D_00BE3A68].f0E;
            D_00BEDA50[local_4i].f0E = D_00BECDC8[D_00BE3A68].f0A;
            D_00BEDA50[local_4i].f10 = D_00BECDC8[D_00BE3A68].f08;
            local_4i = func_005BED02((int)func_00425DCF);
            D_00BEDA50[local_4i].f0A = D_00BECDC8[D_00BE3A68].f19;
            D_00BEDA50[local_4i].f08 = D_00BECDC8[D_00BE3A68].f06;
        }
        D_00BECDC8[D_00BE3A68].f00 = 0xffff;
    } else {
        D_00BECDC8[D_00BE3A68].f04--;
    }
}

/* @draft 0x00425DCF ff7 func_00425DCF */
void func_00425DCF(void)
{
    switch (D_00BEDA50[D_00BE44A4].f02) {
    case 0:
        D_00BEDA50[D_00BE44A4].f04 = 3;
        D_00BEDA50[D_00BE44A4].f02++;
    case 1:
        if (!D_00BEDA50[D_00BE44A4].f04) {
            D_00BEDA50[D_00BE44A4].f00 = 0xffff;
            func_0043716C(D_00BEDA50[D_00BE44A4].f0A, D_00BEDA50[D_00BE44A4].f08);
        }
        D_00BEDA50[D_00BE44A4].f04--;
    }
}

/* @draft 0x00425F34 ff7 func_00425F34 */
void func_00425F34(void)
{
    int local_4i;

    if (!D_00BECDC8[D_00BE3A68].f04) {
        if (D_00BECDC8[D_00BE3A68].f0E & 2) {
            D_00BEC990 = func_005BD3A6(250, 250, 250);
        }
        if (D_00BECDC8[D_00BE3A68].f06 != -1 && D_00BECDC8[D_00BE3A68].f18 != 1) {
            FUN_00425EAF();
            local_4i = func_005BED02((int)func_005BB380);
            D_00BEDA50[local_4i].f14 = D_00BECDC8[D_00BE3A68].f0E;
            D_00BEDA50[local_4i].f0E = D_00BECDC8[D_00BE3A68].f0A;
            D_00BEDA50[local_4i].f10 = D_00BECDC8[D_00BE3A68].f08;
            local_4i = func_005BED02((int)func_00425DCF);
            D_00BEDA50[local_4i].f0A = D_00BECDC8[D_00BE3A68].f19;
            D_00BEDA50[local_4i].f08 = D_00BECDC8[D_00BE3A68].f06;
        }
        func_004260AA();
    } else {
        D_00BECDC8[D_00BE3A68].f04--;
    }
}

/* @draft 0x004260AA ff7 func_004260AA */
void func_004260AA(void)
{
    if (D_00BECDC8[D_00BE3A68].f10 != -1) {
        if (D_00BECDC8[D_00BE3A68].f0A == -1 && D_00BECDC8[D_00BE3A68].f0C >= 4) {
            func_00430CA2(5, D_00BECDC8[D_00BE3A68].f08, 0);
        } else {
            func_00430CA2(D_00BECDC8[D_00BE3A68].f10, D_00BECDC8[D_00BE3A68].f08, 0);
        }
    }
    if ((D_00BECDC8[D_00BE3A68].f14 & 0xff) != 255) {
        *D_00BF7698 = func_005BED02((int)func_004266CF);
        D_00BEDA50[*D_00BF7698].f08 = D_00BECDC8[D_00BE3A68].f08;
        D_00BEDA50[*D_00BF7698].f14 = D_00BECDC8[D_00BE3A68].f14;
    }
    if (D_00BECDC8[D_00BE3A68].f0C != D_00BECDC8[D_00BE3A68].f08) {
        switch (D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f04) {
        case 51:
            if (D_00BECDC8[D_00BE3A68].f08 >= 4) {
                if (!D_00BEDA48) {
                    if (D_00BEE1D0 & 1 << D_00BECDC8[D_00BE3A68].f08) {
                        func_00425800(D_00BECDC8[D_00BE3A68].f08, 1);
                    }
                } else if (D_00BE3A70[D_00BECDC8[D_00BE3A68].f08].f0C & 0x10) {
                    func_00425800(D_00BECDC8[D_00BE3A68].f08, 1);
                }
            } else {
                D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f26 = 1;
            }
            break;
        default:
            D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f26 = 0;
            if (D_00999E00 == 78) {
                if (D_00BEE494 == 15 && (D_00BD2828[D_00BD2820].f22 == 6 && D_00BD2828[D_00BD2820].f23 == 20)) {
                    D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f02 = 1;
                    D_00999EE5 = 5;
                } else if (D_00BEE490 == 4) {
                    D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f02 = 1;
                    D_00999EE5 = 5;
                } else {
                    D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f02 = D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f04;
                }
            } else {
                D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f02 = D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f04;
            }
            D_00BE3A70[D_00BECDC8[D_00BE3A68].f08].f0C = D_00BE3A70[D_00BECDC8[D_00BE3A68].f08].f0C | 8;
            D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f3E = D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f3E | 1;
            D_00BEE78C = D_00BECDC8[D_00BE3A68].f08;
            if ((D_00BD2828[D_00BD2820].f22 != 21 || D_00BD2828[D_00BD2820].f23 != 13) && (!(D_00BD2828[D_00BEE490].f27 & 0x40) && (!D_00BE44CC && (!(D_00BE3A70[D_00BEE490].f00 & 0x4000) && (!(D_00BE3A70[D_00BEE490].f00 & 0x400) && !D_00BE3A20))))) {
                D_00BD2828[D_00BEE490].f160 = D_00BE3A70[D_00BEE490].f2C;
            }
        }
    } else if (D_00BEE1D0 & 1 << D_00BECDC8[D_00BE3A68].f0C) {
        if (D_00BECDC8[D_00BE3A68].f0C >= 4) {
            D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f02 = D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f04;
            D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f3E = D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f3E | 1;
            D_00BE3A70[D_00BECDC8[D_00BE3A68].f08].f0C = D_00BE3A70[D_00BECDC8[D_00BE3A68].f08].f0C | 8;
            D_00BEE78C = D_00BECDC8[D_00BE3A68].f08;
        }
    } else if (D_0099C420[D_00BE40E8].f01 == 3) {
        D_00BD2828[D_00BECDC8[D_00BE3A68].f08].f26 = 1;
    }
    D_00BECDC8[D_00BE3A68].f00 = 0xffff;
}

/* @draft 0x004266CF ff7 func_004266CF */
void func_004266CF(void)
{
    if (D_00BE44D0[D_00BD2820].f00 < D_00BE44D0[D_00BEDA50[D_00BE44A4].f08].f00) {
        D_00BEDA50[D_00BE44A4].f14 |= 0x100;
    }
    func_00438BA6(D_00BEDA50[D_00BE44A4].f08, D_00BEDA50[D_00BE44A4].f14);
    D_00BEDA50[D_00BE44A4].f00 = 0xffff;
}

/* @draft 0x004268B1 ff7 func_004268B1 */
void func_004268B1(void)
{
    if (!D_00BE4520[D_00BF7570].f04) {
        D_00BE4520[D_00BF7570].f00 = 0xffff;
    } else {
        *D_00BF76A4 = D_00BE4520[D_00BF7570].f08;
        D_00BD2828[*D_00BF76A4].f166 += D_00BE4520[D_00BF7570].f0A;
        D_00BD2828[*D_00BF76A4].f16A += D_00BE4520[D_00BF7570].f0C;
        D_00BE4520[D_00BF7570].f04--;
    }
}

/* @draft 0x00426996 ff7 func_00426996 */
void func_00426996(void)
{
    *D_00BF76A4 = D_00BE4520[D_00BF7570].f08;
    *D_00BF76A0 = D_00BE4520[D_00BF7570].f0A;
    if (!D_00BE4520[D_00BF7570].f02) {
        D_00BE4520[D_00BF7570].f02 = 1;
        if (*D_00BF76A4 < 4) {
            D_00BE4520[D_00BF7570].f06 = 0;
        } else if (!D_00BE44CC) {
            D_00BE4520[D_00BF7570].f06 = ((D_00BD2828[*D_00BF76A0].f168 * D_00BD2828[*D_00BF76A0].f06 >> 12) - (D_00BD2828[*D_00BF76A4].f168 * D_00BD2828[*D_00BF76A4].f06 >> 12)) / D_00BE4520[D_00BF7570].f04;
        } else {
            D_00BE4520[D_00BF7570].f06 = 0;
        }
    }
    if (!D_00BE4520[D_00BF7570].f18) {
        D_00BD2764 = 0;
        if (!D_00BE4520[D_00BF7570].f04) {
            D_00BE4520[D_00BF7570].f00 = 0xffff;
        } else {
            D_00BD2828[*D_00BF76A4].f166 += D_00BE4520[D_00BF7570].f0C;
            D_00BD2828[*D_00BF76A4].f16A += D_00BE4520[D_00BF7570].f0E;
            D_00BD2828[*D_00BF76A4].f168 += D_00BE4520[D_00BF7570].f06;
            D_00BE4520[D_00BF7570].f04--;
        }
    } else {
        D_00BE4520[D_00BF7570].f18--;
    }
}

/* @draft 0x00426C0B ff7 func_00426C0B */
void func_00426C0B(s16 arg0, s16 arg1, u8 arg2)
{
    s8 local_4i;

    local_4i = func_005BEC61((int)func_00426D53);
    D_00BE4520[local_4i].f08 = arg0;
    D_00BE4520[local_4i].f0A = D_00BEC848;
    D_00BE4520[local_4i].f04 = arg1;
    D_00BE4520[local_4i].f18 = arg2;
    if (D_00BEC848 == arg0) {
        D_00BE4520[local_4i].f0C = 0;
        D_00BE4520[local_4i].f0E = 0;
        D_00BE4520[local_4i].f06 = 0;
    } else {
        D_00BE4520[local_4i].f0C = (D_00BEE750[arg0].f00 - D_00BD2828[arg0].f166) / arg1;
        D_00BE4520[local_4i].f0E = (D_00BEE750[arg0].f04 - D_00BD2828[arg0].f16A) / arg1;
        D_00BE4520[local_4i].f06 = (D_00BEE750[arg0].f02 - D_00BD2828[arg0].f168) / arg1;
    }
}

/* @draft 0x00426D53 ff7 func_00426D53 */
void func_00426D53(void)
{
    *D_00BF76A4 = D_00BE4520[D_00BF7570].f08;
    *D_00BF76A0 = D_00BE4520[D_00BF7570].f0A;
    if (!D_00BE4520[D_00BF7570].f18) {
        if (!D_00BE4520[D_00BF7570].f04) {
            D_00BE4520[D_00BF7570].f00 = 0xffff;
        } else {
            D_00BD2828[*D_00BF76A4].f166 += D_00BE4520[D_00BF7570].f0C;
            D_00BD2828[*D_00BF76A4].f16A += D_00BE4520[D_00BF7570].f0E;
            D_00BD2828[*D_00BF76A4].f168 += D_00BE4520[D_00BF7570].f06;
            D_00BE4520[D_00BF7570].f04--;
        }
    } else {
        D_00BE4520[D_00BF7570].f18--;
    }
}

/* @draft 0x00426EC8 ff7 func_00426EC8 */
void func_00426EC8(void)
{
    if (!D_00BE4520[D_00BF7570].f04) {
        D_00BE4520[D_00BF7570].f00 = 0xffff;
    } else {
        *D_00BF76A4 = D_00BE4520[D_00BF7570].f08;
        *D_00BF76A0 = D_00BE4520[D_00BF7570].f0A;
        *D_00BF76A8 = D_00BE4520[D_00BF7570].f10;
        D_00BD2828[*D_00BF76A4].f166 += D_00BE4520[D_00BF7570].f0C;
        D_00BD2828[*D_00BF76A4].f16A += D_00BE4520[D_00BF7570].f0E;
        D_00BD2828[*D_00BF76A4].f168 += *(s16 *)((char *)D_007B7178 + *D_00BF76A8 * 16 + D_00BE4520[D_00BF7570].f18 * 2);
        D_00BE4520[D_00BF7570].f18++;
        D_00BE4520[D_00BF7570].f04--;
    }
}

/* @draft 0x0042704E ff7 func_0042704E */
void func_0042704E(void)
{
    *D_00BF76A4 = D_00BE4520[D_00BF7570].f08;
    *D_00BF76A0 = D_00BE4520[D_00BF7570].f0A;
    switch (D_00BE4520[D_00BF7570].f02) {
    case 0:
        D_00BE4520[D_00BF7570].f04 = D_00BE4520[D_00BF7570].f19;
        D_00BE4520[D_00BF7570].f02 = 1;
        break;
    case 1:
        if (!D_00BE4520[D_00BF7570].f04) {
            D_00BE4520[D_00BF7570].f04 = D_00BE4520[D_00BF7570].f1A;
            D_00BE4520[D_00BF7570].f02 = 2;
            D_00BE4520[D_00BF7570].f06 = ((D_00BD2828[*D_00BF76A4].f168 - D_00BE4520[D_00BF7570].f10) * D_00BD2828[*D_00BF76A0].f06 >> 12) / D_00BE4520[D_00BF7570].f1A;
        } else {
            D_00BD2828[*D_00BF76A4].f168 += D_00BE4520[D_00BF7570].f14;
            D_00BE4520[D_00BF7570].f04--;
        }
        break;
    case 2:
        if (!D_00BE4520[D_00BF7570].f04) {
            D_00BE4520[D_00BF7570].f00 = 0xffff;
        } else {
            D_00BD2828[*D_00BF76A4].f166 += D_00BE4520[D_00BF7570].f0C;
            D_00BD2828[*D_00BF76A4].f16A += D_00BE4520[D_00BF7570].f0E;
            D_00BD2828[*D_00BF76A4].f168 -= D_00BE4520[D_00BF7570].f06;
            D_00BE4520[D_00BF7570].f04--;
        }
    }
}

/* @draft 0x0042730D ff7 func_0042730D */
void func_0042730D(void)
{
    *D_00BF76A4 = D_00BE4520[D_00BF7570].f08;
    *D_00BF76A0 = D_00BE4520[D_00BF7570].f0A;
    switch (D_00BE4520[D_00BF7570].f02) {
    case 0:
        D_00BE4520[D_00BF7570].f04 = D_00BE4520[D_00BF7570].f1A;
        D_00BE4520[D_00BF7570].f06 = (D_00BE4520[D_00BF7570].f14 - D_00BD2828[*D_00BF76A4].f168) / D_00BE4520[D_00BF7570].f1A;
        D_00BE4520[D_00BF7570].f02 = 1;
        break;
    case 1:
        if (!D_00BE4520[D_00BF7570].f04) {
            D_00BE4520[D_00BF7570].f04 = D_00BE4520[D_00BF7570].f19;
            D_00BE4520[D_00BF7570].f06 = ((D_00BE4520[D_00BF7570].f14 - D_00BE4520[D_00BF7570].f10) * D_00BD2828[D_00BE4520[D_00BF7570].f0A].f06 >> 12) / D_00BE4520[D_00BF7570].f19;
            D_00BE4520[D_00BF7570].f02 = 2;
        } else {
            D_00BD2828[*D_00BF76A4].f166 += D_00BE4520[D_00BF7570].f0C;
            D_00BD2828[*D_00BF76A4].f16A += D_00BE4520[D_00BF7570].f0E;
            D_00BD2828[*D_00BF76A4].f168 += D_00BE4520[D_00BF7570].f06;
            D_00BE4520[D_00BF7570].f04--;
        }
        break;
    case 2:
        if (!D_00BE4520[D_00BF7570].f04) {
            D_00BE4520[D_00BF7570].f00 = 0xffff;
        } else {
            D_00BD2828[*D_00BF76A4].f168 -= D_00BE4520[D_00BF7570].f06;
            D_00BE4520[D_00BF7570].f04--;
        }
    }
}

/* @draft 0x0042779A ff7 func_0042779A */
void func_0042779A(void)
{
    if (!D_00BECDC8[D_00BE3A68].f06) {
        if (!D_00BECDC8[D_00BE3A68].f04) {
            D_00BECDC8[D_00BE3A68].f00 = 0xffff;
        } else {
            if (func_0066BE2F()) {
                func_006CD3BA(D_00BD2828[D_00BD2820].f23, D_00BE3A70[D_00BD2820].f3E);
                if (D_0099E85C) {
                    D_00BECDC8[D_00BE3A68].f04--;
                }
            }
        }
    } else if (D_0099E85C) {
        D_00BECDC8[D_00BE3A68].f06--;
    }
}

/* @draft 0x00427898 ff7 func_00427898 */
void func_00427898(int arg0)
{
    int local_10m[4];

    if (!D_0099F5BC) {
        func_00687AA0(arg0, (S_00687AA0_C *)(int)local_10m);
        func_00429292();
        D_0099F5BC = func_00687AFC((int)local_10m);
        if (D_0099F5BC) {
            func_00687BFE((S_00687BFE_8 *)D_0099F5BC);
            if (0) {
                OutputDebugStringA((int)"MAGIC THREAD START \n");
            }
            D_00BE40E0 = 1;
        } else if (1) {
            OutputDebugStringA((int)"ERROR: COULD NOT START MAGIC THREAD \n");
        }
    } else if (1) {
        OutputDebugStringA((int)"ERROR: MAGIC THREAD ALREADY IN USE \n");
    }
}

/* @draft 0x0042792C ff7 func_0042792C */
void func_0042792C(void)
{
    S_00428FFC_mC *local_4i;

    if (D_0099F5BC) {
        local_4i = func_00687B85(D_0099F5BC);
        if ((int)local_4i == 3) {
            if (0) {
                OutputDebugStringA((int)"MAGIC THREAD END \n");
            }
            FUN_0042787B();
            D_00BE40E0 = 0;
        }
    }
}

/* @draft 0x004279DC ff7 func_004279DC */
void func_004279DC(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 | 1;
    }
    func_00452031(arg0, D_00BD2820);
    *D_00BF7698 = func_005BED02((int)FUN_00427A61);
    D_00BEDA50[*D_00BF7698].f04 = 2;
}

/* @draft 0x00427ABB ff7 func_00427ABB */
void func_00427ABB(s8 arg0)
{
    int local_4i;

    if (D_007B70D8) {
    } else {
        func_00429292();
    }
    D_00BE3A6C = 0;
    switch (D_00BD2828[arg0].f23) {
    case 4:
        local_4i = D_008F4398[D_00BD2828[arg0].f22];
        if (local_4i) {
            ((int (*)(int, int))local_4i)(D_00BEE7A8, D_00BD2820);
        }
        break;
    case 7:
        func_004CE32E(D_00BEE7A8, D_00BD2820);
        break;
    case 8:
        local_4i = D_008F49A0[D_00BD2828[arg0].f22];
        if (local_4i) {
            ((int (*)(int, int))local_4i)(D_00BEE7A8, D_00BD2820);
        }
    }
}

/* @draft 0x00427B92 ff7 func_00427B92 */
void func_00427B92(s8 arg0)
{
    S_00673C7E_8 *local_194m;
    int local_190k[17];
    S_005DFD30_8 *local_14Cm;
    int local_148h[29];
    int local_D4j;
    int local_D0i[50];
    int local_8g;
    int local_4i;

    if (D_007B70D8) {
    } else {
        func_00429292();
    }
    D_00BE3A6C = 0;
    switch (D_00BD2828[arg0].f23) {
    case 2:
        if (!D_00BE44CC) {
            switch (D_00BD2828[arg0].f22) {
            case 25:
                D_00BD2828[0].f26 = 1;
                D_00BD433A = 1;
                D_00BD5E26 = 1;
            }
            local_8g = D_008F44B0[D_00BD2828[arg0].f22];
            if (local_8g) {
                ((int (*)(int, int))local_8g)(D_00BEE7A8, D_00BD2820);
            }
        } else {
            switch (D_00BD2828[arg0].f22) {
            case 41:
                func_005A25C0(D_00BEE7A8, D_00BD2820);
                break;
            case 44:
                func_005A7DD0(D_00BEE7A8, D_00BD2820);
                break;
            case 35:
                func_005B68A0(D_00BEE7A8, D_00BD2820);
                break;
            case 32:
                func_0049B040(D_00BEE7A8, D_00BD2820);
                break;
            case 29:
                func_0056D880(D_00BEE7A8, D_00BD2820);
                break;
            default:
                local_8g = D_008F44B0[D_00BD2828[arg0].f22];
                if (local_8g) {
                    ((int (*)(int, int))local_8g)(D_00BEE7A8, D_00BD2820);
                }
            }
        }
        break;
    case 13:
        local_8g = D_008F4588[D_00BD2828[arg0].f22];
        if (local_8g) {
            ((int (*)(int, int))local_8g)(D_00BEE7A8, D_00BD2820);
        }
        break;
    case 20:
        switch (D_00BD2828[arg0].f22) {
        case 2:
            if (D_00BD2820 == D_0099E260) {
                D_00BEC950 = 0;
            } else {
                D_00BEC950 = 1;
            }
        }
        if (0) {
            sprintf((int)local_D0i, (int)"LIMIT BREAK ID %d \n", D_00BD2828[arg0].f22);
            func_006648F0((char *)(int)local_D0i);
        }
        local_D4j = D_007B7B58[D_00BD2828[arg0].f22];
        if (local_D4j) {
            local_14Cm = (S_005DFD30_8 *)(int)local_190k;
            func_005DFD30(local_14Cm);
            local_194m = (S_00673C7E_8 *)(int)local_148h;
            func_00673C7E(local_194m);
            func_00429982(0, 3, local_14Cm, local_194m);
            func_005E2980((S_00428FFC_mC *)D_00BD2828[arg0].fBA8);
            if (local_14Cm->f2C) {
                if (local_14Cm->f28) {
                    func_005E29F5(0, local_14Cm, (S_00428FFC_mC *)D_00BD2828[arg0].fBA8, local_D4j);
                    func_005E2980((S_00428FFC_mC *)D_00BD2828[arg0].fBA8);
                }
                func_005E16B9((S_00428FFC_mC *)D_00BD2828[arg0].fBA8, local_14Cm, local_194m, local_D4j);
            } else {
                func_005E29F5(0, local_14Cm, (S_00428FFC_mC *)D_00BD2828[arg0].fBA8, local_D4j);
            }
        }
        local_4i = D_008F4860[D_00BD2828[arg0].f22];
        if (local_4i) {
            *D_00BF7698 = ((int (*)(int, int))local_4i)(D_00BEE7A8, D_00BD2820);
            switch (D_00BD2828[arg0].f22) {
            case 45:
            case 46:
            case 47:
            case 48:
            case 56:
            case 57:
            case 58:
            case 59:
            case 60:
            case 61:
            case 62:
            case 63:
            case 64:
            case 65:
            case 66:
            case 67:
            case 68:
            case 69:
            case 70:
            case 71:
            case 72:
            case 73:
            case 74:
            case 75:
            case 76:
            case 77:
            case 79:
                *D_00BF7698 = 0;
            }
            func_0042810B(arg0, *D_00BF7698);
        }
        break;
    case 32:
        local_8g = D_008F45E8[D_00BD2828[arg0].f22];
        if (local_8g) {
            ((int (*)(int, int))local_8g)(D_00BEE7A8, D_00BD2820);
        }
        break;
    case 3:
        func_005C0DA9();
    }
}

/* @draft 0x0042810B ff7 func_0042810B */
void func_0042810B(u8 arg0, int arg1)
{
    int local_8a;
    int unused_4m;

    if (arg1) {
        local_8a = arg1;
    }
}

/* @draft 0x00428121 ff7 func_00428121 */
void func_00428121(s8 arg0)
{
    if (D_007B70D8) {
        D_0099F5B0 = arg0;
        D_0099F5AC = 0;
        switch (D_00BD2828[arg0].f23) {
        case 2:
            if (!D_00BE44CC) {
                FUN_00428417(D_007B7208[D_007B77A0[D_00BD2828[arg0].f22]]);
            } else {
                switch (D_00BD2828[arg0].f22) {
                case 29:
                    FUN_00428417(D_007B733C);
                    break;
                case 41:
                    FUN_00428417(D_007B7288);
                    break;
                case 44:
                    FUN_00428417(D_007B7270);
                    break;
                case 32:
                    FUN_00428417(D_007B7604);
                    break;
                case 35:
                    FUN_00428417(D_007B7220);
                    break;
                default:
                    FUN_00428417(D_007B7208[D_007B77A0[D_00BD2828[arg0].f22]]);
                }
                break;
            }
            break;
        case 7:
            FUN_00428417(D_007B757C);
            break;
        case 8:
            FUN_00428417(D_007B7208[D_007B7A48[D_00BD2828[arg0].f22]]);
            break;
        case 13:
            FUN_00428417(D_007B7208[D_007B7810[D_00BD2828[arg0].f22]]);
            break;
        case 20:
            FUN_00428417(D_007B7208[D_007B79A8[D_00BD2828[arg0].f22]]);
            break;
        case 4:
            FUN_00428417(D_007B7208[D_007B7710[D_00BD2828[arg0].f22]]);
            break;
        case 32:
            FUN_00428417(D_007B7208[D_007B7868[D_00BD2828[arg0].f22]]);
            break;
        case 3:
            FUN_00428417(D_007B7208[D_007B7840[D_00BD2828[arg0].f22]]);
            D_0099F5AC = 1;
        }
    } else {
        D_0099F5AC = 0;
    }
}
