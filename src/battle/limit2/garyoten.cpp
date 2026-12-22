#include "game.h"

/* Work memory of the rings: the centre, then two rows of 16 points that are used in turn. */
#pragma pack(push, 1)
struct RingPoint {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
};
struct RingWork {
    RingPoint center;
    char _08[8];
    RingPoint row[2][16];
    P_00824EA0 *f110;
    int f114;
    int f118;
};
struct RingQuad {
    char _00[40];
};
#pragma pack(pop)

/* @draft 0x004BE810 ff7 func_004BE810 */
void func_004BE810(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AF2AE0) {
        local_E4o = 10;
        local_4i = (S_00428FFC_mC *)D_00821BA8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit2/garyoten", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AF2AE0, local_18e);
    }
}

/* @draft 0x004BE8A0 ff7 func_004BE8A0 */
int func_004BE8A0(int arg0, int arg1)
{
    func_004BE810();
    func_004BE8D3(arg0, arg1);
    return 0;
}

/* @draft 0x004BE8BC ff7 func_004BE8BC */
int func_004BE8BC(int arg0, int arg1)
{
    func_004C14B4(arg0, arg1);
    return 0;
}

/* @draft 0x004BE8D3 ff7 func_004BE8D3 */
void func_004BE8D3(int arg0, int arg1)
{
    S_004BE8D3_m4 *local_4i;

    D_00AEA1D8 = (int *)(func_005BED02((int)func_004C146D) * 32 + (int)&D_00BEDA50[0].f00);
    local_4i = (S_004BE8D3_m4 *)(func_005BEBC0((int)func_004C141B) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1C = 64;
    func_005BEBC0((int)func_004BE945);
    D_00AEDDD8 = arg0;
    D_00AEDDE0 = arg1;
    D_00AEDDDC = 0;
}

/* @draft 0x004BE945 ff7 func_004BE945 */
void func_004BE945(void)
{
    s16 *local_10g;
    int unused_Ck[2];
    int local_4i;

    local_10g = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *local_10g = 0xffff;
    func_005D2D70(D_00AEDDE0, D_00BD2828[D_00AEDDE0].f2B, (P_00BADF18 *)&D_00AEDC10);
    D_00AEDC16 = D_00BD2828[D_00AEDDE0].f12;
    local_10g = (s16 *)(func_005BED02((int)func_004BEA7B) * 32 + (int)&D_00BEDA50[0].f00);
    func_005BFE39(D_00AEDDD8, (S_005BFE39_C *)((int)local_10g + 4));
    for (local_4i = 0; local_4i < 10; local_4i++) {
        *(Block8 *)((char *)D_00AF2A30 + local_4i * 8) = *(Block8 *)((char *)D_00BD2828 + local_4i * 6892 + 358);
        *(Block8 *)((char *)D_00AF2A80 + local_4i * 8) = *(Block8 *)((char *)D_00BD2828 + local_4i * 6892 + 350);
        D_00AF2AD0[local_4i] = D_00BD2828[local_4i].f25;
        D_00AEDC18[local_4i].f00 = 0xffff;
        D_00AEDC18[local_4i].f02 = 0;
    }
}

/* @draft 0x004BEA7B ff7 func_004BEA7B */
void func_004BEA7B(void)
{
    int local_4Cm;
    S_004BEA7B_m48 *local_48h;
    S_004BEA7B_m44 *local_44e;
    int local_40;
    int local_3Ch;
    int local_38b;
    s16 local_34a[2];
    s16 local_30n;
    S_004BEA7B_m2C *local_2Co;
    int local_28m[10];

    if (D_00AEDDDC & 0x40000000) {
    } else if (D_00DB2454) {
    } else {
        local_48h = (S_004BEA7B_m48 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
        if (!local_48h->f02) {
            func_0073BEB3(386, 0);
        }
        if (local_48h->f02 == 24) {
            local_38b = 0x1333;
            local_44e = (S_004BEA7B_m44 *)(func_005BEBC0((int)func_004C124C) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_44e + 4) = *(Block8 *)&D_00AEDC10;
            local_44e->f0C = 0;
            local_44e->f0E = 300;
            local_44e->f16 = local_38b / 5;
            local_44e->f14 = local_44e->f16;
            local_44e->f1A = local_38b / 6;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_48h + 4)), 304);
        }
        if (local_48h->f02 == 30) {
            local_44e = (S_004BEA7B_m44 *)(func_005BEBC0((int)func_004C10F5) * 32 + (int)&D_00BECDC8[0].f00);
            local_34a[0] = 0;
            local_34a[1] = 0;
            local_30n = 0xfdd5;
            func_004C018F(D_00AEDDE0, -1, (P_009E5084 *)(int)local_34a, (P_00BADF18 *)((int)local_44e + 4));
            local_44e->f14 = 0x1ccc;
        }
        if (local_48h->f02 == 37) {
            local_2Co = (S_004BEA7B_m2C *)(func_005BED02((int)func_004BF081) * 32 + (int)&D_00BEDA50[0].f00);
            local_34a[0] = 0;
            local_34a[1] = 0;
            local_30n = 0;
            func_004C018F(D_00AEDDE0, -1, (P_009E5084 *)(int)local_34a, (P_00BADF18 *)&D_00AEDC10);
            *(Block8 *)((char *)local_2Co + 4) = *(Block8 *)&D_00AEDC10;
            local_2Co->f0C = (local_48h->f04 - *(s16 *)&D_00AEDC10) / 10 * 2;
            local_2Co->f10 = (local_48h->f08 - *(s16 *)&D_00AEDC14) / 10 * 2;
        }
        if (local_48h->f02 == 53) {
            func_005BFF63(32, 64, 386);
        } else if (local_48h->f02 == 105 || D_00AEDDDC & 0x20000000) {
            func_005BFF63(32, 64, 0);
        }
        if (local_48h->f02 == 37) {
            local_44e = (S_004BEA7B_m44 *)(func_005BED02((int)func_004C0255) * 32 + (int)&D_00BEDA50[0].f00);
            D_00AEDDD0 = D_00AEDC10;
            D_00AEDDD4 = D_00AEDC14;
            D_00AEDDD6 = 600;
        }
        if (local_48h->f02 == 60) {
            for (local_38b = 0; local_38b < 10; local_38b++) {
                if (D_00AEDDD8 & 1 << local_38b) {
                    local_4Cm = 0;
                    for (local_3Ch = 0; local_3Ch < 10; local_3Ch++) {
                        if (local_38b == local_3Ch) {
                            continue;
                        }
                        if (D_00BD2828[local_38b].f166 != D_00BD2828[local_3Ch].f166) {
                            continue;
                        }
                        if (D_00BD2828[local_38b].f16A != D_00BD2828[local_3Ch].f16A) {
                            continue;
                        }
                        local_28m[local_4Cm] = local_3Ch;
                        local_4Cm++;
                    }
                    local_44e = (S_004BEA7B_m44 *)(func_005BED02((int)func_004C0648) * 32 + (int)&D_00BEDA50[0].f00);
                    local_44e->f14 = local_38b;
                    local_44e->f1A = D_00BEE1D0 & 1 << local_38b;
                    for (local_3Ch = 0; local_3Ch < local_4Cm; local_3Ch++) {
                        local_40 = local_28m[local_3Ch];
                        if (D_00AEDC18[local_40].f00 < 0) {
                            continue;
                        }
                        local_44e->f16 = D_00AEDC18[local_40].f00;
                        break;
                    }
                    if (local_3Ch >= local_4Cm) {
                        local_44e->f06 = -(rand() % 30 + 40);
                        local_44e->f0C = 0;
                        local_44e->f0E = rand() % 34 + 28;
                        if (local_44e->f06 & 1) {
                            local_44e->f0E = -local_44e->f0E;
                        }
                        local_44e->f16 = rand() % 7 + 1;
                        local_44e->f1C = 0;
                        func_005D2D70(local_38b, D_00BD2828[local_38b].f35, (P_00BADF18 *)(int)local_34a);
                        local_44e->f18 = local_34a[1];
                        D_00AEDC18[local_38b].f00 = local_44e->f16;
                        D_00AEDC18[local_38b].f02 = local_4Cm;
                        for (local_40 = 0; local_40 < local_4Cm; local_40++) {
                            *(int *)((char *)D_00AEDC18 + local_38b * 44 + local_40 * 4 + 4) = local_28m[local_40];
                        }
                    }
                }
            }
        }
        if (local_48h->f02 == 95) {
            for (local_38b = 0; local_38b < 10; local_38b++) {
                if (D_00AEDDD8 & 1 << local_38b) {
                    func_005C00C8(local_38b);
                }
            }
            D_00AEDDDC = 0x40000040;
        }
        if (local_48h->f02 == 110 && !(D_00AEDDDC & 0x20000000)) {
            for (local_38b = 0; local_38b < 10; local_38b++) {
                if (D_00AEDDD8 & 1 << local_38b) {
                    func_005C00C8(local_38b);
                }
            }
        }
        if (local_48h->f02 >= 120 || D_00AEDDDC & 0x20000000) {
            D_00AEDDDC |= ~0x7fffff3f;
            local_48h->f00 = 0xffff;
            func_0073BF7B(386, 15);
        }
        local_48h->f02++;
    }
}

