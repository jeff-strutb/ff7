#include "game.h"

/* @draft 0x00633930 ff7 func_00633930 */
void func_00633930(void)
{
    D_00CF0DFC = func_0065F871(160, "C:\\FF7\\field\\src\\ad_human.CPP", 47);
    D_00CF0E00 = func_0065F871(160, "C:\\FF7\\field\\src\\ad_human.CPP", 48);
    D_00CF0E04 = func_0065F871(160, "C:\\FF7\\field\\src\\ad_human.CPP", 49);
    D_00CF0E08 = func_0065F871(160, "C:\\FF7\\field\\src\\ad_human.CPP", 50);
}

/* @draft 0x00633999 ff7 func_00633999 */
void func_00633999(void)
{
    if (D_00CF0DFC) {
        func_0065F610((int)D_00CF0DFC, "C:\\FF7\\field\\src\\ad_human.CPP", 57);
        D_00CF0DFC = 0;
    }
    if (D_00CF0E00) {
        func_0065F610((int)D_00CF0E00, "C:\\FF7\\field\\src\\ad_human.CPP", 62);
        D_00CF0E00 = 0;
    }
    if (D_00CF0E04) {
        func_0065F610((int)D_00CF0E04, "C:\\FF7\\field\\src\\ad_human.CPP", 67);
        D_00CF0E04 = 0;
    }
    if (D_00CF0E08) {
        func_0065F610((int)D_00CF0E08, "C:\\FF7\\field\\src\\ad_human.CPP", 72);
        D_00CF0E08 = 0;
    }
}

/* @draft 0x00633A40 ff7 func_00633A40 */
void func_00633A40(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < 10; local_4i++) {
        *(int *)((char *)D_00CF0E08 + local_4i * 16) = 0;
        *(int *)((char *)D_00CF0E08 + local_4i * 16 + 4) = 0;
        *(int *)((char *)D_00CF0E08 + local_4i * 16 + 8) = 0;
        *(int *)((char *)D_00CF0DFC + local_4i * 16) = 0;
        *(int *)((char *)D_00CF0DFC + local_4i * 16 + 4) = 0;
        *(int *)((char *)D_00CF0DFC + local_4i * 16 + 8) = 0;
        *(int *)((char *)D_00CF0E00 + local_4i * 16) = 0;
        *(int *)((char *)D_00CF0E00 + local_4i * 16 + 4) = 0;
        *(int *)((char *)D_00CF0E00 + local_4i * 16 + 8) = 0;
        *(int *)((char *)D_00CF0E04 + local_4i * 16) = 0;
        *(int *)((char *)D_00CF0E04 + local_4i * 16 + 4) = 0;
        *(int *)((char *)D_00CF0E04 + local_4i * 16 + 8) = 0;
    }
}

/* @draft 0x00633B9F ff7 func_00633B9F */
void func_00633B9F(void)
{
    s16 local_38g;
    int local_34f;
    int local_30d[4];
    int local_20c[4];
    int local_10a;
    int local_Cj;
    int unused_8l[2];

    local_34f = *D_00CF0AE4;
    D_00CF0DF4 = (P_00CF0DF4 *)((int)D_00CF0AE4 + 4);
    D_00CF0DF8 = (s16 *)((int)D_00CF0AE4 + local_34f * 24 + 4);
    if (!D_00CB246A) {
        D_00CB2CDC = D_00CB2462;
        D_00CB2D20[D_00CB2CDC].f78 = D_00CB245A;
        if (D_00CB243C == 0x7fff) {
            D_00CB2D20[D_00CB2CDC].f0C = (*(s16 *)((char *)D_00CF0DF4 + (D_00CB2D20[D_00CB2CDC].f78 * 3) * 8) + *(s16 *)((char *)D_00CF0DF4 + (D_00CB2D20[D_00CB2CDC].f78 * 3) * 8 + 8) + *(s16 *)((char *)D_00CF0DF4 + (D_00CB2D20[D_00CB2CDC].f78 * 3) * 8 + 16)) / 3 << 12;
            D_00CB2D20[D_00CB2CDC].f10 = (*(s16 *)((char *)D_00CF0DF4 + (D_00CB2D20[D_00CB2CDC].f78 * 3) * 8 + 2) + *(s16 *)((char *)D_00CF0DF4 + (D_00CB2D20[D_00CB2CDC].f78 * 3) * 8 + 10) + *(s16 *)((char *)D_00CF0DF4 + (D_00CB2D20[D_00CB2CDC].f78 * 3) * 8 + 18)) / 3 << 12;
            D_00CB2D20[D_00CB2CDC].f14 = (*(s16 *)((char *)D_00CF0DF4 + (D_00CB2D20[D_00CB2CDC].f78 * 3) * 8 + 4) + *(s16 *)((char *)D_00CF0DF4 + (D_00CB2D20[D_00CB2CDC].f78 * 3) * 8 + 12) + *(s16 *)((char *)D_00CF0DF4 + (D_00CB2D20[D_00CB2CDC].f78 * 3) * 8 + 20)) / 3 << 12;
        } else {
            D_00CB2D20[D_00CB2CDC].f0C = D_00CB243C << 12;
            D_00CB2D20[D_00CB2CDC].f10 = D_00CB243E << 12;
            func_00649A16((S_00649A16_8 *)(int)local_20c, (S_00649A16_C *)((int)D_00CF0DF4 + D_00CB2D20[D_00CB2CDC].f78 * 3 * 8 + 8), (S_00649A16_10 *)((int)D_00CF0DF4 + D_00CB2D20[D_00CB2CDC].f78 * 3 * 8));
            func_00649A16((S_00649A16_8 *)(int)local_30d, (S_00649A16_C *)((int)D_00CF0DF4 + D_00CB2D20[D_00CB2CDC].f78 * 3 * 8 + 16), (S_00649A16_10 *)((int)D_00CF0DF4 + D_00CB2D20[D_00CB2CDC].f78 * 3 * 8 + 8));
            local_10a = D_00CB243C;
            local_Cj = D_00CB243E;
            D_00CB2D20[D_00CB2CDC].f14 = func_00649A5A((S_00649A5A_8 *)(int)local_20c, (S_00649A5A_C *)(int)local_30d, (S_00649A5A_10 *)(int)&local_10a, (S_00649A5A_14 *)((int)D_00CF0DF4 + D_00CB2D20[D_00CB2CDC].f78 * 3 * 8)) << 12;
        }
        D_00CB2D20[D_00CB2CDC].f72 = D_00CB2448 * 34 >> 9;
        D_00CB2D20[D_00CB2CDC].f76 = D_00CB2448 * 0x400 >> 9;
        D_00CB2D20[D_00CB2CDC].f66 = 16;
    }
    for (local_38g = 0; local_38g < D_00CF0DEE; local_38g++) {
        D_00CB2D20[local_38g].f35 = 0;
    }
}

/* @draft 0x00633FA2 ff7 func_00633FA2 */
void func_00633FA2(void)
{
    int local_4i;

    local_4i = *(int *)D_00CF0AE4;
}

/* @draft 0x00633FB4 ff7 func_00633FB4 */
void func_00633FB4(void)
{
}

/* @draft 0x00633FB9 ff7 func_00633FB9 */
void func_00633FB9(int arg0, s16 arg1)
{
    if (!D_00CB246A) {
        if (D_00CB24B0 & 8) {
            D_00CB2D20[arg1].f35 = 224;
        } else if (D_00CB24B0 & 4) {
            D_00CB2D20[arg1].f35 = 32;
        } else {
            D_00CB2D20[arg1].f35 = 0;
        }
    }
}

