#include "game.h"

/* @draft 0x004E14F0 ff7 func_004E14F0 */
void func_004E14F0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B38BC4) {
        local_E4o = 16;
        local_4i = (S_00428FFC_mC *)"9*";
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit2/tifa1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B38BC4, local_18e);
    }
}

/* @draft 0x004E1580 ff7 func_004E1580 */
int func_004E1580(int arg0, int arg1)
{
    func_004E1B2C(arg0, arg1);
    return 0;
}

/* @draft 0x004E1597 ff7 func_004E1597 */
void func_004E1597(int arg0, int arg1)
{
    func_004E1CA2(arg0, arg1, 1);
}

/* @draft 0x004E15AE ff7 func_004E15AE */
void func_004E15AE(int arg0, int arg1)
{
    func_004E1CA2(arg0, arg1, 2);
}

/* @draft 0x004E15C5 ff7 func_004E15C5 */
void func_004E15C5(int arg0, int arg1)
{
    func_004E1CA2(arg0, arg1, 3);
}

/* @draft 0x004E15DC ff7 func_004E15DC */
void func_004E15DC(int arg0, int arg1)
{
    func_004E1CA2(arg0, arg1, 4);
}

/* @draft 0x004E15F3 ff7 func_004E15F3 */
void func_004E15F3(int arg0, int arg1)
{
    func_004E1CA2(arg0, arg1, 5);
}

/* @draft 0x004E160A ff7 func_004E160A */
void func_004E160A(int arg0, int arg1)
{
    func_004E1CA2(arg0, arg1, 6);
}

/* @draft 0x004E1621 ff7 func_004E1621 */
void func_004E1621(int arg0, int arg1)
{
    func_004E1CA2(arg0, arg1, 7);
}

/* @draft 0x004E1638 ff7 func_004E1638 */
void func_004E1638(void)
{
    D_00B37D00[0] = 0;
    D_00B38BB8[0] = D_00B37D00[0];
    D_00B37D04 = D_00B38BB8[0];
    D_00B38BBC = D_00B37D04;
    D_00B38BC0 = D_00B38BBC;
}

/* @draft 0x004E1673 ff7 func_004E1673 */
void func_004E1673(int arg0, S_004E16F4_C *arg1)
{
    *(s16 *)((char *)D_00B37D48 + arg0 * 160 + D_00B38BB8[arg0] * 8) = arg1->f00;
    *(s16 *)((char *)D_00B37D48 + arg0 * 160 + D_00B38BB8[arg0] * 8 + 2) = arg1->f02;
    *(s16 *)((char *)D_00B37D48 + arg0 * 160 + D_00B38BB8[arg0] * 8 + 4) = arg1->f04;
    D_00B38BB8[arg0]++;
}

/* @draft 0x004E16F4 ff7 func_004E16F4 */
void func_004E16F4(int arg0, S_004E16F4_C *arg1)
{
    *(s16 *)((char *)D_00B37E88 + arg0 * 480 + D_00B37D00[arg0] * 8) = arg1->f00;
    *(s16 *)((char *)D_00B37E88 + arg0 * 480 + D_00B37D00[arg0] * 8 + 2) = arg1->f02;
    *(s16 *)((char *)D_00B37E88 + arg0 * 480 + D_00B37D00[arg0] * 8 + 4) = arg1->f04;
    D_00B37D00[arg0]++;
}

/* @draft 0x004E1775 ff7 func_004E1775 */
void func_004E1775(int arg0, S_004E16F4_C *arg1, S_004E1775_10 *arg2, int arg3)
{
    S_004E1775_mA4 *local_A4b;
    int local_A0c[10];
    int local_78i;
    int local_74g;
    int local_70h;
    int unused_6Ce;
    s16 local_68e[2];
    s16 local_64e;
    int unused_60p;
    int local_5Cf;
    int local_58c;
    int unused_54n[2];
    int local_4Cg;
    int local_48a;
    int local_44b;
    int unused_40l;
    int local_3Cc;
    int local_38p;
    int local_34a;
    int local_30n;
    int unused_2Cm;
    int local_28o[5];
    int local_14;
    int local_10l;
    int local_Cl;
    int unused_8l[2];

    if (!D_00B38BB8[arg0]) {
        func_004E1673(arg0, arg1);
    } else {
        func_004E16F4(arg0, (S_004E16F4_C *)((int)D_00B37D40 + arg0 * 160 + D_00B38BB8[arg0] * 8));
        local_A4b = (S_004E1775_mA4 *)((int)D_00B37D40 + arg0 * 160 + D_00B38BB8[arg0] * 8);
        local_38p = local_A4b->f00 - arg2->f00;
        local_34a = local_A4b->f02 - arg2->f02;
        local_30n = local_A4b->f04 - arg2->f04;
        local_3Cc = func_00663370((P_00A21A58 *)(int)&local_38p, (P_00A21A58 *)(int)&local_38p);
        local_3Cc = func_006631F6(local_3Cc);
        local_78i = arg1->f00 - arg2->f00;
        local_74g = arg1->f02 - arg2->f02;
        local_70h = arg1->f04 - arg2->f04;
        local_58c = func_00663370((P_00A21A58 *)(int)&local_78i, (P_00A21A58 *)(int)&local_78i);
        local_58c = func_006631F6(local_58c);
        local_Cl = func_005D31B0((P_00A97BB4 *)(int)&local_38p, (P_00A97BB4 *)(int)&local_78i, (P_00A21A58 *)(int)local_28o);
        local_10l = local_Cl / arg3;
        if (local_10l > 1) {
            if (local_10l > 3) {
                local_10l--;
            }
            local_5Cf = (local_58c - local_3Cc) / local_10l;
            for (local_14 = 1; local_14 < local_10l; local_14++) {
                local_3Cc += local_5Cf;
                func_005D3261(local_14 * arg3, (S_005D3261_C *)(int)local_A0c, (S_005D3261_10 *)(int)local_28o);
                func_00661763((S_005D2B8F_C *)(int)local_A0c, (P_00A21A58 *)(int)&local_38p, (S_00661763_10 *)(int)&local_4Cg);
                local_68e[0] = (local_3Cc * local_4Cg >> 12) + arg2->f00;
                local_68e[1] = (local_3Cc * local_48a >> 12) + arg2->f02;
                local_64e = (local_3Cc * local_44b >> 12) + arg2->f04;
                func_004E16F4(arg0, (S_004E16F4_C *)(int)local_68e);
            }
        }
        func_004E16F4(arg0, arg1);
        func_004E1673(arg0, arg1);
    }
}

/* @draft 0x004E19BF ff7 func_004E19BF */
void func_004E19BF(void)
{
    int local_60j;
    int local_5Ck[9];
    int local_38f;
    int local_34e;
    int unused_30n[8];
    S_004E19BF_m10 *local_10;
    int unused_Ca;
    int local_8h;
    int unused_4m;

    local_38f = 256 / (D_00B37D00[0] - D_00B38BC0);
    local_10 = (S_004E19BF_m10 *)func_00666D07();
    local_8h = 0;
    for (local_34e = D_00B38BC0; local_34e < D_00B37D00[0] - 1; local_34e++) {
        func_0066749B((P_00A9D7E0 *)((int)&D_00B37E88[0].f00 + local_34e * 8), (P_00A488B4 *)((int)D_00B37E90 + local_34e * 8), (P_00A488B4 *)((int)D_00B38068 + local_34e * 8));
        func_006674CD();
        func_0066750E((int *)(int)&local_60j);
        if (!(local_60j & 0x60000)) {
            func_006674EE((S_006670D7_8 *)((int)D_00B38070 + local_34e * 8));
            func_006674FB();
            func_0066752E((int *)(int)local_5Ck);
            local_10->f07 = 58;
            local_10->f00 = 0x8000000;
            local_10->f04 = local_8h;
            local_10->f14 = 0;
            local_10->f0C = local_8h + local_38f;
            local_10->f1C = 0;
            local_10->f05 = local_8h;
            local_10->f15 = 0;
            local_10->f0D = local_8h + local_38f;
            local_10->f1D = 0;
            local_10->f06 = local_8h;
            local_10->f16 = local_8h;
            local_10->f0E = local_8h + local_38f;
            local_10->f1E = local_8h + local_38f;
            local_8h += local_38f;
            local_10->f07 |= 2;
            func_00669EEE((S_00669EEE_m64 *)local_10);
        }
    }
}

/* @draft 0x004E1B2C ff7 func_004E1B2C */
void func_004E1B2C(int arg0, int arg1)
{
    D_00B366C4 = (P_00B366B0 *)D_00B38258;
    D_00B366B0 = D_00B366C4;
    D_00B37BC0 = (int)func_00666D07();
    D_00B366C0 = func_00666D07();
    func_004E14F0();
    func_004E1B95(8, 256);
    func_004E1C1C(32, 512, (S_004E1C1C_10 *)D_00B37AA0);
    func_004E1C1C(32, 384, (S_004E1C1C_10 *)D_00B36DA0);
}

/* @draft 0x004E1B95 ff7 func_004E1B95 */
void func_004E1B95(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_8a = 0x1000 / arg0;
    for (local_4i = 0; local_4i < arg0; local_4i++) {
        D_00B37BC8[local_4i].f00 = arg1 * func_00661FBD(local_8a * local_4i) >> 12;
        D_00B37BC8[local_4i].f02 = arg1 * func_00661FF8(local_8a * local_4i) >> 12;
        D_00B37BC8[local_4i].f04 = 0;
    }
}

/* @draft 0x004E1C1C ff7 func_004E1C1C */
void func_004E1C1C(int arg0, int arg1, S_004E1C1C_10 *arg2)
{
    int local_8a;
    int local_4i;

    local_8a = 0x1000 / arg0;
    for (local_4i = 0; local_4i < arg0; local_4i++) {
        arg2[local_4i].f00 = arg1 * func_00661FBD(local_8a * local_4i) >> 12;
        arg2[local_4i].f02 = arg1 * func_00661FF8(local_8a * local_4i) >> 12;
        arg2[local_4i].f04 = 0;
    }
}

