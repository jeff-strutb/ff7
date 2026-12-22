#include "game.h"

/* @draft 0x005473D0 ff7 func_005473D0 */
void func_005473D0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5F748) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_0089AEB0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/HUBUKI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5F748, local_18e);
    }
}

/* @draft 0x00547460 ff7 func_00547460 */
void func_00547460(int arg0, int arg1)
{
    func_005473D0();
    D_00B5EABC = func_00666D07();
    D_00B5EAAC = 0;
    D_00B5EAB8 = 0;
    switch (D_0099E20C) {
    case 0:
        D_00B5EAC0 = 320;
        D_00B5EAA8 = 160;
        break;
    case 1:
        D_00B5EAC0 = *(int *)&D_0099C3FC + 320;
        D_00B5EAA8 = *(int *)&D_0099C400 + 160;
        break;
    case 2:
        D_00B5EAC0 = 640;
        D_00B5EAA8 = 320;
    }
    func_00547505(arg0, arg1);
}

/* @draft 0x00547505 ff7 func_00547505 */
void func_00547505(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_00547557);
    D_00B5EABC = func_00666D07();
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 5);
}

/* @draft 0x00547557 ff7 func_00547557 */
void func_00547557(int arg0, int arg1)
{
    S_00547557_m8 *local_8a;
    s16 local_4i;

    local_8a = (S_00547557_m8 *)(func_005BEBC0((int)func_00547620) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_8a + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 12));
    local_8a->f1C = arg0;
    for (local_4i = 0; local_4i < 400; local_4i++) {
        D_00B5EACA[local_4i].f00 = rand() % D_00B5EAC0;
        D_00B5EACA[local_4i].f02 = rand() % D_00B5EAA8;
    }
}

