#include "game.h"

/* @draft 0x004D4700 ff7 func_004D4700 */
void func_004D4700(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B2C2AC) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_00824F00;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/FULL", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B2C2AC, local_18e);
    }
}

/* @draft 0x004D4790 ff7 func_004D4790 */
void func_004D4790(int arg0, int arg1)
{
    D_00B2AAC0 = 0;
    func_004D4700();
    func_004D47B4(arg0, arg1);
}

/* @draft 0x004D47B4 ff7 func_004D47B4 */
void func_004D47B4(int arg0, int arg1)
{
    func_004D560A();
    func_004D4803();
    func_005BEBC0((int)func_004D4836);
    func_005BFCAE(arg0, arg1, 0, (int)func_004D48E1);
    func_005BFF63(32, func_005C00A2(arg0), 510);
}

/* @draft 0x004D4803 ff7 func_004D4803 */
void func_004D4803(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00B2A790[local_4i] = 0;
    }
}

/* @draft 0x004D4836 ff7 func_004D4836 */
void func_004D4836(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 200; local_Cb++) {
        if (D_00B2A790[local_Cb]) {
            ((int (*)(int))D_00B2A790[local_Cb])(local_Cb * 28 + (int)&D_00B2ACC8[0].f00);
            if (D_00B2ACC8[local_Cb].f00 == -1) {
                D_00B2A790[local_Cb] = 0;
            } else {
                local_4i++;
            }
        }
    }
    if (!local_4i && D_00BF756C <= 1) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x004D48E1 ff7 func_004D48E1 */
void func_004D48E1(int arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_004D4932) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
}

/* @draft 0x004D4932 ff7 func_004D4932 */
void func_004D4932(void)
{
    int local_8a;
    S_004D4932_m4 *local_4i;

    local_4i = (S_004D4932_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            D_00BF7578 = 0;
            D_00BF7579 = 0;
            D_00BF757A = 0;
            func_005BFBD5(0x800, 5);
        }
        if (local_4i->f02 == 5) {
            local_8a = func_005BEBC0((int)func_004D4ACD) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 10) {
            local_8a = func_005BEBC0((int)func_004D4CD4) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 15) {
            local_8a = func_005BEBC0((int)func_004D4FE0) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 25) {
            local_8a = func_005BEBC0((int)func_004D5422) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 35) {
            func_005C00C8(local_4i->f00);
        }
        if (local_4i->f02 == 75) {
            func_005BFBD5(0, 5);
        }
        if (local_4i->f02 == 75) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004D4ACD ff7 func_004D4ACD */
void func_004D4ACD(void)
{
    int local_8a;
    S_004D4ACD_m4 *local_4i;

    local_4i = (S_004D4ACD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 5)) {
            local_8a = func_005BEBC0((int)func_004D4B5E) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004D4B5E ff7 func_004D4B5E */
void func_004D4B5E(void)
{
    int local_Cb;
    S_004D4B5E_m8 *local_8;
    int local_4i;

    local_8 = (S_004D4B5E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B2A788 & 1)) {
        D_00B2A788 |= 1;
        D_00B2AAB4 = func_00660AC0(0);
    }
    D_00824F40 = func_00688905(0, D_00B2C2AC);
    local_4i = local_8->f02;
    if (local_4i < 15) {
        local_Cb = (local_4i << 12) / 15;
        D_00B2C2BE = (local_Cb * 0x780 >> 12) + 128;
        D_00B2C2BA = D_00B2C2BE;
        D_00B2C2B0 = D_00B2C2BA;
        D_00824F4A = local_Cb;
    } else {
        local_8->f00 = 0xffff;
        return;
    }
    D_00B2C2C2 = local_8->f04;
    D_00B2C2C6 = 0;
    D_00B2C2CA = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00B2C2B0, (S_00660E0B_8 *)D_00B2AAB4);
    func_00663133((S_00663133_8 *)D_00B2AAB4);
    func_006631C7((S_00660E0B_8 *)D_00B2AAB4);
    func_00662E1F(0, 0, 0);
    D_00B2AABC = func_005D1B14((S_005D1B14_8 *)&D_00824F40, D_00BD27D8 + 112, 12, D_00B2AABC);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x004D4CD4 ff7 func_004D4CD4 */
void func_004D4CD4(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    S_004D4FE0_m14 *local_14e;
    int local_10c;
    S_004D4CD4_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_004D4CD4_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_10c = 0; local_10c < 3; local_10c++) {
        local_14e = func_004D4E45((int)func_004D4EB1);
        if (0) {
            local_18g = 1000;
        } else {
            local_18g = rand() % 1000;
        }
        local_8g = local_18g;
        local_4i = rand() & 0xfff;
        local_14e->f04 = local_Ch->f04 + (local_8g * func_00661FF8(local_4i) >> 12);
        local_14e->f06 = 0;
        local_14e->f08 = local_Ch->f08 + (local_8g * func_00661FBD(local_4i) >> 12);
        if (0) {
            local_1Cl = 400;
        } else {
            local_1Cl = rand() % 200 + 200;
        }
        local_14e->f0E = -local_1Cl;
        if (0) {
            local_20k = 0x800;
        } else {
            local_20k = rand() % 0x400 + 0x400;
        }
        local_14e->f14 = local_20k;
    }
    local_Ch->f02++;
    if (local_Ch->f02 >= 20) {
        local_Ch->f00 = 0xffff;
    }
}

