#include "game.h"

/* @draft 0x0076C520 ff7 func_0076C520 */
void func_0076C520(void)
{
}

/* @draft 0x0076C525 ff7 func_0076C525 */
void func_0076C525(void)
{
    D_00E62C4C->f00 = 16;
    D_00E62C4C->f04 = 61;
    func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, 0, 0, 0, 0, 0, 0, 0);
    func_0076C5DF();
    func_0076D45E();
    D_00E651F0 = 0;
    D_00E64D9C = 0;
    D_00E64DA0 = D_00E64D9C;
    D_00E644D8 = D_00E64DA0;
    D_00E64D94 = 0;
    D_00E64D88 = -1;
    D_00E64D84 = D_00E64D88;
    D_00E64D80[0] = D_00E64D84;
    D_00E64D8C = D_00E64D80[0];
    D_00E651EC = 0;
}

/* @draft 0x0076C5DF ff7 func_0076C5DF */
void func_0076C5DF(void)
{
    D_00E64938 = 900;
    D_00E64934 = 240;
    D_00E6493C = 320;
}

/* @draft 0x0076C602 ff7 func_0076C602 */
void func_0076C602(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    D_00E651E8 = 0;
    D_00E626F0 = 0;
    func_0076DFA4(1);
    if (D_00E626D4 > 255 && D_00E62BBC > 0) {
        D_00E62BBC = 0;
        *D_00E644E0 -= *(int *)((char *)D_0096BB00 + D_00E62718 * 16 + D_00E651F0 * 4);
        D_00E2CD28 = 2;
    }
    if (D_00E2CD28 == 1) {
        D_00E62600++;
        D_00E644D8++;
        func_007642F9();
        if (D_00E62C08 != D_00E626E8) {
            if (D_00E62C08 & 0x800) {
                D_00E62BBC = 16;
            }
            D_00E644D8 = 0;
            if (D_00E62C08 & 4) {
                D_00E62C0C--;
                if (D_00E62C0C < 0) {
                    D_00E62C0C = 5;
                }
                D_00E651E8 = -1;
            }
            if (D_00E62C08 & 1 || D_00E62C08 & 8) {
                D_00E62C0C++;
                if (D_00E62C0C >= 6) {
                    D_00E62C0C = 0;
                }
                D_00E651E8 = -1;
            }
            if ((D_00E62C08 & 0x20 || D_00E62C08 & 0x100) && !D_00E62710) {
                D_00E651E8 = -1;
                for (local_8e = 0; local_8e < 3; local_8e++) {
                    D_00E64D94++;
                    if (D_00E64D94 > 2) {
                        D_00E64D94 = 0;
                    }
                    if (D_00E64D80[D_00E64D94] == D_00E64DA0 * 10 + D_00E64D9C) {
                        *(u8 *)((char *)D_00E62650 + D_00E64DA0 * 24 + D_00E64D9C * 8 + 5) = 2;
                        D_00E64D80[D_00E64D94] = -1;
                        break;
                    }
                }
                if (local_8e == 3) {
                    for (local_8e = 0; local_8e < 3; local_8e++) {
                        D_00E64D94++;
                        if (D_00E64D94 > 2) {
                            D_00E64D94 = 0;
                        }
                        if (D_00E64D80[D_00E64D94] == -1 || D_00E64D80[D_00E64D94] == D_00E64DA0 * 10 + D_00E64D9C) {
                            *(u8 *)((char *)D_00E62650 + D_00E64DA0 * 24 + D_00E64D9C * 8 + 5) = 1;
                            D_00E64D80[D_00E64D94] = D_00E64DA0 * 10 + D_00E64D9C;
                            break;
                        }
                    }
                    if (local_8e == 3) {
                        D_00E64D94++;
                        if (D_00E64D94 > 2) {
                            D_00E64D94 = 0;
                        }
                        local_Cd = D_00E64D80[D_00E64D94] / 10;
                        local_10i = D_00E64D80[D_00E64D94] % 10;
                        *(u8 *)((char *)D_00E62650 + local_Cd * 24 + local_10i * 8 + 5) = 2;
                        *(u8 *)((char *)D_00E62650 + D_00E64DA0 * 24 + D_00E64D9C * 8 + 5) = 1;
                        D_00E64D80[D_00E64D94] = D_00E64DA0 * 10 + D_00E64D9C;
                    }
                }
                D_00E651F0 = 0;
                for (local_4i = 0; local_4i < 3; local_4i++) {
                    if (D_00E64D80[local_4i] != -1) {
                        D_00E651F0++;
                    }
                }
                if (*D_00E644E0 - *(int *)((char *)D_0096BB00 + D_00E62718 * 16 + D_00E651F0 * 4) > *D_00E644E0) {
                    *(u8 *)((char *)D_00E62650 + D_00E64DA0 * 24 + D_00E64D9C * 8 + 5) = 2;
                    D_00E64D80[D_00E64D94] = -1;
                    D_00E651F0--;
                }
            }
        }
        if (!D_00E62710 && D_00E626E8 != D_00E62C08) {
            if (D_00E62C08 & 0x8000) {
                D_00E64DA0--;
                if (D_00E64DA0 < 0) {
                    D_00E64DA0 = 4;
                }
                D_00E651E8 = -1;
            }
            if (D_00E62C08 & 0x2000) {
                D_00E64DA0++;
                if (D_00E64DA0 > 4) {
                    D_00E64DA0 = 0;
                }
                D_00E651E8 = -1;
            }
            if (D_00E62C08 & 0x1000) {
                D_00E64D9C--;
                if (D_00E64D9C < 0) {
                    D_00E64D9C = 2;
                }
                D_00E651E8 = -1;
            }
            if (D_00E62C08 & 0x4000) {
                D_00E64D9C++;
                if (D_00E64D9C > 2) {
                    D_00E64D9C = 0;
                }
                D_00E651E8 = -1;
            }
        }
        D_00E626E8 = D_00E62C08;
        if (D_00E651E8) {
            D_00E62C4C->f00 = 32;
            D_00E62C4C->f04 = 64;
            D_00E62C4C->f08 = 1;
            func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, D_00E62C4C->f08, 0, 0, 0, 0, 0, 0);
            D_00E651E8 = 0;
        }
        func_00770552((S_00770552_8 *)D_0096CBA8);
        func_00770552((S_00770552_8 *)D_0096CBF0);
        func_0076D0BD(D_00E62C0C);
        for (local_4i = 0; local_4i < 10; local_4i++) {
            if ((local_4i == 6 || local_4i == 7) && (D_00E2CD30 == 1 || D_00E2CD30 == 2)) {
                D_0096D868[local_4i].f00 = 26;
            }
            func_00770619((S_00770619_8 *)(D_00E2D08C + local_4i * 72));
            D_00E626F0++;
        }
        D_00E626F0++;
        for (local_4i = 0; local_4i < D_00E2D078; local_4i++) {
            func_00770619((S_00770619_8 *)(D_00E2D084 + local_4i * 72));
            D_00E626F0++;
        }
        func_00770619((S_00770619_8 *)(D_00E2D094 + D_00E62C0C * 72));
        D_00E626F0++;
        ((int (*)(int, int, int))D_00E2D0A4)(*D_00E644E0 - *(int *)((char *)D_0096BB00 + D_00E62718 * 16 + D_00E651F0 * 4), 276, 214);
        ((int (*)(int, int, int))D_00E2D0A4)(D_00E62740[D_00E62C0C].f58 / 34, 284, 43);
        ((int (*)(int, int, int))D_00E2D0A4)(D_00E62740[D_00E62C0C].f68 / 10, 284, 66);
        func_0076F47D();
        func_0076F5CB((S_006EBCC3_10 *)(D_00E62C0C * 164 + (int)&D_00E62740[0].f88), 6, 240, 88);
        func_0076F61A();
        func_0077147A();
    }
}

