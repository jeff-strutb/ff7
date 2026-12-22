#include "game.h"

/* @draft 0x004AF150 ff7 func_004AF150 */
void func_004AF150(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE0EDC) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_007FCDE8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT3/D_DIVE", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE0EDC, local_18e);
    }
}

/* @draft 0x004AF1E0 ff7 func_004AF1E0 */
int func_004AF1E0(int arg0, int arg1)
{
    P_00824EA0 *local_4i;

    func_004AF150();
    D_00AE0ED4 = 0;
    D_00AE0ED8 = 0;
    D_00AE0ED0 = 0;
    local_4i = func_00688905(0, D_00AE0EDC);
    if (local_4i) {
        D_00AE0EC8 = 0;
        func_006735AA((int)func_004AF251, local_4i->f04);
    }
    func_004AF30A(arg0, arg1);
    return 0;
}

/* @draft 0x004AF251 ff7 func_004AF251 */
void func_004AF251(int arg0, int arg1, S_004AF251_10 *arg2)
{
    float local_Cb;
    S_004AF251_m8 *local_8;
    S_004AF251_m4 *local_4i;

    local_Cb = (float)D_00AE0EC8 / 5.0f;
    local_4i = (S_004AF251_m4 *)((int)D_007FC648 + arg0 * 8);
    local_8 = (S_004AF251_m8 *)((int)D_007FCA18 + arg0 * 8);
    arg2->f00 = (float)local_4i->f00 + (float)(local_8->f00 - local_4i->f00) * local_Cb;
    arg2->f04 = (float)local_4i->f02 + (float)(local_8->f02 - local_4i->f02) * local_Cb;
    arg2->f08 = (float)local_4i->f04 + (float)(local_8->f04 - local_4i->f04) * local_Cb;
}

/* @draft 0x004AF30A ff7 func_004AF30A */
void func_004AF30A(int arg0, int arg1)
{
    S_004AF30A_m4 *local_4i;

    local_4i = (S_004AF30A_m4 *)(func_005BEBC0((int)func_004AF394) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1E = arg1;
    local_4i->f14 = D_00BD2828[arg1].f160;
    local_4i->f04 = D_00BD2828[arg1].f166;
    local_4i->f06 = D_00BD2828[arg1].f168;
    local_4i->f08 = D_00BD2828[arg1].f16A;
}

/* @draft 0x004AF394 ff7 func_004AF394 */
void func_004AF394(void)
{
    s16 local_20k;
    s16 local_1Cl[2];
    s16 local_18g;
    S_004AF394_m14 *local_14e;
    int unused_10m;
    s16 local_Ch;
    S_004AF394_m8 *local_8g;
    s16 local_4i;

    local_8g = (S_004AF394_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8g->f02) {
            func_0073BEB3(48, 0);
            func_0073BEB3(346, 0);
            func_0073BEB3(250, 0);
        }
        if (local_8g->f02 == 54) {
            func_00430CA2(48, local_8g->f1E, 0);
        }
        if (D_00AE0ED4 < 6 && local_8g->f02 == D_007FCE30[D_00AE0ED4]) {
            local_14e = (S_004AF394_m14 *)(func_005BEBC0((int)func_004AF664) * 32 + (int)&D_00BECDC8[0].f00);
            local_14e->f1E = local_8g->f1E;
            local_20k = D_00BF7518[D_00AE0ED4];
            local_14e->f1C = local_20k;
            local_14e->f1A = D_00AE0ED4;
            local_1Cl[0] = D_00BD2828[local_20k].f166;
            local_1Cl[1] = D_00BD2828[local_20k].f168;
            local_18g = D_00BD2828[local_20k].f16A;
            local_4i = func_00662033(local_1Cl[0] - local_8g->f04, local_18g - local_8g->f08) + 0x800;
            local_14e->f14 = local_4i;
            local_Ch = D_00BD2828[local_20k].f12 + 0xdac;
            local_1Cl[0] += func_00661FF8(local_4i) * local_Ch >> 12;
            local_14e->f04 = local_1Cl[0];
            local_14e->f06 = 0;
            local_18g += func_00661FBD(local_4i) * local_Ch >> 12;
            local_14e->f08 = local_18g;
            D_00AE0ED4++;
        }
        local_8g->f02++;
        if (local_8g->f02 == 240) {
            D_00BD2828[local_8g->f1E].f166 = local_8g->f04;
            D_00BD2828[local_8g->f1E].f168 = local_8g->f06;
            D_00BD2828[local_8g->f1E].f16A = local_8g->f08;
            D_00BD2828[local_8g->f1E].f160 = local_8g->f14;
            local_8g->f00 = 0xffff;
            func_0073BF7B(48, 15);
            func_0073BF7B(346, 15);
            func_0073BF7B(250, 15);
        }
    }
}

