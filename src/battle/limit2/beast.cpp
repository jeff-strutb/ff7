#include "game.h"

/* @draft 0x004AAAC0 ff7 func_004AAAC0 */
void func_004AAAC0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE0758) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_007FBF88;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit2/beast", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE0758, local_18e);
    }
}

/* @draft 0x004AAB50 ff7 func_004AAB50 */
int func_004AAB50(int arg0, int arg1)
{
    func_004AAAC0();
    func_004AAB6C(arg0, arg1);
    return 0;
}

/* @draft 0x004AAB6C ff7 func_004AAB6C */
void func_004AAB6C(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_004AABC1);
    D_00AE0750 = arg0;
    D_00AE0754 = arg1;
    D_00AE0740 = 0;
    D_00AE0744 = 0;
}

/* @draft 0x004AABC1 ff7 func_004AABC1 */
void func_004AABC1(void)
{
    S_004AABC1_m4 *local_4i;

    local_4i = (S_004AABC1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    func_005D2D70(D_00AE0754, D_00BD2828[D_00AE0754].f2B, (P_00BADF18 *)&D_00AE0748);
    local_4i = (S_004AABC1_m4 *)(func_005BEBC0((int)func_004AAC58) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00AE0750, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f06 = 0xfc80;
    local_4i->f18 = 0x700;
    local_4i->f1A = 448;
}

/* @draft 0x004AAC58 ff7 func_004AAC58 */
void func_004AAC58(void)
{
    int local_58j[8];
    S_004AAC58_m38 *local_38g;
    S_004AAC58_m34 *local_34i;
    int local_30f[2];
    int local_28g;
    int unused_24p;
    int local_20e;
    int local_1Cf;
    int local_18p;
    s16 local_14a[2];
    s16 local_10n;
    s16 local_Cj[2];
    s16 local_8h;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_38g = (S_004AAC58_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_38g->f02 == 25) {
            func_005D2D70(D_00AE0754, D_00BD2828[D_00AE0754].f35, (P_00BADF18 *)&D_00AE0748);
            local_1Cf = rand() % 0x1000;
            local_8h = 0;
            local_Cj[0] = local_8h;
            for (local_18p = 0; local_18p < 4; local_18p++) {
                local_1Cf = local_1Cf + rand() % 512 + 512;
                local_Cj[1] = local_1Cf;
                func_0066239E((P_00B3F1F0 *)(int)local_Cj, (S_00663133_8 *)(int)local_58j);
                func_00661763((S_005D2B8F_C *)(int)local_58j, (P_00A21A58 *)D_007FBFB0, (S_00661763_10 *)(int)local_30f);
                local_20e = local_38g->f18 + rand() % (local_38g->f18 >> 1);
                local_14a[0] = local_38g->f04 + (local_20e * local_30f[0] >> 12);
                local_14a[1] = local_38g->f06 + rand() % local_38g->f1A - (local_38g->f1A >> 1);
                local_10n = local_38g->f08 + (local_20e * local_28g >> 12);
                local_34i = (S_004AAC58_m34 *)(func_005BEBC0((int)func_004AB080) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_34i + 4) = *(Block8 *)&D_00AE0748;
                local_34i->f0A = rand() % 2 * 0x800;
                local_34i->f0C = (local_14a[0] - D_00AE0748) / 6 * 2;
                local_34i->f0E = (local_14a[1] - D_00AE074A) / 6;
                local_34i->f10 = (local_10n - D_00AE074C) / 6 * 2;
                local_34i->f12 = rand() % 7 + local_18p;
                local_34i->f14 = rand() % 0x1000;
                local_34i->f16 = rand() % 320 + 256;
                local_34i->f18 = 0x1a00;
                local_20e = rand() % 0x500 + 0xd00;
                local_34i->f18 = (local_34i->f18 * local_20e >> 12) / 20;
                local_34i->f1A = local_34i->f18 * 6;
                local_34i->f1C = 0;
                local_34i->f1E = D_00AE0740;
                D_00AE06C0[D_00AE0740].f00 = rand() % 0x1000;
                D_00AE06C0[D_00AE0740].f04 = rand() % 0x1000;
                D_00AE0740++;
            }
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00AE0748), 333);
        }
        if (local_38g->f02 < 8) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = 0;
        } else if (local_38g->f02 < 16) {
            local_4i = (local_38g->f02 - 8) * 384;
        } else if (local_38g->f02 < 66) {
            local_4i = 0xc00;
        } else {
            local_4i = 0xc00 - (local_38g->f02 - 66) * 384;
        }
        if (local_38g->f02 == 62) {
            for (local_18p = 0; local_18p < 10; local_18p++) {
                if (D_00AE0750 & 1 << local_18p) {
                    func_005C00C8(local_18p);
                }
            }
        }
        if (local_38g->f02 >= 74) {
            local_4i = 0;
            local_38g->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_38g->f02++;
    }
}

