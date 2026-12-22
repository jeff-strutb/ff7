#include "game.h"

/* @draft 0x004B2EB0 ff7 func_004B2EB0 */
void func_004B2EB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE1B00) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_007FF958;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT3/SINRA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE1B00, local_18e);
    }
}

/* @draft 0x004B2F40 ff7 func_004B2F40 */
void func_004B2F40(int arg0, int arg1, S_004B2F40_10 *arg2)
{
    float local_Cb;
    S_004B2F40_m8 *local_8;
    S_004B2F40_m4 *local_4i;

    local_Cb = (float)D_00AE1AE8 / 4.0f;
    local_4i = (S_004B2F40_m4 *)((int)D_007FF1B8 + arg0 * 8);
    local_8 = (S_004B2F40_m8 *)((int)D_007FF588 + arg0 * 8);
    arg2->f00 = (float)local_4i->f00 + (float)(local_8->f00 - local_4i->f00) * local_Cb;
    arg2->f04 = (float)local_4i->f02 + (float)(local_8->f02 - local_4i->f02) * local_Cb;
    arg2->f08 = (float)local_4i->f04 + (float)(local_8->f04 - local_4i->f04) * local_Cb;
}

/* @draft 0x004B2FF9 ff7 func_004B2FF9 */
int func_004B2FF9(int arg0, int arg1)
{
    P_00824EA0 *local_4i;

    func_004B2EB0();
    local_4i = func_00688905(1, D_00AE1B00);
    if (local_4i) {
        D_00AE1AE8 = 0;
        func_006735AA((int)func_004B2F40, local_4i->f04);
    }
    func_004B304F(arg0, arg1);
    return 0;
}

/* @draft 0x004B304F ff7 func_004B304F */
void func_004B304F(int arg0, int arg1)
{
    S_004B304F_m4 *local_4i;

    D_00AE1AFC = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00AE1AF0);
    local_4i = (S_004B304F_m4 *)(func_005BEBC0((int)func_004B30A0) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1E = arg1;
    D_00BEC99C = 1;
}

