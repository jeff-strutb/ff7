#include "game.h"

/* @draft 0x0046FE70 ff7 func_0046FE70 */
void func_0046FE70(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A45C48) {
        local_E4o = 9;
        local_4i = (S_00428FFC_mC *)D_007E3F08;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/S_BEAM", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A45C48, local_18e);
    }
}

/* @draft 0x0046FF00 ff7 func_0046FF00 */
int func_0046FF00(int arg0, int arg1)
{
    func_0046FE70();
    func_0046FF1C(arg0, arg1);
    return 0;
}

/* @draft 0x0046FF1C ff7 func_0046FF1C */
void func_0046FF1C(int arg0, int arg1)
{
    int local_8a;
    int unused_4m;

    D_00A45C30 = arg0;
    local_8a = func_005BFDEF(D_00A45C30);
    D_00A45C34 = (local_8a - 1) * 5 + 23;
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00A45C40);
    func_005BEBC0((int)func_0046FFA1);
    *(int *)&D_00A45C3C = D_00BD2828[arg1].f160 + 0x400 < 0x800 ? -256 : 256;
}

/* @draft 0x0046FFA1 ff7 func_0046FFA1 */
void func_0046FFA1(void)
{
    s16 *local_Cb;
    S_0046FFA1_m8 *local_8;
    int unused_4m;

    local_8 = (S_0046FFA1_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8->f02 == 18) {
            local_Cb = (s16 *)(func_005BEBC0((int)func_00470067) * 32 + (int)&D_00BECDC8[0].f00);
            *local_Cb = 0;
            func_005BFF63(32, 64, 582);
        }
        if (local_8->f02 == 90) {
            func_005BFCAE(0x3f0, 0, 5, (int)func_00471311);
            local_Cb = (s16 *)(func_005BEBC0((int)func_00470E5F) * 32 + (int)&D_00BECDC8[0].f00);
            local_8->f00 = 0xffff;
        }
        local_8->f02++;
    }
}

