#include "game.h"

/* @draft 0x004CB090 ff7 func_004CB090 */
void func_004CB090(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B28868) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_00823188;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit3/h_moon", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B28868, local_18e);
    }
}

/* @draft 0x004CB120 ff7 func_004CB120 */
int func_004CB120(int arg0, int arg1)
{
    func_004CB090();
    func_0073BEB3(426, 0);
    func_004CB14B(arg0, arg1);
    return 0;
}

/* @draft 0x004CB14B ff7 func_004CB14B */
void func_004CB14B(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_005BEBC0((int)func_004CB196);
    D_00B28830 = arg0;
    D_00B28834 = arg1;
}

/* @draft 0x004CB196 ff7 func_004CB196 */
void func_004CB196(void)
{
    S_004CB196_m8 *local_8a;
    int local_4i;

    local_8a = (S_004CB196_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    local_8a = (S_004CB196_m8 *)(func_005BEBC0((int)func_004CB27D) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B28834, D_00BD2828[D_00B28834].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_4i = D_00BD2828[D_00B28834].f12 + 384;
    if (local_4i > 0x76c) {
        local_4i = 0x76c;
    }
    local_8a->f14 = local_4i;
    local_8a->f1C = 0;
    func_005BFF63(40, func_005C0035((P_009E5084 *)((int)local_8a + 4)), 296);
    func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_8a + 4)), 426);
}

/* @draft 0x004CB27D ff7 func_004CB27D */
void func_004CB27D(void)
{
    int local_70i[8];
    S_004CB27D_m50 *local_50j;
    S_004CB27D_m4C *local_4Cj;
    int local_48h;
    int local_44e;
    int local_40g;
    int local_3Cg;
    int unused_38n;
    int local_34e;
    int local_30b;
    int local_2Cf;
    int local_28p[4];
    int local_18a;
    int local_14n;
    int local_10o;
    int unused_Co;
    int local_8i;
    s16 local_4i;

    local_50j = (S_004CB27D_m50 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44e = D_00BE3808 - local_50j->f04;
    local_40g = 0;
    local_3Cg = D_00BE380C - local_50j->f08;
    func_00663370((P_00A21A58 *)(int)&local_44e, (P_00A21A58 *)&D_00B28858);
    local_8i = func_005D31B0((P_00A97BB4 *)D_008231F8, (P_00A97BB4 *)&D_00B28858, (P_00A21A58 *)(int)local_28p);
    func_005D3261(local_8i, (S_005D3261_C *)D_00B28838, (S_005D3261_10 *)(int)local_28p);
    local_18a = D_00BE3808 - local_50j->f04;
    local_14n = D_00BE380A - local_50j->f06;
    local_10o = D_00BE380C - local_50j->f08;
    func_00663370((P_00A21A58 *)(int)&local_18a, (P_00A21A58 *)(int)&local_18a);
    local_8i = func_005D31B0((P_00A97BB4 *)&D_00B28858, (P_00A97BB4 *)(int)&local_18a, (P_00A21A58 *)(int)local_28p);
    func_005D3261(local_8i, (S_005D3261_C *)(int)local_70i, (S_005D3261_10 *)(int)local_28p);
    func_00661BF4((S_005D2B8F_C *)(int)local_70i, (S_00660E0B_8 *)D_00B28838);
    if (D_00DB2454) {
    } else {
        if (local_50j->f02 == 2) {
            local_50j->f1C = 1;
            local_4Cj = (S_004CB27D_m4C *)(func_005BEBC0((int)func_004CB807) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4Cj + 4) = *(Block8 *)((char *)D_00BD2828 + D_00B28834 * 6892 + 358);
            local_4Cj->f06 += 0xf6a0;
            local_4Cj->f14 = local_50j->f14;
            local_4Cj->f16 = 0xc80;
        }
        if (local_50j->f02 >= 58 && local_50j->f02 <= 60) {
            local_48h = 0xc80;
            for (local_2Cf = 0; local_2Cf < 16; local_2Cf++) {
                local_4Cj = (S_004CB27D_m4C *)(func_005BEBC0((int)func_004CB68D) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_4Cj + 4) = *(Block8 *)((char *)D_00BD2828 + D_00B28834 * 6892 + 358);
                local_30b = rand() % 0x1000;
                local_34e = rand() % 80 + 200;
                local_4Cj->f04 += func_00661FF8(local_30b) * local_34e >> 12;
                local_4Cj->f08 += func_00661FBD(local_30b) * local_34e >> 12;
                local_34e = rand() % 50 + 80;
                local_4Cj->f0C = func_00661FF8(local_30b) * local_34e >> 12;
                local_4Cj->f10 = func_00661FBD(local_30b) * local_34e >> 12;
                local_34e = rand() % 0x600 + 0xa00;
                local_4Cj->f14 = local_48h * local_34e >> 12;
            }
        }
        if (local_50j->f02 < 8) {
            D_00BF7578 = 64;
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            local_4i = local_50j->f02 * 256;
        } else if (local_50j->f02 >= 62) {
            local_4i = 0x800 - (local_50j->f02 - 62) * 256;
        } else {
            local_4i = 0x800;
        }
        if (local_50j->f02 == 65) {
            for (local_2Cf = 0; local_2Cf < 10; local_2Cf++) {
                if (D_00B28830 & 1 << local_2Cf) {
                    func_005C00C8(local_2Cf);
                }
            }
        }
        if (local_50j->f02 >= 70) {
            local_4i = 0;
            D_00BF7578 = local_4i;
            local_50j->f00 = 0xffff;
            func_005BFF63(40, func_005C0035((P_009E5084 *)((int)local_50j + 4)), 0);
            func_0073BF7B(426, 15);
        }
        D_00BF757C = local_4i;
        local_50j->f02++;
    }
}

/* @draft 0x004CB68D ff7 func_004CB68D */
void func_004CB68D(void)
{
    S_004CB68D_m8 *local_8a;
    u8 local_4i;

    local_8a = (S_004CB68D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008231E4 = local_8a->f02;
    if (local_8a->f02 >= 9) {
        local_4i = 96 - (local_8a->f02 - 9) * 16;
    } else {
        local_4i = 96;
    }
    D_008231E2 = local_4i;
    D_008231E1 = D_008231E2;
    D_008231E0 = D_008231E1;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f14, -(local_8a->f14 >> 3));
    D_008231D8 = func_00688985(3, D_00B28868);
    D_008231DC = func_00688945(3, D_00B28868);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008231D8, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_8a->f02 >= 15) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_8a->f04 += local_8a->f0C;
        local_8a->f08 += local_8a->f10;
        local_8a->f0C -= local_8a->f0C >> 3;
        local_8a->f10 -= local_8a->f10 >> 3;
        local_8a->f02++;
    }
}

