#include "game.h"

/* @draft 0x004AFC90 ff7 func_004AFC90 */
void func_004AFC90(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE1A14) {
        local_E4o = 10;
        local_4i = (S_00428FFC_mC *)D_007FEAD0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT3/H_JUMP", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE1A14, local_18e);
    }
}

/* @draft 0x004AFD20 ff7 func_004AFD20 */
void func_004AFD20(int arg0, int arg1, S_004AFD20_10 *arg2)
{
    S_004AFD20_mC *local_Cb;
    float local_8;
    S_004AFD20_m4 *local_4i;

    local_8 = (float)D_00AE1A10 / 20.0f;
    local_Cb = (S_004AFD20_mC *)(D_00AE1A08 + arg0 * 8);
    local_4i = (S_004AFD20_m4 *)(D_00AE1A0C + arg0 * 8);
    arg2->f00 = (float)local_Cb->f00 + (float)(local_4i->f00 - local_Cb->f00) * local_8;
    arg2->f04 = (float)local_Cb->f02 + (float)(local_4i->f02 - local_Cb->f02) * local_8;
    arg2->f08 = (float)local_Cb->f04 + (float)(local_4i->f04 - local_Cb->f04) * local_8;
}

/* @draft 0x004AFDDD ff7 func_004AFDDD */
int func_004AFDDD(int arg0, int arg1)
{
    P_00824EA0 *local_4i;

    func_004AFC90();
    D_00AE1A10 = 0;
    local_4i = func_00688905(5, D_00AE1A14);
    D_00AE1A08 = (int)D_007FDC90;
    D_00AE1A0C = (int)D_007FE020;
    if (local_4i) {
        func_006735AA((int)func_004AFD20, local_4i->f04);
    }
    local_4i = func_00688905(6, D_00AE1A14);
    D_00AE1A08 = (int)D_007FE3B0;
    D_00AE1A0C = (int)D_007FE740;
    if (local_4i) {
        func_006735AA((int)func_004AFD20, local_4i->f04);
    }
    func_004AFE88(arg0, arg1);
    return 0;
}

/* @draft 0x004AFE88 ff7 func_004AFE88 */
void func_004AFE88(int arg0, int arg1)
{
    S_004AFE88_m4 *local_4i;

    D_00AE1A04 = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)D_00AE19F8);
    local_4i = (S_004AFE88_m4 *)(func_005BEBC0((int)func_004AFFC0) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1E = arg1;
    func_004AFED7();
}

/* @draft 0x004AFED7 ff7 func_004AFED7 */
void func_004AFED7(void)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    for (local_Cb = 0; local_Cb < 176; local_Cb++) {
        local_8 = rand() % 200;
        local_4i = rand() % 0x1000;
        D_00AE1478[local_Cb].f04 = 0;
        D_00AE1478[local_Cb].f02 = 0;
        D_00AE1478[local_Cb].f00 = 0;
        D_00AE0EE8[local_Cb].f00 = func_00661FBD(local_4i) * local_8 >> 12;
        D_00AE0EE8[local_Cb].f04 = func_00661FF8(local_4i) * local_8 >> 12;
        D_00AE0EE8[local_Cb].f02 = -rand() % 100 - 100;
    }
}

