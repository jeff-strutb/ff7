#include "game.h"

/* @draft 0x0073A5C0 ff7 func_0073A5C0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0073A5C0(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, int arg2)
{
    u32 local_30k;
    int local_2Cl[4];
    int local_1Cj;
    int local_18e;
    s16 local_14b[2];
    int local_10;
    int local_Ci;
    s16 local_8h[2];
    s16 local_4i;

    func_006648F0("initializing sound...\n");
    D_00DCFAE0 = 0;
    if (D_00DD1708) {
        func_006648F0(D_0095917C);
        return 1;
    }
    memset((char *)&D_00DD1708, 0, 0x6448);
    memset((char *)&D_00DD15D8[0], 0, 16);
    if (arg0) {
        strcpy((char *)&D_00DD7A40, (char *)arg0);
    } else {
        D_00DD7A40 = 0;
    }
    if (arg1) {
        strcpy((char *)&D_00DD7AC0, (char *)arg1);
    } else {
        D_00DD7AC0 = 0;
    }
    func_0073AB2D();
    local_1Cj = 0;
    if (func_0040A4AC((u8 *)(int)local_2Cl)) {
        local_1Cj = (int)local_2Cl;
    }
    if (func_0040A45C((int)&D_00DD7B48)) {
        D_00DD7B4C = D_00DD7B48 & 1 ? -1 : 1;
    }
    if (!func_0074052B(arg2, local_1Cj)) {
        return 0;
    }
    func_006648F0("creating dsound primary buffer\n");
    local_14b[0] = 1;
    local_14b[1] = 2;
    local_10 = 0xac44;
    local_Ci = 0x2b110;
    local_8h[0] = 4;
    local_8h[1] = 16;
    local_4i = 0;
    D_00DD170C = func_00740632((int)local_14b);
    if (!D_00DD170C) {
        func_007405BE();
        return 0;
    }
    func_006648F0("reading audio file\n");
    if (func_0073C2F9()) {
        D_00DD1708 = 1;
        func_006648F0("loading static sounds\n");
        for (local_30k = 0; local_30k < 17; local_30k++) {
            func_0073BEB3(D_00959120[local_30k], 0);
        }
    } else {
        if (D_00DD170C) {
            func_007407C6(D_00DD170C);
            D_00DD170C = 0;
        }
        func_007405BE();
        return 0;
    }
    D_00DD7A3C = 0;
    D_00DD7B70 = 127;
    D_00DD7B6C = D_00DD7B70;
    D_00DD7B68 = 0;
    func_0073ACD3();
    for (local_18e = 1; local_18e <= 5; local_18e++) {
        func_0073E607(local_18e, 64, D_00DD24A0->f04);
    }
    InitializeCriticalSection((int)D_00DD15F0);
    InitializeCriticalSection((int)D_00DD7B50);
    InitializeCriticalSection((int)D_00DD7B80);
    D_00DD7B44 = 100;
    D_00DD7B40 = 100;
    D_00DD15E8 = 0;
    func_006648F0("sound initialized\n");
    func_0073F6D2();
    return D_00DD1708;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073A897 ff7 func_0073A897 */
void func_0073A897(void)
{
    int local_88e;
    int local_84[32];
    S_0073A897_m4 *local_4i;

    if (D_00DD1708) {
        func_0073C611();
        func_0073C700();
        for (local_88e = 0; (u32)local_88e < 17; local_88e++) {
            func_0073BF7B(D_00959120[local_88e], 15);
        }
        for (local_88e = 0; local_88e < 5; local_88e++) {
            local_4i = (S_0073A897_m4 *)(local_88e * 84 + (int)&D_00DD22C8[0].f00);
            if (local_4i->f44) {
                func_007407C6(local_4i->f44);
                local_4i->f44 = 0;
            }
            if (local_4i->f48) {
                func_007407C6(local_4i->f48);
                local_4i->f48 = 0;
            }
        }
        for (local_88e = 0; local_88e < 750; local_88e++) {
            if (D_00DD246C[local_88e].f18) {
                func_0065F610(D_00DD246C[local_88e].f18, "C:\\lib\\src\\sound\\sound.cpp", 310);
            }
            if (D_00DD1710[local_88e]) {
                sprintf((int)local_84, (int)"SOUND NOT UNLOADED: %d\n", local_88e + 1);
                OutputDebugStringA((int)local_84);
                func_007407C6((int *)D_00DD1710[local_88e]);
                D_00DD1710[local_88e] = 0;
            }
        }
        for (local_88e = 0; local_88e < 98; local_88e++) {
            if (D_00DD7674[local_88e]) {
                func_0065F610(D_00DD7674[local_88e], "C:\\lib\\src\\sound\\sound.cpp", 323);
            }
        }
        if (D_00DD78BC) {
            func_0065F610(D_00DD78BC, "C:\\lib\\src\\sound\\sound.cpp", 327);
        }
        func_0073CEFD((S_0073D1F1_8 *)&D_00DD797C);
        func_0073CEFD((S_0073D1F1_8 *)&D_00DD78C0);
        if (D_00DD170C) {
            func_007407C6(D_00DD170C);
            D_00DD170C = 0;
        }
        func_0067D601(D_00DD7A34);
        func_007405BE();
        DeleteCriticalSection((int)D_00DD15F0);
        DeleteCriticalSection((int)D_00DD7B50);
        DeleteCriticalSection((int)D_00DD7B80);
        D_00DD1708 = 0;
    }
}

/* @draft 0x0073AB2D ff7 func_0073AB2D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073AB2D(void)
{
    int local_A0a[32];
    S_00428FFC_mC *local_20d;
    int local_1Cf;
    int local_18n[1];
    int local_14m[5];

    local_18n[0] = 0;
    local_1Cf = 0;
    if (&D_00DD7AC0) {
        strcpy((char *)(int)local_A0a, (char *)&D_00DD7AC0);
        strcat((char *)(int)local_A0a, "\\music.idx");
    } else {
        strcpy((char *)(int)local_A0a, "music.idx");
    }
    local_20d = func_0067DB47(1, (S_00428FFC_mC *)(int)local_A0a);
    if (local_20d) {
        for (local_18n[0] = 0; local_18n[0] < 98; local_18n[0]++) {
            local_1Cf = 0;
            do {
                if (!func_0067DC07(1, (int)local_14m + local_1Cf++, (S_0067DC07_10 *)local_20d)) {
                    break;
                }
            } while (*(s8 *)((char *)local_18n + local_1Cf + 3) != 10);
            *(u8 *)((char *)local_18n + local_1Cf + 3) = 0;
            D_00DD7674[local_18n[0]] = (int)func_0065F871(strlen((char *)(int)local_14m) + 1, "C:\\lib\\src\\sound\\sound.cpp", 385);
            if (D_00DD7674[local_18n[0]]) {
                strcpy((char *)D_00DD7674[local_18n[0]], (char *)(int)local_14m);
            }
        }
    }
    func_0067D601(local_20d);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073ACD3 ff7 func_0073ACD3 */
void func_0073ACD3(void)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    S_0073ACD3_m18 *local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    func_00739E17();
    if (!D_00DD1708) {
    } else {
        local_Ci = GetTickCount();
        if (D_00DD7A3C) {
            D_00DD7A3C = 0;
            if (D_00DD7B6C != D_00DD7B70) {
                if (D_00DD7B68) {
                    D_00DD7B78 += local_Ci - D_00DD7BA4;
                    local_10 = D_00DD7B78 * D_00DD7B74 / 1000;
                    if (local_10) {
                        D_00DD7B78 = 0;
                    }
                    D_00DD7B6C += local_10;
                    if ((local_10 < 0 && D_00DD7B6C < D_00DD7B70) || (local_10 > 0 && D_00DD7B6C > D_00DD7B70)) {
                        D_00DD7B6C = D_00DD7B70;
                    }
                    if (D_00DD7B6C == D_00DD7B70) {
                        D_00DD7B68 = 0;
                        if (D_00DD7B7C) {
                            func_0073DA7D(D_00DD15D4, 0);
                        }
                        if (D_00DD15E8) {
                            func_0073DCAD();
                            func_0073E829(127);
                        }
                    }
                    local_20i = D_00DD7B40 * D_00DD7B6C / 100;
                    local_20i = local_20i;
                    local_8h = D_00958D20[local_20i];
                    EnterCriticalSection((int)D_00DD7B50);
                    if (D_00DD78C0) {
                        func_00740A32(D_00DD78C0, local_8h);
                    }
                    LeaveCriticalSection((int)D_00DD7B50);
                } else {
                    D_00DD7B68 = 1;
                }
            }
            for (local_1Cj = 0; local_1Cj < 5; local_1Cj++) {
                local_18e = (S_0073ACD3_m18 *)(local_1Cj * 84 + (int)&D_00DD22C8[0].f00);
                if (local_18e->f04 != local_18e->f08) {
                    if (local_18e->f00) {
                        local_18e->f10 += local_Ci - D_00DD7BA4;
                        local_10 = local_18e->f10 * local_18e->f0C / 1000;
                        if (local_10) {
                            local_18e->f10 = 0;
                        }
                        local_18e->f04 += local_10;
                        if ((local_10 < 0 && local_18e->f04 < local_18e->f08) || (local_10 > 0 && local_18e->f04 > local_18e->f08)) {
                            local_18e->f04 = local_18e->f08;
                        }
                        if (local_18e->f04 == local_18e->f08) {
                            local_18e->f00 = 0;
                            if (!local_18e->f04) {
                                if (local_18e->f44) {
                                    func_007409C0(local_18e->f44);
                                    func_00740A32(local_18e->f44, local_8h);
                                }
                                if (local_18e->f48) {
                                    EnterCriticalSection((int)D_00DD7B80);
                                    local_18e->f4C = 0;
                                    func_007409C0(local_18e->f48);
                                    LeaveCriticalSection((int)D_00DD7B80);
                                }
                            }
                        }
                        local_24k = D_00DD7B44 * local_18e->f04 / 100;
                        local_8h = D_00958D20[local_24k];
                        if (local_18e->f44) {
                            func_00740A32(local_18e->f44, local_8h);
                        }
                        if (local_18e->f48) {
                            EnterCriticalSection((int)D_00DD7B80);
                            local_18e->f4C = 0;
                            func_00740A32(local_18e->f48, local_8h);
                            LeaveCriticalSection((int)D_00DD7B80);
                        }
                        if (!local_1Cj) {
                            EnterCriticalSection((int)D_00DD15F0);
                            if (D_00DD797C) {
                                func_00740A32(D_00DD797C, local_8h);
                            }
                            LeaveCriticalSection((int)D_00DD15F0);
                        }
                    } else {
                        local_18e->f00 = 1;
                    }
                }
                if (local_18e->f18 != local_18e->f1C) {
                    if (local_18e->f14) {
                        local_18e->f24 += local_Ci - D_00DD7BA4;
                        local_10 = local_18e->f24 * local_18e->f20 / 1000;
                        if (local_10) {
                            local_18e->f24 = 0;
                        }
                        local_18e->f18 += local_10;
                        if ((local_10 < 0 && local_18e->f18 < local_18e->f1C) || (local_10 > 0 && local_18e->f18 > local_18e->f1C)) {
                            local_18e->f18 = local_18e->f1C;
                        }
                        if (local_18e->f18 == local_18e->f1C) {
                            local_18e->f14 = 0;
                        }
                        local_4i = D_00958F20[local_18e->f18] * D_00DD7B4C;
                        if (local_18e->f44) {
                            func_007409EA(local_18e->f44, local_4i);
                        }
                        if (!local_1Cj) {
                            EnterCriticalSection((int)D_00DD15F0);
                            if (D_00DD797C) {
                                func_007409EA(D_00DD797C, local_4i);
                            }
                            LeaveCriticalSection((int)D_00DD15F0);
                        }
                    } else {
                        local_18e->f14 = 1;
                    }
                }
                if (local_18e->f2C != local_18e->f30) {
                    if (local_18e->f28) {
                        local_18e->f38 += local_Ci - D_00DD7BA4;
                        local_10 = local_18e->f38 * local_18e->f34 / 1000;
                        if (local_10) {
                            local_18e->f38 = 0;
                        }
                        local_18e->f2C += local_10;
                        if ((local_10 < 0 && local_18e->f2C < local_18e->f30) || (local_10 > 0 && local_18e->f2C > local_18e->f30)) {
                            local_18e->f2C = local_18e->f30;
                        }
                        if (local_18e->f2C == local_18e->f30) {
                            local_18e->f28 = 0;
                        }
                        local_14b = func_0073E5BA(local_18e->f2C, local_18e->f3C);
                        if (local_18e->f44) {
                            func_00740A77(local_18e->f44, local_14b);
                        }
                        if (!local_1Cj) {
                            EnterCriticalSection((int)D_00DD15F0);
                            if (D_00DD797C) {
                                func_00740A77(D_00DD797C, local_14b);
                            }
                            LeaveCriticalSection((int)D_00DD15F0);
                        }
                    } else {
                        local_18e->f28 = 1;
                    }
                }
                if (local_18e->f04 != local_18e->f08 || (local_18e->f18 != local_18e->f1C || (local_18e->f2C != local_18e->f30 || D_00DD7B6C != D_00DD7B70))) {
                    D_00DD7A3C = 1;
                }
            }
        }
        D_00DD7BA4 = local_Ci;
    }
}