/* @draft 0x004E1CA2 ff7 func_004E1CA2 */
void func_004E1CA2(int arg0, int arg1, int arg2)
{
    S_004E1CA2_m4 *local_4i;

    switch (arg2) {
    case 0:
        break;
    case 1:
        local_4i = (S_004E1CA2_m4 *)(func_005BEBC0((int)func_004E1E08) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 2:
        local_4i = (S_004E1CA2_m4 *)(func_005BEBC0((int)func_004E2D63) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 3:
        local_4i = (S_004E1CA2_m4 *)(func_005BEBC0((int)func_004E3F8E) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 4:
        local_4i = (S_004E1CA2_m4 *)(func_005BEBC0((int)func_004E4AAB) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 5:
        local_4i = (S_004E1CA2_m4 *)(func_005BEBC0((int)func_004E58D2) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 6:
        local_4i = (S_004E1CA2_m4 *)(func_005BEBC0((int)func_004E6A27) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 7:
        local_4i = (S_004E1CA2_m4 *)(func_005BEBC0((int)func_004E8160) * 32 + (int)&D_00BECDC8[0].f00);
        D_00BEC99C = 1;
    }
    local_4i->f14 = func_004EA889(arg0);
    local_4i->f16 = arg2;
    local_4i->f18 = 0;
    D_00B37BA8 = arg0;
    D_00B37CC8 = arg1;
    D_00B366C8 = 0;
}

/* @draft 0x004E1E08 ff7 func_004E1E08 */
void func_004E1E08(void)
{
    S_004E1E08_m18 *local_18;
    S_004E1E08_m14 *local_14g;
    int unused_10o;
    int local_Cg;
    S_004E1E08_m8 *local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_18 = (S_004E1E08_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        local_8g = (S_004E1E08_m8 *)func_00660AC0(0);
        if (local_18->f02 == 5 || (local_18->f02 == 9 || local_18->f02 == 12)) {
            local_14g = (S_004E1E08_m14 *)(func_005BEBC0((int)func_004E2427) * 32 + (int)&D_00BECDC8[0].f00);
            local_8g->f34 = 0;
            local_8g->f36 = 0;
            local_8g->f38 = 0xfed4;
            func_004E2361(D_00B37CC8, 32, (P_009E5084 *)((int)local_8g + 52), (P_00BADF18 *)((int)local_14g + 4));
            local_14g->f04 += rand() % 100 - 50;
            local_14g->f06 += rand() % 100 - 50;
            local_14g->f08 += rand() % 100 - 50;
            local_4i = 0x1400;
            if (local_18->f02 == 12) {
                local_Cg = rand() % 0x600 + 0x1000;
            } else {
                local_Cg = rand() % 0x800 + 0xa00;
            }
            local_14g->f0C = local_4i * local_Cg >> 12;
            local_14g->f18 = 2;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_14g + 4)), 347);
        }
        if (local_18->f02 == 1) {
            local_14g = (S_004E1E08_m14 *)(func_005BEBC0((int)func_004E250A) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f18 = D_00B366C8;
            local_14g->f1A = 4;
            D_00B366D0[D_00B366C8].f08 = 0;
            D_00B366D0[D_00B366C8].f04 = 0;
            D_00B366D0[D_00B366C8].f00 = 0;
            D_00B366D0[D_00B366C8].f0C = 5;
            D_00B366C8++;
            if (D_00B366C8 >= 8) {
                D_00B366C8 = 0;
            }
            D_00B366D0[D_00B366C8].f08 = 0;
            D_00B366D0[D_00B366C8].f04 = 0;
            D_00B366D0[D_00B366C8].f00 = 0;
            D_00B366D0[D_00B366C8].f0C = 5;
            D_00B366C8++;
            if (D_00B366C8 >= 8) {
                D_00B366C8 = 0;
            }
            D_00B366D0[D_00B366C8].f08 = 0;
            D_00B366D0[D_00B366C8].f04 = 0;
            D_00B366D0[D_00B366C8].f00 = 0;
            D_00B366D0[D_00B366C8].f0C = 5;
            D_00B366C8++;
            if (D_00B366C8 >= 8) {
                D_00B366C8 = 0;
            }
        }
        if (local_18->f02 == 7) {
            local_14g = (S_004E1E08_m14 *)(func_005BEBC0((int)func_004E250A) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f18 = D_00B366C8;
            local_14g->f1A = 6;
            D_00B366D0[D_00B366C8].f08 = 0;
            D_00B366D0[D_00B366C8].f04 = 0;
            D_00B366D0[D_00B366C8].f00 = 0;
            D_00B366D0[D_00B366C8].f0C = 7;
            D_00B366C8++;
            if (D_00B366C8 >= 8) {
                D_00B366C8 = 0;
            }
            D_00B366D0[D_00B366C8].f08 = 0;
            D_00B366D0[D_00B366C8].f04 = 0;
            D_00B366D0[D_00B366C8].f00 = 0;
            D_00B366D0[D_00B366C8].f0C = 7;
            D_00B366C8++;
            if (D_00B366C8 >= 8) {
                D_00B366C8 = 0;
            }
            D_00B366D0[D_00B366C8].f08 = 0;
            D_00B366D0[D_00B366C8].f04 = 0;
            D_00B366D0[D_00B366C8].f00 = 0;
            D_00B366D0[D_00B366C8].f0C = 7;
            D_00B366C8++;
            if (D_00B366C8 >= 8) {
                D_00B366C8 = 0;
            }
        }
        if (local_18->f02 == 5 || local_18->f02 == 12) {
            func_005BE400(D_00B37CC8);
        }
        if (local_18->f02 == 12) {
            func_005C00C8(local_18->f14);
        }
        if (local_18->f02 >= 20) {
            local_18->f00 = 0xffff;
        }
        local_18->f02++;
    }
}

/* @draft 0x004E2361 ff7 func_004E2361 */
void func_004E2361(int arg0, int arg1, P_009E5084 *arg2, P_00BADF18 *arg3)
{
    int local_68g[8];
    s16 local_48e[2];
    s16 local_44c;
    int local_40c[8];
    int local_20a[4];
    int local_10o[2];
    int local_8i[2];

    func_00429328(arg0, arg1, (S_00663133_8 *)(int)local_20a);
    local_48e[0] = *(int *)((char *)local_10o + 2) - D_00BEE1F2;
    local_48e[1] = *(int *)((char *)local_10o + 6) - D_00BEE1F6;
    local_44c = *(int *)((char *)local_8i + 2) - D_00BEE1FA;
    func_00663251((int)D_00BEE1E0, (S_00663133_8 *)(int)local_40c);
    func_006617FF((S_005D2B8F_C *)(int)local_40c, (P_009E5084 *)(int)local_48e, (P_00BADF18 *)(int)local_48e);
    func_00661AF5((S_005D2B8F_C *)(int)local_40c, (S_005D2B8F_C *)(int)local_20a, (S_00663133_8 *)(int)local_68g);
    func_006617FF((S_005D2B8F_C *)(int)local_68g, arg2, arg3);
    arg3->f00 += local_48e[0];
    arg3->f02 += local_48e[1];
    arg3->f04 += local_44c;
}

/* @draft 0x004E2427 ff7 func_004E2427 */
void func_004E2427(void)
{
    S_004E2427_m4 *local_4i;

    local_4i = (S_004E2427_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008311A8 = func_00688985(0, D_00B38BC4);
    D_008311AC = func_00688945(0, D_00B38BC4);
    D_008311B4 = local_4i->f02 | 0x8000;
    D_008311B6 = local_4i->f18 * 64;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f0C, -(local_4i->f0C >> 3));
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_008311A8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_4i->f02 >= 7) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}

/* @draft 0x004E250A ff7 func_004E250A */
void func_004E250A(void)
{
    S_004E250A_m40 *local_40k;
    int local_3Ck;
    int *local_38h;
    int *local_34f;
    int unused_30a;
    int *local_2Cg;
    int unused_28n;
    int local_24b[2];
    int local_1Cf;
    int local_18p;
    int local_14a;
    S_004E250A_m10 *local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_40k = (S_004E250A_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10n = (S_004E250A_m10 *)func_00660AC0(0);
    local_38h = (int *)(local_40k->f18 * 216 + (int)&D_00B366D0[0].f00);
    local_2Cg = (int *)((local_40k->f18 + 1) * 216 + (int)&D_00B366D0[0].f00);
    local_34f = (int *)((local_40k->f18 + 2) * 216 + (int)&D_00B366D0[0].f00);
    local_18p = local_40k->f18 * 384 + (int)D_00B36EA0;
    local_4i = (local_40k->f18 + 1) * 384 + (int)D_00B36EA0;
    local_8h = (local_40k->f18 + 2) * 384 + (int)D_00B36EA0;
    if (!D_00DB2454 && local_40k->f02 < local_40k->f1A) {
        local_10n->f34 = 0xff56;
        local_10n->f36 = 0;
        local_10n->f38 = 0xffb0;
        func_004E2361(D_00B37CC8, 32, (P_009E5084 *)((int)local_10n + 52), (P_00BADF18 *)(int)local_24b);
        func_004E2C96(local_38h, (P_00A9D7E0 *)(local_18p + *local_38h * 8));
        local_10n->f34 = 0xff92;
        local_10n->f36 = 0xff88;
        local_10n->f38 = 0xffb0;
        func_004E2361(D_00B37CC8, 32, (P_009E5084 *)((int)local_10n + 52), (P_00BADF18 *)(local_4i + *local_38h * 8));
        func_004E2C96(local_2Cg, (P_00A9D7E0 *)(local_4i + *local_2Cg * 8));
        local_10n->f34 = 0xff92;
        local_10n->f36 = 120;
        local_10n->f38 = 0xffb0;
        func_004E2361(D_00B37CC8, 32, (P_009E5084 *)((int)local_10n + 52), (P_00BADF18 *)(local_8h + *local_38h * 8));
        func_004E2C96(local_34f, (P_00A9D7E0 *)(local_8h + *local_34f * 8));
    }
    if (!local_40k->f02) {
        local_40k->f02++;
    } else {
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        local_10n->fB4 = 0x201010;
        local_10n->fBC = 0x60000;
        local_10n->fB8 = 0x60000;
        local_10n->fC4 = (int)D_00785858;
        local_10n->fCC = 0x280202;
        local_10n->fC8 = 0x280202;
        local_Cj = local_38h[1];
        local_3Ck = local_38h[2] - 1;
        func_004E2C2E(local_10n, (P_00A9D7E0 *)local_2Cg[local_Cj + 6], (P_00A488B4 *)local_34f[local_Cj + 6], (P_00A488B4 *)local_38h[local_Cj + 6]);
        for (local_1Cf = 1; local_1Cf <= local_3Ck; local_Cj++, local_1Cf++) {
            if (local_Cj >= local_38h[3]) {
                local_Cj = 0;
            }
            local_14a = local_Cj + 1;
            if (local_14a >= local_38h[3]) {
                local_14a = 0;
            }
            local_10n->f94 = local_10n->f74;
            local_10n->f98 = local_10n->f78;
            local_10n->f9C = local_10n->f7C;
            *(Block16 *)((char *)local_10n + 456) = *(Block16 *)((char *)local_10n + 328);
            *(Block16 *)((char *)local_10n + 472) = *(Block16 *)((char *)local_10n + 344);
            *(Block16 *)((char *)local_10n + 488) = *(Block16 *)((char *)local_10n + 360);
            local_10n->f28 = local_10n->f24;
            local_10n->fC0 = local_10n->fBC;
            local_10n->fD0 = local_10n->fCC;
            func_004E2C2E(local_10n, (P_00A9D7E0 *)local_2Cg[local_14a + 6], (P_00A488B4 *)local_34f[local_14a + 6], (P_00A488B4 *)local_38h[local_14a + 6]);
            func_004E29F1(local_10n, local_1Cf, local_3Ck);
        }
        if (D_00DB2454) {
        } else {
            if (local_40k->f02 >= local_40k->f1A) {
                local_38h[1]++;
                local_2Cg[1]++;
                local_34f[1]++;
                local_38h[2]--;
                local_2Cg[2]--;
                local_34f[2]--;
                if (local_38h[1] >= local_38h[3]) {
                    local_34f[1] = 0;
                    local_2Cg[1] = 0;
                    local_38h[1] = 0;
                }
                if (!local_38h[2]) {
                    local_40k->f00 = 0xffff;
                }
            }
            local_40k->f02++;
        }
    }
}

/* @draft 0x004E29F1 ff7 func_004E29F1 */
void func_004E29F1(S_004E250A_m10 *arg0, int arg1, int arg2)
{
    int local_24k;
    int unused_20c;
    int local_1Cj;
    S_004E29F1_m18 *local_18e;
    S_004E29F1_m14 *local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_1Cj = 0x1000 / arg2 * arg1;
    local_18e = (S_004E29F1_m18 *)((int)arg0 + 180);
    func_00662E1F(local_18e->f00, local_18e->f01, local_18e->f02);
    func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 184), local_1Cj, (P_00A76A28 *)((int)arg0 + 188));
    local_8h = arg0->fBC;
    local_10 = arg0->fC0;
    local_18e = (S_004E29F1_m18 *)((int)arg0 + 196);
    func_00662E1F(local_18e->f00, local_18e->f01, local_18e->f02);
    func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 200), local_1Cj, (P_00A76A28 *)((int)arg0 + 204));
    local_4i = arg0->fCC;
    local_Ci = arg0->fD0;
    local_14b = (S_004E29F1_m14 *)func_00666D07();
    local_24k = arg0->f24 + arg0->f28 >> 1 >> 2;
    local_14b->f04 = local_8h;
    local_14b->f0C = local_4i;
    local_14b->f14 = local_10;
    local_14b->f1C = local_Ci;
    local_14b->f00 = local_14b->f00 & 0xffffff | 0x8000000;
    *(u8 *)((char *)local_14b + 7) = 58;
    func_00666BBB(0, (int)arg0 + 328);
    func_00666BBB(1, (int)arg0 + 360);
    func_00666BBB(2, (int)arg0 + 456);
    func_00666BBB(3, (int)arg0 + 488);
    func_00669EEE((S_00669EEE_m64 *)local_14b);
    local_14b->f04 = local_4i;
    local_14b->f0C = local_8h;
    local_14b->f14 = local_Ci;
    local_14b->f1C = local_10;
    local_14b->f00 = local_14b->f00 & 0xffffff | 0x8000000;
    *(u8 *)((char *)local_14b + 7) = 58;
    func_00666BBB(0, (int)arg0 + 360);
    func_00666BBB(1, (int)arg0 + 344);
    func_00666BBB(2, (int)arg0 + 488);
    func_00666BBB(3, (int)arg0 + 472);
    func_00669EEE((S_00669EEE_m64 *)local_14b);
    D_00B366C0 = (S_00441CD3_m80 *)local_14b;
}

/* @draft 0x004E2C2E ff7 func_004E2C2E */
void func_004E2C2E(S_004E250A_m10 *arg0, P_00A9D7E0 *arg1, P_00A488B4 *arg2, P_00A488B4 *arg3)
{
    func_0066749B(arg1, arg2, arg3);
    func_006674CD();
    func_00666ACA(0, (int)arg0 + 328);
    func_00666ACA(1, (int)arg0 + 344);
    func_00666ACA(2, (int)arg0 + 360);
    func_0066751C((int *)((int)arg0 + 36));
}

/* @draft 0x004E2C96 ff7 func_004E2C96 */
void func_004E2C96(int *arg0, P_00A9D7E0 *arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    arg0[5] = arg0[4];
    arg0[4] = *arg0;
    local_4i = arg0[4];
    local_8e = arg0[1];
    local_Cd = arg0[2];
    local_10i = arg0[3];
    arg0[local_4i + 6] = (int)arg1;
    local_4i++;
    local_Cd++;
    if (local_4i >= local_10i) {
        local_4i = 0;
    }
    if (local_Cd >= local_10i) {
        local_Cd = local_10i;
    }
    if (local_4i == local_8e) {
        local_8e++;
        local_Cd--;
        if (local_8e >= local_10i) {
            local_8e = 0;
        }
    }
    *arg0 = local_4i;
    arg0[1] = local_8e;
    arg0[2] = local_Cd;
    arg0[3] = local_10i;
}

/* @draft 0x004E2D63 ff7 func_004E2D63 */
void func_004E2D63(void)
{
    int local_68i;
    int local_64j[8];
    S_004E2D63_m44 *local_44g;
    S_004E2D63_m40 *local_40i;
    S_004E2D63_m3C *local_3Ci;
    int unused_38p[2];
    int local_30d;
    int local_2Ch;
    int local_28b;
    int unused_24m[2];
    int local_1Cc;
    S_004E2D63_m18 *local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    if (D_00DB2454) {
    } else {
        local_44g = (S_004E2D63_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        local_18a = (S_004E2D63_m18 *)func_00660AC0(0);
        if (local_44g->f02 == 12) {
            func_005D2D70(local_44g->f14, D_00BD2828[local_44g->f14].f2B, (P_00BADF18 *)((int)local_44g + 4));
            local_40i = (S_004E2D63_m40 *)(func_005BEBC0((int)func_004E2427) * 32 + (int)&D_00BECDC8[0].f00);
            local_18a->f34 = 0;
            local_18a->f36 = 0;
            local_18a->f38 = 0;
            func_004E2361(D_00B37CC8, 23, (P_009E5084 *)((int)local_18a + 52), (P_00BADF18 *)((int)local_18a + 60));
            if (local_44g->f06 < local_18a->f3E) {
                local_44g->f06 = local_18a->f3E;
            }
            *(Block8 *)((char *)local_40i + 4) = *(Block8 *)((char *)local_44g + 4);
            local_40i->f04 += rand() % 100 - 50;
            local_40i->f06 += rand() % 100 - 50;
            local_40i->f08 += rand() % 100 - 50;
            local_14n = 0x1400;
            local_1Cc = rand() % 0x800 + 0x1000;
            local_40i->f0C = local_14n * local_1Cc >> 12;
            local_40i->f18 = 1;
            local_68i = func_005C0035((P_009E5084 *)((int)local_44g + 4));
            func_005BFF63(40, local_68i, 293);
            func_005BFF63(41, local_68i, 231);
        }
        if (local_44g->f02 == 12) {
            local_40i = (S_004E2D63_m40 *)(func_005BEBC0((int)func_004E33A6) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_40i + 4) = *(Block8 *)((char *)local_44g + 4);
            local_40i->f0C = 50;
            local_40i->f0E = 140;
            local_40i->f10 = 3;
            local_40i->f12 = 20;
            local_40i->f18 = 8;
            local_40i->f1A = 5;
            for (local_14n = 0; local_14n < 100; local_14n++) {
                D_00B366B0[local_14n].f00 = 0;
            }
        }
        if (local_44g->f02 >= 12 && local_44g->f02 <= 13) {
            *(Block8 *)&D_00B37BA0 = *(Block8 *)((char *)local_44g + 4);
            for (local_14n = 0; local_14n < 8; local_14n++) {
                local_3Ci = (S_004E2D63_m3C *)(func_005BEBC0((int)func_004E39B4) * 32 + (int)&D_00BECDC8[0].f00);
                local_3Ci->f1C = 3;
                local_3Ci->f1E = 0;
                local_30d = rand() % 0x1000 - 0x800;
                local_2Ch = rand() % 0x1000 - 0x800;
                local_28b = rand() % 0x1000 - 0x800;
                func_00663370((P_00A21A58 *)(int)&local_30d, (P_00A21A58 *)(int)&local_30d);
                local_3Ci->f04 = local_30d;
                local_3Ci->f06 = local_2Ch;
                local_3Ci->f08 = local_28b;
                local_3Ci->f0A = rand() % 32 + 16;
                local_3Ci->f16 = rand() % 100 + 400;
                local_3Ci->f14 = local_3Ci->f16;
                local_3Ci->f1A = rand() % 200 + 900;
                local_3Ci->f18 = local_3Ci->f1A;
                local_10o = -local_2Ch - local_28b;
                local_Ck = local_30d - local_28b;
                local_8i = local_30d + local_2Ch;
                func_00663370((P_00A21A58 *)(int)&local_10o, (P_00A21A58 *)(int)&local_10o);
                local_1Cc = rand() % 0x1000;
                func_005D3261(local_1Cc, (S_005D3261_C *)(int)local_64j, (S_005D3261_10 *)(int)&local_30d);
                func_00661763((S_005D2B8F_C *)(int)local_64j, (P_00A21A58 *)(int)&local_10o, (S_00661763_10 *)(int)&local_10o);
                local_3Ci->f0C = local_10o;
                local_3Ci->f0E = local_Ck;
                local_3Ci->f10 = local_8i;
            }
        }
        if (local_44g->f02 == 14) {
            local_40i = (S_004E2D63_m40 *)(func_005BEBC0((int)func_004E32A8) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_40i + 4) = *(Block8 *)((char *)local_44g + 4);
            local_40i->f0C = 0x1000;
        }
        if (local_44g->f02 == 11) {
            local_40i = (S_004E2D63_m40 *)(func_005BEBC0((int)func_004E3CC1) * 32 + (int)&D_00BECDC8[0].f00);
            local_40i->f1A = 6;
            func_004E1638();
        }
        if (local_44g->f02 == 14) {
            func_005BE400(D_00B37CC8);
        }
        if (local_44g->f02 == 13) {
            func_005C00C8(local_44g->f14);
        }
        if (local_44g->f02 >= 28) {
            local_44g->f00 = 0xffff;
        }
        local_44g->f02++;
    }
}

/* @draft 0x004E32A8 ff7 func_004E32A8 */
void func_004E32A8(void)
{
    S_004E32A8_mC *local_Cb;
    int local_8;
    S_005D1B14_8 *local_4i;

    local_Cb = (S_004E32A8_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = local_Cb->f0C * D_008311D8[local_Cb->f02] >> 12;
    func_005D2AB4((P_009E5084 *)((int)local_Cb + 4), local_8, -(local_8 >> 4));
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(5, D_00B38BC4);
    local_4i->f04 = 136;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_4i, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_Cb->f02 >= 4) {
        local_Cb->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_Cb->f02++;
    }
}

/* @draft 0x004E33A6 ff7 func_004E33A6 */
void func_004E33A6(void)
{
    S_004E33A6_m24 *local_24k;
    int unused_20c[2];
    int local_18g;
    int local_14e;
    int local_10c;
    P_00A21A58 *local_Ch;
    int local_8g;
    S_00663133_8 *local_4i;

    local_24k = (S_004E33A6_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Ch = func_00660AC0(0);
    local_Ch->fC4 = (int)D_00523020;
    local_Ch->fC8 = 0x100402;
    for (local_8g = 0; local_8g < 100; local_8g++) {
        if (D_00B366B0[local_8g].f00) {
            local_4i = func_005D2AB4((P_009E5084 *)((int)D_00B366B0 + local_8g * 24 + 4), D_00B366B0[local_8g].f16, -(D_00B366B0[local_8g].f16 >> 3));
            local_10c = local_Ch->fC4 + D_00B366B0[local_8g].f14;
            if (local_4i->f1A > 0) {
                func_004E383E((S_004E383E_8 *)local_Ch, 8, local_10c, local_Ch->fC8);
            }
            if (!D_00DB2454) {
                D_00B366B0[local_8g].f04 += D_00B366B0[local_8g].f0C;
                D_00B366B0[local_8g].f06 += D_00B366B0[local_8g].f0E;
                D_00B366B0[local_8g].f08 += D_00B366B0[local_8g].f10;
                D_00B366B0[local_8g].f16 -= D_00B366B0[local_8g].f02 * 2;
                if (D_00B366B0[local_8g].f02 >= local_24k->f1A) {
                    D_00B366B0[local_8g].f00 = 0;
                }
                D_00B366B0[local_8g].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_24k->f02 >= local_24k->f18) {
            local_24k->f00 = 0xffff;
        }
        if (local_24k->f02 < local_24k->f10) {
            local_18g = (local_24k->f0C << 12) / 256;
            for (local_8g = 0; local_8g < local_24k->f12; local_8g++) {
                for (local_14e = 0; local_14e < 100 && D_00B366B0[local_14e].f00; local_14e++) {
                }
                if (local_14e >= 100) {
                    break;
                }
                D_00B366B0[local_14e].f00 = 1;
                D_00B366B0[local_14e].f02 = 0;
                *(Block8 *)((char *)D_00B366B0 + local_14e * 24 + 4) = *(Block8 *)((char *)local_24k + 4);
                local_Ch->f118 = rand() % 0x1000 - 0x800;
                local_Ch->f11C = rand() % 0x1000 - 0x800;
                local_Ch->f120 = rand() % 0x1000 - 0x800;
                func_00663370((P_00A21A58 *)((int)local_Ch + 280), (P_00A21A58 *)((int)local_Ch + 280));
                local_10c = local_24k->f0E + rand() % (local_24k->f0E >> 1);
                D_00B366B0[local_14e].f0C = local_10c * local_Ch->f118 >> 12;
                D_00B366B0[local_14e].f0E = local_10c * local_Ch->f11C >> 12;
                D_00B366B0[local_14e].f10 = local_10c * local_Ch->f120 >> 12;
                D_00B366B0[local_14e].f14 = rand() % 48;
                local_10c = rand() % 0x800 + 0xa00;
                D_00B366B0[local_14e].f16 = local_18g * local_10c >> 12;
            }
        }
        local_24k->f02++;
    }
}

/* @draft 0x004E383E ff7 func_004E383E */
void func_004E383E(S_004E383E_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_38j;
    int local_34h;
    int local_30f;
    int local_2Cj;
    int local_28e;
    S_004E383E_m24 *local_24b;
    int local_20p;
    int local_1Cd;
    int local_18o;
    int local_14;
    int local_10m[4];

    func_00666D40();
    arg0->f38 = 0;
    arg0->f36 = 0;
    arg0->f34 = 0;
    func_0066748E((P_00A9D7E0 *)((int)arg0 + 52));
    func_006674BA();
    func_0066751C((int *)((int)arg0 + 36));
    func_00666ACA(0, (int)local_10m);
    local_24b = (S_004E383E_m24 *)func_00666D07();
    func_0066748E((P_00A9D7E0 *)&D_00B37BC8[0].f00);
    func_006674BA();
    func_00666ACA(0, (int)&local_20p);
    for (local_28e = 1; local_28e <= arg1; local_28e++) {
        arg0->fBC = arg0->fB8;
        local_38j = local_20p;
        local_34h = local_1Cd;
        local_30f = local_18o;
        local_2Cj = local_14;
        func_0066748E((P_00A9D7E0 *)((int)&D_00B37BC8[0].f00 + (local_28e - arg1 ? local_28e : 0) * 8));
        func_006674BA();
        func_00666ACA(0, (int)&local_20p);
        func_00666BBB(0, (int)local_10m);
        func_00666BBB(1, (int)&local_20p);
        func_00666BBB(2, (int)&local_38j);
        local_24b->f04 = arg2;
        local_24b->f14 = arg3;
        local_24b->f0C = arg3;
        local_24b->f00 = local_24b->f00 & 0xffffff | 0x6000000;
        *(u8 *)((char *)local_24b + 7) = 50;
        func_00669EEE((S_00669EEE_m64 *)local_24b);
    }
    D_00B366C0 = (S_00441CD3_m80 *)local_24b;
}

/* @draft 0x004E39B4 ff7 func_004E39B4 */
void func_004E39B4(void)
{
    int local_60i;
    int local_5Cm[8];
    S_004E39B4_m3C *local_3Ck;
    int local_38h;
    int local_34f;
    int local_30g;
    int unused_2Cc[2];
    int local_24e;
    int local_20b;
    s16 local_1Cf[2];
    s16 local_18p;
    s16 local_14a[2];
    s16 local_10n;
    S_004E39B4_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_3Ck = (S_004E39B4_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20b = local_3Ck->f18;
    local_14a[0] = D_00B37BA0 + (local_20b * local_3Ck->f04 >> 12);
    local_14a[1] = D_00B37BA2 + (local_20b * local_3Ck->f06 >> 12);
    local_10n = D_00B37BA4 + (local_20b * local_3Ck->f08 >> 12);
    local_20b = local_3Ck->f14;
    local_1Cf[0] = local_14a[0] + (local_20b * local_3Ck->f0C >> 12);
    local_1Cf[1] = local_14a[1] + (local_20b * local_3Ck->f0E >> 12);
    local_18p = local_10n + (local_20b * local_3Ck->f10 >> 12);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_Cj = (S_004E39B4_mC *)func_00666D07();
    local_8h = func_00667651((P_00A9D7E0 *)&D_00B37BA0, (P_00A488B4 *)(int)local_14a, (P_00A488B4 *)(int)local_1Cf, (int)&local_4i, (int *)(int)&local_60i);
    if (local_8h > 0) {
        local_Cj->f04 = (int)D_00A08080;
        local_Cj->f0C = 0x40404;
        local_Cj->f14 = 0x40404;
        local_Cj->f00 = local_Cj->f00 & 0xffffff | 0x6000000;
        *(u8 *)((char *)local_Cj + 7) = 50;
        func_00669EEE((S_00669EEE_m64 *)local_Cj);
    }
    D_00B366C0 = (S_00441CD3_m80 *)local_Cj;
    if (local_3Ck->f02 >= local_3Ck->f1C) {
        local_3Ck->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_3Ck->f02 < local_3Ck->f1C >> 1) {
            local_3Ck->f14 += local_3Ck->f16;
        } else {
            local_3Ck->f14 -= local_3Ck->f16;
        }
        local_3Ck->f18 += local_3Ck->f1A;
        local_38h = local_3Ck->f04;
        local_34f = local_3Ck->f06;
        local_30g = local_3Ck->f08;
        local_24e = rand() % 60 + 30;
        func_005D3261(local_24e, (S_005D3261_C *)(int)local_5Cm, (S_005D3261_10 *)(int)&local_38h);
        func_006617FF((S_005D2B8F_C *)(int)local_5Cm, (P_009E5084 *)((int)local_3Ck + 12), (P_00BADF18 *)((int)local_3Ck + 12));
        if (local_3Ck->f1E) {
            local_20b = local_3Ck->f0A;
            local_14a[0] += local_20b * local_3Ck->f0C >> 12;
            local_14a[1] += local_20b * local_3Ck->f0E >> 12;
            local_10n += local_20b * local_3Ck->f10 >> 12;
            local_14a[0] -= D_00B37BA0;
            local_14a[1] -= D_00B37BA2;
            local_10n -= D_00B37BA4;
            func_00663508((S_00663508_8 *)(int)local_14a, (S_00663508_C *)((int)local_3Ck + 4));
        }
        local_3Ck->f02++;
    }
}

/* @draft 0x004E3CC1 ff7 func_004E3CC1 */
void func_004E3CC1(void)
{
    S_004E3CC1_m6C *local_6C;
    int unused_68[7];
    int local_4Ck;
    int local_48e;
    int local_44c;
    int unused_40n[6];
    S_004E3CC1_m28 *local_28b;
    s16 local_24c[2];
    s16 local_20a;
    int unused_1Cm;
    s16 local_18o[2];
    s16 local_14;
    int unused_10g[4];

    local_6C = (S_004E3CC1_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28b = (S_004E3CC1_m28 *)func_00660AC0(0);
    if (!D_00DB2454 && local_6C->f02 < local_6C->f1A) {
        local_28b->f34 = 0;
        local_28b->f36 = 0;
        local_28b->f38 = 0;
        func_004E2361(D_00B37CC8, 1, (P_009E5084 *)((int)local_28b + 52), (P_00BADF18 *)((int)local_28b + 76));
        local_28b->f34 = 0;
        local_28b->f36 = 0;
        local_28b->f38 = 0;
        func_004E2361(D_00B37CC8, 23, (P_009E5084 *)((int)local_28b + 52), (P_00BADF18 *)((int)local_28b + 68));
        local_4Ck = local_28b->f44 - local_28b->f4C;
        local_48e = local_28b->f46 - local_28b->f4E;
        local_44c = local_28b->f48 - local_28b->f50;
        func_00663370((P_00A21A58 *)(int)&local_4Ck, (P_00A21A58 *)(int)&local_4Ck);
        local_28b->f3C = local_28b->f4C + (local_4Ck * 600 >> 12);
        local_18o[0] = local_28b->f3C;
        local_28b->f3E = local_28b->f4E + (local_48e * 600 >> 12);
        local_18o[1] = local_28b->f3E;
        local_28b->f40 = local_28b->f50 + (local_44c * 600 >> 12);
        local_14 = local_28b->f40;
        func_004E1775(0, (S_004E16F4_C *)((int)local_28b + 60), (S_004E1775_10 *)((int)local_28b + 76), 192);
        local_28b->f3C = local_28b->f4C + (local_4Ck * 300 >> 12);
        local_24c[0] = local_28b->f3C;
        local_28b->f3E = local_28b->f4E + (local_48e * 300 >> 12);
        local_24c[1] = local_28b->f3E;
        local_28b->f40 = local_28b->f50 + (local_44c * 300 >> 12);
        local_20a = local_28b->f40;
        func_004E1775(1, (S_004E16F4_C *)((int)local_28b + 60), (S_004E1775_10 *)((int)local_28b + 76), 192);
    }
    if (!local_6C->f02) {
        local_6C->f02++;
    } else {
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        func_004E19BF();
        if (D_00DB2454) {
        } else {
            if (local_6C->f02 >= local_6C->f1A) {
                D_00B38BC0 += 4;
                if (D_00B38BC0 >= D_00B37D00[0] - 1) {
                    local_6C->f00 = 0xffff;
                }
            }
            local_6C->f02++;
        }
    }
}

/* @draft 0x004E3F8E ff7 func_004E3F8E */
void func_004E3F8E(void)
{
    S_004E3F8E_m1C *local_1Ck;
    S_004E3F8E_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    S_004E3F8E_m8 *local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_004E3F8E_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        local_8g = (S_004E3F8E_m8 *)func_00660AC0(0);
        if (local_1Ck->f02 == 6) {
            local_18f = (S_004E3F8E_m18 *)(func_005BEBC0((int)func_004E2427) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f04 += rand() % 100 - 50;
            local_18f->f06 += rand() % 100 - 50;
            local_18f->f08 += rand() % 100 - 50;
            local_4i = 0x1400;
            local_Ch = rand() % 0x800 + 0x1100;
            local_18f->f0C = local_4i * local_Ch >> 12;
            local_18f->f18 = 1;
            local_Ch = rand() % 4 + 6;
            for (local_4i = 0; local_4i < local_Ch; local_4i++) {
                local_18f = (S_004E3F8E_m18 *)(func_005BEBC0((int)func_004E4436) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f04 += rand() % 700 - 350;
                local_18f->f06 += rand() % 700 - 350;
                local_18f->f08 += rand() % 700 - 350;
                local_10c = 0xdc0;
                local_14d = rand() % 0x500 + 0xa00;
                local_18f->f0C = local_10c * local_14d >> 12;
                local_18f->f18 = 1;
            }
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 293);
        }
        if (local_1Ck->f02 == 5) {
            local_8g->f34 = 0;
            local_8g->f36 = 200;
            local_8g->f38 = 0;
            func_004E2361(D_00B37CC8, 23, (P_009E5084 *)((int)local_8g + 52), (P_00BADF18 *)&D_00B37BA0);
            func_005D2D70(local_1Ck->f14, D_00BD2828[local_1Ck->f14].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
            local_1Ck->f06 = D_00B37BA2 - 320;
            local_18f = (S_004E3F8E_m18 *)(func_005BEBC0((int)func_004E33A6) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f0C = 50;
            local_18f->f0E = 270;
            local_18f->f10 = 3;
            local_18f->f12 = 20;
            local_18f->f18 = 10;
            local_18f->f1A = 6;
            for (local_4i = 0; local_4i < 100; local_4i++) {
                D_00B366B0[local_4i].f00 = 0;
            }
        }
        if (local_1Ck->f02 == 6) {
            local_18f = (S_004E3F8E_m18 *)(func_005BEBC0((int)func_004E4519) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f0E = 0xb75;
            local_18f->f0C = 0xb75;
            local_18f->f18 = 9;
            local_18f->f1A = 5;
        }
        if (local_1Ck->f02 == 8) {
            local_18f = (S_004E3F8E_m18 *)(func_005BEBC0((int)func_004E4519) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f0E = 0x898;
            local_18f->f0C = 0x898;
            local_18f->f18 = 7;
            local_18f->f1A = 3;
        }
        if (!local_1Ck->f02) {
            local_18f = (S_004E3F8E_m18 *)(func_005BEBC0((int)func_004E4844) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f1A = 7;
            func_004E1638();
            func_005BFF63(32, func_005C00A2(D_00B37BA8), 231);
        }
        if (local_1Ck->f02 == 6) {
            func_005C00C8(local_1Ck->f14);
        }
        if (local_1Ck->f02 >= 16) {
            local_1Ck->f00 = 0xffff;
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x004E4436 ff7 func_004E4436 */
void func_004E4436(void)
{
    S_004E4436_m4 *local_4i;

    local_4i = (S_004E4436_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008311B8 = func_00688985(1, D_00B38BC4);
    D_008311BC = func_00688945(1, D_00B38BC4);
    D_008311C4 = local_4i->f02 | 0x8000;
    D_008311C6 = local_4i->f18 * 64;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f0C, -(local_4i->f0C >> 3));
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_008311B8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_4i->f02 >= 7) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}

/* @draft 0x004E4519 ff7 func_004E4519 */
void func_004E4519(void)
{
    S_004E4519_m20 *local_20k;
    S_00663133_8 *local_1Cl;
    int local_18g;
    int local_14e;
    P_00A21A58 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_20k = (S_004E4519_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10c = func_00660AC0(0);
    local_1Cl = func_005D2AB4((P_009E5084 *)((int)local_20k + 4), local_20k->f0C, -(local_20k->f0C >> 3));
    if (local_20k->f02 >= local_20k->f1A) {
        local_4i = 0x1000 / (local_20k->f18 - local_20k->f1A) * (local_20k->f02 - local_20k->f1A);
    } else {
        local_4i = 0;
    }
    local_Ch = (int)D_00785858;
    local_14e = 0x280202;
    func_00662E1F(0, 0, 0);
    func_0066BCF7((S_0066BCF7_8 *)(int)&local_Ch, local_4i, (P_00A76A28 *)(int)&local_18g);
    func_0066BCF7((S_0066BCF7_8 *)(int)&local_14e, local_4i, (P_00A76A28 *)(int)&local_8g);
    if (local_1Cl->f1A > 0) {
        func_004E467F(local_10c, 32, local_18g, local_8g);
    }
    if (local_20k->f02 >= local_20k->f18) {
        local_20k->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20k->f0C += local_20k->f0E;
        local_20k->f0E -= local_20k->f0E >> 2;
        local_20k->f02++;
    }
}

/* @draft 0x004E467F ff7 func_004E467F */
void func_004E467F(P_00A21A58 *arg0, int arg1, int arg2, int arg3)
{
    int local_48i;
    int local_44j;
    int local_40h;
    int local_3Cl;
    int local_38e;
    int local_34g;
    int local_30d;
    int local_2Ch;
    int local_28e;
    S_004E467F_m24 *local_24b;
    int local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_24b = (S_004E467F_m24 *)func_00666D07();
    func_0066748E((P_00A9D7E0 *)D_00B37AA0);
    func_006674BA();
    func_00666ACA(0, (int)&local_20c);
    func_0066748E((P_00A9D7E0 *)D_00B36DA0);
    func_006674BA();
    func_00666ACA(0, (int)&local_10o);
    func_0066751C((int *)((int)arg0 + 36));
    for (local_28e = 1; local_28e <= arg1; local_28e++) {
        arg0->fBC = arg0->fB8;
        arg0->fCC = arg0->fC8;
        local_48i = local_20c;
        local_44j = local_1Cc;
        local_40h = local_18a;
        local_3Cl = local_14n;
        local_38e = local_10o;
        local_34g = local_Ck;
        local_30d = local_8i;
        local_2Ch = local_4i;
        func_0066748E((P_00A9D7E0 *)((int)D_00B37AA0 + (local_28e - arg1 ? local_28e : 0) * 8));
        func_006674BA();
        func_00666ACA(0, (int)&local_20c);
        func_0066748E((P_00A9D7E0 *)((int)D_00B36DA0 + (local_28e - arg1 ? local_28e : 0) * 8));
        func_006674BA();
        func_00666ACA(0, (int)&local_10o);
        func_00666BBB(0, (int)&local_48i);
        func_00666BBB(1, (int)&local_20c);
        func_00666BBB(2, (int)&local_38e);
        func_00666BBB(3, (int)&local_10o);
        local_24b->f0C = arg2;
        local_24b->f04 = arg2;
        local_24b->f1C = arg3;
        local_24b->f14 = arg3;
        local_24b->f00 = local_24b->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_24b + 7) = 58;
        func_00669EEE((S_00669EEE_m64 *)local_24b);
    }
    D_00B366C0 = (S_00441CD3_m80 *)local_24b;
}

/* @draft 0x004E4844 ff7 func_004E4844 */
void func_004E4844(void)
{
    S_004E4844_m48 *local_48j;
    int unused_44b[6];
    int local_2Cj;
    int local_28e;
    int local_24c;
    int unused_20k[4];
    S_004E4844_m10 *local_10o;
    int unused_Cp[3];

    local_48j = (S_004E4844_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10o = (S_004E4844_m10 *)func_00660AC0(0);
    if (!D_00DB2454) {
        local_10o->f34 = 0;
        local_10o->f36 = 0;
        local_10o->f38 = 0;
        func_004E2361(D_00B37CC8, 16, (P_009E5084 *)((int)local_10o + 52), (P_00BADF18 *)((int)local_10o + 76));
        local_10o->f4E = 0;
        local_10o->f34 = 0;
        local_10o->f36 = 0;
        local_10o->f38 = 0;
        func_004E2361(D_00B37CC8, 23, (P_009E5084 *)((int)local_10o + 52), (P_00BADF18 *)((int)local_10o + 68));
        local_2Cj = local_10o->f44 - local_10o->f4C;
        local_28e = 0;
        local_24c = local_10o->f48 - local_10o->f50;
        func_00663370((P_00A21A58 *)(int)&local_2Cj, (P_00A21A58 *)(int)&local_2Cj);
        local_10o->f44 += local_2Cj * 300 >> 12;
        local_10o->f48 += local_24c * 300 >> 12;
        func_004E1775(0, (S_004E16F4_C *)((int)local_10o + 68), (S_004E1775_10 *)((int)local_10o + 76), 128);
        local_10o->f34 = 0;
        local_10o->f36 = 0;
        local_10o->f38 = 0;
        func_004E2361(D_00B37CC8, 23, (P_009E5084 *)((int)local_10o + 52), (P_00BADF18 *)((int)local_10o + 68));
        local_10o->f46 = 0xffc4;
        func_004E1775(1, (S_004E16F4_C *)((int)local_10o + 68), (S_004E1775_10 *)((int)local_10o + 76), 128);
        local_10o->f46 = 0xfff6;
    }
    if (!local_48j->f02) {
        local_48j->f02++;
    } else {
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        func_004E19BF();
        if (local_48j->f02 >= 12) {
            local_48j->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            if (local_48j->f02 >= local_48j->f1A) {
                D_00B38BC0 += 4;
                if (D_00B38BC0 >= D_00B37D00[0] - 1) {
                    local_48j->f00 = 0xffff;
                }
            }
            local_48j->f02++;
        }
    }
}

/* @draft 0x004E4AAB ff7 func_004E4AAB */
void func_004E4AAB(void)
{
    S_004E4AAB_m24 *local_24k;
    S_004E4AAB_m20 *local_20i;
    int unused_1C;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_24k = (S_004E4AAB_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        local_8h = func_00660AC0(0);
        if (!local_24k->f02) {
            local_20i = (S_004E4AAB_m20 *)(func_005BEBC0((int)func_004E503A) * 32 + (int)&D_00BECDC8[0].f00);
            local_20i->f14 = local_24k->f14;
        }
        if (local_24k->f02 == 36) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B366B8), 231);
        }
        if (local_24k->f02 == 42) {
            local_4i = D_00BD2828[local_24k->f14].f12 + 320;
            local_20i = (S_004E4AAB_m20 *)(func_005BEBC0((int)func_004E4E76) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20i + 4) = *(Block8 *)&D_00B366B8;
            local_20i->f06 = 0;
            local_20i->f0E = (local_4i << 12) / 900 / 4;
            local_20i->f0C = local_20i->f0E;
            local_20i->f18 = 10;
            local_20i->f1A = 6;
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B366B8), 20);
        }
        if (local_24k->f02 >= 42 && local_24k->f02 <= 43) {
            local_Ci = D_00BD2828[local_24k->f14].f12 + 320;
            local_10 = local_Ci * 2;
            local_18e = local_Ci >> 1;
            if (local_18e < 320) {
                local_18e = 320;
            }
            for (local_4i = 0; local_4i < 6; local_4i++) {
                local_20i = (S_004E4AAB_m20 *)(func_005BEBC0((int)func_004E4436) * 32 + (int)&D_00BECDC8[0].f00);
                local_20i->f04 = D_00B366B8 + rand() % local_10 - local_Ci;
                local_20i->f06 = -(rand() % local_Ci);
                local_20i->f08 = D_00B366BC + rand() % local_10 - local_Ci;
                local_14b = rand() % 0xa00 + 0x800;
                local_20i->f0C = (local_18e << 12) / 256 * local_14b >> 12;
                local_20i->f18 = 0;
            }
        }
        if (local_24k->f02 == 34) {
            func_005BE400(D_00B37CC8);
            func_004E4DC1(1);
        }
        if (local_24k->f02 >= 43 && local_24k->f02 <= 46) {
            D_00BEE208 = (local_24k->f02 & 1) * 160;
        }
        if (local_24k->f02 == 43) {
            func_005C00C8(local_24k->f14);
        }
        if (local_24k->f02 >= 47) {
            D_00BEE208 = 0;
            local_24k->f00 = 0xffff;
        }
        local_24k->f02++;
    }
}

/* @draft 0x004E4DC1 ff7 func_004E4DC1 */
void func_004E4DC1(int arg0)
{
    s16 local_8a[2];
    s16 local_4i;

    if (arg0) {
        func_005D2D70(D_00B37CC8, 23, (P_00BADF18 *)(int)local_8a);
    } else {
        func_005D2D70(D_00B37CC8, 16, (P_00BADF18 *)(int)local_8a);
    }
    func_005BE686((int)local_8a, 0x1000, 0x1000);
    local_8a[0] += rand() % 100 - 50;
    local_8a[1] += rand() % 30;
    local_4i += rand() % 100 - 50;
    func_005BE686((int)local_8a, 0x1000, 0x1000);
}

/* @draft 0x004E4E76 ff7 func_004E4E76 */
void func_004E4E76(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004E4E76_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004E4E76_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f0C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(7, D_00B38BC4);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_20g->f02 >= local_20g->f1A) {
        local_14p->f0A = 0x1000 / (local_20g->f18 - local_20g->f1A) * (local_20g->f02 - local_20g->f1A);
    }
    func_00662E1F(0, 0, 0);
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_14p, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_20g->f02 >= local_20g->f18) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f02++;
    }
}

/* @draft 0x004E503A ff7 func_004E503A */
void func_004E503A(void)
{
    int local_68j[8];
    S_004E503A_m48 *local_48g;
    int unused_44b;
    int local_40g;
    int local_3Cg;
    s16 local_38d[2];
    s16 local_34c;
    s16 local_30p[2];
    s16 local_2Cd;
    int unused_28h[8];
    s16 local_8h[2];
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_48g = (S_004E503A_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_48g->f02) {
            *(Block8 *)&D_00B36680 = *(Block8 *)((char *)D_00BD2828 + local_48g->f14 * 6892 + 358);
            *(Block8 *)D_00B36688 = *(Block8 *)((char *)D_00BD2828 + local_48g->f14 * 6892 + 350);
            D_00B37D24 = D_00BD2828[local_48g->f14].f25;
            D_00BD2828[local_48g->f14].f160 = D_00BD2828[local_48g->f14].f18;
            D_00BD2828[local_48g->f14].f25 |= 0x11;
            local_3Cg = 0;
            for (D_00B36D90 = 0; local_3Cg < 10; local_3Cg++) {
                if (local_3Cg == local_48g->f14) {
                    continue;
                }
                if (D_00BD2828[local_3Cg].f166 != D_00B36680) {
                    continue;
                }
                if (D_00BD2828[local_3Cg].f16A != D_00B36684) {
                    continue;
                }
                D_00B37D18[local_3Cg] = D_00BD2828[local_3Cg].f25;
                D_00BD2828[local_3Cg].f25 |= 0x11;
                D_00B37CD8[D_00B36D90] = local_3Cg;
                D_00B36D90++;
            }
            local_48g->f02++;
        } else {
            if (local_48g->f02 == 1) {
                local_38d[0] = 0;
                local_38d[1] = 0;
                local_34c = 0xff9c;
                func_004E2361(D_00B37CC8, 32, (P_009E5084 *)(int)local_38d, (P_00BADF18 *)&D_00B366B8);
                func_005D2D70(D_00B37CC8, 28, (P_00BADF18 *)(int)local_38d);
                D_00B366B8 += (local_38d[0] - D_00B366B8) / 4;
                D_00B366BA += (local_38d[1] - D_00B366BA) / 4;
                D_00B366BC += (local_34c - D_00B366BC) / 4;
                func_005D2D70(local_48g->f14, D_00BD2828[local_48g->f14].f35, (P_00BADF18 *)&D_00B37D28);
                D_00B37BB0 = 0;
                D_00B37BB4 = 0x1000;
                D_00B37BB8 = 0;
                D_00B37D08 = 0;
                D_00B37D0C = D_00B37D2A - D_00B36682;
                D_00B37D10 = D_00B37D2C - D_00B36684;
                if (!D_00B37D10) {
                    D_00B37D10 = -1;
                }
                func_00663370((P_00A21A58 *)&D_00B37D08, (P_00A21A58 *)D_00B366A0);
                local_3Cg = func_005D31B0((P_00A97BB4 *)D_00B366A0, (P_00A97BB4 *)&D_00B37BB0, (P_00A21A58 *)&D_00B37D30);
                D_00B36690 = D_00BD2828[D_00B37CC8].f166 - D_00B36680;
                D_00B36694 = D_00BD2828[D_00B37CC8].f168;
                D_00B36698 = D_00BD2828[D_00B37CC8].f16A - D_00B36684;
                func_00663370((P_00A21A58 *)&D_00B36690, (P_00A21A58 *)D_00B36670);
                local_40g = D_00B36694 * D_00B37D0C + D_00B36698 * D_00B37D10;
                if (local_40g <= 0) {
                    D_00B37D30 = -D_00B37D30;
                    D_00B37D34 = -D_00B37D34;
                    D_00B37D38 = -D_00B37D38;
                    local_3Cg = 0x1000 - local_3Cg;
                    D_00B3824E = 1;
                } else {
                    D_00B3824E = 0;
                }
                local_48g->f0C = local_3Cg / 14;
            }
            local_38d[0] = 0;
            local_38d[1] = 0;
            local_34c = 0xff9c;
            func_004E2361(D_00B37CC8, 32, (P_009E5084 *)(int)local_38d, (P_00BADF18 *)&D_00B366B8);
            func_005D2D70(D_00B37CC8, 28, (P_00BADF18 *)(int)local_38d);
            D_00B366B8 += (local_38d[0] - D_00B366B8) / 4;
            D_00B366BA += (local_38d[1] - D_00B366BA) / 4;
            D_00B366BC += (local_34c - D_00B366BC) / 4;
            D_00B38248 = D_00B366B8 - D_00B37D28;
            D_00B3824A = D_00B366BA - D_00B37D2A;
            D_00B3824C = D_00B366BC - D_00B37D2C;
            if (local_48g->f02 < 15) {
                D_00BD2828[local_48g->f14].f15E += local_48g->f0C;
            }
            func_005D3261(D_00BD2828[local_48g->f14].f15E, (S_005D3261_C *)(int)local_68j, (S_005D3261_10 *)&D_00B37D30);
            local_38d[0] = D_00B37D28 - D_00B36680;
            local_38d[1] = D_00B37D2A - D_00B36682;
            local_34c = D_00B37D2C - D_00B36684;
            func_006617FF((S_005D2B8F_C *)(int)local_68j, (P_009E5084 *)(int)local_38d, (P_00BADF18 *)(int)local_8h);
            local_30p[0] = D_00B36680 + local_38d[0] - local_8h[0] + D_00B38248;
            local_30p[1] = D_00B36682 + local_38d[1] - local_8h[1] + D_00B3824A;
            local_2Cd = D_00B36684 + local_34c - local_4i + D_00B3824C;
            *(Block8 *)((char *)D_00BD2828 + local_48g->f14 * 6892 + 358) = *(Block8 *)local_30p;
            for (local_3Cg = 0; local_3Cg < D_00B36D90; local_3Cg++) {
                *(Block8 *)((char *)D_00BD2828 + D_00B37CD8[local_3Cg] * 6892 + 358) = *(Block8 *)((char *)D_00BD2828 + local_48g->f14 * 6892 + 358);
                *(Block8 *)((char *)D_00BD2828 + D_00B37CD8[local_3Cg] * 6892 + 350) = *(Block8 *)((char *)D_00BD2828 + local_48g->f14 * 6892 + 350);
            }
            if (local_48g->f02 >= 47) {
                *(Block8 *)((char *)D_00BD2828 + local_48g->f14 * 6892 + 358) = *(Block8 *)&D_00B36680;
                *(Block8 *)((char *)D_00BD2828 + local_48g->f14 * 6892 + 350) = *(Block8 *)D_00B36688;
                if (!(D_00B37D24 & 0x10)) {
                    D_00BD2828[local_48g->f14].f25 &= 0xef;
                }
                if (!(D_00B37D24 & 1)) {
                    D_00BD2828[local_48g->f14].f25 &= 0xfe;
                }
                local_48g->f00 = 0xffff;
                for (local_3Cg = 0; local_3Cg < D_00B36D90; local_3Cg++) {
                    local_40g = D_00B37CD8[local_3Cg];
                    *(Block8 *)((char *)D_00BD2828 + local_40g * 6892 + 358) = *(Block8 *)&D_00B36680;
                    *(Block8 *)((char *)D_00BD2828 + local_40g * 6892 + 350) = *(Block8 *)D_00B36688;
                    if (!(D_00B37D18[local_40g] & 0x10)) {
                        D_00BD2828[local_40g].f25 &= 0xef;
                    }
                    if (!(D_00B37D18[local_40g] & 1)) {
                        D_00BD2828[local_40g].f25 &= 0xfe;
                    }
                }
            }
            local_48g->f02++;
        }
    }
}

/* @draft 0x004E58D2 ff7 func_004E58D2 */
void func_004E58D2(void)
{
    S_004E58D2_m2C *local_2C;
    S_004E58D2_m28 *local_28h;
    S_004E58D2_m24 *local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    P_00A21A58 *local_Cj;
    int local_8h;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_2C = (S_004E58D2_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        local_Cj = func_00660AC0(0);
        func_005D2D70(D_00B37CC8, 1, (P_00BADF18 *)&D_00B36D98);
        if (local_2C->f02 == 10) {
            local_8h = D_00BD2828[D_00B37CC8].f160;
            local_10a = D_00BD2828[D_00B37CC8].f12 + 50;
            if (local_10a > 0x640) {
                local_10a = 0x640;
            }
            if (local_10a < 256) {
                local_10a = 256;
            }
            local_2C->f0C = local_10a;
            local_24f = (S_004E58D2_m24 *)(func_005BEBC0((int)func_004E65DE) * 32 + (int)&D_00BECDC8[0].f00);
            local_14p = -(local_10a * 300 / 256);
            local_24f->f04 = D_00B36D98 + (local_14p * func_00661FF8(local_8h) >> 12);
            local_24f->f08 = D_00B36D9C + (local_14p * func_00661FBD(local_8h) >> 12);
            local_24f->f06 -= local_10a * 400 / 256;
            local_24f->f0C = (D_00B36D98 - local_24f->f04) / 20;
            local_24f->f0E = local_10a * -480 / 256;
            local_24f->f10 = (D_00B36D9C - local_24f->f08) / 20;
            local_24f->f12 = local_10a * 60 / 256;
            local_24f->f14 = (local_10a << 12) / 256;
            local_24f->f18 = 0;
            local_24f->f1A = 5;
            local_24f->f1C = 20;
            local_24f->f1E = 14;
            local_28h = (S_004E58D2_m28 *)(func_005BEBC0((int)func_004E63ED) * 32 + (int)&D_00BECDC8[0].f00);
            local_14p = -(local_10a * 300 / 256);
            local_28h->f04 = D_00B36D98 + (local_14p * func_00661FF8(local_8h) >> 12);
            local_28h->f06 = 0;
            local_28h->f08 = D_00B36D9C + (local_14p * func_00661FBD(local_8h) >> 12);
            local_28h->f10 = (local_10a << 12) / 750;
            local_28h->f0E = local_28h->f10 / 3;
            local_28h->f0C = local_28h->f0E;
            local_28h->f12 = -(local_28h->f10 / 24);
            local_28h->f18 = 20;
            local_28h->f1A = 14;
            local_28h = (S_004E58D2_m28 *)(func_005BEBC0((int)func_004E6215) * 32 + (int)&D_00BECDC8[0].f00);
            local_14p = -(local_10a * 300 / 256);
            local_28h->f04 = D_00B36D98 + (local_14p * func_00661FF8(local_8h) >> 12);
            local_28h->f06 = 0;
            local_28h->f08 = D_00B36D9C + (local_14p * func_00661FBD(local_8h) >> 12);
            local_28h->f0E = (local_10a << 12) / 450 / 3;
            local_28h->f0C = local_28h->f0E;
            local_28h->f18 = 20;
            local_28h->f1A = 14;
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B36D98), 406);
        }
        if (local_2C->f02 >= 10 && local_2C->f02 <= 13) {
            local_8h = D_00BD2828[D_00B37CC8].f160;
            local_10a = D_00BD2828[D_00B37CC8].f12;
            if (local_10a > 0x4f2) {
                local_10a = 0x4f2;
            }
            if (local_10a < 256) {
                local_10a = 256;
            }
            local_14p = -(local_2C->f0C * 300 / 256);
            D_00B37BA0 = D_00B36D98 + (local_14p * func_00661FF8(local_8h) >> 12);
            D_00B37BA4 = D_00B36D9C + (local_14p * func_00661FBD(local_8h) >> 12);
            local_18b = local_10a * 580 / 256;
            local_1Ch = local_10a * 470 / 256;
            local_20g = local_10a * 58 / 256;
            local_4i = local_10a * 300 / 256;
            for (local_8h = 0; local_8h < 18; local_8h++) {
                local_24f = (S_004E58D2_m24 *)(func_005BEBC0((int)func_004E6098) * 32 + (int)&D_00BECDC8[0].f00);
                local_24f->f04 = D_00B37BA0 + rand() % (local_18b * 2) - local_18b;
                local_24f->f06 = -(rand() % local_4i);
                local_24f->f08 = D_00B37BA4 + rand() % (local_18b * 2) - local_18b;
                local_24f->f0E = -(local_1Ch + rand() % (local_1Ch >> 2));
                local_24f->f12 = local_20g + rand() % (local_20g >> 2);
                local_14p = rand() % 0x500 + 0x700;
                local_24f->f14 = local_10a * 0x800 / 256 * local_14p >> 12;
                local_24f->f1C = 10;
                local_24f->f1E = rand() % 4;
            }
        }
        if (local_2C->f02 >= D_00831220[0] && local_2C->f02 <= D_00831234) {
            func_005D2D70(local_2C->f14, D_00BD2828[local_2C->f14].f2B, (P_00BADF18 *)&D_00B37BA0);
            for (local_8h = 0; local_8h < 6; local_8h++) {
                if (local_2C->f02 == D_00831220[local_8h]) {
                    local_28h = (S_004E58D2_m28 *)(func_005BEBC0((int)func_004E32A8) * 32 + (int)&D_00BECDC8[0].f00);
                    local_28h->f04 = D_00B37BA0 + rand() % 500 + (-250);
                    local_28h->f06 = D_00831238[local_8h].f00;
                    local_28h->f08 = D_00B37BA4 + rand() % 500 + (-250);
                    local_10a = rand() % 0x400 + 0xd00;
                    local_28h->f0C = local_10a * 0x999 >> 12;
                }
            }
        }
        if (local_2C->f02 == 10 || local_2C->f02 == 16) {
            func_005BE400(D_00B37CC8);
            func_004E4DC1(1);
        }
        if (local_2C->f02 == 11) {
            func_005C00C8(local_2C->f14);
        }
        if (local_2C->f02 >= 23) {
            local_2C->f00 = 0xffff;
        }
        local_2C->f02++;
    }
}

/* @draft 0x004E6098 ff7 func_004E6098 */
void func_004E6098(void)
{
    S_004E6098_m8 *local_8a;
    u8 local_4i;

    local_8a = (S_004E6098_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_8a->f02 < local_8a->f1E) {
        if (!D_00DB2454) {
            local_8a->f02++;
        }
    } else {
        if (local_8a->f02 >= 2) {
            local_4i = 128 - (local_8a->f02 - 2) * 16;
        } else {
            local_4i = 128;
        }
        D_0083121A = local_4i;
        D_00831219 = D_0083121A;
        D_00831218 = D_00831219;
        func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f14, -(local_8a->f14 >> 3));
        D_00B366C0 = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)D_00831210, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
        if (local_8a->f02 >= local_8a->f1C) {
            local_8a->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            local_8a->f06 += local_8a->f0E;
            local_8a->f0E += local_8a->f12;
            if (local_8a->f0E > 0) {
                local_8a->f0E >>= 1;
            }
            local_8a->f12 += local_8a->f12 >> 5;
            local_8a->f02++;
        }
    }
}