/* @draft 0x0076CD3C ff7 func_0076CD3C */
void func_0076CD3C(u32 arg0, int arg1, s16 arg2)
{
    int local_324i[2];
    u16 local_31Ck;
    float local_318e[2];
    s16 local_310e[386];
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = 0;
    D_00E626F0++;
    if (!arg0) {
        local_8g = 0;
        *(Block72 *)((char *)local_324i + local_8g * 72) = *(Block72 *)D_0096CCC8;
        *(s16 *)((char *)local_310e + local_8g * 72) = arg1;
        *(s16 *)((char *)local_310e + local_8g * 72 + 2) = arg2;
        func_00770619((S_00770619_8 *)(int)local_324i);
        D_00E626F0++;
    } else {
        for (local_8g = 0; local_8g < 11 && !local_4i; local_8g++) {
            *(Block72 *)((char *)local_324i + local_8g * 72) = *(Block72 *)D_0096CCC8;
            local_Ch = arg0 % 10;
            *(s16 *)((char *)local_310e + local_8g * 72) = arg1 - local_8g * 12;
            *(s16 *)((char *)local_310e + local_8g * 72 + 2) = arg2;
            if (arg0) {
                *(s16 *)((char *)&local_31Ck + local_8g * 72) = local_Ch * 16 + 8;
                *(float *)((char *)local_318e + local_8g * 72) = (float)*(u16 *)((char *)&local_31Ck + local_8g * 72) / 256.0f;
            } else {
                local_4i = 1;
            }
            if (arg0 > 0) {
                arg0 /= 10;
                func_00770619((S_00770619_8 *)((int)local_324i + local_8g * 72));
                D_00E626F0++;
            }
        }
    }
}

