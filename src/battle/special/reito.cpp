#include "game.h"

/* @draft 0x0052D820 ff7 func_0052D820 */
void func_0052D820(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B50148) {
        local_E4o = 15;
        local_4i = (S_00428FFC_mC *)D_00895D58;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/REITO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B50148, local_18e);
    }
}

/* @draft 0x0052D8B0 ff7 func_0052D8B0 */
void func_0052D8B0(int arg0, int arg1)
{
    *(Block1636 *)&D_00895E88 = *(Block1636 *)D_008964F0;
    func_0052D820();
    D_00B4FC38 = 0;
    func_0052D8E8(arg0, arg1);
}

/* @draft 0x0052D8E8 ff7 func_0052D8E8 */
void func_0052D8E8(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_0052DA9C);
    func_00430CA2(101, arg1, 0);
    func_0052D941();
    D_00BF7579 = 0;
    D_00BF7578 = D_00BF7579;
    D_00BF757A = 64;
    func_005BFBD5(0xc00, 10);
}

/* @draft 0x0052D941 ff7 func_0052D941 */
void func_0052D941(void)
{
    s16 local_1Ck;
    s16 local_18f;
    s16 *local_14d;
    s16 local_10c;
    int local_Ch;
    s16 local_8g;
    S_0052D941_m4 *local_4i;

    for (local_18f = 0; local_18f < 80; local_18f++) {
        D_00B4FB38[local_18f] = 0;
        D_00B4FC40[local_18f].f04 = 0;
        D_00B4FC40[local_18f].f02 = 0;
        D_00B4FC40[local_18f].f00 = 0;
    }
    local_Ch = (int)D_00895E8C;
    local_14d = (s16 *)(local_Ch + D_00895E88);
    local_14d += 2;
    for (local_18f = 0; local_18f < 80; local_18f++) {
        local_10c = 0x8000;
        for (local_1Ck = 0; local_1Ck < 80; local_1Ck++) {
            if (!D_00B4FB38[local_1Ck]) {
                local_4i = (S_0052D941_m4 *)(local_Ch + local_14d[local_1Ck * 8]);
                if (local_4i->f02 > local_10c) {
                    local_10c = local_4i->f02;
                    local_8g = local_1Ck;
                }
            }
        }
        D_00B50048[local_18f] = local_8g;
        D_00B4FB38[local_8g] = 1;
    }
    for (local_18f = 0; local_18f < 80; local_18f++) {
        D_00B4FB38[local_18f] = 0;
    }
}

/* @draft 0x0052DA9C ff7 func_0052DA9C */
void func_0052DA9C(int arg0, int arg1)
{
    S_0052DA9C_mC *local_Cb;
    s16 local_8[2];
    s16 local_4i;

    local_Cb = (S_0052DA9C_mC *)(func_005BEBC0((int)func_0052DB7C) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f31, (P_00BADF18 *)((int)local_Cb + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_Cb + 12));
    local_Cb->f1C = arg0;
    local_8[0] = (local_Cb->f0C - local_Cb->f04) / 8;
    local_8[1] = (local_Cb->f0E - local_Cb->f06) / 8;
    local_4i = (local_Cb->f10 - local_Cb->f08) / 8;
    func_005D2B8F((P_00A76A1C *)(int)local_8, (S_005D2B8F_C *)D_00B4FB18);
}