/* @draft 0x004E6215 ff7 func_004E6215 */
void func_004E6215(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004E6215_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004E6215_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f0C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(10, D_00B38BC4);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_20g->f02 >= local_20g->f1A) {
        local_14p->f0A = 128 - 128 / (local_20g->f18 - local_20g->f1A) * (local_20g->f02 - local_20g->f1A);
    }
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_14p, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_20g->f02 >= local_20g->f18) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E >> 3;
        local_20g->f02++;
    }
}

/* @draft 0x004E63ED ff7 func_004E63ED */
void func_004E63ED(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004E63ED_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004E63ED_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f0C;
    local_10a = local_8h;
    local_Cj = local_20g->f10;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(9, D_00B38BC4);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_20g->f02 >= local_20g->f1A) {
        local_14p->f0A = 128 - 128 / (local_20g->f18 - local_20g->f1A) * (local_20g->f02 - local_20g->f1A);
    }
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_14p, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_20g->f02 >= local_20g->f18) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E >> 3;
        local_20g->f10 += local_20g->f12;
        local_20g->f02++;
    }
}

/* @draft 0x004E65DE ff7 func_004E65DE */
void func_004E65DE(void)
{
    int local_48j[4];
    int local_38g[2];
    int local_30i[2];
    S_004E65DE_m28 *local_28f;
    S_004E65DE_m24 *local_24d;
    s16 local_20e[2];
    s16 local_1Ce;
    int unused_18m;
    int local_14a;
    int local_10n;
    int local_Cj;
    int unused_8k;
    int local_4i;

    local_28f = (S_004E65DE_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20e[0] = local_28f->f18;
    local_20e[1] = D_00BD2828[D_00B37CC8].f160 + 0x800;
    local_1Ce = 0;
    func_00662598((P_009E5084 *)(int)local_20e, (S_005D2B8F_C *)(int)local_48j);
    *(int *)((char *)local_38g + 2) = local_28f->f04;
    *(int *)((char *)local_38g + 6) = local_28f->f06;
    *(int *)((char *)local_30i + 2) = local_28f->f08;
    local_Cj = local_28f->f14;
    local_10n = local_Cj;
    local_14a = local_10n;
    func_00662E50((S_005D2B8F_C *)(int)local_48j, (P_00A97BB4 *)(int)&local_14a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48j, (S_00660E0B_8 *)(int)local_48j);
    func_00663133((S_00663133_8 *)(int)local_48j);
    func_006631C7((S_00660E0B_8 *)(int)local_48j);
    func_00666D40();
    local_24d = (S_004E65DE_m24 *)func_00660AC0(0);
    local_24d->f00 = D_00831170[local_28f->f02 > 12 ? 12 : local_28f->f02];
    local_24d->f04 = (int *)"8\t";
    local_24d->f08 = D_00BD27D8 + 112;
    local_24d->f0C = 12;
    local_24d->f10 = D_00B366C0;
    local_24d->f10 = D_00B366C0;
    if (local_28f->f02 >= local_28f->f1E) {
        local_4i = 0x1000 / (local_28f->f1C - local_28f->f1E) * (local_28f->f02 - local_28f->f1E);
    } else {
        local_4i = 0;
    }
    func_00662E1F(0, 0, 0);
    D_00B366C0 = func_004E688F(local_24d, local_4i);
    if (local_28f->f02 >= local_28f->f1C) {
        local_28f->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_28f->f04 += local_28f->f0C;
        local_28f->f06 += local_28f->f0E;
        local_28f->f08 += local_28f->f10;
        local_28f->f0E += local_28f->f12;
        if (local_28f->f0E > 0) {
            local_28f->f0E >>= 2;
        }
        local_28f->f12 += local_28f->f12 / 14;
        if (local_28f->f02 >= 8) {
            local_28f->f18 += local_28f->f1A;
            local_28f->f1A += 5;
        }
        local_28f->f02++;
    }
}

/* WHAT IT DOES: Draws a model file with one texture.
 * HOW: The faces stand after the points: their offset is the length word of the point table,
 *      plus 4. The high half of the first word of the faces goes into the record, the next word
 *      is passed over.
 * Entry: the drawing record, a value for the drawing function.
 * Exit: the drawing buffer after the last face (f10 of the record). */
/* @implements 0x004E688F ff7 func_004E688F */
S_00441CD3_m80 *func_004E688F(S_004E65DE_m24 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = arg0->f00;
    local_4i = (int *)(4 + (int)arg0->f04 + *arg0->f04);
    arg0->f18 = *local_4i & ~0xffff;
    local_4i++;
    local_4i++;
    local_4i = func_004E68FA(arg0, local_8a, local_4i, arg1);
    return arg0->f10;
}

/* @draft 0x004E68FA ff7 func_004E68FA */
int *func_004E68FA(S_004E65DE_m24 *arg0, int arg1, int *arg2, int arg3)
{
    int local_18;
    int unused_14a;
    int local_10e;
    S_00669EEE_m64 *local_Cg;
    S_004E68FA_m8 *local_8g;
    int local_4i;

    local_18 = *arg2;
    local_4i = 14 - arg0->f0C;
    local_8g = (S_004E68FA_m8 *)((int)arg2 + 4);
    local_Cg = (S_00669EEE_m64 *)arg0->f10;
    for (local_10e = 0; local_10e < local_18; local_10e++, *(int *)&local_8g += 20) {
        func_0066749B((P_00A9D7E0 *)(arg1 + local_8g->f00), (P_00A488B4 *)(arg1 + local_8g->f02), (P_00A488B4 *)(arg1 + local_8g->f04));
        func_006674CD();
        func_00667540((int *)((int)arg0 + 28));
        if (arg0->f1C > 0) {
            func_0066752E((int *)((int)arg0 + 36));
            func_0066BDE1((S_0066BCF7_8 *)((int)local_8g + 8), (S_0066BCF7_8 *)((int)local_8g + 12), (S_0066BCF7_8 *)((int)local_8g + 16), arg3, (P_00A76A28 *)((int)local_Cg + 4), (P_00A76A28 *)((int)local_Cg + 12), (P_00A76A28 *)((int)local_Cg + 20));
            local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x6000000;
            if (arg3) {
                local_Cg->f07 = 50;
            } else {
                local_Cg->f07 = 48;
            }
            func_00669EEE(local_Cg);
        }
    }
    return (int *)local_8g;
}

/* @draft 0x004E6A27 ff7 func_004E6A27 */
void func_004E6A27(void)
{
    S_004E6A27_m18 *local_18i;
    S_004E6A27_m14 *local_14d;
    int unused_10m[2];
    P_00A21A58 *local_8f;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_18i = (S_004E6A27_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        local_8f = func_00660AC0(0);
        if (!local_18i->f02) {
            local_14d = (S_004E6A27_m14 *)(func_005BEBC0((int)func_004E77E5) * 32 + (int)&D_00BECDC8[0].f00);
            local_14d->f14 = local_18i->f14;
        }
        if (local_18i->f02 == 9) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B366B8), 21);
        } else if (local_18i->f02 == 31) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B366B8), 33);
        }
        if (local_18i->f02 == 45) {
            local_14d = (S_004E6A27_m14 *)(func_005BEBC0((int)func_004E754C) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = D_00BD2828[local_18i->f14].f12 + 680;
            if (local_4i > 0x76c) {
                local_4i = 0x76c;
            }
            local_18i->f0C = local_4i;
            local_14d->f0C = local_4i;
            local_14d->f14 = local_18i->f14;
            local_14d->f18 = 5;
        }
        if (local_18i->f02 == 50) {
            local_14d = (S_004E6A27_m14 *)(func_005BEBC0((int)func_004E731F) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14d + 4) = *(Block8 *)&D_00B36680;
            local_14d->f06 = 0;
            local_14d->f0E = (local_18i->f0C << 12) / 900 / 3;
            local_14d->f0C = local_14d->f0E;
            local_14d->f10 = rand() % 0x1000;
            local_14d->f12 = rand() % 180 + 262;
            local_14d->f16 = 0;
            local_14d->f18 = 18;
            local_14d->f1A = 12;
            local_14d = (S_004E6A27_m14 *)(func_005BEBC0((int)func_004E731F) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14d + 4) = *(Block8 *)&D_00B36680;
            local_14d->f06 = 0;
            local_14d->f0E = (local_18i->f0C << 12) / 0x44c / 3;
            local_14d->f0C = local_14d->f0E;
            local_14d->f10 = rand() % 0x1000;
            local_14d->f12 = -(rand() % 180 + 262);
            local_14d->f16 = 64;
            local_14d->f18 = 18;
            local_14d->f1A = 12;
            local_14d = (S_004E6A27_m14 *)(func_005BEBC0((int)func_004E7142) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14d + 4) = *(Block8 *)&D_00B36680;
            local_14d->f06 = 0;
            local_14d->f0E = (local_18i->f0C << 12) / 0x46a / 3;
            local_14d->f0C = local_14d->f0E;
            local_14d->f18 = 18;
            local_14d->f1A = 12;
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B36680), 250);
        }
        if (local_18i->f02 >= 50 && (local_18i->f02 <= 60 && local_18i->f02 & 1)) {
            local_14d = (S_004E6A27_m14 *)(func_005BEBC0((int)func_004E6F5C) * 32 + (int)&D_00BECDC8[0].f00);
            local_14d->f04 = D_00B36680;
            local_14d->f08 = D_00B36684;
            local_4i = (local_18i->f02 - 50) * (rand() % 55 + 190) + 290;
            local_14d->f06 = -(local_18i->f0C * local_4i / 800);
            local_4i = rand() % 300 + (local_18i->f02 - 50) * (rand() % 25) + 220;
            local_14d->f0E = (local_18i->f0C << 12) / local_4i / 4;
            local_14d->f0C = local_14d->f0E;
            local_14d->f12 = 5;
            local_14d->f18 = 10;
            local_14d->f1A = 4;
        }
        if (local_18i->f02 == 28 || local_18i->f02 == 58) {
            func_005BE400(D_00B37CC8);
            func_004E4DC1(1);
            func_004E4DC1(0);
        }
        if (local_18i->f02 >= 49 && local_18i->f02 <= 56) {
            D_00BEE208 = (local_18i->f02 & 1) * 250;
        }
        if (local_18i->f02 == 55) {
            func_005C00C8(local_18i->f14);
        }
        if (local_18i->f02 >= 60) {
            D_00BEE208 = 0;
            local_18i->f00 = 0xffff;
        }
        local_18i->f02++;
    }
}

