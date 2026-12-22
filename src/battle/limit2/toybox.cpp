#include "game.h"

/* @draft 0x004CBD60 ff7 func_004CBD60 */
void func_004CBD60(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B28898) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_00823260;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT2/TOYBOX", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B28898, local_18e);
    }
}

/* @draft 0x004CBDF0 ff7 func_004CBDF0 */
int func_004CBDF0(int arg0, int arg1)
{
    func_004CBE54(arg0, arg1, 0);
    return 0;
}

/* @draft 0x004CBE09 ff7 func_004CBE09 */
int func_004CBE09(int arg0, int arg1)
{
    func_004CBE54(arg0, arg1, 1);
    return 0;
}

/* @draft 0x004CBE22 ff7 func_004CBE22 */
int func_004CBE22(int arg0, int arg1)
{
    func_004CBE54(arg0, arg1, 2);
    return 0;
}

/* @draft 0x004CBE3B ff7 func_004CBE3B */
int func_004CBE3B(int arg0, int arg1)
{
    func_004CBE54(arg0, arg1, 3);
    return 0;
}

/* @draft 0x004CBE54 ff7 func_004CBE54 */
void func_004CBE54(int arg0, int arg1, int arg2)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_004CBD60();
    D_00B28890 = arg0;
    D_00B28894 = arg1;
    switch (arg2) {
    case 0:
        func_005BEBC0((int)func_004CBEF0);
        break;
    case 1:
        func_005BEBC0((int)func_004CC5FF);
        break;
    case 2:
        func_005BEBC0((int)func_004CCBE4);
        break;
    case 3:
        func_005BEBC0((int)func_004CCD3D);
    }
}

