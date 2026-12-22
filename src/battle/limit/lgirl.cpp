#include "game.h"

/* @draft 0x004C3EF0 ff7 func_004C3EF0 */
void func_004C3EF0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AF5078) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_00822318;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit/lgirl", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AF5078, local_18e);
    }
}

/* @draft 0x004C3F80 ff7 func_004C3F80 */
int func_004C3F80(int arg0, int arg1)
{
    func_004C3EF0();
    func_004C3F9C(arg0, arg1);
    return 0;
}

/* @draft 0x004C3F9C ff7 func_004C3F9C */
void func_004C3F9C(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_004C3FDD);
    D_00AF5070 = arg0;
    D_00AF5074 = arg1;
}

/* @draft 0x004C3FDD ff7 func_004C3FDD */
void func_004C3FDD(void)
{
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = 0xffff;
    func_005D2D70(D_00AF5074, D_00BD2828[D_00AF5074].f2B, (P_00BADF18 *)D_00AF4FE8);
    D_00AF4FEA += 0xfce0;
    local_4i = (s16 *)(func_005BEBC0((int)func_004C4055) * 32 + (int)&D_00BECDC8[0].f00);
}

/* @draft 0x004C4055 ff7 func_004C4055 */
void func_004C4055(void)
{
    S_004C4055_m14 *local_14i;
    S_004C4055_m10 *local_10e;
    int unused_Cl[2];
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_14i = (S_004C4055_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_14i->f02 == 6) {
            local_10e = (S_004C4055_m10 *)(func_005BEBC0((int)func_004C42E2) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10e + 4) = *(Block8 *)D_00AF4FE8;
            local_10e->f14 = 0xc00;
        }
        if (local_14i->f02 == 14) {
            local_10e = (S_004C4055_m10 *)(func_005BEBC0((int)func_004C4432) * 32 + (int)&D_00BECDC8[0].f00);
            local_10e->f04 = 230;
            local_10e->f06 = 0xfef2;
            local_10e->f08 = 0xfda8;
            local_10e->f0A = 200;
            *(Block8 *)((char *)local_10e + 12) = *(Block8 *)((char *)local_10e + 4);
            local_10e->f12 = 60;
            local_10e->f16 = 409;
            local_10e->f14 = 409;
            local_10e->f18 = 0x800;
            local_10e->f1A = 500;
            local_10e->f1C = 0;
            D_00AF4F80 = 0;
            D_00AF4F7C = D_00AF4F80;
            D_00AF4F78 = D_00AF4F7C;
            D_00AF4F88 = -1;
            D_00AF4F84 = 6;
            func_005BFF63(32, func_005C0035((P_009E5084 *)D_00AF4FE8), 269);
        }
        if (local_14i->f02 == 30) {
            for (local_4i = 0; local_4i < 10; local_4i++) {
                if (D_00AF5070 & 1 << local_4i) {
                    local_10e = (S_004C4055_m10 *)(func_005BEBC0((int)func_004C49DB) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_4i, D_00BD2828[local_4i].f2B, (P_00BADF18 *)((int)local_10e + 4));
                    local_10e->f14 = 0;
                    local_10e->f16 = 0x4b00;
                    local_10e->f1A = 350;
                    local_10e->f18 = 350;
                }
            }
            func_005BFF63(32, func_005C00A2(D_00AF5070), 284);
        }
        if (local_14i->f02 == 55) {
            for (local_4i = 0; local_4i < 10; local_4i++) {
                if (D_00AF5070 & 1 << local_4i) {
                    func_005C00C8(local_4i);
                }
            }
        }
        if (local_14i->f02 >= 60) {
            local_14i->f00 = 0xffff;
        }
        local_14i->f02++;
    }
}

/* @draft 0x004C42E2 ff7 func_004C42E2 */
void func_004C42E2(void)
{
    S_004C42E2_m18 *local_18i;
    int local_14e;
    int unused_10k[3];
    u8 local_4i;

    local_18i = (S_004C42E2_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_18i->f02 < 8) {
        D_0082234B = 46;
        local_14e = 1;
        local_4i = local_18i->f02 * 16;
    } else if (local_18i->f02 >= 42) {
        D_0082234B = 46;
        local_14e = 1;
        local_4i = 128 - (local_18i->f02 - 42) * 16;
    } else {
        D_0082234B = 44;
        local_14e = 0;
        local_4i = 128;
    }
    D_0082234A = local_4i;
    D_00822349 = D_0082234A;
    D_00822348 = D_00822349;
    func_005D2AB4((P_009E5084 *)((int)local_18i + 4), local_18i->f14, -(local_18i->f14 >> 3));
    D_00822340 = func_00688985(0, D_00AF5078);
    D_00822344 = func_00688945(0, D_00AF5078);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00822340, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_18i->f02 >= 50) {
        local_18i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_18i->f02++;
    }
}

