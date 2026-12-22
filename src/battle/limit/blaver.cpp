#include "game.h"

/* @draft 0x005AEBB0 ff7 func_005AEBB0 */
void func_005AEBB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BCBC24) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008E94B8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/BLAVER", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BCBC24, local_18e);
    }
}

/* @draft 0x005AEC40 ff7 func_005AEC40 */
int func_005AEC40(int arg0, int arg1)
{
    D_00BCBC20 = 0;
    D_00BCBB18 = (S_0044246C_m50 *)D_00D7FB00;
    func_005AEBB0();
    func_005AEC70(arg0, arg1);
    return 0;
}

/* @draft 0x005AEC70 ff7 func_005AEC70 */
void func_005AEC70(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_005AEC8C);
}

/* @draft 0x005AEC8C ff7 func_005AEC8C */
void func_005AEC8C(s16 arg0, s16 arg1)
{
    S_005AEC8C_m4 *local_4i;

    local_4i = (S_005AEC8C_m4 *)(func_005BEBC0((int)func_005AECC5) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
}

/* @draft 0x005AECC5 ff7 func_005AECC5 */
void func_005AECC5(void)
{
    S_005AECC5_mC *local_Cb;
    int unused_8g;
    S_005AECC5_m4 *local_4i;

    local_4i = (S_005AECC5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_0073BEB3(27, 0);
        }
        if (local_4i->f02 == 10) {
            local_Cb = (S_005AECC5_mC *)(func_005BEBC0((int)func_005AEE65) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f06 = local_4i->f06;
        }
        if (local_4i->f02 == 17) {
            local_Cb = (S_005AECC5_mC *)(func_005BEBC0((int)func_005AEF9D) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f06 = local_4i->f06;
        }
        if (local_4i->f02 == 26) {
            local_Cb = (S_005AECC5_mC *)(func_005BEBC0((int)func_005AF1DC) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_4i->f04, D_00BD2828[local_4i->f04].f2B, (P_00BADF18 *)((int)local_Cb + 8));
            local_Cb->f10 = -D_00BD2828[local_4i->f04].f12;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_Cb + 8)), 27);
            func_005C00C8(local_4i->f04);
            func_005BFAB7(1);
        }
        if (local_4i->f02 == 27) {
            func_005BFBAC(1);
        }
        if (local_4i->f02 == 27) {
            local_4i->f00 = 0xffff;
            func_0073BF7B(27, 15);
        }
        local_4i->f02++;
    }
}