/* @draft 0x00634019 ff7 func_00634019 */
void func_00634019(s16 arg0)
{
    S_0040AA70_m8 *local_4i;

    if (D_00CB2D20[arg0].f64 != D_00CF0DE8[arg0].f174) {
        func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + arg0 * 400), D_00CB2D20[arg0].f64);
        D_00CB2D20[arg0].f68 = 0;
    }
    if (!D_00CB246B) {
        local_4i = func_00675C8B();
        if (D_008FBADC == -1) {
            D_00CB2D20[arg0].f68 += D_00CB2D20[arg0].f66;
        } else if (D_00CF1148) {
            if (arg0 != D_008FBADC) {
                D_00CB2D20[arg0].f68 += D_00CB2D20[arg0].f66;
            }
        } else {
            D_00CB2D20[arg0].f68 += D_00CB2D20[arg0].f66;
        }
        if (arg0 == D_00CB2CDC && !D_00CB246A) {
            D_00CB2D20[arg0].f6A = D_00CF0DE8[arg0].f178->f08 - 1;
            if (D_00CB2D20[arg0].f68 > D_00CB2D20[arg0].f6A * 16) {
                D_00CB2D20[arg0].f68 = 0;
            }
        } else if (D_00CB2D20[arg0].f68 > D_00CB2D20[arg0].f6A * 16) {
            D_00CB2D20[arg0].f68 = D_00CB2D20[arg0].f6A * 16;
        }
    }
}

