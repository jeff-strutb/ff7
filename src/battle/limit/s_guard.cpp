#include "game.h"

/* @draft 0x0045A230 ff7 func_0045A230 */
void func_0045A230(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A2AB80) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_007D9540;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/S_GUARD", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A2AB80, local_18e);
    }
}

/* @draft 0x0045A2C0 ff7 func_0045A2C0 */
int func_0045A2C0(int arg0, int arg1)
{
    func_0045A230();
    func_0045A2DC(arg0, arg1);
    return 0;
}

/* @draft 0x0045A2DC ff7 func_0045A2DC */
void func_0045A2DC(int arg0, int arg1)
{
    func_0045A527();
    func_005BEBC0((int)func_0045A323);
    func_005BFCAE(D_00A2A21C = arg0, arg1, 0, (int)func_0045A5C5);
    func_005BEBC0((int)func_0045A55B);
}

/* @draft 0x0045A323 ff7 func_0045A323 */
void func_0045A323(void)
{
    S_0045A323_m20 *local_20k;
    P_00A21A58 *local_1Cl;
    int local_18g;
    P_009E5084 *local_14e;
    int *local_10c;
    s16 *local_Ch;
    P_00A97BB4 *local_8g;
    int local_4i;

    local_Ch = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D9558 = func_00688985(0, D_00A2AB80);
    D_007D955C = func_00688945(0, D_00A2AB80);
    local_1Cl = func_00660AC0(0);
    local_10c = (int *)((int)local_1Cl + 30);
    local_14e = (P_009E5084 *)((int)local_10c + 4);
    local_8g = (P_00A97BB4 *)((int)local_14e + 8);
    local_20k = (S_0045A323_m20 *)&D_00A2A220[0].f00;
    local_4i = 0;
    local_14e->f02 = 0;
    local_14e->f00 = 0;
    for (local_18g = 0; local_18g < 150; local_18g++) {
        if (local_20k->f00 > 0) {
            func_00663133((S_00663133_8 *)D_00BEE1E0);
            func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
            func_0066298C((P_009E5084 *)((int)local_20k + 4), (P_00A21A58 *)((int)local_1Cl + 18), local_10c);
            local_14e->f04 = local_20k->f0E;
            func_00662598(local_14e, (S_005D2B8F_C *)local_1Cl);
            local_8g->f08 = local_20k->f0C * ((local_20k->f00 << 12) / 8) >> 12;
            local_8g->f04 = local_8g->f08;
            local_8g->f00 = local_8g->f04;
            func_00662E50((S_005D2B8F_C *)local_1Cl, local_8g);
            func_00663133((S_00663133_8 *)local_1Cl);
            func_006631C7((S_00660E0B_8 *)local_1Cl);
            D_007D9562 = local_20k->f00 * 128 / 8;
            D_007D9561 = D_007D9562;
            D_007D9560 = D_007D9561;
            D_00A2A218 = func_005D1F6B((S_005D1F6B_8 *)&D_007D9558, D_00BD27D8 + 112, 12, D_00A2A218);
            local_20k->f00 -= 2;
            local_4i++;
        }
        local_20k++;
    }
    if (!local_4i && D_00BF756C <= 2) {
        *local_Ch = 0xffff;
    }
}

/* @draft 0x0045A527 ff7 func_0045A527 */
void func_0045A527(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 150; local_4i++) {
        D_00A2A220[local_4i].f00 = 0;
    }
}