/* @draft 0x0076CEDB ff7 func_0076CEDB */
void func_0076CEDB(u32 arg0, int arg1, s16 arg2)
{
    int local_324i[2];
    u16 local_31Ck;
    float local_318e[2];
    s16 local_310e[386];
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = 0;
    D_00E626F0++;
    if (!arg0) {
        local_8g = 0;
        *(Block72 *)((char *)local_324i + local_8g * 72) = *(Block72 *)D_0096CC38;
        *(s16 *)((char *)local_310e + local_8g * 72) = arg1;
        *(s16 *)((char *)local_310e + local_8g * 72 + 2) = arg2;
        func_00770619((S_00770619_8 *)(int)local_324i);
        D_00E626F0++;
    } else {
        for (local_8g = 0; local_8g < 11 && !local_4i; local_8g++) {
            local_Ch = arg0 % 10;
            if (local_Ch < 7) {
                *(Block72 *)((char *)local_324i + local_8g * 72) = *(Block72 *)D_0096CC38;
            } else {
                *(Block72 *)((char *)local_324i + local_8g * 72) = *(Block72 *)D_0096CC80;
            }
            *(s16 *)((char *)local_310e + local_8g * 72) = arg1 - local_8g * 12;
            *(s16 *)((char *)local_310e + local_8g * 72 + 2) = arg2;
            if (arg0) {
                if (local_Ch < 7) {
                    *(s16 *)((char *)&local_31Ck + local_8g * 72) = local_Ch * 32 + 16;
                } else {
                    *(s16 *)((char *)&local_31Ck + local_8g * 72) = (local_Ch - 7) * 32 + 120;
                }
                *(float *)((char *)local_318e + local_8g * 72) = (float)*(u16 *)((char *)&local_31Ck + local_8g * 72) / 256.0f;
            } else {
                local_4i = 1;
            }
            if (arg0 > 0) {
                arg0 /= 10;
                func_00770619((S_00770619_8 *)((int)local_324i + local_8g * 72));
                D_00E626F0++;
            }
        }
    }
}

/* @draft 0x0076D0BD ff7 func_0076D0BD */
void func_0076D0BD(int arg0)
{
    int unused_D4l[18];
    S_00765360_m208 *local_8Ci;
    int unused_88l[4];
    S_00765360_m208 *local_78e;
    int unused_74i[16];
    S_0076D0BD_m34 *local_34b;
    int unused_30l;
    int local_2Cd;
    int unused_28h;
    int local_24l;
    int unused_20g[8];

    local_34b = (S_0076D0BD_m34 *)(arg0 * 164 + (int)&D_00E62740[0].f00);
    if (local_34b->f4C == 2) {
        local_24l = 1;
    } else {
        local_24l = 0;
    }
    local_78e = (S_00765360_m208 *)((int)D_00E62FD0 + local_34b->f92 * 60);
    local_8Ci = (S_00765360_m208 *)((int)D_00E62FD0 + local_34b->f90 * 60);
    if (D_00E62C08 & 2) {
        local_2Cd = D_00E62C08 >> 16;
        if (local_2Cd & 0x8000) {
            D_00E651E4++;
        }
        if (local_2Cd & 0x2000) {
            D_00E651E4--;
        }
        if (local_2Cd & 0x1000) {
            D_0096BB50++;
        }
        if (local_2Cd & 0x4000) {
            D_0096BB50--;
        }
        if (local_2Cd & 4) {
            D_0096BB54++;
        }
        if (local_2Cd & 1) {
            D_0096BB54--;
        }
        if (local_2Cd & 8) {
            D_00E64938 -= 20;
            if (D_00E64938 < 150) {
                D_00E64938 = 150;
            }
        }
        if (local_2Cd & 2) {
            D_00E64938 += 20;
            if (D_00E64938 > 0x800) {
                D_00E64938 = 0x800;
            }
        }
        if (local_2Cd & 0x80) {
            D_00E6493C -= 20;
            if (D_00E6493C < -0x400) {
                D_00E6493C = -0x400;
            }
        }
        if (local_2Cd & 0x20) {
            D_00E6493C += 20;
            if (D_00E6493C > 0x400) {
                D_00E6493C = 0x400;
            }
        }
        if (local_2Cd & 0x10) {
            D_00E64934 -= 20;
            if (D_00E64934 < -0x400) {
                D_00E64934 = -0x400;
            }
        }
        if (local_2Cd & 0x40) {
            D_00E64934 += 20;
            if (D_00E64934 > 0x400) {
                D_00E64934 = 0x400;
            }
        }
        if (local_2Cd & 0x100) {
            func_0076C5DF();
        }
    } else if (D_00E62600 & 2) {
        D_00E651E4++;
    }
    local_78e->f09 = 256 - D_0096BB50;
    local_8Ci->f09 = local_78e->f09;
    local_78e->f0A = 256 - D_00E651E4;
    local_8Ci->f0A = local_78e->f0A;
    local_78e->f0B = 256 - D_0096BB54;
    local_8Ci->f0B = local_78e->f0B;
    local_8Ci->f02 = local_78e->f02;
    local_8Ci->f24 = 0;
    local_78e->f24 = 0;
    D_00E651F4 += 256;
    if (D_00E651F4 >> 8 >= (int)local_78e->f14) {
        D_00E651F4 &= 0xff;
    }
    local_78e->f32 = local_78e->f30;
    local_8Ci->f32 = local_8Ci->f30;
    local_78e->f30 = local_24l;
    local_78e->f18 = D_00E651F4 >> 8;
    local_8Ci->f30 = local_24l;
    local_8Ci->f18 = D_00E651F4 >> 8;
    func_00771992(local_78e);
    func_00771992(local_8Ci);
}

