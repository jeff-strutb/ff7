#include "game.h"

/* @draft 0x005101A0 ff7 func_005101A0 */
void func_005101A0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B41310) {
        local_E4o = 22;
        local_4i = (S_00428FFC_mC *)D_0088F7F0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/HO_DEN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B41310, local_18e);
    }
}

/* @draft 0x00510230 ff7 func_00510230 */
void func_00510230(int arg0, int arg1)
{
    D_00B412FC = 8;
    D_00B412F8 = 8;
    func_00510257(arg0, arg1);
}

/* @draft 0x00510257 ff7 func_00510257 */
void func_00510257(int arg0, int arg1)
{
    func_005101A0();
    func_005BFCAE(arg0, arg1, 4, (int)func_00510278);
}

/* @draft 0x00510278 ff7 func_00510278 */
void func_00510278(int arg0, int arg1)
{
    s16 local_10i[2];
    s16 local_Cd;
    S_00510278_m8 *local_8e;
    int unused_4m;

    local_8e = (S_00510278_m8 *)(func_005BEBC0((int)func_0051037D) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_8e + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8e + 12));
    local_10i[0] = local_8e->f0C - local_8e->f04;
    local_10i[1] = local_8e->f0E - local_8e->f06;
    local_Cd = local_8e->f10 - local_8e->f08;
    func_005D2B8F((P_00A76A1C *)(int)local_10i, (S_005D2B8F_C *)D_00B412C8);
    local_8e->f1C = arg0;
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 20);
    func_00430CA2(456, arg1, 64);
}

