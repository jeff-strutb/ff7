#include "game.h"

/* @draft 0x005372B0 ff7 func_005372B0 */
void func_005372B0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B566A0) {
        local_E4o = 11;
        local_4i = (S_00428FFC_mC *)D_00898DA8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/JIBAKU2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B566A0, local_18e);
    }
}

/* @draft 0x00537340 ff7 func_00537340 */
void func_00537340(int arg0, int arg1)
{
    func_00537355(arg0, arg1);
}

/* @draft 0x00537355 ff7 func_00537355 */
void func_00537355(int arg0, int arg1)
{
    func_005372B0();
    func_005BFCAE(arg0, arg1, 4, (int)func_0053741A);
    func_00430CA2(318, arg1, 0);
    func_005BEBC0((int)func_00537397);
}

/* @draft 0x00537397 ff7 func_00537397 */
void func_00537397(void)
{
    S_00537397_m4 *local_4i;

    local_4i = (S_00537397_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!local_4i->f02) {
        D_00BF757A = 0;
        D_00BF7579 = D_00BF757A;
        D_00BF7578 = D_00BF7579;
        func_005BFBD5(0x1000, 20);
    }
    local_4i->f02++;
    if (local_4i->f02 == 40) {
        func_005BFBD5(0, 20);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0053741A ff7 func_0053741A */
void func_0053741A(s16 arg0, int arg1)
{
    S_0053741A_m4 *local_4i;

    local_4i = (S_0053741A_m4 *)(func_005BEBC0((int)func_00537477) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
}

/* @draft 0x00537477 ff7 func_00537477 */
void func_00537477(void)
{
    s16 local_48j[2];
    s16 local_44g;
    int local_40i;
    s16 local_3Ci[2];
    s16 local_38c;
    int local_34e[4];
    int local_24b[2];
    int local_1Cf[2];
    S_00537477_m14 *local_14a;
    int unused_10j;
    s16 local_Cj;
    s16 local_8h;
    S_00537477_m4 *local_4i;

    local_4i = (S_00537477_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 15) {
            local_14a = (S_00537477_m14 *)(func_005BEBC0((int)func_00537B33) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
            local_14a->f06 = local_4i->f0E + rand() % 0x4b0 + (-600);
            local_14a->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
            local_14a->f16 = rand() % 4;
        }
        if (local_4i->f02 == 15) {
            for (local_Cj = 0; local_Cj < 12; local_Cj++) {
                local_14a = (S_00537477_m14 *)(func_005BED02((int)func_00537DF4) * 32 + (int)&D_00BEDA50[0].f00);
                local_14a->f04 = local_4i->f0C + rand() % 400 + (-200);
                local_14a->f08 = local_4i->f10 + rand() % 400 + (-200);
                local_14a->f06 = 0;
                func_005D2F8C(-300, 100, (P_00BADF18 *)((int)local_14a + 12));
                local_14a->f16 = rand() % 20;
            }
            for (local_Cj = 0; local_Cj < 12; local_Cj++) {
                local_14a = (S_00537477_m14 *)(func_005BED02((int)func_00538088) * 32 + (int)&D_00BEDA50[0].f00);
                local_14a->f04 = local_4i->f0C;
                local_14a->f06 = 0;
                local_14a->f08 = local_4i->f10;
                local_8h = -rand() % 0x400;
                local_14a->f14 = local_8h;
                local_3Ci[0] = func_00661FBD(local_8h) * 200 >> 12;
                local_3Ci[1] = func_00661FF8(local_8h) * 200 >> 12;
                local_38c = 0;
                local_44g = 0;
                local_48j[0] = local_44g;
                local_48j[1] = local_Cj * 256;
                local_14a->f16 = local_48j[1];
                func_00662598((P_009E5084 *)(int)local_48j, (S_005D2B8F_C *)(int)local_34e);
                *(int *)((char *)local_1Cf + 2) = 0;
                *(int *)((char *)local_24b + 6) = *(int *)((char *)local_1Cf + 2);
                *(int *)((char *)local_24b + 2) = *(int *)((char *)local_24b + 6);
                func_00663133((S_00663133_8 *)(int)local_34e);
                func_006631C7((S_00660E0B_8 *)(int)local_34e);
                func_00662A63((P_009E5084 *)(int)local_3Ci, (S_00662A63_C *)((int)local_14a + 12), (int *)(int)&local_40i);
            }
            func_00430CA2(152, local_4i->f1E, 0);
        }
        if (local_4i->f02 >= 15 && (local_4i->f02 < 27 && !(local_4i->f02 % 4))) {
            local_8h = local_4i->f02 - 15 >> 2;
            local_14a = (S_00537477_m14 *)(func_005BEBC0((int)func_00538285) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f0C + (func_00661FF8(local_8h * 0x555) * 0x4b0 >> 12);
            local_14a->f06 = 0;
            local_14a->f08 = local_4i->f10 + (func_00661FBD(local_8h * 0x555) * 0x4b0 >> 12);
        }
        if (local_4i->f02 > 15 && local_4i->f02 < 21) {
            for (local_Cj = 0; local_Cj < 4; local_Cj++) {
                local_14a = (S_00537477_m14 *)(func_005BEBC0((int)func_00537CD3) * 32 + (int)&D_00BECDC8[0].f00);
                local_14a->f04 = local_4i->f0C + rand() % 0x640 + (-800);
                local_14a->f06 = -rand() % 0x4b0;
                local_14a->f08 = local_4i->f10 + rand() % 0x640 + (-800);
            }
            for (local_Cj = 0; local_Cj < 8; local_Cj++) {
                local_8h = rand() % 0x1000;
                local_14a = (S_00537477_m14 *)(func_005BEBC0((int)func_00537B33) * 32 + (int)&D_00BECDC8[0].f00);
                local_14a->f04 = local_4i->f0C;
                local_14a->f06 = 0xff38;
                local_14a->f08 = local_4i->f10;
                local_14a->f0C = func_00661FF8(local_8h) * 60 >> 12;
                local_14a->f10 = func_00661FBD(local_8h) * 60 >> 12;
                local_14a->f0E = -rand() % 40 - 120;
                local_14a->f16 = 5;
            }
        }
        if (local_4i->f02 > 32 && local_4i->f02 < 44) {
            local_14a = (S_00537477_m14 *)(func_005BEBC0((int)func_00537B33) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
            local_14a->f06 = local_4i->f0E + rand() % 0x4b0 + (-600);
            local_14a->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
            local_14a->f16 = 4;
            local_14a = (S_00537477_m14 *)(func_005BEBC0((int)func_00537B33) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
            local_14a->f06 = local_4i->f0E + rand() % 0x4b0 + (-600);
            local_14a->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
            local_14a->f16 = 6;
        }
        if (local_4i->f02 == 40) {
            func_005C00C8(local_4i->f1C);
        }
        local_4i->f02++;
        if (local_4i->f02 == 50) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00537B33 ff7 func_00537B33 */
void func_00537B33(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    S_00537B33_m4 *local_4i;

    local_4i = (S_00537B33_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20k = 1;
    local_1Cl = 2;
    local_18g = 3;
    local_14e = 4;
    local_10c = 5;
    local_Ch = 6;
    local_8g = 7;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f16 - 5 ? 0x2000 : 0x3000, 0);
    D_00898E88 = func_00688985(*(int *)((char *)&local_20k + local_4i->f16 * 4), D_00B566A0);
    if (local_4i->f16 != 6) {
        D_00898E8C = func_00688945(*(int *)((char *)&local_20k + local_4i->f16 * 4), D_00B566A0);
    } else {
        D_00898E8C = func_00428470(3, D_0099F688);
    }
    D_00898E94 = local_4i->f02;
    D_00B56688 = func_005D1F6B((S_005D1F6B_8 *)&D_00898E88, D_00BD27D8 + 112, 12, D_00B56688);
    if (!D_00DB2454) {
        if (local_4i->f16 == 5) {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
        }
        if (D_00898E88) {
            local_4i->f02++;
            if (local_4i->f02 >= D_00898E88->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00537CD3 ff7 func_00537CD3 */
void func_00537CD3(void)
{
    s16 local_8a;
    S_00537CD3_m4 *local_4i;

    local_4i = (S_00537CD3_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00898E98 = func_00688985(10, D_00B566A0);
    D_00898E9C = func_00688945(10, D_00B566A0);
    local_8a = local_4i->f02 < 8 ? local_4i->f02 : 7;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f02 * 192 + 0x2000, 0);
    D_00898EA4 = local_8a;
    D_00898EA2 = 96 - local_4i->f02 * 4;
    D_00898EA1 = D_00898EA2;
    D_00898EA0 = D_00898EA1;
    D_00B56688 = func_005D1F6B((S_005D1F6B_8 *)&D_00898E98, D_00BD27D8 + 112, 12, D_00B56688);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 24) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00537DF4 ff7 func_00537DF4 */
void func_00537DF4(void)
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
    S_00537DF4_m4 *local_4i;

    local_4i = (S_00537DF4_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00898EA8 = func_00688985(8, D_00B566A0);
    D_00898EAC = func_00688945(8, D_00B566A0);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cg + local_Cj * 2) = 0;
    }
    local_30g = local_4i->f02 < 7 ? 8 : 15 - local_4i->f02;
    local_58j[1] = 0;
    local_58j[0] = local_58j[1];
    local_54g = local_4i->f14;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = local_4i->f16 < 4 ? 0x2000 : 0x2800;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_00898EB4 = local_4i->f16;
    D_00898EB3 = local_30g - 8 ? 46 : 44;
    D_00898EB2 = local_30g * 16;
    D_00898EB1 = D_00898EB2;
    D_00898EB0 = D_00898EB1;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00898EA8, D_00BD27D8 + 112, 12, D_00BEC990);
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
        local_4i->f14 += 512;
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00538088 ff7 func_00538088 */
void func_00538088(void)
{
    s16 local_54j[2];
    s16 local_50g;
    int local_4Ch[8];
    s16 local_2Cj;
    s16 local_28e[2];
    s16 local_24b;
    s16 local_20p;
    s16 local_1Cd[8];
    s16 local_Cj;
    int local_8h;
    S_00538088_m4 *local_4i;

    local_4i = (S_00538088_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00898EB8 = func_00688985(9, D_00B566A0);
    D_00898EBC = func_00688945(9, D_00B566A0);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cj + local_Cj * 2) = 0;
    }
    local_50g = local_4i->f14 + 0x400;
    local_54j[0] = 0;
    local_54j[1] = local_4i->f16;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x6000;
    local_24b = local_1Cd[0];
    local_2Cj = local_24b;
    func_006619F6((S_00663133_8 *)(int)&local_2Cj, (S_005D2B8F_C *)D_00BEE1E0);
    func_00662598((P_009E5084 *)(int)local_54j, (S_005D2B8F_C *)(int)local_4Ch);
    func_006619F6((S_00663133_8 *)(int)&local_2Cj, (S_005D2B8F_C *)(int)local_4Ch);
    func_00663133((S_00663133_8 *)(int)&local_2Cj);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cj);
    D_00898EC2 = 128 - local_4i->f02 * 16;
    D_00898EC1 = D_00898EC2;
    D_00898EC0 = D_00898EC1;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00898EB8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 8) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00538285 ff7 func_00538285 */
void func_00538285(void)
{
    int unused_50d;
    s16 local_4Ck[2];
    s16 local_48f;
    int local_44d[4];
    int local_34c[2];
    int local_2Cd[2];
    S_00538285_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00538285_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00898EC8 = func_00688905(0, D_00B566A0);
    local_4Ck[0] = 0;
    local_4Ck[1] = local_24o->f02 * 64;
    local_48f = 0;
    func_00662598((P_009E5084 *)(int)local_4Ck, (S_005D2B8F_C *)(int)local_44d);
    D_00B56698 = local_24o->f02 * 256 + 0x3000;
    D_00B56690 = D_00B56698;
    D_00B56694 = local_24o->f02 * 256 + 0x2000;
    func_00662E50((S_005D2B8F_C *)(int)local_44d, (P_00A97BB4 *)&D_00B56690);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44d, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00898ED2 = 128 - local_24o->f02 * 4;
    D_00B56688 = func_005D1B14((S_005D1B14_8 *)&D_00898EC8, D_00BD27D8 + 112, 12, D_00B56688);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 30) {
            local_24o->f00 = 0xffff;
        }
    }
}
