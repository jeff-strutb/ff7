#include "game.h"

/* @draft 0x00512550 ff7 func_00512550 */
void func_00512550(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4338C) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_00890048;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/GESUI1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4338C, local_18e);
    }
}

/* @draft 0x005125E0 ff7 func_005125E0 */
void func_005125E0(int arg0, int arg1)
{
    func_00512550();
    D_00890098 = 1;
    D_00B43388 = 0;
    D_00B41380 = 400;
    func_0051264A(arg0, arg1);
}

/* @draft 0x00512615 ff7 func_00512615 */
void func_00512615(int arg0, int arg1)
{
    func_00512550();
    D_00890098 = 1;
    D_00B43388 = 0;
    D_00B41380 = 400;
    func_0051343C(arg0, arg1);
}

/* @draft 0x0051264A ff7 func_0051264A */
void func_0051264A(int arg0, int arg1)
{
    S_0051264A_m8 *local_8a;
    s16 local_4i;

    D_00B4137C = arg0;
    for (local_4i = 0; local_4i < 0x1000; local_4i++) {
        D_00B41388[local_4i] = func_00661FF8(local_4i);
    }
    local_8a = (S_0051264A_m8 *)(func_005BEBC0((int)func_00512724) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_8a + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)((int)local_8a + 12));
    if (local_8a->f08 > local_8a->f10) {
        D_00890098 *= -1;
    }
    func_00430CA2(306, arg1, 64);
}

