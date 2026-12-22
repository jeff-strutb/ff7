#include "game.h"

/* @draft 0x00542650 ff7 func_00542650 */
void func_00542650(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5E948) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_0089A338;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KAHUN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5E948, local_18e);
    }
}

/* @draft 0x005426E0 ff7 func_005426E0 */
void func_005426E0(int arg0, int arg1)
{
    D_0089A374 = 8;
    D_00B5E300 = (S_0044246C_m50 *)D_00D7FB00;
    D_00B5E304 = 0;
    func_00542650();
    func_005BFCAE(arg0, arg1, 4, (int)func_0054272E);
    func_00430CA2(105, arg1, 64);
}

/* @draft 0x0054272E ff7 func_0054272E */
void func_0054272E(int arg0, int arg1)
{
    S_0054272E_m8 *local_8a;
    s16 local_4i;

    local_8a = (S_0054272E_m8 *)(func_005BEBC0((int)func_005427DE) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, *(s8 *)((char *)D_00BD2828 + arg1 * 6892 + D_0089A374 + 43), (P_00BADF18 *)((int)local_8a + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 12));
    local_8a->f1C = arg0;
    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00B5E308[local_4i].f00 = 0;
    }
}

/* @draft 0x005427DE ff7 func_005427DE */
void func_005427DE(void)
{
    S_005427DE_m24 *local_24k;
    s16 local_20i;
    int unused_1C[2];
    s16 local_14e;
    S_005427DE_m10 *local_10c;
    s16 local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_10c = (S_005427DE_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_10c->f02) {
            local_4i = func_00662033(local_10c->f0C - local_10c->f04, local_10c->f10 - local_10c->f08);
            local_24k = (S_005427DE_m24 *)(func_005BEBC0((int)func_00542DBA) * 32 + (int)&D_00BECDC8[0].f00);
            local_24k->f04 = local_10c->f04;
            local_24k->f06 = local_10c->f06;
            local_24k->f08 = local_10c->f08;
            local_24k->f0C = (local_10c->f0C - local_10c->f04) / 20;
            local_24k->f0E = 0;
            local_24k->f10 = (local_10c->f10 - local_10c->f08) / 20;
            local_24k->f14 = local_4i;
            local_24k->f1A = 0;
            local_24k = (S_005427DE_m24 *)(func_005BEBC0((int)func_0054325E) * 32 + (int)&D_00BECDC8[0].f00);
            local_24k->f04 = local_10c->f04;
            local_24k->f06 = local_10c->f06;
            local_24k->f08 = local_10c->f08;
            local_24k->f10 = 0x400;
            local_24k->f0E = local_4i - 0x400;
            local_Ch = local_10c->f0C - local_10c->f04;
            local_8g = local_10c->f10 - local_10c->f08;
            local_14e = func_006631F6(local_Ch * local_Ch + local_8g * local_8g);
            local_24k->f18 = local_14e * 0x1500 / 0xaf0;
            local_24k->f1A = 0;
        }
        if (!local_10c->f02) {
            local_24k = (S_005427DE_m24 *)(func_005BEBC0((int)func_00542BEF) * 32 + (int)&D_00BECDC8[0].f00);
            local_24k->f04 = 0;
            local_24k->f06 = 0xff9c;
            local_24k->f08 = 0x7d0;
            local_24k->f18 = 0xf00;
            local_24k->f14 = 6;
            local_24k->f16 = 0;
        }
        if (local_10c->f02 == 40) {
            func_005C00C8(local_10c->f1C);
        }
        if (local_10c->f02 > 32 && local_10c->f02 < 44) {
            for (local_20i = 0; local_20i < 2; local_20i++) {
                local_24k = (S_005427DE_m24 *)(func_005BEBC0((int)func_00542B1E) * 32 + (int)&D_00BECDC8[0].f00);
                local_24k->f04 = local_10c->f0C + rand() % 0x578 + (-700);
                local_24k->f06 = local_10c->f0E + rand() % 0x578 + (-700);
                local_24k->f08 = local_10c->f10 + rand() % 0x578 + (-700);
            }
        }
        local_10c->f02++;
        if (local_10c->f02 == 50) {
            local_10c->f00 = 0xffff;
        }
    }
}