/* @draft 0x004BF081 ff7 func_004BF081 */
void func_004BF081(void)
{
    S_004BF081_m54 *local_54j;
    int local_50g;
    int local_4Ck;
    int local_48f;
    int local_44c[10];
    int local_1Ch;
    int local_18c;
    int local_14p;
    int local_10a;
    S_004BF081_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = (S_004BF081_mC *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (!(D_00AEDDE4 & 1)) {
        D_00AEDDE4 |= 1;
        D_00AEDC00 = func_00660AC0(0);
    }
    if (!local_Cj->f02 && !D_00DB2454) {
        func_004BF7D7();
    }
    if (local_Cj->f02 < 10) {
        local_10a = local_Cj->f02 * 128 / 10;
    } else if (local_Cj->f02 >= 54) {
        local_10a = 128 - (local_Cj->f02 - 54) * 128 / 12;
    } else {
        local_10a = 128;
    }
    if (!D_00DB2454) {
        local_8h = local_Cj->f02;
        if (local_8h < 17) {
            local_18c = (local_8h << 12) / 17;
            local_50g = (local_18c * 790 >> 12) + 10;
            local_4i = (local_18c * 500 >> 12) + 600;
            local_48f = (local_18c * 200 >> 12) + 50;
            local_14p = 0xe00;
        } else {
            local_8h -= 17;
            if (local_8h < 10) {
                local_Cj->f04 += local_Cj->f0C;
                local_Cj->f08 += local_Cj->f10;
                local_Cj->f0C -= local_Cj->f0C >> 3;
                local_Cj->f10 -= local_Cj->f10 >> 3;
                local_18c = (local_8h << 12) / 10;
                local_50g = (local_18c * 0x708 >> 12) + 800;
                local_4i = (local_18c * 1000 >> 12) + 0x44c;
                local_48f = (local_18c * 250 >> 12) + 250;
                local_14p = (local_18c * -0x500 >> 12) + 0xe00;
            } else {
                local_8h -= 10;
                if (local_8h < 22) {
                    local_18c = (local_8h << 12) / 22;
                    local_50g = (local_18c * 0x1900 >> 12) + 0xa28;
                    local_4i = (local_18c * 0x7d0 >> 12) + 0x834;
                    local_48f = (local_18c * 0x4b0 >> 12) + 500;
                    local_14p = (local_18c * -992 >> 12) + 0x900;
                } else {
                    local_8h -= 22;
                    if (local_8h < 17) {
                        local_18c = (local_8h << 12) / 17;
                        local_50g = (local_18c * -0xfa0 >> 12) + 0x2328;
                        local_4i = (local_18c * -0x8fc >> 12) + 0x1004;
                        local_48f = (local_18c * -800 >> 12) + 0x6a4;
                        local_14p = (local_18c * 0x400 >> 12) + 0x520;
                    } else {
                        local_Cj->f00 = 0xffff;
                        return;
                    }
                }
            }
        }
        func_004BFDAC(local_50g, local_4i, local_48f, local_14p);
    }
    D_00821CA2 = local_Cj->f04;
    D_00821CAA = local_Cj->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00821C90, (S_00660E0B_8 *)(int)local_44c);
    func_00663133((S_00663133_8 *)(int)local_44c);
    func_006631C7((S_00660E0B_8 *)(int)local_44c);
    func_00666D40();
    func_004BF9EE(local_Cj->f02 * 128, local_10a);
    *(Block8 *)&D_00AEDDD0 = *(Block8 *)((char *)local_Cj + 4);
    D_00AEDDD6 = local_4i;
    if (!D_00DB2454) {
        if (local_Cj->f02 >= 32 && local_Cj->f02 <= 54) {
            for (local_1Ch = 0; local_1Ch < 3; local_1Ch++) {
                if (D_00BD2798 > 50) {
                    break;
                }
                local_54j = (S_004BF081_m54 *)(func_005BED02((int)func_004BF5B7) * 32 + (int)&D_00BEDA50[0].f00);
                local_4Ck = rand() % 0x1000;
                local_18c = (local_4i >> 1) + rand() % (local_4i >> 1);
                local_54j->f04 = local_Cj->f04 + (func_00661FBD(local_4Ck) * local_4i >> 12);
                local_54j->f06 = local_Cj->f06;
                local_54j->f08 = local_Cj->f08 - (func_00661FF8(local_4Ck) * local_4i >> 12);
                local_54j->f0E = -(rand() % 108 + 38);
                local_54j->f18 = 0;
                local_54j->f14 = 0;
                local_54j->f16 = rand() % 230 + 64;
                local_54j->f1A = rand() % 180 + 48;
                local_54j->f1C = rand() % 0x580 + 608;
                local_54j->f1E = local_54j->f1C % 3;
            }
        }
        local_Cj->f02++;
    }
}

