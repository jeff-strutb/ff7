#include "game.h"

/* @draft 0x00494350 ff7 func_00494350 */
void func_00494350(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AA0FE8) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_007EFC58;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT2/GAISEI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AA0FE8, local_18e);
    }
}

/* @draft 0x004943E0 ff7 func_004943E0 */
int func_004943E0(int arg0, int arg1)
{
    *(Block2364 *)&D_007F1100 = *(Block2364 *)D_007EFCC0;
    D_00AA0BE8 = 128;
    func_00494350();
    func_0049441A(arg0, arg1);
    return 0;
}

/* @draft 0x0049441A ff7 func_0049441A */
void func_0049441A(int arg0, int arg1)
{
    S_0049441A_m4 *local_4i;

    D_00AA0F7C = arg0;
    local_4i = (S_0049441A_m4 *)(func_005BEBC0((int)func_004946E3) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1E = arg1;
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00AA0F70);
    D_00AA0F70 = 0;
    D_00AA0BDA = D_00AA0F70;
    D_00AA0BDE = D_00AA0F72;
    D_00AA0BE2 = D_00AA0F74;
    func_004944C1();
    func_00494675();
}

/* @draft 0x004944C1 ff7 func_004944C1 */
void func_004944C1(void)
{
    int unused_50e;
    int local_4Cm;
    int local_48g;
    int local_44h;
    int unused_40b;
    u32 local_3Ci;
    int local_38f;
    int local_34;
    int local_30e;
    int unused_2Cb;
    s16 local_28b;
    s16 local_24c;
    S_004944C1_m20 *local_20p;
    int local_1Cd;
    int unused_18k;
    int local_14n;
    int unused_10i;
    s16 local_Ck;
    int local_8i;
    s16 local_4i;

    local_Ck = D_007F1100 / 8;
    local_8i = (int)D_007F1104;
    for (local_24c = 0; local_24c < 10; local_24c++) {
        D_00AA0F98[local_24c].f00 = D_00BD2828[local_24c].f166;
        D_00AA0F98[local_24c].f02 = D_00BD2828[local_24c].f168;
        D_00AA0F98[local_24c].f04 = D_00BD2828[local_24c].f16A;
        local_4Cm = D_00BD2828[local_24c].f166;
        local_48g = D_00BD2828[local_24c].f168;
        local_44h = D_00BD2828[local_24c].f16A;
        local_4Cm -= D_00AA0F70;
        local_48g = 0;
        local_44h -= D_00AA0F74;
        local_3Ci = -1;
        local_4i = 0;
        for (local_28b = 0; local_28b < local_Ck; local_28b++) {
            local_20p = (S_004944C1_m20 *)(local_8i + local_28b * 4 * 2);
            local_38f = local_20p->f00;
            local_34 = local_20p->f02;
            local_30e = local_20p->f04;
            local_38f -= local_4Cm;
            local_30e -= local_44h;
            local_1Cd = local_38f * local_38f;
            local_14n = local_30e * local_30e;
            if (local_3Ci > local_1Cd + local_14n) {
                local_3Ci = local_1Cd + local_14n;
                local_4i = local_28b;
            }
        }
        D_00AA0F80[local_24c] = local_4i;
    }
}

/* @draft 0x00494675 ff7 func_00494675 */
void func_00494675(void)
{
    s16 local_Cd;
    int unused_8l[2];

    for (local_Cd = 0; local_Cd < 112; local_Cd++) {
        D_00AA0BF0[local_Cd].f04 = 0;
        D_00AA0BF0[local_Cd].f02 = 0;
        D_00AA0BF0[local_Cd].f00 = 0;
        func_005D2F8C(-200, 100, (P_00BADF18 *)((int)&D_00AA0848[0].f00 + local_Cd * 8));
    }
}

