#include "game.h"

/* @draft 0x004EA8E0 ff7 func_004EA8E0 */
void func_004EA8E0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B3A7D4) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_00831398;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit3/sld_fang", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B3A7D4, local_18e);
    }
}

/* @draft 0x004EA970 ff7 func_004EA970 */
int func_004EA970(int arg0, int arg1)
{
    func_004EA9A2(arg0, arg1, 0);
    return 0;
}

/* @draft 0x004EA989 ff7 func_004EA989 */
int func_004EA989(int arg0, int arg1)
{
    func_004EA9A2(arg0, arg1, 1);
    return 0;
}

/* @draft 0x004EA9A2 ff7 func_004EA9A2 */
void func_004EA9A2(int arg0, int arg1, int arg2)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_004EA8E0();
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    D_00B3A7C8 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B38BE8 = local_4i;
            }
        }
    }
    D_00B3A7D0 = arg1;
    if (arg2) {
        func_005BEBC0((int)func_004EBC05);
    } else {
        func_005BEBC0((int)func_004EAA61);
    }
    D_00B38BEC = 0;
}

/* @draft 0x004EAA61 ff7 func_004EAA61 */
void func_004EAA61(void)
{
    S_004EAA61_m4 *local_4i;

    local_4i = (S_004EAA61_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_004EAA61_m4 *)(func_005BEBC0((int)func_004EABD4) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B38BE8, D_00BD2828[D_00B38BE8].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f14 = 0;
    D_00B38BC8 = 32;
    D_00B38BC9 = 32;
    D_00B38BCA = 136;
    *(u8 *)&D_00B38BCC = 0;
    D_00B38BCD = 0;
    D_00B38BCE = 8;
    D_00B38BD0 = -48;
    D_00B38BD4 = 64;
    D_00B38BD8 = 40;
    D_00B38BD9 = 40;
    D_00B38BDA = 160;
    *(u8 *)&D_00B38BDC = 0;
    D_00B38BDD = 0;
    D_00B38BDE = 8;
    D_00B38BE0 = -144;
    D_00B38BE4 = 82;
    func_004EAB52();
}

/* @draft 0x004EAB52 ff7 func_004EAB52 */
void func_004EAB52(void)
{
    int unused_Cj;
    int local_8;
    int local_4i;

    for (local_4i = 0; local_4i < 6; local_4i++) {
        D_00B3A0C0[local_4i].f08 = 0;
        D_00B3A0C0[local_4i].f04 = 0;
        D_00B3A0C0[local_4i].f00 = 0;
        for (local_8 = 0; local_8 < 24; local_8++) {
            *(int *)((char *)D_00B3A0C0 + local_4i * 108 + local_8 * 4 + 12) = 0;
        }
    }
}

/* @draft 0x004EABD4 ff7 func_004EABD4 */
void func_004EABD4(void)
{
    S_004EABD4_m1C *local_1Ck;
    S_004EABD4_m18 *local_18g;
    int unused_14o;
    int local_10;
    int local_Cj;
    s16 local_8i[4];

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_004EABD4_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f02 == 12) {
            local_10 = local_1Ck->f14;
            for (local_Cj = 0; local_Cj < 3; local_Cj++) {
                local_18g = (S_004EABD4_m18 *)(func_005BEBC0((int)func_004EAE6F) * 32 + (int)&D_00BECDC8[0].f00);
                local_18g->f0C = local_Cj * 0x550;
                local_18g->f10 = 120;
                local_18g->f12 = 0xfda8;
                local_18g->f14 = local_10;
                func_005D2D70(D_00B3A7D0, D_00BD2828[D_00B3A7D0].f35, (P_00BADF18 *)(local_10 * 192 + (int)D_00B3A348));
                D_00B3A34A[local_10].f00 = 0xfe84;
                func_004EADC4((int *)(local_10 * 108 + (int)&D_00B3A0C0[0].f00), (S_004EC022_mC *)(local_10 * 192 + (int)D_00B3A348));
                local_10++;
            }
            local_1Ck->f14 = local_10;
            func_005BFF63(32, 64, 390);
        }
        if (local_1Ck->f02 == 27) {
            func_005D2D70(D_00B3A7D0, D_00BD2828[D_00B3A7D0].f2B, (P_00BADF18 *)(int)local_8i);
            local_18g = (S_004EABD4_m18 *)(func_005BEBC0((int)func_004EB71E) * 32 + (int)&D_00BECDC8[0].f00);
            local_18g->f04 = local_1Ck->f04;
            local_18g->f06 = local_8i[1];
            local_18g->f08 = local_1Ck->f08;
            local_1Ck->f00 = 0xffff;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_18g + 4)), 419);
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x004EADC4 ff7 func_004EADC4 */
void func_004EADC4(int *arg0, S_004EC022_mC *arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = *arg0;
    local_8 = arg0[1];
    local_Cb = arg0[2];
    arg0[local_4i + 3] = (int)arg1;
    local_4i++;
    local_Cb++;
    if (local_Cb >= 24) {
        local_Cb = 24;
    }
    if (local_4i >= 24) {
        local_4i = 0;
    }
    if (local_4i == local_8) {
        local_8++;
        local_Cb--;
        if (local_Cb < 0) {
            local_Cb = 0;
        }
        if (local_8 >= 24) {
            local_8 = 0;
        }
    }
    *arg0 = local_4i;
    arg0[1] = local_8;
    arg0[2] = local_Cb;
}