/* @draft 0x0073B320 ff7 func_0073B320 */
void func_0073B320(u8 arg0, int arg1, int arg2)
{
    u32 local_20k;
    int local_1Cl;
    S_0073B320_m18 *local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    S_0073B320_m4 *local_4i;

    if (!D_00DD1708) {
    } else {
        func_0073FDCD(15);
        local_4i = (S_0073B320_m4 *)((arg2 - 1) * 84 + (int)&D_00DD22C8[0].f00);
        if (D_00DD246C[arg1 - 1].f00 > 0x20000 && !D_00DD246C[arg1 - 1].f08) {
            func_0073B7C6(arg0, arg1, 0, 0, 0);
        }
        if (!arg1) {
            if (local_4i->f44) {
                func_007409C0(local_4i->f44);
                func_007408EA(local_4i->f44, 0);
            }
            if (local_4i->f48) {
                EnterCriticalSection((int)D_00DD7B80);
                local_4i->f4C = 0;
                func_007409C0(local_4i->f48);
                func_007408EA(local_4i->f48, 0);
                LeaveCriticalSection((int)D_00DD7B80);
            }
            EnterCriticalSection((int)D_00DD15F0);
            if (D_00DD797C) {
                func_0073C611();
                func_0073CEFD((S_0073D1F1_8 *)&D_00DD797C);
            }
            LeaveCriticalSection((int)D_00DD15F0);
            local_4i->f08 = 127;
            local_4i->f04 = 127;
        } else {
            local_8g = arg1 - 1;
            if (local_8g < 0 || local_8g > 750) {
            } else if (!D_00DD246C[local_8g].f00) {
            } else {
                if (local_4i->f40 == arg1 && local_4i->f44) {
                    if (D_00DD246C[local_8g].f08) {
                        ((Com9_1 *)local_4i->f44)->m9((int)&local_Ch);
                        if (local_Ch & 1) {
                            return;
                        }
                        if (local_4i->f48) {
                            ((Com9_1 *)local_4i->f48)->m9((int)&local_Ch);
                            if (local_Ch & 1) {
                                return;
                            }
                            func_007408EA(local_4i->f48, 0);
                        }
                    }
                    func_007409C0(local_4i->f44);
                    func_007408EA(local_4i->f44, 0);
                } else {
                    if (local_4i->f44) {
                        func_007407C6(local_4i->f44);
                        local_4i->f44 = 0;
                    }
                    if (local_4i->f48) {
                        func_007407C6(local_4i->f48);
                        local_4i->f48 = 0;
                    }
                    if (D_00DD1710[local_8g]) {
                        local_4i->f44 = func_00740777((int *)D_00DD1710[local_8g]);
                    } else {
                        EnterCriticalSection((int)D_00DD15F0);
                        local_10c = (int)D_00DD797C != 0;
                        LeaveCriticalSection((int)D_00DD15F0);
                        if (local_10c) {
                            return;
                        }
                        local_14e = timeGetTime();
                        func_0073BEB3(arg1, (int *)((int)local_4i + 68));
                        if (D_00DD246C[local_8g].f10) {
                            func_0073F816((S_0073F816_m8 *)(local_8g * 28 + (int)&D_00DD246C[0].f00), local_4i);
                        }
                    }
                    local_4i->f40 = arg1;
                }
                if (local_4i->f44) {
                    local_4i->f3C = *(int *)((char *)D_00DD246C[local_8g].f18 + 4);
                    func_0073E159(arg0, arg2);
                    local_1Cl = D_00DD7B44 * D_00DD22C8[arg2 - 1].f04 / 100;
                    func_00740A32(local_4i->f44, D_00958D20[local_1Cl]);
                    func_00740A77(local_4i->f44, func_0073E5BA(D_00DD22C8[arg2 - 1].f2C, local_4i->f3C));
                    local_18g = (S_0073B320_m18 *)(local_8g * 28 + (int)&D_00DD246C[0].f00);
                    if (local_18g->f10 && local_4i->f48) {
                        func_00740955(local_4i->f44, 0);
                        local_20k = local_18g->f10 * 8;
                        local_20k /= (u32)(local_18g->f18->f04 * 16) / 1000;
                        func_00740A32(local_4i->f48, D_00958D20[local_1Cl]);
                        func_00740A77(local_4i->f48, func_0073E5BA(D_00DD22C8[arg2 - 1].f2C, local_4i->f3C));
                        local_4i->f4C = 1;
                        if (!timeSetEvent(local_20k, 5, (int)func_0073F914, (int)local_4i, 0)) {
                            func_006648F0("ERROR: could not create loop callback\n");
                        }
                    } else {
                        func_00740955(local_4i->f44, D_00DD246C[local_8g].f08);
                    }
                }
            }
        }
    }
}

/* @draft 0x0073B7C6 ff7 func_0073B7C6 */
void func_0073B7C6(u8 arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_8a;
    S_0073C78F_8 *local_4i;

    if (!D_00DD1708) {
    } else {
        func_0073C611();
        func_0073F682();
        if (arg2) {
            func_0073FDCD(15);
            func_0073B320(arg0, arg1, 1);
            func_0073B320(arg0, arg2, 2);
            if (arg3) {
                func_0073B320(arg0, arg3, 3);
            }
            if (arg4) {
                func_0073B320(arg0, arg4, 4);
            }
        } else if (D_00DD246C[arg1 - 1].f00 <= 0x20000) {
            func_0073B320(arg0, arg1, 1);
        } else if (D_00DD246C[arg1 - 1].f08) {
            func_0073B320(arg0, arg1, 1);
        } else if (!D_00DD246C[arg1 - 1].f00) {
        } else {
            local_4i = (S_0073C78F_8 *)&D_00DD797C;
            if (func_0073CF83(arg1, local_4i)) {
                D_00DD7978 = arg1;
                func_007407C6((int *)D_00DD22C8[0].f44);
                D_00DD22C8[0].f44 = 0;
                func_007407C6((int *)D_00DD22C8[0].f48);
                D_00DD22C8[0].f48 = 0;
                D_00DD22C8[0].f3C = *(int *)((char *)D_00DD246C[arg1 - 1].f18 + 4);
                func_00740A77(local_4i->f00, func_0073E5BA(D_00DD22C8[0].f2C, D_00DD22C8[0].f3C));
                func_007409EA(D_00DD797C, D_00958F20[arg0] * D_00DD7B4C);
                local_8a = D_00DD7B44 * D_00DD22C8[0].f04 / 100;
                func_00740A32(local_4i->f00, D_00958D20[local_8a]);
                func_00740955(local_4i->f00, 1);
                D_00DD7990 = 1;
                func_0073C5C4();
            }
        }
    }
}

/* @draft 0x0073B9CA ff7 func_0073B9CA */
void func_0073B9CA(int arg0)
{
    int local_8a;
    int local_4i;

    if (!D_00DD1708) {
    } else {
        local_8a = arg0 - 1;
        if (local_8a < 0 || local_8a > 750) {
        } else {
            local_4i = local_8a * 28 + (int)&D_00DD246C[0].f00;
            if (!D_00DD1710[local_8a]) {
                func_0073BEB3(arg0, 0);
            }
            func_0073B320(64, arg0, 5);
        }
    }
}

/* @draft 0x0073BA33 ff7 func_0073BA33 */
void func_0073BA33(void)
{
    int local_8a;
    int local_4i;

    if (!D_00DD1708) {
    } else {
        func_006648F0("pause_sound\n");
        EnterCriticalSection((int)D_00DD15F0);
        if (D_00DD797C) {
            D_00DD7994 = 1;
            func_007409C0(D_00DD797C);
        }
        LeaveCriticalSection((int)D_00DD15F0);
        for (local_4i = 0; local_4i < 5; local_4i++) {
            if (D_00DD22C8[local_4i].f44) {
                func_007409C0((int *)D_00DD22C8[local_4i].f44);
            }
            if (D_00DD22C8[local_4i].f48) {
                func_007409C0((int *)D_00DD22C8[local_4i].f48);
            }
        }
        for (local_4i = 0; local_4i < 4; local_4i++) {
            if (D_00DD15D8[local_4i]) {
                local_8a = D_00DD15D8[local_4i] - 1;
                if (D_00DD1710[local_8a] && D_00DD1710[local_8a]) {
                    func_007409C0((int *)D_00DD1710[local_8a]);
                }
            }
        }
    }
}