/* @draft 0x00634236 ff7 func_00634236 */
void func_00634236(int arg0)
{
    int local_3Cn;
    s16 local_38g;
    int local_34f[4];
    int local_24g;
    int local_20e;
    int local_1Ce;
    int unused_18l;
    int local_14a;
    int local_10o;
    int unused_Co[2];
    int local_4i;

    for (local_38g = 0; local_38g < D_00CF0DEE; local_38g++) {
        if (D_00CB2D20[local_38g].f62 == 1) {
            D_00CF0DE8[local_38g].f16C = 1;
        } else {
            D_00CF0DE8[local_38g].f16C = 0;
        }
    }
    for (local_38g = 0; local_38g < D_00CF0DEE; local_38g++) {
        switch (D_00CB2D20[local_38g].f3B) {
        case 0:
            break;
        case 1:
            D_00CB2D20[local_38g].f38 = func_00642D54(D_00CB2D20[local_38g].f3C, D_00CB2D20[local_38g].f3E, D_00CB2D20[local_38g].f39, D_00CB2D20[local_38g].f3A) & 0xff;
            if (D_00CB2D20[local_38g].f3A == D_00CB2D20[local_38g].f39) {
                D_00CB2D20[local_38g].f3B = 3;
            } else {
                D_00CB2D20[local_38g].f3A++;
            }
            break;
        case 2:
            D_00CB2D20[local_38g].f38 = func_00642DA2(D_00CB2D20[local_38g].f3C, D_00CB2D20[local_38g].f3E, D_00CB2D20[local_38g].f39, D_00CB2D20[local_38g].f3A) & 0xff;
            if (D_00CB2D20[local_38g].f3A == D_00CB2D20[local_38g].f39) {
                D_00CB2D20[local_38g].f3B = 3;
            } else {
                D_00CB2D20[local_38g].f3A++;
            }
        }
    }
    for (local_38g = 0; local_38g < D_00CF0DEE; local_38g++) {
        switch (D_00CB2D20[local_38g].f5C) {
        case 0:
            break;
        case 1:
            D_00CB2D20[local_38g].f40 = func_00642D54(D_00CB2D20[local_38g].f44, D_00CB2D20[local_38g].f46, D_00CB2D20[local_38g].f58, D_00CB2D20[local_38g].f5A);
            D_00CB2D20[local_38g].f48 = func_00642D54(D_00CB2D20[local_38g].f4C, D_00CB2D20[local_38g].f4E, D_00CB2D20[local_38g].f58, D_00CB2D20[local_38g].f5A);
            D_00CB2D20[local_38g].f50 = func_00642D54(D_00CB2D20[local_38g].f54, D_00CB2D20[local_38g].f56, D_00CB2D20[local_38g].f58, D_00CB2D20[local_38g].f5A);
            if (D_00CB2D20[local_38g].f5A == D_00CB2D20[local_38g].f58) {
                D_00CB2D20[local_38g].f5C = 3;
            } else {
                D_00CB2D20[local_38g].f5A++;
            }
            if (local_38g == D_00CB2CDC) {
                func_00637DF8((S_00637DF8_8 *)&D_00CB3620[0].f00);
            }
            break;
        case 2:
            D_00CB2D20[local_38g].f40 = func_00642DA2(D_00CB2D20[local_38g].f44, D_00CB2D20[local_38g].f46, D_00CB2D20[local_38g].f58, D_00CB2D20[local_38g].f5A);
            D_00CB2D20[local_38g].f48 = func_00642DA2(D_00CB2D20[local_38g].f4C, D_00CB2D20[local_38g].f4E, D_00CB2D20[local_38g].f58, D_00CB2D20[local_38g].f5A);
            D_00CB2D20[local_38g].f50 = func_00642DA2(D_00CB2D20[local_38g].f54, D_00CB2D20[local_38g].f56, D_00CB2D20[local_38g].f58, D_00CB2D20[local_38g].f5A);
            if (D_00CB2D20[local_38g].f5A == D_00CB2D20[local_38g].f58) {
                D_00CB2D20[local_38g].f5C = 3;
            } else {
                D_00CB2D20[local_38g].f5A++;
            }
            if (local_38g == D_00CB2CDC) {
                func_00637DF8((S_00637DF8_8 *)&D_00CB3620[0].f00);
            }
        }
    }
    for (local_38g = 0; local_38g < D_00CF0DEE; local_38g++) {
        if (!D_00CB2D20[local_38g].f63) {
            if (local_38g == D_00CB2CDC) {
                if (D_00CB246A == 1) {
                    func_00634019(local_38g);
                    continue;
                }
                D_00CB2D20[D_00CB2CDC].f64 = D_00CB2464;
                func_00633FB9(arg0, D_00CB2CDC);
                if (arg0 & 0x40) {
                    if (!D_00CB2472) {
                        D_00CB2D20[D_00CB2CDC].f76 = D_00CB2448 << 12 >> 9;
                    } else {
                        D_00CB2D20[D_00CB2CDC].f76 = D_00CB2448 * 0x1800 >> 9;
                    }
                } else if (!D_00CB2472) {
                    D_00CB2D20[D_00CB2CDC].f76 = D_00CB2448 * 0x400 >> 9;
                } else {
                    D_00CB2D20[D_00CB2CDC].f76 = D_00CB2448 * 0xc00 >> 10;
                }
                if (arg0 & 0xf000) {
                    if (arg0 & 0x1000) {
                        D_00CB2D20[local_38g].f36 = 0;
                        if (arg0 & 0x8000) {
                            D_00CB2D20[local_38g].f36 = 32;
                        }
                        if (arg0 & 0x2000) {
                            D_00CB2D20[local_38g].f36 = 224;
                        }
                    } else if (arg0 & 0x4000) {
                        D_00CB2D20[local_38g].f36 = 128;
                        if (arg0 & 0x8000) {
                            D_00CB2D20[local_38g].f36 = 96;
                        }
                        if (arg0 & 0x2000) {
                            D_00CB2D20[local_38g].f36 = 160;
                        }
                    } else {
                        if (arg0 & 0x2000) {
                            D_00CB2D20[local_38g].f36 = 192;
                        }
                        if (arg0 & 0x8000) {
                            D_00CB2D20[local_38g].f36 = 64;
                        }
                    }
                    D_00CB2D20[local_38g].f36 += D_00CF0B04->f09 + D_00CB2D20[local_38g].f35;
                    local_4i = func_00636BB1(local_38g);
                    if (!D_00CB2D20[local_38g].f37) {
                        D_00CB2D20[local_38g].f38 = D_00CB2D20[local_38g].f36;
                    }
                    if (D_00CB2439 != 1 && local_4i == 1) {
                        func_0060B236();
                    }
                }
            }
            func_00634019(local_38g);
        }
    }
    for (local_38g = 0; local_38g < D_00CF0DEE; local_38g++) {
        if (D_00CB2D20[local_38g].f63 == 1) {
            if (D_00CB246B == 1) {
                continue;
            }
            D_00CB2D20[local_38g].f35 = 0;
            local_4i = func_00636611((S_00636611_8 *)(local_38g * 136 + (int)&D_00CB2D20[0].f00), D_00CB2D20[local_38g].f6E);
            if (!local_4i) {
                D_00CB2D20[local_38g].f70 = 2;
            } else {
                D_00CB2D20[local_38g].f70 = 1;
                func_00636BB1(local_38g);
                if (!D_00CB2D20[local_38g].f37) {
                    D_00CB2D20[local_38g].f38 = D_00CB2D20[local_38g].f36;
                }
            }
            func_00634019(local_38g);
            if (local_38g == D_00CB2CDC) {
                func_00637DF8((S_00637DF8_8 *)&D_00CB3620[0].f00);
            }
        }
    }
    for (local_38g = 0; local_38g < D_00CF0DEE; local_38g++) {
        if (D_00CB2D20[local_38g].f63 == 3) {
            if (!D_00CB2D20[local_38g].f70) {
                D_00CB2D20[local_38g].f35 = 0;
                D_00CB2D20[local_38g].f18 = D_00CB2D20[local_38g].f0C;
                D_00CB2D20[local_38g].f1C = D_00CB2D20[local_38g].f10;
                D_00CB2D20[local_38g].f20 = D_00CB2D20[local_38g].f14;
                func_00649A16((S_00649A16_8 *)(int)&local_24g, (S_00649A16_C *)(D_00CB2D20[local_38g].f7A * 3 * 8 + (int)D_00CF0DF4 + 8), (S_00649A16_10 *)(D_00CB2D20[local_38g].f7A * 3 * 8 + (int)D_00CF0DF4));
                func_00649A16((S_00649A16_8 *)(int)local_34f, (S_00649A16_C *)(D_00CB2D20[local_38g].f7A * 3 * 8 + (int)D_00CF0DF4 + 16), (S_00649A16_10 *)(D_00CB2D20[local_38g].f7A * 3 * 8 + (int)D_00CF0DF4 + 8));
                local_14a = D_00CB2D20[local_38g].f7C / 0x1000;
                local_10o = D_00CB2D20[local_38g].f80 / 0x1000;
                D_00CB2D20[local_38g].f84 = func_00649A5A((S_00649A5A_8 *)(int)&local_24g, (S_00649A5A_C *)(int)local_34f, (S_00649A5A_10 *)(int)&local_14a, (S_00649A5A_14 *)(D_00CB2D20[local_38g].f7A * 3 * 8 + (int)D_00CF0DF4)) << 12;
                D_00CB2D20[local_38g].f2C = (D_00CB2D20[local_38g].f84 - D_00CB2D20[local_38g].f20) / D_00CB2D20[local_38g].f30 - D_00CB2D20[local_38g].f30 * -0x3e80 / 2;
                D_00CB2D20[local_38g].f32 = 0;
                D_00CB2D20[local_38g].f70 = 1;
            } else if (D_00CB2D20[local_38g].f30 == D_00CB2D20[local_38g].f32) {
                D_00CB2D20[local_38g].f78 = D_00CB2D20[local_38g].f7A;
                D_00CB2D20[local_38g].f70 = 2;
            } else {
                D_00CB2D20[local_38g].f32++;
                D_00CB2D20[local_38g].f0C = func_00642D54(D_00CB2D20[local_38g].f18, D_00CB2D20[local_38g].f7C, D_00CB2D20[local_38g].f30, D_00CB2D20[local_38g].f32);
                D_00CB2D20[local_38g].f10 = func_00642D54(D_00CB2D20[local_38g].f1C, D_00CB2D20[local_38g].f80, D_00CB2D20[local_38g].f30, D_00CB2D20[local_38g].f32);
                D_00CB2D20[local_38g].f14 = D_00CB2D20[local_38g].f2C * D_00CB2D20[local_38g].f32 + D_00CB2D20[local_38g].f32 * -0x3e80 * D_00CB2D20[local_38g].f32 / 2 + D_00CB2D20[local_38g].f20;
            }
            func_00634019(local_38g);
            if (local_38g == D_00CB2CDC) {
                func_00637DF8((S_00637DF8_8 *)&D_00CB3620[0].f00);
            }
        }
    }
    for (local_38g = 0; local_38g < D_00CF0DEE; local_38g++) {
        if (D_00CB2D20[local_38g].f63 == 4) {
            if (!D_00CB2D20[local_38g].f70) {
                D_00CB2D20[local_38g].f35 = 0;
                D_00CB2D20[local_38g].f18 = D_00CB2D20[local_38g].f0C;
                D_00CB2D20[local_38g].f1C = D_00CB2D20[local_38g].f10;
                D_00CB2D20[local_38g].f20 = D_00CB2D20[local_38g].f14;
                local_24g = (D_00CB2D20[local_38g].f7C - D_00CB2D20[local_38g].f18) / 0x1000;
                local_20e = (D_00CB2D20[local_38g].f80 - D_00CB2D20[local_38g].f1C) / 0x1000;
                local_1Ce = (D_00CB2D20[local_38g].f84 - D_00CB2D20[local_38g].f20) / 0x1000;
                local_3Cn = func_006631F6(local_24g * local_24g + local_20e * local_20e + local_1Ce * local_1Ce);
                D_00CB2D20[local_38g].f30 = local_3Cn / 4;
                D_00CB2D20[local_38g].f32 = 0;
                D_00CB2D20[local_38g].f70 = 1;
                func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + local_38g * 400), D_00CB2D20[local_38g].f64);
                D_00CB2D20[local_38g].f6A = D_00CF0DE8[local_38g].f178->f08 - 1;
                D_00CB2D20[local_38g].f68 = 0;
                if (local_38g == D_00CB2CDC) {
                    func_00637DF8((S_00637DF8_8 *)&D_00CB3620[0].f00);
                }
            } else {
                if (local_38g == D_00CB2CDC && !D_00CB246A) {
                    if (!D_00CB2D20[local_38g].f6E) {
                        if (arg0 & 0x1000) {
                            if (!D_00CB2D20[local_38g].f32) {
                                D_00CB2D20[local_38g].f70 = 2;
                            } else {
                                D_00CB2D20[local_38g].f32--;
                                D_00CB2D20[local_38g].f68 -= D_00CB2D20[local_38g].f66;
                                if (D_00CB2D20[local_38g].f68 < 0) {
                                    D_00CB2D20[local_38g].f68 = D_00CB2D20[local_38g].f6A * 16;
                                }
                            }
                        }
                        if (arg0 & 0x4000) {
                            if (D_00CB2D20[local_38g].f32 == D_00CB2D20[local_38g].f30) {
                                D_00CB2D20[local_38g].f78 = D_00CB2D20[local_38g].f7A;
                                D_00CB2D20[local_38g].f70 = 2;
                            } else {
                                D_00CB2D20[local_38g].f32++;
                                D_00CB2D20[local_38g].f68 += D_00CB2D20[local_38g].f66;
                                if (D_00CB2D20[local_38g].f68 > D_00CB2D20[local_38g].f6A * 16) {
                                    D_00CB2D20[local_38g].f68 = 0;
                                }
                            }
                        }
                    } else {
                        if (arg0 & 0x4000) {
                            if (!D_00CB2D20[local_38g].f32) {
                                D_00CB2D20[local_38g].f70 = 2;
                            } else {
                                D_00CB2D20[local_38g].f32--;
                                D_00CB2D20[local_38g].f68 -= D_00CB2D20[local_38g].f66;
                                if (D_00CB2D20[local_38g].f68 < 0) {
                                    D_00CB2D20[local_38g].f68 = D_00CB2D20[local_38g].f6A * 16;
                                }
                            }
                        }
                        if (arg0 & 0x1000) {
                            if (D_00CB2D20[local_38g].f32 == D_00CB2D20[local_38g].f30) {
                                D_00CB2D20[local_38g].f78 = D_00CB2D20[local_38g].f7A;
                                D_00CB2D20[local_38g].f70 = 2;
                            } else {
                                D_00CB2D20[local_38g].f32++;
                                D_00CB2D20[local_38g].f68 += D_00CB2D20[local_38g].f66;
                                if (D_00CB2D20[local_38g].f68 > D_00CB2D20[local_38g].f6A * 16) {
                                    D_00CB2D20[local_38g].f68 = 0;
                                }
                            }
                        }
                    }
                } else if (D_00CB2D20[local_38g].f32 == D_00CB2D20[local_38g].f30) {
                    D_00CB2D20[local_38g].f78 = D_00CB2D20[local_38g].f7A;
                    D_00CB2D20[local_38g].f70 = 2;
                } else {
                    D_00CB2D20[local_38g].f32++;
                    D_00CB2D20[local_38g].f68 += D_00CB2D20[local_38g].f66;
                    if (D_00CB2D20[local_38g].f68 > D_00CB2D20[local_38g].f6A * 16) {
                        D_00CB2D20[local_38g].f68 = 0;
                    }
                }
                D_00CB2D20[local_38g].f0C = func_00642D54(D_00CB2D20[local_38g].f18, D_00CB2D20[local_38g].f7C, D_00CB2D20[local_38g].f30, D_00CB2D20[local_38g].f32);
                D_00CB2D20[local_38g].f10 = func_00642D54(D_00CB2D20[local_38g].f1C, D_00CB2D20[local_38g].f80, D_00CB2D20[local_38g].f30, D_00CB2D20[local_38g].f32);
                D_00CB2D20[local_38g].f14 = func_00642D54(D_00CB2D20[local_38g].f20, D_00CB2D20[local_38g].f84, D_00CB2D20[local_38g].f30, D_00CB2D20[local_38g].f32);
            }
        }
    }
    for (local_38g = 0; local_38g < D_00CF0DEE; local_38g++) {
        if (D_00CB2D20[local_38g].f63 == 5) {
            if (!D_00CB2D20[local_38g].f70) {
                D_00CB2D20[local_38g].f35 = 0;
                D_00CB2D20[local_38g].f18 = D_00CB2D20[local_38g].f0C;
                D_00CB2D20[local_38g].f1C = D_00CB2D20[local_38g].f10;
                D_00CB2D20[local_38g].f20 = D_00CB2D20[local_38g].f14;
                local_24g = (D_00CB2D20[local_38g].f7C - D_00CB2D20[local_38g].f18) / 0x1000;
                local_20e = (D_00CB2D20[local_38g].f80 - D_00CB2D20[local_38g].f1C) / 0x1000;
                local_1Ce = (D_00CB2D20[local_38g].f84 - D_00CB2D20[local_38g].f20) / 0x1000;
                local_3Cn = func_006631F6(local_24g * local_24g + local_20e * local_20e + local_1Ce * local_1Ce);
                D_00CB2D20[local_38g].f30 = local_3Cn / 4;
                D_00CB2D20[local_38g].f32 = 0;
                D_00CB2D20[local_38g].f70 = 1;
                func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + local_38g * 400), D_00CB2D20[local_38g].f64);
                D_00CB2D20[local_38g].f6A = D_00CF0DE8[local_38g].f178->f08 - 1;
                D_00CB2D20[local_38g].f68 = 0;
                if (local_38g == D_00CB2CDC) {
                    func_00637DF8((S_00637DF8_8 *)&D_00CB3620[0].f00);
                }
            } else {
                if (local_38g == D_00CB2CDC && !D_00CB246A) {
                    if (!D_00CB2D20[local_38g].f6E) {
                        if (arg0 & 0x8000) {
                            if (!D_00CB2D20[local_38g].f32) {
                                D_00CB2D20[local_38g].f70 = 2;
                            } else {
                                D_00CB2D20[local_38g].f32--;
                                D_00CB2D20[local_38g].f68 -= D_00CB2D20[local_38g].f66;
                                if (D_00CB2D20[local_38g].f68 < 0) {
                                    D_00CB2D20[local_38g].f68 = D_00CB2D20[local_38g].f6A * 16;
                                }
                            }
                        }
                        if (arg0 & 0x2000) {
                            if (D_00CB2D20[local_38g].f32 == D_00CB2D20[local_38g].f30) {
                                D_00CB2D20[local_38g].f78 = D_00CB2D20[local_38g].f7A;
                                D_00CB2D20[local_38g].f70 = 2;
                            } else {
                                D_00CB2D20[local_38g].f32++;
                                D_00CB2D20[local_38g].f68 += D_00CB2D20[local_38g].f66;
                                if (D_00CB2D20[local_38g].f68 > D_00CB2D20[local_38g].f6A * 16) {
                                    D_00CB2D20[local_38g].f68 = 0;
                                }
                            }
                        }
                    } else {
                        if (arg0 & 0x2000) {
                            if (!D_00CB2D20[local_38g].f32) {
                                D_00CB2D20[local_38g].f70 = 2;
                            } else {
                                D_00CB2D20[local_38g].f32--;
                                D_00CB2D20[local_38g].f68 -= D_00CB2D20[local_38g].f66;
                                if (D_00CB2D20[local_38g].f68 < 0) {
                                    D_00CB2D20[local_38g].f68 = D_00CB2D20[local_38g].f6A * 16;
                                }
                            }
                        }
                        if (arg0 & 0x8000) {
                            if (D_00CB2D20[local_38g].f32 == D_00CB2D20[local_38g].f30) {
                                D_00CB2D20[local_38g].f78 = D_00CB2D20[local_38g].f7A;
                                D_00CB2D20[local_38g].f70 = 2;
                            } else {
                                D_00CB2D20[local_38g].f32++;
                                D_00CB2D20[local_38g].f68 += D_00CB2D20[local_38g].f66;
                                if (D_00CB2D20[local_38g].f68 > D_00CB2D20[local_38g].f6A * 16) {
                                    D_00CB2D20[local_38g].f68 = 0;
                                }
                            }
                        }
                    }
                } else if (D_00CB2D20[local_38g].f32 == D_00CB2D20[local_38g].f30) {
                    D_00CB2D20[local_38g].f78 = D_00CB2D20[local_38g].f7A;
                    D_00CB2D20[local_38g].f70 = 2;
                } else {
                    D_00CB2D20[local_38g].f32++;
                    D_00CB2D20[local_38g].f68 += D_00CB2D20[local_38g].f66;
                    if (D_00CB2D20[local_38g].f68 > D_00CB2D20[local_38g].f6A * 16) {
                        D_00CB2D20[local_38g].f68 = 0;
                    }
                }
                D_00CB2D20[local_38g].f0C = func_00642D54(D_00CB2D20[local_38g].f18, D_00CB2D20[local_38g].f7C, D_00CB2D20[local_38g].f30, D_00CB2D20[local_38g].f32);
                D_00CB2D20[local_38g].f10 = func_00642D54(D_00CB2D20[local_38g].f1C, D_00CB2D20[local_38g].f80, D_00CB2D20[local_38g].f30, D_00CB2D20[local_38g].f32);
                D_00CB2D20[local_38g].f14 = func_00642D54(D_00CB2D20[local_38g].f20, D_00CB2D20[local_38g].f84, D_00CB2D20[local_38g].f30, D_00CB2D20[local_38g].f32);
            }
        }
    }
}

