#include "game.h"

/* @draft 0x00513520 ff7 func_00513520 */
void func_00513520(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B433A0) {
        local_E4o = 10;
        local_4i = (S_00428FFC_mC *)D_00890100;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/MIZUFUKI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B433A0, local_18e);
    }
}

/* @draft 0x005135B0 ff7 func_005135B0 */
void func_005135B0(int arg0, int arg1)
{
    D_00B4339C = 0;
    func_005135CE(arg0, arg1);
}

/* @draft 0x005135CE ff7 func_005135CE */
void func_005135CE(int arg0, int arg1)
{
    func_00513520();
    func_005BFCAE(arg0, arg1, 4, (int)func_0051361B);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0xc00, 10);
}

/* @draft 0x0051361B ff7 func_0051361B */
void func_0051361B(int arg0, int arg1)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int unused_24a;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int unused_14;
    S_0051361B_m10 *local_10a;
    int unused_Cb;
    s16 local_8h[2];
    s16 local_4i;

    local_10a = (S_0051361B_m10 *)(func_005BEBC0((int)func_00513759) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_10a + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8h);
    local_30k = local_8h[0] - local_10a->f04;
    local_2Ck = local_8h[1] - local_10a->f06;
    local_28i = local_4i - local_10a->f08;
    func_00663370((P_00A21A58 *)(int)&local_30k, (P_00A21A58 *)(int)&local_20d);
    local_10a->f0C = local_20d * 1000 >> 12;
    local_10a->f0E = local_1Ch * 1000 >> 12;
    local_10a->f10 = local_18c * 1000 >> 12;
    D_00B43390 = !local_10a->f10 ? 1 : local_28i / local_10a->f10;
    D_00B43394 = arg0;
    local_10a->f1C = D_00B43394;
    func_00430CA2(235, arg1, 0);
}

/* @draft 0x00513759 ff7 func_00513759 */
void func_00513759(void)
{
    int unused_48c[11];
    S_00513759_m1C *local_1Ci;
    int unused_18p;
    s16 local_14c;
    s16 local_10a;
    S_00513759_mC *local_Cj;
    int unused_8l[2];

    local_Cj = (S_00513759_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (!local_Cj->f02) {
        local_1Ci = (S_00513759_m1C *)(func_005BEBC0((int)func_00513C37) * 32 + (int)&D_00BECDC8[0].f00);
        local_1Ci->f04 = local_Cj->f04;
        local_1Ci->f06 = local_Cj->f06;
        local_1Ci->f08 = local_Cj->f08;
    }
    if (local_Cj->f02 < 5) {
        for (local_14c = 0; local_14c < 8; local_14c++) {
            local_1Ci = (S_00513759_m1C *)(func_005BEBC0((int)func_00514476) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ci->f04 = local_Cj->f04;
            local_1Ci->f06 = local_Cj->f06;
            local_1Ci->f08 = local_Cj->f08;
            local_1Ci->f04 += local_Cj->f0C * (7 - local_14c) / 8;
            local_1Ci->f06 += local_Cj->f0E * (7 - local_14c) / 8;
            local_1Ci->f08 += local_Cj->f10 * (7 - local_14c) / 8;
            local_1Ci->f0C = local_Cj->f0C;
            local_1Ci->f0E = local_Cj->f0E;
            local_1Ci->f10 = local_Cj->f10;
            local_1Ci->f1A = (5 - local_Cj->f02) * 8 - local_14c;
            local_1Ci->f14 = rand() % 0x1000;
            local_1Ci->f18 = rand() % 2;
            local_1Ci->f16 = local_1Ci->f1A * 20 + rand() % 200;
            local_1Ci->f1C = local_14c;
        }
    }
    if (local_Cj->f02 == 55) {
        func_005C00C8(local_Cj->f1C);
    }
    if (local_Cj->f02 >= 10 && local_Cj->f02 < 18) {
        local_10a = (local_Cj->f02 - 10) * 512 - 0x400;
        local_1Ci = (S_00513759_m1C *)(func_005BEBC0((int)func_00513B1D) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_1Ci + 4));
        local_1Ci->f04 += func_00661FBD(local_10a) * 600 >> 12;
        local_1Ci->f06 += func_00661FF8(local_10a) * 600 >> 12;
        local_1Ci->f1A = 1;
    }
    if (local_Cj->f02 == 15) {
        local_1Ci = (S_00513759_m1C *)(func_005BEBC0((int)func_00513D0A) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_1Ci + 4));
        local_1Ci->f06 = 0;
        func_00430CA2(446, local_Cj->f1C, 0);
    }
    local_Cj->f02++;
    if (local_Cj->f02 == 70) {
        func_005BFBD5(0, 10);
        local_Cj->f00 = 0xffff;
    }
}