/* @draft 0x0073BB55 ff7 func_0073BB55 */
void func_0073BB55(void)
{
    int local_Cb;
    int local_8;
    S_0073BB55_m4 *local_4i;

    if (!D_00DD1708) {
    } else {
        func_006648F0("resume_sound ()\n");
        EnterCriticalSection((int)D_00DD15F0);
        local_4i = (S_0073BB55_m4 *)&D_00DD797C;
        if (local_4i->f00) {
            local_4i->f18 = 0;
            func_00740955(local_4i->f00, 1);
        }
        LeaveCriticalSection((int)D_00DD15F0);
        for (local_8 = 0; local_8 < 5; local_8++) {
            if (D_00DD22C8[local_8].f44) {
                local_Cb = D_00DD22C8[local_8].f40 - 1;
                if (D_00DD246C[local_Cb].f08) {
                    if (D_00DD22C8[local_8].f48) {
                        if (func_00740918((int *)D_00DD22C8[local_8].f48)) {
                            func_00740955((int *)D_00DD22C8[local_8].f48, 1);
                        }
                    } else {
                        if (func_00740918((int *)D_00DD22C8[local_8].f44)) {
                            func_00740955((int *)D_00DD22C8[local_8].f44, 1);
                        }
                    }
                } else {
                    if (func_00740918((int *)D_00DD22C8[local_8].f44)) {
                        func_00740955((int *)D_00DD22C8[local_8].f44, 0);
                    }
                }
            }
        }
        for (local_8 = 0; local_8 < 4; local_8++) {
            if (D_00DD15D8[local_8]) {
                local_Cb = D_00DD15D8[local_8] - 1;
                if (D_00DD1710[local_Cb] && func_00740918((int *)D_00DD1710[local_Cb])) {
                    func_00740955((int *)D_00DD1710[local_Cb], 0);
                }
            }
        }
    }
}

/* @draft 0x0073BD24 ff7 func_0073BD24 */
void func_0073BD24(void)
{
    int local_8a;
    int local_4i;

    if (!D_00DD1708) {
        return;
    }
    func_006648F0("stop_sound\n");
    func_0073C611();
    for (local_4i = 0; local_4i < 5; local_4i++) {
        if (D_00DD22C8[local_4i].f44) {
            func_007409C0((int *)D_00DD22C8[local_4i].f44);
            func_007408EA((int *)D_00DD22C8[local_4i].f44, 0);
        }
        if (D_00DD22C8[local_4i].f48) {
            EnterCriticalSection((int)D_00DD7B80);
            D_00DD22C8[local_4i].f4C = 0;
            func_007409C0((int *)D_00DD22C8[local_4i].f48);
            func_007408EA((int *)D_00DD22C8[local_4i].f48, 0);
            LeaveCriticalSection((int)D_00DD7B80);
        }
        D_00DD22C8[local_4i].f08 = 127;
        D_00DD22C8[local_4i].f04 = 127;
    }
    for (local_4i = 0; local_4i < 4; local_4i++) {
        if (D_00DD15D8[local_4i]) {
            local_8a = D_00DD15D8[local_4i] - 1;
            if (D_00DD1710[local_8a] && D_00DD1710[local_8a]) {
                func_007409C0((int *)D_00DD1710[local_8a]);
                func_007408EA((int *)D_00DD1710[local_8a], 0);
            }
        }
    }
    func_0073F682();
    D_00DD7978 = 0;
}

/* @draft 0x0073BEB3 ff7 func_0073BEB3 */
int func_0073BEB3(int arg0, int *arg1)
{
    int *local_8a;
    int local_4i;

    local_4i = arg0 - 1;
    if (local_4i < 0 || local_4i > 750) {
        return 0;
    }
    if (!D_00DD1708) {
        return 0;
    }
    if (D_00DD1710[local_4i]) {
        return 1;
    }
    if (!D_00DD246C[local_4i].f00) {
        return 0;
    }
    local_8a = arg1 ? arg1 : (int *)((int)&D_00DD1710[0] + local_4i * 4);
    func_0067DE6A((S_0067DC07_10 *)D_00DD7A34, D_00DD246C[local_4i].f04);
    *local_8a = (int)func_0073BFE2((S_0073BFE2_8 *)(local_4i * 28 + (int)&D_00DD246C[0].f00), (S_0067DC07_10 *)D_00DD7A34);
    return *local_8a != 0;
}

/* @draft 0x0073BF7B ff7 func_0073BF7B */
void func_0073BF7B(int arg0, int arg1)
{
    int local_4i;

    local_4i = arg0 - 1;
    if (local_4i < 0 || local_4i > 750) {
        return;
    }
    if (!D_00DD1708) {
        return;
    }
    func_0073FDCD(arg1);
    if (D_00DD1710[local_4i]) {
        func_007407C6((int *)D_00DD1710[local_4i]);
        D_00DD1710[local_4i] = 0;
    }
}

/* @draft 0x0073BFE2 ff7 func_0073BFE2 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int *func_0073BFE2(S_0073BFE2_8 *arg0, S_0067DC07_10 *arg1)
{
    int local_88i;
    int local_84g;
    int local_80e;
    int local_7Cf[21];
    int local_28e[5];
    int local_14c;
    S_005F42BB_m4 *local_10a;
    S_005F42BB_m4 *local_Ci;
    int *local_8h;
    S_005F42BB_m4 *local_4i;

    local_Ci = 0;
    local_4i = 0;
    if (!arg0->f00) {
        return 0;
    }
    switch (*arg0->f18) {
    case 1:
        break;
    case 2:
        local_Ci = func_0065F871(arg0->f00, "C:\\lib\\src\\sound\\sound.cpp", 0x4a4);
        if (local_Ci) {
            func_0067DC07(arg0->f00, (int)local_Ci, arg1);
            func_00740AD0(arg0->f00, (int)arg0->f18, (S_00740AD0_10 *)(int)local_28e);
            if (!func_00740BBE((int)&local_88i, (int)arg0->f18, (int)local_28e, 0)) {
            } else {
                local_14c = func_00740B52(local_88i, arg0->f00);
                if (!local_14c) {
                } else {
                    if (arg0->f08) {
                        local_4i = func_0065F871(local_14c, "C:\\lib\\src\\sound\\sound.cpp", 0x4b9);
                        if (local_4i) {
                            func_00740C98(local_88i, (S_00740C98_C *)(int)local_7Cf, local_Ci, arg0->f00, local_4i, local_14c);
                            func_00740C36(local_88i, (int)local_7Cf, 0);
                            func_00740CFA(local_88i, (int)local_7Cf);
                            func_00740D21(local_88i);
                        }
                        local_84g = arg0->f14;
                        local_8h = func_00740700(local_84g, (int)local_28e);
                        if (local_8h && func_007407F0(local_8h, local_84g, (int)&local_10a, (int)&local_80e, 0, 0, 0)) {
                            memcpy((char *)local_10a, (char *)local_4i, local_84g);
                            func_007408B0(local_8h, (int)local_10a, local_84g, 0, 0);
                        }
                    } else {
                        local_8h = func_00740700(local_14c, (int)local_28e);
                        if (local_8h && func_007407F0(local_8h, local_14c, (int)&local_10a, (int)&local_80e, 0, 0, 0)) {
                            func_00740C98(local_88i, (S_00740C98_C *)(int)local_7Cf, local_Ci, arg0->f00, local_10a, local_14c);
                            func_00740C36(local_88i, (int)local_7Cf, 0);
                            func_00740CFA(local_88i, (int)local_7Cf);
                            func_00740D21(local_88i);
                            func_007408B0(local_8h, (int)local_10a, local_14c, 0, 0);
                        }
                    }
                    if (local_Ci) {
                        func_0065F610((int)local_Ci, "C:\\lib\\src\\sound\\sound.cpp", 0x4e0);
                    }
                    if (local_4i) {
                        func_0065F610((int)local_4i, "C:\\lib\\src\\sound\\sound.cpp", 0x4e1);
                    }
                    return local_8h;
                }
            }
        }
    }
    if (local_Ci) {
        func_0065F610((int)local_Ci, "C:\\lib\\src\\sound\\sound.cpp", 0x4e9);
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073C2F9 ff7 func_0073C2F9 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0073C2F9(void)
{
    S_00428FFC_mC *local_124n;
    u16 local_120;
    int local_11Cm;
    int local_118j;
    int local_114i;
    s16 local_110f;
    u16 local_10Cg;
    int local_108e[32];
    int local_88m;
    P_00DD2484 *local_84j;
    int local_80l[32];

    if (&D_00DD7A40) {
        strcpy((char *)(int)local_80l, (char *)&D_00DD7A40);
        strcat((char *)(int)local_80l, "\\audio.fmt");
        strcpy((char *)(int)local_108e, (char *)&D_00DD7A40);
        strcat((char *)(int)local_108e, "\\audio.dat");
    } else {
        strcpy((char *)(int)local_80l, "audio.fmt");
        strcpy((char *)(int)local_108e, "audio.dat");
    }
    local_124n = func_0067DB47(0, (S_00428FFC_mC *)(int)local_80l);
    if (!local_124n) {
        return 0;
    }
    D_00DD7A34 = func_0067DB47(0, (S_00428FFC_mC *)(int)local_108e);
    if (!D_00DD7A34) {
        return 0;
    }
    for (local_88m = 0; local_88m < 750; local_88m++) {
        local_10Cg = 0;
        func_0067DC07(24, local_88m * 28 + (int)&D_00DD246C[0].f00, (S_0067DC07_10 *)local_124n);
        func_0067DC07(18, (int)&local_120, (S_0067DC07_10 *)local_124n);
        if (local_120 == 2) {
            local_10Cg = local_110f;
        }
        local_84j = (P_00DD2484 *)func_0065F871(local_10Cg + 18, "C:\\lib\\src\\sound\\sound.cpp", 0x515);
        if (!local_84j) {
            return 0;
        }
        *(Block16 *)local_84j = *(Block16 *)&local_120;
        local_84j->f10 = local_10Cg;
        if (local_10Cg) {
            func_0067DC07(local_10Cg, (int)local_84j + 18, (S_0067DC07_10 *)local_124n);
        }
        D_00DD246C[local_88m].f18 = (int)local_84j;
    }
    func_0067D601(local_124n);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073C5C4 ff7 func_0073C5C4 */
int func_0073C5C4(void)
{
    if (D_00DD7BA0) {
        return 1;
    }
    D_00DD7B9C = 0;
    D_00DD7B98 = timeSetEvent(80, 5, (int)func_0073C63F, 0, 1);
    D_00DD7BA0 = D_00DD7B98 != 0;
    return D_00DD7BA0;
}

/* @draft 0x0073C611 ff7 func_0073C611 */
void func_0073C611(void)
{
    if (D_00DD7B98) {
        timeKillEvent(D_00DD7B98);
        D_00DD7B98 = 0;
    }
    D_00DD7BA0 = 0;
}

/* @draft 0x0073C63F ff7 func_0073C63F */
void __stdcall func_0073C63F(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    if (InterlockedExchange((int)&D_00DD7B9C, 1)) {
    } else {
        EnterCriticalSection((int)D_00DD15F0);
        if (D_00DD797C) {
            if (func_0073EB10((S_0073D1F1_8 *)&D_00DD797C)) {
                func_0073C611();
            }
        } else {
            func_0073C611();
        }
        LeaveCriticalSection((int)D_00DD15F0);
        InterlockedExchange((int)&D_00DD7B9C, 0);
    }
}

/* @draft 0x0073C6A2 ff7 func_0073C6A2 */
int func_0073C6A2(void)
{
    if (D_00DD15C8) {
        return 1;
    }
    if (timeBeginPeriod(80) == 97) {
        return 0;
    }
    D_00DD15C4 = 0;
    D_00DD15C0 = timeSetEvent(80, 5, (int)func_0073C72C, 0, 1);
    D_00DD15C8 = D_00DD15C0 != 0;
    return D_00DD15C8;
}

