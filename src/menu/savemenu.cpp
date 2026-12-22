#include "game.h"

/* @draft 0x006F4CE0 ff7 func_006F4CE0 */
void func_006F4CE0(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        local_8a = D_00DB1818[local_4i];
        if (local_8a == 255) {
            continue;
        }
        func_006B7C7A(local_8a, local_4i);
    }
}

/* @draft 0x006F4D2D ff7 func_006F4D2D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
s16 func_006F4D2D(int arg0)
{
    int local_18;
    int local_14g;
    S_00428FFC_mC *local_10e;
    int local_Cg;
    u8 local_8g;
    int local_4i;

    local_10e = 0;
    local_Cg = (arg0 & 0xf0) >> 4;
    arg0 &= 0xf;
    local_8g = D_00DB8114 * 16 | D_00DB8104;
    func_00718AD3();
    D_00DB2458 = 1;
    D_00DB1320 = func_00718C8A(0x10f0, &D_00DB1324);
    memcpy((char *)((int)D_00DC8CE8 + arg0 * 0x10f4), (char *)&D_00DB1320, 0x10f4);
    func_00716906(0, arg0);
    D_00DB2458 = 0;
    local_4i = 0x6277371;
    local_14g = func_0071711F(local_Cg) ? 3 : 2;
    sprintf((int)D_00DC8AD0, (int)"%ssave/save%02d.ff7", (int)D_00991D48, local_Cg);
    local_10e = func_0067DB47(local_14g, (S_00428FFC_mC *)D_00DC8AD0);
    if (local_10e) {
        D_00DB271C |= 1 << arg0;
        local_18 = D_00DB271C;
        func_0067DC95(4, (int)&local_4i, (S_0067DC95_10 *)local_10e);
        func_0067DC95(1, (int)&local_8g, (S_0067DC95_10 *)local_10e);
        func_0067DC95(4, (int)&local_18, (S_0067DC95_10 *)local_10e);
        func_0067DC95(0xfe4c, (int)D_00DC8CE8, (S_0067DC95_10 *)local_10e);
        func_0067D601(local_10e);
        D_00DC8BD0[local_Cg].f00 = 1;
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006F4EB6 ff7 func_006F4EB6 */
void func_006F4EB6(int arg0)
{
    D_00DB80B0 = 240;
    D_00DBB608 = arg0;
    D_00DBB610 = 0;
    func_006EAEF0((S_006EAEF0_8 *)&D_00DB80C8, 0, 0, 5, 2, 0, 0, 5, 2, 0, 0, 0, 1, 0, 0);
    if (D_00DB28F4 != 1) {
        D_00DB80B8 = (int)D_009107A8;
    } else {
        D_00DB80B8 = (int)D_009107C0;
    }
    func_00718A4F();
    if (D_00DBB608) {
        func_006B7D53(0);
    } else {
        func_006B7D53(2);
    }
    func_0071712E(1);
    D_00DB28CC = 1;
}

/* @draft 0x006F4F57 ff7 func_006F4F57 */
void func_006F4F57(void)
{
    func_006B80DB();
    func_007170EF();
    D_00DB28CC = 0;
}

