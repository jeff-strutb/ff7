#include "game.h"

/* @draft 0x0055B2C0 ff7 func_0055B2C0 */
void func_0055B2C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B6455C) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_0089E2C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KONOHA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B6455C, local_18e);
    }
}

/* @draft 0x0055B350 ff7 func_0055B350 */
void func_0055B350(int arg0, int arg1)
{
    D_00B64560 = 0;
    func_0055B36E(arg0, arg1);
}

/* @draft 0x0055B36E ff7 func_0055B36E */
void func_0055B36E(int arg0, int arg1)
{
    int local_4i;

    func_0055B2C0();
    D_00B64558 = arg0;
    local_4i = func_005BEBC0((int)func_0055B3E7) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)(local_4i + 12));
    func_00430CA2(104, arg1, 64);
}

/* @draft 0x0055B3E7 ff7 func_0055B3E7 */
void func_0055B3E7(void)
{
    int unused_58d[11];
    S_0055B3E7_m2C *local_2Cl;
    int unused_28p[2];
    s16 local_20e;
    s16 local_1Cf[2];
    s16 local_18a;
    S_0055B3E7_m14 *local_14o;
    int unused_10g[4];

    local_14o = (S_0055B3E7_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_14o->f02) {
            local_1Cf[0] = (local_14o->f0C - local_14o->f04) / 15;
            local_1Cf[1] = 0;
            local_18a = (local_14o->f10 - local_14o->f08) / 15;
            for (local_20e = 0; local_20e < 60; local_20e++) {
                local_2Cl = (S_0055B3E7_m2C *)(func_005BEBC0((int)func_0055B637) * 32 + (int)&D_00BECDC8[0].f00);
                local_2Cl->f18 = rand() % 0x1000;
                local_2Cl->f14 = rand() % 3;
                local_2Cl->f1A = rand() % 0x1000;
                local_2Cl->f16 = rand() % (0xbb8 - (func_00661FF8(local_20e * 25 + 500) * 0x9c4 >> 12));
                local_2Cl->f04 = local_14o->f04;
                local_2Cl->f06 = -local_20e * 40;
                local_2Cl->f08 = local_14o->f08;
                local_2Cl->f0C = local_1Cf[0];
                local_2Cl->f0E = local_1Cf[1];
                local_2Cl->f10 = local_18a;
            }
        }
        if (local_14o->f02 == 40) {
            for (local_20e = 0; local_20e < 10; local_20e++) {
                if (D_00B64558 & 1 << local_20e) {
                    func_005C00C8(local_20e);
                    func_00438B54(local_20e, 39, 0x1800);
                }
            }
        }
        if (local_14o->f02 < 8) {
            D_00B64560++;
        }
        if (local_14o->f02 > 42) {
            D_00B64560--;
        }
        local_14o->f02++;
        if (local_14o->f02 == 50) {
            local_14o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055B637 ff7 func_0055B637 */
void func_0055B637(void)
{
    int local_7Cl;
    s16 local_78i[2];
    s16 local_74g;
    s16 local_70h[2];
    s16 local_6Ch;
    int local_68f[4];
    int local_58c[2];
    int local_50d[2];
    int unused_48n;
    int local_44a;
    int local_40c;
    int local_3Cc;
    int local_38p;
    int local_34n;
    int local_30o;
    S_0055B637_m2C *local_2Co;
    int unused_28f;
    int local_24m[9];

    local_2Co = (S_0055B637_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44a = 0;
    local_40c = 1;
    local_3Cc = 2;
    local_38p = 3;
    local_34n = 4;
    local_30o = 5;
    local_70h[0] = func_00661FF8(local_2Co->f18) * local_2Co->f16 >> 12;
    local_6Ch = func_00661FBD(local_2Co->f18) * local_2Co->f16 >> 12;
    local_78i[0] = local_2Co->f1A;
    local_78i[1] = local_2Co->f1A * 2;
    local_74g = 0;
    func_00662598((P_009E5084 *)(int)local_78i, (S_005D2B8F_C *)(int)local_68f);
    func_00662E50((S_005D2B8F_C *)(int)local_68f, (P_00A97BB4 *)D_0089E340);
    *(int *)((char *)local_58c + 2) = local_2Co->f04 + local_70h[0];
    *(int *)((char *)local_58c + 6) = local_2Co->f06;
    *(int *)((char *)local_50d + 2) = local_2Co->f08 + local_6Ch;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_68f, (S_00660E0B_8 *)(int)local_24m);
    func_00663133((S_00663133_8 *)(int)local_24m);
    func_006631C7((S_00660E0B_8 *)(int)local_24m);
    D_0089E35A = D_00B64560 * 16;
    if (D_00B64560 == 8) {
        D_0089E350 = func_00688905(*(int *)((char *)&local_44a + local_2Co->f14 * 4), D_00B6455C);
    } else {
        D_0089E350 = func_00688905(*(int *)((char *)&local_38p + local_2Co->f14 * 4), D_00B6455C);
    }
    D_00B64554 = func_005D1B14((S_005D1B14_8 *)&D_0089E350, D_00BD27D8 + 112, 12, D_00B64554);
    if (D_00DB2454) {
    } else {
        if (local_2Co->f02 >= 10 && local_2Co->f02 < 25) {
            local_2Co->f04 += local_2Co->f0C;
            local_2Co->f08 += local_2Co->f10;
        }
        if (local_2Co->f02 >= 25 && local_2Co->f02 < 35) {
            local_2Co->f06 += (-0x640 - local_2Co->f06) / 8;
            local_2Co->f16 -= local_2Co->f16 / 6;
        }
        if (local_2Co->f02 == 35) {
            local_70h[0] = 0;
            local_70h[1] = 0;
            local_6Ch = 400;
            local_78i[0] = rand() % 0x1000;
            local_78i[1] = rand() % 0x1000;
            local_74g = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_78i, (S_00663133_8 *)(int)local_68f);
            *(int *)((char *)local_50d + 2) = 0;
            *(int *)((char *)local_58c + 6) = *(int *)((char *)local_50d + 2);
            *(int *)((char *)local_58c + 2) = *(int *)((char *)local_58c + 6);
            func_00663133((S_00663133_8 *)(int)local_68f);
            func_006631C7((S_00660E0B_8 *)(int)local_68f);
            func_00662A63((P_009E5084 *)(int)local_70h, (S_00662A63_C *)((int)local_2Co + 12), (int *)(int)&local_7Cl);
        }
        if (local_2Co->f02 >= 35) {
            local_2Co->f16 += 200;
            local_2Co->f04 += local_2Co->f0C;
            local_2Co->f08 += local_2Co->f10;
            local_2Co->f06 += local_2Co->f0E;
        }
        local_2Co->f18 += 256;
        local_2Co->f1A += 128;
        local_2Co->f02++;
        if (local_2Co->f02 == 45) {
            local_2Co->f00 = 0xffff;
        }
    }
}