/* @draft 0x004946E3 ff7 func_004946E3 */
void func_004946E3(void)
{
    int local_60j;
    int local_5Cj;
    int local_58h;
    int local_54e;
    int local_50c;
    int local_4Cg;
    int local_48a;
    int local_44b;
    int unused_40j[9];
    S_004946E3_m1C *local_1Ca;
    int unused_18i[3];
    S_004946E3_mC *local_Ck;
    int unused_8l[2];

    local_Ck = (S_004946E3_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (0) {
        local_54e = D_00AA1008 % 512;
        D_00AA1008++;
        local_58h = 100;
        local_44b = 256;
        local_60j = 256;
        local_4Cg = 0;
        local_50c = 0;
        local_5Cj = 0;
        local_48a = -1;
        if (func_00429924(D_007F1A3C)) {
            func_00669D29(local_54e, local_58h, local_44b, local_60j, local_4Cg, local_50c, local_5Cj, 0x3f800000, local_48a, 0, func_00429924(D_007F1A3C));
        }
    }
    if (local_Ck->f02 == 32) {
        local_1Ca = (S_004946E3_m1C *)(func_005BEBC0((int)func_00494CD2) * 32 + (int)&D_00BECDC8[0].f00);
        local_1Ca->f04 = local_Ck->f04;
        local_1Ca->f06 = local_Ck->f06;
        local_1Ca->f08 = local_Ck->f08;
        local_1Ca->f0C = (D_00AA0F70 - local_Ck->f04) / 10;
        local_1Ca->f0E = (D_00AA0F72 - local_Ck->f06) / 10;
        local_1Ca->f10 = (D_00AA0F74 - local_Ck->f08) / 10;
        func_00430CA2(373, local_Ck->f1E, 64);
        func_005BEBC0((int)func_00496A31);
    }
    if (local_Ck->f02 == 42) {
        local_1Ca = (S_004946E3_m1C *)(func_005BEBC0((int)func_00495218) * 32 + (int)&D_00BECDC8[0].f00);
        local_1Ca->f04 = D_00AA0F70;
        local_1Ca->f06 = D_00AA0F72;
        local_1Ca->f08 = D_00AA0F74;
        local_1Ca = (S_004946E3_m1C *)(func_005BEBC0((int)func_00495349) * 32 + (int)&D_00BECDC8[0].f00);
        local_1Ca->f04 = D_00AA0F70;
        local_1Ca->f06 = D_00AA0F72;
        local_1Ca->f08 = D_00AA0F74;
        func_005BEBC0((int)func_0049696A);
        func_00430CA2(250, -1, 64);
    }
    if (local_Ck->f02 == 56) {
        if (D_0099E20C != 2) {
            D_007F1AD8 = D_0099C3FC;
            D_007F1ADA = D_0099C400;
            D_007F1ADE = 128;
            D_007F1ADC = D_007F1ADE;
        } else {
            D_007F1AD8 = D_0099C3FC;
            D_007F1ADA = D_0099C400;
            D_007F1ADE = 256;
            D_007F1ADC = D_007F1ADE;
        }
        func_00494AA5((S_00494AA5_8 *)D_007F1AE0, (S_00494AA5_C *)&D_007F1AD8);
    }
    if (local_Ck->f02 == 57) {
        local_1Ca = (S_004946E3_m1C *)(func_005BEBC0((int)func_00495480) * 32 + (int)&D_00BECDC8[0].f00);
        local_1Ca->f04 = D_00AA0F70;
        local_1Ca->f06 = D_00AA0F72;
        local_1Ca->f08 = D_00AA0F74;
        func_00430CA2(428, -1, 64);
    }
    local_Ck->f02++;
    if (local_Ck->f02 == 112) {
        local_Ck->f00 = 0xffff;
        if (D_007F1A3C >= 0) {
            func_00429868(D_007F1A3C);
            D_007F1A3C = -1;
        }
        if (D_007F1A40 >= 0) {
            func_00429868(D_007F1A40);
            D_007F1A40 = -1;
        }
    }
}

/* @draft 0x00494AA5 ff7 func_00494AA5 */
void func_00494AA5(S_00494AA5_8 *arg0, S_00494AA5_C *arg1)
{
    S_00428FFC_mC *local_34h;
    S_004A9F41_m10 *local_30g;
    int local_2Ch[4];
    int local_1Cc[2];
    int local_14o[2];
    int unused_Cp[3];

    func_0066239E((P_00B3F1F0 *)D_007F1A48, (S_00663133_8 *)(int)local_2Ch);
    func_00662E50((S_005D2B8F_C *)(int)local_2Ch, (P_00A97BB4 *)D_007F1A50);
    *(int *)((char *)local_1Cc + 2) = D_00AA0BDA;
    *(int *)((char *)local_1Cc + 6) = D_00AA0BE2;
    *(int *)((char *)local_14o + 2) = arg0->f02;
    func_00663133((S_00663133_8 *)(int)local_2Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_2Ch);
    if (D_0099F688 && *(int *)D_0099F688) {
        local_34h = (S_00428FFC_mC *)*(int *)D_0099F688;
        local_30g = func_0042989E();
        if (local_30g) {
            local_30g->f00 = 1;
            local_30g->f04 = func_005E37AE(1, local_34h);
            func_006612A9((S_00663133_8 *)(int)local_2Ch, (S_006612A9_C *)((int)local_30g + 136));
            local_30g->fC8 = 1;
            local_30g->fCC = 4;
            local_30g->fD0 = 4;
            local_30g->fDC = arg1->f00;
            local_30g->fE0 = arg1->f02;
            local_30g->fE4 = arg1->f04;
            local_30g->fE8 = arg1->f06;
            local_30g->f10C = 1;
            local_30g->f110 = 1;
            D_007F1A3C = local_30g->f114;
        }
        local_30g = func_0042989E();
        if (local_30g) {
            local_30g->f00 = 1;
            local_30g->f04 = func_005E37AE(1, local_34h);
            func_006612A9((S_00663133_8 *)(int)local_2Ch, (S_006612A9_C *)((int)local_30g + 136));
            local_30g->fC8 = 1;
            local_30g->fCC = 4;
            local_30g->fD0 = 1;
            local_30g->fDC = arg1->f00;
            local_30g->fE0 = arg1->f02;
            local_30g->fE4 = arg1->f04;
            local_30g->fE8 = arg1->f06;
            local_30g->f10C = 1;
            local_30g->f110 = 1;
            D_007F1A40 = local_30g->f114;
        }
    }
}

/* @draft 0x00494CD2 ff7 func_00494CD2 */
void func_00494CD2(void)
{
    S_00494CD2_m10 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_00494CD2_m4 *local_4i;

    local_4i = (S_00494CD2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        for (local_Cd = 0; local_Cd < 2; local_Cd++) {
            local_10i = (S_00494CD2_m10 *)(func_005BEBC0((int)func_00495110) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f04 = local_4i->f04;
            local_10i->f06 = local_4i->f06;
            local_10i->f08 = local_4i->f08;
            local_10i->f0E = 0;
            local_10i->f1A = local_Cd;
        }
        local_10i = (S_00494CD2_m10 *)(func_005BEBC0((int)func_00494E96) * 32 + (int)&D_00BECDC8[0].f00);
        local_10i->f04 = local_4i->f04;
        local_10i->f08 = local_4i->f08;
        local_10i->f06 = 0;
        local_8e = rand() % 0x1000;
        local_10i->f0C = func_00661FBD(local_8e) * 100 >> 12;
        local_10i->f10 = func_00661FF8(local_8e) * 100 >> 12;
        local_10i->f0E = -rand() % 200 - 100;
        local_10i->f1A = rand() % 3;
        local_4i->f02++;
        if (local_4i->f02 == 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00494E96 ff7 func_00494E96 */
void func_00494E96(void)
{
    s16 local_58j[2];
    s16 local_54g;
    int local_50h[8];
    s16 local_30g;
    s16 local_2Cg;
    s16 local_28e[2];
    s16 local_24c;
    s16 local_20p;
    s16 local_1Cd[8];
    s16 local_Cj;
    int local_8h;
    S_00494E96_m4 *local_4i;

    local_4i = (S_00494E96_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007F1A70 = func_00688985(4, D_00AA0FE8);
    D_007F1A74 = func_00688945(4, D_00AA0FE8);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cg + local_Cj * 2) = 0;
    }
    local_30g = local_4i->f02 < 22 ? 8 : 30 - local_4i->f02;
    local_58j[1] = 0;
    local_58j[0] = local_58j[1];
    local_54g = local_4i->f16;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x800;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_007F1A7C = local_4i->f1A;
    D_007F1A7B = local_30g - 8 ? 46 : 44;
    D_007F1A7A = local_30g * 16;
    D_007F1A79 = D_007F1A7A;
    D_007F1A78 = D_007F1A79;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007F1A70, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (local_4i->f06 > 0) {
            local_4i->f06 = 0;
            local_4i->f0E *= -1;
        }
        local_4i->f0E += 20;
        local_4i->f16 += 512;
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00495110 ff7 func_00495110 */
void func_00495110(void)
{
    int local_Cb;
    int local_8;
    S_00495110_m4 *local_4i;

    local_4i = (S_00495110_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 2;
    local_8 = 3;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_007F1A80 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f1A * 4), D_00AA0FE8);
    D_007F1A84 = func_00688945(*(int *)((char *)&local_Cb + local_4i->f1A * 4), D_00AA0FE8);
    D_007F1A8C = local_4i->f02;
    D_00AA0F78 = func_005D1F6B((S_005D1F6B_8 *)&D_007F1A80, D_00BD27D8 + 112, 12, D_00AA0F78);
    if (!D_00DB2454) {
        local_4i->f06 += local_4i->f0E;
        if (D_007F1A80) {
            local_4i->f02++;
            if (local_4i->f02 >= D_007F1A80->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00495218 ff7 func_00495218 */
void func_00495218(void)
{
    int local_58j[4];
    int local_48h[2];
    int local_40f[2];
    int unused_38;
    S_00495218_m34 *local_34e;
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_00495218_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007F1A90 = func_00688905(1, D_00AA0FE8);
    func_0066239E((P_00B3F1F0 *)D_00AA0FF0, (S_00663133_8 *)(int)local_58j);
    local_8h = local_34e->f02 * 1000;
    local_Ci = local_8h;
    local_10a = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_58j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_48h + 2) = local_34e->f04;
    *(int *)((char *)local_48h + 6) = local_34e->f06;
    *(int *)((char *)local_40f + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58j, (S_00660E0B_8 *)(int)local_30c);
    func_00663133((S_00663133_8 *)(int)local_30c);
    func_006631C7((S_00660E0B_8 *)(int)local_30c);
    func_00662E1F(0, 0, 0);
    D_007F1A9A = local_34e->f02 * 256;
    D_00AA0F78 = func_005D1B14((S_005D1B14_8 *)&D_007F1A90, D_00BD27D8 + 112, 12, D_00AA0F78);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 15) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x00495349 ff7 func_00495349 */
void func_00495349(void)
{
    int local_58j[4];
    int local_48h[2];
    int local_40f[2];
    int unused_38;
    S_00495349_m34 *local_34e;
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_00495349_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007F1AA0 = func_00688905(0, D_00AA0FE8);
    func_0066239E((P_00B3F1F0 *)D_00AA0FF8, (S_00663133_8 *)(int)local_58j);
    local_8h = 0x4000 - local_34e->f02 * 1000;
    local_Ci = local_8h;
    local_10a = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_58j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_48h + 2) = local_34e->f04;
    *(int *)((char *)local_48h + 6) = local_34e->f06;
    *(int *)((char *)local_40f + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58j, (S_00660E0B_8 *)(int)local_30c);
    func_00663133((S_00663133_8 *)(int)local_30c);
    func_006631C7((S_00660E0B_8 *)(int)local_30c);
    func_00662E1F(0, 0, 0);
    D_007F1AAA = local_34e->f02 * 256;
    D_00AA0F78 = func_005D1B14((S_005D1B14_8 *)&D_007F1AA0, D_00BD27D8 + 112, 12, D_00AA0F78);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 15) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* WHAT IT DOES: Bends a mesh from one shape to another and starts dust on it, then draws it by
 * another function that turns it.
 * HOW: For 30 frames each point is mixed from its start and its end place, three dust tasks
 *      start at random points, and each of the ten units takes the height of its point. From
 *      frame 30 the mesh fades, and frame 30 starts a task for each unit. The slot is freed at
 *      50. Each empty if (0) is a test the compiler left out: no code of it is left, only a gap
 *      in the order the registers are used.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x00495480 ff7 func_00495480 */
void func_00495480(void)
{
    int unused_98p;
    int local_94i[9];
    int local_70[4];
    int local_60h[2];
    int local_58e[2];
    S_00495480_m50 *local_50f;
    s16 local_4Cf;
    S_00495480_m48 *local_48d;
    int unused_44n;
    int local_40b[8];
    int local_20c;
    int unused_1Co;
    s16 local_18a;
    S_00495480_m14 *local_14n;
    int local_10o;
    S_00495480_mC *local_Ck;
    int local_8i;
    S_00495480_m4 *local_4i;

    local_48d = (S_00495480_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0066239E((P_00B3F1F0 *)D_00AA1000, (S_00663133_8 *)(int)local_70);
    func_00662E50((S_005D2B8F_C *)(int)local_70, (P_00A97BB4 *)D_007F1AB0);
    *(int *)((char *)local_60h + 2) = local_48d->f04;
    *(int *)((char *)local_60h + 6) = local_48d->f06;
    *(int *)((char *)local_58e + 2) = local_48d->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70, (S_00660E0B_8 *)(int)local_40b);
    if (local_48d->f02 < 30) {
        func_00663133((S_00663133_8 *)(int)local_40b);
        func_006631C7((S_00660E0B_8 *)(int)local_40b);
        func_00666D40();
        func_00666D6A(9, 4, func_00429924(D_007F1A3C));
        func_00666D6A(9, 1, func_00429924(D_007F1A3C));
        func_00666D6A(11, 4, 0);
        func_00666D6A(11, 1, 0);
        D_00AA0F78 = func_004960AF((S_004960AF_8 *)D_007F1AC8, D_00BD27D8 + 112, 12, (int)D_00AA0F78);
    } else {
        D_007F1ACC = 40;
        D_007F1AD2 = (50 - local_48d->f02) * 16;
        func_00662598((P_009E5084 *)D_00AA1000, (S_005D2B8F_C *)(int)local_94i);
        func_0066206B((local_48d->f02 - 30) * 400, (S_005D2B8F_C *)(int)local_94i);
        func_0066228D((local_48d->f02 - 30) * 200, (S_005D2B8F_C *)(int)local_94i);
        func_00666D6A(9, 4, func_00429924(D_007F1A40));
        func_00666D6A(9, 1, func_00429924(D_007F1A40));
        func_00666D6A(11, 4, 0);
        func_00666D6A(11, 1, 0);
        D_00AA0F78 = func_0049596C((S_0049596C_8 *)D_007F1AC8, D_00BD27D8 + 112, 12, (int)D_00AA0F78, (S_0049596C_18 *)&D_00AA0BF0[0].f00, (S_005D2B8F_C *)(int)local_40b, (S_005D2B8F_C *)(int)local_94i);
    }
    if (D_00DB2454) {
        return;
    }
    if (local_48d->f02 < 30) {
        local_20c = (int)D_007EFCC4;
        local_8i = (int)D_007F0604;
        local_10o = (int)D_007F1104;
        local_18a = D_007F1100 / 8;
        for (local_4Cf = 0; local_4Cf < local_18a; local_4Cf++) {
            local_4i = (S_00495480_m4 *)(local_4Cf * 4 * 2 + local_20c);
            local_Ck = (S_00495480_mC *)(local_4Cf * 4 * 2 + local_8i);
            local_14n = (S_00495480_m14 *)(local_4Cf * 4 * 2 + local_10o);
            local_14n->f00 = local_4i->f00 + (local_Ck->f00 - local_4i->f00) * local_48d->f02 / 30;
            local_14n->f02 = local_4i->f02 + (local_Ck->f02 - local_4i->f02) * local_48d->f02 / 30;
            local_14n->f04 = local_4i->f04 + (local_Ck->f04 - local_4i->f04) * local_48d->f02 / 30;
        }
        for (local_4Cf = 0; local_4Cf < 3; local_4Cf++) {
            local_50f = (S_00495480_m50 *)(func_005BEBC0((int)func_00495110) * 32 + (int)&D_00BECDC8[0].f00);
            local_14n = (S_00495480_m14 *)(rand() % local_18a * 4 * 2 + local_10o);
            local_50f->f04 = local_14n->f00 + D_00AA0F70;
            local_50f->f06 = local_14n->f02 + D_00AA0F72 + (-400);
            local_50f->f08 = local_14n->f04 + D_00AA0F74;
            local_50f->f1A = 1;
            local_50f->f0E = 0xff9c;
        }
        for (local_4Cf = 0; local_4Cf < 10; local_4Cf++) {
            local_14n = (S_00495480_m14 *)(D_00AA0F80[local_4Cf] * 4 * 2 + local_10o);
            if (0) {
                /* left out by the compiler */
            }
            D_00BD2828[local_4Cf].f168 = local_14n->f02;
        }
    } else {
        func_0049687C();
    }
    if (local_48d->f02 == 30) {
        for (local_4Cf = 0; local_4Cf < 10; local_4Cf++) {
            local_50f = (S_00495480_m50 *)(func_005BEBC0((int)func_0049677C) * 32 + (int)&D_00BECDC8[0].f00);
            local_50f->f0E = 0xffd8;
            local_50f->f1C = local_4Cf;
        }
        func_00430CA2(338, -1, 64);
    }
    local_48d->f02++;
    if (local_48d->f02 == 50) {
        local_48d->f00 = 0xffff;
    }
}

/* @draft 0x0049596C ff7 func_0049596C */
S_0044246C_m50 *func_0049596C(S_0049596C_8 *arg0, int arg1, int arg2, int arg3, S_0049596C_18 *arg4, S_005D2B8F_C *arg5, S_005D2B8F_C *arg6)
{
    int local_4Cl;
    S_00663133_8 *local_48j;
    int unused_44c;
    S_0049596C_m40 *local_40i;
    int local_3Ci;
    P_00A9D7E0 *local_38f;
    S_0049596C_m34 *local_34;
    s16 local_30e;
    int local_2Ch[2];
    S_0049596C_m40 *local_24b;
    int unused_20m;
    int local_1Cc;
    S_0049596C_m18 *local_18a;
    int local_14n;
    s16 local_10o;
    S_0049596C_mC *local_Ck;
    int unused_8l;
    S_0049596C_m4 *local_4i;

    local_38f = (P_00A9D7E0 *)func_00660AC0(192);
    local_48j = (S_00663133_8 *)((int)local_38f + 40);
    local_14n = (int)arg0->f00 + 4;
    local_34 = (S_0049596C_m34 *)(local_14n + *arg0->f00);
    local_40i = (S_0049596C_m40 *)func_00666D07();
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 2;
    local_10o = local_34->f00 & 0x19f | arg0->f0C;
    *(int *)&local_34 += 2;
    local_4i = (S_0049596C_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0049596C_mC *)(local_14n + local_34->f02);
    local_18a = (S_0049596C_m18 *)(local_14n + local_34->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        local_38f->f20 = (local_4i->f00 + local_Ck->f00 + local_18a->f00) / 3;
        local_38f->f22 = (local_4i->f02 + local_Ck->f02 + local_18a->f02) / 3;
        local_38f->f24 = (local_4i->f04 + local_Ck->f04 + local_18a->f04) / 3;
        local_38f->f00 = local_4i->f00 - local_38f->f20;
        local_38f->f02 = local_4i->f02 - local_38f->f22;
        local_38f->f04 = local_4i->f04 - local_38f->f24;
        local_38f->f08 = local_Ck->f00 - local_38f->f20;
        local_38f->f0A = local_Ck->f02 - local_38f->f22;
        local_38f->f0C = local_Ck->f04 - local_38f->f24;
        local_38f->f10 = local_18a->f00 - local_38f->f20;
        local_38f->f12 = local_18a->f02 - local_38f->f22;
        local_38f->f14 = local_18a->f04 - local_38f->f24;
        arg6->f12 = local_38f->f20 + arg4->f00;
        arg6->f16 = local_38f->f22 + arg4->f02;
        arg6->f1A = local_38f->f24 + arg4->f04;
        arg4++;
        func_00661945(arg5, (char *)arg6, (S_00660E0B_8 *)local_48j);
        func_00663133(local_48j);
        func_006631C7((S_00660E0B_8 *)local_48j);
        func_00666D40();
        func_0066749B(local_38f, (P_00A488B4 *)((int)local_38f + 8), (P_00A488B4 *)((int)local_38f + 16));
        func_006674CD();
        local_4i = (S_0049596C_m4 *)(local_14n + local_34->f10);
        local_Ck = (S_0049596C_mC *)(local_14n + local_34->f12);
        local_18a = (S_0049596C_m18 *)(local_14n + local_34->f14);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_40i->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_4Cl);
            *(int *)((char *)local_40i + 12) = local_34->f08;
            *(s16 *)((char *)local_40i + 20) = local_34->f0C;
            *(s16 *)((char *)local_40i + 28) = local_34->f0E;
            local_40i->f16 = local_10o;
            if (D_0099E20C != 2) {
                local_40i->f0C >>= 1;
                local_40i->f0D >>= 1;
                local_40i->f14 >>= 1;
                local_40i->f15 >>= 1;
                local_40i->f1C >>= 1;
                local_40i->f1D >>= 1;
            }
            if (arg0->f04 & 0x80) {
                local_30e = local_34->f06 & 0xff;
                local_40i->f04 = local_30e << 16 | 0x24000000 | local_30e * 256 | local_30e;
            } else {
                local_30e = arg0->f0A;
                local_40i->f04 = local_30e << 16 | 0x24000000 | local_30e * 256 | local_30e;
            }
            *(u8 *)((char *)local_40i + 7) |= arg0->f04 & 8 ? 2 : 0;
            func_00669EEE((S_00669EEE_m64 *)local_40i);
        }
        *(int *)&local_34 += 16;
    }
    *(int *)&local_34 += 4;
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 4;
    local_24b = local_40i;
    local_4i = (S_0049596C_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0049596C_mC *)(local_14n + local_34->f02);
    local_18a = (S_0049596C_m18 *)(local_14n + local_34->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        local_38f->f20 = (local_4i->f00 + local_Ck->f00 + local_18a->f00) / 3;
        local_38f->f22 = (local_4i->f02 + local_Ck->f02 + local_18a->f02) / 3;
        local_38f->f24 = (local_4i->f04 + local_Ck->f04 + local_18a->f04) / 3;
        local_38f->f00 = local_4i->f00 - local_38f->f20;
        local_38f->f02 = local_4i->f02 - local_38f->f22;
        local_38f->f04 = local_4i->f04 - local_38f->f24;
        local_38f->f08 = local_Ck->f00 - local_38f->f20;
        local_38f->f0A = local_Ck->f02 - local_38f->f22;
        local_38f->f0C = local_Ck->f04 - local_38f->f24;
        local_38f->f10 = local_18a->f00 - local_38f->f20;
        local_38f->f12 = local_18a->f02 - local_38f->f22;
        local_38f->f14 = local_18a->f04 - local_38f->f24;
        arg6->f12 = local_38f->f20 + arg4->f00;
        arg6->f16 = local_38f->f22 + arg4->f02;
        arg6->f1A = local_38f->f24 + arg4->f04;
        arg4++;
        func_00661945(arg5, (char *)arg6, (S_00660E0B_8 *)local_48j);
        func_00663133(local_48j);
        func_006631C7((S_00660E0B_8 *)local_48j);
        func_00666D40();
        func_0066749B(local_38f, (P_00A488B4 *)((int)local_38f + 8), (P_00A488B4 *)((int)local_38f + 16));
        func_006674CD();
        local_4i = (S_0049596C_m4 *)(local_14n + local_34->f14);
        local_Ck = (S_0049596C_mC *)(local_14n + local_34->f16);
        local_18a = (S_0049596C_m18 *)(local_14n + local_34->f18);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_24b->f00 = 0x6000000;
            func_0066752E((int *)(int)&local_4Cl);
            func_0066BDE1((S_0066BCF7_8 *)((int)local_34 + 8), (S_0066BCF7_8 *)((int)local_34 + 12), (S_0066BCF7_8 *)((int)local_34 + 16), arg0->f0A, (P_00A76A28 *)((int)local_24b + 4), (P_00A76A28 *)((int)local_24b + 12), (P_00A76A28 *)((int)local_24b + 20));
            *(u8 *)((char *)local_24b + 7) = arg0->f04 & 8 ? 50 : 48;
            func_00669EEE((S_00669EEE_m64 *)local_24b);
        }
        *(int *)&local_34 += 20;
    }
    return (S_0044246C_m50 *)local_24b;
}

/* @draft 0x004960AF ff7 func_004960AF */
S_0044246C_m50 *func_004960AF(S_004960AF_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_00441CD3_m80 *local_48j;
    int unused_44c;
    S_00441CD3_m80 *local_40i;
    int local_3Ci;
    S_004960AF_m38 *local_38f;
    S_004960AF_m34 *local_34g;
    int local_30d;
    int local_2Ch;
    S_004960AF_m34 *local_28b;
    s16 local_24c;
    int unused_20;
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_004960AF_m38 *)(local_14n + *arg0->f00);
    local_40i = func_00666D07();
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 2;
    local_10o = local_38f->f00 & 0x19f | arg0->f0C;
    *(int *)&local_38f += 2;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + *(s16 *)((char *)local_38f + 16));
        local_Ck = (P_00A488B4 *)(local_14n + *(s16 *)((char *)local_38f + 18));
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f14);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
            if (local_2Ch > 0) {
                local_40i->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_4Cl);
                *(int *)((char *)local_40i + 12) = local_38f->f08;
                *(s16 *)((char *)local_40i + 20) = local_38f->f0C;
                *(s16 *)((char *)local_40i + 28) = *(s16 *)((char *)local_38f + 14);
                local_40i->f16 = local_10o;
                if (D_0099E20C != 2) {
                    local_40i->f0C >>= 1;
                    local_40i->f0D >>= 1;
                    local_40i->f14 >>= 1;
                    local_40i->f15 >>= 1;
                    local_40i->f1C >>= 1;
                    local_40i->f1D >>= 1;
                }
                if (arg0->f04 & 0x80) {
                    local_24c = local_38f->f06 & 0xff;
                    local_40i->f04 = local_24c << 16 | 0x24000000 | local_24c * 256 | local_24c;
                } else {
                    local_40i->f04 = 0x24808080;
                }
                func_00669EEE((S_00669EEE_m64 *)local_40i);
            }
        }
        *(int *)&local_38f += 16;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_48j = local_40i;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_48j->f00 = 0x9000000;
                *(int *)((char *)local_48j + 12) = local_38f->f08;
                *(s16 *)((char *)local_48j + 20) = local_38f->f0C;
                *(s16 *)((char *)local_48j + 28) = *(s16 *)((char *)local_38f + 14);
                *(s16 *)((char *)local_48j + 36) = local_38f->f10;
                local_48j->f16 = local_10o;
                if (D_0099E20C != 2) {
                    local_48j->f0C >>= 1;
                    local_48j->f0D >>= 1;
                    local_48j->f14 >>= 1;
                    local_48j->f15 >>= 1;
                    local_48j->f1C >>= 1;
                    local_48j->f1D >>= 1;
                    local_48j->f24 >>= 1;
                    local_48j->f25 >>= 1;
                }
                if (arg0->f04 & 0x80) {
                    local_24c = *(s16 *)((char *)local_38f + 18) & 0xff;
                    local_48j->f04 = local_24c << 16 | 0x2c000000 | local_24c * 256 | local_24c;
                } else {
                    local_48j->f04 = 0x2c808080;
                }
                func_00669EEE((S_00669EEE_m64 *)local_48j);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_28b = (S_004960AF_m34 *)local_48j;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
            if (local_2Ch >= 0) {
                local_28b->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_4Cl);
                local_28b->f04 = local_38f->f08;
                local_28b->f0C = local_38f->f0C;
                local_28b->f14 = local_38f->f10;
                func_00669EEE((S_00669EEE_m64 *)local_28b);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_34g = local_28b;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f18);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f1A);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f1C);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_34g->f00 = 0x8000000;
                local_34g->f04 = local_38f->f08;
                local_34g->f0C = local_38f->f0C;
                local_34g->f14 = local_38f->f10;
                local_34g->f1C = *(int *)((char *)local_38f + 20);
                func_00669EEE((S_00669EEE_m64 *)local_34g);
            }
        }
        *(int *)&local_38f += 24;
    }
    return (S_0044246C_m50 *)local_34g;
}

