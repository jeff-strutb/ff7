#include "game.h"

/* @draft 0x005A95A0 ff7 func_005A95A0 */
void func_005A95A0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC750C) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008E8DB8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/GRAV3_1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC750C, local_18e);
    }
}

/* @draft 0x005A9630 ff7 func_005A9630 */
void func_005A9630(int arg0, int arg1)
{
    int local_4i;

    func_005A95A0();
    D_00BC7508 = func_00666D07();
    for (local_4i = 0; local_4i < 20; local_4i++) {
        D_00BC7238[local_4i].f00 = 0xffff;
    }
    func_005BFCAE(arg0, arg1, 8, (int)func_005A9687);
}

/* @draft 0x005A9687 ff7 func_005A9687 */
void func_005A9687(int arg0, s16 arg1)
{
    S_005A9687_m4 *local_4i;

    local_4i = (S_005A9687_m4 *)(func_005BEBC0((int)func_005A96E4) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
}

/* @draft 0x005A96E4 ff7 func_005A96E4 */
void func_005A96E4(void)
{
    int unused_24d[2];
    S_005A96E4_m1C *local_1Ci;
    int unused_18p[2];
    S_005A96E4_m10 *local_10c;
    s16 local_Ch[2];
    s16 local_8g;
    int local_4i;

    local_10c = (S_005A96E4_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_10c->f02;
        if (!local_4i) {
            func_005BFBD5(0x400, 4);
            D_00BF7578 = 255;
            D_00BF7579 = 255;
            D_00BF757A = 255;
        }
        local_4i -= 4;
        if (!local_4i) {
            local_1Ci = (S_005A96E4_m1C *)(func_005BEBC0((int)func_005A9B08) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_10c->f06, D_00BD2828[local_10c->f06].f2B, (P_00BADF18 *)((int)local_1Ci + 8));
            *(Block8 *)local_Ch = *(Block8 *)((char *)local_10c + 8);
            local_1Ci->f10 = (local_Ch[0] - local_1Ci->f08) / 8;
            local_1Ci->f12 = (local_Ch[1] - local_1Ci->f0A) / 8;
            local_1Ci->f14 = (local_8g - local_1Ci->f0C) / 8;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_1Ci + 8)), 80);
        }
        if (local_4i == 12) {
            local_1Ci = (S_005A96E4_m1C *)(func_005BEBC0((int)func_005A9E15) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ci->f00 = 0;
            *(Block8 *)((char *)local_1Ci + 8) = *(Block8 *)((char *)local_10c + 8);
            local_1Ci->f18 = 1000;
            local_1Ci->f14 = 0;
            local_1Ci->f12 = 0;
            local_1Ci->f10 = 0;
            local_1Ci = (S_005A96E4_m1C *)(func_005BEBC0((int)func_005A9E15) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ci->f00 = 15;
            *(Block8 *)((char *)local_1Ci + 8) = *(Block8 *)((char *)local_10c + 8);
            local_1Ci->f18 = 1000;
            local_1Ci->f10 = 0;
            local_1Ci->f12 = 0x400;
            local_1Ci->f14 = 0;
        }
        if (local_4i == 8) {
            local_1Ci = (S_005A96E4_m1C *)(func_005BEBC0((int)func_005AA0A6) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ci->f00 = 0;
            *(Block8 *)((char *)local_1Ci + 8) = *(Block8 *)((char *)local_10c + 8);
            local_1Ci->f10 = 0;
            local_1Ci->f12 = 0xfe0c;
            local_1Ci->f18 = -D_00BD2828[local_10c->f04].f12;
            local_1Ci->f1A = 0x2000;
            local_1Ci = (S_005A96E4_m1C *)(func_005BEBC0((int)func_005AA0A6) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ci->f00 = 2;
            *(Block8 *)((char *)local_1Ci + 8) = *(Block8 *)((char *)local_10c + 8);
            local_1Ci->f10 = 0xfed4;
            local_1Ci->f12 = 0;
            local_1Ci->f18 = -D_00BD2828[local_10c->f04].f12;
            local_1Ci->f1A = 0x2000;
            local_1Ci = (S_005A96E4_m1C *)(func_005BEBC0((int)func_005AA0A6) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ci->f00 = 4;
            *(Block8 *)((char *)local_1Ci + 8) = *(Block8 *)((char *)local_10c + 8);
            local_1Ci->f10 = 300;
            local_1Ci->f12 = 200;
            local_1Ci->f18 = -D_00BD2828[local_10c->f04].f12;
            local_1Ci->f1A = 0x2000;
        }
        if (local_4i == 8) {
            local_1Ci = (S_005A96E4_m1C *)(func_005BEBC0((int)func_005A9C95) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_1Ci + 8) = *(Block8 *)((char *)local_10c + 8);
            local_1Ci->f18 = -D_00BD2828[local_10c->f04].f12;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_1Ci + 8)), 74);
        }
        if (local_4i == 8) {
            local_1Ci = (S_005A96E4_m1C *)(func_005BEBC0((int)func_005AA2B1) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_1Ci + 8) = *(Block8 *)((char *)local_10c + 8);
        }
        if (local_4i == 15) {
            func_005C00C8(local_10c->f04);
        }
        if (local_4i >= 15) {
            local_10c->f00 = 0xffff;
        }
        local_10c->f02++;
    }
}

