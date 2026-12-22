#include "game.h"

/* @draft 0x0057A650 ff7 func_0057A650 */
void func_0057A650(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA06A8) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008A3CC0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/beata", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA06A8, local_18e);
    }
}

/* @draft 0x0057A6E0 ff7 func_0057A6E0 */
void func_0057A6E0(int arg0, int arg1)
{
    func_0057A650();
    func_0057A6FA(arg0, arg1);
}

/* @draft 0x0057A6FA ff7 func_0057A6FA */
void func_0057A6FA(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_0057A74E);
    D_00B9F79C = arg0;
    func_005BFF63(32, func_005C00A2(arg0), 140);
}

/* @draft 0x0057A74E ff7 func_0057A74E */
void func_0057A74E(void)
{
    S_0057A74E_m4 *local_4i;

    local_4i = (S_0057A74E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_0057A74E_m4 *)(func_005BEBC0((int)func_0057A9C5) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B9F79C, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f10 = 0xf00;
    *(Block8 *)&D_00BA06A0 = *(Block8 *)((char *)local_4i + 4);
    func_0057A7C5();
}

/* @draft 0x0057A7C5 ff7 func_0057A7C5 */
void func_0057A7C5(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = 0x1f40;
    local_8g = 0xbb8;
    local_Ch = 0x1f40;
    for (local_10c = 0; local_10c < 120; local_10c++) {
        D_00B9F7A0[local_10c].f00 = 0;
        local_18g = D_00BA06A0 + rand() % local_4i - (local_4i >> 1);
        local_20k = D_00BA06A4 + rand() % local_Ch - (local_Ch >> 1);
        local_1Cl = -(rand() % local_8g);
        if (local_18g > 0) {
            if (local_18g < 800) {
                local_18g += 800;
            }
        } else if (local_18g > -800) {
            local_18g -= 800;
        }
        if (local_20k > 0) {
            if (local_20k < 800) {
                local_20k += 800;
            }
        } else if (local_20k > -800) {
            local_20k -= 800;
        }
        D_00B9F7A0[local_10c].f04 = local_18g;
        D_00B9F7A0[local_10c].f06 = local_1Cl;
        D_00B9F7A0[local_10c].f08 = local_20k;
        for (local_14e = 0; local_14e < 4; local_14e++) {
            *(int *)((char *)D_00B9F7A0 + local_10c * 32 + local_14e * 4 + 12) = 0;
        }
        D_00B9F7A0[local_10c].f1C = (local_18g & 0xf) + 86 + (local_20k & 0xf) + (local_1Cl & 3) * 16;
    }
    for (local_10c = 0; local_10c < 16; local_10c++) {
        D_008A3CE8[local_10c].f00 += D_00BA06A0;
        D_008A3CE8[local_10c].f02 += D_00BA06A2;
        D_008A3CE8[local_10c].f04 += D_00BA06A4;
    }
}

/* @draft 0x0057A9C5 ff7 func_0057A9C5 */
void func_0057A9C5(void)
{
    S_0057A9C5_mC *local_Cb;
    S_0057A9C5_m8 *local_8;
    int local_4i;

    local_Cb = (S_0057A9C5_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cb->f02) {
            func_005BFAB7(10);
        }
        if (local_Cb->f02 == 14) {
            func_005BFBAC(36);
            local_8 = (S_0057A9C5_m8 *)(func_005BEBC0((int)func_0057AC1F) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8 + 4) = *(Block8 *)((char *)local_Cb + 4);
            local_8->f0C = 0;
            local_8->f0E = 0xfff0;
            local_8->f10 = (local_Cb->f10 << 12) / 0x898;
            local_8 = (S_0057A9C5_m8 *)(func_005BEBC0((int)func_0057ADDE) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8 + 4) = *(Block8 *)((char *)local_Cb + 4);
            local_8->f06 = 0xf63c;
            local_8->f0C = 0;
            local_8->f0E = 0xfff4;
            local_8->f10 = (local_Cb->f10 << 12) / 0x960;
            local_8 = (S_0057A9C5_m8 *)(func_005BEBC0((int)func_0057AF9D) * 32 + (int)&D_00BECDC8[0].f00);
            local_8->f12 = 0;
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
        }
        if (local_Cb->f02 >= 14 && local_Cb->f02 < 34) {
            D_00B9F798 = (local_Cb->f02 - 14) * 204;
            if (D_00B9F798 > 0x1000) {
                D_00B9F798 = 0x1000;
            }
        }
        if (local_Cb->f02 >= 64) {
            D_00B9F798 = 0x1000 - (local_Cb->f02 - 64) * 512;
            if (D_00B9F798 < 0) {
                D_00B9F798 = 0;
            }
        }
        if (local_Cb->f02 == 60) {
            for (local_4i = 0; local_4i < 10; local_4i++) {
                if (D_00B9F79C & 1 << local_4i) {
                    func_005C00C8(local_4i);
                }
            }
        }
        if (local_Cb->f02 >= 72) {
            D_00B9F798 = 0;
            local_Cb->f00 = 0xffff;
        }
        D_00BF757C = D_00B9F798;
        local_Cb->f02++;
    }
}