/* @draft 0x004B30A0 ff7 func_004B30A0 */
void func_004B30A0(void)
{
    int unused_58c[11];
    S_004B30A0_m2C *local_2Ci;
    int unused_28o;
    s16 local_24c;
    int unused_20k[3];
    S_004B30A0_m14 *local_14o;
    int unused_10g[4];

    local_14o = (S_004B30A0_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_14o->f02 == 40) {
            func_005D2D70(local_14o->f1E, D_00BD2828[local_14o->f1E].f2B, (P_00BADF18 *)((int)local_14o + 4));
            local_14o->f06 -= 200;
            local_14o->f14 = func_00662033(D_00AE1AF0 - local_14o->f04, D_00AE1AF4 - local_14o->f08);
            local_2Ci = (S_004B30A0_m2C *)(func_005BEBC0((int)func_004B34C2) * 32 + (int)&D_00BECDC8[0].f00);
            local_2Ci->f14 = local_14o->f14;
            local_2Ci->f0C = func_00661FF8(local_14o->f14) * 120 >> 12;
            local_2Ci->f10 = func_00661FBD(local_14o->f14) * 120 >> 12;
            local_2Ci->f04 = local_14o->f04;
            local_2Ci->f06 = local_14o->f06;
            local_2Ci->f08 = local_14o->f08;
            local_2Ci->f04 += local_2Ci->f0C * 3;
            local_2Ci->f08 += local_2Ci->f10 * 3;
            D_00BF757A = 24;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            func_005BFBD5(0x1000, 40);
            func_00430CA2(310, local_14o->f1E, 0);
        }
        if (local_14o->f02 >= 40 && (local_14o->f02 < 70 && !(local_14o->f02 % 10))) {
            local_2Ci = (S_004B30A0_m2C *)(func_005BEBC0((int)func_004B3380) * 32 + (int)&D_00BECDC8[0].f00);
            local_2Ci->f04 = local_14o->f04;
            local_2Ci->f06 = 0;
            local_2Ci->f08 = local_14o->f08;
        }
        if (local_14o->f02 == 85) {
            func_005BEBC0((int)func_004B36ED);
            func_00430CA2(374, local_14o->f1E, 0);
        }
        if (local_14o->f02 == 155) {
            for (local_24c = 0; local_24c < 10; local_24c++) {
                if (D_00AE1AFC & 1 << local_24c) {
                    func_005C00C8(local_24c);
                }
            }
        }
        local_14o->f02++;
        if (local_14o->f02 == 185) {
            func_005BFBD5(0, 10);
            D_00BEC99C = 0;
            local_14o->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B3380 ff7 func_004B3380 */
void func_004B3380(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004B3380_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004B3380_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FF988 = func_00688905(0, D_00AE1B00);
    func_0066239E((P_00B3F1F0 *)D_007FF980, (S_00663133_8 *)(int)local_54j);
    local_8h = 0x6000 - local_34e->f02 * 0x4b0;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_007FF992 = 0x1000 - local_34e->f02 * 200;
    D_00AE1AF8 = func_005D1B14((S_005D1B14_8 *)&D_007FF988, D_00BD27D8 + 112, 12, D_00AE1AF8);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the model of the effect, turned and stretched by frame number.
 * HOW: The model is turned by 64 for each frame and stretched by D_00AE1B08: it grows for 40
 *      frames, one side widens from frame 45, and two sides close from frame 70. Frame 80 sets
 *      the flag 8 of the model, and the slot is freed at 90. Each empty if (0) is a test the
 *      compiler left out: no code of it is left, only a gap in the order the registers are
 *      used.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x004B34C2 ff7 func_004B34C2 */
void func_004B34C2(void)
{
    int unused_74o[2];
    int local_6Ck[4];
    int local_5Ci[2];
    int local_54d[2];
    int unused_4Co[2];
    s16 local_44p;
    S_004B34C2_m40 *local_40o;
    int local_3Cp[15];

    local_40o = (S_004B34C2_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FF9A0 = func_00688905(1, D_00AE1B00);
    D_007FF99A = local_40o->f02 * 64;
    func_0066239E((P_00B3F1F0 *)D_007FF998, (S_00663133_8 *)(int)local_6Ck);
    func_0066217C(local_40o->f14, (S_005D2B8F_C *)(int)local_6Ck);
    func_00662E50((S_005D2B8F_C *)(int)local_6Ck, (P_00A97BB4 *)&D_00AE1B08);
    *(int *)((char *)local_5Ci + 2) = local_40o->f04;
    *(int *)((char *)local_5Ci + 6) = local_40o->f06;
    *(int *)((char *)local_54d + 2) = local_40o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_6Ck, (S_00660E0B_8 *)(int)local_3Cp);
    func_00663133((S_00663133_8 *)(int)local_3Cp);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cp);
    func_00662E1F(0, 0, 0);
    D_007FF9AA = D_00AE1B04;
    D_00AE1AF8 = func_005D1B14((S_005D1B14_8 *)&D_007FF9A0, D_00BD27D8 + 112, 12, D_00AE1AF8);
    if (D_00DB2454) {
        return;
    }
    if (local_40o->f02 < 40) {
        D_00AE1B10 = func_00661FF8(local_40o->f02 * 25) * 0xe10 >> 12;
        D_00AE1B0C = D_00AE1B10;
        D_00AE1B08 = D_00AE1B0C;
    }
    if (local_40o->f02 >= 45 && local_40o->f02 < 70) {
        local_44p = local_40o->f02 - 45;
        if (local_44p < 4) {
            D_00AE1AE8 = local_44p + 1;
            if (D_007FF9A0) {
                func_006735AA((int)func_004B2F40, D_007FF9A0->f04);
            }
        } else {
            D_00AE1B0C += 800;
        }
    }
    if (local_40o->f02 >= 70) {
        D_00AE1B10 -= 180;
        D_00AE1B08 = D_00AE1B10;
    }
    if (local_40o->f02 == 80) {
        D_007FF9A4 |= 8;
    }
    if (0) {
        /* left out by the compiler */
    }
    if (0) {
        /* left out by the compiler */
    }
    local_40o->f02++;
    if (local_40o->f02 == 90) {
        local_40o->f00 = 0xffff;
    }
}

/* @draft 0x004B36ED ff7 func_004B36ED */
void func_004B36ED(void)
{
    s16 local_8a;
    S_004B36ED_m4 *local_4i;

    local_4i = (S_004B36ED_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = D_007FF9B0 + D_007FF9B4;
    if (local_8a > 240) {
        local_8a = 240;
    }
    D_00BEC990 = func_005BD3A6(local_8a, D_007FF9B4, D_007FF9B4);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 30) {
            D_007FF9B4 -= 8;
        }
        if (local_4i->f02 >= 30 && local_4i->f02 < 40) {
            D_007FF9B4 += 24;
        }
        if (local_4i->f02 >= 55) {
            D_007FF9B4 -= 8;
        }
        if (D_007FF9B0 > 0) {
            D_007FF9B0 -= 6;
        }
        local_4i->f02++;
        if (local_4i->f02 == 86) {
            local_4i->f00 = 0xffff;
        }
    }
}