/* @draft 0x004EAE6F ff7 func_004EAE6F */
void func_004EAE6F(void)
{
    S_004EAE6F_m38 *local_38j;
    int local_34h;
    int *local_30i;
    int local_2Ci;
    int local_28g;
    int local_24d;
    S_004EAE6F_m20 *local_20e;
    int local_1Cf;
    int local_18p;
    S_004EC022_m14 *local_14a;
    int local_10n;
    S_004EC022_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_38j = (S_004EAE6F_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14a = (S_004EC022_m14 *)func_00660AC0(0);
    local_30i = (int *)(local_38j->f14 * 108 + (int)&D_00B3A0C0[0].f00);
    local_20e = (S_004EAE6F_m20 *)(local_38j->f14 * 192 + (int)D_00B3A348);
    if (!D_00DB2454) {
        func_005D2D70(D_00B3A7D0, D_00BD2828[D_00B3A7D0].f35, (P_00BADF18 *)((int)local_14a + 16));
        local_14a->f12 = 0xfe84;
        local_10n = *local_30i - 1;
        if (local_10n < 0) {
            local_10n = 23;
        }
        *(Block8 *)((char *)local_14a + 24) = ((Block8 *)local_20e)[local_10n];
        if (local_38j->f02 < 10) {
            local_20e[*local_30i].f00 = local_14a->f10 + local_14a->f18 >> 1;
            local_20e[*local_30i].f02 = 0xfe84;
            local_20e[*local_30i].f04 = local_14a->f14 + local_14a->f1C >> 1;
            func_004EADC4(local_30i, (S_004EC022_mC *)(*local_30i * 8 + (int)local_20e));
        } else {
            local_14a->f20 = local_14a->f10 + local_14a->f18 >> 1;
            local_14a->f22 = 0xfe84;
            local_14a->f24 = local_14a->f14 + local_14a->f1C >> 1;
            local_20e[*local_30i].f00 = local_14a->f20 + local_14a->f18 >> 1;
            local_20e[*local_30i].f02 = 0xfe84;
            local_20e[*local_30i].f04 = local_14a->f24 + local_14a->f1C >> 1;
            func_004EADC4(local_30i, (S_004EC022_mC *)(*local_30i * 8 + (int)local_20e));
            ((Block8 *)local_20e)[*local_30i] = *(Block8 *)((char *)local_14a + 32);
            func_004EADC4(local_30i, (S_004EC022_mC *)(*local_30i * 8 + (int)local_20e));
            local_20e[*local_30i].f00 = local_14a->f20 + local_14a->f10 >> 1;
            local_20e[*local_30i].f02 = 0xfe84;
            local_20e[*local_30i].f04 = local_14a->f24 + local_14a->f14 >> 1;
            func_004EADC4(local_30i, (S_004EC022_mC *)(*local_30i * 8 + (int)local_20e));
        }
        ((Block8 *)local_20e)[*local_30i] = *(Block8 *)((char *)local_14a + 16);
        func_004EADC4(local_30i, (S_004EC022_mC *)(*local_30i * 8 + (int)local_20e));
    }
    local_8h = local_38j->f0C + local_38j->f02 * D_00B38BD0;
    local_4i = D_00BD2828[D_00B3A7D0].f160;
    local_18p = D_00B38BD4;
    local_14a->f100 = 0;
    local_14a->f102 = local_4i;
    local_14a->f104 = 0;
    func_00662598((P_009E5084 *)((int)local_14a + 256), (S_005D2B8F_C *)((int)local_14a + 264));
    func_00661763((S_005D2B8F_C *)((int)local_14a + 264), (P_00A21A58 *)D_008313D0, (S_00661763_10 *)((int)local_14a + 294));
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    func_00662E1F(D_00B38BC8, D_00B38BC9, D_00B38BCA);
    local_14a->fE8 = D_00B38BCC;
    local_14a->fE4 = D_00B38BCC;
    local_28g = local_38j->f10;
    local_2Ci = local_38j->f12;
    local_34h = local_30i[2] - 1;
    local_10n = *local_30i - 1;
    if (local_10n < 0) {
        local_10n = 23;
    }
    *(Block8 *)((char *)local_14a + 48) = *(Block8 *)local_30i[local_10n + 3];
    local_14a->f30 += local_2Ci * local_14a->f126 >> 12;
    local_14a->f32 += local_2Ci * local_14a->f12A >> 12;
    local_14a->f34 += local_2Ci * local_14a->f12E >> 12;
    func_004EB6B8(local_14a, (P_00A9D7E0 *)((int)local_14a + 48), (S_00667052_8 *)((int)local_14a + 48));
    for (local_24d = 1; local_24d <= local_34h; local_10n--, local_24d++) {
        if (local_10n < 0) {
            local_10n = 23;
        }
        local_1Cf = local_10n - 1;
        if (local_1Cf < 0) {
            local_1Cf = 23;
        }
        local_8h += local_18p;
        local_14a->f30 = 0;
        local_14a->f32 = -(D_008313F0[local_24d].f04 + local_28g);
        local_14a->f34 = local_2Ci;
        local_14a->f104 = local_8h - D_008313F0[local_24d].f00;
        func_00662598((P_009E5084 *)((int)local_14a + 256), (S_005D2B8F_C *)((int)local_14a + 264));
        func_006617FF((S_005D2B8F_C *)((int)local_14a + 264), (P_009E5084 *)((int)local_14a + 48), (P_00BADF18 *)((int)local_14a + 56));
        local_14a->f104 = local_8h + D_008313F0[local_24d].f00;
        func_00662598((P_009E5084 *)((int)local_14a + 256), (S_005D2B8F_C *)((int)local_14a + 264));
        func_006617FF((S_005D2B8F_C *)((int)local_14a + 264), (P_009E5084 *)((int)local_14a + 48), (P_00BADF18 *)((int)local_14a + 48));
        local_Cj = (S_004EC022_mC *)local_30i[local_1Cf + 3];
        local_14a->f30 += local_Cj->f00;
        local_14a->f32 += local_Cj->f02;
        local_14a->f34 += local_Cj->f04;
        local_14a->f38 += local_Cj->f00;
        local_14a->f3A += local_Cj->f02;
        local_14a->f3C += local_Cj->f04;
        local_14a->f90 = local_14a->f40;
        local_14a->f94 = local_14a->f44;
        *(Block16 *)((char *)local_14a + 520) = *(Block16 *)((char *)local_14a + 360);
        *(Block16 *)((char *)local_14a + 536) = *(Block16 *)((char *)local_14a + 376);
        local_14a->fE0 = local_14a->f08;
        local_14a->fEC = local_14a->fE8;
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        func_004EB6B8(local_14a, (P_00A9D7E0 *)((int)local_14a + 48), (S_00667052_8 *)((int)local_14a + 56));
        func_004EB5AC(local_14a, local_34h - local_24d, local_34h);
    }
    if (local_38j->f02 >= 24) {
        local_38j->f00 = 0xffff;
    }
    if (D_00DB2454) {
        return;
    }
    if (local_38j->f02 > 15) {
        local_30i[2] -= 2;
    }
    local_38j->f02++;
}

/* @draft 0x004EB5AC ff7 func_004EB5AC */
void func_004EB5AC(S_004EC022_m14 *arg0, int arg1, int arg2)
{
    int local_18;
    int unused_14a;
    int local_10e;
    S_004EB5AC_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_10e = 0x1000 / arg2 * arg1;
    func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 228), local_10e, (P_00A76A28 *)((int)arg0 + 232));
    local_4i = arg0->fE8;
    local_8g = arg0->fEC;
    local_Cg = (S_004EB5AC_mC *)func_00666D07();
    local_18 = arg0->fE0 + arg0->f08 >> 1 >> 2;
    local_Cg->f04 = local_4i;
    local_Cg->f0C = local_4i;
    local_Cg->f14 = local_8g;
    local_Cg->f1C = local_8g;
    local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x8000000;
    *(u8 *)((char *)local_Cg + 7) = 58;
    func_00666BBB(0, (int)arg0 + 360);
    func_00666BBB(1, (int)arg0 + 376);
    func_00666BBB(2, (int)arg0 + 520);
    func_00666BBB(3, (int)arg0 + 536);
    func_00669EEE((S_00669EEE_m64 *)local_Cg);
}