/* @draft 0x0057AC1F ff7 func_0057AC1F */
void func_0057AC1F(void)
{
    s16 local_44j[2];
    s16 local_40h;
    S_0057AC1F_m3C *local_3Cl;
    int local_38f;
    int local_34[4];
    int local_24e[2];
    int local_1Cf[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_3Cl = (S_0057AC1F_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44j[0] = 0;
    local_44j[1] = local_3Cl->f0C;
    local_40h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_44j, (S_00663133_8 *)(int)local_34);
    *(int *)((char *)local_24e + 2) = local_3Cl->f04;
    *(int *)((char *)local_24e + 6) = local_3Cl->f06;
    *(int *)((char *)local_1Cf + 2) = local_3Cl->f08;
    local_38f = local_3Cl->f10 / 3;
    local_8h = local_3Cl->f10;
    local_Cj = local_8h;
    local_10a = local_Cj;
    local_10a += local_38f;
    local_8h += local_38f;
    func_00662E50((S_005D2B8F_C *)(int)local_34, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34, (S_00660E0B_8 *)(int)local_34);
    func_00663133((S_00663133_8 *)(int)local_34);
    func_006631C7((S_00660E0B_8 *)(int)local_34);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(0, D_00BA06A8);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_3Cl->f02 >= 42) {
        local_14p->f0A -= (local_3Cl->f02 - 42) * 16;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_3Cl->f02 >= 50) {
        local_3Cl->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_3Cl->f0C += local_3Cl->f0E;
        local_3Cl->f02++;
    }
}

/* @draft 0x0057ADDE ff7 func_0057ADDE */
void func_0057ADDE(void)
{
    s16 local_44j[2];
    s16 local_40h;
    S_0057ADDE_m3C *local_3Cl;
    int local_38f;
    int local_34[4];
    int local_24e[2];
    int local_1Cf[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_3Cl = (S_0057ADDE_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44j[0] = 0;
    local_44j[1] = local_3Cl->f0C;
    local_40h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_44j, (S_00663133_8 *)(int)local_34);
    *(int *)((char *)local_24e + 2) = local_3Cl->f04;
    *(int *)((char *)local_24e + 6) = local_3Cl->f06;
    *(int *)((char *)local_1Cf + 2) = local_3Cl->f08;
    local_38f = local_3Cl->f10 / 3;
    local_8h = local_3Cl->f10;
    local_Cj = local_8h;
    local_10a = local_Cj;
    local_10a += local_38f;
    local_8h += local_38f;
    func_00662E50((S_005D2B8F_C *)(int)local_34, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34, (S_00660E0B_8 *)(int)local_34);
    func_00663133((S_00663133_8 *)(int)local_34);
    func_006631C7((S_00660E0B_8 *)(int)local_34);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(1, D_00BA06A8);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_3Cl->f02 >= 42) {
        local_14p->f0A -= (local_3Cl->f02 - 42) * 16;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_3Cl->f02 >= 50) {
        local_3Cl->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_3Cl->f0C += local_3Cl->f0E;
        local_3Cl->f02++;
    }
}

/* @draft 0x0057AF9D ff7 func_0057AF9D */
void func_0057AF9D(void)
{
    S_0057AF9D_m10 *local_10i;
    P_00A21A58 *local_Cd;
    int local_8e;
    int local_4i;

    local_10i = (S_0057AF9D_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd = func_00660AC0(0);
    local_Cd->f00 = D_00BD27D8 + 112;
    local_Cd->f04 = 2;
    local_Cd->f08 = (int)func_00666D07();
    *(Block30 *)((char *)local_Cd + 28) = *(Block30 *)D_00BEE1E0;
    D_00C10118 = func_0057B0A4((S_0057B0A4_8 *)local_Cd);
    if (local_10i->f02 >= 54) {
        local_10i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_10i->f02 < 12) {
            local_4i = local_10i->f12;
            for (local_8e = local_4i + 10; local_4i < local_8e; local_4i++) {
                D_00B9F7A0[local_4i].f00 = rand() % 8 + 34;
            }
            local_10i->f12 = local_8e;
        }
        local_10i->f02++;
    }
}