/* @draft 0x0076D45E ff7 func_0076D45E */
void func_0076D45E(void)
{
    int local_A4c;
    int local_A0p;
    int local_9Cj;
    int local_98d;
    int local_94b;
    int local_90c;
    int local_8Cc;
    int local_88a;
    int local_84o;
    int local_80m;
    int *local_7Ca;
    int local_78j[15];
    int local_3Cp[15];

    local_84o = 0;
    switch (D_00E62718) {
    case 0:
        D_00E651E0 = (P_00E651E0 *)D_0096E068;
        break;
    case 1:
        D_00E651E0 = (P_00E651E0 *)D_0096E028;
        break;
    case 2:
        D_00E651E0 = (P_00E651E0 *)D_0096DFD0;
        break;
    case 3:
        D_00E651E0 = (P_00E651E0 *)D_0096DF70;
    }
    local_7Ca = (int *)D_00E651E0;
    local_88a = *local_7Ca;
    D_00E651E0++;
    local_80m = 0;
    D_00E64930 = -1;
    D_00E6492C[0] = D_00E64930;
    D_00E64928[0] = D_00E6492C[0];
    local_90c = 0;
    local_8Cc = -1;
    while (local_80m != 3) {
        local_94b = rand() % local_88a;
        if (D_00E651E0[local_94b].f00 == D_00E64928[0] || (D_00E651E0[local_94b].f00 == D_00E6492C[0] || D_00E651E0[local_94b].f00 == D_00E64930)) {
            continue;
        }
        if (D_00E651E0[local_94b].f01) {
            if (local_90c && D_00E651E0[local_94b].f03) {
                continue;
            }
            if (D_00E62BE8) {
                D_00E64928[local_80m] = D_00E651E0[local_94b].f00;
                local_80m++;
            }
            if (D_00E651E0[local_94b].f03) {
                local_8Cc = D_00E651E0[local_94b].f00;
                local_90c = -1;
            }
        } else {
            if (local_90c && D_00E651E0[local_94b].f03) {
                continue;
            }
            D_00E64928[local_80m] = D_00E651E0[local_94b].f00;
            local_80m++;
            if (D_00E651E0[local_94b].f03) {
                local_8Cc = D_00E651E0[local_94b].f00;
                local_90c = -1;
            }
        }
        if (local_80m >= 3) {
            break;
        }
    }
    for (local_80m = 0; local_80m < 3; local_80m++) {
        for (local_84o = 0; local_84o < 2; local_84o++) {
            if (D_00E64928[local_84o] > D_00E6492C[local_84o]) {
                local_98d = D_00E64928[local_84o];
                D_00E64928[local_84o] = D_00E6492C[local_84o];
                D_00E6492C[local_84o] = local_98d;
            }
        }
    }
    if (local_8Cc != -1) {
        if (D_00E64928[0] == local_8Cc) {
            D_00E64928[0] = D_00E64930;
            D_00E64930 = local_8Cc;
        } else if (D_00E6492C[0] == local_8Cc) {
            D_00E6492C[0] = D_00E64930;
            D_00E64930 = local_8Cc;
        }
    }
    for (local_80m = 0; local_80m < 7; local_80m++) {
        local_78j[local_80m] = D_00E64928[0];
        local_3Cp[local_80m] = 0;
    }
    for (local_80m = 7; local_80m < 12; local_80m++) {
        local_78j[local_80m] = D_00E6492C[0];
        local_3Cp[local_80m] = 1;
    }
    for (local_80m = 12; local_80m < 15; local_80m++) {
        local_78j[local_80m] = D_00E64930;
        local_3Cp[local_80m] = 2;
    }
    for (local_80m = 0; local_80m < 100; local_80m++) {
        local_A0p = rand() % 15;
        local_A4c = rand() % 15;
        local_9Cj = local_78j[local_A0p];
        local_78j[local_A0p] = local_78j[local_A4c];
        local_78j[local_A4c] = local_9Cj;
        local_9Cj = local_3Cp[local_A0p];
        local_3Cp[local_A0p] = local_3Cp[local_A4c];
        local_3Cp[local_A4c] = local_9Cj;
    }
    for (local_84o = 0; local_84o < 3; local_84o++) {
        for (local_80m = 0; local_80m < 5; local_80m++) {
            *(s16 *)((char *)D_00E62650 + local_80m * 24 + local_84o * 8) = 0;
            *(u8 *)((char *)D_00E62650 + local_80m * 24 + local_84o * 8 + 2) = 0;
            *(u8 *)((char *)D_00E62650 + local_80m * 24 + local_84o * 8 + 3) = 0;
            *(u8 *)((char *)D_00E62650 + local_80m * 24 + local_84o * 8 + 6) = local_78j[(local_80m + local_84o * 5)];
            *(u8 *)((char *)D_00E62650 + local_80m * 24 + local_84o * 8 + 7) = local_3Cp[(local_80m + local_84o * 5)];
            *(u8 *)((char *)D_00E62650 + local_80m * 24 + local_84o * 8 + 5) = 2;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72) = 4;
            *(u8 *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 6) = 128;
            *(u8 *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 5) = 128;
            *(u8 *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 4) = 128;
            *(s16 *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 10) = 0;
            *(s16 *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 8) = 0;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 16) = 0;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 12) = 0;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 36) = 0x3f749ba6;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 48) = 0;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 44) = 34;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 40) = 34;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 56) = 0x3f080000;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 52) = 0x3f080000;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 64) = 0x42080000;
            *(int *)((char *)D_00E64948 + local_80m * 216 + local_84o * 72 + 60) = 0x42080000;
            *(int *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72) = 11;
            *(u8 *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 6) = 128;
            *(u8 *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 5) = 128;
            *(u8 *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 4) = 128;
            *(s16 *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 8) = local_80m * 34;
            *(s16 *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 10) = local_84o * 34 + 17;
            *(float *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 12) = (float)*(u16 *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 8) / 256.0f;
            *(float *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 16) = (float)*(u16 *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 10) / 128.0f;
            *(int *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 36) = 0x3f71c433;
            *(int *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 48) = 0;
            *(int *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 44) = 34;
            *(int *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 40) = 34;
            *(int *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 52) = 0x3e051eb8;
            *(int *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 56) = 0x3e8a3d71;
            *(int *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 64) = 0x42080000;
            *(int *)((char *)D_00E64DA8 + local_80m * 216 + local_84o * 72 + 60) = 0x42080000;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72) = 9;
            *(u8 *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 6) = 128;
            *(u8 *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 5) = 128;
            *(u8 *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 4) = 128;
            *(s16 *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 8) = 0;
            *(s16 *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 10) = 0;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 12) = 0;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 16) = 0;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 36) = 0x3f6eecc0;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 48) = 0;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 44) = 34;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 40) = 34;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 52) = 0x3f07ae14;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 56) = 0x3e8a3d71;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 64) = 0x42080000;
            *(int *)((char *)D_00E644E8 + local_80m * 216 + local_84o * 72 + 60) = 0x42080000;
        }
    }
    D_00E644E0 = &D_00DB1E9C;
    D_00E62C0C = 0;
}