/* @draft 0x004AF664 ff7 func_004AF664 */
void func_004AF664(void)
{
    S_004AF664_mC *local_Cb;
    S_004FAA1C_m14 *local_8;
    S_004AF664_m4 *local_4i;

    local_4i = (S_004AF664_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 10) {
            local_8 = func_005BFA10(10);
            local_8->f00 = local_4i->f1C;
            local_8->f10 = local_4i->f1A;
            local_4i->f0E = 0xff2e;
            func_00438B54(local_4i->f1C, 35, 0x1000);
            func_00430CA2(346, local_4i->f1E, 0);
        }
        if (local_4i->f02 == 15) {
            local_Cb = (S_004AF664_mC *)(func_005BEBC0((int)func_004AF937) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = D_00BD2828[local_4i->f1C].f166;
            local_Cb->f06 = D_00BD2828[local_4i->f1C].f168;
            local_Cb->f08 = D_00BD2828[local_4i->f1C].f16A;
            local_Cb->f0C = 0x7d0;
            local_Cb->f0E = 0x7d0;
            local_Cb->f10 = 0x7d0;
            local_Cb = (S_004AF664_mC *)(func_005BEBC0((int)func_004AF858) * 32 + (int)&D_00BECDC8[0].f00);
            func_00430CA2(250, local_4i->f1E, 0);
        }
        local_4i->f02++;
        if (local_4i->f02 == 28) {
            local_4i->f00 = 0xffff;
        }
        D_00BD2828[local_4i->f1E].f166 = local_4i->f04;
        D_00BD2828[local_4i->f1E].f168 = local_4i->f06;
        D_00BD2828[local_4i->f1E].f16A = local_4i->f08;
        D_00BD2828[local_4i->f1E].f160 = local_4i->f14;
    }
}

/* @draft 0x004AF858 ff7 func_004AF858 */
void func_004AF858(void)
{
    S_004AF858_m4 *local_4i;

    local_4i = (S_004AF858_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00AE0ED8, 0, D_00AE0ED0);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 5) {
            D_00AE0ED8 += 24;
            D_00AE0ED0 += 24;
        }
        if (local_4i->f02 >= 5 && local_4i->f02 < 10) {
            D_00AE0ED8 -= 24;
        }
        if (local_4i->f02 >= 10) {
            D_00AE0ED0 -= 24;
        }
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004AF937 ff7 func_004AF937 */
void func_004AF937(void)
{
    int unused_84o[2];
    int local_7Cj[4];
    int local_6Ck[2];
    int local_64e[2];
    S_004AF937_m5C *local_5Cf;
    int unused_58n;
    s16 local_54a;
    S_004AF937_m50 *local_50b;
    int local_4Cc[13];
    int local_18n;
    int local_14o;
    int local_10l;
    int unused_Cp[3];

    local_50b = (S_004AF937_m50 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FCE20 = func_00688905(0, D_00AE0EDC);
    func_00662598((P_009E5084 *)D_00AE0EE0, (S_005D2B8F_C *)(int)local_7Cj);
    local_18n = local_50b->f0C;
    local_14o = local_50b->f0E;
    local_10l = local_50b->f10;
    func_00662E50((S_005D2B8F_C *)(int)local_7Cj, (P_00A97BB4 *)(int)&local_18n);
    *(int *)((char *)local_6Ck + 2) = local_50b->f04;
    *(int *)((char *)local_6Ck + 6) = 0;
    *(int *)((char *)local_64e + 2) = local_50b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_7Cj, (S_00660E0B_8 *)(int)local_4Cc);
    func_00663133((S_00663133_8 *)(int)local_4Cc);
    func_006631C7((S_00660E0B_8 *)(int)local_4Cc);
    func_00662E1F(0, 0, 0);
    D_00AE0ECC = func_005D1B14((S_005D1B14_8 *)&D_007FCE20, D_00BD27D8 + 112, 12, D_00AE0ECC);
    if (D_00DB2454) {
    } else {
        if (local_50b->f02 < 10) {
            if (local_50b->f02 < 5) {
                D_00AE0EC8 = local_50b->f02 + 1;
                if (D_007FCE20) {
                    func_006735AA((int)func_004AF251, D_007FCE20->f04);
                }
            } else {
                local_50b->f0E += 400;
            }
        }
        if (local_50b->f02 >= 10) {
            local_50b->f0C -= 400;
            local_50b->f10 -= 400;
            local_50b->f0E += 200;
        } else {
            local_5Cf = (S_004AF937_m5C *)(func_005BEBC0((int)func_004AFB9F) * 32 + (int)&D_00BECDC8[0].f00);
            local_54a = rand() % 0x1000;
            local_5Cf->f04 = local_50b->f04 + (func_00661FF8(local_54a) * 0x5dc >> 12);
            local_5Cf->f08 = local_50b->f08 + (func_00661FBD(local_54a) * 0x5dc >> 12);
            local_5Cf->f06 = -rand() % 1000;
            local_5Cf->f0E = 0xfe70;
        }
        local_50b->f02++;
        if (local_50b->f02 == 15) {
            local_50b->f00 = 0xffff;
        }
    }
}

/* @draft 0x004AFB9F ff7 func_004AFB9F */
void func_004AFB9F(void)
{
    S_004AFB9F_m4 *local_4i;

    local_4i = (S_004AFB9F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FCE10 = func_00688985(1, D_00AE0EDC);
    D_007FCE14 = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x4000, 0);
    D_007FCE1C = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FCE10, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f06 += local_4i->f0E;
        if (D_007FCE10) {
            local_4i->f02++;
            if (local_4i->f02 == D_007FCE10->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}