/* @draft 0x004CB807 ff7 func_004CB807 */
void func_004CB807(void)
{
    int local_48j[4];
    int local_38g[2];
    int local_30i[2];
    S_004CB807_m28 *local_28g;
    int unused_24p[2];
    S_004CBA58_8 *local_1Ch;
    s16 local_18c[2];
    s16 local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_28g = (S_004CB807_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18c[0] = 0;
    local_18c[1] = 0;
    local_14p = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_18c, (S_00663133_8 *)(int)local_48j);
    func_00661BF4((S_005D2B8F_C *)D_00B28838, (S_00660E0B_8 *)(int)local_48j);
    *(int *)((char *)local_38g + 2) = local_28g->f04 - (local_28g->f14 * D_00B28858 >> 12);
    *(int *)((char *)local_38g + 6) = local_28g->f06 - (local_28g->f14 * D_00B2885C >> 12);
    *(int *)((char *)local_30i + 2) = local_28g->f08 - (local_28g->f14 * D_00B28860 >> 12);
    local_8h = local_28g->f16;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_48j, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48j, (S_00660E0B_8 *)(int)local_48j);
    func_00663133((S_00663133_8 *)(int)local_48j);
    func_006631C7((S_00660E0B_8 *)(int)local_48j);
    func_00666D40();
    local_1Ch = (S_004CBA58_8 *)func_00660AC0(0);
    local_1Ch->f34 = 32;
    local_1Ch->f38 = local_28g->f02 * 128;
    if (local_28g->f02 <= 12) {
        local_1Ch->f30 = func_00661FBD(local_28g->f02 * 85);
        local_1Ch->f30 = local_1Ch->f30 * 0x800 >> 12;
        local_1Ch->f40 = 1;
    } else if (local_28g->f02 >= 49) {
        local_1Ch->f30 = func_00661FF8((local_28g->f02 - 49) * 64);
        local_1Ch->f30 = local_1Ch->f30 * 0x800 >> 12;
        local_1Ch->f40 = 1;
    } else {
        local_1Ch->f30 = 0;
        local_1Ch->f40 = 0;
    }
    if (local_28g->f02 < 8) {
        local_1Ch->f3C = local_28g->f02 * 12;
    } else if (local_28g->f02 >= 57) {
        local_1Ch->f3C = 96 - (local_28g->f02 - 57) * 12;
    } else {
        local_1Ch->f3C = 96;
    }
    func_004CBA58(local_1Ch);
    if (local_28g->f02 >= 65) {
        local_28g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_28g->f02++;
    }
}