/* @draft 0x0051037D ff7 func_0051037D */
void func_0051037D(void)
{
    int unused_30e[3];
    S_0051037D_m24 *local_24i;
    int unused_20a;
    s16 local_1Ch;
    s16 local_18b;
    S_0051037D_m14 *local_14p;
    s16 local_10n[2];
    s16 local_Ck;
    int unused_8l[2];

    local_14p = (S_0051037D_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_14p->f02) {
            local_24i = (S_0051037D_m24 *)(func_005BEBC0((int)func_0051084E) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
        }
        if (local_14p->f02 < 12 && !(local_14p->f02 % 4)) {
            local_24i = (S_0051037D_m24 *)(func_005BEBC0((int)func_0051097B) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
        }
        if (local_14p->f02 >= 20 && local_14p->f02 < 28) {
            local_24i = (S_0051037D_m24 *)(func_005BEBC0((int)func_00511050) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
            local_24i->f16 = rand() % 4;
            local_24i->f0C = 0xfc00;
            local_24i->f10 = 0;
            local_24i->f0E = rand() % 0x1000;
        }
        if (local_14p->f02 == 20) {
            local_24i = (S_0051037D_m24 *)(func_005BEBC0((int)func_00510BB9) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
            local_10n[0] = local_14p->f0C - local_24i->f04;
            local_10n[1] = local_14p->f0E - local_24i->f06;
            local_Ck = local_14p->f10 - local_24i->f08;
            local_18b = func_006631F6(local_10n[0] * local_10n[0] + local_10n[1] * local_10n[1] + local_Ck * local_Ck);
            local_24i->f18 = local_18b * 0x1200 / 0xbb8;
            local_24i->f1A = 0;
            local_24i = (S_0051037D_m24 *)(func_005BEBC0((int)func_00510D78) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
            local_24i->f18 = local_18b;
            local_24i->f1A = 0;
        }
        if (local_14p->f02 > 27 && local_14p->f02 < 43) {
            for (local_1Ch = 0; local_1Ch < 2; local_1Ch++) {
                local_24i = (S_0051037D_m24 *)(func_005BEBC0((int)func_0051077D) * 32 + (int)&D_00BECDC8[0].f00);
                local_24i->f04 = local_14p->f0C + rand() % 0x4b0 + (-600);
                local_24i->f06 = local_14p->f0E + rand() % 0x4b0 + (-600);
                local_24i->f08 = local_14p->f10 + rand() % 0x4b0 + (-600);
            }
        }
        if (local_14p->f02 == 35) {
            func_005C00C8(local_14p->f1C);
            func_00430CA2(250, local_14p->f1C, 64);
        }
        local_14p->f02++;
        if (local_14p->f02 == 45) {
            func_005BFBD5(0, 10);
            local_14p->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051077D ff7 func_0051077D */
void func_0051077D(void)
{
    S_0051077D_m4 *local_4i;

    local_4i = (S_0051077D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F9A8 = func_00688985(21, D_00B41310);
    D_0088F9AC = func_00688945(21, D_00B41310);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0088F9B4 = local_4i->f02;
    D_00B412EC = func_005D1F6B((S_005D1F6B_8 *)&D_0088F9A8, D_00BD27D8 + 112, 12, D_00B412EC);
    if (!D_00DB2454 && D_0088F9A8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0088F9A8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051084E ff7 func_0051084E */
void func_0051084E(void)
{
    s16 local_8a;
    S_0051084E_m4 *local_4i;

    local_4i = (S_0051084E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F9B8 = func_00688985(20, D_00B41310);
    D_0088F9BC = func_00688945(20, D_00B41310);
    local_8a = local_4i->f02 < 28 ? 8 : 36 - local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f02 * 200 + 0x2000, 0);
    D_0088F9C4 = local_4i->f02 % 2;
    D_0088F9C2 = local_8a * 16;
    D_0088F9C1 = D_0088F9C2;
    D_0088F9C0 = D_0088F9C1;
    D_00B412EC = func_005D1F6B((S_005D1F6B_8 *)&D_0088F9B8, D_00BD27D8 + 112, 12, D_00B412EC);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 36) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051097B ff7 func_0051097B */
void func_0051097B(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_0051097B_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0051097B_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F9C8 = func_00688905(0, D_00B41310);
    local_4Cj[0] = local_24o->f02 * 64;
    local_4Cj[1] = local_24o->f02 * 128;
    local_48e = 0;
    func_00662598((P_009E5084 *)(int)local_4Cj, (S_005D2B8F_C *)(int)local_44c);
    D_00B41308 = 0x2000 - local_24o->f02 * 409;
    D_00B41304 = D_00B41308;
    D_00B41300 = D_00B41304;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00B41300);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088F9D2 = local_24o->f02 * 6;
    D_00B412EC = func_005D1B14((S_005D1B14_8 *)&D_0088F9C8, D_00BD27D8 + 112, 12, D_00B412EC);
    local_4Cj[0] = local_24o->f02 * 64;
    local_4Cj[1] = -local_24o->f02 * 128;
    local_48e = 0;
    func_00662598((P_009E5084 *)(int)local_4Cj, (S_005D2B8F_C *)(int)local_44c);
    D_00B41308 = 0x1800 - local_24o->f02 * 307;
    D_00B41304 = D_00B41308;
    D_00B41300 = D_00B41304;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00B41300);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00B412EC = func_005D1B14((S_005D1B14_8 *)&D_0088F9C8, D_00BD27D8 + 112, 12, D_00B412EC);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00510BB9 ff7 func_00510BB9 */
void func_00510BB9(void)
{
    int local_74i[4];
    int local_64j[2];
    int local_5Cj[2];
    int local_54h;
    int local_50e;
    int local_4Ci;
    int local_48c;
    int local_44d;
    int local_40b;
    int local_3Cf;
    int local_38;
    int local_34a;
    int local_30n;
    int local_2Cb;
    int local_28l;
    S_00510BB9_m24 *local_24m;
    int local_20m[8];

    local_24m = (S_00510BB9_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_54h = 5;
    local_50e = 6;
    local_4Ci = 7;
    local_48c = 8;
    local_44d = 9;
    local_40b = 10;
    local_3Cf = 11;
    local_38 = 12;
    local_34a = 13;
    local_30n = 14;
    local_2Cb = 15;
    local_28l = 16;
    func_00662598((P_009E5084 *)D_0088F9F8, (S_005D2B8F_C *)(int)local_74i);
    func_00661AF5((S_005D2B8F_C *)D_00B412C8, (S_005D2B8F_C *)(int)local_74i, (S_00663133_8 *)(int)local_74i);
    D_0088F9DC = local_24m->f18 * local_24m->f02 / 10;
    func_00662E50((S_005D2B8F_C *)(int)local_74i, (P_00A97BB4 *)D_0088F9D8);
    *(int *)((char *)local_64j + 2) = local_24m->f04;
    *(int *)((char *)local_64j + 6) = local_24m->f06;
    *(int *)((char *)local_5Cj + 2) = local_24m->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_74i, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088F9F2 = D_00B412FC * 16;
    D_0088F9E8 = func_00688905(*(int *)((char *)&local_4Ci + (local_24m->f02 % 7) * 4), D_00B41310);
    D_00B412EC = func_005D1B14((S_005D1B14_8 *)&D_0088F9E8, D_00BD27D8 + 112, 12, D_00B412EC);
    if (D_00DB2454) {
    } else {
        if (local_24m->f02 > 8) {
            D_00B412FC--;
        }
        local_24m->f02++;
        if (local_24m->f02 == 16) {
            local_24m->f00 = 0xffff;
        }
    }
}

/* @draft 0x00510D78 ff7 func_00510D78 */
void func_00510D78(void)
{
    int local_48g;
    int local_44f[4];
    int local_34e[2];
    int local_2Cc[2];
    S_00510D78_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00510D78_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088FA20 = func_00688985(20, D_00B41310);
    D_0088FA24 = func_00688945(20, D_00B41310);
    D_00B412F0 = 0;
    D_00B412F2 = 0;
    D_00B412F4 = local_24o->f18 * local_24o->f02 / 10;
    D_00B412DA = local_24o->f04;
    D_00B412DE = local_24o->f06;
    D_00B412E2 = local_24o->f08;
    func_00663133((S_00663133_8 *)D_00B412C8);
    func_006631C7((S_00660E0B_8 *)D_00B412C8);
    func_00662A63((P_009E5084 *)&D_00B412F0, (S_00662A63_C *)&D_00B412F0, (int *)(int)&local_48g);
    func_00662598((P_009E5084 *)D_0088FA30, (S_005D2B8F_C *)(int)local_44f);
    func_00661AF5((S_005D2B8F_C *)D_00B412C8, (S_005D2B8F_C *)(int)local_44f, (S_00663133_8 *)(int)local_44f);
    func_00662E50((S_005D2B8F_C *)(int)local_44f, (P_00A97BB4 *)D_0088FA00);
    *(int *)((char *)local_34e + 2) = D_00B412F0;
    *(int *)((char *)local_34e + 6) = D_00B412F2;
    *(int *)((char *)local_2Cc + 2) = D_00B412F4;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44f, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088FA1A = D_00B412F8 * 16;
    D_0088FA10 = func_00688905(17, D_00B41310);
    D_00B412EC = func_005D1B14((S_005D1B14_8 *)&D_0088FA10, D_00BD27D8 + 112, 12, D_00B412EC);
    D_0088FA10 = func_00688905(18, D_00B41310);
    D_00B412EC = func_005D1B14((S_005D1B14_8 *)&D_0088FA10, D_00BD27D8 + 112, 12, D_00B412EC);
    D_0088FA10 = func_00688905(19, D_00B41310);
    D_00B412EC = func_005D1B14((S_005D1B14_8 *)&D_0088FA10, D_00BD27D8 + 112, 12, D_00B412EC);
    func_005D2AB4((P_009E5084 *)&D_00B412F0, 0x3000, 0);
    D_0088FA2A = D_00B412F8 * 20;
    D_0088FA29 = D_0088FA2A;
    D_0088FA28 = D_0088FA29;
    D_0088FA2C = local_24o->f02 % 2;
    D_00B412EC = func_005D1F6B((S_005D1F6B_8 *)&D_0088FA20, D_00BD27D8 + 112, 12, D_00B412EC);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 > 8) {
            D_00B412F8--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 16) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00511050 ff7 func_00511050 */
void func_00511050(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    int local_34e;
    int local_30b;
    int local_2Cc;
    int local_28n;
    S_00511050_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_00511050_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_34e = 1;
    local_30b = 2;
    local_2Cc = 3;
    local_28n = 4;
    func_0066239E((P_00B3F1F0 *)((int)local_24l + 12), (S_00663133_8 *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B412C8, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)D_0088FA38);
    *(int *)((char *)local_44h + 2) = local_24l->f04;
    *(int *)((char *)local_44h + 6) = local_24l->f06;
    *(int *)((char *)local_3C + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088FA52 = 128 - local_24l->f02 * 32;
    D_0088FA48 = func_00688905(*(int *)((char *)&local_34e + local_24l->f16 * 4), D_00B41310);
    D_00B412EC = func_005D1B14((S_005D1B14_8 *)&D_0088FA48, D_00BD27D8 + 112, 12, D_00B412EC);
    if (D_00DB2454) {
    } else {
        local_24l->f02++;
        if (local_24l->f02 == 4) {
            local_24l->f00 = 0xffff;
        }
    }
}