/* @draft 0x004CBEF0 ff7 func_004CBEF0 */
void func_004CBEF0(void)
{
    S_004CBEF0_m38 *local_38j;
    int local_34h;
    int local_30i;
    int local_2Ci;
    int unused_28o;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int local_18a;
    int unused_14j[2];
    int local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    local_38j = (S_004CBEF0_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_38j->f00 = 0xffff;
    func_005BFE39(D_00B28890, (S_005BFE39_C *)(int)local_8h);
    local_8h[1] = 0;
    func_005D2D70(D_00B28894, D_00BD2828[D_00B28894].f2B, (P_00BADF18 *)&D_00B28888);
    local_34h = D_00B28888 - local_8h[0];
    local_30i = 0;
    local_2Ci = D_00B2888C - local_4i;
    func_00663370((P_00A21A58 *)(int)&local_34h, (P_00A21A58 *)(int)&local_34h);
    local_24e = func_005D31B0((P_00A97BB4 *)D_008232C8, (P_00A97BB4 *)(int)&local_34h, (P_00A21A58 *)(int)&local_1Cf);
    if (local_18a < 0) {
        local_24e = -local_24e;
    }
    local_38j = (S_004CBEF0_m38 *)(func_005BEBC0((int)func_004CC0FA) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_38j + 4) = *(Block8 *)local_8h;
    local_20b = 0x6c0;
    local_38j->f0C = 0;
    local_38j->f0E = 0xff00;
    local_38j->f10 = local_24e;
    local_38j->f12 = 0;
    local_38j->f14 = (local_20b << 12) / 750 / 8;
    local_Cj = local_20b * 750;
    local_38j->f16 = local_Cj / 650;
    local_38j->f18 = local_Cj / 900;
    local_38j = (S_004CBEF0_m38 *)(func_005BEBC0((int)func_004CC36C) * 32 + (int)&D_00BECDC8[0].f00);
    if (local_20b > 0x4f2) {
        local_20b = 0x4f2;
    }
    *(Block8 *)((char *)local_38j + 4) = *(Block8 *)local_8h;
    local_38j->f0C = local_20b / 2;
    local_38j->f0E = local_38j->f0C / 2;
    local_38j->f12 = (local_20b << 12) / 350;
    local_38j->f14 = local_20b * 55 / 600;
    func_005BFF63(32, func_005C00A2(D_00B28890), 164);
}

/* @draft 0x004CC0FA ff7 func_004CC0FA */
void func_004CC0FA(void)
{
    s16 local_78h[2];
    s16 local_74j;
    S_004CC0FA_m70 *local_70;
    int unused_6Ce;
    s16 local_68e[2];
    s16 local_64f;
    int local_60f;
    int local_5Cf[8];
    int local_3Ch[4];
    int local_2Ce[1];
    int local_28c[2];
    int unused_20;
    s16 local_1Cc[2];
    s16 local_18a;
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_70 = (S_004CC0FA_m70 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_78h[0] = 0;
    local_78h[1] = 0;
    local_74j = local_70->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_78h, (S_00663133_8 *)(int)local_3Ch);
    local_68e[0] = local_70->f16;
    local_68e[1] = 0;
    local_64f = 0;
    local_1Cc[0] = 0;
    local_1Cc[1] = local_70->f10 + 0x400;
    local_18a = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_5Cf);
    func_00661AF5((S_005D2B8F_C *)(int)local_5Cf, (S_005D2B8F_C *)(int)local_3Ch, (S_00663133_8 *)(int)local_3Ch);
    func_006616C7((S_005D2B8F_C *)(int)local_5Cf, (P_009E5084 *)(int)local_68e, (S_006616C7_10 *)(int)(char *)((char *)local_2Ce + 2));
    *(int *)((char *)local_2Ce + 2) += local_70->f04;
    *(int *)((char *)local_28c + 2) += local_70->f06 - local_70->f18;
    *(int *)((char *)local_28c + 6) += local_70->f08;
    local_8i = local_70->f12;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_3Ch, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ch, (S_00660E0B_8 *)(int)local_3Ch);
    func_00663133((S_00663133_8 *)(int)local_3Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ch);
    local_14n = (S_005D1B14_8 *)D_00B28870;
    local_14n->f00 = func_00688905(1, D_00B28898);
    local_14n->f04 = 128;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_70->f02 >= 26) {
        local_70->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_70->f02 == 16) {
            for (local_60f = 0; local_60f < 10; local_60f++) {
                if (D_00B28890 & 1 << local_60f) {
                    func_005C00C8(local_60f);
                }
            }
        }
        if (local_70->f02 >= 10 && local_70->f02 < 14) {
            local_70->f0C += local_70->f0E;
        }
        if (local_70->f02 < 8) {
            local_70->f12 += local_70->f14;
        }
        local_70->f02++;
    }
}

/* @draft 0x004CC36C ff7 func_004CC36C */
void func_004CC36C(void)
{
    S_004CC36C_m24 *local_24k;
    S_004CC36C_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_24k = (S_004CC36C_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_24k->f02 >= 14 && local_24k->f02 <= 17) {
            for (local_14b = 0; local_14b < 12; local_14b++) {
                local_20i = (S_004CC36C_m20 *)(func_005BEBC0((int)func_004CC520) * 32 + (int)&D_00BECDC8[0].f00);
                local_10 = rand() % 0x1000 - 0x800;
                local_Ci = 0;
                local_8h = rand() % 0x1000 - 0x800;
                func_00663370((P_00A21A58 *)(int)&local_10, (P_00A21A58 *)(int)&local_10);
                local_1Cj = local_24k->f0C - local_24k->f0E + rand() % (local_24k->f0E * 2);
                local_20i->f04 = local_24k->f04 + (local_1Cj * local_10 >> 12);
                local_20i->f06 = local_24k->f06;
                local_20i->f08 = local_24k->f08 + (local_1Cj * local_8h >> 12);
                local_20i->f12 = local_24k->f12;
                local_18e = local_24k->f14 + rand() % 32;
                local_20i->f16 = local_18e * local_10 >> 12;
                local_20i->f18 = local_18e * local_8h >> 12;
            }
        }
        if (local_24k->f02 >= 26) {
            local_24k->f00 = 0xffff;
        }
        local_24k->f02++;
    }
}