/* @draft 0x004CBA58 ff7 func_004CBA58 */
void func_004CBA58(S_004CBA58_8 *arg0)
{
    int local_54j;
    int unused_50c;
    int local_4Ck[10];
    int local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    S_004CBA58_m10 *local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_4i = arg0->f3C << 16 | arg0->f3C * 256 | arg0->f3C;
    local_10a = (S_004CBA58_m10 *)(int)local_4Ck;
    arg0->f10 = 0xfc00;
    arg0->f12 = 0xfc00;
    arg0->f14 = 0;
    arg0->f18 = 0x400;
    arg0->f1A = 0xfc00;
    arg0->f1C = 0;
    arg0->f20 = 0xfc00;
    arg0->f22 = 0xfc08;
    arg0->f24 = 0;
    arg0->f28 = 0x400;
    arg0->f2A = 0xfc08;
    arg0->f2C = 0;
    local_1Ch = arg0->f38;
    local_Cj = arg0->f10;
    local_14p = arg0->f18;
    if (arg0->f30) {
        local_20d = func_00661FF8(local_1Ch);
        local_1Ch += arg0->f34;
        local_24g = arg0->f30 * local_20d >> 12;
    } else {
        local_24g = 0;
    }
    arg0->f10 += local_24g;
    arg0->f18 += local_24g;
    local_54j = 0x78080000;
    local_8h = 0x2c00ff;
    for (local_18c = 0; local_18c < 255; local_18c++) {
        if (arg0->f30) {
            local_20d = func_00661FF8(local_1Ch);
            local_1Ch += arg0->f34;
            local_24g = arg0->f30 * local_20d >> 12;
        } else {
            local_24g = 0;
        }
        arg0->f20 = local_Cj + local_24g;
        arg0->f28 = local_14p + local_24g;
        arg0->f08 = func_0066767F((P_00A2AB88 *)((int)arg0 + 16), (S_006672BF_C *)((int)arg0 + 24), (S_006672BF_10 *)((int)arg0 + 32), (S_006672BF_14 *)((int)arg0 + 40), (int)arg0 + 4, (int *)((int)arg0 + 12));
        arg0->f10 = arg0->f20;
        arg0->f18 = arg0->f28;
        arg0->f12 = arg0->f22;
        arg0->f1A = arg0->f2A;
        arg0->f22 += 8;
        arg0->f2A += 8;
        local_20d = local_18c * 256;
        local_10a->f0C = local_54j + local_20d;
        local_10a->f14 = local_8h + local_20d;
        local_10a->f1C = local_54j + local_20d + 256;
        local_10a->f24 = local_8h + local_20d + 256;
        local_10a->f04 = local_4i;
        local_10a->f00 = local_10a->f00 & 0xffffff | 0x9000000;
        if (arg0->f40) {
            *(u8 *)((char *)local_10a + 7) = 46;
            func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(1, D_00B28868));
        } else {
            *(u8 *)((char *)local_10a + 7) = 44;
            func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(0, D_00B28868));
        }
        func_00669EEE((S_00669EEE_m64 *)local_10a);
    }
    D_00C10118 = (S_0044246C_m50 *)local_10a;
}