/* @draft 0x004D4E45 ff7 func_004D4E45 */
S_004D4FE0_m14 *func_004D4E45(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00B2A790[local_4i]) {
            D_00B2A790[local_4i] = arg0;
            D_00B2ACC8[local_4i].f00 = 0;
            D_00B2ACC8[local_4i].f02 = 0;
            return (S_004D4FE0_m14 *)(local_4i * 28 + (int)&D_00B2ACC8[0].f00);
        }
    }
    return 0;
}

/* @draft 0x004D4EB1 ff7 func_004D4EB1 */
void func_004D4EB1(S_004D4EB1_8 *arg0)
{
    int local_8a;
    int local_4i;

    D_00824F60 = func_00688945(2, D_00B2C2AC);
    local_4i = arg0->f02;
    if (local_4i < 10) {
        D_00824F5A = 128;
        D_00824F59 = D_00824F5A;
        D_00824F58 = D_00824F59;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            local_8a = (local_4i << 12) / 5;
            D_00824F5A = (local_8a * -128 >> 12) + 128;
            D_00824F59 = D_00824F5A;
            D_00824F58 = D_00824F59;
        } else {
            arg0->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)arg0 + 4), arg0->f14, 0);
    D_00B2AABC = func_005D2532((S_005D2532_8 *)D_00824F50, D_00BD27D8 + 112, 12, D_00B2AABC);
    if (!D_00DB2454) {
        arg0->f02++;
        arg0->f06 += arg0->f0E;
        arg0->f0E = arg0->f0E * 0xf80 >> 12;
    }
}

/* @draft 0x004D4FE0 ff7 func_004D4FE0 */
void func_004D4FE0(void)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    S_004D4FE0_m14 *local_14b;
    int local_10;
    S_004D4FE0_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = (S_004D4FE0_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_10 = 0; local_10 < 3; local_10++) {
        local_14b = func_004D4E45((int)func_004D51B3);
        if (0) {
            local_18e = 0xbb8;
        } else {
            local_18e = rand() % 0x9c4 + 500;
        }
        local_8h = local_18e;
        local_4i = rand() & 0xfff;
        local_14b->f04 = local_Ci->f04 + (local_8h * func_00661FF8(local_4i) >> 12);
        local_14b->f06 = 0xf448;
        local_14b->f08 = local_Ci->f08 + (local_8h * func_00661FBD(local_4i) >> 12);
        local_14b->f0C = rand() & 0xfff;
        local_14b->f0E = rand() & 0xfff;
        local_14b->f10 = rand() & 0xfff;
        if (0) {
            local_1Cj = 0x800;
        } else {
            local_1Cj = rand() % 0x400 + 0x400;
        }
        local_14b->f14 = local_1Cj;
        if (0) {
            local_20i = 200;
        } else {
            local_20i = rand() % 190 + 10;
        }
        local_14b->f16 = local_20i;
        if (0) {
            local_24k = 85;
        } else {
            local_24k = rand() % 50 + 35;
        }
        local_14b->f18 = local_24k;
    }
    local_Ci->f02++;
    if (local_Ci->f02 >= 20) {
        local_Ci->f00 = 0xffff;
    }
}