/* @draft 0x004BF5B7 ff7 func_004BF5B7 */
void func_004BF5B7(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    s16 local_20g[2];
    s16 local_1Ch;
    S_004BF5B7_m18 *local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_18b = (S_004BF5B7_m18 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_20g[0] = local_18b->f14;
    local_20g[1] = 0;
    local_1Ch = local_18b->f18;
    func_0066239E((P_00B3F1F0 *)(int)local_20g, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_18b->f04;
    *(int *)((char *)local_30 + 6) = local_18b->f06;
    *(int *)((char *)local_28f + 2) = local_18b->f08;
    local_8h = local_18b->f1C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(D_00821C70[local_18b->f1E], D_00AF2AE0);
    local_14p->f04 = 0;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_18b->f02 >= 14) {
        local_14p->f04 |= 8;
        local_14p->f0A = 128 - (local_18b->f02 - 14) * 21;
        local_14p->f00 = func_00688905(D_00821C80[local_18b->f1E], D_00AF2AE0);
    }
    D_00AEDC08 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00AEDC08);
    if (local_18b->f02 >= 20) {
        local_18b->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_18b->f06 += local_18b->f0E;
        local_18b->f0E += local_18b->f0E >> 3;
        local_18b->f14 += local_18b->f16;
        local_18b->f18 += local_18b->f1A;
        local_18b->f02++;
    }
}

