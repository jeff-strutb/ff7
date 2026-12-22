#include "game.h"

/* @draft 0x00558630 ff7 func_00558630 */
void func_00558630(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B62F24) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089DFB8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/REZA2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B62F24, local_18e);
    }
}

/* @draft 0x005586C0 ff7 func_005586C0 */
void func_005586C0(int arg0, int arg1)
{
    func_00558630();
    D_00B62F20 = (S_005588D2_mC *)D_00D7FB00;
    func_005586E4(arg0, arg1);
}

/* @draft 0x005586E4 ff7 func_005586E4 */
void func_005586E4(int arg0, int arg1)
{
    s16 local_4i;

    func_005BFCAE(arg0, arg1, 4, (int)func_00558746);
    func_00430CA2(108, arg1, 64);
    for (local_4i = 0; local_4i < 500; local_4i++) {
        D_00B60810[local_4i].f00 = 0;
    }
}

/* @draft 0x00558746 ff7 func_00558746 */
void func_00558746(int arg0, int arg1)
{
    S_00558746_m4 *local_4i;

    local_4i = (S_00558746_m4 *)(func_005BEBC0((int)func_00558B74) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    if (local_4i->f08 > local_4i->f10) {
        D_0089DFE0 = 0xffff;
    }
    local_4i = (S_00558746_m4 *)(func_005BEBC0((int)func_005587F2) * 32 + (int)&D_00BECDC8[0].f00);
}

/* @draft 0x005587F2 ff7 func_005587F2 */
void func_005587F2(void)
{
    s16 local_Cb;
    s16 local_8;
    S_005587F2_m4 *local_4i;

    local_4i = (S_005587F2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005588D2();
    if (D_00DB2454) {
    } else {
        local_8 = 0;
        for (local_Cb = 0; local_8 < 500; local_8++) {
            if (D_00B60810[local_8].f00) {
                local_Cb++;
                D_00B60810[local_8].f02++;
                if (D_00B60810[local_8].f02 == 8) {
                    D_00B60810[local_8].f00 = 0;
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005588D2 ff7 func_005588D2 */
void func_005588D2(void)
{
    int local_84h[2];
    int local_7Cm;
    u8 local_78i;
    int unused_74n[2];
    int local_6Cj;
    int local_68h;
    s16 local_64h[2];
    s16 local_60e;
    int unused_5C[2];
    int local_54f;
    int local_50c;
    s16 local_4Cf;
    s16 local_48d[2];
    s16 local_44d;
    int unused_40m[2];
    int local_38b;
    int local_34c;
    s16 local_30p[2];
    s16 local_2Cc;
    int unused_28j[2];
    int local_20a;
    int local_1Ca;
    s16 local_18o[2];
    s16 local_14o;
    int local_10l;
    S_005588D2_mC *local_Ck;
    S_005588D2_m8 *local_8i;
    S_005BA91C_m1C *local_4i;

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    for (local_4Cf = 0; local_4Cf < 500; local_4Cf++) {
        if (D_00B60810[local_4Cf].f00) {
            local_8i = (S_005588D2_m8 *)(local_4Cf * 20 + (int)&D_00B60810[0].f00);
            local_Ck = D_00B62F20;
            local_18o[0] = local_8i->f04;
            local_18o[1] = local_8i->f06 + 20;
            local_14o = local_8i->f08;
            local_48d[0] = local_8i->f04;
            local_48d[1] = local_8i->f06 - 20;
            local_44d = local_8i->f08;
            local_30p[0] = local_8i->f0C;
            local_30p[1] = local_8i->f0E + 20;
            local_2Cc = local_8i->f10;
            local_64h[0] = local_8i->f0C;
            local_64h[1] = local_8i->f0E - 20;
            local_60e = local_8i->f10;
            local_7Cm = func_006677B9((P_00A2AB88 *)(int)local_18o, (S_006672BF_C *)(int)local_30p, (S_006672BF_10 *)(int)local_48d, (S_006672BF_14 *)(int)local_64h, (int *)((int)local_Ck + 8), (int *)((int)local_Ck + 16), (int *)((int)local_Ck + 24), (int *)((int)local_Ck + 32), (int)&local_10l, (int *)(int)local_84h);
            local_4i = func_00666A75(0);
            local_20a = local_4i->f08;
            local_1Ca = local_4i->f0C;
            local_4i = func_00666A75(1);
            local_38b = local_4i->f08;
            local_34c = local_4i->f0C;
            local_4i = func_00666A75(2);
            local_54f = local_4i->f08;
            local_50c = local_4i->f0C;
            local_4i = func_00666A75(3);
            local_6Cj = local_4i->f08;
            local_68h = local_4i->f0C;
            func_00666A17(local_20a, local_1Ca, local_38b, local_34c, local_54f, local_50c, local_6Cj, local_68h);
            local_Ck->f07 = 58;
            local_Ck->f00 = 0x8000000;
            *(s16 *)&local_78i = 128 - D_00B60810[local_4Cf].f02 * 16;
            local_Ck->f1C = 0;
            local_Ck->f14 = 0;
            local_Ck->f0C = 0;
            local_Ck->f04 = 0;
            local_Ck->f1D = *(s16 *)&local_78i >> 1;
            local_Ck->f15 = local_Ck->f1D;
            local_Ck->f0D = local_Ck->f15;
            local_Ck->f05 = local_Ck->f0D;
            local_Ck->f1E = local_78i;
            local_Ck->f16 = local_78i;
            local_Ck->f0E = local_78i;
            local_Ck->f06 = local_78i;
            func_00669EEE((S_00669EEE_m64 *)local_Ck);
        }
    }
}

/* @draft 0x00558B74 ff7 func_00558B74 */
void func_00558B74(void)
{
    int local_48j;
    s16 local_44g[2];
    s16 local_40i;
    int local_3C[4];
    int local_2Cg[2];
    int local_24e[2];
    S_00558B74_m1C *local_1Cf;
    int unused_18l;
    s16 local_14a;
    s16 local_10o;
    S_00558B74_mC *local_Ck;
    s16 local_8i[4];

    local_Ck = (S_00558B74_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Ck->f02) {
            local_1Cf = (S_00558B74_m1C *)(func_005BEBC0((int)func_00558FA3) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cf->f10 = 0;
            local_1Cf->f0C = 0;
            local_1Cf->f0E = func_00662033(local_Ck->f0C - local_Ck->f04, local_Ck->f10 - local_Ck->f08);
            local_44g[1] = 0;
            local_44g[0] = local_44g[1];
            local_40i = 400;
            func_00662598((P_009E5084 *)((int)local_1Cf + 12), (S_005D2B8F_C *)(int)local_3C);
            *(int *)((char *)local_24e + 2) = 0;
            *(int *)((char *)local_2Cg + 6) = *(int *)((char *)local_24e + 2);
            *(int *)((char *)local_2Cg + 2) = *(int *)((char *)local_2Cg + 6);
            func_00663133((S_00663133_8 *)(int)local_3C);
            func_006631C7((S_00660E0B_8 *)(int)local_3C);
            func_00662A63((P_009E5084 *)(int)local_44g, (S_00662A63_C *)(int)local_44g, (int *)(int)&local_48j);
            local_1Cf->f04 = local_Ck->f04 + local_44g[0];
            local_1Cf->f06 = local_Ck->f06 + local_44g[1];
            local_1Cf->f08 = local_Ck->f08 + local_40i;
            local_1Cf->f0E -= 0x400;
            func_005D2D70(local_Ck->f1C, D_00BD2828[local_Ck->f1C].f35, (P_00BADF18 *)(int)local_8i);
            local_10o = local_8i[1] - 200;
            for (local_14a = 0; local_14a < 10; local_14a++) {
                local_1Cf = (S_00558B74_m1C *)(func_005BEBC0((int)func_005591C9) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Cf->f04 = local_Ck->f04 + local_44g[0];
                local_1Cf->f06 = local_Ck->f06 + local_44g[1];
                local_1Cf->f08 = local_Ck->f08 + local_40i;
                local_1Cf->f0C = (local_Ck->f0C - local_1Cf->f04) / 10;
                local_1Cf->f0E = (local_10o / 10 * local_14a - local_1Cf->f06) / 10;
                local_1Cf->f10 = (local_Ck->f10 - local_1Cf->f08) / 10;
                if (!(local_14a % 2)) {
                    local_1Cf->f14 = rand() % 512 - 256;
                    local_1Cf->f16 = D_0089DFE0 * 384;
                } else {
                    local_1Cf->f14 = rand() % 512 + 0x700;
                    local_1Cf->f16 = D_0089DFE0 * -384;
                }
                local_1Cf->f18 = 0;
                local_1Cf->f1A = (func_00661FF8(local_14a * 204) * 900 >> 12) + 300;
            }
        }
        if (local_Ck->f02 == 10) {
            func_005C00C8(local_Ck->f1C);
        }
        if (local_Ck->f02 > 10 && local_Ck->f02 < 15) {
            local_1Cf = (S_00558B74_m1C *)(func_005BEBC0((int)func_005590F8) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Ck->f1C, D_00BD2828[D_00BEE490].f2B, (P_00BADF18 *)((int)local_1Cf + 4));
            local_1Cf->f04 += rand() % 1000 - 500;
            local_1Cf->f06 += rand() % 1000 - 500;
            local_1Cf->f08 += rand() % 1000 - 500;
        }
        local_Ck->f02++;
        if (local_Ck->f02 == 30) {
            local_Ck->f00 = 0xffff;
        }
    }
}

/* @draft 0x00558FA3 ff7 func_00558FA3 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00558FA3(void)
{
    int local_34k[4];
    int local_24i[2];
    int local_1Cj[2];
    S_00558FA3_m14 *local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_14e = (S_00558FA3_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10c = 0x1800;
    local_Ch = 0x1800;
    local_8g = 0x1800;
    memset((char *)(int)&local_4i, 0, 4);
    D_0089DFE8 = func_00688985(0, D_00B62F24);
    D_0089DFEC = func_00688945(0, D_00B62F24);
    func_00662598((P_009E5084 *)((int)local_14e + 12), (S_005D2B8F_C *)(int)local_34k);
    func_00662E50((S_005D2B8F_C *)(int)local_34k, (P_00A97BB4 *)(int)&local_10c);
    *(int *)((char *)local_24i + 2) = local_14e->f04;
    *(int *)((char *)local_24i + 6) = local_14e->f06;
    *(int *)((char *)local_1Cj + 2) = local_14e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34k, (S_00660E0B_8 *)(int)local_34k);
    func_00663133((S_00663133_8 *)(int)local_34k);
    func_006631C7((S_00660E0B_8 *)(int)local_34k);
    if (D_0089DFE8) {
        D_0089DFF4 = local_14e->f02 % D_0089DFE8->f00->f04;
    } else {
        D_0089DFF4 = 0;
    }
    D_00B62F20 = (S_005588D2_mC *)func_005D1F6B((S_005D1F6B_8 *)&D_0089DFE8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B62F20);
    if (D_00DB2454) {
    } else {
        local_14e->f02++;
        if (local_14e->f02 == 8) {
            local_14e->f00 = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005590F8 ff7 func_005590F8 */
void func_005590F8(void)
{
    S_005590F8_m4 *local_4i;

    local_4i = (S_005590F8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089DFF8 = func_00688985(1, D_00B62F24);
    D_0089DFFC = func_00428470(3, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089E004 = local_4i->f02;
    D_00B62F20 = (S_005588D2_mC *)func_005D1F6B((S_005D1F6B_8 *)&D_0089DFF8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B62F20);
    if (!D_00DB2454 && D_0089DFF8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089DFF8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005591C9 ff7 func_005591C9 */
void func_005591C9(void)
{
    int unused_18a[4];
    S_005591C9_m8 *local_8;
    int local_4i;

    local_8 = (S_005591C9_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = func_00559303();
        if (local_4i) {
            func_0055936F(local_8, (S_0055936F_C *)(local_4i + 4));
        }
        if (local_8->f02 < 10) {
            local_8->f04 += local_8->f0C;
            local_8->f06 += local_8->f0E;
            local_8->f08 += local_8->f10;
            local_8->f18 = func_00661FF8(local_8->f02 * 200) * local_8->f1A >> 12;
        } else {
            local_8->f14 += local_8->f16;
            local_8->f18 -= local_8->f18 / 16;
        }
        if (local_4i) {
            func_0055936F(local_8, (S_0055936F_C *)(local_4i + 12));
        }
        local_8->f02++;
        if (local_8->f02 == 16) {
            local_8->f00 = 0xffff;
        }
    }
}

/* @draft 0x00559303 ff7 func_00559303 */
int func_00559303(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 500; local_4i++) {
        if (!D_00B60810[local_4i].f00) {
            D_00B60810[local_4i].f00 = 1;
            D_00B60810[local_4i].f02 = 0;
            return local_4i * 20 + (int)&D_00B60810[0].f00;
        }
    }
    return 0;
}

/* @draft 0x0055936F ff7 func_0055936F */
void func_0055936F(S_005591C9_m8 *arg0, S_0055936F_C *arg1)
{
    arg1->f00 = arg0->f04 + (func_00661FBD(arg0->f14) * arg0->f18 >> 12);
    arg1->f02 = arg0->f06;
    arg1->f04 = arg0->f08 + (func_00661FF8(arg0->f14) * arg0->f18 >> 12);
}