/* @draft 0x006361A3 ff7 func_006361A3 */
void func_006361A3(S_006361A3_8 *arg0)
{
    D_00CB2439 = 1;
    D_00CB243A = arg0->f12;
    D_00CB243C = arg0->f0C;
    D_00CB243E = arg0->f0E;
    D_00CB245A = arg0->f10;
    D_00CB245C = arg0->f14;
}

/* @draft 0x006361F4 ff7 func_006361F4 */
void func_006361F4(void)
{
    s16 local_50j;
    int local_4Cj;
    s16 local_48h[16];
    int local_28f;
    int local_24d;
    int local_20e;
    int unused_1Ca;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    int unused_8k;
    s16 local_4i;

    if (D_00CB24B0 & 0x20 && !(D_00CB24B4 & 0x20)) {
        local_14a = D_00CB2D20[D_00CB2CDC].f0C >> 12;
        local_10n = D_00CB2D20[D_00CB2CDC].f10 >> 12;
        local_Cj = D_00CB2D20[D_00CB2CDC].f14 >> 12;
        for (local_4Cj = 0; local_4Cj < D_00CB2460; local_4Cj++) {
            local_48h[local_4Cj] = 256;
            if (local_4Cj != D_00CB2CDC && !D_00CB2D20[local_4Cj].f61) {
                local_28f = D_00CB2D20[local_4Cj].f0C >> 12;
                local_24d = D_00CB2D20[local_4Cj].f10 >> 12;
                local_20e = D_00CB2D20[local_4Cj].f14 >> 12;
                if (local_14a == local_28f && local_10n == local_24d) {
                    continue;
                }
                if (local_Cj - local_20e > -256 && local_Cj - local_20e < 256) {
                    local_48h[local_4Cj] = D_00CB2D20[D_00CB2CDC].f38 - (func_00636485((S_006377E9_C *)(int)&local_14a, (S_006377E9_10 *)(int)&local_28f, (int *)(int)&local_18c) & 0xff) & 0xff;
                    if (local_48h[local_4Cj] > 128) {
                        local_48h[local_4Cj] = 256 - local_48h[local_4Cj];
                    }
                    if (local_18c >= D_00CB2D20[local_4Cj].f74 + D_00CB2D20[D_00CB2CDC].f72) {
                        local_48h[local_4Cj] = 256;
                    }
                }
            }
        }
        local_50j = D_00CB2CDC;
        local_4i = 64;
        for (local_4Cj = 0; local_4Cj < D_00CB2460; local_4Cj++) {
            if (local_48h[local_4Cj] < local_4i) {
                local_4i = local_48h[local_4Cj];
                local_50j = local_4Cj;
            }
        }
        if (local_50j != D_00CB2CDC && local_4i != 64) {
            D_00CB2D20[local_50j].f60 = 1;
        }
    }
}