/* @draft 0x00512724 ff7 func_00512724 */
void func_00512724(void)
{
    S_00512724_m14 *local_14i;
    int unused_10o[2];
    s16 local_8e;
    S_00512724_m4 *local_4i;

    local_4i = (S_00512724_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            func_005BFBD5(0x1000, 4);
        }
        if (local_4i->f02 == 20) {
            func_005BFBD5(0, 8);
        }
        if (!local_4i->f02) {
            local_14i = (S_00512724_m14 *)(func_005BEBC0((int)func_00512B24) * 32 + (int)&D_00BECDC8[0].f00);
        }
        if (local_4i->f02 > 36 && local_4i->f02 < 44) {
            for (local_8e = 0; local_8e < 10; local_8e++) {
                if (D_00B4137C & 1 << local_8e) {
                    local_14i = (S_00512724_m14 *)(func_005BEBC0((int)func_00512A0F) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_8e, D_00BD2828[local_8e].f2B, (P_00BADF18 *)((int)local_14i + 4));
                    local_14i->f04 += rand() % 600 - 300;
                    local_14i->f06 += rand() % 600 - 300;
                    local_14i->f08 += rand() % 600 - 300;
                    local_14i->f1A = 1;
                    local_14i = (S_00512724_m14 *)(func_005BEBC0((int)func_00512A0F) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_8e, D_00BD2828[local_8e].f2B, (P_00BADF18 *)((int)local_14i + 4));
                    local_14i->f04 += rand() % 0x578 - 700;
                    local_14i->f06 += rand() % 0x578 - 700;
                    local_14i->f08 += rand() % 0x578 - 700;
                    local_14i->f1A = 0;
                }
            }
        }
        if (local_4i->f02 == 40) {
            for (local_8e = 0; local_8e < 10; local_8e++) {
                if (D_00B4137C & 1 << local_8e) {
                    func_005C00C8(local_8e);
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00512A0F ff7 func_00512A0F */
void func_00512A0F(void)
{
    S_00512A0F_m4 *local_4i;

    local_4i = (S_00512A0F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f1A ? 0x2800 : 0x1800, 0);
    D_008900AC = local_4i->f02;
    D_008900A0 = func_00688985(D_008900B0[local_4i->f1A], D_00B4338C);
    if (local_4i->f1A != 1) {
        D_008900A4 = func_00688945(0, D_00B4338C);
    } else {
        D_008900A4 = func_00428470(3, D_0099F688);
    }
    D_00B41378 = func_005D1F6B((S_005D1F6B_8 *)&D_008900A0, D_00BD27D8 + 112, 12, D_00B41378);
    if (D_00DB2454) {
    } else if (D_008900A0) {
        local_4i->f02++;
        if (local_4i->f02 == D_008900A0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00512B24 ff7 func_00512B24 */
void func_00512B24(void)
{
    P_00824EA0 *local_54i;
    s16 local_50j;
    int unused_4Cf;
    int local_48h;
    s16 local_44h;
    int unused_40a;
    S_00512B24_m3C *local_3C;
    s16 local_38c[2];
    s16 local_34;
    s16 local_30e;
    s16 local_2Ce[2];
    s16 local_28c;
    s16 local_24c;
    s16 local_20p[2];
    s16 local_1Cd;
    s16 local_18n[2];
    s16 local_14n;
    S_00512B24_m10 *local_10o;
    s16 local_Ck;
    s16 local_8i;
    int unused_4m;

    local_10o = (S_00512B24_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_50j = local_10o->f02 * D_00B41380 - 1000;
    local_8i = 0;
    local_44h = 0x7808;
    local_3C = (S_00512B24_m3C *)func_00666D07();
    *(u8 *)((char *)local_3C + 7) |= 2;
    local_3C->f00 = local_3C->f00 & 0xffffff | 0x9000000;
    *(u8 *)((char *)local_3C + 7) = 44;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    for (local_24c = 0xfffc; local_24c < 16; local_24c++) {
        for (local_30e = 0; local_30e < 16; local_30e++) {
            local_Ck = local_24c - local_50j / 1000;
            local_18n[0] = (local_30e - 8) * 1000;
            local_14n = (local_50j + (local_Ck - 8) * 1000) * D_00890098;
            local_20p[0] = (local_30e - 8) * 1000 + 1000;
            local_1Cd = (local_50j + (local_Ck - 8) * 1000) * D_00890098;
            local_2Ce[0] = (local_30e - 8) * 1000;
            local_28c = (local_50j + (local_Ck - 8) * 1000 + 1000) * D_00890098;
            local_38c[0] = (local_30e - 8) * 1000 + 1000;
            local_34 = (local_50j + (local_Ck - 8) * 1000 + 1000) * D_00890098;
            local_18n[1] = func_005133DE(local_10o->f02 * 160 - local_Ck * 400, local_30e) - 200;
            local_2Ce[1] = func_005133DE(local_10o->f02 * 160 - (local_Ck + 1) * 400, local_30e) - 200;
            local_20p[1] = func_005133DE(local_10o->f02 * 160 - local_Ck * 400, local_30e + 1) - 200;
            local_38c[1] = func_005133DE(local_10o->f02 * 160 - (local_Ck + 1) * 400, local_30e + 1) - 200;
            func_0066749B((P_00A9D7E0 *)(int)local_18n, (P_00A488B4 *)(int)local_2Ce, (P_00A488B4 *)(int)local_20p);
            func_006674CD();
            func_006674EE((S_006670D7_8 *)(int)local_38c);
            func_006674FB();
            func_0066752E((int *)(int)&local_48h);
            if (local_48h > 0) {
                local_3C->f00 = 0x9000000;
                local_3C->f04 = D_00B43388 * 0x10101 + (D_00B43388 - 128 ? 0x2e000000 : 0x2c000000);
                local_3C->f0C = local_30e * 64;
                local_3C->f0D = local_Ck * 64;
                local_3C->f14 = (local_30e + 1) * 64;
                local_3C->f15 = local_Ck * 64;
                local_3C->f1C = local_30e * 64;
                local_3C->f1D = (local_Ck + 1) * 64;
                local_3C->f24 = (local_30e + 1) * 64;
                local_3C->f25 = (local_Ck + 1) * 64;
                if (!local_3C->f14) {
                    local_3C->f24 = 255;
                    local_3C->f14 = 255;
                }
                if (!local_3C->f1D) {
                    local_3C->f25 = 255;
                    local_3C->f1D = 255;
                }
                if ((local_30e & 7) >= 4) {
                    func_00513386((u8 *)((int)local_3C + 12), (u8 *)((int)local_3C + 20));
                    func_00513386((u8 *)((int)local_3C + 28), (u8 *)((int)local_3C + 36));
                }
                if ((local_Ck & 7) >= 4) {
                    func_00513386((u8 *)((int)local_3C + 13), (u8 *)((int)local_3C + 29));
                    func_00513386((u8 *)((int)local_3C + 21), (u8 *)((int)local_3C + 37));
                }
                local_3C->f16 = local_8i;
                local_3C->f0E = local_44h;
                if (D_00B43388 != 128) {
                    local_54i = func_00688945(2, D_00B4338C);
                    if (local_54i) {
                        func_00666D6A(11, 1, (S_00428FFC_mC *)local_54i);
                    }
                } else {
                    local_54i = func_00688945(3, D_00B4338C);
                    if (local_54i) {
                        func_00666D6A(11, 4, (S_00428FFC_mC *)local_54i);
                    }
                }
                func_00669EEE((S_00669EEE_m64 *)local_3C);
            }
        }
    }
    local_50j = local_10o->f02 * 25;
    if (0) {
        for (local_24c = 0xfffe; local_24c < 16; local_24c++) {
            for (local_30e = 0; local_30e < 16; local_30e++) {
                local_18n[0] = (local_30e - 8) * 1000;
                local_14n = (local_50j + (local_24c - 8) * 1000) * D_00890098;
                local_20p[0] = (local_30e - 8) * 1000 + 1000;
                local_1Cd = (local_50j + (local_24c - 8) * 1000) * D_00890098;
                local_2Ce[0] = (local_30e - 8) * 1000;
                local_28c = (local_50j + (local_24c - 8) * 1000 + 1000) * D_00890098;
                local_38c[0] = (local_30e - 8) * 1000 + 1000;
                local_34 = (local_50j + (local_24c - 8) * 1000 + 1000) * D_00890098;
                local_38c[1] = 0;
                local_2Ce[1] = local_38c[1];
                local_20p[1] = local_2Ce[1];
                local_18n[1] = local_20p[1];
                func_0066749B((P_00A9D7E0 *)(int)local_18n, (P_00A488B4 *)(int)local_20p, (P_00A488B4 *)(int)local_2Ce);
                func_006674CD();
                func_006674EE((S_006670D7_8 *)(int)local_38c);
                func_006674FB();
                func_0066752E((int *)(int)&local_48h);
                if (local_48h > 0) {
                    local_3C->f00 = 0x9000000;
                    local_3C->f04 = D_00B43388 * 0x10101 + (D_00B43388 - 128 ? 0x2e000000 : 0x2c000000);
                    local_3C->f0C = local_30e * 32;
                    local_3C->f0D = local_24c * 32;
                    local_3C->f14 = (local_30e + 1) * 32;
                    local_3C->f15 = local_24c * 32;
                    local_3C->f1C = local_30e * 32;
                    local_3C->f1D = (local_24c + 1) * 32;
                    local_3C->f24 = (local_30e + 1) * 32;
                    local_3C->f25 = (local_24c + 1) * 32;
                    if (!local_3C->f14) {
                        local_3C->f24 = 255;
                        local_3C->f14 = 255;
                    }
                    if (!local_3C->f1D) {
                        local_3C->f25 = 255;
                        local_3C->f1D = 255;
                    }
                    if ((local_30e & 7) >= 4) {
                        func_00513386((u8 *)((int)local_3C + 12), (u8 *)((int)local_3C + 20));
                        func_00513386((u8 *)((int)local_3C + 28), (u8 *)((int)local_3C + 36));
                    }
                    if ((local_24c & 7) >= 4) {
                        func_00513386((u8 *)((int)local_3C + 13), (u8 *)((int)local_3C + 29));
                        func_00513386((u8 *)((int)local_3C + 21), (u8 *)((int)local_3C + 37));
                    }
                    local_3C->f16 = local_8i;
                    local_3C->f0E = local_44h;
                    func_00669EEE((S_00669EEE_m64 *)local_3C);
                }
            }
        }
    }
    D_00B41378 = (S_0044246C_m50 *)local_3C;
    if (D_00DB2454) {
    } else {
        D_00B41380 -= 3;
        if (local_10o->f02 < 4) {
            D_00B43388 += 32;
        }
        if (local_10o->f02 > 42) {
            D_00B43388 -= 16;
        }
        local_10o->f02++;
        if (local_10o->f02 == 50) {
            local_10o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00513386 ff7 func_00513386 */
void func_00513386(u8 *arg0, u8 *arg1)
{
    int unused_4m;

    if (!*arg0) {
        *arg0 = 255;
    } else {
        *arg0 = 256 - *arg0;
    }
    if (*arg1 == 255) {
        *arg1 = 0;
    } else {
        *arg1 = 256 - *arg1;
    }
}

/* @draft 0x005133DE ff7 func_005133DE */
s16 func_005133DE(s16 arg0, s16 arg1)
{
    s16 local_4i;

    if (arg0 < 0 || arg0 > 0x800) {
        arg0 = 0;
    }
    local_4i = -D_00B41388[arg0] * 0x9c4 >> 12;
    local_4i = D_00B41588[arg1 * 96] * local_4i >> 12;
    return local_4i;
}

/* @draft 0x0051343C ff7 func_0051343C */
void func_0051343C(int arg0, int arg1)
{
    S_0051343C_m8 *local_8a;
    s16 local_4i;

    D_00B4137C = arg0;
    for (local_4i = 0; local_4i < 0x1000; local_4i++) {
        D_00B41388[local_4i] = func_00661FF8(local_4i);
    }
    local_8a = (S_0051343C_m8 *)(func_005BEBC0((int)func_00512724) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_8a + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)((int)local_8a + 12));
    if (local_8a->f08 < local_8a->f10) {
        D_00890098 *= -1;
    }
    func_00430CA2(306, arg1, 64);
}