/* @draft 0x004BF7D7 ff7 func_004BF7D7 */
void func_004BF7D7(void)
{
    S_004BF7D7_m30 *local_30k;
    int local_2Ck;
    u8 local_28i;
    u8 local_24g;
    s16 local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    int unused_10k;
    int local_Cj;
    u8 local_8h;
    u8 local_4i;

    local_20d = 0x3ff0;
    for (local_14p = 0; local_14p < 15; local_14p++) {
        local_2Ck = local_14p;
        local_Cj = (local_2Ck << 12) / 16;
        local_4i = 254 - (local_Cj * 254 >> 12);
        local_Cj = (local_2Ck + 1 << 12) / 16;
        local_8h = 254 - (local_Cj * 254 >> 12);
        for (local_18c = 0; local_18c < 16; local_18c++) {
            local_2Ck = local_18c % 8;
            if (local_2Ck < 4) {
                local_24g = local_2Ck * 16;
                local_28i = local_24g + 15;
            } else {
                local_2Ck = 8 - local_2Ck;
                local_24g = local_2Ck * 16 - 1;
                local_28i = local_24g - 15;
            }
            for (local_1Ch = 0; local_1Ch < 2; local_1Ch++) {
                local_30k = (S_004BF7D7_m30 *)((int)D_00AEDDF0 + local_14p * 0x500 + local_18c * 80 + local_1Ch * 40);
                local_30k->f00 = 0x9000000;
                local_30k->f04 = 0x2e808080;
                local_30k->f1C = local_24g;
                local_30k->f0C = local_24g;
                local_30k->f24 = local_28i;
                local_30k->f14 = local_28i;
                local_30k->f15 = local_8h;
                local_30k->f0D = local_8h;
                local_30k->f25 = local_4i;
                local_30k->f1D = local_4i;
                local_30k->f0E = local_20d;
                local_30k->f16 = 172;
            }
        }
    }
    for (local_14p = 0; local_14p < 16; local_14p++) {
        D_00AF28F0[local_14p].f00 = 0;
        D_00AF28F0[local_14p].f02 = local_14p * 10 / 15;
        D_00AF28F0[local_14p].f04 = 0;
        D_00AF28F0[local_14p].f10 = 600;
    }
}

/* WHAT IT DOES: Draws a tube of 15 rings of 16 quads.
 * HOW: Two rows of 16 points are kept in the work memory and used in turn: each ring is made
 *      from a centre and a radius (D_00AF28F0) and turned 64 units back from the one before it.
 *      Quads come from one of two buffers that change each frame (D_00AF2AE4). One that cannot
 *      be projected is not drawn.
 * Entry: the turn of the first ring, the brightness.
 * Exit: nothing. */
/* @implements 0x004BF9EE ff7 func_004BF9EE */
void func_004BF9EE(int arg0, int arg1)
{
    int local_18;
    S_004BF9EE_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    if (!(D_00AF2ADC & 1)) {
        D_00AF2ADC |= 1;
        D_00AEDDE8 = (P_00AEDDE8 *)func_00660AC0(0);
    }
    local_10e = arg1 | arg1 << 8 | arg1 << 16 | 0x2e000000;
    *(Block8 *)D_00AEDDE8 = *(Block8 *)D_00AF28F0;
    local_4i = D_00AF28F0[0].f10;
    local_18 = 0;
    for (local_8g = 0; local_8g < 16; local_8g++) {
        ((RingWork *)D_00AEDDE8)->row[local_18][local_8g].x = D_00AEDDE8->f00 + (local_4i * func_00661FF8((local_8g << 12) / 16 + arg0) >> 12);
        ((RingWork *)D_00AEDDE8)->row[local_18][local_8g].y = D_00AEDDE8->f02;
        ((RingWork *)D_00AEDDE8)->row[local_18][local_8g].z = D_00AEDDE8->f04 + (local_4i * func_00661FBD((local_8g << 12) / 16 + arg0) >> 12);
    }
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(0, D_00AF2AE0));
    for (local_8g = 1; local_8g < 16; local_8g++) {
        *(Block8 *)D_00AEDDE8 = *(Block8 *)((char *)D_00AF28F0 + local_8g * 20);
        local_4i = D_00AF28F0[local_8g].f10;
        local_18 ^= 1;
        arg0 -= 64;
        for (local_Cg = 0; local_Cg < 16; local_Cg++) {
            ((RingWork *)D_00AEDDE8)->row[local_18][local_Cg].x = D_00AEDDE8->f00 + (local_4i * func_00661FF8((local_Cg << 12) / 16 + arg0) >> 12);
            ((RingWork *)D_00AEDDE8)->row[local_18][local_Cg].y = D_00AEDDE8->f02;
            ((RingWork *)D_00AEDDE8)->row[local_18][local_Cg].z = D_00AEDDE8->f04 + (local_4i * func_00661FBD((local_Cg << 12) / 16 + arg0) >> 12);
        }
        for (local_Cg = 0; local_Cg < 16; local_Cg++) {
            local_14g = (S_004BF9EE_m14 *)&((RingQuad (*)[16][2])D_00AEDDF0)[local_8g - 1][local_Cg][D_00AF2AE4];
            D_00AEDDE8->f110 = func_0066767F((P_00A2AB88 *)&((RingWork *)D_00AEDDE8)->row[local_18][local_Cg], (S_006672BF_C *)&((RingWork *)D_00AEDDE8)->row[local_18][(local_Cg + 1) % 16], (S_006672BF_10 *)&((RingWork *)D_00AEDDE8)->row[local_18 ^ 1][local_Cg], (S_006672BF_14 *)&((RingWork *)D_00AEDDE8)->row[local_18 ^ 1][(local_Cg + 1) % 16], (int)D_00AEDDE8 + 276, (int *)((int)D_00AEDDE8 + 280));
            if (!(D_00AEDDE8->f118 & 0x60000)) {
                local_14g->f04 = local_10e;
                func_00669EEE((S_00669EEE_m64 *)local_14g);
            }
        }
    }
    D_00AF2AE4 ^= 1;
}