/* @draft 0x0063645B ff7 func_0063645B */
s16 func_0063645B(u8 arg0)
{
    return D_008FEE10[arg0].f00;
}

/* @draft 0x00636470 ff7 func_00636470 */
s16 func_00636470(u8 arg0)
{
    return D_008FEE10[arg0].f02;
}

/* @draft 0x00636485 ff7 func_00636485 */
int func_00636485(S_006377E9_C *arg0, S_006377E9_10 *arg1, int *arg2)
{
    u8 local_Cb;
    int local_8;
    int local_4i;

    local_4i = arg1->f00 - arg0->f00;
    local_8 = arg1->f04 - arg0->f04;
    *arg2 = local_4i * local_4i + local_8 * local_8;
    *arg2 = func_006631F6(*arg2);
    local_4i = (local_4i << 12) / *arg2 / 32;
    local_8 = (local_8 << 12) / *arg2 / 32;
    if (local_4i * local_4i > local_8 * local_8) {
        if (local_4i > 0) {
            if (local_8 > 0) {
                local_Cb = D_008FC7B0[local_8];
            } else {
                local_Cb = 256 - D_008FC7B0[-local_8];
            }
        } else if (local_8 > 0) {
            local_Cb = 128 - D_008FC7B0[local_8];
        } else {
            local_Cb = D_008FC7B0[-local_8] + 128;
        }
    } else if (local_8 > 0) {
        if (local_4i > 0) {
            local_Cb = 64 - D_008FC7B0[local_4i];
        } else {
            local_Cb = 128 - (64 - D_008FC7B0[-local_4i]);
        }
    } else if (local_4i > 0) {
        local_Cb = 256 - (64 - D_008FC7B0[local_4i]);
    } else {
        local_Cb = 64 - D_008FC7B0[-local_4i] + 128;
    }
    return local_Cb - 192;
}

/* @draft 0x00636611 ff7 func_00636611 */
int func_00636611(S_00636611_8 *arg0, s16 arg1)
{
    int local_34k;
    int local_30;
    int local_2Ci;
    int local_28g;
    int local_24e;
    int local_20b;
    int local_1Cc;
    int unused_18k[2];
    int local_10o;
    int local_Ck;
    int unused_8l[2];

    local_10o = arg0->f0C >> 12;
    local_Ck = arg0->f10 >> 12;
    local_20b = arg0->f7C >> 12;
    local_1Cc = arg0->f80 >> 12;
    local_28g = local_20b - local_10o;
    local_34k = local_1Cc - local_Ck;
    local_30 = local_28g * local_28g + local_34k * local_34k;
    local_24e = (arg0->f72 + arg1) * (arg0->f72 + arg1) + 0x1000;
    if (arg1 && local_30 <= local_24e) {
        return 0;
    }
    local_2Ci = arg0->f76 * arg0->f76 >> 16;
    if (local_30 < local_2Ci || local_30 < 4) {
        arg0->f0C = arg0->f7C;
        arg0->f10 = arg0->f80;
        return 0;
    }
    arg0->f36 = (u8)func_00636485((S_006377E9_C *)(int)&local_10o, (S_006377E9_10 *)(int)&local_20b, (int *)(int)&local_30) - arg0->f35;
    return 1;
}

/* @draft 0x00636727 ff7 func_00636727 */
int func_00636727(u16 *arg0, S_00636727_C *arg1, S_00636727_10 *arg2, S_00636727_14 *arg3)
{
    s16 local_54i;
    int local_50j;
    int local_4Cj;
    int local_48h;
    int local_44h;
    int local_40f;
    int local_3C;
    int local_38c;
    int unused_34o;
    int local_30e;
    int local_2Ce;
    int local_28c;
    int unused_24m;
    int local_20p;
    int local_1Cd;
    int local_18n;
    int unused_14j;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_54i = 0;
    local_50j = 0;
    local_44h = 0;
    local_48h = 0;
    local_4Cj = 0;
    local_4Cj = 0;
    local_10o = arg1->f00 / 0x1000;
    local_Ck = arg1->f04 / 0x1000;
    local_8i = 0;
    D_00CB2CE0 = 0xffff;
    while (1) {
        func_00649A16((S_00649A16_8 *)(int)&local_40f, (S_00649A16_C *)((int)D_00CF0DF4 + *arg0 * 3 * 8 + 8), (S_00649A16_10 *)((int)D_00CF0DF4 + *arg0 * 3 * 8));
        func_00649A16((S_00649A16_8 *)(int)&local_30e, (S_00649A16_C *)((int)D_00CF0DF4 + *arg0 * 3 * 8 + 16), (S_00649A16_10 *)((int)D_00CF0DF4 + *arg0 * 3 * 8 + 8));
        func_00649A16((S_00649A16_8 *)(int)&local_20p, (S_00649A16_C *)((int)D_00CF0DF4 + *arg0 * 3 * 8), (S_00649A16_10 *)((int)D_00CF0DF4 + *arg0 * 3 * 8 + 16));
        local_50j = local_3C * (local_10o - *(s16 *)((char *)D_00CF0DF4 + (*arg0 * 3) * 8)) - local_40f * (local_Ck - *(s16 *)((char *)D_00CF0DF4 + (*arg0 * 3) * 8 + 2));
        local_44h = local_2Ce * (local_10o - *(s16 *)((char *)D_00CF0DF4 + (*arg0 * 3) * 8 + 8)) - local_30e * (local_Ck - *(s16 *)((char *)D_00CF0DF4 + (*arg0 * 3) * 8 + 10));
        local_48h = local_1Cd * (local_10o - *(s16 *)((char *)D_00CF0DF4 + (*arg0 * 3) * 8 + 16)) - local_20p * (local_Ck - *(s16 *)((char *)D_00CF0DF4 + (*arg0 * 3) * 8 + 18));
        if (local_50j >= 0 && (local_44h >= 0 && local_48h >= 0)) {
            break;
        }
        if (local_50j < 0) {
            local_54i = D_00CF0DF8[*arg0 * 3];
            if (local_54i >= 0 && !(D_00CB24EA[local_54i >> 3] >> local_54i % 8 & 1)) {
                *arg0 = local_54i;
            } else {
                arg3->f00 = local_40f;
                arg3->f04 = local_3C;
                arg3->f08 = local_38c;
                if (local_40f * arg2->f00 + local_3C * arg2->f04 >= 0) {
                    local_4Cj = 8;
                } else {
                    local_4Cj = -8;
                }
                D_00CB2CE0 = *arg0;
                D_00CB2CE4 = 0;
                break;
            }
        } else if (local_44h < 0) {
            local_54i = D_00CF0DF8[*arg0 * 3 + 1];
            if (local_54i >= 0 && !(D_00CB24EA[local_54i >> 3] >> local_54i % 8 & 1)) {
                *arg0 = local_54i;
            } else {
                arg3->f00 = local_30e;
                arg3->f04 = local_2Ce;
                arg3->f08 = local_28c;
                if (local_30e * arg2->f00 + local_2Ce * arg2->f04 >= 0) {
                    local_4Cj = 8;
                } else {
                    local_4Cj = -8;
                }
                D_00CB2CE0 = *arg0;
                D_00CB2CE4 = 1;
                break;
            }
        } else if (local_48h < 0) {
            local_54i = D_00CF0DF8[*arg0 * 3 + 2];
            if (local_54i >= 0 && !(D_00CB24EA[local_54i >> 3] >> local_54i % 8 & 1)) {
                *arg0 = local_54i;
            } else {
                arg3->f00 = local_20p;
                arg3->f04 = local_1Cd;
                arg3->f08 = local_18n;
                if (local_20p * arg2->f00 + local_1Cd * arg2->f04 >= 0) {
                    local_4Cj = 8;
                } else {
                    local_4Cj = -8;
                }
                D_00CB2CE0 = *arg0;
                D_00CB2CE4 = 2;
                break;
            }
        }
    }
    arg1->f08 = func_00649A5A((S_00649A5A_8 *)(int)&local_40f, (S_00649A5A_C *)(int)&local_30e, (S_00649A5A_10 *)(int)&local_10o, (S_00649A5A_14 *)((int)D_00CF0DF4 + *arg0 * 3 * 8));
    return local_4Cj;
}