/* @draft 0x00542B1E ff7 func_00542B1E */
void func_00542B1E(void)
{
    S_00542B1E_m4 *local_4i;

    local_4i = (S_00542B1E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089A378 = func_00688985(1, D_00B5E948);
    D_0089A37C = func_00688945(1, D_00B5E948);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_0089A384 = local_4i->f02;
    D_00B5E300 = func_005D1F6B((S_005D1F6B_8 *)&D_0089A378, D_00BD27D8 + 112, 12, D_00B5E300);
    if (!D_00DB2454 && D_0089A378) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089A378->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00542BEF ff7 func_00542BEF */
void func_00542BEF(void)
{
    S_00542BEF_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int unused_4m;

    local_14g = (S_00542BEF_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    Matrix local_34h = {0x1000, 0, 0,  0, 0x1000, 0,  0, 0, 0x1000};
    D_0089A388 = func_00688985(2, D_00B5E948);
    D_0089A38C = func_00688945(2, D_00B5E948);
    local_8g = local_14g->f18;
    local_Cg = local_8g;
    local_10e = local_Cg;
    func_00662E50((S_005D2B8F_C *)(int)&local_34h, (P_00A97BB4 *)(int)&local_10e);
    *(int *)((char *)&local_34h + 18) = local_14g->f04;
    *(int *)((char *)&local_34h + 22) = local_14g->f06;
    *(int *)((char *)&local_34h + 26) = local_14g->f08;
    func_00663133((S_00663133_8 *)(int)&local_34h);
    func_006631C7((S_00660E0B_8 *)(int)&local_34h);
    D_0089A392 = local_14g->f16 * 12;
    D_0089A391 = D_0089A392;
    D_0089A390 = D_0089A391;
    D_00B5E300 = func_005D1F6B((S_005D1F6B_8 *)&D_0089A388, D_00BD27D8 + 112, 12, D_00B5E300);
    if (D_00DB2454) {
        return;
    }
    local_14g->f04 += local_14g->f14;
    local_14g->f06 += local_14g->f14;
    if (local_14g->f02 < 8) {
        local_14g->f16++;
    }
    if (local_14g->f02 > 37) {
        local_14g->f16--;
    }
    local_14g->f02++;
    if (local_14g->f02 == 45) {
        local_14g->f00 = 0xffff;
    }
}

/* @draft 0x00542DBA ff7 func_00542DBA */
void func_00542DBA(void)
{
    S_00542DBA_m10 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_00542FA5_8 *local_4i;

    local_4i = (S_00542FA5_8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00542FA5(local_4i);
    if (D_00DB2454) {
    } else {
        local_4i->f1A += 8;
        if (local_4i->f02 > 0 && local_4i->f02 < 25) {
            for (local_8e = 0; local_8e < 8; local_8e++) {
                local_10i = func_00542F40();
                if (local_10i) {
                    local_10i->f02 = rand() % 512;
                    local_10i->f04 = rand() & 0xfff;
                }
            }
        }
        local_8e = 0;
        for (local_Cd = 0; local_8e < 200; local_8e++) {
            if (D_00B5E308[local_8e].f00) {
                local_Cd++;
                D_00B5E308[local_8e].f04 -= 128;
                D_00B5E308[local_8e].f06++;
                if (D_00B5E308[local_8e].f06 == 25) {
                    D_00B5E308[local_8e].f00 = 0;
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 > 25 && !local_Cd) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00542F40 ff7 func_00542F40 */
S_00542DBA_m10 *func_00542F40(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00B5E308[local_4i].f00) {
            D_00B5E308[local_4i].f00 = 1;
            D_00B5E308[local_4i].f06 = 0;
            return (S_00542DBA_m10 *)((int)&D_00B5E308[0].f00 + local_4i * 8);
        }
    }
    return 0;
}

/* @draft 0x00542FA5 ff7 func_00542FA5 */
void func_00542FA5(S_00542FA5_8 *arg0)
{
    s16 local_4Cm[2];
    s16 local_48g;
    int local_44h;
    s16 local_40f[2];
    s16 local_3C;
    s16 local_38c;
    S_00669EEE_m64 *local_34e;
    int local_30c;
    s16 local_2Cc;
    int local_28a[4];
    int local_18n[2];
    int local_10o[2];
    s16 local_8h;
    int local_4i;

    local_48g = 0;
    local_4Cm[0] = local_48g;
    local_4Cm[1] = arg0->f14;
    func_00662598((P_009E5084 *)(int)local_4Cm, (S_005D2B8F_C *)(int)local_28a);
    *(int *)((char *)local_10o + 2) = 0;
    *(int *)((char *)local_18n + 6) = *(int *)((char *)local_10o + 2);
    *(int *)((char *)local_18n + 2) = *(int *)((char *)local_18n + 6);
    local_8h = 0;
    for (local_38c = 0; local_8h < 200; local_8h++) {
        if (D_00B5E308[local_8h].f00) {
            local_38c++;
            local_40f[0] = func_00661FBD(D_00B5E308[local_8h].f04) * D_00B5E308[local_8h].f02 * D_00B5E308[local_8h].f06 / 20 * (arg0->f1A + 256) >> 20;
            local_40f[1] = func_00661FF8(D_00B5E308[local_8h].f04) * D_00B5E308[local_8h].f02 * D_00B5E308[local_8h].f06 / 20 * (arg0->f1A + 256) >> 20;
            local_3C = 0;
            func_00663133((S_00663133_8 *)(int)local_28a);
            func_006631C7((S_00660E0B_8 *)(int)local_28a);
            func_00662A63((P_009E5084 *)(int)local_40f, (S_00662A63_C *)(int)local_40f, (int *)(int)&local_44h);
            local_40f[0] += arg0->f04 + arg0->f0C * D_00B5E308[local_8h].f06;
            local_40f[1] += arg0->f06 + arg0->f0E * D_00B5E308[local_8h].f06;
            local_3C += arg0->f08 + arg0->f10 * D_00B5E308[local_8h].f06;
            func_00663133((S_00663133_8 *)D_00BEE1E0);
            func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
            func_00666D40();
            local_34e = (S_00669EEE_m64 *)D_00B5E300;
            local_34e->f00 = local_34e->f00 & 0xffffff | 0x2000000;
            local_34e->f07 = 104;
            local_34e->f07 = 106;
            local_30c = func_00667605((P_00A9D7E0 *)(int)local_40f, (int)&local_4i, (int *)(int)&local_44h);
            local_2Cc = D_00B5E308[local_8h].f06 < 17 ? 8 : 25 - D_00B5E308[local_8h].f06;
            local_34e->f04 = local_2Cc * 104 >> 3;
            local_34e->f05 = local_2Cc * 104 >> 3;
            local_34e->f06 = 0 * local_4i >> 3;
            func_00669EEE(local_34e);
        }
    }
}

/* @draft 0x0054325E ff7 func_0054325E */
void func_0054325E(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_0054325E_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0054325E_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089A3A8 = func_00688905(0, D_00B5E948);
    local_24o->f0C = -local_24o->f02 * 128;
    func_00662598((P_009E5084 *)((int)local_24o + 12), (S_005D2B8F_C *)(int)local_54g);
    D_0089A39C = local_24o->f18;
    D_0089A3A0 = (local_24o->f1A + 256) * 0x1a00 >> 8;
    D_0089A398 = D_0089A3A0;
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)&D_0089A398);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089A3B2 = D_00B5E304 * 16;
    D_00B5E300 = func_005D1B14((S_005D1B14_8 *)&D_0089A3A8, D_00BD27D8 + 112, 12, D_00B5E300);
    if (D_00DB2454) {
    } else {
        local_24o->f1A += 8;
        if (local_24o->f02 < 8) {
            D_00B5E304++;
        }
        if (local_24o->f02 > 37) {
            D_00B5E304--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 45) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x005433FE ff7 func_005433FE */
void func_005433FE(int arg0, int arg1)
{
    D_00B5E300 = (S_0044246C_m50 *)D_00D7FB00;
    D_00B5E304 = 0;
    func_00542650();
    func_005BFCAE(arg0, arg1, 4, (int)func_0054272E);
    func_00430CA2(105, arg1, 64);
    D_0089A374 = 9;
}