/* @draft 0x0073C700 ff7 func_0073C700 */
void func_0073C700(void)
{
    if (D_00DD15C0) {
        timeKillEvent(D_00DD15C0);
        timeEndPeriod(80);
    }
    D_00DD15C8 = 0;
}

/* @draft 0x0073C72C ff7 func_0073C72C */
void __stdcall func_0073C72C(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    if (InterlockedExchange((int)&D_00DD15C4, 1)) {
    } else {
        EnterCriticalSection((int)D_00DD7B50);
        if (D_00DD78C0) {
            if (func_0073EB10((S_0073D1F1_8 *)&D_00DD78C0)) {
                func_0073C700();
            }
        } else {
            func_0073C700();
        }
        LeaveCriticalSection((int)D_00DD7B50);
        InterlockedExchange((int)&D_00DD15C4, 0);
    }
}

/* WHAT IT DOES: Sets up a stream of packed sound and fills its first buffers.
 * HOW: Makes the converter and buffers for whole blocks of the packed format. A sound that
 * loops, unless its kind is 1, is unpacked at once and its loop is repeated up to the end of
 * the buffer. Any other sound gets a small buffer: three parts are read and converted now, and
 * one more is made ready. Only the packed format is handled. The test of the new sound buffer
 * looks at the record and not at the buffer, so it never fails.
 * Entry: the stream, the open file.
 * Exit: returns 1 if the stream can be played, else 0. */