/* @draft 0x00470067 ff7 func_00470067 */
void func_00470067(void)
{
    s16 *local_8a;
    S_00470067_m4 *local_4i;

    local_4i = (S_00470067_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E4030 = D_0099C3FC;
    D_007E4032 = D_0099C400;
    D_007E4034 = D_0099C40C;
    D_007E4036 = D_0099C418;
    func_006669F7(0.0f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)D_007E4028);
    if (D_00DB2454) {
    } else {
        if (D_00A45C30 >= 1 << local_4i->f00 && !(local_4i->f02 % 5)) {
            while (!(D_00A45C30 & 1 << local_4i->f00)) {
                local_4i->f00++;
            }
            local_8a = (s16 *)(func_005BEBC0((int)func_004701CA) * 32 + (int)&D_00BECDC8[0].f00);
            *local_8a = local_4i->f02;
            func_005D2D70(local_4i->f00, D_00BD2828[local_4i->f00].f2B, (P_00BADF18 *)((int)local_8a + 4));
            local_4i->f00++;
        }
        if (local_4i->f02 >= 65) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004701CA ff7 func_004701CA */
void func_004701CA(void)
{
    S_004701CA_m10 *local_10i;
    P_00A21A58 *local_Cd;
    P_009E5084 *local_8e;
    S_004701CA_m4 *local_4i;

    local_4i = (S_004701CA_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_Cd = func_00660AC0(0);
        local_8e = (P_009E5084 *)((int)local_Cd + 30);
        if (!local_4i->f02) {
            local_10i = (S_004701CA_m10 *)(func_005BEBC0((int)func_004703A8) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f00 = local_4i->f00 + local_4i->f02;
            func_00663251((int)D_00BEE1E0, (S_00663133_8 *)local_Cd);
            local_8e->f00 = D_007E4020 - D_00BEE1F2;
            local_8e->f02 = D_007E4022 - D_00BEE1F6;
            local_8e->f04 = D_007E4024 - D_00BEE1FA;
            func_006617FF((S_005D2B8F_C *)local_Cd, local_8e, (P_00BADF18 *)((int)local_10i + 4));
            *(Block8 *)((char *)local_10i + 12) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 5) {
            local_10i = (S_004701CA_m10 *)(func_005BEBC0((int)func_0047073C) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f00 = local_4i->f00 + local_4i->f02;
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 5) {
            local_10i = (S_004701CA_m10 *)(func_005BEBC0((int)func_00470AFE) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f00 = local_4i->f00 + local_4i->f02;
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_4i + 4);
            local_10i->f0C = rand() % 40 + 80;
            local_10i->f0E = rand() % 30 + 60;
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004703A8 ff7 func_004703A8 */
void func_004703A8(void)
{
    int local_24k;
    P_009E5084 *local_20i;
    int *local_1Cj;
    S_004703A8_m18 *local_18e;
    int local_14b;
    int local_10;
    S_004703A8_mC *local_Ci;
    S_004A9F41_10 *local_8h;
    P_00A21A58 *local_4i;

    local_18e = (S_004703A8_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20i = (P_009E5084 *)func_00660AC0(0);
    local_4i = (P_00A21A58 *)((int)local_20i + 8);
    local_1Cj = (int *)((int)local_4i + 4);
    local_8h = (S_004A9F41_10 *)((int)local_1Cj + 4);
    local_14b = local_18e->f02;
    if (local_14b < 5) {
        local_10 = (local_14b << 12) / 5;
        local_20i->f00 = local_18e->f0C * local_10 + local_18e->f04 * (0x1000 - local_10) >> 12;
        local_18e->f04 = local_20i->f00;
        local_20i->f02 = local_18e->f0E * local_10 + local_18e->f06 * (0x1000 - local_10) >> 12;
        local_18e->f06 = local_20i->f02;
        local_20i->f04 = local_18e->f10 * local_10 + local_18e->f08 * (0x1000 - local_10) >> 12;
        local_18e->f08 = local_20i->f04;
        local_24k = D_0099C40C;
    } else {
        local_14b -= 5;
        if (local_14b < 5) {
            local_20i->f00 = local_18e->f0C;
            local_20i->f02 = local_18e->f0E;
            local_20i->f04 = local_18e->f10;
            local_24k = D_0099C40C + (16 - D_0099C40C) * local_14b / 5;
        } else if (local_18e->f00 + local_18e->f02 < 65) {
            local_20i->f00 = local_18e->f0C;
            local_20i->f02 = local_18e->f0E;
            local_20i->f04 = local_18e->f10;
            local_24k = 16;
        } else {
            local_18e->f00 = 0xffff;
            return;
        }
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00662D3E(local_20i, local_8h, local_4i, local_1Cj);
    if (!(*local_1Cj & 0x60000)) {
        local_Ci = (S_004703A8_mC *)func_00666D07();
        local_Ci->f00 = 0x3000000;
        local_Ci->f04 = 0x40ffffff;
        local_Ci->f0C = local_8h->f00;
        local_Ci->f08 = local_Ci->f0C;
        local_Ci->f0A = local_8h->f02 - local_24k < *(int *)&D_0099C400 ? *(int *)&D_0099C400 : local_8h->f02 - local_24k;
        local_Ci->f0E = local_8h->f02 + local_24k > D_0099E848 ? D_0099E848 : local_8h->f02 + local_24k;
        func_006669F7(0.0f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)local_Ci);
        local_Ci->f00 = 0x3000000;
        local_Ci->f04 = 0x40ffffff;
        local_Ci->f0E = local_8h->f02;
        local_Ci->f0A = local_Ci->f0E;
        local_Ci->f08 = local_8h->f00 - local_24k < *(int *)&D_0099C3FC ? *(int *)&D_0099C3FC : local_8h->f00 - local_24k;
        local_Ci->f0C = local_8h->f00 + local_24k > D_0099D7B8 ? D_0099D7B8 : local_8h->f00 + local_24k;
        func_006669F7(0.0f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)local_Ci);
    }
    if (!D_00DB2454) {
        local_18e->f02++;
    }
}

/* @draft 0x0047073C ff7 func_0047073C */
void func_0047073C(void)
{
    int *local_24k;
    int *local_20i;
    int local_1Cj;
    int local_18e;
    int *local_14b;
    S_0047073C_m10 *local_10;
    int local_Ci;
    S_004A9F41_10 *local_8h;
    P_00A21A58 *local_4i;

    local_10 = (S_0047073C_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3FC0 = func_00688905(0, D_00A45C48);
    local_4i = func_00660AC0(0);
    local_14b = (int *)((int)local_4i + 4);
    local_8h = (S_004A9F41_10 *)((int)local_14b + 4);
    local_20i = (int *)((int)local_8h + 4);
    local_24k = (int *)((int)local_20i + 4);
    local_Ci = local_10->f02;
    if (local_Ci < 5) {
        local_18e = local_Ci * -80 / 5 + 80;
        local_1Cj = local_Ci * -60 / 5 + 60;
    } else {
        local_Ci -= 5;
        if (local_Ci < 2) {
            local_18e = 0;
            local_1Cj = 0;
        } else {
            local_Ci -= 2;
            if (local_Ci < 6) {
                if ((local_Ci & 1) == 1) {
                    if (!D_00DB2454) {
                        local_10->f02++;
                    }
                    return;
                }
                local_18e = 0;
                local_1Cj = 0;
            } else if (local_10->f00 + local_10->f02 < 65) {
                local_18e = 0;
                local_1Cj = 0;
            } else {
                local_10->f00 = 0xffff;
                return;
            }
        }
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00662D3E((P_009E5084 *)((int)local_10 + 4), local_8h, local_4i, local_14b);
    if (!(*local_14b & 0x60000)) {
        func_006615B1(local_20i, local_24k);
        if (!D_0099E20C) {
            *local_20i = 160;
            *local_24k = 120;
        } else {
            *local_20i = 320;
            *local_24k = 240;
        }
        local_8h->f00 -= *local_20i;
        local_8h->f02 -= *local_24k;
        local_8h->f00 = local_8h->f00 / D_0099E858;
        local_8h->f02 = local_8h->f02 / D_0099E858;
        D_007E3FE2 = (local_8h->f00 + local_18e) * 8;
        D_007E3FE6 = (local_8h->f02 - local_1Cj) * 8;
        D_007E3FEA = func_006615D2() * 8;
        D_007E3FC4 = 160;
        func_00663133((S_00663133_8 *)D_007E3FD0);
        func_006631C7((S_00660E0B_8 *)D_007E3FD0);
        D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E3FC0, D_00BD27D8 + 0x4084, 0, D_00A45C2C);
        D_007E3FE2 = (local_8h->f00 - local_18e) * 8;
        D_007E3FC4 |= 1;
        func_006631C7((S_00660E0B_8 *)D_007E3FD0);
        D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E3FC0, D_00BD27D8 + 0x4084, 0, D_00A45C2C);
        D_007E3FE6 = (local_8h->f02 + local_1Cj) * 8;
        D_007E3FC4 |= 2;
        func_00663133((S_00663133_8 *)D_007E3FD0);
        func_006631C7((S_00660E0B_8 *)D_007E3FD0);
        D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E3FC0, D_00BD27D8 + 0x4084, 0, D_00A45C2C);
        D_007E3FE2 = (local_8h->f00 + local_18e) * 8;
        D_007E3FC4 &= ~0x1;
        func_00663133((S_00663133_8 *)D_007E3FD0);
        func_006631C7((S_00660E0B_8 *)D_007E3FD0);
        D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E3FC0, D_00BD27D8 + 0x4084, 0, D_00A45C2C);
    }
    if (!D_00DB2454) {
        local_10->f02++;
    }
}

/* @draft 0x00470AFE ff7 func_00470AFE */
void func_00470AFE(void)
{
    int *local_24k;
    int *local_20i;
    int local_1Cj;
    int local_18e;
    int *local_14b;
    S_00470AFE_m10 *local_10;
    int local_Ci;
    S_004A9F41_10 *local_8h;
    P_00A21A58 *local_4i;

    local_10 = (S_00470AFE_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3FF0 = func_00688985(4, D_00A45C48);
    D_007E3FF4 = func_00688945(4, D_00A45C48);
    local_8h = (S_004A9F41_10 *)func_00660AC0(0);
    local_4i = (P_00A21A58 *)((int)local_8h + 4);
    local_14b = (int *)((int)local_4i + 4);
    local_20i = (int *)((int)local_14b + 4);
    local_24k = (int *)((int)local_20i + 4);
    local_Ci = local_10->f02;
    if (local_Ci < 5) {
        local_18e = local_10->f0C + (0 - local_10->f0C) * local_Ci / 5;
        local_1Cj = local_10->f0E + (0 - local_10->f0E) * local_Ci / 5;
        local_18e -= func_00661FF8(local_Ci * 0x800 / 5) * 50 >> 12;
        D_007E4010 = local_Ci * -0x800 / 5 + 0x1000;
        D_007E4008 = D_007E4010;
        D_007E4000 = D_007E4008;
    } else if (local_10->f00 + local_10->f02 < 65) {
        local_18e = 0;
        local_1Cj = 0;
        D_007E4010 = 0x800;
        D_007E4008 = D_007E4010;
        D_007E4000 = D_007E4008;
    } else {
        local_10->f00 = 0xffff;
        return;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00662D3E((P_009E5084 *)((int)local_10 + 4), local_8h, local_4i, local_14b);
    if (!(*local_14b & 0x60000)) {
        func_006615B1(local_20i, local_24k);
        switch (D_0099E20C) {
        case 0:
            *local_20i = 160;
            *local_24k = 120;
            break;
        default:
            *local_20i = 320;
            *local_24k = 240;
        }
        local_8h->f00 -= *local_20i;
        local_8h->f02 -= *local_24k;
        local_8h->f00 = local_8h->f00 / D_0099E858;
        local_8h->f02 = local_8h->f02 / D_0099E858;
        D_007E4012 = (local_8h->f00 + local_18e) * 8;
        D_007E4016 = (local_8h->f02 + local_1Cj) * 8;
        D_007E401A = func_006615D2() * 8;
        func_00663133((S_00663133_8 *)&D_007E4000);
        func_006631C7((S_00660E0B_8 *)&D_007E4000);
        D_007E3FFC = 0;
        D_00A45C2C = func_005D1F6B((S_005D1F6B_8 *)&D_007E3FF0, D_00BD27D8 + 0x4084, 0, D_00A45C2C);
        D_007E4012 = (local_8h->f00 - local_18e) * 8;
        D_007E4016 = (local_8h->f02 - local_1Cj) * 8;
        func_006631C7((S_00660E0B_8 *)&D_007E4000);
        D_007E3FFC = 1;
        D_00A45C2C = func_005D1F6B((S_005D1F6B_8 *)&D_007E3FF0, D_00BD27D8 + 0x4084, 0, D_00A45C2C);
    }
    if (!D_00DB2454) {
        local_10->f02++;
    }
}

/* @draft 0x00470E5F ff7 func_00470E5F */
void func_00470E5F(void)
{
    S_00470E5F_mC *local_Cb;
    S_00470E5F_m8 *local_8;
    S_00470E5F_m4 *local_4i;

    local_8 = (S_00470E5F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_8->f02 % 3)) {
            local_Cb = (S_00470E5F_mC *)(func_005BEBC0((int)func_00471111) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = D_00A45C40 + rand() % 0x1770 + (-0xbb8);
            local_Cb->f06 = 0;
            local_Cb->f08 = D_00A45C44 + rand() % 0x1770 + (-0xbb8);
            local_Cb->f0C = D_00A45C3C;
            local_Cb->f0E = 0;
            local_Cb->f10 = 0;
            local_Cb->f18 = 0xfed4;
            local_4i = (S_00470E5F_m4 *)(func_005BEBC0((int)func_00470F93) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_Cb + 4);
            local_4i->f16 = 0x800;
        }
        local_8->f02++;
        if (local_8->f02 >= 33) {
            local_8->f00 = 0xffff;
        }
    }
}

/* @draft 0x00470F93 ff7 func_00470F93 */
void func_00470F93(void)
{
    int local_Cb;
    S_00470F93_m8 *local_8;
    int unused_4m;

    local_8 = (S_00470F93_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A45C38 & 1)) {
        D_00A45C38 |= 1;
        D_00A45C28 = func_00660AC0(0);
    }
    D_007E4088 = func_00688905(8, D_00A45C48);
    local_Cb = (local_8->f02 << 12) / 10;
    D_007E4092 = (local_Cb * -128 >> 12) + 128;
    local_Cb = (local_Cb * 0xe00 >> 12) + 512;
    D_00A45C88 = local_8->f16 * local_Cb >> 12;
    D_00A45C80 = D_00A45C88;
    D_00A45C78 = D_00A45C80;
    D_00A45C8A = local_8->f04;
    D_00A45C8E = 0;
    D_00A45C92 = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00A45C78, (S_00660E0B_8 *)D_00A45C28);
    func_00663133((S_00663133_8 *)D_00A45C28);
    func_006631C7((S_00660E0B_8 *)D_00A45C28);
    D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E4088, D_00BD27D8 + 0x406c, 0, D_00A45C2C);
    if (!D_00DB2454) {
        local_8->f02++;
        if (local_8->f02 >= 10) {
            local_8->f00 = 0xffff;
        }
    }
}

/* @draft 0x00471111 ff7 func_00471111 */
void func_00471111(void)
{
    S_00663133_8 *local_10i;
    S_00471111_mC *local_Cd;
    P_00A21A58 *local_8e;
    int local_4i;

    local_Cd = (S_00471111_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E4098 = func_00688905(1, D_00A45C48);
    local_10i = (S_00663133_8 *)func_00660AC0(0);
    local_8e = (P_00A21A58 *)((int)local_10i + 30);
    local_4i = local_Cd->f02;
    if (local_4i < 5) {
        local_8e->f08 = 512;
        local_8e->f00 = 512;
        local_8e->f04 = 0x800;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            local_8e->f08 = local_4i * -512 / 5 + 512;
            local_8e->f00 = local_8e->f08;
            local_8e->f04 = 0x800;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_Cd + 12), (S_005D2B8F_C *)local_10i);
    local_10i->f12 = local_Cd->f04;
    local_10i->f16 = local_Cd->f06;
    local_10i->f1A = local_Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_005D2C8B((S_005D2C8B_8 *)local_10i);
    func_00662E50((S_005D2B8F_C *)local_10i, (P_00A97BB4 *)local_8e);
    func_00663370((P_00A21A58 *)((int)local_10i + 18), local_8e);
    local_10i->f12 -= local_8e->f00 * local_Cd->f18 >> 12;
    local_10i->f16 -= local_8e->f04 * local_Cd->f18 >> 12;
    local_10i->f1A -= local_8e->f08 * local_Cd->f18 >> 12;
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E4098, D_00BD27D8 + 112, 12, D_00A45C2C);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x00471311 ff7 func_00471311 */
void func_00471311(int arg0)
{
    S_00471311_m4 *local_4i;

    local_4i = (S_00471311_m4 *)(func_005BEBC0((int)func_004713FB) * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00A45C30 & 1 << arg0) {
        func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
        local_4i->f06 = 0;
        local_4i->f18 = D_00BD2828[arg0].f12;
        local_4i->f14 = arg0;
    } else {
        local_4i->f04 = D_00A45C40 + rand() % 0x1770 + (-0xbb8);
        local_4i->f06 = 0;
        local_4i->f08 = D_00A45C44 + rand() % 0x1770 + (-0xbb8);
        local_4i->f18 = 1000;
        local_4i->f14 = 0xffff;
    }
}

/* @draft 0x004713FB ff7 func_004713FB */
void func_004713FB(void)
{
    S_004713FB_m18 *local_18;
    S_005D2B8F_C *local_14g;
    int local_10e;
    P_009E5084 *local_Cg;
    int local_8g;
    S_004713FB_m4 *local_4i;

    local_4i = (S_004713FB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_Cg = (P_009E5084 *)func_00660AC0(0);
        local_14g = (S_005D2B8F_C *)((int)local_Cg + 8);
        local_10e = (int)local_14g + 30;
        if (!local_4i->f02) {
            local_18 = (S_004713FB_m18 *)(func_005BEBC0((int)func_00471692) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18 + 4) = *(Block8 *)((char *)local_4i + 4);
            local_18->f06 = 0;
            local_18->f0C = D_00A45C3C;
            local_18->f0E = 0;
            local_18->f10 = 0;
            local_18->f18 = 0xfc18;
        }
        if (local_4i->f02 == 1) {
            local_18 = (S_004713FB_m18 *)(func_005BEBC0((int)func_00471892) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18 + 4) = *(Block8 *)((char *)local_4i + 4);
            local_18->f0C = 0;
            local_18->f0E = 0;
            local_18->f10 = 0;
            local_18 = (S_004713FB_m18 *)(func_005BEBC0((int)func_00471B00) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18 + 4) = *(Block8 *)((char *)local_4i + 4);
            for (local_8g = 0; local_8g < 15; local_8g++) {
                local_18 = (S_004713FB_m18 *)(func_005BEBC0((int)func_00471D09) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18 + 4) = *(Block8 *)((char *)local_4i + 4);
                local_Cg->f00 = 0;
                local_Cg->f02 = rand() & 0xfff;
                local_Cg->f04 = -((rand() & 0x1ff) + 512);
                func_00662598(local_Cg, local_14g);
                local_Cg->f00 = rand() % 300 + 500;
                local_Cg->f02 = 0;
                local_Cg->f04 = 0;
                func_006617FF(local_14g, local_Cg, (P_00BADF18 *)((int)local_18 + 12));
                local_18->f16 = rand() & 0x3f;
                local_18->f18 = rand() & 0x3f;
            }
            local_18 = (S_004713FB_m18 *)(func_005BEBC0((int)func_00470F93) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18 + 4) = *(Block8 *)((char *)local_4i + 4);
            local_18->f16 = 0x2000;
            if (local_4i->f14 != -1) {
                func_005C00C8(local_4i->f14);
            }
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x00471692 ff7 func_00471692 */
void func_00471692(void)
{
    S_00663133_8 *local_10i;
    S_00471692_mC *local_Cd;
    P_00A21A58 *local_8e;
    int local_4i;

    local_Cd = (S_00471692_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E4048 = func_00688905(1, D_00A45C48);
    local_10i = (S_00663133_8 *)func_00660AC0(0);
    local_8e = (P_00A21A58 *)((int)local_10i + 30);
    local_4i = local_Cd->f02;
    if (local_4i < 10) {
        local_8e->f08 = 0x800;
        local_8e->f00 = 0x800;
        local_8e->f04 = 0x800;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            local_8e->f08 = local_4i * -0x800 / 5 + 0x800;
            local_8e->f00 = local_8e->f08;
            local_8e->f04 = 0x800;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_Cd + 12), (S_005D2B8F_C *)local_10i);
    local_10i->f12 = local_Cd->f04;
    local_10i->f16 = local_Cd->f06;
    local_10i->f1A = local_Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_005D2C8B((S_005D2C8B_8 *)local_10i);
    func_00662E50((S_005D2B8F_C *)local_10i, (P_00A97BB4 *)local_8e);
    func_00663370((P_00A21A58 *)((int)local_10i + 18), local_8e);
    local_10i->f12 -= local_8e->f00 * local_Cd->f18 >> 12;
    local_10i->f16 -= local_8e->f04 * local_Cd->f18 >> 12;
    local_10i->f1A -= local_8e->f08 * local_Cd->f18 >> 12;
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E4048, D_00BD27D8 + 112, 12, D_00A45C2C);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x00471892 ff7 func_00471892 */
void func_00471892(void)
{
    S_00663133_8 *local_14i;
    S_005D2B8F_C *local_10d;
    S_00471892_mC *local_Cf;
    P_00A97BB4 *local_8f;
    int local_4i;

    local_Cf = (S_00471892_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10d = (S_005D2B8F_C *)func_00660AC0(0);
    local_8f = (P_00A97BB4 *)((int)local_10d + 30);
    local_14i = (S_00663133_8 *)((int)local_8f + 16);
    local_4i = local_Cf->f02;
    if (local_4i < 5) {
        D_007E4062 = 0;
    } else {
        local_4i -= 5;
        if (local_4i < 15) {
            D_007E4062 = (local_4i << 12) / 15;
        } else {
            local_Cf->f00 = 0xffff;
            return;
        }
    }
    local_8f->f08 = (local_Cf->f02 << 12) / 20;
    local_8f->f04 = local_8f->f08;
    local_8f->f00 = local_8f->f04;
    func_00662598((P_009E5084 *)((int)local_Cf + 12), local_10d);
    local_10d->f12 = local_Cf->f04;
    local_10d->f16 = local_Cf->f06;
    local_10d->f1A = local_Cf->f08;
    func_00662E50(local_10d, local_8f);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10d, (S_00660E0B_8 *)local_14i);
    func_00663133(local_14i);
    func_006631C7((S_00660E0B_8 *)local_14i);
    func_00662E1F(0, 0, 0);
    D_007E4058 = func_00688905(7, D_00A45C48);
    D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E4058, D_00BD27D8 + 112, 12, D_00A45C2C);
    D_007E4058 = func_00688905(6, D_00A45C48);
    D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E4058, D_00BD27D8 + 112, 12, D_00A45C2C);
    func_00662598((P_009E5084 *)D_00A45C50, local_10d);
    local_8f->f08 = local_8f->f00 * 2;
    local_8f->f04 = local_8f->f08;
    local_8f->f00 = local_8f->f04;
    func_00662E50(local_10d, local_8f);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10d, (S_00660E0B_8 *)local_14i);
    func_00663133(local_14i);
    D_007E4058 = func_00688905(2, D_00A45C48);
    D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E4058, D_00BD27D8 + 112, 12, D_00A45C2C);
    if (!D_00DB2454) {
        local_Cf->f02++;
    }
}

/* @draft 0x00471B00 ff7 func_00471B00 */
void func_00471B00(void)
{
    S_00471B00_mC *local_Cb;
    S_00471B00_m8 *local_8;
    int unused_4m;

    local_8 = (S_00471B00_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_Cb = (S_00471B00_mC *)(func_005BEBC0((int)func_00471BD1) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_8 + 4);
        local_Cb->f16 = local_8->f02 * 0xc00 / 13 + 0x400;
        if (local_8->f02 > 10) {
            local_Cb->f02 = local_8->f02 - 10;
        }
        local_8->f06 -= 100;
        local_8->f02++;
        if (local_8->f02 >= 13) {
            local_8->f00 = 0xffff;
        }
    }
}

/* @draft 0x00471BD1 ff7 func_00471BD1 */
void func_00471BD1(void)
{
    P_00A21A58 *local_8a;
    S_00471BD1_m4 *local_4i;

    local_4i = (S_00471BD1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E4068 = func_00688905(3, D_00A45C48);
    local_8a = func_00660AC0(0);
    D_007E4072 = (local_4i->f02 << 12) / 3;
    D_00A45C68 = local_4i->f16;
    D_00A45C60 = D_00A45C68;
    D_00A45C58 = D_00A45C60;
    D_00A45C6A = local_4i->f04;
    D_00A45C6E = local_4i->f06;
    D_00A45C72 = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00A45C58, (S_00660E0B_8 *)local_8a);
    func_00663133((S_00663133_8 *)local_8a);
    func_006631C7((S_00660E0B_8 *)local_8a);
    func_00662E1F(0, 0, 0);
    D_00A45C2C = func_005D1B14((S_005D1B14_8 *)&D_007E4068, D_00BD27D8 + 112, 12, D_00A45C2C);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 3) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00471D09 ff7 func_00471D09 */
void func_00471D09(void)
{
    S_00663133_8 *local_10i;
    P_009E5084 *local_Cd;
    S_00471D09_m8 *local_8e;
    int local_4i;

    local_8e = (S_00471D09_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E4078 = func_00688985(5, D_00A45C48);
    D_007E407C = func_00688945(5, D_00A45C48);
    local_10i = (S_00663133_8 *)func_00660AC0(0);
    local_Cd = (P_009E5084 *)((int)local_10i + 30);
    local_4i = local_8e->f02;
    if (local_4i < 10) {
        D_007E4080 = 0x2c808080;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            D_007E4082 = local_4i * -128 / 5 + 128;
            D_007E4081 = D_007E4082;
            *(u8 *)&D_007E4080 = D_007E4081;
            D_007E4083 = 46;
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    local_Cd->f00 = local_8e->f02 * local_8e->f16;
    local_Cd->f02 = local_8e->f02 * local_8e->f18;
    local_Cd->f04 = 0;
    func_00662598(local_Cd, (S_005D2B8F_C *)local_10i);
    local_10i->f12 = local_8e->f04;
    local_10i->f16 = local_8e->f06;
    local_10i->f1A = local_8e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_00A45C2C = func_005D1F6B((S_005D1F6B_8 *)&D_007E4078, D_00BD27D8 + 112, 12, D_00A45C2C);
    if (!D_00DB2454) {
        local_8e->f02++;
        local_8e->f04 += local_8e->f0C;
        local_8e->f06 += local_8e->f0E;
        local_8e->f08 += local_8e->f10;
        local_8e->f0C = local_8e->f0C * 0xf00 >> 12;
        local_8e->f0E = (local_8e->f0E * 0xf00 >> 12) + 60;
        local_8e->f10 = local_8e->f10 * 0xf00 >> 12;
    }
}