/* @draft 0x006F4F70 ff7 func_006F4F70 */
void func_006F4F70(int arg0)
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

    if (D_00DB28F4 != 1) {
        if (!D_00DBB608) {
            func_006BFA66(D_00DB27F8);
        } else if (!D_00DB80BC) {
            if (!func_00718D70(-15)) {
                D_00DB80BC = 1;
            }
        } else {
            if (D_00DB80BC == 2 && func_00718D70(15) == 255) {
                D_00DB80BC = -1;
            }
        }
        local_2Ck = 0;
        if ((!func_006BF9C8() || (D_00DBB608 && D_00DB80BC == 1)) && (!func_006BAB30() && D_00DB80B0)) {
            D_00DB80B0--;
        }
        func_006EB650(128);
        switch (D_00DBB610) {
        case 0:
            func_006E1578(D_00910778 + D_00DB80C8 * 91 + (-25), D_0091077A + D_00DB80CC * 26 + 13, 0x3e4ccccd);
            func_006EBCC3(10, 13, "3ELECT", 7, 0x3e4ccccd);
            local_30k = 0;
            local_1Ce = local_30k;
            for (local_10o = 0; local_10o < 10; local_10o++) {
                func_006EBCC3(D_00910778 + local_1Ce + 20, D_0091077A + local_30k + 11, (char *)(local_10o * 12 + (int)"3AVE"), D_00DC8BD0[local_10o].f00 - 1 ? 0 : 7, 0x3e570a3d);
                local_1Ce = local_1Ce + func_006EB662((char *)(local_10o * 12 + (int)"3AVE")) + 17;
                if (local_10o == 4) {
                    local_1Ce = 0;
                    local_30k = 26;
                }
            }
            func_006DDEE0((P_00DC5CF8 *)&D_00910778, 0.211f);
            break;
        case 7:
            func_006E1578(D_00910790 + 35, D_00910792 + D_00DB8254 * 26 + 45, 0);
            func_006EBCC3(D_00910790 + 17, D_00910792 + 13, "!RE", 7, 0x3dcccccd);
            func_006EBCC3(D_00910790 + 80, D_00910792 + 41, D_009172E8, 7, 0x3dcccccd);
            func_006EBCC3(D_00910790 + 80, D_00910792 + 66, D_0091730C, 7, 0x3dcccccd);
            func_006DDEE0((P_00DC5CF8 *)&D_00910790, 0.1f);
        case 1:
            if (!D_00DC8BD0[0].f00 || !D_00DC8BD3) {
                D_00DBB610 = 0;
                break;
            }
            func_006F02EA(0, 51, 640, 411);
            if (D_00DBB610 == 7) {
                if (arg0 & 2) {
                    func_006E1578(8, D_00DB8104 * 137 + 120, 0);
                }
            } else {
                func_006E1578(8, D_00DB8104 * 137 + 120, 0);
            }
            local_28f = (D_00DB8130 != 0) + 3;
            for (local_14a = 0; local_14a < local_28f; local_14a++) {
                if (D_00DB271C & 1 << local_14a + D_00DB8114) {
                    func_006DDDF3();
                    func_00716935(0, local_14a * 137 + D_00DB8124 * 17 + 51, local_14a + D_00DB8114);
                    func_006DDE29();
                } else {
                    func_006EBCC3(83, local_14a * 137 + D_00DB8124 * 17 + 106, D_00916F40, 6, 0x3ecccccd);
                    func_006DDDB8((S_006DDDB8_8 *)(int)local_Ck, (S_006DDDB8_C *)(D_00DB80B8 + 16));
                    func_006DDD91((S_006DDD91_8 *)(int)local_Ck, 0, local_14a * 137 + D_00DB8124 * 17 + 51);
                    func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.4f);
                }
            }
            func_006EB650(128);
            func_006C39D5();
            func_006F0502();
            func_006EBCC3(10, 13, "3ELECT", 7, 0);
            func_006EBCC3(343, 13, D_00916F64, 6, 0);
            func_006EBCC3(func_006EB662(D_00916F64) + 347, 13, (char *)((D_00DB8104 + D_00DB8114 + 13) * 36 + (int)D_00916E20), 7, 0);
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 333, 0, 144, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.0f);
            break;
        case 2:
        case 3:
            if (D_00DBB610 == 2) {
                local_20e = -0x7fbfdf60;
            } else {
                local_20e = -0x7f1f8000;
            }
            func_006EBCC3(10, 13, "#HECKING", 7, 0x3dcccccd);
            if (!D_00DB8900) {
                func_006ED506(203, 255, (D_00DBB60C + 1) * 13, 17, local_20e, 0x3dcccccd);
            }
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 187, 240, 233, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.101f);
            break;
        case 4:
            local_18p = func_006EB662(D_00916F1C);
            func_006EBCC3(320 - (local_18p + 27) / 2 + 13, 253, D_00916F1C, 7, 0x3dcccccd);
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 320 - (local_18p + 27) / 2, 240, local_18p + 16, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.101f);
        }
        if (D_00DBB608) {
            func_006EBCC3(503, 13, D_009107A0, 7, 0);
            func_006DDEE0((P_00DC5CF8 *)D_009107D8, 0.1f);
        }
        func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 0, 0, 640, 51);
        func_006DDEE0((P_00DC5CF8 *)(int)local_Ck, 0.2f);
    } else {
        if (!D_00DBB608) {
            func_006BFEC7(D_00DB27F8);
        } else if (!D_00DB80BC) {
            if (!func_00718D70(-15)) {
                D_00DB80BC = 1;
            }
        } else {
            if (D_00DB80BC == 2 && func_00718D70(15) == 255) {
                D_00DB80BC = -1;
            }
        }
        local_2Ck = 0;
        if ((!func_006BF9C8() || (D_00DBB608 && D_00DB80BC == 1)) && (!func_006BAB30() && D_00DB80B0)) {
            D_00DB80B0--;
        }
        func_006EB650(128);
        switch (D_00DBB610) {
        case 0:
            func_006E6F3D(D_00910788 + D_00DB80C8 * 43 + (-13), D_0091078A + D_00DB80CC * 13 + 7, 0x3e4ccccd);
            func_006F0CEA(10, 7, "3ELECT", 7, 0x3e4ccccd);
            local_30k = 0;
            local_1Ce = local_30k;
            for (local_10o = 0; local_10o < 10; local_10o++) {
                func_006F0CEA(D_00910788 + local_1Ce + 10, D_0091078A + local_30k + 6, (char *)(local_10o * 12 + (int)"3AVE"), D_00DC8BD0[local_10o].f00 - 1 ? 0 : 7, 0x3e570a3d);
                local_1Ce = local_1Ce + func_006F0718((char *)(local_10o * 12 + (int)"3AVE")) + 9;
                if (local_10o == 4) {
                    local_1Ce = 0;
                    local_30k = 13;
                }
            }
            func_006E3FDD((P_00DC5CF8 *)&D_00910788, 0.211f);
            break;
        case 7:
            func_006E6F3D(D_00910798 + 18, D_0091079A + D_00DB8254 * 13 + 23, 0);
            func_006F0CEA(D_00910798 + 9, D_0091079A + 7, "!RE", 7, 0x3dcccccd);
            func_006F0CEA(D_00910798 + 40, D_0091079A + 21, D_009172E8, 7, 0x3dcccccd);
            func_006F0CEA(D_00910798 + 40, D_0091079A + 33, D_0091730C, 7, 0x3dcccccd);
            func_006E3FDD((P_00DC5CF8 *)&D_00910798, 0.1f);
        case 1:
            if (!D_00DC8BD0[0].f00 || !D_00DC8BD3) {
                D_00DBB610 = 0;
                break;
            }
            func_006F3B5E(0, 26, 320, 206);
            if (D_00DBB610 == 7) {
                if (arg0 & 2) {
                    func_006E6F3D(4, D_00DB8104 * 69 + 60, 0);
                }
            } else {
                func_006E6F3D(4, D_00DB8104 * 69 + 60, 0);
            }
            local_28f = (D_00DB8130 != 0) + 3;
            for (local_14a = 0; local_14a < local_28f; local_14a++) {
                if (D_00DB271C & 1 << local_14a + D_00DB8114) {
                    func_006DDDF3();
                    func_00716CAE(0, local_14a * 69 + D_00DB8124 * 8 + 26, local_14a + D_00DB8114);
                    func_006DDE29();
                } else {
                    func_006F0CEA(42, local_14a * 69 + D_00DB8124 * 8 + 47, D_00916F40, 6, 0x3ecccccd);
                    func_006DDDB8((S_006DDDB8_8 *)(int)local_Ck, (S_006DDDB8_C *)(D_00DB80B8 + 16));
                    func_006DDD91((S_006DDD91_8 *)(int)local_Ck, 0, local_14a * 69 + D_00DB8124 * 8 + 26);
                    func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.4f);
                }
            }
            func_006EB650(128);
            func_006C39D5();
            func_006F3CA6();
            func_006F0CEA(5, 7, "3ELECT", 7, 0);
            func_006F0CEA(184, 7, D_00916F64, 6, 0);
            func_006F0CEA(func_006F0718(D_00916F64) + 186, 7, (char *)((D_00DB8104 + D_00DB8114 + 13) * 36 + (int)D_00916E20), 7, 0);
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 179, 0, 67, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.0f);
            break;
        case 2:
        case 3:
            if (D_00DBB610 == 2) {
                local_20e = -0x7fbfdf60;
            } else {
                local_20e = -0x7f1f8000;
            }
            func_006F0CEA(5, 7, "#HECKING", 7, 0x3dcccccd);
            if (!D_00DB8900) {
                func_006F261D(102, 128, (D_00DBB60C + 1) * 7, 9, local_20e, 0x3dcccccd);
            }
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 94, 120, 117, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.101f);
            break;
        case 4:
            local_18p = func_006F0718(D_00916F1C);
            func_006F0CEA(160 - (local_18p + 14) / 2 + 7, 127, D_00916F1C, 7, 0x3dcccccd);
            func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 160 - (local_18p + 14) / 2, 120, local_18p + 8, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.101f);
        }
        if (D_00DBB608) {
            func_006EB650(128);
            func_006F0CEA(260, 7, D_009107A0, 7, 0);
            func_006E3FDD((P_00DC5CF8 *)D_009107E0, 0.1f);
        }
        func_006DDD61((S_006DDD61_8 *)(int)local_Ck, 0, 0, 320, 26);
        func_006E3FDD((P_00DC5CF8 *)(int)local_Ck, 0.2f);
    }
    if (((!D_00DBB608 && !func_006BF9C8()) || (D_00DBB608 && D_00DB80BC == 1)) && !func_006BAB30()) {
        switch (D_00DBB610) {
        case 0:
            if (func_0041AAE4(32)) {
                if (D_00DC8BD0[D_00DB80CC * 5 + D_00DB80C8].f00) {
                    func_0073B9CA(1);
                    D_00DBB60C = 0;
                    D_00DB82F8 = D_00DBB60C;
                    local_4i = func_0071727C(1, D_00DB80CC * 5 + D_00DB80C8);
                    if (local_4i == 1) {
                        D_00DBB610 = 2;
                        D_00DB8900 = 1;
                        D_00DB80B4 = 60;
                        func_006EAEF0((S_006EAEF0_8 *)D_00DB8100, 0, 0, 1, 3, 0, 0, 1, 15, 0, 0, 0, 0, 0, 1);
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
                    if (!D_00DB80B0) {
                        func_006BAB3C(".O", 7);
                    } else {
                        func_006BAB3C(".O", 7);
                    }
                }
                local_2Ck = 1;
            } else {
                func_006EAF72((S_006EAF72_8 *)&D_00DB80C8);
                if (D_00DBB608) {
                    if (func_0041AAE4(64)) {
                        func_0073B9CA(4);
                        D_00DB80BC = 2;
                        if (func_006C3DB2()) {
                            func_006C3DC9(0);
                        }
                    }
                } else {
                    if (func_0041AAE4(64)) {
                        func_0073B9CA(4);
                        func_006F4F57();
                        func_006F4CE0();
                        func_006BF9D2(5, 0);
                        func_006BCCAE(0);
                        local_2Ck = 1;
                    }
                }
            }
            break;
        case 1:
            local_24g = D_00DB8124;
            func_007163A2((S_007163A2_8 *)D_00DB8100);
            if (!D_00DB8124 && !local_24g) {
                if (func_0041AAE4(32)) {
                    D_00DBB610 = 7;
                    func_006EAEF0((S_006EAEF0_8 *)D_00DB8250, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 0, 0, 0, 0);
                    func_0073B9CA(1);
                } else {
                    if (func_0041AAE4(64)) {
                        func_0073B9CA(4);
                        func_007170EF();
                        D_00DBB610 = 0;
                    }
                }
            }
            break;
        case 2:
            if (D_00DB80B4) {
                if (D_00DB80B4) {
                    D_00DB80B4--;
                }
            } else if (D_00DB8900) {
                D_00DB80B4 = 0;
                D_00DB8900 = D_00DB80B4;
            } else {
                if (D_00DB271C & 1 << D_00DBB60C) {
                    local_24g = func_00716906(D_00DB80CC, D_00DBB60C);
                } else {
                    local_24g = 0;
                }
                D_00DBB60C++;
                if (local_24g) {
                    D_00DBB610 = 0;
                    func_006BAB3C(D_00917658, 2);
                }
                if (D_00DBB60C == 15) {
                    D_00DBB60C = 14;
                    D_00DBB610 = 3;
                    D_00DB80B4 = 10;
                    func_0073B9CA(2);
                }
            }
            break;
        case 3:
            if (!D_00DB80B4) {
                D_00DBB610 = 1;
            }
            D_00DB80B4--;
            break;
        case 4:
            if (D_00DB80B4) {
                D_00DB80B4--;
            } else {
                D_00DBB610 = 1;
                local_24g = func_006F4D2D(D_00DB8104 + D_00DB8114 | (D_00DB80CC * 5 + D_00DB80C8) * 16);
                if (!local_24g) {
                    func_0073B9CA(208);
                    func_006BAB3C(D_00917210, 7);
                    D_00DB271C |= 1 << D_00DB8104 + D_00DB8114;
                } else {
                    func_0073B9CA(3);
                    func_006BAB3C(".OT", 7);
                }
            }
            break;
        case 7:
            if (func_0041AAE4(32)) {
                switch (D_00DB8254) {
                case 0:
                    func_0073B9CA(1);
                    D_00DBB610 = 4;
                    D_00DB80B4 = 10;
                    break;
                case 1:
                    func_0073B9CA(4);
                    D_00DBB610 = 1;
                }
            } else {
                if (func_0041AAE4(64)) {
                    D_00DBB610 = 1;
                    func_0073B9CA(4);
                } else {
                    func_006EAF72((S_006EAF72_8 *)D_00DB8250);
                }
            }
        }
    }
}

/* @draft 0x006F616A ff7 func_006F616A */
int func_006F616A(void)
{
    if (!D_00DBB6FC) {
        D_00DB80BC = 0;
        D_00DB80C0 = D_00DB80BC;
        func_006F4EB6(1);
        D_00DB82FC = 0;
        D_00DB27F8 = 10;
        func_0041B048(200, 50);
        D_00DB28CC = 1;
        D_00DBB6FC = D_00DB28CC;
    }
    if (D_00DB28F4 != 1) {
        func_006BABBD();
    } else {
        func_006BAF2D();
    }
    func_006F4F70(D_00DB80C0);
    if (D_00DB80BC == -1) {
        D_00DB28CC = 0;
        D_00DBB6FC = D_00DB28CC;
    }
    D_00DB82FC ^= 1;
    D_00DB80C0++;
    if (D_00DBB6FC != 1) {
        func_006F4F57();
        D_00DB28DC = 1;
    }
    return 0;
}
