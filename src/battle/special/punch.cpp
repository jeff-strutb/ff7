#include "game.h"

/* @draft 0x0045B810 ff7 func_0045B810 */
void func_0045B810(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A2AFBC) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_007D9610;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/PUNCH", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A2AFBC, local_18e);
    }
}

/* @draft 0x0045B8A0 ff7 func_0045B8A0 */
void func_0045B8A0(int arg0, int arg1)
{
    D_00A2AFB8 = 6;
    D_00A2AFC0 = 1;
    func_0045B810();
    D_007D9660 = 8;
    func_0045B90A(arg0, arg1);
}

/* @draft 0x0045B8D5 ff7 func_0045B8D5 */
void func_0045B8D5(int arg0, int arg1)
{
    D_00A2AFC0 = 0;
    D_007D9660 = 8;
    D_00A2AFB8 = 6;
    func_0045B90A(arg0, arg1);
    func_0045B810();
}

/* @draft 0x0045B90A ff7 func_0045B90A */
void func_0045B90A(int arg0, int arg1)
{
    func_0045B810();
    func_005BFCAE(arg0, arg1, 4, (int)func_0045B93F);
    func_00430CA2(355, arg1, 0);
}

/* @draft 0x0045B93F ff7 func_0045B93F */
void func_0045B93F(int arg0, s16 arg1)
{
    S_0045B93F_m4 *local_4i;

    local_4i = (S_0045B93F_m4 *)(func_005BEBC0((int)func_0045B99C) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1E = arg1;
    local_4i->f1C = arg0;
}

/* @draft 0x0045B99C ff7 func_0045B99C */
void func_0045B99C(void)
{
    int unused_38b[11];
    S_0045B99C_mC *local_Cd;
    int unused_8h;
    S_0045B99C_m4 *local_4i;

    local_4i = (S_0045B99C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_Cd = (S_0045B99C_mC *)(func_005BEBC0((int)func_0045BCB2) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_4i->f1E, D_00BD2828[local_4i->f1E].f31, (P_00BADF18 *)((int)local_Cd + 4));
            local_Cd->f0C = (local_4i->f0C - local_Cd->f04) / D_00A2AFB8;
            local_Cd->f0E = (local_4i->f0E - local_Cd->f06) / D_00A2AFB8;
            local_Cd->f10 = (local_4i->f10 - local_Cd->f08) / D_00A2AFB8;
            local_Cd->f16 = 0;
            func_00438BC5((int)local_Cd + 4, 39, 0);
            if (D_00A2AFC0 == 1) {
                local_Cd = (S_0045B99C_mC *)(func_005BEBC0((int)func_0045BCB2) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_4i->f1E, D_00BD2828[local_4i->f1E].f32, (P_00BADF18 *)((int)local_Cd + 4));
                local_Cd->f0C = (local_4i->f0C - local_Cd->f04) / D_00A2AFB8;
                local_Cd->f0E = (local_4i->f0E - local_Cd->f06) / D_00A2AFB8;
                local_Cd->f10 = (local_4i->f10 - local_Cd->f08) / D_00A2AFB8;
                local_Cd->f16 = 1;
                func_00438BC5((int)local_Cd + 4, 39, 0);
            }
        }
        if (local_4i->f02 == D_00A2AFB8) {
            func_005BEBC0((int)func_0045BBF5);
            func_00438B54(local_4i->f1C, 58, 0x1000);
            func_005C00C8(local_4i->f1C);
            func_00430CA2(20, local_4i->f1C, 0);
        }
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0045BBF5 ff7 func_0045BBF5 */
void func_0045BBF5(void)
{
    S_0045BBF5_m4 *local_4i;

    local_4i = (S_0045BBF5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_007D9660 * 16, 0, 0);
    if (D_00DB2454) {
    } else {
        D_00BEC852 += (4 - local_4i->f02) * 20 * (1 - local_4i->f02 % 2 * 2);
        D_007D9660 -= 2;
        local_4i->f02++;
        if (local_4i->f02 == 4) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0045BCB2 ff7 func_0045BCB2 */
void func_0045BCB2(void)
{
    S_0045BCB2_m8 *local_8a;
    S_0045BCB2_m4 *local_4i;

    local_4i = (S_0045BCB2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_8a = (S_0045BCB2_m8 *)(func_005BEBC0((int)func_0045BDC8) * 32 + (int)&D_00BECDC8[0].f00);
        local_8a->f04 = local_4i->f04;
        local_8a->f06 = local_4i->f06;
        local_8a->f08 = local_4i->f08;
        local_8a->f0C = local_4i->f0C;
        local_8a->f0E = local_4i->f0E;
        local_8a->f10 = local_4i->f10;
        local_8a->f16 = local_4i->f16;
        local_4i->f02++;
        if (local_4i->f02 == D_00A2AFB8) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0045BDC8 ff7 func_0045BDC8 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0045BDC8(void)
{
    int local_8Cl[4];
    int local_7Cj[2];
    int local_74h[2];
    int local_6Ch;
    int local_68f;
    int local_64c;
    int local_60d;
    int unused_5Cp[2];
    S_0045BDC8_m54 *local_54b;
    int local_50[8];
    int local_30a[8];
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_54b = (S_0045BDC8_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10n = 0x1000;
    local_Cj = 0x1000;
    local_8h = 0x1000;
    memset((char *)(int)&local_4i, 0, 4);
    local_6Ch = 0;
    local_68f = 1;
    local_64c = 2;
    local_60d = 3;
    func_005D2B8F((P_00A76A1C *)((int)local_54b + 12), (S_005D2B8F_C *)(int)local_50);
    func_00662598((P_009E5084 *)D_007D9668, (S_005D2B8F_C *)(int)local_8Cl);
    func_00661AF5((S_005D2B8F_C *)(int)local_50, (S_005D2B8F_C *)(int)local_8Cl, (S_00663133_8 *)(int)local_8Cl);
    func_00662E50((S_005D2B8F_C *)(int)local_8Cl, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_7Cj + 2) = local_54b->f04;
    *(int *)((char *)local_7Cj + 6) = local_54b->f06;
    *(int *)((char *)local_74h + 2) = local_54b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_8Cl, (S_00660E0B_8 *)(int)local_30a);
    func_00663133((S_00663133_8 *)(int)local_30a);
    func_006631C7((S_00660E0B_8 *)(int)local_30a);
    func_00662E1F(0, 0, 0);
    D_007D9674 = 128;
    D_007D9674 |= local_54b->f02 ? 8 : 0;
    D_007D967A = local_54b->f02 * 768;
    D_007D9670 = func_00688905(*(int *)((char *)&local_6Ch + (local_54b->f16 + (local_54b->f02 ? 0 : 2)) * 4), D_00A2AFBC);
    D_00A2AFB4 = func_005D1B14((S_005D1B14_8 *)&D_007D9670, D_00BD27D8 + 112, 12, D_00A2AFB4);
    if (D_00DB2454) {
    } else {
        local_54b->f02++;
        if (local_54b->f02 == 4) {
            local_54b->f00 = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
