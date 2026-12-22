#include "game.h"

/* @draft 0x0053BF10 ff7 func_0053BF10 */
void func_0053BF10(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    D_00B567A4 = 0;
    D_00B567A0 = 16;
    if (D_0099F688 && !D_00B567A8) {
        local_E4o = 20;
        local_4i = (S_00428FFC_mC *)D_008997E8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/NETU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B567A8, local_18e);
    }
}

/* @draft 0x0053BFB2 ff7 func_0053BFB2 */
void func_0053BFB2(int arg0, int arg1)
{
    func_0053BFC7(arg0, arg1);
}

/* @draft 0x0053BFC7 ff7 func_0053BFC7 */
void func_0053BFC7(int arg0, int arg1)
{
    int local_4i;

    func_0053BF10();
    D_00B5678C = arg0;
    local_4i = func_005BEBC0((int)func_0053C031) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)(local_4i + 12));
}

/* @draft 0x0053C031 ff7 func_0053C031 */
void func_0053C031(void)
{
    int unused_48c[13];
    S_0053C031_m14 *local_14g;
    int unused_10o;
    s16 local_Cg;
    int unused_8n;
    S_0053C031_m4 *local_4i;

    local_4i = (S_0053C031_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_14g = (S_0053C031_m14 *)(func_005BEBC0((int)func_0053C220) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = 0;
            local_14g->f06 = 0xfb50;
            local_14g->f08 = 0;
            local_14g = (S_0053C031_m14 *)(func_005BEBC0((int)func_0053C4AF) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = 0;
            local_14g->f06 = 0xfb50;
            local_14g->f08 = 0;
        }
        if (local_4i->f02 == 12) {
            func_005BEBC0((int)func_0053C17E);
        }
        if (local_4i->f02 == 28) {
            func_005BFBD5(0, 16);
        }
        if (local_4i->f02 == 35) {
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                if (D_00B5678C & 1 << local_Cg) {
                    func_005C00C8(local_Cg);
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 50) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053C17E ff7 func_0053C17E */
void func_0053C17E(void)
{
    S_0053C17E_m4 *local_4i;

    local_4i = (S_0053C17E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00B567A4, 0, 0);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 16) {
            D_00B567A4 += 15;
        }
        if (local_4i->f02 > 16) {
            D_00B567A4 -= 15;
        }
        local_4i->f02++;
        if (local_4i->f02 == 32) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053C220 ff7 func_0053C220 */
void func_0053C220(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_0053C220_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0053C220_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008999B0 = func_00688985(18, D_00B567A8);
    D_008999B4 = func_00688945(18, D_00B567A8);
    local_48e = 0;
    local_4Cj[0] = local_48e;
    local_4Cj[1] = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cj, (S_00663133_8 *)(int)local_44c);
    D_00B56798 = local_24o->f02 * 0x400;
    D_00B56794 = D_00B56798;
    D_00B56790 = D_00B56794;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00B56790);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00899978 = func_00688905(1, D_00B567A8);
    D_0089997C = 168;
    D_00899982 = 0x1000 - D_00B567A0 * 128;
    D_00B56788 = func_005D1B14((S_005D1B14_8 *)&D_00899978, D_00BD27D8 + 112, 12, D_00B56788);
    D_00899978 = func_00688905(D_00899988[local_24o->f02 % 10], D_00B567A8);
    D_0089997C = 40;
    D_00899982 = D_00B567A0 * 8;
    D_00B56788 = func_005D1B14((S_005D1B14_8 *)&D_00899978, D_00BD27D8 + 112, 12, D_00B56788);
    func_005D2AB4((P_009E5084 *)((int)local_24o + 4), 0x2000, 0);
    D_008999BA = D_00B567A0 * 8;
    D_008999B9 = D_008999BA;
    D_008999B8 = D_008999B9;
    D_00B56788 = func_005D1F6B((S_005D1F6B_8 *)&D_008999B0, D_00BD27D8 + 112, 12, D_00B56788);
    if (D_00DB2454) {
    } else {
        D_00BEC852 += 32 - local_24o->f02 % 2 * 64;
        if (local_24o->f02 > 14) {
            D_00B567A0--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 30) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053C4AF ff7 func_0053C4AF */
void func_0053C4AF(void)
{
    int unused_70a;
    s16 local_6C[2];
    s16 local_68g;
    int local_64h[4];
    int local_54e[2];
    int local_4Ci[2];
    S_0053C4AF_m44 *local_44c;
    s16 local_40e;
    S_0053C4AF_m3C *local_3Ce;
    int local_38b[8];
    s16 local_18p;
    s16 local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_3Ce = (S_0053C4AF_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899A10 = func_00688905(0, D_00B567A8);
    D_00899A20 = func_00688985(19, D_00B567A8);
    D_00899A24 = func_00688945(19, D_00B567A8);
    local_6C[0] = 0;
    local_6C[1] = local_3Ce->f02 * 64;
    local_68g = 0;
    func_00662598((P_009E5084 *)(int)local_6C, (S_005D2B8F_C *)(int)local_64h);
    local_8h = local_3Ce->f02 * 0x7d0;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_64h, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_54e + 2) = local_3Ce->f04;
    *(int *)((char *)local_54e + 6) = local_3Ce->f06;
    *(int *)((char *)local_4Ci + 2) = local_3Ce->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64h, (S_00660E0B_8 *)(int)local_38b);
    func_00663133((S_00663133_8 *)(int)local_38b);
    func_006631C7((S_00660E0B_8 *)(int)local_38b);
    D_00899A1A = 128 - local_3Ce->f02 * 6;
    D_00B56788 = func_005D1B14((S_005D1B14_8 *)&D_00899A10, D_00BD27D8 + 112, 12, D_00B56788);
    local_6C[1] = 0;
    local_68g = local_6C[1];
    local_6C[0] = 0x400;
    func_0066239E((P_00B3F1F0 *)(int)local_6C, (S_00663133_8 *)(int)local_64h);
    local_8h = local_3Ce->f02 * 800;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_64h, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_54e + 2) = local_3Ce->f04;
    *(int *)((char *)local_54e + 6) = 0;
    *(int *)((char *)local_4Ci + 2) = local_3Ce->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64h, (S_00660E0B_8 *)(int)local_38b);
    func_00663133((S_00663133_8 *)(int)local_38b);
    func_006631C7((S_00660E0B_8 *)(int)local_38b);
    D_00899A2A = 128 - local_3Ce->f02 * 6;
    D_00899A29 = D_00899A2A;
    D_00899A28 = D_00899A29;
    D_00B56788 = func_005D1F6B((S_005D1F6B_8 *)&D_00899A20, D_00BD27D8 + 112, 12, D_00B56788);
    if (D_00DB2454) {
    } else {
        local_18p = local_3Ce->f02 * 240;
        for (local_40e = 0; local_40e < 2; local_40e++) {
            local_44c = (S_0053C4AF_m44 *)(func_005BEBC0((int)func_0053CB3F) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a = rand() % 0x1000;
            local_44c->f04 = func_00661FBD(local_14a) * local_18p >> 12;
            local_44c->f08 = func_00661FF8(local_14a) * local_18p >> 12;
            local_44c->f06 = 0;
            local_44c->f16 = rand() % 16;
        }
        local_44c = (S_0053C4AF_m44 *)(func_005BEBC0((int)func_0053C9E6) * 32 + (int)&D_00BECDC8[0].f00);
        local_14a = rand() % 0x1000;
        local_44c->f04 = func_00661FBD(local_14a) * local_18p >> 12;
        local_44c->f08 = func_00661FF8(local_14a) * local_18p >> 12;
        local_44c->f06 = 0;
        local_44c->f16 = rand() % 4;
        local_44c->f14 = rand() % 0x1000;
        for (local_40e = 0; local_40e < 4; local_40e++) {
            local_44c = (S_0053C4AF_m44 *)(func_005BEBC0((int)func_0053C915) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a = rand() % 0x1000;
            local_44c->f04 = func_00661FBD(local_14a) * local_18p >> 12;
            local_44c->f08 = func_00661FF8(local_14a) * local_18p >> 12;
            local_44c->f06 = 0;
        }
        local_3Ce->f02++;
        if (local_3Ce->f02 == 20) {
            local_3Ce->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053C915 ff7 func_0053C915 */
void func_0053C915(void)
{
    S_0053C915_m4 *local_4i;

    local_4i = (S_0053C915_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008999C0 = func_00688985(17, D_00B567A8);
    D_008999C4 = func_00428470(3, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008999CC = local_4i->f02;
    D_00B56788 = func_005D1F6B((S_005D1F6B_8 *)&D_008999C0, D_00BD27D8 + 112, 12, D_00B56788);
    if (!D_00DB2454 && D_008999C0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008999C0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053C9E6 ff7 func_0053C9E6 */
void func_0053C9E6(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_0053C9E6_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0053C9E6_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Cj[1] = 0;
    local_4Cj[0] = local_4Cj[1];
    local_48e = local_24o->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cj, (S_00663133_8 *)(int)local_44c);
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)D_008999D0);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_008999EA = 128 - local_24o->f02 * 8;
    D_008999E0 = func_00688905(D_008999F0[local_24o->f16], D_00B567A8);
    D_00B56788 = func_005D1B14((S_005D1B14_8 *)&D_008999E0, D_00BD27D8 + 112, 12, D_00B56788);
    if (D_00DB2454) {
    } else {
        local_24o->f06 -= 100;
        local_24o->f14 += 256;
        local_24o->f02++;
        if (local_24o->f02 == 15) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053CB3F ff7 func_0053CB3F */
void func_0053CB3F(void)
{
    S_0053CB3F_m4 *local_4i;

    local_4i = (S_0053CB3F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899A00 = func_00688985(16, D_00B567A8);
    D_00899A04 = func_00688945(16, D_00B567A8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_00899A0C = local_4i->f16;
    D_00899A0A = 128 - local_4i->f02 * 8;
    D_00899A09 = D_00899A0A;
    D_00899A08 = D_00899A09;
    D_00B56788 = func_005D1F6B((S_005D1F6B_8 *)&D_00899A00, D_00BD27D8 + 112, 12, D_00B56788);
    if (D_00DB2454) {
    } else {
        local_4i->f06 -= 300;
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}