/* WHAT IT DOES: Moves and draws the 15 turning panels of the race's result screen, three rows of five.
 * HOW: The order at +5 of a panel (1 or 2, -1 for none) says which of its two sides is wanted. The state at +0 then
 *      changes the width at +2 by two a frame, down to 0 and up to 16 again with the other side. The four corners are
 *      worked out from the width. A second record is drawn at the same corners, and a third one when +3 is set.
 * Entry: nonzero when, with D_00E62710 set, panels without an entry in D_0096CB30 are to turn to side 1.
 * Exit: nothing; the panels' states and drawing records are changed. */
/* @implements 0x0076DFA4 ff7 func_0076DFA4 */
void func_0076DFA4(int arg0)
{
    int local_8a;
    int local_4i;

    for (local_8a = 0; local_8a < 3; local_8a++) {
        for (local_4i = 0; local_4i < 5; local_4i++) {
            switch (*(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 5)) {
            case -1:
                break;
            case 1:
                switch ((u32)*(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8)) {
                case 0:
                    *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) = 0;
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 4;
                    break;
                case 1:
                    *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 5) = 255;
                    break;
                case 2:
                    *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) = 16;
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 5;
                    break;
                case 3:
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 4;
                    break;
                case 6:
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 5;
                }
                break;
            case 2:
                switch ((u32)*(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8)) {
                case 0:
                    *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) = 0;
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 6;
                    break;
                case 1:
                    *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) = 16;
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 3;
                    break;
                case 2:
                    *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 5) = 255;
                    break;
                case 4:
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 3;
                    break;
                case 5:
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 6;
                }
            }
            switch ((u32)*(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8)) {
            case 3:
                *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 4) = 0;
                *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) -= 2;
                if (*(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) <= 0) {
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 0;
                }
                break;
            case 4:
                *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 4) = 0;
                *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) += 2;
                if (*(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) >= 16) {
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 1;
                }
                break;
            case 5:
                *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 4) = 255;
                *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) -= 2;
                if (*(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) <= 0) {
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 0;
                }
                break;
            case 6:
                *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 4) = 255;
                *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) += 2;
                if (*(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) >= 16) {
                    *(s16 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8) = 2;
                }
            }
            *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 20) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 28) = local_4i * 34 + 23 - *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) * 16 / 16;
            *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 24) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 32) = local_4i * 34 + *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) * 16 / 16 + 23;
            if (D_00E62710 && arg0) {
                if (!D_0096CB30[local_8a * 5 + local_4i].f00 || !D_0096CB30[local_8a * 5 + local_4i].f02) {
                    *(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 5) = 1;
                }
            } else if (local_4i == D_00E64DA0 && (local_8a == D_00E64D9C && D_00E64D8C)) {
                *(u8 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 4) = *(u8 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 6) = *(u8 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 5) = D_00E644D8 & 8 ? 176 : 80;
            } else {
                *(u8 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 6) = 128;
                *(u8 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 5) = 128;
                *(u8 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 4) = 128;
            }
            if (!*(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 4)) {
                *(int *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72) = 5;
                *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 22) = local_8a * 34 + 41 - *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) / 4 + 4;
                *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 26) = local_8a * 34 + *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) / 4 + 37;
                *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 30) = local_8a * 34 + *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) / 4 + 71;
                *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 34) = local_8a * 34 + 75 - *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) / 4 + 4;
            } else {
                *(int *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72) = 4;
                *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 22) = local_8a * 34 + *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) / 4 + 37;
                *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 26) = local_8a * 34 + 41 - *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) / 4 + 4;
                *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 30) = local_8a * 34 + 75 - *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) / 4 + 4;
                *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 34) = local_8a * 34 + *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 2) / 4 + 71;
            }
            *(s16 *)((char *)D_00E64DA8 + local_4i * 216 + local_8a * 72 + 20) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 20);
            *(s16 *)((char *)D_00E64DA8 + local_4i * 216 + local_8a * 72 + 24) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 24);
            *(s16 *)((char *)D_00E64DA8 + local_4i * 216 + local_8a * 72 + 28) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 28);
            *(s16 *)((char *)D_00E64DA8 + local_4i * 216 + local_8a * 72 + 32) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 32);
            *(s16 *)((char *)D_00E64DA8 + local_4i * 216 + local_8a * 72 + 22) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 22);
            *(s16 *)((char *)D_00E64DA8 + local_4i * 216 + local_8a * 72 + 26) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 26);
            *(s16 *)((char *)D_00E64DA8 + local_4i * 216 + local_8a * 72 + 30) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 30);
            *(s16 *)((char *)D_00E64DA8 + local_4i * 216 + local_8a * 72 + 34) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 34);
            func_00770A4F((S_00770A4F_8 *)((int)&D_00E64948[0].f00 + local_4i * 216 + local_8a * 72));
            if (D_00E2D050) {
                func_00770DE5((S_00770DE5_8 *)((int)&D_00E64948[0].f00 + local_4i * 216 + local_8a * 72));
            }
            func_00770A4F((S_00770A4F_8 *)((int)&D_00E64DA8[0].f00 + local_4i * 216 + local_8a * 72));
            if (*(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 3)) {
                *(s16 *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 20) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 20);
                *(s16 *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 24) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 24);
                *(s16 *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 28) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 28);
                *(s16 *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 32) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 32);
                *(s16 *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 22) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 22);
                *(s16 *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 26) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 26);
                *(s16 *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 30) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 30);
                *(s16 *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 34) = *(s16 *)((char *)D_00E64948 + local_4i * 216 + local_8a * 72 + 34);
                *(s16 *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 10) = *(s8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 7) * 34;
                switch (*(u8 *)((char *)D_00E62650 + local_4i * 24 + local_8a * 8 + 7)) {
                case 1:
                    *(int *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 16) = 0x3e8a3d71;
                    break;
                case 2:
                    *(int *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 16) = 0x3f07ae14;
                    break;
                default:
                    *(int *)((char *)D_00E644E8 + local_4i * 216 + local_8a * 72 + 16) = 0;
                }
                func_00770A4F((S_00770A4F_8 *)((int)&D_00E644E8[0].f00 + local_4i * 216 + local_8a * 72));
            }
        }
    }
}