/* @draft 0x004BFDAC ff7 func_004BFDAC */
void func_004BFDAC(int arg0, int arg1, int arg2, int arg3)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    if (!(D_00AEDC04 & 1)) {
        D_00AEDC04 |= 1;
        D_00AEA1DC = (P_00BADF18 *)func_00660AC0(0);
    }
    for (local_8e = 15; local_8e >= 0; local_8e--) {
        local_10i = (local_8e << 12) / 15;
        if (local_8e > 0) {
            D_00AF28F0[local_8e].f08 = D_00AF28F0[local_8e - 1].f08 + rand() % 32 + (-16);
            D_00AF28F0[local_8e].f0A = D_00AF28F0[local_8e - 1].f0A + rand() % 32 + (-16);
            D_00AF28F0[local_8e].f0C = D_00AF28F0[local_8e - 1].f0C + rand() % 32 + (-16);
        } else {
            D_00AF28F0[local_8e].f08 = D_00AF2AE8;
            D_00AF28F0[local_8e].f0A = D_00AF2AEA;
            D_00AF28F0[local_8e].f0C = D_00AF2AEC;
            D_00AF2AF0 += rand() % 256 - 128;
            D_00AF2AF2 += rand() % 256 - 128;
            D_00AF2AF4 += rand() % 256 - 128;
            D_00AF2AE8 += func_00661FF8(D_00AF2AF0) * 512 >> 12;
            D_00AF2AEA += func_00661FF8(D_00AF2AF2) * 512 >> 12;
            D_00AF2AEC += func_00661FF8(D_00AF2AF4) * 512 >> 12;
        }
        D_00AEA1DC->f00 = func_00661FF8(D_00AF28F0[local_8e].f08) * 512 >> 12;
        D_00AEA1DC->f02 = func_00661FF8(D_00AF28F0[local_8e].f0A) * 512 >> 12;
        D_00AEA1DC->f04 = func_00661FF8(D_00AF28F0[local_8e].f0C) * 512 >> 12;
        func_00662598((P_009E5084 *)D_00AEA1DC, (S_005D2B8F_C *)((int)D_00AEA1DC + 24));
        D_00AEA1DC->f00 = arg2 * ((local_10i * 0xe00 >> 12) + 512) >> 12;
        D_00AEA1DC->f02 = 0;
        D_00AEA1DC->f04 = 0;
        func_006617FF((S_005D2B8F_C *)((int)D_00AEA1DC + 24), (P_009E5084 *)D_00AEA1DC, D_00AEA1DC);
        D_00AF28F0[local_8e].f00 = D_00AEA1DC->f00;
        D_00AF28F0[local_8e].f02 = -(arg0 * local_10i >> 12) + (D_00AEA1DC->f02 >> 4);
        D_00AF28F0[local_8e].f04 = D_00AEA1DC->f04;
        local_4i = func_00661FF8(local_10i * 0x800 >> 12);
        for (local_Cd = 0; local_Cd < 1; local_Cd++) {
            local_4i = func_00661FF8(local_4i / 4);
        }
        D_00AF28F0[local_8e].f10 = arg1 * (0x1000 - ((0x1000 - arg3) * local_4i >> 12)) >> 12;
    }
}

/* @draft 0x004C018F ff7 func_004C018F */
void func_004C018F(int arg0, int arg1, P_009E5084 *arg2, P_00BADF18 *arg3)
{
    int local_68g[8];
    s16 local_48e[2];
    s16 local_44c;
    int local_40c[8];
    int local_20a[4];
    int local_10o[2];
    int local_8i[2];

    func_00429328(arg0, arg1, (S_00663133_8 *)(int)local_20a);
    local_48e[0] = *(int *)((char *)local_10o + 2) - D_00BEE1F2;
    local_48e[1] = *(int *)((char *)local_10o + 6) - D_00BEE1F6;
    local_44c = *(int *)((char *)local_8i + 2) - D_00BEE1FA;
    func_00663251((int)D_00BEE1E0, (S_00663133_8 *)(int)local_40c);
    func_006617FF((S_005D2B8F_C *)(int)local_40c, (P_009E5084 *)(int)local_48e, (P_00BADF18 *)(int)local_48e);
    func_00661AF5((S_005D2B8F_C *)(int)local_40c, (S_005D2B8F_C *)(int)local_20a, (S_00663133_8 *)(int)local_68g);
    func_006617FF((S_005D2B8F_C *)(int)local_68g, arg2, arg3);
    arg3->f00 += local_48e[0];
    arg3->f02 += local_48e[1];
    arg3->f04 += local_44c;
}