/* @draft 0x004D51B3 ff7 func_004D51B3 */
void func_004D51B3(S_004D51B3_8 *arg0)
{
    int local_8a;
    int local_4i;

    if (!(D_00B2C2A8 & 1)) {
        D_00B2C2A8 |= 1;
        D_00B2AAB0 = (P_00BADF18 *)func_00660AC0(0);
    }
    D_00824F78 = func_00688945(2, D_00B2C2AC);
    local_4i = arg0->f02;
    if (local_4i < 5) {
        local_8a = (local_4i << 12) / 5;
        D_00824F72 = local_8a * 128 >> 12;
        D_00824F71 = D_00824F72;
        D_00824F70 = D_00824F71;
    } else {
        local_4i -= 5;
        if (local_4i < 25) {
            D_00824F72 = 128;
            D_00824F71 = D_00824F72;
            D_00824F70 = D_00824F71;
        } else {
            local_4i -= 25;
            if (local_4i < 5) {
                local_8a = (local_4i << 12) / 5;
                D_00824F72 = (local_8a * -128 >> 12) + 128;
                D_00824F71 = D_00824F72;
                D_00824F70 = D_00824F71;
            } else {
                arg0->f00 = 0xffff;
                return;
            }
        }
    }
    func_00662598((P_009E5084 *)((int)arg0 + 12), (S_005D2B8F_C *)((int)D_00B2AAB0 + 8));
    D_00B2AAB0->f00 = arg0->f16;
    D_00B2AAB0->f04 = 0;
    D_00B2AAB0->f02 = 0;
    func_006617FF((S_005D2B8F_C *)((int)D_00B2AAB0 + 8), (P_009E5084 *)D_00B2AAB0, D_00B2AAB0);
    D_00B2AAB0->f00 += arg0->f04;
    D_00B2AAB0->f02 += arg0->f06;
    D_00B2AAB0->f04 += arg0->f08;
    func_005D2AB4((P_009E5084 *)D_00B2AAB0, arg0->f14, 0);
    D_00B2AABC = func_005D2532((S_005D2532_8 *)D_00824F68, D_00BD27D8 + 112, 12, D_00B2AABC);
    if (!D_00DB2454) {
        arg0->f02++;
        arg0->f06 += arg0->f18;
        arg0->f0C += 18;
        arg0->f0E += 69;
        arg0->f10 += 120;
    }
}

/* @draft 0x004D5422 ff7 func_004D5422 */
void func_004D5422(void)
{
    int local_Cb;
    S_004D5422_m8 *local_8;
    int local_4i;

    local_8 = (S_004D5422_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B2AAC4 & 1)) {
        D_00B2AAC4 |= 1;
        D_00B2AAB8 = func_00660AC0(0);
    }
    D_00824F80 = func_00688905(1, D_00B2C2AC);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        local_Cb = (local_4i << 12) / 10;
        D_00824FA0 = 0x1000;
        D_00824F90 = D_00824FA0;
        D_00824F8A = 0x1000 - local_Cb;
    } else {
        local_4i -= 10;
        if (local_4i < 40) {
            local_Cb = (local_4i << 12) / 40;
            D_00824FA0 = (local_Cb * -0x1000 >> 12) + 0x1000;
            D_00824F90 = D_00824FA0;
            if (local_4i < 20) {
                D_00824F8A = 0;
            } else {
                local_Cb = (local_4i - 20 << 12) / 20;
                D_00824F8A = local_Cb;
            }
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    D_00824FA2 = local_8->f04;
    D_00824FA6 = 0;
    D_00824FAA = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00824F90, (S_00660E0B_8 *)D_00B2AAB8);
    func_00663133((S_00663133_8 *)D_00B2AAB8);
    func_006631C7((S_00660E0B_8 *)D_00B2AAB8);
    func_00662E1F(0, 0, 0);
    D_00B2AABC = func_005D1B14((S_005D1B14_8 *)&D_00824F80, D_00BD27D8 + 112, 12, D_00B2AABC);
    if (!D_00DB2454) {
        local_8->f02++;
    } else {
        D_00B2AAC0++;
    }
}

/* @draft 0x004D560A ff7 func_004D560A */
void func_004D560A(void)
{
    int unused_Cp[3];
}
