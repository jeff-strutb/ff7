#include "game.h"

/* @draft 0x004E0DB0 ff7 func_004E0DB0 */
void func_004E0DB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B36664) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008269B8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SHIELD", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B36664, local_18e);
    }
}

/* @draft 0x004E0E40 ff7 func_004E0E40 */
void func_004E0E40(int arg0, int arg1)
{
    D_00B36660 = 6;
    D_00B36668 = 1;
    func_004E0E85(arg0, arg1);
}

/* @draft 0x004E0E67 ff7 func_004E0E67 */
void func_004E0E67(int arg0, int arg1)
{
    D_00B36660 = 6;
    func_004E0E85(arg0, arg1);
}

/* @draft 0x004E0E85 ff7 func_004E0E85 */
void func_004E0E85(int arg0, int arg1)
{
    func_004E0DB0();
    func_005BFCAE(arg0, arg1, 4, (int)func_004E0EBA);
    func_00430CA2(322, arg1, 0);
}

/* @draft 0x004E0EBA ff7 func_004E0EBA */
void func_004E0EBA(int arg0, s16 arg1)
{
    S_004E0EBA_m4 *local_4i;

    local_4i = (S_004E0EBA_m4 *)(func_005BEBC0((int)func_004E0F17) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1E = arg1;
    local_4i->f1C = arg0;
}

/* @draft 0x004E0F17 ff7 func_004E0F17 */
void func_004E0F17(void)
{
    int unused_38b[11];
    S_004E0F17_mC *local_Cd;
    int unused_8h;
    S_004E0F17_m4 *local_4i;

    local_4i = (S_004E0F17_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_Cd = (S_004E0F17_mC *)(func_005BEBC0((int)func_004E1233) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_4i->f1E, D_00BD2828[local_4i->f1E].f31, (P_00BADF18 *)((int)local_Cd + 4));
            local_Cd->f0C = (local_4i->f0C - local_Cd->f04) / D_00B36660;
            local_Cd->f0E = (local_4i->f0E - local_Cd->f06) / D_00B36660;
            local_Cd->f10 = (local_4i->f10 - local_Cd->f08) / D_00B36660;
            local_Cd->f16 = 0;
            func_00438BC5((int)local_Cd + 4, 39, 0);
            if (D_00B36668 == 1) {
                local_Cd = (S_004E0F17_mC *)(func_005BEBC0((int)func_004E1233) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_4i->f1E, D_00BD2828[local_4i->f1E].f32, (P_00BADF18 *)((int)local_Cd + 4));
                local_Cd->f0C = (local_4i->f0C - local_Cd->f04) / D_00B36660;
                local_Cd->f0E = (local_4i->f0E - local_Cd->f06) / D_00B36660;
                local_Cd->f10 = (local_4i->f10 - local_Cd->f08) / D_00B36660;
                local_Cd->f16 = 1;
                func_00438BC5((int)local_Cd + 4, 39, 0);
            }
        }
        if (local_4i->f02 == D_00B36660) {
            func_005BEBC0((int)func_004E1170);
            func_00438B54(local_4i->f1C, 70, 0x1000);
            func_005C00C8(local_4i->f1C);
            func_00430CA2(20, local_4i->f1C, 0);
        }
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004E1170 ff7 func_004E1170 */
void func_004E1170(void)
{
    S_004E1170_m4 *local_4i;

    local_4i = (S_004E1170_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(0, D_00826A08 * 16, D_00826A08 * 16);
    if (D_00DB2454) {
    } else {
        D_00BEC852 += (4 - local_4i->f02) * 20 * (1 - local_4i->f02 % 2 * 2);
        D_00826A08 -= 2;
        local_4i->f02++;
        if (local_4i->f02 == 4) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004E1233 ff7 func_004E1233 */
void func_004E1233(void)
{
    S_004E1233_m8 *local_8a;
    S_004E1233_m4 *local_4i;

    local_4i = (S_004E1233_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_8a = (S_004E1233_m8 *)(func_005BEBC0((int)func_004E1349) * 32 + (int)&D_00BECDC8[0].f00);
        local_8a->f04 = local_4i->f04;
        local_8a->f06 = local_4i->f06;
        local_8a->f08 = local_4i->f08;
        local_8a->f0C = local_4i->f0C;
        local_8a->f0E = local_4i->f0E;
        local_8a->f10 = local_4i->f10;
        local_8a->f16 = local_4i->f16;
        local_4i->f02++;
        if (local_4i->f02 == D_00B36660) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004E1349 ff7 func_004E1349 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_004E1349(void)
{
    int local_7Cm[4];
    int local_6Cj[2];
    int local_64e[2];
    int unused_5C[2];
    S_004E1349_m54 *local_54d;
    int local_50a[8];
    int local_30p[8];
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_54d = (S_004E1349_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10a = 0x1000;
    local_Cj = 0x1000;
    local_8h = 0x1000;
    memset((char *)(int)&local_4i, 0, 4);
    func_005D2B8F((P_00A76A1C *)((int)local_54d + 12), (S_005D2B8F_C *)(int)local_50a);
    func_00662598((P_009E5084 *)D_00826A10, (S_005D2B8F_C *)(int)local_7Cm);
    func_00661AF5((S_005D2B8F_C *)(int)local_50a, (S_005D2B8F_C *)(int)local_7Cm, (S_00663133_8 *)(int)local_7Cm);
    func_00662E50((S_005D2B8F_C *)(int)local_7Cm, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_6Cj + 2) = local_54d->f04;
    *(int *)((char *)local_6Cj + 6) = local_54d->f06;
    *(int *)((char *)local_64e + 2) = local_54d->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_7Cm, (S_00660E0B_8 *)(int)local_30p);
    func_00663133((S_00663133_8 *)(int)local_30p);
    func_006631C7((S_00660E0B_8 *)(int)local_30p);
    func_00662E1F(0, 0, 0);
    D_00826A1C = 128;
    D_00826A1C |= local_54d->f02 ? 8 : 0;
    D_00826A22 = local_54d->f02 * 768;
    D_00826A18 = func_00688905(D_00826A28[local_54d->f16 + (local_54d->f02 ? 0 : 2)], D_00B36664);
    D_00B3665C = func_005D1B14((S_005D1B14_8 *)&D_00826A18, D_00BD27D8 + 112, 12, D_00B3665C);
    if (D_00DB2454) {
    } else {
        local_54d->f02++;
        if (local_54d->f02 == 4) {
            local_54d->f00 = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