/* @draft 0x0057B0A4 ff7 func_0057B0A4 */
S_0044246C_m50 *func_0057B0A4(S_0057B0A4_8 *arg0)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int unused_18o;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    for (local_10 = 0; local_10 < 120; local_10++) {
        if (!D_00B9F7A0[local_10].f00) {
            continue;
        }
        local_24k = D_00B9F7A0[local_10].f04;
        local_8h = D_00B9F7A0[local_10].f06;
        local_Ci = D_00B9F7A0[local_10].f08;
        arg0->f68 = 0x7fffffff;
        arg0->f64 = 0x7fffffff;
        for (local_14b = 0; local_14b < 16; local_14b++) {
            local_1Cj = local_24k - D_008A3CE8[local_14b].f00;
            local_1Cj = local_1Cj < 0 ? -local_1Cj : local_1Cj;
            local_20i = local_8h - D_008A3CE8[local_14b].f02;
            local_20i = local_20i < 0 ? -local_20i : local_20i;
            local_4i = local_Ci - D_008A3CE8[local_14b].f04;
            local_4i = local_4i < 0 ? -local_4i : local_4i;
            local_1Cj = local_1Cj + local_20i + local_4i;
            if (local_1Cj < arg0->f64) {
                if (arg0->f64 < arg0->f68) {
                    arg0->f68 = arg0->f64;
                    arg0->f70 = arg0->f6C;
                }
                arg0->f64 = local_1Cj;
                arg0->f6C = local_14b;
            }
        }
        local_14b = D_00B9F7A0[local_10].f1C;
        if (D_00DB2454) {
            local_4i = 0;
            local_20i = local_4i;
            local_1Cj = local_20i;
        } else {
            local_1Cj = D_008A3CE8[arg0->f6C].f08 / local_14b + (D_008A3CE8[arg0->f70].f08 >> 1) / local_14b;
            local_20i = D_008A3CE8[arg0->f6C].f0A / local_14b + (D_008A3CE8[arg0->f70].f0A >> 1) / local_14b;
            local_4i = D_008A3CE8[arg0->f6C].f0C / local_14b + (D_008A3CE8[arg0->f70].f0C >> 1) / local_14b;
            D_00B9F7A0[local_10].f00--;
        }
        arg0->f3A = local_24k + local_1Cj;
        arg0->f3C = local_8h + local_20i;
        arg0->f3E = local_Ci + local_4i;
        func_0057B3B0(arg0, (P_009E5084 *)((int)arg0 + 58), (P_009E5084 *)(local_10 * 32 + (int)&D_00B9F7A0[0].f04));
        D_00B9F7A0[local_10].f04 = arg0->f3A;
        D_00B9F7A0[local_10].f06 = arg0->f3C;
        D_00B9F7A0[local_10].f08 = arg0->f3E;
    }
    return arg0->f08;
}

/* @draft 0x0057B3B0 ff7 func_0057B3B0 */
void func_0057B3B0(S_0057B0A4_8 *arg0, P_009E5084 *arg1, P_009E5084 *arg2)
{
    int local_64j[7];
    S_0044246C_m50 *local_48h;
    int local_44f[7];
    int local_28e[6];
    S_0057B3B0_m10 *local_10c;
    S_0057B3B0_mC *local_Ch;
    int local_8g;
    int local_4i;

    arg0->f14 = func_00662D3E(arg1, (S_004A9F41_10 *)((int)arg0 + 92), (P_00A21A58 *)((int)arg0 + 16), (int *)((int)arg0 + 24));
    if (!(arg0->f18 & 0x60000)) {
        func_0066751C((int *)((int)arg0 + 20));
        local_Ch = (S_0057B3B0_mC *)(int)local_28e;
        local_10c = (S_0057B3B0_m10 *)(int)local_44f;
        local_48h = (S_0044246C_m50 *)(int)local_64j;
        func_00662D3E(arg2, (S_004A9F41_10 *)((int)arg0 + 96), (P_00A21A58 *)((int)arg0 + 16), (int *)((int)arg0 + 24));
        local_Ch->f00 = local_Ch->f00 & 0xffffff | 0x5000000;
        local_Ch->f07 = 40;
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x6000000;
        local_10c->f07 = 48;
        local_Ch->f07 |= 2;
        local_10c->f07 |= 2;
        local_Ch->f04 = 66;
        local_Ch->f05 = 50;
        local_Ch->f06 = 34;
        local_10c->f04 = 48;
        local_10c->f05 = 20;
        local_10c->f06 = 16;
        local_10c->f0C = 50;
        local_10c->f0D = 22;
        local_10c->f0E = 18;
        local_10c->f14 = 4;
        local_10c->f15 = 4;
        local_10c->f16 = 4;
        local_4i = arg0->f5C;
        local_8g = arg0->f60;
        local_Ch->f08 = local_4i;
        local_Ch->f0C = local_4i + 0x10001;
        local_Ch->f10 = local_4i + 0xffff;
        local_Ch->f14 = local_4i + 0x20000;
        local_10c->f08 = local_4i;
        local_10c->f10 = local_4i + 0x20000;
        local_10c->f18 = local_8g;
        func_006669F7(func_00660AE7(), func_00660AF4());
        func_00669EEE((S_00669EEE_m64 *)local_Ch);
        func_006669F7(func_00660AE7(), func_00660AF4());
        func_00669EEE((S_00669EEE_m64 *)local_10c);
        arg0->f08 = local_48h;
    }
}