/* @draft 0x0076EBEC ff7 func_0076EBEC */
void func_0076EBEC(void)
{
    u16 local_4i;

    D_00E64D8C = -1;
    D_00E64D98 = 0;
    D_00E62C4C->f00 = 193;
    D_00E62C4C->f04 = 30;
    D_00E62C4C->f08 = 30;
    func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, D_00E62C4C->f08, 0, 0, 0, 0, 0, 0);
    func_00761C16();
    D_00E62BBC = -16;
    D_00E626D4 = 255;
    D_00E651EC = 0;
    D_00E62C4C->f00 = 16;
    D_00E62C4C->f04 = 0;
    func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, 0, 0, 0, 0, 0, 0, 0);
    for (local_4i = 0; local_4i < 6; local_4i++) {
        if (D_00E62740[local_4i].f70 == 1) {
            D_00E644DC = local_4i;
            D_00E64920 = D_00E644DC;
        }
        if (D_00E62740[local_4i].f70 == 2) {
            D_00E64DA4 = local_4i;
        }
    }
    if (D_00E644DC > D_00E64DA4) {
        local_4i = D_00E644DC;
        D_00E644DC = D_00E64DA4;
        D_00E64DA4 = local_4i;
    }
    for (local_4i = 0; local_4i < 16; local_4i++) {
        if (D_00E644DC == D_0096CB30[local_4i].f00 && D_00E64DA4 == D_0096CB30[local_4i].f02) {
            break;
        }
    }
    if (local_4i == 16) {
        local_4i = 0;
    }
    D_00E64DA0 = D_0096CB30[local_4i].f04;
    D_00E64D9C = D_0096CB30[local_4i].f06;
}