/* @draft 0x004AB080 ff7 func_004AB080 */
void func_004AB080(void)
{
    int local_8Ck[4];
    int local_7Cm[2];
    int local_74g[2];
    S_004AB080_m6C *local_6Ck;
    int unused_68p;
    S_004AB080_m64 *local_64f;
    int unused_60o;
    int local_5Cg;
    int local_58d[4];
    int local_48a[2];
    int local_40c[2];
    s16 local_38[2];
    s16 local_34a;
    int local_30n[8];
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_6Ck = (S_004AB080_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_6Ck->f1C < local_6Ck->f12) {
        if (!D_00DB2454) {
            local_6Ck->f1C++;
        }
    } else {
        local_38[0] = 0;
        local_38[1] = local_6Ck->f14;
        local_34a = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_38, (S_00663133_8 *)(int)local_8Ck);
        *(int *)((char *)local_7Cm + 2) = local_6Ck->f04;
        *(int *)((char *)local_7Cm + 6) = local_6Ck->f06;
        *(int *)((char *)local_74g + 2) = local_6Ck->f08;
        local_38[0] = 0;
        local_38[1] = -(local_6Ck->f14 >> 1) - 0x400;
        local_34a = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_38, (S_00663133_8 *)(int)local_58d);
        *(int *)((char *)local_48a + 2) = local_6Ck->f04;
        *(int *)((char *)local_48a + 6) = local_6Ck->f06;
        *(int *)((char *)local_40c + 2) = local_6Ck->f08;
        local_38[0] = D_00AE06C0[local_6Ck->f1E].f00;
        local_38[1] = 0;
        local_34a = D_00AE06C0[local_6Ck->f1E].f04;
        func_0066239E((P_00B3F1F0 *)(int)local_38, (S_00663133_8 *)(int)local_30n);
        func_00661BF4((S_005D2B8F_C *)(int)local_30n, (S_00660E0B_8 *)(int)local_8Ck);
        func_00661BF4((S_005D2B8F_C *)(int)local_30n, (S_00660E0B_8 *)(int)local_58d);
        local_8i = local_6Ck->f18;
        local_Ck = local_8i;
        local_10o = local_Ck;
        func_00662E50((S_005D2B8F_C *)(int)local_8Ck, (P_00A97BB4 *)(int)&local_10o);
        local_8i = local_6Ck->f18 / 3 * 2;
        local_Ck = local_8i;
        local_10o = local_Ck;
        func_00662E50((S_005D2B8F_C *)(int)local_58d, (P_00A97BB4 *)(int)&local_10o);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_8Ck, (S_00660E0B_8 *)(int)local_8Ck);
        func_00663133((S_00663133_8 *)(int)local_8Ck);
        func_006631C7((S_00660E0B_8 *)(int)local_8Ck);
        func_00666D40();
        local_64f = (S_004AB080_m64 *)func_00660AC0(0);
        local_64f->f00 = (int *)D_007FA660;
        local_64f->f04 = D_00BD27D8 + 112;
        local_64f->f08 = 12;
        local_64f->f0C = func_00666D07();
        if (local_6Ck->f02 >= 20) {
            local_64f->fDA = 128;
            local_64f->fD9 = 128;
            local_64f->fD8 = 128;
            local_64f->fDC = 192;
            local_64f->fDE = 64;
            local_64f->fDD = 64;
            local_64f->fC8 = (local_6Ck->f02 - 20) * 186;
            if (local_6Ck->f02 >= 26) {
                local_64f->fCC = (local_6Ck->f02 - 26) * 256;
            } else {
                local_64f->fCC = 0;
            }
        } else {
            local_64f->fDA = 128;
            local_64f->fD9 = 128;
            local_64f->fD8 = 128;
            local_64f->fCC = 0;
            local_64f->fC8 = 0;
        }
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(0, D_00AE0758));
        D_00C10118 = func_004AB5F8(local_64f);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58d, (S_00660E0B_8 *)(int)local_58d);
        func_00663133((S_00663133_8 *)(int)local_58d);
        func_006631C7((S_00660E0B_8 *)(int)local_58d);
        func_00666D40();
        if (local_6Ck->f02 >= 20) {
            local_64f->fDA = 96;
            local_64f->fD9 = 96;
            local_64f->fD8 = 96;
            local_64f->fDC = 80;
            local_64f->fDE = 40;
            local_64f->fDD = 40;
        }
        D_00C10118 = func_004AB5F8(local_64f);
        if (local_6Ck->f02 >= 42) {
            local_6Ck->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            local_6Ck->f14 += local_6Ck->f16;
            if (local_6Ck->f02 < 6) {
                local_6Ck->f04 += local_6Ck->f0C;
                local_6Ck->f06 += local_6Ck->f0E;
                local_6Ck->f08 += local_6Ck->f10;
                local_6Ck->f0C -= local_6Ck->f0C >> 2;
                local_6Ck->f10 -= local_6Ck->f10 >> 2;
            } else if (local_6Ck->f02 < 20) {
                local_5Cg = func_00661FF8(local_6Ck->f0A);
                local_6Ck->f0A += rand() % 44 + 150;
                local_6Ck->f06 += local_5Cg * 80 >> 12;
            } else {
                local_6Ck->f16 -= local_6Ck->f16 >> 3;
                local_6Ck->f18 += local_6Ck->f1A;
                local_6Ck->f1A -= local_6Ck->f1A / 5;
                if (local_6Ck->f1A < 0) {
                    local_6Ck->f1A = 0;
                }
            }
            if (local_6Ck->f02 == 20 && !D_00AE0744) {
                func_005BFF63(32, func_005C00A2(D_00AE0750), 373);
                D_00AE0744 = 1;
            }
            local_6Ck->f02++;
        }
    }
}

