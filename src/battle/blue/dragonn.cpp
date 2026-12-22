#include "game.h"

/* @draft 0x005707C0 ff7 func_005707C0 */
void func_005707C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B96828) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_008A0E58;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/dragonn", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B96828, local_18e);
    }
}

/* @draft 0x00570850 ff7 func_00570850 */
void func_00570850(int arg0, int arg1)
{
    func_005707C0();
    func_0057086A(arg0, arg1);
}

/* @draft 0x0057086A ff7 func_0057086A */
void func_0057086A(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B96824 = local_4i;
            }
        }
    }
    func_005BEBC0((int)func_00570906);
    func_005BFF63(32, func_005C00A2(arg0), 304);
}

/* @draft 0x00570906 ff7 func_00570906 */
void func_00570906(void)
{
    S_00570906_m8 *local_8a;
    S_00570906_m4 *local_4i;

    local_8a = (S_00570906_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    local_8a = (S_00570906_m8 *)(func_005BEBC0((int)func_00570BF9) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B96824, D_00BD2828[D_00B96824].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_8a->f0C = 0;
    local_8a->f0E = 0xfee0;
    local_8a->f10 = 0x1000;
    local_8a->f12 = local_8a->f10 / 12;
    local_8a->f14 = 0;
    local_8a->f16 = local_8a->f10 / 12;
    local_8a->f18 = 0;
    local_4i = (S_00570906_m4 *)(func_005BEBC0((int)func_00570A46) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
    local_4i->f0C = 0;
    local_4i->f0E = 32;
    local_4i->f10 = 0x1333;
    local_4i->f12 = local_4i->f10 / 12;
    local_4i->f14 = 0;
    local_4i->f16 = local_4i->f10 / 12;
}

/* @draft 0x00570A46 ff7 func_00570A46 */
void func_00570A46(void)
{
    s16 local_40k[2];
    s16 local_3Cl;
    S_00570A46_m38 *local_38f;
    int local_34e[8];
    S_005D1B14_8 *local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_38f = (S_00570A46_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0;
    local_40k[1] = 0;
    local_3Cl = local_38f->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34e);
    local_8h = local_38f->f14;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_34e, (P_00A97BB4 *)(int)&local_10);
    func_005D2A15((P_009E5084 *)((int)local_38f + 4), -(local_38f->f14 >> 2), (S_005D2B8F_C *)(int)local_34e);
    func_00663133((S_00663133_8 *)(int)local_34e);
    func_006631C7((S_00660E0B_8 *)(int)local_34e);
    local_14b = (S_005D1B14_8 *)func_00660AC0(0);
    local_14b->f00 = func_00688905(5, D_00B96828);
    local_14b->f04 = 8;
    local_14b->f08 = 0;
    local_14b->f0A = 128;
    local_14b->f0C = 32;
    local_14b->f0E = 0;
    D_00C10118 = func_005D1B14(local_14b, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38f->f02 >= 52) {
        local_38f->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38f->f0C += local_38f->f0E;
        if (local_38f->f02 < 12) {
            local_38f->f14 += local_38f->f12;
        } else if (local_38f->f02 >= 40) {
            local_38f->f14 -= local_38f->f16;
        } else {
            local_38f->f14 = local_38f->f10;
        }
        local_38f->f02++;
    }
}

/* @draft 0x00570BF9 ff7 func_00570BF9 */
void func_00570BF9(void)
{
    S_00570BF9_m8 *local_8a;
    S_00570BF9_m4 *local_4i;

    local_8a = (S_00570BF9_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8a->f02 == D_008A0F00[local_8a->f18] && local_8a->f18 < 8) {
            if (local_8a->f18 < 4) {
                local_4i = (S_00570BF9_m4 *)(func_005BEBC0((int)func_00570D94) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
                local_4i->f0C = 0;
                local_4i->f0E = local_8a->f0E;
                local_4i->f10 = local_8a->f10;
                local_4i->f12 = local_8a->f12;
                local_4i->f18 = local_8a->f18;
            } else {
                local_4i = (S_00570BF9_m4 *)(func_005BEBC0((int)func_00570F6D) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
                local_4i->f0C = 512;
                local_4i->f0E = local_8a->f0E;
                local_4i->f10 = local_8a->f14;
                local_4i->f12 = local_8a->f16;
                local_4i->f18 = local_8a->f18 - 4;
            }
            local_8a->f18++;
        }
        if (local_8a->f02 == 55) {
            func_005C00C8(D_00B96824);
        }
        if (local_8a->f02 >= 60) {
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
    }
}

/* @draft 0x00570D94 ff7 func_00570D94 */
void func_00570D94(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_00570D94_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_00570D94_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0;
    local_40k[1] = local_38e->f0C;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f10;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(D_008A0EE0[local_38e->f18], D_00B96828);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_38e->f02 < 8) {
        local_14p->f0A = 0x1000 - local_38e->f02 * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 12) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f0C += local_38e->f0E;
        local_38e->f10 -= local_38e->f12;
        if (local_38e->f10 < 0) {
            local_38e->f10 = 0;
        }
        local_38e->f02++;
    }
}

/* @draft 0x00570F6D ff7 func_00570F6D */
void func_00570F6D(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_00570F6D_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_00570F6D_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0;
    local_40k[1] = local_38e->f0C;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f10;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(D_008A0EF0[local_38e->f18], D_00B96828);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_38e->f02 >= 4) {
        local_14p->f0A = (local_38e->f02 - 4) * 512;
        if (local_14p->f0A > 0x1000) {
            local_14p->f0A = 0x1000;
        }
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 12) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f0C += local_38e->f0E;
        local_38e->f10 += local_38e->f12;
        local_38e->f02++;
    }
}
