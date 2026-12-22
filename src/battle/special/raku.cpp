#include "game.h"

/* @draft 0x0054D660 ff7 func_0054D660 */
void func_0054D660(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B6069C) {
        local_E4o = 14;
        local_4i = (S_00428FFC_mC *)D_0089C658;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/RAKU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B6069C, local_18e);
    }
}

/* @draft 0x0054D6F0 ff7 func_0054D6F0 */
void func_0054D6F0(int arg0, int arg1)
{
    func_0054D705(arg0, arg1);
}

/* @draft 0x0054D705 ff7 func_0054D705 */
void func_0054D705(int arg0, int arg1)
{
    func_0054D660();
    func_005BFCAE(arg0, arg1, 4, (int)func_0054D73A);
    func_00430CA2(214, arg1, 64);
}

/* @draft 0x0054D73A ff7 func_0054D73A */
void func_0054D73A(int arg0, int arg1)
{
    S_0054D73A_m4 *local_4i;

    local_4i = (S_0054D73A_m4 *)(func_005BEBC0((int)func_0054D7B0) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f30, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1A = arg0;
}

/* @draft 0x0054D7B0 ff7 func_0054D7B0 */
void func_0054D7B0(void)
{
    int unused_54c[13];
    S_0054D7B0_m20 *local_20f;
    int unused_1Cc;
    s16 local_18c;
    int unused_14k[2];
    S_0054D7B0_mC *local_Cj;
    int unused_8l[2];

    local_Cj = (S_0054D7B0_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cj->f02) {
            local_20f = (S_0054D7B0_m20 *)(func_005BEBC0((int)func_0054DA66) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cj->f1A, D_00BD2828[local_Cj->f1A].f2B, (P_00BADF18 *)((int)local_20f + 4));
            local_20f->f06 = 0xf830;
            local_20f->f0E = 100;
        }
        if (local_Cj->f02 == 4) {
            for (local_18c = 0; local_18c < 5; local_18c++) {
                local_20f = (S_0054D7B0_m20 *)(func_005BEBC0((int)func_0054D993) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_Cj->f1A, D_00BD2828[local_Cj->f1A].f2B, (P_00BADF18 *)((int)local_20f + 4));
                local_20f->f04 += rand() % 800 - 400;
                local_20f->f06 += rand() % 400 - 800;
                local_20f->f08 += rand() % 800 - 400;
            }
        }
        if (local_Cj->f02 == 5 || local_Cj->f02 == 20) {
            func_005BEBC0((int)func_0054E5A7);
        }
        if (local_Cj->f02 == 5) {
            func_005C00C8(local_Cj->f1A);
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 50) {
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054D993 ff7 func_0054D993 */
void func_0054D993(void)
{
    S_0054D993_m4 *local_4i;

    local_4i = (S_0054D993_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C780 = func_00688985(11, D_00B6069C);
    D_0089C784 = func_00688945(11, D_00B6069C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_0089C78C = local_4i->f02;
    D_00B60674 = func_005D1F6B((S_005D1F6B_8 *)&D_0089C780, D_00BD27D8 + 112, 12, D_00B60674);
    if (D_00DB2454) {
    } else if (D_0089C780) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089C780->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054DA66 ff7 func_0054DA66 */
void func_0054DA66(void)
{
    s16 local_60j[2];
    s16 local_5Ck;
    int local_58e[4];
    int local_48c[2];
    int local_40e[2];
    S_0054DA66_m38 *local_38b;
    s16 local_34a;
    int unused_30j[3];
    S_0054DFD5_m24 *local_24l;
    int unused_20g[8];

    local_24l = (S_0054DFD5_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C818 = func_00688905(0, D_00B6069C);
    local_5Ck = 0;
    local_60j[1] = local_5Ck;
    local_60j[0] = local_60j[1];
    func_00662598((P_009E5084 *)(int)local_60j, (S_005D2B8F_C *)(int)local_58e);
    func_00662E50((S_005D2B8F_C *)(int)local_58e, (P_00A97BB4 *)D_0089C808);
    *(int *)((char *)local_48c + 2) = local_24l->f04;
    *(int *)((char *)local_48c + 6) = local_24l->f06;
    *(int *)((char *)local_40e + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58e, (S_00660E0B_8 *)(int)local_58e);
    func_00663133((S_00663133_8 *)(int)local_58e);
    func_006631C7((S_00660E0B_8 *)(int)local_58e);
    D_00B60674 = func_005D1B14((S_005D1B14_8 *)&D_0089C818, D_00BD27D8 + 112, 12, D_00B60674);
    if (D_00DB2454) {
    } else {
        local_24l->f0E += 30;
        local_24l->f06 += local_24l->f0E;
        local_24l->f02++;
        if (local_24l->f02 == 5) {
            local_24l->f00 = 0xffff;
            for (local_34a = 0; local_34a < 2; local_34a++) {
                local_38b = (S_0054DA66_m38 *)(func_005BEBC0((int)func_0054DFD5) * 32 + (int)&D_00BECDC8[0].f00);
                local_38b->f04 = local_24l->f04;
                local_38b->f06 = local_24l->f06;
                local_38b->f08 = local_24l->f08;
                local_38b->f0C = local_34a ? -50 : 50;
                local_38b->f0E = 0xff74;
                local_38b->f10 = rand() % 200 - 100;
                local_38b->f16 = 0;
                local_38b->f18 = local_34a ? -100 : 100;
                local_38b->f14 = local_34a;
            }
            func_0054DC7A(local_24l, -140);
        }
    }
}

/* @draft 0x0054DC7A ff7 func_0054DC7A */
void func_0054DC7A(S_0054DFD5_m24 *arg0, s16 arg1)
{
    S_0054DC7A_m10 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    for (local_Cd = 0; local_Cd < 6; local_Cd++) {
        local_10i = (S_0054DC7A_m10 *)(func_005BEBC0((int)func_0054DD7A) * 32 + (int)&D_00BECDC8[0].f00);
        local_10i->f04 = arg0->f04;
        local_10i->f06 = arg0->f06;
        local_10i->f08 = arg0->f08;
        local_8e = rand() % 100 + 100;
        local_4i = rand() % 0x1000;
        local_10i->f0C = func_00661FBD(local_4i) * local_8e >> 12;
        local_10i->f10 = func_00661FF8(local_4i) * local_8e >> 12;
        local_10i->f0E = arg1;
        local_10i->f14 = rand() % 16;
    }
}

/* @draft 0x0054DD7A ff7 func_0054DD7A */
void func_0054DD7A(void)
{
    s16 local_Cb[2];
    s16 local_8;
    S_0054DD7A_m4 *local_4i;

    local_4i = (S_0054DD7A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C770 = func_00688985(13, D_00B6069C);
    D_0089C774 = func_00688945(13, D_00B6069C);
    local_Cb[1] = 0;
    local_Cb[0] = local_Cb[1];
    local_8 = local_4i->f02 * 256;
    func_0054DEDA((P_009E5084 *)((int)local_4i + 4), (P_009E5084 *)(int)local_Cb, 0x1800);
    D_0089C77C = local_4i->f14;
    D_00B60674 = func_005D1F6B((S_005D1F6B_8 *)&D_0089C770, D_00BD27D8 + 112, 12, D_00B60674);
    if (D_00DB2454) {
    } else {
        local_4i->f0E += 40;
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (local_4i->f06 > 0) {
            local_4i->f06 = -local_4i->f06;
            local_4i->f0E = -local_4i->f0E;
        }
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054DEDA ff7 func_0054DEDA */
S_0054E26E_m64 *func_0054DEDA(P_009E5084 *arg0, P_009E5084 *arg1, s16 arg2)
{
    int local_4i;

    Matrix local_24e = {0, 0, 0,  0, 0, 0,  0, 0, 0};
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C(arg0, (P_00A21A58 *)(int)(char *)((char *)&local_24e + 18), (int *)(int)&local_4i);
    *(s16 *)((char *)&local_24e + 16) = arg2;
    *(s16 *)((char *)&local_24e + 8) = *(s16 *)((char *)&local_24e + 16);
    *(s16 *)&local_24e = *(s16 *)((char *)&local_24e + 8);
    func_006619F6((S_00663133_8 *)(int)&local_24e, (S_005D2B8F_C *)D_00BEE1E0);
    func_00662598(arg1, (S_005D2B8F_C *)D_00B60678);
    func_006619F6((S_00663133_8 *)(int)&local_24e, (S_005D2B8F_C *)D_00B60678);
    func_00663133((S_00663133_8 *)(int)&local_24e);
    func_006631C7((S_00660E0B_8 *)(int)&local_24e);
    D_00B6068A = *(int *)((char *)&local_24e + 18);
    D_00B6068E = *(int *)((char *)&local_24e + 22);
    D_00B60692 = *(int *)((char *)&local_24e + 26);
    return (S_0054E26E_m64 *)D_00B60678;
}

/* @draft 0x0054DFD5 ff7 func_0054DFD5 */
void func_0054DFD5(void)
{
    s16 local_60j[2];
    s16 local_5Ck;
    int local_58e[4];
    int local_48c[2];
    int local_40e[2];
    S_0054DFD5_m38 *local_38b;
    s16 local_34a;
    int unused_30j[3];
    S_0054DFD5_m24 *local_24l;
    int unused_20g[8];

    local_24l = (S_0054DFD5_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C7F0 = func_00688905(0, D_00B6069C);
    local_60j[1] = 0;
    local_60j[0] = local_60j[1];
    local_5Ck = local_24l->f16;
    func_00662598((P_009E5084 *)(int)local_60j, (S_005D2B8F_C *)(int)local_58e);
    func_00662E50((S_005D2B8F_C *)(int)local_58e, (P_00A97BB4 *)D_0089C7E0);
    *(int *)((char *)local_48c + 2) = local_24l->f04;
    *(int *)((char *)local_48c + 6) = local_24l->f06;
    *(int *)((char *)local_40e + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58e, (S_00660E0B_8 *)(int)local_58e);
    func_00663133((S_00663133_8 *)(int)local_58e);
    func_006631C7((S_00660E0B_8 *)(int)local_58e);
    D_0089C7F0 = func_00688905(D_0089C800[local_24l->f14], D_00B6069C);
    D_00B60674 = func_005D1B14((S_005D1B14_8 *)&D_0089C7F0, D_00BD27D8 + 112, 12, D_00B60674);
    if (D_00DB2454) {
        return;
    }
    local_24l->f0E += 10;
    local_24l->f04 += local_24l->f0C;
    local_24l->f06 += local_24l->f0E;
    local_24l->f08 += local_24l->f10;
    local_24l->f16 += local_24l->f18;
    local_24l->f02++;
    if (local_24l->f02 == 10) {
        local_24l->f00 = 0xffff;
        for (local_34a = 0; local_34a < 2; local_34a++) {
            local_38b = (S_0054DFD5_m38 *)(func_005BEBC0((int)func_0054E26E) * 32 + (int)&D_00BECDC8[0].f00);
            local_38b->f04 = local_24l->f04;
            local_38b->f06 = local_24l->f06;
            local_38b->f08 = local_24l->f08;
            local_38b->f0C = local_24l->f0C + (local_34a ? -40 : 40);
            local_38b->f0E = local_24l->f0E;
            local_38b->f10 = rand() % 200 - 100;
            local_38b->f16 = local_24l->f16;
            local_38b->f18 = local_34a ? -100 : 100;
            local_38b->f14 = local_24l->f14 * 2 + local_34a;
        }
        func_0054DC7A(local_24l, local_24l->f0E);
    }
}

/* @draft 0x0054E26E ff7 func_0054E26E */
void func_0054E26E(void)
{
    s16 local_74j[2];
    s16 local_70;
    s16 local_6Ck[2];
    s16 local_68e;
    S_0054E26E_m64 *local_64f;
    s16 local_60c;
    int local_5Cg[4];
    int local_4C[2];
    int local_44[2];
    int unused_3Cn[2];
    s16 local_34n;
    int unused_30i[3];
    S_0054E26E_m24 *local_24l;
    int unused_20g[8];

    local_24l = (S_0054E26E_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!local_24l->f02) {
        D_00B60698 = 0;
    }
    D_0089C7A0 = func_00688905(0, D_00B6069C);
    D_0089C7D0 = func_00688985(12, D_00B6069C);
    D_0089C7D4 = func_00688945(12, D_00B6069C);
    local_60c = local_24l->f02 < 12 ? 8 : 20 - local_24l->f02;
    local_74j[1] = 0;
    local_74j[0] = local_74j[1];
    local_70 = local_24l->f16;
    func_00662598((P_009E5084 *)(int)local_74j, (S_005D2B8F_C *)(int)local_5Cg);
    func_00662E50((S_005D2B8F_C *)(int)local_5Cg, (P_00A97BB4 *)D_0089C790);
    *(int *)((char *)local_4C + 2) = local_24l->f04;
    *(int *)((char *)local_4C + 6) = local_24l->f06;
    *(int *)((char *)local_44 + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Cg, (S_00660E0B_8 *)(int)local_5Cg);
    func_00663133((S_00663133_8 *)(int)local_5Cg);
    func_006631C7((S_00660E0B_8 *)(int)local_5Cg);
    D_0089C7A4 = local_60c - 8 ? 8 : 0;
    D_0089C7AA = local_60c * 16;
    D_0089C7A0 = func_00688905(D_0089C7B0[local_24l->f14 + D_00B60698], D_00B6069C);
    D_00B60674 = func_005D1B14((S_005D1B14_8 *)&D_0089C7A0, D_00BD27D8 + 112, 12, D_00B60674);
    local_34n = 128 - (-local_24l->f06 >> 4);
    if (local_34n > 0) {
        local_74j[0] = 0x400;
        local_70 = 0;
        local_74j[1] = local_70;
        local_6Ck[0] = local_24l->f04;
        local_68e = local_24l->f08;
        local_6Ck[1] = 0;
        local_64f = func_0054DEDA((P_009E5084 *)(int)local_6Ck, (P_009E5084 *)(int)local_74j, 0x2000);
        if (local_64f->f1A > 0) {
            D_00B60698 = 4;
            D_0089C7DA = local_34n * local_60c >> 3;
            D_0089C7D9 = D_0089C7DA;
            D_0089C7D8 = D_0089C7D9;
            D_00B60674 = func_005D1F6B((S_005D1F6B_8 *)&D_0089C7D0, D_00BD27D8 + 112, 12, D_00B60674);
        }
    }
    if (D_00DB2454) {
    } else {
        local_24l->f0E += 80;
        local_24l->f04 += local_24l->f0C;
        local_24l->f06 += local_24l->f0E;
        local_24l->f08 += local_24l->f10;
        if (local_24l->f06 > -100) {
            local_24l->f0E = -local_24l->f0E;
            local_24l->f06 = 0xff9c;
        }
        local_24l->f16 += local_24l->f18;
        if (local_24l->f02 > 12) {
            local_60c--;
        }
        local_24l->f02++;
        if (local_24l->f02 == 20) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054E5A7 ff7 func_0054E5A7 */
void func_0054E5A7(void)
{
    S_0054E5A7_m4 *local_4i;

    local_4i = (S_0054E5A7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        D_00BEC852 += (6 - local_4i->f02) * 5 * (1 - local_4i->f02 % 2 * 2);
        local_4i->f02++;
        if (local_4i->f02 == 6) {
            local_4i->f00 = 0xffff;
        }
    }
}