/* @draft 0x0052DB7C ff7 func_0052DB7C */
void func_0052DB7C(void)
{
    int unused_54d[2];
    int local_4Cj;
    s16 local_48h[2];
    s16 local_44e;
    int unused_40o[8];
    S_0052DB7C_m20 *local_20e;
    int unused_1Ca;
    s16 local_18c;
    s16 local_14a[2];
    s16 local_10n;
    S_0052DB7C_mC *local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    local_Cj = (S_0052DB7C_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (!local_Cj->f02) {
        local_48h[0] = 0;
        local_48h[1] = 0;
        local_44e = 200;
        D_00B4FB2A = local_Cj->f04;
        D_00B4FB2E = local_Cj->f06;
        D_00B4FB32 = local_Cj->f08;
        func_00663133((S_00663133_8 *)D_00B4FB18);
        func_006631C7((S_00660E0B_8 *)D_00B4FB18);
        func_00662A63((P_009E5084 *)(int)local_48h, (S_00662A63_C *)((int)local_Cj + 4), (int *)(int)&local_4Cj);
        local_20e = (S_0052DB7C_m20 *)(func_005BEBC0((int)func_0052DF96) * 32 + (int)&D_00BECDC8[0].f00);
        local_20e->f04 = local_Cj->f04;
        local_20e->f06 = local_Cj->f06;
        local_20e->f08 = local_Cj->f08;
    }
    if (local_Cj->f02 < 15) {
        D_00B4FB2A = local_Cj->f04;
        D_00B4FB2E = local_Cj->f06;
        D_00B4FB32 = local_Cj->f08;
        func_00663133((S_00663133_8 *)D_00B4FB18);
        func_006631C7((S_00660E0B_8 *)D_00B4FB18);
        local_14a[0] = (local_Cj->f0C - local_Cj->f04) / 8;
        local_14a[1] = (local_Cj->f0E - local_Cj->f06) / 8;
        local_10n = (local_Cj->f10 - local_Cj->f08) / 8;
        for (local_18c = 0; local_18c < 3; local_18c++) {
            local_20e = (S_0052DB7C_m20 *)(func_005BEBC0((int)func_0052EF87) * 32 + (int)&D_00BECDC8[0].f00);
            local_8h[0] = func_00661FBD(local_Cj->f02 * 512 + local_18c * 0x555) * 80 >> 12;
            local_8h[1] = func_00661FF8(local_Cj->f02 * 512 + local_18c * 0x555) * 80 >> 12;
            local_4i = rand() % 100 - 50;
            func_00662A63((P_009E5084 *)(int)local_8h, (S_00662A63_C *)((int)local_20e + 4), (int *)(int)&local_4Cj);
            local_20e->f0C = local_14a[0];
            local_20e->f0E = local_14a[1];
            local_20e->f10 = local_10n;
        }
    }
    if (local_Cj->f02 > 8 && local_Cj->f02 < 18) {
        local_20e = (S_0052DB7C_m20 *)(func_005BEBC0((int)func_0052E0D0) * 32 + (int)&D_00BECDC8[0].f00);
        local_20e->f04 = local_Cj->f0C + rand() % 800 + (-400);
        local_20e->f06 = local_Cj->f0E + rand() % 800 + (-400);
        local_20e->f08 = local_Cj->f10 + rand() % 800 + (-400);
    }
    if (local_Cj->f02 == 13) {
        local_20e = (S_0052DB7C_m20 *)(func_005BEBC0((int)func_0052E1A1) * 32 + (int)&D_00BECDC8[0].f00);
        local_20e->f04 = local_Cj->f0C;
        local_20e->f06 = local_Cj->f0E;
        local_20e->f08 = local_Cj->f10;
        local_20e = (S_0052DB7C_m20 *)(func_005BEBC0((int)func_0052EB58) * 32 + (int)&D_00BECDC8[0].f00);
        local_20e->f04 = local_Cj->f0C;
        local_20e->f06 = local_Cj->f0E - 0x578;
        local_20e->f08 = local_Cj->f10;
        func_00430CA2(391, local_Cj->f1C, 0);
    }
    if (local_Cj->f02 == 65) {
        func_005C00C8(local_Cj->f1C);
    }
    local_Cj->f02++;
    if (local_Cj->f02 == 70) {
        func_005BFBD5(0, 10);
        local_Cj->f00 = 0xffff;
    }
}

/* @draft 0x0052DF96 ff7 func_0052DF96 */
void func_0052DF96(void)
{
    int local_24i[4];
    int local_14e[2];
    int local_Ch[2];
    S_0052DF96_m4 *local_4i;

    local_4i = (S_0052DF96_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00896B58 = func_00688985(12, D_00B50148);
    D_00896B5C = func_00688945(12, D_00B50148);
    func_00662598((P_009E5084 *)D_00896B68, (S_005D2B8F_C *)(int)local_24i);
    func_00661AF5((S_005D2B8F_C *)D_00B4FB18, (S_005D2B8F_C *)(int)local_24i, (S_00663133_8 *)(int)local_24i);
    func_00662E50((S_005D2B8F_C *)(int)local_24i, (P_00A97BB4 *)D_00896B70);
    *(int *)((char *)local_14e + 2) = local_4i->f04;
    *(int *)((char *)local_14e + 6) = local_4i->f06;
    *(int *)((char *)local_Ch + 2) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_24i, (S_00660E0B_8 *)(int)local_24i);
    func_00663133((S_00663133_8 *)(int)local_24i);
    func_006631C7((S_00660E0B_8 *)(int)local_24i);
    D_00896B64 = local_4i->f02 % D_00896B58->f00->f04;
    D_00B50044 = func_005D1F6B((S_005D1F6B_8 *)&D_00896B58, D_00BD27D8 + 112, 12, D_00B50044);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052E0D0 ff7 func_0052E0D0 */
void func_0052E0D0(void)
{
    S_0052E0D0_m4 *local_4i;

    local_4i = (S_0052E0D0_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00896B90 = func_00688985(10, D_00B50148);
    D_00896B94 = func_00688945(10, D_00B50148);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_00896B9C = local_4i->f02;
    D_00B50044 = func_005D1F6B((S_005D1F6B_8 *)&D_00896B90, D_00BD27D8 + 112, 12, D_00B50044);
    if (!D_00DB2454 && D_00896B90) {
        local_4i->f02++;
        if (local_4i->f02 == D_00896B90->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052E1A1 ff7 func_0052E1A1 */
void func_0052E1A1(void)
{
    int local_54j[8];
    int local_34i[4];
    int local_24g[2];
    int local_1Ch[2];
    int unused_14n;
    s16 local_10;
    s16 *local_Ci;
    S_0052E1A1_m8 *local_8h;
    int local_4i;

    local_8h = (S_0052E1A1_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_00B50150, (S_005D2B8F_C *)(int)local_34i);
    func_00662E50((S_005D2B8F_C *)(int)local_34i, (P_00A97BB4 *)D_00896BA0);
    *(int *)((char *)local_24g + 2) = local_8h->f04;
    *(int *)((char *)local_24g + 6) = local_8h->f06;
    *(int *)((char *)local_1Ch + 2) = local_8h->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34i, (S_00660E0B_8 *)(int)local_34i);
    func_00662E1F(0, 0, 0);
    if (local_8h->f02 < 30) {
        func_00663133((S_00663133_8 *)(int)local_34i);
        func_006631C7((S_00660E0B_8 *)(int)local_34i);
        D_00896BB0 = func_00688905(D_00896BD0[local_8h->f02 < 16 ? local_8h->f02 >> 1 : 7], D_00B50148);
        D_00B50044 = func_005D1B14((S_005D1B14_8 *)&D_00896BB0, D_00BD27D8 + 112, 12, D_00B50044);
    } else {
        func_00662598((P_009E5084 *)D_00B50150, (S_005D2B8F_C *)(int)local_54j);
        D_00896BC0 = (int)&D_00895E88;
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(13, D_00B50148));
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(14, D_00B50148));
        D_00B50044 = func_0052E472((S_0052E472_8 *)&D_00896BC0, D_00BD27D8 + 112, 12, (int)D_00B50044, (S_0052E472_18 *)&D_00B4FC40[0].f00, (S_005D2B8F_C *)(int)local_34i, (S_005D2B8F_C *)(int)local_54j);
    }
    if (D_00DB2454) {
    } else {
        if (local_8h->f02 >= 30) {
            if (D_00B4FC38 != 80) {
                for (local_10 = 0; local_10 < 4; local_10++, D_00B4FC38++) {
                    D_00B4FB38[D_00B50048[D_00B4FC38]] = 1;
                }
            }
            local_4i = (int)D_00895E8C;
            local_Ci = (s16 *)(local_4i + D_00895E88);
            local_Ci += 2;
            for (local_10 = 0; local_10 < 80; local_10++) {
                if (D_00B4FB38[local_10] == 1) {
                    D_00B4FC40[local_10].f02 += 20;
                    if (local_Ci[local_10 * 8 + 3]) {
                        local_Ci[local_10 * 8 + 3] -= 16;
                    }
                }
            }
        }
        local_8h->f02++;
        if (local_8h->f02 == 60) {
            local_8h->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052E472 ff7 func_0052E472 */
S_0044246C_m50 *func_0052E472(S_0052E472_8 *arg0, int arg1, int arg2, int arg3, S_0052E472_18 *arg4, S_005D2B8F_C *arg5, S_005D2B8F_C *arg6)
{
    int local_4Cl;
    S_00663133_8 *local_48j;
    int unused_44c;
    S_0052E472_m40 *local_40i;
    int local_3Ci;
    P_00A9D7E0 *local_38f;
    S_0052E472_m34 *local_34;
    s16 local_30e;
    int local_2Ch[2];
    S_0052E472_m40 *local_24b;
    int unused_20m;
    int local_1Cc;
    S_0052E472_m18 *local_18a;
    int local_14n;
    s16 local_10o;
    S_0052E472_mC *local_Ck;
    int unused_8l;
    S_0052E472_m4 *local_4i;

    local_38f = (P_00A9D7E0 *)func_00660AC0(192);
    local_48j = (S_00663133_8 *)((int)local_38f + 40);
    local_14n = (int)arg0->f00 + 4;
    local_34 = (S_0052E472_m34 *)(local_14n + *arg0->f00);
    local_40i = (S_0052E472_m40 *)func_00666D07();
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 2;
    local_10o = local_34->f00 & 0x19f | arg0->f0C;
    *(int *)&local_34 += 2;
    local_4i = (S_0052E472_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0052E472_mC *)(local_14n + local_34->f02);
    local_18a = (S_0052E472_m18 *)(local_14n + local_34->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        local_38f->f20 = (local_4i->f00 + local_Ck->f00 + local_18a->f00) / 3;
        local_38f->f22 = (local_4i->f02 + local_Ck->f02 + local_18a->f02) / 3;
        local_38f->f24 = (local_4i->f04 + local_Ck->f04 + local_18a->f04) / 3;
        local_38f->f00 = local_4i->f00 - local_38f->f20;
        local_38f->f02 = local_4i->f02 - local_38f->f22;
        local_38f->f04 = local_4i->f04 - local_38f->f24;
        local_38f->f08 = local_Ck->f00 - local_38f->f20;
        local_38f->f0A = local_Ck->f02 - local_38f->f22;
        local_38f->f0C = local_Ck->f04 - local_38f->f24;
        local_38f->f10 = local_18a->f00 - local_38f->f20;
        local_38f->f12 = local_18a->f02 - local_38f->f22;
        local_38f->f14 = local_18a->f04 - local_38f->f24;
        arg6->f12 = local_38f->f20 + arg4->f00;
        arg6->f16 = local_38f->f22 + arg4->f02;
        arg6->f1A = local_38f->f24 + arg4->f04;
        arg4++;
        func_00661945(arg5, (char *)arg6, (S_00660E0B_8 *)local_48j);
        func_00663133(local_48j);
        func_006631C7((S_00660E0B_8 *)local_48j);
        func_00666D40();
        func_0066749B(local_38f, (P_00A488B4 *)((int)local_38f + 8), (P_00A488B4 *)((int)local_38f + 16));
        func_006674CD();
        local_4i = (S_0052E472_m4 *)(local_14n + local_34->f10);
        local_Ck = (S_0052E472_mC *)(local_14n + local_34->f12);
        local_18a = (S_0052E472_m18 *)(local_14n + local_34->f14);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_40i->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_4Cl);
            local_40i->f0C = local_34->f08;
            local_40i->f14 = local_34->f0C;
            local_40i->f1C = local_34->f0E;
            local_40i->f16 = local_10o;
            if (arg0->f04 & 0x80) {
                local_30e = local_34->f06 & 0xff;
                local_40i->f04 = local_30e << 16 | 0x24000000 | local_30e * 256 | local_30e;
            } else {
                local_30e = arg0->f0A;
                local_40i->f04 = local_30e << 16 | 0x24000000 | local_30e * 256 | local_30e;
            }
            *(u8 *)((char *)local_40i + 7) |= arg0->f04 & 8 ? 2 : 0;
            func_00669EEE((S_00669EEE_m64 *)local_40i);
        }
        *(int *)&local_34 += 16;
    }
    *(int *)&local_34 += 4;
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 4;
    local_24b = local_40i;
    local_4i = (S_0052E472_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0052E472_mC *)(local_14n + local_34->f02);
    local_18a = (S_0052E472_m18 *)(local_14n + local_34->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        local_38f->f20 = (local_4i->f00 + local_Ck->f00 + local_18a->f00) / 3;
        local_38f->f22 = (local_4i->f02 + local_Ck->f02 + local_18a->f02) / 3;
        local_38f->f24 = (local_4i->f04 + local_Ck->f04 + local_18a->f04) / 3;
        local_38f->f00 = local_4i->f00 - local_38f->f20;
        local_38f->f02 = local_4i->f02 - local_38f->f22;
        local_38f->f04 = local_4i->f04 - local_38f->f24;
        local_38f->f08 = local_Ck->f00 - local_38f->f20;
        local_38f->f0A = local_Ck->f02 - local_38f->f22;
        local_38f->f0C = local_Ck->f04 - local_38f->f24;
        local_38f->f10 = local_18a->f00 - local_38f->f20;
        local_38f->f12 = local_18a->f02 - local_38f->f22;
        local_38f->f14 = local_18a->f04 - local_38f->f24;
        arg6->f12 = local_38f->f20 + arg4->f00;
        arg6->f16 = local_38f->f22 + arg4->f02;
        arg6->f1A = local_38f->f24 + arg4->f04;
        arg4++;
        func_00661945(arg5, (char *)arg6, (S_00660E0B_8 *)local_48j);
        func_00663133(local_48j);
        func_006631C7((S_00660E0B_8 *)local_48j);
        func_00666D40();
        func_0066749B(local_38f, (P_00A488B4 *)((int)local_38f + 8), (P_00A488B4 *)((int)local_38f + 16));
        func_006674CD();
        local_4i = (S_0052E472_m4 *)(local_14n + local_34->f14);
        local_Ck = (S_0052E472_mC *)(local_14n + local_34->f16);
        local_18a = (S_0052E472_m18 *)(local_14n + local_34->f18);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_24b->f00 = 0x6000000;
            func_0066752E((int *)(int)&local_4Cl);
            func_0066BDE1((S_0066BCF7_8 *)((int)local_34 + 8), (S_0066BCF7_8 *)((int)local_34 + 12), (S_0066BCF7_8 *)((int)local_34 + 16), arg0->f0A, (P_00A76A28 *)((int)local_24b + 4), (P_00A76A28 *)((int)local_24b + 12), (P_00A76A28 *)((int)local_24b + 20));
            *(u8 *)((char *)local_24b + 7) = arg0->f04 & 8 ? 50 : 48;
            func_00669EEE((S_00669EEE_m64 *)local_24b);
        }
        *(int *)&local_34 += 20;
    }
    return (S_0044246C_m50 *)local_24b;
}

/* @draft 0x0052EB58 ff7 func_0052EB58 */
void func_0052EB58(void)
{
    s16 local_78i[2];
    s16 local_74g;
    int local_70h[4];
    int local_60e[2];
    int local_58f[2];
    S_0052EB58_m50 *local_50c;
    s16 local_4Cg;
    int unused_48l[3];
    S_0052EB58_m3C *local_3Cc;
    int unused_38j[10];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_3Cc = (S_0052EB58_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00896BF0 = func_00688905(9, D_00B50148);
    local_74g = 0;
    local_78i[0] = local_74g;
    local_78i[1] = local_3Cc->f02 * 256;
    func_00662598((P_009E5084 *)(int)local_78i, (S_005D2B8F_C *)(int)local_70h);
    local_Cj = 0x3000;
    local_8h = (func_00661FF8(local_3Cc->f02 * 128) << 14) + 0x2000 >> 12;
    local_10n = local_8h;
    func_00662E50((S_005D2B8F_C *)(int)local_70h, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_60e + 2) = local_3Cc->f04;
    *(int *)((char *)local_60e + 6) = local_3Cc->f06;
    *(int *)((char *)local_58f + 2) = local_3Cc->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70h, (S_00660E0B_8 *)(int)local_70h);
    func_00663133((S_00663133_8 *)(int)local_70h);
    func_006631C7((S_00660E0B_8 *)(int)local_70h);
    D_00B50044 = func_005D1B14((S_005D1B14_8 *)&D_00896BF0, D_00BD27D8 + 112, 12, D_00B50044);
    local_74g = 0;
    local_78i[0] = local_74g;
    local_78i[1] = -local_3Cc->f02 * 256;
    func_00662598((P_009E5084 *)(int)local_78i, (S_005D2B8F_C *)(int)local_70h);
    local_8h = func_00661FF8(local_3Cc->f02 * 128) * 0x3000 + 0x2000 >> 12;
    local_10n = local_8h;
    func_00662E50((S_005D2B8F_C *)(int)local_70h, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_60e + 2) = local_3Cc->f04;
    *(int *)((char *)local_60e + 6) = local_3Cc->f06;
    *(int *)((char *)local_58f + 2) = local_3Cc->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70h, (S_00660E0B_8 *)(int)local_70h);
    func_00663133((S_00663133_8 *)(int)local_70h);
    func_006631C7((S_00660E0B_8 *)(int)local_70h);
    D_00B50044 = func_005D1B14((S_005D1B14_8 *)&D_00896BF0, D_00BD27D8 + 112, 12, D_00B50044);
    if (D_00DB2454) {
    } else {
        local_3Cc->f06 += 190;
        for (local_4Cg = 0; local_4Cg < 3; local_4Cg++) {
            local_50c = (S_0052EB58_m50 *)(func_005BEBC0((int)func_0052EE32) * 32 + (int)&D_00BECDC8[0].f00);
            local_50c->f04 = local_3Cc->f04;
            local_50c->f08 = local_3Cc->f08;
            local_50c->f06 = local_3Cc->f06;
            local_50c->f18 = rand() % 0x1000;
            local_50c->f1A = func_00661FF8(local_3Cc->f02 * 128) * 800 + 400 >> 12;
        }
        local_3Cc->f02++;
        if (local_3Cc->f02 == 15) {
            local_3Cc->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052EE32 ff7 func_0052EE32 */
void func_0052EE32(void)
{
    s16 local_Cb[2];
    s16 local_8;
    S_0052EE32_m4 *local_4i;

    local_4i = (S_0052EE32_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00896B80 = func_00688985(11, D_00B50148);
    D_00896B84 = func_00428470(1, D_0099F688);
    local_Cb[0] = local_4i->f04 + (func_00661FBD(local_4i->f18) * local_4i->f1A >> 12);
    local_8 = local_4i->f08 + (func_00661FF8(local_4i->f18) * local_4i->f1A >> 12);
    local_Cb[1] = local_4i->f06;
    func_005D2AB4((P_009E5084 *)(int)local_Cb, 0x2000, 0);
    D_00896B8C = local_4i->f02;
    D_00B50044 = func_005D1F6B((S_005D1F6B_8 *)&D_00896B80, D_00BD27D8 + 112, 12, D_00B50044);
    if (!D_00DB2454) {
        local_4i->f06 -= 50;
        local_4i->f18 += 256;
        if (D_00896B80) {
            local_4i->f02++;
            if (local_4i->f02 == D_00896B80->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0052EF87 ff7 func_0052EF87 */
void func_0052EF87(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_0052EF87_m24 *local_24o;
    int unused_20g[8];

    local_24o = (S_0052EF87_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00896C10 = func_00688905(0, D_00B50148);
    func_0066239E((P_00B3F1F0 *)D_00896C20, (S_00663133_8 *)(int)local_54g);
    func_00661AF5((S_005D2B8F_C *)D_00B4FB18, (S_005D2B8F_C *)(int)local_54g, (S_00663133_8 *)(int)local_54g);
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)D_00896C00);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_54g);
    func_00663133((S_00663133_8 *)(int)local_54g);
    func_006631C7((S_00660E0B_8 *)(int)local_54g);
    func_00662E1F(0, 0, 0);
    D_00B50044 = func_005D1B14((S_005D1B14_8 *)&D_00896C10, D_00BD27D8 + 112, 12, D_00B50044);
    if (D_00DB2454) {
    } else {
        local_24o->f04 += local_24o->f0C;
        local_24o->f06 += local_24o->f0E;
        local_24o->f08 += local_24o->f10;
        local_24o->f02++;
        if (local_24o->f02 == 7) {
            local_24o->f00 = 0xffff;
        }
    }
}