/* @draft 0x0076EE0D ff7 func_0076EE0D */
void func_0076EE0D(void)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    int local_10a;
    int unused_Cb;
    int local_8h;
    int unused_4m;

    D_00E626F0 = 0;
    func_0076DFA4(0);
    for (local_8h = 0; local_8h < 6; local_8h++) {
        for (local_10a = 0; local_10a < 6; local_10a++) {
            if (D_00E62740[local_10a].f70 == local_8h + 1) {
                func_0076F5CB((S_006EBCC3_10 *)(local_10a * 164 + (int)&D_00E62740[0].f88), 7, 220, D_0096BBA0[local_8h]);
                D_0096CD24[D_00E62740[local_10a].f92].f08 = 298;
                D_0096CD24[D_00E62740[local_10a].f92].f00 = 298;
                D_0096CD24[D_00E62740[local_10a].f92].f0C = 314;
                D_0096CD24[D_00E62740[local_10a].f92].f04 = 314;
                D_0096CD24[D_00E62740[local_10a].f92].f0A = D_0096BBA0[local_8h];
                D_0096CD24[D_00E62740[local_10a].f92].f02 = D_0096CD24[D_00E62740[local_10a].f92].f0A;
                D_0096CD24[D_00E62740[local_10a].f92].f0E = D_0096BBA0[local_8h] + 16;
                D_0096CD24[D_00E62740[local_10a].f92].f06 = D_0096CD24[D_00E62740[local_10a].f92].f0E;
                func_00770619((S_00770619_8 *)(D_00E62740[local_10a].f92 * 72 + (int)D_0096CD10));
                D_00E626F0++;
            }
        }
    }
    if (D_00E64D98 == 10) {
        D_00E62C4C->f00 = 40;
        D_00E62C4C->f04 = 64;
        D_00E62C4C->f08 = 132;
        func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, D_00E62C4C->f08, 0, 0, 0, 0, 0, 0);
    }
    if (D_00E64D98 == 10) {
        for (local_18c = 0; local_18c < 3; local_18c++) {
            for (local_14p = 0; local_14p < 5; local_14p++) {
                *(u8 *)((char *)D_00E62650 + local_14p * 24 + local_18c * 8 + 5) = *(s8 *)((char *)D_00E62650 + local_14p * 24 + local_18c * 8 + 4) ? 1 : 2;
            }
        }
    }
    if (D_00E64D98 == 30 && (D_00E62710 && D_00E64920 != D_00E62740[0].f92)) {
        for (local_20d = 0; local_20d < 3; local_20d++) {
            for (local_1Ch = 0; local_1Ch < 5; local_1Ch++) {
                *(u8 *)((char *)D_00E62650 + local_1Ch * 24 + local_20d * 8 + 5) = 1;
            }
        }
    }
    if (D_00E64D98 == 110) {
        for (local_28i = 0; local_28i < 3; local_28i++) {
            for (local_24g = 0; local_24g < 5; local_24g++) {
                *(u8 *)((char *)D_00E62650 + local_24g * 24 + local_28i * 8 + 5) = *(s8 *)((char *)D_00E62650 + local_24g * 24 + local_28i * 8 + 4) ? 1 : 2;
            }
        }
    }
    if (D_00E64D98 == 115) {
        for (local_30k = 0; local_30k < 3; local_30k++) {
            for (local_2Ck = 0; local_2Ck < 5; local_2Ck++) {
                *(u8 *)((char *)D_00E62650 + local_2Ck * 24 + local_30k * 8 + 3) = 255;
            }
        }
        if (*(s8 *)((char *)D_00E62650 + D_00E64DA0 * 24 + D_00E64D9C * 8 + 4)) {
            D_00DB20E0 = D_0096D220[*(u8 *)((char *)D_00E62650 + D_00E64DA0 * 24 + D_00E64D9C * 8 + 6)].f00;
        }
        D_00DB20DD = D_00E62740[0].f70 - 1;
    }
    D_00E64D98++;
    D_00E62600++;
    D_00E644D8 += 2;
    func_007642F9();
    if (D_00E62C08 != D_00E626E8 && (D_00E62C08 & 0x8f0 && D_00E64D98 >= 160)) {
        D_00E62BBC = 16;
    }
    if (D_00E626D4 > 255 && D_00E62BBC > 0) {
        D_00E62BBC = 0;
        D_00E62C4C->f00 = 193;
        D_00E62C4C->f04 = 30;
        D_00E62C4C->f08 = 30;
        func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, D_00E62C4C->f08, 0, 0, 0, 0, 0, 0);
        D_00E2CD28 = 6;
    }
    if (D_00E2CD28 == 5) {
        func_00770552((S_00770552_8 *)D_0096CBA8);
        func_00770552((S_00770552_8 *)D_0096CBF0);
        for (local_8h = 0; local_8h < 9; local_8h++) {
            func_00770619((S_00770619_8 *)(D_00E2D090 + local_8h * 72));
            D_00E626F0++;
        }
        for (local_8h = 0; local_8h < 11; local_8h++) {
            func_00770619((S_00770619_8 *)(D_00E2D088 + local_8h * 72));
            D_00E626F0++;
        }
        D_00E2D098[D_00E644DC].f14 = 213;
        D_00E2D098[D_00E644DC].f16 = 10;
        func_00770619((S_00770619_8 *)((int)D_00E2D098 + D_00E644DC * 72));
        D_00E626F0++;
        D_00E2D098[D_00E64DA4].f14 = 243;
        D_00E2D098[D_00E64DA4].f16 = 10;
        func_00770619((S_00770619_8 *)((int)D_00E2D098 + D_00E64DA4 * 72));
        D_00E626F0++;
        D_00E626F0++;
        func_0076F47D();
        func_0076F61A();
        func_0077147A();
    }
}