/* @draft 0x005AEE65 ff7 func_005AEE65 */
void func_005AEE65(void)
{
    int local_8a;
    S_005AEE65_m4 *local_4i;

    local_4i = (S_005AEE65_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E94FC = func_00688945(1, D_00BCBC24);
    D_008E94F8 = func_00688985(1, D_00BCBC24);
    if (D_008E94F8) {
        D_008E9504 = local_4i->f02 >> 8;
        if (D_008E9504 >= D_008E94F8->f00->f04) {
            local_4i->f00 = 0xffff;
            return;
        }
    } else {
        local_4i->f00 = 0xffff;
        return;
    }
    func_00663133((S_00663133_8 *)(local_4i->f06 * 64 + (int)D_00BD24E0));
    func_006631C7((S_00660E0B_8 *)(local_4i->f06 * 64 + (int)D_00BD24E0));
    func_0066298C((P_009E5084 *)D_008E9508, (P_00A21A58 *)D_008E9522, (int *)(int)&local_8a);
    func_00663133((S_00663133_8 *)D_008E9510);
    func_006631C7((S_00660E0B_8 *)D_008E9510);
    D_00BCBB18 = func_005D1F6B((S_005D1F6B_8 *)&D_008E94F8, D_00BD27D8 + 112, 12, D_00BCBB18);
    if (!D_00DB2454) {
        local_4i->f02 += 256;
    }
}

/* @draft 0x005AEF9D ff7 func_005AEF9D */
void func_005AEF9D(void)
{
    S_005AEF9D_m5C *local_5Cl;
    P_00824EA0 *local_58j;
    int unused_54c;
    int local_50h[4];
    s16 local_40f[2];
    s16 local_3C[2];
    s16 local_38f[2];
    int unused_34o;
    int local_30e;
    int unused_2Ca;
    int local_28c;
    s16 local_24p;
    s16 local_20p;
    s16 local_1Cd;
    int unused_18j[2];
    int local_10o;
    S_005AEF9D_mC *local_Ck;
    int unused_8l;
    int local_4i;

    local_Ck = (S_005AEF9D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(local_Ck->f06 * 64 + (int)D_00BD24E0), (S_00663133_8 *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)local_50h);
    func_006631C7((S_00660E0B_8 *)(int)local_50h);
    D_00BCBB20[D_00BCBC20].f00 = local_40f[1];
    D_00BCBB20[D_00BCBC20].f02 = local_3C[1];
    D_00BCBB20[D_00BCBC20].f04 = local_38f[1];
    func_0066298C((P_009E5084 *)D_008E9538, (P_00A21A58 *)(int)&local_24p, (int *)(int)&local_10o);
    D_00BCBB20[D_00BCBC20].f08 = local_24p;
    D_00BCBB20[D_00BCBC20].f0A = local_20p;
    D_00BCBB20[D_00BCBC20].f0C = local_1Cd;
    if (local_Ck->f02 < 20) {
        if (local_Ck->f02 >= 1) {
            local_28c = D_00BCBC20 & 0xf;
            local_30e = D_00BCBC20 - 1 & 0xf;
            local_5Cl = (S_005AEF9D_m5C *)D_00BCBB18;
            func_00663133((S_00663133_8 *)D_00BEE1E0);
            func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
            func_00666D40();
            func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(2, D_00BCBC24));
            local_58j = func_0066767F((P_00A2AB88 *)(local_28c * 16 + (int)&D_00BCBB20[0].f00), (S_006672BF_C *)(local_28c * 16 + (int)&D_00BCBB20[0].f08), (S_006672BF_10 *)(local_30e * 16 + (int)&D_00BCBB20[0].f00), (S_006672BF_14 *)(local_30e * 16 + (int)&D_00BCBB20[0].f08), (int)&local_4i, (int *)(int)&local_10o);
            if (!(local_10o & 0x60000)) {
                local_5Cl->f00 = 0x9000000;
                local_5Cl->f04 = 0x2e808080;
                local_5Cl->f0C = 0x5080;
                local_5Cl->f14 = 0x50c0;
                local_5Cl->f1C = 128;
                local_5Cl->f24 = 192;
                local_5Cl->f0E = 0x7888;
                local_5Cl->f16 = 45;
                func_00669EEE((S_00669EEE_m64 *)local_5Cl);
            }
        }
    } else {
        local_Ck->f00 = 0xffff;
    }
    if (!D_00DB2454) {
        D_00BCBC20 = D_00BCBC20 + 1 & 0xf;
        local_Ck->f02++;
    }
}

/* @draft 0x005AF1DC ff7 func_005AF1DC */
void func_005AF1DC(void)
{
    int local_8a;
    S_005AF1DC_m4 *local_4i;

    local_4i = (S_005AF1DC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E9554 = func_00688945(0, D_00BCBC24);
    D_008E9550 = func_00688985(0, D_00BCBC24);
    local_8a = local_4i->f02 >> 8;
    if (D_008E9550 && local_8a < D_008E9550->f00->f04) {
        D_008E955C = local_8a;
    } else {
        local_4i->f00 = 0xffff;
        return;
    }
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), 0x1000, local_4i->f10);
    D_00BCBB18 = func_005D1F6B((S_005D1F6B_8 *)&D_008E9550, D_00BD27D8 + 112, 12, D_00BCBB18);
    if (!D_00DB2454) {
        local_4i->f02 += 256;
    }
}