/* WHAT IT DOES: Moves one field model a step in the direction it faces, unless something is in the way.
 * HOW: Takes the slope of the triangle it stands on, so that a step on a slope is shorter, and tries the step straight
 *      on and 32 units of angle to either side. When only one side is blocked it turns the model by 8 and tries again,
 *      up to 16 times (2 for the player's model while D_00CB1F20 is 1). For the player's model it also makes the three
 *      tests of func_00637A2B, func_00637E2A and func_006380E7. In field 263 model 1, and in field 558 every model but
 *      the player's, is never stopped.
 * Entry: the model's number. Exit: 1 when it moved, 0 when not; the model's place and direction are changed. */
/* @implements 0x00636BB1 ff7 func_00636BB1 */
int func_00636BB1(s16 arg0)
{
    int local_90h;
    int local_8Ck;
    int local_88i;
    int local_84i;
    int local_80g;
    int local_7Cj;
    int local_78g;
    int unused_74;
    int local_70e;
    int local_6Ch;
    int local_68f;
    int unused_64p;
    int local_60f;
    int local_5Cf;
    int local_58c;
    int unused_54n;
    int local_50d;
    int local_4Cd;
    int local_48a;
    int unused_44l;
    int local_40c;
    int local_3Cc;
    int local_38;
    int unused_34k;
    int local_30a;
    int local_2Cd;
    int unused_28i[2];
    S_0040AA70_m8 *local_20n;
    int local_1C;
    int local_18o;
    int local_14;
    int local_10l;
    u32 local_Cl;
    int local_8i;
    u16 local_4i;

    local_4i = D_00CB2D20[arg0].f78;
    local_80g = *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 8) - *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8);
    local_7Cj = *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 10) - *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 2);
    local_78g = *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 12) - *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 4);
    local_70e = *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 16) - *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 8);
    local_6Ch = *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 18) - *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 10);
    local_68f = *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 20) - *(s16 *)((char *)D_00CF0DF4 + (local_4i * 3) * 8 + 12);
    func_006498EF((S_006498EF_8 *)(int)&local_80g, (S_006498EF_C *)(int)&local_70e, (S_006498EF_10 *)(int)&local_60f);
    local_60f /= 256;
    local_5Cf /= 256;
    local_58c /= 256;
    func_00663370((P_00A21A58 *)(int)&local_60f, (P_00A21A58 *)(int)&local_60f);
    local_60f = (local_58c << 12) / func_00663208(local_60f * local_60f / 0x1000 + local_58c * local_58c / 0x1000);
    local_5Cf = (local_58c << 12) / func_00663208(local_5Cf * local_5Cf / 0x1000 + local_58c * local_58c / 0x1000);
    if (local_60f > 0x1000) {
        local_60f = 0x1000;
    }
    if (local_60f < -0x1000) {
        local_60f = -0x1000;
    }
    if (local_5Cf > 0x1000) {
        local_5Cf = 0x1000;
    }
    if (local_5Cf < -0x1000) {
        local_5Cf = -0x1000;
    }
    if (local_58c > 0x1000) {
        local_58c = 0x1000;
    }
    if (local_58c < -0x1000) {
        local_58c = -0x1000;
    }
    local_88i = local_60f;
    if (local_88i < 0) {
        local_88i = -local_88i;
    }
    local_90h = local_5Cf;
    if (local_90h < 0) {
        local_90h = -local_90h;
    }
    local_Cl = 0;
    local_20n = func_00675C8B();
    while (1) {
        local_Cl++;
        if (arg0 == D_00CB2CDC && D_00CB1F20 == 1) {
            if (local_Cl > 2) {
                D_00CB1F20 = 0;
                break;
            }
        } else if (local_Cl > 16) {
            break;
        }
        local_50d = func_0063645B(D_00CB2D20[arg0].f36) * local_88i / 0x1000;
        local_4Cd = -(func_00636470(D_00CB2D20[arg0].f36) * local_90h) / 0x1000;
        local_50d = local_50d * D_00CB2D20[arg0].f76 / 256;
        local_4Cd = local_4Cd * D_00CB2D20[arg0].f76 / 256;
        local_50d = D_00CB2D20[arg0].f0C + local_50d;
        local_4Cd = D_00CB2D20[arg0].f10 + local_4Cd;
        local_48a = D_00CB2D20[arg0].f14;
        local_30a = func_0063645B(D_00CB2D20[arg0].f36 + 32) * D_00CB2D20[arg0].f72;
        local_2Cd = -func_00636470(D_00CB2D20[arg0].f36 + 32) * D_00CB2D20[arg0].f72;
        local_40c = local_50d + local_30a;
        local_3Cc = local_4Cd + local_2Cd;
        local_38 = local_48a;
        local_14 = func_00636727((u16 *)(int)&local_4i, (S_00636727_C *)(int)&local_40c, (S_00636727_10 *)(int)&local_30a, (S_00636727_14 *)(int)&local_70e);
        if (func_00637694(arg0, (S_00637694_C *)(int)&local_40c)) {
            local_8i = 1;
        } else {
            local_8i = 0;
        }
        local_4i = D_00CB2D20[arg0].f78;
        local_30a = func_0063645B(D_00CB2D20[arg0].f36 - 32) * D_00CB2D20[arg0].f72;
        local_2Cd = -func_00636470(D_00CB2D20[arg0].f36 - 32) * D_00CB2D20[arg0].f72;
        local_40c = local_50d + local_30a;
        local_3Cc = local_4Cd + local_2Cd;
        local_38 = local_48a;
        local_1C = func_00636727((u16 *)(int)&local_4i, (S_00636727_C *)(int)&local_40c, (S_00636727_10 *)(int)&local_30a, (S_00636727_14 *)(int)&local_60f);
        if (func_00637694(arg0, (S_00637694_C *)(int)&local_40c)) {
            local_18o = 1;
        } else {
            local_18o = 0;
        }
        local_4i = D_00CB2D20[arg0].f78;
        local_30a = func_0063645B(D_00CB2D20[arg0].f36) * D_00CB2D20[arg0].f72;
        local_2Cd = -func_00636470(D_00CB2D20[arg0].f36) * D_00CB2D20[arg0].f72;
        local_40c = local_50d + local_30a;
        local_3Cc = local_4Cd + local_2Cd;
        local_38 = local_48a;
        local_8Ck = func_00636727((u16 *)(int)&local_4i, (S_00636727_C *)(int)&local_40c, (S_00636727_10 *)(int)&local_30a, (S_00636727_14 *)(int)&local_80g);
        if (func_00637694(arg0, (S_00637694_C *)(int)&local_40c) && !local_8Ck) {
            local_10l = 8;
        } else {
            local_10l = 0;
        }
        if (!local_8Ck && (!local_14 && (!local_1C && (!local_10l && (!local_8i && !local_18o))))) {
            break;
        }
        if (arg0 == D_00CB2CDC && !D_00CB246A) {
            if (local_10l || (local_8i || local_18o)) {
                break;
            }
        } else if (local_8Ck && (!local_14 && !local_1C)) {
            D_00CB2D20[arg0].f36 -= local_8Ck;
        } else if (local_10l && (!local_8i && !local_18o)) {
            D_00CB2D20[arg0].f36 -= local_10l;
        }
        if (local_14 && local_1C) {
            break;
        }
        if (local_14 || local_8i) {
            D_00CB2D20[arg0].f36 -= 8;
        } else if (local_1C || local_18o) {
            D_00CB2D20[arg0].f36 += 8;
        }
    }
    local_84i = func_00636727((u16 *)(arg0 * 136 + (int)&D_00CB2D20[0].f78), (S_00636727_C *)(int)&local_50d, (S_00636727_10 *)(int)&local_30a, (S_00636727_14 *)(int)&local_80g);
    if (arg0 == D_00CB2CDC && !D_00CB246A) {
        D_00CB1F20 = func_00637A2B((S_00637A2B_8 *)(arg0 * 136 + (int)&D_00CB2D20[0].f00), (S_006380E7_C *)&D_00CB3620[0].f00, (S_00637A2B_10 *)(int)&local_50d);
        if (!D_00CB246E) {
            func_00637E2A((S_00637E2A_8 *)(arg0 * 136 + (int)&D_00CB2D20[0].f00), (S_006361A3_8 *)((int)D_00CF0B04 + 56), (S_00637E2A_10 *)(int)&local_50d);
        }
        func_006380E7((S_006380E7_8 *)(arg0 * 136 + (int)&D_00CB2D20[0].f00), (S_006380E7_C *)((int)D_00CF0B04 + 344), (S_006380E7_10 *)(int)&local_50d);
    }
    if (D_00CF0B18 == 263 && arg0 == 1) {
        local_8Ck = 0;
        local_14 = 0;
        local_1C = 0;
        local_10l = 0;
        local_8i = 0;
        local_18o = 0;
        local_84i = 0;
    }
    if (D_00CF0B18 == 558 && arg0 != D_00CB2CDC) {
        local_8Ck = 0;
        local_14 = 0;
        local_1C = 0;
        local_10l = 0;
        local_8i = 0;
        local_18o = 0;
        local_84i = 0;
    }
    if (!local_8Ck && (!local_14 && (!local_1C && (!local_10l && (!local_8i && (!local_18o && !local_84i)))))) {
        D_00CB2D20[arg0].f0C = local_50d;
        D_00CB2D20[arg0].f10 = local_4Cd;
        D_00CB2D20[arg0].f14 = local_48a << 12;
        if (!D_00CB2D20[arg0].f63 && arg0 == D_00CB2CDC) {
            D_00CB2D20[arg0].f66 = 16;
            if (D_00CB24A0 & 0x40) {
                if (D_00CF0DE8[arg0].f22 > D_00CB2468) {
                    D_00CB2D20[arg0].f64 = D_00CB2468;
                } else {
                    D_00CB2D20[arg0].f64 = 0;
                }
            } else if (D_00CF0DE8[arg0].f22 > D_00CB2466) {
                D_00CB2D20[arg0].f64 = D_00CB2466;
            } else {
                D_00CB2D20[arg0].f64 = 0;
            }
        }
        return 1;
    }
    return 0;
}