/* @draft 0x004E6F5C ff7 func_004E6F5C */
void func_004E6F5C(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004E6F5C_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004E6F5C_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f0C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(7, D_00B38BC4);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_20g->f02 >= local_20g->f1A) {
        local_14p->f0A = 0x1000 / (local_20g->f18 - local_20g->f1A) * (local_20g->f02 - local_20g->f1A);
    }
    func_00662E1F(0, 0, 0);
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_14p, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_20g->f02 >= local_20g->f18) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E / local_20g->f12;
        local_20g->f02++;
    }
}

/* @draft 0x004E7142 ff7 func_004E7142 */
void func_004E7142(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004E7142_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004E7142_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f0C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(8, D_00B38BC4);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_20g->f02 >= local_20g->f1A) {
        local_14p->f0A = 128 - 128 / (local_20g->f18 - local_20g->f1A) * (local_20g->f02 - local_20g->f1A);
    }
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_14p, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_20g->f02 >= local_20g->f18) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E / 6;
        local_20g->f02++;
    }
}

/* @draft 0x004E731F ff7 func_004E731F */
void func_004E731F(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004E731F_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004E731F_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_20g->f10;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f0C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    local_Cj += local_20g->f0C >> 2;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(4, D_00B38BC4);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = local_20g->f16;
    if (local_20g->f02 >= local_20g->f1A) {
        local_14p->f0A = 128 - 128 / (local_20g->f18 - local_20g->f1A) * (local_20g->f02 - local_20g->f1A);
    }
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_14p, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_20g->f02 >= local_20g->f18) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E / 6;
        local_20g->f10 += local_20g->f12;
        local_20g->f12 -= local_20g->f12 / 6;
        local_20g->f02++;
    }
}