/* @draft 0x0076F47D ff7 func_0076F47D */
void func_0076F47D(void)
{
    int local_4i;

    func_0076F5CB((S_006EBCC3_10 *)(D_00E64928[0] * 16 + (int)D_0096E090), 14, 37, 172);
    func_0076F5CB((S_006EBCC3_10 *)(D_00E6492C[0] * 16 + (int)D_0096E090), 14, 37, 192);
    func_0076F5CB((S_006EBCC3_10 *)(D_00E64930 * 16 + (int)D_0096E090), 14, 37, 212);
    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_0096D294[local_4i].f08 = 15;
        D_0096D294[local_4i].f00 = 15;
        D_0096D294[local_4i].f06 = local_4i * 21 + 169;
        D_0096D294[local_4i].f02 = D_0096D294[local_4i].f06;
        D_0096D294[local_4i].f0C = 31;
        D_0096D294[local_4i].f04 = 31;
        D_0096D294[local_4i].f0E = local_4i * 21 + 185;
        D_0096D294[local_4i].f0A = D_0096D294[local_4i].f0E;
        func_00770619((S_00770619_8 *)(local_4i * 72 + (int)D_0096D280));
        D_00E626F0++;
    }
}

/* @draft 0x0076F5CB ff7 func_0076F5CB */
void func_0076F5CB(S_006EBCC3_10 *arg0, int arg1, int arg2, int arg3)
{
    if (D_00E2D054 == 2) {
        func_006EBCC3(arg2 * 2, arg3 * 2 + 8, (char *)arg0, 7, 0x3ee147ae);
    } else {
        func_006F0CEA(arg2, arg3 + 4, (char *)arg0, 7, 0x3ee147ae);
    }
}

/* @draft 0x0076F61A ff7 func_0076F61A */
void func_0076F61A(void)
{
    if (D_00E626D4) {
        D_0096BB5E = D_00E626D4;
        D_0096BB5D = D_0096BB5E;
        D_0096BB5C = D_0096BB5D;
        func_0077137E((S_0077137E_8 *)D_0096BB58);
    }
    D_00E626D4 += D_00E62BBC;
    if (D_00E626D4 < 0) {
        D_00E626D4 = 0;
        D_00E62BBC = 0;
    } else if (D_00E626D4 > 256) {
        D_00E626D4 = 256;
    }
}