/* @draft 0x004AB5F8 ff7 func_004AB5F8 */
S_0044246C_m50 *func_004AB5F8(S_004AB080_m64 *arg0)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    local_4i = func_004AB647(arg0, local_8a, local_4i);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x004AB647 ff7 func_004AB647 */
int *func_004AB647(S_004AB080_m64 *arg0, int arg1, int *arg2)
{
    int local_20h;
    int unused_1Ce[2];
    int local_14d;
    S_004AB647_m10 *local_10c;
    S_004AB647_mC *local_Ch;
    int local_8g;
    int unused_4m;

    local_20h = *arg2 & 0xffff;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_004AB647_mC *)((int)arg2 + 4);
    local_10c = (S_004AB647_m10 *)arg0->f0C;
    for (local_14d = 0; local_14d < local_20h; local_14d++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 96) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        *(Block8 *)((char *)arg0 + 104) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 112) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 96), (P_00A488B4 *)((int)arg0 + 104), (P_00A488B4 *)((int)arg0 + 112));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x7000000;
        local_10c->f14 = local_Ch->f0C | arg0->f10;
        local_10c->f0C = local_Ch->f08;
        func_0066750E((int *)((int)arg0 + 32));
        if (arg0->f20 & 0x60000) {
            continue;
        }
        local_10c->f1C = local_Ch->f0E;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            func_00662E1F(arg0->fDC, arg0->fDD, arg0->fDE);
            func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 216), arg0->fC8, (P_00A76A28 *)((int)arg0 + 208));
            if (arg0->fCC) {
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 208), arg0->fCC, (P_00A76A28 *)((int)local_10c + 4));
                *(u8 *)((char *)local_10c + 7) = 38;
            } else {
                local_10c->f04 = arg0->fD0;
                *(u8 *)((char *)local_10c + 7) = 38;
            }
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f0C = (S_00441CD3_m80 *)local_10c;
    return (int *)local_Ch;
}