/* @draft 0x00637694 ff7 func_00637694 */
int func_00637694(s16 arg0, S_00637694_C *arg1)
{
    int local_20k;
    int local_1Cl;
    s16 local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = 0;
    local_20k = D_00CB2D20[arg0].f72;
    for (local_18g = 0; local_18g < D_00CB2460; local_18g++) {
        if (local_18g != arg0 && !D_00CB2D20[local_18g].f5F) {
            local_1Cl = (D_00CB2D20[local_18g].f14 >> 12) - arg1->f08;
            if (local_1Cl > -127 && local_1Cl < 128) {
                local_10c = D_00CB2D20[local_18g].f0C - arg1->f00 >> 12;
                local_14e = D_00CB2D20[local_18g].f10 - arg1->f04 >> 12;
                local_8g = (local_20k + D_00CB2D20[local_18g].f72) / 2;
                local_8g *= local_8g;
                local_Ch = local_10c * local_10c + local_14e * local_14e;
                if (local_8g > local_Ch) {
                    if (arg0 == D_00CB2CDC) {
                        D_00CB2D20[local_18g].f5E = 1;
                    }
                    local_4i = 1;
                }
            }
        }
    }
    return local_4i;
}

/* @draft 0x006377E9 ff7 func_006377E9 */
int func_006377E9(S_006380E7_C *arg0, S_006377E9_C *arg1, S_006377E9_10 *arg2)
{
    int local_4i;

    local_4i = -(((arg0->f00 - arg1->f00) * (arg0->f06 - arg0->f00) + (arg0->f02 - arg1->f04) * (arg0->f08 - arg0->f02) + (arg0->f04 - arg1->f08) * (arg0->f0A - arg0->f04)) * 256) / ((arg0->f06 - arg0->f00) * (arg0->f06 - arg0->f00) + (arg0->f08 - arg0->f02) * (arg0->f08 - arg0->f02) + (arg0->f0A - arg0->f04) * (arg0->f0A - arg0->f04));
    arg2->f00 = (local_4i * (arg0->f06 - arg0->f00) >> 8) + arg0->f00;
    arg2->f04 = (local_4i * (arg0->f08 - arg0->f02) >> 8) + arg0->f02;
    arg2->f08 = (local_4i * (arg0->f0A - arg0->f04) >> 8) + arg0->f04;
    if (((arg0->f00 - arg2->f00 >= 0 && arg0->f06 - arg2->f00 <= 0) || (arg0->f00 - arg2->f00 <= 0 && arg0->f06 - arg2->f00 >= 0)) && ((arg0->f02 - arg2->f04 >= 0 && arg0->f08 - arg2->f04 <= 0) || (arg0->f02 - arg2->f04 <= 0 && arg0->f08 - arg2->f04 >= 0))) {
        local_4i = (arg2->f00 - arg1->f00) * (arg2->f00 - arg1->f00) + (arg2->f04 - arg1->f04) * (arg2->f04 - arg1->f04) + (arg2->f08 - arg1->f08) * (arg2->f08 - arg1->f08);
    } else {
        local_4i = -1;
    }
    return local_4i;
}

/* @draft 0x00637A2B ff7 func_00637A2B */
u8 func_00637A2B(S_00637A2B_8 *arg0, S_006380E7_C *arg1, S_00637A2B_10 *arg2)
{
    u8 local_50j;
    int local_4Cj;
    int local_48e[4];
    int local_38f[4];
    int local_28e[4];
    S_006377E9_10 *local_18b;
    int local_14p;
    S_006377E9_C *local_10a;
    S_00637A2B_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_50j = 0;
    local_10a = (S_006377E9_C *)(int)local_28e;
    local_Cj = (S_00637A2B_mC *)(int)local_48e;
    local_18b = (S_006377E9_10 *)(int)local_38f;
    local_10a->f00 = arg0->f0C >> 12;
    local_10a->f04 = arg0->f10 >> 12;
    local_10a->f08 = arg0->f14 >> 12;
    local_Cj->f00 = arg2->f00 >> 12;
    local_Cj->f04 = arg2->f04 >> 12;
    local_Cj->f08 = arg0->f14 >> 12;
    for (local_4Cj = 0; local_4Cj < 32; local_4Cj++, arg1++) {
        if (*(s8 *)((char *)arg1 + 12) == 1) {
            arg1->f15 = 0;
            local_4i = func_006377E9(arg1, local_10a, local_18b);
            if (local_4i != -1 && local_4i < arg0->f72 * arg0->f72) {
                if (arg1->f16 == 1) {
                    local_50j = 1;
                }
                if (!arg1->f0E) {
                    arg1->f12 = 1;
                }
                arg1->f0E = 1;
                local_8h = (arg1->f06 - arg1->f00) * (local_10a->f04 - arg1->f02) - (local_10a->f00 - arg1->f00) * (arg1->f08 - arg1->f02);
                local_14p = (arg1->f06 - arg1->f00) * (local_Cj->f04 - arg1->f02) - (local_Cj->f00 - arg1->f00) * (arg1->f08 - arg1->f02);
                if ((local_8h >= 0 && local_14p < 0) || ((local_14p >= 0 && local_8h < 0) || ((local_8h > 0 && local_14p <= 0) || (local_14p > 0 && local_8h <= 0)))) {
                    arg1->f0F = 1;
                }
                if (local_10a->f00 != local_18b->f00 || local_10a->f04 != local_10a->f04) {
                    arg1->f14 = func_00636485(local_10a, local_18b, (int *)(int)&local_4i);
                    if ((u8)(arg1->f14 - arg0->f36 + 64) < 128) {
                        arg1->f10 = 1;
                        arg1->f15 = 1;
                    }
                } else {
                    arg1->f10 = 1;
                    arg1->f15 = 1;
                }
            } else {
                if (arg1->f0E == 1) {
                    arg1->f13 = 1;
                }
                arg1->f0E = 0;
            }
        }
    }
    return local_50j;
}