/* @draft 0x004E754C ff7 func_004E754C */
void func_004E754C(void)
{
    int local_94h[4];
    int local_84i[2];
    int local_7Cj[2];
    S_004E754C_m74 *local_74h;
    s16 local_70h[2];
    s16 local_6Ch;
    int local_68f;
    int local_64c;
    int local_60d;
    int unused_5Ca[3];
    int local_50a;
    s16 local_4C[2];
    s16 local_48o;
    int local_44p[8];
    int local_24a[4];
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_74h = (S_004E754C_m74 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)local_70h = *(Block8 *)((char *)D_00BD2828 + local_74h->f14 * 6892 + 358);
    local_68f = D_00B36680 - D_00BD2828[local_74h->f14].f166;
    local_64c = D_00B36682 - D_00BD2828[local_74h->f14].f168;
    local_60d = D_00B36684 - D_00BD2828[local_74h->f14].f16A;
    func_00663370((P_00A21A58 *)(int)&local_68f, (P_00A21A58 *)(int)&local_68f);
    local_50a = func_005D31B0((P_00A97BB4 *)D_00831250, (P_00A97BB4 *)(int)&local_68f, (P_00A21A58 *)(int)local_24a);
    func_005D3261(local_50a, (S_005D3261_C *)(int)local_44p, (S_005D3261_10 *)(int)local_24a);
    local_50a = local_74h->f0C / 3 * 2;
    local_4C[0] = 0;
    local_4C[1] = 0;
    local_48o = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_4C, (S_00663133_8 *)(int)local_94h);
    *(int *)((char *)local_84i + 2) = local_70h[0] + (local_50a * local_68f >> 12);
    *(int *)((char *)local_84i + 6) = local_70h[1] + (local_50a * local_64c >> 12) - D_00B37D2A + D_00B37D42;
    *(int *)((char *)local_7Cj + 2) = local_6Ch + (local_50a * local_60d >> 12);
    func_00661BF4((S_005D2B8F_C *)(int)local_44p, (S_00660E0B_8 *)(int)local_94h);
    local_8i = (local_74h->f0C << 12) / 840;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_94h, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_94h, (S_00660E0B_8 *)(int)local_94h);
    func_00663133((S_00663133_8 *)(int)local_94h);
    func_006631C7((S_00660E0B_8 *)(int)local_94h);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(6, D_00B38BC4);
    local_14n->f04 = 8;
    local_14n->f08 = 0;
    local_14n->f0A = 128;
    local_14n->f0C = 32;
    local_14n->f0E = (local_74h->f02 & 1) * 64;
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_14n, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_74h->f02 >= local_74h->f18) {
        local_74h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_74h->f02++;
    }
}

