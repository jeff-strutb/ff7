#include "game.h"

/* @draft 0x00559A30 ff7 func_00559A30 */
void func_00559A30(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B63EEC) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_0089E0C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/ITO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B63EEC, local_18e);
    }
}

/* @draft 0x00559AC0 ff7 func_00559AC0 */
void func_00559AC0(int arg0, int arg1)
{
    func_00559A30();
    D_00B63EE8 = (S_00669EEE_m64 *)D_00D7FB00;
    func_00559AE4(arg0, arg1);
}

/* @draft 0x00559AE4 ff7 func_00559AE4 */
void func_00559AE4(int arg0, int arg1)
{
    s16 local_4i;

    func_005BFCAE(arg0, arg1, 4, (int)func_00559B46);
    func_00430CA2(106, arg1, 64);
    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00B62F48[local_4i].f00 = 0;
    }
}

/* @draft 0x00559B46 ff7 func_00559B46 */
void func_00559B46(int arg0, int arg1)
{
    S_00559B46_m4 *local_4i;

    local_4i = (S_00559B46_m4 *)(func_005BEBC0((int)func_00559E12) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    if (local_4i->f08 > local_4i->f10) {
        D_0089E118 = 0xffff;
    }
    local_4i = (S_00559B46_m4 *)(func_005BEBC0((int)func_00559BF2) * 32 + (int)&D_00BECDC8[0].f00);
}

/* @draft 0x00559BF2 ff7 func_00559BF2 */
void func_00559BF2(void)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_00559BF2_m4 *local_4i;

    local_4i = (S_00559BF2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd = local_4i->f02 < 32 ? 128 : (40 - local_4i->f02) * 16;
    func_00559D0C(local_Cd);
    if (D_00DB2454) {
    } else {
        local_8e = 0;
        for (local_10i = 0; local_8e < 200; local_8e++) {
            if (D_00B62F48[local_8e].f00) {
                local_10i++;
                D_00B62F48[local_8e].f02++;
                if (D_00B62F48[local_8e].f02 == 10) {
                    D_00B62F48[local_8e].f00 = 0;
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 40) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00559D0C ff7 func_00559D0C */
void func_00559D0C(s16 arg0)
{
    int local_18i[2];
    int local_10d;
    s16 local_Cf;
    int local_8f;
    S_00669EEE_m64 *local_4i;

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    for (local_Cf = 0; local_Cf < 200; local_Cf++) {
        if (D_00B62F48[local_Cf].f00) {
            local_4i = D_00B63EE8;
            local_4i->f00 = local_4i->f00 & 0xffffff | 0x3000000;
            local_4i->f07 = 64;
            local_4i->f07 = 66;
            func_00667605((P_00A9D7E0 *)(local_Cf * 20 + (int)D_00B62F4C), (int)&local_8f, (int *)(int)local_18i);
            local_10d = func_0066762B((S_00667052_8 *)(local_Cf * 20 + (int)D_00B62F54), (int)&local_8f, (int *)(int)local_18i);
            if (local_10d > 0) {
                local_4i->f06 = arg0 >> 1;
                local_4i->f05 = local_4i->f06;
                local_4i->f04 = local_4i->f05;
                func_00669EEE(local_4i);
            }
        }
    }
}

/* @draft 0x00559E12 ff7 func_00559E12 */
void func_00559E12(void)
{
    int unused_54d;
    s16 local_50g[2];
    s16 local_4Ch;
    int local_48f[8];
    S_00559E12_m28 *local_28e;
    int unused_24n;
    s16 local_20p;
    s16 local_1Cd;
    S_00559E12_m18 *local_18o;
    int unused_14h[3];
    s16 local_8i[4];

    local_18o = (S_00559E12_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_18o->f02) {
            local_28e = (S_00559E12_m28 *)(func_005BEBC0((int)func_0055A268) * 32 + (int)&D_00BECDC8[0].f00);
            local_28e->f0E = 0;
            local_28e->f0C = 0;
            local_1Cd = func_00662033(local_18o->f0C - local_18o->f04, local_18o->f10 - local_18o->f08);
            local_28e->f0E = local_1Cd;
            local_50g[1] = 0;
            local_50g[0] = local_50g[1];
            local_4Ch = 400;
            func_00662598((P_009E5084 *)((int)local_28e + 12), (S_005D2B8F_C *)(int)local_48f);
            func_006617FF((S_005D2B8F_C *)(int)local_48f, (P_009E5084 *)(int)local_50g, (P_00BADF18 *)(int)local_50g);
            local_18o->f04 += local_50g[0];
            local_28e->f04 = local_18o->f04;
            local_18o->f06 += local_50g[1];
            local_28e->f06 = local_18o->f06;
            local_18o->f08 += local_4Ch;
            local_28e->f08 = local_18o->f08;
            func_005D2D70(local_18o->f1C, D_00BD2828[D_00BEE490].f35, (P_00BADF18 *)(int)local_8i);
            local_1Cd = local_8i[1] - 200;
            for (local_20p = 0; local_20p < 20; local_20p++) {
                local_28e = (S_00559E12_m28 *)(func_005BEBC0((int)func_0055A444) * 32 + (int)&D_00BECDC8[0].f00);
                local_28e->f04 = local_18o->f04;
                local_28e->f06 = local_18o->f06;
                local_28e->f08 = local_18o->f08;
                local_28e->f0C = (local_18o->f0C - local_28e->f04) / 10;
                local_28e->f0E = (local_1Cd / 20 * local_20p - local_28e->f06) / 10;
                local_28e->f10 = (local_18o->f10 - local_28e->f08) / 10;
                if (!(local_20p % 2)) {
                    local_28e->f14 = rand() % 512 - 256;
                    local_28e->f16 = D_0089E118 * 384;
                } else {
                    local_28e->f14 = rand() % 512 + 0x700;
                    local_28e->f16 = D_0089E118 * -384;
                }
                local_28e->f18 = 0;
                local_28e->f1A = (func_00661FF8(local_20p * 102) * 600 >> 12) + (func_00661FF8(local_20p * 800) * 200 >> 12) + 600;
            }
        }
        if (local_18o->f02 == 36) {
            func_00438BA6(local_18o->f1C, 51);
            func_005C00C8(local_18o->f1C);
        }
        if (local_18o->f02 > 16 && local_18o->f02 < 31) {
            local_28e = (S_00559E12_m28 *)(func_005BEBC0((int)func_0055A336) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_18o->f1C, D_00BD2828[D_00BEE490].f2B, (P_00BADF18 *)((int)local_28e + 4));
            local_28e->f04 += rand() % 1000 - 500;
            local_28e->f06 += rand() % 1000 - 500;
            local_28e->f08 += rand() % 1000 - 500;
            local_28e->f16 = rand() % 2;
        }
        local_18o->f02++;
        if (local_18o->f02 == 50) {
            local_18o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055A268 ff7 func_0055A268 */
void func_0055A268(void)
{
    S_0055A268_m4 *local_4i;

    local_4i = (S_0055A268_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E120 = func_00688985(3, D_00B63EEC);
    D_0089E124 = func_00688945(3, D_00B63EEC);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_0089E12C = local_4i->f02 % D_0089E120->f00->f04;
    D_00B63EE8 = (S_00669EEE_m64 *)func_005D1F6B((S_005D1F6B_8 *)&D_0089E120, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B63EE8);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055A336 ff7 func_0055A336 */
void func_0055A336(void)
{
    S_0055A336_m4 *local_4i;

    local_4i = (S_0055A336_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089E13C = local_4i->f02;
    D_0089E130 = func_00688985(D_0089E140[local_4i->f16], D_00B63EEC);
    if (local_4i->f16 != 2) {
        D_0089E134 = func_00688945(D_0089E140[local_4i->f16], D_00B63EEC);
    } else {
        D_0089E134 = func_00428470(3, D_0099F688);
    }
    D_00B63EE8 = (S_00669EEE_m64 *)func_005D1F6B((S_005D1F6B_8 *)&D_0089E130, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B63EE8);
    if (!D_00DB2454 && D_0089E130) {
        local_4i->f02++;
        if (local_4i->f02 == D_0089E130->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055A444 ff7 func_0055A444 */
void func_0055A444(void)
{
    int unused_18a[4];
    S_0055A444_m8 *local_8;
    int local_4i;

    local_8 = (S_0055A444_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = func_0055A59C();
        if (local_4i) {
            func_0055A608(local_8, (S_0055A608_C *)(local_4i + 4));
        }
        if (local_8->f02 < 10) {
            local_8->f04 += local_8->f0C;
            local_8->f06 += local_8->f0E;
            local_8->f08 += local_8->f10;
            local_8->f18 = func_00661FF8(local_8->f02 * 200) * local_8->f1A >> 12;
        } else {
            local_8->f14 += local_8->f16;
            local_8->f06 -= 5;
        }
        if (local_8->f02 > 20) {
            local_8->f18 += local_8->f18 / 64;
        }
        if (local_4i) {
            func_0055A608(local_8, (S_0055A608_C *)(local_4i + 12));
        }
        local_8->f02++;
        if (local_8->f02 == 40) {
            local_8->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055A59C ff7 func_0055A59C */
int func_0055A59C(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00B62F48[local_4i].f00) {
            D_00B62F48[local_4i].f00 = 1;
            D_00B62F48[local_4i].f02 = 0;
            return local_4i * 20 + (int)&D_00B62F48[0].f00;
        }
    }
    return 0;
}

/* @draft 0x0055A608 ff7 func_0055A608 */
void func_0055A608(S_0055A444_m8 *arg0, S_0055A608_C *arg1)
{
    arg1->f00 = arg0->f04 + (func_00661FBD(arg0->f14) * arg0->f18 >> 12);
    arg1->f02 = arg0->f06;
    arg1->f04 = arg0->f08 + (func_00661FF8(arg0->f14) * arg0->f18 >> 12);
}