/* @draft 0x00513B1D ff7 func_00513B1D */
void func_00513B1D(void)
{
    int local_Cb;
    int local_8;
    S_00513B1D_m4 *local_4i;

    local_4i = (S_00513B1D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 4;
    local_8 = 5;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_008901D4 = local_4i->f02;
    D_008901C8 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f1A * 4), D_00B433A0);
    if (local_4i->f1A != 1) {
        D_008901CC = func_00688945(*(int *)((char *)&local_Cb + local_4i->f1A * 4), D_00B433A0);
    } else {
        D_008901CC = func_00428470(3, D_0099F688);
    }
    D_00B43398 = func_005D1F6B((S_005D1F6B_8 *)&D_008901C8, D_00BD27D8 + 112, 12, D_00B43398);
    if (D_00DB2454) {
    } else if (D_008901C8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008901C8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00513C37 ff7 func_00513C37 */
void func_00513C37(void)
{
    S_00513C37_m4 *local_4i;

    local_4i = (S_00513C37_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008901D8 = func_00688985(1, D_00B433A0);
    D_008901DC = func_00688945(1, D_00B433A0);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008901E4 = local_4i->f02;
    D_00B43398 = func_005D1F6B((S_005D1F6B_8 *)&D_008901D8, D_00BD27D8 + 112, 12, D_00B43398);
    if (D_00DB2454) {
    } else if (D_008901D8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008901D8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00513D0A ff7 func_00513D0A */
void func_00513D0A(void)
{
    int unused_5Cg;
    s16 local_58[2];
    s16 local_54e;
    int local_50f[4];
    int local_40e[2];
    int local_38a[2];
    S_00513D0A_m30 *local_30p;
    s16 local_2Cd;
    S_00513D0A_m28 *local_28o;
    int local_24l[8];
    s16 local_4i;

    local_28o = (S_00513D0A_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890228 = func_00688905(0, D_00B433A0);
    local_54e = 0;
    local_58[0] = local_54e;
    local_58[1] = local_28o->f02 * 64;
    func_00662598((P_009E5084 *)(int)local_58, (S_005D2B8F_C *)(int)local_50f);
    func_00662E50((S_005D2B8F_C *)(int)local_50f, (P_00A97BB4 *)D_00890218);
    *(int *)((char *)local_40e + 2) = local_28o->f04;
    *(int *)((char *)local_40e + 6) = local_28o->f06 + 400;
    *(int *)((char *)local_38a + 2) = local_28o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_50f, (S_00660E0B_8 *)(int)local_24l);
    func_00663133((S_00663133_8 *)(int)local_24l);
    func_006631C7((S_00660E0B_8 *)(int)local_24l);
    D_00890232 = D_00B4339C * 8;
    D_00B43398 = func_005D1B14((S_005D1B14_8 *)&D_00890228, D_00BD27D8 + 112, 12, D_00B43398);
    if (D_00DB2454) {
    } else {
        if (local_28o->f02 < 37) {
            for (local_2Cd = 0; local_2Cd < 2; local_2Cd++) {
                local_30p = (S_00513D0A_m30 *)(func_005BEBC0((int)func_005140A1) * 32 + (int)&D_00BECDC8[0].f00);
                local_30p->f04 = local_28o->f04;
                local_30p->f06 = local_28o->f06;
                local_30p->f08 = local_28o->f08;
                local_30p->f0C = func_00661FF8(local_28o->f02 * 192 + local_2Cd * 0x800) * 70 >> 12;
                local_30p->f10 = func_00661FBD(local_28o->f02 * 192 + local_2Cd * 0x800) * 70 >> 12;
                local_30p->f0E = 0xff4c;
            }
            local_30p = (S_00513D0A_m30 *)(func_005BEBC0((int)func_005141B3) * 32 + (int)&D_00BECDC8[0].f00);
            local_30p->f04 = local_28o->f04;
            local_30p->f06 = local_28o->f06;
            local_30p->f08 = local_28o->f08;
            local_30p->f14 = rand() % 0x1000;
            local_30p->f16 = 0;
            local_30p->f1A = rand() % 2;
            for (local_2Cd = 0; local_2Cd < 2; local_2Cd++) {
                local_30p = (S_00513D0A_m30 *)(func_005BEBC0((int)func_0051431E) * 32 + (int)&D_00BECDC8[0].f00);
                local_30p->f04 = local_28o->f04;
                local_30p->f06 = local_28o->f06;
                local_30p->f08 = local_28o->f08;
                local_4i = rand() % 0x1000;
                local_30p->f0C = func_00661FF8(local_4i) * 120 >> 12;
                local_30p->f10 = func_00661FBD(local_4i) * 120 >> 12;
                local_30p->f0E = -100 - rand() % 100;
            }
        }
        if (local_28o->f02 < 16) {
            D_00B4339C++;
        }
        if (local_28o->f02 > 29) {
            D_00B4339C--;
        }
        local_28o->f02++;
        if (local_28o->f02 == 45) {
            local_28o->f00 = 0xffff;
        }
    }
}

/* @draft 0x005140A1 ff7 func_005140A1 */
void func_005140A1(void)
{
    S_005140A1_m4 *local_4i;

    local_4i = (S_005140A1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008901E8 = func_00688985(3, D_00B433A0);
    D_008901EC = func_00688945(3, D_00B433A0);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008901F4 = local_4i->f02;
    D_00B43398 = func_005D1F6B((S_005D1F6B_8 *)&D_008901E8, D_00BD27D8 + 112, 12, D_00B43398);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_008901E8) {
            local_4i->f02++;
            if (local_4i->f02 >= D_008901E8->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x005141B3 ff7 func_005141B3 */
void func_005141B3(void)
{
    s16 local_14i[2];
    s16 local_10d;
    int local_Cf;
    int local_8f;
    S_005141B3_m4 *local_4i;

    local_4i = (S_005141B3_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cf = 7;
    local_8f = 9;
    local_14i[0] = local_4i->f04 + (func_00661FF8(local_4i->f14) * local_4i->f16 >> 12);
    local_10d = local_4i->f08 + (func_00661FBD(local_4i->f14) * local_4i->f16 >> 12);
    local_14i[1] = local_4i->f06;
    func_005D2AB4((P_009E5084 *)(int)local_14i, 0x1000, 0);
    D_008901F8 = func_00688985(*(int *)((char *)&local_Cf + local_4i->f1A * 4), D_00B433A0);
    D_008901FC = func_00688945(*(int *)((char *)&local_Cf + local_4i->f1A * 4), D_00B433A0);
    D_00B43398 = func_005D1F6B((S_005D1F6B_8 *)&D_008901F8, D_00BD27D8 + 112, 12, D_00B43398);
    if (D_00DB2454) {
    } else {
        local_4i->f06 -= 200;
        local_4i->f14 += 256;
        local_4i->f16 += 100;
        local_4i->f02++;
        if (local_4i->f02 == 16) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051431E ff7 func_0051431E */
void func_0051431E(void)
{
    s16 local_8a;
    S_0051431E_m4 *local_4i;

    local_4i = (S_0051431E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890208 = func_00688985(9, D_00B433A0);
    D_0089020C = func_00688945(9, D_00B433A0);
    local_8a = local_4i->f02 < 12 ? 8 : 20 - local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x800, 0);
    D_00890212 = local_8a * 16;
    D_00890211 = D_00890212;
    D_00890210 = D_00890211;
    D_00B43398 = func_005D1F6B((S_005D1F6B_8 *)&D_00890208, D_00BD27D8 + 112, 12, D_00B43398);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0E += 10;
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00514476 ff7 func_00514476 */
void func_00514476(void)
{
    int unused_10a[2];
    S_00514476_m8 *local_8;
    S_00514476_m4 *local_4i;

    local_4i = (S_00514476_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890238 = func_00688985(2, D_00B433A0);
    D_0089023C = func_00688945(2, D_00B433A0);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f1A * 200 + 0x1000, 0);
    D_00B43398 = func_005D1F6B((S_005D1F6B_8 *)&D_00890238, D_00BD27D8 + 112, 12, D_00B43398);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f14 += 128;
        if (local_4i->f02 == D_00B43390) {
            if (!local_4i->f1C) {
                local_8 = (S_00514476_m8 *)(func_005BEBC0((int)func_00513B1D) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(D_00B43394, D_00BD2828[D_00B43394].f2B, (P_00BADF18 *)((int)local_8 + 4));
                local_8->f04 += rand() % 800 - 400;
                local_8->f06 += rand() % 800 - 400;
                local_8->f08 += rand() % 800 - 400;
                local_8->f1A = 0;
            }
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}
