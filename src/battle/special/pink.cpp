#include "game.h"

/* @draft 0x00520200 ff7 func_00520200 */
void func_00520200(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4F3A8) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_008938A8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/PINK", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4F3A8, local_18e);
    }
}

/* @draft 0x00520290 ff7 func_00520290 */
void func_00520290(int arg0, int arg1)
{
    D_00B4F3AC = 0;
    D_00B4DA98 = 0;
    D_00B4DA9C = 0;
    func_005202C2(arg0, arg1);
}

/* @draft 0x005202C2 ff7 func_005202C2 */
void func_005202C2(int arg0, int arg1)
{
    int local_8a;
    s16 local_4i;

    D_00B4DA94 = arg0;
    func_00520200();
    local_8a = func_005BEBC0((int)func_00520376) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)(local_8a + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)(local_8a + 12));
    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00B4ED68[local_4i].f00 = 0;
    }
    func_00520F3D();
    func_00430CA2(287, arg1, 64);
}

/* @draft 0x00520376 ff7 func_00520376 */
void func_00520376(void)
{
    S_00520376_m24 *local_24k;
    int unused_20c[2];
    s16 local_18g;
    s16 local_14e;
    S_00520376_m10 *local_10c;
    s16 local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_10c = (S_00520376_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00B4DA9C, 0, D_00B4DA9C);
    if (D_00DB2454) {
    } else {
        if (local_10c->f02 < 16) {
            D_00B4DA9C += 4;
        }
        if (local_10c->f02 > 94) {
            D_00B4DA9C -= 4;
        }
        if (!local_10c->f02) {
            local_4i = func_00662033(local_10c->f0C - local_10c->f04, local_10c->f10 - local_10c->f08);
            local_24k = (S_00520376_m24 *)(func_005BEBC0((int)func_005206B6) * 32 + (int)&D_00BECDC8[0].f00);
            local_24k->f04 = local_10c->f04;
            local_24k->f06 = local_10c->f06;
            local_24k->f08 = local_10c->f08;
            local_24k->f0C = (local_10c->f0C - local_10c->f04) / 20;
            local_24k->f0E = 0;
            local_24k->f10 = (local_10c->f10 - local_10c->f08) / 20;
            local_24k->f14 = local_4i;
            local_24k->f1A = 0;
            local_24k = (S_00520376_m24 *)(func_005BEBC0((int)func_00520B53) * 32 + (int)&D_00BECDC8[0].f00);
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
        if (local_10c->f02 == 48) {
            for (local_18g = 0; local_18g < 10; local_18g++) {
                if (D_00B4DA94 & 1 << local_18g) {
                    local_24k = (S_00520376_m24 *)(func_005BEBC0((int)func_00520CEC) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_18g, D_00BD2828[local_18g].f2B, (P_00BADF18 *)((int)local_24k + 4));
                }
            }
            func_00430CA2(411, -1, 64);
        }
        if (local_10c->f02 == 80) {
            for (local_18g = 0; local_18g < 10; local_18g++) {
                if (D_00B4DA94 & 1 << local_18g) {
                    func_005C00C8(local_18g);
                }
            }
        }
        local_10c->f02++;
        if (local_10c->f02 == 110) {
            D_00B4F3AC = 1;
            local_10c->f00 = 0xffff;
        }
    }
}

/* @draft 0x005206B6 ff7 func_005206B6 */
void func_005206B6(void)
{
    S_005206B6_m10 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_0052089B_8 *local_4i;

    local_4i = (S_0052089B_8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0052089B(local_4i);
    if (D_00DB2454) {
    } else {
        local_4i->f1A += 10;
        if (local_4i->f02 > 0 && local_4i->f02 < 25) {
            for (local_8e = 0; local_8e < 4; local_8e++) {
                local_10i = func_00520836();
                if (local_10i) {
                    local_10i->f02 = rand() % 800;
                    local_10i->f04 = rand() & 0xfff;
                }
            }
        }
        local_8e = 0;
        for (local_Cd = 0; local_8e < 200; local_8e++) {
            if (D_00B4ED68[local_8e].f00) {
                local_Cd++;
                D_00B4ED68[local_8e].f04 -= 128;
                D_00B4ED68[local_8e].f06++;
                if (D_00B4ED68[local_8e].f06 == 25) {
                    D_00B4ED68[local_8e].f00 = 0;
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 > 25 && !local_Cd) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00520836 ff7 func_00520836 */
S_005206B6_m10 *func_00520836(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00B4ED68[local_4i].f00) {
            D_00B4ED68[local_4i].f00 = 1;
            D_00B4ED68[local_4i].f06 = 0;
            return (S_005206B6_m10 *)((int)&D_00B4ED68[0].f00 + local_4i * 8);
        }
    }
    return 0;
}

/* @draft 0x0052089B ff7 func_0052089B */
void func_0052089B(S_0052089B_8 *arg0)
{
    s16 local_48j[2];
    s16 local_44g;
    int local_40i;
    s16 local_3Ci[2];
    s16 local_38c;
    s16 local_34e;
    int unused_30n;
    s16 local_2Cf;
    int local_28a[4];
    int local_18n[2];
    int local_10o[2];
    s16 local_8h;
    int unused_4m;

    D_00893930 = func_00688985(2, D_00B4F3A8);
    D_00893934 = func_00688945(2, D_00B4F3A8);
    local_44g = 0;
    local_48j[0] = local_44g;
    local_48j[1] = arg0->f14;
    func_00662598((P_009E5084 *)(int)local_48j, (S_005D2B8F_C *)(int)local_28a);
    *(int *)((char *)local_10o + 2) = 0;
    *(int *)((char *)local_18n + 6) = *(int *)((char *)local_10o + 2);
    *(int *)((char *)local_18n + 2) = *(int *)((char *)local_18n + 6);
    local_8h = 0;
    for (local_34e = 0; local_8h < 200; local_8h++) {
        if (D_00B4ED68[local_8h].f00) {
            local_34e++;
            local_3Ci[0] = func_00661FBD(D_00B4ED68[local_8h].f04) * D_00B4ED68[local_8h].f02 * D_00B4ED68[local_8h].f06 / 20 * (arg0->f1A + 256) >> 20;
            local_3Ci[1] = func_00661FF8(D_00B4ED68[local_8h].f04) * D_00B4ED68[local_8h].f02 * D_00B4ED68[local_8h].f06 / 20 * (arg0->f1A + 256) >> 20;
            local_38c = 0;
            func_00663133((S_00663133_8 *)(int)local_28a);
            func_006631C7((S_00660E0B_8 *)(int)local_28a);
            func_00662A63((P_009E5084 *)(int)local_3Ci, (S_00662A63_C *)(int)local_3Ci, (int *)(int)&local_40i);
            local_3Ci[0] += arg0->f04 + arg0->f0C * D_00B4ED68[local_8h].f06;
            local_3Ci[1] += arg0->f06 + arg0->f0E * D_00B4ED68[local_8h].f06;
            local_38c += arg0->f08 + arg0->f10 * D_00B4ED68[local_8h].f06;
            local_2Cf = D_00B4ED68[local_8h].f06 < 17 ? 8 : 25 - D_00B4ED68[local_8h].f06;
            func_005D2AB4((P_009E5084 *)(int)local_3Ci, D_00B4ED68[local_8h].f06 * 64 + 0x800, 0);
            D_0089393A = local_2Cf * 16;
            D_00893939 = D_0089393A;
            D_00893938 = D_00893939;
            D_00B4DA90 = func_005D1F6B((S_005D1F6B_8 *)&D_00893930, D_00BD27D8 + 112, 12, D_00B4DA90);
        }
    }
}

/* @draft 0x00520B53 ff7 func_00520B53 */
void func_00520B53(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_00520B53_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00520B53_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00893950 = func_00688905(0, D_00B4F3A8);
    local_24o->f0C = -local_24o->f02 * 128;
    func_00662598((P_009E5084 *)((int)local_24o + 12), (S_005D2B8F_C *)(int)local_54g);
    D_00893944 = local_24o->f18;
    D_00893948 = (local_24o->f1A + 256) * 0x1a00 >> 8;
    D_00893940 = D_00893948;
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)&D_00893940);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089395A = D_00B4DA98 * 16;
    D_00B4DA90 = func_005D1B14((S_005D1B14_8 *)&D_00893950, D_00BD27D8 + 112, 12, D_00B4DA90);
    if (D_00DB2454) {
    } else {
        local_24o->f1A += 10;
        if (local_24o->f02 < 8) {
            D_00B4DA98++;
        }
        if (local_24o->f02 > 37) {
            D_00B4DA98--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 45) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00520CEC ff7 func_00520CEC */
void func_00520CEC(void)
{
    int local_60j;
    int local_5Cj[9];
    s16 local_38h;
    s16 local_34f[2];
    s16 local_30d;
    s16 local_2Ch;
    s16 local_28b[8];
    S_00520CEC_m18 *local_18c;
    s16 local_14a;
    int unused_10j;
    S_00520CEC_mC *local_Cj;
    int unused_8k;
    s16 local_4i;

    local_Cj = (S_00520CEC_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00893970 = func_00688905(1, D_00B4F3A8);
    for (local_14a = 0; local_14a < 3; local_14a++) {
        *(s16 *)((char *)&local_2Ch + local_14a * 2) = 0;
        local_34f[local_14a + 1] = 0;
        *(s16 *)((char *)&local_38h + local_14a * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_Cj + 4), (P_00A21A58 *)(int)(char *)((char *)local_28b + 2), (int *)(int)&local_60j);
    local_28b[0] = local_Cj->f02 * 240 + 0x800;
    local_30d = local_28b[0];
    local_38h = local_30d;
    func_00662598((P_009E5084 *)D_00893980, (S_005D2B8F_C *)(int)local_5Cj);
    func_006619F6((S_00663133_8 *)(int)&local_38h, (S_005D2B8F_C *)(int)local_5Cj);
    func_00663133((S_00663133_8 *)(int)&local_38h);
    func_006631C7((S_00660E0B_8 *)(int)&local_38h);
    func_00662E1F(0, 0, 0);
    D_0089397A = local_Cj->f02 * 100;
    D_00B4DA90 = func_005D1B14((S_005D1B14_8 *)&D_00893970, D_00BD27D8 + 112, 12, D_00B4DA90);
    if (D_00DB2454) {
    } else {
        if (local_Cj->f02 < 20) {
            local_18c = (S_00520CEC_m18 *)(func_005211AE() * 32 + (int)D_00B4DAA8);
            local_18c->f04 = local_Cj->f04;
            local_18c->f06 = -rand() % 100;
            local_18c->f08 = local_Cj->f08;
            local_4i = rand() % 0x1000;
            local_18c->f0C = func_00661FF8(local_4i) * 60 >> 12;
            local_18c->f10 = func_00661FBD(local_4i) * 60 >> 12;
            local_18c->f0E = -150 - rand() % 50;
            local_18c->f16 = rand() % 2;
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 40) {
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x00520F3D ff7 func_00520F3D */
void func_00520F3D(void)
{
    s16 local_8a;
    S_00520F3D_m4 *local_4i;

    local_4i = (S_00520F3D_m4 *)D_00B4DAA8;
    for (local_8a = 0; local_8a < 150; local_8a++) {
        local_4i->f02 = 0;
        local_4i->f00 = 0;
        local_4i += 8;
    }
    func_005BEBC0((int)func_00520F97);
}

/* @draft 0x00520F97 ff7 func_00520F97 */
void func_00520F97(void)
{
    S_00520F97_m8 *local_8a;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = (S_00520F97_m8 *)D_00B4DAA8;
    for (D_00B4DAA0 = 0; D_00B4DAA0 < 150; D_00B4DAA0++) {
        if (local_8a->f00 == 1) {
            func_00521031();
            if (local_8a->f00 == -1) {
                local_8a->f02 = 0;
                local_8a->f00 = 0;
            }
        }
        local_8a += 8;
    }
    if (D_00B4F3AC == 1) {
        *local_4i = 0xffff;
    }
}

/* @draft 0x00521031 ff7 func_00521031 */
void func_00521031(void)
{
    int local_Cb;
    int local_8;
    S_00521031_m4 *local_4i;

    local_4i = (S_00521031_m4 *)(D_00B4DAA0 * 32 + (int)D_00B4DAA8);
    local_Cb = 3;
    local_8 = 4;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f16 * 0x800 + 0x800, 0);
    D_00893960 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B4F3A8);
    D_00893964 = func_00688945(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B4F3A8);
    D_0089396A = (local_4i->f02 < 22 ? 8 : 30 - local_4i->f02) * 16;
    D_00893969 = D_0089396A;
    D_00893968 = D_00893969;
    D_00B4DA90 = func_005D1F6B((S_005D1F6B_8 *)&D_00893960, D_00BD27D8 + 112, 12, D_00B4DA90);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0E += 10;
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005211AE ff7 func_005211AE */
s16 func_005211AE(void)
{
    s16 local_8a;
    s16 *local_4i;

    local_4i = (s16 *)D_00B4DAA8;
    for (local_8a = 0; local_8a < 150; local_8a++) {
        if (!*local_4i) {
            *local_4i = 1;
            return local_8a;
        }
        local_4i += 16;
    }
    local_8a = 0;
    func_00430CA2(6, -1, 64);
    return 0;
}