/* @draft 0x0045A55B ff7 func_0045A55B */
void func_0045A55B(void)
{
    S_0045A55B_m4 *local_4i;

    local_4i = (S_0045A55B_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 32) {
            func_005BFF63(32, func_005C00A2(D_00A2A21C), 125);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x0045A5C5 ff7 func_0045A5C5 */
void func_0045A5C5(int arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_0045A616) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
}

/* @draft 0x0045A616 ff7 func_0045A616 */
void func_0045A616(void)
{
    S_0045A616_m18 *local_18;
    S_005D2B8F_C *local_14g;
    P_009E5084 *local_10e;
    int local_Cg;
    S_0045A616_m8 *local_8g;
    int unused_4m;

    local_8g = (S_0045A616_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_10e = (P_009E5084 *)func_00660AC0(0);
        local_14g = (S_005D2B8F_C *)((int)local_10e + 8);
        if (!local_8g->f02) {
            D_00BF7578 = 128;
            D_00BF7579 = 96;
            D_00BF757A = 0;
            func_005BFBD5(0x800, 10);
        }
        if (local_8g->f02 >= 25 && (local_8g->f02 < 50 && !((local_8g->f02 - 25) % 5))) {
            local_18 = (S_0045A616_m18 *)(func_005BEBC0((int)func_0045A908) * 32 + (int)&D_00BECDC8[0].f00);
            local_18->f04 = local_8g->f04;
            local_18->f06 = -(rand() % 1000 + 0x1194);
            local_18->f08 = local_8g->f08;
            local_18->f14 = 0x1388;
            local_18->f16 = ((local_8g->f02 - 25) / 5 << 12) / 5;
            local_18->f18 = 550;
            local_18->f1A = rand() % 0x1000 + 0x800;
            local_18->f00 = rand() & 1;
            local_18->f1C = rand() & 0xfff;
        }
        if (local_8g->f02 == 70) {
            for (local_Cg = 0; local_Cg < 20; local_Cg++) {
                local_18 = (S_0045A616_m18 *)(func_005BEBC0((int)func_0045AB1A) * 32 + (int)&D_00BECDC8[0].f00);
                local_18->f00 = rand() % 5 + 5;
                local_18->f1A = rand() % 0x1000 + 0x800;
                local_10e->f00 = rand() % 0x800 - 0x400;
                local_10e->f02 = rand() & 0xfff;
                local_10e->f04 = 0;
                func_00662598(local_10e, local_14g);
                local_10e->f00 = 0;
                local_10e->f02 = -(rand() % 200 + 300);
                local_10e->f04 = 0;
                func_006617FF(local_14g, local_10e, (P_00BADF18 *)((int)local_18 + 12));
                *(Block8 *)((char *)local_18 + 4) = *(Block8 *)((char *)local_8g + 4);
                local_18->f1C = rand() & 0xfff;
            }
        }
        if (local_8g->f02 == 70) {
            func_005C00C8(local_8g->f00);
        }
        if (local_8g->f02 == 70) {
            func_005BFBD5(0, 10);
            local_8g->f00 = 0xffff;
        }
        local_8g->f02++;
    }
}

/* @draft 0x0045A908 ff7 func_0045A908 */
void func_0045A908(void)
{
    S_0045A908_m14 *local_14i;
    P_00A21A58 *local_10d;
    int local_Cf;
    int local_8f;
    S_0045A908_m4 *local_4i;

    local_4i = (S_0045A908_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_10d = func_00660AC0(0);
        for (local_Cf = 0; local_Cf < 2; local_Cf++) {
            local_8f = local_4i->f00 ? local_4i->f16 : -local_4i->f16;
            local_14i = func_0045AAD5();
            local_14i->f00 = local_Cf + 7;
            local_14i->f04 = local_4i->f04 + (local_4i->f14 * func_00661FF8(local_8f) >> 12);
            local_14i->f06 = local_4i->f06;
            local_14i->f08 = local_4i->f08 + (local_4i->f14 * func_00661FBD(local_8f) >> 12);
            local_14i->f0C = local_4i->f1A;
            local_14i->f0E = local_4i->f1C;
            if (local_4i->f14 > 500) {
                local_4i->f14 = local_4i->f14 * 0xd00 >> 12;
            }
            local_4i->f16 += 0x21555 / local_4i->f14;
            local_4i->f06 += local_4i->f18;
            if (local_4i->f18 > 30) {
                local_4i->f18 = local_4i->f18 * 0xe00 >> 12;
            }
            local_4i->f1C += 256;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0045AAD5 ff7 func_0045AAD5 */
S_0045A908_m14 *func_0045AAD5(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 150; local_4i++) {
        if (D_00A2A220[local_4i].f00 <= 0) {
            return (S_0045A908_m14 *)(local_4i * 16 + (int)&D_00A2A220[0].f00);
        }
    }
    return 0;
}

/* @draft 0x0045AB1A ff7 func_0045AB1A */
void func_0045AB1A(void)
{
    int unused_18d;
    S_00663133_8 *local_14g;
    P_009E5084 *local_10e;
    S_0045AB1A_mC *local_Cg;
    P_00A97BB4 *local_8g;
    int local_4i;

    local_Cg = (S_0045AB1A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D9568 = func_00688985(0, D_00A2AB80);
    D_007D956C = func_00688945(0, D_00A2AB80);
    local_10e = (P_009E5084 *)func_00660AC0(0);
    local_14g = (S_00663133_8 *)((int)local_10e + 8);
    local_8g = (P_00A97BB4 *)((int)local_14g + 30);
    local_4i = local_Cg->f02;
    if (local_4i < local_Cg->f00) {
        D_007D9570 = 0x2e808080;
    } else {
        local_4i -= local_Cg->f00;
        if (local_4i < 5) {
            D_007D9572 = local_4i * -128 / 5 + 128;
            D_007D9571 = D_007D9572;
            *(u8 *)&D_007D9570 = D_007D9571;
        } else {
            local_Cg->f00 = 0xffff;
            return;
        }
    }
    func_005D2A15((P_009E5084 *)((int)local_Cg + 4), 0, (S_005D2B8F_C *)local_14g);
    local_10e->f02 = 0;
    local_10e->f00 = 0;
    local_10e->f04 = local_Cg->f1C;
    func_00662598(local_10e, (S_005D2B8F_C *)local_14g);
    local_8g->f08 = local_Cg->f1A;
    local_8g->f04 = local_8g->f08;
    local_8g->f00 = local_8g->f04;
    func_00662E50((S_005D2B8F_C *)local_14g, local_8g);
    func_00663133(local_14g);
    func_006631C7((S_00660E0B_8 *)local_14g);
    D_00A2A218 = func_005D1F6B((S_005D1F6B_8 *)&D_007D9568, D_00BD27D8 + 112, 12, D_00A2A218);
    if (!D_00DB2454) {
        local_Cg->f02++;
        local_Cg->f04 += local_Cg->f0C;
        local_Cg->f06 += local_Cg->f0E;
        local_Cg->f08 += local_Cg->f10;
        local_Cg->f0C = local_Cg->f0C * 0xe00 >> 12;
        local_Cg->f0E = local_Cg->f0E * 0xe00 >> 12;
        local_Cg->f10 = local_Cg->f10 * 0xe00 >> 12;
    }
    local_Cg->f1C += 256;
}