/* @draft 0x004EB6B8 ff7 func_004EB6B8 */
void func_004EB6B8(S_004EC022_m14 *arg0, P_00A9D7E0 *arg1, S_00667052_8 *arg2)
{
    arg0->f08 = func_00667605(arg1, (int)arg0 + 4, (int *)((int)arg0 + 12));
    func_00666ACA(0, (int)arg0 + 360);
    func_0066762B(arg2, (int)arg0 + 4, (int *)((int)arg0 + 12));
    func_00666ACA(1, (int)arg0 + 376);
}

/* @draft 0x004EB71E ff7 func_004EB71E */
void func_004EB71E(void)
{
    int local_64j[8];
    S_004EB71E_m44 *local_44g;
    S_004EB71E_m40 *local_40i;
    int local_3Ci;
    int unused_38p;
    int local_34;
    int local_30e;
    int local_2Ce;
    int unused_28l;
    int local_24p;
    int local_20a;
    int local_1Ca;
    s16 local_18o[2];
    s16 local_14;
    int unused_10g[4];

    if (D_00DB2454) {
    } else {
        local_44g = (S_004EB71E_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_44g->f02 >= 0 && local_44g->f02 <= 2) {
            local_20a = 0xddd;
            local_24p = D_00B38BEC;
            local_40i = (S_004EB71E_m40 *)(func_005BEBC0((int)func_004EB9C3) * 32 + (int)&D_00BECDC8[0].f00);
            local_40i->f0C = 8;
            local_40i->f14 = local_24p;
            local_18o[0] = 0;
            local_18o[1] = D_00BD2828[D_00B3A7D0].f160;
            local_14 = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_18o, (S_00663133_8 *)(int)local_64j);
            for (local_1Ca = 0; local_1Ca < 8; local_1Ca++) {
                local_34 = rand() % 0x1000 - 0x800;
                local_30e = rand() % 0x1000 - 0x800;
                local_2Ce = -(rand() % 0x800 + 0x800);
                func_00663370((P_00A21A58 *)(int)&local_34, (P_00A21A58 *)(int)&local_34);
                func_00661763((S_005D2B8F_C *)(int)local_64j, (P_00A21A58 *)(int)&local_34, (S_00661763_10 *)(int)&local_34);
                D_00B38BF0[local_24p].f00 = 0;
                local_3Ci = rand() % 260;
                D_00B38BF0[local_24p].f04 = local_44g->f04 + (local_3Ci * local_34 >> 12);
                D_00B38BF0[local_24p].f06 = local_44g->f06 + (local_3Ci * local_30e >> 12);
                D_00B38BF0[local_24p].f08 = local_44g->f08 + (local_3Ci * local_2Ce >> 12);
                local_3Ci = rand() % 120 + 290;
                D_00B38BF0[local_24p].f0C = local_3Ci * local_34 >> 12;
                D_00B38BF0[local_24p].f0E = local_3Ci * local_30e >> 12;
                D_00B38BF0[local_24p].f10 = local_3Ci * local_2Ce >> 12;
                local_3Ci = rand() % 0xc00 + 0xc00;
                D_00B38BF0[local_24p].f16 = local_20a * local_3Ci >> 12;
                local_24p++;
                if (local_24p >= 222) {
                    local_24p = 0;
                }
            }
            D_00B38BEC = local_24p;
        }
        if (local_44g->f02 >= 6) {
            local_44g->f00 = 0xffff;
        }
        local_44g->f02++;
    }
}

