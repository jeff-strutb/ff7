#include "game.h"

/* @draft 0x00551AF0 ff7 func_00551AF0 */
void func_00551AF0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    D_00B60750 = 0;
    if (D_0099F688 && !D_00B60754) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_0089D0B0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KYUU2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B60754, local_18e);
    }
}

/* @draft 0x00551B89 ff7 func_00551B89 */
void func_00551B89(int arg0, int arg1)
{
    func_00551AF0();
    func_005BFCAE(arg0, arg1, 4, (int)func_00551BBB);
    func_00430CA2(126, arg1, 64);
}

/* @draft 0x00551BBB ff7 func_00551BBB */
void func_00551BBB(int arg0, int arg1)
{
    S_00551BBB_m4 *local_4i;

    local_4i = (S_00551BBB_m4 *)(func_005BEBC0((int)func_00551C3C) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
}

/* @draft 0x00551C3C ff7 func_00551C3C */
void func_00551C3C(void)
{
    S_00551C3C_m10 *local_10i;
    int unused_Ch;
    s16 local_8e;
    S_00551C3C_m4 *local_4i;

    local_4i = (S_00551C3C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_10i = (S_00551C3C_m10 *)(func_005BEBC0((int)func_00551F4D) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f04 = local_4i->f04;
            local_10i->f06 = local_4i->f06 - 400;
            local_10i->f08 = local_4i->f08;
            local_10i->f0C = (local_4i->f0C - local_10i->f04) / 20;
            local_10i->f0E = (local_4i->f0E - 800 - local_10i->f06) / 20;
            local_10i->f10 = (local_4i->f10 - local_10i->f08) / 20;
        }
        if (local_4i->f02 == 90) {
            func_005C00C8(local_4i->f1C);
            func_00430CA2(31, local_4i->f1E, 64);
        }
        if (local_4i->f02 > 86 && local_4i->f02 < 102) {
            for (local_8e = 0; local_8e < 4; local_8e++) {
                local_10i = (S_00551C3C_m10 *)(func_005BEBC0((int)func_00551E7C) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_4i->f1E, rand() % D_00BD2828[local_4i->f1E].f10, (P_00BADF18 *)((int)local_10i + 4));
                local_10i->f04 += rand() % 600 - 300;
                local_10i->f06 += rand() % 600 - 300;
                local_10i->f08 += rand() % 600 - 300;
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 110) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00551E7C ff7 func_00551E7C */
void func_00551E7C(void)
{
    S_00551E7C_m4 *local_4i;

    local_4i = (S_00551E7C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089D118 = func_00688985(4, D_00B60754);
    D_0089D11C = func_00688945(4, D_00B60754);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089D124 = local_4i->f02;
    D_00B6074C = func_005D1F6B((S_005D1F6B_8 *)&D_0089D118, D_00BD27D8 + 112, 12, D_00B6074C);
    if (!D_00DB2454 && D_0089D118) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089D118->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00551F4D ff7 func_00551F4D */
void func_00551F4D(void)
{
    s16 local_78i[2];
    s16 local_74g;
    int local_70h[4];
    int local_60e[2];
    int local_58f[2];
    S_00551F4D_m50 *local_50c;
    s16 local_4Cg;
    int unused_48m[3];
    S_00551F4D_m3C *local_3Cf;
    int unused_38k;
    int local_34a[9];
    P_00824EA0 *local_10n;
    int local_Cj;
    s16 local_8h[2];
    s16 local_4i[2];

    local_3Cf = (S_00551F4D_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10n = 0;
    local_Cj = 8;
    local_8h[0] = 0;
    local_8h[1] = 0;
    local_4i[0] = 32;
    local_4i[1] = 0;
    local_10n = func_00688905(0, D_00B60754);
    local_74g = 0;
    local_78i[0] = local_74g;
    local_78i[1] = local_3Cf->f02 * 128;
    func_00662598((P_009E5084 *)(int)local_78i, (S_005D2B8F_C *)(int)local_70h);
    func_00662E50((S_005D2B8F_C *)(int)local_70h, (P_00A97BB4 *)D_0089D170);
    *(int *)((char *)local_60e + 2) = local_3Cf->f04;
    *(int *)((char *)local_60e + 6) = local_3Cf->f06;
    *(int *)((char *)local_58f + 2) = local_3Cf->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70h, (S_00660E0B_8 *)(int)local_34a);
    func_00663133((S_00663133_8 *)(int)local_34a);
    func_006631C7((S_00660E0B_8 *)(int)local_34a);
    local_8h[1] = D_00B60750;
    local_4i[1] = local_3Cf->f02 % 5 * 3 * 64;
    D_00B6074C = func_005D1B14((S_005D1B14_8 *)(int)&local_10n, D_00BD27D8 + 112, 12, D_00B6074C);
    if (D_00DB2454) {
    } else {
        if (local_3Cf->f02 < 20) {
            local_3Cf->f04 += local_3Cf->f0C;
            local_3Cf->f06 += local_3Cf->f0E;
            local_3Cf->f08 += local_3Cf->f10;
            D_00B60750 += 6;
        }
        if (local_3Cf->f02 >= 20 && local_3Cf->f02 < 50) {
            for (local_4Cg = 0; local_4Cg < 1; local_4Cg++) {
                local_50c = (S_00551F4D_m50 *)(func_005BEBC0((int)func_005522B9) * 32 + (int)&D_00BECDC8[0].f00);
                local_50c->f04 = local_3Cf->f04;
                local_50c->f06 = local_3Cf->f06;
                local_50c->f08 = local_3Cf->f08;
                local_50c->f14 = rand() & 0xfff;
                local_50c->f18 = 1000;
                local_50c->f1A = 1000;
            }
        }
        if (local_3Cf->f02 >= 38 && (local_3Cf->f02 < 44 && !(local_3Cf->f02 % 2))) {
            local_50c = (S_00551F4D_m50 *)(func_005BEBC0((int)func_0055243E) * 32 + (int)&D_00BECDC8[0].f00);
            local_50c->f04 = local_3Cf->f04;
            local_50c->f06 = local_3Cf->f06 - 500;
            local_50c->f08 = local_3Cf->f08;
            local_50c->f0C = -local_3Cf->f0C * 2;
            local_50c->f0E = -local_3Cf->f0E * 2;
            local_50c->f10 = -local_3Cf->f10 * 2;
            local_50c->f16 = 256;
            local_50c->f1A = 0;
            local_50c->f18 = 0;
            local_50c->f1C = (local_3Cf->f02 - 38) / 2 + 5;
        }
        if (local_3Cf->f02 > 50) {
            D_00B60750 -= 6;
            if (!D_00B60750) {
                local_3Cf->f00 = 0xffff;
            }
        }
        local_3Cf->f02++;
    }
}

/* @draft 0x005522B9 ff7 func_005522B9 */
void func_005522B9(void)
{
    s16 local_Cb[2];
    s16 local_8;
    S_005522B9_m4 *local_4i;

    local_4i = (S_005522B9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089D140 = func_00688985(2, D_00B60754);
    D_0089D144 = func_00688945(2, D_00B60754);
    local_Cb[0] = local_4i->f04 + (func_00661FF8(local_4i->f14) * local_4i->f18 >> 12);
    local_8 = local_4i->f08 + (func_00661FBD(local_4i->f14) * local_4i->f18 >> 12);
    local_Cb[1] = local_4i->f06 + local_4i->f1A;
    func_005D2AB4((P_009E5084 *)(int)local_Cb, 0x2000, 0);
    if (D_0089D140) {
        D_0089D14C = local_4i->f02 % D_0089D140->f00->f04;
    }
    D_00B6074C = func_005D1F6B((S_005D1F6B_8 *)&D_0089D140, D_00BD27D8 + 112, 12, D_00B6074C);
    if (D_00DB2454) {
    } else {
        local_4i->f18 -= local_4i->f18 / 10;
        local_4i->f1A -= 50;
        local_4i->f14 += 128;
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055243E ff7 func_0055243E */
void func_0055243E(void)
{
    s16 local_14i[2];
    s16 local_10d;
    S_0055243E_mC *local_Cf;
    int unused_8m;
    S_0055243E_m4 *local_4i;

    local_4i = (S_0055243E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089D160 = func_00688985(3, D_00B60754);
    D_0089D164 = func_00688945(3, D_00B60754);
    local_14i[0] = local_4i->f04 + (func_00661FF8(local_4i->f14) * local_4i->f18 >> 12);
    local_14i[1] = local_4i->f06 + (func_00661FBD(local_4i->f14) * local_4i->f18 >> 12);
    local_10d = local_4i->f08;
    func_005D2AB4((P_009E5084 *)(int)local_14i, local_4i->f16 * 5 / local_4i->f1C, 0);
    if (D_0089D160) {
        D_0089D16C = local_4i->f02 % D_0089D160->f00->f04;
    }
    D_00B6074C = func_005D1F6B((S_005D1F6B_8 *)&D_0089D160, D_00BD27D8 + 112, 12, D_00B6074C);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 30) {
            local_4i->f16 += 192;
        }
        if (local_4i->f02 >= 30 && local_4i->f02 < 40) {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
            local_4i->f1A += 204;
            local_4i->f18 = func_00661FF8(local_4i->f1A) * 400 >> 12;
            local_4i->f14 += 512;
            local_Cf = (S_0055243E_mC *)(func_005BEBC0((int)func_00552881) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cf->f04 = local_4i->f04 + rand() % 800 + (-400);
            local_Cf->f06 = local_4i->f06 + rand() % 800 + (-400);
            local_Cf->f08 = local_4i->f08 + rand() % 800 + (-400);
        }
        if (local_4i->f02 > 40) {
            local_4i->f16 -= 256;
            local_Cf = (S_0055243E_mC *)(func_005BEBC0((int)func_0055277F) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cf->f04 = local_4i->f04 + rand() % 600 + (-300);
            local_Cf->f06 = local_4i->f06 + rand() % 600 + (-300);
            local_Cf->f08 = local_4i->f08 + rand() % 600 + (-300);
            local_Cf->f14 = rand() & 1;
        }
        local_4i->f02++;
        if (local_4i->f02 == 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055277F ff7 func_0055277F */
void func_0055277F(void)
{
    S_0055277F_m4 *local_4i;

    local_4i = (S_0055277F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089D128 = func_00688985(D_0089D138[local_4i->f14], D_00B60754);
    D_0089D12C = func_00688945(D_0089D138[local_4i->f14], D_00B60754);
    if (D_0089D128) {
        D_0089D134 = local_4i->f02 % D_0089D128->f00->f04;
    }
    D_00B6074C = func_005D1F6B((S_005D1F6B_8 *)&D_0089D128, D_00BD27D8 + 112, 12, D_00B6074C);
    if (D_00DB2454) {
    } else {
        local_4i->f06 += 100;
        local_4i->f02++;
        if (local_4i->f02 == 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00552881 ff7 func_00552881 */
void func_00552881(void)
{
    S_00552881_m4 *local_4i;

    local_4i = (S_00552881_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089D150 = func_00688985(1, D_00B60754);
    D_0089D154 = func_00688945(1, D_00B60754);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089D15C = local_4i->f02;
    D_00B6074C = func_005D1F6B((S_005D1F6B_8 *)&D_0089D150, D_00BD27D8 + 112, 12, D_00B6074C);
    if (D_00DB2454) {
    } else if (D_0089D150) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089D150->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