/* @draft 0x0049677C ff7 func_0049677C */
void func_0049677C(void)
{
    S_0049677C_m4 *local_4i;

    local_4i = (S_0049677C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        D_00BD2828[local_4i->f1C].f168 += local_4i->f0E;
        local_4i->f0E += 10;
        if (D_00AA0F98[local_4i->f1C].f02 <= D_00BD2828[local_4i->f1C].f168) {
            D_00BD2828[local_4i->f1C].f168 = D_00AA0F98[local_4i->f1C].f02;
            if (D_00AA0F7C & 1 << local_4i->f1C) {
                func_005C00C8(local_4i->f1C);
                func_00430CA2(329, local_4i->f1C, 64);
            }
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0049687C ff7 func_0049687C */
void func_0049687C(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 112; local_4i++) {
        D_00AA0BF0[local_4i].f00 += D_00AA0848[local_4i].f00;
        D_00AA0BF0[local_4i].f02 += D_00AA0848[local_4i].f02;
        D_00AA0BF0[local_4i].f04 += D_00AA0848[local_4i].f04;
        D_00AA0848[local_4i].f02 += 20;
        if (D_00AA0BF0[local_4i].f02 > 0) {
            D_00AA0BF0[local_4i].f02 = 0;
            D_00AA0848[local_4i].f02 = -D_00AA0848[local_4i].f02;
        }
    }
}

/* @draft 0x0049696A ff7 func_0049696A */
void func_0049696A(void)
{
    S_0049696A_m8 *local_8a;
    int unused_4m;

    local_8a = (S_0049696A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00AA0BE8 > 0) {
        D_00BEC990 = func_005BD3A6(D_00AA0BE8, D_00AA0BE8, D_00AA0BE8);
    }
    if (D_00DB2454) {
    } else {
        if (D_00AA0BE8 > 0) {
            D_00AA0BE8 -= 64;
        }
        D_00BEC852 += 32 - local_8a->f02 % 2 * 64;
        local_8a->f02++;
        if (local_8a->f02 == 40) {
            local_8a->f00 = 0xffff;
        }
    }
}

/* @draft 0x00496A31 ff7 func_00496A31 */
void func_00496A31(void)
{
    S_00496A31_m4 *local_4i;

    local_4i = (S_00496A31_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        D_00BEC852 += (6 - local_4i->f02) * 10 * (1 - local_4i->f02 % 2 * 2);
        local_4i->f02++;
        if (local_4i->f02 == 6) {
            local_4i->f00 = 0xffff;
        }
    }
}