/* @draft 0x004CC520 ff7 func_004CC520 */
void func_004CC520(void)
{
    S_004CC520_m4 *local_4i;

    local_4i = (S_004CC520_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008232E8 = func_00688945(0, D_00B28898);
    D_008232DC = local_4i->f02 * 32;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f12, 0);
    func_00666D40();
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_008232D8, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 7) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f16;
        local_4i->f08 += local_4i->f18;
        local_4i->f02++;
    }
}

/* @draft 0x004CC5FF ff7 func_004CC5FF */
void func_004CC5FF(void)
{
    S_004CC5FF_m10 *local_10i;
    int local_Cd;
    s16 local_8e[2];
    int local_4i;

    local_10i = (S_004CC5FF_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i->f00 = 0xffff;
    func_005BFE39(D_00B28890, (S_005BFE39_C *)(int)local_8e);
    local_8e[1] = 0;
    local_10i = (S_004CC5FF_m10 *)(func_005BEBC0((int)func_004CC758) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_10i + 4) = *(Block8 *)local_8e;
    local_10i->f0C = rand() % 0x1000;
    local_Cd = 0x6a4;
    local_10i->f12 = (local_Cd << 12) / 0x41a;
    local_10i->f16 = 0xf254;
    local_10i->f18 = 583;
    D_00B28880 = func_00688905(2, D_00B28898);
    local_10i = (S_004CC5FF_m10 *)(func_005BEBC0((int)func_004CC940) * 32 + (int)&D_00BECDC8[0].f00);
    if (local_Cd > 0x4f2) {
        local_Cd = 0x4f2;
    }
    *(Block8 *)((char *)local_10i + 4) = *(Block8 *)local_8e;
    local_10i->f0C = 0xa28;
    local_10i->f0E = 0x6a4;
    local_10i->f12 = (local_Cd << 12) / 350;
    local_10i->f14 = local_Cd * 100 / 600;
    func_005BFF63(32, func_005C00A2(D_00B28890), 133);
}

/* @draft 0x004CC758 ff7 func_004CC758 */
void func_004CC758(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_004CC758_m24 *local_24g;
    int local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24g = (S_004CC758_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_24g->f0C;
    local_18c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
    *(int *)((char *)local_34h + 2) = local_24g->f04;
    *(int *)((char *)local_34h + 6) = local_24g->f06 + local_24g->f16;
    *(int *)((char *)local_2Cl + 2) = local_24g->f08;
    local_8h = local_24g->f12;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
    func_00663133((S_00663133_8 *)(int)local_44j);
    func_006631C7((S_00660E0B_8 *)(int)local_44j);
    local_14p = (S_005D1B14_8 *)D_00B28870;
    local_14p->f00 = D_00B28880;
    local_14p->f04 = 384;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_24g->f02 >= 26) {
        local_24g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_24g->f02 == 16) {
            for (local_20d = 0; local_20d < 10; local_20d++) {
                if (D_00B28890 & 1 << local_20d) {
                    func_005C00C8(local_20d);
                }
            }
        }
        if (local_24g->f02 < 6) {
            local_24g->f16 += local_24g->f18;
        }
        if (local_24g->f02 == 6) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_24g + 4)), 166);
        }
        local_24g->f02++;
    }
}

/* @draft 0x004CC940 ff7 func_004CC940 */
void func_004CC940(void)
{
    S_004CC940_m24 *local_24k;
    S_004CC940_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_24k = (S_004CC940_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_24k->f02 >= 6 && local_24k->f02 <= 9) {
            for (local_14b = 0; local_14b < 12; local_14b++) {
                local_20i = (S_004CC940_m20 *)(func_005BEBC0((int)func_004CCAF5) * 32 + (int)&D_00BECDC8[0].f00);
                local_10 = rand() % 0x1000 - 0x800;
                local_Ci = 0;
                local_8h = rand() % 0x1000 - 0x800;
                func_00663370((P_00A21A58 *)(int)&local_10, (P_00A21A58 *)(int)&local_10);
                local_1Cj = local_24k->f0E + rand() % (local_24k->f0C - local_24k->f0E + 100);
                local_20i->f04 = local_24k->f04 + (local_1Cj * local_10 >> 12);
                local_20i->f06 = local_24k->f06;
                local_20i->f08 = local_24k->f08 + (local_1Cj * local_8h >> 12);
                local_20i->f12 = local_24k->f12;
                local_18e = local_24k->f14 + rand() % 32;
                local_20i->f16 = local_18e * local_10 >> 12;
                local_20i->f18 = local_18e * local_8h >> 12;
            }
        }
        if (local_24k->f02 >= 26) {
            local_24k->f00 = 0xffff;
        }
        local_24k->f02++;
    }
}