/* @draft 0x004E77E5 ff7 func_004E77E5 */
void func_004E77E5(void)
{
    S_004E77E5_m20 *local_20h;
    int unused_1C;
    int local_18e;
    int local_14p;
    s16 local_10o[2];
    s16 local_Cl[6];

    if (D_00DB2454) {
    } else {
        local_20h = (S_004E77E5_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_20h->f02) {
            func_004E80D5(local_20h->f14, &D_00B37D2A, &D_00B37D42);
            *(Block8 *)&D_00B36D98 = *(Block8 *)((char *)D_00BD2828 + D_00B37CC8 * 6892 + 358);
            local_20h->f10 = 840;
            local_20h->f12 = 466;
            *(Block8 *)&D_00B36680 = *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 358);
            *(Block8 *)D_00B36688 = *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 350);
            D_00B37D24 = D_00BD2828[local_20h->f14].f25;
            D_00BD2828[local_20h->f14].f25 |= 0x11;
            local_14p = 0;
            for (D_00B36D90 = 0; local_14p < 10; local_14p++) {
                if (local_14p == local_20h->f14) {
                    continue;
                }
                if (D_00BD2828[local_14p].f166 != D_00B36680) {
                    continue;
                }
                if (D_00BD2828[local_14p].f16A != D_00B36684) {
                    continue;
                }
                D_00B37D18[local_14p] = D_00BD2828[local_14p].f25;
                D_00BD2828[local_14p].f25 |= 0x11;
                D_00B37CD8[D_00B36D90] = local_14p;
                D_00B36D90++;
            }
            for (local_14p = 0; local_14p < D_00B36D90; local_14p++) {
                func_004E80D5(D_00B37CD8[local_14p], (s16 *)(int)local_10o, (s16 *)(int)local_Cl);
                if (local_10o[0] < D_00B37D2A) {
                    D_00B37D2A = local_10o[0];
                }
                if (local_Cl[0] > D_00B37D42) {
                    D_00B37D42 = local_Cl[0];
                }
            }
            local_20h->f02++;
        } else {
            local_10o[0] = 0;
            local_10o[1] = 0;
            local_Cl[0] = 0xff9c;
            func_004E2361(D_00B37CC8, 32, (P_009E5084 *)(int)local_10o, (P_00BADF18 *)&D_00B366B8);
            if (local_20h->f02 < 31) {
            } else if (local_20h->f02 < 36) {
                D_00BD2828[D_00B37CC8].f168 -= local_20h->f10;
                D_00B366BA -= local_20h->f10;
            } else if (local_20h->f02 < 48) {
            } else if (local_20h->f02 < 57) {
                D_00BD2828[D_00B37CC8].f168 += local_20h->f12;
            }
            if (local_20h->f02 < 8) {
            } else if (local_20h->f02 < 19) {
                *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 358) = *(Block8 *)&D_00B366B8;
                D_00BD2828[local_20h->f14].f168 -= -D_00B36682 + D_00B37D42;
            } else if (local_20h->f02 <= 44) {
                *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 358) = *(Block8 *)&D_00B366B8;
                D_00BD2828[local_20h->f14].f168 -= -D_00B36682 + D_00B37D42;
                D_00BD2828[local_20h->f14].f160 = func_0042937D(D_00B37CC8);
                if (local_20h->f02 == 30) {
                    D_00BD2828[local_20h->f14].f168 -= local_20h->f10;
                }
                if (local_20h->f02 == 44) {
                    *(Block8 *)((char *)local_20h + 4) = *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 358);
                    local_20h->f06 -= D_00B37D42;
                    D_00B38248 = (D_00B36680 - D_00BD2828[local_20h->f14].f166) / 5;
                    D_00B3824A = -D_00BD2828[local_20h->f14].f168 / 5;
                    D_00B3824C = (D_00B36684 - D_00BD2828[local_20h->f14].f16A) / 5;
                }
            } else if (local_20h->f02 < 50) {
                local_20h->f04 += D_00B38248;
                local_20h->f06 += D_00B3824A;
                local_20h->f08 += D_00B3824C;
                *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 358) = *(Block8 *)((char *)local_20h + 4);
                D_00BD2828[local_20h->f14].f168 += D_00B37D2A + D_00B37D42;
                D_00BD2828[local_20h->f14].f15E = 0x800;
            } else {
                *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 358) = *(Block8 *)&D_00B36680;
                D_00BD2828[local_20h->f14].f168 = D_00B37D2A;
                D_00BD2828[local_20h->f14].f15E = 0x800;
                D_00BD2828[local_20h->f14].f160 += (60 - local_20h->f02) * 128;
            }
            for (local_14p = 0; local_14p < D_00B36D90; local_14p++) {
                *(Block8 *)((char *)D_00BD2828 + D_00B37CD8[local_14p] * 6892 + 358) = *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 358);
                *(Block8 *)((char *)D_00BD2828 + D_00B37CD8[local_14p] * 6892 + 350) = *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 350);
            }
            if (local_20h->f02 >= 60) {
                D_00BD2828[D_00B37CC8].f168 = D_00B36D9A;
                *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 358) = *(Block8 *)&D_00B36680;
                *(Block8 *)((char *)D_00BD2828 + local_20h->f14 * 6892 + 350) = *(Block8 *)D_00B36688;
                if (!(D_00B37D24 & 0x10)) {
                    D_00BD2828[local_20h->f14].f25 &= 0xef;
                }
                if (!(D_00B37D24 & 1)) {
                    D_00BD2828[local_20h->f14].f25 &= 0xfe;
                }
                for (local_14p = 0; local_14p < D_00B36D90; local_14p++) {
                    local_18e = D_00B37CD8[local_14p];
                    *(Block8 *)((char *)D_00BD2828 + local_18e * 6892 + 358) = *(Block8 *)&D_00B36680;
                    *(Block8 *)((char *)D_00BD2828 + local_18e * 6892 + 350) = *(Block8 *)D_00B36688;
                    if (!(D_00B37D18[local_18e] & 0x10)) {
                        D_00BD2828[local_18e].f25 &= 0xef;
                    }
                    if (!(D_00B37D18[local_18e] & 1)) {
                        D_00BD2828[local_18e].f25 &= 0xfe;
                    }
                }
                local_20h->f00 = 0xffff;
            }
            local_20h->f02++;
        }
    }
}

/* @draft 0x004E80D5 ff7 func_004E80D5 */
void func_004E80D5(s16 arg0, s16 *arg1, s16 *arg2)
{
    int local_14i;
    int local_10e;
    int local_Ch;
    s16 local_8i[4];

    local_Ch = 0x7fff;
    local_14i = -0x8000;
    for (local_10e = 0; local_10e < D_00BD2828[arg0].f10; local_10e++) {
        func_005D2D70(arg0, local_10e, (P_00BADF18 *)(int)local_8i);
        if (local_8i[1] < local_Ch) {
            local_Ch = local_8i[1];
        }
        if (local_8i[1] > local_14i) {
            local_14i = local_8i[1];
        }
    }
    *arg1 = local_Ch;
    *arg2 = local_14i;
}

/* WHAT IT DOES: Directs the effect: it starts the parts of it by frame number.
 * HOW: A list of tests on the frame number of the slot. Frames 12 to 61 start sparks round the
 *      hand, 68 sizes the wave to the target and sets the flag 2 of the ten records D_00BE3A70,
 *      68 to 70 throw rays, 82 clears the flag, and 84 to 86 move the unit toward the target.
 *      Each empty if (0) is a test the compiler left out: no code of it is left, only a gap in
 *      the order the registers are used.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x004E8160 ff7 func_004E8160 */
