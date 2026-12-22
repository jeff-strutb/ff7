#include "game.h"

/* @draft 0x0054B0C0 ff7 func_0054B0C0 */
void func_0054B0C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5FFF0) {
        local_E4o = 26;
        local_4i = (S_00428FFC_mC *)D_0089BFD0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/ATMIC", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5FFF0, local_18e);
    }
}

/* @draft 0x0054B150 ff7 func_0054B150 */
void func_0054B150(int arg0, int arg1)
{
    func_0054B0C0();
    func_005BFCAE(arg0, arg1, 4, (int)func_0054B185);
    func_00430CA2(207, arg1, 0);
}

/* @draft 0x0054B185 ff7 func_0054B185 */
void func_0054B185(int arg0, int arg1)
{
    S_0054B185_m4 *local_4i;

    local_4i = (S_0054B185_m4 *)(func_005BEBC0((int)func_0054B1FB) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0054B1FB ff7 func_0054B1FB */
void func_0054B1FB(void)
{
    int local_28k;
    s16 local_24i[2];
    s16 local_20f;
    S_0054B1FB_m1C *local_1Cg;
    s16 local_18e;
    s16 local_14c;
    S_0054B1FB_m10 *local_10a;
    s16 local_Ci[2];
    s16 local_8h;
    S_0054B1FB_m4 *local_4i;

    local_10a = (S_0054B1FB_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_10a->f02) {
            local_1Cg = (S_0054B1FB_m1C *)(func_005BEBC0((int)func_0054C6A5) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cg->f04 = 0;
            local_1Cg->f06 = 0;
            local_1Cg->f08 = 0;
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            func_005BFBD5(0x1000, 20);
        }
        if (local_10a->f02 == 20) {
            local_1Cg = (S_0054B1FB_m1C *)(func_005BEBC0((int)func_0054C360) * 32 + (int)&D_00BECDC8[0].f00);
            D_00B5FFD8 = local_1Cg;
            local_1Cg->f04 = 0;
            local_1Cg->f06 = 0xfe70;
            local_1Cg->f08 = 0;
            local_1Cg->f0E = 0xff74;
        }
        if (local_10a->f02 >= 10 && (local_10a->f02 < 30 && !(local_10a->f02 % 5))) {
            local_1Cg = (S_0054B1FB_m1C *)(func_005BEBC0((int)func_0054C1FA) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cg->f04 = 0;
            local_1Cg->f06 = 0;
            local_1Cg->f08 = 0;
        }
        if (local_10a->f02 >= 30 && local_10a->f02 < 38) {
            local_1Cg = (S_0054B1FB_m1C *)(func_005BEBC0((int)func_0054C10F) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cg->f04 = rand() % 0xfa0 - 0x7d0;
            local_1Cg->f06 = 0;
            local_1Cg->f08 = rand() % 0xfa0 - 0x7d0;
            local_1Cg->f16 = rand() % 2;
            local_4i = (S_0054B1FB_m4 *)(func_005BEBC0((int)func_0054BE79) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f04 = local_1Cg->f04;
            local_4i->f06 = 0;
            local_4i->f08 = local_1Cg->f08;
        }
        if (local_10a->f02 == 30) {
            local_1Cg = (S_0054B1FB_m1C *)(func_005BEBC0((int)func_0054BD75) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i[0] = local_10a->f0C - D_00B5FFD8->f04;
            local_24i[1] = local_10a->f0E - D_00B5FFD8->f06;
            local_20f = local_10a->f10 - D_00B5FFD8->f08;
            func_005D2B8F((P_00A76A1C *)(int)local_24i, (S_005D2B8F_C *)D_00B5FFB0);
            D_00B5FFC2 = D_00B5FFD8->f04;
            D_00B5FFC6 = D_00B5FFD8->f06;
            D_00B5FFCA = D_00B5FFD8->f08;
            func_00663133((S_00663133_8 *)D_00B5FFB0);
            func_006631C7((S_00660E0B_8 *)D_00B5FFB0);
            local_24i[0] = 0;
            local_24i[1] = 0;
            local_20f = 600;
            func_00662A63((P_009E5084 *)(int)local_24i, (S_00662A63_C *)((int)local_1Cg + 4), (int *)(int)&local_28k);
            local_1Cg->f16 = 0;
            local_4i = (S_0054B1FB_m4 *)(func_005BEBC0((int)func_0054BA72) * 32 + (int)&D_00BECDC8[0].f00);
            local_Ci[0] = local_10a->f0C - local_1Cg->f04;
            local_Ci[1] = local_10a->f0E - local_1Cg->f06;
            local_8h = local_10a->f10 - local_1Cg->f08;
            local_14c = func_006631F6(local_Ci[0] * local_Ci[0] + local_Ci[1] * local_Ci[1] + local_8h * local_8h);
            local_4i->f18 = (local_14c << 12) / 900;
            local_4i->f04 = local_1Cg->f04;
            local_4i->f06 = local_1Cg->f06;
            local_4i->f08 = local_1Cg->f08;
            local_4i->f0C = 0;
            local_4i->f0E = 0xfc00;
            local_4i->f10 = 0x400;
            local_1Cg = (S_0054B1FB_m1C *)(func_005BEBC0((int)func_0054BD75) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cg->f04 = local_10a->f0C;
            local_1Cg->f06 = local_10a->f0E;
            local_1Cg->f08 = local_10a->f10;
            local_1Cg->f16 = 1;
        }
        if (local_10a->f02 == 50) {
            for (local_18e = 0; local_18e < 6; local_18e++) {
                local_1Cg = (S_0054B1FB_m1C *)(func_005BEBC0((int)func_0054BBBF) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Cg->f04 = local_10a->f0C;
                local_1Cg->f06 = local_10a->f0E;
                local_1Cg->f08 = local_10a->f10;
                local_1Cg->f0E = 0;
                local_1Cg->f0C = 0;
                local_1Cg->f10 = local_18e * 170 - 512;
                local_1Cg->f14 = rand() % 0x1000;
                local_1Cg->f18 = rand() % 4 * 512 + 0x1800;
            }
        }
        if (local_10a->f02 > 50 && local_10a->f02 < 80) {
            local_1Cg = (S_0054B1FB_m1C *)(func_005BEBC0((int)func_0054B953) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_10a->f1C, D_00BD2828[local_10a->f1C].f2B, (P_00BADF18 *)((int)local_1Cg + 4));
            local_1Cg->f04 += rand() % 1000 - 500;
            local_1Cg->f06 += rand() % 1000 - 500;
            local_1Cg->f08 += rand() % 1000 - 500;
            local_1Cg->f16 = rand() % 4;
        }
        if (local_10a->f02 > 86 && local_10a->f02 < 94) {
            local_1Cg = (S_0054B1FB_m1C *)(func_005BEBC0((int)func_0054B953) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_10a->f1C, D_00BD2828[local_10a->f1C].f2B, (P_00BADF18 *)((int)local_1Cg + 4));
            local_1Cg->f04 += rand() % 1000 - 500;
            local_1Cg->f06 += rand() % 1000 - 500;
            local_1Cg->f08 += rand() % 1000 - 500;
            local_1Cg->f16 = 4;
        }
        if (local_10a->f02 == 90) {
            func_005C00C8(local_10a->f1C);
            func_00430CA2(250, local_10a->f1C, 0);
            func_005BFBD5(0, 20);
        }
        local_10a->f02++;
        if (local_10a->f02 == 100) {
            local_10a->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054B953 ff7 func_0054B953 */
void func_0054B953(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    S_0054B953_m4 *local_4i;

    local_4i = (S_0054B953_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18 = 21;
    local_14g = 22;
    local_10e = 23;
    local_Cg = 24;
    local_8g = 25;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f16 - 4 ? 0x2000 : 0x4000, 0);
    D_0089C1E4 = local_4i->f02;
    D_0089C1D8 = func_00688985(*(int *)((char *)&local_18 + local_4i->f16 * 4), D_00B5FFF0);
    D_0089C1DC = func_00688945(*(int *)((char *)&local_18 + local_4i->f16 * 4), D_00B5FFF0);
    D_00B5FFD4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089C1D8, D_00BD27D8 + 112, 12, D_00B5FFD4);
    if (!D_00DB2454 && D_0089C1D8) {
        local_4i->f02++;
        if (local_4i->f02 == D_0089C1D8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054BA72 ff7 func_0054BA72 */
void func_0054BA72(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_0054BA72_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0054BA72_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C1E8 = func_00688985(19, D_00B5FFF0);
    D_0089C1EC = func_00688945(19, D_00B5FFF0);
    func_0066239E((P_00B3F1F0 *)((int)local_34e + 12), (S_00663133_8 *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B5FFB0, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
    local_Ci = local_34e->f18;
    local_8h = 0x2000;
    local_10 = local_8h;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    D_0089C1F4 = D_0089C1F8[local_34e->f02];
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0089C1E8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_34e->f02++;
        if (local_34e->f02 == 48) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054BBBF ff7 func_0054BBBF */
void func_0054BBBF(void)
{
    int local_34k;
    s16 local_30i[2];
    s16 local_2Cj;
    int local_28e[4];
    int local_18c[2];
    int local_10a[2];
    s16 local_8g;
    S_0054BBBF_m4 *local_4i;

    local_4i = (S_0054BBBF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C258 = func_00688985(20, D_00B5FFF0);
    D_0089C25C = func_00688945(20, D_00B5FFF0);
    local_8g = local_4i->f02 < 22 ? 8 : 30 - local_4i->f02;
    local_30i[0] = func_00661FBD(local_4i->f14) * 800 >> 12;
    local_2Cj = func_00661FF8(local_4i->f14) * 800 >> 12;
    local_30i[1] = 0;
    func_00662598((P_009E5084 *)((int)local_4i + 12), (S_005D2B8F_C *)(int)local_28e);
    *(int *)((char *)local_18c + 2) = local_4i->f04;
    *(int *)((char *)local_18c + 6) = local_4i->f06;
    *(int *)((char *)local_10a + 2) = local_4i->f08;
    func_00663133((S_00663133_8 *)(int)local_28e);
    func_006631C7((S_00660E0B_8 *)(int)local_28e);
    func_00662A63((P_009E5084 *)(int)local_30i, (S_00662A63_C *)(int)local_30i, (int *)(int)&local_34k);
    func_005D2AB4((P_009E5084 *)(int)local_30i, local_4i->f18, 0);
    D_0089C262 = local_8g * 16;
    D_0089C261 = D_0089C262;
    D_0089C260 = D_0089C261;
    D_00B5FFD4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089C258, D_00BD27D8 + 112, 12, D_00B5FFD4);
    if (D_00DB2454) {
    } else {
        local_4i->f14 += 256;
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054BD75 ff7 func_0054BD75 */
void func_0054BD75(void)
{
    int local_Cb;
    int local_8;
    S_0054BD75_m4 *local_4i;

    local_4i = (S_0054BD75_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 17;
    local_8 = 18;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), (local_4i->f16 ? 0x2000 : 0x1000) + local_4i->f02 % 2 * 0x400, -800);
    D_0089C268 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B5FFF0);
    D_0089C26C = func_00688945(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B5FFF0);
    D_00B5FFD4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089C268, D_00BD27D8 + 112, 12, D_00B5FFD4);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 48) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054BE79 ff7 func_0054BE79 */
void func_0054BE79(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_0054BE79_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0054BE79_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C288 = func_00688985(18, D_00B5FFF0);
    D_0089C28C = func_00688945(18, D_00B5FFF0);
    D_00B5FF88 = local_24o->f02 < 20 ? 8 : 28 - local_24o->f02;
    local_48e = 0;
    local_4Cj[0] = local_48e;
    local_4Cj[1] = local_24o->f02 * 64;
    func_00662598((P_009E5084 *)(int)local_4Cj, (S_005D2B8F_C *)(int)local_44c);
    D_00B5FFE8 = local_24o->f02 * 400;
    D_00B5FFE4 = D_00B5FFE8;
    D_00B5FFE0 = D_00B5FFE4;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00B5FFE0);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089C27C = 8;
    D_0089C282 = D_00B5FF88 * 16;
    D_0089C278 = func_00688905(7, D_00B5FFF0);
    D_00B5FFD4 = func_005D1B14((S_005D1B14_8 *)&D_0089C278, D_00BD27D8 + 112, 12, D_00B5FFD4);
    D_0089C278 = func_00688905(8, D_00B5FFF0);
    D_00B5FFD4 = func_005D1B14((S_005D1B14_8 *)&D_0089C278, D_00BD27D8 + 112, 12, D_00B5FFD4);
    D_0089C27C = 136;
    D_0089C282 = 0x1000 - D_00B5FF88 * 512;
    D_0089C278 = func_00688905(9, D_00B5FFF0);
    D_00B5FFD4 = func_005D1B14((S_005D1B14_8 *)&D_0089C278, D_00BD27D8 + 112, 12, D_00B5FFD4);
    func_005D2AB4((P_009E5084 *)((int)local_24o + 4), local_24o->f02 % 2 * 0x400 + 0x1000, 0);
    D_00B5FFD4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089C288, D_00BD27D8 + 112, 12, D_00B5FFD4);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 28) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054C10F ff7 func_0054C10F */
void func_0054C10F(void)
{
    int local_Cb;
    int local_8;
    S_0054C10F_m4 *local_4i;

    local_4i = (S_0054C10F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 14;
    local_8 = 15;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_0089C2A4 = D_0089C2A8[local_4i->f02];
    D_0089C298 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B5FFF0);
    D_0089C29C = func_00688945(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B5FFF0);
    D_00B5FFD4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089C298, D_00BD27D8 + 112, 12, D_00B5FFD4);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 28) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054C1FA ff7 func_0054C1FA */
void func_0054C1FA(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_0054C1FA_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0054C1FA_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C2E0 = func_00688905(12, D_00B5FFF0);
    local_48e = 0;
    local_4Cj[0] = local_48e;
    local_4Cj[1] = local_24o->f02 * 64;
    func_00662598((P_009E5084 *)(int)local_4Cj, (S_005D2B8F_C *)(int)local_44c);
    D_00B5FFA8 = local_24o->f02 * 250 + 0x800;
    D_00B5FFA0 = D_00B5FFA8;
    D_00B5FFA4 = 0x4000 - local_24o->f02 * 800;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00B5FFA0);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089C2EA = 128 - local_24o->f02 * 4;
    D_00B5FFD4 = func_005D1B14((S_005D1B14_8 *)&D_0089C2E0, D_00BD27D8 + 112, 12, D_00B5FFD4);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054C360 ff7 func_0054C360 */
void func_0054C360(void)
{
    s16 local_60j[2];
    s16 local_5Cj;
    int local_58h[4];
    int local_48f[2];
    int local_40[2];
    int local_38d;
    int local_34c;
    int local_30p;
    int local_2Cd;
    int local_28o;
    S_0054C360_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_0054C360_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_38d = 2;
    local_34c = 3;
    local_30p = 4;
    local_2Cd = 5;
    local_28o = 6;
    local_5Cj = 0;
    local_60j[1] = local_5Cj;
    local_60j[0] = local_60j[1];
    func_00662598((P_009E5084 *)(int)local_60j, (S_005D2B8F_C *)(int)local_58h);
    func_00662E50((S_005D2B8F_C *)(int)local_58h, (P_00A97BB4 *)D_0089C2F0);
    *(int *)((char *)local_48f + 2) = local_24l->f04;
    *(int *)((char *)local_48f + 6) = local_24l->f06;
    *(int *)((char *)local_40 + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58h, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089C31A = (8 - D_00B5FFF4) * 16;
    D_0089C310 = func_00688905(*(int *)((char *)&local_38d + D_0089C330[D_00B5FFF8] * 4), D_00B5FFF0);
    D_00B5FFD4 = func_005D1B14((S_005D1B14_8 *)&D_0089C310, D_00BD27D8 + 112, 12, D_00B5FFD4);
    func_00662E1F(0, 0, 0);
    D_0089C32A = D_00B5FFF4 * 512;
    D_0089C320 = func_00688905(10, D_00B5FFF0);
    D_00B5FFD4 = func_005D1B14((S_005D1B14_8 *)&D_0089C320, D_00BD27D8 + 112, 12, D_00B5FFD4);
    D_0089C320 = func_00688905(11, D_00B5FFF0);
    D_00B5FFD4 = func_005D1B14((S_005D1B14_8 *)&D_0089C320, D_00BD27D8 + 112, 12, D_00B5FFD4);
    local_60j[0] = 0;
    local_5Cj = local_24l->f02 * 64;
    local_60j[1] = local_5Cj;
    func_00662598((P_009E5084 *)(int)local_60j, (S_005D2B8F_C *)(int)local_58h);
    func_00662E50((S_005D2B8F_C *)(int)local_58h, (P_00A97BB4 *)D_0089C300);
    *(int *)((char *)local_48f + 2) = local_24l->f04;
    *(int *)((char *)local_48f + 6) = local_24l->f06;
    *(int *)((char *)local_40 + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58h, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089C320 = func_00688905(1, D_00B5FFF0);
    D_00B5FFD4 = func_005D1B14((S_005D1B14_8 *)&D_0089C320, D_00BD27D8 + 112, 12, D_00B5FFD4);
    if (D_00DB2454) {
    } else {
        if (local_24l->f0E < 0) {
            local_24l->f06 += local_24l->f0E;
            local_24l->f0E += 10;
        }
        if (!local_24l->f0E) {
            D_00B5FFF8 = D_00B5FFF8 == 32 ? 1 : D_00B5FFF8 + 1;
        }
        if (local_24l->f02 > 72) {
            D_00B5FFF4++;
        }
        local_24l->f16 = D_00B5FFF4;
        local_24l->f02++;
        if (local_24l->f02 == 80) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054C6A5 ff7 func_0054C6A5 */
void func_0054C6A5(void)
{
    S_0054C6A5_m24 *local_24p;
    int local_20m[8];

    local_24p = (S_0054C6A5_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    Matrix local_44f = {0x1000, 0, 0,  0, 0x1000, 0,  0, 0, 0x1000};
    D_0089C378 = func_00688905(0, D_00B5FFF0);
    D_00B5FF98 = local_24p->f02 < 8 ? local_24p->f02 * 0x600 : 0x3000;
    D_00B5FF94 = D_00B5FF98;
    D_00B5FF90 = D_00B5FF94;
    func_00662E50((S_005D2B8F_C *)(int)&local_44f, (P_00A97BB4 *)&D_00B5FF90);
    *(int *)((char *)&local_44f + 18) = local_24p->f04;
    *(int *)((char *)&local_44f + 22) = local_24p->f06;
    *(int *)((char *)&local_44f + 26) = local_24p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)&local_44f, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_0089C382 = D_00B5FFFC * 512;
    D_00B5FFD4 = func_005D1B14((S_005D1B14_8 *)&D_0089C378, D_00BD27D8 + 112, 12, D_00B5FFD4);
    if (D_00DB2454) {
        return;
    }
    if (local_24p->f02 > 92) {
        D_00B5FFFC++;
    }
    local_24p->f02++;
    if (local_24p->f02 == 100) {
        local_24p->f00 = 0xffff;
    }
}