/* @draft 0x004C4432 ff7 func_004C4432 */
void func_004C4432(void)
{
    int local_80i[8];
    S_004C4432_m60 *local_60j;
    S_004C4432_m5C *local_5Cj;
    int *local_58h;
    int local_54h;
    int local_50e;
    int local_4Ci;
    int local_48c;
    int local_44d;
    int local_40e;
    s16 local_3Ce[2];
    s16 local_38b;
    int local_34p[4];
    int local_24a[2];
    int local_1Cd[2];
    u8 local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_60j = (S_004C4432_m60 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_58h = (int *)(local_60j->f1C * 56 + (int)&D_00AF4F78);
    local_48c = local_60j->f1C * 64 + (int)D_00AF4FF0;
    if (!D_00DB2454) {
        *(Block8 *)((char *)local_48c + *local_58h * 8) = *(Block8 *)((char *)local_60j + 4);
        func_004C490E(local_58h, (S_004C4432_m5C *)(local_48c + *local_58h * 8));
    }
    if (local_60j->f02 < 6) {
        D_0082235B = 46;
        local_50e = 1;
        local_14n = local_60j->f02 * 21;
    } else if (local_60j->f02 >= 14) {
        D_0082235B = 46;
        local_50e = 1;
        local_14n = 128 - (local_60j->f02 - 14) * 21;
    } else {
        D_0082235B = 44;
        local_50e = 0;
        local_14n = 128;
    }
    D_0082235A = local_14n;
    D_00822359 = D_0082235A;
    D_00822358 = D_00822359;
    local_3Ce[0] = 0;
    local_3Ce[1] = 0;
    local_38b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_3Ce, (S_00663133_8 *)(int)local_80i);
    func_005D2A15((P_009E5084 *)D_00AF4FE8, 0, (S_005D2B8F_C *)(int)local_80i);
    *(Block30 *)local_34p = *(Block30 *)local_80i;
    local_8i = local_60j->f14;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_34p, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_24a + 2) = local_60j->f04;
    *(int *)((char *)local_24a + 6) = local_60j->f06;
    *(int *)((char *)local_1Cd + 2) = local_60j->f08 - (local_60j->f14 >> 3);
    func_00661945((S_005D2B8F_C *)(int)local_80i, (char *)(int)local_34p, (S_00660E0B_8 *)(int)local_34p);
    func_00663133((S_00663133_8 *)(int)local_34p);
    func_006631C7((S_00660E0B_8 *)(int)local_34p);
    D_00822350 = func_00688985(1, D_00AF5078);
    D_00822354 = func_00688945(1, D_00AF5078);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00822350, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_58h[2] > 1) {
        local_40e = local_58h[5];
        local_50e = local_58h[2] - 1;
        local_54h = local_60j->f14;
        for (local_4Ci = 1; local_4Ci <= local_50e; local_4Ci++, local_40e--) {
            if (local_40e < 0) {
                local_40e = local_58h[3] - 1;
            }
            local_44d = local_40e - 1;
            if (local_44d < 0) {
                local_44d = local_58h[3] - 1;
            }
            local_5Cj = (S_004C4432_m5C *)local_58h[local_40e + 6];
            *(Block30 *)local_34p = *(Block30 *)local_80i;
            local_54h = local_54h / 3 * 2;
            local_8i = local_54h;
            local_Ck = local_8i;
            local_10o = local_Ck;
            func_00662E50((S_005D2B8F_C *)(int)local_34p, (P_00A97BB4 *)(int)&local_10o);
            *(int *)((char *)local_24a + 2) = local_5Cj->f00;
            *(int *)((char *)local_24a + 6) = local_5Cj->f02;
            *(int *)((char *)local_1Cd + 2) = local_5Cj->f04;
            func_00661945((S_005D2B8F_C *)(int)local_80i, (char *)(int)local_34p, (S_00660E0B_8 *)(int)local_34p);
            func_00663133((S_00663133_8 *)(int)local_34p);
            func_006631C7((S_00660E0B_8 *)(int)local_34p);
            local_14n = local_14n / 3 * 2;
            D_0082235A = local_14n;
            D_00822359 = D_0082235A;
            D_00822358 = D_00822359;
            D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00822350, D_00BD27D8 + 112, 12, D_00C10118);
        }
    }
    if (local_60j->f02 >= 20) {
        local_60j->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_60j->f0C += -(local_60j->f12 * func_00661FF8(0x514) >> 12);
        local_60j->f0E += local_60j->f12 * func_00661FBD(0x514) >> 12;
        local_60j->f12 += local_60j->f12 >> 4;
        local_60j->f04 = local_60j->f0C;
        local_60j->f06 = local_60j->f0E + (local_60j->f0A * func_00661FF8(local_60j->f18) >> 12);
        local_60j->f0A += local_60j->f0A >> 4;
        local_60j->f14 += local_60j->f16;
        local_60j->f18 += local_60j->f1A;
        local_60j->f1A -= local_60j->f1A >> 4;
        local_60j->f02++;
    }
}

/* @draft 0x004C490E ff7 func_004C490E */
void func_004C490E(int *arg0, S_004C4432_m5C *arg1)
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

/* @draft 0x004C49DB ff7 func_004C49DB */
void func_004C49DB(void)
{
    S_004C49DB_m8 *local_8a;
    u8 local_4i;

    local_8a = (S_004C49DB_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_8a->f02 >= 6) {
        local_4i = 128 - (local_8a->f02 - 6) * 21;
    } else {
        local_4i = 128;
    }
    D_0082236A = local_4i;
    D_00822369 = D_0082236A;
    D_00822368 = D_00822369;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f14, -(local_8a->f14 >> 3));
    D_00822360 = func_00688985(1, D_00AF5078);
    D_00822364 = func_00688945(1, D_00AF5078);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00822360, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_8a->f02 >= 12) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_8a->f14 = local_8a->f16 * func_00661FF8(local_8a->f18) >> 12;
        local_8a->f18 += local_8a->f1A;
        local_8a->f1A -= local_8a->f1A / 6;
        local_8a->f02++;
    }
}