/* @implements 0x0073C78F ff7 func_0073C78F */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0073C78F(S_0073C78F_8 *arg0, S_0067DC07_10 *arg1)
{
    int local_40k;
    int local_3Ck;
    int local_38h;
    int local_34g;
    int local_30d;
    int local_2Ch;
    int local_28c[5];
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_10a = 0;
    local_4i = 3;
    switch (arg0->f04->f18->f00) {
    case 1:
        break;
    case 2:
        func_00740AD0(arg0->f04->f00, (int)arg0->f04->f18, (S_00740AD0_10 *)(int)local_28c);
        if (!func_00740BBE((int)arg0 + 68, (int)arg0->f04->f18, (int)local_28c, 0)) {
        } else {
            local_14p = 0x5622 / arg0->f04->f18->f0C;
            if (0x5622 % arg0->f04->f18->f0C) {
                local_14p++;
            }
            arg0->f10 = local_14p * arg0->f04->f18->f0C;
            arg0->f0C = arg0->f10 * 4;
            if (arg0->f08 != 1 && (arg0->f04->f08 && arg0->f04->f10)) {
                local_30d = arg0->f04->f14 - arg0->f04->f10;
                if (local_30d < arg0->f10) {
                    arg0->f10 = local_30d * (arg0->f10 / local_30d);
                } else {
                    arg0->f10 = local_30d;
                }
                arg0->f0C = arg0->f10 * 2;
                while (arg0->f0C < arg0->f04->f14) {
                    arg0->f0C += arg0->f10;
                }
                arg0->f3C = arg0->f04->f00;
                arg0->f04->f0C = func_0067DE01(arg1);
                arg0->f38 = func_0065F871(arg0->f3C, "C:\\lib\\src\\sound\\sound.cpp", 0x5d6);
                if (!arg0->f38) {
                    break;
                } else {
                    arg0->f40 = func_0065F871(arg0->f0C, "C:\\lib\\src\\sound\\sound.cpp", 0x5d9);
                    if (!arg0->f40) {
                        break;
                    } else {
                        arg0->f00 = func_00740700(arg0->f0C, (int)local_28c);
                        if (!arg0) {
                            break;
                        } else {
                            local_10a = 1;
                            func_00740C98(arg0->f44, (S_00740C98_C *)((int)arg0 + 72), arg0->f38, arg0->f3C, arg0->f40, arg0->f0C);
                            local_Cj = func_0067DC07(arg0->f3C, (int)arg0->f38, arg1);
                            func_00740C36(arg0->f44, (int)arg0 + 72, 0);
                            func_00740CFA(arg0->f44, (int)arg0 + 72);
                            func_00740D21(arg0->f44);
                            func_0073D517(arg0->f40, arg0->f04->f14, arg0->f00, 0, arg0->f04->f14);
                            arg0->f28 = arg0->f04->f14;
                            local_34g = arg0->f0C - arg0->f28;
                            arg0->f20 = arg0->f04->f14;
                            while (local_34g) {
                                local_38h = local_30d;
                                if (local_34g < local_38h) {
                                    local_38h = local_34g;
                                    arg0->f20 = local_30d - local_34g;
                                }
                                func_0073D517((S_005F42BB_m4 *)((int)arg0->f40 + arg0->f04->f10), local_38h, arg0->f00, arg0->f28, local_38h);
                                local_34g -= local_38h;
                                arg0->f28 += local_38h;
                            }
                        }
                    }
                }
            } else {
                local_2Ch = func_00740B52(arg0->f44, arg0->f04->f00);
                if (!local_2Ch) {
                } else {
                    arg0->f3C = func_00740B88(arg0->f44, arg0->f10);
                    if (!arg0->f3C) {
                    } else {
                        if (arg0->f3C > arg0->f04->f00) {
                            arg0->f3C = arg0->f04->f00;
                            arg0->f9C = 1;
                        }
                        arg0->f38 = func_0065F871(arg0->f3C, "C:\\lib\\src\\sound\\sound.cpp", 0x61e);
                        if (!arg0->f38) {
                        } else {
                            arg0->f40 = func_0065F871(arg0->f10, "C:\\lib\\src\\sound\\sound.cpp", 0x622);
                            if (!arg0->f40) {
                            } else {
                                arg0->f00 = func_00740700(arg0->f0C, (int)local_28c);
                                if (arg0) {
                                    func_00740C98(arg0->f44, (S_00740C98_C *)((int)arg0 + 72), arg0->f38, arg0->f3C, arg0->f40, arg0->f10);
                                    if (arg0->f04->f08) {
                                        arg0->f04->f0C = 0;
                                    }
                                    for (local_3Ck = 0; local_3Ck < local_4i; local_3Ck++) {
                                        local_8h = arg0->f3C;
                                        if (arg0->f20 < arg0->f3C) {
                                            local_8h = arg0->f20;
                                            memset((char *)((int)arg0->f38 + local_8h), 0, arg0->f3C - local_8h);
                                            arg0->f9C = 1;
                                        }
                                        arg0->fA8 = func_0067DE01(arg1);
                                        local_Cj = func_0067DC07(local_8h, (int)arg0->f38, arg1);
                                        arg0->f20 -= local_Cj;
                                        func_00740C36(arg0->f44, (int)arg0 + 72, 0);
                                        local_40k = arg0->f6C;
                                        func_0073D517(arg0->f40, local_40k, arg0->f00, arg0->f28, local_40k);
                                        arg0->fA0 += local_40k;
                                        arg0->f28 += local_40k;
                                        arg0->f24 += local_40k;
                                        if (arg0->f04->f08 && (arg0->fA0 >= arg0->f04->f10 && !arg0->f04->f0C)) {
                                            arg0->f04->f0C = arg0->fA8;
                                            arg0->fB0 = arg0->f04->f10 - (arg0->fA0 - local_40k);
                                            arg0->fB4 = arg0->fA0 - local_40k;
                                        }
                                        if (arg0->f9C) {
                                            arg0->f1C = 1;
                                            arg0->f24 = arg0->f28;
                                            func_00740CFA(arg0->f44, (int)arg0 + 72);
                                            func_00740D21(arg0->f44);
                                            break;
                                        }
                                    }
                                    local_8h = arg0->f3C;
                                    if (arg0->f20 < arg0->f3C) {
                                        local_8h = arg0->f20;
                                        memset((char *)((int)arg0->f38 + local_8h), 0, arg0->f3C - local_8h);
                                        arg0->f9C = 1;
                                    }
                                    arg0->fA8 = func_0067DE01(arg1);
                                    local_Cj = func_0067DC07(local_8h, (int)arg0->f38, arg1);
                                    arg0->f20 -= local_Cj;
                                    func_00740C36(arg0->f44, (int)arg0 + 72, 0);
                                    local_10a = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return local_10a;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073CEFD ff7 func_0073CEFD */
void func_0073CEFD(S_0073D1F1_8 *arg0)
{
    arg0->f14 = 0;
    if (arg0->f00) {
        func_007407C6(arg0->f00);
        arg0->f00 = 0;
    }
    if (arg0->f38) {
        func_0065F610((int)arg0->f38, "C:\\lib\\src\\sound\\sound.cpp", 0x692);
        arg0->f38 = 0;
    }
    if (arg0->f40) {
        func_0065F610((int)arg0->f40, "C:\\lib\\src\\sound\\sound.cpp", 0x698);
        arg0->f40 = 0;
    }
}

/* @draft 0x0073CF83 ff7 func_0073CF83 */
int func_0073CF83(int arg0, S_0073C78F_8 *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg0 > 0 && arg0 < 750) {
        arg1->f00 = 0;
        arg1->f04 = (S_0073D6A0_8 *)((arg0 - 1) * 28 + (int)&D_00DD246C[0].f00);
        arg1->f1C = 0;
        arg1->f20 = arg1->f04->f00;
        arg1->f28 = 0;
        arg1->f2C = 0;
        arg1->f9C = 0;
        arg1->f24 = 0;
        arg1->f08 = 0;
        arg1->f34 = 0;
        arg1->f30 = arg1->f04->f08;
        arg1->fAC = 0;
        arg1->fA0 = 0;
        arg1->f18 = 0;
        func_0067DE6A((S_0067DC07_10 *)D_00DD7A34, arg1->f04->f04);
        local_4i = func_0073C78F(arg1, (S_0067DC07_10 *)D_00DD7A34);
    }
    return local_4i;
}

/* @draft 0x0073D084 ff7 func_0073D084 */
int func_0073D084(void)
{
    S_0073C78F_8 *local_8a;
    int local_4i;

    local_4i = 0;
    local_8a = (S_0073C78F_8 *)&D_00DD78C0;
    if (D_00DD78BC) {
        func_0065F610(D_00DD78BC, "C:\\lib\\src\\sound\\sound.cpp", 0x6c2);
    }
    D_00DD78BC = 0;
    if (D_00DD7A38) {
        func_0067D601(D_00DD7A38);
        D_00DD7A38 = 0;
    }
    D_00DD7A38 = func_0067DB47(0, (S_00428FFC_mC *)D_00DD77FC);
    if (!D_00DD7A38) {
        return 0;
    }
    local_8a->f04 = (S_0073D6A0_8 *)D_00DD78A4;
    if (!func_0073D6A0(local_8a->f04)) {
        func_0067D601(D_00DD7A38);
        return 0;
    }
    local_8a->f00 = 0;
    local_8a->f1C = 0;
    local_8a->f20 = local_8a->f04->f00;
    local_8a->f28 = 0;
    local_8a->f2C = 0;
    local_8a->f9C = 0;
    local_8a->fA0 = 0;
    local_8a->f24 = 0;
    local_8a->f08 = 1;
    local_8a->f34 = 0;
    local_8a->f30 = local_8a->f04->f08;
    local_8a->fAC = 0;
    local_8a->fA0 = 0;
    local_4i = func_0073C78F(local_8a, (S_0067DC07_10 *)D_00DD7A38);
    return local_4i;
}

/* WHAT IT DOES: Moves a stream of packed sound on by one part.
 * HOW: Writes the part that is ready into the sound buffer. At the end of the data a looping
 * sound goes back to its loop's start in the file and leaves out what lies before it; any
 * other sound is closed. Then the next part is read and converted.
 * Entry: the stream, the open file.
 * Exit: returns the count of bytes written. The place in the sound buffer is moved on and goes
 * round. For the plain format the count is never set. */
/* @implements 0x0073D1F1 ff7 func_0073D1F1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0073D1F1(S_0073D1F1_8 *arg0, S_0067DC07_10 *arg1)
{
    S_005F42BB_m4 *local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    switch (*arg0->f04->f18) {
    case 1:
        break;
    case 2:
        local_14i = arg0->f40;
        local_8f = arg0->f6C;
        local_4i = local_8f;
        arg0->fA0 += local_8f;
        if (!arg0->f04->f0C && arg0->fA0 >= arg0->f04->f10) {
            arg0->f04->f0C = arg0->fA8;
            arg0->fB0 = arg0->f04->f10 - (arg0->fA0 - local_8f);
            arg0->fB4 = arg0->fA0 - local_8f;
        }
        if (arg0->f30) {
            if (arg0->f9C) {
                local_4i = arg0->f04->f14 - (arg0->fA0 - local_8f);
            }
            if (arg0->fAC) {
                local_4i = local_8f - arg0->fB0;
                *(int *)&local_14i += arg0->fB0;
                arg0->fAC = 0;
            }
        }
        func_0073D517(local_14i, local_8f, arg0->f00, arg0->f28, local_4i);
        arg0->f24 += local_4i;
        if (arg0->f9C) {
            func_00740CFA(arg0->f44, (int)arg0 + 72);
            if (arg0->f30) {
                func_0067DE6A(arg1, arg0->f04->f0C);
                arg0->f20 = arg0->f04->f00 - (arg0->f04->f0C - arg0->f04->f04);
                arg0->f9C = 0;
                arg0->fA0 = arg0->fB4;
                arg0->fAC = 1;
                func_00740C98(arg0->f44, (S_00740C98_C *)((int)arg0 + 72), arg0->f38, arg0->f3C, arg0->f40, arg0->f10);
            } else {
                func_00740D21(arg0->f44);
                arg0->f1C = 1;
                break;
            }
        }
        local_Cf = arg0->f3C;
        if (arg0->f20 < arg0->f3C) {
            local_Cf = arg0->f20;
            memset((char *)((int)arg0->f38 + local_Cf), 0, arg0->f3C - local_Cf);
        }
        arg0->fA8 = func_0067DE01(arg1);
        local_10d = func_0067DC07(local_Cf, (int)arg0->f38, arg1);
        arg0->f20 -= local_10d;
        if (!arg0->f20) {
            arg0->f9C = 1;
        }
        func_00740C36(arg0->f44, (int)arg0 + 72, 0);
    }
    arg0->f28 += local_4i;
    if (arg0->f28 >= arg0->f0C) {
        arg0->f28 -= arg0->f0C;
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073D517 ff7 func_0073D517 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073D517(S_005F42BB_m4 *arg0, int arg1, int *arg2, int arg3, int arg4)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    if (!arg1 && !arg4) {
    } else {
        if (!func_00740F2D(((Com11_7 *)arg2)->m11(arg3, arg4, (int)&local_Cd, (int)&local_4i, (int)&local_10i, (int)&local_8e, 0), "C:\\lib\\src\\sound\\sound.cpp", 0x773)) {
        } else {
            if (arg1 < arg4) {
                if (local_4i >= arg4) {
                    memcpy((char *)local_Cd, (char *)arg0, arg1);
                    memset((char *)(local_Cd + arg1), 0, arg4 - arg1);
                    if (local_10i) {
                        memset((char *)local_10i, 0, local_8e);
                    }
                } else {
                    memcpy((char *)local_Cd, (char *)arg0, local_4i);
                    if (local_10i) {
                        memcpy((char *)local_10i, (char *)((int)arg0 + local_4i), arg1 - local_4i);
                        memset((char *)(local_10i + (arg1 - local_4i)), 0, arg4 - arg1);
                    }
                }
            } else {
                memcpy((char *)local_Cd, (char *)arg0, local_4i);
                if (local_10i) {
                    memcpy((char *)local_10i, (char *)((int)arg0 + local_4i), local_8e);
                }
            }
            func_00740F2D(((Com19_4 *)arg2)->m19(local_Cd, local_4i, local_10i, local_8e), "C:\\lib\\src\\sound\\sound.cpp", 0x791);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073D6A0 ff7 func_0073D6A0 */
int func_0073D6A0(S_0073D6A0_8 *arg0)
{
    int local_2C;
    int local_28h;
    u16 local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    u16 local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_0073D6A0_m4 *local_4i;

    local_24f = 0;
    local_4i = 0;
    if (D_00DD7A38) {
        func_0067DC07(4, (int)&local_20g, (S_0067DC07_10 *)D_00DD7A38);
        if (local_20g != 0x46464952) {
            return 0;
        }
        func_0067DC07(4, (int)&local_28h, (S_0067DC07_10 *)D_00DD7A38);
        local_28h += 4;
        func_0067DC07(4, (int)&local_20g, (S_0067DC07_10 *)D_00DD7A38);
        if (local_20g != 0x45564157) {
            return 0;
        }
        func_0067DC07(4, (int)&local_1Ch, (S_0067DC07_10 *)D_00DD7A38);
        if (local_1Ch != 0x20746d66) {
            return 0;
        }
        func_0067DC07(4, (int)&local_18b, (S_0067DC07_10 *)D_00DD7A38);
        func_0067DC07(16, (int)&local_14p, (S_0067DC07_10 *)D_00DD7A38);
        switch (local_14p) {
        case 1:
            arg0->f18 = (S_0073D6A0_8_18 *)func_0065F871(18, "C:\\lib\\src\\sound\\sound.cpp", 0x7b4);
            if (arg0->f18) {
                break;
            }
            return 0;
        case 2:
            func_0067DC07(2, (int)&local_24f, (S_0067DC07_10 *)D_00DD7A38);
            arg0->f18 = (S_0073D6A0_8_18 *)func_0065F871(local_24f + 18, "C:\\lib\\src\\sound\\sound.cpp", 0x7bb);
            if (!arg0->f18) {
                return 0;
            }
            arg0->f18->f10 = local_24f;
            func_0067DC07(local_24f, (int)arg0->f18 + 18, (S_0067DC07_10 *)D_00DD7A38);
            func_0067DC07(4, (int)&local_1Ch, (S_0067DC07_10 *)D_00DD7A38);
            func_0067DC07(4, (int)&local_18b, (S_0067DC07_10 *)D_00DD7A38);
            local_4i = (S_0073D6A0_m4 *)func_0065F871(local_18b, "C:\\lib\\src\\sound\\sound.cpp", 0x7c2);
            if (local_4i) {
                func_0067DC07(local_18b, (int)local_4i, (S_0067DC07_10 *)D_00DD7A38);
            }
            func_0065F610((int)local_4i, "C:\\lib\\src\\sound\\sound.cpp", 0x7c6);
        }
        *(Block16 *)arg0->f18 = *(Block16 *)&local_14p;
        func_0067DC07(4, (int)&local_1Ch, (S_0067DC07_10 *)D_00DD7A38);
        if (local_1Ch != 0x61746164) {
            return 0;
        }
        func_0067DC07(4, (int)&local_18b, (S_0067DC07_10 *)D_00DD7A38);
        arg0->f00 = local_18b;
        arg0->f04 = func_0067DE01((S_0067DC07_10 *)D_00DD7A38);
        func_0067DE6A((S_0067DC07_10 *)D_00DD7A38, arg0->f04 + local_18b);
        arg0->f08 = 0;
        while (func_0067DC07(4, (int)&local_1Ch, (S_0067DC07_10 *)D_00DD7A38)) {
            func_0067DC07(4, (int)&local_18b, (S_0067DC07_10 *)D_00DD7A38);
            local_4i = (S_0073D6A0_m4 *)func_0065F871(local_18b, "C:\\lib\\src\\sound\\sound.cpp", 0x7d8);
            func_0067DC07(local_18b, (int)local_4i, (S_0067DC07_10 *)D_00DD7A38);
            if (local_1Ch == 0x6c706d73) {
                arg0->f08 = 1;
                arg0->f0C = local_4i->f2C;
                arg0->f14 = local_4i->f30;
                switch (arg0->f18->f00) {
                case 1:
                    arg0->f0C = arg0->f18->f0C * arg0->f0C;
                    break;
                case 2:
                    local_2C = arg0->f18->f02 * 2;
                    arg0->f10 = arg0->f0C * local_2C;
                    arg0->f14 *= local_2C;
                    arg0->f0C = 0;
                }
            }
            func_0065F610((int)local_4i, "C:\\lib\\src\\sound\\sound.cpp", 0x7f1);
        }
        func_0067DE6A((S_0067DC07_10 *)D_00DD7A38, arg0->f04);
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Plays a piece of music from a wave file.
 * HOW: Leaves at once if sound is off, the number is not 1 to 98, or the piece is already
 * playing. Pieces 1 and 2 are the same music, so one does not take the other's place. The
 * running music is stopped, the file's path is put together and opened, the volume is set and
 * the stream started.
 * Entry: number of the piece, one value that is not used.
 * Exit: the piece plays, or its stream is closed again. */
/* @implements 0x0073DA7D ff7 func_0073DA7D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073DA7D(int arg0, int arg1)
{
    int local_4i;

    if (!D_00DD1708 || (arg0 > 98 || arg0 <= 0)) {
        return;
    }
    switch (arg0) {
    case 1:
        D_00DCFAE0 = 1;
        if (D_00DD78D4 && D_00DD78A0 == 2) {
            return;
        }
        break;
    case 2:
        if (D_00DD78D4 && D_00DD78A0 == 1) {
            return;
        }
    }
    if (D_00DD78D4 && D_00DD78A0 == arg0) {
        func_006648F0("song is already playing...\n");
    } else {
        func_0073C700();
        func_0073F6AA();
        D_00DD78A0 = arg0;
        if (!D_00DD7670[arg0]) {
            return;
        }
        if (&D_00DD7AC0) {
            strcpy(D_00DD77FC, (char *)&D_00DD7AC0);
            strcat(D_00DD77FC, "\\");
            strcat(D_00DD77FC, (char *)D_00DD7670[arg0]);
        } else {
            strcpy(D_00DD77FC, (char *)D_00DD7670[arg0]);
        }
        strcat(D_00DD77FC, ".wav");
        if (func_0073D084()) {
            D_00DD15E8 = 0;
            local_4i = D_00DD7B40 * D_00DD7B6C / 100;
            local_4i = local_4i;
            func_00740A32(D_00DD78C0, D_00958D20[local_4i]);
            D_00DD78D4 = 1;
            if (D_00DD7B7C) {
                D_00DD7B7C = 0;
                func_0073E910(127, D_00DD15D0);
            }
            func_00740955(D_00DD78C0, 1);
            func_0073C6A2();
        } else {
            func_0073CEFD((S_0073D1F1_8 *)&D_00DD78C0);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073DCAD ff7 func_0073DCAD */
void func_0073DCAD(void)
{
    if (!D_00DD1708) {
        return;
    }
    func_0073C700();
    func_0073F6AA();
    D_00DD7B7C = 0;
    D_00DD15E8 = 0;
    if (D_00DD7A38) {
        func_0067D601(D_00DD7A38);
        D_00DD7A38 = 0;
    }
}

/* @draft 0x0073DCFC ff7 func_0073DCFC */
int func_0073DCFC(void)
{
    if (!D_00DD1708) {
        return 0;
    }
    return D_00DD78D4;
}

/* @draft 0x0073DD13 ff7 func_0073DD13 */
void func_0073DD13(void)
{
    if (!D_00DD1708) {
    } else {
        EnterCriticalSection((int)D_00DD7B50);
        if (D_00DD78C0) {
            D_00DD78D8 = 1;
            func_007409C0(D_00DD78C0);
        }
        LeaveCriticalSection((int)D_00DD7B50);
    }
}

/* @draft 0x0073DD5A ff7 func_0073DD5A */
void func_0073DD5A(void)
{
    if (!D_00DD1708) {
    } else {
        EnterCriticalSection((int)D_00DD7B50);
        if (D_00DD78C0) {
            func_00740955(D_00DD78C0, 1);
            D_00DD78D8 = 0;
        }
        LeaveCriticalSection((int)D_00DD7B50);
    }
}

/* @draft 0x0073DDA3 ff7 func_0073DDA3 */
void func_0073DDA3(u8 arg0)
{
    int local_4i;

    for (local_4i = 1; local_4i <= 5; local_4i++) {
        func_0073DE0B(arg0, local_4i);
    }
}

/* @draft 0x0073DDD5 ff7 func_0073DDD5 */
void func_0073DDD5(u8 arg0, u8 arg1)
{
    int local_4i;

    for (local_4i = 1; local_4i <= 5; local_4i++) {
        func_0073DF9A(arg0, local_4i, arg1);
    }
}

/* @draft 0x0073DE0B ff7 func_0073DE0B */
void func_0073DE0B(u8 arg0, int arg1)
{
    int local_84c;
    int local_80l[32];

    if (!D_00DD1708) {
    } else {
        if (arg0 > 127) {
            arg0 = 127;
        }
        if (arg1 < 1 || arg1 > 5) {
        } else {
            local_84c = arg1 - 1;
            arg0 = D_00DD7B44 * arg0 / 100;
            D_00DD22C8[local_84c].f00 = 0;
            D_00DD22C8[local_84c].f04 = arg0;
            D_00DD22C8[local_84c].f08 = arg0;
            if (!local_84c) {
                EnterCriticalSection((int)D_00DD15F0);
                if (D_00DD797C) {
                    func_00740A32(D_00DD797C, D_00958D20[arg0]);
                }
                LeaveCriticalSection((int)D_00DD15F0);
            }
            if (D_00DD22C8[local_84c].f44) {
                func_00740A32((int *)D_00DD22C8[local_84c].f44, D_00958D20[arg0]);
            }
            if (D_00DD22C8[local_84c].f48) {
                func_00740A32((int *)D_00DD22C8[local_84c].f48, D_00958D20[arg0]);
            }
            sprintf((int)local_80l, (int)"SET VOLUME %d: %d\n", arg1, arg0);
            func_006648F0((char *)(int)local_80l);
        }
    }
}

/* @draft 0x0073DF9A ff7 func_0073DF9A */
void func_0073DF9A(u8 arg0, int arg1, u8 arg2)
{
    int local_88e;
    int local_84[32];
    int local_4i;

    if (!D_00DD1708) {
    } else if (!arg2) {
        func_0073DE0B(arg0, arg1);
    } else {
        if (arg0 > 127) {
            arg0 = 127;
        }
        if (arg1 < 1 || arg1 > 5) {
        } else {
            local_88e = arg1 - 1;
            if (D_00DD22C8[local_88e].f04 != arg0) {
                D_00DD22C8[local_88e].f08 = arg0;
                D_00DD22C8[local_88e].f10 = 0;
                local_4i = arg0 - D_00DD22C8[local_88e].f04;
                D_00DD22C8[local_88e].f0C = (int)((float)local_4i / ((float)arg2 / 60.0));
                D_00DD22C8[local_88e].f00 = 0;
                D_00DD7A3C = 1;
            }
            sprintf((int)local_84, (int)"SET VOLUME TRANS %d: %d, step=%d\n", arg1, arg0, arg2);
            func_006648F0((char *)(int)local_84);
        }
    }
}

/* @draft 0x0073E0F1 ff7 func_0073E0F1 */
void func_0073E0F1(u8 arg0)
{
    int local_4i;

    for (local_4i = 1; local_4i <= 5; local_4i++) {
        func_0073E159(arg0, local_4i);
    }
}

/* @draft 0x0073E123 ff7 func_0073E123 */
void func_0073E123(u8 arg0, u8 arg1)
{
    int local_4i;

    for (local_4i = 1; local_4i <= 5; local_4i++) {
        func_0073E25E(arg0, local_4i, arg1);
    }
}

/* @draft 0x0073E159 ff7 func_0073E159 */
void func_0073E159(u8 arg0, int arg1)
{
    int local_4i;

    if (!D_00DD1708) {
    } else if (arg0 < 0 || arg0 > 127) {
    } else if (arg1 < 1 || arg1 > 5) {
    } else {
        local_4i = arg1 - 1;
        if (!local_4i) {
            EnterCriticalSection((int)D_00DD15F0);
            func_007409EA(D_00DD797C, D_00958F20[arg0] * D_00DD7B4C);
            LeaveCriticalSection((int)D_00DD15F0);
        }
        D_00DD22C8[local_4i].f18 = arg0;
        D_00DD22C8[local_4i].f1C = arg0;
        D_00DD22C8[local_4i].f14 = 0;
        if (D_00DD22C8[local_4i].f44) {
            func_007409EA((int *)D_00DD22C8[local_4i].f44, D_00958F20[arg0] * D_00DD7B4C);
        }
    }
}

/* @draft 0x0073E25E ff7 func_0073E25E */
void func_0073E25E(u8 arg0, int arg1, u8 arg2)
{
    int local_8a;
    int local_4i;

    if (!D_00DD1708) {
    } else if (!arg2) {
        func_0073E159(arg0, arg1);
    } else if (arg0 < 0 || arg0 > 127) {
    } else if (arg1 < 1 || arg1 > 5) {
    } else {
        local_8a = arg1 - 1;
        if (D_00DD22C8[local_8a].f18 != arg0) {
            D_00DD22C8[local_8a].f1C = arg0;
            D_00DD22C8[local_8a].f24 = 0;
            local_4i = arg0 - D_00DD22C8[local_8a].f18;
            D_00DD22C8[local_8a].f20 = (int)((float)local_4i / ((float)arg2 / 60.0));
            D_00DD22C8[local_8a].f14 = 0;
            D_00DD7A3C = 1;
        }
    }
}

/* @draft 0x0073E36D ff7 func_0073E36D */
void func_0073E36D(u8 arg0)
{
    int local_4i;

    for (local_4i = 1; local_4i <= 5; local_4i++) {
        func_0073E3D5(arg0, local_4i);
    }
}

/* @draft 0x0073E39F ff7 func_0073E39F */
void func_0073E39F(u8 arg0, u8 arg1)
{
    int local_4i;

    for (local_4i = 1; local_4i <= 5; local_4i++) {
        func_0073E4C9(arg0, local_4i, arg1);
    }
}

/* @draft 0x0073E3D5 ff7 func_0073E3D5 */
void func_0073E3D5(s8 arg0, int arg1)
{
    int local_8a;
    int local_4i;

    if (!D_00DD1708) {
    } else {
        local_4i = arg0;
        if (local_4i < -128 || local_4i > 127) {
        } else if (arg1 < 1 || arg1 > 5) {
        } else {
            local_8a = arg1 - 1;
            D_00DD22C8[local_8a].f2C = local_4i;
            D_00DD22C8[local_8a].f30 = local_4i;
            D_00DD22C8[local_8a].f28 = 0;
            local_4i = func_0073E5BA(local_4i, D_00DD22C8[local_8a].f3C);
            if (!local_8a) {
                EnterCriticalSection((int)D_00DD15F0);
                if (D_00DD797C) {
                    func_00740A77(D_00DD797C, local_4i);
                }
                LeaveCriticalSection((int)D_00DD15F0);
            }
            if (D_00DD22C8[local_8a].f44) {
                func_00740A77((int *)D_00DD22C8[local_8a].f44, local_4i);
            }
        }
    }
}

/* @draft 0x0073E4C9 ff7 func_0073E4C9 */
void func_0073E4C9(s8 arg0, int arg1, u8 arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    if (!D_00DD1708) {
    } else if (!arg2) {
        func_0073E3D5(arg0, arg1);
    } else {
        local_4i = arg0;
        if (local_4i < -128 || local_4i > 127) {
        } else if (arg1 < 1 || arg1 > 5) {
        } else {
            local_Cb = arg1 - 1;
            if (D_00DD22C8[local_Cb].f2C != local_4i) {
                D_00DD22C8[local_Cb].f30 = local_4i;
                D_00DD22C8[local_Cb].f38 = 0;
                local_8 = local_4i - D_00DD22C8[local_Cb].f2C;
                D_00DD22C8[local_Cb].f34 = (int)((float)local_8 / ((float)arg2 / 60.0));
                D_00DD22C8[local_Cb].f28 = 0;
                D_00DD7A3C = 1;
            }
        }
    }
}

/* @draft 0x0073E5BA ff7 func_0073E5BA */
int func_0073E5BA(int arg0, int arg1)
{
    return arg0 < 0 ? arg1 + (int)((float)arg0 / 128.0 * ((float)arg1 / 2.0)) : arg1 + (int)((float)arg0 / 127.0 * (float)arg1);
}

/* @draft 0x0073E607 ff7 func_0073E607 */
void func_0073E607(int arg0, u8 arg1, int arg2)
{
    S_0073E607_m4 *local_4i;

    local_4i = (S_0073E607_m4 *)((arg0 - 1) * 84 + (int)&D_00DD22C8[0].f00);
    local_4i->f08 = 127;
    local_4i->f04 = 127;
    local_4i->f1C = arg1;
    local_4i->f18 = local_4i->f1C;
    local_4i->f30 = 0;
    local_4i->f2C = 0;
    local_4i->f3C = arg2;
}

/* @draft 0x0073E66B ff7 func_0073E66B */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073E66B(int arg0)
{
    if (arg0) {
        strcpy((char *)&D_00DD7A40, (char *)arg0);
    } else {
        D_00DD7A40 = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073E6A8 ff7 func_0073E6A8 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073E6A8(int arg0)
{
    if (arg0) {
        strcpy((char *)&D_00DD7AC0, (char *)arg0);
    } else {
        D_00DD7AC0 = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073E6E5 ff7 func_0073E6E5 */
void func_0073E6E5(int arg0, int arg1)
{
    int local_80l[32];

    if (!D_00DD1708) {
    } else {
        sprintf((int)local_80l, (int)"cross play music: %d\n", arg0);
        func_006648F0((char *)(int)local_80l);
        if (arg0 > 98) {
        } else {
            D_00DD7B7C = 0;
            D_00DD15E8 = 0;
            *(int *)&D_00DD15D0 = arg1;
            if (!arg0) {
                D_00DD15E8 = 1;
                func_0073E910(0, D_00DD15D0);
            } else {
                switch (arg0) {
                case 1:
                    arg0 = D_00DD78A0 == 2 ? 2 : 1;
                    break;
                case 2:
                    arg0 = D_00DD78A0 != 1 ? 2 : 1;
                }
                if (D_00DD78D4 && D_00DD78A0 == arg0) {
                    func_0073E910(127, D_00DD15D0);
                } else {
                    D_00DD7B7C = 1;
                    if (D_00DD78D4) {
                        D_00DD15D4 = arg0;
                        *(int *)&D_00DD15D0 /= 2;
                        func_0073E910(15, D_00DD15D0);
                    } else {
                        func_0073E829(0);
                        func_0073DA7D(arg0, 0);
                    }
                }
            }
        }
    }
}

/* @draft 0x0073E829 ff7 func_0073E829 */
void func_0073E829(u8 arg0)
{
    int local_80l[32];

    if (!D_00DD1708) {
    } else if (arg0 < 0 || arg0 > 127) {
    } else {
        sprintf((int)local_80l, (int)"set music volume: %d\n", arg0);
        func_006648F0((char *)(int)local_80l);
        D_00DD7B6C = arg0;
        D_00DD7B70 = arg0;
        D_00DD7B68 = 0;
        arg0 = D_00DD7B40 * arg0 / 100;
        arg0 = arg0;
        EnterCriticalSection((int)D_00DD7B50);
        if (D_00DD78C0) {
            func_00740A32(D_00DD78C0, D_00958D20[arg0]);
        }
        LeaveCriticalSection((int)D_00DD7B50);
    }
}

/* @draft 0x0073E910 ff7 func_0073E910 */
void func_0073E910(u8 arg0, u8 arg1)
{
    int local_80l[32];

    if (!D_00DD1708) {
    } else if (!arg1) {
        func_0073E829(arg0);
    } else if (arg0 < 0 || arg0 > 127) {
    } else {
        sprintf((int)local_80l, (int)"set music volume trans: %d->%d, step=%d\n", D_00DD7B6C, arg0, arg1);
        func_006648F0((char *)(int)local_80l);
        if (D_00DD7B6C != arg0) {
            D_00DD7B70 = arg0;
            D_00DD7B78 = 0;
            D_00DD7B74 = (int)((float)(arg0 - D_00DD7B6C) / ((float)arg1 / 60.0));
            D_00DD7B68 = 0;
            D_00DD7A3C = 1;
            func_0073ACD3();
        }
    }
}

/* @draft 0x0073EA21 ff7 func_0073EA21 */
void func_0073EA21(u8 arg0, u8 arg1, u8 arg2)
{
    int local_80l[32];

    if (!D_00DD1708) {
    } else if (!arg0) {
        func_0073E829(arg2);
    } else if (arg1 < 0 || arg1 > 127) {
    } else if (arg2 < 0 || arg2 > 127) {
    } else {
        sprintf((int)local_80l, (int)"fade music volume: %d->%d, step=%d\n", arg1, arg2, arg0);
        func_006648F0((char *)(int)local_80l);
        func_0073E829(arg1);
        func_0073E910(arg2, arg0);
    }
}

/* @draft 0x0073EAE8 ff7 func_0073EAE8 */
void func_0073EAE8(void)
{
}

/* @draft 0x0073EAED ff7 func_0073EAED */
void func_0073EAED(void)
{
}

/* @draft 0x0073EAF2 ff7 func_0073EAF2 */
void func_0073EAF2(void)
{
}

/* @draft 0x0073EAF7 ff7 func_0073EAF7 */
void func_0073EAF7(void)
{
}

/* @draft 0x0073EAFC ff7 func_0073EAFC */
void func_0073EAFC(void)
{
}

/* @draft 0x0073EB01 ff7 func_0073EB01 */
void func_0073EB01(void)
{
}

/* @draft 0x0073EB06 ff7 func_0073EB06 */
void func_0073EB06(void)
{
}

/* @draft 0x0073EB0B ff7 func_0073EB0B */
void func_0073EB0B(void)
{
}

/* @draft 0x0073EB10 ff7 func_0073EB10 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0073EB10(S_0073D1F1_8 *arg0)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28f;
    S_005F42BB_m4 *local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    S_0073D1F1_8_4 *local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    if (arg0->f18) {
        return 0;
    }
    local_10n = arg0->f04;
    if (arg0->f30 && (local_10n->f10 && arg0->f1C)) {
        return 0;
    }
    if (arg0->f34) {
        if (arg0->f14 && *arg0->f04->f18 == 2) {
            func_00740CFA(arg0->f44, (int)arg0 + 72);
            func_00740D21(arg0->f44);
        }
        func_0073CEFD(arg0);
        return 1;
    }
    if (arg0->f14) {
        ((Com4_2 *)arg0->f00)->m4((int)&local_4i, (int)&local_Cj);
        local_14a = arg0->f2C < local_4i ? local_4i - arg0->f2C : arg0->f0C - arg0->f2C + local_4i;
        if (arg0->f08 != 1 && (arg0->f30 && local_10n->f10)) {
            if (local_14a >= local_10n->f10) {
                arg0->f1C = 1;
                local_20e = local_10n->f14 - local_10n->f10;
                local_1Ce = local_10n->f10;
                local_24d = (S_005F42BB_m4 *)((int)arg0->f40 + local_10n->f14 - arg0->f20);
                arg0->f28 = 0;
                if (local_1Ce < arg0->f20) {
                    func_0073D517(local_24d, local_1Ce, arg0->f00, arg0->f28, local_1Ce);
                    local_1Ce = 0;
                } else {
                    func_0073D517(local_24d, arg0->f20, arg0->f00, arg0->f28, arg0->f20);
                    local_1Ce -= arg0->f20;
                    arg0->f28 += arg0->f20;
                    local_24d = (S_005F42BB_m4 *)((int)arg0->f40 + local_10n->f10);
                }
                while (local_1Ce) {
                    if (local_1Ce < local_20e) {
                        func_0073D517(local_24d, local_1Ce, arg0->f00, arg0->f28, local_1Ce);
                        local_1Ce = 0;
                    } else {
                        func_0073D517(local_24d, local_20e, arg0->f00, arg0->f28, local_20e);
                        local_1Ce -= local_20e;
                        arg0->f28 += local_20e;
                    }
                }
            }
            return 0;
        }
        local_18c = arg0->f28 < local_4i ? arg0->f0C - local_4i + arg0->f28 : arg0->f28 - local_4i;
        arg0->f2C = local_4i;
        arg0->f24 -= local_14a;
        while (local_18c <= arg0->f10 * 3) {
            if (arg0->f1C && !arg0->f30) {
                if (arg0->f24 <= 0) {
                    func_0073CEFD(arg0);
                    return 1;
                }
                if (func_007407F0(arg0->f00, arg0->f10, (int)&local_30, (int)&local_28f, (int)&local_34k, (int)&local_2Cl, arg0->f28)) {
                    memset((char *)local_30, 0, local_28f);
                    if (local_34k) {
                        memset((char *)local_34k, 0, local_2Cl);
                    }
                    func_007408B0(arg0->f00, local_30, local_28f, local_34k, local_2Cl);
                    arg0->f28 += arg0->f10;
                    if (arg0->f28 >= arg0->f0C) {
                        arg0->f28 -= arg0->f0C;
                    }
                }
                return 0;
            }
            switch (arg0->f08) {
            case 0:
                local_8h = func_0073D1F1(arg0, (S_0067DC07_10 *)D_00DD7A34);
                break;
            case 1:
                local_8h = func_0073D1F1(arg0, (S_0067DC07_10 *)D_00DD7A38);
            }
            local_18c += local_8h;
        }
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Plays a sound effect with its own place, volume and pitch.
 * HOW: Loads the effect if it is not in memory. The volume is scaled by the effects volume in
 * percent. If the sound buffer was lost it is loaded again and started once more.
 * Entry: number of the effect from 1, left to right place, volume, pitch.
 * Exit: the effect plays. Nothing is done if sound is off or there is no such effect. */
/* @implements 0x0073EF29 ff7 func_0073EF29 */
void func_0073EF29(int arg0, u8 arg1, u8 arg2, u8 arg3)
{
    int local_8a;
    S_0073EF29_m4 *local_4i;

    if (!D_00DD1708) {
        return;
    }
    local_8a = arg0 - 1;
    if (local_8a < 0 || local_8a > 750) {
        return;
    }
    local_4i = (S_0073EF29_m4 *)(local_8a * 28 + (int)&D_00DD246C[0].f00);
    if (!local_4i->f00) {
        return;
    }
    if (!D_00DD1710[local_8a]) {
        func_0073BEB3(arg0, 0);
    }
    if (D_00DD1710[local_8a]) {
        func_007408EA((int *)D_00DD1710[local_8a], 0);
        func_007409EA((int *)D_00DD1710[local_8a], D_00958F20[arg1] * D_00DD7B4C);
        arg2 = D_00DD7B44 * arg2 / 100;
        func_00740A32((int *)D_00DD1710[local_8a], D_00958D20[arg2]);
        func_00740A77((int *)D_00DD1710[local_8a], func_0073E5BA(arg3, *(int *)((char *)D_00DD246C[local_8a].f18 + 4)));
        if (func_00740955((int *)D_00DD1710[local_8a], local_4i->f08) == -1) {
            func_007407C6((int *)D_00DD1710[local_8a]);
            D_00DD1710[local_8a] = 0;
            func_0073BEB3(arg0, 0);
            func_007409EA((int *)D_00DD1710[local_8a], D_00958F20[arg1] * D_00DD7B4C);
            func_00740A32((int *)D_00DD1710[local_8a], D_00958D20[arg2]);
            func_00740A77((int *)D_00DD1710[local_8a], func_0073E5BA(arg3, *(int *)((char *)D_00DD246C[local_8a].f18 + 4)));
            func_00740955((int *)D_00DD1710[local_8a], local_4i->f08);
        }
    }
}

/* @draft 0x0073F14F ff7 func_0073F14F */
void func_0073F14F(int arg0)
{
    int local_8a;
    S_0073F14F_m4 *local_4i;

    if (!D_00DD1708) {
    } else {
        local_8a = arg0 - 1;
        if (local_8a < 0 || local_8a > 750) {
        } else {
            local_4i = (S_0073F14F_m4 *)(local_8a * 28 + (int)&D_00DD246C[0].f00);
            if (!local_4i->f00) {
            } else {
                if (!D_00DD1710[local_8a]) {
                    func_0073BEB3(arg0, 0);
                }
                if (D_00DD1710[local_8a]) {
                    func_007408EA((int *)D_00DD1710[local_8a], 0);
                    if (func_00740955((int *)D_00DD1710[local_8a], local_4i->f08) == -1) {
                        func_007407C6((int *)D_00DD1710[local_8a]);
                        D_00DD1710[local_8a] = 0;
                        func_0073BEB3(arg0, 0);
                        func_00740955((int *)D_00DD1710[local_8a], local_4i->f08);
                    }
                }
            }
        }
    }
}

/* @draft 0x0073F24D ff7 func_0073F24D */
void func_0073F24D(int arg0)
{
    int local_4i;

    if (!D_00DD1708) {
    } else {
        local_4i = arg0 - 1;
        if (local_4i < 0 || local_4i > 750) {
        } else if (D_00DD1710[local_4i]) {
            func_007409C0((int *)D_00DD1710[local_4i]);
            func_007408EA((int *)D_00DD1710[local_4i], 0);
        }
    }
}

/* @draft 0x0073F2AF ff7 func_0073F2AF */
void func_0073F2AF(int arg0)
{
    int local_4i;

    if (!D_00DD1708) {
    } else {
        local_4i = arg0 - 1;
        if (local_4i < 0 || local_4i > 750) {
        } else if (D_00DD1710[local_4i]) {
            func_007409C0((int *)D_00DD1710[local_4i]);
        }
    }
}

/* @draft 0x0073F2FC ff7 func_0073F2FC */
void func_0073F2FC(int arg0)
{
    int local_4i;

    if (!D_00DD1708) {
    } else {
        local_4i = arg0 - 1;
        if (local_4i < 0 || local_4i > 750) {
        } else if (D_00DD1710[local_4i]) {
            if (D_00DD246C[local_4i].f08) {
                func_00740955((int *)D_00DD1710[local_4i], 1);
            } else {
                if (func_00740918((int *)D_00DD1710[local_4i])) {
                    func_00740955((int *)D_00DD1710[local_4i], 0);
                }
            }
        }
    }
}

/* WHAT IT DOES: Sets the volume of a sound effect.
 * HOW: The volume is held to 127 and scaled by the effects volume in percent.
 * Entry: number of the effect from 1, volume.
 * Exit: the volume is set if the effect is in memory. */
/* @implements 0x0073F38B ff7 func_0073F38B */
void func_0073F38B(int arg0, u8 arg1)
{
    int local_4i;

    if (!D_00DD1708) {
        return;
    }
    local_4i = arg0 - 1;
    if (local_4i < 0 || local_4i > 750) {
        return;
    }
    if (arg1 > 127) {
        arg1 = 127;
    }
    if (D_00DD1710[local_4i]) {
        arg1 = D_00DD7B44 * arg1 / 100;
        func_00740A32((int *)D_00DD1710[local_4i], D_00958D20[arg1]);
    }
}

/* @draft 0x0073F417 ff7 func_0073F417 */
void func_0073F417(int arg0, u8 arg1)
{
    int local_4i;

    if (!D_00DD1708) {
    } else {
        local_4i = arg0 - 1;
        if (local_4i < 0 || local_4i > 750) {
        } else {
            if (arg1 > 127) {
                arg1 = 127;
            }
            if (D_00DD1710[local_4i]) {
                func_007409EA((int *)D_00DD1710[local_4i], D_00958F20[arg1] * D_00DD7B4C);
            }
        }
    }
}

/* @draft 0x0073F48D ff7 func_0073F48D */
void func_0073F48D(int arg0, u8 arg1)
{
    int local_4i;

    if (!D_00DD1708) {
    } else {
        local_4i = arg0 - 1;
        if (local_4i < 0 || local_4i > 750) {
        } else if (D_00DD1710[local_4i]) {
            func_00740A77((int *)D_00DD1710[local_4i], func_0073E5BA(arg1, *(int *)((char *)D_00DD246C[local_4i].f18 + 4)));
        }
    }
}

/* @draft 0x0073F4FD ff7 func_0073F4FD */
void func_0073F4FD(int arg0)
{
    D_00DD7B44 = arg0;
}

/* @draft 0x0073F50A ff7 func_0073F50A */
void func_0073F50A(int arg0)
{
    D_00DD7B40 = arg0;
    func_0073E829(D_00DD7B6C);
}

/* @draft 0x0073F526 ff7 func_0073F526 */
int func_0073F526(void)
{
    return D_00DD7B44;
}

/* @draft 0x0073F530 ff7 func_0073F530 */
int func_0073F530(void)
{
    return D_00DD7B40;
}

/* @draft 0x0073F53A ff7 func_0073F53A */
int func_0073F53A(void)
{
    return 0;
}

/* @draft 0x0073F541 ff7 func_0073F541 */
int func_0073F541(void)
{
    return 0;
}

/* @draft 0x0073F548 ff7 func_0073F548 */
void func_0073F548(void)
{
}

/* @draft 0x0073F54D ff7 func_0073F54D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073F54D(char *arg0)
{
    int local_4i;

    memset((char *)&D_00DD1608[0].f00, 0, 256);
    for (local_4i = 0; local_4i < 16; local_4i++) {
        if (!*(int *)((char *)arg0 + local_4i * 4)) {
            break;
        }
        *(Block16 *)((char *)D_00DD1608 + local_4i * 16) = *(Block16 *)*(int *)((char *)arg0 + local_4i * 4);
    }
    func_0073FB89(&D_00DD1608[0].f00);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073F5C4 ff7 func_0073F5C4 */
void func_0073F5C4(u8 arg0, int arg1)
{
    int local_4i;

    func_0073FDCD(arg1);
    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_00DD15D8[local_4i] = *(int *)((char *)D_00DD1608 + arg1 * 16 + local_4i * 4);
        func_0073EF29(D_00DD15D8[local_4i], arg0, 127, 0);
    }
}

/* @draft 0x0073F627 ff7 func_0073F627 */
int func_0073F627(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = arg0 - 1;
    if (local_4i < 0 || local_4i > 750) {
        return 0;
    }
    if (D_00DD1710[local_4i]) {
        ((Com9_1 *)D_00DD1710[local_4i])->m9((int)&local_8a);
        return local_8a & 1;
    }
    return 0;
}

/* @draft 0x0073F682 ff7 func_0073F682 */
void func_0073F682(void)
{
    EnterCriticalSection((int)D_00DD15F0);
    func_0073CEFD((S_0073D1F1_8 *)&D_00DD797C);
    LeaveCriticalSection((int)D_00DD15F0);
}

/* @draft 0x0073F6AA ff7 func_0073F6AA */
void func_0073F6AA(void)
{
    EnterCriticalSection((int)D_00DD7B50);
    func_0073CEFD((S_0073D1F1_8 *)&D_00DD78C0);
    LeaveCriticalSection((int)D_00DD7B50);
}

/* @draft 0x0073F6D2 ff7 func_0073F6D2 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073F6D2(void)
{
    int local_2Ck[5];
    int local_18f;
    int local_14d;
    int local_10c;
    s16 local_Ch[2];
    int local_8g;
    int local_4i;

    D_00DD15CC = 0;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007ADD50, 0, 0x20019, (int)&local_4i)) {
        local_8g = 256;
        local_14d = D_00959640;
        local_10c = D_00959644;
        local_Ch[0] = D_00959648;
        *(u8 *)((char *)local_Ch + 2) = D_0095964A;
        if (!RegQueryValueExA(local_4i, (int)&local_14d, 0, (int)&local_18f, (int)local_2Ck, (int)&local_8g)) {
            if (!strcmp((char *)(int)local_2Ck, "DISABLED")) {
                D_00DD15CC = 0;
            }
            if (!strcmp((char *)(int)local_2Ck, "ENABLED")) {
                D_00DD15CC = 1;
            }
        }
        RegCloseKey(local_4i);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073F79D ff7 func_0073F79D */
int func_0073F79D(void)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    if (!D_00DD1708) {
        return 0;
    }
    if (D_00DD797C) {
        return 1;
    }
    for (local_4i = 0; local_4i < 5; local_4i++) {
        if (D_00DD22C8[local_4i].f44 && func_00740918((int *)D_00DD22C8[local_4i].f44)) {
            return 1;
        }
    }
    return 0;
}

/* @draft 0x0073F816 ff7 func_0073F816 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073F816(S_0073F816_m8 *arg0, S_0073B320_m4 *arg1)
{
    int local_2Ck[5];
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    S_0073F816_m8 *local_8g;
    int local_4i;

    local_8g = arg0;
    if (func_007407F0(arg1->f44, local_8g->f00, (int)&local_14d, (int)&local_Ch, 0, 0, 0)) {
        local_18f = local_8g->f14 - local_8g->f10;
        func_00740AD0(local_8g->f00, arg0->f18, (S_00740AD0_10 *)(int)local_2Ck);
        arg1->f48 = func_00740700(local_18f, (int)local_2Ck);
        if (arg1->f48 && func_007407F0(arg1->f48, local_18f, (int)&local_4i, (int)&local_10c, 0, 0, 0)) {
            memcpy((char *)local_4i, (char *)(local_14d + local_8g->f10), local_18f);
            func_007408B0(arg1->f48, local_4i, local_10c, 0, 0);
        }
        func_007408B0(arg1->f44, local_14d, local_Ch, 0, 0);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073F914 ff7 func_0073F914 */
void __stdcall func_0073F914(int arg0, int arg1, S_0073F914_m4 *arg2, int arg3, int arg4)
{
    S_0073F914_m4 *local_4i;

    local_4i = arg2;
    EnterCriticalSection((int)D_00DD7B80);
    if (local_4i->f4C && local_4i->f48) {
        func_00740955(local_4i->f48, 1);
        func_007409C0(local_4i->f44);
    }
    LeaveCriticalSection((int)D_00DD7B80);
}

/* @draft 0x0073F96C ff7 func_0073F96C */
void func_0073F96C(void)
{
    int local_4i;

    if (!D_00DD1708) {
    } else {
        for (local_4i = 0; local_4i < 5; local_4i++) {
            D_00DD22C8[local_4i].f50 = 0;
            if (!D_00DD22C8[local_4i].f08) {
                func_0073B320(64, 0, local_4i + 1);
                continue;
            }
            if (D_00DD22C8[local_4i].f44 && D_00DD246C[local_4i].f08) {
                if (func_00740918((int *)D_00DD22C8[local_4i].f44)) {
                    D_00DD22C8[local_4i].f50 = D_00DD22C8[local_4i].f40;
                } else {
                    if (D_00DD22C8[local_4i].f48 && func_00740918((int *)D_00DD22C8[local_4i].f48)) {
                        D_00DD22C8[local_4i].f50 = D_00DD22C8[local_4i].f40;
                    }
                }
            }
        }
    }
}

/* @draft 0x0073FA6F ff7 func_0073FA6F */
void func_0073FA6F(void)
{
    int local_4i;

    if (!D_00DD1708) {
    } else {
        for (local_4i = 0; local_4i < 5; local_4i++) {
            func_0073B320(64, D_00DD22C8[local_4i].f50, local_4i + 1);
        }
    }
}

/* @draft 0x0073FABA ff7 func_0073FABA */
void func_0073FABA(void)
{
    int local_4i;

    if (!D_00DD1708) {
    } else {
        for (local_4i = 0; local_4i < 5; local_4i++) {
            D_00DD22C8[local_4i].f50 = 0;
        }
    }
}
