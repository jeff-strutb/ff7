#include "game.h"

/* @draft 0x005367C0 ff7 func_005367C0 */
void func_005367C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B56680) {
        local_E4o = 13;
        local_4i = (S_00428FFC_mC *)D_00898B78;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KAEN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B56680, local_18e);
    }
}

/* @draft 0x00536850 ff7 func_00536850 */
void func_00536850(int arg0, int arg1)
{
    func_00536865(arg0, arg1);
}

/* @draft 0x00536865 ff7 func_00536865 */
void func_00536865(int arg0, int arg1)
{
    func_005367C0();
    func_005BFCAE(arg0, arg1, 4, (int)func_0053689A);
    func_00430CA2(355, arg1, 0);
}

/* @draft 0x0053689A ff7 func_0053689A */
void func_0053689A(int arg0, int arg1)
{
    S_0053689A_m4 *local_4i;

    local_4i = (S_0053689A_m4 *)(func_005BEBC0((int)func_00536910) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x00536910 ff7 func_00536910 */
void func_00536910(void)
{
    int unused_48c[13];
    S_00536910_m14 *local_14g;
    int unused_10o;
    s16 local_Cg;
    int unused_8n;
    S_00536910_m4 *local_4i;

    local_4i = (S_00536910_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_14g = (S_00536910_m14 *)(func_005BED02((int)func_00536C0E) * 32 + (int)&D_00BEDA50[0].f00);
            local_14g->f04 = local_4i->f04;
            local_14g->f06 = local_4i->f06;
            local_14g->f08 = local_4i->f08;
            local_14g->f16 = 2;
            local_14g = (S_00536910_m14 *)(func_005BEBC0((int)func_00536FD8) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = local_4i->f04;
            local_14g->f06 = local_4i->f06;
            local_14g->f08 = local_4i->f08;
            local_14g->f0C = (local_4i->f0C - local_4i->f04) / 8;
            local_14g->f0E = (local_4i->f0E - local_4i->f06) / 8;
            local_14g->f10 = (local_4i->f10 - local_4i->f08) / 8;
        }
        if (local_4i->f02 == 8) {
            for (local_Cg = 0; local_Cg < 8; local_Cg++) {
                local_14g = (S_00536910_m14 *)(func_005BEBC0((int)func_00536D44) * 32 + (int)&D_00BECDC8[0].f00);
                local_14g->f04 = local_4i->f0C + rand() % 400 + (-200);
                local_14g->f08 = local_4i->f10 + rand() % 400 + (-200);
                local_14g->f06 = 0;
                func_005D2F8C(-250, 100, (P_00BADF18 *)((int)local_14g + 12));
                local_14g->f16 = rand() % 20;
            }
            func_00430CA2(250, local_4i->f1C, 0);
        }
        if (local_4i->f02 > 11 && local_4i->f02 < 19) {
            local_14g = (S_00536910_m14 *)(func_005BED02((int)func_00536C0E) * 32 + (int)&D_00BEDA50[0].f00);
            local_14g->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
            local_14g->f06 = local_4i->f0E + rand() % 0x4b0 + (-600);
            local_14g->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
            local_14g->f16 = 1;
        }
        if (local_4i->f02 == 15) {
            func_005C00C8(local_4i->f1C);
        }
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00536C0E ff7 func_00536C0E */
void func_00536C0E(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_00536C0E_m4 *local_4i;

    local_4i = (S_00536C0E_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_10i = 9;
    local_Cd = 10;
    local_8e = 11;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f16 - 2 ? 0x3000 : 0x2000, 0);
    D_00898C80 = func_00688985(*(int *)((char *)&local_10i + local_4i->f16 * 4), D_00B56680);
    if (local_4i->f16 != 1) {
        D_00898C84 = func_00688945(*(int *)((char *)&local_10i + local_4i->f16 * 4), D_00B56680);
    } else {
        D_00898C84 = func_00428470(3, D_0099F688);
    }
    D_00898C8C = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00898C80, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_00898C80) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00898C80->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00536D44 ff7 func_00536D44 */
void func_00536D44(void)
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
    S_00536D44_m4 *local_4i;

    local_4i = (S_00536D44_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00898C90 = func_00688985(12, D_00B56680);
    D_00898C94 = func_00688945(12, D_00B56680);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cg + local_Cj * 2) = 0;
    }
    local_30g = local_4i->f02 < 12 ? 8 : 20 - local_4i->f02;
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
    D_00898C9C = local_4i->f16;
    D_00898C9B = local_30g - 8 ? 46 : 44;
    D_00898C9A = local_30g * 16;
    D_00898C99 = D_00898C9A;
    D_00898C98 = D_00898C99;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00898C90, D_00BD27D8 + 112, 12, D_00BEC990);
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
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00536FD8 ff7 func_00536FD8 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00536FD8(void)
{
    int local_A0b[4];
    int local_90i[2];
    int local_88f[2];
    S_00536FD8_m80 *local_80h;
    int local_7Ck;
    int local_78d;
    int local_74f;
    int local_70c;
    int local_6Cg;
    int local_68d;
    int local_64a;
    int local_60b;
    int unused_5Cn[2];
    S_00536FD8_m54 *local_54p;
    int local_50p[8];
    int local_30n[8];
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_54p = (S_00536FD8_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10o = 0x800;
    local_Ck = 0xc00;
    local_8i = 0x800;
    memset((char *)(int)&local_4i, 0, 4);
    D_00898CB8 = func_00688985(8, D_00B56680);
    D_00898CBC = func_00688945(8, D_00B56680);
    local_7Ck = 0;
    local_78d = 1;
    local_74f = 2;
    local_70c = 3;
    local_6Cg = 4;
    local_68d = 5;
    local_64a = 6;
    local_60b = 7;
    func_005D2B8F((P_00A76A1C *)((int)local_54p + 12), (S_005D2B8F_C *)(int)local_50p);
    func_00662598((P_009E5084 *)D_00898CA0, (S_005D2B8F_C *)(int)local_A0b);
    func_00661AF5((S_005D2B8F_C *)(int)local_50p, (S_005D2B8F_C *)(int)local_A0b, (S_00663133_8 *)(int)local_A0b);
    func_00662E50((S_005D2B8F_C *)(int)local_A0b, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_90i + 2) = local_54p->f04;
    *(int *)((char *)local_90i + 6) = local_54p->f06;
    *(int *)((char *)local_88f + 2) = local_54p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_A0b, (S_00660E0B_8 *)(int)local_30n);
    func_00663133((S_00663133_8 *)(int)local_30n);
    func_006631C7((S_00660E0B_8 *)(int)local_30n);
    D_00898CA8 = func_00688905(*(int *)((char *)&local_7Ck + (local_54p->f02 % 8) * 4), D_00B56680);
    D_00B5667C = func_005D1B14((S_005D1B14_8 *)&D_00898CA8, D_00BD27D8 + 112, 12, D_00B5667C);
    func_005D2AB4((P_009E5084 *)((int)local_54p + 4), 0x1000, 0);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00898CB8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_54p->f04 += local_54p->f0C;
        local_54p->f06 += local_54p->f0E;
        local_54p->f08 += local_54p->f10;
        local_54p->f02++;
        if (local_54p->f02 == 8) {
            local_80h = (S_00536FD8_m80 *)(func_005BED02((int)func_00536C0E) * 32 + (int)&D_00BEDA50[0].f00);
            local_80h->f04 = local_54p->f04 + rand() % 800 + (-400);
            local_80h->f06 = local_54p->f06 + rand() % 800 + (-400);
            local_80h->f08 = local_54p->f08 + rand() % 800 + (-400);
            local_80h->f16 = 0;
            local_54p->f00 = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