/* @draft 0x004EB9C3 ff7 func_004EB9C3 */
void func_004EB9C3(void)
{
    int unused_48c[8];
    S_004EB9C3_m28 *local_28g;
    int local_24e;
    int unused_20;
    int local_1C;
    int unused_18g[6];

    local_28g = (S_004EB9C3_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00831540 = func_00688985(1, D_00B3A7D4);
    D_00831544 = func_00688945(1, D_00B3A7D4);
    D_0083154C = local_28g->f02 / 4;
    local_24e = local_28g->f14;
    for (local_1C = 0; local_1C < local_28g->f0C; local_1C++) {
        func_005D2AB4((P_009E5084 *)(local_24e * 24 + (int)&D_00B38BF0[0].f04), D_00B38BF0[local_24e].f16, -(D_00B38BF0[local_24e].f16 >> 3));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00831540, D_00BD27D8 + 112, 12, D_00C10118);
        if (D_00DB2454) {
            continue;
        }
        D_00B38BF0[local_24e].f04 += D_00B38BF0[local_24e].f0C;
        D_00B38BF0[local_24e].f06 += D_00B38BF0[local_24e].f0E;
        D_00B38BF0[local_24e].f08 += D_00B38BF0[local_24e].f10;
        D_00B38BF0[local_24e].f0C -= D_00B38BF0[local_24e].f0C >> 4;
        D_00B38BF0[local_24e].f0E -= D_00B38BF0[local_24e].f0E >> 4;
        D_00B38BF0[local_24e].f10 -= D_00B38BF0[local_24e].f10 >> 4;
        local_24e++;
        if (local_24e >= 222) {
            local_24e = 0;
        }
    }
    if (local_28g->f02 >= 11) {
        local_28g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_28g->f02++;
    }
}

