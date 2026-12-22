#include "game.h"

/* @draft 0x005383F0 ff7 func_005383F0 */
void func_005383F0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B566F0) {
        local_E4o = 7;
        local_4i = (S_00428FFC_mC *)D_00899000;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/turara", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B566F0, local_18e);
    }
}

/* @draft 0x00538480 ff7 func_00538480 */
void func_00538480(int arg0, int arg1)
{
    func_005383F0();
    func_0053849A(arg0, arg1);
}

/* @draft 0x0053849A ff7 func_0053849A */
void func_0053849A(int arg0, int arg1)
{
    func_005BEBC0((int)func_005384FE);
    func_005BFCAE(arg0, arg1, 4, (int)func_0053854A);
    func_00430CA2(366, arg1, 64);
    D_00BF7579 = 0;
    D_00BF7578 = D_00BF7579;
    D_00BF757A = 64;
    func_005BFBD5(0x1000, 10);
}

/* @draft 0x005384FE ff7 func_005384FE */
void func_005384FE(void)
{
    S_005384FE_m4 *local_4i;

    local_4i = (S_005384FE_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f02 ^= 1;
    if (D_00BF756C <= 1) {
        func_005BFBD5(0, 10);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0053854A ff7 func_0053854A */
void func_0053854A(int arg0, int arg1)
{
    S_0053854A_m4 *local_4i;

    local_4i = (S_0053854A_m4 *)(func_005BEBC0((int)func_005385C0) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1A = arg0;
}

/* @draft 0x005385C0 ff7 func_005385C0 */
void func_005385C0(void)
{
    int unused_58d[13];
    S_005385C0_m24 *local_24i;
    int unused_20a;
    s16 local_1Ch;
    s16 local_18c;
    int unused_14k[2];
    S_005385C0_mC *local_Cj;
    int unused_8l[2];

    local_Cj = (S_005385C0_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cj->f02) {
            local_18c = rand() % 0x1000;
            for (local_1Ch = 0; local_1Ch < 5; local_1Ch++) {
                local_24i = (S_005385C0_m24 *)(func_005BEBC0((int)func_00538CE7) * 32 + (int)&D_00BECDC8[0].f00);
                local_24i->f04 = local_Cj->f0C + (func_00661FBD(local_18c) * 500 >> 12);
                local_24i->f08 = local_Cj->f10 + (func_00661FF8(local_18c) * 500 >> 12);
                local_24i->f06 = -0xbb8 - rand() % 0x7d0;
                local_24i->f0E = 100;
                local_24i->f16 = local_18c;
                local_24i->f18 = 0;
                local_24i->f14 = rand() % 3;
                local_18c += rand() % 200 + 720;
            }
        }
        if (local_Cj->f02 == 10) {
            local_24i = (S_005385C0_m24 *)(func_005BEBC0((int)func_00538E7E) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_Cj->f0C;
            local_24i->f08 = local_Cj->f10;
            local_24i->f06 = 0;
        }
        if (local_Cj->f02 >= 10 && local_Cj->f02 < 14) {
            for (local_1Ch = 0; local_1Ch < 2; local_1Ch++) {
                local_18c = rand() % 0x1000;
                local_24i = (S_005385C0_m24 *)(func_005BEBC0((int)func_00538BDF) * 32 + (int)&D_00BECDC8[0].f00);
                local_24i->f0C = func_00661FBD(local_18c) * 100 >> 12;
                local_24i->f10 = func_00661FF8(local_18c) * 100 >> 12;
                local_24i->f0E = -rand() % 100;
                local_24i->f04 = local_Cj->f0C + local_24i->f0C * 4;
                local_24i->f08 = local_Cj->f10 + local_24i->f10 * 4;
                local_24i->f06 = 0;
            }
            for (local_1Ch = 0; local_1Ch < 2; local_1Ch++) {
                local_18c = rand() % 0x1000;
                local_24i = (S_005385C0_m24 *)(func_005BED02((int)func_00538982) * 32 + (int)&D_00BEDA50[0].f00);
                local_24i->f0C = func_00661FBD(local_18c) * 100 >> 12;
                local_24i->f10 = func_00661FF8(local_18c) * 100 >> 12;
                local_24i->f0E = -300 - rand() % 200;
                local_24i->f04 = local_Cj->f0C + local_24i->f0C * 4;
                local_24i->f08 = local_Cj->f10 + local_24i->f10 * 4;
                local_24i->f06 = 0;
                local_24i->f14 = local_1Ch;
            }
        }
        if (local_Cj->f02 == 30) {
            func_005C00C8(local_Cj->f1A);
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 45) {
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x00538982 ff7 func_00538982 */
void func_00538982(void)
{
    s16 local_Cb[2];
    s16 local_8;
    S_00538982_m4 *local_4i;

    local_4i = (S_00538982_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_Cb[1] = 0;
    local_Cb[0] = local_Cb[1];
    local_8 = local_4i->f02 * 256;
    func_00538B08((P_009E5084 *)((int)local_4i + 4), (P_009E5084 *)(int)local_Cb, 0x1800);
    D_00899094 = func_00688945(D_008990A0[local_4i->f14], D_00B566F0);
    D_00899090 = func_00688985(D_008990A0[local_4i->f14], D_00B566F0);
    D_0089909A = (local_4i->f02 < 12 ? 8 : 20 - local_4i->f02) * 16;
    D_00899099 = D_0089909A;
    D_00899098 = D_00899099;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00899090, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f0E += 40;
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00538B08 ff7 func_00538B08 */
int func_00538B08(P_009E5084 *arg0, P_009E5084 *arg1, s16 arg2)
{
    s16 local_8a;
    int local_4i;

    for (local_8a = 0; local_8a < 3; local_8a++) {
        D_00B566DC[local_8a] = 0;
        D_00B566D6[local_8a] = 0;
        D_00B566D0[local_8a] = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C(arg0, (P_00A21A58 *)D_00B566E2, (int *)(int)&local_4i);
    D_00B566E0 = arg2;
    D_00B566D8 = D_00B566E0;
    D_00B566D0[0] = D_00B566D8;
    func_00662598(arg1, (S_005D2B8F_C *)&D_00B566D0[0]);
    func_00663133((S_00663133_8 *)&D_00B566D0[0]);
    func_006631C7((S_00660E0B_8 *)&D_00B566D0[0]);
    return (int)&D_00B566D0[0];
}

/* @draft 0x00538BDF ff7 func_00538BDF */
void func_00538BDF(void)
{
    S_00538BDF_m4 *local_4i;

    local_4i = (S_00538BDF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008990B4 = local_4i->f02;
    D_008990AC = func_00688945(4, D_00B566F0);
    D_008990A8 = func_00688985(4, D_00B566F0);
    D_00B566A8 = func_005D1F6B((S_005D1F6B_8 *)&D_008990A8, D_00BD27D8 + 112, 12, D_00B566A8);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 >= D_008990A8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00538CE7 ff7 func_00538CE7 */
void func_00538CE7(void)
{
    s16 local_60j[2];
    s16 local_5Ck;
    int local_58f[4];
    int local_48d[2];
    int local_40c[2];
    int unused_38j[5];
    S_00538CE7_m24 *local_24o;
    int unused_20g[8];

    local_24o = (S_00538CE7_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_60j[0] = local_24o->f18;
    local_60j[1] = local_24o->f16;
    local_5Ck = 0;
    func_00662598((P_009E5084 *)(int)local_60j, (S_005D2B8F_C *)(int)local_58f);
    func_00662E50((S_005D2B8F_C *)(int)local_58f, (P_00A97BB4 *)D_008990B8);
    *(int *)((char *)local_48d + 2) = local_24o->f04;
    *(int *)((char *)local_48d + 6) = local_24o->f06;
    *(int *)((char *)local_40c + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58f, (S_00660E0B_8 *)(int)local_58f);
    func_00663133((S_00663133_8 *)(int)local_58f);
    func_006631C7((S_00660E0B_8 *)(int)local_58f);
    D_008990C8 = func_00688905(D_008990D8[local_24o->f14], D_00B566F0);
    D_008990D2 = (local_24o->f02 < 17 ? 8 : 25 - local_24o->f02) * 16;
    D_00B566A8 = func_005D1B14((S_005D1B14_8 *)&D_008990C8, D_00BD27D8 + 112, 12, D_00B566A8);
    if (D_00DB2454) {
    } else {
        if (local_24o->f06 < 100) {
            local_24o->f0E += 50;
            local_24o->f06 += local_24o->f0E;
        } else {
            local_24o->f18 += 64;
        }
        local_24o->f02++;
        if (local_24o->f02 == 25) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00538E7E ff7 func_00538E7E */
void func_00538E7E(void)
{
    int local_34e[12];
    S_00538E7E_m4 *local_4i;

    local_4i = (S_00538E7E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00B56710 = local_4i->f02 * 0x7d0;
    D_00B56708 = D_00B56710;
    D_00B56700 = D_00B56708;
    D_00B56712 = local_4i->f04;
    D_00B56716 = local_4i->f06;
    D_00B5671A = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00B56700, (S_00660E0B_8 *)(int)local_34e);
    func_00663133((S_00663133_8 *)(int)local_34e);
    func_006631C7((S_00660E0B_8 *)(int)local_34e);
    func_00662E1F(0, 0, 0);
    D_008990F2 = local_4i->f02 * 273;
    D_008990E8 = func_00688905(3, D_00B566F0);
    D_00B566A8 = func_005D1B14((S_005D1B14_8 *)&D_008990E8, D_00BD27D8 + 112, 12, D_00B566A8);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}
