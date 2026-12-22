#include "game.h"

/* @draft 0x00514680 ff7 func_00514680 */
void func_00514680(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B433C4) {
        local_E4o = 16;
        local_4i = (S_00428FFC_mC *)D_00890338;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("ITEM/VEGET", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B433C4, local_18e);
    }
}

/* @draft 0x00514710 ff7 func_00514710 */
void func_00514710(int arg0, int arg1)
{
    func_00514680();
    D_00B433A4 = 0;
    D_00B433C0 = 8;
    func_00514880(arg0, arg1);
}

/* @draft 0x0051473E ff7 func_0051473E */
void func_0051473E(int arg0, int arg1)
{
    func_00514680();
    D_00B433A4 = 1;
    D_00B433C0 = 9;
    func_00514880(arg0, arg1);
}

/* @draft 0x0051476C ff7 func_0051476C */
void func_0051476C(int arg0, int arg1)
{
    func_00514680();
    D_00B433A4 = 2;
    D_00B433C0 = 10;
    func_00514880(arg0, arg1);
}

/* @draft 0x0051479A ff7 func_0051479A */
void func_0051479A(int arg0, int arg1)
{
    func_00514680();
    D_00B433A4 = 3;
    D_00B433C0 = 11;
    func_00514880(arg0, arg1);
}

/* @draft 0x005147C8 ff7 func_005147C8 */
void func_005147C8(int arg0, int arg1)
{
    func_00514680();
    D_00B433A4 = 4;
    D_00B433C0 = 12;
    func_00514880(arg0, arg1);
}

/* @draft 0x005147F6 ff7 func_005147F6 */
void func_005147F6(int arg0, int arg1)
{
    func_00514680();
    D_00B433A4 = 5;
    D_00B433C0 = 13;
    func_00514880(arg0, arg1);
}

/* @draft 0x00514824 ff7 func_00514824 */
void func_00514824(int arg0, int arg1)
{
    func_00514680();
    D_00B433A4 = 6;
    D_00B433C0 = 14;
    func_00514880(arg0, arg1);
}

/* @draft 0x00514852 ff7 func_00514852 */
void func_00514852(int arg0, int arg1)
{
    func_00514680();
    D_00B433A4 = 7;
    D_00B433C0 = 15;
    func_00514880(arg0, arg1);
}

/* @draft 0x00514880 ff7 func_00514880 */
void func_00514880(int arg0, int arg1)
{
    D_00B433AC = 0;
    func_005BFCAE(arg0, arg1, 0, (int)func_005148A6);
}

/* @draft 0x005148A6 ff7 func_005148A6 */
void func_005148A6(int arg0, int arg1)
{
    S_005148A6_m4 *local_4i;

    if (!(D_00B433B4 & 1)) {
        D_00B433B4 |= 1;
        D_00B433BC = (P_00BADF18 *)func_00660AC0(0);
    }
    local_4i = (S_005148A6_m4 *)(func_005BEBC0((int)func_00514A77) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = arg0;
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, D_00B433BC);
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)D_00B433BC;
    D_00B433BC->f08 = D_00BD2828[arg0].f166 - (func_00661FF8(D_00BD2828[arg0].f160) * (D_00BD2828[arg0].f12 + 300) >> 12);
    D_00B433BC->f0A = 0;
    D_00B433BC->f0C = D_00BD2828[arg0].f16A - (func_00661FBD(D_00BD2828[arg0].f160) * (D_00BD2828[arg0].f12 + 300) >> 12);
    local_4i->f0C = (D_00B433BC->f08 - D_00B433BC->f00) / 16;
    local_4i->f0E = 0xff38;
    local_4i->f10 = (D_00B433BC->f0C - D_00B433BC->f04) / 16;
    local_4i->f1C = (0xaf0 - D_00B433BC->f02) * 2 / 196;
    local_4i->f18 = 0;
    local_4i->f16 = 0;
    local_4i->f14 = 0;
}