/* @draft 0x004EBC05 ff7 func_004EBC05 */
void func_004EBC05(void)
{
    S_004EBC05_m4 *local_4i;

    local_4i = (S_004EBC05_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_004EBC05_m4 *)(func_005BEBC0((int)func_004EBCF6) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B38BE8, D_00BD2828[D_00B38BE8].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f14 = 0;
    D_00B38BC8 = 136;
    D_00B38BC9 = 32;
    D_00B38BCA = 32;
    *(u8 *)&D_00B38BCC = 8;
    D_00B38BCD = 0;
    D_00B38BCE = 0;
    D_00B38BD0 = -48;
    D_00B38BD4 = 64;
    D_00B38BD8 = 160;
    D_00B38BD9 = 40;
    D_00B38BDA = 40;
    *(u8 *)&D_00B38BDC = 8;
    D_00B38BDD = 0;
    D_00B38BDE = 0;
    D_00B38BE0 = -144;
    D_00B38BE4 = 82;
    func_004EAB52();
}

/* @draft 0x004EBCF6 ff7 func_004EBCF6 */
void func_004EBCF6(void)
{
    S_004EBCF6_m1C *local_1Ck;
    S_004EBCF6_m18 *local_18g;
    int unused_14o;
    int local_10;
    int local_Cj;
    s16 local_8i[4];

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_004EBCF6_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f02 == 12) {
            local_10 = local_1Ck->f14;
            for (local_Cj = 0; local_Cj < 3; local_Cj++) {
                local_18g = (S_004EBCF6_m18 *)(func_005BEBC0((int)func_004EAE6F) * 32 + (int)&D_00BECDC8[0].f00);
                local_18g->f0C = local_Cj * 0x550;
                local_18g->f10 = 120;
                local_18g->f12 = 0xfda8;
                local_18g->f14 = local_10;
                func_005D2D70(D_00B3A7D0, D_00BD2828[D_00B3A7D0].f35, (P_00BADF18 *)(local_10 * 192 + (int)D_00B3A348));
                D_00B3A34A[local_10].f00 = 0xfe84;
                func_004EADC4((int *)(local_10 * 108 + (int)&D_00B3A0C0[0].f00), (S_004EC022_mC *)(local_10 * 192 + (int)D_00B3A348));
                local_10++;
            }
            local_1Ck->f14 = local_10;
            func_005BFF63(32, 64, 390);
        }
        if (local_1Ck->f02 == 21) {
            local_10 = local_1Ck->f14;
            for (local_Cj = 0; local_Cj < 3; local_Cj++) {
                local_18g = (S_004EBCF6_m18 *)(func_005BEBC0((int)func_004EC022) * 32 + (int)&D_00BECDC8[0].f00);
                local_18g->f0C = local_Cj * 0x550 + 1000;
                local_18g->f10 = 300;
                local_18g->f12 = 0xfce0;
                local_18g->f14 = local_10;
                func_005D2D70(D_00B3A7D0, D_00BD2828[D_00B3A7D0].f35, (P_00BADF18 *)(local_10 * 192 + (int)D_00B3A348));
                D_00B3A34A[local_10].f00 = 0xfe84;
                func_004EADC4((int *)(local_10 * 108 + (int)&D_00B3A0C0[0].f00), (S_004EC022_mC *)(local_10 * 192 + (int)D_00B3A348));
                local_10++;
            }
            local_1Ck->f14 = local_10;
        }
        if (local_1Ck->f02 == 27) {
            func_005D2D70(D_00B3A7D0, D_00BD2828[D_00B3A7D0].f2B, (P_00BADF18 *)(int)local_8i);
            local_18g = (S_004EBCF6_m18 *)(func_005BEBC0((int)func_004EC76C) * 32 + (int)&D_00BECDC8[0].f00);
            local_18g->f04 = local_1Ck->f04;
            local_18g->f06 = local_8i[1];
            local_18g->f08 = local_1Ck->f08;
            local_Cj = D_00BD2828[D_00B3A7D0].f12 + 256;
            if (local_Cj > 0x76c) {
                local_Cj = 0x76c;
            }
            local_18g->f0C = local_Cj;
            local_1Ck->f00 = 0xffff;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_18g + 4)), 419);
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x004EC022 ff7 func_004EC022 */
void func_004EC022(void)
{
    S_004EC022_m38 *local_38j;
    int local_34h;
    int *local_30i;
    int local_2Ci;
    int local_28g;
    int local_24d;
    S_004EC022_m20 *local_20e;
    int local_1Cf;
    int local_18p;
    S_004EC022_m14 *local_14a;
    int local_10n;
    S_004EC022_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_38j = (S_004EC022_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14a = (S_004EC022_m14 *)func_00660AC0(0);
    local_30i = (int *)(local_38j->f14 * 108 + (int)&D_00B3A0C0[0].f00);
    local_20e = (S_004EC022_m20 *)(local_38j->f14 * 192 + (int)D_00B3A348);
    if (!D_00DB2454) {
        func_005D2D70(D_00B3A7D0, D_00BD2828[D_00B3A7D0].f35, (P_00BADF18 *)((int)local_14a + 16));
        local_14a->f12 = 0xfe84;
        local_10n = *local_30i - 1;
        if (local_10n < 0) {
            local_10n = 23;
        }
        *(Block8 *)((char *)local_14a + 24) = ((Block8 *)local_20e)[local_10n];
        if (local_38j->f02 < 2) {
            local_20e[*local_30i].f00 = local_14a->f10 + local_14a->f18 >> 1;
            local_20e[*local_30i].f02 = 0xfe84;
            local_20e[*local_30i].f04 = local_14a->f14 + local_14a->f1C >> 1;
            func_004EADC4(local_30i, (S_004EC022_mC *)(*local_30i * 8 + (int)local_20e));
        } else {
            local_14a->f20 = local_14a->f10 + local_14a->f18 >> 1;
            local_14a->f22 = 0xfe84;
            local_14a->f24 = local_14a->f14 + local_14a->f1C >> 1;
            local_20e[*local_30i].f00 = local_14a->f20 + local_14a->f18 >> 1;
            local_20e[*local_30i].f02 = 0xfe84;
            local_20e[*local_30i].f04 = local_14a->f24 + local_14a->f1C >> 1;
            func_004EADC4(local_30i, (S_004EC022_mC *)(*local_30i * 8 + (int)local_20e));
            ((Block8 *)local_20e)[*local_30i] = *(Block8 *)((char *)local_14a + 32);
            func_004EADC4(local_30i, (S_004EC022_mC *)(*local_30i * 8 + (int)local_20e));
            local_20e[*local_30i].f00 = local_14a->f20 + local_14a->f10 >> 1;
            local_20e[*local_30i].f02 = 0xfe84;
            local_20e[*local_30i].f04 = local_14a->f24 + local_14a->f14 >> 1;
            func_004EADC4(local_30i, (S_004EC022_mC *)(*local_30i * 8 + (int)local_20e));
        }
        ((Block8 *)local_20e)[*local_30i] = *(Block8 *)((char *)local_14a + 16);
        func_004EADC4(local_30i, (S_004EC022_mC *)(*local_30i * 8 + (int)local_20e));
    }
    local_8h = local_38j->f0C + local_38j->f02 * D_00B38BE0;
    local_4i = D_00BD2828[D_00B3A7D0].f160;
    local_18p = D_00B38BE4;
    local_14a->f100 = 0;
    local_14a->f102 = local_4i;
    local_14a->f104 = 0;
    func_00662598((P_009E5084 *)((int)local_14a + 256), (S_005D2B8F_C *)((int)local_14a + 264));
    func_00661763((S_005D2B8F_C *)((int)local_14a + 264), (P_00A21A58 *)D_008313D0, (S_00661763_10 *)((int)local_14a + 294));
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    func_00662E1F(D_00B38BD8, D_00B38BD9, D_00B38BDA);
    local_14a->fE8 = D_00B38BDC;
    local_14a->fE4 = D_00B38BDC;
    local_28g = local_38j->f10;
    local_2Ci = local_38j->f12;
    local_34h = local_30i[2] - 1;
    if (local_34h > 15) {
        local_34h = 15;
    }
    local_10n = *local_30i - 1;
    if (local_10n < 0) {
        local_10n = 23;
    }
    *(Block8 *)((char *)local_14a + 48) = *(Block8 *)local_30i[local_10n + 3];
    local_14a->f30 += local_2Ci * local_14a->f126 >> 12;
    local_14a->f32 += local_2Ci * local_14a->f12A >> 12;
    local_14a->f34 += local_2Ci * local_14a->f12E >> 12;
    func_004EB6B8(local_14a, (P_00A9D7E0 *)((int)local_14a + 48), (S_00667052_8 *)((int)local_14a + 48));
    for (local_24d = 1; local_24d <= local_34h; local_10n--, local_24d++) {
        if (local_10n < 0) {
            local_10n = 23;
        }
        local_1Cf = local_10n - 1;
        if (local_1Cf < 0) {
            local_1Cf = 23;
        }
        local_8h += local_18p;
        local_14a->f30 = 0;
        local_14a->f32 = -(D_008314B0[local_24d].f04 + local_28g);
        local_14a->f34 = local_2Ci;
        local_14a->f104 = local_8h - D_008314B0[local_24d].f00;
        func_00662598((P_009E5084 *)((int)local_14a + 256), (S_005D2B8F_C *)((int)local_14a + 264));
        func_006617FF((S_005D2B8F_C *)((int)local_14a + 264), (P_009E5084 *)((int)local_14a + 48), (P_00BADF18 *)((int)local_14a + 56));
        local_14a->f104 = local_8h + D_008314B0[local_24d].f00;
        func_00662598((P_009E5084 *)((int)local_14a + 256), (S_005D2B8F_C *)((int)local_14a + 264));
        func_006617FF((S_005D2B8F_C *)((int)local_14a + 264), (P_009E5084 *)((int)local_14a + 48), (P_00BADF18 *)((int)local_14a + 48));
        local_Cj = (S_004EC022_mC *)local_30i[local_1Cf + 3];
        local_14a->f30 += local_Cj->f00;
        local_14a->f32 += local_Cj->f02;
        local_14a->f34 += local_Cj->f04;
        local_14a->f38 += local_Cj->f00;
        local_14a->f3A += local_Cj->f02;
        local_14a->f3C += local_Cj->f04;
        local_14a->f90 = local_14a->f40;
        local_14a->f94 = local_14a->f44;
        *(Block16 *)((char *)local_14a + 520) = *(Block16 *)((char *)local_14a + 360);
        *(Block16 *)((char *)local_14a + 536) = *(Block16 *)((char *)local_14a + 376);
        local_14a->fE0 = local_14a->f08;
        local_14a->fEC = local_14a->fE8;
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        func_004EB6B8(local_14a, (P_00A9D7E0 *)((int)local_14a + 48), (S_00667052_8 *)((int)local_14a + 56));
        func_004EB5AC(local_14a, local_34h - local_24d, local_34h);
    }
    if (local_38j->f02 >= 16) {
        local_38j->f00 = 0xffff;
    }
    if (D_00DB2454) {
        return;
    }
    if (local_38j->f02 > 6) {
        local_30i[2] -= 2;
    }
    local_38j->f02++;
}

/* @draft 0x004EC76C ff7 func_004EC76C */
void func_004EC76C(void)
{
    int local_68i[8];
    S_004EC76C_m48 *local_48j;
    S_004EC76C_m44 *local_44g;
    S_004EC76C_m40 *local_40i;
    int local_3Ci;
    int local_38f;
    int local_34g;
    int local_30d;
    int local_2Ch;
    int unused_28m;
    int local_24c;
    int local_20p;
    int local_1Cc;
    s16 local_18a[2];
    s16 local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    if (D_00DB2454) {
    } else {
        local_48j = (S_004EC76C_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_48j->f02 >= 1 && local_48j->f02 <= 4) {
            local_20p = 0x2333;
            local_18a[0] = 0;
            local_18a[1] = D_00BD2828[D_00B3A7D0].f160;
            local_14n = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_18a, (S_00663133_8 *)(int)local_68i);
            func_00661763((S_005D2B8F_C *)(int)local_68i, (P_00A21A58 *)D_008313E0, (S_00661763_10 *)(int)&local_34g);
            local_38f = 0x600;
            for (local_1Cc = 0; local_1Cc < 4; local_1Cc++) {
                local_40i = (S_004EC76C_m40 *)(func_005BEBC0((int)func_004ECBD6) * 32 + (int)&D_00BECDC8[0].f00);
                local_10o = rand() % 0x1000 - 0x800;
                local_Ck = 0;
                local_8i = rand() % 0x800;
                func_00663370((P_00A21A58 *)(int)&local_10o, (P_00A21A58 *)(int)&local_10o);
                func_00661763((S_005D2B8F_C *)(int)local_68i, (P_00A21A58 *)(int)&local_10o, (S_00661763_10 *)(int)&local_10o);
                local_3Ci = (local_38f >> 1) + rand() % local_38f;
                local_40i->f04 = local_48j->f04 + (local_3Ci * local_10o >> 12);
                local_40i->f06 = 0xffb0;
                local_40i->f08 = local_48j->f08 + (local_3Ci * local_8i >> 12);
                local_3Ci = rand() % 160 + 100;
                local_40i->f0C = local_3Ci * local_34g >> 12;
                local_40i->f0E = 0;
                local_40i->f10 = local_3Ci * local_2Ch >> 12;
                local_3Ci = rand() % 0xc00 + 0xa00;
                local_40i->f14 = local_20p * local_3Ci >> 12;
            }
        }
        if (local_48j->f02 >= 0 && local_48j->f02 <= 2) {
            local_20p = 0xddd;
            local_24c = D_00B38BEC;
            local_44g = (S_004EC76C_m44 *)(func_005BEBC0((int)func_004EB9C3) * 32 + (int)&D_00BECDC8[0].f00);
            local_44g->f0C = 11;
            local_44g->f14 = local_24c;
            local_18a[0] = 0;
            local_18a[1] = D_00BD2828[D_00B3A7D0].f160;
            local_14n = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_18a, (S_00663133_8 *)(int)local_68i);
            for (local_1Cc = 0; local_1Cc < 11; local_1Cc++) {
                local_34g = rand() % 0x1000 - 0x800;
                local_30d = rand() % 0x1000 - 0x800;
                local_2Ch = -(rand() % 0x800 + 0x800);
                func_00663370((P_00A21A58 *)(int)&local_34g, (P_00A21A58 *)(int)&local_34g);
                func_00661763((S_005D2B8F_C *)(int)local_68i, (P_00A21A58 *)(int)&local_34g, (S_00661763_10 *)(int)&local_34g);
                D_00B38BF0[local_24c].f00 = 0;
                local_3Ci = rand() % 260;
                D_00B38BF0[local_24c].f04 = local_48j->f04 + (local_3Ci * local_34g >> 12);
                D_00B38BF0[local_24c].f06 = local_48j->f06 + (local_3Ci * local_30d >> 12);
                D_00B38BF0[local_24c].f08 = local_48j->f08 + (local_3Ci * local_2Ch >> 12);
                local_3Ci = rand() % 120 + 290;
                D_00B38BF0[local_24c].f0C = local_3Ci * local_34g >> 12;
                D_00B38BF0[local_24c].f0E = local_3Ci * local_30d >> 12;
                D_00B38BF0[local_24c].f10 = local_3Ci * local_2Ch >> 12;
                local_3Ci = rand() % 0xc00 + 0xc00;
                D_00B38BF0[local_24c].f16 = local_20p * local_3Ci >> 12;
                local_24c++;
                if (local_24c >= 222) {
                    local_24c = 0;
                }
            }
            D_00B38BEC = local_24c;
        }
        if (local_48j->f02 >= 14) {
            local_48j->f00 = 0xffff;
        }
        local_48j->f02++;
    }
}

