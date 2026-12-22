#include "game.h"

/* @draft 0x00706E10 ff7 func_00706E10 */
void func_00706E10(void)
{
    S_00706E10_mC *local_Cb;
    int local_8;
    int local_4i;

    if (D_00DB28F4 != 1) {
        D_00DC2C78 = (P_00DC5CF8 *)D_009127C8;
    } else {
        D_00DC2C78 = (P_00DC5CF8 *)D_009127F8;
    }
    func_006EAEF0((S_006EAEF0_8 *)D_00DC2C80, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)D_00DC2CB8, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)&D_00DC2CF0, 0, 0, 3, 7, 0, 0, 3, 18, 0, 0, 2, 0, 0, 1);
    func_006EAEF0((S_006EAEF0_8 *)&D_00DC2D28, 0, 0, 2, 7, 0, 0, 2, 8, 0, 0, 2, 0, 0, 1);
    func_006EAEF0((S_006EAEF0_8 *)&D_00DC2D60, 0, 0, 2, 7, 0, 0, 2, 12, 0, 0, 2, 0, 0, 1);
    D_009127C0 = 0;
    D_00DC2DD0 = D_00DB2870;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        local_Cb = (S_00706E10_mC *)(local_4i * 0x440 + (int)D_00DABB88);
        for (local_8 = 0; local_8 < 56; local_8++) {
            if (local_Cb[local_8].f00 != 255 && (local_Cb[local_8].f02 && (!(local_Cb[local_8].f05 & 4) || !(local_Cb[local_8].f05 & 8)))) {
                local_Cb[local_8].f02 = 0;
            }
        }
    }
}