/* @draft 0x004CCAF5 ff7 func_004CCAF5 */
void func_004CCAF5(void)
{
    S_004CCAF5_m4 *local_4i;

    local_4i = (S_004CCAF5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008232F0 = func_00688985(0, D_00B28898);
    D_008232F4 = func_00688945(0, D_00B28898);
    D_008232FC = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f12, 0);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008232F0, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 11) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f16;
        local_4i->f08 += local_4i->f18;
        local_4i->f02++;
    }
}

/* @draft 0x004CCBE4 ff7 func_004CCBE4 */
void func_004CCBE4(void)
{
    S_004CCBE4_m10 *local_10i;
    int local_Cd;
    s16 local_8e[2];
    int local_4i;

    local_10i = (S_004CCBE4_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i->f00 = 0xffff;
    func_005BFE39(D_00B28890, (S_005BFE39_C *)(int)local_8e);
    local_8e[1] = 0;
    local_10i = (S_004CCBE4_m10 *)(func_005BEBC0((int)func_004CC758) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_10i + 4) = *(Block8 *)local_8e;
    local_10i->f0C = rand() % 0x1000;
    local_Cd = 0x5dc;
    local_10i->f12 = (local_Cd << 12) / 0x578;
    local_10i->f16 = 0xf254;
    local_10i->f18 = 583;
    D_00B28880 = func_00688905(3, D_00B28898);
    local_10i = (S_004CCBE4_m10 *)(func_005BEBC0((int)func_004CC940) * 32 + (int)&D_00BECDC8[0].f00);
    if (local_Cd > 0x4f2) {
        local_Cd = 0x4f2;
    }
    *(Block8 *)((char *)local_10i + 4) = *(Block8 *)local_8e;
    local_10i->f0C = 0x8fc;
    local_10i->f0E = 0x578;
    local_10i->f12 = (local_Cd << 12) / 350;
    local_10i->f14 = local_Cd * 100 / 600;
    func_005BFF63(32, func_005C00A2(D_00B28890), 133);
}

/* @draft 0x004CCD3D ff7 func_004CCD3D */
void func_004CCD3D(void)
{
    S_004CCD3D_m10 *local_10i;
    int local_Cd;
    s16 local_8e[2];
    int local_4i;

    local_10i = (S_004CCD3D_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i->f00 = 0xffff;
    func_005BFE39(D_00B28890, (S_005BFE39_C *)(int)local_8e);
    local_8e[1] = 0;
    local_10i = (S_004CCD3D_m10 *)(func_005BEBC0((int)func_004CC758) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_10i + 4) = *(Block8 *)local_8e;
    local_10i->f0C = rand() % 0x1000;
    local_Cd = 900;
    local_10i->f12 = (local_Cd << 12) / 800;
    local_10i->f16 = 0xf254;
    local_10i->f18 = 583;
    D_00B28880 = func_00688905(4, D_00B28898);
    local_10i = (S_004CCD3D_m10 *)(func_005BEBC0((int)func_004CC940) * 32 + (int)&D_00BECDC8[0].f00);
    if (local_Cd > 0x4f2) {
        local_Cd = 0x4f2;
    }
    *(Block8 *)((char *)local_10i + 4) = *(Block8 *)local_8e;
    local_10i->f0C = 0x578;
    local_10i->f0E = 900;
    local_10i->f12 = (local_Cd << 12) / 350;
    local_10i->f14 = local_Cd * 100 / 600;
    func_005BFF63(32, func_005C00A2(D_00B28890), 133);
}