/* @draft 0x004AFFC0 ff7 func_004AFFC0 */
void func_004AFFC0(void)
{
    int unused_34d[3];
    S_004AFFC0_m28 *local_28i;
    int unused_24a[2];
    s16 local_1Ch;
    s16 local_18b;
    int unused_14[2];
    S_004AFFC0_mC *local_Ci;
    s16 local_8h[2];
    s16 local_4i;

    local_Ci = (S_004AFFC0_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    func_005D2D70(local_Ci->f1E, D_00BD2828[local_Ci->f1E].f2B, (P_00BADF18 *)(int)local_8h);
    D_00AE1470 = local_8h[0] - D_00AE1468;
    D_00AE1472 = local_8h[1] - D_00AE146A;
    D_00AE1474 = local_4i - D_00AE146C;
    D_00AE1468 = local_8h[0];
    D_00AE146A = local_8h[1];
    D_00AE146C = local_4i;
    if (!local_Ci->f02) {
        func_0073BEB3(48, 0);
        func_0073BEB3(212, 0);
        func_0073BEB3(152, 0);
        func_0073BEB3(250, 0);
    }
    if (local_Ci->f02 == 28) {
        func_00430CA2(48, local_Ci->f1E, 0);
    }
    if (local_Ci->f02 == 54) {
        local_28i = (S_004AFFC0_m28 *)(func_005BEBC0((int)func_004B1618) * 32 + (int)&D_00BECDC8[0].f00);
        local_28i->f1E = local_Ci->f1E;
        func_00430CA2(212, local_Ci->f1E, 0);
    }
    if (local_Ci->f02 == 60) {
        func_005D2D70(local_Ci->f1E, D_00BD2828[local_Ci->f1E].f2B, (P_00BADF18 *)((int)local_Ci + 4));
        local_Ci->f06 = 0;
        local_28i = (S_004AFFC0_m28 *)(func_005BEBC0((int)func_004B075C) * 32 + (int)&D_00BECDC8[0].f00);
        local_28i->f04 = local_Ci->f04;
        local_28i->f06 = local_Ci->f06;
        local_28i->f08 = local_Ci->f08;
        local_28i->f1A = 0;
        local_28i = (S_004AFFC0_m28 *)(func_005BEBC0((int)func_004B057B) * 32 + (int)&D_00BECDC8[0].f00);
        local_28i->f04 = local_Ci->f04;
        local_28i->f06 = local_Ci->f06;
        local_28i->f08 = local_Ci->f08;
        for (local_1Ch = 0; local_1Ch < 8; local_1Ch++) {
            local_28i = (S_004AFFC0_m28 *)(func_005BEBC0((int)func_004B089D) * 32 + (int)&D_00BECDC8[0].f00);
            local_28i->f04 = local_Ci->f04;
            local_28i->f06 = local_Ci->f06;
            local_28i->f08 = local_Ci->f08;
            local_28i->f0C = local_1Ch / 4 * 256 + 512;
            local_28i->f0E = local_1Ch * 0x400;
            local_28i->f14 = 256;
            local_28i->f18 = 1000;
            local_28i->f1A = local_1Ch / 4 * 2 + (-1);
        }
        local_28i = (S_004AFFC0_m28 *)(func_005BEBC0((int)func_004B0A56) * 32 + (int)&D_00BECDC8[0].f00);
        local_28i->f04 = local_Ci->f04;
        local_28i->f06 = local_Ci->f06;
        local_28i->f08 = local_Ci->f08;
        func_00430CA2(152, local_Ci->f1E, 0);
    }
    if (local_Ci->f02 >= 60 && (local_Ci->f02 < 66 && !(local_Ci->f02 % 2))) {
        local_28i = (S_004AFFC0_m28 *)(func_005BEBC0((int)func_004B075C) * 32 + (int)&D_00BECDC8[0].f00);
        local_28i->f04 = local_Ci->f04;
        local_28i->f06 = local_Ci->f06;
        local_28i->f08 = local_Ci->f08;
        local_28i->f06 += D_007FEC68[(local_Ci->f02 - 60) / 2];
        local_28i->f1A = 1;
    }
    if (local_Ci->f02 >= 60 && local_Ci->f02 < 80) {
        for (local_1Ch = 0; local_1Ch < 3; local_1Ch++) {
            local_18b = rand() % 0x1000;
            local_28i = (S_004AFFC0_m28 *)(func_005BEBC0((int)func_004B064C) * 32 + (int)&D_00BECDC8[0].f00);
            local_28i->f04 = local_Ci->f04;
            local_28i->f06 = local_Ci->f06;
            local_28i->f08 = local_Ci->f08;
            local_28i->f0C = func_00661FF8(local_18b) * 300 >> 12;
            local_28i->f10 = func_00661FBD(local_18b) * 300 >> 12;
            local_28i->f0E = -rand() % 100;
        }
    }
    if (local_Ci->f02 == 80) {
        for (local_1Ch = 0; local_1Ch < 10; local_1Ch++) {
            if (D_00AE1A04 & 1 << local_1Ch) {
                func_005C00C8(local_1Ch);
            }
        }
        func_00430CA2(250, local_Ci->f1E, 0);
    }
    local_Ci->f02++;
    if (local_Ci->f02 == 100) {
        local_Ci->f00 = 0xffff;
        func_0073BF7B(48, 15);
        func_0073BF7B(212, 15);
        func_0073BF7B(152, 15);
        func_0073BF7B(250, 15);
    }
}

/* @draft 0x004B057B ff7 func_004B057B */
void func_004B057B(void)
{
    S_004B057B_m4 *local_4i;

    local_4i = (S_004B057B_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FEB98 = func_00688985(9, D_00AE1A14);
    D_007FEB9C = func_00688945(9, D_00AE1A14);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_007FEBA4 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FEB98, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_007FEB98) {
        local_4i->f02++;
        if (local_4i->f02 == D_007FEB98->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B064C ff7 func_004B064C */
void func_004B064C(void)
{
    S_004B064C_m4 *local_4i;

    local_4i = (S_004B064C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FEBA8 = func_00688985(8, D_00AE1A14);
    D_007FEBAC = func_00688945(8, D_00AE1A14);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_007FEBB4 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FEBA8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_007FEBA8) {
            local_4i->f02++;
            if (local_4i->f02 == D_007FEBA8->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x004B075C ff7 func_004B075C */
void func_004B075C(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004B075C_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004B075C_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0066239E((P_00B3F1F0 *)D_00AE1A18, (S_00663133_8 *)(int)local_54j);
    local_8h = local_34e->f02 * 0x4b0;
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
    D_007FEBC2 = local_34e->f02 * 200;
    D_007FEBB8 = func_00688905(D_007FEBC8[local_34e->f1A], D_00AE1A14);
    D_00AE1A00 = func_005D1B14((S_005D1B14_8 *)&D_007FEBB8, D_00BD27D8 + 112, 12, D_00AE1A00);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B089D ff7 func_004B089D */
void func_004B089D(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_004B089D_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_004B089D_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FEBD0 = func_00688905(1, D_00AE1A14);
    D_007FEBDA = local_24o->f02 < 20 ? 0 : (local_24o->f02 - 20) * 200;
    local_4Cj[0] = local_24o->f0C + (func_00661FF8(local_24o->f02 * 512) * 64 >> 12) * local_24o->f1A;
    local_4Cj[1] = local_24o->f0E;
    local_48e = 0;
    func_00662598((P_009E5084 *)(int)local_4Cj, (S_005D2B8F_C *)(int)local_44c);
    D_007FEBE4 = local_24o->f18;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)D_007FEBE0);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_00AE1A00 = func_005D1B14((S_005D1B14_8 *)&D_007FEBD0, D_00BD27D8 + 112, 12, D_00AE1A00);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 < 20) {
            local_24o->f18 += 120;
        }
        local_24o->f0E += local_24o->f14;
        local_24o->f02++;
        if (local_24o->f02 == 40) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B0A56 ff7 func_004B0A56 */
void func_004B0A56(void)
{
    int unused_90o[9];
    int local_6Ck[4];
    int local_5Ci[2];
    int local_54d[2];
    S_004B0A56_m4C *local_4C;
    int unused_48j[2];
    S_004B0A56_m40 *local_40o;
    int local_3Cp[15];

    local_40o = (S_004B0A56_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_00AE1A38, (S_005D2B8F_C *)(int)local_6Ck);
    D_00AE1A30 = local_40o->f02 * 200 + 0x2000;
    D_00AE1A2C = D_00AE1A30;
    D_00AE1A28 = D_00AE1A2C;
    func_00662E50((S_005D2B8F_C *)(int)local_6Ck, (P_00A97BB4 *)&D_00AE1A28);
    *(int *)((char *)local_5Ci + 2) = local_40o->f04;
    *(int *)((char *)local_5Ci + 6) = local_40o->f06;
    *(int *)((char *)local_54d + 2) = local_40o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_6Ck, (S_00660E0B_8 *)(int)local_3Cp);
    func_00663133((S_00663133_8 *)(int)local_3Cp);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cp);
    func_00662E1F(0, 0, 0);
    D_007FEC20 = func_00688905(5, D_00AE1A14);
    D_00AE1A00 = func_005D1B14((S_005D1B14_8 *)&D_007FEC20, D_00BD27D8 + 112, 12, D_00AE1A00);
    D_007FEC20 = func_00688905(6, D_00AE1A14);
    D_00AE1A00 = func_005D1B14((S_005D1B14_8 *)&D_007FEC20, D_00BD27D8 + 112, 12, D_00AE1A00);
    D_007FEC20 = func_00688905(2, D_00AE1A14);
    D_00AE1A00 = func_005D1B14((S_005D1B14_8 *)&D_007FEC20, D_00BD27D8 + 112, 12, D_00AE1A00);
    if (D_00DB2454) {
        return;
    }
    D_00AE1A10 = local_40o->f02 + 1;
    D_007FEC20 = func_00688905(5, D_00AE1A14);
    D_00AE1A08 = (int)D_007FDC90;
    D_00AE1A0C = (int)D_007FE020;
    if (D_007FEC20) {
        func_006735AA((int)func_004AFD20, D_007FEC20->f04);
    }
    D_007FEC20 = func_00688905(6, D_00AE1A14);
    D_00AE1A08 = (int)D_007FE3B0;
    D_00AE1A0C = (int)D_007FE740;
    if (D_007FEC20) {
        func_006735AA((int)func_004AFD20, D_007FEC20->f04);
    }
    local_40o->f02++;
    if (local_40o->f02 == 20) {
        local_4C = (S_004B0A56_m4C *)(func_005BEBC0((int)func_004B0D03) * 32 + (int)&D_00BECDC8[0].f00);
        local_4C->f04 = local_40o->f04;
        local_4C->f06 = local_40o->f06;
        local_4C->f08 = local_40o->f08;
        func_00430CA2(152, local_40o->f1E, 0);
        local_40o->f00 = 0xffff;
    }
}

/* @draft 0x004B0D03 ff7 func_004B0D03 */
void func_004B0D03(void)
{
    int local_64[8];
    int local_44f[4];
    int local_34e[2];
    int local_2Cc[2];
    S_004B0D03_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_004B0D03_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FEBF0 = func_00688905(7, D_00AE1A14);
    func_00662598((P_009E5084 *)D_00AE1A20, (S_005D2B8F_C *)(int)local_44f);
    func_00662E50((S_005D2B8F_C *)(int)local_44f, (P_00A97BB4 *)D_007FEC10);
    *(int *)((char *)local_34e + 2) = local_24o->f04;
    *(int *)((char *)local_34e + 6) = local_24o->f06;
    *(int *)((char *)local_2Cc + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44f, (S_00660E0B_8 *)(int)local_20m);
    func_00662598((P_009E5084 *)D_00AE1A20, (S_005D2B8F_C *)(int)local_64);
    func_0066206B(local_24o->f02 * 256, (S_005D2B8F_C *)(int)local_64);
    func_00662E1F(0, 0, 0);
    D_007FEBFA = 128 - local_24o->f02 * 6;
    D_00AE1A00 = func_004B0E41((S_004B0E41_8 *)D_007FEC00, D_00BD27D8 + 112, 12, (int)D_00AE1A00, (S_004B0E41_18 *)&D_00AE1478[0].f00, (S_005D2B8F_C *)(int)local_20m, (S_005D2B8F_C *)(int)local_64);
    if (D_00DB2454) {
    } else {
        func_004B1527();
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B0E41 ff7 func_004B0E41 */
S_0044246C_m50 *func_004B0E41(S_004B0E41_8 *arg0, int arg1, int arg2, int arg3, S_004B0E41_18 *arg4, S_005D2B8F_C *arg5, S_005D2B8F_C *arg6)
{
    int local_4Cl;
    S_00663133_8 *local_48j;
    int unused_44c;
    S_004B0E41_m40 *local_40i;
    int local_3Ci;
    P_00A9D7E0 *local_38f;
    S_004B0E41_m34 *local_34;
    s16 local_30e;
    int local_2Ch[2];
    S_004B0E41_m40 *local_24b;
    int unused_20m;
    int local_1Cc;
    S_004B0E41_m18 *local_18a;
    int local_14n;
    s16 local_10o;
    S_004B0E41_mC *local_Ck;
    int unused_8l;
    S_004B0E41_m4 *local_4i;

    local_38f = (P_00A9D7E0 *)func_00660AC0(192);
    local_48j = (S_00663133_8 *)((int)local_38f + 40);
    local_14n = (int)arg0->f00 + 4;
    local_34 = (S_004B0E41_m34 *)(local_14n + *arg0->f00);
    local_40i = (S_004B0E41_m40 *)func_00666D07();
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 2;
    local_10o = local_34->f00 & 0x19f | arg0->f0C;
    *(int *)&local_34 += 2;
    local_4i = (S_004B0E41_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_004B0E41_mC *)(local_14n + local_34->f02);
    local_18a = (S_004B0E41_m18 *)(local_14n + local_34->f04);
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
        local_4i = (S_004B0E41_m4 *)(local_14n + local_34->f10);
        local_Ck = (S_004B0E41_mC *)(local_14n + local_34->f12);
        local_18a = (S_004B0E41_m18 *)(local_14n + local_34->f14);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_40i->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_4Cl);
            local_40i->f0C = local_34->f08;
            local_40i->f14 = local_34->f0C;
            local_40i->f1C = local_34->f0E;
            local_40i->f16 = local_10o;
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
    local_4i = (S_004B0E41_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_004B0E41_mC *)(local_14n + local_34->f02);
    local_18a = (S_004B0E41_m18 *)(local_14n + local_34->f04);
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
        local_4i = (S_004B0E41_m4 *)(local_14n + local_34->f14);
        local_Ck = (S_004B0E41_mC *)(local_14n + local_34->f16);
        local_18a = (S_004B0E41_m18 *)(local_14n + local_34->f18);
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

/* @draft 0x004B1527 ff7 func_004B1527 */
void func_004B1527(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 176; local_4i++) {
        D_00AE1478[local_4i].f00 += D_00AE0EE8[local_4i].f00;
        D_00AE1478[local_4i].f02 += D_00AE0EE8[local_4i].f02;
        D_00AE1478[local_4i].f04 += D_00AE0EE8[local_4i].f04;
        D_00AE0EE8[local_4i].f02 += 20;
        if (D_00AE1478[local_4i].f02 > 0) {
            D_00AE1478[local_4i].f02 = 0;
            D_00AE0EE8[local_4i].f02 = -D_00AE0EE8[local_4i].f02;
        }
    }
}

/* @draft 0x004B1618 ff7 func_004B1618 */
void func_004B1618(void)
{
    int unused_6Cf[2];
    int local_64e[4];
    int local_54c[2];
    int local_4C[2];
    S_004B1618_m44 *local_44p;
    int local_40o[8];
    int local_20m[8];

    local_44p = (S_004B1618_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FEC58 = func_00688905(0, D_00AE1A14);
    func_005D2D70(local_44p->f1E, D_00BD2828[local_44p->f1E].f32, (P_00BADF18 *)((int)local_44p + 4));
    func_005D2B8F((P_00A76A1C *)&D_00AE1470, (S_005D2B8F_C *)(int)local_20m);
    func_00662598((P_009E5084 *)D_007FEC50, (S_005D2B8F_C *)(int)local_64e);
    func_00661AF5((S_005D2B8F_C *)(int)local_20m, (S_005D2B8F_C *)(int)local_64e, (S_00663133_8 *)(int)local_64e);
    func_00662E50((S_005D2B8F_C *)(int)local_64e, (P_00A97BB4 *)D_007FEC40);
    *(int *)((char *)local_54c + 2) = local_44p->f04;
    *(int *)((char *)local_54c + 6) = local_44p->f06;
    *(int *)((char *)local_4C + 2) = local_44p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64e, (S_00660E0B_8 *)(int)local_40o);
    func_00663133((S_00663133_8 *)(int)local_40o);
    func_006631C7((S_00660E0B_8 *)(int)local_40o);
    func_00662E1F(0, 0, 0);
    D_00AE1A00 = func_005D1B14((S_005D1B14_8 *)&D_007FEC58, D_00BD27D8 + 112, 12, D_00AE1A00);
    if (D_00DB2454) {
    } else {
        local_44p->f02++;
        if (local_44p->f02 == 6) {
            local_44p->f00 = 0xffff;
        }
    }
}