/* @draft 0x00706FBA ff7 func_00706FBA */
void func_00706FBA(int arg0)
{
    int local_38j;
    int local_34h;
    S_00706FBA_m30 *local_30i;
    int local_2Ci;
    int local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int local_18a;
    int local_14n;
    int local_10o[2];
    int local_8h;
    int local_4i;

    if (D_00DB28F4 != 1) {
        if (D_009127C0) {
            func_006EBCC3(D_00DC2C78->f28 + 32, D_00DC2C78->f2A + 13, (char *)(D_00DC2C84 * 20 + (int)D_009126A8), 7, 0);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2C78 + 40), 0.01f);
        } else {
            func_006BFA66(D_00DB27F8);
        }
        switch ((u32)D_009127C0) {
        case 0:
            func_006E1578(D_00DC2C78->f18 - 26, D_00DC2C78->f1A + D_00DC2C84 * 34 + 19, 0x3dcccccd);
            func_006EBCC3(D_00DC2C78->f18 + 32, D_00DC2C78->f1A + 13, D_009126A8, 7, 0x3dced917);
            if (D_00DB1F0F & 1) {
                func_006EBCC3(D_00DC2C78->f18 + 32, D_00DC2C78->f1A + 47, D_009126BC, 7, 0x3dced917);
            }
            if (D_00DB1F0F & 2) {
                func_006EBCC3(D_00DC2C78->f18 + 32, D_00DC2C78->f1A + 81, D_009126D0, 7, 0x3dced917);
            }
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2C78 + 24), 0.111f);
            break;
        case 1:
        case 2:
            local_30i = (S_00706FBA_m30 *)(D_00DC2DD0 * 0x440 + (int)D_00DABB88);
            local_34h = D_00DC2CF0 + D_00DC2CF4 * 3 + D_00DC2D04 * 3;
            if (D_009127C0 == 1) {
                local_38j = 167;
                local_4i = 107;
                if (D_00DC2C7C) {
                    func_006E1578(local_38j, local_4i + arg0 % 3 * 120 + 60, 0);
                } else {
                    func_006E1578(local_38j, local_4i + D_00DC2CBC * 120 + 60, 0);
                }
                for (local_18a = 0; local_18a < 3; local_18a++) {
                    if (D_00DB1818[local_18a] != 255) {
                        func_006BC462(local_38j + 128, local_4i + local_18a * 120 + 11, local_18a, 0x3c24052d);
                        func_006DCE1B(local_38j + 35, local_4i + local_18a * 120 + 11, local_18a, 0x3c24052d);
                    }
                }
                local_2Ci = func_006EB662((char *)func_004195AC(0, local_30i[local_34h].f00, 8));
                func_006EBCC3(local_38j + 228 - local_2Ci / 2, local_4i - 30, (char *)func_004195AC(0, local_30i[local_34h].f00, 8), 7, 0);
                func_006DDD61((S_006DDD61_8 *)(int)local_10o, local_38j + 154, local_4i - 43, 154, 51);
                func_006DDEE0((P_00DC5CF8 *)(int)local_10o, 0.0f);
                func_006DDD61((S_006DDD61_8 *)(int)local_10o, local_38j, local_4i, 293, 366);
                func_006DDEE0((P_00DC5CF8 *)(int)local_10o, 0.1f);
                if (arg0 & 2) {
                    func_006E1578(D_00DC2C78->f10 + D_00DC2CF0 * 21 * 8 + 20, D_00DC2C78->f12 + D_00DC2CF4 * 36 + 24, 0x3de353f8);
                }
            } else {
                func_006E1578(D_00DC2C78->f10 + D_00DC2CF0 * 21 * 8 + 20, D_00DC2C78->f12 + D_00DC2CF4 * 36 + 24, 0);
            }
            if (local_30i[local_34h].f00 != 255) {
                func_006EBCC3(27, D_00DC2C78->f0A + 13, (char *)func_004195AC(0, local_30i[local_34h].f00, 0), 7, 0x3e4ccccd);
            }
            func_006EBCC3(D_00DC2C78->f00 + 227, D_00DC2C78->f02 + 21, D_009126E4, 5, 0x3dced917);
            local_14n = 0;
            if (local_30i[local_34h].f00 != 255) {
                for (local_18a = 0; local_18a < 8; local_18a++) {
                    switch (local_18a) {
                    case 0:
                        if (local_30i[local_34h].f02) {
                            local_8h = 7;
                        } else {
                            local_8h = 0;
                        }
                        break;
                    case 1:
                        if (local_30i[local_34h].f04) {
                            local_8h = 7;
                        } else {
                            local_8h = 0;
                        }
                        break;
                    default:
                        if (local_18a == 7) {
                            if (local_30i[local_34h].f07 >> 5 & 7) {
                                local_8h = 7;
                            } else {
                                local_8h = 0;
                            }
                        } else if (local_30i[local_34h].f07 & 1 << local_18a - 2) {
                            local_8h = 7;
                        } else {
                            local_8h = 0;
                        }
                    }
                    if (local_8h) {
                        func_006EBCC3(D_00DC2C78->f00 + local_14n / 4 * 120 + 248, D_00DC2C78->f02 + (local_14n & 3) * 26 + 45, (char *)((local_18a + 4) * 20 + (int)D_009126A8), 7, 0x3e4ccccd);
                        if (!local_18a) {
                            func_006EF8F4(D_00DC2C78->f00 + local_14n / 4 * 120 + 307, D_00DC2C78->f02 + (local_14n & 3) * 26 + 48, local_30i[local_34h].f02, 3, 7, 0x3e4ccccd);
                            func_006EDDBB(D_00DC2C78->f00 + local_14n / 4 * 120 + 344, D_00DC2C78->f02 + (local_14n & 3) * 26 + 48, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (local_18a == 1) {
                            func_006EF8F4(D_00DC2C78->f00 + local_14n / 4 * 120 + 307, D_00DC2C78->f02 + (local_14n & 3) * 26 + 48, local_30i[local_34h].f04, 3, 7, 0x3e4ccccd);
                            func_006EDDBB(D_00DC2C78->f00 + local_14n / 4 * 120 + 344, D_00DC2C78->f02 + (local_14n & 3) * 26 + 48, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (local_18a == 7) {
                            func_006EF8F4(D_00DC2C78->f00 + local_14n / 4 * 120 + 315, D_00DC2C78->f02 + (local_14n & 3) * 26 + 48, local_30i[local_34h].f07 >> 5 & 7, 3, 7, 0x3e4ccccd);
                        }
                        local_14n++;
                    }
                }
                if (!local_14n) {
                    func_006EBCC3(D_00DC2C78->f00 + 257, D_00DC2C78->f02 + 56, D_00912798, 7, 0x3dced917);
                }
            }
            func_006EDDBB(D_00DC2C78->f20 + 27, D_00DC2C78->f22 + 13, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (local_30i[local_34h].f00 != 255) {
                func_006EFDFF(D_00DC2C78->f20 + 40, D_00DC2C78->f22 + 77, local_30i[local_34h].f01, 3, 7, 0);
            }
            D_00DC2C68 = 7;
            D_00DC2C6A = 18;
            D_00DC2C6C = D_00DC2D04;
            D_00DC2C6E = 618;
            D_00DC2C70 = D_00DC2C78->f12 + 9;
            D_00DC2C72 = 17;
            D_00DC2C74 = D_00DC2C78->f16 - 15;
            func_006ED430((S_006ED430_8 *)&D_00DC2C68, 0);
            func_006F02EA(0, D_00DC2C78->f12 + 9, 640, D_00DC2C78->f16 - 15);
            if (D_00DC2D20) {
                local_28 = 8;
            } else {
                local_28 = 7;
            }
            for (local_24e = 0; local_24e < local_28; local_24e++) {
                for (local_20b = 0; local_20b < 3; local_20b++) {
                    switch ((u32)local_30i[local_20b + D_00DC2D04 * 3 + local_24e * 3].f00) {
                    case 0:
                    case 1:
                    case 2:
                    case 7:
                    case 8:
                    case 51:
                        local_8h = 7;
                        break;
                    default:
                        local_8h = 0;
                    }
                    if (local_30i[local_20b + D_00DC2D04 * 3 + local_24e * 3].f00 != 255) {
                        func_006EBCC3(local_20b * 21 * 8 + 77, D_00DC2C78->f12 + 17 + local_24e * 36 + D_00DC2D14 * 9, (char *)func_004195AC(0, local_30i[local_20b + local_24e * 3 + D_00DC2D04 * 3].f00, 8), local_8h, 0x3e4ccccd);
                    }
                }
            }
            func_006F0502();
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2C78 + 32), 0.1f);
            break;
        case 3:
            func_006E1578(D_00DC2C78->f10 + D_00DC2D28 * 309, D_00DC2C78->f12 + D_00DC2D2C * 36 + 24, 0);
            local_30i = (S_00706FBA_m30 *)(D_00DC2DD0 * 0x440 + (int)D_00DABD48);
            local_34h = D_00DC2D2C * 2 + D_00DC2D28 + D_00DC2D3C * 2;
            if (local_30i[local_34h].f00 != 255) {
                func_006EBCC3(27, D_00DC2C78->f0A + 13, (char *)func_004195AC(1, local_34h, 0), 7, 0x3e4ccccd);
            }
            func_006EBCC3(D_00DC2C78->f00 + 227, D_00DC2C78->f02 + 21, D_009126E4, 5, 0x3dced917);
            local_14n = 0;
            if (local_30i[local_34h].f00 != 255) {
                for (local_18a = 0; local_18a < 8; local_18a++) {
                    switch (local_18a) {
                    case 0:
                        local_8h = 0;
                        break;
                    case 1:
                        if (local_30i[local_34h].f04) {
                            local_8h = 7;
                        } else {
                            local_8h = 0;
                        }
                        break;
                    default:
                        if (local_18a == 7) {
                            if (local_30i[local_34h].f07 >> 5 & 7) {
                                local_8h = 7;
                            } else {
                                local_8h = 0;
                            }
                        } else if (local_30i[local_34h].f07 & 1 << local_18a - 2) {
                            local_8h = 7;
                        } else {
                            local_8h = 0;
                        }
                    }
                    if (local_8h && local_18a) {
                        func_006EBCC3(D_00DC2C78->f00 + local_14n / 4 * 120 + 248, D_00DC2C78->f02 + (local_14n & 3) * 26 + 45, (char *)((local_18a + 4) * 20 + (int)D_009126A8), 7, 0x3e4ccccd);
                        if (!local_18a) {
                            func_006EF8F4(D_00DC2C78->f00 + local_14n / 4 * 120 + 307, D_00DC2C78->f02 + (local_14n & 3) * 26 + 48, local_30i[local_34h].f02, 3, 7, 0x3e4ccccd);
                            func_006EDDBB(D_00DC2C78->f00 + local_14n / 4 * 0x1fb8 + 344, D_00DC2C78->f02 + (local_14n & 3) * 26 + 48, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (local_18a == 1) {
                            func_006EF8F4(D_00DC2C78->f00 + local_14n / 4 * 120 + 307, D_00DC2C78->f02 + (local_14n & 3) * 26 + 48, local_30i[local_34h].f04, 3, 7, 0x3e4ccccd);
                            func_006EDDBB(D_00DC2C78->f00 + local_14n / 4 * 120 + 344, D_00DC2C78->f02 + (local_14n & 3) * 26 + 48, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (local_18a == 7) {
                            func_006EF8F4(D_00DC2C78->f00 + local_14n / 4 * 120 + 315, D_00DC2C78->f02 + (local_14n & 3) * 26 + 48, local_30i[local_34h].f07 >> 5 & 7, 3, 7, 0x3e4ccccd);
                        }
                        local_14n++;
                    }
                }
                if (!local_14n) {
                    func_006EBCC3(D_00DC2C78->f00 + 246, D_00DC2C78->f02 + 56, D_00912798, 7, 0x3dced917);
                }
            }
            func_006EDDBB(D_00DC2C78->f20 + 27, D_00DC2C78->f22 + 13, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (local_30i[local_34h].f00 != 255) {
                func_006EFDFF(D_00DC2C78->f20 + 38, D_00DC2C78->f22 + 77, local_30i[local_34h].f01, 3, 7, 0x3dced917);
            }
            D_00DC2C68 = 7;
            D_00DC2C6A = 8;
            D_00DC2C6C = D_00DC2D3C;
            D_00DC2C6E = 618;
            D_00DC2C70 = D_00DC2C78->f12 + 9;
            D_00DC2C72 = 17;
            D_00DC2C74 = D_00DC2C78->f16 - 15;
            func_006ED430((S_006ED430_8 *)&D_00DC2C68, 0);
            func_006F02EA(0, D_00DC2C78->f12 + 9, 640, D_00DC2C78->f16 - 15);
            if (D_00DC2D58) {
                local_28 = 8;
            } else {
                local_28 = 7;
            }
            for (local_24e = 0; local_24e < local_28; local_24e++) {
                for (local_20b = 0; local_20b < 2; local_20b++) {
                    if (local_30i[local_24e * 2 + local_20b + D_00DC2D3C * 2].f00 != 255) {
                        func_006EBCC3(local_20b * 620 / 2 + 47, D_00DC2C78->f12 + 17 + local_24e * 36 + D_00DC2D4C * 9, (char *)func_004195AC(1, local_30i[local_24e * 2 + local_20b + D_00DC2D3C * 2].f00, 8), 7, 0x3dced917);
                    }
                }
            }
            func_006F0502();
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2C78 + 32), 0.1f);
            break;
        case 4:
            func_006E1578(D_00DC2C78->f10 + D_00DC2D60 * 309, D_00DC2C78->f12 + D_00DC2D64 * 36 + 24, 0);
            local_30i = (S_00706FBA_m30 *)(D_00DC2DD0 * 0x440 + (int)D_00DABDC8);
            local_34h = D_00DC2D64 * 2 + D_00DC2D60 + D_00DC2D74 * 2;
            if (local_30i[local_34h].f00 != 255) {
                func_006EBCC3(27, D_00DC2C78->f0A + 13, (char *)func_004195AC(2, local_34h, 0), 7, 0x3e4ccccd);
            }
            func_006EBCC3(D_00DC2C78->f00 + 237, D_00DC2C78->f02 + 26, D_009126E4, 5, 0x3dced917);
            if (local_30i[local_34h].f00 != 255) {
                func_006EBCC3(D_00DC2C78->f00 + 257, D_00DC2C78->f02 + 56, D_00912798, 7, 0x3dced917);
            }
            func_006EDDBB(D_00DC2C78->f20 + 27, D_00DC2C78->f22 + 13, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (local_30i[local_34h].f00 != 255) {
                func_006EFDFF(D_00DC2C78->f20 + 40, D_00DC2C78->f22 + 77, local_30i[local_34h].f01, 3, 7, 0x3dced917);
            }
            D_00DC2C68 = 7;
            D_00DC2C6A = 12;
            D_00DC2C6C = D_00DC2D74;
            D_00DC2C6E = 618;
            D_00DC2C70 = D_00DC2C78->f12 + 9;
            D_00DC2C72 = 17;
            D_00DC2C74 = D_00DC2C78->f16 - 15;
            func_006ED430((S_006ED430_8 *)&D_00DC2C68, 0);
            func_006F02EA(0, D_00DC2C78->f12 + 9, 640, D_00DC2C78->f16 - 15);
            if (D_00DC2D90) {
                local_28 = 8;
            } else {
                local_28 = 7;
            }
            for (local_24e = 0; local_24e < local_28; local_24e++) {
                for (local_20b = 0; local_20b < 2; local_20b++) {
                    if (local_30i[local_24e * 2 + local_20b + D_00DC2D74 * 2].f00 != 255) {
                        func_006EBCC3(local_20b * 618 / 2 + 47, D_00DC2C78->f12 + 17 + local_24e * 36 + D_00DC2D84 * 9, (char *)func_004195AC(2, local_30i[local_24e * 2 + local_20b + D_00DC2D74 * 2].f00, 8), 7, 0x3dced917);
                    }
                }
            }
            func_006F0502();
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2C78 + 32), 0.1f);
        }
        func_0070A78A();
        func_006DDEE0(D_00DC2C78, 0.3f);
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2C78 + 8), 0.305f);
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2C78 + 16), 0.4f);
    } else {
        if (D_009127C0) {
            func_006F0CEA(D_00DC2C78->f28 + 16, D_00DC2C78->f2A + 7, (char *)(D_00DC2C84 * 20 + (int)D_009126A8), 7, 0);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2C78 + 40), 0.01f);
        } else {
            func_006BFEC7(D_00DB27F8);
        }
        switch ((u32)D_009127C0) {
        case 0:
            func_006E6F3D(D_00DC2C78->f18 - 13, D_00DC2C78->f1A + D_00DC2C84 * 17 + 10, 0x3dcccccd);
            func_006F0CEA(D_00DC2C78->f18 + 16, D_00DC2C78->f1A + 7, D_009126A8, 7, 0x3dced917);
            if (D_00DB1F0F & 1) {
                func_006F0CEA(D_00DC2C78->f18 + 16, D_00DC2C78->f1A + 24, D_009126BC, 7, 0x3dced917);
            }
            if (D_00DB1F0F & 2) {
                func_006F0CEA(D_00DC2C78->f18 + 16, D_00DC2C78->f1A + 41, D_009126D0, 7, 0x3dced917);
            }
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2C78 + 24), 0.111f);
            break;
        case 1:
        case 2:
            local_30i = (S_00706FBA_m30 *)(D_00DC2DD0 * 0x440 + (int)D_00DABB88);
            local_34h = D_00DC2CF0 + D_00DC2CF4 * 3 + D_00DC2D04 * 3;
            if (D_009127C0 == 1) {
                local_38j = 84;
                local_4i = 54;
                if (D_00DC2C7C) {
                    func_006E6F3D(local_38j, local_4i + arg0 % 3 * 60 + 30, 0);
                } else {
                    func_006E6F3D(local_38j, local_4i + D_00DC2CBC * 60 + 30, 0);
                }
                for (local_18a = 0; local_18a < 3; local_18a++) {
                    if (D_00DB1818[local_18a] != 255) {
                        func_006BC888(local_38j + 64, local_4i + local_18a * 60 + 6, local_18a, 0x3c24052d);
                        func_006E308E(local_38j + 18, local_4i + local_18a * 60 + 6, local_18a, 0x3c24052d);
                    }
                }
                local_2Ci = func_006F0718((char *)func_004195AC(0, local_30i[local_34h].f00, 8));
                func_006F0CEA(local_38j + 114 - local_2Ci / 2, local_4i - 15, (char *)func_004195AC(0, local_30i[local_34h].f00, 8), 7, 0);
                func_006DDD61((S_006DDD61_8 *)(int)local_10o, local_38j + 77, local_4i - 22, 77, 26);
                func_006E3FDD((P_00DC5CF8 *)(int)local_10o, 0.0f);
                func_006DDD61((S_006DDD61_8 *)(int)local_10o, local_38j, local_4i, 146, 183);
                func_006E3FDD((P_00DC5CF8 *)(int)local_10o, 0.1f);
                if (arg0 & 2) {
                    func_006E6F3D(D_00DC2C78->f10 + D_00DC2CF0 * 11 * 8 + 10, D_00DC2C78->f12 + D_00DC2CF4 * 18 + 12, 0x3de353f8);
                }
            } else {
                func_006E6F3D(D_00DC2C78->f10 + D_00DC2CF0 * 11 * 8 + 10, D_00DC2C78->f12 + D_00DC2CF4 * 18 + 12, 0);
            }
            if (local_30i[local_34h].f00 != 255) {
                func_006F0CEA(14, D_00DC2C78->f0A + 7, (char *)func_004195AC(0, local_30i[local_34h].f00, 0), 7, 0x3e4ccccd);
            }
            func_006F0CEA(D_00DC2C78->f00 + 114, D_00DC2C78->f02 + 11, D_009126E4, 5, 0x3dced917);
            local_14n = 0;
            if (local_30i[local_34h].f00 != 255) {
                for (local_18a = 0; local_18a < 8; local_18a++) {
                    switch (local_18a) {
                    case 0:
                        if (local_30i[local_34h].f02) {
                            local_8h = 7;
                        } else {
                            local_8h = 0;
                        }
                        break;
                    case 1:
                        if (local_30i[local_34h].f04) {
                            local_8h = 7;
                        } else {
                            local_8h = 0;
                        }
                        break;
                    default:
                        if (local_18a == 7) {
                            if (local_30i[local_34h].f07 >> 5 & 7) {
                                local_8h = 7;
                            } else {
                                local_8h = 0;
                            }
                        } else if (local_30i[local_34h].f07 & 1 << local_18a - 2) {
                            local_8h = 7;
                        } else {
                            local_8h = 0;
                        }
                    }
                    if (local_8h) {
                        func_006F0CEA(D_00DC2C78->f00 + local_14n / 4 * 60 + 124, D_00DC2C78->f02 + (local_14n & 3) * 13 + 23, (char *)((local_18a + 4) * 20 + (int)D_009126A8), 7, 0x3e4ccccd);
                        if (!local_18a) {
                            func_006F3116(D_00DC2C78->f00 + local_14n / 4 * 60 + 154, D_00DC2C78->f02 + (local_14n & 3) * 13 + 24, local_30i[local_34h].f02, 3, 7, 0x3e4ccccd);
                            func_006F2F00(D_00DC2C78->f00 + local_14n / 4 * 60 + 173, D_00DC2C78->f02 + (local_14n & 3) * 13 + 24, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (local_18a == 1) {
                            func_006F3116(D_00DC2C78->f00 + local_14n / 4 * 60 + 154, D_00DC2C78->f02 + (local_14n & 3) * 13 + 24, local_30i[local_34h].f04, 3, 7, 0x3e4ccccd);
                            func_006F2F00(D_00DC2C78->f00 + local_14n / 4 * 60 + 173, D_00DC2C78->f02 + (local_14n & 3) * 13 + 24, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (local_18a == 7) {
                            func_006F3116(D_00DC2C78->f00 + local_14n / 4 * 60 + 158, D_00DC2C78->f02 + (local_14n & 3) * 13 + 24, local_30i[local_34h].f07 >> 5 & 7, 3, 7, 0x3e4ccccd);
                        }
                        local_14n++;
                    }
                }
                if (!local_14n) {
                    func_006F0CEA(D_00DC2C78->f00 + 129, D_00DC2C78->f02 + 28, D_00912798, 7, 0x3dced917);
                }
            }
            func_006F2F00(D_00DC2C78->f20 + 14, D_00DC2C78->f22 + 7, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (local_30i[local_34h].f00 != 255) {
                func_006F3646(D_00DC2C78->f20 + 20, D_00DC2C78->f22 + 39, local_30i[local_34h].f01, 3, 7, 0);
            }
            D_00DC2C68 = 7;
            D_00DC2C6A = 18;
            D_00DC2C6C = D_00DC2D04;
            D_00DC2C6E = 309;
            D_00DC2C70 = D_00DC2C78->f12 + 5;
            D_00DC2C72 = 9;
            D_00DC2C74 = D_00DC2C78->f16 - 8;
            func_006F2547((S_006F2547_8 *)&D_00DC2C68, 0);
            func_006F3B5E(0, D_00DC2C78->f12 + 5, 320, D_00DC2C78->f16 - 8);
            if (D_00DC2D20) {
                local_28 = 8;
            } else {
                local_28 = 7;
            }
            for (local_24e = 0; local_24e < local_28; local_24e++) {
                for (local_20b = 0; local_20b < 3; local_20b++) {
                    switch ((u32)local_30i[local_20b + D_00DC2D04 * 3 + local_24e * 3].f00) {
                    case 0:
                    case 1:
                    case 2:
                    case 7:
                    case 8:
                    case 51:
                        local_8h = 7;
                        break;
                    default:
                        local_8h = 0;
                    }
                    if (local_30i[local_20b + D_00DC2D04 * 3 + local_24e * 3].f00 != 255) {
                        func_006F0CEA(local_20b * 11 * 8 + 39, D_00DC2C78->f12 + 9 + local_24e * 18 + D_00DC2D14 * 5, (char *)func_004195AC(0, local_30i[local_20b + local_24e * 3 + D_00DC2D04 * 3].f00, 8), local_8h, 0x3e4ccccd);
                    }
                }
            }
            func_006F3CA6();
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2C78 + 32), 0.1f);
            break;
        case 3:
            func_006E6F3D(D_00DC2C78->f10 + D_00DC2D28 * 154, D_00DC2C78->f12 + D_00DC2D2C * 18 + 12, 0);
            local_30i = (S_00706FBA_m30 *)(D_00DC2DD0 * 0x440 + (int)D_00DABD48);
            local_34h = D_00DC2D2C * 2 + D_00DC2D28 + D_00DC2D3C * 2;
            if (local_30i[local_34h].f00 != 255) {
                func_006F0CEA(14, D_00DC2C78->f0A + 7, (char *)func_004195AC(1, local_34h, 0), 7, 0x3e4ccccd);
            }
            func_006F0CEA(D_00DC2C78->f00 + 114, D_00DC2C78->f02 + 11, D_009126E4, 5, 0x3dced917);
            local_14n = 0;
            if (local_30i[local_34h].f00 != 255) {
                for (local_18a = 0; local_18a < 8; local_18a++) {
                    switch (local_18a) {
                    case 0:
                        local_8h = 0;
                        break;
                    case 1:
                        if (local_30i[local_34h].f04) {
                            local_8h = 7;
                        } else {
                            local_8h = 0;
                        }
                        break;
                    default:
                        if (local_18a == 7) {
                            if (local_30i[local_34h].f07 >> 5 & 7) {
                                local_8h = 7;
                            } else {
                                local_8h = 0;
                            }
                        } else if (local_30i[local_34h].f07 & 1 << local_18a - 2) {
                            local_8h = 7;
                        } else {
                            local_8h = 0;
                        }
                    }
                    if (local_8h && local_18a) {
                        func_006F0CEA(D_00DC2C78->f00 + local_14n / 4 * 60 + 124, D_00DC2C78->f02 + (local_14n & 3) * 13 + 23, (char *)((local_18a + 4) * 20 + (int)D_009126A8), 7, 0x3e4ccccd);
                        if (!local_18a) {
                            func_006F3116(D_00DC2C78->f00 + local_14n / 4 * 60 + 154, D_00DC2C78->f02 + (local_14n & 3) * 13 + 24, local_30i[local_34h].f02, 3, 7, 0x3e4ccccd);
                            func_006F2F00(D_00DC2C78->f00 + local_14n / 4 * 60 + 173, D_00DC2C78->f02 + (local_14n & 3) * 13 + 24, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (local_18a == 1) {
                            func_006F3116(D_00DC2C78->f00 + local_14n / 4 * 60 + 154, D_00DC2C78->f02 + (local_14n & 3) * 13 + 24, local_30i[local_34h].f04, 3, 7, 0x3e4ccccd);
                            func_006F2F00(D_00DC2C78->f00 + local_14n / 4 * 60 + 173, D_00DC2C78->f02 + (local_14n & 3) * 13 + 24, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (local_18a == 7) {
                            func_006F3116(D_00DC2C78->f00 + local_14n / 4 * 60 + 158, D_00DC2C78->f02 + (local_14n & 3) * 13 + 24, local_30i[local_34h].f07 >> 5 & 7, 3, 7, 0x3e4ccccd);
                        }
                        local_14n++;
                    }
                }
                if (!local_14n) {
                    func_006F0CEA(D_00DC2C78->f00 + 123, D_00DC2C78->f02 + 28, D_00912798, 7, 0x3dced917);
                }
            }
            func_006F2F00(D_00DC2C78->f20 + 14, D_00DC2C78->f22 + 7, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (local_30i[local_34h].f00 != 255) {
                func_006F3646(D_00DC2C78->f20 + 19, D_00DC2C78->f22 + 39, local_30i[local_34h].f01, 3, 7, 0x3dced917);
            }
            D_00DC2C68 = 7;
            D_00DC2C6A = 8;
            D_00DC2C6C = D_00DC2D3C;
            D_00DC2C6E = 309;
            D_00DC2C70 = D_00DC2C78->f12 + 5;
            D_00DC2C72 = 9;
            D_00DC2C74 = D_00DC2C78->f16 - 8;
            func_006F2547((S_006F2547_8 *)&D_00DC2C68, 0);
            func_006F3B5E(0, D_00DC2C78->f12 + 5, 320, D_00DC2C78->f16 - 8);
            if (D_00DC2D58) {
                local_28 = 8;
            } else {
                local_28 = 7;
            }
            for (local_24e = 0; local_24e < local_28; local_24e++) {
                for (local_20b = 0; local_20b < 2; local_20b++) {
                    if (local_30i[local_24e * 2 + local_20b + D_00DC2D3C * 2].f00 != 255) {
                        func_006F0CEA(local_20b * 310 / 2 + 24, D_00DC2C78->f12 + 9 + local_24e * 18 + D_00DC2D4C * 5, (char *)func_004195AC(1, local_30i[local_24e * 2 + local_20b + D_00DC2D3C * 2].f00, 8), 7, 0x3dced917);
                    }
                }
            }
            func_006F3CA6();
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2C78 + 32), 0.1f);
            break;
        case 4:
            func_006E6F3D(D_00DC2C78->f10 + D_00DC2D60 * 154, D_00DC2C78->f12 + D_00DC2D64 * 18 + 12, 0);
            local_30i = (S_00706FBA_m30 *)(D_00DC2DD0 * 0x440 + (int)D_00DABDC8);
            local_34h = D_00DC2D64 * 2 + D_00DC2D60 + D_00DC2D74 * 2;
            if (local_30i[local_34h].f00 != 255) {
                func_006F0CEA(14, D_00DC2C78->f0A + 7, (char *)func_004195AC(2, local_34h, 0), 7, 0x3e4ccccd);
            }
            func_006F0CEA(D_00DC2C78->f00 + 119, D_00DC2C78->f02 + 13, D_009126E4, 5, 0x3dced917);
            if (local_30i[local_34h].f00 != 255) {
                func_006F0CEA(D_00DC2C78->f00 + 129, D_00DC2C78->f02 + 28, D_00912798, 7, 0x3dced917);
            }
            func_006F2F00(D_00DC2C78->f20 + 14, D_00DC2C78->f22 + 7, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (local_30i[local_34h].f00 != 255) {
                func_006F3646(D_00DC2C78->f20 + 20, D_00DC2C78->f22 + 39, local_30i[local_34h].f01, 3, 7, 0x3dced917);
            }
            D_00DC2C68 = 7;
            D_00DC2C6A = 12;
            D_00DC2C6C = D_00DC2D74;
            D_00DC2C6E = 309;
            D_00DC2C70 = D_00DC2C78->f12 + 5;
            D_00DC2C72 = 9;
            D_00DC2C74 = D_00DC2C78->f16 - 8;
            func_006F2547((S_006F2547_8 *)&D_00DC2C68, 0);
            func_006F3B5E(0, D_00DC2C78->f12 + 5, 320, D_00DC2C78->f16 - 8);
            if (D_00DC2D90) {
                local_28 = 8;
            } else {
                local_28 = 7;
            }
            for (local_24e = 0; local_24e < local_28; local_24e++) {
                for (local_20b = 0; local_20b < 2; local_20b++) {
                    if (local_30i[local_24e * 2 + local_20b + D_00DC2D74 * 2].f00 != 255) {
                        func_006F0CEA(local_20b * 309 / 2 + 24, D_00DC2C78->f12 + 9 + local_24e * 18 + D_00DC2D84 * 5, (char *)func_004195AC(2, local_30i[local_24e * 2 + local_20b + D_00DC2D74 * 2].f00, 8), 7, 0x3dced917);
                    }
                }
            }
            func_006F3CA6();
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2C78 + 32), 0.1f);
        }
        func_0070A7BE();
        func_006E3FDD(D_00DC2C78, 0.3f);
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2C78 + 8), 0.305f);
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2C78 + 16), 0.4f);
    }
    func_006EAF72((S_006EAF72_8 *)(D_009127C0 * 56 + (int)D_00DC2C80));
    if (!func_006BF9C8()) {
        switch ((u32)D_009127C0) {
        case 0:
            if (func_0041AAE4(32)) {
                switch (D_00DC2C84) {
                case 1:
                    if (D_00DB1F0F & 1) {
                        D_009127C0 = D_00DC2C84 + 2;
                        func_0073B9CA(1);
                    } else {
                        func_0073B9CA(3);
                    }
                    break;
                case 2:
                    if (D_00DB1F0F & 2) {
                        D_009127C0 = D_00DC2C84 + 2;
                        func_0073B9CA(1);
                    } else {
                        func_0073B9CA(3);
                    }
                    break;
                default:
                    D_009127C0 = D_00DC2C84 + 2;
                    func_0073B9CA(1);
                }
            } else {
                if (func_006EB5B1(64)) {
                    func_0073B9CA(4);
                    func_006BF9D2(5, 0);
                    func_006BCCAE(0);
                } else {
                    if (func_006EB5B1(4)) {
                        func_0073B9CA(1);
                        do {
                            D_00DC2DD0--;
                            if (D_00DC2DD0 < 0) {
                                D_00DC2DD0 = 2;
                            }
                        } while (D_00DB1818[D_00DC2DD0] == 255);
                    } else {
                        if (func_006EB5B1(8)) {
                            func_0073B9CA(1);
                            do {
                                D_00DC2DD0++;
                                if (D_00DC2DD0 > 2) {
                                    D_00DC2DD0 = 0;
                                }
                            } while (D_00DB1818[D_00DC2DD0] == 255);
                        }
                    }
                }
            }
            break;
        case 1:
            local_34h = D_00DC2CF0 + D_00DC2CF4 * 3 + D_00DC2D04 * 3;
            local_30i = (S_00706FBA_m30 *)(D_00DC2DD0 * 0x440 + (int)D_00DABB88);
            if (func_0041AAE4(32)) {
                if (D_00DABA81[D_00DC2DD0].f13 >= local_30i[local_34h].f01) {
                    if (!D_00DC2C7C) {
                        if (D_00DB1818[D_00DC2CBC] == 255) {
                            func_0073B9CA(3);
                        } else {
                            switch ((u32)local_30i[local_34h].f00) {
                            case 0:
                                if (!func_0070A758(D_00DC2CBC) && D_00DABA81[D_00DC2CBC].f0F) {
                                    if (D_00DB1818[D_00DC2DD0] != 10) {
                                        func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                    }
                                    local_38j = (D_00DABA81[D_00DC2DD0].f0B + D_00DB1374[D_0090AFE8[D_00DB1818[D_00DC2DD0]]].f01) * 6;
                                    func_006C1C2A(D_00DC2CBC, local_38j + 110);
                                    func_0073B9CA(263);
                                } else {
                                    func_0073B9CA(3);
                                }
                                break;
                            case 1:
                                if (!func_0070A758(D_00DC2CBC) && D_00DABA81[D_00DC2CBC].f0F) {
                                    if (D_00DB1818[D_00DC2DD0] != 10) {
                                        func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                    }
                                    local_38j = (D_00DABA81[D_00DC2DD0].f0B + D_00DB1374[D_0090AFE8[D_00DB1818[D_00DC2DD0]]].f01) * 6;
                                    func_006C1C2A(D_00DC2CBC, local_38j + 660);
                                    func_0073B9CA(263);
                                } else {
                                    func_0073B9CA(3);
                                }
                                break;
                            case 2:
                                if (!func_0070A758(D_00DC2CBC) && D_00DABA81[D_00DC2CBC].f0F) {
                                    if (D_00DB1818[D_00DC2DD0] != 10) {
                                        func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                    }
                                    local_38j = (D_00DABA81[D_00DC2DD0].f0B + D_00DB1374[D_0090AFE8[D_00DB1818[D_00DC2DD0]]].f01) * 6;
                                    func_006C1C2A(D_00DC2CBC, local_38j + 0x6e0);
                                    func_0073B9CA(263);
                                } else {
                                    func_0073B9CA(3);
                                }
                                break;
                            case 51:
                                if (!func_0070A758(D_00DC2CBC) && D_00DABA81[D_00DC2CBC].f0F) {
                                    if (D_00DB1818[D_00DC2DD0] != 10) {
                                        func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                    }
                                    func_006C1C2A(D_00DC2CBC, 0x2710);
                                    func_0073B9CA(263);
                                } else {
                                    func_0073B9CA(3);
                                }
                                break;
                            case 7:
                                if (!D_00DABA81[D_00DC2CBC].f0F) {
                                    if (D_00DB1818[D_00DC2DD0] != 10) {
                                        func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                    }
                                    func_006C1C2A(D_00DC2CBC, D_00DABA81[D_00DC2CBC].f11 / 4);
                                    func_0073B9CA(263);
                                } else {
                                    func_0073B9CA(3);
                                }
                                break;
                            case 8:
                                if (!D_00DABA81[D_00DC2CBC].f0F) {
                                    if (D_00DB1818[D_00DC2DD0] != 10) {
                                        func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                    }
                                    func_006C1C2A(D_00DC2CBC, 0x2710);
                                    func_0073B9CA(263);
                                } else {
                                    func_0073B9CA(3);
                                }
                            }
                        }
                    } else {
                        switch ((u32)local_30i[local_34h].f00) {
                        case 0:
                            local_18a = 0;
                            for (local_1Cf = local_18a; local_18a < 3; local_18a++) {
                                if (D_00DB1818[local_18a] != 255 && !func_0070A758(local_18a)) {
                                    local_1Cf = 1;
                                }
                            }
                            if (local_1Cf) {
                                if (D_00DB1818[D_00DC2DD0] != 10) {
                                    func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                }
                                local_38j = (D_00DABA81[D_00DC2DD0].f0B + D_00DB1374[D_0090AFE8[D_00DB1818[D_00DC2DD0]]].f01) * 6;
                                for (local_18a = 0; local_18a < 3; local_18a++) {
                                    if (D_00DB1818[local_18a] != 255 && D_00DABA81[local_18a].f0F) {
                                        func_006C1C2A(local_18a, (local_38j * 2 + 220) / 3);
                                    }
                                }
                                func_0073B9CA(263);
                            } else {
                                func_0073B9CA(3);
                            }
                            break;
                        case 1:
                            local_18a = 0;
                            for (local_1Cf = local_18a; local_18a < 3; local_18a++) {
                                if (D_00DB1818[local_18a] != 255 && !func_0070A758(local_18a)) {
                                    local_1Cf = 1;
                                }
                            }
                            if (local_1Cf) {
                                if (D_00DB1818[D_00DC2DD0] != 10) {
                                    func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                }
                                local_38j = (D_00DABA81[D_00DC2DD0].f0B + D_00DB1374[D_0090AFE8[D_00DB1818[D_00DC2DD0]]].f01) * 6;
                                for (local_18a = 0; local_18a < 3; local_18a++) {
                                    if (D_00DB1818[local_18a] != 255 && D_00DABA81[local_18a].f0F) {
                                        func_006C1C2A(local_18a, (local_38j * 2 + 0x528) / 3);
                                    }
                                }
                                func_0073B9CA(263);
                            } else {
                                func_0073B9CA(3);
                            }
                            break;
                        case 2:
                            local_18a = 0;
                            for (local_1Cf = local_18a; local_18a < 3; local_18a++) {
                                if (D_00DB1818[local_18a] != 255 && !func_0070A758(local_18a)) {
                                    local_1Cf = 1;
                                }
                            }
                            if (local_1Cf) {
                                if (D_00DB1818[D_00DC2DD0] != 10) {
                                    func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                }
                                local_38j = (D_00DABA81[D_00DC2DD0].f0B + D_00DB1374[D_0090AFE8[D_00DB1818[D_00DC2DD0]]].f01) * 6;
                                for (local_18a = 0; local_18a < 3; local_18a++) {
                                    if (D_00DB1818[local_18a] != 255 && D_00DABA81[local_18a].f0F) {
                                        func_006C1C2A(local_18a, (local_38j * 2 + 0xdc0) / 3);
                                    }
                                }
                                func_0073B9CA(263);
                            } else {
                                func_0073B9CA(3);
                            }
                            break;
                        case 7:
                            local_18a = 0;
                            for (local_1Cf = local_18a; local_18a < 3; local_18a++) {
                                if (D_00DB1818[local_18a] != 255 && !D_00DABA81[local_18a].f0F) {
                                    local_1Cf = 1;
                                }
                            }
                            if (local_1Cf) {
                                if (D_00DB1818[D_00DC2DD0] != 10) {
                                    func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                }
                                for (local_18a = 0; local_18a < 3; local_18a++) {
                                    if (D_00DB1818[local_18a] != 255 && !D_00DABA81[local_18a].f0F) {
                                        func_006C1C2A(local_18a, D_00DABA81[D_00DC2CBC].f11 / 4 / 2);
                                    }
                                }
                                func_0073B9CA(263);
                            } else {
                                func_0073B9CA(3);
                            }
                            break;
                        case 8:
                            local_18a = 0;
                            for (local_1Cf = local_18a; local_18a < 3; local_18a++) {
                                if (D_00DB1818[local_18a] != 255 && !D_00DABA81[local_18a].f0F) {
                                    local_1Cf = 1;
                                }
                            }
                            if (local_1Cf) {
                                if (D_00DB1818[D_00DC2DD0] != 10) {
                                    func_006C1CE7(D_00DC2DD0, local_30i[local_34h].f01);
                                }
                                for (local_18a = 0; local_18a < 3; local_18a++) {
                                    if (D_00DB1818[local_18a] != 255 && !D_00DABA81[local_18a].f0F) {
                                        func_006C1C2A(local_18a, 0x1388);
                                    }
                                }
                                func_0073B9CA(263);
                            } else {
                                func_0073B9CA(3);
                            }
                        }
                    }
                } else {
                    func_006BAB3C(".OT", 7);
                    func_0073B9CA(3);
                }
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    D_009127C0 = 2;
                } else if (local_30i[local_34h].f02 && D_00999C90 & 0xa00c) {
                    func_0073B9CA(1);
                    D_00DC2C7C ^= 1;
                }
            }
            break;
        case 2:
            if (func_0041AAE4(32)) {
                local_34h = D_00DC2CF0 + D_00DC2CF4 * 3 + D_00DC2D04 * 3;
                local_30i = (S_00706FBA_m30 *)(D_00DC2DD0 * 0x440 + (int)D_00DABB88);
                if (local_30i[local_34h].f00 != 255 && D_00DABA81[D_00DC2DD0].f0F) {
                    switch ((u32)local_30i[local_34h].f00) {
                    case 0:
                    case 1:
                    case 2:
                    case 7:
                    case 8:
                    case 51:
                        D_00DC2C7C = 0;
                        func_0073B9CA(1);
                        D_009127C0 = 1;
                        break;
                    default:
                        func_0073B9CA(3);
                    }
                } else {
                    func_0073B9CA(3);
                }
            } else {
                if (func_006EB5B1(64)) {
                    D_009127C0 = 0;
                    func_0073B9CA(4);
                }
            }
            break;
        case 3:
            if (func_006EB5B1(64)) {
                D_009127C0 = 0;
                func_0073B9CA(4);
            }
            break;
        case 4:
            if (func_006EB5B1(64)) {
                D_009127C0 = 0;
                func_0073B9CA(4);
            }
        }
    }
    local_34h = D_00DC2CF0 + D_00DC2CF4 * 3 + D_00DC2D04 * 3;
    local_30i = (S_00706FBA_m30 *)(D_00DC2DD0 * 0x440 + (int)D_00DABB88);
}

/* @draft 0x0070A758 ff7 func_0070A758 */
int func_0070A758(int arg0)
{
    if (D_00DABA81[arg0].f11 == D_00DABA81[arg0].f0F) {
        return 1;
    }
    return 0;
}

/* @draft 0x0070A78A ff7 func_0070A78A */
void func_0070A78A(void)
{
    func_006BC462(103, 39, D_00DC2DD0, 0x3e4ccccd);
    func_006DCE1B(16, 39, D_00DC2DD0, 0x3dcccccd);
}

/* @draft 0x0070A7BE ff7 func_0070A7BE */
void func_0070A7BE(void)
{
    func_006BC888(52, 20, D_00DC2DD0, 0x3e4ccccd);
    func_006E308E(8, 20, D_00DC2DD0, 0x3dcccccd);
}
