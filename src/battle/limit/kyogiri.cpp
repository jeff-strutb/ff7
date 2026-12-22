#include "game.h"

/* @draft 0x005AE430 ff7 func_005AE430 */
void func_005AE430(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BCBB14) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008E9428;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/KYOGIRI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BCBB14, local_18e);
    }
}

/* @draft 0x005AE4C0 ff7 func_005AE4C0 */
int func_005AE4C0(int arg0, int arg1)
{
    func_005AE430();
    func_005BFCAE(arg0, arg1, 0, (int)func_005AE4E3);
    return 0;
}

/* @draft 0x005AE4E3 ff7 func_005AE4E3 */
void func_005AE4E3(int arg0)
{
    S_005AE4E3_m4 *local_4i;

    local_4i = (S_005AE4E3_m4 *)(func_005BEBC0((int)func_005AE54E) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
    local_4i->f18 = -D_00BD2828[arg0].f12;
}

/* @draft 0x005AE54E ff7 func_005AE54E */
void func_005AE54E(void)
{
    S_005AE54E_m8 *local_8a;
    S_005AE54E_m4 *local_4i;

    local_4i = (S_005AE54E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_0073BEB3(18, 0);
            func_0073BEB3(18, 0);
            func_0073BEB3(27, 0);
            func_0073BEB3(33, 0);
        }
        if (local_4i->f02 == 5) {
            local_8a = (S_005AE54E_m8 *)(func_005BEBC0((int)func_005AE835) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f10 = func_00688985(0, D_00BCBB14);
            local_8a->f14 = func_00688945(0, D_00BCBB14);
            local_8a->f00 = local_4i->f02;
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
            local_8a->f18 = local_4i->f18;
        }
        if (local_4i->f02 == 9) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 8)), 18);
        }
        if (local_4i->f02 == 15) {
            local_8a = (S_005AE54E_m8 *)(func_005BEBC0((int)func_005AE835) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f10 = func_00688985(1, D_00BCBB14);
            local_8a->f14 = func_00688945(1, D_00BCBB14);
            local_8a->f00 = local_4i->f02;
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
            local_8a->f18 = local_4i->f18;
        }
        if (local_4i->f02 == 19) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 8)), 18);
        }
        if (local_4i->f02 == 26) {
            local_8a = (S_005AE54E_m8 *)(func_005BEBC0((int)func_005AE835) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f10 = func_00688985(2, D_00BCBB14);
            local_8a->f14 = func_00688945(2, D_00BCBB14);
            local_8a->f00 = local_4i->f02;
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
            local_8a->f18 = local_4i->f18;
        }
        if (local_4i->f02 == 30) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 8)), 27);
        }
        if (local_4i->f02 == 37) {
            func_005C00C8(local_4i->f04);
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 8)), 33);
            local_4i->f00 = 0xffff;
            func_0073BF7B(18, 15);
            func_0073BF7B(18, 15);
            func_0073BF7B(27, 15);
            func_0073BF7B(33, 15);
        }
        local_4i->f02++;
    }
}

/* @draft 0x005AE835 ff7 func_005AE835 */
void func_005AE835(void)
{
    int local_20k;
    int local_1Cl;
    u8 local_18g[4];
    s16 local_14e;
    S_005AE835_m10 *local_10c;
    S_005AE835_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_005AE835_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20k = local_Ch->f10;
    local_1Cl = local_Ch->f14;
    func_00688985(0, D_00BCBB14);
    local_14e = 0;
    if (local_Ch->f02 < 4) {
        local_18g[2] = local_Ch->f02 * 128 / 4;
        local_18g[1] = local_18g[2];
        local_18g[0] = local_18g[1];
        local_18g[3] = 46;
        local_4i = local_Ch->f02 * -0x3000 / 4 + 0x4000;
        func_005D2AB4((P_009E5084 *)((int)local_Ch + 8), local_4i, local_Ch->f18);
        D_00BCBB10 = func_005D1F6B((S_005D1F6B_8 *)(int)&local_20k, D_00BD27D8 + 112, 12, D_00BCBB10);
    } else {
        local_8g = local_Ch->f02 + local_Ch->f00;
        if (local_8g < 37) {
            local_18g[2] = 128;
            local_18g[1] = local_18g[2];
            local_18g[0] = local_18g[1];
            local_18g[3] = 46;
            local_4i = 0x1000;
            func_005D2AB4((P_009E5084 *)((int)local_Ch + 8), local_4i, local_Ch->f18);
            D_00BCBB10 = func_005D1F6B((S_005D1F6B_8 *)(int)&local_20k, D_00BD27D8 + 112, 12, D_00BCBB10);
        } else {
            local_8g -= 37;
            if (local_8g < 8) {
                if (!D_00DB2454) {
                    local_10c = (S_005AE835_m10 *)(func_005BEBC0((int)func_005AEA46) * 32 + (int)&D_00BECDC8[0].f00);
                    local_10c->f02 = local_8g * 3 / 4;
                    *(Block8 *)((char *)local_10c + 8) = *(Block8 *)((char *)local_Ch + 8);
                    local_10c->f10 = local_Ch->f10;
                    local_10c->f14 = local_Ch->f14;
                    local_10c->f00 = local_8g;
                    local_10c->f18 = local_Ch->f18;
                }
            } else {
                local_Ch->f00 = 0xffff;
                return;
            }
        }
    }
    if (!D_00DB2454) {
        local_Ch->f02++;
    }
}

/* @draft 0x005AEA46 ff7 func_005AEA46 */
void func_005AEA46(void)
{
    s16 local_4Cm[2];
    s16 local_48g;
    int local_44h;
    int local_40g;
    u8 local_3Cg[4];
    s16 local_38d;
    int local_34c[8];
    S_005AEA46_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_14p = (S_005AEA46_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44h = local_14p->f10;
    local_40g = local_14p->f14;
    func_00688985(0, D_00BCBB14);
    local_38d = 0;
    local_3Cg[2] = local_14p->f02 * -128 / 8 + 128;
    local_3Cg[1] = local_3Cg[2];
    local_3Cg[0] = local_3Cg[1];
    local_3Cg[3] = 46;
    local_8h = local_14p->f00 * 0x6fff / 8 + 0x1000;
    local_Cj = local_8h;
    local_10a = local_Cj;
    local_4Cm[1] = 0;
    local_4Cm[0] = local_4Cm[1];
    local_48g = local_14p->f00 * 256;
    func_00662598((P_009E5084 *)(int)local_4Cm, (S_005D2B8F_C *)(int)local_34c);
    func_00662E50((S_005D2B8F_C *)(int)local_34c, (P_00A97BB4 *)(int)&local_10a);
    func_005D2A15((P_009E5084 *)((int)local_14p + 8), local_14p->f18, (S_005D2B8F_C *)(int)local_34c);
    func_00663133((S_00663133_8 *)(int)local_34c);
    func_006631C7((S_00660E0B_8 *)(int)local_34c);
    D_00BCBB10 = func_005D1F6B((S_005D1F6B_8 *)(int)&local_44h, D_00BD27D8 + 112, 12, D_00BCBB10);
    if (!D_00DB2454) {
        local_14p->f02++;
        if (local_14p->f02 >= 8) {
            local_14p->f00 = 0xffff;
        }
    }
}