void func_004E8160(void)
{
    int local_80i[8];
    S_004E8160_m60 *local_60j;
    S_004E8160_m5C *local_5Cm;
    S_004E8160_m58 *local_58;
    int local_54h;
    int local_50h;
    int local_4Ch;
    int local_48f;
    int local_44f;
    int local_40;
    int unused_3Cb;
    int local_38d;
    int local_34b;
    P_00A21A58 *local_30b;
    int local_2Cf;
    s16 local_28p[2];
    s16 local_24p;
    s16 local_20a[2];
    s16 local_1Ca[2];
    int local_18n;
    int local_14o;
    int local_10l;
    int unused_Co;
    S_004FAA1C_m14 *local_8i;
    s16 local_4i;

    local_28p[0] = 0;
    local_28p[1] = 0;
    local_24p = 0xff4c;
    func_004E2361(D_00B37CC8, 32, (P_009E5084 *)(int)local_28p, (P_00BADF18 *)&D_00B366B8);
    if (D_00DB2454) {
        return;
    }
    local_60j = (S_004E8160_m60 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_30b = func_00660AC0(0);
    if (!local_60j->f02) {
        local_5Cm = (S_004E8160_m5C *)(func_005BEBC0((int)func_004EA445) * 32 + (int)&D_00BECDC8[0].f00);
        local_5Cm->f0C = 0;
        local_5Cm->f0E = 150;
        local_5Cm->f10 = 0;
        func_004E1B95(32, 0x400);
    }
    if (local_60j->f02 == 12) {
        func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B366B8), 577);
    }
    if (local_60j->f02 >= 12 && local_60j->f02 <= 61) {
        local_38d = local_60j->f02 >> 2;
        if (local_38d > 8) {
            local_38d = 8;
        }
        for (local_2Cf = 0; local_2Cf < 6; local_2Cf++) {
            if (D_00BF756C >= 90) {
                break;
            }
            local_5Cm = (S_004E8160_m5C *)(func_005BEBC0((int)func_004EA610) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_5Cm + 4) = *(Block8 *)&D_00B366B8;
            local_48f = rand() % 0x1000 - 0x800;
            local_44f = rand() % 0x1000 - 0x800;
            local_40 = rand() % 0x1000 - 0x800;
            func_00663370((P_00A21A58 *)(int)&local_48f, (P_00A21A58 *)(int)&local_48f);
            local_34b = local_60j->f02 * 9 + rand() % 240 + 350;
            local_5Cm->f04 += local_34b * local_48f >> 12;
            local_5Cm->f06 += local_34b * local_44f >> 12;
            local_5Cm->f08 += local_34b * local_40 >> 12;
            local_5Cm->f0C = rand() % 100 + 210;
            local_5Cm->f0E = (local_60j->f02 >> 1) + rand() % 16 + 16;
            local_5Cm->f10 = (local_60j->f02 >> 1) + rand() % 26 + 22;
            local_5Cm->f12 = (local_60j->f02 >> 1) + rand() % 56 + 10;
            local_5Cm->f1A = 0x2710;
            local_5Cm->f18 = 0x2710;
        }
    }
    if (local_60j->f02 == 68) {
        for (local_2Cf = 0; local_2Cf < 10; local_2Cf++) {
            D_00BE3A70[local_2Cf].f0C |= 2;
        }
        func_005D2D70(local_60j->f14, D_00BD2828[local_60j->f14].f2B, (P_00BADF18 *)((int)local_60j + 4));
        local_2Cf = D_00BD2828[local_60j->f14].f12 + 300;
        if (local_2Cf < 1000) {
            local_2Cf = 1000;
        }
        if (local_2Cf > 0x76c) {
            local_2Cf = 0x76c;
        }
        local_60j->f0C = local_2Cf + (local_2Cf >> 1);
        local_20a[0] = local_60j->f04;
        local_20a[1] = local_60j->f08;
        local_1Ca[1] = local_2Cf * 2;
        local_1Ca[0] = local_1Ca[1];
        func_004E8FEA((S_004E8FEA_8 *)(int)local_20a, (S_004E8FEA_C *)D_00831270);
        func_005D2D70(D_00B37CC8, D_00BD2828[D_00B37CC8].f2B, (P_00BADF18 *)&D_00B36D98);
        D_00B38250 = (local_60j->f04 - D_00B36D98) / 3;
        D_00B38254 = (local_60j->f08 - D_00B36D9C) / 3;
        local_8i = func_005BFA10(7);
        local_8i->f10 = 26;
        local_8i->f0C = 0;
    }
    if (local_60j->f02 >= 68 && local_60j->f02 <= 70) {
        *(int *)&D_00B37BA0 = *(int *)&D_00B366B8;
        *(int *)&D_00B37BA4 = *(int *)&D_00B366BC;
        for (local_2Cf = 0; local_2Cf < 7; local_2Cf++) {
            local_58 = (S_004E8160_m58 *)(func_005BEBC0((int)func_004E39B4) * 32 + (int)&D_00BECDC8[0].f00);
            local_58->f1C = 10;
            local_58->f1E = 1;
            local_48f = rand() % 0x1000 - 0x800;
            local_44f = rand() % 0x1000 - 0x800;
            local_40 = rand() % 0x1000 - 0x800;
            func_00663370((P_00A21A58 *)(int)&local_48f, (P_00A21A58 *)(int)&local_48f);
            local_58->f04 = local_48f;
            local_58->f06 = local_44f;
            local_58->f08 = local_40;
            local_58->f0A = rand() % 96 + 126;
            local_58->f16 = (rand() % 300 + 1000) / local_58->f1C;
            local_58->f14 = local_58->f16;
            local_58->f18 = 0x1194;
            local_58->f1A = 0;
            local_18n = -local_44f - local_40;
            local_14o = local_48f - local_40;
            local_10l = local_48f + local_44f;
            func_00663370((P_00A21A58 *)(int)&local_18n, (P_00A21A58 *)(int)&local_18n);
            local_34b = rand() % 0x1000;
            func_005D3261(local_34b, (S_005D3261_C *)(int)local_80i, (S_005D3261_10 *)(int)&local_48f);
            func_00661763((S_005D2B8F_C *)(int)local_80i, (P_00A21A58 *)(int)&local_18n, (S_00661763_10 *)(int)&local_18n);
            local_58->f0C = local_18n;
            local_58->f0E = local_14o;
            local_58->f10 = local_10l;
        }
    }
    if (0) {
        /* left out by the compiler */
    }
    if (0) {
        /* left out by the compiler */
    }
    if (local_60j->f02 == 82) {
        for (local_2Cf = 0; local_2Cf < 10; local_2Cf++) {
            D_00BE3A70[local_2Cf].f0C &= 0xfffd;
        }
    }
    if (local_60j->f02 == 85) {
        local_5Cm = (S_004E8160_m5C *)(func_005BEBC0((int)func_004E9202) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_5Cm + 4) = *(Block8 *)((char *)local_60j + 4);
        local_5Cm->f0C = (local_60j->f0C * 3 << 12) / 1000;
    }
    if (local_60j->f02 == 89) {
        local_5Cm = (S_004E8160_m5C *)(func_005BEBC0((int)func_004EA264) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_5Cm + 4) = *(Block8 *)((char *)local_60j + 4);
        local_5Cm->f06 = 0;
        local_5Cm->f0E = (local_60j->f0C << 12) / 0x596 / 3;
        local_5Cm->f0C = local_5Cm->f0E;
        local_5Cm->f10 = rand() % 0x1000;
        local_5Cm->f18 = 18;
        local_5Cm->f1A = 12;
        for (local_2Cf = 0; local_2Cf < 3; local_2Cf++) {
            local_38d = rand() % 100;
            local_34b = local_60j->f0C + 100 + local_2Cf * (local_38d + 100) + rand() % 200;
            local_5Cm = (S_004E8160_m5C *)(func_005BEBC0((int)func_004EA062) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_5Cm + 4) = *(Block8 *)((char *)local_60j + 4);
            local_5Cm->f06 = -(local_2Cf * (local_38d * 4 + 700) + rand() % 650 + 500);
            local_5Cm->f0A = 0x8f5;
            local_5Cm->f0E = (local_34b << 12) / 0x4e2 / 3;
            local_5Cm->f0C = local_5Cm->f0E;
            local_5Cm->f10 = rand() % 0x1000;
            local_5Cm->f12 = rand() % 64 + 46;
            local_5Cm->f18 = 18;
            local_5Cm->f1A = 12;
        }
        func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_60j + 4)), 374);
    }
    if (local_60j->f02 >= 89 && local_60j->f02 <= 94) {
        local_34b = local_60j->f0C + (local_60j->f0C >> 1);
        local_38d = local_34b * 2;
        for (local_2Cf = 0; local_2Cf < 12; local_2Cf++) {
            local_4Ch = rand() % 3;
            local_58 = (S_004E8160_m58 *)(func_005BEBC0((int)func_004E9C8D) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_58 + 4) = *(Block8 *)((char *)local_60j + 4);
            local_58->f04 += rand() % local_38d - local_34b;
            local_58->f06 += -(rand() % (local_34b >> 2) + 450);
            local_58->f08 += rand() % local_38d - local_34b;
            local_58->f0E = -(rand() % 240 + 380);
            local_58->f12 = rand() % 16 + 24;
            local_58->f10 = rand() % 0x1000;
            local_58->f0C = local_58->f10;
            local_58->f0A = local_58->f0C;
            local_58->f16 = rand() % 180 + 96;
            local_58->f1A = rand() % 200 + 78;
            local_50h = (D_00831288[local_4Ch] << 12) / D_00831278[local_4Ch];
            local_54h = rand() % 0x1600 + 0x500;
            local_58->f14 = local_50h * local_54h >> 12;
            local_58->f18 = local_4Ch;
            local_58->f1C = rand() % 10 + 12;
            local_58->f1E = local_58->f1C - 6;
        }
    }
    if (local_60j->f02 == 89) {
        local_5Cm = (S_004E8160_m5C *)(func_005BEBC0((int)func_004E951C) * 32 + (int)&D_00BECDC8[0].f00);
        local_5Cm->f14 = local_60j->f14;
    }
    if (local_60j->f02 == 11 || local_60j->f02 == 69) {
        func_005BE400(D_00B37CC8);
    }
    if (local_60j->f02 >= 82 && local_60j->f02 <= 87) {
        func_005BE400(D_00B37CC8);
    }
    if (local_60j->f02 >= 85 && local_60j->f02 <= 94) {
        D_00BEE208 = (local_60j->f02 & 1) * 340;
    }
    if (local_60j->f02 >= 84 && local_60j->f02 <= 86) {
        D_00BD2828[D_00B37CC8].f166 += D_00B38250;
        D_00BD2828[D_00B37CC8].f16A += D_00B38254;
    }
    if (local_60j->f02 == 82) {
        local_5Cm = (S_004E8160_m5C *)(func_005BEBC0((int)func_004E9300) * 32 + (int)&D_00BECDC8[0].f00);
        local_5Cm->f18 = D_00B366C8;
        local_5Cm->f1A = 10;
        D_00B366D0[D_00B366C8].f08 = 0;
        D_00B366D0[D_00B366C8].f04 = 0;
        D_00B366D0[D_00B366C8].f00 = 0;
        D_00B366D0[D_00B366C8].f0C = 15;
        D_00B366C8++;
        if (D_00B366C8 >= 8) {
            D_00B366C8 = 0;
        }
        D_00B366D0[D_00B366C8].f08 = 0;
        D_00B366D0[D_00B366C8].f04 = 0;
        D_00B366D0[D_00B366C8].f00 = 0;
        D_00B366D0[D_00B366C8].f0C = 15;
        D_00B366C8++;
        if (D_00B366C8 >= 8) {
            D_00B366C8 = 0;
        }
        D_00B366D0[D_00B366C8].f08 = 0;
        D_00B366D0[D_00B366C8].f04 = 0;
        D_00B366D0[D_00B366C8].f00 = 0;
        D_00B366D0[D_00B366C8].f0C = 15;
        D_00B366C8++;
        if (D_00B366C8 >= 8) {
            D_00B366C8 = 0;
        }
        func_004E1638();
    }
    if (local_60j->f02 < 16) {
        D_00BF757A = 0;
        D_00BF7579 = D_00BF757A;
        D_00BF7578 = D_00BF7579;
        local_4i = local_60j->f02 * 128;
    } else if (local_60j->f02 >= 117) {
        local_4i = 0x800 - (local_60j->f02 - 117) * 256;
    } else {
        local_4i = 0x800;
    }
    if (local_60j->f02 >= 125) {
        D_00BEE208 = 0;
        local_4i = 0;
        local_60j->f00 = 0xffff;
        D_00BEC99C = 0;
        if (D_008311A4 >= 0) {
            func_00429868(D_008311A4);
            D_008311A4 = -1;
        }
    }
    D_00BF757C = local_4i;
    local_60j->f02++;
}

/* @draft 0x004E8FEA ff7 func_004E8FEA */
void func_004E8FEA(S_004E8FEA_8 *arg0, S_004E8FEA_C *arg1)
{
    S_00428FFC_mC *local_50j;
    S_004A9F41_m10 *local_4Cj;
    int local_48h[4];
    int local_38e[2];
    int local_30g[2];
    int local_28;
    int local_24e;
    int unused_20n;
    int local_1Cf;
    s16 local_18p[2];
    s16 local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24e = arg0->f04 / arg1->f04;
    local_28 = arg0->f06 / arg1->f06;
    local_1Cf = D_00BD2828[D_00B37CC8].f160 + 0x800 & 0xfff;
    if (local_1Cf) {
        local_18p[0] = 0x400;
        local_18p[1] = 0x800;
        local_14a = 0;
        *(int *)((char *)local_38e + 2) = arg0->f00 / local_24e;
        *(int *)((char *)local_38e + 6) = -(arg0->f02 / local_28);
    } else {
        local_18p[0] = 0x400;
        local_18p[1] = 0;
        local_14a = 0;
        *(int *)((char *)local_38e + 2) = -(arg0->f00 / local_24e);
        *(int *)((char *)local_38e + 6) = arg0->f02 / local_28;
    }
    *(int *)((char *)local_30g + 2) = 512;
    func_0066239E((P_00B3F1F0 *)(int)local_18p, (S_00663133_8 *)(int)local_48h);
    local_10n = 0x1000 / local_24e;
    local_8h = 0x1000 / local_28;
    local_Cj = 1;
    func_00662E50((S_005D2B8F_C *)(int)local_48h, (P_00A97BB4 *)(int)&local_10n);
    func_00663133((S_00663133_8 *)(int)local_48h);
    func_006631C7((S_00660E0B_8 *)(int)local_48h);
    if (D_0099F688 && *(int *)D_0099F688) {
        local_50j = (S_00428FFC_mC *)*(int *)D_0099F688;
        local_4Cj = func_0042989E();
        if (local_4Cj) {
            local_4Cj->f00 = 1;
            local_4Cj->f04 = func_005E37AE(1, local_50j);
            func_006612A9((S_00663133_8 *)(int)local_48h, (S_006612A9_C *)((int)local_4Cj + 136));
            local_4Cj->fC8 = 1;
            local_4Cj->fCC = 12;
            local_4Cj->fD0 = 1;
            local_4Cj->fD0 = 4;
            local_4Cj->fDC = 0;
            local_4Cj->fE0 = 0;
            local_4Cj->fE4 = arg1->f04;
            local_4Cj->fE8 = arg1->f06;
            local_4Cj->f10C = 1;
            local_4Cj->f110 = 1;
            D_008311A4 = local_4Cj->f114;
        }
    }
}

/* @draft 0x004E9202 ff7 func_004E9202 */
void func_004E9202(void)
{
    S_004E9202_mC *local_Cb;
    int local_8;
    S_005D1B14_8 *local_4i;

    local_Cb = (S_004E9202_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = local_Cb->f0C * D_008311F0[local_Cb->f02] >> 12;
    func_005D2AB4((P_009E5084 *)((int)local_Cb + 4), local_8, -(local_8 >> 4));
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(5, D_00B38BC4);
    local_4i->f04 = 136;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_4i, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_Cb->f02 >= 2) {
        local_Cb->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_Cb->f02++;
    }
}