/* @draft 0x00637CA5 ff7 func_00637CA5 */
void func_00637CA5(S_00637CA5_8 *arg0, S_006380E7_C *arg1)
{
    int local_30;
    int local_2Cj[4];
    int local_1Ch[4];
    S_006377E9_10 *local_Cg;
    S_006377E9_C *local_8g;
    int local_4i;

    local_8g = (S_006377E9_C *)(int)local_1Ch;
    local_Cg = (S_006377E9_10 *)(int)local_2Cj;
    if (D_00CF0910 && D_00CB246A == 1) {
    } else {
        local_8g->f00 = arg0->f0C >> 12;
        local_8g->f04 = arg0->f10 >> 12;
        local_8g->f08 = arg0->f14 >> 12;
        for (local_30 = 0; local_30 < 32; local_30++, arg1++) {
            if (*(s8 *)((char *)arg1 + 12) == 1) {
                local_4i = func_006377E9(arg1, local_8g, local_Cg);
                if (local_4i != -1 && local_4i < arg0->f72 * arg0->f72) {
                    if (!arg1->f0E) {
                        arg1->f12 = 1;
                    }
                    arg1->f0E = 1;
                } else {
                    if (arg1->f0E == 1) {
                        arg1->f13 = 1;
                    }
                    arg1->f0E = 0;
                }
                if (arg1->f15 == 1 && ((u8)(arg1->f14 - arg0->f36 + 32) < 64 && (D_00CB24B0 & 0x20 && !(D_00CB24B4 & 0x20)))) {
                    arg1->f11 = 1;
                }
            }
        }
    }
}

/* @draft 0x00637DF8 ff7 func_00637DF8 */
void func_00637DF8(S_00637DF8_8 *arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 32; local_4i++, arg0++) {
        arg0->f15 = 0;
    }
}

/* @draft 0x00637E2A ff7 func_00637E2A */
void func_00637E2A(S_00637E2A_8 *arg0, S_006361A3_8 *arg1, S_00637E2A_10 *arg2)
{
    int local_4Cm;
    int local_48h[4];
    int local_38e[4];
    int local_28[4];
    S_006377E9_10 *local_18e;
    int local_14c;
    S_006377E9_C *local_10a;
    S_00637E2A_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_10a = (S_006377E9_C *)(int)local_28;
    local_Ci = (S_00637E2A_mC *)(int)local_48h;
    local_18e = (S_006377E9_10 *)(int)local_38e;
    local_10a->f00 = arg0->f0C >> 12;
    local_10a->f04 = arg0->f10 >> 12;
    local_10a->f08 = arg0->f14 >> 12;
    local_Ci->f00 = arg2->f00 >> 12;
    local_Ci->f04 = arg2->f04 >> 12;
    local_Ci->f08 = arg0->f14 >> 12;
    for (local_4Cm = 0; local_4Cm < 12; local_4Cm++, arg1++) {
        if (arg1->f12 != 0x7fff) {
            local_4i = func_006377E9((S_006380E7_C *)arg1, local_10a, local_18e);
            if (local_4i != -1 && local_4i < arg0->f72 * arg0->f72) {
                local_8h = (arg1->f06 - arg1->f00) * (local_10a->f04 - arg1->f02) - (local_10a->f00 - arg1->f00) * (arg1->f08 - arg1->f02);
                local_14c = (arg1->f06 - arg1->f00) * (local_Ci->f04 - arg1->f02) - (local_Ci->f00 - arg1->f00) * (arg1->f08 - arg1->f02);
                if ((local_8h >= 0 && local_14c < 0) || ((local_14c >= 0 && local_8h < 0) || ((local_8h > 0 && local_14c <= 0) || (local_14c > 0 && local_8h <= 0)))) {
                    func_006361A3(arg1);
                }
            }
        }
    }
}

/* @draft 0x00637FE4 ff7 func_00637FE4 */
s16 func_00637FE4(S_006380E7_C *arg0, u8 arg1)
{
    u8 local_8a;
    s16 local_4i;

    local_4i = 0;
    switch (arg1) {
    case 0:
    case 2:
    case 4:
        local_8a = 1 << arg0->f0D;
        if (!(D_00CB252A[arg0->f0C] & local_8a)) {
            local_4i = 1;
        }
        D_00CB252A[arg0->f0C] |= local_8a;
        break;
    case 1:
    case 3:
    case 5:
        local_8a = 1 << arg0->f0D ^ 0xff;
        if ((D_00CB252A[arg0->f0C] | local_8a) == 255) {
            local_4i = 1;
        }
        D_00CB252A[arg0->f0C] &= local_8a;
    }
    return local_4i;
}

/* @draft 0x006380E7 ff7 func_006380E7 */
void func_006380E7(S_006380E7_8 *arg0, S_006380E7_C *arg1, S_006380E7_10 *arg2)
{
    int local_50j;
    int local_4Cj[4];
    int local_3Ci[4];
    s16 local_2Cj[2];
    s16 local_28e[2];
    u8 local_24b;
    int local_20p[4];
    S_006377E9_10 *local_10a;
    S_006377E9_C *local_Cj;
    S_006380E7_m8 *local_8h;
    int local_4i;

    local_2Cj[0] = 0;
    local_2Cj[1] = 54;
    local_28e[0] = 122;
    local_28e[1] = 298;
    local_Cj = (S_006377E9_C *)(int)local_20p;
    local_8h = (S_006380E7_m8 *)(int)local_4Cj;
    local_10a = (S_006377E9_10 *)(int)local_3Ci;
    local_Cj->f00 = arg0->f0C >> 12;
    local_Cj->f04 = arg0->f10 >> 12;
    local_Cj->f08 = arg0->f14 >> 12;
    local_8h->f00 = arg2->f00 >> 12;
    local_8h->f04 = arg2->f04 >> 12;
    local_8h->f08 = arg0->f14 >> 12;
    for (local_50j = 0; local_50j < 12; local_50j++, *(int *)&arg1 += 16) {
        if (arg1->f0C != 255) {
            local_4i = func_006377E9(arg1, local_Cj, local_10a);
            if (local_4i != -1 && local_4i < arg0->f72 * arg0->f72) {
                if (local_Cj->f00 == local_10a->f00 && local_Cj->f04 == local_10a->f04) {
                    if (func_00637FE4(arg1, arg1->f0E) == 1) {
                        func_0064602B(local_2Cj[arg1->f0F]);
                    }
                } else {
                    local_24b = func_00636485(local_Cj, local_10a, (int *)(int)&local_4i);
                    if ((u8)(local_24b - arg0->f36 + 64) < 128 && func_00637FE4(arg1, arg1->f0E) == 1) {
                        func_0064602B(local_2Cj[arg1->f0F]);
                    }
                }
            } else {
                if (arg1->f0E > 3 && (arg1->f06 - arg1->f00) * (local_Cj->f04 - arg1->f02) - (arg1->f08 - arg1->f02) * (local_Cj->f00 - arg1->f00) > 0) {
                    continue;
                }
                if ((arg1->f0E == 2 || arg1->f0E == 4) && func_00637FE4(arg1, 1) == 1) {
                    func_0064602B(local_2Cj[arg1->f0F]);
                }
                if ((arg1->f0E == 3 || arg1->f0E == 5) && func_00637FE4(arg1, 0) == 1) {
                    func_0064602B(local_2Cj[arg1->f0F]);
                }
            }
        }
    }
}

/* @draft 0x00638390 ff7 func_00638390 */
void func_00638390(S_006380E7_C *arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 12; local_4i++, *(int *)&arg0 += 16) {
        if (arg0->f0C != 255) {
            switch (arg0->f0E) {
            case 0:
            case 2:
            case 4:
                func_00637FE4(arg0, 1);
                break;
            case 1:
            case 3:
            case 5:
                func_00637FE4(arg0, 0);
            }
        }
    }
}
