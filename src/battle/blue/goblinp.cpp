#include "game.h"

/* @draft 0x00572B00 ff7 func_00572B00 */
void func_00572B00(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B98B00) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008A1D48;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/goblinp", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B98B00, local_18e);
    }
}

/* @draft 0x00572B90 ff7 func_00572B90 */
void func_00572B90(int arg0, int arg1)
{
    func_00572B00();
    func_00572BAA(arg0, arg1);
}

/* @draft 0x00572BAA ff7 func_00572BAA */
void func_00572BAA(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B97628 = local_4i;
            }
        }
    }
    func_005BEBC0((int)func_00572C50);
    D_00B9762C = 0;
    func_005BFF63(32, func_005C00A2(arg0), 158);
}

/* @draft 0x00572C50 ff7 func_00572C50 */
void func_00572C50(void)
{
    S_00572C50_m8 *local_8a;
    int local_4i;

    local_8a = (S_00572C50_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    local_8a = (S_00572C50_m8 *)(func_005BEBC0((int)func_00572D57) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B97628, D_00BD2828[D_00B97628].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_4i = D_00BD2828[D_00B97628].f12 + 224;
    if (local_4i > 0x4f2) {
        local_4i = 0x4f2;
    }
    local_8a->f0C = local_4i;
    local_8a->f0E = local_8a->f0C * 2;
    local_8a->f10 = -(local_8a->f06 >> 1);
    local_8a->f12 = local_8a->f10 * 2 + local_8a->f10;
    local_8a->f14 = local_4i / 10 + 140;
    local_8a->f16 = local_4i / 8 + 55;
}

/* WHAT IT DOES: Runs one frame of the goblin punch effect: it starts the sparks, the shards and the
 * flash.
 * HOW: Frames 1 to 7 start one spark task each. Frames 8 to 10 write 18 shards each into the
 *      ring of 222 (D_00B97630), with a random direction and a speed that follows from it, and
 *      start their drawing task. Frame 9 also starts the flash. The slot is freed at frame 24.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x00572D57 ff7 func_00572D57 */
void func_00572D57(void)
{
    S_00572D57_m3C *local_3Cn;
    S_00572D57_m38 *local_38g;
    int local_34i;
    int local_30f;
    int local_2Cj;
    int local_28;
    int local_24e;
    int local_20c;
    int unused_1Co;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int unused_8l[2];

    if (D_00DB2454) {
        return;
    }
    local_3Cn = (S_00572D57_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_3Cn->f02 >= 1 && local_3Cn->f02 <= 7) {
        local_38g = (S_00572D57_m38 *)(func_005BEBC0((int)func_00573201) * 32 + (int)&D_00BECDC8[0].f00);
        local_38g->f04 = local_3Cn->f04 + rand() % local_3Cn->f0E - local_3Cn->f0C;
        local_38g->f06 = local_3Cn->f06 - rand() % local_3Cn->f12 + local_3Cn->f10;
        local_38g->f08 = local_3Cn->f08 + rand() % local_3Cn->f0E - local_3Cn->f0C;
        local_18a = (local_3Cn->f0C << 12) / 400;
        local_2Cj = rand() % 0x1000 + 0x800;
        local_38g->f0C = local_18a * local_2Cj >> 12;
        local_38g->f18 = local_3Cn->f02;
    }
    if (local_3Cn->f02 >= 8 && local_3Cn->f02 <= 10) {
        if (local_3Cn->f02 == 9) {
            func_005BFAB7(1);
        }
        if (local_3Cn->f02 == 10) {
            func_005BFBAC(4);
        }
        local_2Cj = D_00B9762C;
        local_38g = (S_00572D57_m38 *)(func_005BEBC0((int)func_00573314) * 32 + (int)&D_00BECDC8[0].f00);
        local_38g->f18 = local_2Cj;
        local_28 = rand() % local_3Cn->f0E - local_3Cn->f0C;
        local_24e = rand() % local_3Cn->f0E - local_3Cn->f0C;
        local_20c = rand() % local_3Cn->f0E - local_3Cn->f0C;
        for (local_18a = 0; local_18a < 18; local_18a++) {
            *(Block8 *)((char *)D_00B97630 + local_2Cj * 24) = *(Block8 *)((char *)local_3Cn + 4);
            local_14n = rand() % local_3Cn->f0E - local_3Cn->f0C + local_28;
            local_10o = rand() % local_3Cn->f0E - local_3Cn->f0C + local_24e;
            local_Ck = rand() % local_3Cn->f0E - local_3Cn->f0C + local_20c;
            func_00663370((P_00A21A58 *)(int)&local_14n, (P_00A21A58 *)(int)&local_14n);
            local_34i = local_14n + local_10o + local_Ck;
            local_30f = local_3Cn->f14 + (local_34i & 0x1f);
            D_00B97630[local_2Cj].f08 = local_14n * local_30f >> 12;
            D_00B97630[local_2Cj].f0A = local_10o * local_30f >> 12;
            D_00B97630[local_2Cj].f0C = local_Ck * local_30f >> 12;
            if (local_34i < 0) {
                local_30f = local_3Cn->f16 >> 1;
            } else {
                local_30f = 0;
            }
            local_30f += local_3Cn->f16 + (local_34i & 0xf) + (local_14n & 0xf);
            D_00B97630[local_2Cj].f10 = local_14n * local_30f >> 12;
            D_00B97630[local_2Cj].f12 = local_10o * local_30f >> 12;
            D_00B97630[local_2Cj].f14 = local_Ck * local_30f >> 12;
            D_00B97630[local_2Cj].f00 += D_00B97630[local_2Cj].f0A;
            D_00B97630[local_2Cj].f02 += D_00B97630[local_2Cj].f14;
            D_00B97630[local_2Cj].f04 += D_00B97630[local_2Cj].f08;
            local_2Cj++;
            if (local_2Cj >= 222) {
                local_2Cj = 0;
            }
        }
        D_00B9762C = local_2Cj;
    }
    if (local_3Cn->f02 == 9) {
        local_38g = (S_00572D57_m38 *)(func_005BEBC0((int)func_005735B2) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_38g + 4) = *(Block8 *)((char *)local_3Cn + 4);
        local_38g->f0C = (local_3Cn->f0C << 12) / 350;
    }
    if (local_3Cn->f02 == 9) {
        func_005C00C8(D_00B97628);
    }
    if (local_3Cn->f02 >= 24) {
        local_3Cn->f00 = 0xffff;
    }
    local_3Cn->f02++;
}

/* @draft 0x00573201 ff7 func_00573201 */
void func_00573201(void)
{
    S_00573201_m8 *local_8a;
    s16 local_4i;

    local_8a = (S_00573201_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_8a->f02) {
        local_4i = local_8a->f0C >> 1;
    } else {
        local_4i = local_8a->f0C;
    }
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_4i, 0);
    D_008A1D70 = func_00688985(1, D_00B98B00);
    D_008A1D74 = func_00688945(1, D_00B98B00);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A1D70, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_8a->f02 >= 1) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_8a->f18 == 2 || local_8a->f18 == 5) {
            if (local_8a->f02) {
                func_005BFBAC(1);
            } else {
                func_005BFAB7(1);
            }
        }
        local_8a->f02++;
    }
}

