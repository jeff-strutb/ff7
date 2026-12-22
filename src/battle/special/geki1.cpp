#include "game.h"

/* @draft 0x0053B220 ff7 func_0053B220 */
void func_0053B220(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B56784) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_008996C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/GEKI1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B56784, local_18e);
    }
}

/* @draft 0x0053B2B0 ff7 func_0053B2B0 */
void func_0053B2B0(int arg0, int arg1)
{
    func_0053B220();
    func_0053B2CA(arg0, arg1);
}

/* @draft 0x0053B2CA ff7 func_0053B2CA */
void func_0053B2CA(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_0053B303);
    func_00736F40(40, 64, 371, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x0053B303 ff7 func_0053B303 */
void func_0053B303(int arg0, int arg1)
{
    S_0053B303_m4 *local_4i;

    local_4i = (S_0053B303_m4 *)(func_005BEBC0((int)func_0053B377) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)&D_00B56778);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0053B377 ff7 func_0053B377 */
void func_0053B377(void)
{
    int unused_48c[13];
    S_0053B377_m14 *local_14g;
    int unused_10o;
    s16 local_Cg;
    s16 local_8g;
    S_0053B377_m4 *local_4i;

    local_4i = (S_0053B377_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_14g = (S_0053B377_m14 *)(func_005BEBC0((int)func_0053BABE) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = D_00B56778;
            local_14g->f06 = 0;
            local_14g->f08 = D_00B5677C;
            local_14g->f0C = (local_4i->f0C - D_00B56778) / 10;
            local_14g->f10 = (local_4i->f10 - D_00B5677C) / 10;
            local_14g->f0E = 0;
        }
        if (local_4i->f02 == 10) {
            for (local_Cg = 0; local_Cg < 8; local_Cg++) {
                local_14g = (S_0053B377_m14 *)(func_005BEBC0((int)func_0053B82A) * 32 + (int)&D_00BECDC8[0].f00);
                local_14g->f04 = local_4i->f0C + rand() % 400 + (-200);
                local_14g->f08 = local_4i->f10 + rand() % 400 + (-200);
                local_14g->f06 = 0;
                local_8g = rand() % 0x1000;
                local_14g->f0C = func_00661FBD(local_8g) * 100 >> 12;
                local_14g->f10 = func_00661FF8(local_8g) * 100 >> 12;
                local_14g->f0E = -rand() % 200 - 100;
                local_14g->f16 = rand() % 20;
            }
            func_00736F40(41, 64, 20, 0, 0, 0, 0, 0, 0);
        }
        if (local_4i->f02 > 6 && local_4i->f02 < 14) {
            local_14g = (S_0053B377_m14 *)(func_005BED02((int)func_0053B712) * 32 + (int)&D_00BEDA50[0].f00);
            local_14g->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
            local_14g->f06 = local_4i->f0E + rand() % 0x4b0 + (-600);
            local_14g->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
            local_14g->f16 = 0;
            local_14g = (S_0053B377_m14 *)(func_005BED02((int)func_0053B712) * 32 + (int)&D_00BEDA50[0].f00);
            local_14g->f04 = local_4i->f0C + rand() % 0x640 + (-800);
            local_14g->f06 = local_4i->f0E + rand() % 0x640 + (-800);
            local_14g->f08 = local_4i->f10 + rand() % 0x640 + (-800);
            local_14g->f16 = 1;
            D_00BEC852 += 32 - local_4i->f02 % 2 * 64;
        }
        if (local_4i->f02 == 12) {
            func_005C00C8(local_4i->f1C);
        }
        local_4i->f02++;
        if (local_4i->f02 == 35) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053B712 ff7 func_0053B712 */
void func_0053B712(void)
{
    int local_Cb;
    int local_8;
    S_0053B712_m4 *local_4i;

    local_4i = (S_0053B712_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_Cb = 1;
    local_8 = 2;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_00899730 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B56784);
    if (local_4i->f16 != 1) {
        D_00899734 = func_00688945(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B56784);
    } else {
        D_00899734 = func_00428470(3, D_0099F688);
    }
    D_0089973C = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00899730, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_00899730) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00899730->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053B82A ff7 func_0053B82A */
void func_0053B82A(void)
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
    S_0053B82A_m4 *local_4i;

    local_4i = (S_0053B82A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899750 = func_00688985(3, D_00B56784);
    D_00899754 = func_00688945(3, D_00B56784);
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
    local_1Cd[0] = local_4i->f16 < 4 ? 0x1400 : 0x2000;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_0089975C = local_4i->f16;
    D_0089975B = local_30g - 8 ? 46 : 44;
    D_0089975A = local_30g * 16;
    D_00899759 = D_0089975A;
    D_00899758 = D_00899759;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00899750, D_00BD27D8 + 112, 12, D_00BEC990);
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

/* @draft 0x0053BABE ff7 func_0053BABE */
void func_0053BABE(void)
{
    S_0053BABE_mC *local_Cb;
    s16 local_8;
    S_0053BABE_m4 *local_4i;

    local_4i = (S_0053BABE_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_Cb = (S_0053BABE_mC *)(func_005BEBC0((int)func_0053BD87) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f0C = local_4i->f04;
        local_Cb->f10 = local_4i->f08;
        local_Cb->f0E = 0;
        local_Cb->f16 = local_4i->f02;
        local_4i->f04 += local_4i->f0C;
        local_4i->f08 += local_4i->f10;
        local_Cb = (S_0053BABE_mC *)(func_005BEBC0((int)func_0053B82A) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f04 = local_4i->f04;
        local_Cb->f08 = local_4i->f08;
        local_Cb->f06 = 0;
        local_8 = rand() % 0x1000;
        local_Cb->f0C = func_00661FBD(local_8) * 100 >> 12;
        local_Cb->f10 = func_00661FF8(local_8) * 100 >> 12;
        local_Cb->f0E = -rand() % 200 - 100;
        local_Cb->f16 = rand() % 16 + 4;
        local_Cb = (S_0053BABE_mC *)(func_005BEBC0((int)func_0053BCB4) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f04 = local_4i->f04 + rand() % 600 + (-300);
        local_Cb->f08 = local_4i->f08 + rand() % 600 + (-300);
        local_Cb->f06 = 0;
        local_4i->f02++;
        if (local_4i->f02 == 12) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053BCB4 ff7 func_0053BCB4 */
void func_0053BCB4(void)
{
    int unused_8d;
    S_0053BCB4_m4 *local_4i;

    local_4i = (S_0053BCB4_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899740 = func_00688985(4, D_00B56784);
    D_00899744 = func_00688945(4, D_00B56784);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089974C = local_4i->f02;
    D_00B56780 = func_005D1F6B((S_005D1F6B_8 *)&D_00899740, D_00BD27D8 + 112, 12, D_00B56780);
    if (!D_00DB2454 && D_00899740) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00899740->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053BD87 ff7 func_0053BD87 */
void func_0053BD87(void)
{
    int local_80j[4];
    int local_70[2];
    int local_68h[2];
    s16 local_60f[2];
    s16 local_5Cf;
    S_0053BD87_m58 *local_58d;
    int local_54b[8];
    int local_34p[9];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_58d = (S_0053BD87_m58 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899768 = func_00688905(0, D_00B56784);
    local_60f[0] = local_58d->f0C - D_00B56778;
    local_60f[1] = 0;
    local_5Cf = local_58d->f10 - D_00B5677C;
    func_005D2B8F((P_00A76A1C *)(int)local_60f, (S_005D2B8F_C *)(int)local_54b);
    func_00662598((P_009E5084 *)D_00899760, (S_005D2B8F_C *)(int)local_80j);
    func_00661AF5((S_005D2B8F_C *)(int)local_54b, (S_005D2B8F_C *)(int)local_80j, (S_00663133_8 *)(int)local_80j);
    local_8h = local_58d->f16 * 384 + 0xe00;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_80j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_70 + 2) = local_58d->f0C;
    *(int *)((char *)local_70 + 6) = 0;
    *(int *)((char *)local_68h + 2) = local_58d->f10;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_80j, (S_00660E0B_8 *)(int)local_34p);
    func_00663133((S_00663133_8 *)(int)local_34p);
    func_006631C7((S_00660E0B_8 *)(int)local_34p);
    D_00899772 = 96 - local_58d->f02 * 24;
    D_00B56780 = func_005D1B14((S_005D1B14_8 *)&D_00899768, D_00BD27D8 + 112, 12, D_00B56780);
    if (D_00DB2454) {
    } else {
        local_58d->f02++;
        if (local_58d->f02 == 4) {
            local_58d->f00 = 0xffff;
        }
    }
}