/* @draft 0x004ECBD6 ff7 func_004ECBD6 */
void func_004ECBD6(void)
{
    int local_88i[4];
    int local_78f[2];
    int local_70h[2];
    S_004ECBD6_m68 *local_68f;
    int unused_64o[7];
    s16 local_48d[2];
    s16 local_44b;
    int local_40p[12];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_68f = (S_004ECBD6_m68 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00831530 = func_00688985(0, D_00B3A7D4);
    D_00831534 = func_00688945(0, D_00B3A7D4);
    D_0083153C = local_68f->f02;
    local_48d[0] = 0x400;
    local_48d[1] = 0;
    local_44b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_48d, (S_00663133_8 *)(int)local_88i);
    *(int *)((char *)local_78f + 2) = local_68f->f04;
    *(int *)((char *)local_78f + 6) = local_68f->f06;
    *(int *)((char *)local_70h + 2) = local_68f->f08;
    local_48d[0] = 0;
    local_48d[1] = D_00BD2828[D_00B3A7D0].f160;
    local_44b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_48d, (S_00663133_8 *)(int)local_40p);
    func_00661BF4((S_005D2B8F_C *)(int)local_40p, (S_00660E0B_8 *)(int)local_88i);
    local_8h = local_68f->f14;
    local_10a = local_8h;
    local_Cj = local_10a * 2;
    func_00662E50((S_005D2B8F_C *)(int)local_88i, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_88i, (S_00660E0B_8 *)(int)local_88i);
    func_00663133((S_00663133_8 *)(int)local_88i);
    func_006631C7((S_00660E0B_8 *)(int)local_88i);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00831530, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_68f->f02 >= 7) {
        local_68f->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_68f->f04 += local_68f->f0C;
        local_68f->f08 += local_68f->f10;
        local_68f->f0C -= local_68f->f0C >> 4;
        local_68f->f10 -= local_68f->f10 >> 4;
        local_68f->f02++;
    }
}