/* @draft 0x00514A77 ff7 func_00514A77 */
void func_00514A77(void)
{
    int local_10i;
    S_00514A77_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_00514A77_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B433B0 & 1)) {
        D_00B433B0 |= 1;
        D_00B433A8 = (P_00B433A8 *)func_00660AC0(0);
    }
    if (D_0099F688) {
        D_00890488 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_00890488 = 0;
    }
    D_00890478 = func_00688905(D_00B433A4, D_00B433C4);
    D_0089047C = 128;
    D_00890482 = 0;
    D_00890492 = 0;
    if (D_00B433AC) {
        D_0089047C = 136;
        D_00890478 = func_00688905(D_00B433C0, D_00B433C4);
    }
    func_0066239E((P_00B3F1F0 *)((int)local_Cd + 20), (S_00663133_8 *)((int)D_00B433A8 + 8));
    D_008904AA = local_Cd->f04;
    D_00B433A8->f1A = D_008904AA;
    D_00B433A8->f1E = local_Cd->f06;
    D_008904B2 = local_Cd->f08;
    D_00B433A8->f22 = D_008904B2;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)((int)D_00B433A8 + 8), (S_00660E0B_8 *)((int)D_00B433A8 + 8));
    func_00663133((S_00663133_8 *)((int)D_00B433A8 + 8));
    func_006631C7((S_00660E0B_8 *)((int)D_00B433A8 + 8));
    func_00662E1F(0, 0, 0);
    D_00B433B8 = func_005D1B14((S_005D1B14_8 *)&D_00890478, D_00BD27D8 + 112, 12, D_00B433B8);
    D_008904AE = 0;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00890498, (S_00660E0B_8 *)((int)D_00B433A8 + 8));
    func_00663133((S_00663133_8 *)((int)D_00B433A8 + 8));
    func_006631C7((S_00660E0B_8 *)((int)D_00B433A8 + 8));
    D_00B433B8 = func_005D1B14((S_005D1B14_8 *)&D_00890488, D_00BD27D8 + 0x4078, 0, D_00B433B8);
    if (!D_00DB2454) {
        local_8e = local_Cd->f02;
        if (local_8e < 15) {
            local_Cd->f04 += local_Cd->f0C;
            local_Cd->f06 += local_Cd->f0E;
            local_Cd->f08 += local_Cd->f10;
            local_Cd->f0E += local_Cd->f1C;
        } else {
            local_8e -= 15;
            if (local_8e < 4) {
                if (!local_8e) {
                    local_Cd->f0C = local_Cd->f0C / 4;
                    local_Cd->f0E = 0xffc4;
                    local_Cd->f10 = local_Cd->f10 / 4;
                    for (local_10i = 0; local_10i < 5; local_10i++) {
                        local_4i = (local_10i << 12) / 5 + rand() % 819;
                        D_00B433A8->f00 = local_Cd->f04 + (func_00661FF8(local_4i) * 100 >> 12);
                        D_00B433A8->f02 = 0;
                        D_00B433A8->f04 = local_Cd->f08 + (func_00661FBD(local_4i) * 100 >> 12);
                        func_005BE686((int)D_00B433A8, 0x1000, 0x1000);
                    }
                    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_Cd + 4)), 204);
                }
                local_Cd->f04 += local_Cd->f0C;
                local_Cd->f06 += local_Cd->f0E;
                local_Cd->f08 += local_Cd->f10;
                local_Cd->f0E += 30;
            } else {
                local_8e -= 4;
                if (local_8e < 10) {
                    if (!local_8e) {
                        for (local_10i = 0; local_10i < 5; local_10i++) {
                            local_4i = (local_10i << 12) / 5 + rand() % 819;
                            D_00B433A8->f00 = local_Cd->f04 + (func_00661FF8(local_4i) * 100 >> 12);
                            D_00B433A8->f02 = 0;
                            D_00B433A8->f04 = local_Cd->f08 + (func_00661FBD(local_4i) * 100 >> 12);
                            func_005BE686((int)D_00B433A8, 0x1000, 0x1000);
                        }
                        local_Cd->f06 = 0;
                    }
                } else {
                    local_8e -= 10;
                    if (local_8e < 10) {
                        if (!local_8e) {
                            D_00B433AC = 1;
                        }
                        D_00890492 = (local_8e << 12) / 10;
                        D_00890482 = D_00890492;
                    } else {
                        func_005C00C8(local_Cd->f00);
                        local_Cd->f00 = 0xffff;
                        return;
                    }
                }
            }
        }
        local_Cd->f02++;
    }
}