/* @draft 0x004C0255 ff7 func_004C0255 */
void func_004C0255(void)
{
    S_004C0255_m1C *local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int unused_8n;
    int local_4i;

    local_1Ck = (S_004C0255_m1C *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00821CB0 = func_00688985(1, D_00AF2AE0);
    D_00821CB4 = func_00688945(1, D_00AF2AE0);
    for (local_4i = 0; local_4i < 140; local_4i++) {
        if (D_00AECEE0[local_4i].f00) {
            D_00821CBC = D_00AECEE0[local_4i].f02 * 2;
            func_005D2AB4((P_009E5084 *)(local_4i * 24 + (int)&D_00AECEE0[0].f04), D_00AECEE0[local_4i].f16, -(D_00AECEE0[local_4i].f16 >> 3));
            D_00AEDC08 = func_005D1F6B((S_005D1F6B_8 *)&D_00821CB0, D_00BD27D8 + 112, 12, D_00AEDC08);
            if (!D_00DB2454) {
                D_00AECEE0[local_4i].f04 += D_00AECEE0[local_4i].f0C;
                D_00AECEE0[local_4i].f08 += D_00AECEE0[local_4i].f10;
                D_00AECEE0[local_4i].f0C -= D_00AECEE0[local_4i].f0C >> 3;
                D_00AECEE0[local_4i].f10 -= D_00AECEE0[local_4i].f10 >> 3;
                if (D_00AECEE0[local_4i].f02 >= 7) {
                    D_00AECEE0[local_4i].f00 = 0;
                }
                D_00AECEE0[local_4i].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_1Ck->f02 >= 75) {
            local_1Ck->f00 = 0xffff;
        }
        if (local_1Ck->f02 < 65) {
            local_10c = (D_00AEDDD6 / 3 << 12) / 256;
            for (local_4i = 0; local_4i < 9; local_4i++) {
                for (local_Ch = 0; local_Ch < 140 && D_00AECEE0[local_Ch].f00; local_Ch++) {
                }
                if (local_Ch >= 140) {
                    break;
                }
                D_00AECEE0[local_Ch].f00 = 1;
                D_00AECEE0[local_Ch].f02 = 0;
                local_14d = rand() % 0x1000;
                local_18f = D_00AEDDD6 + rand() % (D_00AEDDD6 >> 2);
                D_00AECEE0[local_Ch].f04 = *(s16 *)&D_00AEDDD0 + (func_00661FBD(local_14d) * local_18f >> 12);
                D_00AECEE0[local_Ch].f06 = 0;
                D_00AECEE0[local_Ch].f08 = *(s16 *)&D_00AEDDD4 - (func_00661FF8(local_14d) * local_18f >> 12);
                local_18f = rand() % 50 + local_1Ck->f02 * 8 + 60;
                D_00AECEE0[local_Ch].f0C = func_00661FBD(local_14d) * local_18f >> 12;
                D_00AECEE0[local_Ch].f10 = -(func_00661FF8(local_14d) * local_18f >> 12);
                local_14d = rand() % 0xa00 + local_1Ck->f02 * 8 + 0x800;
                D_00AECEE0[local_Ch].f16 = local_10c * local_14d >> 12;
            }
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x004C0648 ff7 func_004C0648 */
void func_004C0648(void)
{
    S_004C0648_m14 *local_14i;
    S_004C0648_m10 *local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    if (D_00DB2454) {
        return;
    }
    local_14i = (S_004C0648_m14 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_4i = local_14i->f14;
    if (local_14i->f1C < local_14i->f16) {
        local_14i->f1C++;
        if (local_14i->f1C == local_14i->f16 && D_00AEDC18[local_4i].f00 > 0) {
            D_00BD2828[local_4i].f25 |= 0x11;
            for (local_8f = 0; local_8f < D_00AEDC18[local_4i].f02; local_8f++) {
                local_Cf = *(int *)((char *)D_00AEDC18 + local_4i * 44 + local_8f * 4 + 4);
                D_00BD2828[local_Cf].f25 |= 0x11;
            }
        }
    } else if (D_00AEDDDC & 0x20000000) {
        local_14i->f00 = 0xffff;
    } else {
        if (D_00AEDDDC & 0x40000000) {
            return;
        }
        if (D_00AEDC18[local_4i].f00 > 0) {
            if (local_14i->f02 < 35 && D_00BD2828[local_4i].f168 > -0x2710) {
                D_00BD2828[local_4i].f168 += local_14i->f06;
                local_14i->f06 += local_14i->f06 / 6;
                D_00BD2828[local_4i].f160 += local_14i->f0C;
                local_14i->f0C += local_14i->f0E;
                local_14i->f0E += local_14i->f0E >> 4;
            } else if (local_14i->f02 >= 35 && !local_14i->f1A) {
                if (local_14i->f02 == 35) {
                    local_14i->f06 = D_00BD2828[local_4i].f168;
                    local_14i->f0A = local_14i->f06 / 10;
                }
                local_14i->f06 -= local_14i->f0A;
                D_00BD2828[local_4i].f168 = local_14i->f06 + local_14i->f18;
                D_00BD2828[local_4i].f162 = 0x800;
                D_00BD2828[local_4i].f160 += local_14i->f0C;
                local_14i->f0C += local_14i->f0E;
                local_14i->f0E -= local_14i->f0E >> 3;
            }
            for (local_8f = 0; local_8f < D_00AEDC18[local_4i].f02; local_8f++) {
                local_Cf = *(int *)((char *)D_00AEDC18 + local_4i * 44 + local_8f * 4 + 4);
                *(Block8 *)((char *)D_00BD2828 + local_Cf * 6892 + 358) = *(Block8 *)((char *)D_00BD2828 + local_4i * 6892 + 358);
                *(Block8 *)((char *)D_00BD2828 + local_Cf * 6892 + 350) = *(Block8 *)((char *)D_00BD2828 + local_4i * 6892 + 350);
            }
        }
        if (local_14i->f02 >= 45) {
            if (!local_14i->f1A && D_00AEDC18[local_4i].f00 > 0) {
                local_10d = (S_004C0648_m10 *)(func_005BEBC0((int)func_004C0CD3) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_10d + 4) = *(Block8 *)((char *)D_00AF2A30 + local_4i * 8);
                local_10d->f06 = 0;
                local_10d->f0C = 90;
                local_10d->f0E = 70;
                local_10d->f14 = D_00BD2828[local_4i].f12 / 3 * 2;
                local_10d->f16 = local_10d->f14 >> 3;
                local_10d->f18 = 2;
                local_10d->f1A = 10;
                local_10d->f10 = local_10d->f14 + 224;
                if (local_10d->f10 > 0x4f2) {
                    local_10d->f10 = 0x4f2;
                }
                local_10d->f1C = local_4i;
                for (local_8f = 0; local_8f < 48; local_8f++) {
                    *(s16 *)((char *)D_00AEA1E0 + local_4i * 1152 + local_8f * 24) = 0;
                }
                D_00BD2828[local_4i].f168 = D_00AF2A32[local_4i].f00;
                *(Block8 *)((char *)D_00BD2828 + local_4i * 6892 + 350) = *(Block8 *)((char *)D_00AF2A80 + local_4i * 8);
                if (!(D_00AF2AD0[local_4i] & 0x10)) {
                    D_00BD2828[local_4i].f25 &= 0xef;
                }
                if (!(D_00AF2AD0[local_4i] & 1)) {
                    D_00BD2828[local_4i].f25 &= 0xfe;
                }
                for (local_8f = 0; local_8f < D_00AEDC18[local_4i].f02; local_8f++) {
                    local_Cf = *(int *)((char *)D_00AEDC18 + local_4i * 44 + local_8f * 4 + 4);
                    D_00BD2828[local_Cf].f168 = D_00AF2A32[local_Cf].f00;
                    *(Block8 *)((char *)D_00BD2828 + local_Cf * 6892 + 350) = *(Block8 *)((char *)D_00AF2A80 + local_Cf * 8);
                    if (!(D_00AF2AD0[local_Cf] & 0x10)) {
                        D_00BD2828[local_Cf].f25 &= 0xef;
                    }
                    if (!(D_00AF2AD0[local_Cf] & 1)) {
                        D_00BD2828[local_Cf].f25 &= 0xfe;
                    }
                }
                func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_10d + 4)), 166);
            }
            local_14i->f00 = 0xffff;
        }
        local_14i->f02++;
    }
}

/* @draft 0x004C0CD3 ff7 func_004C0CD3 */
void func_004C0CD3(void)
{
    S_004C0CD3_m20 *local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int unused_Cl;
    S_004C0CD3_m8 *local_8g;
    int local_4i;

    local_20k = (S_004C0CD3_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = (S_004C0CD3_m8 *)(local_20k->f1C * 0x480 + (int)&D_00AEA1E0[0].f00);
    D_00821CC0 = func_00688985(1, D_00AF2AE0);
    D_00821CC4 = func_00688945(1, D_00AF2AE0);
    for (local_4i = 0; local_4i < 48; local_4i++) {
        if (local_8g[local_4i].f00) {
            D_00821CCC = local_8g[local_4i].f02;
            func_005D2AB4((P_009E5084 *)((int)local_8g + local_4i * 24 + 4), local_8g[local_4i].f16, -(local_8g[local_4i].f16 >> 3));
            D_00AEDC08 = func_005D1F6B((S_005D1F6B_8 *)&D_00821CC0, D_00BD27D8 + 112, 12, D_00AEDC08);
            if (!D_00DB2454) {
                local_8g[local_4i].f04 += local_8g[local_4i].f0C;
                local_8g[local_4i].f08 += local_8g[local_4i].f10;
                local_8g[local_4i].f0C -= local_8g[local_4i].f0C >> 3;
                local_8g[local_4i].f10 -= local_8g[local_4i].f10 >> 3;
                if (local_8g[local_4i].f02 >= 15) {
                    local_8g[local_4i].f00 = 0;
                }
                local_8g[local_4i].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_20k->f02 >= 20) {
            local_20k->f00 = 0xffff;
        }
        if (local_20k->f02 < local_20k->f18) {
            local_14e = (local_20k->f10 << 12) / 256;
            for (local_4i = 0; local_4i < local_20k->f1A; local_4i++) {
                for (local_10c = 0; local_10c < 48 && local_8g[local_10c].f00; local_10c++) {
                }
                if (local_10c >= 48) {
                    break;
                }
                local_8g[local_10c].f00 = 1;
                local_8g[local_10c].f02 = 0;
                local_18g = rand() % 0x1000;
                local_1Cl = local_20k->f14 + rand() % local_20k->f16;
                local_8g[local_10c].f04 = local_20k->f04 + (func_00661FBD(local_18g) * local_1Cl >> 12);
                local_8g[local_10c].f06 = local_20k->f06;
                local_8g[local_10c].f08 = local_20k->f08 - (func_00661FF8(local_18g) * local_1Cl >> 12);
                local_1Cl = local_20k->f0C + rand() % local_20k->f0E + (local_20k->f14 >> 4);
                local_8g[local_10c].f0C = func_00661FBD(local_18g) * local_1Cl >> 12;
                local_8g[local_10c].f10 = -(func_00661FF8(local_18g) * local_1Cl >> 12);
                local_18g = rand() % 0xb00 + 0x600;
                local_8g[local_10c].f16 = local_14e * local_18g >> 12;
            }
        }
        local_20k->f02++;
    }
}

/* @draft 0x004C10F5 ff7 func_004C10F5 */
void func_004C10F5(void)
{
    int local_40k[8];
    S_004C10F5_m20 *local_20i;
    s16 local_1Cj[2];
    s16 local_18e;
    S_005D1B14_8 *local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_20i = (S_004C10F5_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Cj[0] = 0;
    local_1Cj[1] = 0;
    local_18e = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cj, (S_00663133_8 *)(int)local_40k);
    local_8h = local_20i->f14 * D_00821CE0[local_20i->f02] >> 12;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10);
    func_005D2A15((P_009E5084 *)((int)local_20i + 4), -(local_20i->f14 >> 3), (S_005D2B8F_C *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14b = (S_005D1B14_8 *)func_00660AC0(0);
    local_14b->f00 = func_00688905(2, D_00AF2AE0);
    local_14b->f04 = 136;
    local_14b->f08 = 0;
    local_14b->f0A = 0;
    local_14b->f0C = 0;
    local_14b->f0E = 0;
    D_00AEDC08 = func_005D1B14(local_14b, D_00BD27D8 + 112, 12, D_00AEDC08);
    if (local_20i->f02 >= 3) {
        local_20i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20i->f02++;
    }
}

/* @draft 0x004C124C ff7 func_004C124C */
void func_004C124C(void)
{
    int local_48j[8];
    S_004C124C_m28 *local_28h;
    s16 local_24f[2];
    s16 local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_28h = (S_004C124C_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_24f[0] = 0;
    local_24f[1] = 0;
    local_20g = local_28h->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_24f, (S_00663133_8 *)(int)local_48j);
    local_8h = local_28h->f14;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_48j, (P_00A97BB4 *)(int)&local_10a);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18b = 0xfdd5;
    func_004C018F(D_00AEDDE0, -1, (P_009E5084 *)(int)local_1Ch, (P_00BADF18 *)((int)local_28h + 4));
    func_005D2A15((P_009E5084 *)((int)local_28h + 4), -(local_28h->f14 >> 3), (S_005D2B8F_C *)(int)local_48j);
    func_00663133((S_00663133_8 *)(int)local_48j);
    func_006631C7((S_00660E0B_8 *)(int)local_48j);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(3, D_00AF2AE0);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    D_00AEDC08 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00AEDC08);
    if (local_28h->f02 >= 12) {
        local_28h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_28h->f0C += local_28h->f0E;
        if (local_28h->f02 < 5) {
            local_28h->f14 += local_28h->f16;
        }
        if (local_28h->f02 >= 6) {
            local_28h->f14 -= local_28h->f1A;
        }
        local_28h->f02++;
    }
}

/* @draft 0x004C141B ff7 func_004C141B */
void func_004C141B(void)
{
    S_004C141B_m4 *local_4i;

    local_4i = (S_004C141B_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00AEDDDC & local_4i->f1C) {
        local_4i->f02++;
        if (local_4i->f02 > 5) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C146D ff7 func_004C146D */
void func_004C146D(void)
{
    D_00AEDC08 = !D_00BE3EF8 ? D_00AEDC0C : (S_0044246C_m50 *)((int)D_00AEDC0C + 0xe000);
    if (D_00AEDDDC < 0) {
        *D_00AEA1D8 = -1;
    }
}

/* @draft 0x004C14B4 ff7 func_004C14B4 */
void func_004C14B4(int arg0, int arg1)
{
    S_004C14B4_m4 *local_4i;

    local_4i = (S_004C14B4_m4 *)(func_005BEBC0((int)func_004C141B) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1C = 128;
    D_00AEDDDC &= ~0x40000000;
    if (arg0 == 1 << arg1) {
        D_00AEDDDC |= 0x20000000;
    }
    D_00AEDDD8 = arg0;
    D_00AEDDE0 = arg1;
}