/* @draft 0x00573314 ff7 func_00573314 */
void func_00573314(void)
{
    S_00573314_m40 *local_40k;
    int unused_3Cf;
    int local_38f;
    int local_34e[5];
    S_00573314_m20 *local_20b;
    int local_1Cc;
    S_0044246C_m50 *local_18n;
    int unused_14h[4];
    int local_4i;

    local_40k = (S_00573314_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_18n = (S_0044246C_m50 *)(int)local_34e;
    local_20b = (S_00573314_m20 *)func_00660AC0(0);
    local_4i = local_40k->f02 * 512;
    func_00662E1F(0, 0, 0);
    local_20b->f10 = 0x1c1450;
    local_20b->f14 = (int)D_006050F0;
    func_0066BCF7((S_0066BCF7_8 *)((int)local_20b + 16), local_4i, (P_00A76A28 *)((int)local_20b + 24));
    func_0066BCF7((S_0066BCF7_8 *)((int)local_20b + 20), local_4i, (P_00A76A28 *)((int)local_20b + 28));
    *(u8 *)((char *)local_20b + 27) = 82;
    local_38f = local_40k->f18;
    for (local_1Cc = 0; local_1Cc < 18; local_1Cc++) {
        local_20b->f20 = D_00B97630[local_38f].f00 + D_00B97630[local_38f].f08;
        local_20b->f22 = D_00B97630[local_38f].f02 + D_00B97630[local_38f].f0A;
        local_20b->f24 = D_00B97630[local_38f].f04 + D_00B97630[local_38f].f0C;
        local_20b->f08 = func_00667605((P_00A9D7E0 *)(local_38f * 24 + (int)&D_00B97630[0].f00), (int)local_20b + 4, (int *)((int)local_20b + 12));
        func_0066762B((S_00667052_8 *)((int)local_20b + 32), (int)local_20b + 4, (int *)((int)local_20b + 12));
        local_18n->f00 = local_18n->f00 & 0xffffff | 0x4000000;
        local_18n->f04 = local_20b->f18;
        local_18n->f0C = local_20b->f1C;
        func_00669EEE((S_00669EEE_m64 *)local_18n);
        if (!D_00DB2454) {
            D_00B97630[local_38f].f00 += D_00B97630[local_38f].f10;
            D_00B97630[local_38f].f02 += D_00B97630[local_38f].f12;
            D_00B97630[local_38f].f04 += D_00B97630[local_38f].f14;
        }
        local_38f++;
        if (local_38f >= 222) {
            local_38f = 0;
        }
    }
    D_00C10118 = local_18n;
    if (local_40k->f02 >= 8) {
        local_40k->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_40k->f02++;
    }
}

/* @draft 0x005735B2 ff7 func_005735B2 */
void func_005735B2(void)
{
    S_005735B2_m8 *local_8a;
    int unused_4m;

    local_8a = (S_005735B2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A1D8C = local_8a->f02;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f0C, -(local_8a->f0C >> 2));
    D_008A1D80 = func_00688985(0, D_00B98B00);
    D_008A1D84 = func_00688945(0, D_00B98B00);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A1D80, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_8a->f02 >= 11) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_8a->f02++;
    }
}