/* @draft 0x005A9B08 ff7 func_005A9B08 */
void func_005A9B08(void)
{
    int local_8a;
    S_005A9B08_m4 *local_4i;

    local_4i = (S_005A9B08_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i->f08 += local_4i->f10;
        local_4i->f0A += local_4i->f12;
        local_4i->f0C += local_4i->f14;
        local_8a = func_005BEBC0((int)func_005A9BC8) * 32 + (int)&D_00BECDC8[0].f00;
        *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        local_4i->f02++;
        if (local_4i->f02 >= 8) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A9BC8 ff7 func_005A9BC8 */
void func_005A9BC8(void)
{
    S_00663133_8 *local_8a;
    S_005A9BC8_m4 *local_4i;

    local_4i = (S_005A9BC8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E8E08 = func_00688985(0, D_00BC750C);
    D_008E8E0C = func_00688945(0, D_00BC750C);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 8), 0x1200, 0);
    if (local_8a->f1A > 0) {
        D_008E8E14 = local_4i->f02;
        D_00BC7508 = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_008E8E08, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BC7508);
    }
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 5) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A9C95 ff7 func_005A9C95 */
void func_005A9C95(void)
{
    S_00663133_8 *local_10i;
    S_005A9C95_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_005A9C95_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E8E28 = func_00688945(0, D_00BC750C);
    local_8e = local_Cd->f02;
    if (local_8e < 15) {
        D_008E8E22 = 128;
        D_008E8E21 = D_008E8E22;
        D_008E8E20 = D_008E8E21;
        local_4i = local_8e * 0x2400 / 15 + 256;
    } else {
        local_8e -= 15;
        if (local_8e < 20) {
            D_008E8E22 = 128;
            D_008E8E21 = D_008E8E22;
            D_008E8E20 = D_008E8E21;
            local_4i = 0x2500;
        } else {
            local_8e -= 20;
            if (local_8e < 15) {
                D_008E8E22 = local_8e * -128 / 15 + 128;
                D_008E8E21 = D_008E8E22;
                D_008E8E20 = D_008E8E21;
                local_4i = local_8e * 0x1b00 / 15 + 0x2500;
            } else {
                local_Cd->f00 = 0xffff;
                return;
            }
        }
    }
    local_10i = func_005D2AB4((P_009E5084 *)((int)local_Cd + 8), local_4i, local_Cd->f18);
    if (local_10i->f1A > 0) {
        D_00BC7508 = (S_00441CD3_m80 *)func_005D2532((S_005D2532_8 *)D_008E8E18, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BC7508);
    }
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x005A9E15 ff7 func_005A9E15 */
void func_005A9E15(void)
{
    int unused_48d[2];
    int local_40i[8];
    int local_20f;
    int local_1Cg;
    int local_18e;
    S_005A9E15_m14 *local_14c;
    s16 local_10a[2];
    s16 local_Ci;
    int local_8h;
    int local_4i;

    local_14c = (S_005A9E15_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E8E40 = func_00688945(0, D_00BC750C);
    local_8h = local_14c->f02;
    if (local_8h < 5) {
        D_008E8E3A = local_8h * 128 / 5;
        D_008E8E39 = D_008E8E3A;
        D_008E8E38 = D_008E8E39;
    } else {
        local_8h -= 5;
        if (local_8h < 30) {
            D_008E8E3A = 128;
            D_008E8E39 = D_008E8E3A;
            D_008E8E38 = D_008E8E39;
        } else {
            local_8h -= 30;
            if (local_8h < 5) {
                D_008E8E3A = local_8h * -128 / 5 + 128;
                D_008E8E39 = D_008E8E3A;
                D_008E8E38 = D_008E8E39;
            } else {
                local_14c->f00 = 0xffff;
                return;
            }
        }
    }
    local_4i = (func_00661FF8((local_14c->f00 + local_14c->f02 << 12) / 30) * 0x400 >> 12) + 0xc00;
    local_20f = local_14c->f18 * local_4i >> 12;
    for (local_1Cg = 0; local_1Cg < 16; local_1Cg++) {
        local_18e = local_14c->f02 * 64 + (local_1Cg << 12) / 16;
        local_10a[0] = (func_00661FF8(local_18e) * func_00661FBD(local_18e) >> 12) * local_20f >> 12;
        local_10a[1] = func_00661FBD(local_18e) * local_20f >> 12;
        local_Ci = 0;
        func_00662598((P_009E5084 *)((int)local_14c + 16), (S_005D2B8F_C *)(int)local_40i);
        func_006617FF((S_005D2B8F_C *)(int)local_40i, (P_009E5084 *)(int)local_10a, (P_00BADF18 *)(int)local_10a);
        local_10a[0] += local_14c->f08;
        local_10a[1] += local_14c->f0A;
        local_Ci += local_14c->f0C;
        func_005D2AB4((P_009E5084 *)(int)local_10a, 0x900, 0);
        D_00BC7508 = (S_00441CD3_m80 *)func_005D2532((S_005D2532_8 *)D_008E8E30, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BC7508);
    }
    if (!D_00DB2454) {
        local_14c->f10 += 80;
        local_14c->f12 += 64;
        local_14c->f14 += 80;
        local_14c->f02++;
    }
}

/* @draft 0x005AA0A6 ff7 func_005AA0A6 */
void func_005AA0A6(void)
{
    S_00663133_8 *local_Cb;
    S_005AA0A6_m8 *local_8;
    int local_4i;

    local_8 = (S_005AA0A6_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E8E48 = func_00688985(1, D_00BC750C);
    D_008E8E4C = func_00688945(1, D_00BC750C);
    if (D_008E8E48) {
        D_008E8E48->f20 = func_00688945(1, D_00BC750C);
        *(int *)((char *)D_008E8E48 + 36) = (int)func_00688945(2, D_00BC750C);
        *(int *)((char *)D_008E8E48 + 40) = (int)func_00688945(3, D_00BC750C);
    }
    local_4i = local_8->f02;
    if (local_4i < 5) {
        D_008E8E52 = local_4i * 128 / 5;
        D_008E8E51 = D_008E8E52;
        D_008E8E50 = D_008E8E51;
    } else {
        local_4i -= 5;
        if (local_4i < 40) {
            D_008E8E52 = 128;
            D_008E8E51 = D_008E8E52;
            D_008E8E50 = D_008E8E51;
        } else {
            local_4i -= 40;
            if (local_4i < 5) {
                D_008E8E52 = local_4i * -128 / 5 + 128;
                D_008E8E51 = D_008E8E52;
                D_008E8E50 = D_008E8E51;
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    D_008E8E54 = (local_8->f02 + local_8->f00) % 12;
    local_Cb = func_005D2AB4((P_009E5084 *)((int)local_8 + 8), local_8->f1A, local_8->f18);
    local_Cb->f12 += local_8->f10;
    local_Cb->f16 += local_8->f12;
    func_006631C7((S_00660E0B_8 *)local_Cb);
    D_00BC7508 = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_008E8E48, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BC7508);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x005AA2B1 ff7 func_005AA2B1 */
void func_005AA2B1(void)
{
    int local_2C;
    S_00663133_8 *local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    P_009E5084 *local_18b;
    int local_14p;
    P_00A21A58 *local_10a;
    S_005AA2B1_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = (S_005AA2B1_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10a = func_00660AC0(0);
    local_18b = (P_009E5084 *)((int)local_10a + 16);
    if (!D_00DB2454) {
        if (local_Cj->f02 < 40) {
            for (local_20g = 0; local_20g < 5; local_20g++) {
                for (local_1Ch = 0; local_1Ch < 20; local_1Ch++) {
                    if (D_00BC7238[local_1Ch].f00 == -1) {
                        D_00BC7238[local_1Ch].f02 = 0;
                        D_00BC7238[local_1Ch].f00 = 0;
                        local_2C = rand() % 0x5dc + 500;
                        local_24f = local_2C + rand() % 1000 + 1000;
                        local_14p = rand() & 0xfff;
                        local_8h = func_00661FF8(local_14p);
                        local_4i = func_00661FBD(local_14p);
                        D_00BC7238[local_1Ch].f04 = local_24f * local_8h >> 12;
                        D_00BC7238[local_1Ch].f06 = local_24f * local_4i >> 12;
                        D_00BC7238[local_1Ch].f0C = local_2C * local_8h >> 12;
                        D_00BC7238[local_1Ch].f0E = local_2C * local_4i >> 12;
                        local_10a->f00 = D_00BC7238[local_1Ch].f0E - D_00BC7238[local_1Ch].f06;
                        local_10a->f04 = D_00BC7238[local_1Ch].f04 - D_00BC7238[local_1Ch].f0C;
                        local_10a->f08 = 0;
                        func_00663433(local_10a, local_18b);
                        D_00BC7238[local_1Ch].f14 = local_18b->f00 + local_18b->f02 >> 12;
                        D_00BC7238[local_1Ch].f16 = local_18b->f02 - local_18b->f00 >> 12;
                        D_00BC7238[local_1Ch].f1C = -local_18b->f00 + local_18b->f02 >> 12;
                        D_00BC7238[local_1Ch].f1E = -local_18b->f02 - local_18b->f00 >> 12;
                        break;
                    }
                }
            }
        }
        local_Cj->f02++;
    }
    local_28h = func_005D2AB4((P_009E5084 *)((int)local_Cj + 8), 0x1000, 0);
    func_00666D40();
    if (!func_005AA550()) {
        local_Cj->f00 = 0xffff;
    }
}

/* @draft 0x005AA550 ff7 func_005AA550 */
int func_005AA550(void)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    for (local_4i = 0; local_4i < 20; local_4i++) {
        if (D_00BC7238[local_4i].f00 != -1) {
            func_005AA5AD((S_005AA5AD_8 *)(local_4i * 36 + (int)&D_00BC7238[0].f00));
            local_8a++;
        }
    }
    return local_8a;
}

/* WHAT IT DOES: Draws one bolt of the gravity effect as a flat quad between two points.
 * HOW: In frames 0 and 1 the far end grows out of the near one, in frames 2 and 3 the near end
 *      follows, then the record is freed. The two ends are projected and the other two corners
 *      stand beside them by the offsets f14 and f1C. The depths of the two ends are used for
 *      the corners.
 * Entry: the record of the bolt: f00 -1 when free, f02 the frame, f04 and f0C the two ends.
 * Exit: nothing. */
/* @implements 0x005AA5AD ff7 func_005AA5AD */
void func_005AA5AD(S_005AA5AD_8 *arg0)
{
    int local_5Cl;
    int unused_58d[2];
    int local_50g;
    int local_4Ck;
    P_00A9D7E0 *local_48e;
    int unused_44p[2];
    int local_3C;
    int local_38c;
    int unused_34n[2];
    int local_2Ce;
    int local_28c;
    int unused_24l[2];
    int local_1Cc;
    int local_18a;
    S_005AA5AD_m14 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    S_005BA91C_m1C *local_4i;

    local_48e = (P_00A9D7E0 *)func_00660AC0(0);
    local_48e->f10 = (local_48e->f08 = arg0->f0C) - (local_48e->f00 = arg0->f04);
    local_48e->f12 = (local_48e->f0A = arg0->f0E) - (local_48e->f02 = arg0->f06);
    local_48e->f04 = 0;
    local_48e->f0C = 0;
    local_48e->f14 = 0;
    local_Ck = arg0->f02;
    if (local_Ck < 2) {
        local_48e->f08 = local_48e->f00 + local_48e->f10 * local_Ck / 2;
        local_48e->f0A = local_48e->f02 + local_48e->f12 * local_Ck / 2;
    } else {
        local_Ck -= 2;
        if (local_Ck < 2) {
            local_48e->f00 += local_48e->f10 * local_Ck / 2;
            local_48e->f02 += local_48e->f12 * local_Ck / 2;
        } else {
            arg0->f00 = 0xffff;
            return;
        }
    }
    local_14n = (S_005AA5AD_m14 *)D_00BC7508;
    local_5Cl = func_006678E1(local_48e, (P_00A488B4 *)((int)local_48e + 8), (P_00A488B4 *)((int)local_48e + 8), (int *)((int)local_14n + 16), (int *)((int)local_14n + 24), (int *)((int)local_14n + 24), (int)&local_8i, (int *)(int)&local_10o);
    if (!(local_10o & 0x60000)) {
        local_14n->f00 = 0x8000000;
        local_14n->f14 = 0;
        local_14n->f1C = 0x38111111;
        local_14n->f0C = 0x38111111;
        local_14n->f04 = 0x38111111;
        local_14n->f08 = local_14n->f18 + arg0->f14;
        local_14n->f0A = local_14n->f1A + arg0->f16;
        local_14n->f20 = local_14n->f18 + arg0->f1C;
        local_14n->f22 = local_14n->f1A + arg0->f1E;
        local_4i = func_00666A75(0);
        local_2Ce = local_4i->f08;
        local_28c = local_4i->f0C;
        local_4i = func_00666A75(1);
        local_50g = local_4i->f08;
        local_3C = local_50g;
        local_1Cc = local_3C;
        local_4Ck = local_4i->f0C;
        local_38c = local_4Ck;
        local_18a = local_38c;
        func_00666A17(local_1Cc, local_18a, local_2Ce, local_28c, local_3C, local_38c, local_50g, local_4Ck);
        func_00669EEE((S_00669EEE_m64 *)local_14n);
    }
    if (!D_00DB2454) {
        arg0->f02++;
    }
}