/* @draft 0x00547620 ff7 func_00547620 */
void func_00547620(void)
{
    S_00547620_m1C *local_1Ck;
    int unused_18b;
    s16 local_14d;
    s16 local_10c;
    S_00547620_mC *local_Ch;
    s16 local_8g[2];
    s16 local_4i;

    local_Ch = (S_00547620_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Ch->f02) {
            local_1Ck = (S_00547620_m1C *)(func_005BEBC0((int)func_00547CC6) * 32 + (int)&D_00BECDC8[0].f00);
            D_00B5EAB0 = func_00662033(local_Ch->f0C - local_Ch->f04, local_Ch->f10 - local_Ch->f08);
            local_1Ck = (S_00547620_m1C *)(func_005BEBC0((int)func_00547EAC) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f04 = local_Ch->f04;
            local_1Ck->f06 = local_Ch->f06;
            local_1Ck->f08 = local_Ch->f08;
            local_8g[0] = local_Ch->f0C - local_Ch->f04;
            local_8g[1] = local_Ch->f0E - local_Ch->f06;
            local_4i = local_Ch->f10 - local_Ch->f08;
            func_005D2B8F((P_00A76A1C *)(int)local_8g, (S_005D2B8F_C *)D_00B5EA88);
            local_10c = func_006631F6(local_8g[0] * local_8g[0] + local_8g[1] * local_8g[1] + local_4i * local_4i);
            local_1Ck->f18 = local_10c * 0x1500 / 0xaf0;
        }
        if (local_Ch->f02 == 8) {
            local_1Ck = (S_00547620_m1C *)(func_005BEBC0((int)func_00547B04) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f04 = 0xff9c;
            local_1Ck->f06 = 0xff9c;
            local_1Ck->f08 = 0x7d0;
            func_00430CA2(176, -1, 64);
            D_00BEE214 |= 7;
        }
        if (local_Ch->f02 >= 15 && (local_Ch->f02 < 30 && !(local_Ch->f02 % 5))) {
            local_1Ck = (S_00547620_m1C *)(func_005BEBC0((int)func_0054800A) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f0C = func_00661FF8(D_00B5EAB0 + 0x800) * 60 >> 12;
            local_1Ck->f10 = func_00661FBD(D_00B5EAB0 + 0x800) * 60 >> 12;
            local_1Ck->f04 = local_Ch->f0C - local_1Ck->f0C * 10;
            local_1Ck->f06 = local_Ch->f0E + 400;
            local_1Ck->f08 = local_Ch->f10 - local_1Ck->f10 * 10;
        }
        if (local_Ch->f02 == 45) {
            func_005C00C8(local_Ch->f1C);
            func_00430CA2(149, local_Ch->f1C, 64);
        }
        if (local_Ch->f02 > 41 && local_Ch->f02 < 49) {
            for (local_14d = 0; local_14d < 2; local_14d++) {
                local_1Ck = (S_00547620_m1C *)(func_005BED02((int)func_00547A33) * 32 + (int)&D_00BEDA50[0].f00);
                func_005D2D70(local_Ch->f1C, D_00BD2828[local_Ch->f1C].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
                local_1Ck->f04 += rand() % 1000 - 500;
                local_1Ck->f06 += rand() % 1000 - 500;
                local_1Ck->f08 += rand() % 1000 - 500;
            }
        }
        local_Ch->f02++;
        if (local_Ch->f02 == 65) {
            D_00BEE214 &= 0xf8;
            func_005BFBD5(0, 10);
            local_Ch->f00 = 0xffff;
        }
    }
}

/* @draft 0x00547A33 ff7 func_00547A33 */
void func_00547A33(void)
{
    S_00547A33_m4 *local_4i;

    local_4i = (S_00547A33_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_0089AF00 = func_00688985(3, D_00B5F748);
    D_0089AF04 = func_00688945(3, D_00B5F748);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_0089AF0C = local_4i->f02;
    D_00B5EABC = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_0089AF00, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B5EABC);
    if (!D_00DB2454 && D_0089AF00) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089AF00->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00547B04 ff7 func_00547B04 */
void func_00547B04(void)
{
    S_00547B04_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int unused_4m;

    local_14g = (S_00547B04_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089AF10 = func_00688985(2, D_00B5F748);
    D_0089AF14 = func_00688945(2, D_00B5F748);
    Matrix local_34h = {0x1000, 0, 0,  0, 0x1000, 0,  0, 0, 0x1000};
    local_8g = 0xc00;
    local_Cg = local_8g;
    local_10e = local_Cg;
    func_00662E50((S_005D2B8F_C *)(int)&local_34h, (P_00A97BB4 *)(int)&local_10e);
    *(int *)((char *)&local_34h + 18) = local_14g->f04;
    *(int *)((char *)&local_34h + 22) = local_14g->f06;
    *(int *)((char *)&local_34h + 26) = local_14g->f08;
    func_00663133((S_00663133_8 *)(int)&local_34h);
    func_006631C7((S_00660E0B_8 *)(int)&local_34h);
    D_0089AF1A = D_00B5EAAC * 16;
    D_0089AF19 = D_0089AF1A;
    D_0089AF18 = D_0089AF19;
    D_00B5EABC = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_0089AF10, D_00BD27D8 + 0x4070, 1, (S_0044246C_m50 *)D_00B5EABC);
    if (D_00DB2454) {
        return;
    }
    local_14g->f04 += 4;
    local_14g->f06 += 4;
    if (local_14g->f02 < 8) {
        D_00B5EAAC++;
    }
    if (local_14g->f02 > 37) {
        D_00B5EAAC--;
    }
    local_14g->f02++;
    if (local_14g->f02 == 45) {
        local_14g->f00 = 0xffff;
    }
}

/* @draft 0x00547CC6 ff7 func_00547CC6 */
void func_00547CC6(void)
{
    int unused_10c;
    s16 local_Cd;
    s16 local_8e;
    S_00547CC6_m4 *local_4i;

    local_4i = (S_00547CC6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00547DE5(D_00B5EAB8);
    if (D_00DB2454) {
        return;
    }
    for (local_8e = 0; local_8e < 400; local_8e++) {
        local_Cd = local_8e % 2 * 2 + 2;
        D_00B5EACA[local_8e].f00 = (D_00B5EACA[local_8e].f00 + local_Cd) % D_00B5EAC0;
        D_00B5EACA[local_8e].f02 = (D_00B5EACA[local_8e].f02 + local_Cd) % D_00B5EAA8;
    }
    if (local_4i->f02 < 8) {
        D_00B5EAB8++;
    }
    if (local_4i->f02 > 42) {
        D_00B5EAB8--;
    }
    local_4i->f02++;
    if (local_4i->f02 == 50) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00547DE5 ff7 func_00547DE5 */
void func_00547DE5(s16 arg0)
{
    int unused_Cj;
    int local_8;
    s16 local_4i;

    local_8 = 64;
    for (local_4i = 0; local_4i < 400; local_4i++) {
        D_0089AF28 = D_00B5EACA[local_4i].f00;
        D_0089AF2A = D_00B5EACA[local_4i].f02;
        D_0089AF2E = D_0099E858;
        D_0089AF2C = D_0089AF2E;
        D_0089AF24 = arg0 * 128 >> 3;
        D_0089AF25 = arg0 * 128 >> 3;
        D_0089AF26 = arg0 * 128 >> 3;
        func_006669F7(0.2f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)D_0089AF20);
    }
}

/* @draft 0x00547EAC ff7 func_00547EAC */
void func_00547EAC(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_00547EAC_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00547EAC_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089AF40 = func_00688905(0, D_00B5F748);
    D_0089AF52 = local_24o->f02 * 128;
    func_0066239E((P_00B3F1F0 *)D_0089AF50, (S_00663133_8 *)(int)local_54g);
    func_00661AF5((S_005D2B8F_C *)D_00B5EA88, (S_005D2B8F_C *)(int)local_54g, (S_00663133_8 *)(int)local_54g);
    D_0089AF34 = local_24o->f18;
    D_0089AF38 = 0x5dc0 - local_24o->f02 * 800;
    D_0089AF30 = D_0089AF38;
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)&D_0089AF30);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089AF4A = local_24o->f02 * 6;
    D_00B5EABC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_0089AF40, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B5EABC);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 30) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054800A ff7 func_0054800A */
void func_0054800A(void)
{
    s16 local_64j;
    int unused_40p[3];
    S_0054800A_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    Matrix local_60h = {0x1000, 0, 0,  0, 0x1000, 0,  0, 0, 0x1000};
    *(s16 *)&local_60h = 0x1000;
    *(s16 *)((char *)&local_60h + 2) = 0;
    *(s16 *)((char *)&local_60h + 4) = 0;
    *(s16 *)((char *)&local_60h + 6) = 0;
    *(s16 *)((char *)&local_60h + 8) = 0x1000;
    *(s16 *)((char *)&local_60h + 10) = 0;
    *(s16 *)((char *)&local_60h + 12) = 0;
    *(s16 *)((char *)&local_60h + 14) = 0;
    *(s16 *)((char *)&local_60h + 16) = 0x1000;
    local_34e = (S_0054800A_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089AF58 = func_00688905(1, D_00B5F748);
    local_64j = local_34e->f02 < 12 ? 8 : 20 - local_34e->f02;
    local_8h = local_34e->f02 * 480;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)&local_60h, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)&local_60h + 18) = local_34e->f04;
    *(int *)((char *)&local_60h + 22) = local_34e->f06;
    *(int *)((char *)&local_60h + 26) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)&local_60h, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_0089AF62 = 0x1000 - local_64j * 512;
    D_00B5EABC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_0089AF58, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B5EABC);
    if (D_00DB2454) {
        return;
    }
    local_34e->f06 += 40;
    local_34e->f04 += local_34e->f0C;
    local_34e->f08 += local_34e->f10;
    local_34e->f02++;
    if (local_34e->f02 == 20) {
        local_34e->f00 = 0xffff;
    }
}