/* @draft 0x004E9300 ff7 func_004E9300 */
void func_004E9300(void)
{
    S_004E9300_m40 *local_40k;
    int unused_3Cg;
    int local_38h;
    int local_34f;
    int unused_30a;
    int local_2Cg;
    int unused_28n[2];
    int local_20c;
    int unused_1Co;
    S_004E9300_m18 *local_18a;
    int unused_14j;
    int local_10o[2];
    int local_8h;
    int local_4i;

    local_40k = (S_004E9300_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18a = (S_004E9300_m18 *)func_00660AC0(0);
    local_38h = local_40k->f18 * 216 + (int)&D_00B366D0[0].f00;
    local_2Cg = (local_40k->f18 + 1) * 216 + (int)&D_00B366D0[0].f00;
    local_34f = (local_40k->f18 + 2) * 216 + (int)&D_00B366D0[0].f00;
    local_20c = local_40k->f18 * 384 + (int)D_00B36EA0;
    local_4i = (local_40k->f18 + 1) * 384 + (int)D_00B36EA0;
    local_8h = (local_40k->f18 + 2) * 384 + (int)D_00B36EA0;
    if (!D_00DB2454 && local_40k->f02 < local_40k->f1A) {
        local_18a->f34 = 0xff56;
        local_18a->f36 = 0;
        local_18a->f38 = 0xff7e;
        func_004E2361(D_00B37CC8, 32, (P_009E5084 *)((int)local_18a + 52), (P_00BADF18 *)(int)local_10o);
        func_004E16F4(0, (S_004E16F4_C *)(int)local_10o);
        local_18a->f34 = 0xff92;
        local_18a->f36 = 0xff88;
        local_18a->f38 = 0xff7e;
        func_004E2361(D_00B37CC8, 32, (P_009E5084 *)((int)local_18a + 52), (P_00BADF18 *)(int)local_10o);
        func_004E16F4(1, (S_004E16F4_C *)(int)local_10o);
        local_18a->f34 = 0xff92;
        local_18a->f36 = 120;
        local_18a->f38 = 0xff7e;
    }
    if (!local_40k->f02) {
        local_40k->f02++;
    } else {
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        func_004E19BF();
        if (D_00DB2454) {
        } else {
            if (local_40k->f02 >= local_40k->f1A) {
                D_00B38BC0++;
                if (D_00B38BC0 >= D_00B37D00[0] - 1) {
                    local_40k->f00 = 0xffff;
                }
            }
            local_40k->f02++;
        }
    }
}

/* @draft 0x004E951C ff7 func_004E951C */
void func_004E951C(void)
{
    int local_48j[8];
    S_004E951C_m28 *local_28h;
    int unused_24b;
    int local_20g;
    int local_1Ch;
    s16 local_18b[2];
    s16 local_14p;
    s16 local_10a[2];
    s16 local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_28h = (S_004E951C_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_28h->f02) {
            *(Block8 *)&D_00B36680 = *(Block8 *)((char *)D_00BD2828 + local_28h->f14 * 6892 + 358);
            *(Block8 *)D_00B36688 = *(Block8 *)((char *)D_00BD2828 + local_28h->f14 * 6892 + 350);
            D_00B37D24 = D_00BD2828[local_28h->f14].f25;
            D_00BD2828[local_28h->f14].f25 |= 0x11;
            local_1Ch = 0;
            for (D_00B36D90 = 0; local_1Ch < 10; local_1Ch++) {
                if (local_1Ch == local_28h->f14) {
                    continue;
                }
                if (D_00BD2828[local_1Ch].f166 != D_00B36680) {
                    continue;
                }
                if (D_00BD2828[local_1Ch].f16A != D_00B36684) {
                    continue;
                }
                D_00B37D18[local_1Ch] = D_00BD2828[local_1Ch].f25;
                D_00BD2828[local_1Ch].f25 |= 0x11;
                D_00B37CD8[D_00B36D90] = local_1Ch;
                D_00B36D90++;
            }
            func_004E80D5(local_28h->f14, &D_00B37D28, (s16 *)D_00B37D40);
            func_005D2D70(local_28h->f14, D_00BD2828[local_28h->f14].f2B, (P_00BADF18 *)&D_00B37CD0);
            local_28h->f0C = rand() % 180 + 168;
            local_28h->f0E = rand() % 208 + 150;
            local_28h->f10 = -(rand() % 100 + 650);
            local_28h->f12 = rand() % 14 + 38;
            D_00B3824A = D_00B36682;
            local_28h->f02++;
        } else {
            D_00B3824A += local_28h->f10;
            local_28h->f10 += local_28h->f12;
            local_28h->f12 += local_28h->f12 >> 4;
            D_00BD2828[local_28h->f14].f15E += local_28h->f0C;
            D_00BD2828[local_28h->f14].f162 += local_28h->f0E;
            func_00662598((P_009E5084 *)(local_28h->f14 * 0x1aec + (int)&D_00BD2828[0].f15E), (S_005D2B8F_C *)(int)local_48j);
            local_18b[0] = D_00B37CD0 - D_00B36680;
            local_18b[1] = D_00B37CD2 - D_00B36682;
            local_14p = D_00B37CD4 - D_00B36684;
            func_006617FF((S_005D2B8F_C *)(int)local_48j, (P_009E5084 *)(int)local_18b, (P_00BADF18 *)(int)local_8h);
            local_10a[0] = D_00B36680 + local_18b[0] - local_8h[0];
            local_10a[1] = D_00B36682 + local_18b[1] - local_8h[1] + D_00B3824A - D_00B37CD2;
            local_Cj = D_00B36684 + local_14p - local_4i;
            if (D_00B3824A < D_00B36682 && local_28h->f0C) {
                *(Block8 *)((char *)D_00BD2828 + local_28h->f14 * 6892 + 358) = *(Block8 *)local_10a;
            } else if (local_28h->f0C && local_28h->f0E) {
                *(Block8 *)((char *)D_00BD2828 + local_28h->f14 * 6892 + 358) = *(Block8 *)&D_00B36680;
                D_00BD2828[local_28h->f14].f168 = D_00B37D2A;
                D_00BD2828[local_28h->f14].f15E = 0x800;
                D_00BD2828[local_28h->f14].f160 = (local_28h->f0C + local_28h->f0E) * 4;
                D_00BD2828[local_28h->f14].f162 = 0;
                local_28h->f0E = 0;
                local_28h->f0C = 0;
                func_005C00C8(local_28h->f14);
            }
            if (local_28h->f0E < 6) {
                D_00BEE208 = (local_28h->f02 & 1) * 300;
                local_28h->f0E++;
            } else if (local_28h->f0E < 8 && !(local_28h->f02 & 1)) {
                D_00BEE208 = 0;
            }
            for (local_1Ch = 0; local_1Ch < D_00B36D90; local_1Ch++) {
                *(Block8 *)((char *)D_00BD2828 + D_00B37CD8[local_1Ch] * 6892 + 358) = *(Block8 *)((char *)D_00BD2828 + local_28h->f14 * 6892 + 358);
                *(Block8 *)((char *)D_00BD2828 + D_00B37CD8[local_1Ch] * 6892 + 350) = *(Block8 *)((char *)D_00BD2828 + local_28h->f14 * 6892 + 350);
            }
            if (local_28h->f02 >= 31) {
                D_00BEE208 = 0;
                *(Block8 *)((char *)D_00BD2828 + local_28h->f14 * 6892 + 358) = *(Block8 *)&D_00B36680;
                *(Block8 *)((char *)D_00BD2828 + local_28h->f14 * 6892 + 350) = *(Block8 *)D_00B36688;
                if (!(D_00B37D24 & 0x10)) {
                    D_00BD2828[local_28h->f14].f25 &= 0xef;
                }
                if (!(D_00B37D24 & 1)) {
                    D_00BD2828[local_28h->f14].f25 &= 0xfe;
                }
                for (local_1Ch = 0; local_1Ch < D_00B36D90; local_1Ch++) {
                    local_20g = D_00B37CD8[local_1Ch];
                    *(Block8 *)((char *)D_00BD2828 + local_20g * 6892 + 358) = *(Block8 *)&D_00B36680;
                    *(Block8 *)((char *)D_00BD2828 + local_20g * 6892 + 350) = *(Block8 *)D_00B36688;
                    if (!(D_00B37D18[local_20g] & 0x10)) {
                        D_00BD2828[local_20g].f25 &= 0xef;
                    }
                    if (!(D_00B37D18[local_20g] & 1)) {
                        D_00BD2828[local_20g].f25 &= 0xfe;
                    }
                }
                local_28h->f00 = 0xffff;
            }
            local_28h->f02++;
        }
    }
}

/* @draft 0x004E9C8D ff7 func_004E9C8D */
void func_004E9C8D(void)
{
    int local_6Cl[4];
    int local_5Cm[2];
    int local_54g[2];
    S_004E9C8D_m4C *local_4Ck;
    int local_48e;
    int local_44f;
    s16 local_40[2];
    s16 local_3Ch;
    int local_38a[4];
    int local_28c[2];
    int local_20p[2];
    int local_18a;
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_4Ck = (S_004E9C8D_m4C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40[0] = local_4Ck->f0C;
    local_40[1] = 0;
    local_3Ch = local_4Ck->f10;
    func_0066239E((P_00B3F1F0 *)(int)local_40, (S_00663133_8 *)(int)local_6Cl);
    *(int *)((char *)local_5Cm + 2) = local_4Ck->f04;
    *(int *)((char *)local_5Cm + 6) = local_4Ck->f06;
    *(int *)((char *)local_54g + 2) = local_4Ck->f08;
    local_8i = local_4Ck->f14;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_6Cl, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_6Cl, (S_00660E0B_8 *)(int)local_6Cl);
    func_00663133((S_00663133_8 *)(int)local_6Cl);
    func_006631C7((S_00660E0B_8 *)(int)local_6Cl);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(D_00831260[local_4Ck->f18], D_00B38BC4);
    local_14n->f04 = 128;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 32;
    local_14n->f0E = 0;
    func_00662E1F(0, 0, 0);
    func_005D1AEA(func_00429924(D_008311A4));
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_14n, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    local_44f = D_00BE3EF8 ? 0x184000 : 0x168000;
    local_44f += 0x1b000;
    local_48e = D_00B37BC0 & 0x7fffffff;
    if (1) {
        local_40[0] = 0;
        local_40[1] = local_4Ck->f0A;
        local_3Ch = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_40, (S_00663133_8 *)(int)local_38a);
        *(int *)((char *)local_28c + 2) = local_4Ck->f04;
        *(int *)((char *)local_28c + 6) = 0;
        *(int *)((char *)local_20p + 2) = local_4Ck->f08;
        if (local_4Ck->f02 < local_4Ck->f1C - 4) {
            local_18a = local_4Ck->f14;
        } else {
            local_18a = local_4Ck->f14 - local_4Ck->f14 / 4 * (local_4Ck->f02 - (local_4Ck->f1C - 4));
        }
        local_8i = local_18a;
        local_10o = local_8i;
        local_Ck = 0;
        func_00662E50((S_005D2B8F_C *)(int)local_38a, (P_00A97BB4 *)(int)&local_10o);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_38a, (S_00660E0B_8 *)(int)local_38a);
        func_00663133((S_00663133_8 *)(int)local_38a);
        func_006631C7((S_00660E0B_8 *)(int)local_38a);
        local_14n = (S_005D1B14_8 *)func_00660AC0(0);
        local_14n->f00 = func_00688905(D_00831260[local_4Ck->f18], D_00B38BC4);
        local_14n->f04 = 128;
        local_14n->f08 = 0;
        local_14n->f0A = 0x1000;
        local_14n->f0C = 32;
        local_14n->f0E = 0;
        func_00662E1F(0, 0, 0);
        D_00B37BC0 = (int)func_005D1B14(local_14n, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B37BC0);
    }
    if (local_4Ck->f06 > 0) {
        local_4Ck->f00 = 0xffff;
    }
    if (local_4Ck->f02 >= local_4Ck->f1C) {
        local_4Ck->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4Ck->f06 += local_4Ck->f0E;
        local_4Ck->f0E += local_4Ck->f12;
        local_4Ck->f12 += local_4Ck->f12 >> 4;
        local_4Ck->f0C += local_4Ck->f16;
        local_4Ck->f10 += local_4Ck->f1A;
        local_4Ck->f02++;
    }
}

/* @draft 0x004EA062 ff7 func_004EA062 */
void func_004EA062(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004EA062_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004EA062_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_20g->f10;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f0C;
    local_10a = local_8h;
    local_Cj = local_20g->f0A;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(12, D_00B38BC4);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_20g->f02 >= local_20g->f1A) {
        local_14p->f0A = 0x1000 / (local_20g->f18 - local_20g->f1A) * (local_20g->f02 - local_20g->f1A);
    }
    func_00662E1F(0, 0, 0);
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_14p, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_20g->f02 >= local_20g->f18) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E / 6;
        local_20g->f10 += local_20g->f12;
        local_20g->f02++;
    }
}

/* @draft 0x004EA264 ff7 func_004EA264 */
void func_004EA264(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004EA264_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004EA264_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_20g->f10;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f0C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(11, D_00B38BC4);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_20g->f02 >= local_20g->f1A) {
        local_14p->f0A = 128 - 128 / (local_20g->f18 - local_20g->f1A) * (local_20g->f02 - local_20g->f1A);
    }
    D_00B366C0 = (S_00441CD3_m80 *)func_005D1B14(local_14p, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B366C0);
    if (local_20g->f02 >= local_20g->f18) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E / 6;
        local_20g->f02++;
    }
}

/* @draft 0x004EA445 ff7 func_004EA445 */
void func_004EA445(void)
{
    S_004EA445_m1C *local_1Ck;
    int local_18f;
    int local_14d;
    P_00A21A58 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_1Ck = (S_004EA445_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10c = func_00660AC0(0);
    if (local_1Ck->f02 < 12) {
        if (!D_00DB2454) {
            local_1Ck->f02++;
        }
    } else {
        if (local_1Ck->f02 >= 84) {
            local_4i = (local_1Ck->f02 - 84) * 0x400;
        } else {
            local_4i = 0;
        }
        local_Ch = 0x108888;
        local_14d = 0x404;
        func_00662E1F(0, 0, 0);
        func_0066BCF7((S_0066BCF7_8 *)(int)&local_Ch, local_4i, (P_00A76A28 *)(int)&local_18f);
        func_0066BCF7((S_0066BCF7_8 *)(int)&local_14d, local_4i, (P_00A76A28 *)(int)&local_8g);
        func_005D2AB4((P_009E5084 *)&D_00B366B8, local_1Ck->f0C, -(local_1Ck->f0C >> 4));
        func_004E383E((S_004E383E_8 *)local_10c, 32, local_18f, local_8g);
        if (local_1Ck->f02 >= 88) {
            local_1Ck->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            if (local_1Ck->f02 < 18) {
                local_1Ck->f0C += local_1Ck->f0E;
            } else if (local_1Ck->f02 < 68) {
                local_1Ck->f0C += func_00661FF8(local_1Ck->f10) * 240 >> 12;
                local_1Ck->f10 += 380;
            } else {
                local_1Ck->f0C -= local_1Ck->f0C >> 3;
                if (local_1Ck->f0C < 0) {
                    local_1Ck->f0C = 0;
                }
            }
            local_1Ck->f02++;
        }
    }
}

/* @draft 0x004EA610 ff7 func_004EA610 */
void func_004EA610(void)
{
    int local_38j;
    S_004EA610_m34 *local_34h;
    s16 local_30i[2];
    s16 local_2Ci;
    int local_28;
    int local_24e;
    int local_20b;
    int unused_1Cp[2];
    int local_14a;
    int local_10n;
    S_004EA610_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_34h = (S_004EA610_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28 = D_00B366B8 - local_34h->f04;
    local_24e = D_00B366BA - local_34h->f06;
    local_20b = D_00B366BC - local_34h->f08;
    local_10n = func_00663370((P_00A21A58 *)(int)&local_28, (P_00A21A58 *)(int)&local_28);
    local_10n = func_006631F6(local_10n);
    local_30i[0] = local_34h->f04 + (-local_34h->f0C * local_28 >> 12);
    local_30i[1] = local_34h->f06 + (-local_34h->f0C * local_24e >> 12);
    local_2Ci = local_34h->f08 + (-local_34h->f0C * local_20b >> 12);
    local_14a = (local_34h->f12 + 56) * 256 | 0x200020;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_Cj = (S_004EA610_mC *)func_00666D07();
    local_8h = func_00667605((P_00A9D7E0 *)((int)local_34h + 4), (int)&local_4i, (int *)(int)&local_38j);
    func_0066762B((S_00667052_8 *)(int)local_30i, (int)&local_4i, (int *)(int)&local_38j);
    local_Cj->f0C = local_14a;
    local_Cj->f04 = local_14a;
    local_Cj->f00 = local_Cj->f00 & 0xffffff | 0x4000000;
    *(u8 *)((char *)local_Cj + 7) = 82;
    func_00669EEE((S_00669EEE_m64 *)local_Cj);
    local_34h->f18 = local_34h->f1A;
    local_34h->f1A = local_10n;
    if (local_10n < 60 || (local_34h->f18 < local_34h->f1A || local_34h->f0C < 0)) {
        local_34h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_34h->f04 += local_34h->f10 * local_28 >> 12;
        local_34h->f06 += local_34h->f10 * local_24e >> 12;
        local_34h->f08 += local_34h->f10 * local_20b >> 12;
        local_34h->f0C -= local_34h->f0E;
        local_34h->f0E += local_34h->f0E >> 3;
        local_34h->f12++;
        local_34h->f02++;
    }
}

/* @draft 0x004EA889 ff7 func_004EA889 */
int func_004EA889(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    for (local_8 = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8++;
            if (local_8 == 1) {
                local_Cb = local_4i;
            }
        }
    }
    return local_Cb;
}
